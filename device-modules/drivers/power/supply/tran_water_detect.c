// SPDX-License-Identifier: GPL-2.0
/*
 * tran_water_detect - Transsion USB Water Detection Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/mutex.h>
#include "tran_common_class.h"

struct tran_water_detect_info {
	struct platform_device *pdev;
	struct device *dev;
	struct tran_device *tran_dev;
	struct mutex lock;
	u32 polling_interval;
	int scheme;
	int water_status;
};

static int water_detect_get_prop(struct tran_device *tran_dev,
				 enum tran_common_prop prop,
				 union com_propval *val)
{
	struct tran_water_detect_info *info = tran_dev_get_drvdata(tran_dev);

	if (!info || !val)
		return -EINVAL;
	if (prop != TRAN_PROP_WD_CMD)
		return -EINVAL;

	mutex_lock(&info->lock);
	val->intval = info->water_status;
	mutex_unlock(&info->lock);
	return 0;
}

static int water_detect_set_prop(struct tran_device *tran_dev,
				 enum tran_common_prop prop,
				 const union com_propval *val)
{
	struct tran_water_detect_info *info = tran_dev_get_drvdata(tran_dev);

	if (!info || !val)
		return -EINVAL;
	if (prop != TRAN_PROP_WD_CMD)
		return -EINVAL;

	mutex_lock(&info->lock);
	info->water_status = val->intval;
	mutex_unlock(&info->lock);
	return 0;
}

static const struct tran_ops water_detect_ops = {
	.get_prop = water_detect_get_prop,
	.set_prop = water_detect_set_prop,
};

static int water_detect_probe(struct platform_device *pdev)
{
	struct tran_water_detect_info *info;
	struct device_node *np = pdev->dev.of_node;

	info = devm_kzalloc(&pdev->dev, sizeof(*info), GFP_KERNEL);
	if (!info)
		return -ENOMEM;

	info->pdev = pdev;
	info->dev = &pdev->dev;
	info->polling_interval = 5;
	info->scheme = 0;
	mutex_init(&info->lock);
	platform_set_drvdata(pdev, info);

	if (np) {
		of_property_read_u32(np, "polling_interval", &info->polling_interval);
		of_property_read_u32(np, "scheme", &info->scheme);
	}

	info->tran_dev = tran_device_register("water_detect", &pdev->dev, info,
					      &water_detect_ops, NULL);
	if (IS_ERR(info->tran_dev)) {
		dev_warn(&pdev->dev, "tran_device_register failed: %ld\n",
			 PTR_ERR(info->tran_dev));
		info->tran_dev = NULL;
	}

	dev_info(&pdev->dev, "tran_water_detect probed (scheme=%d, interval=%u)\n",
		 info->scheme, info->polling_interval);
	return 0;
}

static int water_detect_remove(struct platform_device *pdev)
{
	struct tran_water_detect_info *info = platform_get_drvdata(pdev);

	if (info && info->tran_dev)
		tran_device_unregister(info->tran_dev);
	return 0;
}

static const struct of_device_id tran_water_detect_of_match[] = {
	{ .compatible = "transsion, water_detect" },
	{ .compatible = "transsion,water_detect" },
	{ .compatible = "transsion,_water_detect" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_water_detect_of_match);

static struct platform_driver tran_water_detect_driver = {
	.driver = {
		.name = "tran_water_detect",
		.of_match_table = tran_water_detect_of_match,
	},
	.probe = water_detect_probe,
	.remove = water_detect_remove,
};

module_platform_driver(tran_water_detect_driver);

MODULE_DESCRIPTION("Transsion WATER DETECTION FUNCTION");
MODULE_LICENSE("GPL");
