/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * File Name    :       $RCSfile: fusiv_interface.h,v $
 * Info                 :       Provides macro definations used for device driver
 *                      (specially for psuedo ethernet) interfaces.
 */

struct devStats{
	ULONG ulInErrors;
	ULONG ulOErrors;
	/* Akshay added following variables */
	u_int64_t ulInPkts;
	u_int64_t ulOpPkts;
	u_int64_t ulInBytes;
	u_int64_t ulOpBytes;
	u_int64_t ulInMCast;
	u_int64_t ulOpMCast;
	u_int64_t ulInBCast;
	u_int64_t ulOpBCast;
};

#define ETH_ADD_MULTI   1
#define ETH_DEL_MULTI   2
#define ETH_SET_PROMISCUOUS      100 /* These values should be different */
#define ETH_UNSET_PROMISCUOUS    101 /* than the values in inc/sockio.h defines .*/
#define ETH_SET_ALLMULTICAST     102
#define ETH_UNSET_ALLMULTICAST   103
#define DEVICE_STATS		 104

#define ETH_ENABLE_LINK          105 /* SNMP: Enable link (not persistent) */
#define ETH_DISABLE_LINK         106 /* SNMP: Disable link (not persistent) */

#define ETH_GET_RMON             107  /* returns all the info in RMON counters */
#define ETH_SWITCH_CONFIG        108  /* configures the ethernet switch */
#define ETH_FLOW_CONTROL         109 /* Enable/Disable PAUSE frame generation */



/* The following flags are used to compose the "state" passed
 * by driver state change functions.
 *
 * The state value is the "OR" of these flags
 */

#define ETH_SPEED_MASK          0x0fffffff      /* Speed in 1Kbps increments */
#define ETH_LINK_UP             0x10000000
#define ETH_LINK_DOWN           0x00000000
#define ETH_LINK_FULL_DUPLEX    0x20000000
#define ETH_LINK_HALF_DUPLEX    0x00000000


/* The baud rate coming from ETH layer is kbps. Hence the factor required
 * is 1000
 */
#define ETH_BAUD_FACTOR         1000

