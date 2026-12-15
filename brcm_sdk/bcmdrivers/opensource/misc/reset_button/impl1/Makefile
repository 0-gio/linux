obj-$(CONFIG_BCM_RESET_BUTTON) += reset_button.o
ccflags-y += -Werror -Wfatal-errors
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)

ifneq ($(strip $(CONFIG_BCM_WLAN)),)
    ccflags-y += -DWIRELESS
endif
 
clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean
