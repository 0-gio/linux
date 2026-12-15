#ifndef _LINUX_NDI_H
#define _LINUX_NDI_H

#include <linux/if_ether.h>
#include <linux/list.h>
#include <linux/ip.h>
#include <linux/ipv6.h>
#include <uapi/linux/ndi.h>
#include <linux/dpi.h>

struct sec_path;

enum ndi_dev_flags {
	NDI_DEV_IGNORE_BIT = 0,
	NDI_DEV_STALE_BIT,
	NDI_DEV_IS_XFRM_BIT,
};

struct ndi_dev {
	u32			id;
	struct in_addr		ip4;
	struct in6_addr		ip6;
	u8			mac[ETH_ALEN];
	char			hostname[NDI_HOSTNAME_MAX_LEN];
#if IS_ENABLED(CONFIG_BCM_DPI)
	struct dpi_dev		dpi;
#endif
	struct net_device	*netdev;
	u8			state;
	u8			probe_count;
	atomic_t		sa_count;
	unsigned long		flags;

	atomic_t		refcount;
	struct hlist_node	node;
};

struct ndi_info {
	struct ndi_dev		*dev;
	unsigned long		flags;
};

struct ndi_dev *ndi_dev_find_by_id(u32 id);

#endif /* _LINUX_NDI_H */
