// SPDX-License-Identifier: GPL-2.0-or-later
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#include <net/skb_recycler.h>

#define SKB_HEADROOM 128
#define SKB_RECYCLE_LEN (1500 + SKB_HEADROOM)
#define SKB_RECYCLE_MAX_SKBS 256

static struct sk_buff_head recycle_list;

#ifdef SKB_RECYCLER_DEBUG_STATS
static int hit;
static int miss;
static int total;
#endif /* SKB_RECYCLER_DEBUG_STATS */

/* nop, only used to identify the skb via its destructor field */
static void skb_recycler_dtor(struct sk_buff *skb) { }

static int skb_recycler_can_consume(struct sk_buff *skb)
{
	if (skb->destructor != skb_recycler_dtor)
		return 0;

	if (skb_cloned(skb))
		return 0;

	if (skb_shinfo(skb)->frag_list)
		return 0;

	return 1;
}

static void skb_recycler_mark_skb(struct sk_buff *skb)
{
	skb->destructor = skb_recycler_dtor;
}

static void skb_recycler_reset_skb(struct sk_buff *skb)
{
	struct skb_shared_info *shinfo;

	/* TODO: is it okay to only clear these fields of the skb? */
	skb->tstamp = 0;
	skb->fkb_mark = 0;
	skb->pkt_type = 0;
	skb->tc_index = 0;
	skb->skb_iif = 0;
	skb->napi_id = 0;
	skb->sender_cpu = 0;
	skb->mark = 0;
	skb->protocol = 0;
	skb->network_header = 0;
	refcount_set(&skb->users, 1);
	skb->data -= 2;
	skb_reset_tail_pointer(skb);
	skb->mac_header = (typeof(skb->mac_header))~0U;
	skb_reset_transport_header(skb);
	skb->len = 0;

	shinfo = skb_shinfo(skb);
	memset(shinfo, 0, offsetof(struct skb_shared_info, dataref));
	atomic_set(&shinfo->dataref, 1);
}

struct sk_buff *napi_alloc_skb_recycler(struct napi_struct *napi, unsigned int length)
{
	struct sk_buff *skb = NULL;

	/* Caller needs to handle allocation if requested size is too large */
	if (unlikely(length > SKB_RECYCLE_LEN))
		goto miss;

	skb = skb_dequeue(&recycle_list);

#ifdef SKB_RECYCLER_DEBUG_STATS
	total++;
	if (likely(skb))
		hit++;
	else
		miss++;
	if (total % 100000 == 0)
		pr_err("[skb_recycler] total: %d, hit %d, miss %d", total, hit, miss);
#endif /* SKB_RECYCLER_DEBUG_STATS */

	if (likely(skb)) {
		/* Resetting SKB clears mark, so needs to be set again */
		skb_recycler_mark_skb(skb);
		return skb;
	}

	skb = napi_alloc_skb(napi, SKB_RECYCLE_LEN);
	if (skb)
		skb_recycler_mark_skb(skb);

miss:
	return skb;
}
EXPORT_SYMBOL(napi_alloc_skb_recycler);

int skb_recycler_consume(struct sk_buff *skb)
{
	struct skb_shared_info *shinfo;
	int i;

	if (!skb_recycler_can_consume(skb))
		return 0;

	if (skb_queue_len(&recycle_list) > SKB_RECYCLE_MAX_SKBS)
		return 0;

	shinfo = skb_shinfo(skb);
	for (i = 0; i < shinfo->nr_frags; i++)
		__skb_frag_unref(&shinfo->frags[i], true);

	skb_recycler_reset_skb(skb);
	skb_queue_head(&recycle_list, skb);

	return 1;
}
EXPORT_SYMBOL(skb_recycler_consume);

void skb_recycler_init(void)
{
	skb_queue_head_init(&recycle_list);
}
EXPORT_SYMBOL(skb_recycler_init);
