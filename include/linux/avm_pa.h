/*
 *     Definitions for AVM packet acceleration
 *
 *     This program is free software; you can redistribute it and/or
 *     modify it under the terms of the GNU General Public License
 *     as published by the Free Software Foundation; either version
 *     2 of the License, or (at your option) any later version.
 */
#ifndef _LINUX_AVM_PA_H
#define _LINUX_AVM_PA_H

#include <linux/types.h>

#ifdef __KERNEL__
struct sk_buff;
#define PKT struct sk_buff
#endif

/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */

typedef unsigned char avm_pid_handle;    /* 1 - AVM_PA_MAX_PID */
typedef unsigned char avm_vpid_handle;   /* 1 - AVM_PA_MAX_VPID */

struct avm_pa_dev_info {
   avm_pid_handle  pid_handle;
   avm_vpid_handle vpid_handle;
};

struct avm_pa_stats {
   unsigned short nsessions;
   unsigned short maxsessions;
   /* packet/sec */
   u32 rx_pps;
   u32 fw_pps;
   u32 overlimit_pps;
   /* in avm_pa_pid_receive */
   u32 rx_pkts;
   u32 rx_bypass;
   u32 rx_search;
   u32 rx_match;
   u32 rx_df;
   u32 rx_mod;
   u32 rx_overlimit;
   u32 rx_dropped;
   u32 rx_irq;
   u32 rx_irqdropped;
   /* in avm_pa_pid_snoop_transmit */
   u32 tx_accelerated;
   u32 tx_local;
   u32 tx_bypass;
   u32 tx_sess_error;
   u32 tx_sess_ok;
   u32 tx_sess_exists;
   u32 tx_egress_error;
   u32 tx_egress_ok;
   /* in pa_transmit() */
   u32 fw_pkts;
   u32 fw_frags;
   u32 fw_drop;
   u32 fw_fail;
   u32 fw_frag_fail;
   /* in avm_pa_tbf_schedule() */
   u32 tbf_schedule;
   u32 tbf_reschedule;
   /* in session_gc() */
   u32 sess_timedout;
};

enum avm_pa_framing {
   avm_pa_framing_ether = 1, /* start with ethernet header */
   avm_pa_framing_ppp = 2,   /* start with ppp header */
   avm_pa_framing_ip = 3     /* start with ipv4/ipv6 header */
};

#define AVM_PA_MAX_NAME 32

struct avm_pa_pid_cfg {
   char                   name[AVM_PA_MAX_NAME];
   enum avm_pa_framing    framing; 
   u16                    default_mtu;
   void                 (*tx_func)(void *arg, PKT *pkt);
   void                  *tx_arg;
};

struct avm_pa_vpid_cfg {
   char                name[AVM_PA_MAX_NAME];
   u16                 v4_mtu;
   u16                 v6_mtu;
};

#define AVM_PA_IS_UNICAST    0 /* ((u32 *)(&stats->rx_unicast_pkt))[0] */
#define AVM_PA_IS_MULTICAST  1 /* ((u32 *)(&stats->rx_unicast_pkt))[1] */
#define AVM_PA_IS_BROADCAST  2 /* ((u32 *)(&stats->rx_unicast_pkt))[2] */

struct avm_pa_vpid_stats
{
	u32 rx_unicast_pkt;    /* ((u32 *)(&stats->rx_unicast_pkt))[0] */
	u32 rx_multicast_pkt;  /* ((u32 *)(&stats->rx_unicast_pkt))[1] */
	u32 rx_broadcast_pkt;  /* ((u32 *)(&stats->rx_unicast_pkt))[2] */
	u64 rx_bytes;
	u32 rx_discard;
	u32 tx_unicast_pkt;    /* ((u32 *)(&stats->tx_unicast_pkt))[0] */
	u32 tx_multicast_pkt;  /* ((u32 *)(&stats->tx_unicast_pkt))[1] */
	u32 tx_broadcast_pkt;  /* ((u32 *)(&stats->tx_unicast_pkt))[2] */
	u64 tx_bytes;
	u32 tx_error;
	u32 tx_discard;
};

int avm_pa_init(void);
void avm_pa_exit(void);

/*
 * avm_pa_get_stats()
 *    get global stats
 */
void avm_pa_get_stats(struct avm_pa_stats *stats);

/*
 * avm_pa_reset_stats()
 *    reset global stats
 */
void avm_pa_reset_stats(void);

/*
 * avm_pa_dev_init()
 *    initialize dev_info
 * should be called in
 * - net/core/dev.c: alloc_netdev_mq() just before call to setup()
 */
void avm_pa_dev_init(struct avm_pa_dev_info *devinfo);

/*
 * avm_pa_dev_pid_register()
 *    register a pid for dev
 * returns:
 *    0: vpid registered
 *   <0: no handle left to register vpid
 */
int avm_pa_dev_pid_register(struct avm_pa_dev_info *devinfo,
                        struct avm_pa_pid_cfg *cfg);

/*
 * avm_pa_dev_vpid_register()
 *    register a vpid for dev
 * returns:
 *    0: vpid registered
 *   <0: no handle left to register vpid
 */
int avm_pa_dev_vpid_register(struct avm_pa_dev_info *devinfo,
                             struct avm_pa_vpid_cfg *cfg);

/*
 * avm_pa_dev_unregister()
 *    unregister pid and pid
 * should be called in
 * - net/core/dev.c: netdev_run_todo() just before call to dev->destructor
 */
void avm_pa_dev_unregister(struct avm_pa_dev_info *devinfo);

/*
 * avm_pa_vpid_set_ipv4_mtu
 *    set mtu for ipv4
 */
void avm_pa_dev_set_ipv4_mtu(struct avm_pa_dev_info *devinfo, u16 mtu);

/*
 * avm_pa_vpid_set_ipv6_mtu
 *    set mtu for ipv6
 */
void avm_pa_dev_set_ipv6_mtu(struct avm_pa_dev_info *devinfo, u16 mtu);

/*
 * avm_pa_dev_get_stats()
 *    get vpid stats
 * returns:
 *    < 0: vpid not registered, "stats" set to zero
 *      0: statistic copied to "stats"
 */
int avm_pa_dev_get_stats(struct avm_pa_dev_info *devinfo,
                         struct avm_pa_vpid_stats *stats);

/*
 * avm_pa_dev_reset_stats()
 *    reset vpid stats
 * returns:
 *    < 0: vpid not registered.
 *      0: statistic reseted to zero
 */
int avm_pa_dev_reset_stats(struct avm_pa_dev_info *devinfo);

/* ------------------------------------------------------------------------ */
/* -------- pkt info structs and definitions ------------------------------ */
/* ------------------------------------------------------------------------ */

#define AVM_PA_MAX_HEADER 128 /* maximum bytes save from header */

#define AVM_PA_LLC              0x01  /* not used in the moment */
#define AVM_PA_ETH              0x02
#define AVM_PA_ETH_SADDR        (AVM_PA_ETH|0x0100)
#define AVM_PA_ETH_DADDR        (AVM_PA_ETH|0x0200)
#define AVM_PA_ETH_PROTO        (AVM_PA_ETH|0x0300)
#define AVM_PA_MAX_ETH_MATCH 3
#define AVM_PA_ETH_P            0x03
#define AVM_PA_VLAN             0x04
#define AVM_PA_VLAN_ID          (AVM_PA_VLAN|0x0100)
#define AVM_PA_MAX_VLAN_MATCH 1
#define AVM_PA_PPPOE            0x05
#define AVM_PA_PPPOE_SID        (AVM_PA_PPPOE|0x0100)
#define AVM_PA_MAX_PPPOE_MATCH 1
#define AVM_PA_PPP              0x06
#define AVM_PA_PPP_PROTO        (AVM_PA_PPP|0x0100)
#define AVM_PA_MAX_PPP_MATCH 1
#define AVM_PA_IPVERSION        0x07
#define AVM_PA_MAX_IPVERSION_MATCH 0
#define AVM_PA_IPV4             0x08
#define AVM_PA_IPV4_SADDR       (AVM_PA_IPV4|0x0100)
#define AVM_PA_IPV4_DADDR       (AVM_PA_IPV4|0x0200)
#define AVM_PA_IPV4_TOS         (AVM_PA_IPV4|0x0400)
#define AVM_PA_IPV4_PROTO       (AVM_PA_IPV4|0x0800)
#define AVM_PA_IPV4_FRAGINFO    (AVM_PA_IPV4|0x1000)
#define AVM_PA_MAX_IPV4_MATCH 4
#define AVM_PA_IPV6             0x09
#define AVM_PA_IPV6_SADDR       (AVM_PA_IPV6|0x0100)
#define AVM_PA_IPV6_DADDR       (AVM_PA_IPV6|0x0200)
#define AVM_PA_IPV6_PROTO       (AVM_PA_IPV6|0x0400)
#define AVM_PA_MAX_IPV6_MATCH 3
#define AVM_PA_IPPROTO          0x0A
#define AVM_PA_IPPROTO_PORTS    (AVM_PA_IPPROTO|0x0100)
#define AVM_PA_IPPROTO_ICMPTYPE (AVM_PA_IPPROTO|0x0200)
#define AVM_PA_MAX_IPPROTO_MATCH 1

#define AVM_PA_MAJOR_TYPE(type)   ((type)&0xff)

/*
 * calculated maximum needed number of matches
 * for DS-Lite or 6to4 tunnel
 */

#define AVM_PA_MAX_MATCH_FOR_CHECK (\
                            AVM_PA_MAX_ETH_MATCH + \
                            AVM_PA_MAX_VLAN_MATCH + \
                            AVM_PA_MAX_PPPOE_MATCH + \
                            AVM_PA_MAX_PPP_MATCH + \
                            AVM_PA_MAX_IPVERSION_MATCH + \
                            AVM_PA_MAX_IPV4_MATCH + \
                            AVM_PA_MAX_IPV6_MATCH + \
                            AVM_PA_MAX_IPPROTO_MATCH)

#define AVM_PA_MAX_MATCH 16

#if AVM_PA_MAX_MATCH < AVM_PA_MAX_MATCH_FOR_CHECK
#error AVM_PA_MAX_MATCH to small
#endif

struct avm_pa_match_info {
   unsigned char offset;
   unsigned char len;
};

/*
 * IPv6 + IPv4 + UDP => IPv4 + UDP
 *        IPv4 + UDP => IPv4 + UDP
 */
#define AVM_PA_PKTTYPE_NONE          0x0000

#define AVM_PA_PKTTYPE_IPV6          0x0600
#define AVM_PA_PKTTYPE_IPV4          0x0400
#define AVM_PA_PKTTYPE_IP_MASK       0x0f00
#define AVM_PA_PKTTYPE_IP_VERSION(t) (((t)>>8)&0xf)

#define AVM_PA_PKTTYPE_IPV6ENCAP     0x6000
#define AVM_PA_PKTTYPE_IPV4ENCAP     0x4000
#define AVM_PA_PKTTYPE_IPENCAP_MASK  0xf000
#define AVM_PA_PKTTYPE_IPENCAP_VERSION(t) (((t)>>12)&0xf)

#define AVM_PA_PKTTYPE_PROTO_MASK   0x00ff

#define AVM_PA_PKTTYPE_BASE_MASK    (AVM_PA_PKTTYPE_IP_MASK|AVM_PA_PKTTYPE_PROTO_MASK)

#define AVM_PA_PKTTYPE_BASE_EQ(t1,t2) ((t1) & AVM_PA_PKTTYPE_BASE_MASK) == ((t2) & AVM_PA_PKTTYPE_BASE_MASK)
#define AVM_PA_PKTTYPE_EQ(t1,t2) (t1 == t2)


#define AVM_PA_OFFSET_NOT_SET   0xff

struct avm_pa_pkt_match {
   unsigned char               casttype;   /* unicast, multicast, broadcast */
   unsigned char               fragok:1,   /* IPv4 without DF-Bit */
                               fin:1,      /* TCP with fin or rst */
                               syn:1;      /* TCP with syn */
   u16                         pkttype;
   u8                          hdrcopy[AVM_PA_MAX_HEADER];
   struct avm_pa_match_info    match[AVM_PA_MAX_MATCH];
   unsigned short              matchtype[AVM_PA_MAX_MATCH];
   unsigned char               nmatch;
   unsigned char               hdrlen;
   unsigned char               pppoe_offset; /* offset of pppoe header */
   unsigned char               encap_offset; /* offset of tunnel header */
   unsigned char               ip_offset;    /* offset of (inner) ip header */
};

struct avm_pa_pkt_info {
   avm_pid_handle              ingress_pid_handle;
   avm_vpid_handle             ingress_vpid_handle;
   avm_vpid_handle             egress_vpid_handle;
   short                       session_handle;
   u8                          routed;
   u8                          can_be_accelerated;
   u8                          is_accelerated;
   struct avm_pa_pkt_match     match;
};

#define AVM_PA_RX_FRAGMENT          3  /* is fragment, cannot be accelerated */
#define AVM_PA_RX_BYPASS            2  /* packet cannot be accelerated */
#define AVM_PA_RX_OK                1  /* packet maybe be accelerated */
#define AVM_PA_RX_ACCELERATED	    0  /* packet was accelerated */
#define AVM_PA_RX_ERROR_STATE      -1  /* state machine problem ? */
#define AVM_PA_RX_ERROR_LEN        -2  /* packet too short */
#define AVM_PA_RX_ERROR_IPVERSION  -3  /* illegal ip version */
#define AVM_PA_RX_ERROR_MATCH      -4  /* too much header */
#define AVM_PA_RX_ERROR_HDR        -5  /* too much ip header */

/*
 * avm_pa_dev_receive()
 *   if vpid set: remember ingress vpid, for statistics
 *   if pid set:  function tries to accelerate packet
 * returns:
 *   < 0: you can free the packet or send it the slow way to get it dropped
 *     0: packet was accelerated (so it is gone, don't free it)
 *   > 0: send packet the slow way
 * should be called in
 * - net/core/dev.c: netif_receive_skb() before protocol handling
 */
int avm_pa_dev_receive(struct avm_pa_dev_info *devinfo, PKT *pkt);

/*
 * avm_pa_dev_vpid_snoop_receive()
 *   if vpid set: remember ingress vpid, for statistics
 */
void avm_pa_dev_vpid_snoop_receive(struct avm_pa_dev_info *devinfo, PKT *pkt);

/*
 * avm_pa_mark_routed()
 *   mark packet as routed
 * should be called in
 * - net/ipv4/ip_forward.c: ip_forward_finish()
 * - net/ipv6/ip6_output.c: ip6_forward_finish()
 */
void avm_pa_mark_routed(PKT *pkt);

/*
 * avm_pa_do_not_accelerate()
 *    mark packet to not create a session
 * should be called
 * - for packets manipulate by ALG (FTP-Control, tftp, ...)
 * - in net/ipv4/mcfastforward.c: mcfw_multicast_forward() (for now)
 */
void avm_pa_do_not_accelerate(PKT *pkt);

#define AVM_PA_TX_BYPASS            4  /* packet cannot be accelerated */
#define AVM_PA_TX_SESSION_EXISTS    3  /* session already exists */
#define AVM_PA_TX_EGRESS_ADDED      2  /* egress in session added */
#define AVM_PA_TX_SESSION_ADDED     1  /* session added */
#define AVM_PA_TX_OK                0  /* nothing done */
#define AVM_PA_TX_ERROR_SESSION    -1  /* session creation failed */
#define AVM_PA_TX_ERROR_EGRESS     -2  /* egress creation failed */

/*
 * avm_pa_dev_snoop_transmit()
 *   if vpid set: remember egress vpid, for statistics
 *   if pid set:  try to create a session for this packet
 * returns:
 *   > 0: some action done
 *     0: nothing done or egress vpid remembered
 *   < 0: some error
 * should be called in
 * - net/core/dev.c: dev_queue_xmit() before picking tx queue
 *   if dev has an pid set.
 */
int avm_pa_dev_snoop_transmit(struct avm_pa_dev_info *devinfo, PKT *pkt);

/*
 * avm_pa_dev_vpid_snoop_transmit()
 *   if vpid set: remember egress vpid, for statistics
 */
void avm_pa_dev_vpid_snoop_transmit(struct avm_pa_dev_info *devinfo, PKT *pkt);

#endif /* _LINUX_AVM_PA_H */
