// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/version.h>
#include <linux/netfilter.h>
#include <linux/init.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/inet.h>
#include <linux/netfilter_bridge.h>
#include <linux/netfilter_arp.h>
#include <linux/netfilter_ipv6.h>
#include <linux/ipv6.h>
#include <ecnt_hook/ecnt_hook_nf.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define nf_register_hook_net(x) nf_register_net_hook(&init_net, x)
#define nf_unregister_hook(x) nf_unregister_net_hook(&init_net, x)

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
unsigned int ipv4_pre_routing_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *));
unsigned int ipv4_local_in_hook_fn(unsigned int hooknum,
				   struct sk_buff *skb,
				   const struct net_device *in,
				   const struct net_device *out,
				   int (*okfn)(struct sk_buff *));

unsigned int ipv4_forward_hook_fn(unsigned int hooknum,
				  struct sk_buff *skb,
				  const struct net_device *in,
				  const struct net_device *out,
				  int (*okfn)(struct sk_buff *));

unsigned int ipv4_local_out_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *));

unsigned int ipv4_post_routing_hook_fn(unsigned int hooknum,
				       struct sk_buff *skb,
				       const struct net_device *in,
				       const struct net_device *out,
				       int (*okfn)(struct sk_buff *));

unsigned int ipv6_pre_routing_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *));

unsigned int ipv6_local_in_hook_fn(unsigned int hooknum,
				   struct sk_buff *skb,
				   const struct net_device *in,
				   const struct net_device *out,
				   int (*okfn)(struct sk_buff *));

unsigned int ipv6_forward_hook_fn(unsigned int hooknum,
				  struct sk_buff *skb,
				  const struct net_device *in,
				  const struct net_device *out,
				  int (*okfn)(struct sk_buff *));

unsigned int ipv6_local_out_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *));

unsigned int ipv6_post_routing_hook_fn(unsigned int hooknum,
				       struct sk_buff *skb,
				       const struct net_device *in,
				       const struct net_device *out,
				       int (*okfn)(struct sk_buff *));

unsigned int arp_in_hook_fn(unsigned int hooknum,
			    struct sk_buff *skb,
			    const struct net_device *in,
			    const struct net_device *out,
			    int (*okfn)(struct sk_buff *));
unsigned int arp_forward_hook_fn(unsigned int hooknum,
				 struct sk_buff *skb,
				 const struct net_device *in,
				 const struct net_device *out,
				 int (*okfn)(struct sk_buff *));

unsigned int arp_out_hook_fn(unsigned int hooknum,
			     struct sk_buff *skb,
			     const struct net_device *in,
			     const struct net_device *out,
			     int (*okfn)(struct sk_buff *));

unsigned int bridge_pre_routing_hook_fn(unsigned int hooknum,
					struct sk_buff *skb,
					const struct net_device *in,
					const struct net_device *out,
					int (*okfn)(struct sk_buff *));

unsigned int bridge_local_in_hook_fn(unsigned int hooknum,
				     struct sk_buff *skb,
				     const struct net_device *in,
				     const struct net_device *out,
				     int (*okfn)(struct sk_buff *));

unsigned int bridge_forward_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *));

unsigned int bridge_local_out_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *));
unsigned int bridge_post_routing_hook_fn(unsigned int hooknum,
					 struct sk_buff *skb,
					 const struct net_device *in,
					 const struct net_device *out,
					 int (*okfn)(struct sk_buff *));

/************************************************************************
 *                  P U B L I C   D A T A
 *************************************************************************
 */

/************************************************************************
 *                  P R I V A T E   D A T A
 *************************************************************************
 */
struct nf_hook_ops ipv4_pre_routing_hook_op = {
	.hook = ipv4_pre_routing_hook_fn,
	.pf = NFPROTO_IPV4,
	.hooknum = NF_INET_PRE_ROUTING,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops ipv4_local_in_hook_op = {
	.hook = ipv4_local_in_hook_fn,
	.pf = NFPROTO_IPV4,
	.hooknum = NF_INET_LOCAL_IN,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops ipv4_forward_hook_op = {
	.hook = ipv4_forward_hook_fn,
	.pf = NFPROTO_IPV4,
	.hooknum = NF_INET_FORWARD,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops ipv4_local_out_hook_op = {
	.hook = ipv4_local_out_hook_fn,
	.pf = NFPROTO_IPV4,
	.hooknum = NF_INET_LOCAL_OUT,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops ipv4_post_routing_hook_op = {
	.hook = ipv4_post_routing_hook_fn,
	.pf = NFPROTO_IPV4,
	.hooknum = NF_INET_POST_ROUTING,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops ipv6_pre_routing_hook_op = {
	.hook = ipv6_pre_routing_hook_fn,
	.pf = NFPROTO_IPV6,
	.hooknum = NF_INET_PRE_ROUTING,
	.priority = NF_IP6_PRI_FIRST,
};

struct nf_hook_ops ipv6_local_in_hook_op = {
	.hook = ipv6_local_in_hook_fn,
	.pf = NFPROTO_IPV6,
	.hooknum = NF_INET_LOCAL_IN,
	.priority = NF_IP6_PRI_FIRST,
};

struct nf_hook_ops ipv6_forward_hook_op = {
	.hook = ipv6_forward_hook_fn,
	.pf = NFPROTO_IPV6,
	.hooknum = NF_INET_FORWARD,
	.priority = NF_IP6_PRI_FIRST,
};

struct nf_hook_ops ipv6_local_out_hook_op = {
	.hook = ipv6_local_out_hook_fn,
	.pf = NFPROTO_IPV6,
	.hooknum = NF_INET_LOCAL_OUT,
	.priority = NF_IP6_PRI_FIRST,
};

struct nf_hook_ops ipv6_post_routing_hook_op = {
	.hook = ipv6_post_routing_hook_fn,
	.pf = NFPROTO_IPV6,
	.hooknum = NF_INET_POST_ROUTING,
	.priority = NF_IP6_PRI_FIRST,
};

struct nf_hook_ops arp_in_hook_op = {
	.hook = arp_in_hook_fn,
	.pf = NFPROTO_ARP,
	.hooknum = NF_ARP_IN,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops arp_forward_hook_op = {
	.hook = arp_forward_hook_fn,
	.pf = NFPROTO_ARP,
	.hooknum = NF_ARP_FORWARD,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops arp_out_hook_op = {
	.hook = arp_out_hook_fn,
	.pf = NFPROTO_ARP,
	.hooknum = NF_ARP_OUT,
	.priority = NF_IP_PRI_FIRST,
};

struct nf_hook_ops bridge_pre_routing_hook_op = {
	.hook = bridge_pre_routing_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_PRE_ROUTING,
	.priority = NF_BR_PRI_FIRST,
};

struct nf_hook_ops bridge_local_in_hook_op = {
	.hook = bridge_local_in_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_LOCAL_IN,
	.priority = NF_BR_PRI_FIRST,
};

struct nf_hook_ops bridge_forward_hook_op = {
	.hook = bridge_forward_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_FORWARD,
	.priority = NF_BR_PRI_FIRST,
};

struct nf_hook_ops bridge_local_out_hook_op = {
	.hook = bridge_local_out_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_LOCAL_OUT,
	.priority = NF_BR_PRI_FIRST,
};

struct nf_hook_ops bridge_post_routing_hook_op = {
	.hook = bridge_post_routing_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_POST_ROUTING,
	.priority = NF_BR_PRI_FIRST,
};

/************************************************************************
 *                  F U N C T I O N   D E F I N I T I O N S
 *************************************************************************
 */
/*****************************************************************************
//function :
//		ECNT_NF_HOOK
//description :
//		called by nf_hook_ops hook functions
//input :
//		unsigned int maintype, unsigned int subtype,struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
int ECNT_NF_HOOK(unsigned int maintype, unsigned int subtype, struct sk_buff *skb, const struct net_device *in,
		 const struct net_device *out)
{
	int ret;
	struct nf_data_s nf_data;

	nf_data.skb = skb;
	nf_data.in = in;
	nf_data.out = out;

	ret = __ECNT_HOOK(maintype, subtype, (struct ecnt_data *)&nf_data);
	switch (ret) {
	case ECNT_RETURN_DROP:
		return NF_DROP;
	case ECNT_CONTINUE:
	case ECNT_HOOK_ERROR:
		return NF_ACCEPT;
	case ECNT_RETURN:
		return NF_STOP;
	}
	return ret;
}

/*****************************************************************************
//function :
//		ipv4_pre_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv4_pre_routing_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV4, ECNT_NF_IP4_PRE_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv4_local_in_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv4_local_in_hook_fn(unsigned int hooknum,
				   struct sk_buff *skb,
				   const struct net_device *in,
				   const struct net_device *out,
				   int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV4, ECNT_NF_IP4_LOCAL_IN, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv4_forward_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv4_forward_hook_fn(unsigned int hooknum,
				  struct sk_buff *skb,
				  const struct net_device *in,
				  const struct net_device *out,
				  int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV4, ECNT_NF_IP4_FORWARD, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv4_local_out_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv4_local_out_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV4, ECNT_NF_IP4_LOCAL_OUT, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv4_post_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv4_post_routing_hook_fn(unsigned int hooknum,
				       struct sk_buff *skb,
				       const struct net_device *in,
				       const struct net_device *out,
				       int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV4, ECNT_NF_IP4_POST_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv6_pre_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv6_pre_routing_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV6, ECNT_NF_IP6_PRE_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv6_local_in_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv6_local_in_hook_fn(unsigned int hooknum,
				   struct sk_buff *skb,
				   const struct net_device *in,
				   const struct net_device *out,
				   int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV6, ECNT_NF_IP6_LOCAL_IN, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv6_forward_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv6_forward_hook_fn(unsigned int hooknum,
				  struct sk_buff *skb,
				  const struct net_device *in,
				  const struct net_device *out,
				  int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV6, ECNT_NF_IP6_FORWARD, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv6_local_out_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv6_local_out_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV6, ECNT_NF_IP6_LOCAL_OUT, skb, in, out);
}

/*****************************************************************************
//function :
//		ipv6_post_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int ipv6_post_routing_hook_fn(unsigned int hooknum,
				       struct sk_buff *skb,
				       const struct net_device *in,
				       const struct net_device *out,
				       int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_IPV6, ECNT_NF_IP6_POST_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		arp_in_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int arp_in_hook_fn(unsigned int hooknum,
			    struct sk_buff *skb,
			    const struct net_device *in,
			    const struct net_device *out,
			    int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_ARP, ECNT_NF_ARP_IN, skb, in, out);
}

/*****************************************************************************
//function :
//		arp_forward_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int arp_forward_hook_fn(unsigned int hooknum,
				 struct sk_buff *skb,
				 const struct net_device *in,
				 const struct net_device *out,
				 int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_ARP, ECNT_NF_ARP_FORWARD, skb, in, out);
}

/*****************************************************************************
//function :
//		arp_out_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int arp_out_hook_fn(unsigned int hooknum,
			     struct sk_buff *skb,
			     const struct net_device *in,
			     const struct net_device *out,
			     int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_ARP, ECNT_NF_ARP_OUT, skb, in, out);
}

/*****************************************************************************
//function :
//		bridge_pre_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int bridge_pre_routing_hook_fn(unsigned int hooknum,
					struct sk_buff *skb,
					const struct net_device *in,
					const struct net_device *out,
					int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_BR, ECNT_NF_BR_PRE_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		bridge_local_in_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int bridge_local_in_hook_fn(unsigned int hooknum,
				     struct sk_buff *skb,
				     const struct net_device *in,
				     const struct net_device *out,
				     int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_BR, ECNT_NF_BR_LOCAL_IN, skb, in, out);
}

/*****************************************************************************
//function :
//		bridge_forward_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int bridge_forward_hook_fn(unsigned int hooknum,
				    struct sk_buff *skb,
				    const struct net_device *in,
				    const struct net_device *out,
				    int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_BR, ECNT_NF_BR_FORWARD, skb, in, out);
}

/*****************************************************************************
//function :
//		bridge_local_out_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int bridge_local_out_hook_fn(unsigned int hooknum,
				      struct sk_buff *skb,
				      const struct net_device *in,
				      const struct net_device *out,
				      int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_BR, ECNT_NF_BR_LOCAL_OUT, skb, in, out);
}

/*****************************************************************************
//function :
//		bridge_post_routing_hook_fn
//description :
//		nf_hook_ops hook function
//input :
//		unsigned int hooknum, struct sk_buff *skb,
//		const struct net_device *in, const struct net_device *out, int(*okfn)(struct sk_buff *)
//return :
//		NF_DROP
//		NF_ACCEPT
//		NF_STOP
******************************************************************************/
unsigned int bridge_post_routing_hook_fn(unsigned int hooknum,
					 struct sk_buff *skb,
					 const struct net_device *in,
					 const struct net_device *out,
					 int (*okfn)(struct sk_buff *))
{
	return ECNT_NF_HOOK(ECNT_NF_BR, ECNT_NF_BR_POST_ROUTING, skb, in, out);
}

/*****************************************************************************
//function :
//		nf_register_ipv4_hook
//description :
//		register IPv4 nf_hook_ops
//input :
//		void
//return :
//		-1:fail
//		0: success
******************************************************************************/
int nf_register_ipv4_hook(void)
{
	if (nf_register_hook_net(&ipv4_pre_routing_hook_op)) {
		printk("nf_register_hook() ipv4_pre_routing failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv4_local_in_hook_op)) {
		printk("nf_register_hook() ipv4_local_in_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv4_forward_hook_op)) {
		printk("nf_register_hook() ipv4_forward_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv4_local_out_hook_op)) {
		printk("nf_register_hook() ipv4_local_out_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv4_post_routing_hook_op)) {
		printk("nf_register_hook() ipv4_post_routing_hook_op failed\n");
		return -1;
	}
	return 0;
}

/*****************************************************************************
//function :
//		nf_register_ipv6_hook
//description :
//		register IPv6 nf_hook_ops
//input :
//		void
//return :
//		-1:fail
//		0: success
******************************************************************************/
int nf_register_ipv6_hook(void)
{
	if (nf_register_hook_net(&ipv6_pre_routing_hook_op)) {
		printk("nf_register_hook() ipv6_pre_routing failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv6_local_in_hook_op)) {
		printk("nf_register_hook() ipv6_local_in_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv6_forward_hook_op)) {
		printk("nf_register_hook() ipv6_forward_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv6_local_out_hook_op)) {
		printk("nf_register_hook() ipv6_local_out_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&ipv6_post_routing_hook_op)) {
		printk("nf_register_hook() ipv6_post_routing_hook_op failed\n");
		return -1;
	}

	return 0;
}

/*****************************************************************************
//function :
//		nf_register_bridge_hook
//description :
//		register Bridge nf_hook_ops
//input :
//		void
//return :
//		-1:fail
//		0: success
******************************************************************************/
int nf_register_bridge_hook(void)
{
	if (nf_register_hook_net(&bridge_pre_routing_hook_op)) {
		printk("nf_register_hook() bridge_pre_routing_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&bridge_local_in_hook_op)) {
		printk("nf_register_hook() bridge_local_in_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&bridge_forward_hook_op)) {
		printk("nf_register_hook() bridge_forward_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&bridge_local_out_hook_op)) {
		printk("nf_register_hook() bridge_local_out_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&bridge_post_routing_hook_op)) {
		printk("nf_register_hook() bridge_post_routing_hook_op failed\n");
		return -1;
	}

	return 0;
}

/*****************************************************************************
//function :
//		nf_register_arp_hook
//description :
//		register ARP nf_hook_ops
//input :
//		void
//return :
//		-1:fail
//		0: success
******************************************************************************/
int nf_register_arp_hook(void)
{
	if (nf_register_hook_net(&arp_in_hook_op)) {
		printk("nf_register_hook() arp_in_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&arp_forward_hook_op)) {
		printk("nf_register_hook() arp_forward_hook_op failed\n");
		return -1;
	}
	if (nf_register_hook_net(&arp_out_hook_op)) {
		printk("nf_register_hook() arp_out_hook_op failed\n");
		return -1;
	}
	return 0;
}

#ifndef AIROHA_BSP
#include "ecnt_hook_nf_sdk.c"
#endif /*AIROHA_BSP*/
