// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_TOD_GEN_H
#define __LINUX_ENCT_HOOK_TOD_GEN_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

#include <ecnt_hook/ecnt_hook.h>
#include <linux/jiffies.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/* SET function */

#define PON_SET_PHY_START 0x0001 /* phy_start()           */

/* Get Function */

#define PON_GET_PHY_LOS_STATUS 0x8001 /* phy_los_status()         */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

typedef enum ECNT_TOD_GEN_SUBTYPE {
	ECNT_TOD_GEN_HOOK = 0,
} tod_gen_subtype_t;

typedef enum tod_gen_api_type_e {
	XPON_TOD_GEN_GET = 0,
	XPON_TOD_GEN_SET,
} tod_gen_api_type_t;

typedef struct xpon_tod_data_s {
	uint8_t tod_source;
	uint32_t superframe;
	uint16_t sec_H16;
	uint32_t sec_L32;
	uint32_t nanosec;
	uint8_t tod_add_unit_int;
	uint32_t tod_add_unit_nume;
	uint32_t tod_add_unit_deno;
} xpon_tod_data_t;

typedef struct tod_gen_hook_data_s {
	tod_gen_api_type_t api_type;
	xpon_tod_data_t xpon_tod_data;
} tod_gen_hook_data_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

static inline int ECNT_API_XPON_TOD_GEN_SET_HOOK(xpon_tod_data_t tod_data)
{
	tod_gen_hook_data_t data = { 0 };
	data.api_type = XPON_TOD_GEN_SET;
	data.xpon_tod_data = tod_data;

	if (ECNT_HOOK_ERROR == __ECNT_HOOK(ECNT_TOD_GEN, ECNT_TOD_GEN_HOOK, (struct ecnt_data *)&data)) {
		// printk("ECNT_HOOK_ERROR occur. %s:%d\n", __FUNCTION__, __LINE__);
		return -1;
	}

	return 0;
}

#endif // __LINUX_ENCT_HOOK_TOD_GEN_H
