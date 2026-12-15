// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _LINUX_ECNT_VLAN_SDK_H
#define _LINUX_ECNT_VLAN_SDK_H
#include <linux/skbuff.h>

static inline void ecnt_vlan_vxlan_rx(struct sk_buff *skb, struct net_device *orig_dev)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CT)
#if IS_ENABLED(CONFIG_TCSUPPORT_PORTBIND) && IS_ENABLED(CONFIG_TCSUPPORT_VXLAN)
	/* we only check VXLAN interface */
	if (skb->orig_dev && 0 == strncmp(orig_dev->name, "vxlan", 5))
		skb->orig_dev = skb->dev;
#endif
#endif
}

#endif /*_LINUX_ECNT_VLAN_SDK_H*/
