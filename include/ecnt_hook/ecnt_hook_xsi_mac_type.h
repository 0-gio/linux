// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_XSI_MAC_TYPE_H_
#define _ECNT_HOOK_XSI_MAC_TYPE_H_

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
	XSI_FUNCTION_RX_PACKET = 0,
	XSI_FUNCTION_GET_PHY_LINK_STATUS,
	XSI_FUNCTION_GET_PHY_MODE,
	XSI_FUNCTION_SET_PHY_MODE,
	XSI_FUNCTION_MAX_NUM,
} XSI_HookFunction_t;

typedef enum {
	XSI_WAN_FUNCTION_IFC_RX_PACKET = 0,
	XSI_WAN_FUNCTION_MAX_NUM,
} XSI_WAN_HookFunction_t;

typedef struct ECNT_XSI_Data {
	XSI_HookFunction_t function_id;
	int retValue;
	union {
		unsigned char mac[6];
		int speedmode;
		struct {
			void *msg_p;
			uint msg_len;
			struct sk_buff *skb;
			uint rx_len;
		} rx_info;
	} xsi_private;
} ECNT_XSI_Data_s;

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
typedef int (*xsi_api_op_t)(struct ECNT_XSI_Data *xsi_data);

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_XSI_MAC_TYPE_H_ */
