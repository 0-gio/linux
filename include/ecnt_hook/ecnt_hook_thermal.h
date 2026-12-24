// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_THERMAL_H
#define _ECNT_HOOK_THERMAL_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <ecnt_hook/ecnt_hook.h>

#include <asm/tc3162/tc3162.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define ECNT_DRIVER_API 0

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

/* Warning: same sequence with function array 'qdma_operation' */
typedef enum {
	THERMAL_FUNCTIONI_GET_T,
	THERMAL_FUNCTION_DEBUG_INFO,
	THERMAL_FUNCTIN_SLT,
	THERMAL_FUNCTION_MAX_NUM,

} THERMAL_HookFunction_t;

typedef struct ECNT_THERMAL_Data {
	THERMAL_HookFunction_t function_id; /* need put at first item */
	int retValue;
	char phy_add;

} ECNT_THERMAL_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

/* uint32 mtEMiiRegRead(uint32 port_num, uint32 dev_num, uint32 reg_num) */
static inline int THERMAL_API_GET_T(uint32 port_num, uint32 dev_num, uint32 reg_num)
{
	ECNT_THERMAL_Data_s in_data;
	int ret = 0;
	in_data.function_id = THERMAL_FUNCTIONI_GET_T;
	ret = __ECNT_HOOK(ECNT_THERMAL_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	return in_data.retValue;
}
/* void ephySLTMode(uint8 port_num, uint16 speed_mode); */
static inline int THERMAL_API_DEBUG_INFO(uint8 port_num, uint16 speed_mode)
{
	ECNT_THERMAL_Data_s in_data;
	int ret = 0;
	in_data.function_id = THERMAL_FUNCTION_DEBUG_INFO;
	ret = __ECNT_HOOK(ECNT_THERMAL_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

static inline int AUTOBENCH_THERMAL_API_CHECK(void)
{
	ECNT_THERMAL_Data_s in_data;
	int ret = 0;

	in_data.function_id = THERMAL_FUNCTIN_SLT;

	ret = __ECNT_HOOK(ECNT_THERMAL_PHY, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);

	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}
#endif /*_ECNT_HOOK_THERMAL_H*/
