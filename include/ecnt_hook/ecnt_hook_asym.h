// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_ASYM_H
#define _ECNT_HOOK_ASYM_H

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */
#include <ecnt_hook/ecnt_hook.h>

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */
enum ECNT_ASYM_PKT_PHASE {
	ECNT_ASYM_PKT_PHASE_SW_U = 0,
	ECNT_ASYM_PKT_PHASE_HW_U,
	ECNT_ASYM_PKT_PHASE_SW_D,
	ECNT_ASYM_PKT_PHASE_HW_D,
};

#define ECNT_ASYM_MARK_HANDLER_DONE (1 << 31)
#define ECNT_ASYM_MARK_KA (1 << 30)
#define ECNT_ASYM_MARK_BINDED (1 << 29)

#define ECNT_ASYM_MARK_FOE_INDEX_MASK 0x3fff /*bit0~13*/

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
enum ECNT_ASYM_SUBTYPE {
	ECNT_ASYM_API,
};

typedef enum {
	ECNT_ASYM_PKT_HANDLER = 0,
	ECNT_ASYM_KA_HANDLER,
	ECNT_ASYM_FUNCTION_MAX_NUM,
} ECNT_ASYM_HookFunctionID_t;

typedef enum {
	ECNT_ASYM_KA_POINT_LAN_PINGPONG = 0,
	ECNT_ASYM_KA_POINT_LAN_BIND,
	ECNT_ASYM_KA_POINT_WLAN,
} ECNT_ASYM_KA_POINT;

struct ecnt_asym_data_s {
	ECNT_ASYM_HookFunctionID_t function_id;
	union {
		struct
		{
			struct sk_buff *skb;
			int *dir;
		} pkt_dir;
		struct
		{
			struct sk_buff **pskb;
			int phase;
		} pkt_handler;
		struct
		{
			struct sk_buff *skb;
			int ka_point;
		} ka_handler;
	} api_data;
	int retValue;
};

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int ECNT_ASYM_API_PKT_HANDLER(struct sk_buff **pskb, int phase)
{
	struct ecnt_asym_data_s in_data;
	int ret = 0;

	in_data.function_id = ECNT_ASYM_PKT_HANDLER;
	in_data.api_data.pkt_handler.pskb = pskb;
	in_data.api_data.pkt_handler.phase = phase;
	ret = __ECNT_HOOK(ECNT_ASYM, ECNT_ASYM_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

static inline int ECNT_ASYM_API_KA_HANDLER(struct sk_buff *skb, int ka_point)
{
	struct ecnt_asym_data_s in_data;
	int ret = 0;

	in_data.function_id = ECNT_ASYM_KA_HANDLER;
	in_data.api_data.ka_handler.skb = skb;
	in_data.api_data.ka_handler.ka_point = ka_point;
	ret = __ECNT_HOOK(ECNT_ASYM, ECNT_ASYM_API, (struct ecnt_data *)&in_data);
	if (ret != ECNT_HOOK_ERROR)
		return in_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

#endif /* _ECNT_HOOK_L2TP_H */
