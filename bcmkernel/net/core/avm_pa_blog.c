/* SPDX-License-Identifier: (GPL-2.0-or-later OR BSD-2-Clause)
 *
 * vim:set noexpandtab ts=8 softtabstop=8 textwidth=100 fileencoding=utf-8:
 *
 * Copyright (C) 2024 AVM GmbH <info@avm.de>
 * Author: Thomas Martitz <t.martitz@avm.de>
 */

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/blog.h>
#include <linux/netdevice.h>
#include <net/netfilter/nf_conntrack.h>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#include <linux/bcm_nf_conntrack.h>
#pragma GCC diagnostic pop

#include <avm/pa/avm_pa.h>
#include <avm/pa/avm_pa_hw.h>
#include <avm/pa/generic_ct.h>
#include <avm/pa/generic_ct_ops.h>

#include "br_private.h"


typedef int (*fc_flush_params_fn)(blog_notify_api_t notify_api,
                                  BlogFlushParams_t * params_p,
                                  blog_notify_async_cb_fn_t notify_cb_fn,
                                  void *notify_cb_data_p);
static fc_flush_params_fn fc_flush_params;

struct avm_pa_blog_hwinfo {
	struct avm_pa_pid_hwinfo hwinfo;
	struct net_device *dev;
};

static struct kmem_cache *cookie_cache;
static DEFINE_SPINLOCK(cookie_lock);

struct flow_ident {
	struct net_device *rx_dev;
	u32 hash;

	struct {
		__be16 src, dst;
	} ports;

	union {
		struct {
			__be32 src, dst;
			u8 protocol;
		} ip4;
		struct {
			struct in6_addr src, dst;
			u8 nexthdr;
		} ip6;
	};
	u16 pkttype;
};

/* This (and flow_ident) is optimized for size. Currently 128 bytes */
struct flow_cookie {
	union {
		struct net_bridge_fdb_entry *fdb;
		unsigned long nfct;
		void *hw_session;
	};
	struct flow_ident id;
	u16 matches;
	u8 gone, use;
	unsigned long next_stats;
	BlogFlushParams_t params; /* only used in session_stats */
};

static struct flow_cookie *alloc_cookie(gfp_t gfp)
{
	return kmem_cache_alloc(cookie_cache, gfp);
}

static void free_cookie(struct flow_cookie *p)
{
	kmem_cache_free(cookie_cache, p);
}

static inline int skip_to(u8 type,
			  struct avm_pa_match_info **info,
			  struct avm_pa_match_info *end)
{
	struct avm_pa_match_info *next;

	next = *info;
	while (next != end && next->type != type) {
		next += 1;
	}
	if (next == end && next->type != type)
		return 0;
	*info = next;
	return 1;
}

static int hwpa_blog_probe_session(struct avm_pa_session *s, struct sk_buff *skb)
{
	avm_pid_handle ig, eg;
	struct avm_pa_blog_hwinfo *hw;
	int phytype;
	u8 ipproto;

	if (s->negress != 1) {
		pr_debug("notsup: %d egress\n", s->negress);
		return AVM_HW_PROBE_NOTSUP;
	}

	ig = s->ingress_pid_handle;
	hw = (struct avm_pa_blog_hwinfo *) avm_pa_pid_get_hwinfo(ig);
	if (!hw) {
		pr_debug("err: ingress hwinfo missing\n");
		return AVM_HW_PROBE_ERR;
	}

	eg = avm_pa_first_egress(s)->pid_handle;
	hw = (struct avm_pa_blog_hwinfo *) avm_pa_pid_get_hwinfo(eg);
	if (!hw) {
		pr_debug("err: egress hwinfo missing\n");
		return AVM_HW_PROBE_ERR;
	}

	/* For now, only TCP and UDP are offloaded. There seems to be some
	 * support for ESP but more testing is needed.
	 */
	ipproto = AVM_PA_PKTTYPE_IPPROTO(s->ingress.pkttype);
	if (ipproto != IPPROTO_TCP && ipproto != IPPROTO_UDP) {
		pr_debug("notsup: non-TCP/UDP\n");
		return AVM_HW_PROBE_NOTSUP;
	}

#define BAD_ENCAP(t) (t&~(AVM_PA_PKTTYPE_PROTO_MASK|AVM_PA_PKTTYPE_IP_MASK|AVM_PA_PKTTYPE_IPENCAP_MASK))
	/* For now, only IP encap (e.g. ds-lite) is supported, but not GRE.
	 * Does HW even support GRE?
	 *
	 * MAP-T passes this check as well, CPA tested that a while ago.
	 */
	if (BAD_ENCAP(s->ingress.pkttype)) {
		pr_debug("notsup: bad ingress encap %x\n", s->ingress.pkttype);
		return AVM_HW_PROBE_NOTSUP;
	}
	if (BAD_ENCAP(avm_pa_first_egress(s)->match.pkttype)) {
		pr_debug("notsup: bad egress encap %x\n", avm_pa_first_egress(s)->match.pkttype);
		return AVM_HW_PROBE_NOTSUP;
	}

	/* Can't do proper HW-QoS. Normally we live with it but for DSL
	 * upstream we handle traffic solely in software for better QoS.
	 */
	phytype = BLOG_GET_PHYTYPE(netdev_path_get_hw_port_type(hw->dev));
	if (phytype == BLOG_XTMPHY) {
		pr_debug("notsup: dsl uplink\n");
		return AVM_HW_PROBE_NOTSUP;
	}

	if (s->ingress.casttype == AVM_PA_IS_MULTICAST) {
		pr_debug("notsup: multicast\n");
		return AVM_HW_PROBE_NOTSUP;
	}

	/* flow cache needs blog to do anything useful.
	 *
	 * As we require a blog anyway we also use it ourselves.
	 *
	 * Note that AVM_HW_PROBE_BYPASS is returned. This instructs avm_pa core
	 * to discard the the session entirely, allowing for future slow path
	 * packets to allocate a blog (we are not called again for the same
	 * session when returning AVM_HW_PROBE_NOTSUP).
	 */
	if (!skb->blog_p) {
		pr_debug("bypass: blog_p is NULL\n");
		return AVM_HW_PROBE_BYPASS;
	}

	if (!skb->blog_p->ct_count && !skb->blog_p->fdb[BLOG_PARAM1_DSTFDB]) {
		/* For bsessions we remember the fdb, because that's what
		 * flow cache attaches to. This mostly concerns wifi<->wifi/lan traffic.
		 * Other layer2 traffic ("nqos bridge") will not be accelerated this way,
		 * but use the avm_pa fast path.
		 */
		pr_debug("bypass: no ct and no fdb\n");
		return AVM_HW_PROBE_BYPASS;
	}

	if (skb->blog_p->ct_count) {
		/* We need nf_conn as well (at least for now) for any offloading.
		 * conntrack allocation doesn't always align with avm_pa's
		 * add_session call so defer avm_pa session learing.
		 */
		if (!skb_nfct(skb)) {
			pr_debug("notsup: no nf_conn\n");
			return AVM_HW_PROBE_NOTSUP;
		}
	} else if (skb->blog_p->fdb[BLOG_PARAM1_DSTFDB]) {
		/* generic_ct does not apply for bridge sessions and breaks
		 * assumptions in the other callbacks.
		 */
		if (s->generic_ct) {
			pr_debug("notsup: bridged but generic_ct\n");
			return AVM_HW_PROBE_NOTSUP;
		}
	}

	return AVM_HW_PROBE_OK;
}

static int hwpa_blog_remove_session(struct avm_pa_session *avm_session)
{
	/* hwpa_blog_probe_session doesn't do anything yet that has to be cleaned up */
	return AVM_HW_REM_OK;
}

static void setup_flow_ident(struct avm_pa_session *s, struct flow_ident *id);

static int hwpa_blog_bind_session(struct avm_pa_session *s, struct sk_buff *skb)
{
	struct avm_pa_egress *eg = avm_pa_first_egress(s);
	struct flow_cookie *p;

	p = alloc_cookie(GFP_ATOMIC);
	if (!p)
		return AVM_HW_BIND_ERR;

	/* prepare flow_cookie for fc_flush_params */
	memset(&p->params, 0, sizeof(p->params));
	setup_flow_ident(s, &p->id);
	p->id.hash = skb->blog_p->hash;
	p->next_stats = jiffies + s->timeout - HZ;
	p->use = 1;

	/* From probe_session follows:
	 * the session is conntrack based (blog_p->ct_count) or
	 * fdb-based (blog_p->fdb[BLOG_PARAM1_DSTFDB]).
	 *
	 * And if it's conntrack-based, we ensured that there is also a generic ct
	 * (and vice-versa, that fdb-based sessions do not have a generic ct).
	 *
	 * Therefore: If the session has a generic_ct, the hw_session pointer is a
	 * nf_conn, otherwise an fdb. This is what we install here and referenced
	 * by the other callbacks.
	 */

	if (s->generic_ct) {
		struct nf_conn *ct = (struct nf_conn *) skb_nfct(skb);
		/* blog will associate the nf_conn with the flow. Therefore we may use
		 * the nf_conn to act upon the flow later on, to remove the session or
		 * retrieve stats.
		 */
		nf_conntrack_get(&ct->ct_general);
		/* Caveat!
		 * we store the raw version which codes the ct info into the last
		 * couple of bits of the pointer. this is needed to get the direction
		 * later on, when there's no skb to look into. users therefore need
		 * to make sure to bitwise AND NFCT_PTRMASK before dereferencing it.
		 */
		p->nfct = skb->_nfct;
	} else {
		struct net_bridge_fdb_entry *fdb = skb->blog_p->fdb[BLOG_PARAM1_DSTFDB];

		p->fdb = fdb;
	};
	avm_pa_set_hw_session(s, p);

	/* This will be checked by blog_emit() further down the road, allowing for offload */
	skb->blog_p->avm_flags |= AVM_PA_BLOG_F_ALLOW;
	skb->blog_p->avm_mtu = min((int)eg->mtu, 0x7ff);

	if (AVM_PA_PKTTYPE_IPENCAP_VERSION(eg->match.pkttype)) {
		/* IP encap on egress. HW expects the mtu based on the inner layer */
		skb->blog_p->avm_mtu -= s->mod.push_encap_len;
	}


	return AVM_HW_BIND_OK;
}

static void setup_flow_ident(struct avm_pa_session *s, struct flow_ident *id)
{
	u16 pkttype = s->ingress.pkttype;
	struct avm_pa_pkt_match *ingress = &s->ingress;
	struct avm_pa_match_info *info = &ingress->match[0];
	struct avm_pa_match_info *last = &ingress->match[ingress->nmatch-1];
	struct avm_pa_blog_hwinfo *hw;
	struct iphdr *iph;
	struct ipv6hdr *ip6h;
	__be16 *ports;

	hw = (struct avm_pa_blog_hwinfo *) avm_pa_pid_get_hwinfo(s->ingress_pid_handle);

	memset(id, 0, sizeof(*id));
	id->pkttype = s->ingress.pkttype;
	id->rx_dev = hw->dev;

	if ((pkttype&AVM_PA_PKTTYPE_IP_MASK) == AVM_PA_PKTTYPE_IPV4) {
		if (!skip_to(AVM_PA_IPV4, &info, last))
			return;

		iph = (struct iphdr *) (HDRCOPY(ingress)+info->offset);
		id->ip4.src = iph->saddr;
		id->ip4.dst = iph->daddr;
		id->ip4.protocol = iph->protocol;
	} else if ((pkttype&AVM_PA_PKTTYPE_IP_MASK) == AVM_PA_PKTTYPE_IPV6) {
		if (!skip_to(AVM_PA_IPV6, &info, last))
			return;

		ip6h = (struct ipv6hdr *) (HDRCOPY(ingress)+info->offset);
		memcpy(&id->ip6.src, &ip6h->saddr, sizeof(struct in6_addr));
		memcpy(&id->ip6.dst, &ip6h->daddr, sizeof(struct in6_addr));
		id->ip6.nexthdr = ip6h->nexthdr;
	} else {
		return;
	}

	/* Invariant: We only offload TCP and UDP, thus ports are matched. */
	if (skip_to(AVM_PA_PORTS, &info, last)) {
		ports = (__be16 *) (HDRCOPY(ingress)+info->offset);
		id->ports.src = ports[0];
		id->ports.dst = ports[1];
	}
}

static int match_flow(struct flow_ident *id, const Blog_t *const blog_p)
{
	if (id->hash != blog_p->hash)
		return 0;

	if (id->rx_dev != blog_p->rx_dev_p)
		return 0;

	if ((id->pkttype&AVM_PA_PKTTYPE_IP_MASK) == AVM_PA_PKTTYPE_IPV6) {
		if (blog_p->key.protocol != id->ip6.nexthdr)
			return 0;
		if (blog_p->tupleV6.port.source != id->ports.src)
			return 0;
		if (blog_p->tupleV6.port.dest != id->ports.dst)
			return 0;
		if (memcmp(&blog_p->tupleV6.saddr, &id->ip6.src, sizeof(struct in6_addr)))
			return 0;
		if (memcmp(&blog_p->tupleV6.daddr, &id->ip6.dst, sizeof(struct in6_addr)))
			return 0;

		return 1;
	} else {
		if (blog_p->key.protocol != id->ip4.protocol)
			return 0;
		if (blog_p->rx.tuple.port.source != id->ports.src)
			return 0;
		if (blog_p->rx.tuple.port.dest != id->ports.dst)
			return 0;
		if (blog_p->rx.tuple.saddr != id->ip4.src)
			return 0;
		if (blog_p->rx.tuple.daddr != id->ip4.dst)
			return 0;

		return 1;
	}

	return 0;
}

static int flush_cb(void *data, const Blog_t *const blog_p)
{
	struct flow_cookie *p = data;

	return match_flow(&p->id, blog_p);
}

static int hwpa_blog_unbind_session(struct avm_pa_session *s)
{
	struct nf_conn *ct;
	struct flow_cookie *p = avm_pa_get_hw_session(s);

	blog_lock();
	if (s->generic_ct) {
		unsigned long dir;

		ct = (struct nf_conn *) (p->nfct & NFCT_PTRMASK);
		dir = CTINFO2DIR(p->nfct & NFCT_INFOMASK);

		if (ct->bcm_ext.blog_key[dir] != BLOG_KEY_FC_INVALID) {
			uint32_t orig_key = (uint32_t)ct->bcm_ext.blog_key[IP_CT_DIR_ORIGINAL];
			uint32_t reply_key = (uint32_t)ct->bcm_ext.blog_key[IP_CT_DIR_REPLY];
			/* Indicate DESTROY_FLOWTRACK to have fcache/blog remove their refs to the
			 * nf_conn. Following that we can remove our own ref.
			 */
			blog_notify(DESTROY_FLOWTRACK, (void*)ct,
			            dir == IP_CT_DIR_ORIGINAL ? orig_key : BLOG_KEY_FC_INVALID,
			            dir == IP_CT_DIR_REPLY ? reply_key : BLOG_KEY_FC_INVALID);
		}
	} else {
		BlogFlushParams_t params = {0};

		/* Not documented but works and I don't know how to flush sessions
		 * without nf_conntrack. But this the better method for flushing
		 * anyway. Should consider it for routing traffic too but there
		 * are additional complications due to tunnel traffic.
		 *
		 * See grand comment in hwpa_blog_session_stats() for more insights about
		 * fc_flush_params(). We use the _SYNC variant here as we're only called
		 * once per session, at its destruction.
		 */
		params.flush_meta = 1;
		/* flush_dev and deid are required although the callback doesn't need them. */
		params.flush_dev = 1;
		params.devid = p->id.rx_dev->ifindex;
		params.metadata_p = p;
		params.func_p = flush_cb;

		fc_flush_params(BLOG_NOTIFY_API_SYNC, &params, NULL, NULL);
	}
	blog_unlock();

	if (s->generic_ct)
		nf_conntrack_put(&ct->ct_general);

	spin_lock(&cookie_lock);
	if (--p->use == 0)
		free_cookie(p);
	spin_unlock(&cookie_lock);
	avm_pa_set_hw_session(s, NULL);
	return AVM_HW_UNBIND_OK;
}

static int hwpa_blog_check_session(struct avm_pa_session *s)
{
	struct flow_cookie *p = avm_pa_get_hw_session(s);

	if (s->generic_ct) {
		struct nf_conn *ct;
		unsigned long dir;

		ct = (struct nf_conn *) (p->nfct & NFCT_PTRMASK);
		dir = CTINFO2DIR(p->nfct & NFCT_INFOMASK);

		if (ct->bcm_ext.blog_key[dir] == BLOG_KEY_FC_INVALID)
			return AVM_HW_CHK_FLUSH;
	} else {
		/* Normally, FDBs are invalided beforehand (and any avm_pa session
		 * is flushed as a side effect) so this shouldn't happen often.
		 */
		if (p->fdb->blog_fdb_key == BLOG_FDB_KEY_INVALID)
			return AVM_HW_CHK_FLUSH;
	}

	return AVM_HW_CHK_OK;
}

static int check_cb(void *data, const Blog_t *const blog_p)
{
	struct flow_cookie *p = data;

	if (match_flow(&p->id, blog_p))
		p->matches++;

	return 0;
}

static void gone_cb(void *data)
{
	struct flow_cookie *p = data;

	spin_lock_bh(&cookie_lock);
	if (!p->matches)
		p->gone = 1;

	if (--p->use == 0)
		free_cookie(p);
	spin_unlock_bh(&cookie_lock);
}

static int hwpa_blog_session_stats(struct avm_pa_session *s, struct avm_pa_session_hw_stats *stats)
{
	struct flow_cookie *p = avm_pa_get_hw_session(s);

	if (!p) /* already unbound */
		return AVM_HW_STAT_OK;

	if (s->generic_ct) {
		BlogFcStats_t fcstats;
		struct nf_conn *ct;
		unsigned long dir;

		ct = (struct nf_conn *) (p->nfct & NFCT_PTRMASK);
		dir = CTINFO2DIR(p->nfct & NFCT_INFOMASK);

		if (blog_ct_get_stats(ct, ct->bcm_ext.blog_key[dir], dir, &fcstats) == 0) {
			bool progress = (fcstats.rx_packets - stats->pkts) > 0;

			if (progress) {
				stats->pkts = fcstats.rx_packets;
				stats->bytes = fcstats.rx_bytes;

				return AVM_HW_STAT_OK;
			}
		}
	} else {
		int gone, check;
		/* We re-use the flush mechanism here, just to check for existing flows
		 * (and we do not actually flush). check_cb just marks matches.
		 * gone_cb marks "gone" in case of no matches.
		 *
		 * If we would test only for the validity of the fdb, sessions would
		 * life for too long (never timeout as long as the fdb is valid -- which
		 * can be forever) which may even risk running out of sessions.
		 *
		 * The async part of fc_flush_params() runs on the fc_evt kernel thread
		 * and causes excessive cpu load. And while it runs it owns the blog_lock.
		 *
		 * Any other code that has to get that lock is heavily contended.
		 * And since we're called from a timer here, repeatedly, this can
		 * cause watchdog timeouts and other weird effects (see JZ-131499).
		 *
		 * Thus, we use the _ASYNC variant and even put a limit (see below) on
		 * that, in order to avoid contention. The limit also helps to reduce the
		 * cpu load on the fc_evt kernel thread (it couldn't handle all requested
		 * calls if there're many sessions). The limit is designed such
		 * that fc_flush_params() is called shortly before the session timeout,
		 * so that we hopefully find about existing flows just in time.
		 */
		spin_lock(&cookie_lock);
		gone = p->gone;
		/* Don't call fc_flush_params() if fc entry gone already or if previous
		 * call is still in-flight. Apart from that there's a minimum time
		 * between calls to avoid overloading the fc_evt thread. */
		check = !gone && p->use == 1 && time_after(jiffies, p->next_stats);
		if (check)
			p->use++;
		spin_unlock(&cookie_lock);

		if (check) {
			/* gone is clear, therefore we will return AVM_HW_STAT_HIT,
			 * which causes avm_pa to extend the session timeout. Thus
			 * we set p->next_stats to (just before) the upcoming timeout.
			 */
			p->next_stats = s->endtime + s->timeout - HZ;

			p->params.flush_meta = 1;
			/* flush_dev and deid are required although the callback doesn't need them. */
			p->params.flush_dev = 1;
			p->params.devid = p->id.rx_dev->ifindex;
			p->params.metadata_p = p;
			p->params.func_p = check_cb;

			p->matches = 0;
			blog_lock();
			fc_flush_params(BLOG_NOTIFY_API_ASYNC, &p->params, gone_cb, p);
			blog_unlock();
		}

		if (!gone) {
			/* p->gone is updated by gone_cb once in a while */
			return AVM_HW_STAT_HIT;
		}
	}

	return AVM_HW_STAT_OK;
}

static int ret0(avm_pid_handle pid_handle)
{
	return 0;
}

static struct avm_hardware_pa hwpa_blog_ops = {
	.flags = AVM_HW_F_NO_BSESSION,
	.probe_session = hwpa_blog_probe_session,
	.remove_session = hwpa_blog_remove_session,
	.bind_session = hwpa_blog_bind_session,
	.unbind_session = hwpa_blog_unbind_session,
	.check_session = hwpa_blog_check_session,
	.session_stats = hwpa_blog_session_stats,

	.alloc_rx_channel = ret0,
	.free_rx_channel = ret0,
};

static int pa_notifier_event(struct notifier_block *notifier,
                             unsigned long event, void *ptr)
{
	struct net_device *dev = netdev_notifier_info_to_dev((const struct netdev_notifier_info *) ptr);
	struct avm_pa_blog_hwinfo hwinfo = {0};

	switch (event) {
	case NETDEV_REGISTER:
		/* This assumes all netdevs that are eligible for offloading
		 * call avm_pa_*_register() before netdev registration. The assumption
		 * was validated for enet, xtm and wifi devices (by moving the code
		 * around as needed...).
		 */
		if (AVM_PA_DEVINFO(dev)->pid_handle) {
			int phytype = BLOG_GET_PHYTYPE(netdev_path_get_hw_port_type(dev));

			switch(phytype) {
			case BLOG_XTMPHY:
			case BLOG_ENETPHY:
			case BLOG_WLANPHY:
				hwinfo.dev = dev;
				avm_pa_pid_set_hwinfo2(AVM_PA_DEVINFO(dev)->pid_handle,
					(struct avm_pa_pid_hwinfo *) &hwinfo, sizeof(hwinfo), GFP_KERNEL);
				break;
			default:
				pr_info("netdev %s: unsupported type %d",
				        dev->name, phytype);
			}
		}
		break;
	case NETDEV_UNREGISTER:
		if (AVM_PA_DEVINFO(dev)->pid_handle)
			avm_pa_pid_set_hwinfo2(AVM_PA_DEVINFO(dev)->pid_handle, NULL, 0, GFP_KERNEL);
		break;
	}

	return NOTIFY_DONE;
}

static struct notifier_block pa_netdev_notify = {
	.notifier_call = pa_notifier_event,
};

static void get_flush_fn(struct work_struct *work)
{
	int err;

	/* This is exported from a (proprietary) module (pktflow), i.e. we cannot
	 * call it directly if built-in or loaded before that module.
	 */
	fc_flush_params = (fc_flush_params_fn) kallsyms_lookup_name("fc_flush_params");
	if (!fc_flush_params) {
		schedule_delayed_work((struct delayed_work *) work, 5*HZ);
		return;
	}

	err = avm_pa_register_hardware_pa(&hwpa_blog_ops);
	/* Registering alone does not change existing sessions. Flush
	 * to allow to move them to HW
	 */
	if (!err)
		avm_pa_flush_sessions();

	register_netdevice_notifier(&pa_netdev_notify);
}

static DECLARE_DELAYED_WORK(flush_fn_work, get_flush_fn);
static int __init hwpa_blog_init_module(void)
{
	cookie_cache = kmem_cache_create("avm_pa_blog_cookie", sizeof(struct flow_cookie), 0, 0, NULL);
	if (!cookie_cache)
		return -ENOMEM;

	if (!schedule_delayed_work(&flush_fn_work, 5*HZ)) {
		kmem_cache_destroy(cookie_cache);
		return -EBUSY;
	}

	return 0;
}

static void __exit hwpa_blog_exit_module(void)
{
	cancel_delayed_work_sync(&flush_fn_work);
	if (fc_flush_params) {
		unregister_netdevice_notifier(&pa_netdev_notify);

		avm_pa_unregister_hardware_pa_sync(&hwpa_blog_ops);
	}
	kmem_cache_destroy(cookie_cache);
}

module_init(hwpa_blog_init_module);
module_exit(hwpa_blog_exit_module);

MODULE_LICENSE("Dual BSD/GPL");
