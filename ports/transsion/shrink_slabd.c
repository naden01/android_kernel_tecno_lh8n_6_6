// SPDX-License-Identifier: GPL-2.0
/*
 * shrink_slabd - Transsion Async Slab Shrinker (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/wait.h>
#include <linux/kthread.h>
#include <linux/cpumask.h>
#include <linux/atomic.h>

DECLARE_WAIT_QUEUE_HEAD(shrink_slabd_wait);
EXPORT_SYMBOL(shrink_slabd_wait);

static atomic_t shrink_slabd_pending = ATOMIC_INIT(0);
static struct task_struct *shrink_slabd_task;

void wakeup_shrink_slabd(void)
{
	atomic_set(&shrink_slabd_pending, 1);
	wake_up_interruptible(&shrink_slabd_wait);
}
EXPORT_SYMBOL(wakeup_shrink_slabd);

void set_async_slabd_cpus(struct task_struct *task, const struct cpumask *mask)
{
	if (task && mask)
		set_cpus_allowed_ptr(task, mask);
}
EXPORT_SYMBOL(set_async_slabd_cpus);

static int kshrink_slabd_func(void *data)
{
	while (!kthread_should_stop()) {
		wait_event_interruptible(shrink_slabd_wait,
					 atomic_read(&shrink_slabd_pending) ||
					 kthread_should_stop());
		if (kthread_should_stop())
			break;
		atomic_set(&shrink_slabd_pending, 0);
	}
	return 0;
}

static int __init shrink_slabd_init(void)
{
	shrink_slabd_task = kthread_run(kshrink_slabd_func, NULL, "kshrink_slabd");
	if (IS_ERR(shrink_slabd_task)) {
		long err = PTR_ERR(shrink_slabd_task);

		shrink_slabd_task = NULL;
		return err;
	}
	pr_info("shrink_slabd: initialized\n");
	return 0;
}

static void __exit shrink_slabd_exit(void)
{
	if (shrink_slabd_task) {
		kthread_stop(shrink_slabd_task);
		shrink_slabd_task = NULL;
	}
}

module_init(shrink_slabd_init);
module_exit(shrink_slabd_exit);

MODULE_DESCRIPTION("Transsion Async Slab Shrinker");
MODULE_LICENSE("GPL");
