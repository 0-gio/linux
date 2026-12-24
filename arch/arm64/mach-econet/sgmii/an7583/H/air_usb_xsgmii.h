// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _AIR_UXB_XSGMII_
#define _AIR_UXB_XSGMII_
u32 USB_xSGMII_API(u8 xsgmii, u8 mod, u8 an, u8 rate);
void USB_xSGMII_Ver(void);
void USB_xSGMII_Disconnect(u8 mod);
void USB_xSGMII_Dbg(u8 xsgmii, u8 mod, u8 an, u8 rate);
#endif
