// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_QDMA_7510_20_H_
#define _ECNT_HOOK_QDMA_7510_20_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */
struct qdma_green_drop_ctrl_s {
	int hw_qos_flag;
};

enum ecnt_qdma_7510_20_subtype {
	ECNT_QDMA_SET_QOS_FLAG,
};
/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/
static inline int ECNT_QDMA_GREEN_DROP_CTRL_HOOK(int subtype, int pHwQosFlag)
{
	struct qdma_green_drop_ctrl_s data;
	int ret;

	if (!list_empty(&ecnt_hooks[ECNT_QDMA_7510_20][subtype])) {
		data.hw_qos_flag = pHwQosFlag;

		ret = __ECNT_HOOK(ECNT_QDMA_7510_20, subtype, (struct ecnt_data *)&data);

		return ret;
	}
	return ECNT_CONTINUE;
}

#endif /* _ECNT_HOOK_QDMA_H_ */
