obj-y			:= board.o avm_hw_config.o
obj-$(CONFIG_TFFS3)	+= qcom_mtd.o
obj-$(CONFIG_SMP)	+= platsmp.o
obj-$(CONFIG_QCOM_SCM)	+= scm.o scm-boot.o

CFLAGS_scm.o :=$(call as-instr,.arch_extension sec,-DREQUIRES_SEC=1)
