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

int nla_ack(struct sk_buff* skb, struct nlmsghdr* nlh, int err)
{
	if (err)
		print_info("send ERROR %d: type 0x%x to %u", err, nlh->nlmsg_type, nlh->nlmsg_pid);
	else
		print_trace("send ACK: type 0x%x to %u", nlh->nlmsg_type, nlh->nlmsg_pid);

	netlink_ack(skb, nlh, -err);
	return 0;
}

int nla_tx_reply(struct nlmsghdr *nlh)
{
	int rc = 0;
	struct sk_buff *skb = NULL;
	struct nlmsghdr *nlha = NULL;
	size_t len = nlmsg_len(nlh);

	print_debug("send REPLY: type 0x%x to %u", nlh->nlmsg_type, nlh->nlmsg_pid);

	if (!nlh->nlmsg_flags & NLM_F_REQUEST)
		print_info("REPLY to msg w/o REQUEST ? Huh ?");

	nlh->nlmsg_flags &= ~NLM_F_REQUEST;

	skb = nlmsg_new(NLMSG_GOODSIZE, GFP_KERNEL);
	if (!skb) {
		print_warn("unable to alloc new skb");
		rc = -ENOMEM;
		goto out;
	}
	nlha = nlmsg_put(skb, 0, nlh->nlmsg_seq, nlh->nlmsg_type, len, 0);

	memcpy(nlmsg_data(nlha), nlmsg_data(nlh), len);
	nlmsg_end(skb, nlha);
	nlmsg_unicast(nla_getsock(), skb, nlh->nlmsg_pid);
out:
	return rc;
}

int nla_tx_session(u32 pid, u32 type, u32 seq, struct nlaudio_session* nlas) {

	struct sk_buff *skb = NULL;
	struct nlmsghdr *nlh = NULL;
	int rc = 0;

	print_debug("send SESSION-REPLY: type 0x%x to %u seq %u: sid %u",
		    type, pid, seq, nlas->nlaudio_sid);

	skb = nlmsg_new(500, GFP_KERNEL); /* TODO: use correct length */
	if (!skb) {
		print_error("no mem for answer");
		return -ENOMEM;
	}
	nlh = nlmsg_put(skb, 0 /* from kernel */,
			seq, type, 0, /* zero length */
			0 /* no flags */);
	if (!nlh) {
		print_warn("unable to nlmsg_put");
		rc = -EFAULT;
		goto error;
	}

	if (nla_put(skb, NETLINK_AUDIO_ATTR_SESSION, sizeof(*nlas), nlas) < 0) {
		print_debug("unable to put attribute!");
		rc = -EFAULT;
		goto error;
	}

	/* finish and send msg */
	nlmsg_end(skb, nlh);
#ifndef NOTRACE
	nla_hexdump("skb", skb->data, skb->len);
#endif
	rc = nlmsg_unicast(nla_getsock(), skb, pid);
	print_trace("netlink_unicast said: %d", rc);

	return 0;
error:
	if (skb)
		nla_kfree_skb(skb, GFP_KERNEL);
	return rc;
}

int nla_tx_skb(u32 pid, struct sk_buff* skb)
{
	int rc = 0;

	rc = nlmsg_unicast(nla_getsock(), skb, pid);
	print_trace("netlink_unicast said: %d", rc);

	return 0;
}
