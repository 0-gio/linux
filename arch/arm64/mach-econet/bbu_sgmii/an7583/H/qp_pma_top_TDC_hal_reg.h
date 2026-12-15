// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef QP_PMA_TOP_TDC_HAL_REG
#define QP_PMA_TOP_TDC_HAL_REG

typedef struct {
	uint32 rg_lcpll_force_on : 1;
	uint32 rg_ncpo_det_en : 1;
	uint32 rg_ncpo_los_hold_en : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_hw_ctrl_mode : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_en_inv : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_sw_lcpll_en : 1;
	uint32 rg_tdc_lck2ref_sel : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rg_tdc_ck_en_and_los : 1;
	uint32 rg_tdc_los_inv : 1;
	uint32 rg_int_los_inv : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_PWCTL_SETTING_0, *pHAL_SS_LCPLL_PWCTL_SETTING_0;

typedef struct {
	uint32 rg_lcpll_man_pwdb : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_en_timer : 8;
	uint32 rg_lcpll_pcw_man_load_timer : 8;
	uint32 rg_lcpll_ck_stb_timer : 8;
} HAL_SS_LCPLL_PWCTL_SETTING_1, *pHAL_SS_LCPLL_PWCTL_SETTING_1;

typedef struct {
	uint32 rg_tdc_ck_stb_timer : 8;
	uint32 rg_tdc_mst_en : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_ncpo_ana_msb : 2;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_PWCTL_SETTING_2, *pHAL_SS_LCPLL_PWCTL_SETTING_2;

typedef struct {
	uint32 rg_lcpll_ledck_div : 4;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rsv_8 : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_PWCTL_DBG_SETTING, *pHAL_SS_LCPLL_PWCTL_DBG_SETTING;

typedef struct {
	uint32 rg_lcpll_tdc_dig_pwdb : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_dpma_autopw_en : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_dpma_dds1_pwdb : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_dpma_dds1_iso_disable : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PW_0, *pHAL_SS_LCPLL_TDC_PW_0;

typedef struct {
	uint32 rg_lcpll_dpma_dds1_iso_disable_dly : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_dpma_dds1_rstb_dly : 2;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_dpma_dds1_rstb : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_dpma_dds1_pcw_ncpo_chg : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PW_1, *pHAL_SS_LCPLL_TDC_PW_1;

typedef struct {
	uint32 rg_lcpll_dpma_dds1_pcw_ncpo_chg_dly : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_dpma_dds1_ncpo_en : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_dpma_dds1_ncpo_en_dly : 2;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_dpma_txpll1_ddsfbk_en : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PW_2, *pHAL_SS_LCPLL_TDC_PW_2;

typedef struct {
	uint32 rg_lcpll_dpma_txpll1_ddsfbk_en_dly : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_tdc_cal_trig : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdc_cal_trig_dly : 3;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdc_cal : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PW_3, *pHAL_SS_LCPLL_TDC_PW_3;

typedef struct {
	uint32 rg_lcpll_tdc_cal_bw : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_tdc_cal_offset : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdc_en : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdc_sigdet_cg : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PW_4, *pHAL_SS_LCPLL_TDC_PW_4;

typedef struct {
	uint32 rg_lcpll_tdc_en_mux : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_tdc_autoen : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_autok_tdc : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdc_sync_in_mode : 1;
	uint32 rg_ncpo_start_dly_en : 1;
	uint32 rg_tdc_start_cnt_clr : 1;
	uint32 rsv_27 : 1;
	uint32 rg_tdc_start_cnt : 4;
} HAL_SS_LCPLL_TDC_PW_5, *pHAL_SS_LCPLL_TDC_PW_5;

typedef struct {
	uint32 rg_lcpll_pon_rx_cdr_divtdc : 3;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_ki : 3;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdc_offset : 11;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_0, *pHAL_SS_LCPLL_TDC_FLT_0;

typedef struct {
	uint32 rg_lcpll_gpon_sel : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_a_tdc : 4;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdc_gain : 11;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_1, *pHAL_SS_LCPLL_TDC_FLT_1;

typedef struct {
	uint32 rg_lcpll_ncpo_value : 31;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_2, *pHAL_SS_LCPLL_TDC_FLT_2;

typedef struct {
	uint32 rg_lcpll_ncpo_shift : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_ncpo_load : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_ncpo_hold : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdc_swrst : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rg_sdm_upd : 1;
	uint32 rg_sdm_upd_disb : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_3, *pHAL_SS_LCPLL_TDC_FLT_3;

typedef struct {
	uint32 rg_lcpll_tdcen_rst_dlf : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_tdc_rst : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdcen_chk_lck2ref : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdcen_wait_lck2ref : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_4, *pHAL_SS_LCPLL_TDC_FLT_4;

typedef struct {
	uint32 rg_lcpll_tdc_waitlck_pre_dly : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_tdc_waitlck_pos_dly : 3;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_tdc_autopw_ncpo : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_ncpo_chg : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_5, *pHAL_SS_LCPLL_TDC_FLT_5;

typedef struct {
	uint32 rg_lcpll_ncpo_chg_mask : 5;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_lcpll_ncpo_chg_delay : 2;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_lcpll_dlf_mult_en : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_lcpll_tdc_pcw_sub1en : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_6, *pHAL_SS_LCPLL_TDC_FLT_6;

typedef struct {
	uint32 rg_lcpll_tdcck_inv_en : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rsv_8 : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_FLT_7, *pHAL_SS_LCPLL_TDC_FLT_7;

typedef struct {
	uint32 rg_lcpll_pon_hrdds_pcw_ncpo_gpon : 31;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PCW_1, *pHAL_SS_LCPLL_TDC_PCW_1;

typedef struct {
	uint32 rg_lcpll_pon_hrdds_pcw_ncpo_epon : 31;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_PCW_2, *pHAL_SS_LCPLL_TDC_PCW_2;

typedef struct {
	uint32 ro_lcpll_tdc_tdcpw_st : 4;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 ro_lcpll_tdc_st : 5;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 ro_lcpll_tdc_dig : 12;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_RO_1, *pHAL_SS_LCPLL_TDC_RO_1;

typedef struct {
	uint32 ro_lcpll_tdc_dlf_gain : 20;
	uint32 ro_lcpll_tdc_dpma_dds1_pcw_ncpo_chg : 1;
	uint32 ro_lcpll_tdc_dpma_dds1_ncpo_en : 1;
	uint32 ro_lcpll_tdc_dpma_dds1_rstb : 1;
	uint32 ro_lcpll_tdc_dpma_dds1_iso_disable : 1;
	uint32 ro_lcpll_tdc_dpma_dds1_pwdb : 1;
	uint32 ro_lcpll_tdc_en_lck2ref_rst : 1;
	uint32 ro_lcpll_tdc_dpma_rx_ck_stb : 1;
	uint32 ro_lcpll_tdc_dpma_tdc_en : 1;
	uint32 ro_lcpll_tdc_dpma_tdc_cal_bw : 1;
	uint32 ro_lcpll_tdc_dpma_tdc_cal_offset : 1;
	uint32 ro_lcpll_tdc_dpma_txpll1_ddsfbk_en : 1;
	uint32 ro_lcpll_tdc_dpma_tdc_ck_stb : 1;
} HAL_SS_LCPLL_TDC_RO_2, *pHAL_SS_LCPLL_TDC_RO_2;

typedef struct {
	uint32 ro_lcpll_tdc_offset : 11;
	uint32 ro_lcpll_tdc_cal_done : 1;
	uint32 ro_lcpll_tdc_en : 1;
	uint32 ro_lcpll_tdc_decode : 3;
	uint32 ro_lcpll_tdc_gain : 11;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_RO_3, *pHAL_SS_LCPLL_TDC_RO_3;

typedef struct {
	uint32 ro_lcpll_tdc_dpma_dds1_pcw_ncpo : 31;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_RO_4, *pHAL_SS_LCPLL_TDC_RO_4;

typedef struct {
	uint32 ro_lcpll_tdc_dpma_tdc_leadlag : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 ro_lcpll_tdc_dpma_tdc_d : 8;
	uint32 ro_lcpll_tdc_dpma_tdc_c : 8;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_RO_5, *pHAL_SS_LCPLL_TDC_RO_5;

typedef struct {
	uint32 rg_lcpll_ki_hold : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rsv_8 : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_TDC_CTRL_0, *pHAL_SS_LCPLL_TDC_CTRL_0;

typedef struct {
	uint32 eee_lcpll_hold : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 tdc_sync_pcw_ncpo_chg : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_0, *pHAL_SS_LCPLL_0;

typedef struct {
	uint32 tdc_sync_pcw_ncpo : 31;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_1, *pHAL_SS_LCPLL_1;

typedef struct {
	uint32 flagl_sel : 8;
	uint32 flagh_sel : 8;
	uint32 lcpll_top_flagl_en : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 lcpll_top_flagh_en : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_SS_LCPLL_2, *pHAL_SS_LCPLL_2;

typedef struct {
	uint32 ro_dlf_gain_new : 8;
	uint32 ro_dlf_gain_rund_new : 8;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_TDC_DLF_GAIN_STATUS, *pHAL_TDC_DLF_GAIN_STATUS;

typedef struct {
	uint32 ro_dlf_gain_new_org : 20;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_dlf_mode_sel : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rg_dlf_gain_latch : 1;
} HAL_TDC_DLF_MODE_SETTING, *pHAL_TDC_DLF_MODE_SETTING;

typedef struct {
	uint32 rg_tdc_ncpo_hold_release_time : 16;
	uint32 rg_tdc_los_hold_mux : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rg_ncpo_toggle : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_ncpo_hold_en : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_CTRL_0, *pHAL_TDC_HOLD_CTRL_0;

typedef struct {
	uint32 rg_ncpo_up_thred : 31;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_CTRL_1, *pHAL_TDC_HOLD_CTRL_1;

typedef struct {
	uint32 rg_ncpo_dwn_thred : 31;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_CTRL_2, *pHAL_TDC_HOLD_CTRL_2;

typedef struct {
	uint32 ro_ncpo_output : 31;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_STATUS_0, *pHAL_TDC_HOLD_STATUS_0;

typedef struct {
	uint32 ro_ncpo_max_output : 31;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_STATUS_1, *pHAL_TDC_HOLD_STATUS_1;

typedef struct {
	uint32 ro_ncpo_min_output : 31;
	uint32 rsv_31 : 1;
} HAL_TDC_HOLD_STATUS_2, *pHAL_TDC_HOLD_STATUS_2;

typedef struct {
	uint32 rg_ncpo_clr : 1;
	uint32 rg_ncpo_flag_clr : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rsv_8 : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rsv_24 : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_TDC_CLR_0, *pHAL_TDC_CLR_0;

#endif
