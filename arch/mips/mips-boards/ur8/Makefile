#
# Carsten Langgaard, carstenl@mips.com
# Copyright (C) 2002 MIPS Technologies, Inc.  All rights reserved.
#
# ########################################################################
#
# This program is free software; you can distribute it and/or modify it
# under the terms of the GNU General Public License (Version 2) as
# published by the Free Software Foundation.
#
# This program is distributed in the hope it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
# for more details.
#
# You should have received a copy of the GNU General Public License along
# with this program; if not, write to the Free Software Foundation, Inc.,
# 59 Temple Place - Suite 330, Boston MA 02111-1307, USA.
#
# #######################################################################
#
# Makefile for the MIPS UR8 specific kernel interface routines
# under Linux.
#

obj-y						   := ur8_int.o \
								  ur8_setup.o \
								  ur8_clk.o \
								  ur8_irq_cpu.o \
								  ur8_sio.o \
								  ur8_vbus.o \
								  ur8_gpio.o \
								  ur8_reset.o \
								  ur8_ssi.o \
								  ur8_power.o \
								  ur8_mtd.o

obj-$(CONFIG_VLYNQ_SUPPORT)    += ur8_vlynq_init.o \
								  ur8_vlynq_irq.o

obj-$(CONFIG_PCI)    += 					  ur8_pci_irq.o \
								  ur8_pci_generic.o \
								  ur8_pci.o

