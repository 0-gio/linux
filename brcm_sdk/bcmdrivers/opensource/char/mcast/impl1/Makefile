#
# Makefile for the BCM Multicast module
#

bcmmcast-objs  = bcm_mcast.o bcm_mcast_netlink.o bcm_mcast_if.o 
ifneq ($(strip $(CONFIG_BR_IGMP_SNOOP)),)
bcmmcast-objs += bcm_mcast_igmp.o bcm_mcast_igmpsnp.o
endif
ifneq ($(strip $(CONFIG_BR_MLD_SNOOP)),)
bcmmcast-objs += bcm_mcast_mld.o bcm_mcast_mldsnp.o
endif

ifneq ($(and $(strip $(CONFIG_BR_IGMP_SNOOP))$(strip $(CONFIG_BR_MLD_SNOOP)), $(strip $(CONFIG_BLOG))),)
bcmmcast-objs += bcm_mcast_blog.o bcm_mcast_blogrule.o bcm_mcast_whitelist.o bcm_mcast_sysfs.o bcm_mcast_hostclient.o
endif

ifneq ($(strip $(CONFIG_BCM_PKTFLOW)),)
bcmmcast-objs += bcm_mcast_fc.o
endif

obj-$(CONFIG_BCM_MCAST) += bcmmcast.o

ccflags-y += -I. -I$(INC_BRCMDRIVER_PUB_PATH)/$(BRCM_BOARD) -I$(KERNEL_DIR)/net/bridge
ccflags-y += -Werror -Wfatal-errors
ccflags-y += -DCC_MCAST_HOST_CLIENT_SUPPORT

# heatmap: Add bcm_asan hooks for desired files
ifneq ($(strip $(CONFIG_BCM_HEATMAP_BLOG)),)
CFLAGS_bcm_mcast_blog.o         += $(HEATMAP_CFLAGS)
CFLAGS_bcm_mcast_blogrule.o     += $(HEATMAP_CFLAGS)
CFLAGS_bcm_mcast_fc.o           += $(HEATMAP_CFLAGS)
CFLAGS_bcm_mcast_hostclient.o   += $(HEATMAP_CFLAGS)
endif # CONFIG_BCM_HEATMAP_BLOG

ifneq ($(strip $(CONFIG_BCM_XRDP)),)
	ccflags-y += -I$(INC_RDPA_MW_PATH) $(INC_RDP_FLAGS)
endif

clean:
	rm -f core *.o *.a .*.cmd *.ko

