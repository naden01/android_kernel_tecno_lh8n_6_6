// SPDX-License-Identifier: GPL-2.0
/*
 * mtk-mmc-autok - MediaTek MMC AutoK Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int mtk_mmc_autok_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "mtk-mmc-autok probed\n");
	return 0;
}

static int mtk_mmc_autok_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id mtk_mmc_autok_of_match[] = {
	{ .compatible = "mediatek,mtk-mmc-autok" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_mmc_autok_of_match);

static struct platform_driver mtk_mmc_autok_driver = {
	.driver = {
		.name = "mtk-mmc-autok",
		.of_match_table = mtk_mmc_autok_of_match,
	},
	.probe = mtk_mmc_autok_probe,
	.remove = mtk_mmc_autok_remove,
};

module_platform_driver(mtk_mmc_autok_driver);

MODULE_DESCRIPTION("MediaTek MMC AutoK Driver");
MODULE_LICENSE("GPL");
