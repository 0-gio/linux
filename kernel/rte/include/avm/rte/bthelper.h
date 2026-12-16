// SPDX-License-Identifier: GPL-2.0+

#ifndef _BTHELPER_H_
#define _BTHELPER_H_

void print_code_range(struct seq_file *seq, const char *prefix, unsigned long addr, unsigned int thumb);

/**
 */
void ai_add_to_scorelist(unsigned long pc, int user);
/**
 * ret: summe der unaligneds
 */
unsigned long ai_show_scorelist(struct seq_file *seq, int user);

char *arch_print_memory_classifier(char *txt, unsigned int txtlen, unsigned long addr, int include_addr_prefix);
#define print_memory_classifier arch_print_memory_classifier

void arch_show_register_memoryclassifier(const struct pt_regs *pregs);
#define show_register_memoryclassifier arch_show_register_memoryclassifier
void arch_show_stacktrace_memoryclassifier(const struct pt_regs *pregs);
#define show_stacktrace_memoryclassifier arch_show_stacktrace_memoryclassifier

#endif
