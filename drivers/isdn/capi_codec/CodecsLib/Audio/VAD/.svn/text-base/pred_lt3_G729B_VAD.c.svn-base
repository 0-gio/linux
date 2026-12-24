/*
   ITU-T G.729 Speech Coder ANSI-C Source Code
   Version 3.3    Last modified: December 26, 1995

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies
   All rights reserved.
*/

/*-------------------------------------------------------------------*
 * Function  Pred_lt_3_G729Borig()                                             *
 *           ~~~~~~~~~~~                                             *
 *-------------------------------------------------------------------*
 * Compute the result of long term prediction with fractional        *
 * interpolation of resolution 1/3.                                  *
 *                                                                   *
 * On return exc[0..L_subfr-1] contains the interpolated signal      *
 *   (adaptive codebook excitation)                                  *
 *-------------------------------------------------------------------*/

#include "typedef.h"
#include "../basop.h"

#include "VADGlobals.h"					/* file with supplements by Peter */
#include "ld8k.h"
#include "tab_ld8k.h"


#if 0	/* später einmal einsetzen*/
#define OUT_OF_SPECS_OPTIMIZATION
#undef	OUT_OF_SPECS_OPTIMIZATION
void Pred_lt_3_G729AnnaOpt(
  Word16   exc[],       /* in/out: excitation buffer */
  const Word16 *x0,
  int   frac        /* input : fraction of lag   */
)
{
  const Word16 *c1 = &inter_3l[frac];
  const Word16 *c2 = &inter_3l[UP_SAMP-frac];
  int j;
  for (j=0; j<L_SUBFR; j++)
  {
    int i;
    const Word16 *x1, *x2;
    Word32 s;

    x1 = x0++;
    x2 = x0;

#ifndef OUT_OF_SPECS_OPTIMIZATION
    s = 0;
    for(i=0; i< L_INTER10; i++)
    {
		Word32 newS;
		Word32 L_produit;

		L_produit = (*x1-- * *c1) << 1;
		newS = s + L_produit;

		if (((s ^ L_produit) >= 0)  &&  ((newS ^ s) < 0)) {
    		newS = (s < 0) ? MIN_32 : MAX_32;
		}
		s = newS;
		L_produit = (*x2++ * *c2) << 1;
		newS = s + L_produit;
#if 0   /* Kein Overflow mit den vorhandenen Testvektoren an dieser Stelle!*/
		if (((s ^ L_produit) >= 0)  &&  ((newS ^ s) < 0)) {
			newS = (s < 0) ? MIN_32 : MAX_32;
		}
#endif
		s = newS;
        c1 += UP_SAMP;
        c2 += UP_SAMP;
    }
    exc[j] = round(s);
#else /*OUT_OF_SPECS_OPTIMIZATION*/
	/*decoding of ref. vector overflow.pst different*/
    s = 0x4000;
    for(i=0; i< L_INTER10/2; i++)
    {
		s += x1[0] * c1[0];
		s += x1[-1] * c1[UP_SAMP];
		s += x2[0] * c2[0];
		s += x2[1] * c2[UP_SAMP];
        c1 += 2*UP_SAMP;
        c2 += 2*UP_SAMP;
        x1 -= 2;
        x2 += 2;
    }
    exc[j] = (Word16)(s>>15);
#endif /*OUT_OF_SPECS_OPTIMIZATION*/
    c1 -= L_INTER10 * UP_SAMP;
    c2 -= L_INTER10 * UP_SAMP;
  }
}
#endif 

#if 1
void Pred_lt_3_G729Bopt(			/* used by VAD or DTX*/
  Word16   exc[],       /* in/out: excitation buffer */
  Word16   T0,          /* input : integer pitch lag */
  Word16   frac        /* input : fraction of lag   */
  /*Word16   L_subfr      , input : subframe size     */
)
{
  Word16   j, k;
  Word16   *x0, *x1, *x2;
  const Word16   *c1, *c2;
  Word16   c1_0, c1_1 , c1_2 , c1_3 , c1_4 , c1_5 , c1_6 , c1_7 , c1_8 , c1_9;
  Word16   c2_0, c2_1 , c2_2 , c2_3 , c2_4 , c2_5 , c2_6 , c2_7 , c2_8 , c2_9;
  Word16   pc1Arr[L_INTER10];
  Word16   *px1		= NULL;
  Word16   *px2		= NULL;
  Word16   *pc1		= NULL;
  Word32	s;

	/*printf( "Pred_lt_3_G729Borig\n" );*/

	x0 = &exc[-T0];

	frac = negate(frac);
	if (frac < 0){
		/*frac = add(frac, UP_SAMP);*/
		frac = frac + UP_SAMP;
		x0--;
	}

	c1	= &inter_3l[frac];
	/*c2	= &inter_3l[sub(UP_SAMP,frac)];*/
	c2	= &inter_3l[UP_SAMP - frac];

	k		= 0;
	c1_0	= c1[k]; 	c2_0	= c2[k]; 	k += UP_SAMP;
	c1_1 	= c1[k]; 	c2_1 	= c2[k]; 	k += UP_SAMP;
	c1_2 	= c1[k]; 	c2_2 	= c2[k]; 	k += UP_SAMP;
	c1_3 	= c1[k]; 	c2_3 	= c2[k]; 	k += UP_SAMP;
	c1_4 	= c1[k]; 	c2_4 	= c2[k]; 	k += UP_SAMP;
	c1_5 	= c1[k]; 	c2_5 	= c2[k]; 	k += UP_SAMP;
	c1_6 	= c1[k]; 	c2_6 	= c2[k]; 	k += UP_SAMP;
	c1_7 	= c1[k]; 	c2_7 	= c2[k]; 	k += UP_SAMP;
	c1_8 	= c1[k]; 	c2_8 	= c2[k]; 	k += UP_SAMP;
	c1_9 	= c1[k];	c2_9 	= c2[k];		
	
	
	for (j=0; j<L_SUBFR; j++){

		x1	= x0++;
		px1	= x1;
		x2	= x0;
		px2	= x2;
		pc1	= pc1Arr;
		s = 0;
		/*for(i=0, k=0; i< L_INTER10; i++, k+=UP_SAMP){*/
		/*  s = L_mac(s, x1[-i], c1[k]);*/
		/*  s = L_mac(s, x2[i],  c2[k]);*/
		/*}*/

		/*k	= 0;*/
		/*s	= L_mac(s, *px1--, c1[k]); 	s	= L_mac(s, *px2++, c2[k]); k  += UP_SAMP;*/
		/*s	= L_add(s, *px1-- * c1[k]); 	s	= L_mac(s, *px2++, c2[k]); k  += UP_SAMP;*/

		s  += ( *px1-- * c1_0 ) << 1;   	s	+= ( *px2++ * c2_0 ) << 1; 
		s  += ( *px1-- * c1_1 ) << 1;   	s	+= ( *px2++ * c2_1 ) << 1; 
		s  += ( *px1-- * c1_2 ) << 1;   	s	+= ( *px2++ * c2_2 ) << 1; 
		s  += ( *px1-- * c1_3 ) << 1;   	s	+= ( *px2++ * c2_3 ) << 1; 
		s  += ( *px1-- * c1_4 ) << 1;   	s	+= ( *px2++ * c2_4 ) << 1; 
		s  += ( *px1-- * c1_5 ) << 1;   	s	+= ( *px2++ * c2_5 ) << 1; 
		s  += ( *px1-- * c1_6 ) << 1;   	s	+= ( *px2++ * c2_6 ) << 1; 
		s  += ( *px1-- * c1_7 ) << 1;   	s	+= ( *px2++ * c2_7 ) << 1; 
		s  += ( *px1-- * c1_8 ) << 1;   	s	+= ( *px2++ * c2_8 ) << 1; 
		s  += ( *px1   * c1_9 ) << 1;   	s	+= ( *px2   * c2_9 ) << 1;
		
		/*s  += ( *px1-- * c1_0 	  + *px2++ * c2_0 ) << 1;  */
		/* 9 mal*/
		/*s  += ( *px1   * c1_9 	  + *px2   * c2_9 ) << 1;  */

		/*s  += ( *px1-- * c1_0 ) << 1;   	s	+= ( *px2++ * c2[k] ) << 1; k  += UP_SAMP;*/
		/* 9 mal*/
		/*s  += ( *px1   * c1_9 ) << 1;   	s	+= ( *px2   * c2[k] ) << 1;*/

		/*s  += ( *px1-- * *pc1++ ) << 1;   	s	+= ( *px2++ * c2[k] ) << 1; k  += UP_SAMP;*/
		/* 9 mal*/
		/*s  += ( *px1   * *pc1++ ) << 1;   	s	+= ( *px2   * c2[k] ) << 1;*/

		/*s  += ( *px1-- * c1[k] ) << 1;   	s	+= ( *px2++ * c2[k] ) << 1; k  += UP_SAMP;*/
		/* 9 mal*/
		/*s  += ( *px1 * c1[k] ) << 1;   		s	+= ( *px2   * c2[k] ) << 1;*/
		
		/*s  += ( *px1-- * c1[k] + *px2++ * c2[k] ) << 1; k  += UP_SAMP;*/
		/* 9 mal*/
		/*s  += ( *px1 * c1[k] + *px2 * c2[k] ) << 1;*/

		/*s  += *px1-- * c1[k] ;   	s	+= *px2++ * c2[k]; k  += UP_SAMP;*/
		/* 9 mal*/
		/*s <<= 1;	*/
		
		/*s  += *px1-- * c1[k] + *px2++ * c2[k];	k  += UP_SAMP;*/
		/* 9 mal*/
		/*s <<= 1;	*/
		

		exc[j] = round(s);
	}

  return;
}
#endif

#if 1	/* 2005-01-03_1258*/
void Pred_lt_3_G729Borig(			/* used by VAD or DTX*/
  Word16   exc[],       /* in/out: excitation buffer */
  Word16   T0,          /* input : integer pitch lag */
  Word16   frac,        /* input : fraction of lag   */
  Word16   L_subfr      /* input : subframe size     */
)
{
  Word16   i, j, k;
  Word16   *x0, *x1, *x2;
  const Word16   *c1, *c2;
  Word32  s;

	/*printf( "Pred_lt_3_G729Borig\n" );*/

  x0 = &exc[-T0];

  frac = negate(frac);
  if (frac < 0)
  {
    /*frac = add(frac, UP_SAMP);*/
    frac = frac + UP_SAMP;
    x0--;
  }

  for (j=0; j<L_subfr; j++)
  {
    x1 = x0++;
    x2 = x0;
    c1 = &inter_3l[frac];
    c2 = &inter_3l[sub(UP_SAMP,frac)];

    s = 0;
    for(i=0, k=0; i< L_INTER10; i++, k+=UP_SAMP)
    {
      s = L_mac(s, x1[-i], c1[k]);
      s = L_mac(s, x2[i],  c2[k]);
    }

    exc[j] = round(s);
  }

  return;
}
#endif 










