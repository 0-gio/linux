#
# Makefile for the USB Mass Storage device drivers.
#
# 15 Aug 2000, Christoph Hellwig <hch@caldera.de>
# Rewritten to use lists instead of if-statements.
#

O_TARGET	:= usbauth-driver.o

obj-$(CONFIG_USB_WLAN_AUTH)			+= usbauth.o

include $(TOPDIR)/Rules.make

#usbauth.o: usbauth.o
#	$(LD) -r -o $@ 
