/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * Info:
 * Range of ioctls for ethernet driver
 */

#ifndef __STACKIOS_H
#define __STACKIOS_H

#ifdef __KERNEL__
#include <linux/if.h>
#else
#include <net/if.h>
#endif

/* AVMbk replace VDSL_LINK_DOWN_CONF by VDSL_LINK_UP_DOWN_CONF to save one ioctl */
#define AVM_NEW_EFM_PREEMPTION_IOCTL /* used to guarantee backwards compatibility in user space */

#include <linux/sockios.h>
/* Range of ioctls for ethernet driver is SIOCDEVPRIVATE ~ SIOCDEVPRIVATE+15 */
#define SET_EMAC_ADDR            SIOCDEVPRIVATE
#define GET_EMAC_ADDR            SIOCDEVPRIVATE+1
#define SET_EMAC_LINK            SIOCDEVPRIVATE+2
#define GET_EMAC_LINK            SIOCDEVPRIVATE+3
#define GET_EMAC_RMON            SIOCDEVPRIVATE+4
#define SWITCH_CONFIG            SIOCDEVPRIVATE+5
#define ETH_TRAFFIC_THROTTLE     SIOCDEVPRIVATE+6
/* AVMbk replace VDSL_LINK_DOWN_CONF by VDSL_LINK_UP_DOWN_CONF to save one ioctl */
/* AVMbk change not implemented yet as both ioctls are not used in current code */
#define VDSL_LINK_UP_CONF     SIOCDEVPRIVATE+7
// #define VDSL_LINK_UP_DOWN_CONF   SIOCDEVPRIVATE+7
#define SET_ETH_FRAME_READ_CNT   SIOCDEVPRIVATE+8
#define SET_PERI_FRAME_READ_CNT  SIOCDEVPRIVATE+9
#define SET_VDSL_FRAME_READ_CNT  SIOCDEVPRIVATE+10
/* AVMbk replace VDSL_LINK_DOWN_CONF by VDSL_LINK_UP_DOWN_CONF to save one ioctl */
#define VDSL_LINK_DOWN_CONF   SIOCDEVPRIVATE+11
#define EFM_PREEMPTION           SIOCDEVPRIVATE+11
#define READ_VDSL_LINK_PARAMS    SIOCDEVPRIVATE+12
#define WRITE_VDSL_LINK_PARAMS   SIOCDEVPRIVATE+13
#define ETH_PHY_READ_WRITE       SIOCDEVPRIVATE+14
#define AVM_CPMAC_IOCTL_GENERIC  SIOCDEVPRIVATE+15
/* 
 * Below macro VDSL_AP_TX_RX_CONF is used only by VDSL driver and 
 * ETH_TRAFFIC_THROTTLE is only used by Ethernet drivers. So, same ioctl
 * number can be assigned for both to avoid usage of an extra ioctl number.
 */
#define VDSL_AP_TX_RX_CONF       ETH_TRAFFIC_THROTTLE
#define EFM_PREEMPTION           SIOCDEVPRIVATE+15
#define VDSL_AP_CONFIG           SWITCH_CONFIG

/*
 * Below macro is used by only Ethernet drivers and EFM_PREEMPTION is only used 
 * by VDSL driver.  So, same ioctl number can be assigned for both to avoid 
 * usage of an extra ioctl number.
 */
#define LROCTRL_CONFIG	         EFM_PREEMPTION

#define XDSL_CONFIG      ETH_PHY_READ_WRITE

typedef struct lroConfig_s {
	char getOrSet; 	// 0 means get
			// 1 means set
	char lroStatus; // 0 means enable
			// 1 means disable
}lroConfig_t;

#define LRO_CONFIG_SET 0
#define LRO_CONFIG_GET 1

#define LRO_DISABLE   0
#define LRO_ENABLE    1

#endif
