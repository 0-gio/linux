/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2006,2007,2008,2009,2010 AVM GmbH <fritzbox_info@avm.de>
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


#ifndef _CPMAC_FUSIV_IF_H_
#define _CPMAC_FUSIV_IF_H_

#if defined(CONFIG_FUSIV_VX180)
#include <linux/skbuff.h>
#include <linux/wait.h>
#include <linux/if.h>

typedef unsigned int (*fusiv_mdio_read_t)(void *port, unsigned short regadr, unsigned short phyadr);
typedef void (*fusiv_mdio_write_t)(void *port, unsigned short regadr, unsigned short phyadr, unsigned short data);

extern struct semaphore mdio_semaphore;
void cpmac_fusiv_if_rx(struct sk_buff *skb);
void cpmac_fusiv_rx_final(struct sk_buff *skb);
void cpmac_fusiv_open(unsigned int instance);
void cpmac_set_vx180_dev(struct net_device *dev);
void cpmac_set_vx180_port(void               *pPort,
                          unsigned int        instance,
                          fusiv_mdio_read_t   mdio_read_ptr,
                          fusiv_mdio_write_t  mdio_write_ptr);

extern int cpmac_fusiv_ioctl(struct net_device *dev, struct ifreq *ifr, int cmd) __attribute__ ((weak));
extern void cpmac_fusiv_register_fastforward(struct mcfw_netdriver *mcfwdrv) __attribute__ ((weak));
extern void cpmac_fusiv_unregister_fastforward(void) __attribute__ ((weak));


void fusiv_device_name_init(char *name);
char *fusiv_device_name_get(unsigned int device_number);
unsigned int fusiv_device_name_cmp(char *name, unsigned int device_number);
unsigned int fusiv_get_number_of_instances(void);


#define FUSIV_PORT0_BASE 0xb9110880
#define FUSIV_PORT1_BASE 0xb9150880
typedef union {
    struct {
        unsigned short pad_en        : 1;
        unsigned short port_spd      : 2;
        unsigned short tx_fc_en      : 2;
        unsigned short duplex        : 1;
        unsigned short sup_pause_frm : 1;
        unsigned short lp_back       : 1;
        unsigned short phy_lp_bk     : 1;
        unsigned short preamble      : 3;
        unsigned short retry_lim     : 4;
    } Bits;
    unsigned short Register;
} fusiv_port_control_t;

#endif /*--- #if defined(CONFIG_FUSIV_VX180) ---*/

#endif /*--- #ifndef _CPMAC_FUSIV_IF_H_ ---*/


