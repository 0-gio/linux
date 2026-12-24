#ifndef _FASTPATH_WANTED
#define _FASTPATH_WANTED

#define PPTP_TCP_PORT           1723
#define PPP_ADDRESS_CONTROL     0xff03
/* gre header structure: -------------------------------------------- */
#include "ra_nat.h"

#define PPTP_GRE_PROTO  0x880B
#define PPTP_GRE_VER    0x1

#define PPTP_GRE_FLAG_C 0x80
#define PPTP_GRE_FLAG_R 0x40
#define PPTP_GRE_FLAG_K 0x20
#define PPTP_GRE_FLAG_S 0x10
#define PPTP_GRE_FLAG_A 0x80

#define PPTP_GRE_IS_C(f) ((f)&PPTP_GRE_FLAG_C)
#define PPTP_GRE_IS_R(f) ((f)&PPTP_GRE_FLAG_R)
#define PPTP_GRE_IS_K(f) ((f)&PPTP_GRE_FLAG_K)
#define PPTP_GRE_IS_S(f) ((f)&PPTP_GRE_FLAG_S)
#define PPTP_GRE_IS_A(f) ((f)&PPTP_GRE_FLAG_A)

/* 16 bytes GRE header */
struct pptp_gre_header {
    u8 flags;             /* bitfield */
    u8 ver;                       /* should be PPTP_GRE_VER (enhanced GRE) */
    u16 protocol;         /* should be PPTP_GRE_PROTO (ppp-encaps) */
    u16 payload;      /* size of ppp payload, not inc. gre header */
    u16 cid;          /* peer's call_id for this session */
    u32 seq;              /* sequence number.  Present if S==1 */
    u32 ack;              /* seq number of highest packet recieved by */
    /*  sender in this session */
} __packed;


struct hnat_pptp 
{
    uint32_t tx_seqno;
    uint32_t rx_seqno;
    uint32_t saddr;
    uint32_t daddr;
    uint16_t call_id;
    uint16_t call_id_udp;/*tcp udp with different ID*/
    uint16_t call_id_tcp;
    uint16_t tx_ip_id;
    uint8_t eth_header[ETH_HLEN];
    uint32_t key;/*MT7620:add key*/
};

/*L2TP*/
struct hnat_l2tp
{
    uint32_t daddr;                     /* DIP */
    uint32_t saddr;			    /* SIP */
    uint16_t tid;                     /* Tunnel ID */
    uint16_t sid;                     /* Session ID */
    uint16_t source;                  /* UDP source port */
    uint16_t dest;                    /* UDP dest port */
    uint8_t eth_header[ETH_HLEN];
};

struct l2tp_add_hdr
{
    uint16_t source; /* UDP */
    uint16_t dest;
    uint16_t len;
    uint16_t checksum;
    uint16_t type; /* L2TP */
    uint16_t tid;
    uint16_t sid;
};

struct hnat_l2tp_parse
{
    uint16_t ver;                   /* Packets Type */
    uint16_t length;                /* Length (Optional)*/
    uint16_t tid;                   /* Tunnel ID */
    uint16_t sid;                   /* Session ID */
};

struct ppp_hdr {
	uint16_t addr_ctrl;
	uint16_t protocol;
};

#define NUM_NP						6	/* Number of NPs. */
struct ppp_file {
	enum {
		INTERFACE=1, CHANNEL
	}		kind;
	struct sk_buff_head xq;		/* pppd transmit queue */
	struct sk_buff_head rq;		/* receive queue for pppd */
	wait_queue_head_t rwait;	/* for poll on reading /dev/ppp */
	atomic_t	refcnt;		/* # refs (incl /dev/ppp attached) */
	int		hdrlen;		/* space to leave for headers */
	int		index;		/* interface unit / channel number */
	int		dead;		/* unit/channel has been shut down */
};

struct ppp {
	struct ppp_file	file;		/* stuff for read/write/poll 0 */
	struct file	*owner;		/* file that owns this unit 48 */
	struct list_head channels;	/* list of attached channels 4c */
	int		n_channels;	/* how many channels are attached 54 */
	spinlock_t	rlock;		/* lock for receive side 58 */
	spinlock_t	wlock;		/* lock for transmit side 5c */
	int		mru;		/* max receive unit 60 */
	unsigned int	flags;		/* control bits 64 */
	unsigned int	xstate;		/* transmit state bits 68 */
	unsigned int	rstate;		/* receive state bits 6c */
	int		debug;		/* debug flags 70 */
	struct slcompress *vj;		/* state for VJ header compression */
	enum NPmode	npmode[NUM_NP];	/* what to do with each net proto 78 */
	struct sk_buff	*xmit_pending;	/* a packet ready to go out 88 */
	struct compressor *xcomp;	/* transmit packet compressor 8c */
	void		*xc_state;	/* its internal state 90 */
	struct compressor *rcomp;	/* receive decompressor 94 */
	void		*rc_state;	/* its internal state 98 */
	unsigned long	last_xmit;	/* jiffies when last pkt sent 9c */
	unsigned long	last_recv;	/* jiffies when last pkt rcvd a0 */
	struct net_device *dev;		/* network interface device a4 */
	int		closing;	/* is device closing down? a8 */
#ifdef CONFIG_PPP_MULTILINK
	int		nxchan;		/* next channel to send something on */
	u32		nxseq;		/* next sequence number to send */
	int		mrru;		/* MP: max reconst. receive unit */
	u32		nextseq;	/* MP: seq no of next packet */
	u32		minseq;		/* MP: min of most recent seqnos */
	struct sk_buff_head mrq;	/* MP: receive reconstruction queue */
#endif /* CONFIG_PPP_MULTILINK */
#ifdef CONFIG_PPP_FILTER
	struct sock_filter *pass_filter;	/* filter for packets to pass */
	struct sock_filter *active_filter;/* filter for pkts to reset idle */
	unsigned pass_len, active_len;
#endif /* CONFIG_PPP_FILTER */
	struct net	*ppp_net;	/* the net we belong to */
};

struct channel {
	struct ppp_file	file;		/* stuff for read/write/poll */
	struct list_head list;		/* link in all/new_channels list */
	struct ppp_channel *chan;	/* public channel data structure */
	struct rw_semaphore chan_sem;	/* protects `chan' during chan ioctl */
	spinlock_t	downl;		/* protects `chan', file.xq dequeue */
	struct ppp	*ppp;		/* ppp unit we're connected to */
	struct net	*chan_net;	/* the net channel belongs to */
	struct list_head clist;		/* link in list of channels per unit */
	rwlock_t	upl;		/* protects `ppp' */
#ifdef CONFIG_PPP_MULTILINK
	u8		avail;		/* flag used in multilink stuff */
	u8		had_frag;	/* >= 1 fragments have been sent */
	u32		lastseq;	/* MP: last sequence # received */
	int		speed;		/* speed of the corresponding ppp channel*/
#endif /* CONFIG_PPP_MULTILINK */
};


/* MT7621 2 GMAC*/
#ifdef CONFIG_GE_RGMII_INTERNAL_P4_AN
#define VLAN_LEN       0
#else
#define VLAN_LEN       4
#endif

int32_t	HnatPptpLan(struct sk_buff *skb);
int32_t HnatPptpWan(struct sk_buff *skb);
int32_t	HnatL2tpLan(struct sk_buff *skb);
int32_t	HnatL2tpWan(struct sk_buff *skb);
int32_t PktGenInitMod(void);
int32_t PptpToLanParseLayerInfo(struct sk_buff * skb,PktParseResult *PpeParseResult);
int32_t PptpToWanParseLayerInfo(struct sk_buff * skb,PktParseResult *PpeParseResult);
int32_t L2tpToWanParseLayerInfo(struct sk_buff * skb,PktParseResult *PpeParseResult);
void	pptp_l2tp_fdb_update(uint8_t protocol, uint32_t addr,uint32_t src_ip, uint32_t foe_hash_index);
int32_t SendHashPkt(struct sk_buff *pskb);
int32_t SendL2TPHashPkt(struct sk_buff *pskb);
int32_t	HnatPptpL2tpInit(void);
int32_t	HnatPptpL2tpClean(void);
int32_t PptpToLanRemoveHeader(struct sk_buff *skb);
int32_t L2tpToLanRemoveHeader(struct sk_buff *skb);

#endif
