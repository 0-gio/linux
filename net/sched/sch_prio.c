/*
 * net/sched/sch_prio.c	Simple 3-band priority "scheduler".
 *
 *		This program is free software; you can redistribute it and/or
 *		modify it under the terms of the GNU General Public License
 *		as published by the Free Software Foundation; either version
 *		2 of the License, or (at your option) any later version.
 *
 * Authors:	Alexey Kuznetsov, <kuznet@ms2.inr.ac.ru>
 * Fixes:       19990609: J Hadi Salim <hadi@nortelnetworks.com>:
 *              Init --  EINVAL when opt undefined
 */

#include <linux/module.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/errno.h>
#include <linux/skbuff.h>
#include <net/netlink.h>
#include <net/pkt_sched.h>

#include <net/rtl/rtl_types.h>
#include "../../drivers/net/rtl819x/AsicDriver/rtl865x_asicL2.h"

#define TX_HIGH_PRIO_DETECTION	1
#define DROP_MAGIC	0xdeadbeef
#if defined(CONFIG_DEV_xDSL)
extern unsigned long dsl_tx_linkspeed;
#endif

#ifdef TX_HIGH_PRIO_DETECTION
#include <net/rtl/rtl_alias.h>
static int high_tx_active;	// active mode for traffic limitation.
static int high_tx_count;
static int auto_detect;		// auto detect mode: 0 disable, 1 enable
static int low_pkt_backlog;	// number of bytes(lower priority) already sent during one second slot.
static int backlog_max=500;	// number of bytes(lower priority) allowed to send during one second slot.
static int thred_high=30;	// upper threshold in pps to start active mode.
static int thred_low=20;	// lower threshold in pps to stop active mode.
static int drop_count;
static struct timer_list prio_timer;
static unsigned long prio_dummy;
static unsigned int hwqid, pprTime, burstSize, apr;
extern struct proc_dir_entry *realtek_proc;
extern struct proc_dir_entry *realtek_proc;
#if defined(CONFIG_RTL_LAYERED_DRIVER_L2) && defined (CONFIG_RTL_HW_QOS_SUPPORT)
extern int upstream_default_swQid;
extern int _rtl865x_qosQIDMappingGet(unsigned int sw_Qidx);
extern int rtl8651_setAsicQueueRate( enum PORTID port, enum QUEUEID queueid, unsigned int pprTime, unsigned int aprBurstSize, unsigned int apr );
extern int rtl8651_getAsicQueueRate( enum PORTID port, enum QUEUEID queueid, unsigned int* pprTime, unsigned int* aprBurstSize, unsigned int* apr );

extern int rtl8651_setAsicQueueFlowControlConfigureRegister(enum PORTID port, enum QUEUEID queue, unsigned int enable);
extern int upstream_default_swQid;
#endif
static void prio_tm_function(unsigned long arg)
{
	//printk("tx_count = %d\n", high_tx_count);
	if (auto_detect) {
		if (!high_tx_active) {
			if (high_tx_count >= thred_high) { // Bingo! There comes more than thred_high packets in 1 sec.
				high_tx_active = 1; // start traffic limitation
				printk("tx busy on !\n");
				#if defined(CONFIG_DEV_xDSL) && defined(CONFIG_RTL_LAYERED_DRIVER_L2) && defined (CONFIG_RTL_HW_QOS_SUPPORT)
				//Get port 5 default queue rate settings and save:
				hwqid = _rtl865x_qosQIDMappingGet(upstream_default_swQid);
				rtl8651_getAsicQueueRate(5,hwqid,&pprTime,&burstSize,&apr);
				//Set port 5 default queue rate settings:
				rtl8651_setAsicQueueRate(5,hwqid,0,0xf,(dsl_tx_linkspeed*75)/100);
				// port5 flow control disable
				if (upstream_default_swQid > 0)
					rtl8651_setAsicQueueFlowControlConfigureRegister(5, 2, 0);
				#endif
			}
		}
		else if (high_tx_count <= thred_low) {
			high_tx_active = 0;	// stop traffic limitation
			printk("tx busy off !\n");
			#if defined(CONFIG_DEV_xDSL) && defined(CONFIG_RTL_LAYERED_DRIVER_L2) && defined (CONFIG_RTL_HW_QOS_SUPPORT)
			//Rollback port 5 default queue rate limit setting:
			rtl8651_setAsicQueueRate(5,hwqid,pprTime,burstSize,apr);
			// port5 flow control enable
			if (upstream_default_swQid > 0)
				rtl8651_setAsicQueueFlowControlConfigureRegister(5, 2, 1);
			#endif
		}
	}
	low_pkt_backlog = 0;
	high_tx_count = 0;
	// schedule 1 sec. timeout periodically
	prio_timer.expires = jiffies + 100;
	add_timer(&prio_timer);
}
#endif

struct prio_sched_data {
	int bands;
	struct tcf_proto __rcu *filter_list;
	u8  prio2band[TC_PRIO_MAX+1];
	struct Qdisc *queues[TCQ_PRIO_BANDS];
};


static struct Qdisc *
prio_classify(struct sk_buff *skb, struct Qdisc *sch, int *qerr)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	u32 band = skb->priority;
	struct tcf_result res;
	struct tcf_proto *fl;
	int err;

	*qerr = NET_XMIT_SUCCESS | __NET_XMIT_BYPASS;
	if (TC_H_MAJ(skb->priority) != sch->handle) {
		fl = rcu_dereference_bh(q->filter_list);
		err = tc_classify(skb, fl, &res);
#ifdef CONFIG_NET_CLS_ACT
		switch (err) {
		case TC_ACT_STOLEN:
		case TC_ACT_QUEUED:
			*qerr = NET_XMIT_SUCCESS | __NET_XMIT_STOLEN;
		case TC_ACT_SHOT:
			return NULL;
		}
#endif
		if (!fl || err < 0) {
			if (TC_H_MAJ(band))
				band = 0;
			return q->queues[q->prio2band[band & TC_PRIO_MAX]];
		}
		band = res.classid;
	}
	band = TC_H_MIN(band) - 1;
	if (band >= q->bands)
		return q->queues[q->prio2band[0]];

	return q->queues[band];
}

static int
prio_enqueue(struct sk_buff *skb, struct Qdisc *sch)
{
	struct Qdisc *qdisc;
	int ret;

#if defined(CONFIG_DEV_xDSL)
	if (dsl_tx_linkspeed >= 500){
		if (skb->priority == TC_PRIO_CONTROL && skb->dev && skb->dev->name[0]=='v'){
			#if defined(CONFIG_COMPAT_NET_DEV_OPS)
			skb->dev->hard_start_xmit(skb,skb->dev);
			#else
			skb->dev->netdev_ops->ndo_start_xmit(skb,skb->dev);
			#endif
			return NET_XMIT_SUCCESS;
		} 
	}
#endif
	qdisc = prio_classify(skb, sch, &ret);
#ifdef CONFIG_NET_CLS_ACT
	if (qdisc == NULL) {

		if (ret & __NET_XMIT_BYPASS)
			qdisc_qstats_drop(sch);
		kfree_skb(skb);
		return ret;
	}
#endif

	ret = qdisc_enqueue(skb, qdisc);
	if (ret == NET_XMIT_SUCCESS) {
		sch->q.qlen++;
		return NET_XMIT_SUCCESS;
	}
	if (net_xmit_drop_count(ret))
		qdisc_qstats_drop(sch);
	return ret;
}

static struct sk_buff *prio_peek(struct Qdisc *sch)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	int prio;

	for (prio = 0; prio < q->bands; prio++) {
		struct Qdisc *qdisc = q->queues[prio];
		struct sk_buff *skb = qdisc->ops->peek(qdisc);
		if (skb)
			return skb;
	}
	return NULL;
}

static struct sk_buff *prio_dequeue(struct Qdisc *sch)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	int prio;

	for (prio = 0; prio < q->bands; prio++) {
		struct Qdisc *qdisc = q->queues[prio];
		struct sk_buff *skb = qdisc_dequeue_peeked(qdisc);
		if (skb) {
			qdisc_bstats_update(sch, skb);
			sch->q.qlen--;
			#ifdef TX_HIGH_PRIO_DETECTION
			if (unlikely(prio == 0)) { // high priority traffic
				if ((strncmp(skb->dev->name, ALIASNAME_VC, 2)==0) || (strncmp(skb->dev->name, ALIASNAME_PTM, 3)==0)){
					if (skb->protocol == htons(ETH_P_IP) || skb->protocol == htons(ETH_P_PPP_SES)){
						//mac_len + proto_len + ipv4 flag offset;
						int offset = 12 + 2 + 9;
						// add pppoe header len
						if (skb->protocol == htons(ETH_P_PPP_SES))
							offset += 8;

						if (skb->data[offset] == IPPROTO_UDP)
							high_tx_count++;
					}
				}
					high_tx_count++;
			}
			else if (high_tx_active) {
				// lower priority send in active mode, do traffic limitation.
				// Apply to atm pvc since only adsl has very low upstream rate.
				if (strncmp(skb->dev->name, ALIASNAME_VC, 2)==0) {
					if (low_pkt_backlog >= backlog_max) {
						drop_count++;
						kfree_skb(skb);
						return (struct sk_buff *)DROP_MAGIC; // return to qdisc_restart()
					}
					else {
						low_pkt_backlog+=skb->len;
					}
				}
			}
			#endif
			return skb;
		}
	}
	return NULL;

}

static unsigned int prio_drop(struct Qdisc *sch)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	int prio;
	unsigned int len;
	struct Qdisc *qdisc;

	for (prio = q->bands-1; prio >= 0; prio--) {
		qdisc = q->queues[prio];
		if (qdisc->ops->drop && (len = qdisc->ops->drop(qdisc)) != 0) {
			sch->q.qlen--;
			return len;
		}
	}
	return 0;
}


static void
prio_reset(struct Qdisc *sch)
{
	int prio;
	struct prio_sched_data *q = qdisc_priv(sch);

	for (prio = 0; prio < q->bands; prio++)
		qdisc_reset(q->queues[prio]);
	sch->q.qlen = 0;
}

static void
prio_destroy(struct Qdisc *sch)
{
	int prio;
	struct prio_sched_data *q = qdisc_priv(sch);

	tcf_destroy_chain(&q->filter_list);
	for (prio = 0; prio < q->bands; prio++)
		qdisc_destroy(q->queues[prio]);
}

static int prio_tune(struct Qdisc *sch, struct nlattr *opt)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	struct tc_prio_qopt *qopt;
	int i;

	if (nla_len(opt) < sizeof(*qopt))
		return -EINVAL;
	qopt = nla_data(opt);

	if (qopt->bands > TCQ_PRIO_BANDS || qopt->bands < 2)
		return -EINVAL;

	for (i = 0; i <= TC_PRIO_MAX; i++) {
		if (qopt->priomap[i] >= qopt->bands)
			return -EINVAL;
	}

	sch_tree_lock(sch);
	q->bands = qopt->bands;
	memcpy(q->prio2band, qopt->priomap, TC_PRIO_MAX+1);

	for (i = q->bands; i < TCQ_PRIO_BANDS; i++) {
		struct Qdisc *child = q->queues[i];
		q->queues[i] = &noop_qdisc;
		if (child != &noop_qdisc) {
			qdisc_tree_decrease_qlen(child, child->q.qlen);
			qdisc_destroy(child);
		}
	}
	sch_tree_unlock(sch);

	for (i = 0; i < q->bands; i++) {
		if (q->queues[i] == &noop_qdisc) {
			struct Qdisc *child, *old;

			child = qdisc_create_dflt(sch->dev_queue,
						  &pfifo_qdisc_ops,
						  TC_H_MAKE(sch->handle, i + 1));
			if (child) {
				sch_tree_lock(sch);
				old = q->queues[i];
				q->queues[i] = child;

				if (old != &noop_qdisc) {
					qdisc_tree_decrease_qlen(old,
								 old->q.qlen);
					qdisc_destroy(old);
				}
				sch_tree_unlock(sch);
			}
		}
	}
	return 0;
}

static int prio_init(struct Qdisc *sch, struct nlattr *opt)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	int i;

	for (i = 0; i < TCQ_PRIO_BANDS; i++)
		q->queues[i] = &noop_qdisc;

	if (opt == NULL) {
		return -EINVAL;
	} else {
		int err;

		if ((err = prio_tune(sch, opt)) != 0)
			return err;
	}
	return 0;
}

static int prio_dump(struct Qdisc *sch, struct sk_buff *skb)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	unsigned char *b = skb_tail_pointer(skb);
	struct tc_prio_qopt opt;

	opt.bands = q->bands;
	memcpy(&opt.priomap, q->prio2band, TC_PRIO_MAX + 1);

	if (nla_put(skb, TCA_OPTIONS, sizeof(opt), &opt))
		goto nla_put_failure;

	return skb->len;

nla_put_failure:
	nlmsg_trim(skb, b);
	return -1;
}

static int prio_graft(struct Qdisc *sch, unsigned long arg, struct Qdisc *new,
		      struct Qdisc **old)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	unsigned long band = arg - 1;

	if (new == NULL)
		new = &noop_qdisc;

	sch_tree_lock(sch);
	*old = q->queues[band];
	q->queues[band] = new;
	qdisc_tree_decrease_qlen(*old, (*old)->q.qlen);
	qdisc_reset(*old);
	sch_tree_unlock(sch);

	return 0;
}

static struct Qdisc *
prio_leaf(struct Qdisc *sch, unsigned long arg)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	unsigned long band = arg - 1;

	return q->queues[band];
}

static unsigned long prio_get(struct Qdisc *sch, u32 classid)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	unsigned long band = TC_H_MIN(classid);

	if (band - 1 >= q->bands)
		return 0;
	return band;
}

static unsigned long prio_bind(struct Qdisc *sch, unsigned long parent, u32 classid)
{
	return prio_get(sch, classid);
}


static void prio_put(struct Qdisc *q, unsigned long cl)
{
}

static int prio_dump_class(struct Qdisc *sch, unsigned long cl, struct sk_buff *skb,
			   struct tcmsg *tcm)
{
	struct prio_sched_data *q = qdisc_priv(sch);

	tcm->tcm_handle |= TC_H_MIN(cl);
	tcm->tcm_info = q->queues[cl-1]->handle;
	return 0;
}

static int prio_dump_class_stats(struct Qdisc *sch, unsigned long cl,
				 struct gnet_dump *d)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	struct Qdisc *cl_q;

	cl_q = q->queues[cl - 1];
	if (gnet_stats_copy_basic(d, NULL, &cl_q->bstats) < 0 ||
	    gnet_stats_copy_queue(d, NULL, &cl_q->qstats, cl_q->q.qlen) < 0)
		return -1;

	return 0;
}

static void prio_walk(struct Qdisc *sch, struct qdisc_walker *arg)
{
	struct prio_sched_data *q = qdisc_priv(sch);
	int prio;

	if (arg->stop)
		return;

	for (prio = 0; prio < q->bands; prio++) {
		if (arg->count < arg->skip) {
			arg->count++;
			continue;
		}
		if (arg->fn(sch, prio + 1, arg) < 0) {
			arg->stop = 1;
			break;
		}
		arg->count++;
	}
}

static struct tcf_proto __rcu **prio_find_tcf(struct Qdisc *sch,
					      unsigned long cl)
{
	struct prio_sched_data *q = qdisc_priv(sch);

	if (cl)
		return NULL;
	return &q->filter_list;
}

static const struct Qdisc_class_ops prio_class_ops = {
	.graft		=	prio_graft,
	.leaf		=	prio_leaf,
	.get		=	prio_get,
	.put		=	prio_put,
	.walk		=	prio_walk,
	.tcf_chain	=	prio_find_tcf,
	.bind_tcf	=	prio_bind,
	.unbind_tcf	=	prio_put,
	.dump		=	prio_dump_class,
	.dump_stats	=	prio_dump_class_stats,
};

static struct Qdisc_ops prio_qdisc_ops __read_mostly = {
	.next		=	NULL,
	.cl_ops		=	&prio_class_ops,
	.id		=	"prio",
	.priv_size	=	sizeof(struct prio_sched_data),
	.enqueue	=	prio_enqueue,
	.dequeue	=	prio_dequeue,
	.peek		=	prio_peek,
	.drop		=	prio_drop,
	.init		=	prio_init,
	.reset		=	prio_reset,
	.destroy	=	prio_destroy,
	.change		=	prio_tune,
	.dump		=	prio_dump,
	.owner		=	THIS_MODULE,
};

#ifdef TX_HIGH_PRIO_DETECTION
static struct proc_dir_entry *pt_root;
static int status_proc_show(struct seq_file *f, void *data)
{
	seq_printf(f, "auto_detect = %d\n", auto_detect);
	seq_printf(f, "backlog = %d\n", backlog_max);
	seq_printf(f, "drop_count = %d\n", drop_count);
	seq_printf(f, "thred_high = %d\n", thred_high);
	seq_printf(f, "thred_low = %d\n", thred_low);
	seq_printf(f, "high_active = %d\n", high_tx_active);
	return 0;
}

static int status_proc_open(struct inode *inode, struct file *file) {
    return(single_open(file, status_proc_show, NULL));
}

static ssize_t status_proc_write(struct file *file, const char __user * userbuf, size_t count, loff_t * off) {
    return count;
}

static struct file_operations fops_proc_status = {
    .open     = status_proc_open,
    .read     = seq_read,
    .llseek   = seq_lseek,
    .release  = single_release,
    .write    = status_proc_write,
};

static int autodetect_proc_show(struct seq_file *f, void *data)
{
	seq_printf(f, "prio auto_detect = %d\n", auto_detect);
	return 0;
}

static int autodetect_proc_open(struct inode *inode, struct file *file) {
    return(single_open(file, autodetect_proc_show, NULL));
}

static ssize_t autodetect_proc_write(struct file *file, const char __user * buffer, size_t count, loff_t * off) {
	unsigned char val[32];

	if (count < 2 || count >= 32)
		return -EFAULT;
	
	if (buffer && !copy_from_user(&val[0], buffer, 32)) {
		val[count] = '\0';
		auto_detect = simple_strtol(val, NULL, 0);
		if (auto_detect == 0)
			high_tx_active = 0;
		printk("auto_detect=%d\n", auto_detect);
		return count;
	}else
		return -EFAULT;
}

static struct file_operations fops_proc_autodetect = {
    .open     = autodetect_proc_open,
    .read     = seq_read,
    .llseek   = seq_lseek,
    .release  = single_release,
    .write    = autodetect_proc_write,
};

static int highactive_proc_show(struct seq_file *f, void *data)
{
	seq_printf(f, "prio high_active = %d\n", high_tx_active);
	return 0;
}

static int highactive_proc_open(struct inode *inode, struct file *file) {
    return(single_open(file, highactive_proc_show, NULL));
}

static ssize_t highactive_proc_write(struct file *file, const char __user * buffer, size_t count, loff_t * off) {
	unsigned char val[32];

	if (count < 2 || count >= 32)
		return -EFAULT;
	
	if (auto_detect) {
		printk("Cannot modify high_active in auto_detect mode !\n");
		return count;
	}
	if (buffer && !copy_from_user(&val[0], buffer, 32)) {
		val[count] = '\0';
		high_tx_active = simple_strtol(val, NULL, 0);
		printk("high_active=%d\n", high_tx_active);
		return count;
	}else
		return -EFAULT;
}

static struct file_operations fops_proc_highactive = {
    .open     = highactive_proc_open,
    .read     = seq_read,
    .llseek   = seq_lseek,
    .release  = single_release,
    .write    = highactive_proc_write,
};

static int threshold_proc_show(struct seq_file *f, void *data)
{
	seq_printf(f, "prio threshold(high, low) = (%d, %d)\n", thred_high, thred_low);
	return 0;
}

static int threshold_proc_open(struct inode *inode, struct file *file) {
    return(single_open(file, threshold_proc_show, NULL));
}

static ssize_t threshold_proc_write(struct file *file, const char __user * buffer, size_t count, loff_t * off) {
	unsigned char val[32];
	int upper, lower;

	if (count < 2 || count >= 32)
		return -EFAULT;
	
	if (buffer && !copy_from_user(&val[0], buffer, 32)) {
		val[count] = '\0';
		if (sscanf(val, "%d %d", &upper, &lower) == 2) {
			if (upper < lower)
				goto ERROUT;
			thred_high = upper;
			thred_low = lower;
			printk("(high, low) = (%d, %d)\n", thred_high, thred_low);
		}
		else {
			goto ERROUT;
		}
		return count;
	}else
		return -EFAULT;
ERROUT:
	printk("Usage:\n");
	printk("	echo [high] [low]\n");
	return count;

}

static struct file_operations fops_proc_threshold = {
    .open     = threshold_proc_open,
    .read     = seq_read,
    .llseek   = seq_lseek,
    .release  = single_release,
    .write    = threshold_proc_write,
};

static int backlog_proc_show(struct seq_file *f, void *data)
{
	seq_printf(f, "prio backlog = %d\n", backlog_max);
	return 0;
}

static int backlog_proc_open(struct inode *inode, struct file *file) {
    return(single_open(file, backlog_proc_show, NULL));
}

static ssize_t backlog_proc_write(struct file *file, const char __user * buffer, size_t count, loff_t * off) {
	unsigned char val[32];

	if (count < 2 || count >= 32)
		return -EFAULT;
	
	if (buffer && !copy_from_user(&val[0], buffer, 32)) {
		val[count] = '\0';
		backlog_max = simple_strtol(val, NULL, 0);
		printk("backlog=%d\n", backlog_max);
		return count;
	}else
		return -EFAULT;
}

static struct file_operations fops_proc_backlog = {
    .open     = backlog_proc_open,
    .read     = seq_read,
    .llseek   = seq_lseek,
    .release  = single_release,
    .write    = backlog_proc_write,
};
#endif


static int __init prio_module_init(void)
{
#ifdef TX_HIGH_PRIO_DETECTION
	struct proc_dir_entry *pt_entry=NULL;
	
	pt_root = proc_mkdir("prio_ctrl", realtek_proc);
	pt_entry = proc_create_data("prio_backlog", 0644, pt_root, &fops_proc_backlog, NULL);
	if (!pt_entry) {
		printk("Realtek prio_backlog, create proc failed!\n");
	}
	pt_entry = proc_create_data("prio_status", 0644, pt_root, &fops_proc_status, NULL);
	if (!pt_entry) {
		printk("Realtek prio_status, create proc failed!\n");
	}
	pt_entry = proc_create_data("prio_autodetect", 0644, pt_root, &fops_proc_autodetect, NULL);
	if (!pt_entry) {
		printk("Realtek prio_autodetect, create proc failed!\n");
	}
	pt_entry = proc_create_data("prio_highactive", 0644, pt_root, &fops_proc_highactive, NULL);
	if (!pt_entry) {
		printk("Realtek prio_highactive, create proc failed!\n");
	}
	pt_entry = proc_create_data("prio_threshold", 0644, pt_root, &fops_proc_threshold, NULL);
	if (!pt_entry) {
		printk("Realtek prio_threshold, create proc failed!\n");
	}
	// timer for 1 sec. periodically
	init_timer(&prio_timer);
	prio_timer.data = prio_dummy;
	prio_timer.function = prio_tm_function;
	prio_timer.expires = jiffies + 100;
	add_timer(&prio_timer);
	auto_detect = 1;
#endif
	return register_qdisc(&prio_qdisc_ops);
}

static void __exit prio_module_exit(void)
{
#ifdef TX_HIGH_PRIO_DETECTION
	remove_proc_entry("prio_backlog", pt_root);
	remove_proc_entry("prio_status", pt_root);
	remove_proc_entry("prio_autodetect", pt_root);
	remove_proc_entry("prio_highactive", pt_root);
	remove_proc_entry("prio_threshold", pt_root);
#endif
	unregister_qdisc(&prio_qdisc_ops);
}

module_init(prio_module_init)
module_exit(prio_module_exit)

MODULE_LICENSE("GPL");
