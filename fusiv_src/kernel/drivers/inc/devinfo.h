/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info:
 * Ethernet, VDSL and ACL AP driver modification for NAPI Implementation
 */

# ifndef _DEVINFO_H
# define _DEVINFO_H
#include <linux/kernel.h>
#include <linux/netdevice.h>
#include <linux/ethtool.h>
#include <linux/mii.h>
# include <ethdriver/std_ap/sraport.h>

#ifdef protocol
#define SAVEprotocol
#undef protocol
#endif
#include <linux/mcfastforward.h>
#ifdef SAVEprotocol
#define protocol      pktInfo.l3Proto.proto
#undef SAVEprotocol
#endif

typedef  struct {
	unsigned short index;
	unsigned char mac_addr[6];
	char ifname[10];
	char ipaddr[16];
}dev_info_t;


typedef  struct
{

  struct net_device_stats stats;
  sra_port_t *EthPort;
  dev_info_t devInfo;
  // int xx;
  struct mii_if_info mii;
  pid_t thr_pid;
  signed char phys[4];            /* MII device addresses. */
  spinlock_t lock; // Linux-2.6

  char lroCtrl; // Variable describing control of LRO feature 
		// 0: disable
		// 1: Enable
		// default: Enable
#ifdef CONFIG_FUSIV_NAPI
  struct napi_struct inf_napi;
#endif

#if defined(CONFIG_IP_MULTICAST_FASTFORWARD)
  struct mcfw_netdriver mcfwdrv;
#endif

} net_local_t;

#endif /* _DEVINFO_H */
