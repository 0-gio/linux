// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _XHCI_MTK_POWER_H
#define _XHCI_MTK_POWER_H

#include <linux/usb.h>
#include "../mu3h_drv/xhci.h"

void enableXhciAllPortPower(struct xhci_hcd *xhci);
void enableAllClockPower(struct device *dev);
void disableAllClockPower(struct device *dev);
void disablePortClockPower(struct device *dev, int port_index, int port_rev);
void enablePortClockPower(struct device *dev, int port_index, int port_rev);
void enableXhciPortPower(struct xhci_hcd *xhci, int port_id);
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
struct mtk_u3h_hw;
int get_hcd_port_id(struct mtk_u3h_hw *u3h_hw);
#endif

#endif
