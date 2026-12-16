// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _ECNT_HOOK_VOIP_H
#define _ECNT_HOOK_VOIP_H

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
#define ECNT_DRIVER_SLT 1
#define ECNT_TASK_CPU_OCCUPANCY_CTRL_API 2
#define TCSUPPORT_GET_DISABLE_VOIP_FUNC 1

typedef u64 __nocast cputime_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
typedef enum {
	VOIP_FUNCTION_SLIC_SHUTDOWN,
	VOIP_FUNCTION_POWER_SAVE_MODE,
	VOIP_FUNCTION_MAX_NUM,
} VOIP_HookFunction_t;

typedef struct ECNT_VOIP_Data {
	VOIP_HookFunction_t function_id; /* need put at first item */
	int retValue;

	union {
		int enable;
	};
} ECNT_VOIP_Data_s;

typedef struct ECNT_VOIP_OCCUPANCY_CTRL_Data {
	struct task_struct *pTask;
	cputime_t *uTime;
	cputime_t *sTime;
} ECNT_VOIP_OCCUPANCY_CTRL_Data_s;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int VOIP_API_SLIC_SHUTDOWN(void)
{
	ECNT_VOIP_Data_s in_data;
	int ret = 0;
	in_data.function_id = VOIP_FUNCTION_SLIC_SHUTDOWN;
	ret = __ECNT_HOOK(ECNT_VOIP, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

static inline int VOIP_API_POWER_SAVE_MODE(int enable)
{
	ECNT_VOIP_Data_s in_data;
	int ret = 0;
	in_data.function_id = VOIP_FUNCTION_POWER_SAVE_MODE;
	in_data.enable = enable;

	ret = __ECNT_HOOK(ECNT_VOIP, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

static inline int VOIP_API_PCM_SLT(void)
{
	ECNT_VOIP_Data_s in_data;
	int ret = 0;
	ret = __ECNT_HOOK(ECNT_VOIP, ECNT_DRIVER_SLT, (struct ecnt_data *)&in_data);
	return ret;
}

static inline int VOIP_API_OCCUPANCY_CTRL(struct task_struct *pTask, cputime_t *utime, cputime_t *stime)
{
	ECNT_VOIP_OCCUPANCY_CTRL_Data_s in_data;
	int ret = 0;
	in_data.pTask = pTask;
	in_data.uTime = utime;
	in_data.sTime = stime;
	ret = __ECNT_HOOK(ECNT_VOIP, ECNT_TASK_CPU_OCCUPANCY_CTRL_API, (struct ecnt_data *)&in_data);
	return ret;
}

#endif /*_TCETHERVOIP_HOOK_H*/
