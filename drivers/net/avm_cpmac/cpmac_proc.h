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


#if !defined(_CPMAC_PROC_H_)
#define _CPMAC_PROC_H_

cpmac_err_t cpmac_proc_init(void);
void cpmac_proc_deinit(void);
void cpmac_proc_support_data(void);
cpmac_err_t cpmac_proc_debug_peek(void *ptr, unsigned int size, unsigned int length);
cpmac_err_t cpmac_proc_debug_poke(void *ptr, unsigned int size, unsigned int value);
void cpmac_proc_debug(cpphy_mdio_t *mdio, unsigned int value);

#endif /*--- #if !defined(_CPMAC_PROC_H_) ---*/


