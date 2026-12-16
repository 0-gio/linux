#
# Makefile for the linux kernel.
#
#


# Object file lists.

obj-y 				:= time.o arch.o irq.o dma.o serial_davinci.o dma_osdep.o

ifeq ($(CONFIG_LEDS),y)
obj-$(CONFIG_MACH_DAVINCI_EVM)		+= leds-evm.o
endif
