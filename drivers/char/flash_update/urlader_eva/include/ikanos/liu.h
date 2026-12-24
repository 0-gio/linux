/* =============================================================================
 *
 * Copyright (C) 2001 Analog Devices Inc. All rights reserved
 *
 * The information and source code contained herein is the exclusive property
 * of Analog Devices and may not be disclosed, examined or reproduced in whole
 * or in part without the explicit written authorization from Analog Devices.
 *
 * ===========================================================================*/

/*======================================================================
 *
 * Copyright (C) 2000 Chiplogic Inc. All rights reserved
 *
 * The information and source code contained herein is the exclusive
 * property of Chiplogic and may not be disclosed, examined, or
 * reproduced in whole or in part without explicit written authorization
 * of the company.
 *
 *======================================================================
 */

/*======================================================================
 * File Name    :       liu.h
 * Description  :       Details of sierra ethernet controller registers
 * CVS ID       :       $$
 *======================================================================
 */

  // They rely on the following naming conventions:
  //  XX_BIT            The bit position of the single bit XX
  //  YY_FST            The bit position of the LSB of bitfield YY
  //  YY_LEN            The number of bit in the bitfield YY

  //  UX		register with X bits

#ifndef _LIU_H
#define _LIU_H

#ifdef __cplusplus
extern "C" {
#endif

/* include files */

#define  LIU_BASE_ADDRESS       0xb9110880
#define  LIU2_BASE_ADDRESS      0xb9150880

typedef struct _LIU_REGISTERS
{
        /* port configuration register */
        /* 0x0880 */    volatile   unsigned int   port_cfg;
        #define   GIG_ReEntLim_FST   12
        #define   GIG_ReEntLim_LEN    4
        #define   GIG_Pre_FST         9
        #define   GIG_Pre_LEN         3
        #define   GIG_PhyLpBk_BIT     8
        #define   GIG_SusPauFrm_BIT   6
        #define   GIG_Duplex_BIT      5
        #define   GIG_TxFcEn_FST      3
        #define   GIG_TxFcEn_LEN      2
        #define   GIG_Speed_FST       1
        #define   GIG_Speed_LEN       2
        #define   GIG_PadEn_BIT       0

        /* 0x0884 */    volatile   unsigned int   arc_ctl;    /* the bits are
                                        inverted in vx180 compared to vx160 */
        #define   GIG_AddrFltEn_BIT     0
        #define   GIG_Mcast_BIT         3
        #define   GIG_Bcast_BIT         4

        /* 0x0888 */    volatile   unsigned int   arc_st_ctrl;        /* station
                                           enable reg - 1 bit for each addr  in the table*/
        /* 0x088c */    volatile   unsigned int   revlpbk;
        /* 0x0890 */    volatile   unsigned int   reserved3;
        /* 0x0894 */    volatile   unsigned int   reserved4;
        /* 0x0898 */    volatile   unsigned int   reserved5;

        /* 0x089c */    volatile   unsigned int   cgrcr;      /* soft reset cfg */
        #define      GIG_SFTRST_BIT      1
        #define      GIG_PSFTRST         6

        /* 0x08a0 */    volatile   unsigned int   dbgcfg;     /* debug config reg */
        /* 0x08a4 */    volatile   unsigned int   rxpf;       /* rx pause frame ctrl reg */
        /* 0x08a8 */    volatile   unsigned int   xpdis_ipg;  /* xmii port disable and IPG value reg */
        #define      GIG_RxDis_BIT      15
        #define      GIG_TxDis_BIT      14
        #define      GIG_PrtEn_BIT      13
        #define      GIG_IpgVal_FST     0
        #define      GIG_IpgVal_LEN     6

        /* 0x08ac */    volatile   unsigned int   reserved6;
        /* 0x08b0 */    volatile   unsigned int   reserved7;
        /* 0x08b4 */    volatile   unsigned int   reserved8;
        /* 0x08b8 */    volatile   unsigned int   reserved9;
        /* 0x08bc */    volatile   unsigned int   reserved10;
        /* 0x08c0 */    volatile   unsigned int   reserved11;
        /* 0x08c4 */    volatile   unsigned int   reserved12;

        /* 0x08c8 */    volatile   unsigned int   minfrmsz;   /* min frm size 16 bits */
        /* 0x08cc */    volatile   unsigned int   maxfrmsz;   /* max frm size 16 bits */


        /* 0x08d0 */    volatile   unsigned int   xscr;       /* needed for pause
                                                           frame and IFG operation */

        /* 0x08d4 */    volatile   unsigned int   reserved13;
        /* 0x08d8 */    volatile   unsigned int   reserved14;
        /* 0x08dc */    volatile   unsigned int   reserved15;
        /* 0x08e0 */    volatile   unsigned int   reserved16;
        /* 0x08e4 */    volatile   unsigned int   reserved17;
        /* 0x08e8 */    volatile   unsigned int   reserved18;

        /* 0x08ec */    volatile   unsigned int   jamc;
        /* 0x08f0 */    volatile   unsigned int   jamd;

        /* 0x08f4 */    volatile   unsigned int   reserved19;
        /* 0x08f8 */    volatile   unsigned int   reserved20;
        /* 0x08fc */    volatile   unsigned int   reserved21;

        /* 0x0900 */    volatile   unsigned int   pfsarlo;
        /* 0x0904 */    volatile   unsigned int   pfsarhi;
        /* 0x0908 */    volatile   unsigned int   pfcrcQ0;
        /* 0x090c */    volatile   unsigned int   rfcrcQ0;

        /* 0x0930     volatile   unsigned int   pqer;  pause queue enable register */


} LIU_REGISTERS, *PLIU_REGISTERS;

typedef struct _LIU_SAT_TABLE_
{
  /* 0x0a00 */  volatile   unsigned int   sat0_1;    // 15-0 bits
  /* 0x0a04 */  volatile   unsigned int   sat0_2;    // 31-15 used
  /* 0x0a08 */  volatile   unsigned int   sat0_3;    // 47-32 used

  /* 0x0a0c */  volatile   unsigned int   sat1_1;    // 15-0 bits
  /* 0x0a10 */  volatile   unsigned int   sat1_2;    // 31-15 used
  /* 0x0a14 */  volatile   unsigned int   sat1_3;    // 47-32 used

  /* 0x0a18 */  volatile   unsigned int   sat2_1;    // 15-0 bits
  /* 0x0a1c */  volatile   unsigned int   sat2_2;    // 31-15 used
  /* 0x0a20 */  volatile   unsigned int   sat2_3;    // 47-32 used

  /* 0x0a24 */  volatile   unsigned int   sat3_1;    // 15-0 bits
  /* 0x0a28 */  volatile   unsigned int   sat3_2;    // 31-15 used
  /* 0x0a2c */  volatile   unsigned int   sat3_3;    // 47-32 used

  /* 0x0a30 */  volatile   unsigned int   sat4_1;    // 15-0 bits
  /* 0x0a34 */  volatile   unsigned int   sat4_2;    // 31-15 used
  /* 0x0a38 */  volatile   unsigned int   sat4_3;    // 47-32 used

  /* 0x0a3c */  volatile   unsigned int   reserved1;    // 15-0 bits

  /* 0x0a40 */  volatile   unsigned int   sat5_1;    // 15-0 bits
  /* 0x0a44 */  volatile   unsigned int   sat5_2;    // 31-15 used
  /* 0x0a48 */  volatile   unsigned int   sat5_3;    // 47-32 used

  /* 0x0a4c */  volatile   unsigned int   sat6_1;    // 15-0 bits
  /* 0x0a50 */  volatile   unsigned int   sat6_2;    // 31-15 used
  /* 0x0a54 */  volatile   unsigned int   sat6_3;    // 47-32 used

  /* 0x0a58 */  volatile   unsigned int   sat7_1;    // 15-0 bits
  /* 0x0a5c */  volatile   unsigned int   sat7_2;    // 31-15 used
  /* 0x0a60 */  volatile   unsigned int   sat7_3;    // 47-32 used

} LIU_SAT_TABLE;

#ifdef __cplusplus
}
#endif

#endif /* for the #define _liu.h */


