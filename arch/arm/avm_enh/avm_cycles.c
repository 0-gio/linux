// SPDX-License-Identifier: GPL-2.0+
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#include <asm/arch_timer.h>
#include <asm/barrier.h>

static unsigned long long cycles_to_usec_reciprocal;

unsigned int avm_get_cycles(void)
{
	u64 cycles;
	isb();
	asm volatile("MRRC p15, 0, %Q0, %R0, c14 ": "=r"(cycles));
	return (unsigned int)cycles;
}
EXPORT_SYMBOL(avm_get_cycles);

unsigned int avm_get_cyclefreq(void)
{
	return arch_timer_get_rate();
}
EXPORT_SYMBOL(avm_get_cyclefreq);

static int __init avm_cycle_init_reciprocal(void)
{
        unsigned long long reciprocal = 0;
        unsigned long cycle_freq = avm_get_cyclefreq();

        if (cycle_freq) {
                reciprocal = (1ULL << 32) * (unsigned long long)USEC_PER_SEC;
                do_div(reciprocal, cycle_freq);
        }
        cycles_to_usec_reciprocal = reciprocal;
        pr_debug("%s: reciprocal=%llu\n", __func__, cycles_to_usec_reciprocal);
        return 0;
}
subsys_initcall(avm_cycle_init_reciprocal);

unsigned long arm_cycles_to_usec(unsigned long cycle)
{
	return (((unsigned long long)cycle * cycles_to_usec_reciprocal) >> 32);
}
EXPORT_SYMBOL(arm_cycles_to_usec);
