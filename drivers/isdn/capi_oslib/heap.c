/* 
 * heap.c
 * Copyright (C) 2002, AVM GmbH. All rights reserved.
 * 
 * This Software is  free software. You can redistribute and/or
 * modify such free software under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * The free software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this Software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA, or see
 * http://www.opensource.org/licenses/lgpl-license.html
 * 
 * Contact: AVM GmbH, Alt-Moabit 95, 10559 Berlin, Germany, email: info@avm.de
 */

#include <linux/kernel.h>
/*--- #include <limits.h> ---*/
#include "heap.h"
#include "tools.h"

#undef assert
#undef info
#undef log

#if defined (LOG_HEAP) && !defined (NDEBUG)
# define MEM_DEBUG
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void printl (char * fmt, ...);

#if !defined (NDEBUG)
# define assert(x)	(!(x)?printl (KERN_ERR TARGET ": assert failed in %s(%d): %s\n", \
			__FILE__, __LINE__, #x):((void) 0))
# define info(x)	(!(x)?printl (KERN_INFO TARGET ": info failed in %s(%d): %s\n", \
			__FILE__, __LINE__, #x):((void) 0))
#else
# define assert(x)	((void) 0)
# define info(x)	((void) 0)
#endif

#define	log(f, a...)	printl (KERN_INFO TARGET ": " f, ##a)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define	BLOCK_USED	0xaffa
#define	BLOCK_FREE	0xa7fe

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _block_head {
	
	unsigned		info;
	unsigned		length;
	struct _block_head *	prev;
	struct _block_head *	next;
} block_head;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _mem_block {
	
	block_head	dummy;
	unsigned char	data[1];
} mem_block;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _master_head {
	
	unsigned	size;
#if defined (MEM_DEBUG)
	unsigned	free_error;
	unsigned	alloc_error;
	unsigned	used_max;
	unsigned	used_now;
#endif
	block_head *	free_block_1;
	block_head	block_1;
} master_head;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void * heap_init (void * base, unsigned size) {
	master_head *	master;
	block_head *	block;
	
	if (NULL == base) {
		return NULL;
	}
	master = (master_head *) base;
	block = &(master->block_1);
	master->size = size;
	master->free_block_1 = &(master->block_1);
	
#if defined (MEM_DEBUG)
	master->free_error = 0;
	master->alloc_error = 0;
	master->used_max = 0;
	master->used_now = 0;
#endif

	block->prev = NULL;
	block->next = NULL;
	block->length = size - sizeof (master_head);
	block->info = BLOCK_FREE;

	return base;
} /* heap_init */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void heap_exit (void * heap) {

	heap = NULL;
} /* heap_exit */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG)
static void heap_collect_info (void * heap, heap_info * info) {
	master_head *	mh;
	block_head *	bh;

	if (heap == NULL) {
		return;
	}
	mh = (master_head *) heap;
	bh = &(mh->block_1);
	
	info->free_count = 0;
	info->free_size = 0;
	info->free_max = 0;
	info->free_min = UINT_MAX;
	info->used_count = 0;
	info->used_size = 0;
	info->used_max = 0;
	info->used_min = UINT_MAX;
#if defined (MEM_DEBUG)
	info->used_total = mh->used_max;
#endif
	do {
		if (bh->info == BLOCK_FREE) {
			info->free_count++;
			info->free_size += bh->length;
			if (info->free_max < bh->length) {
				info->free_max = bh->length;
			}
			if (info->free_min > bh->length) {
				info->free_min = bh->length;
			}
		} else {
			info->used_count++;
			info->used_size += bh->length;
			if (info->used_max < bh->length) {
				info->used_max = bh->length;
			}
			if (info->used_min > bh->length) {
				info->used_min = bh->length;
			}
		}
		bh = (block_head *) (&((mem_block *) bh)->data[bh->length]);
	} while ((unsigned char *) bh < (unsigned char *) mh + mh->size);
	info->mem_in_use = sizeof (master_head)
			 + (info->used_count + info->free_count - 1) 
			 				* sizeof (block_head);
#if defined (MEM_DEBUG)
	info->free_error = mh->free_error;
	info->alloc_error = mh->alloc_error;
#endif
} /* heap_collect_info */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG)
static int heap_check (void * heap) {
	master_head *	mh;
	block_head *	bh;
	block_head *	last_free = NULL;
	unsigned	free = 0;
	unsigned	used = 0;
	
	if (NULL == heap) {
		return 12;
	}
	mh = (master_head *) heap;
	bh = mh->free_block_1;
	if (((master_head *) bh < mh) || ((unsigned char *) bh > ((unsigned char *) mh + mh->size))) {
		/* free_block_1 out of range */
		return 1;
	}
	bh = &(mh->block_1);
	while ((unsigned char *) bh < (unsigned char *) mh + mh->size) {
		switch (bh->info) {

		case BLOCK_FREE: 
			free += bh->length + sizeof (block_head);
			if (bh->length > mh->size - sizeof (master_head)) {
				/* invalid block size */
				return 2;		
			}
			if (bh < mh->free_block_1) {
				/* current block before 1st free block */
				return 3;		
			}
			if (bh->prev != NULL) {
				if (bh->prev->info != BLOCK_FREE) {
					/* pointer to previous block invalid */
					return 4;	
				}
				if (bh->prev != last_free) {
					/* current free block does not point to previous one */
					return 5;	
				}
			}
			if (bh->next != NULL) {
				if (bh->next->info != BLOCK_FREE) {
					/* pointer to next block invalid */
					return 6;	
				}
			}
			if (last_free != NULL) {
				if (last_free->next != bh) {
					/* last free block does not point to current one */
					return 7;
				}
				if ((unsigned char *) last_free + last_free->length == (unsigned char *) bh) {
					/* consecutive free blocks */
					return 8;
				}
			}
			last_free = bh;
			break;

		case BLOCK_USED:
			used += bh->length + sizeof (block_head);
			if (bh->length > mh->size - sizeof (master_head)) {
				/* invalid block size */
				return 9;
			}
			break;
			
		default:
			log ("MemErrorAddr: %x\n", &(bh->info));
			/* invalid info flag */
			return 10;
		}
		bh = (block_head *) &(((mem_block *) bh)->data[bh->length]);
	}
	if ((free + used + sizeof (master_head) - sizeof (block_head)) != mh->size) {
		/* estimated and real base memory sizes do not match */
		return 11;
	}
	return 0;
} /* heap_check */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG)
static void heap_print_info (master_head * master) {
	heap_info	info;

	heap_collect_info (master, &info);
	log ("heap status:\n");
	log ("  Free (%u:%u)\n", info.free_count, info.free_size);
	log ("  Used (%u:%u)\n", info.used_count, info.used_size);
#if defined (MEM_DEBUG)
	if (info.alloc_error != 0) {
		log ("  AllocError %u\n", info.alloc_error);
	}
	if (info.free_error != 0) {
		log ("  FreeError %u\n", info.free_error);
	}
	log ("  UsedMax %u\n", info.used_total);
#endif
	log ("  SystemUsedSize %u\n", info.mem_in_use);
	log ("  FreeBiggest %u\n", info.free_max);
	log ("  FreeSmallest %u\n", info.free_min);
	log ("  UsedBiggest %u\n", info.used_max);
	log ("  UsedSmallest %u\n", info.used_min);
	log ("  Check %d\n", heap_check (master));
} /* heap_print_info */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void * heap_alloc (void * heap, unsigned size) {
	master_head *	master;
	block_head *	block;
	block_head *	new_block;
	
	if (NULL == heap) {
		return NULL;
	}
	master = (master_head *) heap;
	size = (size + sizeof (int) - 1) & ~(sizeof (int) - 1);
	block = master->free_block_1;
	while (block != NULL) {
		if (block->length < (size + sizeof (block_head))) {
			if ((block->length != size) || (block->next == NULL)) {
				assert (block->info == BLOCK_FREE);
				block = block->next;
				continue;
			}
		}
		if (block->length != size) {
			new_block = (block_head *) (&((mem_block *) block)->data[size]);
			new_block->next = block->next;
			new_block->prev = block->prev;
			new_block->length = block->length - size - sizeof (block_head);
			if (new_block->next != NULL) {
				new_block->next->prev = new_block;
			}
			if (new_block->prev != NULL) {
				new_block->prev->next = new_block;
			}
			if (master->free_block_1 == block) {
				master->free_block_1 = new_block;
			}
		} else {
			assert (block->next != NULL);
			block->next->prev = block->prev;
			if (block->prev != NULL) {
				block->prev->next = block->next;
			}
			if (master->free_block_1 == block) {
				master->free_block_1 = block->next;
			}
		}
		block->info = BLOCK_USED;
		block->length = size;
#if defined (MEM_DEBUG)
		master->used_now += size;
		if (master->used_now > master->used_max) {
			master->used_max = master->used_now;
		}
#endif
		return (((mem_block *) block)->data);
	}
#if defined (MEM_DEBUG)
	master->alloc_error++;
#endif
#if !defined (NDEBUG) && defined (LOG_HEAP_ALL)
	heap_print_info (master);
#endif

	return NULL;
} /* heap_alloc */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void heap_free (void * heap, void * mem) {
	master_head *	master;
	block_head *	block;
	block_head * 	prev_free;
	block_head *	next_free;

	if ((NULL == heap) || (NULL == mem)) {
		return;
	}
	master = (master_head *) heap;
	block = (block_head *) ((unsigned char *) mem - sizeof (block_head));
	if ((block->info != BLOCK_USED) 
	||  ((void *) block < heap) || ((unsigned char *) block > (unsigned char *) master + master->size)) {
#if defined (MEM_DEBUG)
		master->free_error++;
#endif
#if !defined (NDEBUG)
		log ("Free failed, Check %d\n", heap_check (heap));
#endif
		return;
	}
#if defined (MEM_DEBUG)
	master->used_now -= block->length;
#endif
	prev_free = NULL;
	next_free = master->free_block_1;
	while (next_free < block) {
		assert (next_free->info = BLOCK_FREE);
		prev_free = next_free;
		next_free = next_free->next;
	}
	block->info = BLOCK_FREE;
	next_free->prev = block;
	if (prev_free != NULL) {
		prev_free->next = block;
	}
	block->next = next_free;
	block->prev = prev_free;

	if ((unsigned char *) next_free == (unsigned char *) mem + block->length) {
		block->length += sizeof (block_head) + next_free->length;
		block->next = next_free->next;
		if (block->next != NULL) {
			block->next->prev = block;
		}
	}
	if ((prev_free != NULL) 
	&&  (((unsigned char *) prev_free + prev_free->length + sizeof (block_head)) == (unsigned char *) block)) {
		prev_free->length += block->length + sizeof (block_head);
		prev_free->next = block->next;
		if (block->next != NULL) {
			block->next->prev = prev_free;
		}
	}
	if (master->free_block_1 > block) {
		master->free_block_1 = block;
	}
} /* heap_free */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
