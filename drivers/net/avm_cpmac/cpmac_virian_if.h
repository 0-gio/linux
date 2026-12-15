/*------------------------------------------------------------------------------------------*\
 *   Copyright (C) 2006,2007, ... ,2011 AVM GmbH <fritzbox_info@avm.de>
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


#ifndef _CPMAC_VIRIAN_IF_H_
#define _CPMAC_VIRIAN_IF_H_

#if defined(CONFIG_MACH_AR7240) || defined(CONFIG_MACH_AR724x)

/* Functions provided by the AR7240 ethernet driver */
uint16_t ag7240_mdio_read(unsigned int addr, uint8_t reg);
void ag7240_mdio_write(unsigned int addr, uint8_t reg, uint16_t data);

extern void cpmac_virian_set_dev(struct net_device *dev) __attribute__ ((weak));
extern void cpmac_virian_open(struct net_device *dev) __attribute__ ((weak));
extern int cpmac_virian_ioctl(struct net_device *dev,
                              struct ifreq *ifr,
                              int cmd) __attribute__ ((weak));
extern void cpmac_virian_if_rx(struct sk_buff *skb) __attribute__ ((weak));
#endif /*--- #if defined(CONFIG_MACH_AR7240) ---*/

#endif /*--- #ifndef _CPMAC_VIRIAN_IF_H_ ---*/


