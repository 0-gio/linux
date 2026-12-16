#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

static const unsigned frag_len = 80;

static int nla_l4_tx(struct sk_buff *skb, struct net_device *n1, struct packet_type *pt, struct net_device *n2)
{
	int rc = 0;
	unsigned total_len = 0;
	unsigned frag_cnt = 1;

	if (nla_check_skb(skb))
		return -EFAULT;

	skb->protocol = NLA_PROTOTYPE_L2;
	total_len = skb->len;

	while (skb->len > frag_len) {
		struct sk_buff* clone = NULL;

		clone = nla_clone_skb(skb, GFP_KERNEL);
		if (!clone) {
			print_warn("unable to clone skb: %p", skb);
			return -ENOMEM;
		}

		skb_trim(clone, frag_len);
		skb_pull(skb, frag_len);

		frag_cnt++;
		rc = nla_pckt_tx(clone);
		if (rc) {
			if (rc != -EINTR)
				print_warn("unable to tx clone: %d", rc);
			nla_kfree_skb(clone, GFP_KERNEL);
			return rc;
		}
	}

	print_trace("fragmented %u bytes in %u parts: last %u", total_len, frag_cnt, skb->len);
	return nla_pckt_tx(skb);
}

int nla_l4_init(void)
{
	struct packet_type *p = NULL;

	p = kzalloc(sizeof(*p), GFP_KERNEL);
	if (!p)
		return -ENOMEM;

	p->func = nla_l4_tx;
	p->type = NLA_PROTOTYPE_L4;

	nla_add_pack(p, NLA_DIRECTION_TX);
	return 0;

}
