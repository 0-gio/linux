
/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/

/*-----------------------------------------------------------------*
 *   Functions Coder_ld8k and Init_Coder_ld8k                      *
 *             ~~~~~~~~~~     ~~~~~~~~~~~~~~~                      *
 *-----------------------------------------------------------------*/
#ifndef __KERNEL__
#include <stdio.h>
#include <stdlib.h>
#endif

#include "typedef.h"
#include "VADGlobals.h"
#include "../basop.h"


#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k_VAD.h"

#include "sid.h"
#include "tab_ld8k.h"
#include "oper_32b.h"
#include "vad_ITU.h"
#include "dtx_G729B_VAD.h"

#define		L_WINDOW_MIN_NP_DIV6	((L_WINDOW-NP)/6)


#define   ADD_AUTOCORR_1		sum	+= *py0++ * *py1++;
								




#if NEVER_USE_THIS
	static void Autocorr_AnnA_opt(
		const Word16 *x,      /* (i)    : Input signal                      */
		Word16 r_hl[]         /* (o)    : Autocorrelations  (msb+lsb)           */
	);
#endif /* NEVER_USE_THIS*/


void Autocorr_G729Bopt(
  SITUVAD	   *pThis,  /* (i)    : Input signal                      */
  struct SShiUn *psEn,
  Word16 	r_h[],    /* (o)    : Autocorrelations  (msb)           */
  Word16 	r_l[],    /* (o)    : Autocorrelations  (lsb)           */
  Word16   *exp_R0
);


void Lag_window(
  Word16 m,         /* (i)     : LPC order                                  */
  Word16 r_h[],     /* (i/o)   : autocorrelations  (msb)                    */
  Word16 r_l[]      /* (i/o)   : autocorrelations  (lsb)                    */
);

void Lag_window_G729Bopt(
  Word16 r_h[],     /* (i/o)   : autocorrelations  (msb)                    */
  Word16 r_l[]      /* (i/o)   : autocorrelations  (lsb)                    */
);


/*-----------------------------------------------------------*
 *    Coder constant parameters (defined in "ld8k.h")        *
 *-----------------------------------------------------------*
 *   L_WINDOW    : LPC analysis window size.                 *
 *   L_NEXT      : Samples of next frame needed for autocor. *
 *   L_FRAME     : Frame size.                               *
 *   L_SUBFR     : Sub-frame size.                           *
 *   M           : LPC order.                                *
 *   MP1         : LPC order+1                               *
 *   L_TOTAL     : Total size of speech buffer.              *
 *   PIT_MIN     : Minimum pitch lag.                        *
 *   PIT_MAX     : Maximum pitch lag.                        *
 *   L_INTERPOL  : Length of filter for interpolation        *
 *-----------------------------------------------------------*/

/*--------------------------------------------------------*
 *         Static memory allocation.                      *
 *--------------------------------------------------------*/
                /* Lsp (Line spectral pairs) */

 static Word16 lsp_old[M]={
                          30000, 26000, 21000, 15000, 8000, 0, -8000,-15000,-21000,-26000};
#if NEVER_USE_THIS
	static void Autocorr_AnnA_opt(
	const Word16 *x,      /* (i)    : Input signal                      */
	Word16 r_hl[]         /* (o)    : Autocorrelations  (msb+lsb)           */
	);
#endif /* NEVER_USE_THIS*/

/*-----------------------------------------------------------------*
 *   Function  Init_Coder_ld8k                                     *
 *            ~~~~~~~~~~~~~~~                                      *
 *                                                                 *
 *  Init_Coder_ld8k(void);                                         *
 *                                                                 *
 *   ->Initialization of variables for the coder section.          *
 *       - initialize pointers to speech buffer                    *
 *       - initialize static  pointers                             *
 *       - set static vectors to zero                              *
 *                                                                 *
 *-----------------------------------------------------------------*/

extern void Init_exc_err( SITUVAD * pITUVAD );

void Init_Coder_ld8k( SITUVAD * const pITUVAD )
{

  /*----------------------------------------------------------------------*
  *      Initialize pointers to speech vector.                            *
  *                                                                       *
  *                                                                       *
  *   |--------------------|-------------|-------------|------------|     *
  *     previous speech           sf1           sf2         L_NEXT        *
  *                                                                       *
  *   <----------------  Total speech vector (L_TOTAL)   ----------->     *
  *   <----------------  LPC analysis window (L_WINDOW)  ----------->     *
  *   |                   <-- present frame (L_FRAME) -->                 *
  * old_speech            |              <-- new speech (L_FRAME) -->     *
  * p_window              |              |                                *
  *                     speech           |                                *
  *                             new_speech                                *
  *-----------------------------------------------------------------------*/

	pITUVAD->pNewSpeech		= pITUVAD->oldSpeech	+ L_TOTAL - L_FRAME;         /* New speech     */
	pITUVAD->ld8k.pSpeech	= pITUVAD->pNewSpeech	- L_NEXT;                    /* Present frame  */
	pITUVAD->ld8k.pWindow	= pITUVAD->oldSpeech	+ L_TOTAL - L_WINDOW;        /* For LPC window */

  /* Initialize static pointers */

	pITUVAD->ld8k.pWsp		= pITUVAD->ld8k.oldWsp + PIT_MAX;
	pITUVAD->ld8k.pExc		= pITUVAD->ld8k.old_exc + PIT_MAX + L_INTERPOL;
	pITUVAD->ld8k.pZero 	= pITUVAD->ld8k.ai_zero + MP1;
	pITUVAD->ld8k.pError  	= pITUVAD->ld8k.mem_err + M;

  /* Static vectors to zero */

  Set_zero( pITUVAD->oldSpeech, L_TOTAL);
  Set_zero( pITUVAD->ld8k.old_exc, PIT_MAX+L_INTERPOL);
  Set_zero( pITUVAD->ld8k.oldWsp, PIT_MAX);
  Set_zero( pITUVAD->ld8k.mem_syn, M);
  Set_zero( pITUVAD->ld8k.mem_w,   M);
  Set_zero( pITUVAD->ld8k.mem_w0,  M);
  Set_zero( pITUVAD->ld8k.mem_err, M);
  Set_zero(	pITUVAD->ld8k.pZero, L_SUBFR);
  pITUVAD->ld8k.sharp = SHARPMIN;

  /* Initialize lsp_old_q[] */
  Copy(lsp_old, pITUVAD->ld8k.lsp_old_q, M);
  Lsp_encw_reset( pITUVAD );
  Init_exc_err( pITUVAD );

  /* For G.729B */
  /* Initialize VAD/DTX parameters */
  pITUVAD->ld8k.pastVad		= 1;
  pITUVAD->ld8k.ppastVad	= 1;
  pITUVAD->ld8k.seed		= INIT_SEED;
  vad_init( pITUVAD );
  Init_lsfq_noise();

 return;
}

/*-----------------------------------------------------------------*
 *   Functions Coder_ld8k                                          *
 *            ~~~~~~~~~~                                           *
 *  Coder_ld8k(Word16 ana[], Word16 synth[]);                      *
 *                                                                 *
 *   ->Main coder function.                                        *
 *                                                                 *
 *                                                                 *
 *  Input:                                                         *
 *                                                                 *
 *   80 speech data should have been copied to vector new_speech[].*
 *   This vector is global and is declared in this function.       *
 *                                                                 *
 *  Ouputs:                                                        *
 *                                                                 *
 *    ana[]      ->analysis parameters.                            *
 *    synth[]    ->Local synthesis (for debug purpose)             *
 *                                                                 *
 *-----------------------------------------------------------------*/

int  Coder_ld8k(
	SITUVAD *pITUVAD,
    struct SShiUn *psEn
)
{	
	/* LPC analysis */
	Word16 *ana			= pITUVAD->prm;	/* output  : Analysis parameters */
#if PETERS_DEACTIVATE_CODER
	Word16 *synth		= pITUVAD->syn;	/* output  : Local synthesis     */
#endif
	Word16 frame		= pITUVAD->frame;	/* input   : frame counter       */

  Word16 r_l[NP+1], r_h[NP+1];     /* Autocorrelations low and hi          */
  Word16 A_t[(MP1)*2];             /* A(z) unquantized for the 2 subframes */
  Word16 rc[M];                    /* Reflection coefficients.             */
  Word16 lsp_new[M];				/* LSPs at 2th subframe                 */
#if PETERS_DEACTIVATE_CODER
  Word16 lsp_new_q[M];				/* LSPs at 2th subframe                 */
#endif
  Word16 lsf_new[M];

#if PETERS_DEACTIVATE_CODER
  Word16 Aq_t[(MP1)*2];            /* A(z)   quantized for the 2 subframes */
  Word16 Ap1[MP1];                 /* A(z) with spectral expansion         */
  Word16 Ap2[MP1];                 /* A(z) with spectral expansion         */
  Word16 *A, *Aq;                  /* Pointer on A_t and Aq_t              */
  Word16 lsf_int[M];               /* Interpolated LSF 1st subframe.       */
  Word16 gamma1[2], gamma2[2];     /* Weighting factor for the 2 subframes */

#endif

  /* Other vectors */

#if PETERS_DEACTIVATE_CODER
  Word16 h1[L_SUBFR];            /* Impulse response h1[]              */
  Word16 xn[L_SUBFR];            /* Target vector for pitch search     */
  Word16 xn2[L_SUBFR];           /* Target vector for codebook search  */
  Word16 code[L_SUBFR];          /* Fixed codebook excitation          */
  Word16 y1[L_SUBFR];            /* Filtered adaptive excitation       */
  Word16 y2[L_SUBFR];            /* Filtered fixed codebook excitation */
  Word16 g_coeff[4];             /* Correlations between xn & y1       */

  Word16 g_coeff_cs[5];
  Word16 exp_g_coeff_cs[5];      /* Correlations between xn, y1, & y2
                                     <y1,y1>, -2<xn,y1>,
                                          <y2,y2>, -2<xn,y2>, 2<y1,y2> */
#endif

  /* Scalars */
  Word16 temp;
#if PETERS_DEACTIVATE_CODER
  Word16 i, j, k, i_subfr, i_gamma;
  Word16 T_op, T0, T0_min, T0_max, T0_frac;
  Word16 gain_pit, gain_code, index;
  Word32 L_temp;
#endif

#if PETERS_DEACTIVATE_CODER
  Word16 rh_nbe[MP1];             
#else
	#if OMIT_COD_CNG
		Word16 rh_nbe[MP1];             
	#else
	#endif
#endif

  Word16 lsfq_mem[MA_NP][M];
 
  /* For G.729B */
#if PETERS_DEACTIVATE_CODER
#endif
  Word16 exp_R0, Vad;
  
#if 0
	Word32 y[L_WINDOW];
	Word32 sum;
#endif
/*------------------------------------------------------------------------*
 *  - Perform LPC analysis:                                               *
 *       * autocorrelation + lag windowing                                *
 *       * Levinson_G729Borig-durbin algorithm to find a[]                *
 *       * convert a[] to lsp[]                                           *
 *       * quantize and code the LSPs                                     *
 *       * find the interpolated LSPs and convert to a[] for the 2        *
 *         subframes (both quantized and unquantized)                     *
 *------------------------------------------------------------------------*/

  /* LP analysis */
  /*Autocorr(pITUVAD->ld8k.pWindow, NP, r_h, r_l, &exp_R0);    , Autocorrelations */
  /*Autocorr_G729Bopt(pITUVAD->ld8k.pWindow, r_h, r_l, &exp_R0);*/
  Autocorr_G729Bopt(pITUVAD, psEn, r_h, r_l, &exp_R0);

#if PETERS_DEACTIVATE_CODER
  Copy(r_h, rh_nbe, MP1);
#endif /*PETERS_DEACTIVATE_CODER */
 
  /*Lag_window(NP, r_h, r_l);                     , Lag windowing    */
  Lag_window_G729Bopt(r_h, r_l);                     /* Lag windowing    */
  /*Levinson_G729Borig(r_h, r_l, &A_t[MP1], rc, &temp);     , Levinson_G729Borig Durbin  */
 Levinson_G729Bopt(r_h, r_l, &A_t[MP1], rc, &temp);     /* Levinson_G729Borig Durbin  */

  /*Az_lsp(&A_t[MP1], lsp_new, lsp_old);          , From A(z) to lsp */

  Az_lsp_G729Bopt(&A_t[MP1], lsp_new, lsp_old);          /* From A(z) to lsp */
  /* For G.729B */
  /* ------ VAD ------- */
  /*Lsp_lsf(lsp_new, lsf_new, M);*/
/*#if PETERS_DEACTIVATE_CODER*/
#if 1
  Lsp_lsf_G729Bopt(lsp_new, lsf_new);
#endif

  /*printf( "before vad\n" );*/
  vad(rc[1], lsf_new, r_h, r_l, exp_R0, pITUVAD->ld8k.pWindow, frame, 
      pITUVAD->ld8k.pastVad, pITUVAD->ld8k.ppastVad, &Vad, pITUVAD);

	/*printf( "Vad %d", Vad  );*/

#if OMIT_COD_CNG
  Update_cng(rh_nbe, exp_R0, Vad,pITUVAD);
#endif /* OMIT_COD_CNG*/

#if PETERS_DEACTIVATE_CODER
  /*--------------------------------------------------------------------*
   * Find interpolated LPC parameters in all subframes (unquantized)    *
   * The interpolated parameters are in array A_t[] of size (M+1)*4     *
   *--------------------------------------------------------------------*/
  Int_lpc(lsp_old, lsp_new, lsf_int, lsf_new,  A_t);
  for (i=0; i<M; i++) lsp_old[i] = lsp_new[i];

  /*----------------------------------------------------------------------*
  * - Find the weighting factors                                         *
  *----------------------------------------------------------------------*/
  perc_var(gamma1, gamma2, lsf_int, lsf_new, rc, pITUVAD);

 /*----------------------------------------------------------------------*
  * - Find the weighted input speech w_sp[] for the whole speech frame   *
  *----------------------------------------------------------------------*/
  Weight_Az(&A_t[0], gamma1[0], M, Ap1);
  Weight_Az(&A_t[0], gamma2[0], M, Ap2);
  Residu(Ap1, &(pITUVAD->ld8k.pSpeech[0]), &(pITUVAD->ld8k.pWsp[0]), L_SUBFR);
  Syn_filt(Ap2, &(pITUVAD->ld8k.pWsp[0]), &(pITUVAD->ld8k.pWsp[0]), L_SUBFR, pITUVAD->ld8k.mem_w, 1);

  Weight_Az(&A_t[MP1], gamma1[1], M, Ap1);
  Weight_Az(&A_t[MP1], gamma2[1], M, Ap2);
  Residu(Ap1, &(pITUVAD->ld8k.pSpeech[L_SUBFR]), &(pITUVAD->ld8k.pWsp[L_SUBFR]), L_SUBFR);
  Syn_filt(Ap2, &(pITUVAD->ld8k.pWsp[L_SUBFR]), &(pITUVAD->ld8k.pWsp[L_SUBFR]), L_SUBFR, pITUVAD->ld8k.mem_w, 1);
#endif

  /* ---------------------- */
  /* Case of Inactive frame */
  /* ---------------------- */ 
 

  if ((Vad == 0) && (pITUVAD->vad_enable == 1)){
    Get_freq_prev(lsfq_mem, pITUVAD);
#if OMIT_COD_CNG
    Cod_cng(pITUVAD->ld8k.pExc, pITUVAD->ld8k.pastVad, pITUVAD->ld8k.lsp_old_q, Aq_t, ana, lsfq_mem, &(pITUVAD->ld8k.seed), pITUVAD);
#endif /* OMIT_COD_CNG*/


#if PETERS_DEACTIVATE_CODER

	Update_freq_prev(lsfq_mem, pITUVAD);
    pITUVAD->ld8k.ppastVad	= pITUVAD->ld8k.pastVad;
    pITUVAD->ld8k.pastVad	= Vad;

    /* UPDATE wsp, mem_w, mem_syn, mem_err, and mem_w0 */
    A  = A_t;     /* pointer to interpolated LPC parameters           */
    Aq = Aq_t;    /* pointer to interpolated quantized LPC parameters */
    i_gamma = 0;
    for(i_subfr=0; i_subfr < L_FRAME; i_subfr += L_SUBFR) {
      Weight_Az(A, gamma1[i_gamma], M, Ap1);
      Weight_Az(A, gamma2[i_gamma], M, Ap2);
      i_gamma = add(i_gamma,1);

      /* update mem_syn */
      Syn_filt(Aq, &(pITUVAD->ld8k.pExc[i_subfr]), &synth[i_subfr], L_SUBFR, pITUVAD->ld8k.mem_syn, 1);

      /* update mem_w0 */
      for (i=0; i<L_SUBFR; i++)
        pITUVAD->ld8k.pError[i] = sub(pITUVAD->ld8k.pSpeech[i_subfr+i], synth[i_subfr+i]);
      Residu(Ap1, pITUVAD->ld8k.pError, xn, L_SUBFR);
      Syn_filt(Ap2, xn, xn, L_SUBFR, pITUVAD->ld8k.mem_w0, 1);

      /* update mem_err */
      for (i = L_SUBFR-M, j = 0; i < L_SUBFR; i++, j++)
        pITUVAD->ld8k.mem_err[j] = pITUVAD->ld8k.pError[i];
       
      A  += MP1;
      Aq += MP1;
#endif
    }

#if PETERS_DEACTIVATE_CODER
    pITUVAD->ld8k.sharp = SHARPMIN;
    
    /* Update memories for next frames */
    Copy(&(pITUVAD->oldSpeech[L_FRAME]), &(pITUVAD->oldSpeech[0]), L_TOTAL-L_FRAME);
    Copy(&(pITUVAD->ld8k.oldWsp[L_FRAME]), &(pITUVAD->ld8k.oldWsp[0]), PIT_MAX);
    Copy(&(pITUVAD->ld8k.old_exc[L_FRAME]), &(pITUVAD->ld8k.old_exc[0]), PIT_MAX+L_INTERPOL);
    
    return (int)Vad;

  }  /* End of inactive frame case */
#endif /*PETERS_DEACTIVATE_CODER*/


  /* -------------------- */
  /* Case of Active frame */
  /* -------------------- */
  
  /* Case of active frame */
  *ana++ = 1;
  pITUVAD->ld8k.seed		= INIT_SEED;
  pITUVAD->ld8k.ppastVad	= pITUVAD->ld8k.pastVad;
  pITUVAD->ld8k.pastVad		= Vad;
  

#if PETERS_DEACTIVATE_CODER
  /* LSP quantization */
  /*Qua_lsp(lsp_new, lsp_new_q, ana, pITUVAD);		// Peter: apparently not needed for VAD!*/
  Qua_lsp_AnnA_opt(lsp_new, lsp_new_q, ana, pITUVAD);		/* Peter: apparently not needed for VAD!*/
 ana += 2;    /* Advance analysis parameters pointer */ 

  /*--------------------------------------------------------------------*
   * Find interpolated LPC parameters in all subframes (quantized)      *
   * The interpolated parameters are in array Aq_t[] of size (M+1)*4    *
   *--------------------------------------------------------------------*/
  /*Int_qlpc( pITUVAD->ld8k.lsp_old_q, lsp_new_q, Aq_t);*/
  Int_qlpc_G729Bopt( pITUVAD->ld8k.lsp_old_q, lsp_new_q, Aq_t);
  for(i=0; i<M; i++) pITUVAD->ld8k.lsp_old_q[i] = lsp_new_q[i];

 /*----------------------------------------------------------------------*
  * - Find the open-loop pitch delay                                     *
  *----------------------------------------------------------------------*/
  T_op = Pitch_ol(pITUVAD->ld8k.pWsp, PIT_MIN, PIT_MAX, L_FRAME);

  /* Range for closed loop pitch search in 1st subframe */

  T0_min = sub(T_op, 3);
  if (sub(T0_min,PIT_MIN)<0) {
    T0_min = PIT_MIN;
  }

  T0_max = add(T0_min, 6);
  if (sub(T0_max ,PIT_MAX)>0)
  {
     T0_max = PIT_MAX;
     T0_min = sub(T0_max, 6);
  }

 /*------------------------------------------------------------------------*
  *          Loop for every subframe in the analysis frame                 *
  *------------------------------------------------------------------------*
  *  To find the pitch and innovation parameters. The subframe size is     *
  *  L_SUBFR and the loop is repeated 2 times.                             *
  *     - find the weighted LPC coefficients                               *
  *     - find the LPC residual signal res[]                               *
  *     - compute the target signal for pitch search                       *
  *     - compute impulse response of weighted synthesis filter (h1[])     *
  *     - find the closed-loop pitch parameters                            *
  *     - encode the pitch delay                                           *
  *     - update the impulse response h1[] by including fixed-gain pitch   *
  *     - find target vector for codebook search                           *
  *     - codebook search                                                  *
  *     - encode codebook address                                          *
  *     - VQ of pitch and codebook gains                                   *
  *     - find synthesis speech                                            *
  *     - update states of weighting filter                                *
  *------------------------------------------------------------------------*/

  A  = A_t;     /* pointer to interpolated LPC parameters           */
  Aq = Aq_t;    /* pointer to interpolated quantized LPC parameters */

  i_gamma = 0;
  for (i_subfr = 0;  i_subfr < L_FRAME; i_subfr += L_SUBFR)
  {

    /*---------------------------------------------------------------*
     * Find the weighted LPC coefficients for the weighting filter.  *
     *---------------------------------------------------------------*/

    Weight_Az(A, gamma1[i_gamma], M, Ap1);
    Weight_Az(A, gamma2[i_gamma], M, Ap2);
    i_gamma = add(i_gamma,1);

    /*---------------------------------------------------------------*
     * Compute impulse response, h1[], of weighted synthesis filter  *
     *---------------------------------------------------------------*/

    for (i = 0; i <= M; i++) {
        pITUVAD->ld8k.ai_zero[i] = Ap1[i];
    }

    Syn_filt(Aq, pITUVAD->ld8k.ai_zero, h1, L_SUBFR, pITUVAD->ld8k.pZero, 0);
    Syn_filt(Ap2, h1, h1, L_SUBFR, pITUVAD->ld8k.pZero, 0);

   /*------------------------------------------------------------------------*
    *                                                                        *
    *          Find the target vector for pitch search:                      *
    *          ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~                       *
    *                                                                        *
    *              |------|  res[n]                                          *
    *  speech[n]---| A(z) |--------                                          *
    *              |------|       |   |--------| error[n]  |------|          *
    *                    zero -- (-)--| 1/A(z) |-----------| W(z) |-- target *
    *                    exc          |--------|           |------|          *
    *                                                                        *
    * Instead of subtracting the zero-input response of filters from         *
    * the weighted input speech, the above configuration is used to          *
    * compute the target vector. This configuration gives better performance *
    * with fixed-point implementation. The memory of 1/A(z) is updated by    *
    * filtering (res[n]-exc[n]) through 1/A(z), or simply by subtracting     *
    * the synthesis speech from the input speech:                            *
    *    error[n] = speech[n] - syn[n].                                      *
    * The memory of W(z) is updated by filtering error[n] through W(z),      *
    * or more simply by subtracting the filtered adaptive and fixed          *
    * codebook excitations from the target:                                  *
    *     target[n] - gain_pit*y1[n] - gain_code*y2[n]                       *
    * as these signals are already available.                                *
    *                                                                        *
    *------------------------------------------------------------------------*/


    Residu(Aq, &(pITUVAD->ld8k.pSpeech[i_subfr]), &(pITUVAD->ld8k.pExc[i_subfr]), L_SUBFR);   /* LPC residual */

    Syn_filt(Aq, &(pITUVAD->ld8k.pExc[i_subfr]), pITUVAD->ld8k.pError, L_SUBFR, pITUVAD->ld8k.mem_err, 0);

    Residu(Ap1, pITUVAD->ld8k.pError, xn, L_SUBFR);

    Syn_filt(Ap2, xn, xn, L_SUBFR, pITUVAD->ld8k.mem_w0, 0);    /* target signal xn[]*/

    /*----------------------------------------------------------------------*
     *                 Closed-loop fractional pitch search                  *
     *----------------------------------------------------------------------*/

    T0 = Pitch_fr3(&(pITUVAD->ld8k.pExc[i_subfr]), xn, h1, L_SUBFR, T0_min, T0_max,
                               i_subfr, &T0_frac);

    index = Enc_lag3(T0, T0_frac, &T0_min, &T0_max,PIT_MIN,PIT_MAX,i_subfr);

    *ana++ = index;
    if (i_subfr == 0) {
      *ana++ = Parity_Pitch(index);
    }

   /*-----------------------------------------------------------------*
    *   - find unity gain pitch excitation (adaptive codebook entry)  *
    *     with fractional interpolation.                              *
    *   - find filtered pitch exc. y1[]=exc[] convolve with h1[])     *
    *   - compute pitch gain and limit between 0 and 1.2              *
    *   - update target vector for codebook search                    *
    *   - find LTP residual.                                          *
    *-----------------------------------------------------------------*/

    /*Pred_lt_3_G729Borig(&(pITUVAD->ld8k.pExc[i_subfr]), T0, T0_frac, L_SUBFR);*/
    /*Pred_lt_3_G729Bopt(&(pITUVAD->ld8k.pExc[i_subfr]), T0, T0_frac, L_SUBFR);*/
    Pred_lt_3_G729Bopt(&(pITUVAD->ld8k.pExc[i_subfr]), T0, T0_frac);
    
    Convolve(&(pITUVAD->ld8k.pExc[i_subfr]), h1, y1, L_SUBFR);

    gain_pit = G_pitch(xn, y1, g_coeff, L_SUBFR);

    /* clip pitch gain if taming is necessary */
	temp = test_err(T0, T0_frac, pITUVAD);

    if( temp == 1){
      if (sub(gain_pit, GPCLIP) > 0) {
        gain_pit = GPCLIP;
      }
    }

    /* xn2[i]   = xn[i] - y1[i] * gain_pit  */

    for (i = 0; i < L_SUBFR; i++)
    {
      L_temp = L_mult(y1[i], gain_pit);
      L_temp = L_shl(L_temp, 1);               /* gain_pit in Q14 */
      xn2[i] = sub(xn[i], extract_h(L_temp));
    }


   /*-----------------------------------------------------*
    * - Innovative codebook search.                       *
    *-----------------------------------------------------*/

	/*index = ACELP_Codebook(xn2, h1, T0, pITUVAD->ld8k.sharp, i_subfr, code, y2, &i);*/
	index = ACELP_Codebook(xn2, h1, T0, pITUVAD->ld8k.sharp, i_subfr, code, y2, &i, &(pITUVAD->ld8k.extra) );
    *ana++ = index;        /* Positions index */
    *ana++ = i;            /* Signs index     */


   /*-----------------------------------------------------*
    * - Quantization of gains.                            *
    *-----------------------------------------------------*/

    g_coeff_cs[0]     = g_coeff[0];                   /* <y1,y1> */
    exp_g_coeff_cs[0] = negate(g_coeff[1]);           /* Q-Format:XXX -> JPN  */
    g_coeff_cs[1]     = negate(g_coeff[2]);           /* (xn,y1) -> -2<xn,y1> */
    exp_g_coeff_cs[1] = negate(add(g_coeff[3], 1));   /* Q-Format:XXX -> JPN  */

    Corr_xy2( xn, y1, y2, g_coeff_cs, exp_g_coeff_cs );  /* Q0 Q0 Q12 ^Qx ^Q0 */
                         /* g_coeff_cs[3]:exp_g_coeff_cs[3] = <y2,y2>   */
                         /* g_coeff_cs[4]:exp_g_coeff_cs[4] = -2<xn,y2> */
                         /* g_coeff_cs[5]:exp_g_coeff_cs[5] = 2<y1,y2>  */

    *ana++ = Qua_gain(code, g_coeff_cs, exp_g_coeff_cs,
                      L_SUBFR, &gain_pit, &gain_code, temp);

   /*------------------------------------------------------------*
    * - Update pitch sharpening "sharp" with quantized gain_pit  *
    *------------------------------------------------------------*/

    pITUVAD->ld8k.sharp = gain_pit;
    if (sub(pITUVAD->ld8k.sharp, SHARPMAX) > 0) { pITUVAD->ld8k.sharp = SHARPMAX;         }
    if (sub(pITUVAD->ld8k.sharp, SHARPMIN) < 0) { pITUVAD->ld8k.sharp = SHARPMIN;         }

   /*------------------------------------------------------*
    * - Find the total excitation                          *
    * - find synthesis speech corresponding to exc[]       *
    * - update filters memories for finding the target     *
    *   vector in the next subframe                        *
    *   (update error[-m..-1] and mem_w_err[])             *
    *   update error function for taming process           *
    *------------------------------------------------------*/
    for (i = 0; i < L_SUBFR;  i++)
    {
      /* exc[i] = gain_pit*exc[i] + gain_code*code[i]; */
      /* exc[i]  in Q0   gain_pit in Q14               */
      /* code[i] in Q13  gain_cod in Q1                */

      L_temp = L_mult((pITUVAD->ld8k.pExc[i+i_subfr]), gain_pit);
      L_temp = L_mac(L_temp, code[i], gain_code);
      L_temp = L_shl(L_temp, 1);
		pITUVAD->ld8k.pExc[i+i_subfr] = round(L_temp);
    }

    update_exc_err(gain_pit, T0, pITUVAD);

    Syn_filt(Aq, &(pITUVAD->ld8k.pExc[i_subfr]), &synth[i_subfr], L_SUBFR, pITUVAD->ld8k.mem_syn, 1);

    for (i = L_SUBFR-M, j = 0; i < L_SUBFR; i++, j++)
    {
      pITUVAD->ld8k.mem_err[j] = sub(pITUVAD->ld8k.pSpeech[i_subfr+i], synth[i_subfr+i]);
      temp       = extract_h(L_shl( L_mult(y1[i], gain_pit),  1) );
      k          = extract_h(L_shl( L_mult(y2[i], gain_code), 2) );
      pITUVAD->ld8k.mem_w0[j]  = sub(xn[i], add(temp, k));
    }

    A  += MP1;           /* interpolated LPC parameters for next subframe */
    Aq += MP1;

  }
#endif /* PETERS_DEACTIVATE_CODER*/

 /*--------------------------------------------------*
  * Update signal for next frame.                    *
  * -> shift to the left by L_FRAME:                 *
  *     speech[], wsp[] and  exc[]                   *
  *--------------------------------------------------*/

    Copy(&(pITUVAD->oldSpeech[L_FRAME]), &(pITUVAD->oldSpeech[0]), L_TOTAL-L_FRAME);
	Copy(&(pITUVAD->ld8k.oldWsp[L_FRAME]), &(pITUVAD->ld8k.oldWsp[0]), PIT_MAX);
	Copy(&(pITUVAD->ld8k.old_exc[L_FRAME]), &(pITUVAD->ld8k.old_exc[0]), PIT_MAX+L_INTERPOL);

  return (int)Vad;
}

/*******************************************************************************************************/
/*******************************************************************************************************/
/*******************************************************************************************************/



/*---------------------------------------------------------------------------*
 * routine  corr_xy2()                                                       *
 * ~~~~~~~~~~~~~~~~~~~~                                                      *
 * Find the correlations between the target xn[], the filtered adaptive      *
 * codebook excitation y1[], and the filtered 1st codebook innovation y2[].  *
 *   g_coeff[2]:exp_g_coeff[2] = <y2,y2>                                     *
 *   g_coeff[3]:exp_g_coeff[3] = -2<xn,y2>                                   *
 *   g_coeff[4]:exp_g_coeff[4] = 2<y1,y2>                                    *
 *---------------------------------------------------------------------------*/
#if PETERS_DEACTIVATE_CODER
void Corr_xy2(
      Word16 xn[],           /* (i) Q0  :Target vector.                  */
      Word16 y1[],           /* (i) Q0  :Adaptive codebook.              */
      Word16 y2[],           /* (i) Q12 :Filtered innovative vector.     */
      Word16 g_coeff[],      /* (o) Q[exp]:Correlations between xn,y1,y2 */
      Word16 exp_g_coeff[]   /* (o)       :Q-format of g_coeff[]         */
)
{
      Word16   i,exp;
      Word16   exp_y2y2,exp_xny2,exp_y1y2;
      Word16   y2y2,    xny2,    y1y2;
      Word32   L_acc;
      Word16   scaled_y2[L_SUBFR];       /* Q9 */

      /*------------------------------------------------------------------*
       * Scale down y2[] from Q12 to Q9 to avoid overflow                 *
       *------------------------------------------------------------------*/

      for(i=0; i<L_SUBFR; i++)
         scaled_y2[i] = shr(y2[i], 3);

      /* Compute scalar product <y2[],y2[]> */

      L_acc = 1;                       /* Avoid case of all zeros */
      for(i=0; i<L_SUBFR; i++)
         L_acc = L_mac(L_acc, scaled_y2[i], scaled_y2[i]);    /* L_acc:Q19 */

      exp      = (Word16)norm_l(L_acc);
      y2y2     = round( L_shl(L_acc, exp) );
      exp_y2y2 = add(exp, 19-16);                          /* Q[19+exp-16] */

      g_coeff[2]     = y2y2;
      exp_g_coeff[2] = exp_y2y2;

      /* Compute scalar product <xn[],y2[]> */

      L_acc = 1;                       /* Avoid case of all zeros */
      for(i=0; i<L_SUBFR; i++)
         L_acc = L_mac(L_acc, xn[i], scaled_y2[i]);           /* L_acc:Q10 */

      exp      = (Word16)norm_l(L_acc);
      xny2     = round( L_shl(L_acc, exp) );
      exp_xny2 = add(exp, 10-16);                          /* Q[10+exp-16] */

      g_coeff[3]     = negate(xny2);
      exp_g_coeff[3] = sub(exp_xny2,1);                   /* -2<xn,y2> */

      /* Compute scalar product <y1[],y2[]> */

      L_acc = 1;                       /* Avoid case of all zeros */
      for(i=0; i<L_SUBFR; i++)
         L_acc = L_mac(L_acc, y1[i], scaled_y2[i]);           /* L_acc:Q10 */

      exp      = (Word16)norm_l(L_acc);
      y1y2     = round( L_shl(L_acc, exp) );
      exp_y1y2 = add(exp, 10-16);                          /* Q[10+exp-16] */

      g_coeff[4]     = y1y2;
      exp_g_coeff[4] = sub(exp_y1y2,1);    ;                /* 2<y1,y2> */

      return;
}
#endif /*PETERS_DEACTIVATE_CODER*/

#if NEVER_USE_THIS
static void Autocorr_AnnA_opt(
  const Word16 *x,      /* (i)    : Input signal                      */
  Word16 r_hl[]         /* (o)    : Autocorrelations  (msb+lsb)           */
)
{
  extern const Word16 SHLIB_LOCAL_SYMBOL hamwindow[L_WINDOW];
  int i, norm;
  Word32 y[L_WINDOW];
  Word32 sum;

  /* Windowing of signal */
  sum = 1;
  for(i=0; i<L_WINDOW; i++) {
    y[i] = (*x++ * hamwindow[i]+0x4000)>>15;
    sum += (y[i] * y[i]) << 1;

    /* Compute r[0] and test for overflow */
    if(unlikely(sum < 0)) {
        int j;
        /* If overflow divide y[] by 4 */
        sum = 0;
        j = 0;
        do {
            y[j] >>= 2;
            sum += y[j] * y[j];
        }while(++j <= i);
        for(; j<L_WINDOW; ++j) {
            y[j] = (*x++ * hamwindow[j]+0x4000)>>17;
            sum += y[j] * y[j];
        }
        sum = (sum << 1) + 1;
        break;
    }
  }

  /* Normalization of r[0] */
  norm = norm_l(sum);
  sum <<= norm++;
  L_Extract(sum, &r_hl[0], &r_hl[MP1]);     /* Put in DPF format (see oper_32b) */

  /* r[1] to r[m] */
  for (i = 1; i <= M; i++)
  {
    Word32 x, *p1, *p2;
    int j;

    p1 = y;
    p2 = y + i;
    sum = 0;
    j = 0;
    do {
      sum += *p1++ * *p2++;
    }while(++j < L_WINDOW-i);
	sum <<= norm;

    L_Extract(sum, &r_hl[i], &r_hl[i+MP1]);
    x = r_hl[i] * lag_h_G729B[i-1] +
        ((r_hl[i] * lag_l_G729B[i-1]) >> 15) +
        ((r_hl[i+MP1] * lag_h_G729B[i-1]) >> 15);
    L_Extract(x << 1, &r_hl[i], &r_hl[i+MP1]);
  }
}
#endif /* NEVER_USE_THIS*/



void Autocorr_G729Bopt(
  SITUVAD  *pITUVAD,	/* (i)    : VAD-struct                      */
  struct SShiUn *psEn,
  Word16 	r_h[],		/* (o)    : Autocorrelations  (msb)           */
  Word16 	r_l[],		/* (o)    : Autocorrelations  (lsb)           */
  Word16   *exp_R0
)
{
  extern const Word16 SHLIB_LOCAL_SYMBOL hamwindow[L_WINDOW];
  Word16 i, j;
  Word32 y[L_WINDOW];
  Word32 sum;
  int norm;
#if LOCAL_OVERFLOW
  Flag Overflow;
#else
  extern Flag Overflow;
#endif
	Word16	hamShifts	= 15;		/* number of repititions due to overflows*/
	const Word16 * pHamwindow	= NULL;
	Word16 * px			= NULL;
	Word32 * py			= NULL;
	Word32 * py0		= NULL;
	Word32 * py1		= NULL;
	Word32 * py0Reset	= NULL;
	Word32 * py1Reset	= NULL;

	Word16 * pr_h		= NULL;
	Word16 * pr_l		= NULL;
	
	Word16	*x			= pITUVAD->ld8k.pWindow;   /* (i)    : Input signal                      */


  	/* Compute r[0] and test for overflow */

	/* should exp_R0 be initialized to 2 ??? */
	*exp_R0 	= 1;    
	i			= 0;
	sum			= 1;                   /* Avoid case of all zeros */
	Overflow	= 0;

#if 1 /* 2005-12-23_1325*/
	px			= &x[0];
	py			= &y[0];
	pHamwindow	= hamwindow;
	do{ 
		j			= 0;
		do{
			/*y[i]		= ( x[i] * hamwindow[i] + 0x00004000 ) >> hamShifts ;*/
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py ) << 1; ++py;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py ) << 1; ++py;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py ) << 1; ++py;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py ) << 1; ++py;
			i += 4;
		}while( i < L_WINDOW && sum >= 0 );

		Overflow	= ( sum < 0 );

		if( sum < 0 ){
#if defined(CONFLICT_WITH_TEST_VECTORS)
			sum		   -= ( y[i-1] * y[i-1] ) << 1;
			sum		   -= ( y[i-2] * y[i-2] ) << 1;
			sum		   -= ( y[i-3] * y[i-3] ) << 1;
			sum		   -= ( y[i-4] * y[i-4] ) << 1;
			sum		  >>= 3;
#else /*--- #if defined(CONFLICT_WITH_TEST_VECTORS) ---*/
			sum = 1;
			for( j = 0; j < i; j++ ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			sum <<= 1;
#endif /*--- #else ---*/ /*--- #if defined(CONFLICT_WITH_TEST_VECTORS) ---*/
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
#endif


#if 0 /* 2004-12-23_1505, keine Verschnellerung durch summand*/
	px			= &x[0];
	py			= &y[0];
	pHamwindow	= hamwindow;
	do{ 
		/*Overflow	= 0;*/
		j			= 0;
		while( i < L_WINDOW && sum >= 0 ){
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			summand	   += *py * *py++;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			summand	   += *py * *py++;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			summand	   += *py * *py++;
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py++ + summand ) << 1;
			summand		= 0;
			i += 4;
		};

		Overflow	= ( sum < 0 );

		if( sum < 0 ){
#if CONFLICT_WITH_TEST_VECTORS
			sum		   -= ( y[i-1] * y[i-1] ) << 1;
			sum		  >>= 3;
#else
			sum = 1;
			for( j = 0; j < i; j++ ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			sum <<= 1;
#endif
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
#endif

#if 0 /* 2005-12-22_1742*/
	px			= &x[0];
	py			= &y[0];
	pHamwindow	= hamwindow;
	do{ 
		/*Overflow	= 0;*/
		j			= 0;
		do{
			/*y[i]		= ( x[i] * hamwindow[i] + 0x00004000 ) >> hamShifts ;*/
			*py			= ( *px++ * *pHamwindow++ + 0x00004000 ) >> hamShifts ;
			sum		   += ( *py * *py++ ) << 1;
			i++;
		}while( i < L_WINDOW && sum >= 0 );

		Overflow	= ( sum < 0 );

		if( sum < 0 ){
#if CONFLICT_WITH_TEST_VECTORS
			sum		   -= ( y[i-1] * y[i-1] ) << 1;
			sum		  >>= 3;
#else
			sum = 1;
			for( j = 0; j < i; j++ ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			sum <<= 1;
#endif
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
#endif

#if 0 /* 2005-12-21_1516*/
	do{ 
		/*Overflow	= 0;*/
		j			= 0;
		do{
			y[i]		= ( x[i] * hamwindow[i] + 0x00004000 ) >> hamShifts ;
			sum		   += ( y[i] * y[i] ) << 1;
			Overflow	= ( sum < 0 );
			i++;
		}while( i < L_WINDOW && !Overflow );

		if(Overflow != 0){
			printf( "." );
#if CONFLICT_WITH_TEST_VECTORS
			sum		   -= ( y[i-1] * y[i-1] ) << 1;
			sum		  >>= 3;
#else
			sum = 1;
			for( j = 0; j < i; j++ ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			sum <<= 1;
#endif
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
#endif
 
#if 0 /* 2005-12-21_1334*/
	do{ 
		Overflow	= 0; 
		j			= 0;
		do{
			y[i]		= ( x[i] * hamwindow[i] + 0x00004000 ) >> hamShifts ;
			sum		   += ( y[i] * y[i] ) << 1;
			Overflow	= ( sum < 0 );
			i++;
		}while( i < L_WINDOW && !Overflow );
		/*Overflow = 0; // changes the coding behaviour but does not improve performance significantly*/
		if(Overflow != 0){
			sum = 1;
			for( j = 0; j < i; j++ ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			/*printf( "*" );*/
			sum <<= 1;
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
#endif
 
#if 0 /* 2005-01-18_2010, Test: do not add all samples*/
	/* Result: The test vectors are not reproduced correctly and*/
	/*  not all VAD decisions are correct*/
	do{ 
		Overflow	= 0; 
		j			= 0;
		do{
			y[i]		= ( x[i] * hamwindow[i] + 0x00004000 ) >> hamShifts ;
			sum		   += ( y[i] * y[i] ) << 1;
			Overflow	= ( sum < 0 );
			/*i++;*/
			i += 2;
		/*}while( i < L_WINDOW && !Overflow );*/
		}while( i < (L_WINDOW / 2) && !Overflow );
		/*Overflow = 0; // changes the coding behaviour but does not improve performance significantly*/
		if(Overflow != 0){
			sum = 1;
			/*for( j = 0; j < i; j++ ){*/
			for( j = 0; j < i; j += 2 ){
				y[j] >>= 2;
				sum	  += y[j] * y[j];	/* I assume that no overflow occurs here*/
			}
			/*printf( "*" );*/
			sum <<= 1;
			*exp_R0		+= 4;
			hamShifts	+= 2;
		}
	}while (Overflow != 0);
	sum *= 2;	/* new!*/
#endif



#if 1 
	/* Normalization of r[0] */
	norm = norm_l(sum);

	/* calculation of 10 ms frame energy for G711-SID information */
	/*  (not part of G729B)*/
	psEn->man	= sum;
	psEn->exp	= *exp_R0;
	DivideShiUn( psEn, L_WINDOW );	/* devide by number of samples*/
	/*printf( "man %d exp %d\n", pThis->psEn->man, pThis->psEn->exp );*/
		
	sum  <<= norm;
	pr_h	= &r_h[0];
	pr_l	= &r_l[0];
	/*L_Extract(sum, &r_h[0], &r_l[0]);     , Put in DPF format (see oper_32b) */
	L_Extract( sum, pr_h++, pr_l++ );			/* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;
	

	/* r[1] to r[NP] */

	py0Reset	= &y[0];
	py1Reset	= py0Reset;
	for (i = 1; i <= NP; i++){
		sum = 0;
		py0 = py0Reset;
		py1 = ++py1Reset;
		for(j=0; j < L_WINDOW_MIN_NP_DIV6; j++){
			sum	+= *py0++ * *py1++;		sum	+= *py0++ * *py1++;
			sum	+= *py0++ * *py1++;		sum	+= *py0++ * *py1++;
			sum	+= *py0++ * *py1++;		sum	+= *py0++ * *py1++;
		}
		for(j=0; j< NP - i; j++)
			sum	+= *py0++ * *py1++;
		sum <<= norm + 1;
		L_Extract( sum, pr_h++, pr_l++ );
	}
	return;
#endif

#if 0 /* 2005-12-23_1604*/
	/* Normalization of r[0] */
	norm = norm_l(sum);
	sum  <<= norm;
	pr_h	= &r_h[0];
	pr_l	= &r_l[0];
	L_Extract( sum, pr_h++, pr_l++ );			/* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;

	/* r[1] to r[NP] */

	py0Reset	= &y[0];
	py1Reset	= py0Reset;
	for (i = 1; i <= NP; i++){
		sum = 0;
		py0 = py0Reset;
		py1 = ++py1Reset;

		/*for(j=0; j<L_WINDOW-i; j++)*/
		/*	sum	+= *py0++ * *py1++;*/
		if( i & 1 ){
			for( j = 0; j < ( L_WINDOW - i - 1 ) >> 1; j++){
				sum	+= *py0++ * *py1++;
				sum	+= *py0++ * *py1++;
			}
			sum	+= *py0++ * *py1++;
		}
		else{
			for( j = 0; j < ( L_WINDOW - i ) >> 1; j++ ){
				sum	+= *py0++ * *py1++;
				sum	+= *py0++ * *py1++;
			}
		}
		
		sum <<= norm + 1;
		L_Extract( sum, pr_h++, pr_l++ );
	}
	return;
#endif

#if 0 /* 2004-12-23_1503*/
	/* Normalization of r[0] */
	norm = norm_l(sum);
	sum  <<= norm;
	pr_h	= &r_h[0];
	pr_l	= &r_l[0];
	/*L_Extract(sum, &r_h[0], &r_l[0]);     , Put in DPF format (see oper_32b) */
	L_Extract( sum, pr_h++, pr_l++ );			/* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;

	/* r[1] to r[NP] */

	py0Reset	= &y[0];
	py1Reset	= py0Reset;
	for (i = 1; i <= NP; i++){
		sum = 0;
		py0 = py0Reset;
		/*py1 = &y[i];*/
		py1 = ++py1Reset;
		for(j=0; j<L_WINDOW-i; j++)
			/*sum += y[j] * y[j+i]; */
			sum	+= *py0++ * *py1++;
		sum <<= norm + 1;
		/*L_Extract(sum, &r_h[i], &r_l[i]);*/
		L_Extract( sum, pr_h++, pr_l++ );
	}
	return;
#endif

#if 0 /* 2004-12-22_1420*/
	/* Normalization of r[0] */
	norm = norm_l(sum);
	sum  <<= norm;
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;

	/* r[1] to r[NP] */


	py0Reset	= &y[0];
	py1Reset	= py0Reset;
	for (i = 1; i <= NP; i++){
		sum = 0;
		py0 = py0Reset;
		/*py1 = &y[i];*/
		py1 = ++py1Reset;
		for(j=0; j<L_WINDOW-i; j++)
			/*sum += y[j] * y[j+i]; */
			sum	+= *py0++ * *py1++;
		sum <<= norm + 1;
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
#endif

#if 0 /* 2004-12-22_1149*/
	/* Normalization of r[0] */
	norm = norm_l(sum);
	sum  <<= norm;
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;

	/* r[1] to r[NP] */

	for (i = 1; i <= NP; i++){
		sum = 0;
		for(j=0; j<L_WINDOW-i; j++)
			sum += y[j] * y[j+i]; 
		sum <<= norm + 1;
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
#endif


#if 0 /* 2004-12-22_1149*/
	/* Normalization of r[0] */
	norm = norm_l(sum);
	sum  <<= norm;
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = *exp_R0 - norm;

	/* r[1] to r[NP] */

	for (i = 1; i <= NP; i++){
		sum = 0;
		for(j=0; j<L_WINDOW-i; j++)
			sum += y[j] * y[j+i]; 
		sum <<= norm + 1;
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
#endif

#if 0
/* Normalization of r[0] */
  norm = norm_l(sum);
  /**exp_R0 = *exp_R0 - norm;*/
  sum <<= norm++;
  L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */

  /* r[1] to r[m] */
  for (i = 1; i <= NP; i++)
  {
    Word32 x, *p1, *p2;
    int j;

    p1 = y;
    p2 = y + i;
    sum = 0;
    j = 0;
    do {
      sum += *p1++ * *p2++;
    }while(++j < L_WINDOW-i);
	sum <<= norm;

    L_Extract(sum, &r_h[i], &r_l[i]);
    x = r_h[i] * lag_h_G729B[i-1] +
        ((r_h[i] * lag_l_G729B[i-1]) >> 15) +
        ((r_l[i] * lag_h_G729B[i-1]) >> 15);
    L_Extract(x << 1, &r_h[i], &r_l[i]);
  }
	return;

#endif

#if 0
	/* Normalization of r[0] */
	norm = /*(Word16)*/norm_l(sum);
	sum  = L_shl(sum, norm);
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = sub(*exp_R0, norm);

	/* r[1] to r[NP] */

	for (i = 1; i <= NP; i++){
		sum = 0;
		for(j=0; j<L_WINDOW-i; j++)
			sum = L_mac(sum, y[j], y[j+i]);

		sum = L_shl(sum, norm);
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
#endif

}


#if 0
void Autocorr_G729Bopt(
  Word16 x[],      /* (i)    : Input signal                      */
  Word16 r_h[],    /* (o)    : Autocorrelations  (msb)           */
  Word16 r_l[],    /* (o)    : Autocorrelations  (lsb)           */
  Word16 *exp_R0
)
{
  Word16 i, j, norm;
  Word32 y[L_WINDOW];
  Word32 sum;

#if LOCAL_OVERFLOW
  Flag Overflow;
#else
  extern Flag Overflow;
#endif
	Word16			reps	= 0;		/* number of repititions due to overflows*/
  	/* Compute r[0] and test for overflow */

	/* should exp_R0 be initialized to 2 ??? */
	*exp_R0 = 1;    

	do{
		Overflow	= 0;
		sum			= 1;                   /* Avoid case of all zeros */
		for(i=0; i<L_WINDOW; i++){
			y[i]		= ((Word32) x[i] * (Word32)hamwindow[i] + 0x00004000) 
							>> ( 15 + 2 * reps ) ;
			sum		   += (y[i] * y[i]) << 1;
			Overflow	= ( sum < 0 ) || Overflow;
		}



		if(Overflow != 0){
			for(i=0; i<L_WINDOW; i++){
				y[i] = y[i] >> 2;
 			}
			*exp_R0 += 4;
			reps++;
			Overflow = 1;
		}
	}while (Overflow != 0);

	/* Normalization of r[0] */

	norm = (Word16)norm_l(sum);
	sum  = L_shl(sum, norm);
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = sub(*exp_R0, norm);

	/* r[1] to r[NP] */

	for (i = 1; i <= NP; i++){
		sum = 0;
		for(j=0; j<L_WINDOW-i; j++)
			sum = L_mac(sum, y[j], y[j+i]);

		sum = L_shl(sum, norm);
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
}
#endif

#if 0
void Autocorr_G729Bopt(
  Word16 x[],      /* (i)    : Input signal                      */
  /*Word16 m,        , (i)    : LPC order                         */
  Word16 r_h[],    /* (o)    : Autocorrelations  (msb)           */
  Word16 r_l[],    /* (o)    : Autocorrelations  (lsb)           */
  Word16 *exp_R0
)
{
  Word16 i, j, norm;
  /*Word16 y[L_WINDOW];*/
  Word32 y[L_WINDOW];
  Word32 sum;

#if LOCAL_OVERFLOW
  Flag Overflow;
#else
  extern Flag Overflow;
#endif
	static unsigned cnt		= 0;
	Word16			reps	= 0;		/* number of repititions due to overflows*/
  /* Windowing of signal */

	for(i=0; i<L_WINDOW; i++)
		y[i]	= ( ((Word32) x[i] * (Word32)hamwindow[i] + 0x00004000) >> 15 );

	/* Compute r[0] and test for overflow */

	/* should exp_R0 be initialized to 2 ??? */
	*exp_R0 = 1;    

	do{
		Overflow	= 0;
		sum			= 1;                   /* Avoid case of all zeros */
		for(i=0; i<L_WINDOW; i++){
			/*y[i]		= ((Word32) x[i] * (Word32)hamwindow[i] + 0x00004000) */
			/*				>> ( 15 + 2 * reps ) ;*/
			sum		   += (y[i] * y[i]) << 1;
			Overflow	= ( sum < 0 ) || Overflow;
		}
		/* If overflow divide y[] by 4 */

		if(Overflow != 0){
			for(i=0; i<L_WINDOW; i++){
				y[i] = y[i] >> 2;
			}
			*exp_R0 += 4;
			/*reps++;*/
			Overflow = 1;
		}
	}while (Overflow != 0);

	/* Normalization of r[0] */

	norm = (Word16)norm_l(sum);
	sum  = L_shl(sum, norm);
	L_Extract(sum, &r_h[0], &r_l[0]);     /* Put in DPF format (see oper_32b) */
	*exp_R0 = sub(*exp_R0, norm);

	/* r[1] to r[NP] */

	for (i = 1; i <= NP; i++){
		sum = 0;
		for(j=0; j<L_WINDOW-i; j++)
			sum = L_mac(sum, y[j], y[j+i]);

		sum = L_shl(sum, norm);
		L_Extract(sum, &r_h[i], &r_l[i]);
	}
	return;
}

#endif

/*-------------------------------------------------------*
 * Function Lag_window()                                 *
 *                                                       *
 * Lag_window on autocorrelations.                       *
 *                                                       *
 * r[i] *= lag_wind[i]                                   *
 *                                                       *
 *  r[i] and lag_wind[i] are in special double precision.*
 *  See "oper_32b.c" for the format                      *
 *                                                       *
 *-------------------------------------------------------*/

void Lag_window(
  Word16 m,         /* (i)     : LPC order                        */
  Word16 r_h[],     /* (i/o)   : Autocorrelations  (msb)          */
  Word16 r_l[]      /* (i/o)   : Autocorrelations  (lsb)          */
)
{
  Word16 i;
  Word32 x;

  for(i=1; i<=m; i++)
  {
     x  = Mpy_32(r_h[i], r_l[i], lag_h_G729B[i-1], lag_l_G729B[i-1]);
     L_Extract(x, &r_h[i], &r_l[i]);
  }
  return;
}

 void Lag_window_G729Bopt(
  Word16 r_h[],     /* (i/o)   : Autocorrelations  (msb)          */
  Word16 r_l[]      /* (i/o)   : Autocorrelations  (lsb)          */
)
{
	Word16 i;
	Word32 x;

	for(i=1; i<=12; i++)
	{
		/*x  = Mpy_32(r_h[i], r_l[i], lag_h_G729B[i-1], lag_l_G729B[i-1]);*/
#if 0		
		/*x = L_mult(r_h[i], lag_h_G729B[i-1]);*/
		x = (r_h[i] * lag_h_G729B[i-1]) << 1;
		/*x = L_add(x, mult(r_h[i], lag_l_G729B[i-1])<<1);*/
		x += mult(r_h[i], lag_l_G729B[i-1]) << 1;
		/*x = L_add(x, mult(r_l[i], lag_h_G729B[i-1])<<1);*/
		x += mult(r_l[i], lag_h_G729B[i-1])<<1;
		L_Extract(x, &r_h[i], &r_l[i]);
#endif
#if 0
		x = (r_h[i] * lag_h_G729B[i-1]) << 1;
		/*x += mult(r_h[i], lag_l_G729B[i-1]) << 1;*/
		x += (Word16)( ( (__int32)r_h[i] * (__int32)lag_l_G729B[i-1] ) >> 15 ) << 1;
		/*x += mult(r_l[i], lag_h_G729B[i-1])<<1;*/
		x += (Word16)( ( (__int32)r_l[i] * (__int32)lag_h_G729B[i-1] ) >> 15 ) << 1;
		L_Extract(x, &r_h[i], &r_l[i]);
#endif
#if 1
		x = (r_h[i] * lag_h_G729B[i-1]) ;
		x += (Word16)( ( (__int32)r_h[i] * (__int32)lag_l_G729B[i-1] ) >> 15 );
		x += (Word16)( ( (__int32)r_l[i] * (__int32)lag_h_G729B[i-1] ) >> 15 );
		L_Extract(x << 1, &r_h[i], &r_l[i]);
#endif
	}
	return;
}
#if 0
extern inline Word32 Mpy_32(Word16 hi1, Word16 lo1, Word16 hi2, Word16 lo2)
{
  Word32 L_32;

  L_32 = L_mult(hi1, hi2);
  L_32 = L_add(L_32, mult(hi1, lo2)<<1);
  L_32 = L_add(L_32, mult(lo1, hi2)<<1);
  return( L_32 );
}
#endif





















