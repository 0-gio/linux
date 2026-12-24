#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
STACK			:= stack
STACK_ROOT		:= $(ISDN_BUILD_ROOT)/$(STACK)
ifeq ($(CONFIG_FBOX_UBIK2),0)
BLK				:= blk_ipac
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
BLK				:= blk_ubik2
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
BLK				:= blk_fpga
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
BLK				:= blk_fpgaisdn
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
BLK				:= blk_pcmlink
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
BLK				:= blk_delic
endif
BLK_ROOT		:= $(ISDN_BUILD_ROOT)/$(BLK)
E1_ROOT         := $(ISDN_BUILD_ROOT)/ebene1
OS_ROOT	        := $(ISDN_BUILD_ROOT)/os

EXTRA_CFLAGS	+= -I $(STACK_ROOT)/src/utils -I $(STACK_ROOT)/src -I $(BLK_ROOT)/src \
                   -I $(E1_ROOT)/src -I $(OS_ROOT)/src -mlong-calls \
			       -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
			       -D__AR7__ \
			       -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2) \
				   -DD1
# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.

ifeq ($(CONFIG_FBOX_UBIK2),5)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
EXTRA_CFLAGS    += -DCA_PRINTF=avm_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
EXTRA_CFLAGS    += -DCA_PRINTF=ubik2_DebugPrintf 
endif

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
ifeq ($(CONFIG_FBOX_FRITZX),y)
EXTRA_CFLAGS	+= -DFRITZX
endif
EXTRA_CFLAGS	+= -DC_PASSIV

###########################################################################################
#
##########################################################################################
EXTRA_CFLAGS	+= -DDTS -DMTRACE_ACTIVE -DTARGET_32BIT -DMODEM -DRD_LINUX -DJBIG_T85 -DRD_FRITZ -DRD_64KB
EXTRA_CFLAGS	+= -I$(MAIN_PATH)/analog/h -D__stdcall= -D__fastcall=


lib-$(CONFIG_FBOX_MODEM)		:= \
					alaw.o \
					cpu_spec.o \
					dftpc.o \
					ec.o \
					fft.o \
					hdlc_crc.o \
					l_analys.o \
					scram.o \
					shellmap.o \
					sine1024.o \
					v3490rx.o \
					v3490tx.o \
					v34_base.o \
					v34_dec.o \
					v34_enc.o \
					v34_v8.o \
					v34hd.o \
					v8.o \
					v90dig.o \
					vxx_rx.o \
					vxx_rxsc.o \
					vxx_tx.o \
					vxx_type.o 
