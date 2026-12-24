// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef WIFI_MAIL_TYPE_H_
#define WIFI_MAIL_TYPE_H_

#include <ecnt_event_global/ecnt_event_bootargs_serdes.h>
/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#ifndef NULL
#define NULL 0
#endif

#define INTERFACE_2G 0
#define INTERFACE_5G 1

#define NPU_MAILBOX_ERROR 0
#define NPU_MAILBOX_SUCCESS 1
#define MAX_SSID_PER_BAND 16

#define MAX_PER_ENTRY 128
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
#ifndef WIFI_RX_BUF_ID_DEBUG
#define WIFI_RX_BUF_ID_DEBUG 0
#endif
#endif
typedef enum {
	WIFI_MAIL_FUNCTION_SET_WAIT_PCIE_ADDR = 0,
	WIFI_MAIL_FUNCTION_SET_WAIT_DESC,
	WIFI_MAIL_FUNCTION_SET_WAIT_NPU_INIT_DONE,
	WIFI_MAIL_FUNCTION_SET_WAIT_TRAN_TO_CPU,
	WIFI_MAIL_FUNCTION_SET_WAIT_BA_WIN_SIZE,
	WIFI_MAIL_FUNCTION_SET_WAIT_DRIVER_MODEL,
	WIFI_MAIL_FUNCTION_SET_WAIT_DEL_STA,
	WIFI_MAIL_FUNCTION_SET_WAIT_DRAM_BA_NODE_ADDR,
	WIFI_MAIL_FUNCTION_SET_WAIT_PKT_BUF_ADDR,
	WIFI_MAIL_FUNCTION_SET_WAIT_IS_TEST_NOBA,
	WIFI_MAIL_FUNCTION_SET_WAIT_FLUSHONE_TIMEOUT,
	WIFI_MAIL_FUNCTION_SET_WAIT_FLUSHALL_TIMEOUT,
	WIFI_MAIL_FUNCTION_SET_WAIT_IS_FORCE_TO_CPU,
	WIFI_MAIL_FUNCTION_SET_WAIT_PCIE_STATE,
	WIFI_MAIL_FUNCTION_SET_WAIT_PCIE_PORT_TYPE,
	WIFI_MAIL_FUNCTION_SET_WAIT_ERROR_RETRY_TIMES,
	WIFI_MAIL_FUNCTION_SET_WAIT_BAR_INFO,
	WIFI_MAIL_FUNCTION_SET_WAIT_FAST_FLAG,
	WIFI_MAIL_FUNCTION_SET_WAIT_NPU_BAND0_ONCPU,
	WIFI_MAIL_FUNCTION_SET_WAIT_TX_RING_PCIE_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	WIFI_MAIL_FUNCTION_SET_WAIT_TX_DESC_HW_BASE, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	WIFI_MAIL_FUNCTION_SET_WAIT_TX_BUF_SPACE_HW_BASE, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	WIFI_MAIL_FUNCTION_SET_WAIT_RX_RING_FOR_TXDONE_HW_BASE, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	WIFI_MAIL_FUNCTION_SET_WAIT_TX_PKT_BUF_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	WIFI_MAIL_FUNCTION_SET_WAIT_INODE_TXRX_REG_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_SET_WAIT_INODE_DEBUG_FLAG, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_SET_WAIT_INODE_HW_CFG_INFO, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_SET_WAIT_INODE_STOP_ACTION, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_SET_WAIT_INODE_PCIE_SWAP, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_SET_WAIT_RATELIMIT_CTRL,
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
#if IS_ENABLED(CONFIG_TCSUPPORT_CHIP_VARIANT_CONFIG)
	WIFI_MAIL_FUNCTION_SET_WAIT_HWNAT_INIT,
#endif
#endif
	WIFI_MAIL_FUNCTION_SET_WAIT_ARHT_CHIP_INFO,
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
	WIFI_MAIL_FUNCTION_SET_WAIT_TX_BUF_CHECK_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
#if WIFI_RX_BUF_ID_DEBUG
	WIFI_MAIL_FUNCTION_SET_WAIT_DEBUG_ARRAY_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
#endif
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
	WIFI_MAIL_FUNCTION_SET_TOKEN_SIZE,
#endif
	WIFI_MAIL_FUNCTION_SET_WAIT_MAX_NUM
} WIFI_MAIL_Set_Wait_Func_t;

typedef enum {
	WIFI_MAIL_FUNCTION_SET_NO_WAIT_BASE = 0,

	WIFI_MAIL_FUNCTION_SET_NO_WAIT_MAX_NUM
} WIFI_MAIL_Set_noWait_Func_t;

typedef enum {
	WIFI_MAIL_FUNCTION_GET_WAIT_NPU_INFO = 0,
	WIFI_MAIL_FUNCTION_GET_WAIT_LAST_RATE,
	WIFI_MAIL_FUNCTION_GET_WAIT_COUNTER,
	WIFI_MAIL_FUNCTION_GET_WAIT_DBG_COUNTER,
	WIFI_MAIL_FUNCTION_GET_WAIT_RXDESC_BASE,
	WIFI_MAIL_FUNCTION_GET_WAIT_WCID_DBG_COUNTER,
	WIFI_MAIL_FUNCTION_GET_WAIT_DMA_ADDR, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_GET_WAIT_RING_SIZE, // IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
	WIFI_MAIL_FUNCTION_GET_WAIT_MDC_LOCK_ADDRESS,
	WIFI_MAIL_FUNCTION_GET_WAIT_DUMP_MAPPING,
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
	WIFI_MAIL_FUNCTION_GET_WAIT_NPU_VERSION,
#endif
	WIFI_MAIL_FUNCTION_GET_WAIT_MAX_NUM
} WIFI_MAIL_Get_Wait_Func_t;

typedef enum {
	WIFI_MAIL_FUNCTION_GET_NO_WAIT_BASE = 0,

	WIFI_MAIL_FUNCTION_GET_NO_WAIT_MAX_NUM
} WIFI_MAIL_Get_noWait_Func_t;

typedef enum {
	SET_WAIT = 1,
	SET_NO_WAIT,
	GET_WAIT,
	GET_NO_WAIT,

	OP_MAX_NUM
} WIFI_MAIL_FuncType_t;

typedef struct npu_info {
	unsigned int info;
} npu_info_t;

typedef struct last_rate {
	unsigned int perSta;
	unsigned int total;
} last_rate_t;

typedef struct counter {
	unsigned int txCount;

	unsigned long long rxCount2G[MAX_SSID_PER_BAND];
	unsigned long long rxCount5G[MAX_SSID_PER_BAND];
	unsigned long long rxByteCount2G[MAX_SSID_PER_BAND];
	unsigned long long rxByteCount5G[MAX_SSID_PER_BAND];
	unsigned char omacIdx5G[MAX_SSID_PER_BAND];
	unsigned char omacIdx2G[MAX_SSID_PER_BAND];
	unsigned long long rxApcliCount2G;
	unsigned long long rxApcliCount5G;
	unsigned long long rxApcliByteCount2G;
	unsigned long long rxApcliByteCount5G;
	unsigned long long rx_pkts_entry[2][MAX_PER_ENTRY];
	unsigned long long rx_bytes_entry[2][MAX_PER_ENTRY];

	//	unsigned int rxCount;

} counter_t;

typedef struct ratelimit_ctrl {
	unsigned int band_idx;
	unsigned int bssid_idx;
	unsigned int ctrl;
} ratelimit_ctrl_t;

typedef struct dbg_counter {
	unsigned int errCount;
} dbg_counter_t;

typedef struct inode_txrx_addr {
	unsigned int dir;
	unsigned int inCounterAddr;
	unsigned int outStatusAddr;
	unsigned int outCounterAddr;
} inode_txrx_addr_t;

typedef struct inode_cfg_info {
	unsigned char ep_mask;
	unsigned char vap_mask;
} inode_cfg_info_t;

typedef enum {
	MT7915_A = 0,
	MT7915_D,
	MT7916_D,
	D_BOTTOM_
} _DriverModel_t;

typedef enum {
	P0 = 0,
	P1,
	P0_P0,
	P0_P1
} _PortType_t;

typedef struct arht_chip_info {
	int serdes_cfg[SERDES_PORT_CNT];
	int mdc_address_base;
	int phy_tx_gpio;
} arht_chip_info_t;

typedef struct WIFI_MAIL_Data {
	unsigned int interfaceID : 4;
	unsigned int funcType : 4;
	unsigned int funcId;
	union {
		unsigned int PCIEAddr;
		unsigned int desc;
		unsigned int npuInitDone;
		unsigned int tran2cpu;
		unsigned int BAWinSize;
		unsigned int BARINFO;
		unsigned int DriverModel;
		unsigned int dramBaNodeAddr;
		npu_info_t npuInfo;
		last_rate_t lastRate;
		counter_t count;
		ratelimit_ctrl_t rate_limit_ctrl;
		dbg_counter_t dbgCount;
		unsigned int wcid;
		unsigned int isForceToCpu_flag;
		unsigned int band0OnCpuFlag;
		unsigned int npuPktBufAddr;
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
		unsigned int npuBufcheckAddr;
#if WIFI_RX_BUF_ID_DEBUG
		unsigned int npuDebugArrayAddr;
#endif
#endif
		unsigned int isforTestNoBaFlag;
		unsigned int flushone_timeout;
		unsigned int flushall_timeout;
		unsigned char fastFlag;
		unsigned int PciePortType;
		unsigned int retryTimes;
		// #if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
		unsigned int phy_addr;
		// #endif
		// #if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE) //i-one only but do not use compile flag
		inode_txrx_addr_t txrx_addr;
		inode_cfg_info_t cfg_info;
		unsigned int dir;
		unsigned int dma_addr;
#if IS_ENABLED(CONFIG_TCSUPPORT_MT76_UPSTREAM)
		unsigned int token_size;
#endif
		// #endif
		arht_chip_info_t arht_chip_info;
	} wifi_mail_private;
} WIFI_MAIL_Data_t;

#endif
