#
# Makefile for the tc module
#

bcm_tc-objs   := tc_drv.o tc_ingress.o runner.o
obj-$(CONFIG_BCM_TC) += bcm_tc.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD)
ccflags-y += -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMBOARDPARMS_PATH)/$(BRCM_BOARD) $(EXTRA_CFLAGS_RDPA) $(INC_RDP_FLAGS)

ccflags-y += -I$(INC_BRCMDRIVER_PRIV_PATH)/bcm963xx
ccflags-y += $(EXTRA_INCLUDES) $(INC_RDP_FLAGS)
ccflags-y += -Werror -Wall

clean:
	rm -f core *.ko *.o *.a *.s
