#ifndef _NF_FLOW_TABLE_XFRM_H
#define _NF_FLOW_TABLE_XFRM_H

#include <net/xfrm.h>
#include <net/netfilter/nf_flow_table.h>

static inline void nf_flow_xfrm_tuple_release(struct flow_xfrm_tuple *xtuple)
{
#ifdef CONFIG_XFRM
	int i;

	for (i = 0; i < NF_FLOW_XFRM_SP_MAX_LEN; i++) {
		struct xfrm_state *x = xtuple->secpath[i];
		if (x)
			xfrm_state_put(x);
	}
#endif
}

static inline int nf_flow_xfrm_tuple_disect(struct sk_buff *skb,
					    struct flow_xfrm_tuple *xtuple)
{
#ifdef CONFIG_XFRM
	struct sec_path *sp;
	int i;

	sp = skb_sec_path(skb);
	if (!sp)
		return 0;

	if (sp->len > NF_FLOW_XFRM_SP_MAX_LEN)
		return -ENOTSUPP;

	for (i = 0; i < sp->len; i++) {
		xtuple->secpath[i] = sp->xvec[i];
	}
#endif
	return 0;
}

static inline bool nf_flow_xfrm_tuple_can_disect(struct sk_buff *skb)
{
#ifdef CONFIG_XFRM
	struct sec_path *sp;

	sp = skb_sec_path(skb);
	if (!sp)
		return true;

	if (sp->len > NF_FLOW_XFRM_SP_MAX_LEN)
		return false;
#endif
	return true;
}

static inline void nf_flow_xfrm_tuple_clone(struct flow_xfrm_tuple *dst,
				     struct flow_xfrm_tuple *src)
{
#ifdef CONFIG_XFRM
	int i;

	for (i = 0; i < NF_FLOW_XFRM_SP_MAX_LEN; i++) {
		struct xfrm_state *x = src->secpath[i];
		dst->secpath[i] = x;
		if (x)
			xfrm_state_hold(x);
	}
#endif
}

static inline int
nf_flow_xfrm_tuple_has_secpath(const struct flow_xfrm_tuple *xtuple)
{
#ifdef CONFIG_XFRM
	if (xtuple->secpath[0])
		return true;
#endif
	return false;
}

static inline bool nf_flow_xfrm_tuple_expired(struct flow_xfrm_tuple *xtuple)
{
#ifdef CONFIG_XFRM
	int i = 0;

	for (i = 0; i < NF_FLOW_XFRM_SP_MAX_LEN; i++) {
		struct xfrm_state *x = xtuple->secpath[i];
		if (x && x->km.state != XFRM_STATE_VALID)
			return true;
	}
#endif
	return false;
}

static inline void nf_flow_xfrm_route_assign(struct flow_xfrm_route *dst,
					     struct flow_xfrm_route *src)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	dst->bundle = src->bundle;
	src->bundle = NULL;
#endif
}

static inline void nf_flow_xfrm_route_release(struct flow_xfrm_route *xroute)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	dst_release(xroute->bundle);
#endif
}

static inline bool nf_flow_xfrm_route_expired(struct flow_xfrm_route *xroute)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	if (xroute->bundle) {
		if (!dst_check(xroute->bundle, 0))
			return true;
	}
#endif
	return false;
}

static inline bool
__flow_offload_route_xfrm_expired_tuple(struct flow_offload_tuple *tuple)
{
	if (nf_flow_xfrm_tuple_expired(&tuple->xfrm_tuple))
		return true;

	if (nf_flow_xfrm_route_expired(&tuple->route.xfrm_route))
		return true;

	return false;
}

static inline bool flow_offload_route_xfrm_expired(struct flow_offload *flow)
{
	if (flow_offload_has_orig(flow) &&
	    __flow_offload_route_xfrm_expired_tuple(
		    &flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple))
		return true;

	if (flow_offload_has_reply(flow) &&
	    __flow_offload_route_xfrm_expired_tuple(
		    &flow->tuplehash[FLOW_OFFLOAD_DIR_REPLY].tuple))
		return true;

	return false;
}

static inline struct dst_entry *fn_flow_route_xfrm_dst(struct nf_flow_route *route)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	if (route->out.xfrm_route.bundle)
		return route->out.xfrm_route.bundle;
#endif
	return route->dst;
}

static inline int flow_offload_xfrm_decap(struct net *net,
					  const struct flow_offload *flow,
					  enum flow_offload_tuple_dir dir,
					  struct nf_flow_rule *flow_rule)
{
#ifdef CONFIG_XFRM
	const struct flow_offload_tuple *tuple = &flow->tuplehash[dir].tuple;

	if (nf_flow_xfrm_tuple_has_secpath(&tuple->xfrm_tuple))
		return -ENOTSUPP;
#endif
	return 0;
}

static inline int flow_offload_xfrm_encap(struct net *net,
					  const struct flow_offload *flow,
					  enum flow_offload_tuple_dir dir,
					  struct nf_flow_rule *flow_rule)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	if (flow->tuplehash[dir].tuple.route.xfrm_route.bundle)
		return -ENOTSUPP;
#endif
	return 0;
}

#ifdef CONFIG_XFRM
int nf_flow_xfrm_it_harder(struct sk_buff *skb, const struct nf_conn *ct,
			   enum ip_conntrack_dir dir,
			   struct dst_entry **dst_orig, u8 family,
			   struct net *net);
#else
static inline int nf_flow_xfrm_it_harder(struct sk_buff *skb,
					 const struct nf_conn *ct,
					 enum ip_conntrack_dir dir,
					 struct dst_entry **dst_orig, u8 family,
					 struct net *net)
{
	return 0;
}
#endif

#ifdef CONFIG_NF_FLOW_TABLE_XFRM
int nf_flow_xmit_xfrm_direct(struct sk_buff *skb, struct flow_offload *flow, int dir);
static inline bool nf_flow_route_has_bundle(struct flow_xfrm_route *xroute)
{
	return xroute->bundle != NULL;
}
#endif

#ifdef CONFIG_NF_FLOW_TABLE_XFRM
void nf_dev_forward_xfrm(struct nf_flow_route *route);
#else
static inline void nf_dev_forward_xfrm(struct nf_flow_route *route) {};
#endif

static inline void
flow_offload_type_xfrm_release(struct flow_offload_tuple_xfrm *xflow)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	xfrm_state_put(xflow->x);
#endif
}

static inline bool flow_offload_xfrm_expired(struct flow_offload *flow)
{
#ifdef CONFIG_NF_FLOW_TABLE_XFRM
	struct flow_offload_tuple *tuple =
		&flow->tuplehash[FLOW_OFFLOAD_DIR_ORIGINAL].tuple;

	if (tuple->xfrm.x->km.state != XFRM_STATE_VALID)
		return true;
#endif
	return false;
}

#endif /* _NF_FLOW_TABLE_XFRM_H */
