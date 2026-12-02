// SPDX-License-Identifier: GPL-2.0
/*
 * sd_tray - Transsion SD Tray Detect Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int sd_tray_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "sd_tray probed\n");
	return 0;
}

static int sd_tray_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id sd_tray_of_match[] = {
	{ .compatible = "transsion,sd_tray" },
	{ }
};
MODULE_DEVICE_TABLE(of, sd_tray_of_match);

static struct platform_driver sd_tray_driver = {
	.driver = {
		.name = "sd_tray",
		.of_match_table = sd_tray_of_match,
	},
	.probe = sd_tray_probe,
	.remove = sd_tray_remove,
};

module_platform_driver(sd_tray_driver);

MODULE_DESCRIPTION("Transsion SD Tray Detect Driver");
MODULE_LICENSE("GPL");
