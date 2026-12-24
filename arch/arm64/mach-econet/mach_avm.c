// SPDX-License-Identifier: GPL-2.0-only

#include <linux/module.h>
#include <linux/cpufreq.h>
#include <clocksource/arm_arch_timer.h>
#include <asm/mach_avm.h>

static u64 cycles_to_usec_reciprocal;

/**
 */
unsigned long airoha_get_cyclefreq(void)
{
	return arch_timer_get_rate();
}
EXPORT_SYMBOL(airoha_get_cyclefreq);

/**
 */
static int __init airoha_cycle_init_reciprocal(void)
{
	u64 reciprocal = 0;
	unsigned long cycle_freq = airoha_get_cyclefreq();

	if (cycle_freq) {
		reciprocal = (1ULL << 32) * (u64)USEC_PER_SEC;
		do_div(reciprocal, cycle_freq);

	}
	cycles_to_usec_reciprocal = reciprocal;
	pr_debug("%s: reciprocal=%llu\n", __func__, cycles_to_usec_reciprocal);
	return 0;
}
subsys_initcall(airoha_cycle_init_reciprocal);

/**
 */
unsigned long airoha_cycles_to_usec(unsigned long cycle)
{
	u64 lower_usec  = ((cycle & U32_MAX) * cycles_to_usec_reciprocal) >> 32;
	u64 higher_usec = (cycle >> 32) * cycles_to_usec_reciprocal;

	return higher_usec + lower_usec;
}
EXPORT_SYMBOL(airoha_cycles_to_usec);

/**
 */
unsigned long airoha_get_cycles(void)
{
	return arch_timer_read_counter();
}
EXPORT_SYMBOL(airoha_get_cycles);

