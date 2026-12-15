# File: arch\arm\mach-avalanche\ti_generic\boot_monitor\Makefile
#
# Makefile for the kernel boot monitor.
#
#
#
#  GPL LICENSE SUMMARY
#
#  Copyright(c) 2014-2018 Intel Corporation. All rights reserved.
#
#  This program is free software; you can redistribute it and/or modify
#  it under the terms of version 2 of the GNU General Public License as
#  published by the Free Software Foundation.
#
#  This program is distributed in the hope that it will be useful, but
#  WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
#  General Public License for more details.
#
#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software
#  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
#  The full GNU General Public License is included in this distribution
#  in the file called LICENSE.GPL.
#
#  Contact Information:
#    Intel Corporation
#    2200 Mission College Blvd.
#    Santa Clara, CA  97052
#
#


EXTRA_CFLAGS += -I$(srctree)/include/asm-arm/arch-avalanche/generic
EXTRA_CFLAGS += -I$(srctree)/include/linux
EXTRA_CFLAGS += -I$(srctree)/include/asm-arm/arch-avalanche/puma6

ccflags-y += -Werror

# for building object
obj-$(CONFIG_INTEL_BOOT_MONITOR) := boot_monitor.o

boot_monitor-objs := boot_monitor_drv.o

ifneq ($(CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE),)
	boot_monitor-objs += time_capture.o
endif

ifneq ($(CONFIG_AVAILABLE_MEM_MONITOR),)
	boot_monitor-objs += mem_capture.o
endif
