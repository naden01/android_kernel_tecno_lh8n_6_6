// SPDX-License-Identifier: GPL-2.0
/*
 * look_around - Transsion Look Around Memory Monitor (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int look_around_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "look_around probed\n");
	return 0;
}

static int look_around_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id look_around_of_match[] = {
	{ .compatible = "transsion,look_around" },
	{ }
};
MODULE_DEVICE_TABLE(of, look_around_of_match);

static struct platform_driver look_around_driver = {
	.driver = {
		.name = "look_around",
		.of_match_table = look_around_of_match,
	},
	.probe = look_around_probe,
	.remove = look_around_remove,
};

module_platform_driver(look_around_driver);

MODULE_DESCRIPTION("Transsion Look Around Memory Monitor");
MODULE_LICENSE("GPL");
