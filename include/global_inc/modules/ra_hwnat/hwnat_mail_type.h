// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef HWNAT_MAIL_TYPE_H_
#define HWNAT_MAIL_TYPE_H_

typedef enum {
	HWNAT_MAIL_FUNCTION_SET_WAIT_BASE = 0,
	HWNAT_MAIL_FUNCTION_SET_WAIT_HWNAT_INIT,
	HWNAT_MAIL_FUNCTION_SET_WAIT_HWNAT_DEINIT,
	HWNAT_MAIL_FUNCTION_SET_WAIT_API,
	HWNAT_MAIL_FUNCTION_SET_WAIT_FLOW_STATS_SETUP,
	HWNAT_MAIL_FUNCTION_SET_WAIT_L4S_SETUP,
	HWNAT_MAIL_FUNCTION_SET_WAIT_MAX_NUM
} HWNAT_MAIL_Set_Wait_Func_t;

typedef enum {
	PPE2_SRAM_SET_ONE_ENTRY = 0,
	SRAM_SET_ONE_ENTRY,
	SRAM_SET_ENTRY_VALUE,
	SRAM_SET_ENTRY_TO_ZERO,
} _hwnat_set_func_id;

#ifdef ARHT_NPU_L4S_UPSTREAM
typedef enum {
	L4S_SET_DISABLE = 0,
	L4S_SET_ENABLE,
	L4S_SET_DEBUG,
	L4S_SET_QID,
	L4S_SET_WIFI_DISABLE,
	L4S_SET_WIFI_ENABLE,
	L4S_SET_QDMA_WATER_MARK,
	L4S_SET_WIFI_WATER_MARK_HIGH,
	L4S_SET_WIFI_WATER_MARK_LOW,
	L4S_SET_WIFI_PKT_WATER_MARK,
	L4S_SET_MAX_NUM
} L4S_SET_CMD_t;
#endif

typedef struct hwnat_init_variable {
	unsigned char tcsupport_cds_val;
	unsigned char tcsupport_xpon_hal_api_ng_val;
	unsigned char tcsupport_wan_xsi_val;
	unsigned char tcsupport_ct_joyme4_val;
	unsigned char tcsupport_max_packet_2000_val;
	int gPpeType;
	int g_wan_mode;
	int ae_wan_sel;
} hwnat_init_variable_t;

typedef struct _hwnat_set_api {
	_hwnat_set_func_id func_id;
	unsigned int data_size;
	unsigned int hwnat_mailbox_data;
} hwnat_set_api_t;

#ifdef ARHT_NPU_L4S_UPSTREAM
typedef struct l4s_set_mailbox {
	L4S_SET_CMD_t set_cmd;
	unsigned int set_water_mark;
} l4s_set_t;
#endif
typedef struct HWNAT_MAIL_Data {
	unsigned int funcType;
	unsigned int funcId;
	union {
		hwnat_init_variable_t hwnat_init_var;
		hwnat_set_api_t hwnat_set_api;
#ifdef ARHT_NPU_L4S_UPSTREAM
		l4s_set_t l4s_set;
#endif
	} hwnat_mail_private;
} HWNAT_MAIL_Data_t;

typedef int (*hwnat_mail_api_op_t)(HWNAT_MAIL_Data_t *hwnat_mail_data);
typedef int (*hwnat_api_op_t)(HWNAT_MAIL_Data_t *hwnat_mail_data);

#endif
