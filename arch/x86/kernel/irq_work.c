/*
 * x86 specific code for irq_work
 *
 * Copyright (C) 2010 Red Hat, Inc., Peter Zijlstra
 */

#include <linux/kernel.h>
#include <linux/irq_work.h>
#include <linux/hardirq.h>
#include <asm/apic.h>
#include <asm/trace/irq_vectors.h>
#include <linux/interrupt.h>
#if defined(CONFIG_AVM_POWER)
#include <avm/power/power.h>
#endif
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
#include <avm/profile/profile.h>
#endif

static inline void __smp_irq_work_interrupt(void)
{
	inc_irq_stat(apic_irq_work_irqs);
	irq_work_run();
}

__visible void __irq_entry smp_irq_work_interrupt(struct pt_regs *regs)
{
	ipi_entering_ack_irq();
#if defined(CONFIG_AVM_POWER)
	avm_cpu_wait_end();  /*--- auch wenn es wait_irqoff gibt: trotzdem aufrufen, um system-load-Ausgabe zu triggern  ---*/ 
#endif
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
	avm_simple_profiling_log(avm_profile_data_type_hw_irq_begin, (unsigned int)smp_irq_work_interrupt, 0x104);
#endif
	__smp_irq_work_interrupt();
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
	avm_simple_profiling_log(avm_profile_data_type_hw_irq_end, (unsigned int)smp_irq_work_interrupt, 0x104);
#endif
	exiting_irq();
}

__visible void __irq_entry smp_trace_irq_work_interrupt(struct pt_regs *regs)
{
	ipi_entering_ack_irq();
	trace_irq_work_entry(IRQ_WORK_VECTOR);
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
    avm_simple_profiling_log(avm_profile_data_type_hw_irq_begin, (unsigned int)smp_trace_irq_work_interrupt, 0x104);
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING)  ---*/
	__smp_irq_work_interrupt();
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
    avm_simple_profiling_log(avm_profile_data_type_hw_irq_end, (unsigned int)smp_trace_irq_work_interrupt, 0x104);
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING)  ---*/
	trace_irq_work_exit(IRQ_WORK_VECTOR);
	exiting_irq();
}

void arch_irq_work_raise(void)
{
#ifdef CONFIG_X86_LOCAL_APIC
	if (!arch_irq_work_has_interrupt())
		return;

	apic->send_IPI_self(IRQ_WORK_VECTOR);
	apic_wait_icr_idle();
#endif
}
