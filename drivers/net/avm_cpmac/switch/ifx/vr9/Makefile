#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

avmnet_includes := ../../../include/avmnet_module.h ../../../include/avmnet_config.h

ifeq ($(CONFIG_IFX_ETHSW_API), y)
	AVM_SWI_API := n
else
#	AVM_SWI_API := y
#	obj-y += switch_api/
endif
AVM_SWI_API := n
 
obj-y	+= mac_vr9.o swi_vr9.o 
obj-y	+= ifxmips_ppa_datapath_vr9_common.o 

ifeq ($(CONFIG_VR9), y)
obj-m	+= ifxmips_ppa_datapath_vr9_e5.o 
obj-m	+= ifxmips_ppa_datapath_vr9_a5.o 
endif
