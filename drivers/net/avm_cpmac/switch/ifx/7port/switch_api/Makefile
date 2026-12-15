#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

ifeq ($(CONFIG_IFX_ETHSW_API), y)
	AVM_SWI_API := n
else
    AVM_SWI_API := y
endif
 
obj-$(AVM_SWI_API) += ifx_ethsw_pce.o ifx_ethsw_vr9_reg_direct_access.o

