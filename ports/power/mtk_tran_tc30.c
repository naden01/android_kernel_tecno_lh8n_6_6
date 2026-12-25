// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_tc30 - Transsion/MediaTek TC3.0 Fast Charging Algorithm (6.6 port)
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

enum tc30_state {
	TC30_HW_UNINIT = 0,
	TC30_HW_FAIL,
	TC30_HW_READY,
	TC30_TA_NOT_SUPPORT,
	TC30_RUNNING,
};

struct tc30_info {
	struct device *dev;
	struct chg_alg_device *alg;
	struct charger_device *chg1_dev;
	struct mutex lock;
	enum tc30_state state;
	int enable;
	int cv;
	int input_current_limit;
	int charging_current_limit;
	int target_vbus;
	int max_input_current;
	int max_charging_current;
	int stop_soc;
};

static int tc30_get_charger_type(void)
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

static int tc30_get_uisoc(void)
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

static int tc30_get_vbus(struct tc30_info *tc)
{
	u32 vbus = 0;
	int ret;

	if (!tc->chg1_dev)
		return 0;
	ret = charger_dev_get_vbus(tc->chg1_dev, &vbus);
	return ret < 0 ? 0 : (int)vbus;
}

static void tc30_leave(struct tc30_info *tc, enum tc30_state next_state)
{
	if (tc->chg1_dev) {
		charger_dev_set_tc30_gpio_enable(tc->chg1_dev, false);
		charger_dev_set_mivr(tc->chg1_dev, 4500000);
	}
	tc->state = next_state;
}

static int tc30_init_algo(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&tc->lock);
	tc->chg1_dev = get_charger_by_name("primary_chg");
	if (!tc->chg1_dev) {
		dev_err(tc->dev, "%s: primary_chg not found\n", __func__);
		tc->state = TC30_HW_UNINIT;
		mutex_unlock(&tc->lock);
		return -ENODEV;
	}
	tc->state = TC30_HW_READY;
	mutex_unlock(&tc->lock);
	return 0;
}

static bool tc30_is_algo_running(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	return tc->state == TC30_RUNNING;
}

static int tc30_is_algo_ready(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);
	int ret = ALG_TA_NOT_SUPPORT;
	int chr_type, soc;

	mutex_lock(&tc->lock);
	if (!tc->enable) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	if (tc->state == TC30_HW_UNINIT) {
		tc->chg1_dev = get_charger_by_name("primary_chg");
		if (tc->chg1_dev)
			tc->state = TC30_HW_READY;
		else {
			ret = ALG_INIT_FAIL;
			goto out;
		}
	}
	if (tc->state == TC30_RUNNING) {
		ret = ALG_RUNNING;
		goto out;
	}
	if (tc->state == TC30_TA_NOT_SUPPORT || tc->state == TC30_HW_FAIL) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	chr_type = tc30_get_charger_type();
	if (chr_type != POWER_SUPPLY_TYPE_USB_DCP) {
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}
	soc = tc30_get_uisoc();
	if (soc >= tc->stop_soc) {
		ret = ALG_NOT_READY;
		goto out;
	}
	ret = ALG_READY;
out:
	mutex_unlock(&tc->lock);
	return ret;
}

static int tc30_start_algo(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);
	int vbus, diff, retry, aicr, ichg, ret = ALG_TA_NOT_SUPPORT;

	mutex_lock(&tc->lock);
	if (!tc->chg1_dev) {
		ret = ALG_INIT_FAIL;
		goto out;
	}

	if (tc->state != TC30_RUNNING) {
		bool ok = false;

		for (retry = 0; retry < 2; retry++) {
			if (tc30_get_charger_type() != POWER_SUPPLY_TYPE_USB_DCP)
				break;
			if (charger_dev_set_tc30_gpio_enable(tc->chg1_dev, true) == 0) {
				msleep(250);
				vbus = tc30_get_vbus(tc);
				diff = abs(vbus - tc->target_vbus);
				dev_info(tc->dev, "tc30 handshake try=%d vbus=%d target=%d\n",
					 retry, vbus, tc->target_vbus);
				if (diff < 1000000) {
					ok = true;
					break;
				}
			}
			charger_dev_set_tc30_gpio_enable(tc->chg1_dev, false);
			msleep(100);
		}
		if (!ok) {
			tc30_leave(tc, TC30_TA_NOT_SUPPORT);
			ret = ALG_TA_NOT_SUPPORT;
			goto out;
		}
		tc->state = TC30_RUNNING;
	}

	vbus = tc30_get_vbus(tc);
	if (vbus < 7500000 || tc30_get_uisoc() >= tc->stop_soc) {
		dev_info(tc->dev, "tc30 exit: vbus=%d soc=%d\n",
			 vbus, tc30_get_uisoc());
		tc30_leave(tc, TC30_TA_NOT_SUPPORT);
		ret = ALG_TA_NOT_SUPPORT;
		goto out;
	}

	aicr = tc->max_input_current;
	if (tc->input_current_limit > 0 && tc->input_current_limit < aicr)
		aicr = tc->input_current_limit;
	ichg = tc->max_charging_current;
	if (tc->charging_current_limit > 0 && tc->charging_current_limit < ichg)
		ichg = tc->charging_current_limit;

	charger_dev_set_mivr(tc->chg1_dev, 4500000);
	charger_dev_set_input_current(tc->chg1_dev, aicr);
	charger_dev_set_charging_current(tc->chg1_dev, ichg);
	if (tc->cv > 0)
		charger_dev_set_constant_voltage(tc->chg1_dev, tc->cv);
	charger_dev_enable(tc->chg1_dev, true);
	ret = ALG_RUNNING;
out:
	mutex_unlock(&tc->lock);
	return ret;
}

static int tc30_plugout_reset(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&tc->lock);
	tc30_leave(tc, tc->chg1_dev ? TC30_HW_READY : TC30_HW_UNINIT);
	mutex_unlock(&tc->lock);
	return 0;
}

static int tc30_stop_algo(struct chg_alg_device *alg)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	mutex_lock(&tc->lock);
	if (tc->state == TC30_RUNNING)
		tc30_leave(tc, TC30_HW_READY);
	mutex_unlock(&tc->lock);
	return 0;
}

static int tc30_notifier_call(struct chg_alg_device *alg,
			      struct chg_alg_notify *notify)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	if (!notify)
		return 0;
	if (notify->evt == EVT_PLUG_OUT || notify->evt == EVT_DETACH) {
		mutex_lock(&tc->lock);
		tc30_leave(tc, tc->chg1_dev ? TC30_HW_READY : TC30_HW_UNINIT);
		mutex_unlock(&tc->lock);
	}
	return 0;
}

static int tc30_set_current_limit(struct chg_alg_device *alg,
				  struct chg_limit_setting *setting)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	if (!setting)
		return 0;
	mutex_lock(&tc->lock);
	tc->cv = setting->cv;
	tc->input_current_limit = setting->input_current_limit1;
	tc->charging_current_limit = setting->charging_current_limit1;
	mutex_unlock(&tc->lock);
	return 0;
}

static int tc30_get_prop(struct chg_alg_device *alg, enum chg_alg_props s, int *val)
{
	struct tc30_info *tc = chg_alg_dev_get_drvdata(alg);

	if (s == ALG_MAX_VBUS)
		*val = tc->target_vbus / 1000;
	return 0;
}

static int tc30_set_prop(struct chg_alg_device *alg, enum chg_alg_props s, int val)
{
	return 0;
}

static const struct chg_alg_ops tc30_alg_ops = {
	.init_algo = tc30_init_algo,
	.is_algo_ready = tc30_is_algo_ready,
	.start_algo = tc30_start_algo,
	.is_algo_running = tc30_is_algo_running,
	.plugout_reset = tc30_plugout_reset,
	.stop_algo = tc30_stop_algo,
	.notifier_call = tc30_notifier_call,
	.get_prop = tc30_get_prop,
	.set_prop = tc30_set_prop,
	.set_current_limit = tc30_set_current_limit,
};

static ssize_t enable_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	struct tc30_info *tc = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%d\n", tc ? tc->enable : 0);
}

static ssize_t enable_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct tc30_info *tc = dev_get_drvdata(dev);
	int val = 0;

	if (tc && kstrtoint(buf, 0, &val) == 0)
		tc->enable = val ? 1 : 0;
	return count;
}

static DEVICE_ATTR_RW(enable);

static int mtk_tran_tc30_probe(struct platform_device *pdev)
{
	struct tc30_info *tc;
	int ret;

	tc = devm_kzalloc(&pdev->dev, sizeof(*tc), GFP_KERNEL);
	if (!tc)
		return -ENOMEM;

	tc->dev = &pdev->dev;
	mutex_init(&tc->lock);
	tc->enable = 1;
	tc->target_vbus = 9000000;
	tc->max_input_current = 2000000;
	tc->max_charging_current = 3200000;
	tc->stop_soc = 95;
	tc->state = TC30_HW_UNINIT;
	platform_set_drvdata(pdev, tc);

	tc->alg = chg_alg_device_register("tc30", &pdev->dev, tc,
					  &tc30_alg_ops, NULL);
	if (IS_ERR(tc->alg)) {
		dev_err(&pdev->dev, "chg_alg_device_register(tc30) fail: %ld\n",
			PTR_ERR(tc->alg));
		return PTR_ERR(tc->alg);
	}
	tc->alg->alg_id = TC30_ID;
	chg_alg_dev_set_drvdata(tc->alg, tc);

	ret = device_create_file(&pdev->dev, &dev_attr_enable);
	if (ret)
		dev_warn(&pdev->dev, "device_create_file failed: %d\n", ret);

	dev_info(&pdev->dev, "mtk_tran_tc30 probed\n");
	return 0;
}

static int mtk_tran_tc30_remove(struct platform_device *pdev)
{
	struct tc30_info *tc = platform_get_drvdata(pdev);

	device_remove_file(&pdev->dev, &dev_attr_enable);
	if (tc && !IS_ERR_OR_NULL(tc->alg))
		chg_alg_device_unregister(tc->alg);
	return 0;
}

static const struct of_device_id mtk_tran_tc30_of_match[] = {
	{ .compatible = "mediatek,charger,tc30" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_tran_tc30_of_match);

static struct platform_driver mtk_tran_tc30_driver = {
	.driver = {
		.name = "mtk_tran_tc30",
		.of_match_table = mtk_tran_tc30_of_match,
	},
	.probe = mtk_tran_tc30_probe,
	.remove = mtk_tran_tc30_remove,
};

module_platform_driver(mtk_tran_tc30_driver);

MODULE_DESCRIPTION("Transsion MediaTek TC3.0 Charging Driver");
MODULE_LICENSE("GPL");
