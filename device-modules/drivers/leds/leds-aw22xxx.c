// SPDX-License-Identifier: GPL-2.0
/*
 * leds-aw22xxx - Awinic AW22xxx RGB LED driver (6.6 port)
 * Reconstructed from 5.10 stock module RE for TECNO LH8n.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/leds.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>

#define AW22XXX_NAME "aw22xxx_led"

struct aw22xxx_dev {
	struct i2c_client *client;
	struct led_classdev cdev;
	struct work_struct brightness_work;
	struct mutex lock;
	enum led_brightness brightness;
};

static int aw22xxx_i2c_write(struct aw22xxx_dev *aw, u8 reg, u8 val)
{
	return i2c_smbus_write_byte_data(aw->client, reg, val);
}

static int aw22xxx_i2c_read(struct aw22xxx_dev *aw, u8 reg, u8 *val)
{
	int ret = i2c_smbus_read_byte_data(aw->client, reg);
	if (ret < 0)
		return ret;
	*val = (u8)ret;
	return 0;
}

static void aw22xxx_brightness_work(struct work_struct *work)
{
	struct aw22xxx_dev *aw = container_of(work, struct aw22xxx_dev, brightness_work);
	enum led_brightness brightness = READ_ONCE(aw->brightness);
	u8 val = 0;

	mutex_lock(&aw->lock);
	if (aw22xxx_i2c_write(aw, 0x05, 0xff) < 0 ||
	    aw22xxx_i2c_read(aw, 0x04, &val) < 0)
		goto out;
	aw22xxx_i2c_write(aw, 0x04, val & 0xfd);
	if (aw22xxx_i2c_read(aw, 0x02, &val) < 0)
		goto out;
	aw22xxx_i2c_write(aw, 0x02, val & 0xfe);

	if (brightness > 0) {
		if (aw22xxx_i2c_read(aw, 0x02, &val) < 0)
			goto out;
		aw22xxx_i2c_write(aw, 0x02, val | 0x01);
		if (aw22xxx_i2c_read(aw, 0x04, &val) < 0)
			goto out;
		aw22xxx_i2c_write(aw, 0x04, val | 0x01);
		aw22xxx_i2c_write(aw, 0xff, 0x00);
		aw22xxx_i2c_write(aw, 0x0b, (u8)brightness);
		aw22xxx_i2c_write(aw, 0x21, 0xe1);
	}
out:
	mutex_unlock(&aw->lock);
}

static void aw22xxx_set_brightness(struct led_classdev *cdev,
				   enum led_brightness brightness)
{
	struct aw22xxx_dev *aw = container_of(cdev, struct aw22xxx_dev, cdev);

	WRITE_ONCE(aw->brightness, brightness);
	schedule_work(&aw->brightness_work);
}

static int aw22xxx_i2c_probe(struct i2c_client *client)
{
	struct aw22xxx_dev *aw;
	int ret;

	aw = devm_kzalloc(&client->dev, sizeof(*aw), GFP_KERNEL);
	if (!aw)
		return -ENOMEM;

	aw->client = client;
	mutex_init(&aw->lock);
	INIT_WORK(&aw->brightness_work, aw22xxx_brightness_work);
	i2c_set_clientdata(client, aw);

	aw->cdev.name = "aw22xxx_led";
	aw->cdev.max_brightness = 255;
	aw->cdev.brightness_set = aw22xxx_set_brightness;

	ret = led_classdev_register(&client->dev, &aw->cdev);
	if (ret)
		return ret;

	dev_info(&client->dev, "aw22xxx probed\n");
	return 0;
}

static void aw22xxx_i2c_remove(struct i2c_client *client)
{
	struct aw22xxx_dev *aw = i2c_get_clientdata(client);

	led_classdev_unregister(&aw->cdev);
	cancel_work_sync(&aw->brightness_work);
}

static const struct i2c_device_id aw22xxx_i2c_id[] = {
	{ AW22XXX_NAME, 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, aw22xxx_i2c_id);

static const struct of_device_id aw22xxx_of_match[] = {
	{ .compatible = "awinic,aw22xxx_led" },
	{ }
};
MODULE_DEVICE_TABLE(of, aw22xxx_of_match);

static struct i2c_driver aw22xxx_i2c_driver = {
	.driver = {
		.name = AW22XXX_NAME,
		.of_match_table = aw22xxx_of_match,
	},
	.probe = aw22xxx_i2c_probe,
	.remove = aw22xxx_i2c_remove,
	.id_table = aw22xxx_i2c_id,
};

module_i2c_driver(aw22xxx_i2c_driver);

MODULE_DESCRIPTION("Awinic AW22xxx LED Driver");
MODULE_LICENSE("GPL");
