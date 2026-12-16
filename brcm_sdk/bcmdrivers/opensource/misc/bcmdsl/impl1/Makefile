obj-$(CONFIG_BCM_DSL_DT) += bcmdsl.o 

ccflags-y += -Werror -Wfatal-errors
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean
