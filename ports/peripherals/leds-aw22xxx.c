// SPDX-License-Identifier: GPL-2.0
/*
 * leds-aw22xxx.c - Awinic AW22xxx RGB LED driver for TECNO LH8n (6.6 GKI port)
 * Ported from stock 5.10 LH8n leds-aw22xxx.ko.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/gpio/consumer.h>
#include <linux/interrupt.h>
#include <linux/delay.h>
#include <linux/leds.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>
#include <linux/hrtimer.h>
#include <linux/firmware.h>
#include <linux/slab.h>
#include <linux/kobject.h>

#define AW22XXX_NAME			"aw22xxx_led"
#define AW22XXX_DRIVER_VERSION		"V1.3.0"
#define AW22XXX_I2C_RETRIES		5
#define AW22XXX_I2C_RETRY_DELAY		1
#define AW22XXX_READ_CHIPID_RETRIES	2
#define AW22XXX_CHIPID			0x76
#define AW22XXX_FW_NAME			"aw22xxx_fw.bin"
#define AW22XXX_FW_UPDATE_MAX_LEN	128
#define AW22XXX_RGB_MAX			9

#define AW22XXX_CHIP_AW22118		1
#define AW22XXX_CHIP_AW22127		2

#define AW22XXX_FLAG_FW_NONE		0
#define AW22XXX_FLAG_FW_UPDATE		1
#define AW22XXX_FLAG_FW_OK		2
#define AW22XXX_FLAG_FW_FAIL		3

/* Registers (Page 0) */
#define REG_DEV_ID			0x00
#define REG_SRST			0x01
#define REG_GCR				0x02
#define REG_CLKCR			0x03
#define REG_MCUCTR			0x04
#define REG_TASK0			0x05
#define REG_TASK1			0x06
#define REG_PSTCR			0x07
#define REG_INTCR			0x09
#define REG_INTST			0x0a
#define REG_IMAX			0x0b
#define REG_AUDCTR			0x0c
#define REG_IGAIN			0x0d
#define REG_I2C_ADDR_INC		0x11
#define REG_FLASH_CTRL			0x20
#define REG_FLASH_ADDR_L		0x21
#define REG_FLASH_ADDR_H		0x22
#define REG_FLASH_DATA			0x23
#define REG_BIST_CTRL			0x24
#define REG_BIST_L			0x25
#define REG_BIST_H			0x26
#define REG_FLASH_CMD			0x30
#define REG_FLASH_PASSWD		0x35
#define REG_FLASH_KEY			0x38
#define REG_FLASH_UNLOCK		0x80
#define REG_PAGE			0xff

struct aw22xxx_container {
	unsigned int len;
	unsigned int version;
	unsigned int bist;
	unsigned int key;
	unsigned char data[];
};

struct aw22xxx {
	struct i2c_client *i2c;
	struct device *dev;
	struct led_classdev cdev;
	struct work_struct brightness_work;
	struct work_struct task_work;
	struct work_struct fw_work;
	struct work_struct cfg_work;
	struct hrtimer fw_timer;
	struct mutex cfg_lock;
	struct gpio_desc *reset_gpio;
	struct gpio_desc *irq_gpio;
	struct kobject *led_kobj;

	u32 imax;
	u8 chipid;
	u8 fw_update;
	u8 fw_flags;
	u8 fw_retries;
	u8 task0;
	u8 task1;
	u8 effect;
	u8 cfg;
	u32 rgb[AW22XXX_RGB_MAX];
	int soft_show_en;
	int lamp_init_done;
	int irq;
	bool skip_irq;
};

static const u8 aw22xxx_imax_code[] = {
	0x08, 0x00, 0x09, 0x01, 0x02, 0x0b, 0x03,
	0x0c, 0x04, 0x0e, 0x05, 0x06, 0x07,
};

static const char *const aw22xxx_imax_name[] = {
	"AW22XXX_IMAX_2mA",
	"AW22XXX_IMAX_3mA",
	"AW22XXX_IMAX_4mA",
	"AW22XXX_IMAX_6mA",
	"AW22XXX_IMAX_9mA",
	"AW22XXX_IMAX_10mA",
	"AW22XXX_IMAX_15mA",
	"AW22XXX_IMAX_20mA",
	"AW22XXX_IMAX_30mA",
	"AW22XXX_IMAX_40mA",
	"AW22XXX_IMAX_45mA",
	"AW22XXX_IMAX_60mA",
	"AW22XXX_IMAX_75mA",
};

static const char *const aw22xxx_cfg_name[] = {
	"lamp1_dyna_allon.bin",
	"lamp1_dyna_charging.bin",
	"lamp1_dyna_flash.bin",
	"lamp1_dyna_double_flash.bin",
	"lamp1_dyna_incoming.bin",
	"lamp1_static_game.bin",
	"lamp1_static_poweron_stage1.bin",
	"lamp1_static_poweron_stage2.bin",
	"lamps_init.bin",
	"lamps_off.bin",
	"lamps_standby.bin",
	"lamp1_aud_ctos.bin",
	"lamp1_aud_pwm.bin",
	"lamp1_aud_single_dir.bin",
	"lamp1_aud_stoc.bin",
	"lamp1_dyna_test.bin",
	"lamp1_dyna_fully_charged.bin",
	"lamp1_dyna_charging_02.bin",
	"lamp1_music_01_pure_mode.bin",
	"lamp1_music_02_party_mode.bin",
	"lamp1_game_PUBG_01_shoot.bin",
	"lamp1_game_PUBG_02_sight.bin",
	"lamp1_game_PUBG_03_drive.bin",
	"lamp1_dyna_double_flash_02.bin",
	"lamp1_dyna_double_flash_03.bin",
	"lamp1_dyna_double_flash_04.bin",
	"lamp1_dyna_double_flash_05.bin",
	"lamp1_static_game_02.bin",
	"lamp1_breath_01_pure_mode.bin",
	"lamp1_breath_02_party_mode.bin",
	"lamp1_game_MLBB_00_first_blood.bin",
	"lamp1_game_MLBB_01_one_kill.bin",
	"lamp1_game_MLBB_02_double_kill.bin",
	"lamp1_game_MLBB_03_triple_kill.bin",
	"lamp1_game_MLBB_04_quadra_kill.bin",
	"lamp1_game_MLBB_05_penta_kill.bin",
	"lamp1_game_MLBB_06_killing_spree.bin",
};

static int aw22xxx_i2c_write(struct aw22xxx *aw, u8 reg, u8 val)
{
	int ret = -1, cnt = 0;

	while (cnt < AW22XXX_I2C_RETRIES) {
		ret = i2c_smbus_write_byte_data(aw->i2c, reg, val);
		if (ret >= 0)
			break;
		cnt++;
		msleep(AW22XXX_I2C_RETRY_DELAY);
	}
	return ret;
}

static int aw22xxx_i2c_read(struct aw22xxx *aw, u8 reg, u8 *val)
{
	int ret = -1, cnt = 0;

	while (cnt < AW22XXX_I2C_RETRIES) {
		ret = i2c_smbus_read_byte_data(aw->i2c, reg);
		if (ret >= 0) {
			*val = (u8)ret;
			return 0;
		}
		cnt++;
		msleep(AW22XXX_I2C_RETRY_DELAY);
	}
	return ret;
}

static int aw22xxx_i2c_writes(struct aw22xxx *aw, u8 reg, const u8 *buf, u32 len)
{
	u8 *data;
	int ret;

	data = kmalloc(len + 1, GFP_KERNEL);
	if (!data)
		return -ENOMEM;

	data[0] = reg;
	memcpy(data + 1, buf, len);
	ret = i2c_master_send(aw->i2c, data, len + 1);
	kfree(data);
	return ret < 0 ? ret : 0;
}

static void aw22xxx_hw_reset(struct aw22xxx *aw)
{
	if (!aw->reset_gpio)
		return;
	gpiod_set_value_cansleep(aw->reset_gpio, 0);
	msleep(1);
	gpiod_set_value_cansleep(aw->reset_gpio, 1);
	msleep(1);
}

static void aw22xxx_hw_off(struct aw22xxx *aw)
{
	if (!aw->reset_gpio)
		return;
	gpiod_set_value_cansleep(aw->reset_gpio, 0);
	msleep(1);
}

static void aw22xxx_led_init(struct aw22xxx *aw)
{
	u8 val = 0, code;

	aw22xxx_i2c_write(aw, REG_SRST, 0x55);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_GCR, &val);
	aw22xxx_i2c_write(aw, REG_GCR, val | 0x01);
	msleep(2);

	if (aw->imax >= ARRAY_SIZE(aw22xxx_imax_code))
		aw->imax = 8;
	code = aw22xxx_imax_code[aw->imax];
	if (code > 0x0e)
		code = 0x0f;

	aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
	aw22xxx_i2c_write(aw, REG_IMAX, code);

	aw22xxx_i2c_read(aw, REG_GCR, &val);
	aw22xxx_i2c_write(aw, REG_GCR, val & 0xfe);
	msleep(2);
}

static void aw22xxx_fw_loaded(const struct firmware *cont, void *context)
{
	struct aw22xxx *aw = context;
	struct aw22xxx_container *fw;
	u16 checksum = 0, expected_csum, fw_len, bist_val;
	u8 reg_val = 0, bist_l = 0, bist_h = 0;
	size_t i;
	u32 pos;

	if (!cont) {
		if (aw->fw_retries < 5) {
			aw->fw_retries++;
			dev_info(aw->dev, "%s not ready, retry %u/5 in 5s\n",
				 AW22XXX_FW_NAME, aw->fw_retries);
			hrtimer_start(&aw->fw_timer, ms_to_ktime(5000),
				      HRTIMER_MODE_REL);
		} else {
			dev_err(aw->dev, "failed to read %s\n", AW22XXX_FW_NAME);
		}
		return;
	}

	if (cont->size < 0x28) {
		dev_err(aw->dev, "%s too small (%zu)\n", AW22XXX_FW_NAME, cont->size);
		release_firmware(cont);
		return;
	}

	for (i = 2; i < cont->size; i++)
		checksum = (checksum + cont->data[i]) & 0xffff;

	expected_csum = ((u16)cont->data[0] << 8) | cont->data[1];
	if (checksum != expected_csum) {
		dev_err(aw->dev, "%s checksum fail (calc=0x%04x exp=0x%04x)\n",
			AW22XXX_FW_NAME, checksum, expected_csum);
		release_firmware(cont);
		return;
	}

	fw_len = ((u16)cont->data[0x26] << 8) | cont->data[0x27];
	if (0x28 + (size_t)fw_len > cont->size) {
		dev_err(aw->dev, "%s length mismatch (%u > %zu)\n",
			AW22XXX_FW_NAME, fw_len, cont->size - 0x28);
		release_firmware(cont);
		return;
	}

	fw = kzalloc(sizeof(*fw) + fw_len, GFP_KERNEL);
	if (!fw) {
		release_firmware(cont);
		return;
	}

	fw->version = ((u32)cont->data[0x1b] << 24) |
		      ((u32)cont->data[0x1c] << 16) |
		      ((u32)cont->data[0x1d] << 8) |
		      (u32)cont->data[0x1e];
	fw->bist = ((u16)cont->data[0x22] << 8) | cont->data[0x23];
	fw->key = cont->data[0x24];
	fw->len = fw_len;
	memcpy(fw->data, cont->data + 0x28, fw_len);
	release_firmware(cont);

	/* Check existing MCU BIST CRC */
	aw22xxx_i2c_write(aw, REG_SRST, 0x55);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_GCR, &reg_val);
	aw22xxx_i2c_write(aw, REG_GCR, reg_val | 0x01);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_MCUCTR, &reg_val);
	aw22xxx_i2c_write(aw, REG_MCUCTR, reg_val | 0x01);

	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, (u8)((fw->len - 1) >> 8));
	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, (u8)((fw->len - 1) & 0xff));
	aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x07);
	msleep(5);
	aw22xxx_i2c_read(aw, REG_BIST_CTRL, &reg_val);
	if (reg_val == 0x05) {
		aw22xxx_i2c_read(aw, REG_BIST_L, &bist_l);
		aw22xxx_i2c_read(aw, REG_BIST_H, &bist_h);
		bist_val = ((u16)bist_h << 8) | bist_l;
		if (bist_val == fw->bist && !aw->fw_update) {
			dev_info(aw->dev, "aw22xxx fw up to date (bist=0x%04x, ver=0x%08x)\n",
				 bist_val, fw->version);
			aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x00);
			aw22xxx_led_init(aw);
			aw->fw_flags = AW22XXX_FLAG_FW_OK;
			kfree(fw);
			return;
		}
	}

	/* Flash MCU firmware */
	aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x00);
	aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
	aw22xxx_i2c_write(aw, REG_SRST, 0x55);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_GCR, &reg_val);
	aw22xxx_i2c_write(aw, REG_GCR, reg_val | 0x01);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_MCUCTR, &reg_val);
	aw22xxx_i2c_write(aw, REG_MCUCTR, reg_val | 0x01);

	aw22xxx_i2c_write(aw, REG_FLASH_UNLOCK, 0xec);
	aw22xxx_i2c_write(aw, REG_FLASH_PASSWD, 0x29);
	aw22xxx_i2c_write(aw, REG_FLASH_KEY, (u8)fw->key);

	/* Erase main flash + info sectors */
	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, 0x00);
	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, 0x00);
	aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x03);
	aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x03);
	aw22xxx_i2c_write(aw, REG_FLASH_DATA, 0x00);
	msleep(40);
	aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x00);

	for (pos = 0x40; pos <= 0x44; pos += 2) {
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, (u8)pos);
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, 0x00);
		aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x02);
		aw22xxx_i2c_write(aw, REG_FLASH_DATA, 0x00);
		msleep(6);
		aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x00);
	}

	aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x00);
	aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x03);

	/* Write firmware in 128-byte chunks */
	for (pos = 0; pos < fw->len; ) {
		u32 chunk = min_t(u32, fw->len - pos, AW22XXX_FW_UPDATE_MAX_LEN);

		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, (u8)(pos >> 8));
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, (u8)(pos & 0xff));
		aw22xxx_i2c_write(aw, REG_I2C_ADDR_INC, 0x01);
		aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x04);
		aw22xxx_i2c_writes(aw, REG_FLASH_DATA, fw->data + pos, chunk);
		aw22xxx_i2c_write(aw, REG_I2C_ADDR_INC, 0x00);
		aw22xxx_i2c_write(aw, REG_FLASH_CMD, 0x00);
		pos += chunk;
	}
	aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x00);

	/* Verify BIST */
	aw22xxx_i2c_write(aw, REG_SRST, 0x55);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_GCR, &reg_val);
	aw22xxx_i2c_write(aw, REG_GCR, reg_val | 0x01);
	msleep(2);
	aw22xxx_i2c_read(aw, REG_MCUCTR, &reg_val);
	aw22xxx_i2c_write(aw, REG_MCUCTR, reg_val | 0x01);

	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, (u8)((fw->len - 1) >> 8));
	aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, (u8)((fw->len - 1) & 0xff));
	aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x07);
	msleep(5);
	aw22xxx_i2c_read(aw, REG_BIST_CTRL, &reg_val);
	if (reg_val == 0x05) {
		aw22xxx_i2c_read(aw, REG_BIST_L, &bist_l);
		aw22xxx_i2c_read(aw, REG_BIST_H, &bist_h);
		bist_val = ((u16)bist_h << 8) | bist_l;
		if (bist_val == fw->bist) {
			aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x00);
			aw->fw_flags = AW22XXX_FLAG_FW_OK;
			dev_info(aw->dev, "aw22xxx fw updated ok (bist=0x%04x)\n", bist_val);
		} else {
			aw->fw_flags = AW22XXX_FLAG_FW_FAIL;
			dev_err(aw->dev, "aw22xxx fw bist mismatch (0x%04x != 0x%04x)\n",
				bist_val, fw->bist);
		}
	} else {
		aw22xxx_i2c_write(aw, REG_BIST_CTRL, 0x00);
		aw->fw_flags = AW22XXX_FLAG_FW_OK;
	}

	kfree(fw);
	aw->fw_update = 0;
	aw22xxx_led_init(aw);
}

static void aw22xxx_fw_work_routine(struct work_struct *work)
{
	struct aw22xxx *aw = container_of(work, struct aw22xxx, fw_work);

	request_firmware_nowait(THIS_MODULE, FW_ACTION_UEVENT,
				AW22XXX_FW_NAME, aw->dev, GFP_KERNEL,
				aw, aw22xxx_fw_loaded);
}

static enum hrtimer_restart aw22xxx_fw_timer_func(struct hrtimer *timer)
{
	struct aw22xxx *aw = container_of(timer, struct aw22xxx, fw_timer);

	schedule_work(&aw->fw_work);
	return HRTIMER_NORESTART;
}

static void aw22xxx_cfg_loaded(const struct firmware *cont, void *context)
{
	struct aw22xxx *aw = context;
	size_t i;
	u8 page = 0;

	if (!cont) {
		if (aw->effect < ARRAY_SIZE(aw22xxx_cfg_name))
			dev_err(aw->dev, "failed to read cfg %s\n",
				aw22xxx_cfg_name[aw->effect]);
		mutex_unlock(&aw->cfg_lock);
		return;
	}

	for (i = 0; i + 1 < cont->size; i += 2) {
		u8 reg = cont->data[i];
		u8 val = cont->data[i + 1];

		if (reg == REG_PAGE)
			page = val;

		if (aw->cfg == 1 || page != 1) {
			aw22xxx_i2c_write(aw, reg, val);
			if (page == 0 && reg == REG_GCR && (val & 0x01))
				msleep(2);
		} else {
			if (reg >= 0x10 && reg < 0x10 + AW22XXX_RGB_MAX * 3) {
				u8 idx = (reg - 0x10) / 3;
				u8 chan = (reg - 0x10) % 3;
				u8 shift = (2 - chan) * 8;
				val = (u8)((aw->rgb[idx] >> shift) & 0xff);
			}
			aw22xxx_i2c_write(aw, reg, val);
		}
	}

	release_firmware(cont);
	if (aw->effect == 8) /* lamps_init.bin */
		aw->lamp_init_done = 1;
	mutex_unlock(&aw->cfg_lock);
}

static void aw22xxx_cfg_work_routine(struct work_struct *work)
{
	struct aw22xxx *aw = container_of(work, struct aw22xxx, cfg_work);
	int ret;

	if (aw->effect >= ARRAY_SIZE(aw22xxx_cfg_name)) {
		dev_err(aw->dev, "aw22xxx effect %u out of range\n", aw->effect);
		return;
	}
	if (aw->fw_flags != AW22XXX_FLAG_FW_OK) {
		dev_warn(aw->dev, "aw22xxx fw not ready (flags=%u)\n", aw->fw_flags);
		return;
	}

	mutex_lock(&aw->cfg_lock);
	ret = request_firmware_nowait(THIS_MODULE, FW_ACTION_UEVENT,
				      aw22xxx_cfg_name[aw->effect],
				      aw->dev, GFP_KERNEL,
				      aw, aw22xxx_cfg_loaded);
	if (ret < 0) {
		dev_err(aw->dev, "request_firmware_nowait(%s) failed: %d\n",
			aw22xxx_cfg_name[aw->effect], ret);
		mutex_unlock(&aw->cfg_lock);
	}
}

static void aw22xxx_brightness_work(struct work_struct *work)
{
	struct aw22xxx *aw = container_of(work, struct aw22xxx, brightness_work);
	u8 val = 0, code;

	mutex_lock(&aw->cfg_lock);
	aw22xxx_i2c_write(aw, REG_TASK0, 0xff);
	aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
	aw22xxx_i2c_write(aw, REG_MCUCTR, val & 0xfd);
	aw22xxx_i2c_read(aw, REG_GCR, &val);
	aw22xxx_i2c_write(aw, REG_GCR, val & 0xfe);
	msleep(2);

	if (aw->cdev.brightness > 0) {
		aw22xxx_i2c_read(aw, REG_GCR, &val);
		aw22xxx_i2c_write(aw, REG_GCR, val | 0x01);
		msleep(2);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val | 0x01);
		code = (aw->imax < ARRAY_SIZE(aw22xxx_imax_code)) ?
		       aw22xxx_imax_code[aw->imax] : 0x04;
		if (code > 0x0e)
			code = 0x0f;
		aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
		aw22xxx_i2c_write(aw, REG_IMAX, code);
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, 0xe1);
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, 0x00);
		aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x02);
		aw22xxx_i2c_write(aw, REG_FLASH_DATA, 0x3d);
		aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x00);
		aw22xxx_i2c_write(aw, REG_TASK0, 0x82);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val | 0x02);
	}
	mutex_unlock(&aw->cfg_lock);
}

static void aw22xxx_task_work(struct work_struct *work)
{
	struct aw22xxx *aw = container_of(work, struct aw22xxx, task_work);
	u8 val = 0, code;

	mutex_lock(&aw->cfg_lock);
	aw22xxx_i2c_write(aw, REG_TASK0, 0xff);
	aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
	aw22xxx_i2c_write(aw, REG_MCUCTR, val & 0xfd);
	aw22xxx_i2c_read(aw, REG_GCR, &val);
	aw22xxx_i2c_write(aw, REG_GCR, val & 0xfe);
	msleep(2);

	if (aw->task0) {
		aw22xxx_i2c_read(aw, REG_GCR, &val);
		aw22xxx_i2c_write(aw, REG_GCR, val | 0x01);
		msleep(2);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val | 0x01);
		code = (aw->imax < ARRAY_SIZE(aw22xxx_imax_code)) ?
		       aw22xxx_imax_code[aw->imax] : 0x04;
		if (code > 0x0e)
			code = 0x0f;
		aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
		aw22xxx_i2c_write(aw, REG_IMAX, code);
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_L, 0xe1);
		aw22xxx_i2c_write(aw, REG_FLASH_ADDR_H, 0x00);
		aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x02);
		aw22xxx_i2c_write(aw, REG_FLASH_DATA, 0x3d);
		aw22xxx_i2c_write(aw, REG_FLASH_CTRL, 0x00);
		aw22xxx_i2c_write(aw, REG_TASK0, aw->task0);
		aw22xxx_i2c_write(aw, REG_TASK1, aw->task1);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val | 0x02);
	}
	mutex_unlock(&aw->cfg_lock);
}

static void aw22xxx_set_brightness(struct led_classdev *cdev,
				   enum led_brightness brightness)
{
	struct aw22xxx *aw = container_of(cdev, struct aw22xxx, cdev);

	aw->cdev.brightness = brightness;
	schedule_work(&aw->brightness_work);
}

static irqreturn_t aw22xxx_irq(int irq, void *data)
{
	struct aw22xxx *aw = data;
	u8 intst = 0, val = 0;

	aw22xxx_i2c_read(aw, REG_INTST, &intst);
	if (intst & 0x01) {
		aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val & 0xfd);
		aw22xxx_i2c_read(aw, REG_MCUCTR, &val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, val & 0xfe);
		aw22xxx_i2c_read(aw, REG_GCR, &val);
		aw22xxx_i2c_write(aw, REG_GCR, val & 0xfe);
		msleep(2);
	}
	return IRQ_HANDLED;
}

/* Sysfs attributes under /sys/class/leds/aw22xxx_led/ */
static ssize_t reg_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	ssize_t len = 0;
	u8 page = 0, val = 0;
	int i;

	aw22xxx_i2c_read(aw, REG_PAGE, &page);
	for (i = 0; i < 0x40 && len < PAGE_SIZE - 24; i++) {
		if (aw22xxx_i2c_read(aw, (u8)i, &val) == 0)
			len += scnprintf(buf + len, PAGE_SIZE - len,
					 "reg:0x%02x=0x%02x \n", i, val);
	}
	return len;
}

static ssize_t reg_store(struct device *dev, struct device_attribute *attr,
			 const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int reg = 0, val = 0;

	if (sscanf(buf, "%x %x", &reg, &val) == 2)
		aw22xxx_i2c_write(aw, (u8)reg, (u8)val);
	return count;
}

static ssize_t hwen_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	int val = aw->reset_gpio ? gpiod_get_value_cansleep(aw->reset_gpio) : 0;

	return scnprintf(buf, PAGE_SIZE, "hwen=%d\n", val);
}

static ssize_t hwen_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1) {
		if (val == 1)
			aw22xxx_hw_reset(aw);
		else
			aw22xxx_hw_off(aw);
	}
	return count;
}

static ssize_t fw_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);

	return scnprintf(buf, PAGE_SIZE, "firmware state = %u\n", aw->fw_flags);
}

static ssize_t fw_store(struct device *dev, struct device_attribute *attr,
			const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1) {
		aw->fw_update = (u8)val;
		if (val == 1)
			schedule_work(&aw->fw_work);
	}
	return count;
}

static ssize_t cfg_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	ssize_t len = 0;
	int i;

	for (i = 0; i < ARRAY_SIZE(aw22xxx_cfg_name) && len < PAGE_SIZE - 80; i++)
		len += scnprintf(buf + len, PAGE_SIZE - len, "cfg[%2d] = %s\n",
				 i, aw22xxx_cfg_name[i]);
	len += scnprintf(buf + len, PAGE_SIZE - len, "current cfg = %u\n", aw->cfg);
	return len;
}

static ssize_t cfg_store(struct device *dev, struct device_attribute *attr,
			 const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (aw->soft_show_en == 1)
		return -EINVAL;
	if (sscanf(buf, "%u", &val) == 1) {
		aw->cfg = (u8)val;
		if (aw->cfg)
			schedule_work(&aw->cfg_work);
	}
	return count;
}

static ssize_t effect_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);

	return scnprintf(buf, PAGE_SIZE, "effect = 0x%02x\n", aw->effect);
}

static ssize_t effect_store(struct device *dev, struct device_attribute *attr,
			    const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (aw->soft_show_en == 1)
		return -EINVAL;
	if (sscanf(buf, "%u", &val) == 1)
		aw->effect = (u8)val;
	return count;
}

static ssize_t imax_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	ssize_t len = 0;
	int i;

	for (i = 0; i < ARRAY_SIZE(aw22xxx_imax_name); i++)
		len += scnprintf(buf + len, PAGE_SIZE - len, "imax[%x] = %s\n",
				 i, aw22xxx_imax_name[i]);
	if (aw->imax < ARRAY_SIZE(aw22xxx_imax_name))
		len += scnprintf(buf + len, PAGE_SIZE - len,
				 "current id = 0x%02x, imax = %s\n",
				 aw->imax, aw22xxx_imax_name[aw->imax]);
	return len;
}

static ssize_t imax_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1 && val < ARRAY_SIZE(aw22xxx_imax_code)) {
		aw->imax = val;
		aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
		aw22xxx_i2c_write(aw, REG_IMAX, aw22xxx_imax_code[val]);
	}
	return count;
}

static ssize_t rgb_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	ssize_t len = 0;
	int i;

	for (i = 0; i < AW22XXX_RGB_MAX; i++)
		len += scnprintf(buf + len, PAGE_SIZE - len, "rgb[%d] = 0x%06x\n",
				 i, aw->rgb[i]);
	return len;
}

static ssize_t rgb_store(struct device *dev, struct device_attribute *attr,
			 const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int idx = 0, color = 0;

	if (sscanf(buf, "%x %x", &idx, &color) == 2 && idx < AW22XXX_RGB_MAX)
		aw->rgb[idx] = color;
	return count;
}

static ssize_t task0_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);

	return scnprintf(buf, PAGE_SIZE, "task0 = 0x%02x\n", aw->task0);
}

static ssize_t task0_store(struct device *dev, struct device_attribute *attr,
			   const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1) {
		aw->task0 = (u8)val;
		schedule_work(&aw->task_work);
	}
	return count;
}

static ssize_t task1_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);

	return scnprintf(buf, PAGE_SIZE, "task1 = 0x%02x\n", aw->task1);
}

static ssize_t task1_store(struct device *dev, struct device_attribute *attr,
			   const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1)
		aw->task1 = (u8)val;
	return count;
}

static ssize_t gain_show(struct device *dev, struct device_attribute *attr, char *buf)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	u8 val = 0;

	aw22xxx_i2c_read(aw, REG_IGAIN, &val);
	return scnprintf(buf, PAGE_SIZE, "gain = 0x%02x\n", val);
}

static ssize_t gain_store(struct device *dev, struct device_attribute *attr,
			  const char *buf, size_t count)
{
	struct led_classdev *led_cdev = dev_get_drvdata(dev);
	struct aw22xxx *aw = container_of(led_cdev, struct aw22xxx, cdev);
	unsigned int val = 0;

	if (sscanf(buf, "%x", &val) == 1) {
		mutex_lock(&aw->cfg_lock);
		aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
		aw22xxx_i2c_write(aw, REG_AUDCTR, 0x01);
		aw22xxx_i2c_write(aw, REG_TASK0, 0xe1);
		aw22xxx_i2c_write(aw, REG_TASK1, 0x3f);
		aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
		aw22xxx_i2c_write(aw, REG_TASK0, 0xe2);
		aw22xxx_i2c_write(aw, REG_TASK1, 0x00);
		aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
		aw22xxx_i2c_write(aw, REG_TASK0, 0xe0);
		aw22xxx_i2c_write(aw, REG_TASK1, (u8)val);
		aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
		mutex_unlock(&aw->cfg_lock);
	}
	return count;
}

static DEVICE_ATTR_RW(reg);
static DEVICE_ATTR_RW(hwen);
static DEVICE_ATTR_RW(fw);
static DEVICE_ATTR_RW(cfg);
static DEVICE_ATTR_RW(effect);
static DEVICE_ATTR_RW(imax);
static DEVICE_ATTR_RW(rgb);
static DEVICE_ATTR_RW(task0);
static DEVICE_ATTR_RW(task1);
static DEVICE_ATTR_RW(gain);

static struct attribute *aw22xxx_attributes[] = {
	&dev_attr_reg.attr,
	&dev_attr_hwen.attr,
	&dev_attr_fw.attr,
	&dev_attr_cfg.attr,
	&dev_attr_effect.attr,
	&dev_attr_imax.attr,
	&dev_attr_rgb.attr,
	&dev_attr_task0.attr,
	&dev_attr_task1.attr,
	&dev_attr_gain.attr,
	NULL,
};

static const struct attribute_group aw22xxx_attribute_group = {
	.attrs = aw22xxx_attributes,
};

/* Transsion /sys/led/led/tran_led_cmd interface */
static void aw22xxx_led_show_effect(struct aw22xxx *aw, u8 eff)
{
	if (!aw->soft_show_en)
		return;
	if (!aw->lamp_init_done)
		msleep(20);
	aw->effect = eff;
	aw->cfg = 1;
	schedule_work(&aw->cfg_work);
}

static ssize_t tran_led_cmd_show(struct device *dev,
				 struct device_attribute *attr, char *buf)
{
	return scnprintf(buf, PAGE_SIZE, "aw22xxx %s\n", AW22XXX_DRIVER_VERSION);
}

static ssize_t tran_led_cmd_store(struct device *dev,
				  struct device_attribute *attr,
				  const char *buf, size_t count)
{
	struct aw22xxx *aw = dev_get_drvdata(dev);
	unsigned int p0 = 0, cmd = 0, p2 = 0, p3 = 0, p4 = 0, p5 = 0;

	if (!count)
		return count;
	if (count > 0x27)
		return -EINVAL;
	if (sscanf(buf, "%x %x %x %x %x %x", &p0, &cmd, &p2, &p3, &p4, &p5) != 6)
		return count;
	if (p0 != 0)
		return count;

	switch (cmd) {
	case 0x00:
		aw->soft_show_en = 1;
		if (!aw->lamp_init_done) {
			aw->effect = 0x08;
			aw->cfg = 1;
			schedule_work(&aw->cfg_work);
		}
		break;
	case 0x01:
		if (aw->soft_show_en) {
			aw->lamp_init_done = 0;
			aw->effect = 0x0a;
			aw->cfg = 1;
			schedule_work(&aw->cfg_work);
			msleep(20);
		}
		aw->soft_show_en = 0;
		break;
	case 0x02: /* charging */
		if (p2 == 0)
			aw22xxx_led_show_effect(aw, 0x01);
		else if (p2 == 1)
			aw22xxx_led_show_effect(aw, 0x11);
		else if (p2 == 2)
			aw22xxx_led_show_effect(aw, 0x10);
		break;
	case 0x03: /* poweron */
		if (p2 == 0)
			aw22xxx_led_show_effect(aw, 0x06);
		else if (p2 == 1)
			aw22xxx_led_show_effect(aw, 0x07);
		break;
	case 0x04: /* incoming */
		aw22xxx_led_show_effect(aw, 0x04);
		break;
	case 0x05: /* notify */
		if (p2 == 0) {
			aw22xxx_led_show_effect(aw, 0x02);
		} else if (p2 == 1) {
			static const u8 notify_eff[] = { 0x03, 0x17, 0x18, 0x19, 0x1a };
			if (p3 < ARRAY_SIZE(notify_eff))
				aw22xxx_led_show_effect(aw, notify_eff[p3]);
		}
		break;
	case 0x09: /* test */
		aw22xxx_led_show_effect(aw, 0x0f);
		break;
	case 0x20: { /* music */
		static const u8 music_eff[] = { 0x13, 0x12, 0x1c, 0x1d };
		if (p2 < ARRAY_SIZE(music_eff))
			aw22xxx_led_show_effect(aw, music_eff[p2]);
		break;
	}
	case 0x21: /* audio gain */
		if (p2 < 0x40) {
			mutex_lock(&aw->cfg_lock);
			aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
			aw22xxx_i2c_write(aw, REG_AUDCTR, 0x01);
			aw22xxx_i2c_write(aw, REG_TASK0, 0xe1);
			aw22xxx_i2c_write(aw, REG_TASK1, 0x3f);
			aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
			aw22xxx_i2c_write(aw, REG_TASK0, 0xe2);
			aw22xxx_i2c_write(aw, REG_TASK1, 0x00);
			aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
			aw22xxx_i2c_write(aw, REG_TASK0, 0xe0);
			aw22xxx_i2c_write(aw, REG_TASK1, (u8)p2);
			aw22xxx_i2c_write(aw, REG_MCUCTR, 0x07);
			mutex_unlock(&aw->cfg_lock);
		}
		break;
	case 0x30: /* game space */
		if (p2 == 0)
			aw22xxx_led_show_effect(aw, 0x05);
		else if (p2 == 1)
			aw22xxx_led_show_effect(aw, 0x1b);
		break;
	case 0x31: /* PUBG */
		if (p2 <= 2)
			aw22xxx_led_show_effect(aw, 0x14 + (u8)p2);
		break;
	case 0x32: /* MLBB */
		if (p2 <= 6)
			aw22xxx_led_show_effect(aw, 0x1e + (u8)p2);
		break;
	default:
		break;
	}
	return count;
}

static DEVICE_ATTR_RW(tran_led_cmd);

static int aw22xxx_read_chipid(struct aw22xxx *aw)
{
	u8 reg_val = 0;
	int i, ret;

	aw22xxx_i2c_write(aw, REG_PAGE, 0x00);
	aw22xxx_i2c_write(aw, REG_SRST, 0x55);
	msleep(2);

	for (i = 0; i < AW22XXX_READ_CHIPID_RETRIES; i++) {
		ret = aw22xxx_i2c_read(aw, REG_SRST, &reg_val);
		if (ret < 0)
			return ret;
		if (reg_val == AW22XXX_CHIPID) {
			aw22xxx_i2c_read(aw, REG_DEV_ID, &reg_val);
			if (reg_val == 0x27)
				aw->chipid = AW22XXX_CHIP_AW22127;
			else if (reg_val == 0x18)
				aw->chipid = AW22XXX_CHIP_AW22118;
			dev_info(aw->dev, "aw22xxx detected (dev_id=0x%02x, chip=%u)\n",
				 reg_val, aw->chipid);
			return 0;
		}
		msleep(1);
	}
	return -EINVAL;
}

static int aw22xxx_i2c_probe(struct i2c_client *client)
{
	struct aw22xxx *aw;
	struct device_node *np = client->dev.of_node, *child;
	u32 brightness = 0x80, max_brightness = 0xff;
	const char *led_name = AW22XXX_NAME;
	u8 int_val = 0;
	int ret;

	if (!i2c_check_functionality(client->adapter, I2C_FUNC_I2C))
		return -EIO;

	aw = devm_kzalloc(&client->dev, sizeof(*aw), GFP_KERNEL);
	if (!aw)
		return -ENOMEM;

	aw->i2c = client;
	aw->dev = &client->dev;
	aw->imax = 8;
	i2c_set_clientdata(client, aw);
	mutex_init(&aw->cfg_lock);

	aw->reset_gpio = devm_gpiod_get_optional(&client->dev, "reset", GPIOD_OUT_LOW);
	if (IS_ERR(aw->reset_gpio)) {
		dev_warn(&client->dev, "reset gpio get failed: %ld\n",
			 PTR_ERR(aw->reset_gpio));
		aw->reset_gpio = NULL;
	}

	aw->irq_gpio = devm_gpiod_get_optional(&client->dev, "irq", GPIOD_IN);
	if (IS_ERR(aw->irq_gpio)) {
		dev_warn(&client->dev, "irq gpio get failed: %ld\n",
			 PTR_ERR(aw->irq_gpio));
		aw->irq_gpio = NULL;
	}

	aw22xxx_hw_reset(aw);

	ret = aw22xxx_read_chipid(aw);
	if (ret < 0) {
		dev_err(&client->dev, "aw22xxx_read_chipid failed: %d\n", ret);
		return ret;
	}

	if (aw->irq_gpio) {
		aw->irq = gpiod_to_irq(aw->irq_gpio);
		if (aw->irq > 0) {
			aw22xxx_i2c_read(aw, REG_INTST, &int_val);
			aw22xxx_i2c_read(aw, REG_INTCR, &int_val);
			aw22xxx_i2c_write(aw, REG_INTCR, int_val | 0x01);
			ret = devm_request_threaded_irq(&client->dev, aw->irq,
							NULL, aw22xxx_irq,
							IRQF_TRIGGER_FALLING | IRQF_ONESHOT,
							"aw22xxx", aw);
			if (ret) {
				dev_warn(&client->dev, "request irq %d failed: %d\n",
					 aw->irq, ret);
				aw->skip_irq = true;
			}
		} else {
			aw->skip_irq = true;
		}
	} else {
		aw->skip_irq = true;
	}

	if (np) {
		for_each_child_of_node(np, child) {
			of_property_read_string(child, "aw22xxx,name", &led_name);
			of_property_read_u32(child, "aw22xxx,imax", &aw->imax);
			of_property_read_u32(child, "aw22xxx,brightness", &brightness);
			of_property_read_u32(child, "aw22xxx,max_brightness", &max_brightness);
		}
	}

	INIT_WORK(&aw->brightness_work, aw22xxx_brightness_work);
	INIT_WORK(&aw->task_work, aw22xxx_task_work);
	INIT_WORK(&aw->fw_work, aw22xxx_fw_work_routine);
	INIT_WORK(&aw->cfg_work, aw22xxx_cfg_work_routine);

	aw->cdev.name = led_name;
	aw->cdev.brightness = brightness;
	aw->cdev.max_brightness = max_brightness;
	aw->cdev.brightness_set = aw22xxx_set_brightness;

	ret = devm_led_classdev_register(&client->dev, &aw->cdev);
	if (ret) {
		dev_err(&client->dev, "unable to register led: %d\n", ret);
		return ret;
	}

	ret = sysfs_create_group(&aw->cdev.dev->kobj, &aw22xxx_attribute_group);
	if (ret)
		dev_warn(&client->dev, "led sysfs create failed: %d\n", ret);

	ret = device_create_file(&client->dev, &dev_attr_tran_led_cmd);
	if (ret)
		dev_warn(&client->dev, "tran_led_cmd create failed: %d\n", ret);

	aw->led_kobj = kobject_create_and_add("led", NULL);
	if (aw->led_kobj) {
		ret = sysfs_create_link(aw->led_kobj, &client->dev.kobj, "led");
		if (ret)
			dev_warn(&client->dev, "sysfs_create_link failed: %d\n", ret);
	}

	hrtimer_init(&aw->fw_timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
	aw->fw_timer.function = aw22xxx_fw_timer_func;
	hrtimer_start(&aw->fw_timer, ms_to_ktime(2000), HRTIMER_MODE_REL);

	dev_info(&client->dev, "aw22xxx probed (%s)\n", AW22XXX_DRIVER_VERSION);
	return 0;
}

static void aw22xxx_i2c_remove(struct i2c_client *client)
{
	struct aw22xxx *aw = i2c_get_clientdata(client);

	hrtimer_cancel(&aw->fw_timer);
	cancel_work_sync(&aw->fw_work);
	cancel_work_sync(&aw->cfg_work);
	cancel_work_sync(&aw->task_work);
	cancel_work_sync(&aw->brightness_work);
	if (aw->led_kobj) {
		sysfs_remove_link(aw->led_kobj, "led");
		kobject_put(aw->led_kobj);
	}
	device_remove_file(&client->dev, &dev_attr_tran_led_cmd);
	sysfs_remove_group(&aw->cdev.dev->kobj, &aw22xxx_attribute_group);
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
