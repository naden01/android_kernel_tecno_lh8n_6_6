// SPDX-License-Identifier: GPL-2.0
/*
 * prop_ta_class - Transsion proprietary travel adapter class (6.6 port)
 */
#include <linux/module.h>
#include <linux/device.h>
#include <linux/err.h>
#include <linux/pm.h>
#include <linux/string.h>
#include "prop_ta_class.h"

static struct class *prop_ta_class;

static int prop_ta_classdev_suspend(struct device *dev)
{
	struct prop_ta_classdev *cdev = dev_get_drvdata(dev);

	if (cdev && cdev->ops && cdev->ops->suspend)
		return cdev->ops->suspend(cdev);
	return 0;
}

static int prop_ta_classdev_resume(struct device *dev)
{
	struct prop_ta_classdev *cdev = dev_get_drvdata(dev);

	if (cdev && cdev->ops && cdev->ops->resume)
		return cdev->ops->resume(cdev);
	return 0;
}

static SIMPLE_DEV_PM_OPS(prop_ta_class_pm_ops,
			 prop_ta_classdev_suspend,
			 prop_ta_classdev_resume);

int prop_ta_classdev_register(struct device *parent,
			      struct prop_ta_classdev *cdev)
{
	if (!prop_ta_class || !cdev || !cdev->name)
		return -EINVAL;

	cdev->dev = device_create_with_groups(prop_ta_class, parent, 0, cdev,
					      cdev->groups, "%s", cdev->name);
	return PTR_ERR_OR_ZERO(cdev->dev);
}
EXPORT_SYMBOL(prop_ta_classdev_register);

void prop_ta_classdev_unregister(struct prop_ta_classdev *cdev)
{
	if (cdev && !IS_ERR_OR_NULL(cdev->dev))
		device_unregister(cdev->dev);
}
EXPORT_SYMBOL(prop_ta_classdev_unregister);

static void devm_prop_ta_classdev_release(struct device *dev, void *res)
{
	struct prop_ta_classdev **cdevp = res;

	prop_ta_classdev_unregister(*cdevp);
}

int devm_prop_ta_classdev_register(struct device *parent,
				   struct prop_ta_classdev *cdev)
{
	struct prop_ta_classdev **dr;
	int ret;

	dr = devres_alloc(devm_prop_ta_classdev_release, sizeof(*dr), GFP_KERNEL);
	if (!dr)
		return -ENOMEM;

	ret = prop_ta_classdev_register(parent, cdev);
	if (ret) {
		devres_free(dr);
		return ret;
	}

	*dr = cdev;
	devres_add(parent, dr);
	return 0;
}
EXPORT_SYMBOL(devm_prop_ta_classdev_register);

static int prop_ta_match_device_by_name(struct device *dev, const void *data)
{
	const char *name = data;
	struct prop_ta_classdev *cdev = dev_get_drvdata(dev);

	return cdev && cdev->name && strcmp(cdev->name, name) == 0;
}

struct prop_ta_classdev *prop_ta_device_get_by_name(const char *name)
{
	struct device *dev;

	if (!prop_ta_class || !name)
		return NULL;

	dev = class_find_device(prop_ta_class, NULL, name,
				prop_ta_match_device_by_name);
	return dev ? dev_get_drvdata(dev) : NULL;
}
EXPORT_SYMBOL(prop_ta_device_get_by_name);

#define DEFINE_PROP_TA_WRAPPER_1(fn, arg_t, arg_n)			\
int prop_ta_device_##fn(struct prop_ta_classdev *cdev, arg_t arg_n)	\
{									\
	if (!cdev || !cdev->ops || !cdev->ops->fn)			\
		return -ENOTSUPP;					\
	return cdev->ops->fn(cdev, arg_n);				\
}									\
EXPORT_SYMBOL(prop_ta_device_##fn)

#define DEFINE_PROP_TA_WRAPPER_2(fn, t1, a1, t2, a2)			\
int prop_ta_device_##fn(struct prop_ta_classdev *cdev, t1 a1, t2 a2)	\
{									\
	if (!cdev || !cdev->ops || !cdev->ops->fn)			\
		return -ENOTSUPP;					\
	return cdev->ops->fn(cdev, a1, a2);				\
}									\
EXPORT_SYMBOL(prop_ta_device_##fn)

DEFINE_PROP_TA_WRAPPER_2(get_verinfo, u8 *, buf, u32, len);
DEFINE_PROP_TA_WRAPPER_2(get_fwcode, u8 *, buf, u32, len);
DEFINE_PROP_TA_WRAPPER_2(get_mfinfo, u8 *, buf, u32, len);
DEFINE_PROP_TA_WRAPPER_2(get_datecode, u8 *, buf, u32, len);
DEFINE_PROP_TA_WRAPPER_1(get_min_voltage, u32 *, mv);
DEFINE_PROP_TA_WRAPPER_1(get_max_voltage, u32 *, mv);
DEFINE_PROP_TA_WRAPPER_1(get_min_current, u32 *, ma);
DEFINE_PROP_TA_WRAPPER_1(get_max_current, u32 *, ma);
DEFINE_PROP_TA_WRAPPER_1(get_output_voltage, u32 *, mv);
DEFINE_PROP_TA_WRAPPER_1(get_output_current, u32 *, ma);
DEFINE_PROP_TA_WRAPPER_1(get_status, u32 *, status);
DEFINE_PROP_TA_WRAPPER_1(get_temp1, u32 *, temp);
DEFINE_PROP_TA_WRAPPER_1(get_temp2, u32 *, temp);
DEFINE_PROP_TA_WRAPPER_1(set_output_control, u32, ctrl);
DEFINE_PROP_TA_WRAPPER_1(get_output_control_support, bool *, sup);
DEFINE_PROP_TA_WRAPPER_1(set_mode, u32, mode);
DEFINE_PROP_TA_WRAPPER_1(set_voltage, u32, mv);
DEFINE_PROP_TA_WRAPPER_1(set_current, u32, ma);
DEFINE_PROP_TA_WRAPPER_2(set_voltage_current, u32, mv, u32, ma);
DEFINE_PROP_TA_WRAPPER_2(get_output_voltage_current, u32 *, mv, u32 *, ma);
DEFINE_PROP_TA_WRAPPER_1(enable_wdt, bool, en);
DEFINE_PROP_TA_WRAPPER_1(set_wdt, u32, ms);
DEFINE_PROP_TA_WRAPPER_1(get_power_limit, u32 *, pwr_lmt);
DEFINE_PROP_TA_WRAPPER_1(get_max_power_duration, u32 *, dur);

int prop_ta_device_authentication(struct prop_ta_classdev *cdev)
{
	if (!cdev || !cdev->ops || !cdev->ops->authentication)
		return -ENOTSUPP;
	return cdev->ops->authentication(cdev);
}
EXPORT_SYMBOL(prop_ta_device_authentication);

static int __init prop_ta_class_init(void)
{
	prop_ta_class = class_create("prop_ta");
	if (IS_ERR(prop_ta_class))
		return PTR_ERR(prop_ta_class);
	prop_ta_class->pm = &prop_ta_class_pm_ops;
	return 0;
}

static void __exit prop_ta_class_exit(void)
{
	class_destroy(prop_ta_class);
}

subsys_initcall(prop_ta_class_init);
module_exit(prop_ta_class_exit);

MODULE_DESCRIPTION("Transsion Proprietary Travel Adapter Class");
MODULE_LICENSE("GPL");
