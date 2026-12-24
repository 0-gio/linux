// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de>

#include <linux/export.h>
#include <linux/preempt.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/percpu.h>
#include <linux/init.h>
#include <linux/init_task.h>
#include <asm/thread_info.h>
#include <asm/traps.h>
#include <asm/smp.h>
#include <asm/cacheflush.h>
#include <linux/spinlock.h>
#include <linux/mutex.h>
#include <linux/slab.h>
#include <linux/interrupt.h>
#include <linux/version.h>

#include <linux/string.h>
#include <linux/errno.h>

#include <avm/enh/cycles.h>
#include <avm/rte/ipi.h>
#include <avm/rte/rte.h>

#if defined(CONFIG_PROC_FS)
#include <linux/proc_fs.h>
#endif

#define MAX_RTE_TO_LINUX_IPI_ENTRIES_ORDER  7
#define MAX_RTE_TO_LINUX_IPI_ENTRIES  (1 << MAX_RTE_TO_LINUX_IPI_ENTRIES_ORDER)

static int rte_linux_ipi;

#define DEBUG_EXTENDED_IPI
/**
 */
struct _rte_to_linux_ipi_queue {
	struct _rte_to_linux_ipi entry[MAX_RTE_TO_LINUX_IPI_ENTRIES];
	atomic_t read_idx;
	atomic_t write_idx;
	unsigned int last_jiffies;
	unsigned int error_once;
	unsigned int reset_stat;      /*--- Statistik nur im irq-Kontext reseten ---*/
	unsigned int max_handled;
	unsigned int max_latency;
	unsigned int useless_trigger;
	unsigned long long trigger_cycle_sum;
	unsigned int trigger_cnt;
	unsigned int trigger_cycle;
	atomic_t     queue_ovr;
	int          initialized;
#if defined(DEBUG_EXTENDED_IPI)
	unsigned long stat_count[max_ipi_type][2];
#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/
	spinlock_t qlock;
};

/**
 */
static inline unsigned int rte_queue_inc_idx(unsigned int idx)
{
	return ((idx + 1) & (MAX_RTE_TO_LINUX_IPI_ENTRIES - 1));
}

/**
 */
static inline unsigned int rte_queue_full(unsigned int read_idx, unsigned int write_idx)
{
	if (write_idx >= read_idx)
		return write_idx - read_idx;

	return MAX_RTE_TO_LINUX_IPI_ENTRIES - read_idx + write_idx;
}

struct _rte_to_linux_ipi_queue __percpu *gRTE_to_linux_ipi_queue;

#if defined(CONFIG_PROC_FS)
static const char * const name_ipi_type[] = {
		   [wake_up_type]               "wake_up_type",
		   [schedule_work_type]         "schedule_work_type",
		   [schedule_delayed_work_type] "schedule_delayed_work_type",
		   [queue_work_on_type]         "queue_work_on_type",
		   [tasklet_hi_schedule_type]   "tasklet_hi_schedule_type",
		   [try_module_get_type]        "try_module_get_type",
		   [module_put_type]            "module_put_type",
		   [panic_type]                 "panic_type",
		   [call_type]                  "call_type",
		   [wake_up_state_type]         "wake_up_state_type",
};
#if defined(DEBUG_EXTENDED_IPI)

/**
 */
static void display_extended_ipi_infos(int cpu, struct seq_file *m,
				       struct _rte_to_linux_ipi_queue *pq)
{
	unsigned int i;

	seq_printf(m, "[cpu=%d]Executed ipi-functions-sum%s:\n",
		   cpu, pq->reset_stat ? "" : " (since last call)");
	for (i = 0; i < max_ipi_type; i++) {
		if (pq->stat_count[i][0]) {
			seq_printf(m, "%26s: %16lu (%pS)\n",
				   name_ipi_type[i], pq->stat_count[i][0],
				   (void *)pq->stat_count[i][1]);
		}
	}
}

/**
 */
static void display_pending_ipi(int cpu, struct seq_file *m, struct _rte_to_linux_ipi_queue *pq)
{
	register unsigned int write_idx, read_idx;
	unsigned long flags;
	struct _rte_to_linux_ipi *param;

	rte_spin_lock_irqsave(&pq->qlock, flags);
	write_idx = atomic_read(&pq->write_idx);
	read_idx  = atomic_read(&pq->read_idx);
	if (read_idx != write_idx)
		seq_printf(m, "[cpu=%d]%u pending ipi-functions:\n",
			   cpu, rte_queue_full(read_idx, write_idx));

	while (read_idx != write_idx) {
		param = &pq->entry[read_idx];
		seq_printf(m, "[%u] %26s: is pending since %lu s (%pS)\n",
			   read_idx, name_ipi_type[param->ipi_func_type],
			   (jiffies - param->ts_jiffies) / HZ, (void *)param->ret_ip);
		read_idx = rte_queue_inc_idx(read_idx);
	}
	rte_spin_unlock_irqrestore(&pq->qlock, flags);
}
#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/

/**
 */
static int rte_ipi_proc_stat(struct seq_file *m, void *data __maybe_unused)
{
	unsigned int KHz = avm_get_cyclefreq() / 1000;
	int cpu;

	for_each_cpu(cpu, cpu_online_mask) {
		struct _rte_to_linux_ipi_queue *pq = per_cpu_ptr(gRTE_to_linux_ipi_queue, cpu);

		if (pq->initialized == 0)
			continue;

		if (pq->max_handled) {
			seq_printf(m, "[cpu=%u]Yield-to-Linux-Statistic:\n", cpu);
			seq_printf(m, "\tMax-Burst-Executed:  %20u\n", pq->max_handled);
			seq_printf(m, "\tMax-Trigger-Latency: %20lu us %s\n",
				   avm_cycles_to_usec(pq->max_latency),
				   pq->reset_stat ? "" : " (since last call)");
			if (pq->useless_trigger)
				seq_printf(m, "\tUseless trigger:     %20u\n",
					   pq->useless_trigger);
			if (atomic_read(&pq->queue_ovr))
				seq_printf(m, "\tQueue OVR:           %20u\n",
					   atomic_read(&pq->queue_ovr));
			if (pq->trigger_cnt) {
				unsigned long long period = pq->trigger_cycle_sum;

				do_div(period, pq->trigger_cnt);
				do_div(period, KHz);
				seq_printf(m, "\tavg Trigger-Period:  %20llu ms %s\n",
					   period, pq->reset_stat ? "" : " (since last call)");
			}
#if defined(DEBUG_EXTENDED_IPI)
			if (pq->trigger_cnt)
				display_extended_ipi_infos(cpu, m, pq);

#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/
		}
#if defined(DEBUG_EXTENDED_IPI)
		display_pending_ipi(cpu, m, pq);
#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/
		/* erst im Irq-Kontext reseten
		 * (somit geht Statistik im CRV nicht verloren falls IPI-Irq blockiert ist)
		 */
		pq->reset_stat = 1;
	}
	return 0;
}

/**
 */
static void rte_to_linux_reset_stat(struct _rte_to_linux_ipi_queue *pq)
{
#if defined(DEBUG_EXTENDED_IPI)
	unsigned int i;

	for (i = 0; i < max_ipi_type; i++)
		pq->stat_count[i][0] = 0;

#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/

	pq->reset_stat        = 0;
	pq->trigger_cycle_sum = 0;
	pq->trigger_cnt       = 0;
	pq->max_latency       = 0;
}

/**
 */
static int rte_ipi_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, rte_ipi_proc_stat, NULL);
}

/**
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 6, 0)
static const struct file_operations rte_ipi_proc_fops = {
	.open    = rte_ipi_proc_open,
	.read    = seq_read,
	.llseek  = seq_lseek,
	.release = single_release,
};
#else
static const struct proc_ops rte_ipi_proc_fops = {
	.proc_open    = rte_ipi_proc_open,
	.proc_read    = seq_read,
	.proc_lseek  = seq_lseek,
	.proc_release = single_release,
};
#endif

/**
 */
static int rte_ipi_proc_init(void)
{
	proc_create("rte_ipi", 0, NULL, &rte_ipi_proc_fops);
	return 0;
}
#endif /*--- #if defined(CONFIG_PROC_FS) ---*/

/**
 */
static void rte_queue_init(struct _rte_to_linux_ipi_queue *pq)
{
	rte_spin_lock_init(&pq->qlock);
	atomic_set(&pq->read_idx, 0);
	atomic_set(&pq->write_idx, 0);
	pq->initialized = 1;
}

/**
 * Kontext: RTE
 */
static int rte_enqueue(struct _rte_to_linux_ipi_queue *pq, struct _rte_to_linux_ipi *param,
			   unsigned long ret_ip)
{
	register unsigned int write_idx, read_idx, post_write_idx;
	unsigned long flags;

	BUG_ON(param->ipi_func_type >= max_ipi_type);
	rmb();
	rte_spin_lock_irqsave(&pq->qlock, flags);
	write_idx       = atomic_read(&pq->write_idx);
	read_idx        = atomic_read(&pq->read_idx);
	post_write_idx  = rte_queue_inc_idx(write_idx);
	if (unlikely(post_write_idx == read_idx)) {
		rte_spin_unlock_irqrestore(&pq->qlock, flags);
		if (pq->error_once == 0) {
			pq->error_once = pq->last_jiffies | 0x1;
			pr_err("[%s] ERROR ipi-queue overflow for %s %pS %u %u (last linux-ipi-irq before %lu s)\n",
			       __func__, name_ipi_type[param->ipi_func_type], (void *)ret_ip,
			       write_idx, read_idx, (jiffies - pq->last_jiffies) / HZ);
		} else if (((jiffies | 0x1) - pq->error_once) > (40 * HZ)) {
			/*--- ... nun reichts aber ... ---*/
			pq->error_once = jiffies | 0x1;
			rte_panic("ERROR RTE-IPI-IRQ do not work\n");
		}
		return 1;
	}
	param->ret_ip      = ret_ip;
	param->ts_jiffies  = jiffies;
	param->cycle = avm_get_cycles();
	memcpy(&pq->entry[write_idx], param, sizeof(struct _rte_to_linux_ipi));
	atomic_set(&pq->write_idx, post_write_idx);
	rte_spin_unlock_irqrestore(&pq->qlock, flags);
	return 0;
}

/**
 * Kontext: Linux-IRQ
 */
static int rte_dequeue(struct _rte_to_linux_ipi_queue *pq, struct _rte_to_linux_ipi *param)
{
	register unsigned int write_idx, read_idx;
	unsigned long flags;

	rte_spin_lock_irqsave(&pq->qlock, flags);
	rmb();
	write_idx = atomic_read(&pq->write_idx);
	read_idx  = atomic_read(&pq->read_idx);
	if (write_idx == read_idx) {
		rte_spin_unlock_irqrestore(&pq->qlock, flags);
		return 0;
	}
	memcpy(param, &pq->entry[read_idx], sizeof(struct _rte_to_linux_ipi));
#if defined(DEBUG_EXTENDED_IPI)
	pq->stat_count[param->ipi_func_type][0]++;
	pq->stat_count[param->ipi_func_type][1] = param->ret_ip;
#endif/*--- #if defined(DEBUG_EXTENDED_IPI) ---*/
	atomic_set(&pq->read_idx, rte_queue_inc_idx(read_idx));
	rte_spin_unlock_irqrestore(&pq->qlock, flags);
	return 1;
}

/**
 * Aufruf nur aus RTE-Kontext!
 * ret: 0 ok
 */
int rte_trigger_linux_ipi(int cpu, struct _rte_to_linux_ipi *obj)
{
	int ret = 0;
	struct _rte_to_linux_ipi_queue *pq = per_cpu_ptr(gRTE_to_linux_ipi_queue, cpu);

	BUG_ON(!is_rte_context());

	if (unlikely(!pq)) {
		ret = -1;
		return ret;
	}
	if (unlikely(rte_enqueue(pq, obj, _RET_IP_))) {
		atomic_inc(&pq->queue_ovr);
		ret = -1;
	}
	avm_rte_ipi_trigger_on(cpu, rte_linux_ipi);
	return ret;
}
EXPORT_SYMBOL(rte_trigger_linux_ipi);

void rte_work_run(void)
{
	struct _rte_to_linux_ipi_queue *pq;
	struct _rte_to_linux_ipi params;
	unsigned int max_handled = 0, timediff;

	// queue is not initialized
	if (!gRTE_to_linux_ipi_queue)
		return;

	pq = raw_cpu_ptr(gRTE_to_linux_ipi_queue);

	pr_debug("[%s] read=%u write=%u\n", __func__, atomic_read(&pq->read_idx),
		    atomic_read(&pq->write_idx));
	while (rte_dequeue(pq, &params)) {
		timediff = avm_get_cycles() - params.cycle;
		if (timediff > pq->max_latency)
			pq->max_latency = timediff;

		max_handled++;
		pr_debug("[%s] type %u read=%u write=%u\n", __func__, params.ipi_func_type,
			    atomic_read(&pq->read_idx), atomic_read(&pq->write_idx));
		switch (params.ipi_func_type) {
		case wake_up_type:
			pr_debug("[%s] wake_up_trigger(%px)\n", __func__, params.u.wake_up_param.q);
			__wake_up(params.u.wake_up_param.q,
					  params.u.wake_up_param.mode,
					  params.u.wake_up_param.nr_exclusive,
					  params.u.wake_up_param.key);
			break;
		case schedule_work_type:
			schedule_work(params.u.schedule_work_param.work);
			break;
		case schedule_delayed_work_type:
			schedule_delayed_work(params.u.schedule_delayed_work_param.dwork,
						params.u.schedule_delayed_work_param.delay);
			break;
		case queue_work_on_type:
			queue_work_on(params.u.queue_work_on_param.cpu,
						  params.u.queue_work_on_param.wq,
						  params.u.queue_work_on_param.work);
			break;
		case tasklet_hi_schedule_type:
			tasklet_hi_schedule(params.u.tasklet_hi_schedule_param.t);
			break;
		case try_module_get_type:
			pr_debug("%s: try_module_get(%px)\n", __func__, params.u.module_param.module);
			try_module_get(params.u.module_param.module);
			break;
		case module_put_type:
			pr_debug("%s: module_put(%px)\n", __func__, params.u.module_param.module);
			module_put(params.u.module_param.module);
			break;
		case panic_type:
			panic("%s\n", params.u.panic_param.debugstr);
			break;
		case call_type:
			if (params.u.call_param.func)
				params.u.call_param.func(params.u.call_param.func_param);
			break;
		case wake_up_state_type:
			pr_debug("[%s] wake_up_state_type(%s:%px, %x)\n", __func__,
				    params.u.wake_up_state_param.tsk->comm,
				    params.u.wake_up_state_param.tsk,
				    params.u.wake_up_state_param.state);
			wake_up_state(params.u.wake_up_state_param.tsk,
					params.u.wake_up_state_param.state);
			put_task_struct(params.u.wake_up_state_param.tsk);
			break;
		default:
			pr_err("%s:unknown type %u\n", __func__, params.ipi_func_type);
			break;
		}
	}
	if (pq->reset_stat)
		rte_to_linux_reset_stat(pq);

	if (pq->max_handled < max_handled) {
		pr_debug("%s: max queuefull %u\n", __func__, max_handled);
		pq->max_handled =  max_handled;
	} else {
		if (max_handled == 0)
			pq->useless_trigger++;
	}

	if (pq->trigger_cycle)
		pq->trigger_cycle_sum += (unsigned long long)(avm_get_cycles() - pq->trigger_cycle);

	pq->trigger_cnt++;
	pq->trigger_cycle = avm_get_cycles();
	pq->last_jiffies  = jiffies;
	pq->error_once    = 0;
}

/**
 * der (Linux-)IRQ-Kontext fuer Fastirq-to_Linux-IPI (per-cpu)
 */
#ifdef CONFIG_AVM_FASTIRQ
static irqreturn_t rte_to_linux_ipi_irq(unsigned int ipi, struct pt_regs *regs, void *ctx)
{
	rte_work_run();
	return IRQ_HANDLED;
}
#endif

/**
 * very important!
 * if ipi-functions used in RTE-context use it to flush/sync ipi-queues before
 * any free of linux-depend-data-structs (e.g. workitem)
 * (prevent use-after-free-accesses)
 * only linux-kthread-context
 *
 * timeout: in jiffies
 *
 * ret: 1 all (cpu-)queues) synced
 *	0 timeout
 *
 */
int rte_to_linux_sync_ipi(int timeout)
{
	struct _rte_to_linux_ipi params;
	struct cpumask cpu_ipi_mask;
	int cpu, ret = -ERESTARTSYS;
	unsigned long end_jiffies = jiffies + timeout;

	memset(&params, 0, sizeof(params));
	params.ipi_func_type = call_type; /* nop - only for synchronisation */

	cpumask_copy(&cpu_ipi_mask, cpu_online_mask);

	for_each_cpu(cpu, &cpu_ipi_mask) {
		struct _rte_to_linux_ipi_queue *pq =
			per_cpu_ptr(gRTE_to_linux_ipi_queue, cpu);

		rte_enqueue(pq, &params, _RET_IP_);
		avm_rte_ipi_trigger_on(cpu, rte_linux_ipi);
	}
	for (;;) {
		for_each_cpu(cpu, &cpu_ipi_mask) {
			struct _rte_to_linux_ipi_queue *pq =
				per_cpu_ptr(gRTE_to_linux_ipi_queue, cpu);

			if (atomic_read(&pq->write_idx) == atomic_read(&pq->read_idx)) {
				/*--- queue-empty: since this point all ipis executed ---*/
				cpumask_clear_cpu(cpu, &cpu_ipi_mask);
				pr_err("%s: cpu=%u: %px queue empty\n", __func__, cpu, pq);
			} else {
				/*--- not really necessary, but ... ---*/
				avm_rte_ipi_trigger_on(cpu, rte_linux_ipi);
			}
		}
		if (cpumask_empty(&cpu_ipi_mask)) {
			/*--- always synced ---*/
			/*--- pr_err("%s: all queues flushed\n", __func__); ---*/
			ret = 1;
			break;
		}
		if (time_after(jiffies, end_jiffies)) {
			pr_err("%s: cpu=%u: timeout\n", __func__, cpu);
			ret = 0;
			break;
		}
		schedule_timeout(1);
	}
	return ret;
}
EXPORT_SYMBOL(rte_to_linux_sync_ipi);

/**
 * installiere auf jeder CPU ein rte-to-linux-irq
 */
static int rte_to_linux_ipi_init(void)
{
	/*--- struct cpumask tmask; ---*/
	int cpu, ret __maybe_unused;

	gRTE_to_linux_ipi_queue = alloc_percpu(struct _rte_to_linux_ipi_queue);
	if (!gRTE_to_linux_ipi_queue) {
		pr_err("%s: memory allocation failed", __func__);
		return 1;
	}

	for_each_cpu(cpu, cpu_online_mask) {
		struct _rte_to_linux_ipi_queue *pq = per_cpu_ptr(gRTE_to_linux_ipi_queue, cpu);

		rte_queue_init(pq);
	}

#if defined(CONFIG_AVM_FASTIRQ)
	ret = avm_rte_ipi_request(AVM_RTE_IPI_ALLOC_NR, rte_to_linux_ipi_irq,
				  NULL, 0, 0x80, "RTE linux");

	if (ret < 0)
		pr_err("%s: error on install irq=%u: %d\n", __func__, 11, ret);
	else
		rte_linux_ipi = ret;
#endif/*--- #if defined(CONFIG_AVM_FASTIRQ) ---*/

#if defined(CONFIG_PROC_FS)
	rte_ipi_proc_init();
#endif/*--- #if defined(CONFIG_PROC_FS) ---*/
	return 0;
}
late_initcall(rte_to_linux_ipi_init);

bool _rte_schedule_work(struct work_struct *work)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		return schedule_work(work);

	params.ipi_func_type               = schedule_work_type;
	params.u.schedule_work_param.work  = work;
	rte_trigger_linux_ipi(raw_smp_processor_id(), &params);
	return true;
}
EXPORT_SYMBOL(_rte_schedule_work);

bool _rte_schedule_delayed_work(struct delayed_work *dwork, unsigned long delay)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		return schedule_delayed_work(dwork, delay);

	params.ipi_func_type                       = schedule_delayed_work_type;
	params.u.schedule_delayed_work_param.dwork = dwork;
	params.u.schedule_delayed_work_param.delay = delay;
	rte_trigger_linux_ipi(raw_smp_processor_id(), &params);
	return true;
}
EXPORT_SYMBOL(_rte_schedule_delayed_work);

void _rte_tasklet_hi_schedule(struct tasklet_struct *t)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		tasklet_hi_schedule(t);

	if ((t->state & (1 << TASKLET_STATE_SCHED)) == 0) {
		params.ipi_func_type                 = tasklet_hi_schedule_type;
		params.u.tasklet_hi_schedule_param.t = t;
		rte_trigger_linux_ipi(raw_smp_processor_id(), &params);
	}
}
EXPORT_SYMBOL(_rte_tasklet_hi_schedule);

bool _rte_try_module_get(struct module *module)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		return try_module_get(module);

	params.ipi_func_type         = try_module_get_type;
	params.u.module_param.module = module;
	/*--- gleiche CPU wie _rte_module_put() um Nebenlaeufigkeiten zu verhindern! ---*/
	rte_trigger_linux_ipi(cpumask_first(cpu_online_mask), &params);
	return true;
}
EXPORT_SYMBOL(_rte_try_module_get);

void _rte_module_put(struct module *module)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context()) {
		module_put(module);
		return;
	}
	params.ipi_func_type         = module_put_type;
	params.u.module_param.module = module;
	/*--- gleiche CPU wie _rte_module_put() um Nebenlaeufigkeiten zu verhindern! ---*/
	rte_trigger_linux_ipi(cpumask_first(cpu_online_mask), &params);
}
EXPORT_SYMBOL(_rte_module_put);

int _rte_wake_up_state(struct task_struct *p, unsigned int state)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		return wake_up_state(p, state);

	params.ipi_func_type               = wake_up_state_type;
	params.u.wake_up_state_param.tsk   = p;
	params.u.wake_up_state_param.state = state;
	get_task_struct(p);
	if (rte_trigger_linux_ipi(raw_smp_processor_id(), &params)) {
		put_task_struct(p);
		return false;
	}
	return true;
}
EXPORT_SYMBOL(_rte_wake_up_state);

bool _rte_queue_work_on(int cpu, struct workqueue_struct *wq,
					struct work_struct *work)
{
	struct _rte_to_linux_ipi params;

	if (!is_rte_context())
		return queue_work_on(cpu, wq, work);

	params.ipi_func_type               = queue_work_on_type;
	params.u.queue_work_on_param.cpu   = cpu;
	params.u.queue_work_on_param.wq    = wq;
	params.u.queue_work_on_param.work  = work;
	if (cpu >= nr_cpu_ids || !cpu_online(cpu))
		cpu = raw_smp_processor_id();
	rte_trigger_linux_ipi(cpu, &params);
	return true;
}
EXPORT_SYMBOL(_rte_queue_work_on);

// copied from include/linux/semaphore.h
struct semaphore_waiter {
	struct list_head list;
	struct task_struct *task;
	bool up;
};

struct task_struct * __weak __rte_sem_partial_wake(struct semaphore *sem)

{
	struct semaphore_waiter *waiter = list_first_entry(&sem->wait_list,
						struct semaphore_waiter, list);

	list_del(&waiter->list);
	waiter->up = true;

	return waiter->task;
}

void _rte_up(struct semaphore *sem)
{

	unsigned long flags;
	struct task_struct *waiter = NULL;

	rte_raw_spin_lock_irqsave(&sem->lock, flags);
	if (likely(list_empty(&sem->wait_list)))
		sem->count++;
	else
		waiter = __rte_sem_partial_wake(sem);
	rte_raw_spin_unlock_irqrestore(&sem->lock, flags);

	if (waiter)
		_rte_wake_up_state(waiter, TASK_NORMAL);

}
EXPORT_SYMBOL(_rte_up);

void _rte_wake_up(wait_queue_head_t *q, unsigned int mode,
				    int nr_exclusive, void *key)
{
	if (!is_rte_context()) {
		wake_up_interruptible(q);
	} else {
		struct _rte_to_linux_ipi params;

		params.ipi_func_type                 = wake_up_type;
		params.u.wake_up_param.q             = q;
		params.u.wake_up_param.mode          = mode;
		params.u.wake_up_param.nr_exclusive  = nr_exclusive;
		params.u.wake_up_param.key           = key;
		rte_trigger_linux_ipi(raw_smp_processor_id(), &params);
	}
}
EXPORT_SYMBOL(_rte_wake_up);

void _rte_panic(const char *debugstr)
{
	struct _rte_to_linux_ipi params;
	int cpu;

	if (!is_rte_context()) {
		panic("%s\n", debugstr);
		return;
	}
	params.ipi_func_type          = panic_type;
	params.u.panic_param.debugstr = debugstr;
	for_each_online_cpu(cpu) {
		rte_trigger_linux_ipi(cpu, &params);  /* trigger other cpus and hold on irq */
	}
	for (;;)
		;
}
EXPORT_SYMBOL(_rte_panic);

void _rte_call(int cpu, void (*call_func)(void *func_param), void *func_param)
{
	struct _rte_to_linux_ipi params;

	params.ipi_func_type           = call_type;
	params.u.call_param.func       = call_func;
	params.u.call_param.func_param = func_param;
	if (cpu >= nr_cpu_ids || !cpu_online(cpu))
		cpu = raw_smp_processor_id();
	rte_trigger_linux_ipi(cpu, &params);
}
EXPORT_SYMBOL(_rte_call);
