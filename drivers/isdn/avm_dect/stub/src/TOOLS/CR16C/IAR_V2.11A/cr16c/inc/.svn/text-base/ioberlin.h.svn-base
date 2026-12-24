
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C Berlin FPGA
 * Evaluation Board. Information is based on the CR16C FPGA Architecture
 * Specification V0.4.
 *      
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001 - 2004 IAR Systems. All rights reserved.
 *
 * $Revision: 1.5 
 **************************************************/

#ifndef __IOBERLIN_H
#define __IOBERLIN_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOMLX5100.H file for use with ICCCR16C/ACR16C only
#endif

 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Bus Interface Unit
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char BCFG;
  struct
  {
    unsigned char EWR            : 1;  
    unsigned char OBR            : 1;  
    unsigned char ISTL           : 1;  
  } BCFG_bit;
} @ 0xFF1100;
  
 

__no_init volatile union
{
  unsigned short IOCFG;
  struct
  {
    unsigned short WAIT          : 3;  
    unsigned short HOLD          : 2;  
    unsigned short               : 2;  
    unsigned short BW            : 1;  
    unsigned short               : 1;  
    unsigned short IPST          : 1;  
  } IOCFG_bit;
} @ 0xFF1102;
  
 

__no_init volatile union
{
  unsigned short SZCFG0;
  struct
  {
    unsigned short WAIT          : 3;  
    unsigned short HOLD          : 2;  
    unsigned short RBE           : 1;  
    unsigned short WBR           : 1;  
    unsigned short BW            : 1;  
    unsigned short               : 1;  
    unsigned short IPST          : 1;  
    unsigned short IPRE          : 1;  
    unsigned short FRE           : 1;  
  } SZCFG0_bit;
} @ 0xFF1104;
  
 

__no_init volatile union
{
  unsigned short SZCFG1;
  struct
  {
    unsigned short WAIT          : 3;  
    unsigned short HOLD          : 2;  
    unsigned short RBE           : 1;  
    unsigned short WBR           : 1;  
    unsigned short BW            : 1;  
    unsigned short               : 1;  
    unsigned short IPST          : 1;  
    unsigned short IPRE          : 1;  
    unsigned short FRE           : 1;  
  } SZCFG1_bit;
} @ 0xFF1106;
  
 

__no_init volatile union
{
  unsigned short SZCFG2;
  struct
  {
    unsigned short WAIT          : 3;  
    unsigned short HOLD          : 2;  
    unsigned short RBE           : 1;  
    unsigned short WBR           : 1;  
    unsigned short BW            : 1;  
    unsigned short               : 1;  
    unsigned short IPST          : 1;  
    unsigned short IPRE          : 1;  
    unsigned short FRE           : 1;  
  } SZCFG2_bit;
} @ 0xFF1108;
  
 

/*-------------------------------------------------------------------------
 *   System Configuration
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char MCFG @ 0xFF1110;  
  
 

__no_init volatile union
{
  unsigned char DBGCFG;
  struct
  {
    unsigned char ON             : 1;  
    unsigned char FREEZE         : 1;  
  } DBGCFG_bit;
} @ 0xFF1112;
  
 __no_init volatile unsigned char MSTAT @ 0xFF1114;  
  
 __no_init volatile unsigned char TMODE @ 0xFF1120;  
  
 

/*-------------------------------------------------------------------------
 *   General Purpose I/O
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char PBALT @ 0xFFFEC0;  
  
 __no_init volatile unsigned char PBDIR @ 0xFFFEC2;  
  
 __no_init volatile unsigned char PBDIN @ 0xFFFEC4;  
  
 __no_init volatile unsigned char PBDOUT @ 0xFFFEC6;  
  
 __no_init volatile unsigned char PBWKPU @ 0xFFFEC8;  
  
 __no_init volatile unsigned char PBALTS @ 0xFFFECC;  
  
 __no_init volatile unsigned char PCALT @ 0xFFFEE0;  
  
 __no_init volatile unsigned char PCDIR @ 0xFFFEE2;  
  
 __no_init volatile unsigned char PCDIN @ 0xFFFEE4;  
  
 __no_init volatile unsigned char PCDOUT @ 0xFFFEE6;  
  
 __no_init volatile unsigned char PCWKPU @ 0xFFFEE8;  
  
 __no_init volatile unsigned char PCALTS @ 0xFFFEEC;  
  
 

/*-------------------------------------------------------------------------
 *   Alternate Function I/O
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char PFALT @ 0xFFFF20;  
  
 __no_init volatile unsigned char PFDIR @ 0xFFFF22;  
  
 __no_init volatile unsigned char PFDIN @ 0xFFFF24;  
  
 __no_init volatile unsigned char PFDOUT @ 0xFFFF26;  
  
 __no_init volatile unsigned char PFWKPU @ 0xFFFF28;  
  
 __no_init volatile unsigned char PFALTS @ 0xFFFF2C;  
  
 __no_init volatile unsigned char PGALT @ 0xFFFEA0;  
  
 __no_init volatile unsigned char PGDIR @ 0xFFFEA2;  
  
 __no_init volatile unsigned char PGDIN @ 0xFFFEA4;  
  
 __no_init volatile unsigned char PGDOUT @ 0xFFFEA6;  
  
 __no_init volatile unsigned char PGWKPU @ 0xFFFEA8;  
  
 __no_init volatile unsigned char PGALTS @ 0xFFFEAC;  
  
 

/*-------------------------------------------------------------------------
 *   Interrupt
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char IVCT;
  struct
  {
    unsigned char INTVEC         : 6;  
  } IVCT_bit;
} @ 0xFFFE00;
  
 

__no_init volatile union
{
  unsigned char NMISTAT;
  struct
  {
    unsigned char EXT            : 1;  
    unsigned char UND            : 1;  
    unsigned char ERR            : 1;  
    unsigned char WD             : 1;  
  } NMISTAT_bit;
} @ 0xFFFE02;
  
 

__no_init volatile union
{
  unsigned char EXNMI;
  struct
  {
    unsigned char EN             : 1;  
    unsigned char PIN            : 1;  
    unsigned char ENLCK          : 1;  
    unsigned char TST            : 1;  
  } EXNMI_bit;
} @ 0xFFFE04;
  
 

__no_init volatile union
{
  unsigned char NMIMNTR;
  struct
  {
    unsigned char EXT            : 1;  
    unsigned char UND            : 1;  
    unsigned char ERR            : 1;  
    unsigned char WD             : 1;  
  } NMIMNTR_bit;
} @ 0xFFFE06;
  
 

__no_init volatile union
{
  unsigned short ISTAT0;
  struct
  {
    unsigned short IST0          : 1;  
    unsigned short IST1          : 1;  
    unsigned short IST2          : 1;  
    unsigned short IST3          : 1;  
    unsigned short IST4          : 1;  
    unsigned short IST5          : 1;  
    unsigned short IST6          : 1;  
    unsigned short IST7          : 1;  
    unsigned short IST8          : 1;  
    unsigned short IST9          : 1;  
    unsigned short IST10         : 1;  
    unsigned short IST11         : 1;  
    unsigned short IST12         : 1;  
    unsigned short IST13         : 1;  
    unsigned short IST14         : 1;  
    unsigned short IST15         : 1;  
  } ISTAT0_bit;
} @ 0xFFFE0A;
  
 

__no_init volatile union
{
  unsigned short ISTAT1;
  struct
  {
    unsigned short IST16         : 1;  
    unsigned short IST17         : 1;  
    unsigned short IST18         : 1;  
    unsigned short IST19         : 1;  
    unsigned short IST20         : 1;  
    unsigned short IST21         : 1;  
    unsigned short IST22         : 1;  
    unsigned short IST23         : 1;  
    unsigned short IST24         : 1;  
    unsigned short IST25         : 1;  
    unsigned short IST26         : 1;  
    unsigned short IST27         : 1;  
    unsigned short IST28         : 1;  
    unsigned short IST29         : 1;  
    unsigned short IST30         : 1;  
    unsigned short IST31         : 1;  
  } ISTAT1_bit;
} @ 0xFFFE0C;
  
 

__no_init volatile union
{
  unsigned short IENAM0;
  struct
  {
    unsigned short IENA0         : 1;  
    unsigned short IENA1         : 1;  
    unsigned short IENA2         : 1;  
    unsigned short IENA3         : 1;  
    unsigned short IENA4         : 1;  
    unsigned short IENA5         : 1;  
    unsigned short IENA6         : 1;  
    unsigned short IENA7         : 1;  
    unsigned short IENA8         : 1;  
    unsigned short IENA9         : 1;  
    unsigned short IENA10        : 1;  
    unsigned short IENA11        : 1;  
    unsigned short IENA12        : 1;  
    unsigned short IENA13        : 1;  
    unsigned short IENA14        : 1;  
    unsigned short IENA15        : 1;  
  } IENAM0_bit;
} @ 0xFFFE0E;
  
 

__no_init volatile union
{
  unsigned short IENAM1;
  struct
  {
    unsigned short IENA16        : 1;  
    unsigned short IENA17        : 1;  
    unsigned short IENA18        : 1;  
    unsigned short IENA19        : 1;  
    unsigned short IENA20        : 1;  
    unsigned short IENA21        : 1;  
    unsigned short IENA22        : 1;  
    unsigned short IENA23        : 1;  
    unsigned short IENA24        : 1;  
    unsigned short IENA25        : 1;  
    unsigned short IENA26        : 1;  
    unsigned short IENA27        : 1;  
    unsigned short IENA28        : 1;  
    unsigned short IENA29        : 1;  
    unsigned short IENA30        : 1;  
    unsigned short IENA31        : 1;  
  } IENAM1_bit;
} @ 0xFFFE10;
  
 

__no_init volatile union
{
  unsigned short IDBG;
  struct
  {
    unsigned short INTVECT       : 6;  
    unsigned short IRQVECT       : 6;  
  } IDBG_bit;
} @ 0xFFFE1A;
  
 __no_init volatile unsigned short ITEST0 @ 0xFFFE1C;  
  
 __no_init volatile unsigned short ITEST1 @ 0xFFFE1E;  
  
 

/*-------------------------------------------------------------------------
 *   USART
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char UTBUF @ 0xFFFE40;  
  
 __no_init volatile unsigned char URBUF @ 0xFFFE42;  
  
 

__no_init volatile union
{
  unsigned char UICTRL;
  struct
  {
    unsigned char UTBE           : 1;  
    unsigned char URBF           : 1;  
    unsigned char                : 3;  
    unsigned char UETI           : 1;  
    unsigned char UERI           : 1;  
    unsigned char UEEI           : 1;  
  } UICTRL_bit;
} @ 0xFFFE44;
  
 

__no_init volatile union
{
  unsigned char USTAT;
  struct
  {
    unsigned char UPE            : 1;  
    unsigned char UFE            : 1;  
    unsigned char UDOE           : 1;  
    unsigned char UERR           : 1;  
    unsigned char UBKD           : 1;  
    unsigned char URB9           : 1;  
    unsigned char UXMIP          : 1;  
  } USTAT_bit;
} @ 0xFFFE46;
  
 

__no_init volatile union
{
  unsigned char UFRS;
  struct
  {
    unsigned char UCHAR          : 2;  
    unsigned char USTP           : 1;  
    unsigned char UXB9           : 1;  
    unsigned char UPSEL          : 2;  
    unsigned char UPEN           : 1;  
  } UFRS_bit;
} @ 0xFFFE48;
  
 

__no_init volatile union
{
  unsigned char UMDSL1;
  struct
  {
    unsigned char UMOD           : 1;  
    unsigned char UATN           : 1;  
    unsigned char UBRK           : 1;  
    unsigned char UCKS           : 1;  
    unsigned char UETD           : 1;  
    unsigned char UERD           : 1;  
  } UMDSL1_bit;
} @ 0xFFFE4A;
  
 

__no_init volatile union
{
  unsigned char UBAUD;
  struct
  {
    unsigned char UDIV           : 8;  
  } UBAUD_bit;
} @ 0xFFFE4C;
  
 

__no_init volatile union
{
  unsigned char UPSR;
  struct
  {
    unsigned char UDIV           : 3;  
    unsigned char UPSC           : 5;  
  } UPSR_bit;
} @ 0xFFFE4E;
  
 

/*-------------------------------------------------------------------------
 *   Multi-function Timer
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short TCNT1 @ 0xFFFF60;  
  
 __no_init volatile unsigned short TCRA @ 0xFFFF62;  
  
 __no_init volatile unsigned short TCRB @ 0xFFFF64;  
  
 __no_init volatile unsigned short TCNT2 @ 0xFFFF66;  
  
 

__no_init volatile union
{
  unsigned char TPRSC;
  struct
  {
    unsigned char CLKPS          : 5;  
  } TPRSC_bit;
} @ 0xFFFF68;
  
 

__no_init volatile union
{
  unsigned char TCKC;
  struct
  {
    unsigned char C1CSEL         : 3;  
    unsigned char C2CSEL         : 3;  
  } TCKC_bit;
} @ 0xFFFF6A;
  
 

__no_init volatile union
{
  unsigned char TCTRL;
  struct
  {
    unsigned char TMDSEL         : 2;  
    unsigned char TAEDG          : 1;  
    unsigned char TBEDG          : 1;  
    unsigned char TAEN           : 1;  
    unsigned char TBEN           : 1;  
    unsigned char TAOUT          : 1;  
    unsigned char TEN            : 1;  
  } TCTRL_bit;
} @ 0xFFFF6C;
  
 

__no_init volatile union
{
  unsigned char TICTL;
  struct
  {
    unsigned char TAPND          : 1;  
    unsigned char TBPND          : 1;  
    unsigned char TCPND          : 1;  
    unsigned char TDPND          : 1;  
    unsigned char TAIEN          : 1;  
    unsigned char TBIEN          : 1;  
    unsigned char TCIEN          : 1;  
    unsigned char TDIEN          : 1;  
  } TICTL_bit;
} @ 0xFFFF6E;
  
 

__no_init volatile union
{
  unsigned char TICLR;
  struct
  {
    unsigned char TACLR          : 1;  
    unsigned char TBCLR          : 1;  
    unsigned char TCCLR          : 1;  
    unsigned char TDCLR          : 1;  
  } TICLR_bit;
} @ 0xFFFF70;
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Bus Interface Unit
 *-------------------------------------------------------------------------*/
BCFG                      DEFINE 0xFF1100
IOCFG                     DEFINE 0xFF1102
SZCFG0                    DEFINE 0xFF1104
SZCFG1                    DEFINE 0xFF1106
SZCFG2                    DEFINE 0xFF1108

/*-------------------------------------------------------------------------
 *   System Configuration
 *-------------------------------------------------------------------------*/
MCFG                      DEFINE 0xFF1110
DBGCFG                    DEFINE 0xFF1112
MSTAT                     DEFINE 0xFF1114
TMODE                     DEFINE 0xFF1120

/*-------------------------------------------------------------------------
 *   General Purpose I/O
 *-------------------------------------------------------------------------*/
PBALT                     DEFINE 0xFFFEC0
PBDIR                     DEFINE 0xFFFEC2
PBDIN                     DEFINE 0xFFFEC4
PBDOUT                    DEFINE 0xFFFEC6
PBWKPU                    DEFINE 0xFFFEC8
PBALTS                    DEFINE 0xFFFECC
PCALT                     DEFINE 0xFFFEE0
PCDIR                     DEFINE 0xFFFEE2
PCDIN                     DEFINE 0xFFFEE4
PCDOUT                    DEFINE 0xFFFEE6
PCWKPU                    DEFINE 0xFFFEE8
PCALTS                    DEFINE 0xFFFEEC

/*-------------------------------------------------------------------------
 *   Alternate Function I/O
 *-------------------------------------------------------------------------*/
PFALT                     DEFINE 0xFFFF20
PFDIR                     DEFINE 0xFFFF22
PFDIN                     DEFINE 0xFFFF24
PFDOUT                    DEFINE 0xFFFF26
PFWKPU                    DEFINE 0xFFFF28
PFALTS                    DEFINE 0xFFFF2C
PGALT                     DEFINE 0xFFFEA0
PGDIR                     DEFINE 0xFFFEA2
PGDIN                     DEFINE 0xFFFEA4
PGDOUT                    DEFINE 0xFFFEA6
PGWKPU                    DEFINE 0xFFFEA8
PGALTS                    DEFINE 0xFFFEAC

/*-------------------------------------------------------------------------
 *   Interrupt
 *-------------------------------------------------------------------------*/
IVCT                      DEFINE 0xFFFE00
NMISTAT                   DEFINE 0xFFFE02
EXNMI                     DEFINE 0xFFFE04
NMIMNTR                   DEFINE 0xFFFE06
ISTAT0                    DEFINE 0xFFFE0A
ISTAT1                    DEFINE 0xFFFE0C
IENAM0                    DEFINE 0xFFFE0E
IENAM1                    DEFINE 0xFFFE10
IDBG                      DEFINE 0xFFFE1A
ITEST0                    DEFINE 0xFFFE1C
ITEST1                    DEFINE 0xFFFE1E

/*-------------------------------------------------------------------------
 *   USART
 *-------------------------------------------------------------------------*/
UTBUF                     DEFINE 0xFFFE40
URBUF                     DEFINE 0xFFFE42
UICTRL                    DEFINE 0xFFFE44
USTAT                     DEFINE 0xFFFE46
UFRS                      DEFINE 0xFFFE48
UMDSL1                    DEFINE 0xFFFE4A
UBAUD                     DEFINE 0xFFFE4C
UPSR                      DEFINE 0xFFFE4E

/*-------------------------------------------------------------------------
 *   Multi-function Timer
 *-------------------------------------------------------------------------*/
TCNT1                     DEFINE 0xFFFF60
TCRA                      DEFINE 0xFFFF62
TCRB                      DEFINE 0xFFFF64
TCNT2                     DEFINE 0xFFFF66
TPRSC                     DEFINE 0xFFFF68
TCKC                      DEFINE 0xFFFF6A
TCTRL                     DEFINE 0xFFFF6C
TICTL                     DEFINE 0xFFFF6E
TICLR                     DEFINE 0xFFFF70


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/
#define USART_TX     0x2C  /* Vector 28                                         */
#define USART_RX     0x2D  /* Vector 29                                         */
#define TIMER2       0x2E  /* Vector 30                                         */
#define TIMER1       0x2F  /* Vector 31                                         */



#endif


