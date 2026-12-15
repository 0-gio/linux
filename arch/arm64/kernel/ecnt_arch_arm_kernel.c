// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#include "ecnt_arch_arm_kernel.h"

static DEFINE_PER_CPU(unsigned int, ipi_dump_stack);
static DEFINE_PER_CPU(unsigned int, ipi_counter);

extern int ResetBtnDumpStack;

static DEFINE_SPINLOCK(ipi_dump_stack_lock);

void ecnt_reset_btn_dumpstack_hook(int cpu, struct pt_regs *regs)
{
	int arht_cpu;

	if (ResetBtnDumpStack) {
		if (per_cpu(ipi_dump_stack, cpu) >= 1 && gpio_get_value(0) == 0) {
			spin_lock(&ipi_dump_stack_lock);
			__show_regs(regs);
			dump_stack();
			printk("ipi_counter = %u/%u \n\n", per_cpu(ipi_counter, 0), per_cpu(ipi_counter, 1));
			for_each_possible_cpu(arht_cpu) {
				printk("CPU:%d,ipi_counter = %u \n\n", arht_cpu, per_cpu(ipi_counter, arht_cpu));
			}
			per_cpu(ipi_dump_stack, cpu) = 0;
			spin_unlock(&ipi_dump_stack_lock);
		}
		this_cpu_inc(ipi_counter);
		this_cpu_inc(ipi_dump_stack);
	}
	return;
}
