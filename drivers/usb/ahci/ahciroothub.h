/*---------------------------------------------------------------------------*\
 *   
 *   Copyright (C) 2006 AVM GmbH <fritzbox_info@avm.de>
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
\*---------------------------------------------------------------------------*/

#if !defined (_ahciroothub_h_)
#define _ahciroothub_h_

#include "ahcidriver.h"

/*---------------------------------------------------------------------------*\
	submit and unlink functions for root hub
\*---------------------------------------------------------------------------*/
extern int ahci_rh_submit_urb (urb_t * urb);
extern int ahci_rh_unlink_urb (urb_t * urb);

extern int ahci_init_root_hub (struct ahci_struct * pahci);
extern int ahci_deinit_root_hub (struct ahci_struct * pahci);

#endif
