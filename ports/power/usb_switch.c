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
#include "prop_ta_class.h"
#include "mtk_charger_algorithm_class.h"

struct usb_switch_info {
	struct device *dev;
	struct power_supply *psy;
	struct power_supply_desc psy_desc;
	struct notifier_block psy_nb;
	struct work_struct rfc_work;
	struct mutex lock;
	struct pinctrl *pinctrl;
	struct pinctrl_state *st_init1;
	struct pinctrl_state *st_high1;
	struct pinctrl_state *st_low1;
	struct pinctrl_state *st_init2;
	struct pinctrl_state *st_high2;
	struct pinctrl_state *st_low2;
	bool switch_built_in_ic;
	bool switch_built_in_ic_half;
	bool rfc_switch_status;
	bool last_dcp_online;
};

static void tran_usb_switch_ctl(struct usb_switch_info *info, bool to_rfc)
{
	if (!info->pinctrl)
		return;

	if (to_rfc) {
		if (!IS_ERR_OR_NULL(info->st_high1))
			pinctrl_select_state(info->pinctrl, info->st_high1);
		if (!IS_ERR_OR_NULL(info->st_high2))
			pinctrl_select_state(info->pinctrl, info->st_high2);
	} else {
		if (!IS_ERR_OR_NULL(info->st_low1))
			pinctrl_select_state(info->pinctrl, info->st_low1);
		if (!IS_ERR_OR_NULL(info->st_low2))
			pinctrl_select_state(info->pinctrl, info->st_low2);
	}
}

static bool usb_switch_is_dcp_attached(void)
{
	struct power_supply *chg_psy;
	union power_supply_propval online = { .intval = 0 };
	union power_supply_propval usb_type = { .intval = 0 };
	union power_supply_propval type = { .intval = 0 };

	chg_psy = power_supply_get_by_name("mtk-master-charger");
	if (!chg_psy)
		chg_psy = power_supply_get_by_name("primary_chg");
	if (!chg_psy)
		return false;

	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_ONLINE, &online);
	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_TYPE, &type);
	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_USB_TYPE, &usb_type);
	power_supply_put(chg_psy);

	if (!online.intval)
		return false;

	return (type.intval == POWER_SUPPLY_TYPE_USB_DCP ||
		type.intval == POWER_SUPPLY_TYPE_USB_ACA ||
		usb_type.intval == POWER_SUPPLY_USB_TYPE_DCP);
}

static bool dv2_is_rfc_adapter(struct usb_switch_info *info)
{
	struct prop_ta_classdev *rfc;
	u32 min_v = 0;
	int ret;

	rfc = prop_ta_device_get_by_name("rfc_ta");
	if (!rfc)
		return false;

	ret = prop_ta_device_get_min_voltage(rfc, &min_v);
	if (ret < 0 || min_v == 0)
		return false;

	dev_info(info->dev, "RFC adapter detected (min_v=%u mV)\n", min_v);
	return true;
}

static void rfc_detected_work(struct work_struct *work)
{
	struct usb_switch_info *info =
		container_of(work, struct usb_switch_info, rfc_work);
	bool dcp = usb_switch_is_dcp_attached();

	mutex_lock(&info->lock);
	if (!dcp) {
		if (info->rfc_switch_status || info->last_dcp_online) {
			info->rfc_switch_status = false;
			info->last_dcp_online = false;
			tran_usb_switch_ctl(info, false);
			if (info->psy)
				power_supply_changed(info->psy);
		}
		mutex_unlock(&info->lock);
		return;
	}

	if (info->rfc_switch_status) {
		mutex_unlock(&info->lock);
		return;
	}

	info->last_dcp_online = true;
	tran_usb_switch_ctl(info, true);
	msleep(50);

	if (dv2_is_rfc_adapter(info)) {
		info->rfc_switch_status = true;
		if (info->psy)
			power_supply_changed(info->psy);
	} else {
		info->rfc_switch_status = false;
		tran_usb_switch_ctl(info, false);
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

	if (strcmp(psy->desc->name, "mtk-master-charger") == 0 ||
	    strcmp(psy->desc->name, "primary_chg") == 0 ||
	    strcmp(psy->desc->name, "charger") == 0)
		schedule_work(&info->rfc_work);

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
		val->intval = info->rfc_switch_status ? 1 : 0;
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
		mutex_lock(&info->lock);
		info->rfc_switch_status = !!val->intval;
		tran_usb_switch_ctl(info, info->rfc_switch_status);
		mutex_unlock(&info->lock);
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
	INIT_WORK(&info->rfc_work, rfc_detected_work);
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
		tran_usb_switch_ctl(info, false);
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

	dev_info(info->dev, "usb_switch probed successfully\n");
	return 0;
}

static int usb_switch_remove(struct platform_device *pdev)
{
	struct usb_switch_info *info = platform_get_drvdata(pdev);

	if (info) {
		power_supply_unreg_notifier(&info->psy_nb);
		cancel_work_sync(&info->rfc_work);
	}
	return 0;
}

static const struct of_device_id usb_switch_of_match[] = {
	{ .compatible = "tran,usb_switch" },
	{ .compatible = "transsion,usb_switch" },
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

MODULE_DESCRIPTION("Transsion USB Switch Driver");
MODULE_LICENSE("GPL");
