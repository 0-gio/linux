/* SPDX-License-Identifier: GPL-2.0+ */

#include "rmnet_skb_recycler.h"
#include "rmnet_map.h"

#define RMNET_SKB_RECYCLE_LEN (256 + RMNET_MAP_DESC_HEADROOM)
#define RMNET_SKB_RECYCLE_MAX 256
static struct sk_buff_head recycle_list;

/* nop, only used to identify the skb via its destructor field */
static void rmnet_skb_recycler_dtor(struct sk_buff *skb) { }

static int rmnet_skb_recycler_can_consume(struct sk_buff *skb)
{
	if (skb->destructor != rmnet_skb_recycler_dtor)
		return 0;

	if (skb_cloned(skb))
		return 0;

	if (skb_shinfo(skb)->frag_list)
		return 0;

	return 1;
}

static void rmnet_skb_recycler_mark_skb(struct sk_buff *skb)
{
	skb->destructor = rmnet_skb_recycler_dtor;
}

static void rmnet_skb_recycler_reset_skb(struct sk_buff *skb)
{
	struct skb_shared_info *shinfo;

	/* TODO: this is very conservative, might be able to clear less */
	memset(skb, 0, offsetof(struct sk_buff, tail));
	atomic_set(&skb->users, 1);
	skb->data = skb->head;
	skb_reset_tail_pointer(skb);
	skb->mac_header = (typeof(skb->mac_header))~0U;
	skb->transport_header = (typeof(skb->transport_header))~0U;

	shinfo = skb_shinfo(skb);
	memset(shinfo, 0, offsetof(struct skb_shared_info, dataref));
	atomic_set(&shinfo->dataref, 1);
}

struct sk_buff *rmnet_skb_recycler_alloc(unsigned int size,
					 struct rmnet_port *port)
{
	struct sk_buff *skb = NULL;

	/* Caller needs to handle allocation if requested size is too large */
	if (unlikely(size > RMNET_SKB_RECYCLE_LEN))
		goto miss;

	skb = skb_dequeue(&recycle_list);
	if (likely(skb)) {
		/* Resetting SKB clears mark, so needs to be set again */
		rmnet_skb_recycler_mark_skb(skb);
		port->stats.skb_recycle_hit++;
		return skb;
	}

	skb = alloc_skb(RMNET_SKB_RECYCLE_LEN, GFP_ATOMIC);
	if (skb)
		rmnet_skb_recycler_mark_skb(skb);

miss:
	port->stats.skb_recycle_miss++;
	return skb;
}

int rmnet_skb_recycler_consume(struct sk_buff *skb)
{
	struct skb_shared_info *shinfo;
	int i;

	if (!rmnet_skb_recycler_can_consume(skb))
		return 0;

	if (skb_queue_len(&recycle_list) > RMNET_SKB_RECYCLE_MAX)
		return 0;

	shinfo = skb_shinfo(skb);
	for (i = 0; i < shinfo->nr_frags; i++)
		__skb_frag_unref(&shinfo->frags[i]);

	rmnet_skb_recycler_reset_skb(skb);
	skb_queue_head(&recycle_list, skb);

	return 1;
}

void rmnet_skb_recycler_init(void)
{
	skb_queue_head_init(&recycle_list);
}
