// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_hvdcp20 - Transsion/MediaTek HVDCP 2.0 Fast Charging Algorithm (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/delay.h>
#include <linux/power_supply.h>
#include "charger_class.h"
#include "mtk_charger_algorithm_class.h"

enum hvdcp20_state {
	HVDCP20_HW_UNINIT = 0,
	HVDCP20_HW_FAIL,
	HVDCP20_HW_READY,
	HVDCP20_TA_NOT_SUPPORT,
	HVDCP20_RUNNING,
};

struct hvdcp20_info {
	struct device *dev;
	struct chg_alg_device *alg;
	struct charger_device *chg1_dev;
	struct mutex lock;
	enum hvdcp20_state state;
	int enable;
	int cv;
	int input_current_limit;
	int charging_current_limit;
	int target_vbus;
	int max_input_current;
	int max_charging_current;
	int stop_soc;
};

static int hvdcp20_get_charger_type(void)
{
	struct power_supply *psy;
	union power_supply_propval online = { .intval = 0 };
	union power_supply_propval type = { .intval = POWER_SUPPLY_TYPE_UNKNOWN };
	union power_supply_propval usb_type = { .intval = POWER_SUPPLY_USB_TYPE_UNKNOWN };

	psy = power_supply_get_by_name("primary_chg");
	if (!psy)
		return POWER_SUPPLY_TYPE_UNKNOWN;
	power_supply_get_property(psy, POWER_SUPPLY_PROP_ONLINE, &online);
	power_supply_get_property(psy, POWER_SUPPLY_PROP_TYPE, &type);
	power_supply_get_property(psy, POWER_SUPPLY_PROP_USB_TYPE, &usb_type);
	power_supply_put(psy);

	if (!online.intval)
		return POWER_SUPPLY_TYPE_UNKNOWN;
	if (type.intval == POWER_SUPPLY_TYPE_USB_DCP ||
	    usb_type.intval == POWER_SUPPLY_USB_TYPE_DCP)
		return POWER_SUPPLY_TYPE_USB_DCP;
	return type.intval;
}

static int hvdcp20_get_uisoc(void)
{
	struct power_supply *psy;
	union power_supply_propval val = { .intval = 50 };

	psy = power_supply_get_by_name("battery");
	if (!psy)
		return 50;
	power_supply_get_property(psy, POWER_SUPPLY_PROP_CAPACITY, &val);
	power_supply_put(psy);
	return val.intval;
}

static int hvdcp20_get_vbus(struct hvdcp20_info *hv)
{
	u32 vbus = 0;
	int ret;

	if (!hv->chg1_dev)
		return 0;
	ret = charger_dev_get_vbus(hv->chg1_dev, &vbus);
	return ret < 0 ? 0 : (int)vbus;
}

static void hvdcp20_leave(struct hvdcp20_info *hv, enum hvdcp20_state next_state)
{
	if (hv->chg1_dev) {
		charger_dev_set_dm_dp_dm_recover(hv->chg1_dev);
		charger_dev_set_mivr(hv->chg1_dev, 4500000);
	}
	hv->state = next_state;
}

static int hvdcp20_init_algo(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&hv->lock);
	hv->chg1_dev = get_charger_by_name("primary_chg");
	if (!hv->chg1_dev) {
		dev_err(hv->dev, "%s: primary_chg not found\n", __func__);
		hv->state = HVDCP20_HW_UNINIT;
		mutex_unlock(&hv->lock);
		return -ENODEV;
	}
	hv->state = HVDCP20_HW_READY;
	mutex_unlock(&hv->lock);
	return 0;
}

static bool hvdcp20_is_algo_running(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	return hv->state == HVDCP20_RUNNING;
}

static int hvdcp20_is_algo_ready(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);
	int ret = ALG_TA_NOT_SUPPORT;
	int chr_type, soc;

	mutex_lock(&hv->lock);
	if (!hv->enable) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	if (hv->state == HVDCP20_HW_UNINIT) {
		hv->chg1_dev = get_charger_by_name("primary_chg");
		if (hv->chg1_dev)
			hv->state = HVDCP20_HW_READY;
		else {
			ret = ALG_INIT_FAIL;
			goto out;
		}
	}
	if (hv->state == HVDCP20_RUNNING) {
		ret = ALG_RUNNING;
		goto out;
	}
	if (hv->state == HVDCP20_TA_NOT_SUPPORT || hv->state == HVDCP20_HW_FAIL) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	chr_type = hvdcp20_get_charger_type();
	if (chr_type != POWER_SUPPLY_TYPE_USB_DCP) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	soc = hvdcp20_get_uisoc();
	if (soc >= hv->stop_soc) {
		ret = ALG_NOT_READY;
		goto out;
	}
	ret = ALG_READY;
out:
	mutex_unlock(&hv->lock);
	return ret;
}

static int hvdcp20_start_algo(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);
	int vbus, diff, aicr, ichg, ret = ALG_TA_NOT_SUPPORT;

	mutex_lock(&hv->lock);
	if (!hv->chg1_dev) {
		ret = ALG_INIT_FAIL;
		goto out;
	}

	if (hv->state != HVDCP20_RUNNING) {
		int err;

		err = charger_dev_set_dp_0_6_v(hv->chg1_dev);
		if (err == 0)
			err = charger_dev_set_dp_3_0_v(hv->chg1_dev, true);
		if (err == 0)
			err = charger_dev_set_dm_0_6_v(hv->chg1_dev);
		if (err == 0)
			msleep(250);

		vbus = hvdcp20_get_vbus(hv);
		diff = abs(vbus - hv->target_vbus);
		dev_info(hv->dev, "hvdcp20 handshake err=%d vbus=%d target=%d\n",
			 err, vbus, hv->target_vbus);
		if (err != 0 || diff >= 1000000) {
			hvdcp20_leave(hv, HVDCP20_TA_NOT_SUPPORT);
			ret = ALG_TA_NOT_SUPPORT;
			goto out;
		}
		hv->state = HVDCP20_RUNNING;
	}

	vbus = hvdcp20_get_vbus(hv);
	if (vbus < 7500000 || hvdcp20_get_uisoc() >= hv->stop_soc) {
		dev_info(hv->dev, "hvdcp20 exit: vbus=%d soc=%d\n",
			 vbus, hvdcp20_get_uisoc());
		hvdcp20_leave(hv, HVDCP20_TA_NOT_SUPPORT);
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}

	aicr = hv->max_input_current;
	if (hv->input_current_limit > 0 && hv->input_current_limit < aicr)
		aicr = hv->input_current_limit;
	ichg = hv->max_charging_current;
	if (hv->charging_current_limit > 0 && hv->charging_current_limit < ichg)
		ichg = hv->charging_current_limit;

	charger_dev_set_mivr(hv->chg1_dev, 4500000);
	charger_dev_set_input_current(hv->chg1_dev, aicr);
	charger_dev_set_charging_current(hv->chg1_dev, ichg);
	if (hv->cv > 0)
		charger_dev_set_constant_voltage(hv->chg1_dev, hv->cv);
	charger_dev_enable(hv->chg1_dev, true);
	ret = ALG_RUNNING;
out:
	mutex_unlock(&hv->lock);
	return ret;
}

static int hvdcp20_plugout_reset(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&hv->lock);
	hvdcp20_leave(hv, hv->chg1_dev ? HVDCP20_HW_READY : HVDCP20_HW_UNINIT);
	mutex_unlock(&hv->lock);
	return 0;
}

static int hvdcp20_stop_algo(struct chg_alg_device *alg)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&hv->lock);
	if (hv->state == HVDCP20_RUNNING)
		hvdcp20_leave(hv, HVDCP20_HW_READY);
	mutex_unlock(&hv->lock);
	return 0;
}

static int hvdcp20_notifier_call(struct chg_alg_device *alg,
				 struct chg_alg_notify *notify)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	if (!notify)
		return 0;
	if (notify->evt == EVT_PLUG_OUT || notify->evt == EVT_DETACH) {
		mutex_lock(&hv->lock);
		hvdcp20_leave(hv, hv->chg1_dev ? HVDCP20_HW_READY : HVDCP20_HW_UNINIT);
		mutex_unlock(&hv->lock);
	}
	return 0;
}

static int hvdcp20_set_current_limit(struct chg_alg_device *alg,
				     struct chg_limit_setting *setting)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	if (!setting)
		return 0;
	mutex_lock(&hv->lock);
	hv->cv = setting->cv;
	hv->input_current_limit = setting->input_current_limit1;
	hv->charging_current_limit = setting->charging_current_limit1;
	mutex_unlock(&hv->lock);
	return 0;
}

static int hvdcp20_get_prop(struct chg_alg_device *alg, enum chg_alg_props s, int *val)
{
	struct hvdcp20_info *hv = chg_alg_dev_get_drvdata(alg);

	if (s == ALG_MAX_VBUS)
		*val = hv->target_vbus / 1000;
	return 0;
}

static int hvdcp20_set_prop(struct chg_alg_device *alg, enum chg_alg_props s, int val)
{
	return 0;
}

static const struct chg_alg_ops hvdcp20_alg_ops = {
	.init_algo = hvdcp20_init_algo,
	.is_algo_ready = hvdcp20_is_algo_ready,
	.start_algo = hvdcp20_start_algo,
	.is_algo_running = hvdcp20_is_algo_running,
	.plugout_reset = hvdcp20_plugout_reset,
	.stop_algo = hvdcp20_stop_algo,
	.notifier_call = hvdcp20_notifier_call,
	.get_prop = hvdcp20_get_prop,
	.set_prop = hvdcp20_set_prop,
	.set_current_limit = hvdcp20_set_current_limit,
};

static ssize_t enable_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	struct hvdcp20_info *hv = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%d\n", hv ? hv->enable : 0);
}

static ssize_t enable_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct hvdcp20_info *hv = dev_get_drvdata(dev);
	int val = 0;

	if (hv && kstrtoint(buf, 0, &val) == 0)
		hv->enable = val ? 1 : 0;
	return count;
}

static DEVICE_ATTR_RW(enable);

static int mtk_tran_hvdcp20_probe(struct platform_device *pdev)
{
	struct hvdcp20_info *hv;
	int ret;

	hv = devm_kzalloc(&pdev->dev, sizeof(*hv), GFP_KERNEL);
	if (!hv)
		return -ENOMEM;

	hv->dev = &pdev->dev;
	mutex_init(&hv->lock);
	hv->enable = 1;
	hv->target_vbus = 9000000;
	hv->max_input_current = 2000000;
	hv->max_charging_current = 3200000;
	hv->stop_soc = 95;
	hv->state = HVDCP20_HW_UNINIT;
	platform_set_drvdata(pdev, hv);

	hv->alg = chg_alg_device_register("hvdcp20", &pdev->dev, hv,
					  &hvdcp20_alg_ops, NULL);
	if (IS_ERR(hv->alg)) {
		dev_err(&pdev->dev, "chg_alg_device_register(hvdcp20) fail: %ld\n",
			PTR_ERR(hv->alg));
		return PTR_ERR(hv->alg);
	}
	hv->alg->alg_id = HVDCP20_ID;
	chg_alg_dev_set_drvdata(hv->alg, hv);

	ret = device_create_file(&pdev->dev, &dev_attr_enable);
	if (ret)
		dev_warn(&pdev->dev, "device_create_file failed: %d\n", ret);

	dev_info(&pdev->dev, "mtk_tran_hvdcp20 probed\n");
	return 0;
}

static int mtk_tran_hvdcp20_remove(struct platform_device *pdev)
{
	struct hvdcp20_info *hv = platform_get_drvdata(pdev);

	device_remove_file(&pdev->dev, &dev_attr_enable);
	if (hv && !IS_ERR_OR_NULL(hv->alg))
		chg_alg_device_unregister(hv->alg);
	return 0;
}

static const struct of_device_id mtk_tran_hvdcp20_of_match[] = {
	{ .compatible = "mediatek,charger,hvdcp20" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_tran_hvdcp20_of_match);

static struct platform_driver mtk_tran_hvdcp20_driver = {
	.driver = {
		.name = "mtk_tran_hvdcp20",
		.of_match_table = mtk_tran_hvdcp20_of_match,
	},
	.probe = mtk_tran_hvdcp20_probe,
	.remove = mtk_tran_hvdcp20_remove,
};

module_platform_driver(mtk_tran_hvdcp20_driver);

MODULE_DESCRIPTION("Transsion MediaTek HVDCP2.0 Charging Driver");
MODULE_LICENSE("GPL");
