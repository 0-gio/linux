#include <linux/module.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/inetdevice.h>
#include <linux/netdevice.h>
#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/igmp.h>
#include <asm/uaccess.h> 
#include <net/rtl/rtl_alias.h>
#include <net/rtl/rtl_nic.h>
#include <net/rtl/rtl865x_igmpsnooping_glue.h>
#include <net/rtl/rtl865x_igmpsnooping.h>
#include "br_private.h"
#include "../../drivers/net/rtl819x/RTL867x_hwnat_API/rtl_fbHwnat_api.h"
#include "../../drivers/net/rtl819x/l2Driver/rtl865x_fdb.h"

#define MCAST_QUERY_INTERVAL 30
#define MULTICAST_MAC(mac) 	   ((mac[0]==0x01)&&(mac[1]==0x00)&&(mac[2]==0x5e))
#define IGMP_EXPIRE_TIME (260*HZ)
#define DEBUG_PRINT(fmt, args...) printk(fmt, ## args)
//#define DEBUG_PRINT(fmt, args...)

#define IPV6_MCAST_TO_UNICAST
#define IPV6_MULTICAST_MAC(mac) ((mac[0]==0x33)&&(mac[1]==0x33) && mac[2]!=0xff)

extern int rtl865x_addv6MulticastEntry(struct in6_addr *gip, struct in6_addr *sip, uint16 svid, uint16 sport,uint32 fwdPortMask);
extern void rtl_setMulticastGroupSrcInfo(uint32 moduleIndex, uint32 ipVersion, uint32 *groupAddress, uint32 *sip);
 
int igmpsnoopenabled=0;	// Should be 0(default), set 1 when igmpproxy up!
static int igmpQueryConfig = 0;	
static int IGMPQueryVersion = 3;   //Default is using IGMP V3 to Query.
struct list_head igmpBridgeDeviceListHead;
static int IGMPProxyOpened;
static struct proc_dir_entry *procigmp, *procMCastFastFwd, *procIgmpQuery, *igmp_entry, *procIgmpProxy;
static int ipMulticastFastFwd=0;
static int needCheckMfc=0;
static unsigned char igmpQueryBuf[64]={	0 } ;
static unsigned char igmpQueryBufV3[64]={	0x01,0x00,0x5e,0x00,0x00,0x01,		/*destination mac*/
									0x00,0x00,0x00,0x00,0x00,0x00,		/*offset:6*/
									0x08,0x00,						/*offset:12*/
									0x46,0x00,0x00,0x24,				/*offset:14*/
									0x00,0x00,0x40,0x00,				/*offset:18*/
									0x01,0x02,0x00,0x00,				/*offset:22*/
									0x00,0x00,0x00,0x00,				/*offset:26,source ip*/
									0xe0,0x00,0x00,0x01,				/*offset:30,destination ip*/
									0x94,0x04,0x00,0x00,				/*offset:34,router alert option*/
									0x11,0x01,0x00,0x00,				/*offset:38*/
									0x00,0x00,0x00,0x00,				/*offset:42,queried multicast ip address*/
									0x0a,0x3c,0x00,0x00,				/*offset:46*/
									0x00,0x00,0x00,0x00,				/*offset:50*/
									0x00,0x00,0x00,0x00,				/*offset:54*/
									0x00,0x00,0x00,0x00,				/*offset:58*/
									0x00,0x00							/*offset:62*/
									
								};			


/*igmpv2 general query*/
static unsigned char igmpQueryBufV2[64]={	0x01,0x00,0x5e,0x00,0x00,0x01,		/*destination mac*/
									0x00,0x00,0x00,0x00,0x00,0x00,		/*offset:6*/
									0x08,0x00,						/*offset:12*/
									0x45,0x00,0x00,0x1c,				/*offset:14*/
									0x00,0x00,0x40,0x00,				/*offset:18*/
									0x01,0x02,0x00,0x00,				/*offset:22*/
									0x00,0x00,0x00,0x00,				/*offset:26*/
									0xe0,0x00,0x00,0x01,				/*offset:30*/
									0x11,0x01,0x0c,0xfa,				/*offset:34*/
									0x00,0x00,0x00,0x00,				/*offset:38*/
									0x00,0x00,0x00,0x00,				/*offset:42*/
									0x00,0x00,0x00,0x00,				/*offset:46*/
									0x00,0x00,0x00,0x00,				/*offset:50*/
									0x00,0x00,0x00,0x00,				/*offset:54*/
									0x00,0x00,0x00,0x00,				/*offset:58*/
									0x00,0x00							/*offset:62*/
									
								};	

static int bitmask_to_id(unsigned char val)
{
	int i;
	for (i=0; i<8; i++) {
		if (val & (1 <<i))
			break;
	}

	if(i>=8)
	{
		i=7;
	}
	return (i);
}

#ifdef CONFIG_RTL_MLD_SNOOPING
#include <linux/ipv6.h>

#define IPV6_ROUTER_ALTER_OPTION 0x05020000
#define  HOP_BY_HOP_OPTIONS_HEADER 0
#define ROUTING_HEADER 43
#define  FRAGMENT_HEADER 44
#define DESTINATION_OPTION_HEADER 60
#define PIM_PROTOCOL 103
#define MOSPF_PROTOCOL 89
#define TCP_PROTOCOL 6
#define UDP_PROTOCOL 17
#define NO_NEXT_HEADER 59
#define ICMP_PROTOCOL 58
#define MLD_QUERY 130
#define MLDV1_REPORT 131
#define MLDV1_DONE 132
#define MLDV2_REPORT 143
#define IS_IPV6_PIM_ADDR(ipv6addr) ((ipv6addr[0] == 0xFF020000)&&(ipv6addr[1] == 0x00000000)&&(ipv6addr[2] == 0x00000000)&&(ipv6addr[3] ==0x0000000D)) 
#define IS_IPV6_MOSPF_ADDR1(ipv6addr) ((ipv6addr[0] == 0xFF020000)&&(ipv6addr[1] == 0x00000000)&&(ipv6addr[2] == 0x00000000)&&(ipv6addr[3] ==0x00000005)) 		
#define IS_IPV6_MOSPF_ADDR2(ipv6addr) ((ipv6addr[0] == 0xFF020000)&&(ipv6addr[1] == 0x00000000)&&(ipv6addr[2] == 0x00000000)&&(ipv6addr[3] ==0x00000006)) 

int mldSnoopEnabled;
static int mldQueryEnabled=0;
static int MldProxyOpened = 0;
static struct proc_dir_entry *mldSnoopingProc;
static struct proc_dir_entry *procMldQuery;
static struct proc_dir_entry *procMldProxy;

static unsigned char mldQueryBuf[86]={	0x33,0x33,0x00,0x00,0x00,0x01,		/*destination mac*/
									0x00,0x00,0x00,0x00,0x00,0x00,		/*source mac*/	/*offset:6*/
									0x86,0xdd,						/*ether type*/	/*offset:12*/
									0x60,0x00,0x00,0x00,				/*version(1 byte)-traffic cliass(1 byte)- flow label(2 bytes)*/	/*offset:14*/
									0x00,0x20,0x00,0x01,				/*payload length(2 bytes)-next header(1 byte)-hop limit(value:1 1byte)*//*offset:18*/
									0xfe,0x80,0x00,0x00,				/*source address*/	/*offset:22*/
									0x00,0x00,0x00,0x00,				/*be zero*/	/*offset:26*/
									0x00,0x00,0x00,					/*upper 3 bytes mac address |0x02*/ /*offset:30*/
									0xff,0xfe,						/*fixed*/
									0x00,0x00,0x00,					/*lowert 3 bytes mac address*/	 /*offset:35*/
									0xff,0x02,0x00,0x00,				/*destination address is fixed as FF02::1*/	/*offset:38*/
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0x01,			
									0x3a,0x00,						/*icmp type(1 byte)-length(1 byte)*/	 /*offset:54*/
									0x05,0x02,0x00,0x00,				/*router alert option*/
									0x01,0x00,						/*padN*/
									0x82,0x00,						/*type(query:0x82)-code(0)*/	/*offset:62*/
									0x00,0x00,						/*checksum*/	/*offset:64*/
									0x00,0x0a,						/*maximum reponse code*/
									0x00,0x00,						/*reserved*/
									0x00,0x00,0x00,0x00,				/*multicast address,fixed as 0*/
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0x00
								};			

static unsigned char ipv6PseudoHdrBuf[40]=	{	
									0xfe,0x80,0x00,0x00,				/*source address*/
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0xff,			
									0xfe,0x00,0x00,0x00,			 	
									0xff,0x02,0x00,0x00,				/*destination address*/
									0x00,0x00,0x00,0x00,		
									0x00,0x00,0x00,0x00,			
									0x00,0x00,0x00,0x01,				
									0x00,0x00,0x00,0x18,				/*upper layer packet length*/
									0x00,0x00,0x00,0x3a					/*zero padding(3 bytes)-next header(1 byte)*/
									};		

#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
unsigned int br_PortMask_to_switchPHYPortMask(int moduleIndex,unsigned int br_PortMask)
{
	struct net_bridge_port *p, *n;
	struct net_bridge *br;
	uint32 portMask=0;	

	if(list_empty(&igmpBridgeDeviceListHead))
		return 0;
	
	list_for_each_entry(br,&igmpBridgeDeviceListHead,igmpBRList)
	{
		if(moduleIndex!=br->igmpSnoopingModuleId)
			continue;
		
		list_for_each_entry_safe(p, n, &br->port_list, list) 
	{	
		if( (1<<p->port_no) & br_PortMask)
		{
			/* depends on the corresponding NIC driver */
			#ifdef CONFIG_RTL_8676HWNAT			
			portMask |= re865x_get_phyportmask_by_name(p->dev->name);			
			#endif
		}
	}
	}
	
	return portMask;
}

static int rtl865x_ipMulticastHardwareAccelerate(struct net_bridge *br, unsigned int brFwdPortMask,
												unsigned int srcPort,unsigned int srcVlanId, 
												unsigned int srcIpAddr, unsigned int destIpAddr)
{

	if(strncmp(br->dev->name,RTL_PS_BR0_DEV_NAME,2)!=0)
	{
		return -1;
	}
	
	if(brFwdPortMask & br->swFwdPortMask)
	{
		return -1;
	}


	rtl865x_addMulticastEntry(destIpAddr, srcIpAddr, (unsigned short)srcVlanId, (unsigned short)srcPort, 
						br_PortMask_to_switchPHYPortMask(br->igmpSnoopingModuleId,brFwdPortMask)& (~(1<<srcPort)));
	
	return 0;
}

#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
static int rtl865x_ipv6MulticastHardwareAccelerate(struct net_bridge *br, unsigned int brFwdPortMask, unsigned int srcPort,unsigned int srcVlanId, struct in6_addr *srcIpAddr, struct in6_addr *destIpAddr)
{

	if(strncmp(br->dev->name,RTL_PS_BR0_DEV_NAME,2)!=0)
	{
		return -1;
	}
	if(brFwdPortMask & br->swFwdPortMask)
	{
		return -1;
	}


	rtl865x_addv6MulticastEntry(destIpAddr,srcIpAddr,0,srcPort,brFwdPortMask);
	
	return 0;
}
#endif
#endif									
									
static int re865x_getIpv6TransportProtocol(struct ipv6hdr* ipv6h)
{
	unsigned char *ptr=NULL;
	unsigned char *startPtr=NULL;
	unsigned char *lastPtr=NULL;
	unsigned char nextHeader=0;
	unsigned short extensionHdrLen=0;
	unsigned char  optionDataLen=0;
	unsigned char  optionType=0;
	unsigned int ipv6RAO=0;
	if(ipv6h==NULL)
	{
		return -1;
	}
	if(ipv6h->version!=6)
	{
		return -1;
	}
	startPtr= (unsigned char *)ipv6h;
	lastPtr=startPtr+sizeof(struct ipv6hdr)+(ipv6h->payload_len);
	nextHeader= ipv6h ->nexthdr;
	ptr=startPtr+sizeof(struct ipv6hdr);
	while(ptr<lastPtr)
	{
		switch(nextHeader) 
		{
			case HOP_BY_HOP_OPTIONS_HEADER:
				nextHeader=ptr[0];
				extensionHdrLen=((uint16)(ptr[1])+1)*8;
				ptr=ptr+2;
				while(ptr<(startPtr+extensionHdrLen+sizeof(struct ipv6hdr)))
				{
					optionType=ptr[0];
					if(optionType==0)
					{
						ptr=ptr+1;
						continue;
					}
					if(optionType==1)
					{
						optionDataLen=ptr[1];
						ptr=ptr+optionDataLen+2;
						continue;
					}
					if(ntohl(*(uint32 *)(ptr))==IPV6_ROUTER_ALTER_OPTION)
					{
						ipv6RAO=IPV6_ROUTER_ALTER_OPTION;
						ptr=ptr+4;	
						continue;
					}
					if((optionType!=0) && (optionType!=1))
					{
						optionDataLen=ptr[1];
						ptr=ptr+optionDataLen+2;
						continue;
					}
				}
				break;
			case ROUTING_HEADER:
				nextHeader=ptr[0];
				extensionHdrLen=((uint16)(ptr[1])+1)*8;			
                            ptr=ptr+extensionHdrLen;
				break;
			case FRAGMENT_HEADER:
				nextHeader=ptr[0];
				ptr=ptr+8;
				break;
			case DESTINATION_OPTION_HEADER:
				nextHeader=ptr[0];
				extensionHdrLen=((uint16)(ptr[1])+1)*8;
				ptr=ptr+extensionHdrLen;
				break;
			case ICMP_PROTOCOL:
				nextHeader=NO_NEXT_HEADER;
				if((ptr[0]==MLD_QUERY) ||(ptr[0]==MLDV1_REPORT) ||(ptr[0]==MLDV1_DONE) ||(ptr[0]==MLDV2_REPORT))
				{
					return ICMP_PROTOCOL;
				}
				break;
			case PIM_PROTOCOL:
				nextHeader=NO_NEXT_HEADER;
				if(IS_IPV6_PIM_ADDR(ipv6h->daddr.s6_addr32))
				{
					return PIM_PROTOCOL;
				}
				break;
			case MOSPF_PROTOCOL:
				nextHeader=NO_NEXT_HEADER;
				if(IS_IPV6_MOSPF_ADDR1(ipv6h->daddr.s6_addr32) || IS_IPV6_MOSPF_ADDR2(ipv6h->daddr.s6_addr32))
				{
					return MOSPF_PROTOCOL;
				}
				break;
			case TCP_PROTOCOL:
				nextHeader=NO_NEXT_HEADER;
				return TCP_PROTOCOL;
				break;
			case UDP_PROTOCOL:
				nextHeader=NO_NEXT_HEADER;
				return UDP_PROTOCOL;
				break;	
			default:		
				return -1;
				break;
		}
	}
	return -1;
}									

/*Convert  MultiCatst IPV6_Addr to MAC_Addr*/
static void CIPV6toMac
	(unsigned char* icmpv6_McastAddr, unsigned char *gmac )
{
	/*ICMPv6 valid addr 2^32 -1*/
	gmac[0] = 0x33;
	gmac[1] = 0x33;
	gmac[2] = icmpv6_McastAddr[12];
	gmac[3] = icmpv6_McastAddr[13];
	gmac[4] = icmpv6_McastAddr[14];
	gmac[5] = icmpv6_McastAddr[15];			
}



static int ICMPv6_check(struct sk_buff *skb , unsigned char *gmac)
{
	
	struct ipv6hdr *ipv6h;
	char* protoType;	
	
	/* check IPv6 header information */
	//ipv6h = skb->nh.ipv6h;
	ipv6h = (struct ipv6hdr *)skb_network_header(skb);
	if(ipv6h->version != 6){	
		//printk("ipv6h->version != 6\n");
		return -1;
	}


	/*Next header: IPv6 hop-by-hop option (0x00)*/
	if(ipv6h->nexthdr == 0)	{
		protoType = (unsigned char*)( (unsigned char*)ipv6h + sizeof(struct ipv6hdr) );	
	}else{
		//printk("ipv6h->nexthdr != 0\n");
		return -1;
	}

	if(protoType[0] == 0x3a){
		
		//printk("recv icmpv6 packet\n");
		struct icmp6hdr* icmpv6h = (struct icmp6hdr*)(protoType + 8);
		unsigned char* icmpv6_McastAddr ;
	
		if(icmpv6h->icmp6_type == 0x83){
			
			icmpv6_McastAddr = (unsigned char*)((unsigned char*)icmpv6h + 8);
			#ifdef	DBG_ICMPv6					
			printk("Type: 0x%x (Multicast listener report) \n",icmpv6h->icmp6_type);
			#endif

		}else if(icmpv6h->icmp6_type == 0x8f){		
		
			icmpv6_McastAddr = (unsigned char*)((unsigned char*)icmpv6h + 8 + 4);
			#ifdef	DBG_ICMPv6					
			printk("Type: 0x%x (Multicast listener report v2) \n",icmpv6h->icmp6_type);
			#endif			
		}else if(icmpv6h->icmp6_type == 0x84){
		
			icmpv6_McastAddr = (unsigned char*)((unsigned char*)icmpv6h + 8 );			
			#ifdef	DBG_ICMPv6					
			printk("Type: 0x%x (Multicast listener done ) \n",icmpv6h->icmp6_type);
			#endif			
		}
		else{
			#ifdef	DBG_ICMPv6
			printk("Type: 0x%x (unknow type)\n",icmpv6h->icmp6_type);
			#endif			
			return -1;
		}				

		#ifdef	DBG_ICMPv6			
		printk("MCAST_IPV6Addr:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x:%02x%02x \n",
			icmpv6_McastAddr[0],icmpv6_McastAddr[1],icmpv6_McastAddr[2],icmpv6_McastAddr[3],
			icmpv6_McastAddr[4],icmpv6_McastAddr[5],icmpv6_McastAddr[6],icmpv6_McastAddr[7],
			icmpv6_McastAddr[8],icmpv6_McastAddr[9],icmpv6_McastAddr[10],icmpv6_McastAddr[11],
			icmpv6_McastAddr[12],icmpv6_McastAddr[13],icmpv6_McastAddr[14],icmpv6_McastAddr[15]);
		#endif

		CIPV6toMac(icmpv6_McastAddr, gmac);
		
		#ifdef	DBG_ICMPv6					
		printk("group_mac [%02x:%02x:%02x:%02x:%02x:%02x] \n",
			gmac[0],gmac[1],gmac[2],
			gmac[3],gmac[4],gmac[5]);
		#endif
			


		if(icmpv6h->icmp6_type == 0x83){

			return 1;//icmpv6 listener report (add)
		}
		else if(icmpv6h->icmp6_type == 0x8f){
			return 1;//icmpv6 listener report v2 (add) 
		}
		else if(icmpv6h->icmp6_type == 0x84){
			return 2;//icmpv6 Multicast listener done (del)
		}
	}		
	else{
		//printk("protoType[0] != 0x3a\n");		
		return -1;//not icmpv6 type
	}
		
	return -1;
}
									
static unsigned short br_ipv6Checksum(unsigned char *pktBuf, unsigned int pktLen, unsigned char  *ipv6PseudoHdrBuf)
{
	unsigned int  checksum=0;
	unsigned int count=pktLen;
	unsigned short   *ptr;

	/*compute ipv6 pseudo-header checksum*/
	ptr= (unsigned short  *) (ipv6PseudoHdrBuf);	
	for(count=0; count<20; count++) /*the pseudo header is 40 bytes long*/
	{
		  checksum+= ntohs(*ptr);
		  ptr++;
	}
	
	/*compute the checksum of mld buffer*/
	 count=pktLen;
	 ptr=(unsigned short  *) (pktBuf);	
	 while(count>1)
	 {
		  checksum+= ntohs(*ptr);
		  ptr++;
		  count -= 2;
	 }
	 
	if(count>0)
	{
		checksum+= *(pktBuf+pktLen-1)<<8; /*the last odd byte is treated as bit 15~8 of unsigned short*/
	}

	/* Roll over carry bits */
	checksum = (checksum >> 16) + (checksum & 0xffff);
	checksum += (checksum >> 16);

	/* Return checksum */
	return ((uint16) ~ checksum);
	
}
									
static unsigned char* br_generateMldQuery(struct net_bridge * br)
{
	struct net_device* brDev = NULL;
	unsigned short checkSum=0;
	if(br==NULL)
	{
		return NULL;
	}
	
	brDev = br->dev;
	
	memcpy(&mldQueryBuf[6],brDev->dev_addr,6);			/*set source mac address*/
	
	memcpy(&mldQueryBuf[30],brDev->dev_addr,3);		/*set  mld query packet source ip address*/
	mldQueryBuf[30]=mldQueryBuf[30]|0x02;		
	memcpy(&mldQueryBuf[35],&brDev->dev_addr[3],3);		

	
	memcpy(ipv6PseudoHdrBuf,&mldQueryBuf[22],16);			/*set pseudo-header source ip*/

	mldQueryBuf[64]=0;/*reset checksum*/
	mldQueryBuf[65]=0;
	checkSum=br_ipv6Checksum(&mldQueryBuf[62],24,ipv6PseudoHdrBuf);
	
	mldQueryBuf[64]=(checkSum&0xff00)>>8;
	mldQueryBuf[65]=(checkSum&0x00ff);
	return mldQueryBuf;
	
	
}

static void br_mldQueryTimerExpired(unsigned long arg)
{
	struct net_bridge *br = (struct net_bridge*) arg;
	struct sk_buff *skb;
	struct sk_buff *skb2;
	struct net_bridge_port *p, *n;
	struct net_bridge_port *prev;
	unsigned int fwdCnt=0;
	unsigned char *mldBuf=NULL;

    if(MldProxyOpened)
		return;
	if(mldQueryEnabled==0)
	{
		return;
	}
	
	skb=dev_alloc_skb(1024);
	if(skb==NULL)
	{
		return;
	}

	memset(skb->data,0,86);	
	mldBuf=br_generateMldQuery(br);
	if(mldBuf==NULL)
	{
		kfree_skb(skb);	
		return;
	}
	
	memcpy(skb->data,mldBuf,86);
	skb->len = 0;
	skb_put(skb, 86);
 
	prev = NULL;
	fwdCnt=0;
	list_for_each_entry_safe(p, n, &br->port_list, list) 
	{ 
		if ((p->state == BR_STATE_FORWARDING) && (strncmp(p->dev->name, "peth",4)!=0) && (strncmp(p->dev->name, "pwlan",5)!=0)) 
		{
			if (prev != NULL) 
			{                                                                                       
				if ((skb2 = skb_clone(skb, GFP_ATOMIC)) == NULL) 
				{
					br->dev->stats.tx_dropped++;
					kfree_skb(skb);
					return;
				} 
				skb2->dev=prev->dev;
				#if defined(CONFIG_COMPAT_NET_DEV_OPS)
				prev->dev->hard_start_xmit(skb2, prev->dev);
				#else
				prev->dev->netdev_ops->ndo_start_xmit(skb2,prev->dev);
				#endif                  
				fwdCnt++;
			}
				                                                                               
			prev = p;
		}
	}

	if (prev != NULL) 
	{
		skb->dev=prev->dev;
	       #if defined(CONFIG_COMPAT_NET_DEV_OPS)
		prev->dev->hard_start_xmit(skb, prev->dev);
		#else
		prev->dev->netdev_ops->ndo_start_xmit(skb,prev->dev);
		#endif                            
		fwdCnt++;
	}

	if(fwdCnt==0)
	{
		/*to avoid memory leak*/
		kfree_skb(skb);
	}
	
	return;
}

static int br_mldSnoopingReadProc(struct seq_file *seq, void *v)
{	
	seq_printf(seq, "%s\n", (mldSnoopEnabled==TRUE)?"enable":"disable");
	return 0;
}

static int rtl_mldSnooping_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_mldSnoopingReadProc, NULL);
}

static ssize_t br_mldSnoopingWriteProc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *data)
{
	char tmpBuf[32];
	uint32 uintVal;
	if (buffer && !copy_from_user(tmpBuf, buffer, count))
	{
		tmpBuf[count-1]=0;
		uintVal=simple_strtol((const char *)tmpBuf, NULL, 0);
		printk("%s-%d::uintVal:%d, tmpBuf:%s\n",__func__,__LINE__,uintVal,tmpBuf);
		if(uintVal!=0)
		{
			if(mldSnoopEnabled==FALSE)
			{
			
				#ifndef CONFIG_RTL_HW_NAPT
				rtl8676_removeAclForMldSnooping();
				rtl8676_addAclForMldSnooping();
				#endif			
				mldSnoopEnabled=TRUE;
			}
		}
		else
		{
			if(mldSnoopEnabled==TRUE)
			{
				#ifndef CONFIG_RTL_HW_NAPT
				rtl8676_removeAclForMldSnooping();
				#endif			
				mldSnoopEnabled=FALSE;
				rtl_flushAllIgmpRecord();	// Mason Yu.
			}
		}
		printk("%s-%d:: count:%d\n",__func__,__LINE__,count);
		return count;
	}
	return -EFAULT;
}

static const struct file_operations rtl_mldSnooping_fops = {
	.open     = rtl_mldSnooping_seq_open,
	.write    = br_mldSnoopingWriteProc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};


static int br_mldQueryRead_proc(struct seq_file *seq, void *v)
{		
	seq_printf(seq, "%d\n", mldQueryEnabled);
	return 0;
}

static int rtl_mldQuery_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_mldQueryRead_proc, NULL);
}

static ssize_t br_mldQueryWrite_proc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *data)
{
      unsigned char tmp; 
      if (count < 2) 
	    return -EFAULT;
      
	if (buffer && !copy_from_user(&tmp, buffer, 1)) {
		mldQueryEnabled = tmp - '0';
		if(mldQueryEnabled)
		{
			mldQueryEnabled=1;
		}
		else
		{
			mldQueryEnabled=0;
		}
	    return count;
      }
      return -EFAULT;
}

static const struct file_operations rtl_mldQuery_fops = {
	.open     = rtl_mldQuery_seq_open,
	.write    = br_mldQueryWrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};


static int br_mldProxyRead_proc(struct seq_file *seq, void *v)
{		
	seq_printf(seq, "%d\n", MldProxyOpened);
	return 0;
}

static int rtl_mldProxy_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_mldProxyRead_proc, NULL);
}

static ssize_t br_mldProxyWrite_proc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *data)			  
{
	#ifdef	Mld_Proxy_DBG
	printk("\nbr_mldProxyWrite_proc\n");	
	printk("count=%d\n",count);
	printk("buffer=%s\n",buffer);	  	  
	#endif	
    unsigned char chartmp; 
    if (count > 1) {	//call from shell
      	if (buffer && !copy_from_user(&chartmp, buffer, 1)) {
	    	MldProxyOpened = chartmp - '0';
			#ifdef	Mld_Proxy_DBG			
			printk("MldProxyOpened=%d\n",MldProxyOpened);
			#endif
	    }
	}else if(count==1){//call from demon(demon direct call br's ioctl)
			if(buffer){
				get_user(chartmp,buffer);	
		    	MldProxyOpened = chartmp - '0';
			}else
				return -EFAULT;
			#ifdef	Mld_Proxy_DBG			
			printk("MldProxyOpened=%d\n",MldProxyOpened);
			#endif			
	}else{
		#ifdef	Mld_Proxy_DBG			
		printk("br_mldProxyWrite_proc fail\n");
		#endif			
		return -EFAULT;
	}
	return count;
}

static const struct file_operations rtl_mldProxy_fops = {
	.open     = rtl_mldProxy_seq_open,
	.write    = br_mldProxyWrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};

int __init rtl_mldsnoop_init(void) {
	mldSnoopingProc = proc_create_data("br_mldsnoop", 0600, NULL, &rtl_mldSnooping_fops, NULL);
	procMldQuery = proc_create_data("br_mldquery", 0600, NULL, &rtl_mldQuery_fops, NULL);
	procMldProxy = proc_create_data("br_mldproxy", 0600, NULL, &rtl_mldProxy_fops, NULL);
	mldSnoopEnabled=FALSE;
	INIT_LIST_HEAD(&igmpBridgeDeviceListHead);
	printk("%s-%d:: mldSnoopEnabled:%d\n",__func__,__LINE__,mldSnoopEnabled);
	return 0;
}

#endif /* CONFIG_RTL_MLD_SNOOPING */
								
struct net_bridge *find_br_by_name(char *name)
{
	struct net_bridge *br;
	struct net_device *dev =NULL;;

	dev = __dev_get_by_name(&init_net, name);
	if (dev == NULL) 
	{
		return NULL;

	}	
	else if (!(dev->priv_flags & IFF_EBRIDGE)) {
		
		return NULL;
	}
	else 
	{
		br = netdev_priv(dev);
	}
	return br;
}

void br_signal_igmpProxy(void)
{

	struct task_struct *task;
	struct net_bridge *br;

	br = find_br_by_name(RTL_PS_BR0_DEV_NAME);
	if(br==NULL)
	{
		return;
	}

	if(br->igmpProxy_pid==0)
	{
		return;
	}
	
	rcu_read_lock();
//	task = find_task_by_pid(br->igmpProxy_pid);
	task = find_task_by_vpid(br->igmpProxy_pid);	
	if(task)
	{
		send_sig(SIGUSR2,task,0);
	}
	else {
	    //printk("Path selection daemon pid: %d does not exist\n", br->mesh_pathsel_pid);
	}
	rcu_read_unlock();
}

static unsigned short  br_ipv4Checksum(unsigned char *pktBuf, unsigned int pktLen)
{
	/*note: the first bytes of  packetBuf should be two bytes aligned*/
	unsigned int  checksum=0;
	unsigned int  count=pktLen;
	unsigned short   *ptr= (unsigned short *)pktBuf;	
	
	 while(count>1)
	 {
		  checksum+= ntohs(*ptr);
		  ptr++;
		  count -= 2;
	 }
	 
	if(count>0)
	{
		checksum+= *(pktBuf+pktLen-1)<<8; /*the last odd byte is treated as bit 15~8 of unsigned short*/
	}

	/* Roll over carry bits */
	checksum = (checksum >> 16) + (checksum & 0xffff);
	checksum += (checksum >> 16);

	/* Return checksum */
	return ((unsigned short) ~ checksum);

}

static unsigned char* br_generateIgmpQuery(struct net_bridge * br)
{
	struct net_device* brDev = NULL;
	unsigned short checkSum=0;
	struct in_device *in_dev;	
	struct net_device *landev;
	struct in_ifaddr *ifap = NULL;
	
      
	if(br==NULL)
	{
		return NULL;
	}
	
	brDev = br->dev;
	
	if(IGMPQueryVersion == 3)
		memcpy(igmpQueryBuf,igmpQueryBufV3,64);		
	else
		memcpy(igmpQueryBuf,igmpQueryBufV2,64);		
	
	memcpy(&igmpQueryBuf[6],brDev->dev_addr,6);			/*set source mac address*/
	
	/*set source ip address*/
	/*we use br0's ip, because other brdige may have no ip address.*/
	if ((landev = __dev_get_by_name(&init_net, RTL_PS_BR0_DEV_NAME)) != NULL){
		in_dev=landev->ip_ptr;
		if (in_dev != NULL) {
			for (ifap=in_dev->ifa_list; ifap != NULL; ifap=ifap->ifa_next) {
				if (strcmp(RTL_PS_BR0_DEV_NAME, ifap->ifa_label) == 0){
					memcpy(&igmpQueryBuf[26],&ifap->ifa_address,4);
				}
			}
			
		}
	}
	else
	{
		return NULL;
	}
	
	igmpQueryBuf[24]=0;
	igmpQueryBuf[25]=0;
	if(IGMPQueryVersion == 3)
	checkSum=br_ipv4Checksum(&igmpQueryBuf[14],24);
	else
	checkSum=br_ipv4Checksum(&igmpQueryBuf[14],20);

	igmpQueryBuf[24]=(checkSum&0xff00)>>8;
	igmpQueryBuf[25]=(checkSum&0x00ff);

	if(IGMPQueryVersion == 3)
	{
	igmpQueryBuf[40]=0;
	igmpQueryBuf[41]=0;
	checkSum=br_ipv4Checksum(&igmpQueryBuf[38],12);
	igmpQueryBuf[40]=(checkSum&0xff00)>>8;
	igmpQueryBuf[41]=(checkSum&0x00ff);
	}
	else
	{
	igmpQueryBuf[36]=0;
	igmpQueryBuf[37]=0;
	checkSum=br_ipv4Checksum(&igmpQueryBuf[34],8);
	igmpQueryBuf[36]=(checkSum&0xff00)>>8;
	igmpQueryBuf[37]=(checkSum&0x00ff);
	}
	
	return igmpQueryBuf;
	
	
}

static void br_igmpQueryTimerExpired(unsigned long arg)
{
	struct net_bridge *br = (struct net_bridge*) arg;
	unsigned char *igmpBuf=NULL;
	struct sk_buff *skb;
	struct sk_buff *skb2;
	struct net_bridge_port *p, *n;
	struct net_bridge_port *prev;
	unsigned int fwdCnt=0;

	if(IGMPProxyOpened)
	{
		return ;
	}
	
	if(igmpQueryConfig==0)
	{
		return;
	}

	
	
	skb=dev_alloc_skb(1024);
	if(skb==NULL)
	{
		return;
	}

	memset(skb->data,0,64);
	igmpBuf=br_generateIgmpQuery(br);
	if(igmpBuf==NULL)
	{
		kfree_skb(skb);	
		return;
	}

	memcpy(skb->data,igmpBuf,64);

	skb->len = 0;
	if(IGMPQueryVersion == 3)
	skb_put(skb, 50);
	else
	skb_put(skb, 42);
	skb->dev=br->dev;
	
	prev = NULL;
	fwdCnt=0;
	list_for_each_entry_safe(p, n, &br->port_list, list) 
	{ 
		if ((p->state == BR_STATE_FORWARDING) && (strncmp(p->dev->name, "peth",4)!=0) && (strncmp(p->dev->name, "pwlan",5)!=0)) 
		{
			if (prev != NULL) 
			{
				if ((skb2 = skb_clone(skb, GFP_ATOMIC)) == NULL) 
				{
					br->dev->stats.tx_dropped++;
					kfree_skb(skb);
					return;
				} 
				skb2->dev=prev->dev;
				#if defined(CONFIG_COMPAT_NET_DEV_OPS)
				prev->dev->hard_start_xmit(skb2, prev->dev);
				#else
				prev->dev->netdev_ops->ndo_start_xmit(skb2,prev->dev);
				#endif                  
				fwdCnt++;
			}
				                                                                               
			prev = p;
		}
	}

	if (prev != NULL) 
	{
		skb->dev=prev->dev;
	       #if defined(CONFIG_COMPAT_NET_DEV_OPS)
		prev->dev->hard_start_xmit(skb, prev->dev);
		#else
		prev->dev->netdev_ops->ndo_start_xmit(skb,prev->dev);
		#endif                            
		fwdCnt++;
	}

	if(fwdCnt==0)
	{
		/*to avoid memory leak*/
		kfree_skb(skb);
	}
	return;
}

static void br_mCastQueryTimerExpired(unsigned long arg)
{
	struct net_bridge *br = (struct net_bridge*) arg;
	
	mod_timer(&br->mCastQuerytimer, jiffies+MCAST_QUERY_INTERVAL*HZ);
	
	/*issue both igmpQuery and mldQuery when timer expired*/
	br_igmpQueryTimerExpired(arg);
	#if defined (CONFIG_RTL_MLD_SNOOPING)
	br_mldQueryTimerExpired(arg);
	#endif
	
}

void rtl_igmpsnoop_br_add_hook(const struct net_device *dev) {
	struct net_bridge *br;	
	
	rtl_multicastDeviceInfo_t devInfo;
	memset(&devInfo, 0, sizeof(rtl_multicastDeviceInfo_t ));
	strcpy(devInfo.devName, dev->name);
	br = netdev_priv(dev);
	if(br != NULL)
	{
		int ret;
		
		br->igmpProxy_pid = 0;
		br->igmpSnoopingModuleId = 0xFFFFFFFF;
		br->swFwdPortMask = 0xFFFFFFFF;
		
		ret=rtl_registerIgmpSnoopingModule(&(br->igmpSnoopingModuleId));
		#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
		if(ret==0)
		{
			rtl_setIgmpSnoopingModuleDevInfo(br->igmpSnoopingModuleId,&devInfo);
		}
		#endif
		init_timer(&br->mCastQuerytimer);
		br->mCastQuerytimer.data=(unsigned long)br;
		br->mCastQuerytimer.expires=jiffies+MCAST_QUERY_INTERVAL*HZ;
		br->mCastQuerytimer.function=(void*)br_mCastQueryTimerExpired;
		add_timer(&br->mCastQuerytimer);

		INIT_LIST_HEAD(&br->igmpBRList);
		list_add(&br->igmpBRList,&igmpBridgeDeviceListHead);
	}
	else
	{
		printk("%s(%d) unable to get bridge from net_device!\n", __func__, __LINE__);
	}
}

void rtl_igmpsnoop_br_del_hook(const struct net_device *dev) {
	struct net_bridge *br;
	
	br = netdev_priv(dev);	
	if(br != NULL)
	{
		rtl_unregisterIgmpSnoopingModule(br->igmpSnoopingModuleId);
		#if defined (CONFIG_RTL_MLD_SNOOPING)
		if(timer_pending(&br->mCastQuerytimer))
		{
			del_timer(&br->mCastQuerytimer);
		}
		#endif
	}
	
	list_del(&br->igmpBRList);
}

int rtl_igmpsnoop_br_xmit_hook(struct net_bridge *br, struct sk_buff *skb, unsigned char* dest) {
	struct rtl_multicastDataInfo multicastDataInfo;
	struct rtl_multicastFwdInfo multicastFwdInfo;
	int ret=FAILED;
	#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
	unsigned int srcPort=skb->srcPort;
	unsigned int srcVlanId=skb->srcVlanId;
	#endif
	
	if (igmpsnoopenabled && MULTICAST_MAC(dest)) {
		struct iphdr *iph;
		unsigned char proto;
		unsigned char reserved=0;
		
		iph=(struct iphdr *)skb_network_header(skb);
		proto =  iph->protocol;
		if( iph->daddr == 0xEFFFFFFA)
		{
			/*for microsoft upnp*/
			reserved=1;
		}
		
		if((iph->daddr&0xFFFFFF00)==0xE0000000)
		{
			/* for reserved multicast group 224.0.0.x */
			reserved=1;
		}

		if(((proto ==IPPROTO_UDP) ||(proto ==IPPROTO_TCP))  && (reserved ==0))
		{
			multicastDataInfo.ipVersion=4;
			multicastDataInfo.sourceIp[0]=  (uint32)(iph->saddr);
			multicastDataInfo.groupAddr[0]=  (uint32)(iph->daddr);
			ret= rtl_getMulticastDataFwdInfo(br->igmpSnoopingModuleId, &multicastDataInfo, &multicastFwdInfo);

			rtl_setMulticastGroupSrcInfo(br->igmpSnoopingModuleId, multicastDataInfo.ipVersion, multicastDataInfo.groupAddr, multicastDataInfo.sourceIp);
			if(ret==SUCCESS)
			{						
				rtl_br_multicast_deliver(br, multicastFwdInfo.fwdPortMask, skb, 0);

				#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
				#if defined(CONFIG_RTL_8685S_HWNAT)
				if(srcPort!=0xFFFF) //RTL8685S: untagged VLAN IPMC pkt vland = 0
				#else
				if((srcVlanId!=0) && (srcPort!=0xFFFF))
				#endif
				{
					#if defined(CONFIG_RTK_VLAN_SUPPORT)
					if(rtk_vlan_support_enable == 0)
					{
						rtl865x_ipMulticastHardwareAccelerate(br, multicastFwdInfo.fwdPortMask,srcPort,srcVlanId, multicastDataInfo.sourceIp[0], multicastDataInfo.groupAddr[0]);
					}
					#else
					#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_ADVANCE)
					rtl_fbHwnat_API_Multicast_hwacc_add(skb,br_PortMask_to_switchPHYPortMask(br->moduleIndex,multicastFwdInfo.fwdPortMask),srcPort);
					#else
					rtl865x_ipMulticastHardwareAccelerate(br, multicastFwdInfo.fwdPortMask,srcPort,srcVlanId, multicastDataInfo.sourceIp[0], multicastDataInfo.groupAddr[0]);
					#endif
					#endif
				}
				#endif		
			}
			else
			{						
				/*drop unknown multicast data*/					
				if(multicastFwdInfo.unknownMCast)
				{							
					goto drop;
				}						
				br_flood_deliver(br, skb, false);
			}
		}
		else
		{
			br_flood_deliver(br, skb, false);
		}
		goto out;		
	}
	
	#if defined(CONFIG_RTL_MLD_SNOOPING)	
	else if(mldSnoopEnabled && IPV6_MULTICAST_MAC(dest))
	{				
		struct ipv6hdr *ipv6h=NULL;
		unsigned char proto=0;
		ipv6h=(struct ipv6hdr *)skb_network_header(skb);
		proto=re865x_getIpv6TransportProtocol(ipv6h);
		if ((proto ==IPPROTO_UDP) ||(proto ==IPPROTO_TCP))
		{
			multicastDataInfo.ipVersion=6;
			memcpy(&multicastDataInfo.sourceIp, &ipv6h->saddr, sizeof(struct in6_addr));
			memcpy(&multicastDataInfo.groupAddr, &ipv6h->daddr, sizeof(struct in6_addr));
			ret= rtl_getMulticastDataFwdInfo(br->igmpSnoopingModuleId, &multicastDataInfo, &multicastFwdInfo);
			rtl_setMulticastGroupSrcInfo(br->igmpSnoopingModuleId, multicastDataInfo.ipVersion, multicastDataInfo.groupAddr, multicastDataInfo.sourceIp);
			if(ret==SUCCESS)
			{						
				rtl_br_multicast_deliver(br, multicastFwdInfo.fwdPortMask, skb, 0);
				#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
				rtl865x_ipv6MulticastHardwareAccelerate(br,br_PortMask_to_switchPHYPortMask(multicastFwdInfo.fwdPortMask),skb->srcPort,0,&multicastDataInfo.sourceIp,&multicastDataInfo.groupAddr);
				#endif
			}
			else
			{						
				if(multicastFwdInfo.unknownMCast)
				{							
					goto drop;
				}						
				br_flood_deliver(br, skb, false);
			}
		}
		else
		{
			br_flood_deliver(br, skb, false);
		}
		goto out;
	}		
#endif	
	return 0;
out:	
	return 1;
drop:
	kfree_skb(skb);
	return 1;
}

static void ConvertMulticatIPtoMacAddr(__u32 group, unsigned char *gmac)
{
	__u32 u32tmp, tmp;
	int i;

	u32tmp = group & 0x007FFFFF;
	gmac[0]=0x01; gmac[1]=0x00; gmac[2]=0x5e;
	for (i=5; i>=3; i--) {
		tmp=u32tmp&0xFF;
		gmac[i]=tmp;
		u32tmp >>= 8;
	}
}

static char igmp_type_check(struct sk_buff *skb, unsigned char *gmac,unsigned int *gIndex,unsigned int *moreFlag)
{
        struct iphdr *iph;
	__u8 hdrlen;
	struct igmphdr *igmph;
	int i;
	unsigned int groupAddr=0;// add  for fit igmp v3

    /* br_igmp_snoop_hangup Patch from SD9, 
     * init moreFlag to 0 first, to prevent endless loop when receving IP packets with checksum error. */	
	*moreFlag=0;
	
	/* check IP header information */
	iph=(struct iphdr *)skb_network_header(skb);
	hdrlen = iph->ihl << 2;
	if ((iph->version != 4) &&  (hdrlen < 20))
		return -1;
	if (ip_fast_csum((u8 *)iph, iph->ihl) != 0)
		return -1;
	{ /* check the length */
		__u32 len = ntohs(iph->tot_len);
		if (skb->len < len || len < hdrlen)
			return -1; 
	}
	/* parsing the igmp packet */
	igmph = (struct igmphdr *)((u8*)iph+hdrlen);

	if ((igmph->type==IGMP_HOST_MEMBERSHIP_REPORT) ||
	    (igmph->type==IGMPV2_HOST_MEMBERSHIP_REPORT)) 
	{
		groupAddr = igmph->group;
		if(!IN_MULTICAST(groupAddr))
		{			
				return -1;
		}
		
		ConvertMulticatIPtoMacAddr(groupAddr, gmac);
		
		return 1; /* report and add it */
	}
	else if (igmph->type==IGMPV3_HOST_MEMBERSHIP_REPORT)	{ 
		
	
		/*for support igmp v3 ; plusWang add 2009-0311*/   	
		struct igmpv3_report *igmpv3report=(struct igmpv3_report * )igmph;
		struct igmpv3_grec	*igmpv3grec=NULL; 
		//printk("%s:%d,*gIndex is %d,igmpv3report->ngrec is %d\n",__FUNCTION__,__LINE__,*gIndex,igmpv3report->ngrec);
		if(*gIndex>=igmpv3report->ngrec)
		{
			*moreFlag=0;
			return -1;
		}
	
		for(i=0;i<igmpv3report->ngrec;i++)
		{

			if(i==0)
			{
				igmpv3grec = (struct igmpv3_grec *)(&(igmpv3report->grec)); /*first igmp group record*/
			}
			else
			{
				igmpv3grec=(struct igmpv3_grec *)((unsigned char*)igmpv3grec+8+igmpv3grec->grec_nsrcs*4+(igmpv3grec->grec_auxwords)*4);
				
				
			}
			
			if(i!=*gIndex)
			{	
				
				continue;
			}
			
			if(i==(igmpv3report->ngrec-1))
			{
				/*last group record*/
				*moreFlag=0;
			}
			else
			{
				*moreFlag=1;
			}
			
			/*gIndex move to next group*/
			*gIndex=*gIndex+1;	
			
			groupAddr=igmpv3grec->grec_mca;
			//printk("%s:%d,groupAddr is %d.%d.%d.%d\n",__FUNCTION__,__LINE__,NIPQUAD(groupAddr));
			if(!IN_MULTICAST(groupAddr))
			{			
				return -1;
			}
			
			ConvertMulticatIPtoMacAddr(groupAddr, gmac);
			if(((igmpv3grec->grec_type == IGMPV3_CHANGE_TO_INCLUDE) || (igmpv3grec->grec_type == IGMPV3_MODE_IS_INCLUDE))&& (igmpv3grec->grec_nsrcs==0))
			{	
				return 2; /* leave and delete it */	
			}
			else if((igmpv3grec->grec_type == IGMPV3_CHANGE_TO_EXCLUDE) ||
				(igmpv3grec->grec_type == IGMPV3_MODE_IS_EXCLUDE) ||
				(igmpv3grec->grec_type == IGMPV3_ALLOW_NEW_SOURCES))
			{
				return 1;
			}
			else
			{
				/*ignore it*/
			}
			
			return -1;
		}
		
		/*avoid dead loop in case of initial gIndex is too big*/
		if(i>=(igmpv3report->ngrec-1))
		{
			/*last group record*/
			*moreFlag=0;
			return -1;
		}
		
	
	}
	else if (igmph->type==IGMP_HOST_LEAVE_MESSAGE){

		groupAddr = igmph->group;
		if(!IN_MULTICAST(groupAddr))
		{			
				return -1;
		}
		
		ConvertMulticatIPtoMacAddr(groupAddr, gmac);
		return 2; /* leave and delete it */
	}
	
	
	return -1;
}

static int chk_igmp_ext_entry(
	struct net_bridge_fdb_entry *fdb ,
	unsigned char *srcMac)
{

	int i2;
	unsigned char *add;
	add = fdb->addr.addr;

	for(i2=0 ; i2 < FDB_IGMP_EXT_NUM ; i2++){
		if(fdb->igmp_fdb_arr[i2].valid == 1){
			if(!memcmp(fdb->igmp_fdb_arr[i2].SrcMac , srcMac ,6)){
				return 1;
			}
		}
	}
	return 0;
}

static void add_igmp_ext_entry(	struct net_bridge_fdb_entry *fdb ,
	unsigned char *srcMac , unsigned char portComeIn)
{

//	if(fdb->igmp_ext_array == NULL)
//		return 0;

	int i2;
	unsigned char *add;
	add = fdb->addr.addr;	

	DEBUG_PRINT("add_igmp,DA=%02x:%02x:%02x:%02x:%02x:%02x ; SA=%02x:%02x:%02x:%02x:%02x:%02x\n",
		add[0],add[1],add[2],add[3],add[4],add[5],
		srcMac[0],srcMac[1],srcMac[2],srcMac[3],srcMac[4],srcMac[5]);
	
	for(i2=0 ; i2 < FDB_IGMP_EXT_NUM ; i2++){
		if(fdb->igmp_fdb_arr[i2].valid == 0){
			fdb->igmp_fdb_arr[i2].valid = 1	;
			fdb->igmp_fdb_arr[i2].ageing_time = jiffies ;			
			memcpy(fdb->igmp_fdb_arr[i2].SrcMac , srcMac ,6);
			fdb->igmp_fdb_arr[i2].port = portComeIn ;
			fdb->portlist |= portComeIn;
			fdb->portUsedNum[bitmask_to_id(portComeIn)]++;
			DEBUG_PRINT("portUsedNum[%d]=%d\n\n",bitmask_to_id(portComeIn) , fdb->portUsedNum[bitmask_to_id(portComeIn)]);
			return ;
		}
	}
	DEBUG_PRINT("%s:entry Rdy existed!!!\n", __FUNCTION__);	
}

static void del_igmp_ext_entry(	struct net_bridge_fdb_entry *fdb ,unsigned char *srcMac , unsigned char portComeIn )
{
	int i2;
	unsigned char *add;
	add = fdb->addr.addr;	


				

	
	for(i2=0 ; i2 < FDB_IGMP_EXT_NUM ; i2++){
		if(fdb->igmp_fdb_arr[i2].valid == 1){
			if(!memcmp(fdb->igmp_fdb_arr[i2].SrcMac , srcMac ,6))
			{
				fdb->igmp_fdb_arr[i2].ageing_time -=  300*HZ; // make it expired	
				fdb->igmp_fdb_arr[i2].valid = 0;
				DEBUG_PRINT("\ndel_igmp_ext_entry,DA=%02x:%02x:%02x:%02x:%02x:%02x ; SA=%02x:%02x:%02x:%02x:%02x:%02x success!!!\n",
				add[0],add[1],add[2],add[3],add[4],add[5],
				srcMac[0],srcMac[1],srcMac[2],srcMac[3],srcMac[4],srcMac[5]);
				
				//DEBUG_PRINT("%s:success!!\n", __FUNCTION__);
				
				if(portComeIn != 0){
					int index;
					index = bitmask_to_id(portComeIn);
					fdb->portUsedNum[index]--;
					if(fdb->portUsedNum[index] <= 0){
						DEBUG_PRINT("portUsedNum[%d] == 0 ,update portlist from (%x)  " ,index ,fdb->portlist);
						fdb->portlist &= ~ portComeIn;
						DEBUG_PRINT("to (%x) \n" ,fdb->portlist);
						
						if(fdb->portUsedNum[index] < 0){
						DEBUG_PRINT("!! portUsedNum[%d]=%d < 0 at (del_igmp_ext_entry)  \n" ,index ,fdb->portUsedNum[index]);
						fdb->portUsedNum[index] = 0;
						}
					}else{
						DEBUG_PRINT("(del) portUsedNum[%d] = %d \n" ,index, fdb->portUsedNum[index]);
					}
				
				}	
				DEBUG_PRINT("\n");
				return ;
			}			
		}
	}

	DEBUG_PRINT("%s:entry not existed!!\n\n", __FUNCTION__);	
}


static  void br_update_igmp_snoop_fdb(unsigned char op, struct net_bridge *br, struct net_bridge_port *p, unsigned char *dest 
										,struct sk_buff *skb)
{
	struct net_bridge_fdb_entry *dst;
	unsigned char *src;
	unsigned short del_group_src=0;
	unsigned char port_comein;
	int tt1;
	__u16 vid = 0;

#if defined (MCAST_TO_UNICAST)
	struct net_device *dev; 
	if(!dest)	return;
	if( !MULTICAST_MAC(dest)
#if defined (IPV6_MCAST_TO_UNICAST)
		&& !IPV6_MULTICAST_MAC(dest)
#endif	
	   )
	   { 
	   	return; 
	   }
#endif

#if defined( CONFIG_RTL_HARDWARE_MULTICAST) || defined(CONFIG_RTL865X_LANPORT_RESTRICTION)

	if(skb->srcPort!=0xFFFF)
	{
		port_comein = 1<<skb->srcPort;
	}
	else
	{
		port_comein=0x80;//wlan
	}
	
#else
	if(p && p->dev && p->dev->name && !memcmp(p->dev->name, RTL_PS_LAN_P0_DEV_NAME, 4))
	{
		port_comein = 0x01;
	}
	
	if(p && p->dev && p->dev->name && !memcmp(p->dev->name, RTL_PS_WLAN_NAME, 4))
	{
		port_comein=0x80;
	}
	
#endif
//	src=(unsigned char*)(skb->mac.raw+ETH_ALEN);
	src=(unsigned char*)(skb_mac_header(skb)+ETH_ALEN);
	/* check whether entry exist */
	dst = __br_fdb_get(br, dest, vid);

	if (op == 1) /* add */
	{	
	
#if defined (MCAST_TO_UNICAST)
		/*process wlan client join --- start*/
		if (dst && p && p->dev && p->dev->name && !memcmp(p->dev->name, RTL_PS_WLAN_NAME, 4)) 
		{ 
			dst->portlist |= 0x80;
			port_comein = 0x80;
			//dev = __dev_get_by_name(&init_net,RTL_PS_WLAN0_DEV_NAME);	
			dev=p->dev;
			if (dev) 
			{			
				unsigned char StaMacAndGroup[20];
				memcpy(StaMacAndGroup, dest, 6);
				memcpy(StaMacAndGroup+6, src, 6);	
			#if defined(CONFIG_COMPAT_NET_DEV_OPS)
				if (dev->do_ioctl != NULL) 
				{
					dev->do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B80);
			#else
			//	if (dev->netdev_ops->ndo_do_ioctl != NULL) 
			//	{
			//		dev->netdev_ops->ndo_do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B80);
			#endif
					DEBUG_PRINT("... add to wlan mcast table:  DA:%02x:%02x:%02x:%02x:%02x:%02x ; SA:%02x:%02x:%02x:%02x:%02x:%02x\n", 
						StaMacAndGroup[0],StaMacAndGroup[1],StaMacAndGroup[2],StaMacAndGroup[3],StaMacAndGroup[4],StaMacAndGroup[5],
						StaMacAndGroup[6],StaMacAndGroup[7],StaMacAndGroup[8],StaMacAndGroup[9],StaMacAndGroup[10],StaMacAndGroup[11]);	
				}										
			}
		}
	/*process wlan client join --- end*/
#endif

		if (dst) 
		{
	        dst->group_src = dst->group_src | (1 << p->port_no);

			dst->updated = jiffies;

			tt1 = chk_igmp_ext_entry(dst , src); 
			if(tt1 == 0)
			{
				add_igmp_ext_entry(dst , src , port_comein);									
			}
			else
			{
				/* insert one fdb entry */
				DEBUG_PRINT("insert one fdb entry\n");
				br_fdb_insert(br, p, dest, vid);
				dst = __br_fdb_get(br, dest, vid);
				if(dst !=NULL)
				{
					dst->igmpFlag=1;
					dst->is_local=0;
					dst->portlist = port_comein; 
					dst->group_src = dst->group_src | (1 << p->port_no);
				}
			}
		}
	
	}
	else if (op == 2 && dst) /* delete */
	{
		DEBUG_PRINT("dst->group_src = %x change to ",dst->group_src);		
			del_group_src = ~(1 << p->port_no);
			dst->group_src = dst->group_src & del_group_src;
		DEBUG_PRINT(" %x ; p->port_no=%x \n",dst->group_src ,p->port_no);

		/*process wlan client leave --- start*/
		if (p && p->dev && p->dev->name && !memcmp(p->dev->name, RTL_PS_WLAN_NAME, 4)) 
		{ 			
			#ifdef	MCAST_TO_UNICAST
			//struct net_device *dev = __dev_get_by_name(&init_net,RTL_PS_WLAN0_DEV_NAME);
			struct net_device *dev=p->dev;
			if (dev) 
			{			
				unsigned char StaMacAndGroup[12];
				memcpy(StaMacAndGroup, dest , 6);
				memcpy(StaMacAndGroup+6, src, 6);
			#if defined(CONFIG_COMPAT_NET_DEV_OPS)
				if (dev->do_ioctl != NULL) 
				if (dev->do_ioctl != NULL) {
					dev->do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
			#else
			//	if (dev->netdev_ops->ndo_do_ioctl != NULL) 
			//	{
			//		dev->netdev_ops->ndo_do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
			#endif	
											
				DEBUG_PRINT("(del) wlan0 ioctl (del) M2U entry da:%02x:%02x:%02x-%02x:%02x:%02x; sa:%02x:%02x:%02x-%02x:%02x:%02x\n",
						StaMacAndGroup[0],StaMacAndGroup[1],StaMacAndGroup[2],StaMacAndGroup[3],StaMacAndGroup[4],StaMacAndGroup[5],
						StaMacAndGroup[6],StaMacAndGroup[7],StaMacAndGroup[8],StaMacAndGroup[9],StaMacAndGroup[10],StaMacAndGroup[11]);
				}
				
			}
			#endif	
			//dst->portlist &= ~0x80;	// move to del_igmp_ext_entry
			port_comein	= 0x80;
		}
		/*process wlan client leave --- end*/

		/*process entry del , portlist update*/
		del_igmp_ext_entry(dst , src ,port_comein);
		
		if (dst->portlist == 0)  // all joined sta are gone
		{
			DEBUG_PRINT("----all joined sta are gone,make it expired----\n");
			dst->updated -=  300*HZ; // make it expired		
		}
		

	}
}

/* return 1 if skb is processed, else 0 */
int rtl_igmpsnoop_br_finish_hook(struct net_bridge *br, struct sk_buff *skb) {
	const unsigned char *dest = eth_hdr(skb)->h_dest;
	struct net_bridge_port *p = br_port_get_rcu(skb->dev);
	uint32 fwdPortMask=0;
	int ret=FAILED;
	unsigned char proto=0;
	unsigned char reserved=0;
	
	unsigned char macAddr[6];
	unsigned char operation;
	char tmpOp;
	unsigned int gIndex=0;
	unsigned int moreFlag=1;
	
	struct rtl_multicastDataInfo multicastDataInfo;
	struct rtl_multicastFwdInfo multicastFwdInfo;
	
	#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
	unsigned int srcPort=skb->srcPort;
	unsigned int srcVlanId=skb->srcVlanId;
	#endif //end CONFIG_RTL_HARDWARE_MULTICAST
	
	if (igmpsnoopenabled && MULTICAST_MAC(dest)) {
		struct iphdr *iph=NULL;		

		if (!(br->dev->flags & IFF_PROMISC) && (eth_hdr(skb)->h_proto == ETH_P_IP))
		{
			iph=(struct iphdr *)skb_network_header(skb);
			if(iph->daddr== 0xEFFFFFFA)
			{
				/*for microsoft upnp*/
				reserved=1;
			}

			if((iph->daddr&0xFFFFFF00)==0xE0000000)
			{
				/* for reserved multicast group 224.0.0.x */
				reserved=1;
			}

			proto =  iph->protocol;  
			
			if (proto == IPPROTO_IGMP) 
			{	
				while(moreFlag)
				{
					tmpOp=igmp_type_check(skb, macAddr, &gIndex, &moreFlag);
					if(tmpOp>0)
					{
						//printk("%s:%d,macAddr is 0x%x:%x:%x:%x:%x:%x\n",__FUNCTION__,__LINE__,macAddr[0],macAddr[1],macAddr[2],macAddr[3],macAddr[4],macAddr[5]);
						operation=(unsigned char)tmpOp;
						//operation :   2 - leave         1 - join
						br_update_igmp_snoop_fdb(operation, br, p, macAddr,skb);
					}
				}
				
				rtl_igmpMldProcess(br->igmpSnoopingModuleId, skb_mac_header(skb), p->port_no, &fwdPortMask);
				rtl_br_multicast_forward(br, fwdPortMask, skb, 0);
			}
			else if(((proto ==IPPROTO_UDP) ||(proto ==IPPROTO_TCP)) && (reserved ==0))
			{
				iph=(struct iphdr *)skb_network_header(skb);
				multicastDataInfo.ipVersion=4;
				multicastDataInfo.sourceIp[0]=  (uint32)(iph->saddr);
				multicastDataInfo.groupAddr[0]=  (uint32)(iph->daddr);
				
				ret= rtl_getMulticastDataFwdInfo(br->igmpSnoopingModuleId, &multicastDataInfo, &multicastFwdInfo);
				rtl_setMulticastGroupSrcInfo(br->igmpSnoopingModuleId, multicastDataInfo.ipVersion, multicastDataInfo.groupAddr, multicastDataInfo.sourceIp);

				if(ret==SUCCESS)
				{
					// remove source port
					multicastFwdInfo.fwdPortMask &= ~(1 << p->port_no);
					if (multicastFwdInfo.fwdPortMask == 0)
						goto out;
					rtl_br_multicast_forward(br, multicastFwdInfo.fwdPortMask, skb, 0);

					#if defined  (CONFIG_RTL_HARDWARE_MULTICAST)
					#if defined(CONFIG_RTL_8685S_HWNAT)
					if(srcPort!=0xFFFF) //RTL8685S: untagged VLAN IPMC pkt vland = 0
					#else
					if((srcVlanId!=0) && (srcPort!=0xFFFF))
					#endif
					{
						#if defined(CONFIG_RTK_VLAN_SUPPORT)
						if(rtk_vlan_support_enable == 0)
						{
							rtl865x_ipMulticastHardwareAccelerate(br, multicastFwdInfo.fwdPortMask,srcPort,srcVlanId, multicastDataInfo.sourceIp[0], multicastDataInfo.groupAddr[0]);
						}
						#else
						#if defined(CONFIG_RTL_FLOW_BASE_HWNAT_ADVANCE)
						rtl_fbHwnat_API_Multicast_hwacc_add(skb,br_PortMask_to_switchPHYPortMask(br->moduleIndex,multicastFwdInfo.fwdPortMask),srcPort);
						#else
						rtl865x_ipMulticastHardwareAccelerate(br, multicastFwdInfo.fwdPortMask,srcPort,srcVlanId, multicastDataInfo.sourceIp[0], multicastDataInfo.groupAddr[0]);
						#endif
						#endif
					}	
					#endif
				}
				else
				{
					/*drop unknown multicast data*/
					if(multicastFwdInfo.unknownMCast)
					{
						goto drop;
					}
					
					goto out;//br_flood_forward(br, skb, NULL, 0);					
				}
			}
			else
			{
				goto out;//br_flood_forward(br, skb, NULL, 0);				
			}
		} else 
			goto drop;
	}
	#ifdef CONFIG_RTL_MLD_SNOOPING
	else if(IPV6_MULTICAST_MAC(dest)) {
		#if defined (IPV6_MCAST_TO_UNICAST)
			tmpOp=ICMPv6_check(skb , macAddr);
			if(tmpOp > 0){
				operation=(unsigned char)tmpOp;
		#ifdef	DBG_ICMPv6
			if( operation == 1)
				printk("icmpv6 add from frame finish\n");
			else if(operation == 2)
				printk("icmpv6 del from frame finish\n");	
		#endif
				br_update_igmp_snoop_fdb(operation, br, p, macAddr,skb);
			}
		#endif
		if (mldSnoopEnabled) {
			struct ipv6hdr *ipv6h=NULL;
			ipv6h=(struct ipv6hdr *)skb_network_header(skb);
				proto =  re865x_getIpv6TransportProtocol(ipv6h);
				/*icmp protocol*/
				if (proto == IPPROTO_ICMPV6) 
				{	
					rtl_igmpMldProcess(br->igmpSnoopingModuleId, skb_mac_header(skb), p->port_no, &fwdPortMask);	
					rtl_br_multicast_forward(br, fwdPortMask, skb, 0);
				}
				else if ((proto ==IPPROTO_UDP) ||(proto ==IPPROTO_TCP))
				{
					multicastDataInfo.ipVersion=6;
					memcpy(&multicastDataInfo.sourceIp, &ipv6h->saddr, sizeof(struct in6_addr));
					memcpy(&multicastDataInfo.groupAddr, &ipv6h->daddr, sizeof(struct in6_addr));	
					ret= rtl_getMulticastDataFwdInfo(br->igmpSnoopingModuleId, &multicastDataInfo, &multicastFwdInfo);
					rtl_setMulticastGroupSrcInfo(br->igmpSnoopingModuleId, multicastDataInfo.ipVersion, multicastDataInfo.groupAddr, multicastDataInfo.sourceIp);
					if(ret==SUCCESS)
					{							
						// remove source port
						multicastFwdInfo.fwdPortMask &= ~(1 << p->port_no);
						if (multicastFwdInfo.fwdPortMask == 0)
							goto out;
						rtl_br_multicast_forward(br, multicastFwdInfo.fwdPortMask, skb, 0);
						#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
						rtl865x_ipv6MulticastHardwareAccelerate(br,br_PortMask_to_switchPHYPortMask(multicastFwdInfo.fwdPortMask),skb->srcPort,0,&multicastDataInfo.sourceIp,&multicastDataInfo.groupAddr);
						#endif
					}
					else
					{
						/*drop unknown multicast data*/
						if(multicastFwdInfo.unknownMCast)
						{							
							goto drop;
						}						
						goto out;//br_flood_forward(br, skb);
					}
				}
				else
				{
					goto out;//br_flood_forward(br, skb);
				}
		} else
			goto out;
		
	}
	#endif 
	else {
		goto out;
	}
	return 1;
out:
	return 0;
drop:
	kfree_skb(skb);
	return 1;
	
}

// Kaohj -- Get WAN port mask.
static int rtl867x_geWanPortMask(struct net_bridge *br)
{
	struct net_bridge_port *p, *n;
	uint32 portMask;
	
	portMask = 0;
	if(br==NULL)
		return 0;
	
	list_for_each_entry_safe(p, n, &br->port_list, list) 
	{
		if (p->dev->priv_flags & IFF_DOMAIN_WAN)
			portMask |= (1<<p->port_no);
	}
	
	return portMask;
}

static int rtl865x_generateBridgeDeviceInfo( struct net_bridge *br, rtl_multicastDeviceInfo_t *devInfo)
{
	struct net_bridge_port *p, *n;
	
	if((br==NULL) || (devInfo==NULL))
	{
		return -1;
	}
	
	memset(devInfo, 0, sizeof(rtl_multicastDeviceInfo_t));

	strcpy(devInfo->devName,br->dev->name);
	
		
	list_for_each_entry_safe(p, n, &br->port_list, list) 
	{
		// dev->name with prefix 'eth' and 'nas0' is assumed to be switch port.
		//if(memcmp(p->dev->name, RTL_PS_ETH_NAME,3)!=0 &&  strcmp(p->dev->name, RTL_DRV_WAN0_NETIF_NAME)!=0)
		if(memcmp(p->dev->name, RTL_PS_ETH_NAME,3)!=0 &&  memcmp(p->dev->name, ALIASNAME_NAS0,4)!=0)
		{
			devInfo->swPortMask|=(1<<p->port_no);
		}
		devInfo->portMask|=(1<<p->port_no);
		
	}
	
	return 0;
}

void rtl_igmpsnoop_br_addif_hook(struct net_bridge *br) {
	rtl_multicastDeviceInfo_t brDevInfo;
	uint32 wanPortMask;
	int isIgmpSnoopEnabled;
	/* we need to turn off igmp and flush igmp record when there is a change of interface(s),
	   so we save the value of igmpsnoopenabled and restore it after the change is done*/
	isIgmpSnoopEnabled = igmpsnoopenabled;
	if(igmpsnoopenabled)
	{
		igmpsnoopenabled = 0;
	}

	/*flush igmp record when there is a change of interface(s)*/
	rtl_flushAllIgmpRecord();
	
	rtl865x_generateBridgeDeviceInfo(br, &brDevInfo);
	if(br->igmpSnoopingModuleId!=0xFFFFFFFF)
	{
		rtl_setIgmpSnoopingModuleDevInfo(br->igmpSnoopingModuleId,&brDevInfo);
	}
	if(strncmp(br->dev->name,RTL_PS_BR0_DEV_NAME,2)==0)
	{
#if defined(CONFIG_RTL_HARDWARE_MULTICAST)
		/*hwMcast works on brX, so we need to reinit it to flush all the hw Mcast entries*/
		rtl865x_reinitMulticast();
#endif
		br->swFwdPortMask=brDevInfo.swPortMask;
	}
		// Kaohj -- Set WAN port as Static Router Port for IGMP Snooping.
	wanPortMask = rtl867x_geWanPortMask(br);
	if(br->igmpSnoopingModuleId!=0xFFFFFFFF)
	{
		rtl_setIgmpSnoopingModuleStaticRouterPortMask(br->igmpSnoopingModuleId, wanPortMask);
	}	
	
	igmpsnoopenabled = isIgmpSnoopEnabled;
}

void rtl_igmpsnoop_br_delif_hook(struct net_bridge *br) {
	rtl_multicastDeviceInfo_t brDevInfo;
	uint32 wanPortMask;
	int isIgmpSnoopEnabled;	
	/* we need to turn off igmp and flush igmp record when there is a change of interface(s),
	   so we save the value of igmpsnoopenabled and restore it after the change is done*/
	isIgmpSnoopEnabled = igmpsnoopenabled;
	if(igmpsnoopenabled)
	{
		igmpsnoopenabled = 0;
	}
	
	/*flush igmp record when there is a change of interface(s)*/
	rtl_flushAllIgmpRecord();

	rtl865x_generateBridgeDeviceInfo(br, &brDevInfo);
	if(br->igmpSnoopingModuleId!=0xFFFFFFFF)
	{
		rtl_setIgmpSnoopingModuleDevInfo(br->igmpSnoopingModuleId,&brDevInfo);
	}
	if(strncmp(br->dev->name,RTL_PS_BR0_DEV_NAME,2)==0)
	{
#if defined(CONFIG_RTL_HARDWARE_MULTICAST)
		/*hwMcast works on brX, so we need to reinit it to flush all the hw Mcast entries*/
		rtl865x_reinitMulticast();
#endif
		br->swFwdPortMask=brDevInfo.swPortMask;
	}
	// Kaohj -- Set WAN port as Static Router Port for IGMP Snooping.
	wanPortMask = rtl867x_geWanPortMask(br);
	if(br->igmpSnoopingModuleId!=0xFFFFFFFF)
	{
		rtl_setIgmpSnoopingModuleStaticRouterPortMask(br->igmpSnoopingModuleId, wanPortMask);
	}

	/*restore the value of igmpsnoopenabled*/
	igmpsnoopenabled = isIgmpSnoopEnabled;	
}

static void br_igmp_fdb_expired(struct net_bridge_fdb_entry *ent)
{
	int i2;
	unsigned long igmp_walktimeout;	
	unsigned char *DA;
	unsigned char *SA;
	#if defined	(MCAST_TO_UNICAST)
	struct net_device *dev=NULL;
	#endif
	
	igmp_walktimeout = 	jiffies - IGMP_EXPIRE_TIME;	
	    
	//IGMP_EXPIRE_TIME
	for(i2=0 ; i2 < FDB_IGMP_EXT_NUM ; i2++)
	{
		if(ent->igmp_fdb_arr[i2].valid == 1){

			// when timeout expire
			if(time_before_eq(ent->igmp_fdb_arr[i2].ageing_time, igmp_walktimeout))
			{
				DEBUG_PRINT("%s:%d\n",__FUNCTION__,__LINE__);	
				SA = ent->igmp_fdb_arr[i2].SrcMac;					
				DEBUG_PRINT("expired src mac:%02x,%02x,%02x,%02x,%02x,%02x\n",
					SA[0],SA[1],SA[2],SA[3],SA[4],SA[5]);								

				DA = ent->addr.addr;					
				DEBUG_PRINT("fdb:%02x:%02x:%02x-%02x:%02x:%02x\n",
					DA[0],DA[1],DA[2],DA[3],DA[4],DA[5]);				



				/*---for process wlan client expired start---*/								
				#if defined	(MCAST_TO_UNICAST)
				dev = __dev_get_by_name(&init_net, RTL_PS_WLAN0_DEV_NAME);	
	
				
				if (dev) {			
					unsigned char StaMacAndGroup[20];
					memcpy(StaMacAndGroup, DA , 6);
					memcpy(StaMacAndGroup+6, SA, 6);
				#if defined(CONFIG_COMPAT_NET_DEV_OPS)
					if (dev->do_ioctl != NULL) {
						dev->do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
				#else
					if (dev->netdev_ops->ndo_do_ioctl != NULL) {
						dev->netdev_ops->ndo_do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
				#endif
						DEBUG_PRINT("(fdb expire) wlan0 ioctl to DEL! M2U entry da:%02x:%02x:%02x-%02x:%02x:%02x; sa:%02x:%02x:%02x-%02x:%02x:%02x\n",
							StaMacAndGroup[0],StaMacAndGroup[1],StaMacAndGroup[2],StaMacAndGroup[3],StaMacAndGroup[4],StaMacAndGroup[5],
							StaMacAndGroup[6],StaMacAndGroup[7],StaMacAndGroup[8],StaMacAndGroup[9],StaMacAndGroup[10],StaMacAndGroup[11]);
					}
				}
					
				#if defined (CONFIG_RTL_92D_SUPPORT)
				dev = __dev_get_by_name(&init_net, RTL_PS_WLAN1_DEV_NAME);	
	
				if (dev) {		
					unsigned char StaMacAndGroup[20];
					memcpy(StaMacAndGroup, DA , 6);
					memcpy(StaMacAndGroup+6, SA, 6);
				#if defined(CONFIG_COMPAT_NET_DEV_OPS)
					if (dev->do_ioctl != NULL) {
						dev->do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
				#else
					if (dev->netdev_ops->ndo_do_ioctl != NULL) {
						dev->netdev_ops->ndo_do_ioctl(dev, (struct ifreq*)StaMacAndGroup, 0x8B81);
				#endif
						DEBUG_PRINT("(fdb expire) wlan0 ioctl to DEL! M2U entry da:%02x:%02x:%02x-%02x:%02x:%02x; sa:%02x:%02x:%02x-%02x:%02x:%02x\n",
							StaMacAndGroup[0],StaMacAndGroup[1],StaMacAndGroup[2],StaMacAndGroup[3],StaMacAndGroup[4],StaMacAndGroup[5],
							StaMacAndGroup[6],StaMacAndGroup[7],StaMacAndGroup[8],StaMacAndGroup[9],StaMacAndGroup[10],StaMacAndGroup[11]);
					}
				}
				#endif
				#endif			
				/*---for process wlan client expired end---*/

			
				del_igmp_ext_entry(ent , SA , ent->igmp_fdb_arr[i2].port);

	
				if ( (ent->portlist & 0x7f)==0){
					ent->group_src &=  ~(1 << 1); // eth0 all leave
				}
			
				if ( (ent->portlist & 0x80)==0){
					ent->group_src &=  ~(1 << 2); // wlan0 all leave
				}
			
			
			}			
			
		}		
		
	}		
	
}


void rtl_igmpsnoop_br_flush_hook(struct net_bridge *br, struct net_bridge_fdb_entry *f,
	void (*fn_delete)(struct net_bridge *, struct net_bridge_fdb_entry *)) {
	if (f->is_static && f->igmpFlag && MULTICAST_MAC(f->addr.addr)) {
		br_igmp_fdb_expired(f);
		if(time_before_eq(f->updated + 300*HZ,  jiffies))
		{
			fn_delete(br, f);
		}
	}
}

void br_setIGMPQueryVersion(int queryVersion)
{
	if((igmpQueryConfig == 1) && (IGMPQueryVersion!= queryVersion))
	{    
		printk("Set IGMP Query Version to %d\n",queryVersion);
		IGMPQueryVersion = queryVersion;
		
		
	}    
}

struct igmpsnoop_iter {
	int i;
	int j;
};

static void *rtl_snoop_seq_start(struct seq_file *seq, loff_t *pos)	
{
	struct igmpsnoop_iter  *iter = seq->private;
	
	if (*pos != 0)
		return NULL;
	
	//iter = kzalloc(sizeof(*iter), GFP_KERNEL);
	//if (!iter)
	//	return NULL;
	
	seq_printf(seq, "igmpsnoopenabled:%d\n\n", igmpsnoopenabled);
	seq_printf(seq, "bridge multicast fdb:\n");
	iter->i = iter->j = 0;

	return iter;
}

static void *rtl_snoop_seq_next(struct seq_file *seq, void *v, loff_t *pos)
{
	struct igmpsnoop_iter *iter = v;
	iter->i++;	
	return (iter->i >= BR_HASH_SIZE) ? NULL : iter;
}

static void rtl_snoop_seq_stop(struct seq_file *seq, void *v) {
	//kfree(v);
}

static int rtl_snoop_seq_show(struct seq_file *seq, void *v)
{
	struct net_bridge *br;
	struct igmpsnoop_iter *iter = v;
	
	struct net_bridge_fdb_entry *f;
	struct hlist_node *n;
	
	list_for_each_entry(br,&igmpBridgeDeviceListHead,igmpBRList)
	{
		hlist_for_each_entry_safe(f, n, &br->hash[iter->i], hlist) {
		int k;
		if(MULTICAST_MAC(f->addr.addr) )
		{
			
			seq_printf(seq,"[%d][%d]mCastMac:0x%x:%x:%x:%x:%x:%x,used %lx,ageing_timer is %lu\n",
				iter->i,iter->j,f->addr.addr[0],f->addr.addr[1],f->addr.addr[2],f->addr.addr[3],f->addr.addr[4],f->addr.addr[5],f->used,(jiffies<f->updated) ?0:(jiffies-f->updated));
			
			for(k=0;k<FDB_IGMP_EXT_NUM;k++)
			{
				if(f->igmp_fdb_arr[k].valid)
				{
					seq_printf(seq,"\t<%d>clientMac:0x%x:%x:%x:%x:%x:%x,ageing_time:%lu\n",
					k,f->igmp_fdb_arr[k].SrcMac[0],f->igmp_fdb_arr[k].SrcMac[1],f->igmp_fdb_arr[k].SrcMac[2],f->igmp_fdb_arr[k].SrcMac[3],f->igmp_fdb_arr[k].SrcMac[4],f->igmp_fdb_arr[k].SrcMac[5],(jiffies<f->igmp_fdb_arr[k].ageing_time) ?0:(jiffies-f->igmp_fdb_arr[k].ageing_time));
				}
			}

			iter->j++;
			seq_printf(seq,"--------------------------------------------\n");
		}
	}
	}
	return 0;
}

static const struct seq_operations rtl_igmpsnoop_seq_fops = {
	.start  = rtl_snoop_seq_start,
	.next   = rtl_snoop_seq_next,
	.stop   = rtl_snoop_seq_stop,
	.show   = rtl_snoop_seq_show,
};

static int rtl_igmpsnoop_seq_open(struct inode *inode, struct file *file)
{
	return seq_open_private(file, &rtl_igmpsnoop_seq_fops, sizeof(struct igmpsnoop_iter));
}


static ssize_t br_igmpwrite_proc (struct file *file, const char __user *buffer, size_t count, loff_t *pos) {
	unsigned char br_tmp; 
    if (count < 2) 
	    return -EFAULT;
      
	if (buffer && !copy_from_user(&br_tmp, buffer, 1)) {
		igmpsnoopenabled = br_tmp - '0';
		if(igmpsnoopenabled)
		{
			igmpsnoopenabled=1;
#if defined(CONFIG_RTL_HW_L2_ONLY)
			rtl865x_removeAclForIGMPSnooping();
			rtl865x_addAclForIGMPSnooping();
#endif			
		}
		else
		{
#if defined (CONFIG_RTL_HARDWARE_MULTICAST)		
			rtl865x_reinitMulticast();
#endif

#if defined(CONFIG_RTL_HW_L2_ONLY)
			rtl865x_removeAclForIGMPSnooping();				
#endif			

			rtl_flushAllIgmpRecord();
		}
	    return count;
      }
      return -EFAULT;
}

static const struct file_operations rtl_igmpsnoop_fops = {
	.open     = rtl_igmpsnoop_seq_open,
	.write    = br_igmpwrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = seq_release_private,
};

static int br_mCastFastFwdRead_proc(struct seq_file *seq, void *v)
{
	seq_printf(seq,"%c,%c\n", ipMulticastFastFwd + '0',needCheckMfc + '0');
	return 0;
}

static int rtl_mCastFastFwd_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_mCastFastFwdRead_proc, NULL);
}

static ssize_t br_mCastFastFwdWrite_proc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *pos)
{
	unsigned int tmp=0; 
	char 		tmpbuf[512];
	char		*strptr;
	char		*tokptr;
	

	if (count < 2) 
		return -EFAULT;

	if (buffer && !copy_from_user(tmpbuf, buffer, count)) 
	{
		tmpbuf[count] = '\0';

		strptr=tmpbuf;

		
		tokptr = strsep(&strptr,",");
		if (tokptr==NULL)
		{
			tmp=simple_strtol(strptr, NULL, 0);
			printk("tmp=%d\n",tmp);
			if(tmp==0)
			{
				ipMulticastFastFwd=0;
			}
			return -EFAULT;
		}
		
		ipMulticastFastFwd = simple_strtol(tokptr, NULL, 0);
		//printk("ipMulticastFastFwd=%d\n",ipMulticastFastFwd);
		if(ipMulticastFastFwd)
		{
			ipMulticastFastFwd=1;
		}

		tokptr = strsep(&strptr,",");
		if (tokptr==NULL)
		{
			return -EFAULT;
		}
		
		needCheckMfc = simple_strtol(tokptr, NULL, 0);

		if(needCheckMfc)
		{
			needCheckMfc=1;
		}

		return count;
	}
	return -EFAULT;
}

static const struct file_operations rtl_mCastFastFwd_fops = {
	.open     = rtl_mCastFastFwd_seq_open,
	.write    = br_mCastFastFwdWrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};

static int br_igmpQueryRead_proc(struct seq_file *seq, void *v)
{
	seq_printf(seq, "%d\n", igmpQueryConfig);
    switch(igmpQueryConfig)
    {
       case 0:
          seq_printf(seq, "Send IGMPQuery is disabled.\n");
          break;
       case 1:
          seq_printf(seq, "Version of IGMP will be dynamically detected! and Current is using V%d\n",IGMPQueryVersion);
          break;
       case 2:
          seq_printf(seq, "Version of IGMP is fixed to V2!\n");
          break;
       case 3:
          seq_printf(seq, "Version of IGMP is fixed to V3!\n");
          break;
       default:
          printk("Error! Should not Go to here!\n");
          break;
    }
	return 0;
}

static int rtl_igmpquery_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_igmpQueryRead_proc, NULL);
}

static ssize_t br_igmpQueryWrite_proc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *pos)
{
    unsigned char tmp; 
    if (count < 2) 
		return -EFAULT;
      
	if (buffer && !copy_from_user(&tmp, buffer, 1)) {
		igmpQueryConfig = tmp - '0';
	if(igmpQueryConfig)
	{
		if(igmpQueryConfig == 2)
			IGMPQueryVersion = 2; 
		else if(igmpQueryConfig == 3)
			IGMPQueryVersion = 3;  
		else if(igmpQueryConfig == 1)
			IGMPQueryVersion = 3;  
		}
		else
		{
			igmpQueryConfig=0;
		}
	    return count;
    }
    return -EFAULT;
}

static const struct file_operations rtl_igmpquery_fops = {
	.open     = rtl_igmpquery_seq_open,
	.write    = br_igmpQueryWrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};

static int igmp_single_open(struct inode *inode, struct file *file)
{
	extern int igmp_show(struct seq_file *s, void *v);
    return(single_open(file, igmp_show, NULL));
}

static const struct file_operations igmp_single_seq_file_operations = {
	.open           = igmp_single_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static int br_igmpProxyRead_proc(struct seq_file *seq, void *v)
{
	seq_printf(seq, "%d\n", IGMPProxyOpened);
	
	return 0;
}

static int rtl_igmpProxy_seq_open(struct inode *inode, struct file *file)
{
	return single_open(file, br_igmpProxyRead_proc, NULL);
}

static ssize_t br_igmpProxyWrite_proc(struct file *file, const char __user *buffer,
		      size_t count, loff_t *pos)
{
	unsigned char chartmp;
	
	if (count > 1) {	//call from shell
  		if (buffer && !copy_from_user(&chartmp, buffer, 1)) {
	    		IGMPProxyOpened = chartmp - '0';
		}
	} else if(count==1){//call from demon(demon direct call br's ioctl)
			//memcpy(&chartmp,buffer,1);
			if(buffer){
				get_user(chartmp,buffer);
				IGMPProxyOpened = chartmp - '0';
			}else
				return -EFAULT;
	}else{
		return -EFAULT;
	}
	return count;
}

static const struct file_operations rtl_igmpProxy_fops = {
	.open     = rtl_igmpProxy_seq_open,
	.write    = br_igmpProxyWrite_proc,
	.read     = seq_read,
	.llseek   = seq_lseek,
	.release  = single_release,
};

int __init rtl_igmpsnoop_init(void) {
	struct rtl_mCastSnoopingGlobalConfig mCastSnoopingGlobalConfig;
	int32 igmpInitFlag=-1;
	
	memset(&mCastSnoopingGlobalConfig, 0, sizeof(struct rtl_mCastSnoopingGlobalConfig));
	mCastSnoopingGlobalConfig.maxGroupNum=256;
	mCastSnoopingGlobalConfig.maxSourceNum=300;
	mCastSnoopingGlobalConfig.hashTableSize=64;
	mCastSnoopingGlobalConfig.groupMemberAgingTime=260;
	mCastSnoopingGlobalConfig.lastMemberAgingTime=2;
	mCastSnoopingGlobalConfig.querierPresentInterval=260;  
	mCastSnoopingGlobalConfig.dvmrpRouterAgingTime=120;
	mCastSnoopingGlobalConfig.mospfRouterAgingTime=120;
	mCastSnoopingGlobalConfig.pimRouterAgingTime=120;
	igmpInitFlag=rtl_initMulticastSnooping(mCastSnoopingGlobalConfig);
	printk("%s-%d: init multicast snooping igmpInitFlag:%d\n",__func__,__LINE__, igmpInitFlag);
	
	procigmp = proc_create_data("br_igmpsnoop", 0600, NULL, &rtl_igmpsnoop_fops, NULL);
	procMCastFastFwd = proc_create_data("br_mCastFastFwd", 0600, NULL, &rtl_mCastFastFwd_fops, NULL);
	procIgmpQuery = proc_create_data("br_igmpquery", 0600, NULL, &rtl_igmpquery_fops, NULL);
	igmp_entry = proc_create_data("igmp", 0600, NULL, &igmp_single_seq_file_operations, NULL);
	procIgmpProxy = proc_create_data("br_igmpProxy", 0600, NULL, &rtl_igmpProxy_fops, NULL);
	#ifdef CONFIG_RTL_MLD_SNOOPING
	rtl_mldsnoop_init();
	#endif 
	
	return 0;
}

void __exit rtl_igmpsnoop_exit(void) {
	if (procigmp) {
		remove_proc_entry("br_igmpsnoop", NULL);
		procigmp = NULL;
	}
	if (procMCastFastFwd) {
		remove_proc_entry("br_mCastFastFwd", NULL);
		procMCastFastFwd = NULL;
	}
	if (procIgmpQuery) {
		remove_proc_entry("br_igmpquery", NULL);
		procIgmpQuery = NULL;
	}
	if (igmp_entry) {
		remove_proc_entry("igmp", NULL);
		igmp_entry = NULL;
	}
	if (procIgmpProxy) {
		remove_proc_entry("br_igmpProxy", NULL);
		procIgmpProxy = NULL;
	}
	#ifdef CONFIG_RTL_MLD_SNOOPING
	if (mldSnoopingProc) {
		remove_proc_entry("br_mldsnoop", NULL);
		mldSnoopingProc = NULL;
	}
	if (procMldQuery) {
		remove_proc_entry("br_mldquery", NULL);
		procMldQuery = NULL;
	}
	if (procMldProxy) {
		remove_proc_entry("br_mldproxy", NULL);
		procMldProxy = NULL;
	}	
	#endif 
}
