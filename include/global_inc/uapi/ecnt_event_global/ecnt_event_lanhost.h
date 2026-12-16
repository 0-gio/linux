// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __ECNT_EVENT_LANHOST_H_
#define __ECNT_EVENT_LANHOST_H_

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
typedef enum {
	ECNT_EVENT_LANHOST_DHCP_REINIT,
	ECNT_EVENT_LANHOST_UPDATE,
	ECNT_EVENT_LANHOST_DHCP_UPDATE,
	ECNT_EVENT_LANHOST_IPV6_CHECK,
	ECNT_EVENT_LANHOST_DEL,
	ARHT_EVENT_LANHOST_NG_DHCP_REQ_ACK,
	ARHT_EVENT_LANHOST_NG_DHCP_RELEASE_ACK,
	ARHT_EVENT_LANHOST_NG_DHCP_DECLINE,
	ECNT_EVENT_LANHOST_MAX = 255
} ECNT_EVENT_LANHOST_SubType_t;

#define MAC_ADDR_LENGTH 6
typedef struct _ecnt_ip6_info_dev_data_ {
	int type; /* 1: dhcpv6, 2: slaac */
	char ip6addr[48];
} ecnt_ip6_info_dev_data, *p_ecnt_ip6_info_dev_data;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
struct ahrt_lanhost_ng_dhcp_event {
	unsigned char mac[6];
	unsigned char eth_mac[6];
	unsigned char ip[16];
	unsigned char ip_ver; /* 1: IPv4, 2: IPv6 */
	int host_port;
	char host_name[128];
	unsigned int leaseTime;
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
#endif /* __ECNT_EVENT_LANHOST_H_ */
