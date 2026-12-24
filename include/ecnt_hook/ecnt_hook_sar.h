// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_SAR_H_
#define _ECNT_HOOK_SAR_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook.h"
#include "ecnt_hook_sar_type.h"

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

static inline int SAR_AUTOBENCH_LOOPBACK(void)
{
	struct ECNT_SAR_DATA sar_data;
	int ret = 0;

	sar_data.function_id = SAR_FUNCTION_AUTOBENCH_LOOPBACK;

	ret = __ECNT_HOOK(ECNT_SAR, ECNT_DRIVER_API, (struct ecnt_data *)&sar_data);
	if (ret != ECNT_HOOK_ERROR)
		return sar_data.retValue;
	else
		return ECNT_HOOK_ERROR;
}

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/

#endif /* _ECNT_HOOK_SAR_H_ */
