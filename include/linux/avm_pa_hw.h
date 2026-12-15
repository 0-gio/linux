/*
 * Definitions for AVM packet acceleration needed for 
 * hardware support
 *
 * Copyright (c) 2011-2012 AVM GmbH <info@avm.de>
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions, and the following disclaimer,
 *    without modification.
 * 2. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * Alternatively, this software may be distributed and/or modified under the
 * terms of the GNU General Public License as published by the Free Software
 * Foundation.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
#ifndef _LINUX_AVM_PA_HW_H
#define _LINUX_AVM_PA_HW_H

/* ------------------------------------------------------------------------ */

#define AVM_PA_MAX_EGRESS             4

/* ------------------------------------------------------------------------ */

#define AVM_PA_V4_MOD_SADDR         0x0001
#define AVM_PA_V4_MOD_DADDR         0x0002
#define AVM_PA_V4_MOD_ADDR          (AVM_PA_V4_MOD_SADDR|AVM_PA_V4_MOD_DADDR)
#define AVM_PA_V4_MOD_TOS           0x0004
#define AVM_PA_V4_MOD_UPDATE_TTL    0x0008
#define AVM_PA_V4_MOD_IPHDR         (AVM_PA_V4_MOD_ADDR|AVM_PA_V4_MOD_TOS)
#define AVM_PA_V4_MOD_IPHDR_CSUM    0x0010
#define AVM_PA_V4_MOD_SPORT         0x0020
#define AVM_PA_V4_MOD_DPORT         0x0040
#define AVM_PA_V4_MOD_ICMPID        0x0080
#define AVM_PA_V4_MOD_PORT          (AVM_PA_V4_MOD_SPORT|AVM_PA_V4_MOD_DPORT)
#define AVM_PA_V4_MOD_PROTOHDR_CSUM 0x0100

struct avm_pa_v4_mod_rec {
    u16 flags;
    u32 saddr;
    u32 daddr;
    u8  tos;
    u16 l3crc_update;  /* iphdr checksum */
    union {
       u16 sport;
       u16 id;
    };
    u16 dport;
    u16 l4crc_update; /* tcp|udp checksum */
    u16 l4crc_offset; /* offsetof(struct udp|tcphdr, check) */
};

struct avm_pa_mod_rec {
   u8                       hdrcopy[AVM_PA_MAX_HEADER];
   unsigned char            hdrlen;
   unsigned char            pull_l2_len;     /* to strip l2 header */
   unsigned char            pull_encap_len;  /* to strip tunnel header */
   unsigned char            ipversion;
   struct avm_pa_v4_mod_rec v4_mod;
   unsigned char            v6_decrease_hop_limit;
   unsigned char            push_encap_len;  /* to add tunnel header */
   unsigned char            push_ipversion;
   unsigned char            push_l2_len;
   u16                      protocol;
};

/* ------------------------------------------------------------------------ */

struct avm_pa_macaddr {
   struct avm_pa_macaddr *link;
   unsigned char          mac[ETH_ALEN]; 
   avm_pid_handle         pid_handle;
   unsigned long          refcount;
};

struct avm_pa_egress {
   struct avm_pa_pkt_match         match;
   avm_pid_handle                  pid_handle;
   avm_vpid_handle                 vpid_handle;
   unsigned char                   push_l2_len;
   unsigned char                   pppoe_offset;
   unsigned char                   pppoe_hdrlen; /* L2 up to PPPoE payload */
   u8                              cpmac_prio;
   u32                             priority;
   u16                             tc_index;
   u16                             mtu;
   struct avm_pa_macaddr          *destmac;
   /* statistic */
   u32                             tx_pkts;
};

struct avm_pa_session_lru {
   struct avm_pa_session          *lru_head;
   struct avm_pa_session          *lru_tail;
};

struct avm_pa_bsession {
   struct avm_pa_bsession *link;
   u32                     hash;
   struct ethhdr           ethh;
   avm_session_handle      session_handle;
};

struct avm_pa_session {
   struct avm_pa_session          *link;
   struct avm_pa_session          *lru_next;
   struct avm_pa_session          *lru_prev;
   unsigned                        is_on_lru:1,
                                   is_on_avl:1,
                                   routed:1,
                                   in_hw:1;
   avm_session_handle              session_handle;
   unsigned short                  timeout;
   unsigned long                   endtime;
   avm_pid_handle                  ingress_pid_handle;
   avm_vpid_handle                 ingress_vpid_handle;
   struct avm_pa_pkt_match         ingress;  /* key */
   struct avm_pa_mod_rec           mod;
   struct avm_pa_egress            egress[AVM_PA_MAX_EGRESS];
   unsigned                        negress;
   struct avm_pa_bsession         *bsession;
#ifdef CONFIG_GENERIC_CONNTRACK
   struct generic_ct              *generic_ct;
   enum generic_ct_dir             generic_ct_dir;
#endif
};

/* ------------------------------------------------------------------------ */

#define AVM_PA_HW_FEATURE_DSLITE    0x00000001
#define AVM_PA_HW_FEATURE_6TO4      0x00000002

struct avm_hardware_pa {
    unsigned long features;
    int (*add_session)(struct avm_pa_session *avm_session);
    int (*change_session)(struct avm_pa_session *avm_session);
    int (*remove_session)(avm_session_handle session_id);
};

void avm_pa_register_hardware_pa(struct avm_hardware_pa *pa_functions);

void avm_pa_hardware_session_report(avm_session_handle session_id,
                                    u32 pkts, u64 bytes);

/* ------------------------------------------------------------------------ */

#endif /* _LINUX_AVM_PA_HW_H */
