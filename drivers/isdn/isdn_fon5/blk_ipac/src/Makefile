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
EBENE1			:= ebene1
EBENE1_ROOT		:= $(ISDN_BUILD_ROOT)/$(EBENE1)
BLOCK			:= blk_ipac
BLOCK_ROOT		:= $(ISDN_BUILD_ROOT)/$(BLOCK)
ISDN_AB			:= isdn_ab
ISDN_AB_ROOT	:= $(ISDN_BUILD_ROOT)/$(ISDN_AB)
OS  			:= os
OS_ROOT	        := $(ISDN_BUILD_ROOT)/$(OS)

EXTRA_CFLAGS	+= -I $(BLOCK_ROOT)/src -I $(STACK_ROOT)/src -I $(STACK_ROOT)/src/utils -I $(EBENE1_ROOT)/src \
                   -I $(ISDN_AB_ROOT)/src -I $(OS_ROOT)/src -mlong-calls \
			       -DE1_TimeBase=avm_time_base -DTARGET_32BIT -D_cdecl= -DCONTROLLER_FCC \
			       -DC_PASSIV -D__AR7__ -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
			       -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)

ifeq ($(CONFIG_FBOX_UBIK2),0)
EXTRA_CFLAGS    += -DECHO_CANCEL -DCA_PRINTF=printk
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

ifeq ($(CONFIG_FBOX_VCTRLS_NUMBER),5)
EXTRA_CFLAGS		+= -DNT_MODE -DECHO_CANCEL
endif
ifeq ($(CONFIG_FBOX_FAX),y)
EXTRA_CFLAGS		+= -DFAX
endif
ifneq ($(CONFIG_FBOX_DEBUG),y)
EXTRA_CFLAGS        += -DNDEBUG -DNO_BLK_DEBUG 
#//EXTRA_CFLAGS        += -DDEBUG -DCA_PRINTF=printk
else
EXTRA_CFLAGS		+= -DDEBUG
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
EXTRA_CFLAGS		+= -DMODEM
endif
ifeq ($(CONFIG_FBOX_DTMF),y)
EXTRA_CFLAGS		+= -DDTMF
endif
ifeq ($(CONFIG_FBOX_PLC),y)
EXTRA_CFLAGS		+= -DPLC
endif
ifeq ($(CONFIG_FBOX_FRITZX),y)
EXTRA_CFLAGS		+= -DFRITZX
endif

lib-y			    := blk_act.o blk_init.o blk_irq.o blk_isac.o blk_rx.o blk_tx.o blk_pcm.o \
				revpcm.o fft.o intecho.o echok.o echo.o 
ifeq ($(CONFIG_FBOX_UBIK2),4)
lib-y			    += blk_dect.o spi_ebene2.o
endif

