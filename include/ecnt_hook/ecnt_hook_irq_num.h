// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_IRQ_NUM_H_
#define _ECNT_HOOK_IRQ_NUM_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define ECNT_DRIVER_API 0

typedef enum {
	IRQ_NUM_FUNCTION_GET_DMT = 0,
	IRQ_NUM_FUNCTION_GET_PCM1,
	IRQ_NUM_FUNCTION_GET_PCM2,

	IRQ_NUM_FUNCTION_MAX_NUM,
} IRQ_NUM_HookFunction_t;

struct ECNT_IRQ_NUM_Data {
	IRQ_NUM_HookFunction_t function_id; /* need put at first item */

	int irqNum;
};

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
static inline int IRQ_NUM_API_GET(unsigned int mainType, IRQ_NUM_HookFunction_t function_id, unsigned int *irqNum_p)
{
	struct ECNT_IRQ_NUM_Data in_data;
	int ret = 0;

	in_data.function_id = function_id;
	ret = __ECNT_HOOK(mainType, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	*irqNum_p = in_data.irqNum;

	return ECNT_RETURN;
}

#endif
