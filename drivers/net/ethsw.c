/******************************************************************************
**
** FILE NAME    : ethsw.c
** AUTHOR       : Kamal Eradath
** DESCRIPTION  : Driver for LAN port seperation
** COPYRIGHT    : 	   Copyright (c) 2013
**			        Lantiq Deutschland GmbH 
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date         $Author                $Comment
** 23 MAR 2013   Kamal               Initiate Version
** 22 APR 2013   Kalyan              Add skb mark handling
*******************************************************************************/
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/ethtool.h>
#include <linux/skbuff.h>
#include <linux/if_vlan.h>
#include <linux/if_link.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/if_ltq_ethsw.h>
#include <linux/errno.h>
#include <linux/slab.h>
#include <linux/rculist.h>
#include <linux/notifier.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include <linux/ethtool.h>
#include <net/rtnetlink.h>

#if defined(CONFIG_IFX_PPA_DATAPATH) || defined(CONFIG_IFX_PPA_DATAPATH_MODULE)
extern int32_t  (*ppa_hook_set_lan_seperate_flag_fn)( uint32_t flag);
extern int32_t  (*ppa_hook_get_lan_seperate_flag_fn)( uint32_t flag);
#endif

int newlink = 0; /* Used for enabling  lansep_port field of net device structure. See also net/core/dev.c for lansep_port use*/
#define MAX_PORT_NUMBER 5 /* Maximum valid lan switch port is 5 */
int lan_port_debug = 0; /* Enable this to dump debug info */

static const struct nla_policy ethsw_policy[IFLA_ETHSW_MAX + 1] = {
        [IFLA_ETHSW_PORTS]          = { .type = NLA_STRING },
};

struct ethswitch_dev {
        struct net_device *dev;
	struct net_device *basedev;
};

struct ethswitch_dev *portdev[5]={0,0,0,0,0}; /* Global array for lan port separated interfaces. Array index directly maps to switch port number */

#define ETHSW_FEATURES \
        (NETIF_F_SG | NETIF_F_ALL_CSUM | NETIF_F_HIGHDMA | NETIF_F_FRAGLIST | \
         NETIF_F_GSO | NETIF_F_TSO | NETIF_F_UFO | NETIF_F_GSO_ROBUST | \
         NETIF_F_TSO_ECN | NETIF_F_TSO6)

#define ETHSW_STATE_MASK \
        ((1<<__LINK_STATE_NOCARRIER) | (1<<__LINK_STATE_DORMANT))

/* called under rcu_read_lock() from netif_receive_skb */
static struct sk_buff *ethsw_handle_frame(struct sk_buff *skb)
{
        struct net_device *dev;
	unsigned int mark = 0;
        mark = rcu_dereference(skb->mark);
	mark = mark >> 29;
	if ( mark ) {
		mark = mark - 1; /* Decrement by 1 as PPA datapath driver increments by 1. Logic used to avoid confusion for port 0. */
	} else {
		return skb; /* Not interested in packet coming from non-lan-switched interfaces */
	}
	if ( lan_port_debug )
		printk(KERN_INFO "handling frame with mark %u %u %s \n",mark,mark >> 29,skb->dev->name);
	
	if ( portdev[mark] == NULL )
                return skb;

	dev = portdev[mark]->dev;

        if (unlikely(!(dev->flags & IFF_UP))) {
                kfree_skb(skb);
                return NULL;
        }

        skb = skb_share_check(skb, GFP_ATOMIC);
        if (skb == NULL) {
                dev->stats.rx_errors++;
                dev->stats.rx_dropped++;
                return NULL;
        }

        dev->stats.rx_bytes += skb->len + ETH_HLEN;
        dev->stats.rx_packets++;

        skb->dev = dev;
        skb->pkt_type = PACKET_HOST;

	if ( lan_port_debug )
		printk(KERN_INFO "sending frame up via %s\n",dev->name);

        netif_rx(skb);
        return NULL;
}


static int ethswitch_init(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;

        dev->state              = (dev->state & ~ETHSW_STATE_MASK) |
                                  (basedev->state & ETHSW_STATE_MASK);
        dev->features           = basedev->features & ETHSW_FEATURES;
        dev->gso_max_size       = basedev->gso_max_size;
        dev->iflink             = basedev->ifindex;
        dev->hard_header_len    = basedev->hard_header_len;
	dev->dev_id 			= basedev->dev_id;

	if (is_zero_ether_addr(dev->dev_addr))
               memcpy(dev->dev_addr, basedev->dev_addr, dev->addr_len);
        if (is_zero_ether_addr(dev->broadcast))
                memcpy(dev->broadcast, basedev->broadcast, dev->addr_len);
				
        return 0;
}

static int ethswitch_open(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;
        int err;

        if (!(basedev->flags & IFF_UP))
                return -ENETDOWN;

        if (compare_ether_addr(dev->dev_addr, basedev->dev_addr)) {
                err = dev_unicast_add(basedev, dev->dev_addr);
                if (err < 0)
                        goto out;
        }

        if (dev->flags & IFF_ALLMULTI) {
                err = dev_set_allmulti(basedev, 1);
                if (err < 0)
                        goto del_unicast;
        }
        if (dev->flags & IFF_PROMISC) {
                err = dev_set_promiscuity(basedev, 1);
                if (err < 0)
                        goto clear_allmulti;
        }
		
        netif_carrier_on(dev);
        return 0;

clear_allmulti:
        if (dev->flags & IFF_ALLMULTI)
                dev_set_allmulti(basedev, -1);
del_unicast:
        if (compare_ether_addr(dev->dev_addr, basedev->dev_addr))
                dev_unicast_delete(basedev, dev->dev_addr);
out:
        netif_carrier_off(dev);
        return err;
}

static int ethswitch_stop(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);

	struct net_device *real_dev = ethswdev->basedev;
        
        dev_mc_unsync(real_dev, dev);
        if (dev->flags & IFF_ALLMULTI)
                dev_set_allmulti(real_dev, -1);
        dev_unicast_delete(real_dev, dev->dev_addr);

        return 0;
}

static netdev_tx_t ethswitch_start_xmit(struct sk_buff *skb,
                                            struct net_device *dev)
{
        int i = skb_get_queue_mapping(skb);
        struct netdev_queue *txq = netdev_get_tx_queue(dev, i);
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
	unsigned int len;
	char *eth0_name="eth0";
        int ret = -1;
        skb->dev = ethswdev->basedev;
        len = skb->len;
	// set skb mark
	for( i=0; i<=MAX_PORT_NUMBER; i++) {
		if ( portdev[i] != NULL ) {
			if ( memcmp(portdev[i]->dev->name,dev->name,sizeof(dev->name)) == 0) {
				if (memcmp(ethswdev->basedev->name,eth0_name,sizeof(eth0_name)) == 0 && (skb->mark >> 29) != 0 ) {
					if ( lan_port_debug )
						printk(KERN_INFO "Dropping the packet from basedev:%s and dev:%s\n",ethswdev->basedev->name,ethswdev->dev->name);
					goto end;
				}
				skb->mark = ( i + 1 ) << 29; /* Increment i by 1 to avoid confusion for port 0 */
				if ( lan_port_debug )
					printk(KERN_INFO "queuing packet with mark  %d for iteration=%d\n",(skb->mark << 29 ),i);
				break;
			}
		}
	}
        ret = dev_queue_xmit(skb);

        if (likely(ret == NET_XMIT_SUCCESS)) {
                txq->tx_packets++;
                txq->tx_bytes += len;
        } else
                txq->tx_dropped++;
end:
        return NETDEV_TX_OK;
}

static int ethswitch_set_mac_address(struct net_device *dev, void *p)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;
        struct sockaddr *addr = p;
        int err;

        if (!is_valid_ether_addr(addr->sa_data))
                return -EADDRNOTAVAIL;

        if (!(dev->flags & IFF_UP))
                goto out;

        if (compare_ether_addr(addr->sa_data, basedev->dev_addr)) {
                err = dev_unicast_add(basedev, addr->sa_data);
                if (err < 0)
                        return err;
        }

        if (compare_ether_addr(dev->dev_addr, basedev->dev_addr))
                dev_unicast_delete(basedev, dev->dev_addr);

out:
        memcpy(dev->dev_addr, addr->sa_data, ETH_ALEN);
        return 0;
}

static int ethswitch_change_mtu(struct net_device *dev, int new_mtu)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;

        if (basedev->mtu < new_mtu)
                return -ERANGE;

        dev->mtu = new_mtu;

        return 0;
}

static void ethswitch_change_rx_flags(struct net_device *dev, int change)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;

        if (change & IFF_ALLMULTI)
                dev_set_allmulti(basedev, dev->flags & IFF_ALLMULTI ? 1 : -1);
        if (change & IFF_PROMISC)
                dev_set_promiscuity(basedev, dev->flags & IFF_PROMISC ? 1 : -1);
}

static int ethswitch_ethtool_get_settings(struct net_device *dev,
                                     struct ethtool_cmd *cmd)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);

        return dev_ethtool_get_settings(ethswdev->basedev, cmd);
}

static void ethswitch_ethtool_get_drvinfo(struct net_device *dev,
                                     struct ethtool_drvinfo *info)
{
        strcpy(info->driver, "ethsw" );
        strcpy(info->version, "1.0" );
        strcpy(info->fw_version, "N/A");
}

static u32 ethswitch_ethtool_get_rx_csum(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        return dev_ethtool_get_rx_csum(ethswdev->basedev);
}

static u32 ethswitch_ethtool_get_flags(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev  = netdev_priv(dev);
        return dev_ethtool_get_flags(ethswdev->basedev);
}

static const struct ethtool_ops ethswitch_ethtool_ops = {
        .get_link               = ethtool_op_get_link,
        .get_settings           = ethswitch_ethtool_get_settings,
        .get_rx_csum            = ethswitch_ethtool_get_rx_csum,
        .get_drvinfo            = ethswitch_ethtool_get_drvinfo,
        .get_flags              = ethswitch_ethtool_get_flags,
};

static const struct net_device_ops ethswitch_netdev_ops = {
        .ndo_init               = ethswitch_init,
        .ndo_open               = ethswitch_open,
        .ndo_stop               = ethswitch_stop,
        .ndo_start_xmit         = ethswitch_start_xmit,
        .ndo_change_mtu         = ethswitch_change_mtu,
        .ndo_change_rx_flags    = ethswitch_change_rx_flags,
        .ndo_set_mac_address    = ethswitch_set_mac_address,
        .ndo_validate_addr      = eth_validate_addr,
};

static void ethswitch_setup(struct net_device *dev)
{
        ether_setup(dev);

        dev->netdev_ops         = &ethswitch_netdev_ops;
        dev->ethtool_ops        = &ethswitch_ethtool_ops;
        dev->destructor         = free_netdev;
        dev->tx_queue_len       = 0;
	dev->priv_flags         &= ~IFF_XMIT_DST_RELEASE;
      
	memset(dev->broadcast, 0, ETH_ALEN);

}

static int ethswitch_get_tx_queues(struct net *net,
                                 struct nlattr *tb[],
                                 unsigned int *num_tx_queues,
                                 unsigned int *real_num_tx_queues)
{
        struct net_device *real_dev;
        
        if (!tb[IFLA_LINK])
            return -EINVAL;
        
        real_dev = __dev_get_by_index(net, nla_get_u32(tb[IFLA_LINK]));
        if (!real_dev)
            return -ENODEV;

        *num_tx_queues      = real_dev->num_tx_queues;
        *real_num_tx_queues = real_dev->real_num_tx_queues;
        return 0;
}

static void ethsw_transfer_operstate(struct net_device *dev)
{
        struct ethswitch_dev *ethsw = netdev_priv(dev);
        const struct net_device *basedev = ethsw->basedev;

        if (basedev->operstate == IF_OPER_DORMANT)
                netif_dormant_on(dev);
        else
                netif_dormant_off(dev);

        if (netif_carrier_ok(basedev)) {
                if (!netif_carrier_ok(dev))
                        netif_carrier_on(dev);
        } else {
                if (netif_carrier_ok(dev))
                        netif_carrier_off(dev);
        }
}

static int ethsw_validate(struct nlattr *tb[], struct nlattr *data[])
{
        unsigned long port = 1;
	char *e;
	char ports[16]="";

        if (tb[IFLA_ADDRESS]) {
            if (nla_len(tb[IFLA_ADDRESS]) != ETH_ALEN)
                return -EINVAL;
            if (!is_valid_ether_addr(nla_data(tb[IFLA_ADDRESS])))
                return -EADDRNOTAVAIL;
        }

        if (!data)
            return -EINVAL;
        
	if (data[IFLA_ETHSW_PORTS]) {
			nla_strlcpy(ports,data[IFLA_ETHSW_PORTS],16);
			port = simple_strtoul(ports,&e,10);
			if (port > MAX_PORT_NUMBER )
				return -ERANGE;
			if ( portdev[port] != NULL )
				return -EINVAL;
        }
        return 0;
}

static int ethswitch_newlink(struct net_device *dev,
                           struct nlattr *tb[], struct nlattr *data[])
{
        struct ethswitch_dev *ethswdev = netdev_priv(dev);
        struct net_device *basedev;
        int err;
	int port = -1;
	char *e;
	char ports[16]="";

        if (!tb[IFLA_LINK])
                return -EINVAL;

        basedev = __dev_get_by_index(dev_net(dev), nla_get_u32(tb[IFLA_LINK]));
        if (basedev == NULL)
                return -ENODEV;

	basedev->lansep_port = 1;
	if (!data)
            return -EINVAL;
        if (data[IFLA_ETHSW_PORTS]) {
		nla_strlcpy(ports,data[IFLA_ETHSW_PORTS],16);
		port = simple_strtoul(ports,&e,10);
	}
		
        if (!tb[IFLA_MTU])
                dev->mtu = basedev->mtu;
        else if (dev->mtu > basedev->mtu)
                return -EINVAL;

        if (data[IFLA_ETHSW_PORTS]) {
		portdev[port] = ethswdev;
	}
		
	ethswdev->basedev = basedev;
        ethswdev->dev     = dev;
		
	if ( tb[IFLA_IFNAME] )
                nla_strlcpy(dev->name, tb[IFLA_IFNAME], IFNAMSIZ);

        err = register_netdevice(dev);
        if ( err < 0 )
                return err;

	/* Account for reference in struct ethswitch_dev */
        dev_hold(basedev);
	newlink++;
#if defined(CONFIG_IFX_PPA_DATAPATH) || defined(CONFIG_IFX_PPA_DATAPATH_MODULE)
	ppa_hook_set_lan_seperate_flag_fn(1);
#endif
				
	ethsw_transfer_operstate(dev);

	return 0;
}


static void ethswitch_dellink(struct net_device *dev)
{
        struct ethswitch_dev *ethswdev = netdev_priv(dev);
        struct net_device *basedev = ethswdev->basedev;
	int i = 0;
		
	for( i=0; i<=MAX_PORT_NUMBER; i++) {
		if ( portdev[i] != NULL)
			if ( memcmp(portdev[i]->dev->name,dev->name,sizeof(dev->name)) == 0)
				portdev[i] = NULL;
	}
		
        unregister_netdevice(dev);
		
	dev_put(basedev);
	newlink--;
	if ( newlink == 0 ) {
		basedev->lansep_port=0;	
#if defined(CONFIG_IFX_PPA_DATAPATH) || defined(CONFIG_IFX_PPA_DATAPATH_MODULE)
		ppa_hook_set_lan_seperate_flag_fn(0);
#endif
	}
}

static struct rtnl_link_ops ethsw_link_ops __read_mostly = {
        .kind           = "ethsw",
        .maxtype        = IFLA_ETHSW_MAX,
        .policy         = ethsw_policy,
        .priv_size      = sizeof(struct ethswitch_dev),
        .setup          = ethswitch_setup,
	.get_tx_queues  = ethswitch_get_tx_queues,
	.validate       = ethsw_validate,
        .newlink        = ethswitch_newlink,
        .dellink        = ethswitch_dellink,
};

/*
 * init/fini
 */

static __init int ethswitch_init_module(void)
{
		int err;
		
		ethsw_handle_frame_hook = ethsw_handle_frame;
		
		err = rtnl_link_register(&ethsw_link_ops);
		if ( err < 0 )
			goto err1;
		return 0;
	err1:
		ethsw_handle_frame_hook = NULL;
		return err;
		
}

static __exit void ethswitch_cleanup_module(void)
{
        
		ethsw_handle_frame_hook = NULL;
		rtnl_link_unregister(&ethsw_link_ops);
		
}

module_init(ethswitch_init_module);
module_exit(ethswitch_cleanup_module);

MODULE_LICENSE("GPL");
MODULE_ALIAS_RTNL_LINK("ethsw");
MODULE_DESCRIPTION("Ethernet Switch Port Virtual Interface");
MODULE_AUTHOR("Kamal Eradath"); 

