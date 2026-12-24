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


#ifndef _CPMAC_AR9_IF_H_
#define _CPMAC_AR9_IF_H_

#if defined(CONFIG_AR9)
/*--- #include <linux/skbuff.h> ---*/
/*--- #include <linux/wait.h> ---*/
/*--- #include <linux/if.h> ---*/

#include <ifx_gpio.h>
extern void ar9_setup_ext_phy_reset(int gpio, unsigned char en);
extern void reset_ext_gphy(int gpio);

extern void cpmac_ar9_if_rx(struct sk_buff *skb) __attribute__ ((weak));
extern void cpmac_ar9_set_dev(struct net_device *dev) __attribute__ ((weak));
extern void cpmac_ar9_open(void) __attribute__ ((weak));
extern int cpmac_ar9_ioctl(struct net_device *dev,
                           struct ifreq *ifr,
                           int cmd) __attribute__ ((weak));
#endif /*--- #if defined(CONFIG_AR9) ---*/

#endif /*--- #ifndef _CPMAC_AR9_IF_H_ ---*/


