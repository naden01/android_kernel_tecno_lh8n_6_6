// SPDX-License-Identifier: GPL-2.0
/*
 * camera_rsc_isp60 - MediaTek Camera RSC ISP60 Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/pm.h>

static unsigned int egn_debug;
module_param(egn_debug, uint, 0644);
MODULE_PARM_DESC(egn_debug, "activates debug info");

int register_requests(void *req)
{
	return 0;
}
EXPORT_SYMBOL(register_requests);

int unregister_requests(void *req)
{
	return 0;
}
EXPORT_SYMBOL(unregister_requests);

int set_engine_ops(void *ops)
{
	return 0;
}
EXPORT_SYMBOL(set_engine_ops);

int request_running(void)
{
	return 0;
}
EXPORT_SYMBOL(request_running);

int enque_request(void *req)
{
	return 0;
}
EXPORT_SYMBOL(enque_request);

int deque_request(void *req)
{
	return 0;
}
EXPORT_SYMBOL(deque_request);

void request_dump(void)
{
}
EXPORT_SYMBOL(request_dump);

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
	{ .compatible = "mediatek,camera_rsc_isp60" },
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

MODULE_DESCRIPTION("MediaTek Camera RSC ISP60 Driver");
MODULE_LICENSE("GPL");
