#if defined(CONFIG_BCM_KF_LOOPDETECT)
// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (c) 2025 Lei Cai <lei.cai@broadcom.com>
 *
 */
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/skbuff.h>
#include <linux/rtnetlink.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <net/netlink.h>
#include <net/pkt_sched.h>
#include <net/pkt_cls.h>
#include <linux/tc_act/tc_defact.h>

#define pr_debug_info(...)

struct tcf_defact {
		struct tc_action   common;
		void   *tcfd_defdata;
};

#define to_defact(a) ((struct tcf_defact *)a)

static unsigned int loopdetect_net_id;
static struct tc_action_ops act_loopdetect_ops;

/* define loopdetect action id */
#define TCA_ID_LOOPDETECT (TCA_ID_MAX - 1)
#define LOOPDETECT_MAX_DATA	32
#define TL_SIZE 3

enum {
	TLV_TYPE_FRAME_TYPE,
	TLV_TYPE_VER,
	TLV_TYPE_RANDOM,
	TLV_TYPE_HOP_COUNT,
	TLV_TYPE_INTERFACE,
	TLV_TYPE_DIR,
	TLV_TYPE_VLAN,
	TLV_TYPE_DEVID,
	TLV_TYPE_EMPTY = 255
};

#define DEVID_LENGTH 64
static char devid_cached[DEVID_LENGTH];
static bool devid_ready;

static int ker_get_dev_id(u8 *devid, int len)
{
	struct file *f;
	ssize_t bytes_read;

	f = filp_open("/var/devid", O_RDONLY, 0);
	if (IS_ERR(f))
		return -ENOENT;

	bytes_read = kernel_read(f, devid, len, &f->f_pos);
	filp_close(f, NULL);

	return bytes_read;
}

void parse_hop_and_modify(struct sk_buff *skb)
{
	unsigned char *data = skb->data;
	unsigned int len = skb->len;
	unsigned int offset = 0;
	unsigned char *value = NULL, *hop_ptr = NULL;
	u8 type;
	u16 length;

	while (offset + TL_SIZE <= len) {
		type = *(u8 *)(data + offset);
		if (type == TLV_TYPE_EMPTY) {
			offset++;
			continue;
		}
		length = ntohs(*(u16 *)(data + offset + sizeof(type)));

		if ((offset + length > len) || length == 0)
			break;

		value = data + offset + TL_SIZE;
		if (type == TLV_TYPE_HOP_COUNT) {
			hop_ptr = value;
			break;
		}
		offset += length;
	}

	if (hop_ptr)
		(*hop_ptr)++;
}

static int append_tlv(struct sk_buff *skb, u8 type, const void *val, u16 vlen)
{
	u16 tlv_len = TL_SIZE + vlen;  // type + length + value
	int needed = tlv_len;
	u8 *ptr = NULL;

	if (skb_tailroom(skb) < needed) {
		if (pskb_expand_head(skb, 0, needed - skb_tailroom(skb), GFP_ATOMIC))
			return -ENOMEM;
	}

	ptr = skb_put(skb, tlv_len);

	*((u8 *)ptr) = type;
	*((u16 *)(ptr + sizeof(type))) = htons(tlv_len);
	memcpy(ptr + TL_SIZE, val, vlen);

	return 0;
}

static int tcf_loopdetect_act(struct sk_buff *skb, const struct tc_action *a,
			      struct tcf_result *res)
{
	struct tcf_defact *d = to_defact(a);
	u16 vlan_id = 0;
	char devname[IFNAMSIZ] = {0};
	int ret;
	u8 dir;

	pr_debug_info("Receive packet skb->len %d\n", skb->len);
	spin_lock(&d->tcf_lock);
	tcf_lastuse_update(&d->tcf_tm);
	bstats_update(&d->tcf_bstats, skb);

	/* TLV */
	if (!devid_ready) {
		ret = ker_get_dev_id(devid_cached, sizeof(devid_cached) - 1);
		if (ret > 0 && ret < DEVID_LENGTH) {
			devid_cached[ret] = 0;
			devid_ready = true;
		} else {
			goto failure;
		}
	}

	ret = append_tlv(skb, TLV_TYPE_DEVID, devid_cached, strlen(devid_cached) + 1);
	if (ret)
		goto failure;

	if (skb->tc_at_ingress) {
		dir = 0;
		ret = append_tlv(skb, TLV_TYPE_DIR, &dir, sizeof(dir));
		if (ret)
			goto failure;

		parse_hop_and_modify(skb);
	} else {
		dir = 1;
		ret = append_tlv(skb, TLV_TYPE_DIR, &dir, sizeof(dir));
		if (ret)
			goto failure;
	}

	if (skb->dev) {
		strscpy(devname, skb->dev->name, IFNAMSIZ);
		pr_debug_info("Packet has dev %s\n", devname);
		ret = append_tlv(skb, TLV_TYPE_INTERFACE, devname, strlen(devname) + 1);
		if (ret)
			goto failure;
	}

	if (skb_vlan_tag_present(skb)) {
		vlan_id = skb_vlan_tag_get_id(skb);
		pr_debug_info("Packet has vlan %d\n", vlan_id);
		ret = append_tlv(skb, TLV_TYPE_VLAN, &vlan_id, sizeof(vlan_id));
		if (ret)
			goto failure;
	}

	pr_debug_info("Packet at %s, skb->len %d\n", dir ? "egress" : "ingress", skb->len);
	spin_unlock(&d->tcf_lock);
	return d->tcf_action;

failure:
	pr_debug_info("loopdetect modify failure\n");
	spin_unlock(&d->tcf_lock);
	return TC_ACT_SHOT;
}

static void tcf_loopdetect_release(struct tc_action *a)
{
	struct tcf_defact *d = to_defact(a);

	kfree(d->tcfd_defdata);
}

static int alloc_defdata(struct tcf_defact *d, const struct nlattr *defdata)
{
	d->tcfd_defdata = kzalloc(LOOPDETECT_MAX_DATA, GFP_KERNEL);
	if (unlikely(!d->tcfd_defdata))
		return -ENOMEM;
	nla_strscpy(d->tcfd_defdata, defdata, LOOPDETECT_MAX_DATA);
	return 0;
}

static const struct nla_policy loopdetect_policy[TCA_DEF_MAX + 1] = {
	[TCA_DEF_PARMS]	= { .len = sizeof(struct tc_defact) },
	[TCA_DEF_DATA]	= { .type = NLA_STRING, .len = LOOPDETECT_MAX_DATA },
};

static int tcf_loopdetect_init(struct net *net, struct nlattr *nla,
			       struct nlattr *est, struct tc_action **a,
			       struct tcf_proto *tp, u32 flags,
			       struct netlink_ext_ack *extack)
{
	struct tc_action_net *tn = net_generic(net, loopdetect_net_id);
	bool bind = flags & TCA_ACT_FLAGS_BIND;
	struct nlattr *tb[TCA_DEF_MAX + 1];
	struct tcf_chain *goto_ch = NULL;
	struct tc_defact *parm;
	struct tcf_defact *d;
	bool exists = false;
	int ret = 0, err;
	u32 index;

	if (!nla)
		return -EINVAL;

	err = nla_parse_nested_deprecated(tb, TCA_DEF_MAX, nla, loopdetect_policy,
					  NULL);

	if (err < 0)
		return err;

	if (!tb[TCA_DEF_PARMS])
		return -EINVAL;

	parm = nla_data(tb[TCA_DEF_PARMS]);
	index = parm->index;
	/* index exist check or alloc */
	err = tcf_idr_check_alloc(tn, &index, a, bind);
	if (err < 0)
		return err;

	exists = err;
	if (exists && bind)
		return 0;

	if (!exists) {
		/* create loopdetect action */
		ret = tcf_idr_create(tn, index, est, a,
				     &act_loopdetect_ops, bind, false, flags);
		if (ret) {
			tcf_idr_cleanup(tn, index);
			return ret;
		}

		d = to_defact(*a);
		/* parm->action is general flow action */
		err = tcf_action_check_ctrlact(parm->action, tp, &goto_ch,
					       extack);
		if (err < 0)
			goto release_idr;

		if (tb[TCA_DEF_DATA]) {
			err = alloc_defdata(d, tb[TCA_DEF_DATA]);
			if (err < 0)
				goto put_chain;
		}

		tcf_action_set_ctrlact(*a, parm->action, goto_ch);
		ret = ACT_P_CREATED;
	}

	return ret;
put_chain:
	if (goto_ch)
		tcf_chain_put_by_act(goto_ch);
release_idr:
	tcf_idr_release(*a, bind);
	return err;
}

static int tcf_loopdetect_dump(struct sk_buff *skb, struct tc_action *a,
			       int bind, int ref)
{
	unsigned char *b = skb_tail_pointer(skb);
	struct tcf_defact *d = to_defact(a);
	struct tc_defact opt = {
		.index   = d->tcf_index,
		.refcnt  = refcount_read(&d->tcf_refcnt) - ref,
		.bindcnt = atomic_read(&d->tcf_bindcnt) - bind,
	};
	struct tcf_t t;

	spin_lock_bh(&d->tcf_lock);
	opt.action = d->tcf_action;
	if (nla_put(skb, TCA_DEF_PARMS, sizeof(opt), &opt))
		goto nla_put_failure;

	tcf_tm_dump(&t, &d->tcf_tm);
	if (nla_put_64bit(skb, TCA_DEF_TM, sizeof(t), &t, TCA_DEF_PAD))
		goto nla_put_failure;
	spin_unlock_bh(&d->tcf_lock);

	return skb->len;

nla_put_failure:
	spin_unlock_bh(&d->tcf_lock);
	nlmsg_trim(skb, b);
	return -1;
}

static int tcf_loopdetect_walker(struct net *net, struct sk_buff *skb,
				 struct netlink_callback *cb, int type,
				 const struct tc_action_ops *ops,
				 struct netlink_ext_ack *extack)
{
	struct tc_action_net *tn = net_generic(net, loopdetect_net_id);

	return tcf_generic_walker(tn, skb, cb, type, ops, extack);
}

static int tcf_loopdetect_search(struct net *net, struct tc_action **a, u32 index)
{
	struct tc_action_net *tn = net_generic(net, loopdetect_net_id);

	return tcf_idr_search(tn, a, index);
}

static struct tc_action_ops act_loopdetect_ops = {
	.kind		=	"loopdetect",
	.id		=	TCA_ID_LOOPDETECT,
	.owner		=	THIS_MODULE,
	.act		=	tcf_loopdetect_act,
	.dump		=	tcf_loopdetect_dump,
	.cleanup	=	tcf_loopdetect_release,
	.init		=	tcf_loopdetect_init,
	.walk		=	tcf_loopdetect_walker,
	.lookup		=	tcf_loopdetect_search,
	.size		=	sizeof(struct tcf_defact),
};

static __net_init int loopdetect_init_net(struct net *net)
{
	struct tc_action_net *tn = net_generic(net, loopdetect_net_id);

	return tc_action_net_init(net, tn, &act_loopdetect_ops);
}

static void __net_exit loopdetect_exit_net(struct list_head *net_list)
{
	tc_action_net_exit(net_list, loopdetect_net_id);
}

static struct pernet_operations loopdetect_net_ops = {
	.init = loopdetect_init_net,
	.exit_batch = loopdetect_exit_net,
	.id   = &loopdetect_net_id,
	.size = sizeof(struct tc_action_net),
};

MODULE_AUTHOR("Broadcom");
MODULE_DESCRIPTION("loopdetect action");
MODULE_LICENSE("GPL");

static int __init loopdetect_init_module(void)
{
	int ret = tcf_register_action(&act_loopdetect_ops, &loopdetect_net_ops);

	if (!ret)
		pr_info("loopdetect TC action Loaded\n");

	return ret;
}

static void __exit loopdetect_cleanup_module(void)
{
	tcf_unregister_action(&act_loopdetect_ops, &loopdetect_net_ops);
}

module_init(loopdetect_init_module);
module_exit(loopdetect_cleanup_module);
#endif
