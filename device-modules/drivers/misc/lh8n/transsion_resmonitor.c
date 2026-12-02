// SPDX-License-Identifier: GPL-2.0
/*
 * transsion_resmonitor - RLK Resource Monitor Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>

static int count = 10;
module_param(count, int, 0644);
static int find_pid_adj = 100;
module_param(find_pid_adj, int, 0644);
static int ignore_cpu_count;
module_param(ignore_cpu_count, int, 0644);
static int profile_second = 5;
module_param(profile_second, int, 0644);

static struct proc_dir_entry *rlk_monitor_dir;

static int rlk_monitor_show(struct seq_file *m, void *v)
{
	seq_puts(m, "ok\n");
	return 0;
}

static int rlk_monitor_open(struct inode *inode, struct file *file)
{
	return single_open(file, rlk_monitor_show, NULL);
}

static const struct proc_ops rlk_monitor_proc_ops = {
	.proc_open = rlk_monitor_open,
	.proc_read = seq_read,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init transsion_resmonitor_init(void)
{
	rlk_monitor_dir = proc_mkdir("rlk_monitor", NULL);
	if (rlk_monitor_dir) {
		proc_create("monitor_cpu", 0444, rlk_monitor_dir, &rlk_monitor_proc_ops);
		proc_create("monitor_cpu_lite", 0444, rlk_monitor_dir, &rlk_monitor_proc_ops);
		proc_create("monitor_mem", 0444, rlk_monitor_dir, &rlk_monitor_proc_ops);
		proc_create("show_adj", 0444, rlk_monitor_dir, &rlk_monitor_proc_ops);
		proc_create("show_battery", 0444, rlk_monitor_dir, &rlk_monitor_proc_ops);
	}
	pr_info("transsion_resmonitor: initialized\n");
	return 0;
}

static void __exit transsion_resmonitor_exit(void)
{
	remove_proc_subtree("rlk_monitor", NULL);
}

module_init(transsion_resmonitor_init);
module_exit(transsion_resmonitor_exit);

MODULE_DESCRIPTION("RLK ResourceMonitor driver");
MODULE_LICENSE("GPL");
