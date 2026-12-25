/* SPDX-License-Identifier: GPL-2.0 */
/*
 * prop_ta_class - Transsion proprietary travel adapter class (6.6 port)
 */
#ifndef __PROP_TA_CLASS_H__
#define __PROP_TA_CLASS_H__

#include <linux/device.h>
#include <linux/types.h>

struct prop_ta_classdev;

struct prop_ta_ops {
	int (*get_verinfo)(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
	int (*get_fwcode)(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
	int (*get_mfinfo)(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
	int (*get_datecode)(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
	int (*get_min_voltage)(struct prop_ta_classdev *cdev, u32 *mv);
	int (*get_max_voltage)(struct prop_ta_classdev *cdev, u32 *mv);
	int (*get_min_current)(struct prop_ta_classdev *cdev, u32 *ma);
	int (*get_max_current)(struct prop_ta_classdev *cdev, u32 *ma);
	int (*get_output_voltage)(struct prop_ta_classdev *cdev, u32 *mv);
	int (*get_output_current)(struct prop_ta_classdev *cdev, u32 *ma);
	int (*get_status)(struct prop_ta_classdev *cdev, u32 *status);
	int (*get_temp1)(struct prop_ta_classdev *cdev, u32 *temp);
	int (*get_temp2)(struct prop_ta_classdev *cdev, u32 *temp);
	int (*set_output_control)(struct prop_ta_classdev *cdev, u32 ctrl);
	int (*get_output_control_support)(struct prop_ta_classdev *cdev, bool *sup);
	int (*set_mode)(struct prop_ta_classdev *cdev, u32 mode);
	int (*set_voltage)(struct prop_ta_classdev *cdev, u32 mv);
	int (*set_current)(struct prop_ta_classdev *cdev, u32 ma);
	int (*suspend)(struct prop_ta_classdev *cdev);
	int (*resume)(struct prop_ta_classdev *cdev);
	int (*set_voltage_current)(struct prop_ta_classdev *cdev, u32 mv, u32 ma);
	int (*get_output_voltage_current)(struct prop_ta_classdev *cdev, u32 *mv, u32 *ma);
	int (*authentication)(struct prop_ta_classdev *cdev);
	int (*enable_wdt)(struct prop_ta_classdev *cdev, bool en);
	int (*set_wdt)(struct prop_ta_classdev *cdev, u32 ms);
	int (*get_power_limit)(struct prop_ta_classdev *cdev, u32 *pwr_lmt);
	int (*get_max_power_duration)(struct prop_ta_classdev *cdev, u32 *dur);
};

struct prop_ta_classdev {
	const char *name;
	struct device *dev;
	const struct prop_ta_ops *ops;
	const struct attribute_group **groups;
};

int prop_ta_classdev_register(struct device *parent,
			      struct prop_ta_classdev *cdev);
void prop_ta_classdev_unregister(struct prop_ta_classdev *cdev);
int devm_prop_ta_classdev_register(struct device *parent,
				   struct prop_ta_classdev *cdev);
struct prop_ta_classdev *prop_ta_device_get_by_name(const char *name);

int prop_ta_device_get_verinfo(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
int prop_ta_device_get_fwcode(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
int prop_ta_device_get_mfinfo(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
int prop_ta_device_get_datecode(struct prop_ta_classdev *cdev, u8 *buf, u32 len);
int prop_ta_device_get_min_voltage(struct prop_ta_classdev *cdev, u32 *mv);
int prop_ta_device_get_max_voltage(struct prop_ta_classdev *cdev, u32 *mv);
int prop_ta_device_get_min_current(struct prop_ta_classdev *cdev, u32 *ma);
int prop_ta_device_get_max_current(struct prop_ta_classdev *cdev, u32 *ma);
int prop_ta_device_get_output_voltage(struct prop_ta_classdev *cdev, u32 *mv);
int prop_ta_device_get_output_current(struct prop_ta_classdev *cdev, u32 *ma);
int prop_ta_device_get_status(struct prop_ta_classdev *cdev, u32 *status);
int prop_ta_device_get_temp1(struct prop_ta_classdev *cdev, u32 *temp);
int prop_ta_device_get_temp2(struct prop_ta_classdev *cdev, u32 *temp);
int prop_ta_device_set_output_control(struct prop_ta_classdev *cdev, u32 ctrl);
int prop_ta_device_get_output_control_support(struct prop_ta_classdev *cdev,
					      bool *sup);
int prop_ta_device_set_mode(struct prop_ta_classdev *cdev, u32 mode);
int prop_ta_device_set_voltage(struct prop_ta_classdev *cdev, u32 mv);
int prop_ta_device_set_current(struct prop_ta_classdev *cdev, u32 ma);
int prop_ta_device_set_voltage_current(struct prop_ta_classdev *cdev,
				       u32 mv, u32 ma);
int prop_ta_device_get_output_voltage_current(struct prop_ta_classdev *cdev,
					      u32 *mv, u32 *ma);
int prop_ta_device_authentication(struct prop_ta_classdev *cdev);
int prop_ta_device_enable_wdt(struct prop_ta_classdev *cdev, bool en);
int prop_ta_device_set_wdt(struct prop_ta_classdev *cdev, u32 ms);
int prop_ta_device_get_power_limit(struct prop_ta_classdev *cdev, u32 *pwr_lmt);
int prop_ta_device_get_max_power_duration(struct prop_ta_classdev *cdev,
					  u32 *dur);

#endif /* __PROP_TA_CLASS_H__ */
