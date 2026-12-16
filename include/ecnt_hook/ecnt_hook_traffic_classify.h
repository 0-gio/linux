// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_TRAFFIC_CLASSIFY_H
#define __LINUX_ENCT_TRAFFIC_CLASSIFY_H
/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <linux/init.h>
#include <linux/skbuff.h>
#include <linux/types.h>
#include <ecnt_hook/ecnt_hook.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define PORT_MASK (0xF)
#define PORT_MASK_OFFSET (0x1)

#define QUQUE_REMARK_MASK (0x7)
#define QUEUE_REMARK_OFFSET (0xB)

#define LIMIT_GROUP_REMARK_MASK (0x3F)
#define LIMIT_GROUP_REMARK_OFFSET (0x5)

#define PRIO_REMARK_MASK (0x7)

#define QUQUE_REMARK_EXIST_OFFSET (0x10)
#define PRIO_REMARK_EXIST_OFFSET (0xF)

#define QUEUE_MARK_MASK (0x0F)
#define QUEUE_FROM_LAN (0x0E)
#define QUEUE_FROM_WAN (0x0F)
#define QUEUE_MAX_NUM (0x8)
#define QUEUE_DSCP_MASK (0x7F0)
#define QUEUE_DSCP_MASK_OFFSET (0x4)

#define SKB_FROM_LAN_MASK (0x1)
#define SKB_FROM_LAN_OFFSET (0x11)

#define BRIDGE_WAN_NAME "nas0"

typedef enum _port_list_ {
	E_ETH_PORT_0 = 0,
	E_ETH_PORT_1 = 1,
	E_ETH_PORT_2 = 2,
	E_ETH_PORT_3 = 3,

	E_WIFI_PORT_0 = 4,
	E_WIFI_PORT_1 = 5,
	E_WIFI_PORT_2 = 6,
	E_WIFI_PORT_3 = 7,

	E_WAN_PORT = 15,
	E_MAX_PORT = 16,
} e_port_list;

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
enum ecnt_traffic_classify_subtype {
	/*Traffic classify control based on Filed*/
	ECNT_TCCBF_SUBTYPE = 0,
};

enum _ecn_forward_drop_ {
	E_ECNT_FORWARD = 0,
	E_ECNT_DROP = 1,
};

typedef struct _traffic_classify_data_s {
	struct sk_buff *skb;
	unsigned char *forward;

} traffic_classify_data_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */
static inline int ECNT_TRAFFIC_CLASSIFY_HOOK(struct sk_buff *_skb, unsigned char *_f)
{
	int ret;
	traffic_classify_data_t data;
	memset(&data, 0, sizeof(data));

	if (NULL != _skb && NULL != _f) {
		data.skb = _skb;
		data.forward = _f;
	} else {
		return 0;
	}

	ret = __ECNT_HOOK(ECNT_TRAFFIC_CLASSIFY, ECNT_TCCBF_SUBTYPE, (struct ecnt_data *)&data);

	return ret;
}

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

#endif
