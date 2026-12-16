// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_LDDLA_H
#define __LINUX_ENCT_HOOK_LDDLA_H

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
#define LDDLA_SET_PHY_TRAFFIC_STATUS 0x0100 /* phy_set_traffic_status()*/
#define LDDLA_SET_TRANS_SWITCH_RESET 0x0101 /* phy_set_traffic_status()*/
#define LDDLA_SET_7572_TX_MODE 0x0102 /* AdaptivePon(UINT8 mode) */

/* Get Function */
#define LDDLA_GET_PHY_TRANS_STATUS 0xa001
#define LDDLA_GET_PHY_EN7571_VER 0xa002

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

enum {
	LDDLA_API_TYPE_GET = 0,
	LDDLA_API_TYPE_SET = 1,
};

#define LDDLA_NO_API (-1)
#define LDDLA_SUCCESS (0)
#define LDDLA_FAILURE (1)

enum ECNT_LDDLA_SUBTYPE {
	ECNT_LDDLA_API,
};

typedef enum {
	LDDLA_TRAFFIC_DOWN = 0x0,
	LDDLA_TRAFFIC_UP = 0x1,
} ENUM_lddlaTrafficStatus;

typedef struct
{
	ushort temprature;
	ushort supply_voltage;
	ushort tx_current;
	ushort tx_power;
	ushort rx_power;
} LDDLA_TransParam_T, *PLDDLA_TransParam_T;

typedef struct {
	LDDLA_TransParam_T params;
	uint alarms;
} LDDLA_Trans_Status_t;

typedef struct lddla_api_data_s {
	int api_type; /* [in ]    get or set API      */
	unsigned int cmd_id; /* [in ]    API command ID      */
	int ret; /* [out]    API return value    */

	union { /* [in|out]                     */
		int *data;
		ENUM_lddlaTrafficStatus *traffic_status;
		LDDLA_Trans_Status_t *trasn_status;
		void *raw;
	};
} lddla_api_data_t, *p_lddla_api_data_t;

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

#endif // __LINUX_ENCT_HOOK_PON_PHY_H
