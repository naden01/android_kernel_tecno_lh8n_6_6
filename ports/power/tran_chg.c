// SPDX-License-Identifier: GPL-2.0
/*
 * tran_chg - Transsion Charging Manager & Thermal/JEITA Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/of.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/device.h>

static int memtest_input_current;
static int tran_bat_temp = 250;
static int tran_set_current;
static int tran_call_state;
static int pcb_thermal_debug;
static int tran_cam;
static int battery_qmax = 5000;
int g_tran_qmax = 5000;
EXPORT_SYMBOL(g_tran_qmax);

unsigned long saletoll_get_addtion_time(void)
{
	return 0;
}
EXPORT_SYMBOL(saletoll_get_addtion_time);
static int chg_capacity_test;
static int fg_coulomb;

static u32 pcb_temp_step_one = 43000;
static u32 pcb_cur_step_one = 200;
static u32 pcb_temp_step_two = 43000;
static u32 pcb_cur_step_two = 200;
static u32 pcb_min_chg_cur = 1000000;
static bool enable_pcb_tml;

static struct proc_dir_entry *limit_current_proc;

static int limit_current_show(struct seq_file *m, void *v)
{
	seq_printf(m, "%d\n", memtest_input_current);
	return 0;
}

static int limit_current_open(struct inode *inode, struct file *file)
{
	return single_open(file, limit_current_show, NULL);
}

static ssize_t limit_current_write(struct file *file, const char __user *buf,
				   size_t count, loff_t *ppos)
{
	char kbuf[32];
	size_t len = min(count, sizeof(kbuf) - 1);
	int val = 0;

	if (copy_from_user(kbuf, buf, len))
		return -EFAULT;
	kbuf[len] = '\0';
	if (kstrtoint(strim(kbuf), 10, &val) < 0)
		return -EINVAL;
	memtest_input_current = val;
	return count;
}

static const struct proc_ops limit_current_proc_ops = {
	.proc_open = limit_current_open,
	.proc_read = seq_read,
	.proc_write = limit_current_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

#define TRAN_CHG_ATTR(_name, _var) \
static ssize_t _name##_show(struct device *dev, struct device_attribute *attr, char *buf) \
{ \
	return sysfs_emit(buf, "%d\n", _var); \
} \
static ssize_t _name##_store(struct device *dev, struct device_attribute *attr, \
			     const char *buf, size_t count) \
{ \
	int val = 0; \
	if (kstrtoint(buf, 0, &val) == 0) \
		_var = val; \
	return count; \
} \
static DEVICE_ATTR_RW(_name)

TRAN_CHG_ATTR(BATTERY_QMAX, battery_qmax);
TRAN_CHG_ATTR(CHG_CAPACITY_TEST, chg_capacity_test);
TRAN_CHG_ATTR(fg_coulomb, fg_coulomb);
TRAN_CHG_ATTR(tran_bat_temp, tran_bat_temp);
TRAN_CHG_ATTR(tran_set_current, tran_set_current);
TRAN_CHG_ATTR(tran_call_state, tran_call_state);
TRAN_CHG_ATTR(pcb_thermal_debug, pcb_thermal_debug);
TRAN_CHG_ATTR(tran_cam, tran_cam);

static struct attribute *tran_chg_attrs[] = {
	&dev_attr_BATTERY_QMAX.attr,
	&dev_attr_CHG_CAPACITY_TEST.attr,
	&dev_attr_fg_coulomb.attr,
	&dev_attr_tran_bat_temp.attr,
	&dev_attr_tran_set_current.attr,
	&dev_attr_tran_call_state.attr,
	&dev_attr_pcb_thermal_debug.attr,
	&dev_attr_tran_cam.attr,
	NULL,
};

static const struct attribute_group tran_chg_attr_group = {
	.attrs = tran_chg_attrs,
};

static int tran_chg_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	int ret;

	if (np) {
		enable_pcb_tml = of_property_read_bool(np, "enable_pcb_tml");
		of_property_read_u32(np, "pcb_temp_step_one", &pcb_temp_step_one);
		of_property_read_u32(np, "pcb_cur_step_one", &pcb_cur_step_one);
		of_property_read_u32(np, "pcb_temp_step_two", &pcb_temp_step_two);
		of_property_read_u32(np, "pcb_cur_step_two", &pcb_cur_step_two);
		of_property_read_u32(np, "pcb_min_chg_cur", &pcb_min_chg_cur);
	}

	ret = sysfs_create_group(&pdev->dev.kobj, &tran_chg_attr_group);
	if (ret)
		dev_warn(&pdev->dev, "sysfs_create_group failed: %d\n", ret);

	if (!limit_current_proc)
		limit_current_proc = proc_create("tran_proc_limit_current_file",
						 0644, NULL,
						 &limit_current_proc_ops);

	dev_info(&pdev->dev, "tran_chg probed (pcb_tml=%d)\n", enable_pcb_tml);
	return 0;
}

static int tran_chg_remove(struct platform_device *pdev)
{
	sysfs_remove_group(&pdev->dev.kobj, &tran_chg_attr_group);
	proc_remove(limit_current_proc);
	limit_current_proc = NULL;
	return 0;
}

static const struct of_device_id tran_chg_of_match[] = {
	{ .compatible = "tran,chg_fun" },
	{ }
};
MODULE_DEVICE_TABLE(of, tran_chg_of_match);

static struct platform_driver tran_chg_driver = {
	.driver = {
		.name = "tran_chg",
		.of_match_table = tran_chg_of_match,
	},
	.probe = tran_chg_probe,
	.remove = tran_chg_remove,
};

module_platform_driver(tran_chg_driver);

MODULE_DESCRIPTION("Transsion Charging Manager Driver");
MODULE_LICENSE("GPL");
