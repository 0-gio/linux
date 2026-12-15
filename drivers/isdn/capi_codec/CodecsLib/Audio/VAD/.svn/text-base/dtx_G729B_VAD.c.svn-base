/*
   ITU-T G.729 Annex B     ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996, France Telecom, Rockwell International,
                       Universite de Sherbrooke.
   All rights reserved.
*/

/* DTX and Comfort Noise Generator - Encoder part */

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#endif

#include "typedef.h"
#include "VADGlobals.h"
#include "../basop.h"

/*#if PETERS_DEACTIVATE_CODER			// 0 when the encoder is deactivated*/
	#include "ld8k.h"
/*#else*/
/*	#include "ld8k_VAD.h"*/
/*#endif*/
#include "oper_32b.h"
#include "tab_ld8k.h"
#include "vad_ITU.h"
#include "dtx_G729B_VAD.h"
#include "tab_dtx.h"
#include "sid.h"

/* Static Variables */				/* All static variables are transfered to the SITUVAD struct*/
/*static Word16 lspSid_q[M] ;*/
/*static Word16 pastCoeff[MP1];*/
/*static Word16 RCoeff[MP1];*/
/*static Word16 sh_RCoeff;*/
/*static Word16 Acf[SIZ_ACF];*/
/*static Word16 sh_Acf[NB_CURACF];*/
/*static Word16 sumAcf[SIZ_SUMACF];*/
/*static Word16 sh_sumAcf[NB_SUMACF];*/
/*static Word16 ener[NB_GAIN];*/
/*static Word16 sh_ener[NB_GAIN];*/
/*static Word16 fr_cur;*/
/*static Word16 cur_gain;*/
/*static Word16 nb_ener;*/
/*static Word16 sid_gain;*/
/*static Word16 flag_chang;*/
/*static Word16 prev_energy;*/
/*static Word16 count_fr0;*/
#if OMIT_COD_CNG
/* Local functions */
static void Calc_pastfilt(Word16 *Coeff, SITUVAD *pITUVAD );
static void Calc_RCoeff(Word16 *Coeff, Word16 *RCoeff, Word16 *sh_RCoeff);
static Word16 Cmp_filt(Word16 *RCoeff, Word16 sh_RCoeff, Word16 *acf,
                                        Word16 alpha, Word16 Fracthresh);
static Word16 Cmp_filt_G729Bopt(Word16 *RCoeff, Word16 sh_RCoeff, Word16 *acf,
                                        Word16 alpha, Word16 Fracthresh);
static void Calc_sum_acf(Word16 *acf, Word16 *sh_acf,
                    Word16 *sum, Word16 *sh_sum, Word16 nb);
static void Update_sumAcf( SITUVAD *pITUVAD );

/*-----------------------------------------------------------*
 * procedure Init_Cod_cng:                                   *
 *           ~~~~~~~~~~~~                                    *
 *   Initialize variables used for dtx at the encoder        *
 *-----------------------------------------------------------*/
void Init_Cod_cng( SITUVAD *pITUVAD )
{
  Word16 i;

  for(i=0; i<SIZ_SUMACF; i++) pITUVAD->dtx.sumAcf[i] = 0;
  for(i=0; i<NB_SUMACF; i++) pITUVAD->dtx.sh_sumAcf[i] = 40;

  for(i=0; i<SIZ_ACF; i++) pITUVAD->dtx.Acf[i] = 0;
  for(i=0; i<NB_CURACF; i++) pITUVAD->dtx.sh_Acf[i] = 40;

  for(i=0; i<NB_GAIN; i++) pITUVAD->dtx.sh_ener[i] = 40;
  for(i=0; i<NB_GAIN; i++) pITUVAD->dtx.ener[i] = 0;

  pITUVAD->dtx.cur_gain = 0;
  pITUVAD->dtx.fr_cur = 0;
  pITUVAD->dtx.flag_chang = 0;

  return;
}


/*-----------------------------------------------------------*
 * procedure Cod_cng:                                        *
 *           ~~~~~~~~                                        *
 *   computes DTX decision                                   *
 *   encodes SID frames                                      *
 *   computes CNG excitation for encoder update              *
 *-----------------------------------------------------------*/
void Cod_cng(
  Word16 *exc,          /* (i/o) : excitation array                     */
  Word16 pastVad,       /* (i)   : previous VAD decision                */
  Word16 *lsp_old_q,    /* (i/o) : previous quantized lsp               */
  Word16 *Aq,           /* (o)   : set of interpolated LPC coefficients */
  Word16 *ana,          /* (o)   : coded SID parameters                 */
  Word16 freq_prev[MA_NP][M],
                        /* (i/o) : previous LPS for quantization        */
  Word16 *seed,          /* (i/o) : random generator seed                */
  SITUVAD *pITUVAD
)
{

  /*Word16 i;*/

  Word16 curAcf[MP1];
  Word16 bid[M], zero[MP1];
  Word16 curCoeff[MP1];
  Word16 lsp_new[M];
  Word16 *lpcCoeff;
  Word16 cur_igain;
  Word16 energyq, temp;

  /*printf( "~\n~\n~\n~\n~\n~\n~\n~\n" );*/
  /* Update Ener and sh_ener */
#if 0
  for(i = NB_GAIN-1; i>=1; i--) {
    pITUVAD->dtx.ener[i] = pITUVAD->dtx.ener[i-1];
    pITUVAD->dtx.sh_ener[i] = pITUVAD->dtx.sh_ener[i-1];
  }
#else
    pITUVAD->dtx.ener[1] = pITUVAD->dtx.ener[0];
    pITUVAD->dtx.sh_ener[1] = pITUVAD->dtx.sh_ener[0];
#endif

	/*printf( "in Cod_cng\n" );*/

  /* Compute current Acfs */
  Calc_sum_acf(pITUVAD->dtx.Acf, pITUVAD->dtx.sh_Acf, curAcf, &(pITUVAD->dtx.sh_ener[0]), NB_CURACF);

  /* Compute LPC coefficients and residual energy */
  if(curAcf[0] == 0) {
    pITUVAD->dtx.ener[0] = 0;                /* should not happen */
  }
  else {
    Set_zero(zero, MP1);

  /* If Levinson_G729Bopt() is used there will be a Segmentation Fault on FritzBox caused in */
  /*  New_ML_search_2.*/
	/*Levinson_G729Borig(curAcf, zero, curCoeff, bid, &(pITUVAD->dtx.ener[0]));*/
	Levinson_G729Bopt(curAcf, zero, curCoeff, bid, &(pITUVAD->dtx.ener[0]));
    
  }

  /* if first frame of silence => SID frame */
  if(pastVad != 0) {
    ana[0] = 2;
    pITUVAD->dtx.count_fr0 = 0;
    pITUVAD->dtx.nb_ener = 1;
    Qua_Sidgain(pITUVAD->dtx.ener, pITUVAD->dtx.sh_ener, pITUVAD->dtx.nb_ener, &energyq, &cur_igain);

  }
  else {
    pITUVAD->dtx.nb_ener = add(pITUVAD->dtx.nb_ener, 1);
    if(sub(pITUVAD->dtx.nb_ener, NB_GAIN) > 0) pITUVAD->dtx.nb_ener = NB_GAIN;
    Qua_Sidgain(pITUVAD->dtx.ener, pITUVAD->dtx.sh_ener, pITUVAD->dtx.nb_ener, &energyq, &cur_igain);
      
    /* Compute stationarity of current filter   */
    /* versus reference filter                  */
    /*if(Cmp_filt(pITUVAD->dtx.RCoeff, pITUVAD->dtx.sh_RCoeff, curAcf, pITUVAD->dtx.ener[0], FRAC_THRESH1) != 0) {*/
    if(Cmp_filt_G729Bopt(pITUVAD->dtx.RCoeff, pITUVAD->dtx.sh_RCoeff, curAcf, pITUVAD->dtx.ener[0], FRAC_THRESH1) != 0) {
      pITUVAD->dtx.flag_chang = 1;
    }
      
    /* compare energy difference between current frame and last frame */
    temp = abs_s(sub(pITUVAD->dtx.prev_energy, energyq));
    /*temp = sub(temp, 2);*/
    temp -= 2;
    if (temp > 0) pITUVAD->dtx.flag_chang = 1;
      
    pITUVAD->dtx.count_fr0 = add(pITUVAD->dtx.count_fr0, 1);
    if(sub(pITUVAD->dtx.count_fr0, FR_SID_MIN) < 0) {
      ana[0] = 0;               /* no transmission */
    }
    else {
      if(pITUVAD->dtx.flag_chang != 0) {
        ana[0] = 2;             /* transmit SID frame */
      }
      else{
        ana[0] = 0;
      }
        
      pITUVAD->dtx.count_fr0 = FR_SID_MIN;   /* to avoid overflow */
    }
  }


  if(sub(ana[0], 2) == 0) {
      
    /* Reset frame count and change flag */
    pITUVAD->dtx.count_fr0 = 0;
    pITUVAD->dtx.flag_chang = 0;
      
    /* Compute past average filter */
    Calc_pastfilt( pITUVAD->dtx.pastCoeff, pITUVAD);
    Calc_RCoeff( pITUVAD->dtx.pastCoeff, pITUVAD->dtx.RCoeff, &pITUVAD->dtx.sh_RCoeff);

    /* Compute stationarity of current filter   */
    /* versus past average filter               */


    /* if stationary */
    /* transmit average filter => new ref. filter */
    /*if(Cmp_filt(pITUVAD->dtx.RCoeff, pITUVAD->dtx.sh_RCoeff, curAcf, pITUVAD->dtx.ener[0], FRAC_THRESH2) == 0) {*/
    if(Cmp_filt_G729Bopt(pITUVAD->dtx.RCoeff, pITUVAD->dtx.sh_RCoeff, curAcf, pITUVAD->dtx.ener[0], FRAC_THRESH2) == 0) {
      lpcCoeff =  pITUVAD->dtx.pastCoeff;
    }

    /* else */
    /* transmit current filter => new ref. filter */
    else {
      lpcCoeff = curCoeff;
      Calc_RCoeff(curCoeff, pITUVAD->dtx.RCoeff, &pITUVAD->dtx.sh_RCoeff);
    }

    /* Compute SID frame codes */

    /*Az_lsp(lpcCoeff, lsp_new, lsp_old_q); , From A(z) to lsp */
	Az_lsp_G729Bopt(lpcCoeff, lsp_new, lsp_old_q); /* From A(z) to lsp */

    /* LSP quantization */
    lsfq_noise(lsp_new,  pITUVAD->dtx.lspSid_q, freq_prev, &ana[1]);

    pITUVAD->dtx.prev_energy = energyq;
    ana[4] = cur_igain;
    pITUVAD->dtx.sid_gain = tab_Sidgain[cur_igain];


  } /* end of SID frame case */

  /* Compute new excitation */
  if(pastVad != 0) {
    pITUVAD->dtx.cur_gain = pITUVAD->dtx.sid_gain;
  }
  else {
    pITUVAD->dtx.cur_gain = mult_r(pITUVAD->dtx.cur_gain, A_GAIN0);
    pITUVAD->dtx.cur_gain = add(pITUVAD->dtx.cur_gain, mult_r(pITUVAD->dtx.sid_gain, A_GAIN1));
  }

  Calc_exc_rand(pITUVAD->dtx.cur_gain, exc, seed, FLAG_COD, pITUVAD);

  /*Int_qlpc(lsp_old_q,  pITUVAD->dtx.lspSid_q, Aq);*/
  Int_qlpc_G729Bopt(lsp_old_q,  pITUVAD->dtx.lspSid_q, Aq);
#if 0
  for(i=0; i<M; i++) {
    lsp_old_q[i]   =  pITUVAD->dtx.lspSid_q[i];
  }
#else
     lsp_old_q[0]   =  pITUVAD->dtx.lspSid_q[0];
     lsp_old_q[1]   =  pITUVAD->dtx.lspSid_q[1];
     lsp_old_q[2]   =  pITUVAD->dtx.lspSid_q[2];
     lsp_old_q[3]   =  pITUVAD->dtx.lspSid_q[3];
     lsp_old_q[4]   =  pITUVAD->dtx.lspSid_q[4];
     lsp_old_q[5]   =  pITUVAD->dtx.lspSid_q[5];
     lsp_old_q[6]   =  pITUVAD->dtx.lspSid_q[6];
     lsp_old_q[7]   =  pITUVAD->dtx.lspSid_q[7];
     lsp_old_q[8]   =  pITUVAD->dtx.lspSid_q[8];
     lsp_old_q[9]   =  pITUVAD->dtx.lspSid_q[9];
#endif

 /* Update sumAcf if fr_cur = 0 */
  if(pITUVAD->dtx.fr_cur == 0) {
    Update_sumAcf( pITUVAD );
  }

  return;
}

/*-----------------------------------------------------------*
 * procedure Update_cng:                                     *
 *           ~~~~~~~~~~                                      *
 *   Updates autocorrelation arrays                          *
 *   used for DTX/CNG                                        *
 *   If Vad=1 : updating of array sumAcf                     *
 *-----------------------------------------------------------*/
void Update_cng(
  Word16 *r_h,      /* (i) :   MSB of frame autocorrelation        */
  Word16 exp_r,     /* (i) :   scaling factor associated           */
  Word16 Vad,        /* (i) :   current Vad decision                */
  SITUVAD *pITUVAD
)
{
  Word16 i;
  Word16 *ptr1, *ptr2;

  /* Update Acf and shAcf */
  ptr1 = pITUVAD->dtx.Acf + SIZ_ACF - 1;
  ptr2 = ptr1 - MP1;
  for(i=0; i<(SIZ_ACF-MP1); i++) {
    *ptr1-- = *ptr2--;
  }
  for(i=NB_CURACF-1; i>=1; i--) {
    pITUVAD->dtx.sh_Acf[i] = pITUVAD->dtx.sh_Acf[i-1];
  }

  /* Save current Acf */
  pITUVAD->dtx.sh_Acf[0] = negate(add(16, exp_r));
  for(i=0; i<MP1; i++) {
    pITUVAD->dtx.Acf[i] = r_h[i];
  }

  pITUVAD->dtx.fr_cur = add(pITUVAD->dtx.fr_cur, 1);
  if(sub(pITUVAD->dtx.fr_cur, NB_CURACF) == 0) {
    pITUVAD->dtx.fr_cur = 0;
    if(Vad != 0) {
      Update_sumAcf( pITUVAD );
    }
  }

  return;
}


/*-----------------------------------------------------------*
 *         Local procedures                                  *
 *         ~~~~~~~~~~~~~~~~                                  *
 *-----------------------------------------------------------*/

/* Compute scaled autocorr of LPC coefficients used for Itakura distance */
/*************************************************************************/
static void Calc_RCoeff(Word16 *Coeff, Word16 *RCoeff, Word16 *sh_RCoeff)
{
  Word16 i, j;
  Word16 sh1;
  Word32 L_acc;
  
  /* RCoeff[0] = SUM(j=0->M) Coeff[j] ** 2 */
  L_acc = 0L;
  for(j=0; j <= M; j++) {
    L_acc = L_mac(L_acc, Coeff[j], Coeff[j]);
  }
  
  /* Compute exponent RCoeff */
  sh1 = (Word16)norm_l(L_acc);
  L_acc = L_shl(L_acc, sh1);
  RCoeff[0] = round(L_acc);
  
  /* RCoeff[i] = SUM(j=0->M-i) Coeff[j] * Coeff[j+i] */
  for(i=1; i<=M; i++) {
    L_acc = 0L;
    for(j=0; j<=M-i; j++) {
      L_acc = L_mac(L_acc, Coeff[j], Coeff[j+i]);
    }
    L_acc = L_shl(L_acc, sh1);
    RCoeff[i] = round(L_acc);
  }
  *sh_RCoeff = sh1;
  return;
}

/* Compute Itakura distance and compare to threshold */
/*****************************************************/
#if 0
static Word16 Cmp_filt(Word16 *RCoeff, Word16 sh_RCoeff, Word16 *acf,
                                        Word16 alpha, Word16 FracThresh)
{
  Word32 L_temp0, L_temp1;
  Word16 temp1, temp2, sh[2], ind;
  Word16 i;
  Word16 diff, flag;

#if LOCAL_OVERFLOW
  Flag Overflow;
#else
  extern Flag Overflow;
#endif

  sh[0] = 0;
  sh[1] = 0;
  ind = 1;
  flag = 0;
  do {
    Overflow = 0;
    temp1 = shr(RCoeff[0], sh[0]);
    temp2 = shr(acf[0], sh[1]);
    L_temp0 = L_shr(L_mult(temp1, temp2),1);
    for(i=1; i <= M; i++) {
      temp1 = shr(RCoeff[i], sh[0]);
      temp2 = shr(acf[i], sh[1]);
#if 1
	  L_temp0 = L_mac_o(L_temp0, temp1, temp2, &Overflow );
#else
	  L_temp0 = L_mac(L_temp0, temp1, temp2);
#endif
    }
    if(Overflow != 0) {
      sh[(int)ind] = add(sh[(int)ind], 1);
      ind = sub(1, ind);
    }
    else flag = 1;
  } while (flag == 0);
  
  
  temp1 = mult_r(alpha, FracThresh);
  L_temp1 = L_add(L_deposit_l(temp1), L_deposit_l(alpha));
  temp1 = add(sh_RCoeff, 9);  /* 9 = Lpc_justif. * 2 - 16 + 1 */
  temp2 = add(sh[0], sh[1]);
  temp1 = sub(temp1, temp2);
  L_temp1 = L_shl(L_temp1, temp1);
  
  L_temp0 = L_sub(L_temp0, L_temp1);
  if(L_temp0 > 0L) diff = 1;
  else diff = 0;

  return(diff);
}
#endif

static Word16 Cmp_filt_G729Bopt(Word16 *RCoeff, Word16 sh_RCoeff, Word16 *acf,
                                        Word16 alpha, Word16 FracThresh)
{
  Word32 L_temp0, L_temp1;
  Word16 temp1, temp2, sh[2], ind;
  Word16 temp3 = 0;
  Word16 diff, flag;

#if LOCAL_OVERFLOW
  Flag Overflow;
#else
  extern Flag Overflow;
#endif

  sh[0] = 0;
  sh[1] = 0;
  ind = 1;
  flag = 0;
 
	Overflow = 0;
	/*temp1 = shr(RCoeff[0], sh[0]);*/
	/*temp1 = RCoeff[0] >> sh[0];*/
	temp1 = RCoeff[0];
	/*temp2 = shr(acf[0], sh[1]);*/
	/*temp2 = acf[0] >> sh[1];*/
	temp2 = acf[0];
	/*L_temp0 = L_shr(L_mult(temp1, temp2),1);*/
	/*L_temp0 = L_mult(temp1, temp2) >> 1;*/
	L_temp0 = temp1 * temp2;
#if 0
	for(i=1; i <= M; i++) {
		/*temp1 = shr(RCoeff[i], sh[0]);*/
		temp1 = RCoeff[i] >> sh[0];
		/*temp2 = shr(acf[i], sh[1]);*/
		temp2 = acf[i] >> sh[1];
		/*L_temp0 = L_mac(L_temp0, temp1, temp2);*/
		L_temp0 += ( temp1 * temp2 ) << 1;
    }
#else
#if 0	
	for(i=1; i <= M; i++) {
		/*temp1 = RCoeff[i];*/
		/*temp2 = acf[i];*/
		L_temp0 += ( RCoeff[i] * acf[i] ) << 1;
    }
#else
	/* machte die Testvektoren kaputt*/
	/*temp3 += ( RCoeff[1] 	* acf[1] );*/
	/*temp3 += ( RCoeff[2] 	* acf[2] );*/
	/*temp3 += ( RCoeff[3] 	* acf[3] );*/
	/*temp3 += ( RCoeff[4] 	* acf[4] );*/
	/*temp3 += ( RCoeff[5] 	* acf[5] );*/
	/*temp3 += ( RCoeff[6] 	* acf[6] );*/
	/*temp3 += ( RCoeff[7] 	* acf[7] );*/
	/*temp3 += ( RCoeff[8] 	* acf[8] );*/
	/*temp3 += ( RCoeff[9] 	* acf[9] );*/
	/*temp3 += ( RCoeff[10]   * acf[10] );*/

	L_temp0 += temp3 << 1;

	L_temp0 += ( RCoeff[1] 	* acf[1] ) << 1;
	L_temp0 += ( RCoeff[2] 	* acf[2] ) << 1;
	L_temp0 += ( RCoeff[3] 	* acf[3] ) << 1;
	L_temp0 += ( RCoeff[4] 	* acf[4] ) << 1;
	L_temp0 += ( RCoeff[5] 	* acf[5] ) << 1;
	L_temp0 += ( RCoeff[6] 	* acf[6] ) << 1;
	L_temp0 += ( RCoeff[7] 	* acf[7] ) << 1;
	L_temp0 += ( RCoeff[8] 	* acf[8] ) << 1;
	L_temp0 += ( RCoeff[9] 	* acf[9] ) << 1;
	L_temp0 += ( RCoeff[10]   * acf[10] ) << 1;

#endif
#endif
  
#if 0
 /*temp1 = mult_r(alpha, FracThresh);*/
  temp1 = ((Word32) alpha * (Word32)FracThresh + 0x00004000) >> 15;
  /*L_temp1 = L_add(L_deposit_l(temp1), L_deposit_l(alpha));*/
  L_temp1 = L_deposit_l(temp1) + L_deposit_l(alpha);
  /*temp1 = add(sh_RCoeff, 9);  , 9 = Lpc_justif. * 2 - 16 + 1 */
  temp1 = sh_RCoeff + 9;  /* 9 = Lpc_justif. * 2 - 16 + 1 */
  /*temp2 = add(sh[0], sh[1]);*/
  temp2 = sh[0] + sh[1] ;
  /*temp1 = sub(temp1, temp2);*/
  temp1 -= temp2;
  /*L_temp1 = L_shl(L_temp1, temp1);*/
  L_temp1 = L_temp1 << temp1;
  
  /*L_temp0 = L_sub(L_temp0, L_temp1);*/
  L_temp0 -= L_temp1;
  if(L_temp0 > 0L) diff = 1;
  else diff = 0;

  return(diff);
#else
  temp1 = ((Word32) alpha * (Word32)FracThresh + 0x00004000) >> 15;
  L_temp1 = L_deposit_l(temp1) + L_deposit_l(alpha);
  /*temp1 = sh_RCoeff + 9;  , 9 = Lpc_justif. * 2 - 16 + 1 */
  /*temp2 = sh[0] + sh[1] ;*/
  /*temp1 -= temp2;*/
  /*L_temp1 = L_temp1 << temp1;*/
  L_temp1 <<= sh_RCoeff + 9 ;
  
  L_temp0 -= L_temp1;
  if(L_temp0 > 0L) diff = 1;
  else diff = 0;

  return(diff);
#endif
}

/* Compute past average filter */
/*******************************/
static void Calc_pastfilt(Word16 *Coeff, SITUVAD *pITUVAD)
{
  Word16 i;
  Word16 s_sumAcf[MP1];
  Word16 bid[M], zero[MP1];
  Word16 temp;
  
  Calc_sum_acf(pITUVAD->dtx.sumAcf, pITUVAD->dtx.sh_sumAcf, s_sumAcf, &temp, NB_SUMACF);
  
  if(s_sumAcf[0] == 0L) {
    Coeff[0] = 4096;
    for(i=1; i<=M; i++) Coeff[i] = 0;
    return;
  }

  Set_zero(zero, MP1);
  /* If Levinson_G729Bopt() is used there will be a Segmentation Fault on FritzBox caused in */
  /*  New_ML_search_2.*/
  /*Levinson_G729Borig(s_sumAcf, zero, Coeff, bid, &temp);*/
  Levinson_G729Bopt(s_sumAcf, zero, Coeff, bid, &temp);
  return;
}

/* Update sumAcf */
/*****************/
static void Update_sumAcf( SITUVAD *pITUVAD )
{
  Word16 *ptr1, *ptr2;
  Word16 i;

  /*** Move sumAcf ***/
  ptr1 = pITUVAD->dtx.sumAcf + SIZ_SUMACF - 1;
  ptr2 = ptr1 - MP1;
  for(i=0; i<(SIZ_SUMACF-MP1); i++) {
    *ptr1-- = *ptr2--;
  }
  for(i=NB_SUMACF-1; i>=1; i--) {
    pITUVAD->dtx.sh_sumAcf[i] = pITUVAD->dtx.sh_sumAcf[i-1];
  }

  /* Compute new sumAcf */
  Calc_sum_acf(pITUVAD->dtx.Acf, pITUVAD->dtx.sh_Acf, pITUVAD->dtx.sumAcf, pITUVAD->dtx.sh_sumAcf, NB_CURACF);
  return;
}


#if 1
/* Compute sum of acfs (curAcf, sumAcf or s_sumAcf) */
/****************************************************/
static void Calc_sum_acf(Word16 *acf, Word16 *sh_acf,
                         Word16 *sum, Word16 *sh_sum, Word16 nb)
{

  Word16 *ptr1;
  Word32 /*L_temp,*/ L_tab[MP1];
  Word16 sh0, temp;
  Word16 i, j;
  Word32 *pL_tab;
  
  /* Compute sum = sum of nb acfs */
  /* Find sh_acf minimum */
  sh0 = sh_acf[0];
  for(i=1; i<nb; i++) {
    /*if(sub(sh_acf[i], sh0) < 0) sh0 = sh_acf[i];*/
    if(sh_acf[i] < sh0) sh0 = sh_acf[i];
  }
  /*sh0 = add(sh0, 14);           , 2 bits of margin */
  sh0 += 14;

#if 0
  for(j=0; j<MP1; j++) {
    L_tab[j] = 0L;
  }
#else	/* memset macht es nicht schneller*/
  memset( L_tab, 0, MP1 * sizeof( L_tab[0] ) );
#endif

  ptr1 = acf;
  for(i=0; i<nb; i++) {
    /*temp = sub(sh0, sh_acf[i]);*/
    temp	= sh0 - sh_acf[i];
	pL_tab	= &L_tab[0];

#if 1
	for(j=0; j<MP1; j++) {
      /*L_temp = L_deposit_l(*ptr1++);*/
      /*L_temp = L_shl(L_temp, temp); , shift right if temp<0 */
      /*L_temp = (__int32)*ptr1++ << temp;, shift right if temp<0 */
      /*L_tab[j] = L_add(L_tab[j], L_temp);*/
      /*L_tab[j] += L_temp;*/

      /*L_tab[j] += (__int32)*ptr1++ << temp;*/
      *pL_tab++ += (__int32)*ptr1++ << temp;
    }
#else	
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
      *pL_tab++ += (__int32)*ptr1++ << temp;
#endif
  } 
  temp = (Word16)norm_l(L_tab[0]);
#if 0
  for(i=0; i<=M; i++) {
    /*sum[i] = extract_h(L_shl(L_tab[i], temp));*/
    sum[i] = extract_h( L_tab[i] << temp);
    /*sum[i] = L_tab[i] >> ( 16 - temp);*/
  }
#else
    sum[0 ] = extract_h( L_tab[0 ] << temp);
    sum[1 ] = extract_h( L_tab[1 ] << temp);
    sum[2 ] = extract_h( L_tab[2 ] << temp);
    sum[3 ] = extract_h( L_tab[3 ] << temp);
    sum[4 ] = extract_h( L_tab[4 ] << temp);
    sum[5 ] = extract_h( L_tab[5 ] << temp);
    sum[6 ] = extract_h( L_tab[6 ] << temp);
    sum[7 ] = extract_h( L_tab[7 ] << temp);
    sum[8 ] = extract_h( L_tab[8 ] << temp);
    sum[9 ] = extract_h( L_tab[9 ] << temp);
    sum[10] = extract_h( L_tab[10] << temp);
#endif
  /*temp = sub(temp, 16);*/
  temp -= 16;
  /**sh_sum = add(sh0, temp);*/
  *sh_sum = sh0 + temp;
  return;
}
#endif

#if 0	/* 2005-01-11 Original*/
/* Compute sum of acfs (curAcf, sumAcf or s_sumAcf) */
/****************************************************/
static void Calc_sum_acf(Word16 *acf, Word16 *sh_acf,
                         Word16 *sum, Word16 *sh_sum, Word16 nb)
{

  Word16 *ptr1;
  Word32 L_temp, L_tab[MP1];
  Word16 sh0, temp;
  Word16 i, j;
  
  /* Compute sum = sum of nb acfs */
  /* Find sh_acf minimum */
  sh0 = sh_acf[0];
  for(i=1; i<nb; i++) {
    if(sub(sh_acf[i], sh0) < 0) sh0 = sh_acf[i];
  }
  sh0 = add(sh0, 14);           /* 2 bits of margin */

  for(j=0; j<MP1; j++) {
    L_tab[j] = 0L;
  }
  ptr1 = acf;
  for(i=0; i<nb; i++) {
    temp = sub(sh0, sh_acf[i]);
    for(j=0; j<MP1; j++) {
      L_temp = L_deposit_l(*ptr1++);
      L_temp = L_shl(L_temp, temp); /* shift right if temp<0 */
      L_tab[j] = L_add(L_tab[j], L_temp);
    }
  } 
  temp = (Word16)norm_l(L_tab[0]);
  for(i=0; i<=M; i++) {
    sum[i] = extract_h(L_shl(L_tab[i], temp));
  }
  temp = sub(temp, 16);
  *sh_sum = add(sh0, temp);
  return;
}
#endif

#endif /* OMIT_COD_CNG*/
