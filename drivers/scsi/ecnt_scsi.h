// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_SCSI_H_
#define _ECNT_SCSI_H_

#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/uaccess.h>

extern int send_signal_to_app(int signal);
extern int init_auto_mount(void);

#endif
