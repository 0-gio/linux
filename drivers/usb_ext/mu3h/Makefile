# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#
CONFIG_USB_MU3H=m
CONFIG_USB_MU3H_DRV=m

export CONFIG_USB_MU3H
export CONFIG_USB_MU3H_DRV

# obj-$(CONFIG_USB_MU3H)	+= mu3h_lib/
# obj-$(CONFIG_USB_MU3H_DRV)	+= mu3h_drv/

EXTRA_CFLAGS += -I$(srctree)/drivers/usb_ext/mu3h/mu3h_lib \
 		-I$(srctree)/drivers/usb_ext/mu3h/mu3h_drv \
                -I$(srctree)/drivers/usb_ext/mu3_phy

obj-$(CONFIG_USB) += xhci.o

xhci-y += mu3h_drv/xhci-hub.o mu3h_drv/xhci.o mu3h_drv/xhci-ring.o \
	mu3h_drv/xhci-dbg.o mu3h_drv/xhci-mem.o  mu3h_drv/xhci-plat.o

xhci-y += mu3h_lib/xhci-mtk.o mu3h_lib/xhci-mtk-power.o \
	mu3h_lib/xhci-mtk-scheduler.o

ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7583)),)
	obj-y += ../mu3_phy/mtk-phy_hook.o
	obj-y += ../mu3_phy/mtk-phy_7583.o
else
ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_EN7581)),)
	obj-y += ../mu3_phy/mtk-phy_hook.o
	obj-y += ../mu3_phy/mtk-phy_7581.o
else
ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7552)),)
	obj-y += ../mu3_phy/mtk-phy_hook.o
	obj-y += ../mu3_phy/mtk-phy_7552.o
else
	obj-y += ../mu3_phy/mtk-phy.o
endif
endif
endif

#obj-$(CONFIG_USB_MU3H_TEST_DRV)	+= mu3h_test_drv/


