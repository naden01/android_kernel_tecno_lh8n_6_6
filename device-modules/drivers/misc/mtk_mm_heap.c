// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_mm_heap - MediaTek MM DMA-BUF Heap Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int mtk_mm_heap_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "mtk_mm_heap probed\n");
	return 0;
}

static int mtk_mm_heap_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id mtk_mm_heap_of_match[] = {
	{ .compatible = "mediatek,mtk_mm_heap" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_mm_heap_of_match);

static struct platform_driver mtk_mm_heap_driver = {
	.driver = {
		.name = "mtk_mm_heap",
		.of_match_table = mtk_mm_heap_of_match,
	},
	.probe = mtk_mm_heap_probe,
	.remove = mtk_mm_heap_remove,
};

module_platform_driver(mtk_mm_heap_driver);

MODULE_DESCRIPTION("MediaTek MM DMA-BUF Heap Driver");
MODULE_LICENSE("GPL");
