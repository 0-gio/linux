/* SPDX-License-Identifier: (BSD-2-Clause OR GPL-2.0-or-later)
 *
 * vim:set noexpandtab shiftwidth=8 tabstop=8 fileencoding=utf-8:
 */

/** @file kskbtracepoint.h
 *
 * Register a tracepoint for SKBs.
 *
 * Files in /proc:
 *   /proc/kskbtrace/tracepoints - list registered tracepoints
 */

#ifndef KSDKTRACEPOINT_H
#define KSDKTRACEPOINT_H

/* --------------------------------------------------------------------- */

#ifndef PCAP_ENCAP_ETHER
#define PCAP_ENCAP_ETHER 1
#endif
#ifndef PCAP_ENCAP_PPP
#define PCAP_ENCAP_PPP 9
#endif
#ifndef PCAP_ENCAP_IP
#define PCAP_ENCAP_IP 14
#endif
#ifndef PCAP_ENCAP_RFC1483
#define PCAP_ENCAP_RFC1483 11
#endif

/* --------------------------------------------------------------------- */

#define KSKBTRACE_DESCSIZ 32

#include <linux/types.h>
#include <linux/skbuff.h>

/* --------------------------------------------------------------------- */

static inline const char *kskbtrace_pcapencap2str(int pcapencap)
{
	switch (pcapencap) {
	case PCAP_ENCAP_RFC1483:
		return "RFC1483";
	case PCAP_ENCAP_ETHER:
		return "ETHER";
	case PCAP_ENCAP_PPP:
		return "PPP";
	case PCAP_ENCAP_IP:
		return "IP";
	case 0:
		return "-";
	}
	return "???";
}

/* --------------------------------------------------------------------- */

struct skb_tap {
	int enabled;
};

enum skb_transfer_mode {
	KSKB_T_SHARE, /* todo: still does skb_clone as well */
	KSKB_T_CLONE,
	KSKB_T_COPY
};

/* --------------------------------------------------------------------- */

#ifdef CONFIG_AVM_PA_SKB_TRACE
struct skb_tap *kskbtrace_alloc(const char *format, ...) __printf(1, 2);

int kskbtrace_set_type(struct skb_tap *tracepoint, const char *type);
int kskbtrace_set_descr_or_ifname(struct skb_tap *tracepoint, const char *descr_or_ifname);
int kskbtrace_set_pcapencap(struct skb_tap *tracepoint, int pcapencap);
int kskbtrace_set_static_trace_ifname(struct skb_tap *tracepoint, const char *format, ...)
	__printf(2, 3);

int kskbtrace_set_autoactivate(struct skb_tap *tracepoint, bool enable);
int kskbtrace_cfgcomplete(struct skb_tap *tracepoint, bool enable);

void kskbtrace_free(struct skb_tap *tracepoint);

void _kskbtrace_send(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode);
void _kskbtrace_receive(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode);
#else
static inline struct skb_tap *kskbtrace_alloc(const char *format, ...) __printf(1, 2);
static inline struct skb_tap *kskbtrace_alloc(const char *format, ...) { return NULL; }

static inline int kskbtrace_set_type(struct skb_tap *tracepoint, const char *type) { return -ENOSYS; }
static inline int kskbtrace_set_descr_or_ifname(struct skb_tap *tracepoint, const char *descr_or_ifname) { return -ENOSYS; }
static inline int kskbtrace_set_pcapencap(struct skb_tap *tracepoint, int pcapencap) { return -ENOSYS; }
static inline int kskbtrace_set_static_trace_ifname(struct skb_tap *tracepoint, const char *format, ...) __printf(2, 3);
static inline int kskbtrace_set_static_trace_ifname(struct skb_tap *tracepoint, const char *format, ...) { return -ENOSYS; }

static inline int kskbtrace_set_autoactivate(struct skb_tap *tracepoint, bool enable) { return -ENOSYS; }
static inline int kskbtrace_cfgcomplete(struct skb_tap *tracepoint, bool enable) { return -ENOSYS; }

static inline void kskbtrace_free(struct skb_tap *tracepoint) {}

static inline void _kskbtrace_send(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode) {}
static inline void _kskbtrace_receive(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode) {}
#endif

/* --------------------------------------------------------------------- */

static inline bool kskbtrace_enabled(struct skb_tap *tracepoint)
{
	return tracepoint && tracepoint->enabled;
}

static inline void kskbtrace_send(struct skb_tap *tracepoint,
                                  struct sk_buff *skb,
                                  enum skb_transfer_mode skb_mode)
{
	if (kskbtrace_enabled(tracepoint))
		_kskbtrace_send(tracepoint, skb, skb_mode);
}

static inline void kskbtrace_receive(struct skb_tap *tracepoint,
                                     struct sk_buff *skb,
                                     enum skb_transfer_mode skb_mode)
{
	if (kskbtrace_enabled(tracepoint))
		_kskbtrace_receive(tracepoint, skb, skb_mode);
}

/* --------------------------------------------------------------------- */

#endif // KSDKTRACEPOINT_H
