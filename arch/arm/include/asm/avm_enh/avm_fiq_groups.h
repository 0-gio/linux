// SPDX-License-Identifier: GPL-2.0+

#ifndef _AVM_FIQ_GROUPS_H_
#define _AVM_FIQ_GROUPS_H_

typedef enum ClientFiqPrio_e {
	FIQ_PRIO_USER = 0x40,
	FIQ_PRIO_PROFILING = 0x20,
	FIQ_PRIO_WATCHDOG = 0x10,
	FIQ_PRIO_MONITOR = 0x00
} ClientFiqPrios_t;

#endif // #ifndef _AVM_FIQ_GROUPS_H_
