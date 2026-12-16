// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_ECNT_EVENT_SYSTEM_H_
#define __UAPI_ECNT_EVENT_SYSTEM_H_

#ifndef ARHT_UAPI_BOARD_SELECT
# ifdef __KERNEL__
#  define ARHT_UAPI_BOARD_SELECT IS_ENABLED(CONFIG_TCSUPPORT_BOARD_SELECT)
# elif defined(TCSUPPORT_CPU_ARMV8)
#  define ARHT_UAPI_BOARD_SELECT TCSUPPORT_BOARD_SELECT
# else
#  error "please define the TCSUPPORT flags to be able to use this UAPI header"
# endif
#endif

/************************************************************************
 *               I N C L U D E S
 ************************************************************************/
#include <uapi/ecnt_event_global/ecnt_event_serdes.h>
#if ARHT_UAPI_BOARD_SELECT
#include <uapi/ecnt_event_global/ecnt_event_board.h>
#endif
/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 ************************************************************************/

typedef enum {
	ECNT_EVENT_SNMP,
	ECNT_EVENT_WEB_LOGIN,
	ECNT_EVENT_V6_ADDR_TIMEOUT,
	ECNT_EVENT_VRTEST_STOP,
	ECNT_EVENT_VRTEST_START,
	ECNT_EVENT_RAMTEST_STOP,
	ECNT_EVENT_RAMTEST_START,
	ECNT_EVENT_MEMCACHETEST_STOP,
	ECNT_EVENT_MEMCACHETEST_START,
	ECNT_EVENT_SNMP_MAX = 255
} ECNT_EVENT_SYSTEM_SubType_t;

/************************************************************************
 *               M A C R O S
 ************************************************************************/
#define EVT_ADDR_TIMEOUT 1

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
struct web_event_data {
	unsigned char ip[64];
	unsigned char flag; /*1:login  0:logout */
	unsigned char ipver;
};

struct ecnt_ipv6_addrinfo_data {
	int st_code;
	char dev_name[32];

	union {
		unsigned char u6_addr8[16];
		unsigned short u6_addr16[8];
		unsigned int u6_addr32[4];
	} in6_u_val;
#define e_s6_addr in6_u_val.u6_addr8
#define e_s6_addr16 in6_u_val.u6_addr16
#define e_s6_addr32 in6_u_val.u6_addr32
};

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************/

#endif /* __UAPI_ECNT_EVENT_SYSTEM_H_ */
