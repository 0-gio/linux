/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2008,2009,2010 AVM GmbH <fritzbox_info@avm.de>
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

#if defined(CONFIG_AR9)

#include <linux/delay.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>
#include <linux/etherdevice.h>
#include "cpmac_if.h"
#include "cpmac_main.h"
#include "cpmac_ar9_if.h"
#include "cpphy_types.h"
#include "cpmac_debug.h"
#include "cpphy_ar8216.h"
#include "cpphy_mdio.h"
#include "cpphy_if.h"
#include "cpmac_eth.h"
#include <asm/mach_avm.h>
#include "cpphy_mgmt.h"
/*--- #include <mach/hw_gpio.h> ---*/

#if defined(CONFIG_IP_MULTICAST_FASTFORWARD)
extern struct mcfw_netdriver *cpmac_mcfw_netdrv;
extern int cpmac_mcfw_sourceid;
#endif /*--- #if defined(CONFIG_IP_MULTICAST_FASTFORWARD) ---*/

/* TODO list */
/* - Get MAC address from environment and assign it to the PHY (from cpphy_if_init) */
 

/*------------------------------------------------------------------------------------------*\
 * Global resources
\*------------------------------------------------------------------------------------------*/
/*--- static struct mdio_regs *MDIO = (struct mdio_regs *)&(*(volatile unsigned int *) AVALANCHE_MDIO_BASE); ---*/
cpmac_priv_t ar9_cpmac_priv;
void * ar9_phy_dev = NULL;
extern cpmac_global_t cpmac_global;

#if 0

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_init(struct net_device *dev __attribute__ ((unused)),
                     void *phy_dev) {
    if(ar9_phy_dev) {
        DEB_ERR("[%s] Attention! phy_dev already set!\n", __FUNCTION__);
    } else {
        ar9_phy_dev = phy_dev;
    }
    cpmac_global.workqueue = create_singlethread_workqueue("CPMAC");
    cpmac_global.cpphy[0].cpmac_priv = &ar9_cpmac_priv;
    if(request_resource(&gpio_resource, &cpmac_resource_mdio_switch_gpio)) {
        DEB_ERR("[%s] GPIO resource not available!\n", __FUNCTION__);
    }
    local_irq_disable();
    avm_gpio_ctrl(CPMAC_MAGPIE_MDC, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(CPMAC_MAGPIE_MDC, 0);
    avm_gpio_ctrl(CPMAC_MAGPIE_MDIO, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(CPMAC_MAGPIE_MDIO, 1);
    avm_gpio_ctrl(CPMAC_MAGPIE_RESET, GPIO_PIN, GPIO_OUTPUT_PIN);
    avm_gpio_out_bit(CPMAC_MAGPIE_RESET, 0);
    local_irq_enable();
    msleep(1000);

    cpmac_global.cpphy[0].f->cpmac_transfer_startstop = cpmac_ar9_transfer_startstop;
    cpphy_mdio_init(&cpmac_global.cpphy[0]);
}
EXPORT_SYMBOL(cpmac_ar9_init);
#endif /*--- #if 0 ---*/


#if defined(CONFIG_AR9)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_set_dev(struct net_device *dev) {
    DEB_TEST("[%s]\n", __FUNCTION__);
    ar9_cpmac_priv.owner = dev;
}
EXPORT_SYMBOL(cpmac_ar9_set_dev);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- void cpphy_mdio_user_access_write(cpphy_mdio_t  *mdio __attribute__ ((unused)), ---*/
                                  /*--- unsigned short regadr __attribute__ ((unused)), ---*/
                                  /*--- unsigned short phyadr __attribute__ ((unused)), ---*/
                                  /*--- unsigned short data __attribute__ ((unused))) { ---*/
/*--- } ---*/

void ar9_switch_write_mdio(unsigned int uPhyAddr, unsigned int uRegAddr,unsigned int data );
void cpphy_mdio_user_access_write(cpphy_mdio_t  *mdio __attribute__ ((unused)),
                                  unsigned short regadr,
                                  unsigned short phyadr,
                                  unsigned short data) {
    ar9_switch_write_mdio(phyadr, regadr, data);
    /*--- up(&mdio->semaphore); ---*/
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- unsigned int cpphy_mdio_user_access_read(cpphy_mdio_t  *mdio __attribute__ ((unused)), ---*/
                                         /*--- unsigned short regadr __attribute__ ((unused)), ---*/
                                         /*--- unsigned short phyadr __attribute__ ((unused))) { ---*/
    /*--- return 0; ---*/
/*--- } ---*/
unsigned short ar9_switch_read_mdio(unsigned int uPhyAddr, unsigned int uRegAddr );
unsigned int cpphy_mdio_user_access_read(cpphy_mdio_t  *mdio __attribute__ ((unused)),
                                         unsigned short regadr,
                                         unsigned short phyadr) {
    unsigned int result;

    result = ar9_switch_read_mdio(phyadr, regadr);
    /*--- up(&mdio->semaphore); ---*/
    return result;
}
#endif /*--- #if defined(CONFIG_AR9) ---*/


#if 0
#if defined(CONFIG_FUSIV_VX180)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_set_ar9_port(sra_port_t *pPort) {
    ar9_cpmac_priv.vx180_port = pPort;
    cpmac_ar9_init();
}
EXPORT_SYMBOL(cpmac_set_ar9_port);
#endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_transfer_startstop(unsigned int start) {
    cpmac_global.cpphy[0].mdio.switch_config.is_being_configured = start ? 0 : 1;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_set_ar9_functions(void (*ar9_transfer_startstop)(unsigned int start) __attribute__ ((unused))) {
    cpmac_global.cpphy[0].f->cpmac_transfer_startstop = ar9_transfer_startstop;
}
EXPORT_SYMBOL(cpmac_ar9_set_ar9_functions);


/*------------------------------------------------------------------------------------------*\
 * TODO: The receive functions here and in cpmac_if.c should be unified
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_if_rx(struct sk_buff *skb) {
    cpphy_mdio_t *mdio = &cpmac_global.cpphy[0].mdio;
    unsigned char port, is_wan = 0;
    struct net_device *p_dev;
    /*--- int hlen = skb->data - skb->mac.raw; ---*/

    if(mdio->switch_config.is_being_configured) {
        dev_kfree_skb_any(skb);
        /* TODO Count the dropped packets */
        return;
    }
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

    /*--- skb_push(skb, hlen); ---*/
    /*--- mcfw_snoop_recv(&ar9_cpmac_priv.vx180_priv->mcfwdrv, (skb->uniq_id >> 24) & 0xff, skb); ---*/
    /*--- skb_pull(skb, hlen); ---*/
    if(is_wan && mdio->switch_config.wan_receive_function) {
        mdio->switch_config.wan_receive_function(skb);
    } else {
        netif_receive_skb(skb);
    }
}
EXPORT_SYMBOL(cpmac_ar9_if_rx);
#endif /*--- #if 0 ---*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpphy_mdio_init_ar9(cpphy_mdio_t *mdio __attribute__ ((unused))) {
    DEB_INFOTRC("[%s] \n", __FUNCTION__);
    /* Bugfix from Lantiq for PHY 11G */ /* Here for 7320 */
    mdio_write(mdio, 0, 0x1d, 0x100); /* FIXME */
    mdio_write(mdio, 1, 0x1d, 0x100); /* FIXME */
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_open(void) {
    cpmac_priv_t *cpmac_priv;

    cpmac_priv = kzalloc(sizeof(cpmac_priv_t), GFP_KERNEL);
    assert(cpmac_priv); /* Can not work without memory */
    cpmac_global.cpphy[0].cpmac_priv = cpmac_priv;
    cpmac_global.cpphy[0].is_open = 1;

    cpphy_mdio_init(&cpmac_global.cpphy[0]);

    *((volatile unsigned int *) 0xbe108078) = 0x0c002c0b;
    cpphy_mgmt_global_power_set(CPPHY_POWER_GLOBAL_ON);
    cpphy_mgmt_work_schedule(&cpmac_global.cpphy[0].mdio, CPMAC_WORK_TICK, 0);
}
EXPORT_SYMBOL(cpmac_ar9_open);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpmac_ar9_ioctl(struct net_device *dev __attribute__ ((unused)),
                    struct ifreq *ifr,
                    int cmd __attribute__ ((unused))) {
    struct avm_cpmac_ioctl_struct ioctl_struct;
    cpmac_err_t err;

    if(copy_from_user(&ioctl_struct, ifr->ifr_data, sizeof(ioctl_struct))) {
        DEB_ERR("[%s] copy from user failed\n", __FUNCTION__);
        return -EFAULT;
    }
    err = cpphy_switch_ioctl(&cpmac_global.cpphy[0].mdio, &ioctl_struct);
    if(err != CPMAC_ERR_NOERR) {
        return -EFAULT;
    }
    if(copy_to_user(ifr->ifr_data, &ioctl_struct, sizeof(ioctl_struct))) {
        DEB_ERR("[%s] copy to user failed\n", __FUNCTION__);
        return -EFAULT;
    }
    return 0;
}
EXPORT_SYMBOL(cpmac_ar9_ioctl);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_set_port_speed(unsigned char port,
                              unsigned char speed,
                              unsigned char fullduplex) {
    static unsigned char last_speed[2] = {3, 3};

    if(last_speed[port] != speed) {
        unsigned int port_control = (unsigned int) *((volatile unsigned int *) 0xbe108078);

        if(port == 0) {
            port_control &= ~(0xf << 0);
            port_control |= ((speed << 2) | (fullduplex << 1) | 1) << 0;
        } else {
            port_control &= ~(0xf << 10);
            port_control |= ((speed << 2) | (fullduplex << 1) | 1) << 10;
        }
        DEB_TRC("[%s] Set port %u speed to %s (reg = %#x)\n", 
                __FUNCTION__, 
                port, 
                  (speed == 2) ? "1 GBit/s"
                : (speed == 1) ? "100 MBit/s"
                : "10 MBit/s",
                port_control);
        *((volatile unsigned int *) 0xbe108078) = (volatile unsigned int) port_control;
        last_speed[port] = speed;
    }
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int cpphy_mdio_check_link_arx188(cpphy_mdio_t *mdio) {
    unsigned short link = 0;
    unsigned char port;

    /*--- DEB_TRC("[%s] Check link port %u (PHY nummer %u)\n", __FUNCTION__, port, mdio->phy_num); ---*/

    for(port = 0; port < 2; port++) {
        if(!cpmac_global.power.port_on[port]) {
            /* Without power, the link information would be wrong */
            link = 0;
            DEB_TRC("[%s] Port %u is powered down\n", __FUNCTION__, port);
        } else {
            unsigned int status = 0;
            unsigned char speed = 0, fullduplex = 0;

            link = (mdio_read(&cpmac_global.cpphy[0].mdio, port, 0x01) >> 2) & 0x1;
            if(link == 1) {
                /* Check real time link information */
                status = mdio_read(&cpmac_global.cpphy[0].mdio, port, 0x18);
                speed = status & 0x3;
                fullduplex = (status & 0x8) ? 1 : 0;
                cpmac_ar9_set_port_speed(port, speed, fullduplex);
            }

            DEB_DBG("[%s] Port %u is%s linked %s (0x1c = %#x)\n", 
                    __FUNCTION__, port, link ? "" : " not", 
                    fullduplex ? "FD" : "HD", status);
        }
        mdio->linked =   (mdio->linked & ~(1 << (mdio->switch_config.external_port_offset + port)))
                       | (link << (mdio->switch_config.external_port_offset + port));
        if(cpmac_global.event_data.port[mdio->switch_config.external_port_offset + port].link != link) {
            /* Link changed. Update link status */
            /*--- status = mdio_read(mdio, port, 0x1c); ---*/
            /*--- speed = (status >> 3) & 0x3; ---*/
            /*--- cpmac_global.event_data.port[port].speed100 = (((status & ATHR_PHY_STATUS_SPEED_MASK) >> ATHR_PHY_STATUS_SPEED_SHIFT) == 1) ? 1 : 0; ---*/
            /*--- cpmac_global.event_data.port[port].fullduplex = (status & ATHR_PHY_STATUS_DUPLEX) ? 1 : 0; ---*/
            mdio->event_update_needed++;
        }
        cpmac_global.event_data.port[mdio->switch_config.external_port_offset + port].link = link;
    }

    return mdio->linked;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpmac_ar9_printk(const char *text __attribute__ ((unused)),
                       unsigned int line __attribute__ ((unused))) {
    DEB_TEST("[%s] %s - %u\n", __FUNCTION__, text, line);
}

#endif /*--- #if defined(CONFIG_AR9) ---*/

