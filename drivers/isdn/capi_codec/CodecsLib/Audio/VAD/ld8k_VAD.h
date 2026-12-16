#ifndef LD8K_VAD_H_INCLUDED
#define LD8K_VAD_H_INCLUDED

#include "VADGlobals.h"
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
 *       Codec constant parameters (coder, decoder, and postfilter)         *
 *--------------------------------------------------------------------------*/

#define L_TOTAL     240        /* Total size of speech buffer.              */
#define L_WINDOW    240        /* Window size in LP analysis.               */
#define L_NEXT      40         /* Lookahead in LP analysis.                 */
#define L_FRAME     80         /* Frame size.                               */
#define L_SUBFR     40         /* Subframe size.                            */
#define M           10         /* Order of LP filter.                       */
#define MP1         (M+1)      /* Order of LP filter + 1                    */
#define MM1         (M-1)      /* Order of LP filter - 1                    */
#define PIT_MIN     20         /* Minimum pitch lag.                        */
#define PIT_MAX     143        /* Maximum pitch lag.                        */
#define L_INTERPOL  (10+1)     /* Length of filter for interpolation.       */

#define PRM_SIZE    11         /* Size of vector of analysis parameters.    */
#define SERIAL_SIZE (80+2)     /* Bits/frame + bfi+ number of speech bits   */

#define SHARPMAX    13017      /* Maximum value of pitch sharpening 0.8 Q14 */
#define SHARPMIN    3277       /* Minimum value of pitch sharpening 0.2 Q14 */

#define L_SUBFRP1 (L_SUBFR + 1)

#define GPCLIP      15564      /* Maximum pitch gain if taming is needed Q14*/
#define GPCLIP2     481        /* Maximum pitch gain if taming is needed Q9 */
#define GP0999      16383      /* Maximum pitch gain if taming is needed    */
#define L_THRESH_ERR 983040000L /* Error threshold taming 16384. * 60000.   */



/*--------------------------------------------------------------------------*
 * Constants for DTX/CNG                                                    *
 *--------------------------------------------------------------------------*/

/* DTX constants */
#define FLAG_COD        (Flag)1
#define FLAG_DEC        (Flag)0
#define INIT_SEED       11111
#define FR_SID_MIN      3
#define NB_SUMACF       3
#define NB_CURACF       2
#define NB_GAIN         2
#define FRAC_THRESH1    4855
#define FRAC_THRESH2    3161
#define A_GAIN0         28672

#define SIZ_SUMACF      (NB_SUMACF * MP1)
#define SIZ_ACF         (NB_CURACF * MP1)
#define A_GAIN1         4096    /* 32768L - A_GAIN0 */

#define RATE_8000       80      /* Full rate  (8000 bit/s)       */
#define RATE_SID        15      /* SID                           */
#define RATE_0           0      /* 0 bit/s rate                  */

/* CNG excitation generation constant */
                                        /* alpha = 0.5 */
#define FRAC1           19043           /* (sqrt(40)xalpha/2 - 1) * 32768 */
#define K0              24576           /* (1 - alpha ** 2) in Q15        */
#define G_MAX           5000

/*--------------------------------------------------------------------------*
 *       LSP quantizer constant parameters                                  *
 *--------------------------------------------------------------------------*/

#define NC          5          /* NC = M/2                                  */
#define MA_NP       4          /* MA prediction order for LSP               */
#define MODE        2          /* number of modes for MA prediction         */
#define NC0_B       7          /* number of first stage bits                */
#define NC1_B       5          /* number of second stage bits               */
#define NC0         (1<<NC0_B) /* number of entries in first stage          */
#define NC1         (1<<NC1_B) /* number of entries in second stage         */

#define L_LIMIT     40         /* minimum lsf value Q13:0.005               */
#define M_LIMIT     25681      /* maximum lsf value Q13:3.135               */

#define GAP1        10         /* bandwidth expansion factor Q13            */
#define GAP2        5          /* bandwidth expansion factor Q13            */
#define GAP3        321        /* bandwidth expansion factor Q13            */
#define GRID_POINTS 60         /* search grid_G729B                               */

#define PI04        ((Word16)1029)       /* Q13  pi*0.04                    */
#define PI92        ((Word16)23677)      /* Q13  pi*0.92                    */
#define CONST10     ((Word16)10*(1<<11)) /* Q11  10.0                       */
#define CONST12     ((Word16)19661)      /* Q14  1.2                        */






/*--------------------------------------------------------------------------*
 * Additions by Peter Voigt                                                 *
 *--------------------------------------------------------------------------*/

typedef struct S_COD_LD8K{								/* replacements for static variables used in cod_ld8k.c			*/
	Word16	  *	pSpeech;								/* Speech vector*/
	Word16	  *	pWindow;
	Word16		oldWsp[L_FRAME+PIT_MAX];
	Word16	  *	pWsp;									/* weighted speech vector*/
	Word16		old_exc[L_FRAME+PIT_MAX+L_INTERPOL];	/* Excitation vector*/
	Word16	  * pExc;
	Word16		ai_zero[L_SUBFR+MP1];					/* zero vector*/
	Word16    *	pZero;
	Word16		lsp_old_q[M];							/* line spectral pairs*/
	Word16		mem_syn[M];								/* filter memory*/
	Word16		mem_w0[M];								/* filter memory*/
	Word16		mem_w[M];								/* filter memory*/
	Word16		mem_err[M+L_SUBFR];
	Word16	  * pError;
	Word16		sharp;
 	Word16 		pastVad;								/* DTX variables*/
 	Word16 		ppastVad;
 	Word16 		seed;
 	Word16 		extra;
	Word32		L_exc_err[4];
}S_COD_LD8K;

typedef struct S_PRE_PROC{								/* replacements for static variables used in pre_pro.c			*/
	Word16	y2_hi; 
	Word16 	y2_lo; 
	Word16 	y1_hi; 
	Word16 	y1_lo; 
	Word16 	x0; 
	Word16 	x1;
}S_PRE_PROC	;

typedef struct SDTX{									/* replacements for static variables used in dtx.c			*/
	Word16 lspSid_q[M] ;
	Word16 pastCoeff[MP1];
	Word16 RCoeff[MP1];
	Word16 sh_RCoeff;
	Word16 Acf[SIZ_ACF];
	Word16 sh_Acf[NB_CURACF];
	Word16 sumAcf[SIZ_SUMACF];
	Word16 sh_sumAcf[NB_SUMACF];
	Word16 ener[NB_GAIN];
	Word16 sh_ener[NB_GAIN];
	Word16 fr_cur;
	Word16 cur_gain;
	Word16 nb_ener;
	Word16 sid_gain;
	Word16 flag_chang;
	Word16 prev_energy;
	Word16 count_fr0;
}SDTX;

typedef struct SVOIACTDET{								/* replacements for static variables used in vad.c	*/
	Word16 MeanLSF[M];
	Word16 Min_buffer[16];
	Word16 Prev_Min;
	Word16 Next_Min;
	Word16 Min;
	Word16 MeanE; 
	Word16 MeanSE; 
	Word16 MeanSLE; 
	Word16 MeanSZC;
	Word16 prev_energy;
	Word16 count_sil;
	Word16 count_update;
	Word16 count_ext;
	Word16 flag;
	Word16 v_flag;
	Word16 less_count;
}SVOIACTDET;

typedef struct SDEC_SID{								/* replacements for static variables used in dec_sid.c	*/
	Word16 cur_gain;
	Word16 sid_gain;
}SDEC_SID;

typedef struct SPWF{									/* replacements for static variables used in pwf.c	*/
	Word16 smooth;
}SPWF;

typedef struct SQUALSP{									/* replacements for static variables used in qua_lsp.c	*/
	Word16 freq_prev[MA_NP][M];
}SQUALSP;

typedef struct SITUVAD{
	Word16			frame;
	Word16			prm[PRM_SIZE + 1];
	Word16			syn[L_FRAME];
	Word16			vad_enable;
	Word16			serial[SERIAL_SIZE];
	Word16		  * pNewSpeech;
	Word16			oldSpeech[L_TOTAL];
	S_COD_LD8K		ld8k;
	S_PRE_PROC		preProc;
	SDTX			dtx;
	SVOIACTDET		vad;
	SDEC_SID		decSid;
	SPWF			pwd;
	SQUALSP			quaLsp;
}SITUVAD;

/*--------------------------------------------------------------------------*
 *       PWF constant parameters                                            *
 *--------------------------------------------------------------------------*/

#define A1          4567       /*  2.23   in Q11                            */
#define L_B1        3271557L   /*  0.78   in Q22                            */
#define A2          11776      /*  5.75   in Q11                            */
#define L_B2        16357786L  /*  3.90   in Q22                            */
#define A3          27443      /* 13.40   in Q11                            */
#define L_B3        46808433L  /* 11.16   in Q22                            */
#define SEG1        1299       /*  0.6341 in Q11                            */
#define SEG2        1815       /*  0.8864 in Q11                            */
#define SEG3        1944       /*  0.9490 in Q11                            */

#define THRESH_L1   -3562      /* -1.74   in Q11                            */
#define THRESH_L2   -3116      /* -1.52   in Q11                            */
#define THRESH_H1   1336       /*  0.65   in Q11                            */
#define THRESH_H2   890        /*  0.43   in Q11                            */

#define GAMMA1_0    32113      /*  0.98   in Q15                            */
#define GAMMA1_1    30802      /*  0.94   in Q15                            */
#define GAMMA2_0_L  13107      /*  0.40   in Q15                            */
#define GAMMA2_0_H  22938      /*  0.70   in Q15                            */
#define GAMMA2_1    19661      /*  0.60   in Q15                            */

#define ALPHA       19302      /*  6*pi   in Q10                            */
#define BETA        1024       /*     1   in Q10                            */




/*--------------------------------------------------------------------------*
 *       LTP constant parameters                                            *
 *--------------------------------------------------------------------------*/

#define THRESHPIT   27853      /* Threshold to favor small pitch 0.85  Q15  */
#define UP_SAMP     3          /* upsampling factor for fractional pitch    */
#define L_INTER4    4          /* length/2 for interpolation filter         */
#define FIR_SIZE_ANA (UP_SAMP*L_INTER4+1)
#define L_INTER10   10         /* length/2 for interpolation filter         */
#define FIR_SIZE_SYN (UP_SAMP*L_INTER10+1)

/*--------------------------------------------------------------------------*
 *       FCB constant parameters                                            *
 *--------------------------------------------------------------------------*/

#define DIM_RR      616        /* size of correlation matrix                */
#define NB_POS      8          /*                                           */
#define STEP        5          /* spacing for individual pulse              */
#define MSIZE       64
#define THRESHFCB   13107      /* 0.4 in Q15                                */
#define MAX_TIME    75         /* maximum number of iterations              */

/*--------------------------------------------------------------------------*
 * gain VQ constants.                                                       *
 *--------------------------------------------------------------------------*/

#define NCODE1_B  3                /* number of Codebook-bit                */
#define NCODE2_B  4                /* number of Codebook-bit                */
#define NCODE1    (1<<NCODE1_B)    /* Codebook 1 size                       */
#define NCODE2    (1<<NCODE2_B)    /* Codebook 2 size                       */
#define NCAN1     4                /* Pre-selecting order for #1            */
#define NCAN2     8                /* Pre-selecting order for #2            */
#define INV_COEF  -17103           /* Q19                                   */

/*--------------------------------------------------------------------------*
 * Postfilter constants and functions                                       *
 *--------------------------------------------------------------------------*/

/* short term pst parameters :                                              */
#define GAMMA1_PST  22938      /* denominator weighting factor   (Q15)      */
#define GAMMA2_PST  18022      /* numerator  weighting factor (Q15)         */
#define LONG_H_ST   20         /* impulse response length                   */
#define GAMMA3_PLUS 6554       /* tilt weighting factor when k1>0 (Q15)     */
#define GAMMA3_MINUS 29491     /* tilt weighting factor when k1<0 (Q15)     */

/* long term pst parameters :                                               */
#define F_UP_PST    8          /* resolution for fractional delay           */
#define LH2_S       4          /* length of short interp. subfilters        */
#define L2_LH2_L    4          /* log2(LH2_L)                               */
#define LH2_L       (1 << L2_LH2_L)
#define MIN_GPLT    21845      /* LT gain minimum (Q15)                     */

#define LH_UP_S     (LH2_S/2)
#define LH_UP_SM1   (LH_UP_S-1)
#define LH_UP_L     (LH2_L/2)
#define LH2_L_P1    (LH2_L + 1)

/* gain adjustment parameters                                               */
#define AGC_FAC     32358     /* gain adjustment factor  0.9875 (Q15)       */
#define AGC_FAC1    (Word16)(32768L - AGC_FAC)

/* Array sizes */
#define MEM_RES2    (PIT_MAX + 1 + LH_UP_L)
#define SIZ_RES2    (MEM_RES2 + L_SUBFR)
#define SIZ_Y_UP    ((F_UP_PST-1) * L_SUBFRP1)
#define SIZ_TAB_HUP_L ((F_UP_PST-1) * LH2_L)
#define SIZ_TAB_HUP_S ((F_UP_PST-1) * LH2_S)

/*--------------------------------------------------------------------------*
 * Bitstream constants and functions                                        *
 *--------------------------------------------------------------------------*/

#define BIT_0    (short)0x007f /* definition of zero-bit in bit-stream      */
#define BIT_1    (short)0x0081 /* definition of one-bit in bit-stream       */
#define SYNC_WORD (short)0x6b21 /* definition of frame erasure flag         */
#define SIZE_WORD (short)80     /* number of speech bits                    */





#ifdef __cplusplus
extern "C"{
#endif

void	SHLIB_LOCAL_SYMBOL 	InitITUVAD( SITUVAD * pITUVad );
void	SHLIB_LOCAL_SYMBOL 	ITUVAD_delete(	SITUVAD * pThis);

void SHLIB_LOCAL_SYMBOL Levinson_G729Bopt(
  Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
  Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
  Word16 A[],       /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
  Word16 *Err       /* (o)     : Residual energy                          */
);

#if NEVER_USE_THIS
	void SHLIB_LOCAL_SYMBOL Levinson_AnnA_opt(
	/*struct SAudioEncoderG729a * const this, */
	/*Word16 Rhl[],     , (i)     : Rh[M+1] Vector of autocorrelations       */
	Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
	Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
	Word16 A[],        /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
	Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
	Word16 *Err       /* (o)     : Residual energy                          */
	);

	void Az_lsp_AnnA_opt(
	const Word16 a[],        /* (i) Q12 : predictor coefficients              */
	Word16 lsp[],            /* (o) Q15 : line spectral pairs                 */
	const Word16 old_lsp[]   /* (i)     : old lsp[] (in case not found 10 roots) */
	);
#endif /* NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Az_lsp_G729Bopt(
  Word16 a[],        /* (i) Q12 : predictor coefficients              */
  Word16 lsp[],      /* (o) Q15 : line spectral pairs                 */
  Word16 old_lsp[]   /* (i)     : old lsp[] (in case not found 10 roots) */
);

/*--------------------------------------------------------------------------*
 * Prototypes for auxiliary functions.                                      *
 *--------------------------------------------------------------------------*/

void SHLIB_LOCAL_SYMBOL Copy(
  const Word16 x[],       /* (i)     : input vector                               */
  Word16 y[],       /* (o)     : output vector                              */
  Word16 L          /* (i)     : vector length                              */
);

void SHLIB_LOCAL_SYMBOL Set_zero(
  Word16 x[],       /* (o)     : vector to clear                            */
  Word16 L          /* (i)     : length of vector                           */
);

Word16 SHLIB_LOCAL_SYMBOL Random(Word16 *seed);

void SHLIB_LOCAL_SYMBOL Az_lsp(
  Word16 a[],       /* (i) Q12 : predictor coefficients                     */
  Word16 lsp[],     /* (o) Q15 : line spectral pairs                        */
  Word16 old_lsp[]  /* (i)     : old lsp[] (in case not found 10 roots)     */
);

void SHLIB_LOCAL_SYMBOL Lsp_Az(
  Word16 lsp[],     /* (i) Q15 : line spectral frequencies                  */
  Word16 a[]        /* (o) Q12 : predictor coefficients (order = 10)        */
);

#if NEVER_USE_THIS
void SHLIB_LOCAL_SYMBOL Lsf_lsp(
  Word16 lsf[],     /* (i) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5)   */
  Word16 lsp[],     /* (o) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 m          /* (i)     : LPC order                                  */
);
#endif /*NEVER_USE_THIS*/

void SHLIB_LOCAL_SYMBOL Lsp_lsf(
  Word16 lsp[],     /* (i) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 lsf[],     /* (o) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5)   */
  Word16 m          /* (i)     : LPC order                                  */
);

void SHLIB_LOCAL_SYMBOL Lsp_lsf_G729Bopt(
  Word16 lsp[],     /* (i) Q15 : lsp[m] (range: -1<=val<1)                  */
  Word16 lsf[]     /* (o) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5)   */
);


void SHLIB_LOCAL_SYMBOL Int_qlpc(
  Word16 lsp_old[],  /* (i)    : LSP vector of past frame                   */
  Word16 lsp_new[],  /* (i)    : LSP vector of present frame                */
  Word16 Az[]        /* (o)    : interpolated Az() for the 2 subframes      */
);

void SHLIB_LOCAL_SYMBOL Int_qlpc_G729Bopt(
  Word16 lsp_old[],  /* (i)    : LSP vector of past frame                   */
  Word16 lsp_new[],  /* (i)    : LSP vector of present frame                */
  Word16 Az[]        /* (o)    : interpolated Az() for the 2 subframes      */
);



#ifdef __cplusplus
}
#endif

#endif /* LD8K_VAD_H_INCLUDED*/
