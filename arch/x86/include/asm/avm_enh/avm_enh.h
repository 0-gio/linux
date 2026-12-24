#ifndef __avm_enh_h__
#define __avm_enh_h__

#include <asm/cacheflush.h>
#include <asm/processor.h>

/* for Piglet */
extern void hsu_dectuart_init(const char *hsu_name, unsigned int baud);
extern void hsu_dectuart_exit(void);
extern int hsu_dectuart_get_char(void);
extern void hsu_dectuart_put_char(unsigned char c);

static inline void dma_cache_wback(void *vaddr, unsigned int size)
{
	void *vend = vaddr + size - 1;

	mb();

	for (; vaddr < vend; vaddr += boot_cpu_data.x86_clflush_size) {
		clflush(vaddr);
	}

	/* Flush any possible final partial cacheline */
	clflush(vend);
	mb();
}

/**
 * vmalloc.c
 */
unsigned long get_vmap_area(unsigned long addr, unsigned long *caller, unsigned long *size, unsigned long *vmflags);
unsigned int get_used_vmalloc_mem(void);

/**
 * slab.c
 */
unsigned long get_kmemalloc_area(unsigned long addr, unsigned long *caller, const char **cache_name, 
								 unsigned long *size, int *freed);

/**
 * bthelper.c
 */
char *arch_print_memory_classifier(char *txt, unsigned int txtlen, unsigned long addr, int include_addr_prefix);
#define print_memory_classifier arch_print_memory_classifier

void arch_show_register_memoryclassifier(const struct pt_regs *pregs);
#define show_register_memoryclassifier arch_show_register_memoryclassifier
void arch_show_stacktrace_memoryclassifier(const struct pt_regs *pregs);
#define show_stacktrace_memoryclassifier arch_show_stacktrace_memoryclassifier
#endif
/* vim: set ts=8 sw=8 noet cino=>8\:0l1(0: */
