#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

bin-part		:= libstub.o io.o
ifeq ($(CONFIG_FBOX_FAX),y)
bin-part		+= heap.o
endif
oss-part		:= main.o driver.o lib.o tables.o queue.o tools.o transparent.o
lib-y			:= $(oss-part) $(bin-part) 

TARGET			:= "isdn_fbox"
EXTRA_CFLAGS	:= -D__$(TARGET)__ -DTARGET=\"$(TARGET)\" \
                   -D__AR7__ -mlong-calls \
                   -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
                   -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)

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

ifeq ($(CONFIG_FBOX_FAX),y)
EXTRA_CFLAGS	+= -DCONFIG_FBOX_FAX=$(CONFIG_FBOX_FAX) 
endif

ifeq ($(CONFIG_FBOX_VCTRLS),y)
EXTRA_CFLAGS		+= -D__AR7_VCTRLS__
endif

ifneq ($(CONFIG_FBOX_DEBUG),y)
EXTRA_CFLAGS		+= -DNDEBUG 
else
EXTRA_CFLAGS		+= -DDEBUG 
endif

