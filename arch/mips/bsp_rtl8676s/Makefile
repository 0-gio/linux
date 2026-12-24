# Realtek Semiconductor Corp.
#
# Tony Wu (tonywu@realtek.com)
# Oct. 18, 2008
#

CPPFLAGS_vmlinux.lds += $(KBUILD_CFLAGS)        \
                        -D"ZZ_DRAMSIZE_ZZ=16K"

#core-y   += arch/rlx/bsp/
#cflags-y += -Iinclude/asm-rlx -Iarch/rlx/bsp/
load-y   += 0x80000000

extra-y  += vmlinux.lds

obj-y := prom.o setup.o irq.o timer.o serial.o promlib.o
obj-y += bspgpio.o led-generic.o pushbutton.o rtl_gpio.o rtl_usb_phy.o 8250-platform.o
obj-$(CONFIG_DEV_xDSL) += adsl76s.lib
obj-$(CONFIG_EOC) += netadsl.o
obj-$(CONFIG_CEVT_EXT) += cevt-ext.o
obj-$(CONFIG_RTL8676S_BOARD_001) += board-001.o
obj-$(CONFIG_GPIO_LED_TR068) += led-tr068.o
obj-$(CONFIG_WPS_LED) += led-wps.o
obj-y += watchdog.o
obj-$(CONFIG_PCI) += pci.o
obj-$(CONFIG_DSL_DYINGGASP) += dsl_dyinggasp.o
obj-$(CONFIG_HIGH_RES_TIMERS) += rlx-csrc.o

# 2010-11-19 paula
ifeq ($(CONFIG_RTL8672_SW_USB_LED), y)
obj-y    += led-usb.o
endif
obj-$(CONFIG_IRQ_POLL) += irq_poll.o

EXTRA_AFLAGS := $(CFLAGS)
ARCH_VMLINUX  := arch/$(ARCH)/bsp/vmlinux.lds

