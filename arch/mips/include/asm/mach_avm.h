// SPDX-License-Identifier: GPL-2.0+
#ifndef _mach_avm_h_
#define _mach_avm_h_

#include <linux/timex.h>

#define avm_get_cycles() get_cycles()
// 300MHz cyclefreq
#define avm_get_cyclefreq() 300000000

#endif
