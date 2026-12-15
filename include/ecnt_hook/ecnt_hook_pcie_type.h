// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_PCIE_TYPE_H_
#define _ECNT_HOOK_PCIE_TYPE_H_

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

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
enum {
	ECNT_PCIE_API = 0,
};

typedef enum {
	PCIE_GET_CONFREG = 0,
	PCIE_SET_CONFREG,
	PCIE_GET_ASPM,
	PCIE_SET_ASPM,
	PCIE_GET_SPEED,
	PCIE_SET_SPEED,
	PCIE_GET_COUNT,
	PCIE_GET_LINKSTATE,
	PCIE_FUNCTION_AUTOBENCH_LOOPBACK,
	PCIE_GET_CHIPID,
	PCIE_SET_PHY_DBG,
	PCIE_SET_POWER,
	PCIE_FUNCTION_MAX_NUM,
} PCIE_HookFunctionID_t;

struct ecnt_pcie_conf_data {
	unsigned int off;
	unsigned int val;
};

struct ecnt_pcie_count_data {
	unsigned int err[6];
};

struct ecnt_pcie_data {
	PCIE_HookFunctionID_t function_id;
	int retValue;
	int idx;
	union {
		struct ecnt_pcie_conf_data conf;
		struct ecnt_pcie_count_data cnt;
	};
};

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_QDMA_TYPE_H_ */
