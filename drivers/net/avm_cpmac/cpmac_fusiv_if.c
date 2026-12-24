/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2008,2009 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation version 2 of the License.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*------------------------------------------------------------------------------------------*/

#if defined(CONFIG_FUSIV_VX180)

#include <linux/delay.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include "cpmac_if.h"
#include "cpmac_main.h"
#include "cpmac_fusiv_if.h"
#include "cpphy_types.h"
#include "cpmac_debug.h"
#include "cpphy_ar8216.h"
#include <ethdriver/std_ap/sraport.h>
#include "cpphy_mdio.h"
#include "cpphy_if.h"
#include "cpmac_eth.h"
#include <asm/mach_avm.h>
#include "cpphy_mgmt.h"

#if defined(CONFIG_IP_MULTICAST_FASTFORWARD)
extern struct mcfw_netdriver *cpmac_mcfw_netdrv;
extern int cpmac_mcfw_sourceid;
#endif /*--- #if defined(CONFIG_IP_MULTICAST_FASTFORWARD) ---*/

/* TODO list */
/* - Get MAC address from environment and assign it to the PHY (from cpphy_if_init) */
/* - Reboot notifier from cpphy_main_open */
/* - Reorder initialization and make PHY hack obsolete */
 
cpmac_priv_t vx180_cpmac_priv;
extern cpmac_global_t cpmac_global;
/*--- extern dev_desc_t g_dev_array[CPMAC_MAX_PHY]; ---*/
struct semaphore mdio_semaphore;
EXPORT_SYMBOL(mdio_semaphore);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpmac_get_cpmac_priv_size(void) {
    return sizeof(cpmac_priv_t);
}
EXPORT_SYMBOL(cpmac_get_cpmac_priv_size);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_fusiv_init(void) {
    cpmac_main_probe();
    cpmac_global.workqueue = create_singlethread_workqueue("CPMAC");
    cpmac_global.cpphy[0].cpmac_priv = &vx180_cpmac_priv;
    init_MUTEX(&mdio_semaphore);
    cpphy_mdio_init(&cpmac_global.cpphy[0]);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_set_vx180_dev(struct net_device *dev) {
    t_cpphy_switch_config *switch_config;
    DEB_TEST("[cpmac_set_vx180_dev]\n");
    vx180_cpmac_priv.owner = dev;
    vx180_cpmac_priv.vx180_priv = (net_local_t *) netdev_priv(dev);
    switch_config = &cpmac_global.cpphy[0].mdio.switch_config;
}
EXPORT_SYMBOL(cpmac_set_vx180_dev);


#if defined(CONFIG_FUSIV_VX180)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mdio_user_access_read(cpphy_mdio_t  *mdio,
                                         unsigned short regadr,
                                         unsigned short phyadr) {
    unsigned short value, repeats = 3;
    eth_port_t *vxport = (eth_port_t *) vx180_cpmac_priv.vx180_port;

    VARIABLE_NOT_NEEDED(mdio);

    /*--- down_interruptible(&mdio->semaphore); ---*/
    while(repeats--) {
        if(vxport->readPhyRegister(vxport, phyadr, regadr, &value) == ETH_SUCCESS) {
            if(repeats != 2) {
                DEB_TEST("[cpphy_mdio_user_access_read] Needed %u tries to read data!\n", 3 - repeats);
            }
            return value;
        }
    }
    DEB_ERR("[cpphy_mdio_user_access_read] No correct write after 3 tries!\n");
    /*--- up(&mdio->semaphore); ---*/
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mdio_user_access_write(cpphy_mdio_t  *mdio,
                                  unsigned short regadr,
                                  unsigned short phyadr,
                                  unsigned short data) {
    unsigned int repeats = 3;
    eth_port_t *vxport = (eth_port_t *) vx180_cpmac_priv.vx180_port;

    VARIABLE_NOT_NEEDED(mdio);

    /*--- down_interruptible(&mdio->semaphore); ---*/
    while(repeats--) {
        if(vxport->writePhyRegister(vxport, phyadr, regadr, data) == ETH_SUCCESS) {
            if(repeats != 2) {
                DEB_TEST("[cpphy_mdio_user_access_write] Needed %u tries to read data!\n", 3 - repeats);
            }
            return;
        }
    }
    DEB_ERR("[cpphy_mdio_user_access_write] No correct write after 3 tries!\n");
    /*--- up(&mdio->semaphore); ---*/
}
#endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_mdio_write(cpphy_mdio_t *mdio, unsigned short address, unsigned short value) {
    unsigned short reg_addr;

    reg_addr = (address & 0xfffffffc);
    mdio_write(mdio, 0x18, 0, (reg_addr >> 9) & 0x1ff);
    mdio_write(mdio, 0x10 | ((reg_addr >> 6) & 0x7), ((reg_addr >> 1) & 0x1F) + 1, value >> 16);
    mdio_write(mdio, 0x10 | ((reg_addr >> 6) & 0x7), (reg_addr >> 1) & 0x1F, value & 0xFFFF);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_set_vx180_port(sra_port_t *pPort) {
    vx180_cpmac_priv.vx180_port = pPort;
    cpmac_fusiv_init();
}
EXPORT_SYMBOL(cpmac_set_vx180_port);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_fusiv_set_fusiv_functions(void (*fusiv_transfer_startstop)(unsigned int start)) {
    cpmac_global.cpphy[0].f->fusiv_transfer_startstop = fusiv_transfer_startstop;
}
EXPORT_SYMBOL(cpmac_fusiv_set_fusiv_functions);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_fusiv_open(void) {
    cpphy_mgmt_global_power_set(&cpmac_global.cpphy[0].mdio, CPPHY_POWER_GLOBAL_ON);
    cpphy_mgmt_work_schedule(&cpmac_global.cpphy[0].mdio, CPMAC_WORK_TICK, 0);
}
EXPORT_SYMBOL(cpmac_fusiv_open);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_fusiv_rx_final(struct sk_buff *skb) {
    int hlen = skb->data - skb->mac.raw;
    skb_push(skb, hlen);
    mcfw_snoop_recv(&vx180_cpmac_priv.vx180_priv->mcfwdrv,
                    (skb->uniq_id >> 24) & 0xff, skb);
    skb_pull(skb, hlen);
    netif_rx(skb);
}


/*------------------------------------------------------------------------------------------*\
 * TODO: The receive functions here and in cpmac_if.c should be unified
\*------------------------------------------------------------------------------------------*/
void cpmac_fusiv_if_rx(struct sk_buff *skb) {
    cpphy_mdio_t *mdio = &cpmac_global.cpphy[0].mdio;
    unsigned char port, is_wan = 0;
    struct net_device *p_dev;
    int hlen = skb->data - skb->mac.raw;

    if(mdio->f->get_phy_port) {
        port = mdio->f->get_phy_port(mdio, skb);
        if(port == 100) {
            return; /* skb reception postponed */
        }
        assert(port < AVM_CPMAC_MAX_PORTS);
        is_wan = (port == mdio->switch_config.wanport);
        if(likely(cpmac_global.cpphy[0].mdio.switch_config.devices > 0)) {
            p_dev = mdio->switch_config.device[mdio->switch_config.map_port_to_dev[port]].net_device;
            ((struct cpmac_devinfo *) (p_dev->priv))->stats.rx_packets++;
            ((struct cpmac_devinfo *) (p_dev->priv))->stats.rx_bytes += skb->len;
            skb->dev = p_dev;
        }
        /*--- DEB_TRC("[%s] p%u - %u (%s): %u %:24B ... \n", ---*/ 
                /*--- __FUNCTION__, ---*/
                /*--- port, ---*/ 
                /*--- mdio->switch_config.map_port_to_dev[port], ---*/
                /*--- skb->dev->name, ---*/
                /*--- skb->len, ---*/ 
                /*--- skb->mac.raw); ---*/
    }

    skb_push(skb, hlen);
    mcfw_snoop_recv(&vx180_cpmac_priv.vx180_priv->mcfwdrv, (skb->uniq_id >> 24) & 0xff, skb);
    skb_pull(skb, hlen);
    if(is_wan && mdio->switch_config.wan_receive_function) {
        mdio->switch_config.wan_receive_function(skb);
    } else {
        netif_rx(skb);
    }
}
EXPORT_SYMBOL(cpmac_fusiv_if_rx);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_fusiv_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd) {
    struct avm_cpmac_ioctl_struct ioctl_struct;
    cpmac_err_t err;

    dev = dev;
    cmd = cmd;

    if(copy_from_user(&ioctl_struct, ifr->ifr_data, sizeof(ioctl_struct))) {
        DEB_ERR("[cpmac_fusiv_ioctl] copy from user failed\n");
        return -EFAULT;
    }
    err = cpphy_switch_ioctl(&cpmac_global.cpphy[0].mdio, &ioctl_struct);
    if(err != CPMAC_ERR_NOERR) {
        return -EFAULT;
    }
    if(copy_to_user(ifr->ifr_data, &ioctl_struct, sizeof(ioctl_struct))) {
        DEB_ERR("[cpmac_fusiv_ioctl] copy to user failed\n");
        return -EFAULT;
    }
    return (SUCCESS);
}
EXPORT_SYMBOL(cpmac_fusiv_ioctl);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cpmac_fusiv_portset_to_vlan(mcfw_portset portset) {
    unsigned short vid;
    portset &= AVM_CPMAC_MAX_PORTSET;
    vid = cpmac_global.cpphy[0].mdio.switch_config.map_portset_out[portset];
    if(vid == 0) {
        DEB_ERR("[%s] The portset %#x spans more than one device!\n", __FUNCTION__, (unsigned int) portset);
    }
    return vid;
}
EXPORT_SYMBOL(cpmac_fusiv_portset_to_vlan);


#endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/

