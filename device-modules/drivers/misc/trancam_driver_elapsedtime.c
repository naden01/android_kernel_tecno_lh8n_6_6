// SPDX-License-Identifier: GPL-2.0
/*
 * trancam_driver_elapsedtime - Transsion Camera Elapsed Time Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int trancam_driver_elapsedtime_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "trancam_driver_elapsedtime probed\n");
	return 0;
}

static int trancam_driver_elapsedtime_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id trancam_driver_elapsedtime_of_match[] = {
	{ .compatible = "transsion,trancam_elapsedtime" },
	{ }
};
MODULE_DEVICE_TABLE(of, trancam_driver_elapsedtime_of_match);

static struct platform_driver trancam_driver_elapsedtime_driver = {
	.driver = {
		.name = "trancam_driver_elapsedtime",
		.of_match_table = trancam_driver_elapsedtime_of_match,
	},
	.probe = trancam_driver_elapsedtime_probe,
	.remove = trancam_driver_elapsedtime_remove,
};

module_platform_driver(trancam_driver_elapsedtime_driver);

MODULE_DESCRIPTION("Transsion Camera Elapsed Time Driver");
MODULE_LICENSE("GPL");
