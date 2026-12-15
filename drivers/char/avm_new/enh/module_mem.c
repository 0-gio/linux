// SPDX-License-Identifier: GPL-2.0

#define pr_fmt(fmt) "[module-mem] " fmt

#include <linux/module.h>
#include <linux/moduleloader.h>
#include <linux/spinlock.h>
#include <linux/proc_fs.h>
#include <linux/memblock.h>
#include <linux/bootmem.h>
#include <linux/of.h>
#include <linux/ioport.h>
#include <linux/env.h>
#include <linux/version.h>
#include <linux/kmemleak.h>

#include <asm-generic/sections.h>
#include <asm/pgtable.h>

#if IS_ENABLED(CONFIG_ARM)
#include <asm/mach/map.h>
#endif

#include <avm/sammel/simple_proc.h>

#include <avm/enh/fw_info.h>
#include <avm/enh/module_mem.h>

#define USE_MEMBLOCK                         \
	(IS_ENABLED(CONFIG_HAVE_MEMBLOCK) && \
	 !IS_ENABLED(CONFIG_ARCH_DISCARD_MEMBLOCK))

static unsigned long module_alloc_size_list_base;
static unsigned int module_alloc_size_list_size;

static DEFINE_SPINLOCK(kernel_module_lock);

struct _module_alloc_size_list {
	atomic_t alloc;
	unsigned long size;
	unsigned long addr;
	char name[64];
	enum avm_module_mem_type type;
};

static struct _module_alloc_size_list *module_alloc_size_list;
static unsigned int module_alloc_size_list_elements;


static bool module_is_allowed(const char *name)
{
	struct device_node *node;
	int count_whitelist, count_blacklist, i;

	node = of_find_compatible_node(NULL, NULL, "avm,module-mem");

	/*
	 * No module mem configuration, so default to putting all
	 * modules into the module mem
	 */
	if (!node)
		return true;

	count_whitelist = of_property_count_strings(node, "whitelist");
	count_blacklist = of_property_count_strings(node, "blacklist");

	if (count_whitelist > 0 && count_blacklist > 0) {
		pr_warn("Whitelist and blacklist specified. Ignoring whitelist.\n");
		count_whitelist = 0;
	}

	for (i = 0; i < count_blacklist; i++) {
		const char *other;

		if (of_property_read_string_index(node, "blacklist", i,
						  &other)) {
			pr_warn("Could not read blacklist entry %i\n", i);
			continue;
		}

		/* Found, so deny  */
		if (strcmp(name, other) == 0)
			return false;
	}

	for (i = 0; i < count_whitelist; i++) {
		const char *other;

		if (of_property_read_string_index(node, "whitelist", i,
						  &other)) {
			pr_warn("Could not read whitelist entry %i\n", i);
			continue;
		}

		/* Found, so allow */
		if (strcmp(name, other) == 0)
			return true;
	}

	/*
	 * When using a blacklist, default to true
	 */
	return count_blacklist > 0;
}

static struct resource mem_res;

static bool avm_module_mem_available(void)
{
	return mem_res.flags & IORESOURCE_BUSY;
}

/**
 */
int is_kernel_module_addr(unsigned long addr)
{
	unsigned int phys_addr = virt_to_phys((void *)addr);

	return (phys_addr >= mem_res.start) && (phys_addr < mem_res.end);
}
/**
 */
static unsigned int size_special_page_aligned(unsigned int size)
{
	return ((size + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1));
}

/**
 */
static unsigned int
reserved_module_size(struct _avm_kernel_module_memory_config *CMod)
{
	if (IS_ENABLED(CONFIG_KALLSYMS_ALL))
		return size_special_page_aligned(CMod->core_size +
						 CMod->symbol_size);
	else if (IS_ENABLED(CONFIG_KALLSYMS))
		return size_special_page_aligned(CMod->core_size +
						 CMod->symbol_text_size);

	return size_special_page_aligned(CMod->core_size);
}

#if IS_ENABLED(CONFIG_ARM)

#define START_ALIGN PMD_SIZE
#define END_ALIGN PAGE_SIZE

static __init pmd_t *pmd_off_k(unsigned long virt)
{
	return pmd_offset(pud_offset(pgd_offset_k(virt), virt), virt);
}

static __init void mark_space_executable(void *_start, unsigned long size)
{
	struct map_desc map;
	unsigned long addr, start = (unsigned long)_start;
	unsigned long remap_start, remap_end;

	/*
	 * Memory will be mapped as SECTION and will span multiple PTE, so we
	 * need to redo the whole PMD.
	 */
	remap_start = round_down(start, PMD_SIZE);
	remap_end = round_up(start + size, PMD_SIZE);

	/* We refuse to remap before the space, as this may be kernel code */
	BUG_ON(remap_start != start);

	/*
	 * Preparation
	 *
	 * The kernel already mapped the ram pages, so we need to unmap them
	 * first to redo them.
	 *
	 * This is safe because:
	 *  1) the first part of memory is owned by us, so we can do what we
	 *     want
	 *  2) the remainder is not used by us, and we restore the mapping
	 *     right away
	 *
	 * There is no need to flush the TLB, as the mapping is restored as is.
	 */
	for (addr = remap_start; addr < remap_end; addr += PMD_SIZE)
		pmd_clear(pmd_off_k(addr));

	/*
	 * Part 1
	 *
	 * First map the space we need to be executable.
	 */
	map.virtual = start;
	map.pfn = virt_to_pfn(start);
	map.length = size;
	map.type = MT_MEMORY_RWX;

	iotable_init(&map, 1);

	/*
	 * Part 2
	 *
	 * Map the remaining space, if any to restore a normal non-executable
	 * mapping.
	 */

	map.virtual = start + size;
	map.pfn = virt_to_pfn(map.virtual);
	map.length = remap_end - map.virtual;
	map.type = MT_MEMORY_RW;

	if (map.length > 0)
		iotable_init(&map, 1);
}

#else

/*
 * Other platforms don't have special alignment requirements and can just
 * execute out of the normal RAM.
 */

#define START_ALIGN PAGE_SIZE
#define END_ALIGN PAGE_SIZE

static inline void __init mark_space_executable(void *start, unsigned long size)
{
}

#endif

/*
 * Use memblock iff available and the reservations will be persistent.
 *
 * On some platforms that still provide bootmem memblock allocation may not
 * survive the boot process. This is indicated by CONFIG_ARCH_DISCARD_MEMBLOCK,
 * therefore we can not use this allocated and fall back to bootmem.
 */
#if USE_MEMBLOCK

static __init phys_addr_t find_low_mem(phys_addr_t size)
{
	phys_addr_t start;
	phys_addr_t this_start, this_end, cand;
	phys_addr_t end = memblock.current_limit;
	u64 i;

	start = __pa_symbol(_end) + PAGE_SIZE;

#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 2, 0)
	for_each_free_mem_range(i, NUMA_NO_NODE, 0, &this_start, &this_end,
#else
	for_each_free_mem_range(i, NUMA_NO_NODE, &this_start, &this_end,
#endif
				NULL) {
		this_start = clamp(this_start, start, end);
		this_end = clamp(this_end, start, end);

		cand = round_up(this_start, START_ALIGN);
		if (cand < this_end && this_end - cand >= size)
			return cand;
	}

	return 0;
}

static __init unsigned long alloc_space(unsigned long size)
{
	unsigned long base;
	int err;

	/*
	 * TODO: Low memory is not actually required
	 *
	 * Traditionally the module memory is placed as close behind the kernel
	 * as possible. The main reason for this is, that relocation entries
	 * have a limited reach and must be able to reach the kernel. Choosing a
	 * location close to the kernel, increases the likely hood that the
	 * relocations will succeed.
	 *
	 * To further improve this, the allocator should consider the maximum
	 * address offset possible during relocations and choose a appropriate
	 * memory location based on that.
	 */
	base = find_low_mem(size);

	if (!base)
		return 0L;

	err = memblock_reserve(base, size);
	BUG_ON(err); /* We've found a free range, so cant fail. */

	return base;
}

static __init void free_space(unsigned long base, unsigned long size)
{
	memblock_free(base, size);
}

#else

static __init unsigned long alloc_space(unsigned long size)
{
	return CPHYSADDR(alloc_bootmem_pages(size));
}

static __init void free_space(unsigned long base, unsigned long size)
{
	free_bootmem(base, size);
}

#endif

static __init unsigned long calc_space_size_prom(void)
{
	const char *arg;
	unsigned long size;

	arg = prom_getenv("modulemem");

	if (!arg)
		return 0L;

	if (kstrtoul(arg, 0, &size)) {
		pr_err("Invalid modulemem param: %s\n", arg);
		return 0L;
	}

	return ALIGN(size, END_ALIGN);
}

static __init unsigned long calc_space_size(unsigned int *_module_count)
{
	struct _avm_kernel_module_memory_config *mod = avm_fw_module_sizes();
	unsigned long size = 0;
	unsigned int module_count = 0;

	/*
	 * Try fallback to prom specified size
	 */
	if (!mod) {
		*_module_count = 50;
		return calc_space_size_prom();
	}
	for (; mod->name; mod++) {
		if (!module_is_allowed(mod->name))
			continue;

		size += reserved_module_size(mod);
		module_count++;
	}
	*_module_count = module_count;
	/*
	 * For luck
	 *
	 * Under circumstanced not fully understood we sometimes have one page
	 * less than needed. This is a WAR to quickly fix this problem.
	 */
	size += PAGE_SIZE;

	return ALIGN(size, END_ALIGN);
}

void __init avm_module_mem_init(void)
{
	unsigned long base, size;
	unsigned int i;
	unsigned int array_size;

	size = calc_space_size(&module_alloc_size_list_elements);
	if (!size) {
		pr_info("No module information available\n");
		return;
	}
	array_size = PAGE_ALIGN(module_alloc_size_list_elements * sizeof(struct _module_alloc_size_list));
	size += array_size; /* include management-array */
	base = alloc_space(size);
	if (!base) {
		/*
		 * We don't BUG_ON here as modules can then still be loaded
		 * into vmalloc'd space to allow an update.
		 */
		pr_err("Cannot allocate module memory space\n");
		return;
	}

	mem_res.start = base;
	mem_res.end = base + size - 1; // Inclusive
	mem_res.name = "AVM Module Mem";
	mem_res.flags = IORESOURCE_MEM | IORESOURCE_BUSY;

	if (insert_resource(&iomem_resource, &mem_res)) {
		pr_err("Could not claim resource\n");
		goto out_fail;
	}

	mark_space_executable(phys_to_virt(base), size);

	module_alloc_size_list_base = (unsigned long)phys_to_virt(base);
	module_alloc_size_list_size = size;

	pr_info("Use 0x%08lx-0x%08lx (mapped at 0x%08lx-0x%08lx) for %u modules\n", base,
		base + size - 1, module_alloc_size_list_base,
		module_alloc_size_list_base + module_alloc_size_list_size - 1,
		module_alloc_size_list_elements);

	/*--- reserve place for managament-array: ---*/
	module_alloc_size_list	    = (struct _module_alloc_size_list *)module_alloc_size_list_base;
	module_alloc_size_list_size -= array_size;
	module_alloc_size_list_base += array_size;
	memset(module_alloc_size_list, 0, array_size);

	for (i = 0; i < module_alloc_size_list_elements; i++) {
		atomic_set(&module_alloc_size_list[i].alloc, 0);
	}

	return;

out_fail:
	free_space(base, size);
	mem_res.flags &= ~IORESOURCE_BUSY;
}

static __init int test_reserved(void)
{
	unsigned long pfn_start, pfn_end, i, unreserved = 0;

	if (!avm_module_mem_available())
		return 0;

	/*
	 * When using the legacy bootmem allocator pages will not be marked
	 * reserved. This is okay, because the bootmem allocator will simply not
	 * free the used pages to the buddy allocator.
	 *
	 * Sadly there seems to be no easy way to actually verify this.
	 */
	if (!USE_MEMBLOCK)
		return 0;

	/*
	 * We've allocated memory during early boot using memblock.
	 *
	 * As this requires hooks into the early setup of the arch, we check
	 * that the allocated memory is actually marked reserved in the page
	 * allocator. This is to ensure that the hook is early enough and not
	 * after the actual linux mm has been enabled.
	 *
	 * All pages must be reserved in order to be sure we own the memory. If
	 * none are reserved the allocation obviously failed. If only some are
	 * reserved the allocation failed also, and the allocated pages can be
	 * attributed to the buddy allocator.
	 */
	pfn_start = __phys_to_pfn(mem_res.start);
	pfn_end = __phys_to_pfn(mem_res.end);

	for (i = pfn_start; i <= pfn_end; i++) {
		struct page *page = pfn_to_page(i);

		if (!PageReserved(page)) {
			unreserved++;
			pr_err("Page %ld: %08x is not reserved: %08lx\n", i,
			       page_to_phys(page), page->flags);
		}
	}

	return unreserved;
}

static int __init avm_module_mem_test(void)
{
	/* Only run tests on internal FWs  */
	if (!avm_fw_is_internal())
		return 0;

	BUG_ON(test_reserved() > 0);

	return 0;
}
late_initcall(avm_module_mem_test);

/**
 */
char *module_alloc_find_module_name(char *buff, char *end, unsigned long addr)
{
	unsigned int i;
	unsigned int len;

	spin_lock_bh(&kernel_module_lock);
	for (i = 0; i < module_alloc_size_list_elements; i++) {
		if (atomic_read(&module_alloc_size_list[i].alloc) == 0)
			continue;
		if (addr < module_alloc_size_list[i].addr)
			continue;
		if (addr >= module_alloc_size_list[i].size +
				    module_alloc_size_list[i].addr)
			continue;
		len = snprintf(buff, end - buff, "0x%08lx (%s + 0x%lx)   [%s]",
			       addr, module_alloc_size_list[i].name,
			       addr - module_alloc_size_list[i].addr,
			       module_alloc_size_list[i].name);
		spin_unlock_bh(&kernel_module_lock);
		return buff + len;
	}
	spin_unlock_bh(&kernel_module_lock);
	len = snprintf(buff, end - buff, "0x%08lx", addr);
	return buff + len;
}

/**
 * ret: 0 addr-range freed for re-use
 */
static int module_alloc_size_list_free(unsigned long addr)
{
	unsigned int i;

	spin_lock_bh(&kernel_module_lock);
	for (i = 0; i < module_alloc_size_list_elements; i++) {
		if (module_alloc_size_list[i].addr != addr)
			continue;

		if (atomic_read(&module_alloc_size_list[i].alloc) != 1)
			continue;

		pr_debug(
			"module=%s pointer 0x%lx found in kernel-module-list -freed for re-use\n",
			module_alloc_size_list[i].name, addr);
		// TODO: should this use the kernel poisoning?
		memset((void *)module_alloc_size_list[i].addr, 0xCC,
		       module_alloc_size_list[i].size);
		atomic_set(&module_alloc_size_list[i].alloc, 0);
		kmemleak_free((void *)addr);
		spin_unlock_bh(&kernel_module_lock);
		return 0;
	}
	pr_debug("pointer 0x%lx not found in kernel-module-list\n", addr);
	spin_unlock_bh(&kernel_module_lock);
	return -EFAULT;
}

/**
 */
#if defined(CONFIG_CHECK_TIMER_ON_FREED_MODULE)
int module_alloc_check_pointer(unsigned long addr, char **name)
{
	unsigned int i;

	*name = NULL;
	for (i = 0; i < module_alloc_size_list_elements; i++) {
		if (module_alloc_size_list[i].addr > addr) {
			continue;
		}
		if (module_alloc_size_list[i].addr +
			    module_alloc_size_list[i].size <=
		    addr) {
			continue;
		}
		if (atomic_read(&module_alloc_size_list[i].alloc) == 1) {
			return 0;
		}
		*name = module_alloc_size_list[i].name;
		return -1;
	}
	return 1;
}
#endif /*--- #if defined(CONFIG_CHECK_TIMER_ON_FREED_MODULE) ---*/

/**
 */
static int find_module_area_by_addr(unsigned long addr)
{
	unsigned int i;

	if (addr >= module_alloc_size_list_base) {
		/*--- fast decision ---*/
		return -1;
	}
	for (i = 0; i < module_alloc_size_list_elements; i++) {
		if (addr < module_alloc_size_list[i].addr) {
			break;
		}
		if (addr >= module_alloc_size_list[i].addr + module_alloc_size_list[i].size) {
			continue;
		}
		return i;
	}
	return -1;
}

/**
 * @brief get module-alloc-area-infos if addr in range
 * @return start (zero if out of range)
 */
unsigned long get_modulealloc_area(unsigned long addr,
				   char **module_name,
				   unsigned int *allocated,
				   unsigned long *size)
{
	int idx;
	char *name = "";
	unsigned int _allocated = 0;
	unsigned long _size = 0;
	unsigned long _addr = 0;

	idx = find_module_area_by_addr(addr);
	if (idx >= 0) {
		name = module_alloc_size_list[idx].name;
		_size = module_alloc_size_list[idx].size;
		_allocated = atomic_read(&module_alloc_size_list[idx].alloc);
		_addr = module_alloc_size_list[idx].addr;

		pr_debug("%s: 0x%0lx - is idx=%d [%s] in range %0lx - %0lx allocated=%u\n",
			 __func__, addr, idx, name, _addr, _addr + _size, _allocated);
	} else if ((addr >= module_alloc_size_list_base) &&
		   (addr < module_alloc_size_list_base + module_alloc_size_list_size)) {
		/*--- reserved but now never allocated ---*/
		_size = module_alloc_size_list_size;
		_addr = module_alloc_size_list_base;
	}
	if (module_name)
		*module_name = name;
	if (size)
		*size = _size;
	if (allocated)
		*allocated = _allocated;
	return _addr;
}

/**
 */
static unsigned long module_alloc_get_reserved_size_by_name(const char *name)
{
	struct _avm_kernel_module_memory_config *mod = avm_fw_module_sizes();

	if (!mod)
		return 0;

	for (; mod->name; mod++) {
		if (!strcmp(mod->name, name)) {
			return reserved_module_size(mod);
		}
	}

	return 0;
}

static int module_alloc_waste;
/**
 */
static unsigned long module_alloc_size_list_alloc(unsigned long size,
						  char *name,
						  enum avm_module_mem_type type)
{
	unsigned long aligned_module_size;
	unsigned int i;

	if (!avm_module_mem_available())
		return 0UL;

	if (!module_is_allowed(name)) {
		return 0UL;
	}

	size = size_special_page_aligned(size);

	spin_lock_bh(&kernel_module_lock);
	for (i = 0; i < module_alloc_size_list_elements; i++) {
		if (!strcmp(module_alloc_size_list[i].name, name)) {
			if (module_alloc_size_list[i].type == type) {
				pr_debug("module '%s' addr %lx found\n", name,
					 module_alloc_size_list[i].addr);
				if (atomic_read(
					    &module_alloc_size_list[i].alloc)) {
					pr_debug(
						"module '%s' already allocated\n",
						name);
					spin_unlock_bh(&kernel_module_lock);
					return 0UL;
				}
				break;
			}
		}
		if (module_alloc_size_list[i].name[0] == '\0') {
			snprintf(module_alloc_size_list[i].name,
				 sizeof(module_alloc_size_list[i].name), "%s",
				 name);
			module_alloc_size_list[i].type = type;
			pr_debug("new module '%s' will use entry %d\n", name,
				 i);
			break;
		}
	}
	if (i == module_alloc_size_list_elements) {
		pr_err("module alloc table full\n");
		spin_unlock_bh(&kernel_module_lock);
		return 0UL;
	}
	/*--- wenn noch keine addresse, dann festlegen ---*/
	if (module_alloc_size_list[i].addr == 0) {
		if (size > module_alloc_size_list_size) {
			module_alloc_size_list[i].name[0] = '\0';
			pr_err("no kernel-space for module '%s' (0x%lx bytes) -> use default\n",
			       name, size);
			spin_unlock_bh(&kernel_module_lock);
			return 0UL;
		}
		module_alloc_size_list[i].size = size;
		module_alloc_size_list[i].addr = module_alloc_size_list_base;

		module_alloc_size_list_size -= size;
		module_alloc_size_list_base += size;

		aligned_module_size = module_alloc_get_reserved_size_by_name(
			module_alloc_size_list[i].name);

		pr_info("give 0x%lx bytes at 0x%lx to module '%s' (0x%x bytes left)\n",
			module_alloc_size_list[i].size,
			module_alloc_size_list[i].addr,
			module_alloc_size_list[i].name,
			module_alloc_size_list_size);
		if (aligned_module_size > size) {
			module_alloc_waste += aligned_module_size - size;
			pr_warn("%s: warning: module '%s' reserved size %lu is to great for demand size %lu - waste %lu (module_alloc_waste=%d)\n",
				__func__, module_alloc_size_list[i].name,
				aligned_module_size, size,
				aligned_module_size - size, module_alloc_waste);
		} else if (size > aligned_module_size) {
			module_alloc_waste -= size - aligned_module_size;
			pr_warn("%s: error: module '%s' reserved size %lu too small for demand size %lu - need %lu more (module_alloc_waste=%d)\n",
				__func__, module_alloc_size_list[i].name,
				aligned_module_size, size,
				size - aligned_module_size, module_alloc_waste);
		}
	}
	/*--- segment groesse überprüfen ---*/
	if (module_alloc_size_list[i].size < size) {
		pr_err("invalid size change 0x%lx bytes < 0x%lx bytes (module '%s')\n",
		       module_alloc_size_list[i].size, size,
		       module_alloc_size_list[i].name);
		spin_unlock_bh(&kernel_module_lock);
		return 0UL;
	}
	atomic_set(&module_alloc_size_list[i].alloc, 1);
	spin_unlock_bh(&kernel_module_lock);
	kmemleak_alloc((void *)module_alloc_size_list[i].addr, size, 1, GFP_KERNEL);
	return module_alloc_size_list[i].addr;
}

void *avm_module_mem_alloc(struct module *mod, unsigned long size,
			   enum avm_module_mem_type type)
{
	void *ptr = NULL;

	/*
	 * We only allocate on the core type.
	 *
	 * TODO: the code also handles type_page which seems to be used nowhere.
	 */
	if (type == avm_module_mem_type_core)
		ptr = (void *)module_alloc_size_list_alloc(size, mod->name,
							   type);

	if (!ptr)
		ptr = module_alloc(size);

	return ptr;
}

void avm_module_mem_free(void *ptr)
{
	if (is_kernel_module_addr((unsigned long)ptr))
		WARN_ON(module_alloc_size_list_free((unsigned long)ptr));
	else
		module_memfree(ptr);
}

/**
 */
static void module_alloc_proc_allocated(struct seq_file *file, void *ctx)
{
	unsigned int i;
	unsigned long allocated = 0;

	seq_printf(file, "%30s %15s %15s\n", "Module", "Allocated", "Reserved");

	for (i = 0; i < module_alloc_size_list_elements; i++) {
		struct _module_alloc_size_list *mod =
			module_alloc_size_list + i;
		unsigned long reserved;

		// End of allocated list
		if (!*mod->name) {
			break;
		}

		allocated += mod->size;

		seq_printf(file, "%30s %15ld", mod->name, mod->size);

		reserved = module_alloc_get_reserved_size_by_name(mod->name);

		if (reserved == 0) {
			seq_printf(file, " %15s", "-");
		} else {
			seq_printf(file, " %15ld", reserved);
		}

		seq_puts(file, "\n");
	}

	seq_printf(file, "\n  Modules: %2u from %2u\n    Total: %8ld\nAllocated: %8ld\n Reserved: %8d\n",
		   i, module_alloc_size_list_elements,
		   module_alloc_size_list_size + allocated, allocated,
		   module_alloc_size_list_size);
}

#define MODULE_MEM_PROC_SIZES_RESERVED (void *)0
#define MODULE_MEM_PROC_SIZES_ALL (void *)1

/**
 */
static void module_alloc_proc_sizes(struct seq_file *file, void *ctx)
{
	struct _avm_kernel_module_memory_config *mod;

	seq_printf(file, "%30s %15s %15s %15s\n", "Module", "Size", "CoreSize",
		   "SymbolSize");

	if (!avm_fw_module_sizes())
		return;

	for (mod = avm_fw_module_sizes(); mod->name; mod++) {
		unsigned int symbol_size;

		if (!module_is_allowed(mod->name) &&
		    ctx == MODULE_MEM_PROC_SIZES_RESERVED)
			continue;

		if (IS_ENABLED(CONFIG_KALLSYMS_ALL))
			symbol_size = mod->symbol_size;
		else if (IS_ENABLED(CONFIG_KALLSYMS))
			symbol_size = mod->symbol_text_size;
		else
			symbol_size = 0;

		seq_printf(file, "%30s %15d %15d %15d\n", mod->name,
			   reserved_module_size(mod), mod->core_size,
			   symbol_size);
	}
}

/**
 */
static __init int module_alloc_proc_init(void)
{
	proc_mkdir("avm/module", NULL);

	add_simple_proc_file("avm/module/allocated", NULL,
			     module_alloc_proc_allocated, NULL);
	add_simple_proc_file("avm/module/reserved", NULL,
			     module_alloc_proc_sizes,
			     MODULE_MEM_PROC_SIZES_RESERVED);
	add_simple_proc_file("avm/module/sizes", NULL, module_alloc_proc_sizes,
			     MODULE_MEM_PROC_SIZES_ALL);

	return 0;
}
late_initcall(module_alloc_proc_init);
