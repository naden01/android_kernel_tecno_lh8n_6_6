// SPDX-License-Identifier: GPL-2.0
/*
 * tran_battery_aging.c - Transsion Battery Aging Driver for TECNO LH8n (6.6 GKI port)
 * Matches stock DT compatible "tran,chg_aging" and exposes stock sysfs/uevent interface.
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/power_supply.h>

struct tran_aging_info {
	struct device *dev;
	struct mutex lock;
	u32 module_cfg[4];
	int aging_fg;
	int estimate_rate;
	int aging_calculate;
	int plug_times;
};

static struct tran_aging_info *g_aging_info;

static void tran_aging_send_uevent(struct tran_aging_info *info, const char *kv)
{
	char *envp[2] = { (char *)kv, NULL };

	if (info && info->dev)
		kobject_uevent_env(&info->dev->kobj, KOBJ_CHANGE, envp);
}

int battery_fg_aging(int soc, int coulomb)
{
	if (!g_aging_info)
		return 0;

	mutex_lock(&g_aging_info->lock);
	g_aging_info->aging_fg = coulomb;
	mutex_unlock(&g_aging_info->lock);
	return g_aging_info->estimate_rate;
}
EXPORT_SYMBOL(battery_fg_aging);

static ssize_t AGING_FG_show(struct device *dev,
			     struct device_attribute *attr, char *buf)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);
	struct power_supply *bat_psy;
	union power_supply_propval val = { .intval = 0 };

	if (info && info->aging_fg == 0) {
		bat_psy = power_supply_get_by_name("battery");
		if (bat_psy) {
			if (power_supply_get_property(bat_psy,
					POWER_SUPPLY_PROP_CHARGE_FULL, &val) == 0 &&
			    val.intval > 0)
				info->aging_fg = val.intval / 1000;
			power_supply_put(bat_psy);
		}
	}
	return sysfs_emit(buf, "%d\n", info ? info->aging_fg : 0);
}
static DEVICE_ATTR_RO(AGING_FG);

static ssize_t ESTIMATE_RATE_show(struct device *dev,
				  struct device_attribute *attr, char *buf)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);
	struct power_supply *bat_psy;
	union power_supply_propval full = { .intval = 0 }, design = { .intval = 0 };

	if (info) {
		bat_psy = power_supply_get_by_name("battery");
		if (bat_psy) {
			if (power_supply_get_property(bat_psy,
					POWER_SUPPLY_PROP_CHARGE_FULL, &full) == 0 &&
			    power_supply_get_property(bat_psy,
					POWER_SUPPLY_PROP_CHARGE_FULL_DESIGN, &design) == 0 &&
			    design.intval > 0 && full.intval > 0) {
				info->estimate_rate = clamp_val(
					(int)((s64)full.intval * 100 / design.intval),
					0, 100);
			}
			power_supply_put(bat_psy);
		}
	}
	return sysfs_emit(buf, "%d\n", info ? info->estimate_rate : 100);
}
static DEVICE_ATTR_RO(ESTIMATE_RATE);

static ssize_t AGING_CALCULATE_show(struct device *dev,
				    struct device_attribute *attr, char *buf)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%d\n", info ? info->aging_calculate : 0);
}

static ssize_t AGING_CALCULATE_store(struct device *dev,
				     struct device_attribute *attr,
				     const char *buf, size_t count)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);
	int val = 0;

	if (!info || kstrtoint(buf, 10, &val) < 0)
		return -EINVAL;
	mutex_lock(&info->lock);
	info->aging_calculate = val;
	mutex_unlock(&info->lock);
	if (val)
		tran_aging_send_uevent(info, "BAT_CALCULATE=1");
	return count;
}
static DEVICE_ATTR_RW(AGING_CALCULATE);

static ssize_t AGING_RESET_show(struct device *dev,
				struct device_attribute *attr, char *buf)
{
	return sysfs_emit(buf, "0\n");
}

static ssize_t AGING_RESET_store(struct device *dev,
				 struct device_attribute *attr,
				 const char *buf, size_t count)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);
	int val = 0;

	if (!info || kstrtoint(buf, 10, &val) < 0)
		return -EINVAL;
	if (val) {
		mutex_lock(&info->lock);
		info->plug_times = 0;
		mutex_unlock(&info->lock);
		tran_aging_send_uevent(info, "BAT_PLUG_RESET=1");
	}
	return count;
}
static DEVICE_ATTR_RW(AGING_RESET);

static ssize_t PLUG_TIMES_show(struct device *dev,
			       struct device_attribute *attr, char *buf)
{
	struct tran_aging_info *info = dev_get_drvdata(dev);
	struct power_supply *bat_psy;
	union power_supply_propval val = { .intval = 0 };

	if (info) {
		bat_psy = power_supply_get_by_name("battery");
		if (bat_psy) {
			if (power_supply_get_property(bat_psy,
					POWER_SUPPLY_PROP_CYCLE_COUNT, &val) == 0 &&
			    val.intval >= 0)
				info->plug_times = val.intval;
			power_supply_put(bat_psy);
		}
	}
	return sysfs_emit(buf, "%d\n", info ? info->plug_times : 0);
}
static DEVICE_ATTR_RO(PLUG_TIMES);

static struct attribute *tran_aging_attrs[] = {
	&dev_attr_AGING_FG.attr,
	&dev_attr_ESTIMATE_RATE.attr,
	&dev_attr_AGING_CALCULATE.attr,
	&dev_attr_AGING_RESET.attr,
	&dev_attr_PLUG_TIMES.attr,
	NULL,
};

static const struct attribute_group tran_aging_attr_group = {
	.attrs = tran_aging_attrs,
};

static int tran_battery_aging_probe(struct platform_device *pdev)
{
	struct tran_aging_info *info;
	struct device_node *np = pdev->dev.of_node;
	int ret;

	info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->dev = &pdev->dev;
	info->estimate_rate = 100;
	mutex_init(&info->lock);
	platform_set_drvdata(pdev, info);
	g_aging_info = info;

	if (np) {
		of_property_read_u32(np, "battery_aging_module0", &info->module_cfg[0]);
		of_property_read_u32(np, "battery_aging_module1", &info->module_cfg[1]);
		of_property_read_u32(np, "battery_aging_module2", &info->module_cfg[2]);
		of_property_read_u32(np, "battery_aging_module3", &info->module_cfg[3]);
	}

	ret = sysfs_create_group(&pdev->dev.kobj, &tran_aging_attr_group);
	if (ret)
		dev_warn(&pdev->dev, "sysfs_create_group failed: %d\n", ret);

	dev_info(&pdev->dev, "tran_battery_aging probed\n");
	return 0;
}

static int tran_battery_aging_remove(struct platform_device *pdev)
{
	sysfs_remove_group(&pdev->dev.kobj, &tran_aging_attr_group);
	g_aging_info = NULL;
	return 0;
}

static const struct of_device_id tran_battery_aging_of_match[] = {
	{ .compatible = "tran,chg_aging" },
	{ .compatible = "transsion,tran_battery_aging" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_battery_aging_of_match);

static struct platform_driver tran_battery_aging_driver = {
	.driver = {
		.name = "tran_battery_aging",
		.of_match_table = tran_battery_aging_of_match,
	},
	.probe = tran_battery_aging_probe,
	.remove = tran_battery_aging_remove,
};

module_platform_driver(tran_battery_aging_driver);

MODULE_DESCRIPTION("Transsion Battery Aging Driver");
MODULE_LICENSE("GPL");
