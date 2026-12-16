/*
* Copyright c                  Realtek Semiconductor Corporation, 2008  
* All rights reserved.
* 
* Program : route table driver
* Abstract : 
* Author : hyking (hyking_liu@realsil.com.cn)  
*/
/*      @doc RTL_LAYEREDDRV_API

        @module rtl865x_route.c - RTL865x Home gateway controller Layered driver API documentation       |
        This document explains the API interface of the table driver module. Functions with rtl865x prefix
        are external functions.
        @normal Hyking Liu (Hyking_liu@realsil.com.cn) <date>

        Copyright <cp>2008 Realtek<tm> Semiconductor Cooperation, All Rights Reserved.

        @head3 List of Symbols |
        Here is a list of all functions and variables in this module.
        
        @index | RTL_LAYEREDDRV_API
*/
#include <net/rtl/rtl_types.h>
#include <net/rtl/rtl_glue.h>
#include <linux/netdevice.h>
#include <net/addrconf.h>
#include <net/ip6_route.h>
//#include <net/rtl/rtl865x_ppp.h>
#include <net/rtl/rtl865x_netif.h>
#include "common/rtl_errno.h"
//#include "rtl_utils.h"
#include "common/rtl865x_netif_local.h"
#include "rtl865x_ppp_local.h"
#include "rtl865x_route.h"
#include "rtl865x_ip.h"
#include "rtl865x_nexthop.h"
#include "rtl865x_arp.h"

#define Stop_keeping_defalut_route
#define DBG_8676Route
#ifdef DBG_8676Route
#define DBG_8676Route_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_ROUTE,"[ROUTE]",37,94,comment,##arg)
#define DBG_8198Cv6Route_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_ROUTE,"[V6ROUTE]",37,95,comment,##arg)
#else
#define DBG_8676Route_PRK(format, args...)
#endif
//#include "common/rtl_glue.h"
#include "common/rtl865x_eventMgr.h" /*call back function....*/
#include "common/rtl865x_vlan.h"
#ifdef CONFIG_RTL_LAYERED_ASIC_DRIVER
#include "AsicDriver/rtl865x_asicCom.h"
#include "AsicDriver/rtl865x_asicL2.h"
#include "AsicDriver/rtl865x_asicL3.h"
#else
#include "AsicDriver/rtl865xC_tblAsicDrv.h"
#endif
#include "l2Driver/rtl865x_fdb.h"
#include "AsicDriver/rtl865xc_asicregs.h"

static rtl865x_route_t *rtl865x_route_freeHead;
static rtl865x_route_t *rtl865x_route_inusedHead;
#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
#include <net/ipv6.h>
static rtl8198C_v6route_t *rtl8198C_v6route_freeHead;
static rtl8198C_v6route_t *rtl8198C_v6route_inusedHead;
#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
static rtl_xdsl_dslite_t *rtl_xdsl_dslite_freeHead;
static rtl_xdsl_dslite_t *rtl_xdsl_dslite_inusedHead;
#endif
#endif
static RTL_DECLARE_MUTEX(route_sem);
DEFINE_SPINLOCK(route_spinlock);
DEFINE_SPINLOCK(routev6_spinlock);
#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
DEFINE_SPINLOCK(dslite_spinlock);
#endif

#if 0
void _rtl865x_route_print(void)
{
	int32 i;
	rtl865x_route_t *rt = NULL;
	rt = rtl865x_route_inusedHead;

	printk("=============inused list:\n");
	while(rt)
	{		
		printk("asicIdx(%d),ip(0x%x),mask(0x%x),nextHop(0x%x),process(0x%x),dst(%s) valid(%d)\n",rt->asicIdx, rt->ipAddr,rt->ipMask,rt->nextHop,rt->process,rt->dstNetif->name,rt->valid);
		rt = rt->next;
	}

	i = 0;
	rt = rtl865x_route_freeHead;
	while(rt)
	{
		i++;
		rt = rt->next;
	}
	
	printk("=======free list count(%d)\n",i);
}
#endif


static rtl865x_route_t* _rtl865x_getDefaultRoute(void)
{
	rtl865x_route_t *rt = NULL;	
	rt = rtl865x_route_inusedHead;

	while(rt)
	{
		if((rt->valid==1)&&(rt->asicIdx == RT_ASIC_ENTRY_NUM -1))
			return rt;
		rt = rt->next;
	}

	return NULL;
}

static rtl865x_route_t* _rtl865x_getRouteEntry(ipaddr_t ipAddr, ipaddr_t ipMask)
{
	rtl865x_route_t *rt = NULL;	
	rt = rtl865x_route_inusedHead;

	while(rt)
	{
		if((rt->valid==1)&&((rt->ipAddr&rt->ipMask)==(ipAddr&ipMask))&&(rt->ipMask==ipMask))
			return rt;
		rt = rt->next;
	}	
	return NULL;
}


static int32 _rtl865x_synRouteToAsic(rtl865x_route_t *rt_t)
{
	int32 ret = FAILED;
	rtl865x_tblAsicDrv_routingParam_t asic_t;
	rtl865x_tblAsicDrv_l2Param_t asic_l2;
	rtl865x_netif_local_t *dstNetif = NULL;
	uint32 columIdx,fid;
	int32 pppIdx = 0;

	if(!rt_t->needInAsic)
		return SUCCESS;
		
#if 0
//#ifdef CONFIG_RTL_MULTI_ETH_WAN
	extern int enable_port_mapping;

	if (enable_port_mapping && !rt_t->is_internal)
		return SUCCESS;
#endif

	bzero(&asic_t, sizeof(rtl865x_tblAsicDrv_routingParam_t));

	if(rt_t == NULL)
	{
		printk("%s(%d):NULL!!!!!!!!!!!!!!!!\n",__FUNCTION__,__LINE__);
	}
	/*common information*/
	asic_t.ipAddr	= rt_t->ipAddr;
	asic_t.ipMask	= rt_t->ipMask;
	asic_t.ipAddr = rt_t->ipAddr;
	asic_t.ipMask = rt_t->ipMask;
	
	dstNetif = _rtl865x_getNetifByName(rt_t->dstNetif);
	if(dstNetif==NULL)
		return FAILED;
	
	asic_t.vidx = dstNetif->asicIdx;
	#if defined(CONFIG_RTL_HARDWARE_NAT_POLICY_ROUTING)
	asic_t.internal = dstNetif->is_wan? 0 : 1;
	#else
	if(dstNetif->if_feature&IF_FEATURE_IS_NAPT)
		asic_t.internal = 0;
	else
		asic_t.internal = 1;
	#endif
	asic_t.DMZFlag = dstNetif->dmz? 1 : 0;
	asic_t.process = rt_t->process;
	
	switch (rt_t->process)
	{
	case RT_PPPOE:
		ret = rtl865x_getPppIdx(rt_t->un.pppoe.pppInfo, &pppIdx);
		
		asic_t.pppoeIdx = pppIdx;
		/*
		*if process==RT_PPPOE, the mac address of pppoe server is add in pppoe module,
		*so, we read the FDB information directly....
		*/
		ret = rtl865x_getVlanFilterDatabaseId(dstNetif->vid,&fid);		
		ret = rtl865x_Lookup_fdb_entry(fid, (ether_addr_t *)rt_t->un.pppoe.macInfo, FDB_DYNAMIC|FDB_STATIC, &columIdx,&asic_l2);

		if(ret != SUCCESS)
			printk("can't get l2 entry by mac.....\n");
		
		/*FIXME_hyking: update mac/fdb table reference count*/
		asic_t.nextHopRow = rtl8651_filterDbIndex( rt_t->un.pppoe.macInfo,fid);
		asic_t.nextHopColumn = columIdx;
		break;

	case RT_L2:
		/*
		* NOTE:this type not used now...
		* if we want to use it, please add FDB entry to sure this L2 entry in both software FDB table and Asic L2 table.
		*/
		ret = rtl865x_getVlanFilterDatabaseId(dstNetif->vid,&fid);		
		ret = rtl865x_Lookup_fdb_entry(fid, (ether_addr_t *)rt_t->un.direct.macInfo, FDB_STATIC, &columIdx,&asic_l2);
		if(ret != SUCCESS)
			printk("can't get l2 entry by mac.....\n");

		/*FIXME_hyking: update mac/fdb table reference count*/
		asic_t.nextHopRow = rtl8651_filterDbIndex(rt_t->un.direct.macInfo,fid);
		asic_t.nextHopColumn = columIdx;

		break;

	case RT_ARP:
		/*FIXME_hyking: update arp table reference count??*/
		asic_t.arpStart	= rt_t->un.arp.arpsta;
		asic_t.arpEnd	= rt_t->un.arp.arpend;	
		asic_t.arpIpIdx	= rt_t->un.arp.arpIpIdx;		
		break;
		
	case RT_CPU:
	case RT_DROP:
		/*do nothing*/
		break;
		
	case RT_NEXTHOP:
 		asic_t.nhStart		 = rt_t->un.nxthop.nxtHopSta;
		asic_t.nhNum	 	 = rt_t->un.nxthop.nxtHopEnd - rt_t->un.nxthop.nxtHopSta + 1;
		asic_t.nhNxt	 	 = asic_t.nhStart;
		asic_t.ipDomain		 = rt_t->un.nxthop.ipDomain;
		asic_t.nhAlgo	 	 = rt_t->un.nxthop.nhalog;	

		break;
		
	default:
		printk("Process_Type(%d) is not support!\n",rt_t->process);
	}

	if(rt_t->asicIdx > RT_ASIC_ENTRY_NUM-1)
	{
		printk("BUG!! %s(%d)....", __FUNCTION__,__LINE__);
		return FAILED;
	}
	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	DBG_8676Route_PRK("Add routing dslite valid(%d) index(%d) @ %s %d\n",asic_t.DSLiteEgress,asic_t.DSLiteIdx,__func__,__LINE__);
	asic_t.DSLiteEgress	= rt_t->dslite_valid;
	asic_t.DSLiteIdx	= rt_t->dslite_index;
	#endif
	
	ret = rtl8651_setAsicRouting(rt_t->asicIdx, &asic_t);

	return ret;
	
}

static int32 _rtl865x_updateDefaultRoute(rtl865x_route_t *rt, int32 action)
{
	int32 i;
	rtl865x_route_t *entry;
	int32 retval = FAILED;

	rtl865x_netif_local_t *netif = NULL;
	netif = _rtl865x_getSWNetifByName(rt->dstNetif);
	if(netif == NULL)
	{
		DBG_8676Route_PRK("Leave %s with RTL_EINVALIDINPUT\n",__func__);
		return RTL_EINVALIDINPUT;
	}

	DBG_8676Route_PRK("Enter %s (action:%s)\n",__FUNCTION__,(action==RT_DEFAULT_RT_NEXTHOP_CPU)?"ToCPU":"Normal");
	entry = rt;
	if(entry == NULL)
	{
		DBG_8676Route_PRK("Leave %s (RTL_EINVALIDINPUT)\n",__FUNCTION__);
		return RTL_EINVALIDINPUT;
	}
	DBG_8676Route_PRK("(%s)---------------------rt------------------------\n",__func__);
	DBG_8676Route_PRK("process:");
	switch(rt->process)
		{
			case RT_NEXTHOP:
				DBG_8676Route_PRK("RT_NEXTHOP  ");
				break;
			case RT_PPPOE:
				DBG_8676Route_PRK("RT_PPPOE  ");
				break;
			default:
				DBG_8676Route_PRK("%d  ",rt->process);
		}
	DBG_8676Route_PRK("idx:%d   dstNetif:%s (type:",rt->asicIdx,rt->dstNetif);
	switch(netif->if_type)
		{
			case IF_ETHER:
				DBG_8676Route_PRK("IF_ETHER ) ");
				break;
			case IF_PPPOE:
				DBG_8676Route_PRK("IF_PPPOE ) ");
				break;
			default:
				DBG_8676Route_PRK("%d) ",netif->if_type);
				break;
		}
	DBG_8676Route_PRK("\n");
	DBG_8676Route_PRK("-----------------------------------------------\n");
	
	/*delete nexthop which is add by default route*/
	if(rt->process == RT_NEXTHOP)
		for ( i = entry->un.nxthop.nxtHopSta; i <= entry->un.nxthop.nxtHopEnd && entry->un.nxthop.nxtHopEnd != 0; i++)
		{
			retval = rtl865x_delNxtHop(NEXTHOP_L3, i);
		}

	entry->un.nxthop.nxtHopSta = 0;
	entry->un.nxthop.nxtHopEnd = 0;
	switch(action)
	{
		case RT_DEFAULT_RT_NEXTHOP_CPU:
			retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)entry, entry->dstNetif, 0,entry->srcIp);
			break;

		case RT_DEFAULT_RT_NEXTHOP_NORMAL:
			{
				rt->process = RT_NEXTHOP;	
				switch(netif->if_type)
				{
					case IF_ETHER:
						retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, rt->dstNetif, rt->nextHop,entry->srcIp);
						break;
					case IF_PPPOE:
						{
							rtl865x_ppp_t *pppoe;
							
							pppoe = rtl865x_getPppByNetifName(rt->dstNetif);

							if(pppoe != NULL)
							{
								/*got pppoe session*/
								retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, rt->dstNetif, pppoe->sessionId,entry->srcIp);
							}
							else
								/*nexthop's action is to CPU*/
								retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, rt->dstNetif, 0,entry->srcIp);
						}
						break;
				}
			}
			break;
	}
	retval = _rtl865x_synRouteToAsic(entry);

	DBG_8676Route_PRK("Leave %s (with retval=%d)\n",__FUNCTION__,retval);
	return retval;
}

static int32 _rtl865x_arrangeRoute(rtl865x_route_t *start_rt, int32 start_idx)
{
	int32 count;
	rtl865x_route_t *rt = NULL;



	DBG_8676Route_PRK("Enter %s (start_idx=%d in 0412 asic l3 table)\n",__FUNCTION__,start_idx);

	rt = start_rt;
	count = 0;
	while(rt)
	{	
	//printk("[%d] count: %d  \n",__LINE__,count);
		if(rt->valid)
		{
        	
			/*if the rule is default route...*/
			if(rt->ipMask == 0){
				rt->asicIdx = RT_ASIC_ENTRY_NUM-1;
				}
			else
			{
				/* entry number more than asic table's capacity*/
				/* entry index=RT_ASIC_ENTRY_NUM-1 is reserved for default route*/
				if((start_idx + count > RT_ASIC_ENTRY_NUM-2))
					break;
				
				/*delete old asic entry firstly...*/
				if(start_idx+count < rt->asicIdx && rt->asicIdx < RT_ASIC_ENTRY_NUM-1){
					DBG_8676Route_PRK("(%s)delete asic %d \n",__FUNCTION__,rt->asicIdx);
					rtl8651_delAsicRouting(rt->asicIdx);
                }
				rt->asicIdx = start_idx+count;
				DBG_8676Route_PRK("(%s)rt->asicIdx = %d \n",__FUNCTION__,rt->asicIdx);

				//QL: count keeps the num of asic route rules, so don't increase if sync route to asic fail.
				if (!rt->needInAsic)
				{
					rt->asicIdx = 0x0F;
					rt = rt->next;
					continue;
				}

				_rtl865x_synRouteToAsic(rt);
			}			
		}

		/*next entry*/
		rt= rt->next;
		count++;
	}

	
	/*more route entry need to add?*/
	if(rt)
	{
		/*not enough asic table entry! have to update default route's action TOCPU*/
		rt = _rtl865x_getDefaultRoute();
		if(rt)
			_rtl865x_updateDefaultRoute(rt, RT_DEFAULT_RT_NEXTHOP_CPU);		
	}
	else
	{
		rt = _rtl865x_getDefaultRoute();
		if(rt)
			_rtl865x_updateDefaultRoute(rt, RT_DEFAULT_RT_NEXTHOP_NORMAL);
	}

	DBG_8676Route_PRK("Leave %s \n",__FUNCTION__);
	return SUCCESS;
}

static int32 _rtl865x_addRouteToInusedList(rtl865x_route_t *rt)
{
	int32 retval = FAILED;
	int32 start_idx = 0;
	rtl865x_route_t *entry,*fore_rt,*start_rt=NULL;
#if 0
#ifdef CONFIG_RTL_MULTI_ETH_WAN
	extern int enable_port_mapping;
#endif
#endif
	fore_rt = NULL;
	entry = rtl865x_route_inusedHead;

	/*always set 0x0f when init..., this value would be reset in arrange route*/
	rt->asicIdx = 0x0f;
	rt->next = NULL;
		
	/*find the right position...*/
	while(entry)
	{
		if(entry->valid == 1)
		{
			if(entry->ipMask < rt->ipMask)
			{
				break;
			}
		}
		fore_rt = entry;
		entry = entry->next;
	}

	/*insert this rule after insert_entry*/
	if(fore_rt)
	{
		rt->next = fore_rt->next;
		fore_rt->next = rt;
		start_idx = fore_rt->asicIdx+1;
		start_rt = rt;
	}
	else		
	{
		/*insert head...*/
		rt->next = rtl865x_route_inusedHead;		
		rtl865x_route_inusedHead = rt;
		
		start_idx = 0;
		start_rt = rtl865x_route_inusedHead;
	}

/*
 * 2014.10.22 tctsai
 * Use rt->needInAsic to decide the start_rt and start_idx, instead of enable_port_mapping or not.
 * 
 * The start_idx caculated from fore_rt can be greater than the valid indices of asic entries,
 * so a rt needs to be added into asic may be skipped unexpectedly.
 * 
 * If rt->needInAsic is true, we set start_idx to be 0 and start_rt as the list head, thus the rt
 * can be add into asic.
 */	
#if 0 
#ifdef CONFIG_RTL_MULTI_ETH_WAN
	if ( enable_port_mapping )
	{
		start_idx = 0;
		start_rt = rtl865x_route_inusedHead;
	}
#endif
#endif
	
	if(rt->needInAsic)
	{
		retval = _rtl865x_arrangeRoute(rtl865x_route_inusedHead, 0);
	}
	else
	{
		retval = _rtl865x_arrangeRoute(start_rt, start_idx);
	}

	//_rtl865x_route_print();
	return retval;
	
}

static int32 _rtl865x_delRouteFromInusedList(rtl865x_route_t * rt)
{
	int32 retval,start_idx;
	rtl865x_route_t *fore_rt = NULL,*entry = NULL,*start_rt = NULL;

	entry = rtl865x_route_inusedHead;
	while(entry)
	{
		if(entry == rt)
			break;

		fore_rt = entry;		
		entry = entry->next;
	}

	/*fore_rt == NULL means delete list head*/
	if(fore_rt == NULL)
	{
		rtl865x_route_inusedHead = rtl865x_route_inusedHead->next;
		start_rt = rtl865x_route_inusedHead;
		start_idx = 0;
	}
	else
	{
		fore_rt->next = rt->next;
		start_rt = fore_rt->next;
		start_idx = fore_rt->asicIdx + 1;
	}

	/*delete route from asic*/
	if(rt->asicIdx < RT_ASIC_ENTRY_NUM)
		rtl8651_delAsicRouting(rt->asicIdx);
	
	retval = _rtl865x_arrangeRoute(start_rt, start_idx);
	rt->asicIdx = 0x0f;
	
	//_rtl865x_route_print();
	
	return retval;	
	
}


static int32 _rtl865x_usedNetifInRoute(int8 *ifname)
{

	rtl865x_route_t *rt = NULL;
	rt = rtl865x_route_inusedHead;

	while(rt)
	{	
		if(memcmp(rt->dstNetif,ifname,strlen(ifname)) == 0)
			return SUCCESS;
		rt = rt->next;
	}	
	return FAILED;
}
static void _rtl865x_Route_show(rtl865x_route_t* sw_entry)
{
	ipaddr_t ipMask;
	int8 *str[] = { "PPPoE", "L2", "ARP", " ", "CPU", "NxtHop", "DROP", " " };
	uint32 mask;


	ipMask = sw_entry->ipMask;		
	if (ipMask)
	{
		for(mask=32; !(ipMask&0x01); ipMask=ipMask>>1)
			mask--;
	}
	else
		mask = 0;

	DBG_8676Route_PRK("[%d] v:%d  %d.%d.%d.%d/%d srcIP:%d.%d.%d.%d process(%s)  needInAsic:%d  netif:%s  addr:0x%x\n", 
			sw_entry->asicIdx, sw_entry->valid, (sw_entry->ipAddr>>24), ((sw_entry->ipAddr&0x00ff0000)>>16), ((sw_entry->ipAddr&0x0000ff00)>>8), (sw_entry->ipAddr&0xff), 
			mask, (sw_entry->srcIp>>24), ((sw_entry->srcIp&0x00ff0000)>>16), ((sw_entry->srcIp&0x0000ff00)>>8), (sw_entry->srcIp&0xff), 
			str[sw_entry->process], sw_entry->needInAsic, sw_entry->dstNetif,(unsigned int)sw_entry);
}

static void _rtl865x_Route_showAll(void)
{	
	rtl865x_route_t* entry = rtl865x_route_inusedHead;

	while (entry)
	{
		_rtl865x_Route_show(entry);	
		entry = entry->next;
	}
}

static int32 _rtl865x_addRoute(ipaddr_t ipAddr, ipaddr_t ipMask, ipaddr_t nextHop, int8 * ifName,ipaddr_t srcIp,int needAddIntoHW)
{
	rtl865x_netif_local_t *netif = NULL;
	rtl865x_route_t *rt = NULL,*tmp_rt = NULL;
	int32 idx;
	int32 netSize = 0, usedArpCnt = 0;
	int32 retval = FAILED;
	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	rtl_xdsl_dslite_t * dslp = NULL;
	int isTunnelDev = 0;
	extern rtl_xdsl_dslite_t * rtl_xdsl_getDSLiteList(void);
	#endif

	DBG_8676Route_PRK("Enter %s, ip(%pI4),mask(%pI4),ifname(%s),nxthop(0x%x),srcIp(%pI4),needAddIntoHW(%d)\n"
		,__FUNCTION__,&(ipAddr),&(ipMask),ifName,nextHop,&(srcIp),needAddIntoHW);
	//printk("%s %x/%x nextHop %x ifname %s srcip %x!\n", __func__, ipAddr, ipMask, nextHop, ifName, srcIp);
	/*para check*/
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
	_rtl865x_Route_showAll();

	netif = _rtl865x_getSWNetifByName(ifName);

	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	DBG_8676Route_PRK("Lookup DSLite table by netif:%s @ %s %d\n",ifName,__func__,__LINE__);
	if(netif == NULL)
	{
		dslp = rtl_xdsl_getDSLiteList();
		while(dslp)
	        {
			DBG_8676Route_PRK("Lookup dslite(%d) netif:%s @ %s %d\n",dslp->asicIdx,dslp->tunnelName,__func__,__LINE__);
	                if(!strcmp(ifName,dslp->tunnelName))
        	        {
				isTunnelDev = 1;
				netif = _rtl865x_getSWNetifByName(dslp->ifName);
				break;
        	        }
                	dslp = dslp->next;
        	}
	}
	#endif
	if(netif == NULL)
	{
		DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EINVALIDINPUT;
	}
	
	if(netif->if_type == IF_NONE)
	{
		DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_ENOLLTYPESPECIFY;
	}

	/* if this is a slave netif,  check wthether its master netif existed ?  
		ex. when we set up a pppoe dsl-wan , we add routing entry of ppp0
		      ppp0 existed in sw_netif , but vc0 is not existed  => we cannot add ppp0 into sw_l3
	*/
	if(netif->is_slave && netif->master== NULL)
	{
		DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EINVALIDINPUT;
	}
	idx = 0;
	for(idx = 0; idx < 32; idx++)
		if((1<<idx) & ipMask)
			break;

	netSize = 1<<idx;
	
	/*
	*duplicate entry check:
	*	in Driver system, default route is always exist.
	*	so if ipMask == 0, it's means that default route should be update...
	*/
	if(ipMask != 0 && (rt = _rtl865x_getRouteEntry(ipAddr, ipMask)) != NULL)
	{
		//rt->ref_count++;
		DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EENTRYALREADYEXIST;
	}

	/*add default route: just update the default route becase the default route always exist!*/
	if(ipMask == 0)
	{
		rt = _rtl865x_getDefaultRoute();
		/*deference rt's orginal netif*/
		//if(rt && rt->dstNetif)
			//rtl865x_deReferNetif(rt->dstNetif->name);
	}

	/*allocate a new buffer for adding entry*/
	if(rt == NULL)
	{
		rt = rtl865x_route_freeHead;

		if(rt)
		{
			rtl865x_route_freeHead = rt->next;
			
		}
	}
	
	if(rt == NULL)
	{
		/*no buffer, default route should be TOCPU?*/
		DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_ENOFREEBUFFER;
	}

#if 0
//#ifdef CONFIG_RTL_MULTI_ETH_WAN

if ((ifName == NULL) ||
//strcmp(ifName,ALIASNAME_BR0))
!alias_name_is_eq(CMD_CMP,ifName,ALIASNAME_BR0))
		rt->is_internal = 0;
	else
		rt->is_internal = 1;
#endif
		
	/*common information*/
	rt->ipAddr 	= ipAddr & ipMask;
	rt->ipMask 	= ipMask;
	rt->nextHop	= nextHop;
	rt->srcIp		= srcIp;
	rt->needInAsic= needAddIntoHW;
	strcpy(rt->dstNetif,netif->name);	
	
	/*don't specify the nexthop ip address, it's means that:
	* all packet match this route entry should be forward by network interface with arp
	*/

	DBG_8676Route_PRK("(%s)**1\n",__func__);
	if(nextHop == 0 && ipMask != 0)
	{
		DBG_8676Route_PRK("(%s)nextHop == 0 && ipMask != 0 \n",__func__);
		switch(netif->if_type)
		{
			case IF_ETHER:
				
				rt->process = RT_ARP;
				DBG_8676Route_PRK("(%s)rt->process = RT_ARP\n",__func__);
				if(needAddIntoHW)
				{
				tmp_rt = rtl865x_route_inusedHead;
				while(tmp_rt)
				{
					if(tmp_rt->valid && tmp_rt->process == RT_ARP && !strcmp(tmp_rt->dstNetif,netif->name)  && tmp_rt->needInAsic )
						usedArpCnt += tmp_rt->un.arp.arpend - tmp_rt->un.arp.arpsta + 1;
					
					tmp_rt = tmp_rt->next;
				}
			
				if((usedArpCnt + netSize) > RT_MAX_ARP_SIZE)
				{
					printk("!!!!ERROR!!!usedArp(%d),netsize(%d)\n",usedArpCnt,netSize);
						DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
					goto addFailed;
				}

				/*allocate arp entry for this route rule...*/
				retval = rtl865x_arp_tbl_alloc(rt);
				if( retval != SUCCESS)
				{
					printk("error!!can't allocate arp for this route entry....retval(%d)\n",retval);
						DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
					goto addFailed;
				}

				rt->un.arp.arpIpIdx = 0; /*FIXME_hyking[this field is invalid, right?]*/
				}
				break;

			case IF_PPPOE:
				{
					rtl865x_ppp_t *ppp = NULL;

					rt->process = RT_PPPOE;
					DBG_8676Route_PRK("(%s)rt->process = RT_PPPOE\n",__func__);
					ppp = rtl865x_getPppByNetifName(netif->name);					

					if(ppp == NULL)
					{
						printk("error!!can't get pppoe session information by interface name(%s)\n",netif->name);
						DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
						goto addFailed;
					}

					rt->un.pppoe.macInfo = &ppp->server_mac;
					rt->un.pppoe.pppInfo = ppp;
					
#ifdef CONFIG_RTL_MULTI_ETH_WAN
					/*got pppoe session*/
					retval = rtl865x_getNxtHopIdx(NEXTHOP_DEFREDIRECT_ACL, netif->name, ppp->sessionId, srcIp);
					if (-1 == retval) {
						retval = rtl865x_addNxtHop(NEXTHOP_DEFREDIRECT_ACL, (void*)rt, netif->name, ppp->sessionId, srcIp);
						if(retval != SUCCESS)
						{
							printk("error!!add nexthop error! retval (%d)\n",retval);
							DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
							goto addFailed;
						}
					}
#endif
				}
				break;
			case IF_PPTP:
			case IF_L2TP:
				{
					rtl865x_ppp_t *ppp = NULL;

					rt->process = RT_L2;
					DBG_8676Route_PRK("(%s)rt->process = RT_L2\n",__func__);
					ppp = rtl865x_getPppByNetifName(netif->name);					

					if(ppp == NULL)
					{
						/*printk("Warning!!CAn't get pptp/l2tp session information by interface name(%s)\n",netif->name);*/
						DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
						goto addFailed;
					}

					rt->un.direct.macInfo = &ppp->server_mac;
				}
				break;

			default:
				printk("lltype(%d) is not support now....\n",netif->if_type);
				DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
				goto addFailed;
		}
		
	}
	else
	{
		DBG_8676Route_PRK("(%s)nextHop != 0 || ipMask == 0 \n",__func__);
		/*if default is valid, delete nexthop firstly...*/
		if(rt->valid == 1 && rt->process == RT_NEXTHOP)
		{
			int i;  
			for ( i = rt->un.nxthop.nxtHopSta; i <= rt->un.nxthop.nxtHopEnd; i++)
			{
				retval = rtl865x_delNxtHop(NEXTHOP_L3, i);
			}       
		}
		
		/*use nexthop type*/
		rt->process = RT_NEXTHOP;			
		DBG_8676Route_PRK("(%s)rt->process = RT_NEXTHOP\n",__func__);
		switch(netif->if_type)
		{
			case IF_ETHER:
				retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, netif->name, nextHop,srcIp);
				break;
			case IF_PPPOE:
			case IF_PPTP:
			case IF_L2TP:
				{
					rtl865x_ppp_t *pppoe;
					
					pppoe = rtl865x_getPppByNetifName(netif->name);

					if(pppoe != NULL)
					{
						/*got pppoe session*/
						retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, netif->name, pppoe->sessionId,srcIp);
					}
					else
					{
						/*nexthop's action is to CPU*/
						//retval = rtl865x_addNxtHop(NEXTHOP_L3, (void*)rt, netif->name, 0,srcIp);
						goto addFailed;
					}
				}
				break;

			default:
				retval = FAILED;
				break;
				
		}
		
		if(retval != SUCCESS)
		{
			printk("error!!add nexthop error! retval (%d)\n",retval);
			DBG_8676Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
			goto addFailed;	
		}		
		rt->un.nxthop.nhalog = RT_ALOG_SIP; /* use per-source IP */
		rt->un.nxthop.ipDomain = RT_DOMAIN_16_1;		
	}

	DBG_8676Route_PRK("(%s)**2\n",__func__);
	rt->valid	= 1;
	rt->ref_count	= 1;

	#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
	DBG_8676Route_PRK("(%s)**2-1 Check tunnel ... \n",__func__);
	dslp = rtl_xdsl_getDSLiteList();
	while(dslp)
	{
		if(!strcmp(ifName,dslp->tunnelName))
		{
			DBG_8676Route_PRK("Netif:%s is a tunnel. %s @ %d \n",ifName,__func__,__LINE__);
			rt->dslite_valid = 1;
			rt->dslite_index = dslp->asicIdx;
			break;
		}
		dslp = dslp->next;
	}
	#endif
	
	/*update reference....*/
	//printk("%s rtl865x_referNetif %s\n", __func__, netif->name);
	//rtl865x_referNetif(netif->name);
	DBG_8676Route_PRK("(%s)**3\n",__func__);
	if(ipMask == 0)
		_rtl865x_setDefaultWanNetif(netif->name);

	DBG_8676Route_PRK("(%s)**4\n",__func__);
	/**/
	if(rt->asicIdx == RT_ASIC_ENTRY_NUM-1)
	{
		retval = _rtl865x_synRouteToAsic(rt);
	}
	else
	{		
		/*insert the adding route to inused list*/
		retval = _rtl865x_addRouteToInusedList(rt);		
	}

	DBG_8676Route_PRK("(%s)**5\n",__func__);
	/*if route is add, please enable Routing for the releated netif*/
	retval = rtl865x_enableNetifRouting(netif,0);

	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
	_rtl865x_Route_showAll();

	DBG_8676Route_PRK("Leave %s \n",__func__);
	return retval;
	
addFailed:
	if(rt->asicIdx == RT_ASIC_ENTRY_NUM -1)
	{
		_rtl865x_updateDefaultRoute(rt, RT_DEFAULT_RT_NEXTHOP_CPU);
	}
	else
	{
		/*free this route entry and return error code...*/	
		memset(rt,0,sizeof(rtl865x_route_t));
		rt->next = rtl865x_route_freeHead;
		rtl865x_route_freeHead = rt;
	}
	return retval;
	
}

static int32 _rtl865x_delRoute( ipaddr_t ipAddr, ipaddr_t ipMask )
{
	rtl865x_route_t *entry;
	int32 i;
	int32 retval = 0;
	rtl865x_netif_local_t *netif = NULL;

	DBG_8676Route_PRK("Enter %s, ip(%pI4),mask(%pI4)\n",__FUNCTION__,&(ipAddr),&(ipMask));
	
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
	_rtl865x_Route_showAll();
	
	entry = _rtl865x_getRouteEntry(ipAddr, ipMask);

	if(entry == NULL)
		return RTL_EENTRYNOTFOUND;

	netif = _rtl865x_getSWNetifByName(entry->dstNetif);

	DBG_8676Route_PRK("(%s)---------------------entry------------------------\n",__func__);
	DBG_8676Route_PRK("process:");
	switch(entry->process)
		{
			case RT_NEXTHOP:
				DBG_8676Route_PRK("RT_NEXTHOP  ");
				break;
			case RT_PPPOE:
				DBG_8676Route_PRK("RT_PPPOE  ");
				break;
			default:
				DBG_8676Route_PRK("%d  ",entry->process);
		}
	DBG_8676Route_PRK("idx:%d   dstNetif:%s\n",entry->asicIdx,entry->dstNetif);
	DBG_8676Route_PRK("-----------------------------------------------\n");
	if(entry->asicIdx == RT_ASIC_ENTRY_NUM-1)
	{
		#ifndef Stop_keeping_defalut_route
		/*if default route
		* 1. reset default route
		* 2. reset entry->netif...
		*/
		rtl865x_netif_local_t *netif = NULL;
		#endif
		_rtl865x_clearDefaultWanNetif(entry->dstNetif);

		#ifndef Stop_keeping_defalut_route
		netif = _rtl865x_getDefaultWanNetif();
		if(netif==NULL)
		{
			return RTL_EINVNETIFNAME;
		}
		
		if(netif != entry->dstNetif)
		{
			//rtl865x_deReferNetif(entry->dstNetif->name);
			entry->dstNetif = netif;
			//printk("%s rtl865x_referNetif %s\n", __func__, netif->name);
			//rtl865x_referNetif(netif->name);
		}
		
		retval = _rtl865x_updateDefaultRoute(entry, RT_DEFAULT_RT_NEXTHOP_CPU);
		#endif
	}
	#ifndef Stop_keeping_defalut_route
	else		
	{
		/*not default route*/
	#endif
		switch(entry->process)
		{
			case RT_PPPOE:
				{
					rtl865x_ppp_t *ppp = entry->un.pppoe.pppInfo;
					if(ppp)
						rtl865x_deReferPpp(ppp->sessionId);
					retval = rtl865x_delNxtHopBySessionID(NEXTHOP_DEFREDIRECT_ACL, entry->dstNetif, ppp->sessionId);
					if( retval != SUCCESS)
					{
						printk("======error!!can't del nexthop entry for this route entry....retval\n");					
					}
				}
				break;
			case RT_L2:
				/*
				* NOTE:this type not used now...
				* if we want to use it, please DELETE FDB entry to sure this L2 entry is deleted both software FDB table and Asic L2 table.
				*/
				break;
			case RT_ARP:
				/*free arp*/
				retval = rtl865x_arp_tbl_free(entry);
				if( retval != SUCCESS)
				{
					printk("======error!!can't FREE arp entry for this route entry....retval(%d)\n",retval);					
				}
				break;				

			case RT_CPU:
			case RT_DROP:
				/*do nothing*/
				
				break;

			case RT_NEXTHOP:
				/*delete nexthop which is add by l3*/
				for ( i = entry->un.nxthop.nxtHopSta; i <= entry->un.nxthop.nxtHopEnd; i++)
				{
					retval = rtl865x_delNxtHop(NEXTHOP_L3, i);
				}				
				break;
		}

		/*FIXME_hyking: update netif reference count*/
		//rtl865x_deReferNetif(entry->dstNetif->name);

		
		/*remove from inused list...*/		
		_rtl865x_delRouteFromInusedList(entry);

		if(_rtl865x_usedNetifInRoute(entry->dstNetif) == FAILED)
		{			
			if(netif)
				rtl865x_disableNetifRouting(netif,0);
		}

		/*add to free list*/
		memset(entry,0,sizeof(rtl865x_route_t));
		entry->next = rtl865x_route_freeHead;
		rtl865x_route_freeHead = entry;

		retval = SUCCESS;		
	#ifndef Stop_keeping_defalut_route
	}	
	#endif
	
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
	_rtl865x_Route_showAll();
	DBG_8676Route_PRK("Leave %s \n",__func__);
	
	//_rtl865x_route_print();
	return retval;
	
}

rtl865x_route_t* _rtl85x_getRouteEntry(ipaddr_t dst)
{
	rtl865x_route_t *tmpRtEntry = NULL;
	rtl865x_route_t *rt=rtl865x_route_inusedHead;
	uint32 mask;
	DBG_8676Route_PRK("Enter %s(dst:%pI4)\n",__func__,&(dst));
	DBG_8676Route_PRK("---------- rtl865x_route_inusedHead -------------\n");
	while(rt)
	{
		if (rt->valid == 1)
			DBG_8676Route_PRK("addr:%pI4\t mask:%pI4\t nextHop:%pI4\t srcIp:%pI4\t process:%d\t dstNetif:%s\n"
				,&(rt->ipAddr),&(rt->ipMask),&(rt->nextHop),&(rt->srcIp),rt->process,rt->dstNetif);
		rt = rt->next;
	}
	rt = rtl865x_route_inusedHead;

	mask = 0;
	while(rt)
	{
		if (rt->valid == 1 && rt->ipAddr == (rt->ipMask & dst) && mask <= rt->ipMask) {
			mask = rt->ipMask;
			tmpRtEntry = rt;
		}
		rt = rt->next;
	}
	return tmpRtEntry;
}

int32 rtl865x_delRoute_by_netifName(char* netifname)
{
	rtl865x_route_t *tmp_rt,*rt=rtl865x_route_inusedHead;

	if(strlen(netifname)<=0)
		return FAILED;

	while(rt)
	{
		if (!strcmp(rt->dstNetif,netifname)) {
			tmp_rt = rt->next;
			DBG_8676Route_PRK("Enter %s, DEL Route ip(%pI4),mask(%pI4),ifname(%s)\n",__func__,&(rt->ipAddr),&(rt->ipMask),netifname);
			_rtl865x_delRoute(rt->ipAddr, rt->ipMask);		
			rt=tmp_rt;
			continue;
		}
		rt = rt->next;
	}
	return SUCCESS;
}

/*
@func int32 | rtl865x_addRoute |add a route entry.
@parm ipaddr_t | ipAddr | ip address.
@parm ipaddr_t | ipMask | ip mask.
@parm ipaddr_t | nextHop | the route's next hop.
@parm int8* | ifName | destination network interface. 
@parm ipaddr_t | srcIp |source IP
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@rvalue RTL_EINVALIDINPUT | invalid input.
@rvalue RTL_ENOLLTYPESPECIFY | network interface's link type is not specified.
@rvalue RTL_EENTRYALREADYEXIST | route entry is already exist.
@rvalue RTL_ENOFREEBUFFER | not enough memory in system.
@comm
	if ifName=NULL, it means the destionation network interface of route entry with ip/ipMask/nextHop is default wan.
*/
int32 rtl865x_addRoute(ipaddr_t ipAddr, ipaddr_t ipMask, ipaddr_t nextHop,int8 * ifName,ipaddr_t srcIp,int needAddIntoHW)
{
	int32 retval = 0;
	unsigned long flags;	
	//printk("========%s(%d), ip(0x%x),mask(0x%x),ifname(%s),nxthop(0x%x)\n",__FUNCTION__,__LINE__,ipAddr,ipMask,ifName,nextHop);
	//rtl_down_interruptible(&route_sem);
	spin_lock_irqsave(&route_spinlock,flags);
	retval = _rtl865x_addRoute(ipAddr,ipMask,nextHop,ifName,srcIp,needAddIntoHW);		
	//rtl_up(&route_sem);
	spin_unlock_irqrestore(&route_spinlock,flags);
	//printk("========%s(%d), ip(0x%x),mask(0x%x),ifname(%s),nxthop(0x%x),retval(%d)\n",__FUNCTION__,__LINE__,ipAddr,ipMask,ifName,nextHop,retval);
	//_rtl865x_route_print();
	return retval;
}
/*
@func int32 | rtl865x_delRoute |delete a route entry.
@parm ipaddr_t | ipAddr | ipAddress.
@parm ipaddr_t | ipMask | ipMask.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@rvalue RTL_EENTRYNOTFOUND | not found the entry.
@comm	
*/
int32 rtl865x_delRoute(ipaddr_t ipAddr, ipaddr_t ipMask)
{

	int32 retval = 0;
	unsigned long flags;	
	//printk("========%s(%d), ip(0x%x),mask(0x%x)\n",__FUNCTION__,__LINE__,ipAddr,ipMask);
	//rtl_down_interruptible(&route_sem);
	spin_lock_irqsave(&route_spinlock,flags);
	retval = _rtl865x_delRoute(ipAddr,ipMask);
	//rtl_up(&route_sem);	
	spin_unlock_irqrestore(&route_spinlock,flags);
	//printk("==================================retval(%d)\n",retval);
	return retval;

}

/*
@func int32 | rtl865x_getRouteEntry |according the destination ip address, get the matched route entry.
@parm ipaddr_t | dst | destionation ip address.
@parm rtl865x_route_t* | rt | retrun value: route entry pointer
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl865x_getRouteEntry(ipaddr_t dst,rtl865x_route_t *rt)
{
	int32 retval = FAILED;
	rtl865x_route_t *ret_entry = NULL;

	ret_entry = _rtl85x_getRouteEntry(dst);
	if(ret_entry && rt)
	{
		memcpy(rt,ret_entry,sizeof(rtl865x_route_t));		
		retval = SUCCESS;
	}
	return retval;
}
static int32 rtl865x_route_eventHandle_swnetif_change(void *para)
{
	int32 retval = EVENT_CONTINUE_EXECUTE;
	DBG_8676Route_PRK("Enter %s\n",__func__);
	rtl865x_syncRouteToAsic();	
	return retval;
}

static int32 _rtl865x_route_register_event(void)
{
	rtl865x_event_Param_t eventParam;
	eventParam.eventLayerId=DEFAULT_COMMON_EVENT_LIST_ID;
	eventParam.eventId=EVENT_ADD_NETIF;
	eventParam.eventPriority=0;
	eventParam.event_action_fn=rtl865x_route_eventHandle_swnetif_change;
	rtl865x_registerEvent(&eventParam);

	memset(&eventParam,0,sizeof(rtl865x_event_Param_t));	
	eventParam.eventLayerId=DEFAULT_COMMON_EVENT_LIST_ID;
	eventParam.eventId=EVENT_DEL_NETIF;
	eventParam.eventPriority=0;
	eventParam.event_action_fn=rtl865x_route_eventHandle_swnetif_change;
	rtl865x_registerEvent(&eventParam);
	
	return SUCCESS;

}

static int32 _rtl865x_route_unRegister_event(void)
{
	rtl865x_event_Param_t eventParam;
	eventParam.eventLayerId=DEFAULT_COMMON_EVENT_LIST_ID;
	eventParam.eventId=EVENT_ADD_NETIF;
	eventParam.eventPriority=0;
	eventParam.event_action_fn=rtl865x_route_eventHandle_swnetif_change;
	rtl865x_unRegisterEvent(&eventParam);

	memset(&eventParam,0,sizeof(rtl865x_event_Param_t));	
	eventParam.eventLayerId=DEFAULT_COMMON_EVENT_LIST_ID;
	eventParam.eventId=EVENT_DEL_NETIF;
	eventParam.eventPriority=0;
	eventParam.event_action_fn=rtl865x_route_eventHandle_swnetif_change;
	rtl865x_unRegisterEvent(&eventParam);
	
	return SUCCESS;
}

/*
@func int32 | rtl865x_initRouteTable |initialize route tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl865x_initRouteTable(void)
{
	int32 i;
	rtl865x_route_t *rt;
	rtl865x_route_freeHead = NULL;
	rtl865x_route_inusedHead = NULL;

	/*malloc buffer*/
	TBL_MEM_ALLOC(rt, rtl865x_route_t, RT_DRV_ENTRY_NUM);	
	memset(rt,0,sizeof(rtl865x_route_t)*RT_DRV_ENTRY_NUM);
	for(i = 0; i < RT_DRV_ENTRY_NUM; i++)
	{
		rt[i].next = rtl865x_route_freeHead;
		rtl865x_route_freeHead = &rt[i];		
	}	
	_rtl865x_route_register_event();

	return SUCCESS;	
}

/*
@func int32 | rtl865x_reinitRouteTable |reinitialize route tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl865x_reinitRouteTable(void)
{
	rtl865x_route_t *rt;
	_rtl865x_route_unRegister_event();

	rt = rtl865x_route_inusedHead;
	while(rt && rt->asicIdx != RT_ASIC_ENTRY_NUM -1)
	{
		_rtl865x_delRoute(rt->ipAddr,rt->ipMask);
		rt = rtl865x_route_inusedHead;
	}

	/*delete the last route*/
	rt = rtl865x_route_inusedHead;
	if(rt)
	{
		/*FIXME_hyking: update netif reference count*/
		//rtl865x_deReferNetif(rt->dstNetif->name);
		
		/*remove from inused list...*/		
		_rtl865x_delRouteFromInusedList(rt);

		/*add to free list*/
		memset(rt,0,sizeof(rtl865x_route_t));
		rt->next = rtl865x_route_freeHead;
		rtl865x_route_freeHead = rt;
	}
	_rtl865x_route_register_event();
	return SUCCESS;
}

#if defined (CONFIG_RTL_LOCAL_PUBLIC)
int rtl865x_getLanRoute(rtl865x_route_t routeTbl[], int tblSize )
{
	int cnt=0;
	rtl865x_route_t *rt = NULL;	
	rt = rtl865x_route_inusedHead;

	while(rt)
	{	
		
		if((rt->valid==1) && (rt->dstNetif->is_wan==0))
		{			
			memcpy(&routeTbl[cnt], rt, sizeof(rtl865x_route_t) );
			cnt++;
		}
		rt = rt->next;
	}	
	return cnt;
}
#endif

void rtl865x_refreshRouteArpExtIP(char* netifname,u32 extip)
{
	int sync=0;
	rtl865x_route_t *rt = rtl865x_route_inusedHead;

	while(rt)
	{
		if(rt->process == RT_ARP)
		{		
			if(!strcmp(rt->dstNetif,netifname))
			{
				uint32 extip_idx;
				if(rtl865x_getIpIdxByExtIp(extip, &extip_idx)==SUCCESS && rt->un.arp.arpIpIdx != extip_idx)
				{
					rt->un.arp.arpIpIdx = extip_idx;
					sync = 1;
				}
			}		
		}		
		rt = rt->next;
	}

	if(sync)
		_rtl865x_arrangeRoute(rtl865x_route_inusedHead, 0);
	
}

#ifdef CONFIG_RTL_MULTI_ETH_WAN
void rtl865x_setWanRouteToCPU(void)
{
	rtl865x_route_t *rt = rtl865x_route_inusedHead;

	while(rt)
	{
		if((rt->valid==1)&& strcmp(rt->dstNetif,ALIASNAME_BR0))
		{
			rtl865x_tblAsicDrv_routingParam_t asic_rt;
			memset(&asic_rt,0,sizeof(asic_rt));
			rtl8651_getAsicRouting(rt->asicIdx, &asic_rt);
			DBG_8676Route_PRK("(%s)Set l3:%d process = CPU for stateful NAPT.\n",__func__,rt->asicIdx);
			asic_rt.process = RT_CPU;
			rtl8651_setAsicRouting(rt->asicIdx, &asic_rt);
		}
		rt = rt->next;
	}
}
int32 rtl865x_syncRouteToAsic(void)
{
	int ret;

	ret = _rtl865x_arrangeRoute(rtl865x_route_inusedHead, 0);
	#if !defined(CONFIG_RTL_HARDWARE_NAT_POLICY_ROUTING)
	rtl865x_setWanRouteToCPU();
	#endif

	return ret;
}

int rtl865x_clearAsicRoutingTable(void)
{
	rtl865x_tblAsicDrv_routingParam_t rth;
	int index;

	for (index=0; index<RTL8651_ROUTINGTBL_SIZE; index++) {
		rtl8651_getAsicRouting(index, &rth);
		if (!rth.internal)
			rtl8651_delAsicRouting(index);
	}
#if 0
	memset(&rth, 0, sizeof(rtl865x_tblAsicDrv_routingParam_t));
	rth.process = 0x4; /* CPU */
	rth.ipAddr = 0;
	rth.ipMask = 0;
	rth.vidx = 0;
	rth.internal = 0;
	rtl8651_setAsicRouting(RTL8651_ROUTINGTBL_SIZE-1, &rth);
#else
	//_rtl865x_arrangeRoute(rtl865x_route_inusedHead, 0);
#endif

	return SUCCESS;
}

#endif
rtl865x_route_t * rtl865x_getRouteList(void)
{
	return rtl865x_route_inusedHead;
}

#if defined(CONFIG_RTL_HARDWARE_NAT) && defined(CONFIG_RTL_LAYERED_DRIVER_L3)
int32 rtl_fn_hash_insert(int ifindex, char *ifname, unsigned int ipDst, unsigned int ipMask, unsigned ipGw){
	int rc = FAILED;
	unsigned int srcIp,srcMask;
	struct net_device *netif=NULL;
	extern int rtl865x_getDevIpAndNetmask(struct net_device * dev, unsigned int *ipAddr, unsigned int *netMask );

	if(!gHwNatEnabled)
		return FAILED;

	if(ifindex)
	{
		netif = __dev_get_by_index(&init_net,ifindex);
	}
	else
	{
		netif=NULL;
	}

	rtl865x_getDevIpAndNetmask(netif,&srcIp,&srcMask);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(3,4,0)
	if (!ipDst || (!ipv4_is_multicast(ipDst) && !ipv4_is_loopback(ipDst) && (ipDst != 0xffffffff))) 
#else
	if (!ipDst || (!MULTICAST(ipDst) && !LOOPBACK(ipDst) && (ipDst != 0xffffffff))) 
#endif
	{ 
		#if defined(CONFIG_RTL_HARDWARE_NAT_POLICY_ROUTING)
		if ((ifname == NULL) ||
		//strcmp(ifName,ALIASNAME_BR0))
		!alias_name_is_eq(CMD_CMP,ifname,ALIASNAME_BR0))
		#else
		/* ysleu@20150322:Support Interface Routing */
		if (ifname == NULL)
		#endif
			rc = rtl865x_addRoute(ipDst,ipMask,ipGw,ifname,srcIp,0);
		else
			rc = rtl865x_addRoute(ipDst,ipMask,ipGw,ifname,srcIp,1);
	}

	return rc;
}

int32 rtl_fn_hash_delete(unsigned ipDst, unsigned int ipMask){
	int rc = FAILED;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(3,4,0)
	if (!ipDst || (!ipv4_is_multicast(ipDst) && !ipv4_is_loopback(ipDst) && (ipDst != 0xffffffff))) { 
#else
	if (!ipDst || (!MULTICAST(ipDst) && !LOOPBACK(ipDst) && (ipDst != 0xffffffff))) { 
#endif
		rc = rtl865x_delRoute(ipDst, ipMask);
	}
	return rc;
}

#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
rtl8198C_v6route_t * rtl8685x_getv6RouteList(void)
{
	return rtl8198C_v6route_inusedHead;
}

static void _rtl8198C_v6Route_show(rtl8198C_v6route_t* sw_entry)
{
	int8 *str[] = { "PPPoE", "L2", "ARP", " ", "CPU", "NxtHop", "DROP", " " };

	DBG_8198Cv6Route_PRK("[%d]  %04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x/%d  process(%s)  subnetIdx:%d  needInAsic:%d  netif:%s  \n     nexthop:%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x\n",
		sw_entry->asicIdx,NIP6(sw_entry->ipAddr),sw_entry->prefix_len,str[sw_entry->process],sw_entry->process==RT_ARP?sw_entry->un.subnetIdx:-1,sw_entry->needInAsic, sw_entry->dstNetif,NIP6(sw_entry->nextHop));
}

static void _rtl8198C_v6Route_showAll(void)
{	
	rtl8198C_v6route_t* entry = rtl8198C_v6route_inusedHead;

	while (entry)
	{
		_rtl8198C_v6Route_show(entry);	
		entry = entry->next;
	}
}

static int32 _rtl8198C_synv6RouteToAsic(rtl8198C_v6route_t *rt_t)
{
	int32 ret = FAILED;
	rtl8198C_tblAsicDrv_ipv6routingParam_t asic_t;
	rtl865x_tblAsicDrv_l2Param_t asic_l2;
	rtl865x_netif_local_t *dstNetif = NULL;
	uint32 columIdx,fid;
	int32 pppIdx = 0;

	if(!rt_t->needInAsic)
		return SUCCESS;
		
	DBG_8198Cv6Route_PRK("Enter %s idx:%d ip:%pI6 prefix_len:%d process:%s netif:%s nhStart:%d nhEnd:%d nhNum:%d\n",
		__func__,rt_t->asicIdx,&rt_t->ipAddr.s6_addr32[0],rt_t->prefix_len,rt_t->process==RT_NEXTHOP?"Nexthop":(rt_t->process==RT_ARP?"ARP":(rt_t->process==RT_PPPOE?"PPPoE":"L2/CPU/Drop")),
		rt_t->dstNetif,rt_t->un.nxthop.nxtHopSta,rt_t->un.nxthop.nxtHopEnd,rt_t->un.nxthop.nxtNum);
	bzero(&asic_t, sizeof(rtl8198C_tblAsicDrv_ipv6routingParam_t));

	if(rt_t == NULL)
	{
		printk("%s(%d):NULL!!!!!!!!!!!!!!!!\n",__FUNCTION__,__LINE__);
	}
	/*common information*/
	ipv6_addr_set(&asic_t.ipAddr,rt_t->ipAddr.s6_addr32[0],rt_t->ipAddr.s6_addr32[1],rt_t->ipAddr.s6_addr32[2],rt_t->ipAddr.s6_addr32[3]);
	if(rt_t->prefix_len==0)
		asic_t.ipMaskNum = 0;
	else
	asic_t.ipMaskNum = rt_t->prefix_len-1;
	
	dstNetif = _rtl865x_getNetifByName(rt_t->dstNetif);
	if(dstNetif==NULL)
		return FAILED;

	asic_t.netif = dstNetif->asicIdx;
	asic_t.subnetIdx = rt_t->un.subnetIdx;
	asic_t.process = rt_t->process;
	
	switch (rt_t->process)
	{
	case RT_PPPOE:
		ret = rtl865x_getPppIdx(rt_t->un.pppoe.pppInfo, &pppIdx);
		
		asic_t.pppoeIdx = pppIdx;
		/*
		*if process==RT_PPPOE, the mac address of pppoe server is add in pppoe module,
		*so, we read the FDB information directly....
		*/
		ret = rtl865x_getVlanFilterDatabaseId(dstNetif->vid,&fid);		
		ret = rtl865x_Lookup_fdb_entry(fid, (ether_addr_t *)&rt_t->un.pppoe.serverMac[0], FDB_DYNAMIC|FDB_STATIC, &columIdx,&asic_l2);

		if(ret != SUCCESS)
			printk("can't get l2 entry by mac.....\n");
		
		/*FIXME_hyking: update mac/fdb table reference count*/
		asic_t.nextHopRow = rtl8651_filterDbIndex( (void *)&rt_t->un.pppoe.serverMac[0],fid);
		asic_t.nextHopColumn = columIdx;
		break;

	case RT_L2:
		/*
		* NOTE:this type not used now...
		* if we want to use it, please add FDB entry to sure this L2 entry in both software FDB table and Asic L2 table.
		*/
		ret = rtl865x_getVlanFilterDatabaseId(dstNetif->vid,&fid);		
		ret = rtl865x_Lookup_fdb_entry(fid, (ether_addr_t *)rt_t->un.direct.macInfo, FDB_STATIC, &columIdx,&asic_l2);
		if(ret != SUCCESS)
			printk("can't get l2 entry by mac.....\n");

		/*FIXME_hyking: update mac/fdb table reference count*/
		asic_t.nextHopRow = rtl8651_filterDbIndex(rt_t->un.direct.macInfo,fid);
		asic_t.nextHopColumn = columIdx;

		break;

	case RT_ARP:
		break;
		
	case RT_CPU:
	case RT_DROP:
		/*do nothing*/
		break;
		
	case RT_NEXTHOP:
 		asic_t.nhStart		 = rt_t->un.nxthop.nxtHopSta;
		asic_t.nhNum	 	 = rt_t->un.nxthop.nxtHopEnd - rt_t->un.nxthop.nxtHopSta + 1;
		asic_t.nhNxt	 	 = asic_t.nhStart;
		asic_t.nhAlgo	 	 = rt_t->un.nxthop.nhalog;	

		break;
		
	default:
		printk("Process_Type(%d) is not support!\n",rt_t->process);
	}

	if(rt_t->asicIdx > V6RT_ASIC_ENTRY_NUM-1)
	{
		printk("BUG!! %s(%d)....", __FUNCTION__,__LINE__);
		return FAILED;
	}
	
#if 0
	DBG_8198Cv6Route_PRK("Set ASIC v6 routing idx:%d process:%s netifIdx:%d subnetidx:%d nhStart:%d nhNum:%d\n",
		rt_t->asicIdx,asic_t.process==RT_NEXTHOP?"Nexthop":(asic_t.process==RT_ARP?"ARP":(asic_t.process==RT_PPPOE?"PPPoE":"L2/CPU/Drop")),
		asic_t.netif,asic_t.subnetIdx,asic_t.nhStart,asic_t.nhNum);
#endif
	ret = rtl8198C_setAsicIpv6Routing(rt_t->asicIdx, &asic_t);

	return ret;
	
}

static rtl8198C_v6route_t* _rtl8198C_getDefaultv6Route(void)
{
	rtl8198C_v6route_t *rt = NULL;	
	rt = rtl8198C_v6route_inusedHead;

	while(rt)
	{
		if((rt->valid==1)&&(rt->asicIdx == V6RT_ASIC_ENTRY_NUM -1))
			return rt;
		rt = rt->next;
	}

	return NULL;
}

static int32 _rtl8198C_updateDefaultv6Route(rtl8198C_v6route_t *rt, int32 action)
{
	int32 i;
	int32 retval = FAILED;

	rtl865x_netif_local_t *netif = NULL;
	netif = _rtl865x_getSWNetifByName(rt->dstNetif);
	if(netif == NULL)
	{
		DBG_8198Cv6Route_PRK("Leave %s with RTL_EINVALIDINPUT\n",__func__);
		return RTL_EINVALIDINPUT;
	}

	DBG_8198Cv6Route_PRK("Enter %s (action:%s)\n",__FUNCTION__,(action==RT_DEFAULT_RT_NEXTHOP_CPU)?"ToCPU":"Normal");
	if(rt == NULL)
	{
		DBG_8198Cv6Route_PRK("Leave %s (RTL_EINVALIDINPUT)\n",__FUNCTION__);
		return RTL_EINVALIDINPUT;
	}
	DBG_8198Cv6Route_PRK("(%s)---------------------rt------------------------\n",__func__);
	DBG_8198Cv6Route_PRK("process:");
	switch(rt->process)
	{
		case RT_NEXTHOP:
			DBG_8198Cv6Route_PRK("RT_NEXTHOP  ");
			break;
		case RT_PPPOE:
			DBG_8198Cv6Route_PRK("RT_PPPOE  ");
			break;
		default:
			DBG_8198Cv6Route_PRK("%d  ",rt->process);
	}
	DBG_8198Cv6Route_PRK("idx:%d   dstNetif:%s (type:",rt->asicIdx,rt->dstNetif);
	switch(netif->if_type)
	{
		case IF_ETHER:
			DBG_8198Cv6Route_PRK("IF_ETHER ) ");
			break;
		case IF_PPPOE:
			DBG_8198Cv6Route_PRK("IF_PPPOE ) ");
			break;
		default:
			DBG_8198Cv6Route_PRK("%d) ",netif->if_type);
			break;
	}
	DBG_8198Cv6Route_PRK("\n");
	DBG_8198Cv6Route_PRK("-----------------------------------------------\n");
	
	/*delete nexthop which is add by default route*/
	if(rt->process == RT_NEXTHOP)
	{
		for ( i = rt->un.nxthop.nxtHopSta; i <= rt->un.nxthop.nxtHopEnd && rt->un.nxthop.nxtHopEnd != 0; i++)
		{
			retval = rtl8198C_delv6NxtHop(i);
		}
	}

	rt->un.nxthop.nxtHopSta = 0;
	rt->un.nxthop.nxtHopEnd = 0;
	switch(action)
	{
		case RT_DEFAULT_RT_NEXTHOP_CPU:
			retval = rtl8198C_addv6NxtHop(NEXTHOP_L3, (void*)rt, rt->dstNetif, NULL, 0);
			break;

		case RT_DEFAULT_RT_NEXTHOP_NORMAL:
			{
				switch(netif->if_type)
				{
					case IF_ETHER:
						retval = rtl8198C_addv6NxtHop(NEXTHOP_L3, (void*)rt, rt->dstNetif, &rt->nextHop,0);
						break;
					case IF_PPPOE:
						break;
				}
			}
			break;
	}
	retval = _rtl8198C_synv6RouteToAsic(rt);

	DBG_8198Cv6Route_PRK("Leave %s (with retval=%d)\n",__FUNCTION__,retval);
	return retval;
}

static int32 _rtl8198C_arrangev6Route(rtl8198C_v6route_t *start_rt, int32 start_idx)
{
	int32 count;
	rtl8198C_v6route_t *rt = NULL;

	DBG_8198Cv6Route_PRK("Enter %s rt_start_idx:%d )\n",__FUNCTION__,start_idx);

	rt = start_rt;
	count = 0;
	while(rt)
	{	
		if(rt->valid)
		{
			/*if the rule is default route...*/
			if(rt->prefix_len == 0){
				rt->asicIdx = V6RT_ASIC_ENTRY_NUM-1;
			}
			else
			{
				/* entry number more than asic table's capacity*/
				/* entry index=RT_ASIC_ENTRY_NUM-1 is reserved for default route*/
				if((start_idx + count > V6RT_ASIC_ENTRY_NUM-2))
					break;
				
				/*delete old asic entry firstly...*/
				if(start_idx+count < rt->asicIdx && rt->asicIdx < V6RT_ASIC_ENTRY_NUM-1){
					DBG_8198Cv6Route_PRK("(%s)delete asic %d \n",__FUNCTION__,rt->asicIdx);
					rtl8198C_delAsicIpv6Routing(rt->asicIdx);
                }
				rt->asicIdx = start_idx+count;
				DBG_8198Cv6Route_PRK("(%s)rt->asicIdx = %d \n",__FUNCTION__,rt->asicIdx);

				//QL: count keeps the num of asic route rules, so don't increase if sync route to asic fail.
				if (!rt->needInAsic)
				{
					rt->asicIdx = 0x0F;
					rt = rt->next;
					continue;
				}

				_rtl8198C_synv6RouteToAsic(rt);
			}			
		}

		/*next entry*/
		rt= rt->next;
		count++;
	}

	
	/*more route entry need to add?*/
	if(rt)
	{
		/*not enough asic table entry! have to update default route's action TOCPU*/
		rt = _rtl8198C_getDefaultv6Route();
		if(rt)
			_rtl8198C_updateDefaultv6Route(rt, RT_DEFAULT_RT_NEXTHOP_CPU);		
	}
	else
	{
		rt = _rtl8198C_getDefaultv6Route();
		if(rt)
			_rtl8198C_updateDefaultv6Route(rt, RT_DEFAULT_RT_NEXTHOP_NORMAL);
	}
	
	DBG_8198Cv6Route_PRK("Leave %s \n",__FUNCTION__);
	return SUCCESS;
}

static int32 _rtl8198C_delv6RouteFromInusedList(rtl8198C_v6route_t * rt)
{
	int32 retval=0,start_idx=0;
	rtl8198C_v6route_t *fore_rt = NULL,*entry = NULL,*start_rt = rtl8198C_v6route_inusedHead;

	entry = rtl8198C_v6route_inusedHead;
	while(entry)
	{
		if(entry == rt)
			break;

		fore_rt = entry;		
		entry = entry->next;
	}

	/*fore_rt == NULL means delete list head*/
	if(fore_rt == NULL)
	{
		rtl8198C_v6route_inusedHead = rtl8198C_v6route_inusedHead->next;
		start_rt = rtl8198C_v6route_inusedHead;
		start_idx = 0;
	}
	else
	{
		fore_rt->next = rt->next;
		if(fore_rt->needInAsic)
			start_idx = fore_rt->asicIdx + 1;
		start_rt = fore_rt->next;
	}

	/*delete route from asic*/
	if(rt->asicIdx == V6RT_ASIC_ENTRY_NUM -1)
	{
		rtl8198C_tblAsicDrv_ipv6routingParam_t rt_entry;
		memset(&rt_entry,0,sizeof(rt_entry));
		rt_entry.process = RT_CPU;
	
		rtl8198C_setAsicIpv6Routing(rt->asicIdx,&rt_entry);
	}
	else if(rt->asicIdx < V6RT_ASIC_ENTRY_NUM)
	{
		rtl8198C_delAsicIpv6Routing(rt->asicIdx);
	}

	retval = _rtl8198C_arrangev6Route(start_rt, start_idx);
	rt->asicIdx = V6RT_DRV_ENTRY_NUM-1;
	
	return retval;	
	
}

static rtl8198C_v6route_t* _rtl8198C_getv6RouteEntry(struct in6_addr ipAddr,int prefix_len)
{
	rtl8198C_v6route_t *rt = NULL;
	struct in6_addr addr1,addr2;

	rt = rtl8198C_v6route_inusedHead;
	DBG_8198Cv6Route_PRK("Lookup v6 route for %pI6\n",ipAddr.s6_addr32);
	while(rt)
	{
		if(prefix_len != -1 && rt->prefix_len != prefix_len)
		{
			rt = rt->next;
			continue;
		}

		ipv6_addr_prefix(&addr1,&ipAddr,rt->prefix_len);
		ipv6_addr_prefix(&addr2,&rt->ipAddr,rt->prefix_len);

		if(!ipv6_addr_cmp(&addr1,&addr2))
		{
			DBG_8198Cv6Route_PRK("Found idx:%d vid:%d netif:%s\n",rt->asicIdx,rt->vid,rt->dstNetif);
			return rt;
		}

		rt = rt->next;
	}
	DBG_8198Cv6Route_PRK("Not Found!\n");
	return NULL;
}

static int32 _rtl8198C_addv6RouteToInusedList(rtl8198C_v6route_t *rt)
{
	int32 retval = FAILED;
	int32 start_idx = 0;
	rtl8198C_v6route_t *entry,*fore_rt,*start_rt;

	start_rt = NULL;
	fore_rt = NULL;
	entry = rtl8198C_v6route_inusedHead;

	/*always set 0x0f when init..., this value would be reset in arrange route*/
	rt->asicIdx = 0x0f;
	rt->next = NULL;
		
	/*find the right position...*/
	while(entry)
	{
		if(entry->valid == 1)
		{
			if(entry->prefix_len < rt->prefix_len)
			{
				break;
			}
		}
		fore_rt = entry;
		entry = entry->next;
	}

	/*insert this rule after insert_entry*/
	if(fore_rt)
	{
		rt->next = fore_rt->next;
		fore_rt->next = rt;
		if(fore_rt->needInAsic)
			start_idx = fore_rt->asicIdx+1;
		start_rt = rt;
	}
	else		
	{
		/*insert head...*/
		rt->next = rtl8198C_v6route_inusedHead;		
		rtl8198C_v6route_inusedHead = rt;
		
		start_idx = 0;
		start_rt = rtl8198C_v6route_inusedHead;
	}	

	retval = _rtl8198C_arrangev6Route(start_rt, start_idx);
	
	return retval;
	
}

static int32 _rtl8198C_addv6Route(struct in6_addr ipAddr, int prefix_len, struct in6_addr nextHop, int8 * ifName, int needAddIntoHW, int isDefault)
{
	rtl865x_netif_local_t *netif = NULL;
	rtl8198C_v6route_t *rt = NULL;
	int32 retval = FAILED;

	DBG_8198Cv6Route_PRK("Enter %s, ip(%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x),prefix length(%d),ifname(%s),nxthop(%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x),needAddIntoHW(%d)\n",__FUNCTION__,NIP6(ipAddr),prefix_len,ifName,NIP6(nextHop),needAddIntoHW);

	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
		_rtl8198C_v6Route_showAll();
	
	/*para check*/
	netif = _rtl865x_getSWNetifByName(ifName);

	if(netif == NULL)
	{
		DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EINVALIDINPUT;
	}
	
	if(netif->if_type == IF_NONE)
	{
		DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_ENOLLTYPESPECIFY;
	}

	/* if this is a slave netif,  check wthether its master netif existed ?  
		ex. when we set up a pppoe dsl-wan , we add routing entry of ppp0
		      ppp0 existed in sw_netif , but vc0 is not existed  => we cannot add ppp0 into sw_l3
	*/
	if(netif->is_slave && netif->master== NULL)
	{
		DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EINVALIDINPUT;
	}

	/*
	*duplicate entry check:
	*	in Driver system, default route is always exist.
	*	so if prefix_len == 0, it's means that default route should be update...
	*/
	if(prefix_len != 0 && (rt = _rtl8198C_getv6RouteEntry(ipAddr,prefix_len)) != NULL)
	{
		DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_EENTRYALREADYEXIST;
	}

	/*add default route: just update the default route becase the default route always exist!*/
	if(isDefault)
		rt = _rtl8198C_getDefaultv6Route();

	/*allocate a new buffer for adding entry*/
	if(rt == NULL)
	{
		rt = rtl8198C_v6route_freeHead;

		if(rt)
		{
			rtl8198C_v6route_freeHead = rt->next;
			
		}
	}
	
	if(rt == NULL)
	{
		/*no buffer, default route should be TOCPU?*/
		DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
		return RTL_ENOFREEBUFFER;
	}

	/*common information*/
	rt->un.subnetIdx = netif->asicIdx;
	ipv6_addr_set(&rt->ipAddr,ipAddr.s6_addr32[0],ipAddr.s6_addr32[1],ipAddr.s6_addr32[2],ipAddr.s6_addr32[3]);
	rt->prefix_len = prefix_len;
	ipv6_addr_set(&rt->nextHop,nextHop.s6_addr32[0],nextHop.s6_addr32[1],nextHop.s6_addr32[2],nextHop.s6_addr32[3]);
	rt->needInAsic= needAddIntoHW;
	strcpy(rt->dstNetif,netif->name);	
	
	/*don't specify the nexthop ip address, it's means that:
	* all packet match this route entry should be forward by network interface with arp
	*/

	DBG_8198Cv6Route_PRK("(%s)**1\n",__func__);
	if(ipv6_addr_any(&nextHop) && rt->prefix_len != 0)
	{
		DBG_8198Cv6Route_PRK("(%s)nextHop == 0 && prefix length != 0 \n",__func__);
		switch(netif->if_type)
		{
			case IF_ETHER:
				rt->process = RT_ARP;
				DBG_8198Cv6Route_PRK("(%s)rt->process = RT_ARP\n",__func__);
#if 0
				if(needAddIntoHW)
				{
					tmp_rt = rtl8198C_v6route_inusedHead;
					while(tmp_rt)
					{
						if(tmp_rt->valid && tmp_rt->process == RT_ARP && !strcmp(tmp_rt->dstNetif,netif->name)  && tmp_rt->needInAsic && tmp_rt->un.subnetIdx == netif->asicIdx)
						{
							printk("!!!!ERROR!!!subnet Idx(%d) used!\n",tmp_rt->un.subnetIdx);
								DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
							goto addFailed;
						}
						
						tmp_rt = tmp_rt->next;
					}
				}
#endif
				break;

			case IF_PPPOE:
				{
					rtl865x_ppp_t *ppp = NULL;

					rt->process = RT_PPPOE;
					DBG_8198Cv6Route_PRK("(%s)rt->process = RT_PPPOE\n",__func__);
					ppp = rtl865x_getPppByNetifName(netif->name);					

					if(ppp == NULL)
					{
						printk("error!!can't get pppoe session information by interface name(%s)\n",netif->name);
						DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
						goto addFailed;
					}

					rt->un.pppoe.macInfo = &ppp->server_mac;
					rt->un.pppoe.serverMac[0] = ppp->server_mac.octet[0];
					rt->un.pppoe.serverMac[1] = ppp->server_mac.octet[1];
					rt->un.pppoe.serverMac[2] = ppp->server_mac.octet[2];
					rt->un.pppoe.serverMac[3] = ppp->server_mac.octet[3];
					rt->un.pppoe.serverMac[4] = ppp->server_mac.octet[4];
					rt->un.pppoe.serverMac[5] = ppp->server_mac.octet[5];
					DBG_8198Cv6Route_PRK("(%s) ppp sermverMac:%pM mac:%pM\n",__func__,&rt->un.pppoe.serverMac[0],&ppp->server_mac.octet[0]);
					rt->un.pppoe.pppInfo = ppp;
					
					/*update reference...*/
					rtl865x_referPpp(ppp->sessionId);
				}
				break;
			case IF_PPTP:
			case IF_L2TP:
				{
					rtl865x_ppp_t *ppp = NULL;

					rt->process = RT_L2;
					DBG_8198Cv6Route_PRK("(%s)rt->process = RT_L2\n",__func__);
					ppp = rtl865x_getPppByNetifName(netif->name);					

					if(ppp == NULL)
					{
						/*printk("Warning!!CAn't get pptp/l2tp session information by interface name(%s)\n",netif->name);*/
						DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
						goto addFailed;
					}

					rt->un.direct.macInfo = &ppp->server_mac;
				}
				break;

			default:
				printk("lltype(%d) is not support now....\n",netif->if_type);
				DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
				goto addFailed;
		}
		
	}
	else
	{
		DBG_8198Cv6Route_PRK("(%s)nextHop != 0 || ipMask == 0 \n",__func__);
		/*if default is valid, delete nexthop firstly...*/
#if 0
		if(rt->valid == 1 && rt->process == RT_NEXTHOP)
		{
			int i;  
			for ( i = rt->un.nxthop.nxtHopSta; i <= rt->un.nxthop.nxtHopEnd; i++)
			{
				retval = rtl865x_delNxtHop(NEXTHOP_L3, i);
			}       
		}
#endif		
		
		/*use nexthop type*/
		switch(netif->if_type)
		{
			case IF_ETHER:
				DBG_8198Cv6Route_PRK("(%s)rt->process = RT_NEXTHOP\n",__func__);
				rt->process = RT_NEXTHOP;			
				retval = rtl8198C_addv6NxtHop(NEXTHOP_L3, (void*)rt, netif->name, &nextHop,0);
				break;
			case IF_PPPOE:
				//if(ipv6_addr_any(&nextHop))
				{
					
					rtl865x_ppp_t *pppoe;
					
					pppoe = rtl865x_getPppByNetifName(netif->name);

					if(pppoe != NULL)
					{
						rt->process = RT_PPPOE;
						DBG_8198Cv6Route_PRK("(%s)rt->process = RT_PPPOE\n",__func__);
						rt->un.pppoe.macInfo = &pppoe->server_mac;
						rt->un.pppoe.serverMac[0] = pppoe->server_mac.octet[0];
						rt->un.pppoe.serverMac[1] = pppoe->server_mac.octet[1];
						rt->un.pppoe.serverMac[2] = pppoe->server_mac.octet[2];
						rt->un.pppoe.serverMac[3] = pppoe->server_mac.octet[3];
						rt->un.pppoe.serverMac[4] = pppoe->server_mac.octet[4];
						rt->un.pppoe.serverMac[5] = pppoe->server_mac.octet[5];
						DBG_8198Cv6Route_PRK("(%s) ppp serverMac:%pM mac:%pM \n",__func__,&rt->un.pppoe.serverMac[0],&pppoe->server_mac.octet[0]);
						rt->un.pppoe.pppInfo = pppoe;
					
						/*update reference...*/
						retval = rtl865x_referPpp(pppoe->sessionId);
					}
					else
					{
						/*nexthop's action is to CPU*/
						DBG_8198Cv6Route_PRK("(%s)Add failed! Leave @ %d \n",__func__,__LINE__);
						goto addFailed;
					}
				}
				break;
			case IF_PPTP:
			case IF_L2TP:
				DBG_8198Cv6Route_PRK("(%s)rt->process = RT_NEXTHOP\n",__func__);
				rt->process = RT_NEXTHOP;			
				{
					rtl865x_ppp_t *pppoe;
					
					pppoe = rtl865x_getPppByNetifName(netif->name);

					if(pppoe != NULL)
					{
						/*got pppoe session*/
						retval = rtl8198C_addv6NxtHop(NEXTHOP_L3, (void*)rt, netif->name, &nextHop, pppoe->sessionId);
					}
					else
					{
						/*nexthop's action is to CPU*/
						goto addFailed;
					}
				}
				break;

			default:
				retval = FAILED;
				break;
				
		}
		
		if(retval != SUCCESS)
		{
			printk("error!!add nexthop error! retval (%d)\n",retval);
			DBG_8198Cv6Route_PRK("Leave %s @ %d \n",__func__,__LINE__);
			goto addFailed;	
		}		
		rt->un.nxthop.nhalog = RT_ALOG_PACKET; /* use per-packet round robin */
	}

	DBG_8198Cv6Route_PRK("(%s)**2\n",__func__);
	rt->valid		= 1;
	rt->ref_count	= 1;
	/*update reference....*/
	//printk("%s rtl865x_referNetif %s\n", __func__, netif->name);
	//rtl865x_referNetif(netif->name);
	DBG_8198Cv6Route_PRK("(%s)**3\n",__func__);
	if(rt->prefix_len == 0)
		_rtl865x_setDefaultWanNetif(netif->name);

	DBG_8198Cv6Route_PRK("(%s)**4\n",__func__);
	/**/
	if(rt->asicIdx == RT_ASIC_ENTRY_NUM-1)
	{
		retval = _rtl8198C_synv6RouteToAsic(rt);
	}
	else
	{		
		/*insert the adding route to inused list*/
		retval = _rtl8198C_addv6RouteToInusedList(rt);		
	}

	DBG_8198Cv6Route_PRK("(%s)**5\n",__func__);
	/*if route is add, please enable Routing for the releated netif*/
	rtl865x_enableNetifRouting(netif,1);

	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
		_rtl8198C_v6Route_showAll();

	DBG_8198Cv6Route_PRK("Leave %s \n",__func__);
	return retval;
	
addFailed:
	if(rt->asicIdx == V6RT_ASIC_ENTRY_NUM -1)
	{
		_rtl8198C_updateDefaultv6Route(rt, RT_DEFAULT_RT_NEXTHOP_CPU);
	}
	else
	{
		/*free this route entry and return error code...*/	
		memset(rt,0,sizeof(rtl8198C_v6route_t));
		rt->next = rtl8198C_v6route_freeHead;
		rtl8198C_v6route_freeHead = rt;
	}
	return retval;
	
}

static int32 _rtl8198C_delv6Route( struct in6_addr ipAddr, int prefix_len)
{
	rtl8198C_v6route_t *entry;
	int32 i;
	int32 retval = 0;
	rtl865x_netif_local_t *netif = NULL;

	DBG_8198Cv6Route_PRK("Enter %s, ip(%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x/%d) \n",__FUNCTION__,NIP6(ipAddr),prefix_len);
 
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
		_rtl8198C_v6Route_showAll();
	
	entry = _rtl8198C_getv6RouteEntry(ipAddr,prefix_len);

	if(entry == NULL)
		return RTL_EENTRYNOTFOUND;

	netif = _rtl865x_getSWNetifByName(entry->dstNetif);

	DBG_8198Cv6Route_PRK("(%s)---------------------entry------------------------\n",__func__);
	DBG_8198Cv6Route_PRK("process:");
	switch(entry->process)
	{
		case RT_NEXTHOP:
			DBG_8198Cv6Route_PRK("RT_NEXTHOP  ");
			break;
		case RT_PPPOE:
			DBG_8198Cv6Route_PRK("RT_PPPOE  ");
			break;
		default:
			DBG_8198Cv6Route_PRK("%d  ",entry->process);
	}
	DBG_8198Cv6Route_PRK("idx:%d   dstNetif:%s\n",entry->asicIdx,entry->dstNetif);
	DBG_8198Cv6Route_PRK("-----------------------------------------------\n");
	if(entry->asicIdx == V6RT_ASIC_ENTRY_NUM-1)
	{
		/*if default route
		* 1. reset default route
		* 2. reset entry->netif...
		*/
		_rtl865x_clearDefaultWanNetif(entry->dstNetif);
	}
	/*not default route*/
	switch(entry->process)
	{
		case RT_PPPOE:
			{
				rtl865x_ppp_t *ppp = entry->un.pppoe.pppInfo;
				if(ppp)
					rtl865x_deReferPpp(ppp->sessionId);
			}
			break;
		case RT_L2:
			/*
			* NOTE:this type not used now...
			* if we want to use it, please DELETE FDB entry to sure this L2 entry is deleted both software FDB table and Asic L2 table.
			*/
			break;
		case RT_ARP:
			/*free arp*/
			retval = rtl8198C_v6Neigh_tbl_free(entry);
			if( retval != SUCCESS)
			{
				printk("======error!!can't FREE arp entry for this route entry....retval(%d)\n",retval);					
			}
			break;				

		case RT_CPU:
		case RT_DROP:
			/*do nothing*/
				
			break;

		case RT_NEXTHOP:
			/*delete nexthop which is add by l3*/
			for ( i = entry->un.nxthop.nxtHopSta; i <= entry->un.nxthop.nxtHopEnd; i++)
			{
				retval = rtl8198C_delv6NxtHop(i);
			}
				//For v6 pppoe WAN, v6 defult routing process is nexthop
			{
				if(entry->asicIdx == V6RT_ASIC_ENTRY_NUM-1 && !strncmp(entry->dstNetif,"ppp",3))
				{
					rtl865x_ppp_t *ppp = entry->un.pppoe.pppInfo;
					if(ppp)
						rtl865x_deReferPpp(ppp->sessionId);
				}
			}				
			break;
	}

	/*remove from inused list...*/		
	retval = _rtl8198C_delv6RouteFromInusedList(entry);

	/*add to free list*/
	memset(entry,0,sizeof(rtl865x_route_t));
	entry->next = rtl8198C_v6route_freeHead;
	rtl8198C_v6route_freeHead = entry;
	retval = SUCCESS;		
	
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ROUTE)
		_rtl8198C_v6Route_showAll();
	DBG_8198Cv6Route_PRK("Leave %s \n",__func__);
	
	return retval;
	
}

int32 rtl_v6Route_insert(char *ifname, struct in6_addr *ipDst, int prefix_len, struct in6_addr *ipGw, int isDefault){
	int rc = FAILED;
	int type;

	if(!gHwNatEnabled)
		return FAILED;

	type = ipv6_addr_type(ipDst);

	if((type & (IPV6_ADDR_MULTICAST|IPV6_ADDR_LINKLOCAL|IPV6_ADDR_LOOPBACK))==0 || isDefault)
	{
		DBG_8198Cv6Route_PRK("** (%s) IPv6 addr:%pI6/%d type:%x isDefaultRoute:%d. \n",__func__,ipDst->s6_addr32,prefix_len,type,isDefault);
		rc = rtl8198C_addv6Route(*ipDst,prefix_len,*ipGw,ifname,1, isDefault);
	}
	return rc;
}

int32 rtl_v6Route_remove(struct in6_addr *ipDst, int prefix_len){
	int rc = FAILED;
	int type;

	type = ipv6_addr_type(ipDst);

	if((type & (IPV6_ADDR_MULTICAST|IPV6_ADDR_LINKLOCAL|IPV6_ADDR_LOOPBACK))==0)
	{
		DBG_8198Cv6Route_PRK("** (%s) IPv6 addr:%pI6/%d type:%x. \n",__func__,ipDst->s6_addr32,prefix_len,type);
		rc = rtl8198C_delv6Route(*ipDst, prefix_len);
	}

	return rc;
}

int32 rt_xdsl_delv6Route_by_netifName(char* netifname)
{
	rtl8198C_v6route_t *tmp_rt,*rt = NULL;

	rt=rtl8685x_getv6RouteList();

	if(strlen(netifname)<=0)
		return FAILED;

	while(rt)
	{
		if (!strcmp(rt->dstNetif,netifname)) {
			tmp_rt = rt->next;
			DBG_8198Cv6Route_PRK("Enter %s, DEL Route ip(%pI6)/%d,ifname(%s)\n",__func__,&rt->ipAddr,rt->prefix_len,netifname);
			rtl_v6Route_remove(&rt->ipAddr,rt->prefix_len);
			rt=tmp_rt;
			continue;
		}
		rt = rt->next;
	}
	return SUCCESS;
}

/*
@func int32 | rtl8198C_getv6RouteEntry |according the destination ip address, get the matched route entry.
@parm struct in6_addr | dst | destionation ip address.
@parm rtl8198C_v6route_t* | rt | retrun value: route entry pointer
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl8198C_getv6RouteEntry(struct in6_addr dst,rtl8198C_v6route_t *rt)
{
	rtl8198C_v6route_t *ret_entry = NULL;

	ret_entry = _rtl8198C_getv6RouteEntry(dst,-1 /* ignore */);
	if(ret_entry && rt)
	{
		memcpy(rt,ret_entry,sizeof(rtl8198C_v6route_t));		
		DBG_8198Cv6Route_PRK("Found routing:%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x/%d\n",NIP6(rt->ipAddr),rt->prefix_len);
		return SUCCESS;
	}
	return FAILED;
}

/*
@func int32 | rtl8198C_addv6Route |add a route entry.
@parm struct in6_addr | ipAddr | ip address.
@parm int | prefix_len | prefix length.
@parm struct in6_addr | nextHop | the route's next hop.
@parm int8* | ifName | destination network interface. 
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@rvalue RTL_EINVALIDINPUT | invalid input.
@rvalue RTL_ENOLLTYPESPECIFY | network interface's link type is not specified.
@rvalue RTL_EENTRYALREADYEXIST | route entry is already exist.
@rvalue RTL_ENOFREEBUFFER | not enough memory in system.
@comm
	if ifName=NULL, it means the destionation network interface of route entry with ip/ipMask/nextHop is default wan.
*/
int32 rtl8198C_addv6Route(struct in6_addr ipAddr, int prefix_len, struct in6_addr nextHop,int8 * ifName,int needAddIntoHW, int isDefault)
{
	int32 retval = 0;
	unsigned long flags;	
	
	spin_lock_irqsave(&routev6_spinlock,flags);
	retval = _rtl8198C_addv6Route(ipAddr,prefix_len,nextHop,ifName,needAddIntoHW,isDefault);
	spin_unlock_irqrestore(&routev6_spinlock,flags);	
	
	return retval;
}
/*
@func int32 | rtl8198C_delv6Route |delete a route entry.
@parm struct in6_addr | ipAddr | ipAddress.
@parm int | prefix_len | prefix length.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@rvalue RTL_EENTRYNOTFOUND | not found the entry.
@comm	
*/
int32 rtl8198C_delv6Route(struct in6_addr ipAddr, int prefix_len)
{

	int32 retval = 0;
	unsigned long flags;	

	spin_lock_irqsave(&routev6_spinlock,flags);
	retval = _rtl8198C_delv6Route(ipAddr,prefix_len);
	spin_unlock_irqrestore(&routev6_spinlock,flags);

	return retval;

}

int32 rtl8198C_syncv6RouteToAsic(void)
{
	return (_rtl8198C_arrangev6Route(rtl8198C_v6route_inusedHead, 0));
}

extern int rtl_addAclForDIPIsGIPTrap(char *netif, struct in6_addr *ipAddr);
extern int rtl_delAclForDIPIsGIPTrap(char *netif, struct in6_addr *ipAddr);
static int rtl8685_inet6addr_event(struct notifier_block *this, unsigned long ev,
                                void *ptr)
{
		int type;
        struct inet6_ifaddr *ifa = (struct inet6_ifaddr *)ptr;
		type = ipv6_addr_type(&ifa->addr);
		
		if((type & (IPV6_ADDR_MULTICAST|IPV6_ADDR_LINKLOCAL|IPV6_ADDR_LOOPBACK))!=0)
			return NOTIFY_STOP_MASK;

        switch (ev) {
	        case NETDEV_UP:
			//printk("[NETDEV LINKUP]dev:%s addr:%pI6/%d gw:%pI6 link up!\n",ifa->idev->dev->name,ifa->addr.s6_addr32,ifa->prefix_len,rt->rt6i_gateway.s6_addr32);
			rtl_addAclForDIPIsGIPTrap(ifa->idev->dev->name,&ifa->addr);
			break;
	        case NETDEV_DOWN:
			printk("[NETDEV LINKDOWN]dev:%s addr:%pI6/%d link down!\n",ifa->idev->dev->name,ifa->addr.s6_addr32,ifa->prefix_len);
			rtl_delAclForDIPIsGIPTrap(ifa->idev->dev->name,&ifa->addr);
			break;
        }

        return NOTIFY_DONE;
}

static struct notifier_block rtl8685_inet6addr_notifier = {
        .notifier_call = rtl8685_inet6addr_event,
};

/*
@func int32 | rtl8198C_initv6RouteTable |initialize route tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl8198C_initv6RouteTable(void)
{
	int32 i;
	rtl8198C_v6route_t *rt;
	rtl8198C_v6route_freeHead = NULL;
	rtl8198C_v6route_inusedHead = NULL;

	/*malloc buffer*/
	TBL_MEM_ALLOC(rt, rtl8198C_v6route_t, RT_DRV_ENTRY_NUM);	
	memset(rt,0,sizeof(rtl8198C_v6route_t)*RT_DRV_ENTRY_NUM);
	for(i = 0; i < V6RT_DRV_ENTRY_NUM; i++)
	{
		rt[i].next = rtl8198C_v6route_freeHead;
		rtl8198C_v6route_freeHead = &rt[i];		
	}

	/* Register notifier for inet6 address additions/deletions. */
	register_inet6addr_notifier(&rtl8685_inet6addr_notifier);

	return SUCCESS;	
}

/*
@func int32 | rtl8198C_reinitv6RouteTable |reinitialize route tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl8198C_reinitv6RouteTable(void)
{
	rtl8198C_v6route_t *rt;

	rt = rtl8198C_v6route_inusedHead;
	while(rt && rt->asicIdx != V6RT_ASIC_ENTRY_NUM -1)
	{
		_rtl8198C_delv6Route(rt->ipAddr,rt->prefix_len);
		rt = rtl8198C_v6route_inusedHead;
	}

	/*delete the last route*/
	rt = rtl8198C_v6route_inusedHead;
	if(rt)
	{
		/*remove from inused list...*/		
		_rtl8198C_delv6RouteFromInusedList(rt);

		/*add to free list*/
		memset(rt,0,sizeof(rtl8198C_v6route_t));
		rt->next = rtl8198C_v6route_freeHead;
		rtl8198C_v6route_freeHead = rt;
	}

	return SUCCESS;
}
/* DSLite */
#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
rtl_xdsl_dslite_t * rtl_xdsl_getDSLiteList(void)
{
	return rtl_xdsl_dslite_inusedHead;
}

#if 0
static void _rtl_xdsl_dslite_show(rtl_xdsl_dslite_t* sw_entry)
{
	DBG_8198Cv6Route_PRK("[%d]  remote:%pI6 local:%pI6\n",
		sw_entry->asicIdx,sw_entry->remote.s6_addr32,sw_entry->local.s6_addr32);
}

static void _rtl_xdsl_dslite_showAll(void)
{	
	rtl_xdsl_dslite_t* entry = rtl_xdsl_dslite_inusedHead;

	while (entry)
	{
		_rtl_xdsl_dslite_show(entry);	
		entry = entry->next;
	}
}
#endif

static int _rtl_xdsl_addDSLite(char *tunnelName, struct in6_addr *remote, struct in6_addr *local, char *ifName)
{
	rtl8198C_tblAsicDrv_DSLiteParam_t asic_entry;
	int retval = FAILED;
	rtl_xdsl_dslite_t *dslp,*entry,*fore_dslite;

	DBG_8198Cv6Route_PRK("Enter %s, dev:%s remote:%pI6 local:%pI6 @ %d\n",__FUNCTION__,ifName,remote->s6_addr32,local->s6_addr32,__LINE__);

	fore_dslite = NULL;

	dslp = rtl_xdsl_dslite_freeHead;

	if(dslp == NULL)
	{
		printk("There is no free dslite entry! Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}
	else
	{
		rtl_xdsl_dslite_freeHead = dslp->next;
	}

	memset(dslp,0,sizeof(rtl_xdsl_dslite_t));
	dslp->valid = 1;
	strcpy(dslp->tunnelName,tunnelName);
	strcpy(dslp->ifName,ifName);
	ipv6_addr_set(&dslp->remote,remote->s6_addr32[0],remote->s6_addr32[1],remote->s6_addr32[2],remote->s6_addr32[3]);
	ipv6_addr_set(&dslp->local,local->s6_addr32[0],local->s6_addr32[1],local->s6_addr32[2],local->s6_addr32[3]);

	entry = rtl_xdsl_dslite_inusedHead;

	/*find the right position...*/
	while(entry)
	{
		//Duplicate check
		if(!ipv6_addr_cmp(&entry->remote,remote) && !ipv6_addr_cmp(&entry->local,local))
			return FAILED;

		fore_dslite = entry;
		entry = entry->next;
	}

	/*insert this rule after insert_entry*/
	if(fore_dslite)
	{
		dslp->next = fore_dslite->next;
		fore_dslite->next = dslp;
		dslp->asicIdx = fore_dslite->asicIdx+1;
	}
	else		
	{
		/*insert head...*/
		dslp->next = rtl_xdsl_dslite_inusedHead;		
		rtl_xdsl_dslite_inusedHead = dslp;
		dslp->asicIdx = 0;
	}

	/* Add DSLite entry */
	memset(&asic_entry,0,sizeof(asic_entry));
	ipv6_addr_set(&asic_entry.ipAFTR,remote->s6_addr32[0],remote->s6_addr32[1],remote->s6_addr32[2],remote->s6_addr32[3]);
	ipv6_addr_set(&asic_entry.hostIP,local->s6_addr32[0],local->s6_addr32[1],local->s6_addr32[2],local->s6_addr32[3]);
	asic_entry.valid = 1;
	asic_entry.hostIPMaskNum = 64;
	asic_entry.ipMaskAFTRNum = 64;
	asic_entry.dslMtu = 1460;
	retval = rtl8198C_setAsicDSLite(dslp->asicIdx, &asic_entry);

	return retval;
}

static int _rtl_xdsl_delDSLite(char *tunnelName)
{
	int retval = 0;
	rtl_xdsl_dslite_t *entry = NULL, *fore_dslite;
	rtl8198C_tblAsicDrv_DSLiteParam_t asic_entry;
	int found = 0;

	DBG_8198Cv6Route_PRK("Enter %s, tunnel:%s \n",__FUNCTION__,tunnelName);
 
	if(rtl_xdsl_dslite_inusedHead == NULL)
		DBG_8198Cv6Route_PRK("There is no used entries... Leave %s @ %d \n",__func__,__LINE__);

	/*remove from inused list...*/		
	entry = rtl_xdsl_dslite_inusedHead;
	while(entry)
	{
		if(!strcmp(tunnelName,entry->tunnelName))
		{
			found = 1;
			break;
		}

		fore_dslite = entry;		
		entry = entry->next;
	}

	if(found)
	{
		DBG_8198Cv6Route_PRK("tunnel:%s is found. Delete it.\n",entry->tunnelName);
		/*fore_dslite == NULL means delete list head*/
		if(fore_dslite == NULL)
		{
			rtl_xdsl_dslite_inusedHead = entry->next;
		}
		else
		{
			fore_dslite->next = entry->next;
		}


		/* Delete hardware DSLite entry */
		memset(&asic_entry,0,sizeof(asic_entry));
		retval = rtl8198C_setAsicDSLite(entry->asicIdx, &asic_entry);

		/*add to free list*/
		memset(entry,0,sizeof(rtl865x_route_t));
		entry->next = rtl_xdsl_dslite_freeHead;
		rtl_xdsl_dslite_freeHead = entry;
		retval = SUCCESS;		
	}
	
	DBG_8198Cv6Route_PRK("Leave %s \n",__func__);
	
	return retval;
}

/*
@func int32 | rtl_xdsl_addDSLite |add a DSLite entry.
@parm char * | tunnelName | tunnel device name.
@parm struct in6_addr | remote | remote ip address.
@parm struct in6_addr | local | local ip address.
@parm char * | ifName | net device name.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm
*/
int rtl_xdsl_addDSLite(char *tunnelName, struct in6_addr *remote, struct in6_addr *local, char *ifName)
{
	int32 retval = 0;
	unsigned long flags;	
	
	spin_lock_irqsave(&dslite_spinlock,flags);
	retval = _rtl_xdsl_addDSLite(tunnelName,remote,local,ifName);
	spin_unlock_irqrestore(&dslite_spinlock,flags);	
	
	return retval;
}
/*
@func int32 | rtl_xdsl_delDSLite |delete a DSLite entry.
@parm char * | tunnelName | tunnel device name.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@rvalue RTL_EENTRYNOTFOUND | not found the entry.
@comm	
*/
int rtl_xdsl_delDSLite(char *tunnelName)
{

	int32 retval = 0;
	unsigned long flags;	

	spin_lock_irqsave(&dslite_spinlock,flags);
	retval = _rtl_xdsl_delDSLite(tunnelName);
	spin_unlock_irqrestore(&dslite_spinlock,flags);

	return retval;
}

/*
@func int32 | rtl_xdsl_initDSLiteTable |initialize DSLite tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl_xdsl_initDSLiteTable(void)
{
	int32 i;
	rtl_xdsl_dslite_t *dsliteTbl;
	rtl_xdsl_dslite_freeHead = NULL;
	rtl_xdsl_dslite_inusedHead = NULL;

	/*malloc buffer*/
	TBL_MEM_ALLOC(dsliteTbl, rtl_xdsl_dslite_t, DSLITE_DRV_ENTRY_NUM);	
	memset(dsliteTbl,0,sizeof(rtl_xdsl_dslite_t)*DSLITE_DRV_ENTRY_NUM);
	for(i = 0; i < DSLITE_DRV_ENTRY_NUM; i++)
	{
		dsliteTbl[i].next = rtl_xdsl_dslite_freeHead;
		rtl_xdsl_dslite_freeHead = &dsliteTbl[i];		
	}

	return SUCCESS;	
}

/*
@func int32 | rtl_xdsl_reinitDSLiteTable |reinitialize DSLite tabel.
@rvalue SUCCESS | success.
@rvalue FAILED | failed.
@comm	
*/
int32 rtl_xdsl_reinitDSLiteTable(void)
{
	rtl_xdsl_dslite_t *dslp;
	rtl8198C_tblAsicDrv_DSLiteParam_t asic_entry;

	dslp = rtl_xdsl_dslite_inusedHead;
	while(dslp && dslp->asicIdx != DSLITE_ASIC_ENTRY_NUM -1)
	{
		_rtl_xdsl_delDSLite(dslp->tunnelName);
		dslp = rtl_xdsl_dslite_inusedHead;
	}

	/*delete the last route*/
	if(dslp)
	{
		/*remove from inused list...*/
		memset(&asic_entry,0,sizeof(asic_entry));		
		rtl8198C_setAsicDSLite(dslp->asicIdx, &asic_entry);

		/*add to free list*/
		memset(dslp,0,sizeof(rtl_xdsl_dslite_t));
		dslp->next = rtl_xdsl_dslite_freeHead;
		rtl_xdsl_dslite_freeHead = dslp;
	}

	return SUCCESS;
}
#endif
#endif

#endif
