// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _DBA_MAIL_H_
#define _DBA_MAIL_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "dba_mail_type.h"
#include "npuMboxAPI.h"
#include <linux/dma-mapping.h>
#include <linux/netdevice.h>
// extern struct device* get_gdmpSram_dev(void);
// extern int host_notify_npuMbox(npuMboxInfo_t *mboxInfo);
extern int dba_npu_info_alloc(DBA_MAIL_Data_t *dba_info);

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
// allena npu modify
static inline int DBA_MAIL_API_SET_OLT_PHY_DATA(uint32_t reg, uint32_t val)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.reg = reg;
	in_data.reg_val = val;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_OLT_PHY_DATA;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_OLT_MAC_DATA(uint32_t reg, uint32_t val)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.reg = reg;
	in_data.reg_val = val;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_OLT_MAC_DATA;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_GET_OLT_PHY_DATA(uint32_t reg, uint32_t *val)
{
	struct DBA_MAIL_Data in_data = { 0 };
	int ret = 0;

	in_data.reg = reg;
	in_data.funcType = DBA_GET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_GET_OLT_PHY_DATA;

	ret = dba_npu_info_alloc(&in_data);
	if (ret == 1) {
		*val = in_data.reg_val;
	}
	return ret;
}

static inline int DBA_MAIL_API_GET_OLT_MAC_DATA(uint32_t reg, uint32_t *val)
{
	struct DBA_MAIL_Data in_data = { 0 };
	int ret = 0;

	in_data.reg = reg;
	in_data.funcType = DBA_GET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_GET_OLT_MAC_DATA;

	ret = dba_npu_info_alloc(&in_data);
	if (ret == 1) {
		*val = in_data.reg_val;
	}

	return ret;
}
/*weho modify oltmode: 0 asym 1 sym*/
static inline int DBA_MAIL_API_SET_OLT_MODE(uint8_t oltmode)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_OLT_MODE;
	in_data.olt_mode = oltmode;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_ALL_BAND_TO_SINGLE_ONU(uint8_t en)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_ALL_BAND_TO_SINGLE_ONU;
	in_data.all_band_to_single_onu = en;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_NEW_DBA_EN(uint8_t en)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_NEW_DBA_EN;
	in_data.enable = en;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_DBA_TIMER_FLAG(unsigned int get_dba_timer_en, unsigned int do_dba_timer_en)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.get_dba_timer_en = get_dba_timer_en;
	in_data.do_dba_timer_en = do_dba_timer_en;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_DBA_TIMER_EN;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_PRINT_DBA_FLAG(unsigned int print_dba_en_flag)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.enable = print_dba_en_flag;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_PRINT_DBA_EN;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_PRINT_DBA_NO_IDLE_FLAG(unsigned int print_dba_en_flag)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.enable = print_dba_en_flag;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_PRINT_NO_IDLE_EN;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_CLEAN_DBA_NO_IDLE_FLAG(unsigned int clean_en_flag)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.enable = clean_en_flag;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_CLEAN_NO_IDLE;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_ONU_STATE(unsigned int onu_id, unsigned int state)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.onu_id = onu_id;
	in_data.state = state;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_ONU_STATE;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_TCONT_DBA(uint32_t alloc_id, uint32_t tcont_id, uint32_t fix_band, uint32_t assure_band,
					     uint32_t max_band, uint32_t dba_type)

{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.alloc_id = alloc_id;
	in_data.fix_band = fix_band;
	in_data.assure_band = assure_band;
	in_data.max_band = max_band;
	in_data.tcont_id = tcont_id;
	in_data.dba_type = dba_type;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_TCONT_DBA;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_TCONT_STATE(uint8_t tcont_id, uint8_t valid)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.tcont_id = tcont_id;
	in_data.valid = valid;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_TCONT_STATE;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_ONU_US_FEC(uint8_t onu_id, uint8_t fec_sts)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.onu_id = onu_id;
	in_data.fec = fec_sts;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_ONU_US_FEC;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_GET_TCONT_INFO(uint32_t tcont_id)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.tcont_id = tcont_id;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_GET_TCONT_INFO;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_PLOAMU_FLAG(uint8_t tcont_id, uint8_t ploamu_flag)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.tcont_id = tcont_id;
	in_data.ploamu_flag = ploamu_flag;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_PLOAMU_FLAG;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_TCONT_MAPPING_MODE(uint8_t mode)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.tcont_mapping_mode = mode;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_TCONT_MAPPING_MODE;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_SW_BWMAP_TEST_FLAG(unsigned int sw_bwmap_test_flag)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.sw_bwmap_test_flag = sw_bwmap_test_flag;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SW_BWMAP_TEST;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_SET_CLEAN_ONU_TX_BURST(uint8_t onu_id)
{
	struct DBA_MAIL_Data in_data = { 0 };

	in_data.onu_id = onu_id;
	in_data.funcType = DBA_SET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_SET_CLEAN_ONU_TX_BURST;

	return dba_npu_info_alloc(&in_data);
}

static inline int DBA_MAIL_API_GET_ONU_TX_BURST(uint8_t onu_id, uint32_t *val)
{
	struct DBA_MAIL_Data in_data = { 0 };
	int ret = 0;

	in_data.onu_id = onu_id;
	in_data.funcType = DBA_GET_WAIT;
	in_data.funcId = DBA_MAIL_FUNCTION_GET_ONU_TX_BURST;

	ret = dba_npu_info_alloc(&in_data);
	if (ret == 1) {
		*val = in_data.reg_val;
	}
	return ret;
}

#endif
