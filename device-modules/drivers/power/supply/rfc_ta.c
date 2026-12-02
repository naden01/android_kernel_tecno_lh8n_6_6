// SPDX-License-Identifier: GPL-2.0
/*
 * rfc_ta - Transsion RFC travel adapter driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include "prop_ta_class.h"

struct rfc_ta_data {
	struct prop_ta_device *ta_dev;
};

static int rfc_ta_probe(struct platform_device *pdev)
{
	struct rfc_ta_data *data;

	data = devm_kzalloc(&pdev->dev, sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->ta_dev = prop_ta_device_register("rfc_ta", &pdev->dev, data);
	if (IS_ERR(data->ta_dev))
		return PTR_ERR(data->ta_dev);

	platform_set_drvdata(pdev, data);
	return 0;
}

static int rfc_ta_remove(struct platform_device *pdev)
{
	struct rfc_ta_data *data = platform_get_drvdata(pdev);

	prop_ta_device_unregister(data->ta_dev);
	return 0;
}

static const struct of_device_id rfc_ta_of_match[] = {
	{ .compatible = "transsion,rfc_ta" },
	{ }
};
MODULE_DEVICE_TABLE(of, rfc_ta_of_match);

static struct platform_driver rfc_ta_driver = {
	.driver = {
		.name = "rfc_ta",
		.of_match_table = rfc_ta_of_match,
	},
	.probe = rfc_ta_probe,
	.remove = rfc_ta_remove,
};

module_platform_driver(rfc_ta_driver);

MODULE_DESCRIPTION("Transsion RFC Travel Adapter Driver");
MODULE_LICENSE("GPL");
