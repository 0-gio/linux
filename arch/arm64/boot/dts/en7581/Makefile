# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#
ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_EN7581)),)
ifeq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7583)),)
ifeq ($(strip $(CONFIG_TCSUPPORT_KERNEL_API)),)
dtb-$(CONFIG_ARCH_ECONET) += $(DTB_FILE)
endif
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb2.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb3.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb4.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb5.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb6.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_evb99.dtb
dtb-$(CONFIG_ARCH_ECONET) += en7581_new_spi.dtb
endif
endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb
