// SPDX-License-Identifier: GPL-2.0
/*
 * tran_perf_util - Transsion Performance Util Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_perf_util_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_perf_util probed\n");
	return 0;
}

static int tran_perf_util_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_perf_util_of_match[] = {
	{ .compatible = "transsion,tran_perf_util" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_perf_util_of_match);

static struct platform_driver tran_perf_util_driver = {
	.driver = {
		.name = "tran_perf_util",
		.of_match_table = tran_perf_util_of_match,
	},
	.probe = tran_perf_util_probe,
	.remove = tran_perf_util_remove,
};

module_platform_driver(tran_perf_util_driver);

MODULE_DESCRIPTION("Transsion Performance Util Driver");
MODULE_LICENSE("GPL");
