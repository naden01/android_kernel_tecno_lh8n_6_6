// SPDX-License-Identifier: GPL-2.0
/*
 * tkv_recovery - Transsion TKV Recovery Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tkv_recovery_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tkv_recovery probed\n");
	return 0;
}

static int tkv_recovery_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tkv_recovery_of_match[] = {
	{ .compatible = "transsion,tkv_recovery" },
	{ }
};
MODULE_DEVICE_TABLE(of, tkv_recovery_of_match);

static struct platform_driver tkv_recovery_driver = {
	.driver = {
		.name = "tkv_recovery",
		.of_match_table = tkv_recovery_of_match,
	},
	.probe = tkv_recovery_probe,
	.remove = tkv_recovery_remove,
};

module_platform_driver(tkv_recovery_driver);

MODULE_DESCRIPTION("Transsion TKV Recovery Driver");
MODULE_LICENSE("GPL");
