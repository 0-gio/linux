# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#

ifeq ($(CONFIG_TCSUPPORT_NEW_SPI),)
obj-$(CONFIG_MTD_NAND_RALINK)	+= rt_nand.o
obj-$(CONFIG_TCSUPPORT_NAND_BMT)	+= bmt.o

rt_nand-objs = ralink_nand.o nand_verify.o gdma.o
endif
