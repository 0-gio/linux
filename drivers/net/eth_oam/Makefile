obj-$(CONFIG_AVM_ETH_OAM) += eth_oam.o

eth_oam-y += eth_oam_handler.o
ifneq ($(CONFIG_AVM_ETH_OAM),)
obj-y += eth_oam_netif.o
endif
