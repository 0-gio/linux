#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE
#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

static int nla_l7_datainfo_to_skb(struct nlattr *nla, struct sk_buff* skb)
{
	struct nla_pckt_info *npi = NULL;

	if (!nla || !skb)
		return -EFAULT;

	if (nla->nla_type != NETLINK_AUDIO_ATTR_INFO_DATA ||
	    nla->nla_len != nla_attr_size(sizeof(struct nlaudio_datainfo))) {
		print_info("expected attribute %x/%x found %x/%x",
			   NETLINK_AUDIO_ATTR_INFO_DATA, nla_attr_size(sizeof(struct nlaudio_datainfo)),
			   nla->nla_type, nla->nla_len);
		return -EBADF;
	}

	npi = to_nla_pckt_info(skb);
	memcpy(&npi->info, nla_data(nla), nla_len(nla));
#if 0
	nla_hexdump("post skb->cb", skb->cb, 48);
#endif
	return 0;
}

static void nla_l7_pcm_to_mono(struct sk_buff* skb)
{
	struct nla_pckt_info *npi = NULL;
	npi = to_nla_pckt_info(skb);

	if (npi->info.type == NETLINK_AUDIO_DATAINFO_PCM) {
		const unsigned short bps = (npi->info.pcm.bitspersample)/8;
		const unsigned short step = npi->info.pcm.channels * bps;
		const unsigned int len = skb->len;
		unsigned pos;
		unsigned i;

		if (npi->info.pcm.channels == 0) {
			print_warn("illegal audio data info. downmix skipped!");
			return;
		}
		if (npi->info.pcm.channels == 1) {
			print_debug("pcm data already mono");
			return;
		}
#if 0
		nla_dump_datainfo(&npi->info);
#endif
		for(i = 0, pos = 0; i < (skb->len - bps); i += step, pos += bps) {
			unsigned j;
			for (j=0; j<bps; j++) {
				skb->data[pos+j] = skb->data[i+j];
			}
		}
		skb_trim(skb,  skb->len / (npi->info.pcm.channels));
		npi->info.pcm.channels = 1;

		print_trace("stereo downmix: %u -> %u", len, skb->len);
	}
}

static int nla_l7_tx(struct sk_buff *skb, struct net_device *n1, struct packet_type *pt, struct net_device *n2)
{
	struct nlattr *nla = NULL;

	unsigned char *payload = NULL;
	int paylen = 0;
	int remaining = 0;

	nla = (struct nlattr*)skb->data;
	remaining = skb->len;

	/* session attribute */
	if (!nla || !nla_ok(nla, remaining) || nla->nla_type != NETLINK_AUDIO_ATTR_SESSION) {
		print_info("expected session-attribute. non found");
		return -EBADF;
	}

	/* datainfo attribute */
	nla = nla_next(nla, &remaining);
	if (!nla || !nla_ok(nla, remaining) || nla->nla_type != NETLINK_AUDIO_ATTR_INFO_DATA) {
		print_info("expected datainfo-attribute. non found");
		return -EBADF;
	}
	nla_l7_datainfo_to_skb(nla, skb);

	/* audio data */
	nla = nla_next(nla, &remaining);
	if (!nla || !nla_ok(nla, remaining)) {
		print_info("expected data-attribute. non found");
		return -EBADF;
	}

	/* remove attrs in front */
	payload = nla_data(nla);
	paylen = nla_len(nla);

	skb_pull(skb, payload - skb->data);
	skb_trim(skb, skb->len - nla_padlen(paylen));

	/* get rid of 2nd channel */
	//nla_l7_pcm_to_mono(skb);

	skb->protocol = NLA_PROTOTYPE_L4;
	return nla_pckt_tx(skb);
}

int nla_l7_init(void)
{
	struct packet_type *p = NULL;
	print_trace("");

	p = kzalloc(sizeof(*p), GFP_KERNEL);
	if (!p)
		return -ENOMEM;

	p->func = nla_l7_tx;
	p->type = NLA_PROTOTYPE_L7;

	nla_add_pack(p, NLA_DIRECTION_TX);
	return 0;

}
