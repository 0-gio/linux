MODNAME := bcm_memc
$(MODNAME)-objs := bcm_memc.o

ifeq ($(strip $(CONFIG_BCM_DDR_SELF_REFRESH_PWRSAVE)), y)
$(MODNAME)-objs += bcm_ddr_sr.o 
endif

ccflags-y += -Wall -Werror -Wfatal-errors
ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)
ccflags-y += -I$(BRCMDRIVERS_DIR)/broadcom/include/bcm963xx

obj-$(CONFIG_BCM_MEMC) += $(MODNAME).o

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean