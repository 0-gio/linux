#
# Copyright (C) 2017 AVM GmbH <fritzbox_info@avm.de>
#

subdir-ccflags-y += -Wall -Wextra -Werror
subdir-ccflags-y += -I$(src)/include

obj-$(CONFIG_AVM_COREDUMP) += avm_coredump.o

avm_coredump-objs := \
	src/avm_coredump.o \
	src/coredump.o \
	src/logdump.o \
	src/net.o \
	src/conf.o

ifeq ($(CONFIG_ARCH_IPQ40XX),y)
avm_coredump-objs += arch/ipq40xx/net_ops.o
endif

ifeq ($(CONFIG_ATH79),y)
avm_coredump-objs += arch/atheros/net_ops.o
endif

