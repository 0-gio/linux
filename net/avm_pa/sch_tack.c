/*
 * net/sched/sch_tack.c	The turbo ack queue
 *
 *		This program is free software; you can redistribute it and/or
 *		modify it under the terms of the GNU General Public License
 *		as published by the Free Software Foundation; either version
 *		2 of the License, or (at your option) any later version.
 *
 * Authors:	Thomas Martitz <tmartitz@avm.de>
 *		Matthias Scheer <m.scheer@avm.de>
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/errno.h>
#include <linux/skbuff.h>
#include <linux/jhash.h>
#include <net/pkt_sched.h>
#include <net/flow_keys.h>
#include <net/ip.h>
#include <net/tcp.h>

#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#endif

/* Single band ack compression accelerator (turbo ack) */

#define TACK_MAX_HASH 32
#define TACK_HASH_MASK (TACK_MAX_HASH-1)
#define TACK_PERIOD_DEFAULT 1 /* jiffies */
#define TACK_COUNT_DEFAULT 4

static unsigned tack_period = TACK_PERIOD_DEFAULT;
module_param(tack_period, uint, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(tack_period, "max jiffies to elapse before sending an ACK");

static unsigned tack_count = TACK_COUNT_DEFAULT;
module_param(tack_count, uint, S_IRUGO | S_IWUSR);
MODULE_PARM_DESC(tack_count, "max number of subsequent ACKs to compress");

struct tack_priv {
	struct sk_buff *hash_map[TACK_MAX_HASH];
	unsigned long   time_out[TACK_MAX_HASH];
	unsigned long   max_acks[TACK_MAX_HASH];
};

struct tack_skb_cb {
	struct flow_keys keys;
};

static inline struct tack_skb_cb *tack_skb_cb(const struct sk_buff *skb)
{
	qdisc_cb_private_validate(skb, sizeof(struct tack_skb_cb));
	return (struct tack_skb_cb *)qdisc_skb_cb(skb)->data;
}

/*
 *  stripped-down version of __skb_get_rxhash(), inlined here so that
 * we can get access to the flow_keys and avoid the "same hash for both directions"
 * behavior
 **/
static bool make_hash(struct sk_buff *skb, struct flow_keys *keys)
{
	if (!skb_flow_dissect(skb, keys))
		return false;

	skb->rxhash = jhash_3words((__force u32)keys->dst,
			    (__force u32)keys->src,
			    (__force u32)keys->ports, JHASH_INITVAL);

	if (!skb->rxhash)
		skb->rxhash = 1;

	return true;
}

static bool tack_canditate(struct sk_buff *skb)
{
	struct tcphdr *tcph;
	__be32 flags;
	__be32 bad_flags = TCP_FLAG_SYN | TCP_FLAG_URG | TCP_FLAG_RST;
	__be32 mandatory_flags = TCP_FLAG_ACK;
	u8 *opt, *opt_end, *opt_start;

	/* skb_flow_dissect() checks for ip fragementation and transport layer protocol */
	if (tack_skb_cb(skb)->keys.ip_proto != IPPROTO_TCP)
		return false;

	tcph = (struct tcphdr *) (skb->data + tack_skb_cb(skb)->keys.thoff);

	/* mark skb to prevent avm_pa from creating a hardware session for this flow */
#ifdef AVM_PA_MARK_NO_HW
	if (tcp_flag_word(tcph) & TCP_FLAG_ACK)
		avm_pa_mark_no_hw(skb);
#endif

	/* on GRX sch_tack receives data from all classes -> reject skbs with priority != 5 */
	if ((skb->priority & 0xF) != 5)
		return false;

	/* do not pass if any of bad_flags is set, or if any of mandatory flags is unset */
	flags = tcp_flag_word(tcph) ^ mandatory_flags;
	if (flags & (bad_flags | mandatory_flags))
		return false;

	/* do not pass ACK with payload */
	if ((u32)skb->tail - (u32)tcph - (tcph->doff * 4))
		return false;

	/* Process options and deny when we hit unsupported ones */
	opt = opt_start = (u8 *)(tcph + 1);
	opt_end = opt + (tcph->doff * 4) - sizeof(struct tcphdr);
	while (opt < opt_end) {
		switch (*opt) {
		case TCPOPT_EOL:
			opt = opt_end;
			break;
		case TCPOPT_NOP:
			opt += 1;
			continue;
		case TCPOPT_MSS:
		case TCPOPT_WINDOW:
		case TCPOPT_TIMESTAMP:
			BUG_ON(opt[1] <= 0);
			opt += opt[1];
			continue;
		default:
			/* all unhandled ones are unsupported */
			return false;
		}
	}

	return true;
}

static struct sk_buff *merge_tcp_acks(struct sk_buff *skb, struct sk_buff *skb0)
{
	struct tcphdr *tcph, *tcph0;
	unsigned long ack, ack0;

	/* we know here's a tcp header because both skbs passed tack_canditate() */
	tcph = tcp_hdr(skb);
	tcph0 = tcp_hdr(skb0);

	ack = ntohl(tcph->ack_seq);
	ack0 = ntohl(tcph0->ack_seq);

	/* Common case: ack if the more recent skb is larger. Replace the already-queued
	 * skb. Caveat: ack0+1 as a simple, state-less measure to avoid merging the final
	 * hand-shake ACK (which carries a relative ACK number of 1). Use time_* since
	 * they handle wrapping */
	if (time_after(ack, ack0 + 1))
		return skb;
	/* less common case: Received an older ACK, due to reordering */
	else if (time_before(ack, ack0))
		return skb0;

	/* do not accelerate duplicated ACK as they indicate packet loss */
	return NULL;
}

static int tack_enqueue(struct sk_buff *skb, struct Qdisc *sch)
{
	struct tack_priv *priv = qdisc_priv(sch);
	struct tack_skb_cb *cb = tack_skb_cb(skb);
	struct sk_buff *skb0;

	if (!make_hash(skb, &cb->keys))
		goto end;

	skb0 = priv->hash_map[skb->rxhash & TACK_HASH_MASK];
	if (skb0) {
		if (!memcmp(&cb->keys, &tack_skb_cb(skb)->keys, sizeof(struct flow_keys))) {
			/* the session truly matches, check if we can accelerate */
			if (tack_canditate(skb)) {
				struct sk_buff *nskb = merge_tcp_acks(skb, skb0);
				if (!nskb)
					goto end;
				else if (nskb == skb0) {
					/* do not queue, the already queued is re-used */
					kfree_skb(skb);
					/* from the upper qdisc's perspective, we dropped a packet */
					qdisc_tree_decrease_qlen(sch, 1);
					return NET_XMIT_SUCCESS | __NET_XMIT_STOLEN;
				} else {
					/* nskb == skb: Replace skb0 with skb in the queue.
					 * remember that we're called with sch->q.lock taken so
					 * we can freely modify the queue */
					__skb_queue_after(&sch->q, skb0, skb);
					__skb_unlink(skb0, &sch->q);
					kfree_skb(skb0);
					priv->hash_map[skb->rxhash & TACK_HASH_MASK] = skb;
					/* from the upper qdisc's perspective, we dropped a packet */
					qdisc_tree_decrease_qlen(sch, 1);
					return NET_XMIT_SUCCESS;
				}
			} else {
				/* If we encounter an unsuitable ACK forget about any previous canditate
				 * to avoid potential ACK reordering */
				priv->hash_map[skb->rxhash & TACK_HASH_MASK] = NULL;
				priv->time_out[skb->rxhash & TACK_HASH_MASK] = 0;
				priv->max_acks[skb->rxhash & TACK_HASH_MASK] = 0;
			}
		}
		/* FIXME: hash collision is handled poorly, only the first flow is accelerated */
	} else if (tack_canditate(skb)) {
		priv->hash_map[skb->rxhash & TACK_HASH_MASK] = skb;
		priv->time_out[skb->rxhash & TACK_HASH_MASK] = jiffies + tack_period;
		priv->max_acks[skb->rxhash & TACK_HASH_MASK] = tack_count;
	}

end:
	return qdisc_enqueue_tail(skb, sch);
}

static inline struct sk_buff *tack_dequeue(struct Qdisc *sch)
{
	struct sk_buff *skb = qdisc_peek_head(sch);
	struct tack_priv *priv = qdisc_priv(sch);

	if (skb && priv->hash_map[skb->rxhash & TACK_HASH_MASK] == skb) {
		/* skb is ACK in hash map, shall we send it now? */
		if (--priv->max_acks[skb->rxhash & TACK_HASH_MASK] == 0 ||
		time_after_eq(jiffies, priv->time_out[skb->rxhash & TACK_HASH_MASK])) {
			/* time or count elapsed, send */
			priv->hash_map[skb->rxhash & TACK_HASH_MASK] = NULL;
			priv->time_out[skb->rxhash & TACK_HASH_MASK] = 0;
			priv->max_acks[skb->rxhash & TACK_HASH_MASK] = 0;
		} else /* time or count left, keep back */ {
			return NULL;
		}
	}
	return qdisc_dequeue_head(sch);
}

static inline unsigned int tack_drop(struct Qdisc *sch)
{
	struct sk_buff *skb = qdisc_peek_head(sch);
	struct tack_priv *priv = qdisc_priv(sch);

	/* find first skb in list that is not in hash map and can be dropped safely */
	while (skb && priv->hash_map[skb->rxhash & TACK_HASH_MASK] == skb) {
		skb = skb->next;
	}

	if (likely(skb != NULL)) {
		unsigned int len = qdisc_pkt_len(skb);
		__skb_unlink(skb, &sch->q);
		kfree(skb);
		return len;
	}

	return 0;
}

static int tack_init(struct Qdisc *sch, struct nlattr *opt)
{
	struct tack_priv *priv = qdisc_priv(sch);
	unsigned i;
	sch->flags |= TCQ_F_ONETXQUEUE;
	for (i = 0; i < TACK_MAX_HASH; i++) {
		priv->hash_map[i] = NULL;
		priv->time_out[i] = jiffies;
		priv->max_acks[i] = 0;
	}
	return 0;
}

struct Qdisc_ops tack_qdisc_ops __read_mostly = {
	.id		=	"tack",
	.priv_size	=	sizeof(struct tack_priv),
	.enqueue	=	tack_enqueue,
	.dequeue	=	tack_dequeue,
	.peek		=	qdisc_peek_head,
	.drop		=	tack_drop,
	.init		=	tack_init,
	.reset		=	qdisc_reset_queue,
	.change		=	tack_init,
	.owner		=	THIS_MODULE,
};
EXPORT_SYMBOL(tack_qdisc_ops);

static int __init tack_module_init(void)
{
	return register_qdisc(&tack_qdisc_ops);
}
static void __exit tack_module_exit(void)
{
	unregister_qdisc(&tack_qdisc_ops);
}
module_init(tack_module_init)
module_exit(tack_module_exit)
MODULE_LICENSE("GPL");
