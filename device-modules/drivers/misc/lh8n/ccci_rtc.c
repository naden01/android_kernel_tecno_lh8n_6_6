// SPDX-License-Identifier: GPL-2.0
/*
 * ccci_rtc - MediaTek CCCI RTC Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int crystal_exist_status = 1;
unsigned int ccci_debug_enable;
EXPORT_SYMBOL(ccci_debug_enable);

int mtk_crystal_exist_status(void)
{
	return crystal_exist_status;
}
EXPORT_SYMBOL(mtk_crystal_exist_status);

static int ccci_rtc_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	u32 val = 1;

	if (np && !of_property_read_u32(np, "crystal_exist", &val))
		crystal_exist_status = val ? 1 : 0;

	dev_info(&pdev->dev, "ccci_rtc probed (crystal_exist=%d)\n",
		 crystal_exist_status);
	return 0;
}

static int ccci_rtc_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id ccci_rtc_of_match[] = {
	{ .compatible = "mediatek,md_ccci_rtc" },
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
