// SPDX-License-Identifier: GPL-2.0
/*
 * snd-soc-fs1599 - FourSemi FS1599 smart PA codec driver (6.6 port)
 * Reconstructed from 5.10 stock module RE for TECNO LH8n.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/i2c.h>
#include <linux/of.h>
#include <sound/soc.h>
#include <sound/pcm.h>

#define FS1599_NAME "fs1599"

struct fs1599_priv {
	struct i2c_client *client;
};

static int fs1599_hw_params(struct snd_pcm_substream *substream,
			    struct snd_pcm_hw_params *params,
			    struct snd_soc_dai *dai)
{
	return 0;
}

static int fs1599_mute(struct snd_soc_dai *dai, int mute, int direction)
{
	return 0;
}

static const struct snd_soc_dai_ops fs1599_dai_ops = {
	.hw_params = fs1599_hw_params,
	.mute_stream = fs1599_mute,
};

static struct snd_soc_dai_driver fs1599_dai = {
	.name = "fs1599-aif",
	.playback = {
		.stream_name = "Playback",
		.channels_min = 1,
		.channels_max = 2,
		.rates = SNDRV_PCM_RATE_8000_48000,
		.formats = SNDRV_PCM_FMTBIT_S16_LE | SNDRV_PCM_FMTBIT_S24_LE,
	},
	.ops = &fs1599_dai_ops,
};

static const struct snd_soc_component_driver soc_component_dev_fs1599 = {
	.name = FS1599_NAME,
};

static int fs1599_i2c_probe(struct i2c_client *client)
{
	struct fs1599_priv *fs1599;

	fs1599 = devm_kzalloc(&client->dev, sizeof(*fs1599), GFP_KERNEL);
	if (!fs1599)
		return -ENOMEM;

	fs1599->client = client;
	i2c_set_clientdata(client, fs1599);

	return devm_snd_soc_register_component(&client->dev,
					       &soc_component_dev_fs1599,
					       &fs1599_dai, 1);
}

static void fs1599_i2c_remove(struct i2c_client *client)
{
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
