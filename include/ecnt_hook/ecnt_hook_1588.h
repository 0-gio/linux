// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_PTP_H
#define __LINUX_ENCT_HOOK_PTP_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

#include <linux/skbuff.h>
#include <ecnt_hook/ecnt_hook.h>
#include <asm/tc3162/tc3162.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

#define ECNT_DRIVER_API 0

/* Warning: same sequence with function array 'qdma_operation' */
typedef enum {
	ARHT_1588_NETINF_HW_TSTAMP_CONFIG = 0,
	ARHT_1588_NETINF_HW_TSTAMP_INFO,
	ARHT_1588_FUN_MAX_NUM
} PTP_HookFunc_t;

typedef struct ECNT_PTP_1588_Data {
	PTP_HookFunc_t function_id; /* need put at first item */
	int retValue;

	union {
		struct {
			struct sk_buff *skb;
			uint32 *msg0;
			uint32 *msg1;
		} ptp_check;
		struct {
			struct sk_buff *skb;
		} ptp_tx_tstamp;
		struct {
			struct sk_buff *skb;
			uint32 rxMsg;
		} ptp_rx_tstamp;
		struct {
			struct net_device *netdev;
			struct hwtstamp_config *hwt_cfg;
		} itf_hwtstamp_config;
		struct {
			struct ethtool_ts_info *info;
		} itf_hwtstamp_info;
	} ptp_1588_private;
} ECNT_PTP_1588_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

static inline unsigned int PTP_1588_API_NETINF_HW_TSTAMP_CONFIG(struct net_device *netdev, struct hwtstamp_config *hwt_cfg)
{
	ECNT_PTP_1588_Data_s in_data;
	int ret = 0;

	in_data.function_id = ARHT_1588_NETINF_HW_TSTAMP_CONFIG;
	in_data.ptp_1588_private.itf_hwtstamp_config.netdev = netdev;
	in_data.ptp_1588_private.itf_hwtstamp_config.hwt_cfg = hwt_cfg;

	ret = __ECNT_HOOK(ECNT_PTP_1588, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline unsigned int PTP_1588_API_NETINF_HW_TSTAMP_INFO(struct ethtool_ts_info *info)
{
	ECNT_PTP_1588_Data_s in_data;
	int ret = 0;

	in_data.function_id = ARHT_1588_NETINF_HW_TSTAMP_INFO;
	in_data.ptp_1588_private.itf_hwtstamp_info.info = info;

	ret = __ECNT_HOOK(ECNT_PTP_1588, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

#endif
