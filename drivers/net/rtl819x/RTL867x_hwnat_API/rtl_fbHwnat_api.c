#include <linux/netdevice.h>
#include <linux/if_smux.h>
#include <linux/if_pppox.h>
#include <linux/inetdevice.h>
//#include <net/dst.h>
//#include "bridge/br_private.h"
#include "rtl_fbHwnat_api.h"
#include "rtl_fbHwnat_internals.h"
#include "../acl_control/rtl865x_acl_control.h"
#include "../AsicDriver/rtl865x_asicL4.h"
#include <net/rtl/rtl865x_nat.h>
#include <net/rtl/rtl865x_fdb_api.h>
#include <net/rtl/rtl_nic.h>
#include <net/rtl/rtl_glue.h>
#include "../../../../net/bridge/br_private.h"

#define DBG_HWACCAPI
#ifdef DBG_HWACCAPI
#define DBG_HWACCAPI_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_HWACCAPI,"[HWACC API]",36,40,comment,##arg)
#else
#define DBG_HWACCAPI_PRK(format, args...)
#endif

#define DBG_HWIPQOSAPI
#ifdef DBG_HWIPQOSAPI
#define DBG_HWIPQOSAPI_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_HWIPQOSAPI,"[HWACC IPQoS API]",39,40,comment,##arg)
#else
#define DBG_HWIPQOSAPI_PRK(format, args...)
#endif

struct proc_dir_entry *rtl_fbHwnat_proc_dir=NULL;
const char *str_fbHwnat_type[5] = {"L2LAN->WAN","L2 WAN->LAN","L2 LAN->LAN","L34 LAN->WAN","L34 WAN->LAN"};

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST)
static struct list_head rtl_fbHwnat_API_L2Unicast_list;
/* proc debug */
static struct proc_dir_entry *rtl_fbHwnat_proc_l2_hwacc;
#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST)
static struct list_head rtl_fbHwnat_API_L34Unicast_list;
/* proc debug */
static struct proc_dir_entry *rtl_fbHwnat_proc_l34_hwacc;
#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST)
static struct list_head rtl_fbHwnat_API_Multicast_list;
/* proc debug */
static struct proc_dir_entry *rtl_fbHwnat_proc_mul_hwacc;
#endif

#define RECORDING_MAXNUM_NUM	4
typedef struct rtl_fbHwnat_API_recording
{
	unsigned int			type;
	struct net_device		*srcDev;
	unsigned int			svid;
	unsigned int			sip;
	unsigned char			srcMac[ETH_ALEN];
	unsigned int			dip;
	unsigned char			destMac[ETH_ALEN];
	unsigned long			record_time;	
	int 					inuse;
}rtl_fbHwnat_API_recording_t;

static rtl_fbHwnat_API_recording_t rtl_recording_array[RECORDING_MAXNUM_NUM];

static void _rtl_fbHwnat_API_hwacc_dump_record_entry(int index)
{
	if(rtl_recording_array[index].inuse)
		printk(" -- entry %d  (inuse :Y  record_time:%lu)--\n",index,rtl_recording_array[index].inuse,rtl_recording_array[index].record_time);
	else
		printk(" -- entry %d  (inuse : N )--\n",index,rtl_recording_array[index].inuse);
	
	printk(" \t sip:%pI4  dip:%pI4  \n",&rtl_recording_array[index].sip,&rtl_recording_array[index].dip);
}

static void _rtl_fbHwnat_API_hwacc_dump_record_entry_all(void)
{
	int i;
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
		_rtl_fbHwnat_API_hwacc_dump_record_entry(i);	
}

static void _rtl_fbHwnat_API_hwacc_dump_packet(struct sk_buff *skb)
{	
	int i;
	printk("====== data:0x%p len:%d========\n",skb->data,skb->len);
	for (i=0; i<48; i++) 
	{
		printk("%02X  ",skb->data[i]&0xFF);
		if(i%16==15)
			printk("\n");
		else if(i%8==7)
			printk("  ");		
	}
	printk("......\n");	

}

/* return -1 if failed  */
extern struct net_device* getSmuxRealDev(struct net_device *vdev);
static int _rtl_fbHwnat_API_get_phyport(struct net_device* dev)
{
	int 			input_port = -1 ;
	unsigned int input_port_mask;
	int i;
	struct net_device* local_dev = NULL;	

	DBG_HWACCAPI_PRK("Enter %s (dev=%s)\n",__func__,dev->name);

#if 1
	if(dev->flags & IFF_POINTOPOINT) /* ppp wan */
	{			
		struct net_device* local_dev;	
		struct pppox_sock *po;			
		int wan_vid;		
		extern struct pppox_sock * ppp_get_pppox_sock(void* input_ppp);

		DBG_HWACCAPI_PRK("(%s)  ppp wan !!!!  \n",__func__);

		if ((po = ppp_get_pppox_sock(netdev_priv(dev))) == NULL)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			return -1;
		}

		local_dev = po->pppoe_dev;		
	}
	else
#endif
	{
		local_dev = dev;
	}
	

	if(!local_dev)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}
	
	
	DBG_HWACCAPI_PRK("(%s %d)  local_dev = %s  \n",__func__,__LINE__,local_dev->name);
	

	#ifdef CONFIG_RTL_MULTI_ETH_WAN
	if(local_dev->priv_flags & IFF_OSMUX)
	{
		struct net_device* rdev = getSmuxRealDev(local_dev);
		if(rdev == NULL)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			return -1;
		} 		

		local_dev = rdev;

		DBG_HWACCAPI_PRK("(%s %d)  local_dev = %s  \n",__func__,__LINE__,local_dev->name);
	}	
	#endif
	
	input_port_mask = re865x_get_phyportmask_by_name(local_dev->name);
	
	for(i=0;i<8;i++)
	{
		if(input_port_mask & (1<<i))
		{
			input_port = i;
			break;
		}
	}	

	DBG_HWACCAPI_PRK("Leave %s (input_port = %d)\n",__func__,input_port);
	return input_port;	
}

static int _rtl_fbHwnat_API_prase_hh_to_dmac(struct dst_entry* dst, void * daddr,char* dmac_ptr)
{
	struct neighbour *neigh = NULL;
	int return_value = -1;
	
	rcu_read_lock(); /* for reading neigh*/
	neigh = dst_neigh_lookup(dst,daddr);
	if (neigh) 
	{
		struct hh_cache *hh = &neigh->hh;
		
		if(hh)
		{
			unsigned seq;
			int hh_len;
			int hh_alen;
			char* ptr;
			int i;
			
			do {						
				seq = read_seqbegin(&hh->hh_lock);
				hh_len = hh->hh_len;
				hh_alen = HH_DATA_ALIGN(hh_len);				
				ptr = (char*)(hh->hh_data);

				DBG_HWACCAPI_PRK("hh_len:%d   hh_alen:%d   hh_data:",hh_len,hh_alen);
				for(i=0;i<hh_alen;i++)
					DBG_HWACCAPI_PRK("%X   ",ptr[i]&0xFF);
				DBG_HWACCAPI_PRK("\n");
				
				memcpy(dmac_ptr, ptr+(hh_alen-hh_len), ETH_ALEN);
				
			} while (read_seqretry(&hh->hh_lock, seq));

			return_value = 0;
		}
	}
	rcu_read_unlock();

	return return_value;	
}

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_V6UNICAST)
int rtl_fbHwnat_API_v6Unicast_hwacc_add(struct in6_addr *src_ip,unsigned int src_port,struct in6_addr *dst_ip,unsigned int dst_port,struct in6_addr *naptIp ,unsigned int naptPort, int protocol,
	int isUpstream, int lan_vlan_id, struct net_device* lan_dev, struct net_device* wan_dev,struct dst_entry* out_dst)
{
	rtl_fbHwnat_API_v6Unicast_entry_t* newentry = kmalloc(sizeof(rtl_fbHwnat_API_v6Unicast_entry_t), GFP_KERNEL);

	DBG_HWACCAPI_PRK("Enter %s  (src: %pI6:%d   dst:%u.%u.%u.%u:%d   ext:%pI6:%d  protocol:%d  lan_dev:%s(vid:%d) wan_dev:%s isUpstream:%d)\n"
		,__func__,src_ip->s6_addr32,src_port,dst_ip->s6_addr32,dst_port,naptIp->s6_addr32,naptPort,protocol,lan_dev->name,lan_vlan_id,wan_dev->name,isUpstream);
//	DBG_HWACCAPI_PRK("out_dst..dev:%s  ip:%pI6  \n",out_dst->dev->name,(*(u32*)dst_neigh_lookup(out_dst,(void *)dst_ip)->primary_key));

#if 0	
	memset(newentry,0,sizeof(rtl_fbHwnat_API_L34Unicast_entry_t));
	INIT_LIST_HEAD(&newentry->L34EntryList);

	newentry->hwnat_data.match_src_ip		= src_ip;
	newentry->hwnat_data.match_src_port		= src_port;
	newentry->hwnat_data.match_dst_ip		= dst_ip;
	newentry->hwnat_data.match_dst_port		= dst_port;
	newentry->hwnat_data.match_l4proto 		= protocol;
	newentry->record_ct						= ct;


	if(isUpstream)
	{
		newentry->hwnat_data.type 				= RTL_FBHWNAT_TYPE_L34_LAN_TO_WAN;
		newentry->hwnat_data.output_src_ip		= naptIp;
		newentry->hwnat_data.output_src_port	= naptPort;
		newentry->hwnat_data.output_dst_ip		= dst_ip;
		newentry->hwnat_data.output_dst_port	= dst_port;	
	}
	else
	{
		newentry->hwnat_data.type 				= RTL_FBHWNAT_TYPE_L34_WAN_TO_LAN;
		newentry->hwnat_data.output_src_ip		= src_ip;
		newentry->hwnat_data.output_src_port	= src_port;
		newentry->hwnat_data.output_dst_ip		= naptIp;
		newentry->hwnat_data.output_dst_port	= naptPort;	
	}

	/* lan info */
	if(isUpstream)
	{
		newentry->hwnat_data.match_vid		= lan_vlan_id==-1?RTL_LANVLANID:lan_vlan_id;
		newentry->hwnat_data.match_pppoe_id = -1;
		memcpy(newentry->hwnat_data.match_dst_mac,lan_dev->dev_addr,ETH_ALEN);
	}
	else
	{
		newentry->hwnat_data.output_vid		= lan_vlan_id==-1?RTL_LANVLANID:lan_vlan_id;	
		newentry->hwnat_data.output_pppoe_id	= -1;
		memcpy(newentry->hwnat_data.output_src_mac,lan_dev->dev_addr,ETH_ALEN);

		if (_rtl_fbHwnat_API_prase_hh_to_dmac(out_dst,(void *)&naptIp,newentry->hwnat_data.output_dst_mac)!=0) 
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		} 
	
	}

	/* wan info */	
#if 1
	if(wan_dev->flags & IFF_POINTOPOINT) /* ppp wan */
	{
		
		struct net_device* local_dev;	
		struct pppox_sock *po;
		int wan_vid;		
		extern struct pppox_sock * ppp_get_pppox_sock(void* input_ppp);

		DBG_HWACCAPI_PRK("(%s)  ppp wan !!!!  \n",__func__);

		if ((po = ppp_get_pppox_sock(netdev_priv(wan_dev))) == NULL)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		local_dev = po->pppoe_dev;
		if(!local_dev)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		DBG_HWACCAPI_PRK("(%s)  local_dev = %s  \n",__func__,local_dev->name);
		
		wan_vid = getVidOfSmuxDev(local_dev->name);

		if(isUpstream)
		{
			newentry->hwnat_data.output_pppoe_id	= po->pppoe_pa.sid;	
			newentry->hwnat_data.output_vid		= wan_vid;
			memcpy(newentry->hwnat_data.output_src_mac, local_dev->dev_addr,ETH_ALEN);
			memcpy(newentry->hwnat_data.output_dst_mac, po->pppoe_pa.remote, ETH_ALEN);
		}
		else
		{
			newentry->hwnat_data.match_pppoe_id	= po->pppoe_pa.sid;	
			newentry->hwnat_data.match_vid		= wan_vid;
			memcpy(newentry->hwnat_data.match_dst_mac, local_dev->dev_addr, ETH_ALEN);
		}
	
	}
	else /* ether wan */
#endif
	{
		int wan_vid = getVidOfSmuxDev(wan_dev->name);

		DBG_HWACCAPI_PRK("(%s)  ether wan !!!!  \n",__func__);
		
		if(isUpstream)
		{
			newentry->hwnat_data.output_pppoe_id	= -1;	
			newentry->hwnat_data.output_vid		= wan_vid;
			memcpy(newentry->hwnat_data.output_src_mac,wan_dev->dev_addr,ETH_ALEN);	
		
			if (_rtl_fbHwnat_API_prase_hh_to_dmac(out_dst,(void *)&dst_ip,newentry->hwnat_data.output_dst_mac)!=0) 
			{ 
				DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
				goto add_faield;
			}
		
		}
		else
		{
			newentry->hwnat_data.match_pppoe_id	= -1;	
			newentry->hwnat_data.match_vid		= wan_vid;
			memcpy(newentry->hwnat_data.match_dst_mac, wan_dev->dev_addr, ETH_ALEN);
		}
	}

	if(rtl865x_hwnat_L34Unicast_hwacc_add(&newentry->hwnat_data)!=0)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 
	list_add_tail(&newentry->L34EntryList,&rtl_fbHwnat_API_L34Unicast_list);

	DBG_HWACCAPI_PRK("Leave %s  SUCCESS!! (src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d   ext:%u.%u.%u.%u:%d  protocol:%d   pri_valid:%d pri_value:%d  lan_dev:%s wan_dev:%s isUpstream:%d)\n"
		,__func__,NIPQUAD(src_ip),src_port,NIPQUAD(dst_ip),dst_port,NIPQUAD(naptIp),naptPort,protocol,pri_valid,pri_value,lan_dev->name,wan_dev->name,isUpstream);
	
	return 0;
	
add_faield:
	if(newentry)
		kfree(newentry);
#endif
	return -1;
}

#if 0
int rtl_fbHwnat_API_v6Unicast_hwacc_query(struct nf_conn *ct)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr;
	int ret_upstream=0; 
	int ret_downstream=0;	
	
	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		if( entry_ptr->record_ct == ct )
		{
			if(entry_ptr->hwnat_data.type == RTL_FBHWNAT_TYPE_L34_LAN_TO_WAN)
				ret_upstream= rtl865x_hwnat_L34Unicast_hwacc_query(entry_ptr->hwnat_data.match_src_ip,entry_ptr->hwnat_data.match_src_port
					,entry_ptr->hwnat_data.match_dst_ip,entry_ptr->hwnat_data.match_dst_port
					,entry_ptr->hwnat_data.output_src_ip,entry_ptr->hwnat_data.output_src_port
					,entry_ptr->hwnat_data.match_l4proto,1);
			else
				ret_downstream = rtl865x_hwnat_L34Unicast_hwacc_query(entry_ptr->hwnat_data.match_src_ip,entry_ptr->hwnat_data.match_src_port
					,entry_ptr->hwnat_data.match_dst_ip,entry_ptr->hwnat_data.match_dst_port
					,entry_ptr->hwnat_data.output_dst_ip,entry_ptr->hwnat_data.output_dst_port
					,entry_ptr->hwnat_data.match_l4proto,0);
		}
	}

	DBG_HWACCAPI_PRK("Enter %s(ct:0x%p)  return upstream:%d  downstream:%d\n",__func__,ct,ret_upstream,ret_downstream);

	if(ret_upstream || ret_downstream)
		return 1;
	else
		return 0;	
}

int rtl_fbHwnat_API_v6Unicast_hwacc_del(struct nf_conn *ct)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr,*entry_nxt;

	DBG_HWACCAPI_PRK("Enter %s(ct:0x%p)\n",__func__,ct);
	
	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		if( entry_ptr->record_ct == ct )
		{
			if(rtl865x_hwnat_L34Unicast_hwacc_del(&entry_ptr->hwnat_data)==0)
			{ 
				list_del(&entry_ptr->L34EntryList);
				kfree(entry_ptr);		
				DBG_HWACCAPI_PRK("Enter %s SUCCESS !! (ct:0x%p)\n",__func__,ct);
			} 
		}
	}
	return 0;
}
#endif
#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST)
int rtl_fbHwnat_API_L2Unicast_hwacc_add(unsigned char* src_mac, unsigned char* dst_mac, struct net_device *in_dev, struct net_device *out_dev)
{	
	rtl_fbHwnat_API_L2Unicast_entry_t* newentry = kmalloc(sizeof(rtl_fbHwnat_API_L2Unicast_entry_t), GFP_KERNEL);
	int input_port;
	

	DBG_HWACCAPI_PRK("Enter %s  (%2X:%2X:%2X:%2X:%2X:%2X(%s) -> %2X:%2X:%2X:%2X:%2X:%2X(%s)) \n"	,__func__
		,src_mac[0],src_mac[1],src_mac[2],src_mac[3],src_mac[4],src_mac[5],in_dev->name
		,dst_mac[0],dst_mac[1],dst_mac[2],dst_mac[3],dst_mac[4],dst_mac[5],out_dev->name); 

	memset(newentry,0,sizeof(rtl_fbHwnat_API_L2Unicast_entry_t));
	INIT_LIST_HEAD(&newentry->L2EntryList);
	memcpy(newentry->hwnat_data.match_src_mac,src_mac,ETH_ALEN);
	memcpy(newentry->hwnat_data.match_dst_mac,dst_mac,ETH_ALEN);


	/* find input port */
	input_port = _rtl_fbHwnat_API_get_phyport(in_dev) ;
	
	if(input_port==-1)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 		
	
	
	/*  case 1.  LAN to WAN (upstream)  */
	if( (in_dev->priv_flags & IFF_DOMAIN_ELAN) && ((out_dev->priv_flags & IFF_DOMAIN_WAN) && (out_dev->priv_flags & IFF_OSMUX))  )
	{
		int wan_vid = getVidOfSmuxDev(out_dev->name);		

		newentry->hwnat_data.match_vid 			= -1;
		newentry->hwnat_data.output_vid 		= wan_vid;
		newentry->hwnat_data.match_in_phyport	= input_port;
		newentry->hwnat_data.type				= RTL_FBHWNAT_TYPE_L2_LAN_TO_WAN;
		
	}
	/*  case 2.  WAN to LAN (downstream) 	*/
	else if( ((in_dev->priv_flags & IFF_DOMAIN_WAN) && (in_dev->priv_flags & IFF_OSMUX)) && (out_dev->priv_flags & IFF_DOMAIN_ELAN) )
	{
		int wan_vid = getVidOfSmuxDev(in_dev->name);
		
		newentry->hwnat_data.match_vid 			= wan_vid;
		newentry->hwnat_data.output_vid 		= -1;
		newentry->hwnat_data.match_in_phyport	= input_port;
		newentry->hwnat_data.type				= RTL_FBHWNAT_TYPE_L2_WAN_TO_LAN;
	}
	/*  case3. Lan to Lan traffic */							
	else if( (in_dev->priv_flags & IFF_DOMAIN_ELAN) && (out_dev->priv_flags & IFF_DOMAIN_ELAN) )
	{
		newentry->hwnat_data.match_vid 			= -1;
		newentry->hwnat_data.output_vid 		= -1;
		newentry->hwnat_data.match_in_phyport	= input_port;
		newentry->hwnat_data.type				= RTL_FBHWNAT_TYPE_L2_LAN_TO_LAN;
		
	}
	else /* other case */
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 

	if(rtl865x_hwnat_L2Unicast_hwacc_add(&newentry->hwnat_data)!=0)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 

	list_add_tail(&newentry->L2EntryList,&rtl_fbHwnat_API_L2Unicast_list);

	
	DBG_HWACCAPI_PRK("%s SUCCCESS ! (%2X:%2X:%2X:%2X:%2X:%2X(%s) -> %2X:%2X:%2X:%2X:%2X:%2X(%s))\n",__func__
		,src_mac[0],src_mac[1],src_mac[2],src_mac[3],src_mac[4],src_mac[5],in_dev->name
		,dst_mac[0],dst_mac[1],dst_mac[2],dst_mac[3],dst_mac[4],dst_mac[5],out_dev->name); 
	return 0;

add_faield:
	if(newentry)
		kfree(newentry);
	return -1;
	
}

int rtl_fbHwnat_API_L2Unicast_hwacc_query(unsigned char* query_mac)
{
	int ret;

	ret = rtl865x_hwnat_L2Unicast_hwacc_query(query_mac);

	DBG_HWACCAPI_PRK("Enter %s  (%2X:%2X:%2X:%2X:%2X:%2X)  ret=%d\n",__func__
		,query_mac[0],query_mac[1],query_mac[2],query_mac[3],query_mac[4],query_mac[5],ret); 

	return ret;
}

int rtl_fbHwnat_API_L2Unicast_hwacc_del(unsigned char* del_mac)
{
	rtl_fbHwnat_API_L2Unicast_entry_t* entry_ptr,*entry_nxt;

	DBG_HWACCAPI_PRK("Enter %s  (%2X:%2X:%2X:%2X:%2X:%2X)\n",__func__
		,del_mac[0],del_mac[1],del_mac[2],del_mac[3],del_mac[4],del_mac[5]); 
	
	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_L2Unicast_list,L2EntryList)
	{
		if(!memcmp(entry_ptr->hwnat_data.match_src_mac,del_mac,ETH_ALEN) || !memcmp(entry_ptr->hwnat_data.match_dst_mac,del_mac,ETH_ALEN))
		{
			if(rtl865x_hwnat_L2Unicast_hwacc_del(&entry_ptr->hwnat_data)==0)
			{ 
				DBG_HWACCAPI_PRK("%s SUCCCESS ! (%2X:%2X:%2X:%2X:%2X:%2X -> %2X:%2X:%2X:%2X:%2X:%2X)\n",__func__
				,entry_ptr->hwnat_data.match_src_mac[0],entry_ptr->hwnat_data.match_src_mac[1],entry_ptr->hwnat_data.match_src_mac[2]
				,entry_ptr->hwnat_data.match_src_mac[3],entry_ptr->hwnat_data.match_src_mac[4],entry_ptr->hwnat_data.match_src_mac[5]
				,entry_ptr->hwnat_data.match_dst_mac[0],entry_ptr->hwnat_data.match_dst_mac[1],entry_ptr->hwnat_data.match_dst_mac[2]
				,entry_ptr->hwnat_data.match_dst_mac[3],entry_ptr->hwnat_data.match_dst_mac[4],entry_ptr->hwnat_data.match_dst_mac[5]); 

				list_del(&entry_ptr->L2EntryList);
				kfree(entry_ptr);
			} 
		}
	}
	return 0;
}

int rtl_fbHwnat_API_L2Unicast_hwacc_clean(void)
{
	rtl_fbHwnat_API_L2Unicast_entry_t* entry_ptr,*entry_nxt;

	DBG_HWACCAPI_PRK("Enter %s  \n",__func__); 
	
	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_L2Unicast_list,L2EntryList)
	{
		if(rtl865x_hwnat_L2Unicast_hwacc_del(&entry_ptr->hwnat_data)==0)
		{ 
			DBG_HWACCAPI_PRK("%s SUCCCESS ! (%2X:%2X:%2X:%2X:%2X:%2X -> %2X:%2X:%2X:%2X:%2X:%2X)\n",__func__
			,entry_ptr->hwnat_data.match_src_mac[0],entry_ptr->hwnat_data.match_src_mac[1],entry_ptr->hwnat_data.match_src_mac[2]
			,entry_ptr->hwnat_data.match_src_mac[3],entry_ptr->hwnat_data.match_src_mac[4],entry_ptr->hwnat_data.match_src_mac[5]
			,entry_ptr->hwnat_data.match_dst_mac[0],entry_ptr->hwnat_data.match_dst_mac[1],entry_ptr->hwnat_data.match_dst_mac[2]
			,entry_ptr->hwnat_data.match_dst_mac[3],entry_ptr->hwnat_data.match_dst_mac[4],entry_ptr->hwnat_data.match_dst_mac[5]); 

			list_del(&entry_ptr->L2EntryList);
			kfree(entry_ptr);
		} 
	}
	return 0;
}

void rtl_fbHwnat_L2Unicast_hwacc_dumpdata(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data)
{
	printk("\t(%2X:%2X:%2X:%2X:%2X:%2X(phy port :%d) -> %2X:%2X:%2X:%2X:%2X:%2X) , match_vid:%d  ,output_vid:%d ,  type: %s\n"
		,input_data->match_src_mac[0],input_data->match_src_mac[1],input_data->match_src_mac[2]
		,input_data->match_src_mac[3],input_data->match_src_mac[4],input_data->match_src_mac[5],input_data->match_in_phyport 
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2]
		,input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5],input_data->match_vid,input_data->output_vid,str_fbHwnat_type[input_data->type]); 
}

int _rtl_fbHwnat_API_L2Unicast_hwacc_record(struct sk_buff *skb)
{
	rtl_fbHwnat_API_recording_t* candidate_entry = NULL ;
	int i;
	struct ethhdr *eth;
	struct vlan_ethhdr *veh;

	//DBG_HWACCAPI_PRK("Enter %s ( dev:%s)\n",__func__,src_dev->name);	

	/* Step1. sanity check */
	if(skb==NULL)
	{
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}
	eth = (struct ethhdr *)eth_hdr(skb);

	if(eth->h_proto != htons(ETH_P_8021Q))
	{
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		return -1;
	}
	veh = (struct vlan_ethhdr *)skb->data;

	
	/* Step2. duplicate check */
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
	{
		if(rtl_recording_array[i].inuse
			&& rtl_recording_array[i].type == RTL_FBHWNAT_RECORD_TYPE_L2UNICAST
			&& !memcmp(&rtl_recording_array[i].srcMac[0],(unsigned char *)eth,ETH_ALEN))
		{
			#if 0
			DBG_HWACCAPI_PRK("Leave %s (already existed ! ) \n",__func__);
			#endif
			rtl_recording_array[i].record_time = jiffies;
			return 0;
		}
	}

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
		_rtl_fbHwnat_API_hwacc_dump_packet(skb);
		_rtl_fbHwnat_API_hwacc_dump_record_entry_all();
	}
	
	/* Step3. Select entry to record it */		
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
	{
		if( !rtl_recording_array[i].inuse)
		{
			candidate_entry = &rtl_recording_array[i];
			break;
		}
		else
		{
			if(!candidate_entry)
				candidate_entry = &rtl_recording_array[i];
			else
			{
				if(rtl_recording_array[i].record_time < candidate_entry->record_time)
				{
					candidate_entry = &rtl_recording_array[i];
					continue;
				}
			}
		}
	}	

	candidate_entry->type = RTL_FBHWNAT_RECORD_TYPE_L2UNICAST;
	memcpy(&candidate_entry->srcMac[0],(unsigned char *)eth,ETH_ALEN);
	candidate_entry->svid = veh->h_vlan_TCI&0xfff;
	candidate_entry->record_time = jiffies;
	candidate_entry->inuse = 1;

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
		_rtl_fbHwnat_API_hwacc_dump_record_entry_all();

	DBG_HWACCAPI_PRK("Leave %s SUCCESS \n",__func__);	

	return 0;
}

static int rtl_fbHwnat_proc_l2_hwacc_read(struct seq_file *f, void *data)
{
	rtl_fbHwnat_API_L2Unicast_entry_t* entry_ptr;
	int index=0;
	
	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_L2Unicast_list,L2EntryList)
	{
		printk("[ Entry %02d ]\n",index);
		rtl_fbHwnat_L2Unicast_hwacc_dumpdata(&entry_ptr->hwnat_data);
		index ++;
	}
	
	return 0;
}

int fbHwnat_l2_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count];
	char *strptr;
	char *cmdptr;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if(!strncmp(cmdptr,"clear",5))
	{
		rtl_fbHwnat_API_L2Unicast_hwacc_clean();
	}
	else
	{
		goto errout;
	}

	return count;

errout:
	printk("Invalid args!\n\n");
	printk("Usage:\n");
	printk("echo clear > /proc/fbHwnat/l2\n");
	return count;
}	

static int read_proc_open_fbHwant_l2(struct inode *inode, struct file *file) {
	return(single_open(file, rtl_fbHwnat_proc_l2_hwacc_read, NULL));
}

static ssize_t write_proc_fbHwnat_l2(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return fbHwnat_l2_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_fbHwnat_l2 = {
	.open     = read_proc_open_fbHwant_l2,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_fbHwnat_l2,
};

#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST)
int rtl_fbHwnat_API_L34Unicast_hwacc_add(unsigned int intIp,unsigned int intPort,unsigned int remIp,unsigned int remPort,unsigned int naptIp ,unsigned int naptPort, int protocol,
	int isUpstream, int lan_vlan_id, struct net_device* lan_dev, struct net_device* wan_dev,struct dst_entry* out_dst,unsigned int pri_valid,unsigned int pri_value,unsigned int dscpRmk_valid,unsigned int dscpRmk_value,struct nf_conn *ct)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* newentry = kmalloc(sizeof(rtl_fbHwnat_API_L34Unicast_entry_t), GFP_KERNEL);

	DBG_HWACCAPI_PRK("Enter %s  (src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d   ext:%u.%u.%u.%u:%d  protocol:%d   pri_valid:%d pri_value:%d  lan_dev:%s(vid:%d) wan_dev:%s isUpstream:%d)\n"
		,__func__,NIPQUAD(intIp),intPort,NIPQUAD(remIp),remPort,NIPQUAD(naptIp),naptPort,protocol,pri_valid,pri_value,lan_dev->name,lan_vlan_id>0?lan_vlan_id:RTL_LANVLANID,wan_dev->name,isUpstream);
	DBG_HWACCAPI_PRK("out_dst..dev:%s  ip:%u.%u.%u.%u  \n",out_dst->dev->name,NIPQUAD(*(u32*)dst_neigh_lookup(out_dst,(void *)&remIp)->primary_key));

	
	memset(newentry,0,sizeof(rtl_fbHwnat_API_L34Unicast_entry_t));
	INIT_LIST_HEAD(&newentry->L34EntryList);

	newentry->hwnat_data.match_src_ip		= intIp;
	newentry->hwnat_data.match_src_port		= intPort;
	newentry->hwnat_data.match_dst_ip		= remIp;
	newentry->hwnat_data.match_dst_port		= remPort;
	newentry->hwnat_data.match_l4proto 		= protocol;
	newentry->record_ct						= ct;


	if(isUpstream)
	{
		newentry->hwnat_data.type 				= RTL_FBHWNAT_TYPE_L34_LAN_TO_WAN;
		newentry->hwnat_data.output_src_ip		= naptIp;
		newentry->hwnat_data.output_src_port	= naptPort;
		newentry->hwnat_data.output_dst_ip		= remIp;
		newentry->hwnat_data.output_dst_port	= remPort;	
	}
	else
	{
		newentry->hwnat_data.type 				= RTL_FBHWNAT_TYPE_L34_WAN_TO_LAN;
		newentry->hwnat_data.output_src_ip		= intIp;
		newentry->hwnat_data.output_src_port	= intPort;
		newentry->hwnat_data.output_dst_ip		= naptIp;
		newentry->hwnat_data.output_dst_port	= naptPort;	
	}

	/* lan info */
	if(isUpstream)
	{
		newentry->hwnat_data.match_vid		= lan_vlan_id<=0?RTL_LANVLANID:lan_vlan_id;
		newentry->hwnat_data.match_pppoe_id = -1;
		memcpy(newentry->hwnat_data.match_dst_mac,lan_dev->dev_addr,ETH_ALEN);
	}
	else
	{
		newentry->hwnat_data.output_vid		= lan_vlan_id<=0?RTL_LANVLANID:lan_vlan_id;	
		newentry->hwnat_data.output_pppoe_id	= -1;
		memcpy(newentry->hwnat_data.output_src_mac,lan_dev->dev_addr,ETH_ALEN);

		if (_rtl_fbHwnat_API_prase_hh_to_dmac(out_dst,(void *)&naptIp,newentry->hwnat_data.output_dst_mac)!=0) 
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		} 
	
	}

	/* wan info */	
#if 1
	if(wan_dev->flags & IFF_POINTOPOINT) /* ppp wan */
	{
		
		struct net_device* local_dev;	
		struct pppox_sock *po;
		int wan_vid;		
		extern struct pppox_sock * ppp_get_pppox_sock(void* input_ppp);

		DBG_HWACCAPI_PRK("(%s)  ppp wan !!!!  \n",__func__);

		if ((po = ppp_get_pppox_sock(netdev_priv(wan_dev))) == NULL)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		local_dev = po->pppoe_dev;
		if(!local_dev)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		DBG_HWACCAPI_PRK("(%s)  local_dev = %s  \n",__func__,local_dev->name);
		
		wan_vid = getVidOfSmuxDev(local_dev->name);

		if(isUpstream)
		{
			newentry->hwnat_data.output_pppoe_id	= po->pppoe_pa.sid;	
			newentry->hwnat_data.output_vid		= wan_vid;
			memcpy(newentry->hwnat_data.output_src_mac, local_dev->dev_addr,ETH_ALEN);
			memcpy(newentry->hwnat_data.output_dst_mac, po->pppoe_pa.remote, ETH_ALEN);
		}
		else
		{
			newentry->hwnat_data.match_pppoe_id	= po->pppoe_pa.sid;	
			newentry->hwnat_data.match_vid		= wan_vid;
			memcpy(newentry->hwnat_data.match_dst_mac, local_dev->dev_addr, ETH_ALEN);
		}
	
	}
	else /* ether wan */
#endif
	{
		int wan_vid = getVidOfSmuxDev(wan_dev->name);

		wan_vid = (wan_vid>0)?wan_vid:RTL_WANVLANID;
		
		DBG_HWACCAPI_PRK("(%s)  ether wan (vid:%d)!!!!  \n",__func__,wan_vid);

		if(isUpstream)
		{
			newentry->hwnat_data.output_pppoe_id	= -1;	
			newentry->hwnat_data.output_vid		= wan_vid;
			memcpy(newentry->hwnat_data.output_src_mac,wan_dev->dev_addr,ETH_ALEN);	
		
			if (_rtl_fbHwnat_API_prase_hh_to_dmac(out_dst,(void *)&remIp,newentry->hwnat_data.output_dst_mac)!=0) 
			{ 
				DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
				goto add_faield;
			}
		
		}
		else
		{
			newentry->hwnat_data.match_pppoe_id	= -1;	
			newentry->hwnat_data.match_vid		= wan_vid;
			memcpy(newentry->hwnat_data.match_dst_mac, wan_dev->dev_addr, ETH_ALEN);
		}
	}

	if(rtl865x_hwnat_L34Unicast_hwacc_add(&newentry->hwnat_data)!=0)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 
	list_add_tail(&newentry->L34EntryList,&rtl_fbHwnat_API_L34Unicast_list);

	DBG_HWACCAPI_PRK("Leave %s  SUCCESS!! (src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d   ext:%u.%u.%u.%u:%d  protocol:%d   pri_valid:%d pri_value:%d  lan_dev:%s wan_dev:%s isUpstream:%d)\n"
		,__func__,NIPQUAD(intIp),intPort,NIPQUAD(remIp),remPort,NIPQUAD(naptIp),naptPort,protocol,pri_valid,pri_value,lan_dev->name,wan_dev->name,isUpstream);
	
	return 0;
	
add_faield:
	if(newentry)
		kfree(newentry);
	return -1;
}

int rtl_fbHwnat_API_L34Unicast_hwacc_query(struct nf_conn *ct)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr;
	int ret_upstream=0; 
	int ret_downstream=0;	
	
	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		if( entry_ptr->record_ct == ct )
		{
			if(entry_ptr->hwnat_data.type == RTL_FBHWNAT_TYPE_L34_LAN_TO_WAN)
				ret_upstream= rtl865x_hwnat_L34Unicast_hwacc_query(entry_ptr->hwnat_data.match_src_ip,entry_ptr->hwnat_data.match_src_port
					,entry_ptr->hwnat_data.match_dst_ip,entry_ptr->hwnat_data.match_dst_port
					,entry_ptr->hwnat_data.output_src_ip,entry_ptr->hwnat_data.output_src_port
					,entry_ptr->hwnat_data.match_l4proto,1);
			else
				ret_downstream = rtl865x_hwnat_L34Unicast_hwacc_query(entry_ptr->hwnat_data.match_src_ip,entry_ptr->hwnat_data.match_src_port
					,entry_ptr->hwnat_data.match_dst_ip,entry_ptr->hwnat_data.match_dst_port
					,entry_ptr->hwnat_data.output_dst_ip,entry_ptr->hwnat_data.output_dst_port
					,entry_ptr->hwnat_data.match_l4proto,0);
		}
	}

	DBG_HWACCAPI_PRK("Enter %s(ct:0x%p)  return upstream:%d  downstream:%d\n",__func__,ct,ret_upstream,ret_downstream);

	if(ret_upstream || ret_downstream)
		return 1;
	else
		return 0;	
}

int rtl_fbHwnat_API_L34Unicast_hwacc_del(struct nf_conn *ct)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr,*entry_nxt;

	DBG_HWACCAPI_PRK("Enter %s(ct:0x%p)\n",__func__,ct);
	
	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		if( entry_ptr->record_ct == ct )
		{
			if(rtl865x_hwnat_L34Unicast_hwacc_del(&entry_ptr->hwnat_data)==0)
			{ 
				list_del(&entry_ptr->L34EntryList);
				kfree(entry_ptr);		
				DBG_HWACCAPI_PRK("Enter %s SUCCESS !! (ct:0x%p)\n",__func__,ct);
			} 
		}
	}
	return 0;
}

int rtl_fbHwnat_API_L34Unicast_hwacc_clean(void)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr,*entry_nxt;

	DBG_HWACCAPI_PRK("Enter %s\n",__func__);
	
	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		if(rtl865x_hwnat_L34Unicast_hwacc_del(&entry_ptr->hwnat_data)==0)
		{ 
			list_del(&entry_ptr->L34EntryList);
			kfree(entry_ptr);		
		} 
	}
	return 0;
}

void rtl_fbHwnat_L34Unicast_hwacc_dumpdata(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data)
{
	printk("\t(Before)\n");
	printk("\t dmac: %2X:%2X:%2X:%2X:%2X:%2X ,vid : %d ,pppoe_id :%d \n\
			src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d   protocol:%d  type:%s \n"
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2],input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5],input_data->match_vid,input_data->match_pppoe_id
		,NIPQUAD(input_data->match_src_ip),input_data->match_src_port,NIPQUAD(input_data->match_dst_ip),input_data->match_dst_port,input_data->match_l4proto , str_fbHwnat_type[input_data->type]);

	printk("\t(After)\n");
	printk("\t smac: %2X:%2X:%2X:%2X:%2X:%2X dmac: %2X:%2X:%2X:%2X:%2X:%2X  ,vid : %d ,pppoe_id :%d \n\
			src: %u.%u.%u.%u:%d   dst:%u.%u.%u.%u:%d \n"
		,input_data->output_src_mac[0],input_data->output_src_mac[1],input_data->output_src_mac[2],input_data->output_src_mac[3],input_data->output_src_mac[4],input_data->output_src_mac[5]
		,input_data->output_dst_mac[0],input_data->output_dst_mac[1],input_data->output_dst_mac[2],input_data->output_dst_mac[3],input_data->output_dst_mac[4],input_data->output_dst_mac[5],input_data->output_vid,input_data->output_pppoe_id
		,NIPQUAD(input_data->output_src_ip),input_data->output_src_port,NIPQUAD(input_data->output_dst_ip),input_data->output_dst_port);
	
}

static int rtl_fbHwnat_proc_l34_hwacc_read(struct seq_file *f, void *data)
{
	rtl_fbHwnat_API_L34Unicast_entry_t* entry_ptr;
	int index=0;
	
	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_L34Unicast_list,L34EntryList)
	{
		printk("[ Entry %02d ]\n",index);
		printk("record_ct:%p \n",entry_ptr->record_ct);
		rtl_fbHwnat_L34Unicast_hwacc_dumpdata(&entry_ptr->hwnat_data);
		index ++;
	}
	
	return 0;
}

int fbHwnat_l34_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count];
	char *strptr;
	char *cmdptr;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if(!strncmp(cmdptr,"clear",5))
	{
		rtl_fbHwnat_API_L34Unicast_hwacc_clean();
	}
	else
	{
		goto errout;
	}

	return count;

errout:
	printk("Invalid args!\n\n");
	printk("Usage:\n");
	printk("echo clear > /proc/fbHwnat/l34\n");
	return count;
}	

static int read_proc_open_fbHwant_l34(struct inode *inode, struct file *file) {
	return(single_open(file, rtl_fbHwnat_proc_l34_hwacc_read, NULL));
}

static ssize_t write_proc_fbHwnat_l34(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return fbHwnat_l2_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_fbHwnat_l34 = {
	.open     = read_proc_open_fbHwant_l34,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_fbHwnat_l34,
};

#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST)
int _rtl_fbHwnat_API_Multicast_hwacc_record(struct sk_buff *skb, struct net_device*	src_dev)
{
	rtl_fbHwnat_API_recording_t* candidate_entry = NULL ;
	int i;
	struct iphdr *iph=NULL;

	//DBG_HWACCAPI_PRK("Enter %s ( dev:%s)\n",__func__,src_dev->name);	

	/* Step1. sanity check */
	if(unlikely(!src_dev))
	{
		if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
			printk("Leave %s @ %d (ori_dev = NULL )\n",__func__,__LINE__);
		return -1;
	}	

	if((!(src_dev->flags & IFF_POINTOPOINT)) && (!(src_dev->priv_flags & IFF_DOMAIN_WAN)) )
	{
		if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
			printk("Leave %s @ %d (must be downstream )\n",__func__,__LINE__);
		return -1;
	}
	
	if(eth_hdr(skb)->h_proto != ETH_P_IP)
	{
		if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
			printk("Leave %s @ %d (proto:0x%x must be ipv4 packet(0x%x) )\n",__func__,__LINE__,eth_hdr(skb)->h_proto,ETH_P_IP);
		return -1;
	}

	if(!skb_mac_header_was_set(skb))
	{
		if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
			printk("Leave %s @ %d (proto:0x%x must be ipv4 packet(0x%x) )\n",__func__,__LINE__,eth_hdr(skb)->h_proto,ETH_P_IP);
		return -1;
	}
	
#ifdef CONFIG_RTL_MULTI_ETH_WAN
	if(!(src_dev->priv_flags & IFF_OSMUX))
		return -1;
#endif	

	if(eth_hdr(skb)->h_proto != htons(ETH_P_IP) && eth_hdr(skb)->h_proto != htons(ETH_P_8021Q))
	{
		if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
			printk("Leave %s @ %d (proto:0x%x must be ipv4 packet(0x%x) )\n",__func__,__LINE__,eth_hdr(skb)->h_proto,ETH_P_IP);
		return -1;
	}	

	if(eth_hdr(skb)->h_proto == htons(ETH_P_8021Q))
		iph = (struct iphdr *)(skb->data+VLAN_HLEN);
	else
		iph = (struct iphdr *)(skb->data);

	/* Step2. duplicate check */
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
	{
		if(rtl_recording_array[i].inuse
			&& rtl_recording_array[i].type == RTL_FBHWNAT_RECORD_TYPE_MULTICAST
			&& rtl_recording_array[i].sip == iph->saddr
			&& rtl_recording_array[i].dip == iph->daddr
			&& rtl_recording_array[i].srcDev == src_dev)
		{
			if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
				printk("Leave %s (already existed ! ) (record sip:%pI4   dip:%pI4  dev:%s)\n",__func__
					,&rtl_recording_array[i].sip,&rtl_recording_array[i].dip,rtl_recording_array[i].srcDev->name);
			rtl_recording_array[i].record_time = jiffies;
			return 0;
		}
	}

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_MCAST)
	{
		_rtl_fbHwnat_API_hwacc_dump_packet(skb);
		_rtl_fbHwnat_API_hwacc_dump_record_entry_all();
	}
	
	/* Step3. Select entry to record it */		
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
	{
		if( !rtl_recording_array[i].inuse)
		{
			candidate_entry = &rtl_recording_array[i];
			break;
		}
		else
		{
			if(!candidate_entry)
				candidate_entry = &rtl_recording_array[i];
			else
			{
				if(rtl_recording_array[i].record_time < candidate_entry->record_time)
				{
					candidate_entry = &rtl_recording_array[i];
					continue;
				}
			}
		}
	}	

	candidate_entry->type = RTL_FBHWNAT_RECORD_TYPE_MULTICAST;
	candidate_entry->sip = iph->saddr;
	candidate_entry->dip = iph->daddr;
	candidate_entry->srcDev = src_dev;
	candidate_entry->record_time = jiffies;
	candidate_entry->inuse = 1;

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
		_rtl_fbHwnat_API_hwacc_dump_record_entry_all();

		printk("Leave %s SUCCESS (record sip:%pI4   dip:%pI4  dev:%s) \n",__func__
		,&candidate_entry->sip,&candidate_entry->dip,candidate_entry->srcDev->name);	
	}

	return 0;
}

int rtl_fbHwnat_API_Multicast_hwacc_add(struct sk_buff *skb, unsigned int brFwdPortMask,unsigned int srcPort)
{
	rtl_fbHwnat_API_Multicast_entry_t* newentry=NULL;
	int i;
	rtl_fbHwnat_API_recording_t* recording_entry = NULL ;
	int _wan_vid;	
	int _pppoe_ssid;	
	char _dst_mac[ETH_ALEN];
	struct net_device *srcDev;

	DBG_HWACCAPI_PRK("Enter (%s) fwd_port_mbr(mask):0x%x srcPort:%d dip:%d.%d.%d.%d\n",__func__
			,brFwdPortMask,srcPort
			,(ip_hdr(skb)->daddr>>24)&0xff,(ip_hdr(skb)->daddr>>16)&0xff,(ip_hdr(skb)->daddr>>8)&0xff,(ip_hdr(skb)->daddr>>0)&0xff);

	if(RTL_DEBUG_LEVEL&RTL_DEBUG_LEVEL_HWACCAPI)
	{
		_rtl_fbHwnat_API_hwacc_dump_packet(skb);
		_rtl_fbHwnat_API_hwacc_dump_record_entry_all();
	}

	/* Step1. sanity check */
	for(i=0;i<RECORDING_MAXNUM_NUM;i++)	
	{
		if(rtl_recording_array[i].inuse && rtl_recording_array[i].dip==ip_hdr(skb)->daddr)
		{
			recording_entry = &rtl_recording_array[i];
			break;
		}
	}
	if(!recording_entry)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 	

	/* Step2. retrieve match data */
	newentry = kmalloc(sizeof(rtl_fbHwnat_API_Multicast_entry_t), GFP_KERNEL);
	memset(newentry,0,sizeof(rtl_fbHwnat_API_Multicast_entry_t));
	INIT_LIST_HEAD(&newentry->MulEntryList);

	srcDev = recording_entry->srcDev;
	/* wan info */	
	if(srcDev->flags & IFF_POINTOPOINT) /* ppp wan */
	{		
		struct net_device* local_dev;	
		struct pppox_sock *po;			
		extern struct pppox_sock * ppp_get_pppox_sock(void* input_ppp);

		DBG_HWACCAPI_PRK("(%s)	ppp wan !!!!  \n",__func__);
		
		if ((po = ppp_get_pppox_sock(netdev_priv(srcDev))) == NULL)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		local_dev = po->pppoe_dev;
		if(!local_dev)
		{ 
			DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
			goto add_faield;
		}

		DBG_HWACCAPI_PRK("(%s)	local_dev = %s	\n",__func__,local_dev->name);
		
		_wan_vid = getVidOfSmuxDev(local_dev->name);

		_pppoe_ssid = po->pppoe_pa.sid; 
		memcpy(_dst_mac,local_dev->dev_addr,ETH_ALEN);

	}
	else /* ether wan */
	{
		DBG_HWACCAPI_PRK("(%s)	ether wan !!!!	\n",__func__);

		_wan_vid = getVidOfSmuxDev(srcDev->name);
		
		_pppoe_ssid = -1;
		_dst_mac[0] = 0x01;
		_dst_mac[1] = 0x00;
		_dst_mac[2] = 0x5e;
		_dst_mac[3] = (recording_entry->dip & 0x00EF0000)>>16;
		_dst_mac[4] = (recording_entry->dip & 0x0000FF00)>>8;
		_dst_mac[5] = (recording_entry->dip & 0x000000FF);
	}

	newentry->hwnat_data.match_in_phyport	= srcPort; 
	newentry->hwnat_data.match_vid		= _wan_vid;
	newentry->hwnat_data.match_pppoe_id 	= _pppoe_ssid;
	memcpy(newentry->hwnat_data.match_dst_mac,_dst_mac,ETH_ALEN);
	newentry->hwnat_data.match_src_ip		= recording_entry->sip;
	newentry->hwnat_data.match_grp_ip		= recording_entry->dip;
	newentry->fwd_member_portmask = brFwdPortMask & ~(1<<srcPort);

	if(rtl865x_hwnat_Multicast_hwacc_add(&newentry->hwnat_data,newentry->fwd_member_portmask)!=0)
	{ 
		DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
		goto add_faield;
	} 

	list_add_tail(&newentry->MulEntryList,&rtl_fbHwnat_API_Multicast_list);
	memset(recording_entry,0,sizeof(rtl_fbHwnat_API_recording_t));


	DBG_HWACCAPI_PRK("%s SUCCCESS !\n",__func__); 
	return 0;

	add_faield:
	if(newentry)
		kfree(newentry);
	return -1;

}

int rtl_fbHwnat_API_Multicast_hwacc_change_mbr(unsigned int sip,unsigned int gip,unsigned int brFwdPortMask)
{
	rtl_fbHwnat_API_Multicast_entry_t* entry_ptr;
	DBG_HWACCAPI_PRK("Enter %s (sip:%pI4 gip:%pI4  =>  member:0x%x)\n",__func__,&sip,&gip,brFwdPortMask);
	rtl865x_hwnat_Multicast_hwacc_entry_t *Mulhwacc_entry=NULL;


	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_Multicast_list,MulEntryList)
	{
		if(entry_ptr->hwnat_data.match_src_ip == sip && entry_ptr->hwnat_data.match_grp_ip == gip)
		{
			if(rtl865x_hwnat_Multicast_hwacc_change_mbr(&entry_ptr->hwnat_data,brFwdPortMask)!=SUCCESS)
			{
				DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
				return FAILED;
			}

			DBG_HWACCAPI_PRK("Leave %s success\n",__func__);
			return 0;
		}
	}

	DBG_HWACCAPI_PRK("Leave %s @ %d\n",__func__,__LINE__);
	return -1;
}

int rtl_fbHwnat_API_Multicast_hwacc_del(unsigned int sip,unsigned int gip)
{
	rtl_fbHwnat_API_Multicast_entry_t* entry_ptr,*entry_nxt;
	DBG_HWACCAPI_PRK("Enter %s (gip:%pI4  )\n",__func__,&gip);

	list_for_each_entry_safe(entry_ptr,entry_nxt,&rtl_fbHwnat_API_Multicast_list,MulEntryList)
	{
		if((sip==0 ||  entry_ptr->hwnat_data.match_src_ip == sip) && entry_ptr->hwnat_data.match_grp_ip == gip)
		{
			if(rtl865x_hwnat_Multicast_hwacc_del(&entry_ptr->hwnat_data)==0)
			{ 
				DBG_HWACCAPI_PRK("%s SUCCESS!!\n",__func__);
				list_del(&entry_ptr->MulEntryList);
				kfree(entry_ptr);
			} 		
		}
	}

	return 0;
}

void rtl_fbHwnat_Multicast_hwacc_dumpdata(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data)
{
	printk("\tdmac: %02X:%02X:%02X:%02X:%02X:%02X sip: %u.%u.%u.%u  gip:%u.%u.%u.%u , in phy port :%d, vid : %d ,pppoe_id :%d\n"
		,input_data->match_dst_mac[0],input_data->match_dst_mac[1],input_data->match_dst_mac[2]
		,input_data->match_dst_mac[3],input_data->match_dst_mac[4],input_data->match_dst_mac[5]
		,NIPQUAD(input_data->match_src_ip),NIPQUAD(input_data->match_grp_ip),input_data->match_in_phyport,input_data->match_vid,input_data->match_pppoe_id); 
}

static int rtl_fbHwnat_proc_Multicast_hwacc_read(struct seq_file *f, void *data)
{
	rtl_fbHwnat_API_Multicast_entry_t* entry_ptr;
	int index=0;
	
	list_for_each_entry(entry_ptr,&rtl_fbHwnat_API_Multicast_list,MulEntryList)
	{
		printk("[ Entry %02d ]\n",index);		
		rtl_fbHwnat_Multicast_hwacc_dumpdata(&entry_ptr->hwnat_data);
		printk("\t fwd_member_portmask:0x%X \n",entry_ptr->fwd_member_portmask);
		index ++;
	}

//	_reHwnat_API_Multicast_hwacc_dump_record_entry_all();
	
	return 0;
}

int fbHwnat_v4Mc_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	return 0;
}	

static int read_proc_open_fbHwant_v4Mc(struct inode *inode, struct file *file) {
	return(single_open(file, rtl_fbHwnat_proc_Multicast_hwacc_read, NULL));
}

static ssize_t write_proc_fbHwnat_v4Mc(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return fbHwnat_v4Mc_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_fbHwnat_v4Mc = {
	.open     = read_proc_open_fbHwant_v4Mc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_fbHwnat_v4Mc,
};
#endif

#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
int rtl_fbHwnat_API_OutputQoS_hwacc_get(int vid,int *type, int *swQid, int *dot1pRmk, int *dscpRmk, int *pri)
{
	int ret;

	if(vid<0 || vid>4095)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	ret = rtl865x_hwnat_OutputQoS_hwacc_get(vid,type,swQid,dot1pRmk,dscpRmk,pri);
	
	return ret;
}

int rtl_fbHwnat_API_OutputQoS_hwacc_add(int type,int vid,int swQid, int dot1pRmk, int dscpRmk)
{
	DBG_HWACCAPI_PRK("Enter %s vid:%d swQid:%d 1pRmk:%d dscpRmk:%d @ %d\n",__func__,vid,swQid,dot1pRmk,dscpRmk,__LINE__);

	/* parameter check */
	if(dscpRmk>63 || dot1pRmk>7)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(vid<0 || vid>4095)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_hwnat_OutputQoS_hwacc_add(type, vid, swQid, dot1pRmk, dscpRmk)!=0)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	return 0;
}

int rtl_fbHwnat_API_OutputQoS_del(int vid)
{
	int i;

	/* parameter check */
	if(vid<0 || vid>4095)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}

	if(rtl865x_hwnat_OutputQoS_hwacc_del(vid)!=0)
	{
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return -1;
	}
	return 0;
}

static void outputQoS_show(void) 
{
	int i,type,swQid,dot1pRmk,dscpRmk,intPri;
	
	printk("(DIR)VLAN <----> \tQueue swIdx  \tRemark_802.1p \tRemark_DSCP	\tH/W priority\n");
	for(i=0;i<4096;i++)
	{
			char str_remark_8021p[10]="-",str_remark_dscp[10]="-",str_dir[10]="";
			if(rtl_fbHwnat_API_OutputQoS_hwacc_get(i,&type,&swQid,&dot1pRmk,&dscpRmk,&intPri)==0)
			{
				if(type==RTL_FBHWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN)
					sprintf(str_dir,"%s","ingress");
				else
					sprintf(str_dir,"%s","egress");
				if((dot1pRmk>=0) && (dot1pRmk<=7))
						sprintf(str_remark_8021p,"%d",dot1pRmk);
				if((dscpRmk>=0) && (dscpRmk<=63))
						sprintf(str_remark_dscp,"%d",dscpRmk);

				printk("%s-%d \t\t%d \t\t%s \t\t%s \t\t\t%d\n"
				,str_dir
				,i
				,swQid
				,str_remark_8021p
				,str_remark_dscp
				,intPri);
			}
	}

}

static int outputQoS_proc_read(struct seq_file *f, void *data) {

	outputQoS_show();
	return 0;
}

int outputQoS_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count];
	char *strptr;
	char *cmdptr;
	int vid,type,swQid,dot1pRmk,dscpRmk;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if(!strncmp(cmdptr,"add",3))
	{
		cmdptr = strsep(&strptr," ");
		if(!strncmp(cmdptr,"ingress",3))
			type = RTL_FBHWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN;
		else if(!strncmp(cmdptr,"egress",2))
			type = RTL_FBHWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN;
		else
			goto errout;
		
		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		vid=simple_strtol(cmdptr, NULL, 0);

		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		swQid=simple_strtol(cmdptr, NULL, 0);

		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		dot1pRmk=simple_strtol(cmdptr, NULL, 0);

		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		dscpRmk=simple_strtol(cmdptr, NULL, 0);
		rtl_fbHwnat_API_OutputQoS_hwacc_add(type,vid,swQid,dot1pRmk,dscpRmk);
	}
	else if(!strncmp(cmdptr,"rem",3))
	{
		cmdptr = strsep(&strptr," ");
		if (cmdptr==NULL)
		{
			goto errout;
		}
		vid=simple_strtol(cmdptr, NULL, 0);
		rtl_fbHwnat_API_OutputQoS_del(vid);
	}
	else
	{
		goto errout;
	}

	return count;

errout:
	printk("Invalid args!\n\n");
	printk("Usage:\n");
	printk("echo rem [vid] > /proc/fbHwnat/fb_outputQos_decision: remove output QoS decision by egress VLAN\n");
	printk("echo add [ingress|egress] [vid] [qid] [1pRmk] [dscpRmk] > /proc/fbHwnat/fb_otputQos_decision: add output QoS decision by egress VLAN\n");
	return count;
}	


static int read_proc_open_outputQoS(struct inode *inode, struct file *file) {
	return(single_open(file, outputQoS_proc_read, NULL));
}

static ssize_t write_proc_outputQoS(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return outputQoS_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_outputQoS = {
	.open     = read_proc_open_outputQoS,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_outputQoS,
};

#endif

static int RTL_FBHWNAT_DEFAULT_ACTION;
#define RTL_FBHWNAT_DEFAULT_ACTION_TRAP		RTL865X_HWNAT_DEFAULT_ACTION_TRAP
#define RTL_FBHWNAT_DEFAULT_ACTION_FORWARD	RTL865X_HWNAT_DEFAULT_ACTION_FORWARD
#define RTL_FBHWNAT_DEFAULT_ACTION_DROP		RTL865X_HWNAT_DEFAULT_ACTION_DROP

static int rtl_fbHwnat_proc_default_action_read(struct seq_file *f, void *data)
{
	if(RTL_FBHWNAT_DEFAULT_ACTION == RTL_FBHWNAT_DEFAULT_ACTION_TRAP)
		printk("Flow based HWNAT default action: TRAP");
	else if(RTL_FBHWNAT_DEFAULT_ACTION == RTL_FBHWNAT_DEFAULT_ACTION_FORWARD)
		printk("Flow based HWNAT default action: FORWARD");
	else if(RTL_FBHWNAT_DEFAULT_ACTION == RTL_FBHWNAT_DEFAULT_ACTION_DROP)
		printk("Flow based HWNAT default action: DROP");
	return 0;
}

int fbHwnat_default_action_proc_write(struct file *file, const char *buffer, unsigned long count, void *data)
{
	char proc_buffer[count];
	char *strptr;
	char *cmdptr;

	/* write data to the buffer */
	memset(proc_buffer, 0, sizeof(proc_buffer));
	if ( copy_from_user(proc_buffer, buffer, count) ) {
		return -EFAULT;
	}

	proc_buffer[count] = '\0';

	strptr = proc_buffer;
	if (strlen(strptr) == 0) {
		goto errout;
	}

	cmdptr = strsep(&strptr," ");
	if(!strncmp(cmdptr,"trap",4))
	{
		RTL_FBHWNAT_DEFAULT_ACTION = RTL_FBHWNAT_DEFAULT_ACTION_TRAP;
	}
	else if(!strncmp(cmdptr,"normal",6))
	{
		RTL_FBHWNAT_DEFAULT_ACTION = RTL_FBHWNAT_DEFAULT_ACTION_FORWARD;
	}
	else if(!strncmp(cmdptr,"drop",4))
	{
		RTL_FBHWNAT_DEFAULT_ACTION = RTL_FBHWNAT_DEFAULT_ACTION_DROP;
	}
	else
	{
		goto errout;
	}
	rtl865x_hwnat_netif_force_action(RTL_FBHWNAT_DEFAULT_ACTION);

	return count;

errout:
	printk("Invalid args!\n\n");
	printk("Usage:\n");
	printk("echo <trap|forward|drop> > /proc/fbHwnat/default_action\n");
	return count;
}	

static int read_proc_open_fbHwant_default_action(struct inode *inode, struct file *file) {
	return(single_open(file, rtl_fbHwnat_proc_l2_hwacc_read, NULL));
}

static ssize_t write_proc_fbHwnat_default_action(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
	return fbHwnat_default_action_proc_write(file, userbuf, count, NULL);
}

static struct file_operations fops_fbHwnat_default_action = {
	.open     = read_proc_open_fbHwant_default_action,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
	.write	  = write_proc_fbHwnat_default_action,
};

int rtl_fbHwnat_API_hwacc_record(int type,void *param1, void *param2)
{
	if(type == RTL_FBHWNAT_RECORD_TYPE_MULTICAST)
		_rtl_fbHwnat_API_Multicast_hwacc_record((struct sk_buff *)param1,(struct net_device *)param2);
	return SUCCESS;
}
int rtl_fbHwnat_init (void)
{
	int i;
	DBG_HWACCAPI_PRK("Enter %s \n",__func__);

	/* Init GMAC list (initialize netif , vlan table at the same time ) */
	DBG_HWACCAPI_PRK(" ======= Initialize. netif ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_hwnat_netifList_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	// ACL
	DBG_HWACCAPI_PRK(" ======= Initialize HWNAT ACL ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_aclconvert_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	// VLAN
	DBG_HWACCAPI_PRK(" ======= Initialize HWNAT VLAN ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_hwnat_vlan_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	// Pvid
	if(rtl865x_hwnat_pvidarray_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	// Route 
	DBG_HWACCAPI_PRK(" ======= Initialize HWNAT Route ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_initFBRouteTable()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}	

	// Lan IP 
	DBG_HWACCAPI_PRK(" ======= Initialize HWNAT LAN IP ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_hwnat_lanip_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}

	// IPv6  
#if 0
	DBG_HWACCAPI_PRK(" ======= Initialize HWNAT v6 IP ======= @ %s %d\n",__func__,__LINE__);
	if(rtl865x_hwnat_v6ip_init()!=SUCCESS)
	{	
		DBG_HWACCAPI_PRK("(%s %d)return FAILED\n",__func__,__LINE__);
		return FAILED;
	}
#endif

	if(rtl_fbHwnat_proc_dir==NULL)
		rtl_fbHwnat_proc_dir = proc_mkdir("fbHwnat", NULL);

	// Init List
	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST)
	INIT_LIST_HEAD(&rtl_fbHwnat_API_L2Unicast_list);
	proc_create_data("l2", 0644, rtl_fbHwnat_proc_dir, &fops_fbHwnat_l2, NULL);
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST)
	INIT_LIST_HEAD(&rtl_fbHwnat_API_L34Unicast_list);	
	proc_create_data("l34", 0644, rtl_fbHwnat_proc_dir, &fops_fbHwnat_l34, NULL);
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST)
	INIT_LIST_HEAD(&rtl_fbHwnat_API_Multicast_list);
	proc_create_data("ipmc", 0644, rtl_fbHwnat_proc_dir, &fops_fbHwnat_v4Mc, NULL);
	#endif

	#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS)
	proc_create_data("fb_outputQos_decision", 0644, rtl_fbHwnat_proc_dir, &fops_outputQoS, NULL);
	#endif

	proc_create_data("default_action", 0644, rtl_fbHwnat_proc_dir, &fops_fbHwnat_default_action, NULL);

	rtl865x_hwnat_init();

	return 0;
}

