// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _ECNT_HOOK_CPU_POWER_H
#define _ECNT_HOOK_CPU_POWER_H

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

typedef enum {
	CPU_POWER_FUNCTION_UP = 0,
	CPU_POWER_FUNCTION_DOWN,
	CPU_POWER_FUNCTION_GET_IDDQ,
	CPU_POWER_FUNCTION_MAX_NUM
} ECNT_CPU_POWER_Data;

typedef struct ECNT_CPUPOWER_DATA {
	ECNT_CPU_POWER_Data function_id;
	int retValue;
} ECNT_CPU_POWER_Data_s;

ecnt_ret_val ecnt_cpu_power_hook(struct ecnt_data *indata);

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

static inline int TXPOWER_HOOK_CHECK_UP(void)
{
	struct ECNT_CPUPOWER_DATA power_data;
	int ret = 0;

	power_data.function_id = CPU_POWER_FUNCTION_UP;

	ret = __ECNT_HOOK(ECNT_CPU_POWER, ECNT_DRIVER_API, (struct ecnt_data *)&power_data);
	if (ret != ECNT_HOOK_ERROR)
		return power_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int TXPOWER_HOOK_CHECK_DOWN(void)
{
	struct ECNT_CPUPOWER_DATA power_data;
	int ret = 0;

	power_data.function_id = CPU_POWER_FUNCTION_DOWN;

	ret = __ECNT_HOOK(ECNT_CPU_POWER, ECNT_DRIVER_API, (struct ecnt_data *)&power_data);
	if (ret != ECNT_HOOK_ERROR)
		return power_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int TXPOWER_HOOK_GET_IDDQ(void)
{
	struct ECNT_CPUPOWER_DATA power_data;
	int ret = 0;

	power_data.function_id = CPU_POWER_FUNCTION_GET_IDDQ;

	ret = __ECNT_HOOK(ECNT_CPU_POWER, ECNT_DRIVER_API, (struct ecnt_data *)&power_data);

	return power_data.retValue;
}

#endif
