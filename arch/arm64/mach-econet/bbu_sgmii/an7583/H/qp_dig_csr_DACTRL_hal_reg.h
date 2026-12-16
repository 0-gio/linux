// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef QP_DIG_CSR_DACTRL_HAL_REG
#define QP_DIG_CSR_DACTRL_HAL_REG

typedef struct {
	uint32 rg_qp_rx_impcalib_en : 1;
	uint32 rg_pcie_refck_div4 : 1;
	uint32 rg_pcie_device : 1;
	uint32 rsv_3 : 1;
	uint32 rg_qp_xtal_ext_en : 2;
	uint32 rg_pcie_clkrx_en : 1;
	uint32 rg_qp_scan_mode : 1;
	uint32 rg_pcie_ckdet_en : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rg_qp_pll_fbksel : 2;
	uint32 rsv_14 : 1;
	uint32 rg_qp_pll_load_en : 1;
	uint32 rg_qp_pll_bp : 4;
	uint32 rg_qp_pll_ir : 4;
	uint32 rg_qp_pll_br : 3;
	uint32 rsv_27 : 1;
	uint32 rg_qp_pll_ic : 4;
} HAL_QP_DIG_DA_CTRL_0, *pHAL_QP_DIG_DA_CTRL_0;

typedef struct {
	uint32 rg_qp_pll_diven : 3;
	uint32 rsv_3 : 1;
	uint32 rg_qp_pll_bc : 2;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_pll_prediv : 2;
	uint32 rg_qp_pll_refckdiv : 1;
	uint32 rsv_11 : 1;
	uint32 rg_qp_rxdet_en : 1;
	uint32 rg_qp_tx_dem : 2;
	uint32 rsv_15 : 1;
	uint32 rsv_16 : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rsv_20 : 1;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_tx_impcalib_en : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rg_qp_cdr_bpb : 3;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_1, *pHAL_QP_DIG_DA_CTRL_1;

typedef struct {
	uint32 rg_qp_cdr_bpa : 2;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_cdr_fbdiv : 7;
	uint32 rsv_15 : 1;
	uint32 rg_qp_cdr_tcadj : 6;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_cdr_pi_mode : 1;
	uint32 rg_qp_cdr_pi_pwd : 1;
	uint32 rg_qp_lfps_pwd : 1;
	uint32 rsv_27 : 1;
	uint32 rg_qp_eq_rstep2 : 2;
	uint32 rg_qp_eq_rstep1 : 2;
} HAL_QP_DIG_DA_CTRL_2, *pHAL_QP_DIG_DA_CTRL_2;

typedef struct {
	uint32 rg_qp_lfps_deglitch : 2;
	uint32 rg_qp_rx_p1_entry : 1;
	uint32 rg_qp_rx_p3_entry : 1;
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
	uint32 rg_qp_rx_hz : 1;
	uint32 rsv_17 : 1;
	uint32 rsv_18 : 1;
	uint32 rsv_19 : 1;
	uint32 rg_pcie_crsdet_ofst : 4;
	uint32 rg_pcie_crsdet_rstb : 1;
	uint32 rg_pcie_crsdet_en : 1;
	uint32 rg_pcie_clktx_en : 1;
	uint32 rg_qp_syspll_fbdiv_chg : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_3, *pHAL_QP_DIG_DA_CTRL_3;

typedef struct {
	uint32 rg_qp_pll_fbkdiv : 9;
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
} HAL_QP_DIG_DA_CTRL_4, *pHAL_QP_DIG_DA_CTRL_4;

typedef struct {
	uint32 rg_force_rx_leqos_en : 1;
	uint32 rg_force_pll_band : 1;
	uint32 rg_force_cdr_band : 1;
	uint32 rg_force_pll_bias_lpf_en : 1;
	uint32 rg_force_pll_ssc_en : 1;
	uint32 rg_force_pll_autok_vco : 1;
	uint32 rg_force_pll_pwd : 1;
	uint32 rg_force_syspll_pwd : 1;
	uint32 rg_force_xtal_rx_pwd : 1;
	uint32 rg_force_pll_bias_pwd : 1;
	uint32 rg_force_bg_lpf_en : 1;
	uint32 rg_force_biasimr_pwd : 1;
	uint32 rg_force_bias_pwd : 1;
	uint32 rg_force_rx_saosc_en : 1;
	uint32 rg_force_tx_lfps_en : 1;
	uint32 rg_force_tx_lfps : 1;
	uint32 rg_force_tx_drv_en : 1;
	uint32 rg_force_rx_pi_cal_en : 1;
	uint32 rg_force_sigdet_cal_offset : 1;
	uint32 rg_force_sigdet_cal_en : 1;
	uint32 rg_force_sigdet_en : 1;
	uint32 rg_force_tx_ser_en : 1;
	uint32 rg_force_tx_eidle_lp_en : 1;
	uint32 rg_force_tx_data_en : 1;
	uint32 rg_force_rx_afe_pwd : 1;
	uint32 rg_force_rx_cmpwd : 1;
	uint32 rg_force_cdr_lck2ref : 1;
	uint32 rg_force_cdr_autok_vco : 1;
	uint32 rg_force_cdr_pwd : 1;
	uint32 rg_force_syspll_sdm_iso_en : 1;
	uint32 rg_force_syspll_sdm_pwr_on : 1;
	uint32 rg_force_cdr_pi0 : 1;
} HAL_QP_DIG_DA_CTRL_5, *pHAL_QP_DIG_DA_CTRL_5;

typedef struct {
	uint32 rg_force_cdr_pi90 : 1;
	uint32 rg_force_pll_ssc_delta1 : 1;
	uint32 rg_force_pll_ssc_delta : 1;
	uint32 rg_force_pll_ssc_prd : 1;
	uint32 rg_force_syspll_fbdiv : 1;
	uint32 rg_force_syspll_reserve : 1;
	uint32 rg_force_syspll_prediv : 1;
	uint32 rg_force_idrv_0db : 1;
	uint32 rg_force_idrv_3p5db : 1;
	uint32 rg_force_idem_3p5db : 1;
	uint32 rg_force_idrv_6db : 1;
	uint32 rg_force_idem_6db : 1;
	uint32 rg_force_tx_biasi : 1;
	uint32 rg_force_tx_biasi_en : 1;
	uint32 rg_force_tx_eidle_cm : 1;
	uint32 rg_force_cdr_bir : 1;
	uint32 rg_force_cdr_bic : 1;
	uint32 rg_force_cdr_bc : 1;
	uint32 rg_force_cdr_br : 1;
	uint32 rg_force_cdr_kvsel : 1;
	uint32 rg_force_rx_cdr_stable : 1;
	uint32 rg_force_rx_saosc_rst : 1;
	uint32 rg_force_rx_eq_rst : 1;
	uint32 rg_force_rx_eq_en : 1;
	uint32 rg_force_tx_imp_sel : 1;
	uint32 rg_force_rx_imp_sel : 1;
	uint32 rg_force_iext_intr_ctrl : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_6, *pHAL_QP_DIG_DA_CTRL_6;

typedef struct {
	uint32 rg_qp_pll_band : 11;
	uint32 rsv_11 : 1;
	uint32 rg_qp_rx_leqos_en : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_qp_cdr_band : 7;
	uint32 rsv_23 : 1;
	uint32 rg_qp_pll_bias_lpf_en : 1;
	uint32 rg_qp_pll_ssc_en : 1;
	uint32 rg_qp_pll_autok_vco : 1;
	uint32 rg_qp_pll_pwd : 1;
	uint32 rg_qp_syspll_pwd : 1;
	uint32 rg_qp_xtal_rx_pwd : 1;
	uint32 rg_qp_pll_bias_pwd : 1;
	uint32 rg_qp_bg_lpf_en : 1;
} HAL_QP_DIG_DA_CTRL_7, *pHAL_QP_DIG_DA_CTRL_7;

typedef struct {
	uint32 rg_qp_biasimr_pwd : 1;
	uint32 rg_qp_bias_pwd : 1;
	uint32 rg_qp_rx_saosc_en : 1;
	uint32 rg_qp_tx_lfps_en : 1;
	uint32 rg_qp_tx_lfps : 1;
	uint32 rg_qp_tx_drv_en : 1;
	uint32 rg_qp_rx_pi_cal_en : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_sigdet_cal_offset : 5;
	uint32 rg_pcie_sigdet_cal_en : 1;
	uint32 rg_pcie_sigdet_en : 1;
	uint32 rg_qp_tx_ser_en : 1;
	uint32 rg_qp_tx_eidle_lp_en : 1;
	uint32 rg_qp_tx_data_en : 1;
	uint32 rg_qp_rx_afe_pwd : 1;
	uint32 rg_qp_rx_cmpwd : 1;
	uint32 rg_qp_cdr_lck2ref : 1;
	uint32 rg_qp_cdr_autok_vco : 1;
	uint32 rg_qp_cdr_pwd : 1;
	uint32 rg_qp_syspll_sdm_iso_en : 1;
	uint32 rg_qp_syspll_sdm_pwr_on : 1;
	uint32 rsv_25 : 1;
	uint32 rsv_26 : 1;
	uint32 rsv_27 : 1;
	uint32 rsv_28 : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_8, *pHAL_QP_DIG_DA_CTRL_8;

typedef struct {
	uint32 rg_qp_cdr_pi0 : 7;
	uint32 rsv_7 : 1;
	uint32 rg_qp_cdr_pi90 : 7;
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
} HAL_QP_DIG_DA_CTRL_9, *pHAL_QP_DIG_DA_CTRL_9;

typedef struct {
	uint32 rg_qp_pll_ssc_delta1 : 16;
	uint32 rg_qp_pll_ssc_delta : 16;
} HAL_QP_DIG_DA_CTRL_10, *pHAL_QP_DIG_DA_CTRL_10;

typedef struct {
	uint32 rg_qp_syspll_fbdiv : 31;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_11, *pHAL_QP_DIG_DA_CTRL_11;

typedef struct {
	uint32 rsv_0 : 1;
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
	uint32 rg_qp_idrv_0db : 6;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_idrv_3p5db : 6;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_12, *pHAL_QP_DIG_DA_CTRL_12;

typedef struct {
	uint32 rg_qp_idem_3p5db : 6;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_idrv_6db : 6;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_qp_idem_6db : 6;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_tx_biasi : 3;
	uint32 rsv_27 : 1;
	uint32 rg_qp_tx_biasi_en : 1;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_13, *pHAL_QP_DIG_DA_CTRL_13;

typedef struct {
	uint32 rg_qp_tx_eidle_cm : 4;
	uint32 rg_qp_cdr_bir : 1;
	uint32 rg_qp_rx_cdr_stable : 1;
	uint32 rg_qp_rx_saosc_rst : 1;
	uint32 rg_qp_rx_eq_rst : 1;
	uint32 rg_qp_rx_eq_en : 1;
	uint32 rsv_9 : 1;
	uint32 rsv_10 : 1;
	uint32 rsv_11 : 1;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_qp_tx_imp_sel : 5;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_rx_imp_sel : 5;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_14, *pHAL_QP_DIG_DA_CTRL_14;

typedef struct {
	uint32 rsv_0 : 1;
	uint32 rsv_1 : 1;
	uint32 rsv_2 : 1;
	uint32 rsv_3 : 1;
	uint32 rsv_4 : 1;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_cdr_birltr : 5;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_qp_cdr_birltd0 : 5;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_cdr_birltd1 : 5;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_15, *pHAL_QP_DIG_DA_CTRL_15;

typedef struct {
	uint32 rg_qp_cdr_bicltr : 4;
	uint32 rg_qp_cdr_bicltd0 : 4;
	uint32 rg_qp_cdr_bicltd1 : 4;
	uint32 rsv_12 : 1;
	uint32 rsv_13 : 1;
	uint32 rsv_14 : 1;
	uint32 rsv_15 : 1;
	uint32 rg_qp_cdr_bcltr : 5;
	uint32 rsv_21 : 1;
	uint32 rsv_22 : 1;
	uint32 rsv_23 : 1;
	uint32 rg_qp_cdr_bcltd0 : 5;
	uint32 rsv_29 : 1;
	uint32 rsv_30 : 1;
	uint32 rsv_31 : 1;
} HAL_QP_DIG_DA_CTRL_16, *pHAL_QP_DIG_DA_CTRL_16;

typedef struct {
	uint32 rg_qp_cdr_bcltd1 : 5;
	uint32 rsv_5 : 1;
	uint32 rsv_6 : 1;
	uint32 rsv_7 : 1;
	uint32 rg_qp_cdr_brltr : 3;
	uint32 rsv_11 : 1;
	uint32 rg_qp_cdr_brltd0 : 3;
	uint32 rsv_15 : 1;
	uint32 rg_qp_cdr_brltd1 : 3;
	uint32 rg_qp_cdr_kvselltr : 1;
	uint32 rg_qp_cdr_kvselltd0 : 1;
	uint32 rg_qp_cdr_kvselltd1 : 1;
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
} HAL_QP_DIG_DA_CTRL_17, *pHAL_QP_DIG_DA_CTRL_17;

typedef struct {
	uint32 rg_force_qp_pll_bpa : 1;
	uint32 rg_force_qp_pll_bpb : 1;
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
} HAL_QP_DIG_DA_CTRL_18, *pHAL_QP_DIG_DA_CTRL_18;

typedef struct {
	uint32 rg_qp_pll_bpa : 4;
	uint32 rg_qp_pll_bpb : 2;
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
} HAL_QP_DIG_DA_CTRL_19, *pHAL_QP_DIG_DA_CTRL_19;

#endif
