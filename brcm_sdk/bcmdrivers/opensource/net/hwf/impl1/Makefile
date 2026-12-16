# File: bcmdrivers/broadcom/net/hwf/impl1/Makefile
#
# Makefile for the HW Firewall module
#
bcm_hwf-objs := hwf.o hwf_limit.o hwf_ioctl.o
obj-$(CONFIG_BCM_HW_FIREWALL) += bcm_hwf.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD) 
ccflags-y += -I$(INC_BCMLIBS_PATH)
ccflags-y += -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMBOARDPARMS_PATH)/$(BRCM_BOARD) $(EXTRA_CFLAGS_RDPA) $(INC_RDP_FLAGS)
ccflags-y += -Werror -Wfatal-errors 

clean:
	rm -f core *.ko *.o *.a *.s

