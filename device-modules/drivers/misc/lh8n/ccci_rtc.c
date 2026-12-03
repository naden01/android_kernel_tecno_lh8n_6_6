// SPDX-License-Identifier: GPL-2.0
/*
 * ccci_rtc - MediaTek CCCI RTC Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/nvmem-consumer.h>

static int crystal_exist_status = 1;

int mtk_crystal_exist_status(void)
{
	return crystal_exist_status;
}
EXPORT_SYMBOL(mtk_crystal_exist_status);

static int ccci_rtc_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	struct nvmem_cell *cell;
	u8 *buf;
	size_t len = 0;
	u32 val = 1;

	cell = nvmem_cell_get(&pdev->dev, "external-32k");
	if (!IS_ERR(cell)) {
		buf = nvmem_cell_read(cell, &len);
		nvmem_cell_put(cell);
		if (!IS_ERR(buf)) {
			if (len > 0)
				crystal_exist_status = buf[0] ? 1 : 0;
			kfree(buf);
		}
	} else if (PTR_ERR(cell) == -EPROBE_DEFER) {
		return -EPROBE_DEFER;
	} else if (np && !of_property_read_u32(np, "crystal_exist", &val)) {
		crystal_exist_status = val ? 1 : 0;
	}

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
