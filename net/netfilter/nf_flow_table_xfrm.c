// SPDX-License-Identifier: GPL-2.0-only
#include <net/netfilter/nf_flow_table.h>
#include <net/netfilter/nf_flow_table_xfrm.h>

static void nf_flow_xfrm4_decode_session(struct sk_buff *skb, struct flowi *fl,
					 const struct nf_conn *ct,
					 enum ip_conntrack_dir dir,
					 struct dst_entry *orig_dst)
{
	struct flowi4 *fl4 = &fl->u.ip4;

	memset(fl4, 0, sizeof(struct flowi4));
	fl4->flowi4_mark = skb->mark;
	fl4->flowi4_oif = orig_dst->dev ? orig_dst->dev->ifindex : 0;
	fl4->flowi4_proto = ct->tuplehash[dir].tuple.dst.protonum;

	fl4->saddr = ct->tuplehash[!dir].tuple.dst.u3.ip;
	fl4->daddr = ct->tuplehash[!dir].tuple.src.u3.ip;

	switch (ct->tuplehash[dir].tuple.dst.protonum) {
	case IPPROTO_TCP:
	case IPPROTO_UDP:
		fl4->fl4_sport = ct->tuplehash[!dir].tuple.dst.u.all;
		fl4->fl4_dport = ct->tuplehash[!dir].tuple.src.u.all;
		break;
	default:
		BUG();
	}
}

static void nf_flow_xfrm6_decode_session(struct sk_buff *skb, struct flowi *fl,
					 const struct nf_conn *ct,
					 enum ip_conntrack_dir dir,
					 struct dst_entry *orig_dst)
{
	struct flowi6 *fl6 = &fl->u.ip6;

	memset(fl6, 0, sizeof(struct flowi6));
	fl6->flowi6_mark = skb->mark;
	fl6->flowi6_oif = orig_dst->dev ? orig_dst->dev->ifindex : 0;
	fl6->flowi6_proto = ct->tuplehash[dir].tuple.dst.protonum;

	fl6->saddr = ct->tuplehash[!dir].tuple.dst.u3.in6;
	fl6->daddr = ct->tuplehash[!dir].tuple.src.u3.in6;

	switch (ct->tuplehash[dir].tuple.dst.protonum) {
	case IPPROTO_TCP:
	case IPPROTO_UDP:
		fl6->fl6_sport = ct->tuplehash[!dir].tuple.dst.u.all;
		fl6->fl6_dport = ct->tuplehash[!dir].tuple.src.u.all;
		break;
	default:
		BUG();
	}
}

int nf_flow_xfrm_it_harder(struct sk_buff *skb, const struct nf_conn *ct,
			   enum ip_conntrack_dir dir,
			   struct dst_entry **dst_orig, u8 family,
			   struct net *net)
{
	struct flowi fl;
	bool need_ip_nat, need_port_nat;
	struct dst_entry *dst = *dst_orig;
	struct dst_entry *ndst;

	switch (family) {
	case NFPROTO_IPV4:
		nf_flow_xfrm4_decode_session(skb, &fl, ct, dir, dst);
		need_ip_nat = ct->tuplehash[dir].tuple.src.u3.ip !=
				      ct->tuplehash[!dir].tuple.dst.u3.ip ||
			      ct->tuplehash[dir].tuple.dst.u3.ip !=
				      ct->tuplehash[!dir].tuple.src.u3.ip;
		break;
	case NFPROTO_IPV6:
		nf_flow_xfrm6_decode_session(skb, &fl, ct, dir, dst);
		need_ip_nat =
			!nf_inet_addr_cmp(&ct->tuplehash[dir].tuple.src.u3,
					  &ct->tuplehash[!dir].tuple.dst.u3) ||
			!nf_inet_addr_cmp(&ct->tuplehash[dir].tuple.dst.u3,
					  &ct->tuplehash[!dir].tuple.src.u3);
		break;
	}

	need_port_nat = ct->tuplehash[dir].tuple.src.u.all !=
				ct->tuplehash[!dir].tuple.dst.u.all ||
			ct->tuplehash[dir].tuple.dst.u.all !=
				ct->tuplehash[!dir].tuple.src.u.all;

	if (!need_ip_nat && !need_port_nat)
		return 0;

	if (dst->xfrm)
		dst = ((struct xfrm_dst *)dst)->route;

	dst_hold(dst);

	ndst = xfrm_lookup(net, dst, &fl, NULL, 0);
	if (IS_ERR(dst))
		return PTR_ERR(dst);

	dst_release(*dst_orig);
	*dst_orig = ndst;
	return 0;
}
EXPORT_SYMBOL_GPL(nf_flow_xfrm_it_harder);
