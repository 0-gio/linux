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
	ECNT_EVENT_WIFI_MAX = 255
} ECNT_EVENT_WIFI_SubType_t;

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

#define ECNT_EVENT_WIFI_POWERLEVEL 200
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
