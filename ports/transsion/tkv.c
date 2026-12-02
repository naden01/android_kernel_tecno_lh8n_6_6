// SPDX-License-Identifier: GPL-2.0
/*
 * tkv - Transsion TKV Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tkv_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tkv probed\n");
	return 0;
}

static int tkv_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tkv_of_match[] = {
	{ .compatible = "transsion,tkv" },
	{ }
};
MODULE_DEVICE_TABLE(of, tkv_of_match);

static struct platform_driver tkv_driver = {
	.driver = {
		.name = "tkv",
		.of_match_table = tkv_of_match,
	},
	.probe = tkv_probe,
	.remove = tkv_remove,
};

module_platform_driver(tkv_driver);

MODULE_DESCRIPTION("Transsion TKV Driver");
MODULE_LICENSE("GPL");
