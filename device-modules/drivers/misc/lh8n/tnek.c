// SPDX-License-Identifier: GPL-2.0
/*
 * tnek - Transsion TNE Kernel Driver (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/list.h>
#include <linux/spinlock.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

struct tnek_node {
	struct list_head list;
	u32 event_id;
	size_t len;
	char data[256];
};

static LIST_HEAD(tne_queue);
static DEFINE_SPINLOCK(tne_lock);
static int tne_queue_len;
DECLARE_WAIT_QUEUE_HEAD(tne_pollwait);
DECLARE_WAIT_QUEUE_HEAD(tne_readwait);

struct tnek_node *tnek_create_node(u32 event_id, const char *data, size_t len)
{
	struct tnek_node *node;
	size_t copy_len;

	node = kzalloc(sizeof(*node), GFP_ATOMIC);
	if (!node)
		return NULL;

	node->event_id = event_id;
	if (data && len > 0) {
		copy_len = min(len, sizeof(node->data) - 1);
		memcpy(node->data, data, copy_len);
		node->len = copy_len;
	}
	return node;
}
EXPORT_SYMBOL(tnek_create_node);

void tnek_free_node(struct tnek_node *node)
{
	kfree(node);
}
EXPORT_SYMBOL(tnek_free_node);

struct tnek_node *tnek_get_node_from_list(void)
{
	struct tnek_node *node = NULL;
	unsigned long flags;

	spin_lock_irqsave(&tne_lock, flags);
	if (!list_empty(&tne_queue)) {
		node = list_first_entry(&tne_queue, struct tnek_node, list);
		list_del(&node->list);
		if (tne_queue_len > 0)
			tne_queue_len--;
	}
	spin_unlock_irqrestore(&tne_lock, flags);
	return node;
}
EXPORT_SYMBOL(tnek_get_node_from_list);

int tnek_get_tne_queue_len(void)
{
	unsigned long flags;
	int len;

	spin_lock_irqsave(&tne_lock, flags);
	len = tne_queue_len;
	spin_unlock_irqrestore(&tne_lock, flags);
	return len;
}
EXPORT_SYMBOL(tnek_get_tne_queue_len);

void tnek_wake_up_poll_and_read(void)
{
	wake_up_interruptible(&tne_pollwait);
	wake_up_interruptible(&tne_readwait);
}
EXPORT_SYMBOL(tnek_wake_up_poll_and_read);

int tnek_caller_api(u32 event_id, const char *data, size_t len)
{
	struct tnek_node *node;
	unsigned long flags;

	node = tnek_create_node(event_id, data, len);
	if (!node)
		return -ENOMEM;

	spin_lock_irqsave(&tne_lock, flags);
	if (tne_queue_len >= 64) {
		spin_unlock_irqrestore(&tne_lock, flags);
		tnek_free_node(node);
		return -ENOSPC;
	}
	list_add_tail(&node->list, &tne_queue);
	tne_queue_len++;
	spin_unlock_irqrestore(&tne_lock, flags);

	tnek_wake_up_poll_and_read();
	return 0;
}
EXPORT_SYMBOL(tnek_caller_api);

int tnek_api_init(void)
{
	return 0;
}
EXPORT_SYMBOL(tnek_api_init);

void tnek_api_exit(void)
{
	struct tnek_node *node, *tmp;
	unsigned long flags;

	spin_lock_irqsave(&tne_lock, flags);
	list_for_each_entry_safe(node, tmp, &tne_queue, list) {
		list_del(&node->list);
		kfree(node);
	}
	tne_queue_len = 0;
	spin_unlock_irqrestore(&tne_lock, flags);
}
EXPORT_SYMBOL(tnek_api_exit);

static int tnek_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int tnek_release(struct inode *inode, struct file *file)
{
	return 0;
}

static ssize_t tnek_read(struct file *file, char __user *buf, size_t count,
			 loff_t *ppos)
{
	struct tnek_node *node;
	size_t to_copy;

	if (wait_event_interruptible(tne_readwait, tnek_get_tne_queue_len() > 0))
		return -ERESTARTSYS;

	node = tnek_get_node_from_list();
	if (!node)
		return 0;

	to_copy = min(count, node->len);
	if (to_copy && copy_to_user(buf, node->data, to_copy)) {
		tnek_free_node(node);
		return -EFAULT;
	}
	tnek_free_node(node);
	return to_copy;
}

static ssize_t tnek_write(struct file *file, const char __user *buf,
			  size_t count, loff_t *ppos)
{
	return count;
}

static __poll_t tnek_poll(struct file *file, poll_table *wait)
{
	poll_wait(file, &tne_pollwait, wait);
	if (tnek_get_tne_queue_len() > 0)
		return EPOLLIN | EPOLLRDNORM;
	return 0;
}

static long tnek_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	return 0;
}

static const struct file_operations tnek_fops = {
	.owner = THIS_MODULE,
	.open = tnek_open,
	.release = tnek_release,
	.read = tnek_read,
	.write = tnek_write,
	.poll = tnek_poll,
	.unlocked_ioctl = tnek_ioctl,
	.compat_ioctl = compat_ptr_ioctl,
};

static struct miscdevice tnek_miscdev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "tne",
	.fops = &tnek_fops,
};

static int __init tnek_init(void)
{
	int ret;

	ret = misc_register(&tnek_miscdev);
	if (ret)
		pr_warn("tnek: misc_register failed: %d\n", ret);
	pr_info("tnek: initialized\n");
	return ret;
}

static void __exit tnek_exit(void)
{
	misc_deregister(&tnek_miscdev);
	tnek_api_exit();
}

module_init(tnek_init);
module_exit(tnek_exit);

MODULE_DESCRIPTION("Transsion TNE Kernel Driver");
MODULE_LICENSE("GPL");
