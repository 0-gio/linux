# SPDX-License-Identifier: GPL-2.0-only
#
# Copyright (c) 2024 AIROHA Inc
#
ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7583)),)
obj-y += an7583/air_eth_xsgmii.o
obj-y += an7583/air_pcie0_xsgmii.o
obj-y += an7583/air_pcie1_xsgmii.o
obj-y += an7583/air_usb_xsgmii.o
obj-y += an7583/air_xpon_xsgmii.o
obj-y += an7583/air_xsgmii_api.o
obj-y += an7583/air_xsgmii_proc.o
else ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_EN7581)),)
obj-y += air_eth_xsgmii.o
obj-y += air_xpon_xsgmii.o
obj-y += air_usb_xsgmii.o
obj-y += air_pcie2l_xsgmii.o
obj-y += air_xsgmii_proc.o
obj-y += air_xsgmii_api.o
else ifneq ($(strip $(CONFIG_TCSUPPORT_CPU_AN7552)),)
obj-y += an7552/air_xpon_xsgmii.o
obj-y += an7552/air_xsgmii_proc.o
obj-y += an7552/air_xsgmii_api.o
else
# EN7523 profile
ifneq ($(strip $(CONFIG_TCSUPPORT_ACTIVE_ETHERNET_WAN) $(CONFIG_TCSUPPORT_HSGMII_LAN)),)
obj-y += ecnt_pon_hsgmii.o
#obj-y += ecnt_pc0_hsgmii.o
#obj-y += ecnt_pc1_hsgmii.o
#obj-y += ecnt_usb_hsgmii.o
obj-y += ecnt_sgmii.o
obj-y += sgmii_cmd.o
#obj-y += sgmii_api.o
endif
endif
