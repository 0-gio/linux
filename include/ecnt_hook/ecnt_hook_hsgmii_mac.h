// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_HSGMII_MAC_H_
#define _ECNT_HOOK_HSGMII_MAC_H_

#include "ecnt_hook_hsgmii_mac_type.h"

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

#define SKB_FROM_WIFI 0x11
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

static inline int HSGMII_LAN_MAC_RCV_PKT(void *msg_p, uint msg_len, struct sk_buff *skb, uint rx_len)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_RX_PACKET;
	in_data.xsi_private.rx_info.msg_p = msg_p;
	in_data.xsi_private.rx_info.msg_len = msg_len;
	in_data.xsi_private.rx_info.skb = skb;
	in_data.xsi_private.rx_info.rx_len = rx_len;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int XSI_MAC_LOGIC_RESET(uint hsgmii_index)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_SET_MAC_LOGIC_RESET;
	in_data.hsgmii_index = hsgmii_index;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int HSGMII_LAN_MAC_SEND_PKT(struct sk_buff *skb, struct net_device *dev)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_TX_PACKET;
	in_data.xsi_private.tx_info.skb = skb;
	in_data.xsi_private.tx_info.dev = dev;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int HSGMII_LAN_INGRESS_PORT_RATELIMIT(uint hsgmii_index, uint rate, uint mode)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_INGRESS_PORT_RATELIMIT;
	in_data.hsgmii_index = hsgmii_index;
	in_data.xsi_private.rate_cfg.rate = rate;
	in_data.xsi_private.rate_cfg.mode = mode;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int XSI_MAC_MPI_MBI_DISABLE(uint hsgmii_index)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_SET_MAC_MPI_MBI_DISABLE;
	in_data.hsgmii_index = hsgmii_index;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int XSI_MAC_MPI_MBI_ENABLE(uint hsgmii_index)
{
	int ret = 0;
	ECNT_HSGMII_Data_s in_data;

	in_data.function_id = HSGMII_LAN_FUNCTION_SET_MAC_MPI_MBI_ENABLE;
	in_data.hsgmii_index = hsgmii_index;

	ret = __ECNT_HOOK(ECNT_HSGMII_LAN_MAC, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

#endif /* _ECNT_HOOK_XSI_MAC_H_ */
