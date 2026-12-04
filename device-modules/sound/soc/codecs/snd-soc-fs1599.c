// SPDX-License-Identifier: GPL-2.0
/*
 * snd-soc-fs1599 - FourSemi FS1599 smart PA codec driver (6.6 port)
 * Reconstructed from 5.10 stock module RE for TECNO LH8n.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <linux/delay.h>
#include <linux/mutex.h>
#include <sound/soc.h>
#include <sound/pcm.h>

#define FS1599_NAME "fs1599"

#define FS1599_REG_STATUS	0x0e
#define FS1599_REG_SYSCTRL	0x10
#define FS1599_REG_AMPCTRL	0x11
#define FS1599_REG_ACCKEY	0x1f
#define FS1599_REG_BSTCTRL	0xc0

#define FS1599_ACCKEY_UNLOCK	0xca91
#define FS1599_SYSCTRL_RESET	0x0002
#define FS1599_SYSCTRL_PWDN	0x0001
#define FS1599_SYSCTRL_PWRON	0x0000
#define FS1599_AMPCTRL_ON	0x00c0

struct fs1599_priv {
	struct i2c_client *client;
	struct mutex lock;
	struct snd_soc_component_driver component;
	struct snd_soc_dai_driver dai;
	struct snd_soc_dapm_widget output;
	struct snd_soc_dapm_route route;
	bool initialized;
	bool powered;
};

static int fs1599_reg_write(struct fs1599_priv *fs, u8 reg, u16 val)
{
	u8 buf[3] = { reg, (u8)(val >> 8), (u8)(val & 0xff) };
	struct i2c_msg msg = {
		.addr = fs->client->addr,
		.flags = 0,
		.len = sizeof(buf),
		.buf = buf,
	};
	int ret, retry;

	for (retry = 0; retry < 5; retry++) {
		ret = i2c_transfer(fs->client->adapter, &msg, 1);
		if (ret == 1)
			return 0;
		usleep_range(5000, 5100);
	}
	dev_err(&fs->client->dev, "i2c write reg 0x%02x failed: %d\n", reg, ret);
	return ret < 0 ? ret : -EIO;
}

static int fs1599_reg_read(struct fs1599_priv *fs, u8 reg, u16 *val)
{
	u8 rbuf[2] = { 0 };
	struct i2c_msg msgs[2] = {
		{
			.addr = fs->client->addr,
			.flags = 0,
			.len = 1,
			.buf = &reg,
		},
		{
			.addr = fs->client->addr,
			.flags = I2C_M_RD,
			.len = 2,
			.buf = rbuf,
		},
	};
	int ret, retry;

	for (retry = 0; retry < 5; retry++) {
		ret = i2c_transfer(fs->client->adapter, msgs, 2);
		if (ret == 2) {
			*val = ((u16)rbuf[0] << 8) | rbuf[1];
			return 0;
		}
		usleep_range(5000, 5100);
	}
	dev_err(&fs->client->dev, "i2c read reg 0x%02x failed: %d\n", reg, ret);
	return ret < 0 ? ret : -EIO;
}

static int fs1599_reg_init(struct fs1599_priv *fs)
{
	u16 status = 0;
	int ret, retry;

	for (retry = 0; retry < 5; retry++) {
		ret = fs1599_reg_write(fs, FS1599_REG_SYSCTRL, FS1599_SYSCTRL_RESET);
		if (ret < 0)
			continue;
		usleep_range(15000, 15100);
		ret = fs1599_reg_write(fs, FS1599_REG_SYSCTRL, FS1599_SYSCTRL_PWDN);
		if (ret < 0)
			continue;
		ret = fs1599_reg_read(fs, FS1599_REG_STATUS, &status);
		if (ret == 0 && (status == 0x0003 || status == 0x0300)) {
			fs->initialized = true;
			return 0;
		}
	}
	dev_warn(&fs->client->dev, "fs1599 init status=0x%04x\n", status);
	return ret < 0 ? ret : -ETIMEDOUT;
}

static int fs1599_start_up(struct fs1599_priv *fs)
{
	int ret = 0;

	if (!fs->initialized) {
		ret = fs1599_reg_init(fs);
		if (ret)
			goto out;
	}

	ret = fs1599_reg_write(fs, FS1599_REG_ACCKEY, FS1599_ACCKEY_UNLOCK);
	if (ret)
		goto out;
	ret = fs1599_reg_write(fs, FS1599_REG_BSTCTRL, 0x0010);
	if (ret)
		goto out;
	ret = fs1599_reg_write(fs, FS1599_REG_SYSCTRL, FS1599_SYSCTRL_PWRON);
	if (ret)
		goto out;
	ret = fs1599_reg_write(fs, FS1599_REG_AMPCTRL, FS1599_AMPCTRL_ON);
	if (ret)
		goto out;
	usleep_range(10000, 10100);
	ret = fs1599_reg_write(fs, FS1599_REG_BSTCTRL, 0x0000);
	if (ret)
		goto out;
	ret = fs1599_reg_write(fs, FS1599_REG_ACCKEY, 0x0000);
	if (ret)
		goto out;
	fs->powered = true;
out:
	return ret;
}

static int fs1599_shut_down(struct fs1599_priv *fs)
{
	int ret = 0;

	ret = fs1599_reg_write(fs, FS1599_REG_AMPCTRL, 0x0000);
	if (ret)
		goto out;
	usleep_range(20000, 20100);
	ret = fs1599_reg_write(fs, FS1599_REG_SYSCTRL, FS1599_SYSCTRL_PWDN);
	if (ret)
		goto out;
	fs->powered = false;
out:
	return ret;
}

static int fs1599_hw_params(struct snd_pcm_substream *substream,
			    struct snd_pcm_hw_params *params,
			    struct snd_soc_dai *dai)
{
	struct fs1599_priv *fs = snd_soc_component_get_drvdata(dai->component);
	int ret = 0;

	if (!fs || !fs->client)
		return -ENODEV;

	mutex_lock(&fs->lock);
	if (!fs->initialized)
		ret = fs1599_reg_init(fs);
	mutex_unlock(&fs->lock);
	return ret;
}

static int fs1599_mute(struct snd_soc_dai *dai, int mute, int direction)
{
	struct fs1599_priv *fs = snd_soc_component_get_drvdata(dai->component);
	int ret;

	if (!fs || !fs->client)
		return -ENODEV;

	/* The I2S0 reference link must not change playback power. */
	if (direction != SNDRV_PCM_STREAM_PLAYBACK)
		return 0;

	mutex_lock(&fs->lock);
	if (mute)
		ret = fs1599_shut_down(fs);
	else
		ret = fs1599_start_up(fs);
	mutex_unlock(&fs->lock);
	return ret;
}

static const struct snd_soc_dai_ops fs1599_dai_ops = {
	.hw_params = fs1599_hw_params,
	.mute_stream = fs1599_mute,
};

static const struct snd_soc_dai_driver fs1599_dai = {
	.name = "fs1599-aif",
	.playback = {
		.stream_name = "Playback",
		.channels_min = 1,
		.channels_max = 2,
		.rates = SNDRV_PCM_RATE_8000_48000,
		.formats = SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE |
			   SNDRV_PCM_FMTBIT_S32_LE,
	},
	.ops = &fs1599_dai_ops,
};

static const struct snd_soc_component_driver soc_component_dev_fs1599 = {
	.name = FS1599_NAME,
};

static int fs1599_i2c_probe(struct i2c_client *client)
{
	struct fs1599_priv *fs1599;
	const char *speaker_name;

	fs1599 = devm_kzalloc(&client->dev, sizeof(*fs1599), GFP_KERNEL);
	if (!fs1599)
		return -ENOMEM;

	fs1599->client = client;
	mutex_init(&fs1599->lock);
	i2c_set_clientdata(client, fs1599);

	/*
	 * Chip init is best-effort: the component must always register so
	 * the sound card can bind; power-up retries it on first use.
	 */
	fs1599_reg_init(fs1599);

	/* Keep the two codecs' DAIs and DAPM endpoints distinct. */
	fs1599->dai = fs1599_dai;
	fs1599->dai.name = devm_kasprintf(&client->dev, GFP_KERNEL,
					 "fs1599-aif-%s", dev_name(&client->dev));
	fs1599->dai.playback.stream_name = devm_kasprintf(&client->dev, GFP_KERNEL,
					 "fs1599-%s Playback", dev_name(&client->dev));
	speaker_name = devm_kasprintf(&client->dev, GFP_KERNEL,
				     "fs1599-%s Speaker", dev_name(&client->dev));
	if (!fs1599->dai.name || !fs1599->dai.playback.stream_name || !speaker_name)
		return -ENOMEM;

	fs1599->output = SND_SOC_DAPM_OUTPUT(speaker_name);
	fs1599->route.sink = speaker_name;
	fs1599->route.source = fs1599->dai.playback.stream_name;
	fs1599->component = soc_component_dev_fs1599;
	fs1599->component.name = dev_name(&client->dev);
	fs1599->component.dapm_widgets = &fs1599->output;
	fs1599->component.num_dapm_widgets = 1;
	fs1599->component.dapm_routes = &fs1599->route;
	fs1599->component.num_dapm_routes = 1;

	return devm_snd_soc_register_component(&client->dev, &fs1599->component,
					       &fs1599->dai, 1);
}

static void fs1599_i2c_remove(struct i2c_client *client)
{
	struct fs1599_priv *fs1599 = i2c_get_clientdata(client);

	if (fs1599) {
		mutex_lock(&fs1599->lock);
		if (fs1599->powered)
			fs1599_shut_down(fs1599);
		mutex_unlock(&fs1599->lock);
	}
}

static const struct i2c_device_id fs1599_i2c_id[] = {
	{ FS1599_NAME, 0 },
	{ }
};
MODULE_DEVICE_TABLE(i2c, fs1599_i2c_id);

static const struct of_device_id fs1599_of_match[] = {
	{ .compatible = "foursemi,fs15xx" },
	{ .compatible = "foursemi,fs1599" },
	{ }
};
MODULE_DEVICE_TABLE(of, fs1599_of_match);

static struct i2c_driver fs1599_i2c_driver = {
	.driver = {
		.name = FS1599_NAME,
		.of_match_table = fs1599_of_match,
	},
	.probe = fs1599_i2c_probe,
	.remove = fs1599_i2c_remove,
	.id_table = fs1599_i2c_id,
};

module_i2c_driver(fs1599_i2c_driver);

MODULE_DESCRIPTION("FourSemi FS1599 Smart PA Driver");
MODULE_LICENSE("GPL");
