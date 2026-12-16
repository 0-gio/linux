// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_SEMAPHORE_H_
#define _ECNT_SEMAPHORE_H_

#include <linux/semaphore.h>

#if IS_ENABLED(CONFIG_TCSUPPORT_NEW_SPIFLASH)
extern int down_Normal_interruptible(struct semaphore *sem);
extern void up_Normal(struct semaphore *sem);
#endif

#endif
