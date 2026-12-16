// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_GLOBAL_ECNT_EVENT_H_
#define __UAPI_GLOBAL_ECNT_EVENT_H_

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define MAX_MSGSIZE 1024

enum ecnt_event_maintype {
	ECNT_EVENT_DSL,
	ECNT_EVENT_XPON,
	ECNT_EVENT_USB,
	ECNT_EVENT_WIFI,
	ECNT_EVENT_ETH,
	ECNT_EVENT_VOIP,
	ECNT_EVENT_PROBE,
	ECNT_EVENT_DBUS,
	ECNT_EVENT_ALINK,
	ECNT_EVENT_LANHOST,
	ECNT_EVENT_SYSTEM,
	ECNT_EVENT_VETH,
	ECNT_EVENT_ETHER_WAN,
	ECNT_EVENT_TRAFFICMIRROR,
	ECNT_EVENT_APP_ROUTE,
	ECNT_EVENT_APP_FILTER,
	ECNT_EVENT_WADT,
	ECNT_EVENT_VPN,
	ECNT_EVENT_DNS_EXT_MGR,
	ECNT_EVENT_SUBDEV,
	ECNT_EVENT_MAX = 255
};

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *				D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

struct ecnt_event_data;

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
struct ecnt_event_handle {
	unsigned char maintype;
	unsigned char subtype;
	void (*handle)(struct ecnt_event_data *event_data);
};

#ifdef __KERNEL__
struct ecnt_event_source {
	struct ecnt_hook_ops *opt;
};
#else
struct ecnt_event_source {
	pthread_t thread;
	int sock_fd;
};
#endif

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
#endif /* __GLOBAL_ECNT_EVENT_H_ */
