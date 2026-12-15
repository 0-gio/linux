// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_ECNT_EVENT_BOARD_H_
#define __UAPI_ECNT_EVENT_BOARD_H_

/************************************************************************
 *               I N C L U D E S
 ************************************************************************/
#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/ioctl.h>
#else
#include <stdint.h>
#include <sys/ioctl.h>
#endif

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 ************************************************************************/
#define BOARD_CFG_DEV ("/dev/board_cfg")
#define BOARD_CFG_IOC_MAGIC (0xAB)

#define BOARD_CFG_IOCTL_GET_RFB_NO _IOWR(BOARD_CFG_IOC_MAGIC, 0, boardCfgIoctl_t *)

/************************************************************************
 *               M A C R O S
 ************************************************************************/

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
typedef struct RFB_ID {
	uint8_t id1;
	uint8_t id2;
} RFB_ID_t;

typedef struct {
	RFB_ID_t rfb_id;
} boardCfgIoctl_t;
/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************/

#endif /* __UAPI_ECNT_EVENT_BOARD_H_ */
