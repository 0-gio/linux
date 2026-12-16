#
# Copyright (c) 2011, Intel Corporation and its suppliers.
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
#       	-I $(INTELCE_LINUX_HEADER_DIR) -I$../include -I$(src)/../include

obj-y := pal_cppi41.o
obj-y += cru_ctrl.o
obj-y += cppi41_hw_mbox_if.o

ccflags-y :=	-DCONFIG_X86_AVALANCHE_SOC \
		-DCONFIG_TI_META_DATA\
		-DCONFIG_INET_LRO\
		-Werror
