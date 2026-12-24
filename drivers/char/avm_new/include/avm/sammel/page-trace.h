/* SPDX-License-Identifier: GPL-2.0+ */
#ifndef __avm_page_trace_h__
#define __avm_page_trace_h__

struct page;

struct _page_extension {
	unsigned long pc;
};

unsigned long avm_get_page_current_pc(struct page *page);

#if IS_ENABLED(CONFIG_AVM_SAMMEL)
void avm_set_page_current_pc(struct page *page, unsigned long pc);
#else
static void avm_set_page_current_pc(struct page *page, unsigned long pc) { }
#endif

#endif
