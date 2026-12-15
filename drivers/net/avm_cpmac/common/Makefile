#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

EXTRA_CFLAGS += -DAVMNET_VERSION="\"`svn info $(src)/.. | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"`  -  Revision `svnversion -cn $(src)/..`  -  `date +\"%a  %e.%m.%Y  %H:%M:%S\"` \""

obj-y	+= avmnet_config.o avmnet_common.o

obj-$(CONFIG_IP_MULTICAST_FASTFORWARD)	+= avmnet_multicast.o

extra-y		+= supportdata 

# avmnet_config.o includes the build timestamp and version information and
# should be recreated on every compile run
.INTERMEDIATE: $(obj)/avmnet_config.o


$(src)/supportdata: $(src)/supportdata.avmnet FORCE
	mkdir -p $(INSTALL_MOD_PATH)/bin/
	cp $(src)/supportdata.avmnet $(INSTALL_MOD_PATH)/bin/supportdata.avmnet
	chmod +x $(INSTALL_MOD_PATH)/bin/supportdata.avmnet

