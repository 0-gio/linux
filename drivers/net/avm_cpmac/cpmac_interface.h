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


#if !defined(_CPMAC_INTERFACE_H_)
#define _CPMAC_INTERFACE_H_

#include <linux/avm_event.h>
#include "cpmac_if.h"
#include "cpphy_types.h"

void cpmac_interface_check_link_dummy(phy_number_t phy_number);
unsigned int cpmac_interface_print_link_state_output(unsigned char *output, unsigned int length);
void cpmac_interface_print_link_state(void);
void cpmac_interface_port_update(unsigned char                  port, 
                                 unsigned char                  link,
                                 enum _avm_event_ethernet_speed speed,
                                 unsigned char                  fullduplex);
void cpmac_interface_event_update(void);
cpmac_err_t cpmac_interface_event_init(void);
void cpmac_interface_event_deinit(void);

#endif /*--- #if !defined(_CPMAC_INTERFACE_H_) ---*/


