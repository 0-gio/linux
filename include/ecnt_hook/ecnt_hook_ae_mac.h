// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AE_MAC_H_
#define _ECNT_HOOK_AE_MAC_H_

#include "ecnt_hook_ae_mac_type.h"

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/
static inline int AE_WAN_MAC_RCV_PKT(void *msg_p, uint msg_len, struct sk_buff *skb, uint rx_len)
{
	int ret = 0;
	ECNT_AE_WAN_Data_s in_data;

	in_data.function_id = AE_WAN_FUNCTION_RX_PACKET;
	in_data.xsi_private.rx_info.msg_p = msg_p;
	in_data.xsi_private.rx_info.msg_len = msg_len;
	in_data.xsi_private.rx_info.skb = skb;
	in_data.xsi_private.rx_info.rx_len = rx_len;

	ret = __ECNT_HOOK(ECNT_AE_WAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

// int AE_WAN_MAC_TX_PKT(void *msg_p, uint msg_len, struct sk_buff *skb, uint tx_len)
static inline int AE_WAN_MAC_TX_PKT(struct sk_buff *skb)
{
	int ret = 0;
	ECNT_AE_WAN_Data_s in_data;

	in_data.function_id = AE_WAN_FUNCTION_TX_PACKET;
	// in_data.xsi_private.rx_info.msg_p = msg_p;
	// in_data.xsi_private.rx_info.msg_len = msg_len;
	in_data.xsi_private.rx_info.skb = skb;
	// in_data.xsi_private.rx_info.rx_len = rx_len;

	ret = __ECNT_HOOK(ECNT_AE_WAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AE_WAN_GET_WAN_SEL(unsigned int *wan_sel)
{
	int ret = 0;
	ECNT_AE_WAN_Data_s in_data;

	memset(&in_data, 0, sizeof(in_data));
	in_data.function_id = AE_WAN_FUNCTION_GET_WAN_SEL;

	ret = __ECNT_HOOK(ECNT_AE_WAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	*wan_sel = in_data.xsi_private.wan_sel;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

#endif /* _ECNT_HOOK_XSI_MAC_H_ */
