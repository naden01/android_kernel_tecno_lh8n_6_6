// SPDX-License-Identifier: GPL-2.0
/*
 * tran_chg - Transsion charging manager driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_chg_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_chg probed\n");
	return 0;
}

static int tran_chg_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_chg_of_match[] = {
	{ .compatible = "transsion,tran_chg" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_chg_of_match);

static struct platform_driver tran_chg_driver = {
	.driver = {
		.name = "tran_chg",
		.of_match_table = tran_chg_of_match,
	},
	.probe = tran_chg_probe,
	.remove = tran_chg_remove,
};

module_platform_driver(tran_chg_driver);

MODULE_DESCRIPTION("Transsion Charging Manager Driver");
MODULE_LICENSE("GPL");
