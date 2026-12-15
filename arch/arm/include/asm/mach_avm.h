#ifndef _mach_avm_h_
#define _mach_avm_h_

#include <avm/enh/reboot_status.h>

#include <linux/init.h>
#include <asm/io.h>

unsigned int avm_get_cycles(void);
unsigned int avm_get_cyclefreq(void);
unsigned long arm_cycles_to_usec(unsigned long cycle);

#define avm_cycles_to_usec(cycle) (arm_cycles_to_usec(cycle))
#define avm_cycles_cpuclock_depend() (0)

/**
 * jiffies-correction in FASTIRQ-(NMI-)Handler
 */
extern void avm_tick_jiffies_update(void);

#endif /*--- #ifndef _mach_avm_h_ ---*/
