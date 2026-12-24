
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 *  derivative LMX5100. Information is based on the LMX5100 Architecture
 *  Specification Rev2.2.
 *  
 *  This header file can be used by both the CR16C assembler, ACR16C,
 *  and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001 - 2004 IAR Systems. All rights reserved.
 *
 * $Revision: 1.6 
 **************************************************/

#ifndef __IOLMX5100_H
#define __IOLMX5100_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOMLX5100.H file for use with ICCCR16C/ACR16C only
#endif

 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Bluetooth LLC
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char PLN @ 0x0EF180;  
  
 

__no_init volatile union
{
  unsigned char WHITE_CH;
  struct
  {
    unsigned char WHITE          : 1;  
    unsigned char SEL            : 2;  
  } WHITE_CH_bit;
} @ 0x0EF181;
  
 __no_init volatile unsigned char SINGLE_FREQ_SEL @ 0x0EF182;  
  
 __no_init volatile unsigned char LN_BT_CLOCK_0 @ 0x0EF198;  
  
 __no_init volatile unsigned char LN_BT_CLOCK_1 @ 0x0EF199;  
  
 __no_init volatile unsigned char LN_BT_CLOCK_2 @ 0x0EF19a;  
  
 __no_init volatile unsigned char LN_BT_CLOCK_3 @ 0x0EF19B;  
  
 __no_init volatile unsigned char RX_CN @ 0x0EF19C;  
  
 __no_init volatile unsigned char TX_CN @ 0x0EF19D;  
  
 __no_init volatile unsigned short AC_ACCEPTLVL @ 0x0EF19E;  
  
 __no_init volatile unsigned char LAP_ACCEPTLVL @ 0x0EF1A0;  
  
 __no_init volatile unsigned char RFSYNCH_DELAY @ 0x0EF1A1;  
  
 __no_init volatile unsigned short SPI_READ @ 0x0EF1A2;  
  
 

__no_init volatile union
{
  unsigned char SPI_MODE_CONFIG;
  struct
  {
    unsigned char DATA           : 3;  
    unsigned char LEN            : 1;  
    unsigned char CLK            : 2;  
  } SPI_MODE_CONFIG_bit;
} @ 0x0EF1A4;
  
 __no_init volatile unsigned char M_COUNTER_0 @ 0x0EF1A6;  
  
 __no_init volatile unsigned char M_COUNTER_1 @ 0x0EF1A7;  
  
 __no_init volatile unsigned char M_COUNTER_2 @ 0x0EF1A8;  
  
 __no_init volatile unsigned char N_COUNTER_0 @ 0x0EF1AA;  
  
 __no_init volatile unsigned char N_COUNTER_1 @ 0x0EF1AB;  
  
 __no_init volatile unsigned char BT_CLOCK_WR_0 @ 0x0EF1AC;  
  
 __no_init volatile unsigned char BT_CLOCK_WR_1 @ 0x0EF1AD;  
  
 __no_init volatile unsigned char BT_CLOCK_WR_2 @ 0x0EF1AE;  
  
 __no_init volatile unsigned char BT_CLOCK_WR_3 @ 0x0EF1AF;  
  
 __no_init volatile unsigned short WTPC_1SLOT @ 0x0EF1B0;  
  
 __no_init volatile unsigned short WTPC_3SLOT @ 0x0EF1B2;  
  
 __no_init volatile unsigned short WTPC_5SLOT @ 0x0EF1B4;  
  
 __no_init volatile unsigned char SEQ_RESET @ 0x0EF1B6;  
  
 __no_init volatile unsigned char SEQ_CONTINUE @ 0x0EF1B7;  
  
 

__no_init volatile union
{
  unsigned char RX_STATUS;
  struct
  {
    unsigned char DONE           : 1;  
    unsigned char LENGTH         : 1;  
    unsigned char CORRECT        : 1;  
    unsigned char CRC            : 1;  
    unsigned char AM_ADDR        : 1;  
    unsigned char HEADER         : 1;  
    unsigned char HEC            : 1;  
  } RX_STATUS_bit;
} @ 0x0EF1B8;
  
 __no_init volatile unsigned char CHIP_ID @ 0x0EF1BA;  
  
 __no_init volatile unsigned char INT_VECTOR @ 0x0EF1BC;  
  
 

__no_init volatile union
{
  unsigned char SYSTEM_CLK;
  struct
  {
    unsigned char BUS_EN         : 1;  
    unsigned char INT_SEQ_EN     : 1;  
  } SYSTEM_CLK_bit;
} @ 0x0EF1BE;
  
 __no_init volatile unsigned short LINKTIMER_WR_RD @ 0x0EF1C0;  
  
 __no_init volatile unsigned char LINKTIMER_SELECT @ 0x0EF1C2;  
  
 __no_init volatile unsigned char LINKTIMER_STATUS_EXP_FLAG @ 0x0EF1C4;  
  
 __no_init volatile unsigned char LINKTIMER_STATUS_RD_WR_FLAG @ 0x0EF1C5;  
  
 __no_init volatile unsigned char LINKTIMER_ADJUST_PLUS @ 0x0EF1C6;  
  
 __no_init volatile unsigned char LINKTIMER_ADJUST_MINUS @ 0x0EF1C7;  
  
 __no_init volatile unsigned char SLOTTIMER_WR_RD @ 0x0EF1C8;  
  
 

/*-------------------------------------------------------------------------
 *   USB
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char MCNTRL;
  struct
  {
    unsigned char USBEN          : 1;  
    unsigned char DBG            : 1;  
    unsigned char HALT           : 1;  
    unsigned char NAT            : 1;  
    unsigned char HOS            : 1;  
  } MCNTRL_bit;
} @ 0xFFFD80;
  
 

__no_init volatile union
{
  unsigned char XCVRDIAG;
  struct
  {
    unsigned char TXEN           : 1;  
    unsigned char TXPLUS         : 1;  
    unsigned char TXMINUS        : 1;  
    unsigned char TEST           : 1;  
    unsigned char                : 1;  
    unsigned char RCV            : 1;  
    unsigned char VMIN           : 1;  
    unsigned char PIN            : 1;  
  } XCVRDIAG_bit;
} @ 0xFFFD82;
  
 

__no_init volatile union
{
  unsigned char TCR;
  struct
  {
    unsigned char CADJ           : 5;  
    unsigned char VADJ           : 3;  
  } TCR_bit;
} @ 0xFFFD84;
  
 

__no_init volatile union
{
  unsigned char UTR;
  struct
  {
    unsigned char                : 5;  
    unsigned char SF             : 1;  
    unsigned char NCRC           : 1;  
    unsigned char DIAG           : 1;  
  } UTR_bit;
} @ 0xFFFD86;
  
 

__no_init volatile union
{
  unsigned char FAR;
  struct
  {
    unsigned char AD             : 7;  
    unsigned char AD_EN          : 1;  
  } FAR_bit;
} @ 0xFFFD88;
  
 

__no_init volatile union
{
  unsigned char NFSR;
  struct
  {
    unsigned char NSF            : 2;  
  } NFSR_bit;
} @ 0xFFFD8A;
  
 

__no_init volatile union
{
  unsigned char MAEV;
  struct
  {
    unsigned char WARN           : 1;  
    unsigned char ALT            : 1;  
    unsigned char TX_EV          : 1;  
    unsigned char FRAME          : 1;  
    unsigned char NAK            : 1;  
    unsigned char ULD            : 1;  
    unsigned char RX_EV          : 1;  
    unsigned char INTR           : 1;  
  } MAEV_bit;
} @ 0xFFFD8C;
  
 

__no_init volatile union
{
  unsigned char MAMSK;
  struct
  {
    unsigned char WARN           : 1;  
    unsigned char ALT            : 1;  
    unsigned char TX_EV          : 1;  
    unsigned char FRAME          : 1;  
    unsigned char NAK            : 1;  
    unsigned char ULD            : 1;  
    unsigned char RX_EV          : 1;  
    unsigned char INTR           : 1;  
  } MAMSK_bit;
} @ 0xFFFD8E;
  
 

__no_init volatile union
{
  unsigned char ALTEV;
  struct
  {
    unsigned char                : 1;  
    unsigned char CLKSTB         : 1;  
    unsigned char DMA            : 1;  
    unsigned char EOP            : 1;  
    unsigned char SD3            : 1;  
    unsigned char SD5            : 1;  
    unsigned char RESET          : 1;  
    unsigned char RESUME         : 1;  
  } ALTEV_bit;
} @ 0xFFFD90;
  
 

__no_init volatile union
{
  unsigned char ALTMSK;
  struct
  {
    unsigned char                : 1;  
    unsigned char CLKSTB         : 1;  
    unsigned char DMA            : 1;  
    unsigned char EOP            : 1;  
    unsigned char SD3            : 1;  
    unsigned char SD5            : 1;  
    unsigned char RESET          : 1;  
    unsigned char RESUME         : 1;  
  } ALTMSK_bit;
} @ 0xFFFD92;
  
 

__no_init volatile union
{
  unsigned char TXEV;
  struct
  {
    unsigned char TXFIFO         : 4;  
    unsigned char TXUDRRUN       : 4;  
  } TXEV_bit;
} @ 0xFFFD94;
  
 

__no_init volatile union
{
  unsigned char TXMSK;
  struct
  {
    unsigned char TXFIFO         : 4;  
    unsigned char TXUDRRUN       : 4;  
  } TXMSK_bit;
} @ 0xFFFD96;
  
 

__no_init volatile union
{
  unsigned char RXEV;
  struct
  {
    unsigned char RXFIFO         : 4;  
    unsigned char RXUDRRUN       : 4;  
  } RXEV_bit;
} @ 0xFFFD98;
  
 

__no_init volatile union
{
  unsigned char RXMSK;
  struct
  {
    unsigned char RXFIFO         : 4;  
    unsigned char RXUDRRUN       : 4;  
  } RXMSK_bit;
} @ 0xFFFD9A;
  
 

__no_init volatile union
{
  unsigned char NAKEV;
  struct
  {
    unsigned char IN             : 4;  
    unsigned char OUT            : 4;  
  } NAKEV_bit;
} @ 0xFFFD9C;
  
 

__no_init volatile union
{
  unsigned char NAKMSK;
  struct
  {
    unsigned char IN             : 4;  
    unsigned char OUT            : 4;  
  } NAKMSK_bit;
} @ 0xFFFD9E;
  
 

__no_init volatile union
{
  unsigned char FVEV;
  struct
  {
    unsigned char                : 1;  
    unsigned char TXWARN         : 3;  
    unsigned char                : 1;  
    unsigned char RXWARN         : 3;  
  } FVEV_bit;
} @ 0xFFFDA0;
  
 

__no_init volatile union
{
  unsigned char FVMSK;
  struct
  {
    unsigned char                : 1;  
    unsigned char TXWARN         : 3;  
    unsigned char                : 1;  
    unsigned char RXWARN         : 3;  
  } FVMSK_bit;
} @ 0xFFFDA2;
  
 

__no_init volatile union
{
  unsigned char FNH;
  struct
  {
    unsigned char FN             : 3;  
    unsigned char                : 1;  
    unsigned char RFC            : 1;  
    unsigned char UL             : 1;  
    unsigned char MF             : 1;  
  } FNH_bit;
} @ 0xFFFDA4;
  
 __no_init volatile unsigned char FNL @ 0xFFFDA6;  
  
 

__no_init volatile union
{
  unsigned char DMACNTRL;
  struct
  {
    unsigned char DSRC           : 3;  
    unsigned char DMOD           : 1;  
    unsigned char ADMA           : 1;  
    unsigned char DTGL           : 1;  
    unsigned char IGNRXTGL       : 1;  
    unsigned char DEN            : 1;  
  } DMACNTRL_bit;
} @ 0xFFFDA8;
  
 

__no_init volatile union
{
  unsigned char DMAEV;
  struct
  {
    unsigned char DSHLT          : 1;  
    unsigned char DERR           : 1;  
    unsigned char DCNT           : 1;  
    unsigned char DSIZ           : 1;  
    unsigned char ARDY           : 1;  
    unsigned char NTGL           : 1;  
  } DMAEV_bit;
} @ 0xFFFDAA;
  
 

__no_init volatile union
{
  unsigned char DMAMSK;
  struct
  {
    unsigned char DSHLT          : 1;  
    unsigned char DERR           : 1;  
    unsigned char DCNT           : 1;  
    unsigned char DSIZ           : 1;  
  } DMAMSK_bit;
} @ 0xFFFDAC;
  
 __no_init volatile unsigned char MIR @ 0xFFFDAE;  
  
 __no_init volatile unsigned char DMACNT @ 0xFFFDB0;  
  
 

__no_init volatile union
{
  unsigned char DMAERR;
  struct
  {
    unsigned char DMAERRCNT      : 7;  
    unsigned char AEH            : 1;  
  } DMAERR_bit;
} @ 0xFFFDB2;
  
 

__no_init volatile union
{
  unsigned char EXCP0;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char                : 2;  
    unsigned char DEF            : 1;  
    unsigned char STALL          : 1;  
  } EXCP0_bit;
} @ 0xFFFDC0;
  
 __no_init volatile unsigned char TXD0 @ 0xFFFDC2;  
  
 

__no_init volatile union
{
  unsigned char TXS0;
  struct
  {
    unsigned char TCOUNT         : 5;  
    unsigned char TX_DONE        : 1;  
    unsigned char ACK_STAT       : 1;  
  } TXS0_bit;
} @ 0xFFFDC4;
  
 

__no_init volatile union
{
  unsigned char TXC0;
  struct
  {
    unsigned char TX_EN          : 1;  
    unsigned char                : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char IGN_IN         : 1;  
  } TXC0_bit;
} @ 0xFFFDC6;
  
 __no_init volatile unsigned char RXD0 @ 0xFFFDCA;  
  
 

__no_init volatile union
{
  unsigned char RXS0;
  struct
  {
    unsigned char RCOUNT         : 4;  
    unsigned char RX_LAST        : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char SETUP          : 1;  
  } RXS0_bit;
} @ 0xFFFDCC;
  
 

__no_init volatile union
{
  unsigned char RXC0;
  struct
  {
    unsigned char RX_EN          : 1;  
    unsigned char IGN_OUT        : 1;  
    unsigned char IGN_SETUP      : 1;  
    unsigned char FLUSH          : 1;  
  } RXC0_bit;
} @ 0xFFFDCE;
  
 

__no_init volatile union
{
  unsigned char EPC1;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC1_bit;
} @ 0xFFFDD0;
  
 __no_init volatile unsigned char TXD1 @ 0xFFFDD2;  
  
 

__no_init volatile union
{
  unsigned char TXS1;
  struct
  {
    unsigned char TCOUNT         : 5;  
    unsigned char TX_DONE        : 1;  
    unsigned char ACK_STAT       : 1;  
    unsigned char TX_URUN        : 1;  
  } TXS1_bit;
} @ 0xFFFDD4;
  
 

__no_init volatile union
{
  unsigned char TXC1;
  struct
  {
    unsigned char TX_EN          : 1;  
    unsigned char LAST           : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char RFF            : 1;  
    unsigned char TFWL           : 2;  
    unsigned char IGN_ISOMSK     : 1;  
  } TXC1_bit;
} @ 0xFFFDD6;
  
 

__no_init volatile union
{
  unsigned char EPC2;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC2_bit;
} @ 0xFFFDD8;
  
 __no_init volatile unsigned char RXD1 @ 0xFFFDDA;  
  
 

__no_init volatile union
{
  unsigned char RXS1;
  struct
  {
    unsigned char RCOUNT         : 4;  
    unsigned char RX_LAST        : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char SETUP          : 1;  
    unsigned char RX_ERR         : 1;  
  } RXS1_bit;
} @ 0xFFFDDC;
  
 

__no_init volatile union
{
  unsigned char RXC1;
  struct
  {
    unsigned char RX_EN          : 1;  
    unsigned char                : 1;  
    unsigned char IGN_SETUP      : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char                : 1;  
    unsigned char RFWL           : 2;  
  } RXC1_bit;
} @ 0xFFFDDE;
  
 

__no_init volatile union
{
  unsigned char EPC3;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC3_bit;
} @ 0xFFFDE0;
  
 __no_init volatile unsigned char TXD2 @ 0xFFFDE2;  
  
 

__no_init volatile union
{
  unsigned char TXS2;
  struct
  {
    unsigned char TCOUNT         : 5;  
    unsigned char TX_DONE        : 1;  
    unsigned char ACK_STAT       : 1;  
    unsigned char TX_URUN        : 1;  
  } TXS2_bit;
} @ 0xFFFDE4;
  
 

__no_init volatile union
{
  unsigned char TXC2;
  struct
  {
    unsigned char TX_EN          : 1;  
    unsigned char LAST           : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char RFF            : 1;  
    unsigned char TFWL           : 2;  
    unsigned char IGN_ISOMSK     : 1;  
  } TXC2_bit;
} @ 0xFFFDE6;
  
 

__no_init volatile union
{
  unsigned char EPC4;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC4_bit;
} @ 0xFFFDE8;
  
 __no_init volatile unsigned char RXD2 @ 0xFFFDEA;  
  
 

__no_init volatile union
{
  unsigned char RXS2;
  struct
  {
    unsigned char RCOUNT         : 4;  
    unsigned char RX_LAST        : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char SETUP          : 1;  
    unsigned char RX_ERR         : 1;  
  } RXS2_bit;
} @ 0xFFFDEC;
  
 

__no_init volatile union
{
  unsigned char RXC2;
  struct
  {
    unsigned char RX_EN          : 1;  
    unsigned char                : 1;  
    unsigned char IGN_SETUP      : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char                : 1;  
    unsigned char RFWL           : 2;  
  } RXC2_bit;
} @ 0xFFFDEE;
  
 

__no_init volatile union
{
  unsigned char EPC5;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC5_bit;
} @ 0xFFFDF0;
  
 __no_init volatile unsigned char TXD3 @ 0xFFFDF2;  
  
 

__no_init volatile union
{
  unsigned char TXS3;
  struct
  {
    unsigned char TCOUNT         : 5;  
    unsigned char TX_DONE        : 1;  
    unsigned char ACK_STAT       : 1;  
    unsigned char TX_URUN        : 1;  
  } TXS3_bit;
} @ 0xFFFDF4;
  
 

__no_init volatile union
{
  unsigned char TXC3;
  struct
  {
    unsigned char TX_EN          : 1;  
    unsigned char LAST           : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char RFF            : 1;  
    unsigned char TFWL           : 2;  
    unsigned char IGN_ISOMSK     : 1;  
  } TXC3_bit;
} @ 0xFFFDF6;
  
 

__no_init volatile union
{
  unsigned char EPC6;
  struct
  {
    unsigned char EP             : 4;  
    unsigned char EP_EN          : 1;  
    unsigned char ISO            : 1;  
    unsigned char                : 1;  
    unsigned char STALL          : 1;  
  } EPC6_bit;
} @ 0xFFFDF8;
  
 __no_init volatile unsigned char RXD3 @ 0xFFFDFA;  
  
 

__no_init volatile union
{
  unsigned char RXS3;
  struct
  {
    unsigned char RCOUNT         : 4;  
    unsigned char RX_LAST        : 1;  
    unsigned char TOGGLE         : 1;  
    unsigned char SETUP          : 1;  
    unsigned char RX_ERR         : 1;  
  } RXS3_bit;
} @ 0xFFFDFC;
  
 

__no_init volatile union
{
  unsigned char RXC3;
  struct
  {
    unsigned char RX_EN          : 1;  
    unsigned char                : 1;  
    unsigned char IGN_SETUP      : 1;  
    unsigned char FLUSH          : 1;  
    unsigned char                : 1;  
    unsigned char RFWL           : 2;  
  } RXC3_bit;
} @ 0xFFFDFE;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 0
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB0_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB0_CNTSTAT_bit;
} @ 0x0EF000;
  
 __no_init volatile unsigned short CMB0_TSTP @ 0x0EF002;  
  
 

__no_init volatile union
{
  unsigned short CMB0_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB0_DATA3_bit;
} @ 0x0EF004;
  
 

__no_init volatile union
{
  unsigned short CMB0_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB0_DATA2_bit;
} @ 0x0EF006;
  
 

__no_init volatile union
{
  unsigned short CMB0_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB0_DATA1_bit;
} @ 0x0EF008;
  
 

__no_init volatile union
{
  unsigned short CMB0_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB0_DATA0_bit;
} @ 0x0EF00A;
  
 

__no_init volatile union
{
  unsigned long CMB0_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB0_ID_bit;
} @ 0x0EF00C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 1
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB1_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB1_CNTSTAT_bit;
} @ 0x0EF010;
  
 __no_init volatile unsigned short CMB1_TSTP @ 0x0EF012;  
  
 

__no_init volatile union
{
  unsigned short CMB1_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB1_DATA3_bit;
} @ 0x0EF014;
  
 

__no_init volatile union
{
  unsigned short CMB1_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB1_DATA2_bit;
} @ 0x0EF016;
  
 

__no_init volatile union
{
  unsigned short CMB1_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB1_DATA1_bit;
} @ 0x0EF018;
  
 

__no_init volatile union
{
  unsigned short CMB1_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB1_DATA0_bit;
} @ 0x0EF01A;
  
 

__no_init volatile union
{
  unsigned long CMB1_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB1_ID_bit;
} @ 0x0EF01C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 2
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB2_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB2_CNTSTAT_bit;
} @ 0x0EF020;
  
 __no_init volatile unsigned short CMB2_TSTP @ 0x0EF022;  
  
 

__no_init volatile union
{
  unsigned short CMB2_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB2_DATA3_bit;
} @ 0x0EF024;
  
 

__no_init volatile union
{
  unsigned short CMB2_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB2_DATA2_bit;
} @ 0x0EF026;
  
 

__no_init volatile union
{
  unsigned short CMB2_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB2_DATA1_bit;
} @ 0x0EF028;
  
 

__no_init volatile union
{
  unsigned short CMB2_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB2_DATA0_bit;
} @ 0x0EF02A;
  
 

__no_init volatile union
{
  unsigned long CMB2_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB2_ID_bit;
} @ 0x0EF02C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 3
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB3_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB3_CNTSTAT_bit;
} @ 0x0EF030;
  
 __no_init volatile unsigned short CMB3_TSTP @ 0x0EF032;  
  
 

__no_init volatile union
{
  unsigned short CMB3_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB3_DATA3_bit;
} @ 0x0EF034;
  
 

__no_init volatile union
{
  unsigned short CMB3_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB3_DATA2_bit;
} @ 0x0EF036;
  
 

__no_init volatile union
{
  unsigned short CMB3_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB3_DATA1_bit;
} @ 0x0EF038;
  
 

__no_init volatile union
{
  unsigned short CMB3_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB3_DATA0_bit;
} @ 0x0EF03A;
  
 

__no_init volatile union
{
  unsigned long CMB3_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB3_ID_bit;
} @ 0x0EF03C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 4
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB4_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB4_CNTSTAT_bit;
} @ 0x0EF040;
  
 __no_init volatile unsigned short CMB4_TSTP @ 0x0EF042;  
  
 

__no_init volatile union
{
  unsigned short CMB4_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB4_DATA3_bit;
} @ 0x0EF044;
  
 

__no_init volatile union
{
  unsigned short CMB4_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB4_DATA2_bit;
} @ 0x0EF046;
  
 

__no_init volatile union
{
  unsigned short CMB4_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB4_DATA1_bit;
} @ 0x0EF048;
  
 

__no_init volatile union
{
  unsigned short CMB4_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB4_DATA0_bit;
} @ 0x0EF04A;
  
 

__no_init volatile union
{
  unsigned long CMB4_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB4_ID_bit;
} @ 0x0EF04C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 5
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB5_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB5_CNTSTAT_bit;
} @ 0x0EF050;
  
 __no_init volatile unsigned short CMB5_TSTP @ 0x0EF052;  
  
 

__no_init volatile union
{
  unsigned short CMB5_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB5_DATA3_bit;
} @ 0x0EF054;
  
 

__no_init volatile union
{
  unsigned short CMB5_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB5_DATA2_bit;
} @ 0x0EF056;
  
 

__no_init volatile union
{
  unsigned short CMB5_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB5_DATA1_bit;
} @ 0x0EF058;
  
 

__no_init volatile union
{
  unsigned short CMB5_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB5_DATA0_bit;
} @ 0x0EF05A;
  
 

__no_init volatile union
{
  unsigned long CMB5_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB5_ID_bit;
} @ 0x0EF05C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 6
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB6_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB6_CNTSTAT_bit;
} @ 0x0EF060;
  
 __no_init volatile unsigned short CMB6_TSTP @ 0x0EF062;  
  
 

__no_init volatile union
{
  unsigned short CMB6_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB6_DATA3_bit;
} @ 0x0EF064;
  
 

__no_init volatile union
{
  unsigned short CMB6_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB6_DATA2_bit;
} @ 0x0EF066;
  
 

__no_init volatile union
{
  unsigned short CMB6_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB6_DATA1_bit;
} @ 0x0EF068;
  
 

__no_init volatile union
{
  unsigned short CMB6_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB6_DATA0_bit;
} @ 0x0EF06A;
  
 

__no_init volatile union
{
  unsigned long CMB6_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB6_ID_bit;
} @ 0x0EF06C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 7
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB7_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB7_CNTSTAT_bit;
} @ 0x0EF070;
  
 __no_init volatile unsigned short CMB7_TSTP @ 0x0EF072;  
  
 

__no_init volatile union
{
  unsigned short CMB7_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB7_DATA3_bit;
} @ 0x0EF074;
  
 

__no_init volatile union
{
  unsigned short CMB7_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB7_DATA2_bit;
} @ 0x0EF076;
  
 

__no_init volatile union
{
  unsigned short CMB7_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB7_DATA1_bit;
} @ 0x0EF078;
  
 

__no_init volatile union
{
  unsigned short CMB7_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB7_DATA0_bit;
} @ 0x0EF07A;
  
 

__no_init volatile union
{
  unsigned long CMB7_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB7_ID_bit;
} @ 0x0EF07C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 8
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB8_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB8_CNTSTAT_bit;
} @ 0x0EF080;
  
 __no_init volatile unsigned short CMB8_TSTP @ 0x0EF082;  
  
 

__no_init volatile union
{
  unsigned short CMB8_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB8_DATA3_bit;
} @ 0x0EF084;
  
 

__no_init volatile union
{
  unsigned short CMB8_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB8_DATA2_bit;
} @ 0x0EF086;
  
 

__no_init volatile union
{
  unsigned short CMB8_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB8_DATA1_bit;
} @ 0x0EF088;
  
 

__no_init volatile union
{
  unsigned short CMB8_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB8_DATA0_bit;
} @ 0x0EF08A;
  
 

__no_init volatile union
{
  unsigned long CMB8_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB8_ID_bit;
} @ 0x0EF08C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 9
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB9_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB9_CNTSTAT_bit;
} @ 0x0EF090;
  
 __no_init volatile unsigned short CMB9_TSTP @ 0x0EF092;  
  
 

__no_init volatile union
{
  unsigned short CMB9_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB9_DATA3_bit;
} @ 0x0EF094;
  
 

__no_init volatile union
{
  unsigned short CMB9_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB9_DATA2_bit;
} @ 0x0EF096;
  
 

__no_init volatile union
{
  unsigned short CMB9_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB9_DATA1_bit;
} @ 0x0EF098;
  
 

__no_init volatile union
{
  unsigned short CMB9_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB9_DATA0_bit;
} @ 0x0EF09A;
  
 

__no_init volatile union
{
  unsigned long CMB9_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB9_ID_bit;
} @ 0x0EF09C;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 10
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB10_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB10_CNTSTAT_bit;
} @ 0x0EF0A0;
  
 __no_init volatile unsigned short CMB10_TSTP @ 0x0EF0A2;  
  
 

__no_init volatile union
{
  unsigned short CMB10_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB10_DATA3_bit;
} @ 0x0EF0A4;
  
 

__no_init volatile union
{
  unsigned short CMB10_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB10_DATA2_bit;
} @ 0x0EF0A6;
  
 

__no_init volatile union
{
  unsigned short CMB10_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB10_DATA1_bit;
} @ 0x0EF0A8;
  
 

__no_init volatile union
{
  unsigned short CMB10_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB10_DATA0_bit;
} @ 0x0EF0AA;
  
 

__no_init volatile union
{
  unsigned long CMB10_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB10_ID_bit;
} @ 0x0EF0AC;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 11
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB11_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB11_CNTSTAT_bit;
} @ 0x0EF0B0;
  
 __no_init volatile unsigned short CMB11_TSTP @ 0x0EF0B2;  
  
 

__no_init volatile union
{
  unsigned short CMB11_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB11_DATA3_bit;
} @ 0x0EF0B4;
  
 

__no_init volatile union
{
  unsigned short CMB11_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB11_DATA2_bit;
} @ 0x0EF0B6;
  
 

__no_init volatile union
{
  unsigned short CMB11_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB11_DATA1_bit;
} @ 0x0EF0B8;
  
 

__no_init volatile union
{
  unsigned short CMB11_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB11_DATA0_bit;
} @ 0x0EF0BA;
  
 

__no_init volatile union
{
  unsigned long CMB11_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB11_ID_bit;
} @ 0x0EF0BC;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 12
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB12_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB12_CNTSTAT_bit;
} @ 0x0EF0C0;
  
 __no_init volatile unsigned short CMB12_TSTP @ 0x0EF0C2;  
  
 

__no_init volatile union
{
  unsigned short CMB12_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB12_DATA3_bit;
} @ 0x0EF0C4;
  
 

__no_init volatile union
{
  unsigned short CMB12_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB12_DATA2_bit;
} @ 0x0EF0C6;
  
 

__no_init volatile union
{
  unsigned short CMB12_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB12_DATA1_bit;
} @ 0x0EF0C8;
  
 

__no_init volatile union
{
  unsigned short CMB12_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB12_DATA0_bit;
} @ 0x0EF0CA;
  
 

__no_init volatile union
{
  unsigned long CMB12_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB12_ID_bit;
} @ 0x0EF0CC;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 13
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB13_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB13_CNTSTAT_bit;
} @ 0x0EF0D0;
  
 __no_init volatile unsigned short CMB13_TSTP @ 0x0EF0D2;  
  
 

__no_init volatile union
{
  unsigned short CMB13_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB13_DATA3_bit;
} @ 0x0EF0D4;
  
 

__no_init volatile union
{
  unsigned short CMB13_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB13_DATA2_bit;
} @ 0x0EF0D6;
  
 

__no_init volatile union
{
  unsigned short CMB13_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB13_DATA1_bit;
} @ 0x0EF0D8;
  
 

__no_init volatile union
{
  unsigned short CMB13_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB13_DATA0_bit;
} @ 0x0EF0DA;
  
 

__no_init volatile union
{
  unsigned long CMB13_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB13_ID_bit;
} @ 0x0EF0DC;
  
 

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 14
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CMB14_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } CMB14_CNTSTAT_bit;
} @ 0x0EF0E0;
  
 __no_init volatile unsigned short CMB14_TSTP @ 0x0EF0E2;  
  
 

__no_init volatile union
{
  unsigned short CMB14_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } CMB14_DATA3_bit;
} @ 0x0EF0E4;
  
 

__no_init volatile union
{
  unsigned short CMB14_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } CMB14_DATA2_bit;
} @ 0x0EF0E6;
  
 

__no_init volatile union
{
  unsigned short CMB14_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } CMB14_DATA1_bit;
} @ 0x0EF0E8;
  
 

__no_init volatile union
{
  unsigned short CMB14_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } CMB14_DATA0_bit;
} @ 0x0EF0EA;
  
 

__no_init volatile union
{
  unsigned long CMB14_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } CMB14_ID_bit;
} @ 0x0EF0EC;
  
 

/*-------------------------------------------------------------------------
 *   Hidden CAN Memory Buffer
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short HCMB_CNTSTAT;
  struct
  {
    unsigned short ST            : 4;  
    unsigned short PRI           : 4;  
    unsigned short               : 4;  
    unsigned short DLC           : 4;  
  } HCMB_CNTSTAT_bit;
} @ 0x0EF0F0;
  
 __no_init volatile unsigned short HCMB_TSTP @ 0x0EF0F2;  
  
 

__no_init volatile union
{
  unsigned short HCMB_DATA3;
  struct
  {
    unsigned short DATA8         : 8;  
    unsigned short DATA7         : 8;  
  } HCMB_DATA3_bit;
} @ 0x0EF0F4;
  
 

__no_init volatile union
{
  unsigned short HCMB_DATA2;
  struct
  {
    unsigned short DATA6         : 8;  
    unsigned short DATA5         : 8;  
  } HCMB_DATA2_bit;
} @ 0x0EF0F6;
  
 

__no_init volatile union
{
  unsigned short HCMB_DATA1;
  struct
  {
    unsigned short DATA4         : 8;  
    unsigned short DATA3         : 8;  
  } HCMB_DATA1_bit;
} @ 0x0EF0F8;
  
 

__no_init volatile union
{
  unsigned short HCMB_DATA0;
  struct
  {
    unsigned short DATA2         : 8;  
    unsigned short DATA1         : 8;  
  } HCMB_DATA0_bit;
} @ 0x0EF0FA;
  
 

__no_init volatile union
{
  unsigned long HCMB_ID;
  struct
  {
    unsigned long RTR            : 1;  
    unsigned long XI             : 18;  
    unsigned long IDE            : 1;  
    unsigned long SRR_RTR        : 1;  
    unsigned long ID             : 11;  
  } HCMB_ID_bit;
} @ 0x0EF0FC;
  
 

/*-------------------------------------------------------------------------
 *   CAN
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CGCR;
  struct
  {
    unsigned short CANEN         : 1;  
    unsigned short CTX           : 1;  
    unsigned short CRX           : 1;  
    unsigned short BUFFLOCK      : 1;  
    unsigned short TSTPEN        : 1;  
    unsigned short DDIR          : 1;  
    unsigned short LO            : 1;  
    unsigned short IGNACK        : 1;  
    unsigned short LOOPBACK      : 1;  
    unsigned short INTERNAL      : 1;  
    unsigned short DIAGEN        : 1;  
    unsigned short EIT           : 1;  
  } CGCR_bit;
} @ 0x0EF100;
  
 

__no_init volatile union
{
  unsigned short CTIM;
  struct
  {
    unsigned short TSEG2         : 3;  
    unsigned short TSEG1         : 4;  
    unsigned short SJW           : 2;  
    unsigned short PSC           : 7;  
  } CTIM_bit;
} @ 0x0EF102;
  
 

__no_init volatile union
{
  unsigned short GMSKX;
  struct
  {
    unsigned short XRTR          : 1;  
    unsigned short GM            : 15;  
  } GMSKX_bit;
} @ 0x0EF104;
  
 

__no_init volatile union
{
  unsigned short GMSKB;
  struct
  {
    unsigned short GM            : 3;  
    unsigned short IDE           : 1;  
    unsigned short RTR           : 1;  
    unsigned short GMH           : 11;  
  } GMSKB_bit;
} @ 0x0EF106;
  
 

__no_init volatile union
{
  unsigned short BMSKX;
  struct
  {
    unsigned short XRTR          : 1;  
    unsigned short BM            : 15;  
  } BMSKX_bit;
} @ 0x0EF108;
  
 

__no_init volatile union
{
  unsigned short BMSKB;
  struct
  {
    unsigned short BM            : 3;  
    unsigned short IDE           : 1;  
    unsigned short RTR           : 1;  
    unsigned short BMH           : 11;  
  } BMSKB_bit;
} @ 0x0EF10A;
  
 

__no_init volatile union
{
  unsigned short CIEN;
  struct
  {
    unsigned short IEN           : 15;  
    unsigned short EIEN          : 1;  
  } CIEN_bit;
} @ 0x0EF10C;
  
 

__no_init volatile union
{
  unsigned short CIPND;
  struct
  {
    unsigned short IPND          : 15;  
    unsigned short EIPND         : 1;  
  } CIPND_bit;
} @ 0x0EF10E;
  
 

__no_init volatile union
{
  unsigned short CICLR;
  struct
  {
    unsigned short ICLR          : 15;  
    unsigned short EICLR         : 1;  
  } CICLR_bit;
} @ 0x0EF110;
  
 

__no_init volatile union
{
  unsigned short CICEN;
  struct
  {
    unsigned short ICEN          : 15;  
    unsigned short EICEN         : 1;  
  } CICEN_bit;
} @ 0x0EF112;
  
 

__no_init volatile union
{
  unsigned short CSTPND;
  struct
  {
    unsigned short IST           : 4;  
    unsigned short IRQ           : 1;  
    unsigned short NS            : 3;  
  } CSTPND_bit;
} @ 0x0EF114;
  
 

__no_init volatile union
{
  unsigned short CANEC;
  struct
  {
    unsigned short TEC           : 8;  
    unsigned short REC           : 8;  
  } CANEC_bit;
} @ 0x0EF116;
  
 

__no_init volatile union
{
  unsigned short CEDIAG;
  struct
  {
    unsigned short EFID          : 4;  
    unsigned short EBID          : 6;  
    unsigned short TXE           : 1;  
    unsigned short STUFF         : 1;  
    unsigned short CRC           : 1;  
    unsigned short MON           : 1;  
    unsigned short DRIVE         : 1;  
  } CEDIAG_bit;
} @ 0x0EF118;
  
 __no_init volatile unsigned short CTMR @ 0x0EF11A;  
  
 

__no_init volatile union
{
  unsigned short BSPD;
  struct
  {
    unsigned short BSPST         : 4;  
    unsigned short TX            : 1;  
    unsigned short RPT           : 1;  
    unsigned short PBYACK        : 1;  
    unsigned short OVRLOAD       : 1;  
    unsigned short FCNT          : 6;  
  } BSPD_bit;
} @ 0x0EF11C;
  
 

__no_init volatile union
{
  unsigned short RTDIAG;
  struct
  {
    unsigned short RXTX          : 4;  
  } RTDIAG_bit;
} @ 0x0EF11E;
  
 

/*-------------------------------------------------------------------------
 *   DMA Controller
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned long ADCA0 @ 0xFFF800;  
  
 __no_init volatile unsigned long ADRA0 @ 0xFFF804;  
  
 __no_init volatile unsigned long ADCB0 @ 0xFFF808;  
  
 __no_init volatile unsigned long ADRB0 @ 0xFFF80C;  
  
 __no_init volatile unsigned short BLTC0 @ 0xFFF810;  
  
 __no_init volatile unsigned short BLTR0 @ 0xFFF814;  
  
 

__no_init volatile union
{
  unsigned short DMACNTL0;
  struct
  {
    unsigned short CHEN          : 1;  
    unsigned short ETC           : 1;  
    unsigned short EOVR          : 1;  
    unsigned short TCS           : 1;  
    unsigned short IND           : 1;  
    unsigned short DIR           : 1;  
    unsigned short OT            : 1;  
    unsigned short               : 1;  
    unsigned short SWRQ          : 1;  
    unsigned short ADA           : 1;  
    unsigned short INCA          : 2;  
    unsigned short ADB           : 1;  
    unsigned short INCB          : 2;  
  } DMACNTL0_bit;
} @ 0xFFF81C;
  
 

__no_init volatile union
{
  unsigned char DMASTAT0;
  struct
  {
    unsigned char TC             : 1;  
    unsigned char OVR            : 1;  
    unsigned char CHAC           : 1;  
    unsigned char VLD            : 1;  
  } DMASTAT0_bit;
} @ 0xFFF81E;
  
 __no_init volatile unsigned long ADCA1 @ 0xFFF820;  
  
 __no_init volatile unsigned long ADRA1 @ 0xFFF824;  
  
 __no_init volatile unsigned long ADCB1 @ 0xFFF828;  
  
 __no_init volatile unsigned long ADRB1 @ 0xFFF82C;  
  
 __no_init volatile unsigned short BLTC1 @ 0xFFF830;  
  
 __no_init volatile unsigned short BLTR1 @ 0xFFF834;  
  
 

__no_init volatile union
{
  unsigned short DMACNTL1;
  struct
  {
    unsigned short CHEN          : 1;  
    unsigned short ETC           : 1;  
    unsigned short EOVR          : 1;  
    unsigned short TCS           : 1;  
    unsigned short IND           : 1;  
    unsigned short DIR           : 1;  
    unsigned short OT            : 1;  
    unsigned short               : 1;  
    unsigned short SWRQ          : 1;  
    unsigned short ADA           : 1;  
    unsigned short INCA          : 2;  
    unsigned short ADB           : 1;  
    unsigned short INCB          : 2;  
  } DMACNTL1_bit;
} @ 0xFFF83C;
  
 

__no_init volatile union
{
  unsigned char DMASTAT1;
  struct
  {
    unsigned char TC             : 1;  
    unsigned char OVR            : 1;  
    unsigned char CHAC           : 1;  
    unsigned char VLD            : 1;  
  } DMASTAT1_bit;
} @ 0xFFF83E;
  
 __no_init volatile unsigned long ADCA2 @ 0xFFF840;  
  
 __no_init volatile unsigned long ADRA2 @ 0xFFF844;  
  
 __no_init volatile unsigned long ADCB2 @ 0xFFF848;  
  
 __no_init volatile unsigned long ADRB2 @ 0xFFF84C;  
  
 __no_init volatile unsigned short BLTC2 @ 0xFFF850;  
  
 __no_init volatile unsigned short BLTR2 @ 0xFFF854;  
  
 

__no_init volatile union
{
  unsigned short DMACNTL2;
  struct
  {
    unsigned short CHEN          : 1;  
    unsigned short ETC           : 1;  
    unsigned short EOVR          : 1;  
    unsigned short TCS           : 1;  
    unsigned short IND           : 1;  
    unsigned short DIR           : 1;  
    unsigned short OT            : 1;  
    unsigned short               : 1;  
    unsigned short SWRQ          : 1;  
    unsigned short ADA           : 1;  
    unsigned short INCA          : 2;  
    unsigned short ADB           : 1;  
    unsigned short INCB          : 2;  
  } DMACNTL2_bit;
} @ 0xFFF85C;
  
 

__no_init volatile union
{
  unsigned char DMASTAT2;
  struct
  {
    unsigned char TC             : 1;  
    unsigned char OVR            : 1;  
    unsigned char CHAC           : 1;  
    unsigned char VLD            : 1;  
  } DMASTAT2_bit;
} @ 0xFFF85E;
  
 __no_init volatile unsigned long ADCA3 @ 0xFFF860;  
  
 __no_init volatile unsigned long ADRA3 @ 0xFFF864;  
  
 __no_init volatile unsigned long ADCB3 @ 0xFFF868;  
  
 __no_init volatile unsigned long ADRB3 @ 0xFFF86C;  
  
 __no_init volatile unsigned short BLTC3 @ 0xFFF870;  
  
 __no_init volatile unsigned short BLTR3 @ 0xFFF874;  
  
 

__no_init volatile union
{
  unsigned short DMACNTL3;
  struct
  {
    unsigned short CHEN          : 1;  
    unsigned short ETC           : 1;  
    unsigned short EOVR          : 1;  
    unsigned short TCS           : 1;  
    unsigned short IND           : 1;  
    unsigned short DIR           : 1;  
    unsigned short OT            : 1;  
    unsigned short               : 1;  
    unsigned short SWRQ          : 1;  
    unsigned short ADA           : 1;  
    unsigned short INCA          : 2;  
    unsigned short ADB           : 1;  
    unsigned short INCB          : 2;  
  } DMACNTL3_bit;
} @ 0xFFF87C;
  
 

__no_init volatile union
{
  unsigned char DMASTAT3;
  struct
  {
    unsigned char TC             : 1;  
    unsigned char OVR            : 1;  
    unsigned char CHAC           : 1;  
    unsigned char VLD            : 1;  
  } DMASTAT3_bit;
} @ 0xFFF87E;
  
 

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
} @ 0xFFF900;
  
 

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
} @ 0xFFF902;
  
 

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
} @ 0xFFF904;
  
 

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
} @ 0xFFF906;
  
 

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
} @ 0xFFF908;
  
 

/*-------------------------------------------------------------------------
 *   System Configuration
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char MCFG;
  struct
  {
    unsigned char EXIOE          : 1;  
    unsigned char PLLCLKOE       : 1;  
    unsigned char MCLKOE         : 1;  
    unsigned char SCLKOE         : 1;  
    unsigned char USB_ENABLE     : 1;  
  } MCFG_bit;
} @ 0xFFF910;
  
 

__no_init volatile union
{
  unsigned char DBGCFG;
  struct
  {
    unsigned char ON             : 1;  
    unsigned char FREEZE         : 1;  
  } DBGCFG_bit;
} @ 0xFFF912;
  
 

__no_init volatile union
{
  unsigned char MSTAT;
  struct
  {
    unsigned char OENV           : 3;  
    unsigned char PGMBUSY        : 1;  
    unsigned char DPGMBUSY       : 1;  
  } MSTAT_bit;
} @ 0xFFF914;
  
 

__no_init volatile union
{
  unsigned char TMODE;
  struct
  {
    unsigned char TMSEL          : 2;  
    unsigned char ENMEM          : 2;  
    unsigned char TSTEN          : 1;  
  } TMODE_bit;
} @ 0xFFF916;
  
 

/*-------------------------------------------------------------------------
 *   Flash Program
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short FMIBAR @ 0xFFF940;  
  
 __no_init volatile unsigned short FMIBDR @ 0xFFF942;  
  
 __no_init volatile unsigned short FM0WER @ 0xFFF944;  
  
 __no_init volatile unsigned short FM1WER @ 0xFFF946;  
  
 __no_init volatile unsigned short FM2WER @ 0xFFF948;  
  
 __no_init volatile unsigned short FM3WER @ 0xFFF94A;  
  
 

__no_init volatile union
{
  unsigned short FMCTRL;
  struct
  {
    unsigned short LOWPWR        : 1;  
    unsigned short CWD           : 1;  
    unsigned short               : 1;  
    unsigned short DISVRF        : 1;  
    unsigned short IENPROG       : 1;  
    unsigned short PE            : 1;  
    unsigned short PER           : 1;  
    unsigned short MER           : 1;  
  } FMCTRL_bit;
} @ 0xFFF94C;
  
 

__no_init volatile union
{
  unsigned short FMSTAT;
  struct
  {
    unsigned short EERR          : 1;  
    unsigned short PERR          : 1;  
    unsigned short FMBUSY        : 1;  
    unsigned short FMFULL        : 1;  
    unsigned short DERR          : 1;  
  } FMSTAT_bit;
} @ 0xFFF94E;
  
 

__no_init volatile union
{
  unsigned char FMPSR;
  struct
  {
    unsigned char FTDIV          : 4;  
  } FMPSR_bit;
} @ 0xFFF950;
  
 __no_init volatile unsigned char FMSTART @ 0xFFF952;  
  
 __no_init volatile unsigned char FMTRAN @ 0xFFF954;  
  
 __no_init volatile unsigned char FMPROG @ 0xFFF956;  
  
 __no_init volatile unsigned char FMPERASE @ 0xFFF958;  
  
 __no_init volatile unsigned char FMMERASE0 @ 0xFFF95A;  
  
 __no_init volatile unsigned char FMMERASE1 @ 0xFFF95C;  
  
 __no_init volatile unsigned char FMEND @ 0xFFF95E;  
  
 __no_init volatile unsigned char FMMEND @ 0xFFF960;  
  
 __no_init volatile unsigned char FMRCV @ 0xFFF962;  
  
 

__no_init volatile union
{
  unsigned short FMAR0;
  struct
  {
    unsigned short USBENABLE     : 1;  
  } FMAR0_bit;
} @ 0xFFF964;
  
 __no_init volatile unsigned short FMAR1 @ 0xFFF966;  
  
 __no_init volatile unsigned short FMAR2 @ 0xFFF968;  
  
 

/*-------------------------------------------------------------------------
 *   Flash Data
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short FSMIBAR @ 0xFFF740;  
  
 __no_init volatile unsigned short FSMIBDR @ 0xFFF742;  
  
 __no_init volatile unsigned short FSM0WER @ 0xFFF744;  
  
 __no_init volatile unsigned short FSM1WER @ 0xFFF746;  
  
 __no_init volatile unsigned short FSM2WER @ 0xFFF748;  
  
 __no_init volatile unsigned short FSM3WER @ 0xFFF74A;  
  
 

__no_init volatile union
{
  unsigned short FSMCTRL;
  struct
  {
    unsigned short LOWPWR        : 1;  
    unsigned short CWD           : 1;  
    unsigned short               : 1;  
    unsigned short DISVRF        : 1;  
    unsigned short IENPROG       : 1;  
    unsigned short PE            : 1;  
    unsigned short PER           : 1;  
    unsigned short MER           : 1;  
  } FSMCTRL_bit;
} @ 0xFFF74C;
  
 

__no_init volatile union
{
  unsigned short FSMSTAT;
  struct
  {
    unsigned short EERR          : 1;  
    unsigned short PERR          : 1;  
    unsigned short FMBUSY        : 1;  
    unsigned short FMFULL        : 1;  
    unsigned short DERR          : 1;  
  } FSMSTAT_bit;
} @ 0xFFF74E;
  
 

__no_init volatile union
{
  unsigned char FSMPSR;
  struct
  {
    unsigned char FTDIV          : 4;  
  } FSMPSR_bit;
} @ 0xFFF750;
  
 __no_init volatile unsigned char FSMSTART @ 0xFFF752;  
  
 __no_init volatile unsigned char FSMTRAN @ 0xFFF754;  
  
 __no_init volatile unsigned char FSMPROG @ 0xFFF756;  
  
 __no_init volatile unsigned char FSMPERASE @ 0xFFF758;  
  
 __no_init volatile unsigned char FSMMERASE0 @ 0xFFF75A;  
  
 __no_init volatile unsigned char FSMMERASE1 @ 0xFFF75C;  
  
 __no_init volatile unsigned char FSMEND @ 0xFFF75E;  
  
 __no_init volatile unsigned char FSMMEND @ 0xFFF760;  
  
 __no_init volatile unsigned char FSMRCV @ 0xFFF762;  
  
 

__no_init volatile union
{
  unsigned short FSMAR0;
  struct
  {
    unsigned short USBENABLE     : 1;  
  } FSMAR0_bit;
} @ 0xFFF764;
  
 __no_init volatile unsigned short FSMAR1 @ 0xFFF766;  
  
 __no_init volatile unsigned short FSMAR2 @ 0xFFF768;  
  
 

/*-------------------------------------------------------------------------
 *   PCM2CVSD Converter
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short CVSDIN @ 0xFFFC20;  
  
 __no_init volatile unsigned short CVSDOUT @ 0xFFFC22;  
  
 __no_init volatile unsigned short PCMIN @ 0xFFFC24;  
  
 __no_init volatile unsigned short PCMOUT @ 0xFFFC26;  
  
 __no_init volatile unsigned char LOGIN @ 0xFFFC28;  
  
 __no_init volatile unsigned char LOGOUT @ 0xFFFC2A;  
  
 __no_init volatile unsigned short LINEARIN @ 0xFFFC2C;  
  
 __no_init volatile unsigned short LINEAROUT @ 0xFFFC2E;  
  
 

__no_init volatile union
{
  unsigned short CVCTRL;
  struct
  {
    unsigned short CVEN          : 1;  
    unsigned short CLKEN         : 1;  
    unsigned short PCMINT        : 1;  
    unsigned short CVSDINT       : 1;  
    unsigned short CVSDERRINT    : 1;  
    unsigned short DMAC          : 2;  
    unsigned short DMAP          : 2;  
    unsigned short CVSDCONV      : 2;  
    unsigned short PCMCONV       : 1;  
  } CVCTRL_bit;
} @ 0xFFFC30;
  
 

__no_init volatile union
{
  unsigned short CVSTAT;
  struct
  {
    unsigned short CVNE          : 1;  
    unsigned short CVNF          : 1;  
    unsigned short PCMINT        : 1;  
    unsigned short CVE           : 1;  
    unsigned short CVF           : 1;  
    unsigned short CVINST        : 3;  
    unsigned short CVOUTST       : 3;  
  } CVSTAT_bit;
} @ 0xFFFC32;
  
 

__no_init volatile union
{
  unsigned short CVTEST;
  struct
  {
    unsigned short TB            : 1;  
    unsigned short RT            : 1;  
    unsigned short DECEN         : 1;  
    unsigned short ENCIN         : 1;  
    unsigned short TESTVAL       : 1;  
  } CVTEST_bit;
} @ 0xFFFC34;
  
 __no_init volatile unsigned short CVRADD @ 0xFFFC36;  
  
 __no_init volatile unsigned short CVRDAT @ 0xFFFC38;  
  
 __no_init volatile unsigned short CVDECOUT @ 0xFFFC3A;  
  
 __no_init volatile unsigned short CVENCIN @ 0xFFFC3C;  
  
 __no_init volatile unsigned short CVENCPR @ 0xFFFC3E;  
  
 

/*-------------------------------------------------------------------------
 *   Triple clock
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char CRCTRL;
  struct
  {
    unsigned char SCLK           : 1;  
    unsigned char FCLK           : 1;  
    unsigned char PLLPWD         : 1;  
    unsigned char ACE            : 2;  
    unsigned char POR            : 1;  
  } CRCTRL_bit;
} @ 0xFFFC40;
  
 

__no_init volatile union
{
  unsigned char PRSFC;
  struct
  {
    unsigned char FCDIV          : 4;  
    unsigned char MODE           : 3;  
  } PRSFC_bit;
} @ 0xFFFC42;
  
 __no_init volatile unsigned char PRSSC @ 0xFFFC44;  
  
 

__no_init volatile union
{
  unsigned char PRSAC;
  struct
  {
    unsigned char ACDIV1         : 4;  
    unsigned char ACDIV2         : 4;  
  } PRSAC_bit;
} @ 0xFFFC46;
  
 

/*-------------------------------------------------------------------------
 *   Power Management
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char PMMCR;
  struct
  {
    unsigned char PSM            : 1;  
    unsigned char IDLE           : 1;  
    unsigned char HALT           : 1;  
    unsigned char WBPSM          : 1;  
    unsigned char DMC            : 1;  
    unsigned char DHC            : 1;  
    unsigned char HCCM           : 1;  
    unsigned char HCCH           : 1;  
  } PMMCR_bit;
} @ 0xFFFC60;
  
 

__no_init volatile union
{
  unsigned char PMMSR;
  struct
  {
    unsigned char OLC            : 1;  
    unsigned char OMC            : 1;  
    unsigned char OHC            : 1;  
  } PMMSR_bit;
} @ 0xFFFC62;
  
 

/*-------------------------------------------------------------------------
 *   Multi-Input Wake-Up
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short WKEDG @ 0xFFFC80;  
  
 __no_init volatile unsigned short WKENA @ 0xFFFC82;  
  
 __no_init volatile unsigned long WKICTL @ 0xFFFC84;  
  
 __no_init volatile unsigned short WKPND @ 0xFFFC88;  
  
 __no_init volatile unsigned short WKPCL @ 0xFFFC8A;  
  
 __no_init volatile unsigned short WKIENA @ 0xFFFC8C;  
  
 

/*-------------------------------------------------------------------------
 *   General Purpose I/O
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char PBALT @ 0xFFFB00;  
  
 __no_init volatile unsigned char PBDIR @ 0xFFFB02;  
  
 __no_init volatile unsigned char PBDIN @ 0xFFFB04;  
  
 __no_init volatile unsigned char PBDOUT @ 0xFFFB06;  
  
 __no_init volatile unsigned char PBWKPU @ 0xFFFB08;  
  
 __no_init volatile unsigned char PBHDRV @ 0xFFFB0A;  
  
 __no_init volatile unsigned char PBALTS @ 0xFFFB0C;  
  
 __no_init volatile unsigned char PCALT @ 0xFFFB10;  
  
 __no_init volatile unsigned char PCDIR @ 0xFFFB12;  
  
 __no_init volatile unsigned char PCDIN @ 0xFFFB14;  
  
 __no_init volatile unsigned char PCDOUT @ 0xFFFB16;  
  
 __no_init volatile unsigned char PCWKPU @ 0xFFFB18;  
  
 __no_init volatile unsigned char PCHDRV @ 0xFFFB1A;  
  
 __no_init volatile unsigned char PCALTS @ 0xFFFB1C;  
  
 

/*-------------------------------------------------------------------------
 *   Alternate Function I/O
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char PGALT @ 0xFFFCA0;  
  
 __no_init volatile unsigned char PGDIR @ 0xFFFCA2;  
  
 __no_init volatile unsigned char PGDIN @ 0xFFFCA4;  
  
 __no_init volatile unsigned char PGDOUT @ 0xFFFCA6;  
  
 __no_init volatile unsigned char PGWKPU @ 0xFFFCA8;  
  
 __no_init volatile unsigned char PGHDRV @ 0xFFFCAA;  
  
 __no_init volatile unsigned char PGALTS @ 0xFFFCAC;  
  
 __no_init volatile unsigned char PHALT @ 0xFFFCC0;  
  
 __no_init volatile unsigned char PHDIR @ 0xFFFCC2;  
  
 __no_init volatile unsigned char PHDIN @ 0xFFFCC4;  
  
 __no_init volatile unsigned char PHDOUT @ 0xFFFCC6;  
  
 __no_init volatile unsigned char PHWKPU @ 0xFFFCC8;  
  
 __no_init volatile unsigned char PHHDRV @ 0xFFFCCA;  
  
 __no_init volatile unsigned char PHALTS @ 0xFFFCCC;  
  
 __no_init volatile unsigned char PIALT @ 0xFFFEE0;  
  
 __no_init volatile unsigned char PIDIR @ 0xFFFEE2;  
  
 __no_init volatile unsigned char PIDIN @ 0xFFFEE4;  
  
 __no_init volatile unsigned char PIDOUT @ 0xFFFEE6;  
  
 __no_init volatile unsigned char PIWKPU @ 0xFFFEE8;  
  
 __no_init volatile unsigned char PIHDRV @ 0xFFFEEA;  
  
 __no_init volatile unsigned char PIALTS @ 0xFFFEEC;  
  
 

/*-------------------------------------------------------------------------
 *   Advanced Audio
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short ARFR @ 0xFFFD40;  
  
 __no_init volatile unsigned short ARDR0 @ 0xFFFD42;  
  
 __no_init volatile unsigned short ARDR1 @ 0xFFFD44;  
  
 __no_init volatile unsigned short ARDR2 @ 0xFFFD46;  
  
 __no_init volatile unsigned short ARDR3 @ 0xFFFD48;  
  
 __no_init volatile unsigned short ATFR @ 0xFFFD4A;  
  
 __no_init volatile unsigned short ATDR0 @ 0xFFFD4C;  
  
 __no_init volatile unsigned short ATDR1 @ 0xFFFD4E;  
  
 __no_init volatile unsigned short ATDR2 @ 0xFFFD50;  
  
 __no_init volatile unsigned short ATDR3 @ 0xFFFD52;  
  
 

__no_init volatile union
{
  unsigned short AGCR;
  struct
  {
    unsigned short ASS           : 1;  
    unsigned short DWL           : 1;  
    unsigned short LPB           : 1;  
    unsigned short SCS           : 2;  
    unsigned short IEFS          : 1;  
    unsigned short FSS           : 1;  
    unsigned short IEBC          : 1;  
    unsigned short CRF           : 1;  
    unsigned short CTF           : 1;  
    unsigned short FSL           : 2;  
    unsigned short IFS           : 1;  
    unsigned short IOM2          : 1;  
    unsigned short AAIEN         : 1;  
    unsigned short CLKEN         : 1;  
  } AGCR_bit;
} @ 0xFFFD54;
  
 

__no_init volatile union
{
  unsigned short AISCR;
  struct
  {
    unsigned short RXIE          : 1;  
    unsigned short RXEIE         : 1;  
    unsigned short TXIE          : 1;  
    unsigned short TXEIE         : 1;  
    unsigned short RXIP          : 1;  
    unsigned short RXEIP         : 1;  
    unsigned short TXIP          : 1;  
    unsigned short TXEIP         : 1;  
    unsigned short RXIC          : 1;  
    unsigned short RXEIC         : 1;  
    unsigned short TXIC          : 1;  
    unsigned short TXEIC         : 1;  
  } AISCR_bit;
} @ 0xFFFD56;
  
 

__no_init volatile union
{
  unsigned short ARSCR;
  struct
  {
    unsigned short RXAF          : 1;  
    unsigned short RXF           : 1;  
    unsigned short RXE           : 1;  
    unsigned short RXO           : 1;  
    unsigned short RXSA          : 4;  
    unsigned short RXDSA         : 4;  
    unsigned short RXFWM         : 4;  
  } ARSCR_bit;
} @ 0xFFFD58;
  
 

__no_init volatile union
{
  unsigned short ATSCR;
  struct
  {
    unsigned short TXAE          : 1;  
    unsigned short TXE           : 1;  
    unsigned short TXF           : 1;  
    unsigned short TXU           : 1;  
    unsigned short TXSA          : 4;  
    unsigned short TXDSA         : 4;  
    unsigned short TXFWM         : 4;  
  } ATSCR_bit;
} @ 0xFFFD5A;
  
 

__no_init volatile union
{
  unsigned short ACCR;
  struct
  {
    unsigned short CSS           : 1;  
    unsigned short FCPRS         : 7;  
    unsigned short BCPRS         : 8;  
  } ACCR_bit;
} @ 0xFFFD5C;
  
 

__no_init volatile union
{
  unsigned short ADMACR;
  struct
  {
    unsigned short RMD           : 4;  
    unsigned short TMD           : 4;  
    unsigned short ACD           : 3;  
    unsigned short ACO           : 2;  
  } ADMACR_bit;
} @ 0xFFFD5E;
  
 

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
    unsigned short               : 1;  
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
  unsigned short IECLR0;
  struct
  {
    unsigned short IEC0          : 1;  
    unsigned short IEC1          : 1;  
    unsigned short IEC2          : 1;  
    unsigned short IEC3          : 1;  
    unsigned short IEC4          : 1;  
    unsigned short IEC5          : 1;  
    unsigned short IEC6          : 1;  
    unsigned short IEC7          : 1;  
    unsigned short IEC8          : 1;  
    unsigned short IEC9          : 1;  
    unsigned short IEC10         : 1;  
    unsigned short IEC11         : 1;  
    unsigned short IEC12         : 1;  
    unsigned short IEC13         : 1;  
    unsigned short IEC14         : 1;  
    unsigned short IEC15         : 1;  
  } IECLR0_bit;
} @ 0xFFFE12;
  
 

__no_init volatile union
{
  unsigned short IECLR1;
  struct
  {
    unsigned short IEC16         : 1;  
    unsigned short IEC17         : 1;  
    unsigned short IEC18         : 1;  
    unsigned short IEC19         : 1;  
    unsigned short IEC20         : 1;  
    unsigned short IEC21         : 1;  
    unsigned short IEC22         : 1;  
    unsigned short IEC23         : 1;  
    unsigned short IEC24         : 1;  
    unsigned short IEC25         : 1;  
    unsigned short IEC26         : 1;  
    unsigned short IEC27         : 1;  
    unsigned short IEC28         : 1;  
    unsigned short IEC29         : 1;  
    unsigned short IEC30         : 1;  
    unsigned short IEC31         : 1;  
  } IECLR1_bit;
} @ 0xFFFE14;
  
 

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
    unsigned char UDCTS          : 1;  
    unsigned char UCTS           : 1;  
    unsigned char UEFCI          : 1;  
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
  
 __no_init volatile unsigned char UOVR @ 0xFFFE50;  
  
 __no_init volatile unsigned char UMDSL2 @ 0xFFFE52;  
  
 __no_init volatile unsigned char USPOS @ 0xFFFE54;  
  
 

/*-------------------------------------------------------------------------
 *   Microwire
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short MWDAT @ 0xFFFE60;  
  
 

__no_init volatile union
{
  unsigned short MWCTL1;
  struct
  {
    unsigned short MWEN          : 1;  
    unsigned short MNS           : 1;  
    unsigned short MOD           : 1;  
    unsigned short ECHO          : 1;  
    unsigned short EIO           : 1;  
    unsigned short EIR           : 1;  
    unsigned short EIW           : 1;  
    unsigned short SCM           : 1;  
    unsigned short SCIDL         : 1;  
    unsigned short SCDV          : 7;  
  } MWCTL1_bit;
} @ 0xFFFE62;
  
 

__no_init volatile union
{
  unsigned short MWSTAT;
  struct
  {
    unsigned short BSY           : 1;  
    unsigned short RBF           : 1;  
    unsigned short OVR           : 1;  
  } MWSTAT_bit;
} @ 0xFFFE64;
  
 

__no_init volatile union
{
  unsigned short MWCTL2;
  struct
  {
    unsigned short EDR           : 1;  
    unsigned short EDW           : 1;  
    unsigned short LEE           : 2;  
    unsigned short LEMD          : 2;  
    unsigned short LEPL          : 2;  
  } MWCTL2_bit;
} @ 0xFFFE66;
  
 

__no_init volatile union
{
  unsigned short MWTEST;
  struct
  {
    unsigned short TB            : 1;  
  } MWTEST_bit;
} @ 0xFFFE68;
  
 

/*-------------------------------------------------------------------------
 *   Access Bus
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char ACBSDA @ 0xFFFEC0;  
  
 

__no_init volatile union
{
  unsigned char ACBST;
  struct
  {
    unsigned char XMIT           : 1;  
    unsigned char MASTER         : 1;  
    unsigned char NMATCH         : 1;  
    unsigned char STASTR         : 1;  
    unsigned char NEGACK         : 1;  
    unsigned char BER            : 1;  
    unsigned char SDAST          : 1;  
    unsigned char SLVSTP         : 1;  
  } ACBST_bit;
} @ 0xFFFEC2;
  
 

__no_init volatile union
{
  unsigned char ACBCST;
  struct
  {
    unsigned char BUSY           : 1;  
    unsigned char BB             : 1;  
    unsigned char MATCH          : 1;  
    unsigned char GMATCH         : 1;  
    unsigned char TSDA           : 1;  
    unsigned char TGSCL          : 1;  
    unsigned char MATCHAF        : 1;  
    unsigned char ARPMATCH       : 1;  
  } ACBCST_bit;
} @ 0xFFFEC4;
  
 

__no_init volatile union
{
  unsigned char ACBCTL1;
  struct
  {
    unsigned char START          : 1;  
    unsigned char STOP           : 1;  
    unsigned char INTEN          : 1;  
    unsigned char                : 1;  
    unsigned char ACK            : 1;  
    unsigned char GCMEN          : 1;  
    unsigned char NMINTE         : 1;  
    unsigned char STASTRE        : 1;  
  } ACBCTL1_bit;
} @ 0xFFFEC6;
  
 

__no_init volatile union
{
  unsigned char ACBADDR;
  struct
  {
    unsigned char ADDR           : 7;  
    unsigned char SAEN           : 1;  
  } ACBADDR_bit;
} @ 0xFFFEC8;
  
 

__no_init volatile union
{
  unsigned char ACBCTL2;
  struct
  {
    unsigned char ENABLE         : 1;  
    unsigned char SCLFRQ         : 7;  
  } ACBCTL2_bit;
} @ 0xFFFECA;
  
 

__no_init volatile union
{
  unsigned char ACBADDR2;
  struct
  {
    unsigned char ADDR           : 7;  
    unsigned char SAEN           : 1;  
  } ACBADDR2_bit;
} @ 0xFFFECC;
  
 

__no_init volatile union
{
  unsigned char ACBCTL3;
  struct
  {
    unsigned char SCLFRQ         : 2;  
    unsigned char ARPEN          : 1;  
  } ACBCTL3_bit;
} @ 0xFFFECE;
  
 

/*-------------------------------------------------------------------------
 *   Timing and Watchdog
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned char TWCFG;
  struct
  {
    unsigned char LTWCFG         : 1;  
    unsigned char LTWCP          : 1;  
    unsigned char LTWMT0         : 1;  
    unsigned char LTWCNT         : 1;  
    unsigned char WDCTO1         : 1;  
    unsigned char WDSDME         : 1;  
  } TWCFG_bit;
} @ 0xFFFF20;
  
 

__no_init volatile union
{
  unsigned char TWCP;
  struct
  {
    unsigned char MDIV           : 3;  
  } TWCP_bit;
} @ 0xFFFF22;
  
 __no_init volatile unsigned short TWMT0 @ 0xFFFF24;  
  
 

__no_init volatile union
{
  unsigned char T0CSR;
  struct
  {
    unsigned char RST            : 1;  
    unsigned char TC             : 1;  
    unsigned char T0INTE         : 1;  
    unsigned char WDTLD          : 1;  
    unsigned char FRZT0E         : 1;  
  } T0CSR_bit;
} @ 0xFFFF26;
  
 __no_init volatile unsigned char WDCNT @ 0xFFFF28;  
  
 __no_init volatile unsigned char WDSDM @ 0xFFFF2A;  
  
 __no_init volatile unsigned char TWMTST0 @ 0xFFFF2C;  
  
 __no_init volatile unsigned char TWMTST1 @ 0xFFFF2E;  
  
 

/*-------------------------------------------------------------------------
 *   Multi-function Timer
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short TCNT1 @ 0xFFFF40;  
  
 __no_init volatile unsigned short TCRA @ 0xFFFF42;  
  
 __no_init volatile unsigned short TCRB @ 0xFFFF44;  
  
 __no_init volatile unsigned short TCNT2 @ 0xFFFF46;  
  
 __no_init volatile unsigned char TPRSC @ 0xFFFF48;  
  
 

__no_init volatile union
{
  unsigned char TCKC;
  struct
  {
    unsigned char C1CSEL         : 3;  
    unsigned char C2CSEL         : 3;  
  } TCKC_bit;
} @ 0xFFFF4A;
  
 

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
} @ 0xFFFF4C;
  
 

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
} @ 0xFFFF4E;
  
 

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
} @ 0xFFFF50;
  
 

/*-------------------------------------------------------------------------
 *   Versatile Timer
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short MODE;
  struct
  {
    unsigned short T1RUN         : 1;  
    unsigned short T2RUN         : 1;  
    unsigned short TMOD1         : 2;  
    unsigned short T3RUN         : 1;  
    unsigned short T4RUN         : 1;  
    unsigned short TMOD2         : 2;  
    unsigned short T5RUN         : 1;  
    unsigned short T6RUN         : 1;  
    unsigned short TMOD3         : 2;  
    unsigned short T7RUN         : 1;  
    unsigned short T8RUN         : 1;  
    unsigned short TMOD4         : 2;  
  } MODE_bit;
} @ 0xFFFF80;
  
 

__no_init volatile union
{
  unsigned short IO1CTL;
  struct
  {
    unsigned short C1EDG         : 3;  
    unsigned short P1POL         : 1;  
    unsigned short C2EDG         : 3;  
    unsigned short P2POL         : 1;  
    unsigned short C3EDG         : 3;  
    unsigned short P3POL         : 1;  
    unsigned short C4EDG         : 3;  
    unsigned short P4POL         : 1;  
  } IO1CTL_bit;
} @ 0xFFFF82;
  
 

__no_init volatile union
{
  unsigned short IO2CTL;
  struct
  {
    unsigned short C5EDG         : 3;  
    unsigned short P5POL         : 1;  
    unsigned short C6EDG         : 3;  
    unsigned short P6POL         : 1;  
    unsigned short C7EDG         : 3;  
    unsigned short P7POL         : 1;  
    unsigned short C8EDG         : 3;  
    unsigned short P8POL         : 1;  
  } IO2CTL_bit;
} @ 0xFFFF84;
  
 

__no_init volatile union
{
  unsigned short INTCTL;
  struct
  {
    unsigned short I1AEN         : 1;  
    unsigned short I1BEN         : 1;  
    unsigned short I1CEN         : 1;  
    unsigned short I1DEN         : 1;  
    unsigned short I2AEN         : 1;  
    unsigned short I2BEN         : 1;  
    unsigned short I2CEN         : 1;  
    unsigned short I2DEN         : 1;  
    unsigned short I3AEN         : 1;  
    unsigned short I3BEN         : 1;  
    unsigned short I3CEN         : 1;  
    unsigned short I3DEN         : 1;  
    unsigned short I4AEN         : 1;  
    unsigned short I4BEN         : 1;  
    unsigned short I4CEN         : 1;  
    unsigned short I4DEN         : 1;  
  } INTCTL_bit;
} @ 0xFFFF86;
  
 

__no_init volatile union
{
  unsigned short INTPND;
  struct
  {
    unsigned short I1APD         : 1;  
    unsigned short I1BPD         : 1;  
    unsigned short I1CPD         : 1;  
    unsigned short I1DPD         : 1;  
    unsigned short I2APD         : 1;  
    unsigned short I2BPD         : 1;  
    unsigned short I2CPD         : 1;  
    unsigned short I2DPD         : 1;  
    unsigned short I3APD         : 1;  
    unsigned short I3BPD         : 1;  
    unsigned short I3CPD         : 1;  
    unsigned short I3DPD         : 1;  
    unsigned short I4APD         : 1;  
    unsigned short I4BPD         : 1;  
    unsigned short I4CPD         : 1;  
    unsigned short I4DPD         : 1;  
  } INTPND_bit;
} @ 0xFFFF88;
  
 

__no_init volatile union
{
  unsigned short CLK1PS;
  struct
  {
    unsigned short C1PRSC        : 8;  
    unsigned short C2PRSC        : 8;  
  } CLK1PS_bit;
} @ 0xFFFF8A;
  
 __no_init volatile unsigned short COUNT1 @ 0xFFFF8C;  
  
 __no_init volatile unsigned short PERCAP1 @ 0xFFFF8E;  
  
 __no_init volatile unsigned short DTYCAP1 @ 0xFFFF90;  
  
 __no_init volatile unsigned short COUNT2 @ 0xFFFF92;  
  
 __no_init volatile unsigned short PERCAP2 @ 0xFFFF94;  
  
 __no_init volatile unsigned short DTYCAP2 @ 0xFFFF96;  
  
 

__no_init volatile union
{
  unsigned short CLK2PS;
  struct
  {
    unsigned short C3PRSC        : 8;  
    unsigned short C4PRSC        : 8;  
  } CLK2PS_bit;
} @ 0xFFFF98;
  
 __no_init volatile unsigned short COUNT3 @ 0xFFFF9A;  
  
 __no_init volatile unsigned short PERCAP3 @ 0xFFFF9C;  
  
 __no_init volatile unsigned short DTYCAP3 @ 0xFFFF9E;  
  
 __no_init volatile unsigned short COUNT4 @ 0xFFFFA0;  
  
 __no_init volatile unsigned short PERCAP4 @ 0xFFFFA2;  
  
 __no_init volatile unsigned short DTYCAP4 @ 0xFFFFA4;  
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Bluetooth LLC
 *-------------------------------------------------------------------------*/
PLN                       DEFINE 0x0EF180
WHITE_CH                  DEFINE 0x0EF181
SINGLE_FREQ_SEL           DEFINE 0x0EF182
LN_BT_CLOCK_0             DEFINE 0x0EF198
LN_BT_CLOCK_1             DEFINE 0x0EF199
LN_BT_CLOCK_2             DEFINE 0x0EF19a
LN_BT_CLOCK_3             DEFINE 0x0EF19B
RX_CN                     DEFINE 0x0EF19C
TX_CN                     DEFINE 0x0EF19D
AC_ACCEPTLVL              DEFINE 0x0EF19E
LAP_ACCEPTLVL             DEFINE 0x0EF1A0
RFSYNCH_DELAY             DEFINE 0x0EF1A1
SPI_READ                  DEFINE 0x0EF1A2
SPI_MODE_CONFIG           DEFINE 0x0EF1A4
M_COUNTER_0               DEFINE 0x0EF1A6
M_COUNTER_1               DEFINE 0x0EF1A7
M_COUNTER_2               DEFINE 0x0EF1A8
N_COUNTER_0               DEFINE 0x0EF1AA
N_COUNTER_1               DEFINE 0x0EF1AB
BT_CLOCK_WR_0             DEFINE 0x0EF1AC
BT_CLOCK_WR_1             DEFINE 0x0EF1AD
BT_CLOCK_WR_2             DEFINE 0x0EF1AE
BT_CLOCK_WR_3             DEFINE 0x0EF1AF
WTPC_1SLOT                DEFINE 0x0EF1B0
WTPC_3SLOT                DEFINE 0x0EF1B2
WTPC_5SLOT                DEFINE 0x0EF1B4
SEQ_RESET                 DEFINE 0x0EF1B6
SEQ_CONTINUE              DEFINE 0x0EF1B7
RX_STATUS                 DEFINE 0x0EF1B8
CHIP_ID                   DEFINE 0x0EF1BA
INT_VECTOR                DEFINE 0x0EF1BC
SYSTEM_CLK                DEFINE 0x0EF1BE
LINKTIMER_WR_RD           DEFINE 0x0EF1C0
LINKTIMER_SELECT          DEFINE 0x0EF1C2
LINKTIMER_STATUS_EXP_FLAG DEFINE 0x0EF1C4
LINKTIMER_STATUS_RD_WR_FLAG DEFINE 0x0EF1C5
LINKTIMER_ADJUST_PLUS     DEFINE 0x0EF1C6
LINKTIMER_ADJUST_MINUS    DEFINE 0x0EF1C7
SLOTTIMER_WR_RD           DEFINE 0x0EF1C8

/*-------------------------------------------------------------------------
 *   USB
 *-------------------------------------------------------------------------*/
MCNTRL                    DEFINE 0xFFFD80
XCVRDIAG                  DEFINE 0xFFFD82
TCR                       DEFINE 0xFFFD84
UTR                       DEFINE 0xFFFD86
FAR                       DEFINE 0xFFFD88
NFSR                      DEFINE 0xFFFD8A
MAEV                      DEFINE 0xFFFD8C
MAMSK                     DEFINE 0xFFFD8E
ALTEV                     DEFINE 0xFFFD90
ALTMSK                    DEFINE 0xFFFD92
TXEV                      DEFINE 0xFFFD94
TXMSK                     DEFINE 0xFFFD96
RXEV                      DEFINE 0xFFFD98
RXMSK                     DEFINE 0xFFFD9A
NAKEV                     DEFINE 0xFFFD9C
NAKMSK                    DEFINE 0xFFFD9E
FVEV                      DEFINE 0xFFFDA0
FVMSK                     DEFINE 0xFFFDA2
FNH                       DEFINE 0xFFFDA4
FNL                       DEFINE 0xFFFDA6
DMACNTRL                  DEFINE 0xFFFDA8
DMAEV                     DEFINE 0xFFFDAA
DMAMSK                    DEFINE 0xFFFDAC
MIR                       DEFINE 0xFFFDAE
DMACNT                    DEFINE 0xFFFDB0
DMAERR                    DEFINE 0xFFFDB2
EXCP0                     DEFINE 0xFFFDC0
TXD0                      DEFINE 0xFFFDC2
TXS0                      DEFINE 0xFFFDC4
TXC0                      DEFINE 0xFFFDC6
RXD0                      DEFINE 0xFFFDCA
RXS0                      DEFINE 0xFFFDCC
RXC0                      DEFINE 0xFFFDCE
EPC1                      DEFINE 0xFFFDD0
TXD1                      DEFINE 0xFFFDD2
TXS1                      DEFINE 0xFFFDD4
TXC1                      DEFINE 0xFFFDD6
EPC2                      DEFINE 0xFFFDD8
RXD1                      DEFINE 0xFFFDDA
RXS1                      DEFINE 0xFFFDDC
RXC1                      DEFINE 0xFFFDDE
EPC3                      DEFINE 0xFFFDE0
TXD2                      DEFINE 0xFFFDE2
TXS2                      DEFINE 0xFFFDE4
TXC2                      DEFINE 0xFFFDE6
EPC4                      DEFINE 0xFFFDE8
RXD2                      DEFINE 0xFFFDEA
RXS2                      DEFINE 0xFFFDEC
RXC2                      DEFINE 0xFFFDEE
EPC5                      DEFINE 0xFFFDF0
TXD3                      DEFINE 0xFFFDF2
TXS3                      DEFINE 0xFFFDF4
TXC3                      DEFINE 0xFFFDF6
EPC6                      DEFINE 0xFFFDF8
RXD3                      DEFINE 0xFFFDFA
RXS3                      DEFINE 0xFFFDFC
RXC3                      DEFINE 0xFFFDFE

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 0
 *-------------------------------------------------------------------------*/
CMB0_CNTSTAT              DEFINE 0x0EF000
CMB0_TSTP                 DEFINE 0x0EF002
CMB0_DATA3                DEFINE 0x0EF004
CMB0_DATA2                DEFINE 0x0EF006
CMB0_DATA1                DEFINE 0x0EF008
CMB0_DATA0                DEFINE 0x0EF00A
CMB0_ID                   DEFINE 0x0EF00C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 1
 *-------------------------------------------------------------------------*/
CMB1_CNTSTAT              DEFINE 0x0EF010
CMB1_TSTP                 DEFINE 0x0EF012
CMB1_DATA3                DEFINE 0x0EF014
CMB1_DATA2                DEFINE 0x0EF016
CMB1_DATA1                DEFINE 0x0EF018
CMB1_DATA0                DEFINE 0x0EF01A
CMB1_ID                   DEFINE 0x0EF01C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 2
 *-------------------------------------------------------------------------*/
CMB2_CNTSTAT              DEFINE 0x0EF020
CMB2_TSTP                 DEFINE 0x0EF022
CMB2_DATA3                DEFINE 0x0EF024
CMB2_DATA2                DEFINE 0x0EF026
CMB2_DATA1                DEFINE 0x0EF028
CMB2_DATA0                DEFINE 0x0EF02A
CMB2_ID                   DEFINE 0x0EF02C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 3
 *-------------------------------------------------------------------------*/
CMB3_CNTSTAT              DEFINE 0x0EF030
CMB3_TSTP                 DEFINE 0x0EF032
CMB3_DATA3                DEFINE 0x0EF034
CMB3_DATA2                DEFINE 0x0EF036
CMB3_DATA1                DEFINE 0x0EF038
CMB3_DATA0                DEFINE 0x0EF03A
CMB3_ID                   DEFINE 0x0EF03C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 4
 *-------------------------------------------------------------------------*/
CMB4_CNTSTAT              DEFINE 0x0EF040
CMB4_TSTP                 DEFINE 0x0EF042
CMB4_DATA3                DEFINE 0x0EF044
CMB4_DATA2                DEFINE 0x0EF046
CMB4_DATA1                DEFINE 0x0EF048
CMB4_DATA0                DEFINE 0x0EF04A
CMB4_ID                   DEFINE 0x0EF04C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 5
 *-------------------------------------------------------------------------*/
CMB5_CNTSTAT              DEFINE 0x0EF050
CMB5_TSTP                 DEFINE 0x0EF052
CMB5_DATA3                DEFINE 0x0EF054
CMB5_DATA2                DEFINE 0x0EF056
CMB5_DATA1                DEFINE 0x0EF058
CMB5_DATA0                DEFINE 0x0EF05A
CMB5_ID                   DEFINE 0x0EF05C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 6
 *-------------------------------------------------------------------------*/
CMB6_CNTSTAT              DEFINE 0x0EF060
CMB6_TSTP                 DEFINE 0x0EF062
CMB6_DATA3                DEFINE 0x0EF064
CMB6_DATA2                DEFINE 0x0EF066
CMB6_DATA1                DEFINE 0x0EF068
CMB6_DATA0                DEFINE 0x0EF06A
CMB6_ID                   DEFINE 0x0EF06C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 7
 *-------------------------------------------------------------------------*/
CMB7_CNTSTAT              DEFINE 0x0EF070
CMB7_TSTP                 DEFINE 0x0EF072
CMB7_DATA3                DEFINE 0x0EF074
CMB7_DATA2                DEFINE 0x0EF076
CMB7_DATA1                DEFINE 0x0EF078
CMB7_DATA0                DEFINE 0x0EF07A
CMB7_ID                   DEFINE 0x0EF07C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 8
 *-------------------------------------------------------------------------*/
CMB8_CNTSTAT              DEFINE 0x0EF080
CMB8_TSTP                 DEFINE 0x0EF082
CMB8_DATA3                DEFINE 0x0EF084
CMB8_DATA2                DEFINE 0x0EF086
CMB8_DATA1                DEFINE 0x0EF088
CMB8_DATA0                DEFINE 0x0EF08A
CMB8_ID                   DEFINE 0x0EF08C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 9
 *-------------------------------------------------------------------------*/
CMB9_CNTSTAT              DEFINE 0x0EF090
CMB9_TSTP                 DEFINE 0x0EF092
CMB9_DATA3                DEFINE 0x0EF094
CMB9_DATA2                DEFINE 0x0EF096
CMB9_DATA1                DEFINE 0x0EF098
CMB9_DATA0                DEFINE 0x0EF09A
CMB9_ID                   DEFINE 0x0EF09C

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 10
 *-------------------------------------------------------------------------*/
CMB10_CNTSTAT             DEFINE 0x0EF0A0
CMB10_TSTP                DEFINE 0x0EF0A2
CMB10_DATA3               DEFINE 0x0EF0A4
CMB10_DATA2               DEFINE 0x0EF0A6
CMB10_DATA1               DEFINE 0x0EF0A8
CMB10_DATA0               DEFINE 0x0EF0AA
CMB10_ID                  DEFINE 0x0EF0AC

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 11
 *-------------------------------------------------------------------------*/
CMB11_CNTSTAT             DEFINE 0x0EF0B0
CMB11_TSTP                DEFINE 0x0EF0B2
CMB11_DATA3               DEFINE 0x0EF0B4
CMB11_DATA2               DEFINE 0x0EF0B6
CMB11_DATA1               DEFINE 0x0EF0B8
CMB11_DATA0               DEFINE 0x0EF0BA
CMB11_ID                  DEFINE 0x0EF0BC

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 12
 *-------------------------------------------------------------------------*/
CMB12_CNTSTAT             DEFINE 0x0EF0C0
CMB12_TSTP                DEFINE 0x0EF0C2
CMB12_DATA3               DEFINE 0x0EF0C4
CMB12_DATA2               DEFINE 0x0EF0C6
CMB12_DATA1               DEFINE 0x0EF0C8
CMB12_DATA0               DEFINE 0x0EF0CA
CMB12_ID                  DEFINE 0x0EF0CC

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 13
 *-------------------------------------------------------------------------*/
CMB13_CNTSTAT             DEFINE 0x0EF0D0
CMB13_TSTP                DEFINE 0x0EF0D2
CMB13_DATA3               DEFINE 0x0EF0D4
CMB13_DATA2               DEFINE 0x0EF0D6
CMB13_DATA1               DEFINE 0x0EF0D8
CMB13_DATA0               DEFINE 0x0EF0DA
CMB13_ID                  DEFINE 0x0EF0DC

/*-------------------------------------------------------------------------
 *   CAN Memory Buffer 14
 *-------------------------------------------------------------------------*/
CMB14_CNTSTAT             DEFINE 0x0EF0E0
CMB14_TSTP                DEFINE 0x0EF0E2
CMB14_DATA3               DEFINE 0x0EF0E4
CMB14_DATA2               DEFINE 0x0EF0E6
CMB14_DATA1               DEFINE 0x0EF0E8
CMB14_DATA0               DEFINE 0x0EF0EA
CMB14_ID                  DEFINE 0x0EF0EC

/*-------------------------------------------------------------------------
 *   Hidden CAN Memory Buffer
 *-------------------------------------------------------------------------*/
HCMB_CNTSTAT              DEFINE 0x0EF0F0
HCMB_TSTP                 DEFINE 0x0EF0F2
HCMB_DATA3                DEFINE 0x0EF0F4
HCMB_DATA2                DEFINE 0x0EF0F6
HCMB_DATA1                DEFINE 0x0EF0F8
HCMB_DATA0                DEFINE 0x0EF0FA
HCMB_ID                   DEFINE 0x0EF0FC

/*-------------------------------------------------------------------------
 *   CAN
 *-------------------------------------------------------------------------*/
CGCR                      DEFINE 0x0EF100
CTIM                      DEFINE 0x0EF102
GMSKX                     DEFINE 0x0EF104
GMSKB                     DEFINE 0x0EF106
BMSKX                     DEFINE 0x0EF108
BMSKB                     DEFINE 0x0EF10A
CIEN                      DEFINE 0x0EF10C
CIPND                     DEFINE 0x0EF10E
CICLR                     DEFINE 0x0EF110
CICEN                     DEFINE 0x0EF112
CSTPND                    DEFINE 0x0EF114
CANEC                     DEFINE 0x0EF116
CEDIAG                    DEFINE 0x0EF118
CTMR                      DEFINE 0x0EF11A
BSPD                      DEFINE 0x0EF11C
RTDIAG                    DEFINE 0x0EF11E

/*-------------------------------------------------------------------------
 *   DMA Controller
 *-------------------------------------------------------------------------*/
ADCA0                     DEFINE 0xFFF800
ADRA0                     DEFINE 0xFFF804
ADCB0                     DEFINE 0xFFF808
ADRB0                     DEFINE 0xFFF80C
BLTC0                     DEFINE 0xFFF810
BLTR0                     DEFINE 0xFFF814
DMACNTL0                  DEFINE 0xFFF81C
DMASTAT0                  DEFINE 0xFFF81E
ADCA1                     DEFINE 0xFFF820
ADRA1                     DEFINE 0xFFF824
ADCB1                     DEFINE 0xFFF828
ADRB1                     DEFINE 0xFFF82C
BLTC1                     DEFINE 0xFFF830
BLTR1                     DEFINE 0xFFF834
DMACNTL1                  DEFINE 0xFFF83C
DMASTAT1                  DEFINE 0xFFF83E
ADCA2                     DEFINE 0xFFF840
ADRA2                     DEFINE 0xFFF844
ADCB2                     DEFINE 0xFFF848
ADRB2                     DEFINE 0xFFF84C
BLTC2                     DEFINE 0xFFF850
BLTR2                     DEFINE 0xFFF854
DMACNTL2                  DEFINE 0xFFF85C
DMASTAT2                  DEFINE 0xFFF85E
ADCA3                     DEFINE 0xFFF860
ADRA3                     DEFINE 0xFFF864
ADCB3                     DEFINE 0xFFF868
ADRB3                     DEFINE 0xFFF86C
BLTC3                     DEFINE 0xFFF870
BLTR3                     DEFINE 0xFFF874
DMACNTL3                  DEFINE 0xFFF87C
DMASTAT3                  DEFINE 0xFFF87E

/*-------------------------------------------------------------------------
 *   Bus Interface Unit
 *-------------------------------------------------------------------------*/
BCFG                      DEFINE 0xFFF900
IOCFG                     DEFINE 0xFFF902
SZCFG0                    DEFINE 0xFFF904
SZCFG1                    DEFINE 0xFFF906
SZCFG2                    DEFINE 0xFFF908

/*-------------------------------------------------------------------------
 *   System Configuration
 *-------------------------------------------------------------------------*/
MCFG                      DEFINE 0xFFF910
DBGCFG                    DEFINE 0xFFF912
MSTAT                     DEFINE 0xFFF914
TMODE                     DEFINE 0xFFF916

/*-------------------------------------------------------------------------
 *   Flash Program
 *-------------------------------------------------------------------------*/
FMIBAR                    DEFINE 0xFFF940
FMIBDR                    DEFINE 0xFFF942
FM0WER                    DEFINE 0xFFF944
FM1WER                    DEFINE 0xFFF946
FM2WER                    DEFINE 0xFFF948
FM3WER                    DEFINE 0xFFF94A
FMCTRL                    DEFINE 0xFFF94C
FMSTAT                    DEFINE 0xFFF94E
FMPSR                     DEFINE 0xFFF950
FMSTART                   DEFINE 0xFFF952
FMTRAN                    DEFINE 0xFFF954
FMPROG                    DEFINE 0xFFF956
FMPERASE                  DEFINE 0xFFF958
FMMERASE0                 DEFINE 0xFFF95A
FMMERASE1                 DEFINE 0xFFF95C
FMEND                     DEFINE 0xFFF95E
FMMEND                    DEFINE 0xFFF960
FMRCV                     DEFINE 0xFFF962
FMAR0                     DEFINE 0xFFF964
FMAR1                     DEFINE 0xFFF966
FMAR2                     DEFINE 0xFFF968

/*-------------------------------------------------------------------------
 *   Flash Data
 *-------------------------------------------------------------------------*/
FSMIBAR                   DEFINE 0xFFF740
FSMIBDR                   DEFINE 0xFFF742
FSM0WER                   DEFINE 0xFFF744
FSM1WER                   DEFINE 0xFFF746
FSM2WER                   DEFINE 0xFFF748
FSM3WER                   DEFINE 0xFFF74A
FSMCTRL                   DEFINE 0xFFF74C
FSMSTAT                   DEFINE 0xFFF74E
FSMPSR                    DEFINE 0xFFF750
FSMSTART                  DEFINE 0xFFF752
FSMTRAN                   DEFINE 0xFFF754
FSMPROG                   DEFINE 0xFFF756
FSMPERASE                 DEFINE 0xFFF758
FSMMERASE0                DEFINE 0xFFF75A
FSMMERASE1                DEFINE 0xFFF75C
FSMEND                    DEFINE 0xFFF75E
FSMMEND                   DEFINE 0xFFF760
FSMRCV                    DEFINE 0xFFF762
FSMAR0                    DEFINE 0xFFF764
FSMAR1                    DEFINE 0xFFF766
FSMAR2                    DEFINE 0xFFF768

/*-------------------------------------------------------------------------
 *   PCM2CVSD Converter
 *-------------------------------------------------------------------------*/
CVSDIN                    DEFINE 0xFFFC20
CVSDOUT                   DEFINE 0xFFFC22
PCMIN                     DEFINE 0xFFFC24
PCMOUT                    DEFINE 0xFFFC26
LOGIN                     DEFINE 0xFFFC28
LOGOUT                    DEFINE 0xFFFC2A
LINEARIN                  DEFINE 0xFFFC2C
LINEAROUT                 DEFINE 0xFFFC2E
CVCTRL                    DEFINE 0xFFFC30
CVSTAT                    DEFINE 0xFFFC32
CVTEST                    DEFINE 0xFFFC34
CVRADD                    DEFINE 0xFFFC36
CVRDAT                    DEFINE 0xFFFC38
CVDECOUT                  DEFINE 0xFFFC3A
CVENCIN                   DEFINE 0xFFFC3C
CVENCPR                   DEFINE 0xFFFC3E

/*-------------------------------------------------------------------------
 *   Triple clock
 *-------------------------------------------------------------------------*/
CRCTRL                    DEFINE 0xFFFC40
PRSFC                     DEFINE 0xFFFC42
PRSSC                     DEFINE 0xFFFC44
PRSAC                     DEFINE 0xFFFC46

/*-------------------------------------------------------------------------
 *   Power Management
 *-------------------------------------------------------------------------*/
PMMCR                     DEFINE 0xFFFC60
PMMSR                     DEFINE 0xFFFC62

/*-------------------------------------------------------------------------
 *   Multi-Input Wake-Up
 *-------------------------------------------------------------------------*/
WKEDG                     DEFINE 0xFFFC80
WKENA                     DEFINE 0xFFFC82
WKICTL                    DEFINE 0xFFFC84
WKPND                     DEFINE 0xFFFC88
WKPCL                     DEFINE 0xFFFC8A
WKIENA                    DEFINE 0xFFFC8C

/*-------------------------------------------------------------------------
 *   General Purpose I/O
 *-------------------------------------------------------------------------*/
PBALT                     DEFINE 0xFFFB00
PBDIR                     DEFINE 0xFFFB02
PBDIN                     DEFINE 0xFFFB04
PBDOUT                    DEFINE 0xFFFB06
PBWKPU                    DEFINE 0xFFFB08
PBHDRV                    DEFINE 0xFFFB0A
PBALTS                    DEFINE 0xFFFB0C
PCALT                     DEFINE 0xFFFB10
PCDIR                     DEFINE 0xFFFB12
PCDIN                     DEFINE 0xFFFB14
PCDOUT                    DEFINE 0xFFFB16
PCWKPU                    DEFINE 0xFFFB18
PCHDRV                    DEFINE 0xFFFB1A
PCALTS                    DEFINE 0xFFFB1C

/*-------------------------------------------------------------------------
 *   Alternate Function I/O
 *-------------------------------------------------------------------------*/
PGALT                     DEFINE 0xFFFCA0
PGDIR                     DEFINE 0xFFFCA2
PGDIN                     DEFINE 0xFFFCA4
PGDOUT                    DEFINE 0xFFFCA6
PGWKPU                    DEFINE 0xFFFCA8
PGHDRV                    DEFINE 0xFFFCAA
PGALTS                    DEFINE 0xFFFCAC
PHALT                     DEFINE 0xFFFCC0
PHDIR                     DEFINE 0xFFFCC2
PHDIN                     DEFINE 0xFFFCC4
PHDOUT                    DEFINE 0xFFFCC6
PHWKPU                    DEFINE 0xFFFCC8
PHHDRV                    DEFINE 0xFFFCCA
PHALTS                    DEFINE 0xFFFCCC
PIALT                     DEFINE 0xFFFEE0
PIDIR                     DEFINE 0xFFFEE2
PIDIN                     DEFINE 0xFFFEE4
PIDOUT                    DEFINE 0xFFFEE6
PIWKPU                    DEFINE 0xFFFEE8
PIHDRV                    DEFINE 0xFFFEEA
PIALTS                    DEFINE 0xFFFEEC

/*-------------------------------------------------------------------------
 *   Advanced Audio
 *-------------------------------------------------------------------------*/
ARFR                      DEFINE 0xFFFD40
ARDR0                     DEFINE 0xFFFD42
ARDR1                     DEFINE 0xFFFD44
ARDR2                     DEFINE 0xFFFD46
ARDR3                     DEFINE 0xFFFD48
ATFR                      DEFINE 0xFFFD4A
ATDR0                     DEFINE 0xFFFD4C
ATDR1                     DEFINE 0xFFFD4E
ATDR2                     DEFINE 0xFFFD50
ATDR3                     DEFINE 0xFFFD52
AGCR                      DEFINE 0xFFFD54
AISCR                     DEFINE 0xFFFD56
ARSCR                     DEFINE 0xFFFD58
ATSCR                     DEFINE 0xFFFD5A
ACCR                      DEFINE 0xFFFD5C
ADMACR                    DEFINE 0xFFFD5E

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
IECLR0                    DEFINE 0xFFFE12
IECLR1                    DEFINE 0xFFFE14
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
UOVR                      DEFINE 0xFFFE50
UMDSL2                    DEFINE 0xFFFE52
USPOS                     DEFINE 0xFFFE54

/*-------------------------------------------------------------------------
 *   Microwire
 *-------------------------------------------------------------------------*/
MWDAT                     DEFINE 0xFFFE60
MWCTL1                    DEFINE 0xFFFE62
MWSTAT                    DEFINE 0xFFFE64
MWCTL2                    DEFINE 0xFFFE66
MWTEST                    DEFINE 0xFFFE68

/*-------------------------------------------------------------------------
 *   Access Bus
 *-------------------------------------------------------------------------*/
ACBSDA                    DEFINE 0xFFFEC0
ACBST                     DEFINE 0xFFFEC2
ACBCST                    DEFINE 0xFFFEC4
ACBCTL1                   DEFINE 0xFFFEC6
ACBADDR                   DEFINE 0xFFFEC8
ACBCTL2                   DEFINE 0xFFFECA
ACBADDR2                  DEFINE 0xFFFECC
ACBCTL3                   DEFINE 0xFFFECE

/*-------------------------------------------------------------------------
 *   Timing and Watchdog
 *-------------------------------------------------------------------------*/
TWCFG                     DEFINE 0xFFFF20
TWCP                      DEFINE 0xFFFF22
TWMT0                     DEFINE 0xFFFF24
T0CSR                     DEFINE 0xFFFF26
WDCNT                     DEFINE 0xFFFF28
WDSDM                     DEFINE 0xFFFF2A
TWMTST0                   DEFINE 0xFFFF2C
TWMTST1                   DEFINE 0xFFFF2E

/*-------------------------------------------------------------------------
 *   Multi-function Timer
 *-------------------------------------------------------------------------*/
TCNT1                     DEFINE 0xFFFF40
TCRA                      DEFINE 0xFFFF42
TCRB                      DEFINE 0xFFFF44
TCNT2                     DEFINE 0xFFFF46
TPRSC                     DEFINE 0xFFFF48
TCKC                      DEFINE 0xFFFF4A
TCTRL                     DEFINE 0xFFFF4C
TICTL                     DEFINE 0xFFFF4E
TICLR                     DEFINE 0xFFFF50

/*-------------------------------------------------------------------------
 *   Versatile Timer
 *-------------------------------------------------------------------------*/
MODE                      DEFINE 0xFFFF80
IO1CTL                    DEFINE 0xFFFF82
IO2CTL                    DEFINE 0xFFFF84
INTCTL                    DEFINE 0xFFFF86
INTPND                    DEFINE 0xFFFF88
CLK1PS                    DEFINE 0xFFFF8A
COUNT1                    DEFINE 0xFFFF8C
PERCAP1                   DEFINE 0xFFFF8E
DTYCAP1                   DEFINE 0xFFFF90
COUNT2                    DEFINE 0xFFFF92
PERCAP2                   DEFINE 0xFFFF94
DTYCAP2                   DEFINE 0xFFFF96
CLK2PS                    DEFINE 0xFFFF98
COUNT3                    DEFINE 0xFFFF9A
PERCAP3                   DEFINE 0xFFFF9C
DTYCAP3                   DEFINE 0xFFFF9E
COUNT4                    DEFINE 0xFFFFA0
PERCAP4                   DEFINE 0xFFFFA2
DTYCAP4                   DEFINE 0xFFFFA4


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/
#define NMI          0x01  /* Vector 1                                          */
#define FLASH        0x11  /* Vector IRQ1  (17)                                 */
#define MIWU3        0x12  /* Vector IRQ2  (18)                                 */
#define MIWU2        0x13  /* Vector IRQ3  (19)                                 */
#define MIWU1        0x14  /* Vector IRQ4  (20)                                 */
#define MIWU0        0x15  /* Vector IRQ5  (21)                                 */
#define USART_CTS    0x16  /* Vector IRQ6  (22)                                 */
#define USART_TX     0x17  /* Vector IRQ7  (23)                                 */
#define MICROWIRE    0x18  /* Vector IRQ8  (24)                                 */
#define VTUD         0x19  /* Vector IRQ9  (25)                                 */
#define VTUC         0x1A  /* Vector IRQ10 (26)                                 */
#define VTUB         0x1B  /* Vector IRQ11 (27)                                 */
#define VTUA         0x1C  /* Vector IRQ12 (28)                                 */
#define TB           0x1D  /* Vector IRQ13 (29)                                 */
#define TA           0x1E  /* Vector IRQ14 (30)                                 */
#define ACCESS       0x1F  /* Vector IRQ15 (31)                                 */
#define PCM_CVSD     0x20  /* Vector IRQ16 (32)                                 */
#define USART_RX     0x21  /* Vector IRQ17 (33)                                 */
#define AUDIO        0x22  /* Vector IRQ18 (34)                                 */
#define CAN          0x23  /* Vector IRQ19 (35)                                 */
#define DMA3         0x24  /* Vector IRQ20 (36)                                 */
#define DMA2         0x25  /* Vector IRQ21 (37)                                 */
#define DMA1         0x26  /* Vector IRQ22 (38)                                 */
#define DMA0         0x27  /* Vector IRQ23 (39)                                 */
#define USB          0x28  /* Vector IRQ24 (40)                                 */
#define LLC5         0x29  /* Vector IRQ25 (41)                                 */
#define LLC4         0x2A  /* Vector IRQ26 (42)                                 */
#define LLC3         0x2B  /* Vector IRQ27 (43)                                 */
#define LLC2         0x2C  /* Vector IRQ28 (44)                                 */
#define LLC1         0x2D  /* Vector IRQ29 (45)                                 */
#define LLC0         0x2E  /* Vector IRQ30 (46)                                 */
#define RTI          0x2F  /* Vector IRQ31 (47)                                 */



#endif


