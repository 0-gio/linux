# core layer
obj-y += core/
obj-y += controllers/
obj-$(CONFIG_MHI_BUS_TEST) += test/
obj-y += clients/
# AVM/CMM: fuse_blower lives in the wlan project -- for more details see JZ-134503
ifndef CONFIG_AVM_ENHANCED
obj-y += fuse_blower/
endif
