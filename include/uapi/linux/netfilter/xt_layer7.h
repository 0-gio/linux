// SPDX-License-Identifier: GPL-2.0-only WITH Linux-syscall-note
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _XT_LAYER7_H
#define _XT_LAYER7_H

#define MAX_PATTERN_LEN 8192
#define MAX_PROTOCOL_LEN 256

/*wsq uapi  wsq*/

struct xt_layer7_info {
	char protocol[MAX_PROTOCOL_LEN];
	char pattern[MAX_PATTERN_LEN];
	u_int8_t invert;
};
#endif
