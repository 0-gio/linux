// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __LINUX_ENCT_HOOK_SMUX_H
#define __LINUX_ENCT_HOOK_SMUX_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

#include <ecnt_hook/ecnt_hook.h>
#include <linux/jiffies.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

#define SMUX_NO_API (-1)
#define SMUX_ECNT_HOOK_PROCESS_FAIL (1)
#define SMUX_ECNT_HOOK_PROCESS_SUCESS (0)

/* SET function */

/* Get Function */

#define SMUX_GET_DEV_BY_SRC_MAC 0x8001 /*    */

enum {
	SMUX_API_TYPE_GET = 0,
	SMUX_API_TYPE_SET,
};

enum ECNT_SMUX_SUBTYPE {
	ECNT_SMUX_API,
};

typedef struct {
	struct sk_buff *skb;
	struct net_device **dev;
} SMUX_Dev_By_Mac;

typedef struct smux_api_data_s {
	int api_type; /* [in ]    get or set API      */
	unsigned int cmd_id; /* [in ]    API command ID      */
	int ret; /* [out]    API return value    */

	union { /* [in|out]                     */
		SMUX_Dev_By_Mac *smux_dev_by_mac;
		void *raw;
	};
} smux_api_data_t;

#endif
