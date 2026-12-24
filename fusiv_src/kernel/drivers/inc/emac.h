/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * Info:
 * support for setlink and getlink commands on all fusiv platforms
 */

#ifndef _EMAC_H_
#define _EMAC_H_

#include <ethdriver/common/indlinksetup.h>
#include <ethdriver/common/indlinkstate.h>

/* 
   Commented and the alternate/appropriate macros used from indlinksetup.h 
   Also all dependencies on this header file are changed accordingly.
*/
#if 0
#define SPEED_10 0
#define SPEED_100 1
#define SPEED_AUTO 2
#define DUPLEX_HALF 0
#define DUPLEX_FULL 1
#define DUPLEX_AUTO 2

#define IF_SET 0
#define IF_GET 1
#define IF_STAT 2
#endif

typedef struct user_emac_s
{
	unsigned char ifname[IFNAMSIZ];
	unsigned int speed;
	unsigned int duplex;
} user_emac_t; 

typedef struct eth_link_state_s
{
    ind_link_setup_t req;    /* Requested configuration */
    ind_link_state_t nego;   /* Negotiated configuration */
} eth_link_state_t;
#endif
