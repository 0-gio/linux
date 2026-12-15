#
# Makefile for the "cpmac" family network device drivers.
# Copyright (C) 2006,2007,2008,2009,2010 AVM GmbH <fritzbox_info@avm.de>
#
.PHONY: FORCE EXTRACT_SOURCE

EXTRA_CFLAGS := -DCPMAC_SIGNAL_CONGESTION -DCPPHY_USE_SWITCH
EXTRA_CFLAGS += -Wall -Wextra 
EXTRA_CFLAGS += -Werror
#EXTRA_CFLAGS += -Wformat=2 -Winit-self -Wswitch-enum -Wunused -Wstrict-aliasing=2 -Wundef -Wshadow
#EXTRA_CFLAGS += -Wsign-compare -Wstrict-prototypes -Wmissing-prototypes
#EXTRA_CFLAGS += -Wmissing-declarations -Wmissing-field-initializers
##EXTRA_CFLAGS += -Wswitch-default -Wpointer-arith -Wbad-function-cast -Wcast-qual -Wcast-align -Wconversion -Wpadded 
##EXTRA_CFLAGS += -Wredundant-decls -Wunsafe-loop-optimizations
EXTRA_CFLAGS += -DAVM_CPMAC_VERSION="\"`svn info $(src) | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"`  -  Revision `svnversion -cn $(src)`  -  `date +\"%a  %e.%m.%Y  %H:%M:%S\"` \""

NOTANGLE=notangle
NOWEAVE=noweave

# declare multi-module main driver.
obj-$(CONFIG_AVM_CPMAC)	+= avm_cpmac.o

# cpphy modules linked to cpmac part because of difficulties using separate lib.a for cpphy */
DRIVER_OBJECTS := cpmac_main.o cpmac_if.o cpphy_cppi.o cpphy_if.o \
				  cpphy_if_g.o cpphy_mdio.o cpphy_main.o cpphy_misc.o \
				  cpphy_adm6996.o cpphy_ar8216.o cpmac_eth.o \
				  cpphy_entry.o cpphy_ar8216_ar.o cpphy_mgmt.o \
				  cpmac_phys.o cpphy_switch.o \
				  cpmac_product_conf.o \
				  cpmac_ar9_if.o cpmac_fusiv_if.o cpmac_puma_if.o cpmac_virian_if.o \
				  cpmac_interface.o cpmac_proc.o cpmac_test.o

# cpphy_entry.o includes the build timestamp and version information and should
# be recreated on every compile run
.INTERMEDIATE: $(obj)/cpphy_entry.o

ifneq ($(CONFIG_IP_MULTICAST_FASTFORWARD),)
DRIVER_OBJECTS  += cpmac_multicast.o
endif

ifneq ($(CONFIG_IFX_3PORT_SWITCH),)
DRIVER_OBJECTS  += ifx_ar9/ifxmips_3port_eth_sw.o
endif

ifneq ($(CONFIG_IFX_7PORT_SWITCH),)
DRIVER_OBJECTS  += ifx_ar9/ifxmips_7port_eth_sw.o
endif

avm_cpmac-y := $(DRIVER_OBJECTS)

# NW_FILES lists all existing noweb files. SOURCE_FILES contains all source
# files that will be extracted from the noweb files. Preexisting or otherwise
# generated files like cpmac_product_conf.c must NOT be listed here!
NW_FILES := adm6996.nw copyright.nw cpgmac_f.nw cpmac_const.nw \
			cpmac_debug.nw cpmac_eth.nw cpmac_if.nw \
			cpmac_interface.nw cpmac_main.nw cpmac_priority.nw cpmac_proc.nw \
			cpmac_product_conf.nw \
			cpmac_reg.nw cpphy_adm6996.nw cpphy_ar8216.nw cpmac_phys.nw \
			cpphy_ar8216_ar.nw cpphy_const.nw cpphy_cppi.nw cpphy_entry.nw \
			cpphy_if.nw cpphy_if_g.nw cpphy_main.nw cpphy_mdio.nw cpphy_mgmt.nw \
			cpphy_misc.nw cpphy_switch.nw cpphy_types.nw linux_adm_reg.nw \
			linux_ar_reg.nw linux_avm_cpmac.nw mii_reg.nw tantos.nw xmac.nw \
			cpmac_ar9_if.nw cpmac_fusiv_if.nw cpmac_puma_if.nw cpmac_virian_if.nw \
			cpmac_multicast.nw cpmac_test.nw \
			cpmacconfig.nw

SOURCE_FILES := adm6996.h cpgmac_f.h \
				cpmac_const.h cpmac_debug.h cpmac_eth.c cpmac_eth.h \
				cpmac_fusiv_if.c cpmac_fusiv_if.h cpmac_if.c cpmac_if.h \
				cpmac_interface.h cpmac_interface.c \
				cpmac_main.c cpmac_main.h cpmac_priority.h \
				cpmac_multicast.c cpmac_multicast.h \
				cpmac_proc.h cpmac_proc.c \
				cpmac_product_conf.h \
				cpmac_ar9_if.c cpmac_ar9_if.h \
				cpmac_puma_if.c cpmac_puma_if.h \
				cpmac_virian_if.c cpmac_virian_if.h \
				cpmac_reg.h cpphy_adm6996.c \
				cpmac_phys.h cpmac_phys.c \
				cpmac_test.h cpmac_test.c \
				cpphy_adm6996.h cpphy_ar8216.c cpphy_ar8216.h cpphy_ar8216_ar.c \
				cpphy_const.h cpphy_cppi.c cpphy_cppi.h cpphy_entry.c \
				cpphy_if.c cpphy_if.h cpphy_if_g.c cpphy_if_g.h cpphy_main.c \
				cpphy_main.h cpphy_mdio.c cpphy_mdio.h cpphy_mgmt.c \
				cpphy_mgmt.h cpphy_misc.c cpphy_misc.h cpphy_switch.c \
				cpphy_switch.h cpphy_types.h linux_adm_reg.h linux_ar_reg.h \
				linux_avm_cpmac.h mii_reg.h tantos.h xmac.h \
				cpmacconfig.c

# The source code depends on the noweb files
#$(SOURCE_FILES:%=$(src)/%): $(NW_FILES:%.nw=$(src)/%.nw) FORCE
#	$(NOTANGLE) -R$(@F) -L $(NW_FILES:%.nw=$(src)/%.nw) | cpif $@




# The objects depend on the existence of the source code
# This is an "order only" dependency!
$(DRIVER_OBJECTS:%=$(obj)/%): | $(SOURCE_FILES:%=$(src)/%)

$(FRITZ_BOX_BUILD_DIR)/$(KERNEL_BUILD)/filesystem/include/linux/avm_cpmac.h: $(src)/linux_avm_cpmac.h 
	mkdir -p $(FRITZ_BOX_BUILD_DIR)/$(KERNEL_BUILD)/filesystem/include/linux 
	cp -f $(src)/linux_avm_cpmac.h $(FRITZ_BOX_BUILD_DIR)/$(KERNEL_BUILD)/filesystem/include/linux/avm_cpmac.h

# Create source files on demand
EXTRACT_SOURCE: $(SOURCE_FILES:%=$(src)/%) $(src)/cpmac_product_conf.c


extra-y	+= cpmacconfig

cpmacconfig-objs	:= cpmacconfig.o

CFLAGS_cpmacconfig.o  += $(shell xx=$(CROSS_COMPILE); echo "-isystem$${xx%/*}/../include")

$(src)/cpmacconfig: $(src)/cpmacconfig.o FORCE
	$(CROSS_COMPILE)gcc $(CFLAGS) $(CFLAGS_rzscontrol.o) -o $(src)/cpmacconfig $(src)/cpmacconfig.o
	$(CROSS_COMPILE)strip -s $(src)/cpmacconfig 
	if [ ! -d $(INSTALL_MOD_PATH)/sbin ]; then \
		echo "  MKDIR $(INSTALL_MOD_PATH)/sbin" ; \
		mkdir -p "$(INSTALL_MOD_PATH)/sbin" ; \
	fi
	cp $(src)/cpmacconfig $(INSTALL_MOD_PATH)/sbin

$(src)/cpmacconfig.o: $(src)/cpmacconfig.c
	$(CROSS_COMPILE)gcc $(CFLAGS) $(CFLAGS_cpmacconfig.o) -c -o $(src)/cpmacconfig.o $(src)/cpmacconfig.c

