/*
################################################################################
#
#  am_pp.c
#  Copyright (C) 2021 Inango Systems Ltd.
#
#  This program is free software; you can redistribute it and/or
#  modify it under the terms of the GNU General Public License
#  as published by the Free Software Foundation; either version 2
#  of the License, or (at your option) any later version.
#
#  This program is distributed in the hope that it will be useful,
#  but WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#  GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software
#  Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
#
################################################################################
*/

/*
  Includes MaxLinear's changes dated: 2021, 2022, 2023.
  Changed portions - Copyright 2021-2023 MaxLinear, Inc.
*/

#include <linux/jiffies.h>

#include "am_pp.h"
#include "datapath.h"

static struct datapath *notify_datapath = NULL;

static struct ovs_acceleration_module_ops _am_ops = {0};
static struct ovs_acceleration_module_ops *am_ops = &_am_ops;

pp_am_status_ret notify_am_id(u32 ufid[PP_AM_MAX_UFID_LENGTH], u32 am_id, u32 *old_am_id, u32 session_timeout);


pp_am_status_ret ovs_acceleration_module_register(struct ovs_acceleration_module_ops *ops)
{
    if (ops == NULL) {
        return PP_AM_GENERIC_FAIL;
    }
    memcpy(am_ops, ops, sizeof(struct ovs_acceleration_module_ops));
    return PP_AM_OK;
}
EXPORT_SYMBOL(ovs_acceleration_module_register);

pp_am_status_ret ovs_acceleration_module_unregister(void)
{
    memset(am_ops, 0, sizeof(struct ovs_acceleration_module_ops));
    return PP_AM_OK;
}
EXPORT_SYMBOL(ovs_acceleration_module_unregister);

pp_am_status_ret ovs_notify_am_id(__u32 ufid[PP_AM_MAX_UFID_LENGTH], __u32 am_id, __u32 *old_am_id, __u32 session_timeout)
{
	return notify_am_id(ufid, am_id, old_am_id, session_timeout);
}
EXPORT_SYMBOL(ovs_notify_am_id);

struct net_device * ovs_get_net_device_rcu(const struct datapath *dp, int port_no)
{
	struct vport *port = ovs_vport_rcu(dp, port_no);
	if (port)
		return port->dev;
	return NULL;
}
EXPORT_SYMBOL(ovs_get_net_device_rcu);
struct net_device * ovs_get_net_device(const struct datapath *dp, int port_no)
{
	struct net_device *net_dev;

	rcu_read_lock();
	net_dev = ovs_get_net_device_rcu(dp, port_no);
	rcu_read_unlock();
	return net_dev;
}
EXPORT_SYMBOL(ovs_get_net_device);

static pp_am_status_ret pp_am_create_session(struct datapath *dp, struct sw_flow *flow, bool proactive_flag)
{
	if (!am_ops->pp_am_create_session)
		return PP_AM_UNDEFINED_FUNCTION;

	return am_ops->pp_am_create_session(dp, flow, proactive_flag);
}

static pp_am_status_ret pp_am_modify_session(struct datapath *dp, struct sw_flow *flow, struct sw_flow_actions *old_acts) {
	if (!am_ops->pp_am_modify_session)
		return PP_AM_UNDEFINED_FUNCTION;

	return am_ops->pp_am_modify_session(dp, flow, old_acts);
}

static pp_am_status_ret pp_am_delete_session(struct sw_flow *flow, struct pp_am_stats *stats_out) {
	if (!am_ops->pp_am_delete_session)
		return PP_AM_UNDEFINED_FUNCTION;

	return am_ops->pp_am_delete_session(flow, stats_out);
}

static pp_am_status_ret pp_am_get_session_stats(__u32 pp_am_id, struct pp_am_stats *stats_out)
{
	if (!am_ops->pp_am_get_session_stats)
		return PP_AM_UNDEFINED_FUNCTION;
	return am_ops->pp_am_get_session_stats(pp_am_id, stats_out);
}

static pp_am_status_ret pp_am_skb_preprocess(pp_am_skb_process_action action, __u32 ufid[4], __u32 pp_am_id, struct sk_buff *skb) {
	if (!am_ops->pp_am_skb_preprocess)
		return PP_AM_UNDEFINED_FUNCTION;
	return am_ops->pp_am_skb_preprocess(action, ufid, pp_am_id, skb);
}

static pp_am_status_ret pp_am_skb_postprocess(pp_am_skb_process_action action, void *data, __u32 ufid[4], __u32 pp_am_id, struct sk_buff *skb) {
	if (!am_ops->pp_am_skb_postprocess)
		return PP_AM_UNDEFINED_FUNCTION;
	return am_ops->pp_am_skb_postprocess(action, data, ufid, pp_am_id, skb);
}

int am_port_event(pp_am_port_event_type type, struct pp_am_multicast_event_msg *msg) {
	if (!am_ops->pp_am_port_event)
		return PP_AM_UNDEFINED_FUNCTION;
	return am_ops->pp_am_port_event(type, msg);
}

static bool pp_am_can_accelerate_ports(const unsigned int *ports, const size_t ports_len)
{
	if (!am_ops->pp_am_can_accelerate_ports)
		return false;
	return am_ops->pp_am_can_accelerate_ports(ports, ports_len);
}

static void init_flow_am_stats(struct sw_flow *flow)
{
	flow->am_stats.last_used = get_jiffies_64();
}

static void update_flow_am_stats(struct sw_flow *flow, struct pp_am_stats *stats)
{
	flow->am_stats.packets = stats->packets;
	flow->am_stats.bytes = stats->bytes;
	flow->am_stats.last_used = stats->last_used;
}

static bool check_acceleration_possibility(struct datapath *dp, struct sw_flow *flow)
{
	const struct nlattr *a;
	int rem;
	unsigned int ports[PP_AM_ALL_PORTS_MAX] = {0};
	size_t ports_len = 0;
	struct vport *port;
	flow->local = 0;

	for (a = flow->sf_acts->actions, rem = flow->sf_acts->actions_len; rem > 0; a = nla_next(a, &rem)) {
		if (nla_type(a) == OVS_ACTION_ATTR_OUTPUT) {
			port = ovs_vport_rcu(dp, nla_get_u32(a));
#ifdef CONFIG_OPENVSWITCH_BRCOMPAT
			if (port && port->type != OVS_VPORT_TYPE_INTERNAL) {
#else
			if (port && port->ops->type != OVS_VPORT_TYPE_INTERNAL) {
#endif
				if (ports_len >= PP_AM_EGRESS_PORTS_MAX)
					return false;
				ports[ports_len++] = port->dev->ifindex;
			} else {
				flow->local = 1;
			}
		}
	}

	port = ovs_vport_rcu(dp, flow->key.phy.in_port);
#ifdef CONFIG_OPENVSWITCH_BRCOMPAT
	if (port && port->type != OVS_VPORT_TYPE_INTERNAL)
#else
	if (port && port->ops->type != OVS_VPORT_TYPE_INTERNAL)
#endif
		ports[ports_len++] = port->dev->ifindex;
	else
		flow->local = 1;

	return pp_am_can_accelerate_ports(ports, ports_len);
}

pp_am_status_ret notify_am_id(u32 ufid[PP_AM_MAX_UFID_LENGTH], u32 am_id, u32 *old_am_id, u32 session_timeout)
{
	struct sw_flow *flow = NULL;
	struct sw_flow_id id;

	if (notify_datapath == NULL) {
		return PP_AM_GENERIC_FAIL;
	}
	
	id.ufid_len = MAX_UFID_LENGTH;
	memcpy(&id.ufid, ufid, MAX_UFID_LENGTH);

	flow = ovs_flow_tbl_lookup_ufid(&notify_datapath->table, &id);
	if (flow == NULL) {
		return PP_AM_GENERIC_FAIL;
	}
	if (old_am_id) {
		*old_am_id = flow->pp_am_id;
	}
	flow->pp_am_id = am_id;
	flow->session_timeout = session_timeout * 1000;

	return PP_AM_OK;
}

int am_create_session(struct datapath *dp, struct sw_flow *flow, bool proactive_flag)
{
	int err;

	if (!dp || !flow)
		return -EINVAL;

	flow->acl_state = NOT_ACCELERATE;
	flow->is_proactive = 0;

	notify_datapath = dp;

	if (check_acceleration_possibility(dp, flow))
		err = pp_am_create_session(dp, flow, proactive_flag);
	else
		err = PP_AM_UNSUPPORTED_PARAM;

	if (err == PP_AM_OK) {
		flow->acl_state = ACCELERATED;
		flow->is_proactive = proactive_flag;
	}
	else if (err == PP_AM_UNSUPPORTED_PARAM)
		flow->acl_state = UNSUPPORTED;

	if (proactive_flag)
		init_flow_am_stats(flow);

	return err;
}

int am_mod_session(struct datapath *dp, struct sw_flow *flow, struct sw_flow_actions *old_acts)
{
	int err;

	if (!dp || !flow)
		return -EINVAL;

	if (flow->acl_state == NOT_ACCELERATE || flow->acl_state == UNSUPPORTED)
		// TODO need to understand proactive flag
		return am_create_session(dp, flow, false);

	if (err && flow->is_proactive) {
		printk(KERN_INFO "am_mod_session: flow is proactive and we failed to translate session: pp_am_id=%u\n", flow->pp_am_id);
		err = PP_AM_UNSUPPORTED_PARAM;
	}
	else if (check_acceleration_possibility(dp, flow)) {
		err = pp_am_modify_session(dp, flow, old_acts);
	}
	else {
		err = PP_AM_UNSUPPORTED_PARAM;
	}

	if (err == PP_AM_OK) {
		flow->acl_state = ACCELERATED;
	}
	else {
		am_remove_session(flow);
		if (err == PP_AM_UNSUPPORTED_PARAM) {
			flow->acl_state = UNSUPPORTED;
		}
		else {
			flow->acl_state = NOT_ACCELERATE;
		}
	}

	return err;
}

int am_remove_session(struct sw_flow *flow)
{
	struct pp_am_stats response;
	int err = PP_AM_OK;

	if (!flow)
		return -EINVAL;

	if (flow->acl_state != ACCELERATED) {
		return err;
	}

	if (notify_datapath == NULL)
		return -EINVAL;

	memset(&response, 0, sizeof(struct pp_am_stats));

	err = pp_am_delete_session(flow, &response);

	flow->acl_state = REMOVED;

	if (err == PP_AM_OK)
		update_flow_am_stats(flow, &response);

	return err;
}

void am_get_session_stats(const struct sw_flow *flow, struct ovs_flow_stats *stats, unsigned long *used)
{
	struct pp_am_stats response;
	int err = PP_AM_OK;

	if (!stats || !flow || !used)
		return;

	if (flow->acl_state == ACCELERATED) {
		memset(&response, 0, sizeof(struct pp_am_stats));

		err = pp_am_get_session_stats(flow->pp_am_id, &response);

		if (err == PP_AM_OK)
			update_flow_am_stats((struct sw_flow *)flow, &response);
	}

	stats->n_packets += flow->am_stats.packets;
	stats->n_bytes += flow->am_stats.bytes;
	if (!*used || time_after(flow->am_stats.last_used, *used)) {
			*used = flow->am_stats.last_used;
	}
}

void am_skb_preprocessing(pp_am_skb_process_action action, struct sw_flow *flow/*const struct sw_flow_id *ufid*/, struct sk_buff *skb)
{
	if (!flow || !skb)
		return;

	if (flow->acl_state != ACCELERATED)
		return;

	pp_am_skb_preprocess(action, (u32 *)flow->id.ufid/*ufid->ufid*/, flow->pp_am_id, skb);
}

void am_skb_postprocessing(pp_am_skb_process_action action, struct sw_flow *flow/*const struct sw_flow_id *ufid*/, struct sk_buff *skb)
{
	if (!flow || !skb)
		return;

	if (flow->acl_state != ACCELERATED && action != PP_AM_SET_SKIP)
		return;

	pp_am_skb_postprocess(action, NULL, (u32 *)flow->id.ufid/*ufid->ufid*/, flow->pp_am_id, skb);
}

void am_skb_postprocessing_ext(pp_am_skb_process_action action, struct sw_flow *flow, struct sk_buff *skb, void *data)
{
	if (!flow || !skb)
		return;

	if (flow->acl_state != ACCELERATED && action != PP_AM_SET_SKIP)
		return;

	pp_am_skb_postprocess(action, data, (u32 *)flow->id.ufid, flow->pp_am_id, skb);
}
