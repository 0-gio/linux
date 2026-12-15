/******************************************************************************
**
** FILE NAME    : ar9.c
** PROJECT      : IFX UEIP
** MODULES      : BSP Basic
**
** DATE         : 27 May 2009
** AUTHOR       : Xu Liang
** DESCRIPTION  : source file for AR9
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 27 May 2009   Xu Liang        The first UEIP release
*******************************************************************************/



#include <linux/module.h>
#include <linux/types.h>
#include <linux/kallsyms.h>

/*
 *  Chip Specific Head File
 */
#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>

/*
 *  Chip Specific Variable/Function
 */

static char g_pkt_base[2000] __initdata __attribute__((__aligned__(32)));
static void __init ifx_dplus_clean(void)
{
#define DMRX_PKTCNT         ((volatile unsigned int *)0xbe191858)

    unsigned int desc_base[2] __attribute__((__aligned__(8)));
    int i;
    volatile unsigned int j;

    if ( (IFX_REG_R32((volatile unsigned int *)IFX_SW_PS) & 0x0001) != 0 )  //  if port 0 link up, force it down
        IFX_REG_W32_MASK(1 << 18, 1 << 17, (volatile unsigned int *)IFX_SW_P0_CTL);
    if ( (IFX_REG_R32((volatile unsigned int *)IFX_SW_PS) & 0x0100) != 0 )  //  if port 1 link up, force it down
        IFX_REG_W32_MASK(1 << 18, 1 << 17, (volatile unsigned int *)IFX_SW_P1_CTL);

    if ( (IFX_REG_R32(DMRX_PKTCNT) & 0xFF) == 0 )
        return;

    for ( i = 0; i < 8; i += 2 ) {
        IFX_REG_W32(i, IFX_DMA_CS(0));
        IFX_REG_W32(1, IFX_DMA_CDLEN(0));   //  only 1 descriptor
        IFX_REG_W32((unsigned int)desc_base, IFX_DMA_CDBA(0));//  use local variable (array) as descriptor base address
        desc_base[0] = 0xB0000000 | sizeof(g_pkt_base);
        desc_base[1] = KSEG1ADDR((unsigned int)g_pkt_base);

        IFX_REG_W32_MASK(0, 1, IFX_DMA_CCTRL(0));   //  start receiving
        while ( 1 ) {
            for ( j = 0; j < 1000; j++ );   //  assume packet can be finished within 1000 loops
            if ( (desc_base[0] & 0x80000000) != 0 ) //  no more packet
                break;
            desc_base[0] = 0xB0000000 | sizeof(g_pkt_base);
        }
        IFX_REG_W32_MASK(1, 0, IFX_DMA_CCTRL(0));   //  stop receiving
    }
}

void __init ifx_chip_setup(void)
{
    ifx_dplus_clean();
}

void (*ifx_bsp_basic_mps_decrypt)(unsigned int addr, int n) = (void (*)(unsigned int, int))0xbfc017c4;
EXPORT_SYMBOL(ifx_bsp_basic_mps_decrypt);
