// SPDX-License-Identifier: GPL-2.0
/*
 * tran_auto_test - Transsion Charging Auto Test Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/power_supply.h>
#include <linux/mutex.h>
#include "mtk_charger_algorithm_class.h"

struct tran_auto_test_data {
	struct device *dev;
	struct power_supply *psy;
	struct mutex lock;
	int online;
	int voltage_uv;
	int current_ua;
	int temp;
};

static enum power_supply_property tran_test_props[] = {
	POWER_SUPPLY_PROP_ONLINE,
	POWER_SUPPLY_PROP_VOLTAGE_NOW,
	POWER_SUPPLY_PROP_CURRENT_NOW,
	POWER_SUPPLY_PROP_TEMP,
};

static int tran_psy_get_property(struct power_supply *psy,
				 enum power_supply_property psp,
				 union power_supply_propval *val)
{
	struct tran_auto_test_data *tat = power_supply_get_drvdata(psy);

	if (!tat)
		return -EINVAL;

	mutex_lock(&tat->lock);
	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		val->intval = tat->online;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_NOW:
		val->intval = tat->voltage_uv;
		break;
	case POWER_SUPPLY_PROP_CURRENT_NOW:
		val->intval = tat->current_ua;
		break;
	case POWER_SUPPLY_PROP_TEMP:
		val->intval = tat->temp;
		break;
	default:
		mutex_unlock(&tat->lock);
		return -EINVAL;
	}
	mutex_unlock(&tat->lock);
	return 0;
}

static int tran_psy_set_property(struct power_supply *psy,
				 enum power_supply_property psp,
				 const union power_supply_propval *val)
{
	struct tran_auto_test_data *tat = power_supply_get_drvdata(psy);

	if (!tat)
		return -EINVAL;

	mutex_lock(&tat->lock);
	switch (psp) {
	case POWER_SUPPLY_PROP_ONLINE:
		tat->online = val->intval;
		break;
	case POWER_SUPPLY_PROP_VOLTAGE_NOW:
		tat->voltage_uv = val->intval;
		break;
	case POWER_SUPPLY_PROP_CURRENT_NOW:
		tat->current_ua = val->intval;
		break;
	case POWER_SUPPLY_PROP_TEMP:
		tat->temp = val->intval;
		break;
	default:
		mutex_unlock(&tat->lock);
		return -EINVAL;
	}
	mutex_unlock(&tat->lock);
	return 0;
}

static int tran_prop_is_writeable(struct power_supply *psy,
				  enum power_supply_property psp)
{
	return 1;
}

static const struct power_supply_desc tran_test_psy_desc = {
	.name = "tran-auto-test",
	.type = POWER_SUPPLY_TYPE_UNKNOWN,
	.properties = tran_test_props,
	.num_properties = ARRAY_SIZE(tran_test_props),
	.get_property = tran_psy_get_property,
	.set_property = tran_psy_set_property,
	.property_is_writeable = tran_prop_is_writeable,
};

static ssize_t ta_power_show(struct device *dev,
			     struct device_attribute *attr, char *buf)
{
	struct chg_alg_device *pe5;
	struct power_supply *usb_sw_psy;
	union power_supply_propval pval = { 0 };
	int power = 0;

	pe5 = get_chg_alg_by_name("pe5");
	if (pe5 && chg_alg_is_algo_running(pe5)) {
		usb_sw_psy = power_supply_get_by_name("usb_switch");
		if (usb_sw_psy) {
			if (power_supply_get_property(usb_sw_psy,
					POWER_SUPPLY_PROP_ONLINE, &pval) == 0 &&
			    pval.intval > 0)
				power = 65;
			power_supply_put(usb_sw_psy);
		}
		if (!power)
			power = 45;
	}
	return sprintf(buf, "%d\n", power);
}

static DEVICE_ATTR_RO(ta_power);

static int tran_test_probe(struct platform_device *pdev)
{
	struct tran_auto_test_data *tat;
	struct power_supply_config psy_cfg = {};

	tat = devm_kzalloc(&pdev->dev, sizeof(*tat), GFP_KERNEL);
	if (!tat)
		return -ENOMEM;

	tat->dev = &pdev->dev;
	tat->temp = 250;
	mutex_init(&tat->lock);
	platform_set_drvdata(pdev, tat);

	psy_cfg.drv_data = tat;
	tat->psy = devm_power_supply_register(&pdev->dev, &tran_test_psy_desc,
					      &psy_cfg);
	if (IS_ERR(tat->psy)) {
		dev_warn(&pdev->dev, "power_supply_register failed: %ld\n",
			 PTR_ERR(tat->psy));
		tat->psy = NULL;
	} else {
		device_create_file(&tat->psy->dev, &dev_attr_ta_power);
	}

	dev_info(&pdev->dev, "tran_auto_test probed\n");
	return 0;
}

static int tran_test_remove(struct platform_device *pdev)
{
	struct tran_auto_test_data *tat = platform_get_drvdata(pdev);

	if (tat && tat->psy)
		device_remove_file(&tat->psy->dev, &dev_attr_ta_power);
	return 0;
}

static const struct of_device_id tran_auto_test_of_match[] = {
	{ .compatible = "tran,auto_test" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_auto_test_of_match);

static struct platform_driver tran_auto_test_driver = {
	.driver = {
		.name = "tran_auto_test",
		.of_match_table = tran_auto_test_of_match,
	},
	.probe = tran_test_probe,
	.remove = tran_test_remove,
};

module_platform_driver(tran_auto_test_driver);

MODULE_DESCRIPTION("Transsion Charging Auto Test Driver");
MODULE_LICENSE("GPL");
