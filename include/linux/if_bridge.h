/*
 *	Linux ethernet bridge
 *
 *	Authors:
 *	Lennert Buytenhek		<buytenh@gnu.org>
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU General Public License
 *	as published by the Free Software Foundation; either version
 *	2 of the License, or (at your option) any later version.
 */

#ifndef _LINUX_IF_BRIDGE_H
#define _LINUX_IF_BRIDGE_H

#include <linux/types.h>
#ifdef __KERNEL__ // add BUFFALO don't read netdevice.h at user process
#include <linux/netdevice.h> // Moved by shatakeyama @ NTT-DATA-ITEC (2007/06/21)
#endif // __KERNEL__

#define SYSFS_BRIDGE_ATTR	"bridge"
#define SYSFS_BRIDGE_FDB	"brforward"
#define SYSFS_BRIDGE_PORT_SUBDIR "brif"
#define SYSFS_BRIDGE_PORT_ATTR	"brport"
#define SYSFS_BRIDGE_PORT_LINK	"bridge"

#define BRCTL_VERSION 1

#define BRCTL_GET_VERSION 0
#define BRCTL_GET_BRIDGES 1
#define BRCTL_ADD_BRIDGE 2
#define BRCTL_DEL_BRIDGE 3
#define BRCTL_ADD_IF 4
#define BRCTL_DEL_IF 5
#define BRCTL_GET_BRIDGE_INFO 6
#define BRCTL_GET_PORT_LIST 7
#define BRCTL_SET_BRIDGE_FORWARD_DELAY 8
#define BRCTL_SET_BRIDGE_HELLO_TIME 9
#define BRCTL_SET_BRIDGE_MAX_AGE 10
#define BRCTL_SET_AGEING_TIME 11
#define BRCTL_SET_GC_INTERVAL 12
#define BRCTL_GET_PORT_INFO 13
#define BRCTL_SET_BRIDGE_STP_STATE 14
#define BRCTL_SET_BRIDGE_PRIORITY 15
#define BRCTL_SET_PORT_PRIORITY 16
#define BRCTL_SET_PATH_COST 17
#define BRCTL_GET_FDB_ENTRIES 18


#ifdef CONFIG_BUFFALO

#define BRCTL_ADD_RULE_IF 19
#define BRCTL_IOCTL_BUFFALO_OFFSET 21

#define BRCTL_RULE_FORWARD_ALL		(0)
#define BRCTL_RULE_FORWARD_MASK		(0x0000000F)
#define BRCTL_RULE_FORWARD_PPPOE	(1<<0)
#define BRCTL_RULE_FORWARD_IPV6		(1<<1)

#define BR_PATH_THROW_TIMING_RX  (0)
#define BR_PATH_THROW_TIMING_TX  (1)

#define PATH_THROW_DONT_FORWARD (0)
#define PATH_THROW_FORWARD      (1)
#define PATH_THROW_NEED_CLONE   (2)

#define BRCTL_RULE_SNOOP_MASK		(0x0000FF00)
#define BRCTL_RULE_SNOOP_UNITRANS	(1<<8) /* Transfer multicast to unicast if destined to the port */
#define BRCTL_RULE_SNOOP_IS_RTPORT_MASK	(0x00000600)
#define BRCTL_RULE_SNOOP_IS_RTPORT_IPV4	(1<<9) /* Set to router-port (mcaddr-promiscuous-mode) for IPv4 messages */
#define BRCTL_RULE_SNOOP_IS_RTPORT_IPV6	(1<<10) /* Set to router-port (mcaddr-promiscuous-mode) for IPv6 messages */
#define BRCTL_RULE_SNOOP_HWSWITCH_INFINEON (1 << 11)
#define BRCTL_RULE_SNOOP_HWSWITCH_BCM_ROBO (1 << 12)

#define BRCTL_RULE_PORT_MASK (0x00030000)
#define BRCTL_RULE_PORT_IS_STP_ONLY (1 << 16)
#define BRCTL_RULE_PORT_FORCE_FORWARD (1 << 17)

#define PATH_THROW_DONT_FORWARD (0)
#define PATH_THROW_FORWARD      (1)
#define PATH_THROW_NEED_CLONE   (2)

#define MCSNOOP_MODE_PROTO_IGMP (0x1)
#define MCSNOOP_MODE_PROTO_MLD  (0x2)
#define MCSNOOP_MODE_PROTO_ALL  (0x3)

// { add BUFFALO 081104  for Airstation Movie Engine
#define MCSNOOP_MODE_MODIFIED_PRIO (0x4)
#define MCSNOOP_MODE_PRIO          (0x18)
#define MCSNOOP_MODE_MASK_MODIFIED_PRIO   (MCSNOOP_MODE_MODIFIED_PRIO | MCSNOOP_MODE_PRIO)
#define MCSNOOP_MODE_PRIO_BE       (0)
#define MCSNOOP_MODE_PRIO_BK       (1 << 3)
#define MCSNOOP_MODE_PRIO_VI       (2 << 3)
#define MCSNOOP_MODE_PRIO_VO       (3 << 3)
#define _MCSNOOP_GET_AC(p) ((p==0) ? 0x00 : \
                            (p==1) ? 0x01 : \
                            (p==2) ? 0x05 : \
                            0x06)

// } add BUFFALO 081104 for Airstation Movie Engine

enum mcsnoop_filtmode{
	MCSNOOP_MODE_INCLUDE,
	MCSNOOP_MODE_EXCLUDE
};

#define BRCTL_SET_IP_MCAST          (BRCTL_IOCTL_BUFFALO_OFFSET + 0)
#define BRCTL_SET_IP_MCAST_POLICY   (BRCTL_IOCTL_BUFFALO_OFFSET + 1)
#define BRCTL_SET_IP_MCAST_FR_LOSS  (BRCTL_IOCTL_BUFFALO_OFFSET + 2)
#define BRCTL_SET_IP_MCAST_GRP_SIZE (BRCTL_IOCTL_BUFFALO_OFFSET + 3)
#define BRCTL_SET_IP_MCAST_ADDR     (BRCTL_IOCTL_BUFFALO_OFFSET + 4)
#define BRCTL_GET_IP_MCAST          (BRCTL_IOCTL_BUFFALO_OFFSET + 5)
#define BRCTL_GET_IP_MCAST_POLICY   (BRCTL_IOCTL_BUFFALO_OFFSET + 6)
#define BRCTL_GET_IP_MCAST_FR_LOSS  (BRCTL_IOCTL_BUFFALO_OFFSET + 7)
#define BRCTL_GET_IP_MCAST_GRP_SIZE (BRCTL_IOCTL_BUFFALO_OFFSET + 8)
#define BRCTL_GET_IP_MCAST_ADDR     (BRCTL_IOCTL_BUFFALO_OFFSET + 9)

#define BRCTL_GET_IP_MCAST_ENTRIES  (BRCTL_IOCTL_BUFFALO_OFFSET + 10)
#define BRCTL_SET_IP_MCAST_AGING    (BRCTL_IOCTL_BUFFALO_OFFSET + 11)

#define BRCTL_SET_IP_MCAST_IFRULE (BRCTL_IOCTL_BUFFALO_OFFSET + 12)
#define BRCTL_GET_IP_MCAST_IFRULE (BRCTL_IOCTL_BUFFALO_OFFSET + 13)
#define BRCTL_SET_IP_MCAST_FLUSH    (BRCTL_IOCTL_BUFFALO_OFFSET + 14)

#define BRCTL_SET_PORT_SEPARATE (BRCTL_IOCTL_BUFFALO_OFFSET + 15)
#define BRCTL_GET_PORT_SEPARATE (BRCTL_IOCTL_BUFFALO_OFFSET + 16)

#define BRCTL_SET_MODIFIED_PRIO (BRCTL_IOCTL_BUFFALO_OFFSET + 17)

// { Added by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13

#define MAX_PORTSEP_MACADDR 5
#include <linux/if_ether.h>
struct ifPortSepMacAddr {
	int              iListNum;
	unsigned char    MacAddr[MAX_PORTSEP_MACADDR][ETH_ALEN];
};

#define BRCTL_SET_PORT_SEPARATE_ARP       (BRCTL_IOCTL_BUFFALO_OFFSET + 18)
#define BRCTL_SET_PORT_SEPARATE_DHCP      (BRCTL_IOCTL_BUFFALO_OFFSET + 19)
#define BRCTL_SET_PORT_SEPARATE_MAC       (BRCTL_IOCTL_BUFFALO_OFFSET + 20)
#define BRCTL_ADD_PORT_SEPARATE_MACADDR   (BRCTL_IOCTL_BUFFALO_OFFSET + 21)
#define BRCTL_DEL_PORT_SEPARATE_MACADDR   (BRCTL_IOCTL_BUFFALO_OFFSET + 22)
#define BRCTL_GET_PORT_SEPARATE_EXTENTION (BRCTL_IOCTL_BUFFALO_OFFSET + 23)
#define BRCTL_FLUSH_PORT_SEPARATE_MACADDR (BRCTL_IOCTL_BUFFALO_OFFSET + 24)
#define BRCTL_SET_PORT_SEPARATE_PPPOE     (BRCTL_IOCTL_BUFFALO_OFFSET + 25)
#define BRCTL_SET_PORT_SEPARATE_IPV6      (BRCTL_IOCTL_BUFFALO_OFFSET + 26)

#define BRCTL_PORTSEP_MAC   (1<<0)
#define BRCTL_PORTSEP_ARP   (1<<1)
#define BRCTL_PORTSEP_DHCP  (1<<2)
#define BRCTL_PORTSEP_PPPOE (1<<3)
#define BRCTL_PORTSEP_IPV6  (1<<4)

// } Added by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13
#endif // CONFIG_BUFFALO
//	} Merged by shatakeyama @ NTT-DATA-ITEC (2008/06/26)


#define BR_STATE_DISABLED 0
#define BR_STATE_LISTENING 1
#define BR_STATE_LEARNING 2
#define BR_STATE_FORWARDING 3
#define BR_STATE_BLOCKING 4

struct __bridge_info {
	__u64 designated_root;
	__u64 bridge_id;
	__u32 root_path_cost;
	__u32 max_age;
	__u32 hello_time;
	__u32 forward_delay;
	__u32 bridge_max_age;
	__u32 bridge_hello_time;
	__u32 bridge_forward_delay;
	__u8 topology_change;
	__u8 topology_change_detected;
	__u8 root_port;
	__u8 stp_enabled;
	__u32 ageing_time;
	__u32 gc_interval;
	__u32 hello_timer_value;
	__u32 tcn_timer_value;
	__u32 topology_change_timer_value;
	__u32 gc_timer_value;
};

struct __port_info {
	__u64 designated_root;
	__u64 designated_bridge;
	__u16 port_id;
	__u16 designated_port;
	__u32 path_cost;
	__u32 designated_cost;
	__u8 state;
	__u8 top_change_ack;
	__u8 config_pending;
	__u8 unused0;
	__u32 message_age_timer_value;
	__u32 forward_delay_timer_value;
	__u32 hold_timer_value;
};

#define FBD_ENTRY_PORT_NAME_SIZE 14

struct __fdb_entry {
	__u8 mac_addr[6];
// { Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/08/14)
#ifdef CONFIG_BUFFALO
	char port_name[FBD_ENTRY_PORT_NAME_SIZE];
	__u16 vid;
#endif
// } Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/08/14)
	__u8 port_no;
	__u8 is_local;
	__u32 ageing_timer_value;
	__u8 port_hi;
	__u8 pad0;
	__u16 unused;
};

#ifdef __KERNEL__


extern void brioctl_set(int (*ioctl_hook)(struct net *, unsigned int, void __user *));
extern int (*br_should_route_hook)(struct sk_buff *skb);

#ifdef CONFIG_BUFFALO /* for mcastsnoop */
struct net_bridge;
#endif

#endif

#endif
