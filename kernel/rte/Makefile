obj-$(CONFIG_AVM_GENERIC_RTE) += generic_rte.o

generic_rte-$(CONFIG_AVM_ENHANCED) += bthelper.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_fiqasm.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_fiq.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_fiq_os.o
generic_rte-$(CONFIG_AVM_TZ_EXTENSIONS) += avm_tz.o
ifeq ($(CONFIG_ARCH_QCOM),y)
generic_rte-$(CONFIG_AVM_ENHANCED) += avm_sbl.o
endif

generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-common.o

ifeq ($(CONFIG_AVM_FASTIRQ_TZ),y)
generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-tz.o
else
generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/gic-direct.o
endif

generic_rte-$(CONFIG_AVM_FASTIRQ) += rte/ipi-gic-sgi.o
generic_rte-$(CONFIG_AVM_FASTIRQ) += avm_crash_handling.o
