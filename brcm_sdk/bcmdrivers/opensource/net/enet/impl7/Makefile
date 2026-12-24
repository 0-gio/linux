#
# Makefile for the enetx driver
#

NAME = bcm_enet

obj-$(CONFIG_BCM_ENET) = $(NAME).o

obj-y += enet_ingress/

ccflags-y += -g
ccflags-y += -Werror

ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/include/bcm963xx
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/include/bcm963xx/pmc
ccflags-y += -I$(BRCMDRIVERS_DIR)/broadcom/include/bcm963xx
ccflags-y += -I$(KERNEL_DIR)/net/bridge

$(NAME)-objs += enet_swqueue.o
ifneq ($(strip $(CONFIG_BCM_PKTFWD)),)
ccflags-y += -DBCM_PKTFWD

ifneq ($(strip $(CONFIG_BCM_WKB)),)
    EXTRA_CFLAGS += -DBCM_WKB
endif # CONFIG_BCM_WKB

ifneq ($(strip $(CONFIG_BCM_EAPFWD)),)
ccflags-y += -DBCM_EAPFWD
endif

else # ! CONFIG_BCM_PKTFWD

ifneq ($(strip $(CONFIG_BCM_HND_EAP)),)
ccflags-y += -DBCM_ENET_FLCTL_LITE
$(NAME)-objs += flctl_lite.o
endif

endif # ! CONFIG_BCM_PKTFWD

ifneq ($(CONFIG_BCM_ARCHER),)
ifneq ($(strip $(CONFIG_BCM_CROSSBOW_FULL_OFFLOAD)),)
$(NAME)-objs += crossbow_enet.o
else
$(NAME)-objs += archer_enet.o
endif
ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/char/archer/impl1
ccflags-y += -DARCHER_DEVICE
else
ccflags-y += -DEMBEDDED_BRCMTAG_TX_INSERT
ccflags-y += -DEMBEDDED_BRCMTAG_RX_REMOVE
endif

$(NAME)-objs += enet.o port.o mux_index.o port_types.o port_group.o
enet_objs-$(CONFIG_BLOG) += enet_blog.o
enet_objs-$(CONFIG_BCM_KERNEL_BONDING) += enet_bonding.o
enet_objs-$(CONFIG_BCM_KERNEL_TEAM) += enet_bonding.o

ifneq ($(strip $(CONFIG_BCM_XDP)),)
$(NAME)-objs += enet_xdp.o
endif


ifneq ($(strip $(CONFIG_BCM_NFT_OFFLOAD)),)
$(NAME)-objs += fm_nft.o

ifneq (,$(filter $(BRCM_CHIP),6858 6856 6855 6888 68880 6837))
ifneq (,$(filter $(BRCM_CHIP),6858 6856))
$(NAME)-objs += fm_nft_rnr_4g.o
else
$(NAME)-objs += fm_nft_rnr_6g.o
endif
$(NAME)-objs += fm_nft_rnr.o
endif

ifneq ($(strip $(CONFIG_BCM_XDP)),)
$(NAME)-objs += fm_nft_xdp.o
endif
endif

ccflags-y += -I$(BRCMDRIVERS_DIR)/opensource/phy
$(NAME)-objs += dt_parsing.o

# proc interface
$(NAME)-objs += bcmenet_proc.o
ccflags-y += -DENET_PROC
enet_objs-$(CONFIG_BRCM_QEMU) += bcmenet_proc_qemu.o

# Debug capability rx cpu traffic; depends on proc interface
# ccflags-y += -DENET_DEBUG_RX_CPU_TRAFFIC

ccflags-y += -I$(INC_BRCMSHARED_PUB_PATH)/drv -I$(SHARED_DIR)/opensource

ifneq ($(strip $(CONFIG_BCM_RDPA)),)
ccflags-y += $(INC_RDP_FLAGS)
ccflags-y += -DRUNNER
ccflags-y += -DONE_CHNL_TWO_QUEUE_PER_CHANNEL
ifneq ($(strip $(CONFIG_BCM_TC)),)
ccflags-y += -DENET_TC_INGRESS_CONFIG
endif

enet_objs-$(CONFIG_BCM_ENET_EGRESS_TC) += runner_egress_tc.o enet_egress_tc.o
ifneq ($(strip $(CONFIG_BCM_ENET_EGRESS_TC)),)
ifeq ($(findstring _$(strip $(BRCM_CHIP))_,_4912_63146_6813_),_$(strip $(BRCM_CHIP))_)
ccflags-y += -DRDPA_XRDP_US_DS_AGNOSTIC
endif
endif

$(NAME)-objs += runner.o
ifeq (,$(filter $(BRCM_CHIP),63158))
$(NAME)-objs += runner_standalone.o
enet_objs-$(CONFIG_NET_SWITCHDEV) += runner_sdev.o
endif
enet_objs-$(CONFIG_BCM_RNR_CPU_RX_DYN_METER) += dynamic_meters.o
enet_objs-$(CONFIG_BCM_PTP_1588) += ptp_1588_hwts_impl2.o

# CPU ring implementation
ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_6858_6856_63158_63146_4912_6813_6855_6888_68880_6837_68375_68850_),)
RDP_RING = 1
endif
ifneq ($(strip $(RDP_RING)),)
$(NAME)-objs += rdp_ring.o
else
$(NAME)-objs += enet_ring.o
endif

ccflags-y += -DENET_INT_COALESCING_ENABLE -DENET_INTERRUPT_COALESCING_TIMEOUT_US=500 -DENET_INTERRUPT_COALESCING_MAX_PKT_CNT=32 

endif

enet_objs-$(CONFIG_BCM_ETHTOOL) += enet_ethtool.o ../shared/bcmenet_ethtool.o
enet_objs-$(CONFIG_BCM_MACSEC) += enet_macsec.o

ifneq ($(strip $(CONFIG_BCM_GPON)),)
$(NAME)-objs += gpon.o
ccflags-y += -DENET_GPON
ccflags-y += -DCC_DROP_PRECEDENCE
endif
ifneq ($(CONFIG_BCM_EPON_STACK),)
$(NAME)-objs += epon.o
ccflags-y += -DENET_EPON
endif

ifeq ($(strip $(CONFIG_BCM_PON)),)
ccflags-y += -DENET_ARP_LCP_HI_PRIO
endif

ifneq (,$(filter $(BRCM_CHIP),63158 63146 6756 4912 6813 6765 6766 6764))
    ccflags-y += -DHALT_ON_ANY_PORT_FAILURE
endif

ifneq (,$(filter $(BRCM_CHIP),63158))
    $(NAME)-objs += runner_with_switch.o
# DSL devices with starfighter2
    ccflags-y += -DDSL_DEVICES -DPHY_SF2_SERDES
    ccflags-y += -DNETDEV_HW_SWITCH -DSF2_DEVICE -DSF2_CFP
    $(NAME)-objs += sf2.o sf2_sdev.o sf2_cfp.o enet_extlh.o
    $(NAME)-objs += sw_common.o
    ccflags-y += -DACB_ALGORITHM2
    ccflags-y += -DRUNNER_PFC_TX
endif

ifneq (,$(filter $(BRCM_CHIP),63178))
    ccflags-y += -DNETDEV_HW_SWITCH -DDSL_DEVICES
    $(NAME)-objs += sf2_standalone.o
    ccflags-y += -DSF2_DEVICE
    $(NAME)-objs += sf2.o  sf2_sdev.o enet_extlh.o
    $(NAME)-objs += sw_common.o
    ccflags-y += -DACB_ALGORITHM2
endif

ifneq (,$(filter $(BRCM_CHIP),47622))
    ccflags-y += -DNETDEV_HW_SWITCH -DDSL_DEVICES
    ccflags-y += -DSYSPVSW_DEVICE
    $(NAME)-objs += syspvsw.o
    
    ccflags-y += -DSF2_DEVICE -DSF2_EXTERNAL
    $(NAME)-objs += sf2.o sf2_sdev.o syspvsw_with_switch.o enet_extlh.o
    $(NAME)-objs += sw_common.o
endif

ifneq (,$(filter $(BRCM_CHIP),6756 6765 6766 6764))
    ccflags-y += -DNETDEV_HW_SWITCH -DDSL_DEVICES
    $(NAME)-objs += sf2_with_switch.o
    ccflags-y += -DSF2_DEVICE
    ccflags-y += -DSF2_DUAL -DBONDING_DUAL
    $(NAME)-objs += sf2.o sf2_sdev.o enet_extlh.o
    $(NAME)-objs += sw_common.o
    ccflags-y += -DACB_ALGORITHM2
endif

ifneq (,$(filter $(BRCM_CHIP),6764 6765 6766 6813))
    ccflags-y += -DWOL_HW_SWITCH
endif

ifneq ($(findstring _$(strip $(BRCM_CHIP))_,_68880_6837_68375_),)
    ccflags-y += -DBCM_DEEP_SLEEP
endif

ifneq (,$(filter $(BRCM_CHIP),63146 4912 6813))
    ccflags-y += -DDSL_DEVICES
    $(NAME)-objs += enet_extlh.o
endif

ccflags-y += -DIOCTL_COMPAT -I$(BRCMDRIVERS_DIR)/opensource/net/enet/shared
enet_objs-y += bcmenet_ioctl_compat.o bcmenet_wol.o

$(NAME)-objs += $(enet_objs-y)

# data demuxing example: (TODO: (de)mux working, vlan_id add/strip not implemented)
# ccflags-y += -DVLANTAG -DNEXT_LEVEL_MUX_REQUIRED -DNEXT_LEVEL_DEMUX_REQUIRED
# $(NAME)-objs += vlan_tag.o

ifneq ($(strip $(CONFIG_BCM_WLAN)),)
ccflags-y += -I$(BRCMDRIVERS_DIR)/broadcom/net/wl/bcm9$(BRCM_CHIP)/include
ccflags-y += -I$(BRCMDRIVERS_DIR)/broadcom/net/wl/bcm9$(BRCM_CHIP)/main/src/include
ccflags-y += -I$(BRCMDRIVERS_DIR)/broadcom/net/wl/shared/impl1
ccflags-y += -DDSLCPE -DBCMDRIVER -DPKTC
endif

-include $(TOPDIR)/Rules.make

ccflags-y += -Werror -Wall

# heatmap: Add bcm_asan hooks for desired files
ifneq ($(strip $(CONFIG_BCM_HEATMAP_BLOG)),)
CFLAGS_enet.o       += $(HEATMAP_CFLAGS)
CFLAGS_enet_blog.o  += $(HEATMAP_CFLAGS)
endif # CONFIG_BCM_HEATMAP_BLOG

clean:
	rm -f core *.o *.a *.s *.ko .*.cmd .*.o.d Module.symvers modules.builtin modules.order *.mod.c
	rm -rf .tmp_versions

.PHONY: clean

bcm_headers_install:
	echo enet installing header
	$(INSTALL_HEADERS_WITH_CP) enet_defs.h  $(INC_BCMDRIVER_PATH)/include/

.PHONY: bcm_headers_install

SF2_DBG_SCRIPTS= _util info vlan shape maclmt fc tc cfp acb xgmii
INSTALL_DONE=$(src)/.done_install.o
INSTALL_PATH=$(INSTALL_DIR)/etc/sf2
INSTALL_SRC = $(addprefix $(src)/sf2_scripts/, $(SF2_DBG_SCRIPTS))

clean-files := $(notdir $(INSTALL_DONE))

$(INSTALL_PATH):
	mkdir -p $(INSTALL_PATH)

$(INSTALL_DONE): $(INSTALL_SRC) | $(INSTALL_PATH)
	$(Q)install -m 755 $^ $(INSTALL_PATH)
	$(Q)touch $@

$(obj)/sf2.o:
