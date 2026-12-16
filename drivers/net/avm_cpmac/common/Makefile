#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

obj-y	+= avmnet_config.o avmnet_common.o

obj-$(CONFIG_IP_MULTICAST_FASTFORWARD)	+= avmnet_multicast.o

extra-y		+= supportdata

quiet_cmd_install = INSTALL $< -> $@
      cmd_install = ( test -d $(dir $@) || mkdir -p $(dir $@) ) && cp -p $< $@

quiet_cmd_set_executable = CHMOD+x $@
      cmd_set_executable = chmod +x $@

ifeq ($(INSTALL_MOD_PATH),)
export INSTALL_MOD_PATH = $(realpath $(srctree)/../../filesystem)
$(info avmnet/common: Guessing INSTALL_MOD_PATH: $(INSTALL_MOD_PATH))
endif

$(INSTALL_MOD_PATH)/bin/supportdata.avmnet: $(srctree)/$(src)/supportdata.avmnet FORCE
	$(call if_changed,install)
	$(call if_changed,set_executable)

PHONY+=$(obj)/supportdata
$(obj)/supportdata: $(INSTALL_MOD_PATH)/bin/supportdata.avmnet
