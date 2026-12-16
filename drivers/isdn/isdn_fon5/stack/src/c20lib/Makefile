#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

# Slightly more complex due to the presence of subdirectories...

ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
ISDN_AB			:= isdn_ab
ISDN_AB_ROOT	:= $(ISDN_BUILD_ROOT)/$(ISDN_AB)
E1_ROOT         := $(ISDN_BUILD_ROOT)/ebene1
STACK_ROOT      := $(ISDN_BUILD_ROOT)/stack/src

STACK_FEATURES		:=
ifeq ($(CONFIG_FBOX_COMPRESSION),y)
STACK_FEATURES		+= -DCOMPRESSION
endif
ifeq ($(CONFIG_FBOX_FAX),y)
STACK_FEATURES		+= -DFAX
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
STACK_FEATURES		+= -DMODEM
endif
ifeq ($(CONFIG_FBOX_DTMF),y)
STACK_FEATURES		+= -DDTMF
endif
ifeq ($(CONFIG_FBOX_FRITZX),y)
STACK_FEATURES		+= -DFRITZX
endif
ifneq ($(CONFIG_FBOX_DEBUG),y)
STACK_FEATURES      += -DNDEBUG
else
STACK_FEATURES		+= -DDEBUG
endif

EXTRA_CFLAGS += -I $(STACK_ROOT) -I $(STACK_ROOT)/utils -I $(STACK_ROOT)/mapper11 -I $(STACK_ROOT)/dss1 \
                -I $(STACK_ROOT)/newd2 -I $(E1_ROOT)/src -mlong-calls \
		        -I $(STACK_ROOT)/ntmode -I $(STACK_ROOT)/c20lib -I $(ISDN_AB_ROOT)/src \
			    -D_cdecl= -DTARGET_32BIT -DC_PASSIV -D__AR7__ \
			    -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) $(STACK_FEATURES) \
                -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)
# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.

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

lib-y		:= msg.o 00000024.o 00000025.o 00000026.o 00000027.o 00000028.o 00000029.o \
               00000030.o 00000031.o 00000032.o 00000033.o 00000034.o 00000035.o 00000036.o \
               00000037.o 00000038.o 00000039.o 00000040.o 00000041.o 00000042.o 00000043.o \
               00000044.o 00000045.o 00000046.o 00000047.o

