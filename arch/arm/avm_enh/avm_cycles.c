// SPDX-License-Identifier: GPL-2.0+
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#include <asm/arch_timer.h>
#include <asm/barrier.h>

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
