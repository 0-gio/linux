// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _LINUX_ECNT_NET_SDK_H
#define _LINUX_ECNT_NET_SDK_H
#include <linux/version.h>
#include <uapi/linux/in.h>
#include <uapi/linux/ecnt_in.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <net/sock.h>
#include <net/inet_sock.h>
#include <ecnt_hook/ecnt_hook.h>

#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_VLAN_BIND)
static inline int ecnt_dns_vlanid_store(struct inet_sock *inet, struct sock *sk, struct sk_buff *skb)
{
	if (!inet || !sk || !skb)
		return ECNT_CONTINUE;

	if ((VBIND_DNSPORT == inet->inet_sport) && (sk->lVlanId < VBIND_INVALID_VLANID)) {
		skb->vlan_tags[0] = sk->lVlanId;
		skb->vlan_tag_flag |= VLAN_TAG_FOR_DNS;
	}

	return ECNT_CONTINUE;
}
#endif /*TCSUPPORT_COMPILE*/

#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_QOS)
static inline int ecnt_set_qoshigh_hook(struct sk_buff *skb)
{
	/* set arp packet to first queue */
	skb->mark &= (~QOS_FILTER_MARK);
	skb->mark |= QOS_HH_PRIORITY;
	/* printk("v4 arp packet to first queue.skb->mark is 0x%x\n", skb->mark); */

	return ECNT_CONTINUE;
}
#endif /*TCSUPPORT_COMPILE*/

#endif /*_LINUX_ECNT_NET_SDK_H*/
