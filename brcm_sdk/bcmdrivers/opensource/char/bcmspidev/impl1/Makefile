obj-$(CONFIG_BCM_SPIDEV_REV2) += bcmspidev_rev2.o

ccflags-y += -Werror -Wall
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -DEXPORT_SYMTAB
ccflags-y += -g

-include $(TOPDIR)/Rules.make

clean:
	rm -r core *.o *.a *.s .*.cmd *.ko

