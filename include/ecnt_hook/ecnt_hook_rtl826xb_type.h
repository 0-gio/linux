// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025 Unionman Technology Co.,Ltd
 */
#ifndef _ECNT_HOOK_RTL826XB_TYPE_H_
#define _ECNT_HOOK_RTL826XB_TYPE_H_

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
	RTL826XB_FUNCTION_MULTI_POWER_UP = 0,
	RTL826XB_FUNCTION_MULTI_LINK_RATE = 1,
	RTL826XB_FUNCTION_MULTI_LINK_STATUS = 2,
	RTL826XB_FUNCTION_MAX_NUM,
} RTL826XB_HookFunction_t;

/*
 * function_id: Identifies the current operation type,see enum RTL826XB_HookFunction_t
 * retValue:
 * serdes_id: Phy ID in DTS
 * rtl826xb_private: Union for power and link status
 *   - power_up: Power state (1: powered up, 0: powered down)
 *   - link_info: Link status information
 *     - speed_index:
 *     - duplex: Duplex mode (1: full duplex, 0: half duplex)
 *     - autoneg_state: Auto-negotiation state
 *     - link_state: Physical link state
 */
typedef struct ECNT_RTL826XB_Data {
	RTL826XB_HookFunction_t function_id;
	int retValue;
	int serdes_id;
	union {
		unsigned int power_up;
		struct {
			unsigned int speed_index;
			unsigned int duplex;
			bool autoneg_state;
			bool link_state;
		} link_info;
	} rtl826xb_private;
} ECNT_RTL826XB_Data_s;

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
typedef int (*rtl826xb_api_op_t)(struct ECNT_RTL826XB_Data *rtl826xb_data);

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_RTL826XB_TYPE_H_ */
