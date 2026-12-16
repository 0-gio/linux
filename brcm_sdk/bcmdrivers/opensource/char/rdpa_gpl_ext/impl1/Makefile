# File: 
#
# Makefile for RDPA GPL EXT driver
#

obj-$(CONFIG_BCM_RDPA_GPL_EXT)	 := rdpa_gpl_ext.o
SRCS     := $(subst rdpa_gpl_ext.mod.c,,$(notdir $(shell ls $(src)/*.c)))
OBJS 	 := $(SRCS:.c=.o)
rdpa_gpl_ext-objs = $(OBJS)

ifeq ("$(CONFIG_BCM96858)" ,"y")
	PLATFORM=BCM6858
else ifeq ("$(CONFIG_BCM96856)" ,"y")
	PLATFORM=BCM6856
else ifeq ("$(CONFIG_BCM96855)" ,"y")
        PLATFORM=BCM6855
else ifeq ("$(CONFIG_BCM96888)" ,"y")
        PLATFORM=BCM6888
else
	PLATFORM=sim
endif


ccflags-y += $(INC_RDP_FLAGS)

#EXTRA_INCLUDES += -I$(INC_BDMF_PATH)/framework -I$(INC_BDMF_PATH)/system -I$(INC_BDMF_PATH)/system/linux -I$(INC_BDMF_PATH)/system/linux/ce
#EXTRA_INCLUDES += -I$(INC_BDMF_PATH)/platform/$(PLATFORM)
#EXTRA_INCLUDES += -I$(src)/include -I$(src)/include/$(PLATFORM)
ccflags-y += -Werror $(EXTRA_INCLUDES) $(EXTRA_DEFINES)
ccflags-y += -include $(RDPSDK_DIR)/drivers/rdpa_gpl/include/rdpa_api.h

-include $(TOPDIR)/Rules.make

clean:
	rm -rf `find . -name '*.[o,d]'`
	rm -rf `find . -name '*~'`
	rm -rf `find . -name '*.ko'`
	rm -rf rdpa_gpl_ext.mod.c modules.order Module.symvers .tmp_versions
	rm -rf `find . -name '.*.cmd'`
	rm -rf rdpa
