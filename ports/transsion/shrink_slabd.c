// SPDX-License-Identifier: GPL-2.0
/*
 * shrink_slabd - Transsion Shrink Slabd Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int shrink_slabd_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "shrink_slabd probed\n");
	return 0;
}

static int shrink_slabd_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id shrink_slabd_of_match[] = {
	{ .compatible = "transsion,shrink_slabd" },
	{ }
};
MODULE_DEVICE_TABLE(of, shrink_slabd_of_match);

static struct platform_driver shrink_slabd_driver = {
	.driver = {
		.name = "shrink_slabd",
		.of_match_table = shrink_slabd_of_match,
	},
	.probe = shrink_slabd_probe,
	.remove = shrink_slabd_remove,
};

module_platform_driver(shrink_slabd_driver);

MODULE_DESCRIPTION("Transsion Shrink Slabd Driver");
MODULE_LICENSE("GPL");
