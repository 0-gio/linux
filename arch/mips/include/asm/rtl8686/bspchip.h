/*
 * Realtek Semiconductor Corp.
 *
 * bsp/bspchip.h:
 *   bsp chip address and IRQ mapping file
 *
 * Copyright (C) 2006-2015 Tony Wu (tonywu@realtek.com)
 */

#ifndef _BSPCHIP_H_
#define _BSPCHIP_H_

#include <linux/version.h>

#include <asm/mach-generic/irq.h>

/*
 * Register access macro
 */
#ifndef REG32
#define REG32(reg)	(*(volatile unsigned int   *)((unsigned int)reg))
#endif
#ifndef REG16
#define REG16(reg)	(*(volatile unsigned short *)((unsigned int)reg))
#endif
#ifndef REG08
#define REG08(reg)	(*(volatile unsigned char  *)((unsigned int)reg))
#endif
#ifndef REG8
#define REG8(reg)   (*(volatile unsigned char  *)((unsigned int)reg))
#endif
#define WRITE_MEM32(addr, val)   (*(volatile unsigned int *)   (addr)) = (val)
#define READ_MEM32(addr)         (*(volatile unsigned int *)   (addr))
#define WRITE_MEM16(addr, val)   (*(volatile unsigned short *) (addr)) = (val)
#define READ_MEM16(addr)         (*(volatile unsigned short *) (addr))
#define WRITE_MEM8(addr, val)    (*(volatile unsigned char *)  (addr)) = (val)
#define READ_MEM8(addr)          (*(volatile unsigned char *)  (addr))

#define PADDR(addr)  ((addr) & 0x1FFFFFFF)

#if defined(CONFIG_RTL8686)
#include "bspchip_8686.h"
#else
error
#endif

#endif   /* _BSPCHIP_H */
