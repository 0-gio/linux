/* SPDX-License-Identifier: GPL-2.0+ */
#ifndef _AVM_COMPAT_MISC_H_
#define _AVM_COMPAT_MISC_H_
#include <linux/blkdev.h>
#include <linux/device.h>
#include <linux/rtc.h>
#include <linux/mm.h>
#include <linux/version.h>
#include <linux/mtd/mtd.h>
#include <asm/siginfo.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <avm/sammel/helpers.h>

/*
 * Sorted by developer interest: items for newer kernels/interfaces first,
 * since are likely to be used the most.  Fixes to old interfaces are less
 * relevant, so are put last.
 */

#if !(LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(4, 4, 255) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(4, 19, 255) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(5, 10, 255) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(5, 15, 209) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(6, 1, 175) \
		|| LINUX_STABLE_VERSION_HAS_SUBLEVEL(6, 6, 142))
static inline bool mem_is_zero(const void *s, size_t n)
{
	return !memchr_inv(s, 0, n);
}
#endif

/*
 * of_overlay_fdt_apply() got a fourth argument in Linux v6.6.
 *
 * commit 47284862bfc7 ("of: overlay: Extend of_overlay_fdt_apply() to specify
 * the target node")
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 0)
#define of_overlay_fdt_apply(_o, _s, _i, _b) \
	({ (void)(_b); of_overlay_fdt_apply((_o), (_s), (_i)); })
#endif

/* of_property_for_each_u32() lost two internal arguments.
 *
 * Appeared first in 6.11 (9722c3b66e21f), but was also backported to (at least)
 * 6.6.76 (914ef7d1a702c).
 * commit 9722c3b66e21f ("of: remove internal arguments from of_property_for_each_u32()")
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 6, 76) || \
	(LINUX_VERSION_CODE >= KERNEL_VERSION(6, 7, 0) && LINUX_VERSION_CODE < KERNEL_VERSION(6, 11, 0))

#define compat_of_property_for_each_u32(np, propname, prop, p, u)		\
	of_property_for_each_u32(np, propname, prop, p, u)
#else
#define compat_of_property_for_each_u32(np, propname, prop, p, u)		\
	of_property_for_each_u32(np, propname, u)
#endif
/*
 * blkdev_put() changed its second argument from enum FMOD_{READ,EXCL} to
 * blk_holder_ops in Linux v6.5, but semantics are kept.
 *
 * commit 2736e8eeb0cc ("block: use the holder as indication for exclusive
 * opens")
 */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 5, 0)
#define blkdev_put(_b, _h) blkdev_put(_b, _h ? FMODE_EXCL : FMODE_READ)
#endif

/*
 * Linux < v6.4 has class_create() defined as a wrapper macro with an owner
 * argument.
 * Linux v6.4 uses a function, but without the owner parameter.
 */
#ifndef class_create
#define class_create(owner, name) class_create(name)
#endif

/* Linux >= v6.4 requires passing the semaphore count explicitly */
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 4, 0)
#define DEFINE_SEMAPHORE_1(name) DEFINE_SEMAPHORE(name)
#else
#define DEFINE_SEMAPHORE_1(name) DEFINE_SEMAPHORE(name, 1)
#endif

#ifndef fallthrough /* Linux << v5.4 */
#if __has_attribute(__fallthrough__)
# define fallthrough                    __attribute__((__fallthrough__))
#else
# define fallthrough                    do {} while (0)  /* fallthrough */
#endif
#endif /* fallthrough */

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 5, 0)
/*
 * blkdev_get_by_dev() got an additional blk_holder_ops pointer argument in
 * Linux v6.5.
 *
 * commit 0718afd47f70 ("block: introduce holder ops")
 */
#define blkdev_get_by_dev(_b, _m, _x, _h) \
	({ (void)(_h); blkdev_get_by_dev(_b, _m, _x); })
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 16, 0)
/*
 * thread_task() was introduced because the task_struct can't be
 * accessed directly anymore depenying on the CONFIG_THREAD_INFO_IN_TASK setting.
 *
 * commit fa191b71 ARM: 9150/1: Fix PID_IN_CONTEXTIDR regression when THREAD_INFO_IN_TASK=y
 */
static inline struct task_struct *thread_task(struct thread_info* ti)
{
#if IS_ENABLED(CONFIG_THREAD_INFO_IN_TASK)
	return (struct task_struct *)ti;
#else
	return ti->task;
#endif
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 8, 0)
#define copy_from_kernel_nofault probe_kernel_read
#define get_kernel_nofault(retval, addr) probe_kernel_address(addr, retval)
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 0, 0)
#define totalram_pages() totalram_pages
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)
/*
 * Upstream has re-ordered the arguments of kernel_read and kernel_write, and
 * made the loff_t arg a pointer.  Provide avm_* wrappers that use the new
 * signature.
 */
#define avm_kernel_read(file, buf, count, poff)  kernel_read(file, *(poff), buf, count)
#define avm_kernel_write(file, buf, count, poff) kernel_write(file, buf, count, *(poff))
#else
#define avm_kernel_read kernel_read
#define avm_kernel_write kernel_write
#endif

#ifndef __ro_after_init /* Linux << v4.6 */
#define __ro_after_init
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(3, 19, 0)
#define rtc_time64_to_tm(a, b) rtc_time_to_tm(a, b)
#endif

struct mtd_erase_waiter {
	wait_queue_head_t wait_q;
};

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 17, 0)
void mtd_prepare_erase_compat(struct erase_info *instr,
				     struct mtd_info *mtd,
				     struct mtd_erase_waiter *waiter);

int mtd_erase_compat(struct mtd_info *mtd,
		     struct erase_info *instr,
		     struct mtd_erase_waiter *waiter);

#else /* Linux >= v4.17 */

static inline void mtd_prepare_erase_compat(struct erase_info *instr,
					    struct mtd_info *mtd,
					    struct mtd_erase_waiter *waiter)
{ }

static inline int mtd_erase_compat(struct mtd_info *mtd,
				   struct erase_info *instr,
				   struct mtd_erase_waiter *waiter)
{
	return mtd_erase(mtd, instr);
}
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 14, 0)
#define get_task_state(t) READ_ONCE((t)->__state)
#else
#define get_task_state(t) ((t)->state)
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 19, 0)
#define SEND_SIGINFO_PID PIDTYPE_PID
#else
#define SEND_SIGINFO_PID false
#endif
#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 20, 0)
typedef siginfo_t kernel_siginfo_t;
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 12, 0)
static inline void *kvmalloc(size_t size, gfp_t gfp)
{
	unsigned int *p;

	p = kmalloc(size, GFP_KERNEL);

	if (!p && size >= PAGE_SIZE)
		p = vmalloc(size);

	return p;
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 16, 0)
#define memblock_phys_free memblock_free
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0)
static inline bool mmap_read_trylock(struct mm_struct *mm)
{
	bool ret;

	ret = down_read_trylock(&mm->mmap_sem) != 0;
	return ret;
}

static inline void mmap_read_unlock(struct mm_struct *mm)
{
	up_read(&mm->mmap_sem);
}
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)
#define global_zone_page_state global_page_state
#endif

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 9, 0)
#define total_slab_pages()	(global_node_page_state_pages(NR_SLAB_RECLAIMABLE_B) + \
				 global_node_page_state_pages(NR_SLAB_UNRECLAIMABLE_B))
#elif LINUX_VERSION_CODE >= KERNEL_VERSION(4, 13, 0)
#define total_slab_pages()	(global_node_page_state(NR_SLAB_RECLAIMABLE) + \
				 global_node_page_state(NR_SLAB_UNRECLAIMABLE))
#else
#define total_slab_pages()	(global_page_state(NR_SLAB_RECLAIMABLE) + \
				 global_page_state(NR_SLAB_UNRECLAIMABLE))
#endif

#endif /* _AVM_COMPAT_MISC_H_ */
