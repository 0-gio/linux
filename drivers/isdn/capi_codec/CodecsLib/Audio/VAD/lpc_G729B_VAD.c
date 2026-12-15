
/*
   ITU-T G.729 Speech Coder with Annex B    ANSI-C Source Code
   Version 1.3    Last modified: August 1997

   Copyright (c) 1996,
   AT&T, France Telecom, NTT, Universite de Sherbrooke, Lucent Technologies,
   Rockwell International
   All rights reserved.
*/

/*-----------------------------------------------------*
 * Function Autocorr()                                 *
 *                                                     *
 *   Compute autocorrelations of signal with windowing *
 *                                                     *
 *-----------------------------------------------------*/

#include "typedef.h"
#include "VADGlobals.h"
#include "../basop.h"

#include "oper_32b.h"

#include "ld8k_VAD.h"
#include "tab_ld8k.h"
#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#endif

static Word16 Chebps_Bopt_Shifted(Word16 x, const Word32 f[], int offset);
#if NEVER_USE_THIS
static Word16 Chebps_Bopt(Word16 x, const Word16 f[], int offset);
#endif

inline Word32 Div_32_G729_Bopt(Word32 L_num, Word16 denom_hi, Word16 denom_lo);

inline Word32 Div_32_G729_Bopt(Word32 L_num, Word16 denom_hi, Word16 denom_lo)
{
  Word16 approx, hi, lo, n_hi, n_lo;
  Word32 L_32;


  /* First approximation: 1 / L_denom = 1/denom_hi */

  approx = div_s( (Word16)0x3fff, denom_hi);    /* result in Q14 */
                                                /* Note: 3fff = 0.5 in Q15 */

  /* 1/L_denom = approx * (2.0 - L_denom * approx) */

#if 0
	L_32 = Mpy_32_16(denom_hi, denom_lo, approx); /* result in Q30 */
#else
	/*extern inline Word32 Mpy_32_16(Word16 hi, Word16 lo, Word16 n)*/
	{
	/*//L_32 = L_mult(denom_hi, approx);*/
	/*L_32 = (denom_hi * approx) << 1;*/
	/*//L_32 = L_add(L_32, mult(denom_lo, approx)<<1);*/
	/*L_32 += mult(denom_lo, approx)<<1;*/

	L_32	= ( denom_hi * approx + mult(denom_lo, approx) ) << 1;
	}
#endif

  /*L_32 = L_sub( (Word32)0x7fffffffL, L_32);      , result in Q30 */
  L_32 = (Word32)0x7fffffffL - L_32;      /* result in Q30 */
  
  L_Extract(L_32, &hi, &lo);
#if 0
  L_32 = Mpy_32_16(hi, lo, approx);             /* = 1/L_denom in Q29 */
#else
	L_32	= ( hi * approx + mult(lo, approx) ) << 1;
#endif
  /* L_num * (1/L_denom) */

  L_Extract(L_32, &hi, &lo);
  L_Extract(L_num, &n_hi, &n_lo);

  /* result in Q29   */ /* From Q29 to Q31 */
#if 0
  return Mpy_32(n_hi, n_lo, hi, lo) << 2;
#else
  /*L_32 = L_mult(n_hi, hi);*/
  L_32 = (n_hi * hi)<<1;

  /*L_32 = L_add(L_32, mult(n_hi, lo)<<1);*/
  /*L_32 += mult(n_hi, lo)<<1;*/
  /*//L_32 = L_add(L_32, mult(n_lo, hi)<<1);*/
  /*L_32 += mult(n_lo, hi)<<1;*/
  /*//return L_32 << 2;*/
 
  L_32 += ( mult(n_hi, lo) + mult(n_lo, hi) ) << 1;
  return L_32 << 2;
#endif
}

/*___________________________________________________________________________
 |                                                                           |
 |      LEVINSON-DURBIN algorithm in double precision                        |
 |      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~                        |
 |---------------------------------------------------------------------------|
 |                                                                           |
 | Algorithm                                                                 |
 |                                                                           |
 |       R[i]    autocorrelations.                                           |
 |       A[i]    filter coefficients.                                        |
 |       K       reflection coefficients.                                    |
 |       Alpha   prediction gain.                                            |
 |                                                                           |
 |       Initialization:                                                     |
 |               A[0] = 1                                                    |
 |               K    = -R[1]/R[0]                                           |
 |               A[1] = K                                                    |
 |               Alpha = R[0] * (1-K**2]                                     |
 |                                                                           |
 |       Do for  i = 2 to M                                                  |
 |                                                                           |
 |            S =  SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i]                      |
 |                                                                           |
 |            K = -S / Alpha                                                 |
 |                                                                           |
 |            An[j] = A[j] + K*A[i-j]   for j=1 to i-1                       |
 |                                      where   An[i] = new A[i]             |
 |            An[i]=K                                                        |
 |                                                                           |
 |            Alpha=Alpha * (1-K**2)                                         |
 |                                                                           |
 |       END                                                                 |
 |                                                                           |
 | Remarks on the dynamics of the calculations.                              |
 |                                                                           |
 |       The numbers used are in double precision in the following format :  |
 |       A = AH <<16 + AL<<1.  AH and AL are 16 bit signed integers.         |
 |       Since the LSB's also contain a sign bit, this format does not       |
 |       correspond to standard 32 bit integers.  We use this format since   |
 |       it allows fast execution of multiplications and divisions.          |
 |                                                                           |
 |       "DPF" will refer to this special format in the following text.      |
 |       See oper_32b.c                                                      |
 |                                                                           |
 |       The R[i] were normalized in routine AUTO (hence, R[i] < 1.0).       |
 |       The K[i] and Alpha are theoretically < 1.0.                         |
 |       The A[i], for a sampling frequency of 8 kHz, are in practice        |
 |       always inferior to 16.0.                                            |
 |                                                                           |
 |       These characteristics allow straigthforward fixed-point             |
 |       implementation.  We choose to represent the parameters as           |
 |       follows :                                                           |
 |                                                                           |
 |               R[i]    Q31   +- .99..                                      |
 |               K[i]    Q31   +- .99..                                      |
 |               Alpha   Normalized -> mantissa in Q31 plus exponent         |
 |               A[i]    Q27   +- 15.999..                                   |
 |                                                                           |
 |       The additions are performed in 32 bit.  For the summation used      |
 |       to calculate the K[i], we multiply numbers in Q31 by numbers        |
 |       in Q27, with the result of the multiplications in Q27,              |
 |       resulting in a dynamic of +- 16.  This is sufficient to avoid       |
 |       overflow, since the final result of the summation is                |
 |       necessarily < 1.0 as both the K[i] and Alpha are                    |
 |       theoretically < 1.0.                                                |
 |___________________________________________________________________________|
*/


/* Last A(z) for case of unstable filter */

static Word16 old_A[M+1]={4096,0,0,0,0,0,0,0,0,0,0};
static Word16 old_rc[2]={0,0};

/*--------------------------------------------------------------*
 * function  Chebps_11, Chebps_10:                              *
 *           ~~~~~~~~~~~~~~~~~~~~                               *
 *    Evaluates the Chebichev polynomial series                 *
 *--------------------------------------------------------------*
 *                                                              *
 *  The polynomial order is                                     *
 *     n = M/2   (M is the prediction order)                    *
 *  The polynomial is given by                                  *
 *    C(x) = T_n(x) + f(1)T_n-1(x) + ... +f(n-1)T_1(x) + f(n)/2 *
 * Arguments:                                                   *
 *  x:     input value of evaluation; x = cos(frequency) in Q15 *
 *  f[]:   coefficients of the pol.                             *
 *                         in Q11(Chebps_11), in Q10(Chebps_10) *
 *  n:     order of the pol.                                    *
 *                                                              *
 * The value of C(x) is returned. (Saturated to +-1.99 in Q14)  *
 *                                                              *
 *--------------------------------------------------------------*/
#if 1
inline Word16 Chebps_Bopt_Shifted(Word16 x, const Word32 fShifted[], int offset)
{
	Word32 b0, b1, b2;
	Word32 b0_0, b0_1;

	/* Note: All computation are done in Q23. */
	b2 = 128<<(16+offset);
	b1 = (x<<(9+offset)) + fShifted[1];

	b0_0	= ((Word32) (((__int64) b1   * x)>>15) << 1) - b2   + fShifted[2];
	b0_1	= ((Word32) (((__int64) b0_0 * x)>>15) << 1) - b1   + fShifted[3];
	b0		= ((Word32) (((__int64) b0_1 * x)>>15) << 1) - b0_0 + fShifted[4];

	b0		=  (Word32) (((__int64) b0   * x)>>15) - b0_1 + fShifted[5];


	/*b2 = 128<<(16+offset);*/
	/*b1 = (x<<(9+offset)) + fShifted[1];*/

	/*b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + fShifted[2];*/
	/*b2 = b1;*/
	/*b1 = b0;*/
	/*b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + fShifted[3];*/
	/*b2 = b1;*/
	/*b1 = b0;*/
	/*b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + fShifted[4];*/

	/*b0 =  (Word32) (((__int64) b0 * x)>>15) - b1 + fShifted[5];*/


	return extract_h(L_shl(b0, 7-offset));
}
#endif

#if NEVER_USE_THIS
static Word16 Chebps_Bopt(Word16 x, const Word16 f[], int offset)
{
	Word32 b0, b1, b2;

	/* Note: All computation are done in Q23. */
	b2 = 128<<(16+offset);
	b1 = b0 = (x<<(9+offset)) + (f[1]<<13);

	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[2]<<13);
	b2 = b1;
	b1 = b0;
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[3]<<13);
	b2 = b1;
	b1 = b0;
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[4]<<13);

	b0 = (Word32) (((__int64) b0 * x)>>15) - b1 + (f[5]<<12);


	return extract_h(L_shl(b0, 7-offset));
	/*return extract_h( b0 << ( 7 - offset ) );*/
}
#endif


#if 0	/* 2004-01-06_1130*/
static Word16 Chebps_Bopt(Word16 x, const Word16 f[], int offset)
{
  int i;
  Word32 b0, b1, b2;

 /* Note: All computation are done in Q23. */
  b2 = 128<<(16+offset);
  b1 = b0 = (x<<(9+offset)) + (f[1]<<13);

 /* for (i = 2; i<NC; i++)*/
 /* {*/
	/*b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[i]<<13);*/
	/*b2 = b1;*/
	/*b1 = b0;*/
 /* }*/

   /*for (i = 2; i<NC; i++)*/
  /*{*/
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[2]<<13);
	b2 = b1;
	b1 = b0;
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[3]<<13);
	b2 = b1;
	b1 = b0;
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[4]<<13);
	b2 = b1;
	b1 = b0;

  
  /*b0 = (Word32) (((__int64) b1 * x)>>15) - b2 + (f[i]<<12);*/
  b0 = (Word32) (((__int64) b1 * x)>>15) - b2 + (f[5]<<12);

  return extract_h(L_shl(b0, 7-offset));
}
#endif




/*___________________________________________________________________________
 |                                                                           |
 |      LEVINSON-DURBIN algorithm in double precision                        |
 |      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~                        |
 |---------------------------------------------------------------------------|
 |                                                                           |
 | Algorithm                                                                 |
 |                                                                           |
 |       R[i]    autocorrelations.                                           |
 |       A[i]    filter coefficients.                                        |
 |       K       reflection coefficients.                                    |
 |       Alpha   prediction gain.                                            |
 |                                                                           |
 |       Initialization:                                                     |
 |               A[0] = 1                                                    |
 |               K    = -R[1]/R[0]                                           |
 |               A[1] = K                                                    |
 |               Alpha = R[0] * (1-K**2]                                     |
 |                                                                           |
 |       Do for  i = 2 to M                                                  |
 |                                                                           |
 |            S =  SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i]                      |
 |                                                                           |
 |            K = -S / Alpha                                                 |
 |                                                                           |
 |            An[j] = A[j] + K*A[i-j]   for j=1 to i-1                       |
 |                                      where   An[i] = new A[i]             |
 |            An[i]=K                                                        |
 |                                                                           |
 |            Alpha=Alpha * (1-K**2)                                         |
 |                                                                           |
 |       END                                                                 |
 |                                                                           |
 | Remarks on the dynamics of the calculations.                              |
 |                                                                           |
 |       The numbers used are in double precision in the following format :  |
 |       A = AH <<16 + AL<<1.  AH and AL are 16 bit signed integers.         |
 |       Since the LSB's also contain a sign bit, this format does not       |
 |       correspond to standard 32 bit integers.  We use this format since   |
 |       it allows fast execution of multiplications and divisions.          |
 |                                                                           |
 |       "DPF" will refer to this special format in the following text.      |
 |       See oper_32b.c                                                      |
 |                                                                           |
 |       The R[i] were normalized in routine AUTO (hence, R[i] < 1.0).       |
 |       The K[i] and Alpha are theoretically < 1.0.                         |
 |       The A[i], for a sampling frequency of 8 kHz, are in practice        |
 |       always inferior to 16.0.                                            |
 |                                                                           |
 |       These characteristics allow straigthforward fixed-point             |
 |       implementation.  We choose to represent the parameters as           |
 |       follows :                                                           |
 |                                                                           |
 |               R[i]    Q31   +- .99..                                      |
 |               K[i]    Q31   +- .99..                                      |
 |               Alpha   Normalized -> mantissa in Q31 plus exponent         |
 |               A[i]    Q27   +- 15.999..                                   |
 |                                                                           |
 |       The additions are performed in 32 bit.  For the summation used      |
 |       to calculate the K[i], we multiply numbers in Q31 by numbers        |
 |       in Q27, with the result of the multiplications in Q27,              |
 |       resulting in a dynamic of +- 16.  This is sufficient to avoid       |
 |       overflow, since the final result of the summation is                |
 |       necessarily < 1.0 as both the K[i] and Alpha are                    |
 |       theoretically < 1.0.                                                |
 |___________________________________________________________________________|
*/

#if 0 /* 2005-01-11 */
void Levinson_G729Borig(
  Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
  Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
  Word16 A[],       /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
  Word16 *Err       /* (o)     : Residual energy                          */
)
{
 Word16 i, j;
 Word16 hi, lo;
 Word16 Kh, Kl;                /* reflection coefficient; hi and lo           */
 Word16 alp_h, alp_l, alp_exp; /* Prediction gain; hi lo and exponent         */
 Word16 Ah[M+1], Al[M+1];      /* LPC coef. in double prec.                   */
 Word16 Anh[M+1], Anl[M+1];    /* LPC coef.for next iteration in double prec. */
 Word32 t0, t1, t2;            /* temporary variable                          */


/* K = A[1] = -R[1] / R[0] */

  t1  = L_Comp(Rh[1], Rl[1]);           /* R[1] in Q31      */
  t2  = L_abs(t1);                      /* abs R[1]         */
  /*t0  = Div_32(t2, Rh[0], Rl[0]);       , R[1]/R[0] in Q31 */
  t0  = Div_32_G729_Bopt(t2, Rh[0], Rl[0]);       /* R[1]/R[0] in Q31 */
  if(t1 > 0) t0= L_negate(t0);          /* -R[1]/R[0]       */
  L_Extract(t0, &Kh, &Kl);              /* K in DPF         */
  rc[0] = Kh;
  t0 = L_shr(t0,4);                     /* A[1] in Q27      */
  L_Extract(t0, &Ah[1], &Al[1]);        /* A[1] in DPF      */

/*  Alpha = R[0] * (1-K**2) */

  t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
  t0 = L_abs(t0);                       /* Some case <0 !! */
  t0 = L_sub( (Word32)0x7fffffffL, t0 ); /* 1 - K*K  in Q31 */
  L_Extract(t0, &hi, &lo);              /* DPF format      */
  t0 = Mpy_32(Rh[0] ,Rl[0], hi, lo);    /* Alpha in Q31    */

/* Normalize Alpha */

  alp_exp = (Word16)norm_l(t0);
  t0 = L_shl(t0, alp_exp);
  L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */

/*--------------------------------------*
 * ITERATIONS  I=2 to M                 *
 *--------------------------------------*/

  for(i= 2; i<=M; i++)
  {

    /* t0 = SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i] */

    t0 = 0;
    for(j=1; j<i; j++)
      t0 = L_add(t0, Mpy_32(Rh[j], Rl[j], Ah[i-j], Al[i-j]));

    t0 = L_shl(t0,4);                  /* result in Q27 -> convert to Q31 */
                                       /* No overflow possible            */
    t1 = L_Comp(Rh[i],Rl[i]);
    t0 = L_add(t0, t1);                /* add R[i] in Q31                 */

    /* K = -t0 / Alpha */

    t1 = L_abs(t0);
    /*t2 = Div_32(t1, alp_h, alp_l);     , abs(t0)/Alpha                   */
    t2 = Div_32_G729_Bopt(t1, alp_h, alp_l);     /* abs(t0)/Alpha                   */
    if(t0 > 0) t2= L_negate(t2);       /* K =-t0/Alpha                    */
    t2 = L_shl(t2, alp_exp);           /* denormalize; compare to Alpha   */
    L_Extract(t2, &Kh, &Kl);           /* K in DPF                        */
    rc[i-1] = Kh;

    /* Test for unstable filter. If unstable keep old A(z) */

    if (sub(abs_s(Kh), 32750) > 0)
    {
      for(j=0; j<=M; j++)
      {
        A[j] = old_A[j];
      }
      rc[0] = old_rc[0];        /* only two rc coefficients are needed */
      rc[1] = old_rc[1];
      return;
    }

    /*------------------------------------------*
     *  Compute new LPC coeff. -> An[i]         *
     *  An[j]= A[j] + K*A[i-j]     , j=1 to i-1 *
     *  An[i]= K                                *
     *------------------------------------------*/


    for(j=1; j<i; j++)
    {
      t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
      t0 = L_add(t0, L_Comp(Ah[j], Al[j]));
      L_Extract(t0, &Anh[j], &Anl[j]);
    }
    t2 = L_shr(t2, 4);                  /* t2 = K in Q31 ->convert to Q27  */
    L_Extract(t2, &Anh[i], &Anl[i]);    /* An[i] in Q27                    */

    /*  Alpha = Alpha * (1-K**2) */

    t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
    t0 = L_abs(t0);                       /* Some case <0 !! */
    t0 = L_sub( (Word32)0x7fffffffL, t0 ); /* 1 - K*K  in Q31 */
    L_Extract(t0, &hi, &lo);              /* DPF format      */
    t0 = Mpy_32(alp_h , alp_l, hi, lo);   /* Alpha in Q31    */

    /* Normalize Alpha */

    j = (Word16)norm_l(t0);
    t0 = L_shl(t0, j);
    L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */
    alp_exp = add(alp_exp, j);             /* Add normalization to alp_exp */

    /* A[j] = An[j] */

    for(j=1; j<=i; j++)
    {
      Ah[j] =Anh[j];
      Al[j] =Anl[j];
    }
  }

  *Err = shr(alp_h, alp_exp);

  /* Truncate A[i] in Q27 to Q12 with rounding */

  A[0] = 4096;
  for(i=1; i<=M; i++)
  {
    t0   = L_Comp(Ah[i], Al[i]);
    old_A[i] = A[i] = round(L_shl(t0, 1));
  }
  old_rc[0] = rc[0];
  old_rc[1] = rc[1];

  return;
}
#endif
#if 1
void Levinson_G729Bopt(
  Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
  Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
  Word16 A[],       /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
  Word16 *Err       /* (o)     : Residual energy                          */
)
{
 Word16 i, j;
 Word16 hi, lo;
 Word16 Kh, Kl;                /* reflection coefficient; hi and lo           */
 Word16 alp_h, alp_l, alp_exp; /* Prediction gain; hi lo and exponent         */
 Word16 Ah[M+1], Al[M+1];      /* LPC coef. in double prec.                   */
 Word16 Anh[M+1], Anl[M+1];    /* LPC coef.for next iteration in double prec. */
 Word32 t0, t1, t2;            /* temporary variable                          */

	/*Word32 L_32;*/
	/*Word16 hi1,  lo1,  hi2,  lo2;*/
	Word16 *phi1,  *plo1,  *phi2,  *plo2;
	Word16 * const adrRh1 	= &Rh[1];
	Word16 * const adrRl1 	= &Rl[1];
	/*Word16 *pAhDiff, *pAlDiff, *pAh, *pAl, *pAnh, *pAnl;*/
	/*const Word16 *adrAl1 	= &Al[1];*/
	/*const Word16 *adrAh1 	= &Ah[1];*/
	/*const Word16 *adrAnl1 	= &Anl[1];*/
	/*const Word16 *adrAnh1 	= &Anh[1];*/

/* K = A[1] = -R[1] / R[0] */

  t1  = L_Comp(Rh[1], Rl[1]);           /* R[1] in Q31      */
  t2  = L_abs(t1);                      /* abs R[1]         */
  /*t0  = Div_32(t2, Rh[0], Rl[0]);       , R[1]/R[0] in Q31 */
  t0  = Div_32_G729_Bopt(t2, Rh[0], Rl[0]);       /* R[1]/R[0] in Q31 */
  /*if(t1 > 0) t0= L_negate(t0);          , -R[1]/R[0]       */
  if(t1 > 0) t0= -t0;		          /* -R[1]/R[0]       */
  L_Extract(t0, &Kh, &Kl);              /* K in DPF         */
  rc[0] = Kh;
  /*t0 = L_shr(t0,4);                     , A[1] in Q27      */
  /*L_Extract(t0 , &Ah[1], &Al[1]);        , A[1] in DPF      */
  L_Extract(t0 >> 4, &Ah[1], &Al[1]);        /* A[1] in DPF      */

/*  Alpha = R[0] * (1-K**2) */

  t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
  t0 = L_abs(t0);                       /* Some case <0 !! */
  /*t0 = L_sub( (Word32)0x7fffffffL, t0 ); , 1 - K*K  in Q31 */
  t0 = (Word32)0x7fffffffL - t0; /* 1 - K*K  in Q31 */
  L_Extract(t0, &hi, &lo);              /* DPF format      */
  t0 = Mpy_32(Rh[0] ,Rl[0], hi, lo);    /* Alpha in Q31    */

/* Normalize Alpha */

  alp_exp = (Word16)norm_l(t0);
  /*t0 = L_shl(t0, alp_exp);*/
  t0 = t0 << alp_exp;
  L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */

/*--------------------------------------*
 * ITERATIONS  I=2 to M                 *
 *--------------------------------------*/




  phi2	= &Ah[1];	/*[i=2 - j=1]*/
  plo2	= &Al[1];	/*[i=2 - j=1]*/
  for(i= 2; i<=M; i++)
  {
	phi1	= adrRh1;
	plo1	= adrRl1;

    /* t0 = SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i] */

    t0 = 0;
	for(j=1; j<i-1; j += 2){
		t0	   += ( ( *phi1 * *phi2 ) + ( ( *phi1 * *plo2-- ) >> 15 ) ) << 1; phi1++;
		t0		= L_add(t0, ( (*plo1++ * *phi2-- ) >>15 ) <<1);
		
		t0	   += ( ( *phi1 * *phi2 ) + ( ( *phi1 * *plo2-- ) >> 15 ) ) << 1;phi1++;
		t0		= L_add(t0, ( (*plo1++ * *phi2-- ) >>15 ) <<1);
		
	}
	if( j < i ){
		t0	   += ( ( *phi1 * *phi2 ) + ( ( *phi1 * *plo2-- ) >> 15 ) ) << 1; phi1++;
		t0		= L_add(t0, ( (*plo1++ * *phi2-- ) >>15 ) <<1);
	}



#if 0
	for(j=1; j<i; j++){
      /*t0 = L_add(t0, Mpy_32(Rh[j], Rl[j], Ah[i-j], Al[i-j]));*/
	  /*t0 += Mpy_32(Rh[j], Rl[j], Ah[i-j], Al[i-j]);*/
		/*Mpy_32(Word16 hi1, Word16 lo1, Word16 hi2, Word16 lo2)*/
		/*L_32 = (hi1*hi2)<<1 + ( (hi1*lo2)>>15 + (lo1*hi2)>>15 )<<1*/
	  /*t0 += ( Rh[j]*Ah[i-j] ) << 1 + ( ( Rh[j]*Al[i-j] )>>15 + ( Rl[j]*Ah[i-j] )>>15 ) << 1;	*/

		/*L_32 = L_mult(Rh[j], Ah[i-j]);*/
		/*L_32 = L_add(L_32, mult(Rh[j], Al[i-j])<<1);*/
		/*L_32 = L_add(L_32, ( ( Rh[j] * Al[i-j] ) >> 15 ) << 1);*/

		/*L_32	= ( Rh[j] * Ah[i-j] ) << 1;*/
		/*L_32   += ( ( Rh[j] * Al[i-j] ) >> 15 ) << 1;*/
		/*L_32	= L_add(L_32, ( (Rl[j] * Ah[i-j] ) >>15 ) <<1);*/
		/*t0     += L_32;*/

		/*hi1	= Rh[j],  lo1 = Rl[j],  hi2	= Ah[i-j],  lo2	= Al[i-j];*/
		/*L_32	= ( hi1 * hi2 ) << 1;*/
		/*L_32   += ( ( hi1 * lo2 ) >> 15 ) << 1;*/
		/*L_32	= L_add(L_32, ( (lo1 * hi2 ) >>15 ) <<1);*/
		/*t0     += L_32;*/

		/*hi1	= Rh[j],  lo1 = Rl[j],  hi2	= Ah[i-j],  lo2	= Al[i-j];*/
		/*t0	   += ( ( hi1 * hi2 ) + ( ( hi1 * lo2 ) >> 15 ) ) << 1;*/
		/*t0		= L_add(t0, ( (lo1 * hi2 ) >>15 ) <<1);*/

		/*hi1	= Rh[j],  lo1 = Rl[j],  hi2	= Ah[i-j],  lo2	= Al[i-j];*/
		/*t0	   += ( ( hi1 * hi2 ) + ( ( hi1 * lo2 ) >> 15 ) ) << 1;*/
		t0	   += ( ( *phi1 * *phi2 ) + ( ( *phi1++ * *plo2-- ) >> 15 ) ) << 1;
		t0		= L_add(t0, ( (*plo1++ * *phi2-- ) >>15 ) <<1);

	}
#endif
	phi2 += i;
	plo2 += i;
	


    /*t0 = L_shl(t0,4);                  , result in Q27 -> convert to Q31 */
    t0 = t0<<4;		                  /* result in Q27 -> convert to Q31 */
                                       /* No overflow possible            */
    /*t1 = L_Comp(Rh[i],Rl[i]);*/
    /*t0 = L_add(t0, t1);                , add R[i] in Q31                 */
    t0 += L_Comp(Rh[i],Rl[i]);                /* add R[i] in Q31                 */

    /* K = -t0 / Alpha */

    t1 = L_abs(t0);
    /*t2 = Div_32(t1, alp_h, alp_l);     , abs(t0)/Alpha                   */
    t2 = Div_32_G729_Bopt(t1, alp_h, alp_l);     /* abs(t0)/Alpha                   */
    /*if(t0 > 0) t2= L_negate(t2);       , K =-t0/Alpha                    */
    if(t0 > 0) t2= -t2;			       /* K =-t0/Alpha                    */
    t2 = L_shl(t2, alp_exp);           /* denormalize; compare to Alpha   */
    /*,t2 = t2 = t2 << alp_exp;     //If this line is used there will be a */
	/*Segmentation Fault on FritzBox caused in New_ML_search_2.*/
    L_Extract(t2, &Kh, &Kl);           /* K in DPF                        */
    rc[i-1] = Kh;

    /* Test for unstable filter. If unstable keep old A(z) */

    /*if (sub(abs_s(Kh), 32750) > 0)*/
	 if (unlikely(abs_s(Kh) > 32750))
    {
      /*for(j=0; j<=M; j++)*/
      /*        A[j] = old_A[j];*/
	  /*memcpy(A, old_A, M +1 );	*/
	  memcpy(A, old_A, (M +1) * sizeof( A[0] ) );	
	  rc[0] = old_rc[0];        /* only two rc coefficients are needed */
      rc[1] = old_rc[1];
      return;
    }

    /*------------------------------------------*
     *  Compute new LPC coeff. -> An[i]         *
     *  An[j]= A[j] + K*A[i-j]     , j=1 to i-1 *
     *  An[i]= K                                *
     *------------------------------------------*/


#if 0 /* loop unrolling did not increase the performance*/
	for( j = 1; j < i - 1; j++ ) {
		t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
		t0 += L_Comp(Ah[j], Al[j]);
		L_Extract(t0, &Anh[j], &Anl[j]);
		j++;
 		t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
		t0 += L_Comp(Ah[j], Al[j]);
		L_Extract(t0, &Anh[j], &Anl[j]);
	}
	if( j < i ){
		t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
		t0 += L_Comp(Ah[j], Al[j]);
		L_Extract(t0, &Anh[j], &Anl[j]);
	}
#endif

#if 1
	j = 1;
	/*pAh		= adrAh1;*/
	/*pAl		= adrAl1;*/
	/*pAhDiff	= &Ah[i-j];*/
	/*pAlDiff	= &Al[i-j];*/
	/*pAnh	= adrAnh1;*/
	/*pAnl	= adrAnl1;*/

	do {
      t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
      /*t0 = L_add(t0, L_Comp(Ah[j], Al[j]));*/
      t0 += L_Comp(Ah[j], Al[j]);
	  L_Extract(t0, &Anh[j], &Anl[j]);

	  /* These optimizations did not yield an increase of performance */
   /*   //t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);*/
   /*   //t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);*/
   /*   t0 = Mpy_32(Kh, Kl, *pAhDiff--, *pAlDiff--);*/
   /*   //t0 = L_add(t0, L_Comp(Ah[j], Al[j]));*/
   /*   t0 += L_Comp( *pAh++, *pAl++);*/
	  /*//L_Extract(t0, &Anh[j], &Anl[j]);*/
	  /*L_Extract(t0, pAnh++, pAnl++);*/
	  
    /*}*/
    }while(++j < i);
#endif

#if 0	/* 2005-01-11 doch nicht schneller*/
	j = 1;

	do {
		/*t0 = Mpy_32(Kh, üKl, Ah[i-j], Al[i-j]);*/
		t0 = (Kh * Ah[i-j]) << 1;
		t0 = L_add(t0, mult(Kh, Al[i-j])<<1);
		t0 += mult(Kl, Ah[i-j])<<1;

		t0 += L_Comp(Ah[j], Al[j]);
		L_Extract(t0, &Anh[j], &Anl[j]);

	}while(++j < i);
#endif


    /*t2 = L_shr(t2, 4);                  , t2 = K in Q31 ->convert to Q27  */
    t2 >>= 4;                  /* t2 = K in Q31 ->convert to Q27  */
    L_Extract(t2, &Anh[i], &Anl[i]);    /* An[i] in Q27                    */

    /*  Alpha = Alpha * (1-K**2) */

    t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
    t0 = L_abs(t0);                       /* Some case <0 !! */
    /*t0 = L_sub( (Word32)0x7fffffffL, t0 ); , 1 - K*K  in Q31 */
    t0 = (Word32)0x7fffffffL - t0;		  /* 1 - K*K  in Q31 */
	L_Extract(t0, &hi, &lo);              /* DPF format      */
    t0 = Mpy_32(alp_h , alp_l, hi, lo);   /* Alpha in Q31    */

    /* Normalize Alpha */

    j = (Word16)norm_l(t0);
    /*t0 = L_shl(t0, j);*/
    t0 = L_shl(t0, j);
    L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */
    /*alp_exp = add(alp_exp, j);             , Add normalization to alp_exp */
    alp_exp = alp_exp + j;             /* Add normalization to alp_exp */

    /* A[j] = An[j] */

    /*for(j=1; j<=i; j++){*/
    /*  Ah[j] =Anh[j];*/
    /*  Al[j] =Anl[j];*/
    /*}*/
    memcpy(Ah + 1, Anh + 1, i * sizeof Ah[0]);
    memcpy(Al + 1, Anl + 1, i * sizeof Al[0]);

  }

  /**Err = shr(alp_h, alp_exp);*/
  *Err = alp_h >> alp_exp;

  /* Truncate A[i] in Q27 to Q12 with rounding */

  A[0] = 4096;
  for(i=1; i<=M; i++){
    /*t0   = L_Comp(Ah[i], Al[i]);*/
    /*old_A[i] = A[i] = round(L_shl(t0, 1));*/
    old_A[i] = A[i] = round( L_Comp(Ah[i], Al[i]) << 1 );
  }
  old_rc[0] = rc[0];
  old_rc[1] = rc[1];

  return;
}
#endif

#if 0 /* 2005-01-05_1929*/
void Levinson_G729Bopt(
  Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
  Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
  Word16 A[],       /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
  Word16 *Err       /* (o)     : Residual energy                          */
)
{
 Word16 i, j;
 Word16 hi, lo;
 Word16 Kh, Kl;                /* reflection coefficient; hi and lo           */
 Word16 alp_h, alp_l, alp_exp; /* Prediction gain; hi lo and exponent         */
 Word16 Ah[M+1], Al[M+1];      /* LPC coef. in double prec.                   */
 Word16 Anh[M+1], Anl[M+1];    /* LPC coef.for next iteration in double prec. */
 Word32 t0, t1, t2;            /* temporary variable                          */


/* K = A[1] = -R[1] / R[0] */

  t1  = L_Comp(Rh[1], Rl[1]);           /* R[1] in Q31      */
  t2  = L_abs(t1);                      /* abs R[1]         */
  /*t0  = Div_32(t2, Rh[0], Rl[0]);       , R[1]/R[0] in Q31 */
  t0  = Div_32_G729_Bopt(t2, Rh[0], Rl[0]);       /* R[1]/R[0] in Q31 */
  /*if(t1 > 0) t0= L_negate(t0);          , -R[1]/R[0]       */
  if(t1 > 0) t0= -t0;		          /* -R[1]/R[0]       */
  L_Extract(t0, &Kh, &Kl);              /* K in DPF         */
  rc[0] = Kh;
  /*t0 = L_shr(t0,4);                     , A[1] in Q27      */
  /*L_Extract(t0 , &Ah[1], &Al[1]);        , A[1] in DPF      */
  L_Extract(t0 >> 4, &Ah[1], &Al[1]);        /* A[1] in DPF      */

/*  Alpha = R[0] * (1-K**2) */

  t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
  t0 = L_abs(t0);                       /* Some case <0 !! */
  /*t0 = L_sub( (Word32)0x7fffffffL, t0 ); , 1 - K*K  in Q31 */
  t0 = (Word32)0x7fffffffL - t0; /* 1 - K*K  in Q31 */
  L_Extract(t0, &hi, &lo);              /* DPF format      */
  t0 = Mpy_32(Rh[0] ,Rl[0], hi, lo);    /* Alpha in Q31    */

/* Normalize Alpha */

  alp_exp = (Word16)norm_l(t0);
  /*t0 = L_shl(t0, alp_exp);*/
  t0 = t0 << alp_exp;
  L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */

/*--------------------------------------*
 * ITERATIONS  I=2 to M                 *
 *--------------------------------------*/

  for(i= 2; i<=M; i++)
  {

    /* t0 = SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i] */

    t0 = 0;
    for(j=1; j<i; j++)
      /*t0 = L_add(t0, Mpy_32(Rh[j], Rl[j], Ah[i-j], Al[i-j]));*/
	  t0 += Mpy_32(Rh[j], Rl[j], Ah[i-j], Al[i-j]);

    /*t0 = L_shl(t0,4);                  , result in Q27 -> convert to Q31 */
    t0 = t0<<4;		                  /* result in Q27 -> convert to Q31 */
                                       /* No overflow possible            */
    /*t1 = L_Comp(Rh[i],Rl[i]);*/
    /*t0 = L_add(t0, t1);                , add R[i] in Q31                 */
    t0 += L_Comp(Rh[i],Rl[i]);                /* add R[i] in Q31                 */

    /* K = -t0 / Alpha */

    t1 = L_abs(t0);
    /*t2 = Div_32(t1, alp_h, alp_l);     , abs(t0)/Alpha                   */
    t2 = Div_32_G729_Bopt(t1, alp_h, alp_l);     /* abs(t0)/Alpha                   */
    /*if(t0 > 0) t2= L_negate(t2);       , K =-t0/Alpha                    */
    if(t0 > 0) t2= -t2;			       /* K =-t0/Alpha                    */
    /*t2 = L_shl(t2, alp_exp);           , denormalize; compare to Alpha   */
    /*t2 = */t2 = t2 << alp_exp;           /* denormalize; compare to Alpha   */
    L_Extract(t2, &Kh, &Kl);           /* K in DPF                        */
    rc[i-1] = Kh;

    /* Test for unstable filter. If unstable keep old A(z) */

    /*if (sub(abs_s(Kh), 32750) > 0)*/
	 if (unlikely(abs_s(Kh) > 32750))
    {
      /*for(j=0; j<=M; j++)*/
      /*        A[j] = old_A[j];*/
	  memcpy(A, old_A, M +1 );	
	  rc[0] = old_rc[0];        /* only two rc coefficients are needed */
      rc[1] = old_rc[1];
      return;
    }

    /*------------------------------------------*
     *  Compute new LPC coeff. -> An[i]         *
     *  An[j]= A[j] + K*A[i-j]     , j=1 to i-1 *
     *  An[i]= K                                *
     *------------------------------------------*/


    /*for(j=1; j<i; j++)*/
	j = 1;
    do {
      t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]);
      t0 = L_add(t0, L_Comp(Ah[j], Al[j]));
      L_Extract(t0, &Anh[j], &Anl[j]);
    /*}*/
    }while(++j < i);

    /*t2 = L_shr(t2, 4);                  , t2 = K in Q31 ->convert to Q27  */
    t2 >>= 4;                  /* t2 = K in Q31 ->convert to Q27  */
    L_Extract(t2, &Anh[i], &Anl[i]);    /* An[i] in Q27                    */

    /*  Alpha = Alpha * (1-K**2) */

    t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
    t0 = L_abs(t0);                       /* Some case <0 !! */
    /*t0 = L_sub( (Word32)0x7fffffffL, t0 ); , 1 - K*K  in Q31 */
    t0 = (Word32)0x7fffffffL - t0;		  /* 1 - K*K  in Q31 */
	L_Extract(t0, &hi, &lo);              /* DPF format      */
    t0 = Mpy_32(alp_h , alp_l, hi, lo);   /* Alpha in Q31    */

    /* Normalize Alpha */

    j = (Word16)norm_l(t0);
    t0 = L_shl(t0, j);
    L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */
    alp_exp = add(alp_exp, j);             /* Add normalization to alp_exp */

    /* A[j] = An[j] */

    /*for(j=1; j<=i; j++){*/
    /*  Ah[j] =Anh[j];*/
    /*  Al[j] =Anl[j];*/
    /*}*/
    memcpy(Ah + 1, Anh + 1, i * sizeof Ah[0]);
    memcpy(Al + 1, Anl + 1, i * sizeof Al[0]);

  }

  *Err = shr(alp_h, alp_exp);

  /* Truncate A[i] in Q27 to Q12 with rounding */

  A[0] = 4096;
  for(i=1; i<=M; i++){
    /*t0   = L_Comp(Ah[i], Al[i]);*/
    /*old_A[i] = A[i] = round(L_shl(t0, 1));*/
    old_A[i] = A[i] = round( L_Comp(Ah[i], Al[i]) << 1 );
  }
  old_rc[0] = rc[0];
  old_rc[1] = rc[1];

  return;
}
#endif

#if NEVER_USE_THIS
void Levinson_AnnA_opt(
  /*struct SAudioEncoderG729a * const this, */
  /*Word16 Rhl[],     , (i)     : Rh[M+1] Vector of autocorrelations       */
  Word16 Rh[],      /* (i)     : Rh[M+1] Vector of autocorrelations (msb) */
  Word16 Rl[],      /* (i)     : Rl[M+1] Vector of autocorrelations (lsb) */
  Word16 A[],        /* (o) Q12 : A[M]    LPC coefficients  (m = 10)       */
  Word16 rc[],      /* (o) Q15 : rc[M]   Reflection coefficients.         */
  Word16 *Err       /* (o)     : Residual energy                          */
)
{
 int i, j, alp_exp;
 Word16 hi, lo;
 Word16 Kh, Kl;                /* reflection coefficient; hi and lo           */
 Word16 alp_h, alp_l; /* Prediction gain; hi lo and exponent         */
 Word16 Ah[M+1], Al[M+1];      /* LPC coef. in double prec.                   */
 Word16 Anh[M+1], Anl[M+1];    /* LPC coef.for next iteration in double prec. */
 Word32 t0, t1, t2;            /* temporary variable                          */
 /*Word16 rc[M];                    , Reflection coefficients.             */


/* K = A[1] = -R[1] / R[0] */

  t1  = L_Comp(Rh[1], Rl[1]);           /* R[1] in Q31      */
  t2  = L_abs(t1);                      /* abs R[1]         */
  t0  = Div_32(t2, Rl[0], Rl[0]);       /* R[1]/R[0] in Q31 */
  if(t1 > 0) t0 = -t0;          /* -R[1]/R[0]       */
  L_Extract(t0, &Kh, &Kl);              /* K in DPF         */
  rc[0] = Kh;
  L_Extract(t0>>4, &Ah[1], &Al[1]);        /* A[1] in DPF      */

/*  Alpha = R[0] * (1-K**2) */

#if 1
  t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
#else
  t0 = (Word32)(((__int64)t0 * t0) >> 31);
#endif
  t0 = L_abs(t0);                       /* Some case <0 !! */
  t0 = (Word32)0x7fffffffL - t0; /* 1 - K*K  in Q31 */
  L_Extract(t0, &hi, &lo);              /* DPF format      */
#if 1
  t0 = Mpy_32(Rl[0] ,Rl[0], hi, lo);    /* Alpha in Q31    */
#else
  t0 = (Word32)(((__int64)((Rl[0] << 16) | Rl[0]) * t0) >> 31);
#endif

/* Normalize Alpha */

  alp_exp = norm_l(t0);
  t0 = t0 << alp_exp;
  L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */

/*--------------------------------------*
 * ITERATIONS  I=2 to M                 *
 *--------------------------------------*/

  for(i=2; i<=M; i++)
  {

    /* t0 = SUM ( R[j]*A[i-j] ,j=1,i-1 ) +  R[i] */

    t0 = 0;
    j = 1;
    do {
#if 1
        t0 += Mpy_32(Rl[j], Rl[j], Ah[i-j], Al[i-j]);
#else
        t0 = (Word32)(((__int64)((Rl[j] << 16) | Rl[j]) * ((Ah[i-j] << 16) | Al[i-j])) >> 31);
#endif
    }while(++j < i);
    t0 = t0<<4;                        /* result in Q27 -> convert to Q31 */
                                       /* No overflow possible            */
    t0 += L_Comp(Rl[i],Rl[i]);                /* add R[i] in Q31                 */

    /* K = -t0 / Alpha */

    t1 = L_abs(t0);
    t2 = Div_32(t1, alp_h, alp_l);     /* abs(t0)/Alpha                   */
    if(t0 > 0) t2= -t2;       /* K =-t0/Alpha                    */
    t2 = t2 << alp_exp;           /* denormalize; compare to Alpha   */
    L_Extract(t2, &Kh, &Kl);           /* K in DPF                        */
    rc[i-1] = Kh;

    /* Test for unstable filter. If unstable keep old A(z) */

    if (unlikely(abs_s(Kh) > 32750))
    {
      memcpy(A, old_A, M + 1 );
      return;
    }

    /*------------------------------------------*
     *  Compute new LPC coeff. -> An[i]         *
     *  An[j]= A[j] + K*A[i-j]     , j=1 to i-1 *
     *  An[i]= K                                *
     *------------------------------------------*/


    j = 1;
    do {
#if 1
      t0 = Mpy_32(Kh, Kl, Ah[i-j], Al[i-j]) + L_Comp(Ah[j], Al[j]);
#else
      t0 = (Word32)(((__int64)t2 * ((Ah[i-j] << 16) | Al[i-j])) >> 31) + L_Comp(Ah[j], Al[j]);
#endif
      L_Extract(t0, &Anh[j], &Anl[j]);
    }while(++j < i);
#if 1
    t2 >>= 4;                  /* t2 = K in Q31 ->convert to Q27  */
    L_Extract(t2, &Anh[i], &Anl[i]);    /* An[i] in Q27                    */

    /*  Alpha = Alpha * (1-K**2) */

    t0 = Mpy_32(Kh ,Kl, Kh, Kl);          /* K*K      in Q31 */
#else
    /*  Alpha = Alpha * (1-K**2) */
    t0 = (Word32)(((__int64)t2 * t2) >> 31);

    t2 >>= 4;                  /* t2 = K in Q31 ->convert to Q27  */
    L_Extract(t2, &Anh[i], &Anl[i]);    /* An[i] in Q27                    */
#endif
    t0 = L_abs(t0);                       /* Some case <0 !! */
    t0 = (Word32)0x7fffffffL - t0; /* 1 - K*K  in Q31 */
    L_Extract(t0, &hi, &lo);              /* DPF format      */
#if 1
    t0 = Mpy_32(alp_h , alp_l, hi, lo);   /* Alpha in Q31    */
#else
    t0 = (Word32)(((__int64)t0 * ((alp_h << 16) | alp_l)) >> 31);
#endif

    /* Normalize Alpha */

    j = norm_l(t0);
    t0 = t0 << j;
    L_Extract(t0, &alp_h, &alp_l);         /* DPF format    */
    alp_exp = alp_exp + j;             /* Add normalization to alp_exp */

    /* A[j] = An[j] */

    memcpy(Ah + 1, Anh + 1, i * sizeof Ah[0]);
    memcpy(Al + 1, Anl + 1, i * sizeof Al[0]);
  }

  /* Truncate A[i] in Q27 to Q12 with rounding */

  A[0] = 4096;
  for(i=1; i<=M; i++)
    old_A[i] = A[i] = round(L_Comp(Ah[i], Al[i]) << 1);

  old_rc[0] = rc[0];
  old_rc[1] = rc[1];
}
#endif /* NEVER_USE_THIS*/





/*-------------------------------------------------------------*
 *  procedure Az_lsp:                                          *
 *            ~~~~~~                                           *
 *   Compute the LSPs from  the LPC coefficients  (order=10)   *
 *-------------------------------------------------------------*/

/* local function */


void Az_lsp_G729Bopt(
  Word16 a[],        /* (i) Q12 : predictor coefficients              */
  Word16 lsp[],      /* (o) Q15 : line spectral pairs                 */
  Word16 old_lsp[]   /* (i)     : old lsp[] (in case not found 10 roots) */
)
{
 Word16 i, j, nf, ip;
 Word16 xlow, ylow, xhigh, yhigh, xmid, ymid, xint;
 Word16 x, y, sign, exp;
 Word16 *coef;
 Word32 *coefShifted;
 Word32 f1Shifted[6];
 Word32 f2Shifted[6];
 Word16 f1[M/2+1], f2[M/2+1];
 Word32 t0, L_temp;
 Flag   ovf_coef;
 /*Word16 (*pChebps)(Word16 x, Word16 f[], Word16 n);*/

#if LOCAL_OVERFLOW
 Flag Overflow;
#endif

/*-------------------------------------------------------------*
 *  find the sum and diff. pol. F1(z) and F2(z)                *
 *    F1(z) <--- F1(z)/(1+z**-1) & F2(z) <--- F2(z)/(1-z**-1)  *
 *                                                             *
 * f1[0] = 1.0;                                                *
 * f2[0] = 1.0;                                                *
 *                                                             *
 * for (i = 0; i< NC; i++)                                     *
 * {                                                           *
 *   f1[i+1] = a[i+1] + a[M-i] - f1[i] ;                       *
 *   f2[i+1] = a[i+1] - a[M-i] + f2[i] ;                       *
 * }                                                           *
 *-------------------------------------------------------------*/

 ovf_coef = 0;
 /*pChebps = Chebps_11;*/

 f1[0] = 2048;          /* f1[0] = 1.0 is in Q11 */
 f2[0] = 2048;          /* f2[0] = 1.0 is in Q11 */

 for (i = 0; i< NC; i++)
 {
   Overflow = 0;
#if 0
   t0 = L_mult_o(a[i+1], 16384, &Overflow);          /* x = (a[i+1] + a[M-i]) >> 1        */
#else
   /*t0 = L_mult(a[i+1], 16384);          , x = (a[i+1] + a[M-i]) >> 1        */
   t0 = (a[i+1] * 16384) << 1;          /* x = (a[i+1] + a[M-i]) >> 1        */
#endif

#if 1
   t0 = L_mac_o(t0, a[M-i], 16384, &Overflow);       /*    -> From Q12 to Q11             */
#else
   /*t0 = L_mac(t0, a[M-i], 16384);       ,    -> From Q12 to Q11             */
   t0 += (a[M-i] * 16384) << 1;       /*    -> From Q12 to Q11             */
#endif
   x  = extract_h(t0);
   if ( Overflow ) {
     ovf_coef = 1;      
   }

   Overflow = 0;
#if 0
   f1[i+1] = sub_o(x, f1[i], &Overflow);    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
#else
   /*f1[i+1] = sub(x, f1[i]);    , f1[i+1] = a[i+1] + a[M-i] - f1[i] */
   f1[i+1] = x - f1[i];    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
#endif
   if ( Overflow ) {
     ovf_coef = 1;      }

   Overflow = 0;
#if 0
   t0 = L_mult_o(a[i+1], 16384, &Overflow);          /* x = (a[i+1] - a[M-i]) >> 1        */
#else
   /*t0 = L_mult(a[i+1], 16384);          , x = (a[i+1] - a[M-i]) >> 1        */
   t0 = (a[i+1] * 16384) << 1;          /* x = (a[i+1] - a[M-i]) >> 1        */
#endif
   /*t0 = L_msu(t0, a[M-i], 16384);       ,    -> From Q12 to Q11             */
   t0 -= ( a[M-i] * 16384) << 1 ;       /*    -> From Q12 to Q11             */
   x  = extract_h(t0);
   if ( Overflow ) {
     ovf_coef = 1;      }

   Overflow = 0;
 
#if 1
   f2[i+1] = add_o(x, f2[i], &Overflow);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
#else
   /*f2[i+1] = add(x, f2[i]);    , f2[i+1] = a[i+1] - a[M-i] + f2[i] */
   f2[i+1] = x + f2[i]);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
#endif
   if ( Overflow ) {
     ovf_coef = 1;      }
 }

 if ( ovf_coef ) {
   /*printf("===== OVF ovf_coef =====\n");*/

   /*pChebps = Chebps_10;*/

   f1[0] = 1024;          /* f1[0] = 1.0 is in Q10 */
   f2[0] = 1024;          /* f2[0] = 1.0 is in Q10 */
#if 1
   for (i = 0; i< NC; i++)
   {
	 t0 = L_mult(a[i+1], 8192);          /* x = (a[i+1] + a[M-i]) >> 1        */
     /*t0 = ( a[i+1] * 8192 ) << 1;          , x = (a[i+1] + a[M-i]) >> 1        */
     t0 = L_mac(t0, a[M-i], 8192);       /*    -> From Q11 to Q10             */
     /*t0 += ( a[M-i] * 8192 ) << 1;       ,    -> From Q11 to Q10             */
     x  = extract_h(t0);
     f1[i+1] = sub(x, f1[i]);    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
     /*f1[i+1] = sub(x, f1[i]);    , f1[i+1] = a[i+1] + a[M-i] - f1[i] */

     t0 = L_mult(a[i+1], 8192);          /* x = (a[i+1] - a[M-i]) >> 1        */
     t0 = L_msu(t0, a[M-i], 8192);       /*    -> From Q11 to Q10             */
     x  = extract_h(t0);
     f2[i+1] = add(x, f2[i]);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
   }
#endif
#if 0
	for (i = 0; i< NC; i++)
	{
		/*t0	= ( a[i+1] * 8192 ) << 1;       , x = (a[i+1] + a[M-i]) >> 1        */
		/*t0 += ( a[M-i] * 8192 ) << 1;       ,    -> From Q11 to Q10             */
		/*x   = extract_h(t0);*/
		/*f1[i+1] = x - f1[i];				, f1[i+1] = a[i+1] + a[M-i] - f1[i] */
		/*t0  = (a[i+1] * 8192) << 1;         , x = (a[i+1] - a[M-i]) >> 1        */
		/*t0 -= (a[M-i] * 8192);				,    -> From Q11 to Q10             */
		/*x   = extract_h(t0);*/
		/*f2[i+1] = x + f2[i];				, f2[i+1] = a[i+1] - a[M-i] + f2[i] */

		/*t0	= ( a[i+1] * 8192 ) << 1;       */
		/*t0 += ( a[M-i] * 8192 ) << 1;       */
		/*x   = extract_h( ( ( a[i+1] + a[M-i] ) * 8192 ) << 1 );*/
#if 0
		x   =  ( ( a[i+1] + a[M-i] ) * 8192 ) >> 15;
		/*t0  = (a[i+1] * 8192) << 1;         */
		/*t0 -= (a[M-i] * 8192);				*/
		/*x   = extract_h( (a[i+1] * 8192) << 1 - a[M-i] * 8192 );*/
		/*x   = extract_h( a[i+1] * 16384 - a[M-i] * 8192 );	// 16384 = 8192 << 1*/
		x   = ( a[i+1] * 16384 - a[M-i] * 8192 )  << 16;	/* 16384 = 8192 << 1*/
		f2[i+1] = x + f2[i];				
#endif
		f1[i+1] = ( ( a[i+1] + a[M-i] ) * 8192 ) >> 15 - f1[i];				
		f2[i+1] = ( a[i+1] * 16384 - a[M-i] * 8192 )  << 16 + f2[i];				
	}
	{
		/* Baustelle, hier kommt das Programm sowie nicht hin. Die ist der Fall*/
		/*  nur für Overflow*/
		Word16 a_iplus1;
		Word16 a_Mminus1;
		Word16 *paInc	= &a[1];
		Word16 *paDec	= &a[M];
		for (i = 0; i< NC; i++)
		{
			/*f1[i+1] = ( ( a[i+1] + a[M-i] ) * 8192 ) >> 15 - f1[i];				*/
			/*f2[i+1] = ( a[i+1] * 16384 - a[M-i] * 8192 )  << 16 + f2[i];				*/
			
			/*a_iplus1	= a[i+1];	a_Mminus1	= a[M-i];*/
			a_iplus1	= *paInc++;	a_Mminus1	= a[M-i];
			f1[i+1] 	= ( ( a_iplus1 + a_Mminus1 ) * 8192 ) >> 15 - f1[i];				
			f2[i+1] 	= ( a_Mminus1 * 16384 - a_iplus1 * 8192 )  << 16 + f2[i];				

		}
	} 
#endif
 }

/*-------------------------------------------------------------*
 * find the LSPs using the Chebichev pol. evaluation           *
 *-------------------------------------------------------------*/

 nf=0;          /* number of found frequencies */
 ip=0;          /* indicator for f1 or f2      */
	
	f1Shifted[1] = (Word32)(f1[1] << 13);
	f1Shifted[2] = (Word32)(f1[2] << 13);
	f1Shifted[3] = (Word32)(f1[3] << 13);
	f1Shifted[4] = (Word32)(f1[4] << 13);
	f1Shifted[5] = (Word32)(f1[5] << 12);

	f2Shifted[1] = (Word32)(f2[1] << 13);
	f2Shifted[2] = (Word32)(f2[2] << 13);
	f2Shifted[3] = (Word32)(f2[3] << 13);
	f2Shifted[4] = (Word32)(f2[4] << 13);
	f2Shifted[5] = (Word32)(f2[5] << 12);

	coef		= f1;
	coefShifted	= f1Shifted;	

 xlow = grid_G729B[0];
 /*ylow = (*pChebps)(xlow, coef, NC);*/
	/* if( ovf_coef ) Chebps_10 => offset 0*/
 /*ylow = Chebps_Bopt( xlow, coef, 1 - ovf_coef );*/
 ylow = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );


 j = 0;
 while ( (nf < M) && (j < GRID_POINTS) )
 {
   /*j =add(j,1);*/
   j++;
   xhigh = xlow;
   yhigh = ylow;
   xlow  = grid_G729B[j];
   /*ylow  = (*pChebps)(xlow,coef,NC);*/
   /*ylow  = Chebps_Bopt( xlow, coef, 1 - ovf_coef );*/
   ylow  = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );


   L_temp = L_mult(ylow ,yhigh);
   /*L_temp = (ylow * yhigh) << 1;	// geht nicht! Testvektoren falsch*/
   /*if ( L_temp <= (Word32)0)*/
   if ( L_mult(ylow ,yhigh) <= (Word32)0)
   {

     /* divide 4 times the interval */

#if 0
	 for (i = 0; i < 4; i++)
     {
		/*xmid = add( shr(xlow, 1) , shr(xhigh, 1)); , xmid = (xlow + xhigh)/2 */
		xmid = add( xlow >> 1 , xhigh >> 1 ); /* xmid = (xlow + xhigh)/2 */
		/*xmid = (xlow >> 1 + xhigh >> 1); , xmid = (xlow + xhigh)/2 	// geht nicht! Testvektoren falsch*/
		/*xmid = (xlow + xhigh) >> 1; , xmid = (xlow + xhigh)/2 	// geht nicht! Testvektoren falsch*/
		/*ymid = (*pChebps)(xmid,coef,NC);*/
		/*ymid = Chebps_Bopt( xmid, coef, 1 - ovf_coef);*/
		ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);

		/*L_temp = L_mult(ylow,ymid);*/
		L_temp = ( ylow * ymid ) << 1;
		if ( L_temp <= (Word32)0)
		{
			yhigh = ymid;
			xhigh = xmid;
		}
		else
		{
			ylow = ymid;
			xlow = xmid;
		}
	}
#else
		/*xmid = add( xlow >> 1 , xhigh >> 1 ); , xmid = (xlow + xhigh)/2 */
		/*ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);*/
		/*if ( ( ylow * ymid ) << 1 <= (Word32)0) { yhigh = ymid; xhigh = xmid; } else{ ylow = ymid; xlow = xmid; }*/
		/*xmid = add( xlow >> 1 , xhigh >> 1 ); , xmid = (xlow + xhigh)/2 */
		/*ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);*/
		/*if ( ( ylow * ymid ) << 1 <= (Word32)0) { yhigh = ymid; xhigh = xmid; } else{ ylow = ymid; xlow = xmid; }*/
		/*xmid = add( xlow >> 1 , xhigh >> 1 ); , xmid = (xlow + xhigh)/2 */
		/*ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);*/
		/*if ( ( ylow * ymid ) << 1 <= (Word32)0) { yhigh = ymid; xhigh = xmid; } else{ ylow = ymid; xlow = xmid; }*/
		/*xmid = add( xlow >> 1 , xhigh >> 1 ); , xmid = (xlow + xhigh)/2 */
		/*ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);*/
		/*if ( ( ylow * ymid ) << 1 <= (Word32)0) { yhigh = ymid; xhigh = xmid; } else{ ylow = ymid; xlow = xmid; }*/
	for (i = 0; i < 4; i++)
    {
		xmid = add( xlow >> 1 , xhigh >> 1 ); /* xmid = (xlow + xhigh)/2 */
		ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);
		if ( ( ylow * ymid ) << 1 <= (Word32)0) { yhigh = ymid; xhigh = xmid; } else{ ylow = ymid; xlow = xmid; }
	}


#endif

    /*-------------------------------------------------------------*
     * Linear interpolation                                        *
     *    xint = xlow - ylow*(xhigh-xlow)/(yhigh-ylow);            *
     *-------------------------------------------------------------*/

	 /*x   = sub(xhigh, xlow);*/
     x   = xhigh - xlow;
     /*y   = sub(yhigh, ylow);		//2005-01-07*/
     y   = yhigh - ylow;

     if(y == 0)
     {
       xint = xlow;
     }
     else
     {
       sign= y;
       y   = abs_s(y);
       exp = (Word16)norm_s(y);
       /*y   = shl(y, exp);*/
       y   = y << exp;
       /*y   = div_s( (Word16)16383, y);*/
       y   = ( 16383 << 15 ) / y;
       /*t0  = L_mult(x, y);*/
       t0  = ( x * y ) << 1;
       /*t0  = L_shr(t0, sub(20, exp) );*/
       /*t0  = L_shr(t0, 20 - exp );*/
       t0  >>= ( 20 - exp );
       y   = extract_l(t0);            /* y= (xhigh-xlow)/(yhigh-ylow) in Q11 */

       /*if(sign < 0) y = negate(y);*/
       if(sign < 0) y = -y;

       /*t0   = L_mult(ylow, y);                  , result in Q26 */
       t0   =(ylow * y) << 1;                  /* result in Q26 */
       /*t0   = L_shr(t0, 11);                    , result in Q15 */
       t0   = t0 >> 11;                    /* result in Q15 */
       /*xint = sub(xlow, extract_l(t0));         , xint = xlow - ylow*y */
       xint = xlow - extract_l(t0);         /* xint = xlow - ylow*y */
     }

     lsp[nf] = xint;
     xlow    = xint;
     /*nf =add(nf,1);*/
     nf++;

     if(ip == 0)
     {
       ip = 1;
       coef = f2;
	   coefShifted	= f2Shifted;
     }
     else
     {
       ip = 0;
       coef = f1;
	   coefShifted	= f1Shifted;
     }
     /*ylow = (*pChebps)(xlow,coef,NC);*/
     /*ylow = Chebps_Bopt( xlow, coef, 1 - ovf_coef );	*/
     ylow = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );	

   }
 }

 /* Check if M roots found */

 /*if( sub(nf, M) < 0)*/
 if( nf - M < 0)
 {
    for(i=0; i<M; i++)
    {
      lsp[i] = old_lsp[i];
    }
	 /*memcpy( lsp, old_lsp, M * sizeof(lsp) ); // lohnt nicht*/
	/*printf( "ee" );*/

 /* printf("\n !!Not 10 roots found in Az_lsp()!!!\n"); */
 }

 return;
}

#if 0 /* 2005-01-11*/
void Az_lsp_G729Bopt(
  Word16 a[],        /* (i) Q12 : predictor coefficients              */
  Word16 lsp[],      /* (o) Q15 : line spectral pairs                 */
  Word16 old_lsp[]   /* (i)     : old lsp[] (in case not found 10 roots) */
)
{
 Word16 i, j, nf, ip;
 Word16 xlow, ylow, xhigh, yhigh, xmid, ymid, xint;
 Word16 x, y, sign, exp;
 Word16 *coef;
 Word32 *coefShifted;
 Word32 f1Shifted[6];
 Word32 f2Shifted[6];
 Word16 f1[M/2+1], f2[M/2+1];
 Word32 t0, L_temp;
 Flag   ovf_coef;
 /*Word16 (*pChebps)(Word16 x, Word16 f[], Word16 n);*/

#if LOCAL_OVERFLOW
 Flag Overflow;
#endif

/*-------------------------------------------------------------*
 *  find the sum and diff. pol. F1(z) and F2(z)                *
 *    F1(z) <--- F1(z)/(1+z**-1) & F2(z) <--- F2(z)/(1-z**-1)  *
 *                                                             *
 * f1[0] = 1.0;                                                *
 * f2[0] = 1.0;                                                *
 *                                                             *
 * for (i = 0; i< NC; i++)                                     *
 * {                                                           *
 *   f1[i+1] = a[i+1] + a[M-i] - f1[i] ;                       *
 *   f2[i+1] = a[i+1] - a[M-i] + f2[i] ;                       *
 * }                                                           *
 *-------------------------------------------------------------*/

 ovf_coef = 0;
 /*pChebps = Chebps_11;*/

 f1[0] = 2048;          /* f1[0] = 1.0 is in Q11 */
 f2[0] = 2048;          /* f2[0] = 1.0 is in Q11 */

 for (i = 0; i< NC; i++)
 {
   Overflow = 0;
#if 0
   t0 = L_mult_o(a[i+1], 16384, &Overflow);          /* x = (a[i+1] + a[M-i]) >> 1        */
#else
   t0 = L_mult(a[i+1], 16384);          /* x = (a[i+1] + a[M-i]) >> 1        */
#endif

#if 1
   t0 = L_mac_o(t0, a[M-i], 16384, &Overflow);       /*    -> From Q12 to Q11             */
#else
   t0 = L_mac(t0, a[M-i], 16384);       /*    -> From Q12 to Q11             */
#endif
   x  = extract_h(t0);
   if ( Overflow ) {
     ovf_coef = 1;      }

   Overflow = 0;
#if 0
   f1[i+1] = sub_o(x, f1[i], &Overflow);    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
#else
   f1[i+1] = sub(x, f1[i]);    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
#endif
   if ( Overflow ) {
     ovf_coef = 1;      }

   Overflow = 0;
#if 0
   t0 = L_mult_o(a[i+1], 16384, &Overflow);          /* x = (a[i+1] - a[M-i]) >> 1        */
#else
   t0 = L_mult(a[i+1], 16384);          /* x = (a[i+1] - a[M-i]) >> 1        */
#endif
   /*t0 = L_msu(t0, a[M-i], 16384);       ,    -> From Q12 to Q11             */
   t0 -= ( a[M-i] * 16384) << 1 ;       /*    -> From Q12 to Q11             */
   x  = extract_h(t0);
   if ( Overflow ) {
     ovf_coef = 1;      }

   Overflow = 0;
 
#if 1
   f2[i+1] = add_o(x, f2[i], &Overflow);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
#else
   f2[i+1] = add(x, f2[i]);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
#endif
   if ( Overflow ) {
     ovf_coef = 1;      }
 }

 if ( ovf_coef ) {
   /*printf("===== OVF ovf_coef =====\n");*/

   /*pChebps = Chebps_10;*/

   f1[0] = 1024;          /* f1[0] = 1.0 is in Q10 */
   f2[0] = 1024;          /* f2[0] = 1.0 is in Q10 */

   for (i = 0; i< NC; i++)
   {
	 t0 = L_mult(a[i+1], 8192);          /* x = (a[i+1] + a[M-i]) >> 1        */
     /*t0 = ( a[i+1] * 8192 ) << 1;          , x = (a[i+1] + a[M-i]) >> 1        */
     t0 = L_mac(t0, a[M-i], 8192);       /*    -> From Q11 to Q10             */
     /*t0 += ( a[M-i] * 8192 ) << 1;       ,    -> From Q11 to Q10             */
     x  = extract_h(t0);
     f1[i+1] = sub(x, f1[i]);    /* f1[i+1] = a[i+1] + a[M-i] - f1[i] */
     /*f1[i+1] = sub(x, f1[i]);    , f1[i+1] = a[i+1] + a[M-i] - f1[i] */

     t0 = L_mult(a[i+1], 8192);          /* x = (a[i+1] - a[M-i]) >> 1        */
     t0 = L_msu(t0, a[M-i], 8192);       /*    -> From Q11 to Q10             */
     x  = extract_h(t0);
     f2[i+1] = add(x, f2[i]);    /* f2[i+1] = a[i+1] - a[M-i] + f2[i] */
   }
 }

/*-------------------------------------------------------------*
 * find the LSPs using the Chebichev pol. evaluation           *
 *-------------------------------------------------------------*/

 nf=0;          /* number of found frequencies */
 ip=0;          /* indicator for f1 or f2      */
	
	f1Shifted[1] = (Word32)(f1[1] << 13);
	f1Shifted[2] = (Word32)(f1[2] << 13);
	f1Shifted[3] = (Word32)(f1[3] << 13);
	f1Shifted[4] = (Word32)(f1[4] << 13);
	f1Shifted[5] = (Word32)(f1[5] << 12);

	f2Shifted[1] = (Word32)(f2[1] << 13);
	f2Shifted[2] = (Word32)(f2[2] << 13);
	f2Shifted[3] = (Word32)(f2[3] << 13);
	f2Shifted[4] = (Word32)(f2[4] << 13);
	f2Shifted[5] = (Word32)(f2[5] << 12);

	coef		= f1;
	coefShifted	= f1Shifted;	

 xlow = grid_G729B[0];
 /*ylow = (*pChebps)(xlow, coef, NC);*/
	/* if( ovf_coef ) Chebps_10 => offset 0*/
 /*ylow = Chebps_Bopt( xlow, coef, 1 - ovf_coef );*/
 ylow = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );


 j = 0;
 while ( (nf < M) && (j < GRID_POINTS) )
 {
   j =add(j,1);
   xhigh = xlow;
   yhigh = ylow;
   xlow  = grid_G729B[j];
   /*ylow  = (*pChebps)(xlow,coef,NC);*/
   /*ylow  = Chebps_Bopt( xlow, coef, 1 - ovf_coef );*/
   ylow  = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );


   L_temp = L_mult(ylow ,yhigh);
   /*L_temp = (ylow * yhigh) << 1;	// geht nicht! Testvektoren falsch*/
   if ( L_temp <= (Word32)0)
   {

     /* divide 4 times the interval */

     for (i = 0; i < 4; i++)
     {
       /*xmid = add( shr(xlow, 1) , shr(xhigh, 1)); , xmid = (xlow + xhigh)/2 */
       xmid = add( xlow >> 1 , xhigh >> 1 ); /* xmid = (xlow + xhigh)/2 */
       /*xmid = (xlow + xhigh) >> 1; , xmid = (xlow + xhigh)/2 	// geht nicht! Testvektoren falsch*/

       /*ymid = (*pChebps)(xmid,coef,NC);*/
       /*ymid = Chebps_Bopt( xmid, coef, 1 - ovf_coef);*/
       ymid = Chebps_Bopt_Shifted( xmid, coefShifted, 1 - ovf_coef);

       /*L_temp = L_mult(ylow,ymid);*/
       L_temp = ( ylow * ymid ) << 1;
       if ( L_temp <= (Word32)0)
       {
         yhigh = ymid;
         xhigh = xmid;
       }
       else
       {
         ylow = ymid;
         xlow = xmid;
       }
     }

    /*-------------------------------------------------------------*
     * Linear interpolation                                        *
     *    xint = xlow - ylow*(xhigh-xlow)/(yhigh-ylow);            *
     *-------------------------------------------------------------*/

	 x   = sub(xhigh, xlow);
     /*x   = xhigh - xlow;*/
     y   = sub(yhigh, ylow);		/*2005-01-07*/
     /*y   = yhigh - ylow;*/

     if(y == 0)
     {
       xint = xlow;
     }
     else
     {
       sign= y;
       y   = abs_s(y);
       exp = (Word16)norm_s(y);
       /*y   = shl(y, exp);*/
       y   = y << exp;
       y   = div_s( (Word16)16383, y);
       /*t0  = L_mult(x, y);*/
       t0  = ( x * y ) << 1;
       /*t0  = L_shr(t0, sub(20, exp) );*/
       /*t0  = L_shr(t0, 20 - exp );*/
       t0  = t0 >> ( 20 - exp );
       y   = extract_l(t0);            /* y= (xhigh-xlow)/(yhigh-ylow) in Q11 */

       /*if(sign < 0) y = negate(y);*/
       if(sign < 0) y = -y;

       /*t0   = L_mult(ylow, y);                  , result in Q26 */
       t0   =(ylow * y) << 1;                  /* result in Q26 */
       /*t0   = L_shr(t0, 11);                    , result in Q15 */
       t0   = t0 >> 11;                    /* result in Q15 */
       /*xint = sub(xlow, extract_l(t0));         , xint = xlow - ylow*y */
       xint = xlow - extract_l(t0);         /* xint = xlow - ylow*y */
     }

     lsp[nf] = xint;
     xlow    = xint;
     nf =add(nf,1);

     if(ip == 0)
     {
       ip = 1;
       coef = f2;
	   coefShifted	= f2Shifted;
     }
     else
     {
       ip = 0;
       coef = f1;
	   coefShifted	= f1Shifted;
     }
     /*ylow = (*pChebps)(xlow,coef,NC);*/
     /*ylow = Chebps_Bopt( xlow, coef, 1 - ovf_coef );	*/
     ylow = Chebps_Bopt_Shifted( xlow, coefShifted, 1 - ovf_coef );	

   }
 }

 /* Check if M roots found */

 /*if( sub(nf, M) < 0)*/
 if( nf - M < 0)
 {
    for(i=0; i<M; i++)
    {
      lsp[i] = old_lsp[i];
    }
	/* memcpy( lsp, old_lsp, M * sizeof(lsp) );*/
	/*printf( "ee" );*/

 /* printf("\n !!Not 10 roots found in Az_lsp()!!!\n"); */
 }

 return;
}
#endif

#if NEVER_USE_THIS
void Az_lsp_AnnA_opt(
  const Word16 a[],        /* (i) Q12 : predictor coefficients              */
  Word16 lsp[],            /* (o) Q15 : line spectral pairs                 */
  const Word16 old_lsp[]   /* (i)     : old lsp[] (in case not found 10 roots) */
)
{
 int i, j, nf, ip, exp;
 Word32 xlow, ylow, xhigh, yhigh;
 Word16 *coef;
 Word16 f[2][M/2+1];
 Flag   Overflow;
 /*Word16 (*pChebps)(Word16 x, const Word16 f[]);*/

/*-------------------------------------------------------------*
 *  find the sum and diff. pol. F1(z) and F2(z)                *
 *    F1(z) <--- F1(z)/(1+z**-1) & F2(z) <--- F2(z)/(1-z**-1)  *
 *                                                             *
 * f[0][0] = 1.0;                                                *
 * f[1][0] = 1.0;                                                *
 *                                                             *
 * for (i = 0; i< NC; i++)                                     *
 * {                                                           *
 *   f[0][i+1] = a[i+1] + a[M-i] - f[0][i] ;                       *
 *   f[1][i+1] = a[i+1] - a[M-i] + f[1][i] ;                       *
 * }                                                           *
 *-------------------------------------------------------------*/

 Overflow = 0;
 /*pChebps = Chebps_11;*/

 f[0][0] = 2048;          /* f[0][0] = 1.0 is in Q11 */
 f[1][0] = 2048;          /* f[1][0] = 1.0 is in Q11 */

 for (i = 0; i< NC; i++)
 {
   f[0][i+1] = sub_o((a[i+1] + a[M-i])>>1, f[0][i], &Overflow);    /* f[0][i+1] = a[i+1] + a[M-i] - f[0][i] */
   f[1][i+1] = add_o((a[i+1] - a[M-i])>>1, f[1][i], &Overflow);    /* f[1][i+1] = a[i+1] - a[M-i] + f[1][i] */
 }

 if (unlikely(Overflow)) {
   /*printf("===== OVF ovf_coef =====\n");*/
   /*pChebps = Chebps_10;*/

   f[0][0] = 1024;          /* f[0][0] = 1.0 is in Q10 */
   f[1][0] = 1024;          /* f[1][0] = 1.0 is in Q10 */

   for (i = 0; i< NC; i++)
   {
     f[0][i+1] = sub((a[i+1] + a[M-i])>>2, f[0][i]);            /* f[0][i+1] = a[i+1] + a[M-i] - f[0][i] */
     f[1][i+1] = add((a[i+1] - a[M-i])>>2, f[1][i]);            /* f[1][i+1] = a[i+1] - a[M-i] + f[1][i] */
   }
 }
 Overflow = 1 - Overflow;

/*-------------------------------------------------------------*
 * find the LSPs using the Chebichev pol. evaluation           *
 *-------------------------------------------------------------*/

 nf=0;          /* number of found frequencies */
 ip=0;          /* indicator for f[0] or f[1]  */

 coef = f[0];
 coefShifted	= 

 xlow = grid_G729B[0];
 /*ylow = Chebps_Bopt((Word16)xlow, coef, Overflow);*/
 ylow = Chebps_Bopt((Word16)xlow, coefShifted, Overflow);

 for(j = 1; j < GRID_POINTS; ++j) {
   xhigh = xlow;
   yhigh = ylow;
   xlow  = grid_G729B[j];
   /*ylow  = Chebps_Bopt((Word16)xlow, coef, Overflow);*/
   ylow  = Chebps_Bopt((Word16)xlow, coefShifted, Overflow);

   if ( ylow*yhigh <= (Word32)0) {
     Word32 y;

     /* divide 2 times the interval */
     for (i = 0; i < 2; i++) {
       Word32 xmid = (xlow >> 1) + (xhigh >> 1); /* xmid = (xlow + xhigh)/2 */
       /*Word32 ymid = Chebps_Bopt((Word16)xmid, coef, Overflow);*/
       Word32 ymid = Chebps_Bopt((Word16)xmid, coefShifted, Overflow);
       if ( ylow*ymid <= (Word32)0) {
         yhigh = ymid;
         xhigh = xmid;
       }
       else {
         ylow = ymid;
         xlow = xmid;
       }
     }

    /*-------------------------------------------------------------*
     * Linear interpolation                                        *
     *    xint = xlow - ylow*(xhigh-xlow)/(yhigh-ylow);            *
     *-------------------------------------------------------------*/

     y = yhigh - ylow;
     if(y) {
       Word32 sign = y;
       y   = L_abs(y);
       exp = norm_l_p(y) - 16;
	   y = (16383<<15)/(y << exp);
	   y  = ((xhigh - xlow) * y) >> (19 - exp);
       if(sign < 0) y = -y;
       xlow -= (ylow*y)>>10;
     }

     lsp[nf++] = (Word16) xlow;
     if(nf == M)
         return;

     ip = 1 - ip;
     coef = f[ip];
     /*ylow = Chebps_Bopt((Word16)xlow, coef, Overflow);*/
     ylow = Chebps_Bopt((Word16)xlow, coefShifted, Overflow);
   }
 }

 /* Check if M roots found */

 memcpy(lsp, old_lsp, M * sizeof lsp[0]);

 /* printf("\n !!Not 10 roots found in Az_lsp()!!!\n"); */
}
#endif /* NEVER_USE_THIS*/



#if 0
static Word16 Chebps_AnnA_opt(Word16 x, const Word16 f[], int offset)
{
  int i;
  Word32 b0, b1, b2;

 /* Note: All computation are done in Q23. */
  b2 = 128<<(16+offset);
  b1 = b0 = (x<<(9+offset)) + (f[1]<<13);

  for (i = 2; i<NC; i++)
  {
	b0 = ((Word32) (((__int64) b1 * x)>>15) << 1) - b2 + (f[i]<<13);
	b2 = b1;
	b1 = b0;
  }

  b0 = (Word32) (((__int64) b1 * x)>>15) - b2 + (f[i]<<12);

  return extract_h(L_shl(b0, 7-offset));
}
#endif

