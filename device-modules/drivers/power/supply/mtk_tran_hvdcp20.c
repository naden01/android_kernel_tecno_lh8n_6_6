// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_hvdcp20 - Transsion HVDCP 2.0 charging driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int mtk_tran_hvdcp20_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "mtk_tran_hvdcp20 probed\n");
	return 0;
}

static int mtk_tran_hvdcp20_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id mtk_tran_hvdcp20_of_match[] = {
	{ .compatible = "transsion,mtk_tran_hvdcp20" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_tran_hvdcp20_of_match);

static struct platform_driver mtk_tran_hvdcp20_driver = {
	.driver = {
		.name = "mtk_tran_hvdcp20",
		.of_match_table = mtk_tran_hvdcp20_of_match,
	},
	.probe = mtk_tran_hvdcp20_probe,
	.remove = mtk_tran_hvdcp20_remove,
};

module_platform_driver(mtk_tran_hvdcp20_driver);

MODULE_DESCRIPTION("Transsion HVDCP 2.0 Driver");
MODULE_LICENSE("GPL");
