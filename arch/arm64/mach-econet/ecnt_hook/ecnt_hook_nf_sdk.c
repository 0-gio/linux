// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_PORTSLIMIT)
unsigned int ecnt_br_deliver_hook_fn(const struct nf_hook_ops *ops,
				     struct sk_buff *skb,
				     const struct net_device *in,
				     const struct net_device *out,
				     int (*okfn)(struct sk_buff *));
#endif /*TCSUPPORT_COMPILE*/

/************************************************************************
 *                  P U B L I C   D A T A
 *************************************************************************
 */

/************************************************************************
 *                  P R I V A T E   D A T A
 *************************************************************************
 */
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_PORTSLIMIT)
struct nf_hook_ops ecnt_bridge_local_out_hook_op = {
	.hook = ecnt_br_deliver_hook_fn,
	.pf = NFPROTO_BRIDGE,
	.hooknum = NF_BR_LOCAL_OUT,
	.priority = NF_BR_PRI_FIRST,
};
#endif /*TCSUPPORT_COMPILE*/

/************************************************************************
 *                  F U N C T I O N   D E F I N I T I O N S
 *************************************************************************
 */

/*****************************************************************************
//function :
//		ecnt_net_filter_hook_init
//description :
//		register nf_hook_ops, called by sock_init()
//input :
//		void
//return :
//		-1:fail
//		0: success
******************************************************************************/
int ecnt_net_filter_hook_init(void)
{
/*
	if(nf_register_ipv4_hook()){
		printk("nf_register_ipv4_hook() failed\n");
		return -1;
	}

	if(nf_register_ipv6_hook()){
		printk("nf_register_ipv6_hook() failed\n");
		return -1;
	}

	if(nf_register_bridge_hook()){
		printk("nf_register_bridge_hook() failed\n");
		return -1;
	}

	if(nf_register_arp_hook()){
		printk("nf_register_arp_hook() failed\n");
		return -1;
	}
*/
#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_PORTSLIMIT)
	if (nf_register_hook(&ecnt_bridge_local_out_hook_op)) {
		printk("nf_register_hook() ecnt_bridge_local_out_hook_op failed\n");
		return -1;
	}
#endif /*TCSUPPORT_COMPILE*/
	return 0;
}

#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_PORTSLIMIT)
unsigned int ecnt_br_deliver_hook_fn(const struct nf_hook_ops *ops,
				     struct sk_buff *skb,
				     const struct net_device *in,
				     const struct net_device *out,
				     int (*okfn)(struct sk_buff *))
{
	if (skb->vlan_tag_flag & VLAN_TAG_IGMP_QUERYFLAG) {
		skb->vlan_tag_flag &= ~(VLAN_TAG_IGMP_QUERYFLAG);
		if (NULL != skb->dev && ('n' == skb->dev->name[0] && 'a' == skb->dev->name[1] && 's' == skb->dev->name[2])) {
			return NF_DROP;
		}
	}

	return NF_ACCEPT;
}
#endif /*TCSUPPORT_COMPILE*/
