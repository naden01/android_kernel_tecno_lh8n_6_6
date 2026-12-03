// SPDX-License-Identifier: GPL-2.0
/*
 * flashlights-aw36515 - Awinic AW36515 dual-channel LED flash driver (6.6 port)
 * Reconstructed from 5.10 stock module RE for TECNO LH8n.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/mutex.h>
#include <linux/hrtimer.h>
#include <linux/workqueue.h>
#include <linux/pinctrl/consumer.h>
#include "flashlight.h"
#include "flashlight-core.h"

#define AW36515_NAME "aw36515"
#define AW36515_REG_ENABLE	0x01
#define AW36515_REG_LED1_FLASH	0x03
#define AW36515_REG_LED2_FLASH	0x04
#define AW36515_REG_LED1_TORCH	0x05
#define AW36515_REG_LED2_TORCH	0x06
#define AW36515_REG_TIMING	0x08

struct aw36515_chip {
	struct i2c_client *client;
	struct pinctrl *pinctrl;
	struct pinctrl_state *hwen_high;
	struct pinctrl_state *hwen_low;
	struct mutex lock;
	int level_ch1;
	int level_ch2;
};

static struct aw36515_chip *g_aw36515;
static struct pinctrl *aw36515_pinctrl;
static struct pinctrl_state *aw36515_hwen_high;
static struct pinctrl_state *aw36515_hwen_low;

static struct flashlight_device_id aw36515_dev_id[] = {
	/* { type, ct, part, "NAME", channel, decouple } */
	{ 0, 0, 0, AW36515_NAME, 0, 0 },
	{ 0, 1, 0, AW36515_NAME, 1, 0 },
};

static int aw36515_write_reg(struct i2c_client *client, u8 reg, u8 val)
{
	if (!client)
		return -ENODEV;
	return i2c_smbus_write_byte_data(client, reg, val);
}

static void aw36515_pinctrl_set(bool high)
{
	struct pinctrl *p = aw36515_pinctrl;
	struct pinctrl_state *st = high ? aw36515_hwen_high : aw36515_hwen_low;

	if ((!p || IS_ERR_OR_NULL(st)) && g_aw36515) {
		p = g_aw36515->pinctrl;
		st = high ? g_aw36515->hwen_high : g_aw36515->hwen_low;
	}
	if (p && !IS_ERR_OR_NULL(st))
		pinctrl_select_state(p, st);
}

static int aw36515_enable(int channel, int enable)
{
	if (!g_aw36515 || !g_aw36515->client)
		return -ENODEV;

	mutex_lock(&g_aw36515->lock);
	if (enable) {
		u8 val = (channel == 0) ? 0x09 : 0x0a;

		aw36515_pinctrl_set(true);
		aw36515_write_reg(g_aw36515->client, AW36515_REG_ENABLE, val);
	} else {
		aw36515_write_reg(g_aw36515->client, AW36515_REG_ENABLE, 0x00);
		aw36515_pinctrl_set(false);
	}
	mutex_unlock(&g_aw36515->lock);
	return 0;
}

static int aw36515_set_level(int channel, int level)
{
	if (!g_aw36515 || !g_aw36515->client)
		return -ENODEV;

	mutex_lock(&g_aw36515->lock);
	if (channel == 0) {
		g_aw36515->level_ch1 = level;
		aw36515_write_reg(g_aw36515->client, AW36515_REG_LED1_TORCH,
				  (u8)level);
	} else {
		g_aw36515->level_ch2 = level;
		aw36515_write_reg(g_aw36515->client, AW36515_REG_LED2_TORCH,
				  (u8)level);
	}
	mutex_unlock(&g_aw36515->lock);
	return 0;
}

static int aw36515_open(void) { return 0; }
static int aw36515_release(void) { return 0; }

static int aw36515_ioctl(unsigned int cmd, unsigned long arg)
{
	struct flashlight_dev_arg *fl_arg = (struct flashlight_dev_arg *)arg;
	int channel;

	if (!fl_arg)
		return -EINVAL;
	channel = fl_arg->channel;

	switch (cmd) {
	case FLASH_IOC_SET_ONOFF:
		return aw36515_enable(channel, fl_arg->arg);
	case FLASH_IOC_SET_DUTY:
		return aw36515_set_level(channel, fl_arg->arg);
	default:
		return 0;
	}
}

static ssize_t aw36515_strobe_store(struct flashlight_arg arg)
{
	aw36515_set_level(arg.channel, arg.level);
	aw36515_enable(arg.channel, 1);
	return 0;
}

static int aw36515_set_driver(int set)
{
	return 0;
}

static struct flashlight_operations aw36515_ops = {
	aw36515_open,
	aw36515_release,
	aw36515_ioctl,
	aw36515_strobe_store,
	aw36515_set_driver
};

static int aw36515_i2c_probe(struct i2c_client *client)
{
	struct aw36515_chip *chip;
	int i;

	chip = devm_kzalloc(&client->dev, sizeof(*chip), GFP_KERNEL);
	if (!chip)
		return -ENOMEM;

	chip->client = client;
	chip->pinctrl = devm_pinctrl_get(&client->dev);
	if (!IS_ERR(chip->pinctrl)) {
		chip->hwen_high = pinctrl_lookup_state(chip->pinctrl, "aw36515hwen_high");
		chip->hwen_low = pinctrl_lookup_state(chip->pinctrl, "aw36515hwen_low");
	} else {
		chip->pinctrl = NULL;
	}
	mutex_init(&chip->lock);
	i2c_set_clientdata(client, chip);
	g_aw36515 = chip;
	aw36515_pinctrl_set(true);

	for (i = 0; i < ARRAY_SIZE(aw36515_dev_id); i++) {
		if (flashlight_dev_register_by_device_id(&aw36515_dev_id[i], &aw36515_ops)) {
			dev_err(&client->dev, "Failed to register flashlight device %d\n", i);
			while (--i >= 0)
				flashlight_dev_unregister_by_device_id(&aw36515_dev_id[i]);
			g_aw36515 = NULL;
			return -EFAULT;
		}
	}

	dev_info(&client->dev, "aw36515 probed\n");
	return 0;
}

static void aw36515_i2c_remove(struct i2c_client *client)
{
	int i;

	for (i = 0; i < ARRAY_SIZE(aw36515_dev_id); i++)
		flashlight_dev_unregister_by_device_id(&aw36515_dev_id[i]);
	aw36515_pinctrl_set(false);
	g_aw36515 = NULL;
}

static const struct i2c_device_id aw36515_i2c_id[] = {
	{ AW36515_NAME, 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, aw36515_i2c_id);

static const struct of_device_id aw36515_i2c_of_match[] = {
	{ .compatible = "mediatek,strobe_main" },
	{ .compatible = "awinic,aw36515" },
	{ }
};
MODULE_DEVICE_TABLE(of, aw36515_i2c_of_match);

static struct i2c_driver aw36515_i2c_driver = {
	.driver = {
		.name = AW36515_NAME,
		.of_match_table = aw36515_i2c_of_match,
	},
	.probe = aw36515_i2c_probe,
	.remove = aw36515_i2c_remove,
	.id_table = aw36515_i2c_id,
};

static int aw36515_platform_probe(struct platform_device *pdev)
{
	int ret;

	aw36515_pinctrl = devm_pinctrl_get(&pdev->dev);
	if (!IS_ERR(aw36515_pinctrl)) {
		aw36515_hwen_high = pinctrl_lookup_state(aw36515_pinctrl, "aw36515hwen_high");
		aw36515_hwen_low = pinctrl_lookup_state(aw36515_pinctrl, "aw36515hwen_low");
		if (!IS_ERR_OR_NULL(aw36515_hwen_high))
			pinctrl_select_state(aw36515_pinctrl, aw36515_hwen_high);
	} else {
		aw36515_pinctrl = NULL;
	}

	ret = i2c_add_driver(&aw36515_i2c_driver);
	if (ret)
		dev_err(&pdev->dev, "Failed to add aw36515 i2c driver: %d\n", ret);
	return ret;
}

static int aw36515_platform_remove(struct platform_device *pdev)
{
	i2c_del_driver(&aw36515_i2c_driver);
	aw36515_pinctrl = NULL;
	aw36515_hwen_high = NULL;
	aw36515_hwen_low = NULL;
	return 0;
}

static const struct of_device_id aw36515_of_match[] = {
	{ .compatible = "mediatek,flashlights_aw36515" },
	{ }
};
MODULE_DEVICE_TABLE(of, aw36515_of_match);

static struct platform_driver aw36515_platform_driver = {
	.probe = aw36515_platform_probe,
	.remove = aw36515_platform_remove,
	.driver = {
		.name = "flashlights_aw36515",
		.of_match_table = aw36515_of_match,
	},
};

module_platform_driver(aw36515_platform_driver);

MODULE_DESCRIPTION("Awinic AW36515 Flashlight Driver");
MODULE_LICENSE("GPL");
