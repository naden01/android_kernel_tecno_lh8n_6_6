// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_hvdcp20 - Transsion/MediaTek HVDCP 2.0 Charging Algorithm (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/device.h>

static int hvdcp20_enable = 1;

static ssize_t enable_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	return sysfs_emit(buf, "%d\n", hvdcp20_enable);
}

static ssize_t enable_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	int val = 0;

	if (kstrtoint(buf, 0, &val) == 0)
		hvdcp20_enable = val ? 1 : 0;
	return count;
}

static DEVICE_ATTR_RW(enable);

static int mtk_tran_hvdcp20_probe(struct platform_device *pdev)
{
	int ret;

	ret = device_create_file(&pdev->dev, &dev_attr_enable);
	if (ret)
		dev_warn(&pdev->dev, "device_create_file failed: %d\n", ret);
	dev_info(&pdev->dev, "mtk_tran_hvdcp20 probed\n");
	return 0;
}

static int mtk_tran_hvdcp20_remove(struct platform_device *pdev)
{
	device_remove_file(&pdev->dev, &dev_attr_enable);
	return 0;
}

static const struct of_device_id mtk_tran_hvdcp20_of_match[] = {
	{ .compatible = "mediatek,charger,hvdcp20" },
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

MODULE_DESCRIPTION("Transsion MediaTek HVDCP2.0 Charging Driver");
MODULE_LICENSE("GPL");
