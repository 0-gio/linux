#ifndef	RTL_NIC_H
#define	RTL_NIC_H

#include "rtl865x_netif.h"
#include <linux/interrupt.h>
#include <linux/netdevice.h>
/************************************
*	feature enable/disable
*************************************/
#ifdef CONFIG_FAST_FORWARDING
//#define RX_TASKLET	1
//#define TX_TASKLET	1
#define RX_NAPI	1
#else
#define RX_TASKLET	1
#define TX_TASKLET	1
#endif//end of CONFIG_FAST_FORWARDING
#define LINK_TASKLET 1
#define RTL819X_PRIV_IOCTL_ENABLE 1 	/* mark_add */
//#define CONFIG_RTL_PHY_PATCH		1   //Kevin
#define RTK_QUE			1
/*
*#define	CONFIG_RTL_MULTI_LAN_DEV	1
*/

#if defined(CONFIG_POCKET_AP_SUPPORT)
#define	CONFIG_POCKET_ROUTER_SUPPORT
#endif

/************************************
*	const variable defination
*************************************/
#define	RTL_BridgeWANVLANID		4000 /* WAN vid (bridged, default no vlan tag)*/
#define	RTL_WANVLANID			4001 /* WAN vid (routed,   default no vlan tag)*/
#define	RTL_LANVLANID			4002 /* LAN vid  (default no vlan tag) */

#define RTL_EXTPORT_P1		6
#define RTL_EXTPORT_P2		7
#define RTL_EXTPORT_P3		8
#define RTL_RXD_DPEXT1	(0x1<<0)
#define RTL_RXD_DPEXT2	(0x1<<1)
#define RTL_RXD_DPEXT3	(0x1<<2)
#define RTL_TXD_EXTSPA1	1
#define RTL_TXD_EXTSPA2	2
#define RTL_TXD_EXTSPA3	3

//#define NETDEVICE_MAXNUM 6 /* eth0.2~eth0.5 , ptm0 , nas0 */
#define NETDEVICE_MAXNUM 8 /* eth0.2~eth0.5(eth0.6) , ptm0 , nas0, ... */

#if defined(CONFIG_RTL_ETH_PRIV_SKB) || defined(CONFIG_RTL_ETH_PRIV_SKB_ADV)
	#if defined(CONFIG_RTL_819X) || defined(CONFIG_RTL_8676HWNAT)
		#if defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
			#define MAX_ETH_SKB_NUM	(\
				NUM_RX_PKTHDR_DESC \
				+ NUM_RX_PKTHDR_DESC1 \
				+ NUM_RX_PKTHDR_DESC2 \
				+ NUM_RX_PKTHDR_DESC3 \
				+ NUM_RX_PKTHDR_DESC4 \
				+ NUM_RX_PKTHDR_DESC5 \
				+ MAX_PRE_ALLOC_RX_SKB + 128)
		#else
			#define MAX_ETH_SKB_NUM	(\
				NUM_RX_PKTHDR_DESC \
				+ NUM_RX_PKTHDR_DESC1 \
				+ NUM_RX_PKTHDR_DESC2 \
				+ NUM_RX_PKTHDR_DESC3 \
				+ NUM_RX_PKTHDR_DESC4 \
				+ NUM_RX_PKTHDR_DESC5 \
				+ MAX_PRE_ALLOC_RX_SKB + 512)
		#endif
	#else
		#define MAX_ETH_SKB_NUM	(\
			NUM_RX_PKTHDR_DESC \
			+ NUM_RX_PKTHDR_DESC1 \
			+ NUM_RX_PKTHDR_DESC2 \
			+ NUM_RX_PKTHDR_DESC3 \
			+ NUM_RX_PKTHDR_DESC4 \
			+ NUM_RX_PKTHDR_DESC5 \
			+ MAX_PRE_ALLOC_RX_SKB + 256)
	#endif

#ifdef CONFIG_RTL_ETH_PRIV_SKB_ADV
#define SKB_ALIGNED_SIZE        ((sizeof(struct sk_buff) + 0x0f) & ~0x0f)
#define ETH_SKB_BUF_SIZE	(SKB_DATA_ALIGN(CROSS_LAN_MBUF_LEN+sizeof(struct skb_shared_info)+160+NET_SKB_PAD+4))
#else
#define ETH_SKB_BUF_SIZE	(SKB_DATA_ALIGN(CROSS_LAN_MBUF_LEN+sizeof(struct skb_shared_info)+160+NET_SKB_PAD))
#endif//end of CONFIG_RTL_ETH_PRIV_SKB_ADV
#ifdef CONFIG_FAST_FORWARDING
#define ETH_SKB_DATA_LEN	(CROSS_LAN_MBUF_LEN+128+NET_SKB_PAD)
#endif//end of CONFIG_FAST_FORWARDING
#define ETH_MAGIC_CODE		0x38313958 //"819X"
//#define ETH_MAGIC_LEN		4
#endif//end of CONFIG_RTL_ETH_PRIV_SKB || CONFIG_RTL_ETH_PRIV_SKB_ADV

struct re865x_priv
{
	u16			ready;
	u16			addIF;
	u16			devnum;
	u32			sec_count;
	u32			sec;
//#if defined(CONFIG_RTK_VLAN_SUPPORT) || defined (CONFIG_RTL_MULTI_LAN_DEV)
	struct	net_device	*dev[NETDEVICE_MAXNUM];
//#else
//	struct	net_device	*dev[NETIF_NUMBER];
//#endif
#ifdef CONFIG_RTL_STP
	struct	net_device	*stp_port[MAX_RE865X_STP_PORT];
#endif
#if defined(CONFIG_RTL_CUSTOM_PASSTHRU)
	struct	net_device	*pdev;
#endif
	spinlock_t		lock;
	void			*regs;
	struct tasklet_struct	rx_tasklet;
	struct timer_list timer;	/* Media monitoring timer. */
	unsigned long		linkchg;	
};

struct dev_priv {
	u32			id;            /* VLAN id, not vlan index */
	u32			portmask;     /* member port mask */
	u32			portnum;     	/* number of member ports */
	u32			netinit;
	struct net_device	*dev;
	//struct net_device   *dev_prev;
	//struct net_device   *dev_next;
#ifdef RX_TASKLET
	struct tasklet_struct   rx_dsr_tasklet;
#endif

#ifdef TX_TASKLET
	struct tasklet_struct   tx_dsr_tasklet;
#endif

	struct tasklet_struct   link_dsr_tasklet;

#if defined(CONFIG_RTK_VLAN_SUPPORT)
	struct vlan_info	vlan_setting;
#endif

#ifdef CP_VLAN_TAG_USED
	struct vlan_group	*vlgrp;
#endif
	spinlock_t			lock;
	u32			msg_enable;
	u32 			opened;
	u32			irq_owner; //record which dev request IRQ
	struct net_device_stats net_stats;
#if defined(DYNAMIC_ADJUST_TASKLET) || defined(CONFIG_RTL8186_TR) || defined(BR_SHORTCUT) || defined(CONFIG_RTL8196C_REVISION_B) || defined(CONFIG_RTL_8198)
    struct timer_list expire_timer; 
#endif

#ifdef CONFIG_RTL_8676HWNAT
	unsigned int port_member;
#endif
#ifdef CONFIG_PORT_MIRROR
	int			mirror_mode; // 0: 0ff, 1: mirror tx, 2: mirror rx, 3: mirror both
	//struct net_device	*mirred_dev; // traffic in this port(dev) will be mirrored to monitor_dev
	struct net_device	*monitor_dev; // mirred traffic can be monitor in this port(dev)
#endif

};

#ifdef CONFIG_RTL_8676HWNAT
extern int enable_port_mapping;
#endif
//#ifdef CONFIG_RTL_MULTI_ETH_WAN
struct ifvlan
{
	int cmd;
	char enable;
	short vlanIdx;
	short vid;
	char	disable_priority;
	int member;
	int port;
	char txtag;
};
//#endif

#ifdef CONFIG_PORT_MIRROR
struct portmir
{
	/*
	*	0: mirror off;
	*   1: mirror in;
	*   2: mirror out;
	*   3: both direction;
	*/
	int  port_mirror; 
	char mir_dev_name[IFNAMSIZ];
};
#endif


/*	define return value		*/
#define	RTL_RX_PROCESS_RETURN_SUCCESS		0
#define	RTL_RX_PROCESS_RETURN_CONTINUE		-1
#define	RTL_RX_PROCESS_RETURN_BREAK		-2
#define	RTL_RX_PROCESS_RETURN_RETRY		-3


#if defined (CONFIG_RTL_UNKOWN_UNICAST_CONTROL)
#define	RTL_MAC_RECORD_NUM		4	/* Must be 2's orders */
#define	RTL_MAC_THRESHOLD		128	/* threshold for block unkown unicast */
#define	RTL_MAC_TIMEOUT			10*HZ	/* unkown unicast restriction time */
#define	RTL_MAC_REFILL_TOKEN		25000	/* per second refill token number */
typedef	struct __rtlMacRecord
{
	uint8		enable;
	uint8		cnt;
	uint8		mac[ETHER_ADDR_LEN];
	struct timer_list	timer;
}	rtlMacRecord;
#endif

#if defined(RTL819X_PRIV_IOCTL_ENABLE)
#define RTL819X_IOCTL_READ_PORT_STATUS			(SIOCDEVPRIVATE + 0x01)	
#define RTL819X_IOCTL_READ_PORT_STATS	              (SIOCDEVPRIVATE + 0x02)	
#define RTL819X_IOCTL_HWNAT						(SIOCDEVPRIVATE + 0x03)

enum HWNAT_IOCTL_QOS_QUEUE_ACTION {
	QDISC_ENABLE,
	QDISC_DISABLE,
};

struct rtl867x_hwnat_qos_queue {
	uint32			action;
	uint32			sp_num;
	uint32			wrr_num;
	uint32			ceil[4];
	uint32			weight[4];
	uint32			default_queue;
};

enum HWNAT_IOCTL_QOS_CMD_TYPE{
	OUTPUTQ_CMD,
	QOSRULE_CMD,
	OUTPUTQ_BWCTL_CMD,
};

enum HWNAT_IOCTL_ITF_CMD_TYPE{
	Get_ShapingRate_CMD,
	Get_ShapingBurstSize_CMD,
	Set_ShapingRate_CMD,
	Set_ShapingBurstSize_CMD,
};

#include <net/rtl/rtl867x_hwnat_qosrule.h>
struct hwnat_ioctl_qos_cmd{
	unsigned type;
	union{
		struct
		{
			struct rtl867x_hwnat_qos_rule 	qos_rule_pattern;
			unsigned int 						qos_rule_queue_index;
			/* ysleu@20140403: Support Traffic Classification */
#if defined(CONFIG_RTL8685) || defined(CONFIG_RTL8685S) || defined(CONFIG_RTL8685SB)
			unsigned int						qos_rule_vid;
#endif
			unsigned int 						qos_rule_remark_8021p;
			unsigned int 						qos_rule_remark_dscp;
		}qos_rule;		
		struct rtl867x_hwnat_qos_queue qos_queue;
	} u;
	unsigned int	qos_total_bandwidth;
};

struct hwnat_ioctl_itf_cmd{
     unsigned type;
     char ifname[IFNAMSIZ];
     union{
          int ShapingRate;
          unsigned int ShapingBurstSize;
     } u;
};

struct rtl865x_hwnat_extip{
	char *name;
	char action;
	uint32 ip;
};

enum HWNAT_IOCTL_EXTIP_CMD_TYPE{
	ADD_EXTIP_CMD,
	DEL_EXTIP_CMD
};

struct hwnat_ioctl_extip_cmd{
	struct rtl865x_hwnat_extip extip_rule;
};

enum HWNAT_ACCESS_TYPE{
	HWNAT_IOCTL_QOS_TYPE,
	HWNAT_IOCTL_EXTIP_TYPE,
	HWNAT_IOCTL_ITF_TYPE 
};

typedef struct _hwnat_ioctl_cmd{
	unsigned int type;//access table type
	void *data;
}hwnat_ioctl_cmd;

struct lan_port_status {
    unsigned char link;
    unsigned char speed;
    unsigned char duplex;
    unsigned char nway;    	
}; 

struct port_statistics  {
#if defined(CONFIG_REMOTE_ADSL_PHY) && defined(CONFIG_RTL8685SB)/*For 8685SB Remote PHY. RX bytes is 64 bit long counter*/
	uint32_t port_num;
	uint64_t rx_bytes;
#else
	unsigned int  rx_bytes;
#endif
 	unsigned int  rx_unipkts;		
       unsigned int  rx_mulpkts;			
	unsigned int  rx_bropkts;		
 	unsigned int  rx_discard;		
       unsigned int  rx_error;	
#if defined(CONFIG_REMOTE_ADSL_PHY) && defined(CONFIG_RTL8685SB)/*For 8685SB Remote PHY. RX bytes is 64 bit long counter*/
	uint64_t tx_bytes;
#else
	unsigned int  tx_bytes;
#endif
 	unsigned int  tx_unipkts;		
       unsigned int  tx_mulpkts;			
	unsigned int  tx_bropkts;		
 	unsigned int  tx_discard;		
       unsigned int  tx_error;			   
};
#endif

#if defined(CONFIG_RTK_VLAN_SUPPORT) || defined (CONFIG_RTL_MULTI_LAN_DEV)
#define	RTL_LANVLANID_1		9
#define	RTL_LANVLANID_2		10
#define	RTL_LANVLANID_3		11
#define	RTL_LANVLANID_4		12
#define RTL_LANVLANID_5		13
#endif
#define	RTL_PPTPL2TP_VLANID	999

//flowing name in protocol stack DO NOT duplicate
#define RTL_PS_BR0_DEV_NAME RTL_BR_NAME
#define RTL_PS_WLAN_NAME	RTL_WLAN_NAME
#ifdef CONFIG_RTL_ALIASNAME
#define RTL_PS_ETH_NAME	ALIASNAME_ETH
#define RTL_PS_PPP_NAME	ALIASNAME_PPP
#else
#define RTL_PS_ETH_NAME	"eth"
#define RTL_PS_PPP_NAME	"ppp"

#endif
#define RTL_PS_LAN_P0_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_ETH_NAME,0)
#define RTL_PS_WAN0_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_ETH_NAME,1)
#define RTL_PS_WAN1_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_ETH_NAME,2)
#define RTL_PS_PPP0_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_PPP_NAME,0)
#define RTL_PS_PPP1_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_PPP_NAME,1)
#define RTL_PS_WLAN0_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_WLAN_NAME,0)
#define RTL_PS_WLAN1_DEV_NAME RTL_DEV_NAME_NUM(RTL_PS_WLAN_NAME,1)

#if defined(CONFIG_RTL_PUBLIC_SSID)
#ifdef CONFIG_RTL_ALIASNAME
#define RTL_LAN_DEVICE_NAME ALIASNAME_BR0
#define RTL_GW_WAN_DEVICE_NAME RTL_DEV_NAME_NUM(ALIASNAME_BR,1)
#define RTL_WISP_WAN_DEVICE_NAME ALIASNAME_WLAN0
#define RTL_BR_WAN_DEVICE_NAME ALIASNAME_BR0

#else
#define RTL_LAN_DEVICE_NAME "br0"
#define RTL_GW_WAN_DEVICE_NAME "br1"
#define RTL_WISP_WAN_DEVICE_NAME "wlan0"
#define RTL_BR_WAN_DEVICE_NAME "br0"
#endif
#endif

//Used by fastpath mac-based qos under IMPROVE_QOS 
#define QOS_LAN_DEV_NAME RTL_PS_BR0_DEV_NAME

#ifdef CONFIG_RTL_LAYERED_DRIVER
struct rtl865x_vlanConfig {
	uint8 			ifname[IFNAMSIZ];
	uint8			isWan;
	uint16			if_type;
	uint16			vid;
	uint16			fid;

	/* 
		For WAN port (isWan=1): 	"memPort" is NOT the vlan's mbr , it means the port-binding members of this WAN
		For LAN port (isWan=0): 	"memPort" means the switch phyport mapping
	*/
	uint32			memPort; 
	uint32			untagSet;
	
	uint32			mtu;
	ether_addr_t		mac;
	uint8			is_slave;
	uint8			protocol; /* 0: pppoe, 1: ipoe, 2: bridge */
};
#define RTL865X_CONFIG_END					{ "", 0, 0, 0, 0, 0, 0, 0, {{0}}, 0 }

#define GATEWAY_MODE				0
#define BRIDGE_MODE				1
#define WISP_MODE					2
//#define MULTIPLE_VLAN_BRIDGE_MODE 3
//#define MULTIPLE_VLAN_WISP_MODE 4
#define CONFIG_CHECK(expr) do {\
	if(((int32)expr)!=SUCCESS){\
		rtlglue_printf("Error >>> %s:%d failed !\n", __FUNCTION__,__LINE__);\
			return FAILED;\
	}\
}while(0)

#define INIT_CHECK(expr) do {\
	if(((int32)expr)!=SUCCESS){\
		rtlglue_printf("Error >>> %s:%d failed !\n", __FUNCTION__,__LINE__);\
			return FAILED;\
	}\
}while(0)
#endif

typedef struct _ps_drv_netif_mapping_s
{
	uint32 valid:1, //entry enable?
		flags;	//reserverd
	struct net_device *ps_netif; //linux ps network interface
	char drvName[IFNAMSIZ];//netif name in driver
	
}ps_drv_netif_mapping_t;

int32 rtl865x_changeOpMode(int mode,int allLan);
struct net_device* re865x_get_netdev_by_name(const char* name);
//#ifdef CONFIG_RTL_MULTI_ETH_WAN
//int32 rtl865x_updateNetifForPortmapping(void);
//#endif
#ifdef CONFIG_RTL_8676HWNAT
int rtl_set_wanport_vlanconfig(char *ifname, int proto, int vid, int napt /*, unsigned char *addr*/);
int rtl_set_wanport_portmapping(char *ifname,unsigned int member);
int rtl865x_unregisterDev(char *ifname);
int rtl865x_setNetifMacAddr(char *ifname, unsigned char *addr);
#endif
int32 rtl865x_getLANpvid(char* lan_netifname);

#if defined(CONFIG_RTL_ETH_PRIV_SKB)
int is_rtl865x_eth_priv_buf(unsigned char *head);
void free_rtl865x_eth_priv_buf(unsigned char *head);
#endif
#if defined(CONFIG_RTL_CUSTOM_PASSTHRU)
extern int __init rtl8651_customPassthru_init(void);
int32 rtl8651_initStormCtrl(void);
#endif

ps_drv_netif_mapping_t* rtl_get_ps_drv_netif_mapping_by_psdev(struct net_device *dev);

#if defined(CONFIG_RTK_VLAN_SUPPORT) && defined(CONFIG_RTK_VLAN_FOR_CABLE_MODEM)
extern struct net_device* get_dev_by_vid(int vid);
#endif
#if defined(BR_SHORTCUT)
extern struct net_device *get_shortcut_dev(unsigned char *da);
#endif

#if defined (CONFIG_RTL_IGMP_SNOOPING) && defined(CONFIG_RTL_HW_L2_ONLY)
int rtl865x_addAclForIGMPSnooping(void);
int rtl865x_removeAclForIGMPSnooping(void);
#endif

#if defined (CONFIG_RTL_HARDWARE_MULTICAST)
unsigned int re865x_get_phyportmask_by_name(const char* name);
#endif


//#define CONFIG_RTL_NIC_HWSTATS

#endif
