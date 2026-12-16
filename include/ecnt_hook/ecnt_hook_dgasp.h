// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_DGASP_H
#define __LINUX_ENCT_HOOK_DGASP_H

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
#define xDSL 0
#define xPON 1

typedef enum {
	DGASP_FUNCTION_OPTIMIZE,
	DGASP_FUNCTION_CONFIG_RESET_VALUE,
	DGASP_FUNCTION_MAX_NUM,
} DGASP_HookFunction_t;

typedef struct ECNT_DGASP_Data {
	DGASP_HookFunction_t function_id; /* need put at first item */
	int retValue;

	union {
		int type;
		struct {
			unsigned long int value1;
			unsigned long int value2;
		} reset;
	} dgasp_private;
} ECNT_DGASP_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int DGASP_CONFIG_RESET_VALUE(unsigned long int reset1_value, unsigned long int reset2_value)
{
	ECNT_DGASP_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = DGASP_FUNCTION_CONFIG_RESET_VALUE;
	in_data.dgasp_private.reset.value1 = reset1_value;
	in_data.dgasp_private.reset.value2 = reset2_value;
	in_data.retValue = -1;

	ret = __ECNT_HOOK(ECNT_DGASP, ECNT_DRIVER_API, (struct ecnt_data *)(&in_data));
	if (ret == ECNT_CONTINUE) {
		return in_data.retValue;
	} else {
		return ECNT_HOOK_ERROR;
	}
}

static inline int DGASP_OPTIMIZE_PON(void)
{
	ECNT_DGASP_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = DGASP_FUNCTION_OPTIMIZE;
	in_data.dgasp_private.type = xPON;
	in_data.retValue = -1;

	ret = __ECNT_HOOK(ECNT_DGASP, ECNT_DRIVER_API, (struct ecnt_data *)(&in_data));
	if (ret == ECNT_CONTINUE) {
		return in_data.retValue;
	} else {
		return ECNT_HOOK_ERROR;
	}
}

static inline int DGASP_OPTIMIZE_DSL(void)
{
	ECNT_DGASP_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = DGASP_FUNCTION_OPTIMIZE;
	in_data.dgasp_private.type = xDSL;
	in_data.retValue = -1;

	ret = __ECNT_HOOK(ECNT_DGASP, ECNT_DRIVER_API, (struct ecnt_data *)(&in_data));
	if (ret == ECNT_CONTINUE) {
		return in_data.retValue;
	} else {
		return ECNT_HOOK_ERROR;
	}
}

#endif
