/* SPDX-License-Identifier: GPL-2.0+ */

#ifndef _RMNET_SKB_RECYCLER_H_
#define _RMNET_SKB_RECYCLER_H_

#include "rmnet_config.h"
#include <linux/skbuff.h>

#ifdef CONFIG_RMNET_SKB_RECYCLER
void rmnet_skb_recycler_init(void);
struct sk_buff *rmnet_skb_recycler_alloc(unsigned int size,
					 struct rmnet_port *port);
#else
void rmnet_skb_recycler_init(void) { }
struct sk_buff *rmnet_skb_recycler_alloc(unsigned int size,
					 struct rmnet_port *port)
{
	return NULL;
}
#endif

#endif /* _RMNET_SKB_RECYCLER_H_ */
