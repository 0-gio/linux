/*-------------------------------------------------------------------*
 *                         SYN_FILT.C								 *
 *-------------------------------------------------------------------*
 * Do the synthesis filtering 1/A(z).							     *
 *-------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "g722_2_math_op.h"

#include "g722_2_cnst.h"
#include "g722_2_acelp.h"


void g722_2_Syn_filt(
     const Word16 a[],                           /* (i) Q12 : a[m+1] prediction coefficients           */
     Word16 m,                             /* (i)     : order of LP filter                       */
     const Word16 x[],                           /* (i)     : input signal                             */
     Word16 y[],                           /* (o)     : output signal                            */
     Word16 lg,                            /* (i)     : size of filtering                        */
     Word16 mem[],                         /* (i/o)   : memory associated with this filtering.   */
     Word16 update                         /* (i)     : 0=no update, 1=update of memory.         */
)
{
    int i;
    Word16 y_buf[L_SUBFR16k + M16k], a0, s;
    Word16 *yy;

    /* copy initial filter states into synthesis buffer */
    memcpy(y_buf, mem, m * sizeof mem[0]);
    yy = &y_buf[m];

    s = norm_s(a[0]) + 2;
    a0 = a[0] >> 1;                     /* input / 2 */

    /* Do the filtering. */
    for (i = 0; i < lg; i++)
    {
        Word32 L_tmp = x[i] * a0;
        const Word16 *p1 = a, *p2 = yy;
        int j;
        for (j = 0; j < m/2; j++) {
            L_tmp -= p1[1] * *--p2;
            L_tmp -= p1[2] * *--p2;
            p1 += 2;
        }

        y[i] = *yy++ = round(L_shl(L_tmp, s));
    }

    /* Update memory if required */
    if (update)
        memcpy(mem, y_buf + lg, m * sizeof mem[0]);
}

void Syn_filt_32(
     const Word16 a[],                     /* (i) Q12 : a[m+1] prediction coefficients */
     const Word16 exc[],                   /* (i) Qnew: excitation (exc[i] >> Qnew)    */
     Word16 Qnew,                          /* (i)     : exc scaling = 0(min) to 8(max) */
     Word16 sig_hi[],                      /* (o) /16 : synthesis high                 */
     Word16 sig_lo[]                       /* (o) /16 : synthesis low                  */
)
{
    int i;
    Word16 a0, s;

    s = norm_s(a[0]) - 2;
    a0 = a[0] >> (Qnew + 4);          /* input / 16 and >>Qnew */

    /* Do the filtering. */
    for (i = 0; i < L_SUBFR_G7222; i++)
    {
        int j;
        Word32 L_tmp = 0, tmp2 = exc[i] * a0;
        const Word16 *pa = a, *pl = sig_lo + i, *ph = sig_hi + i;
        for (j = 0; j < M_G7222; j++) {
            L_tmp -= *--pl * *++pa;
            tmp2 -= *--ph * *pa;
        }

        L_tmp = (L_tmp >> 12) + tmp2;

        /* sig_hi = bit16 to bit31 of synthesis */
        sig_hi[i] = (Word16)(L_tmp >> 12);

        /* sig_lo = bit4 to bit15 of synthesis */
        sig_lo[i] = (Word16)(L_tmp & 0xfff);
    }
}
