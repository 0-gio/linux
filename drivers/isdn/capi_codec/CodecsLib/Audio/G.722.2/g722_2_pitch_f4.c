/*-----------------------------------------------------------------------*
 *                         PITCH_F4.C									 *
 *-----------------------------------------------------------------------*
 * Find the closed loop pitch period with 1/4 subsample resolution.		 *
 *-----------------------------------------------------------------------*/

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"
#include "g722_2_acelp.h"
#include "g722_2_cnst.h"

#define UP_SAMP      4
#define L_INTERPOL1  4

/*--------------------------------------------------------------------------*
 * Function Norm_Corr()                                                     *
 * ~~~~~~~~~~~~~~~~~~~~                                                     *
 * Find the normalized correlation between the target vector and the        *
 * filtered past excitation.                                                *
 * (correlation between target and filtered excitation divided by the       *
 *  square root of energy of target and filtered excitation).               *
 *--------------------------------------------------------------------------*/

static void Norm_Corr(
     const Word16 * restrict exc,          /* (i)     : excitation buffer                     */
     const Word16 xn[],                    /* (i)     : target vector                         */
     const Word16 h[],                     /* (i) Q15 : impulse response of synth/wgt filters */
     int t_min,                            /* (i)     : minimum value of pitch lag.           */
     int t_max,                            /* (i)     : maximum value of pitch lag.           */
     Word16 * restrict corr_norm)          /* (o) Q15 : normalized correlation                */
{
    int i, t, scale;
    Word16 excf[L_SUBFR_G7222];
    const Word16 *p;
    Word32 L_tmp;

    /* compute the filtered excitation for the first delay t_min */
    exc -= t_min;
    Convolve(exc, h, excf);

    /* Compute rounded down 1/sqrt(energy of xn[]) */
    L_tmp = 0;
    for (i = 0, p = xn; i < L_SUBFR_G7222; i++, ++p)
        L_tmp += *p * *p;
    L_tmp = L_add(L_shl(L_tmp, 1), 1);

    scale = -((32 - norm_l_p(L_tmp)) >> 1) + 31;      /* (1<<scale) < 1/sqrt(energy rounded) */

    /* loop for every possible period */
    t = t_min;
    corr_norm += t;
    for(;;) {
        int exp, exp_corr;
        Word16 exp_norm;
        Word32 L_tmp2;
        const Word16 *p2;

        /* Compute correlation between xn[] and excf[] */
        L_tmp = 0;
        L_tmp2 = 0;
        for (i = 0, p = excf, p2=xn; i < L_SUBFR_G7222; ++i, ++p, ++p2) {
            L_tmp = L_add(L_tmp, *p2 * *p);
            L_tmp2 = L_add(L_tmp2, *p * *p);
        }
        L_tmp = L_add(L_shl(L_tmp, 1), 1);
        L_tmp2 = L_add(L_shl(L_tmp2, 1), 1);

        exp_corr = norm_l(L_tmp);
        L_tmp <<= exp_corr;

        /* Compute 1/sqrt(energy of excf[]) */
        exp = norm_l_p(L_tmp2);
        L_tmp2 <<= exp;
        exp_norm = 30 - exp;

        Isqrt_n(&L_tmp2, &exp_norm);

        /* Normalize correlation = correlation * (1/sqrt(energy)) */
        L_tmp2 = L_shl(extract_h(L_tmp) * extract_h(L_tmp2), exp_norm - exp_corr + scale);
        *corr_norm++ = round(L_tmp2);

        /* modify the filtered excitation excf[] for the next iteration */
        if (t == t_max)
            return;

        {
            Word16 e = *--exc;
            for (i = (Word16) (L_SUBFR_G7222 - 1); i > 0; --i)
            {
                /* saturation can occur in add() */
                excf[i] = ((e * h[i]) >> 15) + excf[i - 1];
            }
            excf[0] = (e * h[0]) >> 15;
        }
        ++t;
    }
}

/*--------------------------------------------------------------------------*
 * Procedure Interpol_4()                                                   *
 * ~~~~~~~~~~~~~~~~~~~~~~                                                   *
 * For interpolating the normalized correlation with 1/4 resolution.        *
 *--------------------------------------------------------------------------*/

/* 1/4 resolution interpolation filter (-3 dB at 0.791*fs/2) in Q14 */

static const Word16 inter4_1[UP_SAMP * 2 * L_INTERPOL1] =
{
    -12, -26, 32, 206,
    420, 455, 73, -766,
    -1732, -2142, -1242, 1376,
    5429, 9910, 13418, 14746,
    13418, 9910, 5429, 1376,
    -1242, -2142, -1732, -766,
    73, 455, 420, 206,
    32, -26, -12, 0
};

/*** Coefficients in floating point
static float inter4_1[UP_SAMP*L_INTERPOL1+1] = {
   0.900000,
   0.818959,  0.604850,  0.331379,  0.083958,
  -0.075795, -0.130717, -0.105685, -0.046774,
   0.004467,  0.027789,  0.025642,  0.012571,
   0.001927, -0.001571, -0.000753,  0.000000};
***/

static Word16 Interpol_4(                  /* (o)  : interpolated value  */
     const Word16 * x,                           /* (i)  : input vector        */
     int frac                           /* (i)  : fraction (-4..+3)   */
)
{
    Word32 L_sum;
    const Word16 *pInter;

    if (frac < 0)
    {
        frac += UP_SAMP;
        x--;
    }

    L_sum = 0x2000;
    pInter = inter4_1 - frac;
    L_sum += x[0 - L_INTERPOL1 + 1] * pInter[1 * UP_SAMP - 1];
    L_sum += x[1 - L_INTERPOL1 + 1] * pInter[2 * UP_SAMP - 1];
    L_sum += x[2 - L_INTERPOL1 + 1] * pInter[3 * UP_SAMP - 1];
    L_sum += x[3 - L_INTERPOL1 + 1] * pInter[4 * UP_SAMP - 1];
    L_sum += x[4 - L_INTERPOL1 + 1] * pInter[5 * UP_SAMP - 1];
    L_sum += x[5 - L_INTERPOL1 + 1] * pInter[6 * UP_SAMP - 1];
    L_sum += x[6 - L_INTERPOL1 + 1] * pInter[7 * UP_SAMP - 1];
    L_sum += x[7 - L_INTERPOL1 + 1] * pInter[8 * UP_SAMP - 1];

    return (Word16)(L_sum >> 14);
}


Word16 Pitch_fr4(                          /* (o)     : pitch period.                         */
     const Word16 exc[],                         /* (i)     : excitation buffer                     */
     const Word16 xn[],                          /* (i)     : target vector                         */
     const Word16 h[],                           /* (i) Q15 : impulse response of synth/wgt filters */
     Word16 t0_min,                        /* (i)     : minimum value in the searched range.  */
     Word16 t0_max,                        /* (i)     : maximum value in the searched range.  */
     Word16 * pit_frac,                    /* (o)     : chosen fraction (0, 1, 2 or 3).       */
     Word16 i_subfr,                       /* (i)     : indicator for first subframe.         */
     Word16 t0_fr2,                        /* (i)     : minimum value for resolution 1/2      */
     Word16 t0_fr1                         /* (i)     : minimum value for resolution 1        */
)
{
    int i, step;
    int t_min, t_max;
    Word16 max, t0, fraction, temp;
    Word16 *corr;
    Word16 corr_v[40];                     /* Total length = t0_max-t0_min+1+2*L_inter */

    /* Find interval to compute normalized correlation */

    t_min = t0_min - L_INTERPOL1;
    t_max = t0_max + L_INTERPOL1;

    corr = &corr_v[-t_min];

    /* Compute normalized correlation between target and filtered excitation */
    Norm_Corr(exc, xn, h, t_min, t_max, corr);

    /* Find integer pitch */
    max = corr[t0_min];

    t0 = t0_min;
    i = t0_min + 1;
    do {
        if(corr[i] >= max)
        {
            max = corr[i];
            t0 = i;
        }
    }while(++i <= t0_max);

    /* If first subframe and t0 >= t0_fr1, do not search fractionnal pitch */
    if ((i_subfr == 0)  &&  t0 >= t0_fr1)
    {
        *pit_frac = 0;
        return t0;
    }

    /*------------------------------------------------------------------*
     * Search fractionnal pitch with 1/4 subsample resolution.          *
     * Test the fractions around t0 and choose the one which maximizes  *
     * the interpolated normalized correlation.                         *
     *------------------------------------------------------------------*/
    step = 1;
                                  /* 1/4 subsample resolution */
    fraction = -3;

    if (((i_subfr == 0) &&  t0 >= t0_fr2) ||  t0_fr2 == PIT_MIN_G7222)
    {
        step = 2;
                                  /* 1/2 subsample resolution */
        fraction = -2;
    }

    if (t0 == t0_min)
    {
        fraction = 0;
    }
    corr += t0;
    max = Interpol_4(corr, fraction);

    i = fraction + step;
    do {
        temp = Interpol_4(corr, i);
        if (temp > max)
        {
            max = temp;
            fraction = i;
        }
        i += step;
    }while(i <= 3);

    /* limit the fraction value in the interval [0,1,2,3] */
    if (fraction < 0)
    {
        fraction += UP_SAMP;
        --t0;
    }
    *pit_frac = fraction;
    return t0;
}
