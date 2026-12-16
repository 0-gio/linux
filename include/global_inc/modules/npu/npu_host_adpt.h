// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _NPU_HOST_ADPT_H_
#define _NPU_HOST_ADPT_H_

#define dma_addr_t unsigned long int // npu v2 is 64bit address, but npu v1 is 32bit

#define HOSTADPT_RX_DSCP_WORD_LENS 4
#define HOSTADPT_RX_RING_NUM 2
#define HOSTADPT_RX0_DSCP_NUM 512
#define HOSTADPT_RX1_DSCP_NUM 512
#define HOSTADPT_RX_TOTAL_DSCP_NUM (HOSTADPT_RX0_DSCP_NUM + HOSTADPT_RX1_DSCP_NUM)

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX) || IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
#define HOSTADPT_TX_RING_NUM 2
#define HOSTADPT_TX0_DSCP_NUM 1024
#define HOSTADPT_TX1_DSCP_NUM 1024
#define HOSTADPT_TX_TOTAL_DSCP_NUM (HOSTADPT_TX0_DSCP_NUM + HOSTADPT_TX1_DSCP_NUM)
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
#define INODE_RX_OFFLOAD 1
#endif
#define HOSTAPD_BUFFER_LEN 3500 // 4096
#define HOSTADPT_RX_RING_0 0
#define HOSTADPT_RX_RING_1 1

// #define HOSTADPT_TEST

#define DBG_OFF 0
#define DBG_ERR 1
#define DBG_WRN 2
#define DBG_CATTER 3
#define DBG_LOG 4
#define DBG_MAX 5 // must be button

#define DBG_LEVEL DBG_OFF

typedef struct {
	struct {
		unsigned int done : 1;
		unsigned int cur_len : 14;
		unsigned int len : 14;
		unsigned int is_last : 1;
		unsigned int resv1 : 2;
	} pkt_ctrl;
	union {
		struct {
#if (IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552) || IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7583))
			unsigned int foe_number : 16;
			unsigned int crsn : 5;
			unsigned int src_port : 5;
			unsigned int pkt_idx : 6;
#else
			unsigned int foe_number : 15;
			unsigned int crsn : 5;
			unsigned int src_port : 5;
			unsigned int pkt_idx : 7;
#endif
		} pkt_info;
		unsigned int pktInfo;
	};

	union {
		// #if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
		struct {
			unsigned int frametype : 2;
			unsigned int vap_id : 4;
			unsigned int radio_id : 4;
			unsigned int priority : 4;
			unsigned int fragtype : 2;
			unsigned int sid : 16;
		} pkt_info_inode;
		// #endif
		unsigned int vend_specific;
	};

	unsigned int pkt_addr;
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_ARMV8_64)
	unsigned long long int skb_p; // npuv2 is 64bit address, but npuv1 is 32bit
#else
	unsigned int skb_p; // npuv2 is 64bit address, but npuv1 is 32bit
	unsigned int resv4;
#endif
} __attribute__((packed)) HOSTADPT_DMA_DSCP_T;

#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
#define HOSTADPT_TX_VEND_SPEC_LEN 6
#else
#define HOSTADPT_TX_VEND_SPEC_LEN 192
#endif

typedef struct {
	union {
		unsigned int word1;
		struct {
			unsigned int done : 1;
			unsigned int vnd_len : 17;
			unsigned int len : 13;
			unsigned int reschedule : 1;
		} pkt_ctrl;
	};
	unsigned int pkt_addr;
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_ARMV8_64)
	unsigned long long int skb_p; // npuv2 is 64bit address, but npuv1 is 32bit
#else
	unsigned int skb_p; // npuv2 is 64bit address, but npuv1 is 32bit
	unsigned int resv4;
#endif
	// #if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	unsigned char vnd_spec[HOSTADPT_TX_VEND_SPEC_LEN];
	// #endif
} HOSTADPT_DMA_TX_DSCP_T;

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
struct wifi_tx_info_mt7916 {
	unsigned char rept_wds_wcid;
	unsigned char BssInfoIdx;
};

struct wifi_tx_info_eagle {
	unsigned short rept_wds_wcid;
	unsigned char BssInfoIdx;
};
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
struct wifi_tx_info_ione {
	unsigned char vapid; // 4bit
	unsigned char epid; // 4bit
	unsigned char sid; // 8bit
	unsigned char mcf; // 1bit
	unsigned char tid; // 4bit
	unsigned char hw_id; // 2bit
};
#endif

#endif
