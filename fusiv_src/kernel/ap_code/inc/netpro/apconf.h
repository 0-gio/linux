/**
 * Copyright (C) 2013-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 * 
 * Info  : Modules configuration to build AP binaries 
 */


#ifndef _APCONF_H_
#define _APCONF_H_

#include <sysconf.h>

#if defined(IS_VX185) && IS_VX185
#include <apautoconf_185.h>
#elif defined(IS_VX180) && IS_VX180
#include <apautoconf_180.h>
#else
#include <apautoconf_200.h>
#endif

#define   PORT_MONITORING       0
#define   UART2                 0
#define   CONFIG_AP_BWMON_STATS 1

#if defined(CONFIG_FUSIV_KERNEL_PERI_AP) || defined(CONFIG_FUSIV_KERNEL_PERI_AP_MODULE)
/* Following Macro is to enable support in host code for ETH-WLAN Hdr
*  conversion at AP level.
*  It's mandatory that WLAN_ETH_8023 macro in inc/netpro/apconf.h must be
*  defined to have this support at AP level */
#if 0
#define WLAN_FASTPATH	1
#ifdef WLAN_ETH_8023
#define ETH_WLAN_HDR_CONVERT 1
#endif
#endif
#endif

/* To Enable IPCQ priority mechanism */
#if defined(IS_VX180) && IS_VX180
#define IPCQOS	                0
#else
#define IPCQOS		        0
#endif

/* To Enable H/W tagging mechanism of incoming packets */
#if defined(IS_VX180) && IS_VX180
#define PACKET_TAGGING 		0
#else
#define PACKET_TAGGING 		0
#endif
#define FASTPATH_FOR_FRAGMENTS  0

#if defined(VENDOR_TAG) && VENDOR_TAG
/* NOTE: Either REALTEK or MARVELL should be enabled but not together
*/
#define   MARVELL             0
#define   REALTEK             1

#if (defined(MARVELL) && MARVELL) && (defined(REALTEK) && REALTEK)
  Only one type of switch can be enabled.
#endif
#endif

// IPv4 into IPv6 can not be without IPv6 code
#if defined(IPV6) && IPV6
#if (defined(IS_VX185) && IS_VX185)
    #define   	IPV4_INTO_IPV6        	1
	#define	IPV4_TO_IPV6_TUNNELING		1
    #define	IPV4_TO_IPV6_TRANSLATION	1
    #define	IPV6_TO_IPV4_TUNNELING		1
    #define	IPV6_TO_IPV4_TRANSLATION	1
#else
 
// Tunnel code: include by linux kernel option
// Translation: include by following Macros.
//  		IPV4_TO_IPV6_TRANSLATION
//  		IPV6_TO_IPV4_TRANSLATION

#if defined (CONFIG_IPV6_TUNNEL) || defined (CONFIG_IPV6_TUNNEL_MODULE)
    #define	IPV4_TO_IPV6_TUNNELING		1
#else
    #define	IPV4_TO_IPV6_TUNNELING		0
#endif
    #define	IPV4_TO_IPV6_TRANSLATION	1

#if defined (CONFIG_IPV6_SIT) || defined (CONFIG_IPV6_SIT_MODULE) 
    #define	IPV6_TO_IPV4_TUNNELING		1
#else
    #define	IPV6_TO_IPV4_TUNNELING		0
#endif
    #define	IPV6_TO_IPV4_TRANSLATION	1

#if (IPV4_TO_IPV6_TUNNELING) || (IPV4_TO_IPV6_TRANSLATION)
    #define   	IPV4_INTO_IPV6        		1	// This is maintained for vx180 AP code, which
							// still refers to this flag. This should be 
							// removed later and the following 4 flags should
							// be used.
#else
    #define   	IPV4_INTO_IPV6        		0	
#endif //(IPV4_TO_IPV6_TUNNELING) ||(IPV4_TO_IPV6_TRANSLATION)

#endif //IS_VX185
#endif //IPV6

#if !((defined(IS_VX180) && IS_VX180) || (defined(IS_VX185) && IS_VX185))
#define   PERI_INQ2_ADDR        0x191A0610
#endif

// Protection from uncompatible combinations
// This should be at the end of file

#if (defined(IPV4_INTO_IPV6) && IPV4_INTO_IPV6) && (defined(UART2) && UART2)
 Cannot coexist. .sbss+.sdata sections are too long
#endif

#if !((defined(IS_VX180) && IS_VX180) || (defined(IS_VX185) && IS_VX185))
#if (defined(IPV4_INTO_IPV6) && IPV4_INTO_IPV6) && (defined(VENDOR_TAG) && VENDOR_TAG)
 Flow entry address calculation is not correct for this combination
#endif

#if (defined(IPV6) && IPV6) && (defined(WLAN_ETH_8023) && WLAN_ETH_8023)
// Cannot coexist. pmem is in shortage for both options to be enabled.
#endif

#if (defined(POLICY_BASED_VLAN) && POLICY_BASED_VLAN) && (defined(VENDOR_TAG) && VENDOR_TAG)
 Cannot coexist .pmem and .dmem is in shortage for both options to be enabled.
#endif
#endif

#if defined(IS_VX185) && IS_VX185
/* As such, not code is under this macro (except static_RFT), 
 * disabling this causes nothing; But still make sure that
 * if you disable at toolkit code; disable here also.
 * 16th Dec 2010.
 */
#define	MESH_NETWORK 	1

// This flag compiles the software based IPQoS scheduler for ATM interface
#if defined(CONFIG_ATM)
#define DWRR_SOFT_IPQOS_SCHEDULER       0
#endif
// This flag enables enqueueing at the head of the IPQoS queues. 
#define DWRR_HOQ_ENQUEUE_ENABLE		1
#endif

#define	LOW_BW_LATENCY_FIX		1

#define	VX185_BONDING_WEIGHTED_TX	1

#endif /* _APCONF_H_ */
