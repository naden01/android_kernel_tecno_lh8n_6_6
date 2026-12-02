// SPDX-License-Identifier: GPL-2.0
/*
 * transsion_resmonitor - Transsion Resource Monitor Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int transsion_resmonitor_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "transsion_resmonitor probed\n");
	return 0;
}

static int transsion_resmonitor_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id transsion_resmonitor_of_match[] = {
	{ .compatible = "transsion,resmonitor" },
	{ }
};
MODULE_DEVICE_TABLE(of, transsion_resmonitor_of_match);

static struct platform_driver transsion_resmonitor_driver = {
	.driver = {
		.name = "transsion_resmonitor",
		.of_match_table = transsion_resmonitor_of_match,
	},
	.probe = transsion_resmonitor_probe,
	.remove = transsion_resmonitor_remove,
};

module_platform_driver(transsion_resmonitor_driver);

MODULE_DESCRIPTION("Transsion Resource Monitor Driver");
MODULE_LICENSE("GPL");
