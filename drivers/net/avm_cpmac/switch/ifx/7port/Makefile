
avmnet_includes := ../../../include/avmnet_module.h ../../../include/avmnet_config.h

ifeq ($(CONFIG_IFX_ETHSW_API), y)
	AVM_SWI_API := n
else
#	AVM_SWI_API := y
#	obj-y += switch_api/
endif
AVM_SWI_API := n
 
obj-y	+= mac_7port.o swi_7port.o ifxmips_ppa_datapath_7port_common.o 