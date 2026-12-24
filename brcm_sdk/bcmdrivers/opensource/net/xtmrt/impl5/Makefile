# File: bcmdrivers/opensource/net/xtmrt/Makefile
#
# Makefile for the BCM63xx bcmxtmrt driver.
#

obj-$(CONFIG_BCM_XTMRT) += bcmxtmrtdrv.o

#Common files across platforms
bcmxtmrtdrv-objs := bcmxtmrt.o bcmxtmrtbond.o xtmrt_cfg.o

ifneq ($(CONFIG_BCM_ARCHER),)
ccflags-y += -DCONFIG_BCM_ARCHER
bcmxtmrtdrv-objs += xtmrt_archer.o
endif

ifneq ($(CONFIG_BCM_RDPA),)
bcmxtmrtdrv-objs += xtmrt_runner.o xtmrt_runner_ex.o
endif

bcmxtmrtdrv-objs += xtmrt_dbg.o

ccflags-y += ${BUILD_DSL_FLAGS}

ifeq ($(strip $(BRCM_DRIVER_ADSL)),)
ccflags-y += -DNO_XDSL_MODULE
endif

ccflags-y += -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(INC_BRCMBOARDPARMS_PATH)/$(BRCM_BOARD) \
-I$(INC_BRCMSHARED_PRIV_PATH)/$(BRCM_BOARD) -I$(INC_BRCMDRIVER_PRIV_PATH)/$(BRCM_BOARD) -DDPERF_MON_BONDING_US -DDPTMBOND_US_PRIO_TRAFFIC_SPLIT
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/net/enet/shared
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/net/xtmrt/impl$(CONFIG_BCM_XTMRT_IMPL)

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_63158_63146_),)
ccflags-y += $(INC_RDP_FLAGS)
ccflags-y += -I$(INC_RDPA_MW_PATH) 
endif

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_63158_),)
ccflags-y += -DHOST_PATH_ADD_BOND_HDR
endif

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_63146_),)
ccflags-y += -DHW_ACCEL_MIRRORING
endif

ccflags-y += -Werror -Wfatal-errors 
ifeq "$(BRCM_PHY_LOOPBACK)" "y"
ccflags-y += -DPHY_LOOPBACK
endif

ifneq ($(strip $(BCM_RDPA_TM_C)),)
CFLAGS += -DTM_C_CODE
endif

ifneq ($(strip $(BRCM_DRIVER_TC)),)
ccflags-y += -DXTMRT_TC_INGRESS_CONFIG
endif

ccflags-y += -DDUMP_DATA -DDFRAGMENT_ALIGNMENT_32BIT_DEBUG

#Uncomment the below line to enable XTM_DEBUG_PHY_VECTOR_PKTS
#ccflags-y += -DXTM_DEBUG_PHY_VECTOR_PKTS

EXTRA_CFLAGS += -DFRITZ_OS

clean:
	rm -f core *.o *.a *.s
