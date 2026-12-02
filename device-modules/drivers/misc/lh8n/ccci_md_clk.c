// SPDX-License-Identifier: GPL-2.0
/*
 * ccci_md_clk - MediaTek CCCI Modem Clock Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int ccci_md_clk_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "ccci_md_clk probed\n");
	return 0;
}

static int ccci_md_clk_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id ccci_md_clk_of_match[] = {
	{ .compatible = "mediatek,ccci_md_clk" },
	{ }
};
MODULE_DEVICE_TABLE(of, ccci_md_clk_of_match);

static struct platform_driver ccci_md_clk_driver = {
	.driver = {
		.name = "ccci_md_clk",
		.of_match_table = ccci_md_clk_of_match,
	},
	.probe = ccci_md_clk_probe,
	.remove = ccci_md_clk_remove,
};

module_platform_driver(ccci_md_clk_driver);

MODULE_DESCRIPTION("MediaTek CCCI Modem Clock Driver");
MODULE_LICENSE("GPL");
