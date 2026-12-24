// SPDX-License-Identifier: GPL-2.0-only
/*
 *  ebt_ip
 *
 *	Authors:
 *	Bart De Schuymer <bdschuym@pandora.be>
 *
 *  April, 2002
 *
 *  Changes:
 *    added ip-sport and ip-dport
 *    Innominate Security Technologies AG <mhopf@innominate.com>
 *    September, 2002
 */
#include <linux/ip.h>
#include <net/ip.h>
#include <linux/in.h>
#include <linux/module.h>
#include <linux/netfilter/x_tables.h>
#include <linux/netfilter_bridge/ebtables.h>
#include <linux/netfilter_bridge/ebt_ip.h>

union pkthdr {
	struct {
		__be16 src;
		__be16 dst;
	} tcpudphdr;
	struct {
		u8 type;
		u8 code;
	} icmphdr;
	struct {
		u8 type;
	} igmphdr;
};
#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
static inline __be16 vlan_proto(const struct sk_buff *skb)
{
	return vlan_eth_hdr(skb)->h_vlan_encapsulated_proto;
}
static inline __be16 pppoe_proto(const struct sk_buff *skb)
{
	return *((__be16 *)(skb_mac_header(skb) + ETH_HLEN +
			    sizeof(struct pppoe_hdr)));
}
#endif

static bool
ebt_ip_mt(const struct sk_buff *skb, struct xt_action_param *par)
{
	const struct ebt_ip_info *info = par->matchinfo;
	const struct iphdr *ih;
	struct iphdr _iph;
	const union pkthdr *pptr;
	union pkthdr _pkthdr;

#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
	if (skb->protocol == htons(ETH_P_IP))
		ih = skb_header_pointer(skb, 0, sizeof(_iph), &_iph);
	else if ((skb->protocol == htons(ETH_P_8021Q)) && (vlan_proto(skb) == htons(ETH_P_IP)))
		ih = (struct iphdr *)(skb_mac_header(skb) + VLAN_ETH_HLEN);
	else if ((skb->protocol == htons(ETH_P_PPP_SES)) && (pppoe_proto(skb) == htons(0x0021)))
		ih = (struct iphdr *)(skb_mac_header(skb) + ETH_HLEN + PPPOE_SES_HLEN);
	else
		ih = skb_header_pointer(skb, 0, sizeof(_iph), &_iph);
#else
	ih = skb_header_pointer(skb, 0, sizeof(_iph), &_iph);
#endif
	if (ih == NULL)
		return false;
#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
	if (info->bitmask & EBT_IP_IPP) {
		if (NF_INVF(info, EBT_IP_IPP, (ih->tos & 0xe0) < info->ipp[0] || (ih->tos & 0xe0) > info->ipp[1]))
			return false;
	}
	if (info->bitmask & EBT_IP_DSCP) {
		if (NF_INVF(info, EBT_IP_DSCP, (ih->tos & 0xfc) < info->dscp[0] || (ih->tos & 0xfc) > info->dscp[1]))
			return false;
	}
#if IS_ENABLED(CONFIG_TCSUPPORT_CT_JOYME4)
	if (info->bitmask & EBT_IP_TOS &&
	    NF_INVF(info, EBT_IP_TOS, info->tos != ih->tos))
#else
	if (info->bitmask & EBT_IP_TOS &&
	    NF_INVF(info, EBT_IP_TOS, (info->tos & 0x1e) != (ih->tos & 0x1e)))
#endif
#else
	if (info->bitmask & EBT_IP_TOS &&
	    NF_INVF(info, EBT_IP_TOS, info->tos != ih->tos))
#endif
		return false;
#if IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
	if ((info->bitmask & EBT_IP_SOURCE) &&
	    NF_INVF(info, EBT_IP_SOURCE,
		    (ih->saddr & info->smsk) != info->saddr))
		return false;
	if ((info->bitmask & EBT_IP_DEST) &&
	    NF_INVF(info, EBT_IP_DEST,
		    (ih->daddr & info->dmsk) != info->daddr))
		return false;
#else
	if ((info->bitmask & EBT_IP_SOURCE) &&
	    NF_INVF(info, EBT_IP_SOURCE,
		    (ntohl(ih->saddr & info->smsk[0]) < ntohl(info->saddr[0])) ||
			    (ntohl(ih->saddr & info->smsk[0]) > ntohl(info->saddr[1]))))
		return false;
	if ((info->bitmask & EBT_IP_DEST) &&
	    NF_INVF(info, EBT_IP_DEST,
		    (ntohl(ih->daddr & info->dmsk[0]) < ntohl(info->daddr[0])) ||
			    (ntohl(ih->daddr & info->dmsk[0]) > ntohl(info->daddr[1]))))
		return false;

#endif
	if (info->bitmask & EBT_IP_PROTO) {
#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
		if (NF_INVF(info, EBT_IP_PROTO, (info->protocol[0] != ih->protocol) && (info->protocol[1] != ih->protocol)))
#else
		if (NF_INVF(info, EBT_IP_PROTO, info->protocol != ih->protocol))
#endif
			return false;
		if (!(info->bitmask &
		      (EBT_IP_DPORT | EBT_IP_SPORT
#if IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
		       | EBT_IP_ICMP | EBT_IP_IGMP
#endif
		       )))
			return true;
		if (ntohs(ih->frag_off) & IP_OFFSET)
			return false;

		/* min icmp/igmp headersize is 4, so sizeof(_pkthdr) is ok. */
#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
		if (skb->protocol == htons(ETH_P_IP))
			pptr = (union pkthdr *)skb_header_pointer(skb, ih->ihl * 4, sizeof(_pkthdr), &_pkthdr);
		else if ((skb->protocol == htons(ETH_P_8021Q)) && (vlan_proto(skb) == htons(ETH_P_IP)))
			pptr = (union pkthdr *)(skb_mac_header(skb) + VLAN_ETH_HLEN + ih->ihl * 4);
		else if ((skb->protocol == htons(ETH_P_PPP_SES)) && (pppoe_proto(skb) == htons(0x0021)))
			pptr = (union pkthdr *)(skb_mac_header(skb) + ETH_HLEN + PPPOE_SES_HLEN + ih->ihl * 4);
		else
			pptr = (union pkthdr *)skb_header_pointer(skb, ih->ihl * 4, sizeof(_pkthdr), &_pkthdr);
#else
		pptr = skb_header_pointer(skb, ih->ihl*4,
					  sizeof(_pkthdr), &_pkthdr);
#endif
		if (pptr == NULL)
			return false;
		if (info->bitmask & EBT_IP_DPORT) {
			u32 dst = ntohs(pptr->tcpudphdr.dst);
			if (NF_INVF(info, EBT_IP_DPORT,
				    dst < info->dport[0] ||
				    dst > info->dport[1]))
				return false;
		}
		if (info->bitmask & EBT_IP_SPORT) {
			u32 src = ntohs(pptr->tcpudphdr.src);
			if (NF_INVF(info, EBT_IP_SPORT,
				    src < info->sport[0] ||
				    src > info->sport[1]))
				return false;
		}
#if IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
		if ((info->bitmask & EBT_IP_ICMP) &&
		    NF_INVF(info, EBT_IP_ICMP,
			    pptr->icmphdr.type < info->icmp_type[0] ||
			    pptr->icmphdr.type > info->icmp_type[1] ||
			    pptr->icmphdr.code < info->icmp_code[0] ||
			    pptr->icmphdr.code > info->icmp_code[1]))
			return false;
		if ((info->bitmask & EBT_IP_IGMP) &&
		    NF_INVF(info, EBT_IP_IGMP,
			    pptr->igmphdr.type < info->igmp_type[0] ||
			    pptr->igmphdr.type > info->igmp_type[1]))
			return false;
#endif
	}
	return true;
}

static int ebt_ip_mt_check(const struct xt_mtchk_param *par)
{
	const struct ebt_ip_info *info = par->matchinfo;
	const struct ebt_entry *e = par->entryinfo;

	if (e->ethproto != htons(ETH_P_IP) ||
	   e->invflags & EBT_IPROTO)
		return -EINVAL;
	if (info->bitmask & ~EBT_IP_MASK || info->invflags & ~EBT_IP_MASK)
		return -EINVAL;
	if (info->bitmask & (EBT_IP_DPORT | EBT_IP_SPORT)) {
		if (info->invflags & EBT_IP_PROTO)
			return -EINVAL;
#if !IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
		if (info->protocol[0] != IPPROTO_TCP && info->protocol[1] != IPPROTO_TCP &&
		    info->protocol[0] != IPPROTO_UDP && info->protocol[1] != IPPROTO_UDP &&
		    info->protocol[0] != IPPROTO_UDPLITE && info->protocol[1] != IPPROTO_UDPLITE &&
		    info->protocol[0] != IPPROTO_SCTP && info->protocol[1] != IPPROTO_SCTP &&
		    info->protocol[0] != IPPROTO_DCCP && info->protocol[1] != IPPROTO_DCCP)
#else
		if (info->protocol != IPPROTO_TCP &&
		    info->protocol != IPPROTO_UDP &&
		    info->protocol != IPPROTO_UDPLITE &&
		    info->protocol != IPPROTO_SCTP &&
		    info->protocol != IPPROTO_DCCP)
#endif
			return -EINVAL;
	}
	if (info->bitmask & EBT_IP_DPORT && info->dport[0] > info->dport[1])
		return -EINVAL;
	if (info->bitmask & EBT_IP_SPORT && info->sport[0] > info->sport[1])
		return -EINVAL;
#if IS_ENABLED(CONFIG_TCSUPPORT_ORN_EBTABLES)
	if (info->bitmask & EBT_IP_ICMP) {
		if ((info->invflags & EBT_IP_PROTO) ||
		    info->protocol != IPPROTO_ICMP)
			return -EINVAL;
		if (info->icmp_type[0] > info->icmp_type[1] ||
		    info->icmp_code[0] > info->icmp_code[1])
			return -EINVAL;
	}
	if (info->bitmask & EBT_IP_IGMP) {
		if ((info->invflags & EBT_IP_PROTO) ||
		    info->protocol != IPPROTO_IGMP)
			return -EINVAL;
		if (info->igmp_type[0] > info->igmp_type[1])
			return -EINVAL;
	}
#endif
	return 0;
}

static struct xt_match ebt_ip_mt_reg __read_mostly = {
	.name		= "ip",
	.revision	= 0,
	.family		= NFPROTO_BRIDGE,
	.match		= ebt_ip_mt,
	.checkentry	= ebt_ip_mt_check,
	.matchsize	= sizeof(struct ebt_ip_info),
	.me		= THIS_MODULE,
};

static int __init ebt_ip_init(void)
{
	return xt_register_match(&ebt_ip_mt_reg);
}

static void __exit ebt_ip_fini(void)
{
	xt_unregister_match(&ebt_ip_mt_reg);
}

module_init(ebt_ip_init);
module_exit(ebt_ip_fini);
MODULE_DESCRIPTION("Ebtables: IPv4 protocol packet match");
MODULE_LICENSE("GPL");
