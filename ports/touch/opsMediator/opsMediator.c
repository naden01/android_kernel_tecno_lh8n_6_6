// SPDX-License-Identifier: GPL-2.0
/*
 * opsMediator - Display/Touch operation mediator for TECNO LH8n (6.6 port)
 * Reconstructed from 5.10 stock module RE.
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/notifier.h>
#include "opsMediator.h"

static BLOCKING_NOTIFIER_HEAD(tran_dsp_notifier_list);

static int (*tp_cmd_handle_fn)(int cmd, void *data);
static int (*lcm_disable_vdd_fn)(void);

int tran_dsp_register_client(struct notifier_block *nb)
{
	return blocking_notifier_chain_register(&tran_dsp_notifier_list, nb);
}
EXPORT_SYMBOL_GPL(tran_dsp_register_client);

int tran_dsp_unregister_client(struct notifier_block *nb)
{
	return blocking_notifier_chain_unregister(&tran_dsp_notifier_list, nb);
}
EXPORT_SYMBOL_GPL(tran_dsp_unregister_client);

int tran_dsp_notifier_call_chain(unsigned long val, void *v)
{
	return blocking_notifier_call_chain(&tran_dsp_notifier_list, val, v);
}
EXPORT_SYMBOL_GPL(tran_dsp_notifier_call_chain);

void tran_register_tp_func(void *func, int type)
{
	if (type == TRAN_TP_FUNC_CMD_HANDLE)
		tp_cmd_handle_fn = func;
	else if (type == TRAN_TP_FUNC_LCM_DISABLE_VDD)
		lcm_disable_vdd_fn = func;
	else
		pr_err("[OPS_MEDIATOR]%s %d: unknown tp function type (%d)\n",
		       __func__, __LINE__, type);
}
EXPORT_SYMBOL_GPL(tran_register_tp_func);

int ops_mediator_call_tp_cmd_handle(int cmd, void *data)
{
	if (tp_cmd_handle_fn)
		return tp_cmd_handle_fn(cmd, data);
	return 0;
}
EXPORT_SYMBOL_GPL(ops_mediator_call_tp_cmd_handle);

int tran_call_lcm_disable_vdd(void)
{
	if (lcm_disable_vdd_fn)
		return lcm_disable_vdd_fn();
	return 0;
}
EXPORT_SYMBOL_GPL(tran_call_lcm_disable_vdd);

static int __init ops_mediator_init(void)
{
	pr_info("[OPS_MEDIATOR] opsMediator initialized\n");
	return 0;
}

static void __exit ops_mediator_exit(void)
{
	pr_info("[OPS_MEDIATOR] opsMediator exited\n");
}

module_init(ops_mediator_init);
module_exit(ops_mediator_exit);

MODULE_DESCRIPTION("Transsion Display/Touch Ops Mediator");
MODULE_LICENSE("GPL");
