// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef __LINUX_ENCT_HOOK_OLT_MAC_H
#define __LINUX_ENCT_HOOK_OLT_MAC_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <linux/hrtimer.h>
#include <linux/rcupdate.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>

#include <ecnt_hook/ecnt_hook.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */

enum ECNT_OLT_XPON_MAC_SUBTYPE {
	ECNT_OLT_XPON_MAC_HOOK,
	ECNT_OLT_XPON_ETH_RX_HOOK,
	ECNT_OLT_XPON_SLT_HOOK,
	ECNT_OLT_XPON_GPL_HOOK,
};

typedef enum OLT_PHY_Event_Source_e {
	OLT_PON_PHY_EVENT_SOURCE_HW_IRQ, /* OLT event comes from hard irq*/
	OLT_PON_PHY_EVENT_SOURCE_SW_POLL, /* OLT event comes from sw irq polling */
} OLT_PHY_Event_Source_t;

typedef enum OLT_Event_Src_Module_e {
	XPON_OLT_PHY_MODULE,
} OLT_Event_Src_Module_t;

typedef enum OLT_PHY_Event_Type_e {
	/*
	    phy interrupt event
	*/
	PHY_EVENT_OLT_LOS_LOF_INT = 0, // los and lof
	PHY_EVENT_OLT_EQD_DRIFT_INT, // tiw and dow
	PHY_EVENT_OLT_ROGUE_ONU_INT, // rogue onu detected
	PHY_EVENT_OLT_RSSI_INT, // olt rx pwr per ONU detected
	/* all phy interrupt event id should be less than this  */
	PHY_EVENT_OLT_MAX_INT = 0x100,

	/*
	    phy non-interrupt event
	*/

} OLT_PHY_Event_Type_t;

typedef struct OLT_PHY_Losi_lofi_Status_s {
	unsigned short phy_switch_ready; // for typeB
	unsigned short los_all;
	unsigned short pre_los_all; // for typeB
	unsigned short temp0;
	unsigned long long losi;
	unsigned long long losi_change;
	unsigned long long lofi;
	unsigned long long lofi_change;
	unsigned long long bw_drop_alarm;
} OLT_PHY_Losi_lofi_Status_t;

typedef struct OLT_PHY_Drift_Status_s {
	unsigned long long dow_alarm;
	unsigned long long tiw_alarm;
	uint dow_thd;
	uint tiw_thd;
	unsigned char drift_value;
} OLT_PHY_Drift_Status_t;

typedef struct OLT_PHY_RX_RSSI_data_s {
	uint undertest_onu_id;
	ushort olt_rx_rssi_pwr;
	uint olt_rx_rssi_done;
} OLT_PHY_RX_RSSI_data_t;

typedef struct OLT_PON_PHY_Event_data_s {
	OLT_PHY_Event_Source_t src;
	OLT_PHY_Event_Type_t id;
	union {
		OLT_PHY_Losi_lofi_Status_t phy_losi_lofi;
		OLT_PHY_Drift_Status_t phy_eqd_drift_sts;
		int phy_rogue_onu_detected;
		OLT_PHY_RX_RSSI_data_t phy_rx_rssi_result;
	};

} OLT_PON_PHY_Event_data_t;

typedef struct olt_mac_hook_data_s {
	OLT_Event_Src_Module_t src_module;
	OLT_PON_PHY_Event_data_t *p_olt_Event_data;
	;
} olt_mac_hook_data_t;

typedef struct olt_mac_eth_rx_hook_data_s {
	void *msg_p;
	uint msg_len;
	uint rx_len;
	struct sk_buff *skb;
	ushort sptag;
} olt_mac_eth_rx_hook_data_t;

typedef enum OLT_MAC_GPL_FUNC_Type_e {
	PLATFORM_DRIVER_REGISTER,
	PLATFORM_DRIVER_UNREGISTER,
	PLATFORM_GET_RESOURCE,
	PLATFORM_GET_IRQ,
	HRTIMER_INIT,
	HRTIMER_START,
	HRTIMER_FORWARD,
	HRTIMER_CANCEL,
	DEVM_KZALLOC,
} OLT_MAC_Func_Type_t;

typedef struct OLT_platform_s {
	struct platform_driver *pEcnt_olt_mac_driver;
	struct platform_device *dev;
	struct resource *pRes;
	unsigned int type;
	unsigned int num;
} OLT_platform_t;

typedef struct OLT_htimer_data_s {
	struct hrtimer *pTimer;
	ktime_t interval;
	clockid_t which_clock;
	enum hrtimer_mode mode;
} OLT_htimer_data_t;

typedef struct call_rcu_data_s {
	struct rcu_head *pRcu;
	int *pOltGemPortMappingRuleFree;
} call_rcu_data_t;

typedef struct devm_kzalloc_s {
	struct device *dev;
	size_t size;
	gfp_t flags;
	void *pMem;
} devm_kzalloc_t;

typedef struct olt_mac_gpl_hook_data_s {
	int ret;
	OLT_MAC_Func_Type_t func_id;
	union {
		OLT_platform_t platform_params;
		OLT_htimer_data_t htimer_params;
		call_rcu_data_t rcu_params;
		devm_kzalloc_t alloc_params;
	};
} olt_mac_gpl_hook_data_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int OLT_MAC_ETH_RX_HOOK_FUN(void *msg_p, uint msg_len, struct sk_buff *skb, uint rx_len, ushort sptag)
{
	olt_mac_eth_rx_hook_data_t in_data;
	int ret = 0;

	in_data.msg_p = msg_p;
	in_data.msg_len = msg_len;
	in_data.skb = skb;
	in_data.rx_len = rx_len;
	in_data.sptag = sptag;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_ETH_RX_HOOK, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return ECNT_CONTINUE;
	else
		return ECNT_HOOK_ERROR;
}

static inline int OLT_MAC_SLT_HOOK_FUN(void)
{
	olt_mac_hook_data_t in_data;
	int ret = 0;
	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_SLT_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline int OLT_MAC_GPL_PLATFORM_DRIVER_REGISTER_FUN(struct platform_driver *pOlt_mac_driver)
{
	olt_mac_gpl_hook_data_t in_data;

	in_data.func_id = PLATFORM_DRIVER_REGISTER;
	in_data.platform_params.pEcnt_olt_mac_driver = pOlt_mac_driver;

	if (ECNT_HOOK_ERROR == __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data)) {
		return -1;
	} else {
		return in_data.ret;
	}
}

static inline int OLT_MAC_GPL_PLATFORM_DRIVER_UNREGISTER_FUN(struct platform_driver *pOlt_mac_driver)
{
	olt_mac_gpl_hook_data_t in_data;
	int ret = 0;

	in_data.func_id = PLATFORM_DRIVER_UNREGISTER;
	in_data.platform_params.pEcnt_olt_mac_driver = pOlt_mac_driver;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline struct resource *OLT_MAC_GPL_PLATFORM_GET_RESOURCE_FUN(struct platform_device *dev, unsigned int type, unsigned int num)
{
	olt_mac_gpl_hook_data_t in_data;

	in_data.func_id = PLATFORM_GET_RESOURCE;
	in_data.platform_params.dev = dev;
	in_data.platform_params.type = type;
	in_data.platform_params.num = num;

	if (ECNT_HOOK_ERROR == __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data)) {
		return NULL;
	} else {
		return in_data.platform_params.pRes;
	}
}

static inline int OLT_MAC_GPL_PLATFORM_GET_IRQ_FUN(struct platform_device *dev, unsigned int num)
{
	olt_mac_gpl_hook_data_t in_data;

	in_data.func_id = PLATFORM_GET_IRQ;
	in_data.platform_params.dev = dev;
	in_data.platform_params.num = num;

	if (ECNT_HOOK_ERROR == __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data)) {
		return -1;
	} else {
		return in_data.ret;
	}
}

static inline int OLT_MAC_GPL_HRTIMER_INIT_FUN(struct hrtimer *timer, clockid_t which_clock, enum hrtimer_mode mode)
{
	olt_mac_gpl_hook_data_t in_data;
	int ret = 0;

	in_data.func_id = HRTIMER_INIT;
	in_data.htimer_params.pTimer = timer;
	in_data.htimer_params.which_clock = which_clock;
	in_data.htimer_params.mode = mode;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline int OLT_MAC_GPL_HRTIMER_START_FUN(struct hrtimer *timer, ktime_t tim, const enum hrtimer_mode mode)
{
	olt_mac_gpl_hook_data_t in_data;
	int ret = 0;

	in_data.func_id = HRTIMER_START;
	in_data.htimer_params.pTimer = timer;
	in_data.htimer_params.interval = tim;
	in_data.htimer_params.mode = mode;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline int OLT_MAC_GPL_HRTIMER_FORWARD_FUN(struct hrtimer *timer, ktime_t interval)
{
	olt_mac_gpl_hook_data_t in_data;
	int ret = 0;

	in_data.func_id = HRTIMER_FORWARD;
	in_data.htimer_params.pTimer = timer;
	in_data.htimer_params.interval = interval;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline int OLT_MAC_GPL_HRTIMER_CANCEL_FUN(struct hrtimer *timer)
{
	olt_mac_gpl_hook_data_t in_data;
	int ret = 0;

	in_data.func_id = HRTIMER_CANCEL;
	in_data.htimer_params.pTimer = timer;

	ret = __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data);
	return ret;
}

static inline void *OLT_MAC_GPL_DEVM_KZALLOC_FUN(struct device *dev, size_t size, gfp_t flags)
{
	olt_mac_gpl_hook_data_t in_data;

	in_data.func_id = DEVM_KZALLOC;
	in_data.alloc_params.dev = dev;
	in_data.alloc_params.size = size;
	in_data.alloc_params.flags = flags;

	if (ECNT_HOOK_ERROR == __ECNT_HOOK(ECNT_OLT_XPON_MAC, ECNT_OLT_XPON_GPL_HOOK, (struct ecnt_data *)&in_data)) {
		return NULL;
	} else {
		return in_data.alloc_params.pMem;
	}
}

#endif // __LINUX_ENCT_HOOK_OLT_MAC_H
