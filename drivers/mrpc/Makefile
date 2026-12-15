#  GPL LICENSE SUMMARY
#
#  Copyright(c) 2016-2018 Intel Corporation.
#
#  This program is free software; you can redistribute it and/or modify
#  it under the terms of version 2 of the GNU General Public License as
#  published by the Free Software Foundation.
#
#  This program is distributed in the hope that it will be useful, but
#  WITHOUT ANY WARRANTY; without even the implied warranty of
#  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
#  General Public License for more details.
#
#  You should have received a copy of the GNU General Public License
#  along with this program; if not, write to the Free Software
#  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
#  The full GNU General Public License is included in this distribution
#  in the file called LICENSE.GPL.
#
#  Contact Information:
#    Intel Corporation
#    2200 Mission College Blvd.
#    Santa Clara, CA  97052
#

ccflags-y += -Werror

obj-$(CONFIG_MRPC)		 		+= core/
obj-$(CONFIG_MRPC_EXAMPLES)	 		+= examples/
obj-$(CONFIG_MRPC_MODPHY_CLIENT)		+= modphy_client.o
obj-$(CONFIG_MRPC_HANDSHAKE)			+= handshake_client.o handshake_server.o
obj-$(CONFIG_MRPC_CPPI_SERVER)			+= cppi_server.o
obj-$(CONFIG_MRPC_CPPI_CLIENT)			+= cppi_client.o
obj-$(CONFIG_MRPC_SGC_SERVER)			+= sgc_server.o
obj-$(CONFIG_MRPC_REMOTE_CONFIG_SERVER)		+= remote_config_server.o
obj-$(CONFIG_MRPC_HIL_EVENTS_SERVER)		+= hil_events_server.o
obj-$(CONFIG_MRPC_GPIO_CLIENT)			+= gpio_client.o
obj-$(CONFIG_MRPC_PMU_CLIENT)			+= pmu_client.o
obj-$(CONFIG_MRPC_WIFI_PROXY_CLIENT)		+= wifi_proxy_client.o
obj-$(CONFIG_MRPC_AVMCFG_SERVER)		+= avmcfg_server.o
obj-$(CONFIG_MRPC_AVMCFG_CLIENT)		+= avmcfg_client.o
obj-$(CONFIG_MRPC_AVM_CRASHLOG) 		+= avm_crashlog_server.o avm_crashlog_client.o
obj-$(CONFIG_MRPC_AVM_FWINFO_SERVER)		+= avm_fw_info_server.o
obj-$(CONFIG_MRPC_AVM_FWINFO_CLIENT)		+= avm_fw_info_client.o
obj-$(CONFIG_MRPC_AVM_DTBO_SERVER)		+= avm_dtbo_server.o
obj-$(CONFIG_MRPC_AVM_DTBO_CLIENT)		+= avm_dtbo_client.o
obj-$(CONFIG_MRPC_AVM_REBOOT_STATUS_CLIENT)	+= avm_reboot_status_client.o
obj-$(CONFIG_MRPC_AVM_REBOOT_STATUS_SERVER)	+= avm_reboot_status_server.o
