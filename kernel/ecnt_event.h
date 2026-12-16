// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef ECNT_EVENT_H_
#define ECNT_EVENT_H_

/************************************************************************
 *                  I N C L U D E S
 ************************************************************************/
#include "ecnt_event_global/ecnt_event_global.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 ************************************************************************/

/************************************************************************
 *                  M A C R O S
 ************************************************************************/
#define WORKMGR_QUEUE_ID 0
#define WORKMGR_MAX_QUEUE 1

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
struct event_work {
	/* These two members must be first. */
	struct event_work *next;
	struct event_work *prev;

	int type;
	int event_data_len;
	int (*work_free_callback)(struct event_work *work);

	struct ecnt_event_data *event_data;

	struct work_struct mywork;
};

struct event_work_head {
	/* These two members must be first. */
	struct event_work *next;
	struct event_work *prev;

	__u32 qlen;
	spinlock_t lock;
};

union {
	struct event_work_head list;
	char pad[SMP_CACHE_BYTES];
} workmgr_pool[WORKMGR_MAX_QUEUE];

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */
atomic_t workmgr_alloc_no;

int workmgr_limit = 12;
int workmgr_limit_max = 30;
int workmgr_max_alloc_no = 0;
int workmgr_alloc_fail = 0;
int workmgr_max_list_len = 0;

int event_send_total = 0;
int event_send_err = 0;

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline __u32 work_queue_len(const struct event_work_head *list_)
{
	return list_->qlen;
}

static inline struct event_work *work_peek(const struct sk_buff_head *list_)
{
	struct event_work *work = (struct event_work *)(list_->next);

	if (work == (struct event_work *)list_)
		work = NULL;
	return work;
}

static inline void __work_unlink(struct event_work *work, struct event_work_head *list)
{
	struct event_work *next, *prev;

	list->qlen--;
	next = work->next;
	prev = work->prev;
	work->next = work->prev = NULL;
	next->prev = prev;
	prev->next = next;
}

static inline struct event_work *__work_dequeue(struct event_work_head *list)
{
	struct event_work *work = work_peek((struct sk_buff_head *)list);
	if (work)
		__work_unlink(work, list);
	return work;
}

static inline void __work_insert(struct event_work *newsk,
				 struct event_work *prev, struct event_work *next,
				 struct event_work_head *list)
{
	newsk->next = next;
	newsk->prev = prev;
	next->prev = prev->next = newsk;
	list->qlen++;
}

static inline void __work_queue_after(struct event_work_head *list,
				      struct event_work *prev,
				      struct event_work *newsk)
{
	__work_insert(newsk, prev, prev->next, list);
}

static inline void __work_queue_head(struct event_work_head *list,
				     struct event_work *newsk)
{
	__work_queue_after(list, (struct event_work *)list, newsk);
}

static inline void __work_queue_head_init(struct event_work_head *list)
{
	list->prev = list->next = (struct event_work *)list;
	list->qlen = 0;
}

static inline void work_queue_head_init(struct event_work_head *list)
{
	spin_lock_init(&list->lock);
	__work_queue_head_init(list);
}

#endif /* ECNT_EVENT_H_ */
