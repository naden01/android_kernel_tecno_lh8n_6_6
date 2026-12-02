// SPDX-License-Identifier: GPL-2.0
/*
 * pnpmgr - Transsion PnP Manager Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int pnpmgr_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "pnpmgr probed\n");
	return 0;
}

static int pnpmgr_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id pnpmgr_of_match[] = {
	{ .compatible = "transsion,pnpmgr" },
	{ }
};
MODULE_DEVICE_TABLE(of, pnpmgr_of_match);

static struct platform_driver pnpmgr_driver = {
	.driver = {
		.name = "pnpmgr",
		.of_match_table = pnpmgr_of_match,
	},
	.probe = pnpmgr_probe,
	.remove = pnpmgr_remove,
};

module_platform_driver(pnpmgr_driver);

MODULE_DESCRIPTION("Transsion PnP Manager Driver");
MODULE_LICENSE("GPL");
