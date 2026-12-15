#####################################################################################
#
#   vim: noexpandtab
#
#####################################################################################
#   
#   Copyright (C) 2006 AVM GmbH <fritzbox_info@avm.de>
#
#   This program is free software; you can redistribute it and/or modify
#   it under the terms of the GNU General Public License as published by
#   the Free Software Foundation; either version 2 of the License, or
#   (at your option) any later version.
#
#   This program is distributed in the hope that it will be useful,
#   but WITHOUT ANY WARRANTY; without even the implied warranty of
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#   GNU General Public License for more details.
#
#   You should have received a copy of the GNU General Public License
#   along with this program; if not, write to the Free Software
#   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA 
# 
#####################################################################################

extra-y 	:= dio_fpapi.h

dect_io-objs	:= \
					dio_file.o


######################################################################################
obj-$(CONFIG_AVM_DECT_IO) += dect_io.o 

# EXTRA_CFLAGS	+= -g -ggdb -save-temps
EXTRA_CFLAGS		+= -DUSE_DECT_MONITOR

$(src)/dio_fpapi.h: $(src)/linux_dio_fpapi.h
	cp -vf $(src)/linux_dio_fpapi.h $(srctree)/../../filesystem/include/linux/dio_fpapi.h 

