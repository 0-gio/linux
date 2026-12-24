#include "avm_dist_event_gen_endian_external_defines.h"

#include "avm_dist_event_gen_enum_range.h"


/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_pm_info_stat'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_pm_info_stat[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "reserved1",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, reserved1),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_sumact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_sumact),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_sumcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_sumcum),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_systemact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_systemact),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_systemcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_systemcum),
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "system_status",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, system_status),
	},
	[6] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_dspact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_dspact),
	},
	[7] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_dspcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_dspcum),
	},
	[8] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_wlanact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_wlanact),
	},
	[9] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_wlancum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_wlancum),
	},
	[10] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "wlan_devices",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, wlan_devices),
	},
	[11] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "wlan_status",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, wlan_status),
	},
	[12] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_ethact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_ethact),
	},
	[13] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_ethcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_ethcum),
	},
	[14] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "eth_status",
		.size = sizeof(unsigned short),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, eth_status),
	},
	[15] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_abact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_abact),
	},
	[16] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_abcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_abcum),
	},
	[17] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "isdn_status",
		.size = sizeof(unsigned short),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, isdn_status),
	},
	[18] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_dectact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_dectact),
	},
	[19] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_dectcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_dectcum),
	},
	[20] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_battchargeact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_battchargeact),
	},
	[21] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_battchargecum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_battchargecum),
	},
	[22] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "dect_status",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, dect_status),
	},
	[23] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_usbhostact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_usbhostact),
	},
	[24] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_usbhostcum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_usbhostcum),
	},
	[25] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "usb_status",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, usb_status),
	},
	[26] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "act_temperature",
		.size = sizeof(signed char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, act_temperature),
	},
	[27] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "min_temperature",
		.size = sizeof(signed char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, min_temperature),
	},
	[28] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "max_temperature",
		.size = sizeof(signed char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, max_temperature),
	},
	[29] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "avg_temperature",
		.size = sizeof(signed char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, avg_temperature),
	},
	[30] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = 0,
		.name = "rate_lteact",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_lteact),
	},
	[31] = {
		.struct_name =  "convert_message_struct_avm_dist_event_pm_info_stat",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "rate_ltecum",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_pm_info_stat, rate_ltecum),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_cpmac_port'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_cpmac_port[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = 0,
		.name = "cable",
		.size = sizeof(uint8_t),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, cable),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = 0,
		.name = "link",
		.size = sizeof(uint8_t),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, link),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = 0,
		.name = "speed100",
		.size = sizeof(uint8_t),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, speed100),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = 0,
		.name = "fullduplex",
		.size = sizeof(uint8_t),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, fullduplex),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = 0,
		.name = "speed",
		.size = sizeof(enum avm_dist_event_ethernet_speed),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, speed),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_ethernet_speed,
		.enumName = "enum_table_avm_dist_event_ethernet_speed"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_cpmac_port",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "maxspeed",
		.size = sizeof(enum avm_dist_event_ethernet_speed),
		.offset = __builtin_offsetof(struct avm_dist_cpmac_port, maxspeed),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_ethernet_speed,
		.enumName = "enum_table_avm_dist_event_ethernet_speed"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_source_unregister'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_source_unregister[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_source_unregister",
		.flags = 0,
		.name = "id_mask",
		.size = sizeof(uint64_t),
		.offset = __builtin_offsetof(struct avm_dist_event_source_unregister, id_mask),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_source_unregister",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "name",
		.size = sizeof(char) * 32,
		.offset = __builtin_offsetof(struct avm_dist_event_source_unregister, name),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_data'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_data[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_data",
		.flags = ENDIAN_CONVERT_SELECT | 0,
		.name = "type",
		.size = sizeof(enum avm_dist_event_data_type),
		.offset = __builtin_offsetof(struct avm_dist_event_data, type),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_data_type,
		.enumName = "enum_table_avm_dist_event_data_type"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_data",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_SELECT_ENTRY | ENDIAN_CONVERT_IGNORE | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "data",
		.substruct = convert_message_union_avm_dist_event_data_union,
		.offset = __builtin_offsetof(struct avm_dist_event_data, data),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_powermanagment_status'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_powermanagment_status[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_powermanagment_status",
		.flags = ENDIAN_CONVERT_SELECT | 0,
		.name = "type",
		.size = sizeof(enum _powermanagment_status_type),
		.offset = __builtin_offsetof(struct avm_dist_event_powermanagment_status, type),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table__powermanagment_status_type,
		.enumName = "enum_table__powermanagment_status_type"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_powermanagment_status",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_SELECT_ENTRY | ENDIAN_CONVERT_IGNORE | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "param",
		.substruct = convert_message_union___powermanagment_status_union,
		.offset = __builtin_offsetof(struct avm_dist_event_powermanagment_status, param),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_sink_unregister'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_sink_unregister[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_sink_unregister",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "id_mask",
		.size = sizeof(uint64_t),
		.offset = __builtin_offsetof(struct avm_dist_event_sink_unregister, id_mask),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_telefonprofile'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_telefonprofile[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_telefonprofile",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "on",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_telefonprofile, on),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_message'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_message[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = 0,
		.name = "magic",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_message, magic),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = 0,
		.name = "nonce",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_message, nonce),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = 0,
		.name = "flags",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_message, flags),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = 0,
		.name = "result",
		.size = sizeof(int32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_message, result),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = ENDIAN_CONVERT_SELECT | 0,
		.name = "type",
		.size = sizeof(enum avm_dist_event_msg_type),
		.offset = __builtin_offsetof(struct avm_dist_event_message, type),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_msg_type,
		.enumName = "enum_table_avm_dist_event_msg_type"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_event_message",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_SELECT_ENTRY | ENDIAN_CONVERT_IGNORE | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "message",
		.substruct = convert_message_union_avm_dist_event_message_union,
		.offset = __builtin_offsetof(struct avm_dist_event_message, message),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_ping'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_ping[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_ping",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "seq",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_ping, seq),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_led_status'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_led_status[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_status",
		.flags = 0,
		.name = "id",
		.size = sizeof(enum avm_dist_event_led_id),
		.offset = __builtin_offsetof(struct avm_dist_event_led_status, id),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_led_id,
		.enumName = "enum_table_avm_dist_event_led_id"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_status",
		.flags = 0,
		.name = "state",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_status, state),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_status",
		.flags = 0,
		.name = "param_len",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_status, param_len),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_status",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "params",
		.size = sizeof(unsigned char) * 245,
		.offset = __builtin_offsetof(struct avm_dist_event_led_status, params),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_push_button'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_push_button[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_push_button",
		.flags = 0,
		.name = "key",
		.size = sizeof(enum avm_dist_event_push_button_key),
		.offset = __builtin_offsetof(struct avm_dist_event_push_button, key),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_push_button_key,
		.enumName = "enum_table_avm_dist_event_push_button_key"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_push_button",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "pressed",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_push_button, pressed),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_source_trigger'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_source_trigger[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_source_trigger",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "id",
		.size = sizeof(enum avm_dist_event_id),
		.offset = __builtin_offsetof(struct avm_dist_event_source_trigger, id),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_id,
		.enumName = "enum_table_avm_dist_event_id"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_source_register'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_source_register[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_source_register",
		.flags = 0,
		.name = "id_mask",
		.size = sizeof(uint64_t),
		.offset = __builtin_offsetof(struct avm_dist_event_source_register, id_mask),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_source_register",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "name",
		.size = sizeof(char) * 32,
		.offset = __builtin_offsetof(struct avm_dist_event_source_register, name),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_cpmac'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_cpmac[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpmac",
		.flags = 0,
		.name = "ports",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_cpmac, ports),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpmac",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "port",
		.substruct = convert_message_struct_avm_dist_cpmac_port,
		.offset = __builtin_offsetof(struct avm_dist_event_cpmac, port),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_sink_trigger'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_sink_trigger[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_sink_trigger",
		.flags = 0,
		.name = "id",
		.size = sizeof(enum avm_dist_event_id),
		.offset = __builtin_offsetof(struct avm_dist_event_sink_trigger, id),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_avm_dist_event_id,
		.enumName = "enum_table_avm_dist_event_id"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_sink_trigger",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "data",
		.substruct = convert_message_struct_avm_dist_event_data,
		.offset = __builtin_offsetof(struct avm_dist_event_sink_trigger, data),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_cpu_idle'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_cpu_idle[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = 0,
		.name = "cpu_idle",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, cpu_idle),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = 0,
		.name = "dsl_dsp_idle",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, dsl_dsp_idle),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = 0,
		.name = "voice_dsp_idle",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, voice_dsp_idle),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = 0,
		.name = "mem_strictlyused",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, mem_strictlyused),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = 0,
		.name = "mem_cacheused",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, mem_cacheused),
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_event_cpu_idle",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "mem_physfree",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_cpu_idle, mem_physfree),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_unserialised'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_unserialised[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_unserialised",
		.flags = 0,
		.name = "evnt_id",
		.size = sizeof(uint64_t),
		.offset = __builtin_offsetof(struct avm_dist_event_unserialised, evnt_id),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_unserialised",
		.flags = 0,
		.name = "data_len",
		.size = sizeof(uint32_t),
		.offset = __builtin_offsetof(struct avm_dist_event_unserialised, data_len),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_unserialised",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "data",
		.size = sizeof(unsigned char),
		.offset = __builtin_offsetof(struct avm_dist_event_unserialised, data),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_sink_register'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_sink_register[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_sink_register",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "id_mask",
		.size = sizeof(uint64_t),
		.offset = __builtin_offsetof(struct avm_dist_event_sink_register, id_mask),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_wlan'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_wlan[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "u1",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, u1),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "event",
		.size = sizeof(enum wlan_event),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, event),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_wlan_event,
		.enumName = "enum_table_wlan_event"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "info",
		.size = sizeof(enum wlan_info),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, info),
#ifdef WIRESHARK_PLUGIN
		.enumInfo = enum_table_wlan_info,
		.enumName = "enum_table_wlan_info"
#endif /*--- #ifdef WIRESHARK_PLUGIN ---*/
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "status",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, status),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "u2",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, u2),
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "if_name",
		.size = sizeof(char) * 16,
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, if_name),
	},
	[6] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = 0,
		.name = "ev_initiator",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, ev_initiator),
	},
	[7] = {
		.struct_name =  "convert_message_struct_avm_dist_event_wlan",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "ev_reason",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_wlan, ev_reason),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_temperature'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_temperature[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_temperature",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "temperature",
		.size = sizeof(int),
		.offset = __builtin_offsetof(struct avm_dist_event_temperature, temperature),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'struct avm_dist_event_led_info'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_struct_avm_dist_event_led_info[] = {
	[0] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "mode",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, mode),
	},
	[1] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "param1",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, param1),
	},
	[2] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "param2",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, param2),
	},
	[3] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "gpio_driver_type",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, gpio_driver_type),
	},
	[4] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "gpio",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, gpio),
	},
	[5] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = 0,
		.name = "pos",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, pos),
	},
	[6] = {
		.struct_name =  "convert_message_struct_avm_dist_event_led_info",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "name",
		.size = sizeof(char) * 32,
		.offset = __builtin_offsetof(struct avm_dist_event_led_info, name),
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'union __powermanagment_status_union'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_union___powermanagment_status_union[] = {
	[_powermanagment_status_type_dsl] = {
		.struct_name =  "convert_message_union___powermanagment_status_union",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "dsl_status",
		.size = sizeof(unsigned int),
		.offset = __builtin_offsetof(union __powermanagment_status_union, dsl_status)
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'union avm_dist_event_message_union'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_union_avm_dist_event_message_union[] = {
	[avm_dist_event_source_register_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "source_register",
		.substruct = convert_message_struct_avm_dist_event_source_register,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, source_register)
	},
	[avm_dist_event_source_unregister_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "source_unregister",
		.substruct = convert_message_struct_avm_dist_event_source_unregister,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, source_unregister)
	},
	[avm_dist_event_source_trigger_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "source_trigger",
		.substruct = convert_message_struct_avm_dist_event_source_trigger,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, source_trigger)
	},
	[avm_dist_event_sink_register_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "sink_register",
		.substruct = convert_message_struct_avm_dist_event_sink_register,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, sink_register)
	},
	[avm_dist_event_sink_unregister_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "sink_unregister",
		.substruct = convert_message_struct_avm_dist_event_sink_unregister,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, sink_unregister)
	},
	[avm_dist_event_sink_trigger_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "sink_trigger",
		.substruct = convert_message_struct_avm_dist_event_sink_trigger,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, sink_trigger)
	},
	[avm_dist_event_ping_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_message_union",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "ping",
		.substruct = convert_message_struct_avm_dist_event_ping,
		.offset = __builtin_offsetof(union avm_dist_event_message_union, ping)
	},
};

/*------------------------------------------------------------------------------------------*\
 * Endian Convert-Table for: 'union avm_dist_event_data_union'
\*------------------------------------------------------------------------------------------*/
struct _endian_convert convert_message_union_avm_dist_event_data_union[] = {
	[avm_dist_event_push_button_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "push_button",
		.substruct = convert_message_struct_avm_dist_event_push_button,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, push_button)
	},
	[avm_dist_event_cpmac_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "cpmac",
		.substruct = convert_message_struct_avm_dist_event_cpmac,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, cpmac)
	},
	[avm_dist_event_led_status_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "led_status",
		.substruct = convert_message_struct_avm_dist_event_led_status,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, led_status)
	},
	[avm_dist_event_led_info_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "led_info",
		.substruct = convert_message_struct_avm_dist_event_led_info,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, led_info)
	},
	[avm_dist_event_telefonprofile_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "telefonprofile",
		.substruct = convert_message_struct_avm_dist_event_telefonprofile,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, telefonprofile)
	},
	[avm_dist_event_temperature_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "temperature",
		.substruct = convert_message_struct_avm_dist_event_temperature,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, temperature)
	},
	[avm_dist_event_powermanagment_status_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "powermanagment_status",
		.substruct = convert_message_struct_avm_dist_event_powermanagment_status,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, powermanagment_status)
	},
	[avm_dist_event_cpu_idle_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "cpu_idle",
		.substruct = convert_message_struct_avm_dist_event_cpu_idle,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, cpu_idle)
	},
	[avm_dist_event_pm_info_stat_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "pm_info_stat",
		.substruct = convert_message_struct_avm_dist_event_pm_info_stat,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, pm_info_stat)
	},
	[avm_dist_event_unserialised_type] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | 0,
		.name = "unserialised",
		.substruct = convert_message_struct_avm_dist_event_unserialised,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, unserialised)
	},
	[avm_dist_event_id_wlan_client_status] = {
		.struct_name =  "convert_message_union_avm_dist_event_data_union",
		.flags = ENDIAN_CONVERT_LAST | ENDIAN_CONVERT_LAST_ARRAY_ITEM | 0,
		.name = "wlan",
		.substruct = convert_message_struct_avm_dist_event_wlan,
		.offset = __builtin_offsetof(union avm_dist_event_data_union, wlan)
	},
};
