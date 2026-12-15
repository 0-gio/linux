// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _UAPI_ECNT_EVENT_ALINK_H_
#define _UAPI_ECNT_EVENT_ALINK_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************/

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************/
typedef enum {
	ECNT_EVENT_ALINK_INFORM,
	ECNT_EVENT_ALINK_IF3NOTIFY,
	ECNT_EVENT_ALINK_IF6NOTIFY,
	ECNT_EVENT_ALINK_BRIDGE_DEV,
	ECNT_EVENT_ALINK_MAX = 255
} ECNT_EVENT_ALINK_SubType_t;

typedef enum {
	ECNT_EVENT_IF3NOTIFY_START_BRIDGE,
	ECNT_EVENT_IF3NOTIFY_START_APCLI,
	ECNT_EVENT_IF3NOTIFY_START_APCLI_ASSIGN_SUCCESS,
	ECNT_EVENT_IF3NOTIFY_STOP,
	ECNT_EVENT_IF6NOTIFY_START,
	ECNT_EVENT_IF6NOTIFY_STOP,
	ECNT_EVENT_IF_3_6_NOTIFY_MAX = 255
} ECNT_EVENT_ALINK_IF_3_6_NOTIFY_SubType_t;

/************************************************************************
 *                  M A C R O S
 *************************************************************************/
#define ECNT_IF3_EVENT_TYPE_AUTO (0)
#define ECNT_IF3_EVENT_TYPE_FIXED (1)

#define ECNT_EVENT_WANMODE_BRIDGE (0)
#define ECNT_EVENT_WANMODE_ROUTE (1)
#define ECNT_EVENT_ALINK_IF6MODE (2)

#define ECNT_APCLI_SYNC_NONE (0)
#define ECNT_APCLI_SYNC_ALINK (1)
#define ECNT_APCLI_SYNC_USER (2)

#define ECNT_NP_BR_DEV_IPVER_4 (1)
#define ECNT_NP_BR_DEV_IPVER_6 (2)
/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************/
typedef struct _ecnt_alink_inform_data_ {
	char eventType[32];
	int respCode;
	char respCont[64];
} ecnt_alink_inform_data, *p_ecnt_alink_inform_data;

typedef struct _ecnt_alink_if_3_6_notify_data_ {
	int eventType;
	int wanMode;
	int apAutoMode;
	char apUplinkType[24];
	char deviceMAC[16];
	int syncSource;
} ecnt_alink_if_3_6_notify_data, *p_ecnt_alink_if_3_6_notify_data;

typedef struct _ecnt_alink_bridge_dev_data_ {
	int ipversion;
	char ipaddr[40];
	char macaddr[20];
} ecnt_alink_bridge_dev_data, *p_ecnt_alink_bridge_dev_data;

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************/

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
 *                  P U B L I C   D A T A
 *************************************************************************/

/************************************************************************
 *                  P R I V A T E   D A T A
 *************************************************************************/

/************************************************************************
 *                  F U N C T I O N   D E F I N I T I O N S
 *************************************************************************/

#endif
