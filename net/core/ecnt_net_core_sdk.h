// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _LINUX_ECNT_NET_CORE_SDK_H
#define _LINUX_ECNT_NET_CORE_SDK_H
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/compiler.h>
#include <linux/time.h>
#include <linux/bug.h>
#include <linux/cache.h>

static inline int ecnt_unregister_netdevice_queue_inline_hook(struct net_device *dev)
{
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT)
#if IS_ENABLED(CONFIG_TCSUPPORT_PORTBIND)
	if (portbind_update_hook) {
		portbind_update_hook(dev, DEL_GROUP);
	}
#endif
#endif /*TCSUPPORT_COMPILE*/

	return ECNT_CONTINUE;
}

static inline int ecnt_sock_init_data_inline_hook(struct socket *sock, struct sock *sk)
{
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_VLAN_TAG)
#ifdef TR143
	sk->lPbit = 8;
#endif
#endif /*TCSUPPORT_COMPILE*/
	return ECNT_CONTINUE;
}

static inline int ecnt_skb_scrub_packet_inline_hook(struct sk_buff *skb)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_VLAN_ACCESS_TRUNK)
	if (skb->dev && (0 == strncmp(skb->dev->name, "veth", 4))) {
		return ECNT_RETURN;
	}
#endif

	return ECNT_CONTINUE;
}

static inline int ecnt_ppp_flags_init_inline_hook(struct net_device *dev)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CT)
#if IS_ENABLED(CONFIG_TCSUPPORT_CT_PPP_ONDEMAND)
	if (NULL != dev)
		dev->ppp_flags = 0;
#endif
#endif

	return ECNT_CONTINUE;
}

#endif /*_LINUX_ECNT_NET_CORE_SDK_H*/
