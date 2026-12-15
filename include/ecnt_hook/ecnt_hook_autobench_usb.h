// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_AUTOBENCH_USB_H_
#define _ECNT_HOOK_AUTOBENCH_USB_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook.h"
#include "ecnt_hook_autobench_usb_type.h"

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

static inline int AUTOBENCH_USB_API_FILE_CHECK(void)
{
	struct ECNT_AUTOBENCH_USB_DATA usb_data;
	int ret = 0;

	usb_data.function_id = AUTOBENCH_USB_FUNCTION_FILE_CHECK;

	ret = __ECNT_HOOK(ECNT_AUTOBENCH_USB, ECNT_DRIVER_API, (struct ecnt_data *)&usb_data);
	if (ret != ECNT_HOOK_ERROR)
		return usb_data.retValue;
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

#endif /* _ECNT_HOOK_AUTOBENCH_USB_H_ */
