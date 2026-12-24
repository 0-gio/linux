// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __GLOBAL_DNS_EXT_MGR_H__
#define __GLOBAL_DNS_EXT_MGR_H__

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define DNS_EXT_MGR_PATH "/tmp/dns_ext_mgr_sock"

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

enum req_info_url_type {
	URL_NONE = 0,
	URL_TR069,
	URL_INTERNET,
	URL_DIAGNOSTIC,
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CT_2NTP) */
	URL_NTP,
#endif
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CT_IPPINGDIAGNOSTIC) */
	URL_IPPINGDIAGNOSTIC,
#endif
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CT_MONITORCOLLECTOR) */
	URL_MONITORCOLLECTOR,
#endif
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CT_PPPOE_IPV6_EMULATOR) */
	URL_PPPEMULATOR,
#endif
#if 0 /* IS_ENABLED(CONFIG_TCSUPPORT_CT_PMINFORM) */
	URLPMINFORM,
#endif
#if 1 /* IS_ENABLED(CONFIG_TCSUPPORT_VOIP) */
	URL_VOIP,
#endif
	URL_VPN,
};

union ext_sockaddr {
	struct sockaddr sa;
	struct sockaddr_in in;
	struct sockaddr_in6 in6;
};

typedef struct __arht_all_addr__ {
	union {
		struct in_addr addr4;
		struct in6_addr addr6;
	} addr;
} arht_all_addr;

#define AWN_IP_NUM 8
typedef struct __file_req_info__ {
	int url_type;
	char *urlname;
	char interface[256];
#if 1 /* IS_ENABLED(CONFIG_TCSUPPORT_VOIP) */
	int forward;
#endif
	union ext_sockaddr addr[AWN_IP_NUM];
	unsigned char addr_used[AWN_IP_NUM];
} file_req_info;

enum DNSEXT_DATA_TYPE_REQ {
	DNSEXT_REQ_NOP = 0,
	DNSEXT_REQ_BIND_FILE_CHK,
	DNSEXT_REQ_URL_CHK,
	DNSEXT_REQ_ANSW_CACHE_CHK,
	DNSEXT_REQ_REPLY_EXTRACT_ADDR_CHK,
	DNSEXT_REQ_REPLY_CHK,
	DNSEXT_REQ_ATTCH_SVR_CHK,

	DNSEXT_REQ_MAX
};

enum DNSEXT_DATA_TYPE_RESP {
	DNSEXT_RESP_BASE = 0,
	DNSEXT_RESP_URL_CHK_DROP,
	DNSEXT_RESP_URL_CHK_CONTINUE,
	DNSEXT_RESP_URL_CHK_REDIRECT,
	DNSEXT_RESP_REPLY_CONTINUE,
	DNSEXT_RESP_REPLY_ATTACH_OK,

	DNSEXT_RESP_BASE_MAX
};

typedef struct __dns_ext_msg_req__ {
	unsigned short req_code;
	unsigned short qry_type;
	unsigned short sock_family;
	union ext_sockaddr source_addr;
	char domain_name[256];
	unsigned int mark;
	/* for extract address hook. */
	int reply_flags;
	arht_all_addr resolve_addr;
	/* answer count. */
	int ancount;
	/* attach server */
	union ext_sockaddr attach_svr_addr;
} dns_ext_req;

typedef struct __dns_ext_msg_resp_ctc__ {
	/* JOYME4 custom action code. */
	unsigned char dns_filter_enable;
	unsigned char dns_filter_action;
	arht_all_addr rep_addr;

	int setup_flags;
	int is_redir;
} dns_ext_msg_resp_ctc;

typedef struct __dns_ext_msg_resp__ {
	unsigned short resp_code;

	file_req_info req_file_data;
	dns_ext_msg_resp_ctc ctc_resp;
} dns_ext_resp;

typedef struct __dns_ext_msg__ {
	/* request data. */
	dns_ext_req req_data;

	/* response data. */
	dns_ext_resp resp_data;

} dns_ext_msg;

/* CTC DNS Filter */
enum DNSEXT_CTC_DNSFILTER_ACTION {
	CTC_DNSFLT_NOP,
	CTC_DNSFLT_REPLY_LANIP,
	CTC_DNSFLT_REPLY_NO_SUCH_NAME,

	CTC_DNSFLT_MAX
};

enum DNSEXT_EVT_TYPE {
	DNSEXT_EVT_TYPE_BASE,
	DNSEXT_EVT_TYPE_DEVREG,

	DNSEXT_EVT_TYPE_MAX
};

typedef struct __dns_ext_evt_devreg__ {
	int web_lock;
} dns_ext_evt_devreg;

typedef struct __dns_ext_mgr_event_reload_data__ {
	int evt_type;
	dns_ext_evt_devreg dev_reg;
} dns_ext_mgr_event_reload_data;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/

#endif
