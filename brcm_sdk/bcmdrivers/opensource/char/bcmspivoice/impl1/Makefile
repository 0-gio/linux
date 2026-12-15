obj-$(CONFIG_BCM_SPIDEV_VOICE) += bcmspidev_voice.o

ccflags-y += -Werror -Wall
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)
ccflags-y += -DEXPORT_SYMTAB

-include $(TOPDIR)/Rules.make

clean:
	rm -r core *.o *.a *.s .*.cmd *.ko
