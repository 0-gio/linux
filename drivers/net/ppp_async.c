/*
 * PPP async serial channel driver for Linux.
 *
 * Copyright 1999 Paul Mackerras.
 *
 *  This program is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU General Public License
 *  as published by the Free Software Foundation; either version
 *  2 of the License, or (at your option) any later version.
 *
 * This driver provides the encapsulation and framing for sending
 * and receiving PPP frames over async serial lines.  It relies on
 * the generic PPP layer to give it frames to send and to process
 * received frames.  It implements the PPP line discipline.
 *
 * Part of the code in this driver was inspired by the old async-only
 * PPP driver, written by Michael Callahan and Al Longyear, and
 * subsequently hacked by Paul Mackerras.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/skbuff.h>
#include <linux/tty.h>
#include <linux/netdevice.h>
#include <linux/poll.h>
#include <linux/crc-ccitt.h>
#include <linux/ppp_defs.h>
#include <linux/if_ppp.h>
#include <linux/ppp_channel.h>
#include <linux/spinlock.h>
#include <linux/init.h>
#include <linux/jiffies.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <asm/string.h>
// <<< by Masaru Terasawa  (2004-03-15)
#include <net/ip.h>
#include <net/protocol.h> // Appended by shatakeyama @ NTT-DATA-ITEC (2008/05/29)

#include <linux/ip.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/if_tunnel.h>
#include <linux/skbuff.h>

// { Appended by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
#include <net/route.h>
// } Appended by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05


#include <linux/version.h>

#if 0 //def	CONFIG_BUFFALO			//add on 2013.06.03 for BTS#105060
#include <osl.h>
#endif	//CONFIG_BUFFALO		//add on 2013.06.03 for BTS#105060

// >>>by Masaru Terasawa  (2004-03-15)
#define PPP_VERSION	"2.4.2"

#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 13:37)
#define OBUFSIZE	1500
#else
#define OBUFSIZE	256
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 13:37)

// add  malco -- gre queue sequence controll
#if 0
	#define d_printk printk
#else
	#define d_printk(args...) 
#endif
struct qchain;
struct qchain {
	u32              seq;
	struct sk_buff * skb;
	struct qchain  * priv;
	struct qchain  * next;
};
// 256seqジャンプで動作不良になる
/*
#define WRAPPED( curseq, lastseq) \
    ((((curseq) & 0xffffff00) == 0) && \
     (((lastseq) & 0xffffff00 ) == 0xffffff00))
*/
// new==lase .. 0  new>lase..1 new<last..-1
#define WRAPPED( newseq, lastseq ) \
        (((newseq) == (lastseq))             ? 0 : \
         ((newseq) > (lastseq))              ? 1 : \
         (((lastseq)-(newseq)) > 0x08000000) ? 1 : -1)

// cut
struct qchain * cut_chain( struct qchain **list, struct qchain* q )
{
	if(q->priv) 
		q->priv->next = q->next;
	else
		*list = q->next;
	if(q->next) 
		q->next->priv = q->priv;
	q->priv = q->next = NULL;
	return q;
}
// add
struct qchain * add_chain( struct qchain **list, struct qchain * priv, struct qchain * q )
{
	q->priv = priv;
	if(priv) {
		q->next    = priv->next;
		priv->next = q;
	} else {
		q->next    = *list;
		*list      = q;
	}
	if(q->next) {
		q->next->priv = q;
	}
	return q;
}
// insert
struct qchain * insert_chain( struct qchain **list,struct qchain * q) 
{
	struct qchain *priv;
	priv = *list;
	while(priv != NULL && priv->next != NULL) {
		if(WRAPPED(q->seq, priv->next->seq)==-1) {
			break;
		}
		priv = priv->next;
	}
	return add_chain( list, priv, q);
}
// done melco

/* Structure for storing local state. */
struct asyncppp {
	struct tty_struct *tty;
	unsigned int	flags;
	unsigned int	state;
	unsigned int	rbits;
	int		mru;
	spinlock_t	xmit_lock;
	spinlock_t	recv_lock;
	unsigned long	xmit_flags;
	u32		xaccm[8];
	u32		raccm;
	unsigned int	bytes_sent;
	unsigned int	bytes_rcvd;

	struct sk_buff	*tpkt;
	int		tpkt_pos;
	u16		tfcs;
	unsigned char	*optr;
	unsigned char	*olim;
	unsigned long	last_xmit;

	struct sk_buff	*rpkt;
	int		lcp_fcs;
	struct sk_buff_head rqueue;

	struct tasklet_struct tsk;

	atomic_t	refcnt;
	struct semaphore dead_sem;
	struct ppp_channel chan;	/* interface to generic ppp layer */
	unsigned char	obuf[OBUFSIZE];
// <<< by Masaru Terasawa  (2004-03-15)
	int sync_flags;
	struct pptp_call_id pcid;
	struct timer_list timer;
	u32 ack_sent;
//	u32 ack_recv;
	u32 seq_sent;
	u32 seq_recv;
	struct asyncppp	*pptp_next_ap;
	int callbackid;
	
// add by melco
	struct qchain* queue_buff;
	struct qchain* freeq;
	struct qchain* recvq;
	struct qchain* housekeep_recvq;
	spinlock_t	queue_lock;
	spinlock_t	encap_lock;
	int first;
// done by melco
	
// >>>by Masaru Terasawa  (2004-03-15)
};

/* Bit numbers in xmit_flags */
#define XMIT_WAKEUP	0
#define XMIT_FULL	1
#define XMIT_BUSY	2

/* State bits */
#define SC_TOSS		1
#define SC_ESCAPE	2
#define SC_PREV_ERROR	4

/* Bits in rbits */
#define SC_RCV_BITS	(SC_RCV_B7_1|SC_RCV_B7_0|SC_RCV_ODDP|SC_RCV_EVNP)

static int flag_time = HZ;
module_param(flag_time, int, 0);
MODULE_PARM_DESC(flag_time, "ppp_async: interval between flagged packets (in clock ticks)");
MODULE_LICENSE("GPL");
MODULE_ALIAS_LDISC(N_PPP);

/*
 * Prototypes.
 */
static int ppp_async_encode(struct asyncppp *ap);
static int ppp_async_send(struct ppp_channel *chan, struct sk_buff *skb);
static int ppp_async_push(struct asyncppp *ap);
static void ppp_async_flush_output(struct asyncppp *ap);
static void ppp_async_input(struct asyncppp *ap, const unsigned char *buf,
			    char *flags, int count);
static void ppp_sync_input(struct asyncppp *ap, const unsigned char *buf,
			    char *flags, int count);// by OONO Shinsuke
static int ppp_async_ioctl(struct ppp_channel *chan, unsigned int cmd,
			   unsigned long arg);
static void ppp_async_process(unsigned long arg);

static void async_lcp_peek(struct asyncppp *ap, unsigned char *data,
			   int len, int inbound);
static void send_gre_ack(unsigned long data);
static const struct ppp_channel_ops async_ops = {
	.start_xmit = ppp_async_send,
	.ioctl      = ppp_async_ioctl,
};

// <<< by Masaru Terasawa  (2004-03-25)

static inline void process_input_packet_sync(struct asyncppp *ap);

#ifdef CONFIG_PPTP_SERVER //{ use big hash table
#define PPTP_HASH_MASK 0x0ff
#define PPTP_HASH_SIZE (PPTP_HASH_MASK + 1)
#define PPTP_HASH_SHIFT 8
#define pptp_hash_fn(CALL_MGR_ID, DST_ADDR) ( ( (CALL_MGR_ID) ^ \
						((CALL_MGR_ID) >> (PPTP_HASH_SHIFT)) ^ \
						(DST_ADDR) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 2)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 3)) \
					      ) & PPTP_HASH_MASK \
					    )
#else //}{ // use samll hash table
#define PPTP_HASH_MASK 0x0f
#define PPTP_HASH_SIZE (PPTP_HASH_MASK + 1)
#define PPTP_HASH_SHIFT 4
#define pptp_hash_fn(CALL_MGR_ID, DST_ADDR) ( ( (CALL_MGR_ID) ^ \
						((CALL_MGR_ID) >> (PPTP_HASH_SHIFT)) ^ \
						((CALL_MGR_ID) >> (PPTP_HASH_SHIFT * 2)) ^ \
						((CALL_MGR_ID) >> (PPTP_HASH_SHIFT * 3)) ^ \
						(DST_ADDR) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 2)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 3)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 4)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 5)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 6)) ^ \
						((DST_ADDR) >> (PPTP_HASH_SHIFT * 7)) \
					       ) & PPTP_HASH_MASK \
					     )
#endif //}

spinlock_t pptp_hash_lock = SPIN_LOCK_UNLOCKED;
struct asyncppp *pptp_hash[PPTP_HASH_SIZE];

//called me from inside of ppp_async_init()
static void init_pptp_hash(void)
{
	spin_lock_bh(&pptp_hash_lock);
	int i;
	for(i = 0; i < PPTP_HASH_SIZE; i++){
		pptp_hash[i] = 0;
	}
	spin_unlock_bh(&pptp_hash_lock);
}

//called me from inside of ppp_async_cleanup()
static void cleanup_pptp_hash(void)
{
	spin_lock_bh(&pptp_hash_lock);
	int i;
	for(i = 0; i < PPTP_HASH_SIZE; i++){
		struct asyncppp * ap;
		struct asyncppp * ap_next;
		for(ap = pptp_hash[i]; ap; ap = ap_next){
			ap_next = ap->pptp_next_ap;
			ap->pptp_next_ap = 0;
			if(ap->pcid.call_id){
				printk("ERROR! May be, forget disconnection of pptp_gre_call_id\n");//ERROR
			}
		}
		pptp_hash[i] = 0;
	}
	spin_unlock_bh(&pptp_hash_lock);
}

//called me when connect socket and set ap->pptp_call_mgr_id, You must
//set ap->pptp_call_mgr_id before call me!
static void regist_asyncppp_to_pptp_hash(struct asyncppp * ap)
// input : ap->pptp_call_mgr_id
// output: ap->pptp_next_ap
{
	int hash_key;
	spin_lock_bh(&pptp_hash_lock);
	hash_key = pptp_hash_fn(ap->pcid.call_id, ap->pcid.dst_ipaddr);
	ap->pptp_next_ap = pptp_hash[hash_key];
	pptp_hash[hash_key] = ap;
	spin_unlock_bh(&pptp_hash_lock);
}

// called me when you search asyncppp from pptp_call_mgr_id in GER-header
static struct asyncppp * find_asyncppp_from_pptp_hash(unsigned int pptp_gre_call_id, u32 pptp_server_addr)
{
	int hash_key;
	struct asyncppp * ap;
	spin_lock_bh(&pptp_hash_lock);
	hash_key = pptp_hash_fn(pptp_gre_call_id, pptp_server_addr);
	for(ap = pptp_hash[hash_key]; ap; ap = ap->pptp_next_ap){
		if(ap->pcid.call_id == pptp_gre_call_id && ap->pcid.dst_ipaddr == pptp_server_addr){
			break;
		}
	}
	spin_unlock_bh(&pptp_hash_lock);
	return ap;
}

// called me when dis-connect(= close) socket, You must clear
// returned_asyncppp->pptp_call_mgr_id
static struct asyncppp * unregist_asyncppp_from_pptp_hash(unsigned int pptp_gre_call_id, u32 pptp_server_addr)
// output: returned_asyncppp->pptp_next_ap, zero cleared !
{
	int hash_key;
	struct asyncppp * returned_asyncppp = 0;
	struct asyncppp ** app;
	spin_lock_bh(&pptp_hash_lock);
	hash_key = pptp_hash_fn(pptp_gre_call_id, pptp_server_addr);
	for(app = &(pptp_hash[hash_key]); *app; app = &((*app)->pptp_next_ap)){
		if((*app)->pcid.call_id == pptp_gre_call_id && (*app)->pcid.dst_ipaddr == pptp_server_addr){
			returned_asyncppp = *app;
			*app = returned_asyncppp->pptp_next_ap;
			returned_asyncppp->pptp_next_ap = 0;
			break;
		}
	}
	spin_unlock_bh(&pptp_hash_lock);
	return returned_asyncppp;
}

// >>> by Masaru Terasawa  (2004-03-25)


/*
 * Routines implementing the PPP line discipline.
 */

static DEFINE_RWLOCK(disc_data_lock);

static struct asyncppp *ap_get(struct tty_struct *tty)
{
	struct asyncppp *ap;

	read_lock(&disc_data_lock);
	ap = tty->disc_data;
	if (ap != NULL)
		atomic_inc(&ap->refcnt);
	read_unlock(&disc_data_lock);
	return ap;
}

static void ap_put(struct asyncppp *ap)
{
	if (atomic_dec_and_test(&ap->refcnt))
		up(&ap->dead_sem);
}

/*
 * Called when a tty is put into PPP line discipline. Called in process
 * context.
 */
static int
ppp_asynctty_open(struct tty_struct *tty)
{
	struct asyncppp *ap;
	int err;
	int speed;

	if (tty->ops->write == NULL)
		return -EOPNOTSUPP;

	err = -ENOMEM;
	ap = kzalloc(sizeof(*ap), GFP_KERNEL);
	if (!ap)
		goto out;

	/* initialize the asyncppp structure */
	ap->tty = tty;
	ap->mru = PPP_MRU;
	spin_lock_init(&ap->xmit_lock);
	spin_lock_init(&ap->recv_lock);
	ap->xaccm[0] = ~0U;
	ap->xaccm[3] = 0x60000000U;
	ap->raccm = ~0U;
	ap->optr = ap->obuf;
	ap->olim = ap->obuf;
	ap->lcp_fcs = -1;
	ap->seq_sent = 1;
	skb_queue_head_init(&ap->rqueue);
	tasklet_init(&ap->tsk, ppp_async_process, (unsigned long) ap);

	atomic_set(&ap->refcnt, 1);
	init_MUTEX_LOCKED(&ap->dead_sem);

	ap->chan.private = ap;
	ap->chan.ops = &async_ops;
	ap->chan.mtu = PPP_MRU;
	speed = tty_get_baud_rate(tty);
	ap->chan.speed = speed;
	// add by melco
	{
		int i;
		#define MAX_QUEUE 100
		ap->freeq = NULL;
		if(ap->queue_buff = kmalloc(sizeof(struct qchain) * MAX_QUEUE, GFP_KERNEL)) {
			memset(ap->queue_buff, 0, sizeof(struct qchain) * MAX_QUEUE);
			for(i=0;i<MAX_QUEUE;++i) {
				add_chain(&(ap->freeq), ap->freeq, &(ap->queue_buff[i]));
			}
		}
	}
	spin_lock_init(&ap->queue_lock);
	ap->recvq           = NULL;
	ap->housekeep_recvq = NULL;
	ap->first        = 1;
	spin_lock_init(&ap->encap_lock);
	// done by melco
	err = ppp_register_channel(&ap->chan);
	if (err)
		goto out_free;

	tty->disc_data = ap;
	tty->receive_room = 65536;
	return 0;

 out_free:
	if(ap && ap->queue_buff) kfree(ap->queue_buff);
	kfree(ap);
 out:
	return err;
}

/*
 * Called when the tty is put into another line discipline
 * or it hangs up.  We have to wait for any cpu currently
 * executing in any of the other ppp_asynctty_* routines to
 * finish before we can call ppp_unregister_channel and free
 * the asyncppp struct.  This routine must be called from
 * process context, not interrupt or softirq context.
 */
static void
ppp_asynctty_close(struct tty_struct *tty)
{
	struct asyncppp *ap;

	write_lock_irq(&disc_data_lock);
	ap = tty->disc_data;
	tty->disc_data = NULL;
	write_unlock_irq(&disc_data_lock);
	if (!ap)
		return;

	/*
	 * We have now ensured that nobody can start using ap from now
	 * on, but we have to wait for all existing users to finish.
	 * Note that ppp_unregister_channel ensures that no calls to
	 * our channel ops (i.e. ppp_async_send/ioctl) are in progress
	 * by the time it returns.
	 */
	if (!atomic_dec_and_test(&ap->refcnt))
		down(&ap->dead_sem);
	tasklet_kill(&ap->tsk);

// <<< by Masaru Terasawa  (2004-03-25)
	del_timer(&ap->timer);
	if(unregist_asyncppp_from_pptp_hash(ap->pcid.call_id, ap->pcid.dst_ipaddr)) {
		if(ap->callbackid > 0) {
			printk( "#### kill process %X ####\n", ap->callbackid );
			kill_proc_info(SIGTERM, 0, ap->callbackid);
		}
	}
// >>> by Masaru Terasawa  (2004-03-25)
	ppp_unregister_channel(&ap->chan);
	kfree_skb(ap->rpkt);
	skb_queue_purge(&ap->rqueue);
	kfree_skb(ap->tpkt);
	if(ap && ap->queue_buff) {
		ap->freeq = NULL;
		ap->recvq = NULL;
		kfree(ap->queue_buff);
		ap->queue_buff = NULL;
	}
	kfree(ap);
}

/*
 * Called on tty hangup in process context.
 *
 * Wait for I/O to driver to complete and unregister PPP channel.
 * This is already done by the close routine, so just call that.
 */
static int ppp_asynctty_hangup(struct tty_struct *tty)
{
	ppp_asynctty_close(tty);
	return 0;
}

/*
 * Read does nothing - no data is ever available this way.
 * Pppd reads and writes packets via /dev/ppp instead.
 */
static ssize_t
ppp_asynctty_read(struct tty_struct *tty, struct file *file,
		  unsigned char __user *buf, size_t count)
{
	return -EAGAIN;
}

/*
 * Write on the tty does nothing, the packets all come in
 * from the ppp generic stuff.
 */
static ssize_t
ppp_asynctty_write(struct tty_struct *tty, struct file *file,
		   const unsigned char *buf, size_t count)
{
	return -EAGAIN;
}

/*
 * Called in process context only. May be re-entered by multiple
 * ioctl calling threads.
 */

static int
ppp_asynctty_ioctl(struct tty_struct *tty, struct file *file,
		   unsigned int cmd, unsigned long arg)
{
	struct asyncppp *ap = ap_get(tty);
	struct pptp_call_id pcid;
	int err, val;
	int __user *p = (int __user *)arg;

	if (!ap)
		return -ENXIO;
	err = -EFAULT;
	switch (cmd) {
	case PPPIOCGCHAN:
		err = -EFAULT;
		if (put_user(ppp_channel_index(&ap->chan), p))
			break;
		err = 0;
		break;

	case PPPIOCGUNIT:
		err = -EFAULT;
		if (put_user(ppp_unit_number(&ap->chan), p))
			break;
		err = 0;
		break;

	case TCFLSH:
		/* flush our buffers and the serial port's buffer */
		if (arg == TCIOFLUSH || arg == TCOFLUSH)
			ppp_async_flush_output(ap);
		err = tty_perform_flush(tty, arg);
		break;

	case FIONREAD:
		val = 0;
		if (put_user(val, p))
			break;
		err = 0;
		break;
// <<< by Masaru Terasawa  (2004-03-15)
	case PPPIOSIGACK:
		//printk("ioctl PPPIOSIGACK enter\n");
		
		
		err = 0;
		break;
	case PPPIOCALLID:
		printk("ioctl PPPIOCALLID enter\n");
		//if (get_user(ap->pcid, (struct pptp_call_id *) arg)){
		//printk("arg address : %02x\n", arg);
		if (copy_from_user(&pcid, (struct pptp_call_id *) arg, sizeof(pcid))){
			printk("faild get_user()\n");
			break;
		}
		ap->sync_flags = 1;
		ap->pcid.peer_call_id = pcid.peer_call_id;
		ap->pcid.call_id = pcid.call_id;
		ap->pcid.src_ipaddr = pcid.src_ipaddr;
		ap->pcid.dst_ipaddr = pcid.dst_ipaddr;
		printk("my_call_id : %02x\n", ap->pcid.call_id);
		printk("peer_call_id : %02x\n", ap->pcid.peer_call_id);
		printk("src_ipaddr : %02x\n", ap->pcid.src_ipaddr);
		printk("dst_ipaddr : %02x\n", ap->pcid.dst_ipaddr);
//kernel timer set
		init_timer(&ap->timer);
		ap->timer.expires = jiffies + (HZ >> 2);
		ap->timer.data = (unsigned long)ap;
		ap->timer.function = &send_gre_ack;

		regist_asyncppp_to_pptp_hash(ap);
		add_timer(&ap->timer);
		err = 0;
		break;

	case PPPIOSCBPID:
		printk("ioctl PPPIOSCBPID enter\n");
		val = 0;
		if (copy_from_user(&val, (int *) arg, sizeof(val))){
			printk("faild get_user()\n");
			break;
		}
		ap->callbackid = val;
		printk("get_pid : %02x\n", val);
		err = 0;
		break;

// >>>by Masaru Terasawa  (2004-03-15)

	default:
		/* Try the various mode ioctls */
		err = tty_mode_ioctl(tty, file, cmd, arg);
	}

	ap_put(ap);
	return err;
}

/* No kernel lock - fine */
static unsigned int
ppp_asynctty_poll(struct tty_struct *tty, struct file *file, poll_table *wait)
{
	return 0;
}

/* May sleep, don't call from interrupt level or with interrupts disabled */
static void
ppp_asynctty_receive(struct tty_struct *tty, const unsigned char *buf,
		  char *cflags, int count)
{
	struct asyncppp *ap = ap_get(tty);
	unsigned long flags;

	if (!ap)
		return;
	spin_lock_irqsave(&ap->recv_lock, flags);
	// { <<< by OONO Shinsuke
	if(ap->sync_flags){
		//printk(KERN_INFO "OONO ppp_asynctty_receive: SC_SYNC flags %p count %d\n", flags, count);//OONO 2004-03-01-1116
		ppp_sync_input(ap, buf, flags, count);
	}else{
		//printk(KERN_INFO "OONO ppp_asynctty_receive: NO SC_SYNC flags %p count %d\n", flags, count);//OONO 2004-03-01-1116
	ppp_async_input(ap, buf, cflags, count);
	}
	// } >>> by OONO Shinsuke
	spin_unlock_irqrestore(&ap->recv_lock, flags);
	if (!skb_queue_empty(&ap->rqueue))
		tasklet_schedule(&ap->tsk);
	ap_put(ap);
	tty_unthrottle(tty);
}

static void
ppp_asynctty_wakeup(struct tty_struct *tty)
{
	struct asyncppp *ap = ap_get(tty);

	clear_bit(TTY_DO_WRITE_WAKEUP, &tty->flags);
	if (!ap)
		return;
	set_bit(XMIT_WAKEUP, &ap->xmit_flags);
	tasklet_schedule(&ap->tsk);
	ap_put(ap);
}

static struct tty_ldisc_ops ppp_ldisc = {
	.owner  = THIS_MODULE,
	.magic	= TTY_LDISC_MAGIC,
	.name	= "ppp",
	.open	= ppp_asynctty_open,
	.close	= ppp_asynctty_close,
	.hangup	= ppp_asynctty_hangup,
	.read	= ppp_asynctty_read,
	.write	= ppp_asynctty_write,
	.ioctl	= ppp_asynctty_ioctl,
	.poll	= ppp_asynctty_poll,
	.receive_buf = ppp_asynctty_receive,
	.write_wakeup = ppp_asynctty_wakeup,
};



/*
 * The following routines provide the PPP channel interface.
 */
static int
ppp_async_ioctl(struct ppp_channel *chan, unsigned int cmd, unsigned long arg)
{
	struct asyncppp *ap = chan->private;
	struct pptp_call_id pcid;
	void __user *argp = (void __user *)arg;
	int __user *p = argp;
	int err, val;
	u32 accm[8];

	err = -EFAULT;
	switch (cmd) {
	case PPPIOCGFLAGS:
		val = ap->flags | ap->rbits;
		if (put_user(val, p))
			break;
		err = 0;
		break;
	case PPPIOCSFLAGS:
		if (get_user(val, p))
			break;
		ap->flags = val & ~SC_RCV_BITS;
		// { <<< by OONO Shinsuke
		if(ap->sync_flags){
			//printk(KERN_INFO "OONO ppp_async_ioctl: set SC_SYNC val:0x%x\n", val);//OONO 2004-03-01-1116
		}else{
			//printk(KERN_INFO "OONO ppp_async_ioctl: clear SC_SYNC val:0x%x\n", val);//OONO 2004-03-01-1116
		}
		// } >>> by OONO Shinsuke
		spin_lock_irq(&ap->recv_lock);
		ap->rbits = val & SC_RCV_BITS;
		spin_unlock_irq(&ap->recv_lock);
		err = 0;
		break;

	case PPPIOCGASYNCMAP:
		if (put_user(ap->xaccm[0], (u32 __user *)argp))
			break;
		err = 0;
		break;
	case PPPIOCSASYNCMAP:
		if (get_user(ap->xaccm[0], (u32 __user *)argp))
			break;
		err = 0;
		break;

	case PPPIOCGRASYNCMAP:
		if (put_user(ap->raccm, (u32 __user *)argp))
			break;
		err = 0;
		break;
	case PPPIOCSRASYNCMAP:
		if (get_user(ap->raccm, (u32 __user *)argp))
			break;
		err = 0;
		break;

	case PPPIOCGXASYNCMAP:
		if (copy_to_user(argp, ap->xaccm, sizeof(ap->xaccm)))
			break;
		err = 0;
		break;
	case PPPIOCSXASYNCMAP:
		if (copy_from_user(accm, argp, sizeof(accm)))
			break;
		accm[2] &= ~0x40000000U;	/* can't escape 0x5e */
		accm[3] |= 0x60000000U;		/* must escape 0x7d, 0x7e */
		memcpy(ap->xaccm, accm, sizeof(ap->xaccm));
		err = 0;
		break;

	case PPPIOCGMRU:
		if (put_user(ap->mru, p))
			break;
		err = 0;
		break;
	case PPPIOCSMRU:
		if (get_user(val, p))
			break;
		if (val < PPP_MRU)
			val = PPP_MRU;
		ap->mru = val;
		err = 0;
		break;
// <<< by Masaru Terasawa  (2004-03-15)
	case PPPIOSIGACK:
		//printk("ioctl PPPIOSIGACK enter\n");
		err = 0;
		break;
	case PPPIOCALLID:
		printk("ioctl PPPIOCALLID enter\n");
		//if (get_user(ap->pcid, (struct pptp_call_id *) arg)){
		//printk("arg address : %02x\n", arg);
		if (copy_from_user(&pcid, (struct pptp_call_id *) arg, sizeof(pcid))){
			printk("faild get_user()\n");
			break;
		}
		ap->sync_flags = 1;
		ap->pcid.peer_call_id = pcid.peer_call_id;
		ap->pcid.call_id = pcid.call_id;
		ap->pcid.src_ipaddr = pcid.src_ipaddr;
		ap->pcid.dst_ipaddr = pcid.dst_ipaddr;
		printk("my_call_id : %02x\n", ap->pcid.call_id);
		printk("peer_call_id : %02x\n", ap->pcid.peer_call_id);
		printk("src_ipaddr : %02x\n", ap->pcid.src_ipaddr);
		printk("dst_ipaddr : %02x\n", ap->pcid.dst_ipaddr);
//kernel timer set
		init_timer(&ap->timer);
		ap->timer.expires = jiffies + (HZ >> 2);
		ap->timer.data = (unsigned long)ap;
		ap->timer.function = &send_gre_ack;

		regist_asyncppp_to_pptp_hash(ap);
		add_timer(&ap->timer);
		err = 0;
		break;
// >>>by Masaru Terasawa  (2004-03-15)
	default:
		err = -ENOTTY;
	}

	return err;
}

/*
 * This is called at softirq level to deliver received packets
 * to the ppp_generic code, and to tell the ppp_generic code
 * if we can accept more output now.
 */
static void ppp_async_process(unsigned long arg)
{
	struct asyncppp *ap = (struct asyncppp *) arg;
	struct sk_buff *skb;

	/* process received packets */
	while ((skb = skb_dequeue(&ap->rqueue)) != NULL) {
		if (skb->cb[0])
			ppp_input_error(&ap->chan, 0);
		ppp_input(&ap->chan, skb);
	}

	/* try to push more stuff out */
	if (test_bit(XMIT_WAKEUP, &ap->xmit_flags) && ppp_async_push(ap))
		ppp_output_wakeup(&ap->chan);
}

/*
 * Procedures for encapsulation and framing.
 */

/*
 * Procedure to encode the data for async serial transmission.
 * Does octet stuffing (escaping), puts the address/control bytes
 * on if A/C compression is disabled, and does protocol compression.
 * Assumes ap->tpkt != 0 on entry.
 * Returns 1 if we finished the current frame, 0 otherwise.
 */

#define PUT_BYTE(ap, buf, c, islcp)	do {		\
	if ((islcp && c < 0x20) || (ap->xaccm[c >> 5] & (1 << (c & 0x1f)))) {\
		*buf++ = PPP_ESCAPE;			\
		*buf++ = c ^ 0x20;			\
	} else						\
		*buf++ = c;				\
} while (0)

static int
ppp_async_encode(struct asyncppp *ap)
{
	int fcs, i, count, c, proto;
	unsigned char *buf, *buflim;
	unsigned char *data;
	int islcp;

	buf = ap->obuf;
	ap->olim = buf;
	ap->optr = buf;
	i = ap->tpkt_pos;
	data = ap->tpkt->data;
	count = ap->tpkt->len;
	fcs = ap->tfcs;
	proto = (data[0] << 8) + data[1];

	/*
	 * LCP packets with code values between 1 (configure-reqest)
	 * and 7 (code-reject) must be sent as though no options
	 * had been negotiated.
	 */
	islcp = proto == PPP_LCP && 1 <= data[2] && data[2] <= 7;

	if (i == 0) {
		if (islcp)
			async_lcp_peek(ap, data, count, 0);

		/*
		 * Start of a new packet - insert the leading FLAG
		 * character if necessary.
		 */
		if (islcp || flag_time == 0 ||
		    time_after_eq(jiffies, ap->last_xmit + flag_time))
			*buf++ = PPP_FLAG;
		ap->last_xmit = jiffies;
		fcs = PPP_INITFCS;

		/*
		 * Put in the address/control bytes if necessary
		 */
		if ((ap->flags & SC_COMP_AC) == 0 || islcp) {
			PUT_BYTE(ap, buf, 0xff, islcp);
			fcs = PPP_FCS(fcs, 0xff);
			PUT_BYTE(ap, buf, 0x03, islcp);
			fcs = PPP_FCS(fcs, 0x03);
		}
	}

	/*
	 * Once we put in the last byte, we need to put in the FCS
	 * and closing flag, so make sure there is at least 7 bytes
	 * of free space in the output buffer.
	 */
	buflim = ap->obuf + OBUFSIZE - 6;
	while (i < count && buf < buflim) {
		c = data[i++];
		if (i == 1 && c == 0 && (ap->flags & SC_COMP_PROT))
			continue;	/* compress protocol field */
		fcs = PPP_FCS(fcs, c);
		PUT_BYTE(ap, buf, c, islcp);
	}

	if (i < count) {
		/*
		 * Remember where we are up to in this packet.
		 */
		ap->olim = buf;
		ap->tpkt_pos = i;
		ap->tfcs = fcs;
		return 0;
	}

	/*
	 * We have finished the packet.  Add the FCS and flag.
	 */
	fcs = ~fcs;
	c = fcs & 0xff;
	PUT_BYTE(ap, buf, c, islcp);
	c = (fcs >> 8) & 0xff;
	PUT_BYTE(ap, buf, c, islcp);
	*buf++ = PPP_FLAG;
	ap->olim = buf;

	kfree_skb(ap->tpkt);
	ap->tpkt = NULL;
	return 1;
}
// { <<< by OONO Shinsuke
#define PUT_BYTE_SYNC(ap, buf, c, islcp)	do {	\
		*buf++ = c;				\
} while (0)

static int
ppp_async_encode_sync(struct asyncppp *ap)
{
	int fcs, i, count, c, proto;
	unsigned char *buf, *buflim;
	unsigned char *data;
	int islcp;
#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 13:37)
	int iAddlen = 0;
	unsigned char *pFrameBoundary = 0;
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 13:37)

	buf = ap->obuf;
	ap->olim = buf;
	ap->optr = buf;
	i = ap->tpkt_pos;
	data = ap->tpkt->data;
	count = ap->tpkt->len;
	fcs = ap->tfcs;
	proto = (data[0] << 8) + data[1];

	/*
	 * LCP packets with code values between 1 (configure-reqest)
	 * and 7 (code-reject) must be sent as though no options
	 * had been negotiated.
	 */
	islcp = proto == PPP_LCP && 1 <= data[2] && data[2] <= 7;

	if (i == 0) {
#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 13:37)
		pFrameBoundary = buf;
		buf += 2;
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 13:37)
		if (islcp)
			async_lcp_peek(ap, data, count, 0);

		/*
		 * Start of a new packet - insert the leading FLAG
		 * character if necessary.
		 */
		//if (islcp || flag_time == 0
		//   || jiffies - ap->last_xmit >= flag_time)
		//	*buf++ = PPP_FLAG;
		ap->last_xmit = jiffies;
		//fcs = PPP_INITFCS;

		/*
		 * Put in the address/control bytes if necessary
		 */
		if ((ap->flags & SC_COMP_AC) == 0 || islcp) {
			PUT_BYTE_SYNC(ap, buf, 0xff, islcp);
			//fcs = PPP_FCS(fcs, 0xff);
			PUT_BYTE_SYNC(ap, buf, 0x03, islcp);
			//fcs = PPP_FCS(fcs, 0x03);
#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 09:00)
			iAddlen = 2;
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 09:00)
		}
	}

	/*
	 * Once we put in the last byte, we need to put in the FCS
	 * and closing flag, so make sure there is at least 7 bytes
	 * of free space in the output buffer.
	 */
	buflim = ap->obuf + OBUFSIZE - 6;
	while (i < count && buf < buflim) {
		c = data[i++];
		if (i == 1 && c == 0 && (ap->flags & SC_COMP_PROT))
#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 15:15)
		{
			--iAddlen;
			continue;	/* compress protocol field */
		}
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 15:15)
		//fcs = PPP_FCS(fcs, c);
		PUT_BYTE_SYNC(ap, buf, c, islcp);
	}

#if 1 // probe the frame boundary // <<< by OONO Shinsuke  (2004-03-03 13:37)
	if(pFrameBoundary){
		*pFrameBoundary++ = ((count + iAddlen) >> 8) & 0xff;
		*pFrameBoundary++ = ((count + iAddlen)) & 0xff;
	}
#endif // probe the frame boundary // >>>by OONO Shinsuke  (2004-03-03 13:37)

	if (i < count) {
		/*
		 * Remember where we are up to in this packet.
		 */
		ap->olim = buf;
		ap->tpkt_pos = i;
		ap->tfcs = fcs;
		return 0;
	}

	/*
	 * We have finished the packet.  Add the FCS and flag.
	 */
	//fcs = ~fcs;
	//c = fcs & 0xff;
	//PUT_BYTE(ap, buf, c, islcp);
	//c = (fcs >> 8) & 0xff;
	//PUT_BYTE(ap, buf, c, islcp);
	//*buf++ = PPP_FLAG;
	ap->olim = buf;
	
	//printk(KERN_INFO "Before kfree_skb() Packet Length ap->tpkt->len = %d \n",ap->tpkt->len); //shatake 2004-0303
	kfree_skb(ap->tpkt);
	//printk(KERN_INFO "After kfree_skb() Packet Length ap->tpkt->len = %d \n",ap->tpkt->len); //shatake 2004-0303

	ap->tpkt = 0;
	return 1;
}
// } >>> by OONO Shinsuke
// <<< by Masaru Terasawa  (2004-03-15)
struct pptp_gre_header {
	u16 flags;		/* bitfield */
	u16 protocol;		/* should be PPTP_GRE_PROTO (ppp-encaps) */
	u16 payload_len;	/* size of ppp payload, not inc. gre header */
	u16 call_id;		/* peer's call_id for this session */
	u32 seq;		/* sequence number.  Present if S==1 */
	u32 ack;		/* seq number of highest packet recieved by */
  				/*  sender in this session */
};
//static u32 ack_sent, ack_recv = 0;
//static u32 seq_sent, seq_recv = 0;
#define GRE_ACK	__constant_htons(0x0080)
#define PPTP_GRE_PROTO  0x880B
#define PPTP_GRE_VER    0x1
static int s_id = 0;

/* Need this wrapper because NF_HOOK takes the function address */
static inline int do_ip_send(struct sk_buff *skb)
{
//	return ip_send(skb);
	return dst_output(skb); // Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
}

int encaps_gre (struct sk_buff *skb, struct asyncppp *ap)
{
	struct sock *sk = skb->sk;
	struct pptp_gre_header header;
	struct pptp_gre_header *hr;
	struct rtable *rt;
	struct iphdr *iph;
	int head_room = 0;
	//static u_int32_t seq = 1; /* first sequence number sent must be 1 */
	unsigned int gre_header_len;
	unsigned short pptp_gre_call_id = ap->pcid.peer_call_id;
	unsigned int len;

	int iAddlen = 0;
	int i, count, proto;
	unsigned char *data;
	int islcp;

//	printk("encap_gre skb->len=%d\n", skb->len);
//printk("send jiffies = %ld\n", jiffies);

	i = ap->tpkt_pos;
	data = skb->data;
	count = skb->len;
	proto = (data[0] << 8) + data[1];
/*
 if(count > 1000) {
	char bi[64],ch[32];
	int j,bil,chl;
	
	bil = chl = 0;
	for(j=0;j<count;j++) {
		bil += sprintf( &(bi[bil]), "%02X", (unsigned char)(data[j]));
		chl += sprintf( &(ch[chl]), "%c", (data[j] >= 32 && data[j] <= 126) ? data[j] : '.');
		if(j % 16 == 15) {
			printk("%s %s\n", bi, ch);
			bil = chl = 0;
		}
	}
 }
*/

	islcp = proto == PPP_LCP && 1 <= data[2] && data[2] <= 7;

	if (i == 0) {
		//printk("enter if (i == 0) {\n");
		if (islcp){
			//printk("async_lcp_peek\n");
			async_lcp_peek(ap, data, count, 0);
		}
		if ((ap->flags & SC_COMP_AC) == 0 || islcp) {
			//printk("if ((ap->flags & SC_COMP_AC) == 0 || islcp) {\n");
			iAddlen = 2;
		}

	}

//	{ Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
	//if ( ip_route_output(&rt, __constant_htonl(0x0a051419), __constant_htonl(0x0a05147e), 0, 0) ){
	//if ( ip_route_output(&rt, ap->pcid.dst_ipaddr, ap->pcid.src_ipaddr, 0, 0) ){
		//printk("if ( ip_route_output(\n");
	struct flowi fl;
	memset(&fl, 0, sizeof(fl));
	fl.fl4_dst = ap->pcid.dst_ipaddr;
	fl.fl4_src = ap->pcid.src_ipaddr;
	fl.proto = IPPROTO_GRE;
	
	if (ip_route_output_key( sock_net(sk), &rt, &fl)) { // Modified by L.Mizoguchi @ NTT-Data-Solfis (2011/01/05)
		printk("if ( ip_route_output_key(\n");
//	} Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
		//skb_unlink(skb);
		kfree_skb(skb);
		return -1;
	}

	if(rt == NULL){
		printk("if(rt == NULL){\n");
		//skb_unlink(skb);
		kfree_skb(skb);
		return -1;
	}

	dst_release( skb_dst(skb) );      // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	skb_dst_set( skb, &(rt->dst) ); // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05 // Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15
	len = skb->len;

	/* package this up in a GRE shell. */
	header.flags = GRE_KEY;
	header.flags |= __constant_htons(PPTP_GRE_VER);
	header.protocol = __constant_htons(PPTP_GRE_PROTO);
	header.payload_len = __constant_htons(len + iAddlen);
	header.call_id = __constant_htons(pptp_gre_call_id);
	//printk("pass header.call_id\n");
	
	/* special case ACK with no payload */
	//if (skb == NULL) {
	//	if (ap->ack_sent != ap->seq_recv) {
	//		header.flags |= GRE_ACK;
	//		header.payload_len = __constant_htons(0);
			/* ack is in odd place because S == 0 */
	//		header.seq = __constant_htonl(ap->seq_recv);
	//		ap->ack_sent = ap->seq_recv;
	//		skb = dev_alloc_skb(sizeof(header) - sizeof(header.ack));
	//		memcpy(skb_put(skb, sizeof(header) - sizeof(header.ack)), &header, sizeof(header) - sizeof(header.ack));
	//		return 0;
	//	} else return 0; /* we don't need to send ACK */
	//} /* explicit brace to avoid ambiguous `else' warning */
	/* send packet with payload */
	
	header.flags |= GRE_SEQ;
	header.seq    = __constant_htonl(ap->seq_sent);
	ap->seq_sent++;

//	printk("encaps_gre() ap->ack_sent : %d, ap->seq_recv : %d\n", ap->ack_sent, ap->seq_recv);

	if (ap->ack_sent != ap->seq_recv) { /* send ack with this message */
        	header.flags |= GRE_ACK;
        	header.ack  = __constant_htonl(ap->seq_recv);
        	ap->ack_sent = ap->seq_recv;
        	gre_header_len = sizeof(header);
    	} else { /* don't send ack */
        	gre_header_len = sizeof(header) - sizeof(header.ack);
    	}
	
	//head_room = sizeof(struct iphdr) + gre_header_len + ((skb->dst->dev->hard_header_len + 15)&~15);
	head_room = iAddlen + sizeof(struct iphdr) + gre_header_len + 22;
/*
        printk("ip skb->data %p\n", skb->data);
	{	int i;
		char *p;
		for (i = 0, p = skb->data; i < skb->len; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
	printk("skb->nh.iph %p\n", skb->nh.iph);
	{	int i;
		char *p;
		for (i = 0, p = skb->nh.iph; i < 20; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
*/
	/* copy payload into buffer */
	/*
	if (skb_headroom(skb) < head_room) {
		struct sk_buff *skb2 = skb_realloc_headroom(skb, head_room);
		//printk("skb_realloc_headroom\n");
		//skb_unlink(skb);
		kfree_skb(skb);
		skb = skb2;
		if (skb == NULL)
			return -ENOBUFS;
		if (sk)
			skb_set_owner_w(skb, sk);
	}
	*/
	if (skb_headroom(skb) < head_room || skb_cloned(skb) || skb_shared(skb)) {
		struct sk_buff *new_skb = skb_realloc_headroom(skb, head_room);
		if (!new_skb) {
			ip_rt_put(rt);
			kfree_skb(skb);
printk("fail: realloc in gre_encap\n");
			return -ENOBUFS;
		}
		if (skb->sk)
			skb_set_owner_w(new_skb, skb->sk);
		kfree_skb(skb);
		skb = new_skb;
	}

	if(iAddlen > 0){
		unsigned char *adress_control;
		//printk("if(iAddlen > 0){\n");
		adress_control = skb_push(skb, iAddlen);
		adress_control[0] = 0xff;//adress
		adress_control[1] = 0x03;//control
		
	}

	hr = (struct pptp_gre_header *)skb_push(skb, gre_header_len);
	memcpy(hr, &header, gre_header_len);

	//printk("ppp_async.c dst ip : %0x\n", rt->rt_dst);
	//printk("ppp_async.c src ip : %0x\n", rt->rt_src);
	
	iph=(struct iphdr *)skb_push(skb,sizeof(struct iphdr));
	iph->version		=	4;
	iph->ihl			=	sizeof(struct iphdr) >> 2;
	iph->frag_off 		=	0;
	iph->protocol		=	IPPROTO_GRE;
	iph->tos			=	0;
	iph->daddr    		=	rt->rt_dst;
	iph->saddr    		=	rt->rt_src;
	
	iph->ttl			=	64;
	iph->tot_len  		=	htons(skb->len);
	iph->id 			= __constant_htonl(s_id);
	s_id++;
	//ip_select_ident(iph, &rt->u.dst, sk);
	// skb->nh.iph 		= iph;
	skb->network_header = iph; // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	skb->protocol 		= htons(ETH_P_IP);
	ip_send_check(iph);
/*
	printk("ipgre skb->data %p\n", skb->data);
	{	int i;
		char *p;
		for (i = 0, p = skb->data; i < skb->len; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
*/	
	//kfree_skb(skb);
	//ip_send(skb);
//2004 04 26 add
#ifdef CONFIG_NETFILTER
	nf_conntrack_put(skb->nfct);
	skb->nfct = NULL;
#ifdef CONFIG_NETFILTER_DEBUG
	skb->nf_debug = 0;
#endif
#endif
//end
	//printk("**** ppp_async.c out dev_name = %s ****\n", rt->u.dst.dev->name);

	do {
		int err;
		skb->ip_summed = CHECKSUM_NONE;
		iph->tot_len = htons(skb->len);
		ip_select_ident(iph, &rt->dst, NULL);// Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15
		ip_send_check(iph);
//inada {
//inada struct rtable *rt2 = (struct rtable*)skb->dst;
//inada printk("gre_encap(%p:%d):%s/%s\n",skb,skb->len, rt->u.dst.dev->name, rt2->u.dst.dev->name);
//inada }
		err = NF_HOOK(PF_INET, NF_INET_LOCAL_OUT, skb, NULL, rt->dst.dev, do_ip_send); // Modified by L.Mizoguchi @ NTT-Data-Solfis (2011/01/05)// Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15
		if (err == NET_XMIT_SUCCESS || err == NET_XMIT_CN) {
			//stats->tx_bytes += pkt_len;
			//stats->tx_packets++;
		} else {
printk("fail: do_ip_send in encap_gre()\n");
			//stats->tx_errors++;
			//stats->tx_aborted_errors++;
		}
	} while (0);
//  original code
//	NF_HOOK(PF_INET, NF_IP_LOCAL_OUT, skb, NULL, rt->u.dst.dev, ip_send);

    	/* record and increment sequence numbers */
	//s_id++;
	//ap->seq_sent++;
	return 0;
}

void send_gre_ack (unsigned long data)
{
	struct asyncppp *ap = (struct asyncppp *)data;
	struct pptp_gre_header header;
	struct pptp_gre_header *hr;
	struct rtable *rt;
	struct iphdr *iph;
	int head_room = 0;
	unsigned int gre_header_len;
	unsigned short pptp_gre_call_id = ap->pcid.peer_call_id;
	u32    exseq,stseq,edseq;
	struct qchain * q;

// { add by melco
#if 1
	spin_lock_bh(&ap->queue_lock);
	if( ap->recvq ) {
		if(ap->housekeep_recvq == ap->recvq) {
			exseq = ap->seq_recv+1;
			stseq = ap->recvq->seq;
			do {
				q = cut_chain(&(ap->recvq), ap->recvq);
				spin_lock_bh(&ap->recv_lock);
				ap->seq_recv = q->seq;
				ap->rpkt     = q->skb;
				process_input_packet_sync(ap);
				spin_unlock_bh(&ap->recv_lock);
				ap_put(ap);
				add_chain(&(ap->freeq), ap->freeq, q); // free
			} while (ap->recvq != NULL && WRAPPED(ap->recvq->seq, ap->seq_recv+1)==0);
			edseq = ap->seq_recv;
d_printk("housekeep: throwing packet %d-%d(expect %d/drop %d)\n", stseq,edseq,exseq,(stseq-exseq));
		}
		ap->housekeep_recvq = ap->recvq;
	}
	spin_unlock_bh(&ap->queue_lock);
#endif
// } done by melco
	
//	{ Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
	//if ( ip_route_output(&rt, ap->pcid.dst_ipaddr, ap->pcid.src_ipaddr, 0, 0) ){
	struct flowi fl;
	memset(&fl, 0, sizeof(fl));
	fl.fl4_dst = ap->pcid.dst_ipaddr;
	fl.fl4_src = ap->pcid.src_ipaddr;
	fl.proto = IPPROTO_GRE;
	if (ip_route_output_key(&init_net, &rt, &fl)) { // Modified by L.Mizoguchi @ NTT-Data-Solfis (2011/01/05)
//	} Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
		return;
	}
	if(rt == NULL){
		return;
	}

	header.flags = GRE_KEY;
	header.flags |= __constant_htons(PPTP_GRE_VER);
	header.protocol = __constant_htons(PPTP_GRE_PROTO);
	header.payload_len = __constant_htons(0);
	header.call_id = __constant_htons(pptp_gre_call_id);

	//printk("send_gre_ack() ap->ack_sent : %d, ap->seq_recv : %d\n", ap->ack_sent, ap->seq_recv);
	if (ap->ack_sent != ap->seq_recv) {
		struct sk_buff *skb;

		header.flags |= GRE_ACK;
		header.payload_len = __constant_htons(0);
		header.seq = __constant_htonl(ap->seq_recv);
		gre_header_len = sizeof(header) - sizeof(header.ack);
		head_room = sizeof(struct iphdr) + gre_header_len;
		skb = dev_alloc_skb(head_room);
		skb_reserve(skb, head_room);
		skb_dst_set( skb, &(rt->dst) ); // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05// Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15

		hr = (struct pptp_gre_header *)skb_push(skb, gre_header_len);
    		memcpy(hr, &header, gre_header_len);

		iph=(struct iphdr *)skb_push(skb,sizeof(struct iphdr));

		iph->version		= 4;
		iph->ihl      		= 5;
		iph->tos                = 0;
		//if (ip_dont_fragment(sk, &rt->u.dst)){
			iph->frag_off = htons(IP_DF);
		//}else{
		//	iph->frag_off = 0;
		//}
		iph->ttl      = 64;
		iph->protocol		= IPPROTO_GRE;
		iph->tot_len  		= htons(skb->len);
		iph->daddr    		= rt->rt_dst;
		iph->saddr    		= rt->rt_src;
		iph->id = __constant_htonl(s_id);
		// skb->nh.iph = iph;
		skb->network_header = iph; // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
		skb->protocol = htons(ETH_P_IP);
		ip_send_check(iph);
/*
		printk("ipgre skb->data %p\n", skb->data);
		{
			int i;
			char *p;
			for (i = 0, p = skb->data; i < skb->len; i++){
				printk("%02x ", p[i]);
			}
		}
		printk("\n");
*/
//		NF_HOOK(PF_INET, NF_IP_LOCAL_OUT, skb, NULL, rt->u.dst.dev, ip_send); // original code
	do {
		int err;
		//int pkt_len = skb->len;
		skb->ip_summed = CHECKSUM_NONE;
		iph->tot_len = htons(skb->len);
		ip_select_ident(iph, &rt->dst, NULL);// Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15
		ip_send_check(iph);
		err = NF_HOOK(PF_INET, NF_INET_LOCAL_OUT, skb, NULL, rt->dst.dev, do_ip_send); // Modified by L.Mizoguchi @ NTT-Data-Solfis (2011/01/05)// Modified by tomoki @ NTT-DATA-BIZSYS 2012/10/15
		if (err == NET_XMIT_SUCCESS || err == NET_XMIT_CN) {
			//stats->tx_bytes += pkt_len;
			//stats->tx_packets++;
		} else {
printk("fail: do_ip_send in send_gre_ack()\n");
			//stats->tx_errors++;
			//stats->tx_aborted_errors++;
		}
	} while (0);

		ap->ack_sent = ap->seq_recv;
		s_id++;
	} else {
		// add  BUFFALO 2005/08/24 for TechSupport 06146
		ip_rt_put(rt);
		// done BUFFALO 2005/08/24 for TechSupport 06146
	}
	ap->timer.expires = jiffies + (HZ >> 2);
	add_timer(&ap->timer);

	return;

}

// >>> by Masaru Terasawa  (2004-03-15)
/*
 * Transmit-side routines.
 */

/*
 * Send a packet to the peer over an async tty line.
 * Returns 1 iff the packet was accepted.
 * If the packet was not accepted, we will call ppp_output_wakeup
 * at some later time.
 */
//#define PPP_EAP		0xc227
static int
ppp_async_send(struct ppp_channel *chan, struct sk_buff *skb)
{
	struct asyncppp *ap = chan->private;
// <<< by Masaru Terasawa  (2004-03-15)
	if( ap->sync_flags ){
		//ap->tpkt = skb;
		ap->tpkt_pos = 0;
		spin_lock_bh(&ap->encap_lock);
		encaps_gre(skb, ap);
		spin_unlock_bh(&ap->encap_lock);
	}else{
	ppp_async_push(ap);

	if (test_and_set_bit(XMIT_FULL, &ap->xmit_flags))
		return 0;	/* already full */
	ap->tpkt = skb;
	ap->tpkt_pos = 0;

	ppp_async_push(ap);
	}
// >>> by Masaru Terasawa  (2004-03-15)
	return 1;
}

/*
 * Push as much data as possible out to the tty.
 */
static int
ppp_async_push(struct asyncppp *ap)
{
	int avail, sent, done = 0;
	struct tty_struct *tty = ap->tty;
	int tty_stuffed = 0;

	/*
	 * We can get called recursively here if the tty write
	 * function calls our wakeup function.  This can happen
	 * for example on a pty with both the master and slave
	 * set to PPP line discipline.
	 * We use the XMIT_BUSY bit to detect this and get out,
	 * leaving the XMIT_WAKEUP bit set to tell the other
	 * instance that it may now be able to write more now.
	 */
	if (test_and_set_bit(XMIT_BUSY, &ap->xmit_flags))
		return 0;
	spin_lock_bh(&ap->xmit_lock);
	for (;;) {
		if (test_and_clear_bit(XMIT_WAKEUP, &ap->xmit_flags))
			tty_stuffed = 0;
		if (!tty_stuffed && ap->optr < ap->olim) {
			avail = ap->olim - ap->optr;
			set_bit(TTY_DO_WRITE_WAKEUP, &tty->flags);
			sent = tty->ops->write(tty, ap->optr, avail);
			if (sent < 0)
				goto flush;	/* error, e.g. loss of CD */
			ap->optr += sent;
			if (sent < avail)
				tty_stuffed = 1;
			continue;
		}
		if (ap->optr >= ap->olim && ap->tpkt) {
			// { <<< by OONO Shinsuke
			int iStat;
			if(ap->sync_flags){
				//printk(KERN_INFO "OONO ppp_async_push: SC_SYNC\n");//OONO 2004-03-01-1116
				iStat = ppp_async_encode_sync(ap);
			}else{
				//printk(KERN_INFO "OONO ppp_async_push: NO SC_SYNC\n");//OONO 2004-03-01-1116
				iStat = ppp_async_encode(ap);
			}
			// } >>> by OONO Shinsuke
			if (iStat) {// by OONO Shinsuke
				/* finished processing ap->tpkt */
				clear_bit(XMIT_FULL, &ap->xmit_flags);
				done = 1;
			}
			continue;
		}
		/*
		 * We haven't made any progress this time around.
		 * Clear XMIT_BUSY to let other callers in, but
		 * after doing so we have to check if anyone set
		 * XMIT_WAKEUP since we last checked it.  If they
		 * did, we should try again to set XMIT_BUSY and go
		 * around again in case XMIT_BUSY was still set when
		 * the other caller tried.
		 */
		clear_bit(XMIT_BUSY, &ap->xmit_flags);
		/* any more work to do? if not, exit the loop */
		if (!(test_bit(XMIT_WAKEUP, &ap->xmit_flags) ||
		      (!tty_stuffed && ap->tpkt)))
			break;
		/* more work to do, see if we can do it now */
		if (test_and_set_bit(XMIT_BUSY, &ap->xmit_flags))
			break;
	}
	spin_unlock_bh(&ap->xmit_lock);
	return done;

flush:
	clear_bit(XMIT_BUSY, &ap->xmit_flags);
	if (ap->tpkt) {
		kfree_skb(ap->tpkt);
		ap->tpkt = NULL;
		clear_bit(XMIT_FULL, &ap->xmit_flags);
		done = 1;
	}
	ap->optr = ap->olim;
	spin_unlock_bh(&ap->xmit_lock);
	return done;
}

/*
 * Flush output from our internal buffers.
 * Called for the TCFLSH ioctl. Can be entered in parallel
 * but this is covered by the xmit_lock.
 */
static void
ppp_async_flush_output(struct asyncppp *ap)
{
	int done = 0;

	spin_lock_bh(&ap->xmit_lock);
	ap->optr = ap->olim;
	if (ap->tpkt != NULL) {
		kfree_skb(ap->tpkt);
		ap->tpkt = NULL;
		clear_bit(XMIT_FULL, &ap->xmit_flags);
		done = 1;
	}
	spin_unlock_bh(&ap->xmit_lock);
	if (done)
		ppp_output_wakeup(&ap->chan);
}

/*
 * Receive-side routines.
 */

/* see how many ordinary chars there are at the start of buf */
static inline int
scan_ordinary(struct asyncppp *ap, const unsigned char *buf, int count)
{
	int i, c;

	for (i = 0; i < count; ++i) {
		c = buf[i];
		if (c == PPP_ESCAPE || c == PPP_FLAG ||
		    (c < 0x20 && (ap->raccm & (1 << c)) != 0))
			break;
	}
	return i;
}

/* called when a flag is seen - do end-of-packet processing */
static void
process_input_packet(struct asyncppp *ap)
{
	struct sk_buff *skb;
	unsigned char *p;
	unsigned int len, fcs, proto;

	skb = ap->rpkt;
	if (ap->state & (SC_TOSS | SC_ESCAPE))
		goto err;

	if (skb == NULL)
		return;		/* 0-length packet */

	/* check the FCS */
	p = skb->data;
	len = skb->len;
	if (len < 3)
		goto err;	/* too short */
	fcs = PPP_INITFCS;
	for (; len > 0; --len)
		fcs = PPP_FCS(fcs, *p++);
	if (fcs != PPP_GOODFCS)
		goto err;	/* bad FCS */
	skb_trim(skb, skb->len - 2);

	/* check for address/control and protocol compression */
	p = skb->data;
	if (p[0] == PPP_ALLSTATIONS) {
		/* chop off address/control */
		if (p[1] != PPP_UI || skb->len < 3)
			goto err;
		p = skb_pull(skb, 2);
	}
	proto = p[0];
	if (proto & 1) {
		/* protocol is compressed */
		skb_push(skb, 1)[0] = 0;
	} else {
		if (skb->len < 2)
			goto err;
		proto = (proto << 8) + p[1];
		if (proto == PPP_LCP)
			async_lcp_peek(ap, p, skb->len, 1);
	}

	/* queue the frame to be processed */
	skb->cb[0] = ap->state;
	skb_queue_tail(&ap->rqueue, skb);
	ap->rpkt = NULL;
	ap->state = 0;
	return;

 err:
	/* frame had an error, remember that, reset SC_TOSS & SC_ESCAPE */
	ap->state = SC_PREV_ERROR;
	if (skb) {
		/* make skb appear as freshly allocated */
		skb_trim(skb, 0);
		skb_reserve(skb, - skb_headroom(skb));
	}
}

static inline void
input_error(struct asyncppp *ap, int code)
{
	ap->state |= SC_TOSS;
	ppp_input_error(&ap->chan, code);
}

/* Called when the tty driver has data for us. Runs parallel with the
   other ldisc functions but will not be re-entered */

static void
ppp_async_input(struct asyncppp *ap, const unsigned char *buf,
		char *flags, int count)
{
	struct sk_buff *skb;
	int c, i, j, n, s, f;
	unsigned char *sp;

	/* update bits used for 8-bit cleanness detection */
	if (~ap->rbits & SC_RCV_BITS) {
		s = 0;
		for (i = 0; i < count; ++i) {
			c = buf[i];
			if (flags && flags[i] != 0)
				continue;
			s |= (c & 0x80)? SC_RCV_B7_1: SC_RCV_B7_0;
			c = ((c >> 4) ^ c) & 0xf;
			s |= (0x6996 & (1 << c))? SC_RCV_ODDP: SC_RCV_EVNP;
		}
		ap->rbits |= s;
	}

	while (count > 0) {
		/* scan through and see how many chars we can do in bulk */
		if ((ap->state & SC_ESCAPE) && buf[0] == PPP_ESCAPE)
			n = 1;
		else
			n = scan_ordinary(ap, buf, count);

		f = 0;
		if (flags && (ap->state & SC_TOSS) == 0) {
			/* check the flags to see if any char had an error */
			for (j = 0; j < n; ++j)
				if ((f = flags[j]) != 0)
					break;
		}
		if (f != 0) {
			/* start tossing */
			ap->state |= SC_TOSS;

		} else if (n > 0 && (ap->state & SC_TOSS) == 0) {
			/* stuff the chars in the skb */
			skb = ap->rpkt;
			if (!skb) {
				skb = dev_alloc_skb(ap->mru + PPP_HDRLEN + 2);
				if (!skb)
					goto nomem;
 				ap->rpkt = skb;
 			}
 			if (skb->len == 0) {
 				/* Try to get the payload 4-byte aligned.
 				 * This should match the
 				 * PPP_ALLSTATIONS/PPP_UI/compressed tests in
 				 * process_input_packet, but we do not have
 				 * enough chars here to test buf[1] and buf[2].
 				 */
				if (buf[0] != PPP_ALLSTATIONS)
					skb_reserve(skb, 2 + (buf[0] & 1));
			}
			if (n > skb_tailroom(skb)) {
				/* packet overflowed MRU */
				ap->state |= SC_TOSS;
			} else {
				sp = skb_put(skb, n);
				memcpy(sp, buf, n);
				if (ap->state & SC_ESCAPE) {
					sp[0] ^= 0x20;
					ap->state &= ~SC_ESCAPE;
				}
			}
		}

		if (n >= count)
			break;

		c = buf[n];
		if (flags != NULL && flags[n] != 0) {
			ap->state |= SC_TOSS;
		} else if (c == PPP_FLAG) {
			process_input_packet(ap);
		} else if (c == PPP_ESCAPE) {
			ap->state |= SC_ESCAPE;
		} else if (I_IXON(ap->tty)) {
			if (c == START_CHAR(ap->tty))
				start_tty(ap->tty);
			else if (c == STOP_CHAR(ap->tty))
				stop_tty(ap->tty);
		}
		/* otherwise it's a char in the recv ACCM */
		++n;

		buf += n;
		if (flags)
			flags += n;
		count -= n;
	}
	return;

 nomem:
	printk(KERN_ERR "PPPasync: no memory (input pkt)\n");
	ap->state |= SC_TOSS;
}

// { <<< by OONO Shinsuke
static inline void
process_input_packet_sync(struct asyncppp *ap)
{
	struct sk_buff *skb;
	unsigned char *p;
	unsigned int proto;
	int code = 0;

	skb = ap->rpkt;
	ap->rpkt = 0;
	if ((ap->state & (SC_TOSS | SC_ESCAPE)) || skb == 0) {
		ap->state &= ~(SC_TOSS | SC_ESCAPE);
		if (skb != 0)
			kfree_skb(skb);
		return;
	}

	///* check the FCS */
	//p = skb->data;
	//len = skb->len;
	//if (len < 3)
	//	goto err;	/* too short */
	//fcs = PPP_INITFCS;
	//for (; len > 0; --len)
	//	fcs = PPP_FCS(fcs, *p++);
	//if (fcs != PPP_GOODFCS)
	//	goto err;	/* bad FCS */
	//skb_trim(skb, skb->len - 2);

	/* check for address/control and protocol compression */
	p = skb->data;
	if (p[0] == PPP_ALLSTATIONS && p[1] == PPP_UI) {
		/* chop off address/control */
		if (skb->len < 3)
			goto err;
		p = skb_pull(skb, 2);
	}

	proto = p[0];
	if (proto & 1) {
		/* protocol is compressed */
		skb_push(skb, 1)[0] = 0;
	} else {
		if (skb->len < 2)
			goto err;
		proto = (proto << 8) + p[1];

		if (proto == PPP_LCP){
			async_lcp_peek(ap, p, skb->len, 1);
		}
	}

	/* all OK, give it to the generic layer */
	ppp_input(&ap->chan, skb);
	return;

 err:
	kfree_skb(skb);
	ppp_input_error(&ap->chan, code);
}
/* called when the tty driver has data for us. */
static void
ppp_sync_input(struct asyncppp *ap, const unsigned char *buf,
		char *flags, int count)
{
	struct sk_buff *skb;
	int c, i, j, n, s, f;
	unsigned char *sp;

	/* update bits used for 8-bit cleanness detection */
	if (~ap->rbits & SC_RCV_BITS) {
		s = 0;
		for (i = 0; i < count; ++i) {
			c = buf[i];
			if (flags != 0 && flags[i] != 0)
				continue;
			s |= (c & 0x80)? SC_RCV_B7_1: SC_RCV_B7_0;
			c = ((c >> 4) ^ c) & 0xf;
			s |= (0x6996 & (1 << c))? SC_RCV_ODDP: SC_RCV_EVNP;
		}
		ap->rbits |= s;
	}

	//while (count > 0) {
		/* scan through and see how many chars we can do in bulk */
		//if ((ap->state & SC_ESCAPE) && buf[0] == PPP_ESCAPE)
		//	n = 1;
		//else
		//	n = scan_ordinary(ap, buf, count);
		n = count;

		f = 0;
		if (flags != 0 && (ap->state & SC_TOSS) == 0) {
			/* check the flags to see if any char had an error */
			for (j = 0; j < n; ++j)
				if ((f = flags[j]) != 0)
					break;
		}
		if (f != 0) {
			/* start tossing */
			input_error(ap, f);

		} else if (n > 0 && (ap->state & SC_TOSS) == 0) {
			/* stuff the chars in the skb */
			skb = ap->rpkt;
			if (skb == 0) {
				skb = dev_alloc_skb(ap->mru + PPP_HDRLEN + 2);
				if (skb == 0)
					goto nomem;
				/* Try to get the payload 4-byte aligned */
				if (buf[0] != PPP_ALLSTATIONS)
					skb_reserve(skb, 2 + (buf[0] & 1));
				ap->rpkt = skb;
			}
			if (n > skb_tailroom(skb)) {
				/* packet overflowed MRU */
				input_error(ap, 1);
			} else {
				sp = skb_put(skb, n);
				memcpy(sp, buf, n);
				//if (ap->state & SC_ESCAPE) {
				//	sp[0] ^= 0x20;
				//	ap->state &= ~SC_ESCAPE;
				//}
			}
		}

		//if (n >= count)
		//	break;

		//c = buf[n];
		//if (c == PPP_FLAG) {
			process_input_packet_sync(ap);
		//} else if (c == PPP_ESCAPE) {
		//	ap->state |= SC_ESCAPE;
		//}
		/* otherwise it's a char in the recv ACCM */
		//++n;

		//buf += n;
		//if (flags != 0)
		//	flags += n;
		//count -= n;
	//}
	return;

 nomem:
	printk(KERN_ERR "PPPasync: no memory (input pkt)\n");
	input_error(ap, 0);
}
// } >>> by OONO Shinsuke

/*
 * We look at LCP frames going past so that we can notice
 * and react to the LCP configure-ack from the peer.
 * In the situation where the peer has been sent a configure-ack
 * already, LCP is up once it has sent its configure-ack
 * so the immediately following packet can be sent with the
 * configured LCP options.  This allows us to process the following
 * packet correctly without pppd needing to respond quickly.
 *
 * We only respond to the received configure-ack if we have just
 * sent a configure-request, and the configure-ack contains the
 * same data (this is checked using a 16-bit crc of the data).
 */
#define CONFREQ		1	/* LCP code field values */
#define CONFACK		2
#define LCP_MRU		1	/* LCP option numbers */
#define LCP_ASYNCMAP	2

static void async_lcp_peek(struct asyncppp *ap, unsigned char *data,
			   int len, int inbound)
{
	int dlen, fcs, i, code;
	u32 val;

	data += 2;		/* skip protocol bytes */
	len -= 2;
	if (len < 4)		/* 4 = code, ID, length */
		return;
	code = data[0];
	if (code != CONFACK && code != CONFREQ)
		return;
	dlen = (data[2] << 8) + data[3];
	if (len < dlen)
		return;		/* packet got truncated or length is bogus */

	if (code == (inbound? CONFACK: CONFREQ)) {
		/*
		 * sent confreq or received confack:
		 * calculate the crc of the data from the ID field on.
		 */
		fcs = PPP_INITFCS;
		for (i = 1; i < dlen; ++i)
			fcs = PPP_FCS(fcs, data[i]);

		if (!inbound) {
			/* outbound confreq - remember the crc for later */
			ap->lcp_fcs = fcs;
			return;
		}

		/* received confack, check the crc */
		fcs ^= ap->lcp_fcs;
		ap->lcp_fcs = -1;
		if (fcs != 0)
			return;
	} else if (inbound)
		return;	/* not interested in received confreq */

	/* process the options in the confack */
	data += 4;
	dlen -= 4;
	/* data[0] is code, data[1] is length */
	while (dlen >= 2 && dlen >= data[1] && data[1] >= 2) {
		switch (data[0]) {
		case LCP_MRU:
			val = (data[2] << 8) + data[3];
			if (inbound)
				ap->mru = val;
			else
				ap->chan.mtu = val;
			break;
		case LCP_ASYNCMAP:
			val = (data[2] << 24) + (data[3] << 16)
				+ (data[4] << 8) + data[5];
			if (inbound)
				ap->raccm = val;
			else
				ap->xaccm[0] = val;
			break;
		}
		dlen -= data[1];
		data += data[1];
	}
}

// <<< by Masaru Terasawa  (2004-03-24)


#define PPTP_GRE_IS_C(f) ((f)&GRE_CSUM)
#define PPTP_GRE_IS_R(f) ((f)&GRE_ROUTING)
#define PPTP_GRE_IS_K(f) ((f)&GRE_KEY)
#define PPTP_GRE_IS_S(f) ((f)&GRE_SEQ)
#define PPTP_GRE_IS_STRICT(f) ((f)&GRE_STRICT)
#define PPTP_GRE_IS_REC(f) ((f)&GRE_REC)
#define PPTP_GRE_IS_A(f) ((f)&GRE_ACK)


static int pptp_rcv(struct sk_buff *skb)
{
	struct asyncppp *ap;
	//struct sock *sk = skb->sk;
	struct pptp_gre_header *header;
	u16 pptp_gre_call_id;
	//static int first = 1;
	unsigned int headersize;
	unsigned int payload_len;
	u32 seq;
	int len = skb->len;
	// u32 srcaddr = skb->nh.iph->saddr;
	struct iphdr * iphead = (struct iphdr *) skb_network_header(skb);  // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	u32 srcaddr = iphead->saddr;                                       // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	
	struct qchain * q;
	
//printk("pptp_rcv(%d)\n",skb->len);
	/* strip off IP header */
//	int ihl = skb->nh.iph->ihl*4;
//	skb_pull(skb, ihl);
/*
	if (sk->state & TCP_ESTABLISHED) {
		kfree_skb(skb);
		return 0;
	}
*/
/*
	printk("gre + pptp skb->data %p\n", skb->data);
	{	int i;
		char *p;
		for (i = 0, p = skb->data; i < skb->len; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
	printk("skb->nh.iph %p\n", skb->nh.iph);
	{	int i;
		char *p;
		for (i = 0, p = skb->nh.iph; i < 20; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
	printk("src addr %02x\n", srcaddr);
*/
/*
if (skb->sk == NULL){
printk("rcv skb->sk == NULL\n");
}
if (skb->dev == NULL){
printk("rcv skb->dev == NULL\n");
}
if (skb->nfct == NULL){
printk("rcv skb->nfct == NULL\n");
}
printk("rcv jiffies = %ld\n", jiffies);
*/
#ifdef	CONFIG_BUFFALO			//add on 2013.06.03 for BTS#105060
#ifdef	HNDCTF
	if ((((struct sk_buff*)(skb))->pktc_flags) & (~0x3Fu))
		printk("%s: pktc_flags unknown flags used!! %08X\n", (unsigned)(((struct sk_buff*)(skb))->pktc_flags) );

	PKTSETPPTP(NULL,skb);
#endif	//HNDCTF
#endif	//CONFIG_BUFFALO		//add on 2013.06.03 for BTS#105060
	header = (struct pptp_gre_header *) skb->data;
	/* verify packet (else discard) */
	if (
		/* version should be 1 */
		( __constant_ntohs(header->flags & GRE_VERSION) != PPTP_GRE_VER) ||
		/* PPTP-GRE protocol for PPTP */
		( __constant_ntohs(header->protocol) != PPTP_GRE_PROTO) ||
		/* flag C should be clear   */
		PPTP_GRE_IS_C(header->flags) ||
		/* flag R should be clear   */
		PPTP_GRE_IS_R(header->flags) ||
		/* flag K should be set     */
		(!PPTP_GRE_IS_K(header->flags)) ||
		/* routing and recursion ctrl = 0  */
		PPTP_GRE_IS_STRICT(header->flags) ||
		PPTP_GRE_IS_REC(header->flags)
		){
		/* if invalid, discard this packet */
		printk("Discarding PPTP: %X %X %X %X %X %X %X\n", 
			__constant_ntohs(header->flags & GRE_VERSION),
			__constant_ntohs(header->protocol), 
               		PPTP_GRE_IS_C(header->flags),
               		PPTP_GRE_IS_R(header->flags), 
               		PPTP_GRE_IS_K(header->flags),
			PPTP_GRE_IS_STRICT(header->flags),
			PPTP_GRE_IS_REC(header->flags)
		);
		//stats.rx_invalid++;
		kfree_skb(skb);
		return 0;
	}
//printk("GRE header check OK!!\n");
	pptp_gre_call_id = __constant_ntohs(header->call_id);

	//if (PPTP_GRE_IS_A(header->flags)) { /* acknowledgement present */
	//	u32 ack = (PPTP_GRE_IS_S(header->flags))?
	//		header->ack:header->seq; /* ack in different place if S = 0 */
	//	ack = __constant_ntohl(ack);
	//	if (ack > ack_recv) ack_recv = ack;
		/* also handle sequence number wrap-around  */
	//	if (WRAPPED(ack,ack_recv)) ack_recv = ack;
		/*if (ack_recv == stats.pt.seq) {
			int rtt = time_now_usecs() - stats.pt.time;
			stats.rtt = (stats.rtt + rtt) / 2;
        	}*/
	//}
	/* test if payload present */
	if (!PPTP_GRE_IS_S(header->flags)){
		kfree_skb(skb);
		return 0; /* ack, but no payload */
	}

	headersize  = sizeof(*header);
	payload_len = __constant_ntohs(header->payload_len);
	seq         = __constant_ntohl(header->seq);

	/* no ack present? */
	if (!PPTP_GRE_IS_A(header->flags)) {
		headersize -= sizeof(header->ack);
	}
	/* check for incomplete packet (length smaller than expected) */
	if (len - headersize < payload_len) {
		d_printk("discarding truncated packet (expected %d, got %d bytes(total %d))\n",
			payload_len, len - headersize, len);
		//stats.rx_truncated++;
		kfree_skb(skb);
		return 0; 
	}

	/* check for expected sequence number */
	//skb->mac.raw = skb->nh.raw;
	// skb->nh.raw = skb_pull(skb, headersize);
	skb->mac_header     = skb->network_header;       // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	skb->network_header = skb_pull(skb, headersize); // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05

	skb->protocol = __constant_htons(PPTP_GRE_PROTO);
	skb->pkt_type = PACKET_HOST;
	
	/* After kernel 2.6.35, it can use ip_route_input_noref(). */
	/* So, on the after kernel 2.6.35 environment, dst_release should be called with checking SKB_DST_NOREF. */
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,35)
	if (!(skb->_skb_refdst & SKB_DST_NOREF))
#endif
		dst_release(skb_dst(skb)); // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	
	skb_dst_set(skb, NULL);    // Modified by L.Mizoguchi @ NTT-Data-Solfis 2011/01/05
	skb->dev = NULL;
//2004 04 26 add
/*
#ifdef CONFIG_NETFILTER
	nf_conntrack_put(skb->nfct);
	skb->nfct = NULL;
#ifdef CONFIG_NETFILTER_DEBUG
	skb->nf_debug = 0;
#endif
#endif
*/
//end
/*
	printk("removed gre + pptp header skb->data %p\n", skb->data);
	{	int i;
		char *p;
		for (i = 0, p = skb->data; i < skb->len; i++){
			printk("%02x ", p[i]);
		}
	}
	printk("\n");
*/
	ap = find_asyncppp_from_pptp_hash(pptp_gre_call_id, srcaddr);
	if(ap){
// { add by melco
#if 1
#define MISSING_WINDOW 50
		/* check for out-of-order sequence number */
		/* (handle sequence number wrap-around, and try to do it right) */
		if ( ap->first || WRAPPED(seq, ap->seq_recv+1)==0){
			//accept
		} else if ( WRAPPED(seq, ap->seq_recv+1)==-1 ) {
d_printk( "discarding dup or old packet %d (expecting %d)\n",seq, ap->seq_recv+1 );
			kfree_skb(skb);
			return 0;
		} else if ( WRAPPED(seq, ap->seq_recv+MISSING_WINDOW)==-1 ) {
d_printk("buffering out-of-order packet %d (expecting %d)\n", seq, ap->seq_recv+1);
			if(ap->freeq != NULL) {
				spin_lock_bh(&ap->queue_lock);
				q = cut_chain(&(ap->freeq), ap->freeq);
				q->seq = seq;
				q->skb = skb;
				insert_chain(&(ap->recvq), q);
				spin_unlock_bh(&ap->queue_lock);
				return 0;
			}
d_printk("oops! not freeq\n");
		}
		if(WRAPPED(seq, ap->seq_recv+1)==1) {
			u32 stseq,edseq,exseq;
			exseq = ap->seq_recv + 1;
			spin_lock_bh(&ap->queue_lock);
			if(ap->recvq != NULL) {
				stseq = ap->recvq->seq;
				while(ap->recvq != NULL && ap->recvq->seq <= seq) {
					q = cut_chain(&(ap->recvq), ap->recvq);
					if(q->seq != seq) {
						spin_lock_bh(&ap->recv_lock);
						ap->seq_recv = q->seq;
						ap->rpkt     = q->skb;
						process_input_packet_sync(ap);
						spin_unlock_bh(&ap->recv_lock);
						ap_put(ap);
					}
					add_chain(&(ap->freeq), ap->freeq, q); // free
				}
				edseq = ap->seq_recv;
d_printk("overflow: throwing packet %d-%d(expect %d/drop %d)\n", stseq,edseq,exseq,(stseq-exseq));
			}
			spin_unlock_bh(&ap->queue_lock);
d_printk( "umm..discarding packet %d (expecting %d)\n",seq, ap->seq_recv+1 , (seq - (ap->seq_recv+1)));
		}
		ap->first = 0;
#endif
// } done by melco
		//printk("ap ok!!\n");
		spin_lock_bh(&ap->recv_lock);
		ap->seq_recv = seq;
		ap->rpkt     = skb;
		process_input_packet_sync(ap);
		spin_unlock_bh(&ap->recv_lock);
		ap_put(ap);
// { add by melco
#if 1
		if (ap->recvq) {
			u32 stseq,edseq;
			spin_lock_bh(&ap->queue_lock);
			stseq = ap->recvq->seq;
			while(ap->recvq != NULL && WRAPPED(ap->recvq->seq, ap->seq_recv+1)==0) {
				q = cut_chain(&(ap->recvq), ap->recvq);
				spin_lock_bh(&ap->recv_lock);
				ap->seq_recv = q->seq;
				ap->rpkt     = q->skb;
				process_input_packet_sync(ap);
				spin_unlock_bh(&ap->recv_lock);
				ap_put(ap);
				add_chain(&(ap->freeq), ap->freeq, q); // free
			}
			edseq = ap->seq_recv;
			spin_unlock_bh(&ap->queue_lock);
d_printk("repair: %d-%d(packet %d)\n", stseq,edseq,(edseq-stseq+1));
		}
#endif
// done by melco
	}else{
		//printk("ap == NULL !!\n");
		kfree_skb(skb);
	}
	return 0;
}


//	{ Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
/*
static struct inet_protocol pptp_protocol = {
	handler:	pptp_rcv,		// GRE handler
	protocol:	IPPROTO_GRE,	// protocol ID
	name:		"PPTP"			// name 
};
*/
static struct net_protocol pptp_protocol = {
	.handler	=	pptp_rcv,
};

static inline int pptp_register(void)
{
	return inet_add_protocol(&pptp_protocol, IPPROTO_GRE);
}

static inline int pptp_unregister(void)
{
	return inet_del_protocol(&pptp_protocol, IPPROTO_GRE);
}
//	} Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)

// >>> by Masaru Terasawa  (2004-03-24)
static int __init
ppp_async_init(void)
{
	int err;

	err = tty_register_ldisc(N_PPP, &ppp_ldisc);
// <<< by Masaru Terasawa  (2004-03-24)
//	{ Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
//	inet_add_protocol(&pptp_protocol);
	if (pptp_register() < 0) {
		printk(KERN_INFO "pptp init: can't register pptp_protocol\n");
		return -EAGAIN;
	}
//	} Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
	init_pptp_hash();
// >>> by Masaru Terasawa  (2004-03-24)

	if (err != 0){
		printk(KERN_ERR "PPP_async: error %d registering line disc.\n", err);
//	{ Appended by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
		pptp_unregister();
//	} Appended by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
	}
	return err;
}

static void __exit ppp_async_cleanup(void)
{

	if (tty_unregister_ldisc(N_PPP) != 0)
		printk(KERN_ERR "failed to unregister PPP line discipline\n");
// <<< by Masaru Terasawa  (2004-03-25)
//	{ Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)
//	if (inet_del_protocol(&pptp_protocol) != 0)
//		printk(KERN_ERR "ppp_async_cleanup() : failed to inet_del_protocol()\n");
	if (pptp_unregister() < 0){
		printk(KERN_INFO "pptp close: can't deregister pptp_protocol\n");
	}
//	} Modifyed by shatakeyama @ NTT-DATA-ITEC (2008/05/29)

	cleanup_pptp_hash();
// >>> by Masaru Terasawa  (2004-03-25)
}

module_init(ppp_async_init);
module_exit(ppp_async_cleanup);
