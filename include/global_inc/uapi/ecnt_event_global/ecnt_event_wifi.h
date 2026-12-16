// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_ECNT_EVENT_WIFI_H_
#define __UAPI_ECNT_EVENT_WIFI_H_

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

typedef enum {
	ECNT_EVENT_WIFI_WSC,
	ECNT_EVENT_WIFI_CHANGE,
	ECNT_EVENT_WIFI_APRSSIQUERYRESULT, /*APRSSIQueryResult*/
	ECNT_EVENT_WIFI_STABSSTRANSITIONRESULT, /*STABSSTransitionResult*/
	ECNT_EVENT_WIFI_STARSSIQUERYRESULT, /*STARSSIQueryResult*/
	ECNT_EVENT_WIFI_STARSSILOWALARM, /*STARSSILowAlarm*/
	ECNT_EVENT_WIFI_COLLECTWIFIINFOSTATUS, /*CollectWiFiInfoStatus*/
	ECNT_EVENT_WIFI_WIFICONNFAILURE, /*WiFiConnFailure*/
	ECNT_EVENT_WIFI_UPDATESTAINFO, /*STAUpdate*/
	ECNT_EVENT_WIFI_VSIE,
	ECNT_EVENT_DBUS_PROBERX_RECORD,
	ECNT_EVENT_WIFI_DOWN,
	ECNT_EVENT_WIFI_UP,
	ECNT_EVENT_WIFI_NEIGHBORRESPONSE,
	ECNT_EVENT_WIFI_CTC_NOTIFY,
	ECNT_EVENT_WIFI_CHANNEL_CHANGE,
	ECNT_EVENT_WIFI_MAX = 255
} ECNT_EVENT_WIFI_SubType_t;

#define MAX_CLIENT_ENTRY_NUM 30
#define CLIENT_MAC_ADDR_LEN 6

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
struct wifi_event_data {
	char ssid[33];
	char authMode[20];
	char encrypType[10];
	unsigned char defaultKeyIdx;
	unsigned char WPAKey[64 + 1];
	char ifname[16];
	char wps_config_status[8];
};

struct wifi_on_off_data {
	char mac[64];
	int ssid;
	int action;
};

typedef struct _CLIENT_MAC_ENTRY {
	unsigned char is_he_sta;
	unsigned char is_he_sta_160M;
	unsigned char is_vht_sta;
	unsigned char is_ht_sta;
	unsigned char is_he_sta_2g;
	unsigned char Addr[CLIENT_MAC_ADDR_LEN];
} CLIENT_MAC_ENTRY, *PCLIENT_MAC_ENTRY;

typedef struct _BAND_LIMIT_PARA {
	unsigned int ulratelimitlow;
	unsigned int ulratelimithigh;
	unsigned int dlratelimitlow;
	unsigned int dlratelimithigh;
	unsigned int ulratelimitvht;
	unsigned int ulratelimitht;
	unsigned int dlratelimitvht;
	unsigned int dlratelimitht;
} BAND_LIMIT_PARA, *PBAND_LIMIT_PARA;

#define ECNT_EVENT_WIFI_POWERLEVEL 200

struct ctc_wifi_mix_client_event_data {
	unsigned char band;
	unsigned char direct;
	unsigned char debug;
	unsigned short Num;
	BAND_LIMIT_PARA ratelimit;
	CLIENT_MAC_ENTRY Entry[MAX_CLIENT_ENTRY_NUM];
};

struct ctc_http_stability_event_data {
	int testtype; /*0:WIFI5;1:WIFI6*/
};

struct ctc_wifi_event_data {
	/*
		1: only 2.4g traffic start;
		2: only 2.4g traffic stop;
		3. dbdc rx traffic start;
		4. dbdc rx traffic stop;
		5. multi sta connect;
		6. multi sta disconnect;
		7. mix station begin
		7. mix station end
	*/
	unsigned char sub_type;
	union {
		struct ctc_wifi_mix_client_event_data mixclientevent;
		struct ctc_http_stability_event_data httpstabilityevent;
	} para;
};

typedef enum {
	CTC_2G_TRAFFIC_START,
	CTC_2G_TRAFFIC_STOP,
	CTC_DBDC_RX_START,
	CTC_DBDC_RX_STOP,
	CTC_MULTI_STA_START,
	CTC_MULTI_STA_STOP,
	CTC_MIX_STA_START,
	CTC_MIX_STA_STOP,
	CTC_ATF_START,
	CTC_ATF_STOP,
	CTC_2G_MULTI_STA_START,
	CTC_2G_MULTI_STA_STOP,
	CTC_HTTP_STABILITY_START,
	CTC_HTTP_STABILITY_STOP,
	CTC_WIFI_HTTP_LONGTIME_STABILITY_START,
	CTC_WIFI_HTTP_LONGTIME_STABILITY_STOP,
	CTC_WIFI_LATENCY_START,
	CTC_WIFI_LATENCY_STOP,
} CTC_EVENT_SUBTYPE;

#define TRAFFIC_CHECK_2G 0x1
#define TRAFFIC_CHECK_DBDC_RX 0x2
#define MULTI_STA_CONN 0x4
#define ATF_CONN 0x8
#define HTTP_STABILITY 0x10
#define HTTP_LONG_STABILITY 0x20
#define LATENCY_CHECK 0x40

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
#endif /* __ECNT_EVENT_WIFI_H_ */
