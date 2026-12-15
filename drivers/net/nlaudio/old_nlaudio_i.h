/*
 * Netlink audio - kernel-intern header
 *
 * To be used by kernel-module only. Stuff shared between kernel and
 * user-space goes into nlaudio.h
 *
 * Jens Braeuer, AVM GmbH, 2009
 */

#ifndef _NLAUDIO_I_H_
#define _NLAUDIO_I_H_

#include <linux/kobject.h>
#include <linux/wait.h>
#include <linux/fs.h>
#include <linux/timer.h>
#include <linux/interrupt.h>
#include <linux/list.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/rtnetlink.h>
#include <linux/skbuff.h>
#include <linux/netdevice.h>

#include "old_nlaudio.h"
#include "old_kmemory.h"

/*----------------------------------------------------------------------------*\
 * debugging defines
\*----------------------------------------------------------------------------*/

/* reference count debugging */
#define NLA_REFCNT_DEBUG
#undef NLA_REFCNT_DEBUG

#ifdef NLA_REFCNT_DEBUG
#define NLA_REFCNT_DEFARGS  const char* func, unsigned line,
#define NLA_REFCNT_CALLARGS __func__, __LINE__,
#define NLA_REFCNT_PRINTARGS func, line,
#define NLA_REFCNT_PRINTFMT "%s:%d"
#else
#define NLA_REFCNT_DEFARGS
#define NLA_REFCNT_CALLARGS
#define NLA_REFCNT_PRINTARGS
#define NLA_REFCNT_PRINTFMT
#endif

/*----------------------------------------------------------------------------*\
 * Module parameter
\*----------------------------------------------------------------------------*/
int nla_getparam_internal_drain(void);
int nla_getparam_testmode(void);
int nla_getparam_random_sid(void);

/*----------------------------------------------------------------------------*\
 * Access to module global data
\*----------------------------------------------------------------------------*/
struct sock* nla_getsock(void);
struct proc_dir_entry *nla_get_proc(void);

/*----------------------------------------------------------------------------*\
 * Tool functions
\*----------------------------------------------------------------------------*/
/* Get a random id */
unsigned nla_getid(void);

/* Hexdump, dump rx'ed packet */
void  __nla_hexdump(const char* func, unsigned line, char* str, void* mem, size_t len);
#define nla_hexdump(str, mem, len) __nla_hexdump(__func__, __LINE__, str, mem, len);

/* Dump infos */
void nla_dump_nlh(struct sk_buff *skb, struct nlmsghdr *nlh);
void nla_dump_datainfo(struct nlaudio_datainfo* ndi);

/* nla_reserve - reserve room for attribute on the skb - at HEAD
 *
 * Adds a netlink attribute header to a socket buffer and reserves
 * room for the payload but does not copy it.
 *
 * Returns NULL if the tailroom of the skb is insufficient to store
 * the attribute header and payload. */
struct nlattr * nla_reserve_head(struct sk_buff *skb, int attrtype, int attrlen);

/* put a nlmsghdr in the HEAD of skb. */
struct nlmsghdr * nlmsg_put_head(struct sk_buff *skb, struct nlmsghdr *nlh);

/*----------------------------------------------------------------------------*\
 * object oriented design
 * - structures with name nla_ are KERNEL ONLY
 * - structures with name nlaudio_ are shared between kernel- and userspace
\*----------------------------------------------------------------------------*/

/*
 * Queue used to store raw application data (e.g. mp3-frames)
 * - queue'd skb are marked 'virgin', payload is
 *   <struct mp3info><payload> both wrapped in struct nlattr
 * - first call to get() strips infos and nlattr-Header
 */
struct nla_q {
	struct kobject kobj;

	/* Read/Write complete skb from queue
	 * flag is GFP_KERNEL|GFP_ATOMIC
	 * - put may block on full queue when flag == GFP_KERNEL
	 * - get return NULL when flag == GFP_ATOMIC and no data */
	struct sk_buff* (*get)(struct nla_q* q, gfp_t flag);
	int (*put)(struct nla_q* q, struct sk_buff* skb, gfp_t flag);

	/* wake up waiting writer */
	void (*wakeup)(struct nla_q* q);
	/* flush data */
	void (*flush)(struct nla_q* q);
	/* get current qlen */
	unsigned (*len)(struct nla_q* q);

	/* queue private stuff, dont touch */
	struct sk_buff_head todo; /* elements to deliver */
	struct sk_buff_head done; /* free list to avoid skb_free-calls in irq-context */
	unsigned qlen;		  /* maximum queue len */

	unsigned print_each;
	unsigned emptycnt;	  /* number of time the queue was polled, but no
				   * data available */

	/* conditions for wait_queue */
	unsigned is_full;
	unsigned is_empty;
	wait_queue_head_t wait;   /* wait for empty/full q */
};
#define to_nla_q(x) container_of((x), struct nla_q, kobj)

/* A drains the "hardware"-Interface of nlaudio. */
#define DRAIN_MAX_SLOTS 6
#define DRAIN_MAX_SLOTLEN 1024
#define DRAIN_MAX_NAMELEN 128
struct nla_drain {
	struct kobject kobj;
	unsigned is_open;

	/* open, close and cb drain */
	long unsigned (*open)(long unsigned handle, long unsigned ref,
			      void (*cb)(long unsigned ref, short nslots,
					 unsigned char* rxslots[], unsigned char* txslots[],
					 size_t slotlen),
                              unsigned int transp_flag);
	void (*close)(long unsigned slothandle);
	void (*cb)(long unsigned ref, short nslots,
		   unsigned char* rxslots[], unsigned char* txslots[], size_t slotlen);

	/* skb whose data does not fit into sloten */
	struct sk_buff *skbs[DRAIN_MAX_SLOTS];

	/* /proc mirroring support
	 * - data written to drain will be reflected to userspace via proc file */
	unsigned sid;
	char name[DRAIN_MAX_NAMELEN];
	unsigned char proctx[DRAIN_MAX_SLOTS][DRAIN_MAX_SLOTLEN];
	struct proc_dir_entry *proc;

	unsigned has_data;
	unsigned nslots;
	unsigned slotlen;
	unsigned has_proc_client;
	wait_queue_head_t wait;

	/* drain statistics */
	unsigned skb_underrun;
	unsigned skb_dataoverflow;
	unsigned skb_devnomem;
	unsigned skb_nocompletion;
};
#define to_nla_drain(x) container_of((x), struct nla_drain, kobj)

#define SESSION_MAX_NAMELEN 128
struct nla_session {
	struct kobject kobj;	/* used for refcnt'ing */
	struct list_head list;	/* list of sessions, in sessionpool */

	/* session and handle informations */
	struct nlaudio_session s;
	struct nlaudio_pcmparam p;

	/* queue and drain */
	struct nla_q *txq;	/* TX-Queue */
	struct nla_drain *d;	/* Interface towards hardware (idrain, ubik2) */

	/* proc statistics support */
	char name[SESSION_MAX_NAMELEN];
	struct proc_dir_entry *proc;

	/* some stats */
	/* counter at interface hw<->protocol stack */
	unsigned netif_tx_pkts;
	unsigned netif_rx_pkts;

	/* counter at interface netlink<->protocol stack */
	unsigned sckt_tx_pkts;
	unsigned sckt_tx_data_pkts;
	unsigned sckt_rx_pkts;
	unsigned sckt_rx_data_pkts;

};
#define to_nla_session(x) container_of((x), struct nla_session, kobj)

/*----------------------------------------------------------------------------*\
 * Global (de)initializer, run once
\*----------------------------------------------------------------------------*/
/* Sessionpool init/deinit */
void nla_sp_init(void);
void nla_sp_deinit(void);

/* Internal drain */
void nla_idrain_deinit(void);
int nla_idrain_init(void);

/*----------------------------------------------------------------------------*\
 * per session (de)initializer
\*----------------------------------------------------------------------------*/
/* Create drain, refcnt it */
struct nla_drain* nla_drain_init(unsigned sid);
void nla_drain_get(struct nla_drain* d);
void nla_drain_put(struct nla_drain* d);
void nla_drain_close(struct nla_session *s);

/* Create Q, refcnt it */
struct nla_q * nla_q_init(unsigned sid);
void nla_q_get(struct nla_q* d);
void nla_q_put(struct nla_q* d);
/* to be called upon unload */
void nla_q_deinit(void);

/* alloc mem, init nla_session fields
 * @return: sessionpool element */
struct nla_session* nla_session_init(struct nlaudio_session* s);

/* add element to sessionpool
 * @return <0 error (eg. Session w/ sid already in pool) */
int nla_session_add(struct nla_session* s);

/* Remove element from sessionpool
 * @return <0 if session was not found in pool */
int nla_session_del(struct nlaudio_session* s);

/* Find session by nlaudio_session. Caller has to free reference ! */
struct nla_session* nla_session_find(struct nlaudio_session* s);
struct nla_session* nla_session_findbyname(struct qstr *q);
struct nla_drain* nla_drain_findbyname(struct qstr *q);

/* Refcounting */
void __nla_session_put(NLA_REFCNT_DEFARGS struct nla_session* s);
void __nla_session_get(NLA_REFCNT_DEFARGS struct nla_session* s);
#define nla_session_put(s) __nla_session_put(NLA_REFCNT_CALLARGS (s))
#define nla_session_get(s) __nla_session_get(NLA_REFCNT_CALLARGS (s))


/*----------------------------------------------------------------------------*\
 * Functions to be used in function-ptrs for session
\*----------------------------------------------------------------------------*/
long unsigned nla_idrain_open(long unsigned handle, long unsigned ref,
			      void (*cb)(long unsigned ref, short nslots,
					 unsigned char* rxslots[], unsigned char* txslots[], size_t slotlen),
                              unsigned int transp_flag);
void nla_idrain_close(long unsigned slothandle);

#define nla_to_session(ref) ((struct nla_session *)(~(ref)))
#define nla_to_ref(session) (~((long unsigned)(session)))

/*----------------------------------------------------------------------------*\
 * Interact with userspace
\*----------------------------------------------------------------------------*/
void nla_rx1(struct sock* sk, int len);
void nla_rx2(struct sk_buff * skb);

int nla_ack(struct sk_buff* skb, struct nlmsghdr* nlh, int err);
int nla_tx_session(u32 pid, u32 type, u32 seq, struct nlaudio_session* nlas);
int nla_tx_reply(struct nlmsghdr *nlh);
int nla_tx_skb(u32 pid, struct sk_buff* skb);

/*----------------------------------------------------------------------------*\
 * Main functions to tie different layers together
\*----------------------------------------------------------------------------*/
#define NLA_DIRECTION_RX 0x1
#define NLA_DIRECTION_TX 0x2
#define str_nla_direction(x) (			\
	(x) == NLA_DIRECTION_RX ? "rx" :	\
	(x) == NLA_DIRECTION_TX ? "tx" :	\
	"UNKNOWN" )

#define NLA_PROTOTYPE_RAW 0xff00 /* raw on pcm-bus */
#define NLA_PROTOTYPE_L2  0xff02
#define NLA_PROTOTYPE_L3  0xff03
#define NLA_PROTOTYPE_L4  0xff04
#define NLA_PROTOTYPE_L7  0xff07

struct nla_pckt_info {
	long unsigned magic;
	struct nlaudio_datainfo info;	/* the payload of the skb */
	struct nla_session *s;		/* the session it belongs to */
	unsigned direction;		/* direction the skb take in the stack (tx, rx) */
	void (*completion)(struct sk_buff* skb); /* completion function. Called for delayed free */
};
#define to_nla_pckt_info(skb) ((struct nla_pckt_info*)(&skb->cb))

/* used by layers to push data towards hardware (tx) /userspace (rx) */
int nla_pckt_tx(struct sk_buff *skb);
int nla_pckt_rx(struct sk_buff *skb);
/* add protocol handler */
void nla_add_pack(struct packet_type *pt, unsigned direction);

/* nlaudio-stack -> pcmbus -> dect */
struct sk_buff* nla_netif_tx(struct nla_session *s);
/* dect -> pcmbus -> nlaudio-stack */
void nla_netif_rx(struct nla_session *s, struct sk_buff* skb);

/* Protocol init functions  */
int nla_l2_init(void);
int nla_l3_init(void);
int nla_l4_init(void);
int nla_l7_init(void);

/* Associate session and skb via skb->cb */
void nla_init_skb(struct sk_buff* skb, struct nla_session *s, unsigned direction);
/* Release skb and release ref to session, once skb-refcnt hits 0 */
void nla_kfree_skb(struct sk_buff *skb, unsigned flag);
/* Clone skb and increase ref to session (if present) */
struct sk_buff* nla_clone_skb(struct sk_buff* skb, gfp_t flag);
/* Check a given skb is not null and has a valid reference to a session */
int nla_check_skb(struct sk_buff *skb);

#endif /* _NLAUDIO_I_H_ */
