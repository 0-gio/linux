// SPDX-License-Identifier: (BSD-2-Clause OR GPL-2.0)

/*
 * vim:set noexpandtab shiftwidth=8 tabstop=8 fileencoding=utf-8:
 *
 * (C) 2025 AVM GmbH <info@avm.de>
 *
 * This code is released using a dual license strategy: BSD/GPL
 * You can choose the licence that better fits your requirements.
 *
 * Released under the terms of 2-clause BSD License
 * Released under the terms of GNU General Public License Version 2.0
 *
 * ---------------------------------------------------------------------------
 *
 * Note: on Broadcom Devices, all netdevices will be handled by packet
 *       acceleration. Therefor packet accelaration will not create
 *       packet acceleration sessions, if trace is active.
 */


#define MODNAME "kskbtrace"
#define pr_fmt(fmt) MODNAME ": " fmt

#include <linux/types.h>
#include <linux/kconfig.h>
#include <linux/version.h> // LINUX_VERSION_CODE
#include <linux/init.h>
#include <linux/slab.h>    // kzmalloc

#include <linux/netdevice.h>
#include <linux/skbuff.h>

#include <linux/if_arp.h> // ARPHRD_*
#ifndef ARPHRD_RAWIP      // Linux kernel < 4.14
#define ARPHRD_RAWIP 519
#endif
#include <linux/if_vlan.h> // skb_vlan_tag_*

#include <linux/ppp_defs.h> // PPP_HDRLEN
#include <linux/atmclip.h>  // RFC1483LLC_LEN
#include <linux/miscdevice.h>

#ifdef CONFIG_AVM_SAMMEL
#include <avm/compat/proc_fs.h>
#else
#include <linux/proc_fs.h>
#endif

/* self */
#include "include/avm/pa/kskbtrace.h"
#include "include/uapi/avm/avm_pa/kskbtrace_ioctl.h"

/* --------------------------------------------------------------------- */

#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 0, 0)
#define skb_vlan_tag_get     vlan_tx_tag_get
#define skb_vlan_tag_present vlan_tx_tag_present
#endif

/* --------------------------------------------------------------------- */

#define KSKBTRACE_DEV_TX_QUEUE_LEN 0

struct tap_priv {
	struct list_head list;
	struct skb_tap pub;
	char name[KSKBTRACE_NAMSIZ];
	const char *type;
	char descr_or_ifname[KSKBTRACE_DESCSIZ];
	int pcapencap;
	char trace_ifname[IFNAMSIZ + 1];
	atomic_t open_devs;
	bool cfgcomplete;
	bool autoactivate;
	/* */
	struct net_device *trace_dev;
	struct proc_dir_entry *proc_dir;
};

#define to_tap_priv(_pub) container_of(_pub, struct tap_priv, pub)

/* --------------------------------------------------------------------- */

static struct {
	struct mutex list_lock;
	struct kmem_cache *cache;
	unsigned long tracepoint_count;
	struct list_head tracepoint_list;
	struct proc_dir_entry *proc_root;
	struct proc_dir_entry *taps_root;
} glob;

/* --------------------------------------------------------------------- */
/* -------- trace net devices ------------------------------------------ */
/* --------------------------------------------------------------------- */

static int kskbtrace_net_open(struct net_device *dev)
{
	netif_tx_start_all_queues(dev);
	return 0;
}

static int kskbtrace_net_close(struct net_device *dev)
{
	netif_tx_stop_all_queues(dev);
	return 0;
}

/* net context */
static int kskbtrace_net_xmit(struct sk_buff *skb, struct net_device *dev)
{
	dev->stats.tx_bytes += skb->len;
	dev->stats.tx_packets++;
	kfree_skb(skb);
	return 0;
}

static struct net_device_stats *kskbtrace_net_stats(struct net_device *dev)
{
	return &dev->stats;
}

static struct net_device_ops kskbtrace_net_ops = {
	.ndo_open = kskbtrace_net_open,
	.ndo_stop = kskbtrace_net_close,
	.ndo_start_xmit = kskbtrace_net_xmit,
	.ndo_get_stats = kskbtrace_net_stats,
};

/* --------------------------------------------------------------------- */

static void kskbtrace_init_net_ether(struct net_device *dev)
{
	dev->netdev_ops = &kskbtrace_net_ops;
	dev->type = ARPHRD_ETHER;
	dev->hard_header_len = ETH_HLEN;
	dev->mtu = ETH_DATA_LEN;
	dev->addr_len = ETH_ALEN;
	dev->tx_queue_len = KSKBTRACE_DEV_TX_QUEUE_LEN;
	dev->flags = IFF_BROADCAST | IFF_MULTICAST;

	memset(dev->broadcast, 0xFF, ETH_ALEN);
#if LINUX_VERSION_CODE > KERNEL_VERSION(4, 11, 9)
	dev->needs_free_netdev = true;
#else
	dev->destructor = free_netdev;
#endif
}

static void kskbtrace_init_net_ppp(struct net_device *dev)
{
	dev->netdev_ops = &kskbtrace_net_ops;
	dev->type = ARPHRD_PPP;
	dev->hard_header_len = PPP_HDRLEN;
	dev->mtu = PPP_MRU;
	dev->addr_len = 0;
	dev->tx_queue_len = KSKBTRACE_DEV_TX_QUEUE_LEN;
	dev->flags = IFF_POINTOPOINT | IFF_NOARP | IFF_MULTICAST;
#if LINUX_VERSION_CODE > KERNEL_VERSION(4, 11, 9)
	dev->needs_free_netdev = true;
#else
	dev->destructor = free_netdev;
#endif
}

static void kskbtrace_init_net_rawip(struct net_device *dev)
{
	dev->netdev_ops = &kskbtrace_net_ops;
	dev->type = ARPHRD_RAWIP;
	dev->hard_header_len = 0;
	dev->mtu = 1500;
	dev->addr_len = 0;
	dev->tx_queue_len = KSKBTRACE_DEV_TX_QUEUE_LEN;
	dev->flags = IFF_POINTOPOINT | IFF_NOARP | IFF_MULTICAST;
#if LINUX_VERSION_CODE > KERNEL_VERSION(4, 11, 9)
	dev->needs_free_netdev = true;
#else
	dev->destructor = free_netdev;
#endif
}

static void kskbtrace_init_net_atm(struct net_device *dev)
{
	dev->netdev_ops = &kskbtrace_net_ops;
	dev->type = ARPHRD_ATM;
	dev->hard_header_len = 10;
	dev->mtu = RFC1626_MTU;
	dev->addr_len = 0;
	dev->tx_queue_len = KSKBTRACE_DEV_TX_QUEUE_LEN;
	dev->flags = IFF_POINTOPOINT | IFF_NOARP | IFF_MULTICAST;

	memset(dev->broadcast, 0xFF, ETH_ALEN);
#if LINUX_VERSION_CODE > KERNEL_VERSION(4, 11, 9)
	dev->needs_free_netdev = true;
#else
	dev->destructor = free_netdev;
#endif
}

static rx_handler_result_t kskbtrace_rx_handler_drop(struct sk_buff **pskb)
{
	struct sk_buff *skb = *pskb;

	skb = skb_share_check(skb, GFP_ATOMIC);
	if (unlikely(!skb))
		return RX_HANDLER_CONSUMED;
	kfree_skb(skb);
	return RX_HANDLER_CONSUMED;
}

static struct net_device *kskbtrace_alloc_device(int pcapencap, const char *ifname)
{
	struct net_device *dev;
	void (*setup)(struct net_device *) = NULL;
	int err;

	switch (pcapencap) {
	case PCAP_ENCAP_ETHER:
		setup = kskbtrace_init_net_ether;
		break;
	case PCAP_ENCAP_PPP:
		setup = kskbtrace_init_net_ppp;
		break;
	case PCAP_ENCAP_IP:
		setup = kskbtrace_init_net_rawip;
		break;
	case PCAP_ENCAP_RFC1483:
		setup = kskbtrace_init_net_atm;
		break;
	}

	if (setup == NULL) {
		pr_err("unsupported pcapencap %d\n", pcapencap);
		return NULL;
	}

	if (ifname == NULL)
		ifname = "trace%d";

	if ((dev = alloc_netdev(0, ifname, NET_NAME_UNKNOWN, setup)) == NULL) {
		pr_err("alloc_netdev(%s) failed\n", ifname);
		return NULL;
	}

	err = register_netdevice(dev);
	if (err) {
		pr_err("register_netdev(%s) failed\n", ifname);
		free_netdev(dev);
		return NULL;
	}

	(void) netdev_rx_handler_register(dev, kskbtrace_rx_handler_drop, NULL);

	pr_info("device %s registered, pcapencap %d\n", dev->name, pcapencap);
	return dev;
}

/* --------------------------------------------------------------------- */
/* -------- local kskbtracepoint functions ----------------------------- */
/* --------------------------------------------------------------------- */

/* for ioctl */
static struct tap_priv *kskbtrace_find(const char *name)
{
	struct tap_priv *p;

	list_for_each_entry(p, &glob.tracepoint_list, list) {
		if (strcmp(name, p->name) == 0)
			return p;
	}
	return NULL;
}

static int kskbtrace_activate(struct skb_tap *tracepoint)
{
	struct tap_priv *p = to_tap_priv(tracepoint);

	ASSERT_RTNL();

	if (p->trace_dev)
		return 0;

	p->trace_dev =
		kskbtrace_alloc_device(p->pcapencap, p->trace_ifname[0] ? p->trace_ifname : NULL);

	return p->trace_dev ? 0 : -ENOMEM;
}

static int kskbtrace_deactivate(struct skb_tap *tracepoint)
{
	struct tap_priv *p = to_tap_priv(tracepoint);

	ASSERT_RTNL();

	if (!p->trace_dev)
		return -ENOENT;

	if (p->autoactivate) {
		dev_close(p->trace_dev);
	} else {
		netdev_rx_handler_unregister(p->trace_dev);
		unregister_netdevice(p->trace_dev);
	}

	return 0;
}

/* --------------------------------------------------------------------- */
/* -------- helper list_add_sorted ------------------------------------- */
/* --------------------------------------------------------------------- */

static void list_add_sorted(void *priv,
                            struct list_head *entry,
                            struct list_head *head,
                            int (*cmp)(void *priv, struct list_head *a, struct list_head *b))
{
	struct list_head *pos;
	list_for_each(pos, head) {
		if (cmp(priv, pos, entry) > 0) {
			list_add_tail(entry, pos);
			return;
		}
	}
	list_add_tail(entry, head);
}

static inline int kskbtrace_list_cmp(void *priv, struct list_head *a, struct list_head *b)
{
	struct tap_priv *ap = list_entry(a, struct tap_priv, list);
	struct tap_priv *bp = list_entry(b, struct tap_priv, list);
	int rc;

	rc = strcmp(ap->type, bp->type);
	if (rc == 0)
		return strcmp(ap->name, bp->name);
	return rc;
}

static int kskbtrace_proc_tap_show(struct seq_file *s, void *_p)
{
	struct tap_priv *p = s->private;

	if (!p->trace_dev)
		return -EAGAIN;

	seq_printf(s, "%s", p->trace_dev->name);

	return 0;
}

static int kskbtrace_proc_open_tap(struct inode *inode, struct file *file)
{
	struct tap_priv *p = pde_data(inode);

	atomic_inc(&p->open_devs);

	/* access p via file->private_data->private */
	return single_open(file, kskbtrace_proc_tap_show, p);
}

static ssize_t kskbtrace_proc_write_tap(struct file *file,
                                        const char __user *buffer,
                                        size_t count,
                                        loff_t *offset)
{
	struct seq_file *m = file->private_data;
	struct tap_priv *p = m->private;
	char buf[33];
	int err = 0;
	char *s;

	memset(buf, 0, sizeof(buf));
	if (copy_from_user(buf, buffer, min(count, sizeof(buf)-1)))
		return -EFAULT;

	/* strip trailing newline typically added by echo */
	if ((s = strrchr(buf, '\n')) && *(s+1) == '\0')
		*s = '\0';

	rtnl_lock();
	if (!strcmp(buf, "enable")) {
		err = kskbtrace_activate(&p->pub);
	} else if (!strcmp(buf, "activate")) {
		if (!p->trace_dev)
			err = kskbtrace_activate(&p->pub);
		if (!err) {
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 0, 0)
			err = dev_open(p->trace_dev);
#else
			/* see mainline commit 00f54e68924ea */
			err = dev_open(p->trace_dev, NULL);
#endif
		}
	} else if (!strcmp(buf, "disable")) {
		err = kskbtrace_deactivate(&p->pub);
	} else {
		err = -EINVAL;
	}
	rtnl_unlock();

	if (!err) /* allow read() once after toggling */
		*offset = 0;

	return err ?: count;
}

static int kskbtrace_proc_release_tap(struct inode *inode, struct file *file)
{
	struct seq_file *m = file->private_data;
	struct tap_priv *p = m->private;
	int err = 0;

	if (!atomic_dec_and_test(&p->open_devs))
		return 0;

	rtnl_lock();
	if (p->trace_dev)
		err = kskbtrace_deactivate(&p->pub);
	rtnl_unlock();

	return err ?: single_release(inode, file);
}

static const struct proc_ops kskbtrace_proc_ops_tap_ctrl = {
	.proc_open    = kskbtrace_proc_open_tap,
	.proc_read    = seq_read,
	.proc_write   = kskbtrace_proc_write_tap,
	.proc_lseek   = seq_lseek,
	.proc_release = kskbtrace_proc_release_tap,
};

static int _kskbtrace_oneline_show(struct seq_file *s, void *_p)
{
	struct tap_priv *p = _p;

	seq_printf(s,
		   "%s;%s;%s;%d;%d;%s\n",
		   p->name,
		   p->type ? p->type : "none",
		   p->trace_dev ? p->trace_dev->name : "-",
		   p->autoactivate,
		   p->pub.enabled,
		   p->descr_or_ifname);

	return 0;
}

static int kskbtrace_proc_online_show(struct seq_file *s, void *_p)
{
	return _kskbtrace_oneline_show(s, s->private);
}

static int kskbtrace_proc_open_oneline(struct inode *inode, struct file *file)
{
	struct tap_priv *p = pde_data(inode);

	return single_open(file, kskbtrace_proc_online_show, p);
}

static const struct proc_ops kskbtrace_proc_ops_tap_oneline = {
	.proc_open    = kskbtrace_proc_open_oneline,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = single_release,
};

/* --------------------------------------------------------------------- */
/* -------- export ----------------------------------------------------- */
/* --------------------------------------------------------------------- */

static int create_proc_entries(struct tap_priv *p)
{
	struct proc_dir_entry *e;

	atomic_set(&p->open_devs, 0);

	p->proc_dir = proc_mkdir(p->name, glob.taps_root);
	if (!p->proc_dir) {
		pr_err("Failed to crate tap directory %s\n", p->name);
		return -ENOMEM;
	}

	e = proc_create_data("control", 0666, p->proc_dir, &kskbtrace_proc_ops_tap_ctrl, p);
	if (!e) {
		pr_err("Failed to crate tap file %s\n", p->name);
		return -ENOMEM;
	}

	e = proc_create_data("oneline", 0666, p->proc_dir, &kskbtrace_proc_ops_tap_oneline, p);
	if (!e) {
		pr_err("Failed to crate tap file %s\n", p->name);
		return -ENOMEM;
	}

	return 0;
}

struct skb_tap *kskbtrace_alloc(const char *format, ...)
{
	struct tap_priv *p = kmem_cache_zalloc(glob.cache, GFP_KERNEL);
	va_list args;

	if (p == NULL) {
		pr_err("%s: alloc failed\n", __func__);
		return NULL;
	}

	INIT_LIST_HEAD(&p->list);

	va_start(args, format);
	vsnprintf(p->name, KSKBTRACE_NAMSIZ, format, args);
	va_end(args);

	p->type = "unknown";

	p->pub.enabled = false;
	mutex_lock(&glob.list_lock);
	if (create_proc_entries(p))
		goto err_locked;
	glob.tracepoint_count++;
	list_add_sorted(NULL, &p->list, &glob.tracepoint_list, kskbtrace_list_cmp);
	mutex_unlock(&glob.list_lock);

	return &p->pub;

err_locked:
	proc_remove(p->proc_dir);
	mutex_unlock(&glob.list_lock);
	kmem_cache_free(glob.cache, p);

	return NULL;
}
EXPORT_SYMBOL(kskbtrace_alloc);

int kskbtrace_set_type(struct skb_tap *tracepoint, const char *type)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	if (p->trace_dev)
		return -EBUSY;
	p->type = type;
	return 0;
}
EXPORT_SYMBOL(kskbtrace_set_type);

int kskbtrace_set_descr_or_ifname(struct skb_tap *tracepoint, const char *descr_or_ifname)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	/* allow to change in every state */
	snprintf(p->descr_or_ifname, sizeof(p->descr_or_ifname), "%s", descr_or_ifname);
	return 0;
}
EXPORT_SYMBOL(kskbtrace_set_descr_or_ifname);

int kskbtrace_set_pcapencap(struct skb_tap *tracepoint, int pcapencap)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	if (p->trace_dev)
		return -EBUSY;
	p->pcapencap = pcapencap;
	return 0;
}
EXPORT_SYMBOL(kskbtrace_set_pcapencap);

int kskbtrace_set_static_trace_ifname(struct skb_tap *tracepoint, const char *format, ...)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	va_list args;

	if (p->trace_dev)
		return -EBUSY;
	va_start(args, format);
	vsnprintf(p->trace_ifname, sizeof(p->trace_ifname), format, args);
	va_end(args);
	return 0;
}
EXPORT_SYMBOL(kskbtrace_set_static_trace_ifname);

int kskbtrace_set_autoactivate(struct skb_tap *tracepoint, bool enable)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	if (p->trace_dev)
		return -EBUSY;
	p->autoactivate = enable;
	return 0;
}
EXPORT_SYMBOL(kskbtrace_set_autoactivate);

int kskbtrace_cfgcomplete(struct skb_tap *tracepoint, bool enable)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	int err = 0;

	rtnl_lock();

	p->cfgcomplete = enable;
	if (p->autoactivate)
		err = kskbtrace_activate(tracepoint);

	rtnl_unlock();
	return err;
}
EXPORT_SYMBOL(kskbtrace_cfgcomplete);


void kskbtrace_free(struct skb_tap *tracepoint)
{
	struct tap_priv *p = to_tap_priv(tracepoint);

	rtnl_lock();
	p->autoactivate = false;
	(void) kskbtrace_deactivate(tracepoint);
	rtnl_unlock();

	mutex_lock(&glob.list_lock);
	proc_remove(p->proc_dir);
	list_del(&p->list);
	glob.tracepoint_count--;
	mutex_unlock(&glob.list_lock);

	kmem_cache_free(glob.cache, p);
}
EXPORT_SYMBOL(kskbtrace_free);

void _kskbtrace_send(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	struct net_device *dev = p->trace_dev;
	struct sk_buff *nskb;
	bool vlan_tag_present = false;
	bool use_skb_copy = skb_mode == KSKB_T_COPY;

	if (dev == NULL)
		return;

	if ((dev->flags & IFF_UP) == 0)
		return;

	if (skb_vlan_tag_present(skb)) {
		use_skb_copy = true;
		vlan_tag_present = true;
	}

	if (use_skb_copy) {
		nskb = skb_copy(skb, GFP_ATOMIC);
	} else {
		nskb = skb_clone(skb, GFP_ATOMIC);
	}

	if (nskb == NULL) {
		dev->stats.tx_errors++;
		return;
	}

	/** Insert the VLAN tag into @skb as part of the payload */
	if (vlan_tag_present) {
		nskb = vlan_insert_tag_set_proto(nskb, nskb->vlan_proto, skb_vlan_tag_get(nskb));
		if (nskb == NULL) {
			dev->stats.tx_errors++;
			return;
		}
	}

	nskb->dev = dev;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 7, 0)
	dev->stats.tx_bytes += nskb->len;
	dev->stats.tx_packets++;
	dev_queue_xmit_nit(nskb, dev);
	// dev_queue_xmit_nit() calls skb_clone it self, need to free skb
	dev_kfree_skb(nskb);
#else
	// kskbtrace_net_xmit() will increment counter
	dev_queue_xmit(nskb);
#endif
}
EXPORT_SYMBOL(_kskbtrace_send);

void _kskbtrace_receive(struct skb_tap *tracepoint, struct sk_buff *skb, enum skb_transfer_mode skb_mode)
{
	struct tap_priv *p = to_tap_priv(tracepoint);
	struct net_device *dev = p->trace_dev;
	struct sk_buff *nskb;
	bool use_skb_copy = skb_mode == KSKB_T_COPY;

	if (dev == NULL)
		return;

	if ((dev->flags & IFF_UP) == 0)
		return;

	if (use_skb_copy) {
		nskb = skb_copy(skb, GFP_ATOMIC);
	} else {
		nskb = skb_clone(skb, GFP_ATOMIC);
	}
	if (nskb == NULL) {
		dev->stats.rx_dropped++;
		return;
	}

	if (skb_vlan_tag_present(nskb)) {
		nskb = vlan_insert_tag_set_proto(nskb, skb->vlan_proto, skb_vlan_tag_get(nskb));
		if (nskb == NULL) {
			pr_err("%s: receive: resize failed (vlan)\n", p->name);
			dev->stats.rx_errors++;
			return;
		}
	}
	nskb->dev = dev;
	dev->stats.rx_bytes += nskb->len;
	dev->stats.rx_packets++;
	netif_rx(nskb);
}
EXPORT_SYMBOL(_kskbtrace_receive);

/* --------------------------------------------------------------------- */
/* -------- /proc ------------------------------------------------------ */
/* --------------------------------------------------------------------- */

static void *kskbtrace_seq_start(struct seq_file *s, loff_t *pos)
{
	return seq_list_start(&glob.tracepoint_list, *pos);
}

static void *kskbtrace_seq_next(struct seq_file *s, void *v, loff_t *pos)
{
	return seq_list_next(v, &glob.tracepoint_list, pos);
}

static int kskbtrace_seq_show_oneline(struct seq_file *s, void *v)
{
	return _kskbtrace_oneline_show(s, list_entry(v, struct tap_priv, list));
}

static int kskbtrace_seq_show_verbose(struct seq_file *s, void *v)
{
	struct tap_priv *p;

	p = list_entry(v, struct tap_priv, list);

	pr_err("%s\n", __func__);

	seq_printf(s, "%s:\n", p->name);
	seq_printf(s, "    %-16s: %s\n", "cfgcomplete", p->cfgcomplete ? "yes" : "no");
	seq_printf(s, "    %-16s: %s\n", "autoactivate", p->autoactivate ? "yes" : "no");
	seq_printf(s, "    %-16s: %s\n", "enabled", p->pub.enabled ? "yes" : "no");
	seq_printf(s, "    %-16s: %s\n", "type", p->type ? p->type : "<undefined>");
	seq_printf(s, "    %-16s: %s\n", "descr/ifname",
	                                 p->descr_or_ifname[0] ? p->descr_or_ifname : "-");
	seq_printf(s, "    %-16s: %s (%d)\n", "PCAP encap",
	                                      kskbtrace_pcapencap2str(p->pcapencap),
	                                      p->pcapencap);
	seq_printf(s, "    %-16s: %s\n", "ifname",
		                         p->trace_ifname[0] ? p->trace_ifname : "<undefined>");

	if (p->trace_dev == NULL) {
		seq_printf(s, "    %-16s: <nodev>\n", "dev");
	} else {
		seq_printf(s, "    %-16s: %s %s\n", "dev",
		                                    p->trace_dev->name,
		                                    (p->trace_dev->flags & IFF_UP) ? "up" : "down");
	}

	return 0;
}

static void kskbtrace_seq_stop(struct seq_file *seq, void *v)
{
}

static struct seq_operations kskbtrace_seq_oneline = {
	.start = kskbtrace_seq_start,
	.next  = kskbtrace_seq_next,
	.stop  = kskbtrace_seq_stop,
	.show  = kskbtrace_seq_show_oneline,
};

static int kskbtrace_proc_seq_open_oneline(struct inode *inode, struct file *file)
{
	return seq_open(file, &kskbtrace_seq_oneline);
}

static const struct proc_ops kskbtrace_proc_ops_oneline = {
	.proc_open    = kskbtrace_proc_seq_open_oneline,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = seq_release,
};

static struct seq_operations kskbtrace_seq_verbose = {
	.start = kskbtrace_seq_start,
	.next  = kskbtrace_seq_next,
	.stop  = kskbtrace_seq_stop,
	.show  = kskbtrace_seq_show_verbose,
};

static int kskbtrace_proc_open_verbose(struct inode *inode, struct file *file)
{
	return seq_open(file, &kskbtrace_seq_verbose);
}

static const struct proc_ops kskbtrace_proc_ops_verbose = {
	.proc_open    = kskbtrace_proc_open_verbose,
	.proc_read    = seq_read,
	.proc_lseek   = seq_lseek,
	.proc_release = seq_release,
};

/* --------------------------------------------------------------------- */
/* -------- /dev/kskbtracepoint ---------------------------------------- */
/* --------------------------------------------------------------------- */

static int kskbtrace_open(struct inode *inode, struct file *file)
{
	return 0;
}

static int kskbtrace_release(struct inode *inode, struct file *file)
{
	return 0;
}

static long kskbtrace_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
	int err;

	switch (cmd) {
	case KSKBTRACE_START:
	case KSKBTRACE_STOP: {
		struct kskbtrace_startstop_struct sscmd;
		struct tap_priv *p;
		int start = cmd == KSKBTRACE_START;

		err = copy_from_user(&sscmd, (const void __user *) arg, sizeof(sscmd));
		if (err)
			return -EFAULT;

		sscmd.name[sizeof(sscmd.name) - 1] = 0;
		sscmd.trace_ifname[0] = 0;
		p = kskbtrace_find(sscmd.name);
		if (p == NULL || !p->cfgcomplete)
			return -ESRCH;

		rtnl_lock();

		if (start) {
			err = kskbtrace_activate(&p->pub);
			if (!err)
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 0, 0)
				dev_open(p->trace_dev);
#else
				/* see mainline commit 00f54e68924ea */
				dev_open(p->trace_dev, NULL);
#endif
		} else {
			err = kskbtrace_deactivate(&p->pub);
		}

		rtnl_unlock();
		if (err)
			return err;
		if (p->trace_dev)
			snprintf(sscmd.trace_ifname,
			         sizeof(sscmd.trace_ifname),
			         "%s",
			         p->trace_dev->name);

		if (copy_to_user((void __user *) arg, &sscmd, sizeof(sscmd)))
			return -EFAULT;

		return 0;
	}
	}
	return -EINVAL;
}

static struct file_operations kskbtrace_fops = {
	.open = kskbtrace_open,
	.release = kskbtrace_release,
	.unlocked_ioctl = kskbtrace_ioctl,
};

static struct miscdevice kskbtrace_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "kskbtrace",
	.fops = &kskbtrace_fops,
};

/* --------------------------------------------------------------------- */

static int kskbtrace_netdev_notifier_event(struct notifier_block *notifier,
                                           unsigned long event,
                                           void *ptr)
{
	struct net_device *dev =
		netdev_notifier_info_to_dev((const struct netdev_notifier_info *) ptr);
	struct tap_priv *p;

	list_for_each_entry(p, &glob.tracepoint_list, list) {
		if (p->trace_dev == dev) {
			switch (event) {
			case NETDEV_UNREGISTER:
				p->pub.enabled = false;
				p->trace_dev = NULL;
				break;
			case NETDEV_DOWN:
				p->pub.enabled = false;
				break;
			case NETDEV_REGISTER:
				break;
			case NETDEV_UP:
				p->pub.enabled = true;
				break;
			}

			return NOTIFY_DONE;
		}
	}

	return NOTIFY_DONE;
}

static struct notifier_block kskbtrace_netdev_notifier = {
	.notifier_call = kskbtrace_netdev_notifier_event
};

/* --------------------------------------------------------------------- */
/* -------- init & exit ------------------------------------------------ */
/* --------------------------------------------------------------------- */

static void kskbtrace_exit_module(void);
static int __init kskbtrace_init_module(void)
{
	struct proc_dir_entry *e;
	int err;

	mutex_init(&glob.list_lock);
	INIT_LIST_HEAD(&glob.tracepoint_list);
	glob.tracepoint_count = 0;

	glob.proc_root = proc_mkdir(MODNAME, NULL);
	if (!glob.proc_root) {
		pr_err("Failed to create proc directory %s\n", MODNAME);
		err = -ENOMEM;
		goto err_out;
	}

	glob.taps_root = proc_mkdir("taps", glob.proc_root);
	if (!glob.taps_root) {
		pr_err("Failed to create proc directory %s/taps\n", MODNAME);
		err = -ENOMEM;
		goto err_out;
	}

	e = proc_create("oneline", 0666, glob.proc_root, &kskbtrace_proc_ops_oneline);
	if (!e) {
		pr_err("Failed to create proc file %s\n", MODNAME);
		err = -ENOMEM;
		goto err_out;
	}

	e = proc_create("verbose", 0666, glob.proc_root, &kskbtrace_proc_ops_verbose);
	if (!e) {
		pr_err("Failed to create proc file %s\n", MODNAME);
		err = -ENOMEM;
		goto err_out;
	}

	glob.cache = kmem_cache_create("kskbtrace_cache",
					sizeof(struct tap_priv),
					0,
					0,
					NULL);
	if (!glob.cache) {
		pr_err("Failed to create kmem_cache\n");
		err = -ENOMEM;
		goto err_out;
	}

	err = misc_register(&kskbtrace_dev);
	if (err) {
		pr_err("Failed to register misc device %s\n", kskbtrace_dev.name);
		goto err_out;
	}

	err = register_netdevice_notifier(&kskbtrace_netdev_notifier);
	if (err) {
		pr_err("Failed to register netdev notifier\n");
		goto err_out;
	}

	pr_info("loaded\n");
	return 0;

err_out:
	kskbtrace_exit_module();
	return err;
}

static void kskbtrace_exit_module(void)
{
	unregister_netdevice_notifier(&kskbtrace_netdev_notifier);
	misc_deregister(&kskbtrace_dev);

	proc_remove(glob.proc_root);

	kmem_cache_destroy(glob.cache);
	glob.cache = NULL;
	pr_info("loaded\n");
}

__initcall(kskbtrace_init_module);
__exitcall(kskbtrace_exit_module);
