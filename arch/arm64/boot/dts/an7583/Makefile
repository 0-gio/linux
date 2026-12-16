# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#
ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7583)),)
dtb-$(CONFIG_ARCH_ECONET) += an7583.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb1.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb2.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb3.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb4.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb5.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb6.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb7.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb8.dtb
dtb-$(CONFIG_ARCH_ECONET) += an7583_evb99.dtb
endif

always		:= $(dtb-y)
subdir-y	:= $(dts-dirs)
clean-files	:= *.dtb
