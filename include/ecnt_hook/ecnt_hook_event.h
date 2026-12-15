// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_EVENT_H
#define _ECNT_HOOK_EVENT_H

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

/************************************************************************
 *               D A T A   T Y P E S
 *************************************************************************
 */
typedef enum {
	ECNT_HOOK_EVENT_SUB,
	ECNT_HOOK_EVENT_MAX,
} Ecnt_Event_SubType_t;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************
*/
static inline int ECNT_EVENT_BROADCAST(struct sk_buff *skb)
{
	int ret;

	ret = __ECNT_HOOK(ECNT_HOOK_EVENT, ECNT_HOOK_EVENT_SUB, (struct ecnt_data *)skb);
	if (ret == ECNT_HOOK_ERROR)
		return ECNT_HOOK_ERROR;
	return ECNT_CONTINUE;
}

#endif /*_ECNT_HOOK_EVENT_H*/
