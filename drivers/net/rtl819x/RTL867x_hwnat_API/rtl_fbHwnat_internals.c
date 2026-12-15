
#include "rtl_fbHwnat_internals.h"
#include <net/rtl/rtl865x_outputQueue.h>
#include <net/rtl/rtl865x_multicast.h>
#include <net/rtl/rtl865x_nat.h>

#include "../AsicDriver/rtl865x_asicCom.h"
#include "../common/rtl865x_vlan.h"
#include "../common/rtl_errno.h"
#include "../acl_control/rtl865x_acl_control.h"
#include "../AsicDriver/rtl865x_asicL2.h"
#include "../AsicDriver/rtl865x_asicL3.h"
#include "../AsicDriver/rtl865x_asicL4.h"
#include "../l2Driver/rtl865x_fdb.h"
#include "../l3Driver/rtl865x_route.h"
#include "../l3Driver/rtl865x_nexthop.h"
#include "../l3Driver/rtl865x_arp.h"
#include "../l3Driver/rtl865x_ip.h"
#include "../l4Driver/rtl865x_nat_local.h"

#define DBG_RTL865X_HWNAT
#ifdef DBG_RTL865X_HWNAT
#define DBG_RTL865X_HWNAT_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_HWACCAPI,"[RTL HW]",36,40,comment,##arg)
#else
#define DBG_RTL865X_HWNAT_PRK(format, args...)
#endif

static struct list_head rtl865x_hwnat_L2Unicast_hwacc_listhead;
static struct list_head rtl865x_hwnat_L34Unicast_hwacc_listhead;
static struct list_head rtl865x_hwnat_Multicast_hwacc_listhead;
static struct list_head rtl865x_hwnat_ipqos_listhead;
static struct list_head rtl865x_hwnat_v6Unicast_hwacc_listhead;

extern int    arpAgingTime;

static int RTL_FBHWNAT_LAN_BRIDGE_INCLUSIVE_WAN=0;
static int RTL_FBHWNAT_WAN_BRIDGE_INCLUSIVE_LAN=0;

int assert_eq(int func_return,int expect_return,const char *func,int line)
{
	if (func_return != expect_return) 
	{
		printk("\033[31;43m%s(%d): func_return=0x%x expect_return=0x%x, fail, so abort!\033[m\n",func, line,func_return,expect_return);
		printk("\033[1;33;41m");
		dump_stack();
		printk("\033[0m\n");
		
		return func_return; 
	}
	return 0;
}

#ifndef ASSERT_EQ
#define ASSERT_EQ(value1, value2) do { if(assert_eq((value1), (value2), __FUNCTION__,__LINE__)!=0) return value1; }while(0)
#endif

/************************
	Port setting 
************************/

/* physical port */
#define RTL865x_PHYSICAL_PORT_NUM 6  /* port 0~5 */

/* When switch operates on dump switch mode , we use extport8 as cpu port */
#define RTL865x_VIRTUAL_CPU_PORT	8

/* total number of switch ports (physical + virtual ) */
#define RTL865X_TOTAL_PORT_NUM	9  /* port 0~5 , ext. port 6~8 */

int rtl865x_hwnat_vlan_add(int vlanid, int vlan_member, int vlan_untag, int fid)
{
	int retval;

	
	DBG_RTL865X_HWNAT_PRK("Enter %s vid:%d mbr:0x%x untag:0x%x fid:%d (@ %d)\n",__func__,vlanid,vlan_member,vlan_untag,fid,__LINE__);

	/* add vlan table */	
	retval = rtl865x_addVlan(vlanid);
	if(retval != 0 && retval != RTL_EVLANALREADYEXISTS)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto failed_exit;
	}	

	if(rtl865x_addVlanPortMember(vlanid,vlan_member,vlan_untag)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_vlan;
	}

	if(rtl865x_setVlanFilterDatabase(vlanid,RTL_LAN_FID)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_vlan;
	}

	DBG_RTL865X_HWNAT_PRK("Success leave %s (@ %d)\n",__func__,__LINE__);

	return 0;
	
add_failed_del_vlan:
	rtl865x_delVlan(vlanid);
	
failed_exit:
	return -1;
}

/*******************************
**** PVID ***********************
*******************************/

static rtl865x_hwnat_pvid_entry_t	rtl865x_hwnat_pvid_array[RTL865X_TOTAL_PORT_NUM];

static void _rtl865x_hwnat_pvidarray_apply(void)
{
	int i;
	
	for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
	{
		rtl8651_setAsicPvid(i,rtl865x_hwnat_pvid_array[i].pvid);
	}
}

int rtl865x_hwnat_vlan_init(void)
{
	if(rtl865x_hwnat_vlan_add(RTL_LANVLANID,VLAN_MBR(VLANMBR_EXCLUDE_WANPORT),VLAN_MBR(VLANMBR_EXCLUDE_WANPORT),RTL_LAN_FID)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}	

	if(rtl865x_hwnat_vlan_add(RTL_WANVLANID,VLAN_MBR(VLANMBR_EXCLUDE_LANPORT),VLAN_MBR(VLANMBR_EXCLUDE_LANPORT),RTL_WAN_FID)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}	

	return 0;
}


int rtl865x_hwnat_pvidarray_init(void)
{
	int i;
	unsigned int pvid_array[RTL865X_TOTAL_PORT_NUM];

	memset(rtl865x_hwnat_pvid_array,0,sizeof(rtl865x_hwnat_pvid_array));		
	
	for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
	{
		if( (1<<i) & RTL_WANPORT_MASK )
		{
			rtl865x_hwnat_pvid_array[i].pvid		= RTL_WANVLANID;
			rtl865x_hwnat_pvid_array[i].ref_count	= 0;
		}
		else
		{
			rtl865x_hwnat_pvid_array[i].pvid		= RTL_LANVLANID;
			rtl865x_hwnat_pvid_array[i].ref_count	= 0;
		}

		pvid_array[i] = rtl865x_hwnat_pvid_array[i].pvid;
	}

	_rtl865x_hwnat_pvidarray_apply();

	if(rtl865x_aclconvert_change_pvid(pvid_array)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	return 0;
}

/*
	FUNC	: rtl865x_hwnat_pvidarray_ref()
	USAGE	: If L2 HWACC need to send a upstream packet "with vlan tag" ,   from a specific LAN port 		
				It needs to call this func to ref this mapping 
*/	
static int rtl865x_hwnat_pvidarray_ref(int port, int pvid)
{
	DBG_RTL865X_HWNAT_PRK("Enter %s (port:%d  pvid:%d)\n",__func__,port,pvid);

	if(port<0 || port>=RTL865X_TOTAL_PORT_NUM)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_hwnat_pvid_array[port].pvid != pvid)
	{
		if(rtl865x_hwnat_pvid_array[port].ref_count != 0)
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (port %d has been referd to pvid %d , refcnt=%d)\n"
				,__func__,__LINE__,port,rtl865x_hwnat_pvid_array[port].pvid,rtl865x_hwnat_pvid_array[port].ref_count);
			return -1;
		}
		else
		{		
			int i;
			unsigned int temp_pvid_array[RTL865X_TOTAL_PORT_NUM];
			for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
			{
				if(i==port)
					temp_pvid_array[i] = pvid;
				else
					temp_pvid_array[i] = rtl865x_hwnat_pvid_array[i].pvid;
			}

			if(rtl865x_aclconvert_change_pvid(temp_pvid_array)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}	
			rtl865x_hwnat_pvid_array[port].pvid = pvid;
		}
	}
	
	rtl865x_hwnat_pvid_array[port].ref_count++;
	_rtl865x_hwnat_pvidarray_apply();
	return 0;
}

static int rtl865x_hwnat_pvidarray_deref(int port, int pvid)
{
	DBG_RTL865X_HWNAT_PRK("Enter %s (port:%d  pvid:%d)\n",__func__,port,pvid);

	if(port<0 || port>=RTL865X_TOTAL_PORT_NUM)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_hwnat_pvid_array[port].pvid != pvid)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_hwnat_pvid_array[port].ref_count < 0)
	{	
		DBG_RTL865X_HWNAT_PRK("BUG !!  (%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	rtl865x_hwnat_pvid_array[port].ref_count--;
	if(rtl865x_hwnat_pvid_array[port].ref_count==0)
	{
		int pvid_change = 0;
		if( (1<<port) & RTL_WANPORT_MASK)
		{
			if(rtl865x_hwnat_pvid_array[port].pvid!=RTL_WANVLANID)
				pvid_change = 1;
			rtl865x_hwnat_pvid_array[port].pvid		= RTL_WANVLANID;		
		}
		else
		{
			if(rtl865x_hwnat_pvid_array[port].pvid!=RTL_LANVLANID)
				pvid_change = 1;
			rtl865x_hwnat_pvid_array[port].pvid		= RTL_LANVLANID;	
		}
		
		_rtl865x_hwnat_pvidarray_apply();	

		if(pvid_change)
		{
			int i;
			unsigned int temp_pvid_array[RTL865X_TOTAL_PORT_NUM];
			for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)			
				temp_pvid_array[i] = rtl865x_hwnat_pvid_array[i].pvid;			

			if(rtl865x_aclconvert_change_pvid(temp_pvid_array)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}
		}
	}

	return 0;
}

/********************************/
/*          L2                                      */
/********************************/

/*
	FUNC 	:  rtl865x_addL2Addr
	USAGE 	:  add a mac addr into asic L2 table manually

		skipPortMask : if we have found that this mac addr has been learned on these port , do not learn again !
*/
int rtl865x_addL2Addr(unsigned int fid,ether_addr_t * macAddr,unsigned int portMask,unsigned int skipPortMask)
{
	unsigned int rowIdx 			= 0;
	unsigned int colIdx 			= -1;
	unsigned int colIdx_candicate = -1;
	unsigned int retval = 0;
	int i;
	rtl865x_tblAsicDrv_l2Param_t L2buff;
	memset(&L2buff,0,sizeof(rtl865x_tblAsicDrv_l2Param_t));
	rowIdx = rtl8651_filterDbIndex(macAddr, fid);

	/* find colIdx */
	for(i=0; i<RTL8651_L2TBL_COLUMN; i++) 
	{
		retval = rtl8651_getAsicL2Table(rowIdx, i, &L2buff);		
		if ((retval)==0) /* if this mac addr is in use (static!=0 or age!=0 )*/
		{
			/*check whether mac address has been learned  to HW or not */
			if (memcmp(&(L2buff.macAddr), macAddr, 6)== 0)
			{
				if(L2buff.memberPortMask & skipPortMask)
					return 0; /* skip double learning */
				
				colIdx = i;
				break;
			}
		}
		else
		{
			if(colIdx_candicate==-1)
			{
				colIdx_candicate = i;
			}
		}
	}


	if(colIdx == -1)
	{
		if(colIdx_candicate != -1)
			colIdx = colIdx_candicate;
		else
		{		
			return -1;
		}
	}

	
	printk("(%s %d) (%2X:%2X:%2X:%2X:%2X:%2X   portMask:0x%X  skipPortMask:0x%X) \n",__func__,__LINE__
		,macAddr->octet[0],macAddr->octet[1],macAddr->octet[2],macAddr->octet[3],macAddr->octet[4],macAddr->octet[5],portMask,skipPortMask);

	return rtl8651_setAsicL2Table_Patch(
					rowIdx, 
					colIdx, 
					macAddr, 
					0, /* toCpu */
					0, /* SrcBlk */
					portMask, 
					arpAgingTime, 
					0, /* isStatic  */
					0, /*nexthp_flag  */
					fid,
					0); /* auth */
	
}

int rtl865x_get_hwl2_age(unsigned int fid,ether_addr_t * macAddr)
{
    unsigned int rowIdx 	= 0;	
	unsigned int retval = 0;
	int i;
	rtl865x_tblAsicDrv_l2Param_t L2buff;
	memset(&L2buff,0,sizeof(rtl865x_tblAsicDrv_l2Param_t));
	rowIdx = rtl8651_filterDbIndex(macAddr, fid);


	/* find colIdx */
	for(i=0; i<RTL8651_L2TBL_COLUMN; i++) 
	{
		retval = rtl8651_getAsicL2Table(rowIdx, i, &L2buff);		
		if ((retval)==0) /* if this mac addr is in use (static!=0 or age!=0 )*/
		{
			/*check whether mac address has been learned  to HW or not */
			if (memcmp(&(L2buff.macAddr), macAddr, ETHER_ADDR_LEN)== 0)
			{				
				return L2buff.ageSec;				
			}
		}
	}

	return 0;
}


int rtl865x_get_hwl2_index(unsigned int input_fid,ether_addr_t * input_macAddr, int *output_row, int *output_col)
{
	unsigned int rowIdx 	= 0;	
	unsigned int retval = 0;
	int i;
	rtl865x_tblAsicDrv_l2Param_t L2buff;
	memset(&L2buff,0,sizeof(rtl865x_tblAsicDrv_l2Param_t));
	rowIdx = rtl8651_filterDbIndex(input_macAddr, input_fid);

	/* find colIdx */
	for(i=0; i<RTL8651_L2TBL_COLUMN; i++) 
	{
		retval = rtl8651_getAsicL2Table(rowIdx, i, &L2buff);		
		if ((retval)==0) /* if this mac addr is in use (static!=0 or age!=0 )*/
		{
			/*check whether mac address has been learned  to HW or not */
			if (memcmp(&(L2buff.macAddr), input_macAddr, ETHER_ADDR_LEN)== 0)
			{				
				*output_row = rowIdx; 	
				*output_col = i; 
				return 0;
			}
		}
	}
	
	return -1;
}


/********************************/
/*          Netiflist           */
/********************************/
static const uint8 		rtl865x_hwnat_magic_macaddr[ETHER_ADDR_LEN] = {0xFC , 0xFC ,0xFC ,0xFC ,0xFC ,0xFC }; /* Assume that this mac addr does not exist in real world  */
static struct list_head 	rtl865x_hwnat_netifList_list;
extern rtl865x_netif_local_t *_rtl865x_getNetifByVID(int vid);
extern rtl865x_netif_local_t * getNetifTbl(void);

static int _rtl865x_hwnat_netifList_change_netif_gmac(rtl865x_hwnat_netifList_entry_t* gmac_entry)
{
	rtl865x_AclRule_t	acl_rule;
	rtl865x_netif_local_t * netifTbl = NULL;
	int i;
	
	DBG_RTL865X_HWNAT_PRK("Enter gmac:%02x-%02x-%02x-%02x-%02x-%02x vid:%d (%s %d)\n"
		,gmac_entry->netif->macAddr.octet[0],gmac_entry->netif->macAddr.octet[1],gmac_entry->netif->macAddr.octet[2]
		,gmac_entry->netif->macAddr.octet[3],gmac_entry->netif->macAddr.octet[4],gmac_entry->netif->macAddr.octet[5]
		,gmac_entry->vlanid,__func__,__LINE__);

	netifTbl = getNetifTbl();

	if(gmac_entry->netif == NULL || netifTbl==NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	memcpy(gmac_entry->netif->macAddr.octet,gmac_entry->gmac,ETHER_ADDR_LEN);

	if(rtl865x_setNetifMac(gmac_entry->netif)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	return 0;
}

#if 0
static int _rtl865x_hwnat_netifList_change_vlan_member(rtl865x_hwnat_netifList_entry_t* input_entry,uint32 	vlan_member)
{	
	int vlan_untag;

	DBG_RTL865X_HWNAT_PRK("Enter %s vid:%d mbr:0x%x (%d)\n",__func__,input_entry->vlanid,vlan_member,__LINE__);

	if(input_entry->vlanid == 0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	
	vlan_untag = 0;
	if(input_entry->vlanid==RTL_LANVLANID || input_entry->vlanid==RTL_WANVLANID)
		vlan_untag == vlan_member;
	
	if(rtl865x_modVlanPortMember(input_entry->vlanid,vlan_member,vlan_untag)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}	

	return 0;
}
#endif

static int _rtl865x_hwnat_netifList_remove_netif_vlan(rtl865x_hwnat_netifList_entry_t* gmac_entry)
{	
	if(gmac_entry->netif == NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_delNetifByVid(gmac_entry->netif->vid)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_delVlan(gmac_entry->vlanid)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	kfree(gmac_entry->netif);
	return 0;
}

int rtl865x_hwnat_netif_force_action(int action)
{
	rtl865x_AclRule_t acl_rule;

	memset(&acl_rule, 0,sizeof(rtl865x_AclRule_t)); 
	rtl865x_flush_allAcl_fromChain(NULL,RTL865X_ACL_FORCE);
	if(action != RTL865X_HWNAT_DEFAULT_ACTION_FORWARD)
	{
		acl_rule.ruleType_ 	= RTL865X_ACL_MAC;
		if(action == RTL865X_HWNAT_DEFAULT_ACTION_TRAP)
			acl_rule.actionType_ 	= RTL865X_ACL_TOCPU;
		else if(action == RTL865X_HWNAT_DEFAULT_ACTION_DROP)
			acl_rule.actionType_ 	= RTL865X_ACL_DROP;
		acl_rule.pktOpApp_ 	= RTL865X_ACL_ALL_LAYER;
		acl_rule.direction_ 	= RTL865X_ACL_INGRESS;		
	}
	if(rtl865x_add_aclByVid(&acl_rule, RTL_LANVLANID, RTL865X_ACL_FORCE,0,0)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	return 0;
}

/*
	FUNC	: _rtl865x_hwnat_netifList_add_netif_vlan()
	USAGE	: Use gmac_entry to add netif & vlan table 
*/

static int _rtl865x_hwnat_netifList_add_netif_vlan(rtl865x_hwnat_netifList_entry_t* gmac_entry)
{
	static rtl865x_netif_local_t *netifTbl;
	rtl865x_netif_t*		new_netif=NULL;
	uint32 				new_vlan_member,new_vlan_untag;
	rtl865x_AclRule_t	acl_rule;
	int i;

	netifTbl = getNetifTbl();

	if(gmac_entry->netif != NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}

	new_netif = kmalloc(sizeof(rtl865x_netif_t), GFP_KERNEL);
	gmac_entry->netif = new_netif;
	memset(new_netif,0,sizeof(rtl865x_netif_t));
	
	new_netif->vid			= gmac_entry->vlanid;
	new_netif->mtu			= 1500;	
	memcpy(new_netif->macAddr.octet,gmac_entry->gmac,ETHER_ADDR_LEN);
	new_netif->enableRoute	= 1;

	/* add netif table */
	if(rtl865x_addNetworkInterface(new_netif)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}

	// Find netif
	for(i = 0; i < NETIF_NUMBER; i++)
	{	
		if(netifTbl[i].valid == 1 && netifTbl[i].vid==new_netif->vid)
			break;
	}

	/* Default ACL rules:
		1. dmac = 01:00:5e......
		2. dmac = gateway mac
		3. default action : trap 
	*/
	memset(&acl_rule, 0,sizeof(rtl865x_AclRule_t));	
	acl_rule.ruleType_ 	= RTL865X_ACL_MAC;
	acl_rule.actionType_ 	= RTL865X_ACL_PERMIT;
	acl_rule.pktOpApp_ 	= RTL865X_ACL_ALL_LAYER;
	acl_rule.direction_ 	= RTL865X_ACL_INGRESS;
	acl_rule.un_ty.dstMac_.octet[0] = 0x01;
	acl_rule.un_ty.dstMacMask_.octet[0] = 0xff;
	if(rtl865x_add_aclByVid(&acl_rule, gmac_entry->vlanid, RTL865X_ACL_IPv4MUL,1,0)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_netif;
	}
	
	memset(&acl_rule, 0,sizeof(rtl865x_AclRule_t));	
	acl_rule.ruleType_ 	= RTL865X_ACL_MAC;
	acl_rule.actionType_ 	= RTL865X_ACL_PERMIT;
	acl_rule.pktOpApp_ 	= RTL865X_ACL_ALL_LAYER;
	acl_rule.direction_ 	= RTL865X_ACL_INGRESS;
	memcpy(acl_rule.un_ty.dstMac_.octet,gmac_entry->gmac,ETHER_ADDR_LEN);
	acl_rule.un_ty.dstMacMask_.octet[0] = 0xff;	
	acl_rule.un_ty.dstMacMask_.octet[1] = 0xff;	
	acl_rule.un_ty.dstMacMask_.octet[2] = 0xff;
	acl_rule.un_ty.dstMacMask_.octet[3] = 0xff;	
	acl_rule.un_ty.dstMacMask_.octet[4] = 0xff;	
	acl_rule.un_ty.dstMacMask_.octet[5] = 0xff;			
	if(rtl865x_add_aclByVid(&acl_rule, gmac_entry->vlanid, RTL865X_ACL_PERMIT_L34+netifTbl[i].asicIdx,1,0)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_netif;
	}

	memset(&acl_rule, 0,sizeof(rtl865x_AclRule_t));	
	acl_rule.ruleType_ 	= RTL865X_ACL_MAC;
	acl_rule.actionType_ 	= RTL865X_ACL_TOCPU;
	acl_rule.pktOpApp_ 	= RTL865X_ACL_ALL_LAYER;
	acl_rule.direction_ 	= RTL865X_ACL_INGRESS;			
	if(rtl865x_add_aclByVid(&acl_rule, gmac_entry->vlanid, RTL865X_ACL_DEFAULT,1,0)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_netif;
	}
	
	/* add vlan table */
	new_vlan_member = VLAN_MBR(gmac_entry->type);
	new_vlan_untag = 0;
	if(gmac_entry->vlanid==RTL_LANVLANID || gmac_entry->vlanid==RTL_WANVLANID)
		new_vlan_untag = new_vlan_member;
	if(rtl865x_hwnat_vlan_add(gmac_entry->vlanid,new_vlan_member,new_vlan_untag,RTL_LAN_FID)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed_del_netif;
	}	
	
	return 0;

add_failed_del_netif:
	rtl865x_delNetifByVid(gmac_entry->vlanid);
	
add_failed:
	gmac_entry->netif = NULL;
	if(new_netif)
		kfree(new_netif);	
	return -1;
}

/*
	FUNC	: rtl865x_hwnat_netifList_ref()
	USAGE	: If L34 HWACC need to ..
				(1) rx a packet  with vid and dmac = gmac 
				(2) tx a packet  with vid and smac = gmac 
			It needs to call this func to ref this mapping 
*/	
int rtl865x_hwnat_netifList_ref(int vid, char* gmac, enum netifList_vlanmbr_type vlanmbr_type)
{
	rtl865x_hwnat_netifList_entry_t* gmac_entry_ptr;
	rtl865x_hwnat_netifList_entry_t* gmac_entry=NULL;
	rtl865x_hwnat_netifList_entry_t* gmac_entry_new=NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s (vid:%d  vlanmbr_type:%s ",__func__,vid,VLANMBR_TYPE_STR(vlanmbr_type));
	if(gmac==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("gmac:NULL)\n");
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("gmac:%02X:%02X:%02X:%02X:%02X:%02X)\n"
			,gmac[0]&0xFF,gmac[1]&0xFF,gmac[2]&0xFF,gmac[3]&0xFF,gmac[4]&0xFF,gmac[5]&0xFF);
	}

	list_for_each_entry(gmac_entry_ptr,&rtl865x_hwnat_netifList_list,GmacEntryList)
	{
		if(gmac_entry_ptr->vlanid == vid)
		{
			gmac_entry = gmac_entry_ptr;
			break;
		}
	}

	if(gmac_entry==NULL)
	{
		/* create a new one */
		gmac_entry_new = kmalloc(sizeof(rtl865x_hwnat_netifList_entry_t), GFP_KERNEL);
		memset(gmac_entry_new,0,sizeof(rtl865x_hwnat_netifList_entry_t));
		INIT_LIST_HEAD(&gmac_entry_new->GmacEntryList);
		gmac_entry_new->vlanid 			= vid;
		gmac_entry_new->ref_count_gmac 	= 0;
		gmac_entry_new->ref_count_vid 	= 0;
		gmac_entry_new->ref_count_vlanmbr	= 0;		
		gmac_entry_new->type = vlanmbr_type;
		memcpy(gmac_entry_new->gmac,rtl865x_hwnat_magic_macaddr,ETHER_ADDR_LEN);

		/* insert into linked list */		
		if(_rtl865x_hwnat_netifList_add_netif_vlan(gmac_entry_new)!=0)
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto ref_failed;
		}
		list_add_tail(&gmac_entry_new->GmacEntryList,&rtl865x_hwnat_netifList_list);

		gmac_entry = gmac_entry_new;
	}

	if(gmac!=NULL)
	{
		if(gmac_entry->ref_count_gmac == 0)
		{
			memcpy(gmac_entry->gmac,gmac,ETHER_ADDR_LEN);
			
			if(_rtl865x_hwnat_netifList_change_netif_gmac(gmac_entry)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto ref_failed;
			}			
		}
		else
		{
			if(memcmp(gmac_entry->gmac,gmac,ETHER_ADDR_LEN))
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto ref_failed;
			}		
		}
	}

	if(vlanmbr_type!=VLANMBR_DONT_CARE)
	{
		if(vlanmbr_type==VLANMBR_EXCLUDE_WANPORT && gmac_entry->ref_count_vlanmbr < 0)
		{				
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto ref_failed;
		}

		if(vlanmbr_type==VLANMBR_EXCLUDE_LANPORT && gmac_entry->ref_count_vlanmbr > 0)
		{				
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto ref_failed;
		}		
	
#if 0
		if(gmac_entry->ref_count_vlanmbr == 0 )/* first time to channge */
		{
			if(_rtl865x_hwnat_netifList_change_vlan_member(gmac_entry,VLAN_MBR(vlanmbr_type))!=0 )
			{				
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto ref_failed;				
			}
		}
#endif
	}

	/* increase ref_cnt */
	gmac_entry->ref_count_vid ++;
	DBG_RTL865X_HWNAT_PRK("Vlan:%d Ref:%d \n",gmac_entry->vlanid,gmac_entry->ref_count_vid,__func__,__LINE__);
	if(gmac!=NULL)
		gmac_entry->ref_count_gmac++;
	if(vlanmbr_type==VLANMBR_EXCLUDE_WANPORT)
		gmac_entry->ref_count_vlanmbr ++;
	else if(vlanmbr_type==VLANMBR_EXCLUDE_LANPORT)
		gmac_entry->ref_count_vlanmbr -- ;

	return 0;

ref_failed:
	if(gmac_entry_new)
		kfree(gmac_entry_new);

	return -1;
}

int rtl865x_hwnat_netifList_deref(int vid, char* gmac, enum netifList_vlanmbr_type vlanmbr_type)
{
	rtl865x_hwnat_netifList_entry_t *gmac_entry_ptr;
	rtl865x_hwnat_netifList_entry_t* gmac_entry=NULL;

	if(gmac==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Enter %s (vid:%d  gmac:NULL)\n",__func__,vid);
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("Enter %s (vid:%d  gmac:%02X:%02X:%02X:%02X:%02X:%02X)\n",__func__,vid
			,gmac[0]&0xFF,gmac[1]&0xFF,gmac[2]&0xFF,gmac[3]&0xFF,gmac[4]&0xFF,gmac[5]&0xFF);
	}

	list_for_each_entry(gmac_entry_ptr,&rtl865x_hwnat_netifList_list,GmacEntryList)
	{
		if(gmac_entry_ptr->vlanid == vid)
		{
			gmac_entry = gmac_entry_ptr;
			break;
		}
	}	
	
	if(gmac_entry==NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	
	if(gmac!=NULL)
	{
		/* sanity check */
		if(gmac_entry->ref_count_gmac == 0 )
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}	

		if(memcmp(gmac_entry->gmac,gmac,ETHER_ADDR_LEN))
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}

		/* if gmac_ref_cnt reaches 0 after deref */
		if(gmac_entry->ref_count_gmac == 1 )
		{
			memcpy(gmac_entry->gmac,rtl865x_hwnat_magic_macaddr,ETHER_ADDR_LEN);
			if(_rtl865x_hwnat_netifList_change_netif_gmac(gmac_entry)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}
		}

		gmac_entry->ref_count_gmac --;
	}

	if(vlanmbr_type!=VLANMBR_DONT_CARE)
	{
		/* sanity check */
		if(vlanmbr_type==VLANMBR_EXCLUDE_WANPORT && (gmac_entry->ref_count_vlanmbr <= 0))
		{		
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;		
		}

		if(vlanmbr_type==VLANMBR_EXCLUDE_LANPORT && (gmac_entry->ref_count_vlanmbr >= 0))
		{		
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;			
		}


#if 0
		/* if exclude_lan_refreaches 0 after deref */
		if( gmac_entry->ref_count_vlanmbr ==1 ||  gmac_entry->ref_count_vlanmbr ==-1 )
		{
			if	(_rtl865x_hwnat_netifList_change_vlan_member(gmac_entry,VLAN_MBR(VLANMBR_DONT_CARE))!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;	
			}		
		}
#endif

		if(vlanmbr_type==VLANMBR_EXCLUDE_LANPORT)
			gmac_entry->ref_count_vlanmbr -- ;
		else
			gmac_entry->ref_count_vlanmbr ++ ;
	}


	/* if vid_ref_cnt reaches 0 after deref */
	gmac_entry->ref_count_vid --;
	DBG_RTL865X_HWNAT_PRK("Vlan:%d Ref:%d \n",gmac_entry->vlanid,gmac_entry->ref_count_vid,__func__,__LINE__);

	if(gmac_entry->ref_count_vid == 0 )
	{
		if(_rtl865x_hwnat_netifList_remove_netif_vlan(gmac_entry)!=0)
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}

		list_del(&gmac_entry->GmacEntryList);
		kfree(gmac_entry);
	}
	
	return 0;
}


int rtl865x_hwnat_netifList_init(void)
{
	INIT_LIST_HEAD(&rtl865x_hwnat_netifList_list);

	/* vlan 9 */
 	if(rtl865x_hwnat_netifList_ref(RTL_LANVLANID,NULL,VLANMBR_EXCLUDE_WANPORT)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

#if 0
	/* vlan 8 */
	if(rtl865x_hwnat_netifList_ref(RTL_WANVLANID,NULL,VLANMBR_DONT_CARE)!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
#endif

	return 0;
}


/********************************/
/*          Route                                 */
/********************************/

static int RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY=0;
/* Before call this function, you have to assure that what the value of index in l3 table that rt mapping to (recording at rt_t->asicIdx) */
static int32 _rtl865x_synFBRouteToAsic(rtl865x_route_t *rt_t)
{
	rtl865x_tblAsicDrv_routingParam_t asic_t;

	memset(&asic_t, 0, sizeof(rtl865x_tblAsicDrv_routingParam_t));

	if(rt_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}
	
	/*common information*/
	asic_t.ipAddr		= rt_t->ipAddr;
	asic_t.ipMask	= rt_t->ipMask;
	asic_t.internal 	= rt_t->is_internal;
	asic_t.process 	= rt_t->process;
	if(rt_t->process == RT_ARP)
	{
		asic_t.arpStart = rt_t->un.arp.arpsta;
		asic_t.arpEnd	= rt_t->un.arp.arpend;
	}
	
	return rtl8651_setAsicRouting(rt_t->asicIdx, &asic_t);	
	
}

static rtl865x_route_t *rtTbl;
#define ROUTE_TABLE_INDEX(entry)	(entry - rtTbl)
int rtl865x_initFBRouteTable(void)
{
	int i;	

	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__);

	
	TBL_MEM_ALLOC(rtTbl, rtl865x_route_t, RT_DRV_ENTRY_NUM);	
	memset(rtTbl,0,sizeof(rtl865x_route_t)*RT_DRV_ENTRY_NUM);

	for(i = 0; i < RT_DRV_ENTRY_NUM; i++)	
		rtTbl[i].asicIdx = i;	

	return 0;	

}

static int32 _rtl865x_Route_ref(ipaddr_t ipAddr, ipaddr_t ipMask,int needArpEntry, int process, int is_internal,int* output_index)
{
	int entryIdx=0;	
	rtl865x_route_t *entry;
	rtl865x_route_t *entry_new = NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s ipAddr:%pI4 ipMask:%pI4 process:%d needArpEntries:%d\n",__func__,&ipAddr,&ipMask,process,needArpEntry);

	/* duplicete check */
	for(entryIdx=0;entryIdx<RT_DRV_ENTRY_NUM;entryIdx++)
	{
		entry = &rtTbl[entryIdx];
		if(entry->ref_count>0 && entry->process==process && entry->ipAddr== ipAddr && entry->ipMask== ipMask
			&& entry->is_internal== is_internal)
		{
			entry->ref_count++;
			*output_index = entryIdx;
			return 0;
		}
		entry = entry->next;
		entryIdx++;
	}


	/* find an empty entry */
	for(entryIdx=0;entryIdx<RT_DRV_ENTRY_NUM;entryIdx++)
	{
		entry = &rtTbl[entryIdx];
		if(entry->ref_count==0)
		{
			entry_new = entry;
			break;
		}
		entry = entry->next;
	}

	if(entry_new==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}

	if(process==RT_ARP && ((RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY+needArpEntry)>=RTL8651_ARPTBL_SIZE || needArpEntry<=0))
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}

	entry_new->ref_count 	= 1;
	entry_new->process	= process;
	entry_new->ipAddr	= ipAddr;
	entry_new->ipMask	= ipMask;
	entry_new->un.arp.arpsta = RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY;
	RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY += (needArpEntry<8?8:needArpEntry);
	entry_new->un.arp.arpend = (needArpEntry<8?7:needArpEntry-1);
	entry_new->is_internal	= is_internal;

	if(_rtl865x_synFBRouteToAsic(entry_new)==0)
	{
		*output_index = entryIdx;
		return 0;
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}
	
}

extern rtl865x_route_t * rtl865x_getRouteByIndex(int rtIndex);
static int32 _rtl865x_Route_deref(int del_index)
{
	rtl865x_route_t *entry;

	if(del_index<0 || del_index >= RT_DRV_ENTRY_NUM)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	entry = &rtTbl[del_index];

	if(entry->ref_count == 0)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	entry->ref_count--;
	if(entry->ref_count == 0)
	{
		int index_bak;	
	
		index_bak = entry->asicIdx;
		memset(entry,0,sizeof(rtl865x_route_t));
		entry->asicIdx = index_bak;
		
		if(_rtl865x_synFBRouteToAsic(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d \n",__func__,__LINE__);
			return -1;
		}				
		if((entry->un.arp.arpend - entry->un.arp.arpsta)>0)
			RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY -= (entry->un.arp.arpend - entry->un.arp.arpsta);
		if(RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY<0)
			printk("[WARRING] RTL_FBHWNAT_CURRENT_ARPMAPPING_ENTRY error!\n");
	}
	
	DBG_RTL865X_HWNAT_PRK("Leave %s \n",__func__);
	return 0;
}

int32 rtl865x_Route_ref(ipaddr_t ipAddr, ipaddr_t ipMask,int needArpEntry,int* output_index)
{
	return _rtl865x_Route_ref(ipAddr,ipMask,needArpEntry,RT_ARP,1,output_index);
}

int32 rtl865x_Route_deref(int del_index)
{
	return _rtl865x_Route_deref(del_index);
}

static unsigned int 		rtl865x_hwnat_lanip_ipAddr=0;
static unsigned int 		rtl865x_hwnat_lanip_ipMask=0;
static unsigned int 		rtl865x_hwnat_lanip_ref_index;
static struct list_head 	rtl865x_hwnat_lanip_watching_list;
static unsigned int 		rtl865x_hwnat_v6ip_ref_index;
static struct list_head 	rtl865x_hwnat_v6ip_watching_list;

/********************************/
/*          Internal IP                           */
/********************************/

static int _rtl865x_hwnat_lanip_arrange(void)
{

	if(rtl865x_hwnat_lanip_ipAddr==0 && rtl865x_hwnat_lanip_ipMask==0)
	{
		/*  first time to init */
		rtl865x_hwnat_lanip_ipAddr	= 0xC0A80100;
		rtl865x_hwnat_lanip_ipMask	= 0xFFFFFF00;

		if(rtl865x_Route_ref(rtl865x_hwnat_lanip_ipAddr, rtl865x_hwnat_lanip_ipMask,256,&rtl865x_hwnat_lanip_ref_index)!=0)
		{	
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}
		
	}
	else if(!list_empty(&rtl865x_hwnat_lanip_watching_list))
	{	
		rtl865x_hwnat_lanip_entry_t* lanip_entry_ptr;
		int 	need_re_parse=0;

		list_for_each_entry(lanip_entry_ptr,&rtl865x_hwnat_lanip_watching_list,LanIPEntryList)
		{
			if( (lanip_entry_ptr->lan_ip&rtl865x_hwnat_lanip_ipMask) == rtl865x_hwnat_lanip_ipAddr )
			{
				continue;
			}
			else
			{
				need_re_parse = 1;
				break;
			}			
		}

		if(need_re_parse)
		{
			unsigned int	bitmask_all_1	= 0xFFFFFFFF;
			unsigned int	bitmask_all_0	= 0xFFFFFFFF;
			unsigned int	bitmask_same_bit;
			int leading_same_bit_num = 0;
			rtl865x_hwnat_lanip_entry_t* lanip_first_entry;
			unsigned int temp_lanip_ipAddr;
			unsigned int temp_lanip_ipMask;

			list_for_each_entry(lanip_entry_ptr,&rtl865x_hwnat_lanip_watching_list,LanIPEntryList)
			{
				bitmask_all_1 &= lanip_entry_ptr->lan_ip;
				bitmask_all_0 &= (~lanip_entry_ptr->lan_ip);
			}
			bitmask_same_bit = bitmask_all_1 | bitmask_all_0;

			for(leading_same_bit_num=0;leading_same_bit_num<32;leading_same_bit_num++)
			{
				if( bitmask_same_bit & (1<<(31-leading_same_bit_num)) )
					leading_same_bit_num++;				
				else
					break;
			}

			/* we let leading_same_bit_num has 24 bit at least, avoid change br0's ip/mask frequently */
			if(leading_same_bit_num>24)
				leading_same_bit_num = 24;


			lanip_first_entry = list_first_entry(&rtl865x_hwnat_lanip_watching_list,rtl865x_hwnat_lanip_entry_t,LanIPEntryList);
			temp_lanip_ipMask	= ~((2^(32-leading_same_bit_num))-1);
			temp_lanip_ipAddr	= lanip_first_entry->lan_ip & temp_lanip_ipMask;

			if(rtl865x_Route_deref(rtl865x_hwnat_lanip_ref_index)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}			

			if(rtl865x_Route_ref(temp_lanip_ipAddr, temp_lanip_ipMask,(2^(32-leading_same_bit_num)),&rtl865x_hwnat_lanip_ref_index)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}

			rtl865x_hwnat_lanip_ipAddr		= temp_lanip_ipAddr;
			rtl865x_hwnat_lanip_ipMask	= temp_lanip_ipMask;
			
		}
	}

	return 0;
}

int rtl865x_hwnat_lanip_deref(unsigned int ip)
{
	rtl865x_hwnat_lanip_entry_t* lanip_entry_ptr;
	rtl865x_hwnat_lanip_entry_t* lanip_entry_entry=NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s (ip:%u.%u.%u.%u)\n",__func__,NIPQUAD(ip));

	list_for_each_entry(lanip_entry_ptr,&rtl865x_hwnat_lanip_watching_list,LanIPEntryList)
	{
		if( lanip_entry_ptr->lan_ip == ip)
		{
			lanip_entry_entry = lanip_entry_ptr;
			break;
		}				
	}

	if(lanip_entry_entry==NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(lanip_entry_entry->ref_count==0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	lanip_entry_entry->ref_count--;
	if(lanip_entry_entry->ref_count==0)
	{
		list_del(&lanip_entry_entry->LanIPEntryList);
		kfree(lanip_entry_entry);
	}

	return 0;
}

int rtl865x_hwnat_lanip_ref(unsigned int ip)
{

	rtl865x_hwnat_lanip_entry_t* lanip_entry_ptr;
	rtl865x_hwnat_lanip_entry_t* lanip_entry_new=NULL;


	DBG_RTL865X_HWNAT_PRK("Enter %s (ip:%u.%u.%u.%u)\n",__func__,NIPQUAD(ip));

	/* duplite check */
	list_for_each_entry(lanip_entry_ptr,&rtl865x_hwnat_lanip_watching_list,LanIPEntryList)
	{
		if( lanip_entry_ptr->lan_ip == ip)
		{
			lanip_entry_ptr->ref_count++;
			return 0;
		}				
	}
	/* create a new one */
	lanip_entry_new = kmalloc(sizeof(rtl865x_hwnat_lanip_entry_t), GFP_KERNEL);
	lanip_entry_new->lan_ip		= ip;
	lanip_entry_new->ref_count	= 1;
	INIT_LIST_HEAD(&lanip_entry_new->LanIPEntryList);
	list_add_tail(&lanip_entry_new->LanIPEntryList,&rtl865x_hwnat_lanip_watching_list);

	if(_rtl865x_hwnat_lanip_arrange()!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto ref_failed;
	}

	return 0;

ref_failed:
	if(lanip_entry_new)
	{
		list_del(&lanip_entry_new->LanIPEntryList);
		kfree(lanip_entry_new);
	}
	return -1;
}

int rtl865x_hwnat_lanip_init(void)
{
	INIT_LIST_HEAD(&rtl865x_hwnat_lanip_watching_list);
	if(_rtl865x_hwnat_lanip_arrange()!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	return 0;
}

/********************************/
/*          External IP                          */
/********************************/

int rtl865x_extip_ref(ipaddr_t intIp, ipaddr_t extIp, uint32 ip_type,int* output_index)
{
	int i;
	rtl865x_ip_entry_t *entry = NULL;
	rtl865x_tblAsicDrv_extIntIpParam_t asicIp;
	int32 retval = -1;
	int thisIpIdx;

	DBG_RTL865X_HWNAT_PRK("Enter %s ( extIP:%u.%u.%u.%u)\n",__func__,NIPQUAD(extIp));

	//printk("%s %d intIP:%x extIP:%x\n", __func__, __LINE__, intIp, extIp);
	if(ip_type < IP_TYPE_NAPT || ip_type > IP_TYPE_LOCALSERVER)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @%d  (return RTL_EINVALIDINPUT)\n",__func__,__LINE__);
		return RTL_EINVALIDINPUT;
	}

	/*duplicate check*/
	for(i = 0; i < IP_NUMBER; i++)
	{
		rtl865x_ip_entry_t *dupEntry = rtl865x_getIpEntryByIdx(i);
		if(dupEntry->extIp == extIp && dupEntry->intIp == intIp
			&& dupEntry->type == ip_type && dupEntry->ref_count>0)
		{
			dupEntry->ref_count ++;
			*output_index = i;	
			return 0;				
		}
	}

	/*found a valid entry*/
	for(thisIpIdx = 0; thisIpIdx < IP_NUMBER; thisIpIdx++)
	{
		entry = rtl865x_getIpEntryByIdx(thisIpIdx);
		if(entry->ref_count==0)
			break;
	}

	if(entry == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @%d  (return RTL_ENOFREEBUFFER)\n",__func__,__LINE__);
		return RTL_ENOFREEBUFFER;
	}
		
	/*update releated information*/
	entry->intIp	= intIp;
	entry->extIp	= extIp;
	entry->type	= ip_type;
	entry->ref_count = 1;

	/*add this ip entry to asic*/
	/* Set asic */
	memset(&asicIp, 0, sizeof(rtl865x_tblAsicDrv_extIntIpParam_t));
	asicIp.extIpAddr	= extIp;
	asicIp.intIpAddr	= intIp;
	asicIp.localPublic	= (ip_type == IP_TYPE_LOCALSERVER)? TRUE: FALSE;
	asicIp.nat		= (ip_type == IP_TYPE_NAT)? TRUE: FALSE;
	asicIp.nhIndex	= 0;
	
	retval = rtl8651_setAsicExtIntIpTable(thisIpIdx, &asicIp);

	*output_index = thisIpIdx;
	
	DBG_RTL865X_HWNAT_PRK("Leave %s  (return 0)\n",__func__);
	return 0;
	
}

int32 _rtl865x_extip_deref(int deref_index)
{
	rtl865x_ip_entry_t *entry;

	DBG_RTL865X_HWNAT_PRK("Enter %s ( deref_index = %d )\n",__func__,deref_index);

	if(deref_index<0 || deref_index>=IP_NUMBER)
		return -1;

	entry = rtl865x_getIpEntryByIdx(deref_index);
	if(entry==NULL || entry->ref_count==0)
		return -1;
	

	/*update asic ip table*/
	entry->ref_count -- ; 

	DBG_RTL865X_HWNAT_PRK("(%s) ( ref_count = %d)\n",__func__,entry->ref_count);
	
	if(entry->ref_count ==0)
	{
		rtl8651_delAsicExtIntIpTable(deref_index);	
		memset(entry,0,sizeof(rtl865x_ip_entry_t));
		DBG_RTL865X_HWNAT_PRK("(%s) delete ! \n",__func__);
	}

	return 0;
}

int rtl865x_extip_deref_byIndex(int deref_index)
{
	return _rtl865x_extip_deref(deref_index);
}

int rtl865x_extip_deref(ipaddr_t extIp)
{
	int i;
	rtl865x_ip_entry_t *entry = NULL;

	/*found the entry*/
	for(i = 0; i < IP_NUMBER; i++)
	{
		entry = rtl865x_getIpEntryByIdx(i);
		if(entry->ref_count > 0 && entry->extIp == extIp)
			break;
	}

	if(i==IP_NUMBER)
		return -1;	

	return _rtl865x_extip_deref(i);
}

/********************************/
/*         PPPoE                                  */
/********************************/
extern rtl865x_ppp_t* rtl865x_getPppByIdx(int32 idx);
static int32 _rtl865x_ppp_ref(uint32 sessionId,int* output_index)
{
	int i;
	rtl865x_ppp_t *entry = NULL;
	rtl865x_tblAsicDrv_pppoeParam_t asicPpp;

	DBG_RTL865X_HWNAT_PRK("Enter %s(sessionId %d)\n",__func__,sessionId);

	/*duplicate check*/
	for(i = 0; i < PPP_NUMBER; i++)
	{
		rtl865x_ppp_t *dupEntry = rtl865x_getPppByIdx(i);
		if(dupEntry->sessionId == sessionId && dupEntry->refCnt>0)
		{
			dupEntry->refCnt++;		
			*output_index = i;
			return 0;
		}
	}	


	/*found a valid entry*/
	for(i = 0; i < PPP_NUMBER; i++)
	{
		entry = rtl865x_getPppByIdx(i);
		if(entry->refCnt == 0)
			break;
	}
	
	if(entry == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}
		
	/*update releated information*/
	entry->sessionId	= sessionId;
	entry->refCnt 	= 1;
	
	/*add this ip entry to asic*/
	/* Set asic */
	memset(&asicPpp, 0, sizeof(rtl865x_tblAsicDrv_pppoeParam_t));
	asicPpp.sessionId = sessionId;
	asicPpp.age = 300;	
	rtl8651_setAsicPppoe(i, &asicPpp);

	*output_index = i;
	return 0;

}

int rtl865x_ppp_ref(uint32 sessionId,int* output_index)
{
	int32 retval = -1;
	unsigned long flags;	
	//rtl_down_interruptible(&ppp_sem);
	local_irq_save(flags);
	retval = _rtl865x_ppp_ref(sessionId,output_index);
	//rtl_up(&ppp_sem);
	local_irq_restore(flags);
	return retval;
}

static int32 _rtl865x_ppp_deref(int deref_index)
{
	rtl865x_ppp_t *entry = NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s(index %d)\n",__func__,deref_index);

	if(deref_index<0 || deref_index>=PPP_NUMBER)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	entry = rtl865x_getPppByIdx(deref_index);

	if(entry->refCnt == 0)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	entry->refCnt--;
	if(entry->refCnt == 0)
	{
		rtl865x_tblAsicDrv_pppoeParam_t asicppp;
		asicppp.age = 0;
		asicppp.sessionId = 0;
		rtl8651_setAsicPppoe(deref_index, &asicppp);
		memset(entry,0,sizeof(rtl865x_ppp_t));
	}

	return 0;
}

int rtl865x_ppp_deref(uint32 sessionId)
{
	int i;
	rtl865x_ppp_t *entry = NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s(sessionId %d)\n",__func__,sessionId);

	for(i = 0; i < PPP_NUMBER; i++)
	{
		entry = rtl865x_getPppByIdx(i);
		if(entry->refCnt>0 && (entry->sessionId == sessionId))
		{
			return _rtl865x_ppp_deref(i);
		}
	}

	DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
	return -1;
}

int rtl865x_ppp_deref_byIndex(int deref_index)
{
	rtl865x_ppp_t *entry = NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s(index %d)\n",__func__,deref_index);

	if(deref_index<0 || deref_index>=PPP_NUMBER)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	entry = rtl865x_getPppByIdx(0);

	if(entry->refCnt == 0)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	entry->refCnt--;
	if(entry->refCnt == 0)
	{
		rtl865x_tblAsicDrv_pppoeParam_t asicppp;
		asicppp.age = 0;
		asicppp.sessionId = 0;
		rtl8651_setAsicPppoe(deref_index, &asicppp);
		memset(entry,0,sizeof(rtl865x_ppp_t));
	}

	return 0;
}

/********************************/
/*          Nexthop                              */
/********************************/

static int32 _rtl865x_NxtHop_clear(rtl865x_nextHopEntry_t *entry_t)
{	
	rtl865x_tblAsicDrv_nextHopParam_t asic;

	if(entry_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("BUG , Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	memset(&asic, 0, sizeof(rtl865x_tblAsicDrv_nextHopParam_t));
	rtl8651_setAsicNextHopTable(entry_t->entryIndex,  &asic);
	DBG_RTL865X_HWNAT_PRK("(%s %d)(clear_asic_entry idx:%d)\n",__func__,__LINE__,entry_t->entryIndex);
	return 0;
}

static int32 _rtl865x_NxtHop_set(rtl865x_nextHopEntry_t *entry_t)
{
	rtl865x_tblAsicDrv_nextHopParam_t asic;
	rtl865x_netif_local_t *netif;
	
	int l2_row;
	int l2_col;
	int32 ipIdx = 0;
	int dvid_index;
	
	memset(&asic, 0, sizeof(rtl865x_tblAsicDrv_nextHopParam_t));

	if(entry_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("BUG , Leave %s @ %d\n",__func__,__LINE__);
		goto set_failed;
	}

	/*  L2 index  */
	if(rtl865x_get_hwl2_index(entry_t->nxthop_mac_fid,(ether_addr_t *)(entry_t->nxthop_mac),&l2_row,&l2_col)!=0)
	{

		DBG_RTL865X_HWNAT_PRK("(%s %d) it does not exist in L2 table, create it ! \n",__func__,__LINE__);

		/* create l2 entry with mbr=0 (for hw to autolearn its mbr) */
		if(rtl865x_addL2Addr(RTL_WAN_FID,(ether_addr_t *)(entry_t->nxthop_mac)	,(1<<RTL865x_VIRTUAL_CPU_PORT)  ,0x0 )!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto set_failed;
		}
		

		/* get index again! */
		if(rtl865x_get_hwl2_index(entry_t->nxthop_mac_fid,(ether_addr_t *)(entry_t->nxthop_mac),&l2_row,&l2_col)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto set_failed;
		}
	}		
	asic.nextHopRow		= l2_row;
	asic.nextHopColumn	= l2_col;

	/*  extIP index */
	if(rtl865x_extip_ref(0,entry_t->extip,IP_TYPE_NAPT,&ipIdx)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto set_failed;
	}	
	entry_t->extipIdx = asic.extIntIpIdx = ipIdx;
	DBG_RTL865X_HWNAT_PRK("IP index:%d \n",asic.extIntIpIdx);

	/* dst_vid index */
	netif = _rtl865x_getNetifByVID(entry_t->dst_vid);
	if(netif==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto deref_extip_before_exit;
	}	
	asic.dvid 	= netif->asicIdx;

	
	/* pppoe session index */	
	if (entry_t->type == RTL865x_NXTHOP_TYPE_ETHER)
	{
		asic.isPppoe = FALSE;
		asic.pppoeIdx = 0;
	}
	else
	{		
		int32 pppidx = 0;

		if(rtl865x_ppp_ref(entry_t->pppoe_id,&pppidx)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto deref_extip_before_exit;
		}	

		asic.isPppoe	= TRUE;
		asic.pppoeIdx	= pppidx;
	}

	rtl8651_setAsicNextHopTable(entry_t->entryIndex,  &asic);

	DBG_RTL865X_HWNAT_PRK("(Success)Leave %s \n",__func__);
	return 0;

deref_extip_before_exit:
	rtl865x_extip_deref(entry_t->extip);	

set_failed:
	DBG_RTL865X_HWNAT_PRK("Leave %s %d failed\n",__func__,__LINE__);
	return -1;
}

int rtl865x_NxtHop_ref(uint32 attr, uint32 type, char* nxthop_mac, int nxthop_mac_fid ,int pppoe_id ,int extip ,int dst_vid, int* output_index)
{
	int entryIdx;
	rtl865x_nextHopEntry_t *entry = NULL, *entry1 = NULL;
	rtl865x_nextHopEntry_t *nxtHopTbl = rtl865x_getNexthopList();

	DBG_RTL865X_HWNAT_PRK("Enter %s (IF_ETHER : attr:%s  nxthop_type:%s  nxthop_mac:%02X:%02X:%02X:%02X:%02X:%02X(fid:%d)  \n\
					pppoe_id:%d   dst_vid:%d   extIP:%u.%u.%u.%u )\n",__func__
		,(attr == RTL865x_NXTHOP_TYPE_ATTR_L3)?"For Routing":"For ACL"
		,(type == RTL865x_NXTHOP_TYPE_ETHER)?"Ethernet":"PPPoE"
		,nxthop_mac[0],nxthop_mac[1],nxthop_mac[2],nxthop_mac[3],nxthop_mac[4],nxthop_mac[5],nxthop_mac_fid
		,pppoe_id,dst_vid,NIPQUAD(extip));

	/* sanity check */
	if(type!=RTL865x_NXTHOP_TYPE_ETHER && type!=RTL865x_NXTHOP_TYPE_PPPOE)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	if(attr!=RTL865x_NXTHOP_TYPE_ATTR_L3 && attr!=RTL865x_NXTHOP_TYPE_ATTR_ACL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}	

	/* duplicate check  */
	for(entryIdx = 0; entryIdx < NXTHOP_ENTRY_NUM; entryIdx++)
	{
		entry = &nxtHopTbl[entryIdx];	

		if(entry->refCnt>0 && entry->attr==attr && entry->type== type && !memcmp(entry->nxthop_mac,nxthop_mac,ETHER_ADDR_LEN)
			&& entry->nxthop_mac_fid	== nxthop_mac_fid && entry->pppoe_id == pppoe_id && entry->extip== extip
			&& entry->dst_vid== dst_vid)
		{
			nxtHopTbl[entryIdx].refCnt ++;
			if(attr==RTL865x_NXTHOP_TYPE_ATTR_L3)
				nxtHopTbl[entryIdx+1].refCnt ++;

			*output_index = entryIdx;
			return 0;
		}		
	}
	
	/* find the empty entry */
	for(entryIdx = 0; entryIdx < NXTHOP_ENTRY_NUM; entryIdx++)
	{
		if(nxtHopTbl[entryIdx].refCnt== 0)
		{
			switch(attr)
			{
				/*  if this nexthop table  is for L3 table to refer, the index should be even and the using number is 2
                                                if ....                               is for acl redirect , the using number is only 1 
				*/
				case RTL865x_NXTHOP_TYPE_ATTR_L3:
					if( entryIdx%2 == 0 && (entryIdx + 1) < NXTHOP_ENTRY_NUM &&  nxtHopTbl[entryIdx+1].refCnt == 0)
					{
						entry = &nxtHopTbl[entryIdx];
						goto found;
					}
					break;
					
				case RTL865x_NXTHOP_TYPE_ATTR_ACL:
					entry = &nxtHopTbl[entryIdx];
					goto found;
					break;
					
				default:
					printk("attr(%d) is not support.....\n",attr);
					break;
			}
		}
	}

	/*if not found proper nextHop entry, return*/
	entry = NULL;

found:
	if(entry == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return RTL_EINVALIDINPUT)\n",__func__,__LINE__);
		return RTL_ENOFREEBUFFER;
	}

	entry->entryIndex 	= entryIdx;
	entry->type 	= type;
	entry->extip 		= extip;	
	entry->attr 			= attr;
	entry->dst_vid		= dst_vid;
	memcpy(entry->nxthop_mac,nxthop_mac,ETHER_ADDR_LEN);
	entry->nxthop_mac_fid	= nxthop_mac_fid;
	entry->pppoe_id		= pppoe_id;

	if(attr == RTL865x_NXTHOP_TYPE_ATTR_L3)
	{
		entry1 = &nxtHopTbl[entryIdx+1];
		memcpy(entry1,entry,sizeof(rtl865x_nextHopEntry_t));
		entry1->entryIndex = entryIdx + 1;

		if(_rtl865x_NxtHop_set(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		if(_rtl865x_NxtHop_set(entry1)!=0)
		{
			_rtl865x_NxtHop_clear(entry);
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		entry->refCnt		= 1;	
		entry1->refCnt		= 1;	
	}
	else
	{
		if(_rtl865x_NxtHop_set(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		entry->refCnt		= 1;	
	}
	
	*output_index = entryIdx;
	return 0;
}

extern rtl865x_nextHopEntry_t * rtl865x_getNexthopList(void);
int rtl865x_NxtHop_deref_byIndex(int del_index)
{
	rtl865x_nextHopEntry_t *entry;
	rtl865x_nextHopEntry_t *entry_2=NULL;
	rtl865x_nextHopEntry_t *nxtHopTbl = rtl865x_getNexthopList();

	DBG_RTL865X_HWNAT_PRK("Enter %s (del_inde=%d)\n",__func__,del_index);


	if(del_index<0 || del_index >= NXTHOP_ENTRY_NUM)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	entry = &nxtHopTbl[del_index];

	if(entry->refCnt == 0)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	entry->refCnt--;
	if(entry->attr == RTL865x_NXTHOP_TYPE_ATTR_L3)
	{
		entry_2 = &nxtHopTbl[del_index+1];
		entry_2->refCnt--;
	}
	
	if(entry->refCnt == 0)
	{
		int index_bak;
		int attr_bak = entry->attr;
		
		rtl865x_extip_deref(entry->extip);
		if (entry->type == RTL865x_NXTHOP_TYPE_PPPOE)
			rtl865x_ppp_deref(entry->pppoe_id);
		index_bak = entry->entryIndex;
		memset(entry,0,sizeof(rtl865x_nextHopEntry_t));
		entry->entryIndex = index_bak;
		
		
		if(_rtl865x_NxtHop_clear(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d \n",__func__,__LINE__);
			return -1;
		}

		if(attr_bak == RTL865x_NXTHOP_TYPE_ATTR_L3)
		{
			rtl865x_extip_deref(entry_2->extip);
			if (entry_2->type == RTL865x_NXTHOP_TYPE_PPPOE)
				rtl865x_ppp_deref(entry_2->pppoe_id);
			index_bak = entry_2->entryIndex;
			memset(entry_2,0,sizeof(rtl865x_nextHopEntry_t));
			entry_2->entryIndex = index_bak;
			if(_rtl865x_NxtHop_clear(entry_2)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("Leave %s @ %d \n",__func__,__LINE__);
				return -1;
			}
		}		
	}
	
	DBG_RTL865X_HWNAT_PRK("Leave %s \n",__func__);
	return 0;
}

void rtl865x_hwnat_dump_packet_format(rtl865x_hwnat_packet_format_t* input_data)
{	
	/* PHY */
	if(input_data->PHY._portmask!=0)
		printk("\tPhy port mask : 0x%X \n",input_data->PHY._portmask);
	
	/* L2 */
	if(input_data->L2._srcMacMask[0]	|| input_data->L2._srcMacMask[1]
		|| input_data->L2._srcMacMask[2] || input_data->L2._srcMacMask[3]
		|| input_data->L2._srcMacMask[4] || input_data->L2._srcMacMask[5])
		printk("\tSrc MAC addr : %02X:%02X:%02X:%02X:%02X:%02X \n"
			,input_data->L2._srcMac[0],input_data->L2._srcMac[1],input_data->L2._srcMac[2]
			,input_data->L2._srcMac[3],input_data->L2._srcMac[4],input_data->L2._srcMac[5]);
	if(input_data->L2._dstMacMask[0]	|| input_data->L2._dstMacMask[1]
		|| input_data->L2._dstMacMask[2] || input_data->L2._dstMacMask[3]
		|| input_data->L2._dstMacMask[4] || input_data->L2._dstMacMask[5])
		printk("\tDst MAC addr : %02X:%02X:%02X:%02X:%02X:%02X \n"
			,input_data->L2._dstMac[0],input_data->L2._dstMac[1],input_data->L2._dstMac[2]
			,input_data->L2._dstMac[3],input_data->L2._dstMac[4],input_data->L2._dstMac[5]);	
	if(input_data->L2._ethTypeMask)
		printk("\tEhter type : 0x%X\n",input_data->L2._ethType);
	if(input_data->L2._vlanidMask)
		printk("\tVLAN id : %d\n",input_data->L2._vlanid);
	if(input_data->L2._8021pMask)
		printk("\t802.1p : %d\n",input_data->L2._8021p);

	/* L3 */
	if(input_data->L3._type_is_range==0 && input_data->L3.ip.mask._sipMask)
		printk("\tSrc IP  : %u.%u.%u.%u  / %u.%u.%u.%u\n",NIPQUAD(input_data->L3.ip.mask._sip),NIPQUAD(input_data->L3.ip.mask._sipMask));
	if(input_data->L3._type_is_range==0 && input_data->L3.ip.mask._dipMask)
		printk("\tDst IP  : %u.%u.%u.%u  / %u.%u.%u.%u\n",NIPQUAD(input_data->L3.ip.mask._dip),NIPQUAD(input_data->L3.ip.mask._dipMask));
	if(input_data->L3._type_is_range==1 && 
		input_data->L3.ip.range._sip_start!=0 && input_data->L3.ip.range._sip_end!=0 )
		printk("\tSrc IP  : %u.%u.%u.%u  ~  %u.%u.%u.%u\n",NIPQUAD(input_data->L3.ip.range._sip_start),NIPQUAD(input_data->L3.ip.range._sip_end));
	if(input_data->L3._type_is_range==1 && 
		input_data->L3.ip.range._dip_start!=0 && input_data->L3.ip.range._dip_end!=0 )
		printk("\tDst IP  : %u.%u.%u.%u  ~  %u.%u.%u.%u\n",NIPQUAD(input_data->L3.ip.range._dip_start),NIPQUAD(input_data->L3.ip.range._dip_end));
	if(input_data->L3._tosMask)
		printk("\tTOS : 0x%X\n",input_data->L3._tos);
	if(input_data->L3._ipProtoMask)
		printk("\tL4 protocal type :  : %d\n",input_data->L3._ipProto);

	/* L4 */
	if(input_data->L4._sport_start!=0 && input_data->L4._sport_end!=0) 
		printk("\tSrc L4 Port  : %d ~ %d \n",input_data->L4._sport_start,input_data->L4._sport_end);
	if(input_data->L4._dport_start!=0 && input_data->L4._dport_end!=0) 
		printk("\tDst L4 Port  : %d ~ %d \n",input_data->L4._dport_start,input_data->L4._dport_end);
}
/********************************/
/*		ARP Table				     */
/********************************/
static void rtl865x_dumpFBArp(rtl865x_swARP_t* swARP_entry)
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

static int32 _rtl865x_addHwFBArp(int arpIdx, rtl865x_swARP_t* swARP_entry)
{
	int fid;

	if(!swARP_entry)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);	
		return FAILED;
	}

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_ARP)
	{
		DBG_RTL865X_HWNAT_PRK("Enter %s arpIndex:%d ",__func__,arpIdx);
		rtl865x_dumpFBArp(swARP_entry);
	}

	/* step1. sanity check */
	if(!swARP_entry->need_in_asic)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s  @ %d (need not add into asic_arp)\n",__func__,__LINE__);	
		return SUCCESS;
	}
	else if(swARP_entry->associate_to_macaddr)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s  @ %d (has already associate to macaddr)\n",__func__,__LINE__);	
		return SUCCESS;
	}

	/* Step2. check whether the mac addr existes in hw_l2 */
	for(fid=0;fid<RTL865X_FDB_NUMBER;fid++)
	{
		uint32 column;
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

		/*update or reflesh arp mapping*/
		asicArpEntry.nextHopColumn 	= column;			
		asicArpEntry.aging    		= 300;
	 	asicArpEntry.nextHopRow=rtl865x_getHWL2Index(&(swARP_entry->mapping.mac), fid);

		rtl8651_setAsicArp(arpIdx, &asicArpEntry);
		rtl865x_refleshHWL2Table(&(swARP_entry->mapping.mac), FDB_DYNAMIC|FDB_STATIC,fid);

		swARP_entry->associate_to_macaddr = 1;
		return SUCCESS;
	}


	DBG_RTL865X_HWNAT_PRK("Leave %s with FAILED!! @ %d (cannot find mac in hw_l2)\n",__func__,__LINE__);	
	return FAILED;

}

int32 rtl865x_addFBArp(ipaddr_t ip, ether_addr_t * mac)
{

	rtl865x_swARP_t* swARP_entry=NULL;
	rtl865x_route_t *rt_entry;
	int entryIdx;

	DBG_RTL865X_HWNAT_PRK("Enter %s (ip=%pI4   mac:%02X:%02X:%02X:%02X:%02X:%02X)\n",__func__
		,&(ip),mac->octet[0],mac->octet[1],mac->octet[2],mac->octet[3],mac->octet[4],mac->octet[5]);

	/* sanity check */
	if((ip==0) ||(mac==NULL))
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}

	/* check whether this ip existed in sw_l3 */
	for(entryIdx=0;entryIdx<RT_DRV_ENTRY_NUM;entryIdx++)
	{
		rt_entry = &rtTbl[entryIdx];
		if(rt_entry->ref_count>0 && rt_entry->process==RT_ARP && (rt_entry->ipAddr&rt_entry->ipAddr)== (ip&rt_entry->ipAddr)
			&& rt_entry->is_internal== 1)
			break;
	}
	if(entryIdx == RT_DRV_ENTRY_NUM)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s with FAILED!! @ %d\n",__func__,__LINE__);
		goto add_failed;
	}


	/* create new sw_arp entrt if need  */
	swARP_entry = kmalloc(sizeof(rtl865x_swARP_t), GFP_KERNEL);
		
	swARP_entry->mapping.ip 			= ip;
	memcpy(&(swARP_entry->mapping.mac),mac, ETHER_ADDR_LEN);
	swARP_entry->associate_to_macaddr	= 0;

	if( rt_entry->ref_count>0 && rt_entry->process==RT_ARP)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)it need in hw_arp\n",__func__,__LINE__);		
		swARP_entry->need_in_asic = 1;			
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)need not in hw_arp\n",__func__,__LINE__);
		goto add_failed;
	}

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_ARP)
	{
		DBG_8676ARP_PRK("(%s)swARP_entry:",__func__);
		rtl865x_dumpFBArp(swARP_entry);
	}

	/* step5. set hw_arp if need */
	if(swARP_entry->need_in_asic)
	{
		int arpIndex;
		arpIndex=((rt_entry->un.arp.arpsta)+(ip&~rt_entry->ipMask));
		if(_rtl865x_addHwFBArp(arpIndex,swARP_entry)!=SUCCESS)
		{
			DBG_RTL865X_HWNAT_PRK("(%s)add hwARP failed, raise the timer to wait this macaddr",__func__);
			goto add_failed;
		}
	}

	DBG_RTL865X_HWNAT_PRK("Leave %s @ %d with SUCCESS!!\n",__func__,__LINE__);
	kfree(swARP_entry);
	return SUCCESS;

add_failed:
	if(swARP_entry)
		kfree(swARP_entry);

	return FAILED;

}


/********************************/
/*          ACL                                    */
/********************************/

static struct list_head	rtl865x_aclconvert_listhead;
static int		rtl865x_aclconvert_pvid_array[RTL865X_TOTAL_PORT_NUM];
extern rtl865x_netif_local_t *_rtl865x_getNetifByVID(int vid);
extern int32 rtl865x_del_aclByVid(rtl865x_AclRule_t *rule, int vid,int32 priority);
static void _rtl865x_aclconvert_show_action(unsigned int action_type, rtl865x_aclconvert_action_t* action_data)
{
	printk("   Action type:");
	switch(action_type)
	{
		case RTL865X_ACLCONVERT_ACTION_PERMIT:
			printk("Permit \n");
			break;
		case RTL865X_ACLCONVERT_ACTION_TRAP:
			printk("Trap \n");
			break;
		case RTL865X_ACLCONVERT_ACTION_REDIRECT:
			printk("Redirect : %d  \n",action_data->nexthop_entry_index);
			break;
		case RTL865X_ACLCONVERT_ACTION_PRIORITY:
			printk("Priority : %d \n",action_data->acl_prioority);
			break;
		case RTL865X_ACLCONVERT_ACTION_CHANGEVID:
			printk("change_vid : %d \n",action_data->change_vid);
			break;
		default:
			printk("Unknown type \n");
			break;
	}
}

static void _rtl865x_aclconvert_show_matchdata(rtl865x_aclconvert_match_data_t* match_data)
{
	rtl865x_hwnat_dump_packet_format(&match_data->match_field);

	if(match_data->match_field.PHY._portmask!=0)
		printk("\t(Accept other port : %s )\n",match_data->accept_other_port?"Y":"N");	
}


static void _rtl865x_aclconvert_show(rtl865x_aclconvert_entry_t *aclconvert_entry)
{
	rtl865x_aclconvert_target_netif_entry_t *target_netif_entry;	

	printk("  --   match data --\n");
	_rtl865x_aclconvert_show_matchdata(aclconvert_entry->match_data);
	
	printk("  --   action  data --\n");
	_rtl865x_aclconvert_show_action(aclconvert_entry->action_type,aclconvert_entry->action_data);

	printk("  --   asic acl  data --\n");
	printk("aclchain_priority:%d \n",aclconvert_entry->aclchain_priority);
	if(aclconvert_entry->after_acl_rule)
	{
		rtl865x_showACL(aclconvert_entry->after_acl_rule);
	}
	else
		printk("(not convert to asic acl yet)\n");
		
}


/* 
	FUNC 	: __rtl865x_aclconvert_convert()
	USAGE 	: Convert the input matching data to Ouput 865x acl (only The Data Field)
	
		Note. We assume that 865x netif table decision is vlan-based
*/
static rtl865x_AclRule_t* __rtl865x_aclconvert_convert(rtl865x_aclconvert_match_data_t* input_match_data)
{
	unsigned int input_data_field_mask = 0;
	rtl865x_AclRule_t* output_acl_rule = NULL;

	if(input_match_data==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return NULL;
	}

	#ifdef DBG_RTL865X_HWNAT
	DBG_RTL865X_HWNAT_PRK("(%s)------before convert ----------\n",__func__);
	_rtl865x_aclconvert_show_matchdata(input_match_data);
	#endif

	/* Step 1.  Analysis input_data_field_mask */
	if(input_match_data->match_field.PHY._portmask!=0)
		input_data_field_mask |= (1<<0);

	if(input_match_data->match_field.L2._srcMacMask[0]	|| input_match_data->match_field.L2._srcMacMask[1]
		|| input_match_data->match_field.L2._srcMacMask[2] || input_match_data->match_field.L2._srcMacMask[3]
		|| input_match_data->match_field.L2._srcMacMask[4] || input_match_data->match_field.L2._srcMacMask[5])
		input_data_field_mask |= (1<<1);

	if(input_match_data->match_field.L2._dstMacMask[0]	|| input_match_data->match_field.L2._dstMacMask[1]
		|| input_match_data->match_field.L2._dstMacMask[2] || input_match_data->match_field.L2._dstMacMask[3]
		|| input_match_data->match_field.L2._dstMacMask[4] || input_match_data->match_field.L2._dstMacMask[5])
		input_data_field_mask |= (1<<2);

	if(input_match_data->match_field.L2._ethTypeMask)
		input_data_field_mask |= (1<<3);

	if(input_match_data->match_field.L2._vlanidMask)
		input_data_field_mask |= (1<<4);

	if(input_match_data->match_field.L2._8021pMask)
		input_data_field_mask |= (1<<5);

	if(input_match_data->match_field.L3._type_is_range==0 && input_match_data->match_field.L3.ip.mask._sipMask)
		input_data_field_mask |= (1<<6);

	if(input_match_data->match_field.L3._type_is_range==0 && input_match_data->match_field.L3.ip.mask._dipMask)
		input_data_field_mask |= (1<<7);
	
	if(input_match_data->match_field.L3._type_is_range==1 && 
		input_match_data->match_field.L3.ip.range._sip_start!=0 && input_match_data->match_field.L3.ip.range._sip_end!=0 )
		input_data_field_mask |= (1<<8);
	
	if(input_match_data->match_field.L3._type_is_range==1 && 
		input_match_data->match_field.L3.ip.range._dip_start!=0 && input_match_data->match_field.L3.ip.range._dip_end!=0 )
		input_data_field_mask |= (1<<9);
	
	if(input_match_data->match_field.L3._tosMask)
		input_data_field_mask |= (1<<10);
	
	if(input_match_data->match_field.L3._ipProtoMask)
		input_data_field_mask |= (1<<11);

	if(input_match_data->match_field.L4._sport_start!=0 && input_match_data->match_field.L4._sport_end!=0) 
		input_data_field_mask |= (1<<12);
	
	if(input_match_data->match_field.L4._dport_start!=0 && input_match_data->match_field.L4._dport_end!=0) 
		input_data_field_mask |= (1<<13);

	/* Step2. Decide ACL type */
	if((input_data_field_mask | 0xE) == 0xE) /* b' 1110 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_MAC;
	}
	else if((input_data_field_mask | 0xCC0) == 0xCC0) /* b' 1100,1100,0000 */
	{		
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_IP;
	}
	else if((input_data_field_mask | 0xF00) == 0xF00) /* b' 1111,0000,0000 */
	{		
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_IP_RANGE;
	}		 
	else if( ((input_data_field_mask | 0x3CC0) == 0x3CC0)
		&&	input_match_data->match_field.L3._ipProtoMask!=0 
		&& input_match_data->match_field.L3._ipProto== IPPROTO_TCP) /* b' 11,1100,1100,0000 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_TCP;
	}
	else if( ((input_data_field_mask | 0x3CC0) == 0x3CC0)
		&&	input_match_data->match_field.L3._ipProtoMask!=0 
		&& input_match_data->match_field.L3._ipProto== IPPROTO_UDP) /* b' 11,1100,1100,0000 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_UDP;
	}
	else if( ((input_data_field_mask | 0x3F00) == 0x3F00)
		&&	input_match_data->match_field.L3._ipProtoMask!=0 
		&& input_match_data->match_field.L3._ipProto== IPPROTO_TCP) /* b' 11,1111,0000,0000 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_TCP_IPRANGE;
	}
	else if( ((input_data_field_mask | 0x3F00) == 0x3F00)
		&&	input_match_data->match_field.L3._ipProtoMask!=0 
		&& input_match_data->match_field.L3._ipProto== IPPROTO_UDP) /* b' 11,1111,0000,0000 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_UDP_IPRANGE;
	}	
	else if((input_data_field_mask | 0x1053) == 0x1053) /* b' 1,0000,0101,0011 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_SRCFILTER;
	}
	else if((input_data_field_mask | 0x1113) == 0x1113) /* b' 1,0001,0001,0011 */
	{
		output_acl_rule = kmalloc(sizeof(rtl865x_AclRule_t), GFP_KERNEL);
		memset(output_acl_rule,0,sizeof(rtl865x_AclRule_t));
		output_acl_rule->ruleType_ = RTL865X_ACL_SRCFILTER_IPRANGE;
	}		

	DBG_RTL865X_HWNAT_PRK("(%s)input_data_field_mask:0x%X\n",__func__,input_data_field_mask);

	if(output_acl_rule==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return NULL;
	}

	/* Step3. Fill in  ACL data */
	/**  _portmask  **/
	if(output_acl_rule->ruleType_ == RTL865X_ACL_SRCFILTER
		|| output_acl_rule->ruleType_ == RTL865X_ACL_SRCFILTER_IPRANGE)
	{
		if(input_match_data->match_field.PHY._portmask )
			output_acl_rule->un_ty.SRCFILTER._srcPort = input_match_data->match_field.PHY._portmask;  
		else
			output_acl_rule->un_ty.SRCFILTER._srcPort = (RTL_LANPORT_MASK | RTL_WANPORT_MASK); /* if the user does not assign, set mask all */
	}

	/**  _srcMac  **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_MAC 
		|| output_acl_rule->ruleType_ == RTL865X_ACL_SRCFILTER
		|| output_acl_rule->ruleType_ == RTL865X_ACL_SRCFILTER_IPRANGE)
	{
		unsigned char* acl_field_srcMac;
		unsigned char* acl_field_srcMacMask;

		if(output_acl_rule->ruleType_ == RTL865X_ACL_MAC)
		{
			acl_field_srcMac 		= output_acl_rule->un_ty.MAC._srcMac.octet;
			acl_field_srcMacMask 	= output_acl_rule->un_ty.MAC._srcMacMask.octet;
		}
		else
		{
			acl_field_srcMac 		= output_acl_rule->un_ty.SRCFILTER._srcMac.octet;
			acl_field_srcMacMask 	= output_acl_rule->un_ty.SRCFILTER._srcMacMask.octet;
		}
		
		memcpy(acl_field_srcMac			,input_match_data->match_field.L2._srcMac		,ETH_ALEN);
		memcpy(acl_field_srcMacMask		,input_match_data->match_field.L2._srcMacMask	,ETH_ALEN);
		
	}

	/**  _dstMac  **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_MAC)
	{
		memcpy(output_acl_rule->un_ty.MAC._dstMac.octet		,input_match_data->match_field.L2._dstMac		,ETH_ALEN);
		memcpy(output_acl_rule->un_ty.MAC._dstMacMask.octet	,input_match_data->match_field.L2._dstMacMask	,ETH_ALEN);
	}

	/**  _sip(mask)  **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP
		|| output_acl_rule->ruleType_==RTL865X_ACL_SRCFILTER)
	{
		unsigned int* acl_field_sip;
		unsigned int* acl_field_sipMask;

		if(output_acl_rule->ruleType_!=RTL865X_ACL_SRCFILTER)
		{
			acl_field_sip 		= &output_acl_rule->un_ty.L3L4._srcIpAddr;
			acl_field_sipMask 	= &output_acl_rule->un_ty.L3L4._srcIpAddrMask;
		}
		else
		{
			acl_field_sip 		= &output_acl_rule->un_ty.SRCFILTER._srcIpAddr;
			acl_field_sipMask 	= &output_acl_rule->un_ty.SRCFILTER._srcIpAddrMask;
		}
		
		*acl_field_sip			= input_match_data->match_field.L3.ip.mask._sip;
		*acl_field_sipMask		= input_match_data->match_field.L3.ip.mask._sipMask;	
	}

	/**  _dip(mask)  **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP)
	{
		output_acl_rule->un_ty.L3L4._dstIpAddr		= input_match_data->match_field.L3.ip.mask._dip;
		output_acl_rule->un_ty.L3L4._dstIpAddrMask	= input_match_data->match_field.L3.ip.mask._dipMask;
	}

	/**  _sip(range) **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP_RANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP_IPRANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP_IPRANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_SRCFILTER_IPRANGE)
	{
		unsigned int* acl_field_sipStart;
		unsigned int* acl_field_sipEnd;	
		
		if(output_acl_rule->ruleType_!=RTL865X_ACL_SRCFILTER_IPRANGE)
		{
			acl_field_sipEnd 	= &output_acl_rule->un_ty.L3L4._srcIpAddr;
			acl_field_sipStart 	= &output_acl_rule->un_ty.L3L4._srcIpAddrMask;
		}
		else
		{
			acl_field_sipEnd 	= &output_acl_rule->un_ty.SRCFILTER._srcIpAddr;
			acl_field_sipStart 	= &output_acl_rule->un_ty.SRCFILTER._srcIpAddrMask;
		}	
		
		if(input_match_data->match_field.L3.ip.range._sip_start==0
				&& input_match_data->match_field.L3.ip.range._sip_end==0)
		{			
			*acl_field_sipEnd		= 0xFFFFFFFF;
			*acl_field_sipStart		= 0x00000000;			
		}
		else
		{
			*acl_field_sipEnd		= input_match_data->match_field.L3.ip.range._sip_end;
			*acl_field_sipStart		= input_match_data->match_field.L3.ip.range._sip_start;
		}
	}

	/**  _dip(range) **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP_RANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP_IPRANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP_IPRANGE)
	{
		if(input_match_data->match_field.L3.ip.range._dip_start==0
			&& input_match_data->match_field.L3.ip.range._dip_end==0)
		{
			output_acl_rule->un_ty.L3L4._dstIpAddr		= 0xFFFFFFFF;
			output_acl_rule->un_ty.L3L4._dstIpAddrMask	= 0x00000000;
		}
		else
		{
			output_acl_rule->un_ty.L3L4._dstIpAddr		= input_match_data->match_field.L3.ip.range._dip_end;
			output_acl_rule->un_ty.L3L4._dstIpAddrMask	= input_match_data->match_field.L3.ip.range._dip_start;
		}
	}

	/**  _ipProto **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP
		|| output_acl_rule->ruleType_==RTL865X_ACL_IP_RANGE)
	{
		output_acl_rule->un_ty.L3L4.is.ip._proto		= input_match_data->match_field.L3._ipProto;
		output_acl_rule->un_ty.L3L4.is.ip._protoMask	= input_match_data->match_field.L3._ipProtoMask;
	}

	/**  _tos **/
	if(output_acl_rule->ruleType_==RTL865X_ACL_IP
		|| output_acl_rule->ruleType_==RTL865X_ACL_IP_RANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP
		|| output_acl_rule->ruleType_==RTL865X_ACL_TCP_IPRANGE
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP
		|| output_acl_rule->ruleType_==RTL865X_ACL_UDP_IPRANGE)
	{
		output_acl_rule->un_ty.L3L4._tos			= input_match_data->match_field.L3._tos;
		output_acl_rule->un_ty.L3L4._tosMask		= input_match_data->match_field.L3._tosMask;
	}


	/**  _sport **/
	#define NEED_WRITE_L4DATA_INTO_TCP_FIELDS(rule_type) (rule_type==RTL865X_ACL_TCP 	|| rule_type==RTL865X_ACL_TCP_IPRANGE)
	#define NEED_WRITE_L4DATA_INTO_UDP_FIELDS(rule_type) (rule_type==RTL865X_ACL_UDP || rule_type==RTL865X_ACL_UDP_IPRANGE)
	#define NEED_WRITE_L4DATA_INTO_SRCF_FIELDS(rule_type) (rule_type==RTL865X_ACL_SRCFILTER || rule_type==RTL865X_ACL_SRCFILTER_IPRANGE)
	if(NEED_WRITE_L4DATA_INTO_TCP_FIELDS(output_acl_rule->ruleType_) 
		|| NEED_WRITE_L4DATA_INTO_UDP_FIELDS(output_acl_rule->ruleType_)
		|| NEED_WRITE_L4DATA_INTO_SRCF_FIELDS(output_acl_rule->ruleType_))
	{

		unsigned short* acl_field_sport_end;
		unsigned short* acl_field_sport_start;

		if(NEED_WRITE_L4DATA_INTO_TCP_FIELDS(output_acl_rule->ruleType_))
		{
			acl_field_sport_end 	= &output_acl_rule->un_ty.L3L4.is.tcp._srcPortUpperBound;
			acl_field_sport_start	= &output_acl_rule->un_ty.L3L4.is.tcp._srcPortLowerBound;
		}
		else if(NEED_WRITE_L4DATA_INTO_UDP_FIELDS(output_acl_rule->ruleType_))
		{
			acl_field_sport_end 	= &output_acl_rule->un_ty.L3L4.is.udp._srcPortUpperBound;
			acl_field_sport_start	= &output_acl_rule->un_ty.L3L4.is.udp._srcPortLowerBound;
		}
		else if(NEED_WRITE_L4DATA_INTO_SRCF_FIELDS(output_acl_rule->ruleType_))
		{
			acl_field_sport_end 	= &output_acl_rule->un_ty.SRCFILTER._srcPortUpperBound;
			acl_field_sport_start	= &output_acl_rule->un_ty.SRCFILTER._srcPortLowerBound;	
		}		
		


		if(input_match_data->match_field.L4._sport_start==0
			&& input_match_data->match_field.L4._sport_end==0)
		{			
			*acl_field_sport_end 	= 0xFFFF;
			*acl_field_sport_start 	= 0x0000;			
		}
		else
		{			
			*acl_field_sport_end		= input_match_data->match_field.L4._sport_end;
			*acl_field_sport_start	= input_match_data->match_field.L4._sport_start;		
		}
	}


	/**  _dport **/
	if(NEED_WRITE_L4DATA_INTO_TCP_FIELDS(output_acl_rule->ruleType_) 
		|| NEED_WRITE_L4DATA_INTO_UDP_FIELDS(output_acl_rule->ruleType_))
	{
	
		unsigned short* acl_field_dport_end;
		unsigned short* acl_field_dport_start;
	
		if(NEED_WRITE_L4DATA_INTO_TCP_FIELDS(output_acl_rule->ruleType_))
		{
			acl_field_dport_end		= &output_acl_rule->un_ty.L3L4.is.tcp._dstPortUpperBound;
			acl_field_dport_start 	= &output_acl_rule->un_ty.L3L4.is.tcp._dstPortLowerBound;
		}
		else if(NEED_WRITE_L4DATA_INTO_UDP_FIELDS(output_acl_rule->ruleType_))
		{
			acl_field_dport_end		= &output_acl_rule->un_ty.L3L4.is.udp._dstPortUpperBound;
			acl_field_dport_start 	= &output_acl_rule->un_ty.L3L4.is.udp._dstPortLowerBound;
		}
	
		if(input_match_data->match_field.L4._dport_start==0
			&& input_match_data->match_field.L4._dport_end==0)
		{			
			*acl_field_dport_end		= 0xFFFF;
			*acl_field_dport_start	= 0x0000;			
		}
		else
		{			
			*acl_field_dport_end		= input_match_data->match_field.L4._dport_end;
			*acl_field_dport_start	= input_match_data->match_field.L4._dport_start;		
		}
	}

	#ifdef DBG_RTL865X_HWNAT
	DBG_RTL865X_HWNAT_PRK("(%s)------After convert ----------\n",__func__);
	rtl865x_showACL_DataField(&output_acl_rule->un_ty,output_acl_rule->ruleType_,0);
	#endif

	return output_acl_rule;
}



/* 
	FUNC 	: _rtl865x_aclconvert_convert()
	USAGE 	: Convert the input matching data to Ouput 865x acl , and decide which netif(s) this acl has to add on
	
		Note. 
			1. We assume that 865x netif table decision is vlan-based
			2. The caller pass in ptr output_acl_rule , output_netif_list must be NULL first
				If return failed, this func will clean output_acl_rule, output_netif_list by itself
*/
static int _rtl865x_aclconvert_convert(rtl865x_aclconvert_match_data_t* input_match_data		,unsigned int input_action_type
											,rtl865x_aclconvert_action_t* 	input_action_data, rtl865x_AclRule_t** output_acl_rule)
{
	if((*output_acl_rule)!=NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto convert_failed;
	}	

	#ifdef DBG_RTL865X_HWNAT
	DBG_RTL865X_HWNAT_PRK("(%s)------before reducing ----------\n",__func__);
	_rtl865x_aclconvert_show_matchdata(input_match_data);
	#endif

	/* Step1. Postpone pasring some fields here, let it easier to create a 865x acl rule (only data filed) 

		<Note.>
			Postpone rule 1 : Reduce vlan matching in ACL
				Because we use vlan-based-netif decision, we will add this acl to the netif with the corresponding vid

			Postpone rule 2 : Reduce in-phyport matching if the user does not care about it

		These fields would be prcoess at step.3
	*/
	{
		rtl865x_aclconvert_match_data_t temp_input_data;	
		memcpy(&temp_input_data,input_match_data,sizeof(rtl865x_aclconvert_match_data_t));
		if(temp_input_data.match_field.L2._vlanidMask)	
			temp_input_data.match_field.L2._vlanidMask = 0;		
		
		if(temp_input_data.match_field.PHY._portmask && temp_input_data.accept_other_port)
			temp_input_data.match_field.PHY._portmask = 0;		
		
		(*output_acl_rule) = __rtl865x_aclconvert_convert(&temp_input_data);
		if((*output_acl_rule)==NULL)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto convert_failed;
		}
	}

	/* Step 2. Fill in other fields in acl */
	(*output_acl_rule)->pktOpApp_ 	= RTL865X_ACL_ALL_LAYER;
	(*output_acl_rule)->direction_ 	= RTL865X_ACL_INGRESS;	
	switch(input_action_type)
	{
		case RTL865X_ACLCONVERT_ACTION_PERMIT:	
			(*output_acl_rule)->actionType_	= RTL865X_ACL_PERMIT;		
			break;
		case RTL865X_ACLCONVERT_ACTION_TRAP:
			(*output_acl_rule)->actionType_	= RTL865X_ACL_TOCPU;
			break;
		case RTL865X_ACLCONVERT_ACTION_REDIRECT:
			(*output_acl_rule)->actionType_	= RTL865X_ACL_DEFAULT_REDIRECT;
			(*output_acl_rule)->nexthopIdx_ = input_action_data->nexthop_entry_index;	
			break;
		case RTL865X_ACLCONVERT_ACTION_PRIORITY:
			(*output_acl_rule)->actionType_	= RTL865X_ACL_PRIORITY;
			(*output_acl_rule)->priority_ 	= input_action_data->acl_prioority;	
			break;
		case RTL865X_ACLCONVERT_ACTION_CHANGEVID:
			(*output_acl_rule)->actionType_	= RTL865X_ACL_VID;
			(*output_acl_rule)->vid_ 	= input_action_data->change_vid;	
			break;
		default:
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto convert_failed;	
	}

	return 0;

convert_failed:
	if(*output_acl_rule)
		kfree(*output_acl_rule);
	return -1;
}


/* 
	FUNC 	: rtl865x_aclconvert_convert()
	USAGE 	: Convert "before data" to "after data" in aclconvert_entry
	
		Note.  
			to_temp = 0  : put "after data" in after_acl_rule 		, after_target_netif_listhead
			to_temp = 1  : put "after data" in __temp_acl_rule__ 	, __temp_target_netif_listhead__
*/
static int rtl865x_aclconvert_convert(rtl865x_aclconvert_entry_t *aclconvert_entry, int to_temp)
{
	rtl865x_AclRule_t* 	after_acl_rule = NULL;
	int 					after_netif_num=0;	

	DBG_RTL865X_HWNAT_PRK("Enter %s (to_temp:%d)\n",__func__,to_temp);
	#ifdef DBG_RTL865X_HWNAT
	_rtl865x_aclconvert_show(aclconvert_entry);
	#endif

	/* sanitity check */
	if(!aclconvert_entry)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	if(!aclconvert_entry->match_data)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	if((aclconvert_entry->action_type == RTL865X_ACLCONVERT_ACTION_REDIRECT 
		|| aclconvert_entry->action_type == RTL865X_ACLCONVERT_ACTION_PRIORITY
		|| aclconvert_entry->action_type == RTL865X_ACLCONVERT_ACTION_CHANGEVID
		) 
		&& !aclconvert_entry->action_data)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(to_temp)
	{
		if(aclconvert_entry->__temp_acl_rule__)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)BUG, __temp_acl_rule__  has data ??\n",__func__,__LINE__);
			return -1;
		}	
	}
	else
	{
		if(aclconvert_entry->after_acl_rule)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)BUG, after_acl_rule  has data ??\n",__func__,__LINE__);
			return -1;
		}
	}

	/* start converting */
	if(_rtl865x_aclconvert_convert(aclconvert_entry->match_data,aclconvert_entry->action_type
										,aclconvert_entry->action_data,&after_acl_rule)==0)
	{	
		int 	i;
	
		if(to_temp)
			aclconvert_entry->__temp_acl_rule__ 	= after_acl_rule;
		else
			aclconvert_entry->after_acl_rule 		= after_acl_rule;

		return 0;
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

}

/* 
	FUNC 	: rtl865x_aclconvert_convert_clean()
	USAGE 	: clean "after data" in aclconvert_entry
	
		Note.  
			clean_temp = 0  : clean after_acl_rule 		, after_target_netif_listhead
			clean_temp = 1  : clean __temp_acl_rule__ 	, __temp_target_netif_listhead__
*/
static void rtl865x_aclconvert_convert_clean(rtl865x_aclconvert_entry_t *aclconvert_entry, int clean_temp)
{
	rtl865x_AclRule_t** 	acl_rule_ptr;

	if(clean_temp)
		acl_rule_ptr				= &aclconvert_entry->__temp_acl_rule__;
	else
		acl_rule_ptr				= &aclconvert_entry->after_acl_rule;	

	if(*acl_rule_ptr)		
		kfree(*acl_rule_ptr);		
}

/*
	FUNC	: _rtl865x_aclconvert_insert_acl
	USAGE	: Add after_acl_rule on after_target_netif in asic
*/
static int _rtl865x_aclconvert_insert_acl(rtl865x_aclconvert_entry_t *aclconvert_entry)
{
	rtl865x_aclconvert_target_netif_entry_t *target_netif_entry;

	if(aclconvert_entry->after_acl_rule == NULL )
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}


		if(aclconvert_entry->aclchain_priority == RTL865X_ACL_USER_USED)
		{
		if(rtl865x_add_aclByVid(aclconvert_entry->after_acl_rule,RTL_LANVLANID,aclconvert_entry->aclchain_priority,1,0)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
			}
		}
		else
		{
		if(rtl865x_add_aclByVid(aclconvert_entry->after_acl_rule,RTL_LANVLANID,aclconvert_entry->aclchain_priority,1,1)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}
	}

	return 0;
}



/*
	FUNC	: _rtl865x_aclconvert_remove_acl
	USAGE	: Delete after_acl_rule on after_target_netif

		Note. It just delete acl according to "after data", the user MUST call rtl865x_aclconvert_convert_clean() to free "after data"
*/
static int _rtl865x_aclconvert_remove_acl(rtl865x_aclconvert_entry_t *aclconvert_entry)
{
	rtl865x_aclconvert_target_netif_entry_t *target_netif_entry,*target_netif_next;

	if(aclconvert_entry->after_acl_rule == NULL )
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_del_aclByVid(aclconvert_entry->after_acl_rule,RTL_LANVLANID,aclconvert_entry->aclchain_priority)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	return 0;
		}

int rtl865x_aclconvert_change_pvid(unsigned int* pvid_array)
{
	int i;
	rtl865x_aclconvert_entry_t *aclconvert_entry;
	
	DBG_RTL865X_HWNAT_PRK("Enter %s  (",__func__);
	for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
	{
		DBG_RTL865X_HWNAT_PRK("p%d:%d   ",i,pvid_array[i]);
	}
	DBG_RTL865X_HWNAT_PRK(")\n");
	
	
	if(rtl865x_aclconvert_pvid_array[0]==-1) /* pvid array has not been initialized */
	{	
		if(list_empty(&rtl865x_aclconvert_listhead))
		{		
			memcpy(rtl865x_aclconvert_pvid_array,pvid_array,sizeof(rtl865x_aclconvert_pvid_array));
			return 0; /* only initialize pvid array */
		}
		else
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)BUG, there existed acl convert data but pvid array has not been initialized ??\n",__func__,__LINE__);
			goto change_failed;
		}
	}
	else
	{
		for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
		{			
			if(rtl865x_aclconvert_pvid_array[i] != pvid_array[i])
			{				
				if(list_empty(&rtl865x_aclconvert_listhead))
				{
					memcpy(rtl865x_aclconvert_pvid_array,pvid_array,sizeof(rtl865x_aclconvert_pvid_array));
					return 0; /* only change pvid array */
				}
				else
					break;
			}
		}
	}
	
	memcpy(rtl865x_aclconvert_pvid_array,pvid_array,sizeof(rtl865x_aclconvert_pvid_array));
	
	return 0;

change_failed:
	/* clean all temp data */
	list_for_each_entry(aclconvert_entry,&rtl865x_aclconvert_listhead,AclConvertList) 
	{	
		rtl865x_aclconvert_convert_clean(aclconvert_entry,1);	
	}
	return -1;
}

/*
	FUNC 	: rtl865x_aclconvert_add
	USAGE	: This API will help you convert general data format to 865x ACL format 

	NOTE. 
		1. The caller can free match_data,action_data after calling , it will memcpy these data structure
		2. It's caller's responsibility :
			(1) use rtl865x_aclconvert_change_pvid first to tell me the new pvid setting
			(2) setup netif table first before call this function
*/
int rtl865x_aclconvert_add(unsigned int action_type, rtl865x_aclconvert_match_data_t* match_data, rtl865x_aclconvert_action_t* action_data
									,int aclchain_priority)
{	
	rtl865x_aclconvert_entry_t *aclconvert_entry=NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__);

	if(match_data==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;	
	}

	if( RTL865x_ACLCONVERT_ACTION_NEED_EXTRA_DATA(action_type) 	&&  action_data==NULL)	
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}

	/* duplicate check */
	list_for_each_entry(aclconvert_entry,&rtl865x_aclconvert_listhead,AclConvertList)
	{
		if(action_type == aclconvert_entry->action_type
			&& (memcmp(match_data,aclconvert_entry->match_data,sizeof(rtl865x_aclconvert_match_data_t))==0)
			&& aclchain_priority == aclconvert_entry->aclchain_priority)
		{
	
			DBG_RTL865X_HWNAT_PRK("(%s) ACL duplicate!!! \n",__func__);
			return -1;
		}
	}	
	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_ACL)
	{
	printk("-----------  Data ---------------- \n");
	printk("aclchain_priority:%d \n",aclchain_priority);
	_rtl865x_aclconvert_show_action(action_type,action_data);
	_rtl865x_aclconvert_show_matchdata(match_data);
	printk("---------------------------------- \n");
	}
	
	aclconvert_entry = kmalloc(sizeof(rtl865x_aclconvert_entry_t), GFP_KERNEL);
	memset(aclconvert_entry,0,sizeof(rtl865x_aclconvert_entry_t));
	INIT_LIST_HEAD(&aclconvert_entry->AclConvertList);
	aclconvert_entry->action_type		= action_type;
	aclconvert_entry->aclchain_priority	= aclchain_priority;
	aclconvert_entry->match_data = kmalloc(sizeof(rtl865x_aclconvert_match_data_t)	, GFP_KERNEL);
	memcpy(aclconvert_entry->match_data,match_data,sizeof(rtl865x_aclconvert_match_data_t));
	if( RTL865x_ACLCONVERT_ACTION_NEED_EXTRA_DATA(action_type) 	)	
	{
		aclconvert_entry->action_data = kmalloc(sizeof(rtl865x_aclconvert_action_t)		, GFP_KERNEL);		
		memcpy(aclconvert_entry->action_data,action_data,sizeof(rtl865x_aclconvert_action_t));
	}

	if(rtl865x_aclconvert_convert(aclconvert_entry,0)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;	
	}

	if(_rtl865x_aclconvert_insert_acl(aclconvert_entry)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;	
	}

	list_add_tail(&aclconvert_entry->AclConvertList,&rtl865x_aclconvert_listhead);	
	
	return 0;
	
add_failed:
	if(aclconvert_entry)
	{
		if(aclconvert_entry->match_data)
			kfree(aclconvert_entry->match_data);
		if(aclconvert_entry->action_data)
			kfree(aclconvert_entry->action_data);
		rtl865x_aclconvert_convert_clean(aclconvert_entry,0);	
		kfree(aclconvert_entry);
	}
	return -1;	
}

int rtl865x_aclconvert_del(unsigned int action_type, rtl865x_aclconvert_match_data_t* match_data, rtl865x_aclconvert_action_t* action_data
									,int aclchain_priority)
{
	rtl865x_aclconvert_entry_t *aclconvert_entry,*aclconvert_entry_nxt;

	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__);

	if(match_data==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;	
	}

	if( RTL865x_ACLCONVERT_ACTION_NEED_EXTRA_DATA(action_type) && action_data==NULL)	
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_ACL)
	{
		printk("-----------  Data ---------------- \n");
		printk("aclchain_priority:%d \n",aclchain_priority);
		_rtl865x_aclconvert_show_action(action_type,action_data);
		_rtl865x_aclconvert_show_matchdata(match_data);
		printk("---------------------------------- \n");
	}

	list_for_each_entry_safe(aclconvert_entry,aclconvert_entry_nxt,&rtl865x_aclconvert_listhead,AclConvertList)
	{
		if(action_type == aclconvert_entry->action_type
			&& (memcmp(match_data,aclconvert_entry->match_data,sizeof(rtl865x_aclconvert_match_data_t))==0)
			&& aclchain_priority == aclconvert_entry->aclchain_priority)
		{
			if( RTL865x_ACLCONVERT_ACTION_NEED_EXTRA_DATA(action_type) )
			{
				if(memcmp(action_data,aclconvert_entry->action_data,sizeof(rtl865x_aclconvert_action_t))!=0)
					continue;
			}

			DBG_RTL865X_HWNAT_PRK("(%s) Delete SUCCESS!!! \n",__func__);
			
			_rtl865x_aclconvert_remove_acl(aclconvert_entry);
			rtl865x_aclconvert_convert_clean(aclconvert_entry,0);
			if(aclconvert_entry->match_data)
				kfree(aclconvert_entry->match_data);
			if(aclconvert_entry->action_data)
				kfree(aclconvert_entry->action_data);			
			list_del(&aclconvert_entry->AclConvertList);
			kfree(aclconvert_entry);
			break;
		}
	}
	return 0;
}

int rtl865x_aclconvert_init(void)
{
	int i;	

	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__);
	
	INIT_LIST_HEAD(&rtl865x_aclconvert_listhead);
	for(i=0;i<RTL865X_TOTAL_PORT_NUM;i++)
		rtl865x_aclconvert_pvid_array[i] = -1;

	return 0;
}

/*******************************
**** IPv6 HWACC ***********
*******************************/

#if 0 //defined(CONFIG_RTL_FLOW_BASE_HWNAT_V6UNICAST)
static int32 _rtl865x_synFBv6RouteToAsic(rtl8198C_v6route_t *rt_t)
{
	rtl8198C_tblAsicDrv_ipv6routingParam_t asic_t;

	memset(&asic_t, 0, sizeof(rtl8198C_tblAsicDrv_ipv6routingParam_t));

	if(rt_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}
	
	/*common information*/
	ipv6_addr_set(&asic_t.ipAddr,rt_t->ipAddr.s6_addr32[0],rt_t->ipAddr.s6_addr32[1],rt_t->ipAddr.s6_addr32[2],rt_t->ipAddr.s6_addr32[3]);
	asic_t.ipMaskNum	= rt_t->ipMask;
	asic_t.process 		= rt_t->process;
	
	return rtl8198C_setAsicIpv6Routing(rt_t->asicIdx, &asic_t);	
	
}

static int32 _rtl865x_v6Route_ref(struct in6_addr *ipAddr, int prefixLen, int process, int* output_index)
{
	int entryIdx=0;	
	rtl8198C_v6route_t *entry;
	rtl8198C_v6route_t *entry_new = NULL;

	/* duplicete check */
	for(entryIdx=0;entryIdx<RT_DRV_ENTRY_NUM;entryIdx++)
	{
		entry = &rtTbl[entryIdx];
		if(entry->ref_count>0 && entry->process==process && entry->ipAddr== ipAddr && entry->ipMask== ipMask
			&& entry->is_internal== is_internal)
		{
			entry->ref_count++;
			*output_index = entryIdx;
			return 0;
		}
		entry = entry->next;
		entryIdx++;
	}


	/* find an empty entry */
	for(entryIdx=0;entryIdx<RT_DRV_ENTRY_NUM;entryIdx++)
	{
		entry = &rtTbl[entryIdx];
		if(entry->ref_count==0)
		{
			entry_new = entry;
			break;
		}
		entry = entry->next;
	}

	if(entry_new==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}


	entry_new->ref_count 	= 1;
	entry_new->process	= process;
	entry_new->ipAddr	= ipAddr;
	entry_new->ipMask	= ipMask;
	entry_new->is_internal	= is_internal;

	if(_rtl865x_synFBv6RouteToAsic(entry_new)==0)
	{
		*output_index = entryIdx;
		return 0;
	}
	else
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d )\n",__func__,__LINE__);
		return -1;
	}
	
}

static int _rtl865x_hwnat_v6ip_arrange(void)
{

	if(!list_empty(&rtl865x_hwnat_v6ip_watching_list))
	{	
		rtl865x_hwnat_v6ip_entry_t* v6ip_entry_ptr;

		list_for_each_entry(v6ip_entry_ptr,&rtl865x_hwnat_v6ip_watching_list,v6IPEntryList)
		{
			if(_rtl865x_v6Route_ref(&v6ip_entry_ptr->ip, v6ip_entry_ptr->prefixLen,&rtl865x_hwnat_v6ip_ref_index)!=0)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return -1;
			}
		}
	}

	return 0;
}

int rtl865x_hwnat_v6ip_ref(struct in6_addr *ip)
{
	rtl865x_hwnat_v6ip_entry_t* v6ip_entry_ptr;
	rtl865x_hwnat_v6ip_entry_t* v6ip_entry_new=NULL;


	DBG_RTL865X_HWNAT_PRK("Enter %s (ip:%pI6)\n",__func__,ip.s6_addr);

	/* duplite check */
	list_for_each_entry(v6ip_entry_ptr,&rtl865x_hwnat_v6ip_watching_list,v6IPEntryList)
	{
		if( ipv6_addr_equal(&v6ip_entry_ptr->ipip)
		{
			v6ip_entry_ptr->ref_count++;
			return 0;
		}				
	}
	/* create a new one */
	v6ip_entry_new = kmalloc(sizeof(rtl865x_hwnat_v6ip_entry_t), GFP_KERNEL);
	ipv6_addr_set(&v6ip_entry_new->ip,ip->s6_addr32[0],ip->s6_addr32[1],ip->s6_addr32[2],ip->s6_addr32[3]);
	v6ip_entry_new->ref_count	= 1;
	INIT_LIST_HEAD(&v6ip_entry_new->v6IPEntryList);
	list_add_tail(&v6ip_entry_new->v6IPEntryList,&rtl865x_hwnat_v6ip_watching_list);

	if(_rtl865x_hwnat_v6ip_arrange()!=0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto ref_failed;
	}

	return 0;

ref_failed:
	if(v6ip_entry_new)
	{
		list_del(&v6ip_entry_new->v6IPEntryList);
		kfree(v6ip_entry_new);
	}
	return -1;
}

int rtl865x_hwnat_v6ip_init(void)
{
	INIT_LIST_HEAD(&rtl865x_hwnat_v6ip_watching_list);
	return 0;
}

static int32 _rtl865x_v6NxtHop_clear(rtl865x_nextHopEntry_t *entry_t)
{	
	rtl8198C_tblAsicDrv_v6NexthopParam_t asic;

	if(entry_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("BUG , Leave %s @ %d\n",__func__,__LINE__);
		return -1;	
	}

	memset(&asic, 0, sizeof(rtl8198C_tblAsicDrv_v6NexthopParam_t));
	rtl8198C_setAsicNexthop6(entry_t->entryIndex,  &asic);
	DBG_RTL865X_HWNAT_PRK("(%s %d)(clear_asic_entry idx:%d)\n",__func__,__LINE__,entry_t->entryIndex);
	return 0;
}

static int32 _rtl865x_v6NxtHop_set(rtl8198C_v6nextHopEntry_t *entry_t)
{
	rtl8198C_tblAsicDrv_v6NexthopParam_t asic;
	rtl865x_netif_local_t *netif;
	
	int l2_row;
	int l2_col;
	int32 ipIdx = 0;
	int dvid_index;
	
	memset(&asic, 0, sizeof(rtl8198C_tblAsicDrv_v6NexthopParam_t));

	if(entry_t == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("BUG , Leave %s @ %d\n",__func__,__LINE__);
		goto set_failed;
	}

	/*  L2 index  */
	if(rtl865x_get_hwl2_index(entry_t->nxthop_mac_fid,(ether_addr_t *)(entry_t->nxthop_mac),&l2_row,&l2_col)!=0)
	{

		DBG_RTL865X_HWNAT_PRK("(%s %d) it does not exist in L2 table, create it ! \n",__func__,__LINE__);

		/* create l2 entry with mbr=0 (for hw to autolearn its mbr) */
		if(rtl865x_addL2Addr(RTL_WAN_FID,(ether_addr_t *)(entry_t->nxthop_mac)	,(1<<RTL865x_VIRTUAL_CPU_PORT)  ,0x0 )!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto set_failed;
		}
		

		/* get index again! */
		if(rtl865x_get_hwl2_index(entry_t->nxthop_mac_fid,(ether_addr_t *)(entry_t->nxthop_mac),&l2_row,&l2_col)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto set_failed;
		}
	}		
	asic.nextHopRow		= l2_row;
	asic.nextHopColumn	= l2_col;

	/* dst_vid index */
	netif = _rtl865x_getNetifByVID(entry_t->dst_vid);
	if(netif==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto deref_extip_before_exit;
	}	
	asic.dvid 	= netif->asicIdx;
	
	/* pppoe session index */	
	if (entry_t->type == RTL865x_NXTHOP_TYPE_ETHER)
	{
		asic.isPppoe = FALSE;
		asic.pppoeIdx = 0;
	}
	else
	{		
		int32 pppidx = 0;

		if(rtl865x_ppp_ref(entry_t->pppoe_id,&pppidx)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto deref_extip_before_exit;
		}	

		asic.isPppoe	= TRUE;
		asic.pppoeIdx	= pppidx;
	}

	rtl8198C_setAsicNexthop6(entry_t->entryIndex,  &asic);

	DBG_RTL865X_HWNAT_PRK("(Success)Leave %s \n",__func__);
	return 0;

set_failed:
	DBG_RTL865X_HWNAT_PRK("Leave %s %d failed\n",__func__,__LINE__);
	return -1;
}

int rtl865x_v6NxtHop_ref(uint32 attr, uint32 type, char* nxthop_mac, int nxthop_mac_fid ,int pppoe_id ,struct in6_addr extip ,int dst_vid, int* output_index)
{
	int entryIdx;
	rtl865x_nextHopEntry_t *entry = NULL, *entry1 = NULL;
	rtl8198C_v6nextHopEntry_t *nxtHopTbl = rtl8198C_getv6NexthopList();

	DBG_RTL865X_HWNAT_PRK("Enter %s (IF_ETHER : attr:%s  nxthop_type:%s  nxthop_mac:%02X:%02X:%02X:%02X:%02X:%02X(fid:%d)  \n\
					pppoe_id:%d   dst_vid:%d   extIP:%pI6 )\n",__func__
		,(attr == RTL865x_NXTHOP_TYPE_ATTR_L3)?"For Routing":"For ACL"
		,(type == RTL865x_NXTHOP_TYPE_ETHER)?"Ethernet":"PPPoE"
		,nxthop_mac[0],nxthop_mac[1],nxthop_mac[2],nxthop_mac[3],nxthop_mac[4],nxthop_mac[5],nxthop_mac_fid
		,pppoe_id,dst_vid,&extip);

	/* sanity check */
	if(type!=RTL865x_NXTHOP_TYPE_ETHER && type!=RTL865x_NXTHOP_TYPE_PPPOE)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}

	if(attr!=RTL865x_NXTHOP_TYPE_ATTR_L3 && attr!=RTL865x_NXTHOP_TYPE_ATTR_ACL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}	

	/* duplicate check  */
	for(entryIdx = 0; entryIdx < NXTHOP_ENTRY_NUM; entryIdx++)
	{
		entry = &nxtHopTbl[entryIdx];	

		if(entry->refCnt>0 && entry->attr==attr && entry->type== type && !memcmp(entry->nxthop_mac,nxthop_mac,ETHER_ADDR_LEN)
			&& entry->nxthop_mac_fid	== nxthop_mac_fid && entry->pppoe_id == pppoe_id && ipv6_addr_equal(&entry->extip,&extip)
			&& entry->dst_vid== dst_vid)
		{
			nxtHopTbl[entryIdx].refCnt ++;
			if(attr==RTL865x_NXTHOP_TYPE_ATTR_L3)
				nxtHopTbl[entryIdx+1].refCnt ++;

			*output_index = entryIdx;
			return 0;
		}		
	}
	
	/* find the empty entry */
	for(entryIdx = 0; entryIdx < NXTHOP_ENTRY_NUM; entryIdx++)
	{
		if(nxtHopTbl[entryIdx].refCnt== 0)
		{
			switch(attr)
			{
				/*  if this nexthop table  is for L3 table to refer, the index should be even and the using number is 2
                                                if ....                               is for acl redirect , the using number is only 1 
				*/
				case RTL865x_NXTHOP_TYPE_ATTR_L3:
					if( entryIdx%2 == 0 && (entryIdx + 1) < NXTHOP_ENTRY_NUM &&  nxtHopTbl[entryIdx+1].refCnt == 0)
					{
						entry = &nxtHopTbl[entryIdx];
						goto found;
					}
					break;
					
				case RTL865x_NXTHOP_TYPE_ATTR_ACL:
					entry = &nxtHopTbl[entryIdx];
					goto found;
					break;
					
				default:
					printk("attr(%d) is not support.....\n",attr);
					break;
			}
		}
	}

	/*if not found proper nextHop entry, return*/
	entry = NULL;

found:
	if(entry == NULL)
	{
		DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return RTL_EINVALIDINPUT)\n",__func__,__LINE__);
		return RTL_ENOFREEBUFFER;
	}

	entry->entryIndex 	= entryIdx;
	entry->type 	= type;
	ipv6_addr_set(&entry->extip,extip.s6_addr32[0],extip.s6_addr32[1],extip.s6_addr32[2],extip.s6_addr32[3]);
	entry->attr 			= attr;
	entry->dst_vid		= dst_vid;
	memcpy(entry->nxthop_mac,nxthop_mac,ETHER_ADDR_LEN);
	entry->nxthop_mac_fid	= nxthop_mac_fid;
	entry->pppoe_id		= pppoe_id;

	if(attr == RTL865x_NXTHOP_TYPE_ATTR_L3)
	{
		entry1 = &nxtHopTbl[entryIdx+1];
		memcpy(entry1,entry,sizeof(rtl865x_nextHopEntry_t));
		entry1->entryIndex = entryIdx + 1;

		if(_rtl865x_v6NxtHop_set(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		if(_rtl865x_v6NxtHop_set(entry1)!=0)
		{
			_rtl865x_v6NxtHop_clear(entry);
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		entry->refCnt		= 1;	
		entry1->refCnt		= 1;	
	}
	else
	{
		if(_rtl865x_v6NxtHop_set(entry)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("Leave %s @ %d (return FAILED)\n",__func__,__LINE__);
			return -1;
		}	

		entry->refCnt		= 1;	
	}
	
	*output_index = entryIdx;
	return 0;
}

void rtl865x_hwnat_v6Unicast_hwacc_dumpdata(rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t* input_data)
{
	printk("\t(Before)\n");
	printk("\t dmac: %2X:%2X:%2X:%2X:%2X:%2X ,vid : %d ,pppoe_id :%d \n\
			src: %pI6:%d   dst:%pI6:%d   protocol:%d	type:%d \n"
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2],input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5],input_data->match_vid,input_data->match_pppoe_id
		,&input_data->match_src_ip.s6_addr,input_data->match_src_port,&input_data->match_dst_ip.s6_addr,input_data->match_dst_port,input_data->match_l4proto , input_data->type);

	printk("\t(After)\n");
	printk("\t smac: %2X:%2X:%2X:%2X:%2X:%2X dmac: %2X:%2X:%2X:%2X:%2X:%2X	,vid : %d ,pppoe_id :%d \n\
			src: %pI6:%d   dst:%pI6:%d \n"
		,input_data->output_src_mac[0],input_data->output_src_mac[1],input_data->output_src_mac[2],input_data->output_src_mac[3],input_data->output_src_mac[4],input_data->output_src_mac[5]
		,input_data->output_dst_mac[0],input_data->output_dst_mac[1],input_data->output_dst_mac[2],input_data->output_dst_mac[3],input_data->output_dst_mac[4],input_data->output_dst_mac[5],input_data->output_vid,input_data->output_pppoe_id
		,&input_data->output_src_ip.s6_addr,input_data->output_src_port,&input_data->output_dst_ip.s6_addr,input_data->output_dst_port);
	
}

rtl865x_hwnat_v6Unicast_hwacc_entry_t* rtl865x_hwnat_v6Unicast_hwacc_getEntry(
	rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_v6Unicast_hwacc_entry_t *v6hwacc_entry_ptr;

	list_for_each_entry(v6hwacc_entry_ptr,&rtl865x_hwnat_v6Unicast_hwacc_listhead,v6UnicastEntryList)
	{
		if(!memcmp(input_data,&(v6hwacc_entry_ptr->user_data),sizeof(rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t))	)
		{	
			return v6hwacc_entry_ptr;
		}	
	}

	return NULL;
}

int rtl865x_hwnat_v6Unicast_hwacc_add(rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t* input_data)	
{
	rtl865x_hwnat_v6Unicast_hwacc_entry_t* v6hwacc_entry_new= NULL;
	rtl865x_aclconvert_match_data_t	aclconvert_match_data;
	rtl865x_aclconvert_action_t		aclconvert_refirect_action;

	int			_upstream;
	int			_lan_vid;
	char*		_lan_gmac;
	int			_wan_vid;
	char*		_wan_gmac;
	char*		_nxt_mac;
	struct in6_addr	_intIP;
	struct in6_addr	_remIP;
	struct in6_addr	_extIP;
	unsigned int	_intPort;
	unsigned int	_remPort;
	unsigned int	_extPort;
	int			_isTCP;
	int			_pppoe_id;
	

	DBG_RTL865X_HWNAT_PRK("Enter %s @ %d \n",__func__,__LINE__);
	#ifdef DBG_HWACCAPI
	rtl865x_hwnat_v6Unicast_hwacc_dumpdata(input_data);
	#endif	

	/* duplicate check */
	if(rtl865x_hwnat_v6Unicast_hwacc_getEntry(input_data)!=NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}	


	/* create a new entry */
	v6hwacc_entry_new = kmalloc(sizeof(rtl865x_hwnat_v6Unicast_hwacc_entry_t), GFP_KERNEL);
	INIT_LIST_HEAD(&v6hwacc_entry_new->v6UnicastEntryList);	
	memcpy(&(v6hwacc_entry_new->user_data) , input_data , sizeof(rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t));
	v6hwacc_entry_new->ref_gmac_1_vid 	= -1;
	v6hwacc_entry_new->ref_gmac_2_vid 	= -1;
	v6hwacc_entry_new->ref_napt_idx		= -1;
	v6hwacc_entry_new->ref_nexthop_idx	= -1;
	v6hwacc_entry_new->ref_ppp_idx		= -1;
	v6hwacc_entry_new->ref_lanip			= 0xFFFFFFFF;	

	/* sanity check  */
	switch(input_data->type)
	{
		case RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN:
			/* sanity check */
			if(input_data->match_pppoe_id!=-1)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process pppoe pkt when upstream)\n",__func__,__LINE__);
				goto add_failed;
			}

			if(!ipv6_addr_equal(&input_data->match_dst_ip,&input_data->output_dst_ip))
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process DNAT)\n",__func__,__LINE__);
				goto add_failed;
			}	

			/* parse data */
			_upstream	= 1;
			_lan_vid	= input_data->match_vid;
			_lan_gmac	= input_data->match_dst_mac;
			_wan_vid	= (input_data->output_vid == -1)?RTL_WANVLANID:input_data->output_vid;
			_wan_gmac	= input_data->output_src_mac;
			_nxt_mac	= input_data->output_dst_mac;

			ipv6_addr_set(&_intIP,input_data->match_src_ip.s6_addr32[0],input_data->match_src_ip.s6_addr32[1],input_data->match_src_ip.s6_addr32[2],input_data->match_src_ip.s6_addr32[3]);
			_intPort	= input_data->match_src_port;
			ipv6_addr_set(&_remIP,input_data->match_dst_ip.s6_addr32[0],input_data->match_dst_ip.s6_addr32[1],input_data->match_dst_ip.s6_addr32[2],input_data->match_dst_ip.s6_addr32[3]);
			_remPort	= input_data->match_dst_port;
			ipv6_addr_set(&_extIP,input_data->output_src_ip.s6_addr32[0],input_data->output_src_ip.s6_addr32[1],input_data->output_src_ip.s6_addr32[2],input_data->output_src_ip.s6_addr32[3]);
			_extPort	= input_data->output_src_port;
			_isTCP		= (input_data->match_l4proto==IPPROTO_TCP)?1:0;	
			if(input_data->output_pppoe_id != -1)
				_pppoe_id 	= input_data->output_pppoe_id;
			else
				_pppoe_id	= -1;						
			
			break;

		case RTL865X_HWNAT_TYPE_L34_WAN_TO_LAN:
			/* sanity check */
			if(input_data->output_pppoe_id!=-1)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot output pppoe pkt when downstream)\n",__func__,__LINE__);
				goto add_failed;
			}

			if(!ipv6_addr_equal(&input_data->match_src_ip,&input_data->output_src_ip))
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process DNAT)\n",__func__,__LINE__);
				goto add_failed;
			}	

			/* parse data */
			_upstream	= 0;
			_lan_vid	= input_data->output_vid;
			_lan_gmac	= input_data->output_src_mac;
			_wan_vid	= (input_data->match_vid == -1)?RTL_WANVLANID:input_data->match_vid;
			_wan_gmac	= input_data->match_dst_mac;
			_nxt_mac	= input_data->output_dst_mac;


			ipv6_addr_set(&_intIP,input_data->output_dst_ip.s6_addr32[0],input_data->output_dst_ip.s6_addr32[1],input_data->output_dst_ip.s6_addr32[2],input_data->output_dst_ip.s6_addr32[3]);
			_intPort	= input_data->output_dst_port;
			ipv6_addr_set(&_remIP,input_data->match_src_ip.s6_addr32[0],input_data->match_src_ip.s6_addr32[1],input_data->match_src_ip.s6_addr32[2],input_data->match_src_ip.s6_addr32[3]);
			_remPort	= input_data->match_src_port;
			ipv6_addr_set(&_extIP,input_data->match_dst_ip.s6_addr32[0],input_data->match_dst_ip.s6_addr32[1],input_data->match_dst_ip.s6_addr32[2],input_data->match_dst_ip.s6_addr32[3]);
			_extPort	= input_data->match_dst_port;
			_isTCP		= (input_data->match_l4proto==IPPROTO_TCP)?1:0;	
			if(input_data->match_pppoe_id != -1)
				_pppoe_id 	= input_data->match_pppoe_id;
			else
				_pppoe_id	= -1;	
			
			break;

		default:			
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		
	}		

	/* gmac (LAN) ref */			
	if(rtl865x_hwnat_netifList_ref(_lan_vid,_lan_gmac,VLANMBR_EXCLUDE_WANPORT)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	v6hwacc_entry_new->ref_gmac_1_vid = _lan_vid;
	memcpy(v6hwacc_entry_new->ref_gmac_1_gmac,_lan_gmac,ETHER_ADDR_LEN);

	/* gmac (WAN) ref */
	if(rtl865x_hwnat_netifList_ref(_wan_vid,_wan_gmac,VLANMBR_EXCLUDE_LANPORT)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	v6hwacc_entry_new->ref_gmac_2_vid = _wan_vid;
	memcpy(v6hwacc_entry_new->ref_gmac_2_gmac,_wan_gmac,ETHER_ADDR_LEN);

	/* ref ppp/nexthop 
		upstream :  
			ppp wan 		: ref nexthop table (ppp type),  nexthop entry will refer to ppp table itself
			ether wan	: ref nexthop table (ether type)
		downstream:
			ppp wan 		: ref ppp table (ALE need pppoe info to parse pppoe tag packet)
			                            ref nexthop table (ether type)
			ether wan	: ref nexthop table (ether type)
	*/	
	if(_upstream)
	{
		if(_pppoe_id!=-1)
		{
			if(rtl865x_v6NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_PPPOE,_nxt_mac,RTL_LAN_FID
									,_pppoe_id,_extIP,_wan_vid
									,&(v6hwacc_entry_new->ref_nexthop_idx))!=0 )
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}
		else
		{
			if(rtl865x_v6NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_ETHER,_nxt_mac,RTL_LAN_FID
									,-1,_extIP,_wan_vid
									,&(v6hwacc_entry_new->ref_nexthop_idx))!=0 )
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}
	}
	else
	{
		if(_pppoe_id!=-1)
		{
			if(rtl865x_ppp_ref(_pppoe_id,&v6hwacc_entry_new->ref_ppp_idx)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}		

		if(rtl865x_v6NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_ETHER,_nxt_mac,RTL_LAN_FID
								,-1,_extIP,_lan_vid
								,&(v6hwacc_entry_new->ref_nexthop_idx))!=0 )
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}		
	}
	
	/* ref lan_ip */
	if(rtl865x_hwnat_v6ip_ref(&_intIP)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	v6hwacc_entry_new->ref_lanip = _intIP;

#if 0
	/* add redirect acl  */	
	_rtl865x_hwnat_L34Unicast_hwacc_create_aclconvert(v6hwacc_entry_new,&aclconvert_match_data,&aclconvert_refirect_action);	
	
	if(rtl865x_aclconvert_add(RTL865X_ACLCONVERT_ACTION_REDIRECT,&aclconvert_match_data
								,&aclconvert_refirect_action,RTL865X_ACL_USER_USED)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
#endif

	list_add_tail(&v6hwacc_entry_new->L34UnicastEntryList,&rtl865x_hwnat_v6Unicast_hwacc_listhead);

	return 0;

add_failed:
	if(v6hwacc_entry_new)
	{
		_rtl865x_hwnat_L34Unicast_hwacc_freeEntry(v6hwacc_entry_new);		
		kfree(v6hwacc_entry_new);
	}
	return -1;	

}
#endif

/*******************************
**** IPQoS HWACC ***********
*******************************/
#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
#define RTL865X_HWNAT_OUTPUTQOS_WAN_NUM	8
static rtl865x_hwnat_outputQoS_hwacc_t rtl_outputQoS_array[RTL865X_HWNAT_OUTPUTQOS_WAN_NUM];
int rtl865x_hwnat_OutputQoS_hwacc_get(int vid, int *type, int *swQid, int *dot1pRmk, int *dscpRmk, int *pri)
{
	int i;

	/* duplicate check */
	for(i=0;i<RTL865X_HWNAT_OUTPUTQOS_WAN_NUM;i++)
	{
		if(rtl_outputQoS_array[i].valid==1 && rtl_outputQoS_array[i].vid==vid)
			break;
	}

	if(i==RTL865X_HWNAT_OUTPUTQOS_WAN_NUM)
	{
//		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(type!=NULL)
		*type = rtl_outputQoS_array[i].type;
	if(swQid!=NULL)
		*swQid = rtl_outputQoS_array[i].swQid;
	if(dot1pRmk!=NULL)
		*dot1pRmk = rtl_outputQoS_array[i].dot1pRmk;
	if(dscpRmk!=NULL)
		*dscpRmk = rtl_outputQoS_array[i].dscpRmk;
	if(pri!=NULL)
		*pri = rtl_outputQoS_array[i].intPri;

	return 0;
}

int rtl865x_hwnat_OutputQoS_hwacc_add(int type,int vid,int swQid, int dot1pRmk, int dscpRmk)
{
	int ret;
	int i;

	DBG_RTL865X_HWNAT_PRK("Enter %s type:%d vid:%d swQid:%d 1pRmk:%d dscpRmk:%d @ %d\n",__func__, type, vid, swQid, dot1pRmk, dscpRmk,__LINE__);

	/* duplicate check */
	for(i=0;i<RTL865X_HWNAT_OUTPUTQOS_WAN_NUM;i++)
	{
		if(rtl_outputQoS_array[i].valid==1 && rtl_outputQoS_array[i].vid==vid)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			return -1;
		}
	}

	/* Find available entry */
	for(i=0;i<RTL865X_HWNAT_OUTPUTQOS_WAN_NUM;i++)
	{
		if(rtl_outputQoS_array[i].valid==0)
			break;
	}
	if(i==RTL865X_HWNAT_OUTPUTQOS_WAN_NUM)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	/* H/W priority to queue/1pRemarking/dscpRemarking mapping */
	if(swQid<0 || swQid>=RTL8651_OUTPUTQUEUE_SIZE)
		rtl_outputQoS_array[i].swQid = RTL865X_HWNAT_OUTPUTQOS_DEFAULT_SWQID;
	else
		rtl_outputQoS_array[i].swQid = swQid;

	ret = rtl865x_qosPriorityMappingGet(rtl_outputQoS_array[i].swQid,dot1pRmk,dscpRmk);
	if(ret == -1)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	// Enable remarking roughly
	if(dot1pRmk || dscpRmk)
		rtl865x_Qos_SetRemarking(1,1);

	rtl_outputQoS_array[i].type = type;
	rtl_outputQoS_array[i].vid = vid;
	rtl_outputQoS_array[i].intPri = ret;
	rtl_outputQoS_array[i].dot1pRmk = dot1pRmk;
	rtl_outputQoS_array[i].dscpRmk = dscpRmk;
	rtl_outputQoS_array[i].valid = 1;

	return 0;
}

int rtl865x_hwnat_OutputQoS_hwacc_del(int vid)
{
	int ret;
	int i;
	
	DBG_RTL865X_HWNAT_PRK("Enter %s vid:%d @ %d\n",__func__,vid,__LINE__);
	
	/* record mapping */
	for(i=0;i<RTL865X_HWNAT_OUTPUTQOS_WAN_NUM;i++)
	{
		if(rtl_outputQoS_array[i].valid==1 && rtl_outputQoS_array[i].vid==vid)
			break;
	}
	if(i==RTL865X_HWNAT_OUTPUTQOS_WAN_NUM)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)No entry Found, return FAILED\n",__func__,__LINE__);
		return -1;
	}

	rtl865x_qosPriorityMappingDeRef(rtl_outputQoS_array[i].intPri);
	memset(&rtl_outputQoS_array[i],0,sizeof(rtl865x_hwnat_outputQoS_hwacc_t));
		
	return 0;
}

#endif

/*******************************
**** L34 Unicast HWACC ***********
*******************************/

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST)
void rtl865x_hwnat_L34Unicast_hwacc_dumpdata(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data)
{
	printk("\t(Before)\n");
	printk("\t dmac: %2X:%2X:%2X:%2X:%2X:%2X ,vid : %d ,pppoe_id :%d \n\
			src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d   protocol:%d	type:%d \n"
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2],input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5],input_data->match_vid,input_data->match_pppoe_id
		,NIPQUAD(input_data->match_src_ip),input_data->match_src_port,NIPQUAD(input_data->match_dst_ip),input_data->match_dst_port,input_data->match_l4proto , input_data->type);

	printk("\t(After)\n");
	printk("\t smac: %2X:%2X:%2X:%2X:%2X:%2X dmac: %2X:%2X:%2X:%2X:%2X:%2X	,vid : %d ,pppoe_id :%d \n\
			src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d \n"
		,input_data->output_src_mac[0],input_data->output_src_mac[1],input_data->output_src_mac[2],input_data->output_src_mac[3],input_data->output_src_mac[4],input_data->output_src_mac[5]
		,input_data->output_dst_mac[0],input_data->output_dst_mac[1],input_data->output_dst_mac[2],input_data->output_dst_mac[3],input_data->output_dst_mac[4],input_data->output_dst_mac[5],input_data->output_vid,input_data->output_pppoe_id
		,NIPQUAD(input_data->output_src_ip),input_data->output_src_port,NIPQUAD(input_data->output_dst_ip),input_data->output_dst_port);
	
}

extern struct nat_table nat_tbl;
int rtl865x_delNaptConnectionByIndex(int del_index)
{
	struct nat_entry *nat_entry = &nat_tbl.nat_bucket[del_index];

	if(nat_entry->in==del_index || nat_entry->out==del_index)
	{		
	#ifdef CONFIG_RTL8676_HWQOS
		if(nat_entry->flags&NAT_PRIOTIY_VALID)
			rtl865x_qosPriorityMappingDeRef(nat_entry->priority);			
	#endif
		
		DBG_RTL865X_HWNAT_PRK("(%s)we found it !\n",__func__);

		rtl8651_delAsicNaptTcpUdpTable(del_index, del_index);
		nat_tbl.freeHWEntryNum++;
		
		memset(nat_entry, 0, sizeof(struct nat_entry));
	}

	return 0;

}

rtl865x_hwnat_L34Unicast_hwacc_entry_t* rtl865x_hwnat_L34Unicast_hwacc_getEntry(
	rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_L34Unicast_hwacc_entry_t *L34hwacc_entry_ptr;

	list_for_each_entry(L34hwacc_entry_ptr,&rtl865x_hwnat_L34Unicast_hwacc_listhead,L34UnicastEntryList)
	{
		if(!memcmp(input_data,&(L34hwacc_entry_ptr->user_data),sizeof(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t))	)
		{	
			return L34hwacc_entry_ptr;
		}	
	}

	return NULL;
}

static void _rtl865x_hwnat_L34Unicast_hwacc_freeEntry(rtl865x_hwnat_L34Unicast_hwacc_entry_t* L34hwacc_entry_free)
{
	rtl865x_aclconvert_match_data_t	aclconvert_match_data;
	rtl865x_aclconvert_action_t		aclconvert_refirect_action;

	if(unlikely(!L34hwacc_entry_free))
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)warning ! , no free entry \n",__func__,__LINE__);
		return;
	}

	if(L34hwacc_entry_free->ref_gmac_1_vid != -1)
		rtl865x_hwnat_netifList_deref(L34hwacc_entry_free->ref_gmac_1_vid,L34hwacc_entry_free->ref_gmac_1_gmac,VLANMBR_DONT_CARE);
	if(L34hwacc_entry_free->ref_gmac_2_vid != -1)
		rtl865x_hwnat_netifList_deref(L34hwacc_entry_free->ref_gmac_2_vid,L34hwacc_entry_free->ref_gmac_2_gmac,VLANMBR_DONT_CARE);
	if(L34hwacc_entry_free->ref_napt_idx != -1)
		rtl865x_delNaptConnectionByIndex(L34hwacc_entry_free->ref_napt_idx);
	if(L34hwacc_entry_free->ref_nexthop_idx != -1)
		rtl865x_NxtHop_deref_byIndex(L34hwacc_entry_free->ref_nexthop_idx);
	if(L34hwacc_entry_free->ref_ppp_idx != -1)
		rtl865x_ppp_deref_byIndex(L34hwacc_entry_free->ref_ppp_idx);
	if(L34hwacc_entry_free->ref_lanip!=0xFFFFFFFF)
		rtl865x_hwnat_lanip_deref(L34hwacc_entry_free->ref_lanip);
}

void _rtl865x_hwnat_L34Unicast_hwacc_create_aclconvert(rtl865x_hwnat_L34Unicast_hwacc_entry_t* input_entry,rtl865x_aclconvert_match_data_t* output_match,rtl865x_aclconvert_action_t* output_action)
{

	rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data = &input_entry->user_data;
	
	memset(output_action,0,sizeof(rtl865x_aclconvert_action_t));
	output_action->nexthop_entry_index = input_entry->ref_nexthop_idx;

	memset(output_match,0,sizeof(rtl865x_aclconvert_match_data_t));
	if(input_data->type == RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN)
	{
		output_match->match_field.PHY._portmask = RTL_LANPORT_MASK;
		output_match->accept_other_port = 1;
	}
	else
	{
		output_match->match_field.PHY._portmask = RTL_WANPORT_MASK;
		output_match->accept_other_port = 1;
	}

	output_match->match_field.L3._type_is_range 		= 0;
	output_match->match_field.L3.ip.mask._sip 		= input_data->match_src_ip;
	output_match->match_field.L3.ip.mask._sipMask 	= 0xFFFFFFFF;
	output_match->match_field.L3.ip.mask._dip 		= input_data->match_dst_ip;
	output_match->match_field.L3.ip.mask._dipMask 	= 0xFFFFFFFF;
	output_match->match_field.L3._ipProto 			= input_data->match_l4proto;
	output_match->match_field.L3._ipProtoMask 		= 0xFF;
	output_match->match_field.L4._sport_start			= input_data->match_src_port;
	output_match->match_field.L4._sport_end			= input_data->match_src_port;
	output_match->match_field.L4._dport_start			= input_data->match_dst_port;
	output_match->match_field.L4._dport_end			= input_data->match_dst_port;

	if(input_data->match_vid!=-1)
	{
		output_match->match_field.L2._vlanid 		= input_data->match_vid;
		output_match->match_field.L2._vlanidMask	= 0xFFF;
	}
	#if 0
	else
	{
		if(input_data->type == RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN)
		{
			output_match->match_field.L2._vlanid 		= RTL8676_LAN_VID;
			output_match->match_field.L2._vlanidMask	= 0xFFF;
		}
		else
		{
			output_match->match_field.L2._vlanid 		= RTL8676_WAN_VID;
			output_match->match_field.L2._vlanidMask	= 0xFFF;
		}
	}
	#endif
}

int rtl865x_hwnat_L34Unicast_hwacc_add(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data)	
{
	rtl865x_hwnat_L34Unicast_hwacc_entry_t* L34hwacc_entry_new= NULL;
	rtl865x_aclconvert_match_data_t	aclconvert_match_data;
	rtl865x_aclconvert_action_t		aclconvert_refirect_action;


	int			_upstream;
	int			_lan_vid;
	char*		_lan_gmac;
	int			_wan_vid;
	char*		_wan_gmac;
	char*		_nxt_mac;
	unsigned int	_intIP;
	unsigned int	_remIP;
	unsigned int	_extIP;
	unsigned int	_intPort;
	unsigned int	_remPort;
	unsigned int	_extPort;
	int			_isTCP;
	int			_pppoe_id;
	

	DBG_RTL865X_HWNAT_PRK("Enter %s @ %d \n",__func__,__LINE__);
	#ifdef DBG_HWACCAPI
	rtl865x_hwnat_L34Unicast_hwacc_dumpdata(input_data);
	#endif	

	/* duplicate check */
	if(rtl865x_hwnat_L34Unicast_hwacc_getEntry(input_data)!=NULL)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}	


	/* create a new entry */
	L34hwacc_entry_new = kmalloc(sizeof(rtl865x_hwnat_L34Unicast_hwacc_entry_t), GFP_KERNEL);
	INIT_LIST_HEAD(&L34hwacc_entry_new->L34UnicastEntryList);	
	memcpy(&(L34hwacc_entry_new->user_data) , input_data , sizeof(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t));
	L34hwacc_entry_new->ref_gmac_1_vid 	= -1;
	L34hwacc_entry_new->ref_gmac_2_vid 	= -1;
	L34hwacc_entry_new->ref_napt_idx		= -1;
	L34hwacc_entry_new->ref_nexthop_idx	= -1;
	L34hwacc_entry_new->ref_ppp_idx		= -1;
	L34hwacc_entry_new->ref_lanip			= 0xFFFFFFFF;	


	/* sanity check  */
	if(input_data->match_l4proto!= IPPROTO_TCP && input_data->match_l4proto!= IPPROTO_UDP)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}	

	switch(input_data->type)
	{
		case RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN:
			/* sanity check */
			if(input_data->match_pppoe_id!=-1)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process pppoe pkt when upstream)\n",__func__,__LINE__);
				goto add_failed;
			}

			if(input_data->match_dst_ip!=input_data->output_dst_ip || input_data->match_dst_port!=input_data->output_dst_port)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process DNAT)\n",__func__,__LINE__);
				goto add_failed;
			}	

			/* parse data */
			_upstream	= 1;
			_lan_vid	= input_data->match_vid;
			_lan_gmac	= input_data->match_dst_mac;
			_wan_vid	= (input_data->output_vid == -1)?RTL_WANVLANID:input_data->output_vid;
			_wan_gmac	= input_data->output_src_mac;
			_nxt_mac	= input_data->output_dst_mac;

			_intIP		= input_data->match_src_ip;
			_intPort	= input_data->match_src_port;
			_remIP		= input_data->match_dst_ip;
			_remPort	= input_data->match_dst_port;
			_extIP		= input_data->output_src_ip;
			_extPort	= input_data->output_src_port;
			_isTCP		= (input_data->match_l4proto==IPPROTO_TCP)?1:0;	
			if(input_data->output_pppoe_id != -1)
				_pppoe_id 	= input_data->output_pppoe_id;
			else
				_pppoe_id	= -1;						
			
			break;

		case RTL865X_HWNAT_TYPE_L34_WAN_TO_LAN:
			/* sanity check */
			if(input_data->output_pppoe_id!=-1)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot output pppoe pkt when downstream)\n",__func__,__LINE__);
				goto add_failed;
			}

			if(input_data->match_src_ip!=input_data->output_src_ip || input_data->match_src_port!=input_data->output_src_port)
			{	
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (RTL8676 cannot process DNAT)\n",__func__,__LINE__);
				goto add_failed;
			}	

			/* parse data */
			_upstream	= 0;
			_lan_vid	= input_data->output_vid;
			_lan_gmac	= input_data->output_src_mac;
			_wan_vid	= (input_data->match_vid == -1)?RTL_WANVLANID:input_data->match_vid;
			_wan_gmac	= input_data->match_dst_mac;
			_nxt_mac	= input_data->output_dst_mac;

			_intIP		= input_data->output_dst_ip;
			_intPort	= input_data->output_dst_port;
			_remIP		= input_data->match_src_ip;
			_remPort	= input_data->match_src_port;
			_extIP		= input_data->match_dst_ip;
			_extPort	= input_data->match_dst_port;
			_isTCP		= (input_data->match_l4proto==IPPROTO_TCP)?1:0;	
			if(input_data->match_pppoe_id != -1)
				_pppoe_id 	= input_data->match_pppoe_id;
			else
				_pppoe_id	= -1;	
			
			break;

		default:			
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		
	}		

	/* gmac (LAN) ref */			
	if(rtl865x_hwnat_netifList_ref(_lan_vid,_lan_gmac,VLANMBR_EXCLUDE_WANPORT)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	L34hwacc_entry_new->ref_gmac_1_vid = _lan_vid;
	memcpy(L34hwacc_entry_new->ref_gmac_1_gmac,_lan_gmac,ETHER_ADDR_LEN);

	/* gmac (WAN) ref */
	if(rtl865x_hwnat_netifList_ref(_wan_vid,_wan_gmac,VLANMBR_EXCLUDE_LANPORT)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	L34hwacc_entry_new->ref_gmac_2_vid = _wan_vid;
	memcpy(L34hwacc_entry_new->ref_gmac_2_gmac,_wan_gmac,ETHER_ADDR_LEN);

	/* ref lan_ip */
	if(rtl865x_hwnat_lanip_ref(_intIP)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	L34hwacc_entry_new->ref_lanip = _intIP;

	/* ref ppp/nexthop 
		upstream :  
			ppp wan 		: ref nexthop table (ppp type),  nexthop entry will refer to ppp table itself
			ether wan	: ref nexthop table (ether type)
		downstream:
			ppp wan 		: ref ppp table (ALE need pppoe info to parse pppoe tag packet)
			                            ref nexthop table (ether type)
			ether wan	: ref nexthop table (ether type)
	*/	
	if(_upstream)
	{
		if(_pppoe_id!=-1)
		{
			if(rtl865x_NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_PPPOE,_nxt_mac,RTL_LAN_FID
									,_pppoe_id,_extIP,_wan_vid
									,&(L34hwacc_entry_new->ref_nexthop_idx))!=0 )
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}
		else
		{
			if(rtl865x_NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_ETHER,_nxt_mac,RTL_LAN_FID
									,-1,_extIP,_wan_vid
									,&(L34hwacc_entry_new->ref_nexthop_idx))!=0 )
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}
	}
	else
	{
		ether_addr_t hostMac[6];
		memcpy(&hostMac[0],_nxt_mac,ETH_ALEN);
		if(rtl865x_addFBArp(_intIP,&hostMac[0])!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}

#if 0
		if(_pppoe_id!=-1)
		{
			if(rtl865x_ppp_ref(_pppoe_id,&L34hwacc_entry_new->ref_ppp_idx)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
		}		

		if(rtl865x_NxtHop_ref(RTL865x_NXTHOP_TYPE_ATTR_L3,RTL865x_NXTHOP_TYPE_ETHER,_nxt_mac,RTL_LAN_FID
								,-1,_extIP,_lan_vid
								,&(L34hwacc_entry_new->ref_nexthop_idx))!=0 )
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}		
#endif
	}
	
	/* add/ref napt */
	if(_upstream) 
	{
		int qosType,priValid,priority;
		rtl865x_nextHopEntry_t *nxtHopEntry = NULL;
		rtl865x_nextHopEntry_t *nxtHopTbl = rtl865x_getNexthopList();
		L34hwacc_entry_new->ref_napt_idx = rtl8651_naptTcpUdpTableIndex((uint8)_isTCP,_intIP,_intPort,_remIP,_remPort);

		/* Get flow priority */
		priValid = priority = 0;
		#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
		if(rtl865x_hwnat_OutputQoS_hwacc_get(_wan_vid,&qosType,NULL,NULL,NULL,&priority)!=-1)
		{
			if(qosType == RTL865X_HWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN)
				priValid = 1;
		}
		if(rtl865x_hwnat_OutputQoS_hwacc_get(_lan_vid,&qosType,NULL,NULL,NULL,&priority)!=-1)
	{
			if(qosType == RTL865X_HWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN)
				priValid = 1;
	}
		#endif

		
		nxtHopEntry = &nxtHopTbl[L34hwacc_entry_new->ref_nexthop_idx];

		DBG_RTL865X_HWNAT_PRK("Adding outbound NAPT index:%d privalid:%d priority:%d \n",L34hwacc_entry_new->ref_napt_idx,priValid,priority);
		if( rtl865x_addNaptConnection
			(_intIP,_intPort,_remIP,_remPort,_extIP,_extPort,nxtHopEntry->extipIdx,(_isTCP?RTL865X_PROTOCOL_TCP:RTL865X_PROTOCOL_UDP)
			,1,L34hwacc_entry_new->ref_nexthop_idx,priValid,priority,1)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}	
	}
	else
	{
		L34hwacc_entry_new->ref_napt_idx = rtl8651_naptTcpUdpTableIndex((uint8)_isTCP,_remIP,_remPort,_extIP,_extPort);;
		DBG_RTL865X_HWNAT_PRK("Adding inbound NAPT index:%d \n",L34hwacc_entry_new->ref_napt_idx);
		if( rtl865x_addNaptConnection
			(_remIP,_remPort,_extIP,_extPort,_intIP,_intPort,0,(_isTCP?RTL865X_PROTOCOL_TCP:RTL865X_PROTOCOL_UDP)
			,0,0,0,0,0)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}
	}

	#if 0
	/* add redirect acl  */	
	_rtl865x_hwnat_L34Unicast_hwacc_create_aclconvert(L34hwacc_entry_new,&aclconvert_match_data,&aclconvert_refirect_action);	
	
	if(rtl865x_aclconvert_add(RTL865X_ACLCONVERT_ACTION_REDIRECT,&aclconvert_match_data
								,&aclconvert_refirect_action,RTL865X_ACL_USER_USED)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	#endif

	list_add_tail(&L34hwacc_entry_new->L34UnicastEntryList,&rtl865x_hwnat_L34Unicast_hwacc_listhead);

	return 0;

add_failed:
	if(L34hwacc_entry_new)
	{
		_rtl865x_hwnat_L34Unicast_hwacc_freeEntry(L34hwacc_entry_new);		
		kfree(L34hwacc_entry_new);
	}
	return -1;	

}

int rtl865x_hwnat_L34Unicast_hwacc_del(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_L34Unicast_hwacc_entry_t *L34hwacc_entry_del=NULL;	

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
	printk("Enter %s \n  ",__func__); 
	rtl865x_hwnat_L34Unicast_hwacc_dumpdata(input_data);
	}

	L34hwacc_entry_del = rtl865x_hwnat_L34Unicast_hwacc_getEntry(input_data);

	if(L34hwacc_entry_del==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	_rtl865x_hwnat_L34Unicast_hwacc_freeEntry(L34hwacc_entry_del);	
	list_del(&L34hwacc_entry_del->L34UnicastEntryList);
	kfree(L34hwacc_entry_del);

	return 0;
}

int rtl865x_hwnat_L34Unicast_hwacc_query(
	unsigned int src_ip,unsigned int src_port,unsigned int dst_ip,unsigned int dst_port
	,unsigned int naptIp ,unsigned int naptPort,unsigned int protocol,int isUpstream)
{
	int proto = (protocol==IPPROTO_TCP)? RTL865X_PROTOCOL_TCP: RTL865X_PROTOCOL_UDP;
	return rtl865x_lookupNaptConnection(src_ip, src_port, dst_ip, dst_port, naptIp, naptPort,proto,isUpstream); 
}
#endif

/*******************************
**** L2 Unicast HWACC ***********
*******************************/

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST)
void rtl865x_hwnat_L2Unicast_hwacc_dumpdata(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data)
{
	printk("\t(%2X:%2X:%2X:%2X:%2X:%2X(phy port :%d) -> %2X:%2X:%2X:%2X:%2X:%2X) \
		, match_vid:%d  ,output_vid:%d ,  type: %d\n"
		,input_data->match_src_mac[0],input_data->match_src_mac[1],input_data->match_src_mac[2]
		,input_data->match_src_mac[3],input_data->match_src_mac[4],input_data->match_src_mac[5],input_data->match_in_phyport 
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2]
		,input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5],input_data->match_vid,input_data->output_vid,input_data->type); 
}

static rtl865x_hwnat_L2Unicast_hwacc_entry_t* _rtl865x_hwnat_L2Unicast_hwacc_getEntry(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_t *L2hwacc_entry_ptr;

	list_for_each_entry(L2hwacc_entry_ptr,&rtl865x_hwnat_L2Unicast_hwacc_listhead,L2UnicastEntryList)
	{
		if( !memcmp(input_data,&(L2hwacc_entry_ptr->user_data),sizeof(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t)) )
		{	
			return L2hwacc_entry_ptr;
		}	
	}

	return NULL;
}

#define L2UNICAST_NEED_ACL_TO_CHANGE_VID(user_data) \
	( ((user_data)->type == RTL865X_HWNAT_TYPE_L2_WAN_TO_LAN || (user_data)->type == RTL865X_HWNAT_TYPE_L2_LAN_TO_WAN)) \

static inline void _rtl865x_hwnat_L2Unicast_hwacc_create_changevid_action(
	rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data,rtl865x_aclconvert_action_t* output_action)
{	
	memset(output_action,0,sizeof(rtl865x_aclconvert_action_t));
	if(input_data->type == RTL865X_HWNAT_TYPE_L2_LAN_TO_WAN)
		output_action->change_vid = input_data->output_vid==-1?RTL_WANVLANID:input_data->output_vid;
	else
		output_action->change_vid = input_data->output_vid==-1?RTL_LANVLANID:input_data->output_vid;
}

static inline void _rtl865x_hwnat_L2Unicast_hwacc_create_priority_action(
	int priority,rtl865x_aclconvert_action_t* output_action)
{	
	memset(output_action,0,sizeof(rtl865x_aclconvert_action_t));
	output_action->acl_prioority = priority;
}

static void _rtl865x_hwnat_L2Unicast_hwacc_create_aclconvert(
	rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data,rtl865x_aclconvert_match_data_t* output_match,int match_vid,int ignoreMAC)
{
	memset(output_match,0,sizeof(rtl865x_aclconvert_match_data_t));
	if(ignoreMAC==0)
	{
	memcpy(output_match->match_field.L2._srcMac		,input_data->match_src_mac	,ETHER_ADDR_LEN);
	memcpy(output_match->match_field.L2._dstMac		,input_data->match_dst_mac	,ETHER_ADDR_LEN);
	memset(output_match->match_field.L2._srcMacMask	,0xff						,ETHER_ADDR_LEN);
	memset(output_match->match_field.L2._dstMacMask	,0xff						,ETHER_ADDR_LEN);
	}
	output_match->match_field.PHY._portmask 		= (1<<input_data->match_in_phyport);
	output_match->accept_other_port = 1;   /*  Due to 8676 ACL cannot combine src port & dst mac , so this is a weak lan port assign here */

	if(match_vid!=-1)
	{
		output_match->match_field.L2._vlanid 		= match_vid;
		output_match->match_field.L2._vlanidMask	= 0xFFF;
	}
#if 0
	if(input_data->match_vid!=-1)
	{
		output_match->match_field.L2._vlanid 		= input_data->match_vid;
		output_match->match_field.L2._vlanidMask	= 0xFFF;
	}
#endif
}

static void _rtl865x_hwnat_L2Unicast_hwacc_freeEntry(rtl865x_hwnat_L2Unicast_hwacc_entry_t *L2hwacc_entry_free)
{
	
	rtl865x_aclconvert_match_data_t	aclconvert_match_data;

	if(unlikely(!L2hwacc_entry_free))
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)warning ! , no free entry \n",__func__,__LINE__);
		return;
	}

	_rtl865x_hwnat_L2Unicast_hwacc_create_aclconvert(&L2hwacc_entry_free->user_data,&aclconvert_match_data,-1,0);
	if(L2UNICAST_NEED_ACL_TO_CHANGE_VID(&(L2hwacc_entry_free->user_data)))
	{		
		rtl865x_aclconvert_action_t action_data;
		_rtl865x_hwnat_L2Unicast_hwacc_create_changevid_action(&L2hwacc_entry_free->user_data,&action_data);
		
		if(rtl865x_aclconvert_del(RTL865X_ACLCONVERT_ACTION_CHANGEVID,&aclconvert_match_data,&action_data,RTL865X_ACL_USER_USED)!=0)		
			DBG_RTL865X_HWNAT_PRK("(%s %d)warning !, return FAILED\n",__func__,__LINE__);
		
	}

	if(rtl865x_aclconvert_del(RTL865X_ACLCONVERT_ACTION_PERMIT,&aclconvert_match_data,NULL,RTL865X_ACL_USER_USED)!=0)	
		DBG_RTL865X_HWNAT_PRK("(%s %d)warning !, return FAILED\n",__func__,__LINE__);	
	
#if 0
	if(L2hwacc_entry_free->ref_port != -1 && L2hwacc_entry_free->ref_pvid != -1)
	{
		if(rtl865x_hwnat_pvidarray_deref(L2hwacc_entry_free->ref_port,L2hwacc_entry_free->ref_pvid)!=0)		
			DBG_RTL865X_HWNAT_PRK("(%s %d)warning !, return FAILED\n",__func__,__LINE__);		
	}
#endif

	if(rtl865x_hwnat_netifList_deref(L2hwacc_entry_free->ref_vid_lan,NULL,L2hwacc_entry_free->ref_vid_lan_vlanmbr_type)!=0)		
			DBG_RTL865X_HWNAT_PRK("(%s %d)warning !, return FAILED\n",__func__,__LINE__);		
	
	if(rtl865x_hwnat_netifList_deref(L2hwacc_entry_free->ref_vid_wan,NULL,L2hwacc_entry_free->ref_vid_wan_vlanmbr_type)!=0)		
		DBG_RTL865X_HWNAT_PRK("(%s %d)warning !, return FAILED\n",__func__,__LINE__);		
}

/*
	FUNC 	: rtl865x_hwnat_L2Unicast_hwacc_add()
	USAGE	: When hw switch meet the packet with matching fileds , it will hwacc it and change its vlan_id

		Note. 	
			1. match_vid , output_vid :  assign -1  if no vlan tag
			2. match_in_phyport is phy port number, not port bitmask
			3. type :  0 : upstream(LAN->WAN)   1 : downstream(WAN->LAN)   2 : LAN->LAN
*/
int rtl865x_hwnat_L2Unicast_hwacc_add(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_t *L2hwacc_entry_new= NULL;
	rtl865x_aclconvert_match_data_t	aclconvert_match_data;
	int _lan_vid,_wan_vid;
	int qosType,asicPri;
	rtl865x_aclconvert_action_t action_data; /* for change vid */

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
	printk("Enter %s   ",__func__); 
	rtl865x_hwnat_L2Unicast_hwacc_dumpdata(input_data);
	}

 	/* duplicate check */
 	if(_rtl865x_hwnat_L2Unicast_hwacc_getEntry(input_data)!=NULL)
 	{	
 		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
 		goto add_failed;
 	}	

	if(((1<<input_data->match_in_phyport) & (RTL_LANPORT_MASK | RTL_WANPORT_MASK) == 0))
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}		

	L2hwacc_entry_new = kmalloc(sizeof(rtl865x_hwnat_L2Unicast_hwacc_entry_t), GFP_KERNEL);
	INIT_LIST_HEAD(&L2hwacc_entry_new->L2UnicastEntryList);	
	memcpy(&(L2hwacc_entry_new->user_data) , input_data , sizeof(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t));
#if 0
	L2hwacc_entry_new->ref_port 		= -1;
	L2hwacc_entry_new->ref_pvid 		= -1;
#endif
	L2hwacc_entry_new->ref_vid_wan	= -1;	
	L2hwacc_entry_new->ref_vid_lan	= -1;	

	switch(input_data->type)
	{
		case RTL865X_HWNAT_TYPE_L2_LAN_TO_WAN:
			_wan_vid = input_data->output_vid==-1?RTL_WANVLANID:input_data->output_vid;
			if(rtl865x_hwnat_netifList_ref(_wan_vid,NULL,VLANMBR_EXCLUDE_LANPORT)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}	
			L2hwacc_entry_new->ref_vid_wan				= input_data->output_vid;
			L2hwacc_entry_new->ref_vid_wan_vlanmbr_type = VLANMBR_EXCLUDE_LANPORT;
#if 0
			if(rtl865x_hwnat_pvidarray_ref(input_data->match_in_phyport,RTL_LANVLANID)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}
			L2hwacc_entry_new->ref_port = input_data->match_in_phyport;
			L2hwacc_entry_new->ref_pvid = _wan_vid;
#endif
			_lan_vid = input_data->match_vid==-1?RTL_LANVLANID:input_data->match_vid;
			if(rtl865x_hwnat_netifList_ref(_lan_vid,NULL,VLANMBR_EXCLUDE_WANPORT)!=0)
				{
					DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
					goto add_failed;
				}
			L2hwacc_entry_new->ref_vid_lan				= input_data->match_vid;
			L2hwacc_entry_new->ref_vid_lan_vlanmbr_type = VLANMBR_EXCLUDE_WANPORT;
				
			if(rtl865x_hwnat_OutputQoS_hwacc_get(_wan_vid,&qosType,NULL,NULL,NULL,&asicPri)!=-1
				|| rtl865x_hwnat_OutputQoS_hwacc_get(_lan_vid,&qosType,NULL,NULL,NULL,&asicPri)!=-1)
			{
				/* add priority acl  */ 
				if(qosType==RTL865X_HWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN && asicPri>=0 && asicPri<=7)
					_rtl865x_hwnat_L2Unicast_hwacc_create_aclconvert(input_data,&aclconvert_match_data,-1,0);
				else if(qosType==RTL865X_HWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN && asicPri>=0 && asicPri<=7)
					_rtl865x_hwnat_L2Unicast_hwacc_create_aclconvert(input_data,&aclconvert_match_data,_lan_vid,0);
				_rtl865x_hwnat_L2Unicast_hwacc_create_priority_action(asicPri,&action_data);
				if(rtl865x_aclconvert_add(RTL865X_ACLCONVERT_ACTION_PRIORITY,&aclconvert_match_data
											,&action_data,RTL865X_ACL_QOS_USED0)!=0)
				{
					DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
					goto add_failed;
				}	
			}
			break;

		case RTL865X_HWNAT_TYPE_L2_WAN_TO_LAN:	
			_wan_vid = (input_data->match_vid == -1)?RTL_WANVLANID:input_data->match_vid;	
			if(rtl865x_hwnat_netifList_ref(_wan_vid,NULL,VLANMBR_EXCLUDE_LANPORT)!=0)
				{
					DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
					goto add_failed;
				}
			L2hwacc_entry_new->ref_vid_wan 					= input_data->match_vid;
			L2hwacc_entry_new->ref_vid_wan_vlanmbr_type = VLANMBR_EXCLUDE_LANPORT;

			_lan_vid = (input_data->output_vid == -1)?RTL_LANVLANID:input_data->output_vid;	
			if(rtl865x_hwnat_netifList_ref(_lan_vid,NULL,VLANMBR_EXCLUDE_WANPORT)!=0)
			{
				DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				goto add_failed;
			}	
			L2hwacc_entry_new->ref_vid_lan 					= input_data->output_vid;
			L2hwacc_entry_new->ref_vid_lan_vlanmbr_type = VLANMBR_EXCLUDE_WANPORT;
			
			break;
			
		case RTL865X_HWNAT_TYPE_L2_LAN_TO_LAN:
			break;

		default:
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED (rtl865x cannot process vlan-tagged pkt when upstream)\n",__func__,__LINE__);
			goto add_failed;
	}

	/*  add convert_acl */
	if(L2UNICAST_NEED_ACL_TO_CHANGE_VID(input_data))
	{			
		_rtl865x_hwnat_L2Unicast_hwacc_create_aclconvert(input_data,&aclconvert_match_data,-1,0);	
	
		_rtl865x_hwnat_L2Unicast_hwacc_create_changevid_action(input_data,&action_data);
		if(rtl865x_aclconvert_add(RTL865X_ACLCONVERT_ACTION_CHANGEVID,&aclconvert_match_data,&action_data,RTL865X_ACL_USER_USED)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}
	
		if(rtl865x_aclconvert_add(RTL865X_ACLCONVERT_ACTION_PERMIT,&aclconvert_match_data,NULL,RTL865X_ACL_USER_USED)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}

	}
	list_add_tail(&L2hwacc_entry_new->L2UnicastEntryList,&rtl865x_hwnat_L2Unicast_hwacc_listhead);

	return 0;

add_failed:	
	if(L2hwacc_entry_new)
	{
		_rtl865x_hwnat_L2Unicast_hwacc_freeEntry(L2hwacc_entry_new);		
		kfree(L2hwacc_entry_new);
	}
	return -1;
}

int rtl865x_hwnat_L2Unicast_hwacc_del(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_t *L2hwacc_entry_del=NULL;
	

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
	printk("Enter %s   ",__func__); 
	rtl865x_hwnat_L2Unicast_hwacc_dumpdata(input_data);
	}

	L2hwacc_entry_del = _rtl865x_hwnat_L2Unicast_hwacc_getEntry(input_data);

	if(L2hwacc_entry_del==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	_rtl865x_hwnat_L2Unicast_hwacc_freeEntry(L2hwacc_entry_del);
	list_del(&L2hwacc_entry_del->L2UnicastEntryList);
	kfree(L2hwacc_entry_del);
	
	return 0;
}

static int rtl865x_hwnat_L2Unicast_hwacc_clean(void)
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_t *L2hwacc_entry_del, *L2hwacc_entry_nxt;	

	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__); 

	list_for_each_entry_safe(L2hwacc_entry_del,L2hwacc_entry_nxt,&rtl865x_hwnat_L2Unicast_hwacc_listhead,L2UnicastEntryList)
	{
		_rtl865x_hwnat_L2Unicast_hwacc_freeEntry(L2hwacc_entry_del);
		list_del(&L2hwacc_entry_del->L2UnicastEntryList);
		kfree(L2hwacc_entry_del);
	}

	return 0;
}

int rtl865x_hwnat_L2Unicast_hwacc_query(unsigned char* query_mac)
{
	if(rtl865x_get_hwl2_age(RTL_LAN_FID,(ether_addr_t *)query_mac)>0)	
		return 1;	
	else	
		return 0;	 
}
#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST)
static struct list_head rtl865x_hwnat_Multicast_hwacc_listhead;

static rtl865x_hwnat_Multicast_hwacc_entry_t* _rtl865x_hwnat_Multicast_hwacc_getEntry(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_Multicast_hwacc_entry_t *Mulhwacc_entry_ptr;

	list_for_each_entry(Mulhwacc_entry_ptr,&rtl865x_hwnat_Multicast_hwacc_listhead,MulticastEntryList)
	{
		if( !memcmp(input_data,&(Mulhwacc_entry_ptr->user_data),sizeof(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t)) )
		{	
			return Mulhwacc_entry_ptr;
		}	
	}

	return NULL;
}

void rtl865x_hwnat_Multicast_hwacc_dumpdata(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data)
{
	printk("\tdmac: %02X:%02X:%02X:%02X:%02X:%02X sip: %u.%u.%u.%u  gip:%u.%u.%u.%u , in phy port :%d, vid : %d ,pppoe_id :%d\n"
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2]
		,input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5]
		,NIPQUAD(input_data->match_src_ip),NIPQUAD(input_data->match_grp_ip),input_data->match_in_phyport,input_data->match_vid,input_data->match_pppoe_id); 
}

static void _rtl865x_hwnat_Multicast_hwacc_freeEntry(rtl865x_hwnat_Multicast_hwacc_entry_t* Mulhwacc_entry_free)
{
	if(unlikely(!Mulhwacc_entry_free))
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)warning ! , no free entry \n",__func__,__LINE__);
		return;
	}

	if(Mulhwacc_entry_free->ref_wan_vid != -1)		
	{
		if(Mulhwacc_entry_free->user_data.match_pppoe_id !=-1)
			rtl865x_hwnat_netifList_deref(Mulhwacc_entry_free->ref_wan_vid,Mulhwacc_entry_free->ref_wan_gmac
								,Mulhwacc_entry_free->ref_wan_vlanmbr_type);		
		else
			rtl865x_hwnat_netifList_deref(Mulhwacc_entry_free->ref_wan_vid,NULL
								,Mulhwacc_entry_free->ref_wan_vlanmbr_type);		
	}

	if(Mulhwacc_entry_free->ref_ppp_idx != -1)
		rtl865x_ppp_deref_byIndex(Mulhwacc_entry_free->ref_ppp_idx);

	if(Mulhwacc_entry_free->ref_gip!=0xFFFFFFFF)
		rtl865x_delMulticastEntry(Mulhwacc_entry_free->ref_sip,Mulhwacc_entry_free->ref_gip);
}

int rtl865x_hwnat_Multicast_hwacc_add(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data, unsigned int forward_member)
{
	rtl865x_hwnat_Multicast_hwacc_entry_t *Mulhwacc_entry_new= NULL;	
	int	_wan_vid;

	DBG_RTL865X_HWNAT_PRK("Enter %s   (forward_member=0x%X)\n",__func__,forward_member); 
	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
		rtl865x_hwnat_Multicast_hwacc_dumpdata(input_data);
	
	/* duplicate check */
 	if(_rtl865x_hwnat_Multicast_hwacc_getEntry(input_data)!=NULL)
 	{	
 		//DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
 		goto add_failed;
 	}		

	if(((1<<input_data->match_in_phyport) & RTL_WANPORT_MASK) == 0)
	{	
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}	

	Mulhwacc_entry_new = kmalloc(sizeof(rtl865x_hwnat_Multicast_hwacc_entry_t), GFP_KERNEL);
	INIT_LIST_HEAD(&Mulhwacc_entry_new->MulticastEntryList);	
	memcpy(&(Mulhwacc_entry_new->user_data) , input_data , sizeof(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t));
	Mulhwacc_entry_new->ref_wan_vid	= -1;	
	Mulhwacc_entry_new->ref_ppp_idx	= -1;
	Mulhwacc_entry_new->ref_sip		= 0xFFFFFFFF;	
	Mulhwacc_entry_new->ref_gip		= 0xFFFFFFFF;	

	/* ref netif , ppp */
	_wan_vid= (input_data->match_vid == -1)?RTL_WANVLANID:input_data->match_vid;
	if(input_data->match_pppoe_id !=-1 )
	{
		if(rtl865x_hwnat_netifList_ref(_wan_vid,input_data->match_dst_mac,VLANMBR_EXCLUDE_LANPORT)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}
		Mulhwacc_entry_new->ref_wan_vid 			= _wan_vid;
		Mulhwacc_entry_new->ref_wan_vlanmbr_type 	= VLANMBR_EXCLUDE_LANPORT;
		memcpy(Mulhwacc_entry_new->ref_wan_gmac,input_data->match_dst_mac,ETHER_ADDR_LEN);


		if(rtl865x_ppp_ref(input_data->match_pppoe_id,&Mulhwacc_entry_new->ref_ppp_idx)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}
	}
	else
	{
		if(rtl865x_hwnat_netifList_ref(_wan_vid,NULL,VLANMBR_DONT_CARE)!=0)
		{
			DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
			goto add_failed;
		}
		Mulhwacc_entry_new->ref_wan_vid 			= _wan_vid;	
		Mulhwacc_entry_new->ref_wan_vlanmbr_type 	= VLANMBR_DONT_CARE;	
	}

	/* ref multicast */
	if(rtl865x_addMulticastEntry(input_data->match_grp_ip,input_data->match_src_ip,input_data->match_vid,input_data->match_in_phyport,forward_member)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		goto add_failed;
	}
	Mulhwacc_entry_new->ref_gip = input_data->match_grp_ip;
	Mulhwacc_entry_new->ref_sip = input_data->match_src_ip;	
	
	list_add_tail(&Mulhwacc_entry_new->MulticastEntryList,&rtl865x_hwnat_Multicast_hwacc_listhead);	

	return 0;
	
add_failed:	
	if(Mulhwacc_entry_new)
	{	
		_rtl865x_hwnat_Multicast_hwacc_freeEntry(Mulhwacc_entry_new);		
		kfree(Mulhwacc_entry_new);
	}
	return -1;
}

int rtl865x_hwnat_Multicast_hwacc_change_mbr(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data, unsigned int forward_member)
{
	rtl865x_hwnat_Multicast_hwacc_entry_t *Mulhwacc_entry=NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s   (forward_member=0x%X)",__func__,forward_member); 
	rtl865x_hwnat_Multicast_hwacc_dumpdata(input_data);

	Mulhwacc_entry = _rtl865x_hwnat_Multicast_hwacc_getEntry(input_data);

	if(Mulhwacc_entry==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_resetMulticastEntry(input_data->match_src_ip,input_data->match_grp_ip,forward_member)!=0)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	return 0;
}

int rtl865x_hwnat_Multicast_hwacc_del(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data)
{
	rtl865x_hwnat_Multicast_hwacc_entry_t *Mulhwacc_entry_del=NULL;

	DBG_RTL865X_HWNAT_PRK("Enter %s \n  ",__func__); 
	if(RTL_DEBUG_LEVEL & RTL_DEBUG_LEVEL_HWACCAPI)
		rtl865x_hwnat_Multicast_hwacc_dumpdata(input_data);

	Mulhwacc_entry_del = _rtl865x_hwnat_Multicast_hwacc_getEntry(input_data);

	if(Mulhwacc_entry_del==NULL)
	{
		DBG_RTL865X_HWNAT_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	
	_rtl865x_hwnat_Multicast_hwacc_freeEntry(Mulhwacc_entry_del);
	list_del(&Mulhwacc_entry_del->MulticastEntryList);
	kfree(Mulhwacc_entry_del);

	return 0;
}

#endif

int rtl865x_hwnat_init(void)
{
	DBG_RTL865X_HWNAT_PRK("Enter %s \n",__func__);

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST)
	INIT_LIST_HEAD(&rtl865x_hwnat_L2Unicast_hwacc_listhead);
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST)
	INIT_LIST_HEAD(&rtl865x_hwnat_L34Unicast_hwacc_listhead);	
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST)
	INIT_LIST_HEAD(&rtl865x_hwnat_Multicast_hwacc_listhead);
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
	INIT_LIST_HEAD(&rtl865x_hwnat_ipqos_listhead);
	#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
	{
#if defined(CONFIG_RTL_8685_8PRIQUE)
		int ceil[8]={0,0,0,0,0,0};
		int rate[8]={0,0,0,0,0,0};
		rtl8676_IPQos_Enable(6,0,ceil,rate,RTL865X_HWNAT_OUTPUTQOS_DEFAULT_SWQID);
#else
		int ceil[6]={0,0,0,0};
		int rate[6]={0,0,0,0};
		rtl8676_IPQos_Enable(4,0,ceil,rate,RTL865X_HWNAT_OUTPUTQOS_DEFAULT_SWQID);
#endif
	}
	memset(rtl_outputQoS_array,0,RTL865X_HWNAT_OUTPUTQOS_WAN_NUM*sizeof(rtl865x_hwnat_outputQoS_hwacc_t));;
#endif

	return 0;
}
