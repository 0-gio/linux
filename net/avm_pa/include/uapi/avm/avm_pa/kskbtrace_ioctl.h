/* SPDX-License-Identifier: (BSD-2-Clause OR GPL-2.0-or-later) WITH Linux-syscall-note
 *
 * vim:set noexpandtab shiftwidth=8 tabstop=8 fileencoding=utf-8:
 */

#ifndef KSKBTRACE_IOCTL_H
#define KSKBTRACE_IOCTL_H

/* ------------------------------------------------------------------------- */

#define KSKBTRACE_BASEDEVNAME "kskbtrace"
#define KSKBTRACE_DEVNAME     "/dev/" KSKBTRACE_BASEDEVNAME

#define KSKBTRACE_BASEPROCDIR      "kskbtrace"
#define KSKBTRACE_PROC_FN_ONE_LINE "oneline"
#define KSKBTRACE_PROCFN           "/proc/" KSKBTRACE_BASEPROCDIR "/" KSKBTRACE_PROC_FN_ONE_LINE

/* ------------------------------------------------------------------------- */

#define KSKBTRACE_NAMSIZ 128

/* ------------------------------------------------------------------------- */

struct kskbtrace_startstop_struct {
	char name[KSKBTRACE_NAMSIZ];
	char trace_ifname[IFNAMSIZ + 1];
};

/* ------------------------------------------------------------------------- */

#define KSKBTRACE_START _IOWR('T', 0x00, struct kskbtrace_startstop_struct)
#define KSKBTRACE_STOP  _IOWR('T', 0x01, struct kskbtrace_startstop_struct)

#endif // KSKBTRACE_IOCTL_H
