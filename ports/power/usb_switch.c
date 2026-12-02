// SPDX-License-Identifier: GPL-2.0
/*
 * usb_switch - Transsion USB Switch Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int usb_switch_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "usb_switch probed\n");
	return 0;
}

static int usb_switch_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id usb_switch_of_match[] = {
	{ .compatible = "transsion,usb_switch" },
	{ }
};
MODULE_DEVICE_TABLE(of, usb_switch_of_match);

static struct platform_driver usb_switch_driver = {
	.driver = {
		.name = "usb_switch",
		.of_match_table = usb_switch_of_match,
	},
	.probe = usb_switch_probe,
	.remove = usb_switch_remove,
};

module_platform_driver(usb_switch_driver);

MODULE_DESCRIPTION("Transsion USB Switch Driver");
MODULE_LICENSE("GPL");
