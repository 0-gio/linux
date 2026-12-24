/*
* Copyright c                  Realtek Semiconductor Corporation, 2009  
* All rights reserved.
* 
* Program : Switch table Layer3 route driver,following features are included:
*	Route/Multicast
* Abstract :
* Author : hyking (hyking_liu@realsil.com.cn)  
*/

#ifndef RTL865X_ASICL3_H
#define RTL865X_ASICL3_H

#include <linux/in6.h>

#define RTL8651_IPTABLE_SIZE			16
#define RTL8651_PPPOETBL_SIZE			8
#define RTL8651_NEXTHOPTBL_SIZE		32
#define RTL8651_ROUTINGTBL_SIZE		8
#define RTL8651_ARPTBL_SIZE			512

#if defined(CONFIG_RTL_8685S_HWNAT)

#define RTL8198C_V6NEIGHTBL_SIZE		256
#define RTL8198C_DSLITETBL_SIZE		8
#define RTL8198C_V6NEXTHOPTBL_SIZE		32
#define RTL8198C_IPv6RDTBL_SIZE 8
#define RTL8198C_IPv6MCASTTBL_SIZE 256
#define RTL8198C_IPv6ROUTINGTBL_SIZE 8
#endif /* CONFIG_RTL_8685S_HWNAT */



#if defined (CONFIG_RTL8196C_REVISION_B) || defined (CONFIG_RTL8198_REVISION_B) 
#define RTL8651_IPMULTICASTTBL_SIZE		256
#define RTL8651_MULTICASTTBL_SIZE		256
#else
#define RTL8651_IPMULTICASTTBL_SIZE		64
#define RTL8651_MULTICASTTBL_SIZE		64
#endif

#ifdef CONFIG_RTL_8685S_HWNAT
#define RTL8198C_IPv6MULTICASTTBL_SIZE		256
#define RTL8198C_v6MULTICASTTBL_SIZE		256
#endif

typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        internalIP;
    /* word 1 */
    ipaddr_t        externalIP;
    /* word 2 */
    uint32          reserv0     : 24;
    uint32          nextHop     : 5;
    uint32          isLocalPublic   : 1;
    uint32          isOne2One       : 1;
    uint32          valid       : 1;
#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    ipaddr_t        internalIP;
    /* word 1 */
    ipaddr_t        externalIP;
    /* word 2 */
    uint32          valid       : 1;
    uint32          isOne2One       : 1;
    uint32          isLocalPublic   : 1;
    uint32          nextHop     : 5;
    uint32          reserv0     : 24;
#endif /*_LITTLE_ENDIAN*/
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl8651_tblAsic_extIpTable_t;

typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    uint16          reserv0     : 13;
    uint16          ageTime     : 3;
    uint16          sessionID;
#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    uint16          sessionID;
    uint16          ageTime     : 3;
    uint16          reserv0     : 13;
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl8651_tblAsic_pppoeTable_t;



typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    uint32          reserv0     : 11;
    uint32          nextHop     : 10;
    uint32          PPPoEIndex  : 3;
    uint32          dstnetif     : 3;
    uint32          IPIndex     : 4;
    uint32          type        : 1;
#else
    /* word 0 */
    uint32          type        : 1;
    uint32          IPIndex     : 4;
    uint32          dstnetif      : 3;
    uint32          PPPoEIndex  : 3;
    uint32          nextHop     : 10;
    uint32          reserv0     : 11;
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl865xc_tblAsic_nextHopTable_t;

typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			reserv0 	: 10;
	uint32			nextHop 	: 11;
#else
	uint32			reserv0 	: 11;
	uint32			nextHop 	: 10;
#endif
    uint32          PPPoEIndex  : 3;
    uint32          dstVid      : 3;
    uint32          IPIndex     : 4;
    uint32          type        : 1;
#else
    /* word 0 */
    uint32          type        : 1;
    uint32          IPIndex     : 4;
    uint32          dstVid      : 3;
    uint32          PPPoEIndex  : 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			nextHop 	: 11;
	uint32			reserv0 	: 10;

#else
	uint32			nextHop 	: 10;
	uint32			reserv0 	: 11;
#endif

#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl8651_tblAsic_nextHopTable_t;



typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        IPAddr;

    /* word 1 */
    union {
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)			
			uint32          DSLiteIdx1_0     : 2;
            uint32          DSLiteEgress     : 1;
#else
            uint32          reserv0     : 3;
#endif
			uint32		  ARPIpIdx	: 3;
            uint32          ARPEnd      : 6;			
            uint32          ARPStart    : 6;
            uint32          netif         : 3;
            uint32          isDMZ      : 1;			
            uint32          internal   : 1;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          IPMask      : 5;
        } ARPEntry;
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)			
			uint32          DSLiteIdx1_0     : 2;
		    uint32          DSLiteEgress     : 1;	
			uint32			nextHop10_10:1;
			uint32			reserv0 	: 4;

#else		
            uint32          reserv0     : 8;
#endif
			uint32          nextHop     : 10;
            uint32          netif         : 3;
            uint32          isDMZ      : 1;
            uint32          internal   : 1;
            uint32          process     : 3;			
            uint32          valid       : 1;
            uint32          IPMask      : 5;
        } L2Entry;
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)		
			uint32			DSLiteIdx1_0	 : 2;
			uint32			DSLiteEgress	 : 1;
			uint32			nextHop10_10:1;
			uint32			reserv0 	: 1;

#else
            uint32          reserv0     : 5;
#endif
            uint32          PPPoEIndex  : 3;
            uint32          nextHop     : 10;
	     uint32          netif         : 3;						
            uint32          isDMZ      : 1;
            uint32          internal   : 1;
            uint32          process     : 3;
            uint32          valid       : 1;
            uint32          IPMask      : 5;
        } PPPoEEntry;
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32          DSLiteIdx1_0     : 2;
	        uint32          DSLiteEgress     : 1;		
            uint32          reserv0     : 1;
#else
            uint32          reserv0     : 4;
#endif
			uint32          IPDomain    : 3;
            uint32          nhAlgo      : 2;
            uint32          nhNxt       : 5;
            uint32          nhStart     : 4;
            uint32          nhNum       : 3;
	     uint32          isDMZ      : 1;
	     uint32          internal   : 1;
	     uint32          process     : 3;
	     uint32          valid       : 1;
            uint32          IPMask      : 5;			
        } NxtHopEntry;

#if defined(CONFIG_RTL_8685S_HWNAT)
	/* word 2 */
    uint32          reservw2:31;	
	uint32			DSLiteIdx2_2: 1;
#endif


    } linkTo;
#else /*_LITTLE_ENDIAN*/

    /* word 0 */
    ipaddr_t        IPAddr;
    /* word 1 */
    union {
        struct {
            uint32          IPMask      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;
			
            uint32          netif         : 3;
            uint32          ARPStart    : 6;
            uint32          ARPEnd      : 6;
            uint32		  ARPIpIdx	: 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;
#else
            uint32          reserv0     : 3;
#endif
        } ARPEntry;
        struct {
            uint32          IPMask      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;

            uint32          netif         : 3;			
            uint32          nextHop     : 10;
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			reserv0 	: 4;
			uint32			nextHop10_10:1;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;
#else
            uint32          reserv0     : 8;
#endif
        } L2Entry;
        struct {
            uint32          IPMask      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;
			
	     uint32          netif         : 3;			
            uint32          nextHop     : 10;
            uint32          PPPoEIndex  : 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			reserv0 	: 1;
			uint32			nextHop10_10:1;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;

#else
            uint32          reserv0     : 5;
#endif
        } PPPoEEntry;
        struct {
            uint32          IPMask      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;

		
            uint32          nhNum       : 3;
            uint32          nhStart     : 4;
            uint32          nhNxt       : 5;
            uint32          nhAlgo      : 2;
            uint32          IPDomain    : 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
            uint32          reserv0     : 4;
#else
			uint32			reserv0 	: 1;
			uint32			DSLiteEgress	 : 1;
			uint32			DSLiteIdx1_0	 : 2;
#endif
        } NxtHopEntry;
    } linkTo;
#endif /*_LITTLE_ENDIAN*/
    /* word 2 */
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			DSLiteIdx2_2: 1;
	uint32			reservw2:31;
#else
    uint32          reservw2;
#endif
	/* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl865xc_tblAsic_l3RouteTable_t;

typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			reserv0 	: 15;
	uint32			nextHop10_10:1;
#else
	uint32			reserv0 	: 16;
#endif
    uint32          aging:5;
    uint32          nextHop     : 10;
    uint32          valid       : 1;
#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    uint32          valid       : 1;
    uint32          nextHop     : 10;
    uint32		  aging:5;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			nextHop10_10:1;
	uint32			reserv0 	: 15;
#else
	uint32			reserv0 	: 16;
#endif
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
} rtl865xc_tblAsic_arpTable_t;

typedef struct {
#if (defined (CONFIG_RTL8196C_REVISION_B) || defined (CONFIG_RTL8198_REVISION_B)) && !defined(CONFIG_RTL_8685S_HWNAT)
    /* word 0 */
    ipaddr_t        srcIPAddr;
    /* word 1 */
    uint32          srcPort      : 4;
    uint32          destIPAddrLsbs : 28;

    /* word 2*/
    uint32          reserv0     : 14;
    uint32          ageTime     : 3;
    uint32          toCPU       : 1;
    uint32          valid       : 1;
    uint32          extIPIndex  : 4;
    uint32          portList    : 9;

    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
#elif defined(CONFIG_RTL_8685S_HWNAT)
/* word 0 */
 ipaddr_t		 srcIPAddr;
 /* word 1 */
 uint32 		 srcPort	  : 4;
 uint32 		 destIPAddrLsbs : 28;

 /* word 2*/
 uint32 		 reserv0	 : 11;
 uint32 		 difidx 	 : 3;
 uint32 		 ageTime	 : 3;
 uint32 		 toCPU		 : 1;
 uint32 		 valid		 : 1;
 uint32 		 extIPIndex  : 4;
 uint32			 extPortList : 3;
 uint32 		 portList	 : 6;

 /* word 3 */
 uint32 		 reservw3;
 /* word 4 */
 uint32 		 reservw4;
 /* word 5 */
 uint32 		 reservw5;
 /* word 6 */
 uint32 		 reservw6;
 /* word 7 */
 uint32 		 reservw7;
#else
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        srcIPAddr;
    /* word 1 */
    uint32          srcVidL      : 4;
    uint32          destIPAddrLsbs : 28;

    /* word 2*/
    uint32          reserv0     : 2;
    uint32  	  extIPIndexH : 1;
    uint32          ageTime     : 3;
    uint32          extPortList : 3;
    uint32          srcPortExt  : 1;
    uint32          toCPU       : 1;
    uint32          valid       : 1;
    uint32          extIPIndex  : 3;
    uint32          portList    : 6;
    uint32          srcPort    : 3;
    uint32		  srcVidH: 8;
#else
    /* word 0 */
    ipaddr_t        srcIPAddr;
    /* word 1 */
    uint32          destIPAddrLsbs : 28;
    uint32          srcVidL      :4 ;
    /* word 2*/
    uint32		  srcVidH:8;
    uint32          srcPort   : 3;
    uint32          portList   : 6;
    uint32          extIPIndex  : 3;
    uint32          valid       : 1;
    uint32          toCPU       : 1;
    uint32          srcPortExt  : 1;
    uint32          extPortList : 3;
    uint32          ageTime     : 3;
    uint32  	  extIPIndexH : 1;
    uint32          reserv0     : 2;

#endif /*_LITTLE_ENDIAN*/
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
#endif
} rtl865xc_tblAsic_ipMulticastTable_t;

typedef struct rtl865x_tblAsicDrv_extIntIpParam_s {
	    ipaddr_t 	extIpAddr;
	    ipaddr_t 	intIpAddr;
	    uint32 		nhIndex; //index of next hop table
	    uint32 		localPublic:1, //for local public =1,extIpAddr should same as intIpAddr
	           		nat:1;	//for nat =0 ,intIpAddr should be 0.0.0.0 to prevent unexpected results
} rtl865x_tblAsicDrv_extIntIpParam_t;

typedef struct rtl865x_tblAsicDrv_pppoeParam_s {
	uint16 sessionId;
	uint16 age;
} rtl865x_tblAsicDrv_pppoeParam_t;


typedef struct rtl865x_tblAsicDrv_nextHopParam_s {
	uint32 nextHopRow;
	uint32 nextHopColumn;
	uint32 pppoeIdx;
	uint32 dvid;	//note: dvid means DVID index here! hyking
	uint32 extIntIpIdx;
	uint32 isPppoe:1;
} rtl865x_tblAsicDrv_nextHopParam_t;

typedef struct rtl865x_tblAsicDrv_routingParam_s {
    ipaddr_t ipAddr;
    ipaddr_t ipMask;	/*	software : ipmask
							asic  0: only care IP[31] 1: care IP[31:30] ...  30: care IP[31:1]31 care IP[31:0]
						*/
    uint32 process; 	//0: pppoe, 1:direct, 2:indirect, 4:Strong CPU, 5:napt nexthop
    uint32 vidx;		//netif index
/*process arp*/
    uint32 arpStart;  	//arpStart>>3 =asic
    uint32 arpEnd;		//arpEnd >> 3 = asic
    uint32 arpIpIdx; 	/* for RTL8650B C Version Only */
/*process direct and pppoe ,nxthop */
    uint32 nextHopRow;
    uint32 nextHopColumn;
/*process pppoe*/
    uint32 pppoeIdx;
/*process napt nexthop*/
    uint32 nhStart; 	//exact index,start form next nexthopidx=nhStar(0~32)t  ---> asic=nhStar/2(0~15)
    uint32 nhNum; 		//exact number ,vaild value 2/4/8/16/32(software) ---> 0/1/2/3/4(asic)
    uint32 nhNxt;
    uint32 nhAlgo;
    uint32 ipDomain;
    uint16 	internal:1,
	DMZFlag:1;
	
//	uint32 netif;		//useless ,same as vidx
#if defined(CONFIG_RTL_8685S_HWNAT)
/*ipv6*/
	uint8 DSLiteEgress;
	uint8 DSLiteIdx;
#endif
		
} rtl865x_tblAsicDrv_routingParam_t;



typedef struct rtl865x_tblAsicDrv_arpParam_s {
	uint32 nextHopRow;
	uint32 nextHopColumn;
	uint32 aging;	
} rtl865x_tblAsicDrv_arpParam_t;

typedef struct rtl865x_tblAsicDrv_multiCastParam_s {
	ipaddr_t	sip;
	ipaddr_t	dip;
	uint16	svid;
	uint16	port;	//source port  6~8: extPort 0~2  9:cpu port
	uint32	mbr;
	uint16	age;
	uint16	cpu;
	uint16	extIdx;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint8	difidx; //destination interface idx 
#endif

} rtl865x_tblAsicDrv_multiCastParam_t;

#if defined(CONFIG_RTL_8685S_HWNAT)

typedef struct rtl8198C_tblAsicDrv_ipv6routingParam_s {
    struct in6_addr ipAddr;
    uint32 ipMaskNum;
	uint32 valid;
    uint32 process; 	//0: pppoe, 1:direct, 2:indirect, 4:Strong CPU, 5:napt nexthop
    /*arp*/
	    uint32 netif;		//for arp(indirect),direct,pppoe
		uint32 subnetIdx;  
	/*direct*/
    uint32 nextHopRow;		//for direct,pppoe
    uint32 nextHopColumn;	//for direct,pppoe
	/*pppoe*/
    uint32 pppoeIdx;
	/*nexthop*/	
	uint32 nhNum; //exact number	
    uint32 nhStart; //exact index
    uint32 nhNxt;
    uint32 nhAlgo;
	/*v6Rd*/
	uint32 v6rdeg;
	uint32 v6rdIdx;

} rtl8198C_tblAsicDrv_ipv6routingParam_t;

typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        IPAddr0;

    /* word 1 */
    ipaddr_t        IPAddr1;

    /* word 2 */
    ipaddr_t        IPAddr2;

    /* word 3 */
    ipaddr_t        IPAddr3;

    /* word 4 */
    union {
        struct {
			uint32			reserv0		:15;
            uint32		    subnetIdx	: 3;
            uint32          netif		: 3;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          ipMaskNum      : 7;
        } ARPEntry;
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			reserv1 	: 4;
			uint32			nextHop10_10 : 1;
			uint32			reserv0 	:3;
#else
			uint32			reserv0 	: 8;
#endif

            uint32          nextHop     : 10;
            uint32          netif		: 3;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          ipMaskNum      : 7;
        } L2Entry;
        struct {
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			reserv1 	: 4;
			uint32			nextHop10_10: 1;
#else
			uint32			reserv0 	: 5;
#endif

			uint32			pppIdx		: 3;
            uint32          nextHop     : 10;
            uint32          netif		: 3;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          ipMaskNum      : 7;
        } PPPoEEntry;
        struct {
            uint32          reserv0     : 7;
            uint32          nhAlgo      : 2;
            uint32          nhNxt       : 5;
            uint32          nhStart     : 4;
            uint32          nhNum       : 3;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          ipMaskNum      : 7;			
        } NxtHopEntry;

    } linkTo;

	/* word 5 */
	uint32			rsvd		:28;
	uint32			v6rdIdx		: 3;
	uint32			v6rdEg		: 1;
#else /*_LITTLE_ENDIAN*/

    /* word 0 */
    ipaddr_t        IPAddr0;

    /* word 1 */
    ipaddr_t        IPAddr1;

    /* word 2 */
    ipaddr_t        IPAddr2;

    /* word 3 */
    ipaddr_t        IPAddr3;

    /* word 4 */
     union {
        struct {
            uint32          ipMaskNum      : 7;
            uint32          valid       : 1;			
            uint32          process     : 3;
            uint32          netif		: 3;
            uint32		    subnetIdx	: 3;
			uint32			reserv0		:15;
        } ARPEntry;
        struct {
            uint32          ipMaskNum      : 7;
            uint32          valid       : 1;			
            uint32          process     : 3;
            uint32          netif		: 3;
            uint32          nextHop     : 10;
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			reserv0 	:3;
			uint32			nextHop10_10 : 1;
			uint32			reserv1 	: 4;

#else
			uint32			reserv0 	: 8;
#endif	

        } L2Entry;
        struct {
            uint32          ipMaskNum      : 7;
            uint32          valid       : 1;			
            uint32          process     : 3;
            uint32          netif		: 3;
            uint32          nextHop     : 10;
			uint32			pppIdx		: 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
			uint32			nextHop10_10	: 1;
			uint32			reserv0 	: 4;

#else
			uint32			reserv0 	: 5;
#endif

        } PPPoEEntry;
        struct {
            uint32          ipMaskNum      : 7;
            uint32          valid       : 1;			
            uint32          process     : 3;
            uint32          nhNum       : 3;
            uint32          nhStart     : 4;
            uint32          nhNxt       : 5;
            uint32          nhAlgo      : 2;
            uint32          reserv0     : 7;
        } NxtHopEntry;

    } linkTo;

	/* word 5 */
	uint32			v6rdEg		: 1;
	uint32			v6rdIdx		: 3;
	uint32			rsvd		:28;
#endif /*_LITTLE_ENDIAN*/

    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;
	
} rtl8198C_tblAsic_IPv6_l3RouteTable_t;


typedef struct rtl8198C_tblAsicDrv_IPv6multiCastParam_s {
	struct in6_addr srcIPAddr;
	struct in6_addr destIPAddr;
	uint16	srcPort;
	uint32	portMember;
	uint32	extPortMember;
	uint16	v6rdEngress;
	uint16  v6rdTbIdx;
#if defined(CONFIG_RTL_8685S_HWNAT)	
		uint16	difidx;
#endif
	uint16	valid:1,
			toCPU:1,
			ageTime:3;
} rtl8198C_tblAsicDrv_IPv6multiCastParam_t;


typedef struct {

#ifndef _LITTLE_ENDIAN

    /* word 0 */
    ipaddr_t        srcIPAddr0;
    /* word 1 */
    ipaddr_t        srcIPAddr1;
    /* word 2 */
    ipaddr_t        srcIPAddr2;
	/* word 3 */
    ipaddr_t        srcIPAddr3;

    /* word 4*/
    ipaddr_t        destIPAddr0;
    /* word 5*/
    ipaddr_t        destIPAddr1;
    /* word 6*/
    ipaddr_t        destIPAddr2;
    /* word 7*/
	uint32          srcPort      :4 ;
    ipaddr_t        destIPAddr3:28;


    /* word 8*/
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			reserv0 	: 11;
	uint32			difidx		: 3;
#else
	uint32			reserv0 	: 14;
#endif

    uint32          ageTime     : 3;
    uint32          toCPU       : 1;
    uint32          valid       : 1;
    uint32          v6rdTbIdx   : 3;
    uint32          v6rdEngress   : 1;
    uint32          extPortMember   : 3;
    uint32          portMember   : 6;


#else
    /* word 0 */
    ipaddr_t        srcIPAddr0;
    /* word 1 */
    ipaddr_t        srcIPAddr1;
    /* word 2 */
    ipaddr_t        srcIPAddr2;
	/* word 3 */
    ipaddr_t        srcIPAddr3;

    /* word 4*/
    ipaddr_t        destIPAddr0;
    /* word 5*/
    ipaddr_t        destIPAddr1;
    /* word 6*/
    ipaddr_t        destIPAddr2;
    /* word 7*/
    ipaddr_t        destIPAddr3:28;
    uint32          srcPort      :4 ;

    /* word 8*/
    uint32          portMember   : 6;
    uint32          extPortMember   : 3;
    uint32          v6rdEngress   : 1;
    uint32          v6rdTbIdx   : 3;
    uint32          valid       : 1;
    uint32          toCPU       : 1;
    uint32          ageTime     : 3;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			difidx		: 3;
	uint32			reserv0 	: 11;
#else
	uint32			reserv0 	: 14;
#endif


#endif /*_LITTLE_ENDIAN*/

    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_IPv6ipMulticastTable_t;


typedef struct rtl8198C_tblAsicDrv_DSLiteParam_s {
	struct in6_addr hostIP;
	struct in6_addr ipAFTR;
	uint32	hostIPMaskNum;
	uint32	ipMaskAFTRNum;
	uint32	dslMtu;
	uint32	valid;

} rtl8198C_tblAsicDrv_DSLiteParam_t;


typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        hostIP0;
    /* word 1 */
    ipaddr_t        hostIP1;
    /* word 2 */
    ipaddr_t        hostIP2;
    /* word 3 */
    ipaddr_t        hostIP3;
	
    /* word 4 */
    uint32          ipAFTR24_0       : 25;	
    uint32          hostIPMaskNum       : 7;

    /* word 5 */
    uint32          ipAFTR56_25;

    /* word 6 */
    uint32          ipAFTR88_57;
	
    /* word 7 */
    uint32          ipAFTR120_89;
	
    /* word 8 */
    uint32          reserv0: 2;
    uint32          valid:1;
	uint32			dslMtu:15;	  
    uint32          ipMaskAFTRNum:7;
    uint32          ipAFTR127_121:7;

#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    ipaddr_t        hostIP0;
    /* word 1 */
    ipaddr_t        hostIP1;
    /* word 2 */
    ipaddr_t        hostIP2;
    /* word 3 */
    ipaddr_t        hostIP3;
	
    /* word 4 */
    uint32          hostIPMaskNum       : 7;
    uint32          ipAFTR24_0       : 25;

    /* word 5 */
    uint32          ipAFTR56_25;

    /* word 6 */
    uint32          ipAFTR88_57;
	
    /* word 7 */
    uint32          ipAFTR120_89;
	
    /* word 8 */
    uint32          ipAFTR127_121:7;
    uint32          ipMaskAFTRNum:7;
    uint32          dslMtu:15;	
    uint32          valid:1;
    uint32          reserv0: 2;


#endif /*_LITTLE_ENDIAN*/

    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_DSLiteTable_t;

typedef struct rtl8198C_tblAsicDrv_v6RDParam_s {
	
	ipaddr_t 	ipCE;
	uint16		ipMaskCENum;
	uint64		v6rdPrefix;
	uint32		maskPrefixNum;
	ipaddr_t 	ipBR;
	uint32		maskBRNum;
	uint16		v6RDmtu:15,
				valid:1;

} rtl8198C_tblAsicDrv_v6RDParam_t;


typedef struct {
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        ipCE;

    /* word 1 */
	uint32 			v6rdPrefix25_0:26;	
	uint32 			ipMaskCENum:6;

    /* word 2 */
	uint32 			v6rdPrefix57_26:32;

    /* word 3 */
	uint32			ipBR19_0:20;	
	uint32			maskPrefixNum:6;
	uint32 			v6rdPrefix63_58:6;
	
    /* word 4 */
	uint32			v6RDmtu:15;
	uint32			maskBRNum:5;
	uint32			ipBR31_20:12;	

    /* word 5 */	
	uint32 			reservw5:31;	
	uint32			valid:1;

#else /*_LITTLE_ENDIAN*/

    /* word 0 */
    ipaddr_t        ipCE;

    /* word 1 */
	uint32 			ipMaskCENum:6;
	uint32 			v6rdPrefix25_0:26;
	
    /* word 2 */
	uint32 			v6rdPrefix57_26:32;
	
    /* word 3 */
	uint32 			v6rdPrefix63_58:6;
	uint32			maskPrefixNum:6;
	uint32			ipBR19_0:20;	
	
    /* word 4 */
	uint32			ipBR31_20:12;	
	uint32			maskBRNum:5;
	uint32			v6RDmtu:15;

    /* word 5 */	
	uint32			valid:1;
	uint32 			reservw5:31;

	
#endif /*_LITTLE_ENDIAN*/

    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_v6RDTable_t;



typedef struct rtl8198C_tblAsicDrv_v6NeighParam_s {
	uint32 valid;
	uint32 nextHopRow;
	uint32 nextHopColumn;
	uint32 subnetIdx;
	uint64 hostID;
	uint32 age;

} rtl8198C_tblAsicDrv_v6NeighParam_t;



typedef struct {
#ifndef _LITTLE_ENDIAN

    /* word 0 */
	uint32			hostID17_0:18;
	uint32			subnetIdx:3;
	uint32			nexthop:10;
	uint32			valid:1;

	/* word 1 */
	uint32			hostID49_18:32;
	
	/* word 2 */
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			reservw2:12;
	uint32			nexthop10_10:1;
#else
	uint32			reservw2:13;
#endif

	uint32			age:5;		
	uint32			hostID63_50:14;

#else /*_LITTLE_ENDIAN*/

    /* word 0 */
	uint32			valid:1;
	uint32			nexthop:10;
	uint32			subnetIdx:3;
	uint32			hostID17_0:18;

	/* word 1 */
	uint32			hostID49_18:32;
	
	/* word 2 */
	uint32			hostID63_50:14;
	uint32			age:5;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			nexthop10_10:1;
	uint32			reservw2:12;
#else
	uint32			reservw2:13;
#endif


	
#endif /*_LITTLE_ENDIAN*/

    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_v6NeighTable_t;


typedef struct rtl8198C_tblAsicDrv_v6NexthopParam_s {
	uint32 isPppoe;
	uint32 destVlanIdx;
	uint32 pppTbIdx;
	uint32 nextHopRow;
	uint32 nextHopColumn;


} rtl8198C_tblAsicDrv_v6NexthopParam_t;


typedef struct rtl8198C_tblAsic_v6NexthopTable_s{
#ifndef _LITTLE_ENDIAN

	/* word 0 */
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			reservw0:14;
	uint32			nexthop:11;
#else
	uint32			reservw0:15;
	uint32			nexthop:10;
#endif
	uint32			pppTbIdx:3;
	uint32			destVlanIdx:3;
	uint32			isPppoe:1;

#else /*_LITTLE_ENDIAN*/

    /* word 0 */
	uint32			isPppoe:1;
	uint32			destVlanIdx:3;
	uint32			pppTbIdx:3;
#if defined(CONFIG_RTL_8685S_HWNAT)
	uint32			nexthop:11;
	uint32			reservw0:14;
#else
	uint32			nexthop:10;
	uint32			reservw0:15;
#endif

	
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_v6NexthopTable_t;
typedef struct rtl8198C_tblAsicDrv_extIntIpParam_s {
	    ipaddr_t 	extIpAddr;
	    ipaddr_t 	intIpAddr;
	    uint32 		nhIndex; //index of next hop table
	    uint32 		localPublic:1,
	           		nat:1;
} rtl8198C_tblAsicDrv_extIntIpParam_t;


typedef struct rtl8198C_tblAsic_extIpTable_s{
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        internalIP;
    /* word 1 */
    ipaddr_t        externalIP;
    /* word 2 */
    uint32          reserv0     : 24;
    uint32          nextHop     : 5;
    uint32          isLocalPublic   : 1;
    uint32          isOne2One       : 1;
    uint32          valid       : 1;
#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    ipaddr_t        internalIP;
    /* word 1 */
    ipaddr_t        externalIP;
    /* word 2 */
    uint32          valid       : 1;
    uint32          isOne2One       : 1;
    uint32          isLocalPublic   : 1;
    uint32          nextHop     : 5;
    uint32          reserv0     : 24;
#endif /*_LITTLE_ENDIAN*/
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
	
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_extIpTable_t;


typedef struct rtl8198C_tblAsicDrv_pppoeParam_s {
	uint16 sessionId;
	uint16 age;
} rtl8198C_tblAsicDrv_pppoeParam_t;

typedef struct rtl8198C_tblAsic_pppoeTable_s{
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    uint16          reserv0     : 13;
    uint16          ageTime     : 3;
    uint16          sessionID;
#else /*_LITTLE_ENDIAN*/
    /* word 0 */
    uint16          sessionID;
    uint16          ageTime     : 3;
    uint16          reserv0     : 13;
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_pppoeTable_t;


typedef struct rtl8198C_tblAsicDrv_nextHopParam_s {
	uint32 nextHopRow;
	uint32 nextHopColumn;
	uint32 pppoeIdx;
	uint32 dvid;	//note: dvid means DVID index here! hyking
	uint32 extIntIpIdx;
	uint32 isPppoe:1;
} rtl8198C_tblAsicDrv_nextHopParam_t;
typedef struct rtl8198C_tblAsic_nextHopTable_s{
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    uint32          reserv0     : 11;
    uint32          nextHop     : 10;
    uint32          PPPoEIndex  : 3;
    uint32          dstnetif     : 3;
    uint32          IPIndex     : 4;
    uint32          type        : 1;
#else
    /* word 0 */
    uint32          type        : 1;
    uint32          IPIndex     : 4;
    uint32          dstnetif      : 3;
    uint32          PPPoEIndex  : 3;
    uint32          nextHop     : 10;
    uint32          reserv0     : 11;
#endif /*_LITTLE_ENDIAN*/
    /* word 1 */
    uint32          reservw1;
    /* word 2 */
    uint32          reservw2;
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_nextHopTable_t;



typedef struct rtl8198C_tblAsicDrv_routingParam_s {
	    ipaddr_t ipAddr;
	    uint8  ipMaskNum;	/*	
							0: only care IP[31]
							1: care IP[31:30]
							30: care IP[31:1]
							31 care IP[31:0]
							*/
		uint32 valid;
	    uint32 process; //0: pppoe, 1:direct, 2:indirect, 4:Strong CPU, 5:napt nexthop
	    uint16 internal;
		uint8 isDMZ;
 	    uint32 netif;
		/*process arp*/
	    uint32 ARPStart;
	    uint32 ARPEnd;
	    uint32 ARPIpIdx; 
		/*process direct and pppoe ,nxthop */
	    uint32 nextHopRow;
	    uint32 nextHopColumn;
		/*process pppoe*/
	    uint32 PPPoEIndex;
		/*process napt nexthop*/
		uint32 nhNum; //nhnum->exactNum  0->2 1->4 2->8	3->16 4->32
	    uint32 nhStart; //nhStart*2=index
	    uint32 nhNxt;
	    uint32 nhAlgo;
	    uint32 IPDomain;
		/*ipv6*/
		uint8 DSLiteEgress;
		uint8 DSLiteIdx;
		
} rtl8198C_tblAsicDrv_routingParam_t;
typedef struct rtl8198C_tblAsic_l3RouteTable_s{
#ifndef _LITTLE_ENDIAN
    /* word 0 */
    ipaddr_t        IPAddr;

    /* word 1 */
    union {
        struct {
			uint32          DSLiteIdx1_0     : 2;
            uint32          DSLiteEgress     : 1;
            uint32		  ARPIpIdx	: 3;
            uint32          ARPEnd      : 6;			
            uint32          ARPStart    : 6;
            uint32          netif         : 3;
			
            uint32          isDMZ      : 1;			
            uint32          internal   : 1;
            uint32          process     : 3;
            uint32          valid       : 1;			
            uint32          ipMaskNum      : 5;
        } ARPEntry;
        struct {
			uint32          DSLiteIdx1_0     : 2;
		    uint32          DSLiteEgress     : 1;	
            uint32          reserv0   		 : 5;
            uint32          nextHop    		 : 10;
            uint32          netif		 : 3;
			
            uint32          isDMZ     		 : 1;
            uint32          internal  		 : 1;
            uint32          process    		 : 3;			
            uint32          valid			 : 1;
            uint32          ipMaskNum     		 : 5;
        } L2Entry;
        struct {
			uint32			DSLiteIdx1_0	 : 2;
			uint32			DSLiteEgress	 : 1;
			uint32			reserv0 	: 2;
			uint32			PPPoEIndex	: 3;
			uint32			nextHop 	: 10;
			uint32			netif		  : 3;

			uint32			isDMZ	   : 1;
			uint32			internal   : 1;
			uint32			process 	: 3;
			uint32			valid		: 1;
			uint32			ipMaskNum		: 5;

        } PPPoEEntry;
        struct {
			uint32          DSLiteIdx1_0     : 2;
	        uint32          DSLiteEgress     : 1;		
            uint32          reserv0     : 1;
            uint32          IPDomain    : 3;
            uint32          nhAlgo      : 2;
            uint32          nhNxt       : 5;
            uint32          nhStart     : 4;
            uint32          nhNum       : 3;
	    	uint32          isDMZ      : 1;
			uint32          internal   : 1;
	    	uint32          process     : 3;
	    	uint32          valid       : 1;
            uint32          ipMaskNum      : 5;			
        } NxtHopEntry;

    } linkTo;

	/* word 2 */
    uint32          reservw2:31;	
	uint32			DSLiteIdx2_2: 1;

#else /*_LITTLE_ENDIAN*/

    /* word 0 */
    ipaddr_t        IPAddr;
    /* word 1 */
    union {
        struct {
            uint32          ipMaskNum      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;
			
            uint32          netif         : 3;
            uint32          ARPStart    : 6;
            uint32          ARPEnd      : 6;
            uint32		  ARPIpIdx	: 3;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;
        } ARPEntry;
        struct {
            uint32          ipMaskNum      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;

            uint32          netif         : 3;			
            uint32          nextHop     : 10;
            uint32          reserv0     : 5;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;
        } L2Entry;
        struct {
            uint32          ipMaskNum      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;
			
	  		uint32          netif         : 3;			
            uint32          nextHop     : 10;
            uint32          PPPoEIndex  : 3;
            uint32          reserv0     : 2;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;

        } PPPoEEntry;
        struct {
            uint32          ipMaskNum      : 5;
            uint32          valid       : 1;
            uint32          process     : 3;
            uint32          internal   : 1;
            uint32          isDMZ      : 1;
		
            uint32          nhNum       : 3;
            uint32          nhStart     : 4;
            uint32          nhNxt       : 5;
            uint32          nhAlgo      : 2;
            uint32          IPDomain    : 3;
            uint32          reserv0     : 1;
            uint32          DSLiteEgress     : 1;
			uint32          DSLiteIdx1_0     : 2;

        } NxtHopEntry;
    } linkTo;


    /* word 2 */
	uint32			DSLiteIdx2_2: 1;
    uint32          reservw2:31;
	
#endif /*_LITTLE_ENDIAN*/


    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_l3RouteTable_t;



typedef struct rtl8198C_tblAsicDrv_multiCastParam_s {
	ipaddr_t	sip;
	ipaddr_t	dip;

	uint16	srcPortAddress;
	uint32	portMember;
	uint32	extPortMember;
	uint16	extIPIndex;
	uint16	valid:1,
			cpu:1,
			age:3;


} rtl8198C_tblAsicDrv_multiCastParam_t;


typedef struct rtl8198C_tblAsic_ipMulticastTable_s{

#ifndef _LITTLE_ENDIAN
    /* word 0*/
    ipaddr_t        IPAddr0;
    /* word 1 */
    uint32          srcVidL      : 4;
    uint32          destIPAddrLsbs : 28;
    /* word 2*/
    uint32          reserv0     : 10;
    uint32          ageTime     : 3;
    uint32          toCPU       : 1;
    uint32          valid       : 1;
    uint32          extIPIndex  : 4;
    uint32          extPortMember   : 3;
    uint32          portMember   : 6;
    uint32          srcPortAddress   : 4;

#else
    /* word 0 */
    ipaddr_t        srcIPAddr;
    /* word 1 */
    uint32          destIPAddrLsbs : 28;
    uint32          srcVidL      :4 ;
    /* word 2*/
    uint32          srcPortAddress   : 4;
    uint32          portMember   : 6;
    uint32          extPortMember   : 3;
    uint32          extIPIndex  : 4;
    uint32          valid       : 1;
    uint32          toCPU       : 1;
    uint32          ageTime     : 3;
    uint32          reserv0     : 10;

#endif /*_LITTLE_ENDIAN*/
    /* word 3 */
    uint32          reservw3;
    /* word 4 */
    uint32          reservw4;
    /* word 5 */
    uint32          reservw5;
    /* word 6 */
    uint32          reservw6;
    /* word 7 */
    uint32          reservw7;
    /* word 8 */
    uint32          reservw8;
    /* word 9 */
    uint32          reservw9;
    /* word 10 */
    uint32          reservw10;

} rtl8198C_tblAsic_ipMulticastTable_t;
#endif /* CONFIG_RTL_8685S_HWNAT */

/*arp*/
int32 rtl8651_setAsicArp(uint32 index, rtl865x_tblAsicDrv_arpParam_t *arpp);
int32 rtl8651_delAsicArp(uint32 index);
int32 rtl8651_getAsicArp(uint32 index, rtl865x_tblAsicDrv_arpParam_t *arpp);

/*ip*/
int32 rtl8651_setAsicExtIntIpTable(uint32 index, rtl865x_tblAsicDrv_extIntIpParam_t *extIntIpp);
int32 rtl8651_delAsicExtIntIpTable(uint32 index);
int32 rtl8651_getAsicExtIntIpTable(uint32 index, rtl865x_tblAsicDrv_extIntIpParam_t *extIntIpp);

/*pppoe*/
int32 rtl8651_setAsicPppoe(uint32 index, rtl865x_tblAsicDrv_pppoeParam_t *pppoep);
int32 rtl8651_getAsicPppoe(uint32 index, rtl865x_tblAsicDrv_pppoeParam_t *pppoep);

/*nexthop*/
int32 rtl8651_setAsicNextHopTable(uint32 index, rtl865x_tblAsicDrv_nextHopParam_t *nextHopp);
int32 rtl8651_getAsicNextHopTable(uint32 index, rtl865x_tblAsicDrv_nextHopParam_t *nextHopp);

/*L3 routing*/
int32 rtl8651_setAsicRouting(uint32 index, rtl865x_tblAsicDrv_routingParam_t *routingp);
int32 rtl8651_delAsicRouting(uint32 index);
int32 rtl8651_getAsicRouting(uint32 index, rtl865x_tblAsicDrv_routingParam_t *routingp);

#if defined(CONFIG_RTL_8685S_HWNAT)

/* 8198C L3 routing*/
int32 rtl8198C_setAsicRouting(uint32 index, rtl8198C_tblAsicDrv_routingParam_t *routingp);
int32 rtl8198C_delAsicRouting(uint32 index);
int32 rtl8198C_getAsicRouting(uint32 index, rtl8198C_tblAsicDrv_routingParam_t *routingp);


/*L3 IPv6 routing*/
int32 rtl8198C_setAsicIpv6Routing(uint32 index, rtl8198C_tblAsicDrv_ipv6routingParam_t *routingp) ; //ok
int32 rtl8198C_getAsicIpv6Routing(uint32 index, rtl8198C_tblAsicDrv_ipv6routingParam_t *routingp) ;	//ok
int32 rtl8198C_delAsicIpv6Routing(uint32 index);

/*L3 IPv6 ARP*/
int32 rtl8198C_setAsicArp6(rtl8198C_tblAsicDrv_v6NeighParam_t *arpp);
int32 rtl8198C_setAsicArp6_idx(uint32 index,rtl8198C_tblAsicDrv_v6NeighParam_t *arpp);
int32 rtl8198C_getAsicArp6(uint32 index ,rtl8198C_tblAsicDrv_v6NeighParam_t *arpp);
int32 rtl8198C_delAsicArp6(uint32 index);
int32 rtl8198C_Arp6HashFunction(rtl8198C_tblAsicDrv_v6NeighParam_t *arpp);


/*L3 IPv6 v6RD*/
int32 rtl8198C_getAsicV6Rd(uint32 index, rtl8198C_tblAsicDrv_v6RDParam_t *v6rdp);
int32 rtl8198C_setAsicV6Rd(uint32 index, rtl8198C_tblAsicDrv_v6RDParam_t *v6rdp);
int32 rtl8198C_delAsicV6Rd(uint32 index);


/*L3 IPv6 DSLite*/
int32 rtl8198C_setAsicDSLite(uint32 index, rtl8198C_tblAsicDrv_DSLiteParam_t *dslp);
int32 rtl8198C_getAsicDSLite(uint32 index, rtl8198C_tblAsicDrv_DSLiteParam_t *dslp);
int32 rtl8198C_delAsicDSLite(uint32 index);

/*L3 IPv6 Nexthop*/
int32 rtl8198C_setAsicNexthop6(uint32 index, rtl8198C_tblAsicDrv_v6NexthopParam_t *nxt6p);
int32 rtl8198C_getAsicNexthop6(uint32 index, rtl8198C_tblAsicDrv_v6NexthopParam_t *nxt6p);
int32 rtl8198C_delAsicNexthop6(uint32 index);


/*L3 IPv6 multicast*/
int32 rtl8198C_setAsicIpv6MulticastTable(uint32 index,rtl8198C_tblAsicDrv_IPv6multiCastParam_t *v6mcastp);
int32 rtl8198C_getAsicIpv6MulticastTable(uint32 index, rtl8198C_tblAsicDrv_IPv6multiCastParam_t *v6mcastp);
int32 rtl8198C_delAsicIpMulticastTable(uint32 index);
uint32 rtl8198C_ipMulticastv6TableIndex(uint32 hash_type,struct in6_addr srcAddr,struct in6_addr dstAddr);
int32 rtl8198C_setAsicV6MulticastEnable(uint32 enable);
int32 rtl8198C_getAsicV6MulticastEnable(uint32 *enable);
int32 rtl8198C_delAsicIpv6MulticastTable(uint32 index);
int rtl8198C_getAsicV6MulticastAge(struct in6_addr *sip,struct in6_addr *gip);

#endif /* CONFIG_RTL_8685S_HWNAT */

/*multicast*/
uint32 rtl8651_ipMulticastTableIndex(ipaddr_t srcAddr, ipaddr_t dstAddr);
int32 rtl8651_setAsicIpMulticastTable(rtl865x_tblAsicDrv_multiCastParam_t *mCast_t);
int32 rtl8651_delAsicIpMulticastTable(uint32 index);
int32 rtl8651_getAsicIpMulticastTable(uint32 index, rtl865x_tblAsicDrv_multiCastParam_t *mCast_t);
int32 rtl8651_setAsicMulticastPortInternal(uint32 port, int8 isInternal);
int32 rtl8651_getAsicMulticastPortInternal(uint32 port, int8 *isInternal);
int32 rtl8651_setAsicMulticastMTU(uint32 mcastMTU);
int32 rtl8651_getAsicMulticastMTU(uint32 *mcastMTU);
int32 rtl8651_setAsicMulticastEnable(uint32 enable);
int32 rtl8651_getAsicMulticastEnable(uint32 *enable);
int32 rtl865x_setAsicMulticastAging(uint32 enable);



#endif
