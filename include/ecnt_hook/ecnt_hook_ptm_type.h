// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_PTM_TYPE_H_
#define _ECNT_HOOK_PTM_TYPE_H_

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

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */

typedef enum {
	PTM_FUNCTION_AUTOBENCH_LOOPBACK = 0,
	PTM_FUNCTION_MAX_NUM
} PTM_HookFunctionID_t;

struct ECNT_PTM_DATA {
	PTM_HookFunctionID_t function_id;
	int retValue;
};

typedef int (*ptm_op_t)(struct ECNT_PTM_DATA *ptm_data);

#endif
