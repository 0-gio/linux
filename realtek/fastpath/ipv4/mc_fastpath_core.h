#ifndef	__MC_FASTPATH_CORE_H__
#define	__MC_FASTPATH_CORE_H__

#define MULTICAST(x)    (((x) & htonl(0xf0000000)) == htonl(0xe0000000))

int MC_FastPath_Enter(struct sk_buff *skb);

#endif	/* __MC_FASTPATH_CORE_H__ */

