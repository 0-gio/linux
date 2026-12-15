obj-$(CONFIG_AVM_GENERIC_RTE) += generic_rte.o
obj-$(CONFIG_AVM_TZ_EXTENSIONS) += avm_tz.o
obj-$(CONFIG_AVM_GENERIC_RTE) += rte_work.o

generic_rte-$(CONFIG_ARM) += bthelper_arm32.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_fiqasm.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_fiq.o
generic_rte-$(CONFIG_ARCH_QCOM) += avm_sbl.o

generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-common.o

ifeq ($(CONFIG_AVM_FASTIRQ_TZ),y)
generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-tz.o
else
generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-direct.o
endif

generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/ipi-gic-sgi.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_crash_handling.o
generic_rte-$(CONFIG_ARM64_PSEUDO_NMI) += rte_pseudo_nmi.o
