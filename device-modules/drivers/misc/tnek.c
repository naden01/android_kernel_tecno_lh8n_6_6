// SPDX-License-Identifier: GPL-2.0
/*
 * tnek - Transsion TNEK Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tnek_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tnek probed\n");
	return 0;
}

static int tnek_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tnek_of_match[] = {
	{ .compatible = "transsion,tnek" },
	{ }
};
MODULE_DEVICE_TABLE(of, tnek_of_match);

static struct platform_driver tnek_driver = {
	.driver = {
		.name = "tnek",
		.of_match_table = tnek_of_match,
	},
	.probe = tnek_probe,
	.remove = tnek_remove,
};

module_platform_driver(tnek_driver);

MODULE_DESCRIPTION("Transsion TNEK Driver");
MODULE_LICENSE("GPL");
