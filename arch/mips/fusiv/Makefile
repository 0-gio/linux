# Copyright (C) 2006-2014 Ikanos Communications.
# 
# This program is free software; you can redistribute it and/or
# modify it under the terms of the GNU General Public License
# version 2 as published by the Free Software Foundation. 
#
#  Info : Makefile for MIPS32 core based Fusiv processor setup routines
#

obj-y := prom.o setup.o platform.o plat_time.o 

obj-$(CONFIG_FUSIV_VX185) += int-handler.o vx185_irq.o  
obj-$(CONFIG_FUSIV_VX585) += vx585_irq.o

obj-y += ikan_clk.o avm_hw_config.o fusiv_mtd.o
obj-$(CONFIG_FUSIV_VX185) += ikan_gpio_vx185.o 

