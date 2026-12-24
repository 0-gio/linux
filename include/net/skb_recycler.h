/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#ifndef _SKB_RECYCLER_H_
#define _SKB_RECYCLER_H_

#include <linux/skbuff.h>
#include <linux/netdevice.h>

#ifdef CONFIG_AVM_SKB_RECYCLER
void skb_recycler_init(void);
struct sk_buff *napi_alloc_skb_recycler(struct napi_struct *napi, unsigned int length);
#else
void skb_recycler_init(void) { }
struct sk_buff *napi_alloc_skb_recycler(struct napi_struct *napi, unsigned int length)
{
	return NULL;
}
#endif

#endif /* _SKB_RECYCLER_H_ */
