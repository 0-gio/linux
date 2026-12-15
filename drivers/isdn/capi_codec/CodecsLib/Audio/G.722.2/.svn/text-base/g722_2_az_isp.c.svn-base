/*-----------------------------------------------------------------------*
 *                         Az_isp.C                                      *
 *-----------------------------------------------------------------------*
 * Compute the ISPs from  the LPC coefficients  (order=M_G7222)                *
 *-----------------------------------------------------------------------*
 *                                                                       *
 * The ISPs are the roots of the two polynomials F1(z) and F2(z)         *
 * defined as                                                            *
 *               F1(z) = A(z) + z^-m A(z^-1)                             *
 *  and          F2(z) = A(z) - z^-m A(z^-1)                             *
 *                                                                       *
 * For a even order m=2n, F1(z) has M_G7222/2 conjugate roots on the unit      *
 * circle and F2(z) has M_G7222/2-1 conjugate roots on the unit circle in      *
 * addition to two roots at 0 and pi.                                    *
 *                                                                       *
 * For a 16th order LP analysis, F1(z) and F2(z) can be written as       *
 *                                                                       *
 *   F1(z) = (1 + a[M_G7222])   PRODUCT  (1 - 2 cos(w_i) z^-1 + z^-2 )         *
 *                        i=0,2,4,6,8,10,12,14                           *
 *                                                                       *
 *   F2(z) = (1 - a[M_G7222]) (1 - z^-2) PRODUCT (1 - 2 cos(w_i) z^-1 + z^-2 ) *
 *                                 i=1,3,5,7,9,11,13                     *
 *                                                                       *
 * The ISPs are the M_G7222-1 frequencies w_i, i=0...M_G7222-2 plus the last         *
 * predictor coefficient a[M_G7222].                                           *
 *-----------------------------------------------------------------------*/

#include <stdio.h>
#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"


#include "g722_2_grid100.tab"
#include "g722_2_cnst.h"

#define NC  (M_G7222/2)

/*--------------------------------------------------------------*
 * function  Chebps2:                                           *
 *           ~~~~~~~                                            *
 *    Evaluates the Chebishev polynomial series                 *
 *--------------------------------------------------------------*
 *                                                              *
 *  The polynomial order is                                     *
 *     n = M_G7222/2   (M_G7222 is the prediction order)                    *
 *  The polynomial is given by                                  *
 *    C(x) = f(0)T_n(x) + f(1)T_n-1(x) + ... +f(n-1)T_1(x) + f(n)/2 *
 * Arguments:                                                   *
 *  x:     input value of evaluation; x = cos(frequency) in Q15 *
 *  f[]:   coefficients of the pol.                      in Q11 *
 *  n:     order of the pol.                                    *
 *                                                              *
 * The value of C(x) is returned. (Satured to +-1.99 in Q14)    *
 *                                                              *
 *--------------------------------------------------------------*/

static Word16 Chebps2(Word16 x, Word16 f[], int n)
{
    int i;
    Word16 h, l;
    Word32 t0, b0, b1, b2;

    /* Note: All computation are done in Q24. */

    b2 = f[0] * 8192;                      /* b2 = f[0] in Q24 DPF */

    L_Extract(b2, &h, &l);
    t0 = Mpy_32_16(h, l, x);               /* t0 = 2.0*x*b2        */
    b1 = L_add(L_shl(t0, 1), f[1] * 8192); /* + f[1] in Q24        */

    for (i = 2; i < n; i++)
    {
        L_Extract(b1, &h, &l);
        t0 = Mpy_32_16(h, l, x);           /* t0 = 2.0*x*b1              */

        L_Extract(b2, &h, &l);
        t0 = L_add(t0, h * -32768);
        t0 = L_add(t0, f[i] * 4096);
        t0 = L_shl(t0, 1);
        b0 = L_sub(t0, l * 2);             /* t0 = 2.0*x*b1 - b2 + f[i]; */

        b2 = b1;                           /* b2 = b1; */
        b1 = b0;                           /* b1 = b0; */
    }

    L_Extract(b1, &h, &l);
    t0 = Mpy_32_16(h, l, x);               /* t0 = x*b1;              */
    L_Extract(b2, &h, &l);
    t0 = L_mac(t0, h, (Word16)-32768);     /* t0 = x*b1 - b2          */
    t0 = L_sub(t0, l * 2);
    t0 = L_add(t0, f[n] * 4096);           /* t0 = x*b1 - b2 + f[i]/2 */

    t0 >>= 10;
    if(likely(t0 <= 0x7fff))
        if(likely(t0 > -32768))
            return (Word16)t0;
        else
            return -32767;
    else
        return MAX_16;
}

void Az_isp(
     Word16 a[],                           /* (i) Q12 : predictor coefficients                 */
     Word16 isp[],                         /* (o) Q15 : Immittance spectral pairs              */
     Word16 old_isp[]                      /* (i)     : old isp[] (in case not found M_G7222 roots)  */
)
{
    int i, j, nf, ip, order;
    Word16 xlow, ylow;
    Word16 f[2][NC + 1];

    /*-------------------------------------------------------------*
     * find the sum and diff polynomials F1(z) and F2(z)           *
     *      F1(z) = [A(z) + z^M_G7222 A(z^-1)]                           *
     *      F2(z) = [A(z) - z^M_G7222 A(z^-1)]/(1-z^-2)                  *
     *                                                             *
     * for (i=0; i<NC; i++)                                        *
     * {                                                           *
     *   f1[i] = a[i] + a[M_G7222-i];                                    *
     *   f2[i] = a[i] - a[M_G7222-i];                                    *
     * }                                                           *
     * f1[NC] = 2.0*a[NC];                                         *
     *                                                             *
     * for (i=2; i<NC; i++)            Divide by (1-z^-2)          *
     *   f2[i] += f2[i-2];                                         *
     *-------------------------------------------------------------*/

    for (i = 0; i < NC; i++)
    {
        f[0][i] = ((a[i] + a[M_G7222 - i]) + 1)>>1;        /* =(a[i]+a[M_G7222-i])/2 */
        f[1][i] = ((a[i] - a[M_G7222 - i]) + 1)>>1;        /* =(a[i]-a[M_G7222-i])/2 */
    }
    f[0][NC] = a[NC];

    for (i = 2; i < NC; i++)               /* Divide by (1-z^-2) */
        f[1][i] = add(f[1][i], f[1][i - 2]);

    /*---------------------------------------------------------------------*
     * Find the ISPs (roots of F1(z) and F2(z) ) using the                 *
     * Chebyshev polynomial evaluation.                                    *
     * The roots of F1(z) and F2(z) are alternatively searched.            *
     * We start by finding the first root of F1(z) then we switch          *
     * to F2(z) then back to F1(z) and so on until all roots are found.    *
     *                                                                     *
     *  - Evaluate Chebyshev pol. at grid points and check for sign change.*
     *  - If sign change track the root by subdividing the interval        *
     *    2 times and ckecking sign change.                                *
     *---------------------------------------------------------------------*/

    nf = 0;                                  /* number of found frequencies */
    ip = 0;                                  /* indicator for f1 or f2      */

    order = NC;

    xlow = grid[0];
    ylow = Chebps2(xlow, f[ip], order);

    for(j = 1; j <= GRID_POINTS; ++j) {
        Word16 xhigh, yhigh;
        xhigh = xlow;
        yhigh = ylow;
        xlow = grid[j];
        ylow = Chebps2(xlow, f[ip], order);

        if (yhigh * ylow <= 0)
        {
            Word16 y;

            /* divide 2 times the interval */
            for (i = 0; i < 2; i++)
            {
                Word16 xmid = (xlow >> 1) + (xhigh >> 1);        /* xmid = (xlow + xhigh)/2 */
                Word16 ymid = Chebps2(xmid, f[ip], order);
                if (ymid * ylow <= 0)
                {
                    yhigh = ymid;
                    xhigh = xmid;
                } else
                {
                    ylow = ymid;
                    xlow = xmid;
                }
            }

            /*-------------------------------------------------------------*
             * Linear interpolation                                        *
             *    xint = xlow - ylow*(xhigh-xlow)/(yhigh-ylow);            *
             *-------------------------------------------------------------*/
            y = yhigh - ylow;
            if (y != 0)
            {
                int exp;
                Word16 sign = y;
                y = abs_s(y);
                exp = norm_s(y);
                y = div_s((Word16) 16383, y << exp);
                y = (Word16)(((xhigh - xlow) * y) >> (19 - exp));         /* y= (xhigh-xlow)/(yhigh-ylow) in Q11 */
                if (sign < 0)
                    y = -y;
                xlow -= (ylow * y) >> 10;        /* xint = xlow - ylow*y */
            }

            isp[nf++] = xlow;
            if(nf == M_G7222 - 1) {
                isp[M_G7222 - 1] = shl(a[M_G7222], 3);           /* From Q12 to Q15 with saturation */
                return;
            }

            ip = 1 - ip;
            order = NC - ip;
            ylow = Chebps2(xlow, f[ip], order);
        }
    }

    /* No M_G7222-1 roots found */
    memcpy(isp, old_isp, M_G7222 * sizeof isp[0]);
}
