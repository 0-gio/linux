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


#ifndef _CPMAC_PHYS_H_
#define _CPMAC_PHYS_H_

void cpmac_phys_init_AR8030(unsigned char phy_number);
void cpmac_phys_init_AR8035(unsigned char phy_number);
void cpmac_phys_link_status_11G(unsigned char  mdio_address,
                                unsigned char *link,
                                unsigned char *speed,
                                unsigned char *fullduplex);
void cpmac_phys_link_status_AR8035(unsigned char  mdio_address,
                                   unsigned char *link,
                                   unsigned char *speed,
                                   unsigned char *fullduplex);
void cpmac_phys_link_status_vitesse(unsigned char  mdio_address,
                                    unsigned char *link,
                                    unsigned char *speed,
                                    unsigned char *fullduplex);
void cpmac_phys_check_link_PHY(phy_number_t phy_number);
void cpmac_phys_init_11G(unsigned char phy_number);
void cpmac_phys_init_vitesse(unsigned char phy_number);
unsigned int cpmac_phys_AR8030_check_irq_status(phy_number_t phy_number);
unsigned int cpmac_phys_11g_check_irq_status(phy_number_t phy_number);
unsigned long cpmac_phys_poll_irq_status(void);

#endif /*--- #ifndef _CPMAC_PHYS_H_ ---*/

