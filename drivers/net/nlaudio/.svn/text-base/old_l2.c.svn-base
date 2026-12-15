#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

//#define NOTRACE
#include "old_l3_dect.h"
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

static int nla_l2_tx(struct sk_buff *skb, struct net_device *n1, struct packet_type *pt, struct net_device *n2)
{
	struct nla_pckt_info *npi = NULL;
	struct nla_q *q = NULL;

	if (nla_check_skb(skb))
		return -EFAULT;

	npi = to_nla_pckt_info(skb);
	if (!npi->s || !npi->s->txq) {
		print_info("strange skb seen.");
		return -EBADF;
	}

	q = npi->s->txq;
	if (!q->put) {
		print_info("very strange skb seen.");
		return -EBADF;
	}

	return q->put(q, skb, GFP_KERNEL);
}

int nla_l2_init(void)
{
	struct packet_type *p = NULL;
	print_trace("");

	p = kzalloc(sizeof(*p), GFP_KERNEL);
	if (!p)
		return -ENOMEM;

	p->func = nla_l2_tx;
	p->type = NLA_PROTOTYPE_L2;

	nla_add_pack(p, NLA_DIRECTION_TX);
	return 0;
}
