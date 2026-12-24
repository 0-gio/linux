#include <linux/module.h> /* Needed by all modules */
#include <linux/kernel.h> /* Needed for KERN_INFO */
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

/*----------------------------------------------------------------------------*\
 * Session stuff
\*----------------------------------------------------------------------------*/

/* extract nlaudio_session from the first nlattr in nlh-payload.
 * @param: nlas: Set to payload of first attribute
 * @param: nla: Set to next attribute that follows session
 * @param: payload_left: as modified by nla_next()
 * @return 0 OK
 * @return <0 errno-Code */
static int extract_session_attr(struct nlmsghdr *nlh, struct nlaudio_session** nlas,
				struct nlattr **nla, size_t* payload_left)
{
	size_t len = 0;

	if (!nlh || !nlas || !nla || !payload_left)
		return -EBADF;

	len = nlh->nlmsg_len;
	*payload_left = len - NLMSG_HDRLEN;

	*nla = nlmsg_data(nlh);
	print_trace("nlh %p, len %u --> attr %p, len %u", nlh, nlh->nlmsg_len, *nla, *payload_left);

	if (! nla_ok(*nla, *payload_left) ) {
		print_warn("nla not ok");
		return -EFAULT;
	}

	if ((*nla)->nla_type != NETLINK_AUDIO_ATTR_SESSION ||
	    (*nla)->nla_len != nla_attr_size(sizeof(struct nlaudio_session))) {
		print_warn("expected session attr");
		return -EFAULT;
	}
	*nlas = nla_data(*nla);
	*nla = nla_next(*nla, payload_left);

	return 0;
}

static int nla_rx_session_new(struct nlmsghdr* nlh)
{
	struct nlaudio_session *as = NULL;
	struct nla_session *s = NULL;
	struct nlattr *attr = NULL;
	int rc = 0;

	attr = nlmsg_data(nlh);
	if (attr->nla_len != nla_attr_size(sizeof(*as)) ||
	    attr->nla_type != NETLINK_AUDIO_ATTR_SESSION) {
		print_info("unexpected len %u/%u type %u/%u",
			   attr->nla_len, nla_attr_size(sizeof(*as)),
			   attr->nla_type, NETLINK_AUDIO_ATTR_SESSION);
		return -EBADF;
	}

	as = nla_data(attr);

	s = nla_session_init(as); /* modifies as !*/
	if (!s) {
		print_warn("unable to init session");
		rc = -EFAULT;
		goto out;
	}
	s->sckt_rx_pkts++;
	nla_session_add(s);

out:
	if (nlh->nlmsg_flags & NLM_F_REQUEST) {
		nla_tx_session(nlh->nlmsg_pid, SESSION_INFO, nlh->nlmsg_seq, as);
		nlh->nlmsg_flags &= ~NLM_F_REQUEST;
	}
	return rc;
}

static int nla_rx_session_del(struct nlmsghdr* nlh)
{
	struct nlaudio_session *as = NULL;
	struct nla_session *s = NULL;
	struct nlattr *attr = NULL;
	int rc = 0;

	attr = nlmsg_data(nlh);
	if (attr->nla_len != nla_attr_size(sizeof(*as)) ||
	    attr->nla_type != NETLINK_AUDIO_ATTR_SESSION) {
		print_info("unexpected len %u/%u type %u/%u",
			   attr->nla_len, nla_attr_size(sizeof(*as)),
			   attr->nla_type, NETLINK_AUDIO_ATTR_SESSION);
		return -EBADF;
	}
	as = nla_data(attr);

	s = nla_session_find(as);
	if (!s) {
		print_info("unable to find session");
		rc = -EBADF;
		goto out;
	}
	s->sckt_rx_pkts++;
	if (s->d) {
		print_debug("drain still open for session: will close");
		nla_drain_close(s);
	}

	rc = nla_session_del(as); /* delete from sessionpool */
	if (rc)
		print_warn("unable to delete session sid: %u", as->nlaudio_sid);

out:
	if (nlh->nlmsg_flags & NLM_F_REQUEST) {
		nla_tx_session(nlh->nlmsg_pid, SESSION_INFO, nlh->nlmsg_seq, as);
		nlh->nlmsg_flags &= ~NLM_F_REQUEST;
	}
	if (s)
		nla_session_put(s);
	return rc;
}

/*----------------------------------------------------------------------------*\
 * Drain stuff (open, close)
\*----------------------------------------------------------------------------*/
static int nla_rx_param_pcmclose(struct nlmsghdr *nlh, struct nlaudio_session *as,
				struct nlaudio_pcmparam *p)
{
	int rc = 0;
	struct nla_session *s = NULL;

	s = nla_session_find(as);
	if (!s) {
		print_debug("session not found: %u", as->nlaudio_sid);
		rc = -EBADF;
		goto out;
	}
	s->sckt_rx_pkts++;

	if (!s->d->is_open) {
		print_warn("session drain not open. sid: %u", as->nlaudio_sid);
		rc = -EFAULT;
		goto out;
	}

	if (p->slothandle != s->p.slothandle) {
		print_info("slothandle mismatch: %lu/%lum but closing anyway",
			   p->slothandle, s->p.slothandle);
	}
	nla_drain_close(s);
	nla_session_put(s);
out:
	return rc;
}

static int nla_rx_param_pcmopen(struct nlmsghdr *nlh, struct nlaudio_session *as,
				struct nlaudio_pcmparam *p)
{
	int rc = 0;
	struct nla_session *s = NULL;

	s = nla_session_find(as);
	if (!s) {
		print_debug("session not found: %u", as->nlaudio_sid);
		rc = -EBADF;
		goto out;
	}
	s->sckt_rx_pkts++;

	if (s->d->is_open) {
		print_warn("session drain already open. sid: %u", as->nlaudio_sid);
		rc = -EFAULT;
		goto out;
	}

	if (!s->d->open || !s->d->close || !s->d->cb) {
		print_warn("drain func-ptrs missing %p/%p/%p",
			   s->d->open, s->d->close, s->d->cb);
		rc = -EBUSY;
		goto out;
	}

/*    print_info ("pcmlink_ul_openslots handle 0x%p ref 0x%p CB 0x%p type%d transp:%d", p->handle, nla_to_ref(s), s->d->cb, as->nlaudio_type, (as->nlaudio_type == NETLINK_TRANSPARENT) ? 1 : 0); */
	p->slothandle = s->d->open(p->handle, nla_to_ref(s), s->d->cb, (as->nlaudio_type == NETLINK_TRANSPARENT) ? 1 : 0);
	if (!p->slothandle) {
		print_warn("unable to open drain for sid: %u", as->nlaudio_sid);
		rc = -EIO;
		goto out;
	}

	s->d->is_open = 1;
	memcpy(&s->p, p, sizeof(*p)); /* copy slothandle and handle */
	nla_session_get(s);	      /* grab extra ref, to be release on drain_close ! */

	print_trace("opened drain: slothandle: %lu", p->slothandle);

out:
	if (s)
		nla_session_put(s);  /* loose ref from session_find() */
	return rc;
}

static int nla_rx_param_pcm(struct nlmsghdr* nlh)
{

	struct nlaudio_session *as = NULL;
	struct nlattr *nlattr = NULL;
	struct nlaudio_pcmparam *p = NULL;
	size_t payload_left = 0;

	struct nla_session *s = NULL;
	int r = 0;

	r = extract_session_attr(nlh, &as, &nlattr, &payload_left);
	if (r) {
		print_warn("unable to extract session-attribute: %d", r);
		return r;
	}

	/* TODO: check attr len */
	if (!nlattr) {
		print_warn("no attribute after session ?");
		return -EBADF;
	}
	p = nla_data(nlattr);

	switch(p->op) {
	case NLAUDIO_PCMPARAM_OP_OPEN:
		r = nla_rx_param_pcmopen(nlh, as, p);
		break;
	case NLAUDIO_PCMPARAM_OP_CLOSE:
		r = nla_rx_param_pcmclose(nlh, as, p);
		break;
	default:
		print_error("unsupported op: %u", p->op);
	}
	return r;
}

/*----------------------------------------------------------------------------*\
 * Data
\*----------------------------------------------------------------------------*/
static int nla_rx_audiodata_get(struct nlmsghdr *nlh)
{
	struct nlattr *nla = NULL;
	struct nlaudio_session *as = NULL;
	struct nla_session *s = NULL;
	size_t payload_left = 0;

	struct sk_buff *skb = NULL;
	int rc = 0;

	rc = extract_session_attr(nlh, &as, &nla, &payload_left);
	if (rc) {
		print_warn("unable to extract session-attribute: %d", rc);
		goto out;
	}
	if (!nla) {
		print_warn("no attribute after session ?");
		rc = -EBADF;
		goto out;
	}

	s = nla_session_find(as);
	if (!s) {
		print_info("audiodata-cmd for illegal session: %u", as->nlaudio_sid);
		rc = -EBADF;
		goto out;
	}

	s->sckt_rx_pkts++;

	if (!s->txq || !s->txq->get) {
		print_error("queue w/o get()?");
		rc = -EFAULT;
		goto out;
	}

	skb = s->txq->get(s->txq, GFP_KERNEL);
	if (skb) {
		/* create answer here, dont take the default path in rx_skb*/
		struct nlmsghdr *nlha = NULL;
		struct nlattr *attr = NULL;
		nlh->nlmsg_flags &= ~NLM_F_REQUEST;

		/* put session attribute */
		attr = nla_reserve_head(skb, NETLINK_AUDIO_ATTR_SESSION, sizeof(*as));
		if (!attr) {
			print_error("unable put session attribute: headroom: %u/%u",
				    skb_headroom(skb), sizeof(*as));
			rc = -EFAULT;
			goto out;
		}
		memcpy(nla_data(attr), as, sizeof(*as));

		if ((nlha = nlmsg_put_head(skb, nlh)) == NULL) {
			print_warn("unable to put nlmsg header: %d", rc);
			goto out;
		}
		nlmsg_end(skb, nlha);
		nla_tx_skb(nlh->nlmsg_pid, skb);
	}

out:
	if (s)
		nla_session_put(s);
	return rc;
}

static int nla_rx_audiodata_put(struct sk_buff *skb, struct nlmsghdr* nlh)
{
	struct nlattr *nla = NULL;
	struct nlaudio_session *as = NULL;
	struct nla_pckt_info * npi = NULL;

	size_t payload_left = 0;
	struct nla_session *s = NULL;

	int rc = 0;

	rc = extract_session_attr(nlh, &as, &nla, &payload_left);
	if (rc) {
		print_warn("unable to extract session-attribute: %d", rc);
		goto error;
	}
	if (!nla) {
		print_warn("no attribute after session ?");
		rc = -EBADF;
		goto error;
	}

	/* store session ref in skb */
	s = nla_session_find(as);
	if (!s) {
		print_info("audiodata-cmd for illegal session: %u", as->nlaudio_sid);
		rc = -EBADF;
		goto error;
	}

	s->sckt_rx_pkts++;
	s->sckt_rx_data_pkts++;

	/* associate session and skb */
	nla_init_skb(skb, s, NLA_DIRECTION_TX);

	/* remove nlmsghdr */
	skb_pull(skb, NLMSG_HDRLEN);

	/* grab extra reference for skb, otherwise it gets lost in nlaudio_rx */
	skb = skb_get(skb);
	skb->protocol = NLA_PROTOTYPE_L7;

	rc = nla_pckt_tx(skb);
	if (rc)
		nla_kfree_skb(skb, GFP_KERNEL);

error:
	if (s)
		nla_session_put(s);
	return rc;
}

/*----------------------------------------------------------------------------*\
 * Receive msgs
\*----------------------------------------------------------------------------*/
static int nlaudio_rx_nl(struct sk_buff* skb, struct nlmsghdr *nlh, size_t len)
{
	int err = 0;
	print_trace("nlh: %p, len %u", nlh, len);

	switch(nlh->nlmsg_type) {
	/* --- SESSION_BASE --- */
	case SESSION_NEW:
		print_trace("recv'd session msg: type 0x%x", nlh->nlmsg_type);
		err = nla_rx_session_new(nlh);
		break;
	case SESSION_DEL:
		print_trace("recv'd session msg: type 0x%x", nlh->nlmsg_type);
		err = nla_rx_session_del(nlh);
		break;
	/* --- DATA_BASE --- */
	case AUDIODATA_GET:
		print_trace("recv'd audiodata: type 0x%x", nlh->nlmsg_type);
		err = nla_rx_audiodata_get(nlh);
		break;
	case AUDIODATA_PUT:
		print_trace("recv'd audiodata: type 0x%x", nlh->nlmsg_type);
		err = nla_rx_audiodata_put(skb, nlh);
		break;
	/* --- PARAM_BASE --- */
	case PARAM_PCM:
		print_trace("recv'd param msg: type 0x%x", nlh->nlmsg_type);
		err = nla_rx_param_pcm(nlh);
		break;
	default:
		print_info("received msg: type 0x%x. Ignored!", nlh->nlmsg_type);
		err = -EBADF;
	}
	return err;
}

static int nlaudio_rx_skb(struct sk_buff *skb)
{
	struct sk_buff* clone;
	struct nlmsghdr *nlh;
	int err = 0;
	uint32_t rlen = 0;
	u32 pid = 0;

	pid = NETLINK_CREDS(skb)->pid;
	while  (skb->len > NLMSG_LENGTH(0)) {
		err = 0;
		nlh = (struct nlmsghdr *)skb->data;

		/* sanity checks */
		if (skb_is_nonlinear(skb)) {
			print_warn("non-linear skbs not handled!");
			break;
		}

		/* XXX: use nlmsg_ok() from net/netlink.h here ? */
		if (skb->len < NLMSG_LENGTH(0) ||
		    skb->len < nlh->nlmsg_len ||
		    skb->len < NLMSG_ALIGN(nlh->nlmsg_len)) {
			print_warn("wrong nlsmg_len %u/%u/%u, skb_len %u",
				   nlh->nlmsg_len, NLMSG_ALIGN(nlh->nlmsg_len), NLMSG_LENGTH(0),
				   skb->len);
			goto out;
		}
		if (nlh->nlmsg_pid != pid) {
			print_warn("wrong nlmsg_pid: %u. expected %u", nlh->nlmsg_pid, pid);
			goto next;
		}

		nla_dump_nlh(skb, nlh);

		/* clone skb, as rx_nl may modifies sk->cb or sk->protocol */
		clone = skb_clone(skb, GFP_KERNEL);
		if (!clone) {
			print_warn("unable to clone skb!");
			err = -ENOMEM;
			goto  out;
		}
		err = nlaudio_rx_nl(clone, nlh, nlh->nlmsg_len);
		nla_kfree_skb(clone, GFP_KERNEL);

	next:
		rlen = NLMSG_ALIGN(nlh->nlmsg_len);
		if (!rlen) {
			print_error("illegal length 0");
			goto out;
		}

		if (err || (nlh->nlmsg_flags & NLM_F_ACK)) {
			print_debug("generic ack");
			nla_ack(skb, nlh, err);
		} else if (nlh->nlmsg_flags & NLM_F_REQUEST) {
			print_debug("generic reply");
			nla_tx_reply(nlh);
		}

		/* XXX: support for multiple nlmsgs per skb */
		skb_pull(skb, rlen);
		break;
	}
	return err;
out:
	return -EBADF;
}

void nla_rx1(struct sock* sk, int len)
{
	struct sk_buff *skb;
	int r = 0;
	print_trace("received msg: len %d sk %p", len, sk);
	WARN_ON(!sk);

	while ((skb = skb_dequeue(&sk->sk_receive_queue)) != NULL)  {
		r = nlaudio_rx_skb(skb);

		/* TODO: Signal process -EINTR ! */
		print_trace("rx_skb said: %d", r);
		nla_kfree_skb(skb, GFP_KERNEL);
	}
}

void nla_rx2(struct sk_buff *skb) {
    int r = nlaudio_rx_skb(skb);

    /* TODO: Signal process -EINTR ! */
    print_trace("rx_skb said: %d", r);
}
