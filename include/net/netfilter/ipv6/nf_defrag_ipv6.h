#ifndef _NF_DEFRAG_IPV6_H
#define _NF_DEFRAG_IPV6_H

extern void nf_defrag_ipv6_enable(void);

extern int nf_ct_frag6_init(void);
extern void nf_ct_frag6_cleanup(void);
int nf_ct_frag6_gather(struct sk_buff *skb, u32 user);

struct inet_frags_ctl;

#endif /* _NF_DEFRAG_IPV6_H */
