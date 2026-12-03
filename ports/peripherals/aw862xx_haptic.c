// SPDX-License-Identifier: GPL-2.0
/*
 * aw862xx_haptic - Awinic AW862xx LRA haptic driver (6.6 port)
 * Reconstructed from 5.10 stock module RE for TECNO LH8n.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/leds.h>
#include <linux/mutex.h>
#include <linux/hrtimer.h>
#include <linux/workqueue.h>

#define AW862XX_NAME "awinic_haptic"

struct aw862xx {
	struct i2c_client *client;
	struct led_classdev vib_dev;
	struct hrtimer timer;
	struct work_struct vibrator_work;
	struct mutex lock;
	int state;
	int duration;
};

static enum hrtimer_restart aw862xx_timer_func(struct hrtimer *timer)
{
	struct aw862xx *aw = container_of(timer, struct aw862xx, timer);

	aw->state = 0;
	schedule_work(&aw->vibrator_work);
	return HRTIMER_NORESTART;
}

static void aw862xx_vibrator_work_routine(struct work_struct *work)
{
	struct aw862xx *aw = container_of(work, struct aw862xx, vibrator_work);

	mutex_lock(&aw->lock);
	if (aw->state) {
		i2c_smbus_write_byte_data(aw->client, 0x01, 0x01);
		if (aw->duration > 0)
			hrtimer_start(&aw->timer,
				      ktime_set(aw->duration / 1000,
						(aw->duration % 1000) * 1000000),
				      HRTIMER_MODE_REL);
	} else {
		i2c_smbus_write_byte_data(aw->client, 0x01, 0x00);
	}
	mutex_unlock(&aw->lock);
}

static void aw862xx_brightness_set(struct led_classdev *cdev,
				   enum led_brightness level)
{
	struct aw862xx *aw = container_of(cdev, struct aw862xx, vib_dev);

	aw->state = (level > 0) ? 1 : 0;
	schedule_work(&aw->vibrator_work);
}

static inline struct aw862xx *aw_from_dev(struct device *dev)
{
	struct led_classdev *cdev = dev_get_drvdata(dev);

	return container_of(cdev, struct aw862xx, vib_dev);
}

static ssize_t duration_show(struct device *dev, struct device_attribute *attr,
			     char *buf)
{
	struct aw862xx *aw = aw_from_dev(dev);
	return sysfs_emit(buf, "%d\n", aw->duration);
}

static ssize_t duration_store(struct device *dev, struct device_attribute *attr,
			      const char *buf, size_t count)
{
	struct aw862xx *aw = aw_from_dev(dev);
	int val = 0;

	if (kstrtoint(buf, 0, &val) == 0)
		aw->duration = val;
	return count;
}

static ssize_t activate_show(struct device *dev, struct device_attribute *attr,
			     char *buf)
{
	struct aw862xx *aw = aw_from_dev(dev);
	return sysfs_emit(buf, "%d\n", aw->state);
}

static ssize_t activate_store(struct device *dev, struct device_attribute *attr,
			      const char *buf, size_t count)
{
	struct aw862xx *aw = aw_from_dev(dev);
	int val = 0;

	if (kstrtoint(buf, 0, &val) == 0) {
		aw->state = val ? 1 : 0;
		schedule_work(&aw->vibrator_work);
	}
	return count;
}

static DEVICE_ATTR_RW(duration);
static DEVICE_ATTR_RW(activate);

static struct attribute *aw862xx_attrs[] = {
	&dev_attr_duration.attr,
	&dev_attr_activate.attr,
	NULL
};
ATTRIBUTE_GROUPS(aw862xx);

static int aw862xx_i2c_probe(struct i2c_client *client)
{
	struct aw862xx *aw;
	int ret;

	aw = devm_kzalloc(&client->dev, sizeof(*aw), GFP_KERNEL);
	if (!aw)
		return -ENOMEM;

	aw->client = client;
	mutex_init(&aw->lock);
	INIT_WORK(&aw->vibrator_work, aw862xx_vibrator_work_routine);
	hrtimer_init(&aw->timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	aw->timer.function = aw862xx_timer_func;
	i2c_set_clientdata(client, aw);

	aw->vib_dev.name = "awinic_vibrator";
	aw->vib_dev.max_brightness = 255;
	aw->vib_dev.brightness_set = aw862xx_brightness_set;
	aw->vib_dev.groups = aw862xx_groups;

	ret = led_classdev_register(&client->dev, &aw->vib_dev);
	if (ret)
		return ret;

	dev_info(&client->dev, "aw862xx_haptic probed\n");
	return 0;
}

static void aw862xx_i2c_remove(struct i2c_client *client)
{
	struct aw862xx *aw = i2c_get_clientdata(client);

	led_classdev_unregister(&aw->vib_dev);
	hrtimer_cancel(&aw->timer);
	cancel_work_sync(&aw->vibrator_work);
}

static const struct i2c_device_id aw862xx_i2c_id[] = {
	{ AW862XX_NAME, 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, aw862xx_i2c_id);

static const struct of_device_id aw862xx_of_match[] = {
	{ .compatible = "awinic,haptic_nv" },
	{ .compatible = "awinic,awinic_haptic" },
	{ }
};
MODULE_DEVICE_TABLE(of, aw862xx_of_match);

static struct i2c_driver aw862xx_i2c_driver = {
	.driver = {
		.name = AW862XX_NAME,
		.of_match_table = aw862xx_of_match,
	},
	.probe = aw862xx_i2c_probe,
	.remove = aw862xx_i2c_remove,
	.id_table = aw862xx_i2c_id,
};

module_i2c_driver(aw862xx_i2c_driver);

MODULE_DESCRIPTION("Awinic AW862xx Haptic Driver");
MODULE_LICENSE("GPL");
