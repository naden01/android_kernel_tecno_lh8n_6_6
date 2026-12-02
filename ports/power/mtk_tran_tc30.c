// SPDX-License-Identifier: GPL-2.0
/*
 * mtk_tran_tc30 - Transsion/MediaTek TC3.0 Charging Algorithm (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/device.h>
#include <linux/gpio/consumer.h>

static int tc30_enable = 1;
static struct gpio_desc *tc30_gpio;

static ssize_t enable_show(struct device *dev, struct device_attribute *attr,
			   char *buf)
{
	return sysfs_emit(buf, "%d\n", tc30_enable);
}

static ssize_t enable_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	int val = 0;

	if (kstrtoint(buf, 0, &val) == 0) {
		tc30_enable = val ? 1 : 0;
		if (tc30_gpio)
			gpiod_set_value_cansleep(tc30_gpio, tc30_enable);
	}
	return count;
}

static DEVICE_ATTR_RW(enable);

static int mtk_tran_tc30_probe(struct platform_device *pdev)
{
	int ret;

	tc30_gpio = devm_gpiod_get_optional(&pdev->dev, "tc30", GPIOD_OUT_LOW);
	if (IS_ERR(tc30_gpio)) {
		dev_warn(&pdev->dev, "tc30 gpio optional get err: %ld\n",
			 PTR_ERR(tc30_gpio));
		tc30_gpio = NULL;
	}
	ret = device_create_file(&pdev->dev, &dev_attr_enable);
	if (ret)
		dev_warn(&pdev->dev, "device_create_file failed: %d\n", ret);
	dev_info(&pdev->dev, "mtk_tran_tc30 probed\n");
	return 0;
}

static int mtk_tran_tc30_remove(struct platform_device *pdev)
{
	device_remove_file(&pdev->dev, &dev_attr_enable);
	return 0;
}

static const struct of_device_id mtk_tran_tc30_of_match[] = {
	{ .compatible = "mediatek,charger,tc30" },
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

MODULE_DESCRIPTION("Transsion MediaTek TC3.0 Charging Driver");
MODULE_LICENSE("GPL");
