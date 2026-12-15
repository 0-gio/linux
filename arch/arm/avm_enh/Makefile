obj-$(CONFIG_AVM_ENHANCED) += bthelper.o
obj-$(CONFIG_AVM_FASTIRQ) += avm_fiqasm.o
obj-$(CONFIG_AVM_FASTIRQ) += avm_fiq.o
obj-$(CONFIG_AVM_FASTIRQ) += avm_fiq_os.o
obj-$(CONFIG_AVM_FASTIRQ) += avm_rte.o
obj-$(CONFIG_AVM_TZ_EXTENSIONS) += avm_tz.o

avm_rte-objs := rte/gic-common.o

ifeq ($(CONFIG_AVM_FASTIRQ_TZ),y)
avm_rte-objs += rte/gic-tz.o
else
avm_rte-objs += rte/gic-direct.o
endif

avm_rte-objs += rte/ipi-gic-sgi.o
avm_rte-objs += avm_crash_handling.o
