#ifndef _avm_dist_event_gen_types_h_
#define _avm_dist_event_gen_types_h_

#include <linux/if.h>
#include <linux/avm_event.h>

#define __unused__ __attribute__ ((unused))
#define MAX_EVENT_CLIENT_NAME_LEN 32
#define MAX_EVENT_SOURCE_NAME_LEN 32
#define MAX_EVENT_NODE_NAME_LEN 32
#define MAX_AVM_EVENT_SOURCES 32
#define MAX_AVM_EVENT_NODES 32
#define AVM_LED_STATUS_MAX_PARAMLEN 245
#define AVM_DIST_EVENT_VERSION 0x10000
#define AVM_DIST_EVENT_VERSION__GET_MAJOR(v) ((v >> 16) & 0xffff)
#define AVM_DIST_EVENT_VERSION__GET_MINOR(v) (v & 0xffff)
#define IFNAMSIZ 16


enum _avm_dist_event_cmd {
	avm_dist_event_cmd_register = 0,
	avm_dist_event_cmd_release = 1,
	avm_dist_event_cmd_source_register = 2,
	avm_dist_event_cmd_source_release = 3,
	avm_dist_event_cmd_source_trigger = 4,
	avm_dist_event_cmd_trigger = 5,
	avm_dist_event_cmd_undef = 6,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table__avm_dist_event_cmd[] = {
	{ .name = "avm_dist_event_cmd_register", .value = 0 },
	{ .name = "avm_dist_event_cmd_release", .value = 1 },
	{ .name = "avm_dist_event_cmd_source_register", .value = 2 },
	{ .name = "avm_dist_event_cmd_source_release", .value = 3 },
	{ .name = "avm_dist_event_cmd_source_trigger", .value = 4 },
	{ .name = "avm_dist_event_cmd_trigger", .value = 5 },
	{ .name = "avm_dist_event_cmd_undef", .value = 6 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum _powermanagment_status_type {
	_powermanagment_status_type_dsl = 0,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table__powermanagment_status_type[] = {
	{ .name = "_powermanagment_status_type_dsl", .value = 0 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_data_type {
	avm_dist_event_push_button_type = 0,
	avm_dist_event_cpmac_type = 1,
	avm_dist_event_led_status_type = 2,
	avm_dist_event_led_info_type = 3,
	avm_dist_event_telefonprofile_type = 4,
	avm_dist_event_temperature_type = 5,
	avm_dist_event_powermanagment_status_type = 6,
	avm_dist_event_cpu_idle_type = 7,
	avm_dist_event_pm_info_stat_type = 8,
	avm_dist_event_wlan_type = 9,
	avm_dist_event_unserialised_type = 255,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_data_type[] = {
	{ .name = "avm_dist_event_push_button_type", .value = 0 },
	{ .name = "avm_dist_event_cpmac_type", .value = 1 },
	{ .name = "avm_dist_event_led_status_type", .value = 2 },
	{ .name = "avm_dist_event_led_info_type", .value = 3 },
	{ .name = "avm_dist_event_telefonprofile_type", .value = 4 },
	{ .name = "avm_dist_event_temperature_type", .value = 5 },
	{ .name = "avm_dist_event_powermanagment_status_type", .value = 6 },
	{ .name = "avm_dist_event_cpu_idle_type", .value = 7 },
	{ .name = "avm_dist_event_pm_info_stat_type", .value = 8 },
	{ .name = "avm_dist_event_wlan_type", .value = 9 },
	{ .name = "avm_dist_event_unserialised_type", .value = 255 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_ethernet_speed {
	avm_dist_event_ethernet_speed_no_link = 0,
	avm_dist_event_ethernet_speed_10M = 1,
	avm_dist_event_ethernet_speed_100M = 2,
	avm_dist_event_ethernet_speed_1G = 3,
	avm_dist_event_ethernet_speed_error = 4,
	avm_dist_event_ethernet_speed_items = 5,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_ethernet_speed[] = {
	{ .name = "avm_dist_event_ethernet_speed_no_link", .value = 0 },
	{ .name = "avm_dist_event_ethernet_speed_10M", .value = 1 },
	{ .name = "avm_dist_event_ethernet_speed_100M", .value = 2 },
	{ .name = "avm_dist_event_ethernet_speed_1G", .value = 3 },
	{ .name = "avm_dist_event_ethernet_speed_error", .value = 4 },
	{ .name = "avm_dist_event_ethernet_speed_items", .value = 5 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_id {
	avm_dist_event_id_wlan_client_status = 0,
	avm_dist_event_id_autoprov = 7,
	avm_dist_event_id_usb_status = 8,
	avm_dist_event_id_dsl_get_arch_kernel = 11,
	avm_dist_event_id_dsl_set_arch = 12,
	avm_dist_event_id_dsl_get_arch = 13,
	avm_dist_event_id_dsl_set = 14,
	avm_dist_event_id_dsl_get = 15,
	avm_dist_event_id_dsl_status = 16,
	avm_dist_event_id_dsl_connect_status = 17,
	avm_dist_event_id_push_button = 19,
	avm_dist_event_id_telefon_wlan_command = 20,
	avm_dist_event_id_capiotcp_startstop = 21,
	avm_dist_event_id_telefon_up = 22,
	avm_dist_event_id_reboot_req = 23,
	avm_dist_event_id_appl_status = 24,
	avm_dist_event_id_led_status = 25,
	avm_dist_event_id_led_info = 26,
	avm_dist_event_id_telefonprofile = 27,
	avm_dist_event_id_temperature = 28,
	avm_dist_event_id_cpu_idle = 29,
	avm_dist_event_id_powermanagment_status = 30,
	avm_dist_event_id_ethernet_connect_status = 33,
	avm_dist_event_id_pm_ressourceinfo_status = 40,
	avm_dist_event_id_user_source_notify = 63,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_id[] = {
	{ .name = "avm_dist_event_id_wlan_client_status", .value = 0 },
	{ .name = "avm_dist_event_id_autoprov", .value = 7 },
	{ .name = "avm_dist_event_id_usb_status", .value = 8 },
	{ .name = "avm_dist_event_id_dsl_get_arch_kernel", .value = 11 },
	{ .name = "avm_dist_event_id_dsl_set_arch", .value = 12 },
	{ .name = "avm_dist_event_id_dsl_get_arch", .value = 13 },
	{ .name = "avm_dist_event_id_dsl_set", .value = 14 },
	{ .name = "avm_dist_event_id_dsl_get", .value = 15 },
	{ .name = "avm_dist_event_id_dsl_status", .value = 16 },
	{ .name = "avm_dist_event_id_dsl_connect_status", .value = 17 },
	{ .name = "avm_dist_event_id_push_button", .value = 19 },
	{ .name = "avm_dist_event_id_telefon_wlan_command", .value = 20 },
	{ .name = "avm_dist_event_id_capiotcp_startstop", .value = 21 },
	{ .name = "avm_dist_event_id_telefon_up", .value = 22 },
	{ .name = "avm_dist_event_id_reboot_req", .value = 23 },
	{ .name = "avm_dist_event_id_appl_status", .value = 24 },
	{ .name = "avm_dist_event_id_led_status", .value = 25 },
	{ .name = "avm_dist_event_id_led_info", .value = 26 },
	{ .name = "avm_dist_event_id_telefonprofile", .value = 27 },
	{ .name = "avm_dist_event_id_temperature", .value = 28 },
	{ .name = "avm_dist_event_id_cpu_idle", .value = 29 },
	{ .name = "avm_dist_event_id_powermanagment_status", .value = 30 },
	{ .name = "avm_dist_event_id_ethernet_connect_status", .value = 33 },
	{ .name = "avm_dist_event_id_pm_ressourceinfo_status", .value = 40 },
	{ .name = "avm_dist_event_id_user_source_notify", .value = 63 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_led_id {
	avm_dist_logical_led_inval = 0,
	avm_dist_logical_led_ppp = 2,
	avm_dist_logical_led_error = 17,
	avm_dist_logical_led_pots = 13,
	avm_dist_logical_led_info = 7,
	avm_dist_logical_led_traffic = 18,
	avm_dist_logical_led_freecall = 16,
	avm_dist_logical_led_avmusbwlan = 19,
	avm_dist_logical_led_sip = 14,
	avm_dist_logical_led_mwi = 20,
	avm_dist_logical_led_fest_mwi = 21,
	avm_dist_logical_led_isdn_d = 12,
	avm_dist_logical_led_isdn_b1 = 10,
	avm_dist_logical_led_isdn_b2 = 11,
	avm_dist_logical_led_lan = 3,
	avm_dist_logical_led_lan1 = 15,
	avm_dist_logical_led_adsl = 1,
	avm_dist_logical_led_power = 8,
	avm_dist_logical_led_usb = 5,
	avm_dist_logical_led_wifi = 4,
	avm_dist_logical_led_last = 99,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_led_id[] = {
	{ .name = "avm_dist_logical_led_inval", .value = 0 },
	{ .name = "avm_dist_logical_led_ppp", .value = 2 },
	{ .name = "avm_dist_logical_led_error", .value = 17 },
	{ .name = "avm_dist_logical_led_pots", .value = 13 },
	{ .name = "avm_dist_logical_led_info", .value = 7 },
	{ .name = "avm_dist_logical_led_traffic", .value = 18 },
	{ .name = "avm_dist_logical_led_freecall", .value = 16 },
	{ .name = "avm_dist_logical_led_avmusbwlan", .value = 19 },
	{ .name = "avm_dist_logical_led_sip", .value = 14 },
	{ .name = "avm_dist_logical_led_mwi", .value = 20 },
	{ .name = "avm_dist_logical_led_fest_mwi", .value = 21 },
	{ .name = "avm_dist_logical_led_isdn_d", .value = 12 },
	{ .name = "avm_dist_logical_led_isdn_b1", .value = 10 },
	{ .name = "avm_dist_logical_led_isdn_b2", .value = 11 },
	{ .name = "avm_dist_logical_led_lan", .value = 3 },
	{ .name = "avm_dist_logical_led_lan1", .value = 15 },
	{ .name = "avm_dist_logical_led_adsl", .value = 1 },
	{ .name = "avm_dist_logical_led_power", .value = 8 },
	{ .name = "avm_dist_logical_led_usb", .value = 5 },
	{ .name = "avm_dist_logical_led_wifi", .value = 4 },
	{ .name = "avm_dist_logical_led_last", .value = 99 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_msg_type {
	avm_dist_event_source_register_type = 0,
	avm_dist_event_source_unregister_type = 1,
	avm_dist_event_source_trigger_type = 2,
	avm_dist_event_sink_register_type = 3,
	avm_dist_event_sink_unregister_type = 4,
	avm_dist_event_sink_trigger_type = 5,
	avm_dist_event_ping_type = 6,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_msg_type[] = {
	{ .name = "avm_dist_event_source_register_type", .value = 0 },
	{ .name = "avm_dist_event_source_unregister_type", .value = 1 },
	{ .name = "avm_dist_event_source_trigger_type", .value = 2 },
	{ .name = "avm_dist_event_sink_register_type", .value = 3 },
	{ .name = "avm_dist_event_sink_unregister_type", .value = 4 },
	{ .name = "avm_dist_event_sink_trigger_type", .value = 5 },
	{ .name = "avm_dist_event_ping_type", .value = 6 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum avm_dist_event_push_button_key {
	avm_dist_event_push_button_wlan_on_off = 2,
	avm_dist_event_push_button_wlan_wps = 4,
	avm_dist_event_push_button_wlan_standby = 32,
	avm_dist_event_push_button_dect_paging = 11,
	avm_dist_event_push_button_dect_pairing = 13,
	avm_dist_event_push_button_dect_on_off = 42,
	avm_dist_event_push_button_dect_standby = 43,
	avm_dist_event_push_button_power_set_factory = 7,
	avm_dist_event_push_button_power_on_off = 51,
	avm_dist_event_push_button_power_standby = 52,
	avm_dist_event_push_button_power_socket_on_off = 53,
	avm_dist_event_push_button_tools_profiling = 61,
	avm_dist_event_push_button_plc_on_off = 71,
	avm_dist_event_push_button_plc_pairing = 72,
	avm_dist_event_push_button_led_standby = 81,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_avm_dist_event_push_button_key[] = {
	{ .name = "avm_dist_event_push_button_wlan_on_off", .value = 2 },
	{ .name = "avm_dist_event_push_button_wlan_wps", .value = 4 },
	{ .name = "avm_dist_event_push_button_wlan_standby", .value = 32 },
	{ .name = "avm_dist_event_push_button_dect_paging", .value = 11 },
	{ .name = "avm_dist_event_push_button_dect_pairing", .value = 13 },
	{ .name = "avm_dist_event_push_button_dect_on_off", .value = 42 },
	{ .name = "avm_dist_event_push_button_dect_standby", .value = 43 },
	{ .name = "avm_dist_event_push_button_power_set_factory", .value = 7 },
	{ .name = "avm_dist_event_push_button_power_on_off", .value = 51 },
	{ .name = "avm_dist_event_push_button_power_standby", .value = 52 },
	{ .name = "avm_dist_event_push_button_power_socket_on_off", .value = 53 },
	{ .name = "avm_dist_event_push_button_tools_profiling", .value = 61 },
	{ .name = "avm_dist_event_push_button_plc_on_off", .value = 71 },
	{ .name = "avm_dist_event_push_button_plc_pairing", .value = 72 },
	{ .name = "avm_dist_event_push_button_led_standby", .value = 81 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum wlan_event {
	INPUT_AUTH_1_OS_A = 0,
	INPUT_AUTH_1_SK_A = 1,
	INPUT_AUTH_1_D = 2,
	INPUT_AUTH_3_A = 3,
	INPUT_AUTH_3_D = 4,
	INPUT_DE_AUTH_STATION = 5, /*---  A station sent DeAuthentication message  ---*/ 
	INPUT_ASSOC_REQ_CHECK = 6,
	INPUT_ASSOC_REQ_A = 7,
	INPUT_ASSOC_REQ_D = 8,
	INPUT_ASSOC_REQ_SEC_D = 9,
	INPUT_RE_ASSOC_REQ_CHECK = 10,
	INPUT_RE_ASSOC_REQ_A = 11,
	INPUT_RE_ASSOC_REQ_D = 12,
	INPUT_RE_ASSOC_REQ_SEC_D = 13,
	INPUT_DIS_ASSOC_STATION = 14, /*---  A station sent Disassociation message  ---*/ 
	INPUT_CLASS_3 = 15,
	INPUT_AUTH_TIMEOUT = 16,
	INPUT_DE_AUTH_MNG_UNICAST = 17, /*---  Management unicast DeAuthentication  - by console command  ---*/ 
	INPUT_DE_AUTH_MNG_BROADCAST = 18, /*---  Management broadcast DeAuthentication  - by console command  ---*/ 
	INPUT_DIS_ASSOC_MNG_UNICAST = 19, /*---  Management unicast Disassociation  - by console command  ---*/ 
	INPUT_DIS_ASSOC_MNG_BROADCAST = 20, /*---  Management broadcast Disassociation  - by console command  ---*/ 
	INPUT_MAC_AUTHORIZE = 21, /*---  Management broadcast Disassociation  - by console command  ---*/ 
	INPUT_MAC_DE_AUTHORIZE = 22, /*---  Management broadcast Disassociation  - by console command  ---*/ 
	INPUT_WDS_LINK_UP = 23, /*---  WDS link establihed  ---*/ 
	INPUT_WDS_LINK_DOWN = 24, /*---  WDS link lost  ---*/ 
	INPUT_FRAME_TX_COMPLETE = 25, /*---  Frame TX complete  ---*/ 
	INPUT_MADWIFI_WRONG_PSK = 26, /*---  Atheros (7270) registration error due wrong WPA key  ---*/ 
	INPUT_WPS = 27,
	INPUT_MINI = 28,
	INPUT_RADAR = 29,
	INPUT_WPS_ENROLLEE = 30,
	INPUT_STA = 31,
	INPUT_GREENAP_PS = 32,
	INPUT_EAP_AUTHORIZED = 33, /*---  EAP has authorized client  ---*/ 
	INPUT_MWO_INTERFERENCE = 34, /*---  Detect microwave and switch to HT20  ---*/ 
	INPUT_AUTH_EXPIRED = 35, /*---  Authentication expired, deauthenticate station  ---*/ 
	INPUT_COEXIST_SWITCH = 36, /*---  Switch channel width due to 802.11 Coexistence feature  ---*/ 
	INPUT_STA_ASSOC = 37, /*---  Station uplink association events  ---*/ 
	INPUT_STA_AUTH = 38, /*---  Station uplink authentication events  ---*/ 
	INPUT_STA_AUTHORIZATION = 39, /*---  Station uplink authorization events  ---*/ 
	INPUT_WDS_NO_TIAGGR = 40, /*---  Warning, no TI G++ aggregation support  ---*/ 
	INPUT_MAX_NODE_REACHED = 41, /*---  Max. number of connected stations reached  ---*/ 
	INPUT_RADAR_DFS_WAIT = 42, /*---  Start/stop of DFS wait period  ---*/ 
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_wlan_event[] = {
	{ .name = "INPUT_AUTH_1_OS_A", .value = 0 },
	{ .name = "INPUT_AUTH_1_SK_A", .value = 1 },
	{ .name = "INPUT_AUTH_1_D", .value = 2 },
	{ .name = "INPUT_AUTH_3_A", .value = 3 },
	{ .name = "INPUT_AUTH_3_D", .value = 4 },
	{ .name = "INPUT_DE_AUTH_STATION", .value = 5 },
	{ .name = "INPUT_ASSOC_REQ_CHECK", .value = 6 },
	{ .name = "INPUT_ASSOC_REQ_A", .value = 7 },
	{ .name = "INPUT_ASSOC_REQ_D", .value = 8 },
	{ .name = "INPUT_ASSOC_REQ_SEC_D", .value = 9 },
	{ .name = "INPUT_RE_ASSOC_REQ_CHECK", .value = 10 },
	{ .name = "INPUT_RE_ASSOC_REQ_A", .value = 11 },
	{ .name = "INPUT_RE_ASSOC_REQ_D", .value = 12 },
	{ .name = "INPUT_RE_ASSOC_REQ_SEC_D", .value = 13 },
	{ .name = "INPUT_DIS_ASSOC_STATION", .value = 14 },
	{ .name = "INPUT_CLASS_3", .value = 15 },
	{ .name = "INPUT_AUTH_TIMEOUT", .value = 16 },
	{ .name = "INPUT_DE_AUTH_MNG_UNICAST", .value = 17 },
	{ .name = "INPUT_DE_AUTH_MNG_BROADCAST", .value = 18 },
	{ .name = "INPUT_DIS_ASSOC_MNG_UNICAST", .value = 19 },
	{ .name = "INPUT_DIS_ASSOC_MNG_BROADCAST", .value = 20 },
	{ .name = "INPUT_MAC_AUTHORIZE", .value = 21 },
	{ .name = "INPUT_MAC_DE_AUTHORIZE", .value = 22 },
	{ .name = "INPUT_WDS_LINK_UP", .value = 23 },
	{ .name = "INPUT_WDS_LINK_DOWN", .value = 24 },
	{ .name = "INPUT_FRAME_TX_COMPLETE", .value = 25 },
	{ .name = "INPUT_MADWIFI_WRONG_PSK", .value = 26 },
	{ .name = "INPUT_WPS", .value = 27 },
	{ .name = "INPUT_MINI", .value = 28 },
	{ .name = "INPUT_RADAR", .value = 29 },
	{ .name = "INPUT_WPS_ENROLLEE", .value = 30 },
	{ .name = "INPUT_STA", .value = 31 },
	{ .name = "INPUT_GREENAP_PS", .value = 32 },
	{ .name = "INPUT_EAP_AUTHORIZED", .value = 33 },
	{ .name = "INPUT_MWO_INTERFERENCE", .value = 34 },
	{ .name = "INPUT_AUTH_EXPIRED", .value = 35 },
	{ .name = "INPUT_COEXIST_SWITCH", .value = 36 },
	{ .name = "INPUT_STA_ASSOC", .value = 37 },
	{ .name = "INPUT_STA_AUTH", .value = 38 },
	{ .name = "INPUT_STA_AUTHORIZATION", .value = 39 },
	{ .name = "INPUT_WDS_NO_TIAGGR", .value = 40 },
	{ .name = "INPUT_MAX_NODE_REACHED", .value = 41 },
	{ .name = "INPUT_RADAR_DFS_WAIT", .value = 42 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum wlan_info {
	STATUS_SUCCESSFUL = 0,
	STATUS_UNSPECIFIED = 1,
	STATUS_AUTH_NO_LONGER_VALID = 2,
	STATUS_DE_AUTH_STATION_IS_LEAVING = 3,
	STATUS_DIS_ASSOC_INACTIVITY = 4,
	STATUS_DIS_ASSOC_UNABLE_TO_HANDLE_ALL_CURRENTLY_ASSOC_STATIONS = 5,
	STATUS_CLASS_2_FROM_NON_AUTH_STATION = 6,
	STATUS_CLASS_3_FROM_NON_ASSOC_STATION = 7,
	STATUS_DIS_ASSOC_STATION_IS_LEAVING = 8,
	STATUS_STATION_REQUESTING_ASSOC_IS_NOT_AUTH = 9,
	STATUS_CAPABILITIES_FAILURE = 10,
	STATUS_REASSOC_DENIED_UNABLE_TO_CONFIRM_ASSOC = 11,
	STATUS_ASSOC_DENIED_OUT_OF_SCOPE = 12,
	STATUS_ALGO_IS_NOT_SUPPORTTED = 13,
	STATUS_AUTH_TRANSC_NUMBER_OUT_OF_SEQUENCE = 14,
	STATUS_AUTH_REJ_CHALLENGE_FAILURE = 15,
	STATUS_AUTH_REJ_TIMEOUT = 16,
	STATUS_ASSOC_DENIED_UNABLE_TO_HANDLE_ADDITIONAL_ASSOC = 17,
	STATUS_ASSOC_DENIED_RATE_FAILURE = 18,
	STATUS_ASSOC_DENIED_PREAMBLE_FAILURE = 19,
	STATUS_ASSOC_DENIED_PBCC_FAILURE = 20,
	STATUS_ASSOC_DENIED_AGILITY_FAILURE = 21,
	STATUS_DEAUTH_TX_COMPLETE_TIMEOUT = 22,
	STATUS_DEAUTH_TX_COMPLETE_OK = 23,
	STATUS_MAX = 24,
	STATUS_INVALID = 65535,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_wlan_info[] = {
	{ .name = "STATUS_SUCCESSFUL", .value = 0 },
	{ .name = "STATUS_UNSPECIFIED", .value = 1 },
	{ .name = "STATUS_AUTH_NO_LONGER_VALID", .value = 2 },
	{ .name = "STATUS_DE_AUTH_STATION_IS_LEAVING", .value = 3 },
	{ .name = "STATUS_DIS_ASSOC_INACTIVITY", .value = 4 },
	{ .name = "STATUS_DIS_ASSOC_UNABLE_TO_HANDLE_ALL_CURRENTLY_ASSOC_STATIONS", .value = 5 },
	{ .name = "STATUS_CLASS_2_FROM_NON_AUTH_STATION", .value = 6 },
	{ .name = "STATUS_CLASS_3_FROM_NON_ASSOC_STATION", .value = 7 },
	{ .name = "STATUS_DIS_ASSOC_STATION_IS_LEAVING", .value = 8 },
	{ .name = "STATUS_STATION_REQUESTING_ASSOC_IS_NOT_AUTH", .value = 9 },
	{ .name = "STATUS_CAPABILITIES_FAILURE", .value = 10 },
	{ .name = "STATUS_REASSOC_DENIED_UNABLE_TO_CONFIRM_ASSOC", .value = 11 },
	{ .name = "STATUS_ASSOC_DENIED_OUT_OF_SCOPE", .value = 12 },
	{ .name = "STATUS_ALGO_IS_NOT_SUPPORTTED", .value = 13 },
	{ .name = "STATUS_AUTH_TRANSC_NUMBER_OUT_OF_SEQUENCE", .value = 14 },
	{ .name = "STATUS_AUTH_REJ_CHALLENGE_FAILURE", .value = 15 },
	{ .name = "STATUS_AUTH_REJ_TIMEOUT", .value = 16 },
	{ .name = "STATUS_ASSOC_DENIED_UNABLE_TO_HANDLE_ADDITIONAL_ASSOC", .value = 17 },
	{ .name = "STATUS_ASSOC_DENIED_RATE_FAILURE", .value = 18 },
	{ .name = "STATUS_ASSOC_DENIED_PREAMBLE_FAILURE", .value = 19 },
	{ .name = "STATUS_ASSOC_DENIED_PBCC_FAILURE", .value = 20 },
	{ .name = "STATUS_ASSOC_DENIED_AGILITY_FAILURE", .value = 21 },
	{ .name = "STATUS_DEAUTH_TX_COMPLETE_TIMEOUT", .value = 22 },
	{ .name = "STATUS_DEAUTH_TX_COMPLETE_OK", .value = 23 },
	{ .name = "STATUS_MAX", .value = 24 },
	{ .name = "STATUS_INVALID", .value = 65535 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/

enum wlan_info_special {
	STATUS_SUCCESS = 1,
	STATUS_FAILURE = 2,
	STATUS_TIMEOUT = 3,
	STATUS_WPS_START = 4,
};

#ifdef WIRESHARK_PLUGIN
struct enumInformation enum_table_wlan_info_special[] = {
	{ .name = "STATUS_SUCCESS", .value = 1 },
	{ .name = "STATUS_FAILURE", .value = 2 },
	{ .name = "STATUS_TIMEOUT", .value = 3 },
	{ .name = "STATUS_WPS_START", .value = 4 },
	{0} // last element
};
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/


char *get_enum_wlan_info_special_name (enum wlan_info_special value);
char *get_enum__avm_dist_event_cmd_name (enum _avm_dist_event_cmd value);
char *get_enum_wlan_info_name (enum wlan_info value);
char *get_enum_avm_dist_event_msg_type_name (enum avm_dist_event_msg_type value);
char *get_enum_avm_dist_event_ethernet_speed_name (enum avm_dist_event_ethernet_speed value);
char *get_enum_avm_dist_event_led_id_name (enum avm_dist_event_led_id value);
char *get_enum_avm_dist_event_data_type_name (enum avm_dist_event_data_type value);
char *get_enum__powermanagment_status_type_name (enum _powermanagment_status_type value);
char *get_enum_avm_dist_event_push_button_key_name (enum avm_dist_event_push_button_key value);
char *get_enum_avm_dist_event_id_name (enum avm_dist_event_id value);
char *get_enum_wlan_event_name (enum wlan_event value);
/* pos 9687.5 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_cpmac_port {
	uint8_t cable;
	uint8_t link;
	uint8_t speed100;
	uint8_t fullduplex;
	enum avm_dist_event_ethernet_speed speed;
	enum avm_dist_event_ethernet_speed maxspeed;
} __attribute__((packed));

/* pos 9687.5 (Mon Nov 11 16:13:00 2013) */
/*-----------------------------------------------------------------------------------
	union entry is select by variable of type 'enum '
-----------------------------------------------------------------------------------*/
union __powermanagment_status_union {
	/*--- select by [select-variable] one of (_powermanagment_status_type_dsl) ---*/
	unsigned int dsl_status;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_pm_info_stat {
	unsigned char reserved1;
	unsigned char rate_sumact;
	unsigned char rate_sumcum;
	unsigned char rate_systemact;
	unsigned char rate_systemcum;
	unsigned char system_status;
	unsigned char rate_dspact;
	unsigned char rate_dspcum;
	unsigned char rate_wlanact;
	unsigned char rate_wlancum;
	unsigned char wlan_devices;
	unsigned char wlan_status;
	unsigned char rate_ethact;
	unsigned char rate_ethcum;
	unsigned short eth_status;
	unsigned char rate_abact;
	unsigned char rate_abcum;
	unsigned short isdn_status;
	unsigned char rate_dectact;
	unsigned char rate_dectcum;
	unsigned char rate_battchargeact;
	unsigned char rate_battchargecum;
	unsigned char dect_status;
	unsigned char rate_usbhostact;
	unsigned char rate_usbhostcum;
	unsigned char usb_status;
	signed char act_temperature;
	signed char min_temperature;
	signed char max_temperature;
	signed char avg_temperature;
	unsigned char rate_lteact;
	unsigned char rate_ltecum;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_powermanagment_status {
	enum _powermanagment_status_type type;
	union __powermanagment_status_union param;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_telefonprofile {
	unsigned int on;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_led_status {
	enum avm_dist_event_led_id id;
	unsigned int state;
	unsigned int param_len;
	unsigned char params[AVM_LED_STATUS_MAX_PARAMLEN];
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_push_button {
	enum avm_dist_event_push_button_key key;
	uint32_t pressed;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_cpmac {
	unsigned int ports;
	struct avm_dist_cpmac_port port[AVM_EVENT_ETH_MAXPORTS];
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_cpu_idle {
	unsigned char cpu_idle;
	unsigned char dsl_dsp_idle;
	unsigned char voice_dsp_idle;
	unsigned char mem_strictlyused;
	unsigned char mem_cacheused;
	unsigned char mem_physfree;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_unserialised {
	uint64_t evnt_id;
	uint32_t data_len;
	unsigned char data;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_wlan {
	unsigned int u1;
	enum wlan_event event;
	enum wlan_info info;
	unsigned int status;
	unsigned int u2;
	char if_name[IFNAMSIZ];
	unsigned int ev_initiator;
	unsigned int ev_reason;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_temperature {
	int temperature;
} __attribute__((packed));

/* pos 9700 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_led_info {
	unsigned int mode;
	unsigned int param1;
	unsigned int param2;
	unsigned int gpio_driver_type;
	unsigned int gpio;
	unsigned int pos;
	char name[MAX_EVENT_SOURCE_NAME_LEN];
} __attribute__((packed));

/* pos 9725 (Mon Nov 11 16:13:00 2013) */
/*-----------------------------------------------------------------------------------
	union entry is select by variable of type 'enum avm_dist_event_data_type'
-----------------------------------------------------------------------------------*/
union avm_dist_event_data_union {
	/*--- select by [select-variable] one of (avm_dist_event_push_button_type) ---*/
	struct avm_dist_event_push_button push_button;
	/*--- select by [select-variable] one of (avm_dist_event_cpmac_type) ---*/
	struct avm_dist_event_cpmac cpmac;
	/*--- select by [select-variable] one of (avm_dist_event_led_status_type) ---*/
	struct avm_dist_event_led_status led_status;
	/*--- select by [select-variable] one of (avm_dist_event_led_info_type) ---*/
	struct avm_dist_event_led_info led_info;
	/*--- select by [select-variable] one of (avm_dist_event_telefonprofile_type) ---*/
	struct avm_dist_event_telefonprofile telefonprofile;
	/*--- select by [select-variable] one of (avm_dist_event_temperature_type) ---*/
	struct avm_dist_event_temperature temperature;
	/*--- select by [select-variable] one of (avm_dist_event_powermanagment_status_type) ---*/
	struct avm_dist_event_powermanagment_status powermanagment_status;
	/*--- select by [select-variable] one of (avm_dist_event_cpu_idle_type) ---*/
	struct avm_dist_event_cpu_idle cpu_idle;
	/*--- select by [select-variable] one of (avm_dist_event_pm_info_stat_type) ---*/
	struct avm_dist_event_pm_info_stat pm_info_stat;
	/*--- select by [select-variable] one of (avm_dist_event_unserialised_type) ---*/
	struct avm_dist_event_unserialised unserialised;
	/*--- select by [select-variable] one of (avm_dist_event_id_wlan_client_status) ---*/
	struct avm_dist_event_wlan wlan;
} __attribute__((packed));

/* pos 9750 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_data {
	enum avm_dist_event_data_type type;
	union avm_dist_event_data_union data;
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_source_unregister {
	uint64_t id_mask;
	char name[MAX_EVENT_SOURCE_NAME_LEN];
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_sink_unregister {
	uint64_t id_mask;
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_ping {
	uint32_t seq;
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_source_trigger {
	enum avm_dist_event_id id;
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_source_register {
	uint64_t id_mask;
	char name[MAX_EVENT_SOURCE_NAME_LEN];
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_sink_trigger {
	enum avm_dist_event_id id;
	struct avm_dist_event_data data;
} __attribute__((packed));

/* pos 9800 (Mon Nov 11 16:13:00 2013) */
struct avm_dist_event_sink_register {
	uint64_t id_mask;
} __attribute__((packed));

/* pos 9900 (Mon Nov 11 16:13:00 2013) */
/*-----------------------------------------------------------------------------------
	union entry is select by variable of type 'avm_dist_event_msg_type'
-----------------------------------------------------------------------------------*/
union avm_dist_event_message_union {
	/*--- select by [select-variable] one of (avm_dist_event_source_register_type) ---*/
	struct avm_dist_event_source_register source_register;
	/*--- select by [select-variable] one of (avm_dist_event_source_unregister_type) ---*/
	struct avm_dist_event_source_unregister source_unregister;
	/*--- select by [select-variable] one of (avm_dist_event_source_trigger_type) ---*/
	struct avm_dist_event_source_trigger source_trigger;
	/*--- select by [select-variable] one of (avm_dist_event_sink_register_type) ---*/
	struct avm_dist_event_sink_register sink_register;
	/*--- select by [select-variable] one of (avm_dist_event_sink_unregister_type) ---*/
	struct avm_dist_event_sink_unregister sink_unregister;
	/*--- select by [select-variable] one of (avm_dist_event_sink_trigger_type) ---*/
	struct avm_dist_event_sink_trigger sink_trigger;
	/*--- select by [select-variable] one of (avm_dist_event_ping_type) ---*/
	struct avm_dist_event_ping ping;
} __attribute__((packed));

struct avm_dist_event_message {
	uint32_t magic;
	uint32_t nonce;
	uint32_t flags;
	int32_t result;
	enum avm_dist_event_msg_type type;
	union avm_dist_event_message_union message;
} __attribute__((packed));


#endif /*--- #ifndef _avm_dist_event_gen_types_h_ ---*/
