#ifndef _UAPI_LINUX_NDI_H
#define _UAPI_LINUX_NDI_H

/* 256 was chosen as the max length of a hostname in a DHCP packet is 255. */
#define NDI_HOSTNAME_MAX_LEN		256

enum ndi_ct_flags {
	NDI_FINISHED_BIT = 0,
	NDI_ORIG_IS_WAN_BIT,
	NDI_REPL_IS_WAN_BIT,
};

enum {
	NDINLGRP_NONE,
	NDINLGRP_DEV,

	__NDINLGRP_MAX
#define NDINLGRP_MAX		(__NDINLGRP_MAX - 1)
};

enum {
	NDINL_BASE = 16,

	NDINL_NEWDEVICE = 16,
	NDINL_DELDEVICE,
	NDINL_GETDEVICE,
	NDINL_SETDEVICE,

	__NDINL_MAX,
#define NDINL_MAX		(__NDINL_MAX - 1)
};

/*
 * The following describe the netlink attributes used by NDI when
 * transferring data to/from userspace.
 */
enum {
	NDIA_DEV_UNSPEC,
	NDIA_DEV_ID,
	NDIA_DEV_IP4,
	NDIA_DEV_IP6,
	NDIA_DEV_MAC,
	NDIA_DEV_HOSTNAME,
	NDIA_DEV_ONLINE,
	NDIA_DEV_FLAGS,
	/* dpi fields */
	NDIA_DEV_DPI_VENDOR,
	NDIA_DEV_DPI_OS,
	NDIA_DEV_DPI_OS_CLASS,
	NDIA_DEV_DPI_ID,
	NDIA_DEV_DPI_CATEGORY,
	NDIA_DEV_DPI_FAMILY,
	NDIA_DEV_DPI_PRIO,
	NDIA_DEV_PADDING,
	NDIA_DEV_INTF,
	__NDIA_DEV_MAX
};
#define NDIA_DEV_MAX	(__NDIA_DEV_MAX - 1)

#endif /* _UAPI_LINUX_NDI_H */
