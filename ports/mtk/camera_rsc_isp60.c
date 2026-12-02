// SPDX-License-Identifier: GPL-2.0
/*
 * camera_rsc_isp60 - Mediatek ISP60 RSC Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>

static int camera_rsc_isp60_probe(struct platform_device *pdev)
{
	dev_info(&pdev->dev, "camera_rsc_isp60 probed\n");
	return 0;
}

static int camera_rsc_isp60_remove(struct platform_device *pdev)
{
	return 0;
}

static const struct of_device_id camera_rsc_isp60_of_match[] = {
	{ .compatible = "mediatek,rsc" },
	{ }
};
MODULE_DEVICE_TABLE(of, camera_rsc_isp60_of_match);

static struct platform_driver camera_rsc_isp60_driver = {
	.driver = {
		.name = "camera_rsc_isp60",
		.of_match_table = camera_rsc_isp60_of_match,
	},
	.probe = camera_rsc_isp60_probe,
	.remove = camera_rsc_isp60_remove,
};

module_platform_driver(camera_rsc_isp60_driver);

MODULE_DESCRIPTION("Mediatek ISP60 RSC Driver");
MODULE_LICENSE("GPL");
