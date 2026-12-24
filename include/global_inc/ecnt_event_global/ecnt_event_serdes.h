// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __ECNT_EVENT_SERDES_H_
#define __ECNT_EVENT_SERDES_H_

/************************************************************************
 *               I N C L U D E S
 ************************************************************************/
#include <linux/types.h>
#include <uapi/ecnt_event_global/ecnt_event_system.h>
#include "ecnt_event_bootargs_serdes.h"
#if IS_ENABLED(CONFIG_TCSUPPORT_BOARD_SELECT)
#include <linux/limits.h>
#endif

/************************************************************************
 *               D E F I N E S   &   C O N S T A N T S
 ************************************************************************/
#define SERDES_CFG_MAJOR (267)

/************************************************************************
 *               M A C R O S
 ************************************************************************/

/************************************************************************
 *               D A T A   T Y P E S
 ************************************************************************/
struct SERDES_TYPE_t {
	uint8_t serdes_phy_mask;
	uint8_t serdes_an8811_enable;
	uint8_t serdes_dsl_enable;
	uint8_t serdes_an8831_enable;
};
/************************************************************************
 *               D A T A   D E C L A R A T I O N S
 ************************************************************************/

/************************************************************************
*               F U N C T I O N   D E C L A R A T I O N S
		I N L I N E  F U N C T I O N  D E F I N I T I O N S
*************************************************************************/
#if IS_ENABLED(CONFIG_TCSUPPORT_BOARD_SELECT)
uint8_t get_serdes_port_count(void);
ECNT_EVENT_SYSTEM_SERDES_ETHER_TYPE_SEL_t get_serdes_ether_type_sel(uint8_t port_idx);
uint8_t get_serdes_interface_sel(uint8_t port_idx);
ECNT_EVENT_SYSTEM_SERDES_PHY_SEL_t get_serdes_phy_sel(uint8_t port_idx);
const char *get_serdes_port_name(uint8_t port_idx);
const char *get_serdes_interface_name(uint8_t port_idx, uint8_t serdes_if);
#else
int get_serdes_port_count(void);
const char *get_serdes_port_name(ECNT_EVENT_SYSTEM_SERDES_SEL_t port_idx);
const char *get_serdes_interface_name(ECNT_EVENT_SYSTEM_SERDES_SEL_t port_idx, uint8_t serdes_if);
ECNT_EVENT_SYSTEM_SERDES_ETHER_TYPE_SEL_t get_serdes_ether_type_sel(ECNT_EVENT_SYSTEM_SERDES_SEL_t port_idx);
uint8_t get_serdes_interface_sel(ECNT_EVENT_SYSTEM_SERDES_SEL_t port_idx);
#endif
#endif /* __ECNT_EVENT_SERDES_H_ */
