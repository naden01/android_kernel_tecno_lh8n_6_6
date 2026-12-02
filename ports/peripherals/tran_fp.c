// SPDX-License-Identifier: GPL-2.0
/*
 * tran_fp - Transsion fingerprint SPI/TEE driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_fp_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_fp probed\n");
	return 0;
}

static int tran_fp_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_fp_of_match[] = {
	{ .compatible = "transsion,tran_fp" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_fp_of_match);

static struct platform_driver tran_fp_driver = {
	.driver = {
		.name = "tran_fp",
		.of_match_table = tran_fp_of_match,
	},
	.probe = tran_fp_probe,
	.remove = tran_fp_remove,
};

module_platform_driver(tran_fp_driver);

MODULE_DESCRIPTION("Transsion Fingerprint Driver");
MODULE_LICENSE("GPL");
