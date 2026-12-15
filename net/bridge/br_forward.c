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

#include <linux/err.h>
#include <linux/slab.h>
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/netpoll.h>
#include <linux/skbuff.h>
#include <linux/if_vlan.h>
#include <linux/netfilter_bridge.h>
// { Appended by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13
#include <linux/ip.h>
#include <linux/in.h>
#include <linux/udp.h>
// } Appended by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13
#include "br_private.h"

static int deliver_clone(const struct net_bridge_port *prev,
			 struct sk_buff *skb,
			 void (*__packet_hook)(const struct net_bridge_port *p,
					       struct sk_buff *skb));

#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
#include <linux/if_ether.h>

int br_check_rule(const struct net_bridge_port *to, struct sk_buff *skb, int rule, int timing)
{
	struct ethhdr *eth = eth_hdr(skb);
	/* check pppoe packet */
	if (rule & BRCTL_RULE_FORWARD_PPPOE) {
		if (eth->h_proto == htons(ETH_P_PPP_DISC)
		    || eth->h_proto == htons(ETH_P_PPP_SES)) {
			if (timing == BR_PATH_THROW_TIMING_RX) {
				/* broadcast neet make clone */
				if (eth->h_dest[0] & 0x01)
					return PATH_THROW_NEED_CLONE;

				/* this packet is mine. */
				if (memcmp(eth->h_dest, to->dev->dev_addr, 6) == 0)
					return PATH_THROW_DONT_FORWARD; 
			}
			return PATH_THROW_FORWARD;
		}
	}

	/* IPv6 ether type */
	if (rule & BRCTL_RULE_FORWARD_IPV6) {
		if (eth->h_proto == htons(0x86DD))
			return PATH_THROW_FORWARD;
	}

	return PATH_THROW_DONT_FORWARD; // don't forward
}
#endif

/* Don't forward packets to originating port or forwarding diasabled */
static inline int should_deliver(const struct net_bridge_port *p,
				 const struct sk_buff *skb)
{
	return (((p->flags & BR_HAIRPIN_MODE) || skb->dev != p->dev) &&
		p->state == BR_STATE_FORWARDING);
}

static inline unsigned packet_length(const struct sk_buff *skb)
{
	return skb->len - (skb->protocol == htons(ETH_P_8021Q) ? VLAN_HLEN : 0);
}

int br_dev_queue_push_xmit(struct sk_buff *skb)
{
	/* drop mtu oversized packets except gso */
	if (packet_length(skb) > skb->dev->mtu && !skb_is_gso(skb))
		kfree_skb(skb);
	else {
		/* ip_fragment doesn't copy the MAC header */
		if (nf_bridge_maybe_copy_header(skb))
			kfree_skb(skb);
		else {
			skb_push(skb, ETH_HLEN);
			dev_queue_xmit(skb);
		}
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
#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
	if ((to->rule & BRCTL_RULE_FORWARD_MASK) != BRCTL_RULE_FORWARD_ALL) {
		if (br_check_rule(to, skb, to->rule, BR_PATH_THROW_TIMING_TX) == PATH_THROW_DONT_FORWARD) {
			kfree_skb(skb);
			return;
		}
	}
#endif
	skb->dev = to->dev;

	if (unlikely(netpoll_tx_running(to->dev))) {
		if (packet_length(skb) > skb->dev->mtu && !skb_is_gso(skb))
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

// { Added by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13
#ifdef CONFIG_BUFFALO
static int br_checkMac( const unsigned char * ap_mac, const struct MacList * a_listTop ){

	int iCnt;
	int iRet = 0;
	struct MacList * crtMacList = a_listTop;

/*
	int j;
	for( j=0; j<ETH_ALEN ; j++ ){
		printk( "%02x ", ap_mac[j] );
	}
	printk("\n");
*/

	while( crtMacList != NULL ){
		if( 0 == memcmp( ap_mac, crtMacList->MacAddr, ETH_ALEN ) ){
			// printk("Matched\n");
			iRet = 1;
		}
		crtMacList = crtMacList->next;
	}
	return iRet;
}
#endif // CONFIG_BUFFALO
// } Added by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13

static void __br_forward(const struct net_bridge_port *to, struct sk_buff *skb)
{
	struct net_device *indev;
//	struct net_bridge_port *from = skb->dev->br_port; // Appended by shatakeyama @ NTT-DATA-ITEC (2007/06/25)
	struct net_bridge_port *from = br_port_get(skb->dev); // Appended by shatakeyama @ NTT-DATA-ITEC (2012/09/04)

	if (skb_warn_if_lro(skb)) {
		kfree_skb(skb);
		return;
	}
#ifdef CONFIG_BUFFALO
	if((to->separete == 1 || from->separete == 1 ) && (to->rule & BRCTL_RULE_FORWARD_MASK) == 0 && (from->rule & BRCTL_RULE_FORWARD_MASK) == 0) {

//		struct udphdr   *udphead = skb->h.uh;
//		struct iphdr    *iphead  = skb->nh.iph;
		struct udphdr   *udphead = udp_hdr(skb);
		struct iphdr    *iphead  = ip_hdr(skb);
		
		// printk("#-0x%x",skb->protocol);
		if( skb->protocol == htons(ETH_P_IP) &&  iphead->protocol == IPPROTO_UDP ){

//			udphead = skb->nh.raw + sizeof(struct iphdr);
			udphead = (struct udphdr *)((unsigned char *)ip_hdr(skb) + sizeof(struct iphdr));
        }

		if( to->chkExtend & BRCTL_PORTSEP_MAC
		    && ( br_checkMac(eth_hdr(skb)->h_dest, to->allowMacList)
		         || br_checkMac(eth_hdr(skb)->h_source, to->allowMacList)
			) ){ // MAC-Check(To)
		} else if( from->chkExtend & BRCTL_PORTSEP_MAC
		           && (br_checkMac(eth_hdr(skb)->h_dest, from->allowMacList)
		               || br_checkMac(eth_hdr(skb)->h_source, from->allowMacList)
			) ){ // MAC-Check(From)
		} else if( (to->chkExtend & BRCTL_PORTSEP_ARP || from->chkExtend & BRCTL_PORTSEP_ARP)
			    && skb->protocol == htons(ETH_P_ARP) ){     // Arp-Check
		} else if( (to->chkExtend & BRCTL_PORTSEP_DHCP || from->chkExtend & BRCTL_PORTSEP_DHCP )
			    && iphead->protocol == IPPROTO_UDP
			    && ( (udphead->source == htons(0x0043) && udphead->dest == htons(0x0044))
                || (udphead->source == htons(0x0044) && udphead->dest == htons(0x0043)) )
				// 0x0043=67 / 0x0044=68
			 ){ // DHCP
		} else if( (to->chkExtend & BRCTL_PORTSEP_PPPOE || from->chkExtend & BRCTL_PORTSEP_PPPOE)
			       && ( skb->protocol == htons(ETH_P_PPP_DISC)
			           || skb->protocol == htons(ETH_P_PPP_SES)
		    ) ){ // PPPOE-Check
		} else if( (to->chkExtend & BRCTL_PORTSEP_IPV6 || from->chkExtend & BRCTL_PORTSEP_IPV6)
			    && skb->protocol == htons(ETH_P_IPV6) ){     // IPV6-Check
		} else {
			// don't forward
			kfree_skb(skb);
			return;
		}
	}
#endif

#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
	if ((to->rule & BRCTL_RULE_FORWARD_MASK) != BRCTL_RULE_FORWARD_ALL) {
		if (br_check_rule(to, skb, to->rule, BR_PATH_THROW_TIMING_TX) == PATH_THROW_DONT_FORWARD) {
			kfree_skb(skb);
			return;
		}
	}
#endif

	indev = skb->dev;
	skb->dev = to->dev;
	skb_forward_csum(skb);

	NF_HOOK(NFPROTO_BRIDGE, NF_BR_FORWARD, skb, indev, skb->dev,
		br_forward_finish);
}

/* called with rcu_read_lock */
void br_deliver(const struct net_bridge_port *to, struct sk_buff *skb)
{
	if (should_deliver(to, skb)) {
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
					   struct sk_buff *skb))
{
	struct net_bridge_port *p;
	struct net_bridge_port *prev;

	prev = NULL;

	list_for_each_entry_rcu(p, &br->port_list, list) {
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
void br_flood_deliver(struct net_bridge *br, struct sk_buff *skb)
{
#ifdef CONFIG_BUFFALO /* for mcastsnoop */
	if (br_flood_hook) {
		br_flood_hook(br, skb, 0, __br_deliver);
		return;
	}
#endif
	br_flood(br, skb, NULL, __br_deliver);
}

/* called under bridge lock */
void br_flood_forward(struct net_bridge *br, struct sk_buff *skb,
		      struct sk_buff *skb2)
{
#ifdef CONFIG_BUFFALO /* for mcastsnoop */
	if (br_flood_hook) {
		// if skb2 not equal NULL, skb DON'T free! need clone buffer.
		br_flood_hook(br, skb, (skb2 != NULL), __br_forward);
		return;
	}
#endif
	br_flood(br, skb, skb2, __br_forward);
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

	rp = rcu_dereference(br->router_list.first);
	p = mdst ? rcu_dereference(mdst->ports) : NULL;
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

		if ((unsigned long)lport >= (unsigned long)port)
			p = rcu_dereference(p->next);
		if ((unsigned long)rport >= (unsigned long)port)
			rp = rcu_dereference(rp->next);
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
