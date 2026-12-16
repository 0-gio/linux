/* re8670.c: A Linux Ethernet driver for the RealTek 8670 chips. */
/*
   Copyright 2001,2002 Jeff Garzik <jgarzik@mandrakesoft.com>

   Copyright (C) 2001, 2002 David S. Miller (davem@redhat.com) [tg3.c]
   Copyright (C) 2000, 2001 David S. Miller (davem@redhat.com) [sungem.c]
   Copyright 2001 Manfred Spraul				    [natsemi.c]
   Copyright 1999-2001 by Donald Becker.			    [natsemi.c]
   Written 1997-2001 by Donald Becker.			    [8139too.c]
   Copyright 1998-2001 by Jes Sorensen, <jes@trained-monkey.org>. [acenic.c]

   This software may be used and distributed according to the terms of
   the GNU General Public License (GPL), incorporated herein by reference.
   Drivers based on or derived from this code fall under the GPL and must
   retain the authorship, copyright and license notice.  This file is not
   a complete program and may only be used when the entire operating
   system is licensed under the GPL.

   See the file COPYING in this distribution for more information.

   TODO, in rough priority order:
 * dev->tx_timeout
 * LinkChg interrupt
 * Support forcing media type with a module parameter,
 like dl2k.c/sundance.c
 * Implement PCI suspend/resume
 * Constants (module parms?) for Rx work limit
 * support 64-bit PCI DMA
 * Complete reset on PciErr
 * Consider Rx interrupt mitigation using TimerIntr
 * Implement 8139C+ statistics dump; maybe not...
 h/w stats can be reset only by software reset
 * Tx checksumming
 * Handle netif_rx return value
 * ETHTOOL_GREGS, ETHTOOL_[GS]WOL,
 * Investigate using skb->priority with h/w VLAN priority
 * Investigate using High Priority Tx Queue with skb->priority
 * Adjust Rx FIFO threshold and Max Rx DMA burst on Rx FIFO error
 * Adjust Tx FIFO threshold and Max Tx DMA burst on Tx FIFO error
 * Implement Tx software interrupt mitigation via
 Tx descriptor bit
 * The real minimum of CP_MIN_MTU is 4 bytes.  However,
 for this to be supported, one must(?) turn on packet padding.

*/

#define DRV_NAME		"RTL9600"
#define DRV_VERSION		"1.0.0"
#define DRV_RELDATE		"Oct 17, 2015"
#ifdef CONFIG_DUALBAND_CONCURRENT
#define DRV_DUALBAND	"Dual Band Enable"
#else
#define DRV_DUALBAND	"Dual Band Disable"
#endif


//#include <linux/config.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/compiler.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/init.h>
#include <linux/pci.h>
#include <linux/delay.h>
#include <linux/ethtool.h>
#include <linux/mii.h>
#include <linux/in.h>
#include <linux/if_vlan.h>
#include <linux/crc32.h>
#include <asm/io.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <net/xfrm.h>
#include <linux/proc_fs.h>
#include <linux/workqueue.h>

#ifdef CONFIG_RTL8672	//shlee 2.6
//#ifndef CONFIG_APOLLO_ROMEDRIVER
#include <bspchip.h>
//#endif
#include <linux/version.h>
#endif
#ifdef CONFIG_RTL865X_ETH_PRIV_SKB
#include "re_privskb.h"
#include "re_privskb_rg.h"
#endif
#ifdef CONFIG_RTL865X_ETH_PRIV_SKB_ADV
#include "re_privskb_adv.h"
#include "brg_shortcut.h"
#endif

//#include "../../ethctl_implement.h"
#include "re8686_rtl9602c.h"

#undef __IRAM_NIC
#define __IRAM_NIC __attribute__ ((__section__(".iram-fwd")))

#ifdef CONFIG_RTK_HOST_SPEEDUP
#include "../../net/ipv4/ip_speedup.h"
#include <net/tcp.h>
#endif

#define SMBSHORTCUT
#ifdef SMBSHORTCUT
unsigned int smbserverip = 0xc0a80101;
unsigned char smbscflag = 0x1;
#endif

#ifdef CONFIG_RTL8686_SWITCH
//#include "rtl86900/sdk/include/dal/apollo/raw/apollo_raw_port.h"
#include <rtk/l2.h>
#include <dal/apollomp/dal_apollomp_l2.h>
#include <rtk/switch.h>
#include <rtk/acl.h>
#include <rtk/trap.h>
#include <rtk/gponv2.h>

#include <common/type.h>
#include <rtk/intr.h>
#include <module/intr_bcaster/intr_bcaster.h>
#endif

#define WITH_NAPI		""

static char version[] = KERN_INFO DRV_NAME " Ethernet driver v" DRV_VERSION " (" DRV_RELDATE ")["DRV_DUALBAND"]" WITH_NAPI "\n";

MODULE_AUTHOR("Krammer Liu <krammer@realtek.comw>");
MODULE_DESCRIPTION("RealTek RTL-8686 series 10/100/1000 Ethernet driver");
MODULE_LICENSE("GPL");

/* Maximum number of multicast addresses to filter (vs. Rx-all-multicast).
   The RTL chips use a 64 element hash table based on the Ethernet CRC.  */
static int multicast_filter_limit = 32;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 9)	//shlee 2.6
module_param(multicast_filter_limit, int, S_IRUGO|S_IWUSR);
#else
MODULE_PARM (multicast_filter_limit, "i");
#endif
MODULE_PARM_DESC (multicast_filter_limit, "8686 maximum number of filtered multicast addresses");

#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
static unsigned int	SWITCH_MODE	= RTL8686_Switch_Mode_Normal;
#endif
#endif

#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)	
extern int vwlan_open(struct net_device *dev);
extern int vwlan_close(struct net_device *dev);
extern int vwlan_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd);
extern int vwlan_set_hwaddr(struct net_device *dev, void *addr);
#endif

#if defined(CONFIG_APOLLO_ROMEDRIVER) || defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK)
int re8670_start_xmit_check(struct sk_buff *skb, struct net_device *dev);
#endif
/*static*/ int re8670_start_xmit (struct sk_buff *skb, struct net_device *dev);

/* Jonah + for FASTROUTE */
struct net_device *eth_net_dev;
struct tasklet_struct *eth_rx_tasklets=NULL;

#define PFX			DRV_NAME ": "
#define CP_DEF_MSG_ENABLE	(NETIF_MSG_DRV		| \
		NETIF_MSG_PROBE 	| \
		NETIF_MSG_LINK)
#define CP_REGS_SIZE		(0xff + 1)

#define DESC_ALIGN		0x100
#define UNCACHE_MASK		0xa0000000
/*add 1 desc for dummy desc : we will allocate one more desc even if the RING_SIZE is 0, 
this can let the ring which we disable has a dummy desc in its FDP, RD says our NIC need this...*/
#define RE8670_RXRING_BYTES(RING_SIZE)	( (sizeof(struct dma_rx_desc) * (RING_SIZE+1)) + DESC_ALIGN)
#define RE8670_TXRING_BYTES(RING_SIZE)	( (sizeof(struct dma_tx_desc) * (RING_SIZE+1)) + DESC_ALIGN)

#define NEXT_TX(N,RING_SIZE)		(((N) + 1) & (RING_SIZE - 1))
#define NEXT_RX(N,RING_SIZE)		(((N) + 1) & (RING_SIZE - 1))

#define NOT_IN_BITMAP(map, num) (!((map)&(1<<(num))))

static inline int idx_sw2hw(int ring_num) {
	return (MAX_TXRING_NUM-1)-ring_num;
}

#define BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(n)                  \
   BUILD_BUG_ON((((n) & ((n) - 1)) != 0))

static inline void check_ring_size(void){
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING1_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING2_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING3_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING4_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING5_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_RX_RING6_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_TX_RING1_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_TX_RING2_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_TX_RING3_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_TX_RING4_SIZE);
	BUILD_BUG_ON_NOT_POWER_OF_2_OR_0(RE8670_TX_RING5_SIZE);
}

#define TX_HQBUFFS_AVAIL(CP,ring_num)					\
		(((CP)->tx_Mhqtail[ring_num] - (CP)->tx_Mhqhead[ring_num] + (CP)->re8670_tx_ring_size[ring_num] - 1)&((CP)->re8670_tx_ring_size[ring_num] - 1))		

#define RX_HQBUFFS_EMPTY(CP,ring_num)					\
		(!ring_num ? ((CP)->rx_Mtail[ring_num] == RTL_R16(RxCDO)) : ((CP)->rx_Mtail[ring_num] == RTL_R16(RxCDO2+(ADDR_OFFSET*(ring_num-1)))))

static struct re_private re_private_data;

#define DEV2CP(dev)  (((struct re_dev_private*)netdev_priv(dev))->pCp)
#define DEVPRIV(dev)  ((struct re_dev_private*)netdev_priv(dev))
#define VTAG2DESC(d) (((((d) & 0x00ff)<<8) | (((d) & 0xff00)>>8)) & 0x0000ffff)
/*warning! +1 for smux.................................................*/
#define VTAG2VLANTCI(v) (( (((v) & 0xff00)>>8) | (((v) & 0x00ff)<<8) ) + 1) 

static void __re8670_set_rx_mode (struct net_device *dev);
static void re8670_tx (struct re_private *cp,int ring_num);

static void re8670_clean_rings (struct re_private *cp);
static void re8670_tx_timeout (struct net_device *dev);
static int change_dev_port_mapping(int port_num ,char* name);

extern unsigned int SOC_ID;
unsigned int PON_PORT = APOLLO_PON_PORT;/*use 6266's config to be default*/

#ifdef CONFIG_RG_SIMPLE_PROTOCOL_STACK
static struct rtl8686_dev_table_entry rtl8686_dev_table[] = {
	//ifname, ifflag, vid, phyPort, dev_instant
	{"eth",		RTL8686_ELAN, 0, CPU_PORT, NULL},//root dev eth0 must be first
	{"eth0.2",	RTL8686_ELAN, 0, LAN_PORT1, NULL},
	{"eth0.3",	RTL8686_ELAN, 0, LAN_PORT2, NULL},
	{"eth",		RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},		// 1
	{"eth", 	RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},		// 2
	{"eth", 	RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},		// 3
	{"eth", 	RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},		// 4
	{"wan", 	RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},		//represent as WAN interface for port mapping 
};
#else
/*Krammer: this table will re-map after port_relate_setting if is 0371*/
#ifdef CONFIG_DUALBAND_CONCURRENT
static int wlan1_dev_idx=7;
static int vwlan_dev_idx=8;
static unsigned char src_mac[ETH_ALEN];
#endif

static struct rtl8686_dev_table_entry rtl8686_dev_table[] = {	
	//ifname, ifflag, vid, phyPort, dev_instant
	{"eth",		RTL8686_ELAN, 0, CPU_PORT, NULL},//root dev eth0 must be first
	{"eth0.2",	RTL8686_ELAN, 0, LAN_PORT1, NULL},
	{"eth0.3",	RTL8686_ELAN, 0, LAN_PORT2, NULL},
	{"nas",		RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},
	{"pon",		RTL8686_WAN, 0, APOLLO_PON_PORT, NULL},
#ifdef CONFIG_DUALBAND_CONCURRENT
	{"wlan1",	RTL8686_WLAN, 0, CPU_PORT, NULL}, //must modify wlan1_dev_idx
	{"vwlan",	RTL8686_WLAN, 0, CPU_PORT, NULL}, //must modify vwlan_dev_idx
#ifdef CONFIG_RTL_VAP_SUPPORT
	{"wlan1-vap0",	RTL8686_SVAP, 0, CPU_PORT, NULL},
	{"wlan1-vap1",	RTL8686_SVAP, 0, CPU_PORT, NULL},
	{"wlan1-vap2",	RTL8686_SVAP, 0, CPU_PORT, NULL},
	{"wlan1-vap3",	RTL8686_SVAP, 0, CPU_PORT, NULL},
#endif
#ifdef CONFIG_RTL_REPEATER_MODE_SUPPORT
	{"wlan1-vxd",	RTL8686_WLAN, 0, CPU_PORT, NULL},
#endif
#ifdef CONFIG_RTL_WDS_SUPPORT
	{"wlan1-wds0",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds1",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds2",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds3",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds4",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds5",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds6",	RTL8686_WLAN, 0, CPU_PORT, NULL},
	{"wlan1-wds7",	RTL8686_WLAN, 0, CPU_PORT, NULL},
#endif
#endif
};
#endif

#ifdef RX_MRING_INT_SPLIT/*plz add into both define and not define area*/
#define en_rx_mring_int_split() RTL_W32(CONFIG_REG, (RTL_R32(CONFIG_REG) | En_int_split))
#ifdef CONFIG_DUALBAND_CONCURRENT
//#define set_rring_route() RTL_W32(RRING_ROUTING1, 0x65442100);
#define MASTER_GMAC_PRI_TO_RING ((0x33222111&(~(0xf<<(CONFIG_DEFAULT_TO_SLAVE_GMAC_PRI<<2))))|(4<<(CONFIG_DEFAULT_TO_SLAVE_GMAC_PRI<<2)))
#define SLAVE_GMAC_PRI_TO_RING (0x66555444)
#define set_rring_route() {RTL_W32(RRING_ROUTING1, MASTER_GMAC_PRI_TO_RING);RTL_W32(RRING_ROUTING2, MASTER_GMAC_PRI_TO_RING);RTL_W32(RRING_ROUTING3, SLAVE_GMAC_PRI_TO_RING);RTL_W32(RRING_ROUTING4, MASTER_GMAC_PRI_TO_RING);RTL_W32(RRING_ROUTING5, MASTER_GMAC_PRI_TO_RING);RTL_W32(RRING_ROUTING6, MASTER_GMAC_PRI_TO_RING);}
#else
#define set_rring_route() RTL_W32(RRING_ROUTING1, 0x65432100);
#endif

#define retrive_isr1_status() RTL_R32(ISR1)
#define assigne_cpisr_status(x, y) (x) = (y)
#define assigne_cpisr1_status(x, y) (x) = (y)
#define gather_rx_isr(x,y) (x) = (x)|(!!(y & 0x3f))
#define CLEAR_ISR1(x) RTL_W32(ISR1, (x))
#define MASK_IMR0_RXALL() RTL_R32(IMR0)&=~(RX_MULTIRING_BITMAP)
#define UNMASK_IMR0_RXALL() RTL_R32(IMR0)|=(RX_MULTIRING_BITMAP)
#else
#define en_rx_mring_int_split()
#define set_rring_route()
#define retrive_isr1_status() 0
#define assigne_cpisr_status(x, y)
#define assigne_cpisr1_status(x, y)
#define gather_rx_isr(x, y)
#define CLEAR_ISR1(x) 
#define MASK_IMR0_RXALL()
#define UNMASK_IMR0_RXALL()
#endif

#ifdef CONFIG_RTL8686_SWITCH
struct netif_carrier_dev_mapping
{
	unsigned char 	ifname[IFNAMSIZ];
	struct net_device *phy_dev;
	unsigned char status; // 0 : disable , 1 : enable
	int linkchangetimes;
};

// global variable for link change interrupt device mapping

struct netif_carrier_dev_mapping LCDev_mapping[CPU_PORT];

static void gmacintr_notifier_link_change(intrBcasterMsg_t	*pMsgData)
{
/*
    printk("intrType	= %d\n", pMsgData->intrType);
    printk("intrSubType	= %u\n", pMsgData->intrSubType);
    printk("intrBitMask	= %u\n", pMsgData->intrBitMask);
    printk("intrStatus	= %d\n", pMsgData->intrStatus);
*/
	if(!IS_LAN_PORT(pMsgData->intrBitMask))
		return;
	
	if(pMsgData->intrType == MSG_TYPE_LINK_CHANGE) // Link Change Interrupt
	{
		if(pMsgData->intrBitMask < CPU_PORT && pMsgData->intrBitMask >= 0)
		{
			if(pMsgData->intrSubType == 1 && LCDev_mapping[pMsgData->intrBitMask].status == 0) // Link Up
			{
				if (!netif_carrier_ok(LCDev_mapping[pMsgData->intrBitMask].phy_dev))
				{
					netif_carrier_on(LCDev_mapping[pMsgData->intrBitMask].phy_dev);
				}
				LCDev_mapping[pMsgData->intrBitMask].status = 1;
				LCDev_mapping[pMsgData->intrBitMask].linkchangetimes++;
			}
			else if (pMsgData->intrSubType == 2 && LCDev_mapping[pMsgData->intrBitMask].status == 1) //Link Down 
			{
				if (netif_carrier_ok(LCDev_mapping[pMsgData->intrBitMask].phy_dev))
				{
					netif_carrier_off(LCDev_mapping[pMsgData->intrBitMask].phy_dev);
				}
				LCDev_mapping[pMsgData->intrBitMask].status = 0;
				LCDev_mapping[pMsgData->intrBitMask].linkchangetimes++;
			}
			else printk("something error ?!\n");
		}
	}
}
// Handle Link Change Interrupt for Netlink 
static intrBcasterNotifier_t GMAClinkChangeNotifier = {
    .notifyType = MSG_TYPE_LINK_CHANGE,
    .notifierCb = gmacintr_notifier_link_change,
};

static void gmacintr_notifier_onu_state_change(intrBcasterMsg_t	*pMsgData)
{
/*
    printk("intrType	= %d\n", pMsgData->intrType);
    printk("intrSubType	= %u\n", pMsgData->intrSubType);
    printk("intrBitMask	= %u\n", pMsgData->intrBitMask);
    printk("intrStatus	= %d\n", pMsgData->intrStatus);
*/
	if(!IS_PON_PORT(pMsgData->intrBitMask))
		return;
	
	if(pMsgData->intrType == MSG_TYPE_ONU_STATE) // ONU state Change event
	{
		if(pMsgData->intrBitMask < CPU_PORT && pMsgData->intrBitMask >= 0)
		{
			if(pMsgData->intrSubType == GPON_STATE_O5 && LCDev_mapping[pMsgData->intrBitMask].status == 0) // Link Up
			{
				if (!netif_carrier_ok(LCDev_mapping[pMsgData->intrBitMask].phy_dev))
				{
					netif_carrier_on(LCDev_mapping[pMsgData->intrBitMask].phy_dev);
				}
				LCDev_mapping[pMsgData->intrBitMask].status = 1;
			}
			else if (pMsgData->intrSubType != GPON_STATE_O5 && LCDev_mapping[pMsgData->intrBitMask].status == 1) //Link Down 
			{
				if (netif_carrier_ok(LCDev_mapping[pMsgData->intrBitMask].phy_dev))
				{
					netif_carrier_off(LCDev_mapping[pMsgData->intrBitMask].phy_dev);
				}
				LCDev_mapping[pMsgData->intrBitMask].status = 0;
			}			
		}
	}
}
// Handle Link Change Interrupt for Netlink 
static intrBcasterNotifier_t GMAConuStateChangeNotifier = {
    .notifyType = MSG_TYPE_ONU_STATE,
    .notifierCb = gmacintr_notifier_onu_state_change,
};
#endif

static int re8686_set_mac_addr(struct net_device *dev, void *addr_p)
{
	struct sockaddr *addr = addr_p;

	if (netif_running(dev))
                return -EBUSY;

        if (!is_valid_ether_addr(addr->sa_data))
        	return -EADDRNOTAVAIL;

	memcpy(dev->dev_addr, addr->sa_data, dev->addr_len);
	RTL_W32(IDR0 , (dev->dev_addr[0] << 24) | (dev->dev_addr[1] << 16) | 
			(dev->dev_addr[2] << 8) | (dev->dev_addr[3] << 0));
	RTL_W32(IDR4 , (dev->dev_addr[4] << 24) | (dev->dev_addr[5] << 16));


        return 0;
}

static int re8670_set_tx_jumbo(u8 enabled)
{
	if(enabled)
	{
		RTL_W32(TCR, RTL_R32(TCR)|(1<<15));
		RTL_W32(IO_CMD, RTL_R32(IO_CMD)|(1<<28));
		RTL_W32(CONFIG_REG, RTL_R32(CONFIG_REG)|(1<<16));
	}
	else
	{
		RTL_W32(TCR, RTL_R32(TCR)&~(1<<15));
		RTL_W32(IO_CMD, RTL_R32(IO_CMD)&~(1<<28));
		RTL_W32(CONFIG_REG, RTL_R32(CONFIG_REG)&~(1<<16));
	}

	return 0;
}

#ifdef CONFIG_REALTEK_HW_LSO
static int re8670_set_mtu(struct net_device *dev, int new_mtu)
{
	//printk("%s-%d: dev=%s new_mtu=%d\n", __func__, __LINE__, dev->name, new_mtu);
	
	if (new_mtu < 68 || new_mtu > RE8686_ETH_DATA_LEN)
	{
		return -EINVAL;
	}

	dev->mtu = new_mtu;
	return 0;
}

static int re8670_init_mtu(void)
{
	unsigned int totalDev = TOTAL_RTL8686_DEV_NUM;
	int i;
	
	for(i=0;i<totalDev;i++)
	{
		re8670_set_mtu(rtl8686_dev_table[i].dev_instant, CP_LS_MTU);
	}

	return 0;
}

static int re8670_get_mtu(struct sk_buff *skb, struct re_private *cp)
{
	int mtu;

	if (skb->protocol == htons(ETH_P_IPV6))
		return 0;

	if(skb_is_gso(skb))
	{
		mtu = skb->dev->mtu;
		
		if (mtu > RE8670_MAX_ETH_FRAME_SIZE)
		{
			mtu = RE8670_MAX_ETH_FRAME_SIZE;
		}
		
		TX_TRACE(cp->debug_enable, cp->debug_times, "mtu=%d\n", mtu);
		return mtu;
	}
	else if (skb_shinfo(skb)->nr_frags)
	{
		mtu = skb->dev->mtu;
		
		if (mtu > RE8670_MAX_ETH_FRAME_SIZE)
		{
			mtu = RE8670_MAX_ETH_FRAME_SIZE;
		}

		TX_TRACE(cp->debug_enable, cp->debug_times, "mtu=%d\n", mtu);
		return mtu;
	}
	else
		return 0;
}
#endif

static inline u16 read_isr_status(struct re_private *cp){
	u16 isr_status = (RTL_R16(ISR) & RX_ALL);

	/*rx mring split int*/
	assigne_cpisr_status(cp->isr_status, isr_status);
	assigne_cpisr1_status(cp->isr1_status, (retrive_isr1_status() & RX_MULTIRING_BITMAP));
	gather_rx_isr(isr_status, cp->isr1_status);
	return isr_status;
}

static inline void mask_rx_int(void){
	RTL_R16(IMR)&=(u16)(~RX_ALL);
	MASK_IMR0_RXALL();
}

static inline void unmask_rx_int(void){
	UNMASK_IMR0_RXALL();
	RTL_R16(IMR)|=(u16)(RX_ALL);//we still open imr when rx_work==0 for a quickly schedule
}

static inline void clear_isr(struct re_private *cp, u16 status){
	RTL_W16(ISR,status);
#ifdef RX_MRING_INT_SPLIT
	CLEAR_ISR1((cp->isr1_status&~(cp->rx_multiring_bitmap)));
#else
	CLEAR_ISR1(cp->isr1_status);
#endif
}

void memDump(void *start, u32 size, char *strHeader, char format)
{
	int row, column, index, index2, max;
//	uint32 buffer[5];
	u8 *buf, *line, ascii[17];
	char empty = '.';

	if(!start ||(size==0))
		return;
	line = (u8*)start;

	/*
	16 bytes per line
	*/
	if (strHeader)
		printk("%s", strHeader);
	column = size % 16;
	row = (size / 16) + 1;
	for (index = 0; index < row; index++, line += 16) 
	{
		buf = line;

		memset (ascii, 0, 17);

		max = (index == row - 1) ? column : 16;
		if ( max==0 ) break; /* If we need not dump this line, break it. */

		if(format & RTL8686_MEM_DUMP_FORMAT_ADDR)
			printk("\n%08x ", (u32) line);
		else
			printk("\n ");
		
		//Hex
		if(format & RTL8686_MEM_DUMP_FORMAT_HEX)
		{
			for (index2 = 0; index2 < max; index2++)
			{
				if (index2 == 8)
					printk("  ");
				printk("%02x ", (u8) buf[index2]);
				ascii[index2] = (((u8) buf[index2] < 32) || ((u8) buf[index2] >= 128)) ? empty : buf[index2];
			}

			if (max != 16)
			{
				if (max < 8)
					printk("  ");
				for (index2 = 16 - max; index2 > 0; index2--)
					printk("   ");
			}
		}
		else
		{
			for (index2 = 0; index2 < max; index2++)
			{
				ascii[index2] = (((u8) buf[index2] < 32) || ((u8) buf[index2] >= 128)) ? empty : buf[index2];
			}
		}

		//ASCII
		if(format & RTL8686_MEM_DUMP_FORMAT_TEXT)
			printk("  %s", ascii);
	}
	printk("\n");
	return;
}

#undef ETH_DBG
#define ETH_DBG
#ifdef ETH_DBG
static void skb_debug(const struct sk_buff *skb, int enable, int times, int flag)
{
#define NUM2PRINT 1518
	if (unlikely(times && (enable&flag))) {
		if (flag == RTL8686_SKB_RX)
			printk("\nI: ");
		else
			printk("\nO: ");
		printk("eth len = %d eth name %s", skb->len,skb->dev?skb->dev->name:"");
		memDump(skb->data, (skb->len > NUM2PRINT)?NUM2PRINT : skb->len, "", RTL8686_MEM_DUMP_FORMAT_ALL);
		if(skb->len > NUM2PRINT){
			printk("........");
		}
		printk("\n");
	}
}
//int32 dump_hs (void);
//int32 dump_lut_table (void);

static void rxinfo_debug(struct re_private *cp, struct rx_info *pRxInfo, int ring_num)
{
	if (unlikely(cp->debug_times && (cp->debug_enable&RTL8686_RXINFO))) {
		printk("rxInfo[ring%d]:\n", ring_num);
		printk("opts1\t= 0x%08x Own=%d EOR=%d FS=%d LS=%d RCDF=%d L3R=%d ORG=%d,Len=%d\n", pRxInfo->opts1.dw,
			pRxInfo->opts1.bit.own,
			pRxInfo->opts1.bit.eor,
			pRxInfo->opts1.bit.fs,
			pRxInfo->opts1.bit.ls,
			pRxInfo->opts1.bit.rcdf,
			pRxInfo->opts1.bit.l3routing,
			pRxInfo->opts1.bit.origformat,
			pRxInfo->opts1.bit.data_length);
		printk("addr\t= 0x%08x\n", pRxInfo->addr);
		printk("opts2\t= 0x%08x CpuTag=%d CtagVa=%d CvlanTag=%d\n", pRxInfo->opts2.dw,
			pRxInfo->opts2.bit.cputag,			
			pRxInfo->opts2.bit.ctagva,
			pRxInfo->opts2.bit.cvlan_tag);
		
		printk("opts3\t= 0x%08x SPA=%d DExtPMSK=0x%x Reason=%d IntPri=%d TTL_1=%d\n", pRxInfo->opts3.dw,
			pRxInfo->opts3.bit.src_port_num,	
			pRxInfo->opts3.bit.dst_port_mask,	
			pRxInfo->opts3.bit.reason,	
			pRxInfo->opts3.bit.internal_priority,	
			pRxInfo->opts3.bit.ext_port_ttl_1);
//			dump_hs();
//			dump_lut_table();
	}
}

static void txinfo_debug(struct re_private *cp, struct tx_info *pTxInfo)
{
	if (unlikely(cp->debug_times && (cp->debug_enable&RTL8686_TXINFO))) {
		printk("txInfo:\n");
		printk("opts1\t= 0x%08x Own=%d EOR=%d FS=%d LS=%d IPCS=%d L4CS=%d Keep=%d CpuIPCS=%d CpuL4CS=%d Psel=%d Len=%d\n", pTxInfo->opts1.dw,
			pTxInfo->opts1.bit.own,
			pTxInfo->opts1.bit.eor,
			pTxInfo->opts1.bit.fs,
			pTxInfo->opts1.bit.ls,
			pTxInfo->opts1.bit.ipcs,
			pTxInfo->opts1.bit.l4cs,
			pTxInfo->opts1.bit.keep,
			pTxInfo->opts1.bit.cputag_ipcs,
			pTxInfo->opts1.bit.cputag_l4cs,
			pTxInfo->opts1.bit.cputag_psel,
			pTxInfo->opts1.bit.data_length
		);
		printk("addr\t= 0x%08x \n", pTxInfo->addr);
		printk("opts2\t= 0x%08x AsPri=%d CpuPri=%d VlanAct=%d Pppoe=%d SidIdx=%d Vlan=%d Pri=%d\n", pTxInfo->opts2.dw,
			pTxInfo->opts2.bit.aspri,			
			pTxInfo->opts2.bit.cputag_pri,
			pTxInfo->opts2.bit.tx_vlan_action,
			pTxInfo->opts2.bit.tx_pppoe_action,
			pTxInfo->opts2.bit.tx_pppoe_idx,
			pTxInfo->opts2.bit.vidh<<8|pTxInfo->opts2.bit.vidl,
			pTxInfo->opts2.bit.prio);
		printk("opts3\t= 0x%08x ExtSpa=%d TxPmsk=0x%x L34Keep=%d PON_SID=%d\n", pTxInfo->opts3.dw,
			pTxInfo->opts3.bit.extspa,
			pTxInfo->opts3.bit.tx_portmask,
			pTxInfo->opts3.bit.l34_keep,
			pTxInfo->opts3.bit.tx_dst_stream_id);

		printk("opts4\t= 0x%08x\n", pTxInfo->opts4.dw);		
	}
}

static char mt_watch_tmp[512];

#define OTHERS_TRACE(enable, times, comment, arg...) \
do {\
		if(unlikely(times && (enable&RTL8686_OTHERS)))\
		{\
			u8 mt_trace_head_str[]="[NIC OTHERS]\033[1;36m"; \
			int mt_trace_i;\
			sprintf( mt_watch_tmp, comment,## arg);\
			for(mt_trace_i=0;mt_trace_i<512;mt_trace_i++) \
			{\
				if(mt_watch_tmp[mt_trace_i]==0) break; \
			}\
			if(mt_watch_tmp[mt_trace_i-1]=='\n') mt_watch_tmp[mt_trace_i-1]=' ';\
			printk("%s %s \033[1;30m@%s:%d\033[0m\n",mt_trace_head_str,mt_watch_tmp,__FILE__,__LINE__);\
		}\
} while(0)

#define RX_TRACE(enable, times, comment, arg...) \
do {\
		if(unlikely(times && (enable&RTL8686_RX_TRACE)))\
		{\
			u8 mt_trace_head_str[]="[NIC RX]\033[1;36m"; \
			int mt_trace_i;\
			sprintf( mt_watch_tmp, comment,## arg);\
			for(mt_trace_i=0;mt_trace_i<512;mt_trace_i++) \
			{\
				if(mt_watch_tmp[mt_trace_i]==0) break; \
			}\
			if(mt_watch_tmp[mt_trace_i-1]=='\n') mt_watch_tmp[mt_trace_i-1]=' ';\
			printk("%s %s \033[1;30m@%s:%d\033[0m\n",mt_trace_head_str,mt_watch_tmp,__FILE__,__LINE__);\
		}\
} while(0)

#define TX_TRACE(enable, times, comment, arg...) \
do {\
		if(unlikely(times && (enable&RTL8686_TX_TRACE)))\
		{\
			u8 mt_trace_head_str[]="[NIC TX]\033[1;36m"; \
			int mt_trace_i;\
			sprintf( mt_watch_tmp, comment,## arg);\
			for(mt_trace_i=0;mt_trace_i<512;mt_trace_i++) \
			{\
				if(mt_watch_tmp[mt_trace_i]==0) break; \
			}\
			if(mt_watch_tmp[mt_trace_i-1]=='\n') mt_watch_tmp[mt_trace_i-1]=' ';\
			printk("%s %s \033[1;30m@%s:%d\033[0m\n",mt_trace_head_str,mt_watch_tmp,__FILE__,__LINE__);\
		}\
} while(0)

#define RX_WARN(enable, times, comment, arg...) \
do {\
		if(unlikely(times && (enable&RTL8686_RX_WARN)))\
		{\
			int mt_trace_i;\
			sprintf( mt_watch_tmp, comment,## arg);\
			for(mt_trace_i=0;mt_trace_i<512;mt_trace_i++) \
			{\
				if(mt_watch_tmp[mt_trace_i]==0) break; \
			}\
			if(mt_watch_tmp[mt_trace_i-1]=='\n') mt_watch_tmp[mt_trace_i-1]=' ';\
			printk("%s\n",mt_watch_tmp);\
		}\
} while(0)

#define TX_WARN(enable, times, comment, arg...) \
do {\
		if(unlikely(times && (enable&RTL8686_TX_WARN)))\
		{\
			int mt_trace_i;\
			sprintf( mt_watch_tmp, comment,## arg);\
			for(mt_trace_i=0;mt_trace_i<512;mt_trace_i++) \
			{\
				if(mt_watch_tmp[mt_trace_i]==0) break; \
			}\
			if(mt_watch_tmp[mt_trace_i-1]=='\n') mt_watch_tmp[mt_trace_i-1]=' ';\
			printk("%s\n",mt_watch_tmp);\
		}\
} while(0)

#define ETHDBG_PRINT(enable, times, flag, fmt, args...)  if(unlikely(times && (enable&flag))) printk(fmt, ##args)
#define SKB_DBG(args...) skb_debug(args)
#define RXINFO_DBG(CP, args...) rxinfo_debug(CP, args)
#define TXINFO_DBG(CP, args...) txinfo_debug(CP, args)
#define RXDBG_TIMES_UPDATE(CP) \
do { \
		if(unlikely((CP->debug_times>0) && (CP->debug_enable&RTL8686_RX_ALL))) \
		{ \
			CP->debug_times--; \
		} \
} while(0)
#define TXDBG_TIMES_UPDATE(CP) \
do { \
		if(unlikely((CP->debug_times>0) && (CP->debug_enable&RTL8686_TX_ALL))) \
		{ \
			CP->debug_times--; \
		} \
} while(0)
#else
#define RX_TRACE(args...)
#define TX_TRACE(args...)
#define ETHDBG_PRINT(fmt, args...)
#define SKB_DBG(args...) 
#define RXINFO_DBG(args...)
#define TXINFO_DBG(args...)
#endif 

extern long si_mem_available(void);
#define K(x) ((x) << (PAGE_SHIFT - 10))

/**
 * oom_work_fn - Work function of the "OOM" work packet.
 *
 * @work: The work struct.
 */
static void oom_work_fn(struct work_struct *work)
{
	pagefault_out_of_memory();
}
static DECLARE_WORK(oom_work, oom_work_fn);

__IRAM_NIC
struct sk_buff *re8670_getAlloc(unsigned int size)
{	
	struct re_private *cp = &re_private_data;
	struct sk_buff *skb=NULL;
	unsigned long free_page;
	
#if defined(CONFIG_RTL865X_ETH_PRIV_SKB) || defined(CONFIG_RTL_ETH_RECYCLED_SKB)
	skb = dev_alloc_skb_priv_eth(size);
	if (skb == NULL && !cp->skb_dynamic_allocate_disable)
	{
		free_page = si_mem_available();
		if (K(free_page) >= cp->skb_allocate_mem_threshold)
		{
#if defined(CONFIG_RTL865X_ETH_PRIV_SKB)
			dynamic_alloc_skb_num++;
#endif
			skb = dev_alloc_skb(size);
			if(skb && (unsigned int)skb->data&0xf) {
				skb->data = (((unsigned int)skb->data)&0xfffffff0)+0x10;
			}
		}
		else
		{
			printk_ratelimited("[%s %d] %lu, %lu\n", __func__, __LINE__, K(free_page), cp->skb_allocate_mem_threshold);
		}
	}
#else
	free_page = si_mem_available();
	if (K(free_page) >= cp->skb_allocate_mem_threshold) 
	{
		skb = dev_alloc_skb(size);
		if(skb && (unsigned int)skb->data&0xf) {
			skb->data = (((unsigned int)skb->data)&0xfffffff0)+0x10;
		}
	}
	else
	{
		printk_ratelimited("[%s %d] %lu, %lu\n", __func__, __LINE__, K(free_page), cp->skb_allocate_mem_threshold);

		/* We are running out of memory and cannot communicate any
		 * further. Let's try to escalate this "OOM" issue.
		 */
		schedule_work(&oom_work);
	}
#endif

	return skb;
}

__IRAM_NIC
struct sk_buff *re8670_getMcAlloc(unsigned int size)
{	
	return re8670_getAlloc(size);
}
	
__IRAM_NIC
struct sk_buff *re8670_getBcAlloc(unsigned int size)
{
	return re8670_getAlloc(size);
}

__IRAM_NIC
struct sk_buff *re8670_getJumboAlloc(unsigned int size)
{
	struct sk_buff *skb=NULL;

#ifdef CONFIG_RTL865X_ETH_PRIV_SKB  //For RTL8192CE
	skb = dev_alloc_skb_priv_eth_rg(CROSS_LAN_MBUF_LEN_RG);
#else
	skb = dev_alloc_skb(size);
#endif

	return skb;
}

static inline void re8670_set_rxbufsize (struct re_private *cp)
{
	unsigned int mtu = cp->dev->mtu;
#if defined(CONFIG_DUALBAND_CONCURRENT)
	cp->dev->mtu = SKB_BUF_SIZE-ETH_HLEN-8;
	mtu = cp->dev->mtu;
#endif
	if (mtu > ETH_DATA_LEN)
		/* MTU + ethernet header + FCS + optional VLAN tag */
		cp->rx_buf_sz = mtu + ETH_HLEN + 8;
	else
		cp->rx_buf_sz = SKB_BUF_SIZE;
}

atomic_t lock_tx_tail = ATOMIC_INIT(0);

int re8686_register_rxfunc_by_port(unsigned int port, p2rfunc_t pfunc){
	if(port >= SW_PORT_NUM || !pfunc)
		return -EINVAL;
	re_private_data.port2rxfunc[port] = pfunc;
	return 0;
}

int re8686_register_rxfunc_all_port(p2rfunc_t pfunc){
	unsigned int i;
	int ret;
	if(!pfunc)
		return -EINVAL;
	for(i=0;i<SW_PORT_NUM;i++){
		ret = re8686_register_rxfunc_by_port(i, pfunc);
		if(ret){
			return ret;
		}
	}

	return 0;
}

void re8686_reset_rxfunc_to_default(void){
	unsigned int i;
	for(i=0;i<SW_PORT_NUM;i++){
		re8686_register_rxfunc_by_port(i, re8670_rx_skb);
	}
}

static inline void _tx_additional_setting(struct sk_buff *skb, struct net_device *dev, struct tx_info *pTxInfo){
	pTxInfo->opts2.bit.cputag = 1;
	
#if defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK) || defined(CONFIG_SFU)
	//the txPmask and VLAN information should be decided in fwdEngine_xmit and recorded in txInfo,
	//so we do not need these check code here
#else
	if(pTxInfo->opts3.bit.tx_portmask == 0){
#ifdef CONFIG_DUALBAND_CONCURRENT
		if(memcmp(skb->dev->name,"wlan1",5)==0 || memcmp(skb->dev->name,"vwlan", 5)==0)
		{
			pTxInfo->opts2.bit.vidl=CONFIG_DEFAULT_TO_SLAVE_GMAC_VID&0xff;
			pTxInfo->opts2.bit.vidh=CONFIG_DEFAULT_TO_SLAVE_GMAC_VID>>8;
			pTxInfo->opts2.bit.prio=CONFIG_DEFAULT_TO_SLAVE_GMAC_PRI;		
			pTxInfo->opts3.bit.tx_portmask=0; //HWLOOKUP (because: HW do not have extension port & CPU port bit)
			//rg_kernel.txDesc.opts2.bit.tx_vlan_action=0;// no-action
			pTxInfo->opts2.bit.tx_vlan_action=3;// remarking
		}
		else
		{
		pTxInfo->opts3.bit.tx_portmask = DEVPRIV(dev)->txPortMask;
	}
#else
		pTxInfo->opts3.bit.tx_portmask = DEVPRIV(dev)->txPortMask;
#endif
	}
	
	//luke:20130411, patch for protocol stack broadcast hardware lookup packet to LAN will fail 
	//this patch should be remove when fwdEngine Tx module is ready.
	if((pTxInfo->opts3.bit.tx_portmask == 0) && ((skb->data[0]&1)==1))
	{
#ifdef CONFIG_DUALBAND_CONCURRENT
		if(memcmp(skb->dev->name,"wlan1",5)!=0 && memcmp(skb->dev->name,"vwlan", 5)!=0)
		{
#endif
			//luke:20130506, patch for broadcast packet from WAN port will return to WAN port, cause spanning tree protocol treats it as loop
			if(skb->from_dev && (skb->from_dev->rtk_priv_flags & (RTK_IFF_DOMAIN_ELAN|RTK_IFF_DOMAIN_WAN)))
			{
				//printk("skb is from %s %x, did not tx to wan port\n",skb->from_dev->name,DEVPRIV(skb->from_dev)->txPortMask);
			}
			else
			{
				//printk("broadcast!! the dev name is %s, txportmask is %x\n",dev->name,DEVPRIV(dev)->txPortMask);
				//force do DirectTx to all port except CPU port
				pTxInfo->opts3.bit.tx_portmask=0x2f;
			}
			//printk("the txpmsk is %x\n",pTxInfo->opts3.bit.tx_portmask);
#ifdef CONFIG_DUALBAND_CONCURRENT		
		}		
#endif
	}
#endif

	if(skb->from_dev){
		if(skb->from_dev->rtk_priv_flags & (RTK_IFF_DOMAIN_ELAN|RTK_IFF_DOMAIN_WAN)){
			pTxInfo->opts1.bit.dislrn = 1; //disable cpu port learning
		}
	}
#if defined(CONFIG_RTK_L34_ENABLE) && defined(CONFIG_RG_API_RLE0371)
	//: patch for 0371
	pTxInfo->opts3.bit.tx_portmask=0;
#endif
	
	//20130724: If NIC TX send by HWLOOKUP, L34 Keep will cause un-except problem.
	if(pTxInfo->opts3.bit.tx_portmask!=0) pTxInfo->opts3.bit.l34_keep = 1;	//ensure switch won't modify or filter packet
	//20141104LUKE: when L34Keep is on, Keep is also needed for gpon.
	if(pTxInfo->opts3.bit.l34_keep)pTxInfo->opts1.bit.keep = 1;

	//20131028: If ipv4 packet length <=60, then recaculate data_length in txInfo. Otherwise GMAC will cause L4chksum error
	//20131029: OMCI packet may cause data_length too big, so check streamID to filter them!!
	if(skb->len==60
#ifdef CONFIG_GPON_FEATURE
		&& pTxInfo->opts3.bit.tx_dst_stream_id!=0x40
#endif
		)
	{
		u16 off=12;
		u32 xlen=0;
	
		if((*(u16*)(skb->data+off))==htons(0x8100))//CTAG
	        off+=4;
		if(((*(u16*)(skb->data+off))==htons(0x8863))||((*(u16*)(skb->data+off))==htons(0x8864)))//PPPoE
			off+=8;
		if(((*(u16*)(skb->data+off))==htons(0x0800))||((*(u16*)(skb->data+off))==htons(0x0021)))//IPv4 or IPv4 with PPPoE
		{
			xlen=(off+2+((skb->data[off+4]<<8)|skb->data[off+5]))&0x1ffff;	//l3offset + IPv4 total length
			if(xlen<=60)
				pTxInfo->opts1.bit.data_length=xlen;
		}
			
	}
}

//#define RE8686_VERIFY
#ifdef RE8686_VERIFY
#include "./re8686_verify.c"
#else
#define INVERIFYMODE 0
#endif

#if 0
/*__IRAM_NIC*/ void nic_tx2(struct sk_buff *skb)
{
	skb->users.counter=1;
	re8670_start_xmit(skb,eth_net_dev);
}
#endif

__IRAM_NIC
#ifndef CONFIG_RG_WMUX_SUPPORT
static
#endif
struct net_device* decideRxDevice(struct re_private *cp, struct rx_info *pRxInfo){
	unsigned int num = (pRxInfo->opts3.bit.src_port_num >= SW_PORT_NUM) ? 
		(0) : pRxInfo->opts3.bit.src_port_num ;
#ifdef CONFIG_RG_SIMPLE_PROTOCOL_STACK
	//printk("the num is %d, the src_port_num is %d, port2dev->name is %s\n",num,pRxInfo->opts3.bit.src_port_num,
	//cp->port2dev[num]->name);
	if((cp->port2dev[num]->rtk_priv_flags & RTK_IFF_DOMAIN_WAN)>0)
	{
		//printk("in %s, the wan interface %s\n",__FUNCTION__,cp->multiWanDev[cp->wanInterfaceIdx]->name);
		return cp->multiWanDev[cp->wanInterfaceIdx];
	}
#endif

#ifdef CONFIG_DUALBAND_CONCURRENT
	if(pRxInfo->opts3.bit.dst_port_mask==0x10) //from EXT2
		return rtl8686_dev_table[wlan1_dev_idx].dev_instant;
#endif
	return cp->port2dev[num];
}

static inline void updateRxStatic(struct re_private *cp, struct sk_buff *skb){
#if LINUX_VERSION_CODE <= KERNEL_VERSION(4,10,0)
	skb->dev->last_rx = jiffies;
#endif
	cp->cp_stats.rx_sw_num++;
	DEVPRIV(skb->dev)->net_stats.rx_packets++;
	DEVPRIV(skb->dev)->net_stats.rx_bytes += skb->len;
}

#ifdef CONFIG_DUALBAND_CONCURRENT
void str2mac(unsigned char *mac_string, unsigned char *MacEntry)
{
	int i,j=0,k=0;
	memset(MacEntry,0,ETH_ALEN);
	for(i=0;i<strlen(mac_string);i++)
	{			
		if(mac_string[i]==':') 
		{
			j=0;
			continue;
		}
		else if((mac_string[i]>='A')&&(mac_string[i]<='F'))
			MacEntry[k]+=(mac_string[i]-'A'+10);
		else if((mac_string[i]>='a')&&(mac_string[i]<='f'))
			MacEntry[k]+=(mac_string[i]-'a'+10);
		else if((mac_string[i]>='0')&&(mac_string[i]<='9'))
			MacEntry[k]+=(mac_string[i]-'0');
		else 
			printk("str2mac MAC string parsing error!");
		if(j==0) MacEntry[k]<<=4;
		if(j==1) k++;
		j++;
	}
}
#endif

__IRAM_NIC
int re8670_rx_skb (struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo)
{
#ifdef RX_NAPI_MODE
	struct net_device *dev;
#endif
	struct net_device *net_device_record = NULL;
	int ret;
#ifdef CONFIG_DUALBAND_CONCURRENT
	int i;
#endif

	skb->dev = decideRxDevice(cp, pRxInfo);
#ifdef RX_NAPI_MODE
	dev = skb->dev;
#endif
	net_device_record = skb->dev;
#ifdef CONFIG_DUALBAND_CONCURRENT
	if(!memcmp(src_mac, skb->data + ETH_ALEN, ETH_ALEN))
		skb->dev = rtl8686_dev_table[vwlan_dev_idx].dev_instant;
#endif
	skb->vlan_tci = (pRxInfo->opts2.bit.ctagva) ? VTAG2VLANTCI(pRxInfo->opts2.bit.cvlan_tag) : 0;
	ETHDBG_PRINT(cp->debug_enable, cp->debug_times, RTL8686_SKB_RX, "This packet comes from %s(vlan %u)\n", skb->dev->name, skb->vlan_tci);
#ifdef CONFIG_DUALBAND_CONCURRENT
	if(strcmp(skb->dev->name, "vwlan") == 0 && (*(u16*)&skb->data[12])==0x8100)
	{
		for(i=12;i>=4;i-=4)
		{
			*(u32*)&skb->data[i]=*(u32*)&skb->data[i-4];
		}
		skb->len-=4;
		skb->data+=4;
	}
#endif

	skb->from_dev=skb->dev;

	/* switch_port is patched for iptables and ebtables rule matching */
	//skb->switch_port = NULL;
#if 0 //remove it, it will influence FC to assign GPON SID to mark 
	skb->mark = (skb->vlan_tci & 0xFFF);
#endif
	//printk("%s %d switch_port: %s vlan_tci=0x%x mark=0x%x\n", 
	//		__func__, __LINE__, skb->switch_port, skb->vlan_tci, skb->mark);

	skb->protocol = eth_type_trans (skb, skb->dev);
	
	//do we need any wan dev rx hacking here?(before pass to netif_rx)
	
	updateRxStatic(cp, skb);
	SKB_DBG(skb, cp->debug_enable, cp->debug_times, RTL8686_SKB_RX);
#ifdef RX_NAPI_MODE
	if(dev->features & NETIF_F_GRO)
	{
		ret = napi_gro_receive(&cp->napi, skb);
		if(ret == GRO_DROP)
			DEVPRIV(net_device_record)->net_stats.rx_dropped++;
#ifdef RX_NAPI_MODE_DEBUG
		switch(ret)
		{
			case GRO_NORMAL:
				cp->cp_stats.rx_napi_gro_normal++;
				break;
			case GRO_DROP:
				cp->cp_stats.rx_napi_gro_drop++;
				break;
			case GRO_MERGED_FREE:
				cp->cp_stats.rx_napi_gro_merged_free++;
				break;
			case GRO_HELD:
				cp->cp_stats.rx_napi_gro_held++;
				break;
			case GRO_MERGED:
				cp->cp_stats.rx_napi_gro_merged++;
				break;
			default:
				break;
		}
#endif
	}
	else
	{
		if(netif_rx(skb) == NET_RX_DROP)
			DEVPRIV(net_device_record)->net_stats.rx_dropped++;
	}
#else
	if (netif_rx(skb) == NET_RX_DROP)
		DEVPRIV(net_device_record)->net_stats.rx_dropped++;
#endif

	return RE8670_RX_STOP_SKBNOFREE;
}

#ifdef SMBSHORTCUT
int checkLocalIPPort(u32 srcip, u16 dport){
//	printk("src 0x%x, dport %d\n", srcip, dport);
	if ( srcip == smbserverip && ( dport == 20 || dport == 21 || dport == 137 || dport == 138 || dport == 139 || dport == 445))
		return 1;
	else
		return 0;
}

int checkSMBIPPort(struct sk_buff *skb, int hook){
	struct iphdr *iph = ip_hdr(skb);	
	//const struct iphdr *iph = ((struct sk_buff *)skb)->nh.iph;
	struct tcphdr *th;
	
	if ( !smbscflag )
		return 0;

	if (unlikely( iph->frag_off & 0x3fff )) /* Ignore fragment */		 
	{
		printk(KERN_ERR "[%s][%d]\n", __FUNCTION__, __LINE__);
		return 0;		
	}	
	
	th=(struct tcphdr *) ((void *) iph + iph->ihl*4);
	if (th->syn)
		return 0;	
	
	switch (hook) {
		case NF_INET_LOCAL_IN:
		case NF_INET_PRE_ROUTING:		
			if ( checkLocalIPPort(iph->daddr, th->dest) ){
				//printk("Incoming serverip = %d.%d.%d.%d\n",  (iph->daddr & 0xff000000) >> 24, 	(iph->daddr & 0x00ff0000) >> 16, (iph->daddr & 0x0000ff00) >> 8, 	(iph->daddr & 0xff));
				return 1;
			}
			break;
		case NF_INET_LOCAL_OUT:			
		case NF_INET_POST_ROUTING:	
			if ( checkLocalIPPort(iph->saddr, th->source) ){
				//printk("Outgoing serverip = %d.%d.%d.%d\n", (iph->saddr & 0xff000000) >> 24, 	(iph->saddr & 0x00ff0000) >> 16, (iph->saddr & 0x0000ff00) >> 8, 	(iph->saddr & 0xff));
				return 1;
			}	
			break;
		default:
			return 0;
	}
	return 0;	
}

static void smbSetServerIP(u32 sip){
	smbserverip = sip;
}
static void smbSetflag(u8 flag){
	smbscflag = flag;
}
#endif

#ifdef CONFIG_RTK_HOST_SPEEDUP
extern unsigned short FAST_ACK_WIN_SIZE;
__IRAM_NIC
int re8670_host_speedup (struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo)
{
    struct tcphdr *tcph;
#ifdef SMBSHORTCUT	
	struct udphdr *udph;
#endif	
	struct iphdr *iph;
    unsigned char *pData = skb->data;
	int isPPPoE=0;
	unsigned char *pL2Hdr, *pPPPoEHdr=NULL, *pL3Hdr;
	unsigned int rcvBytes;
	unsigned int pktlen=0, l3Len, l4Len;
	unsigned int seqNo, ackNo;
	unsigned short ip_id=0;
	void *pHostTrack;
	int ret;

    if (isHostSpeedUpEnable())
    {
    	pL2Hdr = pData;
		
        pData += 12;
        if (*(unsigned short *)pData == 0x8100)
            pData += 4;

        if (((*(unsigned short *)pData == 0x8864) && (*(unsigned short *)(pData+8) == 0x0021)) ||
            (*(unsigned short *)pData == 0x0800))
        {
			if (*(unsigned short *)pData == 0x8864)
			{
				isPPPoE = 1;
				pPPPoEHdr = pData + 2;
			}
			
            if (*(unsigned short *)pData == 0x0800)
                pL3Hdr = pData + 2;
            else
                pL3Hdr = pData + 10;
			
			iph = (struct iphdr *)pL3Hdr;

            if (iph->protocol != IPPROTO_TCP)
                return RE8670_RX_CONTINUE;

            tcph = (struct tcphdr*)((__u32 *)iph + iph->ihl);

            if ((pHostTrack = shouldSpeedUp(0, iph->daddr, iph->saddr, tcph->dest, tcph->source)) != NULL)
            {
				if ((tcph->syn) || (tcph->fin))
					return re8670_rx_skb(cp, skb, pRxInfo);
            	/* calc rx rate */
				speedtest_sample_enter(skb->len);
				fast_ack_calibration_enter(skb->len);
				
				l3Len = (iph->ihl<<2);
				l4Len = (tcph->doff<<2);
				pktlen = (pL3Hdr - pL2Hdr) + l3Len + l4Len;
				rcvBytes = iph->tot_len - l3Len - l4Len;
				
				seqNo = tcph->seq;
				ackNo = tcph->ack_seq;
				
            	ret = speedtest_stream_shortcut_check(pHostTrack, iph->daddr, iph->saddr, tcph->dest, tcph->source, &seqNo, &ip_id, rcvBytes);
				if (SPEEDUP_RET_MATCH_ACK == ret)
        		{
        			/* ACK right now! */
					unsigned int i;
					unsigned int tmp;
					skb->dev = decideRxDevice(cp, pRxInfo);
					updateRxStatic(cp, skb);

					/* modify mac header */
					for (i=0; i<3; i++)
					{
						tmp = *((unsigned short *)pL2Hdr + i);
						*((unsigned short *)pL2Hdr +i) = *((unsigned short *)pL2Hdr + 3 + i);
						*((unsigned short *)pL2Hdr + 3 + i) = tmp;
					}

					/* modify pppoe header */
					if (isPPPoE)
					{
						/* modify pppoe length field */
						*(unsigned short *)(pPPPoEHdr + 4) = l3Len + l4Len + 2;
					}

					/*modify IP Header */
					iph->tot_len = l3Len + l4Len;
					iph->frag_off = htons(IP_DF);
					iph->ttl = 64;
					tmp = iph->saddr;
					iph->saddr = iph->daddr;
					iph->daddr = tmp;
					iph->id = ip_id;
					ip_send_check(iph);

					/*modify tcp header */
					tmp = tcph->source;
					tcph->source = tcph->dest;
					tcph->dest = tmp;
					tcph->seq = ackNo;
					tcph->ack_seq = seqNo;
					*((unsigned char *)tcph + 13) = 0;
					tcph->ack = 1;
					tcph->window = FAST_ACK_WIN_SIZE;
					tcph->check = 0;
					skb->csum = 0;
					/* modify timestamp */
					if (l4Len > 20)
					{
						char *ptr = (unsigned char *)(tcph + 1);
						int length = l4Len - sizeof(struct tcphdr);
						while (length > 0) {
							int opcode = *ptr++;
							int opsize;
					
							switch (opcode) {
							case 0:	/* EOL */
								length = 0;
								break;
							case 1:	/* NOP Ref: RFC 793 section 3.1 */
								length--;
								break;
							default:
								opsize = *ptr++;
								if (opsize < 2) /* "silly options" */
								{
									length = 0;
									break;
								}
								if (opsize > length)
								{
									length = 0; /* don't parse partial options */
									break;
								}
								if (8 == opcode)	/* timestamps */
								{
									if (opsize == 10)
									{
										for (i=0; i<4; i++)
										{
											tmp = ptr[i];
											ptr[i] = ptr[4+i];
											ptr[4+i] = tmp;
										}
									}
								}
								ptr += opsize-2;
								length -= opsize;
							}
						}
					}
					
					tcph->check = tcp_v4_check(l4Len, iph->saddr, iph->daddr,
											 csum_partial(tcph,
												      tcph->doff << 2,
												      skb->csum));
					skb->len = pktlen;
					
					re8670_start_xmit(skb, skb->dev);
					
        			return RE8670_RX_STOP_SKBNOFREE;
        		}
				else if (SPEEDUP_RET_MATCH_NO_ACK == ret)
				{
					skb->dev = decideRxDevice(cp, pRxInfo);
					updateRxStatic(cp, skb);
					return RE8670_RX_STOP;
				}
				else
					return re8670_rx_skb(cp, skb, pRxInfo);
            }
        }
    }
#ifdef SMBSHORTCUT
	if ( smbscflag ){
		pData += 12;
		if (*(unsigned short *)pData == 0x8100)
			pData += 4;

		if (((*(unsigned short *)pData == 0x8864) && (*(unsigned short *)(pData+8) == 0x0021)) ||
			(*(unsigned short *)pData == 0x0800))
		{
			if (*(unsigned short *)pData == 0x0800)
				iph = (struct iphdr *)(pData + 2);
			else
				iph = (struct iphdr *)(pData + 10);
			
			if (iph->protocol == IPPROTO_TCP){
				tcph = (struct tcphdr*)((__u32 *)iph + iph->ihl);
				if ( checkLocalIPPort(iph->daddr, tcph->dest) ){
					return re8670_rx_skb(cp, skb, pRxInfo);
				}
			}else if (iph->protocol == IPPROTO_UDP){
				udph = (struct udphdr*)((__u32 *)iph + iph->ihl);
				if ( checkLocalIPPort(iph->daddr, udph->dest) ){
					return re8670_rx_skb(cp, skb, pRxInfo);
				}
			}
		}			
	}
#endif	
    return RE8670_RX_CONTINUE;
}
#endif

__IRAM_NIC
static void re8670_rx_software (struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo)
{
#if 1
	unsigned int num = (pRxInfo->opts3.bit.src_port_num >= SW_PORT_NUM) ? 
		(0) : pRxInfo->opts3.bit.src_port_num ;
	skb->dev = decideRxDevice(cp, pRxInfo);
	cp->port2rxfunc[num](cp, skb, pRxInfo);
#else
	re8670_rx_skb(cp, skb, pRxInfo);
#endif
}


static 
__IRAM_NIC
unsigned int re8670_rx_csum_ok (struct rx_info *rxInfo)
{
	unsigned int protocol = rxInfo->opts1.bit.pkttype;

	switch(protocol){
		case RxProtoTCP:
		case RxProtoUDP:
		case RxProtoICMP:
		case RxProtoIGMP:/*we check both l4cs and ipv4cs when protocol is ipv4 l4*/
			if(likely((!rxInfo->opts1.bit.l4csf) && (!rxInfo->opts1.bit.ipv4csf))){
				return 1;
			}
			break;
		case RxProtoTCPv6:
		case RxProtoUDPv6:
		case RxProtoICMPv6:/*when protocol is ipv6, we only check l4cs*/
			if(likely(!rxInfo->opts1.bit.l4csf)){
				return 1;
			}
			break;
		default:/*no guarantee when the protocol is only ipv4*/
			break;
	}
	return 0;
}

// Kaohj -- for polling mode
int eth_poll=0; // poll mode flag
void eth_poll_schedule(void)
{
	tasklet_hi_schedule(eth_rx_tasklets);
}

static inline void retriveRxInfo(DMA_RX_DESC *desc, struct rx_info *pRxInfo){
	pRxInfo->opts1.dw = desc->opts1;
	pRxInfo->addr= desc->addr;
	pRxInfo->opts2.dw = desc->opts2;
	pRxInfo->opts3.dw = desc->opts3;
}

static inline void updateGmacFlowControl(unsigned rx_tail,int ring_num){
	unsigned int new_cpu_desc_num;		

	if(ring_num==0)
	{    
		new_cpu_desc_num = RTL_R32(EthrntRxCPU_Des_Num);
		new_cpu_desc_num &= 0x00FFFF0F;//clear
		new_cpu_desc_num |= (((rx_tail&0xFF)<<24)|(((rx_tail>>8)&0xF)<<4));//update
		RTL_R32(EthrntRxCPU_Des_Num) = new_cpu_desc_num;
	}
	else
	{
		new_cpu_desc_num = RTL_R32(EthrntRxCPU_Des_Num2+ADDR_OFFSET*(ring_num-1));
		new_cpu_desc_num &= 0xfffff000;//clear
		new_cpu_desc_num |= (((rx_tail&0xFF)|(((rx_tail>>8)&0xF)<<4)));//update
		RTL_W32(EthrntRxCPU_Des_Num2+ADDR_OFFSET*(ring_num-1), new_cpu_desc_num);
	}
}

void vlan_detag(int onoff){
	switch(onoff){
		case GMAC_ON:
			RTL_W8(CMD, RTL_R8(CMD)|RxVLAN_Detag);
			break;
		case GMAC_OFF:
			RTL_W8(CMD, RTL_R8(CMD)&~RxVLAN_Detag);
			break;
		default:
			printk("%s %d: wrong arg %d\n", __func__, __LINE__, onoff);
			break;
	}
}

void SetTxRingPrioInRR(void)
{
	struct re_private *cp = &re_private_data;
	
	cp->iocmd1_reg |= TX_RR_scheduler;
	RTL_W32(IO_CMD1, cp->iocmd1_reg);
}

static inline unsigned char getRxRingBitMap(struct re_private *cp)
{
	unsigned char result = (unsigned char)(((cp->isr1_status)|(RX_RDU_CHECK(cp->isr_status))) & RX_MULTIRING_BITMAP);
	cp->isr_status=0;	
	cp->isr1_status=0;
	return result;
}

#ifdef CONFIG_RTL865X_ETH_PRIV_SKB_ADV
/*
 * RETURN VAL: 	1 fast forwarding successfully
 *                    	0 should go normal path
 */
static int re8670_ff_enter(struct re_private *cp, struct sk_buff *skb, struct rx_info *pRxInfo)
{
	extern void reinit_skbhdr(struct sk_buff *skb, 
						void (*prealloc_cb)(struct sk_buff *, unsigned));
	extern int rteFastForwarding(struct sk_buff *skb);

	skb->dev = decideRxDevice(cp, pRxInfo);
	if( !ether_addr_equal(skb->data, skb->dev->dev_addr))
	{
		int dir=DIR_LAN;
		
		if (skb->dev->rtk_priv_flags & RTK_IFF_DOMAIN_WAN)//wan
			dir = DIR_WAN;
		
		if (brgFastForwarding((struct sk_buff *)skb, dir))
		{
			return 1;
		}
	}

	skb_reset_mac_header(skb);
	skb->protocol = ((unsigned short *)(skb->data))[6];
		
	skb_pull(skb, ETH_HLEN);
	skb->dst = NULL;
	
	if (NET_RX_SUCCESS == rteFastForwarding(skb))
	{
		return 1;
	}
	skb_push(skb, ETH_HLEN);

	reinit_skbhdr(skb, rtl865x_free_eth_priv_buf);
	
	return 0;
}
#endif //end of CONFIG_RTL865X_ETH_PRIV_SKB_ADV


#if defined (CONFIG_RTK_VOIP_QOS)
extern int ( *check_voip_channel_loading )( void );
#endif

#ifdef RX_MRING_INT_SPLIT
unsigned char pri_map[MAX_RXRING_NUM] = {5,0,1,2,3,4};
unsigned char higherq[MAX_RXRING_NUM] = {0x3e,0x3c,0x38,0x30,0x20,0x00};
#endif

__IRAM_NIC
#ifdef RX_NAPI_MODE
static unsigned int re8670_rx(struct re_private *cp)
#else
static void re8670_rx (struct re_private *cp)
#endif
{
	int rx_work;
	int ring_num=0;
	unsigned rx_Mtail;    

#if defined (CONFIG_RTK_VOIP_QOS)
	unsigned long start_time = jiffies;
	int pkt_rcv_cnt = 0;
#endif

#ifdef RX_NAPI_MODE
	unsigned int rx_packets_cnt = 0;
#endif

#ifdef RX_MRING_INT_SPLIT
	static unsigned char rx_ring_backup = 0;
	unsigned char rx_ring_bitmap_current;
	int i = 0, max_rx_ring_num;
#endif

	GMAC_SPIN_LOCK(&cp->rx_lock);

	//protect eth rx while reboot
	if(unlikely(cp->eth_close == 1)){
#ifndef RX_NAPI_MODE
		unmask_rx_int();
#endif
		GMAC_SPIN_UNLOCK(&cp->rx_lock);
#ifdef RX_NAPI_MODE
		return rx_packets_cnt;
#else
		return;
#endif
	}

#ifdef RX_MRING_INT_SPLIT
	rx_ring_bitmap_current=getRxRingBitMap(cp);
	rx_ring_bitmap_current|=rx_ring_backup;
	rx_ring_backup=0;
	max_rx_ring_num = cp->rx_not_only_ring1?MAX_RXRING_NUM:1;
	for(i=0 ; rx_ring_bitmap_current && i<max_rx_ring_num ; i++){
		if(cp->rx_not_only_ring1) {
			ring_num = pri_map[i];
			if(NOT_IN_BITMAP(rx_ring_bitmap_current, ring_num)){
				continue;
			}
			rx_ring_bitmap_current&=~(1<<ring_num);
			if(RX_HQBUFFS_EMPTY(cp, ring_num))
			{
				CLEAR_ISR1(1<<ring_num);
			}
		}
#endif
		
		rx_Mtail = cp->rx_Mtail[ring_num];   

		// Kaohj
		if (unlikely(eth_poll)) // in poll mode
			rx_work = 2; // rx rate is rx_work * 100 pps (timer tick is 10ms)
		else
			rx_work = cp->re8670_rx_ring_size[ring_num];
#if defined(CONFIG_RTK_VOIP_QOS)
		start_time = jiffies;
		pkt_rcv_cnt = 0;
#endif

		while (rx_work--)
		{
			u32 len;
			struct sk_buff *skb, *new_skb;
#ifdef CONFIG_RG_JUMBO_FRAME
			struct sk_buff *orig_skb;
#endif
			DMA_RX_DESC *desc;
			unsigned buflen;
			struct rx_info rxInfo;

#if defined (CONFIG_RTK_VOIP_QOS)
			if( (pkt_rcv_cnt++ > 100 || (jiffies - start_time) >= 1)&& check_voip_channel_loading && check_voip_channel_loading() > 0)
				break; 
#endif

#ifdef RX_MRING_INT_SPLIT
#ifdef CONFIG_RTK_HOST_SPEEDUP
			if (!isHostSpeedUpEnable())
			{
#endif
				/* if higher queue has packet, quit and restart */
				if(cp->rx_not_only_ring1) {
					if (retrive_isr1_status()&higherq[ring_num]) {
						rx_ring_backup=(1<<ring_num)|rx_ring_bitmap_current; /* restore */
						rx_ring_bitmap_current|=rx_ring_backup;
						//i = MAX_RXRING_NUM;
						break;
					}
				}
#ifdef CONFIG_RTK_HOST_SPEEDUP
			}
#endif
#endif
			desc = &cp->rx_Mring[ring_num][rx_Mtail];	
			retriveRxInfo(desc, &rxInfo);	

			if (rxInfo.opts1.bit.own)
				break;

			cp->cp_stats.rx_hw_num++;
			skb = cp->rx_skb[ring_num][rx_Mtail].skb;
			if (unlikely(!skb))
				BUG();

			RXINFO_DBG(cp, &rxInfo, ring_num);

			len = rxInfo.opts1.bit.data_length & 0x0fff;		//minus CRC 4 bytes later
	
			if (unlikely(rxInfo.opts1.bit.rcdf)){		//DMA error
#ifdef CONFIG_RG_JUMBO_FRAME
				if(re_private_data.jumboLength>0)		//flush jumbo skb
				{
					if(re_private_data.jumboFrame) dev_kfree_skb_any(re_private_data.jumboFrame);
					re_private_data.jumboLength=0;
					re_private_data.jumboFrame=NULL;
				}
#endif
				cp->cp_stats.rcdf++;
				goto rx_next;
			}
			if (unlikely(rxInfo.opts1.bit.crcerr)){		//CRC error
#ifdef CONFIG_RG_JUMBO_FRAME
				if(re_private_data.jumboLength>0)		//flush jumbo skb
				{
					if(re_private_data.jumboFrame) dev_kfree_skb_any(re_private_data.jumboFrame);
					re_private_data.jumboLength=0;
					re_private_data.jumboFrame=NULL;
				}
#endif
				cp->cp_stats.crcerr++;
				goto rx_next;
			}

			buflen = cp->rx_buf_sz + RX_OFFSET;
#ifdef CONFIG_RG_JUMBO_FRAME
			if(rxInfo.opts1.bit.fs==1)	//FS=1
			{
				
				if(rxInfo.opts1.bit.ls==1) ////FS=1, LS=1
				{
					orig_skb=NULL;
					goto rx_to_software;
				}
				else //FS=1, LS=0
				{
					orig_skb=skb;
					//printk("FS=1, LS=0, first frag skb is %d\n",len);

					if(re_private_data.jumboLength>0)		//flush jumbo skb
					{
						if(re_private_data.jumboFrame) 
							dev_kfree_skb_any(re_private_data.jumboFrame);
						re_private_data.jumboLength=0;
						re_private_data.jumboFrame=NULL;
					}
					
					//Init global variables, copy the skb into jumboFrame and free the frag one
					re_private_data.jumboFrame = dev_alloc_skb(JUMBO_SKB_BUF_SIZE);
					if (unlikely(!re_private_data.jumboFrame)) {
						printk("there is no memory for jumbo frame\n");
						cp->cp_stats.rx_no_mem++;
						dma_cache_wback_inv((unsigned long)skb->data,SKB_BUF_SIZE);
						re_private_data.jumboLength=0;
						goto rx_next;
					}
					re_private_data.jumboLength=len;
					
					//Copy skb into jumboFrame
					memcpy(re_private_data.jumboFrame->data+RX_OFFSET,skb->data+RX_OFFSET,len);					
				}

			}
			else 	//FS=0
			{
				orig_skb=skb; //keep
				//if the length is zero, JumboFrame is not allocated...
				if(unlikely(re_private_data.jumboLength==0))
				{
					printk("the first skb is not entered or error...\n");
					cp->cp_stats.frag++;
				}
				else
				{
					if(unlikely(re_private_data.jumboLength+len>=JUMBO_SKB_BUF_SIZE))
					{
						printk("total skb is bigger than %d...flush!\n",JUMBO_SKB_BUF_SIZE);
						if(re_private_data.jumboFrame) dev_kfree_skb_any(re_private_data.jumboFrame);
						re_private_data.jumboLength=0;
						re_private_data.jumboFrame=NULL;
						cp->cp_stats.toobig++;
					}
					else
					{
						//Copy into jumboFrame, free the skb						
						memcpy(re_private_data.jumboFrame->data+RX_OFFSET+re_private_data.jumboLength,skb->data,len);
						re_private_data.jumboLength+=len;
						
						if(rxInfo.opts1.bit.ls==1)		//FS=0, LS=1
						{							
							//printk("FS=0, LS=1, last frag skb is %d\n",len);
							//dev_kfree_skb_any(skb);							
							skb=re_private_data.jumboFrame;
							len=re_private_data.jumboLength;							
							rxInfo.opts1.bit.data_length=re_private_data.jumboLength & 0x3fff;		//at most 14 bits
							re_private_data.jumboLength=0;
							re_private_data.jumboFrame=NULL;
							rxInfo.opts1.bit.fs=1;
							dma_cache_wback_inv((unsigned long)skb->data,len);
							goto rx_to_software;
						}
						else
						{							
							//printk("FS=0, LS=0 frag skb is %d\n",len);
						}
						dma_cache_wback_inv((unsigned long)skb->data,SKB_BUF_SIZE);
					}
				}
			}
			goto rx_next;
rx_to_software:
#else
			if (unlikely((rxInfo.opts1.dw & (FirstFrag | LastFrag)) != (FirstFrag | LastFrag))) {
				cp->cp_stats.frag++;
				goto rx_next;
			}
#endif

#ifdef CONFIG_RG_JUMBO_FRAME			
			if(orig_skb==NULL)
				new_skb=re8670_getAlloc(SKB_BUF_SIZE);
			else
				new_skb=orig_skb;
#else				
			new_skb=re8670_getAlloc(SKB_BUF_SIZE);
#endif
			
			if (unlikely(!new_skb)) {
				cp->cp_stats.rx_no_mem++;
				//dma_cache_wback_inv((unsigned long)skb->data,buflen);
				dma_cache_wback_inv((unsigned long)skb->data,SKB_BUF_SIZE);
				goto rx_next;
			}

			/* Handle checksum offloading for incoming packets. */
			if (re8670_rx_csum_ok(&rxInfo))
				skb->ip_summed = CHECKSUM_UNNECESSARY;
			else
				skb->ip_summed = CHECKSUM_NONE;

			if(rxInfo.opts1.bit.fs==1)
			{
				skb_reserve(skb, RX_OFFSET); // HW DMA start at 4N+2 only in FS.
			}
			
			len-=4;	//minus CRC 4 bytes here			
			skb_put(skb, len);
			
			SKB_DBG(skb, cp->debug_enable, cp->debug_times, RTL8686_SKB_RX);
			RX_TRACE(cp->debug_enable, cp->debug_times, "SKB[%x] DA=%02x:%02x:%02x:%02x:%02x:%02x SA=%02x:%02x:%02x:%02x:%02x:%02x ethtype=%04x len=%d\n",(u32)skb&0xffff
				,skb->data[0],skb->data[1],skb->data[2],skb->data[3],skb->data[4],skb->data[5]
				,skb->data[6],skb->data[7],skb->data[8],skb->data[9],skb->data[10],skb->data[11]			
				,(skb->data[12]<<8)|skb->data[13],len);

			cp->rx_Mring[ring_num][rx_Mtail].addr = CPHYSADDR(new_skb->data);
			cp->rx_skb[ring_num][rx_Mtail].skb = new_skb;

			//dma_cache_inv((unsigned long)new_skb->data,(u32)new_skb->end-(u32)new_skb->data);
			dma_cache_inv((unsigned long)skb->data,skb->len);
			
			/*fastpath enter here.*/
#ifndef CONFIG_RTK_L34_ENABLE
#ifdef CONFIG_RTL865X_ETH_PRIV_SKB_ADV
			if (re8670_ff_enter(cp, skb, &rxInfo))
				goto rx_next;
			//printk("go normal path\n");
#endif
#endif//end of CONFIG_RTK_L34_ENABLE
			re8670_rx_software(cp, skb, &rxInfo);
rx_next:
			desc->opts1 = (DescOwn | cp->rx_buf_sz) | ((rx_Mtail == (cp->re8670_rx_ring_size[ring_num] - 1))?RingEnd:0);
			updateGmacFlowControl(rx_Mtail,ring_num);
			rx_Mtail = NEXT_RX(rx_Mtail, cp->re8670_rx_ring_size[ring_num]);
			RXDBG_TIMES_UPDATE(cp);
#ifdef RX_NAPI_MODE
			if(++rx_packets_cnt >= cp->napi_budget)
			{
				cp->rx_Mtail[ring_num] = rx_Mtail;
				GMAC_SPIN_UNLOCK(&cp->rx_lock);
				return rx_packets_cnt;
			}
#endif
		}
		cp->rx_Mtail[ring_num] = rx_Mtail;

#ifdef RX_NAPI_MODE
		if(rx_work <= 0){
			napi_schedule(&cp->napi);
		}
#else
		if(rx_work <= 0){
			tasklet_hi_schedule(&cp->rx_tasklets);
		}
#endif
#ifdef RX_MRING_INT_SPLIT
	}
#endif

#ifndef RX_NAPI_MODE
	unmask_rx_int();
#endif
	GMAC_SPIN_UNLOCK(&cp->rx_lock); 
#ifdef RX_NAPI_MODE
	return rx_packets_cnt;
#endif
}

#ifdef RX_NAPI_MODE
#ifdef RX_NAPI_MODE_DEBUG
#define MAX_NAPI_STATISTIC_NUM	2000
unsigned int napi_statistic[MAX_NAPI_STATISTIC_NUM] = {0};
#endif

static int re8670_poll(struct napi_struct *napi, int budget)
{
	struct re_private *cp = &re_private_data;
	int total_received_pkts = 0;
	u16 status;
	
	total_received_pkts = re8670_rx(cp);
#ifdef RX_NAPI_MODE_DEBUG
	napi_statistic[total_received_pkts]++;
#endif
	if(total_received_pkts < budget) 
	{
		napi_complete_done(napi, total_received_pkts);
		/* do not diable interrupt if we got bad packet */
		unmask_rx_int();
		cp->cp_stats.rx_napi_interrupt++;
		return 0;
	}
	else
	{
		cp->cp_stats.rx_napi_poll++;
		status = read_isr_status(cp);
	}

	return total_received_pkts;
}
#endif

__IRAM_NIC
static irqreturn_t re8670_interrupt(int irq, void *re_private_ptr, struct pt_regs *regs)
{
	struct re_private *cp = re_private_ptr;
	u16 status = read_isr_status(cp);

	if (!status)  
	{
		//printk("%s: no status indicated in interrupt, weird!\n", __func__);	//shlee 2.6
		return IRQ_RETVAL(IRQ_NONE);
	}

	if (status & RX_ALL) {

		if(status & RER_RUNT){
			cp->cp_stats.rer_runt++;
		}
		if(status & RER_OVF){
			cp->cp_stats.rer_ovf++;
		}
		if(status & RDU_ALL){
			cp->cp_stats.rdu++;
		}
		mask_rx_int();
#ifdef RX_NAPI_MODE
		napi_schedule(&cp->napi);
#else
		tasklet_hi_schedule(&cp->rx_tasklets);
#endif
	}

#ifdef KERNEL_SOCKET
	if(status & TOK)
	{
//		printk("TX OK...recycle\n");
		tasklet_hi_schedule(&cp->tx_tasklets);
	}	
#endif	
	clear_isr(cp, status);

	return IRQ_RETVAL(IRQ_HANDLED);
}

static inline void updateTxStatic(struct sk_buff *skb){
	DEVPRIV(skb->dev)->net_stats.tx_packets++;
	DEVPRIV(skb->dev)->net_stats.tx_bytes += skb->len;
}

#ifdef KERNEL_SOCKET
atomic_t re8670_tx_lock=ATOMIC_INIT(0);
#include <linux/inet.h>

#if 1
#define TCP_SOCKET
#else
#define UDP_SOCKET
#endif

void kernel_socket(struct work_struct *data);


extern atomic_t zero_copy_alloc;
DECLARE_WAIT_QUEUE_HEAD(wqh);

void kernel_socket(struct work_struct *data2)
{
	struct socket *clientsocket=NULL;
	struct sockaddr_in to;
	struct msghdr msg;
	struct iovec iov;
	u8 *data;
	int data_len;
	mm_segment_t oldfs;
	int len;
	long file_size=100*1024*1024;
//	long file_size=512*1024;

	long start_t,end_t;
	

	/* socket to send data */
#ifdef TCP_SOCKET
	int i,error;
	if (sock_create(PF_INET, SOCK_STREAM, IPPROTO_TCP, &clientsocket) < 0) {
		printk( KERN_ERR "server: Error creating tcp clientsocket.n" );
		return;
	}
#elif defined(UDP_SOCKET)
	if (sock_create(PF_INET, SOCK_DGRAM, IPPROTO_UDP, &clientsocket) < 0) {
		printk( KERN_ERR "server: Error creating udp clientsocket.n" );
		return;
	}
#endif	

	/* generate answer message */
	memset(&to,0, sizeof(to));
	to.sin_family = AF_INET;
	to.sin_addr.s_addr = in_aton("192.168.150.117");  
	to.sin_port = htons((unsigned short)1234);

#ifdef TCP_SOCKET

	error = clientsocket->ops->connect(clientsocket,(struct sockaddr*)&to,sizeof(to),0);
	if(error<0)
	{
		printk("Error connecting client socket to server: %i.\n",error);
		return;
	}

#endif

	memset(&msg,0,sizeof(msg));
	msg.msg_name = &to;
	msg.msg_namelen = sizeof(to);
	
	/* send the message */
	msg.msg_control = NULL;
	msg.msg_controllen = 0;
	msg.msg_iov = &iov;
	msg.msg_iovlen = 1;
	msg.msg_flags = MSG_NOSIGNAL;//0/*MSG_DONTWAIT*/;


	oldfs = get_fs();

	start_t=jiffies;

#ifdef TCP_SOCKET
	data=(u8*)kmalloc(65535,GFP_KERNEL);
	if(data==NULL) printk("alloc failed\n");
	for(i=0;i<65500;i+=2)
	{
		data[i]=(i>>8)&0xff;
		data[i+1]=(i&0xff);
	}
		
#endif

	while(1)
	{
#ifdef TCP_SOCKET	
#else
		if(atomic_read(&zero_copy_alloc)>262144)
		{
			//wait_event(wqh,(volatile int *)zero_copy_alloc<262144);
			DEFINE_WAIT(__wait);
			for(;;)
			{
				prepare_to_wait(&wqh,&__wait,TASK_INTERRUPTIBLE);
				if(atomic_read(&zero_copy_alloc)<262144)
					break;
				//printk("sleep zero_copy_alloc=%d\n",atomic_read(&zero_copy_alloc));
				//schedule_timeout(500);
				schedule();
			}
//			printk("wake\n");
			finish_wait(&wqh,&__wait);
		}

		data=kmalloc(65535,GFP_KERNEL); //: don't free this memory manually, this memory is free in skbuff.c:skb_release_data()		
		if(data==NULL) printk("alloc failed\n");
//		else printk("kmalloc %x here zero_copy_alloc=%x\n",(u32)data,zero_copy_alloc);	
#endif		

		

#ifdef TCP_SOCKET 
		//data_len=65160; // 65160 is multiple of 1448 (mss) , 1448+12(tcp opt)+40(ip+tcp)+14(eth)=1514
		data_len=64240; // 64240 is multiple of 1460 (mss) , 1460+40(ip+tcp)+14(eth)=1514 (disable tcp timestamp)
#else
		data_len=65400;
#endif
		
		/* send the message */
		iov.iov_base = data;
		iov.iov_len  = data_len;
		
		/* adjust memory boundaries */	
		set_fs(KERNEL_DS);
		
		len = sock_sendmsg(clientsocket, &msg, data_len);
		
		if(len<0) { printk("error at %d\n",len);break;}
		else
		{
//			printk("send len=%d\n",len);

		}
		
		file_size-=len;
		set_fs(oldfs);
		
		if(file_size<=0) break;
	}
	
	end_t=jiffies;


#ifdef TCP_SOCKET
	kfree(data);
#endif
	

	/* free the initial skb */
	printk("finished!! diff_jiffies=%ld\n",end_t-start_t);

	//close
	if (clientsocket)
		sock_release(clientsocket);

}

#endif

void nic_tx_ring_dump(struct seq_file *seq);
void nic_rx_ring_dump(struct seq_file *seq);


__IRAM_NIC void re8670_tx (struct re_private *cp,int ring_num)
{
	unsigned tx_tail= cp->tx_Mhqtail[ring_num];
	u32 status;
	struct sk_buff *skb;

	if(unlikely(cp->eth_close))
		return;
	
#ifdef KERNEL_SOCKET
	if(atomic_read(&re8670_tx_lock)==1) return;
	atomic_set(&re8670_tx_lock,1);
#endif	

	while (!((status = (cp->tx_Mhqring[ring_num][tx_tail].opts1))& DescOwn)) {
		if (tx_tail == cp->tx_Mhqhead[ring_num])
			break;

		skb = cp->tx_skb[ring_num][tx_tail].skb;

#ifdef CONFIG_REALTEK_HW_LSO
		//printk("skb=%x tx_tail=%d\n",(u32)skb,tx_tail);
		while((u32)skb==0xffffffff) //skb is last_frag in mfrag_skb.
		{
			cp->tx_skb[ring_num][tx_tail].skb=NULL;
			tx_tail = NEXT_TX(tx_tail,cp->re8670_tx_ring_size[ring_num]); //: this skb is many frags skb, just free once.
			skb = cp->tx_skb[ring_num][tx_tail].skb;
			//printk("skb=%x tx_tail=%d\n",(u32)skb,tx_tail);			
			status = cp->tx_Mhqring[ring_num][tx_tail].opts1;			
			if(status & DescOwn) break;
		}

		if(status & DescOwn) break;
		if(skb==NULL) break;
#else
		if (unlikely(!skb))   
			break;
#endif
		updateTxStatic(skb);	
				
		dev_kfree_skb_any(skb); 
		cp->tx_skb[ring_num][tx_tail].skb = NULL;
		
		
		tx_tail = NEXT_TX(tx_tail,cp->re8670_tx_ring_size[ring_num]);

#ifdef KERNEL_SOCKET		
		wake_up(&wqh);
#endif

	}
	cp->tx_Mhqtail[ring_num]=tx_tail;

	if (netif_queue_stopped(cp->dev) && (TX_HQBUFFS_AVAIL(cp,ring_num) > (MAX_SKB_FRAGS + 1)))
		netif_wake_queue(cp->dev);

#ifdef KERNEL_SOCKET
	atomic_set(&re8670_tx_lock,0);
#endif	

}

#ifdef KERNEL_SOCKET
__IRAM_NIC void re8670_tx_all (struct re_private *cp)
{
	re8670_tx(cp,0);
}
#endif

__IRAM_NIC void checkTXDesc(int ring_num)
{
	struct re_private *cp = DEV2CP(eth_net_dev);
	if (likely(!atomic_read(&lock_tx_tail))) {
		atomic_set(&lock_tx_tail, 1);
        re8670_tx(cp,ring_num);
		atomic_set(&lock_tx_tail, 0);
	}
}

#ifdef CONFIG_REALTEK_HW_LSO
#if LINUX_VERSION_CODE >= KERNEL_VERSION(5,4,0)
void re8670_mFrag_xmit(struct sk_buff *skb, struct re_private *cp, unsigned *entry, struct tx_info* ptxInfo, int ring_num)
{
	int addi_l2_len = 0;
	unsigned first_entry;
	u32 first_len;
	struct sk_buff *new_skb;
	struct tx_info* first_txd;
	struct tx_info* txd;
	int frag;
#ifdef HW_LSO_ENABLE
	int mtu;
#endif

	struct ethhdr *eth = eth_hdr(skb);
	if (eth && (eth->h_proto == htons(0x8100))) {
		addi_l2_len += VLAN_HLEN;
	}

	if (skb->protocol == htons(ETH_P_PPP_SES)) {
		addi_l2_len += 8;
	}

	if (likely((skb->len - skb->data_len) != (RE8670_HW_LSO_FS_TX_STUCK_LEN+addi_l2_len) 
		&& (skb->len - skb->data_len) != RE8670_HW_LSO_FS_TX_STUCK_LEN_1))
	{
#ifdef CONFIG_REALTEK_HW_LSO			
		cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
#else
		cp->tx_skb[ring_num][*entry].skb = skb;
#endif
		cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)skb->data;
		cp->tx_skb[ring_num][*entry].frag = 1;

		first_txd = &cp->tx_Mhqring[ring_num][*entry];
		if(ptxInfo)
		{
			memcpy(first_txd, ptxInfo, sizeof(struct tx_info));
		}

		first_txd->addr = (skb->data);
#ifdef HW_LSO_ENABLE
		mtu = re8670_get_mtu(skb, cp);
		if(mtu && (skb->len-14) > mtu)
		{
			first_txd->opts4.bit.lgsen = 1;
			first_txd->opts4.bit.lgmtu = mtu; //real MTU
		}
		else
		{
			first_txd->opts4.bit.lgsen = 0;
			first_txd->opts4.bit.lgmtu = 0;
		}
#endif
		dma_cache_wback_inv((unsigned long)skb->data, (skb->len - skb->data_len));
		first_txd->opts1.bit.fs = 1;
		first_txd->opts1.bit.ls = 0;
		first_txd->opts1.bit.crc = 1;
		first_txd->opts1.bit.ipcs = 1;
		first_len = (skb->len - skb->data_len);
		first_txd->opts1.bit.data_length = first_len;	
		first_txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
		first_txd->opts1.bit.own = 0;
		first_entry = *entry;
#ifdef TX_RING_DEBUG
		if(cp->tx_ring_backup_debug)
		{
			DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
			memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
			memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], skb->data, (skb->len - skb->data_len));
			apply_to_txdesc(dbg_txd, first_txd);
			dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
		}
#endif
		dma_cache_wback_inv(first_txd, sizeof(struct tx_info)); 

		*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
		for (frag = 0; frag < skb_shinfo(skb)->nr_frags; frag++) {
			skb_frag_t *this_frag = &skb_shinfo(skb)->frags[frag];
			u32 len, mapping, new_skb_len;

#if defined(LINUX_SG_ENABLE) && defined(NIC_DESC_ACCELERATE_FOR_SG)
			u32 first_data_mapping;
			u32 next_mapping;
			skb_frag_t *next_frag = &skb_shinfo(skb)->frags[frag+1];
			if((frag+1) == skb_shinfo(skb)->nr_frags) next_frag=NULL;

			len=0;
			mapping = (u32)page_address(skb_frag_page(this_frag))+skb_frag_off(this_frag);
			first_data_mapping=mapping;

			while(next_frag)
			{
				next_mapping=(u32)page_address(skb_frag_page(next_frag))+skb_frag_off(next_frag);
				if(next_mapping==skb_frag_size(this_frag)+mapping)
				{
					len += skb_frag_size(this_frag);
					this_frag=next_frag;
					mapping=next_mapping;
					++frag;
					next_frag=&skb_shinfo(skb)->frags[frag+1];
					if((frag+1) == skb_shinfo(skb)->nr_frags) next_frag=NULL;
				}
				else //the data is not continuously
				{
					break;
				}
			}
			len+=skb_frag_size(this_frag);
			//first_data_mapping |= UNCACHE_MASK; //tysu: disable uncache
			mapping=first_data_mapping;
#else
			len = skb_frag_size(this_frag);
			//mapping = (u32)page_address(this_frag->page)+skb_frag_off(this_frag)|UNCACHE_MASK;
			struct page *this_frag_page = skb_frag_page(this_frag);
			mapping = (u32)page_address(this_frag_page->p)+skb_frag_off(this_frag); //tysu: disable uncache
#endif
			txd = &cp->tx_Mhqring[ring_num][*entry];
			if(ptxInfo)
			{
				memcpy(txd, ptxInfo, sizeof(struct tx_info));
			}
			txd->addr = (mapping);

#ifdef HW_LSO_ENABLE
			if(mtu && (skb->len-14) > mtu)
			{
				txd->opts4.bit.lgsen = 1;
				txd->opts4.bit.lgmtu = mtu; //real MTU
			}
			else
			{
				txd->opts4.bit.lgsen = 0;
				txd->opts4.bit.lgmtu = 0;
			}
#endif
			dma_cache_wback_inv((unsigned long)mapping, len);
			txd->opts1.bit.fs = 0;
			if(frag != skb_shinfo(skb)->nr_frags-1)
			{
				if (!frag && ((mtu+ETH_HLEN) > first_len) && (len <= ((mtu+ETH_HLEN) - first_len)))
				{
					new_skb = dev_alloc_skb(skb->len);
					if(new_skb)
					{
						new_skb->dev = skb->dev;
						cp->tx_skb[ring_num][first_entry].skb = new_skb;
						//first_data_mapping = (new_skb->data);
						txd->addr = (new_skb->data);
						new_skb_len = len;
						this_frag = &skb_shinfo(skb)->frags[frag];
						memcpy((new_skb->data), (u32)page_address(skb_frag_page(this_frag))+skb_frag_off(this_frag), skb_frag_size(this_frag));
						while(new_skb_len <= ((mtu+ETH_HLEN) - first_len))
						{
							frag++;
							this_frag = &skb_shinfo(skb)->frags[frag];
							memcpy((new_skb->data + new_skb_len), (u32)page_address(skb_frag_page(this_frag))+skb_frag_off(this_frag), skb_frag_size(this_frag));
							new_skb_len += skb_frag_size(this_frag);
							if (frag != skb_shinfo(skb)->nr_frags-1)
							{
								txd->opts1.bit.ls = 0;
								cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
							}
							else
							{
								txd->opts1.bit.ls = 1;
								cp->tx_skb[ring_num][*entry].skb = skb;
								break;
							}
						}
						skb_put(new_skb, new_skb_len);
						len = new_skb_len;
						dma_cache_wback_inv(new_skb->data, new_skb->len);
					}
					else
					{
						txd->opts1.bit.ls = 0;
						cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
					}
				}
				else
				{
					txd->opts1.bit.ls = 0;
					cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
				}
			}
			else
			{
				txd->opts1.bit.ls = 1;
				cp->tx_skb[ring_num][*entry].skb = skb;
			}
			txd->opts1.bit.crc = 1;
			txd->opts1.bit.ipcs = 1;
			txd->opts1.bit.data_length = len;
			txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
			txd->opts1.bit.own = 1;
#ifdef TX_RING_DEBUG
			if(cp->tx_ring_backup_debug)
			{
				DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
				memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
				memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], mapping, len);
				apply_to_txdesc(dbg_txd, txd);
				dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
			}
#endif
			dma_cache_wback_inv(txd, sizeof(struct tx_info));

			//wmb();
			//msg_queue_print("i=%x %x s=%x %x l=%d\n",*(u8*)(txd->addr+0x12),*(u8*)(txd->addr+0x13),*(u8*)(txd->addr+0x32),*(u8*)(txd->addr+0x33),len);

#if defined(LINUX_SG_ENABLE) && defined(NIC_DESC_ACCELERATE_FOR_SG)			
			cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)first_data_mapping;
#else
			cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)mapping;
#endif
			cp->tx_skb[ring_num][*entry].frag = frag + 1;
			*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
		}

		first_txd->opts1.bit.own = 1;
		dma_cache_wback_inv(&(first_txd->opts1), sizeof(u32));
	}
	else
	{
		new_skb = dev_alloc_skb(skb->len);
		if(new_skb)
		{
			new_skb->dev = skb->dev;
			cp->tx_skb[ring_num][*entry].skb = new_skb;
			first_txd = &cp->tx_Mhqring[ring_num][*entry];
			if(ptxInfo)
			{
				memcpy(first_txd, ptxInfo, sizeof(struct tx_info));
			}

			first_txd->addr = (new_skb->data);
			memcpy(new_skb->data, skb->data, (skb->len - skb->data_len));
#ifdef HW_LSO_ENABLE
			mtu = re8670_get_mtu(skb, cp);
			if(mtu && (skb->len-14) > mtu)
			{
				first_txd->opts4.bit.lgsen = 1;
				first_txd->opts4.bit.lgmtu = mtu; //real MTU
			}
			else
			{
				first_txd->opts4.bit.lgsen = 0;
				first_txd->opts4.bit.lgmtu = 0;
			}
#endif
			first_txd->opts1.bit.fs = 1;
			first_txd->opts1.bit.ls = 1;
			first_txd->opts1.bit.crc = 1;
			first_txd->opts1.bit.ipcs = 1;
			first_len = (skb->len - skb->data_len);
			first_txd->opts1.bit.data_length = first_len;
			first_txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
			
			for (frag = 0; frag < skb_shinfo(skb)->nr_frags; frag++) {
				skb_frag_t *this_frag = &skb_shinfo(skb)->frags[frag];

				memcpy(new_skb->data + first_txd->opts1.bit.data_length, (u32)page_address(skb_frag_page(this_frag))+skb_frag_off(this_frag), skb_frag_size(this_frag));
				first_txd->opts1.bit.data_length += skb_frag_size(this_frag);
			}
			dma_cache_wback_inv((unsigned long)new_skb->data, first_txd->opts1.bit.data_length);
			first_txd->opts1.bit.own = 1;

			if(!first_txd->opts4.bit.lgsen && first_txd->opts1.bit.data_length > RE8670_MAX_ETH_FRAME_SIZE)
			{
				if(cp->tx_jumbo_frame_enabled || (first_txd->opts1.bit.data_length > RE8670_MAX_ETH_JUMBO_FRAME_SIZE))
				{
					dev_kfree_skb_any(new_skb);
					cp->tx_skb[ring_num][*entry].skb = skb;
					*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
					return;
				}
				else
				{
					first_txd->opts1.dw &= ~(IPCS|L4CS);
				}
			}

#ifdef TX_RING_DEBUG
			if(cp->tx_ring_backup_debug)
			{
				DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
				memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
				memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], skb->data, (skb->len - skb->data_len));
				apply_to_txdesc(dbg_txd, first_txd);
				dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
			}
#endif
			dma_cache_wback_inv(first_txd, sizeof(struct tx_info));
			dev_kfree_skb_any(skb);
		}
		else
		{
			cp->tx_skb[ring_num][*entry].skb = skb;
		}
		*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
	}
}

#else
void re8670_mFrag_xmit(struct sk_buff *skb, struct re_private *cp, unsigned *entry, struct tx_info* ptxInfo, int ring_num)
{
	int addi_l2_len = 0;
	unsigned first_entry;
	u32 first_len;
	struct sk_buff *new_skb;
	struct tx_info* first_txd;
	struct tx_info* txd;
	int frag;
#ifdef HW_LSO_ENABLE
	int mtu;
#endif

	struct ethhdr *eth = eth_hdr(skb);
	if (eth && (eth->h_proto == htons(0x8100))) {
		addi_l2_len += VLAN_HLEN;
	}

	if (skb->protocol == htons(ETH_P_PPP_SES)) {
		addi_l2_len += 8;
	}

	if (likely((skb->len - skb->data_len) != (RE8670_HW_LSO_FS_TX_STUCK_LEN+addi_l2_len) 
		&& (skb->len - skb->data_len) != RE8670_HW_LSO_FS_TX_STUCK_LEN_1))
	{
#ifdef CONFIG_REALTEK_HW_LSO			
		cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
#else
		cp->tx_skb[ring_num][*entry].skb = skb;
#endif
		cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)skb->data;
		cp->tx_skb[ring_num][*entry].frag = 1;

		first_txd = &cp->tx_Mhqring[ring_num][*entry];
		if(ptxInfo)
		{
			memcpy(first_txd, ptxInfo, sizeof(struct tx_info));
		}

		first_txd->addr = (skb->data);
#ifdef HW_LSO_ENABLE
		mtu = re8670_get_mtu(skb, cp);
		if(mtu && (skb->len-14) > mtu)
		{
			first_txd->opts4.bit.lgsen = 1;
			first_txd->opts4.bit.lgmtu = mtu; //real MTU
		}
		else
		{
			first_txd->opts4.bit.lgsen = 0;
			first_txd->opts4.bit.lgmtu = 0;
		}
#endif
		dma_cache_wback_inv((unsigned long)skb->data, (skb->len - skb->data_len));
		first_txd->opts1.bit.fs = 1;
		first_txd->opts1.bit.ls = 0;
		first_txd->opts1.bit.crc = 1;
		first_txd->opts1.bit.ipcs = 1;
		first_len = (skb->len - skb->data_len);
		first_txd->opts1.bit.data_length = first_len;	
		first_txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
		first_txd->opts1.bit.own = 0;
		first_entry = *entry;
#ifdef TX_RING_DEBUG
		if(cp->tx_ring_backup_debug)
		{
			DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
			memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
			memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], skb->data, (skb->len - skb->data_len));
			apply_to_txdesc(dbg_txd, first_txd);
			dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
		}
#endif
		dma_cache_wback_inv(first_txd, sizeof(struct tx_info)); 

		*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
		for (frag = 0; frag < skb_shinfo(skb)->nr_frags; frag++) {
			skb_frag_t *this_frag = &skb_shinfo(skb)->frags[frag];
			u32 len, mapping, new_skb_len;

#if defined(LINUX_SG_ENABLE) && defined(NIC_DESC_ACCELERATE_FOR_SG)
			u32 first_data_mapping;
			u32 next_mapping;
			skb_frag_t *next_frag = &skb_shinfo(skb)->frags[frag+1];
			if((frag+1) == skb_shinfo(skb)->nr_frags) next_frag=NULL;

			len=0;
			mapping = (u32)page_address(skb_frag_page(this_frag))+(u32)this_frag->page_offset;
			first_data_mapping=mapping;

			while(next_frag)
			{
				next_mapping=(u32)page_address(skb_frag_page(next_frag))+(u32)next_frag->page_offset;
				if(next_mapping==this_frag->size+mapping)
				{
					len += this_frag->size;
					this_frag=next_frag;
					mapping=next_mapping;
					++frag;
					next_frag=&skb_shinfo(skb)->frags[frag+1];
					if((frag+1) == skb_shinfo(skb)->nr_frags) next_frag=NULL;
				}
				else //the data is not continuously
				{
					break;
				}
			}
			len+=this_frag->size;
			//first_data_mapping |= UNCACHE_MASK; //tysu: disable uncache
			mapping=first_data_mapping;
#else
			len = this_frag->size;
			//mapping = (u32)page_address(this_frag->page)+(u32)this_frag->page_offset|UNCACHE_MASK;
			mapping = (u32)page_address(this_frag->page.p)+(u32)this_frag->page_offset; //tysu: disable uncache
#endif
			txd = &cp->tx_Mhqring[ring_num][*entry];
			if(ptxInfo)
			{
				memcpy(txd, ptxInfo, sizeof(struct tx_info));
			}
			txd->addr = (mapping);

#ifdef HW_LSO_ENABLE
			if(mtu && (skb->len-14) > mtu)
			{
				txd->opts4.bit.lgsen = 1;
				txd->opts4.bit.lgmtu = mtu; //real MTU
			}
			else
			{
				txd->opts4.bit.lgsen = 0;
				txd->opts4.bit.lgmtu = 0;
			}
#endif
			dma_cache_wback_inv((unsigned long)mapping, len);
			txd->opts1.bit.fs = 0;
			if(frag != skb_shinfo(skb)->nr_frags-1)
			{
				if (!frag && ((mtu+ETH_HLEN) > first_len) && (len <= ((mtu+ETH_HLEN) - first_len)))
				{
					new_skb = dev_alloc_skb(skb->len);
					if(new_skb)
					{
						new_skb->dev = skb->dev;
						cp->tx_skb[ring_num][first_entry].skb = new_skb;
						//first_data_mapping = (new_skb->data);
						txd->addr = (new_skb->data);
						new_skb_len = len;
						this_frag = &skb_shinfo(skb)->frags[frag];
						memcpy((new_skb->data), (u32)page_address(skb_frag_page(this_frag))+(u32)this_frag->page_offset, this_frag->size);
						while(new_skb_len <= ((mtu+ETH_HLEN) - first_len))
						{
							frag++;
							this_frag = &skb_shinfo(skb)->frags[frag];
							memcpy((new_skb->data + new_skb_len), (u32)page_address(skb_frag_page(this_frag))+(u32)this_frag->page_offset, this_frag->size);
							new_skb_len += this_frag->size;
							if (frag != skb_shinfo(skb)->nr_frags-1)
							{
								txd->opts1.bit.ls = 0;
								cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
							}
							else
							{
								txd->opts1.bit.ls = 1;
								cp->tx_skb[ring_num][*entry].skb = skb;
								break;
							}
						}
						skb_put(new_skb, new_skb_len);
						len = new_skb_len;
						dma_cache_wback_inv(new_skb->data, new_skb->len);
					}
					else
					{
						txd->opts1.bit.ls = 0;
						cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
					}
				}
				else
				{
					txd->opts1.bit.ls = 0;
					cp->tx_skb[ring_num][*entry].skb = (struct sk_buff *)0xffffffff;
				}
			}
			else
			{
				txd->opts1.bit.ls = 1;
				cp->tx_skb[ring_num][*entry].skb = skb;
			}
			txd->opts1.bit.crc = 1;
			txd->opts1.bit.ipcs = 1;
			txd->opts1.bit.data_length = len;
			txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
			txd->opts1.bit.own = 1;
#ifdef TX_RING_DEBUG
			if(cp->tx_ring_backup_debug)
			{
				DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
				memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
				memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], mapping, len);
				apply_to_txdesc(dbg_txd, txd);
				dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
			}
#endif
			dma_cache_wback_inv(txd, sizeof(struct tx_info));

			//wmb();
			//msg_queue_print("i=%x %x s=%x %x l=%d\n",*(u8*)(txd->addr+0x12),*(u8*)(txd->addr+0x13),*(u8*)(txd->addr+0x32),*(u8*)(txd->addr+0x33),len);

#if defined(LINUX_SG_ENABLE) && defined(NIC_DESC_ACCELERATE_FOR_SG)			
			cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)first_data_mapping;
#else
			cp->tx_skb[ring_num][*entry].mapping = (dma_addr_t)mapping;
#endif
			cp->tx_skb[ring_num][*entry].frag = frag + 1;
			*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
		}

		first_txd->opts1.bit.own = 1;
		dma_cache_wback_inv(&(first_txd->opts1), sizeof(u32));
	}
	else
	{
		new_skb = dev_alloc_skb(skb->len);
		if(new_skb)
		{
			new_skb->dev = skb->dev;
			cp->tx_skb[ring_num][*entry].skb = new_skb;
			first_txd = &cp->tx_Mhqring[ring_num][*entry];
			if(ptxInfo)
			{
				memcpy(first_txd, ptxInfo, sizeof(struct tx_info));
			}

			first_txd->addr = (new_skb->data);
			memcpy(new_skb->data, skb->data, (skb->len - skb->data_len));
#ifdef HW_LSO_ENABLE
			mtu = re8670_get_mtu(skb, cp);
			if(mtu && (skb->len-14) > mtu)
			{
				first_txd->opts4.bit.lgsen = 1;
				first_txd->opts4.bit.lgmtu = mtu; //real MTU
			}
			else
			{
				first_txd->opts4.bit.lgsen = 0;
				first_txd->opts4.bit.lgmtu = 0;
			}
#endif
			first_txd->opts1.bit.fs = 1;
			first_txd->opts1.bit.ls = 1;
			first_txd->opts1.bit.crc = 1;
			first_txd->opts1.bit.ipcs = 1;
			first_len = (skb->len - skb->data_len);
			first_txd->opts1.bit.data_length = first_len;
			first_txd->opts1.bit.eor = (*entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? 1 : 0;
			
			for (frag = 0; frag < skb_shinfo(skb)->nr_frags; frag++) {
				skb_frag_t *this_frag = &skb_shinfo(skb)->frags[frag];

				memcpy(new_skb->data + first_txd->opts1.bit.data_length, (u32)page_address(skb_frag_page(this_frag))+(u32)this_frag->page_offset, this_frag->size);
				first_txd->opts1.bit.data_length += this_frag->size;
			}
			dma_cache_wback_inv((unsigned long)new_skb->data, first_txd->opts1.bit.data_length);
			first_txd->opts1.bit.own = 1;

			if(!first_txd->opts4.bit.lgsen && first_txd->opts1.bit.data_length > RE8670_MAX_ETH_FRAME_SIZE)
			{
				if(cp->tx_jumbo_frame_enabled || (first_txd->opts1.bit.data_length > RE8670_MAX_ETH_JUMBO_FRAME_SIZE))
				{
					dev_kfree_skb_any(new_skb);
					cp->tx_skb[ring_num][*entry].skb = skb;
					*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
					return;
				}
				else
				{
					first_txd->opts1.dw &= ~(IPCS|L4CS);
				}
			}

#ifdef TX_RING_DEBUG
			if(cp->tx_ring_backup_debug)
			{
				DMA_TX_DESC  *dbg_txd = &cp->rtl8686_tx_ring_debug[ring_num].txDescriptor[*entry];
				memset(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], 0 , TX_RING_DEBUG_BUFFER_SIZE);
				memcpy(&cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry], skb->data, (skb->len - skb->data_len));
				apply_to_txdesc(dbg_txd, first_txd);
				dbg_txd->addr = &cp->rtl8686_tx_ring_debug[ring_num].dataBuffer[*entry];
			}
#endif
			dma_cache_wback_inv(first_txd, sizeof(struct tx_info));
			dev_kfree_skb_any(skb);
		}
		else
		{
			cp->tx_skb[ring_num][*entry].skb = skb;
		}
		*entry = NEXT_TX(*entry, cp->re8670_tx_ring_size[ring_num]);
	}
}
#endif
#endif

#ifdef CONFIG_PORT_MIRROR
void nic_tx_mirror(struct sk_buff *skb)
{
	re8670_start_xmit(skb, eth_net_dev);
}
#endif

static 
__IRAM_NIC
void	tx_additional_setting(struct sk_buff *skb, struct net_device *dev, struct tx_info *pTxInfo){
#ifndef RE8686_VERIFY
	_tx_additional_setting(skb, dev, pTxInfo);
#else
	tx_additional_setting_verify_version(skb, dev, pTxInfo);
#endif

}

static inline void kick_tx(int ring_num)
{	
	ring_num = idx_sw2hw(ring_num);
	
	switch(ring_num){
		case 0:
		case 1:
		case 2:
		case 3:
			RTL_W32(IO_CMD, RTL_R32(IO_CMD)|(1 << ring_num));
			break;
		case 4:
			RTL_W32(IO_CMD1, RTL_R32(IO_CMD1)|TX_POLL5);
			break;
		default:
			printk("%s %d: wrong ring num %d\n", __func__, __LINE__, ring_num);
			break;
	}
}

static inline void apply_to_txdesc(DMA_TX_DESC  *txd, struct tx_info *pTxInfo){
	txd->addr = pTxInfo->addr;
	txd->opts2 = pTxInfo->opts2.dw;
	txd->opts3 = pTxInfo->opts3.dw;
	txd->opts4 = pTxInfo->opts4.dw;
	//must be last write....
	wmb();
	txd->opts1 = pTxInfo->opts1.dw;
}

__IRAM_NIC
void do_txInfoMask(struct tx_info* pTxInfo, struct tx_info* ptx, struct tx_info* ptxMask){
	if(ptxMask && ptx){
		if(ptxMask->opts1.dw)
		{
			pTxInfo->opts1.dw &= (~ptxMask->opts1.dw);
			pTxInfo->opts1.dw |= (ptx->opts1.dw & ptxMask->opts1.dw);
		}
		if(ptxMask->opts2.dw)
		{
			pTxInfo->opts2.dw &= (~ptxMask->opts2.dw);
			pTxInfo->opts2.dw |= (ptx->opts2.dw & ptxMask->opts2.dw);
		}
		if(ptxMask->opts3.dw)
		{
			pTxInfo->opts3.dw &= (~ptxMask->opts3.dw);
			pTxInfo->opts3.dw |= (ptx->opts3.dw & ptxMask->opts3.dw);
		}
		if(ptxMask->opts4.dw)
		{
			pTxInfo->opts4.dw &= (~ptxMask->opts4.dw);
			pTxInfo->opts4.dw |= (ptx->opts4.dw & ptxMask->opts4.dw);
		}
	}
}

__IRAM_NIC int do_icmpreplay_check(struct sk_buff *skb)
{
	u16 off=12;
	if((*(u16*)(skb->data+off))==htons(0x8100))//CTAG
		off+=4;
	if(((*(u16*)(skb->data+off))==htons(0x8863))||((*(u16*)(skb->data+off))==htons(0x8864)))//PPPoE
		off+=8;
	// pointer to ip header
	if(((*(u16*)(skb->data+off))==htons(0x0800))||((*(u16*)(skb->data+off))==htons(0x0021)))//IPv4 or IPv4 with PPPoE
	{
		if(skb->data[off+11]  == 0x1 && skb->data[off+22] == 0x0) // ICMP
		{
			int idx = 0;
			int ipLen = ((skb->data[off+2]&0xf)<<2);
			int l4Len = ((skb->data[off+4] << 16) + skb->data[off+5])-ipLen;
			// if header and payload are all zero , set checksum to 0xffff directly.(special case)
			off+=ipLen+2; // ipv4 header + packet type (0x0800 or 0x0021)
			if(*(u16*)(skb->data+off)!=0x0)return 0;        //icmp type and code
			for(idx = 4 ; idx<l4Len; idx++)
			        if(skb->data[off+idx] != 0x0)
			                return 0;
			skb->data[off+2] = skb->data[off+3] = 0xff;
			return 1;
		}
		else
			return 0;
	}
	else 
		return 0;
	
	return 0;
}

int re8686_send_with_txInfo_and_mask(struct sk_buff *skb, struct tx_info* ptxInfo, int ring_num, struct tx_info* ptxInfoMask)
{
	struct net_device *dev = eth_net_dev;
	struct re_private *cp = DEV2CP(dev);
	unsigned entry;
	u32 eor;
	struct tx_info local_txInfo={{{0}},0,{{0}},{{0}}};
#ifdef HW_LSO_ENABLE
	int mtu;
#endif

	skb->dev = dev;
	//save ptxInfo, now we only need to save opts1 and opts2
	if(ptxInfo!=NULL)memcpy(&local_txInfo, ptxInfo, sizeof(struct tx_info));

	ETHDBG_PRINT(cp->debug_enable, cp->debug_times, RTL8686_SKB_TX, "tx %s\n", dev->name);
	SKB_DBG(skb, cp->debug_enable, cp->debug_times, RTL8686_SKB_TX);
	
	cp->cp_stats.tx_sw_num++;
	checkTXDesc(ring_num);

	if(unlikely(cp->eth_close == 1)) {
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		return -1;
	}

	GMAC_SPIN_LOCK(&cp->tx_lock);

	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= (skb_shinfo(skb)->nr_frags + 1)))
	{
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		cp->cp_stats.tx_no_desc++;
		GMAC_SPIN_UNLOCK(&cp->tx_lock);
		return -1;
	}

	entry = cp->tx_Mhqhead[ring_num];    

	eor = (entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? RingEnd : 0;
	if (skb_shinfo(skb)->nr_frags == 0) {
		u32 len;
		DMA_TX_DESC  *txd;
		txd = &cp->tx_Mhqring[ring_num][entry];    

		len = skb->len;		
		// Kaohj --- invalidate DCache before NIC DMA
		if(len > 0)
			dma_cache_wback_inv((unsigned long)skb->data, len);
		if(do_icmpreplay_check(skb) == 1) 
		{
			ptxInfo->opts1.dw &= ~(L4CS);
			if(len > 0)
				dma_cache_wback_inv((unsigned long)skb->data, len);
		}
		cp->tx_skb[ring_num][entry].skb = skb;
		cp->tx_skb[ring_num][entry].mapping = (dma_addr_t)(skb->data);
		cp->tx_skb[ring_num][entry].frag = 0;

		//default setting, always need this
		local_txInfo.addr = (u32)(skb->data);

		//[step1] opts1 clear & set init value
		local_txInfo.opts1.dw &= ~(RingEnd|0x1ffff|DescOwn|FirstFrag|LastFrag|TxCRC|IPCS);
		local_txInfo.opts1.dw |= (eor|len|DescOwn|FirstFrag|LastFrag|TxCRC|IPCS);

		//[step2] opts1 might be changed by some additional setting or parameter ptxInfo
		//plz put tx additional setting into this function
		tx_additional_setting(skb, dev, &local_txInfo);
		do_txInfoMask(&local_txInfo, ptxInfo, ptxInfoMask);

		//[step3] HW LSO or jumbo frame decision
#ifdef HW_LSO_ENABLE
		local_txInfo.opts4.bit.lgsen = 0;
		mtu = re8670_get_mtu(skb, cp);
		if(skb_is_gso(skb) && mtu && (skb->len-14) > mtu)
		{
			local_txInfo.opts4.bit.lgsen = 1;
			local_txInfo.opts4.bit.lgmtu = mtu; //real MTU
		}
		else
#endif
		if(skb->len > RE8670_MAX_ETH_FRAME_SIZE)
		{
			if(!cp->tx_jumbo_frame_enabled || (skb->len >= RE8670_MAX_ETH_JUMBO_FRAME_SIZE))
			{
				//memDump(skb->data, (skb->len > NUM2PRINT)?NUM2PRINT : skb->len, "TX SKB LEN > 1522", RTL8686_MEM_DUMP_FORMAT_ALL);
				DEVPRIV(skb->dev)->net_stats.tx_dropped++;
				dev_kfree_skb_any(skb);
				GMAC_SPIN_UNLOCK(&cp->tx_lock);
				return -1;
			}
			else
			{
				local_txInfo.opts1.dw &= ~(IPCS|L4CS);
			}
		}

		TXINFO_DBG(cp, &local_txInfo);

		//apply to txdesc
		apply_to_txdesc(txd, &local_txInfo);

		TX_TRACE(cp->debug_enable, cp->debug_times, "FROM_FWD[%x] DA=%02x:%02x:%02x:%02x:%02x:%02x SA=%02x:%02x:%02x:%02x:%02x:%02x ethtype=%04x len=%d VlanAct=%d Vlan=%d Pri=%d ExtSpa=%d TxPmsdk=0x%x L34Keep=%x PON_SID=%d\n",
			(u32)skb&0xffff,
			skb->data[0],skb->data[1],skb->data[2],skb->data[3],skb->data[4],skb->data[5],
			skb->data[6],skb->data[7],skb->data[8],skb->data[9],skb->data[10],skb->data[11],
			(skb->data[12]<<8)|skb->data[13],skb->len,
			local_txInfo.opts2.bit.tx_vlan_action,
			local_txInfo.opts2.bit.vidh<<8|local_txInfo.opts2.bit.vidl,
			local_txInfo.opts2.bit.prio,
			local_txInfo.opts3.bit.extspa,
			local_txInfo.opts3.bit.tx_portmask,
			local_txInfo.opts3.bit.l34_keep,
			local_txInfo.opts3.bit.tx_dst_stream_id);
		
		entry = NEXT_TX(entry,cp->re8670_tx_ring_size[ring_num]);
	} 
#ifdef CONFIG_REALTEK_HW_LSO
	else {
		re8670_mFrag_xmit(skb, cp, &entry, NULL, ring_num);
	}
#endif

	cp->tx_Mhqhead[ring_num] = entry;

	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= 1))
		netif_stop_queue(dev);

	//for memory controller's write buffer
	write_buffer_flush();
	mb();
	cp->cp_stats.tx_hw_num++;

#if LINUX_VERSION_CODE <= KERNEL_VERSION(4,4,0)
	dev->trans_start = jiffies;
#endif
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,1,0)
	netdev_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#else
	netdev_core_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#endif
	sk_pacing_shift_update(skb->sk, 8);
	
	GMAC_SPIN_UNLOCK(&cp->tx_lock);

	kick_tx(ring_num);

	return 0;
}
EXPORT_SYMBOL(re8686_send_with_txInfo_and_mask);

__IRAM_NIC
int re8686_send_with_txInfo(struct sk_buff *skb, struct tx_info* ptxInfo, int ring_num)
{
	struct net_device *dev = eth_net_dev;
	struct re_private *cp = DEV2CP(dev);
	unsigned entry;
	u32 eor;
#ifdef HW_LSO_ENABLE
	int mtu;
#endif

	skb->dev = dev;

	ETHDBG_PRINT(cp->debug_enable, cp->debug_times, RTL8686_SKB_TX, "tx %s\n", dev->name);
	SKB_DBG(skb, cp->debug_enable, cp->debug_times, RTL8686_SKB_TX);
	
	cp->cp_stats.tx_sw_num++;
	checkTXDesc(ring_num);

	if(unlikely(cp->eth_close == 1)) {
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		return -1;
	}

	GMAC_SPIN_LOCK(&cp->tx_lock);

	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= (skb_shinfo(skb)->nr_frags + 1)))
	{
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		cp->cp_stats.tx_no_desc++;
		GMAC_SPIN_UNLOCK(&cp->tx_lock);
		return -1;
	}

	entry = cp->tx_Mhqhead[ring_num];	 

	eor = (entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? RingEnd : 0;
	if (skb_shinfo(skb)->nr_frags == 0) {
		u32 len;
		DMA_TX_DESC  *txd;
		txd = &cp->tx_Mhqring[ring_num][entry];    

		len = skb->len; 	
		// Kaohj --- invalidate DCache before NIC DMA
		if(len > 0)
			dma_cache_wback_inv((unsigned long)skb->data, len);
		if(do_icmpreplay_check(skb) == 1) 
		{
			ptxInfo->opts1.dw &= ~(L4CS);
			if(len > 0)
				dma_cache_wback_inv((unsigned long)skb->data, len);
		}
		cp->tx_skb[ring_num][entry].skb = skb;
		cp->tx_skb[ring_num][entry].mapping = (dma_addr_t)(skb->data);
		cp->tx_skb[ring_num][entry].frag = 0;

		//default setting, always need this
		ptxInfo->addr = (u32)(skb->data);	
		
		//[step1] opts1 clear & set init value
		ptxInfo->opts1.dw &= ~(RingEnd|0x1ffff|DescOwn|FirstFrag|LastFrag|TxCRC|IPCS);
		ptxInfo->opts1.dw |= (eor|len|DescOwn|FirstFrag|LastFrag|TxCRC|IPCS);

		//[step2] HW LSO or jumbo frame decision
#ifdef HW_LSO_ENABLE
		ptxInfo->opts4.bit.lgsen = 0;
		mtu = re8670_get_mtu(skb, cp);
		if(skb_is_gso(skb) && mtu && (skb->len-14) > mtu)
		{
			ptxInfo->opts4.bit.lgsen = 1;
			ptxInfo->opts4.bit.lgmtu = mtu; //real MTU
		}
		else
#endif
		if(skb->len > RE8670_MAX_ETH_FRAME_SIZE)
		{
			if(!cp->tx_jumbo_frame_enabled || (skb->len >= RE8670_MAX_ETH_JUMBO_FRAME_SIZE))
			{
				//memDump(skb->data, (skb->len > NUM2PRINT)?NUM2PRINT : skb->len, "TX SKB LEN > 1522", RTL8686_MEM_DUMP_FORMAT_ALL);
				DEVPRIV(skb->dev)->net_stats.tx_dropped++;
				dev_kfree_skb_any(skb);
				GMAC_SPIN_UNLOCK(&cp->tx_lock);
				return -1;
			}
			else
			{
				ptxInfo->opts1.dw &= ~(IPCS|L4CS);
			}
		}
		
		ptxInfo->opts2.bit.cputag = 1;

		TXINFO_DBG(cp, ptxInfo);

		//apply to txdesc
		apply_to_txdesc(txd, ptxInfo);

		TX_TRACE(cp->debug_enable, cp->debug_times, "FROM_FWD[%x] DA=%02x:%02x:%02x:%02x:%02x:%02x SA=%02x:%02x:%02x:%02x:%02x:%02x ethtype=%04x len=%d VlanAct=%d Vlan=%d Pri=%d ExtSpa=%d TxPmsdk=0x%x L34Keep=%x PON_SID=%d\n",
			(u32)skb&0xffff,
			skb->data[0],skb->data[1],skb->data[2],skb->data[3],skb->data[4],skb->data[5],
			skb->data[6],skb->data[7],skb->data[8],skb->data[9],skb->data[10],skb->data[11],
			(skb->data[12]<<8)|skb->data[13],skb->len,
			ptxInfo->opts2.bit.tx_vlan_action,
			ptxInfo->opts2.bit.vidh<<8|ptxInfo->opts2.bit.vidl,
			ptxInfo->opts2.bit.prio,
			ptxInfo->opts3.bit.extspa,
			ptxInfo->opts3.bit.tx_portmask,
			ptxInfo->opts3.bit.l34_keep,
			ptxInfo->opts3.bit.tx_dst_stream_id);

		entry = NEXT_TX(entry,cp->re8670_tx_ring_size[ring_num]);
	}
#ifdef CONFIG_REALTEK_HW_LSO
	else {
		re8670_mFrag_xmit(skb, cp, &entry, NULL, ring_num);
	}
#endif

	cp->tx_Mhqhead[ring_num] = entry;

	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= 1))
		netif_stop_queue(dev);

	//for memory controller's write buffer
	write_buffer_flush();
	mb();
	cp->cp_stats.tx_hw_num++;

#if LINUX_VERSION_CODE <= KERNEL_VERSION(4,4,0)
	dev->trans_start = jiffies;
#endif
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,1,0)
	netdev_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#else
	netdev_core_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#endif
	sk_pacing_shift_update(skb->sk, 8);

	GMAC_SPIN_UNLOCK(&cp->tx_lock);

	kick_tx(ring_num);

	return 0;
}

/*
*	return 0 -> set OK, return -1 -> set FAIL
*	ptxInfo: pointer of tx_info(not to be used)
*	reg_num: 0 to set VLAN_REG, otherwise illegal reg_num value
*	value: the value to set VLAN_REG
*/
__IRAM_NIC
int re8686_set_vlan_register(struct tx_info* ptxInfo, unsigned char reg_num, unsigned int value) 
{	
	if(!value)
	{
		printk(" %s %d: wrong VLAN register value=%d\n", __func__, __LINE__, value);
		return -1;
	}

	switch(reg_num)
	{
		case 0:
			re_private_data.stag_pid = value;
			RTL_W32(VLAN_REG, value);
			break;
		case 1:
		default:
			printk(" %s %d: wrong reg_num=%d\n", __func__, __LINE__, reg_num);
			return -1;
	}

	return 0;
}
EXPORT_SYMBOL(re8686_set_vlan_register);

/*
*	return 0 -> get OK, return -1 -> get FAIL
*	ptxInfo: pointer of tx_info(not to be used)
*	reg_num: 0 to get VLAN_REG, otherwise illegal reg_num value
*	value_p: the pointer to get content of VLAN_REG
*/
__IRAM_NIC
int re8686_get_vlan_register(struct tx_info* ptxInfo, unsigned char reg_num, unsigned int *value_p) 
{
	if(value_p==NULL)
	{
		printk(" %s %d: wrong VLAN register value pointer=NULL\n", __func__, __LINE__);
		return -1;
	}

	switch(reg_num)
	{
		case 0:
			*value_p = RTL_R32(VLAN_REG);
			break;
		case 1:
		default:
			printk(" %s %d: wrong reg_num=%d\n", __func__, __LINE__, reg_num);
			return -1;
	}

	return 0;
}
EXPORT_SYMBOL(re8686_get_vlan_register);


#if defined(CONFIG_RTK_L34_ENABLE) && defined(CONFIG_APOLLO_GPON_FPGATEST) 
extern int _rtk_rg_virtualMAC_with_PON_get(void);
#endif

__IRAM_NIC int re8670_start_xmit_txInfo (struct sk_buff *skb, struct net_device *dev, struct tx_info* ptxInfo, struct tx_info* ptxInfoMask)	//luke
{
	struct re_private *cp = DEV2CP(dev);
	unsigned entry;
	u32 eor;
	struct tx_info txInfo;
	int ring_num=0;
#ifdef HW_LSO_ENABLE
	int mtu;
#endif
	
	GMAC_SPIN_LOCK(&cp->tx_lock);
	memset(&txInfo, 0, sizeof(struct tx_info));
	
	ETHDBG_PRINT(cp->debug_enable, cp->debug_times, RTL8686_SKB_TX, "tx %s\n", dev->name);
	SKB_DBG(skb, cp->debug_enable, cp->debug_times, RTL8686_SKB_TX);
	
	cp->cp_stats.tx_sw_num++;
	checkTXDesc(ring_num);

	if(unlikely(cp->eth_close == 1 || INVERIFYMODE)) {
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		GMAC_SPIN_UNLOCK(&cp->tx_lock);
		return 0;
	}
	
	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= (skb_shinfo(skb)->nr_frags + 1)))
	{
		DEVPRIV(skb->dev)->net_stats.tx_dropped++;
		dev_kfree_skb_any(skb);
		cp->cp_stats.tx_no_desc++;
		GMAC_SPIN_UNLOCK(&cp->tx_lock);
		return 0;
	}

	entry = cp->tx_Mhqhead[ring_num];
	eor = (entry == (cp->re8670_tx_ring_size[ring_num] - 1)) ? RingEnd : 0;
	if (skb_shinfo(skb)->nr_frags == 0) {

		DMA_TX_DESC  *txd = &cp->tx_Mhqring[ring_num][entry];
		u32 len;

		len = skb->len;	
		// Kaohj --- invalidate DCache before NIC DMA
		dma_cache_wback_inv((unsigned long)skb->data, len);
		if(do_icmpreplay_check(skb) == 1) 
		{	
			txInfo.opts1.dw &= ~(L4CS);
			dma_cache_wback_inv((unsigned long)skb->data, len);
		}
		cp->tx_skb[ring_num][entry].skb = skb;
		cp->tx_skb[ring_num][entry].mapping = CPHYSADDR(skb->data);
		cp->tx_skb[ring_num][entry].frag = 0;

		//default setting, always need this
		txInfo.addr = CPHYSADDR(skb->data);

		//[step1] opts1 is in local, set init value
		txInfo.opts1.dw |= (eor|len|DescOwn|FirstFrag|LastFrag|TxCRC|IPCS);
		
#ifdef HW_LSO_ENABLE
		txInfo.opts4.dw=0; //set lso=0
#endif	

		//[step2] opts1 might be changed by some additional setting or parameter ptxInfo
#if 0//def CONFIG_APOLLO_ROMEDRIVER
		if(skb->cb[0]) //from RomeDriver
			_rtk_rg_fwdEngineTxDescSetting((void*)&txInfo,(void*)ptx,(void*)ptxMask);
#endif
		//plz put tx additional setting into this function
		tx_additional_setting(skb, dev, &txInfo);		
		do_txInfoMask(&txInfo, ptxInfo, ptxInfoMask);

		//[step3] HW LSO or jumbo frame decision
#ifdef HW_LSO_ENABLE
		txInfo.opts4.bit.lgsen = 0;
		mtu = re8670_get_mtu(skb, cp);
		if(skb_is_gso(skb) && mtu && (skb->len-14) > mtu)
		{
			txInfo.opts4.bit.lgsen = 1;
			txInfo.opts4.bit.lgmtu = mtu; //real MTU
		}
		else
#endif
		if(skb->len > RE8670_MAX_ETH_FRAME_SIZE)
		{
			if(!cp->tx_jumbo_frame_enabled || (skb->len >= RE8670_MAX_ETH_JUMBO_FRAME_SIZE))
			{
				//memDump(skb->data, (skb->len > NUM2PRINT)?NUM2PRINT : skb->len, "TX SKB LEN > 1522", RTL8686_MEM_DUMP_FORMAT_ALL);
				DEVPRIV(skb->dev)->net_stats.tx_dropped++;
				dev_kfree_skb_any(skb);
				GMAC_SPIN_UNLOCK(&cp->tx_lock);
				return -1;
			}
			else
			{
				txInfo.opts1.dw &= ~(IPCS|L4CS);
			}
		}

#if defined(CONFIG_RTK_L34_ENABLE) && defined(CONFIG_APOLLO_GPON_FPGATEST) 
		//20150703LUKE: filter packet from protocol stack send to virtualmac mapping portmask!
		txInfo.opts3.bit.tx_portmask&=~(_rtk_rg_virtualMAC_with_PON_get());
#endif

		TXINFO_DBG(cp, &txInfo);

		//apply to txdesc
		apply_to_txdesc(txd, &txInfo);

		entry = NEXT_TX(entry,cp->re8670_tx_ring_size[ring_num]);
	}
#ifdef CONFIG_REALTEK_HW_LSO
	else {
		re8670_mFrag_xmit(skb, cp, &entry, NULL, ring_num);
	}
#endif

	cp->tx_Mhqhead[ring_num] = entry;

#if 0//krammer close this
	if (unlikely(TX_HQBUFFS_AVAIL(cp,ring_num) <= 1))
		netif_stop_queue(dev);
#endif

	//for memory controller's write buffer
	write_buffer_flush();
	mb();
	cp->cp_stats.tx_hw_num++;

	TX_TRACE(cp->debug_enable, cp->debug_times, "FROM_PS[%x] DA=%02x:%02x:%02x:%02x:%02x:%02x SA=%02x:%02x:%02x:%02x:%02x:%02x ethtype=%04x len=%d Vlan=%d Pri=%d ExtSpa=%d TxPmsdk=0x%x L34Keep=%x PON_SID=%d\n",
		(u32)skb&0xffff,
		skb->data[0],skb->data[1],skb->data[2],skb->data[3],skb->data[4],skb->data[5],
		skb->data[6],skb->data[7],skb->data[8],skb->data[9],skb->data[10],skb->data[11],
		(skb->data[12]<<8)|skb->data[13],skb->len,
		txInfo.opts2.bit.vidh<<8|txInfo.opts2.bit.vidl,
		txInfo.opts2.bit.prio,
		txInfo.opts3.bit.extspa,
		txInfo.opts3.bit.tx_portmask,
		txInfo.opts3.bit.l34_keep,
		txInfo.opts3.bit.tx_dst_stream_id);
	
#if LINUX_VERSION_CODE <= KERNEL_VERSION(4,4,0)
	dev->trans_start = jiffies;
#endif
#if LINUX_VERSION_CODE <= KERNEL_VERSION(5,1,0)
	netdev_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#else
	netdev_core_pick_tx(dev, skb, NULL)->trans_start = jiffies;
#endif
	sk_pacing_shift_update(skb->sk, 8);
	
	GMAC_SPIN_UNLOCK(&cp->tx_lock);
	
	kick_tx(ring_num);

	return 0;
}

__IRAM_NIC int re8670_start_xmit (struct sk_buff *skb, struct net_device *dev)	//shlee temp, fix this later
{
	return re8670_start_xmit_txInfo(skb,dev,NULL,NULL);
}


/* Set or clear the multicast filter for this adaptor.
   This routine is not state sensitive and need not be SMP locked. */
static void __re8670_set_rx_mode (struct net_device *dev)
{
	int rx_mode;

	rx_mode = AcceptBroadcast | AcceptMulticast | AcceptMyPhys | AcceptAllPhys;

	/* We can safely update without stopping the chip. */
	// Kao, 2004/01/07
	RTL_W32(MAR0, 0xFFFFFFFF);
	RTL_W32(MAR4, 0xFFFFFFFF);
	RTL_W32(RCR, rx_mode);
}

static void re8670_set_rx_mode (struct net_device *dev)
{
	struct re_private *cp = DEV2CP(dev);
	GMAC_SPIN_LOCK(&cp->rx_lock);
	__re8670_set_rx_mode(dev);
	GMAC_SPIN_UNLOCK(&cp->rx_lock);
}

static struct net_device_stats *re8670_get_stats(struct net_device *dev)
{
	return &(DEVPRIV(dev)->net_stats);
}

static void re8670_stop_hw (struct re_private *cp)
{
	int j;
	RTL_W32(IO_CMD,0); /* timer  rx int 1 packets*/
	RTL_W32(IO_CMD1,0); //czyao
	RTL_W16(IMR, 0);
	RTL_W32(IMR0, 0);
	RTL_W16(ISR, 0xffff);
	RTL_W32(ISR1, 0xffffffff);
	//synchronize_irq();
	synchronize_irq(cp->dev->irq);/*linux-2.6.19*/
	udelay(10);

	for(j=0;j<MAX_RXRING_NUM;j++)
		cp->rx_Mtail[j] = 0;		
	for(j=0;j<MAX_TXRING_NUM;j++)
		cp->tx_Mhqhead[j] = cp->tx_Mhqtail[j] = 0;
}

static void re8670_reset_hw (struct re_private *cp)
{
	/*apollo use this for totaly gmac reset, in old method, mring can't receive packet at first time packet coming*/
	disable_irq(cp->dev->irq);
	REG32(BSP_IP_SEL) &= ~BSP_EN_GMAC;
	mdelay(10);
	REG32(BSP_IP_SEL) |= BSP_EN_GMAC;
	enable_irq(cp->dev->irq);
}
static inline void re8670_start_hw (struct re_private *cp)
{
	RTL_W32(IO_CMD1, cp->iocmd1_reg);
	RTL_W32(IO_CMD, cp->iocmd_reg); /* timer  rx int 1 packets*/
	//printk("Start NIC in Pkt Processor disabled mode.. IO_CMD %x\n", RTL_R32(IO_CMD));	
}


static void multi_rtx_ring_init(struct re_private *cp)
{
	u16 desc_l, desc_h;
	int i;


	for(i=0;i<MAX_TXRING_NUM;i++)
	{
		#ifdef CONFIG_DUALBAND_CONCURRENT
		if(!cp->tx_Mhqring[i]){
			continue;
		}
		#endif
		RTL_W32(TxFDP1+(ADDR_OFFSET*i),CPHYSADDR(cp->tx_Mhqring[idx_sw2hw(i)]));
		RTL_W16(TxCDO1+(ADDR_OFFSET*i),0);
	}

	for(i=0;i<MAX_RXRING_NUM;i++)
	{	
		#ifdef CONFIG_DUALBAND_CONCURRENT
		if(!cp->rx_Mring[i]){
			continue;
		}
		#endif
		/*we set flow control even if we don't enable this queue.........
		this is because we want to prevent triggering flow control of the queue we disable.....*/
		if(i==0)
		{
			desc_l = (cp->re8670_rx_ring_size[i] > 256) ? 256 : cp->re8670_rx_ring_size[i];
			desc_h = (cp->re8670_rx_ring_size[i] > 256) ? (cp->re8670_rx_ring_size[i]/256)%16 : 1;
			RTL_W32(RxFDP,CPHYSADDR(cp->rx_Mring[0]));
			RTL_W32(EthrntRxCPU_Des_Num,0);  //initialize the register content
			RTL_W8(EthrntRxCPU_Des_Wrap,(TH_ON_VAL%256));
			RTL_W8(Rx_Pse_Des_Thres,(TH_OFF_VAL%256));
			RTL_W8(EthrntRxCPU_Des_Num,desc_l-1);
			RTL_W8(RxRingSize,desc_l-1);
			RTL_W8(EthrntRxCPU_Des_Wrap_h,(TH_ON_VAL/256)%16);
			RTL_W8(Rx_Pse_Des_Thres_h,(TH_OFF_VAL/256)%16);
			RTL_W8(EthrntRxCPU_Des_Num_h,(RTL_R8(EthrntRxCPU_Des_Num_h)|(desc_h-1)<<4));
			RTL_W8(RxRingSize_h,desc_h-1);    
		}
		else
		{
			RTL_W32(RxFDP2+(ADDR_OFFSET*(i-1)),CPHYSADDR(cp->rx_Mring[i]));
			RTL_W32(EthrntRxCPU_Des_Wrap2+(ADDR_OFFSET*(i-1)),0);  //initialize the register content
			RTL_W32(EthrntRxCPU_Des_Wrap2+(ADDR_OFFSET*(i-1)),((TH_ON_VAL%256)<<16)|(TH_OFF_VAL%256));
			RTL_W32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(i-1)),cp->re8670_rx_ring_size[i]-1);
			RTL_W16(RxRingSize2+(ADDR_OFFSET*(i-1)),cp->re8670_rx_ring_size[i]-1);
		}
	}
	
	// set queue 456 to default setting , otherwise the eth0 can't rx packet (due to gmac flow control)
#ifdef CONFIG_DUALBAND_CONCURRENT
	if(RTL_R16(RxRingSize2+(ADDR_OFFSET*(2))) == 0)
	{
		// queue 4
		RTL_W32(RxFDP2+(ADDR_OFFSET*(2)),CPHYSADDR(cp->default_rx_desc));
		RTL_W32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(2)),1);
		RTL_W16(RxRingSize2+(ADDR_OFFSET*(2)),1);
	}
	if(RTL_R16(RxRingSize2+(ADDR_OFFSET*(3))) == 0)
	{
		// queue 5
		RTL_W32(RxFDP2+(ADDR_OFFSET*(3)),CPHYSADDR(cp->default_rx_desc));
		RTL_W32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(3)),1);
		RTL_W16(RxRingSize2+(ADDR_OFFSET*(3)),1);
	}
	if(RTL_R16(RxRingSize2+(ADDR_OFFSET*(4))) == 0)
	{
		// queue 6
		RTL_W32(RxFDP2+(ADDR_OFFSET*(4)),CPHYSADDR(cp->default_rx_desc));
		RTL_W32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(4)),1);
		RTL_W16(RxRingSize2+(ADDR_OFFSET*(4)),1);
	}
#endif
	

}
static void re8670_init_hw (struct re_private *cp)
{
	struct net_device *dev = cp->dev;
	u8 status;
	// Kao
	u32 *hwaddr, cputag_info;
	//unsigned int value;

#ifndef CONFIG_DUALBAND_CONCURRENT
	// dual band do not reset hw ip
	re8670_reset_hw(cp);
#endif
	RTL_W8(CMD,RxChkSum|RxJumboSupport);	 /* checksum */		//shlee 8672
//#ifdef CONFIG_ETHWAN
//	vlan_detag(ON);//krammer: default de-tag from skb into desc
//#endif
	vlan_detag(GMAC_OFF);
	RTL_W16(ISR,0xffff);/*clear all interrupt*/
	RTL_W32(ISR1,0xffffffff);/*clear all interrupt*/
#ifdef KERNEL_SOCKET
	RTL_W16(IMR,RX_ALL | TOK); 
#else
	RTL_W16(IMR,RX_ALL); 
#endif
	UNMASK_IMR0_RXALL();
        
	// Kao
	RTL_W32(TCR,(u32)(0x0C00));
	RTL_W32(CPUtagCR,(u32)(0x0000));  /* Turn off CPU tag function */
	//cpu tag function
	cputag_info = (CTEN_RX | 2<<CT_RSIZE_L | 2<<CT_TSIZE | CT_APPLO_FE | CTPM_8370 | CTPV_8370);
	RTL_W32(CPUtagCR,cputag_info); /* Turn on the cpu tag adding function */  //czyao 8672c
	RTL_W32(CPUtag1CR, (VDSL_PORT << 4) | (PON_PORT) | (CT1_SID));/*spa_dsl no need now, spa_pon is 3[from switch team]*/

	multi_rtx_ring_init(cp);
    
	RTL_W32(SMSA,0);

	status = RTL_R8(MSR);
	status = status | (TXFCE|FORCE_TX);	// enable tx flowctrl
	status = status | RXFCE;
	RTL_W8(MSR,status);	
	// Kao, set hw ID for physical match
	hwaddr = (u32 *)cp->dev->dev_addr;
	RTL_W32(IDR0, *hwaddr);
	hwaddr = (u32 *)(cp->dev->dev_addr+4);
	RTL_W32(IDR4, *hwaddr);

	RTL_W32(CONFIG_REG, Rff_size_sel_2k);
	en_rx_mring_int_split();
	set_rring_route();
#ifdef CONFIG_DUALBAND_CONCURRENT
	RTL_W32(INTR_REG, Int_route_r4r5r6t2t4);
	RTL_R32(CONFIG_REG) |= Int_route_enable;
#endif

	re8670_start_hw(cp);
	__re8670_set_rx_mode(dev);
}

static int re8670_refill_rx (struct re_private *cp)
{
	unsigned i;
	unsigned j;
	
	#ifdef CONFIG_DUALBAND_CONCURRENT
	DMA_RX_DESC *tmp;
	#endif
	
	for(j=0;j<MAX_RXRING_NUM;j++)
	{
		for (i = 0; i < cp->re8670_rx_ring_size[j]; i++) {
			struct sk_buff *skb;
			skb = re8670_getAlloc(SKB_BUF_SIZE);
			if (!skb)
				goto err_out;
			// Kaohj --- invalidate DCache for uncachable usage
			//ql_xu
			dma_cache_wback_inv((unsigned long)skb->data, SKB_BUF_SIZE);
			skb->dev = cp->dev;
			cp->rx_skb[j][i].skb = skb;
			cp->rx_skb[j][i].frag = 0;
			if ((u32)skb->data &0x3)
				printk(KERN_DEBUG "skb->data unaligment %8x\n",(u32)skb->data);

			cp->rx_Mring[j][i].addr = (u32)skb->data|UNCACHE_MASK;      

			if (i == (cp->re8670_rx_ring_size[j] - 1))          
				cp->rx_Mring[j][i].opts1 = (DescOwn | RingEnd | SKB_BUF_SIZE);
			else
				cp->rx_Mring[j][i].opts1 =(DescOwn | SKB_BUF_SIZE);
			cp->rx_Mring[j][i].opts2 = 0;

		}    
	}

	#ifdef CONFIG_DUALBAND_CONCURRENT
	tmp = cp->default_rx_desc;
	tmp->opts1 = (0 << 31) | RingEnd| cp->rx_buf_sz; // set own to cpu , can't rx
	#endif
	
	return 0;
err_out:
	re8670_clean_rings(cp);
	return -ENOMEM;
}

static void re8670_tx_timeout (struct net_device *dev)
{
	struct re_private *cp = DEV2CP(dev);
	#if 0//krammer test
	unsigned tx_head;
	unsigned tx_tail;
	
	cp->cp_stats.tx_timeouts++;

	GMAC_SPIN_LOCK(&cp->lock);
	tx_head = cp->tx_hqhead;
	tx_tail = cp->tx_hqtail;
	while (tx_tail != tx_head) {
		struct sk_buff *skb;
		u32 status;
		rmb();
		status = (cp->tx_hqring[tx_tail].opts1);
		if (status & DescOwn)
			break;
		skb = cp->tx_skb[tx_tail].skb;
		if (!skb)
			BUG();
		DEVPRIV(dev)->net_stats.tx_packets++;	

		dev_kfree_skb(skb);
		cp->tx_skb[tx_tail].skb = NULL;
		tx_tail = NEXT_TX(tx_tail);
	}

	cp->tx_hqtail = tx_tail;

	GMAC_SPIN_UNLOCK(&cp->lock);
	#endif
	if (netif_queue_stopped(cp->dev))
		netif_wake_queue(cp->dev);

}

static int re8670_init_rings (struct re_private *cp)
{
	int j;
	for(j=0;j<MAX_TXRING_NUM;j++){
		cp->tx_Mhqhead[j] = cp->tx_Mhqtail[j] = 0;
	}	

	for(j=0;j<MAX_RXRING_NUM;j++){
		cp->rx_Mtail[j] = 0;		
	}	
	return re8670_refill_rx (cp);
}

static int re8670_alloc_rings (struct re_private *cp)
{
	void*	pBuf;
	int j;

#ifdef CONFIG_DESC_IN_SRAM
	unsigned char* s_begin = (unsigned char*)0xbf002000;

	//use segment 4 8K SRAM here.
	REG32(0xb8004030) = (((unsigned int )s_begin)&(0x1ffffffe))|1;
	REG32(0xb8004034) = 0x06; 
	REG32(0xB8004038) = 0x36000;
	REG32(0xb8001330) = (((unsigned int )s_begin)&(0x1ffffffe))|1;
	REG32(0xb8001334) = 0x06;
	memset((unsigned char*)s_begin, 0, 8*1024);
#endif

	for(j=0;j<MAX_RXRING_NUM;j++)
	{    
		#ifdef CONFIG_DUALBAND_CONCURRENT
		if(!cp->re8670_rx_ring_size[j]){
			continue;
		}
		#endif
#ifdef CONFIG_DESC_IN_SRAM
		if(j == 0)
			pBuf = s_begin;//first 4K for rx ring
		else
			pBuf = kzalloc(RE8670_RXRING_BYTES(cp->re8670_rx_ring_size[j]), GFP_KERNEL);
#else
		pBuf = kzalloc(RE8670_RXRING_BYTES(cp->re8670_rx_ring_size[j]), GFP_KERNEL);
#endif
		if (!pBuf)
			goto ErrMem;
		dma_cache_wback_inv((unsigned long)pBuf, RE8670_RXRING_BYTES(cp->re8670_rx_ring_size[j]));
		cp->rxdesc_Mbuf[j] = pBuf;
		pBuf = (void*)( (u32)(pBuf + DESC_ALIGN-1) &  ~(DESC_ALIGN -1) ) ;
		cp->rx_Mring[j] = (DMA_RX_DESC*)((u32)(pBuf) | UNCACHE_MASK);
		if(cp->re8670_rx_ring_size[j]){
			pBuf=(struct ring_info*)kzalloc(sizeof(struct ring_info)*cp->re8670_rx_ring_size[j],GFP_KERNEL);
			if (!pBuf)
				goto ErrMem;
			cp->rx_skb[j]= pBuf;
		}
	}

#ifdef CONFIG_DUALBAND_CONCURRENT
	// setting default rx desc
	// alloc 1 desc only
	pBuf = kzalloc(RE8670_RXRING_BYTES(1), GFP_KERNEL);
	if(!pBuf)
			goto ErrMem;
	dma_cache_wback_inv((unsigned long)pBuf, RE8670_RXRING_BYTES(1));
	cp->default_rxdesc_Mbuf = pBuf;
	pBuf = (void*)( (u32)(pBuf + DESC_ALIGN-1) &  ~(DESC_ALIGN -1) ) ;
	cp->default_rx_desc = (DMA_RX_DESC*)((u32)(pBuf) | UNCACHE_MASK);
	pBuf=(struct ring_info*)kzalloc(sizeof(struct ring_info),GFP_KERNEL);
	if (!pBuf)
		goto ErrMem;
	cp->default_rx_skb = pBuf;
#endif

	for(j=0;j<MAX_TXRING_NUM;j++)
	{
		if(!cp->re8670_tx_ring_size[j])
			continue;
		#ifdef 	CONFIG_DESC_IN_SRAM
		pBuf = s_begin + 0x1000;
		#else
		pBuf = kzalloc(RE8670_TXRING_BYTES(cp->re8670_tx_ring_size[j]), GFP_KERNEL);
		#endif
		if (!pBuf)
			goto ErrMem;
		dma_cache_wback_inv((unsigned long)pBuf, RE8670_TXRING_BYTES(cp->re8670_tx_ring_size[j]));
		cp->txdesc_Mbuf[j] = pBuf;
		pBuf = (void*)( (u32)(pBuf + DESC_ALIGN-1) &  ~(DESC_ALIGN -1) ) ;
		cp->tx_Mhqring[j] = (DMA_TX_DESC*)((u32)(pBuf) | UNCACHE_MASK);

		pBuf =(struct ring_info*)kzalloc(sizeof(struct ring_info)*cp->re8670_tx_ring_size[j],GFP_KERNEL);
		if (!pBuf)
			goto ErrMem;
		cp->tx_skb[j] = pBuf;
	}

	return re8670_init_rings(cp);

ErrMem:

	for(j=0;j<MAX_RXRING_NUM;j++)
	{
#ifndef CONFIG_DESC_IN_SRAM
		if (cp->rxdesc_Mbuf[j])
			kfree(cp->rxdesc_Mbuf[j]);
#endif
		if (cp->rx_skb[j])    
			kfree(cp->rx_skb[j]);
	}        

	for(j=0;j<MAX_TXRING_NUM;j++)
	{        
#ifndef CONFIG_DESC_IN_SRAM
		if (cp->txdesc_Mbuf[j])
			kfree(cp->txdesc_Mbuf[j]);
#endif
		if (cp->tx_skb[j])    
			kfree(cp->tx_skb[j]);	
	}
#ifdef CONFIG_DUALBAND_CONCURRENT

	if(cp->default_rx_skb)
		kfree(cp->default_rx_skb);
	if(cp->default_rxdesc_Mbuf)
		kfree(cp->default_rxdesc_Mbuf);
#endif

	return -ENOMEM;

}

static void re8670_clean_rings (struct re_private *cp)
{
	unsigned i,j;
	for (j = 0; j < MAX_RXRING_NUM; j++) {
		if(cp->rx_skb[j]){
			for (i = 0; i < cp->re8670_rx_ring_size[j]; i++) {
				if (cp->rx_skb[j][i].skb) {
					dev_kfree_skb(cp->rx_skb[j][i].skb);
				}
			}
			memset(cp->rx_skb[j], 0, sizeof(struct ring_info) * cp->re8670_rx_ring_size[j]);		
		}
	}
	for (j = 0; j < MAX_TXRING_NUM; j++) {
		if(cp->tx_skb[j]){
			for (i = 0; i < cp->re8670_tx_ring_size[j]; i++) {
				if (cp->tx_skb[j][i].skb) {
					struct sk_buff *skb = cp->tx_skb[j][i].skb;
					DEVPRIV(skb->dev)->net_stats.tx_dropped++;
					dev_kfree_skb(skb);
				}
			}
			memset(cp->tx_skb[j], 0, sizeof(struct ring_info) * cp->re8670_tx_ring_size[j]);	
		}
	}
}

static void re8670_free_rings (struct re_private *cp)
{
	int j;
	re8670_clean_rings(cp);
	/*pci_free_consistent(cp->pdev, CP_RING_BYTES, cp->rx_ring, cp->ring_dma);*/

	for(j=0;j<MAX_RXRING_NUM;j++)
	{
#ifndef CONFIG_DESC_IN_SRAM
		if(cp->rxdesc_Mbuf[j])
			kfree(cp->rxdesc_Mbuf[j]);
#endif
		cp->rx_Mring[j] = NULL;   

		if (cp->rx_skb[j])    
			kfree(cp->rx_skb[j]);
		cp->rx_skb[j]=NULL;
	}     

	for(j=0;j<MAX_TXRING_NUM;j++)        
	{
#ifndef CONFIG_DESC_IN_SRAM
		if(cp->txdesc_Mbuf[j])
			kfree(cp->txdesc_Mbuf[j]);
#endif
		cp->tx_Mhqring[j] = NULL;

		if (cp->tx_skb[j])    
			kfree(cp->tx_skb[j]);
		cp->tx_skb[j]=NULL;	
	}    

#ifdef CONFIG_DUALBAND_CONCURRENT

	if(cp->default_rx_skb)
		kfree(cp->default_rx_skb);
	cp->default_rx_skb = NULL;
	if(cp->default_rxdesc_Mbuf)
		kfree(cp->default_rxdesc_Mbuf);
#endif



}

static int re8670_open (struct net_device *dev)
{
	struct re_private *cp = DEV2CP(dev);
	int rc=0;

#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)	
		if(!memcmp(dev->name, "wlan1", 5)){
			vwlan_open(dev);
			//printk("%s %d\n",__FUNCTION__, __LINE__);
		}
#endif

	if (netif_msg_ifup(cp))
		printk(KERN_DEBUG "%s: enabling interface\n", dev->name);

	if(cp->dev_num == 0){
		printk("%s %d\n", __func__, __LINE__);
		re8670_set_rxbufsize(cp);	/* set new rx buf size */
		re8670_init_hw(cp);
		//rc = request_irq(dev->irq, (irq_handler_t)re8670_interrupt, IRQF_DISABLED, dev->name, dev);
		rc = request_irq(eth_net_dev->irq, (irq_handler_t)re8670_interrupt, 0, eth_net_dev->name, cp);
		if (rc)
			goto err_out_hw;
#ifdef RX_NAPI_MODE
		//netif_napi_add(root_cp->dev, &cp->napi, re8670_poll, cp->napi_budget);
		napi_enable(&cp->napi);
#endif
		RTL_R16(VLAN_REG) = re_private_data.stag_pid;
	}

	cp->dev_num++;
	cp->eth_close=0;
	netif_start_queue(dev);
	return 0;

err_out_hw:
	re8670_stop_hw(cp);
	re8670_free_rings(cp);
	return rc;
}

static int re8670_close (struct net_device *dev)
{
	struct re_private *cp = DEV2CP(dev);
	cp->dev_num--;
	
#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)	
	if(!memcmp(dev->name, "wlan1", 5)){
		vwlan_close(dev);
		//printk("%s %d\n",__FUNCTION__, __LINE__);
	}
#endif

	if(cp->dev_num == 0){
		cp->eth_close=1;
		netif_stop_queue(dev);
#ifndef CONFIG_DUALBAND_CONCURRENT
		re8670_stop_hw(cp);
#endif
		free_irq(eth_net_dev->irq, eth_net_dev);
#ifdef RX_NAPI_MODE
		//netif_napi_add(root_cp->dev, &cp->napi, re8670_poll, cp->napi_budget);
		napi_disable(&cp->napi);
#endif
		printk("%s %d\n", __func__, __LINE__);
		re_private_data.stag_pid = RTL_R16(VLAN_REG);
	}

	if (netif_msg_ifdown(cp))
		printk(KERN_DEBUG "%s: disabling interface\n", dev->name);

	return 0;
}

int re8670_ioctl (struct net_device *dev, struct ifreq *rq, int cmd)
{
	int rc = 0;

	if (!netif_running(dev) && cmd!=SIOCETHTEST)
		return -EINVAL;

	switch (cmd) {
#if 1
		case SIOCETHTEST:
			//eth_ctl((struct eth_arg *)rq->ifr_data);
			break;
#endif
		default:
			rc = -EOPNOTSUPP;
			break;
	}

	return rc;
}

#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
static int switch_control_set_mode(int mode)
{
	if( mode!=RTL8686_Switch_Mode_Trap2Cpu
		&& mode!=RTL8686_Switch_Mode_Normal)
		return -1;	
	SWITCH_MODE = mode;
	return 0;
}
#define SWITCH_PORT_NUM 5
static int switch_normal(void)
{
	int ret = RT_ERR_FAILED;
	rtk_acl_ingress_entry_t aclRule;
	memset(&aclRule, 0, sizeof(rtk_acl_ingress_entry_t)); 
    aclRule.index = 0;	
	if((ret = rtk_acl_igrRuleEntry_del(aclRule.index))!= RT_ERR_OK)
	{
		printk("%s-%d error rtk_acl_igrRuleEntry_del index %d\n",__func__,__LINE__,aclRule.index);
		return ret; 	
	}
	return 0;
}
static int switch_trap2cpu(void)
{
	int ret = RT_ERR_FAILED;
	rtk_acl_ingress_entry_t aclRule;	
	unsigned int port;
	memset(&aclRule, 0, sizeof(rtk_acl_ingress_entry_t)); 
	//default set to acl index 0, if set trap2cpu
    aclRule.index = 0;	
    aclRule.templateIdx = 0;
	//aclRule.activePorts.bits[0] = 1 << 0; /* port 0*/
   	for(port=0;port < SWITCH_PORT_NUM ; port ++)
		aclRule.activePorts.bits[0] |= (1 << port);
	aclRule.valid = ENABLED;
	aclRule.act.enableAct[ACL_IGR_FORWARD_ACT]= ENABLED;
	aclRule.act.forwardAct.act = ACL_IGR_FORWARD_TRAP_ACT;
	if((ret = rtk_acl_igrRuleEntry_add(&aclRule))!= RT_ERR_OK) 
	{
		printk("%s-%d error rtk_acl_igrRuleEntry_add index %d\n",__func__,__LINE__,aclRule.index);
		return ret; 
	}
   	for(port=0;port < SWITCH_PORT_NUM ; port ++)
   	{ 
		rtk_acl_igrState_set(port,ENABLED);
	}
	return 0;
}

static u32 rtl_ethtool_get_port_link(struct net_device *dev)
{
	//unsigned int i;
	unsigned char txportmask = DEVPRIV(dev)->txPortMask;
	rtk_port_linkStatus_t LinkStatus;
	int portnum;

	if(txportmask == 0){//eth0, always link, have problem?
		return 1;
	}
#if 0
	for(i=0;i<SW_PORT_NUM;i++){
		if(txportmask & (1<<i)){
			//return get_port_link(i);//first match bit
			return 1;
		}
	}
#endif
	//krammer change to default link up
	//return 0;//default link down
	for(portnum = 0; portnum < SW_PORT_NUM; ++portnum)
	{
		if(txportmask & (1 << portnum))
			break;
	}
		
	rtk_port_link_get(portnum, &LinkStatus);
#if 0
	if (0 == LinkStatus)
		printk("port %d is down.\n", portnum);
	else if (1 == LinkStatus)
		printk("port %d is up.\n", portnum);
	else
		printk("port %d is chaos\n", portnum);
#endif
	return LinkStatus;//default link down
}

static int rtl_ethtool_get_settings(struct net_device *dev, struct ethtool_cmd *ecmd)
{
#if 0
	unsigned int  portnum;
	unsigned int  tmp_spd;

    apollo_raw_port_ability_t Ability;

	unsigned char txportmask = DEVPRIV(dev)->txPortMask;

	if(0 == txportmask)
		return 0;

	//we only treat the first match bit;
	for(portnum = 0; portnum < SW_PORT_NUM; ++portnum)
	{
		if(txportmask & (1 << portnum))
			break;
	}

	if(portnum > SW_PORT_NUM)
		return 0;

	apollo_raw_port_ability_get(portnum, &Ability);

	ecmd->supported = SUPPORTED_10baseT_Half 		
							|	SUPPORTED_10baseT_Full 	
							|	SUPPORTED_100baseT_Half 	
							|	SUPPORTED_100baseT_Full
							|	SUPPORTED_1000baseT_Full
							|	SUPPORTED_Autoneg 	
							|	SUPPORTED_Pause
							|	((PON_PORT == portnum) ? SUPPORTED_FIBRE : SUPPORTED_TP );
		                   
	ecmd->advertising = ADVERTISED_10baseT_Half 
							|	ADVERTISED_10baseT_Full
							|	ADVERTISED_100baseT_Full
							|	ADVERTISED_100baseT_Half
							|	ADVERTISED_Autoneg
							|	ADVERTISED_Pause
							|	((PON_PORT == portnum) ? SUPPORTED_FIBRE : SUPPORTED_TP );

	if(PON_PORT == portnum)
		ecmd->port = PORT_FIBRE;
	else
		ecmd->port = PORT_TP;

	ecmd->autoneg = (Ability.nwayAbility) ? AUTONEG_ENABLE : AUTONEG_DISABLE;

	ecmd->duplex = Ability.duplex ? DUPLEX_FULL : DUPLEX_HALF;

	ecmd->transceiver = XCVR_INTERNAL;

	ecmd->phy_address = portnum;

	if(PON_PORT == portnum)
		tmp_spd = Ability.linkFib1g ? SPEED_1000 : SPEED_100;
	else
		tmp_spd = (PORT_SPEED_100M == Ability.speed) ? SPEED_100 : 
						((PORT_SPEED_10M == Ability.speed) ? SPEED_10 : SPEED_1000);

	//if the port is not linked, we set the speed as "UNKOWN!".
	if(rtl_ethtool_get_port_link(dev))
		ecmd->speed = tmp_spd;
	else
		ecmd->speed = 0;
#endif
	return 0;	
}


#else
static u32 rtl_ethtool_get_port_link(struct net_device *dev)
{
	return 1;//always link, have problem?
}
#endif //CONFIG_RTK_L34_ENABLE
#endif //CONFIG_RTL8686_SWITCH

static const struct ethtool_ops rtl_ethtool_ops = {
	.get_link 			= rtl_ethtool_get_port_link,
#if defined(CONFIG_RTL8686_SWITCH) && (LINUX_VERSION_CODE <= KERNEL_VERSION(4,4,0))
	.get_settings 		= rtl_ethtool_get_settings,
#endif
};

void rtl_set_ethtool_ops(struct net_device *netdev)
{
	netdev->ethtool_ops = &rtl_ethtool_ops;
}

static int re8686_set_flow_control(unsigned int ring, unsigned char enable)
{
	struct re_private *cp = &re_private_data;
	u32 reg32_val, ring_size, ring0_size_msk;
	u16 desc_l, desc_h;
	u16 reg16_val;

	if(enable)
	{
		ring_size = (cp->re8670_rx_ring_size[ring]);
	}
	else
	{
		ring_size = ((cp->re8670_rx_ring_size[ring])<<1);
	}
	
	if(ring==0)
	{
		ring0_size_msk = ring_size-1;
		desc_l = ring0_size_msk&0xff;
		desc_h = (ring0_size_msk&0xf00)>>8;
		reg32_val = (desc_l<<24)|((desc_h)<<4)|(RTL_R32(EthrntRxCPU_Des_Num)&0x00ffff0f);
		RTL_W32(EthrntRxCPU_Des_Num, reg32_val);
		reg32_val = (desc_l<<8)|desc_h|(RTL_R32(RxCDO)&0xffff00f0);
		RTL_W32(RxCDO, reg32_val);		
	}
	else
	{
		reg32_val = ((ring_size&0xfff)-1)|(RTL_R32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(ring-1)))&0xfffff000);
		RTL_W32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(ring-1)), reg32_val);
		reg16_val = ((ring_size&0xfff)-1);
		RTL_W16(RxRingSize2+(ADDR_OFFSET*(ring-1)), reg16_val);
	}

	cp->re8670_rx_flow_control_status[ring] = enable?GMAC_ON:GMAC_OFF;
	return 0;
}

static int dbg_level_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;

	seq_printf(seq, "[debug_enable = 0x%08x]\n", cp->debug_enable);
	seq_printf(seq, "RTL8686_PRINT_NOTHING\t0x%08x\n", RTL8686_PRINT_NOTHING);
	seq_printf(seq, "RTL8686_SKB_RX\t\t0x%08x\n", RTL8686_SKB_RX);
	seq_printf(seq, "RTL8686_SKB_TX\t\t0x%08x\n", RTL8686_SKB_TX);
	seq_printf(seq, "RTL8686_RXINFO\t\t0x%08x\n", RTL8686_RXINFO);
	seq_printf(seq, "RTL8686_TXINFO\t\t0x%08x\n", RTL8686_TXINFO);
	seq_printf(seq, "RTL8686_RX_TRACE\t\t0x%08x\n", RTL8686_RX_TRACE);
	seq_printf(seq, "RTL8686_TX_TRACE\t\t0x%08x\n", RTL8686_TX_TRACE);
	seq_printf(seq, "RTL8686_RX_WARN\t\t0x%08x\n", RTL8686_RX_WARN);
	seq_printf(seq, "RTL8686_TX_WARN\t\t0x%08x\n", RTL8686_TX_WARN);

	return 0;
}

static int dbg_level_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpBuf, buf, len))
	{
		data->debug_enable=simple_strtoul(tmpBuf, NULL, 16);
		printk("write debug_enable to 0x%08x\n", data->debug_enable);
		return count;
	}
	return -EFAULT;
}

int dbg_times_read(struct seq_file *seq, void *v) 
{
	struct re_private *cp = &re_private_data;
	
	seq_printf(seq, "[debug_times = %d times]\n", cp->debug_times);
	
	return 0;
}

static int dbg_times_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpBuf, buf, len))
	{
		data->debug_times=simple_strtoul(tmpBuf, NULL, 10);
		printk("write debug_times to %d times\n", data->debug_times);
		return count;
	}
	return -EFAULT;
}

static int hw_reg_read(struct seq_file *seq, void *v)
{
	int len = 0;
	int i;
	seq_printf(seq, "ETHBASE		=0x%08x\n", ETHBASE);
	seq_printf(seq, "IDR		=%2.2x%2.2x%2.2x%2.2x%2.2x%2.2x\n", 
		RTL_R8(IDR0), RTL_R8(IDR1), RTL_R8(IDR2), RTL_R8(IDR3), RTL_R8(IDR4), RTL_R8(IDR5));
	seq_printf(seq, "MAR		=%2.2x%2.2x%2.2x%2.2x%2.2x%2.2x%2.2x%2.2x\n", 
		RTL_R8(MAR0), RTL_R8(MAR1), RTL_R8(MAR2), RTL_R8(MAR3), 
		RTL_R8(MAR4), RTL_R8(MAR5), RTL_R8(MAR6), RTL_R8(MAR7));
	seq_printf(seq, "TXOKCNT		=0x%04x		RXOKCNT		=0x%04x\n", RTL_R16(TXOKCNT), RTL_R16(RXOKCNT));
	seq_printf(seq, "TXERR		=0x%04x		RXERRR		=0x%04x\n", RTL_R16(TXERR), RTL_R16(RXERRR));
	seq_printf(seq, "MISSPKT		=0x%04x		FAE		=0x%04x\n", RTL_R16(MISSPKT), RTL_R16(FAE));
	seq_printf(seq, "TX1COL		=0x%04x		TXMCOL		=0x%04x\n", RTL_R16(TX1COL), RTL_R16(TXMCOL));
	seq_printf(seq, "RXOKPHY		=0x%04x		RXOKBRD		=0x%04x\n", RTL_R16(RXOKPHY), RTL_R16(RXOKBRD));
	seq_printf(seq, "RXOKMUL		=0x%04x		TXABT		=0x%04x\n", RTL_R16(RXOKMUL), RTL_R16(TXABT));
	seq_printf(seq, "TXUNDRN		=0x%04x		RDUMISSPKT	=0x%04x\n", RTL_R16(TXUNDRN), RTL_R16(RDUMISSPKT));
	seq_printf(seq, "TRSR		=0x%08x\n", RTL_R32(TRSR));
	seq_printf(seq, "CMD		=0x%02x		IMR		=0x%04x\n", RTL_R8(CMD), RTL_R16(IMR));
	seq_printf(seq, "ISR		=0x%04x		TCR		=0x%08x\n", RTL_R16(ISR), RTL_R32(TCR));
	seq_printf(seq, "ISR1		=0x%08x	IMR0		=0x%08x\n", RTL_R32(ISR1), RTL_R32(IMR0));
	seq_printf(seq, "RCR		=0x%08x	CPUtagCR	=0x%08x\n", RTL_R32(RCR), RTL_R32(CPUtagCR));
	seq_printf(seq, "CONFIG_REG	=0x%08x	CPUtag1CR	=0x%08x\n", RTL_R32(CONFIG_REG), RTL_R32(CPUtag1CR));
	seq_printf(seq, "MSR		=0x%08x	VLAN_REG	=0x%08x\n", RTL_R32(MSR), RTL_R32(VLAN_REG));
	seq_printf(seq, "LEDCR		=0x%08x\n", RTL_R32(LEDCR));

	for(i=0;i<MAX_TXRING_NUM;i++)
	{
		seq_printf(seq, "TxFDP%d		=0x%08x	TxCDO%d		=0x%04x\n",i,RTL_R32(TxFDP1+(ADDR_OFFSET*i)),i,RTL_R16(TxCDO1+(ADDR_OFFSET*i)));
	}
	seq_printf(seq, "SMSA		=0x%08x\n", RTL_R32(SMSA));
	for(i=0;i<MAX_RXRING_NUM;i++){
		if(i==0)
		{
			seq_printf(seq, "RxRingSize%d	=0x%04x\n", i, RTL_R16(RxRingSize));
			seq_printf(seq, "RxFDP%d		=0x%08x	RxCDO%d		=0x%04x\n",i,RTL_R32(RxFDP), i, RTL_R16(RxCDO));
			seq_printf(seq, "EthrntRxCPU_Des_Num	=0x%02x	EthrntRxCPU_Des_Wrap	=0x%02x\n", 
				RTL_R8(EthrntRxCPU_Des_Num), RTL_R8(EthrntRxCPU_Des_Wrap));
			seq_printf(seq, "Rx_Pse_Des_Thres	=0x%02x	EthrntRxCPU_Des_Num_h	=0x%02x\n", 
				RTL_R8(Rx_Pse_Des_Thres), RTL_R8(EthrntRxCPU_Des_Num_h));
			seq_printf(seq, "Rx_Pse_Des_Thres_h	=0x%02x\n", RTL_R8(Rx_Pse_Des_Thres_h));
		}
		else
		{
			seq_printf(seq, "RxRingSize%d	=0x%04x\n", i, RTL_R16(RxRingSize2+(ADDR_OFFSET*(i-1))));
			seq_printf(seq, "RxFDP%d		=0x%08x	RxCDO%d		=0x%04x\n",i,RTL_R32(RxFDP2+(ADDR_OFFSET*(i-1))),i,RTL_R16(RxCDO2+(ADDR_OFFSET*(i-1))));
			seq_printf(seq, "RxCPU_Des_Num%d	=0x%08x	RxCPU_Des_Thres%d=0x%08x\n", 
				i, RTL_R32(EthrntRxCPU_Des_Num2+(ADDR_OFFSET*(i-1))), 
				i, RTL_R32(EthrntRxCPU_Des_Wrap2+(ADDR_OFFSET*(i-1))));
		}
	}
	seq_printf(seq, "RRING_ROUTING1	=0x%08x	RRING_ROUTING2	=0x%08x\n", RTL_R32(RRING_ROUTING1), RTL_R32(RRING_ROUTING2));
	seq_printf(seq, "RRING_ROUTING3	=0x%08x	RRING_ROUTING4	=0x%08x\n", RTL_R32(RRING_ROUTING3), RTL_R32(RRING_ROUTING4));
	seq_printf(seq, "RRING_ROUTING5	=0x%08x	RRING_ROUTING6	=0x%08x\n", RTL_R32(RRING_ROUTING5), RTL_R32(RRING_ROUTING6));
	seq_printf(seq, "IO_CMD		=0x%08x	IO_CMD1		=0x%08x\n", RTL_R32(IO_CMD), RTL_R32(IO_CMD1));
	seq_printf(seq, "DIAG1_REG       =0x%08x\n",RTL_R32(DIAG1_REG));
	
	return len;
}

static int memrw_read(struct seq_file *seq, void *v)
{
	seq_printf(seq, "Memory operation only support \"r\" and \"w\" as the first parameter\n");
	seq_printf(seq, "Read format:	\"r mem_addr length\"\n");
	seq_printf(seq, "Write format:	\"w mem_addr mem_data\"\n");
	return 0;
}

static int memrw_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	char 		tmpbuf[64];
	unsigned int	*mem_addr, mem_data, mem_len;
	char		*strptr, *cmd_addr;
	char		*tokptr;
	unsigned int ring_num, i;
	unsigned int start_idx, end_idx;
	static struct re_private *data;
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}

	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		cmd_addr = strsep(&strptr," ");
		if (cmd_addr==NULL)
		{
			goto errout;
		}
		printk("cmd %s\n", cmd_addr);
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

#ifdef TX_RING_DEBUG
		if (!memcmp(cmd_addr, "txr", 3))
		{
			if(!data->tx_ring_backup_debug)
			{
				printk("%s %d invalid tx_ring_backup_debug !\n", __func__, __LINE__);
				goto errout;
			}
			ring_num=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			start_idx=simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			end_idx=simple_strtol(tokptr, NULL, 0);
			if(ring_num >= MAX_TXRING_NUM)
			{
				printk("%s %d invalid ring_num !\n", __func__, __LINE__);
				goto errout;
			}
			if(start_idx >= re_private_data.re8670_tx_ring_size[ring_num])
			{
				printk("%s %d invalid start_idx !\n", __func__, __LINE__);
				goto errout;
			}
			if(end_idx >= re_private_data.re8670_tx_ring_size[ring_num])
			{
				printk("%s %d invalid end_idx !\n", __func__, __LINE__);
				goto errout;
			}
			for(i=start_idx ; i<=end_idx ; i++)
			{
				printk("########################ring[%d] [i=%d]########################", ring_num, i);
				if(((DMA_TX_DESC *)&re_private_data.rtl8686_tx_ring_debug[ring_num].txDescriptor[i])->opts1&0x80000000)

				memDump(&re_private_data.rtl8686_tx_ring_debug[ring_num].dataBuffer[i], ((DMA_TX_DESC *)&re_private_data[gmac].rtl8686_tx_ring_debug[ring_num].txDescriptor[i])->opts1&0x1ffff, "", RTL8686_MEM_DUMP_FORMAT_ALL);
				printk("#################################################################\n");
			}
		}
		else
#endif
		if(!memcmp(cmd_addr, "r_addr_hex_text", 15))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "", RTL8686_MEM_DUMP_FORMAT_ALL);
		}
		else if (!memcmp(cmd_addr, "r_addr_hex", 10))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "", RTL8686_MEM_DUMP_FORMAT_ADDR | RTL8686_MEM_DUMP_FORMAT_HEX);
		}
		else if (!memcmp(cmd_addr, "r_hex", 5))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "", RTL8686_MEM_DUMP_FORMAT_HEX);
		}
		else if (!memcmp(cmd_addr, "r_text", 5))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "", RTL8686_MEM_DUMP_FORMAT_TEXT);
		}
		else if (!memcmp(cmd_addr, "r", 1))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_len=simple_strtol(tokptr, NULL, 0);
			memDump(mem_addr, mem_len, "", RTL8686_MEM_DUMP_FORMAT_ALL);
		}
		else if (!memcmp(cmd_addr, "w", 1))
		{
			mem_addr=(unsigned int*)simple_strtol(tokptr, NULL, 0);
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			mem_data=simple_strtol(tokptr, NULL, 0);
			WRITE_MEM32(mem_addr, mem_data);
			printk("Write memory 0x%p dat 0x%x: 0x%x\n", mem_addr, mem_data, READ_MEM32(mem_addr));
		}
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("Memory operation only support \"r\" and \"w\" as the first parameter\n");
		printk("Read format:	\"r mem_addr length\"\n");
		printk("Write format:	\"w mem_addr mem_data\"\n");
#ifdef TX_RING_DEBUG
		printk("Tx ring debug data buffer format:	\"txr ring_num start_idx end_idx\"\n");
#endif
	}
	return count;
}

#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
static int switch_mode_read(struct seq_file *seq, void *v)
{	  
	  switch(SWITCH_MODE)
	  {
		case RTL8686_Switch_Mode_Trap2Cpu:
			seq_printf(seq, "Asic switch mode : trap2cpu\n");
			break;
		case RTL8686_Switch_Mode_Normal:
			seq_printf(seq, "Asic switch mode : normal\n");
			break;
		default:
			seq_printf(seq, "Asic switch mode : Unknown\n");
	  }      
      return 0;
}

static int switch_mode_write(struct file *file, const char __user *buff, size_t len, loff_t *ppos)
{
	char 	tmpbuf[512];
	char		*strptr;	
	int retval = -1;
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		if(strlen(strptr)==0)
		{
			goto errout;
		}
		if(strncmp(strptr, "trap2cpu",8) == 0)
		{
			retval = switch_control_set_mode(RTL8686_Switch_Mode_Trap2Cpu);
			vlan_detag(GMAC_ON);
			retval = switch_trap2cpu();
#ifdef CONFIG_RTL_MULTI_LAN_DEV			
			change_dev_port_mapping(0,"eth0.2");
			change_dev_port_mapping(1,"eth0.3");
//			change_dev_port_mapping(2,"eth0.4");
//			change_dev_port_mapping(3,"eth0.5");
			change_dev_port_mapping(PON_PORT,"nas0");						
#endif						
		}
		else if(strncmp(strptr, "normal",6) == 0)
		{
			retval = switch_control_set_mode(RTL8686_Switch_Mode_Normal);
			vlan_detag(GMAC_OFF);
			retval = switch_normal();
#ifdef CONFIG_RTL_MULTI_LAN_DEV			
			change_dev_port_mapping(0,"eth0.2");
			change_dev_port_mapping(1,"eth0.3");
//			change_dev_port_mapping(2,"eth0.4");
//			change_dev_port_mapping(3,"eth0.5");
			change_dev_port_mapping(PON_PORT,"nas0");						
#endif	
		}
		else
		{
			goto errout;
		}
		if(retval==0)
			printk("write success ! \n");
		else
			printk("error : change mode fail ! \n");
	}
	else
	{
errout:
		printk("error input  (trap/normal)\n");
	}
	return len;
}
#endif //CONFIG_RTK_L34_ENABLE
#endif //CONFIG_RTL8686_SWITCH

static int misc_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;
	
	seq_printf(seq, "spin lock type: ");
#if (GMAC_SPIN_LOCK_TYPE==GMAC_SPIN_LOCK_TYPE_BH)
	seq_printf(seq, "BH\n");
#else
	seq_printf(seq, "IRQ_SAVE\n");
#endif
	seq_printf(seq, "Rx NAPI mode: ");
#ifdef RX_NAPI_MODE
	seq_printf(seq, "Enabled\n");
#else
	seq_printf(seq, "Disabled\n");
#endif
	seq_printf(seq, "Rx NAPI mode debug: ");
#ifdef RX_NAPI_MODE_DEBUG
	seq_printf(seq, "Enabled\n");
#else
	seq_printf(seq, "Disabled\n");
#endif
	seq_printf(seq, "Rx multiple ring interrpt split: ");
#ifdef RX_MRING_INT_SPLIT
	seq_printf(seq, "Enabled\n");
#else
	seq_printf(seq, "Disabled\n");
#endif
	seq_printf(seq, "iocmd_reg 0x%x\n", cp->iocmd_reg);
	seq_printf(seq, "iocmd1_reg 0x%x\n", cp->iocmd1_reg);
	seq_printf(seq, "TX jumbo frame: %s\n", cp->tx_jumbo_frame_enabled?"Enabled":"Disabled");

	return 0;
}

static int misc_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned int value;
	char	tmpbuf[64];
	char	*strptr, *var;
	char	*tokptr;
	void*	pBuf;
	int i, j;

#define VAR_NUM 16
	char var_name[VAR_NUM][64]={"iocmd_reg", "iocmd1_reg", "tx_jumbo_frame_enabled"};
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	unsigned int* pVar[VAR_NUM] = {&data->iocmd_reg, &data->iocmd1_reg, &data->tx_jumbo_frame_enabled, NULL};

	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		var = strsep(&strptr," ");
		if (var==NULL)
		{
			goto errout;
		}
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}

		for(i=0;strlen(var_name[i])&&pVar[i];i++){
			if(!memcmp(var, var_name[i], strlen(var_name[i]))){
				if(!strcmp(var, "tx_jumbo_frame_enabled")){
					value = simple_strtol(tokptr, NULL, 0);
					*pVar[i] = value;
					re8670_set_tx_jumbo(value);
				}else{
					value = simple_strtol(tokptr, NULL, 0);
					*pVar[i] = value;
				}
			}
		}

		if(!pVar[i]){
			goto errout;
		}

	}
	else
	{
errout:
		printk("iocmd_reg 0x%x\n", data->iocmd_reg);
		printk("iocmd1_reg 0x%x\n", data->iocmd1_reg);
		printk("tx_jumbo_frame_enabled: %s\n", data->tx_jumbo_frame_enabled?"Enabled":"Disabled");
	}

	return count;
}

static int dev_port_mapping_read(struct seq_file *seq, void *v)
{
	unsigned int totalDev = ((sizeof(rtl8686_dev_table))/(sizeof(struct rtl8686_dev_table_entry)));
	unsigned int i;
	
	seq_printf(seq, "PON PORT %d, CPU PORT %d\n", PON_PORT, CPU_PORT);
	seq_printf(seq, "DEV ability: ");
	for(i=0;i<totalDev;i++){
		seq_printf(seq, "%s ", rtl8686_dev_table[i].dev_instant->name);
	}
	seq_printf(seq, "\n");
	
	seq_printf(seq, "rx: phyPort -> dev[the packet rx from phyPort will send to kernel using dev]\n");
	for(i=0;i<SW_PORT_NUM;i++){
		seq_printf(seq, "port%d -> %s\n", i, re_private_data.port2dev[i]->name);
	}
	
	seq_printf(seq, "tx:dev -> txPortMask[when tx from dev, we will use this txPortMask]\n");
	for(i=0;i<totalDev;i++){
		seq_printf(seq, "%s -> 0x%x\n", 
			rtl8686_dev_table[i].dev_instant->name, DEVPRIV(rtl8686_dev_table[i].dev_instant)->txPortMask);
	}
#ifdef CONFIG_RTL8686_SWITCH 
	seq_printf(seq, "netdev carrier mapping\n");
	for(i=0;i<CPU_PORT;i++)
	{
		seq_printf(seq,"Port%d => ifname:%s , dev:%s(0x%p) , status:%d , changes:%d\n" , 
			i , LCDev_mapping[i].ifname , LCDev_mapping[i].phy_dev->name, LCDev_mapping[i].phy_dev, LCDev_mapping[i].status, LCDev_mapping[i].linkchangetimes);
	}
#endif
	return 0;
}

static int dev_port_mapping_write(struct file *file, const char __user *buff, size_t len, loff_t *ppos)
{
	char 		tmpbuf[64];
	char		*strptr;
	unsigned int port_num;//, i;
	char		*tokptr;
	unsigned long buf_size;
	
	buf_size = min(len, (sizeof(tmpbuf)-1));
	if (buff && !copy_from_user(tmpbuf, buff, buf_size)) {
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		port_num = simple_strtol(tokptr, NULL, 0);
		printk("port %d ", port_num);
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(tokptr[strlen(tokptr) - 1] == 0x0a)
			tokptr[strlen(tokptr) - 1] = 0x00;
		printk("assign to %s\n", tokptr);
		change_dev_port_mapping(port_num,tokptr);	
	}
	else
	{
errout:
		printk("num_of_port dev_name\n");
		return -EFAULT;
	}

	return len;
}

static int change_dev_tx_port_mask(int port_num ,char* name, int index)
{
	if(strcmp(name, "eth0")){
		DEVPRIV(rtl8686_dev_table[index].dev_instant)->txPortMask = 1 << port_num;
		printk("%s -> 0x%x\n", 
			rtl8686_dev_table[index].dev_instant->name, DEVPRIV(rtl8686_dev_table[index].dev_instant)->txPortMask);
	}
	return 0;
}
static int change_dev_port_mapping(int port_num ,char* name)
{
	unsigned int totalDev = ((sizeof(rtl8686_dev_table))/(sizeof(struct rtl8686_dev_table_entry)));
	char* dev_name;
	struct net_device *dev = NULL;
	int i;
	for(i=0;i<totalDev;i++){
		if(rtl8686_dev_table[i].dev_instant)
		{
			dev_name = rtl8686_dev_table[i].dev_instant->name;
			dev = rtl8686_dev_table[i].dev_instant;
		}
		else
		{
			printk("no dev_instant, strange.......\n");
			dev_name = rtl8686_dev_table[i].ifname;
		}
		if(!strcmp(dev_name, name)){
			re_private_data.port2dev[port_num] = rtl8686_dev_table[i].dev_instant;
			change_dev_tx_port_mask(port_num,name,i);
			break;
		}
	}
	if(i == totalDev){
		printk("can't find dev %s\n", name);
		return -1;
	}
	
#ifdef CONFIG_RTL8686_SWITCH 
	if(port_num<CPU_PORT && port_num>=0 && dev)
	{
		LCDev_mapping[port_num].phy_dev = dev;
		strcpy(LCDev_mapping[port_num].ifname,dev->name);
	}
#endif
	
	return 0;
}

static int port_to_rxfunc_read(struct seq_file *seq, void *v)
{
	unsigned int totalPortTable = SW_PORT_NUM;
	unsigned int i;
	//default set to eth0
	for(i=0;i<totalPortTable;i++){
		seq_printf(seq, "port%d -> 0x%p\n", i, re_private_data.port2rxfunc[i]);
	}
	return 0;
}

static int port_to_rxfunc_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	char 	tmpbuf[512];
	char		*strptr;	
	//int retval = -1, i;
	static struct re_private *data;
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}

	if (buf && !copy_from_user(tmpbuf, buf, count))
	{
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		if( strlen(strptr)==0 )
		{
			goto errout;
		}
#if defined(CONFIG_APOLLO_ROMEDRIVER)
		if(strncmp(strptr, "force2rg", 8) == 0)
		{
			re8686_register_rxfunc_all_port(&fwdEngine_rx_skb);
			printk("force NIC Rx hook to RG only!\n");
		}
		else 
#endif
		if(strncmp(strptr, "force2nf", 8) == 0)
		{
			re8686_register_rxfunc_all_port(&re8670_rx_skb);
			printk("force NIC Rx hook to PS only!\n");
		}
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
#if defined(CONFIG_APOLLO_ROMEDRIVER)
		printk("error input (force2rg/force2nf)\n");
#else
		printk("error input (force2nf)\n");
#endif
	}
	return count;
}

static int sw_cnt_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;
	int len = 0, i;

	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rx_hw_num", cp->cp_stats.rx_hw_num, "rx_sw_num", cp->cp_stats.rx_sw_num);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rer_runt", cp->cp_stats.rer_runt, "rer_ovf", cp->cp_stats.rer_ovf);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rdu", cp->cp_stats.rdu, "frag", cp->cp_stats.frag);
#ifdef CONFIG_RG_JUMBO_FRAME
	seq_printf(seq, "%-24s:%14d\n", "toobig", cp->cp_stats.toobig);
#endif
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "crcerr", cp->cp_stats.crcerr, "rcdf", cp->cp_stats.rcdf);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rx_no_mem", cp->cp_stats.rx_no_mem, "tx_sw_num", cp->cp_stats.tx_sw_num);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "tx_hw_num", cp->cp_stats.tx_hw_num, "tx_no_desc", cp->cp_stats.tx_no_desc);
#ifdef RX_NAPI_MODE
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rx_napi_poll", cp->cp_stats.rx_napi_poll, "rx_napi_interrupt", cp->cp_stats.rx_napi_interrupt);
#ifdef RX_NAPI_MODE_DEBUG
	unsigned long long total_packet_cnt = 0;
	for(i=0 ; i<MAX_NAPI_STATISTIC_NUM ; i++)
	{
		if(napi_statistic[i])
		{
			seq_printf(seq, "	napi_statistic[%d]=%d\n", i, napi_statistic[i]);
			total_packet_cnt = total_packet_cnt + napi_statistic[i];
		}
	}	
	seq_printf(seq, "	total_poll_and_interrupt=%llu\n", total_packet_cnt);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rx_napi_gro_normal", cp->cp_stats.rx_napi_gro_normal, "rx_napi_gro_drop", cp->cp_stats.rx_napi_gro_drop);
	seq_printf(seq, "%-24s:%14d			%-24s:%14d\n", "rx_napi_gro_merged_free", cp->cp_stats.rx_napi_gro_merged_free, "rx_napi_gro_held", cp->cp_stats.rx_napi_gro_held);
	seq_printf(seq, "%-24s:%14d\n", "rx_napi_gro_merged", cp->cp_stats.rx_napi_gro_merged);
#endif
#endif

	return len;
}

static int sw_cnt_write(struct file *file, const char __user *buff, size_t len, loff_t *ppos)
{
	char 	tmpbuf[512];
	char		*strptr;	
	static struct re_private *data;
	int i;
	
	data=PDE_DATA(file_inode(file));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buff && !copy_from_user(tmpbuf, buff, len))
	{
		tmpbuf[len] = '\0';
		strptr=tmpbuf;
		if( strlen(strptr)==0 )
		{
			goto errout;
		}
		if(strncmp(strptr, "all", 8) == 0 || strncmp(strptr, "1", 1) == 0)
		{
			data->cp_stats.rx_hw_num=0;
			data->cp_stats.rx_sw_num=0;
			data->cp_stats.rer_runt=0;
			data->cp_stats.rer_ovf=0;
			data->cp_stats.rdu=0;
			data->cp_stats.frag=0;
			data->cp_stats.toobig=0;
			data->cp_stats.crcerr=0;
			data->cp_stats.rcdf=0;
			data->cp_stats.rx_no_mem=0;
			data->cp_stats.tx_sw_num=0;
			data->cp_stats.tx_hw_num=0;
			data->cp_stats.tx_no_desc=0;
#ifdef RX_NAPI_MODE
			data->cp_stats.rx_napi_poll=0;
			data->cp_stats.rx_napi_interrupt=0;
#ifdef RX_NAPI_MODE_DEBUG
			for(i=0 ; i<MAX_NAPI_STATISTIC_NUM ; i++)
			{
				if(napi_statistic[i])
				{
					napi_statistic[i] = 0;
				}
			}
			data->cp_stats.rx_napi_gro_normal=0;
			data->cp_stats.rx_napi_gro_drop=0;
			data->cp_stats.rx_napi_gro_merged_free=0;
			data->cp_stats.rx_napi_gro_held=0;
			data->cp_stats.rx_napi_gro_merged=0;
#endif
#endif
			printk("all software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_hw_num", 9) == 0 || strncmp(strptr, "2", 1) == 0)
		{
			data->cp_stats.rx_hw_num=0;
			printk("rx_hw_num software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_sw_num", 9) == 0 || strncmp(strptr, "3", 1) == 0)
		{
			data->cp_stats.rx_sw_num=0;
			printk("rx_sw_num software counter cleared !\n");
		}
		else if(strncmp(strptr, "rer_runt", 8) == 0 || strncmp(strptr, "4", 1) == 0)
		{
			data->cp_stats.rer_runt=0;
			printk("rer_runt software counter cleared !\n");
		}
		else if(strncmp(strptr, "rer_ovf", 7) == 0 || strncmp(strptr, "5", 1) == 0)
		{
			data->cp_stats.rer_ovf=0;
			printk("rer_ovf software counter cleared !\n");
		}
		else if(strncmp(strptr, "rdu", 3) == 0 || strncmp(strptr, "6", 1) == 0)
		{
			data->cp_stats.rdu=0;
			printk("rdu software counter cleared !\n");
		}
		else if(strncmp(strptr, "frag", 4) == 0 || strncmp(strptr, "7", 1) == 0)
		{
			data->cp_stats.frag=0;
			printk("frag software counter cleared !\n");
		}
		else if(strncmp(strptr, "toobig", 6) == 0 || strncmp(strptr, "8", 1) == 0)
		{
			data->cp_stats.toobig=0;
			printk("toobig software counter cleared !\n");
		}
		else if(strncmp(strptr, "crcerr", 6) == 0 || strncmp(strptr, "9", 1) == 0)
		{
			data->cp_stats.crcerr=0;
			printk("crcerr software counter cleared !\n");
		}
		else if(strncmp(strptr, "rcdf", 4) == 0 || strncmp(strptr, "10", 2) == 0)
		{
			data->cp_stats.rcdf=0;
			printk("rcdf software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_no_mem", 9) == 0 || strncmp(strptr, "11", 2) == 0)
		{
			data->cp_stats.rx_no_mem=0;
			printk("rx_no_mem software counter cleared !\n");
		}
		else if(strncmp(strptr, "tx_sw_num", 9) == 0 || strncmp(strptr, "12", 2) == 0)
		{
			data->cp_stats.tx_sw_num=0;
			printk("tx_sw_num software counter cleared !\n");
		}
		else if(strncmp(strptr, "tx_hw_num", 9) == 0 || strncmp(strptr, "13", 2) == 0)
		{
			data->cp_stats.tx_hw_num=0;
			printk("tx_hw_num software counter cleared !\n");
		}
		else if(strncmp(strptr, "tx_no_desc", 10) == 0 || strncmp(strptr, "14", 2) == 0)
		{
			data->cp_stats.tx_no_desc=0;
			printk("tx_no_desc software counter cleared !\n");
		}
#ifdef RX_NAPI_MODE
		else if(strncmp(strptr, "rx_napi_poll", 12) == 0 || strncmp(strptr, "15", 2) == 0)
		{
			data->cp_stats.rx_napi_poll=0;
			printk("rx_napi_poll software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_interrupt", 17) == 0 || strncmp(strptr, "16", 2) == 0)
		{
			data->cp_stats.rx_napi_interrupt=0;
			printk("rx_napi_interrupt software counter cleared !\n");
		}
#ifdef RX_NAPI_MODE_DEBUG
		else if(strncmp(strptr, "napi_stat_reset", 15) == 0 || strncmp(strptr, "17", 2) == 0)
		{
			for(i=0 ; i<MAX_NAPI_STATISTIC_NUM ; i++)
			{
				if(napi_statistic[i])
				{
					napi_statistic[i] = 0;
				}
			}
			printk("napi_statistic software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_gro_normal", 18) == 0 || strncmp(strptr, "18", 2) == 0)
		{
			data->cp_stats.rx_napi_gro_normal=0;
			printk("rx_napi_gro_normal software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_gro_drop", 16) == 0 || strncmp(strptr, "19", 2) == 0)
		{
			data->cp_stats.rx_napi_gro_drop=0;
			printk("rx_napi_gro_drop software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_gro_merged_free", 23) == 0 || strncmp(strptr, "20", 2) == 0)
		{
			data->cp_stats.rx_napi_gro_merged_free=0;
			printk("rx_napi_gro_merged_free software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_gro_held", 16) == 0 || strncmp(strptr, "21", 2) == 0)
		{
			data->cp_stats.rx_napi_gro_held=0;
			printk("rx_napi_gro_held software counter cleared !\n");
		}
		else if(strncmp(strptr, "rx_napi_gro_merged", 18) == 0 || strncmp(strptr, "22", 2) == 0)
		{
			data->cp_stats.rx_napi_gro_merged=0;
			printk("rx_napi_gro_merged software counter cleared !\n");
		}
#endif
#endif
		else
		{
			goto errout;
		}
	}
	else
	{
errout:
		printk("error input: \n");
		printk("1/ all - clear all\n");
		printk("2/ rx_hw_num - clear rx_hw_num\n");
		printk("3/ rx_sw_num - clear rx_sw_num\n");
		printk("4/ rer_runt - clear rer_runt\n");
		printk("5/ rer_ovf - clear rer_ovf\n");
		printk("6/ rdu - clear rdu\n");
		printk("7/ frag - clear frag\n");
		printk("8/ toobig - clear toobig\n");
		printk("9/ crcerr - clear crcerr\n");
		printk("10/ rcdf - clear rcdf\n");
		printk("11/ rx_no_mem - clear rx_no_mem\n");
		printk("12/ tx_sw_num - clear tx_sw_num\n");
		printk("13/ tx_hw_num - clear tx_hw_num\n");
		printk("14/ tx_no_desc - clear tx_no_desc\n");
#ifdef RX_NAPI_MODE
		printk("15/ rx_napi_poll - clear rx_napi_poll\n");
		printk("16/ rx_napi_interrupt - clear rx_napi_interrupt\n");
#ifdef RX_NAPI_MODE_DEBUG
		printk("17/ napi_stat_reset - clear napi_stat_reset\n");
		printk("18/ rx_napi_gro_normal - clear rx_napi_gro_normal\n");
		printk("19/ rx_napi_gro_drop - clear rx_napi_gro_drop\n");
		printk("20/ rx_napi_gro_merged_free - clear rx_napi_gro_merged_free\n");
		printk("21/ rx_napi_gro_held - clear rx_napi_gro_held\n");
		printk("22/ rx_napi_gro_merged - clear rx_napi_gro_merged\n");
#endif
#endif
	}
	return len;
}

static int rx_ring_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;
	int len = 0;
	int i = 0,j = 0;

	for(j=0;j<MAX_RXRING_NUM;j++)
	{
		if(cp->rx_ring_show_bitmap&(1<<j))
		{
			seq_printf(seq, "==================rx_ring [%d] info==================\n\n",j);
			if(cp->rx_Mring[j] == 0 || cp->rx_skb[j] == 0){
				printk("no rx_ring info!\n");
				continue;
			}

			for(i=0;i<cp->re8670_rx_ring_size[j];i++){
				seq_printf(seq, "[idx%3d]:desc[0x%p]->skb[0x%p]->buf[0x%08x]:%s", 
					i, &cp->rx_Mring[j][i], cp->rx_skb[j][i].skb, 
					cp->rx_Mring[j][i].addr, 
					(cp->rx_Mring[j][i].opts1 & DescOwn)? "NIC" : "CPU");
				if(i == cp->rx_Mtail[j]){
					seq_printf(seq, "<=rx_tail");
				}
				seq_printf(seq, "\n");
			}
		}
	}
	return len;
}

static int rx_ring_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	unsigned int	ring_num, fc_enabled;
	static struct re_private *data;
	char	tmpbuf[64];
	char	*strptr;
	char	*tokptr;
	int 	i=0;
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}

	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count-1] = '\0';
		strptr=tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		if(!strcmp(tokptr, "free"))
		{
			printk("\r\nFree 20 Rx skb to GMAC ring 0 !! \n\n",0);
			if(data->rx_Mring[0] == 0 || data->rx_skb[0] == 0)
			{
				printk("no rx_ring info!\n");
			}

			for(i=0;i<20;i++)
			{
				printk("[idx%3d]:desc[0x%p] \n", data->rx_Mtail[0], &data->rx_Mring[0][data->rx_Mtail[0]]);
				data->rx_Mring[0][data->rx_Mtail[0]].opts1 = (DescOwn | data->rx_buf_sz) | ((data->rx_Mtail[0] == (data->re8670_rx_ring_size[0] - 1))?RingEnd:0);
				updateGmacFlowControl(data->rx_Mtail[0], 0);
				data->rx_Mtail[0] = NEXT_RX(data->rx_Mtail[0],data->re8670_rx_ring_size[0]);
			}
		}
		else if(!strcmp(tokptr, "fc"))
		{
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;
			}
			ring_num=simple_strtol(tokptr, NULL, 0);
			if(ring_num>=MAX_RXRING_NUM)
			{
				goto errout;	
			}
			tokptr = strsep(&strptr," ");
			if (tokptr==NULL)
			{
				goto errout;	
			}
			fc_enabled=simple_strtol(tokptr, NULL, 0);
			if(fc_enabled != 0 && fc_enabled != 1)
			{
				goto errout;
			}
			re8686_set_flow_control(ring_num, fc_enabled);
			printk("\r\n ring%d flow control is %s \n", ring_num, fc_enabled?"Enabled":"Disabled");
			goto show_fc_result;
		}
		else if(!strcmp(tokptr, "?") || !strcmp(tokptr, "help"))
		{
			goto errout;
		}
		else 
		{
			data->rx_ring_show_bitmap = simple_strtol(tokptr, NULL, 0);
			printk("\r\nrx_ring_show_bitmap 0x%08x \n", data->rx_ring_show_bitmap);
		}
	}
	else
	{
errout:
		printk("\r\nRx ring operation only support \"fc\", \"?\" or \"help\" as the first parameter\n");
		printk("Ring flow control:	\"fc ring_num(0~%d) switch(0/1)\"\n", (MAX_RXRING_NUM-1));
		printk("rx_ring bitmap: 0x%08x\n", data->rx_ring_show_bitmap);
show_fc_result:
		printk("flow control of each Rx ring:\n");
		for(i=0;i<MAX_RXRING_NUM;i++)
		{
			printk("	Rx ring %d is %s\n", i, (data->re8670_rx_flow_control_status[i]==GMAC_ON)?"ON":"OFF");
		}
	}
	return count;
}

static int tx_ring_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;
	int len = 0;
	int i = 0,j = 0;

	for(j=0;j<MAX_TXRING_NUM;j++)
	{
		if(cp->tx_ring_show_bitmap&(1<<j))
		{
			seq_printf(seq, "=============FDP%d:tx_ring [%d] info==================\n\n",idx_sw2hw(j)+1,j);
			if(cp->tx_Mhqring[j] == 0 || cp->tx_skb[j] == 0){
				printk("no tx_ring info\n");
				continue;
			}

			for(i=0;i<cp->re8670_tx_ring_size[j];i++){
				seq_printf(seq, "[idx%3d]:desc[0x%p]->skb[0x%p]->buf[0x%08x]:%s", 
					i, &cp->tx_Mhqring[j][i], cp->tx_skb[j][i].skb, 
					cp->tx_Mhqring[j][i].addr, 
					(cp->tx_Mhqring[j][i].opts1 & DescOwn)? "NIC" : "CPU");
				if(i == cp->tx_Mhqtail[j]){
					seq_printf(seq, "<=tx_hqtail");
				}
				if(i == cp->tx_Mhqhead[j]){
					seq_printf(seq, "<=tx_hqhead");
				}
				seq_printf(seq, "\n");
			}
		}
	}

	return len;
}

static int tx_ring_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	char 	tmpbuf[64];
	char	*strptr;
	char	*tokptr;
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		data->tx_ring_show_bitmap = simple_strtol(tokptr, NULL, 0);
		printk("tx_ring_show_bitmap 0x%08x\n", data->tx_ring_show_bitmap);		
	}
	else
	{
errout:
		printk("tx_ring_show_bitmap: 0x%08x\n", data->tx_ring_show_bitmap);
	}

	return count;
}

static int nic_tx_ring_dump_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	char	tmpbuf[64];
	char	*strptr;
	char	*tokptr;
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		data->tx_ring_show_bitmap = simple_strtol(tokptr, NULL, 0);
		printk("tx_ring_show_bitmap 0x%08x\n", data->tx_ring_show_bitmap);		
	}
	else
	{
errout:
		printk("tx_ring_show_bitmap: 0x%08x\n", data->tx_ring_show_bitmap);
	}

	return count;
}

void nic_rx_ring_dump(struct seq_file *seq)
{
	struct re_private *cp = &re_private_data;
	DMA_RX_DESC *rxd;
	int i;
	int ring_index=0;

	for(i=0;i<cp->re8670_rx_ring_size[ring_index];i++)
	{
		rxd = (DMA_RX_DESC *)((u32)&cp->rx_Mring[ring_index][i]|0xa0000000);
		seq_printf(seq, "%08x[%03d] %08x %08x %08x %08x OWN=%d E=%d LEN=%05d\n",(u32)&rxd->opts1,i,rxd->opts1,rxd->addr,rxd->opts2,rxd->opts3
			,(rxd->opts1&0x80000000)?1:0
			,(rxd->opts1&0x40000000)?1:0
			,(rxd->opts1&0xfff)
		);
	}
	seq_printf(seq, "\n");
}

static int nic_rx_ring_dump_read(struct seq_file *seq, void *v)
{
	nic_rx_ring_dump(seq);
	return 0;
}

static int nic_rx_ring_dump_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	char	tmpbuf[64];
	char	*strptr;
	char	*tokptr;
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpbuf, buf, count)) {
		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		tokptr = strsep(&strptr," ");
		if (tokptr==NULL)
		{
			goto errout;
		}
		data->rx_ring_show_bitmap = simple_strtol(tokptr, NULL, 0);
		printk("rx_ring_show_bitmap 0x%08x \n", data->rx_ring_show_bitmap); 	
	}
	else
	{
errout:
		printk("rx_ring bitmap: 0x%08x\n", data->rx_ring_show_bitmap);
	}

	return count;
}

#ifdef KERNEL_SOCKET
struct workqueue_struct *wq=NULL;
struct wq_wrapper{
    struct work_struct worker;
};
struct wq_wrapper wq_data;
#endif

void nic_tx_ring_dump(struct seq_file *seq)
{
	struct re_private *cp = &re_private_data;
	DMA_TX_DESC *txd;
	int i;
	int ring_index=0;
	
	for(i=0;i<cp->re8670_tx_ring_size[ring_index];i++)
	{
		if(cp->tx_ring_show_bitmap&(1<<ring_index))
		{
			txd = (DMA_TX_DESC *)((u32)&cp->tx_Mhqring[ring_index][i]|0xa0000000);
			
			seq_printf(seq, "%08x[%03d] %08x %08x %08x OWN=%d E=%d F=%d L=%d LEN=%05d LSO=%d MTU=%d\n",(u32)&txd->opts1,i,txd->opts1,txd->addr,txd->opts2
				,(txd->opts1&0x80000000)?1:0
				,(txd->opts1&0x40000000)?1:0
				,(txd->opts1&0x20000000)?1:0
				,(txd->opts1&0x10000000)?1:0
				,(txd->opts1&0x1ffff)			
				,(txd->opts4&0x80000000)?1:0
				,(txd->opts4&0x7ff00000)>>20
			);
		}
	}
	seq_printf(seq, "\n");

#ifdef KERNEL_SOCKET
	// free old workqueue
	if (wq) {
		flush_workqueue(wq);
		destroy_workqueue(wq);
		wq=NULL;
	}

	INIT_WORK(&wq_data.worker, kernel_socket);
#ifdef TCP_SOCKET	
	wq = create_singlethread_workqueue("tcp_kernel_socket wq"); 
#elif defined(UDP_SOCKET)
	wq = create_singlethread_workqueue("udp_kernel_socket wq"); 
#else
	#error "not config"
#endif
	if (!wq){
		printk("ERR AT:%s %d\n",__func__,__LINE__);			
		return;
	}
	queue_work(wq, &wq_data.worker);	
	printk("%s %d\n",__func__,__LINE__);
#endif
	
}

static int nic_tx_ring_dump_read(struct seq_file *seq, void *v)
{
	nic_tx_ring_dump(seq);
	return 0;
}

static int padding_enable_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;
	int len=0;

	//printk("[padding_enable = %d]\n", padding_enable);
	switch (cp->padding_enable) {
	case 0:
		seq_printf(seq, "0, (padding is disable)\n");
		break;
	case 1:
		seq_printf(seq, "1, (padding is enable)");
		break;
	default:
		seq_printf(seq, "Error, (padding_enable is invalid)\n");
	}

	return len;
}

static int padding_enable_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned char tmpBuf[16] = {0};
	int i=0;
	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}

	if (buf && count==2 && !copy_from_user(tmpBuf, buf, count))
	{
		tmpBuf[count] = '\0';
		i=simple_strtoul(tmpBuf, NULL, 10);
		switch (i) {
		case 0:
			data->padding_enable=0;
			REG32(0xB8012040) |= 0x1;
			printk("write 0 to disable padding\n");
			break;
		case 1:
			data->padding_enable=1;
			REG32(0xB8012040) &= (~0x1);
			printk("write 1 to enable padding\n");
			break;
		default:
			printk("Unknown Setting\nDisable: echo 0 > /proc/rtl8686gmac/padding_enable\nEnable: echo 1 > /proc/rtl8686gmac/padding_enable\n");
			break;
		}
	}
	return count;
}

static int skb_allocate_mem_threshold_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;

	seq_printf(seq, "dynamic allocate skb when mem available >= %d KB\n", cp->skb_allocate_mem_threshold);
	
	return 0;
}

static int skb_allocate_mem_threshold_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;	
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}
	
	if (buf && !copy_from_user(tmpBuf, buf, len))
	{
		data->skb_allocate_mem_threshold=simple_strtoul(tmpBuf, NULL, 10);
		printk("write skb_allocate_mem_threshold to %d KB\n", data->skb_allocate_mem_threshold);
		return count;
	}
	
	return -EFAULT;
}

static int skb_dynamic_allocate_disable_read(struct seq_file *seq, void *v)
{
	struct re_private *cp = &re_private_data;

	seq_printf(seq, "allocate dynamic skb: %s\n", cp->skb_dynamic_allocate_disable?"Disabled":"Enabled");

	return 0;
}

static int skb_dynamic_allocate_disable_write(struct file *filp, char *buf, size_t count, loff_t *offp )
{
	static struct re_private *data;
	unsigned char tmpBuf[16] = {0};
	int len = (count > 15) ? 15 : count;
	data=PDE_DATA(file_inode(filp));
	if(!(data)){
		printk(KERN_INFO "Null data");
		return 0;
	}

	if (buf && !copy_from_user(tmpBuf, buf, len))
	{
		data->skb_dynamic_allocate_disable=(u8)simple_strtoul(tmpBuf, NULL, 10);
		printk("allocate dynamic skb: %s\n", data->skb_dynamic_allocate_disable?"Disabled":"Enabled");
		return count;
	}

	return -EFAULT;
}

static int dbg_level_open(struct inode *inode, struct file *file)
{
	return single_open(file, dbg_level_read, inode->i_private);
}

static const struct proc_ops dbglv_fops = {
	.proc_open           = dbg_level_open,
	.proc_read           = seq_read,
	.proc_write          = dbg_level_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int dbg_times_open(struct inode *inode, struct file *file)
{
	return single_open(file, dbg_times_read, inode->i_private);
}

static const struct proc_ops dbgtimes_fops = {
	.proc_open           = dbg_times_open,
	.proc_read           = seq_read,
	.proc_write          = dbg_times_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int hwreg_open(struct inode *inode, struct file *file)
{
	return single_open(file, hw_reg_read, inode->i_private);
}
static const struct proc_ops hwreg_fops = {
	.proc_open           = hwreg_open,
	.proc_read           = seq_read,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int memrw_open(struct inode *inode, struct file *file)
{
	return single_open(file, memrw_read, inode->i_private);
}
static const struct proc_ops mem_fops = {
	.proc_open           = memrw_open,
	.proc_read           = seq_read,
	.proc_write          = memrw_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int sw_cnt_open(struct inode *inode, struct file *file)
{
	return single_open(file, sw_cnt_read, inode->i_private);
}
static const struct proc_ops swcnt_fops = {
	.proc_open           = sw_cnt_open,
	.proc_read           = seq_read,
	.proc_write          = sw_cnt_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int dev_port_mapping_open(struct inode *inode, struct file *file)
{
	return single_open(file, dev_port_mapping_read, inode->i_private);
}

static const struct proc_ops devport_fops = {
	.proc_open		= dev_port_mapping_open,
	.proc_read		= seq_read,
	.proc_write		= dev_port_mapping_write,
	.proc_lseek     = seq_lseek,
	.proc_release	= single_release,
};

static int misc_open(struct inode *inode, struct file *file)
{
	return single_open(file, misc_read, inode->i_private);
}
static const struct proc_ops misc_fops = {
	.proc_open           = misc_open,
	.proc_read           = seq_read,
	.proc_write          = misc_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int port_to_rxfunc_open(struct inode *inode, struct file *file)
{
	return single_open(file, port_to_rxfunc_read, inode->i_private);
}
static const struct proc_ops port2rx_fops = {
	.proc_open           = port_to_rxfunc_open,
	.proc_read           = seq_read,
	.proc_write          = port_to_rxfunc_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
static int swmode_open(struct inode *inode, struct file *file)
{
	return single_open(file, switch_mode_read, inode->i_private);
}
static const struct proc_ops swmode_fops = {
	.proc_open           = swmode_open,
	.proc_read           = seq_read,
	.proc_write          = switch_mode_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};
#endif // CONFIG_RTK_L34_ENABLE
#endif // CONFIG_RTL8686_SWITCH

#ifdef RE8686_VERIFY
static int verify_open(struct inode *inode, struct file *file)
{
	return single_open(file, verify_read, inode->i_private);
}
static const struct proc_ops verify_ops = {
	.proc_open           = verify_open,
	.proc_read           = seq_read,
	.proc_write          = verify_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};
#endif //RE8686_VERIFY

static int rx_ring_open(struct inode *inode, struct file *file)
{
	return single_open(file, rx_ring_read, inode->i_private);
}
static const struct proc_ops rxring_fops = {
	.proc_open           = rx_ring_open,
	.proc_read           = seq_read,
	.proc_write          = rx_ring_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int tx_ring_open(struct inode *inode, struct file *file)
{
	return single_open(file, tx_ring_read, inode->i_private);
}
static const struct proc_ops txring_fops = {
	.proc_open           = tx_ring_open,
	.proc_read           = seq_read,
	.proc_write          = tx_ring_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int rx_ring_detail_open(struct inode *inode, struct file *file)
{
	return single_open(file, nic_rx_ring_dump_read, inode->i_private);
}
static const struct proc_ops rxdetail_fops = {
	.proc_open           = rx_ring_detail_open,
	.proc_read           = seq_read,
	.proc_write          = nic_rx_ring_dump_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int tx_ring_detail_open(struct inode *inode, struct file *file)
{
	return single_open(file, nic_tx_ring_dump_read, inode->i_private);
}
static const struct proc_ops txdetail_fops = {
	.proc_open           = tx_ring_detail_open,
	.proc_read           = seq_read,
	.proc_write          = nic_tx_ring_dump_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int padding_open(struct inode *inode, struct file *file)
{
	return single_open(file, padding_enable_read, inode->i_private);
}
static const struct proc_ops padding_fops = {
	.proc_open           = padding_open,
	.proc_read           = seq_read,
	.proc_write          = padding_enable_write,
	.proc_lseek          = seq_lseek,
	.proc_release        = single_release,
};

static int skb_allocate_mem_threshold_open(struct inode *inode, struct file *file)
{
	return single_open(file, skb_allocate_mem_threshold_read, inode->i_private);
}

static const struct proc_ops skb_allocate_mem_threshold_fops = {
	.proc_open		= skb_allocate_mem_threshold_open,
	.proc_read		= seq_read,
	.proc_write		= skb_allocate_mem_threshold_write,
	.proc_lseek     = seq_lseek,
	.proc_release	= single_release,
};

static int skb_dynamic_allocate_disable_open(struct inode *inode, struct file *file)
{
	return single_open(file, skb_dynamic_allocate_disable_read, inode->i_private);
}

static const struct proc_ops skb_dynamic_allocate_disable_fops = {
	.proc_open		= skb_dynamic_allocate_disable_open,
	.proc_read		= seq_read,
	.proc_write		= skb_dynamic_allocate_disable_write,
	.proc_lseek     = seq_lseek,
	.proc_release	= single_release,
};

#define RTL8686_PROC_DIR_NAME "rtl8686gmac"
struct proc_dir_entry *rtl8686_proc_dir=NULL;
#define RTL8686_GMAC0_PROC_DIR_NAME_SYMLINK "eth_nic"
struct proc_dir_entry *rtl8686_proc_dir_symlink=NULL;

#define MAX_RTK_NI_PROC_NUM		50

struct rtk_ni_proc_entry {
	char *proc_name;
	struct proc_ops *op;
	char isRoot;
};

static struct rtk_ni_proc_entry rtk_ni_proc_table[MAX_RTK_NI_PROC_NUM] = {
	{"dbg_level", &dbglv_fops, 0},
	{"dbg_times", &dbgtimes_fops, 0},
	{"hw_reg", &hwreg_fops, 0},
	{"mem", &mem_fops, 0},
	{"sw_cnt", &swcnt_fops, 0},
	{"dev_port_mapping", &devport_fops, 0},
	{"misc", &misc_fops, 0},
	{"port2rxfunc", &port2rx_fops, 0},
#ifdef CONFIG_RTL8686_SWITCH
#ifndef CONFIG_RTK_L34_ENABLE
	{"switch_mode", &swmode_fops, 0},
#endif
#endif
#ifdef RE8686_VERIFY
	{"verify", &verify_fops, 0},
#endif
	{"rx_ring", &rxring_fops, 0},
	{"tx_ring", &txring_fops, 0},
	{"rx_ring_detail", &rxdetail_fops, 0},
	{"tx_ring_detail", &txdetail_fops, 0},
	{"padding_enable", &padding_fops, 0},
	{"skb_allocate_mem_threshold", &skb_allocate_mem_threshold_fops, 0},
	{"skb_dynamic_allocate_disable", &skb_dynamic_allocate_disable_fops, 0},
	{NULL, NULL}
};

static void rtl8686_proc_debug_init(void)
{
	struct re_private *cp = &re_private_data;
	char org_proc_name[128];
	int i;
	
	if(rtl8686_proc_dir==NULL)
		rtl8686_proc_dir = proc_mkdir(RTL8686_PROC_DIR_NAME, NULL);
	
	if(rtl8686_proc_dir_symlink==NULL)
		rtl8686_proc_dir_symlink = proc_mkdir(RTL8686_GMAC0_PROC_DIR_NAME_SYMLINK, NULL);

	for (i=0 ; i<MAX_RTK_NI_PROC_NUM ; i++)
	{
		if (rtk_ni_proc_table[i].proc_name == NULL)
			break;

		proc_create_data(rtk_ni_proc_table[i].proc_name, 0, rtl8686_proc_dir, rtk_ni_proc_table[i].op, cp);

		snprintf(org_proc_name, sizeof(org_proc_name)-1, "/proc/%s/%s", RTL8686_PROC_DIR_NAME, rtk_ni_proc_table[i].proc_name);

		if(!proc_symlink(rtk_ni_proc_table[i].proc_name, rtl8686_proc_dir_symlink, org_proc_name))
			return;
	}
}

struct net_device_ops rtl_netdevops = {
    .ndo_open       = re8670_open,
    .ndo_stop       = re8670_close,
#if defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK) ||defined(CONFIG_APOLLO_ROMEDRIVER)
    .ndo_start_xmit = re8670_start_xmit_check,
#else
	.ndo_start_xmit = re8670_start_xmit,
#endif
    .ndo_do_ioctl   = re8670_ioctl,
    .ndo_tx_timeout = re8670_tx_timeout,
	.ndo_set_rx_mode = re8670_set_rx_mode,
	.ndo_set_mac_address = re8686_set_mac_addr,
	.ndo_get_stats = re8670_get_stats,
#ifdef CONFIG_REALTEK_HW_LSO
	.ndo_change_mtu = re8670_set_mtu,
#endif
};
#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)
struct net_device_ops rtl_wlan1_netdevops = {
    .ndo_open       = re8670_open,
    .ndo_stop       = re8670_close,
#if defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK) ||defined(CONFIG_APOLLO_ROMEDRIVER)
    .ndo_start_xmit = re8670_start_xmit_check,
#else
	.ndo_start_xmit = re8670_start_xmit,
#endif
    .ndo_do_ioctl   = vwlan_ioctl,
    .ndo_tx_timeout = re8670_tx_timeout,
	.ndo_set_rx_mode = re8670_set_rx_mode,
	.ndo_set_mac_address = vwlan_set_hwaddr,
	.ndo_get_stats = re8670_get_stats,
#ifdef CONFIG_REALTEK_HW_LSO
	.ndo_change_mtu = re8670_set_mtu,
#endif
};
#endif

void port_relate_setting(void){
	int i;
	unsigned int totalDev = ((sizeof(rtl8686_dev_table))/(sizeof(struct rtl8686_dev_table_entry)));
	unsigned int old_phy_port_mapping[7] = {CPU_PORT, 0, 1, 4, 5, PON_PORT, PON_PORT};

	//rx function
	re8686_reset_rxfunc_to_default();

	//port2dev: default set to eth0
	for(i=0;i<SW_PORT_NUM;i++){
		re_private_data.port2dev[i] = eth_net_dev;
	}
	//phy port re-map
	if(SOC_ID == 0x0371){
		PON_PORT = 3;
		for(i=0;i<totalDev;i++){
			rtl8686_dev_table[i].phyPort = old_phy_port_mapping[i];
		}
	}
	
	for(i=0;i<totalDev;i++){
		DEVPRIV(rtl8686_dev_table[i].dev_instant)->txPortMask = 
			(rtl8686_dev_table[i].phyPort == CPU_PORT) ? 0 : (1<<rtl8686_dev_table[i].phyPort);
	}
}

#if defined(CONFIG_APOLLO_ROMEDRIVER) //&& defined(CONFIG_GPON_FEATURE)
extern int rtk_rg_fwdEngine_xmit (struct sk_buff *skb, struct net_device *dev);
#else 
#if defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK)
extern int rtk_rg_fwdEngine_xmit (struct sk_buff *skb, struct net_device *dev);
#endif
#endif

#if defined(CONFIG_APOLLO_ROMEDRIVER) || defined(CONFIG_RG_SIMPLE_PROTOCOL_STACK)
__IRAM_NIC int re8670_start_xmit_check(struct sk_buff *skb, struct net_device *dev)
{
        // direct tx
        if(memcmp(skb->dev->name,"wlan1",5)==0 || memcmp(skb->dev->name,"vwlan", 5)==0)
        {
                return re8670_start_xmit_txInfo(skb,dev,NULL,NULL);
        }
        else
        {       // send to fwdEngine
            struct tcphdr *tcph;
            unsigned char *pData = skb->data;	
			struct iphdr *iph;	
#ifdef CONFIG_RTK_HOST_SPEEDUP
            if (isHostSpeedUpEnable())
            {


                pData += 12;
                if (*(unsigned short *)pData == 0x8100)
                    pData += 4;
                if (((*(unsigned short *)pData == 0x8864) && (*(unsigned short *)(pData+8) == 0x0021)) || 
                    (*(unsigned short *)pData == 0x0800))
                {
                   

                    if (*(unsigned short *)pData == 0x0800)
                        iph = (struct iphdr *)(pData + 2);
                    else
                        iph = (struct iphdr *)(pData + 10);
                    
                    if (IPPROTO_TCP == iph->protocol)
                    {
                        tcph = (struct tcphdr*)((__u32 *)iph + iph->ihl);

                        if (shouldSpeedUp(1, iph->daddr, iph->saddr, tcph->dest, tcph->source))
                        {
                            return re8670_start_xmit_txInfo(skb,dev,NULL,NULL);
                        }
                    }
                }
            }
#endif
#ifdef	SMBSHORTCUT
			if ( smbscflag ){
				pData += 12;
				if (*(unsigned short *)pData == 0x8100)
						pData += 4;
				if (((*(unsigned short *)pData == 0x8864) && (*(unsigned short *)(pData+8) == 0x0021)) ||
						(*(unsigned short *)pData == 0x0800))
				{
					
					if (*(unsigned short *)pData == 0x0800)
						iph = (struct iphdr *)(pData + 2);
					else
						iph = (struct iphdr *)(pData + 10);		
					tcph = (struct tcphdr*)((__u32 *)iph + iph->ihl);				
					if (checkLocalIPPort(iph->saddr, tcph->source))
					{
							return re8670_start_xmit_txInfo(skb,dev,NULL,NULL);
					}					
				}
			}
#endif		
            return rtk_rg_fwdEngine_xmit (skb,dev);
        }
}
#endif

static unsigned char cpu_port_mac[6] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00};

/* parse address passed by u-boot */
static int __init ethaddr_setup(char *line)
{
	sscanf(line, "%hhx:%hhx:%hhx:%hhx:%hhx:%hhx",
	       &cpu_port_mac[0], &cpu_port_mac[1],
	       &cpu_port_mac[2], &cpu_port_mac[3],
	       &cpu_port_mac[4], &cpu_port_mac[5]);
	return 0;
}
__setup("ethaddr=", ethaddr_setup);

static int rtk_gmac_re_private_data_init(void)
{
	struct re_private *cp = &re_private_data;
	unsigned int rx_ring_idx;

	cp->skb_allocate_mem_threshold = 2000; // 2000 KB default

	///--init re_private_data
#ifdef TX_RING_DEBUG
	cp->tx_ring_backup_debug = ON;
#endif

#ifdef RX_NAPI_MODE
	cp->napi_budget = GMAC_RX_NAPI_BUDGET;
#endif

	cp->gmac_cpu_port = CPU_PORT;

	cp->re8670_rx_ring_size[0] = RE8670_RX_RING1_SIZE;
	cp->re8670_rx_ring_size[1] = RE8670_RX_RING2_SIZE;
	cp->re8670_rx_ring_size[2] = RE8670_RX_RING3_SIZE;
	cp->re8670_rx_ring_size[3] = RE8670_RX_RING4_SIZE;
	cp->re8670_rx_ring_size[4] = RE8670_RX_RING5_SIZE;
	cp->re8670_rx_ring_size[5] = RE8670_RX_RING6_SIZE;
	
	cp->re8670_tx_ring_size[0] = RE8670_TX_RING1_SIZE;
	cp->re8670_tx_ring_size[1] = RE8670_TX_RING2_SIZE;
	cp->re8670_tx_ring_size[2] = RE8670_TX_RING3_SIZE;
	cp->re8670_tx_ring_size[3] = RE8670_TX_RING4_SIZE;
	cp->re8670_tx_ring_size[4] = RE8670_TX_RING5_SIZE;

	cp->rx_multiring_bitmap = RX_MULTIRING_BITMAP;
	cp->tx_multiring_bitmap = TX_MULTIRING_BITMAP;

	cp->rx_only_ring1 = RX_ONLY_RING1;
	cp->rx_not_only_ring1 = RX_NOT_ONLY_RING1;
	
	cp->iocmd_reg = CMD_CONFIG;
#ifdef CONFIG_DUALBAND_CONCURRENT
	cp->iocmd1_reg = CMD1_CONFIG | (RX_NOT_ONLY_RING1<<25) | TX_RR_scheduler | 0x3f<<16  | txq1_h ; // set RR scheduler and tx ring 1 high queue
#else
	cp->iocmd1_reg = CMD1_CONFIG | (RX_NOT_ONLY_RING1<<25) | RX_MULTIRING_BITMAP << 16 | txq1_h; // set TX ring 1 to high queue
#endif

	spin_lock_init (&(cp->stats_lock));

	for(rx_ring_idx=0 ; rx_ring_idx<MAX_RXRING_NUM ; rx_ring_idx++)
	{
		cp->re8670_rx_flow_control_status[rx_ring_idx] = GMAC_ON;
	}
	cp->rx_ring_show_bitmap = 0x1;
	cp->tx_ring_show_bitmap = 0x1;
#ifdef HW_LSO_ENABLE
	cp->tx_jumbo_frame_enabled = GMAC_OFF;
#else
	cp->tx_jumbo_frame_enabled = GMAC_ON;
#endif
	cp->debug_enable = 0;
	cp->debug_times = 0;
	cp->padding_enable = 0;
	cp->pauseBySwRingBitmap = 0;
	cp->tx_int_mitigation = 0xd;
	cp->tx_int_mitigation_timer = 1;

	cp->rx_buff_size = SKB_BUF_SIZE;	
	cp->skb_dynamic_allocate_disable = GMAC_ON;
	
	return 0;
}

int __init re8670_probe (void)
{
	struct net_device *dev;
	int rc;
	void *regs=(void*)ETHBASE;	
	unsigned i, j;
#ifdef CONFIG_RG_SIMPLE_PROTOCOL_STACK 
	unsigned wanCount=0;
#endif
	unsigned int totalDev = ((sizeof(rtl8686_dev_table))/(sizeof(struct rtl8686_dev_table_entry)));
    extern int drv_nic_rxhook_init(void);
#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)
	extern int vwlan_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd);
#endif

#ifdef MODULE
	printk("%s", version);
#endif
#ifndef MODULE
	static int version_printed;
	if (version_printed++ == 0)
		printk("%s", version);
#endif
	printk("TX[%d,%d,%d,%d,%d] , RX[%d,%d,%d,%d,%d,%d]\n" , 
		RE8670_TX_RING1_SIZE, RE8670_TX_RING2_SIZE, RE8670_TX_RING3_SIZE, RE8670_TX_RING4_SIZE,
		RE8670_TX_RING5_SIZE, RE8670_RX_RING1_SIZE, RE8670_RX_RING2_SIZE, RE8670_RX_RING3_SIZE,
		RE8670_RX_RING4_SIZE, RE8670_RX_RING5_SIZE, RE8670_RX_RING6_SIZE);

	//allocate and register root dev first
	dev = alloc_etherdev(sizeof(struct re_dev_private));
	if (!dev){
		printk("%s %d\n", __func__, __LINE__);
		goto err_out_iomap;
	}
#ifdef CONFIG_RTL8686_SWITCH 
	memset(LCDev_mapping, 0 , CPU_PORT * totalDev);
#endif
	//reset re_private_data
	memset(&re_private_data, 0, sizeof(struct re_private));
	rtk_gmac_re_private_data_init();

	dev->irq = BSP_GMAC_IRQ;        // internal phy
	re_private_data.dev = dev;
	spin_lock_init (&(re_private_data.tx_lock));
	spin_lock_init (&(re_private_data.rx_lock));
	re_private_data.regs = regs;
	memset(&re_private_data.rx_tasklets, 0, sizeof(struct tasklet_struct));
	re_private_data.rx_tasklets.func=(void (*)(unsigned long))re8670_rx;
	re_private_data.rx_tasklets.data=(unsigned long)&re_private_data;

#ifdef KERNEL_SOCKET
	memset(&re_private_data.tx_tasklets, 0, sizeof(struct tasklet_struct));
	re_private_data.tx_tasklets.func=(void (*)(unsigned long))re8670_tx_all;
	re_private_data.tx_tasklets.data=(unsigned long)&re_private_data;	
#endif	

	eth_rx_tasklets = &(re_private_data.rx_tasklets);

	
	eth_net_dev = dev;
	
	//stop hw
	re8670_stop_hw(&re_private_data);
	re8670_reset_hw(&re_private_data);
	dev->base_addr = (unsigned long) regs;
#if 1 // AVM
	memcpy(dev->dev_addr, cpu_port_mac, ETH_ALEN);
#else
	/* read MAC address from EEPROM */
	for (i = 0; i < 3; i++)
		((u16 *) (dev->dev_addr))[i] = i;
#endif

	dev->netdev_ops = &rtl_netdevops;
	dev->watchdog_timeo = TX_TIMEOUT;
	
#ifdef CONFIG_REALTEK_HW_LSO
#ifdef HW_CHECKSUM_OFFLOAD
	dev->features |= NETIF_F_HW_CSUM;
	dev->hw_features |= NETIF_F_HW_CSUM;
#endif
#ifdef LINUX_SG_ENABLE
	dev->features |= NETIF_F_SG;
	dev->hw_features |= NETIF_F_SG;
#endif
#ifdef LINUX_LSO_ENABLE
#ifdef HW_LSO_ENABLE
	dev->features |= NETIF_F_GSO | NETIF_F_TSO;
	dev->hw_features |= NETIF_F_GSO | NETIF_F_TSO;
#else
//	dev->features |= NETIF_F_SG |  NETIF_F_GSO; //: this configuration will crash in skb_segment
	dev->features |= NETIF_F_GSO; //:test
	dev->hw_features |= NETIF_F_GSO;
#endif
	netif_set_gso_max_size(dev, 65535);
#endif
#endif
#ifdef RX_NAPI_MODE
	dev->features |= NETIF_F_GRO;
	dev->hw_features |= NETIF_F_GRO;
#endif
	
	//priv data setting
	switch(rtl8686_dev_table[0].ifflag)
	{
		case RTL8686_ELAN:
			dev->rtk_priv_flags = RTK_IFF_DOMAIN_ELAN;
			break;
		case RTL8686_WAN:
			dev->rtk_priv_flags = RTK_IFF_DOMAIN_WAN;
			break;
		case RTL8686_WLAN:
			dev->rtk_priv_flags = RTK_IFF_DOMAIN_WLAN;
			break;
		case RTL8686_SVAP:		//for slave VAP interfaces, bridge should not send query for each, just need one for slave's br0
			dev->rtk_priv_flags = RTK_IFF_DOMAIN_WLAN | RTK_IFF_DOMAIN_WAN;
			break;
		default:
			printk("Error! Should not go here!\n");
	}
	DEV2CP(dev) = &re_private_data;
	rtl8686_dev_table[0].dev_instant = dev;

	memcpy(dev->name, rtl8686_dev_table[0].ifname, strlen(rtl8686_dev_table[0].ifname));
	rtl_set_ethtool_ops(dev);
	rc = register_netdev(dev);
	if (rc){
		printk("%s %d rc = %d\n", __func__, __LINE__, rc);
		goto err_out_iomap;
	}

	printk (KERN_INFO "%s: %s at 0x%lx, "
			"%02x:%02x:%02x:%02x:%02x:%02x, "
			"IRQ %d\n",
			dev->name,
			"RTL-8686",
			dev->base_addr,
			dev->dev_addr[0], dev->dev_addr[1],
			dev->dev_addr[2], dev->dev_addr[3],
			dev->dev_addr[4], dev->dev_addr[5],
			dev->irq);
	
	//allocate and register other device
	for(j=1; j < totalDev; j++){
		dev = alloc_etherdev(sizeof(struct re_dev_private));
		if (!dev){
			printk("%s %d\n", __func__, __LINE__);
			goto err_out_iomap;
		}
		dev->base_addr = (unsigned long) regs;
		/* read MAC address from EEPROM */
		for (i = 0; i < 3; i++)
			((u16 *) (dev->dev_addr))[i] = i;

#ifdef CONFIG_REALTEK_HW_LSO
#ifdef HW_CHECKSUM_OFFLOAD
		dev->features |= NETIF_F_HW_CSUM;
		dev->hw_features |= NETIF_F_HW_CSUM;
#endif
#ifdef LINUX_SG_ENABLE
		dev->features |= NETIF_F_SG;
		dev->hw_features |= NETIF_F_SG;
#endif
#ifdef LINUX_LSO_ENABLE
#ifdef HW_LSO_ENABLE
		dev->features |= NETIF_F_GSO | NETIF_F_TSO;
		dev->hw_features |= NETIF_F_GSO | NETIF_F_TSO;
#else
		//	dev->features |= NETIF_F_SG |  NETIF_F_GSO; //: this configuration will crash in skb_segment
		dev->features |= NETIF_F_GSO; //:test
		dev->hw_features |= NETIF_F_GSO;
#endif
		netif_set_gso_max_size(dev, 65535);
#endif
#endif
#ifdef RX_NAPI_MODE
		dev->features |= NETIF_F_GRO;
		dev->hw_features |= NETIF_F_GRO;
#endif

#if defined(CONFIG_DUALBAND_CONCURRENT) && defined(CONFIG_VIRTUAL_WLAN_DRIVER)
		if(!memcmp(rtl8686_dev_table[j].ifname,"wlan1", 5)){
			dev->netdev_ops = &rtl_wlan1_netdevops;
		}
		else
			dev->netdev_ops = &rtl_netdevops;
#else
		dev->netdev_ops = &rtl_netdevops;
#endif
		dev->watchdog_timeo = TX_TIMEOUT;
		dev->irq = BSP_GMAC_IRQ;	// internal phy
		// priv data setting
		switch(rtl8686_dev_table[j].ifflag)
		{
			case RTL8686_ELAN:
				dev->rtk_priv_flags = RTK_IFF_DOMAIN_ELAN;
				break;
			case RTL8686_WAN:
				dev->rtk_priv_flags = RTK_IFF_DOMAIN_WAN;
				break;
			case RTL8686_WLAN:
				dev->rtk_priv_flags = RTK_IFF_DOMAIN_WLAN;
				break;
			case RTL8686_SVAP:		//for slave VAP interfaces, bridge should not send query for each, just need one for slave's br0
				dev->rtk_priv_flags = RTK_IFF_DOMAIN_WLAN | RTK_IFF_DOMAIN_WAN;
				break;
			default:
				printk("Error! Should not go here!\n");
		}
#ifdef CONFIG_RG_SIMPLE_PROTOCOL_STACK 
		if(rtl8686_dev_table[j].ifflag == RTL8686_WAN)	
			re_private_data.multiWanDev[wanCount++]=dev;
#endif
		DEV2CP(dev) = &re_private_data;
		rtl8686_dev_table[j].dev_instant = dev;
		memcpy(dev->name, rtl8686_dev_table[j].ifname, strlen(rtl8686_dev_table[j].ifname));
		
		rtl_set_ethtool_ops(dev);
		rc = register_netdev(dev);
		if (rc){
			printk("%s %d rc = %d\n", __func__, __LINE__, rc);
			goto err_out_iomap;
		}
		
		printk (KERN_INFO "%s: %s at 0x%lx, "
				"%02x:%02x:%02x:%02x:%02x:%02x, "
				"IRQ %d\n",
				dev->name,
				"RTL-8686",
				dev->base_addr,
				dev->dev_addr[0], dev->dev_addr[1],
				dev->dev_addr[2], dev->dev_addr[3],
				dev->dev_addr[4], dev->dev_addr[5],
				dev->irq);
#if defined(CONFIG_GPON_FEATURE) || defined(CONFIG_EPON_FEATURE)
		if(!strncmp(dev->name, "nas", 3) && dev->rtk_priv_flags == RTK_IFF_DOMAIN_WAN)
		{
			netif_carrier_off(dev);
			printk(">>>> Set %s carrier off !!! \n",dev->name);
		}
#endif
	}

	printk("RTL8686 GMAC Probing..\n");	//shlee 2.6
	
#ifdef CONFIG_DUALBAND_CONCURRENT
	str2mac(CONFIG_DEFAULT_SLAVE_IPC_MAC_ADDRESS, src_mac);
#endif

#if 0//def CONFIG_APOLLO_ROMEDRIVER
	{
		rtk_rg_fwdEngine_initParams_t param;
		memset(&param,0,sizeof(rtk_rg_fwdEngine_initParams_t));
		param.lan_dev = rtl8686_dev_table[0].dev_instant;
		param.wan_dev = rtl8686_dev_table[6].dev_instant;
		rtk_rg_fwdEngineInit(&param);
	}
#endif

	//sw stuff
#if defined(CONFIG_RTL865X_ETH_PRIV_SKB) || defined(CONFIG_RTL865X_ETH_PRIV_SKB_ADV)
	init_priv_eth_skb_buf();
	init_priv_eth_skb_buf_rg();
#endif
	rtl8686_proc_debug_init();
#ifdef RX_NAPI_MODE
	re_private_data.napi.dev = eth_net_dev;
	netif_napi_add(dev, &re_private_data.napi, re8670_poll, re_private_data.napi_budget);
#endif
	port_relate_setting();
#ifdef CONFIG_RTL8686_SWITCH
	//init this for gpon driver
    drv_nic_rxhook_init();
#endif
	rc = re8670_alloc_rings(&re_private_data);
	if (rc)
		return rc;
	
	re8670_set_tx_jumbo(re_private_data.tx_jumbo_frame_enabled);

	//nicRootDev=rtl8686_dev_table[0].dev_instant;
	//nicRootDevCp=DEV2CP(nicRootDev);
#ifdef CONFIG_RTL8686_SWITCH 
	// handle port 0 (eth0.2)
	memcpy(&LCDev_mapping[rtl8686_dev_table[1].phyPort].ifname,dev->name , strlen(dev->name));
	LCDev_mapping[rtl8686_dev_table[1].phyPort].phy_dev = dev;
	// handle port 1 (eth0.3)
	memcpy(&LCDev_mapping[rtl8686_dev_table[2].phyPort].ifname,dev->name , strlen(dev->name));
	LCDev_mapping[rtl8686_dev_table[2].phyPort].phy_dev = dev;
	// handle port 2 (nas0, pon port)
	memcpy(&LCDev_mapping[rtl8686_dev_table[3].phyPort].ifname,dev->name , strlen(dev->name));
	LCDev_mapping[rtl8686_dev_table[3].phyPort].phy_dev = dev;
	
	if(intr_bcaster_notifier_cb_register(&GMAClinkChangeNotifier) != 0)
	{
		printk("Interrupt Broadcaster for Link Change Error !! \n");
	}
	if(intr_bcaster_notifier_cb_register(&GMAConuStateChangeNotifier) != 0)
	{
		printk("Interrupt Broadcaster for onu state Change Error !! \n");
	}
#endif

#ifdef CONFIG_RTL_MULTI_LAN_DEV
	// Setup default port mapping
	change_dev_port_mapping(LAN_PORT1,"eth0.2");
	change_dev_port_mapping(LAN_PORT2,"eth0.3");

#endif
	change_dev_port_mapping(APOLLO_PON_PORT,"nas0");

	re_private_data.stag_pid = RTL_R16(VLAN_REG);

#ifdef CONFIG_REALTEK_HW_LSO
	re8670_init_mtu();
#endif

	return 0;

err_out_iomap:
	printk("%s %d: here is a error when probe!!!!!!!!!!0rzzzzzzzzzzzzzzzz\n", __func__, __LINE__);
	return -1 ;
}

void __exit re8670_exit (void)
{
	struct re_private *cp = &re_private_data;
	unsigned int totalDev = ((sizeof(rtl8686_dev_table))/(sizeof(struct rtl8686_dev_table_entry)));
    extern int drv_nic_rxhook_exit(void);
	unsigned i;
	
	//desc and hw setting
	if(cp->dev_num){
		re8670_close(eth_net_dev);
		re8670_free_rings(cp);
	}
	//proc
	proc_remove(rtl8686_proc_dir);
	//dev
	for(i=0; i < totalDev; i++){
		if(rtl8686_dev_table[i].dev_instant){
			unregister_netdev(rtl8686_dev_table[i].dev_instant);
			free_netdev(rtl8686_dev_table[i].dev_instant);
		}
	}
#ifdef CONFIG_RTL8686_SWITCH
	//for gpon driver
    drv_nic_rxhook_exit();
#endif
}
module_init(re8670_probe);
module_exit(re8670_exit);

//need this?
int bitmap_virt2phy(int mbr)
{
#ifdef CONFIG_EXT_SWITCH
	int k, mask, phymap, phyid;
	
	phymap = mbr&0xffffffc0;
	
	for (k=0; k<=SW_PORT_NUM; k++) {
		mask = mbr & (1<<k);
		if (mask) {
			phyid = virt2phy[k];
			if (phyid >= 6)
				phyid = 5;
			phymap |= (1 << phyid);
		}
	}
	return phymap;
// Mason Yu. combine_1p_4p_PortMapping
#else
	return mbr;
#endif
}
EXPORT_SYMBOL(bitmap_virt2phy);

#ifdef CONFIG_WIRELESS_LAN_MODULE
int (*wirelessnet_hook)(void) = NULL;
EXPORT_SYMBOL(wirelessnet_hook);
#endif

#ifdef SMBSHORTCUT
static int smbsc_read_proc(struct seq_file *seq, void *v)
{
	seq_printf(seq, "SMB serverip = %d.%d.%d.%d\n", 
		(smbserverip & 0xff000000) >> 24, 
		(smbserverip & 0x00ff0000) >> 16, 
		(smbserverip & 0x0000ff00) >> 8, 
		(smbserverip & 0xff));
	if ( smbscflag )
		seq_printf(seq, "SMB shortcut enable\n");
	else
		seq_printf(seq, "SMB shortcut disable\n");
	return 0;
}

static int proc_smbsc_open(struct inode *inode, struct file *file)
{
	return single_open(file, smbsc_read_proc, inode->i_private);
}

//# echo "sip 192.168.1.2" > /proc/smbshortcut
//# echo "set 1" > /proc/smbshortcut
int smbsc_write_proc(struct file *file, const char __user *buffer, size_t count, loff_t *ppos)
{
	char tmpbuf[512]={0};
	u32 sip=0;
	unsigned char flag = 0;

	if (buffer && !copy_from_user(tmpbuf, buffer, count))
	{
		char *strptr,*split_str;

		tmpbuf[count] = '\0';
		strptr=tmpbuf;
		split_str=strsep(&strptr," ");
		/*parse command*/

		//printk("split_str [%s]\n", split_str);
		while(1)
		{
			//split_str=strsep(&strptr," ");
			//printk("split_str [%s]\n", split_str);
			if(strcasecmp(split_str, "sip") == 0)
			{
				char *ip_token,*split_ip_token,j;
				split_str=strsep(&strptr," ");
				ip_token=split_str;
				//printk("%s-%d sip=%s\n",__func__,__LINE__,ip_token);
				for(j=0;j<4;j++)
				{
					split_ip_token=strsep(&ip_token,".");
					//printk("ip_token [%s], split_ip_token [%s]\n", ip_token, split_ip_token);
					sip|=(simple_strtol(split_ip_token, NULL, 0)<<((3-j)<<3));
					if(ip_token==NULL) {
						smbSetServerIP(sip);
						break;
					}
				}
			}else if(strcasecmp(split_str, "set") == 0)
			{
				split_str=strsep(&strptr," ");
				flag=simple_strtol(split_str, NULL, 0);
				smbSetflag(flag);
				//printk("%s-%d sport=%d\n",__func__,__LINE__,sport);
			}else
				split_str=strsep(&strptr," ");
			if (strptr==NULL) break;
		}
		//printk("sip 0x%x, flag 0x%x\n", sip, flag);

	}
	
	return count;
}

static const struct proc_ops smbsc_fops = {
	.proc_open           = proc_smbsc_open,
	.proc_read           = seq_read,
	.proc_write          = smbsc_write_proc,
	.proc_lseek         = seq_lseek,
	.proc_release        = single_release,
};

int __init SMBShortCut_proc_init(void)
{
	struct proc_dir_entry *entry=NULL;

	entry = proc_create_data("smbshortcut", 0644, NULL, &smbsc_fops,NULL);
	if (entry == NULL)
	{
		printk("create proc smbsc fail!\n");		
		remove_proc_entry("smbsc", NULL);
		return -ENOMEM;
	}

	return 0;
}

int SMBShortCut_proc_exit(void)
{

	return 0;
}
module_init(SMBShortCut_proc_init);
#endif
