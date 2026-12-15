#ifndef LD8K_H_INCLUDED
#define LD8K_H_INCLUDED

#include "VADGlobals.h"
#include "ld8k_VAD.h"
#include "ShiUn.h"

/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/

/*--------------------------------------------------------------*
 * LD8K.H                                                       *
 * ~~~~~~                                                       *
 * Function prototypes and constants use in G.729               *
 *                                                              *
 *--------------------------------------------------------------*/


/*--------------------------------------------------------------------------*
 * Mathematic functions.                                                    *
 *--------------------------------------------------------------------------*/

Word32 SHLIB_LOCAL_SYMBOL Inv_sqrt(    /* (o) Q30 : output value   (range: 0<=val<1)           */
  Word32 L_x        /* (i) Q0  : input value    (range: 0<=val<=7fffffff)   */
);

void SHLIB_LOCAL_SYMBOL Log2(
  Word32 L_x,       /* (i) Q0  : input value                                */
  Word16 *exponent, /* (o) Q0  : integer part of Log2.   (range: 0<=val<=30)*/
  Word16 *fraction  /* (o) Q15 : fractional part of Log2. (range: 0<=val<1) */
);




Word32 SHLIB_LOCAL_SYMBOL Pow2(        /* (o) Q0  : result       (range: 0<=val<=0x7fffffff)   */
  Word16 exponent,  /* (i) Q0  : integer part.      (range: 0<=val<=30)     */
  Word16 fraction   /* (i) Q15 : fractional part.  (range: 0.0<=val<1.0)    */
);






#ifdef __cplusplus
extern "C"{
#endif




/*--------------------------------------------------------------------------*
 * Pre and post-process.                                                    *
 *--------------------------------------------------------------------------*/

void SHLIB_LOCAL_SYMBOL Init_Pre_Process( SITUVAD * pITUVAD );
void SHLIB_LOCAL_SYMBOL Init_Post_Process(void);

void SHLIB_LOCAL_SYMBOL Pre_Process_G729B(
  Word16 lg,        /* (i)     : length of signal                           */
  SITUVAD * pITUVAD
);

void SHLIB_LOCAL_SYMBOL Pre_Process_G729Bopt(
  /*Word16 lg,        , (i)     : length of signal                           */
  SITUVAD * pITUVAD
);

#if NEVER_USE_THIS
void Post_Process(
  Word16 signal[],  /* (i/o)   : input/output signal                        */
  Word16 lg         /* (i)     : length of signal                           */
);
#endif /*NEVER_USE_THIS*/

/*--------------------------------------------------------------------------*
 * Main coder and decoder functions                                         *
 *--------------------------------------------------------------------------*/

void SHLIB_LOCAL_SYMBOL Init_Coder_ld8k( SITUVAD * const pITUVAD);

int SHLIB_LOCAL_SYMBOL Coder_ld8k(struct SITUVAD *pITUVAD, struct SShiUn *psEn);

void SHLIB_LOCAL_SYMBOL Init_Decod_ld8k(void);

void SHLIB_LOCAL_SYMBOL Decod_ld8k(
  Word16 parm[],   /* (i)     : vector of synthesis parameters
                                  parm[0] = bad frame indicator (bfi)      */
  Word16 voicing,  /* (i)     : voicing decision from previous frame       */
  Word16 synth[],  /* (o)     : synthesized speech                         */
  Word16 A_t[],    /* (o)     : decoded LP filter for 2 subframes          */
  Word16 *T0_first,/* (o)     : decoded pitch lag in first subframe        */
  Word16 *Vad      /* (o)     : frame type                                 */
);

/*--------------------------------------------------------------------------*
 * taming functions                                                         *
 *--------------------------------------------------------------------------*/
void Init_exc_errSHLIB_LOCAL_SYMBOL ( SITUVAD * pITUVAD );
Word16 SHLIB_LOCAL_SYMBOL test_err(Word16 t0, Word16 t0_frac, SITUVAD * pITUVAD);
void SHLIB_LOCAL_SYMBOL update_exc_err(Word16 gain_pit, Word16 t0, SITUVAD * pITUVAD);

/*--------------------------------------------------------------------------*
 * LPC analysis and filtering                                               *
 *--------------------------------------------------------------------------*/

void SHLIB_LOCAL_SYMBOL Autocorr(
  Word16 x[],       /* (i)     : input signal                               */
  Word16 m,         /* (i)     : LPC order                                  */
  Word16 r_h[],     /* (o)     : autocorrelations  (msb)                    */
  Word16 r_l[],     /* (o)     : autocorrelations  (lsb)                    */
  Word16 *exp_R0
);


void SHLIB_LOCAL_SYMBOL Levinson_G729Borig(
  Word16 Rh[],      /* (i)     : Rh[m+1] autocorrelation coefficients (msb) */
  Word16 Rl[],      /* (i)     : Rl[m+1] autocorrelation coefficients (lsb) */
  Word16 A[],       /* (o) Q12 : A[m]    LPC coefficients  (m = 10)         */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.           */
  Word16 *Err       /* (o)     : Residual energy                          */
);








/*--------------------------------------------------------------------------*/
/*       PWF constant parameters                                            */
/*--------------------------------------------------------------------------*/
/**/
/*#define A1          4567       ,  2.23   in Q11                            */
/*#define L_B1        3271557L   ,  0.78   in Q22                            */
/*#define A2          11776      ,  5.75   in Q11                            */
/*#define L_B2        16357786L  ,  3.90   in Q22                            */
/*#define A3          27443      , 13.40   in Q11                            */
/*#define L_B3        46808433L  , 11.16   in Q22                            */
/*#define SEG1        1299       ,  0.6341 in Q11                            */
/*#define SEG2        1815       ,  0.8864 in Q11                            */
/*#define SEG3        1944       ,  0.9490 in Q11                            */
/**/
/*#define THRESH_L1   -3562      , -1.74   in Q11                            */
/*#define THRESH_L2   -3116      , -1.52   in Q11                            */
/*#define THRESH_H1   1336       ,  0.65   in Q11                            */
/*#define THRESH_H2   890        ,  0.43   in Q11                            */
/**/
/*#define GAMMA1_0    32113      ,  0.98   in Q15                            */
/*#define GAMMA1_1    30802      ,  0.94   in Q15                            */
/*#define GAMMA2_0_L  13107      ,  0.40   in Q15                            */
/*#define GAMMA2_0_H  22938      ,  0.70   in Q15                            */
/*#define GAMMA2_1    19661      ,  0.60   in Q15                            */
/**/
/*#define ALPHA       19302      ,  6*pi   in Q10                            */
/*#define BETA        1024       ,     1   in Q10                            */

/* lpcfunc.c:*/

void SHLIB_LOCAL_SYMBOL perc_var (
  Word16 *gamma1,   /* bandwidth expansion parameter                        */
  Word16 *gamma2,   /* bandwidth expansion parameter                        */
  Word16 *lsfint,   /* Interpolated LSP vector : 1st subframe               */
  Word16 *lsfnew,   /* New LSP vector : 2nd subframe                        */
  Word16 *r_c,       /* Reflection coefficients                              */
  SITUVAD *pITUVAD
);

void SHLIB_LOCAL_SYMBOL Weight_Az(		/* nur hier*/
  Word16 a[],       /* (i) Q12 : a[m+1]  LPC coefficients                   */
  Word16 gamma,     /* (i) Q15 : Spectral expansion factor.                 */
  Word16 m,         /* (i)     : LPC order.                                 */
  Word16 ap[]       /* (o) Q12 : Spectral expanded LPC coefficients         */
);

void SHLIB_LOCAL_SYMBOL Residu(
  Word16 a[],       /* (i) Q12 : prediction coefficients                    */
  Word16 x[],       /* (i)     : speech (values x[-m..-1] are needed (m=10) */
  Word16 y[],       /* (o)     : residual signal                            */
  Word16 lg         /* (i)     : frame size                                 */
);

#if PETERS_DEACTIVATE_CODER
void SHLIB_LOCAL_SYMBOL Syn_filt(
  Word16 a[],       /* (i) Q12 : a[m+1] prediction coefficients   (m=10)    */
  Word16 x[],       /* (i)     : input signal                               */
  Word16 y[],       /* (o)     : output signal                              */
  Word16 lg,        /* (i)     : size of filtering                          */
  Word16 mem[],     /* (i/o)   : memory associated with this filtering.     */
  Word16 update     /* (i)     : 0=no update, 1=update of memory.           */
);
#endif
void SHLIB_LOCAL_SYMBOL Convolve(
  Word16 x[],       /* (i)     : input vector                               */
  Word16 h[],       /* (i) Q12 : impulse response                           */
  Word16 y[],       /* (o)     : output vector                              */
  Word16 L          /* (i)     : vector size                                */
);

/*--------------------------------------------------------------------------**/
/* *       LTP constant parameters                                            **/
/* *--------------------------------------------------------------------------*/
/**/
/*#define THRESHPIT   27853      , Threshold to favor small pitch 0.85  Q15  */
/*#define UP_SAMP     3          , upsampling factor for fractional pitch    */
/*#define L_INTER4    4          , length/2 for interpolation filter         */
/*#define FIR_SIZE_ANA (UP_SAMP*L_INTER4+1)*/
/*#define L_INTER10   10         , length/2 for interpolation filter         */
/*#define FIR_SIZE_SYN (UP_SAMP*L_INTER10+1)*/

/*--------------------------------------------------------------------------*
 * Pitch functions.                                                         *
 *--------------------------------------------------------------------------*/

  Word16 SHLIB_LOCAL_SYMBOL Pitch_ol(  /* (o)     : open loop pitch lag                        */
  Word16 signal[],  /* (i)     : signal used to compute the open loop pitch */
                    /*       signal[-pit_max] to signal[-1] should be known */
  Word16 pit_min,   /* (i)     : minimum pitch lag                          */
  Word16 pit_max,   /* (i)     : maximum pitch lag                          */
  Word16 L_frame    /* (i)     : length of frame to compute pitch           */
);

  Word16 SHLIB_LOCAL_SYMBOL Pitch_fr3( /* (o)     : pitch period.                              */
  Word16 exc[],     /* (i)     : excitation buffer                          */
  Word16 xn[],      /* (i)     : target vector                              */
  Word16 h[],       /* (i) Q12 : impulse response of filters.               */
  Word16 L_subfr,   /* (i)     : length of subframe                         */
  Word16 t0_min,    /* (i)     : minimum value in the searched range.       */
  Word16 t0_max,    /* (i)     : maximum value in the searched range.       */
  Word16 i_subfr,   /* (i)     : indicator for first subframe.              */
  Word16 *pit_frac  /* (o)     : chosen fraction.                           */
);

Word16 SHLIB_LOCAL_SYMBOL G_pitch(     /* (o) Q14 : Gain of pitch lag saturated to 1.2         */
  Word16 xn[],      /* (i)     : Pitch target.                              */
  Word16 y1[],      /* (i)     : Filtered adaptive codebook.                */
  Word16 g_coeff[], /* (i)     : Correlations need for gain quantization.   */
  Word16 L_subfr    /* (i)     : Length of subframe.                        */
);

#if PETERS_DEACTIVATE_CODER
Word16 SHLIB_LOCAL_SYMBOL Enc_lag3(    /* (o)     : Return index of encoding                   */
  Word16 T0,        /* (i)     : Pitch delay                                */
  Word16 T0_frac,   /* (i)     : Fractional pitch delay                     */
  Word16 *T0_min,   /* (i/o)   : Minimum search delay                       */
  Word16 *T0_max,   /* (i/o)   : Maximum search delay                       */
  Word16 pit_min,   /* (i)     : Minimum pitch delay                        */
  Word16 pit_max,   /* (i)     : Maximum pitch delay                        */
  Word16 pit_flag   /* (i)     : Flag for 1st subframe                      */
);
#endif

void SHLIB_LOCAL_SYMBOL Dec_lag3(      /* (o)     : return integer pitch lag                   */
  Word16 index,     /* (i)     : received pitch index                       */
  Word16 pit_min,   /* (i)     : minimum pitch lag                          */
  Word16 pit_max,   /* (i)     : maximum pitch lag                          */
  Word16 i_subfr,   /* (i)     : subframe flag                              */
  Word16 *T0,       /* (o)     : integer part of pitch lag                  */
  Word16 *T0_frac   /* (o)     : fractional part of pitch lag               */
);

Word16 SHLIB_LOCAL_SYMBOL Interpol_3(  /* (o)     : interpolated value                         */
  Word16 *x,        /* (i)     : input vector                               */
  Word16 frac       /* (i)     : fraction                                   */
);

#if 0
void Pred_lt_3_blabla(
  Word16   exc[],       /* in/out: excitation buffer */
  const Word16 *x0,
  int   frac        /* input : fraction of lag   */
);
#endif



#if  1
void SHLIB_LOCAL_SYMBOL Pred_lt_3_G729Bopt(
  Word16 exc[],     /* (i/o)   : excitation buffer                          */
  Word16 T0,        /* (i)     : integer pitch lag                          */
  Word16 frac     /* (i)     : fraction of lag                            */
  /*Word16 L_subfr    , (i)     : subframe size                              */
);
#endif 

#if  1
void SHLIB_LOCAL_SYMBOL Pred_lt_3_G729Borig(
  Word16 exc[],     /* (i/o)   : excitation buffer                          */
  Word16 T0,        /* (i)     : integer pitch lag                          */
  Word16 frac,      /* (i)     : fraction of lag                            */
  Word16 L_subfr    /* (i)     : subframe size                              */
);
#endif 

Word16 SHLIB_LOCAL_SYMBOL Parity_Pitch( /* (o)    : parity bit (XOR of 6 MSB bits)             */
  Word16 pitch_index /* (i)    : index for which parity to compute          */
);

Word16 SHLIB_LOCAL_SYMBOL Check_Parity_Pitch( /* (o) : 0 = no error, 1= error                  */
  Word16 pitch_index, /* (i)   : index of parameter                         */
  Word16 parity       /* (i)   : parity bit                                 */
);

/*--------------------------------------------------------------------------*
 * fixed codebook excitation.                                               *
 *--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------**/
/* *       FCB constant parameters                                            **/
/* *--------------------------------------------------------------------------*/
/**/
/*#define DIM_RR      616        , size of correlation matrix                */
/*#define NB_POS      8          ,                                           */
/*#define STEP        5          , spacing for individual pulse              */
/*#define MSIZE       64*/
/*#define THRESHFCB   13107      , 0.4 in Q15                                */
/*#define MAX_TIME    75         , maximum number of iterations              */

/*--------------------------------------------------------------------------*
 * FCB functions.                                                           *
 *--------------------------------------------------------------------------*/

Word16 SHLIB_LOCAL_SYMBOL ACELP_Codebook( /* (o)  : index of pulses positions                  */
  Word16 x[],       /* (i)     : Target vector                              */
  Word16 h[],       /* (i) Q12 : Impulse response of filters                */
  Word16 T0,        /* (i)     : Pitch lag                                  */
  Word16 pitch_sharp,/* (i) Q14: Last quantized pitch gain                  */
  Word16 i_subfr,   /* (i)     : Indicator of 1st subframe,                 */
  Word16 code[],    /* (o) Q13 : Innovative codebook                        */
  Word16 y[],       /* (o) Q12 : Filtered innovative codebook               */
  Word16 *sign,      /* (o)     : Signs of 4 pulses                          */
  Word16 *pExtra
);

void SHLIB_LOCAL_SYMBOL Decod_ACELP(
  Word16 sign,      /* (i)     : signs of 4 pulses.                         */
  Word16 index,     /* (i)     : Positions of the 4 pulses.                 */
  Word16 cod[]      /* (o) Q13 : algebraic (fixed) codebook excitation      */
);


/*--------------------------------------------------------------------------*
 * LSP VQ functions.                                                        *
 *--------------------------------------------------------------------------*/

/*#ifdef WIN32*/
void SHLIB_LOCAL_SYMBOL Lsf_lsp2_G729B(			/* from G729A*/
  const Word16 *lsf,    /* (i) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 *lsp     /* (o) Q15 : lsp[m] (range: -1<=val<1)   */
);
/*#endif*/

#if REPLACED_BY_G729A
void SHLIB_LOCAL_SYMBOL Lsf_lsp2_AnnA_opt(
  const Word16 *lsf,    /* (i) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 *lsp     /* (o) Q15 : lsp[m] (range: -1<=val<1)   */
);
#endif /*REPLACED_BY_G729A*/



#if NEVER_USE_THIS
void SHLIB_LOCAL_SYMBOL Lsf_lsp2(		/* G729B original*/
  Word16 lsf[],     /* (i) Q13 : lsf[m] (range: 0.0<=val<PI)                */
  Word16 lsp[],     /* (o) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 m          /* (i)     : LPC order                                  */
);
#endif /*NEVER_USE_THIS*/


void SHLIB_LOCAL_SYMBOL Lsp_lsf2_AnnA_opt(
  const Word16 lsp[],     /* (i) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 lsf[]     /* (o) Q13 : lsf[m] (range: 0.0<=val<PI)                */
);

#if NEVER_USE_THIS
void SHLIB_LOCAL_SYMBOL Lsp_lsf2(
  Word16 lsp[],     /* (i) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 lsf[],     /* (o) Q13 : lsf[m] (range: 0.0<=val<PI)                */
  Word16 m          /* (i)     : LPC order                                  */
);
#endif /*NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Qua_lsp_AnnA_opt(
  const Word16 lsp[],     /* (i) Q15 : Unquantized LSP                            */
  Word16 lsp_q[],   /* (o) Q15 : Quantized LSP                              */
  Word16 ana[],      /* (o)     : indexes                                    */
  SITUVAD * pITUVAD
);


#if NEVER_USE_THIS
	void Qua_lsp(
	Word16 lsp[],     /* (i) Q15 : Unquantized LSP                            */
	Word16 lsp_q[],   /* (o) Q15 : Quantized LSP                              */
	Word16 ana[],      /* (o)     : indexes                                    */
	SITUVAD * pITUVAD
	);
#endif /* NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Get_wegt(
  Word16 flsp[],    /* (i) Q13 :                                            */
  Word16 wegt[]     /* (o) Q11 :  normalized                                */
);

void SHLIB_LOCAL_SYMBOL Lsp_encw_reset( SITUVAD * pITUVAD );


#if NEVER_USE_THIS
	void Lsp_qua_cs(
	Word16 flsp_in[M],  /* Q13 */
	Word16 lspq_out[M], /* Q13 */
	Word16 *code,
	SITUVAD * pITUVAD
	);
#endif /* NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Lsp_expand_1(
  Word16 buf[],     /* Q13 */
  Word16 gap        /* Q13 */
);

void SHLIB_LOCAL_SYMBOL Lsp_expand_2(
  Word16 buf[],     /* Q13 */
  Word16 gap        /* Q13 */
);

void SHLIB_LOCAL_SYMBOL Lsp_expand_1_2(
  Word16 buf[],     /* Q13 */
  Word16 gap        /* Q13 */
);

void SHLIB_LOCAL_SYMBOL Lsp_get_quant_AnnA_opt(
  int code0,            /* (i)     : selected code of first stage  */
  int code1,            /* (i)     : selected code of second stage */
  int code2,            /* (i)     : selected code of second stage */
  Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector           */
  Word16 lspq[],           /* (o) Q13 : quantized LSP parameters      */
  int mode
);

void SHLIB_LOCAL_SYMBOL Lsp_get_quant(
  Word16 lspcb1[][M],    /* Q13 */
  Word16 lspcb2[][M],    /* Q13 */
  Word16 code0,
  Word16 code1,
  Word16 code2,
  Word16 fg[][M],        /* Q15 */
  Word16 freq_prev[][M], /* Q13 */
  Word16 lspq[],            /* Q13 */
  Word16 fg_sum[]           /* Q15 */
);

void SHLIB_LOCAL_SYMBOL Lsp_get_quant_Transform(
  Word16 lspcb1[][M],      /* (i) Q13 : first stage LSP codebook      */
  Word16 lspcb2[][M],      /* (i) Q13 : Second stage LSP codebook     */
  Word16 code0,               /* (i)     : selected code of first stage  */
  Word16 code1,               /* (i)     : selected code of second stage */
  Word16 code2,               /* (i)     : selected code of second stage */
  Word16 fg[][M],          /* (i) Q15 : MA prediction coef.           */
  Word16 freq_prev[][M],   /* (i) Q13 : previous LSP vector           */
  Word16 lspq[],              /* (o) Q13 : quantized LSP parameters      */
  Word16 fg_sum[]             /* (i) Q15 : present MA prediction coef.   */
);



void SHLIB_LOCAL_SYMBOL Lsp_get_tdist(
  Word16 wegt[],    /* normalized */
  Word16 buf[],     /* Q13 */
  Word32 *L_tdist,  /* Q27 */
  Word16 rbuf[],    /* Q13 */
  Word16 fg_sum[]   /* Q15 */
);

#if NEVER_USE_THIS
void SHLIB_LOCAL_SYMBOL Lsp_last_select(
  Word32 L_tdist[], /* Q27 */
  Word16 *mode_index
);

void SHLIB_LOCAL_SYMBOL Lsp_pre_select(
  Word16 rbuf[],         /* Q13 */
  Word16 lspcb1[][M], /* Q13 */
  Word16 *cand
);

void SHLIB_LOCAL_SYMBOL Lsp_select_1(
  Word16 rbuf[],         /* Q13 */
  Word16 lspcb1[],       /* Q13 */
  Word16 wegt[],         /* normalized */
  Word16 lspcb2[][M], /* Q13 */
  Word16 *index
  /*int *index*/
);

void SHLIB_LOCAL_SYMBOL Lsp_select_2(
  Word16 rbuf[],         /* Q13 */
  Word16 lspcb1[],       /* Q13 */
  Word16 wegt[],         /* normalized */
  Word16 lspcb2[][M], /* Q13 */
  Word16 *index
  /*int *index*/
);
#endif /* NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Lsp_stability(
  Word16 buf[]     /* Q13 */
);


void SHLIB_LOCAL_SYMBOL Lsp_expand_AnnA_opt(
  Word16 buf[]
);

/*static void Relspwed_AnnA_opt(*/
/*  const Word16 lsp[],                 , (i) Q13 : unquantized LSP parameters */
/*  Word16 wegt[],                , (i) norm: weighting coefficients     */
/*  Word16 lspq[],                , (o) Q13 : quantized LSP parameters   */
/*  Word16 freq_prev[MA_NP][M],   , (i) Q13 : previous LSP vector        */
/*  Word16 code_ana[]             , (o)     : codes of the selected LSP  */
/*);*/

void SHLIB_LOCAL_SYMBOL Relspwed(
  Word16 lsp[],                          /* Q13 */
  Word16 wegt[],                         /* normalized */
  Word16 lspq[],                         /* Q13 */
  Word16 lspcb1[][M],                 /* Q13 */
  Word16 lspcb2[][M],                 /* Q13 */
  Word16 fg[MODE][MA_NP][M],          /* Q15 */
  Word16 freq_prev[MA_NP][M],         /* Q13 */
  Word16 fg_sum[MODE][M],             /* Q15 */
  Word16 fg_sum_inv[MODE][M],         /* Q12 */
  Word16 code_ana[]
);


void SHLIB_LOCAL_SYMBOL D_lsp(
  Word16 prm[],     /* (i)     : indexes of the selected LSP                */
  Word16 lsp_q[],   /* (o) Q15 : Quantized LSP parameters                   */
  Word16 erase      /* (i)     : frame erase information                    */
);

void SHLIB_LOCAL_SYMBOL Lsp_decw_reset( void);

void SHLIB_LOCAL_SYMBOL Lsp_iqua_cs(
  Word16 prm[],     /* (i)     : codes of the selected LSP                  */
  Word16 lsp_q[],   /* (o)     : Quantized LSP parameters                   */
  Word16 erase      /* (i)     : frame erase information                    */
);


void SHLIB_LOCAL_SYMBOL Lsp_prev_compose(
  Word16 lsp_ele[], /* Q13 */
  Word16 lsp[],     /* Q13 */
  Word16 fg[][M],/* Q15 */
  Word16 freq_prev[][M],     /* Q13 */
  const Word16 fg_sum[]   /* Q15 */
);

/*#ifdef WIN32*/
#if 0
void SHLIB_LOCAL_SYMBOL Lsp_prev_extract(
  const Word16 lsp[M],                /* (i) Q13 : unquantized LSP parameters  */
  Word16 lsp_ele[M],            /* (o) Q13 : target vector               */
  const Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector         */
  int mode
);
#endif

#if /*REPLACED_BY_G729A*/ 1
void SHLIB_LOCAL_SYMBOL Lsp_prev_extract_AnnA_opt(
  const Word16 lsp[M],                /* (i) Q13 : unquantized LSP parameters  */
  Word16 lsp_ele[M],            /* (o) Q13 : target vector               */
  /*const*/ Word16 freq_prev[MA_NP][M],   /* (i) Q13 : previous LSP vector         */
  int mode
);
#endif /*REPLACED_BY_G729A*/


void SHLIB_LOCAL_SYMBOL Lsp_prev_extract_G729Borig(
  Word16 lsp[M],                 /* Q13 */
  Word16 lsp_ele[M],             /* Q13 */
  Word16 fg[MA_NP][M],           /* Q15 */
  Word16 freq_prev[MA_NP][M],    /* Q13 */
  const Word16 fg_sum_inv[M]           /* Q12 */
);

/*#ifdef WIN32*/
void SHLIB_LOCAL_SYMBOL Lsp_prev_update_G729B(			/* optimized G.729A version*/
  const Word16 lsp_ele[M],             /* (i)   Q13 : LSP vectors           */
  Word16 freq_prev[MA_NP][M]     /* (i/o) Q13 : previous LSP vectors  */
);
/*#endif*/

#if REPLACED_BY_G729A
void SHLIB_LOCAL_SYMBOL Lsp_prev_update(
  Word16 lsp_ele[M],             /* Q13 */
  Word16 freq_prev[MA_NP][M]     /* Q13 */
);
#endif /* REPLACED_BY_G729A*/

/*--------------------------------------------------------------------------**/
/* * gain VQ constants.                                                       **/
/* *--------------------------------------------------------------------------*/
/**/
/*#define NCODE1_B  3                , number of Codebook-bit                */
/*#define NCODE2_B  4                , number of Codebook-bit                */
/*#define NCODE1    (1<<NCODE1_B)    , Codebook 1 size                       */
/*#define NCODE2    (1<<NCODE2_B)    , Codebook 2 size                       */
/*#define NCAN1     4                , Pre-selecting order for #1            */
/*#define NCAN2     8                , Pre-selecting order for #2            */
/*#define INV_COEF  -17103           , Q19                                   */

/*--------------------------------------------------------------------------*
 * gain VQ functions.                                                       *
 *--------------------------------------------------------------------------*/

Word16 SHLIB_LOCAL_SYMBOL Qua_gain(
  Word16 code[],    /* (i) Q13 : Innovative vector.                         */
  Word16 g_coeff[], /* (i)     : Correlations <xn y1> -2<y1 y1>             */
                    /*            <y2,y2>, -2<xn,y2>, 2<y1,y2>              */
  Word16 exp_coeff[],/* (i)    : Q-Format g_coeff[]                         */
  Word16 L_subfr,   /* (i)     : Subframe length.                           */
  Word16 *gain_pit, /* (o) Q14 : Pitch gain.                                */
  Word16 *gain_cod, /* (o) Q1  : Code gain.                                 */
  Word16 tameflag   /* (i)     : flag set to 1 if taming is needed          */
);

void SHLIB_LOCAL_SYMBOL Dec_gain(
  Word16 index,     /* (i)     : Index of quantization.                     */
  Word16 code[],    /* (i) Q13 : Innovative vector.                         */
  Word16 L_subfr,   /* (i)     : Subframe length.                           */
  Word16 bfi,       /* (i)     : Bad frame indicator                        */
  Word16 *gain_pit, /* (o) Q14 : Pitch gain.                                */
  Word16 *gain_cod  /* (o) Q1  : Code gain.                                 */
);

void SHLIB_LOCAL_SYMBOL Gain_predict(
  Word16 past_qua_en[],/* (i) Q10 :Past quantized energies                  */
  Word16 code[],    /* (i) Q13 : Innovative vector.                         */
  Word16 L_subfr,   /* (i)     : Subframe length.                           */
  Word16 *gcode0,   /* (o) Qxx : Predicted codebook gain                    */
  Word16 *exp_gcode0 /* (o)    : Q-Format(gcode0)                           */
);

void SHLIB_LOCAL_SYMBOL Gain_update(
  Word16 past_qua_en[],/* (i) Q10 :Past quantized energies                  */
  Word32 L_gbk12    /* (i) Q13 : gbk1[indice1][1]+gbk2[indice2][1]          */
);

void SHLIB_LOCAL_SYMBOL Gain_update_erasure(
  Word16 past_qua_en[]/* (i) Q10 :Past quantized energies                   */
);

void SHLIB_LOCAL_SYMBOL Corr_xy2(
  Word16 xn[],      /* (i) Q0  :Target vector.                              */
  Word16 y1[],      /* (i) Q0  :Adaptive codebook.                          */
  Word16 y2[],      /* (i) Q12 :Filtered innovative vector.                 */
  Word16 g_coeff[], /* (o) Q[exp]:Correlations between xn,y1,y2             */
  Word16 exp_g_coeff[]  /* (o)  :Q-format of g_coeff[]                      */
);

/*--------------------------------------------------------------------------**/
/* * Postfilter constants and functions                                       **/
/* *--------------------------------------------------------------------------*/
/**/
/*, short term pst parameters :                                              */
/*#define GAMMA1_PST  22938      , denominator weighting factor   (Q15)      */
/*#define GAMMA2_PST  18022      , numerator  weighting factor (Q15)         */
/*#define LONG_H_ST   20         , impulse response length                   */
/*#define GAMMA3_PLUS 6554       , tilt weighting factor when k1>0 (Q15)     */
/*#define GAMMA3_MINUS 29491     , tilt weighting factor when k1<0 (Q15)     */
/**/
/*, long term pst parameters :                                               */
/*#define F_UP_PST    8          , resolution for fractional delay           */
/*#define LH2_S       4          , length of short interp. subfilters        */
/*#define L2_LH2_L    4          , log2(LH2_L)                               */
/*#define LH2_L       (1 << L2_LH2_L)*/
/*#define MIN_GPLT    21845      , LT gain minimum (Q15)                     */
/**/
/*#define LH_UP_S     (LH2_S/2)*/
/*#define LH_UP_SM1   (LH_UP_S-1)*/
/*#define LH_UP_L     (LH2_L/2)*/
/*#define LH2_L_P1    (LH2_L + 1)*/
/**/
/*, gain adjustment parameters                                               */
/*#define AGC_FAC     32358     , gain adjustment factor  0.9875 (Q15)       */
/*#define AGC_FAC1    (Word16)(32768L - AGC_FAC)*/
/**/
/*, Array sizes */
/*#define MEM_RES2    (PIT_MAX + 1 + LH_UP_L)*/
/*#define SIZ_RES2    (MEM_RES2 + L_SUBFR)*/
/*#define SIZ_Y_UP    ((F_UP_PST-1) * L_SUBFRP1)*/
/*#define SIZ_TAB_HUP_L ((F_UP_PST-1) * LH2_L)*/
/*#define SIZ_TAB_HUP_S ((F_UP_PST-1) * LH2_S)*/

void SHLIB_LOCAL_SYMBOL  Init_Post_Filter( void);

void SHLIB_LOCAL_SYMBOL Post(
  Word16 t0,        /* (i) : 1st subframe delay given by coder              */
  Word16 *signal_ptr, /* (i) : input signal (pointer to current subframe    */
  Word16 *coeff,    /* (i) : LPC coefficients for current subframe          */
  Word16 *sig_out,  /* (o) : postfiltered output                            */
  Word16 *vo,       /* (o) : voicing decision 0 = uv,  > 0 delay            */
  Word16 Vad        /* (i) : frame type                                     */
);

/*--------------------------------------------------------------------------**/
/* * Bitstream constants and functions                                        **/
/* *--------------------------------------------------------------------------*/
/**/
/*#define BIT_0    (short)0x007f , definition of zero-bit in bit-stream      */
/*#define BIT_1    (short)0x0081 , definition of one-bit in bit-stream       */
/*#define SYNC_WORD (short)0x6b21 , definition of frame erasure flag         */
/*#define SIZE_WORD (short)80     , number of speech bits                    */

void SHLIB_LOCAL_SYMBOL  prm2bits_ld8k(
  Word16 prm[],     /* (i)     : coder parameters                           */
  Word16 bits[]     /* (o)     : bit stream                                 */
);
void SHLIB_LOCAL_SYMBOL  bits2prm_ld8k(
  Word16 bits[],    /* (i)     : bit stream                                 */
  Word16 prm[]      /* (o)     : coder parameters                           */
);

void SHLIB_LOCAL_SYMBOL Int_lpc(
  Word16 lsp_old[],  /* (i)    : LSP vector of past frame                   */
  Word16 lsp_new[],  /* (i)    : LSP vector of present frame                */
  Word16 lsf_int[],  /* (o)    : interpolated lsf coefficients              */
  Word16 lsf_new[],  /* (o)    : new lsf coefficients                       */
  Word16 Az[]        /* (o)    : interpolated Az() for the 2 subframes      */
);


#ifdef __cplusplus
}
#endif

#endif /* LD8K_H_INCLUDED*/
