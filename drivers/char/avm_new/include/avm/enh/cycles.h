/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef __AVM_CYCLES_H__
#define __AVM_CYCLES_H__

#include <linux/kconfig.h>

#if defined(CONFIG_AVM_ARCH_HAS_CYCLES)
/* in case of soc-specific implmenentation */
#include <asm/cycles.h>
#elif __has_include(<asm/mach_avm.h>)
/* old-style mach_avm.h provides these interfaces, among many others */
#include <asm/mach_avm.h>
#define avm_cycles_init() 0
#else
/* Semi-generic implementations directly here. Possibly arch-specific but should
 * somewhat work on any given soc.
 */
#if defined(CONFIG_X86)
#include <asm/cpufeature.h>
#include <asm/tsc.h>
static inline unsigned int avm_get_cycles(void)
{
	return rdtsc() & 0xffffffff;
}

static inline unsigned int avm_get_cyclefreq(void)
{
	return tsc_khz * 1000;
}

static inline int avm_cycles_init(void)
{
	if (!boot_cpu_has(X86_FEATURE_CONSTANT_TSC)) {
		pr_err("avm_get_cycles requires X86_FEATURE_CONSTANT_TSC\n");
		return -1;
	}

	return 0;
}

#elif defined(CONFIG_ARM64) || defined(CONFIG_ARM)
#include <asm/arch_timer.h>
static inline unsigned int avm_get_cycles(void)
{
	return __arch_counter_get_cntpct_stable();
}

static inline unsigned int avm_get_cyclefreq(void)
{
	return arch_timer_get_cntfrq();
}

static inline int avm_cycles_init(void)
{
	return 0;
}
#else
#error Nobody provides avm_get_cycles
#endif

extern unsigned long long cycles_to_usec_reciprocal __ro_after_init;

static inline unsigned long avm_cycles_to_usec(unsigned long cycle)
{
	return (((unsigned long long)cycle * cycles_to_usec_reciprocal) >> 32);
}

#endif

#endif
