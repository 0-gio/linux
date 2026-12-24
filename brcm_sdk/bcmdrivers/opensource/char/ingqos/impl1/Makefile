# File: bcmdrivers/char/ingqos/bcm963xx/Makefile
#
# Makefile for the BCM63xx ingqos module
#

bcm_ingqos-objs   := ingqos.o
obj-$(CONFIG_BCM_INGQOS) += bcm_ingqos.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD)
ccflags-y += -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMBOARDPARMS_PATH)/$(BRCM_BOARD) $(EXTRA_CFLAGS_RDPA) $(INC_RDP_FLAGS)

ccflags-y += -Werror -Wfatal-errors 

# heatmap: Add bcm_asan hooks for desired files
ifneq ($(strip $(CONFIG_BCM_HEATMAP_BLOG)),)
CFLAGS_ingqos.o += $(HEATMAP_CFLAGS)
endif # CONFIG_BCM_HEATMAP_BLOG

clean:
	rm -f core *.ko *.o *.a *.s



