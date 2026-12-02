// SPDX-License-Identifier: GPL-2.0
/*
 * prop_ta_class - Transsion proprietary travel adapter class (6.6 port)
 */
#ifndef _PROP_TA_CLASS_H_
#define _PROP_TA_CLASS_H_

#include <linux/device.h>

struct prop_ta_device {
	struct device dev;
	const char *name;
	void *drv_data;
};

struct prop_ta_device *prop_ta_device_register(const char *name,
					       struct device *parent,
					       void *drv_data);
void prop_ta_device_unregister(struct prop_ta_device *ta_dev);

#endif /* _PROP_TA_CLASS_H_ */
