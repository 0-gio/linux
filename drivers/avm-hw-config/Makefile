obj-y += core.o
ifdef CONFIG_DEBUG_FS
obj-$(CONFIG_AVM_HW_CONFIG)			+= debugfs.o
endif
obj-$(CONFIG_AVM_HW_CONFIG_NO_DEVICE_TREE)	+= no-device-tree.o

obj-$(CONFIG_AVM_HW_CONFIG_PUMA6_ARM)		+= tables/puma6-arm.o
obj-$(CONFIG_AVM_HW_CONFIG_PUMA6_ATOM)		+= tables/puma6-atom.o
obj-$(CONFIG_AVM_HW_CONFIG_PUMA7_ARM)		+= tables/puma7-arm.o
obj-$(CONFIG_AVM_HW_CONFIG_PUMA7_ATOM)		+= tables/puma7-atom.o
