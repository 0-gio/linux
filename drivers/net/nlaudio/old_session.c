#include <linux/seq_file.h>
#include <linux/proc_fs.h>
#include <linux/version.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

/*----------------------------------------------------------------------------*\
 * session pool
\*----------------------------------------------------------------------------*/
struct nla_spool {
	struct semaphore lock;
	struct list_head sessions;

	unsigned sn_cnt;	/* total number of sessions, the pool ever had */
	unsigned sn_act_cnt;	/* number of sessions active, decremented by kobj->release */
};

static struct nla_spool *nla_spool;

/*----------------------------------------------------------------------------*\
 * session element
\*----------------------------------------------------------------------------*/
static void nla_session_release(struct kobject* kobj)
{
	struct nla_session *nlas = NULL;
	nlas = to_nla_session(kobj);

	print_debug("release session: %p: sid %u", nlas, nlas->s.nlaudio_sid);

	/* Put drain first, may have half skbs that get completed to queue ! */
	if (nlas->d) {
		if (nlas->d->is_open) {
			print_debug("drain still open: closing");
			nla_drain_close(nlas);
		}
		nla_drain_put(nlas->d);
		nlas->d = NULL;
	}

	if (nlas->txq) {
		nla_q_put(nlas->txq);
		nlas->txq = NULL;
	}

	if (!list_empty(&nlas->list)) {
		print_warn("session still in list? BUG ?!?");
	}

	if (nlas->proc) {
		remove_proc_entry(nlas->proc->name, nla_get_proc());
		nlas->proc = NULL;
	}


	print_info("closed session: sid %u %u/%u (netif tx/rx pckts) %u/%u/%u/%u (sckt tx/txd/rx/rxd)",
		   nlas->s.nlaudio_sid, nlas->netif_tx_pkts, nlas->netif_rx_pkts,
		   nlas->sckt_tx_pkts, nlas->sckt_tx_data_pkts, nlas->sckt_rx_pkts, nlas->sckt_rx_data_pkts);
	kfree(nlas);

	if (nla_spool) {
		nla_spool->sn_act_cnt--;
		print_debug("new active session count: %u", nla_spool->sn_act_cnt);
	}
	print_debug("released session: %p", nlas);

}

static struct kobj_type nla_session_type = {
	.sysfs_ops = NULL,
	.release = nla_session_release,
	.default_attrs = NULL,
};

/*----------------------------------------------------------------------------* \
 * proc support
\*----------------------------------------------------------------------------*/
static int nla_session_single_show(struct seq_file *sf, void *v)
{
	struct nla_session *s = sf->private;
	if (!s)
		return 0;

	seq_printf(sf, "session_sid: %u\n", s->s.nlaudio_sid);
	seq_printf(sf, "session_type: 0x%x\n", s->s.nlaudio_type);
	seq_printf(sf, "session_status: %u\n", s->s.nlaudio_status);

	seq_printf(sf, "pcmparam_handle: %lu\n", s->p.handle);
	seq_printf(sf, "pcmparam_slothandle: %lu\n", s->p.slothandle);

	if (s->txq && s->txq->len)
		seq_printf(sf, "txq_len: %u\n", s->txq->len(s->txq));

	if (s->d) {
		seq_printf(sf, "drain_open: %u\n", s->d->is_open);
		seq_printf(sf, "drain_proc_client: %u\n", s->d->has_proc_client);
		seq_printf(sf, "drain_skb_underrun: %u\n", s->d->skb_underrun);
		seq_printf(sf, "drain_skb_devnomem: %u\n", s->d->skb_devnomem);
		seq_printf(sf, "drain_skb_dataoverflow: %u\n", s->d->skb_dataoverflow);
		seq_printf(sf, "drain_skb_nocompletion: %u\n", s->d->skb_nocompletion);
	}

	seq_printf(sf, "netif_tx_pkts: %u\n", s->netif_tx_pkts);
	seq_printf(sf, "netif_rx_pkts: %u\n", s->netif_rx_pkts);
	seq_printf(sf, "sckt_tx_pkts: %u\n", s->sckt_tx_pkts);
	seq_printf(sf, "sckt_tx_data_pkts: %u\n", s->sckt_tx_data_pkts);
	seq_printf(sf, "sckt_rx_pkts: %u\n", s->sckt_rx_pkts);
	seq_printf(sf, "sckt_rx_data_pkts: %u\n", s->sckt_rx_data_pkts);

	/* cleanup */
	nla_session_put(s);
	sf->private = NULL;

	return 0;
}

static int nla_session_procopen(struct inode* inode, struct file* file)
{
	int rc = 0;
	struct seq_file *sf = NULL;
	struct nla_session *s = NULL;
	struct qstr* name = NULL;

	name = &file->f_dentry->d_name;
	print_trace("opening: '%s'", name->name);

	s = nla_session_findbyname(name);
	if (!s) {
		print_info("proc file '%s' present, but no session ? Hu ?", name->name);
		goto out;
	}

	rc = single_open(file, nla_session_single_show, s);
	if (rc) {
		nla_session_put(s);
		goto out;
	}

	sf = file->private_data;
	sf->private = s;
out:
	return rc;
}

static struct file_operations nla_session_procops = {
	.owner = THIS_MODULE,
	.open = nla_session_procopen,
	.release = single_release,
	.read = seq_read,
	.llseek = seq_lseek,
};

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
/* Add session to sessionpool */
int nla_session_add(struct nla_session* s)
{
	/* add to global list */
	down(&nla_spool->lock);
	list_add(&s->list, &nla_spool->sessions);
	up(&nla_spool->lock);

	print_info("added session: sid: %u", s->s.nlaudio_sid);

	/* TODO: check sid is unique */
	return 0;
}

/* Create a session */
struct nla_session* nla_session_init(struct nlaudio_session* s)
{
	struct nla_session *nla_session = NULL;
	int rc = 0;

	nla_session = kzalloc(sizeof(*nla_session), GFP_KERNEL);
	if (!nla_session) {
		print_warn("unable to alloc dummy session");
		rc = -ENOMEM;
		goto error;
	}

	/* list */
	INIT_LIST_HEAD(&nla_session->list);

	/* session */
	s->nlaudio_sid = nla_getid();
	s->nlaudio_status = NETLINK_AUDIO_CREATED;
	memcpy(&(nla_session->s), s, sizeof(*s));

	/* kobject */
	kobject_set_name(&nla_session->kobj, "session:%u", s->nlaudio_sid);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
    nla_session->kobj.ktype = &nla_session_type;
    kobject_init(&nla_session->kobj);
#else
    kobject_init(&nla_session->kobj, &nla_session_type);
#endif

	/* queue */
	nla_session->txq = nla_q_init(s->nlaudio_sid);
	if (!nla_session->txq) {
		print_error("unable to init q");
		goto error;
	}

	/* drain */
	nla_session->d = nla_drain_init(s->nlaudio_sid);
	if (!nla_session->d) {
		print_error("unable to init drain");
		goto error;
	}

	/* proc support */
	snprintf(nla_session->name, LEN(nla_session->name), "session_%04u", nla_session->s.nlaudio_sid);
	nla_session->proc = create_proc_entry(nla_session->name, 0, nla_get_proc());
	if (!nla_session->proc) {
		print_info("unable to initialize proc-interface for session: sid %u",
			   nla_session->s.nlaudio_sid);
		goto error;
	}
	nla_session->proc->proc_fops = &nla_session_procops;
	nla_session->proc->data = nla_session;

	print_info("created session: %u", s->nlaudio_sid);

	nla_spool->sn_cnt++;
	nla_spool->sn_act_cnt++;
	return nla_session;

error:
	if (nla_session) {
		nla_spool->sn_act_cnt++;
		nla_session_put(nla_session);
	}
	s->nlaudio_status = NETLINK_AUDIO_INTERNALERROR;
	print_info("unable to create session: %d", rc);
	return NULL;
}

int nla_session_del(struct nlaudio_session* s)
{
	struct nla_session *nla_session = NULL;
	struct nla_session *pos;
	int rc = -EBADF;

	down(&nla_spool->lock);
	list_for_each_entry(pos, &nla_spool->sessions, list) {
		if (pos->s.nlaudio_sid == s->nlaudio_sid) {
			print_debug("found sid %u in session pool list", s->nlaudio_sid);
			list_del_init(&pos->list);
			nla_session = pos;
			break;
		}
	}
	up(&nla_spool->lock);

	if (nla_session) {
		print_debug("put session: sid %u: refcount %u",
			    pos->s.nlaudio_sid, atomic_read(&pos->kobj.kref.refcount));

		/* We need to flush queue, otherwise
		 * session ---refs--> queue ---ref-->skb ---refs-->session */
		if (nla_session->txq && nla_session->txq->flush)
			nla_session->txq->flush(nla_session->txq);

		nla_session_put(nla_session); /* release ref after remove from list */
		s->nlaudio_status = NETLINK_AUDIO_GONE;
		rc = 0;
	}
	return rc;
}

void __nla_session_put(NLA_REFCNT_DEFARGS struct nla_session* s)
{
#ifdef NLA_REFCNT_DEBUG
	print_debug("put session: " NLA_REFCNT_PRINTFMT " sid %u: refcount %u",
		    NLA_REFCNT_PRINTARGS
		    s->s.nlaudio_sid, atomic_read(&s->kobj.kref.refcount));
#endif
	kobject_put(&s->kobj);
}

void __nla_session_get(NLA_REFCNT_DEFARGS struct nla_session* s)
{
#ifdef NLA_REFCNT_DEBUG
	print_debug("get session: " NLA_REFCNT_PRINTFMT " sid %u: refcount %u",
		    NLA_REFCNT_PRINTARGS
		    s->s.nlaudio_sid, atomic_read(&s->kobj.kref.refcount));
#endif
	kobject_get(&s->kobj);
}

struct nla_session* nla_session_find(struct nlaudio_session* s)
{
	struct nla_session *rc = NULL;
	struct nla_session *pos;

	down(&nla_spool->lock);
	list_for_each_entry(pos, &nla_spool->sessions, list) {
		if (pos->s.nlaudio_sid == s->nlaudio_sid) {
			print_trace("found sid %u in session pool list", s->nlaudio_sid);
			rc = pos;
			nla_session_get(pos);
			break;
		}
	}
	up(&nla_spool->lock);
	return rc;
}

struct nla_session* nla_session_findbyname(struct qstr *q)
{
	struct nla_session *pos;
	struct nla_session *rc = NULL;

	if (!q) {
		print_info("find qstr NULL ?");
		return NULL;
	}

	down(&nla_spool->lock);
	list_for_each_entry(pos, &nla_spool->sessions, list) {
		if (memcmp(pos->name, q->name, q->len) == 0) {
			print_trace("found session w/ sid %u in session pool list", pos->s.nlaudio_sid);
			rc = pos;
			nla_session_get(rc);
			break;
		}
	}
	up(&nla_spool->lock);
	return rc;
}

struct nla_drain* nla_drain_findbyname(struct qstr *q)
{
	struct nla_session *pos;
	struct nla_drain *rc = NULL;

	if (!q) {
		print_info("find qstr NULL ?");
		return NULL;
	}

	down(&nla_spool->lock);
	list_for_each_entry(pos, &nla_spool->sessions, list) {
		if (memcmp(pos->d->name, q->name, q->len) == 0) {
			print_trace("found drain w/ sid %u in session pool list", pos->d->sid);
			rc = pos->d;
			nla_drain_get(rc);
			break;
		}
	}
	up(&nla_spool->lock);
	return rc;
}

/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
void nla_sp_init(void)
{
	print_trace();
	nla_spool = kzalloc(sizeof(*nla_spool), GFP_KERNEL);
	if (!nla_spool) {
		print_warn("unable to alloc spool");
		goto out;
	}
	INIT_LIST_HEAD(&nla_spool->sessions);
	init_MUTEX(&nla_spool->lock);

out:
	return;
}

void nla_sp_deinit(void)
{
	struct nla_session *pos, *next;

	print_debug("sessionpool will shut down: total seen %u, still active %u",
		    nla_spool->sn_cnt, nla_spool->sn_act_cnt);

	down(&nla_spool->lock);
	list_for_each_entry_safe(pos, next, &nla_spool->sessions, list) {
		list_del(&pos->list);
		print_debug("release session from pool: %u: %u",
			    pos->s.nlaudio_sid, atomic_read(&pos->kobj.kref.refcount));
		nla_session_put(pos);
	}
	up(&nla_spool->lock);

	print_debug("sessionpool cleaned: total seen %u, still active %u",
		    nla_spool->sn_cnt, nla_spool->sn_act_cnt);

	kfree(nla_spool);
	nla_spool = NULL;
}
