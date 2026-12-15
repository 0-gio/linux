// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_PCIEE_H_
#define _ECNT_HOOK_PCIE_H_

#include "ecnt_hook.h"
#include "ecnt_hook_pcie_type.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 ************************************************************************/

/************************************************************************
 *                  M A C R O S
 ************************************************************************/

/************************************************************************
 *                  D A T A	 T Y P E S
 ************************************************************************/

/************************************************************************
 *                  E X T E R N A L	 D A T A   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
 *                  F U N C T I O N   D E F I N I T I O N S
 ************************************************************************/

/************************************************************************
 *                  P U B L I C   D A T A
 ************************************************************************/

/************************************************************************
 *                  P R I V A T E   D A T A
 ************************************************************************/

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 ************************************************************************/

static inline int PCIE_API_GET_CONFREG(int idx, unsigned int offset, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_CONFREG;
	in_data.idx = idx;
	in_data.conf.off = offset;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	*value = in_data.retValue;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_SET_CONFREG(int idx, unsigned int offset, unsigned int value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_SET_CONFREG;
	in_data.idx = idx;
	in_data.conf.off = offset;
	in_data.conf.val = value;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_GET_ASPM(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_ASPM;
	in_data.idx = idx;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	*value = in_data.retValue;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_SET_ASPM(int idx, unsigned int value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_SET_ASPM;
	in_data.idx = idx;
	in_data.conf.val = value;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_GET_SPEED(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_SPEED;
	in_data.idx = idx;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	*value = in_data.retValue;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_SET_SPEED(int idx, unsigned int value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_SET_SPEED;
	in_data.idx = idx;
	in_data.conf.val = value;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_GET_COUNT(int idx, struct ecnt_pcie_count_data *pcnt)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_COUNT;
	in_data.idx = idx;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	memcpy(pcnt, &in_data.cnt, sizeof(struct ecnt_pcie_count_data));
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_GET_LINKSTATE(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_LINKSTATE;
	in_data.idx = idx;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	*value = in_data.retValue;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_SET_PHY_DBG(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_SET_PHY_DBG;
	in_data.idx = idx;
	in_data.conf.val = *value;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_SET_POWER(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_SET_POWER;
	in_data.idx = idx;
	in_data.conf.val = *value;
	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_AUTOBENCH_LOOPBACK(void)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_FUNCTION_AUTOBENCH_LOOPBACK;

	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int PCIE_API_GET_DEVICEID(int idx, unsigned int *value)
{
	struct ecnt_pcie_data in_data;
	int ret = 0;

	in_data.function_id = PCIE_GET_CHIPID;
	in_data.idx = idx;

	ret = __ECNT_HOOK(ECNT_PCIE, ECNT_PCIE_API, (struct ecnt_data *)&in_data);
	*value = in_data.retValue;
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

#endif /* _ECNT_HOOK_FE_H_ */
