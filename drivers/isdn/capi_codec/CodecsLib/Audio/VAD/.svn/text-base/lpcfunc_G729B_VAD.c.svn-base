/*
   ITU-T G.729 Speech Coder ANSI-C Source Code
   Version 3.3    Last modified: December 26, 1995

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies
   All rights reserved.
*/

/*-------------------------------------------------------------*
 *  Procedure Lsp_Az:                                          *
 *            ~~~~~~                                           *
 *   Compute the LPC coefficients from lsp (order=10)          *
 *-------------------------------------------------------------*/

#include "typedef.h"
#include "VADGlobals.h"
#include "../basop.h"

#include "oper_32b.h"
#include "ld8k_VAD.h"
#include "tab_ld8k.h"

/* local function */

static void Get_lsp_pol(Word16 *lsp, Word32 *f);

void Lsp_Az(	/* needed for VAD and DTX*/
  Word16 lsp[],    /* (i) Q15 : line spectral frequencies            */
  Word16 a[]       /* (o) Q12 : predictor coefficients (order = 10)  */
)
{
  Word16 i, j;
  Word32 f1[6], f2[6];
  Word32 t0;

  Get_lsp_pol(&lsp[0],f1);
  Get_lsp_pol(&lsp[1],f2);

  for (i = 5; i > 0; i--)
  {
    f1[i] = L_add(f1[i], f1[i-1]);        /* f1[i] += f1[i-1]; */
    f2[i] = L_sub(f2[i], f2[i-1]);        /* f2[i] -= f2[i-1]; */
  }

  a[0] = 4096;
  for (i = 1, j = 10; i <= 5; i++, j--)
  {
    t0   = L_add(f1[i], f2[i]);                 /* f1[i] + f2[i]             */
    a[i] = extract_l( L_shr_r(t0, 13) );        /* from Q24 to Q12 and * 0.5 */

    t0   = L_sub(f1[i], f2[i]);                 /* f1[i] - f2[i]             */
    a[j] = extract_l( L_shr_r(t0, 13) );        /* from Q24 to Q12 and * 0.5 */

  }

  return;
}

/*-----------------------------------------------------------*
 * procedure Get_lsp_pol:                                    *
 *           ~~~~~~~~~~~                                     *
 *   Find the polynomial F1(z) or F2(z) from the LSPs        *
 *-----------------------------------------------------------*
 *                                                           *
 * Parameters:                                               *
 *  lsp[]   : line spectral freq. (cosine domain)    in Q15  *
 *  f[]     : the coefficients of F1 or F2           in Q24  *
 *-----------------------------------------------------------*/

static void Get_lsp_pol(Word16 *lsp, Word32 *f)	/* needed for VAD and DTX*/
{
  Word16 i,j, hi, lo;
  Word32 t0;

   /* All computation in Q24 */

   *f = L_mult(4096, 2048);             /* f[0] = 1.0;             in Q24  */
   f++;
   *f = L_msu((Word32)0, *lsp, 512);    /* f[1] =  -2.0 * lsp[0];  in Q24  */

   f++;
   lsp += 2;                            /* Advance lsp pointer             */

   for(i=2; i<=5; i++)
   {
     *f = f[-2];

     for(j=1; j<i; j++, f--)
     {
       L_Extract(f[-1] ,&hi, &lo);
       t0 = Mpy_32_16(hi, lo, *lsp);         /* t0 = f[-1] * lsp    */
       t0 = L_shl(t0, 1);
       *f = L_add(*f, f[-2]);                /* *f += f[-2]         */
       *f = L_sub(*f, t0);                   /* *f -= t0            */
     }
     *f   = L_msu(*f, *lsp, 512);            /* *f -= lsp<<9        */
     f   += i;                               /* Advance f pointer   */
     lsp += 2;                               /* Advance lsp pointer */
   }

   return;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Functions : Lsp_lsf and Lsf_lsp                                         |
 |                                                                           |
 |      Lsp_lsf   Transformation lsp to lsf                                  |
 |      Lsf_lsp   Transformation lsf to lsp                                  |
 |---------------------------------------------------------------------------|
 |  Algorithm:                                                               |
 |                                                                           |
 |   The transformation from lsp[i] to lsf[i] and lsf[i] to lsp[i] are       |
 |   approximated by a look-up table and interpolation.                      |
 |___________________________________________________________________________|
*/

#if NEVER_USE_THIS
void Lsf_lsp(
  Word16 lsf[],    /* (i) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5) */
  Word16 lsp[],    /* (o) Q15 : lsp[m] (range: -1<=val<1)                */
  Word16 m         /* (i)     : LPC order                                */
)
{
  Word16 i, ind, offset;
  Word32 L_tmp;

  for(i=0; i<m; i++)
  {
    ind    = shr(lsf[i], 8);               /* ind    = b8-b15 of lsf[i] */
    offset = lsf[i] & (Word16)0x00ff;      /* offset = b0-b7  of lsf[i] */

    /* lsp[i] = table[ind]+ ((table[ind+1]-table[ind])*offset) / 256 */

    L_tmp   = L_mult(sub(table[ind+1], table[ind]), offset);
    lsp[i] = add(table[ind], extract_l(L_shr(L_tmp, 9)));
  }
  return;
}
#endif	/* NEVER_USE_THIS*/

void Lsp_lsf_G729Bopt(		/* required for VAD and DTX*/
  Word16 lsp[],    /* (i) Q15 : lsp[m] (range: -1<=val<1)                */
  Word16 lsf[]    /* (o) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5) */
)
{

#if 1
	Word16 i, ind;
	Word16 numCnts	= M-(Word16)1;
	ind = 63;  /* begin at end of table -1 */
	for(i= numCnts; i >= 0; i--){
		while( table[ind] < lsp[i] )
			ind--;

		/*L_tmp	= ( (lsp[i] - table[ind]) * slope[ind] ) << 1;*/
		lsf[i]	= round(( (lsp[i] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	}
#else	
	Word16 ind;
	/*static unsigned cnt	= 0; */
	/*cnt++;*/
	ind = 63;  /* begin at end of table -1 */
	/*for(i= M-1; i >= 0; i--){*/
	/*	while( table[ind] < lsp[i] ) ind--;*/
	/*	lsf[i]	= round(( (lsp[i] - table[ind]) * slope[ind] ) << 4) + (ind << 8);*/
	/*}*/

	while( table[ind] < lsp[9] ) ind--;
	lsf[9]	= round(( (lsp[9] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[8] ) ind--;
	lsf[8]	= round(( (lsp[8] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[7] ) ind--;
	lsf[7]	= round(( (lsp[7] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[6] ) ind--;
	lsf[6]	= round(( (lsp[6] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[5] ) ind--;
	lsf[5]	= round(( (lsp[5] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[4] ) ind--;
	lsf[4]	= round(( (lsp[4] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[3] ) ind--;
	lsf[3]	= round(( (lsp[3] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[2] ) ind--;
	lsf[2]	= round(( (lsp[2] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[1] ) ind--;
	lsf[1]	= round(( (lsp[1] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	while( table[ind] < lsp[0] ) ind--;
	lsf[0]	= round(( (lsp[0] - table[ind]) * slope[ind] ) << 4) + (ind << 8);
	/*printf( "%d \n",1cnt );*/

#endif	
	return;
}


void Lsp_lsf(		/* required for VAD and DTX*/
  Word16 lsp[],    /* (i) Q15 : lsp[m] (range: -1<=val<1)                */
  Word16 lsf[],    /* (o) Q15 : lsf[m] normalized (range: 0.0<=val<=0.5) */
  Word16 m         /* (i)     : LPC order                                */
)
{
  Word16 i, ind, tmp;
  Word32 L_tmp;

  ind = 63;    /* begin at end of table -1 */

  for(i= m-(Word16)1; i >= 0; i--)
  {
    /* find value in table that is just greater than lsp[i] */
    while( sub(table[ind], lsp[i]) < 0 )
    {
      ind = sub(ind,1);
    }

    /* acos(lsp[i])= ind*256 + ( ( lsp[i]-table[ind] ) * slope[ind] )/4096 */

    L_tmp  = L_mult( sub(lsp[i], table[ind]) , slope[ind] );
    tmp = round(L_shl(L_tmp, 3));     /*(lsp[i]-table[ind])*slope[ind])>>12*/
    lsf[i] = add(tmp, shl(ind, 8));
  }
  return;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Functions : Lsp_lsf and Lsf_lsp                                         |
 |                                                                           |
 |      Lsp_lsf   Transformation lsp to lsf                                  |
 |      Lsf_lsp   Transformation lsf to lsp                                  |
 |---------------------------------------------------------------------------|
 |  Algorithm:                                                               |
 |                                                                           |
 |   The transformation from lsp[i] to lsf[i] and lsf[i] to lsp[i] are       |
 |   approximated by a look-up table and interpolation.                      |
 |___________________________________________________________________________|
*/
/*#ifdef WIN32*/
void Lsf_lsp2_G729B(			/* from G729A*/
  const Word16 *lsf,    /* (i) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 *lsp     /* (o) Q15 : lsp[m] (range: -1<=val<1)   */
)
{
  int i;

  for(i=0; i<M; i++)
  {
    int freq, ind;     /* normalized frequency in Q15 */
/*    freq = abs_s(freq);*/
	freq = (20861 * *lsf++)>>15;          /* 20861: 1.0/(2.0*PI) in Q17 */
#ifdef WIN32
    assert(!(freq & ~0x7fff));
#endif
    ind = freq >> 8;                  /* ind    = b8-b15 of freq */
#ifdef WIN32
    assert(ind <= 63);
#endif

    /* lsp[i] = table2[ind]+ (slope_cos[ind]*offset >> 12) */
    *lsp++ = table2[ind] + ((slope_cos[ind] * (freq & 0x00ff)) >> 12);
  }
}
/*#endif */


#if REPLACED_BY_G729A
void Lsf_lsp2_AnnA_opt(
  const Word16 *lsf,    /* (i) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 *lsp     /* (o) Q15 : lsp[m] (range: -1<=val<1)   */
)
{
  int i;
	printf( "." );
  for(i=0; i<M; i++)
  {
    int freq, ind;     /* normalized frequency in Q15 */
/*    freq = abs_s(freq);*/
    freq = (20861 * *lsf++)>>15;          /* 20861: 1.0/(2.0*PI) in Q17 */
#ifdef WIN32
    assert(!(freq & ~0x7fff));
#endif
    ind = freq >> 8;                  /* ind    = b8-b15 of freq */
#ifdef WIN32
    assert(ind <= 63);
#endif

    /* lsp[i] = table2[ind]+ (slope_cos[ind]*offset >> 12) */
#pragma warning( disable: 4244 )
	*lsp++ = table2[ind] + ((slope_cos[ind] * (freq & 0x00ff)) >> 12);
#pragma warning( default: 4244 )

  }
}
#endif /*REPLACED_BY_G729A*/

#if NEVER_USE_THIS
void Lsf_lsp2(
  Word16 lsf[],    /* (i) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 lsp[],    /* (o) Q15 : lsp[m] (range: -1<=val<1)   */
  Word16 m         /* (i)     : LPC order                   */
)
{
  Word16 i, ind;
  Word16 offset;   /* in Q8 */
  Word16 freq;     /* normalized frequency in Q15 */
  Word32 L_tmp;

  for(i=0; i<m; i++)
  {
/*    freq = abs_s(freq);*/
    freq = mult(lsf[i], 20861);          /* 20861: 1.0/(2.0*PI) in Q17 */
    ind    = shr(freq, 8);               /* ind    = b8-b15 of freq */
    offset = freq & (Word16)0x00ff;      /* offset = b0-b7  of freq */

    if ( sub(ind, 63)>0 ){
      ind = 63;                 /* 0 <= ind <= 63 */
    }

    /* lsp[i] = table2[ind]+ (slope_cos[ind]*offset >> 12) */

    L_tmp   = L_mult(slope_cos[ind], offset);   /* L_tmp in Q28 */
    lsp[i] = add(table2[ind], extract_l(L_shr(L_tmp, 13)));

  }
  return;
} 
#endif /*NEVER_USE_THIS*/


void Lsp_lsf2_AnnA_opt(		/* This is a copy of the optimized G729A function. As the */
							/*  G729A original is static it can not be applied here.*/
  const Word16 lsp[],    /* (i) Q15 : lsp[m] (range: -1<=val<1)   */
  Word16 lsf[]     /* (o) Q13 : lsf[m] (range: 0.0<=val<PI) */
)
{
  int    i;
  int ind, offset;
  Word16 freq;     /* normalized frequency in Q16 */

  ind = 63;           /* begin at end of table2 -1 */

  for(i= M-1; i >= 0; i--)
  {
    /* find value in table2 that is just greater than lsp[i] */
    /*while(table2[ind] < lsp[i])*/
    while((offset = lsp[i] - table2[ind]) > 0)
    {
      --ind;
#ifdef WIN32
      assert(ind >= 0);
#endif
    }

    /* acos(lsp[i])= ind*512 + (slope_acos[ind]*offset >> 11) */

#ifdef WIN32
#pragma warning( disable: 4244 )
#endif
	freq = (ind << 9) + extract_l(( slope_acos[ind] * offset ) >> 11);
#ifdef WIN32
#pragma warning( default: 4244 )
#endif
	lsf[i] = (freq * 25736)>>15;           /* 25736: 2.0*PI in Q12 */
  }
}

#if NEVER_USE_THIS
void Lsp_lsf2(
  Word16 lsp[],    /* (i) Q15 : lsp[m] (range: -1<=val<1)   */
  Word16 lsf[],    /* (o) Q13 : lsf[m] (range: 0.0<=val<PI) */
  Word16 m         /* (i)     : LPC order                   */
)
{
  Word16 i, ind;
  Word16 offset;   /* in Q15 */
  Word16 freq;     /* normalized frequency in Q16 */
  Word32 L_tmp;

  ind = 63;           /* begin at end of table2 -1 */

  for(i= m-(Word16)1; i >= 0; i--)
  {
    /* find value in table2 that is just greater than lsp[i] */
    while( sub(table2[ind], lsp[i]) < 0 )
    {
      ind = sub(ind,1);
      if ( ind <= 0 )
        break;
    }

    offset = sub(lsp[i], table2[ind]);

    /* acos(lsp[i])= ind*512 + (slope_acos[ind]*offset >> 11) */

    L_tmp  = L_mult( slope_acos[ind], offset );   /* L_tmp in Q28 */
    freq = add(shl(ind, 9), extract_l(L_shr(L_tmp, 12)));
    lsf[i] = mult(freq, 25736);           /* 25736: 2.0*PI in Q12 */

  }
  return;
}
#endif /*NEVER_USE_THIS*/



/*----------------------------------------------------------------------*
 * Function Int_qlpc() and Int_lpc()                                    *
 * ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~                                    *
 * Interpolation of the LPC parameters.                                 *
 *----------------------------------------------------------------------*/

/* Interpolation of the quantized LSP's */
void Int_qlpc_G729Bopt(
 Word16 *lsp_old, /* input : LSP vector of past frame              */
 Word16 *lsp_new, /* input : LSP vector of present frame           */
 Word16 Az[]       /* output: interpolated Az() for the 2 subframes */
)
{
  int i, j;
  Word32 f11[6], f21[6], f12[6], f22[6];
  Word32 *pf11 = f11, *pf21 = f21, *pf12 = f12, *pf22 = f22;

  *pf11++ = 0x1000000;                      /* f11[0] = 1.0;             in Q24  */
  *pf21++ = 0x1000000;                      /* f21[0] = 1.0;             in Q24  */
  *pf12++ = 0x1000000;                      /* f12[0] = 1.0;             in Q24  */
  *pf22++ = 0x1000000;                      /* f22[0] = 1.0;             in Q24  */

  *pf11++ = -(((*lsp_new >> 1) + (*lsp_old++ >> 1))<<10);                /* f11[1] =  -2.0 * lsp[0];  in Q24  */
  *pf12++ = -((*lsp_new++)<<10);                /* f12[1] =  -2.0 * lsp_new[0];  in Q24  */
  *pf21++ = -(((*lsp_new >> 1) + (*lsp_old++ >> 1))<<10);                /* f21[1] =  -2.0 * lsp[0];  in Q24  */
  *pf22++ = -((*lsp_new++)<<10);                /* f22[1] =  -2.0 * lsp_new[0];  in Q24  */
  for(i=2; i<=5; i++)
  {
      int j;
      Word16 lspV11 = (*lsp_new >> 1) + (*lsp_old++ >> 1);
      Word16 lspV12 = *lsp_new++;
      Word16 lspV21 = (*lsp_new >> 1) + (*lsp_old++ >> 1);
      Word16 lspV22 = *lsp_new++;
      *pf11 = pf11[-2];
      *pf21 = pf21[-2];
      *pf12 = pf12[-2];
      *pf22 = pf22[-2];
      j = 1;
      do {
          *pf11 += pf11[-2] - ((Word32)(((__int64)pf11[-1] * lspV11)>>16)<<2);  pf11--;
          *pf21 += pf21[-2] - ((Word32)(((__int64)pf21[-1] * lspV21)>>16)<<2);  pf21--;
          *pf12 += pf12[-2] - ((Word32)(((__int64)pf12[-1] * lspV12)>>16)<<2);  pf12--;
          *pf22 += pf22[-2] - ((Word32)(((__int64)pf22[-1] * lspV22)>>16)<<2);  pf22--;
      }while(++j < i);
      *pf11 -= lspV11<<10;
      *pf21 -= lspV21<<10;
      *pf12 -= lspV12<<10;
      *pf22 -= lspV22<<10;
      pf11 += i;
      pf21 += i;
      pf12 += i;
      pf22 += i;
  }

  Az[0]		= 4096;
  Az[MP1+0] = 4096;
#if 1	/* keine Optimierungsmöglichkeiten gefunden*/
  for (i = 1, j = 10; i <= 5; i++, j--)
	{
		Word32 f1_ = f11[i] + f11[i - 1];
		Word32 f2_ = f21[i] - f21[i - 1];
		Az[i] = extract_l( L_shr_r(f1_ + f2_, 13) );        /* from Q24 to Q12 and * 0.5 */
		Az[j] = extract_l( L_shr_r(f1_ - f2_, 13) );        /* from Q24 to Q12 and * 0.5 */
		f1_ = f12[i] + f12[i - 1];
		f2_ = f22[i] - f22[i - 1];
		Az[MP1+i] = extract_l( L_shr_r(f1_ + f2_, 13) );        /* from Q24 to Q12 and * 0.5 */
		Az[MP1+j] = extract_l( L_shr_r(f1_ - f2_, 13) );        /* from Q24 to Q12 and * 0.5 */
	}
#else
		Word32 f1_;
		Word32 f2_;
  for (i = 1, j = 10; i <= 5; i++, j--)
	{
		f1_			= f11[i] + f11[i - 1];
		f2_			= f21[i] - f21[i - 1];
		Az[i]		= extract_l( L_shr_r(f1_ + f2_, 13) );        
		Az[j]		= extract_l( L_shr_r(f1_ - f2_, 13) );        
		f1_ 		= f12[i] + f12[i - 1];
		f2_ 		= f22[i] - f22[i - 1];
		Az[MP1+i]	= extract_l( L_shr_r(f1_ + f2_, 13) );        
		Az[MP1+j]	= extract_l( L_shr_r(f1_ - f2_, 13) );        
	}
#endif
}

#if 0
void Int_qlpc(		/* needed for VAD and DTX*/
 Word16 lsp_old[], /* input : LSP vector of past frame              */
 Word16 lsp_new[], /* input : LSP vector of present frame           */
 Word16 Az[]       /* output: interpolated Az() for the 2 subframes */
)
{
  Word16 i;
  Word16 lsp[M];

  /*  lsp[i] = lsp_new[i] * 0.5 + lsp_old[i] * 0.5 */

  for (i = 0; i < M; i++) {
    lsp[i] = add(shr(lsp_new[i], 1), shr(lsp_old[i], 1));

  }

  Lsp_Az(lsp, Az);              /* Subframe 1 */

  Lsp_Az(lsp_new, &Az[MP1]);    /* Subframe 2 */

  return;
}
#endif /* REPLACED_BY_G729A*/
