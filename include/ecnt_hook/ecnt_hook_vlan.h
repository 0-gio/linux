// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_FH_VLAN_H
#define __LINUX_ENCT_HOOK_FH_VLAN_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

#include <ecnt_hook/ecnt_hook.h>
#include <linux/skbuff.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

#define ECNT_DRIVER_API 0

/* Warning: same sequence with function array 'qdma_operation' */
typedef enum {
	FH_FUNCTION_VLAN_FILTER_HANDLE,
	FH_FUNCTION_VLAN_TX_TRANS,
	FH_FUNCTION_VLAN_TX_PROC,
	FH_FUNCTION_VLAN_RX_PROC,
	FH_FUNCTION_DOUBLE_VLAN_RX_PROC,
	FH_FUNCTION_VLAN_PARSER,
	FH_FUNCTION_VLAN_OPERATION,
	FH_FUNCTION_DSCP_OPERATION,
	FH_FUNCTION_EWAN_VLAN_HANDLE,
	FH_FUNCTION_MAX_NUM,
} FH_VLAN_HookFunction_t;

typedef struct ECNT_FH_VLAN_Data {
	FH_VLAN_HookFunction_t function_id; /* need put at first item */
	int retValue;

	union {
		struct sk_buff *skb;
		struct {
			struct sk_buff *skb;
			int type;
		} handle;
	} private;
} ECNT_FH_VLAN_Data_s, *ECNT_FH_VLAN_Data_ptr;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int FH_VLAN_FILTER(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_FILTER_HANDLE;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_VLAN_TX_TRANS(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_TX_TRANS;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_VLAN_TX_PROC(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_TX_PROC;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_VLAN_RX_PROC(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_RX_PROC;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_DOUBLE_VLAN_RX_PROC(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_DOUBLE_VLAN_RX_PROC;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_VLAN_PARSER(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_PARSER;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline struct sk_buff *FH_DSCP_OPERATION(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_DSCP_OPERATION;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.private.skb;
	} else {
		return skb;
	}
}

static inline struct sk_buff *FH_VLAN_OPERATION(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_OPERATION;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.private.skb;
	} else {
		return skb;
	}
}

static inline int FH_EWAN_VLAN_HANDLE(struct sk_buff *skb, int type)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_EWAN_VLAN_HANDLE;
	in_data.private.handle.skb = skb;
	in_data.private.handle.type = type;
	in_data.retValue = 0;

	// printk("[%s][%d]before function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
	ret = __ECNT_HOOK(ECNT_VLAN, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		// printk("[%s][%d]function_id:%d, in_data.retValue:%d\n", __FUNCTION__, __LINE__, in_data.function_id, in_data.retValue);
		return in_data.retValue;
	} else {
		return 0;
	}
}

static inline int FH_EN7523_VLAN_FILTER(struct sk_buff *skb)
{
	ECNT_FH_VLAN_Data_s in_data = { 0 };
	int ret = 0;

	in_data.function_id = FH_FUNCTION_VLAN_FILTER_HANDLE;
	in_data.private.skb = skb;
	in_data.retValue = -1;

	ret = __ECNT_HOOK(ECNT_VLAN_FILTER, ECNT_DRIVER_API, (struct ecnt_data *)&in_data);
	if (ret == ECNT_CONTINUE) {
		return in_data.retValue;
	} else {
		return 0;
	}
}
#endif
