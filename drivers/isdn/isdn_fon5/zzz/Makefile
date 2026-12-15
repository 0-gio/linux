#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################


MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

ifneq ($(CONFIG_CAPI_OSLIB),)
ISDN_BUILD_ROOT := $(TOPDIR)/drivers/isdn/isdn_$(CONFIG_FBOX)
ISDN_AB_ROOT	:= $(ISDN_BUILD_ROOT)/isdn_ab/src
E1_ROOT         := $(ISDN_BUILD_ROOT)/ebene1/src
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
ifeq ($(CONFIG_FBOX_PLC),y)
STACK_FEATURES		+= -DPLC
endif
ifneq ($(CONFIG_FBOX_DEBUG),y)
STACK_FEATURES      += -DNDEBUG
else
STACK_FEATURES		+= -DDEBUG
endif
endif

#
##########################################################################################
#  positionnen der libs
##########################################################################################
OSLIB			:= ../os/src
STACK			:= ../stack/src
EBENE1			:= ../ebene1/src
ifeq ($(CONFIG_FBOX_UBIK2),0)
BLOCK			:= ../blk_ipac/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
BLOCK			:= ../blk_ubik2/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
BLOCK			:= ../blk_fpga/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
BLOCK			:= ../blk_fpgaisdn/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
BLOCK			:= ../blk_pcmlink/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
BLOCK			:= ../blk_delic/src
endif
ISDN_AB			:= ../isdn_ab/src
DSS1            := ../stack/src/dss1
NEWD2           := ../stack/src/newd2
NTMODE          := ../stack/src/ntmode
C20LIB          := ../stack/src/c20lib

##########################################################################################
#  namen der libs
##########################################################################################
STACKLIBS       += $(STACK)/lib.a $(BLOCK)/lib.a $(DSS1)/lib.a $(C20LIB)/lib.a

ifeq ($(CONFIG_FBOX_UBIK2),0)
STACKLIBS		+= $(ISDN_AB)/lib.a
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
STACKLIBS		+= $(NEWD2)/lib.a $(NTMODE)/lib.a
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
STACKLIBS		+= $(ISDN_AB)/lib.a 
ifneq ($(CONFIG_FBOX_KILL_NT),y)
STACKLIBS		+= $(NEWD2)/lib.a
endif
STACKLIBS		+= $(NTMODE)/lib.a
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
STACKLIBS		+= $(ISDN_AB)/lib.a
ifneq ($(CONFIG_FBOX_KILL_NT),y)
STACKLIBS		+= $(NEWD2)/lib.a
endif
STACKLIBS		+= $(NTMODE)/lib.a
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
STACKLIBS		+= $(ISDN_AB)/lib.a
ifneq ($(CONFIG_FBOX_KILL_NT),y)
STACKLIBS		+= $(NEWD2)/lib.a
endif
STACKLIBS		+= $(NTMODE)/lib.a
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
STACKLIBS		+= $(ISDN_AB)/lib.a
STACKLIBS		+= $(NEWD2)/lib.a $(NTMODE)/lib.a
endif

STACKLIBS       += $(EBENE1)/lib.a $(STACK)/stack.a
ifeq ($(CONFIG_FBOX_UBIK2),3)
ifneq ($(CONFIG_FBOX_KILL_NT),y)
STACKLIBS       += $(NEWD2)/newd2.a 
endif
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
ifneq ($(CONFIG_FBOX_KILL_NT),y)
STACKLIBS       += $(NEWD2)/newd2.a 
endif
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
STACKLIBS       += $(NEWD2)/newd2.a 
endif

# ANALOGLIBS		:= a1dtmf.lib a1fax3.lib a1modem.lib a1uti.lib a1v110.lib \
# 			       a1v34.lib a1v42bis.lib
#
ifeq ($(CONFIG_FBOX_DTMF),y)
ANALOGLIBS		+= ../analog/dtmf/lib.a
endif
ifeq ($(CONFIG_FBOX_FAX),y)
ANALOGLIBS		+= ../analog/Fax/lib.a
endif
ifeq ($(CONFIG_FBOX_MODEM),y)
ANALOGLIBS		+= ../analog/Modem/lib.a
endif
ANALOGLIBS		+= ../analog/Uti/lib.a
ANALOGLIBS		+= ../analog/V110/lib.a
ifeq ($(CONFIG_FBOX_FAX),y)
ANALOGLIBS		+= ../analog/metav34/lib.a
endif
ifeq ($(CONFIG_FBOX_COMPRESSION),y)
ANALOGLIBS		+= ../analog/V42bis/lib.a
endif

##########################################################################################
#  os lib lokal uebersetzen
##########################################################################################
ifneq ($(CONFIG_CAPI_OSLIB),)
OBJS_SOURCE     := main.o

TARGET			:= "isdn_fbox_$(CONFIG_FBOX)"

EXTRA_CFLAGS += -I $(STACK_ROOT) -I $(STACK_ROOT)/utils -I $(STACK_ROOT)/mapper11 -I $(STACK_ROOT)/dss1 \
                -I $(STACK_ROOT)/newd2 -I $(E1_ROOT) -mlong-calls \
		        -I $(STACK_ROOT)/ntmode -I $(STACK_ROOT)/c20lib -I $(ISDN_AB_ROOT) \
			    -D_cdecl= -DTARGET_32BIT -DC_PASSIV -D__AR7__ \
			    -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) $(STACK_FEATURES) \
                -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)

# -save-temps    ANHÄNGEN AN EXTRA_CFLAGS, falls asm-Listing gewünscht.
 
EXTRA_CFLAGS	+= -D__$(TARGET)__ -DTARGET=\"$(TARGET)\" \
                   -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
                   -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)
else

OBJS_SOURCE		:= $(OSLIB)/main.o $(OSLIB)/driver.o $(OSLIB)/lib.o $(OSLIB)/tables.o \
			       $(OSLIB)/queue.o $(OSLIB)/tools.o $(OSLIB)/transparent.o 

OBJS_SOURCE		+= $(OSLIB)/libstub.o $(OSLIB)/io.o 

ifeq ($(CONFIG_FBOX_FAX),y)
OBJS_SOURCE		+= $(OSLIB)/heap.o
endif


TARGET			:= "isdn_fbox_$(CONFIG_FBOX)"
EXTRA_CFLAGS	:= -D__$(TARGET)__ -DTARGET=\"$(TARGET)\" \
                   -D__AR7__ -mlong-calls \
                   -DDEBUG_LEVEL=$(CONFIG_FBOX_DEBUG) \
                   -DCONFIG_VCTRLS_NUMBER=$(CONFIG_FBOX_VCTRLS_NUMBER) \
                   -DCONFIG_FBOX_UBIK2=$(CONFIG_FBOX_UBIK2)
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
			
##########################################################################################
#  alles zu sammen linken
##########################################################################################
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(TARGET).o
$(TARGET)-objs	= $(OBJS_SOURCE) $(STACKLIBS) $(ANALOGLIBS) 

$(TARGET).o: $(OBJS_SOURCE) $(STACKLIBS) $(ANALOGLIBS) 
.NOTPARALLEL: $(TARGET)-objs obj-$(CONFIG_ISDN_CAPI_FBOX) $(TARGET).o
	
.PHONY: $(MAIN_PATH)/os/src/driver_version.h

extra-y 	:= svnversion.h

$(src)/svnversion.h: 		
			$(ECHO) /*-- autogenerated svnversion.h ---*/ > $(src)/svnversion.h
			$(ECHO) "static char Version[] = \"`svn log $(src) --limit 1 | grep \|.*\|.* | grep "^r[0-9]\+" -o | tr -d r`\";"  >> $(src)/svnversion.h 
###################################################################################################################
#
#   vim: noexpandtab
#
###################################################################################################################
