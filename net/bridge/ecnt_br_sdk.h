// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _LINUX_ECNT_BR_SDK_H
#define _LINUX_ECNT_BR_SDK_H
#include <linux/kernel.h>
#include <linux/kmemcheck.h>
#include <linux/compiler.h>
#include <linux/time.h>
#include <linux/bug.h>
#include <linux/cache.h>
#include <linux/if_pppox.h>
#include <linux/if_bridge.h>
#include <uapi/linux/ppp_defs.h>
#include <linux/atomic.h>
#include <asm/types.h>
#include <linux/spinlock.h>
#include <linux/net.h>
#include <linux/textsearch.h>
#include <net/checksum.h>
#include <linux/rcupdate.h>
#include <linux/hrtimer.h>
#include <linux/dma-mapping.h>
#include <linux/netdev_features.h>
#include <linux/sched.h>
#include <linux/proc_fs.h>
#include <ecnt_hook/ecnt_hook.h>
#include <ecnt_hook/ecnt_hook_fe.h>
#include <ecnt_hook/ecnt_hook_ppe.h>
#include <ecnt_hook/ecnt_hook_net.h>
#include <linux/igmp.h>
#if IS_ENABLED(CONFIG_IPV6)
#include <net/ipv6.h>
#include <net/mld.h>
#endif
#include <linux/ecnt_in.h>
#include <linux/spinlock.h>
#include "br_private.h"
#include <lan_port/lan_port_info.h>

extern int (*portbind_is_other_bridge_wan_hook)(struct net_device *dev);
extern struct net_device *(*portbind_find_bind_other_bridge_wan_hook)(struct net_device *dev);

static inline int ecnt_br_fdb_other_wan_bridge_inline_hook(struct net_device *dev)
{
	if (portbind_is_other_bridge_wan_hook) {
		if (dev->name[0] != 'n')
			return ECNT_CONTINUE;

		if (portbind_is_other_bridge_wan_hook(dev))
			return ECNT_RETURN;
	}

	return ECNT_CONTINUE;
}

static inline int ecnt_br_other_bridge_portbind_inline_hook(struct sk_buff *skb, struct net_device *dev, bool local_rcv)
{
	struct net_device *other_bridge_wan_dev = NULL;
	struct net_bridge_port *p = NULL;

	if (portbind_find_bind_other_bridge_wan_hook) {
		if ((skb->dev->name[0] != 'e') && (skb->dev->name[0] != 'r'))
			return ECNT_CONTINUE;

		if (!dev || dev->name[0] != 'n')
			return ECNT_CONTINUE;

		other_bridge_wan_dev = portbind_find_bind_other_bridge_wan_hook(skb->dev);
		if (other_bridge_wan_dev == NULL)
			return ECNT_CONTINUE;

		p = br_port_get_rcu(other_bridge_wan_dev);
		if (NULL == p)
			return ECNT_CONTINUE;
		br_forward(p, skb, local_rcv, false);
		return ECNT_RETURN;
	}

	return ECNT_CONTINUE;
}

static inline int ecnt_maybe_deliver_inline_hook(struct net_bridge_port *prev, struct sk_buff *skb)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_PORT_ISOLATION)
	struct net_device *indev = NULL;
	struct net_device *outdev = NULL;

#if IS_ENABLED(CONFIG_TCSUPPORT_ROUTEPOLICY_PRIOR_PORTBIND)
	if (portbind_sw_prior_hook && (portbind_sw_prior_hook(skb) == 1))
#else
	if (portbind_sw_hook && (portbind_sw_hook() == 1))
#endif
	{
		if (skb->dev)
			indev = skb->dev;
		if (prev)
			outdev = prev->dev;

		if ((indev == NULL) ||
		    (outdev == NULL) ||
		    (portbind_check_hook == NULL) ||
		    ((portbind_check_hook) &&
		     portbind_check_hook(indev->name, outdev->name))) {
			if (!checkPacketsDeliver(prev, skb, 1))
				return -1;
		} else {
			if (!checkPacketsDeliver(prev, skb, 0))
				return -1;
		}
	} else {
		if (!checkPacketsDeliver(prev, skb, 1))
			return -1;
	}
#endif

	return 0;
}

#if !IS_ENABLED(CONFIG_TCSUPPORT_ECNT_MAP)
static inline int is_p1905_discovery(struct sk_buff *skb, struct net_device *indev, struct net_device *todev)
{
	unsigned short msg_type;
	unsigned char *data = NULL;
	if (skb->protocol == htons(0x893A)) {
		data = skb->data;
		msg_type = *(unsigned short *)(data + 2);
		if (msg_type == 0) {
			return 1;
		}
	}

	return 0;
}
#endif

static inline int ecnt_br_drop_1905_discovery_hook(struct net_device *indev, struct sk_buff *skb)
{
#if !IS_ENABLED(CONFIG_TCSUPPORT_ECNT_MAP)
	/* drop 1905 discovery packet from lan to lan */
	if ((indev != NULL) && (indev->name[0] == 'e' && skb->dev->name[0] == 'e')) {
		if (is_p1905_discovery(skb, indev, skb->dev)) {
			kfree_skb(skb);
			return 1;
		}
	}
#endif
	return 0;
}

#endif /*_LINUX_ECNT_BR_SDK_H*/
