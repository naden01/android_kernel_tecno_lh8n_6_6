// SPDX-License-Identifier: GPL-2.0
/*
 * tran_rhi - Transsion RHI Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_rhi_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_rhi probed\n");
	return 0;
}

static int tran_rhi_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_rhi_of_match[] = {
	{ .compatible = "transsion,tran_rhi" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_rhi_of_match);

static struct platform_driver tran_rhi_driver = {
	.driver = {
		.name = "tran_rhi",
		.of_match_table = tran_rhi_of_match,
	},
	.probe = tran_rhi_probe,
	.remove = tran_rhi_remove,
};

module_platform_driver(tran_rhi_driver);

MODULE_DESCRIPTION("Transsion RHI Driver");
MODULE_LICENSE("GPL");
