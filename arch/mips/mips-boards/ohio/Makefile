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
# Makefile for the MIPS OHIO specific kernel interface routines
# under Linux.
#

obj-y						   := ohio_int.o \
								  ohio_setup.o \
								  ohio_clk.o \
								  ohio_irq_cpu.o \
								  ohio_sio.o \
								  ohio_gpio.o \
								  ohio_reset.o \
								  ohio_ssi.o \
								  ohio_power.o

obj-$(CONFIG_VLYNQ_SUPPORT)    += ohio_vlynq_init.o \
								  ohio_vlynq_irq.o
