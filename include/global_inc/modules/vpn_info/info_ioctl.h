// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef __INFO_IOCTL_H__
#define __INFO_IOCTL_H__

#include "../../uapi/modules/vpn_info/info_ioctl.h"

int InfoRegIoctlHandler(void);
void InfoUnRegIoctlHandler(void);

#endif
