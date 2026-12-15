// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _LINUX_ECNT_NETFILTER_IPV6_SDK_H
#define _LINUX_ECNT_NETFILTER_IPV6_SDK_H
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <ecnt_hook/ecnt_hook.h>
#include "../ecnt_net_ipv6.h"
#include <linux/netfilter/nf_nat.h>
#include <net/netfilter/nf_nat.h>
#include <linux/version.h>

static inline int ecnt_ip6t_mangle_out_inline_hook(struct sk_buff *skb, const struct net_device *out)
{
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT)
	char if_buf[10];
	int if_index = 0;
#endif /*TCSUPPORT_COMPILE*/

	if (!skb || !out)
		return ECNT_CONTINUE;

#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT)
	memset(if_buf, 0, sizeof(if_buf));

	if (strlen(out->name) > 3)
		strlcpy(if_buf, out->name + 3, sizeof(if_buf));

	if (out->name[0] == 'n' && strlen(if_buf) > 2) {
		if_index = (if_buf[0] - '0') * MAX_PVC_NUM + (if_buf[2] - '0');
		skb->mark |= (if_index + 1) << 16;
	} else if (out->name[0] == 'p') {
		if_index = skip_atoi(if_buf);
		skb->mark |= (if_index + 1) << 16;
	}

#endif /*TCSUPPORT_COMPILE*/

	return ECNT_CONTINUE;
}

#endif /*_LINUX_ECNT_NET_IPV4_SDK_H*/
