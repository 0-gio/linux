#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

AVMNET_HDRS = ../include/avmnet_config.h ../include/avmnet_module.h ../include/mdio_reg.h

obj-$(CONFIG_LANTIQ_11G_PHY)	+= phy_11G.o
obj-$(CONFIG_WLAN_OFFLOAD_PHY)  += phy_wasp.o
obj-$(CONFIG_ATHRS27_PHY)       += avmnet_ar8326.o 
obj-$(CONFIG_ATHRF2_PHY)	    += avmnet_ar803x.o 
obj-$(CONFIG_MACH_QCA955x)	    += avmnet_ar8033.o 
obj-$(CONFIG_ATH_PLC_PHY)	    += phy_plc.o 

