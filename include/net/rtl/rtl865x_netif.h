/*
* Copyright c                  Realtek Semiconductor Corporation, 2008  
* All rights reserved.
* 
* Program : network interface driver header file
* Abstract : 
* Author : hyking (hyking_liu@realsil.com.cn)  
*/

#ifndef RTL865X_NETIF_H
#define RTL865X_NETIF_H
#include <linux/if.h>
#include "rtl_types.h"
#include "rtl_alias.h"
#ifdef CONFIG_RTL_8685S_HWNAT
#include <linux/in6.h>
#endif /* CONFIG_RTL_8685S_HWNAT */

//#define DBG_ACL
#ifdef DBG_ACL
#define DBG_ACL_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_ACL,"[RTL HW]",33,40,comment,##arg)
#else
#define DBG_ACL_PRK(format, args...)
#endif

#define RTL_CPU_PORT		8

#if defined(CONFIG_RTK_PTM_US_CTRL) && defined(CONFIG_RTL_8685S_HWNAT)
#define CONFIG_TRAP_PTM_TCP_US_TRAFFIC	1
#endif

#if !defined(CONFIG_RTL_MULTI_ETH_WAN_VLAN_BASED) && !defined(CONFIG_RTL_MULTI_ETH_WAN_MAC_BASED)
#define CONFIG_RTL_MULTI_ETH_WAN_VLAN_BASED	1
#endif

/* WAN port mask config */
#ifdef CONFIG_ETHWAN
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
#define RTL_ETHWANPORT_MASK_DEFAULT	0x10 /* port 4*/
#if defined(CONFIG_ETHWAN_MODE_SWITCH)
#define RTL_ETHWANPORT_MASK			((ethwan_mode==1) ? (1<<(ethwan_port)) : 0x00)  /* port 4*/
#else
#define RTL_ETHWANPORT_MASK     		RTL_ETHWANPORT_MASK_DEFAULT
#endif
#elif defined(CONFIG_RTL8676S)
#define RTL_ETHWANPORT_MASK_DEFAULT		0x10  /* port 4*/
#define RTL_ETHWANPORT_MASK     		RTL_ETHWANPORT_MASK_DEFAULT
#else
#define RTL_ETHWANPORT_MASK_DEFAULT		0x01  /* port 0*/
#define RTL_ETHWANPORT_MASK     		RTL_ETHWANPORT_MASK_DEFAULT
#endif
#else
#define RTL_ETHWANPORT_MASK_DEFAULT		0x00
#define RTL_ETHWANPORT_MASK     		RTL_ETHWANPORT_MASK_DEFAULT
#endif

#if defined(CONFIG_PTMWAN) || defined(CONFIG_REMOTE_ADSL_PHY)
#define RTL_PTMWANPORT_MASK_DEFAULT		0x20  /* port 5*/
#define RTL_PTMWANPORT_MASK			RTL_PTMWANPORT_MASK_DEFAULT
#else
#define RTL_PTMWANPORT_MASK_DEFAULT		0x00
#define RTL_PTMWANPORT_MASK			RTL_PTMWANPORT_MASK_DEFAULT
#endif

#define RTL_WANPORT_MASK     (RTL_ETHWANPORT_MASK|RTL_PTMWANPORT_MASK)
#define RTL_WANPORT_MASK_DEFAULT		(RTL_ETHWANPORT_MASK_DEFAULT|RTL_PTMWANPORT_MASK_DEFAULT)

/* LAN port mask config */
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
#if defined(CONFIG_DSL_VTUO) || defined(CONFIG_REMOTE_ADSL_PHY)
#define RTL_LANPORT_MASK_1_DEFAULT      0x04     /* port 2 */
#define RTL_LANPORT_MASK_2_DEFAULT      0x08     /* port 3 */
#define RTL_LANPORT_MASK_3_DEFAULT      0x10     /* port 4 */
#define RTL_LANPORT_MASK_4_DEFAULT      0x20     /* port 5 */
#define RTL_LANPORT_MASK_5_DEFAULT      0x01     /* port 0 */
#define RTL_LANPORT_MASK_6_DEFAULT      0x02 	 /* Port 1 */
#elif defined(CONFIG_ETHWAN_MODE_SWITCH)
#define RTL_LANPORT_MASK_1_DEFAULT      0x01
#define RTL_LANPORT_MASK_2_DEFAULT      0x02
#define RTL_LANPORT_MASK_3_DEFAULT      0x04
#define RTL_LANPORT_MASK_4_DEFAULT      0x08
#define RTL_LANPORT_MASK_5_DEFAULT      0x10    // default lan mode
#else
#define RTL_LANPORT_MASK_1_DEFAULT      0x01
#define RTL_LANPORT_MASK_2_DEFAULT      0x02
#define RTL_LANPORT_MASK_3_DEFAULT      0x04
#define RTL_LANPORT_MASK_4_DEFAULT      0x08
#endif
#elif defined(CONFIG_RTL8676S)
#define RTL_LANPORT_MASK_1_DEFAULT      0x01
#define RTL_LANPORT_MASK_2_DEFAULT      0x02
#define RTL_LANPORT_MASK_3_DEFAULT      0x04
#define RTL_LANPORT_MASK_4_DEFAULT      0x08
#else
#define RTL_LANPORT_MASK_1_DEFAULT      0x02
#define RTL_LANPORT_MASK_2_DEFAULT      0x04
#define RTL_LANPORT_MASK_3_DEFAULT      0x08
#define RTL_LANPORT_MASK_4_DEFAULT      0x10
#endif

/* LAN port mask config */
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
#if defined(CONFIG_DSL_VTUO) || defined(CONFIG_XDSL_CTRL_PHY_IS_DSL)
#define	RTL_LANPORT_MASK_1		RTL_LANPORT_MASK_1_DEFAULT
#define	RTL_LANPORT_MASK_2		RTL_LANPORT_MASK_2_DEFAULT
#define	RTL_LANPORT_MASK_3		RTL_LANPORT_MASK_3_DEFAULT
#define	RTL_LANPORT_MASK_4		RTL_LANPORT_MASK_4_DEFAULT
#else
#ifdef CONFIG_ETHWAN
#ifdef CONFIG_ETHWAN_MODE_SWITCH
#define RTL_LANPORT_MASK_1	((ethwan_mode==1&&ethwan_port==0)?0x00:RTL_LANPORT_MASK_1_DEFAULT)
#define RTL_LANPORT_MASK_2	((ethwan_mode==1&&ethwan_port==1)?0x00:RTL_LANPORT_MASK_2_DEFAULT)
#define RTL_LANPORT_MASK_3	((ethwan_mode==1&&ethwan_port==2)?0x00:RTL_LANPORT_MASK_3_DEFAULT)
#define RTL_LANPORT_MASK_4	((ethwan_mode==1&&ethwan_port==3)?0x00:RTL_LANPORT_MASK_4_DEFAULT)
#define RTL_LANPORT_MASK_5	((ethwan_mode==1&&ethwan_port==4)?0x00:RTL_LANPORT_MASK_5_DEFAULT)
#else
#define RTL_LANPORT_MASK_1		RTL_LANPORT_MASK_1_DEFAULT
#define RTL_LANPORT_MASK_2		RTL_LANPORT_MASK_2_DEFAULT
#define RTL_LANPORT_MASK_3		RTL_LANPORT_MASK_3_DEFAULT
#define	RTL_LANPORT_MASK_4		RTL_LANPORT_MASK_4_DEFAULT
#endif
#else
#define RTL_LANPORT_MASK_1		RTL_LANPORT_MASK_1_DEFAULT
#define RTL_LANPORT_MASK_2		RTL_LANPORT_MASK_2_DEFAULT
#define RTL_LANPORT_MASK_3		RTL_LANPORT_MASK_3_DEFAULT
#define RTL_LANPORT_MASK_4		RTL_LANPORT_MASK_4_DEFAULT
#endif
#endif
#elif defined(CONFIG_RTL8676S)
#define RTL_LANPORT_MASK_1		RTL_LANPORT_MASK_1_DEFAULT
#define RTL_LANPORT_MASK_2		RTL_LANPORT_MASK_2_DEFAULT
#define RTL_LANPORT_MASK_3		RTL_LANPORT_MASK_3_DEFAULT
#define RTL_LANPORT_MASK_4		RTL_LANPORT_MASK_4_DEFAULT
#else
#define RTL_LANPORT_MASK_1		RTL_LANPORT_MASK_1_DEFAULT
#define RTL_LANPORT_MASK_2		RTL_LANPORT_MASK_2_DEFAULT
#define RTL_LANPORT_MASK_3		RTL_LANPORT_MASK_3_DEFAULT
#define RTL_LANPORT_MASK_4		RTL_LANPORT_MASK_4_DEFAULT
#endif
/* if no hw napt , it means that switch acts as dump switch(default acl policy is permit), it needs extport8 as CPU port */
#if defined(CONFIG_RTL_XDSL_WIFI_HWACCELERATION)
#define RTL_EXTPORT_MASK	((0x1<<RTL_EXTPORT_P1)|(0x1<<RTL_EXTPORT_P2)|(0x1<<RTL_EXTPORT_P3))
#else
#define	RTL_EXTPORT_MASK	0
#endif
#ifdef CONFIG_RTL_HW_NAPT
#if defined(CONFIG_ETHWAN_MODE_SWITCH)
#define RTL_LANPORT_MASK			(RTL_LANPORT_MASK_1|RTL_LANPORT_MASK_2|RTL_LANPORT_MASK_3|RTL_LANPORT_MASK_4|RTL_LANPORT_MASK_5)
#define RTL_LANPORT_MASK_DEFAULT		(RTL_LANPORT_MASK_1_DEFAULT|RTL_LANPORT_MASK_2_DEFAULT|RTL_LANPORT_MASK_3_DEFAULT|RTL_LANPORT_MASK_4_DEFAULT|RTL_LANPORT_MASK_5_DEFAULT)
#else
#define RTL_LANPORT_MASK			(RTL_LANPORT_MASK_1|RTL_LANPORT_MASK_2|RTL_LANPORT_MASK_3|RTL_LANPORT_MASK_4)
#define RTL_LANPORT_MASK_DEFAULT		(RTL_LANPORT_MASK_1_DEFAULT|RTL_LANPORT_MASK_2_DEFAULT|RTL_LANPORT_MASK_3_DEFAULT|RTL_LANPORT_MASK_4_DEFAULT)
#endif
#else
#define RTL_LANPORT_MASK			(RTL_LANPORT_MASK_1|RTL_LANPORT_MASK_2|RTL_LANPORT_MASK_3|RTL_LANPORT_MASK_4|(1<<RTL_CPU_PORT))
#define RTL_LANPORT_MASK_DEFAULT		(RTL_LANPORT_MASK_1_DEFAULT|RTL_LANPORT_MASK_2_DEFAULT|RTL_LANPORT_MASK_3_DEFAULT|RTL_LANPORT_MASK_4_DEFAULT|(1<<RTL_CPU_PORT))
#endif	

#define IF_FEATURE_IS_BRIDGE	0x00000001
#define IF_FEATURE_IS_NAPT	0x00000002

#define 	IF_NONE 0
#define	IF_ETHER 1
#define	IF_PPPOE 2
#define	IF_PPTP 3
#define	IF_L2TP 4

#define RTL865X_ACL_FORCE					-50000
#ifdef CONFIG_RTL8196E_IPCHECKSUM_ERROR_PATCH
#define RTL865X_ACL_ICBUG_PATCH				-40000		/* trap the packets if rtl8196d hwacc leads to ip checksum error when enable l2 dscp remarking  */
#endif
#define RTL865X_ACL_IPV6_USED				-30000
#define RTL865X_ACL_QOS_USED0				-20001		/* for user add queue */
#ifdef CONFIG_REMOTE_ADSL_PHY
#define RTL865X_ACL_REMOTEPHY_CONTROL_TAP	-19000		/* for remote phy control packets */
#define RTL865X_ACL_REMOTEPHY_LOCAL_TRAP	-18000		/* for remote phy local in packets */
#endif
#define RTL865X_ACL_IPv4MUL				-10003		/* for multicast pkts whose dmac = 01:00:5e... */
#define RTL865X_ACL_USER_USED				-10002
#if defined(CONFIG_RTL8685SB)
#define RTL865X_ACL_PERMIT_L34				-10004		/* for  dmac = GA */
#else
#define RTL865X_ACL_PERMIT_L34				-10000		/* for  dmac = GA */
#endif
#define RTL865X_ACL_PREPROCESS_LOCALHOST  	0		/*  for pkts to localhost */
#define RTL865X_ACL_DEFAULT					10000

#if defined (CONFIG_RTL_IGMP_SNOOPING) && defined(CONFIG_RTL_HW_L2_ONLY)
#define RTL865X_ACL_IGMP_USED				-30001
#endif

#if 1 //def CONFIG_RTL_LAYERED_DRIVER_ACL
typedef union _rtl865x_AclRuleData_s
{
		/* MAC ACL rule */
		struct {
			ether_addr_t _dstMac, _dstMacMask;
			ether_addr_t _srcMac, _srcMacMask;
			uint16 _typeLen, _typeLenMask;//_typeLen means type pattern here.
		} MAC;
		
		/* IP Group ACL rule */
		struct
		{
			ipaddr_t _srcIpAddr, _srcIpAddrMask;
			ipaddr_t _dstIpAddr, _dstIpAddrMask;
			uint8 _tos, _tosMask;
			union
			{
				/* IP ACL rle */
				struct
				{
					uint8 _proto, _protoMask, _flagMask;// flag & flagMask only last 3-bit is meaning ful
					uint32 _FOP:1, _FOM:1, _httpFilter:1, _httpFilterM:1, _identSrcDstIp:1, _identSrcDstIpM:1;
					union 
					{
						uint8 _flag;
						struct 
						{
							uint8 pend1:5,
								 pend2:1,
								 _DF:1,	//don't fragment flag
								 _MF:1;	//more fragments flag
						} s;
					} un;							
				} ip; 
				
				/* ICMP ACL rule */
				struct 
				{
					uint8 _type, _typeMask, _code, _codeMask;
				} icmp; 
				
				/* IGMP ACL rule */
				struct
				{
					uint8 _type, _typeMask;
				} igmp; 
				
				/* TCP ACL rule */
				struct
				{
					uint8 _flagMask;
					uint16 _srcPortUpperBound, _srcPortLowerBound;
					uint16 _dstPortUpperBound, _dstPortLowerBound;
					union
					{
						uint8 _flag;
						struct
						{
							uint8 _pend:2,
								  _urg:1, //urgent bit
								  _ack:1, //ack bit
								  _psh:1, //push bit
								  _rst:1, //reset bit
								  _syn:1, //sync bit
								  _fin:1; //fin bit
						}s;
					}un;					
				}tcp;
				
				/* UDP ACL rule */
				struct 
				{
					uint16 _srcPortUpperBound, _srcPortLowerBound;
					uint16 _dstPortUpperBound, _dstPortLowerBound;										
				}udp; 
			}is;			
		}L3L4; 

		/* Source filter ACL rule */
		struct 
		{
			ether_addr_t _srcMac, _srcMacMask;
			uint16 _srcPort, _srcPortMask;
			uint16 _srcVlanIdx, _srcVlanIdxMask;
			ipaddr_t _srcIpAddr, _srcIpAddrMask;
			uint16 _srcPortUpperBound, _srcPortLowerBound;
			uint32 _ignoreL4:1, //L2 rule
				  	 _ignoreL3L4:1; //L3 rule
		} SRCFILTER;
		
		/* Destination filter ACL rule */
		struct 
		{
			ether_addr_t _dstMac, _dstMacMask;
			uint16 _vlanIdx, _vlanIdxMask;
			ipaddr_t _dstIpAddr, _dstIpAddrMask;
			uint16 _dstPortUpperBound, _dstPortLowerBound;
			uint32 _ignoreL4:1, //L3 rule
				   _ignoreL3L4:1; //L2 rule
		} DSTFILTER;


		/* 802.1p */
		struct {
			uint8	vlanTagPri;
		} VLANTAG;

/** 8198C IPV6 Entry0 and Entry1 **/
#if defined(CONFIG_RTL_8685S_HWNAT)

		struct {
			struct in6_addr	_srcIpV6Addr;
			struct in6_addr _srcIpV6AddrMask;
			struct in6_addr	_dstIpV6Addr;
			struct in6_addr _dstIpV6AddrMask;
			uint32 _ipv6FlowLabel;
			uint32 _ipv6FlowLabelM;
			uint8  _ipv6TrafficClass;
			uint8  _ipv6TrafficClassM;
			uint8  _ipv6NextHeader;
			uint8  _ipv6NextHeaderM;
			uint8  _ipv6HttpFilter;
			uint8  _ipv6HttpFilterM;
			uint8  _ipv6IdentSrcDstIp;
			uint8  _ipv6IdentSrcDstIpM;
		} V6ETY;
#endif



}rtl865x_AclRuleData_t;


typedef struct _rtl865x_AclRule_s
{
	/* The Data Field   */
	rtl865x_AclRuleData_t un_ty;
	
	uint32 ruleType_;	

	/* Other Fields */
	uint32	actionType_:4,
			pktOpApp_:3,
			priority_:3,
			direction_:2,
#if	defined(CONFIG_RTL_HW_QOS_SUPPORT)
			upDown_:1,//0: uplink acl rule for hw qos; 1: downlink acl rule for hw qos
#endif
			nexthopIdx_:5, /* Index of nexthop table (NOT L2 table) */	/* used as network interface index for 865xC qos system */
			ratelimtIdx_:4; /* Index of rate limit table */	/* used as outputQueue index for 865xC qos system */		

	
	uint32	netifIdx_:3, /*for redirect*/
			pppoeIdx_:3, /*for redirect*/
#if defined(CONFIG_RTL_8685S_HWNAT)
			L2Idx_:11, /* Index of 2KL2 table */
			ipfragApply:1,	//when fragment packet ICMP/IGMP/TCP/UDP/Src Filter/Dst Filter ACL rule , 0:sport dport always unmuch  1:sport dport always much
#else
			L2Idx_:10, /* Index of L2 table */
#endif

#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
			inv_flag:1;
	uint32 	aclIdx:8,	/* aisc entry idx */
			vid_:12,
			fid_:2;
#else /* CONFIG_RTL8685S */
			inv_flag:1, /*mainly for iptables-->acl rule, when iptables rule has invert netif flag, this acl rule is added to other netifs*/
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
			aclIdx:8,	/* aisc entry idx */
			vid_:12;
#else
			aclIdx:7;	/* aisc entry idx */
#endif
#endif /* CONFIG_RTL8685S */
	
/* 8198C ACL field */
#if defined(CONFIG_RTL_8685S_HWNAT) || defined(CONFIG_RTL8685SB)
	uint32	ipv6ETY0_:1,
			comb:1,
			ipv6IPtunnel_:1;
#endif

	
	struct list_head AclRuleList;	
	//struct _rtl865x_AclRule_s *pre,*next;
	
	#ifdef DBG_ACL
	int __dbg_touch__; /* internal use */
	#endif
	
}rtl865x_AclRule_t;


/* MAC ACL rule Definition */
#define dstMac_				MAC._dstMac
#define dstMacMask_			MAC._dstMacMask
#define srcMac_				MAC._srcMac
#define srcMacMask_			MAC._srcMacMask
#define typeLen_				MAC._typeLen
#define typeLenMask_			MAC._typeLenMask

/* Common IP ACL Rule Definition */
#define srcIpAddr_			L3L4._srcIpAddr
#define srcIpAddrMask_		L3L4._srcIpAddrMask
#define srcIpAddrUB_			L3L4._srcIpAddr
#define srcIpAddrLB_			L3L4._srcIpAddrMask
#define dstIpAddr_			L3L4._dstIpAddr
#define dstIpAddrMask_		L3L4._dstIpAddrMask
#define dstIpAddrUB_			L3L4._dstIpAddr
#define dstIpAddrLB_			L3L4._dstIpAddrMask
#define tos_					L3L4._tos
#define tosMask_				L3L4._tosMask
/* IP Rrange */
/*Hyking:Asic use Addr to srore Upper address
	and use Mask to store Lower address
*/
#define srcIpAddrStart_		L3L4._srcIpAddrMask
#define srcIpAddrEnd_		L3L4._srcIpAddr
#define dstIpAddrStart_		L3L4._dstIpAddrMask
#define dstIpAddrEnd_		L3L4._dstIpAddr

/* IP ACL Rule Definition */
#define ipProto_				L3L4.is.ip._proto
#define ipProtoMask_			L3L4.is.ip._protoMask
#define ipFlagMask_			L3L4.is.ip._flagMask
#define ipFOP_      			L3L4.is.ip._FOP
#define ipFOM_      			L3L4.is.ip._FOM
#define ipHttpFilter_      	L3L4.is.ip._httpFilter
#define ipHttpFilterM_		L3L4.is.ip._httpFilterM
#define ipIdentSrcDstIp_   	L3L4.is.ip._identSrcDstIp
#define ipIdentSrcDstIpM_	L3L4.is.ip._identSrcDstIpM
#define ipFlag_				L3L4.is.ip.un._flag
#define ipDF_				L3L4.is.ip.un.s._DF
#define ipMF_				L3L4.is.ip.un.s._MF

/* ICMP ACL Rule Definition */
#define icmpType_			L3L4.is.icmp._type
#define icmpTypeMask_		L3L4.is.icmp._typeMask	
#define icmpCode_			L3L4.is.icmp._code
#define icmpCodeMask_		L3L4.is.icmp._codeMask

/* IGMP ACL Rule Definition */
#define igmpType_			L3L4.is.igmp._type
#define igmpTypeMask_		L3L4.is.igmp._typeMask

/* TCP ACL Rule Definition */
#define tcpSrcPortUB_		L3L4.is.tcp._srcPortUpperBound
#define tcpSrcPortLB_		L3L4.is.tcp._srcPortLowerBound
#define tcpDstPortUB_		L3L4.is.tcp._dstPortUpperBound
#define tcpDstPortLB_		L3L4.is.tcp._dstPortLowerBound
#define tcpFlagMask_			L3L4.is.tcp._flagMask
#define tcpFlag_				L3L4.is.tcp.un._flag
#define tcpURG_				L3L4.is.tcp.un.s._urg
#define tcpACK_				L3L4.is.tcp.un.s._ack
#define tcpPSH_				L3L4.is.tcp.un.s._psh
#define tcpRST_				L3L4.is.tcp.un.s._rst
#define tcpSYN_				L3L4.is.tcp.un.s._syn
#define tcpFIN_				L3L4.is.tcp.un.s._fin

/* UDP ACL Rule Definition */
#define udpSrcPortUB_		L3L4.is.udp._srcPortUpperBound
#define udpSrcPortLB_		L3L4.is.udp._srcPortLowerBound
#define udpDstPortUB_		L3L4.is.udp._dstPortUpperBound
#define udpDstPortLB_		L3L4.is.udp._dstPortLowerBound

/* Source Filter ACL Rule Definition */
#define srcFilterMac_			SRCFILTER._srcMac
#define srcFilterMacMask_		SRCFILTER._srcMacMask
#define srcFilterPort_			SRCFILTER._srcPort
#define srcFilterPortMask_		SRCFILTER._srcPortMask
#define srcFilterVlanIdx_		SRCFILTER._srcVlanIdx
#define srcFilterVlanId_			SRCFILTER._srcVlanIdx
#define srcFilterVlanIdxMask_	SRCFILTER._srcVlanIdxMask
#define srcFilterVlanIdMask_		SRCFILTER._srcVlanIdxMask
#define srcFilterIpAddr_			SRCFILTER._srcIpAddr
#define srcFilterIpAddrMask_		SRCFILTER._srcIpAddrMask
#define srcFilterIpAddrUB_		SRCFILTER._srcIpAddr
#define srcFilterIpAddrLB_		SRCFILTER._srcIpAddrMask
#define srcFilterPortUpperBound_	SRCFILTER._srcPortUpperBound
#define srcFilterPortLowerBound_	SRCFILTER._srcPortLowerBound
#define srcFilterIgnoreL3L4_		SRCFILTER._ignoreL3L4
#define srcFilterIgnoreL4_		SRCFILTER._ignoreL4

/* Destination Filter ACL Rule Definition */
#define dstFilterMac_			DSTFILTER._dstMac
#define dstFilterMacMask_		DSTFILTER._dstMacMask
#define dstFilterVlanIdx_		DSTFILTER._vlanIdx
#define dstFilterVlanIdxMask_	DSTFILTER._vlanIdxMask
#define dstFilterVlanId_			DSTFILTER._vlanIdx
#define dstFilterVlanIdMask_		DSTFILTER._vlanIdxMask
#define dstFilterIpAddr_			DSTFILTER._dstIpAddr
#define dstFilterIpAddrMask_		DSTFILTER._dstIpAddrMask
#define dstFilterPortUpperBound_	DSTFILTER._dstPortUpperBound
#define dstFilterIpAddrUB_		DSTFILTER._dstIpAddr
#define dstFilterIpAddrLB_		DSTFILTER._dstIpAddrMask
#define dstFilterPortLowerBound_	DSTFILTER._dstPortLowerBound
#define dstFilterIgnoreL3L4_		DSTFILTER._ignoreL3L4
#define dstFilterIgnoreL4_		DSTFILTER._ignoreL4

#ifdef CONFIG_RTL_8685S_HWNAT
/* 8198C IPV6 Entry0 ACL Rule Definition */
#define srcIpV6Addr_			V6ETY._srcIpV6Addr
#define srcIpV6AddrMask_		V6ETY._srcIpV6AddrMask
#define ipv6FlowLabel_			V6ETY._ipv6FlowLabel
#define ipv6FlowLabelM_			V6ETY._ipv6FlowLabelM

/* 8198C IPV6 Entry1 ACL Rule Definition */
#define dstIpV6Addr_			V6ETY._dstIpV6Addr
#define dstIpV6AddrMask_		V6ETY._dstIpV6AddrMask
#define ipv6TrafficClass_		V6ETY._ipv6TrafficClass
#define ipv6TrafficClassM_		V6ETY._ipv6TrafficClassM
#define ipv6NextHeader_			V6ETY._ipv6NextHeader
#define ipv6NextHeaderM_		V6ETY._ipv6NextHeaderM
#define ipv6HttpFilter_			V6ETY._ipv6HttpFilter
#define ipv6HttpFilterM_		V6ETY._ipv6HttpFilterM
#define ipv6IdentSrcDstIp_		V6ETY._ipv6IdentSrcDstIp
#define ipv6IdentSrcDstIpM_		V6ETY._ipv6IdentSrcDstIpM
#endif /* CONFIG_RTL_8685S_HWNAT */

/* 802.1p */
#define vlanTagPri_			VLANTAG.vlanTagPri

#endif //CONFIG_RTL_LAYERED_DRIVER_ACL

/* ACL Rule Action type Definition */
#define RTL865X_ACL_PERMIT				0x00
#define RTL865X_ACL_REDIRECT_ETHER	0x01
#define RTL865X_ACL_DROP				0x02
#define RTL865X_ACL_TOCPU				0x03
#define RTL865X_ACL_LEGACY_DROP		0x04
#define RTL865X_ACL_DROPCPU_LOG		0x05
#define RTL865X_ACL_MIRROR				0x06
#define RTL865X_ACL_REDIRECT_PPPOE	0x07
#define RTL865X_ACL_DEFAULT_REDIRECT			0x08
#define RTL865X_ACL_MIRROR_KEEP_MATCH		0x09
#define RTL865X_ACL_DROP_RATE_EXCEED_PPS		0x0a
#define RTL865X_ACL_LOG_RATE_EXCEED_PPS		0x0b
#define RTL865X_ACL_DROP_RATE_EXCEED_BPS		0x0c
#define RTL865X_ACL_LOG_RATE_EXCEED_BPS		0x0d
#define RTL865X_ACL_PRIORITY					0x0e
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
#define RTL865X_ACL_VID					0x0f
#endif

/* ACL Rule type Definition */
#define RTL865X_ACL_MAC					0x00		// 0,0000
#define RTL865X_ACL_DSTFILTER_IPRANGE 	0x01		// 0,0001
#define RTL865X_ACL_IP					0x02		// 0,0010
#define RTL865X_ACL_ICMP				0x04		// 0,0100
#define RTL865X_ACL_IGMP				0x05		// 0,0101
#define RTL865X_ACL_TCP					0x06		// 0,0110
#define RTL865X_ACL_UDP					0x07		// 0,0111
#define RTL865X_ACL_SRCFILTER			0x08		// 0,1000
#define RTL865X_ACL_DSTFILTER			0x09		// 0,1001
#define RTL865X_ACL_IP_RANGE			0x0A		// 0,1010
#define RTL865X_ACL_SRCFILTER_IPRANGE	0x0B		// 0,1011
#define RTL865X_ACL_ICMP_IPRANGE		0x0C		// 0,1100
#define RTL865X_ACL_IGMP_IPRANGE 		0x0D		// 0,1101
#define RTL865X_ACL_TCP_IPRANGE			0x0E		// 0,1110
#define RTL865X_ACL_UDP_IPRANGE			0x0F		// 0,1111
#define RTL865X_ACL_DSTINTF_1PREMARK	0x10 
#ifdef CONFIG_RTL_8685S_HWNAT
#define RTL865X_ACL_IPV6				0x12		// 1,0010
#define RTL865X_ACL_IPV6_RANGE			0x1A		// 1,1010
#endif /* CONFIG_RTL_8685S_HWNAT */
#define RTL865X_ACL_802D1P				0x1f 		// 1,0000   /*	dummy acl type for qos	*/






/* For PktOpApp */
#define RTL865X_ACL_ONLY_L2				1 /* Only for L2 switch */
#define RTL865X_ACL_ONLY_L3				2 /* Only for L3 routing (including IP multicast) */
#define RTL865X_ACL_L2_AND_L3			3 /* Only for L2 switch and L3 routing (including IP multicast) */
#define RTL865X_ACL_ONLY_L4				4 /* Only for L4 translation packets */
#define RTL865X_ACL_L3_AND_L4			6 /* Only for L3 routing and L4 translation packets (including IP multicast) */
#define RTL865X_ACL_ALL_LAYER			7 /* No operation. Don't apply this rule. */

#if defined(CONFIG_TRAP_PTM_TCP_US_TRAFFIC)
#define RTL865X_EGRESS_ACL_RESERVED_NUMBER	4
#define RTL865X_ACLTBL_EGRESS_DEFAULT	 	255
#define RTL865X_ACLTBL_EGRESS_PTM_TCPUS	 	RTL865X_ACLTBL_EGRESS_DEFAULT-3
#else
#define RTL865X_EGRESS_ACL_RESERVED_NUMBER	0
#endif

#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
#define RTL865X_ACL_MAX_NUMBER		253-RTL865X_EGRESS_ACL_RESERVED_NUMBER
#else
#define RTL865X_ACL_MAX_NUMBER		125-RTL865X_EGRESS_ACL_RESERVED_NUMBER
#endif
//#define RTL865X_ACL_MAX_NUMBER		64
#define RTL865X_ACL_RESERVED_NUMBER	3

#define RTL865X_ACLTBL_ALL_TO_CPU	RTL865X_ACL_MAX_NUMBER+2  // This rule is always "To CPU"
#define RTL865X_ACLTBL_DROP_ALL		RTL865X_ACL_MAX_NUMBER+1 //This rule is always "Drop"
#define RTL865X_ACLTBL_PERMIT_ALL	RTL865X_ACL_MAX_NUMBER     // This rule is always "Permit"

#define MAX_IFNAMESIZE 16
#define RTL865XC_NETIFTBL_SIZE			8

#define NETIF_NUMBER 		RTL865XC_NETIFTBL_SIZE
#define NETIF_SW_NUMBER		16

/*invert flag*/
#define RTL865X_INVERT_IN_NETIF	0x01
#define RTL865X_INVERT_OUT_NETIF	0x02

/*ingress or egress flag*/
#define RTL865X_ACL_INGRESS	0 /*ingress acl*/
#define RTL865X_ACL_EGRESS		1 /*egress acl*/


#define RTL_DEV_NAME_NUM(name,num)	name#num


#define RTL_BR_NAME ALIASNAME_BR0
#define RTL_WLAN_NAME ALIASNAME_WLAN

//flowing name in driver DO NOT duplicate
#if defined(CONFIG_BRIDGE)
#define RTL_DRV_LAN_NETIF_NAME ALIASNAME_BR0
#define RTL_DRV_LAN_NETIF_NAME_BR ALIASNAME_BR
#else
#define RTL_DRV_LAN_NETIF_NAME ALIASNAME_ETH0
#endif

#ifdef CONFIG_ETHWAN
#ifndef CONFIG_RTL_MULTI_ETH_WAN
#define RTL_DRV_ETHWAN0_NETIF_NAME ALIASNAME_NAS0
#else
#define RTL_DRV_ETHWAN0_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,0)//"nas0_0"
#endif
#else
#define RTL_DRV_ETHWAN0_NETIF_NAME ALIASNAME_ETH1
#endif

#ifdef CONFIG_PTMWAN
#ifndef CONFIG_RTL_MULTI_ETH_WAN
#define RTL_DRV_PTMWAN0_NETIF_NAME ALIASNAME_PTM0
#else
#define RTL_DRV_PTMWAN0_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,0)//"ptm0_0"
#endif
#endif

#define RTL_DEV_NAME_EXTEND(MasterName,SlaveName)	MasterName#SlaveName

#ifdef CONFIG_PTMWAN
#define RTL_DRV_PTMWAN0_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN0_NETIF_NAME,_B)
#endif

#ifdef CONFIG_ETHWAN
#define RTL_DRV_ETHWAN0_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN0_NETIF_NAME,_B)
#endif


//#define RTL_DRV_WAN1_NETIF_NAME "eth2"
#ifndef CONFIG_RTL_MULTI_ETH_WAN
#define RTL_DRV_PPP_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,0)//"ppp0"
//#define RTL_DRV_PPP_NETIF_NAME CONFIG_ALIASNAME_PPP

#else
#define RTL_DRV_ETHWAN1_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,1)//"nas0_1"
#define RTL_DRV_ETHWAN2_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,2)//"nas0_2"
#define RTL_DRV_ETHWAN3_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,3)//"nas0_3"
#define RTL_DRV_ETHWAN4_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,4)//"nas0_4"
#define RTL_DRV_ETHWAN5_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,5)//"nas0_5"
#define RTL_DRV_ETHWAN6_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWNAS,6)//"nas0_6"

#define RTL_DRV_PTMWAN1_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,1)//"ptm0_1"
#define RTL_DRV_PTMWAN2_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,2)//"ptm0_2"
#define RTL_DRV_PTMWAN3_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,3)//"ptm0_3"
#define RTL_DRV_PTMWAN4_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,4)//"ptm0_4"
#define RTL_DRV_PTMWAN5_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,5)//"ptm0_5"
#define RTL_DRV_PTMWAN6_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_MWPTM,6)//"ptm0_6"

#define RTL_DRV_ETHWAN1_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN1_NETIF_NAME,_B)
#define RTL_DRV_ETHWAN2_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN2_NETIF_NAME,_B)
#define RTL_DRV_ETHWAN3_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN3_NETIF_NAME,_B)
#define RTL_DRV_ETHWAN4_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN4_NETIF_NAME,_B)
#define RTL_DRV_ETHWAN5_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN5_NETIF_NAME,_B)
#define RTL_DRV_ETHWAN6_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_ETHWAN6_NETIF_NAME,_B)

#define RTL_DRV_PTMWAN1_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN1_NETIF_NAME,_B)
#define RTL_DRV_PTMWAN2_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN2_NETIF_NAME,_B)
#define RTL_DRV_PTMWAN3_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN3_NETIF_NAME,_B)
#define RTL_DRV_PTMWAN4_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN4_NETIF_NAME,_B)
#define RTL_DRV_PTMWAN5_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN5_NETIF_NAME,_B)
#define RTL_DRV_PTMWAN6_NETIF_NAME_EXTEND RTL_DEV_NAME_EXTEND(RTL_DRV_PTMWAN6_NETIF_NAME,_B)

#define RTL_DRV_PPP0_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,0)//"ppp0"
#define RTL_DRV_PPP1_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,1)//"ppp1"
#define RTL_DRV_PPP2_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,2)//"ppp2"
#define RTL_DRV_PPP3_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,3)//"ppp3"
#define RTL_DRV_PPP4_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,4)//"ppp4"
#define RTL_DRV_PPP5_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,5)//"ppp5"
#define RTL_DRV_PPP6_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_PPP,6)//"ppp6"

#endif

#if 0
#define RTL_DRV_LAN_P0_NETIF_NAME RTL_DRV_LAN_NETIF_NAME
#define RTL_DRV_LAN_P1_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_ETH,2)//"eth2"
#define RTL_DRV_LAN_P2_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_ETH,3)// "eth3"
#define RTL_DRV_LAN_P3_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_ETH,4)// "eth4"
#define RTL_DRV_LAN_P4_NETIF_NAME RTL_DRV_WAN0_NETIF_NAME
#define RTL_DRV_LAN_P5_NETIF_NAME RTL_DEV_NAME_NUM(ALIASNAME_ETH,5)// "eth5"
#endif



typedef struct rtl865x_netif_s
{
	uint16 	vid; /*netif->vid*///QL: change vid to vid index.
	uint16 	mtu; /*netif's MTU*/	
	uint32 	if_type:5; /*interface type, 0:ether,1:pppoe....*/			
	ether_addr_t macAddr;
	uint32	is_wan:1, /*wan interface?*/
			dmz:1,	/*DMZ/routing lan*/
			if_feature:8, /* Feature for MAC-Based mode */
			is_slave:1; /*is slave interface?*/
	uint8	name[MAX_IFNAMESIZE];	
	uint16	enableRoute;
	uint16	enablev6Route;
	uint16	v6mtu;
#if defined (CONFIG_RTL_LOCAL_PUBLIC)
	uint16	forMacBasedMCast;
#endif		
}rtl865x_netif_t;

/*internal...*/
int32 _rtl865x_getAclFromAsic(int32 index, rtl865x_AclRule_t *rule);
int32 _rtl865x_setAclToAsic(int32 startIdx, rtl865x_AclRule_t *rule);

int32 rtl865x_init_acl(void);
int32 rtl865x_reinit_acl(void);
int32 rtl865x_add_acl(rtl865x_AclRule_t *rule, char *netifName,int32 priority
								,int must_add_tail,int allow_change_layout);
int32 rtl865x_del_acl(rtl865x_AclRule_t *rule, char *netifName,int32 priority);
int32 rtl865x_regist_aclChain(char *netifName, int32 priority, uint32 minumun_reserved_acl_num);
int32 rtl865x_aclChain_change_minumun_reserved(char *netifName, int32 priority, uint32 new_minumun_reserved);
int32 rtl865x_unRegist_aclChain(char *netifName, int32 priority);
int32 rtl865x_flush_allAcl_fromChain(char *netifName, int32 priority);
int32 rtl865x_show_allAclChains(void);

int32 rtl865x_setNetifMtu(rtl865x_netif_t *netif);
int32 rtl865x_setNetifMac(rtl865x_netif_t *netif);


int32 rtl865x_addNetif(rtl865x_netif_t *netif);
int32 rtl865x_delNetif(char *ifName);
int32 rtl865x_initNetifTable(void);
int32 rtl865x_reinitNetifTable(void);

#ifdef CONFIG_RTL_PPPOE_HWACC
int32 rtl865x_attachMasterNetif(char *slave, char *master);
int32 rtl865x_detachMasterNetif(char *slave);
#endif

int32 rtl865x_setPortToNetif(char *name,uint32 port);
int32 rtl865x_netifExist(char *ifName);
int32 rtl865x_netif_is_wan(char *ifName);
int32 rtl865x_netif_is_master(char *ifName);
void rtl865x_getMasterNetifByVid(int vid, char* netif_name);


#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
int32 rtl865x_getNetifVid(char *name, uint32 *vid);
int32 rtl865x_getNetifType(char *name,uint32 *type);
uint32 rtl865x_getExternalPortMask(void);
#endif

#ifdef CONFIG_RTL_LAYERED_DRIVER_ACL
void rtl865x_showACL(rtl865x_AclRule_t *rule);
void rtl865x_showACL_DataField(rtl865x_AclRuleData_t *ruleData,int rule_type,int ipv6Entry0);
int8 rtl865x_sameAclRuleDataField(
	rtl865x_AclRuleData_t *rule1_data, rtl865x_AclRuleData_t *rule2_data, int rule1_datatype, int rule2_datatype);
#endif
#if  defined (CONFIG_RTL_LOCAL_PUBLIC)
//int32 rtl865x_getNetifFid(char *name,  uint16 *fid);
int32 rtl865x_addVirtualNetif(rtl865x_netif_t *netif);
int32 rtl865x_delVirtualNetif(char *ifName);
#endif

#endif


#if defined(CONFIG_ETHWAN_MODE_SWITCH)
extern int ethwan_mode;
extern int ethwan_port;
#endif

#if defined(CONFIG_RTL_MULTI_WAN_SHARE_ACL)
int32 rtl865x_aclSyncNetifPermit(char *netifName);
#endif
