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


#ifndef _CPPHY_MDIO_H_
#define _CPPHY_MDIO_H_

int cpmac_ar9_set_switch_register(unsigned int addr, unsigned int dat);
unsigned int cpmac_ar9_get_switch_register(unsigned int addr);
void cpphy_mdio_init_ar9(phy_number_t phy_number);
unsigned int cpphy_mdio_check_link_arx188(phy_number_t phy_number);
unsigned short mdio_read(unsigned short phy, unsigned short address);
unsigned short mdio_write(unsigned short phy, 
                          unsigned short address,
                          unsigned short value);
unsigned int cpphy_mdio_user_access_read(unsigned short regadr, unsigned short phyadr);
void cpphy_mdio_user_access_write(unsigned short regadr, 
                                  unsigned short phyadr, 
                                  unsigned short data);
void cpphy_mdio_phy_check_link(cpphy_mdio_t *mdio);
unsigned long cpphy_mdio_tick(void);
void cpphy_mdio_init_phy(phy_number_t phy_number);
void cpphy_mdio_init_AR8030(unsigned char phy_number);
void cpphy_mdio_init_AR8035(unsigned char phy_number);
void cpphy_mdio_init_11G(unsigned char phy_number);
unsigned int cpphy_mdio_check_link_AR8035(phy_number_t phy_number);
unsigned int cpphy_mdio_check_link_11G(phy_number_t phy_number);
void cpphy_mdio_init_vitesse(unsigned char phy_number);
unsigned int cpphy_mdio_check_link_vitesse(phy_number_t phy_number);
void cpphy_mdio_init(cpphy_global_t *cpphy_global);

#endif /*--- #ifndef _CPPHY_MDIO_H_ ---*/

