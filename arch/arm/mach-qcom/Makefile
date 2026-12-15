
EXTRA_CFLAGS += -I$(srctree)/sound/soc/qcom/ipq

KASAN_SANITIZE := n
obj-y			:= board.o
obj-$(CONFIG_SMP)	+= platsmp.o
obj-y			+= mach_avm.o
obj-y			+= avm_gpio.o
obj-y			+= avm_hw_config.o
obj-y			+= avm_sbl.o
