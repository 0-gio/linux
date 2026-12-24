/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#ifndef __AVM_RTE_PSEUDO_NMI_H
#define __AVM_RTE_PSEUDO_NMI_H

#include <linux/workqueue.h>
#include <linux/interrupt.h>
#include <linux/sched/clock.h>
#include <linux/module.h>
#include <asm/arch_gicv3.h>
#include <avm/rte/rte_work.h>

/* When using SYS_ICC_PMR_EL1 for interrupt masking, only interrupts with the
 * same or a lower priority value will trigger an irq.
 * Note that the priority is a 8 bit value of which only bits 4-7 are
 * considered for the interrupt priority mask.
 *
 * Linux uses the following values:
 * GIC_PRIO_IRQ_ON	0xe0 '1110 0000'
 * GIC_PRIO_IRQ_OFF	0x60 '0110 0000' (== GICD_INT_NMI_PRI)
 */
#define GIC_PRIO_NMI_OFF		(GIC_PRIO_IRQOFF & ~0x40)

/*
 * arm64 pseudo nmis are treated as nmis i.e. they call nmi_enter/nmi_exit,
 * so we can use that information to determine, whether we are in RTE context.
 */
static inline bool rte_pnmi_is_avm_rte(void)
{
	return in_nmi();
}

static inline unsigned long rte_pnmi_local_irqsave(void)
{
	unsigned long flags;

	flags = gic_read_pmr();

	if (flags != GIC_PRIO_NMI_OFF) {
		gic_write_pmr(GIC_PRIO_NMI_OFF);
		dsb(sy);
	}

	return flags;
}

static inline void rte_pnmi_local_irq_restore(unsigned long flags)
{
	gic_write_pmr(flags);
	dsb(sy);
}

#define rte_pnmi_local_irq_save(flags)				\
	{							\
		flags = rte_pnmi_local_irqsave();		\
	}

/* spinlock_t */
#define rte_pnmi_spin_lock_init(lock)	spin_lock_init(lock)

static inline void rte_pnmi_spin_lock(spinlock_t *lock)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_lock(&lock->rlock.raw_lock);
	else
		spin_lock(lock);
}

static inline void rte_pnmi_spin_unlock(spinlock_t *lock)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_unlock(&lock->rlock.raw_lock);
	else
		spin_unlock(lock);
}

static inline void rte_pnmi_spin_unlock_irqrestore(spinlock_t *lock,
						   unsigned long flags)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_unlock(&lock->rlock.raw_lock);
	else
		spin_unlock(lock);

	rte_pnmi_local_irq_restore(flags);
}

static inline int rte_pnmi_spin_trylock(spinlock_t *lock)
{
	int ret;

	if (rte_pnmi_is_avm_rte())
		ret = arch_spin_trylock(&lock->rlock.raw_lock);
	else
		ret = spin_trylock(lock);

	return !!ret;
}

#define rte_pnmi_spin_lock_irqsave(lock, flags)			\
do {								\
	flags = rte_pnmi_local_irqsave();			\
	rte_pnmi_spin_lock(lock);				\
} while (0)

#define rte_pnmi_spin_trylock_irqsave(lock, flags)		\
({								\
	int ret;						\
								\
	flags = rte_pnmi_local_irqsave();			\
	ret = rte_pnmi_spin_trylock(lock);			\
								\
	if (!ret)						\
		rte_pnmi_local_irq_restore(flags);		\
								\
	ret;							\
})

/* raw_spinlock_t */
#define rte_pnmi_raw_spin_lock_init(lock)	raw_spin_lock_init(lock)

static inline void rte_pnmi_raw_spin_lock(raw_spinlock_t *lock)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_lock(&lock->raw_lock);
	else
		raw_spin_lock(lock);
}

static inline void rte_pnmi_raw_spin_unlock(raw_spinlock_t *lock)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_unlock(&lock->raw_lock);
	else
		raw_spin_unlock(lock);
}

static inline void rte_pnmi_raw_spin_unlock_irqrestore(raw_spinlock_t *lock,
						   unsigned long flags)
{
	if (rte_pnmi_is_avm_rte())
		arch_spin_unlock(&lock->raw_lock);
	else
		raw_spin_unlock(lock);

	rte_pnmi_local_irq_restore(flags);
}

static inline int rte_pnmi_raw_spin_trylock(raw_spinlock_t *lock)
{
	int ret;

	if (rte_pnmi_is_avm_rte())
		ret = arch_spin_trylock(&lock->raw_lock);
	else
		ret = raw_spin_trylock(lock);

	return !!ret;
}

#define rte_pnmi_raw_spin_lock_irqsave(lock, flags)		\
do {								\
	flags = rte_pnmi_local_irqsave();			\
	rte_pnmi_raw_spin_lock(lock);				\
} while (0)

#define rte_pnmi_raw_spin_trylock_irqsave(lock, flags)		\
({								\
	int ret;						\
								\
	flags = rte_pnmi_local_irqsave();			\
	ret = rte_pnmi_raw_spin_trylock(lock);			\
								\
	if (!ret)						\
		rte_pnmi_local_irq_restore(flags);		\
								\
	ret;							\
})

/* semaphore */
static inline int rte_pnmi_down_trylock(struct semaphore *sem)
{
	unsigned long flags;
	int count;

	rte_pnmi_raw_spin_lock_irqsave(&sem->lock, flags);

	count = sem->count - 1;
	if (likely(count >= 0))
		sem->count = count;

	rte_pnmi_raw_spin_unlock_irqrestore(&sem->lock, flags);

	return (count < 0);
}

static inline int rte_pnmi_wake_up_state(struct task_struct *p, unsigned int state)
{
	return _rte_wake_up_state(p, state);
}

static inline int rte_pnmi_wake_up_process(struct task_struct *p)
{
	return _rte_wake_up_state(p, TASK_NORMAL);
}

static inline void rte_pnmi_up(struct semaphore *sem)
{
	_rte_up(sem);
}

#define rte_pnmi_wake_up(x)                     _rte_wake_up(x, TASK_NORMAL, 1, NULL)
#define rte_pnmi_wake_up_nr(x, nr)              _rte_wake_up(x, TASK_NORMAL, nr, NULL)
#define rte_pnmi_wake_up_all(x)                 _rte_wake_up(x, TASK_NORMAL, 0, NULL)

#define rte_pnmi_wake_up_interruptible(x)        _rte_wake_up(x, TASK_INTERRUPTIBLE, 1, NULL)
#define rte_pnmi_wake_up_interruptible_nr(x, nr) _rte_wake_up(x, TASK_INTERRUPTIBLE, nr, NULL)
#define rte_pnmi_wake_up_interruptible_all(x)    _rte_wake_up(x, TASK_INTERRUPTIBLE, 0, NULL)

static inline bool rte_pnmi_schedule_work(struct work_struct *work)
{
	return _rte_schedule_work(work);
}

static inline bool rte_pnmi_queue_work_on(int cpu, struct workqueue_struct *wq,
				     struct work_struct *work)
{
	if (!rte_pnmi_is_avm_rte()) {
		return queue_work_on(cpu, wq, work);
	} else {
		return _rte_queue_work_on(cpu, wq, work);
	}
}

static inline bool rte_pnmi_schedule_delayed_work(struct delayed_work *dwork,
					     unsigned long delay)
{
	return _rte_schedule_delayed_work(dwork, delay);
}

static inline void rte_pnmi_tasklet_hi_schedule(struct tasklet_struct *t)
{
	_rte_tasklet_hi_schedule(t);
}

static inline u64 rte_pnmi_local_clock(void)
{
	unsigned long flags;
	u64 clock;

	flags = rte_pnmi_local_irqsave();
	clock = sched_clock_cpu(raw_smp_processor_id());
	rte_pnmi_local_irq_restore(flags);
	return clock;
}

static inline void rte_pnmi_stop_critical_timings(void)
{
	if (!rte_pnmi_is_avm_rte())
		stop_critical_timings();
}

static inline void rte_pnmi_start_critical_timings(void)
{
	if (!rte_pnmi_is_avm_rte())
		start_critical_timings();
}

static inline bool rte_pnmi_try_module_get(struct module *module)
{
	return _rte_try_module_get(module);
}

static inline void rte_pnmi_module_put(struct module *module)
{
	_rte_module_put(module);
}

static inline bool rte_pnmi_to_linux_sync_ipi(int timeout)
{
	return rte_to_linux_sync_ipi(timeout);
}

static inline void rte_pnmi_panic(const char *debugstr)
{
	_rte_panic(debugstr);
}
#endif
