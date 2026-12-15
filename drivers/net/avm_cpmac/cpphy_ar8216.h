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


#ifndef _CPPHY_AR8216_H_
#define _CPPHY_AR8216_H_

#include <linux/avm_cpmac.h>

void ar_ar8226_deinit(cpphy_mdio_t *mdio);
void ar_ar8316_deinit(cpphy_mdio_t *mdio);
void ar8216_ar_deinit(void);
void ar_vlan_fbox_reset (cpphy_mdio_t *mdio);
enum ath_display_regs {ATH_PORT_CONTROL, ATH_CONTROL, ATH_MII};
void ar8316_print_table(cpphy_mdio_t *mdio);

void ar_vlan_clear(cpphy_mdio_t *mdio);

#define ATH_GET_TAG_GROUP(x) (((x) - 0x10) & 0xf)

unsigned int ar8216_mdio_read32(unsigned int address);
unsigned short ar8216_mdio_read16(unsigned short regadr);
int ar8216_mdio_write32(unsigned int address, unsigned int data);
void ar8216_mdio_write16(unsigned short regadr, unsigned short data);
void ar8216_dump_counters(void);
void ar8316_dump_counters(void);
void display_ath_regs(enum ath_display_regs control);
void switch_dump_atheros(cpphy_mdio_t *mdio);
void ar_ar8216_init(phy_number_t phy_number);
void ar_ar8226_init(phy_number_t phy_number);
void ar_ar8316_init(phy_number_t phy_number);
void ar_ar8216_deinit(cpphy_mdio_t *mdio);
unsigned int ar_switch_test_link(unsigned char port);
unsigned int ar_check_link_orig(phy_number_t phy_number);
unsigned int ar_check_link_emv(phy_number_t phy_number);
void ar_switch_port_power_on_boot_orig(unsigned short portset);
void ar8316_switch_port_power(unsigned char port, unsigned char power_on);
void ar8316_switch_port_speed_throttle(unsigned char port, unsigned char do_throttle);
void ar_switch_port_power_orig(unsigned char port, unsigned char power_on);
void ar_boot_power_on_emv(void);
void ar_switch_port_power_emv(cpphy_mdio_t *mdio, 
                              unsigned char port,
                              cpphy_switch_powermodes_t mode);
void ar_config_vlan_group(cpphy_mdio_t   *mdio,
                          unsigned short  vid,
                          unsigned short  portset,
                          unsigned short  tagged_portset,
                          unsigned char   port,
                          unsigned char   FID,
                          unsigned char   use_as_default);
unsigned short cpphy_ar_get_vid_group(cpphy_mdio_t *mdio);
unsigned short cpphy_ar_get_new_vid(cpphy_mdio_t  *mdio,
                                    unsigned char  device);
void cpphy_ar_set_default_vid(cpphy_mdio_t   *mdio, 
                              unsigned char   device, 
                              unsigned short  portset);
void ar_config_ports(cpphy_mdio_t *mdio);
void ar8216_ar_init(void);
unsigned char ar8216_get_phy_port(struct sk_buff *skb);
unsigned long ar8216_ar_work_item(void);
#endif /*--- #ifndef _CPPHY_AR8216_H_ ---*/


