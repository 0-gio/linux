// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_LRO_H
#define __LINUX_ENCT_HOOK_LRO_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

#include <ecnt_hook/ecnt_hook.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

#define ECNT_DRIVER_API 0

/* Warning: same sequence with function array 'qdma_operation' */
typedef enum {
	LRO_FUNCTION_GET_FREE_RING,
	LRO_FUNCTION_MAX_NUM,
} LRO_HookFunction_t;

typedef struct ECNT_LRO_Data {
	LRO_HookFunction_t function_id; /* need put at first item */
	int retValue;

	union {
		struct {
			int ppe_entry_idx;
			int free_ring_idx; /* 0~15 is valid, -1 means get fail. */
		} get_ring;
	} lro_private;
} ECNT_LRO_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline unsigned int LRO_GET_FREE_RING(unsigned int mainType, int ppe_entry_idx)
{
	ECNT_LRO_Data_s in_data;
	int ret = 0;

	in_data.function_id = LRO_FUNCTION_GET_FREE_RING;
	in_data.lro_private.get_ring.ppe_entry_idx = ppe_entry_idx;
	ret = __ECNT_HOOK(mainType, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.lro_private.get_ring.free_ring_idx;
	else
		return ECNT_HOOK_ERROR;
}

#endif
