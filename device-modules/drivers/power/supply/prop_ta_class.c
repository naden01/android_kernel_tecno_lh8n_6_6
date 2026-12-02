// SPDX-License-Identifier: GPL-2.0
/*
 * prop_ta_class - Transsion proprietary travel adapter class (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/device.h>
#include "prop_ta_class.h"

static struct class *prop_ta_class;

static void prop_ta_device_release(struct device *dev)
{
	struct prop_ta_device *ta_dev = container_of(dev, struct prop_ta_device, dev);
	kfree(ta_dev);
}

struct prop_ta_device *prop_ta_device_register(const char *name,
					       struct device *parent,
					       void *drv_data)
{
	struct prop_ta_device *ta_dev;
	int ret;

	if (!prop_ta_class)
		return ERR_PTR(-ENODEV);

	ta_dev = kzalloc(sizeof(*ta_dev), GFP_KERNEL);
	if (!ta_dev)
		return ERR_PTR(-ENOMEM);

	ta_dev->name = name;
	ta_dev->drv_data = drv_data;
	ta_dev->dev.class = prop_ta_class;
	ta_dev->dev.parent = parent;
	ta_dev->dev.release = prop_ta_device_release;
	dev_set_name(&ta_dev->dev, "%s", name);
	dev_set_drvdata(&ta_dev->dev, drv_data);

	ret = device_register(&ta_dev->dev);
	if (ret) {
		put_device(&ta_dev->dev);
		return ERR_PTR(ret);
	}
	return ta_dev;
}
EXPORT_SYMBOL_GPL(prop_ta_device_register);

void prop_ta_device_unregister(struct prop_ta_device *ta_dev)
{
	if (!IS_ERR_OR_NULL(ta_dev))
		device_unregister(&ta_dev->dev);
}
EXPORT_SYMBOL_GPL(prop_ta_device_unregister);

static int __init prop_ta_class_init(void)
{
	prop_ta_class = class_create("prop_ta");
	if (IS_ERR(prop_ta_class))
		return PTR_ERR(prop_ta_class);
	return 0;
}

static void __exit prop_ta_class_exit(void)
{
	class_destroy(prop_ta_class);
}

module_init(prop_ta_class_init);
module_exit(prop_ta_class_exit);

MODULE_DESCRIPTION("Transsion Proprietary TA Class");
MODULE_LICENSE("GPL");
