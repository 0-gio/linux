obj-$(CONFIG_BCM_PHY_DIAG) += bcmdiagdd.o 

bcmdiagdd-objs += BcmDiagDrv.o BcmDiag.o

#SUPPORT_SERDESDRV_GDB=y
ifneq ($(filter y, $(BRCM_PHY_DIAG_SERDES_PCIE) $(BRCM_PHY_DIAG_SERDES_ETH)),)
bcmdiagdd-objs += BcmDiagSerdes.o
ifeq "$(SUPPORT_SERDESDRV_GDB)" "y"
bcmdiagdd-objs += BcmDiagSerdesGdbStub.o
ccflags-y += -DSUPPORT_SERDESDRV_GDB
endif
endif
ccflags-y += -Werror -Wfatal-errors
ccflags-y += ${BUILD_DSL_FLAGS}
ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD)

ifneq "$(findstring 63138,$(BRCM_CHIP))$(findstring 63148,$(BRCM_CHIP))$(findstring 63158,$(BRCM_CHIP))$(findstring 63178,$(BRCM_CHIP))" ""
ccflags-y += -DADSLDRV_LITTLE_ENDIAN
endif

clean:
	rm -f core *.o *.a *.s .*.cmd *.ko
.PHONY: clean
