#
# Makefile for linux/drivers/net/avalanche_usb
#
# 22 Aug 2002, Snehaprabha N <nsnehaprabha@telogy.com>
# Texas Instruments Avalanche USB Slave Driver module
#
include $(TOPDIR)/Rules.make

O_TARGET := avalanche_usb.o
obj-$(CONFIG_MIPS_AVALANCHE_USB) += avalanche_usb.o
list-multi      := avalanche_usb.o


avalanche_usb-objs :=     main/main.o \
			  main/netusb.o \
			  main/uhalwrap.o \
			  ti/usbs_ccu.o \
			  ti/usbs_dev.o \
			  ti/usbs_hw.o \
			  ti/usbs_listlib.o \
			  ti/usbs_pform.o  \
			  main/usbstring.o \
			  main/usbmac.o \
			  main/AtapiHandler.o \
			  main/accessiso.o \
			  main/usbcddrv.o

EXTRA_CFLAGS += -I$(TOPDIR)/drivers/net/avalanche_usb -I$(TOPDIR)/drivers/net/avalanche_usb/ti \
                -I$(TOPDIR)/drivers/net/avalanche_usb/main -DDEBUG_LEVEL_MASK=$(CONFIG_MIPS_AVALANCHE_USB_DEBUG)

include $(TOPDIR)/Rules.make

avalanche_usb.o:      $(avalanche_usb-objs)
	$(LD) -r -o $@ $(avalanche_usb-objs)

clean:
	rm -f core *.o *.a *.s


#---------------------------------------------------------------------------
# vim: noexpandtab
#---------------------------------------------------------------------------
# DO NOT DELETE
