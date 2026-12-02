// SPDX-License-Identifier: GPL-2.0
/*
 * tran_battery_aging - Transsion Battery Aging Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_battery_aging_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_battery_aging probed\n");
	return 0;
}

static int tran_battery_aging_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_battery_aging_of_match[] = {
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
