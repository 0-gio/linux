#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:22 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
STACK			:= stack
STACK_ROOT		:= $(ISDN_BUILD_ROOT)/$(STACK)

EXTRA_CFLAGS	+= -D_cdecl= -DE1_TimeBase=avm_time_base -DTARGET_32BIT -DC_PASSIV \
			       -D__AR7__ -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) -mlong-calls \
			       -I $(STACK_ROOT)/src -I $(STACK_ROOT)/src/utils -I $(STACK_ROOT)/src/newd2 \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)

ifeq ($(CONFIG_FBOX_UBIK2),0)
EXTRA_CFLAGS    += -DCA_PRINTF=printk 
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
EXTRA_CFLAGS    += -DCA_PRINTF=avm_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif

EXTRA_CFLAGS	+= -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG)

ifneq ($(CONFIG_FBOX_DEBUG),y)
EXTRA_CFLAGS	+= -DNDEBUG
else
EXTRA_CFLAGS	+= -DDEBUG
endif
ifeq ($(CONFIG_FBOX_FAX),y)
EXTRA_CFLAGS	+= -DFAX
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
EXTRA_CFLAGS	+= -DMODEM
endif
ifeq ($(CONFIG_FBOX_DTMF),y)
EXTRA_CFLAGS	+= -DDTMF
endif
ifeq ($(CONFIG_FBOX_PLC),y)
EXTRA_CFLAGS	+= -DPLC
endif
ifeq ($(CONFIG_FBOX_FRITZX),y)
EXTRA_CFLAGS	+= -DFRITZX
endif

lib-y			:= e1.o e1_conn.o e1_dchan.o e1_dummy.o e1_init.o e1_rx.o e1_tx.o \
			       e1_wrap.o e1_d2l.o i33.o i33_crc.o i33_rx.o i33_tx.o atm.o g711plc.o

