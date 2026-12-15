/*-----------------------------------------------------------------------*
 *                         ISP_AZ.C										 *
 *-----------------------------------------------------------------------*
 * Compute the LPC coefficients from isp (order=M_G7222)						 *
 *-----------------------------------------------------------------------*/

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"

#include "g722_2_cnst.h"

#define NC16k (M16k/2)

/* local function */

/*-----------------------------------------------------------*
 * procedure Get_isp_pol:                                    *
 *           ~~~~~~~~~~~                                     *
 *   Find the polynomial F1(z) or F2(z) from the ISPs.       *
 * This is performed by expanding the product polynomials:   *
 *                                                           *
 * F1(z) =   product   ( 1 - 2 isp_i z^-1 + z^-2 )           *
 *         i=0,2,4,6,8                                       *
 * F2(z) =   product   ( 1 - 2 isp_i z^-1 + z^-2 )           *
 *         i=1,3,5,7                                         *
 *                                                           *
 * where isp_i are the ISPs in the cosine domain.            *
 *-----------------------------------------------------------*
 *                                                           *
 * Parameters:                                               *
 *  isp[]   : isp vector (cosine domaine)         in Q15     *
 *  f[]     : the coefficients of F1 or F2        in Q23     *
 *  n       : == NC for F1(z); == NC-1 for F2(z)             *
 *-----------------------------------------------------------*/

/*TODO: Get_isp_pol und Get_isp_pol_16kHz zusammenfassen*/
static void Get_isp_pol(const Word16 * isp, Word32 * f, Word16 n)
{
    Word16 i, j, hi, lo;
    Word32 t0;

    /* All computation in Q23 */

    f[0] = (4096 * 1024) << 1;               /* f[0] = 1.0;        in Q23  */
    f[1] = (isp[0] * -256) << 1;             /* f[1] = -2.0*isp[0] in Q23  */

    f += 2;                                  /* Advance f pointer          */
    isp += 2;                                /* Advance isp pointer        */

    for (i = 2; i <= n; i++)
    {
        *f = f[-2];                        

        for (j = 1; j < i; j++, f--)
        {
            L_Extract(f[-1], &hi, &lo);
            t0 = L_shl(Mpy_32_16(hi, lo, *isp), 1);  /* t0 = f[-1] * isp    */
            *f = L_sub(*f, t0);              /* *f -= t0            */
            *f = L_add(*f, f[-2]);           /* *f += f[-2]         */
        }
        *f = L_sub(*f, *isp * 512);        /* *f -= isp<<8        */
        f += i;                            /* Advance f pointer   */
        isp += 2;                          /* Advance isp pointer */
    }
}

static void Get_isp_pol_16kHz(const Word16 * isp, Word32 * f_, Word16 n)
{
    Word16 i, j, hi, lo;
    Word32 t0, *f = f_;

    /* All computation in Q23 */

    f[0] = (4096 * 256) << 1;                /* f[0] = 1.0;        in Q23  */
    f[1] = (isp[0] * -64) << 1;              /* f[1] = -2.0*isp[0] in Q23  */

    f += 2;                                  /* Advance f pointer          */
    isp += 2;                                /* Advance isp pointer        */

    for (i = 2; i <= n; i++)
    {
        *f = f[-2];                        

        for (j = 1; j < i; j++, f--)
        {
            L_Extract(f[-1], &hi, &lo);
            t0 = L_shl(Mpy_32_16(hi, lo, *isp), 1);  /* t0 = f[-1] * isp    */
            *f = L_sub(*f, t0);              /* *f -= t0            */
            *f = L_add(*f, f[-2]);           /* *f += f[-2]         */
        }
        *f = L_sub(*f, *isp * 128);        /* *f -= isp<<8        */
        f += i;                            /* Advance f pointer   */
        isp += 2;                          /* Advance isp pointer */
    }
    for (i = 0; i <= n; i++)
        f_[i] = L_shl(f_[i], 2);       
}

void Isp_Az(
     const Word16 isp[],                         /* (i) Q15 : Immittance spectral pairs            */
     Word16 a[],                           /* (o) Q12 : predictor coefficients (order = M_G7222)   */
     Word16 m,
     Word16 adaptive_scaling               /* (i) 0   : adaptive scaling disabled */
                                           /*     1   : adaptive scaling enabled  */
)
{
    Word16 i, j, hi, lo;
    Word32 f1[NC16k + 1], f2[NC16k];
    Word16 nc;
    Word32 t0;
    Word16 q, q_sug;
    Word32 tmax;

    nc = m >> 1;
    
    if (nc > 8) {
        Get_isp_pol_16kHz(&isp[0], f1, nc);
        Get_isp_pol_16kHz(&isp[1], f2, nc - 1);
    }
    else {
        Get_isp_pol(&isp[0], f1, nc);
        Get_isp_pol(&isp[1], f2, nc - 1);
    }

    /*-----------------------------------------------------*
     *  Multiply F2(z) by (1 - z^-2)                       *
     *-----------------------------------------------------*/

    for (i = nc - 1; i > 1; i--)
        f2[i] = L_sub(f2[i], f2[i - 2]);     /* f2[i] -= f2[i-2]; */

    /*----------------------------------------------------------*
     *  Scale F1(z) by (1+isp[m-1])  and  F2(z) by (1-isp[m-1]) *
     *----------------------------------------------------------*/

    for (i = 0; i < nc; i++)
    {
        /* f1[i] *= (1.0 + isp[M_G7222-1]); */

        L_Extract(f1[i], &hi, &lo);
        f1[i] = L_add(f1[i], Mpy_32_16(hi, lo, isp[m - 1]));

        /* f2[i] *= (1.0 - isp[M_G7222-1]); */

        L_Extract(f2[i], &hi, &lo);
        f2[i] = L_sub(f2[i], Mpy_32_16(hi, lo, isp[m - 1]));
    }

    /*-----------------------------------------------------*
     *  A(z) = (F1(z)+F2(z))/2                             *
     *  F1(z) is symmetric and F2(z) is antisymmetric      *
     *-----------------------------------------------------*/

    /* a[0] = 1.0; */
    a[0] = 4096;                           
    tmax = 1;                              
    for (i = 1, j = m - 1; i < nc; i++, j--)
    {
        /* a[i] = 0.5*(f1[i] + f2[i]); */
        t0 = L_add(f1[i], f2[i]);          /* f1[i] + f2[i]             */
        tmax |= L_abs(t0);                 
        a[i] = extract_l(L_shr_r(t0, 12)); /* from Q23 to Q12 and * 0.5 */

        /* a[j] = 0.5*(f1[i] - f2[i]); */
        t0 = L_sub(f1[i], f2[i]);          /* f1[i] - f2[i]             */
        tmax |= L_abs(t0);                 
        a[j] = extract_l(L_shr_r(t0, 12)); /* from Q23 to Q12 and * 0.5 */
    }

    /* rescale data if overflow has occured and reprocess the loop */
    if(adaptive_scaling)
       q = 4 - norm_l(tmax);        /* adaptive scaling enabled */
    else
       q = 0;                       /* adaptive scaling disabled */

    if (q > 0)
    {
      q_sug = q + 12;
      for (i = 1, j = m - 1; i < nc; i++, j--)
        {
          /* a[i] = 0.5*(f1[i] + f2[i]); */
          t0 = L_add(f1[i], f2[i]);          /* f1[i] + f2[i]             */
          a[i] = extract_l(L_shr_r(t0, q_sug)); /* from Q23 to Q12 and * 0.5 */

          /* a[j] = 0.5*(f1[i] - f2[i]); */
          t0 = L_sub(f1[i], f2[i]);          /* f1[i] - f2[i]             */
          a[j] = extract_l(L_shr_r(t0, q_sug)); /* from Q23 to Q12 and * 0.5 */
          
        }
      a[0] >>= q;
    }
    else
    {
      q_sug = 12;                          
      q     = 0;                           
    }

    /* a[NC] = 0.5*f1[NC]*(1.0 + isp[M_G7222-1]); */
    L_Extract(f1[nc], &hi, &lo);
    t0 = L_add(f1[nc], Mpy_32_16(hi, lo, isp[m - 1]));
    a[nc] = extract_l(L_shr_r(t0, q_sug));    /* from Q23 to Q12 and * 0.5 */

    /* a[m] = isp[m-1]; */
    a[m] = shr_r(isp[m - 1], q + 3);           /* from Q15 to Q12          */
}
