/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * File Name    :       dma.h
 * Info		:       Details of DMA registers 
 */
  // They rely on the following naming conventions:
  //  XX_BIT            The bit position of the single bit XX
  //  YY_FST            The bit position of the LSB of bitfield YY
  //  YY_LEN            The number of bit in the bitfield YY
  //  UX		register with X bits

#ifndef _DMA_H
#define _DMA_H

#include <sysconf.h>		//CACHE::

#ifdef __cplusplus
extern "C" {
#endif
#define SETBIT(var, bit, val)        if (val) var |= (1 << bit ## _BIT ); else var &= ~(1 << bit ## _BIT)

#define GETBIT(var, bit)        (((var) >> bit ## _BIT) & 0x1)


#define ZEROMASK(fld)           ((1 << (fld ## _LEN)) - 1)
#define FLDMASK(fld)            (ZEROMASK(fld) << (fld ## _FST))
#define SETFIELD(var, fld, val) (var = (var & ~FLDMASK(fld)) | (((val) & ZEROMASK(fld)) << fld ## _FST))
#define GETFIELD(val, fld)      (((val) >> (fld ## _FST)) & ZEROMASK(fld))

// Local additions to make register setting simpler
#define VAL(bit)                (1 << (bit ## _BIT))
#define FIELD(fld, val)         ((val) << (fld ## _FST))

///* include files */
//#include "typedefs.h"
//#include "mem.h"

/*---------------------------------------------------------------------*/
/* Address conversion macros                                           */
/*---------------------------------------------------------------------*/
#define K0_TO_K1(x)   ((unsigned)(x)|0xA0000000) /* kseg0 to kseg1 */
#define K1_TO_K0(x)   ((unsigned)(x)&0x9FFFFFFF) /* kseg1 to kseg0 */
#define K0_TO_PHYS(x) ((unsigned)(x)&0x1FFFFFFF) /* kseg0 to physical */
#define K1_TO_PHYS(x) ((unsigned)(x)&0x1FFFFFFF) /* kseg1 to physical */
#define PHYS_TO_K0(x) ((unsigned)(x)|0x80000000) /* physical to kseg0 */
#define PHYS_TO_K1(x) ((unsigned)(x)|0xA0000000) /* physical to kseg1 */

#ifdef CONFIG_FUSIV_VX185
#define  DMA_BASE_ADDRESS	K0_TO_K1(0xb90a0000)
#else
#define  DMA_BASE_ADDRESS	0xb9120000		//CACHE::	as per sagem comments
//#define  DMA_BASE_ADDRESS	K0_TO_K1(0xb9120000)
#endif
#define GET_DMA_CHANNEL_ADDRESS(a)  (PDMA_CHANNEL_DESCRIPT)( DMA_BASE_ADDRESS + 0x10 * a )
/* define  WPE_DMA_BASE_ADDRESS	K0_TO_K1(0x0000b000)
 * WPE_DMA_BASE_ADDRESS is defined in wpe_data.s
 */

typedef struct _DMA_CHANNEL_DESCRIPT
{
  /* 0x0000 */	volatile   unsigned int	ch_base_addr;	/* default value = 0x0000 */

  /* 0x0004 */	volatile   unsigned int	ch_ctrl;	/* default value = 0x0000 */
  #define	DMA_CH_RST_BIT		0
  /*#define	DMA_CH_IDX_MD_BIT	1*/
  #define	DMA_CH_CRC_EN_BIT	2
  #define	DMA_CH_BYTE_EN_FST	4
  #define	DMA_CH_BYTE_EN_LEN	2
  #define	DMA_CH_FLY_BY_FST	6
  #define	DMA_CH_FLY_BY_LEN	2
  #define	DMA_CH_SD_FST		8
  #define	DMA_CH_SD_LEN		2
  #define	DMA_CH_INT_DEST_FST	10
  #define	DMA_CH_INT_DEST_LEN	2
  #define	DMA_CH_OB_MASK_BIT	12
  #define	DMA_CH_ERR_MASK_BIT	13
  #define	DMA_CH_DONE_MASK_BIT	14
  #define	DMA_CURR_DONE_MASK_BIT	15
  #define	DMA_CH_START_BIT	16
  #define	DMA_CH_EN_BIT		24

  /* 0x0008 */	volatile   unsigned int	ch_status;	/* default value = 0x0000 */
  #define	DMA_CH_ST_CPE_INT_BIT	0
  #define	DMA_CH_ST_WPE_INT_BIT	1
  #define	DMA_CH_ST_VPE_INT_BIT	2
  #define       DMA_CH_ST_SPE_INT_BIT   3
  #define	DMA_CH_ST_OB_ERROR_BIT	4
  #define	DMA_CH_ST_ERROR_BIT	5
  #define	DMA_CH_ST_DONE_BIT	6
  #define	DMA_CH_ST_CURR_DONE_BIT	7
  #define	DMA_CH_ST_ACTIVE_BIT	8

  /* 0x000c */  volatile  unsigned int   ch_curr_bdp;  /* current buffer descripter */

} DMA_CHANNEL_DESCRIPT, *PDMA_CHANNEL_DESCRIPT;

typedef struct _DMA_BUFFER_DESCPT
{
  /* 0x0000 */	volatile   unsigned int	bd_ctrl	;	/* default value = 0x00 */
  #define DMA_BUF_LEN_FST	0
  #define DMA_BUF_LEN_LEN	16
  #define DMA_BUF_CHAIN_EN_BIT	16
  #define DMA_BUF_INT_EN_BIT	17
  #define DMA_BUF_LAST_BD_BIT	18
  /* #define DMA_BUF_CONT_MODE_BIT	19 */
  #define DMA_LASTBUF_BIT      	19
  #define DMA_RE_ARB_BIT        20
  #define DMA_CRC_WR_BIT        21
  #define DMA_BUF_EN_BIT	22

  /* 0x0004 */	volatile   unsigned int	src_addr;	/* default value = 0x00 */
  /* 0x0008 */	volatile   unsigned int	dest_addr;	/* default value = 0x00 */
  /* 0x000c */	volatile   unsigned int	bd_result;	/* default value = 0x00 */

} DMA_BUFFER_DESCRIPT, *PDMA_BUFFER_DESCRIPT;

#if 1	//CACHE::
#ifdef AP_ASSEMBLER
    #define RT_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof typedef DMA_BUFFER_DESCRIPT & (CACHE_LINE_SIZE - 1)))
#else
    #define RT_PADDING_TILL_CLINE       (CACHE_LINE_SIZE - (sizeof(DMA_BUFFER_DESCRIPT) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct _DMA_BUFFER_DESCPT_CHALIGNED
{
        DMA_BUFFER_DESCRIPT   DMA_BUFFER_DESCRIPT_MAIN;
        unsigned char   reserved[RT_PADDING_TILL_CLINE];
} DMA_BUFFER_DESCRIPT_CHALIGNED __attribute__((aligned(CACHE_LINE_SIZE)));

#ifdef AP_ASSEMBLER
assert (sizeof typedef DMA_BUFFER_DESCRIPT_CHALIGNED & (CACHE_LINE_SIZE - 1)), 0
#else
// will do it later
//assert (0 == (sizeof(DMA_BUFFER_DESCRIPT_CHALIGNED) & (CACHE_LINE_SIZE - 1)));
#endif
#endif		//CACHE::

typedef struct _DMA_REGISTERS
{
  /* 0x0000 */	volatile   unsigned int	dma_id;		/* default value = 0x0000 */
  #define	DMA_VER_FST	0
  #define	DMA_VER_LEN	16
  #define	DMA_ID_FST	16
  #define	DMA_ID_LEN	16

  /* 0x0004 */	volatile   unsigned int	dma_ctrl;	/* default value = 0x0000 */
  #define	DMA_EN_BIT					0
  #define	DMA_RST_BIT					1
  #define	DMA_BURST_BIT				2

  /* 0x0008 */	volatile   unsigned int  per_chan_no;	/* default value = 0x0000 */
  #define	DMA_HDLC_TX_CH_NO_FST		0
  #define	DMA_HDLC_TX_CH_NO_LEN		4
  #define	DMA_HDLC_RX_CH_NO_FST		8
  #define	DMA_HDLC_RX_CH_NO_LEN 		4
  #define	DMA_UTOPIA_TX_CH_NO_FST		16
  #define	DMA_UTOPIA_TX_CH_NO_LEN		4
  #define	DMA_UTOPIA_RX_CH_NO_FST		24
  #define	DMA_UTOPIA_RX_CH_NO_LEN 	27

  /* 0x000c */  volatile   unsigned int  reserved;       /* default value = 0x0000 */

  /* 0x0010 */	DMA_CHANNEL_DESCRIPT	dma_ch0;   /* for each channel */
  /* 0x0020 */	DMA_CHANNEL_DESCRIPT	dma_ch1;
  /* 0x0030 */	DMA_CHANNEL_DESCRIPT	dma_ch2;
  /* 0x0040 */	DMA_CHANNEL_DESCRIPT	dma_ch3;
  /* 0x0050 */	DMA_CHANNEL_DESCRIPT	dma_ch4;
  /* 0x0060 */  DMA_CHANNEL_DESCRIPT	dma_ch5;
  /* 0x0070 */	DMA_CHANNEL_DESCRIPT	dma_ch6;
  /* 0x0080 */	DMA_CHANNEL_DESCRIPT	dma_ch7;
  /* 0x0090 */	DMA_CHANNEL_DESCRIPT	dma_ch8;
  /* 0x00a0 */	DMA_CHANNEL_DESCRIPT	dma_ch9;
  /* 0x00b0 */	DMA_CHANNEL_DESCRIPT	dma_ch10;
  /* 0x00c0 */	DMA_CHANNEL_DESCRIPT	dma_ch11;
  /* 0x00d0 */	DMA_CHANNEL_DESCRIPT	dma_ch12;
  /* 0x00e0 */	DMA_CHANNEL_DESCRIPT	dma_ch13;
  /* 0x00f0 */	DMA_CHANNEL_DESCRIPT	dma_ch14;
  /* 0x0100 */	DMA_CHANNEL_DESCRIPT	dma_ch15;

  /* 0x0110 */	volatile   unsigned int	cpe_mask;	/* default value = 0x0000 */
  #define DMA_CH_CPE_INT_MASK_FST	0
  #define DMA_CH_CPE_INT_MASK_LEN	16
  #define DMA_CPE_INT_EN_BIT            31

  /* 0x0114 */	volatile   unsigned int	cpe_int	;	/* default value = 0x0000 */
  #define DMA_CH_CPE_INT_FST		0
  #define DMA_CH_CPE_INT_LEN		16
  #define DMA_CPE_INT_BIT		31

  /* 0x0118 */	volatile   unsigned int	wpe_mask;	/* default value = 0x0000 */
  #define DMA_CH_WPE_INT_MASK_FST	0
  #define DMA_CH_WPE_INT_MASK_LEN      16
  #define DMA_CH0_INT_EN_BIT            0
  #define DMA_CH1_INT_EN_BIT            1
  #define DMA_CH2_INT_EN_BIT            2
  #define DMA_CH3_INT_EN_BIT            3
  #define DMA_CH4_INT_EN_BIT            4
  #define DMA_CH5_INT_EN_BIT            5
  #define DMA_CH6_INT_EN_BIT            6
  #define DMA_CH7_INT_EN_BIT            7
  #define DMA_CH8_INT_EN_BIT            8
  #define DMA_CH9_INT_EN_BIT            9
  #define DMA_CH10_INT_EN_BIT          10
  #define DMA_CH11_INT_EN_BIT          11
  #define DMA_CH12_INT_EN_BIT          12
  #define DMA_CH13_INT_EN_BIT          13
  #define DMA_CH14_INT_EN_BIT          14
  #define DMA_CH15_INT_EN_BIT          15

  #define DMA_WPE_INT_EN_BIT	       31

  /* 0x011c */	volatile   unsigned int	wpe_int	;	/* default value = 0x0000 */
  #define DMA_CH_WPE_INT_FST		0
  #define DMA_CH_WPE_INT_LEN		16
  #define DMA_WPE_INT_BIT			31

  /* 0x0120 */	volatile   unsigned int	vpe_mask;	/* default value = 0x0000 */
  #define DMA_CH_VPE_INT_MASK_FST	0
  #define DMA_CH_VPE_INT_MASK_LEN	16
  #define DMA_VPE_INT_MASK_BIT		31

  /* 0x0124 */	volatile   unsigned int	vpe_int	;	/* default value = 0x0000 */
  #define DMA_CH_VPE_INT_FST		0
  #define DMA_CH_VPE_INT_LEN		16
  #define DMA_VPE_INT_BIT		31

  /* 0x0128 */	volatile   unsigned int	spe_mask;	/* default value = 0x0000 */
  #define DMA_CH_SPE_INT_MASK_FST	0
  #define DMA_CH_SPE_INT_MASK_LEN	16
  #define DMA_SPE_INT_MASK_BIT		31

  /* 0x012C */	volatile   unsigned int	spe_int	;	/* default value = 0x0000 */
  #define DMA_CH_SPE_INT_FST		0
  #define DMA_CH_SPE_INT_LEN		16
  #define DMA_SPE_INT_BIT		31

  /* 0x0130 */	volatile  unsigned int   err_addr;	/* default value = 0x0000 */

  /* 0x0134 */	volatile  unsigned int   active_ch_no;	/* default value = 0x0000 */
  #define DMA_ACTIVE_CH_NO_FST		0
  #define DMA_ACTIVE_CH_NO_LEN		4
  #define DMA_BUSY_BIT			8

} DMA_REGISTERS, *PDMA_REGISTERS;


#ifdef __cplusplus
}
#endif

#endif /* for the #define _dma.h */


