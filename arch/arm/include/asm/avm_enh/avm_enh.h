/*
 *
 *   Copyright (C) 2016 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#ifndef __avm_enh_h__
#define __avm_enh_h__

/* for Piglet - serial_core.c */
#ifdef CONFIG_AVM_TTY_POLLING
struct polling_tty_port;

struct polling_tty_port *avm_tty_poll_acquire(const char *ttyname);
int  avm_tty_poll_configure(struct polling_tty_port *pport, int baud,
			    int parity, int bits, int flow);
void avm_tty_poll_release(struct polling_tty_port *pport);
int  avm_tty_poll_get_char(struct polling_tty_port *pport);
void avm_tty_poll_put_char(struct polling_tty_port *pport, unsigned char c);
#endif

/**
 * vmalloc.c
 */
unsigned long get_vmap_area(unsigned long addr, unsigned long *caller, unsigned long *size, unsigned long *vmflags);

/**
 * slab.c
 */
unsigned long get_kmemalloc_area(unsigned long addr, unsigned long *caller, const char **cache_name,
								 unsigned long *size, int *freed);
#endif/*--- #ifndef __avm_enh_h__ ---*/
