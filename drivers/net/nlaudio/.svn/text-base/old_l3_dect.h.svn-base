#ifndef _L3_DECT_H_
#define _L3_DECT_H_

/* Functions and header with look-n-feel like skbuff, netlink, etc. */
#pragma pack (1)
struct damsghdr {
	u8 damsg_len;
	u8 damsg_type;
};
#pragma pack ()

#define DAMSG_HDRLEN ((u8)sizeof(struct damsghdr))
#define DAMSG_LEN(len) ((len) + DAMSG_HDRLEN)
#define DAMSG_DATA(dah) ((void*)(((char*)(dah))+DAMSG_HDRLEN))

static inline void* damsg_put(struct damsghdr* dah, u8 type, u8 len)
{
		dah->damsg_type = type;
		dah->damsg_len = DAMSG_LEN(len);
		return DAMSG_DATA(dah);
}

#endif /* _L3_DECT_H_ */
