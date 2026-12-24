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
#include <asm/delay.h>
#include <linux/init.h>
#include <asm/uaccess.h>
#include <asm/io.h>
#include <asm/irq.h>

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
cpu_egress_pkt_header_t eg_pkt_hdr; 
cpu_ingress_pkt_header_t ig_pkt_hdr;
static int g_pmac_dma,g_dma_pmac;
/* /proc file to debug */
#define SNMP_COUNTERS_DEBUG
//#undef SNMP_COUNTERS_DEBUG
struct proc_dir_entry* g_ifx_eth_proc_dir;
/** Start the  network device interface queue */
static int ifx_eth_open(struct net_device *dev);
/** Stop the  network device interface queue */
static int ifx_eth_close(struct net_device *dev);
/** Transmit packet from Tx Queue to MAC */
static int ifx_start_xmit (struct sk_buff *skb, struct net_device *dev);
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

/** Get the driver information, used by ethtool_ops  */
static void ifx_get_drvinfo (struct net_device *dev, struct ethtool_drvinfo *info)
{
    /* driver driver short name (Max 32 characters) */
    strcpy (info->driver, IFX_DRV_MODULE_NAME);
    /* driver version (Max 32 characters) */
    strcpy (info->version, IFX_DRV_MODULE_VERSION);
}

/** Get the network device interfcae number */
static int get_network_dev_num(struct net_device *dev)
{
    int dev_index = ( (!strcmp(dev->name, "eth0")) ? 0 : (!strcmp(dev->name, "eth1") ) ? 1 : \
    (!strcmp(dev->name, "eth2")) ? 2: (!strcmp(dev->name, "eth3"))? 3: \
    (!strcmp(dev->name, "eth4"))? 4: (!strcmp(dev->name, "eth5"))? 5: IFX_ERROR);
    return dev_index;
}

/** Get the network device settings  */
static int ifx_get_settings(struct net_device *dev, struct ethtool_cmd *cmd)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int  port_status;
    int dev_index = get_network_dev_num(dev);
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
                    SUPPORTED_1000baseT_Half |      \
                    SUPPORTED_1000baseT_Full |      \
                    SUPPORTED_MII);    
    
    cmd->advertising = 0;
    if (priv->flags & IFX_FLAG_ADV_10HALF)
        cmd->advertising |= ADVERTISED_10baseT_Half;
    if (priv->flags & IFX_FLAG_ADV_10FULL)
        cmd->advertising |= ADVERTISED_10baseT_Full;
    if (priv->flags & IFX_FLAG_ADV_100HALF)
        cmd->advertising |= ADVERTISED_100baseT_Half;
    if (priv->flags & IFX_FLAG_ADV_100FULL)
        cmd->advertising |= ADVERTISED_100baseT_Full;
    
    if (priv->flags & IFX_FLAG_ADV_1000HALF)
        cmd->advertising |= ADVERTISED_1000baseT_Half;
    if (priv->flags & IFX_FLAG_ADV_1000FULL)
        cmd->advertising |= ADVERTISED_1000baseT_Full;
        
    cmd->advertising |= ADVERTISED_Pause | ADVERTISED_Asym_Pause;
    
    port_status = SW_READ_REG32(MDIO_STAT_0_REG + (dev_index * 4));
    
    switch ( MDIO_STAT_SPEED(port_status)) {
        case 0:
            priv->current_speed=SPEED_10;
            break;
        case 1:
            priv->current_speed=SPEED_100;
            break;
        case 2:
            priv->current_speed=SPEED_1000;
            break;
        default: /* should not be here */
            printk(KERN_ERR "%s[%d]: Port status error(%d)!!!\n", __func__,__LINE__,port_status);
    }
    cmd->speed = priv->current_speed;
    if ( port_status & MDIO_STAT_FDUP )
        priv->full_duplex=DUPLEX_FULL;
    else
        priv->full_duplex=DUPLEX_HALF;
    cmd->duplex = priv->full_duplex;
    
    if ( port_status & MDIO_STAT_LSTAT)
        cmd->reserved[0]    = 0x1;  /*link up bit:0*/
    else
        cmd->reserved[0]    = 0x0;  /*link down */
        
    if (port_status & MDIO_STAT_RXPAUEN )
        cmd->reserved[0]    |= 0x2; /*flow control enable Bit1:1*/
    else
        cmd->reserved[0]    |= 0x0; /*flow control disable*/
    /* TODO*/
    cmd->phy_address = dev_index;
    
    cmd->port = PORT_MII;
    cmd->transceiver = (priv->flags & IFX_FLAG_INTERNAL_PHY) ? XCVR_INTERNAL : XCVR_EXTERNAL;
    return 0;
}

/** Set the network device settings */
static int ifx_set_settings(struct net_device *dev, struct ethtool_cmd *cmd)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);
    unsigned int  phy_reg;
    int dev_index = get_network_dev_num(dev);
    if (dev_index == -1 ) {
        /* should not be here*/
        printk(KERN_ERR "%s[%d]: Dev index error(%d)!!!\n", __func__,__LINE__,dev_index);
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
        phy_reg = SW_READ_REG32(PHY_ADDR_0 - (dev_index * 4));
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
        SW_WRITE_REG32(phy_reg, (PHY_ADDR_0 - (dev_index * 4)) );
    }
    spin_unlock_irq(&priv->lock);
    return 0;
}

/** Reset the device */
static int ifx_nway_reset(struct net_device *dev)
{
     /*TODO*/
    return 0;
}

/** Structure of the ether tool operation  */
static const struct ethtool_ops ifx_ethtool_ops = {
        .get_drvinfo            = ifx_get_drvinfo,
        .get_settings           = ifx_get_settings,
        .set_settings           = ifx_set_settings,
        .nway_reset             = ifx_nway_reset,
        .get_link               = ethtool_op_get_link,
        /*--- .get_perm_addr          = ethtool_op_get_perm_addr, ---*/
};

/* Get the ether addr from u-boot */
static int __init ethaddr_setup(char *line)
{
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

/** Turn On RX DMA channels */
static void enable_dma_channel(void)
{
    struct dma_device_info* dma_dev=g_dma_device;
    int i;
    for(i = 0 ; i < dma_dev->max_rx_chan_num ; i++) {
        if ((dma_dev->rx_chan[i])->control == IFX_DMA_CH_ON)
            dma_dev->rx_chan[i]->open(dma_dev->rx_chan[i]);
    }
}

/** Turn Off RX DMA channels */
static void disable_dma_channel()
{
    struct dma_device_info* dma_dev=g_dma_device;
    int i;
    for (i=0; i<dma_dev->max_rx_chan_num; i++)
        dma_dev->rx_chan[i]->close(dma_dev->rx_chan[i]);
}

static int index=0 ;
/** open the network device interface*/
static int ifx_eth_open(struct net_device *dev)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);

    printk("[%d:%s] '%s'\n", smp_processor_id(), __FUNCTION__, dev->name);
    netif_carrier_on(dev);

    if(netif_carrier_ok(dev)) {
        printk(KERN_ERR "[%s/%d] netif_start_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name);
        netif_start_queue(dev);
        napi_enable(&priv->napi);
    } else {
        printk(KERN_ERR "[%s/%d] netif_stop_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name);
        netif_stop_queue(dev);
        napi_disable(&priv->napi);
    }
    if(index == 0) {
        printk("[%s] '%s' dma_enable\n", __FUNCTION__, dev->name);
        enable_dma_channel();
    }
    index++;

    return IFX_SUCCESS;
}

/** Close the network device interface*/
static int ifx_eth_close(struct net_device *dev)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);
    printk("[%d:%s] '%s'\n", smp_processor_id(), __FUNCTION__, dev->name);
    if(index) index--;
	if(index == 0){
        printk("[%s] '%s' dma_disable\n", __FUNCTION__, dev->name);
	    disable_dma_channel();
	}
    printk(KERN_ERR "[%s/%d] netif_stop_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name);
    netif_carrier_off(dev);
    netif_stop_queue(dev);
    napi_disable(&priv->napi);
    return IFX_SUCCESS;
}

/** Send the packet to netwrok rx queue, used by  switch_hw_receive function */
static void ifx_eth_rx(struct net_device *dev, int len,struct sk_buff* skb)
{
    IFX_switch_priv_t *priv             = netdev_priv(dev);

    /*--- printk("[%d:%s] len = %d\n", smp_processor_id(), __FUNCTION__, len); ---*/

    skb->dev = dev;
    skb->protocol = eth_type_trans(skb, dev);
    /*--- printk(KERN_ERR "[%s/%d] netif_receive_skb called\n", __FUNCTION__, __LINE__); ---*/
    netif_receive_skb(skb);
    priv->stats.rx_packets++;
    priv->stats.rx_bytes+=len;
}

/**
* This function is called in dma intr handler (DMA RCV_INT interrupt).
* This function get the data from the DMA device. 
*   if the packet is valid then it will send to upper layer based on  criteria.
*       The switch CPU port PMAC status header is enabled, then remove the header and 
*           look from which port the packet comes and send to relative network device.
        if PMAC status header is not enabled, then send the packets eth0 interafce
*/
static void switch_hw_receive(struct dma_device_info* dma_dev)
{
    unsigned char* buf=NULL;
    int len=0 ;
    struct sk_buff *skb=NULL;
    struct net_device *dev;

    /*--- printk("[%d:%s] \n", smp_processor_id(), __FUNCTION__); ---*/

    len = dma_device_read(dma_dev, &buf, (void**)&skb);
    if ((len >= 0x600) || (len < 64) ) {
        printk(KERN_ERR "%s[%d]: Packet is too large/small (%d)!!!\n", __func__,__LINE__,len);
        goto rx_err_exit;
    }
    if (skb == NULL  ) {
        printk(KERN_ERR "%s[%d]: Can't restore the Packet !!!\n", __func__,__LINE__);
        goto rx_err_exit;
    }
    /* remove CRC */
    len -= 4;
    if (len > (skb->end -skb->tail)) {
        printk(KERN_ERR "%s[%d]: len:%d end:%p tail:%p Err!!!\n", __func__,__LINE__,(len+4), skb->end, skb->tail);
        goto rx_err_exit;
    }
    if (buf) {
#ifdef DUMP_PACKET
        printk("[%d:%s/%d] rx len:%d\n", smp_processor_id(), __FUNCTION__, __LINE__, len);
        dump_skb(len, (char *)buf);
#endif
    }
    skb_put(skb,len);
    if(g_pmac_dma){
        int sourcePortId;;
        len -= 8;  /*Remove PMAC to DMA header */
        skb_pull(skb,8);
        eg_pkt_hdr = * ((cpu_egress_pkt_header_t *) (buf+2));
        sourcePortId = (eg_pkt_hdr.SLPID) & 0x7 ;
        /*sourcePortId = (eg_pkt_hdr.SPPID) & 0x7 ; */
        if(sourcePortId < NUM_ETH_INF) {
            switch(sourcePortId) {
                case 0:
                    dev = ifx_eth_dev[0];
                    break;
                case 1:
                    dev = ifx_eth_dev[1];
                    break;
                case 2:
                    dev = ifx_eth_dev[2];
                    break;
                case 3:
                    dev = ifx_eth_dev[3];
                    break;
                case 4:
                    dev = ifx_eth_dev[4];
                    break;
                case 5:
                    dev = ifx_eth_dev[5];
                    break;
                default:
                /*printk("%s[%d], SLPID:%d ERROR!!! \n", __FUNCTION__, __LINE__,(eg_pkt_hdr.SLPID) & 0x7);*/
                /*printk("%s[%d], SPPID:%d ERROR!!! \n", __FUNCTION__, __LINE__,(eg_pkt_hdr.SPPID) & 0x7);  */
                goto rx_err_exit;
            }
        } else {
            /*printk("%s[%d], SLPID:%d Packet dropped!!! \n", __FUNCTION__, __LINE__,(eg_pkt_hdr.SLPID) & 0x7);*/
            /*printk("%s[%d], SPPID:%d Packet dropped!!! \n", __FUNCTION__, __LINE__,(eg_pkt_hdr.SPPID) & 0x7); */
            goto rx_err_exit;
        }
    } else
        dev= ifx_eth_dev[0];
  
    skb->dev = dev;
    ifx_eth_rx(dev,len,skb);
    return ;
    
rx_err_exit:
    if (skb)
        dev_kfree_skb_any(skb);
    return ;
}

/* Get the network device stats information */
static struct net_device_stats *ifx_get_stats (struct net_device *dev)
{
    IFX_switch_priv_t *priv = netdev_priv(dev);
    return &priv->stats;
}

/* Trasmit timeout */
static void ifx_tx_timeout(struct net_device *dev)
{
    IFX_switch_priv_t *priv		= netdev_priv(dev);
    struct dma_device_info* dma_dev = g_dma_device;
    int i;
    
    printk(KERN_ERR "%s: transmit timed out, disable the dma channel irq\n", dev->name);

    priv->stats.tx_errors++;

    for (i = 0; i < dma_dev->max_tx_chan_num ; i++) {
        dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
    }
    printk(KERN_ERR "[%s/%d] netif_wake_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name);
    netif_wake_queue(dev);
}

#if 0
/** set mac address, used by ifx_set_mac_address function */
static void __ifx_set_mac_addr (unsigned char *data)
{
    u32 val;
    val  = ((u32) data[2]) << 0;
    val |= ((u32) data[3]) << 8;
    
    SW_WRITE_REG32(val, PMAC_SA1_REG);
    val |= ((u32) data[4]) << 0;
    val |= ((u32) data[5]) << 8;
    SW_WRITE_REG32(val, PMAC_SA2_REG);
    val  = ((u32) data[0]) << 0;
    val |= ((u32) data[1]) << 8;
    SW_WRITE_REG32(val, PMAC_SA3_REG);
}
#endif
/* Set the MAC address */
static int ifx_set_mac_address (struct net_device *dev, void *p)
{
#if 0
    IFX_switch_priv_t *priv		= netdev_priv(dev);
#endif
    struct sockaddr *addr = p;

    if (netif_running(dev))
        return -EBUSY;

    if (!is_valid_ether_addr(addr->sa_data))
        return -EINVAL;

    memcpy(dev->dev_addr, addr->sa_data, dev->addr_len);
#if 0
    /** TODO: is it required to set MAC address in the HW registers?*/
    spin_lock_irq(&priv->lock);
    if (!(dev->flags & IFF_PROMISC)) {
        __ifx_set_mac_addr(dev->dev_addr);
    }
    spin_unlock_irq(&priv->lock);
#endif
    return 0;
}

/** Change the MTU value of the netwrok device interfaces */
static int ifx_change_mtu (struct net_device *dev, int new_mtu)
{
    if(new_mtu < ETH_ZLEN || new_mtu > ETH_DATA_LEN)
        return -EINVAL;
    dev->mtu = new_mtu;
    return 0;
}

/** select the DMA channel numbers, refer dma_setup_init function */
static int ifx_select_tx_chan (struct sk_buff *skb, struct net_device *dev)
{
     int chan_no;
/*TODO: select the channel based on  criteria*/
    int dev_index = (!strcmp(dev->name, "eth0") ? 0 : 1);
    if (dev_index)
        chan_no = 1;
    else
        chan_no = 0;
    return chan_no;
}

/**
* Transmit packet over DMA, which comes from the Tx Queue 
* Note: Tx packet based on the interface queue.
*       if packet comes from eth0, then sendout the packet over Tx DMA channel 0
*       if packet comes from eth1, then sendout the packet over Tx DMA channel 1
* refer the function "ifx_select_tx_chan" selection of dma channels
* if switch CPU port PMAC status header is enabled, then set the status header 
*   based on criteria and push the status header infront of header.
* if head room is not availabe for status header(4-bytes), reallocate the head room 
*   and push status header  infront of the header
*/
static int ifx_start_xmit(struct sk_buff *skb, struct net_device *dev)
{
    IFX_switch_priv_t *priv		= netdev_priv(dev);
    int len , rc = NETDEV_TX_OK;
    char *data;
    struct dma_device_info* dma_dev=g_dma_device;

    len = skb->len < ETH_ZLEN ? ETH_ZLEN : skb->len;
    /*--- printk("[%d:%s] name = %s, len = %u\n", smp_processor_id(), __FUNCTION__, dev->name, len); ---*/
    
    if(g_dma_pmac) {
        memset((void *) &ig_pkt_hdr, 0, sizeof (ig_pkt_hdr));
        /*if DIRECT is set 1, then packet is directly forward to the physical port based on DPID (no learning),
		if DIRECT is set 0, then switch will learn and decide forward the packet to which physical port*/
		
#ifdef CONFIG_SW_ROUTING_MODE
        ig_pkt_hdr.DPID_EN = 1;
#else
        ig_pkt_hdr.DPID_EN = 0;
#endif
        if(!(strcmp(dev->name, "eth0"))) {
            ig_pkt_hdr.SPID= 2;  /*CPU port */
            ig_pkt_hdr.DPID= 0;  /*Packet send through MII0 interface, valid only when DIRECT is set 1 */
        } else if(!(strcmp(dev->name, "eth1"))) {
            ig_pkt_hdr.SPID= 2;  /*CPU port */
            ig_pkt_hdr.DPID= 1; /* Send packet through  MII1 interface, valid only when DIRECT is set 1 */
            /*printk("%s[%d], eth1 \n",__FUNCTION__, __LINE__); */
        } else {
            /*if eth1 interface is not there, then send through eth0 */
            printk("%s[%d], Default eth0 \n",__FUNCTION__, __LINE__);
            ig_pkt_hdr.SPID= 2;
            ig_pkt_hdr.DPID= 0;  /*Packet send through MII0 interface, valid only when DIRECT is set 1 */
        }
        if(skb_headroom(skb)>=4) {
            printk("%s[%d]: [%d] \n",__FUNCTION__,__LINE__,skb_headroom(skb));
            skb_push(skb,4);
            memcpy(skb->data, (void*)&ig_pkt_hdr, 4);
            len+=4;
        } else {
            struct sk_buff *tmp = skb;
            skb = skb_realloc_headroom(tmp, 4);
            if(tmp)
                dev_kfree_skb_any(tmp);
            if (skb ==  NULL) {
                printk("%s skb_realloc_headroom failed\n", __func__);
                return -ENOMEM;
            }
            skb_push(skb, 4);
            memcpy(skb->data, &ig_pkt_hdr, 4);
            len += 4;
        }
    } 
    
    data = skb->data;
    priv->skb = skb;
    dev->trans_start = jiffies;
    /*select the tx channel*/
    dma_dev->current_tx_chan = ifx_select_tx_chan (skb, dev);

    if (dma_device_write(dma_dev, data, len, skb) != len ) {
        if (skb)
            dev_kfree_skb_any(skb);
        priv->stats.tx_errors++;
        priv->stats.tx_dropped++;
  /*      rc = NETDEV_TX_BUSY;  */
    } else {
        priv->stats.tx_packets++;
        priv->stats.tx_bytes+=len;
    }
#ifdef DUMP_PACKET
        printk("[%d:%s/%d] tx len:%d\n", smp_processor_id(), __FUNCTION__, __LINE__, len);
        dump_skb(len, data);
#endif
    return rc;
}

/** Platform specific IOCTL's handler */
static int ifx_eth_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd)
{
  /* TODO*/
    
    return 0;
}

/**
* DMA Pseudo Interrupt handler.
* This function handle the DMA pseudo interrupts to handle the data packets Rx/Tx over DMA channels
* It will handle the following interrupts
*   RCV_INT: DMA receive the packet interrupt,So get from the PPE peripheral
*   TX_BUF_FULL_INT: TX channel descriptors are not availabe, so, stop the transmission 
        and enable the Tx channel interrupt.
*   TRANSMIT_CPT_INT: Tx channel descriptors are availabe and resume the transmission and 
        disable the Tx channel interrupt.
*/
int dma_intr_handler(struct dma_device_info* dma_dev,int status)
{
    struct net_device* dev;
    int i;

    /*--- printk(KERN_ERR "[%d:%s] status=0x%x\n", smp_processor_id(), __FUNCTION__, status); ---*/
    
    switch(status) {
        case RCV_INT:
            switch_hw_receive(dma_dev);
            break;
        case TX_BUF_FULL_INT:
            for(i=0; i < NUM_ETH_INF ; i++){
                dev = ifx_eth_dev[i];
                /*--- printk(KERN_ERR "[%s/%d] netif_stop_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
                netif_stop_queue(dev);
            }
            for(i = 0 ; i < dma_dev->max_tx_chan_num ; i++) {
                if((dma_dev->tx_chan[i])->control == IFX_DMA_CH_ON)
                    /*--- printk(KERN_ERR "[%s/%d] tx_chan[%d] dma enable irq called (%s)\n", __FUNCTION__, __LINE__, dma_dev->tx_chan[i], dev->name); ---*/
                    dma_dev->tx_chan[i]->enable_irq(dma_dev->tx_chan[i]);
                }
            break;
        case TRANSMIT_CPT_INT:
            for(i = 0 ; i < dma_dev->max_tx_chan_num ; i++) {
                /*--- printk(KERN_ERR "[%s/%d] tx_chan[%d] dma disable irq called (%s)\n", __FUNCTION__, __LINE__, dma_dev->tx_chan[i], dev->name); ---*/
                dma_dev->tx_chan[i]->disable_irq(dma_dev->tx_chan[i]);
            }
            for(i=0; i < NUM_ETH_INF ; i++){
                dev = ifx_eth_dev[i];
                /*--- printk(KERN_ERR "[%s/%d] netif_wake_queue(%s) called\n", __FUNCTION__, __LINE__, dev->name); ---*/
                netif_wake_queue(dev);
            }
            break;
    }
    return IFX_SUCCESS;
}

/**
* Allocates the buffer for ethernet packet.
* This function is invoke when DMA callback function to be called 
*   to allocate a new buffer for Rx packets.*/
unsigned char* sw_dma_buffer_alloc(int len, int* byte_offset,void** opt)
{
    unsigned char *buffer=NULL;
    struct sk_buff *skb=NULL;
    int offset = 0;
    int dma_burst_len = g_dma_device->rx_burst_len <<2;
    /* for reserving 2 bytes in skb buffer, so, set offset 2 bytes infront of data pointer */
    /*--- printk(KERN_ERR "[%d:%s] \n", smp_processor_id(), __FUNCTION__); ---*/
    *byte_offset=2;
    skb = dev_alloc_skb(ETH_PKT_BUF_SIZE+dma_burst_len);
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
    return buffer;
}

/* Free skb buffer
* This function frees a buffer previously allocated by the DMA buffer 
*   alloc callback function. */
int sw_dma_buffer_free(unsigned char* dataptr,void* opt)
{
    struct sk_buff *skb=NULL;
    
    if(opt==NULL){
        if(dataptr)
            kfree(dataptr);
    }else {
        skb=(struct sk_buff*)opt;
        if(skb)
            dev_kfree_skb_any(skb);
    }
    
    return IFX_SUCCESS;
}

/** This function scheduled from upper layer when the NAPI is enabled*/
static int switch_poll(struct napi_struct *napi, int budget)
{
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
    }

    /* poll should return 0 if finished, 1 if not */        
    return work_done;
}

static void switch_activate_poll(struct dma_device_info* dma_dev)
{
    IFX_switch_priv_t *priv;
    struct net_device *dev;
    int i;
    
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    for(i=0; i < NUM_ETH_INF ; i++) {
        dev = ifx_eth_dev[i];
        priv = netdev_priv(dev);
        /*--- printk(KERN_ERR "[%s/%d] netif_rx_schedule_prep \n", __FUNCTION__, __LINE__); ---*/
        if ( netif_rx_schedule_prep(dev, &priv->napi) ) {
            /*--- printk(KERN_ERR "[%s/%d] __netif_rx_schedule called\n", __FUNCTION__, __LINE__); ---*/
            __netif_rx_schedule(dev, &priv->napi);
        } else {
            printk(KERN_ERR "[%s/%d] for '%s' ignore dma interrupt\n", __FUNCTION__, __LINE__, dev->name);
        }
    }
}

static void switch_inactivate_poll(struct dma_device_info* dma_dev)
{
    IFX_switch_priv_t *priv;
    struct net_device *dev;
    int i;
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    
    for(i = 0; i < NUM_ETH_INF ; i++) {
        dev = ifx_eth_dev[i];
        priv = netdev_priv(dev);
        if(netif_running(dev) ) {
            /*--- printk(KERN_ERR "[%s/%d] netif_rx_complete called\n", __FUNCTION__, __LINE__); ---*/
            netif_rx_complete(dev, &priv->napi);
        } else {
            printk(KERN_ERR "[%s/%d] netif not running\n", __FUNCTION__, __LINE__);
        }
    }
}

/** Unregister with DMA device core driver */
static void dma_setup_uninit(void)
{
    struct dma_device_info* dma_dev=g_dma_device;
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    if( dma_dev ) {
        dma_device_unregister(dma_dev);
        dma_device_release(dma_dev);
    }
}

/** Register with DMA device core driver */
static int dma_setup_init(void)
{
    int i, ret;
    
    /*--- printk (KERN_ERR "[%d:%s/%d]\n", smp_processor_id(), __FUNCTION__, __LINE__); ---*/
    g_dma_device=dma_device_reserve("PPE");
    if(!g_dma_device) {
        printk(KERN_ERR "%s[%d]: Reserved with DMA core driver failed!!!\n", __func__,__LINE__);
        return -ENODEV;
    }
    g_dma_device->buffer_alloc              =&sw_dma_buffer_alloc;
    g_dma_device->buffer_free               =&sw_dma_buffer_free;
    g_dma_device->intr_handler              =&dma_intr_handler;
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

/** init of the network device */
static int switch_init(struct net_device *dev)
{
    u64 retval=0;
    static int macVal=0;
    int i;
    
    /*--- printk (KERN_ERR "[%d:%s/%d] %s up\n", smp_processor_id(), __FUNCTION__, __LINE__, dev->name); ---*/
    dev->open            = ifx_eth_open;
    dev->stop            = ifx_eth_close;
    dev->hard_start_xmit = ifx_start_xmit;
    dev->do_ioctl        = ifx_eth_ioctl;
    dev->get_stats       = ifx_get_stats;
    dev->change_mtu      = ifx_change_mtu;
    dev->set_mac_address = ifx_set_mac_address;
    dev->tx_timeout      = ifx_tx_timeout;
    dev->watchdog_timeo  = IFX_TX_TIMEOUT;

    SET_ETHTOOL_OPS(dev, &ifx_ethtool_ops);
    
    /*read the mac address from the mac table and put them into the mac table.*/
  	for (i = 0; i < 6; i++) {
		retval +=my_ethaddr[i];
	}
	/* if ethaddr not set in u-boot, then use default one */
	if (retval == 0) {
	    dev->dev_addr[0] = 0x00;
		dev->dev_addr[1] = 0x20;
		dev->dev_addr[2] = 0xda;
		dev->dev_addr[3] = 0x86;
		dev->dev_addr[4] = 0x23;
		dev->dev_addr[5] = 0x74 + macVal;
	} else {
	    for (i = 0; i < 6; i++) {
	        dev->dev_addr[i] = my_ethaddr[i];
	    }
	    dev->dev_addr[5] += + macVal ;
	}
	macVal++;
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

int print_rmon_counter(int  port)
{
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

static int get_token(char **p1, char **p2, int *len, int *colon)
{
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

static int proc_read_rmon(struct file *file, const char *buf, unsigned long count, void *data)
{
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
        } else if ( stricmp(p1, "help") == 0 || strcmp(p1, "?") == 0 ) {
            printk("echo px[x:0~6] > /proc/driver/ifx_7port_sw/read_rmon_counters\n");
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

/** Initilization  Ethernet module */
int ifx_eth_module_init (void)
{
    int  i,  err;
    unsigned int reg;
    char ver_str[128] = {0};
    IFX_switch_priv_t* priv;
    g_pmac_dma = 0;
    g_dma_pmac = 0;

    printk("[%s]\n", __FUNCTION__);
    
     /** Register with DM core driver */
    dma_setup_init();
#if defined(CONFIG_VR9)
     /* HW init of the Switch */
    vr9_7port_sw_hw_init();
#endif /* CONFIG_VR9*/

    for (i = 0; i < NUM_ETH_INF ; i++) {
        ifx_eth_dev[i] = alloc_etherdev(sizeof(IFX_switch_priv_t));
        if (!ifx_eth_dev[i]) {
            printk(KERN_ERR "%s[%d]: no memory for ifx_eth_dev!!!\n", __func__,__LINE__);
            err = -ENOMEM;
            goto err_out_free_res;
        }
        ifx_eth_dev[i]->init=switch_init;
        priv = netdev_priv(ifx_eth_dev[i]);
        priv->owner = ifx_eth_dev[i];
        priv->phy_addr = i;
        
        /* By default, advertise supported  speed/duplex settings. */
        priv->flags |= (IFX_FLAG_ADV_10HALF         \
                        | IFX_FLAG_ADV_10FULL       \
                        | IFX_FLAG_ADV_100HALF      \
                        | IFX_FLAG_ADV_100FULL      \
                        | IFX_FLAG_ADV_1000HALF     \
                        | IFX_FLAG_ADV_1000FULL)    \
                        ;

    /* By default, auto-negotiate PAUSE. */
        priv->flags |= IFX_FLAG_PAUSE_AUTO;
        spin_lock_init(&priv->lock);
        memset(&priv->napi, 0, sizeof(priv->napi));
        netif_napi_add(ifx_eth_dev[i], &priv->napi, switch_poll, 64);
        if ( (err = register_netdev(ifx_eth_dev[i]))) {
            printk(KERN_ERR "%s[%d]: Register with network device failed!!!\n", __func__,__LINE__);
            goto err_out_free_res;
        }
    }
    
    reg = SW_READ_REG32(PMAC_HD_CTL_REG );
    if (reg  & PMAC_HD_CTL_AS )
        g_pmac_dma = 1;
    if (reg  & PMAC_HD_CTL_RXSH )
        g_dma_pmac = 1;
        
    if (eth_proc_create() == IFX_ERROR ) 
        goto err_out_free_res;
 /* Print the driver version info */                      
    eth_drv_ver(ver_str);
    printk(KERN_INFO "%s", ver_str);
    printk("g_dma_pmac:%d, g_pmac_dma:%d, reg:0x%08x !!!\n",g_dma_pmac, g_pmac_dma,reg);
    return  0;
    
err_out_free_res:
/*Unregister with DMA core driver */
    dma_setup_uninit();
    /* unregister the network devices */
    for (i=0; i< NUM_ETH_INF ; i++) {
        if(ifx_eth_dev[i])
            free_netdev(ifx_eth_dev[i]);
    }
    return err;
}


void  ifx_eth_module_exit (void) 
{
    int i;
    
    /*Unregister with DMA core driver */
    dma_setup_uninit();
    /* unregister the network devices */
    for (i=0; i< NUM_ETH_INF ; i++) {
        unregister_netdev(ifx_eth_dev[i]);
        free_netdev(ifx_eth_dev[i]);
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

