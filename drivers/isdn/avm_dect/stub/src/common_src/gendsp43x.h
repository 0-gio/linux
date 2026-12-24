#ifndef GENDSP428_H
#define GENDSP428_H
/****************************************************************************
*  Program/file: GENDSP428.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: RJE , MSJ
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*      
*  DESCRIPTION: SC14428 DSP definitions
* 
****************************************************************************/

/****************************************************************************
* PVCS info
*****************************************************************************

$Author:   MSJ  $
$Date:   Mar 05 2004 11:48:12  $
$Revision:   1.1  $
$Modtime:   Mar 05 2004 11:48:04  $
*/

/****************************************************************************
* Macro Definitions
****************************************************************************/

// --- conversion between CR16 addresses and GenDSP addresses
#define CR16_TO_GENDSP_ADDR(cr16addr)  ((uint16)((cr16addr)>>1))   // Shift address 1 left to obtain word address.
#define DSP_ABS_CR16_ADDR(Offset)   (SHARED_RAM_BEGIN+(Offset*2))
#define DSP_REL_ADDR(Base, Address) (((Address-Base)>>1)&0x1FFF)


// ---  Macro to calculate input offset-pointer values
//#define DSP_REL_PARM_ADDRESS(Base, Other) (((((uint16)&(((DspParamRamType*)0)->Other))-Base+DSP_PARAMETER_START)>>1)&0x1FFF)
//#define RELATIVE_DSP_HWREG_ADDRESS(Base, HwRegAdd) (((HwRegAdd-Base)>>1)&0x1FFF)
//#define ABSOLUTE_CR16_ADDRESS(Offset) (SHARED_RAM_BEGIN+Offset)
//#define SHARED_RAM_OFFSET_ADDRESS(AbsAddress) (AbsAddress-SHARED_RAM_BEGIN)

/****************************************************************************
* Memory Definitions
****************************************************************************/

// Memory defines
#define SHARED_RAM_BEGIN      0x8000 

//#define MAX_DSP_PARAMETER_SIZE  (DSP_PARAMETER_END-DSP_PARAMETER_START)
//#define MAX_DSP_CODE_SIZE       (DSP_CODE_END-DSP_CODE_BEGIN)

/****************************************************************************
* DSP supporting HW-registers
****************************************************************************/

//#define DSP_CODEC2_DATA_REG    (0x1fec<<1)
#if !defined(SC14434)
#define DSP_CODEC_TONEOFF_REG  (0x1fed<<1)
#endif

#if defined(SC14434)
#define DSP_ADC0_INPUT_REG 	    (0x1FEC<<1) 	/* ADC0 Unsigned Data register 	R 	0:15 	  */
#define DSP_ADC1_INPUT_REG 	    (0x1FED<<1) 	/* ADC1 Unsigned Data register 	R 	0:15 	  */
#define DSP_ADC0S_INPUT_REG 	(0x1FEE<<1) 	/* ADC0 Signed Data register 	R 	0:15 	  */
#define DSP_ADC1S_INPUT_REG 	(0x1FEF<<1) 	/* ADC1 Signed Data register 	R 	0:15 	  */
#define DSP_CLASSD_OUTPUT_REG 	(0x1FF0<<1) 	/* Class-D Amplifier output data register 	W  	0:15 	 */
#define DSP_CODEC_TONEOFF_REG 	(0x1FF1<<1) 	/* CODEC Tone-off 24 	W 	15 	  */
#define DSP_CODEC_MIC_GAIN_REG 	(0x1FF2<<1) 	/* Codec mic gain 26 	R/W 	12:15 	  */
#define DSP_CODEC_DATA_REG 	    (0x1FF3<<1) 	/* Codec data input / output 	R/W 	0:15 	  */
#define DSP_ADPCM0_REG      	(0x1FF4<<1) 	/* ADPCM channel 0 	R/W 	0:15 	  */
#define DSP_ADPCM1_REG  	    (0x1FF5<<1) 	/* ADPCM channel 1 	R/W 	0:15 	  */
#define DSP_ADPCM2_REG 	        (0x1FF6<<1) 	/* ADPCM channel 2 	R/W 	0:15 	  */
#define DSP_ADPCM3_REG 	        (0x1FF7<<1) 	/* ADPCM channel 3 	R/W 	0:15 	  */
#define DSP_ZCROSS1_REG         (0x1FF8<<1) 	/* Zero crossing 1 output (metering) 25 	W 	15  */	 
#define DSP_ZCROSS2_REG         (0x1FF9<<1) 	/* Zero crossing 2 output (metering) 25 	W 	15  */	 
#define DSP_PCM10_REG           (0x1FFA<<1) 	/* PCM 1 Interface, channel 0 	R/W 	0:15 	  */
#define DSP_PCM11_REG           (0x1FFB<<1) 	/* PCM 1 Interface, channel 1 	R/W 	0:15 	  */
#define DSP_PCM12_REG           (0x1FFC<<1) 	/* PCM 1 Interface, channel 2 	R/W 	0:15 	  */
#define DSP_PCM13_REG           (0x1FFD<<1) 	/* PCM 1 Interface, channel 3 	R/W 	0:15 	  */
#define DSP_PCM20_REG           (0x1FFE<<1) 	/* PCM 2 Interface, channel 0 	R/W 	0:15 	  */
#define DSP_PCM21_REG           (0x1FFF<<1) 	/* PCM 2 Interface, channel 1 	R/W 	0:15 	  */
#define DSP_PCMxx_REG( port, chn ) ((( DSP_PCM10_REG >> 1 ) + ( port * 4 ) + chn ) << 1 )


/* NOTE: DSP view addresses */ 
#define DSP_PCM_REG_ADDR( chn ) (( uint16 )(( DSP_PCM10_REG >> 1 ) + ( chn )))
#define DSP_ADPCM_REG_ADDR( chn ) (( uint16 )(( DSP_ADPCM0_REG >> 1 ) + ( chn )))

/* CR16 absolute address GenDSP registers */ 
#define CR16_ADPCM_REG_PTR( chn ) (( uint16 )(((( DSP_ADPCM0_REG >> 1 ) + ( chn )) * 2 ) + 0x8000 )) 
#define CR16_PCM_REG_PTR( chn )   (( uint16 )(((( DSP_PCM10_REG >> 1 ) + ( chn )) * 2 ) + 0x8000 )) 

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)

#define DSP_PCM_REG_ADDR_OUT( chn ) (( uint16 )( _DSP_PCM_OUT0_REG + ( chn )))
#define DSP_PCM_REG_ADDR_IN( chn ) (( uint16 )( _DSP_PCM_IN0_REG + ( chn )))

/* #define CR16_PCM_REG_ADDR_IN( chn )   (( uint16 )(((( DSP_PCM10_REG >> 1 ) + ( chn )) * 2 ) + 0x8000 ))  */


/* #define DSP_PCM0_REG           (0x1FEE<<1)     [+ Pcm channel 0 input/output reg.  +] */
/* //#define DSP_PCM1_REG           (0x1FEF<<1)     [+ Pcm channel 1 input/output reg.  +] */
/* //#define DSP_PCM2_REG           (0x1FF0<<1)     [+ Pcm channel 2 input/output reg.  +] */
/* //#define DSP_PCM3_REG           (0x1FF1<<1)     [+ Pcm channel 3 input/output reg.  +] */

/* #define DSP_CODEC_MIC_GAIN_REG (0x1FF2<<1)     [+ Codec microphone gain            +] */
/* #define DSP_CODEC_DATA_REG     (0x1FF3<<1)	  [+ Codec input/output register      +] */
/* #define DSP_ADPCM0_REG         (0x1FF4<<1)	  [+ Adpcm 0 input/output register    +] */
/* #define DSP_ADPCM1_REG         (0x1FF5<<1)	  [+ Adpcm 1 input/output register    +] */
/* //#define DSP_ADPCM2_REG         (0x1FF6<<1)	  [+ Adpcm 2 input/output register    +] */
/* //#define DSP_ADPCM3_REG         (0x1FF7<<1)	  [+ Adpcm 3 input/output register    +] */
/* #define DSP_ZCROSS1_REG        (0x1FF8<<1)     [+ Zero crossing 1 output           +] */
/* #define DSP_ZCROSS2_REG        (0x1FF9<<1)     [+ Zero crossing 2output            +] */
/* #define DSP_FSK1RAW_REG        (0x1FFA<<1)     [+ raw data for fsk 1.              +] */
/* //#define DSP_FSK1CD_REG         (0x1FFB<<1)     [+ carrier for fsk 1.               +] */
/* //#define DSP_FSK1MARK_REG       (0x1FFC<<1)     [+ mark detect for fsk 1.           +] */
/* //#define DSP_FSK2RAW_REG        (0x1FFD<<1)     [+ raw data for fsk 2.              +] */
/* //#define DSP_FSK2CD_REG         (0x1FFE<<1)     [+ carrier for fsk 2.               +] */
/* //#define DSP_FSK2MARK_REG       (0x1FFF<<1)     [+ mark detect for fsk 2.           +] */
#endif


/****************************************************************************
* GenDSP instruction set, see AN-D-060
****************************************************************************/

#define DSP_INSTR_CALL 0x0000
#define DSP_INSTR_LDO  0x2000
#define DSP_INSTR_JSR  0x4000
#define DSP_INSTR_BRU  0x6000
#define DSP_INSTR_SKN  0x8000
#define DSP_INSTR_SKP  0xA000
#define DSP_INSTR_NOP  0xC000
#define DSP_INSTR_JPO  0xC001
#define DSP_INSTR_WTF  0xC002
#define DSP_INSTR_RTS  0xC004
#define DSP_INSTR_SWI  0xC008
#define DSP_INSTR_IRQ  0xE000

#define DSP_EXTENDED_INSTR_MASK 0xC000
#define DSP_OPCODE_MASK  0xE000
#define DSP_ADDRESS_MASK 0x1FFF
#define DSP_CALL_INDEX_MASK  0x0FFF

/****************************************************************************
* GenDSP algorithm addresses, see AN-D-060
****************************************************************************/
typedef enum
{
  GENDSP_AEC = 0x1000,
  GENDSP_AGC,
  GENDSP_ANAGC,
  GENDSP_AND,
  GENDSP_BUFFER,
  GENDSP_CASDET,
  GENDSP_CONF,
  GENDSP_COPYB2B, 
  GENDSP_COPYP2B,
  GENDSP_COPYP2P,
  GENDSP_DEC,
  GENDSP_EDGEDET,
  GENDSP_FSKDECOD,
  GENDSP_FSKGEN, 
  GENDSP_HAGC,
  GENDSP_HFREE,
  GENDSP_INC,
  GENDSP_LAW2LIN,
  GENDSP_LEC, 
  GENDSP_LIN2LAW,
  GENDSP_MONITOR,
  GENDSP_NC100HZ,
  GENDSP_NSHL,
  GENDSP_NSHR,
  GENDSP_OR,
  GENDSP_PFILT,
  GENDSP_PFIRFLT,
  GENDSP_PLEVDET,
  GENDSP_PNLEVDET, 
  GENDSP_SUB,
  GENDSP_SUMM,
  GENDSP_SUPP,
  GENDSP_TONEDET,
  GENDSP_DTMFDET,
  GENDSP_TONEGEN,
  GENDSP_ZCROSS,
  GENDSP_XOR,
  GENDSP_SHIFT,
  GENDSP_EXP,
  GENDSP_ABS,
  GENDSP_DIV,
  GENDSP_RNDGEN,
  GENDSP_MIXER,
  GENDSP_FMOPERATOR,
  GENDSP_INTERP,
  GENDSP_DBLLAW2LIN,
  GENDSP_COUNTER,
  GENDSP_SINGLTONEDET,
  GENDSP_BLKNORM,
  GENDSP_BLKMINMAX,
  GENDSP_LIN2LOG,
  GENDSP_LOG2LIN,
  GENDSP_DSCRTGAIN,
  GENDSP_DTMFRU,
  GENDSP_POLY,
  GENDSP_NUMBER_OF_ALGORITHMS

} ENUM8(DspAlgorithmId);




typedef uint16 GenDspAddrType;

/****************************************************************************
* Interrupt vectors
****************************************************************************/
/*
 
  now defined in DSP_SRC.H via <<SRC-BEGIN>> <<SRC-END>> tags

*/


/****************************************************************************
* 
****************************************************************************/

#endif
