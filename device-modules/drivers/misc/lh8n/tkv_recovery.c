// SPDX-License-Identifier: GPL-2.0
/*
 * tkv_recovery - Transsion Key-Value Recovery /proc/tkv_recovery interface (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>

#define TKV_REC_BUF_SIZE 4096

static struct proc_dir_entry *tkv_rec_proc_entry;
static DEFINE_MUTEX(tkv_rec_lock);
static char tkv_rec_buf[TKV_REC_BUF_SIZE];
static size_t tkv_rec_len;

static int tkv_rec_proc_show(struct seq_file *m, void *v)
{
	mutex_lock(&tkv_rec_lock);
	if (tkv_rec_len > 0)
		seq_write(m, tkv_rec_buf, tkv_rec_len);
	mutex_unlock(&tkv_rec_lock);
	return 0;
}

static int tkv_rec_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, tkv_rec_proc_show, NULL);
}

static ssize_t tkv_rec_proc_write(struct file *file, const char __user *buf,
				  size_t count, loff_t *ppos)
{
	size_t to_copy;

	if (count == 0)
		return 0;

	to_copy = min_t(size_t, count, TKV_REC_BUF_SIZE - 1);
	mutex_lock(&tkv_rec_lock);
	if (copy_from_user(tkv_rec_buf, buf, to_copy)) {
		mutex_unlock(&tkv_rec_lock);
		return -EFAULT;
	}
	tkv_rec_buf[to_copy] = '\0';
	tkv_rec_len = to_copy;
	mutex_unlock(&tkv_rec_lock);
	return count;
}

static const struct proc_ops tkv_rec_proc_ops = {
	.proc_open = tkv_rec_proc_open,
	.proc_read = seq_read,
	.proc_write = tkv_rec_proc_write,
	.proc_lseek = seq_lseek,
	.proc_release = single_release,
};

static int __init tkv_recovery_init(void)
{
	tkv_rec_proc_entry = proc_create("tkv_recovery", 0644, NULL,
					 &tkv_rec_proc_ops);
	if (!tkv_rec_proc_entry) {
		pr_err("tkv_recovery: failed to create /proc/tkv_recovery\n");
		return -ENOMEM;
	}
	pr_info("tkv_recovery: /proc/tkv_recovery initialized\n");
	return 0;
}

static void __exit tkv_recovery_exit(void)
{
	proc_remove(tkv_rec_proc_entry);
}

module_init(tkv_recovery_init);
module_exit(tkv_recovery_exit);

MODULE_DESCRIPTION("Transsion TKV Recovery Driver");
MODULE_LICENSE("GPL");
