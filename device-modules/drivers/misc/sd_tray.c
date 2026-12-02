// SPDX-License-Identifier: GPL-2.0
/*
 * sd_tray - Transsion SD Tray Status Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/gpio/consumer.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static struct gpio_desc *sd_tray_gpio;
static struct proc_dir_entry *sd_tray_proc;

static int sd_tray_proc_show(struct seq_file *m, void *v)
{
	int val = 1;

	if (sd_tray_gpio)
		val = gpiod_get_value_cansleep(sd_tray_gpio);
	seq_printf(m, "%d\n", val);
	return 0;
}

static int sd_tray_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, sd_tray_proc_show, NULL);
}

static const struct proc_ops sd_tray_proc_ops = {
	.proc_open = sd_tray_proc_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int sd_tray_probe(struct platform_device *pdev)
{
	sd_tray_gpio = devm_gpiod_get_optional(&pdev->dev, "sd-tray", GPIOD_IN);
	if (IS_ERR(sd_tray_gpio)) {
		dev_warn(&pdev->dev, "sd_tray gpio optional get err: %ld\n",
			 PTR_ERR(sd_tray_gpio));
		sd_tray_gpio = NULL;
	}
	if (!sd_tray_proc)
		sd_tray_proc = proc_create("sd_tray", 0444, NULL,
					   &sd_tray_proc_ops);
	dev_info(&pdev->dev, "sd_tray probed\n");
	return 0;
}

static int sd_tray_remove(struct platform_device *pdev)
{
	proc_remove(sd_tray_proc);
	sd_tray_proc = NULL;
	return 0;
}

static const struct of_device_id sd_tray_of_match[] = {
	{ .compatible = "transsion,sd_tray" },
	{ .compatible = "mediatek,sd_tray" },
	{ }
};
MODULE_DEVICE_TABLE(of, sd_tray_of_match);

static struct platform_driver sd_tray_driver = {
	.driver = {
		.name = "sd_tray",
		.of_match_table = sd_tray_of_match,
	},
	.probe = sd_tray_probe,
	.remove = sd_tray_remove,
};

module_platform_driver(sd_tray_driver);

MODULE_DESCRIPTION("Transsion SD Tray Status Driver");
MODULE_LICENSE("GPL");
