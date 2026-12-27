// SPDX-License-Identifier: GPL-2.0
/*
 * tran_otg.c - Transsion OTG Control Driver for TECNO LH8n (6.6 GKI port)
 * Matches stock DT compatible "tran,otg_fun" and exposes OTG_CTL / otg_debug.
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include "charger_class.h"

struct tran_otg_info {
	struct device *dev;
	struct charger_device *primary_chg;
	struct mutex lock;
	int otg_enable;
	int otg_debug;
	int otg_plug_in;
	int otg_high_temp_flag;
};

static struct tran_otg_info *g_otg_info;

static struct charger_device *tran_otg_get_chg(struct tran_otg_info *info)
{
	if (!info->primary_chg)
		info->primary_chg = get_charger_by_name("primary_chg");
	return info->primary_chg;
}

int tran_otg_enable_vbus(bool en)
{
	struct charger_device *chg;
	int ret = 0;

	if (!g_otg_info)
		return -ENODEV;

	mutex_lock(&g_otg_info->lock);
	chg = tran_otg_get_chg(g_otg_info);
	if (chg) {
		if (en)
			charger_dev_set_boost_current_limit(chg, 1500000);
		ret = charger_dev_enable_otg(chg, en);
	}
	if (!ret)
		g_otg_info->otg_enable = en ? 1 : 0;
	mutex_unlock(&g_otg_info->lock);
	return ret;
}
EXPORT_SYMBOL(tran_otg_enable_vbus);

int tran_get_otg_enable(void)
{
	return g_otg_info ? g_otg_info->otg_enable : 0;
}
EXPORT_SYMBOL(tran_get_otg_enable);

int tran_get_otg_hight_temp_flag(void)
{
	return g_otg_info ? g_otg_info->otg_high_temp_flag : 0;
}
EXPORT_SYMBOL(tran_get_otg_hight_temp_flag);

int tran_get_otg_plug_in(void)
{
	return g_otg_info ? g_otg_info->otg_plug_in : 0;
}
EXPORT_SYMBOL(tran_get_otg_plug_in);

void tran_set_otg_plug_in(int val)
{
	if (g_otg_info)
		g_otg_info->otg_plug_in = val;
}
EXPORT_SYMBOL(tran_set_otg_plug_in);

static ssize_t OTG_CTL_show(struct device *dev,
			    struct device_attribute *attr, char *buf)
{
	struct tran_otg_info *info = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%d\n", info ? info->otg_enable : 0);
}

static ssize_t OTG_CTL_store(struct device *dev,
			     struct device_attribute *attr,
			     const char *buf, size_t count)
{
	int val = 0;

	if (kstrtoint(buf, 10, &val) < 0)
		return -EINVAL;
	tran_otg_enable_vbus(val != 0);
	return count;
}
static DEVICE_ATTR_RW(OTG_CTL);

static ssize_t otg_debug_show(struct device *dev,
			      struct device_attribute *attr, char *buf)
{
	struct tran_otg_info *info = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%d\n", info ? info->otg_debug : 0);
}

static ssize_t otg_debug_store(struct device *dev,
			       struct device_attribute *attr,
			       const char *buf, size_t count)
{
	struct tran_otg_info *info = dev_get_drvdata(dev);
	int val = 0;

	if (!info || kstrtoint(buf, 10, &val) < 0)
		return -EINVAL;
	info->otg_debug = val;
	return count;
}
static DEVICE_ATTR_RW(otg_debug);

static struct attribute *tran_otg_attrs[] = {
	&dev_attr_OTG_CTL.attr,
	&dev_attr_otg_debug.attr,
	NULL,
};

static const struct attribute_group tran_otg_attr_group = {
	.attrs = tran_otg_attrs,
};

static int otg_ftm_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int otg_ftm_release(struct inode *inode, struct file *file)
{
	return 0;
}

static long otg_ftm_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	return 0;
}

static const struct file_operations charger_ftm_fops = {
	.owner = THIS_MODULE,
	.open = otg_ftm_open,
	.release = otg_ftm_release,
	.unlocked_ioctl = otg_ftm_ioctl,
};

static struct miscdevice tran_otg_ftm_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "tran_otg_ftm",
	.fops = &charger_ftm_fops,
};

static int tran_otg_probe(struct platform_device *pdev)
{
	struct tran_otg_info *info;
	int ret;

	info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->dev = &pdev->dev;
	mutex_init(&info->lock);
	platform_set_drvdata(pdev, info);
	g_otg_info = info;

	ret = sysfs_create_group(&pdev->dev.kobj, &tran_otg_attr_group);
	if (ret)
		dev_warn(&pdev->dev, "sysfs_create_group failed: %d\n", ret);

	ret = misc_register(&tran_otg_ftm_dev);
	if (ret)
		dev_warn(&pdev->dev, "misc_register failed: %d\n", ret);

	dev_info(&pdev->dev, "tran_otg probed\n");
	return 0;
}

static int tran_otg_remove(struct platform_device *pdev)
{
	misc_deregister(&tran_otg_ftm_dev);
	sysfs_remove_group(&pdev->dev.kobj, &tran_otg_attr_group);
	g_otg_info = NULL;
	return 0;
}

static const struct of_device_id tran_otg_of_match[] = {
	{ .compatible = "tran,otg_fun" },
	{ .compatible = "transsion,tran_otg" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_otg_of_match);

static struct platform_driver tran_otg_driver = {
	.driver = {
		.name = "tran_otg",
		.of_match_table = tran_otg_of_match,
	},
	.probe = tran_otg_probe,
	.remove = tran_otg_remove,
};

module_platform_driver(tran_otg_driver);

MODULE_DESCRIPTION("Transsion OTG Driver");
MODULE_LICENSE("GPL");
