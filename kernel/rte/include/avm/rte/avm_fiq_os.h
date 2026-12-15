// SPDX-License-Identifier: GPL-2.0+

#ifndef _AVM_FIQ_OS_H_
#define _AVM_FIQ_OS_H_

#include <linux/interrupt.h>
#include <linux/spinlock.h>
#include <linux/sched/task.h>
#include <linux/sched/clock.h>
#include <linux/semaphore.h>
#include <linux/module.h>
#include <avm/rte/avm_fiq.h>
#include <asm/spinlock.h>
#include <avm/enh/cycles.h>
#include <avm/rte/avm_crash_handling.h>
#include <avm/rte/rte_work.h>

#define firq_is_avm_rte()                           (is_cpu_mode_fiq() || in_avm_wdt_handling())
#define firq_is_avm_rte_restricted_mem_access()     (is_cpu_mode_fiq())
#define firq_spin_lock_init(_lock)                  spin_lock_init(_lock)
#define firq_raw_spin_lock_init(_rlock)             raw_spin_lock_init(_rlock)
#define firq_trigger_linux_ipi(_cpu, _obj)          rte_trigger_linux_ipi(_cpu, _obj)

/**
 * Achtung! für alle folgenden Funktionen gilt, das sie mit der jeweiligen Instanz
 * konsequent umgesetzt werden.
 * d.h. z.B.
 * keine Vermengung von firq_spin_lock_..(mylock) mit spin_lock_..(mylock)
 * bei Verwendung des gleichen mylock's
 */
#if defined(CONFIG_AVM_FASTIRQ_DEBUG)
static inline void __arch_spin_lock(arch_spinlock_t *lock)
{
	unsigned int limit  = avm_get_cyclefreq() * 5; /* sec */
	unsigned int tstart = avm_get_cycles();
	unsigned int count = 0;

	while (!arch_spin_trylock(lock)) {
		if ((avm_get_cycles() - tstart) > limit)
			pr_debug("%s: %x %x %x\n", __func__, avm_get_cycles(), tstart, count);

		count++;
	}
}
#else/*--- #if defined(CONFIG_AVM_FASTIRQ_DEBUG)  ---*/
#define __arch_spin_lock(lock)    arch_spin_lock(lock)
#endif/*--- #if defined(CONFIG_AVM_FASTIRQ_DEBUG)  ---*/

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_spin_lock(spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		__arch_spin_lock(&lock->rlock.raw_lock);
		return;
	}
	spin_lock(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_spin_unlock(spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		arch_spin_unlock(&lock->rlock.raw_lock);
		return;
	}
	spin_unlock(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_spin_lock_bh(spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		__arch_spin_lock(&lock->rlock.raw_lock);
		return;
	}
	spin_lock_bh(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_spin_unlock_bh(spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		arch_spin_unlock(&lock->rlock.raw_lock);
		return;
	}
	spin_unlock_bh(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 * - schuetzt for IRQ und FIRQ
 */
#define firq_spin_lock_irqsave(lock, flags)				\
	do {								\
		flags = avm_arch_local_fiq_and_iq_save();		\
		if (firq_is_avm_rte()) {				\
			__arch_spin_lock(&((lock)->rlock.raw_lock));    \
		} else {						\
			spin_lock(lock);                                \
		}							\
	} while (0)

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 * - schuetzt for IRQ und FIRQ
 */
#define firq_spin_trylock_irqsave(lock, flags)				\
({									\
	int ret;							\
	flags = avm_arch_local_fiq_and_iq_save();			\
	if (firq_is_avm_rte()) {					\
		ret = arch_spin_trylock(&((lock)->rlock.raw_lock));	\
	} else {							\
		ret = spin_trylock(lock);				\
	}								\
	if (ret == 0)							\
		avm_arch_local_fiq_restore(flags);			\
	 ret ? 1 : 0 ;							\
})

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
#define firq_spin_trylock(lock)                             \
({                                                          \
	int ret;                                                \
	if (firq_is_avm_rte()) {                          \
		ret = arch_spin_trylock(&((lock)->rlock.raw_lock)); \
	} else {                                                \
		ret = spin_trylock(lock);                           \
	 }                                                      \
	 ret ? 1 : 0 ;                                          \
})

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 * - restored IRQ und FIRQ
 */
static inline void firq_spin_unlock_irqrestore(spinlock_t *lock, unsigned long flags)
{
	if (firq_is_avm_rte())
		arch_spin_unlock(&lock->rlock.raw_lock);
	else
		spin_unlock(lock);

	avm_arch_local_fiq_restore(flags);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_lock(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		__arch_spin_lock(&lock->raw_lock);
		return;
	}
	raw_spin_lock(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_unlock(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		arch_spin_unlock(&lock->raw_lock);
		return;
	}
	raw_spin_unlock(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_lock_bh(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		__arch_spin_lock(&lock->raw_lock);
		return;
	}
	raw_spin_lock_bh(lock);
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_unlock_bh(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		arch_spin_unlock(&lock->raw_lock);
		return;
	}
	raw_spin_unlock_bh(lock);
}
/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
#define firq_raw_spin_lock_irqsave(lock, flags)			\
do {								\
	flags = avm_arch_local_fiq_and_iq_save();		\
	if (firq_is_avm_rte()) {	                        \
		__arch_spin_lock(&((lock)->raw_lock));          \
	} else {                                                \
		raw_spin_lock(lock);                            \
	}                                                       \
} while (0)


/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 * - schuetzt for IRQ und FIRQ
 */
#define firq_raw_spin_trylock_irqsave(lock, flags)		\
({								\
	int ret;                                                \
	flags = avm_arch_local_fiq_and_iq_save();               \
	if (firq_is_avm_rte()) {	                        \
		ret = arch_spin_trylock(&((lock)->raw_lock));   \
	} else {                                                \
		ret = raw_spin_trylock(lock);                   \
	}							\
	if (ret == 0)						\
		avm_arch_local_fiq_restore(flags);		\
	ret ? 1 : 0;						\
})

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_lock_irq(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		__arch_spin_lock(&lock->raw_lock);
	} else {
		avm_arch_local_fiq_and_iq_disable();
		raw_spin_lock(lock);
	}
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_unlock_irq(raw_spinlock_t *lock)
{
	if (firq_is_avm_rte()) {
		arch_spin_unlock(&lock->raw_lock);
	} else {
		raw_spin_unlock(lock);
		avm_arch_local_fiq_and_iq_enable();
	}
}

/**
 * Speziallock: ist auch aus FASTIRQ aufrufbar
 */
static inline void firq_raw_spin_unlock_irqrestore(raw_spinlock_t *lock, unsigned long flags)
{
	if (firq_is_avm_rte())
		arch_spin_unlock(&lock->raw_lock);
	else
		raw_spin_unlock(lock);

	avm_arch_local_fiq_restore(flags);
}

/**
 */
#define firq_local_irq_save(flags)				\
	{							\
		flags = avm_arch_local_fiq_and_iq_save();	\
	}

#define firq_local_irq_restore(flags) avm_arch_local_fiq_restore(flags)

/**
 * ist auch aus FASTIRQ aufrufbar
 */
static inline int firq_down_trylock(struct semaphore *sem)
{
	unsigned long flags;
	int count;

	firq_raw_spin_lock_irqsave(&sem->lock, flags);
	count = sem->count - 1;
	if (likely(count >= 0))
		sem->count = count;
	firq_raw_spin_unlock_irqrestore(&sem->lock, flags);

	return (count < 0);
}

/**
 * kein FASTIRQ Schutz notwendig, da firq_up() firq_ipi triggert und somit auch im
 * Linux Kontext läuft
 */
static inline void firq_down(struct semaphore *sem)
{
	BUG_ON(is_cpu_mode_fiq());
	down(sem);
}

/**
 */
static inline u64 firq_local_clock(void)
{
	unsigned long flags;
	u64 clock;

	firq_local_irq_save(flags);
	clock = sched_clock_cpu(raw_smp_processor_id());
	firq_local_irq_restore(flags);
	return clock;
}

/**
 */
static inline void firq_start_critical_timings(void)
{
	if (!firq_is_avm_rte())
		start_critical_timings();
}

/**
 */
static inline void firq_stop_critical_timings(void)
{
	if (!firq_is_avm_rte())
		stop_critical_timings();
}

/*--- #define TEST_FASTIRQ_IPI ---*/

/**
 * aus beliebigen Kontext verwendbar
 * raw_smp_processor_id() funktioniert auch im FASTIRQ-Thread (gp in thread_info mit initialisierter cpu)
 */
static inline void __firq_wake_up(wait_queue_head_t *q, unsigned int mode,
				    int nr_exclusive, void *key)
{
	struct _rte_to_linux_ipi params;

#if !defined(TEST_FASTIRQ_IPI)
	if (!firq_is_avm_rte()) {
		wake_up_interruptible(q);
		return;
	}
#else
	unsigned long flags;

	firq_local_irq_save(flags);
	pr_err("[%s](%px)\n", __func__, q);
#endif
	params.ipi_func_type                 = wake_up_type;
	params.u.wake_up_param.q             = q;
	params.u.wake_up_param.mode          = mode;
	params.u.wake_up_param.nr_exclusive  = nr_exclusive;
	params.u.wake_up_param.key           = key;
	rte_trigger_linux_ipi(raw_smp_processor_id(), &params);
#if defined(TEST_FASTIRQ_IPI)
	firq_local_irq_restore(flags);
#endif/*--- #if defined(TEST_FASTIRQ_IP) ---*/
}

#define firq_wake_up(x)                      __firq_wake_up(x, TASK_NORMAL, 1, NULL)
#define firq_wake_up_nr(x, nr)               __firq_wake_up(x, TASK_NORMAL, nr, NULL)
#define firq_wake_up_all(x)                  __firq_wake_up(x, TASK_NORMAL, 0, NULL)

#define firq_wake_up_interruptible(x)        __firq_wake_up(x, TASK_INTERRUPTIBLE, 1, NULL)
#define firq_wake_up_interruptible_nr(x, nr) __firq_wake_up(x, TASK_INTERRUPTIBLE, nr, NULL)
#define firq_wake_up_interruptible_all(x)    __firq_wake_up(x, TASK_INTERRUPTIBLE, 0, NULL)

/**
 * aus beliebigen Kontext verwendbar
 * raw_smp_processor_id() funktioniert auch aus FASTIRQ
 */
static inline bool firq_schedule_work(struct work_struct *work)
{
	return _rte_schedule_work(work);
}

/**
 * aus beliebigen Kontext verwendbar
 */
static inline bool firq_queue_work_on(int cpu, struct workqueue_struct *wq,
					struct work_struct *work)
{
	return _rte_queue_work_on(cpu, wq, work);
}

/**
 * aus beliebigen Kontext verwendbar
 * raw_smp_processor_id() funktioniert auch im FASTIRQ-Kontext
 * (gp in thread_info mit initialisierter cpu)
 */
static inline bool firq_schedule_delayed_work(struct delayed_work *dwork, unsigned long delay)
{
	return _rte_schedule_delayed_work(dwork, delay);
}

/**
 * aus beliebigen Kontext verwendbar
 */
static inline bool firq_try_module_get(struct module *module)
{
	return _rte_try_module_get(module);
}

/**
 * aus beliebigen Kontext verwendbar
 */
static inline void firq_module_put(struct module *module)
{
	_rte_module_put(module);
}

/**
 * aus beliebigen Kontext verwendbar
 * raw_smp_processor_id() funktioniert auch im FASTIRQ-Thread
 * (gp in thread_info mit initialisierter cpu)
 */
static inline void firq_tasklet_hi_schedule(struct tasklet_struct *t)
{
	_rte_tasklet_hi_schedule(t);
}

/**
 * aus beliebigen Kontext verwendbar
 * raw_smp_processor_id() funktioniert auch im FASTIRQ-Thread
 * (gp in thread_info mit initialisierter cpu)
 */
static inline void firq_panic(const char *debugstr)
{
	_rte_panic(debugstr);
}

/**
 * auch aus Linux-Kontext verwendbar
 */
static inline void firq_call(int cpu, void (*call_func)(void *func_param), void *func_param)
{
	_rte_call(cpu, call_func, func_param);
}

/**
 */
static inline int firq_wake_up_state(struct task_struct *p, unsigned int state)
{
	return _rte_wake_up_state(p, state);
}

/**
 */
static inline void firq_up(struct semaphore *sem)
{
	return _rte_up(sem);
}

/**
 * very important!
 * if ipi-functions used in fastirq-context use it to flush/sync ipi-queues before
 * any free of linux-depend-data-structs (e.g. workitem)
 * (prevent use-after-free-accesses)
 * only linux-kthread-context
 * timeout: in jiffies
 *
 * ret: 1 all (cpu-)queues) synced
 *	0 timeout
 *
 */
static inline int firq_to_linux_sync_ipi(int timeout)
{
	return rte_to_linux_sync_ipi(timeout);
}

#endif // #ifndef _AVM_FIQ_OS_H_
