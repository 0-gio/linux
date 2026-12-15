#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#define NOXTRACE

#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

/*----------------------------------------------------------------------------*\
 * default queue len
\*----------------------------------------------------------------------------*/
#define DEFAULT_Q_LEN 40
#define Q_SKB_HEADROOM_MAX 32
#define PRINT_EACH 50

/*----------------------------------------------------------------------------*\
 * Stats
\*----------------------------------------------------------------------------*/
struct nla_q_stats {
	unsigned q_cnt;	/* total number of q, the pool ever had */
	unsigned q_act_cnt;	/* number of q active, decremented by kobj->release */
};
static struct nla_q_stats q_stats = { .q_cnt = 0, .q_act_cnt = 0 };

/*----------------------------------------------------------------------------*\
 * Helper functions
\*----------------------------------------------------------------------------*/
static int is_full(struct nla_q* q)
{
	return skb_queue_len(&q->todo) == q->qlen;
}

static int is_empty(struct nla_q* q)
{
	return skb_queue_len(&q->todo) == 0;
}

static void q_enq(struct nla_q *q, struct sk_buff* skb)
{
	skb_queue_tail(&q->todo, skb);
	q->is_full = is_full(q);
	q->is_empty = is_empty(q);
}

static struct sk_buff* q_deq(struct nla_q *q)
{
	struct sk_buff* skb = NULL;
	if (skb_queue_len(&q->todo) > 0)
		skb = skb_dequeue(&q->todo);
	q->is_full = is_full(q);
	q->is_empty = is_empty(q);

	return skb;
}

static void q_free_done(struct nla_q *q)
{
	struct sk_buff* skb = NULL;
	while ((skb = skb_dequeue(&q->done)) != NULL) {
		nla_kfree_skb(skb, GFP_KERNEL);
	}
}

static void q_free_todo(struct nla_q *q)
{
	struct sk_buff* skb = NULL;
	while ((skb = skb_dequeue(&q->todo)) != NULL) {
		nla_kfree_skb(skb, GFP_KERNEL);
	}
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
static void nla_q_completion(struct sk_buff* skb)
{
	struct nla_session* s = NULL;
	struct nla_pckt_info* npi = NULL;

	if (!skb) {
		print_warn("completion called w/o skb");
		return;
	}

	if (nla_check_skb(skb)) {
		print_info("completion called for invalid skb: %p len %u", skb, skb->len);
		dev_kfree_skb_any(skb);
		return;
	}

	npi = to_nla_pckt_info(skb);
	s = npi->s;
	switch(npi->direction) {
	case NLA_DIRECTION_TX:
		skb_queue_head(&s->txq->done, skb);
		break;
	default:
		dump_stack();
		dev_kfree_skb_any(skb);
	}
}

static int nla_q_skb_put(struct nla_q* q, struct sk_buff* skb, gfp_t flag)
{
	int res = 0;
	struct nla_pckt_info *npi = NULL;

	if (flag == GFP_KERNEL)
		q_free_done(q);

	/* TODO: this code is ugly */
	while(1) {
		q->is_full = is_full(q);
		if (q->is_full && flag != GFP_ATOMIC) {
			print_trace("put process to sleep. q qlen %u, len %u, full %u",
				     q->qlen, skb_queue_len(&q->todo), q->is_full);
			if (wait_event_interruptible(q->wait, !(q->is_full))) {
				print_debug("interrupted!");
				res = -EINTR;
				break;
			}
			continue;
		} else if (q->is_full) {
			print_info("skb lost. Queue full but unable to wait");
			res = -ENFILE;
			goto out;
		}

		q_enq(q, skb);
		npi = to_nla_pckt_info(skb);
		npi->completion = nla_q_completion;

		res = 0;
		break;
	}
out:
	return res;
}

static struct sk_buff* nla_q_skb_get(struct nla_q* q, gfp_t flag)
{
	struct sk_buff* skb = NULL;
	if (!q)
		return NULL;

	if (flag == GFP_KERNEL)
		q_free_done(q);

retry:
	skb = q_deq(q);
	if (!skb) {
		if (++q->emptycnt % PRINT_EACH == 0)
			print_debug("no data: %d times", PRINT_EACH);

		if (flag == GFP_KERNEL) {
			print_info("wait on empty queue");
			if (wait_event_interruptible(q->wait, !(q->is_empty))) {
				print_info("interrupted!");
				goto out;
			}
			goto retry;
		} else {
/* dont printk on irq-level */
#if 0
			print_trace("Queue empty but unable to wait");
#endif
			goto out;
		}
	}
	q->emptycnt = 0;
	q->wakeup(q);

out:
	return skb;
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
static void nla_q_flush(struct nla_q *q)
{
	struct sk_buff* skb = NULL;
	print_debug("flush: %p: todo %u done %u",
		    q, skb_queue_len(&q->todo), skb_queue_len(&q->done));
	q_free_todo(q);
	q_free_done(q);
	q->is_full = is_full(q);
	q->is_empty = is_empty(q);
}

static void nla_q_wakeup(struct nla_q *q)
{
	q->is_full = is_full(q);
	q->is_empty = is_empty(q);

	print_trace("q: %p: is_full %d is_empty %d", q, q->is_full, q->is_empty);
	wake_up(&q->wait);
}

static unsigned nla_q_len(struct nla_q *q)
{
	return skb_queue_len(&q->todo);
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
static void nla_q_release(struct kobject *kobj)
{
	struct nla_q* q = to_nla_q(kobj);
	if (q->flush)
		q->flush(q);
	kfree(q);

	q_stats.q_act_cnt--;
}

static struct kobj_type nla_q_type = {
	.sysfs_ops = NULL,
	.release = nla_q_release,
	.default_attrs = NULL,
};

void nla_q_get(struct nla_q* q)
{
	kobject_get(&q->kobj);
}

void nla_q_put(struct nla_q* q)
{
	kobject_put(&q->kobj);
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
struct nla_q* nla_q_init(unsigned sid)
{
	struct nla_q *q = NULL;
	q = kzalloc(sizeof(*q), GFP_KERNEL);
	if (!q)
		goto error;

	skb_queue_head_init(&q->todo);
	skb_queue_head_init(&q->done);
	init_waitqueue_head(&q->wait);

	q->qlen = DEFAULT_Q_LEN;
	q->is_full = 0;
	q->is_empty = 1;
	q->print_each = PRINT_EACH;

	q->get = nla_q_skb_get;
	q->put = nla_q_skb_put;
	q->flush = nla_q_flush;
	q->wakeup = nla_q_wakeup;
	q->len = nla_q_len;

	print_debug("new q for sid: %u", sid);

	/* kobject  */
	kobject_set_name(&q->kobj, "q:%u", sid);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
    q->kobj.ktype = &nla_q_type;
    kobject_init(&q->kobj);
#else
    kobject_init(&q->kobj, &nla_q_type);
#endif

	q_stats.q_act_cnt++;
	q_stats.q_cnt++;
	return q;
error:
	if (!q)
		kfree(q);
	print_info("unable to create q");
	return NULL;
}

void nla_q_deinit(void)
{
	print_info("queue stats: %u total %u active", q_stats.q_cnt, q_stats.q_act_cnt);
}
