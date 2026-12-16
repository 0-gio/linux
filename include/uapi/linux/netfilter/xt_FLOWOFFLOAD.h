/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */
#ifndef _XT_FLOWOFFLOAD_H
#define _XT_FLOWOFFLOAD_H

#include <linux/types.h>

enum {
	XT_FLOWOFFLOAD_HW_BIT   = 0,
	XT_FLOWOFFLOAD_HW	= (1 << XT_FLOWOFFLOAD_HW_BIT),

	XT_FLOWOFFLOAD_XFRM_BIT = 1,
	XT_FLOWOFFLOAD_XFRM	= (1 << XT_FLOWOFFLOAD_XFRM_BIT),

	__XT_FLOWOFFLOAD_MAX_BIT = 2,
	XT_FLOWOFFLOAD_MASK	= ((1 << __XT_FLOWOFFLOAD_MAX_BIT) - 1)
};

struct xt_flowoffload_target_info {
	__u32 flags;
};

enum {
	XT_XFRMOFFLOAD_HW	= 1 << 0,

	XT_XFRMOFFLOAD_MASK	= XT_XFRMOFFLOAD_HW,
};

struct xt_xfrmoffload_target_info {
	__u32 flags;
};

#endif /* _XT_FLOWOFFLOAD_H */
