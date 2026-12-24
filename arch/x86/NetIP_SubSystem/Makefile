#
# Copyright (c) 2011-2018, Intel Corporation and its suppliers.
#
# This program is free software; you can redistribute it and/or modify it
# under the terms and conditions of the GNU General Public License,
# version 2, as published by the Free Software Foundation.
#
# This program is distributed in the hope it will be useful, but WITHOUT
# ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
# FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License for
# more details.
#
# You should have received a copy of the GNU General Public License along with
# this program; if not, write to the Free Software Foundation, Inc., 
# 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
#
#

ccflags-y += -DPUMA7_PRE_SILICON
ccflags-y += -Werror
obj-$(CONFIG_NET_SUBSYSTEM) := netip_subsystem.o
netip_subsystem-objs += netip_subsystem_lld.o
netip_subsystem-objs += netip_subsystem_pm.o
netip_subsystem-objs += avalanche_intc.o
netip_subsystem-objs += netip_mem_util.o
netip_subsystem-objs += netip_subsystem_config.o
obj-$(CONFIG_NET_SUBSYSTEM_SYSFS) += netip_subsystem_sysfs.o
