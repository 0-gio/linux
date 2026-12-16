# SPDX-License-Identifier: GPL-2.0-only
#
# Makefile for the Realtek network device drivers.
#

obj-$(CONFIG_8139CP) += 8139cp.o
obj-$(CONFIG_8139TOO) += 8139too.o
obj-$(CONFIG_ATP) += atp.o
r8169-objs += r8169_main.o r8169_firmware.o r8169_phy_config.o
obj-$(CONFIG_R8169) += r8169.o
obj-$(CONFIG_8139GB) += 8139gb/

ifeq ($(CONFIG_RTK_WLAN_EVENT_INDICATE),y)
ifeq ($(CONFIG_YUEME),y)
obj-y += rtk_wlan_event_netlink.o
else
obj-y += rtk_wlan_event.o
endif
endif

EXTRA_CFLAGS+=-I$(SDKDIR)/include -I$(SDKDIR)/system/include -I$(SDKDIR)/system/linux -I$(SDKDIR)/../../

obj-$(CONFIG_RTL_MULTI_ETH_WAN) += smux.o
#obj-y += ethctl_implement.o

ifeq ($(CONFIG_MODULE_BUILD_IN),y)
obj-$(CONFIG_RTL8686_SWITCH) += rtl86900/
else
obj-m += rtl86900/
endif

# Add symbolic link to the NIC driver .h file
ifeq ($(CONFIG_RTL9600_SERIES),y)
${shell ln -fs rtl86900/nicDriver/re8686.h $(NETDIR)/re8686_nic.h}
endif
ifeq ($(CONFIG_RTL9601B_SERIES),y)
${shell ln -fs rtl86900/nicDriver/re8686_rtl9601b.h $(NETDIR)/re8686_nic.h}
endif
ifeq ($(CONFIG_RTL9602C_SERIES),y)
${shell ln -fs rtl86900/nicDriver/re8686_rtl9602c.h $(NETDIR)/re8686_nic.h}
endif
ifeq ($(CONFIG_RTL9607C_SERIES),y)
${shell ln -fs rtl86900/nicDriver/re8686_rtl9607c.h $(NETDIR)/re8686_nic.h}
endif
ifeq ($(CONFIG_RTL9603CVD_SERIES),y)
${shell ln -fs rtl86900/nicDriver/re8686_rtl9607c.h $(NETDIR)/re8686_nic.h}
endif

obj-$(CONFIG_RTL_8221B_SUPPORT) += rtl8221B/

