// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AIR_EN8811_TYPE_H_
#define _ECNT_HOOK_AIR_EN8811_TYPE_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/init.h>
#include <linux/skbuff.h>
#include <linux/net.h>
#include <linux/if.h>
#include <linux/in.h>
#include <linux/in6.h>
#include <linux/wait.h>
#include <linux/list.h>
#include <linux/types.h>
#include <linux/compiler.h>
#include <ecnt_hook/ecnt_hook.h>
#include <modules/eth_global_def.h>

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#ifndef uint8
#define uint8 unsigned char
#endif

#ifndef uint16
#define uint16 unsigned short
#endif

#ifndef uint32
#define uint32 unsigned int
#endif

#define ECNT_DRIVER_API 0

typedef enum {
	AIR_EN8811_FUNCTION_POWER_UP = 0,
	AIR_EN8811_FUNCTION_LINK_RATE = 1,
	AIR_EN8811_FUNCTION_MULTI_POWER_UP = 2,
	AIR_EN8811_FUNCTION_MULTI_LINK_RATE = 3,
	AIR_EN8811_FUNCTION_LINK_STATUS = 4,
	AIR_EN8811_FUNCTION_LED_CONTROL = 5,

	AIR_EN8811_FUNCTION_MULTI_SET_LINK_RATE = 5,
	AIR_EN8811_FUNCTION_MAX_NUM,
} AIR_EN8811_HookFunction_t;

/*
 * speed_index: 2 means 2.5Gbps,3 means 1Gbps,4 means 100Mbps,
 *              0 means link down.
 * duplex: 1 means full_duplex, 0 means half_duplex.
 */
typedef struct ECNT_AIR_EN8811_Data {
	AIR_EN8811_HookFunction_t function_id;
	int retValue;
	unsigned int serdes_id;
	union {
		unsigned int power_up;
		int force_mode;
		struct {
			unsigned int speed_index;
			unsigned int duplex;
			bool autoneg_state;
			bool link_state;
		} link_info;
	} air_en8811_private;
} ECNT_AIR_EN8811_Data_s;

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
typedef int (*air_en8811_api_op_t)(struct ECNT_AIR_EN8811_Data *en8811_data);

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_AIR_EN8811_TYPE_H_ */
