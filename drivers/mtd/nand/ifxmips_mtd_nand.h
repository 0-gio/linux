/******************************************************************************
**
** FILE NAME    : ifxmips_nand.h
** PROJECT      : UEIP
** MODULES      : NAND Flash
**
** DATE         : 05 Aug 2008
** AUTHOR       : Lei Chuanhua 
** DESCRIPTION  : NAND Flash MTD Driver
** COPYRIGHT    :       Copyright (c) 2008
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author      $Version   $Comment
** 05 Aug 2008  Lei Chuanhua  1.0        initial version
*******************************************************************************/
#ifndef IFXMIPS_NAND_H
#define IFXMIPS_NAND_H


#if defined(CONFIG_DANUBE)
/*pliu:  20081107 +*/
#define ENABLE_PULSE_ALE                1
/*1: ALE toggles between multiple address */
/*0: ALE stays valid across multiple address */
#define CS_LATCH		0
/*1: CS stays valid until it clears explicitly */
/*0: CS toggles between multiple read/write cycles. ENABEL_PULSE_ALE has to 1 in this case */
#define CHIP_DELAY		20
#define RDBY_NOT_USED		1
/*1: ready/busy signal is not used */
/*pliu:  20081107 -*/
#endif


#define NAND_PHYS_BASE              0x14000000
#define NAND_BASE_ADDRESS           (NAND_PHYS_BASE | KSEG1)
#define NAND_CON_CE         (1<<20) 

#define NAND_WRITE(addr, val)     \
    /*--- spin_lock_irqsave(&ifx_nand_spinlock, ifx_nand_spinlock_flags); \ ---*/\
    *((volatile u8*)(NAND_BASE_ADDRESS | (addr))) = val; while((IFX_REG_R32(IFX_EBU_NAND_WAIT) & IFX_EBU_NAND_WAIT_WR_C) == 0); \
    /*--- spin_unlock_irqrestore(&ifx_nand_spinlock, ifx_nand_spinlock_flags); ---*/

#define NAND_READ(addr, val)      val = *((volatile u8*)(NAND_BASE_ADDRESS | (addr)))
#define NAND_CE_SET     IFX_REG_W32_MASK(0,NAND_CON_CE,IFX_EBU_NAND_CON);
#define NAND_CE_CLEAR   IFX_REG_W32_MASK(NAND_CON_CE,0,IFX_EBU_NAND_CON);
#define NAND_READY        ((IFX_REG_R32(IFX_EBU_NAND_WAIT) & IFX_EBU_NAND_WAIT_RD) == IFX_EBU_NAND_WAIT_RD)
#define NAND_READY_CLEAR  IFX_REG_W32(0,IFX_EBU_NAND_WAIT);

/*
 * In NAND_CON register, bit18~bit23 is related to the following cmd
 * decoder 
 * Lat_en             cmd decoder      meaning
 * ---------------------------------------------
 * bit18              bit2             ALE
 * bit19              bit3             CLE
 * bit20              bit4             CS#
 * bit21              bit5             SE#
 * bit22              bit6             WP#
 * bit23              bit7             PRE
 */
 
#define NAND_CMD_ALE        (1<<2)
#define NAND_CMD_CLE        (1<<3)
#define NAND_CMD_CS         (1<<4)

#define NAND_WRITE_CMD      (NAND_CMD_CS | NAND_CMD_CLE)
#define NAND_WRITE_ADDR     (NAND_CMD_CS | NAND_CMD_ALE)
#define NAND_WRITE_DATA     (NAND_CMD_CS)
#define NAND_READ_DATA      (NAND_CMD_CS)
#define NAND_WRITE_CMD_RESET    0xff

#if defined(CONFIG_DANUBE)
#if defined(ENABLE_PULSE_ALE) && ENABLE_PULSE_ALE
#define NAND_WRITE_ADDR_OVER         NAND_WRITE_ADDR
#else
#define NAND_WRITE_ADDR_OVER          (NAND_CMD_CS) 
#endif 
#endif //defined(CONFIG_DANUBE)

#define IFX_ATC_NAND        0xc176
#define IFX_BTC_NAND        0xc166
#define ST_512WB2_NAND      0x2076

/* GPIO global view */
#define IFX_NAND_ALE    13
#define IFX_NAND_CLE    24
#define IFX_NAND_CS1    23
#define IFX_NAND_RDY    48  /* NFLASH_READY */
#define IFX_NAND_RD     49  /* NFLASH_READ_N */

#endif /* IFXMIPS_NAND_H */

