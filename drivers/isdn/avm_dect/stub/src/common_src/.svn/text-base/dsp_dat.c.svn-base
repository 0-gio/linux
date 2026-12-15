/****************************************************************************
*  Program/file: DSP_DAT.C   
*                                                                             
*  Copyright (C) by RTX TELECOM A/S, Denmark.                                 
*  These computer program listings and specifications, are the property of    
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in  
*  whole or in part without written permission from RTX TELECOM A/S, Denmark. 
*                                                                             
*  Programmer: RTX Telecom A/S
*                                                                             
*  MODULE:                                                                    
*  CONTROLLING DOCUMENT:                                                      
*  SYSTEM DEPENDENCIES:                                                       
*                                                                             
*  DESCRIPTION: DSP data-initialization.
*  GENERATOR  : GENDSPC V0.08
*                                                                            
****************************************************************************/



/****************************************************************************
* PVCS Info  
****************************************************************************/

/*
$Author:   jso  $
$Date:   Oct 13 2006 14:54:40  $     
$Revision:   1.2  $                 
$Modtime:   Oct 13 2006 13:44:46  $  
*/


/****************************************************************************
* Includes  
****************************************************************************/
#include <rtxdef.h>
#include <ierror.h>
/* #include <Modules\Interfaces\DRIVERS\DSP\IdspTone.h> */
#include <ipcm.h>
#include <dspcfg.h>
#include <string.h>
#include <dtmf.h>
#if defined(CATIQ)
    #if defined(SC14434)
    #include <434\bmcprg_f.h>
    #endif
    #if defined(SC14480) || defined(SC14488) || defined(SC14441)
    #include <488\bmcprg_f.h>
    #endif
#else
    #if defined(SC14480) || defined(SC14488) || defined(SC14441)
    #include <488\bmcprg_f.h>
    #endif
#endif
#ifdef ANALYZER_MODE_FEATURE
    #include <uni_bmch.h>
#endif
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
#include <portdef.h>
#endif
#include <gendsp43x.h>
#include <dsp_dat.h>

#include <serial.h>
#include <stdio.h>

/*--- #define STUB_DEBUG_DSP ---*/

#if defined(SC14480) || defined(SC14488)
/* #define ADPCM_STUB_LOOP */
/* #define WDB_LOOP */
#endif

static uint8 dsp_pcm_conn_table[4] = { NO_CHN, NO_CHN, NO_CHN, NO_CHN };
#if (defined(SC14480) || defined(SC14488) || defined(SC14441)) && !defined(NDEBUG)
struct 
{
    uint16 cnt;
    uint16 read;
    int16  write;
} wdb_sync_debug[3] = {{ 0, 0, 0 }, { 0, 0, 0 },{ 0, 0, 0 }};
#endif


/****************************************************************************
* DSP Parameter-RAM   
****************************************************************************/

#pragma dataseg=DSPSEGMENT

__no_init dsp_zero_t      dsp_zero;
__no_init dsp_zero_t      dsp_uni_silence;
__no_init dsp_plus_one_t  dsp_plus_one;
__no_init dsp_minus_one_t dsp_minus_one;
__no_init dsp_thrash_t    dsp_trash;

__no_init uint16          dsp_pcm_rx_max_len;       /* just to check length of messages to size of RX/TX buffers */ 

__no_init DspPcmBufferTypeTx     DspBufferTx0;
__no_init DspParamSubType        DspBufferTx0Sub;
#if defined(SC14480) || defined(SC14488)  || defined(SC14441)
#ifndef NO_PCM_DEBUG
__no_init DspParamIncType        DspBufferRxBufferOverrunCntr;

__no_init DspParamCopyB2BType    DspBufferRx0SetNotHandled; 
__no_init DspParamCopyB2BType    DspBufferRx1SetNotHandled; 
__no_init DspParamCopyB2BType    DspBufferRx2SetNotHandled; 
__no_init DspParamCopyB2BType    DspBufferRx3SetNotHandled; 
#endif
#endif

__no_init DspPcmBufferTypeTx     DspBufferRx0;
__no_init DspParamSubType        DspBufferRx0Sub;
__no_init DspParamSubType        DspBufferRx0LengthCheck;
__no_init DspParamDecType        DspBufferRx0Dec;
__no_init DspParamCopyB2BType    DspBufferRx0Copy1; 
__no_init DspParamCopyB2BType    DspBufferRx0Copy2; 

__no_init DspPcmBufferTypeTx     DspBufferRx1;
__no_init DspParamSubType        DspBufferRx1Sub;
__no_init DspParamSubType        DspBufferRx1LengthCheck;
__no_init DspParamDecType        DspBufferRx1Dec;
__no_init DspParamCopyB2BType    DspBufferRx1Copy1; 
__no_init DspParamCopyB2BType    DspBufferRx1Copy2; 

__no_init DspPcmBufferTypeTx     DspBufferRx2;
__no_init DspParamSubType        DspBufferRx2Sub;
__no_init DspParamSubType        DspBufferRx2LengthCheck;
__no_init DspParamDecType        DspBufferRx2Dec;
__no_init DspParamCopyB2BType    DspBufferRx2Copy1; 
__no_init DspParamCopyB2BType    DspBufferRx2Copy2; 

__no_init DspPcmBufferTypeTx     DspBufferRx3;
__no_init DspParamSubType        DspBufferRx3Sub;
__no_init DspParamSubType        DspBufferRx3LengthCheck;
__no_init DspParamDecType        DspBufferRx3Dec;
__no_init DspParamCopyB2BType    DspBufferRx3Copy1; 
__no_init DspParamCopyB2BType    DspBufferRx3Copy2; 

#ifdef LINSHIFT
__no_init DspParamShiftType1Type      DspLinShift;
#endif
#ifdef USE_SIGMA_DELTA
__no_init DspParamPFiltType      DspInterpPfilt1;
__no_init DspParamPFiltType      DspInterpPfilt2;
__no_init DspParamPFiltType      DspInterpPfilt3;
__no_init DspParamPFiltType      DspInterpPfilt4;
__no_init DspParamPFiltType      DspInterpPfilt5;
__no_init DspParamPFiltType      DspInterpPfilt6;
__no_init DspParamPFiltType      DspHochPassPfilt;
__no_init uint16                 DspHochPassPfilt_buf;
__no_init DspInterpBufferType    DspInterpCbuffer1;
__no_init DspInterpBufferType    DspInterpCbuffer2;
__no_init DspParamCopyB2BType    DspInterpCopyStage1_2;
#ifdef FIR_INTERPOLATOR
__no_init DspParamPFirFiltTypeForSigmaDelta DspInterpFIR1;
__no_init DspParamPFirFiltTypeForSigmaDelta DspInterpFIR2;
#endif
#pragma data_alignment=4
__no_init DspCiCType             DspCic;
#pragma data_alignment=4
__no_init DspSigmaDeltaType      DspSigmaDelta;
__no_init uint16                 wait_sigma_delta_startup;
__no_init uint8                  spi_dma_tx_buf[SPI_DMA_TX_BUF_SIZE];
#ifdef SIGMA_DELTA_CCODE
#pragma data_alignment=4
__no_init DspSigmaDeltaCType     DspSigmaDeltaC;
#endif
#endif

#if defined(USE_PCM_TRANSMISSION_ALAW)
__no_init DspParamLaw2LinType    DspLaw2LinToSlic; 
__no_init DspParamCopyB2BType    DspCopyLinToSlic; 
#ifdef POTS_CHIP_INTEGRATION
__no_init DspParamLaw2LinType    DspLaw2LinToPots; 
__no_init DspParamCopyB2BType    DspCopyLinToPots;
__no_init DspParamCopyB2BType    DspCopyHochpass2Interp;
#endif
__no_init DspParamLin2LawType    DspLin2LawFromSlic; 
__no_init DspParamLin2LawType    DspLin2LawFromPots; 
__no_init dsp_nibble_shift_t     dsp_nshl_pcm_to_slic_lsb_to_msb_1;
__no_init dsp_nibble_shift_t     dsp_nshl_pcm_to_slic_lsb_to_msb_2;
__no_init dsp_nibble_shift_t     dsp_nshr_slic_to_pcm_msb_to_lsb_1;
__no_init dsp_nibble_shift_t     dsp_nshr_slic_to_pcm_msb_to_lsb_2;
#endif
#ifdef SIGMA_DELTA_TESTTONE
__no_init DspTestToneType        DspTestTone1;
#endif
#ifdef POTS_TESTTONE
__no_init DspTestToneType        DspTestToneAlaw;
#endif
#ifdef DSP_DEBUG
__no_init DspParamToneGenType    DspTestToneGen; 
__no_init DspParamCopyB2BType    DspDebugCopy; 
__no_init uint16                 dsp_halt;
__no_init dsp_dreg_t             dbg_dsp_dregs;
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
__no_init DspDebugCntType        DspDebugCnt0;
#endif
__no_init uint16                 dbg_cnt;
#endif


#if defined(SC14480) || defined(SC14488) || defined(SC14441)
#if defined(SC14488) || defined(SC14441)
__no_init dsp_ab_ctrl_data_to_pcm_t dsp_ab_ctrl_data_to_pcm;
__no_init dsp_ab_ctrl_data_from_pcm_t dsp_ab_ctrl_data_from_pcm;
#endif

/* stack for Gen2Dsp at end of SRAM, 32 bit aligned */ 
// ACHTUNG!!! DSP_SHARED_RAM_END in dsp_prg.s45 an dsp_stack anpassen
__root __no_init uint16 dsp_stack[DSP_STACK_WORDS] @ ( SHARED_RAM_END - ( DSP_STACK_WORDS * 2 - 1 ));

#ifdef OPT_SIZE
#pragma constseg=LOWLEVELINIT_DATA
#endif
const gdsp_adpcmnbencoder_t  DspAdpcmEncoderDefaults =    /* OPTIMIZE: SIZE, direkt dsp_adpcm_encoder_x mit Werten beschreiben */ 
{
  /* G726 */ 
  0x0000,                              /* g_in1_ptr */ 
  0x0002,                              // g_mode
  0x0000,                              // g_out1
  0x0020,                              // g_sr1
  0x0000,                              // g_a2r
  0x0000,                              // g_a1r
  0x0020,0x0020,0x0020,0x0020,0x0020,0x0020,   // g_dq
  0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,   // g_br
  0x0000,                              // g_dmsp
  0x0000,                              // g_dmlp
  0x0000,                              // g_apr
  0x0220,                              // g_yup
  0x0000,                              // g_ylp_lsb
  0x0220,                              // g_ylp_msb
  0x0000,                              // g_tdr
  0x0000,                              // g_pk0
  0x0000,                              // g_pk1
  0x0020,                              // g_sr0
  _G726_TBL_INTLV,                     // g_intlv_ptr
  /* PACK */ 
  0x0000,                              // b_in_ptr1
  0x0000,                              // b_in_ptr2
  0x0004,                              // b_nr_bits1
  0x0000,                              // b_nr_bits2
  0x0010,                              // b_nr_bits3   
#ifdef WRITE_DIP_BUF
  0x6000,                              /* FIXME */ 
#else
  0x6000,                              // b_swap_mode
#endif
  0x0000,                              // b_new_val
  0x0000,                              // b_new_bits
  0x0000,                              // b_buf_ptr
  0x0000,                              // b_buf_start
  0x0000,                              // b_buf_end
  0x0000,                              // b_flip_irq
};

const gdsp_adpcmnbdecoder_t  DspAdpcmDecoderDefaults = 
{
  /* UNPACK */ 
  0x0004,                              // b_nr_bits1
  0x0000,                              // b_nr_bits2
  0x0010,                              // b_nr_bits3 
  0x6000,                              // b_swap_mode
  0x0000,                              // b_out_val
  0x0000,                              // b_out_bits
  0xBFCD   /* DSP_RAM_IN0_REG */,      // b_buf_ptr
  0xBFCD   /* DSP_RAM_IN0_REG */,      // b_buf_start
  0xBFCD   /* DSP_RAM_IN0_REG */,      // b_buf_end
  0x0000,                              // b_flip_irq
  0x0000,                              // b_buffer_out1
  0x0000,                              // b_buffer_out2
  /* G726 */ 
  10,                                  // g_in1_ptr
  0x8102,                              // g_mode
  0x0000,                              // g_out1
  0x0020,                              // g_sr1
  0x0000,                              // g_a2r
  0x0000,                              // g_a1r
  0x0020,0x0020,0x0020,0x0020,0x0020,0x0020,   // g_dq
  0x0000,0x0000,0x0000,0x0000,0x0000,0x0000,   // g_br
  0x0000,                              // g_dmsp
  0x0000,                              // g_dmlp
  0x0000,                              // g_apr
  0x0220,                              // g_yup
  0x0000,                              // g_ylp_lsb
  0x0220,                              // g_ylp_msb
  0x0000,                              // g_tdr
  0x0000,                              // g_pk0
  0x0000,                              // g_pk1
  0x0020,                              // g_sr0
  _G726_TBL_INTLV,                     // g_intlv_ptr
};
#ifdef OPT_SIZE
#pragma constseg=default
#endif

__no_init gdsp_adpcmnbencoder_t  dsp_adpcm_encoder_0;
__no_init gdsp_adpcmnbencoder_t  dsp_adpcm_encoder_1;
__no_init gdsp_adpcmnbencoder_t  dsp_adpcm_encoder_2;
__no_init gdsp_adpcmnbdecoder_t  dsp_adpcm_decoder_0;
__no_init gdsp_adpcmnbdecoder_t  dsp_adpcm_decoder_1;
__no_init gdsp_adpcmnbdecoder_t  dsp_adpcm_decoder_2; 

__no_init uint16 g_dsp_adpcm_encoder_in_reg_0;
__no_init uint16 g_dsp_adpcm_encoder_in_reg_1;
__no_init uint16 g_dsp_adpcm_encoder_in_reg_2;

#ifdef ADPCM_STUB_LOOP 
__no_init uint16 debug_adpcm_loop[3];
#endif

#endif

#if defined(USE_TEST_TONE)
__no_init DspTestToneType        DspTestTone;
__no_init DspTestToneTypeWdb     DspTestToneWdb;     /* 16 kHz */ 
__no_init uint16                 Mode;
#endif

#if defined(USE_LEC)
__no_init volatile dsp_line_ec_t dsp_line_ec_0;
__no_init volatile dsp_line_ec_t dsp_line_ec_1;
__no_init volatile dsp_line_ec_t dsp_line_ec_2;
#endif
__no_init DspParamCopyB2BType    dsp_copy_lec_to_adpcm_1; 
__no_init DspParamCopyB2BType    dsp_copy_lec_to_adpcm_2; 
__no_init DspParamCopyB2BType    dsp_copy_lec_to_adpcm_3; 
__no_init dsp_router_copy_t      dsp_router_copy;

#if defined(USE_DTMF_GEN)
#error USE_DTMF_GEN
__no_init DspParamSummType       dsp_adpcm_summ_0;
__no_init DspParamSummType       dsp_adpcm_summ_1; 
__no_init DspParamSummType       dsp_adpcm_summ_2; 
__no_init DspParamSummType       dsp_adpcm_summ_3; 
__no_init uint16                 dsp_dtmf_echo_0;
__no_init uint16                 dsp_dtmf_echo_1; 
__no_init uint16                 dsp_dtmf_echo_2; 
__no_init uint16                 dsp_dtmf_echo_3; 
__no_init DspParamToneGenType1Type dsp_dtmf_gen_0;
__no_init DspParamDecType        dsp_dtmf_timer1_dec;

#endif

#if defined(CATIQ)
__no_init wdb_toggler_t dsp_wdb_toggler;
__no_init dip_if_buf_t  dsp_wdb_buf_tx_0;
__no_init dip_if_buf_t  dsp_wdb_buf_rx_0;
__no_init dip_if_buf_t  dsp_wdb_buf_tx_1;
__no_init dip_if_buf_t  dsp_wdb_buf_rx_1;
__no_init dip_if_buf_t  dsp_wdb_buf_tx_2;
__no_init dip_if_buf_t  dsp_wdb_buf_rx_2;
#if defined(UNDEF)
__no_init dsp_nibble_swap_t dsp_nibble_swap;
#endif

#endif /* CATIQ */ 
#pragma dataseg=default
#if defined(CATIQ)
wdb_ctrl_t wdb_ctrls[N_PCM_SLOTS];
#endif


DspPcmBufferTypeTx volatile * gp_pcm_tx_buf = &DspBufferTx0;
#define DSP_ADDR_MASK                ((uint16)0x1fff)

#if defined(SC14480) || defined(SC14488)  || defined(SC14441)
#define DSP_DATA_ADDR( cr16_addr ) ((( unsigned short * )( cr16_addr ) - ( unsigned short * ) DSP_SRAM_BASE ))
#else
#define DSP_PARAM_OFFS( dsp_dest_addr, cr16_block_addr ) \
   ((( uint16 )( dsp_dest_addr )) - ((( uint16 )(( uint32 )(cr16_block_addr)) & DSP_ADDRESS_MASK ) / 2 ))
#endif
/*-------------------------------------------------------------------------------------*\
 * word offset of p_location to p_base
\*-------------------------------------------------------------------------------------*/
uint16 dsp_get_pointer( const volatile uint16 * p_location, volatile void * p_base )
{
  volatile uint16 addr; 
  
#if defined(SC14434)
  addr = (uint16)(p_location - (uint16 *)p_base);
  addr &= DSP_ADDR_MASK;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  addr = DSP_DATA_ADDR( p_location );
#endif
  return addr;
}
#if defined(USE_DTMF_GEN)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_activate_subr( void )
{  /* patch jump to dtmfgen routine */ 
    uint16 *p_jsr;
    
    p_jsr = ( uint16 * ) DSP_CODE_ADDR( _dsp_jsr_dtmfgen );
    *p_jsr = DSP_OPCODE_JSR + (( DSP_CODE_ADDR( _dsp_dtmf_gen_0_0 ) - DSP_SRAM_BASE ) / 2 );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_deactivate_subr( void )
{
    uint16 *p_jsr;
    p_jsr = ( uint16 * ) DSP_CODE_ADDR( _dsp_jsr_dtmfgen );
    *p_jsr = DSP_OPCODE_NOP;
}
/*-------------------------------------------------------------------------------------*\
 * dtmf interrupt ( triggerd by TIMER2 < 0 ) always active
 * 2 modes of dtmf machine
 * 1. "idle" mode TIMER1 off, TIMER2: idle timeout, interrupt -> "key available" ? change to mode "sending" : remain in mode "idle"
 * 2. "sending" mode TIMER1 100 ms, TIMER2 100 ms,  interrupt -> "key available" ? remain in mode "sending" : change to mode "idle"
\*-------------------------------------------------------------------------------------*/

DspParamToneGenType1Type *gp_dtmf_gen = &dsp_dtmf_gen_0;
QueueRecord g_dtmf_keys_queue;

//
//
// DTMF frequency combinations
//
//  Hz     697     770     852     941   
//      |--------------------------------|
// 1209 |   1   |   4   |   7   |   *    |
//      |-------|-------|-------|--------|
// 1336 |   2   |   5   |   8   |   0    |      
//      |-------|-------|-------|--------|
// 1477 |   3   |   6   |   9   |   #    |          
//      |-------|-------|-------|--------|
// 1633 |   A   |   B   |   C   |   D    |          
//      |--------------------------------|
//
// DtmfToneTable defines the DTMF tones according to the
// DtmfType definition found in modules\standard\dtmf.h
//
//
static const uint8 DtmfToneTable [] =
{
   0x53,    // 00=DTMF_0,   941Hz; 1336Hz 
   0x40,    // 01=DTMF_1,   697Hz; 1209Hz
   0x50,    // 02=DTMF_2,   697Hz; 1336Hz
   0x60,    // 03=DTMF_3,   697Hz; 1477Hz 
   0x41,    // 04=DTMF_4,   770Hz; 1209Hz
   0x51,    // 05=DTMF_5,   770Hz; 1336Hz
   0x61,    // 06=DTMF_6,   770Hz; 1477Hz
   0x42,    // 07=DTMF_7,   852Hz; 1209Hz  
   0x52,    // 08=DTMF_8,   852Hz; 1336Hz
   0x62,    // 09=DTMF_9,   852Hz; 1477Hz
   0x70,    // 0a=DTMF_A,   697Hz; 1633Hz
   0x71,    // 0b=DTMF_B,   770Hz; 1633Hz
   0x72,    // 0c=DTMF_C,   852Hz; 1633Hz  
   0x73,    // 0d=DTMF_D,   941Hz; 1633Hz
   0x43,    // 0e=DTMF_STAR 941Hz; 1209Hz
   0x63,    // 0f=DTMF_HASH 941Hz; 1477Hz
 
   /* test tones */
   0x8a,    // 10h  425Hz test-tone (DIALTONE.BAT)
   0x82,    // 11h  test-tone used for testing DTMF low-tone (DTMF_LO.BAT) ,  852 Hz
   0x58,    // 12h  test-tone used for testing DTMF high-tone (DTMF_UP.BAT), 1336 Hz
   0x98,    // 13h
   0xa8,    // 14h  425Hz test-tone
   0xBC     // 15h  CAS(DTAS) tone

};

const uint16 Dtmf2FreqParm[][2] = 
{
   // ArgSin,ArgCos
  { 0x42a0, 0x6d4c },    // 0   697 Hz
  { 0x48c9, 0x694e },    // 1   770 Hz
  { 0x4f68, 0x646d },    // 2   852 Hz
  { 0x563a, 0x5e9c },    // 3   941 Hz

  { 0x6819, 0x4a84 },    // 4  1209 Hz
  { 0x6efe, 0x3fc8 },    // 5  1336 Hz
  { 0x755c, 0x331f },    // 6  1477 Hz
  { 0x7abb, 0x2465 },    // 7  1633 Hz
  { 0x0000, 0x0000 },    // 8  silence
  { 0x44e3, 0x7069 },    // 9  ?
  { 0x29EB, 0x78F2 },    // A  425Hz
  { 0x7F57, 0xf2f4 },    // B CAS low tone
  { 0x6A6F, 0xB8E2 }     // C CAS high tone
};

DspParamToneGenType g_tone_gen_idle =  
{ 
  TG_TIMER_IDLE           , /* uint16 TimerPreset1;         // 000,  */ 
  TG_TIMER_IDLE           , /* uint16 TimerPreset1;         // 000,  */ 
  TG_ARGSIN_IDLE          , /* uint16 argsin1_1;            // 002,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos1_1;            // 003,   */
  TG_ATT_MAX              , /* uint16 T1ATT_1;              // 004,   */
  TG_ARGSIN_IDLE          , /* uint16 argsin2_1;            // 005,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos2_1;            // 006,   */
  TG_ATT_MAX              , /* uint16 T2ATT_1;              // 007,   */
  TG_ARGSIN_IDLE          , /* uint16 argsin3_1;            // 008,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos3_1;            // 009,   */
  TG_ATT_MAX              , /* uint16 T3ATT_1;              // 010,   */
  TG_ARGCOS_IDLE          , /* uint16 Tone1_Cos;            // 011,   */
  TG_ARGCOS_IDLE          , /* uint16 Tone2_Cos;            // 012,   */
  TG_ARGCOS_IDLE          , /* uint16 Tone3_Cos;            // 013,   */
  TG_ARGSIN_IDLE          , /* uint16 Tone1_Sin;            // 014,   */
  TG_ARGSIN_IDLE          , /* uint16 Tone2_Sin;            // 015,   */
  TG_ARGSIN_IDLE          , /* uint16 Tone3_Sin;            // 016,   */
  TG_TIMER_IDLE           , /* uint16 Timer1;               // 017,   */
  TG_TIMER_IDLE           , /* uint16 Timer2;               // 018,   */
  TG_ARGSIN_IDLE          , /* uint16 argsin1_2;            // 019,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos1_2;            // 020,   */
  TG_ATT_MAX              , /* uint16 T1ATT_2;              // 021,   */
  TG_ARGSIN_IDLE          , /* uint16 argsin2_2;            // 022,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos2_2;            // 023,   */
  TG_ATT_MAX              , /* uint16 T2ATT_2;              // 024,   */
  TG_ARGSIN_IDLE          , /* uint16 argsin3_2;            // 025,   */
  TG_ARGCOS_IDLE          , /* uint16 argcos3_2;            // 026,   */
  TG_ATT_MAX              , /* uint16 T3ATT_2;              // 027,   */
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_gen_init( void )
{
    dtmf_deactivate_subr( );
    Queue_QueueInit( &g_dtmf_keys_queue );    

    gp_dtmf_gen->ToneGen = g_tone_gen_idle;

    gp_dtmf_gen->StateVar1.In = 1;    /* zeigt auf sich selbst */ 
    gp_dtmf_gen->StateVar1.Out = 0xffff; 

    /* backward attenuation DTMF -> ADPCM  */ 
    dsp_dtmf_echo_0 = DTMF_BACK_ATT_OFF; 
    dsp_dtmf_echo_1 = DTMF_BACK_ATT_OFF; 
    dsp_dtmf_echo_2 = DTMF_BACK_ATT_OFF; 
    dsp_dtmf_echo_3 = DTMF_BACK_ATT_OFF; 

    dsp_dtmf_timer1_dec.In = dsp_get_pointer( &gp_dtmf_gen->ToneGen.Timer1, &dsp_dtmf_timer1_dec );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_gen_enqueue_key( DtmfType dtmf, uint8 dest )
{
    uint8 data[2];
    data[0] = dtmf, data[1] = dest; /*  & ~0x80 ; mit ohne Echo */ 
    Queue_EnQueue( &g_dtmf_keys_queue, 2, data );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_gen_set_key( DtmfType dtmf )
{
   uint8 ToneIndex;

   if ( DTMF_NONE == dtmf )
   {
       gp_dtmf_gen->ToneGen.argcos1_1       = g_tone_gen_idle.argcos1_1;
       gp_dtmf_gen->ToneGen.argsin1_1       = g_tone_gen_idle.argsin1_1;     
       gp_dtmf_gen->ToneGen.T1ATT_1         = g_tone_gen_idle.T1ATT_1;       
       gp_dtmf_gen->ToneGen.argcos2_1       = g_tone_gen_idle.argcos2_1;     
       gp_dtmf_gen->ToneGen.argsin2_1       = g_tone_gen_idle.argsin2_1;     
       gp_dtmf_gen->ToneGen.T2ATT_1         = g_tone_gen_idle.T2ATT_1;       
       gp_dtmf_gen->ToneGen.TimerPreset1    = g_tone_gen_idle.TimerPreset1;
       gp_dtmf_gen->ToneGen.TimerPreset2    = g_tone_gen_idle.TimerPreset2;  
       gp_dtmf_gen->ToneGen.Timer2       =    TG_TIMER_IDLE; 
       gp_dtmf_gen->ToneGen.Timer1       =    TG_TIMER_IDLE; 
       /* gp_dtmf_gen->ToneGen.Tone1_Cos    =    g_tone_gen_idle.Tone1_Cos;  */
       /* gp_dtmf_gen->ToneGen.Tone2_Cos    =    g_tone_gen_idle.Tone2_Cos;  */
       /* gp_dtmf_gen->ToneGen.Tone3_Cos    =    g_tone_gen_idle.Tone3_Cos; */
       /* gp_dtmf_gen->ToneGen.Tone1_Sin    =    g_tone_gen_idle.Tone1_Sin;  */
       /* gp_dtmf_gen->ToneGen.Tone2_Sin    =    g_tone_gen_idle.Tone2_Sin; */
       /* gp_dtmf_gen->ToneGen.Tone3_Sin    =    g_tone_gen_idle.Tone3_Sin; */
       return ;
   }
   ToneIndex = DtmfToneTable[dtmf];
   gp_dtmf_gen->ToneGen.argcos1_1 = Dtmf2FreqParm[ToneIndex & 0x0f][1];
   gp_dtmf_gen->ToneGen.argsin1_1 = Dtmf2FreqParm[ToneIndex & 0x0f][0]; 
   gp_dtmf_gen->ToneGen.T1ATT_1 = DTMF_LOWGROUP_TWIST;
   gp_dtmf_gen->ToneGen.argcos2_1 = Dtmf2FreqParm[ToneIndex >>4][1];   // ArgCos
   gp_dtmf_gen->ToneGen.argsin2_1 = Dtmf2FreqParm[ToneIndex >>4][0];   // ArgSin   
   gp_dtmf_gen->ToneGen.T2ATT_1 = DTMF_HIGHGROUP_ATT;
   gp_dtmf_gen->ToneGen.TimerPreset1 = TG_DTMF_ON_TIME;   /* FIXME: ggf. noch abhängig vom Ton */ 
   /* gp_dtmf_gen->ToneGen.TimerPreset2 = TG_DTMF_OFF_TIME;  */
   gp_dtmf_gen->ToneGen.Timer2 = 0x0010;            /* load work reg. fast */ 
}

static uint16 dst_chn_active = NO_CHN;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_switch_off( void )
{
    dsp_router_connect( dst_chn_active, dsp_router_get_def_src( dst_chn_active ));
    gp_dtmf_gen->StateVar1.Out = 0xffff;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_trigger( void )
{
    uint16 len;
    uint8 *p_data;

    if (( gp_dtmf_gen->StateVar1.Out ) != 0xffff )  /* is still running */ 
        return ;
    p_data = Queue_GetElement( &g_dtmf_keys_queue, &len, 0 );
    if ( p_data )
    {  /* none */ 
        dst_chn_active = p_data[1] & ~0x80; 
        dsp_router_connect( dst_chn_active, CHN_DTMF_GEN );
        /* mirror bit set -> switch tone to ADPCM */ 
        if ( p_data[1] & 0x80 )
            dsp_router_dtmf_echo_onoff( dsp_router_get_def_src( dst_chn_active ), _ON_ );
        dsp_dtmf_gen_set_key( p_data[0] );
        Queue_DeQueue( &g_dtmf_keys_queue );
        gp_dtmf_gen->StateVar1.Out = 0;
        dtmf_activate_subr( );
    }
    else
        dtmf_deactivate_subr( );
}
/*-------------------------------------------------------------------------------------*\
 * Timer1 ist 0 geworden, Ton fertig gesendet
\*-------------------------------------------------------------------------------------*/
void dsp_dtmf_int_handler( void )
{
    if ( dst_chn_active == NO_CHN )  /* darf nicht vorkommen */ 
    {
        ERROR_ASSERT( 0 );
        return ;
    }
    dsp_router_dtmf_echo_onoff( dsp_router_get_def_src( dst_chn_active ), _OFF_ );
    dsp_dtmf_gen_set_key( DTMF_NONE );     /* ausschalten */ 
    dtmf_deactivate_subr( );
    StartTimer( PCM_DTMF_TIMER, 10 );
    return ;
}

#endif

typedef struct 
{
    uint16 chn;
#ifdef SC14434
    uint16 addr_output;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    uint16 *addr_output;
#endif
    uint16 src_default;
    uint16 div;            /* bitrate adoption, divider */ 
} chn_set_t;

#pragma diag_suppress=Pe767

const chn_set_t chn_set[] = 
{
#if defined(SC14434)
    { CHN_ADPCM_0,     CR16_ADPCM_REG_PTR( 0 ),             CHN_ZERO    },
    { CHN_ADPCM_1,     CR16_ADPCM_REG_PTR( 1 ),             CHN_PCM_1   },
    { CHN_ADPCM_2,     CR16_ADPCM_REG_PTR( 2 ),             CHN_PCM_2   },
    { CHN_ADPCM_3,     CR16_ADPCM_REG_PTR( 3 ),             CHN_PCM_3   },
    { CHN_PCM_1,       CR16_PCM_REG_PTR( 1 ),               CHN_ADPCM_1 },
    { CHN_PCM_2,       CR16_PCM_REG_PTR( 2 ),               CHN_ADPCM_2 },
    { CHN_PCM_3,       CR16_PCM_REG_PTR( 3 ),               CHN_ADPCM_3 },
#if defined(CATIQ)
    { CHN_WIDEBAND_0,  ( uint16 )(&dsp_wdb_buf_tx_0.buf.Output),    NO_CHN },
    { CHN_WIDEBAND_1,  ( uint16 )(&dsp_wdb_buf_tx_1.buf.Output),    NO_CHN },
    { CHN_WIDEBAND_2,  ( uint16 )(&dsp_wdb_buf_tx_2.buf.Output),    NO_CHN },
#endif

    { CHN_TRASH,       ( uint16 )( &dsp_trash.value ),                    NO_CHN },
#if defined(USE_DTMF_GEN)
    { CHN_DTMF_GEN,    ( uint16 )( &dsp_dtmf_gen_0.ToneGen.ToneOut ),     NO_CHN },
#endif
    { CHN_ZERO,        ( uint16 )( &dsp_zero.value ),                     NO_CHN },
    { CHN_PLUS_ONE,    ( uint16 )( &dsp_plus_one.value ),                 NO_CHN },
    { CHN_MINUS_ONE,   ( uint16 )( &dsp_minus_one.value ),                NO_CHN },
#if defined(USE_TEST_TONE)
    { CHN_TEST_TONE,   ( uint16 )( &DspTestTone.buf.Output ),             NO_CHN },
#if !defined(AVM_STUB_DEBUG)
    { CHN_TEST_TONE_WDB,   ( uint16 )( &DspTestToneWdb.buf.Output ),             NO_CHN },
#endif
#endif
    { CHN_UNI_SILENCE, ( uint16 )( &dsp_uni_silence.value ),              NO_CHN },
    { NO_CHN,          ( uint16 )(( __data16 void * ) 0 ),              NO_CHN }

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    { CHN_ADPCM_0,     (uint16 * )( &dsp_uni_silence.value ),           CHN_ZERO    },
    { CHN_ADPCM_1,     (uint16 * )( &dsp_adpcm_decoder_0.g_out1 ),      CHN_PCM_1   },
    { CHN_ADPCM_2,     (uint16 * )( &dsp_adpcm_decoder_1.g_out1 ),      CHN_PCM_2   },
    { CHN_ADPCM_3,     (uint16 * )( &dsp_adpcm_decoder_2.g_out1 ),      CHN_PCM_3   },
    { CHN_PCM_1,       (uint16 * )( DSP_PCM_REG_ADDR_IN( 1 )),          CHN_ADPCM_1 }, /* Korrektur wegen get_addr_output(  ) */ 
    { CHN_PCM_2,       (uint16 * )( DSP_PCM_REG_ADDR_IN( 2 )),          CHN_ADPCM_2 },
    { CHN_PCM_3,       (uint16 * )( DSP_PCM_REG_ADDR_IN( 3 )),          CHN_ADPCM_3 },
#if defined(CATIQ)
    { CHN_WIDEBAND_0,  ( uint16 * )( &dsp_wdb_buf_tx_0.buf.Output ),    NO_CHN },
    { CHN_WIDEBAND_1,  ( uint16 * )( &dsp_wdb_buf_tx_1.buf.Output ),    NO_CHN },
    { CHN_WIDEBAND_2,  ( uint16 * )( &dsp_wdb_buf_tx_2.buf.Output ),    NO_CHN },
#endif

    { CHN_TRASH,       ( uint16 * )( &dsp_trash.value ),                    NO_CHN },
#if defined(USE_DTMF_GEN)
    { CHN_DTMF_GEN,    ( uint16 * )( &dsp_dtmf_gen_0.ToneGen.ToneOut ),     NO_CHN },
#endif
    { CHN_ZERO,        ( uint16 * )( &dsp_zero.value ),                     NO_CHN },
    { CHN_PLUS_ONE,    ( uint16 * )( &dsp_plus_one.value ),                 NO_CHN },
    { CHN_MINUS_ONE,   ( uint16 * )( &dsp_minus_one.value ),                NO_CHN },
#if defined(USE_TEST_TONE)
    { CHN_TEST_TONE,   ( uint16 * )( &DspTestTone.buf.Output ),             NO_CHN },
#if !defined(AVM_STUB_DEBUG)
    { CHN_TEST_TONE_WDB,   ( uint16 * )( &DspTestToneWdb.buf.Output ),             NO_CHN },
#endif
#endif
    { CHN_UNI_SILENCE, ( uint16 * )( &dsp_uni_silence.value ),              NO_CHN },

    { NO_CHN,          ( uint16 * )(( __data16 void * ) 0 ),              NO_CHN }
#endif /* defined(SC14488) */ 


};
#pragma diag_default=Pe767

/*-------------------------------------------------------------------------------------*\
 * all blocks which have an output  
\*-------------------------------------------------------------------------------------*/
static uint16 get_addr_output( chn )
{
    uint16 i;
    for ( i=0; i<sizeof( chn_set )/sizeof( chn_set_t ); i++ )
    {
        if ( chn_set[i].chn == chn )
        {
#ifdef SC14434
            return dsp_get_pointer(( uint16 * ) chn_set[i].addr_output, &dsp_router_copy.copy );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
            if ( chn >= CHN_PCM_1 && chn <= CHN_PCM_3 )
            {
                return ( uint16 )( chn_set[i].addr_output );
            }
            else 
            {
                return ( uint16 )( chn_set[i].addr_output - ( unsigned short * ) DSP_SRAM_BASE );
            }
#endif
        }
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * default source channels for all destinations
\*-------------------------------------------------------------------------------------*/
uint16 dsp_router_get_def_src( uint16 dst_chn )
{
    uint16 i;
    for ( i=0; i<sizeof( chn_set )/sizeof( chn_set_t ); i++ )
    {
        if ( chn_set[i].chn == dst_chn )
            return chn_set[i].src_default;
    }
    return NO_CHN;
}
#if defined(CATIQ)
/*-------------------------------------------------------------------------------------*\
 * Wideband: kopieren der Daten aus/zum DIP-Buffer zum/von PCM-Register ein-/ausschalten
 * --> CBUFFER.mode wird verwendet 
\*-------------------------------------------------------------------------------------*/
static void dsp_wdb_onoff( uint8 chn, pcm_dir_t dir, uint8 onoff  )
{
    wdb_mode_t mode;

    if ( ! ( chn >= CHN_WIDEBAND_0 && chn <= CHN_WIDEBAND_2 ))
        return ;
#ifdef STUB_DEBUG_DSP
    PRINTF( "{dsp_wdb_onoff} %u %s %s\n", chn-CHN_WIDEBAND_0, 
            dir == TO_PCM ? "TO_PCM" : "FROM_PCM", 
            onoff == 0 ? "OFF" : "ON" );
#endif
    mode = onoff == 0 ? WDB_MODE_OFF :
        dir == TO_PCM ? WDB_MODE_READ : WDB_MODE_WRITE ;
    wdb_ctrls[chn - CHN_WIDEBAND_0].p_buf[dir]->buf.Mode = mode;
}
#endif

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
static volatile uint16 * p_dsp_adpcm_encoder;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dsp_adpcm_onoff( uint8 chn, uint8 onoff )
{
    uint16 opcode = 0xBC00 + 2*4 + 1 - 2; /*  off --> JADR 6 - 2 */ 

    if ( onoff )
        opcode = DSP_OPCODE_NOP; 

#ifdef STUB_DEBUG_DSP
    PRINTF( "{dsp_adpcm_onoff} %u %u\n", chn, onoff );
#endif
    switch ( chn )
    {
        case CHN_ADPCM_1: 
            p_dsp_adpcm_encoder = &_dsp_adpcm_encoder_0;
            *p_dsp_adpcm_encoder = opcode;
            break;
        case CHN_ADPCM_2: 
            p_dsp_adpcm_encoder = &_dsp_adpcm_encoder_1;
            *p_dsp_adpcm_encoder = opcode;
            break;
        case CHN_ADPCM_3: 
            p_dsp_adpcm_encoder = &_dsp_adpcm_encoder_2;
            *p_dsp_adpcm_encoder = opcode;
            break;
    }
}
#endif


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(SC14441)
void dsp_router_init( void ) @ "LOWLEVELINIT_DSP"
#else
void dsp_router_init( void ) @ "LOWLEVELINIT"
#endif
{
#if defined(SC14434)
    /* NOTE!: Reihenfolge muss für dst und src identisch sein */ 
    /* setup the copy pointer list: dst to copy the src pointer contents to  */ 
    dsp_router_copy.dst_list[CHN_ADPCM_0]   = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 0 ), &dsp_router_copy.copy );
#if defined(USE_LEC)
    dsp_router_copy.dst_list[CHN_ADPCM_1]   = dsp_get_pointer( &dsp_line_ec_0.rx_in, &dsp_router_copy.copy );     
    dsp_router_copy.dst_list[CHN_ADPCM_2]   = dsp_get_pointer( &dsp_line_ec_1.rx_in, &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_ADPCM_3]   = dsp_get_pointer( &dsp_line_ec_2.rx_in, &dsp_router_copy.copy );
#else
    dsp_router_copy.dst_list[CHN_ADPCM_1]   = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 1 ), &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_ADPCM_2]   = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 2 ), &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_ADPCM_3]   = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 3 ), &dsp_router_copy.copy );
#endif

    dsp_router_copy.dst_list[CHN_PCM_1]     = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 1 ), &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_PCM_2]     = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 2 ), &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_PCM_3]     = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 3 ), &dsp_router_copy.copy );

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    /* NOTE!: Reihenfolge muss für dst und src identisch sein */ 
    /* setup the copy pointer list: dst to copy the src pointer contents to  */ 
    dsp_router_copy.dst_list[CHN_ADPCM_0]   = DSP_DATA_ADDR( &dsp_trash.value ); /* FIXME */ 
#if defined(USE_LEC)
    dsp_router_copy.dst_list[CHN_ADPCM_1]   = dsp_get_pointer( &dsp_line_ec_0.rx_in, &dsp_router_copy.copy );   /* hardcoded connected to ADPCM */ 
    dsp_router_copy.dst_list[CHN_ADPCM_2]   = dsp_get_pointer( &dsp_line_ec_1.rx_in, &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_ADPCM_3]   = dsp_get_pointer( &dsp_line_ec_2.rx_in, &dsp_router_copy.copy );
#else 
    dsp_router_copy.dst_list[CHN_ADPCM_1]   = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_0 );
    dsp_router_copy.dst_list[CHN_ADPCM_2]   = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_1 );
    dsp_router_copy.dst_list[CHN_ADPCM_3]   = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_2 );
#endif

    dsp_router_copy.dst_list[CHN_PCM_1]     = DSP_PCM_REG_ADDR_OUT( 1 );
    dsp_router_copy.dst_list[CHN_PCM_2]     = DSP_PCM_REG_ADDR_OUT( 2 );
    dsp_router_copy.dst_list[CHN_PCM_3]     = DSP_PCM_REG_ADDR_OUT( 3 );

#endif

#if defined(CATIQ)
    dsp_router_copy.src_list[CHN_WIDEBAND_0] = dsp_get_pointer( &dsp_uni_silence.value, &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_WIDEBAND_0] = 
        dsp_get_pointer( &( wdb_ctrls[0].p_buf[FROM_PCM]->input ), &dsp_router_copy.copy );  /* where to place data from PCM */ 

    dsp_router_copy.src_list[CHN_WIDEBAND_1] = dsp_get_pointer( &dsp_uni_silence.value, &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_WIDEBAND_1] = 
        dsp_get_pointer( &( wdb_ctrls[1].p_buf[FROM_PCM]->input ), &dsp_router_copy.copy );  /* where to place data from PCM */ 

    dsp_router_copy.src_list[CHN_WIDEBAND_2] = dsp_get_pointer( &dsp_uni_silence.value, &dsp_router_copy.copy );
    dsp_router_copy.dst_list[CHN_WIDEBAND_2] = 
        dsp_get_pointer( &( wdb_ctrls[2].p_buf[FROM_PCM]->input ), &dsp_router_copy.copy );  /* where to place data from PCM */ 
#endif

    dsp_router_copy.dst_list[CHN_TRASH]    = dsp_get_pointer( &dsp_trash.value, &dsp_router_copy.copy );
    dsp_router_copy.src_list[CHN_TRASH]    = dsp_get_pointer( &dsp_zero.value, &dsp_router_copy.copy );

    /* connect  pointer lists to copy routine */ 
    dsp_router_copy.copy.SrcBeginAddress    = dsp_get_pointer( &dsp_router_copy.src_list[0], &dsp_router_copy.copy );
    dsp_router_copy.copy.SrcEndAddress      = dsp_get_pointer( &dsp_router_copy.src_list[N_RECEIVABLE_CHNS-1], &dsp_router_copy.copy );
    dsp_router_copy.copy.DstBeginAddress    = dsp_get_pointer( &dsp_router_copy.dst_list[0], &dsp_router_copy.copy );

    dsp_router_connect( CHN_ADPCM_0, CHN_ZERO );  
    dsp_router_connect( CHN_ADPCM_1, CHN_ZERO );  
    dsp_router_connect( CHN_ADPCM_2, CHN_ZERO );
    dsp_router_connect( CHN_ADPCM_3, CHN_ZERO );  

    dsp_router_connect( CHN_PCM_1, CHN_UNI_SILENCE );  
    dsp_router_connect( CHN_PCM_2, CHN_UNI_SILENCE );  
    dsp_router_connect( CHN_PCM_3, CHN_UNI_SILENCE );  

#ifdef ADPCM_STUB_LOOP
    dsp_router_connect( CHN_ADPCM_1, CHN_PCM_1 );  
    dsp_router_connect( CHN_PCM_1, CHN_ADPCM_1 );  
    dsp_router_connect( CHN_ADPCM_2, CHN_PCM_2 );  
    dsp_router_connect( CHN_PCM_2, CHN_ADPCM_2 );  
    dsp_router_connect( CHN_ADPCM_3, CHN_PCM_3 );  
    dsp_router_connect( CHN_PCM_3, CHN_ADPCM_3 );  
#endif
#ifdef WDB_LOOP
    dsp_router_connect( CHN_WIDEBAND_0, CHN_PCM_1 );  
    dsp_router_connect( CHN_PCM_1, CHN_WIDEBAND_0 );  
    /* dsp_adpcm_onoff( CHN_WIDEBAND_0, 1 ); */
#endif

}

/*-------------------------------------------------------------------------------------*\
 * writes offset pointer src_chn_addr in src_list for dst_chn
\*-------------------------------------------------------------------------------------*/
static void dsp_router_set_src_addr( uint8 dst_chn, uint16 src_chn_addr )
{
   if ( 0 == src_chn_addr ) 
       src_chn_addr = dsp_get_pointer( &dsp_zero.value, &dsp_router_copy.copy );
   dsp_router_copy.src_list[dst_chn] = src_chn_addr; 
}
/*-------------------------------------------------------------------------------------*\
 * writes offset pointer for src_chn in src_list for dst_chn
 * returns currently connected src_chn for dst_chn
\*-------------------------------------------------------------------------------------*/
uint16 dsp_router_connect( uint8 dst_chn, uint8 src_chn )
{
    uint16 addr_output, old_src; 

#ifdef STUB_DEBUG_DSP
    PRINTF( "{%s} %d <- %d\n", "dsp_router_connect", dst_chn, src_chn );
#endif
    if ( dst_chn > N_RECEIVABLE_CHNS )
    {
        ERROR_ASSERT( 0 );
        return CHN_ZERO;
    }
    if ( src_chn > N_CHNS )
    {
        ERROR_ASSERT( 0 );
        return CHN_ZERO;
    }
    addr_output = get_addr_output( src_chn );
    ERROR_ASSERT( 0 != addr_output );
    if ( 0 == addr_output ) return 0;
    old_src = dsp_router_copy.src_list[dst_chn];
    dsp_router_set_src_addr( dst_chn, addr_output );
    return old_src;
}
#if defined(USE_DTMF_GEN)
/*-------------------------------------------------------------------------------------*\
 * its always connected -> switch att. on this path on/off
 * switch rx path off during dtmf on
\*-------------------------------------------------------------------------------------*/
void dsp_router_dtmf_echo_onoff( uint16 adpcm_chn, uint16 onoff )
{
    uint16 att_dtmf, att_rx;

    att_dtmf = onoff == _OFF_ ? DTMF_BACK_ATT_OFF : DTMF_BACK_ATT_ON;
    att_rx = onoff == _OFF_ ? NO_ATT : TG_ATT_MAX;
    
    if ( adpcm_chn == CHN_ADPCM_0 )
    {
        dsp_adpcm_summ_0.Att1 = att_rx; 
        dsp_dtmf_echo_0       = att_dtmf;
    }
    else if ( adpcm_chn == CHN_ADPCM_1 )
    {
        dsp_adpcm_summ_1.Att1 = att_rx; 
        dsp_dtmf_echo_1       = att_dtmf;
    }
    else if ( adpcm_chn == CHN_ADPCM_2 )
    {
        dsp_adpcm_summ_2.Att1 = att_rx; 
        dsp_dtmf_echo_2       = att_dtmf;
    }
    else if ( adpcm_chn == CHN_ADPCM_3 )
    {
        dsp_adpcm_summ_3.Att1 = att_rx; 
        dsp_dtmf_echo_3       = att_dtmf;
    }
    else 
    {
        ERROR_ASSERT( 0 );
    }
}
#endif

#if defined(USE_LEC)
/*-------------------------------------------------------------------------------------*\
 * Line Echo Canceler Modul
\*-------------------------------------------------------------------------------------*/
static void dsp_init_line_ec( volatile dsp_line_ec_t * p_line_ec ) @ "LOWLEVELINIT"
{
  p_line_ec->OR.IN1 = dsp_get_pointer( &dsp_zero.value, &p_line_ec->OR );
  p_line_ec->OR.IN2 = dsp_get_pointer( &dsp_zero.value, &p_line_ec->OR );

  p_line_ec->delay_line.incr.IN = dsp_get_pointer( &p_line_ec->OR.OUT, &p_line_ec->delay_line.incr );

  p_line_ec->delay_line.buffer.Mode         = BUFF_MODE_NONE;
  p_line_ec->delay_line.buffer.Input        = dsp_get_pointer( &p_line_ec->delay_line.incr.OUT, &p_line_ec->delay_line.buffer );
#ifdef SC14434
  p_line_ec->delay_line.buffer.Outputptr    = BUFF_DEFAULT_OUT_PTR;
  p_line_ec->delay_line.buffer.BufferOffset = BUFF_TAPS_OFFSET;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  p_line_ec->delay_line.buffer.Outputptr    = DSP_DATA_ADDR( &p_line_ec->delay_line.buffer.Output );
  p_line_ec->delay_line.buffer.BufferOffset = DSP_DATA_ADDR( p_line_ec->delay_line.buffer.Taps );
#endif
  p_line_ec->delay_line.buffer.BufferSize   = BUFF_TOTAL_SIZE;         
  p_line_ec->delay_line.buffer.Writeptr = BUFF_TOTAL_SIZE - 1; 
  p_line_ec->delay_line.buffer.Readptr = 0;
  p_line_ec->delay_line.buffer.IRQSize      = BUFF_IRQ_SIZE_NONE;      
  p_line_ec->delay_line.buffer.Output       = DSP_ZERO_VALUE;         
  memset(( void * ) p_line_ec->delay_line.buffer.Taps, 0, BUFF_TOTAL_SIZE * 2 );

  p_line_ec->pwr_det_rx.Pin                 = dsp_get_pointer (&p_line_ec->lec.Ecrxout, &p_line_ec->pwr_det_rx);
  p_line_ec->pwr_det_rx.Pfall               = VAD_TIME___4_ms;
  p_line_ec->pwr_det_rx.Prise               = VAD_TIME__30_ms;

  p_line_ec->pwr_det_tx.Pin                 = dsp_get_pointer( &p_line_ec->delay_line.buffer.Output, &p_line_ec->pwr_det_tx );
  p_line_ec->pwr_det_tx.Pfall               = VAD_TIME___4_ms;
  p_line_ec->pwr_det_tx.Prise               = VAD_TIME__30_ms;

  p_line_ec->lec.Pecrxin                    = dsp_get_pointer( &p_line_ec->pwr_det_rx.Pout, &p_line_ec->lec );
  p_line_ec->lec.Pectxin                    = dsp_get_pointer( &p_line_ec->pwr_det_tx.Pout, &p_line_ec->lec );

  p_line_ec->lec.Ecrxin                     = dsp_get_pointer( &p_line_ec->rx_in, &p_line_ec->lec );

  p_line_ec->lec.Ectxin                     = dsp_get_pointer( &p_line_ec->delay_line.buffer.Output, &p_line_ec->lec );
  p_line_ec->lec.ECgains                    = (LEC_REPLICA_GAIN__0dB | LEC_OUTPUT_GAIN__0dB);
  p_line_ec->lec.ECnrtaps                   = LEC_NUMOF_TAPS; 
  p_line_ec->lec.ecatt                      = DSP_PLUS_ONE;   
  p_line_ec->lec.ECc1                       = 0x00a0;         
#if defined(SC14434)
  p_line_ec->lec.ECcilocation               = 0x0016;
  p_line_ec->lec.ECtrilocation              = 0x0036;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
  p_line_ec->lec.ECcilocation               = DSP_DATA_ADDR( &p_line_ec->lec.ECcibfr[0] ); 
  p_line_ec->lec.ECtrilocation              = DSP_DATA_ADDR( &p_line_ec->lec.ECtribfr[0] );
#endif
  p_line_ec->lec.ECratio0                   = 0x2000;         
  p_line_ec->lec.ECratio2                   = 0x4000;         
  p_line_ec->lec.EClvl1                     = 0x0083;         
  p_line_ec->lec.EClvl2                     = 0x099a;         
  p_line_ec->lec.EClvl3                     = 0x1333;         
  p_line_ec->lec.ECmu0                      = 0x148;         
  p_line_ec->lec.ECmu1                      = 0x2666;         
  p_line_ec->lec.ECmu2                      = 0xccd;          
  p_line_ec->lec.ECmu3                      = 0x21;           
  p_line_ec->lec.ECerr                      = DSP_ZERO_VALUE; 
  p_line_ec->lec.ECtristart                 = DSP_ZERO_VALUE; 
  p_line_ec->lec.Ecrxout                    = DSP_ZERO_VALUE; 
  memset(( void * ) p_line_ec->lec.ECcibfr, 0, LEC_NUMOF_TAPS );
  memset(( void * ) p_line_ec->lec.ECtribfr, 0, LEC_NUMOF_TAPS );
  
  /* setup buffer pointer and start */ 
  p_line_ec->delay_line.buffer.Mode = BUFF_MODE_RECORD | BUFF_MODE_PLAYBACK;

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
  p_line_ec->lec.ECgains                    = LEC_REPLICA_GAIN_MINF; /* ec off */ 
#endif

  return;
}
/*-------------------------------------------------------------------------------------*\
 * lec_no: 1 .. 3
\*-------------------------------------------------------------------------------------*/
void dsp_line_ec_onoff( uint16 lec_no, uint16 onoff )
{
    volatile dsp_line_ec_t * p_line_ec = NULL; 
    int n = 1; 
        
    if ( lec_no == 1 )
        p_line_ec = &dsp_line_ec_0;
    else if ( lec_no == 2 )
        p_line_ec = &dsp_line_ec_1;
    else if ( lec_no == 3 )
        p_line_ec = &dsp_line_ec_2;
    else if ( lec_no == 0xff )
    {
        p_line_ec = &dsp_line_ec_0;
        n = 3;
    }
    else 
        ERROR_ASSERT( 0 );

    while ( n-- )
    {
        if ( onoff == _OFF_ )
            p_line_ec->lec.ECgains |= LEC_REPLICA_GAIN_MINF;
        else
            p_line_ec->lec.ECgains |= LEC_REPLICA_GAIN__0dB;

        if ( n ) 
        {
            if ( p_line_ec == &dsp_line_ec_0 )
                p_line_ec = &dsp_line_ec_1;
            else if ( p_line_ec == &dsp_line_ec_1 )
                p_line_ec = &dsp_line_ec_2;
            if ( p_line_ec == &dsp_line_ec_2 )
                p_line_ec = &dsp_line_ec_0;
        }
    }
}
#endif

#define AUDIO_BUFFER_PCM_MASK   0x07

#ifndef ANALYZER_MODE_FEATURE
extern const uint16 bDataRxAddress[7];
#endif
#ifdef ANALYZER_MODE_FEATURE
extern const uint16 bDataRxAddress[13];
#endif
extern const uint16 bDataTxAddress[13];

#if defined(SC14488) || defined(SC14480)
static volatile uint16 * p_dsp_adpcm_encoder_0;
static volatile uint16 * p_dsp_adpcm_encoder_1;
static volatile uint16 * p_dsp_adpcm_encoder_2;

void dsp_conn_states( void)
{
    p_dsp_adpcm_encoder_0 = &_dsp_adpcm_encoder_0;
    p_dsp_adpcm_encoder_1 = &_dsp_adpcm_encoder_1;
    p_dsp_adpcm_encoder_2 = &_dsp_adpcm_encoder_2;
    
    PRINTF( "dsp pcm cpy 1:%d,%d,%d; 2:%d,%d,%d; 3:%d,%d,%d\n",
            wdb_ctrls[0].p_buf[FROM_PCM]->buf.Mode,
            wdb_ctrls[0].p_buf[TO_PCM]->buf.Mode,
            *p_dsp_adpcm_encoder_0,
            wdb_ctrls[1].p_buf[FROM_PCM]->buf.Mode,
            wdb_ctrls[1].p_buf[TO_PCM]->buf.Mode,
            *p_dsp_adpcm_encoder_1,
            wdb_ctrls[2].p_buf[FROM_PCM]->buf.Mode,
            wdb_ctrls[2].p_buf[TO_PCM]->buf.Mode,
            *p_dsp_adpcm_encoder_2);
}
#endif

/*-------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------- */
void dsp_conn_switch( pcm_switch_mode_t mode, uint8 pcm_slot, uint8 rxPayloadBuffer, uint8 txPayloadBuffer)
{
    uint8 chn_pcm, chn_pcm_src, chn_pcm_dst;

#ifdef STUB_DEBUG_DSP
    PRINTF( "{dsp_conn_switch} mode: %d, slot: %d\n", mode, pcm_slot );
#endif

    if ( pcm_slot > 3 || pcm_slot < 1 )
    {
        ERROR_ASSERT( 0 );
        return ;
    }

    if ( mode >= N_PCM_SWITCH_MODES ) 
    {
        ERROR_ASSERT( 0 );
        return ;
    }

// PRINTF( "pSlot %x, rxBuffer %x:%x,  txBuffer %x:%x\n", pcm_slot, rxPayloadBuffer, bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK], txPayloadBuffer, bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK]);

    // set shared memory addresses to work on
    if ( rxPayloadBuffer)
    {
#ifdef SC14434
        wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->dip_buf_offs = bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK];
        wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.BufferOffs = dsp_get_pointer(( const volatile uint16 * ) ( DRAM_BASE + wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->dip_buf_offs ), &(wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf));
#elif defined( SC14480) || defined(SC14488) || defined(SC14441)
#ifdef CATIQ
        wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->dip_buf_offs = bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
        wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.BufferOffs = wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->dip_buf_offs;
#endif
        switch ( pcm_slot)
        {
            case 1 :
                dsp_adpcm_decoder_0.b_buf_start = bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_decoder_0.b_buf_end = ( bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_decoder_0.b_buf_ptr = dsp_adpcm_decoder_0.b_buf_start;
                break;

            case 2 :
                dsp_adpcm_decoder_1.b_buf_start = bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_decoder_1.b_buf_end = ( bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_decoder_1.b_buf_ptr = dsp_adpcm_decoder_1.b_buf_start;
                break;

            case 3 :
                dsp_adpcm_decoder_2.b_buf_start = bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_decoder_2.b_buf_end = ( bDataRxAddress[rxPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_decoder_2.b_buf_ptr = dsp_adpcm_decoder_2.b_buf_start;
                break;
        }
#endif
#ifdef ANALYZER_MODE_FEATURE
        // full == 40 Byte DIP buffer ; long == 80 Byte DIP buffer
        if ( ( mode == SWITCH_FULL)
          || ( mode == SWITCH_RX_ONLY_FULL))
        {
            wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.BufferSize = WDB_BUF_SIZE_FULL;
            wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.IRQSize    = WDB_BUF_SIZE_FULL - 2;
        }
        else
        {
            wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.BufferSize = WDB_BUF_SIZE_LONG;
            wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.IRQSize    = WDB_BUF_SIZE_LONG - 2;
        }
#endif
    }
    if ( txPayloadBuffer)
    {
#ifdef SC14434
        wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->dip_buf_offs = bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK];
        wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.BufferOffs = dsp_get_pointer(( const volatile uint16 * ) ( DRAM_BASE + wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->dip_buf_offs ), &(wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf));
#elif defined( SC14480) || defined(SC14488) || defined(SC14441)
#ifdef CATIQ
        wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->dip_buf_offs = bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
        wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.BufferOffs = wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->dip_buf_offs;
#endif
        switch ( pcm_slot)
        {
            case 1 :
                dsp_adpcm_encoder_0.b_buf_start = bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_encoder_0.b_buf_end = ( bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_encoder_0.b_buf_ptr = dsp_adpcm_encoder_0.b_buf_start;
                break;
                
            case 2 :
                dsp_adpcm_encoder_1.b_buf_start = bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_encoder_1.b_buf_end = ( bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_encoder_1.b_buf_ptr = dsp_adpcm_encoder_1.b_buf_start;
                break;
                
            case 3 :
                dsp_adpcm_encoder_2.b_buf_start = bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1;
                dsp_adpcm_encoder_2.b_buf_end = ( bDataTxAddress[txPayloadBuffer & AUDIO_BUFFER_PCM_MASK] >> 1) + DIP_BUF_SIZE  - 1; 
                dsp_adpcm_encoder_2.b_buf_ptr = dsp_adpcm_encoder_2.b_buf_start;
                break;
        }
#endif
#ifdef ANALYZER_MODE_FEATURE
        // full == 40 Byte DIP buffer ; long == 80 Byte DIP buffer
        if ( ( mode == SWITCH_FULL)
          || ( mode == SWITCH_RX_ONLY_FULL))
        {
            wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.BufferSize = WDB_BUF_SIZE_FULL; 
            wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.IRQSize    = WDB_BUF_SIZE_FULL - 2;
        }
        else
        {
            wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.BufferSize = WDB_BUF_SIZE_LONG; 
            wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.IRQSize    = WDB_BUF_SIZE_LONG - 2;
        }
#endif
    }

#ifdef ANALYZER_MODE_FEATURE
    // full == 32kBit/s ; long == 64kBit/s
    if ( ( mode == SWITCH_FULL)
      || ( mode == SWITCH_RX_ONLY_FULL))
        dsp_wdb_toggler.data[pcm_slot+5]  = 0x8000;
    else
        dsp_wdb_toggler.data[pcm_slot+5]  = 0x0000;
#endif

    chn_pcm = pcm_slot == 1 ? CHN_PCM_1 :
              pcm_slot == 2 ? CHN_PCM_2 : CHN_PCM_3;

    switch ( mode )
    {
        case SWITCH_RX_ONLY_ADPCM:
#ifdef STUB_DEBUG_DSP
            PRINTF( "SWITCH_RX_ONLY_ADPCM not supported\n" );
#endif
            break; 
        case SWITCH_ADPCM:
            if ( dsp_pcm_conn_table[pcm_slot] >= CHN_WIDEBAND_0 && dsp_pcm_conn_table[pcm_slot] <= CHN_WIDEBAND_2 )    
            {
                dsp_wdb_onoff( dsp_pcm_conn_table[pcm_slot], TO_PCM, 0 );
                dsp_wdb_onoff( dsp_pcm_conn_table[pcm_slot], FROM_PCM, 0 );
            }
            chn_pcm_src = pcm_slot == 1 ? CHN_ADPCM_1 : 
                          pcm_slot == 2 ? CHN_ADPCM_2 : 
                          pcm_slot == 3 ? CHN_ADPCM_3 : CHN_ZERO;
            chn_pcm_dst = chn_pcm_src; 
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
            dsp_adpcm_onoff( chn_pcm_src, 1 );
#endif
            break;
#if defined(CATIQ)
#ifndef ANALYZER_MODE_FEATURE
        case SWITCH_RX_ONLY_WIDEBAND:
        case SWITCH_WIDEBAND:
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
            if ( dsp_pcm_conn_table[pcm_slot] >= CHN_ADPCM_0 && dsp_pcm_conn_table[pcm_slot] <= CHN_ADPCM_2 )    
                dsp_adpcm_onoff( dsp_pcm_conn_table[pcm_slot], 0 );
#endif
            chn_pcm_src = pcm_slot == 1 ? CHN_WIDEBAND_0 : 
                          pcm_slot == 2 ? CHN_WIDEBAND_1 : 
                          pcm_slot == 3 ? CHN_WIDEBAND_2 : CHN_ZERO;
            dsp_wdb_onoff( chn_pcm_src, TO_PCM, 1 );
            dsp_wdb_onoff( chn_pcm_src, FROM_PCM, mode == SWITCH_RX_ONLY_WIDEBAND ? 0 : 1 );
            chn_pcm_dst = mode == SWITCH_WIDEBAND ? chn_pcm_src : CHN_TRASH; 
            break;
#endif
#ifdef ANALYZER_MODE_FEATURE
        case SWITCH_RX_ONLY_FULL :
        case SWITCH_FULL :
        case SWITCH_RX_ONLY_WIDEBAND:
        case SWITCH_WIDEBAND:
            chn_pcm_src = pcm_slot == 1 ? CHN_WIDEBAND_0 : 
                          pcm_slot == 2 ? CHN_WIDEBAND_1 : 
                          pcm_slot == 3 ? CHN_WIDEBAND_2 : CHN_ZERO;
            dsp_wdb_onoff( chn_pcm_src, TO_PCM, 1 );
            dsp_wdb_onoff( chn_pcm_src, FROM_PCM, ( ( mode == SWITCH_RX_ONLY_WIDEBAND) || ( mode == SWITCH_RX_ONLY_FULL)) ? 0 : 1 );
            chn_pcm_dst = ( ( mode == SWITCH_WIDEBAND) || ( mode == SWITCH_FULL)) ? chn_pcm_src : CHN_TRASH; 
            break;
#endif
#endif
        case SWITCH_MUTE:
        default:
        case SWITCH_OFF:
            chn_pcm_src = CHN_UNI_SILENCE;
            chn_pcm_dst = CHN_TRASH;
#if defined(CATIQ)
            {
                uint8 clear_chn_pcm_src = pcm_slot == 1 ? CHN_WIDEBAND_0 : 
                                          pcm_slot == 2 ? CHN_WIDEBAND_1 : 
                                          pcm_slot == 3 ? CHN_WIDEBAND_2 : CHN_ZERO;

                dsp_wdb_onoff( clear_chn_pcm_src, TO_PCM, 0 );
                dsp_wdb_onoff( clear_chn_pcm_src, FROM_PCM, 0 );
            }
#endif
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
            dsp_adpcm_onoff( pcm_slot == 1 ? CHN_ADPCM_1 : 
                             pcm_slot == 2 ? CHN_ADPCM_2 : 
                             pcm_slot == 3 ? CHN_ADPCM_3 : CHN_ZERO, 0 );
#endif
            break;
    }
    /* --> PCM */ 
    dsp_router_connect( chn_pcm, chn_pcm_src );
    dsp_router_connect( chn_pcm_dst, chn_pcm );
    dsp_pcm_conn_table[pcm_slot] = chn_pcm_src;
}
#if defined(CATIQ)
/*-------------------------------------------------------------------------------------*\
 * emfpangene Daten vom DIP zum PCM
\*-------------------------------------------------------------------------------------*/
void dsp_conn_buf_rx_ready( uint8 pcm_slot )
{
#if defined(AVM_STUB_DEBUG)
    ERROR_ASSERT( pcm_slot > 0 && pcm_slot < 3 );
#endif
    wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.ReadPtr = 0;

}
#endif
/*--- #define  RX_SYNC_OFFS 0 ---*/ 
/*--- #define  TX_SYNC_OFFS 10 ---*/
#define  RX_SYNC_OFFS 10 
#define  TX_SYNC_OFFS 0

/*-------------------------------------------------------------------------------------*\
 * PCM -> DIP
\*-------------------------------------------------------------------------------------*/
void dsp_conn_buf_tx_ready( uint8 pcm_slot, uint16 offset)
{
#ifndef NDEBUG
    ERROR_ASSERT( pcm_slot > 0 && pcm_slot < 4 );
#endif
#ifdef SC14434
    wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.WritePtr = (TX_SYNC_OFFS << 1) + offset;
    wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.ReadPtr = (RX_SYNC_OFFS << 1) + offset;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
#if defined(CATIQ)
    if ( dsp_pcm_conn_table[pcm_slot] >= CHN_WIDEBAND_0 && dsp_pcm_conn_table[pcm_slot] <= CHN_WIDEBAND_2 )
    {
#if !defined(NDEBUG)
        wdb_sync_debug[pcm_slot-1].cnt++;
        wdb_sync_debug[pcm_slot-1].read = wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.ReadPtr;
        wdb_sync_debug[pcm_slot-1].write = wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.WritePtr;
#endif

        wdb_ctrls[pcm_slot-1].p_buf[TO_PCM]->buf.ReadPtr = RX_SYNC_OFFS << 1;
        wdb_ctrls[pcm_slot-1].p_buf[FROM_PCM]->buf.WritePtr = TX_SYNC_OFFS << 1;
    }
    else
#endif 
    if ( dsp_pcm_conn_table[pcm_slot] >= CHN_ADPCM_1 && dsp_pcm_conn_table[pcm_slot] <= CHN_ADPCM_3 )
    {
        if ( pcm_slot == 1 )
        {
            dsp_adpcm_encoder_0.b_buf_ptr = dsp_adpcm_encoder_0.b_buf_start + TX_SYNC_OFFS + offset; 
            dsp_adpcm_decoder_0.b_buf_ptr = dsp_adpcm_decoder_0.b_buf_start + RX_SYNC_OFFS + offset; 
        }
        else if ( pcm_slot == 2 )
        {
            dsp_adpcm_encoder_1.b_buf_ptr = dsp_adpcm_encoder_1.b_buf_start + TX_SYNC_OFFS + offset; 
            dsp_adpcm_decoder_1.b_buf_ptr = dsp_adpcm_decoder_1.b_buf_start + RX_SYNC_OFFS + offset; 
        }
        else if ( pcm_slot == 3 )
        {
            dsp_adpcm_encoder_2.b_buf_ptr = dsp_adpcm_encoder_2.b_buf_start + TX_SYNC_OFFS + offset;
            dsp_adpcm_decoder_2.b_buf_ptr = dsp_adpcm_decoder_2.b_buf_start + RX_SYNC_OFFS + offset;
        }
        else 
            ASSERT( 0 );
    }
#endif
}
#if defined(CATIQ)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_wdb_init( void ) @ "LOWLEVELINIT"
{
    uint16 i;

    for ( i=0; i<N_PCM_SLOTS; i++ )
    {
        wdb_ctrls[i].p_buf[TO_PCM] = NULL;
        wdb_ctrls[i].p_buf[FROM_PCM] = NULL;
        wdb_ctrls[i].chn_id = CHN_WIDEBAND_0 + i;
        wdb_ctrls[i].chn_id_other = CHN_PCM_1 + i;
    }
    /* Zuordnung der DIP-Buffer zu den PCM-Slots */ 
    wdb_ctrls[0].p_buf[TO_PCM] = &dsp_wdb_buf_tx_0;
    wdb_ctrls[0].p_buf[FROM_PCM] = &dsp_wdb_buf_rx_0;
#ifdef SC14434
    wdb_ctrls[0].p_buf[TO_PCM]->dip_buf_offs   = FP_DECT_RX_DATA_BUFFER_1_OFS;
    wdb_ctrls[0].p_buf[FROM_PCM]->dip_buf_offs = FP_DECT_TX_DATA_BUFFER_1_OFS;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
#ifdef WDB_LOOP
    wdb_ctrls[0].p_buf[TO_PCM]->dip_buf_offs   = DIP_BUF_TX_1;
#else
    wdb_ctrls[0].p_buf[TO_PCM]->dip_buf_offs   = DIP_BUF_RX_1;
#endif
    wdb_ctrls[0].p_buf[FROM_PCM]->dip_buf_offs = DIP_BUF_TX_1;
#endif

    wdb_ctrls[1].p_buf[TO_PCM] = &dsp_wdb_buf_tx_1;
    wdb_ctrls[1].p_buf[FROM_PCM] = &dsp_wdb_buf_rx_1;
#ifdef SC14434
    wdb_ctrls[1].p_buf[TO_PCM]->dip_buf_offs   = FP_DECT_RX_DATA_BUFFER_2_OFS;
    wdb_ctrls[1].p_buf[FROM_PCM]->dip_buf_offs = FP_DECT_TX_DATA_BUFFER_2_OFS;
#elif defined( SC14480) || defined(SC14488) || defined(SC14441)
    wdb_ctrls[1].p_buf[TO_PCM]->dip_buf_offs   = DIP_BUF_RX_2;
    wdb_ctrls[1].p_buf[FROM_PCM]->dip_buf_offs = DIP_BUF_TX_2;
#endif
 
    wdb_ctrls[2].p_buf[TO_PCM] = &dsp_wdb_buf_tx_2;
    wdb_ctrls[2].p_buf[FROM_PCM] = &dsp_wdb_buf_rx_2;
#ifdef SC14434
    wdb_ctrls[2].p_buf[TO_PCM]->dip_buf_offs   = FP_DECT_RX_DATA_BUFFER_3_OFS;
    wdb_ctrls[2].p_buf[FROM_PCM]->dip_buf_offs = FP_DECT_TX_DATA_BUFFER_3_OFS;
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    wdb_ctrls[2].p_buf[TO_PCM]->dip_buf_offs   = DIP_BUF_RX_3;
    wdb_ctrls[2].p_buf[FROM_PCM]->dip_buf_offs = DIP_BUF_TX_3;
#endif

    /* Ausführen der Wideband-Buffer nur jedes 2. mal, in Output ist abwechselnd bit 15 1/0 */ 
#ifndef ANALYZER_MODE_FEATURE
    dsp_wdb_toggler.data[0] = 0x0000;  /* reihenfolge muss stimmen -> 0 -> tx/rx-buffer ausführen */ 
    dsp_wdb_toggler.data[1] = 0x8000;  
#endif
#ifdef ANALYZER_MODE_FEATURE
    dsp_wdb_toggler.data[0]  = 0x0000;
    dsp_wdb_toggler.data[1]  = 0x0000;  
    dsp_wdb_toggler.data[2]  = 0x0000;
    dsp_wdb_toggler.data[3]  = 0x8000;  
    dsp_wdb_toggler.data[4]  = 0x8000;
    dsp_wdb_toggler.data[5]  = 0x8000;  
    dsp_wdb_toggler.data[6]  = 0x0000;
    dsp_wdb_toggler.data[7]  = 0x0000;  
    dsp_wdb_toggler.data[8]  = 0x0000;
    dsp_wdb_toggler.data[9]  = 0x8000;  
    dsp_wdb_toggler.data[10] = 0x8000;
    dsp_wdb_toggler.data[11] = 0x8000;  
#endif
    dsp_wdb_toggler.buf.Mode = 0;        /* noch anhalten */ 
    dsp_wdb_toggler.buf.Input = 0;      
#ifdef SC14434
    dsp_wdb_toggler.buf.OutputPtr = 8;  
    dsp_wdb_toggler.buf.BufferOffs = sizeof( DspParamBufferType ) / 2; 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    dsp_wdb_toggler.buf.OutputPtr = DSP_DATA_ADDR( &dsp_wdb_toggler.buf.Output );  
    dsp_wdb_toggler.buf.BufferOffs = DSP_DATA_ADDR( &dsp_wdb_toggler.data[0] ); 
#endif
#ifndef ANALYZER_MODE_FEATURE
    dsp_wdb_toggler.buf.BufferSize = 2; 
#endif
#ifdef ANALYZER_MODE_FEATURE
    dsp_wdb_toggler.buf.BufferSize = 12; 
#endif
    dsp_wdb_toggler.buf.ReadPtr = 0;    
    dsp_wdb_toggler.buf.WritePtr = 0;   
    dsp_wdb_toggler.buf.IRQSize = dsp_wdb_toggler.buf.BufferSize;    /* niemals setzen */ 
    dsp_wdb_toggler.buf.Output = 0x7fff;     /* hierhin wird alternierend 0x8000 und 0x0000 kopiert, wenn bit 7 == 0 wird TX/RX-copy nicht ausgefuehrt */ 

    for ( i=0; i<N_PCM_SLOTS; i++ )
    {
        if ( wdb_ctrls[i].p_buf[TO_PCM] && wdb_ctrls[i].p_buf[FROM_PCM] )
        {
            /* kopiert Daten vom DIP zum PCM */ 
            wdb_ctrls[i].p_buf[TO_PCM]->buf.Mode = WDB_MODE_OFF;       
            wdb_ctrls[i].p_buf[TO_PCM]->buf.Input = 0;
            wdb_ctrls[i].p_buf[TO_PCM]->buf.BufferSize = WDB_BUF_SIZE_LONG;
#ifdef SC14434
            wdb_ctrls[i].p_buf[TO_PCM]->buf.OutputPtr = 8;               /* interface zum dsp_router */ 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
            wdb_ctrls[i].p_buf[TO_PCM]->buf.OutputPtr = DSP_DATA_ADDR( &wdb_ctrls[i].p_buf[TO_PCM]->buf.Output );
#endif
#ifdef SC14434
            wdb_ctrls[i].p_buf[TO_PCM]->buf.BufferOffs = dsp_get_pointer(( const volatile uint16 * ) ( DRAM_BASE + wdb_ctrls[i].p_buf[TO_PCM]->dip_buf_offs ), &(wdb_ctrls[i].p_buf[TO_PCM]->buf));
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
            wdb_ctrls[i].p_buf[TO_PCM]->buf.BufferOffs = wdb_ctrls[i].p_buf[TO_PCM]->dip_buf_offs;
#endif
            wdb_ctrls[i].p_buf[TO_PCM]->buf.ReadPtr = 0;
            wdb_ctrls[i].p_buf[TO_PCM]->buf.WritePtr = 0;   
            wdb_ctrls[i].p_buf[TO_PCM]->buf.IRQSize = WDB_BUF_SIZE_LONG - 2;            /* interrupt nur für Debug-Zwecke */ 
            
            /* kopiert Daten vom PCM zum DIP */ 
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.Mode = WDB_MODE_OFF;       
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.Input = dsp_get_pointer( &wdb_ctrls[i].p_buf[FROM_PCM]->input, &(wdb_ctrls[i].p_buf[FROM_PCM]->buf));
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.OutputPtr = 0xffff;
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.BufferSize = WDB_BUF_SIZE_LONG; 
#ifdef SC14434
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.BufferOffs = dsp_get_pointer(( const volatile uint16 * ) ( DRAM_BASE + wdb_ctrls[i].p_buf[FROM_PCM]->dip_buf_offs ), &(wdb_ctrls[i].p_buf[FROM_PCM]->buf));
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.BufferOffs = wdb_ctrls[i].p_buf[FROM_PCM]->dip_buf_offs;
#endif
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.ReadPtr = 0;    
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.WritePtr = 10;   
            wdb_ctrls[i].p_buf[FROM_PCM]->buf.IRQSize = WDB_BUF_SIZE_LONG - 2;            /* interrupt nur für Debug-Zwecke */ 
        }
    }
     /* starten ... */ 
    /* wdb_ctrls[0].p_buf[TO_PCM]->buf.Mode = WDB_MODE_READ;     */
    /* wdb_ctrls[0].p_buf[FROM_PCM]->buf.Mode = WDB_MODE_WRITE;        */
    /* wdb_ctrls[1].p_buf[TO_PCM]->buf.Mode = WDB_MODE_READ;     */
    /* wdb_ctrls[1].p_buf[FROM_PCM]->buf.Mode = WDB_MODE_WRITE;        */
    /* wdb_ctrls[2].p_buf[TO_PCM]->buf.Mode = WDB_MODE_READ;     */
    /* wdb_ctrls[2].p_buf[FROM_PCM]->buf.Mode = WDB_MODE_WRITE;        */
    dsp_wdb_toggler.buf.Mode = WDB_MODE_READ;    /* erst hier lauft die ganze Maschine los */ 
}

#if defined(DSP_WDB_FROM_PCM_INT_HANDLER)
/*-------------------------------------------------------------------------------------*\
 * einmal je Buffer (80 byte)
\*-------------------------------------------------------------------------------------*/
void dsp_wdb_from_pcm_int_handler( void )
{
    /* clear interrupt flag */ 
    wdb_ctrls[0].p_buf[FROM_PCM]->buf.Mode &= ~0x8000;
}
#endif
#if defined(DSP_WDB_TO_PCM_INT_HANDLER)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_wdb_to_pcm_int_handler( void )
{
    wdb_ctrls[0].p_buf[TO_PCM]->buf.Mode &= ~0x8000;
}
#endif
#endif
#if defined(USE_PCM_TEST)
/*-------------------------------------------------------------------------------------*\
 * loop schalten über PC
\*-------------------------------------------------------------------------------------*/
void dsp_wdb_loop( uint16 pcm_chn )
{
    uint16 slot = pcm_chn - 1;

#if defined(CATIQ)
#if defined(WDB_DEBUG)
    dsp_test( pcm_chn );
#else
    if ( pcm_chn != 0 )
    {
        dsp_router_connect( wdb_ctrls[slot].chn_id_other, wdb_ctrls[slot].chn_id_other );
        dsp_router_connect( wdb_ctrls[slot].chn_id, wdb_ctrls[slot].chn_id );
    }
    else
    {  /* alle aus */ 
        for ( slot=0; slot<N_PCM_SLOTS; slot++ )
        {
            if ( wdb_ctrls[slot].p_buf[TO_PCM] && wdb_ctrls[slot].p_buf[FROM_PCM] )
            {
                dsp_router_connect( wdb_ctrls[slot].chn_id, CHN_UNI_SILENCE );
                dsp_router_connect( wdb_ctrls[slot].chn_id_other, CHN_UNI_SILENCE );
            }
        }
    }
#endif
#endif
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(SC14441)
void dsp_init_alg( void ) @ "LOWLEVELINIT_DSP"
#else
void dsp_init_alg( void ) @ "LOWLEVELINIT"
#endif
{
    dsp_zero.value          = DSP_ZERO_VALUE;
    dsp_uni_silence.value   = DSP_UNI_SILENCE;
    dsp_plus_one.value      = DSP_PLUS_ONE;
    dsp_minus_one.value     = DSP_MINUS_ONE;

    dsp_pcm_rx_max_len      = PCM_BUF_SIZE - 2;   /*  */ 

    gp_pcm_tx_buf                        = &DspBufferTx0;
    gp_pcm_tx_buf->Buffer.Mode           = 0x0002;
    gp_pcm_tx_buf->Buffer.Input          = 0;
#if defined(SC14434)
    gp_pcm_tx_buf->Buffer.OutputPtr      = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 0 ), &DspBufferTx0.Buffer );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    gp_pcm_tx_buf->Buffer.OutputPtr      = DSP_PCM_REG_ADDR_OUT( 0 );
#endif
    gp_pcm_tx_buf->Buffer.BufferSize     = PCM_BUF_SIZE;
#if defined(SC14434)
    gp_pcm_tx_buf->Buffer.BufferOffs     = 9;      /* array behind this struct */ 

#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    gp_pcm_tx_buf->Buffer.BufferOffs     = CR16_TO_DSP_ADDR( &(gp_pcm_tx_buf->data[0]));      /* array behind this struct */ 
#endif
    gp_pcm_tx_buf->Buffer.ReadPtr        = 0;      /* ein Wort lesen */ 
    gp_pcm_tx_buf->Buffer.WritePtr       = 1;      /* nur wenn == 0 kann stub in Buffer schreiben */ 
    gp_pcm_tx_buf->Buffer.IRQSize        = 0;      
    gp_pcm_tx_buf->Buffer.Output         = 0xffff; /* not used */ 
    memset(( uint8 * ) &(gp_pcm_tx_buf->data[0]), 0xff, PCM_BUF_SIZE );   /* sent one idle word initially */ 

    DspBufferTx0Sub.In1 = dsp_get_pointer( &DspBufferTx0.Buffer.WritePtr, &DspBufferTx0Sub );
    DspBufferTx0Sub.In2 = dsp_get_pointer( &DspBufferTx0.Buffer.ReadPtr,  &DspBufferTx0Sub );
    DspBufferTx0Sub.Out1 = 0;  /* debugging */ 

    /***** RX *******/ 
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
#ifndef NO_PCM_DEBUG
#error NO_PCM_DEBUG
    DspBufferRxBufferOverrunCntr.Out     = 0;
    DspBufferRxBufferOverrunCntr.In      = dsp_get_pointer( &DspBufferRxBufferOverrunCntr.Out, &DspBufferRxBufferOverrunCntr );

    DspBufferRx0SetNotHandled.SrcBeginAddress   = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx0SetNotHandled );
    DspBufferRx0SetNotHandled.SrcEndAddress     = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx0SetNotHandled );
    DspBufferRx0SetNotHandled.DstBeginAddress   = dsp_get_pointer( &DspBufferRx0.Buffer.ReadPtr, &DspBufferRx0SetNotHandled ); 

    DspBufferRx1SetNotHandled.SrcBeginAddress   = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx1SetNotHandled );
    DspBufferRx1SetNotHandled.SrcEndAddress     = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx1SetNotHandled );
    DspBufferRx1SetNotHandled.DstBeginAddress   = dsp_get_pointer( &DspBufferRx1.Buffer.ReadPtr, &DspBufferRx1SetNotHandled ); 

    DspBufferRx2SetNotHandled.SrcBeginAddress   = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx2SetNotHandled );
    DspBufferRx2SetNotHandled.SrcEndAddress     = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx2SetNotHandled );
    DspBufferRx2SetNotHandled.DstBeginAddress   = dsp_get_pointer( &DspBufferRx2.Buffer.ReadPtr, &DspBufferRx2SetNotHandled ); 

    DspBufferRx3SetNotHandled.SrcBeginAddress   = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx3SetNotHandled );
    DspBufferRx3SetNotHandled.SrcEndAddress     = dsp_get_pointer( &dsp_minus_one.value, &DspBufferRx3SetNotHandled );
    DspBufferRx3SetNotHandled.DstBeginAddress   = dsp_get_pointer( &DspBufferRx3.Buffer.ReadPtr, &DspBufferRx3SetNotHandled ); 
#endif
#endif
    /* Rx0 START */ 
    DspBufferRx0.Buffer.Mode           = 0x0001;     /* record buffer */ 
#if defined(SC14434)
    DspBufferRx0.Buffer.Input          = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 0 ), &DspBufferRx0.Buffer );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx0.Buffer.Input          = DSP_PCM_REG_ADDR_IN( 0 );
#endif
    DspBufferRx0.Buffer.OutputPtr      = 0;
    DspBufferRx0.Buffer.BufferSize     = PCM_BUF_SIZE;
#if defined(SC14434)
    DspBufferRx0.Buffer.BufferOffs     = 9;                 /* array behind this struct */ 
#elif defined(SC14480) || defined(SC14488)  || defined(SC14441)
    DspBufferRx0.Buffer.BufferOffs     = CR16_TO_DSP_ADDR( &DspBufferRx0.data[0]);
#endif
    DspBufferRx0.Buffer.ReadPtr        = 0;
    DspBufferRx0.Buffer.WritePtr       = 0;  
    DspBufferRx0.Buffer.IRQSize        = PCM_BUF_SIZE-2;      /* sinnvolle groesste länge einer msg. */ 
    DspBufferRx0.Buffer.Output         = 0x0000;              /* not used */ 
    memset( &DspBufferRx0.data[0], 0xaa, sizeof( DspBufferRx0.data ));

    /* Inhalt von data[0] - WritePtr */ 
    DspBufferRx0Sub.In1 = dsp_get_pointer( &DspBufferRx0.data[0], &DspBufferRx0Sub );
    DspBufferRx0Sub.In2 = dsp_get_pointer( &DspBufferRx0.Buffer.WritePtr, &DspBufferRx0Sub );
    DspBufferRx0.data[0] = 0;   /* initial länge */ 

    DspBufferRx0LengthCheck.In1 = dsp_get_pointer( &dsp_pcm_rx_max_len, &DspBufferRx0LengthCheck );
    DspBufferRx0LengthCheck.In2 = dsp_get_pointer( &DspBufferRx0.data[0], &DspBufferRx0LengthCheck);

    DspBufferRx0Dec.In = dsp_get_pointer( &DspBufferRx0.data[0], &DspBufferRx0Dec );

    /* OutPtr entalt 0 -> writePtr */ 
    DspBufferRx0Copy1.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx0.Buffer.OutputPtr, &DspBufferRx0Copy1 );
    DspBufferRx0Copy1.SrcEndAddress  = dsp_get_pointer( &DspBufferRx0.Buffer.OutputPtr, &DspBufferRx0Copy1 );
    DspBufferRx0Copy1.DstBeginAddress  = dsp_get_pointer( &DspBufferRx0.Buffer.WritePtr, &DspBufferRx0Copy1 ); 
    /* 0 -> data[0] */ 
    DspBufferRx0Copy2.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx0.Buffer.OutputPtr, &DspBufferRx0Copy2 );
    DspBufferRx0Copy2.SrcEndAddress  = dsp_get_pointer( &DspBufferRx0.Buffer.OutputPtr, &DspBufferRx0Copy2 );
    DspBufferRx0Copy2.DstBeginAddress  = dsp_get_pointer( &DspBufferRx0.data[0], &DspBufferRx0Copy2 ); 
    /* Rx0 END */ 

    /* Rx1 START */ 
    DspBufferRx1.Buffer.Mode           = 0x0001;     /* IRQ == 1 -> buffer idle */ 
#if defined(SC14434)
    DspBufferRx1.Buffer.Input          = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 0 ), &DspBufferRx1.Buffer );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx1.Buffer.Input          = DSP_PCM_REG_ADDR_IN( 0 );
#endif
    DspBufferRx1.Buffer.OutputPtr      = 0;
    DspBufferRx1.Buffer.BufferSize     = PCM_BUF_SIZE;
#if defined(SC14434)
    DspBufferRx1.Buffer.BufferOffs     = 9;                 /* array behind this struct */ 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx1.Buffer.BufferOffs     = CR16_TO_DSP_ADDR( &DspBufferRx1.data[0]);
#endif
    DspBufferRx1.Buffer.ReadPtr        = 0;
    DspBufferRx1.Buffer.WritePtr       = 1;                 /* initial buffer deaktivieren */ 
    DspBufferRx1.Buffer.IRQSize        = PCM_BUF_SIZE-2;      /* sinnvolle groesste länge einer msg. */ 
    memset( &DspBufferRx1.data[0], 0xaa, sizeof( DspBufferRx1.data ));

    DspBufferRx1Sub.In1 = dsp_get_pointer( &DspBufferRx1.data[0], &DspBufferRx1Sub );
    DspBufferRx1Sub.In2 = dsp_get_pointer( &DspBufferRx1.Buffer.WritePtr, &DspBufferRx1Sub );
    DspBufferRx1.data[0] = 0;   /* initial länge */ 

    DspBufferRx1LengthCheck.In1 = dsp_get_pointer( &dsp_pcm_rx_max_len, &DspBufferRx1LengthCheck );
    DspBufferRx1LengthCheck.In2 = dsp_get_pointer( &DspBufferRx1.data[0], &DspBufferRx1LengthCheck);

    DspBufferRx1Dec.In = dsp_get_pointer( &DspBufferRx1.data[0], &DspBufferRx1Dec );

    /* OutPtr entalt 0 -> writePtr */ 
    DspBufferRx1Copy1.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx1.Buffer.OutputPtr, &DspBufferRx1Copy1 );
    DspBufferRx1Copy1.SrcEndAddress  = dsp_get_pointer( &DspBufferRx1.Buffer.OutputPtr, &DspBufferRx1Copy1 );
    DspBufferRx1Copy1.DstBeginAddress  = dsp_get_pointer( &DspBufferRx1.Buffer.WritePtr, &DspBufferRx1Copy1 ); 
    /* 0 -> data[0] */ 
    DspBufferRx1Copy2.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx1.Buffer.OutputPtr, &DspBufferRx1Copy2 );
    DspBufferRx1Copy2.SrcEndAddress  = dsp_get_pointer( &DspBufferRx1.Buffer.OutputPtr, &DspBufferRx1Copy2 );
    DspBufferRx1Copy2.DstBeginAddress  = dsp_get_pointer( &DspBufferRx1.data[0], &DspBufferRx1Copy2 ); 
    /* Rx1 END */ 

    /* Rx2 START */ 
    DspBufferRx2.Buffer.Mode           = 0x0001;     /* IRQ == 1 -> buffer idle */ 
#if defined(SC14434)
    DspBufferRx2.Buffer.Input          = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 0 ), &DspBufferRx2.Buffer );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx2.Buffer.Input          = DSP_PCM_REG_ADDR_IN( 0 );
#endif
    DspBufferRx2.Buffer.OutputPtr      = 0;
    DspBufferRx2.Buffer.BufferSize     = PCM_BUF_SIZE;
#if defined(SC14434)
    DspBufferRx2.Buffer.BufferOffs     = 9;                 /* array behind this struct */ 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx2.Buffer.BufferOffs     = CR16_TO_DSP_ADDR( &DspBufferRx2.data[0]);
#endif

    DspBufferRx2.Buffer.ReadPtr        = 0;
    DspBufferRx2.Buffer.WritePtr       = 1;                 /* initial buffer deaktivieren */ 
    DspBufferRx2.Buffer.IRQSize        = PCM_BUF_SIZE-2;      /* sinnvolle groesste länge einer msg. */ 
    memset( &DspBufferRx2.data[0], 0xaa, sizeof( DspBufferRx2.data ));

    DspBufferRx2Sub.In1 = dsp_get_pointer( &DspBufferRx2.data[0], &DspBufferRx2Sub );
    DspBufferRx2Sub.In2 = dsp_get_pointer( &DspBufferRx2.Buffer.WritePtr, &DspBufferRx2Sub );
    DspBufferRx2.data[0] = 0;   /* initial länge */ 

    DspBufferRx2LengthCheck.In1 = dsp_get_pointer( &dsp_pcm_rx_max_len, &DspBufferRx2LengthCheck );
    DspBufferRx2LengthCheck.In2 = dsp_get_pointer( &DspBufferRx2.data[0], &DspBufferRx2LengthCheck);

    DspBufferRx2Dec.In = dsp_get_pointer( &DspBufferRx2.data[0], &DspBufferRx2Dec );

    /* OutPtr entalt 0 -> writePtr */ 
    DspBufferRx2Copy1.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx2.Buffer.OutputPtr, &DspBufferRx2Copy1 );
    DspBufferRx2Copy1.SrcEndAddress  = dsp_get_pointer( &DspBufferRx2.Buffer.OutputPtr, &DspBufferRx2Copy1 );
    DspBufferRx2Copy1.DstBeginAddress  = dsp_get_pointer( &DspBufferRx2.Buffer.WritePtr, &DspBufferRx2Copy1 ); 
    /* 0 -> data[0] */ 
    DspBufferRx2Copy2.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx2.Buffer.OutputPtr, &DspBufferRx2Copy2 );
    DspBufferRx2Copy2.SrcEndAddress  = dsp_get_pointer( &DspBufferRx2.Buffer.OutputPtr, &DspBufferRx2Copy2 );
    DspBufferRx2Copy2.DstBeginAddress  = dsp_get_pointer( &DspBufferRx2.data[0], &DspBufferRx2Copy2 ); 
    /* Rx2 END */ 

    /* Rx3 START */ 
    DspBufferRx3.Buffer.Mode           = 0x0001;     /* IRQ == 1 -> buffer idle */ 
#if defined(SC14434)
    DspBufferRx3.Buffer.Input          = DSP_PARAM_OFFS( DSP_PCM_REG_ADDR( 0 ), &DspBufferRx3.Buffer );
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx3.Buffer.Input          = DSP_PCM_REG_ADDR_IN( 0 );
#endif
    DspBufferRx3.Buffer.OutputPtr      = 0;
    DspBufferRx3.Buffer.BufferSize     = PCM_BUF_SIZE;
#if defined(SC14434)
    DspBufferRx3.Buffer.BufferOffs     = 9;                 /* array behind this struct */ 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    DspBufferRx3.Buffer.BufferOffs     = CR16_TO_DSP_ADDR( &DspBufferRx3.data[0]);
#endif

    DspBufferRx3.Buffer.ReadPtr        = 0;
    DspBufferRx3.Buffer.WritePtr       = 1;                 /* initial buffer deaktivieren */ 
    DspBufferRx3.Buffer.IRQSize        = PCM_BUF_SIZE-2;      /* sinnvolle groesste länge einer msg. */ 
    memset( &DspBufferRx3.data[0], 0xaa, sizeof( DspBufferRx3.data ));

    DspBufferRx3Sub.In1 = dsp_get_pointer( &DspBufferRx3.data[0], &DspBufferRx3Sub );
    DspBufferRx3Sub.In2 = dsp_get_pointer( &DspBufferRx3.Buffer.WritePtr, &DspBufferRx3Sub );
    DspBufferRx3.data[0] = 0;   /* initial länge */ 

    DspBufferRx3LengthCheck.In1 = dsp_get_pointer( &dsp_pcm_rx_max_len, &DspBufferRx3LengthCheck );
    DspBufferRx3LengthCheck.In2 = dsp_get_pointer( &DspBufferRx3.data[0], &DspBufferRx3LengthCheck);

    DspBufferRx3Dec.In = dsp_get_pointer( &DspBufferRx3.data[0], &DspBufferRx3Dec );

    /* OutPtr entalt 0 -> writePtr */ 
    DspBufferRx3Copy1.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx3.Buffer.OutputPtr, &DspBufferRx3Copy1 );
    DspBufferRx3Copy1.SrcEndAddress  = dsp_get_pointer( &DspBufferRx3.Buffer.OutputPtr, &DspBufferRx3Copy1 );
    DspBufferRx3Copy1.DstBeginAddress  = dsp_get_pointer( &DspBufferRx3.Buffer.WritePtr, &DspBufferRx3Copy1 ); 
    /* 0 -> data[0] */ 
    DspBufferRx3Copy2.SrcBeginAddress  = dsp_get_pointer( &DspBufferRx3.Buffer.OutputPtr, &DspBufferRx3Copy2 );
    DspBufferRx3Copy2.SrcEndAddress  = dsp_get_pointer( &DspBufferRx3.Buffer.OutputPtr, &DspBufferRx3Copy2 );
    DspBufferRx3Copy2.DstBeginAddress  = dsp_get_pointer( &DspBufferRx3.data[0], &DspBufferRx3Copy2 ); 
    /* Rx3 END */ 

#if defined(CATIQ)
    dsp_wdb_init( );
#endif

#if defined(SC14480) || defined(SC14488)  || defined(SC14441)
    /* initialize ADPCMx with default values */ 
    dsp_adpcm_encoder_0 = DspAdpcmEncoderDefaults;
    dsp_adpcm_encoder_1 = DspAdpcmEncoderDefaults;
    dsp_adpcm_encoder_2 = DspAdpcmEncoderDefaults;
    dsp_adpcm_decoder_0 = DspAdpcmDecoderDefaults;
    dsp_adpcm_decoder_1 = DspAdpcmDecoderDefaults;
    dsp_adpcm_decoder_2 = DspAdpcmDecoderDefaults; 
#ifdef WRITE_DIP_BUF
    dsp_adpcm_encoder_0.b_buf_start = DIP_BUF_TX_1;
    dsp_adpcm_encoder_0.b_buf_end = DIP_BUF_TX_1 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_encoder_0.b_buf_ptr = dsp_adpcm_encoder_0.b_buf_start;
    dsp_adpcm_encoder_1.b_buf_start = DIP_BUF_TX_2;
    dsp_adpcm_encoder_1.b_buf_end = DIP_BUF_TX_2 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_encoder_1.b_buf_ptr = dsp_adpcm_encoder_1.b_buf_start;
    dsp_adpcm_encoder_2.b_buf_start = DIP_BUF_TX_3;
    dsp_adpcm_encoder_2.b_buf_end = DIP_BUF_TX_3 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_encoder_2.b_buf_ptr = dsp_adpcm_encoder_2.b_buf_start;

    dsp_adpcm_decoder_0.b_buf_start = DIP_BUF_RX_1;
    dsp_adpcm_decoder_0.b_buf_end = DIP_BUF_RX_1 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_decoder_0.b_buf_ptr = dsp_adpcm_decoder_0.b_buf_start;
    dsp_adpcm_decoder_1.b_buf_start = DIP_BUF_RX_2;
    dsp_adpcm_decoder_1.b_buf_end = DIP_BUF_RX_2 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_decoder_1.b_buf_ptr = dsp_adpcm_decoder_1.b_buf_start;
    dsp_adpcm_decoder_2.b_buf_start = DIP_BUF_RX_3;
    dsp_adpcm_decoder_2.b_buf_end = DIP_BUF_RX_3 + DIP_BUF_SIZE  - 1; 
    dsp_adpcm_decoder_2.b_buf_ptr = dsp_adpcm_decoder_2.b_buf_start;
#else
    dsp_adpcm_encoder_0.b_buf_start = _DSP_RAM_OUT0_REG;
    dsp_adpcm_encoder_0.b_buf_end = _DSP_RAM_OUT0_REG;
    dsp_adpcm_encoder_0.b_buf_ptr = dsp_adpcm_encoder_0.b_buf_start;
    dsp_adpcm_encoder_1.b_buf_start = _DSP_RAM_OUT1_REG;
    dsp_adpcm_encoder_1.b_buf_end = _DSP_RAM_OUT1_REG;
    dsp_adpcm_encoder_1.b_buf_ptr = dsp_adpcm_encoder_1.b_buf_start;
    dsp_adpcm_encoder_2.b_buf_start = _DSP_RAM_OUT2_REG;
    dsp_adpcm_encoder_2.b_buf_end = _DSP_RAM_OUT2_REG;
    dsp_adpcm_encoder_2.b_buf_ptr = dsp_adpcm_encoder_2.b_buf_start;
#endif
    /* G722 -> PACK */ 
    dsp_adpcm_encoder_0.g_in1_ptr = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_0 );  /* input data from interface register which is written by dsp_copy_lec_to_adpcm */ 
    dsp_adpcm_encoder_0.b_in_ptr1 = DSP_DATA_ADDR( &dsp_adpcm_encoder_0.g_out1 );     /* input of G722 encoder is fix connected with  */ 

    dsp_adpcm_encoder_1.g_in1_ptr = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_1 );  /* input data from interface register which is written by dsp_copy_lec_to_adpcm */ 
    dsp_adpcm_encoder_1.b_in_ptr1 = DSP_DATA_ADDR( &dsp_adpcm_encoder_1.g_out1 );  /* input of G722 encoder is fix connected with  */ 

    dsp_adpcm_encoder_2.g_in1_ptr = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_2 );  /* input data from interface register which is written by dsp_copy_lec_to_adpcm */ 
    dsp_adpcm_encoder_2.b_in_ptr1 = DSP_DATA_ADDR( &dsp_adpcm_encoder_2.g_out1 );  /* input of G722 encoder is fix connected with  */ 

    /* UNPACK -> G722 */ 
    dsp_adpcm_decoder_0.g_in1_ptr = DSP_DATA_ADDR( &dsp_adpcm_decoder_0.b_buffer_out1 );
    dsp_adpcm_decoder_1.g_in1_ptr = DSP_DATA_ADDR( &dsp_adpcm_decoder_1.b_buffer_out1 );
    dsp_adpcm_decoder_2.g_in1_ptr = DSP_DATA_ADDR( &dsp_adpcm_decoder_2.b_buffer_out1 );

#ifdef ADPCM_STUB_LOOP
#error ADPCM_STUB_LOOP
    dsp_adpcm_encoder_0.b_buf_ptr = DSP_DATA_ADDR( &debug_adpcm_loop[0] );
    dsp_adpcm_encoder_0.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[0] );
    dsp_adpcm_encoder_0.b_buf_end = DSP_DATA_ADDR( &debug_adpcm_loop[0] );

    dsp_adpcm_decoder_0.b_buf_ptr = DSP_DATA_ADDR( &debug_adpcm_loop[0] );
    dsp_adpcm_decoder_0.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[0] );
    dsp_adpcm_decoder_0.b_buf_end = DSP_DATA_ADDR( &debug_adpcm_loop[0] );

    dsp_adpcm_encoder_1.b_buf_ptr = DSP_DATA_ADDR( &debug_adpcm_loop[1] );
    dsp_adpcm_encoder_1.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[1] );
    dsp_adpcm_encoder_1.b_buf_end = DSP_DATA_ADDR( &debug_adpcm_loop[1] );

    dsp_adpcm_decoder_1.b_buf_ptr = DSP_DATA_ADDR( &debug_adpcm_loop[1] );
    dsp_adpcm_decoder_1.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[1] );
    dsp_adpcm_decoder_1.b_buf_end = DSP_DATA_ADDR( &debug_adpcm_loop[1] );

    dsp_adpcm_encoder_2.b_buf_ptr   = DSP_DATA_ADDR( &debug_adpcm_loop[2] );
    dsp_adpcm_encoder_2.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[2] );
    dsp_adpcm_encoder_2.b_buf_end   = DSP_DATA_ADDR( &debug_adpcm_loop[2] );

    dsp_adpcm_decoder_2.b_buf_ptr   = DSP_DATA_ADDR( &debug_adpcm_loop[2] );
    dsp_adpcm_decoder_2.b_buf_start = DSP_DATA_ADDR( &debug_adpcm_loop[2] );
    dsp_adpcm_decoder_2.b_buf_end   = DSP_DATA_ADDR( &debug_adpcm_loop[2] );

#endif

#endif
    /* NOTE: erst nachdem  */
    dsp_router_init( );

#if defined(USE_DTMF_GEN)
#ifndef USE_LEC
#error invalid configuration
#endif
    dsp_adpcm_summ_1.MultiIn1 = dsp_get_pointer( &dsp_line_ec_0.lec.Ecrxout, &dsp_adpcm_summ_1 );
    dsp_adpcm_summ_1.Att1     = 0x7fff;  /* no attenuation */ 
    dsp_adpcm_summ_1.MultiIn3 = dsp_get_pointer( &dsp_dtmf_gen_0.ToneGen.ToneOut, &dsp_adpcm_summ_1 );
    dsp_adpcm_summ_1.MultiIn4 = dsp_get_pointer( &dsp_dtmf_echo_1, &dsp_adpcm_summ_1 );

    dsp_copy_lec_to_adpcm_1.SrcBeginAddress  = dsp_get_pointer( &dsp_adpcm_summ_1.MacOut, &dsp_copy_lec_to_adpcm_1 );
    dsp_copy_lec_to_adpcm_1.SrcEndAddress    = dsp_get_pointer( &dsp_adpcm_summ_1.MacOut, &dsp_copy_lec_to_adpcm_1 );
#else
#if defined( SC14480) || defined(SC14488)  || defined(SC14441) 
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_1.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_0.lec.Ecrxout, &dsp_copy_lec_to_adpcm_1 );
    dsp_copy_lec_to_adpcm_1.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_0.lec.Ecrxout, &dsp_copy_lec_to_adpcm_1 );
#endif
#else  /* SC14434 */ 
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_1.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_0.lec.Ecrxout, &dsp_copy_lec_to_adpcm_1 );
    dsp_copy_lec_to_adpcm_1.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_0.lec.Ecrxout, &dsp_copy_lec_to_adpcm_1 );
#endif
#endif    
#endif
#ifdef USE_LEC
#if defined(SC14434)
    dsp_copy_lec_to_adpcm_1.DstBeginAddress  = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 1 ), &dsp_copy_lec_to_adpcm_1 ); 
#elif defined(SC14480) || defined(SC14488)  || defined(SC14441)
    dsp_copy_lec_to_adpcm_1.DstBeginAddress  = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_0 );
#endif
#endif
    
#if defined(USE_DTMF_GEN)
    dsp_adpcm_summ_2.MultiIn1 = dsp_get_pointer( &dsp_line_ec_1.lec.Ecrxout, &dsp_adpcm_summ_2 );
    dsp_adpcm_summ_2.Att1     = 0x7fff;  
    dsp_adpcm_summ_2.MultiIn3 = dsp_get_pointer( &dsp_dtmf_gen_0.ToneGen.ToneOut, &dsp_adpcm_summ_2 );
    dsp_adpcm_summ_2.MultiIn4 = dsp_get_pointer( &dsp_dtmf_echo_2, &dsp_adpcm_summ_2 );

    dsp_copy_lec_to_adpcm_2.SrcBeginAddress  = dsp_get_pointer( &dsp_adpcm_summ_2.MacOut, &dsp_copy_lec_to_adpcm_2 );
    dsp_copy_lec_to_adpcm_2.SrcEndAddress    = dsp_get_pointer( &dsp_adpcm_summ_2.MacOut, &dsp_copy_lec_to_adpcm_2 );
#else
#if defined(SC14480) || defined(SC14488)  || defined(SC14441) 
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_2.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_1.lec.Ecrxout, &dsp_copy_lec_to_adpcm_2 );
    dsp_copy_lec_to_adpcm_2.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_1.lec.Ecrxout, &dsp_copy_lec_to_adpcm_2 );
#endif
#else    
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_2.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_1.lec.Ecrxout, &dsp_copy_lec_to_adpcm_2 );
    dsp_copy_lec_to_adpcm_2.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_1.lec.Ecrxout, &dsp_copy_lec_to_adpcm_2 );
#else
    dsp_copy_lec_to_adpcm_2.SrcBeginAddress  = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 2 ), &dsp_copy_lec_to_adpcm_2 );
    dsp_copy_lec_to_adpcm_2.SrcEndAddress    = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 2 ), &dsp_copy_lec_to_adpcm_2 );
#endif
#endif
#endif
#if defined(SC14434)
    dsp_copy_lec_to_adpcm_2.DstBeginAddress  = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 2 ), &dsp_copy_lec_to_adpcm_2 ); 
#elif defined(SC14480) || defined(SC14488)  || defined(SC14441)
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_2.DstBeginAddress  = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_1 );
#endif
#endif

#if defined(USE_DTMF_GEN) 
    dsp_adpcm_summ_3.MultiIn1 = dsp_get_pointer( &dsp_line_ec_2.lec.Ecrxout, &dsp_adpcm_summ_3 );
    dsp_adpcm_summ_3.Att1     = 0x7fff;
    dsp_adpcm_summ_3.MultiIn3 = dsp_get_pointer( &dsp_dtmf_gen_0.ToneGen.ToneOut, &dsp_adpcm_summ_3 );
    dsp_adpcm_summ_3.MultiIn4 = dsp_get_pointer( &dsp_dtmf_echo_3, &dsp_adpcm_summ_3 );

    dsp_copy_lec_to_adpcm_3.SrcBeginAddress  = dsp_get_pointer( &dsp_adpcm_summ_3.MacOut, &dsp_copy_lec_to_adpcm_3 );
    dsp_copy_lec_to_adpcm_3.SrcEndAddress    = dsp_get_pointer( &dsp_adpcm_summ_3.MacOut, &dsp_copy_lec_to_adpcm_3 );
#else
#if defined(SC14480) || defined(SC14488)  || defined(SC14441) 
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_3.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_2.lec.Ecrxout, &dsp_copy_lec_to_adpcm_3 );
    dsp_copy_lec_to_adpcm_3.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_2.lec.Ecrxout, &dsp_copy_lec_to_adpcm_3 );
#endif
#else /* SC14434 */ 
#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_3.SrcBeginAddress  = dsp_get_pointer( &dsp_line_ec_2.lec.Ecrxout, &dsp_copy_lec_to_adpcm_3 );
    dsp_copy_lec_to_adpcm_3.SrcEndAddress    = dsp_get_pointer( &dsp_line_ec_2.lec.Ecrxout, &dsp_copy_lec_to_adpcm_3 );
#else
    dsp_copy_lec_to_adpcm_3.SrcBeginAddress  = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 3 ), &dsp_copy_lec_to_adpcm_3 );
    dsp_copy_lec_to_adpcm_3.SrcEndAddress    = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 3 ), &dsp_copy_lec_to_adpcm_3 );
#endif
#endif
#endif
#if defined(SC14434)
    dsp_copy_lec_to_adpcm_3.DstBeginAddress  = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 3 ), &dsp_copy_lec_to_adpcm_3 );  
#if defined(USE_LEC)
    dsp_init_line_ec( &dsp_line_ec_0 );
    dsp_line_ec_0.OR.IN1 = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 1 ), &dsp_line_ec_0.OR );
    
    dsp_init_line_ec( &dsp_line_ec_1 );
    dsp_line_ec_1.OR.IN1 = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 2 ), &dsp_line_ec_1.OR );
    
    dsp_init_line_ec( &dsp_line_ec_2 );
    dsp_line_ec_2.OR.IN1 = DSP_PARAM_OFFS( DSP_ADPCM_REG_ADDR( 3 ), &dsp_line_ec_2.OR );
#endif

#elif defined(SC14480) || defined(SC14488)  || defined(SC14441)

#ifdef USE_LEC
    dsp_copy_lec_to_adpcm_3.DstBeginAddress  = DSP_DATA_ADDR( &g_dsp_adpcm_encoder_in_reg_2 );
#endif

#if defined(USE_LEC)
    dsp_init_line_ec( &dsp_line_ec_0 );
    dsp_line_ec_0.OR.IN1 = DSP_DATA_ADDR( &dsp_adpcm_decoder_0.g_out1 );
    
    dsp_init_line_ec( &dsp_line_ec_1 );
    dsp_line_ec_1.OR.IN1 = DSP_DATA_ADDR( &dsp_adpcm_decoder_1.g_out1 );
    
    dsp_init_line_ec( &dsp_line_ec_2 );
    dsp_line_ec_2.OR.IN1 = DSP_DATA_ADDR( &dsp_adpcm_decoder_2.g_out1 );
#endif
#endif

#if defined(USE_DTMF_GEN)
    dsp_dtmf_gen_init( );
#endif

#ifdef DSP_DEBUG
#if defined(SC14480) || defined(SC14488)  || defined(SC14441)
    DspDebugCnt0.count = CNT_RUN;
    DspDebugCnt0.reset = CNT_RESET_OFF;
    DspDebugCnt0.Counter.event_ptr = DSP_DATA_ADDR( &DspDebugCnt0.count );            // 000, input signal pointer 
    DspDebugCnt0.Counter.cntstep = 1;              // 001, counter step (for count down use negative step) 
    DspDebugCnt0.Counter.saturate = 0;             // 002, bit15=0: wrap cntr, bit15=1: saturate cntr 
    DspDebugCnt0.Counter.cnt_upb = 0x7fff;         // 003, counter start value 
    DspDebugCnt0.Counter.cnt_lwb = 0x0;            // 004, counter end value 
    DspDebugCnt0.Counter.irqval = 0xffff;          // 005, IRQOUT is set when counter == irqval 
    DspDebugCnt0.Counter.reset = DSP_DATA_ADDR( &DspDebugCnt0.reset );                // changed to pointer : 006, MSB=1 : reset counter to zero 
    DspDebugCnt0.Counter.counter = 0;
#endif
#endif
#if defined(USE_TEST_TONE)
#error not tested
    DspTestTone.buf.Input          = 0;
    DspTestTone.buf.OutputPtr      = 8;
    DspTestTone.buf.BufferSize     = 4;
    DspTestTone.buf.BufferOffs     = dsp_get_pointer( &DspTestTone.test_tone[0], &DspTestTone.buf ); 
    DspTestTone.buf.ReadPtr        = 0;
    DspTestTone.buf.WritePtr       = 0;
    DspTestTone.buf.IRQSize        = 4;
    DspTestTone.test_tone[0] = 0x30FB;     /* 8 kHz Sampling, 2 kHz */ 
    DspTestTone.test_tone[1] = 0x7641;
    DspTestTone.test_tone[2] = 0xCF05;
    DspTestTone.test_tone[3] = 0x89BF;
    DspTestTone.buf.Mode           = 0x2;     /* playback, read from samples and out to  */ 

#if !defined(AVM_STUB_DEBUG)
    DspTestToneWdb.buf.Input          = 0;
    DspTestToneWdb.buf.OutputPtr      = 8;
    DspTestToneWdb.buf.BufferSize     = 0;
    DspTestToneWdb.buf.BufferOffs     = dsp_get_pointer( &DspTestToneWdb.test_tone[0], &DspTestToneWdb.buf ); 
    DspTestToneWdb.buf.ReadPtr        = 0;
    DspTestToneWdb.buf.WritePtr       = 0;
    DspTestToneWdb.buf.IRQSize        = 100;

    DspTestToneWdb.buf.Mode           = 0x2;     /* playback, read from samples and out to  */
#endif
#endif

#ifdef SIGMA_DELTA_TESTTONE
    /* test tone */ 
    DspTestTone1.buf.Input          = 0;
    DspTestTone1.buf.OutputPtr      = dsp_get_pointer( &DspTestTone1.buf.Output, &DspTestTone1.buf );
    DspTestTone1.buf.BufferOffs     = dsp_get_pointer( &DspTestTone1.test_tone[0], &DspTestTone1.buf ); 
    DspTestTone1.buf.ReadPtr        = 0;
    DspTestTone1.buf.WritePtr       = 0;
    DspTestTone1.buf.IRQSize        = 8;
    DspTestTone1.buf.Mode           = 0x2;     /* playback, read from samples and out to  */ 
/*     DspTestTone1.buf.Output         = 0x4567; */ 
    /* 2kHz@32kS_0dB.pcm */ 
    DspTestTone1.buf.BufferSize   = 16;
#if 0
    DspTestTone1.test_tone[0] = 0x0000;
    DspTestTone1.test_tone[1] = 0x0000;
    DspTestTone1.test_tone[2] = 0x0000;
    DspTestTone1.test_tone[3] = 0x0000;
    DspTestTone1.test_tone[4] = 0x0000;
    DspTestTone1.test_tone[5] = 0x0000;
    DspTestTone1.test_tone[6] = 0x0000;
    DspTestTone1.test_tone[7] = 0x0000;
    DspTestTone1.test_tone[8] = 0x0000;
    DspTestTone1.test_tone[9] = 0x0000;
    DspTestTone1.test_tone[10] =0x0000;
    DspTestTone1.test_tone[11] =0x0000;
    DspTestTone1.test_tone[12] =0x0000;
    DspTestTone1.test_tone[13] =0x0000;
    DspTestTone1.test_tone[14] =0x0000;
    DspTestTone1.test_tone[15] =0x0000;
#elif 1
    DspTestTone1.test_tone[0] = 0x0000;
    DspTestTone1.test_tone[1] = 0x0000;
    DspTestTone1.test_tone[2] = 0x0000;
    DspTestTone1.test_tone[3] = 0x0000;
    DspTestTone1.test_tone[4] = 0x7fff;
    DspTestTone1.test_tone[5] = 0x7fff;
    DspTestTone1.test_tone[6] = 0x7fff;
    DspTestTone1.test_tone[7] = 0x7fff;
    DspTestTone1.test_tone[8] = 0x0;
    DspTestTone1.test_tone[9] = 0x0000;
    DspTestTone1.test_tone[10] = 0x0000;
    DspTestTone1.test_tone[11] = 0x0000;
    DspTestTone1.test_tone[12] = 0x8000;
    DspTestTone1.test_tone[13] = 0x8000;
    DspTestTone1.test_tone[14] = 0x8000;
    DspTestTone1.test_tone[15] = 0x8000;
#else
    DspTestTone1.test_tone[0] = 0x0000;
    DspTestTone1.test_tone[1] = 0x0000;
    DspTestTone1.test_tone[2] = 0x0000;
    DspTestTone1.test_tone[3] = 0x0000;
    DspTestTone1.test_tone[4] = 0x5fff;
    DspTestTone1.test_tone[5] = 0x5fff;
    DspTestTone1.test_tone[6] = 0x5fff;
    DspTestTone1.test_tone[7] = 0x5fff;
    DspTestTone1.test_tone[8] = 0x0;
    DspTestTone1.test_tone[9] = 0x0000;
    DspTestTone1.test_tone[10] = 0x0000;
    DspTestTone1.test_tone[11] = 0x0000;
    DspTestTone1.test_tone[12] = 0xA000;
    DspTestTone1.test_tone[13] = 0xA000;
    DspTestTone1.test_tone[14] = 0xA000;
    DspTestTone1.test_tone[15] = 0xA000;
#endif
#ifdef USE_SIGMA_DELTA
    DspTestTone1.buf.Input          = 0;
    DspTestTone1.buf.OutputPtr      = dsp_get_pointer( &DspInterpCbuffer1.buffer[0], NULL);
    DspTestTone1.buf.BufferOffs     = dsp_get_pointer( &DspTestTone1.test_tone[0], NULL ); 
    DspTestTone1.buf.BufferSize     = 16;
    DspTestTone1.buf.ReadPtr        = 0;
    DspTestTone1.buf.WritePtr       = 0;
    DspTestTone1.buf.IRQSize        = 0;
    DspTestTone1.buf.Mode           = 0x2;     /* playback, read from samples and out to  */ 
#endif
#endif
#ifdef POTS_TESTTONE
    DspTestToneAlaw.buf.Input          = 0;
    DspTestToneAlaw.buf.OutputPtr      = dsp_get_pointer( &DspTestToneAlaw.buf.Output, NULL );
    DspTestToneAlaw.buf.BufferOffs     = dsp_get_pointer( &DspTestToneAlaw.test_tone[0], NULL ); 
    DspTestToneAlaw.buf.BufferSize     = 4;
    DspTestToneAlaw.buf.ReadPtr        = 0;
    DspTestToneAlaw.buf.WritePtr       = 0;
    DspTestToneAlaw.buf.IRQSize        = 0;
    DspTestToneAlaw.buf.Mode           = 0x2;     /* playback, read from samples and out to  */ 

#if 1
    /* A-LAW on MSB: 2 kHz @ 8 kHz, 6 dB */ 
    DspTestToneAlaw.test_tone[0]       = 0xd500;
    DspTestToneAlaw.test_tone[1]       = 0x2500;
    DspTestToneAlaw.test_tone[2]       = 0xd500;
    DspTestToneAlaw.test_tone[3]       = 0xa500;
#else
    /* A-LAW on MSB: 2 kHz @ 8 kHz, 0 dB */ 
    DspTestToneAlaw.test_tone[0]       = 0xd500;
    DspTestToneAlaw.test_tone[1]       = 0x2a00;
    DspTestToneAlaw.test_tone[2]       = 0xd500;
    DspTestToneAlaw.test_tone[3]       = 0xaa00;
#endif

#endif
#ifdef SIGMA_DELTA_TEST
    /* Testtone Generator alg.  */ 
    DspTestToneGen.TimerPreset1 = TG_TIMER_IDLE;
    DspTestToneGen.TimerPreset2 = TG_TIMER_IDLE;

    /* DspTestToneGen.argsin1_1 = 0x3104; [+ 500 Hz @ 8 kHz +]  */
    /* DspTestToneGen.argcos1_1 = 0x765A; */
    /*--- DspTestToneGen.argsin1_1 = 0xcefc; 14.0 ---*/
    /*--- DspTestToneGen.argcos1_1 = 0x89a6; ---*/
    DspTestToneGen.argsin1_1 = 0x2bc7;
    DspTestToneGen.argcos1_1 = 0x87b8;
    DspTestToneGen.T1ATT_1 = 0x7fff;

    DspTestToneGen.argsin2_1 = 0;
    DspTestToneGen.argcos2_1 = 0x8000;
    DspTestToneGen.T2ATT_1 = TG_ATT_MAX;

    DspTestToneGen.argsin3_1 = 0;
    DspTestToneGen.argcos3_1 = 0x8000;
    DspTestToneGen.T3ATT_1 = TG_ATT_MAX;

    /*  */ 
    DspTestToneGen.Tone1_Cos = 0x8f1e;
    DspTestToneGen.Tone2_Cos = TG_ARGCOS_IDLE;
    DspTestToneGen.Tone3_Cos = TG_ARGCOS_IDLE;
    DspTestToneGen.Tone1_Sin = 0x3c57;
    DspTestToneGen.Tone2_Sin = TG_ARGSIN_IDLE;
    DspTestToneGen.Tone3_Sin = TG_ARGSIN_IDLE;
    DspTestToneGen.Timer1 = TG_TIMER_IDLE;
    DspTestToneGen.Timer2 = TG_TIMER_IDLE;

    DspTestToneGen.argsin1_2 = 0;
    DspTestToneGen.argcos1_2 = 0x8000;
    DspTestToneGen.T1ATT_2 = 0x3fff; /* TG_ATT_MAX; */ 

    DspTestToneGen.argsin2_2 = 0;
    DspTestToneGen.argcos2_2 = 0x8000;
    DspTestToneGen.T2ATT_2 = TG_ATT_MAX;

    DspTestToneGen.argsin3_2 = 0;
    DspTestToneGen.argcos3_2 = 0x8000;
    DspTestToneGen.T3ATT_2 = TG_ATT_MAX;
#endif
#ifdef USE_SIGMA_DELTA
    DspInterpCbuffer1.buf.Mode = 2; /* play */
    DspInterpCbuffer1.buf.Input = 0;
    DspInterpCbuffer1.buf.OutputPtr = dsp_get_pointer( &DspInterpCbuffer1.buf.Output, NULL);
    DspInterpCbuffer1.buf.BufferSize = 2;
    DspInterpCbuffer1.buf.BufferOffs = dsp_get_pointer( &DspInterpCbuffer1.buffer[0], NULL);
    DspInterpCbuffer1.buf.IRQSize = 0;
    DspInterpCbuffer1.buf.WritePtr = 0;
    DspInterpCbuffer1.buffer[1] = 0;

#ifdef FIR_INTERPOLATOR
    DspInterpFIR1.In = dsp_get_pointer( &DspInterpCbuffer1.buf.Output, NULL);
    DspInterpFIR1.coeffs[0] = 0xFFE8;
    DspInterpFIR1.coeffs[1] = 0xFFDD;
    DspInterpFIR1.coeffs[2] = 0x28;
    DspInterpFIR1.coeffs[3] = 0x53;
    DspInterpFIR1.coeffs[4] = 0xFFC3;
    DspInterpFIR1.coeffs[5] = 0xFF5E;
    DspInterpFIR1.coeffs[6] = 0x57;
    DspInterpFIR1.coeffs[7] = 0x11B;
    DspInterpFIR1.coeffs[8] = 0xFF8D;
    DspInterpFIR1.coeffs[9] = 0xFE32;
    DspInterpFIR1.coeffs[10] = 0x90;
    DspInterpFIR1.coeffs[11] = 0x2D5;
    DspInterpFIR1.coeffs[12] = 0xFF54;
    DspInterpFIR1.coeffs[13] = 0xFB98;
    DspInterpFIR1.coeffs[14] = 0xC5;
    DspInterpFIR1.coeffs[15] = 0x716;
    DspInterpFIR1.coeffs[16] = 0xFF28;
    DspInterpFIR1.coeffs[17] = 0xF314;
    DspInterpFIR1.coeffs[18] = 0xE5;
    DspInterpFIR1.coeffs[19] = 0x2885;
    DspInterpFIR1.coeffs[20] = 0x3F17;
    DspInterpFIR1.coeffs[21] = 0x2885;
    DspInterpFIR1.coeffs[22] = 0xE5;
    DspInterpFIR1.coeffs[23] = 0xF314;
    DspInterpFIR1.coeffs[24] = 0xFF28;
    DspInterpFIR1.coeffs[25] = 0x716;
    DspInterpFIR1.coeffs[26] = 0xC5;
    DspInterpFIR1.coeffs[27] = 0xFB98;
    DspInterpFIR1.coeffs[28] = 0xFF54;
    DspInterpFIR1.coeffs[29] = 0x2D5;
    DspInterpFIR1.coeffs[30] = 0x90;
    DspInterpFIR1.coeffs[31] = 0xFE32;
    DspInterpFIR1.coeffs[32] = 0xFF8D;
    DspInterpFIR1.coeffs[33] = 0x11B;
    DspInterpFIR1.coeffs[34] = 0x57;
    DspInterpFIR1.coeffs[35] = 0xFF5E;
    DspInterpFIR1.coeffs[36] = 0xFFC3;
    DspInterpFIR1.coeffs[37] = 0x53;
    DspInterpFIR1.coeffs[38] = 0x28;
    DspInterpFIR1.coeffs[39] = 0xFFDD;
    DspInterpFIR1.coeffs[40] = 0xFFE8;
    DspInterpFIR1.coeffs[41] = 0x0000;
    
    memset(&DspInterpFIR1.delayline[0], 0, sizeof(DspInterpFIR1.delayline));
    DspInterpFIR1.ntaps = 42;
    DspInterpFIR1.offset = 0;
    DspInterpFIR1.DelayLinePtr = dsp_get_pointer( &DspInterpFIR1.delayline[0], NULL );
    DspInterpFIR1.CoefsPtr = dsp_get_pointer( &DspInterpFIR1.coeffs[0], NULL );

    /* Copy FIR -> CBUFFER 2 */
    DspInterpCopyStage1_2.SrcBeginAddress = dsp_get_pointer( &DspInterpFIR1.Output, NULL ); 
    DspInterpCopyStage1_2.SrcEndAddress = dsp_get_pointer( &DspInterpFIR1.Output, NULL);
    DspInterpCopyStage1_2.DstBeginAddress = dsp_get_pointer( &DspInterpCbuffer2.buffer[0], NULL);

    DspInterpCbuffer2.buf.Mode = 2; /* play */
    DspInterpCbuffer2.buf.Input = 0;
    DspInterpCbuffer2.buf.OutputPtr = dsp_get_pointer( &DspInterpCbuffer2.buf.Output, NULL);
    DspInterpCbuffer2.buf.BufferSize = 2;
    DspInterpCbuffer2.buf.BufferOffs = dsp_get_pointer( &DspInterpCbuffer2.buffer[0], NULL);
    DspInterpCbuffer2.buf.IRQSize = 0;
    DspInterpCbuffer2.buf.WritePtr = 0;
    DspInterpCbuffer2.buffer[1] = 0;

    DspInterpFIR2.In = dsp_get_pointer( &DspInterpCbuffer2.buf.Output, NULL);
    DspInterpFIR2.coeffs[0] = 0x128;
    DspInterpFIR2.coeffs[1] = 0xFF9F;
    DspInterpFIR2.coeffs[2] = 0xF86A;
    DspInterpFIR2.coeffs[3] = 0x85;
    DspInterpFIR2.coeffs[4] = 0x2649;
    DspInterpFIR2.coeffs[5] = 0x3F5D;
    DspInterpFIR2.coeffs[6] = 0x2649;
    DspInterpFIR2.coeffs[7] = 0x85;
    DspInterpFIR2.coeffs[8] = 0xF86A;
    DspInterpFIR2.coeffs[9] = 0xFF9F;
    DspInterpFIR2.coeffs[10] = 0x128;
    DspInterpFIR2.coeffs[11] = 0x0000;
    memset(&DspInterpFIR2.delayline[0], 0, sizeof(DspInterpFIR1.delayline));
    DspInterpFIR2.ntaps = 12;
    DspInterpFIR2.offset = 0;
    DspInterpFIR2.DelayLinePtr = dsp_get_pointer( &DspInterpFIR2.delayline[0], NULL );
    DspInterpFIR2.CoefsPtr = dsp_get_pointer( &DspInterpFIR2.coeffs[0], NULL );
#else   /* FIR_INTERPOLATOR */
    DspInterpPfilt1.Filtin = dsp_get_pointer( &DspInterpCbuffer1.buf.Output, NULL);
#ifdef PFILT_V2
    DspInterpPfilt1.C0 = 0x16b4;
    DspInterpPfilt1.C1 = 0x263e;
    DspInterpPfilt1.C2 = 0x16b4;
    DspInterpPfilt1.C3 = 0x466b;
    DspInterpPfilt1.C4 = 0xe5ef;
    DspInterpPfilt1.Fin_Att = 0x7fff;
    DspInterpPfilt1.Foutgains = 0x0000;
#else
    DspInterpPfilt1.C0 = 0x8000;
    DspInterpPfilt1.C1 = 0xaea0;
    DspInterpPfilt1.C2 = 0x8000;
    DspInterpPfilt1.C3 = 0x4160;
    DspInterpPfilt1.C4 = 0xe7a0;
    DspInterpPfilt1.Fin_Att = 0x1062;
    DspInterpPfilt1.Foutgains = 0x1000;
#endif

    DspInterpPfilt2.Filtin = dsp_get_pointer( &DspInterpPfilt1.Filtout, NULL);
#ifdef PFILT_V2
    DspInterpPfilt2.C0 = 0x2173;
    DspInterpPfilt2.C1 = 0x1a19;
    DspInterpPfilt2.C2 = 0x2173;
    DspInterpPfilt2.C3 = 0x2233;
    DspInterpPfilt2.C4 = 0xa3ce;
    DspInterpPfilt2.Fin_Att = 0x7fff;
    DspInterpPfilt2.Foutgains = 0x0000;
#else
    DspInterpPfilt2.C0 = 0xc000;
    DspInterpPfilt2.C1 = 0x8620;
    DspInterpPfilt2.C2 = 0xc000;
    DspInterpPfilt2.C3 = 0x3220;
    DspInterpPfilt2.C4 = 0x96e0;
    DspInterpPfilt2.Fin_Att = 0x36a8;
    DspInterpPfilt2.Foutgains = 0x0000;
#endif

    DspInterpPfilt3.Filtin = dsp_get_pointer( &DspInterpPfilt2.Filtout, NULL);
    DspInterpPfilt3.C0 = 0x8000;
    DspInterpPfilt3.C1 = 0xa500;
    DspInterpPfilt3.C2 = 0x8000;
    DspInterpPfilt3.C3 = 0x1ee0;
    DspInterpPfilt3.C4 = 0xe180;
    DspInterpPfilt3.Fin_Att = 0x099a;
    DspInterpPfilt3.Foutgains = 0x3000;

    /* copy PFILT3 -> CBUFFER2 */
#ifdef PFILT_V2
    DspInterpCopyStage1_2.SrcBeginAddress = dsp_get_pointer( &DspInterpPfilt2.Filtout, NULL ); 
    DspInterpCopyStage1_2.SrcEndAddress = dsp_get_pointer( &DspInterpPfilt2.Filtout, NULL);
#else
    DspInterpCopyStage1_2.SrcBeginAddress = dsp_get_pointer( &DspInterpPfilt3.Filtout, NULL ); 
    DspInterpCopyStage1_2.SrcEndAddress = dsp_get_pointer( &DspInterpPfilt3.Filtout, NULL);
#endif
    DspInterpCopyStage1_2.DstBeginAddress = dsp_get_pointer( &DspInterpCbuffer2.buffer[0], NULL);

    DspInterpCbuffer2.buf.Mode = 2; /* play */
    DspInterpCbuffer2.buf.Input = 0;
    DspInterpCbuffer2.buf.OutputPtr = dsp_get_pointer( &DspInterpCbuffer2.buf.Output, NULL);
    DspInterpCbuffer2.buf.BufferSize = 2;
    DspInterpCbuffer2.buf.BufferOffs = dsp_get_pointer( &DspInterpCbuffer2.buffer[0], NULL);
    DspInterpCbuffer2.buf.IRQSize = 0;
    DspInterpCbuffer2.buf.WritePtr = 0;
    DspInterpCbuffer2.buffer[1] = 0;

    DspInterpPfilt4.Filtin = dsp_get_pointer( &DspInterpCbuffer2.buf.Output, NULL);
#ifdef PFILT_V2
    DspInterpPfilt4.C0 = 0x0d07;
    DspInterpPfilt4.C1 = 0x18f6;
    DspInterpPfilt4.C2 = 0x0d07;
    DspInterpPfilt4.C3 = 0x4ddd;
    DspInterpPfilt4.C4 = 0xe562;
    DspInterpPfilt4.Fin_Att = 0x4000;
    DspInterpPfilt4.Foutgains = 0x4000;
#else
    DspInterpPfilt4.C0 = 0x8000;
    DspInterpPfilt4.C1 = 0xaea0;
    DspInterpPfilt4.C2 = 0x8000;
    DspInterpPfilt4.C3 = 0x4160;
    DspInterpPfilt4.C4 = 0xe7a0;
    DspInterpPfilt4.Fin_Att = 0x1062;
    DspInterpPfilt4.Foutgains = 0x1000;
#endif

    DspInterpPfilt5.Filtin = dsp_get_pointer( &DspInterpPfilt4.Filtout, NULL);
#ifdef PFILT_V2
    DspInterpPfilt5.C0 = 0x1122;
    DspInterpPfilt5.C1 = 0x1ab6;
    DspInterpPfilt5.C2 = 0x1122;
    DspInterpPfilt5.C3 = 0x503b;
    DspInterpPfilt5.C4 = 0xd149;
    DspInterpPfilt5.Fin_Att = 0x4000;
    DspInterpPfilt5.Foutgains = 0x4000;
#else
    DspInterpPfilt5.C0 = 0xc000;
    DspInterpPfilt5.C1 = 0x8620;
    DspInterpPfilt5.C2 = 0xc000;
    DspInterpPfilt5.C3 = 0x3220;
    DspInterpPfilt5.C4 = 0x96e0;
    DspInterpPfilt5.Fin_Att = 0x36a8;
    DspInterpPfilt5.Foutgains = 0x0000;
#endif

    DspInterpPfilt6.Filtin = dsp_get_pointer( &DspInterpPfilt5.Filtout, NULL);
    DspInterpPfilt6.C0 = 0x8000;
    DspInterpPfilt6.C1 = 0xa500;
    DspInterpPfilt6.C2 = 0x8000;
    DspInterpPfilt6.C3 = 0x1ee0;
    DspInterpPfilt6.C4 = 0xe180;
    DspInterpPfilt6.Fin_Att = 0x099a;
    DspInterpPfilt6.Foutgains = 0x3000;
#endif  /* FIR_INTERPOLATOR */

    DspHochPassPfilt.Filtin = dsp_get_pointer( &DspHochPassPfilt_buf, NULL);
#ifdef PFILT_V2
    DspHochPassPfilt.C0 = 0x0eeb;
    DspHochPassPfilt.C1 = 0xe22a;
    DspHochPassPfilt.C2 = 0x0eeb;
    DspHochPassPfilt.C3 = 0x1dc4;
    DspHochPassPfilt.C4 = 0xf217;
    DspHochPassPfilt.Fin_Att = 0x7fff;
    DspHochPassPfilt.Foutgains = 0xc000;
#else
    DspHochPassPfilt.C0 = 0xc000;
    DspHochPassPfilt.C1 = 0x7ff4;
    DspHochPassPfilt.C2 = 0xc000;
    DspHochPassPfilt.C3 = 0x7220;
    DspHochPassPfilt.C4 = 0xcc7b;
    DspHochPassPfilt.Fin_Att = 0x4000;
    DspHochPassPfilt.Foutgains = 0x5000;
#endif
    DspHochPassPfilt_buf = 0;

    DspCic.Sub1_Delay = 0;
    DspCic.Sub2_Delay = 0;
    DspCic.Add1_Delay = 0;
    DspCic.Add2_Delay = 0;

#ifdef SIGMA_DELTA_CCODE
    /* DspSigmaDeltaC.SigmaSum = 0; */
    DspSigmaDeltaC.Delta1Sum = 0;
    DspSigmaDeltaC.Delta2Sum = 0;
    DspSigmaDeltaC.sample = 0;
    DspSigmaDeltaC.addr_spi_dma_tx_buf = ( unsigned int )((( unsigned long ) &spi_dma_tx_buf - 0x10000 ) / 2 );  
    DspSigmaDeltaC.Sub1_Delay = 0;
    DspSigmaDeltaC.Sub2_Delay = 0;
    DspSigmaDeltaC.Sub3_Delay = 0;
    DspSigmaDeltaC.Add1_Delay = 0;
    DspSigmaDeltaC.Add2_Delay = 0;
    DspSigmaDeltaC.Add3_Delay = 0;
    DspSigmaDeltaC.LatchMSB = 0;
    DspSigmaDeltaC.spi_index = 0;
    DspSigmaDeltaC.spi_val = 0;
#else
    DspSigmaDelta.acc = 0;
    DspSigmaDelta.feedback = 0;
    DspSigmaDelta.dma_buf_idx = 0;
    DspSigmaDelta.out_lsb = 0;
    DspSigmaDelta.odd_even_byte = 0;
#endif
#endif
#ifdef DSP_DEBUG
    dsp_halt = 0x8000;   /* stop immediatly */ 
    dbg_cnt = 0;
    memset(( void * ) &dbg_dsp_dregs, 0xff, sizeof( dbg_dsp_dregs ));
#endif

#if defined(USE_PCM_TRANSMISSION_ALAW)
    /* PCM incomming: SLIC */ 
    dsp_nshl_pcm_to_slic_lsb_to_msb_1.in1   = _DSP_PCM_IN4_REG;
    dsp_nshl_pcm_to_slic_lsb_to_msb_1.in2   = 0;
    dsp_nshl_pcm_to_slic_lsb_to_msb_2.in1   = dsp_get_pointer( &dsp_nshl_pcm_to_slic_lsb_to_msb_1.out1, NULL);
    dsp_nshl_pcm_to_slic_lsb_to_msb_2.in2   = 0;
    DspLaw2LinToSlic.LawIn                  = dsp_get_pointer( &dsp_nshl_pcm_to_slic_lsb_to_msb_2.out1, NULL);

    dsp_nshr_slic_to_pcm_msb_to_lsb_1.in1   = dsp_get_pointer( &DspLin2LawFromSlic.LawOut, NULL);
    dsp_nshr_slic_to_pcm_msb_to_lsb_1.in2   = 0;
    dsp_nshr_slic_to_pcm_msb_to_lsb_2.in1   = dsp_get_pointer( &dsp_nshr_slic_to_pcm_msb_to_lsb_1.out1, NULL);
    dsp_nshr_slic_to_pcm_msb_to_lsb_2.in2   = 0;

    DspLaw2LinToSlic.LawB                   = 0;
    DspCopyLinToSlic.SrcBeginAddress        = dsp_get_pointer( &DspLaw2LinToSlic.LinOut, NULL ); /* copy linear data to CODEC_OUT */ 
    DspCopyLinToSlic.SrcEndAddress          = dsp_get_pointer( &DspLaw2LinToSlic.LinOut, NULL );
#ifdef DEBUG_OUT_TO_CODEC 
    DspCopyLinToSlic.DstBeginAddress        = dsp_get_pointer( &dsp_trash.value, NULL );
#else
    DspCopyLinToSlic.DstBeginAddress        = _DSP_CODEC_OUT_REG;
#endif
#ifdef POTS_CHIP_INTEGRATION
    /* PCM incomming: POTS */ 
#ifdef POTS_TESTTONE
    DspLaw2LinToPots.LawIn                  = dsp_get_pointer( &DspTestToneAlaw.buf.Output, NULL );
#else
    DspLaw2LinToPots.LawIn                  = _DSP_PCM_IN4_REG;
#endif
    DspLaw2LinToPots.LawB                   = 0;
#if defined(LINSHIFT)
    DspLinShift.Shift.In                    = dsp_get_pointer( &DspLaw2LinToPots.LinOut, NULL );
    DspLinShift.ShiftValue                  = 0xFFFD;   /* -3 */
    DspLinShift.Shift.Shift                 = dsp_get_pointer( &DspLinShift.ShiftValue, NULL );
    DspCopyLinToPots.SrcBeginAddress        = dsp_get_pointer( &DspLinShift.Shift.Out, NULL ); /* copy linear data to Sigma Delta converter */ 
    DspCopyLinToPots.SrcEndAddress          = dsp_get_pointer( &DspLinShift.Shift.Out, NULL ); /* copy linear data to Sigma Delta converter */ 
#else
    DspCopyLinToPots.SrcBeginAddress        = dsp_get_pointer( &DspLaw2LinToPots.LinOut, NULL ); /* copy linear data to Sigma Delta converter */ 
    DspCopyLinToPots.SrcEndAddress          = dsp_get_pointer( &DspLaw2LinToPots.LinOut, NULL );
#endif
#if defined(USE_SIGMA_DELTA)
#ifdef SIGMA_DELTA_TESTTONE
    DspCopyLinToPots.DstBeginAddress        = dsp_get_pointer( &dsp_trash.value, NULL );
#else
    DspCopyLinToPots.DstBeginAddress        = dsp_get_pointer( &DspHochPassPfilt_buf, NULL );
#endif
#endif
/*--- #define BYPASS_HOCHPASS ---*/
#ifdef BYPASS_HOCHPASS
    DspCopyHochpass2Interp.SrcBeginAddress  = dsp_get_pointer(&DspHochPassPfilt_buf, NULL);
    DspCopyHochpass2Interp.SrcEndAddress    = dsp_get_pointer(&DspHochPassPfilt_buf, NULL);
#else
    DspCopyHochpass2Interp.SrcBeginAddress  = dsp_get_pointer(&DspHochPassPfilt.Filtout, NULL);
    DspCopyHochpass2Interp.SrcEndAddress    = dsp_get_pointer(&DspHochPassPfilt.Filtout, NULL);
#endif
    DspCopyHochpass2Interp.DstBeginAddress  = dsp_get_pointer( &DspInterpCbuffer1.buffer[0], NULL );
#endif
    /* PCM outgoing: SLIC */ 
    DspLin2LawFromSlic.LinIn    = _DSP_CODEC_IN_REG;
    DspLin2LawFromSlic.LawB     = 0; /* A-law */ 
    DspLin2LawFromPots.LinIn    = _DSP_CODEC2_IN_REG;
    DspLin2LawFromPots.LawB     = 0; /* A-law */ 
#endif
#if defined(SC14488) || defined(SC14441)
    dsp_ab_ctrl_data_to_pcm.data = 0x0000;
    dsp_ab_ctrl_data_from_pcm.data = 0xffff;
#endif
#ifdef DSP_DEBUG
    memset( dsp_stack, 0xff, sizeof( dsp_stack ));
#ifdef USE_SIGMA_DELTA
    for ( uint8 i=0; i<SPI_DMA_TX_BUF_SIZE; i++ )
    {
#ifndef NO_WRITE_TO_SPI
        spi_dma_tx_buf[i] = i & 1 ? 0 : 0xff;
#else
        spi_dma_tx_buf[i] = i & 4 ? 0 : 0xff;
#endif
    }
#endif
#endif
}
#if defined(SC14488) || defined(SC14441)
/*-------------------------------------------------------------------------------------*\
 * copy slic  GPIOs to/from internal registers
\*-------------------------------------------------------------------------------------*/
void pcmdrv_slic_handler( void )
{   /* AB1_BOOST (EN48V output) */ 

    P3_DATA_REG_bit.Px_5_DATA = dsp_ab_ctrl_data_from_pcm.ab1_boost;
    // SLIC volt enable -> 1:50V 0:40V
    P3_DATA_REG_bit.Px_7_DATA = dsp_ab_ctrl_data_from_pcm.power_boost;
    /* OFFHOOK input */ 
    dsp_ab_ctrl_data_to_pcm.ab1_offhook = ( P3_DATA_REG & BIT6 ) != 0;

#ifdef POTS_CHIP_INTEGRATION
    /* POTS_OFHK */ 
    P0_DATA_REG_bit.Px_3_DATA = dsp_ab_ctrl_data_from_pcm.pots_ofhk;
    /* PCM5.BIT9   <--  POTS.LP */ 
    dsp_ab_ctrl_data_to_pcm.pots_lp = ( P1_DATA_REG & BIT5 ) != 0;
    /* PCM5.BIT11  <--  POTS.LIU */ 
    dsp_ab_ctrl_data_to_pcm.pots_liu = ( P1_DATA_REG & BIT4 ) != 0;
    /* BIT12  <--       POTS.RNG */ 
    dsp_ab_ctrl_data_to_pcm.pots_rng = ( P1_DATA_REG & BIT3 ) != 0;
    dsp_ab_ctrl_data_to_pcm.pots_linestat = ( P1_DATA_REG & BIT1 ) == 0;
#endif
}
#endif
/****************************************************************************
* END OF FILE  
****************************************************************************/

