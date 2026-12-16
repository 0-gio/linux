#
# Makefile for MMC/SD card drivers
#
#
# Includes Intel Corporation's changes/modifications dated: 2018.
# Changed/modified portions - Copyright (c) 2018, Intel Corporation.
#

ccflags-y += -Werror

obj-$(CONFIG_MMC_BLOCK)		+= mmc_block.o
mmc_block-objs			:= block.o queue.o
obj-$(CONFIG_MMC_TEST)		+= mmc_test.o

obj-$(CONFIG_SDIO_UART)		+= sdio_uart.o

