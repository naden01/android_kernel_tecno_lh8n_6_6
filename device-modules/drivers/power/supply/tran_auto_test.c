// SPDX-License-Identifier: GPL-2.0
/*
 * tran_auto_test - Transsion charging auto test driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_auto_test_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_auto_test probed\n");
	return 0;
}

static int tran_auto_test_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_auto_test_of_match[] = {
	{ .compatible = "transsion,tran_auto_test" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_auto_test_of_match);

static struct platform_driver tran_auto_test_driver = {
	.driver = {
		.name = "tran_auto_test",
		.of_match_table = tran_auto_test_of_match,
	},
	.probe = tran_auto_test_probe,
	.remove = tran_auto_test_remove,
};

module_platform_driver(tran_auto_test_driver);

MODULE_DESCRIPTION("Transsion Charging Auto Test Driver");
MODULE_LICENSE("GPL");
