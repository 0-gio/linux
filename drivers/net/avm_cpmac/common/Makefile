#
# Makefile for the avmnet infrastructure core modules
# Copyright (C) 2011 AVM GmbH <fritzbox_info@avm.de>
#

EXTRA_CFLAGS += -DAVMNET_VERSION="\"`svn info $(src)/.. | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"`  -  Revision `svnversion -cn $(src)`  -  `date +\"%a  %e.%m.%Y  %H:%M:%S\"` \""

obj-y	+= avmnet_config.o avmnet_common.o

# avmnet_config.o includes the build timestamp and version information and
# should be recreated on every compile run
.INTERMEDIATE: $(obj)/avmnet_config.o

