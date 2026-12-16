// SPDX-License-Identifier: GPL-2.0+

#include <linux/cache.h>
#include <avm/enh/cycles.h>
#include <avm/compat/misc.h>

#if (!defined(CONFIG_AVM_ARCH_HAS_CYCLES) && !__has_include(<asm/mach_avm.h>))
unsigned long long cycles_to_usec_reciprocal __ro_after_init;
EXPORT_SYMBOL(cycles_to_usec_reciprocal);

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
#endif

