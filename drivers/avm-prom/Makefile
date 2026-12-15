obj-$(CONFIG_AVM_PROM_ENVIRONMENT)	+= avm-prom.o
avm-prom-objs				:= core.o
avm-prom-objs-$(CONFIG_AVM_PROM_NVRAM)	+= backend-nvram.o
avm-prom-objs-$(CONFIG_AVM_PROM_MRPC)	+= backend-mrpc.o
avm-prom-objs += $(avm-prom-objs-$(CONFIG_AVM_PROM_ENVIRONMENT))
obj-$(CONFIG_AVM_PROM_GETENV_VIA_TFFS)  += prom-getenv-tffs.o
