obj-$(CONFIG_MRPC) += mrpc.o

ifneq ($(CONFIG_INTEL_KERNEL_PP_DRIVER_LOCAL),y)
	obj-$(CONFIG_MRPC_CONNTRACK_CLIENT) += conntrack_client.o
	obj-$(CONFIG_MRPC_PP_CLIENT) += pp_client.o
	obj-$(CONFIG_MRPC_HIL_CMDS_CLIENT) += hil_cmds_client.o
endif

obj-$(CONFIG_MRPC_WIFI_PROXY_CLIENT) += wifi_proxy_client.o
