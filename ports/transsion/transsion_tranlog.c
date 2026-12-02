// SPDX-License-Identifier: GPL-2.0
/*
 * transsion_tranlog - Transsion kernel logging subsystem (6.6 port)
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/stdarg.h>
#include "transsion_tranlog.h"

void tranlog_write(const char *fmt, ...)
{
	struct va_format vaf;
	va_list args;

	va_start(args, fmt);
	vaf.fmt = fmt;
	vaf.va = &args;
	pr_info("[TRANLOG] %pV", &vaf);
	va_end(args);
}
EXPORT_SYMBOL_GPL(tranlog_write);

static int __init transsion_tranlog_init(void)
{
	pr_info("transsion_tranlog initialized\n");
	return 0;
}

static void __exit transsion_tranlog_exit(void)
{
	pr_info("transsion_tranlog exited\n");
}

module_init(transsion_tranlog_init);
module_exit(transsion_tranlog_exit);

MODULE_DESCRIPTION("Transsion Kernel Log Driver");
MODULE_LICENSE("GPL");
