// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_PONVLAN_PORT_INFO_H__
#define __UAPI_PONVLAN_PORT_INFO_H__

/**
 * \file  ponvlan_port_info.h
 * \brief This file is ponvlan port info header file that will be exported for others to use.
 * \author Lei.Zhang
 * \date     2020-09-24
 * \version  A001
 * \copyright EcoNet Inc
 */

/*********************************MICRO CONSTANT************************************/

/* port index start */
#define PONVLAN_PORT_OFFSET_DEFAULT 1 // for default vlan rule in oam
#define PONVLAN_PORT_OFFSET_DEFGPON 2 // for default vlan rule in omci
#define PONVLAN_PORT_OFFSET_VP 3 // for VEIP
#define PONVLAN_PORT_OFFSET_IPHOST 4 // for IPHost port
#define PONVLAN_PORT_OFFSET_ETH 10
#define PONVLAN_PORT_START_ETH 11 // for start No. of ether port
#define PONVLAN_PORT_OFFSET_WLAN 50 // for WLAN port
#define PONVLAN_PORT_START_WLAN 51 // for start No. of WLAN port
#define PONVLAN_PORT_OFFSET_WLANAC 90 // for WLAN AC port
#define PONVLAN_PORT_START_WLANAC 91 // for start No. of WLAN AC port
#define PONVLAN_PORT_OFFSET_USB 130 // for USB port
#define PONVLAN_PORT_START_USB 131 // for start No. of USB port
#define PONVLAN_PORT_HWNAT_CLEAN 255

/*********************************inline      function*************************************/

#endif
