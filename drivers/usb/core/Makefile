# SPDX-License-Identifier: GPL-2.0
#
# Makefile for USB Core files and filesystem
#
ifeq ($(strip $(CONFIG_TCSUPPORT_CPU_ARMV8)),)
usbcore-y := usb.o ecnt_core.o usbphy.o hub.o hcd.o urb.o message.o driver.o
else
usbcore-y := usb.o ecnt_core.o hub.o hcd.o urb.o message.o driver.o
endif
usbcore-y += config.o file.o buffer.o sysfs.o endpoint.o
usbcore-y += devio.o notify.o generic.o quirks.o devices.o
usbcore-y += phy.o port.o

usbcore-$(CONFIG_OF)		+= of.o
ifeq ($(strip $(CONFIG_TCSUPPORT_MUH_TEST)),)
ifeq ($(strip $(CONFIG_TCSUPPORT_CPU_EN7580)),)
ifeq ($(strip $(CONFIG_TCSUPPORT_CPU_EN7528) $(CONFIG_TCSUPPORT_CPU_EN7523)),)
usbcore-$(CONFIG_USB_PCI)		+= hcd-pci.o
endif
endif
endif
usbcore-$(CONFIG_ACPI)		+= usb-acpi.o

usbcore-$(CONFIG_AVM_NET_TRACE)	+= avmusbtrace.o

obj-$(CONFIG_USB)		+= usbcore.o

obj-$(CONFIG_USB_LEDS_TRIGGER_USBPORT)	+= ledtrig-usbport.o
