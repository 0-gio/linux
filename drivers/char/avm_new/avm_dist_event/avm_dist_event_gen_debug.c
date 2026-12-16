#include "avm_dist_event_types.h"

char *get_enum_wlan_info_special_name (enum wlan_info_special value) {
	switch(value) {
		default: return("wlan_info_special_unknown");
		case STATUS_SUCCESS: return("STATUS_SUCCESS");
		case STATUS_FAILURE: return("STATUS_FAILURE");
		case STATUS_TIMEOUT: return("STATUS_TIMEOUT");
		case STATUS_WPS_START: return("STATUS_WPS_START");
	}
}

char *get_enum__avm_dist_event_cmd_name (enum _avm_dist_event_cmd value) {
	switch(value) {
		default: return("_avm_dist_event_cmd_unknown");
		case avm_dist_event_cmd_register: return("avm_dist_event_cmd_register");
		case avm_dist_event_cmd_release: return("avm_dist_event_cmd_release");
		case avm_dist_event_cmd_source_register: return("avm_dist_event_cmd_source_register");
		case avm_dist_event_cmd_source_release: return("avm_dist_event_cmd_source_release");
		case avm_dist_event_cmd_source_trigger: return("avm_dist_event_cmd_source_trigger");
		case avm_dist_event_cmd_trigger: return("avm_dist_event_cmd_trigger");
		case avm_dist_event_cmd_undef: return("avm_dist_event_cmd_undef");
	}
}

char *get_enum_wlan_info_name (enum wlan_info value) {
	switch(value) {
		default: return("wlan_info_unknown");
		case STATUS_SUCCESSFUL: return("STATUS_SUCCESSFUL");
		case STATUS_UNSPECIFIED: return("STATUS_UNSPECIFIED");
		case STATUS_AUTH_NO_LONGER_VALID: return("STATUS_AUTH_NO_LONGER_VALID");
		case STATUS_DE_AUTH_STATION_IS_LEAVING: return("STATUS_DE_AUTH_STATION_IS_LEAVING");
		case STATUS_DIS_ASSOC_INACTIVITY: return("STATUS_DIS_ASSOC_INACTIVITY");
		case STATUS_DIS_ASSOC_UNABLE_TO_HANDLE_ALL_CURRENTLY_ASSOC_STATIONS: return("STATUS_DIS_ASSOC_UNABLE_TO_HANDLE_ALL_CURRENTLY_ASSOC_STATIONS");
		case STATUS_CLASS_2_FROM_NON_AUTH_STATION: return("STATUS_CLASS_2_FROM_NON_AUTH_STATION");
		case STATUS_CLASS_3_FROM_NON_ASSOC_STATION: return("STATUS_CLASS_3_FROM_NON_ASSOC_STATION");
		case STATUS_DIS_ASSOC_STATION_IS_LEAVING: return("STATUS_DIS_ASSOC_STATION_IS_LEAVING");
		case STATUS_STATION_REQUESTING_ASSOC_IS_NOT_AUTH: return("STATUS_STATION_REQUESTING_ASSOC_IS_NOT_AUTH");
		case STATUS_CAPABILITIES_FAILURE: return("STATUS_CAPABILITIES_FAILURE");
		case STATUS_REASSOC_DENIED_UNABLE_TO_CONFIRM_ASSOC: return("STATUS_REASSOC_DENIED_UNABLE_TO_CONFIRM_ASSOC");
		case STATUS_ASSOC_DENIED_OUT_OF_SCOPE: return("STATUS_ASSOC_DENIED_OUT_OF_SCOPE");
		case STATUS_ALGO_IS_NOT_SUPPORTTED: return("STATUS_ALGO_IS_NOT_SUPPORTTED");
		case STATUS_AUTH_TRANSC_NUMBER_OUT_OF_SEQUENCE: return("STATUS_AUTH_TRANSC_NUMBER_OUT_OF_SEQUENCE");
		case STATUS_AUTH_REJ_CHALLENGE_FAILURE: return("STATUS_AUTH_REJ_CHALLENGE_FAILURE");
		case STATUS_AUTH_REJ_TIMEOUT: return("STATUS_AUTH_REJ_TIMEOUT");
		case STATUS_ASSOC_DENIED_UNABLE_TO_HANDLE_ADDITIONAL_ASSOC: return("STATUS_ASSOC_DENIED_UNABLE_TO_HANDLE_ADDITIONAL_ASSOC");
		case STATUS_ASSOC_DENIED_RATE_FAILURE: return("STATUS_ASSOC_DENIED_RATE_FAILURE");
		case STATUS_ASSOC_DENIED_PREAMBLE_FAILURE: return("STATUS_ASSOC_DENIED_PREAMBLE_FAILURE");
		case STATUS_ASSOC_DENIED_PBCC_FAILURE: return("STATUS_ASSOC_DENIED_PBCC_FAILURE");
		case STATUS_ASSOC_DENIED_AGILITY_FAILURE: return("STATUS_ASSOC_DENIED_AGILITY_FAILURE");
		case STATUS_DEAUTH_TX_COMPLETE_TIMEOUT: return("STATUS_DEAUTH_TX_COMPLETE_TIMEOUT");
		case STATUS_DEAUTH_TX_COMPLETE_OK: return("STATUS_DEAUTH_TX_COMPLETE_OK");
		case STATUS_MAX: return("STATUS_MAX");
		case STATUS_INVALID: return("STATUS_INVALID");
	}
}

char *get_enum_avm_dist_event_msg_type_name (enum avm_dist_event_msg_type value) {
	switch(value) {
		default: return("avm_dist_event_msg_type_unknown");
		case avm_dist_event_source_register_type: return("avm_dist_event_source_register_type");
		case avm_dist_event_source_unregister_type: return("avm_dist_event_source_unregister_type");
		case avm_dist_event_source_trigger_type: return("avm_dist_event_source_trigger_type");
		case avm_dist_event_sink_register_type: return("avm_dist_event_sink_register_type");
		case avm_dist_event_sink_unregister_type: return("avm_dist_event_sink_unregister_type");
		case avm_dist_event_sink_trigger_type: return("avm_dist_event_sink_trigger_type");
		case avm_dist_event_ping_type: return("avm_dist_event_ping_type");
	}
}

char *get_enum_avm_dist_event_ethernet_speed_name (enum avm_dist_event_ethernet_speed value) {
	switch(value) {
		default: return("avm_dist_event_ethernet_speed_unknown");
		case avm_dist_event_ethernet_speed_no_link: return("avm_dist_event_ethernet_speed_no_link");
		case avm_dist_event_ethernet_speed_10M: return("avm_dist_event_ethernet_speed_10M");
		case avm_dist_event_ethernet_speed_100M: return("avm_dist_event_ethernet_speed_100M");
		case avm_dist_event_ethernet_speed_1G: return("avm_dist_event_ethernet_speed_1G");
		case avm_dist_event_ethernet_speed_error: return("avm_dist_event_ethernet_speed_error");
		case avm_dist_event_ethernet_speed_items: return("avm_dist_event_ethernet_speed_items");
	}
}

char *get_enum_avm_dist_event_led_id_name (enum avm_dist_event_led_id value) {
	switch(value) {
		default: return("avm_dist_event_led_id_unknown");
		case avm_dist_logical_led_inval: return("avm_dist_logical_led_inval");
		case avm_dist_logical_led_ppp: return("avm_dist_logical_led_ppp");
		case avm_dist_logical_led_error: return("avm_dist_logical_led_error");
		case avm_dist_logical_led_pots: return("avm_dist_logical_led_pots");
		case avm_dist_logical_led_info: return("avm_dist_logical_led_info");
		case avm_dist_logical_led_traffic: return("avm_dist_logical_led_traffic");
		case avm_dist_logical_led_freecall: return("avm_dist_logical_led_freecall");
		case avm_dist_logical_led_avmusbwlan: return("avm_dist_logical_led_avmusbwlan");
		case avm_dist_logical_led_sip: return("avm_dist_logical_led_sip");
		case avm_dist_logical_led_mwi: return("avm_dist_logical_led_mwi");
		case avm_dist_logical_led_fest_mwi: return("avm_dist_logical_led_fest_mwi");
		case avm_dist_logical_led_isdn_d: return("avm_dist_logical_led_isdn_d");
		case avm_dist_logical_led_isdn_b1: return("avm_dist_logical_led_isdn_b1");
		case avm_dist_logical_led_isdn_b2: return("avm_dist_logical_led_isdn_b2");
		case avm_dist_logical_led_lan: return("avm_dist_logical_led_lan");
		case avm_dist_logical_led_lan1: return("avm_dist_logical_led_lan1");
		case avm_dist_logical_led_adsl: return("avm_dist_logical_led_adsl");
		case avm_dist_logical_led_power: return("avm_dist_logical_led_power");
		case avm_dist_logical_led_usb: return("avm_dist_logical_led_usb");
		case avm_dist_logical_led_wifi: return("avm_dist_logical_led_wifi");
		case avm_dist_logical_led_last: return("avm_dist_logical_led_last");
	}
}

char *get_enum_avm_dist_event_data_type_name (enum avm_dist_event_data_type value) {
	switch(value) {
		default: return("avm_dist_event_data_type_unknown");
		case avm_dist_event_push_button_type: return("avm_dist_event_push_button_type");
		case avm_dist_event_cpmac_type: return("avm_dist_event_cpmac_type");
		case avm_dist_event_led_status_type: return("avm_dist_event_led_status_type");
		case avm_dist_event_led_info_type: return("avm_dist_event_led_info_type");
		case avm_dist_event_telefonprofile_type: return("avm_dist_event_telefonprofile_type");
		case avm_dist_event_temperature_type: return("avm_dist_event_temperature_type");
		case avm_dist_event_powermanagment_status_type: return("avm_dist_event_powermanagment_status_type");
		case avm_dist_event_cpu_idle_type: return("avm_dist_event_cpu_idle_type");
		case avm_dist_event_pm_info_stat_type: return("avm_dist_event_pm_info_stat_type");
		case avm_dist_event_wlan_type: return("avm_dist_event_wlan_type");
		case avm_dist_event_unserialised_type: return("avm_dist_event_unserialised_type");
	}
}

char *get_enum__powermanagment_status_type_name (enum _powermanagment_status_type value) {
	switch(value) {
		default: return("_powermanagment_status_type_unknown");
		case _powermanagment_status_type_dsl: return("_powermanagment_status_type_dsl");
	}
}

char *get_enum_avm_dist_event_push_button_key_name (enum avm_dist_event_push_button_key value) {
	switch(value) {
		default: return("avm_dist_event_push_button_key_unknown");
		case avm_dist_event_push_button_wlan_on_off: return("avm_dist_event_push_button_wlan_on_off");
		case avm_dist_event_push_button_wlan_wps: return("avm_dist_event_push_button_wlan_wps");
		case avm_dist_event_push_button_wlan_standby: return("avm_dist_event_push_button_wlan_standby");
		case avm_dist_event_push_button_dect_paging: return("avm_dist_event_push_button_dect_paging");
		case avm_dist_event_push_button_dect_pairing: return("avm_dist_event_push_button_dect_pairing");
		case avm_dist_event_push_button_dect_on_off: return("avm_dist_event_push_button_dect_on_off");
		case avm_dist_event_push_button_dect_standby: return("avm_dist_event_push_button_dect_standby");
		case avm_dist_event_push_button_power_set_factory: return("avm_dist_event_push_button_power_set_factory");
		case avm_dist_event_push_button_power_on_off: return("avm_dist_event_push_button_power_on_off");
		case avm_dist_event_push_button_power_standby: return("avm_dist_event_push_button_power_standby");
		case avm_dist_event_push_button_power_socket_on_off: return("avm_dist_event_push_button_power_socket_on_off");
		case avm_dist_event_push_button_tools_profiling: return("avm_dist_event_push_button_tools_profiling");
		case avm_dist_event_push_button_plc_on_off: return("avm_dist_event_push_button_plc_on_off");
		case avm_dist_event_push_button_plc_pairing: return("avm_dist_event_push_button_plc_pairing");
		case avm_dist_event_push_button_led_standby: return("avm_dist_event_push_button_led_standby");
	}
}

char *get_enum_avm_dist_event_id_name (enum avm_dist_event_id value) {
	switch(value) {
		default: return("avm_dist_event_id_unknown");
		case avm_dist_event_id_wlan_client_status: return("avm_dist_event_id_wlan_client_status");
		case avm_dist_event_id_autoprov: return("avm_dist_event_id_autoprov");
		case avm_dist_event_id_usb_status: return("avm_dist_event_id_usb_status");
		case avm_dist_event_id_dsl_get_arch_kernel: return("avm_dist_event_id_dsl_get_arch_kernel");
		case avm_dist_event_id_dsl_set_arch: return("avm_dist_event_id_dsl_set_arch");
		case avm_dist_event_id_dsl_get_arch: return("avm_dist_event_id_dsl_get_arch");
		case avm_dist_event_id_dsl_set: return("avm_dist_event_id_dsl_set");
		case avm_dist_event_id_dsl_get: return("avm_dist_event_id_dsl_get");
		case avm_dist_event_id_dsl_status: return("avm_dist_event_id_dsl_status");
		case avm_dist_event_id_dsl_connect_status: return("avm_dist_event_id_dsl_connect_status");
		case avm_dist_event_id_push_button: return("avm_dist_event_id_push_button");
		case avm_dist_event_id_telefon_wlan_command: return("avm_dist_event_id_telefon_wlan_command");
		case avm_dist_event_id_capiotcp_startstop: return("avm_dist_event_id_capiotcp_startstop");
		case avm_dist_event_id_telefon_up: return("avm_dist_event_id_telefon_up");
		case avm_dist_event_id_reboot_req: return("avm_dist_event_id_reboot_req");
		case avm_dist_event_id_appl_status: return("avm_dist_event_id_appl_status");
		case avm_dist_event_id_led_status: return("avm_dist_event_id_led_status");
		case avm_dist_event_id_led_info: return("avm_dist_event_id_led_info");
		case avm_dist_event_id_telefonprofile: return("avm_dist_event_id_telefonprofile");
		case avm_dist_event_id_temperature: return("avm_dist_event_id_temperature");
		case avm_dist_event_id_cpu_idle: return("avm_dist_event_id_cpu_idle");
		case avm_dist_event_id_powermanagment_status: return("avm_dist_event_id_powermanagment_status");
		case avm_dist_event_id_ethernet_connect_status: return("avm_dist_event_id_ethernet_connect_status");
		case avm_dist_event_id_pm_ressourceinfo_status: return("avm_dist_event_id_pm_ressourceinfo_status");
		case avm_dist_event_id_user_source_notify: return("avm_dist_event_id_user_source_notify");
	}
}

char *get_enum_wlan_event_name (enum wlan_event value) {
	switch(value) {
		default: return("wlan_event_unknown");
		case INPUT_AUTH_1_OS_A: return("INPUT_AUTH_1_OS_A");
		case INPUT_AUTH_1_SK_A: return("INPUT_AUTH_1_SK_A");
		case INPUT_AUTH_1_D: return("INPUT_AUTH_1_D");
		case INPUT_AUTH_3_A: return("INPUT_AUTH_3_A");
		case INPUT_AUTH_3_D: return("INPUT_AUTH_3_D");
		case INPUT_DE_AUTH_STATION: return("INPUT_DE_AUTH_STATION");
		case INPUT_ASSOC_REQ_CHECK: return("INPUT_ASSOC_REQ_CHECK");
		case INPUT_ASSOC_REQ_A: return("INPUT_ASSOC_REQ_A");
		case INPUT_ASSOC_REQ_D: return("INPUT_ASSOC_REQ_D");
		case INPUT_ASSOC_REQ_SEC_D: return("INPUT_ASSOC_REQ_SEC_D");
		case INPUT_RE_ASSOC_REQ_CHECK: return("INPUT_RE_ASSOC_REQ_CHECK");
		case INPUT_RE_ASSOC_REQ_A: return("INPUT_RE_ASSOC_REQ_A");
		case INPUT_RE_ASSOC_REQ_D: return("INPUT_RE_ASSOC_REQ_D");
		case INPUT_RE_ASSOC_REQ_SEC_D: return("INPUT_RE_ASSOC_REQ_SEC_D");
		case INPUT_DIS_ASSOC_STATION: return("INPUT_DIS_ASSOC_STATION");
		case INPUT_CLASS_3: return("INPUT_CLASS_3");
		case INPUT_AUTH_TIMEOUT: return("INPUT_AUTH_TIMEOUT");
		case INPUT_DE_AUTH_MNG_UNICAST: return("INPUT_DE_AUTH_MNG_UNICAST");
		case INPUT_DE_AUTH_MNG_BROADCAST: return("INPUT_DE_AUTH_MNG_BROADCAST");
		case INPUT_DIS_ASSOC_MNG_UNICAST: return("INPUT_DIS_ASSOC_MNG_UNICAST");
		case INPUT_DIS_ASSOC_MNG_BROADCAST: return("INPUT_DIS_ASSOC_MNG_BROADCAST");
		case INPUT_MAC_AUTHORIZE: return("INPUT_MAC_AUTHORIZE");
		case INPUT_MAC_DE_AUTHORIZE: return("INPUT_MAC_DE_AUTHORIZE");
		case INPUT_WDS_LINK_UP: return("INPUT_WDS_LINK_UP");
		case INPUT_WDS_LINK_DOWN: return("INPUT_WDS_LINK_DOWN");
		case INPUT_FRAME_TX_COMPLETE: return("INPUT_FRAME_TX_COMPLETE");
		case INPUT_MADWIFI_WRONG_PSK: return("INPUT_MADWIFI_WRONG_PSK");
		case INPUT_WPS: return("INPUT_WPS");
		case INPUT_MINI: return("INPUT_MINI");
		case INPUT_RADAR: return("INPUT_RADAR");
		case INPUT_WPS_ENROLLEE: return("INPUT_WPS_ENROLLEE");
		case INPUT_STA: return("INPUT_STA");
		case INPUT_GREENAP_PS: return("INPUT_GREENAP_PS");
		case INPUT_EAP_AUTHORIZED: return("INPUT_EAP_AUTHORIZED");
		case INPUT_MWO_INTERFERENCE: return("INPUT_MWO_INTERFERENCE");
		case INPUT_AUTH_EXPIRED: return("INPUT_AUTH_EXPIRED");
		case INPUT_COEXIST_SWITCH: return("INPUT_COEXIST_SWITCH");
		case INPUT_STA_ASSOC: return("INPUT_STA_ASSOC");
		case INPUT_STA_AUTH: return("INPUT_STA_AUTH");
		case INPUT_STA_AUTHORIZATION: return("INPUT_STA_AUTHORIZATION");
		case INPUT_WDS_NO_TIAGGR: return("INPUT_WDS_NO_TIAGGR");
		case INPUT_MAX_NODE_REACHED: return("INPUT_MAX_NODE_REACHED");
		case INPUT_RADAR_DFS_WAIT: return("INPUT_RADAR_DFS_WAIT");
	}
}


