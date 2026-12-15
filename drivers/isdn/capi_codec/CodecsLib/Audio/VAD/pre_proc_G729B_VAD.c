/*
   ITU-T G.729 Speech Coder ANSI-C Source Code
   Version 3.3    Last modified: December 26, 1995

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies
   All rights reserved.
*/

/*------------------------------------------------------------------------*
 * Function Pre_Process_G729B()                                                 *
 *                                                                        *
 * Preprocessing of input speech.                                         *
 *   - 2nd order high pass filter with cut off frequency at 140 Hz.       *
 *   - Divide input by two.                                               *
 *-----------------------------------------------------------------------*/

#include "typedef.h"
#include "../basop.h"

#include "oper_32b.h"

#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k.h"
#include "tab_ld8k.h"

/*------------------------------------------------------------------------*
 * 2nd order high pass filter with cut off frequency at 140 Hz.           *
 * Designed with SPPACK efi command -40 dB att, 0.25 ri.                  *
 *                                                                        *
 * Algorithm:                                                             *
 *                                                                        *
 *  y[i] = b[0]*x[i]/2 + b[1]*x[i-1]/2 + b[2]*x[i-2]/2                    *
 *                     + a[1]*y[i-1]   + a[2]*y[i-2];                     *
 *                                                                        *
 *     b[3] = {0.92727435E+00, -0.18544941E+01, 0.92727435E+00};          *
 *     a[3] = {0.10000000E+01, 0.19059465E+01, -0.91140240E+00};          *
 *                                                                        *
 *  Input are divided by two in the filtering process.                    *
 *-----------------------------------------------------------------------*/


/* Static values to be preserved between calls */
/* y[] values is keep in double precision      */

/*static Word16  y2_hi,  y2_lo,  y1_hi,  y1_lo,  x0,  x1;*/


/* Initialization of static values */

void Init_Pre_Process( SITUVAD * pITUVAD )
{
   pITUVAD->preProc.y2_hi 	= 0;
   pITUVAD->preProc.y2_lo 	= 0;
   pITUVAD->preProc.y1_hi 	= 0;
   pITUVAD->preProc.y1_lo 	= 0;
   pITUVAD->preProc.x0		= 0;
   pITUVAD->preProc.x1		= 0;
}

#if 1
void Pre_Process_G729Bopt(
  SITUVAD * pITUVAD
  )
{
	Word16 i, x2;
	Word32 L_tmp;

	Word16 x0 		= pITUVAD->preProc.x0;
	Word16 x1 		= pITUVAD->preProc.x1;
	Word16 y1_hi	= pITUVAD->preProc.y1_hi;
	Word16 y1_lo	= pITUVAD->preProc.y1_lo;
	Word16 y2_hi	= pITUVAD->preProc.y2_hi;
	Word16 y2_lo	= pITUVAD->preProc.y2_lo;

	Word16 *pNS		= pITUVAD->pNewSpeech;

	for(i=0; i<L_FRAME; i++)
	{
		x2 =  x1;	x1 =  x0;	x0 = *pNS;
		L_tmp	= ( x0 * b140_0 + x1 * b140_1 + x2 * b140_2 ) << 1;
		L_tmp  += Mpy_32_16( y1_hi,  y1_lo, a140_1);
		L_tmp  += Mpy_32_16( y2_hi,  y2_lo, a140_2);
		L_tmp	= L_tmp << 3;     
		*pNS++	= round(L_tmp);
		y2_hi	= y1_hi; y2_lo	= y1_lo;
		L_Extract(L_tmp, &y1_hi, &y1_lo);
		i++; 

		x2 =  x1;	x1 =  x0;	x0 = *pNS;
		L_tmp	= ( x0 * b140_0 + x1 * b140_1 + x2 * b140_2 ) << 1;
		L_tmp  += Mpy_32_16( y1_hi,  y1_lo, a140_1);
		L_tmp  += Mpy_32_16( y2_hi,  y2_lo, a140_2);
		L_tmp	= L_tmp << 3;     
		*pNS++	= round(L_tmp);
		y2_hi	= y1_hi; y2_lo	= y1_lo;
		L_Extract(L_tmp, &y1_hi, &y1_lo);
	}

	pITUVAD->preProc.x0 	= x0;
	pITUVAD->preProc.x1 	= x1;
	pITUVAD->preProc.y1_hi	= y1_hi;
	pITUVAD->preProc.y1_lo	= y1_lo;
	pITUVAD->preProc.y2_hi	= y2_hi;
	pITUVAD->preProc.y2_lo	= y2_lo;

	return;
}
#endif

#if 0 /* 2005-01-05_1848*/
void Pre_Process_G729Bopt(
  SITUVAD * pITUVAD
  )          /* length of signal    */
{
	Word16 i, x2;
	Word32 L_tmp;

	Word16 x0 		= pITUVAD->preProc.x0;
	Word16 x1 		= pITUVAD->preProc.x1;
	Word16 y1_hi	= pITUVAD->preProc.y1_hi;
	Word16 y1_lo	= pITUVAD->preProc.y1_lo;
	Word16 y2_hi	= pITUVAD->preProc.y2_hi;
	Word16 y2_lo	= pITUVAD->preProc.y2_lo;

	Word16 *pNS		= pITUVAD->pNewSpeech;

	for(i=0; i<L_FRAME; i++)
	{
		x2 =  x1;
		x1 =  x0;
		x0 = *pNS;

		L_tmp	= Mpy_32_16( y1_hi,  y1_lo, a140_1);
		L_tmp  += Mpy_32_16( y2_hi,  y2_lo, a140_2);
		L_tmp  += ( x0 * b140_0 + x1 * b140_1 + x2 * b140_2 ) << 1;
		
		L_tmp	= L_tmp << 3;      /* Q28 --> Q31 (Q12 --> Q15) */
		*pNS++	= round(L_tmp);

		y2_hi	= y1_hi;
		y2_lo	= y1_lo;
		L_Extract(L_tmp, &y1_hi, &y1_lo);
	}

	pITUVAD->preProc.x0 	= x0;
	pITUVAD->preProc.x1 	= x1;
	pITUVAD->preProc.y1_hi	= y1_hi;
	pITUVAD->preProc.y1_lo	= y1_lo;
	pITUVAD->preProc.y2_hi	= y2_hi;
	pITUVAD->preProc.y2_lo	= y2_lo;

	return;
}
#endif


#if 0 /* 2005-01-05_1801*/
void Pre_Process_G729Bopt(
  SITUVAD * pITUVAD
  )          /* length of signal    */
{
	Word16 i, x2;
	Word32 L_tmp;

	Word16 x0 		= pITUVAD->preProc.x0;
	Word16 x1 		= pITUVAD->preProc.x1;
	Word16 y1_hi	= pITUVAD->preProc.y1_hi;
	Word16 y1_lo	= pITUVAD->preProc.y1_lo;
	Word16 y2_hi	= pITUVAD->preProc.y2_hi;
	Word16 y2_lo	= pITUVAD->preProc.y2_lo;

	Word16 *pNS		= pITUVAD->pNewSpeech;

	for(i=0; i<L_FRAME; i++)
	{
		x2 =  x1;
		x1 =  x0;
		/*x0 = (pITUVAD->pNewSpeech)[i];*/
		x0 = *pNS;

		/*  y[i] = b[0]*x[i]/2 + b[1]*x[i-1]/2 + b140[2]*x[i-2]/2  */
		/*                     + a[1]*y[i-1] + a[2] * y[i-2];      */

		L_tmp     = Mpy_32_16( y1_hi,  y1_lo, a140[1]);
		/*L_tmp     = L_add(L_tmp, Mpy_32_16( y2_hi,  y2_lo, a140[2]));*/
		L_tmp     = L_tmp + Mpy_32_16( y2_hi,  y2_lo, a140[2]);
		/*L_tmp     = L_mac(L_tmp, x0, b140[0]);*/
		L_tmp    += ( x0 * b140[0] ) << 1;
		/*L_tmp     = L_mac(L_tmp, x1, b140[1]);*/
		L_tmp    += ( x1 * b140[1] ) << 1;
		/*L_tmp     = L_mac(L_tmp, x2, b140[2]);*/
		L_tmp    += ( x2 * b140[2] ) << 1;
		/*L_tmp     = L_shl(L_tmp, 3);      , Q28 --> Q31 (Q12 --> Q15) */
		L_tmp     = L_tmp << 3;      /* Q28 --> Q31 (Q12 --> Q15) */
		/*signal[i] = round(L_tmp);*/
		/*(pITUVAD->pNewSpeech)[i] = round(L_tmp);*/
		*pNS++ = round(L_tmp);

		y2_hi =  y1_hi;
		y2_lo =  y1_lo;
		L_Extract(L_tmp, & y1_hi, &y1_lo);
	}

	pITUVAD->preProc.x0 	= x0;
	pITUVAD->preProc.x1 	= x1;
	pITUVAD->preProc.y1_hi	= y1_hi;
	pITUVAD->preProc.y1_lo	= y1_lo;
	pITUVAD->preProc.y2_hi	= y2_hi;
	pITUVAD->preProc.y2_lo	= y2_lo;

	return;
}
#endif

void Pre_Process_G729B(
  Word16 lg,
  SITUVAD * pITUVAD
  )          /* length of signal    */
{
  Word16 i, x2;
  Word32 L_tmp;

  for(i=0; i<lg; i++)
  {
     x2 =  pITUVAD->preProc.x1;
      pITUVAD->preProc.x1 =  pITUVAD->preProc.x0;
      /*pITUVAD->preProc.x0 = signal[i];*/
      pITUVAD->preProc.x0 = (pITUVAD->pNewSpeech)[i];

     /*  y[i] = b[0]*x[i]/2 + b[1]*x[i-1]/2 + b140[2]*x[i-2]/2  */
     /*                     + a[1]*y[i-1] + a[2] * y[i-2];      */

     L_tmp     = Mpy_32_16( pITUVAD->preProc.y1_hi,  pITUVAD->preProc.y1_lo, a140[1]);
     L_tmp     = L_add(L_tmp, Mpy_32_16( pITUVAD->preProc.y2_hi,  pITUVAD->preProc.y2_lo, a140[2]));
     L_tmp     = L_mac(L_tmp,  pITUVAD->preProc.x0, b140[0]);
     L_tmp     = L_mac(L_tmp,  pITUVAD->preProc.x1, b140[1]);
     L_tmp     = L_mac(L_tmp, x2, b140[2]);
     L_tmp     = L_shl(L_tmp, 3);      /* Q28 --> Q31 (Q12 --> Q15) */
     /*signal[i] = round(L_tmp);*/
     (pITUVAD->pNewSpeech)[i] = round(L_tmp);

      pITUVAD->preProc.y2_hi =  pITUVAD->preProc.y1_hi;
      pITUVAD->preProc.y2_lo =  pITUVAD->preProc.y1_lo;
     L_Extract(L_tmp, & pITUVAD->preProc.y1_hi, & pITUVAD->preProc.y1_lo);
  }
  return;
}
