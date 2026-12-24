#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/pcmlink_ul.h>
#include <linux/version.h>
#include <linux/sched.h>

#define NOTRACE
#define NOXTRACE

#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

/*----------------------------------------------------------------------------*\
 * dont depend on ubik2-symbols
\*----------------------------------------------------------------------------*/
#if 0
extern void *pcmlink_ul_openslots(void *linkhandle, void *ref,
				  void (*RxTxCallback)(void *ref, short slotentries,
						       unsigned char *prxslottab[],
						       unsigned char *ptxslottab[],
						       size_t slotlen),
                                  unsigned int transp_flag
	) __attribute__ ((weak));
extern void pcmlink_ul_closeslots(void *slothandle) __attribute__ ((weak));
#endif

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
typedef void (*cb_p)(long unsigned ref, short nslots,
	     unsigned char* rxslots[], unsigned char* txslots[], size_t slotlen);
typedef long unsigned (*open_p)(long unsigned handle, long unsigned ref, cb_p cb, unsigned int);
typedef void (*close_p)(long unsigned slothandle);

/*----------------------------------------------------------------------------*\
 * /proc interface to data
\*----------------------------------------------------------------------------*/
static void* nla_drain_seq_start(struct seq_file *s, loff_t *off)
{
	struct nla_drain *d = s->private;
	if (!d->has_data) {
		if (wait_event_interruptible(d->wait, d->has_data)) {
			print_debug("interrupted!");
			return NULL;
		}
	}
	return d;
}

static void nla_drain_seq_stop(struct seq_file *s, void *v)
{
}

static void* nla_drain_seq_next(struct seq_file *s, void *v, loff_t* pos)
{
	return NULL;
}

#define SLOTSTEP 8
#define SLOTFMT "%c%c%c%c%c%c%c%c"
#define SLOTPRINTF(x) (x)[0], (x)[1], (x)[2], (x)[3], (x)[4], (x)[5], (x)[6], (x)[7]

static int nla_drain_seq_show(struct seq_file *s, void *v)
{
	struct nla_drain *pos = v;
	size_t i,j;
	unsigned nslots;
	unsigned slotlen;

	if (!v)
		return 0;

	nslots = pos->nslots;
	slotlen = pos->slotlen;

	//BUG_TRAP(nslots <= DRAIN_MAX_SLOTS);
	//BUG_TRAP(slotlen <= DRAIN_MAX_SLOTLEN);

	slotlen &= ~0x7;	/* slotlen should be multiple of 8 */
	for (i=0; i<nslots; i++) {
#if 0
		nla_hexdump("proc", pos->proctx[i], pos->slotlen);
#endif
		for(j=0; j<slotlen-SLOTSTEP; j+=SLOTSTEP) {
			seq_printf(s, SLOTFMT, SLOTPRINTF( &(pos->proctx[i][j]) ));
		}
	}

	pos->has_data = 0;
	return 0;
}

static struct  seq_operations nla_drain_seq_ops = {
	.start	= nla_drain_seq_start,
	.stop	= nla_drain_seq_stop,
	.next	= nla_drain_seq_next,
	.show	= nla_drain_seq_show
};

static int nla_drain_procopen(struct inode* inode, struct file* file)
{
	int rc = 0;
	struct seq_file *sf = NULL;
	struct nla_drain *d = NULL;
	struct qstr* name = NULL;

	name = &file->f_dentry->d_name;
	print_info("opening: '%s'", name->name);

	d = nla_drain_findbyname(name);
	if (!d)
		goto out;
	rc = seq_open(file, &nla_drain_seq_ops);
	if (rc) {
		nla_drain_put(d);
		goto out;
	}

	sf = file->private_data;
	sf->private = d;
	d->has_proc_client = 1;
out:
	return rc;
}

static int nla_drain_procrelease(struct inode* inode, struct file* file)
{
	struct seq_file *sf = NULL;
	struct nla_drain *d = NULL;

	sf = file->private_data;
	if (!sf) {
		print_warn("close, but no seq_file?");
		return 0;
	}
	d = sf->private;
	if (!d) {
		print_warn("close, but no idrain?");
		return 0;
	}

	print_debug("close drain: name '%s'", d->name);
	d->has_proc_client = 0;
	sf->private = NULL;
	nla_drain_put(d);

	return 0;

}

static struct file_operations nla_drain_procops = {
	.owner = THIS_MODULE,
	.open = nla_drain_procopen,
	.release = nla_drain_procrelease,
	.read = seq_read,
	.llseek = seq_lseek,
};

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
static void nla_drain_rx(struct nla_session *s,
			 short nslots, unsigned char* rxslots[], size_t slotlen)
{
	static const unsigned headroom = 128;
	static const unsigned tailroom = 64;

	struct sk_buff* skb;
	short i = 0;

	print_trace("sid: %u", s->s.nlaudio_sid);
	for (i=0; i<nslots; i++) {
/* Do not alloc skb, cant free it until upper layers provide rxq for delayed free */
#if 0
		skb = dev_alloc_skb(slotlen + headroom + tailroom);
		if (!skb) {
			s->d->skb_devnomem++;
			continue; /* we are @irq-level, do not printk */
		}
		skb_reserve(skb, headroom);
		memcpy(skb_put(skb, slotlen), rxslots[i], slotlen);

		/* associate skb and session */
		nla_init_skb(skb, s, NLA_DIRECTION_RX);
		nla_netif_rx(s, skb);
#else
		s->d->skb_devnomem++;
		s->netif_rx_pkts++;
#endif
	}
}

static struct sk_buff* nla_drain_tx_getskb(struct nla_session *s, short i)
{
	struct sk_buff* skb;
	if (s->d->skbs[i]) {
		skb = s->d->skbs[i];
		s->d->skbs[i] = NULL;
	} else {
		skb = nla_netif_tx(s);
	}
	return skb;
}

static void nla_drain_tx_putskb(struct nla_session *s, short i, struct sk_buff* skb)
{
	struct nla_pckt_info *npi = NULL;
	if (unlikely(skb->len)) {
		/* keep ref for next call */
		s->d->skb_dataoverflow++;
		s->d->skbs[i] = skb;
	} else {
		/* release done skb */
		npi = to_nla_pckt_info(skb);
		if (likely(npi->completion)) {
			npi->completion(skb);
		} else {
			/* really try not to leak memory */
			s->d->skb_nocompletion++;
			nla_kfree_skb(skb, GFP_ATOMIC);
		}
	}
}

static void nla_drain_tx(struct nla_session *s,
			 short nslots, unsigned char* txslots[], size_t slotlen)
{
	struct sk_buff* skb;
	short i = 0;

	print_trace("sid: %u", s->s.nlaudio_sid);

	for (i=0; i<nslots; i++) {
		unsigned len = 0;
		unsigned len_done = 0;

		while(len_done < slotlen) {
			skb = nla_drain_tx_getskb(s, i);

			/* no data; insert dummy bytes */
			if (unlikely(!skb)) {
				memset(txslots[i], 0, slotlen);
				s->d->skb_underrun++;
				break;
			}

			/* copy data */
			len = MIN(skb->len, slotlen - len_done);
			memcpy((txslots[i])+len_done, skb->data, len);
			skb_pull(skb, len);
			len_done += len;

			nla_drain_tx_putskb(s, i, skb);
		} /* while */
	} /* for */
}

static void nla_drain_feedproc(struct nla_session *s,
			       short nslots, unsigned char* txslots[], size_t slotlen)
{
	short i = 0;
	struct nla_drain *d = s->d;

	print_trace("sid: %u", s->s.nlaudio_sid);

	if (d->has_proc_client) {
		d->nslots = MIN(nslots, DRAIN_MAX_SLOTS);
		d->slotlen = MIN(slotlen, DRAIN_MAX_SLOTLEN);

		for(i=0; i < d->nslots; i++) {
			memcpy(d->proctx[i], txslots[i], d->slotlen);
#ifndef NOXTRACE
			nla_hexdump("after copy", d->proctx[i], d->slotlen);
#endif
		}
		d->has_data = 1;
		wake_up(&d->wait);
	}
}

static void nla_drain_cb(long unsigned ref, short nslots,
			 unsigned char* rxslots[], unsigned char* txslots[], size_t slotlen)
{

	struct nla_session *s;

	int rc;

	s = nla_to_session(ref);

	print_trace("sid: %u, handle %lu, slothandle %lx",
		    s->s.nlaudio_sid, s->p.handle, s->p.slothandle);

	/* sanity checks */
	if (!s->d->is_open)
		print_warn("cb on closed sid ? sid %u, handle %lu, slothandle %lx",
			   s->s.nlaudio_sid, s->p.handle, s->p.slothandle);

	nla_drain_rx(s, nslots, rxslots, slotlen);
	nla_drain_tx(s, nslots, txslots, slotlen);
	nla_drain_feedproc(s, nslots, txslots, slotlen);
}

/*----------------------------------------------------------------------------*\
 * Per session (de)initializer
\*----------------------------------------------------------------------------*/
void nla_drain_get(struct nla_drain* d)
{
	kobject_get(&d->kobj);
}

void nla_drain_put(struct nla_drain* d)
{
	kobject_put(&d->kobj);
}

void nla_drain_close(struct nla_session *s)
{
	//BUG_TRAP(s != NULL);

	if (!s->d) {
		print_info("unable to close NULL drain!");
		return;
	}

	if (s->d->is_open) {
		s->d->close(s->p.slothandle);
		s->d->is_open = 0;
		print_info("closed drain: slothandle: %lu", s->p.slothandle);

		s->p.slothandle = 0;
		s->p.handle = 0;
		nla_session_put(s);	      /* release the extra ref we gave to ubik2 ! */
	}
}

static void nla_drain_release(struct kobject *kobj)
{
	struct nla_drain *d = to_nla_drain(kobj);
	size_t i = 0;

	print_debug("releasing drain for sid %u: %u/%u/%u (under, dataover, nomem) %p",
		    d->sid, d->skb_underrun, d->skb_dataoverflow, d->skb_devnomem, d);

	/* release half full skbs */
	for(i=0; i < DRAIN_MAX_SLOTS; i++) {
		struct sk_buff *skb = NULL;

		skb = d->skbs[i];
		d->skbs[i] = NULL;

		if (skb) {
			struct nla_pckt_info *npi = NULL;
			npi = to_nla_pckt_info(skb);

			print_debug("release half skb[%u]: %p", i, skb);
			if (npi->completion) {
				print_debug("call completion skb[%u]: %p", i, skb);
				npi->completion(skb);
			} else {
				print_info("skb %i w/o completion ?", i);
				kfree_skb(skb);
			}
		}
	}

	if (d->proc) {
		remove_proc_entry(d->proc->name, nla_get_proc());
		d->proc = NULL;
	}


	kfree(d);
}

static struct kobj_type nla_drain_type = {
	.sysfs_ops = NULL,
	.release = nla_drain_release,
	.default_attrs = NULL,
};

struct nla_drain* nla_drain_init(unsigned sid)
{
	struct nla_drain *d = NULL;
	int rc = 0;

	d = kzalloc(sizeof(*d), GFP_KERNEL);
	if (!d)
		goto error;

	if (nla_getparam_internal_drain()) {
		d->open = nla_idrain_open;
		d->close = nla_idrain_close;
	} else {
		d->open = (open_p)pcmlink_ul_openslots;
		d->close = (close_p)pcmlink_ul_closeslots;
	}
	d->cb = nla_drain_cb;

	/* Proc data reading support */
	init_waitqueue_head(&d->wait);

	d->sid = sid;
	snprintf(d->name, LEN(d->name), "drain_%04u", d->sid);
	d->proc = create_proc_entry(d->name, 0, nla_get_proc());
	if (!d->proc) {
		print_info("unable to initialize proc-interface for drain: sid %u", d->sid);
		goto error;
	}
	d->proc->proc_fops = &nla_drain_procops;
	d->proc->data = d;

	/* kobject  */
    kobject_set_name(&d->kobj, "drain:%u", d->sid);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
    d->kobj.ktype = &nla_drain_type;
    kobject_init(&d->kobj);
#else
    kobject_init(&d->kobj, &nla_drain_type);
#endif
	return d;

error:
	if (d)
		kfree(d);
	print_info("unable to init queue: %d", rc);
	return NULL;
}
