// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AN8831_H_
#define _ECNT_HOOK_AN8831_H_

#include "ecnt_hook_an8831_type.h"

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

#define AEWAN_LAN_MAPPING_FROM_UBOOT 1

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

#if NEW_8831_HOOK == 1
static inline int AN8831_AN_RESTART(uint serdes_id)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.serdes_id = serdes_id;
	in_data.function_id = AN8831_FUNCTION_AN_RESTART;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AN8831_GET_LINK_RATE(uint serdes_id, uint *speed_index, uint *duplex)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.serdes_id = serdes_id;
	in_data.function_id = AN8831_FUNCTION_LINK_RATE;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	*speed_index = in_data.an8831_private.link_info.speed_index;
	*duplex = in_data.an8831_private.link_info.duplex;

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AN8831_GET_LINK_STATUS(uint serdes_id, uint *link_status)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.serdes_id = serdes_id;
	in_data.function_id = AN8831_FUNCTION_LINK_STATUS;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	*link_status = in_data.an8831_private.link_info.link_status;

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AN8831_SET_MAC_CNT(uint serdes_id, unsigned long long mac_drop, unsigned long long mac_rx)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.serdes_id = serdes_id;
	in_data.drop_cnt = mac_drop;
	in_data.rx_cnt = mac_rx;
	in_data.function_id = AN8831_FUNCTION_REPORT_MAC_CNT;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return 0;
}

#else

static inline int AN8831_AN_RESTART(void)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.function_id = AN8831_FUNCTION_AN_RESTART;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AN8831_GET_LINK_RATE(uint *speed_index, uint *duplex)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.function_id = AN8831_FUNCTION_LINK_RATE;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	*speed_index = in_data.an8831_private.link_info.speed_index;
	*duplex = in_data.an8831_private.link_info.duplex;

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AN8831_GET_LINK_STATUS(uint serdes_id, uint *link_status)
{
	int ret = 0;
	ECNT_AN8831_Data_s in_data;
	memset(&in_data, 0, sizeof(ECNT_AN8831_Data_s));

	in_data.serdes_id = serdes_id;
	in_data.function_id = AN8831_FUNCTION_LINK_STATUS;
	ret = __ECNT_HOOK(ECNT_AN8831, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	*link_status = in_data.an8831_private.link_info.link_status;

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}
#endif

#endif /* _ECNT_HOOK_AN8831_H_ */
