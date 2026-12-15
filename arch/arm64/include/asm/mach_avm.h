/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef _mach_avm_h_
#define _mach_avm_h_

#include <avm/enh/reboot_status.h>

#if defined(CONFIG_TCSUPPORT_CPU_EN7581)

extern unsigned long airoha_get_cyclefreq(void);
extern unsigned long airoha_cycles_to_usec(unsigned long cycle);
extern unsigned long airoha_get_cycles(void);

#define avm_cycles_cpuclock_depend()	0
#define avm_get_cyclefreq()		airoha_get_cyclefreq()
#define avm_get_cycles()		airoha_get_cycles()
#define avm_cycles_to_usec(cycles)	airoha_cycles_to_usec(cycles)

#endif

#endif /* #ifndef _mach_avm_h_ */
