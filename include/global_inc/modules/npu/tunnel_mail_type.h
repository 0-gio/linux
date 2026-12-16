// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef TUNNEL_MAIL_TYPE_H_
#define TUNNEL_MAIL_TYPE_H_

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#define NPU_MAILBOX_ERROR 0
#define NPU_MAILBOX_SUCCESS 1

#define VXLAN_HDR_SIZE 50
#define SRV6_HDR_MAX_SIZE 124

typedef enum {
	TUNNLE_MAIL_FUNCTION_STORE_VXLAN_HDR = 0,
	TUNNLE_MAIL_FUNCTION_RELEASE_VXLAN_HDR,
	TUNNLE_MAIL_FUNCTION_SET_VXLAN_MTU,
	TUNNLE_MAIL_FUNCTION_STORE_SRV6_HDR,
	TUNNLE_MAIL_FUNCTION_SET_SRV6_MYIP,
	TUNNLE_MAIL_FUNCTION_SET_FRAG_MTU,
	TUNNLE_MAIL_FUNCTION_SET_NPU_BRIDGE_DEBUG,
	TUNNLE_MAIL_FUNCTION_STORE_MAPT_ADDR,
	TUNNLE_MAIL_FUNCTION_MAX_NUM
} TUNNEL_MAIL_Func_t;

typedef enum {
	NPU_BRIDGE_DEBUG_CMD_DUMP_CNT = 0,
	NPU_BRIDGE_DEBUG_CMD_CLEAR_CNT,
	NPU_BRIDGE_DEBUG_CMD_RELEASE_BUFF,
	NPU_BRIDGE_DEBUG_CMD_SET_LEVEL,
	NPU_BRIDGE_DEBUG_CMD_SET_LOOPBACK,
	NPU_BRIDGE_DEBUG_CMD_MAX_NUM
} NPU_BRIDGE_DEBUG_CMD_t;

typedef struct vxlan_hdr_s {
	unsigned char idx;
	unsigned char data[VXLAN_HDR_SIZE];
} vxlan_hdr_t;

typedef struct srv6_hdr_s {
	unsigned char idx;
	unsigned char tot_len;
	unsigned char data[SRV6_HDR_MAX_SIZE];
} srv6_hdr_t;

typedef struct frag_mtu_s {
	unsigned char idx;
	unsigned int mtu;
} frag_mtu_t;

typedef struct npu_bridge_debug_s {
	NPU_BRIDGE_DEBUG_CMD_t debug_cmd;
	unsigned int debug_level;
} npu_bridge_debug_t;

typedef struct TUNNEL_MAIL_Data {
	unsigned int funcId;
	union {
		vxlan_hdr_t vxlan_hdr;
		unsigned int vxlan_mtu;
		srv6_hdr_t srv6_hdr;
		unsigned char my_ip6[16];
		frag_mtu_t frag_mtu;
		npu_bridge_debug_t debug;
		unsigned long long mapt_info_addr;
	} tunnel_mail_private;
} TUNNEL_MAIL_Data_t;

#endif
