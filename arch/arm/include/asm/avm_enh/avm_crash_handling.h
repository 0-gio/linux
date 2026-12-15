/* SPDX-License-Identifier: GPL-2.0 */

#ifndef _ASM_AVM_CRASH_HANDLING_H_
#define _ASM_AVM_CRASH_HANDLING_H_
#include <avm/watchdog/watchdog.h>

#if defined(CONFIG_AVM_FASTIRQ)

void avm_rte_mark_as_ready(void);
bool avm_is_rte_crash_handling_enabled(void);

#else

static inline void avm_rte_mark_as_ready(void) { }
static inline bool avm_is_rte_crash_handling_enabled(void) { return 0; }

#endif

#endif /* _ASM_AVM_CRASH_HANDLING_H_ */
