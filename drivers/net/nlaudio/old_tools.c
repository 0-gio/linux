#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

/*-----------------------------------------------------------------------------* \
 * Tool functions
\*-----------------------------------------------------------------------------*/
#define SKB_MAGIC 0x19801101

int nla_check_skb(struct sk_buff *skb)
{
	if (skb) {
		struct nla_pckt_info *npi = NULL;
		npi = to_nla_pckt_info(skb);

		if (npi->magic == SKB_MAGIC &&
		    npi->s != NULL)
			return 0;
	}

	return -EBADF;
}

struct sk_buff* nla_clone_skb(struct sk_buff* skb, gfp_t flag)
{
	struct sk_buff* clone = NULL;
	struct nla_pckt_info *npi = NULL;

	if (skb)
		clone = skb_clone(skb, flag);
	if (!clone)
		return NULL;

	npi = to_nla_pckt_info(clone);
	if (npi->magic == SKB_MAGIC &&
	    npi->s != NULL) {
		print_trace("clone increased session-ref: %p", clone);
		nla_session_get(npi->s);
	}

	return clone;
}

void nla_init_skb(struct sk_buff* skb, struct nla_session *s, unsigned direction)
{
	struct nla_pckt_info *npi = NULL;
	if (!skb)
		return;

	nla_session_get(s);

	memset(skb->cb, 0, sizeof(skb->cb));
	npi = to_nla_pckt_info(skb);
	npi->magic = SKB_MAGIC;
	npi->s = s;
	npi->direction = direction;

	return;
}

void __nla_kfree_skb(struct sk_buff* skb)
{
	struct nla_pckt_info *npi = NULL;

	/* release session */
	npi = to_nla_pckt_info(skb);
	if (npi->magic == SKB_MAGIC &&
	    npi->s != NULL) {
		print_trace("release session");
		nla_session_put(npi->s);
		npi->s = NULL;
	}
}

void nla_kfree_skb(struct sk_buff* skb, gfp_t flag)
{
	if (!skb)
		return;

	if (!skb_shared(skb))
		__nla_kfree_skb(skb);

	if (flag == GFP_ATOMIC) {
		/* should not happen ! */
		//dump_stack();
		dev_kfree_skb_any(skb);
	} else {
		kfree_skb(skb);
	}
}

unsigned nla_getid(void)
{
	static unsigned cnt = 0;
	unsigned rc = 0;

	unsigned char random[4];
	if (nla_getparam_random_sid()) {
		get_random_bytes(&random, sizeof(random));
		rc = (random[0] << 24 | random[1] << 16 | random[2] << 8 || random[3]);
	} else {
		rc = ++cnt;
	}
	return rc;
}

void __nla_hexdump(const char* func, unsigned line, char* str, void* mem, size_t len)
{
	unsigned idx = 0;
	unsigned char* data = mem;
	char hex[50], chr[40];

	const size_t maxlen = 128;
	const unsigned linelen = 16;

	if (!mem) {
		printk(KERN_INFO "hexdump - (0x%x Bytes): <NULL-pointer>\n", len);
		return;
	}

	printk(KERN_INFO LOGPREFIX "HEX:%s:%d", func, line);
	if (str) {
		printk(":%s (len %u%s)\n",
		       str, len, (len > maxlen ? " TRUNCATED": ""));
	} else {
		printk(KERN_INFO "\n");
	}
	len = MIN(len, maxlen);

	for(idx = 0; idx < len; idx += linelen) {
		unsigned pos = 0; /* position in line */

		memset(hex, 0, sizeof(hex));
		memset(chr, 0, sizeof(chr));

		for (pos = 0; pos < linelen && idx+pos < len; pos++) {
			snprintf(hex + 3 * pos, sizeof(hex), "%02x ", data[idx+pos]);
			snprintf(chr + 1 * pos, sizeof(chr), "%c",
				 ISPRINTABLE(data[idx+pos]) ? data[idx+pos] : '.');
		}
		if (pos < linelen) {
			for(; pos < linelen; pos++)
				snprintf(hex + 3 * pos, sizeof(hex), "   ");
		}
		printk(KERN_INFO "%s | %s\n", hex, chr);
	}
	printk(KERN_INFO "\n");
}

void nla_dump_datainfo(struct nlaudio_datainfo* ndi)
{
	if (!ndi) {
		print_debug("info: NULL");
		return;
	}
	switch(ndi->type) {
	case NETLINK_AUDIO_DATAINFO_MP3:
		print_debug("mp3: v%hhu, layer %hhu, bitrate %hu, samplerate %hu",
			    ndi->mp3.version, ndi->mp3.layer, ndi->mp3.bitrate, ndi->mp3.samplerate);
		break;
	case NETLINK_AUDIO_DATAINFO_PCM:
		print_debug("pcm: bitpersample %hu, samplerate %hu, %hu channels",
			    ndi->pcm.bitspersample, ndi->pcm.samplerate, ndi->pcm.channels);
		break;
	default:
		print_info("unknown nlaudio_datainfo: 0x%x", ndi->type);
		break;
	}
}

#define DUMPCNT 500
void nla_dump_nlh(struct sk_buff *skb, struct nlmsghdr *nlh)
{
	u32 pid, uid, seq;

	static u32 len = 0;
	static unsigned cnt = 0;

	pid = NETLINK_CREDS(skb)->pid;
	uid = NETLINK_CREDS(skb)->uid;
	seq = nlh->nlmsg_seq;

	if (nlh->nlmsg_type == AUDIODATA_PUT) {
#ifndef NOTRACE
		len += nlh->nlmsg_len;
		if (++cnt % DUMPCNT == 0) {
			print_debug("msg type 0x%x (AUDIODATA_PUT) len %u in %d msg. Current seq# %u",
				    nlh->nlmsg_type, len, DUMPCNT, seq);
			len = 0;
		}
#endif
	} else {
		print_debug("msg type 0x%x len %u (from pid %u, uid %u, seq# %u)",
			    nlh->nlmsg_type, nlh->nlmsg_len, pid, uid, seq);
	}
}

struct nlattr * nla_reserve_head(struct sk_buff *skb, int attrtype, int attrlen)
{
	struct nlattr *attr;
	int attr_total_size;

	attr_total_size = nla_total_size(attrlen);
	if (skb_headroom(skb) < attr_total_size) {
		print_error("unable put attribute: headroom: %u/%u",
			    skb_headroom(skb), attr_total_size);
		return NULL;
	}

	attr = (struct nlattr*) skb_push(skb, attr_total_size);
	attr->nla_len = nla_attr_size(attrlen);
	attr->nla_type = attrtype;

	return attr;
}

struct nlmsghdr * nlmsg_put_head(struct sk_buff *skb, struct nlmsghdr *nlh)
{
	struct nlmsghdr *nlha = NULL;

	if (skb_headroom(skb) < NLMSG_HDRLEN) {
		print_error("unable put nlhdr: headroom: %u/%u",
			    skb_headroom(skb), NLMSG_HDRLEN);
		return NULL;
	}

	nlha = (struct nlmsghdr*)skb_push(skb, NLMSG_HDRLEN);
	memcpy(nlha, nlh, sizeof(*nlh));

	return nlha;
}
