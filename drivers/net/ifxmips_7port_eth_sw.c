/******************************************************************************
**
** FILE NAME    : ifxmips_7port_eth_sw.c
** PROJECT      : IFX UEIP
** MODULES      : IFX ethenret device driver
** DATE         : 30 July  2009
** AUTHOR       : Reddy Mallikarjuna
** DESCRIPTION  : IFX Cross-Platform ethernet device driver
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date                $Author                 $Comment
** 30 July 2009         Reddy Mallikarjuna      Initial UEIP release
*******************************************************************************/
/*!
  \file ifxmips_7port_eth_sw.c
  \ingroup IFX_ETH_DRV
  \brief ETH driver source file for VRx.
*/

#include <linux/module.h>
#include <linux/kernel.h> /* printk() */
#include <linux/moduleparam.h>
#include <linux/types.h>  /* size_t */
#include <linux/netdevice.h>   /* struct device, and other headers */
#include <linux/ethtool.h>
#include <linux/proc_fs.h>
#include <linux/mii.h>
#include <linux/if_ether.h>
#include <linux/etherdevice.h> /* eth_type_trans */
#include <linux/if_vlan.h>
#include <asm/delay.h>
#include <linux/init.h>
#include <asm/uaccess.h>
#include <asm/io.h>
#include <asm/irq.h>
#include <asm/prom.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include <ifx_pmu.h>
#include <ifx_dma_core.h>

#include "ifxmips_eth.h"
#if defined(CONFIG_VR9)
#include "ifxmips_7port_sw_reg.h"
#include "ifxmips_7port_eth_sw.h"
#endif /*CONFIG_VR9*/
#include <switch_api/ifx_ethsw_pce.h>
#include <switch_api/ifx_ethsw_flow_ll.h>

#define __unused__ __attribute__ ((unused))

#define IFX_DRV_MODULE_NAME             "ifxmips_7port_eth_sw"
#define IFX_DRV_MODULE_VERSION          "1.0.4"
static char version[] __devinitdata =
        IFX_DRV_MODULE_NAME ".c:v" IFX_DRV_MODULE_VERSION " \n";

/* length of time before we decide the hardware is borked,
 * and dev->tx_timeout() should be called to fix the problem
 */
#define IFX_TX_TIMEOUT                  (10 * HZ)

#define DMA_TX_BURST_LEN                DMA_BURSTL_4DW
#define DMA_RX_BURST_LEN                DMA_BURSTL_4DW
#define ETH_PKT_BUF_SIZE                1568

struct dma_device_info *g_dma_device=NULL;
static struct net_device *ifx_eth_dev[NUM_ETH_INF ];
/** PMAC header structure */
static int g_dma_pmac;
/* /proc file to debug */
#define SNMP_COUNTERS_DEBUG
//#undef SNMP_COUNTERS_DEBUG
struct proc_dir_entry* g_ifx_eth_proc_dir;
/** Start the  network device interface queue */
static int ifx_eth_open(struct net_device *dev);
/** Stop the  network device interface queue */
static int ifx_eth_close(struct net_device *dev);
/** Transmit packet from Tx Queue to MAC */
static int ifx_start_xmit (struct sk_buff *skb, struct net_device *dev)  __attribute__ ((hot));
static void ifx_eth_rx(struct net_device *dev, int len,struct sk_buff* skb)  __attribute__ ((hot));
static void switch_hw_receive(struct dma_device_info* dma_dev) __attribute__ ((hot));
/** Hardware specific IOCTL's  */
static int ifx_eth_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd);
/** Get the network device statistics */
static struct net_device_stats *ifx_get_stats (struct net_device *dev);
/** change MTU values */
static int ifx_change_mtu (struct net_device *dev, int new_mtu);
/**  Set mac address*/
static int ifx_set_mac_address(struct net_device *dev, void *p);
/** Transmit timeout*/
static void ifx_tx_timeout (struct net_device *dev);
/* select the tx dma channel */
static int ifx_select_tx_chan (struct sk_buff *skb, struct net_device *dev);
/*open dma rx channel*/
static void enable_dma_channel(void);
/*close the dma rx channel*/
static void disable_dma_channel(void);
/** Init of the network device */
static int switch_init(struct net_device *dev);
/* Get the ether addr from u-boot */
static unsigned char my_ethaddr[MAX_ADDR_LEN];

volatile unsigned int phy_is_power_down[NUM_ETH_INF];
void ifx_avm_7port_power_ctrl(unsigned char phy_addr, unsigned char power_on);
static void set_mdio_polling(int on);

static inline void ifxmips_mdelay( int delay){
  int i;
  for ( i=delay; i > 0; i--)
    udelay(1000);
}

static cpu_ingress_pkt_header_t default_hdr = {
    .resv_7_3      = 0,    
    .SPID          = 2,
    .CRCGEN_DIS    = 0,
    .resv_14_11    = 0,
    .DPID          = 0,
    .Port_Map_EN   = 0,
    .Port_Map_Sel  = 0,
    .LRN_DIS       = 0,
    .CLASS_EN      = 0,
    .Ig_Tr_CLASS   = 0,
    .resv_31       = 0,
    .Dest_Port_Map = 0,
    .DPID_EN       = 0,
};



/*--- #define DUMP_PACKET ---*/

#ifdef DUMP_PACKET
/*
* \brief	dump skb data
* \param[in] len length of the data buffer
* \param[in] pData Pointer to data to dump
*
* \return void No Value
*/
static inline void dump_skb(u32 len, char *pData){
	int i;
	for(i=0;i<len;i++){
		printk("%2.2x ",(u8)(pData[i]));
		if (i % 16 == 15)
			printk("\n");
	}
	printk("\n");
}
#endif
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void insert_vlan_tag(void *new_start, unsigned short vlanId){
    unsigned short *ps = (unsigned short*)new_start;
    if ((unsigned int)new_start & 0x2){
        unsigned int *pi = (unsigned int *)((unsigned short*)new_start + 1);
        ps[0] = ps[2];
        pi[0] = pi[1];
        pi[1] = pi[2];
        ps[5] = ps[7];
    } else {
        unsigned int *pi = (unsigned int *)new_start;
        pi[0] = pi[1];
        pi[1] = pi[2];
        pi[2] = pi[3];
    }
    ps[6] = 0x8100;
    ps[7] = vlanId;
    return;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned short remove_vlan_tag(void *src){
    unsigned short *ps = (unsigned short*)src;
    unsigned short vlanid = ps[7];
    if ((unsigned int)src & 0x2){
        unsigned int *pi = (unsigned int *)((unsigned short*)src + 1);

        ps[7] = ps[5];
        pi[2] = pi[1];
        pi[1] = pi[0];
        ps[2] = ps[0];

    } else {
        unsigned int *pi = (unsigned int *)src;

        pi[3] = pi[2];
        pi[2] = pi[1];
        pi[1] = pi[0];
            
    }
    return vlanid;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void check_phy_irq_pending(struct work_struct *work) ;
DECLARE_DELAYED_WORK(phy_irq_work_struct, check_phy_irq_pending);
struct workqueue_struct *phy_irq_workqueue;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_mdio_addr_from_phy_nr(unsigned int phy_nr) {
    unsigned int mdio_addr = (unsigned int)-1;
    switch(phy_nr) {
        case 0: mdio_addr = 0x00; break;
        case 1: mdio_addr = 0x01; break;
        case 2: mdio_addr = 0x11; break;
        case 3: mdio_addr = 0x13; break;
        default: 
           printk(KERN_ERR "[%s] illegal input value 0x%x\n", __FUNCTION__, phy_nr);
    }
    /*--- printk(KERN_ERR "phy_nr(%x) ==> mdio_addr(0x%x) called by %pF\n", phy_nr, mdio_addr, __builtin_return_address(0)); ---*/
    return mdio_addr;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_phy_nr_from_mdio_addr(unsigned int mdio_addr) {
    unsigned int phy_nr = (unsigned int)-1;
    switch(mdio_addr) {
        case 0x00: phy_nr = 0; break;
        case 0x01: phy_nr = 1; break;
        case 0x11: phy_nr = 2; break;
        case 0x13: phy_nr = 3; break;
        default: 
           printk(KERN_ERR "[%s] illegal input value 0x%x\n", __FUNCTION__, mdio_addr);
    }
    /*--- printk(KERN_ERR "mdio_addr(%x) ==> phy_nr(0x%x) called by %pF\n", mdio_addr, phy_nr, __builtin_return_address(0)); ---*/
    return phy_nr;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_mii_nr_from_mdio_addr(unsigned int mdio_addr) {
    unsigned int mii_nr = (unsigned int)-1;
    switch(mdio_addr) {
        case 0x00: mii_nr = 0; break;
        case 0x01: mii_nr = 1; break;
        case 0x11: mii_nr = 2; break;
        case 0x13: mii_nr = 4; break;
        default: 
           printk(KERN_ERR "[%s] illegal input value 0x%x\n", __FUNCTION__, mdio_addr);
    }
    /*--- printk(KERN_ERR "mdio_addr(%x) ==> mii_nr(0x%x) called by %pF\n", mdio_addr, mii_nr, __builtin_return_address(0)); ---*/
    return mii_nr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_phy_nr_from_mii_nr(unsigned int mii_nr) {
    unsigned int phy_nr = (unsigned int)-1;
    switch(mii_nr) {
        case 0x00: phy_nr = 0; break;
        case 0x01: phy_nr = 1; break;
        case 0x02: phy_nr = 2; break;
        case 0x04: phy_nr = 3; break;
        default: 
           printk(KERN_ERR "[%s] illegal input value 0x%x\n", __FUNCTION__, mii_nr);
    }
    /*--- printk(KERN_ERR "mii_nr(%x) ==> phy_nr(0x%x) called by %pF\n", mii_nr, phy_nr, __builtin_return_address(0)); ---*/
    return phy_nr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_mii_nr_from_phy_nr(unsigned int phy_nr) {
    unsigned int mii_nr = (unsigned int)-1;
    switch(phy_nr) {
        case 0x00: mii_nr = 0; break;
        case 0x01: mii_nr = 1; break;
        case 0x02: mii_nr = 2; break;
        case 0x03: mii_nr = 4; break;
        default: 
           printk(KERN_ERR "[%s] illegal input value 0x%x\n", __FUNCTION__, phy_nr);
    }
    /*--- printk(KERN_ERR "phy_nr(%x) ==> mii_nr(0x%x) called by %pF\n", phy_nr, mii_nr, __builtin_return_address(0)); ---*/
    return mii_nr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_phy_nr_from_network_index(unsigned int net_dev_number) {
    unsigned int phy_nr = net_dev_number;
    /*--- printk(KERN_ERR "net_dev_nr(%x) ==> phy_nr(0x%x) called by %pF\n", net_dev_number, phy_nr, __builtin_return_address(0)); ---*/
    return phy_nr;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned int get_network_dev_num_from_phy_nr(unsigned int phy_nr) {
    unsigned int net_dev_number = phy_nr;
    /*--- printk(KERN_ERR "phy_nr(%x) ==> net_dev_number(0x%x) called by %pF\n", phy_nr, net_dev_number, __builtin_return_address(0)); ---*/
    return net_dev_number;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void vr9_write_mdio_sched(unsigned int phyAddr, unsigned int regAddr,unsigned int data ) {
    unsigned int reg;
    do {
		schedule();
        reg = SW_READ_REG32(MDIO_CTRL_REG);
    } while (reg & MDIO_CTRL_MBUSY);

    reg = MDIO_READ_WDATA(data);
    SW_WRITE_REG32( reg, MDIO_WRITE_REG);
    reg = (MDIO_CTRL_OP_WR | MDIO_CTRL_PHYAD_SET(phyAddr) | MDIO_CTRL_REGAD(regAddr));
    reg |= MDIO_CTRL_MBUSY;
    SW_WRITE_REG32( reg, MDIO_CTRL_REG);

    do {
		schedule();
        reg = SW_READ_REG32(MDIO_CTRL_REG);
    } while (reg & MDIO_CTRL_MBUSY);
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short vr9_read_mdio_sched(unsigned int phyAddr, unsigned int regAddr ) {
    unsigned int reg;
    do {
		schedule();
        reg = SW_READ_REG32(MDIO_CTRL_REG);
    } while (reg & MDIO_CTRL_MBUSY);

    reg = (MDIO_CTRL_OP_RD | MDIO_CTRL_PHYAD_SET(phyAddr) | MDIO_CTRL_REGAD(regAddr));
    reg |= MDIO_CTRL_MBUSY;

    SW_WRITE_REG32( reg, MDIO_CTRL_REG);
    do {
		schedule();
        reg = SW_READ_REG32(MDIO_CTRL_REG);
    } while (reg & MDIO_CTRL_MBUSY);

    reg = SW_READ_REG32(MDIO_READ_REG);
    return (MDIO_READ_RDATA(reg));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _phy_link_status {
    unsigned int link_status;
    unsigned int flow_control;
    unsigned int speed;
    unsigned int duplex;  /*--- 1 full duplex ---*/
} phy_link_status[NUM_ETH_INF];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
unsigned int avm_7port_check_link(unsigned char phy_number) {
    return phy_link_status[phy_number].link_status;
}

unsigned int avm_7port_check_speed(unsigned char phy_number) {
    return phy_link_status[phy_number].speed;
}

unsigned int avm_7port_check_duplex(unsigned char phy_number) {
    return phy_link_status[phy_number].duplex;
}
#endif 

/*------------------------------------------------------------------------------------------*\
 * Link Status abfragen
\*------------------------------------------------------------------------------------------*/
unsigned int ifx_eth_dev_check_link_status(int phy_nr) {
    unsigned int phy_mdio_addr = get_mdio_addr_from_phy_nr(phy_nr);
    unsigned int net_dev_number = get_network_dev_num_from_phy_nr(phy_nr);
    if(ifx_eth_dev[net_dev_number]) {
        struct net_device *dev = ifx_eth_dev[net_dev_number];
        unsigned int phy_status = vr9_read_mdio_sched(phy_mdio_addr, 0x01);
        if((phy_status >> 2 ) & 0x1) {
            phy_link_status[phy_nr].link_status = 1;
            if(!netif_dormant(dev)) {
                printk(KERN_ERR "[%s] dormant on (%s)\n", __FUNCTION__, dev->name);
                netif_dormant_on(dev);
                return 1;
            }
            if(!netif_carrier_ok(dev)) {
                printk(KERN_ERR "[%s] carrier on (%s)\n", __FUNCTION__, dev->name);
                printk(KERN_ERR "[%s] dormant off (%s)\n", __FUNCTION__, dev->name);
                netif_dormant_off(dev);
                netif_carrier_on(dev);
                netif_wake_queue(dev);
                return 2;
            }
        } else {
            phy_link_status[phy_nr].link_status = 0;
            if(netif_carrier_ok(dev)) {
                printk(KERN_ERR "[%s] carrier off (%s)\n", __FUNCTION__, dev->name);
                printk(KERN_ERR "[%s] dormant off (%s)\n", __FUNCTION__, dev->name);
                netif_dormant_off(dev);
                netif_stop_queue(dev);
                netif_carrier_off(dev);
            }
            return 0;
        }
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int gphy_11g_update_link_status(unsigned int phy_nr, unsigned int phy_mdio_addr) {
    unsigned int link_flow_control;
    unsigned int link_duplex;
    unsigned int link_speed;
    unsigned int mmi_rate = MII_CFG_MIIRATE_AUTO;
    volatile unsigned int *MDIO_STAT __attribute__((unused)) = (volatile unsigned int *)(0xBE108000 + 4 * (0xC40 + 0x16));
    volatile unsigned int *MII_CFG __attribute__((unused)) = (volatile unsigned int *)(0xBE108000 + 4 * (0xC40 + 0x36));
    struct _mac_config {
        volatile unsigned int PSTAT;
        volatile unsigned int PISR;
        volatile unsigned int PIER;
        volatile unsigned int CTRL[6];
        volatile unsigned int BUFST;
        volatile unsigned int TESTEN;
    } *mac_config __attribute__((unused)) = (struct _mac_config *)(0xBE108000 + 4 * 0x900);


    unsigned int speedReg = vr9_read_mdio_sched(phy_mdio_addr, 0x18);

    link_flow_control = ((speedReg >> 4 ) & 0x3);

    if ( (speedReg & 0x08) ) { 
        printk(KERN_ERR "[%s] MII - full duplex\n", __FUNCTION__);
        phy_link_status[phy_nr].duplex = 1;
        link_duplex = 1;
    } else {
        printk(KERN_ERR "[%s] MII - half duplex \n", __FUNCTION__);
        phy_link_status[phy_nr].duplex = 0;
        link_duplex = 0;
    }

    switch ( (speedReg  & 0x03) ) {
        case 0:
            printk(KERN_ERR "[%s] 10BASE-T \n", __FUNCTION__);
            link_speed = 10;
            phy_link_status[phy_nr].speed = 10;
            mmi_rate = MII_CFG_MIIRATE_2_5MHZ;
            break;
        case 1:
            printk(KERN_ERR "[%s] 100BASE-T \n", __FUNCTION__);
            phy_link_status[phy_nr].speed = 100;
            link_speed = 100;
            mmi_rate = MII_CFG_MIIRATE_25MHZ;
            break;
        case 2:
            printk(KERN_ERR "[%s] 1000BASE-T \n", __FUNCTION__);
            phy_link_status[phy_nr].speed = 1000;
            link_speed = 1000;
            mmi_rate = MII_CFG_MIIRATE_125MHZ;
            break;
        default:
            phy_link_status[phy_nr].speed = 0;
            printk(KERN_ERR "[%s] unknown speed \n", __FUNCTION__);
            break;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int gphy_11g_irq_pending(unsigned int mdio_addr) {
    unsigned int status, mask;
    status = vr9_read_mdio_sched(mdio_addr, 0x1A);
    mask = vr9_read_mdio_sched(mdio_addr, 0x19);
    if ( (status & mask ) )  {
        printk("[%s] phy_addr%#x, status=%#x mask=%#x\n", __FUNCTION__, mdio_addr, status, mask);
        printk("[%s] " "%s" "%s" "%s" "%s" "%s" "%s" "%s" "%s" "%s" "%s" "%s" "%s", __FUNCTION__, 
                (1 << 0)  & (status & mask) ? " Link state change\n" : "",
                (1 << 1)  & (status & mask) ? " Link speed change\n" : "",
                (1 << 2)  & (status & mask) ? " Duplex Mode change\n" : "",
                (1 << 3)  & (status & mask) ? " MDIX Change\n" : "",
                (1 << 4)  & (status & mask) ? " MDI Polarity Change\n" : "",
                (1 << 5)  & (status & mask) ? " Link Speed Auto Down Shift Detect Mask\n" : "",
                (1 << 10) & (status & mask) ? " Auto Negotiation Complete Mask\n" : "",
                (1 << 11) & (status & mask) ? " Auto Negotioation Error Mask\n" : "",
                (1 << 12) & (status & mask) ? " Next Page Transmitter Mask\n" : "",
                (1 << 13) & (status & mask) ? " Next Page Received Mask\n" : "",
                (1 << 14) & (status & mask) ? " Master-Slave Resoltion Error Mask\n" : "",
                (1 << 15) & (status & mask) ? " Wake On Lan Event Mask\n" : "\n");
        return 1;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void check_phy_irq_pending(struct work_struct *work __unused__) {
	int phy_nr;
	/*--- u16 status, mask; ---*/
	/*--- printk("[%s]\n", __FUNCTION__); ---*/
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
	for ( phy_nr = 0; phy_nr < NUM_ETH_INF ; phy_nr++ ) {
        unsigned int phy_mdio_addr;
		int irq_pending;
        static int irq_emulate_pending = 0;
        if(phy_is_power_down[phy_nr]) {
            continue;
        }
        phy_mdio_addr = get_mdio_addr_from_phy_nr(phy_nr);

		irq_pending = gphy_11g_irq_pending(phy_mdio_addr);
		irq_pending |= irq_emulate_pending & (1 << phy_nr);
		if ( irq_pending ){
            unsigned int ret;
			/*--- volatile unsigned int * mac_control_register = (volatile unsigned int*)(0xbe108000 + 4 * (0x900 + (12 * phy_nr) + 3)); ---*/
            irq_emulate_pending &= ~(1 << phy_nr);
            ret = ifx_eth_dev_check_link_status(phy_nr);
            if(ret == 1) {
		        irq_emulate_pending |= (1 << phy_nr);
            }
            if(ret == 2) {
                gphy_11g_update_link_status(phy_nr, phy_mdio_addr);
            }
		}
	}
    queue_delayed_work(phy_irq_workqueue, &phy_irq_work_struct, CONFIG_HZ / 10 );
	return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_virt_phy_irq_workqueue(void) {
    phy_irq_workqueue = create_singlethread_workqueue("VirtualPhyIrqQueue");
    if(phy_irq_workqueue == NULL) {
        printk(KERN_ERR "[%s] Creating workqueue failed!\n", __FUNCTION__);
        return;
    }
    queue_delayed_work(phy_irq_workqueue, &phy_irq_work_struct, CONFIG_HZ / 10 );
}

/*------------------------------------------------------------------------------------------*\
 * Get the driver information, used by ethtool_ops
\*------------------------------------------------------------------------------------------*/
static void ifx_get_drvinfo (struct net_device *dev, struct ethtool_drvinfo *info)
{
    /* driver driver short name (Max 32 characters) */
    strcpy (info->driver, IFX_DRV_MODULE_NAME);
    /* driver version (Max 32 characters) */
    strcpy (info->version, IFX_DRV_MODULE_VERSION);
}

/*------------------------------------------------------------------------------------------*\
 * Get the network device interfcae number
\*------------------------------------------------------------------------------------------*/
static inline int get_network_dev_num(struct net_device *dev) {
    IFX_switch_priv_t *priv = netdev_priv(dev);

    if((priv->dev_index < 0) || (priv->dev_index >= NUM_ETH_INF)) {
        printk(KERN_ERR "[%s] illegal device index %d\n", __FUNCTION__, priv->dev_index);
    }
    return priv->dev_index;
}

/*------------------------------------------------------------------------------------------*\
 * Get the network device settings
\*------------------------------------------------------------------------------------------*/
static int ifx_get_settings(struct net_device *dev, struct ethtool_cmd *cmd) {
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int  port_status;
    int dev_index = get_network_dev_num(dev);
    unsigned int phy_nr = get_phy_nr_from_network_index(dev_index);
    unsigned int mii_nr = get_mii_nr_from_phy_nr(phy_nr);
	/*--- printk("[%s] dev '%s' \n", __FUNCTION__, dev->name); ---*/
    if (dev_index == -1 ) {
        /* should not be here*/
        printk(KERN_ERR "%s[%d]: Dev index error(%d)!!!\n", __func__,__LINE__,dev_index);
        return IFX_ERROR;
    }

    cmd->supported = (SUPPORTED_Autoneg | SUPPORTED_TP);
    cmd->supported |= (SUPPORTED_100baseT_Half |    \
                    SUPPORTED_100baseT_Full |       \
                    SUPPORTED_10baseT_Half |        \
                    SUPPORTED_10baseT_Full |        \
                    /*--- SUPPORTED_1000baseT_Half |      \ ---*/
                    SUPPORTED_1000baseT_Full |      \
                    SUPPORTED_MII);

    cmd->advertising = 0;
    if (priv->flags & IFX_FLAG_ADV_10HALF) {
        cmd->advertising |= ADVERTISED_10baseT_Half;
        /*--- printk("[%s] dev '%s' Advertised: 10MBit Half\n", __FUNCTION__, dev->name); ---*/
    }
    if (priv->flags & IFX_FLAG_ADV_10FULL) {
        cmd->advertising |= ADVERTISED_10baseT_Full;
        /*--- printk("[%s] dev '%s' Advertised: 10MBit Full\n", __FUNCTION__, dev->name); ---*/
    }
    if (priv->flags & IFX_FLAG_ADV_100HALF) {
        cmd->advertising |= ADVERTISED_100baseT_Half;
        /*--- printk("[%s] dev '%s' Advertised: 100MBit Half\n", __FUNCTION__, dev->name); ---*/
    }
    if (priv->flags & IFX_FLAG_ADV_100FULL) {
        cmd->advertising |= ADVERTISED_100baseT_Full;
        /*--- printk("[%s] dev '%s' Advertised: 100MBit Full\n", __FUNCTION__, dev->name); ---*/
    }
    if (priv->flags & IFX_FLAG_ADV_1000HALF) {
        cmd->advertising |= ADVERTISED_1000baseT_Half;
        /*--- printk("[%s] dev '%s' Advertised: 1000MBit Half\n", __FUNCTION__, dev->name); ---*/
    }
    if (priv->flags & IFX_FLAG_ADV_1000FULL) {
        cmd->advertising |= ADVERTISED_1000baseT_Full;
        /*--- printk("[%s] dev '%s' Advertised: 1000MBit Full\n", __FUNCTION__, dev->name); ---*/
    }

    cmd->advertising |= ADVERTISED_Pause | ADVERTISED_Asym_Pause;
    /*--- printk("[%s] dev '%s' Advertised: Paus Asym-Pause\n", __FUNCTION__, dev->name); ---*/
    

    port_status = SW_READ_REG32(MDIO_STAT_0_REG + (mii_nr * 4));

    switch ( MDIO_STAT_SPEED(port_status)) {
        case 0:
            priv->current_speed=SPEED_10;
	        /*--- printk("[%s] dev '%s' 10 MBIT\n", __FUNCTION__, dev->name); ---*/
            break;
        case 1:
            priv->current_speed=SPEED_100;
	        /*--- printk("[%s] dev '%s' 100 MBIT\n", __FUNCTION__, dev->name); ---*/
            break;
        case 2:
            priv->current_speed=SPEED_1000;
	        /*--- printk("[%s] dev '%s' 1000 MBIT\n", __FUNCTION__, dev->name); ---*/
            break;
        default: /* should not be here */
            printk(KERN_ERR "%s[%d]: Port status error(%d)!!!\n", __func__,__LINE__,port_status);
    }
    cmd->speed = priv->current_speed;

    if ( port_status & MDIO_STAT_FDUP ) {
        priv->full_duplex = DUPLEX_FULL;
	    /*--- printk("[%s] dev '%s' DUPLEX_FULL\n", __FUNCTION__, dev->name); ---*/
    } else {
        priv->full_duplex = DUPLEX_HALF;
	    /*--- printk("[%s] dev '%s' DUPLEX_HALF\n", __FUNCTION__, dev->name); ---*/
    }
    cmd->duplex = priv->full_duplex;

    if ( port_status & MDIO_STAT_LSTAT) {
        cmd->reserved[0]    = 0x1;  /*link up bit:0*/
	    /*--- printk("[%s] dev '%s' LINK UP\n", __FUNCTION__, dev->name); ---*/
    } else {
        cmd->reserved[0]    = 0x0;  /*link down */
	    /*--- printk("[%s] dev '%s' LINK DOWN\n", __FUNCTION__, dev->name); ---*/
    }

    if (port_status & MDIO_STAT_RXPAUEN ) {
        cmd->reserved[0]    |= 0x2; /*flow control enable Bit1:1*/
	    /*--- printk("[%s] dev '%s' RX PAUSE enable\n", __FUNCTION__, dev->name); ---*/
    } else {
        cmd->reserved[0]    |= 0x0; /*flow control disable*/
	    /*--- printk("[%s] dev '%s' RX PAUSE disable\n", __FUNCTION__, dev->name); ---*/
    }
    /* TODO*/
    cmd->phy_address = get_mdio_addr_from_phy_nr(phy_nr);

    cmd->port = PORT_MII;
    cmd->transceiver = (priv->flags & IFX_FLAG_INTERNAL_PHY) ? XCVR_INTERNAL : XCVR_EXTERNAL;
    /*--- printk("[%s] dev '%s' transceiver %s\n", __FUNCTION__, dev->name, cmd->transceiver == XCVR_INTERNAL ? "internal" : "external"); ---*/
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * Set the network device settings
\*------------------------------------------------------------------------------------------*/
static int ifx_set_settings(struct net_device *dev, struct ethtool_cmd *cmd) {
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int  phy_reg;
	/*--- printk("[%s] dev '%s' \n", __FUNCTION__, dev->name); ---*/
    int dev_index = get_network_dev_num(dev);
    unsigned int phy_nr = get_phy_nr_from_network_index(dev_index);
    unsigned int mii_nr = get_mii_nr_from_phy_nr(phy_nr);
    if (dev_index == -1 ) {
        /* should not be here*/
        /*--- printk(KERN_ERR "%s[%d]: Dev index error(%d)!!!\n", __func__,__LINE__,dev_index); ---*/
        return IFX_ERROR;
    }
    if (cmd->autoneg == AUTONEG_ENABLE) {
        /*TODO*/
        return 0;
    } else if ((cmd->speed != SPEED_100 && cmd->speed != SPEED_10 && cmd->speed != SPEED_1000) \
            ||(cmd->duplex != DUPLEX_HALF && cmd->duplex != DUPLEX_FULL)) {
            return -EINVAL;
    }

    spin_lock_irq(&priv->lock);
    if (cmd->autoneg != AUTONEG_ENABLE) {
        phy_reg = SW_READ_REG32(PHY_ADDR_0 - (mii_nr * 4));
        phy_reg &= ~(PHY_ADDR_LINKST_MASK | PHY_ADDR_SPEED_MASK | PHY_ADDR_FDUP_MASK);
        priv->flags |= IFX_FLAG_FORCE_LINK;
        priv->flags &= ~(IFX_FLAG_100_BASE_T |IFX_FLAG_1000_BASE_T | IFX_FLAG_FULL_DUPLEX);
        if (cmd->speed == SPEED_100) {
            priv->flags |= IFX_FLAG_100_BASE_T;
            phy_reg |= PHY_ADDR_SPEED_100;
        } else if(cmd->speed == SPEED_1000) {
            priv->flags |= IFX_FLAG_1000_BASE_T;
            phy_reg |= PHY_ADDR_SPEED_1000;
        }
        if (cmd->duplex == DUPLEX_FULL) {
            priv->flags |= IFX_FLAG_FULL_DUPLEX;
            phy_reg |= PHY_ADDR_FDUP_EN;
        }
        SW_WRITE_REG32(phy_reg, (PHY_ADDR_0 - (mii_nr * 4)) );
    }
    spin_unlock_irq(&priv->lock);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_gpio(void){
	/*--- printk("[%s]\n", __FUNCTION__); ---*/
	/*--- ifx_gpio_register( IFX_GPIO_MODULE_EXTPHY_INT ); ---*//* Wurde falsch verkabelt -> muss jetzt gepollt werden */
	ifx_gpio_register( IFX_GPIO_MODULE_EXTPHY_MDIO );
}

/*------------------------------------------------------------------------------------------*\
 * Reset the Phy
\*------------------------------------------------------------------------------------------*/

#define EXT_GPHY_0_GPIO 44
#define EXT_GPHY_1_GPIO 37
void reset_external_phys(unsigned int phy, unsigned int reset){
    unsigned int gpio = (phy == 0 ? EXT_GPHY_0_GPIO : EXT_GPHY_1_GPIO);
    static unsigned int init_done = 0;
    if(init_done == 0) {
	    ifx_gpio_register(IFX_GPIO_MODULE_EXTPHY_RESET); 
        init_done = 1;
    }
	if (reset) {	
		printk("[%s] put external PHY %d to reset\n", __FUNCTION__, phy);
		ifx_gpio_output_clear( gpio, IFX_GPIO_MODULE_EXTPHY_RESET);
	} else {
		printk("[%s] start external PHY %d \n", __FUNCTION__, phy);
		ifx_gpio_output_set ( gpio ,IFX_GPIO_MODULE_EXTPHY_RESET);
	}
}

void reset_phys(unsigned int phy) {
    switch(phy) {
        case 0:
        case 1:
            reset_external_phys(phy, 1);
            udelay(0x100);
            reset_external_phys(phy, 0);
            break;
    }
}

/*------------------------------------------------------------------------------------------*\
 * Reset the device
\*------------------------------------------------------------------------------------------*/
static int ifx_nway_reset(struct net_device *dev)
{
     /*TODO*/
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * Structure of the ether tool operation
\*------------------------------------------------------------------------------------------*/
static const struct ethtool_ops ifx_ethtool_ops = {
        .get_drvinfo            = ifx_get_drvinfo,
        .get_settings           = ifx_get_settings,
        .set_settings           = ifx_set_settings,
        .nway_reset             = ifx_nway_reset,
        .get_link               = ethtool_op_get_link,
        /*--- .get_perm_addr          = ethtool_op_get_perm_addr, ---*/
};

/*------------------------------------------------------------------------------------------*\
 * Get the ether addr from u-boot
\*------------------------------------------------------------------------------------------*/
static int __init ethaddr_setup(char *line) {
    char *ep;
    int i;
    memset(my_ethaddr, 0, MAX_ADDR_LEN);
    /* there should really be routines to do this stuff */
    for (i = 0; i < 6; i++)	{
        my_ethaddr[i] = line ? simple_strtoul(line, &ep, 16) : 0;
        if (line)
            line = (*ep) ? ep+1 : ep;
    }
    printk("mac address %2x-%2x-%2x-%2x-%2x-%2x \n" \
        ,my_ethaddr[0]  \
        ,my_ethaddr[1]  \
        ,my_ethaddr[2]  \
        ,my_ethaddr[3]  \
        ,my_ethaddr[4]  \
        ,my_ethaddr[5]);
    return 0;
}
__setup("ethaddr=", ethaddr_setup);

/*------------------------------------------------------------------------------------------*\
 * Turn On RX DMA channels
\*------------------------------------------------------------------------------------------*/
static int enable_dma_level = 0 ;
static void enable_dma_channel(void) {
    struct dma_device_info* dma_dev=g_dma_device;
    int i;

    if(enable_dma_level++ > 0) {
        return;
    }

    /*--- printk("[%s] dma_enable\n", __FUNCTION__); ---*/
    for(i = 0 ; i < dma_dev->max_rx_chan_num; i++) {
        if ((dma_dev->rx_chan[i])->control == IFX_DMA_CH_ON)
            dma_dev->rx_chan[i]->open(dma_dev->rx_chan[i]);
    }
}

/*------------------------------------------------------------------------------------------*\
 * Turn Off RX DMA channels
\*------------------------------------------------------------------------------------------*/
static void disable_dma_channel(void) {
    struct dma_device_info* dma_dev=g_dma_device;
    int i;

    if(--enable_dma_level > 0) {
        return;
    }
    /*--- printk("[%s] dma_disable\n", __FUNCTION__); ---*/

    for (i=0; i<dma_dev->max_rx_chan_num; i++)
        dma_dev->rx_chan[i]->close(dma_dev->rx_chan[i]);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int ifx_control_mac(unsigned int mii_nr, unsigned int enable) {
    unsigned int cfg_reg;
    switch(mii_nr) {
        case 0:
            cfg_reg = SW_READ_REG32(MII_CFG_0_REG);
            cfg_reg &= ~MII_CFG_EN;
            if(enable)
                cfg_reg |=  MII_CFG_EN;
            SW_WRITE_REG32( cfg_reg, MII_CFG_0_REG );
            break;
        case 1:
            cfg_reg = SW_READ_REG32(MII_CFG_1_REG);
            cfg_reg &= ~MII_CFG_EN;
            if(enable)
                cfg_reg |=  MII_CFG_EN;
            SW_WRITE_REG32( cfg_reg, MII_CFG_1_REG );
            break;
        case 2:
            cfg_reg = SW_READ_REG32(MII_CFG_2_REG);
            cfg_reg &= ~MII_CFG_EN;
            if(enable)
                cfg_reg |=  MII_CFG_EN;
            SW_WRITE_REG32( cfg_reg, MII_CFG_2_REG );
            break;
        case 4:
            cfg_reg = SW_READ_REG32(MII_CFG_4_REG);
            cfg_reg &= ~MII_CFG_EN;
            if(enable)
                cfg_reg |=  MII_CFG_EN;
            SW_WRITE_REG32( cfg_reg, MII_CFG_4_REG );
            break;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * open the network device interface
\*------------------------------------------------------------------------------------------*/
static int ifx_eth_open(struct net_device *dev) {
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int net_dev_number, phy_addr, phy_nr, mii_nr;

    printk(KERN_ERR "[%s] '%s'\n", __FUNCTION__, dev ? dev->name : "NONE");
    if(!dev)
        return IFX_SUCCESS;

    net_dev_number = get_network_dev_num(dev);
    phy_nr   = get_phy_nr_from_network_index(net_dev_number);
    phy_addr = get_mdio_addr_from_phy_nr(phy_nr);
    mii_nr   = get_mii_nr_from_phy_nr(phy_nr);

    netif_dormant_off(dev);
    netif_carrier_off(dev);

    ifx_control_mac(mii_nr, 1);
    napi_enable(&priv->napi);
    enable_dma_channel();
    netif_start_queue(dev);
    
    set_mdio_polling(1);

    ifx_avm_7port_power_ctrl(phy_addr, 1);
    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Close the network device interface
\*------------------------------------------------------------------------------------------*/
static int ifx_eth_close(struct net_device *dev)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int net_dev_number, phy_addr, phy_nr, mii_nr;

    net_dev_number = get_network_dev_num(dev);
    phy_nr   = get_phy_nr_from_network_index(net_dev_number);
    phy_addr = get_mdio_addr_from_phy_nr(phy_nr);
    mii_nr   = get_mii_nr_from_phy_nr(phy_nr);

    ifx_avm_7port_power_ctrl(phy_addr, 0);

    disable_dma_channel();
    /*--- printk("[%d:%s] '%s'\n", smp_processor_id(), __FUNCTION__, dev->name); ---*/
    ifx_control_mac(mii_nr, 0);

    /*--- printk(KERN_ERR "[%s/%d] netif_stop_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
    netif_dormant_off(dev);
    netif_carrier_off(dev);
    napi_disable(&priv->napi);
    netif_stop_queue(dev);
    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Send the packet to netwrok rx queue, used by  switch_hw_receive function
\*------------------------------------------------------------------------------------------*/
static void ifx_eth_rx(struct net_device *dev, int len,struct sk_buff* skb)
{
    IFX_switch_priv_t *priv             = netdev_priv(dev);

    /*--- printk("[%d:%s] len = %d\n", smp_processor_id(), __FUNCTION__, len); ---*/

    skb->dev = dev;
    skb->protocol = eth_type_trans(skb, dev);
    /*--- printk(KERN_ERR "[%s/%d] netif_receive_skb called\n", __FUNCTION__, __LINE__); ---*/

    if (netif_running(dev)) {
        netif_receive_skb(skb);
        priv->stats.rx_packets++;
        priv->stats.rx_bytes += len;
        return;
    } 
    if (skb) {
        priv->stats.rx_dropped++;
        dev_kfree_skb_any(skb);
    }
}

/*------------------------------------------------------------------------------------------*\
 * This function is called in dma intr handler (DMA RCV_INT interrupt).
 * This function get the data from the DMA device.
 *   if the packet is valid then it will send to upper layer based on  criteria.
 *       The switch CPU port PMAC status header is enabled, then remove the header and
 *           look from which port the packet comes and send to relative network device.
         if PMAC status header is not enabled, then send the packets eth0 interafce
\*------------------------------------------------------------------------------------------*/
static void switch_hw_receive(struct dma_device_info* dma_dev) {
    unsigned char* buf = NULL;
    struct sk_buff *skb = NULL;
    struct net_device *dev = NULL;
    unsigned short *hdr_ptr;
    unsigned short vlanId;
    int len=0 ;

    len = dma_device_read(dma_dev, &buf, (void**)&skb);
    dma_cache_inv((unsigned long)buf, 64);
#if 0
    if (skb) {
        printk(KERN_ERR "[%s]: % 66B\n", __FUNCTION__, skb->data);
    }
#endif
    if (len >= 0x600) {
        printk(KERN_ERR "%s[%d]: Packet is too large (%d)!!!\n", __func__,__LINE__,len);
        goto rx_err_exit;
    }
    if (len < 64) {
        printk(KERN_ERR "%s[%d]: Packet is a little too small (%d): % *B !!!\n", __func__, __LINE__, len, len, buf);
    }
    if (skb == NULL  ) {
        printk(KERN_ERR "%s[%d]: Can't restore the Packet !!!\n", __func__,__LINE__);
        goto rx_err_exit;
    }
    /* remove CRC */
    len -= 4;
    if (len > (skb->end - skb->tail)) {
        printk(KERN_ERR "%s[%d]: len:%d end:%p tail:%p Err!!!\n", __func__,__LINE__,(len+4), skb->end, skb->tail);
        goto rx_err_exit;
    }
    skb_put(skb, len);
    /*------------------------------------------------------------*\
    \*------------------------------------------------------------*/
    {
        int restlen = len - 64;
        if(restlen > 0) {
            dma_cache_inv((unsigned long)buf + 64, restlen);
        }
    }
    
    /*------------------------------------------------------------*\
    \*------------------------------------------------------------*/
    hdr_ptr = (unsigned short*)skb->data;
    if (hdr_ptr[6] != 0x8100){
        printk(KERN_ERR "[%s] no vlan tag in ethernet frame %d\n", __FUNCTION__,vlanId);
        goto rx_err_exit;
    }
    vlanId = remove_vlan_tag((void*)hdr_ptr);
    switch(vlanId) {
        case 10:
            dev = ifx_eth_dev[0];
            break;
        case 11:
            dev = ifx_eth_dev[1];
            break;
        case 12:
            dev = ifx_eth_dev[2];
            break;
        case 13:
            dev = ifx_eth_dev[3];
            break;
        default:
            printk( KERN_ERR "[%s] unknown vlan id %d\n", __FUNCTION__,vlanId);
            goto rx_err_exit;
    }
    skb->dev = dev;

    /*------------------------------------------------------------*\
    \*------------------------------------------------------------*/
    skb_pull(skb, 4);
    len -= 4;

    if (netif_running(dev) && netif_carrier_ok(dev)) {
        ifx_eth_rx(dev, len, skb);
        return ;
    } else {
        printk(KERN_ERR "[%s] netif_running(dev)=%d, netif_carrier_ok(dev)=%d \n", __FUNCTION__, netif_running(dev) , netif_carrier_ok(dev));
    }

rx_err_exit:
    
    if (skb){
        if (dev) {
            IFX_switch_priv_t *priv	= netdev_priv(dev);
            priv->stats.rx_dropped++;
            printk(KERN_ERR "[%s]:Dropping Frame (%s)", __FUNCTION__, dev->name);
        } else {
            printk(KERN_ERR "[%s]:Dropping Frame (can't log it -> no device distinguished, yet)", __FUNCTION__);
        }
        printk(" (%d bytes): % *B\n",  len, len > 128 ? 128 : len, skb->data);
        dev_kfree_skb_any(skb);
    }
    return ;
}

/*------------------------------------------------------------------------------------------*\
 * Get the network device stats information
\*------------------------------------------------------------------------------------------*/
static struct net_device_stats *ifx_get_stats (struct net_device *dev) {
    IFX_switch_priv_t *priv = netdev_priv(dev);
    return &priv->stats;
}

/*------------------------------------------------------------------------------------------*\
 * Trasmit timeout
\*------------------------------------------------------------------------------------------*/
static void ifx_tx_timeout(struct net_device *dev) {
    IFX_switch_priv_t *priv		= netdev_priv(dev);
    /*--- struct dma_device_info* dma_dev = g_dma_device; ---*/

    printk(KERN_ERR "%s: transmit timed out, disable the dma channel irq\n", dev->name);

    priv->stats.tx_errors++;

    /*--- for (i = 0; i < dma_dev->max_tx_chan_num; i++) { ---*/
        /*--- dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]); ---*/
    /*--- } ---*/
    /*--- printk(KERN_ERR "[%s/%d] netif_wake_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
    netif_wake_queue(dev);
}

/*------------------------------------------------------------------------------------------*\
 * Set the MAC address
\*------------------------------------------------------------------------------------------*/
static int ifx_set_mac_address (struct net_device *dev, void *p) {
    struct sockaddr addr;
    unsigned int a[6];
    char *name;
    int number;
    char *env;

    if (netif_running(dev)) {
        /*--- printk(KERN_ERR "[%s] net device '%s' busy\n", __FUNCTION__, dev->name); ---*/
        return -EBUSY;
    }

    number = get_network_dev_num(dev);
    switch(number) {
        case 0:
            name = "maca";
            break;
        case 1:
            name = "macb";
            break;
        case 2:
            name = "usb_board_mac";
            break;
        case 3:
            name = "usb_rndis_mac";
            break;
        default:
            return -EINVAL;
    }

    env = prom_getenv(name);
    if(env == NULL) {
        return -EINVAL;
    }
    sscanf(env, "%x:%x:%x:%x:%x:%x", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);
    addr.sa_data[0] = a[0];
    addr.sa_data[1] = a[1];
    addr.sa_data[2] = a[2];
    addr.sa_data[3] = a[3];
    addr.sa_data[4] = a[4];
    addr.sa_data[5] = a[5];

    if (!is_valid_ether_addr(addr.sa_data)) {
        /*--- printk(KERN_ERR "[%s] invalid addr %:6B for device '%s'\n", __FUNCTION__, a, dev->name); ---*/
        return -EINVAL;
    }

    memcpy(dev->dev_addr, addr.sa_data, dev->addr_len);
    /*--- printk(KERN_ERR "[%s] set addr %:6B to device '%s'.\n", __FUNCTION__, a, dev->name); ---*/
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * Change the MTU value of the netwrok device interfaces
\*------------------------------------------------------------------------------------------*/
static int ifx_change_mtu (struct net_device *dev, int new_mtu) {
    if(new_mtu < ETH_ZLEN || new_mtu > ETH_DATA_LEN)
        return -EINVAL;
    dev->mtu = new_mtu;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * select the DMA channel numbers, refer dma_setup_init function
\*------------------------------------------------------------------------------------------*/
static int ifx_select_tx_chan (struct sk_buff *skb, struct net_device *dev) {
#if 1
    return 0;
#else
     int chan_no;
/*TODO: select the channel based on  criteria*/
    int dev_index = (!strcmp(dev->name, "eth0") ? 0 : 1);
    if (dev_index)
        chan_no = 1;
    else
        chan_no = 0;
    return chan_no;
#endif
}


/*------------------------------------------------------------------------------------------*\
 * Transmit packet over DMA, which comes from the Tx Queue
 * Note: Tx packet based on the interface queue.
 *       if packet comes from eth0, then sendout the packet over Tx DMA channel 0
 *       if packet comes from eth1, then sendout the packet over Tx DMA channel 1
 * refer the function "ifx_select_tx_chan" selection of dma channels
 * if switch CPU port PMAC status header is enabled, then set the status header
 *   based on criteria and push the status header infront of header.
 * if head room is not availabe for status header(4-bytes), reallocate the head room
 *   and push status header  infront of the header
\*------------------------------------------------------------------------------------------*/
static int ifx_start_xmit(struct sk_buff *skb, struct net_device *dev) {
    IFX_switch_priv_t *priv		= netdev_priv(dev);
    int len , rc = NETDEV_TX_OK;
    char *data;
    struct dma_device_info* dma_dev=g_dma_device;
    unsigned short  vlanId;
    static struct {
        int len;
        char *data;
        struct sk_buff *skb;
        struct net_device *dev;
        unsigned int *p_tx_packets;
        unsigned int *p_tx_bytes;
    } pending_tx_request;


    /*----------------------------------------------------------------------*\
     * noch nicht abgeschlossene Transfers auf jeden fall vorziehen
    \*----------------------------------------------------------------------*/
    if(unlikely(pending_tx_request.len)) {
        dma_dev->current_tx_chan = ifx_select_tx_chan (pending_tx_request.skb, pending_tx_request.dev);
        if(dma_device_write(dma_dev, 
                            pending_tx_request.data,
                            pending_tx_request.len,
                            pending_tx_request.skb) != pending_tx_request.len) {
            printk(KERN_ERR "[%s] second part of frame could not be transmitted, leave is the pending list\n", __FUNCTION__);
            return NETDEV_TX_BUSY;
        }
        printk(KERN_ERR "[%s] second part was transmitted from pending list\n", __FUNCTION__);
        (*pending_tx_request.p_tx_packets)++;
        *pending_tx_request.p_tx_bytes  += pending_tx_request.len;
        pending_tx_request.len = 0;
    }

    /*----------------------------------------------------------------------*\
     * add vlan tag
    \*----------------------------------------------------------------------*/
    skb_orphan(skb);
    priv->skb = skb;
    dev->trans_start = jiffies;

    /*----------------------------------------------------------------------*\
     * prüfen ob cloned oder user > 1, wenn ja auf zwei dma request 
     * aufteilen um das Kopieen zu vermeinden
    \*----------------------------------------------------------------------*/
    if(unlikely(skb_header_cloned(skb)) || unlikely((atomic_read(&(skb->users)) > 1)) || unlikely(skb_headroom(skb) < 4)) {
#define DMA_NOT_START       (1U << 31)
#define DMA_NOT_END         (1U << 30)
        char *vlan_tag;
#if 0
        printk(KERN_ERR "[%s] frame is %scloned users %d\n", 
                __FUNCTION__, skb_header_cloned(skb) ? "" : "not ", atomic_read(&(skb->users)));
        printk(KERN_ERR "[%s] xmit %d bytes on device %s from %:6B to %:6B %s\n", __FUNCTION__, skb->len, dev->name, skb->data + 6, skb->data,
                skb->data[12] == 0x81 ? "with TAG" : "");
#endif
        vlan_tag = kmalloc(64, GFP_KERNEL);
        if(vlan_tag == NULL) {
            if (skb)
                dev_kfree_skb_any(skb);
            priv->stats.tx_errors++;
            priv->stats.tx_dropped++;
            return -ENOMEM;
        }
        data = skb->data;
        memcpy(vlan_tag, data, 12);

        switch(get_network_dev_num(dev)) {
            case 0:
                memcpy(vlan_tag + 12, "\x81\x00\x00\x0A", 4);
                break;
            case 1:
                memcpy(vlan_tag + 12, "\x81\x00\x00\x0B", 4);
                break;
            case 2:
                memcpy(vlan_tag + 12, "\x81\x00\x00\x0C", 4);
                break;
            case 3:
                memcpy(vlan_tag + 12, "\x81\x00\x00\x0D", 4);
                break;
            default:
                dev_kfree_skb_any(skb);
                return -ENXIO;
        }
#if 0
        printk(KERN_ERR "[%s] split %d bytes on device %s from %:6B to %:6B TAG % 4B\n", 
                __FUNCTION__, skb->len, dev->name, vlan_tag + 6, vlan_tag, vlan_tag + 12);
#endif
        /*select the tx channel*/
        dma_dev->current_tx_chan = ifx_select_tx_chan (skb, dev);
        len = skb->len < ETH_ZLEN ? ETH_ZLEN : skb->len;
        if(unlikely(dma_device_write(dma_dev, vlan_tag, 12 + 4 | DMA_NOT_END, NULL) != 12 + 4)) {
            if (skb)
                dev_kfree_skb_any(skb);
            priv->stats.tx_errors++;
            priv->stats.tx_dropped++;
            return rc;
        }
        if(unlikely(dma_device_write(dma_dev, data + 12, (len - 12) | DMA_NOT_START, skb) != len - 12)) {
            printk(KERN_ERR "[%s] second part of frame could not be transmitted, put on pending list\n", __FUNCTION__);
            pending_tx_request.data = data + 12;
            pending_tx_request.len  = len  - 12 | DMA_NOT_START;
            pending_tx_request.skb  = skb;
            pending_tx_request.dev  = dev;
            pending_tx_request.p_tx_packets = &priv->stats.tx_packets;
            pending_tx_request.p_tx_bytes   = &priv->stats.tx_bytes;
            rc = NETDEV_TX_BUSY;
        } else {
            priv->stats.tx_packets++;
            priv->stats.tx_bytes += len;
        }
#ifdef DUMP_PACKET
        printk("[%d:%s/%d] tx len:%d\n", smp_processor_id(), __FUNCTION__, __LINE__, len);
        dump_skb(len, data);
#endif
        return rc;
    }
#if 0
    printk(KERN_ERR "[%s] xmit %d bytes on device %s from %:6B to %:6B %s\n", __FUNCTION__, skb->len, dev->name, skb->data + 6, skb->data,
            skb->data[12] == 0x81 ? "with TAG" : "");
#endif

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    switch(get_network_dev_num(dev)) {
        case 0:
            vlanId = 0x000A;
            break;
        case 1:
            vlanId = 0x000B;
            break;
        case 2:
            vlanId = 0x000C;
            break;
        case 3:
            vlanId = 0x000D;
            break;
        default:
            dev_kfree_skb_any(skb);
            return -ENXIO;
    }
    skb_push(skb, 4);
    insert_vlan_tag((void *)skb->data, vlanId);
	skb->protocol = htons(ETH_P_8021Q);
    
    /*select the tx channel*/
    dma_dev->current_tx_chan = ifx_select_tx_chan (skb, dev);
    len = skb->len < ETH_ZLEN ? ETH_ZLEN : skb->len;
    data = skb->data;

    /*--- printk(KERN_ERR "[%s] Tx '%s' len=%d % *B\n", __FUNCTION__, dev->name, len, len < 64 ? len : 64, skb->data); ---*/

    if (unlikely(dma_device_write(dma_dev, data, len, skb) != (len))) {
        if (skb)
            dev_kfree_skb_any(skb);
        priv->stats.tx_errors++;
        priv->stats.tx_dropped++;
  /*      rc = NETDEV_TX_BUSY;  */
    } else {
        priv->stats.tx_packets++;
        priv->stats.tx_bytes += len;
    }

#ifdef DUMP_PACKET
        printk("[%d:%s/%d] tx len:%d\n", smp_processor_id(), __FUNCTION__, __LINE__, len);
        dump_skb(len, data);
#endif
    return rc;
}


/*------------------------------------------------------------------------------------------*\
 * Platform specific IOCTL's handler
\*------------------------------------------------------------------------------------------*/
static int ifx_eth_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd)
{
    /*--- int dev_index = get_network_dev_num(dev); ---*/
    int err;

    if (!netif_running(dev))
        goto out;
    err = 0;
    switch(cmd){
        case SET_VLAN_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "SET_VLAN_COS"); ---*/
            break;

        case SET_DSCP_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "SET_DSCP_COS"); ---*/
            break;

        case ENABLE_VLAN_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "ENABLE_VLAN_COS"); ---*/
            break;

        case DISABLE_VLAN_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "DISABLE_VLAN_COS"); ---*/
            break;
            
        case ENABLE_DSCP_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "ENABLE_DSCP_COS"); ---*/
            break;

        case DISABLE_DSCP_COS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "DISABLE_DSCP_COS"); ---*/
            break;

        case PASS_UNICAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "PASS_UNICAST_PACKETS"); ---*/
            break;

        case FILTER_UNICAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "FILTER_UNICAST_PACKETS"); ---*/
            break;

        case KEEP_BROADCAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "KEEP_BROADCAST_PACKETS"); ---*/
            break;

        case DROP_BROADCAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "DROP_BROADCAST_PACKETS"); ---*/
            break;

        case KEEP_MULTICAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "KEEP_MULTICAST_PACKETS"); ---*/
            break;

        case DROP_MULTICAST_PACKETS:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "DROP_MULTICAST_PACKETS"); ---*/
            break;

        case AVM_CPMAC_IOCTL_GENERIC:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) '%s'\n", __FUNCTION__, dev->name, dev_index, "AVM_CPMAC_IOCTL_GENERIC"); ---*/
            break;
        default:
            /*--- printk(KERN_ERR "[%s] device '%s' (index %d) 'unknown 0x%x'\n", __FUNCTION__, dev->name, dev_index, cmd); ---*/
            err = -EINVAL;
            break;
    }
out:
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * DMA Pseudo Interrupt handler.
 * This function handle the DMA pseudo interrupts to handle the data packets Rx/Tx over DMA channels
 * It will handle the following interrupts
 *   RCV_INT: DMA receive the packet interrupt,So get from the PPE peripheral
 *   TX_BUF_FULL_INT: TX channel descriptors are not availabe, so, stop the transmission
         and enable the Tx channel interrupt.
 *   TRANSMIT_CPT_INT: Tx channel descriptors are availabe and resume the transmission and
         disable the Tx channel interrupt.
\*------------------------------------------------------------------------------------------*/
int dma_intr_handler(struct dma_device_info* dma_dev, int status) {
    struct net_device* dev;
    int net_device_number;
    int i;

    /*--- printk(KERN_ERR "[%d:%s] status=0x%x\n", smp_processor_id(), __FUNCTION__, status); ---*/
    
    switch(status) {
        case RCV_INT:
            switch_hw_receive(dma_dev);
            break;
        case TX_BUF_FULL_INT:
            for(net_device_number=0; net_device_number < NUM_ETH_INF ; net_device_number++){
                dev = ifx_eth_dev[net_device_number];
                /*--- printk(KERN_ERR "[%s/%d] netif_stop_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
                netif_stop_queue(dev);
            }
            for(i = 0 ; i < dma_dev->max_tx_chan_num; i++) {
                if((dma_dev->tx_chan[i])->control == IFX_DMA_CH_ON) {
                    /*--- printk(KERN_ERR "[%s/%d] tx_chan[%d] dma enable irq called (%s)\n", __FUNCTION__, __LINE__, dma_dev->tx_chan[i], dev->name); ---*/
                    dma_dev->tx_chan[i]->enable_irq(dma_dev->tx_chan[i]);
                }
            }
            break;
        case TRANSMIT_CPT_INT:
            for(i = 0 ; i < dma_dev->max_tx_chan_num; i++) {
                /*--- printk(KERN_ERR "[%s/%d] tx_chan[%d] dma disable irq called (%s)\n", __FUNCTION__, __LINE__, dma_dev->tx_chan[i], dev->name); ---*/
                dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
            }
            for(net_device_number=0; net_device_number < NUM_ETH_INF ; net_device_number++){
                dev = ifx_eth_dev[net_device_number];
                /*--- printk(KERN_ERR "[%s/%d] netif_wake_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
                netif_wake_queue(dev);
            }
            break;
    }
    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Allocates the buffer for ethernet packet.
 * This function is invoke when DMA callback function to be called
 *   to allocate a new buffer for Rx packets.
\*------------------------------------------------------------------------------------------*/
unsigned char* sw_dma_buffer_alloc(int len, int* byte_offset, void** opt) {
    unsigned char *buffer=NULL;
    struct sk_buff *skb=NULL;
    int offset = 0;
    int dma_burst_len = g_dma_device->rx_burst_len <<2;
    /* for reserving 2 bytes in skb buffer, so, set offset 2 bytes infront of data pointer */
    /*--- printk(KERN_ERR "[%d:%s] \n", smp_processor_id(), __FUNCTION__); ---*/
    *byte_offset= 2 + 16;
    skb = dev_alloc_skb(ETH_PKT_BUF_SIZE+dma_burst_len + 16);
    if (skb == NULL) {
        printk(KERN_ERR "%s[%d]: Buffer allocation failed!!!\n", __func__,__LINE__);
        return NULL;
    }
    if(likely(skb)) {
        if(((u32)skb->data & (dma_burst_len -1)) != 0) {
            offset = ~((u32)skb->data+(dma_burst_len -1)) & (dma_burst_len -1);
        }
        if(offset != 0 ) {
            buffer = (unsigned char *)(skb->data+offset);
            skb_reserve(skb, offset);
        } else {
            buffer = (unsigned char*)(skb->data);
        }
        skb_reserve(skb, 2);
        *(int*)opt=(int)skb;
    }
    /*--- printk(KERN_ERR "[%s] buffer %p skb->data %p skb->head %p skb->tail %p skb->data_len %d skb->len %d\n", ---*/
            /*--- __FUNCTION__, buffer, skb->data, skb->head, skb->tail, skb->data_len, skb->len); ---*/
    /*--- memset(buffer, 0, 64); ---*/
    return buffer;
}

/*------------------------------------------------------------------------------------------*\
 * Free skb buffer
 * This function frees a buffer previously allocated by the DMA buffer
 *   alloc callback function. 
\*------------------------------------------------------------------------------------------*/
int sw_dma_buffer_free(unsigned char* dataptr,void* opt) {
    struct sk_buff *skb=NULL;

    if(opt==NULL){
        if(dataptr)
            kfree(dataptr);
    }else {
        skb=(struct sk_buff*)opt;
        if(skb) {
            /*--- remove_vlan_tag(dataptr); ---*/
            /*--- skb_pull(skb, 4); ---*/
            dev_kfree_skb_any(skb);
        }
    }

    return IFX_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * This function scheduled from upper layer when the NAPI is enabled
\*------------------------------------------------------------------------------------------*/
static int switch_poll(struct napi_struct *napi, int budget) {
    IFX_switch_priv_t *priv = container_of(napi, IFX_switch_priv_t, napi);
	struct net_device *dev = (struct net_device*)priv->owner;
    struct dma_device_info* dma_dev = g_dma_device;
    int work_done, ret;
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    work_done = 0;
    ret = 0;

    if (netif_running(dev)) {
        /*--- printk(KERN_ERR "[%s/%d] dma_device_poll called\n", __FUNCTION__, __LINE__); ---*/
        ret = dma_device_poll(dma_dev, budget, &work_done);
        /*--- printk(KERN_ERR "[%s/%d] dma_device_poll returned %d\n", __FUNCTION__, __LINE__, ret); ---*/
    /*--- } else { ---*/
        /*--- printk(KERN_ERR "[%s] dma_device_poll device %s not running\n", __FUNCTION__, dev->name); ---*/
    }

    /* poll should return 0 if finished, 1 if not */        
    return work_done;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void switch_activate_poll(struct dma_device_info* dma_dev) {
    IFX_switch_priv_t *priv;
    struct net_device *dev;
    unsigned int net_device_number;
    
    /*--- printk (KERN_ERR "[%s]\n", __FUNCTION__); ---*/
    for(net_device_number=0; net_device_number < NUM_ETH_INF ; net_device_number++) {
        dev = ifx_eth_dev[net_device_number];
        priv = netdev_priv(dev);
        /*--- printk(KERN_ERR "[%s/%d] netif_rx_schedule_prep \n", __FUNCTION__, __LINE__); ---*/
        if ( netif_running(dev)) {
            if ( netif_rx_schedule_prep(dev, &priv->napi) ) {
                /*--- printk(KERN_ERR "[%s/%d] __netif_rx_schedule called\n", __FUNCTION__, __LINE__); ---*/
                __netif_rx_schedule(dev, &priv->napi);
#if 0
            } else {
                int work_done = 0;
                int ret = 0;
                int budget = 10;
                printk(KERN_ERR "[%s/%d] for '%s' ignore dma interrupt\n", __FUNCTION__, __LINE__, dev->name);
                dma_device_poll(dma_dev, budget, &work_done);
#endif
            }
        /*--- } else { ---*/
            /*--- printk(KERN_ERR "[%s/%d] '%s' not open\n", __FUNCTION__, __LINE__, dev->name); ---*/
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void switch_inactivate_poll(struct dma_device_info* dma_dev) {
    IFX_switch_priv_t *priv;
    struct net_device *dev;
    unsigned int net_dev_number;
    /*--- printk (KERN_ERR "[%s]\n", __FUNCTION__); ---*/
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    
    for(net_dev_number = 0; net_dev_number < NUM_ETH_INF ; net_dev_number++) {
        dev = ifx_eth_dev[net_dev_number];
        priv = netdev_priv(dev);
        if(netif_running(dev) ) {
            /*--- printk(KERN_ERR "[%s/%d] netif_rx_complete called\n", __FUNCTION__, __LINE__); ---*/
            netif_rx_complete(dev, &priv->napi);
        /*--- } else { ---*/
            /*--- printk(KERN_ERR "[%s/%d] netif %s not running\n", __FUNCTION__, __LINE__, dev->name); ---*/
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * Unregister with DMA device core driver
\*------------------------------------------------------------------------------------------*/
static void dma_setup_uninit(void) {
    struct dma_device_info* dma_dev=g_dma_device;
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    if( dma_dev ) {
        dma_device_unregister(dma_dev);
        dma_device_release(dma_dev);
    }
}

/*------------------------------------------------------------------------------------------*\
 * Register with DMA device core driver
\*------------------------------------------------------------------------------------------*/
static int dma_setup_init(void) {
    int i, ret;

    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    g_dma_device = dma_device_reserve("PPE");
    if(!g_dma_device) {
        /*--- printk(KERN_ERR "%s[%d]: Reserved with DMA core driver failed!!!\n", __func__,__LINE__); ---*/
        return -ENODEV;
    }
    g_dma_device->buffer_alloc              = &sw_dma_buffer_alloc;
    g_dma_device->buffer_free               = &sw_dma_buffer_free;
    g_dma_device->intr_handler              = &dma_intr_handler;
    g_dma_device->num_rx_chan               = 4;
    g_dma_device->num_tx_chan               = 2;
    g_dma_device->tx_burst_len              = DMA_TX_BURST_LEN;
    g_dma_device->rx_burst_len              = DMA_RX_BURST_LEN;
    g_dma_device->tx_endianness_mode        = IFX_DMA_ENDIAN_TYPE3;
    g_dma_device->rx_endianness_mode        = IFX_DMA_ENDIAN_TYPE3;
    g_dma_device->port_packet_drop_enable   = IFX_DISABLE;

    for (i = 0; i < g_dma_device->num_rx_chan; i++) {
        g_dma_device->rx_chan[i]->packet_size       =  ETH_PKT_BUF_SIZE;
        g_dma_device->rx_chan[i]->control           = IFX_DMA_CH_ON;
    }
    for (i = 0; i < g_dma_device->num_tx_chan; i++) {
        if ( (i == 0) || (i == 1)) /* eth0 --> DMA Tx0 channel, eth1--> DMA Tx1 channel*/
            g_dma_device->tx_chan[i]->control       = IFX_DMA_CH_ON;
        else
            g_dma_device->tx_chan[i]->control       = IFX_DMA_CH_OFF;
    }
    g_dma_device->activate_poll     = switch_activate_poll;
    g_dma_device->inactivate_poll   = switch_inactivate_poll;
    ret = dma_device_register (g_dma_device);
    if ( ret != IFX_SUCCESS)
        printk(KERN_ERR "%s[%d]: Register with DMA core driver Failed!!!\n", __func__,__LINE__);

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void set_mdio_polling(int on){
    printk("[%s] %s\n", __FUNCTION__, ( on ? "on" : "off") );
    if (on) {
        if(SW_READ_REG32(MDC_CFG_0_REG)){
            printk("[%s] polling laueft schon!\n", __FUNCTION__);
        } else {
            SW_WRITE_REG32 (((1 << 4)|(1 << 2)|(1 << 1)|(1 << 0)), MDC_CFG_0_REG);
        }
    } else {
        SW_WRITE_REG32 (0, MDC_CFG_0_REG);
    }
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ifx_avm_7port_power_ctrl(unsigned char phy_addr, unsigned char power_on) {
    /*--- printk(KERN_ERR "[%s] phy_addr 0x%x power_on %x\n", __FUNCTION__, phy_addr, power_on); ---*/

    unsigned int phy_nr = get_phy_nr_from_mdio_addr(phy_addr);
    if(unlikely(phy_nr > NUM_ETH_INF)) {
        printk(KERN_ERR "[%s] illegal phy_nr 0x%x on phy_addr 0x%x\n", __FUNCTION__, phy_nr, phy_addr);
        return;
    }

    if(power_on) {
        vr9_write_mdio_sched(phy_addr , 0x0, vr9_read_mdio_sched(phy_addr, 0) & ~(1 << 11));
        phy_is_power_down[phy_nr] = 0;
        printk(KERN_ERR "[%s] Power ON (irq_status %x)\n", __FUNCTION__, vr9_read_mdio_sched( phy_addr, 0x19));
    } else {
        printk(KERN_ERR "[%s] Power OFF (irq_status %x)\n", __FUNCTION__, vr9_read_mdio_sched( phy_addr, 0x19));
        phy_is_power_down[phy_nr] = 1;
        vr9_write_mdio_sched(phy_addr , 0x0, vr9_read_mdio_sched(phy_addr, 0) | (1 << 11));
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
static void ifx_change_rx_flags(struct net_device *dev, int change)
{
    IFX_switch_priv_t *priv		= netdev_priv(dev);

	if (change & IFF_ALLMULTI)
		ifx_dev_set_allmulti(dev, dev->flags & IFF_ALLMULTI ? 1 : -1);
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ifx_print_port_config(IFX_ETHSW_portCfg_t *pPar, const char *func) {
#if 0
    printk(KERN_ERR "---------------------------------------------------------\n");
    printk(KERN_ERR "[%s] PortEnable (%d)       0x%x\n", func, pPar->nPortId, pPar->eEnable);
    printk(KERN_ERR "[%s] LearningLimit         0x%x\n", func, pPar->nLearningLimit);
    printk(KERN_ERR "[%s] Aging                 0x%x\n", func, pPar->bAging);
    printk(KERN_ERR "[%s] bUnicastUnknownDrop   0x%x\n", func, pPar->bUnicastUnknownDrop);
    printk(KERN_ERR "[%s] bMulticastUnknownDrop 0x%x\n", func, pPar->bMulticastUnknownDrop );
    printk(KERN_ERR "[%s] eFlowCtrl             %s\n",   func, 
         pPar->eFlowCtrl == IFX_ETHSW_FLOW_AUTO  ? "IFX_ETHSW_FLOW_AUTO" :
         pPar->eFlowCtrl == IFX_ETHSW_FLOW_OFF   ? "IFX_ETHSW_FLOW_OFF" :
         pPar->eFlowCtrl == IFX_ETHSW_FLOW_RX    ? "IFX_ETHSW_FLOW_RX" :
         pPar->eFlowCtrl == IFX_ETHSW_FLOW_TX    ? "IFX_ETHSW_FLOW_TX" :
         pPar->eFlowCtrl == IFX_ETHSW_FLOW_RXTX  ? "IFX_ETHSW_FLOW_RXTX" : "unkwnown");
    printk(KERN_ERR "[%s] ePortMonitor          %s\n",   func, 
         pPar->ePortMonitor == IFX_ETHSW_PORT_MONITOR_RXTX ? "IFX_ETHSW_PORT_MONITOR_RXTX" :
         pPar->ePortMonitor == IFX_ETHSW_PORT_MONITOR_RX   ? "IFX_ETHSW_PORT_MONITOR_RX" :
         pPar->ePortMonitor == IFX_ETHSW_PORT_MONITOR_TX   ? "IFX_ETHSW_PORT_MONITOR_TX" : "IFX_ETHSW_PORT_MONITOR_NONE" );
    printk(KERN_ERR "---------------------------------------------------------\n");
#endif
}

/*------------------------------------------------------------------------------------------*\
 * fx_set_rx_mode - Secondary Unicast, Multicast and Promiscuous mode set
 * @netdev: network interface device structure
 *
 * The set_rx_mode entry point is called whenever the unicast or multicast
 * address lists or the network interface flags are updated. This routine is
 * responsible for configuring the hardware for proper unicast, multicast,
 * promiscuous mode, and all-multi behavior.
\*------------------------------------------------------------------------------------------*/
static void ifx_set_rx_mode(struct net_device *dev __attribute__ ((unused))) {
#if 0
    int net_dev_number = get_network_dev_num(dev);
    IFX_ETHSW_portCfg_t Par;

    printk(KERN_ERR "[%s] device '%s'\n", __FUNCTION__, dev->name);
    Par.nPortId = 6; /*--- cpu Port ---*/
    IFX_FLOW_PortCfgGet(NULL, &Par);
    ifx_print_port_config(&Par, __FUNCTION__);

    Par.nPortId = (unsigned int)net_dev_number;
    IFX_FLOW_PortCfgGet(NULL, &Par);
    ifx_print_port_config(&Par, __FUNCTION__);

	if ((dev->flags & IFF_PROMISC) || (dev->flags & IFF_ALLMULTI)) {
        printk(KERN_ERR "[%s] device '%s': disable UnicastDrop und MulticastDrop\n", __FUNCTION__, dev->name);
        Par.bUnicastUnknownDrop   = 1;
        Par.bMulticastUnknownDrop = 1;
    } else {
        printk(KERN_ERR "[%s] device '%s': enable UnicastDrop und MulticastDrop\n", __FUNCTION__, dev->name);
        Par.bUnicastUnknownDrop   = 1;
        Par.bMulticastUnknownDrop = 1;
    }
    IFX_FLOW_PortCfgSet(NULL, &Par);
#endif
}

/*------------------------------------------------------------------------------------------*\
 * init of the phy device 
\*------------------------------------------------------------------------------------------*/
static int phy_init_port(struct net_device *dev) {
    unsigned int net_dev_number;
    unsigned int phy_addr;
    unsigned int phy_nr;
    unsigned int setup_phy_tpg = 0;
    net_dev_number = get_network_dev_num(dev);
    phy_nr   = get_phy_nr_from_network_index(net_dev_number);
    phy_addr = get_mdio_addr_from_phy_nr(phy_nr);

    printk (KERN_ERR "[%d:%s/%d] %s up\n", smp_processor_id(), __FUNCTION__, __LINE__, dev->name);

    ifx_avm_7port_power_ctrl(phy_addr, 1);
    switch(phy_nr) {
        case 0:
            vr9_write_mdio_sched(phy_addr, 0x4,  0x1E1); /* 100base-T / 10base-T autoneg default values */
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0x9, 0x700);
            *(volatile unsigned int*)(0xbe108000 + 4 * (0xc40 + 0x15)) = 0x1800 | phy_addr; /* phy mdio addressen in switch eintragen (Register: PHY_ADDR_0) */
            setup_phy_tpg = 0;
            break;

        case 1:
            vr9_write_mdio_sched(phy_addr, 0x4,  0x1E1); /* 100base-T / 10base-T autoneg default values */
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0x9, 0x700);

            ifxmips_mdelay(10);
            /* Enable auto downshift from GBit/s to 100 MBit/s after three autoneg failures */
            vr9_write_mdio_sched(phy_addr, 0x14, 0x8006);
            ifxmips_mdelay(10);
            *(volatile unsigned int*)(0xbe108000 + 4 * (0xc40 + 0x14)) = 0x1800 | phy_addr; /* phy mdio addressen in switch eintragen (Register: PHY_ADDR_1) */
            setup_phy_tpg = 0;
            break;

        case 2:
            vr9_write_mdio_sched(phy_addr, 0xd, 0x1F);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xe, 0x1FF);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xd, 0x401F);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xe, 0x1);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0x4,  0x1E1); /* 100base-T / 10base-T autoneg default values */
            ifxmips_mdelay(10);
            /* Enable STICKY functionality for internal GPHY */
            vr9_write_mdio_sched(phy_addr, 0x14, 0x8106);

            /* Issue GPHY reset */
            vr9_write_mdio_sched(phy_addr, 0x0, 0x9000);
            ifxmips_mdelay(30);
            vr9_write_mdio_sched(phy_addr, 0x9, 0x700);
            *(volatile unsigned int*)(0xbe108000 + 4 * (0xc40 + 0x13)) = 0x1800 | phy_addr; /* phy mdio addressen in switch eintragen (Register: PHY_ADDR_2) */
            setup_phy_tpg = 1;
            break;

        case 3:
            vr9_write_mdio_sched(phy_addr, 0xd, 0x1F);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xe, 0x1FF);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xd, 0x401F);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0xe, 0x1);
            ifxmips_mdelay(10);
            vr9_write_mdio_sched(phy_addr, 0x4,  0x1E1); /* 100base-T / 10base-T autoneg default values */
            ifxmips_mdelay(10);
            /* Enable STICKY functionality for internal GPHY */
            vr9_write_mdio_sched(phy_addr, 0x14, 0x8106);

            /* Issue GPHY reset */
            vr9_write_mdio_sched(phy_addr, 0x0, 0x9000);
            ifxmips_mdelay(30);
            vr9_write_mdio_sched(phy_addr, 0x9, 0x700);
            *(volatile unsigned int*)(0xbe108000 + 4 * (0xc40 + 0x11)) = 0x1800 | phy_addr; /* phy mdio addressen in switch eintragen (Register: PHY_ADDR_4) */
            setup_phy_tpg = 1;
            break;

        default:
            dump_stack();
            return -ENXIO;
    }


    
    printk(KERN_ERR "[%s] automode enabled\n", __FUNCTION__);

    /*------------------------------*\
	 * setup autoneg support
	\*------------------------------*/
    vr9_write_mdio_sched(phy_addr , 0x9, 
            (1 << 9) |  /* 1000Base-T Full Duplex autoneg support */
            (1 << 10) | /* Multi-Port Device */
            0);

    /*------------------------------*\
     * setup phy irq mask
    \*------------------------------*/
    vr9_write_mdio_sched( phy_addr, 0x19,
            (1 << 0) | /* Link state change  */
            (1 << 1) | /* Link speed change  */
            (1 << 2) | /* Duplex Mode change  */
            /*--- (1 << 3) | ---*/ /* MDIX Change  */
            (1 << 4) | /* MDI Polarity Change  */
            (1 << 5) | /* Link Speed Auto Down Shift Detect Mask */
            /*--- (1 << 6) | ---*/ /* Res */
            /*--- (1 << 7) | ---*/ /* Res */
            /*--- (1 << 8) | ---*/ /* Res */
            /*--- (1 << 9) | ---*/ /* Res */
            (1 << 10) | /* Auto Negotiation Complete Mask */
            (1 << 11) | /* Auto Negotioation Error Mask */
            /*--- (1 << 12) | ---*/ /* Next Page Transmitter Mask */
            /*--- (1 << 13) | ---*/ /* Next Page Received Mask */
            (1 << 14) | /* Master-Slave Resoltion Error Mask */
            (1 << 15) | /* Wake On Lan Event Mask */
            0);

    /*------------------------------*\
     * Internal PHY Optimierung:
     * WRITE MDIO.PHY.TPGDATA=0x0100
    \*------------------------------*/
    if ( setup_phy_tpg ) {
        printk("[%s] setting up phy_tpgdata, phy_addr=%#x, old_val=%#x new_val=%#x\n", __FUNCTION__, phy_addr, vr9_read_mdio_sched( phy_addr, 0x1D ), 0x0100);
        vr9_write_mdio_sched( phy_addr, 0x1D, 0x0100 );
    }
    ifx_avm_7port_power_ctrl(phy_addr, 0);


}

/*------------------------------------------------------------------------------------------*\
 * init of the network device
\*------------------------------------------------------------------------------------------*/
static int switch_init_port(struct net_device *dev) {
    unsigned int net_dev_number;
    int i;
    unsigned int phy_addr;
    unsigned int phy_nr;

    printk (KERN_ERR "[%d:%s/%d] %s up\n", smp_processor_id(), __FUNCTION__, __LINE__, dev->name);
    dev->open               = ifx_eth_open;
    dev->stop               = ifx_eth_close;
    dev->hard_start_xmit    = ifx_start_xmit;
    dev->do_ioctl           = ifx_eth_ioctl;
    dev->get_stats          = ifx_get_stats;
    dev->change_mtu         = ifx_change_mtu;
    dev->set_mac_address    = ifx_set_mac_address;
    dev->tx_timeout         = ifx_tx_timeout;
    dev->watchdog_timeo     = IFX_TX_TIMEOUT;
    dev->set_rx_mode        = ifx_set_rx_mode;

    SET_ETHTOOL_OPS(dev, &ifx_ethtool_ops);
    //SET_MODULE_OWNER(dev);
    //
    ifx_set_mac_address (dev, NULL);

    net_dev_number = get_network_dev_num(dev);
    phy_nr   = get_phy_nr_from_network_index(net_dev_number);
    phy_addr = get_mdio_addr_from_phy_nr(phy_nr);

    switch(phy_nr) {
        case 0:
            /*--- printk(KERN_ERR "[%s] set automode for speed and link detect for mii %d.\n", __FUNCTION__, 0); ---*/
            i  = SW_READ_REG32(MAC_0_CTRL_0);
            i &= ~(MAC_CTRL_0_FCON_MASK | MAC_CTRL_0_FDUP_MASK | MAC_CTRL_0_GMII_MASK);
            i |=  (MAC_CTRL_0_FCON_AUTO | MAC_CTRL_0_FDUP_AUTO | MAC_CTRL_0_GMII_AUTO);
            SW_WRITE_REG32( i, MAC_0_CTRL_0);
            i  = SW_READ_REG32(MII_CFG_0_REG);
            i &= ~(MII_CFG_MIIRATE_MASK);
            i |=  (MII_CFG_MIIRATE_AUTO);
            SW_WRITE_REG32( i, MII_CFG_0_REG );
            break;

        case 1:
            /*--- printk(KERN_ERR "[%s] set automode for speed and link detect for mii %d.\n", __FUNCTION__, 1); ---*/
            i  = SW_READ_REG32(MAC_1_CTRL_0);
            i &= ~(MAC_CTRL_0_FCON_MASK | MAC_CTRL_0_FDUP_MASK | MAC_CTRL_0_GMII_MASK);
            i |=  (MAC_CTRL_0_FCON_AUTO | MAC_CTRL_0_FDUP_AUTO | MAC_CTRL_0_GMII_AUTO);
            SW_WRITE_REG32( i, MAC_1_CTRL_0);
            i  = SW_READ_REG32(MII_CFG_1_REG);
            i &= ~(MII_CFG_MIIRATE_MASK);
            i |=  (MII_CFG_MIIRATE_AUTO);
            SW_WRITE_REG32( i, MII_CFG_1_REG );
            break;

        case 2:
            /*--- printk(KERN_ERR "[%s] set automode for speed and link detect for mii %d.\n", __FUNCTION__, 2); ---*/
            i  = SW_READ_REG32(MAC_2_CTRL_0);
            i &= ~(MAC_CTRL_0_FCON_MASK | MAC_CTRL_0_FDUP_MASK | MAC_CTRL_0_GMII_MASK);
            i |=  (MAC_CTRL_0_FCON_AUTO | MAC_CTRL_0_FDUP_AUTO | MAC_CTRL_0_GMII_AUTO);
            SW_WRITE_REG32( i, MAC_2_CTRL_0);
            i  = SW_READ_REG32(MII_CFG_2_REG);
            i &= ~(MII_CFG_MIIRATE_MASK);
            i |=  (MII_CFG_MIIRATE_AUTO);
            SW_WRITE_REG32( i, MII_CFG_2_REG );
            break;

        case 3:
            /*--- printk(KERN_ERR "[%s] set automode for speed and link detect for mii %d.\n", __FUNCTION__, 4); ---*/
            i  = SW_READ_REG32(MAC_4_CTRL_0);
            i &= ~(MAC_CTRL_0_FCON_MASK | MAC_CTRL_0_FDUP_MASK | MAC_CTRL_0_GMII_MASK);
            i |=  (MAC_CTRL_0_FCON_AUTO | MAC_CTRL_0_FDUP_AUTO | MAC_CTRL_0_GMII_AUTO);
            SW_WRITE_REG32( i, MAC_4_CTRL_0);
            i  = SW_READ_REG32(MII_CFG_4_REG);
            i &= ~(MII_CFG_MIIRATE_MASK);
            i |=  (MII_CFG_MIIRATE_AUTO);
            SW_WRITE_REG32( i, MII_CFG_4_REG );
            break;

        default:
            return -ENXIO;
    }


    return 0;
}

/** Driver version info */
static inline int eth_drv_ver(char *buf)
{
    return sprintf(buf, "IFX 7 Port Eth driver, version %s,(c)2009 Infineon Technologies AG\n", version);
}

#if defined (SNMP_COUNTERS_DEBUG)
static int stricmp(const char *p1, const char *p2)
{
    int c1, c2;

    while ( *p1 && *p2 ) {
        c1 = *p1 >= 'A' && *p1 <= 'Z' ? *p1 + 'a' - 'A' : *p1;
        c2 = *p2 >= 'A' && *p2 <= 'Z' ? *p2 + 'a' - 'A' : *p2;
        if ( (c1 -= c2) )
            return c1;
        p1++;
        p2++;
    }
    return *p1 - *p2;
}

#define RMON_COUNT_SIZE         64

static unsigned int g_rmon_counter[7][RMON_COUNT_SIZE];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void clear_rmon_counter(int port) {
    int i;
    unsigned int  val0=0, val1=0, val2=0, val3=0, data=0;

    for(i=0;i<RMON_COUNT_SIZE;i++) {
        SW_WRITE_REG32(i, ETHSW_BM_RAM_ADDR_REG);
        SW_WRITE_REG32((0x8000| port), ETHSW_BM_RAM_CTRL_REG);
        while(  (SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & 0x8000) == 1  ) {
            ;
        }
        val3 = SW_READ_REG32(ETHSW_BM_RAM_VAL_3_REG);
        val2 = SW_READ_REG32(ETHSW_BM_RAM_VAL_2_REG);
        val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
        val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
        data = (val1 << 16) | (val0);
        g_rmon_counter[port][i] = data;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int print_rmon_counter(int  port) {
    int i;
    unsigned int  val0=0, val1=0, val2=0, val3=0, data=0;
    printk("RMON counter for Port: %d\n",port);
    for(i=0;i<RMON_COUNT_SIZE;i++) {
        SW_WRITE_REG32(i, ETHSW_BM_RAM_ADDR_REG);
        SW_WRITE_REG32((0x8000| port), ETHSW_BM_RAM_CTRL_REG);
        while(  (SW_READ_REG32(ETHSW_BM_RAM_CTRL_REG) & 0x8000) == 1  ) {
            ;
        }
        val3 = SW_READ_REG32(ETHSW_BM_RAM_VAL_3_REG);
        val2 = SW_READ_REG32(ETHSW_BM_RAM_VAL_2_REG);
        val0 = SW_READ_REG32(ETHSW_BM_RAM_VAL_0_REG);
        val1 = SW_READ_REG32(ETHSW_BM_RAM_VAL_1_REG);
        data = (val1 << 16) | (val0);
        data -= g_rmon_counter[port][i];
        switch(i) {
            case 0x1F :
                printk("Receive Frame Count                    :0x%08x\n", data);
                break;
            case 0x23 :
                printk("Receive Unicast Frame Count            :0x%08x\n",data);
                break;
            case 0x22 :
                printk("Receive Multicast Frame Count          :0x%08x\n",data);
                break;
            case 0x21 :
                printk("Receive CRC errors Count               :0x%08x\n",data);
                break;
            case 0x1D :
                printk("Receive Undersize good Count           :0x%08x\n",data);
                break;
            case 0x1E :
                printk("Receive Undersize bad Count            :0x%08x\n",data);
                break;
            case 0x1B :
                printk("Receive Oversize good Count            :0x%08x\n",data);
                break;
            case 0x1C :
                printk("Receive Oversize bad Count             :0x%08x\n",data);
                break;
            case 0x20 :
                printk("Receive Pause good Count               :0x%08x\n",data);
                break;
            case 0x1A :
                printk("Receive Alignment errors Count         :0x%08x\n",data);
                break;
            case 0x12 :
                printk("Receive size 64Bytes Frame Count       :0x%08x\n",data);
                break;
            case 0x13 :
                printk("Receive size 65-127Bytes Frame Count   :0x%08x\n",data);
                break;
            case 0x14 :
                printk("Receive size 128-255Bytes Frame Count  :0x%08x\n",data);
                break;
            case 0x15 :
                printk("Receive size 256-511Bytes Frame Count  :0x%08x\n",data);
                break;
            case 0x16 :
                printk("Receive size 512-1023Bytes Frame Count :%08x\n",data);
                break;
            case 0x17 :
                printk("Receive size >1024Bytes Frame Count    :%08x\n",data);
                break;
            case 0x18 :
                printk("Receive Discard (Tail-Drop) frame Count:0x%08x\n",data);
                break;
            case 0x19 :
                printk("Receive Drop ( Filter) frame Count     :0x%08x\n",data);
                break;
            case 0x24 :
                printk("Receive Good Byte Count (Low)          :%08x\n",data);
                break;
            case 0x25 :
                printk("Receive Good Byte Count(High)          :%08x\n",data);
                break;
            case 0x26 :
                printk("Receive Bad Byte Count (Low)           :%08x\n",data);
                break;
            case 0x27 :
                printk("Receive Bad Byte Count(High)           :%08x\n",data);
                break;
            case 0x11 :
                printk("Receive Discard (Acive Congestion Management) frame Count:%08x\n",data);
                break;
            case 0x0C :
                printk("Transmit Frame Count                        :%08x\n",data);
                break;
            case 0x06 :
                printk("Transmit Unicast Frame Count                :%08x\n",data);
                break;
            case 0x07 :
                printk("Transmit Multicast Frame Count              :%08x\n",data);
                break;
            case 0x00 :
                printk("Transmit size 64Bytes Frame Count           :%08x\n",data);
                break;
            case 0x01 :
                printk("Transmit size 65-127Bytes Frame Count       :%08x\n",data);
                break;
            case 0x02 :
                printk("Transmit size 128-255Bytes Frame Count      :%08x\n",data);
                break;
            case 0x03 :
                printk("Transmit size 256-511Bytes Frame Count      :%08x\n",data);
                break;
            case 0x04 :
                printk("Transmit size 512-1023Bytes Frame Count     :%08x\n",data);
                break;
            case 0x05 :
                printk("Transmit size >1024Bytes Frame Count        :%08x\n",data);
                break;
            case 0x08 :
                printk("Transmit Single Collision Count             :%08x\n",data);
                break;
            case 0x09 :
                printk("Transmit Multiple Collision Count           :%08x\n",data);
                break;
            case 0x0A :
                printk("Transmit Late Collision Count               :%08x\n",data);
                break;
            case 0x0B :
                printk("Transmit Excessive Collision Count          :%08x\n",data);
                break;
            case 0x0D :
                printk("Transmit Pause Frame Count                  :%08x\n",data);
                break;
            case 0x10 :
                printk("Transmit Dropped Frame Count                :%08x\n",data);
                break;
            case 0x0E :
                printk("Transmit Good Byte Count (Low)              :%08x\n",data);
                break;
            case 0x0F :
                printk("Transmit Good Byte Count(High)              :%08x\n",data);
                break;
            }
        }
        return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int get_token(char **p1, char **p2, int *len, int *colon) {
    int tlen = 0;
    while ( *len && !((**p1 >= 'A' && **p1 <= 'Z')
            || (**p1 >= 'a' && **p1<= 'z')
            || (**p1 >= '0' && **p1<= '9')) ) {
        (*p1)++;
        (*len)--;
    }
    if ( !*len )
        return 0;
    if ( *colon ) {
        *colon = 0;
        *p2 = *p1;
        while ( *len && **p2 > ' ' && **p2 != ',' ) {
            if ( **p2 == ':' ) {
                *colon = 1;
                break;
            }
            (*p2)++;
            (*len)--;
            tlen++;
        }
        **p2 = 0;
    } else {
        *p2 = *p1;
        while ( *len && **p2 > ' ' && **p2 != ',' ) {
            (*p2)++;
            (*len)--;
            tlen++;
        }
        **p2 = 0;
    }
    return tlen;
}

struct semaphore ifx_7port_eth_sema = __SEMAPHORE_INITIALIZER(ifx_7port_eth_sema, 1);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int get_number(char **p, int *len, int is_hex) {
    int ret = 0;
    int n = 0;

    while (((*p)[0] == '=' || (*p)[0] == ' ') && ( len )){
        (*p)++;
        (*len)--;
    }

    if ( (*p)[0] == '0' && (*p)[1] == 'x' )
    {
        is_hex = 1;
        (*p) += 2;
        (*len) -= 2;
    }

    if ( is_hex )
    {
        while ( *len && ((**p >= '0' && **p <= '9') || (**p >= 'a' && **p <= 'f') || (**p >= 'A' && **p <= 'F')) )
        {
            if ( **p >= '0' && **p <= '9' )
                n = **p - '0';
            else if ( **p >= 'a' && **p <= 'f' )
               n = **p - 'a' + 10;
            else if ( **p >= 'A' && **p <= 'F' )
                n = **p - 'A' + 10;
            ret = (ret << 4) | n;
            (*p)++;
            (*len)--;
        }
    }
    else
    {
        while ( *len && **p >= '0' && **p <= '9' )
        {
            n = **p - '0';
            ret = ret * 10 + n;
            (*p)++;
            (*len)--;
        }
    }

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int proc_phy_dump(char *page, char **start, off_t off, int count, int *eof, void *data) {
    int len = 0;
    int reg_offset;
    int phy_nr;
    for (phy_nr = 0; phy_nr < 4; phy_nr++){
        int mdio_addr = get_mdio_addr_from_phy_nr(phy_nr);
        len += sprintf(page + off + len, "----------------------------------------\n");
        len += sprintf(page + off + len, "dumping regs for phy %d [mdio:%#x]\n",phy_nr, mdio_addr); 
        for (reg_offset = 0; reg_offset < 0x20; reg_offset++){
            len += sprintf(page + off + len, "    reg[%#x]: %#x\n",reg_offset, vr9_read_mdio_sched(mdio_addr, reg_offset) ); 
        }
    }
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int proc_read_h3(char *page, char **start, off_t off, int count, int *eof, void *data)
{
    int len = 0;

    len += sprintf(page + off + len, "   resv_7_3               = %#x\n", default_hdr.resv_7_3     ); 
    len += sprintf(page + off + len, "   SPID                   = %#x\n", default_hdr.SPID         ); 
    len += sprintf(page + off + len, "   CRCGEN_DIS             = %#x\n", default_hdr.CRCGEN_DIS   ); 
    len += sprintf(page + off + len, "   resv_14_11             = %#x\n", default_hdr.resv_14_11   ); 
    len += sprintf(page + off + len, "   DPID                   = %#x\n", default_hdr.DPID         ); 
    len += sprintf(page + off + len, "   Port_Map_EN            = %#x\n", default_hdr.Port_Map_EN  ); 
    len += sprintf(page + off + len, "   Port_Map_Sel           = %#x\n", default_hdr.Port_Map_Sel ); 
    len += sprintf(page + off + len, "   LRN_DIS                = %#x\n", default_hdr.LRN_DIS      ); 
    len += sprintf(page + off + len, "   CLASS_EN               = %#x\n", default_hdr.CLASS_EN     ); 
    len += sprintf(page + off + len, "   Ig_Tr_CLASS            = %#x\n", default_hdr.Ig_Tr_CLASS  ); 
    len += sprintf(page + off + len, "   resv_31                = %#x\n", default_hdr.resv_31      ); 
    len += sprintf(page + off + len, "   Dest_Port_Map          = %#x\n", default_hdr.Dest_Port_Map); 
    len += sprintf(page + off + len, "   DPID_EN                = %#x\n", default_hdr.DPID_EN      ); 

    *eof = 1;

    return len;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static const char *hdr_names[] = {
   "resv_7_3", "SPID", "CRCGEN_DIS", "resv_14_11", "DPID", "Port_Map_EN", 
   "Port_Map_Sel", "LRN_DIS", "CLASS_EN", "Ig_Tr_CLASS",  "resv_31",  "Dest_Port_Map", "DPID_EN"};

static int proc_write_h3(struct file *file, const char *buf, unsigned long count, void *data) {
    static char local_buf[2048];
    int len;
    char *s;

    len = sizeof(local_buf) < count ? sizeof(local_buf) - 1 : count;
    len = len - copy_from_user(local_buf, buf, len);
    local_buf[len] = 0;
    s = local_buf;

    if ( strncmp(s, hdr_names[0] , sizeof(hdr_names[0])) == 0 ) {
        s += sizeof(hdr_names[0]);
        len -=sizeof(hdr_names[0]); 
        default_hdr.resv_7_3 = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[1] , sizeof(hdr_names[1])) == 0 ) {
        s += sizeof(hdr_names[1]);
        len -=sizeof(hdr_names[1]); 
        default_hdr.SPID = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[2] , sizeof(hdr_names[2])) == 0 ) {
        s += sizeof(hdr_names[2]);
        len -=sizeof(hdr_names[2]); 
        default_hdr.CRCGEN_DIS = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[3] , sizeof(hdr_names[3])) == 0 ) {
        s += sizeof(hdr_names[3]);
        len -=sizeof(hdr_names[3]); 
        default_hdr.resv_14_11 = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[5] , sizeof(hdr_names[5])) == 0 ) {
        s += sizeof(hdr_names[5]);
        len -=sizeof(hdr_names[5]); 
        default_hdr.Port_Map_EN = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[6] , sizeof(hdr_names[6])) == 0 ) {
        s += sizeof(hdr_names[6]);
        len -=sizeof(hdr_names[6]); 
        default_hdr.Port_Map_Sel = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[7] , sizeof(hdr_names[7])) == 0 ) {
        s += sizeof(hdr_names[7]);
        len -=sizeof(hdr_names[7]); 
        default_hdr.LRN_DIS = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[8] , sizeof(hdr_names[8])) == 0 ) {
        s += sizeof(hdr_names[8]);
        len -=sizeof(hdr_names[8]); 
        default_hdr.CLASS_EN = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[9] , sizeof(hdr_names[9])) == 0 ) {
        s += sizeof(hdr_names[9]);
        len -=sizeof(hdr_names[9]); 
        default_hdr.Ig_Tr_CLASS = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[10] , sizeof(hdr_names[10])) == 0 ) {
        s += sizeof(hdr_names[10]);
        len -=sizeof(hdr_names[10]); 
        default_hdr.resv_31 = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[11] , sizeof(hdr_names[11])) == 0 ) {
        s += sizeof(hdr_names[11]);
        len -=sizeof(hdr_names[11]); 
        default_hdr.Dest_Port_Map = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[12] , sizeof(hdr_names[12])) == 0 ) {
        s += sizeof(hdr_names[12]);
        len -=sizeof(hdr_names[12]); 
        default_hdr.DPID_EN = get_number(&s, &len, 0);

    } else if ( strncmp(s, hdr_names[4] , sizeof(hdr_names[4])) == 0 ) {
        s += sizeof(hdr_names[4]);
        len -=sizeof(hdr_names[4]); 
        default_hdr.DPID = get_number(&s, &len, 0);

    } else {
        printk(KERN_ERR "unknown command\n");
    }
    return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int proc_read_rmon(struct file *file, const char *buf, unsigned long count, void *data) {
    static char local_buf[2048];
    int len, colon = 0, port = -1;
    char *p1, *p2;

    down(&ifx_7port_eth_sema);
    len = sizeof(local_buf) < count ? sizeof(local_buf) - 1 : count;
    len = len - copy_from_user(local_buf, buf, len);
    local_buf[len] = 0;
    p1 = local_buf;
    while ( get_token(&p1, &p2, &len, &colon) ) {
        if ( stricmp(p1, "p0") == 0 ) {
            port= 0;
        } else if ( stricmp(p1, "p1") == 0 ) {
            port= 1;
        } else if ( stricmp(p1, "p2") == 0 ) {
            port= 2;
        } else if ( stricmp(p1, "p3") == 0 ) {
            port= 3;
        } else if ( stricmp(p1, "p4") == 0 ) {
            port= 4;
        } else if ( stricmp(p1, "p5") == 0 ) {
            port= 5;
        } else if ( stricmp(p1, "p6") == 0 ) {
            port= 6;
        } else if ( stricmp(p1, "clear") == 0 || stricmp(p1, "clean") == 0 ) {
            int i;

            for ( i = 0; i < 7; i++ )
                clear_rmon_counter(i);
            break;
        } else if ( stricmp(p1, "help") == 0 || strcmp(p1, "?") == 0 ) {
            printk("echo px[x:0~6] > /proc/driver/ifx_7port_sw/read_rmon_counters\n");
            printk("echo clean > /proc/driver/ifx_7port_sw/read_rmon_counters\n");
            break;
        }
        p1 = p2;
    }
    
    if (port >= 0 || port <= 6)
        print_rmon_counter(port);

    up(&ifx_7port_eth_sema);
    return count;
}
#endif /*SNMP_COUNTERS_DEBUG*/

/** Displays the version of ETH module via proc file */
static int eth_proc_version(IFX_char_t *buf, IFX_char_t **start, off_t offset,
                         int count, int *eof, void *data)
{
    int len = 0;
    /* No sanity check cos length is smaller than one page */
    len += eth_drv_ver(buf + len);
    *eof = 1;
    return len;
}

/** create proc for debug  info, ifx_eth_module_init */
static int eth_proc_create(void)
{
    /* procfs */
    g_ifx_eth_proc_dir = proc_mkdir("driver/ifx_7port_sw",NULL);
    if (g_ifx_eth_proc_dir == NULL) {
        printk(KERN_ERR "%s: Create proc directory (/driver/ifx_7port_sw) failed!!!\n", __func__);
        return IFX_ERROR;
    }
    create_proc_read_entry("version", 0, g_ifx_eth_proc_dir, eth_proc_version,  NULL);
#if defined (SNMP_COUNTERS_DEBUG)
    {
        struct proc_dir_entry *res;
        res = create_proc_entry("read_rmon_counters", 0, g_ifx_eth_proc_dir );
        if ( res ) {
            res->read_proc  = NULL;
            res->write_proc = proc_read_rmon;
        }
    }
#endif /* SNMP_COUNTERS_DEBUG */
    {
        struct proc_dir_entry *res;
        res = create_proc_entry("setup_h3", 0, g_ifx_eth_proc_dir );
        if ( res ) {
            res->read_proc  = proc_read_h3;
            res->write_proc = proc_write_h3;
        }
    }
    {
        struct proc_dir_entry *res;
        res = create_proc_entry("dump_phy_regs", 0, g_ifx_eth_proc_dir );
        if ( res ) {
            res->read_proc  = proc_phy_dump;
            res->write_proc = NULL;
        }
    }
    return IFX_SUCCESS;
}

/** remove of the proc entries, ifx_eth_module_exit */
static void eth_proc_delete(void)
{

    remove_proc_entry("version", g_ifx_eth_proc_dir);
#if defined (SNMP_COUNTERS_DEBUG)
    remove_proc_entry("read_rmon_counters", g_ifx_eth_proc_dir);
#endif
    remove_proc_entry("driver/ifx_7port_sw",  NULL);
}

/*------------------------------------------------------------------------------------------*\
 * Initilization  Ethernet module
\*------------------------------------------------------------------------------------------*/
int ifx_eth_module_init (void) {
    int  err;
    unsigned int  phy_nr,  net_dev_number;
    unsigned int reg;
    char ver_str[128] = {0};
    IFX_switch_priv_t* priv;
    IFX_ETHSW_portCfg_t Par;
    g_dma_pmac = 0;

    printk("[%s] support %d network devices\n", __FUNCTION__, NUM_ETH_INF );
    
    for (phy_nr = 0; phy_nr < NUM_ETH_INF ; phy_nr++) {
        unsigned int mii_nr   = get_mii_nr_from_phy_nr(phy_nr);
        ifx_control_mac(mii_nr, 0);  /*--- mac abschalten bevor wir das Netzwerk device erzeugen ---*/
    }

     /** Register with DM core driver */
    init_gpio();
    dma_setup_init();
     /* HW init of the Switch */
    for (phy_nr = 0; phy_nr < NUM_ETH_INF ; phy_nr++) {
        reset_phys(phy_nr);
    }

    vr9_7port_sw_hw_init();
    init_virt_phy_irq_workqueue();

    for (net_dev_number = 0; net_dev_number < NUM_ETH_INF ; net_dev_number++) {
        unsigned int phy_nr   = get_phy_nr_from_network_index(net_dev_number);
        unsigned int mii_nr   = get_mii_nr_from_phy_nr(phy_nr);
        ifx_eth_dev[net_dev_number] = alloc_etherdev(sizeof(IFX_switch_priv_t));
        if (!ifx_eth_dev[net_dev_number]) {
            printk(KERN_ERR "%s[%d]: no memory for ifx_eth_dev!!!\n", __func__,__LINE__);
            err = -ENOMEM;
            goto err_out_free_res;
        }
        ifx_eth_dev[net_dev_number]->init = switch_init_port;
        ifx_eth_dev[net_dev_number]->hard_header_len += 48;
        ifx_eth_dev[net_dev_number]->needed_headroom  = 48;
        /*--- ifx_eth_dev[net_dev_number]->features = NETIF_F_NO_CSUM; ---*/
        ifx_eth_dev[net_dev_number]->features = 0;
        /*--- ifx_eth_dev[net_dev_number]->features |= NETIF_F_GSO_SOFTWARE; ---*/
        /*--- ifx_eth_dev[net_dev_number]->features |= NETIF_F_GSO_ROBUST; ---*/
        /*--- ifx_eth_dev[net_dev_number]->features |= NETIF_F_SG; ---*/
        /*--- ifx_eth_dev[net_dev_number]->features |= NETIF_F_HIGHDMA; ---*/
        /*--- ifx_eth_dev[net_dev_number]->features |= NETIF_F_FRAGLIST; ---*/
        printk(KERN_ERR "[%s] network device '%s' has feature mask 0x%08x\n", __FUNCTION__, ifx_eth_dev[net_dev_number]->name, ifx_eth_dev[net_dev_number]->features);

        priv                 = netdev_priv(ifx_eth_dev[net_dev_number]);
        priv->owner          = ifx_eth_dev[net_dev_number];
        priv->phy_addr       = get_mdio_addr_from_phy_nr(phy_nr);
        priv->dev_index      = net_dev_number;

        /* By default, advertise supported  speed/duplex settings. */
        priv->flags |= (IFX_FLAG_ADV_10HALF
                | IFX_FLAG_ADV_10FULL
                | IFX_FLAG_ADV_100HALF
                | IFX_FLAG_ADV_100FULL
                /*--- | IFX_FLAG_ADV_1000HALF ---*/
                | IFX_FLAG_ADV_1000FULL
                );


        switch(phy_nr) {
            case 0:
            case 1:
                break;
            case 2:
            case 3:
                priv->flags |= IFX_FLAG_INTERNAL_PHY;
                break;
        }
        
        /*--- Init Phys Setup MDIO Setup needed for PHY-FW >= 0x20c ---*/ 
        phy_init_port(ifx_eth_dev[net_dev_number]);

        /* By default, auto-negotiate PAUSE. */
        priv->flags |= IFX_FLAG_PAUSE_AUTO;
        spin_lock_init(&priv->lock);
        memset(&priv->napi, 0, sizeof(priv->napi));
        ifx_control_mac(mii_nr, 0);  /*--- mac abschalten bevor wir das Netzwerk device erzeugen ---*/
        netif_napi_add(ifx_eth_dev[net_dev_number], &priv->napi, switch_poll, 64);
        if ( (err = register_netdev(ifx_eth_dev[net_dev_number]))) {
            printk(KERN_ERR "%s[%d]: Register with network device failed!!!\n", __func__,__LINE__);
            goto err_out_free_res;
        }
        /*--- napi_enable(&priv->napi); ---*/

        /*----------------------------------------------------------------------------------*\
         * Port konfigurieren
         \*----------------------------------------------------------------------------------*/
        memset(&Par, 0, sizeof(Par));
        Par.nPortId   = mii_nr;
        Par.eEnable = 1;
        Par.nLearningLimit = 0xFF;
        Par.bAging = 0;
        Par.bUnicastUnknownDrop = 0;
        Par.bMulticastUnknownDrop = 0;
        Par.bLearningLimitAction = 1; /* Forward frames */
        Par.eFlowCtrl = IFX_ETHSW_FLOW_AUTO;
        /*--- Par.ePortMonitor = IFX_ETHSW_PORT_MONITOR_RX; ---*/
        IFX_FLOW_PortCfgSet(NULL, &Par);
        ifx_print_port_config(&Par, __FUNCTION__);

        ifx_eth_dev_check_link_status(phy_nr);
        printk(KERN_ERR "[%s]: Network device '%s' registered\n", __FUNCTION__, ifx_eth_dev[net_dev_number]->name);
    }

    reg = SW_READ_REG32(PMAC_HD_CTL_REG );
    reg &= ~PMAC_HD_CTL_RXSH;
    SW_WRITE_REG32(reg, PMAC_HD_CTL_REG );

    if (reg  & PMAC_HD_CTL_RXSH ) {
        printk(KERN_ERR "[%s] enable g_dma_pmac \n", __FUNCTION__);
        g_dma_pmac = 1;
    } else {
        printk(KERN_ERR "[%s] disabled g_dma_pmac \n", __FUNCTION__);
    }

    /*----------------------------------------------------------------------------------*\
     * CPU Port konfigurieren
    \*----------------------------------------------------------------------------------*/
    printk("[%s] config cpu port...\n", __FUNCTION__);

    memset(&Par, 0, sizeof(Par));
    Par.nPortId   = 6;
    Par.eEnable = 1;
    Par.nLearningLimit = 0xFF;
    Par.bAging = 0;
    Par.bUnicastUnknownDrop = 0;
    Par.bMulticastUnknownDrop = 0;
    Par.eFlowCtrl = IFX_ETHSW_FLOW_AUTO;
    Par.ePortMonitor = IFX_ETHSW_PORT_MONITOR_NONE;
    Par.bLearningLimitAction = 1; /* Forward frames */
    IFX_FLOW_PortCfgSet(NULL, &Par);
    ifx_print_port_config(&Par, __FUNCTION__);

    /*--- *((volatile unsigned int *)(0xbe108000 + (4 * 0x453))) = 1 << 6; ---*/


    if (eth_proc_create() == IFX_ERROR )
        goto err_out_free_res;
 /* Print the driver version info */
    eth_drv_ver(ver_str);
    printk(KERN_INFO "%s", ver_str);

    return  0;

err_out_free_res:
/*Unregister with DMA core driver */
    dma_setup_uninit();
    /* unregister the network devices */
    for (net_dev_number = 0; net_dev_number < NUM_ETH_INF ; net_dev_number++) {
        if(ifx_eth_dev[net_dev_number])
            free_netdev(ifx_eth_dev[net_dev_number]);
    }

    return err;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void  ifx_eth_module_exit (void) {
    int net_dev_number;

    /*Unregister with DMA core driver */
    dma_setup_uninit();
    /* unregister the network devices */
    for (net_dev_number = 0; net_dev_number < NUM_ETH_INF ; net_dev_number++) {
        unregister_netdev(ifx_eth_dev[net_dev_number]);
        free_netdev(ifx_eth_dev[net_dev_number]);
    }
    /** remove of the proc entries */
    eth_proc_delete();
}

module_init(ifx_eth_module_init);
module_exit(ifx_eth_module_exit);

MODULE_AUTHOR("Reddy Mallikarjuna");
MODULE_DESCRIPTION("IFX ethernet driver (Supported VR9)");
MODULE_LICENSE("GPL");
MODULE_VERSION(IFX_DRV_MODULE_VERSION);

