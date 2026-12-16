
/*      @doc RTL_LAYEREDDRV_API

        @module rtl865x_arp.c - RTL865x Home gateway controller Layered driver API documentation       |
        This document explains the API interface of the table driver module. Functions with rtl865x prefix
        are external functions.
        @normal Hyking Liu (Hyking_liu@realsil.com.cn) <date>

        Copyright <cp>2008 Realtek<tm> Semiconductor Cooperation, All Rights Reserved.

        @head3 List of Symbols |
        Here is a list of all functions and variables in this module.
        
        @index | RTL_LAYEREDDRV_API
*/

#include <net/rtl/rtl_types.h>
#include "common/rtl_errno.h"

#include "common/mbuf.h"
//#include "assert.h"

//#include "rtl865xc_swNic.h"
#ifdef CONFIG_RTL_LAYERED_ASIC_DRIVER
#include "AsicDriver/rtl865x_asicCom.h"
#include "AsicDriver/rtl865x_asicL2.h"
#include "AsicDriver/rtl865x_asicL3.h"
#else
#include "rtl865xC_tblAsicDrv.h"
#include "common/rtl8651_aclLocal.h"
#endif

#include "AsicDriver/rtl865x_hwPatch.h"		/* define for chip related spec */

#include "common/rtl865x_eventMgr.h"

#include "common/rtl865x_vlan.h"
#include <net/rtl/rtl865x_netif.h>
#include "common/rtl865x_netif_local.h"

#include "l2Driver/rtl865x_fdb.h"


#include "rtl865x_ppp_local.h"
#include "rtl865x_route.h"
#include "rtl865x_arp.h"
#include <linux/etherdevice.h>

#include <net/neighbour.h> 
#include <net/netevent.h>

DEFINE_SPINLOCK(arp_lock);
static struct list_head rtl865x_swARP_listHead;
static struct timer_list rtl865x_swARP_waitL2addr_timer;

#include <net/rtl/rtl_glue.h>
#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
#include <net/ipv6.h>
static struct list_head rtl8198C_swv6Neigh_listHead;
static struct timer_list rtl8198C_swv6Neigh_waitL2addr_timer;
static struct rtl8198C_v6Neigh_table v6NeighTables; /* hw_arp table */
//static int32 rtl8198C_v6Neigh_hash(struct in6_addr ip, uint32 *index);
#endif

static int32 rtl865x_arp_hash(ipaddr_t ip, uint32 *index);




static struct rtl865x_arp_table arpTables; /* hw_arp table */



static int32 rtl865x_arp_hash(ipaddr_t ip, uint32 *index)
{
	rtl865x_route_t rt_entry,*route;
	uint32 arpIndex;

	route = &rt_entry;	
	memset(route,0,sizeof(rtl865x_route_t));
	
	if (rtl865x_getRouteEntry(ip, route) != SUCCESS)
	{
		DBG_8676ARP_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}
	
	if((route->valid!=1) || (route->process!=RT_ARP) ||(route->dstNetif==NULL))
	{
		DBG_8676ARP_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}

	arpIndex=((route->un.arp.arpsta)+(ip&~route->ipMask));
	if(arpIndex>=RTL8651_ARPTBL_SIZE)
	{
		DBG_8676ARP_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}
	*index=arpIndex;
	return SUCCESS;
}


/*
	FUNC  : rtl865x_getArpMapping()
	USAGE : input IP , it will give you the corresponding MAC addr if existes

	Note: it is based on sw_arp database, we do not care whether the MAC addr exised in hw_l2
*/
int32 rtl865x_getArpMapping(ipaddr_t ip, rtl865x_arpMapping_entry_t * arp_mapping)
{
	rtl865x_swARP_t* swARP_entry;

	if(arp_mapping==NULL)
	{
		DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		return FAILED;
	}

	list_for_each_entry(swARP_entry,&rtl865x_swARP_listHead,entry)
	{
		if(swARP_entry->mapping.ip == ip)
		{
			memset(arp_mapping, 0, sizeof(rtl865x_arpMapping_entry_t));
			memcpy(arp_mapping,&(swARP_entry->mapping),sizeof(rtl865x_arpMapping_entry_t));
			return SUCCESS;
		}
	}
	
	DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
	return FAILED;
}



static void rtl865x_dump_swArp(rtl865x_swARP_t* swARP_entry)
{
	if(swARP_entry)
	{
		DBG_8676ARP_PRK("ip:%pI4   \tmac:%02X:%02X:%02X:%02X:%02X:%02X  \tNeed in ASIC:%s   "
			,&(swARP_entry->mapping.ip)
			,swARP_entry->mapping.mac.octet[0],swARP_entry->mapping.mac.octet[1],swARP_entry->mapping.mac.octet[2]
			,swARP_entry->mapping.mac.octet[3],swARP_entry->mapping.mac.octet[4],swARP_entry->mapping.mac.octet[5]
			,swARP_entry->need_in_asic?"Y":"N");

		if(swARP_entry->need_in_asic)
		{
			DBG_8676ARP_PRK("Associate to MACaddr:%s",swARP_entry->associate_to_macaddr?"Y":"N");
		}

		DBG_8676ARP_PRK("\n");
	}
}

void rtl865x_dumpAll_swArp(void)
{
	rtl865x_swARP_t* swARP_entry;

	list_for_each_entry(swARP_entry,&rtl865x_swARP_listHead,entry)
	{
		rtl865x_dump_swArp(swARP_entry);
	}
}


/*
	FUNC : _rtl865x_addHwArp()
	USAGE: help swARP_entry write into hw asic table if need
*/
static int32 _rtl865x_addHwArp(rtl865x_swARP_t* swARP_entry)
{
	int fid;

	if(!swARP_entry)
	{
		DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);	
		return FAILED;
	}

	#ifdef DBG_8676ARP
	DBG_8676ARP_PRK("Enter %s @ %d: ",__func__,__LINE__);
	rtl865x_dump_swArp(swARP_entry);
	#endif

	/* step1. sanity check */
	if(!swARP_entry->need_in_asic)
	{
		DBG_8676ARP_PRK("Leave %s  @ %d (need not add into asic_arp)\n",__func__,__LINE__);	
		return SUCCESS;
	}
	else if(swARP_entry->associate_to_macaddr)
	{
		DBG_8676ARP_PRK("Leave %s  @ %d (has already associate to macaddr)\n",__func__,__LINE__);	
		return SUCCESS;
	}

	/* Step2. check whether the mac addr existes in hw_l2 */
	for(fid=0;fid<RTL865X_FDB_NUMBER;fid++)
	{
		uint32 column;
		uint32 hash;
		rtl865x_tblAsicDrv_l2Param_t fdbEntry;
		rtl865x_tblAsicDrv_arpParam_t asicArpEntry;

		#ifndef CONFIG_RTL_IVL_SUPPORT
		if(fid != RTL_LAN_FID)
			continue;
		#endif

		if(rtl865x_Lookup_fdb_entry(fid, &(swARP_entry->mapping.mac), FDB_STATIC|FDB_DYNAMIC, &column,&fdbEntry) != SUCCESS)
		{	
			continue;
		}
		if(fdbEntry.memberPortMask & RTL_WANPORT_MASK)
		{
			DBG_8676ARP_PRK("Leave %s @ %d (l2(%pM) on WAN port(0x%x))\n",__func__,__LINE__,swARP_entry->mapping.mac.octet,fdbEntry.memberPortMask);
			return FAILED;
		}

		/*update or reflesh arp mapping*/
		asicArpEntry.nextHopColumn 	= column;			
		asicArpEntry.aging    		= 300;
	 	asicArpEntry.nextHopRow=rtl865x_getHWL2Index(&(swARP_entry->mapping.mac), fid);

		if(rtl865x_arp_hash(swARP_entry->mapping.ip, &hash)==FAILED)
		{
			DBG_8676ARP_PRK("Leave %s @ %d (arp hash failed)\n",__func__,__LINE__);
			return FAILED;
		}

		rtl8651_setAsicArp(hash, &asicArpEntry);
		rtl865x_refleshHWL2Table(&(swARP_entry->mapping.mac), FDB_DYNAMIC|FDB_STATIC,fid);

		swARP_entry->associate_to_macaddr = 1;
		return SUCCESS;
	}


	DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d (cannot find mac in hw_l2)\n",__func__,__LINE__);	
	return FAILED;

}

/*
	FUNC : _rtl865x_addHwArp()
	USAGE: help swARP_entry delete hw asic table if need
*/
static int32 _rtl865x_delHwArp(rtl865x_swARP_t* swARP_entry)
{

	uint32 hash;
	
	if(!swARP_entry)
	{
		DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);	
		return FAILED;
	}

	#ifdef DBG_8676ARP
	DBG_8676ARP_PRK("Enter %s\n",__func__);
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ARP)
	{
	printk("================================");
	rtl865x_dump_swArp(swARP_entry);
	//dump_stack();
	printk("================================");
	}
	#endif

	/* step1. sanity check */
	if(!swARP_entry->need_in_asic)
	{
		DBG_8676ARP_PRK("Leave %s  @ %d (need not maintain asic_arp)\n",__func__,__LINE__);	
		return SUCCESS;
	}
	else if(!swARP_entry->associate_to_macaddr)
	{
		DBG_8676ARP_PRK("Leave %s  @ %d (has already disassociate to macaddr)\n",__func__,__LINE__);	
		return SUCCESS;
	}

	/* step2. delete hw_arp */
	if(rtl865x_arp_hash(swARP_entry->mapping.ip, &hash)==FAILED)
	{
		DBG_8676ARP_PRK("Leave %s @ %d (arp hash failed)\n",__func__,__LINE__);
		return FAILED;
	}

	
	rtl8651_delAsicArp(hash);
	swARP_entry->associate_to_macaddr = 0;
	return SUCCESS;
}

static void __rtl865x_delArp(rtl865x_swARP_t* swARP_entry)
{
	if(swARP_entry)
	{
		rtl865x_raiseEvent(EVENT_DEL_ARP,(void *)(&swARP_entry->mapping));

		#ifdef DBG_8676ARP
		DBG_8676ARP_PRK("Enter %s :",__func__);
		rtl865x_dump_swArp(swARP_entry);
		#endif
				
		if(swARP_entry->need_in_asic)
			_rtl865x_delHwArp(swARP_entry);

		list_del(&swARP_entry->entry);
		kfree(swARP_entry);
	}
}

int32 _rtl865x_delArp(ipaddr_t ip)
{

	rtl865x_swARP_t* swARP_entry=NULL;
	rtl865x_swARP_t* swARP_entry_next;
#if defined(CONFIG_XDSL_NEW_HWNAT_DRIVER)
		return FAILED;
#endif
	DBG_8676ARP_PRK("Enter %s (ip=%pI4)\n",__func__,&(ip));
	


	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl865x_swARP_listHead,entry)
	{
		if(swARP_entry->mapping.ip == ip)
		{			
			DBG_8676ARP_PRK("(%s) we find out !\n",__func__);

			__rtl865x_delArp(swARP_entry);
			
			break;
		}
	}

	return SUCCESS;
	
}

int32 rtl865x_delArp(ipaddr_t ip)
{
	int32 retval = FAILED;
	unsigned long flags;

	spin_lock_irqsave(&arp_lock,flags);
	retval = _rtl865x_delArp(ip);
	spin_unlock_irqrestore(&arp_lock,flags);
	return retval;
}

void rtl_delArpByAssociatedMac(const unsigned char *addr)
{
	rtl865x_swARP_t* swARP_entry=NULL;

	list_for_each_entry(swARP_entry,&rtl865x_swARP_listHead,entry)
	{
		if(!memcmp(&swARP_entry->mapping.mac.octet[0],addr,ETH_ALEN))
		{
			DBG_8676ARP_PRK("Delete arp ip:%pI4 mac:%pM @ %s %d\n", &swARP_entry->mapping.ip, &swARP_entry->mapping.mac.octet[0], __func__, __LINE__);
			_rtl865x_delHwArp(swARP_entry);
			swARP_entry->need_in_asic = 0;
			break;
		}
	}
}

int32 _rtl865x_addArp(ipaddr_t ip, ether_addr_t * mac)
{

	rtl865x_swARP_t* swARP_entry=NULL;
	rtl865x_route_t rt_entry;

#if defined(CONFIG_XDSL_NEW_HWNAT_DRIVER)
	return FAILED;
#endif
	DBG_8676ARP_PRK("Enter %s (ip=%pI4   mac:%02X:%02X:%02X:%02X:%02X:%02X)\n",__func__
		,&(ip),mac->octet[0],mac->octet[1],mac->octet[2],mac->octet[3],mac->octet[4],mac->octet[5]);

	/* Step1. sanity check */
	if((ip==0) ||(mac==NULL))
	{
		DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}

	/* Step2. check whether this ip existed in sw_l3 */
	if (rtl865x_getRouteEntry(ip, &rt_entry) != SUCCESS)
	{
		DBG_8676ARP_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}

	/* Step3. delete the existed sw_arp */
	list_for_each_entry(swARP_entry,&rtl865x_swARP_listHead,entry)
	{
		if(swARP_entry->mapping.ip == ip)
		{	
			__rtl865x_delArp(swARP_entry);
			break;
		}		
	}

	/* Step4. create new sw_arp entrt if need  */
	swARP_entry = kmalloc(sizeof(rtl865x_swARP_t), GFP_ATOMIC);
		
	swARP_entry->mapping.ip 			= ip;
	memcpy(&(swARP_entry->mapping.mac),mac, ETHER_ADDR_LEN);
	swARP_entry->associate_to_macaddr	= 0;

	if( rt_entry.valid==1 && rt_entry.process==RT_ARP && rt_entry.dstNetif !=NULL && rt_entry.needInAsic  )
	{	
		DBG_8676ARP_PRK("(%s %d)it need in hw_arp\n",__func__,__LINE__);		
		swARP_entry->need_in_asic = 1;			
	}
	else
	{
		DBG_8676ARP_PRK("(%s %d)need not in hw_arp\n",__func__,__LINE__);
		swARP_entry->need_in_asic = 0;
	}

	INIT_LIST_HEAD(&swARP_entry->entry);			
	list_add_tail(&swARP_entry->entry,&rtl865x_swARP_listHead);
	


	#ifdef DBG_8676ARP
	DBG_8676ARP_PRK("(%s,%d)swARP_entry:",__func__,__LINE__);
	rtl865x_dump_swArp(swARP_entry);
	#endif

	/* step5. set hw_arp if need */
	if(swARP_entry->need_in_asic)
	{
		if(_rtl865x_addHwArp(swARP_entry)!=SUCCESS)
		{
			DBG_8676ARP_PRK("(%s)add hwARP failed, raise the timer to wait this macaddr",__func__);
			mod_timer(&rtl865x_swARP_waitL2addr_timer, jiffies + 3*HZ );
		}
	}

	rtl865x_raiseEvent(EVENT_ADD_ARP,(void*)(&swARP_entry->mapping));	
	DBG_8676ARP_PRK("Leave %s @ %d with SUCCESS!!\n",__func__,__LINE__);
	return SUCCESS;

add_failed:
	if(swARP_entry)
		kfree(swARP_entry);

	return FAILED;

}

int32 rtl865x_addArp(ipaddr_t ip, ether_addr_t * mac)
{
	int32 retval = FAILED;
	unsigned long flags;

	spin_lock_irqsave(&arp_lock,flags);
	retval = _rtl865x_addArp(ip, mac);
	spin_unlock_irqrestore(&arp_lock,flags);
	return retval;
}


struct rtl865x_arp_table * rtl865x_getswARPTable(void)
{
	return &arpTables;
}


static int rtl865x_neigh_netevent(struct notifier_block *self, unsigned long event,
	void *ctx)
{
	//notify event by neigh_update_notify() in net/core/neighbour.c
	if (event == NETEVENT_NEIGH_UPDATE) {
		struct neighbour *neigh = ctx;
		u32 arp_ip = htonl(*((u32 *)neigh->primary_key));

		if (neigh->nud_state & NUD_VALID) {
			rtl865x_addArp(arp_ip, (void *)neigh->ha);
		}
		else{
			rtl865x_delArp(arp_ip);
		}	
	}
	return 0;
}

static struct notifier_block rtl865x_neigh_netevent_notifier = {
	.notifier_call = rtl865x_neigh_netevent
};

static void rtl865x_arp_waitL2addr_timer_callback(unsigned long data)
{
	rtl865x_swARP_t* swARP_entry;
	int there_are_L2addr_waiting_to_associate = 0;
	unsigned long flags;
	
	DBG_8676ARP_PRK("Enter %s\n",__func__);

	spin_lock_irqsave(&arp_lock,flags);
	list_for_each_entry(swARP_entry,&rtl865x_swARP_listHead,entry)
	{
		if(swARP_entry->need_in_asic && !swARP_entry->associate_to_macaddr)
		{
			DBG_8676ARP_PRK("(%s)check mac:%02X:%02X:%02X:%02X:%02X:%02X   (ip:%pI4)",__func__
				,swARP_entry->mapping.mac.octet[0],swARP_entry->mapping.mac.octet[1],swARP_entry->mapping.mac.octet[2]
				,swARP_entry->mapping.mac.octet[3],swARP_entry->mapping.mac.octet[4],swARP_entry->mapping.mac.octet[5]
				,&(swARP_entry->mapping.ip));

			if(_rtl865x_addHwArp(swARP_entry)!=SUCCESS)			
				there_are_L2addr_waiting_to_associate = 1;		
			
		}	
	}
	spin_unlock_irqrestore(&arp_lock,flags);
	if(there_are_L2addr_waiting_to_associate)
		mod_timer(&rtl865x_swARP_waitL2addr_timer, jiffies + 3*HZ );
	else
		del_timer(&rtl865x_swARP_waitL2addr_timer);
}

int32 rtl865x_arp_init(void)
{

	INIT_LIST_HEAD(&rtl865x_swARP_listHead);
	init_timer(&rtl865x_swARP_waitL2addr_timer);
	rtl865x_swARP_waitL2addr_timer.function = &rtl865x_arp_waitL2addr_timer_callback;
	

	register_netevent_notifier(&rtl865x_neigh_netevent_notifier);
	return SUCCESS;
}

int32 rtl865x_arp_reinit(void)
{
	rtl865x_swARP_t* swARP_entry=NULL;
	rtl865x_swARP_t* swARP_entry_next;

	unregister_netevent_notifier(&rtl865x_neigh_netevent_notifier);

	memset(arpTables.allocBitmap, 0, RTL8651_ARPTBL_Block_SIZE*sizeof(uint8));
	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl865x_swARP_listHead,entry)
	{
		__rtl865x_delArp(swARP_entry);
	}


	register_netevent_notifier(&rtl865x_neigh_netevent_notifier);


	return SUCCESS;
}

/* allocate hw arp table */
int32 rtl865x_arp_tbl_alloc(rtl865x_route_t *route)
{
	uint32 netSize, entry, bestSize=0, bestStartPos=0xffffffff;
	uint32 curSize, curStartPos;

	DBG_8676ARP_PRK("Enter %s\n",__func__);

	
	if(route==NULL)
	{
		DBG_8676ARP_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}
	
  	/* process definition(000: PPPoE, 001: L2, 010: ARP, 100: CPU, 101: NextHop, 110: Drop)*/
	if((route->process!=RT_ARP))
	{
		DBG_8676ARP_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}
	
	for(entry=0; entry<32; entry++)
	{
		if(route->ipMask & (1<<entry))	
			break;
	}

	if ((netSize = (1<<entry)) > 1) 
	{
		curStartPos = bestSize = curSize = 0;
		for(entry = 0; entry <= RTL8651_ARPTBL_Block_SIZE; entry++) 
		{
			if((entry == RTL8651_ARPTBL_Block_SIZE) || arpTables.allocBitmap[entry]) 
			{
				if(curSize > bestSize) 
				{
					bestStartPos = curStartPos;
					bestSize = curSize;
				}
				curStartPos = entry+1;
				curSize = 0;
			} else curSize++;
		}
	} 


	if (netSize>1 && ((bestSize<<3) >= netSize)) 
	{
		route->un.arp.arpsta= bestStartPos<<3;
		route->un.arp.arpend = (bestStartPos + (netSize>>3) - ((netSize&0x7)==0? 1: 0))<<3;
		for(entry=route->un.arp.arpsta>>3; entry<=route->un.arp.arpend>>3; entry++)
		{
			arpTables.allocBitmap[entry] = 1;
		}
		return SUCCESS;
	}

	DBG_8676ARP_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
	return FAILED;

}


/*
	FUNC  : rtl865x_arp_tbl_free()
	USAGE : release hw_arp table 

	Note. sw_arp still exists, because sw_arp is synced with kernel
*/
int32 rtl865x_arp_tbl_free(rtl865x_route_t *route)
{
	int32 i;
	rtl865x_swARP_t* swARP_entry=NULL;
	rtl865x_swARP_t* swARP_entry_next;

	DBG_8676ARP_PRK("Enter %s\n",__func__);
	
	if(route==NULL)
	{
		DBG_8676ARP_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}
	
	if((route->valid!=1) || (route->process!=RT_ARP) || (route->dstNetif==NULL) )
	{
		DBG_8676ARP_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	for(i=route->un.arp.arpsta>>3; i<=route->un.arp.arpend>>3; i++) 
	{
		arpTables.allocBitmap[i] = 0;
	}

	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl865x_swARP_listHead,entry)
	{
		if( ((swARP_entry->mapping.ip & route->ipMask) == (route->ipAddr & route->ipMask))
			&& swARP_entry->need_in_asic)
		{		
		
			DBG_8676ARP_PRK("(%s) we find out !\n",__func__);
			_rtl865x_delHwArp(swARP_entry);			
		
			break;
		}
	}
	
	return SUCCESS;
}

#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
uint32 rtl8198C_v6NeighIndex(uint64 hostId, int subnetIdx)
{
	/*
	ID[66:0]={SUBNET_IDX, HOSTID}
	ARPV6_IDX[0] = ID[0]   ID[6]   ID[12]	ID[18]	  D[24]    D[30]  ハ  D[36]   ID[42]   ID[48]	ID[54]	 ID[60]    D[66]
	ARPV6_IDX[1] = ID[1]   ID[7]   ID[13]	ID[19]	  D[25]    D[31]  ハ  D[37]   ID[43]   ID[49]	ID[55]	 ID[61]
	ARPV6_IDX[2] = ID[2]   ID[8]   ID[14]	ID[20]	  D[26]    D[32]  ハ  D[38]   ID[44]   ID[50]	ID[56]	 ID[62]
	ARPV6_IDX[3] = ID[3]   ID[9]   ID[15]	ID[21]	  D[27]    D[33]  ハ  D[39]   ID[45]   ID[51]	ID[57]	 ID[63]
	ARPV6_IDX[4] = ID[4]   ID[10]	ID[16]	 ID[22]    D[28]   D[34]  ハ  D[40]  ID[46]   ID[52]   ID[58]	ID[64]
	ARPV6_IDX[5] = ID[5]   ID[11]	ID[17]	 ID[23]    D[29]   D[35]  ハ  D[41]  ID[47]   ID[53]   ID[59]	ID[65]
	*/
    uint32 hash_idx ;
    static uint32 id[67];
    uint32 arp_hash[6];
    uint32 i;

    for(i=0; i<6; i++)
            arp_hash[i]=0;

    for(i=0;i<64;i++)
    	id[i] = (hostId>>i)&0x1;

	id[64] = (subnetIdx>>0)&0x1;
	id[65] = (subnetIdx>>1)&0x1;
	id[66] = (subnetIdx>>2)&0x1;

    arp_hash[0] = id[0] ^ id[6] ^ id[12] ^ id[18] ^ id[24] ^ id[30] ^ id[36] ^ id[42] ^ id[48] ^ id[54] ^ id[60] ^ id[66];
    arp_hash[1] = id[1] ^ id[7] ^ id[13] ^ id[19] ^ id[25] ^ id[31] ^ id[37] ^ id[43] ^ id[49] ^ id[55] ^ id[61];
    arp_hash[2] = id[2] ^ id[8] ^ id[14] ^ id[20] ^ id[26] ^ id[32] ^ id[38] ^ id[44] ^ id[50] ^ id[56] ^ id[62];
    arp_hash[3] = id[3] ^ id[9] ^ id[15] ^ id[21] ^ id[27] ^ id[33] ^ id[39] ^ id[45] ^ id[51] ^ id[57] ^ id[63];
    arp_hash[4] = id[4] ^ id[10] ^ id[16] ^ id[22] ^ id[28] ^ id[34] ^ id[40] ^ id[46] ^ id[52] ^ id[58] ^ id[64];
    arp_hash[5] = id[5] ^ id[11] ^ id[17] ^ id[23] ^ id[29] ^ id[35] ^ id[41] ^ id[47] ^ id[53] ^ id[59] ^ id[65];

    for(i=0; i<6; i++)
            arp_hash[i]=arp_hash[i] & (0x01);

    hash_idx=0;
	
	for(i=0; i<6; i++)
			hash_idx=hash_idx+(arp_hash[i]<<i);

	return hash_idx;
}

int32 rtl8198C_v6Neigh_hash(struct in6_addr ip, int subnetIdx, uint32 *index)
{
	rtl8198C_v6route_t rt_entry,*route;
	uint32 arpIndex;
	uint64 hostId;

	route = &rt_entry;	
	memset(route,0,sizeof(rtl8198C_v6route_t));
	
	if (rtl8198C_getv6RouteEntry(ip, route) != SUCCESS)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}
	
	if((route->valid!=1) || (route->process!=RT_ARP) ||(route->dstNetif==NULL))
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}

	memcpy(&hostId,&ip.s6_addr[8],sizeof(hostId));
	arpIndex=rtl8198C_v6NeighIndex(hostId,subnetIdx);
	if(arpIndex>=(RTL8198C_V6NEIGHTBL_SIZE>>2))
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return FAILED;
	}
	*index=arpIndex;
	return SUCCESS;
}

#if 0
/*
	FUNC  : rtl8198C_v6Neigh_tbl_free()
	USAGE : release hw_arp table 

	Note. sw_arp still exists, because sw_arp is synced with kernel
*/
int32 rtl8198C_v6Neigh_tbl_free(rtl8198C_v6route_t *route)
{
	int32 i;
	rtl8198C_swv6Neigh_t* swARP_entry=NULL;
	rtl8198C_swv6Neigh_t* swARP_entry_next;

	DBG_8198Cv6Neigh_PRK("Enter %s\n",__func__);
	
	if(route==NULL)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}
	
	if((route->valid!=1) || (route->process!=RT_ARP) || (route->dstNetif==NULL) )
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	for(i=0; i<RTL8198C_v6NeighTBL_Block_SIZE; i++) 
	{
		if(v6NeighTables.subnetIdx == route->un.subnetIdx)
			v6NeighTables.allocBitmap[i] = 0;
	}

	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl865x_swARP_listHead,entry)
	{
		if( ((swARP_entry->mapping.ip & route->ipMask) == (route->ipAddr & route->ipMask))
			&& swARP_entry->need_in_asic)
		{		
		
			DBG_8198Cv6Neigh_PRK("(%s) we find out !\n",__func__);
			_rtl865x_delHwArp(swARP_entry);			
		
			break;
		}
	}
	
	return SUCCESS;
}
#endif

/*
	FUNC : _rtl8198C_addHwv6Neigh()
	USAGE: help swARP_entry write into hw asic table if need
*/
static int32 _rtl8198C_addHwv6Neigh(rtl8198C_swv6Neigh_t* swARP_entry)
{
	int fid;

	if(!swARP_entry)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);	
		return FAILED;
	}

	#ifdef DBG_8676ARP
	DBG_8198Cv6Neigh_PRK("Enter %s : ",__func__);
	//rtl865x_dump_swArp(swARP_entry);
	#endif

	/* step1. sanity check */
	if(!swARP_entry->need_in_asic)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s  @ %d (need not add into asic_arp)\n",__func__,__LINE__);	
		return SUCCESS;
	}
	else if(swARP_entry->associate_to_macaddr)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s  @ %d (has already associate to macaddr)\n",__func__,__LINE__);	
		return SUCCESS;
	}

	/* Step2. check whether the mac addr existes in hw_l2 */
	for(fid=0;fid<RTL865X_FDB_NUMBER;fid++)
	{
		uint32 column;
		rtl865x_tblAsicDrv_l2Param_t fdbEntry;
		rtl8198C_tblAsicDrv_v6NeighParam_t asicArpEntry;

		#ifndef CONFIG_RTL_IVL_SUPPORT
		if(fid != RTL_LAN_FID)
			continue;
		#endif

		if(rtl865x_Lookup_fdb_entry(fid, &(swARP_entry->mapping.mac), FDB_STATIC|FDB_DYNAMIC, &column,&fdbEntry) != SUCCESS)
		{	
			continue;
		}

		/*update or reflesh arp mapping*/
		asicArpEntry.nextHopColumn 	= column;
#if 1
		asicArpEntry.age    		= 0x1f;
#else
		// ASIC will reset extension L2 bit while aging.
		asicArpEntry.age    		= 0;
#endif
	 	asicArpEntry.nextHopRow=rtl865x_getHWL2Index(&(swARP_entry->mapping.mac), fid);
		memcpy(&asicArpEntry.hostID,&swARP_entry->mapping.ip.s6_addr[8],sizeof(uint64));
		asicArpEntry.subnetIdx = swARP_entry->mapping.subnetIdx;

		rtl8198C_setAsicArp6(&asicArpEntry);
		rtl865x_refleshHWL2Table(&(swARP_entry->mapping.mac), FDB_DYNAMIC|FDB_STATIC,fid);

		swARP_entry->associate_to_macaddr = 1;
		return SUCCESS;
	}


	DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d (cannot find mac in hw_l2)\n",__func__,__LINE__);	
	return FAILED;

}

/*
	FUNC : _rtl8198C_addHwv6Neigh()
	USAGE: help swARP_entry delete hw asic table if need
*/
static int32 _rtl8198C_delHwv6Neigh(rtl8198C_swv6Neigh_t* swARP_entry)
{
	uint32 hash,way;

	DBG_8198Cv6Neigh_PRK("Enter %s @ %d\n",__func__,__LINE__);	
	if(!swARP_entry)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);	
		return FAILED;
	}

	#ifdef DBG_8676ARP
	DBG_8198Cv6Neigh_PRK("Enter %s\n",__func__);
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_ARP)
	{
		printk("================================");
		//	rtl865x_dump_swArp(swARP_entry);
		dump_stack();
		printk("================================");
	}
	#endif

	/* step1. sanity check */
	if(!swARP_entry->need_in_asic)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s  @ %d (need not maintain asic_arp)\n",__func__,__LINE__);	
		return SUCCESS;
	}
	else if(!swARP_entry->associate_to_macaddr)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s  @ %d (has already disassociate to macaddr)\n",__func__,__LINE__);	
		return SUCCESS;
	}

	if(rtl8198C_v6Neigh_hash(swARP_entry->mapping.ip, swARP_entry->mapping.subnetIdx, &hash)==FAILED)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d (arp hash failed)\n",__func__,__LINE__);
		return FAILED;
	}

	/* step2. Find specific entry */
	for(way=0;way<4;way++)
	{
		rtl8198C_tblAsicDrv_v6NeighParam_t arpp;
		int retval;
		memset(&arpp,0,sizeof(arpp));
		retval = rtl8198C_getAsicArp6((hash<<2)+way,&arpp);
		if(retval == SUCCESS)
		{
			if(!memcmp(&arpp.hostID,&swARP_entry->mapping.ip.s6_addr[8],sizeof(arpp.hostID)) &&
				arpp.subnetIdx == swARP_entry->mapping.subnetIdx)
				break;
		}
	}
	if(way==4)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d (I can't find H/W arp entry!)\n",__func__,__LINE__);
		return FAILED;
	}

	/* step3. delete hw_arp */
	rtl8198C_delAsicArp6((hash<<2)+way);
	swARP_entry->associate_to_macaddr = 0;
	return SUCCESS;
}


static void _rtl8198C_delv6Neigh(rtl8198C_swv6Neigh_t* swARP_entry)
{
	if(swARP_entry)
	{
		rtl865x_raiseEvent(EVENT_DEL_V6NEIGH,(void *)(&swARP_entry->mapping));

		#ifdef DBG_8676ARP
		DBG_8198Cv6Neigh_PRK("Enter %s :",__func__);
//		rtl865x_dump_swArp(swARP_entry);
		#endif
				
		if(swARP_entry->need_in_asic)
			_rtl8198C_delHwv6Neigh(swARP_entry);

		list_del(&swARP_entry->entry);
		kfree(swARP_entry);
	}
}

static int rtl8198C_v6Neigh_netevent(struct notifier_block *self, unsigned long event,
	void *ctx)
{
	//notify event by neigh_update_notify() in net/core/neighbour.c

	if (event == NETEVENT_NEIGH_UPDATE) {
		struct neighbour *neigh = ctx;
		
		struct in6_addr neigh_ip;;

		if(neigh->dev->ip6_ptr==NULL)
			return FAILED;

		memset(neigh_ip.s6_addr,0,16);
		memcpy(neigh_ip.s6_addr,neigh->primary_key,16);

		if (neigh->nud_state & NUD_VALID) {
			DBG_8198Cv6Neigh_PRK("Net EVENT trigger. ipv6:%pI6 mac:%pM @ %s %d\n",neigh_ip.s6_addr32,(unsigned char *)neigh->ha,__func__,__LINE__);
			rtl8198C_addv6Neigh(neigh_ip, (void *)neigh->ha);
		}
		else{
			rtl8198C_delv6Neigh(neigh_ip);
		}	
	}
	return 0;
}

static struct notifier_block rtl8198C_v6Neigh_netevent_notifier = {
	.notifier_call = rtl8198C_v6Neigh_netevent
};

int32 rtl8198C_getv6NeighMapping(struct in6_addr ip, rtl8198C_v6NeighMapping_entry_t * arp_mapping)
{
	rtl8198C_swv6Neigh_t* swARP_entry;

	if(arp_mapping==NULL)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		return FAILED;
	}

	list_for_each_entry(swARP_entry,&rtl8198C_swv6Neigh_listHead,entry)
	{
		if(ipv6_addr_equal(&swARP_entry->mapping.ip,&ip))
		{
			memset(arp_mapping, 0, sizeof(rtl8198C_v6NeighMapping_entry_t));
			memcpy(arp_mapping,&(swARP_entry->mapping),sizeof(rtl8198C_v6NeighMapping_entry_t));
			return SUCCESS;
		}
	}
	
	DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
	return FAILED;
}

static void rtl8198C_v6Neigh_waitL2addr_timer_callback(unsigned long data)
{
	rtl8198C_swv6Neigh_t* swARP_entry;
	int there_are_L2addr_waiting_to_associate = 0;
	
	unsigned long flags;

	spin_lock_irqsave(&arp_lock,flags);
	DBG_8198Cv6Neigh_PRK("Enter %s\n",__func__);

	list_for_each_entry(swARP_entry,&rtl8198C_swv6Neigh_listHead,entry)
	{
		if(swARP_entry->need_in_asic && !swARP_entry->associate_to_macaddr)
		{
			DBG_8198Cv6Neigh_PRK("(%s)check mac:%02X:%02X:%02X:%02X:%02X:%02X   (ip:%pI4)",__func__
				,swARP_entry->mapping.mac.octet[0],swARP_entry->mapping.mac.octet[1],swARP_entry->mapping.mac.octet[2]
				,swARP_entry->mapping.mac.octet[3],swARP_entry->mapping.mac.octet[4],swARP_entry->mapping.mac.octet[5]
				,&(swARP_entry->mapping.ip));

			if(_rtl8198C_addHwv6Neigh(swARP_entry)!=SUCCESS)			
				there_are_L2addr_waiting_to_associate = 1;		
			
		}	
	}

	if(there_are_L2addr_waiting_to_associate)
		mod_timer(&rtl8198C_swv6Neigh_waitL2addr_timer, jiffies + 3*HZ );
	else
		del_timer(&rtl8198C_swv6Neigh_waitL2addr_timer);
	spin_unlock_irqrestore(&arp_lock,flags);
}

int32 rtl8198C_addv6Neigh(struct in6_addr ip, ether_addr_t * mac)
{

	rtl8198C_swv6Neigh_t* swARP_entry=NULL;
	rtl8198C_v6route_t rt_entry;

	DBG_8198Cv6Neigh_PRK("Enter %s (ip=%pI6   mac:%pM)\n",__func__
		,ip.s6_addr,mac->octet);

	memset(&rt_entry,0,sizeof(rtl8198C_v6route_t));
	/* Step1. sanity check */
	if(ipv6_addr_any(&ip) ||(mac==NULL))
	{
		DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}

	/* Step2. check whether this ip existed in sw_l3 */
	if (rtl8198C_getv6RouteEntry(ip, &rt_entry) != SUCCESS)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}

	/* Step3. delete the existed sw_arp */
	list_for_each_entry(swARP_entry,&rtl8198C_swv6Neigh_listHead,entry)
	{
		if(!ipv6_addr_cmp(&swARP_entry->mapping.ip,&ip))
		{	
			rtl8198C_delv6Neigh(ip);
			break;
		}		
	}

	/* Step4. create new sw_arp entrt if need  */
	swARP_entry = kmalloc(sizeof(rtl8198C_swv6Neigh_t), GFP_KERNEL);

	swARP_entry->mapping.subnetIdx = rt_entry.un.subnetIdx;
	ipv6_addr_set(&swARP_entry->mapping.ip,ip.s6_addr32[0],ip.s6_addr32[1],ip.s6_addr32[2],ip.s6_addr32[3]);
	memcpy(&(swARP_entry->mapping.mac),mac, ETHER_ADDR_LEN);
	swARP_entry->associate_to_macaddr	= 0;

	if( rt_entry.valid==1 && rt_entry.process==RT_ARP && rt_entry.dstNetif !=NULL && rt_entry.needInAsic  )
	{	
		DBG_8198Cv6Neigh_PRK("(%s %d)it need in hw_arp\n",__func__,__LINE__);		
		swARP_entry->need_in_asic = 1;			
	}
	else
	{
		DBG_8198Cv6Neigh_PRK("(%s %d)need not in hw_arp\n",__func__,__LINE__);
		swARP_entry->need_in_asic = 0;
	}

	INIT_LIST_HEAD(&swARP_entry->entry);			
	list_add_tail(&swARP_entry->entry,&rtl8198C_swv6Neigh_listHead);
	
	#ifdef DBG_8676ARP
	DBG_8198Cv6Neigh_PRK("(%s)swARP_entry:",__func__);
	//FIXME
//	rtl865x_dump_swArp(swARP_entry);
	#endif

	/* step5. set hw_arp if need */
	if(swARP_entry->need_in_asic)
	{
		if(_rtl8198C_addHwv6Neigh(swARP_entry)!=SUCCESS)
		{
			DBG_8198Cv6Neigh_PRK("(%s)add hwARP failed, raise the timer to wait this macaddr",__func__);
			mod_timer(&rtl8198C_swv6Neigh_waitL2addr_timer, jiffies + 3*HZ );
		}
	}

	rtl865x_raiseEvent(EVENT_ADD_V6NEIGH,(void*)(&swARP_entry->mapping));	
	DBG_8198Cv6Neigh_PRK("Leave %s @ %d with SUCCESS!!\n",__func__,__LINE__);
	return SUCCESS;

add_failed:
	if(swARP_entry)
		kfree(swARP_entry);

	return FAILED;

}

int32 rtl8198C_delv6Neigh(struct in6_addr ip)
{

	rtl8198C_swv6Neigh_t* swARP_entry=NULL;
	rtl8198C_swv6Neigh_t* swARP_entry_next;

	DBG_8198Cv6Neigh_PRK("Enter %s (ip=%04x:%04x:%04x:%04x:%04x:%04x:%04x:%04x)\n",__func__,NIP6(ip));
	
	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl8198C_swv6Neigh_listHead,entry)
	{
		if(swARP_entry && !ipv6_addr_cmp(&swARP_entry->mapping.ip,&ip))
		{			
			DBG_8198Cv6Neigh_PRK("(%s) we find out !\n",__func__);

			_rtl8198C_delv6Neigh(swARP_entry);
			
			break;
		}
	}

	return SUCCESS;
	
}

int32 rtl8198C_v6Neigh_init(void)
{

	INIT_LIST_HEAD(&rtl8198C_swv6Neigh_listHead);
	init_timer(&rtl8198C_swv6Neigh_waitL2addr_timer);
	rtl8198C_swv6Neigh_waitL2addr_timer.function = &rtl8198C_v6Neigh_waitL2addr_timer_callback;
	
	register_netevent_notifier(&rtl8198C_v6Neigh_netevent_notifier);
	return SUCCESS;
}

int32 rtl8198C_v6Neigh_reinit(void)
{
	rtl8198C_swv6Neigh_t* swARP_entry=NULL;
	rtl8198C_swv6Neigh_t* swARP_entry_next;

	unregister_netevent_notifier(&rtl8198C_v6Neigh_netevent_notifier);

	memset(v6NeighTables.allocBitmap, 0, RTL8198C_V6NEIGHTBL_SIZE*sizeof(uint8));
	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl8198C_swv6Neigh_listHead,entry)
	{
		_rtl8198C_delv6Neigh(swARP_entry);
	}

	register_netevent_notifier(&rtl8198C_v6Neigh_netevent_notifier);

	return SUCCESS;
}

/*
	FUNC  : rtl8198C_v6Neigh_tbl_free()
	USAGE : release hw_neighbor table 

	Note. sw_arp still exists, because sw_arp is synced with kernel
*/
int32 rtl8198C_v6Neigh_tbl_free(rtl8198C_v6route_t *route)
{
	int32 i;
	rtl8198C_swv6Neigh_t* swARP_entry=NULL;
	rtl8198C_swv6Neigh_t* swARP_entry_next;

	DBG_8198Cv6Neigh_PRK("Enter %s\n",__func__);
	
	if(route==NULL)
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}
	
	if((route->valid!=1) || (route->process!=RT_ARP) || (route->dstNetif==NULL) )
	{
		DBG_8198Cv6Neigh_PRK("Leave %s @ %d with FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	for(i=0; i<RTL8198C_V6NEIGHTBL_Block_SIZE; i++) 
	{
		if(v6NeighTables.subnetIdx == route->un.subnetIdx)
			v6NeighTables.allocBitmap[i] = 0;
	}

	list_for_each_entry_safe(swARP_entry,swARP_entry_next,&rtl8198C_swv6Neigh_listHead,entry)
	{
		if(swARP_entry->mapping.subnetIdx == route->un.subnetIdx)
		{		
			DBG_8198Cv6Neigh_PRK("(%s) we find out !\n",__func__);
			_rtl8198C_delHwv6Neigh(swARP_entry);			
		
			break;
		}
	}
	
	return SUCCESS;
}


#endif

