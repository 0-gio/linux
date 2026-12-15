/* SPDX-License-Identifier: GPL-2.0-only */
/* Copyright (C) 2026 Fritz GmbH <fritzbox_info@avm.de> */

#ifndef __SYSTEM_LOAD_H__
#define __SYSTEM_LOAD_H__

#if defined(CONFIG_AVM_SYSTEM_LOAD)
#include <linux/atomic.h>
#include <linux/percpu.h>

extern void __all_vm_events(unsigned long *ret);

const char *get_last_unaligned_info(unsigned long *ai_count,
				    unsigned long *last_pc, int user);


/*
 * If you want to count the pending pagefaults,
 * add "pagefault_pending_inc()" before and
 * "pagefault_pending_dec()" after "handle_mm_fault"
 * in "__do_page_fault()".
 * QCA, Airoha and BRCM have them.
 */

DECLARE_PER_CPU(unsigned int, pagefault_pending);

static inline void pagefault_pending_inc(void)
{
	this_cpu_inc(pagefault_pending);
}

static inline void pagefault_pending_dec(void)
{
	this_cpu_dec(pagefault_pending);
}

static inline unsigned int pagefault_pending_get_and_reset(void)
{
	return this_cpu_xchg(pagefault_pending, 0);
}
#else
static inline void pagefault_pending_inc(void)
{}

static inline void pagefault_pending_dec(void)
{}

static inline unsigned int pagefault_pending_get_and_reset(void)
{
	return 0;
}
#endif

#endif
