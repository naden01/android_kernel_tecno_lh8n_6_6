// SPDX-License-Identifier: GPL-2.0
/*
 * transsion_tranlog - Transsion kernel logging & athena notifier subsystem (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/mutex.h>
#include <linux/notifier.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/stdarg.h>
#include "transsion_tranlog.h"

struct tranlog_msg {
	char buf[512];
	size_t len;
};

static BLOCKING_NOTIFIER_HEAD(athena_notifier_list);
static DEFINE_MUTEX(tranlog_lock);
static struct kobject *tranlog_kobj;
static int tranlog_enable = 1;

void tranlog_write(const char *fmt, ...)
{
	va_list args;
	char buf[256];

	if (!tranlog_enable || !fmt)
		return;

	va_start(args, fmt);
	vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	pr_info("tranlog: %s\n", buf);
}
EXPORT_SYMBOL(tranlog_write);

void tranlog_local(const char *tag, const char *fmt, ...)
{
	va_list args;
	char buf[256];

	if (!tranlog_enable || !fmt)
		return;

	va_start(args, fmt);
	vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	pr_info("tranlog[%s]: %s\n", tag ? tag : "local", buf);
}
EXPORT_SYMBOL(tranlog_local);

void tranlog_local_log_nodel(const char *tag, const char *fmt, ...)
{
	va_list args;
	char buf[256];

	if (!tranlog_enable || !fmt)
		return;

	va_start(args, fmt);
	vsnprintf(buf, sizeof(buf), fmt, args);
	va_end(args);
	pr_info("tranlog_nodel[%s]: %s\n", tag ? tag : "local", buf);
}
EXPORT_SYMBOL(tranlog_local_log_nodel);

int tranlog_dump(char *buf, size_t size)
{
	if (!buf || size == 0)
		return -EINVAL;
	buf[0] = '\0';
	return 0;
}
EXPORT_SYMBOL(tranlog_dump);

void tranlog_dump_trigger(int reason)
{
	pr_debug("tranlog: dump trigger reason=%d\n", reason);
}
EXPORT_SYMBOL(tranlog_dump_trigger);

int tranlog_setnv_s32(const char *name, s32 val)
{
	return name ? 0 : -EINVAL;
}
EXPORT_SYMBOL(tranlog_setnv_s32);

int tranlog_setnv_s64(const char *name, s64 val)
{
	return name ? 0 : -EINVAL;
}
EXPORT_SYMBOL(tranlog_setnv_s64);

int tranlog_setnv_string(const char *name, const char *val)
{
	return (name && val) ? 0 : -EINVAL;
}
EXPORT_SYMBOL(tranlog_setnv_string);

int tranlog_getnv_s32(const char *name, s32 *val)
{
	if (!name || !val)
		return -EINVAL;
	*val = 0;
	return 0;
}
EXPORT_SYMBOL(tranlog_getnv_s32);

int tranlog_getnv_s64(const char *name, s64 *val)
{
	if (!name || !val)
		return -EINVAL;
	*val = 0;
	return 0;
}
EXPORT_SYMBOL(tranlog_getnv_s64);

int set_nv_watchlist(const char *name)
{
	return name ? 0 : -EINVAL;
}
EXPORT_SYMBOL(set_nv_watchlist);

struct tranlog_msg *alloc_msg(void)
{
	return kzalloc(sizeof(struct tranlog_msg), GFP_KERNEL);
}
EXPORT_SYMBOL(alloc_msg);

void free_msg(struct tranlog_msg *msg)
{
	kfree(msg);
}
EXPORT_SYMBOL(free_msg);

int submit_msg(struct tranlog_msg *msg)
{
	if (!msg)
		return -EINVAL;
	pr_debug("tranlog_msg: %s\n", msg->buf);
	return 0;
}
EXPORT_SYMBOL(submit_msg);

int msg_put_int(struct tranlog_msg *msg, const char *key, int val)
{
	if (!msg || !key)
		return -EINVAL;
	msg->len += scnprintf(msg->buf + msg->len, sizeof(msg->buf) - msg->len,
			      "%s=%d;", key, val);
	return 0;
}
EXPORT_SYMBOL(msg_put_int);

int msg_put_long(struct tranlog_msg *msg, const char *key, long val)
{
	if (!msg || !key)
		return -EINVAL;
	msg->len += scnprintf(msg->buf + msg->len, sizeof(msg->buf) - msg->len,
			      "%s=%ld;", key, val);
	return 0;
}
EXPORT_SYMBOL(msg_put_long);

int msg_put_ll(struct tranlog_msg *msg, const char *key, long long val)
{
	if (!msg || !key)
		return -EINVAL;
	msg->len += scnprintf(msg->buf + msg->len, sizeof(msg->buf) - msg->len,
			      "%s=%lld;", key, val);
	return 0;
}
EXPORT_SYMBOL(msg_put_ll);

int msg_put_string(struct tranlog_msg *msg, const char *key, const char *val)
{
	if (!msg || !key || !val)
		return -EINVAL;
	msg->len += scnprintf(msg->buf + msg->len, sizeof(msg->buf) - msg->len,
			      "%s=%s;", key, val);
	return 0;
}
EXPORT_SYMBOL(msg_put_string);

int register_athena_notifier(struct notifier_block *nb)
{
	if (!nb)
		return -EINVAL;
	return blocking_notifier_chain_register(&athena_notifier_list, nb);
}
EXPORT_SYMBOL(register_athena_notifier);

int unregister_athena_notifier(struct notifier_block *nb)
{
	if (!nb)
		return -EINVAL;
	return blocking_notifier_chain_unregister(&athena_notifier_list, nb);
}
EXPORT_SYMBOL(unregister_athena_notifier);

bool is_tid_enable(u64 tid)
{
	return true;
}
EXPORT_SYMBOL(is_tid_enable);

static ssize_t enable_show(struct kobject *kobj, struct kobj_attribute *attr,
			   char *buf)
{
	return sysfs_emit(buf, "%d\n", tranlog_enable);
}

static ssize_t enable_store(struct kobject *kobj, struct kobj_attribute *attr,
			    const char *buf, size_t count)
{
	int val = 0;

	if (kstrtoint(buf, 0, &val) == 0) {
		mutex_lock(&tranlog_lock);
		tranlog_enable = val ? 1 : 0;
		mutex_unlock(&tranlog_lock);
	}
	return count;
}

static struct kobj_attribute enable_attr = __ATTR_RW(enable);

static struct attribute *tranlog_attrs[] = {
	&enable_attr.attr,
	NULL,
};

static const struct attribute_group tranlog_attr_group = {
	.attrs = tranlog_attrs,
};

static int __init transsion_tranlog_init(void)
{
	int ret;

	tranlog_kobj = kobject_create_and_add("tranlog", kernel_kobj);
	if (tranlog_kobj) {
		ret = sysfs_create_group(tranlog_kobj, &tranlog_attr_group);
		if (ret)
			pr_warn("transsion_tranlog: sysfs_create_group failed: %d\n", ret);
	}
	pr_info("transsion_tranlog: initialized\n");
	return 0;
}

static void __exit transsion_tranlog_exit(void)
{
	if (tranlog_kobj) {
		sysfs_remove_group(tranlog_kobj, &tranlog_attr_group);
		kobject_put(tranlog_kobj);
		tranlog_kobj = NULL;
	}
}

module_init(transsion_tranlog_init);
module_exit(transsion_tranlog_exit);

MODULE_DESCRIPTION("Transsion Kernel Log Driver");
MODULE_LICENSE("GPL");
