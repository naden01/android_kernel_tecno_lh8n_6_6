// SPDX-License-Identifier: GPL-2.0
/*
 * tran_fre - Transsion Frame Rate Engine Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_fre_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_fre probed\n");
	return 0;
}

static int tran_fre_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_fre_of_match[] = {
	{ .compatible = "transsion,tran_fre" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_fre_of_match);

static struct platform_driver tran_fre_driver = {
	.driver = {
		.name = "tran_fre",
		.of_match_table = tran_fre_of_match,
	},
	.probe = tran_fre_probe,
	.remove = tran_fre_remove,
};

module_platform_driver(tran_fre_driver);

MODULE_DESCRIPTION("Transsion Frame Rate Engine Driver");
MODULE_LICENSE("GPL");
