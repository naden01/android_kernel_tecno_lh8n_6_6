// SPDX-License-Identifier: GPL-2.0
/*
 * tran_otg - Transsion OTG Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_otg_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_otg probed\n");
	return 0;
}

static int tran_otg_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_otg_of_match[] = {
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
