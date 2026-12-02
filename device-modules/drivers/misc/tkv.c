// SPDX-License-Identifier: GPL-2.0
/*
 * tkv - Transsion Key-Value /proc/tkv interface (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define TKV_BUF_SIZE 4096

static struct proc_dir_entry *tkv_proc_entry;
static DEFINE_MUTEX(tkv_lock);
static char tkv_buf[TKV_BUF_SIZE];
static size_t tkv_len;

static int tkv_proc_show(struct seq_file *m, void *v)
{
	mutex_lock(&tkv_lock);
	if (tkv_len > 0)
		seq_write(m, tkv_buf, tkv_len);
	mutex_unlock(&tkv_lock);
	return 0;
}

static int tkv_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, tkv_proc_show, NULL);
}

static ssize_t tkv_proc_write(struct file *file, const char __user *buf,
			      size_t count, loff_t *ppos)
{
	size_t to_copy;

	if (count == 0)
		return 0;

	to_copy = min_t(size_t, count, TKV_BUF_SIZE - 1);
	mutex_lock(&tkv_lock);
	if (copy_from_user(tkv_buf, buf, to_copy)) {
		mutex_unlock(&tkv_lock);
		return -EFAULT;
	}
	tkv_buf[to_copy] = '\0';
	tkv_len = to_copy;
	mutex_unlock(&tkv_lock);
	return count;
}

static const struct proc_ops tkv_proc_ops = {
	.proc_open = tkv_proc_open,
	.proc_read = seq_read,
	.proc_write = tkv_proc_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init tkv_init(void)
{
	tkv_proc_entry = proc_create("tkv", 0644, NULL, &tkv_proc_ops);
	if (!tkv_proc_entry) {
		pr_err("tkv: failed to create /proc/tkv\n");
		return -ENOMEM;
	}
	pr_info("tkv: /proc/tkv initialized\n");
	return 0;
}

static void __exit tkv_exit(void)
{
	proc_remove(tkv_proc_entry);
}

module_init(tkv_init);
module_exit(tkv_exit);

MODULE_DESCRIPTION("Transsion TKV Driver");
MODULE_LICENSE("GPL");
