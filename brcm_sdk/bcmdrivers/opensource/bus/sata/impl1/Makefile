obj-$(CONFIG_BCM_BCA_SATA) += bcm_bca_sata.o
ccflags-y += -Werror -Wfatal-errors
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)/pmc
ccflags-y += -I$(KERNEL_DIR)/drivers/ata

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean
