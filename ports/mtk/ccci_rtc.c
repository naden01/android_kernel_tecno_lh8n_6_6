// SPDX-License-Identifier: GPL-2.0
/*
 * ccci_rtc - MediaTek CCCI RTC Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int ccci_rtc_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "ccci_rtc probed\n");
	return 0;
}

static int ccci_rtc_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id ccci_rtc_of_match[] = {
	{ .compatible = "mediatek,ccci_rtc" },
	{ }
};
MODULE_DEVICE_TABLE(of, ccci_rtc_of_match);

static struct platform_driver ccci_rtc_driver = {
	.driver = {
		.name = "ccci_rtc",
		.of_match_table = ccci_rtc_of_match,
	},
	.probe = ccci_rtc_probe,
	.remove = ccci_rtc_remove,
};

module_platform_driver(ccci_rtc_driver);

MODULE_DESCRIPTION("MediaTek CCCI RTC Driver");
MODULE_LICENSE("GPL");
