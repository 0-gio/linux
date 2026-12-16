/*
   ITU-T G.729 Annex B     ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996, France Telecom, Rockwell International,
                       Universite de Sherbrooke.
   All rights reserved.
*/

#ifndef __KERNEL__
#include <stdio.h>
#endif

#include "typedef.h"
#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k.h"
#include "../basop.h"

#include "oper_32b.h"
#include "tab_ld8k.h"
#include "tab_ld8k.h"
#include "vad_ITU.h"
#include "dtx_G729B_VAD.h"
#include "tab_dtx.h"


/* Local functions */
#if NEVER_USE_THIS
static Word16 MakeDec(
                      Word16 dSLE,    /* (i)  : differential low band energy */
                      Word16 dSE,     /* (i)  : differential full band energy */
                      Word16 SD,      /* (i)  : differential spectral distortion */
                      Word16 dSZC     /* (i)  : differential zero crossing rate */
                      );
#endif /* NEVER_USE_THIS*/

static Word16 MakeDec_G729Opt(
                      Word16 dSLE,    /* (i)  : differential low band energy */
                      Word16 dSE,     /* (i)  : differential full band energy */
                      Word16 SD,      /* (i)  : differential spectral distortion */
                      Word16 dSZC     /* (i)  : differential zero crossing rate */
                      );

void Log2_G729Bopt(
  Word32 L_x,       /* (i) Q0  : input value                                */
  Word16 *exponent, /* (o) Q0  : integer part of Log2.   (range: 0<=val<=30)*/
  Word16 *fraction  /* (o) Q15 : fractional part of Log2. (range: 0<=val<1) */
);



/* static variables */
/*static Word16 MeanLSF[M];*/
/*static Word16 Min_buffer[16];*/
/*static Word16 ,Prev_Min, ,Next_Min, Min;*/
/*static Word16 , pITUVAD->vad.MeanE, , pITUVAD->vad.MeanSE, , pITUVAD->vad.MeanSLE,  pITUVAD->vad.MeanSZC;*/
/*static Word16  prev_energy;*/
/*static Word16 , pITUVAD->vad.count_sil,  pITUVAD->vad.count_update,  pITUVAD->vad.count_ext;*/
/*static Word16  ,pITUVAD->vad.flag,  pITUVAD->vad.v_flag,  pITUVAD->vad.less_count;*/

/*---------------------------------------------------------------------------*
 * Function  vad_init                                                        *
 * ~~~~~~~~~~~~~~~~~~                                                        *
 *                                                                           *
 * -> Initialization of variables for voice activity detection               *
 *                                                                           *
 *---------------------------------------------------------------------------*/
void vad_init( SITUVAD *pITUVAD )
{
  /* Static vectors to zero */
  Set_zero(pITUVAD->vad.MeanLSF, M);

  /* Initialize VAD parameters */
   pITUVAD->vad.MeanSE = 0;
   pITUVAD->vad.MeanSLE = 0;
   pITUVAD->vad.MeanE = 0;
   pITUVAD->vad.MeanSZC = 0;
   pITUVAD->vad.count_sil = 0;
   pITUVAD->vad.count_update = 0;
   pITUVAD->vad.count_ext = 0;
   pITUVAD->vad.less_count = 0;
   pITUVAD->vad.flag = 1;
   pITUVAD->vad.Min = MAX_16;
}


/*-----------------------------------------------------------------*
 * Functions vad                                                   *
 *           ~~~                                                   *
 * Input:                                                          *
 *   rc            : reflection coefficient                        *
 *   lsf[]         : unquantized lsf vector                        *
 *   r_h[]         : upper 16-bits of the autocorrelation vector   *
 *   r_l[]         : lower 16-bits of the autocorrelation vector   *
 *   exp_R0        : exponent of the autocorrelation vector        *
 *   sigpp[]       : preprocessed input signal                     *
 *   frm_count     : frame counter                                 *
 *   prev_marker   : VAD decision of the last frame                *
 *   pprev_marker  : VAD decision of the frame before last frame   *
 *                                                                 *
 * Output:                                                         *
 *                                                                 *
 *   marker        : VAD decision of the current frame             * 
 *                                                                 *
 *-----------------------------------------------------------------*/
#if 1
void vad(
         Word16 rc,
         Word16 *lsf, 
         Word16 *r_h,
         Word16 *r_l, 
         Word16 exp_R0,
         Word16 *sigpp,
         Word16 frm_count,
         Word16 prev_marker,
         Word16 pprev_marker,
         Word16 *marker,
		 SITUVAD * pITUVAD)
{
 /* scalar */
  Word32 acc0;
  Word16 i, j, exp, frac;
  Word16 ENERGY, ENERGY_low, SD, ZC, dSE, dSLE, dSZC;
  Word16 COEF, C_COEF, COEFZC, C_COEFZC, COEFSD, C_COEFSD;

	/*printf( "vad\n" );*/

  /* compute the frame energy */
  acc0 = L_Comp(r_h[0], r_l[0]);
  /*Log2(acc0, &exp, &frac);*/
  Log2_G729Bopt(acc0, &exp, &frac);
  acc0 = Mpy_32_16(exp, frac, 9864);
  i = sub(exp_R0, 1);  
  i = sub(i, 1);
  acc0 = L_mac(acc0, 9864, i);
  acc0 = L_shl(acc0, 11);
  ENERGY = extract_h(acc0);
  ENERGY = sub(ENERGY, 4875);

  /* compute the low band energy */
  acc0 = 0;
  
#if 0
  for (i=1; i<=NP; i++)
    /*acc0 = L_mac(acc0, r_h[i], lbf_corr[i]);*/
    acc0 += ( r_h[i] * lbf_corr[i] ) << 1;
#endif
	i = 1;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 += r_h[i] * lbf_corr[i];	i++;
	acc0 <<= 1;
 

  acc0 = L_shl(acc0, 1);
  acc0 = L_mac(acc0, r_h[0], lbf_corr[0]);
  /*Log2(acc0, &exp, &frac);*/
  Log2_G729Bopt(acc0, &exp, &frac);
  acc0 = Mpy_32_16(exp, frac, 9864);
  i = sub(exp_R0, 1);  
  i = sub(i, 1);
  acc0 = L_mac(acc0, 9864, i);
  acc0 = L_shl(acc0, 11);
  ENERGY_low = extract_h(acc0);
  ENERGY_low = sub(ENERGY_low, 4875);
  
  /* compute SD */
  acc0 = 0;
#if 0
  for (i=0; i<M; i++){
    /*j = sub(lsf[i], pITUVAD->vad.MeanLSF[i]);*/
    j = lsf[i] - pITUVAD->vad.MeanLSF[i];
    /*acc0 = L_mac(acc0, j, j);*/
    acc0 += ( j * j ) << 1;
  }
#endif
	i	= 0;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
    j	= lsf[i] - pITUVAD->vad.MeanLSF[i]; 	acc0   += ( j * j );	i++;
	acc0 <<= 1;

  SD = extract_h(acc0);      /* Q15 */		/* spectral distortion*/
  
  /* compute # zero crossing */
  ZC = 0;
#if 0 
  for (i=ZC_START+1; i<=ZC_END; i++)
    if (mult(sigpp[i-1], sigpp[i]) < 0){
    /*if ( sigpp[i-1] * sigpp[i] < 0){*/
      ZC = add(ZC, 410);     /* Q15 */
      /*ZC += 410;     , Q15 */
    }
#endif

    // Die Anweisung:
    //  if ( sigpp[i-1] * sigpp[i++] < 0) ZC += 410
    // ergibt folgende Warnung:
    //  warning: 'operation on 'i' may be undefined'
    //
    // Es ist im Sprachumfang von C leider nicht definiert, wie post-, pre-, oder sonstwie de- und increments ausgefÃ¼hrt werden.
    // D.h. andere Compiler und sogar andere Compiler-Versionen erzeugen unter Umstaenden nicht-gewollten, weil unterschiedlichen Code.
    //
    // Beispiel fuer die Unglaeubigen:
    //   Code:
    //    {
    //      int x = 1;
    //      printf("%d %d %d\n", ++x, x, x++);
    //    }
    //
    //  Ergebnis:
    //    gcc:   "3 3 1"
    //    clang: "2 2 2"
    for (i=ZC_START+1; i<=ZC_END; i++){
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
        i++;
        if ( sigpp[i-1] * sigpp[i] < 0) ZC += 410;
    }

  /* Initialize and update Mins */	/* */
  if(sub(frm_count, 129) < 0){
  /*if( frm_count < 129 ){*/
    if (sub(ENERGY,  pITUVAD->vad.Min) < 0){
    /*if(ENERGY - pITUVAD->vad.Min < 0){*/
		pITUVAD->vad.Min = ENERGY;
		pITUVAD->vad.Prev_Min = ENERGY;
    }
    
    if((frm_count & 0x0007) == 0){	/* Alle 16 Frames wird die minimale Energie in Min_buffer geschrieben*/
      i = sub(shr(frm_count,3),1);
      /*i = ( frm_count >> 3 ) - 1;*/
	  pITUVAD->vad.Min_buffer[i] =  pITUVAD->vad.Min;
       pITUVAD->vad.Min = MAX_16;					/* Minimum wird gleich dem Maximum gesetzt*/
    }
  }

  if((frm_count & 0x0007) == 0){	/* Alle 16 Frames wird Min_buffer[i] durch Min_buffer[i - 1] ersetzt*/
    pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[0];
#if 0
    for (i=1; i<16; i++){
      /*if(sub(pITUVAD->vad.Min_buffer[i], pITUVAD->vad.Prev_Min) < 0){*/
      if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )
        pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i];
    }
#else
    i = 1;  
	if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
    if(pITUVAD->vad.Min_buffer[i] < pITUVAD->vad.Prev_Min )	pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i]; i++;
#endif
  }
  
  /* nach der Initialisierung*/
  if(sub(frm_count, 129) >= 0){
  /*if( frm_count >= 129 ){*/
    if(((frm_count & 0x0007) ^ (0x0001)) == 0){ /* Bedingung ist erfüllt, wenn die untersten 4 Bit gleich 0001 sind*/
       pITUVAD->vad.Min = pITUVAD->vad.Prev_Min;				
      pITUVAD->vad.Next_Min = MAX_16;
    }

    if (sub(ENERGY,  pITUVAD->vad.Min) < 0){
	/*if ( ENERGY <  pITUVAD->vad.Min ){*/
       pITUVAD->vad.Min = ENERGY;
    }

    /*if (sub(ENERGY, pITUVAD->vad.Next_Min) < 0){*/
    if ( ENERGY < pITUVAD->vad.Next_Min ){
      pITUVAD->vad.Next_Min = ENERGY;
    }
    
    if((frm_count & 0x0007) == 0){	/* lohnt nicht, hier zu optimieren*/
      for (i=0; i<15; i++)
        pITUVAD->vad.Min_buffer[i] = pITUVAD->vad.Min_buffer[i+1]; 
      pITUVAD->vad.Min_buffer[15] = pITUVAD->vad.Next_Min; 
      pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[0];
      for (i=1; i<16; i++) 
        if (sub(pITUVAD->vad.Min_buffer[i], pITUVAD->vad.Prev_Min) < 0){
          pITUVAD->vad.Prev_Min = pITUVAD->vad.Min_buffer[i];
        }
    }
    
  }

  if ( frm_count <= INIT_FRAME ){
    /*if(sub(ENERGY, 3072) < 0){*/
    if(sub(ENERGY, 3072) < 0){
      *marker = NOISE;
       pITUVAD->vad.less_count++;
    }
    else{
      *marker = VOICE;
      acc0 = L_deposit_h( pITUVAD->vad.MeanE);
      /*acc0 = L_mac(acc0, ENERGY, 1024);*/
      acc0 += ( ENERGY * 1024) << 1;
       pITUVAD->vad.MeanE = extract_h(acc0);				/* Mean full band energy*/
      acc0 = L_deposit_h( pITUVAD->vad.MeanSZC);
      /*acc0 = L_mac(acc0, ZC, 1024);*/
      acc0 += ( ZC * 1024 ) << 1;
       pITUVAD->vad.MeanSZC = extract_h(acc0);			/* Mean zero crossing rate*/
      for (i=0; i<M; i++){
        acc0 = L_deposit_h(pITUVAD->vad.MeanLSF[i]);
        /*acc0 = L_mac(acc0, lsf[i], 1024);*/
        acc0 += ( lsf[i] * 1024) << 1;
        pITUVAD->vad.MeanLSF[i] = extract_h(acc0);		/* Mean spectral distortion*/
      }
    }
  }

  /* after initialization*/
  if (frm_count >= INIT_FRAME){
    if (frm_count == INIT_FRAME){
      acc0 = L_mult( pITUVAD->vad.MeanE, factor_fx[ pITUVAD->vad.less_count]);
      /*acc0 = ( pITUVAD->vad.MeanE * factor_fx[ pITUVAD->vad.less_count] ) << 1;*/
      acc0 = L_shl(acc0, shift_fx[ pITUVAD->vad.less_count]);
      /*acc0 = acc0 << shift_fx[ pITUVAD->vad.less_count];*/
       pITUVAD->vad.MeanE = extract_h(acc0);

      acc0 = L_mult( pITUVAD->vad.MeanSZC, factor_fx[ pITUVAD->vad.less_count]);
      /*acc0 = ( pITUVAD->vad.MeanSZC * factor_fx[ pITUVAD->vad.less_count]) << 1;*/
      acc0 = L_shl(acc0, shift_fx[ pITUVAD->vad.less_count]);
      /*acc0 = acc0 << shift_fx[ pITUVAD->vad.less_count];*/
       pITUVAD->vad.MeanSZC = extract_h(acc0);
#if 0
      for (i=0; i<M; i++){
        /*acc0 = L_mult(pITUVAD->vad.MeanLSF[i], factor_fx[ pITUVAD->vad.less_count]);*/
        acc0 = (pITUVAD->vad.MeanLSF[i] * factor_fx[ pITUVAD->vad.less_count]) << 1;
        /*acc0 = L_shl(acc0, shift_fx[ pITUVAD->vad.less_count]);*/
        acc0 = acc0 << shift_fx[ pITUVAD->vad.less_count];
        pITUVAD->vad.MeanLSF[i] = extract_h(acc0);
      }
#else
	{
		Word16 lc		= pITUVAD->vad.less_count;
		Word16 ffx		= factor_fx[lc];
		Word16 sfxplus1	= shift_fx[lc] + 1;
		Word16 *pMLSF	= &(pITUVAD->vad.MeanLSF[0]);

		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );	pMLSF++;
		*pMLSF  = extract_h( ( *pMLSF  * ffx ) << sfxplus1 );
	}
#endif
       pITUVAD->vad.MeanSE = sub( pITUVAD->vad.MeanE, 2048);   /* Q11 */
       /*pITUVAD->vad.MeanSE = pITUVAD->vad.MeanE - 2048;   , Q11 */
       pITUVAD->vad.MeanSLE = sub( pITUVAD->vad.MeanE, 2458);  /* Q11 */
       /*pITUVAD->vad.MeanSLE = pITUVAD->vad.MeanE - 2458;  , Q11 */
    }


	/* calculate difference parameters*/
    /*dSE		= sub( pITUVAD->vad.MeanSE, ENERGY);*/
    /*dSLE	= sub( pITUVAD->vad.MeanSLE, ENERGY_low);*/
    /*dSZC = sub( pITUVAD->vad.MeanSZC, ZC);*/

    dSE		= pITUVAD->vad.MeanSE -  ENERGY;
    dSLE	= pITUVAD->vad.MeanSLE -  ENERGY_low;
    dSZC	= pITUVAD->vad.MeanSZC -  ZC;

    /*if(sub(ENERGY, 3072) < 0){		// This might be the 15 dB limit*/
    if( ENERGY < 3072 ){				/* This might be the 15 dB limit*/
		*marker = NOISE;
    }
    else {
		/**marker = MakeDec(dSLE, dSE, SD, dSZC);		// multi-boundary decision*/
		*marker = MakeDec_G729Opt(dSLE, dSE, SD, dSZC);	/* multi-boundary decision*/
    }	

     pITUVAD->vad.v_flag = 0;	/* no hangover has occured*/
	
	/* first smoothing stage*/
    /*if((prev_marker==VOICE) && (*marker==NOISE) && (add(dSE,410)<0) */
    if((prev_marker==VOICE) && (*marker==NOISE) && (dSE +410 <0) 
       /*&& (sub(ENERGY, 3072)>0)){*/
       && (ENERGY > 3072)){
      *marker = VOICE;
       pITUVAD->vad.v_flag = 1;
    }

	/* second smoothing stage*/
    if( pITUVAD->vad.flag == 1){						/* FVD-1 == 1*/
      if((pprev_marker == VOICE) &&		/* SVD-2 == 1*/
         (prev_marker == VOICE) &&		/* SVD-1 == 1*/
         (*marker == NOISE) &&			/* IVD	 == 0*/
         /*(sub(abs_s(sub( pITUVAD->vad.prev_energy,ENERGY)), 614) <= 0)){*/
         (abs_s(pITUVAD->vad.prev_energy - ENERGY)) <= 614){
         pITUVAD->vad.count_ext++;					/* Ce++*/
        *marker = VOICE;				/* SVD 0 = 1*/
         pITUVAD->vad.v_flag = 1;
        /*if(sub( pITUVAD->vad.count_ext, 4) <= 0){*/
        if(pITUVAD->vad.count_ext <= 4 ){
           pITUVAD->vad.flag=1;
        }
        else{
           pITUVAD->vad.count_ext=0;
           pITUVAD->vad.flag=0;
        }
      }
    }
    else{
       pITUVAD->vad.flag=1;
    }
    
    if(*marker == NOISE){
       pITUVAD->vad.count_sil++;						/* Cs*/
    }
	
	/* third smoothing stage*/
    /*if((*marker == VOICE) && (sub( pITUVAD->vad.count_sil, 10) > 0) && */
    if((*marker == VOICE) && (pITUVAD->vad.count_sil > 10 ) && 
       /*(sub(sub(ENERGY, pITUVAD->vad.prev_energy), 614) <= 0)){	// 614 = T5 >> 16*/
       (ENERGY - pITUVAD->vad.prev_energy <= 614) ){	/* 614 = T5 >> 16*/
      *marker = NOISE;
       pITUVAD->vad.count_sil=0;
    }

    if(*marker == VOICE){
       pITUVAD->vad.count_sil=0;
    }

	/* fourth smoothing stage*/
    if ((sub(sub(ENERGY, 614),  pITUVAD->vad.MeanSE)<0) && (sub(frm_count, 128) > 0)
    /*if ((ENERGY - 614 <  pITUVAD->vad.MeanSE) && (frm_count > 128)*/
        && (! pITUVAD->vad.v_flag) && (sub(rc, 19661) < 0)){
        /*&& (! pITUVAD->vad.v_flag) && (rc < 19661) ){*/
      *marker = NOISE;
    }

	/* update running averages of background noise characteristics*/
    if ((sub(sub(ENERGY,614), pITUVAD->vad.MeanSE) < 0) && (sub(rc, 24576) < 0)
    /*if ((ENERGY - 614 - pITUVAD->vad.MeanSE) && (rc < 24576) */
        && (sub(SD, 83) < 0)){ 
        /*&& (SD < 83) ){ */
       pITUVAD->vad.count_update++;
      if (pITUVAD->vad.count_update < INIT_COUNT){
      /*if (pITUVAD->vad.count_update < INIT_COUNT){*/
        COEF = 24576;
        C_COEF = 8192;
        COEFZC = 26214;
        C_COEFZC = 6554;
        COEFSD = 19661;
        C_COEFSD = 13017;
      } 
      else
        if (sub( pITUVAD->vad.count_update, INIT_COUNT+10) < 0){
        /*if (pITUVAD->vad.count_update < INIT_COUNT+10){*/
          COEF = 31130;
          C_COEF = 1638;
          COEFZC = 30147;
          C_COEFZC = 2621;
          COEFSD = 21299;
          C_COEFSD = 11469;
        }
        else
          if (sub( pITUVAD->vad.count_update, INIT_COUNT+20) < 0){
          /*if ( pITUVAD->vad.count_update < INIT_COUNT+20){*/
            COEF = 31785;
            C_COEF = 983;
            COEFZC = 30802;
            C_COEFZC = 1966;
            COEFSD = 22938;
            C_COEFSD = 9830;
          }
          else
            if (sub( pITUVAD->vad.count_update, INIT_COUNT+30) < 0){
            /*if (pITUVAD->vad.count_update< INIT_COUNT+30){*/
              COEF = 32440;
              C_COEF = 328;
              COEFZC = 31457;
              C_COEFZC = 1311;
              COEFSD = 24576;
              C_COEFSD = 8192;
            }
            else
              if (sub( pITUVAD->vad.count_update, INIT_COUNT+40) < 0){
              /*if (pITUVAD->vad.count_update < INIT_COUNT+40){*/
                COEF = 32604;
                C_COEF = 164;
                COEFZC = 32440;
                C_COEFZC = 328;
                COEFSD = 24576;
                C_COEFSD = 8192;
              }
              else{
                COEF = 32604;
                C_COEF = 164;
                COEFZC = 32702;
                C_COEFZC = 66;
                COEFSD = 24576;
                C_COEFSD = 8192;
              }
      

		/* compute  pITUVAD->vad.MeanSE */
		/*acc0 = L_mult(COEF,  pITUVAD->vad.MeanSE);*/
		acc0 = ( COEF *  pITUVAD->vad.MeanSE)<<1;
		/*acc0 = L_mac(acc0, C_COEF, ENERGY);*/
		acc0 += (C_COEF * ENERGY) << 1;
		pITUVAD->vad.MeanSE = extract_h(acc0);

		/* compute  pITUVAD->vad.MeanSLE */
		/*acc0 = L_mult(COEF,  pITUVAD->vad.MeanSLE);*/
		acc0 = (COEF *  pITUVAD->vad.MeanSLE)<<1;
		/*acc0 = L_mac(acc0, C_COEF, ENERGY_low);*/
		acc0 += ( C_COEF * ENERGY_low)<<1;
		pITUVAD->vad.MeanSLE = extract_h(acc0);

		/* compute  pITUVAD->vad.MeanSZC */
		/*acc0 = L_mult(COEFZC,  pITUVAD->vad.MeanSZC);*/
		acc0 = (COEFZC*pITUVAD->vad.MeanSZC)<<1;
		/*acc0 = L_mac(acc0, C_COEFZC, ZC);*/
		acc0 += (C_COEFZC* ZC)<<1;
		pITUVAD->vad.MeanSZC = extract_h(acc0);
      
      /* compute MeanLSF */
#if 0 
		for (i=0; i<M; i++){
			acc0 = L_mult(COEFSD, pITUVAD->vad.MeanLSF[i]);
			acc0 = L_mac(acc0, C_COEFSD, lsf[i]);
			pITUVAD->vad.MeanLSF[i] = extract_h(acc0);
		}
#else
		{
			Word16 *mlsf	= &(pITUVAD->vad.MeanLSF[0]);		
			Word16 *plsf	= &(lsf[0]);		
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf++ ) << 1 )	;mlsf++;
			*mlsf = extract_h( (COEFSD * *mlsf + C_COEFSD * *plsf   ) << 1 );
		}
#endif
    }

    if((sub(frm_count, 128) > 0) && (((sub( pITUVAD->vad.MeanSE, pITUVAD->vad.Min) < 0) && (sub(SD, 83) < 0)) || (sub( pITUVAD->vad.MeanSE, pITUVAD->vad.Min) > 2048))){
       pITUVAD->vad.MeanSE =  pITUVAD->vad.Min;
       pITUVAD->vad.count_update = 0;
    }
  }

   pITUVAD->vad.prev_energy = ENERGY;
 
 	 /**marker = NOISE;*/

}
#endif  


/*******************/
/* Local functions */
/*******************/

static Word16 MakeDec_G729Opt(
               Word16 dSLE,    /* (i)  : differential low band energy */
               Word16 dSE,     /* (i)  : differential full band energy */
               Word16 SD,      /* (i)  : differential spectral distortion */
               Word16 dSZC     /* (i)  : differential zero crossing rate */
               )
{
	Word32 acc0;
	/*static unsigned statArr[15];*/
	/*static unsigned cnt	= 0;*/
	/*unsigned i;	*/
	/*if( !cnt )*/
	/*	for( i = 0; i < 15; i++ )*/
	/*		statArr[i]	= 0;*/
	/*cnt++;*/
	/*if( !( cnt & ( ( 1 << 9 ) - 1 ) ) )*/
	/*	printf( "stats: %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d\n", */
	/*		statArr[0], statArr[1], statArr[2], statArr[3], statArr[4], statArr[5], statArr[6], statArr[7], statArr[8], statArr[9], */
	/*		statArr[10], statArr[11], statArr[12], statArr[13], statArr[14] ); */

  /* 0.) SD vs dSZC */
 
	Word32 Ldeph_SD		= L_deposit_h(SD);
	Word32 Ldeph_dSE	= L_deposit_h(dSE);
	Word32 Ldeph_dSLE	= L_deposit_h(dSLE);

#if 0
	/*acc0 = L_mult(dSZC, -14680);          , Q15*Q23*2 = Q39   */
	acc0 = (dSZC * -14680) << 1;			  /* Q15*Q23*2 = Q39 */  
	/*acc0 = L_mac(acc0, 8192, -28521);     , Q15*Q23*2 = Q39 */
	acc0 += (8192 * -28521) << 1;			  /* Q15*Q23*2 = Q39 */
	/*acc0 = L_shr(acc0, 8);                , Q39 -> Q31 */
	acc0 >>= 8;
	/*acc0 = L_add(acc0, L_deposit_h(SD));*/
	acc0 += (L_deposit_h(SD));	
#else
	/*acc0 = (dSZC * -14680);			  , Q15*Q23*2 = Q39   */
	/*//acc0 += (8192 * -28521);			  , Q15*Q23*2 = Q39 */
	/*acc0 -= 233644032;				  , Q15*Q23*2 = Q39 */
	acc0 = dSZC * -14680 - 233644032;
	acc0 >>= 7;
	acc0 += Ldeph_SD;	
#endif
	if (acc0 > 0){
		/*printf( "1 MakeDec SD vs dSZC #1\n" );*/
		COND_PRINTF( "0 MakeDec SD vs dSZC #1\n" );
		/*statArr[0]++;*/
		return(VOICE);
	}

  /* 2.) dSE vs dSZC */
#if 0
  acc0 = L_mult(dSZC, 20480);           /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 16384);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
#else
#if 0
  /*acc0 = L_mult(dSZC, 20480);           , Q15*Q13*2 = Q29 */
  /*acc0 = (dSZC * 20480) << 1;           , Q15*Q13*2 = Q29 */
  acc0 = dSZC * 20480;           /* Q15*Q13*2 = Q29 */
  /*acc0 = L_mac(acc0, 8192, 16384);      , Q13*Q15*2 = Q29 */
  /*acc0 += 134217728 << 1;					, Q13*Q15*2 = Q29 */
  acc0 += 134217728;					/* Q13*Q15*2 = Q29 */
  /*acc0 = L_shr(acc0, 2);                , Q29 -> Q27 */
  /*acc0 >>= 2;*/
  /*acc0 >>= 1;*/
  acc0 >>= 1;
  /*acc0 += L_add(acc0, L_deposit_h(dSE));*/
#else
	acc0 = ( dSZC * 20480 + 134217728 ) >> 1;
#endif
  acc0 += Ldeph_dSE;
#endif
  if (acc0 < 0){
	COND_PRINTF( "2 MakeDec dSE vs dSZC #1\n" );
	/*statArr[1]++;*/
	return(VOICE);
  }

  /* 1.) */
#if 0
  acc0 = L_mult(dSZC, 19065);           /* Q15*Q22*2 = Q38 */
  acc0 = L_mac(acc0, 8192, -19446);     /* Q15*Q22*2 = Q38 */
  acc0 = L_shr(acc0, 7);                /* Q38 -> Q31 */
  acc0 = L_add(acc0, L_deposit_h(SD));
#else
#if 0
  /*acc0 = L_mult(dSZC, 19065);           , Q15*Q22*2 = Q38 */
  acc0 = (dSZC * 19065) << 1;           /* Q15*Q22*2 = Q38 */
  /*acc0 = L_mac(acc0, 8192, -19446);     , Q15*Q22*2 = Q38 */
  /*acc0 += (8192 * -19446) << 1;			, Q15*Q22*2 = Q38 */
  acc0 -= 159301632 << 1;			/* Q15*Q22*2 = Q38 */
  /*acc0 = L_shr(acc0, 7);                , Q38 -> Q31 */
  acc0 >>= 7;
#else
  acc0 = ( dSZC * 19065 - 159301632 ) >> 6;           /* Q15*Q22*2 = Q38 */
  /*acc0 -= 159301632;			, Q15*Q22*2 = Q38 */
  /*acc0 >>= 6;*/
#endif
  /*acc0 = L_add(acc0, L_deposit_h(SD));*/
  acc0 += Ldeph_SD;
#endif
  if (acc0 > 0){
	COND_PRINTF( "1 MakeDec SD vs dSZC #2\n" );
	/*statArr[2]++;*/
    return(VOICE);
  }

  /* 2.) dSE vs dSZC */
#if 0
  acc0 = L_mult(dSZC, 20480);           /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 16384);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
#else
#if 0   /*acc0 = L_mult(dSZC, 20480);           , Q15*Q13*2 = Q29 */
  acc0 = (dSZC * 20480) << 1;           /* Q15*Q13*2 = Q29 */
  /*acc0 = L_mac(acc0, 8192, 16384);      , Q13*Q15*2 = Q29 */
  acc0 += 134217728 << 1;		      /* Q13*Q15*2 = Q29 */
  /*acc0 = L_shr(acc0, 2);                , Q29 -> Q27 */
  acc0 >>= 2;
  /*acc0 = L_add(acc0, L_deposit_h(dSE));*/
  acc0 += Ldeph_dSE;
#else
  /*acc0 = dSZC * 20480 + 134217728;           , Q15*Q13*2 = Q29 */
  /*acc0 >>= 1;*/
  acc0 = dSZC * 10240 + 67108864;           /* Q15*Q13*2 = Q29 */
  acc0 += Ldeph_dSE;
#endif
#endif
  if (acc0 < 0){
	COND_PRINTF( "2 MakeDec dSE vs dSZC #1\n" );
	/*statArr[2]++;*/
	return(VOICE);
  }

  /* 3.) */
#if 0  
  acc0 = L_mult(dSZC, -16384);          /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 19660);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
#else
#if 0
  /*acc0 = L_mult(dSZC, -16384);          , Q15*Q13*2 = Q29 */
  acc0 = ( dSZC * -16384) << 1;          /* Q15*Q13*2 = Q29 */
  /*acc0 = L_mac(acc0, 8192, 19660);      , Q13*Q15*2 = Q29 */
  acc0 += (8192 * 19660) << 1;      /* Q13*Q15*2 = Q29 */
  /*acc0 = L_shr(acc0, 2);                , Q29 -> Q27 */
  acc0 >>= 2;
  /*acc0 = L_add(acc0, L_deposit_h(dSE));*/
#else
  acc0 = ( dSZC * -16384 + 161054720 ) >> 1;          /* Q15*Q13*2 = Q29 */
#endif
  acc0 += Ldeph_dSE;
#endif
  if (acc0 < 0){
	COND_PRINTF( "3 MakeDec dSE vs dSZC #2\n" );
	/*statArr[3]++;*/
    return(VOICE);
  }

  /*4.) */
#if 0
  acc0 = L_mult(dSE, 32767);            /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 1024, 30802);      /* Q10*Q16*2 = Q27 */
#else
  acc0 = (dSE * 32767) /*<< 1*/;       /* The shift is omitted because it does not change the resulting sign*/
  acc0 += (1024 * 30802) /*<< 1*/;      /* Q10*Q16*2 = Q27 */
#endif
  if (acc0 < 0){
	COND_PRINTF( "4 MakeDec dSE vs dSZC #3\n" );
 	/*statArr[4]++;*/
   return(VOICE);
  }

  /* 5.) dSE vs SD */
#if 0
  acc0 = L_mult(SD, -28160);            /* Q15*Q5*2 = Q22 */
  acc0 = L_mac(acc0, 64, 19988);        /* Q6*Q14*2 = Q22 */
  acc0 = L_mac(acc0, dSE, 512);         /* Q11*Q9*2 = Q22 */
#else
#if 0  /*acc0 = L_mult(SD, -28160);            , Q15*Q5*2 = Q22 */
  acc0 = (SD * -28160) << 1;            /* Q15*Q5*2 = Q22 */
  /*acc0 = L_mac(acc0, 64, 19988);        , Q6*Q14*2 = Q22 */
  acc0 += (64 * 19988) << 1;        /* Q6*Q14*2 = Q22 */
  /*acc0 = L_mac(acc0, dSE, 512);         , Q11*Q9*2 = Q22 */
  acc0 += (dSE * 512) << 1;         /* Q11*Q9*2 = Q22 */
#else
	acc0 = SD * -28160 + 1279232 + dSE * 512; /* The shift was omitted*/
#endif
#endif
  if (acc0 < 0){
	COND_PRINTF( "5 MakeDec dSE vs SD #1\n" );
	/*statArr[5]++;*/
    return(VOICE);
  }
  
  /* 6.) */
#if 0
  acc0 = L_mult(SD, 32767);             /* Q15*Q15*2 = Q31 */
  acc0 = L_mac(acc0, 32, -30199);       /* Q5*Q25*2 = Q31 */
  if (acc0 > 0){
#else
  /*acc0 = L_mult(SD, 32767);             , Q15*Q15*2 = Q31 */
  /*acc0 = L_mac(acc0, 32, -30199);       , Q5*Q25*2 = Q31 */
  /* Omitting the left shift (does not change the sign)*/
  /*acc0	= SD * 32767 - 966368;*/
  if( SD * 32767 > 966368 ){
#endif
	COND_PRINTF( "6 MakeDec dSE vs SD #2\n" );
	/*statArr[6]++;*/
    return(VOICE);
  }

  /* 7.) dSLE vs dSZC */
#if 0
  acc0 = L_mult(dSZC, -20480);          /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 22938);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
#else
#if 0  /*acc0 = L_mult(dSZC, -20480);          , Q15*Q13*2 = Q29 */
  acc0 = (dSZC * -20480) << 1;          /* Q15*Q13*2 = Q29 */
  /*acc0 = L_mac(acc0, 8192, 22938);      , Q13*Q15*2 = Q29 */
  acc0 += (8192 * 22938) << 1;      /* Q13*Q15*2 = Q29 */
  /*acc0 = L_shr(acc0, 2);                , Q29 -> Q27 */
  acc0 >>= 2;
#else
  acc0 = ( dSZC * -20480 + 187908096 ) >> 1;          /* Q15*Q13*2 = Q29 */
#endif
  /*acc0 = L_add(acc0, L_deposit_h(dSE));*/
  acc0 += Ldeph_dSE;
#endif
  if (acc0 < 0){
	COND_PRINTF( "7 MakeDec dSLE vs dSZC #1\n" );
	/*statArr[7]++;*/
    return(VOICE);
  }

  /* 8.) */
#if 0
  acc0 = L_mult(dSZC, 23831);           /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 4096, 31576);      /* Q12*Q16*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
#else
  acc0 = ( dSZC * 23831 + 129335296 ) >> 1;
  acc0 += Ldeph_dSE;
#endif
  if (acc0 < 0){
	COND_PRINTF( "8 MakeDec dSLE vs dSZC #2\n" );
	/*statArr[8]++;*/
    return(VOICE);
  }
  
  /*9.) */
#if 0
  acc0 = L_mult(dSE, 32767);            /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 2048, 17367);      /* Q11*Q15*2 = Q27 */
#else
  acc0 = dSE * 32767 + 35567616;	/* Shift weggelassen*/
#endif
  if (acc0 < 0){
  COND_PRINTF( "9 MakeDec dSLE vs dSZC #3\n" );
	/*statArr[9]++;*/
    return(VOICE);
  }

  /* 10.) dSLE vs SD */
#if 0
  acc0 = L_mult(SD, -22400);            /* Q15*Q4*2 = Q20 */
  acc0 = L_mac(acc0, 32, 25395);        /* Q5*Q14*2 = Q20 */
  acc0 = L_mac(acc0, dSLE, 256);        /* Q11*Q8*2 = Q20 */
#else
  acc0 = SD * -22400 + 812640 + dSLE * 256;	/* Shift weggelassen*/
#endif
  if (acc0 < 0){
	COND_PRINTF( "10 MakeDec dSLE vs SD #1\n" );
	/*statArr[10]++;*/
    return(VOICE);
  }  

  /* 11.) dSLE vs dSE */
#if 0
  acc0 = L_mult(dSE, -30427);           /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 256, -29959);      /* Q8*Q18*2 = Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSLE));
#else
  acc0 = ( dSE * -30427 - 7669504 ) << 1;
  acc0 += Ldeph_dSLE;
#endif
  if (acc0 > 0){
	COND_PRINTF( "11 MakeDec dSLE vs dSE #1\n" );
 	/*statArr[11]++;*/
   return(VOICE);
  }

  /* 12.) */
#if 0
  acc0 = L_mult(dSE, -23406);           /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 512, 28087);       /* Q19*Q17*2 = Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSLE));
#else
  acc0 = ( dSE * -23406 + 14380544 ) << 1;
  acc0 += Ldeph_dSLE;
#endif
  if (acc0 < 0){
 	COND_PRINTF( "12 MakeDec dSLE vs dSE #2\n" );
	/*statArr[12]++;*/
   return(VOICE);
  }

  /* 13.) */
#if 0
  acc0 = L_mult(dSE, 24576);            /* Q11*Q14*2 = Q26 */
  acc0 = L_mac(acc0, 1024, 29491);      /* Q10*Q15*2 = Q26 */
  acc0 = L_mac(acc0, dSLE, 16384);      /* Q11*Q14*2 = Q26 */
#else
  acc0 = dSE * 24576 + 30198784;	/* Shift weggelassen*/
  acc0 += dSLE * 16384;				/* Shift weggelassen*/
#endif
  if (acc0 < 0){
 	COND_PRINTF( "13 MakeDec dSLE vs dSE #3\n" );
	/*statArr[13]++;*/
    return(VOICE);
  }

	/* 14.) */
	  COND_PRINTF( "14 MakeDec: no criterion fulfilled!\n" );
	/*statArr[14]++;*/
	return (NOISE);
}


#if NEVER_USE_THIS /* 2005-01-12*/
static Word16 MakeDec(
               Word16 dSLE,    /* (i)  : differential low band energy */
               Word16 dSE,     /* (i)  : differential full band energy */
               Word16 SD,      /* (i)  : differential spectral distortion */
               Word16 dSZC     /* (i)  : differential zero crossing rate */
               )
{
  Word32 acc0;
  
  /* SD vs dSZC */
  acc0 = L_mult(dSZC, -14680);          /* Q15*Q23*2 = Q39 */  
  acc0 = L_mac(acc0, 8192, -28521);     /* Q15*Q23*2 = Q39 */
  acc0 = L_shr(acc0, 8);                /* Q39 -> Q31 */
  acc0 = L_add(acc0, L_deposit_h(SD));
  if (acc0 > 0){
	/*printf( "1 MakeDec SD vs dSZC #1\n" );*/
	COND_PRINTF( "1 MakeDec SD vs dSZC #1\n" );
    return(VOICE);
  }

  acc0 = L_mult(dSZC, 19065);           /* Q15*Q22*2 = Q38 */
  acc0 = L_mac(acc0, 8192, -19446);     /* Q15*Q22*2 = Q38 */
  acc0 = L_shr(acc0, 7);                /* Q38 -> Q31 */
  acc0 = L_add(acc0, L_deposit_h(SD));
  if (acc0 > 0){
	COND_PRINTF( "2 MakeDec SD vs dSZC #2\n" );
    return(VOICE);
  }

  /* dSE vs dSZC */
  acc0 = L_mult(dSZC, 20480);           /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 16384);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
  if (acc0 < 0){
	COND_PRINTF( "3 MakeDec dSE vs dSZC #1\n" );
	return(VOICE);
  }

  acc0 = L_mult(dSZC, -16384);          /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 19660);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
  if (acc0 < 0){
	COND_PRINTF( "4 MakeDec dSE vs dSZC #2\n" );
    return(VOICE);
  }

  acc0 = L_mult(dSE, 32767);            /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 1024, 30802);      /* Q10*Q16*2 = Q27 */
  if (acc0 < 0){
	COND_PRINTF( "5 MakeDec dSE vs dSZC #3\n" );
    return(VOICE);
  }

  /* dSE vs SD */
  acc0 = L_mult(SD, -28160);            /* Q15*Q5*2 = Q22 */
  acc0 = L_mac(acc0, 64, 19988);        /* Q6*Q14*2 = Q22 */
  acc0 = L_mac(acc0, dSE, 512);         /* Q11*Q9*2 = Q22 */
  if (acc0 < 0){
	COND_PRINTF( "6 MakeDec dSE vs SD #1\n" );
    return(VOICE);
  }
  
  acc0 = L_mult(SD, 32767);             /* Q15*Q15*2 = Q31 */
  acc0 = L_mac(acc0, 32, -30199);       /* Q5*Q25*2 = Q31 */
  if (acc0 > 0){
	COND_PRINTF( "7 MakeDec dSE vs SD #2\n" );
    return(VOICE);
  }

  /* dSLE vs dSZC */
  acc0 = L_mult(dSZC, -20480);          /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 8192, 22938);      /* Q13*Q15*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
  if (acc0 < 0){
	COND_PRINTF( "8 MakeDec dSLE vs dSZC #1\n" );
    return(VOICE);
  }

  acc0 = L_mult(dSZC, 23831);           /* Q15*Q13*2 = Q29 */
  acc0 = L_mac(acc0, 4096, 31576);      /* Q12*Q16*2 = Q29 */
  acc0 = L_shr(acc0, 2);                /* Q29 -> Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSE));
  if (acc0 < 0){
	COND_PRINTF( "9 MakeDec dSLE vs dSZC #2\n" );
    return(VOICE);
  }
  
  acc0 = L_mult(dSE, 32767);            /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 2048, 17367);      /* Q11*Q15*2 = Q27 */
  if (acc0 < 0){
	COND_PRINTF( "10 MakeDec dSLE vs dSZC #3\n" );
    return(VOICE);
  }

  /* dSLE vs SD */
  acc0 = L_mult(SD, -22400);            /* Q15*Q4*2 = Q20 */
  acc0 = L_mac(acc0, 32, 25395);        /* Q5*Q14*2 = Q20 */
  acc0 = L_mac(acc0, dSLE, 256);        /* Q11*Q8*2 = Q20 */
  if (acc0 < 0){
	COND_PRINTF( "11 MakeDec dSLE vs SD #1\n" );
    return(VOICE);
  }  

  /* dSLE vs dSE */
  acc0 = L_mult(dSE, -30427);           /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 256, -29959);      /* Q8*Q18*2 = Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSLE));
  if (acc0 > 0){
	COND_PRINTF( "12 MakeDec dSLE vs dSE #1\n" );
    return(VOICE);
  }

  acc0 = L_mult(dSE, -23406);           /* Q11*Q15*2 = Q27 */
  acc0 = L_mac(acc0, 512, 28087);       /* Q19*Q17*2 = Q27 */
  acc0 = L_add(acc0, L_deposit_h(dSLE));
  if (acc0 < 0){
 	COND_PRINTF( "13 MakeDec dSLE vs dSE #2\n" );
   return(VOICE);
  }

  acc0 = L_mult(dSE, 24576);            /* Q11*Q14*2 = Q26 */
  acc0 = L_mac(acc0, 1024, 29491);      /* Q10*Q15*2 = Q26 */
  acc0 = L_mac(acc0, dSLE, 16384);      /* Q11*Q14*2 = Q26 */
  if (acc0 < 0){
 	COND_PRINTF( "14 MakeDec dSLE vs dSE #3\n" );
    return(VOICE);
  }

	/*COND_PRINTF( "15 MakeDec: no criterion fulfilled!\n" );*/
	/*printf( "15 MakeDec: no criterion fulfilled!\n" ); */
	return (NOISE);
}
#endif

void Log2_G729Bopt(
  Word32 L_x,       /* (i) Q0 : input value                                 */
  Word16 *exponent, /* (o) Q0 : Integer part of Log2.   (range: 0<=val<=30) */
  Word16 *fraction  /* (o) Q15: Fractional  part of Log2. (range: 0<=val<1) */
)
{
  Word16 exp, i, a, tmp;
  Word32 L_y;

  extern const Word16 tablog[33];

  if( L_x <= (Word32)0 )
  {
    *exponent = 0;
    *fraction = 0;
    return;
  }

  exp = norm_l(L_x);
  /*L_x = L_shl(L_x, exp );               , L_x is normalized */
  L_x <<= exp;

  /**exponent = sub(30, exp);*/
  *exponent = 30 - exp;

  /*L_x = L_shr(L_x, 9);*/
  L_x >>= 9;
  i   = extract_h(L_x);                 /* Extract b25-b31 */
  /*L_x = L_shr(L_x, 1);*/
  L_x >>= 1;
  a   = extract_l(L_x);                 /* Extract b10-b24 of fraction */
  /*a   = a & (Word16)0x7fff;*/
  a   &= (Word16)0x7fff;

  /*i   = sub(i, 32);*/
  i   -= 32;

  L_y = L_deposit_h(tablog[i]);          /* tablog[i] << 16        */
  /*tmp = sub(tablog[i], tablog[i+1]);      , tablog[i] - tablog[i+1] */
  tmp = tablog[i] - tablog[i+1];      /* tablog[i] - tablog[i+1] */
  /*L_y = L_msu(L_y, tmp, a);             , L_y -= tmp*a*2        */
  L_y -= (tmp * a) << 1;             /* L_y -= tmp*a*2        */

  *fraction = extract_h( L_y);

  return;
}






