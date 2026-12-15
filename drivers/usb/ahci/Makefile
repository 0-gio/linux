#
# Makefile for AVM USB Host Controller Driver
#
# 20051020 =OS=		Inital hack
#

EXTRA_CFLAGS			:= -Idrivers/usb/core

# Much better name for a host controller, more in sync with
# uhci-hcd, ohci-hcd, ehci-hcd... :-)
# 
# obj-$(CONFIG_USB_AHCI)	+= ahci-hcd.o
# 
obj-$(CONFIG_USB_AHCI)		+= usbahcicore.o

usbahcicore-objs :=		ahci.o ahcireg.o ahciport.o ahciroothub.o \
				ahcimem.o ahcicopy.o ahciirq.o ahciurb.o
			
