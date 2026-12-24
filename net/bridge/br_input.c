/*
 *	Handle incoming frames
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

#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/netfilter_bridge.h>
#include "br_private.h"
#ifdef CONFIG_TP_IGMP_SNOOPING
#include "br_igmp.h"
#endif

#if defined(CONFIG_LTQ_NETFILTER_PROCFS) && (defined(CONFIG_BRIDGE_NF_EBTABLES) || defined(CONFIG_BRIDGE_NF_EBTABLES_MODULE)) && defined(CONFIG_BRIDGE_NETFILTER)
extern int brnf_filter_pre_routing_enable;
extern int brnf_filter_local_in_enable;
#endif


/* Bridge group multicast address 802.1d (pg 51). */
const u8 br_group_address[ETH_ALEN] = { 0x01, 0x80, 0xc2, 0x00, 0x00, 0x00 };

#ifdef CONFIG_LTQ_HN_MAC_SNOOPING
const u8 hn_special_address[ETH_ALEN] = { 0xac, 0x9a, 0x96, 0xf0, 0x25, 0xb9 };
#endif /* CONFIG_LTQ_HN_MAC_SNOOPING */

static void __ebt_optimized br_pass_frame_up(struct net_bridge *br, struct sk_buff *skb)
{
	struct net_device *indev, *brdev = br->dev;

	brdev->stats.rx_packets++;
	brdev->stats.rx_bytes += skb->len;

	indev = skb->dev;
	skb->dev = brdev;

#if defined(CONFIG_LTQ_NETFILTER_PROCFS) && (defined(CONFIG_BRIDGE_NF_EBTABLES) || defined(CONFIG_BRIDGE_NF_EBTABLES_MODULE)) && defined(CONFIG_BRIDGE_NETFILTER)
       if (!brnf_filter_local_in_enable)
               return netif_receive_skb(skb);
#endif
	NF_HOOK(PF_BRIDGE, NF_BR_LOCAL_IN, skb, indev, NULL,
		netif_receive_skb);
}

/* note: already called with rcu_read_lock (preempt_disabled) */
#ifdef CONFIG_LTQ_BR_OPT
int __bridge br_handle_frame_finish(struct sk_buff *skb)
#else
int __ebt_optimized br_handle_frame_finish(struct sk_buff *skb)
#endif
{
	const unsigned char *dest = eth_hdr(skb)->h_dest;
	struct net_bridge_port *p = rcu_dereference(skb->dev->br_port);
	struct net_bridge *br;
	struct net_bridge_fdb_entry *dst;
	struct sk_buff *skb2;

	if (!p || p->state == BR_STATE_DISABLED)
		goto drop;

	/* insert into forwarding database after filtering to avoid spoofing */
	br = p->br;
	br_fdb_update(br, p, eth_hdr(skb)->h_source);

	if ((p->state == BR_STATE_LEARNING) && skb->protocol != htons(ETH_P_PAE))
		goto drop;

	/* The packet skb2 goes to the local host (NULL to skip). */
	skb2 = NULL;

	if (br->dev->flags & IFF_PROMISC)
		skb2 = skb;

	dst = NULL;

	if (skb->protocol == htons(ETH_P_PAE)) {
		skb2 = skb;
		/* Do not forward 802.1x/EAP frames */
		skb = NULL;
	} else if (is_multicast_ether_addr(dest)) {
		br->dev->stats.multicast++;
		skb2 = skb;
#ifdef CONFIG_TP_IGMP_SNOOPING
		if (br_igmp_mc_forward(br, skb, dest, 1, 1))				
			skb = NULL;
#endif	
#ifdef CONFIG_LTQ_ROUTE_AND_BRIDGE_SIMULTANEOUSLY
	/* To achieve simultaneous bridging and routing we are supposed to do the
	 * following,
	 *
	 * 	1. Add the LAN interface[eth0] under bridge.
	 * 	2. Set a dummy MAC address for the LAN interface[eth0]
	 * 	3. Manually change the MAC address of the bridge to a valid MAC address
	 *
	 * Since the MAC address of the bridge is manually modified, bridge forward
	 * database entry will not be updated, to process frames received with
	 * destination MAC address as bridge's MAC address.
	 *
	 * To handle the above stated situation, Pass the received frame to Layer 3,
	 * if destination MAC address of the received frame is equal to the MAC address
	 * of the bridge.
	 *
	 *  ??
	 *  Why we need different MAC address for bridge and LAN interface ?
	 *		During ARP request-response, if the bridge and LAN interfaces have same
	 * 	MAC address, ARP response is not reaching the bridge. LAN interface (eth0)
	 * 	intercept ARP response from LAN host and forward it to upper layer instead
	 * 	of forwarding it to the bridge [since br0 and eth0 has same MAC address],
	 * 	Leading to incomplete ARP Cache for LAN host(s).
	 *
	 * 																	..Vicky
	 */
	}else if (!compare_ether_addr(eth_hdr(skb)->h_dest, br->dev->dev_addr)){
		br_pass_frame_up(br, skb);
		goto out;
#endif 
#ifdef CONFIG_LTQ_HN_MAC_SNOOPING
	} else if (((dst = __br_fdb_get(br, dest)) && dst->is_local) ||
		memcmp(dest, hn_special_address, ETH_ALEN) == 0) {
#else /* CONFIG_LTQ_HN_MAC_SNOOPING */
	} else if ((dst = __br_fdb_get(br, dest)) && dst->is_local) {
#endif /* !CONFIG_LTQ_HN_MAC_SNOOPING */
		skb2 = skb;
		/* Do not forward the packet since it's local. */
		skb = NULL;
	}

	if (skb2 == skb)
		skb2 = skb_clone(skb, GFP_ATOMIC);

	if (skb2)
		br_pass_frame_up(br, skb2);

	if (skb) {
		if (dst)
			br_forward(dst->dst, skb);
		else
			br_flood_forward(br, skb);
	}

out:
	return 0;
drop:
	kfree_skb(skb);
	goto out;
}

/* note: already called with rcu_read_lock (preempt_disabled) */
static int br_handle_local_finish(struct sk_buff *skb)
{
	struct net_bridge_port *p = rcu_dereference(skb->dev->br_port);

	if (p)
		br_fdb_update(p->br, p, eth_hdr(skb)->h_source);
	return 0;	 /* process further */
}

/* Does address match the link local multicast address.
 * 01:80:c2:00:00:0X
 */
static inline int is_link_local(const unsigned char *dest)
{
	__be16 *a = (__be16 *)dest;
	static const __be16 *b = (const __be16 *)br_group_address;
	static const __be16 m = cpu_to_be16(0xfff0);

	return ((a[0] ^ b[0]) | (a[1] ^ b[1]) | ((a[2] ^ b[2]) & m)) == 0;
}

/*
 * Called via br_handle_frame_hook.
 * Return NULL if skb is handled
 * note: already called with rcu_read_lock (preempt_disabled)
 */

struct sk_buff * __ebt_optimized br_handle_frame(struct net_bridge_port *p, struct sk_buff *skb)
{
	const unsigned char *dest = eth_hdr(skb)->h_dest;
	int (*rhook)(struct sk_buff *skb);

	if (!is_valid_ether_addr(eth_hdr(skb)->h_source))
		goto drop;

	skb = skb_share_check(skb, GFP_ATOMIC);
	if (!skb)
		return NULL;

	if (unlikely(is_link_local(dest))) {
		/* Pause frames shouldn't be passed up by driver anyway */
		if (skb->protocol == htons(ETH_P_PAUSE))
			goto drop;

		/* If STP is turned off, then forward */
		if (p->br->stp_enabled == BR_NO_STP && dest[5] == 0)
			goto forward;

		if (NF_HOOK(PF_BRIDGE, NF_BR_LOCAL_IN, skb, skb->dev,
			    NULL, br_handle_local_finish))
			return NULL;	/* frame consumed by filter */
		else
			return skb;	/* continue processing */
	}

forward:
	switch (p->state) {
	case BR_STATE_FORWARDING:
		rhook = rcu_dereference(br_should_route_hook);
		if (rhook != NULL) {
			if (rhook(skb))
				return skb;
			dest = eth_hdr(skb)->h_dest;
		}
		/* fall through */
	case BR_STATE_LEARNING:
		if (!compare_ether_addr(p->br->dev->dev_addr, dest))
			skb->pkt_type = PACKET_HOST;

#if defined(CONFIG_LTQ_NETFILTER_PROCFS) && (defined(CONFIG_BRIDGE_NF_EBTABLES) || defined(CONFIG_BRIDGE_NF_EBTABLES_MODULE)) && defined(CONFIG_BRIDGE_NETFILTER)
               if (!brnf_filter_pre_routing_enable)
                       br_handle_frame_finish(skb);
	       else
#endif
		NF_HOOK(PF_BRIDGE, NF_BR_PRE_ROUTING, skb, skb->dev, NULL,
			br_handle_frame_finish);
		break;
	default:
drop:
		kfree_skb(skb);
	}
	return NULL;
}
