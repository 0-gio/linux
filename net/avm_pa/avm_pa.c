/*
 * Packet Accelerator Interface
 *
 * vim: expandtab fileencoding=utf-8
 *
 * PID  - pheripheral ID
 *        Identifies a low level device, may be a network driver or
 *        for ATM, every VCC has its own PID
 * VPID - virtual pheripheral ID
 *        Is assigned to a network device or a virtual network device
 *
 * Examples:
 *   ATA Mode:
 *      Name      NetDev  VirtualNetDev  PID    VPID
 *      cpmac0    yes     no             yes    yes (cpmac0)
 *      eth0      yes     no             no     yes (cpmac0)
 *      ath0      yes     no             yes    yes (ath0)
 *      internet  no      yes            no     yes (cpmac0)
 *      voip      no      yes            no     yes (cpmac0)
 *   DSL Mode (one PVCs):
 *      Name      NetDev  VirtualNetDev  PID    VPID
 *      cpmac0    yes     no             yes    yes (cpmac0)
 *      eth0      yes     no             no     yes (cpmac0)
 *      ath0      yes     no             yes    yes (ath0)
 *      vcc0      no      yes            yes    yes (vcc0)
 *      internet  no      yes            no     yes (vcc0)
 *      voip      no      yes            no     yes (vcc0)
 *   DSL Mode (two PVCs):
 *      Name      NetDev  VirtualNetDev  PID    VPID
 *      cpmac0    yes     no             yes    yes (cpmac0)
 *      eth0      yes     no             no     yes (cpmac0)
 *      ath0      yes     no             yes    yes (ath0)
 *      vcc0      no      yes            yes    yes (vcc0)
 *      vcc1      no      yes            yes    yes (vcc1)
 *      internet  no      yes            no     yes (vcc0)
 *      voip      no      yes            no     yes (vcc1)
 *   VDSL Mode:
 *      Name      NetDev  VirtualNetDev  PID    VPID
 *      cpmac0    yes     no             yes    yes (cpmac0)
 *      eth0      yes     no             no     yes (cpmac0)
 *      ath0      yes     no             yes    yes (ath0)
 *      vdsl      no      yes            yes    yes (vdsl)
 *      internet  no      yes            no     yes (vdsl)
 *      voip      no      yes            no     yes (vdsl)
 */

#ifdef __KERNEL__
#include <linux/version.h>
#include <linux/types.h>
#include <linux/skbuff.h>
#include <linux/if_ether.h>
#include <net/ip.h>
#include <net/ipv6.h>
#include <net/icmp.h>
#include <net/checksum.h>
#include <net/pkt_sched.h>
#include <linux/pkt_sched.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
#define PSCHED_TICKS2NS(x)  PSCHED_US2NS(x)
#define PSCHED_NS2TICKS(x)  PSCHED_NS2US(x)
#endif
#include <linux/kthread.h>
#include <linux/hrtimer.h>
#ifdef CONFIG_AVM_PA
#include <linux/avm_pa.h>
#else
#include "avm_pa.h"
#endif
#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif

#undef TESTMODE_CRCCHECK

#define ipv6fraghdr frag_hdr 
#define IP6_OFFSET  0xFFF8

static inline void set_ip_checksum(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   iph->check = 0;
   iph->check = csum_fold(csum_partial((unsigned char *)iph, iphlen, 0));
}

#ifdef TESTMODE_CRCCHECK

static inline int ip_checksum_ok(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   unsigned int sum;
   sum = csum_fold(csum_partial((unsigned char *)iph, iphlen, 0));
   return sum == 0;
}

static inline void set_tcp_checksum(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct tcphdr *tcph = (struct tcphdr *)(((char *)iph)+iphlen);
   u16 len = ntohs(iph->tot_len)-iphlen; /* ntohs(udph->len); */
   unsigned int sum;

   tcph->check = 0;
   sum = csum_partial((unsigned char *)tcph, len, 0);
   sum = csum_tcpudp_magic(iph->saddr, iph->daddr, len, iph->protocol, sum);
   tcph->check = sum;
}

static inline int tcp_checksum_ok(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct tcphdr *tcph = (struct tcphdr *)(((char *)iph)+iphlen);
   u16 len = ntohs(iph->tot_len)-iphlen; /* ntohs(udph->len); */
   unsigned int sum;

   sum = csum_partial((unsigned char *)tcph, len, 0);
   sum = csum_tcpudp_magic(iph->saddr, iph->daddr, len, iph->protocol, sum);
   return sum == 0;
}

static inline void set_udp_checksum(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct udphdr *udph = (struct udphdr *)(((char *)iph)+iphlen);
   u16 len = ntohs(iph->tot_len)-iphlen; /* ntohs(udph->len); */
   unsigned int sum;

   udph->check = 0;
   
   sum = csum_partial((unsigned char *)udph, len, 0);
   sum = csum_tcpudp_magic(iph->saddr, iph->daddr, len, iph->protocol, sum);
   udph->check = sum ? sum : 0xffff;
}

static inline int udp_checksum_ok(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct udphdr *udph = (struct udphdr *)(((char *)iph)+iphlen);
   u16 len = ntohs(iph->tot_len)-iphlen; /* ntohs(udph->len); */
   unsigned int sum;

   sum = csum_partial((unsigned char *)udph, len, 0);
   sum = csum_tcpudp_magic(iph->saddr, iph->daddr, len, iph->protocol, sum);
   return sum == 0;
}

static inline void set_icmp_checksum(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct icmphdr *icmph = (struct icmphdr *)(((char *)iph)+iphlen);
   unsigned short len = ntohs(iph->tot_len)-iphlen;

   icmph->checksum = 0;
   icmph->checksum = csum_fold(csum_partial((unsigned char *)icmph, len, 0));
}

static inline int icmp_checksum_ok(struct iphdr *iph)
{
   int iphlen = iph->ihl<<2;
   struct icmphdr *icmph = (struct icmphdr *)(((char *)iph)+iphlen);
   unsigned short len = ntohs(iph->tot_len)-iphlen;
   unsigned int sum;

   sum = csum_fold(csum_partial((unsigned char *)icmph, len, 0));
   return sum == 0;
}

#endif

static inline int rand(void)
{
   int x;
   get_random_bytes(&x, sizeof(x));
   return x;
}

#define PKT_DATA(pkt)   (pkt)->data
#define PKT_LEN(pkt)   (pkt)->len
#define PKT_PULL(pkt, len) skb_pull(pkt, len)
#define PKT_PUSH(pkt, len) skb_push(pkt, len)
#define PKT_ALLOC(len) pa_alloc_skb(len)
#define PKT_FREE(pkt)  dev_kfree_skb_any(pkt)
#define PKT_COPY(pkt)  skb_copy(pkt, GFP_ATOMIC)
#define PKT_TRIM(pkt, len)  skb_trim(pkt, len)

static inline struct sk_buff *pa_alloc_skb(unsigned len)
{
   struct sk_buff *skb;
   skb = alloc_skb(len+128+128, GFP_ATOMIC);
   if (skb) {
      skb_reserve(skb, 128);
      skb_put(skb, len);
   }
   return skb;
}

static int pa_printk(void *type, const char *format, ...)
#ifdef __GNUC__
        __attribute__ ((__format__(__printf__, 2, 3)))
#endif
;

static int pa_printk(void *type, const char *format, ...)
{
   va_list args;
   int rc;

   va_start(args, format);
   if (type) printk("%s", (char *)type);
   rc = vprintk(format, args);
   va_end(args);
   return rc;
}

/* ------------------------------------------------------------------------ */

#define constant_htons(x)   __constant_htons(x)

#undef IPPROTO_IPENCAP
#define IPPROTO_IPENCAP 4

/* ------------------------------------------------------------------------ */

/* vlan_id:12   802.1Q 9.3.2.3 */
/* vlan_cfi:1   802.1Q 9.1 e2 (== 0, no E-RIF) */
/* vlan_prio:3  802.1Q Appendix H.2 */

struct vlanhdr {
   u16 vlan_tci;
#define VLAN_ID(p)   (ntohs((p)->vlan_tci) & 0xfff)
#define VLAN_PRIO(p) (ntohs((p)->vlan_tci) >> 13)
#define VLAN_CFI(p)  ((ntohs((p)->vlan_tci) & 0x1000) ? 1 : 0)
   u16 vlan_proto;
};

/* ------------------------------------------------------------------------ */

struct pppoehdr {
#if defined (__BIG_ENDIAN_BITFIELD)
    u8 type:4;
    u8 ver:4;
#elif defined(__LITTLE_ENDIAN_BITFIELD)
    u8 ver:4;
    u8 type:4;
#else
#error  "Please fix <asm/byteorder.h>"
#endif
    u8 code;
    u16 sid;
    u16 length;
};
#define ETH_P_PPP_SESS ETH_P_PPP_SES

#define AVM_PA_USE_IRQLOCK

static DEFINE_RWLOCK(avm_pa_lock);

#endif /* __KERNEL__ */

/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */

#ifndef __KERNEL__
static struct avm_pa_pkt_info g_pktinfo;
#define AVM_PKT_INFO(pkt)    (&g_pktinfo)
#endif

/* ------------------------------------------------------------------------ */

#define AVM_PA_GC_TIMEOUT             1 /* secs */
#define AVM_PA_LC_TIMEOUT             2 /* secs */
#define AVM_PA_MAX_PID               32
#define AVM_PA_MAX_VPID              32
#define AVM_PA_MAX_SESSION          256
#define AVM_PA_MAX_EGRESS             4

#define AVM_PA_MAX_TBF_QUEUE_LEN     128
#define AVM_PA_MAX_IRQ_QUEUE_LEN      64

#define AVM_PA_EST_DEFAULT_IDX        0 /* 0 - 5 => 0.25sec - 8sec */
#define AVM_PA_EST_DEFAULT_EWMA_LOG   3 /* 1 - 31 */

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
#define AVM_PA_V4_MOD_PROTOHDR      (AVM_PA_V4_MOD_SPORT|AVM_PA_V4_MOD_DPORT|AVM_PA_V4_MOD_ICMPID)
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
   u32                             tx_pkts;
};

struct avm_pa_session_lru {
   struct avm_pa_session          *lru_head;
   struct avm_pa_session          *lru_tail;
};

struct avm_pa_session {
   struct avm_pa_session          *avl_next[2];
   int                             avl_bal;
   struct avm_pa_session          *lru_next;
   struct avm_pa_session          *lru_prev;
   unsigned                        is_on_lru:1,
                                   is_on_avl:1,
                                   routed:1;
   short                           session_handle;
   unsigned short                  timeout;
   unsigned long                   endtime;
   avm_pid_handle                  ingress_pid_handle;
   avm_vpid_handle                 ingress_vpid_handle;
   struct avm_pa_pkt_match         ingress;  /* key */
   struct avm_pa_mod_rec           mod;
   struct avm_pa_egress            egress[AVM_PA_MAX_EGRESS];
   unsigned                        negress;
#ifdef CONFIG_GENERIC_CONNTRACK
   struct generic_ct              *generic_ct;
   enum generic_ct_dir             generic_ct_dir;
#endif
};

/* ------------------------------------------------------------------------ */

struct avm_pa_pid {
   struct avm_pa_pid_cfg  cfg;
   avm_pid_handle         pid_handle;
   struct avm_pa_session *tree;
   u32                    tx_pkts;
};

struct avm_pa_vpid {
   struct avm_pa_vpid_cfg   cfg;
   avm_vpid_handle          vpid_handle;
   struct avm_pa_vpid_stats stats;
};

struct avm_pa_est {
   unsigned                  idx;
   unsigned                  ewma_log;
   u32                       last_packets;
   u32                       avpps;
};

struct avm_pa_tbf
{
    struct hrtimer timer;
	u32            buffer;
	u32            pbuffer;
	u32            pkttime;
	long           tokens;
	long	       ptokens;
	psched_time_t  t_c;
};

struct avm_pa_global {
   int                       disabled;
   int                       fw_disabled;
   int                       dbgsession;
   int                       dbgnosession;
   int                       dbgtrace;
   int                       dbgmatch;
   int                       crccheck;
   unsigned long             tcp_timeout_secs;
   unsigned long             fin_timeout_secs;
   unsigned long             udp_timeout_secs;
   unsigned long             echo_timeout_secs;
   struct avm_pa_pid         pid_array[AVM_PA_MAX_PID];
   struct avm_pa_vpid        vpid_array[AVM_PA_MAX_VPID];
   struct avm_pa_session     sess_array[AVM_PA_MAX_SESSION];
   struct avm_pa_session_lru sess_lru;
   struct avm_pa_stats       stats;
#ifdef __KERNEL__
   struct timer_list         gc_timer;
   struct sk_buff_head       irqqueue;
   struct tasklet_struct     irqtasklet;

   /* packet rate estimater */
   int                       est_idx;
   int                       ewma_log;
   struct timer_list         est_timer;
   struct avm_pa_est         rx_est;
   struct avm_pa_est         fw_est;
   struct avm_pa_est         overlimit_est;
   /* tbf for packets per second */
   int                       load_control;
   int                       tbf_enabled;
   int                       load_reduce;
   unsigned                  maxrate;     /* pkt/s at load_reduce == 0 */
   unsigned                  rate;        /* pkt/s */
   unsigned                  pktbuffer;   /* # pkts */
   unsigned                  pktpeak;     /* # pkts */
   struct avm_pa_tbf         tbf;
   struct sk_buff_head       tbfqueue;
   struct tasklet_struct     tbftasklet;
   struct task_struct       *task;
   struct timer_list         lc_timer;
   u32                       lc_overlimit; /* rx_overlimit at last tick */
#ifdef CONFIG_AVM_POWERMETER
   void                     *load_control_handle;
#endif
   /* ... */
   int                       tok_pos;
#define TOK_SAMLES  64
   int                       tok_state[TOK_SAMLES];
   unsigned                  tok_overtime[TOK_SAMLES];
   unsigned                  tok_rate[TOK_SAMLES];
   unsigned                  tok_pps[TOK_SAMLES];
   unsigned long             tok_overlimit[TOK_SAMLES];
#endif
} pa_glob;


#define PA_PID(handle)     (&pa_glob.pid_array[(handle)%AVM_PA_MAX_PID])
#define PA_VPID(handle)    (&pa_glob.vpid_array[(handle)%AVM_PA_MAX_VPID])
#define PA_SESSION(handle) (&pa_glob.sess_array[(handle)%AVM_PA_MAX_SESSION])
#define PA_SESS_LRU()      (&pa_glob.sess_lru)
#define PA_STATS()         (&pa_glob.stats)

/* ------------------------------------------------------------------------ */

static void pa_session_gc(int force);

/* ------------------------------------------------------------------------ */
/* -------- utilities ----------------------------------------------------- */
/* ------------------------------------------------------------------------ */

typedef int pa_fprintf(void *, const char *, ...)
#ifdef __GNUC__
        __attribute__ ((__format__(__printf__, 2, 3)))
#endif
        ;

static const char *framing2str(enum avm_pa_framing framing)
{
   switch (framing) {
     case avm_pa_framing_ether: return "ether";
     case avm_pa_framing_ppp: return "ppp";
     case avm_pa_framing_ip: return "ip";
   }
   return "undefined";
}

static const char *in6_addr2str(const void *cp, char *buf, size_t size)
{
    const struct in6_addr *s = (const struct in6_addr *)cp;
    snprintf(buf, size, "%x:%x:%x:%x:%x:%x:%x:%x",
                    ntohs(s->s6_addr16[0]), ntohs(s->s6_addr16[1]),
                    ntohs(s->s6_addr16[2]), ntohs(s->s6_addr16[3]),
                    ntohs(s->s6_addr16[4]), ntohs(s->s6_addr16[5]),
                    ntohs(s->s6_addr16[6]), ntohs(s->s6_addr16[7]));
    return buf;
}

static const char *in_addr2str(const void *cp, char *buf, size_t size)
{
    const unsigned char *s = (const unsigned char *)cp;
    snprintf(buf, size, "%d.%d.%d.%d", s[0], s[1], s[2], s[3]);
    return buf;
}

static const char *mac2str(const void *cp, char *buf, size_t size)
{
    const unsigned char *mac = (const unsigned char *)cp;
    snprintf(buf, size, "%02X:%02X:%02X:%02X:%02X:%02X",
                        mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return buf;
}

static const char *pkttype2str(u16 pkttype, char *buf, size_t size)
{
   char *p = buf;
   char *end = p + size;

   if (pkttype == AVM_PA_PKTTYPE_NONE) {
      snprintf(p, end-p, "none");
      return buf;
   }

   switch (pkttype & AVM_PA_PKTTYPE_IPENCAP_MASK) {
      case AVM_PA_PKTTYPE_IPV6ENCAP:
         snprintf(p, end-p, "IPv6+");
         p += strlen(p);
         break;
      case AVM_PA_PKTTYPE_IPV4ENCAP:
         snprintf(p, end-p, "IPv4+");
         p += strlen(p);
         break;
   }
   switch (pkttype & AVM_PA_PKTTYPE_IP_MASK) {
      case AVM_PA_PKTTYPE_IPV6:
         snprintf(p, end-p, "IPv6");
         p += strlen(p);
         break;
      case AVM_PA_PKTTYPE_IPV4:
         snprintf(p, end-p, "IPv4");
         p += strlen(p);
         break;
   }
   switch (pkttype & AVM_PA_PKTTYPE_PROTO_MASK) {
      case IPPROTO_UDP:
         snprintf(p, end-p, "+UDP");
         p += strlen(p);
         break;
      case IPPROTO_TCP:
         snprintf(p, end-p, "+TCP");
         p += strlen(p);
         break;
      case IPPROTO_ICMP:
         snprintf(p, end-p, "+ICMP");
         p += strlen(p);
         break;
      case IPPROTO_ICMPV6:
         snprintf(p, end-p, "+ICMPV6");
         p += strlen(p);
         break;
      default:
         snprintf(p, end-p, "+P%u", pkttype & AVM_PA_PKTTYPE_PROTO_MASK);
         p += strlen(p);
         break;
   }
   return buf;
}

static char *data2hex(void *data, int datalen,
                      char *buf, int bufsiz)
{
   static char hexchars[] = "0123456789ABCDEF";
   unsigned char *databuf = (unsigned char *)data;
   char *s = buf;
   char *end = buf+bufsiz;
   int i;

   snprintf(s, end-s, "%d: ", datalen);
   s += strlen(s);
   
   for (i=0; i < datalen && s + 3 < end; i ++) {
      *s++ = hexchars[(databuf[i] >> 4) & 0xf];
      *s++ = hexchars[databuf[i] & 0xf];
   }
   *s = 0;
   return buf;
}

/* ------------------------------------------------------------------------ */
/* -------- parsing of packets -------------------------------------------- */
/* ------------------------------------------------------------------------ */

static inline void pa_reset_match(struct avm_pa_pkt_match *info)
{
   info->nmatch = 0;
   info->casttype = AVM_PA_IS_UNICAST;
   info->fragok = 0;
   info->fin = 0;
   info->syn = 0;
   info->pkttype = AVM_PA_PKTTYPE_NONE;
   info->pppoe_offset = AVM_PA_OFFSET_NOT_SET;
   info->encap_offset = AVM_PA_OFFSET_NOT_SET;
   info->ip_offset = AVM_PA_OFFSET_NOT_SET;
   info->hdrlen = 0;
}

static inline int pa_add_match(struct avm_pa_pkt_match *info,
                               unsigned offset, unsigned len,
                               unsigned type)
{
   if (info->nmatch < AVM_PA_MAX_MATCH) {
      info->match[info->nmatch].offset = offset;
      info->match[info->nmatch].len = len;
      info->matchtype[info->nmatch] = type;
      info->nmatch++;
      return 0;
   }
   return -1;
}

#define pa_add_member_match(info, offset, stype, member, type) pa_add_match((info), (offset)+offsetof(stype, member), sizeof(((stype *)0)->member), (type))

/* ------------------------------------------------------------------------ */

static int set_pkt_match(enum avm_pa_framing framing,
                         u8 *data, u8 *end,
                         struct avm_pa_pkt_match *info,
                         int ffaspkt)
{
   struct ethhdr *ethh;
   struct vlanhdr *vlanh;
   struct ipv6hdr *ipv6h;
   struct iphdr *iph;
   u16 ethproto;
   u8 ipproto;
   u8 *p = data;
   int state = 0;

   switch (framing) {
      case avm_pa_framing_ip:
         state = AVM_PA_IPVERSION;
         break;
      case avm_pa_framing_ppp:
         state = AVM_PA_PPP;
         break;
      case avm_pa_framing_ether:
         state = AVM_PA_ETH;
         break;
   }

   while (p < end) {
      int offset = p-data;
      switch (state) {

         case AVM_PA_ETH:
            ethh = (struct ethhdr *)p;

            if (ethh->h_dest[0] & 1) {
               if (ethh->h_dest[0] == 0xff)
                  info->casttype = AVM_PA_IS_BROADCAST;
               else
                  info->casttype = AVM_PA_IS_MULTICAST;
            }

            if (pa_add_member_match(info, offset, struct ethhdr,
                                    h_source, AVM_PA_ETH_SADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct ethhdr,
                                    h_dest, AVM_PA_ETH_DADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct ethhdr,
                                    h_proto, AVM_PA_ETH_PROTO) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            p += sizeof(struct ethhdr);
            state = AVM_PA_ETH_P;
            ethproto = ethh->h_proto;
            continue;

         case AVM_PA_VLAN:
            vlanh = (struct vlanhdr *)p;
            if (pa_add_member_match(info, offset, struct vlanhdr,
                                    vlan_tci, AVM_PA_VLAN_ID) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            p += sizeof(struct vlanhdr);
            state = AVM_PA_ETH_P;
            ethproto = vlanh->vlan_proto;
            continue;

         case AVM_PA_ETH_P:
            switch (ethproto) {
               case constant_htons(ETH_P_PPP_SESS):
                  state = AVM_PA_PPPOE;
                  continue;
               case constant_htons(ETH_P_IP):
                  state = AVM_PA_IPV4;
                  continue;
               case constant_htons(ETH_P_IPV6):
                  state = AVM_PA_IPV6;
                  continue;
               case constant_htons(ETH_P_8021Q):
                  state = AVM_PA_VLAN;
                  continue;
            }
            return AVM_PA_RX_BYPASS;

         case AVM_PA_PPPOE:
            if (pa_add_member_match(info, offset, struct pppoehdr,
                                    sid, AVM_PA_PPPOE_SID) < 0)
                return AVM_PA_RX_ERROR_MATCH;
            p += sizeof(struct pppoehdr);
            info->pppoe_offset = offset;
            state = AVM_PA_PPP;
            continue;

         case AVM_PA_PPP:
            if (p[0] == 0x00) {
               if (p[1] == 0x21) {
                  if (pa_add_match(info, p-data, 2, AVM_PA_PPP_PROTO) < 0)
                     return AVM_PA_RX_ERROR_MATCH;
                  p += 2;
                  state = AVM_PA_IPV4;
                  continue;
               }
               if (p[1] == 0x57) {
                  if (pa_add_match(info, p-data, 2, AVM_PA_PPP_PROTO) < 0)
                     return AVM_PA_RX_ERROR_MATCH;
                  p += 2;
                  state = AVM_PA_IPV6;
                  continue;
               }
            }
            return AVM_PA_RX_BYPASS;

         case AVM_PA_IPVERSION:
            /*
             * we may add a match for IP version ?
             */
            if ((p[0] & 0xf0) == 0x40 && (p[0] & 0x0f) >= 5) {
               state = AVM_PA_IPV4;
               continue;
            }
            if ((p[0] & 0xf0) == 0x60) {
               state = AVM_PA_IPV6;
               continue;
            }
            return AVM_PA_RX_ERROR_IPVERSION;

         case AVM_PA_IPV4:
            iph = (struct iphdr *)p;


            if (ipv4_is_lbcast(iph->daddr)) 
               info->casttype = AVM_PA_IS_BROADCAST;
            else if (ipv4_is_multicast(iph->daddr)) 
               info->casttype = AVM_PA_IS_MULTICAST;

            if (pa_add_member_match(info, offset, struct iphdr,
                                    saddr, AVM_PA_IPV4_SADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct iphdr,
                                    daddr, AVM_PA_IPV4_DADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct iphdr,
                                    tos, AVM_PA_IPV4_TOS) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct iphdr,
                                    protocol, AVM_PA_IPV4_PROTO) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (iph->frag_off & constant_htons(IP_OFFSET))
               return AVM_PA_RX_FRAGMENT;
            if ((iph->frag_off & constant_htons(IP_MF)) && !ffaspkt)
               return AVM_PA_RX_FRAGMENT;
            if ((iph->frag_off & constant_htons(IP_DF)) == 0)
               info->fragok = 1;
            if (pa_add_member_match(info, offset, struct iphdr,
                                    frag_off, AVM_PA_IPV4_FRAGINFO) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            p += (iph->ihl<<2);
            if (iph->protocol == IPPROTO_IPV6) {
               if (info->pkttype != AVM_PA_PKTTYPE_NONE) 
                  return AVM_PA_RX_ERROR_HDR;
               info->pkttype |= AVM_PA_PKTTYPE_IPV4ENCAP;
               info->encap_offset = offset;
               state = AVM_PA_IPV6;
               continue;
            } else if (iph->protocol == IPPROTO_IPENCAP) {
               if (info->pkttype != AVM_PA_PKTTYPE_NONE) 
                  return AVM_PA_RX_ERROR_HDR;
               info->pkttype |= AVM_PA_PKTTYPE_IPV4ENCAP;
               info->encap_offset = offset;
               state = AVM_PA_IPV4;
               continue;
            } else {
               info->pkttype |= AVM_PA_PKTTYPE_IPV4;
               info->ip_offset = offset;
               state = AVM_PA_IPPROTO;
               ipproto = iph->protocol;
            }
            continue;

         case AVM_PA_IPV6:
            ipv6h = (struct ipv6hdr *)p;

            if (ipv6h->daddr.s6_addr[0] == 0xff)
               info->casttype = AVM_PA_IS_MULTICAST;

            if (pa_add_member_match(info, offset, struct ipv6hdr,
                                    saddr, AVM_PA_IPV6_SADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct ipv6hdr,
                                    daddr, AVM_PA_IPV6_DADDR) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            if (pa_add_member_match(info, offset, struct ipv6hdr,
                                    nexthdr, AVM_PA_IPV6_PROTO) < 0)
               return AVM_PA_RX_ERROR_MATCH;
            p += sizeof(struct ipv6hdr);
            if (ipv6h->nexthdr == IPPROTO_IPV6) {
               if (info->pkttype != AVM_PA_PKTTYPE_NONE) 
                  return AVM_PA_RX_ERROR_HDR;
               info->pkttype |= AVM_PA_PKTTYPE_IPV6ENCAP;
               info->encap_offset = offset;
               state = AVM_PA_IPV6;
               continue;
            } else if (ipv6h->nexthdr == IPPROTO_IPENCAP) {
               if (info->pkttype != AVM_PA_PKTTYPE_NONE) 
                  return AVM_PA_RX_ERROR_HDR;
               info->pkttype |= AVM_PA_PKTTYPE_IPV6ENCAP;
               info->encap_offset = offset;
               state = AVM_PA_IPV4;
               continue;
            } else if (ipv6h->nexthdr == IPPROTO_FRAGMENT) {
               struct ipv6fraghdr *fragh = (struct ipv6fraghdr *)p;
               info->pkttype |= AVM_PA_PKTTYPE_IPV6;
               info->ip_offset = offset;
               if (fragh->frag_off & constant_htons(IP6_OFFSET)) 
                  return AVM_PA_RX_FRAGMENT;
               if ((fragh->frag_off & constant_htons(IP6_MF)) && !ffaspkt)
                  return AVM_PA_RX_FRAGMENT;
               p += sizeof(struct ipv6fraghdr);
               state = AVM_PA_IPPROTO;
               ipproto = fragh->nexthdr;
            } else {
               info->pkttype |= AVM_PA_PKTTYPE_IPV6;
               info->ip_offset = offset;
               state = AVM_PA_IPPROTO;
               ipproto = ipv6h->nexthdr;
            }
            continue;

         case AVM_PA_IPPROTO:
            switch (ipproto) {
               case IPPROTO_TCP:
                  {
                     struct tcphdr *tcph = (struct tcphdr *)p;
                     if (tcph->fin || tcph->rst)
                        info->fin = 1;
                     else if (tcph->syn && !tcph->ack)
                        info->syn = 1;
                  }
                  /* no break */
               case IPPROTO_UDP:
                  info->pkttype |= ipproto;
                  if (p + 2*sizeof(u16) > end)
                     return AVM_PA_RX_ERROR_LEN;
                  if (pa_add_match(info, offset, 2*sizeof(u16),
                                   AVM_PA_IPPROTO_PORTS) < 0)
                     return AVM_PA_RX_ERROR_MATCH;
                  p += 2*sizeof(u16);
                  info->hdrlen = p-data;
                  return AVM_PA_RX_OK;
               case IPPROTO_ICMP:
                  {
                     struct icmphdr *icmph = (struct icmphdr *)p;
                     info->pkttype |= ipproto;
                     if (p + sizeof(struct icmphdr) > end)
                        return AVM_PA_RX_ERROR_LEN;
                     if (   icmph->type == ICMP_ECHO
                         || icmph->type == ICMP_ECHOREPLY) {
                        if (pa_add_member_match(info, offset, struct icmphdr,
                                    type, AVM_PA_IPPROTO_ICMPTYPE) < 0)
                            return AVM_PA_RX_ERROR_MATCH;
                        p += sizeof(struct icmphdr);
                        info->hdrlen = p-data;
                        return AVM_PA_RX_OK;
                     }
                  }
                  break;
               case IPPROTO_ICMPV6:
                  {
                     struct icmp6hdr *icmpv6h = (struct icmp6hdr *)p;
                     info->pkttype |= ipproto;
                     if (p + sizeof(struct icmp6hdr) > end)
                        return AVM_PA_RX_ERROR_LEN;
                     if (   icmpv6h->icmp6_identifier == ICMPV6_ECHO_REQUEST
                         || icmpv6h->icmp6_identifier == ICMPV6_ECHO_REPLY) {
                        if (pa_add_member_match(info, offset, struct icmp6hdr,
                                    icmp6_type, AVM_PA_IPPROTO_ICMPTYPE) < 0)
                            return AVM_PA_RX_ERROR_MATCH;
                        p += sizeof(struct icmp6hdr);
                        info->hdrlen = p-data;
                        return AVM_PA_RX_OK;
                     }
                 }
                 break;
            }
            return AVM_PA_RX_BYPASS;

         default:
            return AVM_PA_RX_ERROR_STATE;
      }
   }
   return AVM_PA_RX_ERROR_LEN;
}

static int pa_set_pkt_match(enum avm_pa_framing framing,
                            u8 *data, unsigned dlen,
                            struct avm_pa_pkt_match *match,
                            int ffaspkt)
{
   unsigned hdrlen;
   int rc;

   pa_reset_match(match);
   hdrlen = (dlen < AVM_PA_MAX_HEADER) ? dlen : AVM_PA_MAX_HEADER;
   rc = set_pkt_match(framing, data, data+hdrlen, match, ffaspkt);
   if (rc == AVM_PA_RX_OK) {
      memcpy(match->hdrcopy, data, match->hdrlen);
      return AVM_PA_RX_OK;
   }
   return rc;
}

static void pa_show_pkt_match(struct avm_pa_pkt_match *match,
                              pa_fprintf fprintffunc, void *arg)

{
   char buf[64];
   char *prompt;
   unsigned n;

   prompt = "PktType";
   pkttype2str(match->pkttype, buf, sizeof(buf));
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   if (match->nmatch) {
      prompt = "FragOk";
      snprintf(buf, sizeof(buf), "%u", match->fragok);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      prompt = "Syn";
      snprintf(buf, sizeof(buf), "%u", match->syn);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      prompt = "Fin";
      snprintf(buf, sizeof(buf), "%u", match->fin);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }

   for (n=0; n < match->nmatch; n++) {
      u8 *data = match->hdrcopy+match->match[n].offset;
      prompt = 0;
      switch (match->matchtype[n]) {
         case AVM_PA_ETH_SADDR:
            prompt = "Eth Src";
            mac2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_ETH_DADDR:
            prompt = "Eth Dst";
            mac2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_ETH_PROTO:
            prompt = "Eth Proto";
            snprintf(buf, sizeof(buf), "%04X", ntohs(((u16 *)data)[0]));
            break;
         case AVM_PA_VLAN_ID:
            prompt = "Vlan ID";
            snprintf(buf, sizeof(buf), "%d", VLAN_ID((struct vlanhdr *)data));
            break;
         case AVM_PA_PPPOE_SID:
            prompt = "PPPoE Sid";
            snprintf(buf, sizeof(buf), "%04X", ntohs(((u16 *)data)[0]));
            break;
         case AVM_PA_PPP_PROTO:
            prompt = "PPP Proto";
            snprintf(buf, sizeof(buf), "%04X", ntohs(((u16 *)data)[0]));
            break;
         case AVM_PA_IPV4_SADDR:
            prompt = "IPv4 Src";
            in_addr2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_IPV4_DADDR:
            prompt = "IPv4 Dst";
            in_addr2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_IPV4_TOS:
            prompt = "IPv4 Tos";
            snprintf(buf, sizeof(buf), "0x%02x", data[0]);
            break;
         case AVM_PA_IPV4_PROTO:
            prompt = "IPv4 Proto";
            snprintf(buf, sizeof(buf), "%d", data[0]);
            break;
         case AVM_PA_IPV4_FRAGINFO:
            break;
         case AVM_PA_IPV6_SADDR:
            prompt = "IPv6 Src";
            in6_addr2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_IPV6_DADDR:
            prompt = "IPv6 Dst";
            in6_addr2str(data, buf, sizeof(buf));
            break;
         case AVM_PA_IPV6_PROTO:
            prompt = "IPv6 Proto";
            snprintf(buf, sizeof(buf), "%d", data[0]);
            break;
         case AVM_PA_IPPROTO_PORTS:
            prompt = "Ports";
            snprintf(buf, sizeof(buf), "%d -> %d",
                     ntohs(((u16 *)data)[0]), ntohs(((u16 *)data)[1]));
            break;
         case AVM_PA_IPPROTO_ICMPTYPE:
            switch (data[0]) {
               case ICMP_ECHOREPLY: 
                  prompt = "ICMPv4";
                  strcpy(buf, "echo reply");
                  break;
               case ICMP_ECHO:
                  prompt = "ICMPv4";
                  strcpy(buf, "echo request");
                  break;
               case ICMPV6_ECHO_REQUEST:
                  prompt = "ICMPv6";
                  strcpy(buf, "echo request");
                  break;
               case ICMPV6_ECHO_REPLY:
                  prompt = "ICMPv6";
                  strcpy(buf, "echo reply");
                  break;
            }
            break;
      }
      if (prompt)
         (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
}

static void pa_show_pkt_info(struct avm_pa_pkt_info *info,
                             pa_fprintf fprintffunc, void *arg)
{
   char buf[64];
   char *prompt;

   prompt = "In Pid";
   snprintf(buf, sizeof(buf), "%d (%s)",
            info->ingress_pid_handle,
            PA_PID(info->ingress_pid_handle)->cfg.name);
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   if (info->ingress_vpid_handle) {
      prompt = "In VPid";
      snprintf(buf, sizeof(buf), "%d (%s)",
               info->ingress_vpid_handle,
               PA_VPID(info->ingress_vpid_handle)->cfg.name);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (info->egress_vpid_handle) {
      prompt = "Out VPid";
      snprintf(buf, sizeof(buf), "%d (%s)",
               info->egress_vpid_handle,
               PA_VPID(info->egress_vpid_handle)->cfg.name);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }

   if (info->routed) {
      (*fprintffunc)(arg, "%-10s: %s\n", "Routed", "yes");
   }

   pa_show_pkt_match(&info->match, fprintffunc, arg);
}

/* ------------------------------------------------------------------------ */
/* -------- mod rec ------------------------------------------------------- */
/* ------------------------------------------------------------------------ */

/*
 * From RFC 1624 Incremental Internet Checksum
 *
 * HC  - old checksum in header
 * HC' - new checksum in header
 * m   - old value of a 16-bit field
 * m'  - new value of a 16-bit field
 * HC' = ~(~HC + ~m + m') --    [Eqn. 3]
 * HC' = HC - ~m - m'     --    [Eqn. 4]
 *
 *
 * csum_unfold(): be16 -> u32
 * 
 * M   = ~m + m';
 *
 * we use Eqn.3, because we precalculate M.
 * csum_fold(): add the carries
 *
 * HC' = ~csum_fold((~csum_unfold(HC) + ~m + m'));
 *
 * HC' = ~csum_fold(csum_add(~csum_unfold(HC), M);
 *
 */

static inline u32 hcsum_add(u32 sum, u32 addend)
{
   sum += addend;
   if (sum < addend) sum++; /* skip -0 */
   return sum; // + (sum < addend);
}

static inline u32 hcsum_prepare(u16 sum)
{
   return (u16)(~sum);
}

static inline u32 hcsum_u32(u32 sum, u32 from, u32 to)
{
   sum = hcsum_add(sum, ~from);
   sum = hcsum_add(sum, to);
   return sum;
}

static inline u32 hcsum_u16(u32 sum, u16 from, u16 to)
{
   sum = hcsum_u32(sum, from, to);
   return sum;
}

static inline u16 hcsum_fold(u32 sum)
{
   while (sum >> 16)
      sum = (sum & 0xffff) + (sum >> 16);
   return sum;
}

static inline u16 hcsum_finish(u32 sum)
{
   return ~hcsum_fold(sum);
}

static void pa_set_v4_mod_rec(struct avm_pa_v4_mod_rec *mod,
                              int update_ttl, u8 *in, u8 *out)
{
   struct iphdr *iiph = (struct iphdr *)in;
   struct iphdr *oiph = (struct iphdr *)out;
   u32 l3_check = 0;
   u32 l4_check;
   int isicmp = 0;

   mod->flags = 0;

   mod->saddr = oiph->saddr;
   if (iiph->saddr != oiph->saddr) {
      mod->flags |= AVM_PA_V4_MOD_SADDR|AVM_PA_V4_MOD_IPHDR_CSUM;
      l3_check = hcsum_u32(l3_check, iiph->saddr, oiph->saddr);
   }

   mod->daddr = oiph->daddr;
   if (iiph->daddr != oiph->daddr) {
      mod->flags |= AVM_PA_V4_MOD_DADDR|AVM_PA_V4_MOD_IPHDR_CSUM;
      l3_check = hcsum_u32(l3_check, iiph->daddr, oiph->daddr);
   }

   l4_check = l3_check;

   mod->tos = oiph->tos;
   if (iiph->tos != oiph->tos) {
      mod->flags |= AVM_PA_V4_MOD_TOS|AVM_PA_V4_MOD_IPHDR_CSUM;
      l3_check = hcsum_u16(l3_check, htons(iiph->tos), htons(oiph->tos));
   }

   if (update_ttl) {
      mod->flags |= AVM_PA_V4_MOD_UPDATE_TTL|AVM_PA_V4_MOD_IPHDR_CSUM;
      l3_check = hcsum_u16(l3_check, constant_htons(0x0100), 0x0000);
   }

   mod->l3crc_update = hcsum_fold(l3_check);

   switch (iiph->protocol) {
      case IPPROTO_TCP:
         mod->l4crc_offset = offsetof(struct tcphdr, check);
         break;
      case IPPROTO_UDP:
         mod->l4crc_offset = offsetof(struct udphdr, check);
         break;
      case IPPROTO_ICMP:
#ifdef _LINUX_ICMP_H
         mod->l4crc_offset = offsetof(struct icmphdr, checksum);
#else
         mod->l4crc_offset = offsetof(struct icmphdr, check);
#endif
         isicmp = 1;
         break;
      default:
         mod->l4crc_offset = 0;
         break;
   }
   mod->l4crc_update = 0;
   if (mod->l4crc_offset) {
      u16 *iports = (u16 *)(in + (iiph->ihl<<2));
      u16 *oports = (u16 *)(out + (oiph->ihl<<2));
      if (isicmp) {
         l4_check = 0;
         mod->id = oports[2];
         if (iports[2] != oports[2]) {
            mod->flags |= AVM_PA_V4_MOD_ICMPID|AVM_PA_V4_MOD_PROTOHDR_CSUM;
            l4_check = hcsum_u16(l4_check, iports[2], oports[2]);
         }
      } else {
         if (mod->flags & AVM_PA_V4_MOD_ADDR)
            mod->flags |= AVM_PA_V4_MOD_PROTOHDR_CSUM;
         mod->sport = oports[0];
         if (iports[0] != oports[0]) {
            mod->flags |= AVM_PA_V4_MOD_SPORT|AVM_PA_V4_MOD_PROTOHDR_CSUM;
            l4_check = hcsum_u16(l4_check, iports[0], oports[0]);
         }
         mod->dport = oports[1];
         if (iports[1] != oports[1]) {
            mod->flags |= AVM_PA_V4_MOD_DPORT|AVM_PA_V4_MOD_PROTOHDR_CSUM;
            l4_check = hcsum_u16(l4_check, iports[1], oports[1]);
         }
      }
      mod->l4crc_update = hcsum_fold(l4_check);
   }
}

static void pa_do_v4_mod_rec(struct avm_pa_v4_mod_rec *mod, u8 *data)
{
   struct iphdr *iph = (struct iphdr *)data;
   u16 *ports = (u16 *)(data + (iph->ihl<<2));
   u32 sum;
   u16 csum;

   PA_STATS()->rx_mod++;

   if (mod->flags & AVM_PA_V4_MOD_SADDR)
      iph->saddr = mod->saddr;
   if (mod->flags & AVM_PA_V4_MOD_DADDR)
      iph->daddr = mod->daddr;
   if (mod->flags & AVM_PA_V4_MOD_TOS)
      iph->tos = mod->tos;
   if (mod->flags & AVM_PA_V4_MOD_UPDATE_TTL)
      iph->ttl--;
   if (mod->flags & AVM_PA_V4_MOD_IPHDR_CSUM) {
      sum = hcsum_prepare(iph->check);
      iph->check = hcsum_finish(hcsum_add(sum, mod->l3crc_update));
#ifdef TESTMODE_CRCCHECK
      if (pa_glob.crccheck) {
         if (!ip_checksum_ok(iph)) {
            csum = iph->check;
            set_ip_checksum(iph);
            pa_printk(KERN_ERR,"ip checksum failed, is %04x should be %04x (%04x + %04x) = %04x (%04x)\n",
                                csum, iph->check,
                                sum, mod->l3crc_update, (u16)(~csum), csum);
         }
      }
#endif
   }

   if (mod->flags & AVM_PA_V4_MOD_SPORT)
      ports[0] = mod->sport;
   if (mod->flags & AVM_PA_V4_MOD_DPORT)
      ports[1] = mod->dport;
   if (mod->flags & AVM_PA_V4_MOD_ICMPID)
      ports[2] = mod->id;
   if (mod->flags & AVM_PA_V4_MOD_PROTOHDR_CSUM) {
      csum = ports[mod->l4crc_offset>>1];
      if (csum || iph->protocol != IPPROTO_UDP) {
         sum = hcsum_prepare(csum);
         ports[mod->l4crc_offset>>1] = hcsum_finish(hcsum_add(sum, mod->l4crc_update));
#ifdef TESTMODE_CRCCHECK
         if (pa_glob.crccheck) {
            switch (iph->protocol) {
               case IPPROTO_UDP:
                  if (!udp_checksum_ok(iph)) {
                     csum = ports[mod->l4crc_offset>>1];
                     set_udp_checksum(iph);
                     pa_printk(KERN_ERR,"udp checksum failed, is %04x should be %04x (%04x + %04x) = %04x (%04x)\n",
                                csum, ports[mod->l4crc_offset>>1],
                                sum, mod->l4crc_update, (u16)~csum, csum);
                  }
                  break;
               case IPPROTO_TCP:
                  if (!tcp_checksum_ok(iph)) {
                     csum = ports[mod->l4crc_offset>>1];
                     set_tcp_checksum(iph);
                     pa_printk(KERN_ERR,"tcp checksum failed, is %04x should be %04x (%04x + %04x) = %04x (%04x)\n",
                                csum, ports[mod->l4crc_offset>>1],
                                sum, mod->l4crc_update, (u16)~csum, csum);
                  }
                  break;
               case IPPROTO_ICMP:
                  if (!icmp_checksum_ok(iph)) {
                     csum = ports[mod->l4crc_offset>>1];
                     set_icmp_checksum(iph);
                     pa_printk(KERN_ERR,"icmp checksum failed, is %04x should be %04x (%04x + %04x) = %04x (%04x)\n",
                                csum, ports[mod->l4crc_offset>>1],
                                sum, mod->l4crc_update, (u16)~csum, csum);
                  }
                  break;
            }
         }
#endif
      }
   }
}

static void pa_show_v4_mod_rec(struct avm_pa_v4_mod_rec *mod,
                               pa_fprintf fprintffunc, void *arg)

{
   char buf[64];
   char *prompt;

   if (mod->flags & AVM_PA_V4_MOD_SADDR) {
      prompt = "*IPv4 Src";
      in_addr2str(&mod->saddr, buf, sizeof(buf));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_DADDR) {
      prompt = "*IPv4 Dst";
      in_addr2str(&mod->daddr, buf, sizeof(buf));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_TOS) {
      prompt = "*IPv4 Tos";
      snprintf(buf, sizeof(buf), "0x%02x", mod->tos);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_UPDATE_TTL) {
      prompt = "*IPv4 TTL";
      snprintf(buf, sizeof(buf), "decrease");
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_IPHDR_CSUM) {
      prompt = "*L3 Sum";
      snprintf(buf, sizeof(buf), "0x%02x", mod->l3crc_update);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags &  AVM_PA_V4_MOD_SPORT) {
      prompt = "*Src Port";
      snprintf(buf, sizeof(buf), "%d", ntohs(mod->sport));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags &  AVM_PA_V4_MOD_DPORT) {
      prompt = "*Dst Port";
      snprintf(buf, sizeof(buf), "%d", ntohs(mod->dport));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_ICMPID) {
      prompt = "*ICMP Id";
      snprintf(buf, sizeof(buf), "%d", ntohs(mod->id));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->flags & AVM_PA_V4_MOD_PROTOHDR_CSUM) {
      prompt = "*L4 Sum";
      snprintf(buf, sizeof(buf), "0x%02x", mod->l4crc_update);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
}

/* ------------------------------------------------------------------------ */

static void pa_show_mod_rec(struct avm_pa_mod_rec *mod,
                            pa_fprintf fprintffunc, void *arg)

{
   char buf[256];
   char *prompt;

   prompt = "Hdrlen";
   snprintf(buf, sizeof(buf), "%u", (unsigned)mod->hdrlen);
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   if (mod->ipversion) {
      prompt = "IP version";
      snprintf(buf, sizeof(buf), "%u", (unsigned)mod->ipversion);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }

   if (mod->pull_l2_len) {
      prompt = "L2 pull";
      snprintf(buf, sizeof(buf), "%d", mod->pull_l2_len);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->pull_encap_len) {
      prompt = "Encap pull";
      snprintf(buf, sizeof(buf), "%d", mod->pull_encap_len);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   if (mod->push_ipversion) {
      prompt = "Push IPv";
      snprintf(buf, sizeof(buf), "%u", (unsigned)mod->push_ipversion);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }

   prompt = "SKB proto";
   snprintf(buf, sizeof(buf), "%04x", (unsigned)ntohs(mod->protocol));
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   
   pa_show_v4_mod_rec(&mod->v4_mod, fprintffunc, arg);

   if (mod->v6_decrease_hop_limit) {
      prompt = "IPv6 ttl";
      snprintf(buf, sizeof(buf), "decrease");
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
}

static int pa_egress_precheck(avm_pid_handle pid_handle,
                              u8 *data, unsigned dlen,
                              struct avm_pa_pkt_match *ingress,
                              struct avm_pa_pkt_match *egress)
{
   if (pa_set_pkt_match(PA_PID(pid_handle)->cfg.framing,
                        data, dlen, egress, 1) != AVM_PA_RX_OK)
      return -1;
   if (AVM_PA_PKTTYPE_BASE_EQ(egress->pkttype, ingress->pkttype))
      return 0;
   return -1;
}

static void pa_calc_modify(struct avm_pa_session *session,
                           struct avm_pa_pkt_match *ingress,
                           struct avm_pa_pkt_match *egress)
{
   /*
    * Precondition: AVM_PA_PKTTYPE_BASE_EQ(egress->pkttype, ingress->pkttype)
    */
   struct avm_pa_mod_rec *mod = &session->mod;

   mod->hdrlen = egress->hdrlen;
   memcpy(mod->hdrcopy, egress->hdrcopy, mod->hdrlen);
   mod->protocol = 0;
   if (AVM_PA_PKTTYPE_EQ(ingress->pkttype, egress->pkttype)) {
      mod->pull_encap_len = 0;
      if (ingress->encap_offset == AVM_PA_OFFSET_NOT_SET) {
         /* no tunnel, egress->encap_offset also not set */
         mod->pull_l2_len = ingress->ip_offset;
         mod->pull_encap_len = 0;
         mod->ipversion = AVM_PA_PKTTYPE_IP_VERSION(egress->pkttype);
         mod->push_encap_len = 0;
         mod->push_ipversion = 0;
         mod->push_l2_len = egress->ip_offset;
      } else {
         /* untouched tunnel, egress->encap_offset also set */
         mod->pull_l2_len = ingress->encap_offset;
         mod->pull_encap_len = 0;
         mod->ipversion = AVM_PA_PKTTYPE_IPENCAP_VERSION(egress->pkttype);
         mod->push_encap_len = 0;
         mod->push_ipversion = 0;
         mod->push_l2_len = egress->encap_offset;
      }
   } else { /* AVM_PA_PKTTYPE_BASE_EQ because of precheck */
      if (ingress->encap_offset == AVM_PA_OFFSET_NOT_SET) {
         /* no tunnel header on input */
         mod->pull_l2_len = ingress->ip_offset;
         mod->pull_encap_len = 0;
         mod->ipversion = AVM_PA_PKTTYPE_IP_VERSION(ingress->pkttype);
      } else {
         /* tunnel header on input */
         mod->pull_l2_len = ingress->encap_offset;
         mod->pull_encap_len = ingress->ip_offset - ingress->encap_offset;
         mod->ipversion = AVM_PA_PKTTYPE_IP_VERSION(ingress->pkttype);
      }
      if (egress->encap_offset == AVM_PA_OFFSET_NOT_SET) {
         mod->push_encap_len = 0;
         mod->push_ipversion = 0;
         mod->push_l2_len = egress->ip_offset;
      } else {
         mod->push_encap_len = egress->ip_offset - egress->encap_offset;
         mod->push_ipversion = AVM_PA_PKTTYPE_IPENCAP_VERSION(egress->pkttype);
         mod->push_l2_len = egress->encap_offset;
      }
   }
   if (mod->push_ipversion) {
      if (mod->push_ipversion == 4)
         mod->protocol = constant_htons(ETH_P_IP);
      else if (mod->push_ipversion == 6)
         mod->protocol = constant_htons(ETH_P_IPV6);
   } else {
      if (mod->ipversion == 4)
         mod->protocol = constant_htons(ETH_P_IP);
      else if (mod->ipversion == 6)
         mod->protocol = constant_htons(ETH_P_IPV6);
   }
#ifdef TESTMODE
   if (avm_pa_modtest && mod->ipversion == 4) {
      struct iphdr *iph = (struct iphdr *)&mod->hdrcopy[egress->ip_offset];
      static u8 count = 0;
      int changed = 0;
      u8 *ip;
      ip = (u8 *)&iph->saddr;
      if (count == 0) count = 1;
      if (ip[0] == 192 && ip[1] == 168) {
         ip[0] = 87;
         ip[1] = 234;
         ip[2] = 237;
         ip[3] = count++;
         iph->tos = ~count;
         changed++;
      }
      ip = (u8 *)&iph->daddr;
      if (ip[0] == 192 && ip[1] == 168) {
         ip[0] = 87;
         ip[1] = 234;
         ip[2] = 237;
         ip[3] = count++;
         iph->tos = ~count;
         changed++;
      }
      session->routed = 1;
      if (changed && iph->protocol == IPPROTO_ICMP) {
         u16 *ports = (u16 *)(((u8 *)iph) + (iph->ihl<<2));
         ports[2] = ports[2]+count;
      }
   }
#endif
   if (mod->ipversion == 4) {
      int ingress_offset = mod->pull_l2_len + mod->pull_encap_len;
      int egress_offset = mod->push_l2_len + mod->push_encap_len;
      pa_set_v4_mod_rec(&mod->v4_mod, session->routed,
                        &ingress->hdrcopy[ingress_offset],
                        &mod->hdrcopy[egress_offset]);
   } else if (mod->ipversion == 6) {
      if (session->routed)
         mod->v6_decrease_hop_limit = 1;
   }
}

static inline void _pa_transmit(struct avm_pa_egress *egress, PKT *pkt)
{
   struct avm_pa_pid *pid = PA_PID(egress->pid_handle);
   struct avm_pa_vpid *vpid = PA_VPID(egress->vpid_handle);

   if (egress->push_l2_len) {
      memcpy(PKT_PUSH(pkt, egress->push_l2_len),
             &egress->match.hdrcopy[0], egress->push_l2_len);
      if (egress->pppoe_offset != AVM_PA_OFFSET_NOT_SET) {
         unsigned char *data = PKT_DATA(pkt) + egress->pppoe_offset;
         struct pppoehdr *pppoehdr = (struct pppoehdr *)data;
         pppoehdr->length = htons(PKT_LEN(pkt) - egress->pppoe_hdrlen);
      }
   }
   pkt->priority = egress->priority;
   pkt->tc_index = egress->tc_index;
   pkt->uniq_id &= 0xffffff;
   pkt->uniq_id |= ((unsigned long)egress->cpmac_prio) << 24;

#ifdef __KERNEL__
   pkt->pkt_type = PACKET_OUTGOING;
   pkt->ip_summed = CHECKSUM_NONE;
   skb_reset_mac_header(pkt);
   skb_set_network_header(pkt, egress->push_l2_len);
#endif
   ((u32 *)(&vpid->stats.tx_unicast_pkt))[egress->match.casttype]++;
   vpid->stats.tx_bytes += PKT_LEN(pkt);
   AVM_PKT_INFO(pkt)->is_accelerated = 1;
   egress->tx_pkts++;
   pid->tx_pkts++;
   if (pa_glob.dbgtrace)
      pa_printk(KERN_DEBUG, "avm_pa: %lu - _pa_transmit(%s)\n",
                            pkt->uniq_id & 0xffffff, pid->cfg.name);
   (*pid->cfg.tx_func)(pid->cfg.tx_arg, pkt);
   return;
}

static inline u16 calc_frag_size(u16 mtu, u16 len)
{
   u16 frag_num = len/mtu;
   u16 frag_size;
   if (len % mtu) frag_num ++; 
   frag_size = len / frag_num;
   if (frag_size & 7) { /* mod 8 */
      if (frag_num > 1 && 
         (((frag_num - 1)*(frag_size & 7) + frag_size ) > mtu)) {
         frag_num++;
         frag_size = len / frag_num;
      }
   }
   frag_size = frag_size & ~7; /* multiple of 8 */
   return frag_size;
}

static void zero_fragment_options(struct iphdr *iph)
{
   unsigned char *p = (unsigned char *)(iph+1);
   unsigned char *e = p + (iph->ihl << 2);
   unsigned char olen;
   while (p < e) {
      if (*p == IPOPT_EOL) {
         return;
      } else if (*p == IPOPT_NOP) {
         p++;
      } else {
         olen = *p;
         if (olen < 2 || p+olen > e)
            return;
         if (!IPOPT_COPIED(*p))
            memset(p, IPOPT_NOP, olen);
         p += olen;
      }
   }
}

static void pa_fragment_ipv4(struct avm_pa_egress *egress, u16 omtu, PKT *pkt)
{
   u16 iphlen, len, left, mtu, offset, mf, frag_size = 0;
   unsigned char *data;
   struct iphdr *iph;

   iph = (struct iphdr *)PKT_DATA(pkt);
   iphlen = (u16)(iph->ihl << 2);

   mtu = (u16)((omtu - iphlen) & ~7); /* set mtu to multiple of 8 */
   left = (u16)(PKT_LEN(pkt) - iphlen);
   data = PKT_DATA(pkt) + iphlen;

   offset = (u16)((ntohs(iph->frag_off) & IP_OFFSET) << 3);
   mf = (u16)(iph->frag_off & constant_htons(IP_MF));

   frag_size = calc_frag_size(mtu, left);

   while (left > 0) {
      struct iphdr *niph;
      PKT *npkt;
      if (left > mtu) len = frag_size; /* prevent to small fragments */
      else len = left;
      if ((npkt = PKT_ALLOC(iphlen+len)) == 0) {
         PKT_FREE(pkt);
         PA_STATS()->fw_frag_fail++;
         return;
      }
      npkt->protocol = pkt->protocol;
      memcpy(PKT_DATA(npkt), PKT_DATA(pkt), iphlen);
      memcpy(PKT_DATA(npkt) + iphlen, data, len);
      niph = (struct iphdr *)PKT_DATA(npkt);
      niph->frag_off = htons((u16)(offset >> 3));
      left -= len;
      if (offset == 0) zero_fragment_options(iph);
      if (left > 0 || mf)
         niph->frag_off |= constant_htons(IP_MF);
      data += len;
      offset += len;
      niph->tot_len = htons((u16)(iphlen+len));
      set_ip_checksum(niph);
      PA_STATS()->fw_frags++;
      _pa_transmit(egress, npkt);
   }
   PKT_FREE(pkt);
}

static void pa_fragment_ipv6(struct avm_pa_egress *egress, u16 omtu, PKT *pkt)
{
   struct ipv6hdr *ipv6h;
   u16 phlen, hlen, nhlen, len, left, mtu, offset, frag_size = 0;
   unsigned char *data;
   u32 id;
   
   ipv6h = (struct ipv6hdr *)pkt->data;
   phlen = sizeof(struct ipv6hdr) + sizeof(struct ipv6fraghdr);
   hlen = (u16)sizeof(struct ipv6hdr);
   nhlen = (u16)hlen + sizeof(struct ipv6fraghdr);

   /* set mtu to multiple of 8 */
   mtu = (u16)((omtu - phlen) & ~7);
   left = (u16)(pkt->len - hlen);
   data = pkt->data + hlen;

   frag_size = calc_frag_size(mtu, left);

   offset = 0;
   id = rand();

   while (left > 0) {
      struct ipv6fraghdr *fragh;
      struct ipv6hdr *nipv6h;
      PKT *npkt;

      if (left > mtu) len = frag_size; /* prevent to small fragments */
      else len = left;
      if ((npkt = PKT_ALLOC(nhlen+len)) == 0) {
         PKT_FREE(pkt);
         PA_STATS()->fw_frag_fail++;
         return;
      }
      npkt->protocol = pkt->protocol;
      memcpy(PKT_DATA(npkt), PKT_DATA(pkt), hlen);
      memcpy(PKT_DATA(npkt) + nhlen, data, len);
      nipv6h = (struct ipv6hdr *)PKT_DATA(npkt);
      fragh = (struct ipv6fraghdr *)(nipv6h + 1);
      memcpy(nipv6h, ipv6h, sizeof(struct ipv6hdr));
      fragh->nexthdr = nipv6h->nexthdr;
      nipv6h->nexthdr = IPPROTO_FRAGMENT;
      fragh->reserved = 0;
      fragh->frag_off = htons((u16)offset);
      fragh->identification = id;
      left -= len;
      if (left > 0)
         fragh->frag_off |= constant_htons(IP6_MF);
      data += len;
      offset += len;
      nipv6h->payload_len = htons((u16)(sizeof(struct ipv6fraghdr)+len));
      PA_STATS()->fw_frags++;
      _pa_transmit(egress, npkt);
   }
   PKT_FREE(pkt);
}

static void pa_transmit(struct avm_pa_egress *egress, PKT *pkt)
{
   struct avm_pa_pid *pid = PA_PID(egress->pid_handle);
   struct avm_pa_vpid *vpid;
   u16 mtu;

   if (pid->pid_handle != egress->pid_handle) {
      PKT_FREE(pkt);
      PA_STATS()->fw_drop++;
      return;
   }
   mtu = pid->cfg.default_mtu;
   vpid = PA_VPID(egress->vpid_handle);
   if (pkt->protocol == constant_htons(ETH_P_IP)) {
      if (vpid->cfg.v4_mtu < mtu)
         mtu = vpid->cfg.v4_mtu;
      if (PKT_LEN(pkt) > mtu) {
         pa_fragment_ipv4(egress, mtu, pkt);
         return;
      }
   } else if (pkt->protocol == constant_htons(ETH_P_IPV6)) {
      if (vpid->cfg.v6_mtu < mtu)
         mtu = vpid->cfg.v6_mtu;
      if (PKT_LEN(pkt) > mtu) {
         pa_fragment_ipv6(egress, mtu, pkt);
         return;
      }
   }
   PA_STATS()->fw_pkts++;
   _pa_transmit(egress, pkt);
}

static void
pa_do_modify_and_send(struct avm_pa_session *session, PKT *pkt)
{
   struct avm_pa_mod_rec *mod = &session->mod;
   struct avm_pa_egress *egress;
   struct avm_pa_vpid *vpid;
   int negress;
   PKT *npkt;
   
   vpid = PA_VPID(session->ingress_vpid_handle);
   ((u32 *)(&vpid->stats.rx_unicast_pkt))[session->ingress.casttype]++;
   vpid->stats.rx_bytes += PKT_LEN(pkt);

   if (mod->pull_l2_len)
      PKT_PULL(pkt, mod->pull_l2_len);
   if (mod->pull_encap_len)
      PKT_PULL(pkt, mod->pull_encap_len);
   if (mod->v4_mod.flags)
      pa_do_v4_mod_rec(&mod->v4_mod, PKT_DATA(pkt));
   if (mod->v6_decrease_hop_limit) {
      struct ipv6hdr *ipv6h = (struct ipv6hdr *)PKT_DATA(pkt);
      ipv6h->hop_limit--;
   }
   if (mod->push_encap_len) {
      unsigned len = PKT_LEN(pkt);
      memcpy(PKT_PUSH(pkt, mod->push_encap_len),
             &mod->hdrcopy[mod->push_l2_len], mod->push_encap_len);
      if (mod->push_ipversion == 4) {
         struct iphdr *iph = (struct iphdr *)PKT_DATA(pkt);
         iph->id = rand() & 0xffff;
         iph->tot_len = htons((iph->ihl<<2)+len);
         set_ip_checksum(iph);
      } else {
         struct ipv6hdr *ipv6h = (struct ipv6hdr *)PKT_DATA(pkt);
         ipv6h->payload_len = htons(len);
      }
   }
   pkt->protocol = mod->protocol;
   negress = session->negress;
   egress = &session->egress[0];
   for ( ; --negress; egress++) {
      if ((npkt = PKT_COPY(pkt)) != 0)
         pa_transmit(egress, npkt);
      else
         PA_STATS()->fw_fail++;
   }
   pa_transmit(egress, pkt);
   if (session->timeout == 0)
      pa_session_gc(0);
}

static int pa_egress_size_check(struct avm_pa_session *session, PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);

   if (info->match.fragok)
      return 0;
   if (session->mod.push_encap_len == 0) { /* no tunnel on output */
      struct avm_pa_mod_rec *mod = &session->mod;
      unsigned len = pkt->len - mod->pull_l2_len - mod->pull_encap_len;
      int negress;

      for (negress = 0; negress < session->negress; negress++) {
         struct avm_pa_egress *egress = &session->egress[negress];
         struct avm_pa_pid *pid = PA_PID(egress->pid_handle);
         struct avm_pa_vpid *vpid = PA_VPID(egress->vpid_handle);
         u16 mtu = pid->cfg.default_mtu;
         if (pkt->protocol == constant_htons(ETH_P_IP)) {
            if (vpid->cfg.v4_mtu < mtu)
               mtu = vpid->cfg.v4_mtu;
            if (len > mtu)
               return -1;
         } else if (pkt->protocol == constant_htons(ETH_P_IPV6)) {
            if (vpid->cfg.v6_mtu < mtu)
               mtu = vpid->cfg.v6_mtu;
            if (len > mtu)
               return -1;
         }
      }
   }
   return 0;
}


/* ------------------------------------------------------------------------ */
/* -------- session management -------------------------------------------- */
/* ------------------------------------------------------------------------ */

#define AVL_MAX_TREE_DEPTH 32

#define LE  0
#define MI  1
#define RI  2

#define LEFT(p)  ((p)->avl_next[0])
#define RIGHT(p) ((p)->avl_next[1])
#define BAL(p)	 ((p)->avl_bal)

static inline int pa_match_cmp(struct avm_pa_pkt_match *a1,
                               struct avm_pa_pkt_match *a2)
{
   int rc;
   int i;

   if (a1->nmatch == a2->nmatch) {
      rc = memcmp(&a1->match, &a2->match,
                  a1->nmatch*sizeof(struct avm_pa_match_info));
      if (rc == 0) {
         u8 *h1 = a1->hdrcopy;
         u8 *h2 = a2->hdrcopy;
         for (i = a1->nmatch-1; i >= 0; i--) {
            struct avm_pa_match_info *p = &a1->match[i];
            if ((rc = memcmp(h1+p->offset, h2+p->offset, p->len)) != 0)
               return rc;
         }
      }
      return rc;
   }
   return a1->nmatch < a2->nmatch ? -1 : 1;
}

static inline int
pa_session_cmp(struct avm_pa_session *a1, struct avm_pa_session *a2)
{
   return pa_match_cmp(&a1->ingress, &a2->ingress);
}

static int pa_session_avl_balance (struct avm_pa_session **pp, int d0, int del)
{
   struct avm_pa_session *q, *r;
   int d1;
   int le, ri;

   if (d0)
      d1 = 0, le = LE, ri = RI;
   else
      d1 = 1, le = RI, ri = LE;

   q = (*pp)->avl_next[d0];
   if (BAL (q) == ri) {
      (*pp)->avl_next[d0] = q->avl_next[d1];
      q->avl_next[d1] = *pp;
      BAL (*pp) = MI;
      BAL (q) = MI;
      *pp = q;
      return del;
   }
   if (BAL (q) == MI) {
      if (!del)
         goto bad;
      (*pp)->avl_next[d0] = q->avl_next[d1];
      q->avl_next[d1] = *pp;
      BAL (q) = le;
      *pp = q;
      return 0;
   }
   if (BAL (q) == le) {
      r = q->avl_next[d1];
      q->avl_next[d1] = r->avl_next[d0];
      r->avl_next[d0] = q;
      (*pp)->avl_next[d0] = r->avl_next[d1];
      r->avl_next[d1] = *pp;

      if (BAL (r) == ri) {
         BAL (*pp) = le;
         BAL (q) = MI;
      } else if (BAL (r) == le) {
         BAL (*pp) = MI;
         BAL (q) = ri;
      } else if (BAL (r) == MI) {
         BAL (*pp) = MI;
         BAL (q) = MI;
      } else {
         goto bad;
      }
      BAL (r) = MI;
      *pp = r;
      return del;
   }
bad:
   panic("pa_session_avl_balance: illegal balance");
   return -1;
}

/* 
 * returns:
 *   1  already in tree
 *   0  element inserted
 *  -1  BALANCE-BUG, tree not usable
 */

static int pa_session_avl_insert(struct avm_pa_session **tree,
                                 struct avm_pa_session *data)
{
   char dstack[AVL_MAX_TREE_DEPTH];
   struct avm_pa_session **stack[AVL_MAX_TREE_DEPTH];
   long i;
   int top = 0;

   if (data->is_on_avl)
      return 1;

   /* Eintragsstelle suchen und Stack aufbauen */

   while (*tree) {
      if ((i = pa_session_cmp(data, *tree)) == 0)
         return 1;
      stack[top] = tree;
      if (i < 0) {
         tree = &LEFT (*tree);
         dstack[top++] = 1;
      } else {
         tree = &RIGHT (*tree);
         dstack[top++] = 0;
      }
   }

   /* Eintragen */

   *tree = data;
   RIGHT (data) = 0;
   LEFT (data) = 0;
   BAL (data) = MI;

   data->is_on_avl = 1;

   /* Balancieren */

   while (--top >= 0) {
      tree = stack[top];
      if (dstack[top]) {
         switch (BAL (*tree)) {
            case RI:
               BAL (*tree) = MI;
               return 0;
            case MI:
               BAL (*tree) = LE;
               continue;
            case LE:
               return pa_session_avl_balance (tree, 0, 0);
         }
      } else {
         switch (BAL (*tree)) {
            case LE:
               BAL (*tree) = MI;
               return 0;
            case MI:
               BAL (*tree) = RI;
               continue;
            case RI:
               return pa_session_avl_balance (tree, 1, 0);
         }
      }
      panic("pa_session_avl_insert: illegal balance");
      return -1;
   }
   return 0;
}

/* 
 * returns:
 *   1  not in tree
 *   0  element deleted
 *  -1  BALANCE-BUG, tree not usable
 */

static int pa_session_avl_delete(struct avm_pa_session **tree,
                                 struct avm_pa_session *data)
{
   char dstack[AVL_MAX_TREE_DEPTH];
   struct avm_pa_session **stack[AVL_MAX_TREE_DEPTH];
   struct avm_pa_session *q, *r;
   int top = 0;
   int i;
   int del;

   if (data->is_on_avl == 0)
      return 1;

   while ((q = *tree) != 0) {
      if ((i = pa_session_cmp (data, q)) == 0) { /* gefunden */
         if (RIGHT (q) == 0) {
            *tree = LEFT (q);
         } else if (LEFT (q) == 0) {
            *tree = RIGHT (q);
         } else {
            del = top;
            stack[top] = tree;
            tree = &LEFT (q);
            dstack[top++] = 1;
            if (RIGHT (*tree)) {
               while (RIGHT (*tree)) {
                  stack[top] = tree;
                  tree = &RIGHT (*tree);
                  dstack[top++] = 0;
               }
               stack[del + 1] = &LEFT (*tree);
            }
            r = *tree;
            *tree = LEFT (*tree);
            LEFT (r) = LEFT (q);
            RIGHT (r) = RIGHT (q);
            BAL (r) = BAL (q);
            *stack[del] = r;
         }

         data->is_on_avl = 0;

         while (--top >= 0) {
            tree = stack[top];
            if (dstack[top]) {
               switch (BAL (*tree)) {
                  case LE:
                     BAL (*tree) = MI;
                     continue;
                  case MI:
                     BAL (*tree) = RI;
                     return 0;
                  case RI:
                     if ((i = pa_session_avl_balance (tree, 1, 1)) <= 0)
                        return i;
                     continue;
               }
            } else {
               switch (BAL (*tree)) {
                  case RI:
                     BAL (*tree) = MI;
                     continue;
                  case MI:
                     BAL (*tree) = LE;
                     return 0;
                  case LE:
                     if ((i = pa_session_avl_balance (tree, 0, 1)) <= 0)
                        return i;
                     continue;
               }
            }
            panic("pa_session_avl_delete: illegal balance");
            return -1;
         }

         return 0;

      }
      stack[top] = tree;
      if (i < 0) {
         tree = &LEFT (q);
         dstack[top++] = 1;
      } else {
         tree = &RIGHT (q);
         dstack[top++] = 0;
      }
   }

   panic("pa_session_avl_delete: not found");
   return 1;
}

static struct avm_pa_session *
pa_session_avl_search (struct avm_pa_session *tree,
                       struct avm_pa_pkt_match *ingress)
{
#ifdef AVM_PA_USE_IRQLOCK
   unsigned long flags;
   read_lock_irqsave(&avm_pa_lock, flags);
#else
   read_lock_bh(&avm_pa_lock);
#endif
   while (tree) {
      int i = pa_match_cmp(ingress, &tree->ingress);
      if (i < 0) {
         tree = LEFT (tree);
      } else if (i > 0) {
         tree = RIGHT (tree);
      } else {
         break;
      }
   }
#ifdef AVM_PA_USE_IRQLOCK
   read_unlock_irqrestore(&avm_pa_lock, flags);
#else
   read_unlock_bh(&avm_pa_lock);
#endif
   return tree;
}

static void pa_session_lru_delete(struct avm_pa_session_lru *lru,
                                  struct avm_pa_session *session)
{
   if (session->is_on_lru) {
      if (session->lru_prev) session->lru_prev->lru_next = session->lru_next;
      else lru->lru_head = session->lru_next;
      if (session->lru_next) session->lru_next->lru_prev = session->lru_prev;
      else lru->lru_tail = session->lru_prev;
      session->lru_next = session->lru_prev = 0;
      session->is_on_lru = 0;
   }
}

static void pa_session_lru_update(struct avm_pa_session_lru *lru,
                                  struct avm_pa_session *session)
{
   if (session->is_on_lru)
      pa_session_lru_delete(lru, session);
   if (lru->lru_tail) {
      session->lru_next = 0;
      session->lru_prev = lru->lru_tail;
      lru->lru_tail->lru_next = session;
      lru->lru_tail = session;
   } else {
      session->lru_next = session->lru_prev = 0;
      lru->lru_head = lru->lru_tail = session;
   }
   session->is_on_lru = 1;
}

static void pa_session_add(struct avm_pa_session *session)
{
   struct avm_pa_pid *pid = PA_PID(session->ingress_pid_handle);
#ifdef AVM_PA_USE_IRQLOCK
   unsigned long flags;
   write_lock_irqsave(&avm_pa_lock, flags);
#else
   write_lock_bh(&avm_pa_lock);
#endif
   pa_session_avl_insert(&pid->tree, session);
   pa_session_lru_update(PA_SESS_LRU(), session);
   session->endtime = jiffies + session->timeout;
#ifdef AVM_PA_USE_IRQLOCK
   write_unlock_irqrestore(&avm_pa_lock, flags);
#else
   write_unlock_bh(&avm_pa_lock);
#endif
}

static void pa_session_update(struct avm_pa_session *session)
{
#ifdef AVM_PA_USE_IRQLOCK
   unsigned long flags;
   write_lock_irqsave(&avm_pa_lock, flags);
#else
   write_lock_bh(&avm_pa_lock);
#endif
   pa_session_lru_update(PA_SESS_LRU(), session);
   session->endtime = jiffies + session->timeout;
#ifdef AVM_PA_USE_IRQLOCK
   write_unlock_irqrestore(&avm_pa_lock, flags);
#else
   write_unlock_bh(&avm_pa_lock);
#endif
}

static inline void pa_start_gc_timer(void)
{
#ifdef __KERNEL__
    mod_timer(&pa_glob.gc_timer, jiffies + AVM_PA_GC_TIMEOUT*HZ);
#endif
}

static struct avm_pa_session *pa_session_alloc(avm_pid_handle handle,
                                               struct avm_pa_pkt_match *match)
{
    int i;
    for (i=1; i < AVM_PA_MAX_SESSION; i++) {
       struct avm_pa_session *session = PA_SESSION(i);
       if (session->session_handle == 0) {
          memset(session, 0, sizeof(struct avm_pa_session));
          session->session_handle = i;
          session->ingress = *match;
          session->endtime = jiffies;
          switch (match->pkttype & AVM_PA_PKTTYPE_PROTO_MASK) {
             case IPPROTO_TCP:
                session->timeout = pa_glob.tcp_timeout_secs*HZ;
                break;
             case IPPROTO_UDP:
                session->timeout = pa_glob.udp_timeout_secs*HZ;
                break;
             case IPPROTO_ICMPV6:
             case IPPROTO_ICMP:
                session->timeout = pa_glob.echo_timeout_secs*HZ;
                break;
          }
          PA_STATS()->nsessions++;
          if (PA_STATS()->nsessions > PA_STATS()->maxsessions)
             PA_STATS()->maxsessions = PA_STATS()->nsessions;
          pa_start_gc_timer();
          return session;
       }
    }
    return 0;
}

static void pa_show_session(struct avm_pa_session *session,
                            pa_fprintf fprintffunc, void *arg)

{
   unsigned negress;
   char buf[64];
   char *prompt;

   prompt = "Session";
   snprintf(buf, sizeof(buf), "%d", session->session_handle);
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   prompt = "In Pid";
   snprintf(buf, sizeof(buf), "%d (%s)",
            session->ingress_pid_handle,
            PA_PID(session->ingress_pid_handle)->cfg.name);
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   if (session->ingress_vpid_handle) {
      prompt = "In VPid";
      snprintf(buf, sizeof(buf), "%d (%s)",
               session->ingress_vpid_handle,
               PA_VPID(session->ingress_vpid_handle)->cfg.name);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
   pa_show_pkt_match(&session->ingress, fprintffunc, arg);

   pa_show_mod_rec(&session->mod, fprintffunc, arg);

   prompt = "Timeout";
   snprintf(buf, sizeof(buf), "%hu", session->timeout/HZ);
   (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);

   for (negress = 0; negress < session->negress; negress++) {
      struct avm_pa_egress *egress = &session->egress[negress];
      prompt = "Egress";
      snprintf(buf, sizeof(buf), "%d", negress);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      if (egress->pid_handle) {
         prompt = "Out Pid";
         snprintf(buf, sizeof(buf), "%d (%s)",
                  egress->pid_handle,
                  PA_PID(egress->pid_handle)->cfg.name);
         (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      }
      if (egress->vpid_handle) {
         prompt = "Out VPid";
         snprintf(buf, sizeof(buf), "%d (%s)",
                  egress->vpid_handle,
                  PA_VPID(egress->vpid_handle)->cfg.name);
         (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      }
      if (egress->push_l2_len) {
         prompt = "L2 push";
         data2hex(egress->match.hdrcopy, egress->push_l2_len, buf, sizeof(buf));
         (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
         if (egress->pppoe_offset != AVM_PA_OFFSET_NOT_SET) {
            prompt = "PPPoE off";
            snprintf(buf, sizeof(buf), "%u", (unsigned)egress->pppoe_offset);
            (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
            prompt = "PPPoE hlen";
            snprintf(buf, sizeof(buf), "%u", (unsigned)egress->pppoe_hdrlen);
            (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
         }
      }
      prompt = "Priority";
      snprintf(buf, sizeof(buf), "%hx:%hx",
                                 TC_H_MAJ(egress->priority)>>16,
                                 TC_H_MIN(egress->priority));
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      prompt = "TC index";
      snprintf(buf, sizeof(buf), "%u", (unsigned)egress->tc_index);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      prompt = "cpmac prio";
      snprintf(buf, sizeof(buf), "%u", (unsigned)egress->cpmac_prio);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
      prompt = "tx pkts";
      snprintf(buf, sizeof(buf), "%lu", (unsigned long)egress->tx_pkts);
      (*fprintffunc)(arg, "%-10s: %s\n", prompt, buf);
   }
}

static void pa_show_all_sessions(pa_fprintf fprintffunc, void *arg)
{
    int i;
    for (i=1; i < AVM_PA_MAX_SESSION; i++) {
       struct avm_pa_session *session = PA_SESSION(i);
       if (session->session_handle == 0)
          continue;
       if (i != 1)
          (*fprintffunc)(arg, "\n");
       pa_show_session(session, fprintffunc, arg);
    }
}

static void pa_session_gc(int force)
{
   struct avm_pa_session *session;
   unsigned long count = 0;
#ifdef AVM_PA_USE_IRQLOCK
   unsigned long flags;
   write_lock_irqsave(&avm_pa_lock, flags);
#else
   write_lock_bh(&avm_pa_lock);
#endif
   while (   (session = PA_SESS_LRU()->lru_head) != 0
          && (force || time_is_before_eq_jiffies(session->endtime))) {
      struct avm_pa_pid *pid = PA_PID(session->ingress_pid_handle);

      pa_session_lru_delete(PA_SESS_LRU(), session);
      pa_session_avl_delete(&pid->tree, session);

      if (pa_glob.dbgsession) {
         pa_printk(KERN_DEBUG, "\navm_pa: delete session:\n");
         pa_show_session(session, pa_printk, KERN_DEBUG);
      }
      if (pa_glob.dbgtrace) {
         pa_printk(KERN_DEBUG, "avm_pa: delete session %d (%s)\n",
                               session->session_handle, pid->cfg.name);
      }
#ifdef CONFIG_GENERIC_CONNTRACK
      if (session->generic_ct) {
         generic_ct_sessionid_set(session->generic_ct,
                                  session->generic_ct_dir,
                                  (void *)0);
         generic_ct_put(session->generic_ct);
         session->generic_ct = 0;
      }
#endif
      session->session_handle = 0;
      PA_STATS()->sess_timedout++;
      PA_STATS()->nsessions--;
      count++;

   }
#ifdef AVM_PA_USE_IRQLOCK
   write_unlock_irqrestore(&avm_pa_lock, flags);
#else
   write_unlock_bh(&avm_pa_lock);
#endif
}

/* ------------------------------------------------------------------------ */


#ifdef __KERNEL__
static void pa_gc_timer_expired (unsigned long data)
{
    pa_session_gc(0);
    if (PA_STATS()->nsessions)
       pa_start_gc_timer();
}
#endif

/* ------------------------------------------------------------------------ */

static void pa_show_stats(pa_fprintf fprintffunc, void *arg)
{
   (*fprintffunc)(arg, "Sessions       : %u\n",
                       (unsigned)PA_STATS()->nsessions);
   (*fprintffunc)(arg, "Max Sessions   : %u\n",
                       (unsigned)PA_STATS()->maxsessions);
   (*fprintffunc)(arg, "Rx packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->rx_pps);
   (*fprintffunc)(arg, "Fw packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->fw_pps);
   (*fprintffunc)(arg, "Ov packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->overlimit_pps);
   (*fprintffunc)(arg, "Rx pakets      : %lu\n",
                       (unsigned long)PA_STATS()->rx_pkts);
   (*fprintffunc)(arg, "Rx bypass      : %lu\n",
                       (unsigned long)PA_STATS()->rx_bypass);
   (*fprintffunc)(arg, "Rx search      : %lu\n",
                       (unsigned long)PA_STATS()->rx_search);
   (*fprintffunc)(arg, "Rx match       : %lu\n",
                       (unsigned long)PA_STATS()->rx_match);
   (*fprintffunc)(arg, "Rx df          : %lu\n",
                       (unsigned long)PA_STATS()->rx_df);
   (*fprintffunc)(arg, "Rx modified    : %lu\n",
                       (unsigned long)PA_STATS()->rx_mod);
   (*fprintffunc)(arg, "Rx overlimit   : %lu\n",
                       (unsigned long)PA_STATS()->rx_overlimit);
   (*fprintffunc)(arg, "Rx dropped     : %lu\n",
                       (unsigned long)PA_STATS()->rx_dropped);
   (*fprintffunc)(arg, "Rx irq         : %lu\n",
                       (unsigned long)PA_STATS()->rx_irq);
   (*fprintffunc)(arg, "Rx irq dropped : %lu\n",
                       (unsigned long)PA_STATS()->rx_irqdropped);
   (*fprintffunc)(arg, "Fw pakets      : %lu\n",
                       (unsigned long)PA_STATS()->fw_pkts);
   (*fprintffunc)(arg, "Fw frags       : %lu\n",
                       (unsigned long)PA_STATS()->fw_frags);
   (*fprintffunc)(arg, "Fw drop        : %lu\n",
                       (unsigned long)PA_STATS()->fw_drop);
   (*fprintffunc)(arg, "Fw fail        : %lu\n",
                       (unsigned long)PA_STATS()->fw_fail);
   (*fprintffunc)(arg, "Fw frag fail   : %lu\n",
                       (unsigned long)PA_STATS()->fw_frag_fail);
   (*fprintffunc)(arg, "Tx accelerated : %lu\n",
                       (unsigned long)PA_STATS()->tx_accelerated);
   (*fprintffunc)(arg, "Tx local       : %lu\n",
                       (unsigned long)PA_STATS()->tx_local);
   (*fprintffunc)(arg, "Tx bypass      : %lu\n",
                       (unsigned long)PA_STATS()->tx_bypass);
   (*fprintffunc)(arg, "Tx sess error  : %lu\n",
                       (unsigned long)PA_STATS()->tx_sess_error);
   (*fprintffunc)(arg, "Tx sess ok     : %lu\n",
                       (unsigned long)PA_STATS()->tx_sess_ok);
   (*fprintffunc)(arg, "Tx sess exists : %lu\n",
                       (unsigned long)PA_STATS()->tx_sess_exists);
   (*fprintffunc)(arg, "Tx egress error: %lu\n",
                       (unsigned long)PA_STATS()->tx_egress_error);
   (*fprintffunc)(arg, "Tx egress ok   : %lu\n",
                       (unsigned long)PA_STATS()->tx_egress_ok);
   (*fprintffunc)(arg, "TBF schedule   : %lu\n",
                       (unsigned long)PA_STATS()->tbf_schedule);
   (*fprintffunc)(arg, "TBF reschedule  : %lu\n",
                       (unsigned long)PA_STATS()->tbf_reschedule);
   (*fprintffunc)(arg, "sess timedout  : %lu\n",
                       (unsigned long)PA_STATS()->sess_timedout);
};

/*------------------------------------------------------------------------ */

#ifdef __KERNEL__

static void avm_pa_tbf_schedule(psched_time_t wtime)
{
   /* we never wait a second */
   ktime_t time = ktime_set(0, 0);
   time = ktime_add_ns(time, PSCHED_TICKS2NS(wtime));
   if (hrtimer_active(&pa_glob.tbf.timer)) {
      hrtimer_forward_now(&pa_glob.tbf.timer, time);
      PA_STATS()->tbf_reschedule++;
   } else {
      hrtimer_start(&pa_glob.tbf.timer, time, HRTIMER_MODE_REL);
      PA_STATS()->tbf_schedule++;
   }
}

static int avm_pa_tbf_tx_ok(void)
{
   struct avm_pa_tbf *q = &pa_glob.tbf;
   psched_time_t now;
   long toks;
   long ptoks;

   now = psched_get_time();
   //toks = psched_tdiff_bounded(now, q->t_c, q->buffer);
   toks = now - q->t_c;

   ptoks = toks + q->ptokens;
   if (ptoks > (long)q->pbuffer)
      ptoks = q->pbuffer;
   ptoks -= q->pkttime;

   toks += q->tokens;
   if (toks > (long)q->buffer)
      toks = q->buffer;
   toks -= q->pkttime;

   if ((toks|ptoks) >= 0) {
      q->t_c = now;
      q->tokens = toks;
      q->ptokens = ptoks;
      return 1;
   }
   avm_pa_tbf_schedule(max_t(long, -toks, -ptoks));
   return 0;
}

static inline u32 calc_xmittime(unsigned rate, unsigned size)
{
   u64 x64 = NSEC_PER_SEC*(u64)size;
   do_div(x64, rate);
   return (u32)(PSCHED_NS2TICKS((u32)x64));
}

static void avm_pa_tbf_reset(void)
{
    struct avm_pa_tbf *q = &pa_glob.tbf;
	q->t_c = psched_get_time();
	q->tokens = q->buffer;
	q->ptokens = q->pbuffer;
}

static void avm_pa_tbf_disable(void)
{
   pa_glob.tbf_enabled = 0;
   avm_pa_tbf_reset();
   if (skb_queue_len(&pa_glob.tbfqueue))
      tasklet_hi_schedule(&pa_glob.tbftasklet);
}

static void avm_pa_tbf_update(u32 rate, unsigned buffer, unsigned peak)
{
   pa_glob.tbf.buffer = calc_xmittime(rate, buffer);
   pa_glob.tbf.pbuffer = calc_xmittime(rate, peak);
   pa_glob.tbf.pkttime = calc_xmittime(rate, 1);
}

static enum hrtimer_restart avm_pa_tbf_restart(struct hrtimer *timer)
{
   tasklet_hi_schedule(&pa_glob.tbftasklet);
   return HRTIMER_NORESTART;
}

static void avm_pa_tbf_init(u32 rate, unsigned buffer, unsigned peak)
{
   struct hrtimer *timer = &pa_glob.tbf.timer;
   if (!hrtimer_active(timer)) {
      hrtimer_init(timer, CLOCK_MONOTONIC, HRTIMER_MODE_REL);
      timer->function = avm_pa_tbf_restart;
   }
   avm_pa_tbf_update(rate, buffer, peak);
   avm_pa_tbf_reset();
} 

static void avm_pa_tbf_exit(void)
{
   struct hrtimer *timer = &pa_glob.tbf.timer;
   hrtimer_cancel(timer);
}

static void avm_pa_tbf_tasklet(unsigned long data)
{
   while (   skb_queue_len(&pa_glob.tbfqueue)
          && (pa_glob.tbf_enabled == 0 || avm_pa_tbf_tx_ok())) {
      struct sk_buff *skb = skb_dequeue(&pa_glob.tbfqueue);
      struct avm_pa_pkt_info *info = AVM_PKT_INFO(skb);
      struct avm_pa_session *session = PA_SESSION(info->session_handle);
      pa_do_modify_and_send(session, skb);
   }
}

static inline void avm_pa_tbf_transmit(struct avm_pa_session *session, PKT *pkt)
{
   if (   skb_queue_len(&pa_glob.tbfqueue) == 0 
       && (pa_glob.tbf_enabled == 0 || avm_pa_tbf_tx_ok())) {
         pa_do_modify_and_send(session, pkt);
      return;
      }

      AVM_PKT_INFO(pkt)->session_handle = session->session_handle;
      skb_queue_tail(&pa_glob.tbfqueue, pkt);
   if (pa_glob.tbf_enabled) {
      PA_STATS()->rx_overlimit++;
      if (skb_queue_len(&pa_glob.tbfqueue) > AVM_PA_MAX_TBF_QUEUE_LEN) {
         if ((pkt = skb_dequeue(&pa_glob.tbfqueue)) != 0) {
            PKT_FREE(pkt);
            PA_STATS()->rx_dropped++;
         }
      }
}
   if (!hrtimer_active(&pa_glob.tbf.timer))
      tasklet_hi_schedule(&pa_glob.tbftasklet);
}

/* ------------------------------------------------------------------------ */

#define MAX_TASKLET_PACKETS 32
static void avm_pa_irq_tasklet(unsigned long data)
{
   int count = MAX_TASKLET_PACKETS;
   struct sk_buff *skb;

   while (count-- > 0 && (skb = skb_dequeue(&pa_glob.irqqueue)) != 0) {
      struct avm_pa_pkt_info *info = AVM_PKT_INFO(skb);
      struct avm_pa_session *session = PA_SESSION(info->session_handle);
      avm_pa_tbf_transmit(session, skb);
   }
   if (skb_queue_len(&pa_glob.irqqueue))
      tasklet_schedule(&pa_glob.irqtasklet);
}
#endif

/* ------------------------------------------------------------------------ */
/* -------- exported functions -------------------------------------------- */
/* ------------------------------------------------------------------------ */

void avm_pa_get_stats(struct avm_pa_stats *stats)
{
   memcpy(stats, PA_STATS(), sizeof(struct avm_pa_stats));
}
EXPORT_SYMBOL(avm_pa_get_stats);

void avm_pa_reset_stats(void)
{
   memset(PA_STATS(), 0, sizeof(struct avm_pa_stats));
}
EXPORT_SYMBOL(avm_pa_reset_stats);

void avm_pa_dev_init(struct avm_pa_dev_info *devinfo)
{
   memset(devinfo, 0, sizeof(struct avm_pa_dev_info));
}
EXPORT_SYMBOL(avm_pa_dev_init);

static int avm_pa_pid_receive(avm_pid_handle pid_handle, PKT *pkt)
{
   struct avm_pa_pid *pid = PA_PID(pid_handle);
   struct avm_pa_pkt_info *info;
   int rc;

   if (pa_glob.disabled)
      return AVM_PA_RX_OK;

   info = AVM_PKT_INFO(pkt);
   if (info->ingress_pid_handle)
      return AVM_PA_RX_OK;

   info->ingress_pid_handle = pid_handle;
   info->ingress_vpid_handle = 0;
   info->egress_vpid_handle = 0;
   info->can_be_accelerated = 0;
   info->is_accelerated = 0;
   info->routed = 0;
   PA_STATS()->rx_pkts++;
   rc = pa_set_pkt_match(pid->cfg.framing,
                         PKT_DATA(pkt), PKT_LEN(pkt), &info->match, 0);
   if (rc == AVM_PA_RX_OK) {
      struct avm_pa_session *session;
      PA_STATS()->rx_search++;
      if ((session = pa_session_avl_search(pid->tree, &info->match)) == 0) {
         info->ingress_pid_handle = pid_handle;
         info->can_be_accelerated = 1;
         if (pa_glob.dbgtrace) {
            pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_receive(%s) - %s\n",
                                  pkt->uniq_id & 0xffffff, pid->cfg.name,
                                  "no session");
            if (pa_glob.dbgnosession) {
               char buf[64];
               data2hex(PKT_DATA(pkt), PKT_LEN(pkt), buf, sizeof(buf));
               pa_printk(KERN_DEBUG, "%-10s: %s\n", "Data", buf);
               pa_show_pkt_info(info, pa_printk, KERN_DEBUG);
            }
         }
         return AVM_PA_RX_OK;
      }
      PA_STATS()->rx_match++;
      if (pa_egress_size_check(session, pkt) < 0) {
         PA_STATS()->rx_df++;
         info->ingress_pid_handle = pid_handle;
         info->can_be_accelerated = 1;
         if (pa_glob.dbgtrace)
            pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_receive(%s) - %s\n",
                                  pkt->uniq_id & 0xffffff, pid->cfg.name,
                                  "size problem");
         return AVM_PA_RX_OK;
      }
      if (info->match.fin)
         session->timeout = pa_glob.fin_timeout_secs*HZ;
      pa_session_update(session);
      if (pa_glob.fw_disabled) {
         if (session->timeout == 0) pa_session_gc(0);
         if (pa_glob.dbgtrace)
            pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_receive(%s) - %s\n",
                                  pkt->uniq_id & 0xffffff, pid->cfg.name,
                                  "forward disabled");
         return AVM_PA_RX_OK;
      }
      if (pa_glob.dbgtrace)
         pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_receive(%s) - %s\n",
                               pkt->uniq_id & 0xffffff, pid->cfg.name,
                               "accelerated");
#ifdef __KERNEL__
      if (in_irq() || irqs_disabled()) {
         if (skb_queue_len(&pa_glob.irqqueue) > AVM_PA_MAX_IRQ_QUEUE_LEN) {
            PA_STATS()->rx_irqdropped++;
            PKT_FREE(pkt);
         } else {
            info->session_handle = session->session_handle;
            skb_queue_tail(&pa_glob.irqqueue, pkt);
            PA_STATS()->rx_irq++;
            tasklet_schedule(&pa_glob.irqtasklet);
         }
      } else {
         avm_pa_tbf_transmit(session, pkt);
      }
#else
      pa_do_modify_and_send(session, pkt);
#endif
      return AVM_PA_RX_ACCELERATED;
   }

   if (pa_glob.dbgmatch) {
      char buf[64];
      pa_printk(KERN_DEBUG, "%-10s: %d\n", "RC", rc);
      data2hex(PKT_DATA(pkt), PKT_LEN(pkt), buf, sizeof(buf));
      pa_printk(KERN_DEBUG, "%-10s: %s\n", "Data", buf);
      pa_show_pkt_info(info, pa_printk, KERN_DEBUG);
   }
   pa_reset_match(&info->match);
   PA_STATS()->rx_bypass++;
   if (pa_glob.dbgtrace)
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_receive(%s) - %s (rc %d)\n",
                            pkt->uniq_id & 0xffffff, pid->cfg.name,
                            "bypass", rc);
   return rc;
}

static inline void avm_pa_vpid_snoop_receive(avm_vpid_handle handle, PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);
   if (pa_glob.dbgtrace) {
      struct avm_pa_vpid *vpid = PA_VPID(handle);
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_vpid_snoop_receive(%s)\n",
                            pkt->uniq_id & 0xffffff, vpid->cfg.name);
   }
   info->ingress_vpid_handle = handle;
}

int avm_pa_dev_receive(struct avm_pa_dev_info *devinfo, PKT *pkt)
{
   if (devinfo->vpid_handle) 
      avm_pa_vpid_snoop_receive(devinfo->vpid_handle, pkt);
   if (devinfo->pid_handle)
      return avm_pa_pid_receive(devinfo->pid_handle, pkt);
   return AVM_PA_RX_OK;
}
EXPORT_SYMBOL(avm_pa_dev_receive);

void avm_pa_dev_vpid_snoop_receive(struct avm_pa_dev_info *devinfo, PKT *pkt)
{
   if (devinfo->vpid_handle) 
      avm_pa_vpid_snoop_receive(devinfo->vpid_handle, pkt);
}
EXPORT_SYMBOL(avm_pa_dev_vpid_snoop_receive);

void avm_pa_mark_routed(PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);
   info->routed = 1;
   if (pa_glob.dbgtrace)
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_mark_routed (ingress %d)\n",
                            pkt->uniq_id & 0xffffff, info->ingress_pid_handle);
}
EXPORT_SYMBOL(avm_pa_mark_routed);

void avm_pa_do_not_accelerate(PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);
   info->can_be_accelerated = 0;
   if (pa_glob.dbgtrace)
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_do_not_accelerate\n",
                            pkt->uniq_id & 0xffffff);
}
EXPORT_SYMBOL(avm_pa_do_not_accelerate);

static inline void avm_pa_vpid_snoop_transmit(avm_vpid_handle handle, PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);
   if (info->egress_vpid_handle == 0)
      info->egress_vpid_handle = handle;
   if (pa_glob.dbgtrace) {
      struct avm_pa_vpid *vpid = PA_VPID(handle);
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_vpid_snoop_transmit(%s)\n",
                            pkt->uniq_id & 0xffffff, vpid->cfg.name);
   }
}

static inline int avm_pa_pid_snoop_transmit(avm_pid_handle pid_handle, PKT *pkt)
{
   struct avm_pa_pkt_info *info = AVM_PKT_INFO(pkt);
   struct avm_pa_session *session;
   struct avm_pa_egress *egress;
   struct avm_pa_pkt_match match;
   struct avm_pa_pid *pid;
   unsigned negress;
   char buf[64];

   if (pa_glob.dbgtrace) {
      pid = PA_PID(pid_handle);
      pa_printk(KERN_DEBUG, "avm_pa: %lu - avm_pa_pid_snoop_transmit(%s)\n",
                            pkt->uniq_id & 0xffffff, pid->cfg.name);
   }

   if (pa_glob.disabled) 
      return AVM_PA_TX_OK;

   if (info->is_accelerated) {
      PA_STATS()->tx_accelerated++;
      return AVM_PA_TX_BYPASS;
   }

   if (info->ingress_pid_handle == 0) {
      PA_STATS()->tx_local++;
      return AVM_PA_TX_BYPASS;
   }

   if (!info->can_be_accelerated) {
      PA_STATS()->tx_bypass++;
      return AVM_PA_TX_BYPASS;
   }
   if (info->match.syn || info->match.fin) {
      PA_STATS()->tx_bypass++;
      if (pa_glob.dbgnosession) {
         pa_printk(KERN_DEBUG, "%-10s: %s\n", "Syn/Fin", "yes");
         data2hex(PKT_DATA(pkt), PKT_LEN(pkt), buf, sizeof(buf));
         pa_printk(KERN_DEBUG, "%-10s: %s\n", "Data", buf);
         pa_show_pkt_info(info, pa_printk, KERN_DEBUG);
      }
      return AVM_PA_TX_BYPASS;
   }

   if (pa_egress_precheck(pid_handle, PKT_DATA(pkt), PKT_LEN(pkt),
                                      &info->match, &match) < 0) {
      PA_STATS()->tx_bypass++;
      if (pa_glob.dbgnosession) {
         pa_printk(KERN_DEBUG, "%-10s: %s\n", "Precheck", "failed");
         data2hex(PKT_DATA(pkt), PKT_LEN(pkt), buf, sizeof(buf));
         pa_printk(KERN_DEBUG, "%-10s: %s\n", "Data", buf);
         pa_show_pkt_info(info, pa_printk, KERN_DEBUG);
         pa_show_pkt_match(&match, pa_printk, KERN_DEBUG);
      }
      return AVM_PA_TX_BYPASS;
   }

   pid = PA_PID(info->ingress_pid_handle);

   if ((session = pa_session_avl_search(pid->tree, &info->match)) == 0) {
      pa_session_gc(0);
      if ((session = pa_session_alloc(pid_handle, &info->match)) == 0) {
         PA_STATS()->tx_sess_error++;
         return AVM_PA_TX_ERROR_SESSION;
      }
      session->ingress_pid_handle = info->ingress_pid_handle;
      session->ingress_vpid_handle = info->ingress_vpid_handle;
      session->negress = 0;
      session->routed = info->routed ? 1 : 0;
      pa_calc_modify(session, &info->match, &match);
      egress = &session->egress[session->negress++];
      egress->pid_handle = pid_handle;
      egress->vpid_handle = info->egress_vpid_handle;
      egress->match = match;
      egress->priority = pkt->priority;
      egress->tc_index = pkt->tc_index;
      egress->cpmac_prio = (u8)(pkt->uniq_id >> 24);
      if (match.encap_offset == AVM_PA_OFFSET_NOT_SET)
         egress->push_l2_len = match.ip_offset;
      else egress->push_l2_len = match.encap_offset;
      egress->pppoe_offset = match.pppoe_offset;
      if (egress->pppoe_offset != AVM_PA_OFFSET_NOT_SET)
         egress->pppoe_hdrlen = egress->pppoe_offset + sizeof(struct pppoehdr);

      if (pa_glob.dbgtrace) {
         pa_printk(KERN_DEBUG, "avm_pa: add session %d (%s)\n",
                                session->session_handle, pid->cfg.name);
      }
      if (pa_glob.dbgsession) {
         pa_printk(KERN_DEBUG, "\navm_pa: new session:\n");
         pa_show_session(session, pa_printk, KERN_DEBUG);
      }
#ifdef CONFIG_GENERIC_CONNTRACK
      if (pkt->generic_ct) {
         session->generic_ct = generic_ct_get(pkt->generic_ct);
         session->generic_ct_dir = skb_get_ct_dir(pkt);
         generic_ct_sessionid_set(session->generic_ct,
                                  session->generic_ct_dir,
                                  (void *)(unsigned long)(session->session_handle));
      }
#endif
      pa_session_add(session);
      PA_STATS()->tx_sess_ok++;
      return AVM_PA_TX_SESSION_ADDED;
   }
   for (negress = 0; negress < session->negress; negress++) {
      if (pa_match_cmp(&session->egress[negress].match, &match) == 0) {
         PA_STATS()->tx_sess_exists++;
         return AVM_PA_TX_SESSION_EXISTS;
      }
   }
   if (session->negress < AVM_PA_MAX_EGRESS) {
      egress = &session->egress[session->negress++];
      egress->pid_handle = pid_handle;
      egress->vpid_handle = info->egress_vpid_handle;
      egress->match = match;
      egress->priority = pkt->priority;
      egress->tc_index = pkt->tc_index;
      if (match.encap_offset == AVM_PA_OFFSET_NOT_SET)
         egress->push_l2_len = match.ip_offset;
      else egress->push_l2_len = match.encap_offset;
      if (pa_glob.dbgsession) {
         pa_printk(KERN_DEBUG, "\navm_pa: new egress:\n");
         pa_show_session(session, pa_printk, KERN_DEBUG);
      }
      PA_STATS()->tx_egress_ok++;
      return AVM_PA_TX_EGRESS_ADDED;
   }
   PA_STATS()->tx_egress_error++;
   return AVM_PA_TX_ERROR_EGRESS;
}

int avm_pa_dev_snoop_transmit(struct avm_pa_dev_info *devinfo, PKT *pkt)
{
   if (devinfo->vpid_handle) 
      avm_pa_vpid_snoop_transmit(devinfo->vpid_handle, pkt);
   if (devinfo->pid_handle)
      return avm_pa_pid_snoop_transmit(devinfo->pid_handle, pkt);
   return AVM_PA_TX_OK;
}
EXPORT_SYMBOL(avm_pa_dev_snoop_transmit);

void avm_pa_dev_vpid_snoop_transmit(struct avm_pa_dev_info *devinfo, PKT *pkt)
{
   if (devinfo->vpid_handle) 
      avm_pa_vpid_snoop_transmit(devinfo->vpid_handle, pkt);
}
EXPORT_SYMBOL(avm_pa_dev_vpid_snoop_transmit);

int avm_pa_dev_pid_register(struct avm_pa_dev_info *devinfo,
                            struct avm_pa_pid_cfg *cfg)
{
   avm_pid_handle n;
   if (devinfo->pid_handle)
      return 0;
   if (cfg->default_mtu == 0)
      cfg->default_mtu = 1500;
   for (n=1; n < AVM_PA_MAX_PID; n++) {
      if (strncmp(cfg->name, PA_PID(n)->cfg.name, AVM_PA_MAX_NAME) == 0) {
         PA_PID(n)->pid_handle = n;
         PA_PID(n)->cfg = *cfg;
         devinfo->pid_handle = n;
         return 0;
      }
   }
   for (n=1; n < AVM_PA_MAX_PID; n++) {
      if (PA_PID(n)->pid_handle == 0) {
         PA_PID(n)->pid_handle = n;
         PA_PID(n)->cfg = *cfg;
         devinfo->pid_handle = n;
         return 0;
      }
   }
   return -1;
}
EXPORT_SYMBOL(avm_pa_dev_pid_register);

static void pa_show_pids(pa_fprintf fprintffunc, void *arg)

{
   avm_pid_handle n;

   for (n=1; n < AVM_PA_MAX_PID; n++) {
      struct avm_pa_pid *pid = PA_PID(n);
      if (pid->pid_handle == 0) continue;
      (*fprintffunc)(arg, "PID%-3d: %4d %-5s %10lu %s\n", 
                          pid->pid_handle,
                          pid->cfg.default_mtu,
                          framing2str(pid->cfg.framing),
                          (unsigned long)pid->tx_pkts,
                          pid->cfg.name);
   }
}

int avm_pa_dev_vpid_register(struct avm_pa_dev_info *devinfo,
                             struct avm_pa_vpid_cfg *cfg)
{
   avm_vpid_handle n;
   if (devinfo->vpid_handle)
      return 0;
   if (cfg->v4_mtu == 0)
      cfg->v4_mtu = 1500;
   if (cfg->v6_mtu == 0)
      cfg->v6_mtu = 1500;
   for (n=1; n < AVM_PA_MAX_VPID; n++) {
      if (strncmp(cfg->name, PA_VPID(n)->cfg.name, AVM_PA_MAX_NAME) == 0) {
         PA_VPID(n)->vpid_handle = n;
         PA_VPID(n)->cfg = *cfg;
         devinfo->vpid_handle = n;
         return n;
      }
   }
   for (n=1; n < AVM_PA_MAX_VPID; n++) {
      if (PA_VPID(n)->vpid_handle == 0) {
         PA_VPID(n)->vpid_handle = n;
         PA_VPID(n)->cfg = *cfg;
         devinfo->vpid_handle = n;
         return n;
      }
   }
   return -1;
}
EXPORT_SYMBOL(avm_pa_dev_vpid_register);

void avm_pa_dev_unregister(struct avm_pa_dev_info *devinfo)
{
   (void)avm_pa_dev_reset_stats(devinfo);
   if (devinfo->pid_handle) {
      struct avm_pa_pid *pid = PA_PID(devinfo->pid_handle);
      if (devinfo->pid_handle == pid->pid_handle) {
         /* keep cfg, for reuse by name */
         pid->pid_handle = 0;
         /* tree will be handled in pa_session_gc() */
      }
      devinfo->pid_handle = 0;
   }
   if (devinfo->vpid_handle) {
      struct avm_pa_vpid *vpid = PA_VPID(devinfo->vpid_handle);
      if (devinfo->vpid_handle == vpid->vpid_handle) {
         /* keep cfg, for reuse by name */
         vpid->vpid_handle = 0;
      }
      devinfo->vpid_handle = 0;
   }
}
EXPORT_SYMBOL(avm_pa_dev_unregister);

static void pa_show_brief(pa_fprintf fprintffunc, void *arg)

{
   avm_vpid_handle n;
   char *mode;

   if (pa_glob.disabled) mode = "disabled";
   else if (pa_glob.fw_disabled) mode = "testmode";
   else mode = "enabled";

   (*fprintffunc)(arg, "State          : %s\n", mode);
   (*fprintffunc)(arg, "Sessions       : %u\n",
                       (unsigned)PA_STATS()->nsessions);
   (*fprintffunc)(arg, "Queuelen       : %lu\n",
                       (unsigned long)skb_queue_len(&pa_glob.tbfqueue));
   (*fprintffunc)(arg, "Max Sessions   : %u\n",
                       (unsigned)PA_STATS()->maxsessions);
   (*fprintffunc)(arg, "Rx packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->rx_pps);
   (*fprintffunc)(arg, "Fw packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->fw_pps);
   (*fprintffunc)(arg, "Ov packets/sec : %lu\n",
                       (unsigned long)PA_STATS()->overlimit_pps);
   (*fprintffunc)(arg, "Rx pakets      : %lu\n",
                       (unsigned long)PA_STATS()->rx_pkts);
   (*fprintffunc)(arg, "Rx bypass      : %lu\n",
                       (unsigned long)PA_STATS()->rx_bypass);
   (*fprintffunc)(arg, "Rx search      : %lu\n",
                       (unsigned long)PA_STATS()->rx_search);
   (*fprintffunc)(arg, "Rx match       : %lu\n",
                       (unsigned long)PA_STATS()->rx_match);
   (*fprintffunc)(arg, "Rx modified    : %lu\n",
                       (unsigned long)PA_STATS()->rx_mod);
   (*fprintffunc)(arg, "Fw pakets      : %lu\n",
                       (unsigned long)PA_STATS()->fw_pkts);
   for (n=1; n < AVM_PA_MAX_VPID; n++) {
      struct avm_pa_vpid *vpid = PA_VPID(n);
      unsigned long rx, tx;
      if (vpid->vpid_handle == 0) continue;
      rx =   vpid->stats.rx_unicast_pkt
           + vpid->stats.rx_multicast_pkt
           + vpid->stats.rx_broadcast_pkt;
      tx =   vpid->stats.tx_unicast_pkt
           + vpid->stats.tx_multicast_pkt
           + vpid->stats.tx_broadcast_pkt;
      (*fprintffunc)(arg, "VPID%-2d: RX %10lu TX %10lu %s\n", 
                          vpid->vpid_handle, rx, tx, vpid->cfg.name);
   }
}

static void pa_show_vpids(pa_fprintf fprintffunc, void *arg)

{
   avm_vpid_handle n;

   for (n=1; n < AVM_PA_MAX_VPID; n++) {
      struct avm_pa_vpid *vpid = PA_VPID(n);
      if (vpid->vpid_handle == 0) continue;
      (*fprintffunc)(arg, "VPID%-2d: %4d/%4d  %s\n", 
                          vpid->vpid_handle,
                          vpid->cfg.v4_mtu,
                          vpid->cfg.v6_mtu,
                          vpid->cfg.name);
      (*fprintffunc)(arg, "     %10s %10s %10s %10s %10s %10s\n",
                               "unicast",
                               "multicast",
                               "broadcast",
                               "discard",
                               "error",
                               "bytes");
      (*fprintffunc)(arg, "RX   %10lu %10lu %10lu %10lu %10s %10Lu\n",
                               (unsigned long)vpid->stats.rx_unicast_pkt,
                               (unsigned long)vpid->stats.rx_multicast_pkt,
                               (unsigned long)vpid->stats.rx_broadcast_pkt,
                               (unsigned long)vpid->stats.rx_discard,
                               "-",
                               (unsigned long long)vpid->stats.rx_bytes);
      (*fprintffunc)(arg, "TX   %10lu %10lu %10lu %10lu %10lu %10Lu\n",
                               (unsigned long)vpid->stats.tx_unicast_pkt,
                               (unsigned long)vpid->stats.tx_multicast_pkt,
                               (unsigned long)vpid->stats.tx_broadcast_pkt,
                               (unsigned long)vpid->stats.tx_discard,
                               (unsigned long)vpid->stats.tx_error,
                               (unsigned long long)vpid->stats.tx_bytes);
   }
}

void avm_pa_dev_set_ipv4_mtu(struct avm_pa_dev_info *devinfo, u16 mtu)
{
   if (devinfo->vpid_handle)
      PA_VPID(devinfo->vpid_handle)->cfg.v4_mtu = mtu;
}
EXPORT_SYMBOL(avm_pa_dev_set_ipv4_mtu);

void avm_pa_dev_set_ipv6_mtu(struct avm_pa_dev_info *devinfo, u16 mtu)
{
   if (devinfo->vpid_handle)
      PA_VPID(devinfo->vpid_handle)->cfg.v6_mtu = mtu;
}
EXPORT_SYMBOL(avm_pa_dev_set_ipv6_mtu);

int avm_pa_dev_get_stats(struct avm_pa_dev_info *devinfo,
                         struct avm_pa_vpid_stats *stats)
{
    if (devinfo->vpid_handle) {
       struct avm_pa_vpid *vpid = PA_VPID(devinfo->vpid_handle);
       if (vpid->vpid_handle == devinfo->vpid_handle) {
          memcpy(stats, &vpid->stats, sizeof(struct avm_pa_vpid_stats));
          return 0;
       }
    }
    memset(stats, 0, sizeof(struct avm_pa_vpid_stats));
    return -1;
}
EXPORT_SYMBOL(avm_pa_dev_get_stats);

int avm_pa_dev_reset_stats(struct avm_pa_dev_info *devinfo)
{
    if (devinfo->vpid_handle) {
       struct avm_pa_vpid *vpid = PA_VPID(devinfo->vpid_handle);
       if (vpid->vpid_handle == devinfo->vpid_handle) {
          memset(&vpid->stats, 0, sizeof(struct avm_pa_vpid_stats));
          return 0;
       }
    }
    return -1;
}
EXPORT_SYMBOL(avm_pa_dev_reset_stats);

/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */
/* ------------------------------------------------------------------------ */

#ifdef __KERNEL__
static void avm_pa_est_timer(unsigned long data)
{
   struct avm_pa_est *e;
   u32 npackets;
   u32 rate;
   u32 old_fw_pps;

   /* fw pkts/s */
   e = &pa_glob.fw_est;
   npackets = pa_glob.stats.fw_pkts;
   rate = (npackets - e->last_packets)<<(12 - pa_glob.est_idx);
   e->last_packets = npackets;
   e->avpps += (rate >> e->ewma_log) - (e->avpps >> e->ewma_log);
   old_fw_pps = pa_glob.stats.fw_pps;
   pa_glob.stats.fw_pps = (e->avpps+0x1FF)>>10;
   if (   pa_glob.load_reduce == 0
       && pa_glob.stats.fw_pps > old_fw_pps
       && pa_glob.stats.fw_pps > pa_glob.maxrate)
      pa_glob.maxrate = pa_glob.stats.fw_pps;

   /* fw pkts/s */
   e = &pa_glob.rx_est;
   npackets = pa_glob.stats.rx_pkts;
   rate = (npackets - e->last_packets)<<(12 - pa_glob.est_idx);
   e->last_packets = npackets;
   e->avpps += (rate >> e->ewma_log) - (e->avpps >> e->ewma_log);
   pa_glob.stats.rx_pps = (e->avpps+0x1FF)>>10;

   /* queued pkts/s */
   e = &pa_glob.overlimit_est;
   npackets = pa_glob.stats.rx_overlimit;
   rate = (npackets - e->last_packets)<<(12 - pa_glob.est_idx);
   e->last_packets = npackets;
   e->avpps += (rate >> e->ewma_log) - (e->avpps >> e->ewma_log);
   pa_glob.stats.overlimit_pps = (e->avpps+0x1FF)>>10;

   mod_timer(&pa_glob.est_timer, jiffies + ((HZ/4) << pa_glob.est_idx));
}

static void avm_pa_setup_est(void)
{
   struct avm_pa_est *e;
   del_timer(&pa_glob.est_timer);
   e = &pa_glob.fw_est;
   e->ewma_log = pa_glob.ewma_log;
   e->last_packets = pa_glob.stats.fw_pkts;
   e = &pa_glob.rx_est;
   e->ewma_log = pa_glob.ewma_log;
   e->last_packets = pa_glob.stats.rx_pkts;
   e = &pa_glob.overlimit_est;
   e->ewma_log = pa_glob.ewma_log;
   e->last_packets = pa_glob.stats.rx_overlimit;

   mod_timer(&pa_glob.est_timer, jiffies + ((HZ/4) << pa_glob.est_idx));
}

static void avm_pa_unsetup_est(void)
{
   del_timer(&pa_glob.est_timer);
}

/* ------------------------------------------------------------------------ */

static int avm_pa_thread(void *reply_data)
{
   unsigned long wtime = msecs_to_jiffies(100);
   unsigned long rx_overlimit;

   set_user_nice(current, 19);
   {
      sigset_t blocked;
      sigfillset(&blocked);
      sigprocmask(SIG_BLOCK, &blocked, NULL);
      flush_signals(current);
   }

   rx_overlimit = PA_STATS()->rx_overlimit;

   while (!kthread_should_stop()) {
      unsigned long endtime = jiffies + wtime;
      unsigned long overtime;
      unsigned long overlimit;
      unsigned long pps;

      schedule_timeout_interruptible(wtime);
      overlimit = PA_STATS()->rx_overlimit - rx_overlimit;
      rx_overlimit = PA_STATS()->rx_overlimit;
      overtime = jiffies - endtime;
      pps = PA_STATS()->fw_pps;

      pa_glob.tok_pos = (pa_glob.tok_pos+1)%TOK_SAMLES;
      pa_glob.tok_state[pa_glob.tok_pos] = pa_glob.load_reduce;
      pa_glob.tok_overtime[pa_glob.tok_pos] = overtime;
      pa_glob.tok_rate[pa_glob.tok_pos] = pa_glob.rate;
      pa_glob.tok_pps[pa_glob.tok_pos] = pps;
      pa_glob.tok_overlimit[pa_glob.tok_pos] = overlimit;
   }
   return 0;
}

#ifdef CONFIG_AVM_POWERMETER
static inline void pa_start_lc_timer(void)
{
    if (mod_timer(&pa_glob.lc_timer, jiffies + AVM_PA_LC_TIMEOUT*HZ) == 0) 
       pa_glob.lc_overlimit = PA_STATS()->rx_overlimit;
}

static inline void pa_stop_lc_timer(void)
{
   del_timer(&pa_glob.lc_timer);
}

static void pa_lc_timer_expired (unsigned long data)
{
   u32 overlimit = PA_STATS()->rx_overlimit - pa_glob.lc_overlimit;
   pa_glob.lc_overlimit = PA_STATS()->rx_overlimit;

   if (overlimit) {
      unsigned rate = pa_glob.rate;
      unsigned percent = 1;
      rate = rate + (rate*percent)/100;
      pa_glob.rate = rate;
      avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer, pa_glob.pktpeak);
      printk(KERN_INFO "avm_pa: load reduce 0, rate %u (pps %lu)\n",
                        pa_glob.rate, (unsigned long)PA_STATS()->fw_pps);
   }
   pa_start_lc_timer();
}

static void avm_pa_load_control_cb(int load_reduce, void *context)
{
   unsigned rate;

   if (pa_glob.disabled || !pa_glob.load_control) {
      pa_glob.load_reduce = 0;
      return;
   }
   if (load_reduce < 0) load_reduce = 0;
   else if (load_reduce > 10) load_reduce = 10;

   if (load_reduce == 0) {
      pa_start_lc_timer();
      rate = pa_glob.rate;
      rate = rate + (rate*8)/100;
      if (rate < pa_glob.maxrate)
         pa_glob.maxrate = rate;
      printk(KERN_INFO "avm_pa: load reduce %d => %d, rate %u (pps %lu)\n",
                    pa_glob.load_reduce, load_reduce,
                    pa_glob.rate, (unsigned long)PA_STATS()->fw_pps);
   } else {
      int change = pa_glob.load_reduce - load_reduce;
      unsigned percent;
      pa_stop_lc_timer();
      rate = pa_glob.load_reduce ? pa_glob.rate : pa_glob.maxrate;
      if (change <= 0) { /* get worth */
         if (pa_glob.load_reduce == 0) {
            if (pa_glob.tbf_enabled)
               percent = (-change)*4;
            else
               percent = (-change)*20;
         } else {
            percent = (-change)*8;
         }
         rate = rate - (rate*percent)/100;
      } else { /* get better */
         percent = change*4;
         rate = rate + (rate*percent)/100;
      }
      printk(KERN_INFO "avm_pa: load reduce %d => %d, rate %u => %u (change %d %u%% pps %lu)\n",
                    pa_glob.load_reduce, load_reduce,
                    pa_glob.rate, rate,
                    change, percent, (unsigned long)PA_STATS()->fw_pps);
      pa_glob.rate = rate;
      avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer, pa_glob.pktpeak);
      pa_glob.tbf_enabled = 1;
   }
   pa_glob.load_reduce = load_reduce;
}
#endif


static void pa_show_tstats(pa_fprintf fprintffunc, void *arg)
{
   struct avm_pa_tbf *tbf = &pa_glob.tbf;
   int i = TOK_SAMLES;
   int pos = pa_glob.tok_pos;

   (*fprintffunc)(arg, "load_reduce %d tbf_enabled %d maxrate %u\n",
                       pa_glob.load_reduce, pa_glob.tbf_enabled, 
                       pa_glob.maxrate);
   (*fprintffunc)(arg, "rate %u buffer %u peak %u\n",
                       pa_glob.rate, pa_glob.pktbuffer, pa_glob.pktpeak);
   (*fprintffunc)(arg, "tbf: buffer %u peak %u pkttime %u tokens %ld/%ld\n",
                       tbf->buffer, tbf->pbuffer, tbf->pkttime,
                       tbf->tokens, tbf->ptokens);

   while (i--) {
      if (--pos < 0) pos = TOK_SAMLES-1;
      (*fprintffunc)(arg, "%d/%u/%u-%u/%lu%s",
                     pa_glob.tok_state[pos],
                     pa_glob.tok_overtime[pos],
                     pa_glob.tok_rate[pos],
                     pa_glob.tok_pps[pos],
                     pa_glob.tok_overlimit[pos],
                     i % 8 ? " " : "\n");
   }
}

static void avm_pa_thread_start(void)
{
   if (pa_glob.task == 0) {
      pa_glob.task = kthread_run(avm_pa_thread, 0, "avm_pa");
      if (IS_ERR(pa_glob.task)) {
         printk(KERN_CRIT "avm_pa: failed to start task\n");
         pa_glob.task = 0;
      }
   }
}

static void avm_pa_thread_stop(void)
{
   if (pa_glob.task) {
      (void)kthread_stop(pa_glob.task);
      pa_glob.task = 0;
   }
}

static void avm_pa_enable(void)
{
   avm_pa_thread_start();
   avm_pa_setup_est();
   avm_pa_tbf_init(pa_glob.rate, pa_glob.pktbuffer, pa_glob.pktpeak);
}

static void avm_pa_disable(void)
{
   avm_pa_tbf_exit();
   avm_pa_thread_stop();
   avm_pa_unsetup_est();
}

#endif

#ifdef CONFIG_PROC_FS
/* ------------------------------------------------------------------------ */
/* -------- procfs functions ---------------------------------------------- */
/* ------------------------------------------------------------------------ */

static int brief_show(struct seq_file *m, void *v)
{
    pa_show_brief((pa_fprintf *)seq_printf, m);
    return 0;
}

static int brief_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, brief_show, PDE(inode)->data);
}

static const struct file_operations brief_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = brief_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */
static int stats_show(struct seq_file *m, void *v)
{
    pa_show_stats((pa_fprintf *)seq_printf, m);
    return 0;
}

static int stats_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, stats_show, PDE(inode)->data);
}

static const struct file_operations stats_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = stats_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */

static int pids_show(struct seq_file *m, void *v)
{
    pa_show_pids((pa_fprintf *)seq_printf, m);
    return 0;
}

static int pids_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, pids_show, PDE(inode)->data);
}

static const struct file_operations pids_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = pids_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */

static int vpids_show(struct seq_file *m, void *v)
{
    pa_show_vpids((pa_fprintf *)seq_printf, m);
    return 0;
}

static int vpids_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, vpids_show, PDE(inode)->data);
}

static const struct file_operations vpids_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = vpids_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */

static int sess_show(struct seq_file *m, void *v)
{
    pa_show_all_sessions((pa_fprintf *)seq_printf, m);
    return 0;
}

static int sess_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, sess_show, PDE(inode)->data);
}

static const struct file_operations sess_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = sess_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */

static int tstats_show(struct seq_file *m, void *v)
{
    pa_show_tstats((pa_fprintf *)seq_printf, m);
    return 0;
}

static int tstats_show_open(struct inode *inode, struct file *file)
{
    return single_open(file, tstats_show, PDE(inode)->data);
}

static const struct file_operations tstats_show_fops = {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
    .owner   = THIS_MODULE,
#endif
    .open    = tstats_show_open,
    .read    = seq_read,
    .llseek  = seq_lseek,
    .release = seq_release,
};

/* ------------------------------------------------------------------------ */

static void pa_dev_transmit(void *arg, struct sk_buff *skb)
{
   int rc;
   skb->dev = (struct net_device *)arg;
   rc = dev_queue_xmit(skb);
   if (rc != 0 && net_ratelimit()) {
      pa_printk(KERN_ERR, "pa_dev_transmit(%s) %d",
                          ((struct net_device *)arg)->name, rc);
   }
}

static int avm_pa_write_cmds (struct file *file, const char *buffer,
                              unsigned long count, void *data)
{
    char    pp_cmd[100];
    char*	argv[10];
    int		argc = 0;
    char*	ptr_cmd;
    char*   delimitters = " \n\t";
    char*   ptr_next_tok;

    /* Validate the length of data passed. */
    if (count > 100)
        count = 100;

    /* Initialize the buffer before using it. */
    memset ((void *)&pp_cmd[0], 0, sizeof(pp_cmd));
    memset ((void *)&argv[0], 0, sizeof(argv));

    /* Copy from user space. */
    if (copy_from_user (&pp_cmd, buffer, count))
        return -EFAULT;

    ptr_next_tok = &pp_cmd[0];
    ptr_cmd = strsep(&ptr_next_tok, delimitters);
    if (ptr_cmd == NULL)
        return -1;

    do
    {
        argv[argc++] = ptr_cmd;

        if (argc >=10)
        {
            printk(KERN_ERR "avm_pa: too many parameters dropping the command\n");
            return -EIO;
        }

        ptr_cmd = strsep(&ptr_next_tok, delimitters);
    } while (ptr_cmd != NULL);

    argc--;

/* enable | disable | testmode */
    if (strcmp(argv[0], "enable") == 0) {
       pa_glob.fw_disabled = 0;
       pa_glob.disabled = 0;
       avm_pa_enable();
       printk(KERN_DEBUG "avm_pa: enabled\n");
    } else if (strcmp(argv[0], "disable") == 0) {
       pa_glob.disabled = 1;
       pa_glob.fw_disabled = 1;
       avm_pa_disable();
       pa_session_gc(1);
       printk(KERN_DEBUG "avm_pa: disabled\n");
    } else if (strcmp(argv[0], "testmode") == 0) {
       pa_glob.fw_disabled = 1;
       pa_glob.disabled = 0;
       avm_pa_disable();
       printk(KERN_DEBUG "avm_pa: testmode\n");

/* loadcontrol | noloadcontrol */
    } else if (strcmp(argv[0], "loadcontrol") == 0) {
       pa_glob.load_control = 1;
       pa_glob.rate = pa_glob.maxrate;
       if (pa_glob.load_reduce) {
          avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer, pa_glob.pktpeak);
          pa_glob.tbf_enabled = 1;
       } else {
          avm_pa_tbf_disable();
       }
       printk(KERN_DEBUG "avm_pa: loadcontrol on\n");

    } else if (strcmp(argv[0], "noloadcontrol") == 0) {
       pa_glob.load_control = 0;
       avm_pa_tbf_disable();
       printk(KERN_DEBUG "avm_pa: loadcontrol off\n");

/* rate pps */
    } else if (strcmp(argv[0], "rate") == 0) {
       if (argv[1]) {
          unsigned rate = simple_strtoul(argv[1], 0, 10);
          if (rate > 0) {
             pa_glob.rate = rate;
             pa_glob.maxrate = rate;
             avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer,
                                             pa_glob.pktpeak);
             if (pa_glob.load_control == 0) {
                if (pa_glob.tbf_enabled == 0) {
                   pa_glob.tbf_enabled = 1;
                   avm_pa_tbf_reset();
                }
             }
          }
       }

/* buffer pkts */
    } else if (strcmp(argv[0], "buffer") == 0) {
       if (argv[1]) {
          unsigned buffer = simple_strtoul(argv[1], 0, 10);
          if (buffer > 0) {
             pa_glob.pktbuffer = buffer;
             avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer,
                                             pa_glob.pktpeak);
          }
       }

/* peak pkts */
    } else if (strcmp(argv[0], "peak") == 0) {
       if (argv[1]) {
          unsigned peak = simple_strtoul(argv[1], 0, 10);
          if (buffer > 0) {
             pa_glob.pktpeak = peak;
             avm_pa_tbf_update(pa_glob.rate, pa_glob.pktbuffer,
                                             pa_glob.pktpeak);
          }
       }

/* nodbg */
    } else if (strcmp(argv[0], "nodbg") == 0) {
       pa_glob.dbgsession = 0;
       pa_glob.dbgnosession = 0;
       pa_glob.dbgtrace = 0;
       pa_glob.dbgmatch = 0;
       pa_glob.crccheck = 0;
       printk(KERN_DEBUG "avm_pa: all debugs off\n");

/* dbgsession | nodbgsession */
    } else if (strcmp(argv[0], "dbgsession") == 0) {
       pa_glob.dbgsession = 1;
       printk(KERN_DEBUG "avm_pa: dbgsession\n");
    } else if (strcmp(argv[0], "nodbgsession") == 0) {
       pa_glob.dbgsession = 0;
       printk(KERN_DEBUG "avm_pa: nodbgsession\n");

/* dbgnosession | nodbgnosession */
    } else if (strcmp(argv[0], "dbgnosession") == 0) {
       pa_glob.dbgnosession = 1;
       printk(KERN_DEBUG "avm_pa: dbgnosession\n");
    } else if (strcmp(argv[0], "nodbgnosession") == 0) {
       pa_glob.dbgnosession = 0;
       printk(KERN_DEBUG "avm_pa: nodbnosession\n");

/* trace | notrace */
    } else if (strcmp(argv[0], "trace") == 0) {
       pa_glob.dbgtrace = 1;
       printk(KERN_DEBUG "avm_pa: trace\n");
    } else if (strcmp(argv[0], "notrace") == 0) {
       pa_glob.dbgtrace = 0;
       printk(KERN_DEBUG "avm_pa: notrace\n");

/* dbgmatch | nodbgmatch */
    } else if (strcmp(argv[0], "nodbgmatch") == 0) {
       pa_glob.dbgmatch = 0;
       printk(KERN_DEBUG "avm_pa: dbgmatch\n");
    } else if (strcmp(argv[0], "dbgmatch") == 0) {
       pa_glob.dbgmatch = 1;
       printk(KERN_DEBUG "avm_pa: dbgmatch\n");
/* crccheck | nocrccheck */
    } else if (strcmp(argv[0], "nocrccheck") == 0) {
       pa_glob.crccheck = 0;
       printk(KERN_DEBUG "avm_pa: nocrccheck\n");
    } else if (strcmp(argv[0], "crccheck") == 0) {
       pa_glob.crccheck = 1;
       printk(KERN_DEBUG "avm_pa: crccheck\n");

/* pid <device> */
    } else if (strcmp(argv[0], "pid") == 0 && argv[1]) {
       struct net_device *dev = dev_get_by_name(&init_net, argv[1]);

       if (dev) {
          struct avm_pa_pid_cfg cfg;
          snprintf(cfg.name, sizeof(cfg.name), "%s", argv[1]);
          cfg.framing = avm_pa_framing_ether;
          cfg.default_mtu = 1500;
          cfg.tx_func = pa_dev_transmit;
          cfg.tx_arg = dev;
          if (avm_pa_dev_pid_register(AVM_PA_DEVINFO(dev), &cfg) < 0)
              printk(KERN_ERR "%s: failed to register PA PID\n", argv[1]);
          dev_put(dev);
       } else {
          printk(KERN_ERR "avm_pa_write_cmds(pid): dev %s not found\n", argv[1]);
       }

/* vpid <device> */
    } else if (strcmp(argv[0], "vpid") == 0 && argv[1]) {
       struct net_device *dev = dev_get_by_name(&init_net, argv[1]);

       if (dev) {
          struct avm_pa_vpid_cfg cfg;
          snprintf(cfg.name, sizeof(cfg.name), "%s", argv[1]);
          cfg.v4_mtu = 1500;
          cfg.v6_mtu = 1500;
          if (avm_pa_dev_vpid_register(AVM_PA_DEVINFO(dev), &cfg) < 0)
              printk(KERN_ERR "%s: failed to register PA VPID\n", argv[1]);
          dev_put(dev);
       } else {
          printk(KERN_ERR "avm_pa_write_cmds(vpid): dev %s not found\n", argv[1]);
       }

/* unreg <device> */
    } else if (strcmp(argv[0], "unreg") == 0 && argv[1]) {
       struct net_device *dev = dev_get_by_name(&init_net, argv[1]);

       if (dev) {
          avm_pa_dev_unregister(AVM_PA_DEVINFO(dev));
          dev_put(dev);
       } else {
          printk(KERN_ERR "avm_pa_write_cmds(unreg): dev %s not found\n", argv[1]);
       }
    } else {
       printk(KERN_ERR "avm_pa_write_cmds: %s: unknown command\n", argv[0]);
    }

    return count;
}

/* ------------------------------------------------------------------------ */

static struct proc_dir_entry *dir_entry = 0;

static void __init avm_pa_proc_init(void)
{
   struct proc_dir_entry *file_entry;

   dir_entry = proc_net_mkdir(&init_net, "avm_pa", init_net.proc_net);
   if (dir_entry) {
      dir_entry->read_proc = 0;
      dir_entry->write_proc = 0;
   }

   file_entry = create_proc_entry("control", S_IFREG|S_IWUSR, dir_entry);
   if (file_entry) {
      file_entry->data        = NULL;
      file_entry->read_proc  = NULL;
      file_entry->write_proc = avm_pa_write_cmds;
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32)
      file_entry->owner      = THIS_MODULE;
#endif
   }

   file_entry = proc_create("brief", S_IRUGO, dir_entry, &brief_show_fops);
   file_entry = proc_create("stats", S_IRUGO, dir_entry, &stats_show_fops);
   file_entry = proc_create("pids", S_IRUGO, dir_entry, &pids_show_fops);
   file_entry = proc_create("vpids", S_IRUGO, dir_entry, &vpids_show_fops);
   file_entry = proc_create("sessions", S_IRUGO, dir_entry, &sess_show_fops);
   file_entry = proc_create("tokstats", S_IRUGO, dir_entry, &tstats_show_fops);
}

static void __exit avm_pa_proc_exit(void)
{
   remove_proc_entry("control", dir_entry);
   remove_proc_entry("brief", dir_entry);
   remove_proc_entry("stats", dir_entry);
   remove_proc_entry("pids", dir_entry);
   remove_proc_entry("vpids", dir_entry);
   remove_proc_entry("sessions", dir_entry);
   remove_proc_entry("tokstats", dir_entry);
   remove_proc_entry("avm_pa", init_net.proc_net);
}
#endif

/* ------------------------------------------------------------------------ */
/* -------- init & exit functions ----------------------------------------- */
/* ------------------------------------------------------------------------ */

int __init avm_pa_init(void)
{
   pa_glob.disabled = 1;
   pa_glob.fw_disabled = 1;
   pa_glob.dbgsession = 0;
   pa_glob.dbgnosession = 0;
   pa_glob.dbgtrace = 0;
   pa_glob.dbgmatch = 0;
   pa_glob.crccheck = 0;
   pa_glob.tcp_timeout_secs = 30;
   pa_glob.fin_timeout_secs = 0;
   pa_glob.udp_timeout_secs = 10;
   pa_glob.echo_timeout_secs = 3;
   pa_glob.load_control = 1;
   pa_glob.load_reduce = 0;
   pa_glob.maxrate = 5000;
   pa_glob.rate = pa_glob.maxrate;
   pa_glob.pktbuffer = 128;
   pa_glob.pktpeak = 64;
   pa_glob.est_idx = AVM_PA_EST_DEFAULT_IDX;
   pa_glob.ewma_log = AVM_PA_EST_DEFAULT_EWMA_LOG;
#ifdef __KERNEL__
   setup_timer(&pa_glob.gc_timer, pa_gc_timer_expired, 0);
   setup_timer(&pa_glob.est_timer, avm_pa_est_timer, 0);
   setup_timer(&pa_glob.lc_timer, pa_lc_timer_expired, 0);
   skb_queue_head_init(&pa_glob.irqqueue);
   tasklet_init(&pa_glob.irqtasklet, avm_pa_irq_tasklet, 0);
   skb_queue_head_init(&pa_glob.tbfqueue);
   tasklet_init(&pa_glob.tbftasklet, avm_pa_tbf_tasklet, 0);
   if (pa_glob.disabled == 0) {
      avm_pa_enable();
   }

#ifdef CONFIG_PROC_FS
   avm_pa_proc_init();
#endif
#ifdef CONFIG_AVM_POWERMETER
   pa_glob.load_control_handle =
       avm_powermanager_load_control_register("avm_pa",
                                              avm_pa_load_control_cb,
                                              0);
#endif
#endif
   return 0;
}

void __exit avm_pa_exit(void)
{
#ifdef __KERNEL__
   struct sk_buff *skb;

#ifdef CONFIG_AVM_POWERMETER
   if (pa_glob.load_control_handle) {
      avm_powermanager_load_control_release(pa_glob.load_control_handle);
      pa_glob.load_control_handle = 0;
   }
#endif

   avm_pa_disable();
   tasklet_kill(&pa_glob.irqtasklet);
   while ((skb = skb_dequeue(&pa_glob.irqqueue)) != 0)
      kfree_skb(skb);
   while ((skb = skb_dequeue(&pa_glob.tbfqueue)) != 0)
      kfree_skb(skb);
#endif
   pa_session_gc(1);
#ifdef CONFIG_PROC_FS
   avm_pa_proc_exit();
#endif
   avm_pa_reset_stats();
}

module_init(avm_pa_init);
module_exit(avm_pa_exit);
