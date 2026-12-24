// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef _GLOBAL_DNS_HOST_H
#define _GLOBAL_DNS_HOST_H

/**
 * \file  global_dnshost.h
 * \brief This file is global dnshost header file that will be exported for others to use.
 * \author Lei.Zhang
 * \date     2020-09-24
 * \version  A001
 * \copyright EcoNet Inc
 */

#include <netinet/in.h>

#define MAXLEN_DOMAIN 256
#define TRAFFIC_APP_MAX 5
#define NO_ACT 0
#define ADD_ACT 1
#define DEL_ACT 2
#define ADD_V4_IP 3
#define ADD_V6_IP 4
#define SEARCH_V4_IP 5
#define SEARCH_V6_IP 6
#define SHOW_TOTAL_HASHMAP 7

#define TRAFFIC_APP_MAX 5

#define BIT_DNS 0
#define BIT_DETAIL 1
#define BIT_MIRROR 2
#define BIT_MONITOR 3
#define BIT_QOS 4
#define BIT_FORWARD 5

#define MAX_NODE_NAME_SIZE 34

struct traffic_total {
	char *key; /*hostname*/
	int bitflag; /*00001:trafficdetail 00010:trafficmirror 00100:trafficmonitor 01000:trafficqos 10000:trafficfarward*/
	struct in_addr addr4;
	struct in6_addr addr6;
	time_t now;
	int istimeout;
	char domain_name[MAXLEN_DOMAIN];
};

struct traffic_app {
	char *key; /*hostname*/
};
typedef struct
	traffic2host_msg {
	unsigned int bitflag; /*1:trafficdetail  2:trafficmirror 3:trafficmonitor  4:trafficqos 5:trafficforward 0:dnsmasq*/
	unsigned int action; /*1:add 2:del 3:insert v4ip 4:insert v6ip  5:need ipv4 addr 6:need ipv6 addr 0:no act*/
	unsigned int exists_flag; /*0:not exists 1:exists  to tell dnsmasq*/
	union {
		struct in_addr addr4;
		struct in6_addr addr6;
	} addr;
	char domain_name[MAXLEN_DOMAIN];
	unsigned long cttl;
} traffic2host_msg_t;

#define GET_BIT_IN_BYTE(idx, byte) ((1 << (idx)) & (byte))
#define REVERSEBIT(x, y) (x) ^= (1 << (y))
#define MAX_TRAFFIC_CLIENT 5
#define TRAFFICAPP_PATH "/tmp/trafficapp_sock"

#endif
