#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/list.h>
#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

struct nla_priv {
	struct sock* sk;
	struct semaphore mutex;
	struct list_head tx_protocols;
	struct list_head rx_protocols;
	struct proc_dir_entry *proc;
};
static struct nla_priv* priv = NULL;

/*-----------------------------------------------------------------------------* \
 * Access to global variables
\*-----------------------------------------------------------------------------*/
struct sock* nla_getsock(void)
{
	return priv->sk;
}

struct proc_dir_entry *nla_get_proc(void)
{
	return priv->proc;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/
static int nla_protocols_init(struct nla_priv* p)
{
	INIT_LIST_HEAD(&priv->rx_protocols);
	INIT_LIST_HEAD(&priv->tx_protocols);

	nla_l2_init();
	nla_l3_init();
	nla_l4_init();
	nla_l7_init();
	return 0;
}

static int nla_protocols_deinit(struct nla_priv* p)
{
	struct packet_type *pos, *next;
	down(&priv->mutex);
	list_for_each_entry_safe(pos, next, &priv->tx_protocols, list) {
		print_info("release tx_protocol: type 0x%x: 0x%p", pos->type, pos->func);
		list_del(&pos->list);
		kfree(pos);
	}
	list_for_each_entry_safe(pos, next, &priv->rx_protocols, list) {
		print_info("release rx_protocol: type 0x%x: 0x%p", pos->type, pos->func);
		list_del(&pos->list);
		kfree(pos);
	}
	up(&priv->mutex);
	return 0;
}

void nla_add_pack(struct packet_type *pt, unsigned dir)
{
	if (!pt || !pt->func) {
		print_warn("unable to add_pack: %p/%p", pt, pt ? pt->func : NULL);
		return;
	}
	print_info("add protocol handler: type 0x%x: dir: %s 0x%p",
		   pt->type, str_nla_direction(dir), pt->func);

	down(&priv->mutex);
	switch (dir) {
	case NLA_DIRECTION_RX:
		list_add(&pt->list, &priv->rx_protocols);
		break;
	case NLA_DIRECTION_TX:
		list_add(&pt->list, &priv->tx_protocols);
		break;
	}
	up(&priv->mutex);
}

static int nla_pckt_trx(struct sk_buff* skb, unsigned dir)
{
	struct packet_type *pt = NULL;
	struct list_head* list = NULL;
	int res = -EPROTO;

	if (!skb)
		return -EFAULT;

	switch (dir) {
	case NLA_DIRECTION_RX:
		list = &priv->rx_protocols;
		break;
	case NLA_DIRECTION_TX:
		list = &priv->tx_protocols;
		break;
	default:
		return -EFAULT;
	}

	list_for_each_entry(pt, list, list) {
		if (pt->type == skb->protocol) {
			print_trace("protocol handler (%x) found: type 0x%x, func %p",
				    dir, pt->type, pt->func);
			res = pt->func(skb, NULL, pt, NULL);
			break;
		}
	}

	if (res && res != -EINTR)
		print_info("unknown protocol: 0x%x. %d bytes dropped. Memleak possible",
			   skb->protocol, skb->len);
	return res;
}

int nla_pckt_tx(struct sk_buff *skb)
{
	return nla_pckt_trx(skb, NLA_DIRECTION_TX);
}

int nla_pckt_rx(struct sk_buff *skb)
{
	return nla_pckt_trx(skb, NLA_DIRECTION_RX);
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
struct sk_buff* nla_netif_tx(struct nla_session *s)
{
	if (!s || !s->txq || !s->txq->get)
		return NULL;
	s->netif_tx_pkts++;
	return s->txq->get(s->txq, GFP_ATOMIC);
}

void nla_netif_rx(struct nla_session *s, struct sk_buff* skb)
{
	if (!s || !skb)
		return;

	s->netif_rx_pkts++;

	/* throw the skb away for now */
	nla_kfree_skb(skb, GFP_ATOMIC);
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/
static int nla_proc_init(struct nla_priv* p)
{
	/* proc support */
	priv->proc = proc_mkdir("nlaudio", NULL);
	if (!priv->proc)
		return -EFAULT;

	return 0;
}

static int nla_proc_deinit(struct nla_priv* p)
{
	/* unregister proc */
	print_debug("remove %s", priv->proc->name);
	remove_proc_entry(priv->proc->name, NULL);
	priv->proc = NULL;
	return 0;
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/
int __init nla_init(void)
{
	print_debug("Starting...");

	priv = kzalloc(sizeof(*priv), GFP_KERNEL);
	if (!priv) {
		print_error("unable to alloc memory");
		return -ENOMEM;
	}

	init_MUTEX(&priv->mutex);

	priv->sk = netlink_kernel_create(
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
		NETLINK_AUDIO, 0, /* 0 = mcast group */ nla_rx1,
#else
        &init_net, NETLINK_AUDIO, 0, /* 0 = mcast group */ nla_rx2, NULL,
#endif
		THIS_MODULE);
	if (!priv->sk) {
		print_error("unable to alloc netlink socket");
		return -EFAULT;
	}

	/* TODO: check return code */
	nla_sp_init();
	nla_protocols_init(priv);
	nla_proc_init(priv);

	if (nla_getparam_internal_drain())
		nla_idrain_init();

	print_debug("Up and Running.");
	return 0;
}

void __exit nla_exit(void)
{
	print_debug("Shutting down...");
	if (priv) {


		/* release socket */
		if (priv->sk) {
			sock_release(priv->sk->sk_socket);
			priv->sk = NULL;
		}

		nla_protocols_deinit(priv);
		nla_sp_deinit();
		nla_q_deinit();
		if (nla_getparam_internal_drain())
			nla_idrain_deinit();
		nla_proc_deinit(priv);

		kfree(priv);
	}
	print_debug("Gone.\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
}

/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/

module_init(nla_init);
module_exit(nla_exit);

MODULE_LICENSE("Proprietary");
MODULE_DESCRIPTION("AVM Dect Audio Driver");
MODULE_AUTHOR("Jens Braeuer, AVM GmbH, 2009");
