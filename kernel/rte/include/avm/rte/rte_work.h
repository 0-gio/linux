/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#ifndef _RTE_WORK_H_
#define _RTE_WORK_H_

#include <linux/wait.h>
#include <linux/sched.h>
#include <linux/sem.h>

/**
 * bestimmte Linuxfunktionalitaeten vom RTE Kontext aus triggern
 */
struct _rte_to_linux_ipi {
	enum  _rte_to_linux_ipi_func_type {
		wake_up_type = 0,
		schedule_work_type,
		schedule_delayed_work_type,
		queue_work_on_type,
		tasklet_hi_schedule_type,
		try_module_get_type,
		module_put_type,
		panic_type,
		call_type,
		wake_up_state_type,
		max_ipi_type
	} ipi_func_type;
	union  _rte_to_linux_ipi_params {
		struct _rte_wake_up_param {
			wait_queue_head_t *q;
			unsigned int mode;
			int nr_exclusive;
			void *key;
		} wake_up_param;
		struct _rte_schedule_work_param {
			struct work_struct *work;
		} schedule_work_param;
		struct _rte_schedule_delayed_work_param {
			struct delayed_work *dwork;
			unsigned long delay;
		} schedule_delayed_work_param;
		struct _rte_queue_work_on_param {
			int cpu;
			struct workqueue_struct *wq;
			struct work_struct *work;
		} queue_work_on_param;
		struct _rte_tasklet_hi_schedule_param {
			struct tasklet_struct *t;
		} tasklet_hi_schedule_param;
		struct _rte_module_param {
			struct module *module;
		} module_param;
		struct _panic_param {
			const char *debugstr;
		} panic_param;
		struct _call_param {
			void (*func)(void *func_param);
			void *func_param;
		} call_param;
		struct _rte_wake_up_state_param {
			struct task_struct *tsk;
			unsigned int state;
		} wake_up_state_param;
	} u;
	unsigned long cycle;
	unsigned long ts_jiffies;
	unsigned long ret_ip;
};

int rte_trigger_linux_ipi(int cpu, struct _rte_to_linux_ipi *obj);
bool _rte_schedule_work(struct work_struct *work);
bool _rte_schedule_delayed_work(struct delayed_work *dwork, unsigned long delay);
void _rte_tasklet_hi_schedule(struct tasklet_struct *t);
bool _rte_try_module_get(struct module *module);
void _rte_module_put(struct module *module);
int rte_to_linux_sync_ipi(int timeout);
int _rte_wake_up_state(struct task_struct *p, unsigned int state);
void rte_work_run(void);
bool _rte_queue_work_on(int cpu, struct workqueue_struct *wq,
					struct work_struct *work);
void _rte_up(struct semaphore *sem);
void _rte_wake_up(wait_queue_head_t *q, unsigned int mode,
				    int nr_exclusive, void *key);
void _rte_panic(const char *debugstr);
void _rte_call(int cpu, void (*call_func)(void *func_param), void *func_param);
#endif // #ifndef _RTE_WORK_H_
