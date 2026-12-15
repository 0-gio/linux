# 
# Makefile for the Linux network (ethercard) device drivers.
#

ifneq ($(CONFIG_RG_G3_SERIES),y)
obj-$(CONFIG_MODULE_BUILD_IN)+=sdk/
endif # !CONFIG_RG_G3_SERIES

obj-$(CONFIG_RTL8686NIC)+=nicDriver/

ifeq ($(CONFIG_MODULE_BUILD_IN),m) 
ifeq ($(CONFIG_RTK_L34_ENABLE),y)
obj-m +=romeDriver/
endif
else
obj-$(CONFIG_RTK_L34_ENABLE)+=romeDriver/
endif

ifeq ($(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE),y)
obj-$(CONFIG_RTK_L34_FLEETCONNTRACK_ENABLE)+=FleetConntrackDriver/
endif


all:
	$(MAKE) -C sdk all;
ifeq ($(CONFIG_RTL8686NIC),y)
	$(MAKE) -C nicDriver all;
endif
	$(MAKE) -C romeDriver all;
	$(MAKE) -C tr142 all;

install:
	$(MAKE) -C sdk install;
ifeq ($(CONFIG_RTL8686NIC),y)
	$(MAKE) -C nicDriver install;
endif
	$(MAKE) -C romeDriver install; 
	$(MAKE) -C tr142 install;

