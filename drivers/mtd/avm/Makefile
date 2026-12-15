ifneq ($(CONFIG_ATH79),y)

obj-$(CONFIG_AVM_KERNEL) += avm_mtd.o
obj-$(CONFIG_AVM_MTD_PARSER) += partparse.o
obj-$(CONFIG_AVM_MTD_LEGACY_PLATRAM) += cmdline.o

CFLAGS_partparse.o := -DDEBUG
CFLAGS_avm_mtd.o := -DDEBUG
else
obj-$(CONFIG_AVM_KERNEL) += avm_mtd_of_parser.o


obj-$(CONFIG_AVM_KERNEL) += avm_mtd_notifier.o
obj-$(CONFIG_MTD_UBI_GLUEBI) += avm_mtd_rename_ubi.o
obj-$(CONFIG_AVM_KERNEL) += avm_mtd_rename_fw.o
obj-$(CONFIG_AVM_KERNEL) += avm_mtd_rootfs.o

endif
