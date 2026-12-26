// SPDX-License-Identifier: GPL-2.0
/*
 * usb_switch - Transsion USB D+/D- Switch Driver for 68W RFC (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/mutex.h>
#include <linux/delay.h>
#include <linux/workqueue.h>
#include <linux/pinctrl/consumer.h>
#include <linux/power_supply.h>
#include "adapter_class.h"
#include "charger_class.h"
#include "prop_ta_class.h"
#include "tran_common_class.h"
#include "mtk_charger_algorithm_class.h"
#include "mtk_charger.h"

struct usb_switch_info {
	struct device *dev;
	struct power_supply *psy;
	struct power_supply_desc psy_desc;
	struct notifier_block psy_nb;
	struct delayed_work rfc_work;
	struct mutex lock;
	struct mutex pinctl_lock;
	struct pinctrl *pinctrl;
	struct pinctrl_state *st_init1;
	struct pinctrl_state *st_high1;
	struct pinctrl_state *st_low1;
	struct pinctrl_state *st_init2;
	struct pinctrl_state *st_high2;
	struct pinctrl_state *st_low2;
	bool switch_built_in_ic;
	bool switch_built_in_ic_half;
	bool chg_in;
	bool rfc_dcp_ta;
	int rfc_online;
};

static void usb_switch_pinctrl_select(struct usb_switch_info *info, bool high)
{
	int r1 = 0, r2 = 0;

	if (!info->pinctrl)
		return;

	mutex_lock(&info->pinctl_lock);
	if (high) {
		if (!IS_ERR_OR_NULL(info->st_high1))
			r1 = pinctrl_select_state(info->pinctrl, info->st_high1);
		if (!IS_ERR_OR_NULL(info->st_high2))
			r2 = pinctrl_select_state(info->pinctrl, info->st_high2);
	} else {
		if (!IS_ERR_OR_NULL(info->st_low1))
			r1 = pinctrl_select_state(info->pinctrl, info->st_low1);
		if (!IS_ERR_OR_NULL(info->st_low2))
			r2 = pinctrl_select_state(info->pinctrl, info->st_low2);
	}
	mutex_unlock(&info->pinctl_lock);
	if (r1 || r2)
		dev_err(info->dev, "pinctrl_select(%d) fail r1=%d r2=%d\n",
			high, r1, r2);
}

static void usb_switch_read_chg_state(bool *online_out, int *type_out, int *usb_type_out)
{
	struct power_supply *chg_psy;
	union power_supply_propval online = { .intval = 0 };
	union power_supply_propval type = { .intval = 0 };
	union power_supply_propval usb_type = { .intval = 0 };

	*online_out = false;
	*type_out = POWER_SUPPLY_TYPE_UNKNOWN;
	*usb_type_out = POWER_SUPPLY_USB_TYPE_UNKNOWN;

	chg_psy = power_supply_get_by_name("primary_chg");
	if (!chg_psy)
		chg_psy = power_supply_get_by_name("charger");
	if (!chg_psy)
		return;

	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_ONLINE, &online);
	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_TYPE, &type);
	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_USB_TYPE, &usb_type);
	power_supply_put(chg_psy);

	*online_out = !!online.intval;
	*type_out = type.intval;
	*usb_type_out = usb_type.intval;
}

static bool usb_switch_is_dcp_attached(void)
{
	bool online = false;
	int type = 0, usb_type = 0;

	usb_switch_read_chg_state(&online, &type, &usb_type);
	if (!online)
		return false;
	return (type == POWER_SUPPLY_TYPE_USB_DCP ||
		usb_type == POWER_SUPPLY_USB_TYPE_DCP);
}

static bool usb_switch_is_pd_active(void)
{
	struct adapter_device *pd;
	int pd_type;

	pd = get_adapter_by_name("pd_adapter");
	if (!pd)
		return false;

	pd_type = adapter_dev_get_property(pd, PD_TYPE);
	return (pd_type == MTK_PD_CONNECT_PE_READY_SNK ||
		pd_type == MTK_PD_CONNECT_PE_READY_SNK_PD30 ||
		pd_type == MTK_PD_CONNECT_PE_READY_SNK_APDO);
}

static bool dv2_is_rfc_adapter(struct usb_switch_info *info)
{
	struct prop_ta_classdev *rfc;
	struct charger_device *dvchg;
	u32 min_v = 0;
	int s1, s2, s3, s4, ret;

	rfc = prop_ta_device_get_by_name("rfc_ta");
	if (!rfc)
		return false;

	if (info->switch_built_in_ic) {
		dvchg = get_charger_by_name("primary_dvchg");
		if (!dvchg)
			return false;

		charger_dev_set_dp_dm(dvchg, 1, 3, false);
		usleep_range(5000, 5500);
		s1 = charger_dev_get_dp_dm(dvchg, false);
		s2 = charger_dev_get_dp_dm(dvchg, true);

		charger_dev_set_dp_dm(dvchg, 3, 3, false);
		msleep(15);
		s3 = charger_dev_get_dp_dm(dvchg, false);
		s4 = charger_dev_get_dp_dm(dvchg, true);

		dev_info(info->dev, "rfc detect state(%d,%d,%d,%d)\n",
			 s1, s2, s3, s4);

		if (!usb_switch_is_dcp_attached())
			return false;
		if (!(s1 > 0 && s2 == 0 && s3 > 0 && s4 > 0))
			return false;

		msleep(100);
	}

	ret = prop_ta_device_get_min_voltage(rfc, &min_v);
	if (ret < 0 || min_v == 0) {
		dev_info(info->dev, "rfc get_min_voltage fail(%d, %u)\n", ret, min_v);
		return false;
	}

	dev_info(info->dev, "RFC adapter detected (min_v=%u mV)\n", min_v);
	return true;
}

static void tran_usb_switch_ctl(struct usb_switch_info *info, bool to_rfc)
{
	struct charger_device *dvchg = NULL;
	bool is_rfc = false;
	int retry;

	if (info->switch_built_in_ic)
		dvchg = get_charger_by_name("primary_dvchg");

	if (!to_rfc) {
		if (dvchg)
			charger_dev_set_dp_dm(dvchg, 0, 0, true);
		if (!info->switch_built_in_ic || info->switch_built_in_ic_half)
			usb_switch_pinctrl_select(info, false);
		info->rfc_dcp_ta = false;
		return;
	}

	if (!info->switch_built_in_ic || info->switch_built_in_ic_half)
		usb_switch_pinctrl_select(info, true);

	for (retry = 0; retry < 6; retry++) {
		if (dvchg)
			charger_dev_set_dp_dm(dvchg, 3, 3, true);
		msleep(20);
		is_rfc = dv2_is_rfc_adapter(info);
		dev_info(info->dev, "retry_times = %d, is_rfc_adapter = %d\n",
			 retry, is_rfc);
		if (is_rfc || !usb_switch_is_dcp_attached())
			break;
		msleep(250);
	}

	if (is_rfc) {
		info->rfc_dcp_ta = true;
	} else {
		info->rfc_dcp_ta = false;
		if (dvchg)
			charger_dev_set_dp_dm(dvchg, 0, 0, true);
		if (!info->switch_built_in_ic || info->switch_built_in_ic_half)
			usb_switch_pinctrl_select(info, false);
	}
}

static void usb_switch_wake_up_charger(void)
{
	struct power_supply *chg_psy;
	struct mtk_charger *chg;

	chg_psy = power_supply_get_by_name("mtk-master-charger");
	if (!chg_psy)
		return;
	chg = power_supply_get_drvdata(chg_psy);
	if (chg)
		_wake_up_charger(chg);
	power_supply_put(chg_psy);
}

static void rfc_detected_work(struct work_struct *work)
{
	struct usb_switch_info *info =
		container_of(work, struct usb_switch_info, rfc_work.work);
	struct chg_alg_device *pe5;
	bool online = false;
	int type = 0, usb_type = 0;

	usb_switch_read_chg_state(&online, &type, &usb_type);
	pe5 = get_chg_alg_by_name("pe5");

	mutex_lock(&info->lock);

	if (!online) {
		if (info->chg_in || info->rfc_dcp_ta || info->rfc_online) {
			info->chg_in = false;
			info->rfc_online = 0;
			tran_usb_switch_ctl(info, false);
			if (pe5)
				chg_alg_plugout_reset(pe5);
			if (info->psy)
				power_supply_changed(info->psy);
		}
		if (pe5) {
			chg_alg_set_prop(pe5, ALG_RFC_TA_DET_DONE, 0);
			chg_alg_set_prop(pe5, ALG_IS_RFC_TA, 0);
		}
		mutex_unlock(&info->lock);
		return;
	}

	if (type == POWER_SUPPLY_TYPE_UNKNOWN &&
	    usb_type == POWER_SUPPLY_USB_TYPE_UNKNOWN) {
		mutex_unlock(&info->lock);
		return;
	}

	if (type == POWER_SUPPLY_TYPE_USB_DCP ||
	    usb_type == POWER_SUPPLY_USB_TYPE_DCP) {
		if (!info->chg_in) {
			info->chg_in = true;
			if (pe5) {
				chg_alg_set_prop(pe5, ALG_RFC_TA_DET_DONE, 0);
				chg_alg_set_prop(pe5, ALG_IS_RFC_TA, 0);
			}
			if (usb_switch_is_pd_active()) {
				dev_info(info->dev, "pd on, exit rfc detect\n");
				info->rfc_dcp_ta = false;
			} else {
				tran_usb_switch_ctl(info, true);
			}
			info->rfc_online = info->rfc_dcp_ta ? 1 : 0;
			{
				struct tran_device *tdev = tran_get_by_name("adapter_control");
				union com_propval tval = { .intval = info->rfc_online };

				if (tdev)
					tran_dev_set_prop(tdev, 0x15, &tval);
			}
			if (pe5) {
				chg_alg_set_prop(pe5, ALG_IS_RFC_TA,
						 info->rfc_dcp_ta ? 1 : 0);
				chg_alg_set_prop(pe5, ALG_RFC_TA_DET_DONE, 1);
			}
			if (info->psy)
				power_supply_changed(info->psy);
			usb_switch_wake_up_charger();
		}
	} else {
		if (pe5) {
			chg_alg_set_prop(pe5, ALG_IS_RFC_TA, 0);
			chg_alg_set_prop(pe5, ALG_RFC_TA_DET_DONE, 1);
		}
	}

	mutex_unlock(&info->lock);
}

static int usb_switch_psy_notifier_cb(struct notifier_block *nb,
				      unsigned long event, void *data)
{
	struct usb_switch_info *info =
		container_of(nb, struct usb_switch_info, psy_nb);
	struct power_supply *psy = data;

	if (event != PSY_EVENT_PROP_CHANGED || !psy || !psy->desc || !psy->desc->name)
		return NOTIFY_OK;

	if (strcmp(psy->desc->name, "primary_chg") == 0 ||
	    strcmp(psy->desc->name, "charger") == 0 ||
	    strcmp(psy->desc->name, "mtk-master-charger") == 0)
		schedule_delayed_work(&info->rfc_work, 0);

	return NOTIFY_OK;
}

static enum power_supply_property usb_switch_properties[] = {
	POWER_SUPPLY_PROP_ONLINE,
};

static int usb_switch_get_property(struct power_supply *psy,
				   enum power_supply_property psp,
				   union power_supply_propval *val)
{
	struct usb_switch_info *info = power_supply_get_drvdata(psy);

	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		val->intval = info->rfc_online;
		return 0;
	default:
		return -EINVAL;
	}
}

static int usb_switch_set_property(struct power_supply *psy,
				   enum power_supply_property psp,
				   const union power_supply_propval *val)
{
	struct usb_switch_info *info = power_supply_get_drvdata(psy);

	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		info->rfc_online = val->intval;
		return 0;
	default:
		return -EINVAL;
	}
}

static int usb_switch_prop_is_writeable(struct power_supply *psy,
					enum power_supply_property psp)
{
	return psp == POWER_SUPPLY_PROP_ONLINE;
}

static int usb_switch_probe(struct platform_device *pdev)
{
	struct usb_switch_info *info;
	struct power_supply_config psy_cfg = {};
	struct device_node *np = pdev->dev.of_node;
	int ret;

	info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->dev = &pdev->dev;
	mutex_init(&info->lock);
	mutex_init(&info->pinctl_lock);
	INIT_DELAYED_WORK(&info->rfc_work, rfc_detected_work);
	platform_set_drvdata(pdev, info);

	if (np) {
		info->switch_built_in_ic =
			of_property_read_bool(np, "switch_built_in_ic");
		info->switch_built_in_ic_half =
			of_property_read_bool(np, "switch_built_in_ic_half");
	}

	info->pinctrl = devm_pinctrl_get(info->dev);
	if (!IS_ERR(info->pinctrl)) {
		info->st_init1 = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_init1");
		info->st_high1 = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_high1");
		info->st_low1  = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_low1");
		info->st_init2 = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_init2");
		info->st_high2 = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_high2");
		info->st_low2  = pinctrl_lookup_state(info->pinctrl, "dv2_usb_switch_gpio_low2");

		if (!IS_ERR_OR_NULL(info->st_init1))
			pinctrl_select_state(info->pinctrl, info->st_init1);
		if (!IS_ERR_OR_NULL(info->st_init2))
			pinctrl_select_state(info->pinctrl, info->st_init2);
		usb_switch_pinctrl_select(info, false);
	} else {
		info->pinctrl = NULL;
	}

	info->psy_desc.name = "usb_switch";
	info->psy_desc.type = POWER_SUPPLY_TYPE_UNKNOWN;
	info->psy_desc.properties = usb_switch_properties;
	info->psy_desc.num_properties = ARRAY_SIZE(usb_switch_properties);
	info->psy_desc.get_property = usb_switch_get_property;
	info->psy_desc.set_property = usb_switch_set_property;
	info->psy_desc.property_is_writeable = usb_switch_prop_is_writeable;

	psy_cfg.drv_data = info;
	info->psy = devm_power_supply_register(info->dev, &info->psy_desc, &psy_cfg);
	if (IS_ERR(info->psy)) {
		ret = PTR_ERR(info->psy);
		dev_err(info->dev, "register usb_switch psy fail(%d)\n", ret);
		return ret;
	}

	info->psy_nb.notifier_call = usb_switch_psy_notifier_cb;
	ret = power_supply_reg_notifier(&info->psy_nb);
	if (ret < 0)
		dev_warn(info->dev, "power_supply_reg_notifier fail(%d)\n", ret);

	schedule_delayed_work(&info->rfc_work, msecs_to_jiffies(1000));
	dev_info(info->dev, "usb_switch probed successfully (built_in=%d half=%d)\n",
		 info->switch_built_in_ic, info->switch_built_in_ic_half);
	return 0;
}

static int usb_switch_remove(struct platform_device *pdev)
{
	struct usb_switch_info *info = platform_get_drvdata(pdev);

	if (info) {
		power_supply_unreg_notifier(&info->psy_nb);
		cancel_delayed_work_sync(&info->rfc_work);
		tran_usb_switch_ctl(info, false);
	}
	return 0;
}

static const struct of_device_id usb_switch_of_match[] = {
	{ .compatible = "tran,usb_switch" },
	{ }
};
MODULE_DEVICE_TABLE(of, usb_switch_of_match);

static struct platform_driver usb_switch_driver = {
	.driver = {
		.name = "usb_switch",
		.of_match_table = usb_switch_of_match,
	},
	.probe = usb_switch_probe,
	.remove = usb_switch_remove,
};

module_platform_driver(usb_switch_driver);

MODULE_DESCRIPTION("Transsion USB D+/D- Switch Driver");
MODULE_LICENSE("GPL");
