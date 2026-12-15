#
# Makefile for the linux kernel.
#
#


# Common objects
obj-y 									:= time.o irq.o dma.o serial.o clock.o debug.o

# Board specific
obj-$(CONFIG_MACH_DAVINCI_EVM)  		+= board-evm.o i2c-emac.o 
obj-$(CONFIG_DAVINCI_MCBSP)				+= mcbsp.o
obj-$(CONFIG_I2C_DAVINCI)       		+= i2c-client.o
obj-$(CONFIG_MACH_DAVINCI_VLYNQ_AVM)	+=	vlynq_avm/	
obj-$(CONFIG_MACH_DAVINCI_VLYNQ_TI)		+=	vlynq_ti/

ifeq ($(CONFIG_LEDS),y)
obj-$(CONFIG_MACH_DAVINCI_EVM)			+= leds-evm.o
endif
