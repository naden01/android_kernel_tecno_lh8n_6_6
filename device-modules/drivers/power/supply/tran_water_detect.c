// SPDX-License-Identifier: GPL-2.0
/*
 * tran_water_detect - Transsion USB port water/moisture detection (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int tran_water_detect_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "tran_water_detect probed\n");
	return 0;
}

static int tran_water_detect_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id tran_water_detect_of_match[] = {
	{ .compatible = "transsion,tran_water_detect" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_water_detect_of_match);

static struct platform_driver tran_water_detect_driver = {
	.driver = {
		.name = "tran_water_detect",
		.of_match_table = tran_water_detect_of_match,
	},
	.probe = tran_water_detect_probe,
	.remove = tran_water_detect_remove,
};

module_platform_driver(tran_water_detect_driver);

MODULE_DESCRIPTION("Transsion Water Detection Driver");
MODULE_LICENSE("GPL");
