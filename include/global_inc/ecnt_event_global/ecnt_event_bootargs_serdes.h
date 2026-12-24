// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef __ECNT_EVENT_BOOTARGS_SERDES_H_
#define __ECNT_EVENT_BOOTARGS_SERDES_H_
/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 ************************************************************************/
#if IS_ENABLED(CONFIG_TCSUPPORT_BOARD_SELECT)
#define BOOTARGS_SRDS_PORT_CNT_STR ("srdsPortCnt")
#define BOOTARGS_SRDS_PARM_PER_PORT_STR ("srdsParmCntPerPort")
#define BOOTARGS_SRDS_IF_NAME_ALL_COMP_STR ("srdsIfNameAllComp")
#define BOOTARGS_ETHER_TYPE_NAME_ALL_COMP_STR ("srdsEtherTypeAllComp")
#define BOOTARGS_ETHER_PHY_NAME_ALL_COMP_STR ("srdsEtherPhyTypeAllComp")
#define BOOTARGS_SRDS_PORT_COMBO_STR ("srdsPortCombo")
#define BOOTARGS_SRDS_PORT_NAME_ALL_COMP_STR ("srdsPortNameAllComp")
#define SRDS_PORT_NAME_PREFIX_STR ("Serdes-")
#define SRDS_ETHER_TYPE_PREFIX_STR ("Ether-")
#define SERDES_ETHER_PHY_STS_ERROR (-1)
#define SERDES_IF_STS_ERROR (U8_MAX)
/* Macro SERDES_PORT_CNT avoids compilation errors on platform 7583.
 * For accurate serdes port count, refer to the get_serdes_port_count function
 * defined in drivers/char/arht/arht_serdes.c.
 */
#define SERDES_PORT_CNT (5)
#else
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
#define BOOTARGS_SERDES_PON_SEL_STR ("serdes_pon")
#define BOOTARGS_SERDES_ETHER_SEL_STR ("serdes_ethernet")
#define BOOTARGS_SERDES_WIFI1_SEL_STR ("serdes_wifi1")
#define BOOTARGS_SERDES_WIFI2_SEL_STR ("serdes_wifi2")
#define BOOTARGS_SERDES_USB1_SEL_STR ("serdes_usb1")
#define BOOTARGS_SERDES_USB2_SEL_STR ("serdes_usb2")
#define SERDES_PORT_CNT (6)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_AN7552)
#define BOOTARGS_SERDES_PON_SEL_STR ("serdes_pon")
#define SERDES_PORT_CNT (1)
#elif IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7523)
#define BOOTARGS_SERDES_SEL_STR ("serdes_sel")
#define SERDES_PORT_CNT (4)
#else
#define SERDES_PORT_CNT (1)
#endif
#endif

#endif
