// SPDX-License-Identifier: GPL-2.0
/*
 * pca_rfc_ta - Transsion PCA RFC travel adapter driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include "prop_ta_class.h"

struct pca_rfc_ta_data {
	struct prop_ta_device *ta_dev;
};

static int pca_rfc_ta_probe(struct platform_device *pdev)
{
	struct pca_rfc_ta_data *data;

	data = devm_kzalloc(&pdev->dev, sizeof(*data), GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data->ta_dev = prop_ta_device_register("pca_rfc_ta", &pdev->dev, data);
	if (IS_ERR(data->ta_dev))
		return PTR_ERR(data->ta_dev);

	platform_set_drvdata(pdev, data);
	return 0;
}

static int pca_rfc_ta_remove(struct platform_device *pdev)
{
	struct pca_rfc_ta_data *data = platform_get_drvdata(pdev);

	prop_ta_device_unregister(data->ta_dev);
	return 0;
}

static const struct of_device_id pca_rfc_ta_of_match[] = {
	{ .compatible = "transsion,pca_rfc_ta" },
	{ }
};
MODULE_DEVICE_TABLE(of, pca_rfc_ta_of_match);

static struct platform_driver pca_rfc_ta_driver = {
	.driver = {
		.name = "pca_rfc_ta",
		.of_match_table = pca_rfc_ta_of_match,
	},
	.probe = pca_rfc_ta_probe,
	.remove = pca_rfc_ta_remove,
};

module_platform_driver(pca_rfc_ta_driver);

MODULE_DESCRIPTION("Transsion PCA RFC Travel Adapter Driver");
MODULE_LICENSE("GPL");
