# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#
ifneq ($(CONFIG_TCSUPPORT_CPU_AN7583),)
obj-y += an7583/ecnt_scu_phy.o \
         an7583/ecnt_avs.o
ifeq ($(strip $(CONFIG_TCSUPPORT_KERNEL_API)),)
obj-y	+=	an7583/ecnt_thermal.o
endif
else
ifneq ($(CONFIG_TCSUPPORT_CPU_EN7581),)
obj-y += en7581/ecnt_scu_phy.o
ifeq ($(strip $(CONFIG_TCSUPPORT_KERNEL_API)),)
obj-y	+= en7581/ecnt_thermal.o \
	en7581/ecnt_avs.o
endif
endif
ifneq ($(CONFIG_TCSUPPORT_CPU_AN7552),)
obj-y += en7552/ecnt_scu_phy.o
ifeq ($(strip $(CONFIG_TCSUPPORT_KERNEL_API)),)
obj-y	+=	en7552/ecnt_thermal.o \
		en7552/ecnt_avs.o
endif
endif
endif
