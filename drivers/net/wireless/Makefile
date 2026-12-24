# SPDX-License-Identifier: GPL-2.0
#
# Makefile for the Linux Wireless network device drivers.
#

obj-$(CONFIG_WLAN_VENDOR_ADMTEK) += admtek/
obj-$(CONFIG_WLAN_VENDOR_ATH) += ath/
obj-$(CONFIG_WLAN_VENDOR_ATMEL) += atmel/
obj-$(CONFIG_WLAN_VENDOR_BROADCOM) += broadcom/
obj-$(CONFIG_WLAN_VENDOR_CISCO) += cisco/
obj-$(CONFIG_WLAN_VENDOR_INTEL) += intel/
obj-$(CONFIG_WLAN_VENDOR_INTERSIL) += intersil/
obj-$(CONFIG_WLAN_VENDOR_MARVELL) += marvell/
obj-$(CONFIG_WLAN_VENDOR_MEDIATEK) += mediatek/
obj-$(CONFIG_WLAN_VENDOR_RALINK) += ralink/
obj-$(CONFIG_WLAN_VENDOR_REALTEK) += realtek/
obj-$(CONFIG_WLAN_VENDOR_RSI) += rsi/
obj-$(CONFIG_WLAN_VENDOR_ST) += st/
obj-$(CONFIG_WLAN_VENDOR_TI) += ti/
obj-$(CONFIG_WLAN_VENDOR_ZYDAS) += zydas/
obj-$(CONFIG_WLAN_VENDOR_QUANTENNA) += quantenna/

# 16-bit wireless PCMCIA client drivers
obj-$(CONFIG_PCMCIA_RAYCS)	+= ray_cs.o
obj-$(CONFIG_PCMCIA_WL3501)	+= wl3501_cs.o

obj-$(CONFIG_USB_NET_RNDIS_WLAN)	+= rndis_wlan.o

obj-$(CONFIG_MAC80211_HWSIM)	+= mac80211_hwsim.o

obj-$(CONFIG_VIRT_WIFI)	+= virt_wifi.o

ifeq ($(CONFIG_TCSUPPORT_OPENWRT),y)
ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7612_BUILD_IN),y)
obj-y	+= $(MT7612_MODULES)/
endif
ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7613_BUILD_IN),y)
obj-y	+= $(MT7613_MODULES)/embedded/
endif
ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7615_BUILD_IN),y)
obj-y	+= $(MT7615_MODULES)/embedded/
endif
else
ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7612_BUILD_IN),y)
obj-y	+= ../../../../modules/private/wifi/$(MT7612_MODULES)/
endif

ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7613_BUILD_IN),y)
obj-y	+= MT76XX/
endif

ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7615_BUILD_IN),y)
obj-y	+= MT76XX/
endif

ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7916_BUILD_IN),y)
obj-y	+= MT79XX/
endif

ifeq ($(CONFIG_TCSUPPORT_WLAN_MT7915_BUILD_IN),y)
obj-y	+= MT79XX/
endif
endif
