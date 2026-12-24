# Realtek Semiconductor Corp.
#
# bsp/Makefile
#     bsp Makefile
#
# Copyright (C) 2006-2012 Tony Wu (tonywu@realtek.com)
#

CPPFLAGS_vmlinux.lds := $(KBUILD_CFLAGS)	\
			-D"ZZ_DRAMSIZE_ZZ=16k"

#
# Sheipa
#
#core-y   += arch/mips/bsp/
#cflags-y += -Iinclude/asm-mips -Iarch/mips/bsp/

ifdef CONFIG_MIPS_CMP
load-y   += 0x80010000
else
load-y   += 0x80000000
endif
# 
extra-y  += vmlinux.lds

obj-y := prom.o setup.o irq.o timer.o serial.o bspgpio.o led-generic.o rtl_gpio.o pushbutton.o led-test.o

# Just for test request. Not necessary!
# obj-y += bsp_itc_mt.o
obj-y += bsp_dw.o

# For storing random crash log in SRAM
# obj-y += sram.o

#Because 1004k CPS has L2Cache unit, so we must handle it whether use it or not.
obj-y +=init_l2cache.o 
obj-$(CONFIG_RTL8685SB_BOARD_001) += board-001.o
obj-$(CONFIG_RTL8685SB_BOARD_003) += board-003.o
obj-$(CONFIG_RTL8685SB_BOARD_NFBI_MASTER) += board-master.o
#obj-$(CONFIG_PCI) += pci.o
obj-$(CONFIG_PCI) += rtk-pci.o
#obj-$(CONFIG_USB) += usb.o
obj-$(CONFIG_USB) += rtl_usb_phy.o
obj-$(CONFIG_SMP) += smp.o
obj-$(CONFIG_SOC_MIPS_CMP_BOOT) += cmp_init.o cmp.o
obj-$(CONFIG_CEVT_EXT) += cevt-ext.o
obj-$(CONFIG_POLICY_MANAGER) += policy-manager.o
obj-$(CONFIG_EARLY_PRINTK) += early-printk-8685sb.o
obj-$(CONFIG_SERIAL_8250) += 8250-platform.o
obj-$(CONFIG_GPIO_LED_TR068) += led-tr068.o 
ifdef CONFIG_PTM_BONDING
obj-$(CONFIG_DEV_xDSL) += adsl71_bonding.lib
else
obj-$(CONFIG_DEV_xDSL) += adsl71.lib
endif
obj-$(CONFIG_WPS_LED) += led-wps.o
obj-$(CONFIG_DSL_DYINGGASP) += dsl_dyinggasp.o
obj-$(CONFIG_LUNA_WDT_KTHREAD) += watchdog_kthread.o
obj-y += watchdog.o
obj-$(CONFIG_CMU) += rtk-cmu.o
obj-$(CONFIG_MIPS_IA_CORE_SLEEP) += core2_wait.o

EXTRA_AFLAGS := $(CFLAGS)
ARCH_VMLINUX  := arch/$(ARCH)/bsp/vmlinux.lds
