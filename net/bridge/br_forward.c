/*
 *	Forwarding decision
 *	Linux ethernet bridge
 *
 *	Authors:
 *	Lennert Buytenhek		<buytenh@gnu.org>
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU General Public License
 *	as published by the Free Software Foundation; either version
 *	2 of the License, or (at your option) any later version.
 */

/**
 * Some part of this file is modified by Ikanos Communications. 
 *
 * Copyright (C) 2013-2014 Ikanos Communications.
 */ 

#include <linux/err.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/kconfig.h>
#include <linux/netdevice.h>
#include <linux/netpoll.h>
#include <linux/skbuff.h>
#include <linux/if_vlan.h>
#include <linux/netfilter_bridge.h>
#include "br_private.h"
#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#include <net/addrconf.h>
#endif

static int deliver_clone(const struct net_bridge_port *prev,
			 struct sk_buff *skb,
			 void (*__packet_hook)(const struct net_bridge_port *p,
					       struct sk_buff *skb));

/* Don't forward packets to originating port or forwarding disabled */
static inline int should_deliver(const struct net_bridge_port *p,
				 const struct sk_buff *skb)
{
#ifdef CONFIG_MACH_FUSIV
	if (skb->dev == p->dev || p->state != BR_STATE_FORWARDING)
		return 0;
	if (skb->dev && p->dev) {
		if ((strncmp(skb->dev->name, "nas", 3) == 0) &&
			(strncmp(p->dev->name, "nas", 3) == 0)) {
			return 0;
		}
	}
	return 1;
#endif
	return ((p->flags & BR_HAIRPIN_MODE) || skb->dev != p->dev) &&
		br_allowed_egress(p->br, nbp_get_vlan_info(p), skb) &&
		p->state == BR_STATE_FORWARDING;
}

#ifdef CONFIG_AVM_BRIDGE_MULTICAST_TO_UNICAST
static inline int br_forward_as_unicast(struct sk_buff *skb)
{
	struct net_bridge_port            *port = br_port_get_rcu(skb->dev);
	struct net_bridge_port_group      *pg = BR_INPUT_SKB_CB(skb)->pg;
	struct net_bridge_group_recipient *p;
	u16                                vid = 0;

	/* Nothing to do? */
	if (likely((port->flags & BR_MULTICAST_TO_UNICAST) == 0) || !pg)
		return 0;

	/* Should be BUG_ON() but I don't dare reboots now */
	if (WARN(pg->port != port, "Ports do not match for group %s vs %s\n",
			 pg->port->dev->name, port->dev->name)) {
		return 0;
	}

	/* Explicit MDB entries added by user space do not have snooped
	 * recipients, proceed as multicast. Likewise if there are too many recipients */
	if (pg->num_recipients == 0 || pg->num_recipients > port->multicast_to_unicast_threshold)
		return 0;

	br_vlan_get_tag(skb, &vid);

	list_for_each_entry_rcu(p, &pg->recipients, list) {
		struct net_bridge_fdb_entry *fdb = p->recipient;
		struct sk_buff *ucast_skb;
		struct ethhdr  *ucast_eth;

		/* Re-use the original skb if possible */
		if (list_is_last(&p->list, &pg->recipients))
			ucast_skb = skb;
		else
			ucast_skb = skb_copy (skb, GFP_ATOMIC);

		/* if out of memory, proceed as multicast for remaining ports */
		if (!ucast_skb)
			return 0;

		ucast_eth = eth_hdr(ucast_skb);
		memcpy(ucast_eth->h_dest, &fdb->addr.addr, ETH_ALEN);
		dev_queue_xmit(ucast_skb);
	}

	return 1;
}

static inline int is_udp(struct sk_buff *skb)
{
	/*
	 * only change UDP pakets to unicast
	 *   2014-12-12, calle
	 */
	switch (skb->protocol) {
		case htons(ETH_P_IP):
			return ip_hdr(skb)->protocol == IPPROTO_UDP;
#if defined(CONFIG_IPV6) || defined(CONFIG_IPV6_MODULE)
		case htons(ETH_P_IPV6):
			return ipv6_hdr(skb)->nexthdr == IPPROTO_UDP;
#endif
		default:
			return 0;
	}
}

static inline int should_convert_to_unicast(struct sk_buff *skb, const u8 *dest)
{
	return is_multicast_ether_addr(dest) && !is_broadcast_ether_addr(dest) && is_udp(skb);
}

#else
static inline int br_forward_as_unicast(struct sk_buff *skb)
{
	return 0;
}
static inline int should_convert_to_unicast(struct sk_buff *skb, const u8 *dest)
{
	return 0;
}
#endif

int br_dev_queue_push_xmit(struct sk_buff *skb)
{
	/* ip_fragment doesn't copy the MAC header */
	if (nf_bridge_maybe_copy_header(skb) ||
	    !is_skb_forwardable(skb->dev, skb)) {
		kfree_skb(skb);
	} else {
		/* dest points to ethhdr->h_dest */
		u8 *dest = skb_push(skb, ETH_HLEN);
		br_drop_fake_rtable(skb);
		if (!should_convert_to_unicast(skb, dest) || !br_forward_as_unicast(skb))
			dev_queue_xmit(skb);
	}

	return 0;
}

int br_forward_finish(struct sk_buff *skb)
{
	return NF_HOOK(NFPROTO_BRIDGE, NF_BR_POST_ROUTING, skb, NULL, skb->dev,
		       br_dev_queue_push_xmit);

}

static void __br_deliver(const struct net_bridge_port *to, struct sk_buff *skb)
{
	skb = br_handle_vlan(to->br, nbp_get_vlan_info(to), skb);
	if (!skb)
		return;

	skb->dev = to->dev;

	if (unlikely(netpoll_tx_running(to->br->dev))) {
		if (!is_skb_forwardable(skb->dev, skb))
			kfree_skb(skb);
		else {
			skb_push(skb, ETH_HLEN);
			br_netpoll_send_skb(to, skb);
		}
		return;
	}

	NF_HOOK(NFPROTO_BRIDGE, NF_BR_LOCAL_OUT, skb, NULL, skb->dev,
		br_forward_finish);
}

static void __br_forward(const struct net_bridge_port *to, struct sk_buff *skb)
{
	struct net_device *indev;

	if (skb_warn_if_lro(skb)) {
		kfree_skb(skb);
		return;
	}

	skb = br_handle_vlan(to->br, nbp_get_vlan_info(to), skb);
	if (!skb)
		return;

	indev = skb->dev;
	skb->dev = to->dev;
	skb_forward_csum(skb);

	NF_HOOK(NFPROTO_BRIDGE, NF_BR_FORWARD, skb, indev, skb->dev,
		br_forward_finish);
}

/* called with rcu_read_lock */
void br_deliver(const struct net_bridge_port *to, struct sk_buff *skb)
{
	if (to && should_deliver(to, skb)) {
		__br_deliver(to, skb);
		return;
	}

	kfree_skb(skb);
}

/* called with rcu_read_lock */
void br_forward(const struct net_bridge_port *to, struct sk_buff *skb, struct sk_buff *skb0)
{
	if (should_deliver(to, skb)) {
		if (skb0)
			deliver_clone(to, skb, __br_forward);
		else
			__br_forward(to, skb);
		return;
	}

	if (!skb0)
		kfree_skb(skb);
}

static int deliver_clone(const struct net_bridge_port *prev,
			 struct sk_buff *skb,
			 void (*__packet_hook)(const struct net_bridge_port *p,
					       struct sk_buff *skb))
{
	struct net_device *dev = BR_INPUT_SKB_CB(skb)->brdev;

	skb = skb_clone(skb, GFP_ATOMIC);
	if (!skb) {
		dev->stats.tx_dropped++;
		return -ENOMEM;
	}

	__packet_hook(prev, skb);
	return 0;
}

static struct net_bridge_port *maybe_deliver(
	struct net_bridge_port *prev, struct net_bridge_port *p,
	struct sk_buff *skb,
	void (*__packet_hook)(const struct net_bridge_port *p,
			      struct sk_buff *skb))
{
	int err;

	if (!should_deliver(p, skb))
		return prev;

	if (!prev)
		goto out;

	err = deliver_clone(prev, skb, __packet_hook);
	if (err)
		return ERR_PTR(err);

out:
	return p;
}

/* called under bridge lock */
static void br_flood(struct net_bridge *br, struct sk_buff *skb,
		     struct sk_buff *skb0,
		     void (*__packet_hook)(const struct net_bridge_port *p,
					   struct sk_buff *skb),
		     bool unicast)
{
	struct net_bridge_port *p;
	struct net_bridge_port *prev;

	prev = NULL;

	list_for_each_entry_rcu(p, &br->port_list, list) {
		/* Do not flood unicast traffic to ports that turn it off */
		if (unicast && !(p->flags & BR_FLOOD))
			continue;
		prev = maybe_deliver(prev, p, skb, __packet_hook);
		if (IS_ERR(prev))
			goto out;
	}

	if (!prev)
		goto out;

	if (skb0)
		deliver_clone(prev, skb, __packet_hook);
	else
		__packet_hook(prev, skb);
	return;

out:
	if (!skb0)
		kfree_skb(skb);
}


/* called with rcu_read_lock */
void br_flood_deliver(struct net_bridge *br, struct sk_buff *skb, bool unicast)
{
#ifdef CONFIG_AVM_PA
	/* FIXME: Try to accelerate */
	avm_pa_do_not_accelerate(skb);
#endif
	br_flood(br, skb, NULL, __br_deliver, unicast);
}

/* called under bridge lock */
void br_flood_forward(struct net_bridge *br, struct sk_buff *skb,
		      struct sk_buff *skb2, bool unicast)
{
#ifdef CONFIG_AVM_PA
	/* FIXME: Try to accelerate */
	avm_pa_do_not_accelerate(skb);
#endif
	br_flood(br, skb, skb2, __br_forward, unicast);
}

#ifdef CONFIG_BRIDGE_IGMP_SNOOPING
/* called with rcu_read_lock */
static void br_multicast_flood(struct net_bridge_mdb_entry *mdst,
			       struct sk_buff *skb, struct sk_buff *skb0,
			       void (*__packet_hook)(
					const struct net_bridge_port *p,
					struct sk_buff *skb))
{
	struct net_device *dev = BR_INPUT_SKB_CB(skb)->brdev;
	struct net_bridge *br = netdev_priv(dev);
	struct net_bridge_port *prev = NULL;
	struct net_bridge_port_group *p;
	struct hlist_node *rp;
	
#ifdef CONFIG_AVM_PA
	int acceleration_possible = 0;
	/* Fix: JZ-16314: Only avm_pa-sessions for none-local multicast packets possible */
	if (mdst) {
		switch (skb->protocol) {
			case htons(ETH_P_IP):
#define NETORDER_IS_LOCAL_MCAST(i)    (((i) & htonl(0xFFFFFF00)) == htonl(0xE0000000)) /* 224.0.0.0/8 */
#define NETORDER_IS_INETCTL_MCAST(i)  (((i) & htonl(0xFFFFFF00)) == htonl(0xE0000100)) /* 224.0.1.0/24 */
#define NETORDER_IS_UPNP_MCAST(i)     (((i) & htonl(0xFFFF0000)) == htonl(0xEFFF0000)) /* 239.255.0.0/16 */
				if (!NETORDER_IS_LOCAL_MCAST(mdst->addr.u.ip4) && 
				    !NETORDER_IS_INETCTL_MCAST(mdst->addr.u.ip4) &&
				    !NETORDER_IS_UPNP_MCAST(mdst->addr.u.ip4)) {
					acceleration_possible = 1;
				}
				break;
#if defined(CONFIG_IPV6) || defined(CONFIG_IPV6_MODULE)
			case htons(ETH_P_IPV6):
#if 0 /* TODO: Check IPv6-Multicast */
				if (IPV6_ADDR_MC_SCOPE(&mdst->addr.u.ip6) > IPV6_ADDR_SCOPE_SITELOCAL)
					acceleration_possible = 1;
#endif
				break;
#endif
		}
	}
	if (acceleration_possible == 0)
		avm_pa_do_not_accelerate(skb);
#endif /* CONFIG_AVM_PA */

	rp = rcu_dereference(hlist_first_rcu(&br->router_list));
	p = mdst ? rcu_dereference(mdst->ports) : NULL;
	BR_INPUT_SKB_CB(skb)->pg = NULL;
	while (p || rp) {
		struct net_bridge_port *port, *lport, *rport;

		lport = p ? p->port : NULL;
		rport = rp ? hlist_entry(rp, struct net_bridge_port, rlist) :
			     NULL;

		port = (unsigned long)lport > (unsigned long)rport ?
		       lport : rport;

		prev = maybe_deliver(prev, port, skb, __packet_hook);
		if (IS_ERR(prev))
			goto out;

		/* store port_group which is needed by br_forward_as_unicast() to avoid
		 * costly lookup in hot path. BR_INPUT_SKB_CB(skb)->pg must correspond to the
		 * prev port, because the skb will be delivered to that one next. Therefore a)
		 * assign BR_INPUT_SKB_CB(skb)->pg before p is updated and b) only change it when
		 * maybe_deliver() was not a no-op */
		if (prev == lport)
			BR_INPUT_SKB_CB(skb)->pg = p;
		else if (prev == rport)
			BR_INPUT_SKB_CB(skb)->pg = NULL;
		/* else: prev == (old) prev; i.e. should_deliver() was no-op and port was skipped */

		if ((unsigned long)lport >= (unsigned long)port)
			p = rcu_dereference(p->next);
		if ((unsigned long)rport >= (unsigned long)port)
			rp = rcu_dereference(hlist_next_rcu(rp));
	}

	if (!prev)
		goto out;

	if (skb0)
		deliver_clone(prev, skb, __packet_hook);
	else
		__packet_hook(prev, skb);
	return;

out:
	if (!skb0)
		kfree_skb(skb);
}

/* called with rcu_read_lock */
void br_multicast_deliver(struct net_bridge_mdb_entry *mdst,
			  struct sk_buff *skb)
{
	br_multicast_flood(mdst, skb, NULL, __br_deliver);
}

/* called with rcu_read_lock */
void br_multicast_forward(struct net_bridge_mdb_entry *mdst,
			  struct sk_buff *skb, struct sk_buff *skb2)
{
	br_multicast_flood(mdst, skb, skb2, __br_forward);
}
#endif

#if IS_ENABLED(CONFIG_FUSIV_KERNEL_IGMP_SNOOP)
EXPORT_SYMBOL(br_flood_forward);
EXPORT_SYMBOL(br_forward_finish);
#endif
#if IS_ENABLED(CONFIG_MCAST_AP_SUPPORT)
EXPORT_SYMBOL(br_forward);
#endif

