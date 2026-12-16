/* SPDX-License-Identifier: GPL-2.0+ */
#ifndef _AVM_PAGE_STATISTICS_H
#define _AVM_PAGE_STATISTICS_H 1

struct page;

#ifdef CONFIG_AVM_PAGE_TRACE
unsigned long avm_get_page_current_pc(struct page *page);
void avm_set_page_current_pc(struct page *page, unsigned long pc);
#else
static inline unsigned long avm_get_page_current_pc(struct page *page)
{
    return 0;
}
static inline void avm_set_page_current_pc(struct page *page, unsigned long pc)
{ }
#endif /* CONFIG_AVM_PAGE_TRACE */

#endif
