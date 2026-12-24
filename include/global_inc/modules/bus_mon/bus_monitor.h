#ifndef __LINUX_BUS_MONITOR_H__
#define __LINUX_BUS_MONITOR_H__

// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#define REG_SIZE 32

typedef struct {
	unsigned int mon_idx;
	unsigned int master_id;
	unsigned int addr_max;
	unsigned int addr_min;
	int wr_sel;
} pbus_mon_t;

typedef struct {
	unsigned long long mon_acc_cnt;
	unsigned long long mon_acc_prd;
	unsigned int mon_acc_max;
	unsigned long long mon_acc_total;
} pbus_mon_cnt_t;

typedef struct {
	unsigned int mon_idx;
	unsigned int master_id;
} rbus_mon_t;

typedef struct {
	unsigned int mon_idx;
	unsigned long long mon_vld_cnt;
	unsigned long long mon_idle_cnt;
} rbus_mon_cnt_t;

typedef union {
	pbus_mon_cnt_t pbus_cnt;
	rbus_mon_cnt_t rbus_cnt;
} mon_cnt_t;

enum HOST_PBUS_PORT {
	P_CPU,
	P_GDMA,
	P_SPI,
	P_CRYPTO,
	P_WOE0,
	P_WOE1,
	P_NPU,
	P_THERM,
	P_I2C2RBUS,
	P_EMMC,
	P_NPU_PCIE0,
	P_NPU_PCIE1,
	P_NPU_PCIE2
};

enum HOST_RBUS_PORT {
	R_PCM,
	R_GDMA,
	R_USB_P0,
	R_PCIE1,
	R_DFD,
	R_SPI,
	R_EMMC,
	R_CRYPTO,
	R_XPON,
	R_USB_P1,
	R_PCI2,
	R_WDMA1,
	R_WOE0,
	R_WOE1,
	R_WDMA0,
	R_HSDMA,
	R_FEPPE,
	R_FEPDMA,
	R_QDMA,
	R_FETDMA,
	R_NPU,
	R_PCIE0,
	R_CPU
};

#endif
