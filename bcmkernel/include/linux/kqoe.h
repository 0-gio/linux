#ifndef _KQOE_H
#define _KQOE_H
#include <uapi/linux/kqoe.h>

struct kqoe_ct_dir {
	u32		ifindex;
	s16		queue;
	u8		eg_prio;
	u8		eg_dscp;
	u8		in_dscp;
	u8		eg_tid;
	u8		in_tid;
};

struct kqoe_ct_info {
	struct kqoe_ct_dir	dir[2];
	unsigned long		flags;
};

#endif /* _KQOE_H */
