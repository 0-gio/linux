
# Realtek Semiconductor Corp.
#
# bsp/Makefile
#     bsp Makefile
load-y   += 0x80000000

core-y   += arch/mips/rtl8686/
cflags-y += -I$(srctree)/arch/mips/rtl8686/

obj-y := setup.o irq.o prom.o promlib.o timer.o early-printk.o
obj-y += cevt-ext.o board.o rtl_gpio.o
obj-$(CONFIG_OF)  += of.o
obj-$(CONFIG_ARCH_HAS_PHYS_TO_DMA) += dma.o
#obj-$(CONFIG_PCI) += pci.o pci-fixup.o pci-ops.o
obj-$(CONFIG_EARLY_PRINTK) += early-printk.o
obj-$(CONFIG_LUNA_WDT_KTHREAD) += luna_watchdog.o

