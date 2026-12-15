# Makefile for the bcm963xx board drivers
#


ifneq ($(strip $(BRCM_IKOS)),)
obj-y := board_ikos.o board_dt.o shared_utils.o
else
obj-y := board.o bcm63xx_flash.o board_flash_api.o board_flash_common.o \
	board_wl.o board_proc.o board_image.o board_util.o board_dt.o\
	board_ioctl.o shared_utils.o board_nvram.o

#obj-$(CONFIG_KEYS) += bcm63xx_keyctl.o
obj-$(CONFIG_BCM_ROOTFS_SQUASHFS_HASH) += bcm63xx_sec.o

ifneq ($(strip $(CONFIG_MTD_NAND)),)
	ccflags-y += -DBUILD_NAND
endif

ifneq ($(strip $(CONFIG_SERIAL_BCM63XX_CONSOLE)),)
	ccflags-y += -DBRCM_SERIAL_CONSOLE
endif

ifneq ($(strip $(CONFIG_BCM_FTTDP)),)
    obj-y += xdsl_distpoint.o
endif

ifneq ($(strip $(CONFIG_BCM_QEMU_SIM)),)
    obj-y += board_qemu_sim.o
endif

endif

ifneq ($(strip $(CONFIG_COMPAT)),)
    obj-y += compat_board.o
endif

 ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68880_6837_),) # [DM XXX]stub for OTP and PMC API;s
	obj-y += temp_board_smc_api.o
endif 

ccflags-y += -DAVM_URLADER_MAC

ccflags-y += -DBRCM_BOARD_ID=\"$(BRCM_BOARD_ID)\" 
ccflags-y += -DBRCM_NUM_MAC_ADDRESSES=$(BRCM_NUM_MAC_ADDRESSES)
ccflags-y += -DBRCM_BASE_MAC_ADDRESS=\"$(BRCM_BASE_MAC_ADDRESS)\"
ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMSHARED_PUB_PATH)/../flash 
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -Werror -Wfatal-errors
ccflags-y += -g

ifneq ($(strip $(CONFIG_BCM_WLAN)),)
	ccflags-y += -DWIRELESS
endif

-include $(TOPDIR)/Rules.make

clean:
	rm -f core *.o *.a *.s

