// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_tc30 - Transsion TC3.0 charging driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int mtk_tran_tc30_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "mtk_tran_tc30 probed\n");
	return 0;
}

static int mtk_tran_tc30_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id mtk_tran_tc30_of_match[] = {
	{ .compatible = "transsion,mtk_tran_tc30" },
	{ }
};
MODULE_DEVICE_TABLE(of, mtk_tran_tc30_of_match);

static struct platform_driver mtk_tran_tc30_driver = {
	.driver = {
		.name = "mtk_tran_tc30",
		.of_match_table = mtk_tran_tc30_of_match,
	},
	.probe = mtk_tran_tc30_probe,
	.remove = mtk_tran_tc30_remove,
};

module_platform_driver(mtk_tran_tc30_driver);

MODULE_DESCRIPTION("Transsion TC3.0 Charging Driver");
MODULE_LICENSE("GPL");
