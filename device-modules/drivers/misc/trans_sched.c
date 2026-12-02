// SPDX-License-Identifier: GPL-2.0
/*
 * trans_sched - Transsion Scheduler Extension Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int trans_sched_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "trans_sched probed\n");
	return 0;
}

static int trans_sched_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id trans_sched_of_match[] = {
	{ .compatible = "transsion,trans_sched" },
	{ }
};
MODULE_DEVICE_TABLE(of, trans_sched_of_match);

static struct platform_driver trans_sched_driver = {
	.driver = {
		.name = "trans_sched",
		.of_match_table = trans_sched_of_match,
	},
	.probe = trans_sched_probe,
	.remove = trans_sched_remove,
};

module_platform_driver(trans_sched_driver);

MODULE_DESCRIPTION("Transsion Scheduler Extension Driver");
MODULE_LICENSE("GPL");
