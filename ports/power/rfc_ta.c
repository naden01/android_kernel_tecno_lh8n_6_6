// SPDX-License-Identifier: GPL-2.0
/*
 * rfc_ta - Richtek/Transsion RFC proprietary travel adapter I2C driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <linux/pinctrl/consumer.h>
#include <linux/power_supply.h>
#include <linux/pm.h>
#include "charger_class.h"
#include "prop_ta_class.h"
#include "tran_common_class.h"

#define RFC_CMD_VERINFO		0xa0
#define RFC_CMD_FWCODE		0xa1
#define RFC_CMD_MFINFO		0xa2
#define RFC_CMD_DATECODE	0xa3
#define RFC_CMD_PWR_LMT		0xa4
#define RFC_CMD_MAX_VI		0xa5
#define RFC_CMD_MIN_VI		0xa6
#define RFC_CMD_OUT_VI		0xa7
#define RFC_CMD_STATUS		0xa8
#define RFC_CMD_TEMP		0xa9
#define RFC_CMD_OUT_CTRL	0xb0
#define RFC_CMD_MODE		0xb1
#define RFC_CMD_SET_VI		0xb2
#define RFC_CMD_WDT		0xb3

#define RFC_CRC8_POLY		0x07
#define RFC_I2C_RETRIES		10
#define RFC_VERIFY_RETRIES	5

static u8 rfc_crc8(const u8 *buf, size_t len)
{
	u8 crc = 0;
	size_t i;
	int bit;

	for (i = 0; i < len; i++) {
		crc ^= buf[i];
		for (bit = 0; bit < 8; bit++) {
			if (crc & 0x80)
				crc = (u8)((crc << 1) ^ RFC_CRC8_POLY);
			else
				crc <<= 1;
		}
	}
	return crc;
}

struct rfc_info {
	struct device *dev;
	struct i2c_client *i2c;
	struct prop_ta_classdev ta_cdev;
	struct mutex io_lock;
	struct mutex suspend_lock;
	struct tran_device *tran_dev;
	struct charger_device *dvchg;
	int shutdown_flag;
};

static bool rfc_ta_can_communicate(struct rfc_info *ri)
{
	struct power_supply *chg_psy;
	union power_supply_propval pval = { .intval = 0 };
	union com_propval tval = { .intval = 0 };

	if (!ri->tran_dev)
		ri->tran_dev = tran_get_by_name("adapter_control");

	chg_psy = power_supply_get_by_name("primary_chg");
	if (!chg_psy)
		chg_psy = power_supply_get_by_name("mtk-master-charger");
	if (!chg_psy)
		chg_psy = power_supply_get_by_name("charger");
	if (!chg_psy)
		return false;

	power_supply_get_property(chg_psy, POWER_SUPPLY_PROP_ONLINE, &pval);
	power_supply_put(chg_psy);
	if (pval.intval == 0)
		return false;

	if (ri->tran_dev) {
		tran_dev_get_prop(ri->tran_dev, 0x0e, &tval);
		if (tval.intval != 0)
			return false;
	}
	return true;
}

static struct charger_device *rfc_ta_get_dvchg(struct rfc_info *ri)
{
	if (!ri->dvchg)
		ri->dvchg = get_charger_by_name("primary_dvchg");
	return ri->dvchg;
}

static int rfc_ta_read_device(struct rfc_info *ri, u8 cmd, u32 len, void *data)
{
	u8 tx[2];
	u8 rx[16];
	struct charger_device *dvchg;
	int i, ret = -EINVAL;

	if (ri->shutdown_flag)
		return 0;
	if (len + 1 > sizeof(rx))
		return -EINVAL;

	pm_stay_awake(ri->dev);
	mutex_lock(&ri->suspend_lock);

	dvchg = rfc_ta_get_dvchg(ri);
	for (i = 0; i < RFC_I2C_RETRIES; i++) {
		if (!rfc_ta_can_communicate(ri)) {
			ret = -EINVAL;
			break;
		}
		if (dvchg) {
			charger_dev_i2c_trans(dvchg, true);
			usleep_range(300, 500);
		}

		tx[0] = cmd;
		tx[1] = rfc_crc8(tx, 1);
		ret = i2c_master_send(ri->i2c, tx, 2);
		if (ret < 0) {
			msleep(10);
			if (dvchg)
				charger_dev_i2c_trans(dvchg, false);
			continue;
		}

		usleep_range(800, 800);
		ret = i2c_master_recv(ri->i2c, rx, len + 1);
		if (ret < 0 || rx[len] != rfc_crc8(rx, len)) {
			ret = -EINVAL;
			msleep(10);
			if (dvchg)
				charger_dev_i2c_trans(dvchg, false);
			continue;
		}

		memcpy(data, rx, len);
		if (dvchg)
			charger_dev_i2c_trans(dvchg, false);
		ret = 0;
		break;
	}

	usleep_range(800, 800);
	mutex_unlock(&ri->suspend_lock);
	pm_relax(ri->dev);
	if (ret < 0)
		dev_err(ri->dev, "%s cmd=0x%02x len=%u fail(%d)\n",
			__func__, cmd, len, ret);
	return ret < 0 ? ret : 0;
}

static int rfc_ta_write_device(struct rfc_info *ri, u8 cmd, u32 len,
			       const void *data)
{
	u8 tx[16];
	struct charger_device *dvchg;
	int i, ret = -EINVAL;

	if (ri->shutdown_flag)
		return 0;
	if (len + 3 > sizeof(tx))
		return -EINVAL;

	pm_stay_awake(ri->dev);
	mutex_lock(&ri->suspend_lock);

	dvchg = rfc_ta_get_dvchg(ri);
	for (i = 0; i < RFC_I2C_RETRIES; i++) {
		if (!rfc_ta_can_communicate(ri)) {
			ret = -EINVAL;
			break;
		}
		if (dvchg) {
			charger_dev_i2c_trans(dvchg, true);
			usleep_range(300, 500);
		}

		tx[0] = cmd;
		tx[1] = (u8)len;
		memcpy(&tx[2], data, len);
		tx[len + 2] = rfc_crc8(tx, len + 2);
		ret = i2c_master_send(ri->i2c, tx, len + 3);
		if (ret < 0)
			msleep(10);
		if (dvchg)
			charger_dev_i2c_trans(dvchg, false);
		if (ret >= 0) {
			ret = 0;
			break;
		}
	}

	usleep_range(800, 800);
	mutex_unlock(&ri->suspend_lock);
	pm_relax(ri->dev);
	if (ret < 0)
		dev_err(ri->dev, "%s cmd=0x%02x len=%u fail(%d)\n",
			__func__, cmd, len, ret);
	return ret < 0 ? ret : 0;
}

static int rfc_write_verify(struct rfc_info *ri, u8 cmd, u32 len,
			    const void *data)
{
	u8 rb[8];
	int i, ret = -EINVAL;

	for (i = 0; i < RFC_VERIFY_RETRIES; i++) {
		ret = rfc_ta_write_device(ri, cmd, len, data);
		if (ret < 0) {
			udelay(20);
			continue;
		}
		udelay(20);
		ret = rfc_ta_read_device(ri, cmd, len, rb);
		if (ret < 0) {
			udelay(20);
			continue;
		}
		if (memcmp(rb, data, len) == 0)
			return 0;
		ret = -EINVAL;
		udelay(20);
	}
	return ret;
}

static int rfc_prop_ta_get_raw(struct prop_ta_classdev *cdev, u8 cmd,
			       u32 reg_len, u8 *buf, u32 len)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 tmp[8] = { 0 };
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, cmd, reg_len, tmp);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	memcpy(buf, tmp, min(len, reg_len));
	return 0;
}

static int rfc_prop_ta_get_verinfo(struct prop_ta_classdev *cdev, u8 *buf, u32 len)
{
	return rfc_prop_ta_get_raw(cdev, RFC_CMD_VERINFO, 4, buf, len);
}

static int rfc_prop_ta_get_fwcode(struct prop_ta_classdev *cdev, u8 *buf, u32 len)
{
	return rfc_prop_ta_get_raw(cdev, RFC_CMD_FWCODE, 4, buf, len);
}

static int rfc_prop_ta_get_mfinfo(struct prop_ta_classdev *cdev, u8 *buf, u32 len)
{
	return rfc_prop_ta_get_raw(cdev, RFC_CMD_MFINFO, 8, buf, len);
}

static int rfc_prop_ta_get_datecode(struct prop_ta_classdev *cdev, u8 *buf, u32 len)
{
	return rfc_prop_ta_get_raw(cdev, RFC_CMD_DATECODE, 4, buf, len);
}

static int rfc_prop_ta_get_power_limit(struct prop_ta_classdev *cdev, u32 *pwr_lmt)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le16 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_PWR_LMT, 2, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*pwr_lmt = le16_to_cpu(raw) / 10;
	return 0;
}

static int rfc_prop_ta_get_max_voltage(struct prop_ta_classdev *cdev, u32 *mv)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_MAX_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*mv = le32_to_cpu(raw) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_max_current(struct prop_ta_classdev *cdev, u32 *ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_MAX_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*ma = (le32_to_cpu(raw) >> 16) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_min_voltage(struct prop_ta_classdev *cdev, u32 *mv)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_MIN_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*mv = le32_to_cpu(raw) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_min_current(struct prop_ta_classdev *cdev, u32 *ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_MIN_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*ma = (le32_to_cpu(raw) >> 16) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_output_voltage(struct prop_ta_classdev *cdev, u32 *mv)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_OUT_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*mv = le32_to_cpu(raw) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_output_current(struct prop_ta_classdev *cdev, u32 *ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_OUT_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*ma = (le32_to_cpu(raw) >> 16) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_output_voltage_current(struct prop_ta_classdev *cdev,
						  u32 *mv, u32 *ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	u32 v;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_OUT_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	v = le32_to_cpu(raw);
	*mv = v & 0xffff;
	*ma = (v >> 16) & 0xffff;
	return 0;
}

static int rfc_prop_ta_get_status(struct prop_ta_classdev *cdev, u32 *status)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_STATUS, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*status = le32_to_cpu(raw);
	return 0;
}

static int rfc_prop_ta_get_output_control_support(struct prop_ta_classdev *cdev,
						  bool *sup)
{
	u32 status = 0;
	int ret = rfc_prop_ta_get_status(cdev, &status);

	if (ret < 0)
		return ret;
	*sup = !!(status & BIT(29));
	return 0;
}

static int rfc_prop_ta_get_max_power_duration(struct prop_ta_classdev *cdev,
					      u32 *dur)
{
	u32 status = 0, mark, pwr = 0;
	int ret = rfc_prop_ta_get_status(cdev, &status);

	if (ret < 0)
		return ret;
	mark = (status >> 12) & 0xf;
	if (mark != 0) {
		*dur = mark * 60;
		return 0;
	}
	ret = rfc_prop_ta_get_power_limit(cdev, &pwr);
	if (ret < 0)
		return ret;
	switch (pwr) {
	case 25:  *dur = 1800; break;
	case 33:  *dur = 1200; break;
	case 45:  *dur = 900;  break;
	case 68:  *dur = 300;  break;
	case 120: *dur = 180;  break;
	case 180: *dur = 60;   break;
	default:  *dur = 300;  break;
	}
	return 0;
}

static int rfc_prop_ta_get_temp1(struct prop_ta_classdev *cdev, u32 *temp)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 raw[2] = { 0 };
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_TEMP, 2, raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*temp = raw[0];
	return 0;
}

static int rfc_prop_ta_get_temp2(struct prop_ta_classdev *cdev, u32 *temp)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 raw[2] = { 0 };
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_TEMP, 2, raw);
	mutex_unlock(&ri->io_lock);
	if (ret < 0)
		return ret;
	*temp = raw[1];
	return 0;
}

static int rfc_prop_ta_set_output_control(struct prop_ta_classdev *cdev, u32 ctrl)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 val = ctrl & 1;
	int i, ret = -EINVAL;

	mutex_lock(&ri->io_lock);
	for (i = 0; i < RFC_VERIFY_RETRIES; i++) {
		ret = rfc_ta_write_device(ri, RFC_CMD_OUT_CTRL, 1, &val);
		if (ret == 0)
			break;
		udelay(20);
	}
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_set_mode(struct prop_ta_classdev *cdev, u32 mode)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 val = (u8)mode;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_write_verify(ri, RFC_CMD_MODE, 1, &val);
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_enable_wdt(struct prop_ta_classdev *cdev, bool en)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	u8 val = 0;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_MODE, 1, &val);
	if (ret == 0) {
		if (en)
			val |= BIT(1);
		else
			val &= ~BIT(1);
		ret = rfc_write_verify(ri, RFC_CMD_MODE, 1, &val);
	}
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_set_voltage(struct prop_ta_classdev *cdev, u32 mv)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	u32 v;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_SET_VI, 4, &raw);
	if (ret == 0) {
		v = (le32_to_cpu(raw) & 0xffff0000U) | (mv & 0xffffU);
		raw = cpu_to_le32(v);
		ret = rfc_write_verify(ri, RFC_CMD_SET_VI, 4, &raw);
	}
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_set_current(struct prop_ta_classdev *cdev, u32 ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = 0;
	u32 v;
	int ret;

	mutex_lock(&ri->io_lock);
	ret = rfc_ta_read_device(ri, RFC_CMD_SET_VI, 4, &raw);
	if (ret == 0) {
		v = (le32_to_cpu(raw) & 0x0000ffffU) | ((ma & 0xffffU) << 16);
		raw = cpu_to_le32(v);
		ret = rfc_write_verify(ri, RFC_CMD_SET_VI, 4, &raw);
	}
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_set_voltage_current(struct prop_ta_classdev *cdev,
					   u32 mv, u32 ma)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le32 raw = cpu_to_le32(((ma & 0xffffU) << 16) | (mv & 0xffffU));
	u8 mode = 0;
	int ret;

	dev_info(ri->dev, "%s %u %u\n", __func__, mv, ma);
	mutex_lock(&ri->io_lock);
	ret = rfc_write_verify(ri, RFC_CMD_SET_VI, 4, &raw);
	mutex_unlock(&ri->io_lock);
	if (ret == 0) {
		mutex_lock(&ri->io_lock);
		rfc_ta_read_device(ri, RFC_CMD_MODE, 1, &mode);
		mutex_unlock(&ri->io_lock);
		dev_info(ri->dev, "mode = 0x%02x\n", mode);
	}
	return ret;
}

static int rfc_prop_ta_set_wdt(struct prop_ta_classdev *cdev, u32 ms)
{
	struct rfc_info *ri = container_of(cdev, struct rfc_info, ta_cdev);
	__le16 raw = cpu_to_le16((u16)ms);
	int ret;

	dev_info(ri->dev, "%s %u\n", __func__, ms);
	mutex_lock(&ri->io_lock);
	ret = rfc_write_verify(ri, RFC_CMD_WDT, 2, &raw);
	mutex_unlock(&ri->io_lock);
	return ret;
}

static int rfc_prop_ta_authentication(struct prop_ta_classdev *cdev)
{
	return 0;
}

static int rfc_prop_ta_suspend(struct prop_ta_classdev *cdev)
{
	return 0;
}

static int rfc_prop_ta_resume(struct prop_ta_classdev *cdev)
{
	return 0;
}

static const struct prop_ta_ops rfc_prop_ta_ops = {
	.get_verinfo = rfc_prop_ta_get_verinfo,
	.get_fwcode = rfc_prop_ta_get_fwcode,
	.get_mfinfo = rfc_prop_ta_get_mfinfo,
	.get_datecode = rfc_prop_ta_get_datecode,
	.get_min_voltage = rfc_prop_ta_get_min_voltage,
	.get_max_voltage = rfc_prop_ta_get_max_voltage,
	.get_min_current = rfc_prop_ta_get_min_current,
	.get_max_current = rfc_prop_ta_get_max_current,
	.get_output_voltage = rfc_prop_ta_get_output_voltage,
	.get_output_current = rfc_prop_ta_get_output_current,
	.get_status = rfc_prop_ta_get_status,
	.get_temp1 = rfc_prop_ta_get_temp1,
	.get_temp2 = rfc_prop_ta_get_temp2,
	.set_output_control = rfc_prop_ta_set_output_control,
	.get_output_control_support = rfc_prop_ta_get_output_control_support,
	.set_mode = rfc_prop_ta_set_mode,
	.set_voltage = rfc_prop_ta_set_voltage,
	.set_current = rfc_prop_ta_set_current,
	.suspend = rfc_prop_ta_suspend,
	.resume = rfc_prop_ta_resume,
	.set_voltage_current = rfc_prop_ta_set_voltage_current,
	.get_output_voltage_current = rfc_prop_ta_get_output_voltage_current,
	.authentication = rfc_prop_ta_authentication,
	.enable_wdt = rfc_prop_ta_enable_wdt,
	.set_wdt = rfc_prop_ta_set_wdt,
	.get_power_limit = rfc_prop_ta_get_power_limit,
	.get_max_power_duration = rfc_prop_ta_get_max_power_duration,
};

static int rfc_ta_i2c_probe(struct i2c_client *client)
{
	struct rfc_info *ri;
	struct pinctrl *pinctrl;
	struct pinctrl_state *st;
	int ret;

	ri = devm_kzalloc(&client->dev, sizeof(*ri), GFP_KERNEL);
	if (!ri)
		return -ENOMEM;

	ri->dev = &client->dev;
	ri->i2c = client;
	mutex_init(&ri->io_lock);
	mutex_init(&ri->suspend_lock);
	i2c_set_clientdata(client, ri);

	pinctrl = devm_pinctrl_get(ri->dev);
	if (!IS_ERR(pinctrl)) {
		st = pinctrl_lookup_state(pinctrl, "i2c_sda_mode");
		if (!IS_ERR(st))
			pinctrl_select_state(pinctrl, st);
		st = pinctrl_lookup_state(pinctrl, "i2c_sclk_mode");
		if (!IS_ERR(st))
			pinctrl_select_state(pinctrl, st);
	}

	device_init_wakeup(ri->dev, true);
	ri->ta_cdev.name = "rfc_ta";
	ri->ta_cdev.ops = &rfc_prop_ta_ops;
	ret = devm_prop_ta_classdev_register(ri->dev, &ri->ta_cdev);
	if (ret < 0) {
		dev_err(ri->dev, "register prop_ta_classdev fail(%d)\n", ret);
		return ret;
	}

	dev_info(ri->dev, "rfc_ta probed successfully\n");
	return 0;
}

static void rfc_ta_i2c_remove(struct i2c_client *client)
{
}

static void rfc_ta_i2c_shutdown(struct i2c_client *client)
{
	struct rfc_info *ri = i2c_get_clientdata(client);

	if (ri)
		ri->shutdown_flag = 1;
}

static int rfc_ta_i2c_suspend(struct device *dev)
{
	struct rfc_info *ri = dev_get_drvdata(dev);

	if (ri)
		mutex_lock(&ri->suspend_lock);
	return 0;
}

static int rfc_ta_i2c_resume(struct device *dev)
{
	struct rfc_info *ri = dev_get_drvdata(dev);

	if (ri)
		mutex_unlock(&ri->suspend_lock);
	return 0;
}

static SIMPLE_DEV_PM_OPS(rfc_ta_pm_ops, rfc_ta_i2c_suspend, rfc_ta_i2c_resume);

static const struct of_device_id rfc_ta_of_match[] = {
	{ .compatible = "richtek,rfc_ta" },
	{ }
};
MODULE_DEVICE_TABLE(of, rfc_ta_of_match);

static const struct i2c_device_id rfc_ta_id_table[] = {
	{ "rfc_ta", 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, rfc_ta_id_table);

static struct i2c_driver rfc_ta_driver = {
	.driver = {
		.name = "rfc_ta",
		.of_match_table = rfc_ta_of_match,
		.pm = &rfc_ta_pm_ops,
	},
	.probe = rfc_ta_i2c_probe,
	.remove = rfc_ta_i2c_remove,
	.shutdown = rfc_ta_i2c_shutdown,
	.id_table = rfc_ta_id_table,
};

module_i2c_driver(rfc_ta_driver);

MODULE_DESCRIPTION("Richtek/Transsion RFC Travel Adapter I2C Driver");
MODULE_LICENSE("GPL");
