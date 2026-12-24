/*
 * Copyright (C) 2018-2021 Felix Fietkau <nbd@nbd.name>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 as
 * published by the Free Software Foundation.
 */
#include <linux/module.h>
#include <linux/init.h>
#include <linux/netfilter.h>
#include <linux/netfilter/xt_FLOWOFFLOAD.h>
#include <linux/if_vlan.h>
#include <net/ip.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_extend.h>
#include <net/netfilter/nf_conntrack_helper.h>
#include <net/netfilter/nf_flow_table.h>
#include <net/netfilter/nf_flow_table_xfrm.h>

struct xt_flowoffload_hook {
	struct hlist_node list;
	struct nf_hook_ops ops;
	struct net *net;
	bool registered;
	bool used;
};

struct xt_flowoffload_table {
	struct nf_flowtable ft;
	struct hlist_head hooks;
	struct delayed_work work;
};

struct nf_forward_info {
	const struct net_device *indev;
	const struct net_device *outdev;
	const struct net_device *hw_outdev;
	struct id {
		__u16	id;
		__be16	proto;
	} encap[NF_FLOW_TABLE_ENCAP_MAX];
	u8 num_encaps;
	u8 ingress_vlans;
	u8 h_source[ETH_ALEN];
	u8 h_dest[ETH_ALEN];
	enum flow_offload_xmit_type xmit_type;
};

static DEFINE_SPINLOCK(hooks_lock);

struct xt_flowoffload_table flowtable[2];

static unsigned int
xt_flowoffload_net_hook(void *priv, struct sk_buff *skb,
			const struct nf_hook_state *state)
{
	struct vlan_ethhdr *veth;
	__be16 proto;

	switch (skb->protocol) {
	case htons(ETH_P_8021Q):
		veth = (struct vlan_ethhdr *)skb_mac_header(skb);
		proto = veth->h_vlan_encapsulated_proto;
		break;
	case htons(ETH_P_PPP_SES):
		if (!nf_flow_pppoe_proto(skb, &proto))
			return NF_ACCEPT;
		break;
	default:
		proto = skb->protocol;
		break;
	}

	switch (proto) {
	case htons(ETH_P_IP):
		return nf_flow_offload_ip_hook(priv, skb, state);
	case htons(ETH_P_IPV6):
		return nf_flow_offload_ipv6_hook(priv, skb, state);
	}

	return NF_ACCEPT;
}

static int
xt_flowoffload_create_hook(struct xt_flowoffload_table *table,
			   struct net_device *dev)
{
	struct xt_flowoffload_hook *hook;
	struct nf_hook_ops *ops;

	hook = kzalloc(sizeof(*hook), GFP_ATOMIC);
	if (!hook)
		return -ENOMEM;

	ops = &hook->ops;
	ops->pf = NFPROTO_NETDEV;
	ops->hooknum = NF_NETDEV_INGRESS;
	ops->priority = 10;
	ops->priv = &table->ft;
	ops->hook = xt_flowoffload_net_hook;
	ops->dev = dev;

	hlist_add_head(&hook->list, &table->hooks);
	mod_delayed_work(system_power_efficient_wq, &table->work, 0);

	return 0;
}

static struct xt_flowoffload_hook *
flow_offload_lookup_hook(struct xt_flowoffload_table *table,
			 struct net_device *dev)
{
	struct xt_flowoffload_hook *hook;

	hlist_for_each_entry(hook, &table->hooks, list) {
		if (hook->ops.dev == dev)
			return hook;
	}

	return NULL;
}

static void
xt_flowoffload_check_device(struct xt_flowoffload_table *table,
			    struct net_device *dev)
{
	struct xt_flowoffload_hook *hook;

	if (!dev)
		return;

	spin_lock_bh(&hooks_lock);
	hook = flow_offload_lookup_hook(table, dev);
	if (hook)
		hook->used = true;
	else
		xt_flowoffload_create_hook(table, dev);
	spin_unlock_bh(&hooks_lock);
}

static void
xt_flowoffload_register_hooks(struct xt_flowoffload_table *table)
{
	struct xt_flowoffload_hook *hook;

restart:
	hlist_for_each_entry(hook, &table->hooks, list) {
		if (hook->registered)
			continue;

		hook->registered = true;
		hook->net = dev_net(hook->ops.dev);
		spin_unlock_bh(&hooks_lock);
		nf_register_net_hook(hook->net, &hook->ops);
		if (table->ft.flags & NF_FLOWTABLE_HW_OFFLOAD)
			table->ft.type->setup(&table->ft, hook->ops.dev,
					      FLOW_BLOCK_BIND);
		spin_lock_bh(&hooks_lock);
		goto restart;
	}

}

static bool
xt_flowoffload_cleanup_hooks(struct xt_flowoffload_table *table)
{
	struct xt_flowoffload_hook *hook;
	bool active = false;

restart:
	spin_lock_bh(&hooks_lock);
	hlist_for_each_entry(hook, &table->hooks, list) {
		if (hook->used || !hook->registered) {
			active = true;
			continue;
		}

		hlist_del(&hook->list);
		spin_unlock_bh(&hooks_lock);
		if (table->ft.flags & NF_FLOWTABLE_HW_OFFLOAD)
			table->ft.type->setup(&table->ft, hook->ops.dev,
					      FLOW_BLOCK_UNBIND);
		nf_unregister_net_hook(hook->net, &hook->ops);
		kfree(hook);
		goto restart;
	}
	spin_unlock_bh(&hooks_lock);

	return active;
}

static void
xt_flowoffload_check_hook(struct nf_flowtable *flowtable,
			  struct flow_offload *flow, void *data)
{
	struct xt_flowoffload_table *table;
	struct flow_offload_tuple *tuple0 = &flow->tuplehash[0].tuple;
	struct flow_offload_tuple *tuple1 = &flow->tuplehash[1].tuple;
	struct xt_flowoffload_hook *hook;

	table = container_of(flowtable, struct xt_flowoffload_table, ft);

	spin_lock_bh(&hooks_lock);
	hlist_for_each_entry(hook, &table->hooks, list) {
		if (hook->ops.dev->ifindex != tuple0->iifidx &&
		    hook->ops.dev->ifindex != tuple1->iifidx)
			continue;

		hook->used = true;
	}
	spin_unlock_bh(&hooks_lock);
}

static void
xt_flowoffload_hook_work(struct work_struct *work)
{
	struct xt_flowoffload_table *table;
	struct xt_flowoffload_hook *hook;

	table = container_of(work, struct xt_flowoffload_table, work.work);

	spin_lock_bh(&hooks_lock);
	xt_flowoffload_register_hooks(table);
	hlist_for_each_entry(hook, &table->hooks, list)
		hook->used = false;
	spin_unlock_bh(&hooks_lock);

	nf_flow_table_iterate(&table->ft, xt_flowoffload_check_hook,
			      NULL);

	if (!xt_flowoffload_cleanup_hooks(table))
		return;

	queue_delayed_work(system_power_efficient_wq, &table->work, HZ);
}

static inline bool nf_flow_skb_xfrm_check(struct sk_buff *skb,
					  const struct xt_action_param *par)
{
#ifdef CONFIG_XFRM
	struct xt_flowoffload_target_info const *info = par->targinfo;
	if (info->flags & XT_FLOWOFFLOAD_XFRM)
		return true;

	if (skb_sec_path(skb))
		return false;
#endif
	return true;
}

static inline bool nf_flow_dst_xfrm_check(struct dst_entry *dst,
					  const struct xt_action_param *par)
{
#ifdef CONFIG_XFRM
	struct xt_flowoffload_target_info const *info = par->targinfo;

	if (dst->flags & DST_XFRM_QUEUE)
		return false;

	if (!(info->flags & XT_FLOWOFFLOAD_XFRM) && dst->xfrm)
		return false;
#endif
	return true;
}

static bool xt_flowoffload_skip(struct sk_buff *skb,
				const struct xt_action_param *par)
{
	if (!nf_flow_skb_xfrm_check(skb, par))
		return true;

	if (!nf_flow_dst_xfrm_check(skb_dst(skb), par))
		return true;

	if (!nf_flow_xfrm_tuple_can_disect(skb))
		return true;

	if (xt_family(par) == NFPROTO_IPV4) {
		const struct ip_options *opt = &(IPCB(skb)->opt);

		if (unlikely(opt->optlen))
			return true;
	}

	return false;
}

static enum flow_offload_xmit_type nf_xmit_type(struct dst_entry *dst)
{
	if (dst_xfrm(dst))
		return FLOW_OFFLOAD_XMIT_XFRM;

	return FLOW_OFFLOAD_XMIT_NEIGH;
}

static void nf_default_forward_path(struct nf_flow_route *route,
				    struct dst_entry *dst_cache,
				    struct dst_entry *dst_reverse,
				    const struct nf_conn *ct,
				    enum ip_conntrack_dir dir,
				    struct net_device *indev)
{
	route->in.ifindex	= indev->ifindex;
	route->dst		= dst_cache;
	route->dst_reverse	= dst_reverse;
	route->xmit_type	= nf_xmit_type(dst_cache);
	route->out.xmit_dst_ip	= ct->tuplehash[!dir].tuple.src.u3;
}
#ifndef CONFIG_NETFILTER_XT_LEGACY_OFFLOAD_FORWARD_PATH
static bool nf_is_valid_ether_device(const struct net_device *dev)
{
	if (!dev || (dev->flags & IFF_LOOPBACK) || dev->type != ARPHRD_ETHER ||
	    dev->addr_len != ETH_ALEN || !is_valid_ether_addr(dev->dev_addr))
		return false;

	return true;
}

static void nf_dev_path_info(const struct net_device_path_stack *stack,
			     struct nf_forward_info *info,
			     unsigned char *ha)
{
	const struct net_device_path *path;
	int i;

	memcpy(info->h_dest, ha, ETH_ALEN);

	for (i = 0; i < stack->num_paths; i++) {
		path = &stack->path[i];
		switch (path->type) {
		case DEV_PATH_ETHERNET:
		case DEV_PATH_DSA:
		case DEV_PATH_VLAN:
		case DEV_PATH_PPPOE:
			info->indev = path->dev;
			if (is_zero_ether_addr(info->h_source))
				memcpy(info->h_source, path->dev->dev_addr, ETH_ALEN);

			if (path->type == DEV_PATH_ETHERNET)
				break;
			if (path->type == DEV_PATH_DSA) {
				i = stack->num_paths;
				break;
			}

			/* DEV_PATH_VLAN and DEV_PATH_PPPOE */
			if (info->num_encaps >= NF_FLOW_TABLE_ENCAP_MAX) {
				info->indev = NULL;
				break;
			}
			if (!info->outdev)
				info->outdev = path->dev;
			info->encap[info->num_encaps].id = path->encap.id;
			info->encap[info->num_encaps].proto = path->encap.proto;
			info->num_encaps++;
			if (path->type == DEV_PATH_PPPOE)
				memcpy(info->h_dest, path->encap.h_dest, ETH_ALEN);
			break;
		case DEV_PATH_BRIDGE:
			if (is_zero_ether_addr(info->h_source))
				memcpy(info->h_source, path->dev->dev_addr, ETH_ALEN);

			switch (path->bridge.vlan_mode) {
			case DEV_PATH_BR_VLAN_UNTAG_HW:
				info->ingress_vlans |= BIT(info->num_encaps - 1);
				break;
			case DEV_PATH_BR_VLAN_TAG:
				info->encap[info->num_encaps].id = path->bridge.vlan_id;
				info->encap[info->num_encaps].proto = path->bridge.vlan_proto;
				info->num_encaps++;
				break;
			case DEV_PATH_BR_VLAN_UNTAG:
				info->num_encaps--;
				break;
			case DEV_PATH_BR_VLAN_KEEP:
				break;
			}
			break;
		default:
			info->indev = NULL;
			break;
		}
	}
	if (!info->outdev)
		info->outdev = info->indev;

	info->hw_outdev = info->indev;

	if (nf_is_valid_ether_device(info->indev))
		info->xmit_type = FLOW_OFFLOAD_XMIT_DIRECT;
}

static int nf_dev_fill_forward_path(const struct dst_entry *dst_cache,
				     const void *daddr, u8 *ha,
				     struct net_device_path_stack *stack)
{
	struct net_device *dev = dst_cache->dev;
	struct neighbour *n;
	u8 nud_state;

	if (!nf_is_valid_ether_device(dev))
		goto out;

	n = dst_neigh_lookup(dst_cache, daddr);
	if (!n)
		return -EAGAIN;

	read_lock_bh(&n->lock);
	nud_state = n->nud_state;
	ether_addr_copy(ha, n->ha);
	read_unlock_bh(&n->lock);
	neigh_release(n);

	if (!(nud_state & NUD_VALID))
		return -EAGAIN;

out:
	return dev_fill_forward_path(dev, ha, stack);
}

static int nf_dev_forward_path(struct nf_flow_route *route)
{
	const struct dst_entry *dst = route->dst;
	struct net_device_path_stack stack;
	struct nf_forward_info info = {};
	unsigned char ha[ETH_ALEN] = {};
	int ret;
	int i;

	ret = nf_dev_fill_forward_path(dst, &route->out.xmit_dst_ip, ha, &stack);
	if (ret == -EAGAIN)
		return ret;
	if (ret < 0)
		return 0;

	nf_dev_path_info(&stack, &info, ha);
	if (!info.indev)
		return 0;

	for (i = 0; i < info.num_encaps; i++) {
		route->out.encap[i].id = info.encap[i].id;
		route->out.encap[i].proto = info.encap[i].proto;
	}
	route->out.num_encaps = info.num_encaps;
	route->out.ingress_vlans = info.ingress_vlans;

	if (info.xmit_type == FLOW_OFFLOAD_XMIT_DIRECT) {
		memcpy(route->out.h_source, info.h_source, ETH_ALEN);
		memcpy(route->out.h_dest, info.h_dest, ETH_ALEN);
		route->out.ifindex = info.outdev->ifindex;
		route->out.hw_ifindex = info.hw_outdev->ifindex;
		route->xmit_type = info.xmit_type;
	}

	return 0;
}

static int nf_dev_fill_input_path(const struct sk_buff *skb,
				    const struct net_device *dev, u8 *ha,
				    struct net_device_path_stack *stack)
{
	if (!nf_is_valid_ether_device(dev))
		goto out;

	if (skb->dev == NULL || skb->dev->type != ARPHRD_ETHER)
		return -EINVAL;
	if (skb_mac_header(skb) < skb->head)
		return -EINVAL;
	if (skb_mac_header(skb) + ETH_HLEN > skb->data)
		return -EINVAL;

	if (!is_valid_ether_addr(eth_hdr(skb)->h_source))
		return -EINVAL;

	memcpy(ha, eth_hdr(skb)->h_source, ETH_ALEN);

out:
	return dev_fill_forward_path(dev, ha, stack);
}

static int nf_dev_input_path(struct nf_flow_route *route,
				const struct sk_buff *skb,
				struct net_device **indev)
{
	struct net_device_path_stack stack;
	struct nf_forward_info info = {};
	unsigned char ha[ETH_ALEN] = {};
	int ret;
	int i;

	/* If we have SA's on input, don't forward input path,
	   that will be (hopefully) handled by XFRM flows */
	if (nf_flow_xfrm_tuple_has_secpath(&route->in.xfrm_tuple))
		return 0;

	ret = nf_dev_fill_input_path(skb, *indev, ha, &stack);
	if (ret < 0)
		return ret;

	nf_dev_path_info(&stack, &info, ha);
	if (!info.indev)
		return 0;

	*indev = (struct net_device *)info.indev;

	route->in.ifindex = info.indev->ifindex;
	for (i = 0; i < info.num_encaps; i++) {
		route->in.encap[i].id = info.encap[i].id;
		route->in.encap[i].proto = info.encap[i].proto;
	}
	route->in.num_encaps = info.num_encaps;
	route->in.ingress_vlans = info.ingress_vlans;

	return 0;
}
#endif

static void nf_flow_route_release(struct nf_flow_route *route) {
	dst_release(route->dst);
	dst_release(route->dst_reverse);
	nf_flow_xfrm_route_release(&route->out.xfrm_route);
}

static int
xt_flowoffload_route(struct sk_buff *skb, const struct nf_conn *ct,
		     const struct xt_action_param *par,
		     struct nf_flow_route *route, enum ip_conntrack_dir dir,
		     struct net_device **indev)
{
	const struct xt_flowoffload_target_info *info = par->targinfo;
	struct dst_entry *this_dst = skb_dst(skb);
	struct dst_entry *other_dst = NULL;
	struct flowi fl;
#ifndef CONFIG_NETFILTER_XT_LEGACY_OFFLOAD_FORWARD_PATH
	int ret;
#endif

	if (nf_flow_xfrm_tuple_disect(skb, &route->in.xfrm_tuple))
		return -1;

	if (!dst_hold_safe(this_dst))
		return -1;

	if (nf_flow_xfrm_it_harder(skb, ct, dir, &this_dst, xt_family(par),
				   xt_net(par))) {
		dst_release(this_dst);
		return -1;
	}

	// this_dst might've changed, recheck it.
	if (!nf_flow_dst_xfrm_check(this_dst, par)) {
		dst_release(this_dst);
		return -1;
	}

	memset(&fl, 0, sizeof(fl));
	switch (xt_family(par)) {
	case NFPROTO_IPV4:
		fl.u.ip4.daddr = ct->tuplehash[dir].tuple.src.u3.ip;
		fl.u.ip4.flowi4_oif = xt_in(par)->ifindex;
		break;
	case NFPROTO_IPV6:
		fl.u.ip6.saddr = ct->tuplehash[!dir].tuple.dst.u3.in6;
		fl.u.ip6.daddr = ct->tuplehash[dir].tuple.src.u3.in6;
		fl.u.ip6.flowi6_oif = xt_in(par)->ifindex;
		break;
	}

	nf_route(xt_net(par), &other_dst, &fl, false, xt_family(par));

	nf_default_forward_path(route, this_dst, other_dst, ct, dir, *indev);

	if (info->flags & XT_FLOWOFFLOAD_XFRM)
		nf_dev_forward_xfrm(route);

#ifndef CONFIG_NETFILTER_XT_LEGACY_OFFLOAD_FORWARD_PATH
	if (this_dst->lwtstate || (other_dst && other_dst->lwtstate))
		return 0;

	if (route->xmit_type == FLOW_OFFLOAD_XMIT_NEIGH) {
		ret = nf_dev_forward_path(route);
		if (ret)
			goto err_route_free;

		ret = nf_dev_input_path(route, skb, indev);
		if (ret)
			goto err_route_free;
	}
	return 0;

err_route_free:
	nf_flow_route_release(route);
	return ret;
#endif
	return 0;
}

static int nf_ct_flow_check(struct nf_conn *ct, enum ip_conntrack_dir dir)
{
	struct nf_conn_flow *flow_ext;
	struct flow_offload *flow;

	flow_ext = nf_ct_ext_find(ct, NF_CT_EXT_FLOW_OFFLOAD);
	if (!flow_ext)
		return 1;

	flow = rcu_dereference(flow_ext->flow);
	if (!flow)
		return 0;

	if (test_bit(dir? NF_FLOW_TUPLE_REPLY : NF_FLOW_TUPLE_ORIG, &flow->flags))
		return 1;

	return 0;
}

static unsigned int
flowoffload_tg(struct sk_buff *skb, const struct xt_action_param *par)
{
	struct xt_flowoffload_table *table;
	const struct xt_flowoffload_target_info *info = par->targinfo;
	struct tcphdr _tcph, *tcph = NULL;
	enum ip_conntrack_info ctinfo;
	enum ip_conntrack_dir dir;
	struct nf_flow_route route = {};
	struct net_device *indev;
	struct nf_conn *ct;

	if (xt_flowoffload_skip(skb, par))
		return XT_CONTINUE;

	ct = nf_ct_get(skb, &ctinfo);
	if (ct == NULL)
		return XT_CONTINUE;

	switch (ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.protonum) {
	case IPPROTO_TCP:
		if (ct->proto.tcp.state != TCP_CONNTRACK_ESTABLISHED) {
			nf_ct_flow_ext_add(ct);
			return XT_CONTINUE;
		}

		tcph = skb_header_pointer(skb, par->thoff,
					  sizeof(_tcph), &_tcph);
		if (unlikely(!tcph || tcph->fin || tcph->rst))
			return XT_CONTINUE;
		break;
	case IPPROTO_UDP:
		break;
	default:
		return XT_CONTINUE;
	}

	if (nf_ct_ext_exist(ct, NF_CT_EXT_HELPER) ||
	    ct->status & (IPS_SEQ_ADJUST | IPS_NAT_CLASH))
		return XT_CONTINUE;

	if (!nf_ct_is_confirmed(ct)) {
		nf_ct_flow_ext_add(ct);
		return XT_CONTINUE;
	}

	dir = CTINFO2DIR(ctinfo);

	if (nf_ct_flow_check(ct, dir))
		return XT_CONTINUE;

	indev = xt_in(par);
	if (!indev)
		return XT_CONTINUE;

	if (xt_flowoffload_route(skb, ct, par, &route, dir, &indev) < 0)
		return XT_CONTINUE;

	table = &flowtable[!!(info->flags & XT_FLOWOFFLOAD_HW)];

	if (flow_offload_add_route(&table->ft, ct, &route,
				   (enum flow_offload_tuple_dir)dir))
		goto err_route_free;

	xt_flowoffload_check_device(table, indev);

err_route_free:
	nf_flow_route_release(&route);

	return XT_CONTINUE;
}

static int flowoffload_chk(const struct xt_tgchk_param *par)
{
	struct xt_flowoffload_target_info *info = par->targinfo;

	if (info->flags & ~XT_FLOWOFFLOAD_MASK)
		return -EINVAL;

	return 0;
}

static struct xt_target offload_tg_reg __read_mostly = {
	.family		= NFPROTO_UNSPEC,
	.name		= "FLOWOFFLOAD",
	.revision	= 0,
	.targetsize	= sizeof(struct xt_flowoffload_target_info),
	.usersize	= sizeof(struct xt_flowoffload_target_info),
	.checkentry	= flowoffload_chk,
	.target		= flowoffload_tg,
	.me		= THIS_MODULE,
};

#ifdef CONFIG_NF_FLOW_TABLE_XFRM
static int xfrmoffload_fill_tuple(struct sk_buff *skb,
				  const struct xt_action_param *par,
				  struct nf_flow_xfrm *xfrm)
{
	int err;
	__be32 spi, seq;
	struct xfrm_state *x;

	xfrm->tuple.iifidx = xt_in(par)->ifindex;

	switch (xt_family(par)) {
	case NFPROTO_IPV4:
		if (unlikely(IPCB(skb)->opt.optlen))
			return -ENOTSUPP;

		xfrm->tuple.src_v4.s_addr = ip_hdr(skb)->saddr;
		xfrm->tuple.dst_v4.s_addr = ip_hdr(skb)->daddr;

		xfrm->tuple.l3proto = AF_INET;
		xfrm->tuple.l4proto = ip_hdr(skb)->protocol;
		break;
	case NFPROTO_IPV6:
		xfrm->tuple.src_v6 = ipv6_hdr(skb)->saddr;
		xfrm->tuple.dst_v6 = ipv6_hdr(skb)->daddr;

		xfrm->tuple.l3proto = AF_INET6;
		xfrm->tuple.l4proto = ipv6_hdr(skb)->nexthdr;
		break;
	default:
		return -ENOTSUPP;
	}

	switch (xfrm->tuple.l4proto) {
	case IPPROTO_ESP:
		err = xfrm_parse_spi(skb, IPPROTO_ESP, &spi, &seq);
		if (err)
			return -EINVAL;
		xfrm->tuple.spi = spi;
		break;
	default:
		return -ENOTSUPP;
	}

	// TODO: fill `encap` info

	err = nf_flow_xfrm_tuple_disect(skb, &xfrm->tuple.xfrm_tuple);
	if (err)
		return err;

	x = xfrm_state_lookup(dev_net(skb->dev), skb->mark,
			      (xfrm_address_t *)&xfrm->tuple.dst_v4, spi,
			      xfrm->tuple.l4proto, xfrm->tuple.l3proto);
	if (!x)
		return -ENOENT;

	xfrm->x = x;

	return 0;
}

static int xfrmoffload_policy_check(struct sk_buff *skb,
				    struct nf_flow_xfrm *xfrm)
{
	struct sec_path *sp;

	sp = skb_sec_path(skb);
	if (sp && (sp->len || sp->olen) &&
	    !xfrm_policy_check(NULL, XFRM_POLICY_IN, skb, xfrm->tuple.l3proto))
		return -EPERM;

	return 0;
}

static void xfrmoffload_release_tuple(struct nf_flow_xfrm *xfrm)
{
	if (xfrm->x)
		xfrm_state_put(xfrm->x);
}

static unsigned int xfrmoffload_tg(struct sk_buff *skb,
				   const struct xt_action_param *par)
{
	const struct xt_xfrmoffload_target_info *info = par->targinfo;
	struct nf_flow_xfrm xfrm = {};
	struct xt_flowoffload_table *table;
	int err;

	err = xfrmoffload_fill_tuple(skb, par, &xfrm);
	if (err)
		return XT_CONTINUE;

	err = xfrmoffload_policy_check(skb, &xfrm);
	if (err)
		goto release_tuple;

	table = &flowtable[!!(info->flags & XT_XFRMOFFLOAD_HW)];

	err = flow_offload_add_xfrm(&table->ft, &xfrm, dev_net(xt_in(par)));
	if (err)
		goto release_tuple;

	xt_flowoffload_check_device(table, xt_in(par));

release_tuple:
	xfrmoffload_release_tuple(&xfrm);
	return XT_CONTINUE;
}

static int xfrmoffload_chk(const struct xt_tgchk_param *par)
{
	struct xt_xfrmoffload_target_info *info = par->targinfo;

	if (info->flags & ~XT_XFRMOFFLOAD_HW)
		return -EINVAL;

	return 0;
}

static struct xt_target xfrmoffload_tg_reg __read_mostly = {
	.family		= NFPROTO_UNSPEC,
	.name		= "XFRMOFFLOAD",
	.revision	= 0,
	.targetsize	= sizeof(struct xt_xfrmoffload_target_info),
	.usersize	= sizeof(struct xt_xfrmoffload_target_info),
	.checkentry	= xfrmoffload_chk,
	.target		= xfrmoffload_tg,
	.me		= THIS_MODULE,
};

static int xfrmoffload_register_tg(void)
{
	return xt_register_target(&xfrmoffload_tg_reg);
}

static void xfrmoffload_unregister_tg(void)
{
	xt_unregister_target(&xfrmoffload_tg_reg);
}
#else
static int xfrmoffload_register_tg(void)
{
	return 0;
}

static void xfrmoffload_unregister_tg(void)
{
}
#endif /* CONFIG_NF_FLOW_TABLE_XFRM */

static int flow_offload_netdev_event(struct notifier_block *this,
				     unsigned long event, void *ptr)
{
	struct xt_flowoffload_hook *hook0, *hook1;
	struct net_device *dev = netdev_notifier_info_to_dev(ptr);

	if (event != NETDEV_UNREGISTER)
		return NOTIFY_DONE;

	spin_lock_bh(&hooks_lock);
	hook0 = flow_offload_lookup_hook(&flowtable[0], dev);
	if (hook0)
		hlist_del(&hook0->list);

	hook1 = flow_offload_lookup_hook(&flowtable[1], dev);
	if (hook1)
		hlist_del(&hook1->list);
	spin_unlock_bh(&hooks_lock);

	if (hook0) {
		nf_unregister_net_hook(hook0->net, &hook0->ops);
		kfree(hook0);
	}

	if (hook1) {
		nf_unregister_net_hook(hook1->net, &hook1->ops);
		kfree(hook1);
	}

	nf_flow_table_cleanup(dev);

	return NOTIFY_DONE;
}

static struct notifier_block flow_offload_netdev_notifier = {
	.notifier_call	= flow_offload_netdev_event,
};

static int nf_flow_rule_route_inet(struct net *net,
				   struct flow_offload *flow,
				   enum flow_offload_tuple_dir dir,
				   struct nf_flow_rule *flow_rule)
{
	const struct flow_offload_tuple *flow_tuple = &flow->tuplehash[dir].tuple;
	int err;

	switch (flow_tuple->l3proto) {
	case NFPROTO_IPV4:
		err = nf_flow_rule_route_ipv4(net, flow, dir, flow_rule);
		break;
	case NFPROTO_IPV6:
		err = nf_flow_rule_route_ipv6(net, flow, dir, flow_rule);
		break;
	default:
		err = -1;
		break;
	}

	return err;
}

static struct nf_flowtable_type flowtable_inet = {
	.family		= NFPROTO_INET,
	.init		= nf_flow_table_init,
	.setup		= nf_flow_table_offload_setup,
	.action		= nf_flow_rule_route_inet,
	.free		= nf_flow_table_free,
	.hook		= xt_flowoffload_net_hook,
	.owner		= THIS_MODULE,
};

static int init_flowtable(struct xt_flowoffload_table *tbl)
{
	INIT_DELAYED_WORK(&tbl->work, xt_flowoffload_hook_work);
	tbl->ft.type = &flowtable_inet;
	tbl->ft.flags = NF_FLOWTABLE_COUNTER;

	return nf_flow_table_init(&tbl->ft);
}

static int __init xt_flowoffload_tg_init(void)
{
	int ret;

	register_netdevice_notifier(&flow_offload_netdev_notifier);

	ret = init_flowtable(&flowtable[0]);
	if (ret)
		return ret;

	ret = init_flowtable(&flowtable[1]);
	if (ret)
		goto cleanup;

	flowtable[1].ft.flags |= NF_FLOWTABLE_HW_OFFLOAD;

	ret = xt_register_target(&offload_tg_reg);
	if (ret)
		goto cleanup2;

	ret = xfrmoffload_register_tg();
	if (ret)
		goto cleanup3;

	return 0;

cleanup3:
	xfrmoffload_unregister_tg();
cleanup2:
	nf_flow_table_free(&flowtable[1].ft);
cleanup:
	nf_flow_table_free(&flowtable[0].ft);
	return ret;
}

static void __exit xt_flowoffload_tg_exit(void)
{
	xt_unregister_target(&offload_tg_reg);
	xfrmoffload_unregister_tg();
	unregister_netdevice_notifier(&flow_offload_netdev_notifier);
	nf_flow_table_free(&flowtable[0].ft);
	nf_flow_table_free(&flowtable[1].ft);
}

MODULE_LICENSE("GPL");
module_init(xt_flowoffload_tg_init);
module_exit(xt_flowoffload_tg_exit);
