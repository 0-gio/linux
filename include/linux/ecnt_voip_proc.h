// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef __VOIP_PROC_H
#define __VOIP_PROC_H

#if /*TCSUPPORT_COMPILE*/ IS_ENABLED(CONFIG_TCSUPPORT_CT_VOIP_QOS)
extern void ecnt_voip_qos_proc_init(void);
extern void ecnt_voip_qos_proc_dest(void);
#endif /*TCSUPPORT_COMPILE*/
#endif
