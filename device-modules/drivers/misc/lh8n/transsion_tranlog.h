/* SPDX-License-Identifier: GPL-2.0 */
/*
 * transsion_tranlog - Transsion kernel logging & athena notifier subsystem (6.6 port)
 */
#ifndef _TRANSSION_TRANLOG_H_
#define _TRANSSION_TRANLOG_H_

#include <linux/notifier.h>
#include <linux/types.h>

struct tranlog_msg;

void tranlog_write(const char *fmt, ...);
void tranlog_local(const char *tag, const char *fmt, ...);
void tranlog_local_log_nodel(const char *tag, const char *fmt, ...);
int tranlog_dump(char *buf, size_t size);
void tranlog_dump_trigger(int reason);

int tranlog_setnv_s32(const char *name, s32 val);
int tranlog_setnv_s64(const char *name, s64 val);
int tranlog_setnv_string(const char *name, const char *val);
int tranlog_getnv_s32(const char *name, s32 *val);
int tranlog_getnv_s64(const char *name, s64 *val);
int set_nv_watchlist(const char *name);

struct tranlog_msg *alloc_msg(void);
void free_msg(struct tranlog_msg *msg);
int submit_msg(struct tranlog_msg *msg);
int msg_put_int(struct tranlog_msg *msg, const char *key, int val);
int msg_put_long(struct tranlog_msg *msg, const char *key, long val);
int msg_put_ll(struct tranlog_msg *msg, const char *key, long long val);
int msg_put_string(struct tranlog_msg *msg, const char *key, const char *val);

int register_athena_notifier(struct notifier_block *nb);
int unregister_athena_notifier(struct notifier_block *nb);
bool is_tid_enable(u64 tid);

#endif /* _TRANSSION_TRANLOG_H_ */
