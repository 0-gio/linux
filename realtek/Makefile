obj-y += rtk_proc.o rtk_lib.o
obj-$(CONFIG_RTK_KERNEL_FWUPDATE)	+= fwupdate.o
obj-$(CONFIG_RTK_CP3_PERF)		+= cp3perf.o
obj-$(CONFIG_RTK_NETLOG)		+= netlog.o
obj-$(CONFIG_SPC)                  	+= spc.o
obj-$(CONFIG_RTL_REPEATER_MODE_SUPPORT) += netdev_flag.o
obj-$(CONFIG_RTK_CMU)			+= rtk_cmu.o
obj-$(CONFIG_RTK_FASTBRIDGE) 		+= brg_shortcut.o
obj-$(CONFIG_RTK_FASTPATH)		+= fastpath/ipv4/
ifdef CONFIG_IPV6
obj-$(CONFIG_RTK_FASTPATH)		+= fastpath/ipv6/
endif
obj-$(CONFIG_RTK_SMUX) 			+= smux.o
obj-$(CONFIG_USB)	+= rtk_usb_phy.o
obj-$(CONFIG_RTK_SPI) += rtk_spi.o rtk_map.o
obj-$(CONFIG_DOS) += rtk_dos.o
obj-$(CONFIG_ATM_REALTEK)	+= 867x_sar/
obj-$(CONFIG_RTL8685_PTM_MII) += 8685_ptm/
obj-$(CONFIG_RTL_IGMP_SNOOPING) += igmpsnooping/
obj-$(CONFIG_XDSL_CTRL) += xdsl_ctrl/
ifndef CONFIG_PTM_BONDING_SLAVE
obj-y += netdev_reset.o
endif
obj-$(CONFIG_RTK_WLAN_EVENT_INDICATE) += rtk_wlan_event_netlink.o
obj-$(CONFIG_RTK_SKB_PRIO_ASSIGNMENT) += rtk_skb_prio.o
obj-$(CONFIG_RTK_PTM_US_CTRL) += rtk_ptmus_ctrl.o
obj-$(CONFIG_RTK_SERDES_NWAY_DETECT) += rtk_serdes.o
obj-$(CONFIG_RTK_REMOTE_ADSL) += rtk_atm/
