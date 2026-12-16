#
# Makefile for the hs_uart driver.
#

obj-$(CONFIG_BCM_HS_UART) += hs_uart_drv.o
hs_uart_drv-y := hs_uart.o hs_uart_bt.o
ifdef CONFIG_PLAT_BCM63XX_AMBA_PL081
hs_uart_drv-y += hs_uart_dma.o
endif

ccflags-y += -Werror -Wall
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -DEXPORT_SYMTAB
ccflags-y += -g

-include $(TOPDIR)/Rules.make

clean:
	rm -r core *.o *.a *.s .*.cmd *.ko
