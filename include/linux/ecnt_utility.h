// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/*
 *  global_inc/lib/ecnt_utility.h
 */

#ifndef _ECNT_UTILITY_H_
#define _ECNT_UTILITY_H_

/**
 * memcpy4 - Copy one area of memory to another
 * @dest: Where to copy to
 * @src: Where to copy from
 * @count: The size of the area.
 *
 * You should not use this function to access IO space, use memcpy_toio()
 * or memcpy_fromio() instead.
 */
extern void *memcpy4(void *dest, const void *src, size_t count);
extern ssize_t ecnt_kernel_fs_read(struct file *osfd, char __user *pDataPtr, size_t readLen, loff_t *fpos);
extern ssize_t ecnt_kernel_fs_write(struct file *osfd, const char __user *pDataPtr, size_t writeLen, loff_t *fpos);
extern int ecnt_kernel_fs_read_check(struct file *osfd);
extern int ecnt_kernel_fs_write_check(struct file *osfd);

static inline void spin_lock_bh_ecnt(spinlock_t *lock)
{
	spin_lock_bh(lock);
}

static inline void spin_unlock_bh_ecnt(spinlock_t *lock)
{
	spin_unlock_bh(lock);
}
#endif // #ifndef _ECNT_UTILITY_H_
