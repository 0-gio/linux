ccflags-$(CONFIG_USB_DWC3_DEBUG)	:= -DDEBUG
ccflags-$(CONFIG_USB_DWC3_VERBOSE)	+= -DVERBOSE_DEBUG

obj-$(CONFIG_USB_DWC3)			+= dwc3.o

dwc3-y					:= core.o

ifneq ($(filter y,$(CONFIG_USB_DWC3_HOST) $(CONFIG_USB_DWC3_DUAL_ROLE)),)
	dwc3-y				+= host.o
endif

ifneq ($(filter y,$(CONFIG_USB_DWC3_GADGET) $(CONFIG_USB_DWC3_DUAL_ROLE)),)
	dwc3-y				+= gadget.o ep0.o
endif

ifneq ($(CONFIG_DEBUG_FS),)
	dwc3-y				+= debugfs.o
endif



##
# Platform-specific glue layers go here
#
# NOTICE: Make sure your glue layer doesn't depend on anything
# which is arch-specific and that it compiles on all situations.
#
# We want to keep this requirement in order to be able to compile
# the entire driver (with all its glue layers) on several architectures
# and make sure it compiles fine. This will also help with allmodconfig
# and allyesconfig builds.
#
# The only exception is the PCI glue layer, but that's only because
# PCI doesn't provide nops if CONFIG_PCI isn't enabled.
##

## 20160118 AVM/VGJ Only compile the files that are needed;
## 20160307 AVM/NSC Ugly re-orderung for better upstream merging
ifeq ($(CONFIG_LTQ),)
obj-$(CONFIG_USB_DWC3)		+= dwc3-omap.o
endif
ifneq ($(CONFIG_LTQ),)
obj-$(CONFIG_USB_DWC3)		+= dwc3-ltq.o
endif
ifeq ($(CONFIG_AVM_KERNEL),)
obj-$(CONFIG_LTQ_CPUFREQ)	+= ltq_usb0_coc_drv.o
obj-$(CONFIG_LTQ_CPUFREQ)	+= ltq_usb1_coc_drv.o
endif
ifeq ($(CONFIG_LTQ),)
obj-$(CONFIG_USB_DWC3)		+= dwc3-exynos.o
endif

ifneq ($(CONFIG_PCI),)
	obj-$(CONFIG_USB_DWC3)		+= dwc3-pci.o
endif

