// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_ECNT_EVENT_SERDES_H_
#define __UAPI_ECNT_EVENT_SERDES_H_

#ifndef ARHT_UAPI_BOARD_SELECT
# ifdef __KERNEL__
#  define ARHT_UAPI_BOARD_SELECT IS_ENABLED(CONFIG_TCSUPPORT_BOARD_SELECT)
# elif defined(TCSUPPORT_CPU_ARMV8)
#  define ARHT_UAPI_BOARD_SELECT TCSUPPORT_BOARD_SELECT
# else
#  error "please define the TCSUPPORT flags to be able to use this UAPI header"
# endif
#endif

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

#include "ecnt_event_serdes_sel.h"
/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 ************************************************************************/
#define SERDES_CFG_DEV ("/dev/serdes_cfg")
#define SERDES_CFG_IOC_MAGIC (0xAA)

#define SERDES_CFG_IOCTL_GET_PORT_CNT _IOWR(SERDES_CFG_IOC_MAGIC, 0, serdesCfgIoctl_t *)
#if 0 /* Unused */
#define SERDES_CFG_IOCTL_GET_IF_CNT _IOWR(SERDES_CFG_IOC_MAGIC, 1, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_PORT_NAME _IOWR(SERDES_CFG_IOC_MAGIC, 2, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_IF_NAME _IOWR(SERDES_CFG_IOC_MAGIC, 3, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_ETHER_TYPE_NAME _IOWR(SERDES_CFG_IOC_MAGIC, 4, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_ETHER_TYPE_CNT _IOWR(SERDES_CFG_IOC_MAGIC, 5, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_CHECK_SERDES_ARG _IOWR(SERDES_CFG_IOC_MAGIC, 6, serdesCfgIoctl_t *)
#endif
#define SERDES_CFG_IOCTL_GET_PORT_ENV_NAME _IOWR(SERDES_CFG_IOC_MAGIC, 7, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_IF_SEL _IOWR(SERDES_CFG_IOC_MAGIC, 8, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_ETHER_TYPE_SEL _IOWR(SERDES_CFG_IOC_MAGIC, 9, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_USAGE _IOWR(SERDES_CFG_IOC_MAGIC, 10, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_GET_STATUS _IOWR(SERDES_CFG_IOC_MAGIC, 11, serdesCfgIoctl_t *)
#define SERDES_CFG_IOCTL_SET_ETHSEL_ETHTYPE _IOWR(SERDES_CFG_IOC_MAGIC, 12, serdesCfgIoctl_t *)

#define UNKNOW_SERDES_IF (0xFF)

#if ARHT_UAPI_BOARD_SELECT
#define SERDES_CFG_IOCTL_GET_PHY_TYPE_SEL _IOWR(SERDES_CFG_IOC_MAGIC, 13, serdesCfgIoctl_t *)
#define PORT_NAME_SIZE (16)
#define RET_STRING_LEN_MAX (1024)
#else
#define RET_STRING_LEN_MAX (2048)
#endif

#define SERDES_IF_SEL_OFFSET (0)
#define SERDES_IF_SEL_MASK (0xF)
#define SERDES_ETHER_TYPE_SEL_OFFSET (4)
#define SERDES_ETHER_TYPE_SEL_MASK (0xF)
#define SERDES_PHY_SEL_OFFSET (8)
#define SERDES_PHY_SEL_MASK (0xF)

/************************************************************************
 *               M A C R O S
 ************************************************************************/

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
typedef struct {
	ECNT_EVENT_SYSTEM_SERDES_SEL_t port_idx;
	int port_cnt;
	uint8_t serdes_if;
	int serdes_if_cnt;
	ECNT_EVENT_SYSTEM_SERDES_ETHER_TYPE_SEL_t ether_type;
	int ether_type_cnt;
	char name[RET_STRING_LEN_MAX];
	ECNT_EVENT_SYSTEM_SERDES_PHY_SEL_t phy_sel;
} serdesCfgIoctl_t;

/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************/

#endif /* __UAPI_ECNT_EVENT_SERDES_H_ */
