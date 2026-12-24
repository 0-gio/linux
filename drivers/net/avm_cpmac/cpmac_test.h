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


#if !defined(_CPMAC_TEST_H_)
#define _CPMAC_TEST_H_

void cpmac_test_interprete_packet(struct sk_buff *skb, unsigned char instance);
cpmac_err_t cpmac_test_start(unsigned int pkt_size, unsigned int pkt_count);
int cpmac_test_lan_result(char *buffer, int count);
cpmac_err_t cpmac_test_init(unsigned char instance, unsigned char instance2);
cpmac_err_t cpmac_test_deinit(void);

#endif /*--- #if !defined(_CPMAC_TEST_H_) ---*/


