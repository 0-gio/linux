obj-$(CONFIG_BCM_EXT_PWR_CTRL_DRV) += ext_pwr_ctrl_drv.o

ccflags-y += -Werror -Wfatal-errors
ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)  -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD)   -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) 
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/misc/itc_rpc/impl$(CONFIG_ITC_RPC_DRV_IMPL)

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean

