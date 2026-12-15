// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_ECNT_EVENT_ETH_H_
#define __UAPI_ECNT_EVENT_ETH_H_

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

typedef enum {
	ECNT_EVENT_ETH_DOWN,
	ECNT_EVENT_ETH_UP,
	ECNT_EVENT_ETH_WAN_DOWN,
	ECNT_EVENT_ETH_WAN_UP,
	ECNT_EVENT_ETH_MAX = 255
} ECNT_EVENT_ETH_SubType_t;

typedef enum {
	LAN1 = 0,
	LAN2,
	LAN3,
	LAN4,
	LAN5,
	LAN6,
	LAN7,
	LAN8,
} LAN_PORT_NUM_t;

typedef enum {
	SPEED_10M = 0,
	SPEED_100M,
	SPEED_1000M,
	SPEED_2500M,
} LAN_LINK_SPEED_t;

typedef enum {
	HALF_DUPLEX = 0,
	FULL_DUPLEX,
} LAN_LINK_DUPLEX_t;

typedef enum {
	ECNT_EVENT_TRAFFICMIRROR_UPDATE,
	ECNT_EVENT_TRAFFICMIRROR_DELETE,
	ECNT_EVENT_TRAFFICMIRROR_DELETE_ALL,
	ECNT_EVENT_TRAFFICMIRROR_MAX = 255
} ECNT_EVENT_MIRROR_SubType_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
struct eth_event_data {
	LAN_PORT_NUM_t lan_port;
	LAN_LINK_SPEED_t link_speed;
	LAN_LINK_DUPLEX_t link_duplex;
};
/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
#endif /* __ECNT_EVENT_ETH_H_ */
