
/*
 * * Copyright c                  Realtek Semiconductor Corporation, 2008  
 * * All rights reserved.
 * * 
 * * Program : route table driver
 * * Abstract : 
 * * Author : hyking (hyking_liu@realsil.com.cn)  
 * */
#ifndef RTL865X_ROUTE_API_H
#define RTL865X_ROUTE_API_H

#include <linux/netdevice.h>

#define RT_ASIC_ENTRY_NUM 8
#define RT_DRV_ENTRY_NUM        8

#define DSLITE_ASIC_ENTRY_NUM		8
#define DSLITE_DRV_ENTRY_NUM		8

#define RT_MAX_ARP_SIZE 512

#define V6RT_ASIC_ENTRY_NUM		8
#define V6RT_DRV_ENTRY_NUM		8
#define V6RT_MAX_SUBNET_SIZE	8

int32 rtl865x_addRoute(ipaddr_t ipAddr, ipaddr_t ipMask, ipaddr_t nextHop, int8 * ifName,ipaddr_t srcIp,int needAddIntoHW);
int32 rtl865x_delRoute(ipaddr_t ipAddr, ipaddr_t ipMask);

#if defined(CONFIG_RTL_8685S_HWNAT)
int32 rtl8198C_addv6Route(struct in6_addr ipAddr, int prefix_len, struct in6_addr nextHop, int8 * ifName, int needAddIntoHW, int isDefault);
int32 rtl8198C_delv6Route(struct in6_addr ipAddr, int prefix_len);
#endif

#if defined(CONFIG_RTL_HARDWARE_NAT) && defined(CONFIG_RTL_LAYERED_DRIVER_L3)
extern int gHwNatEnabled;
int32 rtl_fn_hash_insert(int ifindex, char *ifname, unsigned int IpDst, unsigned int IpMask, unsigned IpGw);
int32 rtl_fn_hash_delete(unsigned ipDst, unsigned int ipMask);
#if defined(CONFIG_RTL_8685S_HWNAT)
int32 rtl_v6Route_insert(char *ifname, struct in6_addr *ipDst, int prefix_len, struct in6_addr *ipGw, int isDefault);
int32 rtl_v6Route_remove(struct in6_addr *ipDst, int prefix_len);
#if defined(CONFIG_RTL_HWNAT_DUAL_STACK_LITE)
int rtl_xdsl_addDSLite(char *tunnelName, struct in6_addr *remote, struct in6_addr *local, char *ifName);
int rtl_xdsl_delDSLite(char *tunnelName);
#endif
#endif
#endif

#endif
