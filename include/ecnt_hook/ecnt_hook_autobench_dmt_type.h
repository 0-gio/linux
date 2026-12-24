// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AUTOBENCH_DMT_TYPE_H_
#define _ECNT_HOOK_AUTOBENCH_DMT_TYPE_H_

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
#define DMT_LINK_FAIL 1
#define DMT_RATE_SNR_FAIL 2
#define SNR_TIME 30

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */

typedef enum {
	AUTOBENCH_DMT_FUNCTION_INSMOD = 0,
	AUTOBENCH_DMT_FUNCTION_LINKRATE_CHECK,
	AUTOBENCH_DMT_FUNCTION_MAX_NUM
} AUTOBENCH_DMT_HookFunctionID_t;

struct ECNT_AUTOBENCH_DMT_DATA {
	AUTOBENCH_DMT_HookFunctionID_t function_id;
	int retValue;
};

typedef int (*autobench_dmt_op_t)(struct ECNT_AUTOBENCH_DMT_DATA *dmt_data);

#endif
