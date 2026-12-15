#
# Makefile for the fastpath modules on top of IPv4.
#
obj-y += ip6_fastpath_core.o ip6_fastpath_api.o ip6mc_fastpath_core.o

EXTRA_CFLAGS += -I$(KERNEL_DIR)/include
ifneq ($(GCC_VERSION),3.4.6)
EXTRA_CFLAGS += -Wall -Werror -O2
endif
