// SPDX-License-Identifier: GPL-2.0
/*
 * trancam_driver_elapsedtime - Transsion Camera Driver Elapsedtime (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/ktime.h>

void (*perf_elapsedtime_init_fp)(void);
EXPORT_SYMBOL(perf_elapsedtime_init_fp);

void (*perf_elapsedtime_fp)(const char *name, ktime_t start);
EXPORT_SYMBOL(perf_elapsedtime_fp);

void trancam_drv_elapsedtime_init(void)
{
}
EXPORT_SYMBOL(trancam_drv_elapsedtime_init);

void trancam_drv_elapsedtime(const char *name, ktime_t start)
{
	s64 delta_us;

	if (!name)
		return;

	delta_us = ktime_us_delta(ktime_get(), start);
	pr_debug("trancam_elapsedtime: %s took %lld us\n", name, delta_us);
}
EXPORT_SYMBOL(trancam_drv_elapsedtime);

static int __init trancam_driver_elapsedtime_init(void)
{
	perf_elapsedtime_init_fp = trancam_drv_elapsedtime_init;
	perf_elapsedtime_fp = trancam_drv_elapsedtime;
	pr_info("trancam_driver_elapsedtime: initialized\n");
	return 0;
}

static void __exit trancam_driver_elapsedtime_exit(void)
{
	perf_elapsedtime_init_fp = NULL;
	perf_elapsedtime_fp = NULL;
}

module_init(trancam_driver_elapsedtime_init);
module_exit(trancam_driver_elapsedtime_exit);

MODULE_DESCRIPTION("TRANSSION CAM_DRV ELAPSEDTIME_UTILS");
MODULE_LICENSE("GPL v2");
