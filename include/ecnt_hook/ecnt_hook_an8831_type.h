// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AN8831_TYPE_H_
#define _ECNT_HOOK_AN8831_TYPE_H_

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

#define NEW_8831_HOOK 0

#if NEW_8831_HOOK == 1

typedef enum {
	AN8831_FUNCTION_LINK_RATE = 0,
	AN8831_FUNCTION_AN_RESTART = 1,
	AN8831_FUNCTION_LINK_STATUS = 2,
	AN8831_FUNCTION_REPORT_MAC_CNT = 3, //
	AN8831_FUNCTION_MAX_NUM,
} AN8831_HookFunction_t;

/*
 * speed_index: 2 means 10Gbps,3 means 5Gbps,4 means 2.5Gbps,5 means 1Gbps,6 means 100Mbps
 *              0 means link down.
 * duplex: 1 means full_duplex, 0 means half_duplex.
 */
typedef struct ECNT_AN8831_Data {
	AN8831_HookFunction_t function_id;
	int retValue;
	unsigned int serdes_id;
	unsigned long long drop_cnt; //
	unsigned long long rx_cnt; //
	union {
		struct {
			unsigned int speed_index;
			unsigned int duplex;
			unsigned int link_status;
		} link_info;
	} an8831_private;
} ECNT_AN8831_Data_s;

#else

typedef enum {
	AN8831_FUNCTION_LINK_RATE = 0,
	AN8831_FUNCTION_AN_RESTART = 1,
	AN8831_FUNCTION_LINK_STATUS = 2,
	AN8831_FUNCTION_MAX_NUM,
} AN8831_HookFunction_t;

/*
 * speed_index: 2 means 10Gbps,3 means 5Gbps,4 means 2.5Gbps,5 means 1Gbps,6 means 100Mbps
 *              0 means link down.
 * duplex: 1 means full_duplex, 0 means half_duplex.
 */
typedef struct ECNT_AN8831_Data {
	AN8831_HookFunction_t function_id;
	int retValue;
	unsigned int serdes_id;
	union {
		struct {
			unsigned int speed_index;
			unsigned int duplex;
			unsigned int link_status;
		} link_info;
	} an8831_private;
} ECNT_AN8831_Data_s;

#endif

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
typedef int (*an8831_api_op_t)(struct ECNT_AN8831_Data *an8831_data);

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_AN8831_TYPE_H_ */
