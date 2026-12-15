# Makefile for the bcm963xx board drivers
#

obj-$(CONFIG_BCM_SMCLOG_DRV) := smclog.o
smclog-y += ramlogrpc.o ramlogview.o

ccflags-y += -Werror -Wfatal-errors
ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD)  -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD)   -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) 
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/misc/itc_rpc/impl$(CONFIG_ITC_RPC_DRV_IMPL)

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean



##  erouter Makefile ##
#ccflags-y += -Werror -Wfatal-errors
#ccflags-y += -Idrivers/bcm_media_gw/include

#smclog-y += ramlogrpc.o ramlogview.o
#obj-$(CONFIG_BCM_SMCLOG) := smclog.o
