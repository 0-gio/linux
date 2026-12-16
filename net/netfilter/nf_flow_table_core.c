// SPDX-License-Identifier: GPL-2.0-only
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/rhashtable.h>
#include <linux/netdevice.h>
#include <net/ip.h>
#include <net/ip6_route.h>
#include <net/netfilter/nf_flow_table.h>
#include <net/netfilter/nf_flow_table_xfrm.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_core.h>
#include <net/netfilter/nf_conntrack_l4proto.h>
#include <net/netfilter/nf_conntrack_tuple.h>

static DEFINE_MUTEX(flowtable_lock);
static LIST_HEAD(flowtables);

static void
flow_offload_fill_dir(struct flow_offload *flow,
		      enum flow_offload_tuple_dir dir)
{
	struct flow_offload_tuple *ft = &flow->tuplehash[dir].tuple;
	struct nf_conntrack_tuple *ctt = &flow->ct->tuplehash[dir].tuple;

	ft->dir = dir;

	switch (ctt->src.l3num) {
	case NFPROTO_IPV4:
		ft->src_v4 = ctt->src.u3.in;
		ft->dst_v4 = ctt->dst.u3.in;
		break;
	case NFPROTO_IPV6:
		ft->src_v6 = ctt->src.u3.in6;
		ft->dst_v6 = ctt->dst.u3.in6;
		break;
	}

	ft->l3proto = ctt->src.l3num;
	ft->l4proto = ctt->dst.protonum;

	switch (ctt->dst.protonum) {
	case IPPROTO_TCP:
	case IPPROTO_UDP:
		ft->src_port = ctt->src.u.tcp.port;
		ft->dst_port = ctt->dst.u.tcp.port;
		break;
	}
}

static struct flow_offload *_flow_offload_alloc(void)
{
	struct flow_offload *flow;

	flow = kzalloc(sizeof(*flow), GFP_ATOMIC);
	if (!flow)
		return NULL;

	spin_lock_init(&flow->lock);

	return flow;
}

struct flow_offload *flow_offload_alloc(struct nf_conn *ct)
{
	struct flow_offload *flow;

	if (unlikely(nf_ct_is_dying(ct)))
		return NULL;

	flow = _flow_offload_alloc();
	if (!flow)
		return NULL;

	refcount_inc(&ct->ct_general.use);
	flow->ct = ct;
	write_pnet(&flow->_net, nf_ct_net(ct));

	flow_offload_fill_dir(flow, FLOW_OFFLOAD_DIR_ORIGINAL);
	flow_offload_fill_dir(flow, FLOW_OFFLOAD_DIR_REPLY);

	if (ct->status & IPS_SRC_NAT)
		__set_bit(NF_FLOW_SNAT, &flow->flags);
	if (ct->status & IPS_DST_NAT)
		__set_bit(NF_FLOW_DNAT, &flow->flags);

	return flow;
}
EXPORT_SYMBOL_GPL(flow_offload_alloc);

static u32 flow_offload_dst_cookie(struct flow_offload_tuple *flow_tuple)
{
	if (flow_tuple->l3proto == NFPROTO_IPV6)
		return rt6_get_cookie(dst_rt6_info(flow_tuple->route.dst_cache));

	return 0;
}

static struct dst_entry *nft_route_dst_fetch(struct nf_flow_route *route,
					     enum flow_offload_tuple_dir dir)
{
	struct dst_entry *dst = route->dst;

	route->dst = NULL;

	return dst;
}

static int flow_offload_fill_route(struct flow_offload *flow,
				   struct nf_flow_route *route,
				   enum flow_offload_tuple_dir dir)
{
	struct flow_offload_tuple *flow_tuple = &flow->tuplehash[dir].tuple;
	struct dst_entry *mtu_dst = fn_flow_route_xfrm_dst(route);
	int i, j = 0;

	switch (flow_tuple->l3proto) {
	case NFPROTO_IPV4:
		flow_tuple->route.mtu = ip_dst_mtu_maybe_forward(mtu_dst, true);
		break;
	case NFPROTO_IPV6:
		flow_tuple->route.mtu = ip6_dst_mtu_maybe_forward(mtu_dst, true);
		break;
	}

	flow_tuple->iifidx = route->in.ifindex;
	for (i = route->in.num_encaps - 1; i >= 0; i--) {
		flow_tuple->encap[j].id = route->in.encap[i].id;
		flow_tuple->encap[j].proto = route->in.encap[i].proto;
		if (route->in.ingress_vlans & BIT(i))
			flow_tuple->in_vlan_ingress |= BIT(j);
		j++;
	}
	flow_tuple->encap_num = route->in.num_encaps;

	j = 0;
	for (i = route->out.num_encaps - 1; i >= 0; i--) {
		flow_tuple->route.out_encap[j].id = route->out.encap[i].id;
		flow_tuple->route.out_encap[j].proto = route->out.encap[i].proto;
		if (route->out.ingress_vlans & BIT(i))
			flow_tuple->route.out_ingress_vlans |= BIT(j);
		j++;
	}
	flow_tuple->route.out_encap_num = route->out.num_encaps;

	nf_flow_xfrm_tuple_clone(&flow_tuple->xfrm_tuple, &route->in.xfrm_tuple);
	nf_flow_xfrm_route_assign(&flow_tuple->route.xfrm_route, &route->out.xfrm_route);

	switch (route->xmit_type) {
	case FLOW_OFFLOAD_XMIT_DIRECT:
		memcpy(flow_tuple->route.out.h_dest, route->out.h_dest,
		       ETH_ALEN);
		memcpy(flow_tuple->route.out.h_source, route->out.h_source,
		       ETH_ALEN);
		flow_tuple->route.out.ifidx = route->out.ifindex;
		flow_tuple->route.out.hw_ifidx = route->out.hw_ifindex;
		break;
	case FLOW_OFFLOAD_XMIT_XFRM:
	case FLOW_OFFLOAD_XMIT_NEIGH:
		flow_tuple->route.dst_cache = nft_route_dst_fetch(route, dir);
		flow_tuple->route.dst_cookie = flow_offload_dst_cookie(flow_tuple);
		flow_tuple->route.xmit_dst_ip = route->out.xmit_dst_ip;
		break;
	default:
		WARN_ON_ONCE(1);
		break;
	}
	flow_tuple->route.dst_reverse = route->dst_reverse;
	route->dst_reverse = NULL;
	flow_tuple->route.xmit_type = route->xmit_type;

	return 0;
}

static void flow_offload_release_common_tuple(struct flow_offload_tuple *tuple) {
	nf_flow_xfrm_tuple_release(&tuple->xfrm_tuple);
}

static void nft_flow_dst_release(struct flow_offload_tuple *tuple)
{
	if (tuple->route.xmit_type == FLOW_OFFLOAD_XMIT_NEIGH ||
	    tuple->route.xmit_type == FLOW_OFFLOAD_XMIT_XFRM)
		dst_release(tuple->route.dst_cache);

	dst_release(tuple->route.dst_reverse);
}

static void flow_offload_fixup_tcp(struct ip_ct_tcp *tcp)
{
	tcp->seen[0].td_maxwin = 0;
	tcp->seen[1].td_maxwin = 0;
}

static void flow_offload_fixup_ct(struct nf_conn *ct)
{
	struct net *net = nf_ct_net(ct);
	int l4num = nf_ct_protonum(ct);
	s32 timeout;

	if (l4num == IPPROTO_TCP) {
		struct nf_tcp_net *tn = nf_tcp_pernet(net);

		flow_offload_fixup_tcp(&ct->proto.tcp);

		timeout = tn->timeouts[ct->proto.tcp.state];
		timeout -= tn->offload_timeout;
	} else if (l4num == IPPROTO_UDP) {
		struct nf_udp_net *tn = nf_udp_pernet(net);
		enum udp_conntrack state =
			test_bit(IPS_SEEN_REPLY_BIT, &ct->status) ?
			UDP_CT_REPLIED : UDP_CT_UNREPLIED;

		timeout = tn->timeouts[state];
		timeout -= tn->offload_timeout;
	} else {
		return;
	}

	if (timeout < 0)
		timeout = 0;

	if (nf_flow_timeout_delta(READ_ONCE(ct->timeout)) > (__s32)timeout)
		WRITE_ONCE(ct->timeout, nfct_time_stamp + timeout);
}

static void flow_offload_route_tuple_release(struct flow_offload_tuple *tuple)
{
	flow_offload_release_common_tuple(tuple);
	nft_flow_dst_release(tuple);
	nf_flow_xfrm_route_release(&tuple->route.xfrm_route);
}

static void flow_offload_route_release(struct flow_offload *flow)
{
	flow_offload_route_tuple_release(&flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple);
	flow_offload_route_tuple_release(&flow->tuplehash[FLOW_OFFLOAD_DIR_REPLY].tuple);
	nf_ct_put(flow->ct);
}

#ifdef CONFIG_NF_FLOW_TABLE_XFRM
static void flow_offload_xfrm_release(struct flow_offload *flow)
{
	struct flow_offload_tuple *tuple =
		&flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple;

	flow_offload_release_common_tuple(tuple);
	flow_offload_type_xfrm_release(&tuple->xfrm);
}
#endif

void flow_offload_free(struct flow_offload *flow)
{
	switch (flow->type) {
	case NF_FLOW_OFFLOAD_ROUTE:
		flow_offload_route_release(flow);
		break;
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	case NF_FLOW_OFFLOAD_XFRM:
		flow_offload_xfrm_release(flow);
		break;
#endif
	default:
		break;
	}
	kfree(flow);
}
EXPORT_SYMBOL_GPL(flow_offload_free);

static u32 flow_offload_hash(const void *data, u32 len, u32 seed)
{
	const struct flow_offload_tuple *tuple = data;

	return jhash(tuple, offsetof(struct flow_offload_tuple, __hash), seed);
}

static u32 flow_offload_hash_obj(const void *data, u32 len, u32 seed)
{
	const struct flow_offload_tuple_rhash *tuplehash = data;

	return jhash(&tuplehash->tuple, offsetof(struct flow_offload_tuple, __hash), seed);
}

static int flow_offload_hash_cmp(struct rhashtable_compare_arg *arg,
					const void *ptr)
{
	const struct flow_offload_tuple *tuple = arg->key;
	const struct flow_offload_tuple_rhash *x = ptr;

	if (memcmp(&x->tuple, tuple, offsetof(struct flow_offload_tuple, __key)))
		return 1;

	return 0;
}

static const struct rhashtable_params nf_flow_offload_rhash_params = {
	.head_offset		= offsetof(struct flow_offload_tuple_rhash, node),
	.hashfn			= flow_offload_hash,
	.obj_hashfn		= flow_offload_hash_obj,
	.obj_cmpfn		= flow_offload_hash_cmp,
	.automatic_shrinking	= true,
};

unsigned long flow_offload_get_timeout(struct flow_offload *flow)
{
	unsigned long timeout = NF_FLOW_TIMEOUT;
	struct net *net = flow_offload_net(flow);
	int l4num;

	if (!flow->ct) {
		struct nf_generic_net *tn = nf_generic_pernet(net);
		return tn->timeout;
	}

	l4num = nf_ct_protonum(flow->ct);

	if (l4num == IPPROTO_TCP) {
		struct nf_tcp_net *tn = nf_tcp_pernet(net);

		timeout = tn->offload_timeout;
	} else if (l4num == IPPROTO_UDP) {
		struct nf_udp_net *tn = nf_udp_pernet(net);

		timeout = tn->offload_timeout;
	}

	return timeout;
}

static void nf_flow_offload_register(struct nf_flowtable *flow_table, struct flow_offload *flow) {
	spin_lock_bh(&flow_table->flows_lock);
	hlist_add_head_rcu(&flow->list, &flow_table->flows);
	spin_unlock_bh(&flow_table->flows_lock);
}

static void nf_flow_offload_deregister(struct nf_flowtable *flow_table, struct flow_offload *flow) {
	spin_lock_bh(&flow_table->flows_lock);
	hlist_del_rcu(&flow->list);
	spin_unlock_bh(&flow_table->flows_lock);
}

static struct flow_offload *flow_offload_init(struct nf_conn *ct) {
	struct flow_offload *flow;

	if (test_and_set_bit(IPS_OFFLOAD_BIT, &ct->status))
		return NULL;

	flow = flow_offload_alloc(ct);
	if (!flow)
		goto err_unset;

	return flow;
err_unset:
	clear_bit(IPS_OFFLOAD_BIT, &ct->status);
	return NULL;
}

int flow_offload_add_route(struct nf_flowtable *flow_table, struct nf_conn *ct,
			   struct nf_flow_route *route,
			   enum flow_offload_tuple_dir dir)
{
	struct nf_conn_flow *flow_ext = nf_ct_ext_find(ct, NF_CT_EXT_FLOW_OFFLOAD);
	struct flow_offload *flow;
	bool new_flow = false;
	int err = 1;

	if (!flow_ext) {
		return 1;
	}

	flow = rcu_dereference(flow_ext->flow);
	if (!flow) {
		flow = flow_offload_init(ct);
		if (!flow)
			return 1;

		new_flow = true;
	}

	flow_offload_lock(flow);

	if (test_bit(dir? NF_FLOW_TUPLE_REPLY : NF_FLOW_TUPLE_ORIG, &flow->flags))
		goto err;

	if (test_bit(NF_FLOW_TEARDOWN, &flow->flags))
		goto err;

	flow_offload_fill_route(flow, route, dir);

	flow->type = NF_FLOW_OFFLOAD_ROUTE;
	flow->timeout = nf_flowtable_time_stamp + flow_offload_get_timeout(flow);

	err = rhashtable_insert_fast(&flow_table->rhashtable,
				     &flow->tuplehash[dir].node,
				     nf_flow_offload_rhash_params);
	if (err) {
 		goto err;
	}

	if (ct->tuplehash[dir].tuple.dst.protonum == IPPROTO_TCP) {
		ct->proto.tcp.seen[dir].flags |= IP_CT_TCP_FLAG_BE_LIBERAL;
		ct->proto.tcp.seen[!dir].flags |= IP_CT_TCP_FLAG_BE_LIBERAL;
	}

	set_bit(dir? NF_FLOW_TUPLE_REPLY : NF_FLOW_TUPLE_ORIG, &flow->flags);

	nf_ct_offload_timeout(flow->ct);

	if (nf_flowtable_hw_offload(flow_table)) {
		set_bit(NF_FLOW_HW, &flow->flags);
		nf_flow_offload_add(flow_table, flow);
	}

	if (new_flow) {
		rcu_assign_pointer(flow_ext->flow, flow);
		nf_flow_offload_register(flow_table, flow);
	}

	flow_offload_unlock(flow);

	return 0;

err:
	flow_offload_unlock(flow);
	if (new_flow) {
		flow_offload_free(flow);
		clear_bit(IPS_OFFLOAD_BIT, &ct->status);
	}
	return err;
}
EXPORT_SYMBOL_GPL(flow_offload_add_route);

#ifdef CONFIG_NF_FLOW_TABLE_XFRM
static void flow_offload_fill_xfrm(struct flow_offload *flow, struct nf_flow_xfrm *xfrm)
{
	struct flow_offload_tuple *tuple = &flow->tuplehash[0].tuple;
	int i, j = 0;

	switch (xfrm->tuple.l3proto) {
	case NFPROTO_IPV4:
		tuple->src_v4 = xfrm->tuple.src_v4;
		tuple->dst_v4 = xfrm->tuple.dst_v4;
		break;
	case NFPROTO_IPV6:
		tuple->src_v6 = xfrm->tuple.src_v6;
		tuple->dst_v6 = xfrm->tuple.dst_v6;
		break;
	}

	switch (xfrm->tuple.l4proto) {
	case IPPROTO_ESP:
		tuple->spi = xfrm->tuple.spi;
	}

	tuple->l3proto = xfrm->tuple.l3proto;
	tuple->l4proto = xfrm->tuple.l4proto;

	tuple->iifidx = xfrm->tuple.iifidx;
	for (i = xfrm->tuple.encap_num - 1; i >= 0; i--) {
		tuple->encap[j].id = xfrm->tuple.encap[i].id;
		tuple->encap[j].proto = xfrm->tuple.encap[i].proto;
		if (xfrm->tuple.in_vlan_ingress & BIT(i))
			tuple->in_vlan_ingress |= BIT(j);
		j++;
	}
	tuple->encap_num = xfrm->tuple.encap_num;

	nf_flow_xfrm_tuple_clone(&tuple->xfrm_tuple, &xfrm->tuple.xfrm_tuple);

	tuple->xfrm.x = xfrm->x;
	xfrm->x = NULL;
}

int flow_offload_add_xfrm(struct nf_flowtable *flow_table,
			  struct nf_flow_xfrm *xfrm, struct net *net)
{
	struct flow_offload_tuple_rhash *tuplehash;
	struct flow_offload *flow;
	int err;

	flow = _flow_offload_alloc();
	if (!flow)
		return -ENOMEM;

	flow_offload_fill_xfrm(flow, xfrm);

	/* We use insertion_lock here to make sure we don't insert duplicate flows.
	 * We can't use functions like rhashtable_lookup_insert_fast, because current
	 * nf_flow_offload_rhash_params doesn't allow it, and I don't see how to fix
	 * that without negatively affecting fastpath lookups.
	 */
	spin_lock_bh(&flow_table->insertion_lock);

	tuplehash = rhashtable_lookup(&flow_table->rhashtable, &flow->tuplehash[0].tuple,
				      nf_flow_offload_rhash_params);
	if (tuplehash) {
		err = -EEXIST;
		goto flow_release;
	}

	write_pnet(&flow->_net, net);
	flow->type = NF_FLOW_OFFLOAD_XFRM;
	flow->timeout = nf_flowtable_time_stamp + flow_offload_get_timeout(flow);
	flow->flags = BIT(NF_FLOW_TUPLE_ORIG);

	err = rhashtable_insert_fast(&flow_table->rhashtable,
				     &flow->tuplehash[0].node,
				     nf_flow_offload_rhash_params);
	if (err)
 		goto flow_release;

	spin_unlock_bh(&flow_table->insertion_lock);

	nf_flow_offload_register(flow_table, flow);

	return 0;

flow_release:
	spin_unlock_bh(&flow_table->insertion_lock);
	flow_offload_xfrm_release(flow);
	kfree(flow);
	return err;
}
EXPORT_SYMBOL_GPL(flow_offload_add_xfrm);
#endif

void flow_offload_refresh(struct nf_flowtable *flow_table,
			  struct flow_offload *flow, bool force)
{
	u32 timeout;

	timeout = nf_flowtable_time_stamp + flow_offload_get_timeout(flow);
	if (force || timeout - READ_ONCE(flow->timeout) > HZ)
		WRITE_ONCE(flow->timeout, timeout);
	else
		return;

	if (test_bit(NF_FLOW_HW, &flow->flags))
		nf_flow_offload_add(flow_table, flow);
}
EXPORT_SYMBOL_GPL(flow_offload_refresh);

static inline bool nf_flow_has_expired(const struct flow_offload *flow)
{
	return nf_flow_timeout_delta(READ_ONCE(flow->timeout)) <= 0;
}

static void flow_offload_free_rcu(struct rcu_head *head)
{
	struct flow_offload *flow = container_of(head, struct flow_offload, rcu_head);

	if (atomic_read_acquire(&flow->refs)) {
		// Someone is still holding a reference, defer cleanup one more time.
		call_rcu(&flow->rcu_head, flow_offload_free_rcu);
		return;
	}

	flow_offload_free(flow);
}

static void flow_offload_del(struct nf_flowtable *flow_table,
			     struct flow_offload *flow)
{
	if (flow_offload_has_orig(flow)) {
		rhashtable_remove_fast(&flow_table->rhashtable,
				       &flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].node,
				       nf_flow_offload_rhash_params);
	}

	if (flow_offload_has_reply(flow)) {
		rhashtable_remove_fast(&flow_table->rhashtable,
				&flow->tuplehash[FLOW_OFFLOAD_DIR_REPLY].node,
				nf_flow_offload_rhash_params);
	}

	nf_flow_offload_deregister(flow_table, flow);
	call_rcu(&flow->rcu_head, flow_offload_free_rcu);
}

void flow_offload_teardown_route(struct flow_offload *flow)
{
	struct nf_conn_flow *flow_ext;

	flow_ext = nf_ct_ext_find(flow->ct, NF_CT_EXT_FLOW_OFFLOAD);
	if (flow_ext)
		RCU_INIT_POINTER(flow_ext->flow, NULL);
}

void flow_offload_teardown(struct flow_offload *flow)
{

	flow_offload_lock(flow);

	if (test_and_set_bit(NF_FLOW_TEARDOWN, &flow->flags)) {
		flow_offload_unlock(flow);
		return;
	}

	switch (flow->type) {
	case NF_FLOW_OFFLOAD_ROUTE:
		flow_offload_teardown_route(flow);
		break;
	default:
		break;
	}

	if (flow->ct) {
		flow_offload_fixup_ct(flow->ct);
		clear_bit(IPS_OFFLOAD_BIT, &flow->ct->status);
	}

	flow_offload_unlock(flow);
}
EXPORT_SYMBOL_GPL(flow_offload_teardown);

struct flow_offload_tuple_rhash *
flow_offload_lookup(struct nf_flowtable *flow_table,
		    struct flow_offload_tuple *tuple)
{
	struct flow_offload_tuple_rhash *tuplehash;
	struct flow_offload *flow;
	int dir;

	tuplehash = rhashtable_lookup(&flow_table->rhashtable, tuple,
				      nf_flow_offload_rhash_params);
	if (!tuplehash)
		return NULL;

	dir = tuplehash->tuple.dir;
	flow = container_of(tuplehash, struct flow_offload, tuplehash[dir]);
	if (test_bit(NF_FLOW_TEARDOWN, &flow->flags))
		return NULL;

	if (unlikely(flow->ct && nf_ct_is_dying(flow->ct)))
		return NULL;

	return tuplehash;
}
EXPORT_SYMBOL_GPL(flow_offload_lookup);

void nf_flow_table_iterate(struct nf_flowtable *flow_table,
		      void (*iter)(struct nf_flowtable *flowtable,
				   struct flow_offload *flow, void *data),
		      void *data)
{
	struct flow_offload *flow;

	rcu_read_lock();
	hlist_for_each_entry_rcu(flow, &flow_table->flows, list) {
		iter(flow_table, flow, data);
	}
	rcu_read_unlock();
}

static bool nf_flow_custom_gc(struct nf_flowtable *flow_table,
			      const struct flow_offload *flow)
{
	return flow_table->type->gc && flow_table->type->gc(flow);
}

static void nf_flow_offload_gc_check(struct nf_flowtable *flow_table,
				     struct flow_offload *flow)
{
	if (nf_flow_has_expired(flow) ||
	    (flow->ct && nf_ct_is_dying(flow->ct)) ||
	    nf_flow_custom_gc(flow_table, flow))
		flow_offload_teardown(flow);

	switch (flow->type) {
	case NF_FLOW_OFFLOAD_ROUTE:
		if (flow_offload_route_xfrm_expired(flow))
			flow_offload_teardown(flow);
		break;
	case NF_FLOW_OFFLOAD_XFRM:
		if (flow_offload_xfrm_expired(flow))
			flow_offload_teardown(flow);
		break;
	default:
		break;
	}
}

static void nf_flow_offload_gc_step(struct nf_flowtable *flow_table,
				    struct flow_offload *flow, void *data)
{
	nf_flow_offload_gc_check(flow_table, flow);

	if (test_bit(NF_FLOW_TEARDOWN, &flow->flags)) {
		if (test_bit(NF_FLOW_HW, &flow->flags)) {
			if (!test_bit(NF_FLOW_HW_DYING, &flow->flags))
				nf_flow_offload_del(flow_table, flow);
			else if (test_bit(NF_FLOW_HW_DEAD, &flow->flags))
				flow_offload_del(flow_table, flow);
		} else {
			flow_offload_del(flow_table, flow);
		}
	} else if (test_bit(NF_FLOW_HW, &flow->flags)) {
		nf_flow_offload_stats(flow_table, flow);
	}
}
EXPORT_SYMBOL_GPL(nf_flow_table_iterate);

void nf_flow_table_gc_run(struct nf_flowtable *flow_table)
{
	nf_flow_table_iterate(flow_table, nf_flow_offload_gc_step, NULL);
}

static void nf_flow_offload_work_gc(struct work_struct *work)
{
	struct nf_flowtable *flow_table;

	flow_table = container_of(work, struct nf_flowtable, gc_work.work);
	nf_flow_table_gc_run(flow_table);
	queue_delayed_work(system_power_efficient_wq, &flow_table->gc_work, HZ);
}

static void nf_flow_nat_port_tcp(struct sk_buff *skb, unsigned int thoff,
				 __be16 port, __be16 new_port)
{
	struct tcphdr *tcph;

	tcph = (void *)(skb_network_header(skb) + thoff);
	inet_proto_csum_replace2(&tcph->check, skb, port, new_port, false);
}

static void nf_flow_nat_port_udp(struct sk_buff *skb, unsigned int thoff,
				 __be16 port, __be16 new_port)
{
	struct udphdr *udph;

	udph = (void *)(skb_network_header(skb) + thoff);
	if (udph->check || skb->ip_summed == CHECKSUM_PARTIAL) {
		inet_proto_csum_replace2(&udph->check, skb, port,
					 new_port, false);
		if (!udph->check)
			udph->check = CSUM_MANGLED_0;
	}
}

static void nf_flow_nat_port(struct sk_buff *skb, unsigned int thoff,
			     u8 protocol, __be16 port, __be16 new_port)
{
	switch (protocol) {
	case IPPROTO_TCP:
		nf_flow_nat_port_tcp(skb, thoff, port, new_port);
		break;
	case IPPROTO_UDP:
		nf_flow_nat_port_udp(skb, thoff, port, new_port);
		break;
	}
}

void nf_flow_snat_port(const struct flow_offload *flow,
		       struct sk_buff *skb, unsigned int thoff,
		       u8 protocol, enum flow_offload_tuple_dir dir)
{
	struct flow_ports *hdr;
	__be16 port, new_port;

	hdr = (void *)(skb_network_header(skb) + thoff);

	switch (dir) {
	case FLOW_OFFLOAD_DIR_ORIGINAL:
		port = hdr->source;
		new_port = flow->tuplehash[FLOW_OFFLOAD_DIR_REPLY].tuple.dst_port;
		hdr->source = new_port;
		break;
	case FLOW_OFFLOAD_DIR_REPLY:
		port = hdr->dest;
		new_port = flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple.src_port;
		hdr->dest = new_port;
		break;
	}

	nf_flow_nat_port(skb, thoff, protocol, port, new_port);
}
EXPORT_SYMBOL_GPL(nf_flow_snat_port);

void nf_flow_dnat_port(const struct flow_offload *flow, struct sk_buff *skb,
		       unsigned int thoff, u8 protocol,
		       enum flow_offload_tuple_dir dir)
{
	struct flow_ports *hdr;
	__be16 port, new_port;

	hdr = (void *)(skb_network_header(skb) + thoff);

	switch (dir) {
	case FLOW_OFFLOAD_DIR_ORIGINAL:
		port = hdr->dest;
		new_port = flow->tuplehash[FLOW_OFFLOAD_DIR_REPLY].tuple.src_port;
		hdr->dest = new_port;
		break;
	case FLOW_OFFLOAD_DIR_REPLY:
		port = hdr->source;
		new_port = flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple.dst_port;
		hdr->source = new_port;
		break;
	}

	nf_flow_nat_port(skb, thoff, protocol, port, new_port);
}
EXPORT_SYMBOL_GPL(nf_flow_dnat_port);

int nf_flow_table_init(struct nf_flowtable *flowtable)
{
	int err;

	INIT_DELAYED_WORK(&flowtable->gc_work, nf_flow_offload_work_gc);
	flow_block_init(&flowtable->flow_block);
	init_rwsem(&flowtable->flow_block_lock);

	err = rhashtable_init(&flowtable->rhashtable,
			      &nf_flow_offload_rhash_params);
	if (err < 0)
		return err;

	queue_delayed_work(system_power_efficient_wq,
			   &flowtable->gc_work, HZ);

	INIT_HLIST_HEAD(&flowtable->flows);
	spin_lock_init(&flowtable->flows_lock);
	spin_lock_init(&flowtable->insertion_lock);

	mutex_lock(&flowtable_lock);
	list_add(&flowtable->list, &flowtables);
	mutex_unlock(&flowtable_lock);

	return 0;
}
EXPORT_SYMBOL_GPL(nf_flow_table_init);

static void nf_flow_table_do_cleanup(struct nf_flowtable *flow_table,
				     struct flow_offload *flow, void *data)
{
	struct net_device *dev = data;

	if (!dev) {
		flow_offload_teardown(flow);
		return;
	}

	if (net_eq(flow_offload_net(flow), dev_net(dev)) &&
	    (flow->tuplehash[0].tuple.iifidx == dev->ifindex ||
	     flow->tuplehash[1].tuple.iifidx == dev->ifindex))
		flow_offload_teardown(flow);
}

void nf_flow_table_gc_cleanup(struct nf_flowtable *flowtable,
			      struct net_device *dev)
{
	nf_flow_table_iterate(flowtable, nf_flow_table_do_cleanup, dev);
	flush_delayed_work(&flowtable->gc_work);
	nf_flow_table_offload_flush(flowtable);
}

void nf_flow_table_cleanup(struct net_device *dev)
{
	struct nf_flowtable *flowtable;

	mutex_lock(&flowtable_lock);
	list_for_each_entry(flowtable, &flowtables, list)
		nf_flow_table_gc_cleanup(flowtable, dev);
	mutex_unlock(&flowtable_lock);
}
EXPORT_SYMBOL_GPL(nf_flow_table_cleanup);

void nf_flow_table_free(struct nf_flowtable *flow_table)
{
	mutex_lock(&flowtable_lock);
	list_del(&flow_table->list);
	mutex_unlock(&flowtable_lock);

	cancel_delayed_work_sync(&flow_table->gc_work);
	nf_flow_table_offload_flush(flow_table);
	/* ... no more pending work after this stage ... */
	nf_flow_table_iterate(flow_table, nf_flow_table_do_cleanup, NULL);
	nf_flow_table_gc_run(flow_table);
	nf_flow_table_offload_flush_cleanup(flow_table);
	rhashtable_destroy(&flow_table->rhashtable);
}
EXPORT_SYMBOL_GPL(nf_flow_table_free);

static int nf_flow_table_init_net(struct net *net)
{
	net->ft.stat = alloc_percpu(struct nf_flow_table_stat);
	return net->ft.stat ? 0 : -ENOMEM;
}

static void nf_flow_table_fini_net(struct net *net)
{
	free_percpu(net->ft.stat);
}

static int nf_flow_table_pernet_init(struct net *net)
{
	int ret;

	ret = nf_flow_table_init_net(net);
	if (ret < 0)
		return ret;

	ret = nf_flow_table_init_proc(net);
	if (ret < 0)
		goto out_proc;

	return 0;

out_proc:
	nf_flow_table_fini_net(net);
	return ret;
}

static void nf_flow_table_pernet_exit(struct list_head *net_exit_list)
{
	struct net *net;

	list_for_each_entry(net, net_exit_list, exit_list) {
		nf_flow_table_fini_proc(net);
		nf_flow_table_fini_net(net);
	}
}

static struct pernet_operations nf_flow_table_net_ops = {
	.init = nf_flow_table_pernet_init,
	.exit_batch = nf_flow_table_pernet_exit,
};

static int nf_flow_table_netdev_event(struct notifier_block *this,
				      unsigned long event, void *ptr)
{
	struct net_device *dev = netdev_notifier_info_to_dev(ptr);

	if (event != NETDEV_DOWN)
		return NOTIFY_DONE;

	nf_flow_table_cleanup(dev);

	return NOTIFY_DONE;
}

static struct notifier_block flow_offload_netdev_notifier = {
	.notifier_call	= nf_flow_table_netdev_event,
};

static int __init nf_flow_table_module_init(void)
{
	int ret;

	ret = register_pernet_subsys(&nf_flow_table_net_ops);
	if (ret < 0)
		return ret;

	ret = nf_flow_table_offload_init();
	if (ret)
		goto out_offload;

	ret = register_netdevice_notifier(&flow_offload_netdev_notifier);
	if (ret)
		goto out_offload_init;

	return 0;

out_offload_init:
	nf_flow_table_offload_exit();
out_offload:
	unregister_pernet_subsys(&nf_flow_table_net_ops);
	return ret;
}

static void __exit nf_flow_table_module_exit(void)
{
	unregister_netdevice_notifier(&flow_offload_netdev_notifier);
	nf_flow_table_offload_exit();
	unregister_pernet_subsys(&nf_flow_table_net_ops);
}

module_init(nf_flow_table_module_init);
module_exit(nf_flow_table_module_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Pablo Neira Ayuso <pablo@netfilter.org>");
MODULE_DESCRIPTION("Netfilter flow table module");
