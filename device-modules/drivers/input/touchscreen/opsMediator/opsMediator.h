// SPDX-License-Identifier: GPL-2.0
/*
 * opsMediator - Display/Touch operation mediator for TECNO LH8n (6.6 port)
 * Reconstructed from 5.10 stock module RE.
 */
#ifndef _OPS_MEDIATOR_H_
#define _OPS_MEDIATOR_H_

#include <linux/notifier.h>

enum tran_tp_func_type {
	TRAN_TP_FUNC_CMD_HANDLE = 0,
	TRAN_TP_FUNC_LCM_DISABLE_VDD = 1,
};

int tran_dsp_register_client(struct notifier_block *nb);
int tran_dsp_unregister_client(struct notifier_block *nb);
int tran_dsp_notifier_call_chain(unsigned long val, void *v);
void tran_register_tp_func(void *func, int type);
int ops_mediator_call_tp_cmd_handle(int cmd, void *data);
int tran_call_lcm_disable_vdd(void);

#endif /* _OPS_MEDIATOR_H_ */
