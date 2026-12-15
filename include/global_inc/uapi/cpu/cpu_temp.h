// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef __UAPI_CPU_TEMP_H__
#define __UAPI_CPU_TEMP_H__

/**
 * \file  cpu_temp.h
 * \brief This file is cpu temperature header file that will be exported for get CPU temperature use.
 * \author ECONET
 * \date     2020-12-02
 * \version  A001
 * \copyright EcoNet Inc
 */

#define CPU_TEMP_SOCK "/tmp/cpu_temp_sock"
#define CPU_TEMP_MSG_LEN 32
#define MAX_CLIENTS 5

typedef struct cpu_temp_msg_s {
	int cpu_temp;
} cpu_temp_msg_t;

#endif
