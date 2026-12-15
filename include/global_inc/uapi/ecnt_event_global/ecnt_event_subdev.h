// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __ECNT_EVENT_SUBDEV_H_
#define __ECNT_EVENT_SUBDEV_H_

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include <stdint.h>
#endif

/************************************************************************
 *               I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

typedef enum {
	ARHT_EVENT_SUBDEV_DEVICE_ONLINE,
	ARHT_EVENT_SUBDEV_DEVICE_OFFLINE,
	ARHT_EVENT_SUBDEV_ONU_ERR_STATUS,
	ECNT_EVENT_SUBDEV_MAX = 255
} ECNT_EVENT_SUBDEV_SubType_t;

/************************************************************************
 *               M A C R O S
 *************************************************************************
 */

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
struct arht_subdev_mgr_device_notify_event {
	uint8_t ponsn[8];
	uint8_t onu_idx;
	uint8_t err_status; /* 0-normal or off; 1-opt error status */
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

#endif
