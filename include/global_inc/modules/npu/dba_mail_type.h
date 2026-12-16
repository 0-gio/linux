// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef DBA_MAIL_TYPE_H_
#define DBA_MAIL_TYPE_H_

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
// panjun npu modify

typedef enum {
	DBA_SET_WAIT = 1,
	DBA_SET_NO_WAIT,
	DBA_GET_WAIT,
	DBA_GET_NO_WAIT,
	DBA_OP_MAX_NUM
} DBA_MAIL_FuncType_t;

typedef enum {
	DBA_MAIL_FUNCTION_SET_PRINT_DBA_EN,
	DBA_MAIL_FUNCTION_SET_PRINT_NO_IDLE_EN,
	DBA_MAIL_FUNCTION_SET_CLEAN_NO_IDLE,
	DBA_MAIL_FUNCTION_SET_DBA_TIMER_EN,
	DBA_MAIL_FUNCTION_SET_ONU_STATE,
	DBA_MAIL_FUNCTION_SET_ONU_US_FEC,
	DBA_MAIL_FUNCTION_SET_TCONT_DBA,
	DBA_MAIL_FUNCTION_SET_TCONT_STATE,
	DBA_MAIL_FUNCTION_GET_TCONT_INFO,
	DBA_MAIL_FUNCTION_SET_PLOAMU_FLAG,
	DBA_MAIL_FUNCTION_SW_BWMAP_TEST,
	DBA_MAIL_FUNCTION_SET_OLT_PHY_DATA,
	DBA_MAIL_FUNCTION_GET_OLT_PHY_DATA,
	DBA_MAIL_FUNCTION_SET_OLT_MAC_DATA,
	DBA_MAIL_FUNCTION_GET_OLT_MAC_DATA,
	DBA_MAIL_FUNCTION_SET_TCONT_MAPPING_MODE,
	DBA_MAIL_FUNCTION_SET_OLT_MODE,
	DBA_MAIL_FUNCTION_SET_ALL_BAND_TO_SINGLE_ONU,
	DBA_MAIL_FUNCTION_SET_NEW_DBA_EN,
	DBA_MAIL_FUNCTION_SET_CLEAN_ONU_TX_BURST,
	DBA_MAIL_FUNCTION_GET_ONU_TX_BURST,
	DBA_MAIL_FUNCTION_SET_WAIT_MAX_NUM
} DBA_MAIL_Set_Wait_Func_t;

typedef struct DBA_MAIL_Data {
	uint16_t alloc_id;
	uint16_t fix_band;
	uint16_t max_band;
	uint16_t assure_band;
	uint8_t funcType;
	uint8_t funcId;
	uint8_t get_dba_timer_en;
	uint8_t do_dba_timer_en;
	uint8_t enable;
	uint8_t onu_id;
	uint8_t state;
	uint8_t sw_bwmap_test_flag;
	uint8_t dba_type;
	uint8_t valid;
	uint8_t fec;
	uint8_t tcont_id;
	uint8_t tcont_mapping_mode;
	uint8_t ploamu_flag;
	uint32_t reg;
	uint32_t reg_val;
	uint8_t olt_mode;
	uint8_t all_band_to_single_onu;
} DBA_MAIL_Data_t;

#endif
