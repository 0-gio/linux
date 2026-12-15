#############################################
# Makefile: automaticly genereated by /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/init_isdn
#           Do 28. Jul 10:25:23 CEST 2011
#############################################
EXTRA_CFLAGS := -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include
#############################################

#############################################
MAIN_PATH := /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5
include $(MAIN_PATH)/FBox.mak

EXTRA_CFLAGS	+= -isystem $(AR7BIN_HOME)/$(KERNEL_LAYOUT)/include

#O_TARGET		:= vmlinux-obj.o

# Directories and the like...
# 
ifeq ($(CONFIG_CAPI_OSLIB),)
OSLIB			:= os/src
endif
STACK			:= stack/src
EBENE1			:= ebene1/src

ifeq ($(CONFIG_FBOX_UBIK2),0)
BLOCK			:= blk_ipac/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),1)
BLOCK			:= blk_ubik2/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
BLOCK			:= blk_fpga/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
BLOCK			:= blk_fpgaisdn/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
BLOCK			:= blk_pcmlink/src
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
BLOCK			:= blk_delic/src
endif

ISDN_AB			:= isdn_ab/src
DSS1            := $(STACK)/dss1
NEWD2           := $(STACK)/newd2
NTMODE          := $(STACK)/ntmode
C20LIB          := $(STACK)/c20lib

##########################################################################################
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(STACK)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(EBENE1)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(BLOCK)/
ifeq ($(CONFIG_FBOX_UBIK2),0)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(ISDN_AB)/
endif

obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(DSS1)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(C20LIB)/

ifeq ($(CONFIG_FBOX_UBIK2),1)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NEWD2)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NTMODE)/
endif
ifeq ($(CONFIG_FBOX_UBIK2),2)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(ISDN_AB)/
ifneq ($(CONFIG_FBOX_KILL_NT),y)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NEWD2)/
endif
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NTMODE)/
endif
ifeq ($(CONFIG_FBOX_UBIK2),3)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(ISDN_AB)/
ifneq ($(CONFIG_FBOX_KILL_NT),y)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NEWD2)/
endif
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NTMODE)/
endif
ifeq ($(CONFIG_FBOX_UBIK2),4)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(ISDN_AB)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NEWD2)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NTMODE)/
endif
ifeq ($(CONFIG_FBOX_UBIK2),5)
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(ISDN_AB)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NEWD2)/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= $(NTMODE)/
endif


###################################################################################################################
#  final link
###################################################################################################################
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= analog/
obj-$(CONFIG_ISDN_CAPI_FBOX)	+= zzz/

.NOTPARALLEL: obj-$(CONFIG_ISDN_CAPI_FBOX)

###################################################################################################################
#
#   vim: noexpandtab
#
###################################################################################################################
