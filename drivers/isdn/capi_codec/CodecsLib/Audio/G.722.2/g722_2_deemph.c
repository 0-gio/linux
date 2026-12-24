/*-------------------------------------------------------------------*
 *                         DEEMPH.C									 *
 *-------------------------------------------------------------------*
 * Deemphasis: filtering through 1/(1-mu z^-1)				         *
 *																	 *
 * Deemph2   --> signal is divided by 2.							 *
 * Deemph_32 --> for 32 bits signal.								 *
 *-------------------------------------------------------------------*/

#include "typedef.h"
#include "basop.h"
#include "g722_2_math_op.h"
#include "g722_2_cnst.h"


void Deemph2(
     Word16 x[],                           /* (i/o)   : input signal overwritten by the output */
     Word16 L,                             /* (i)     : vector size                            */
     Word16 * mem                          /* (i/o)   : memory (y[-1])                         */
)
{
    int i;
    for (i = 0; i < L; i++)
    {
        /* saturation can occur in L_mac() */
        const Word32 L_tmp = L_add(L_mult(x[i], 16384), (TILT_FAC * *mem) << 1);
        *mem = x[i] = round(L_tmp);                   
    }
}


void Deemph_32(
     const Word16 x_hi[],                  /* (i)     : input signal (bit31..16) */
     const Word16 x_lo[],                  /* (i)     : input signal (bit15..4)  */
     Word16 y[],                           /* (o)     : output signal (x16)      */
     Word16 * mem                          /* (i/o)   : memory (y[-1])                         */
)
{
    int i;
    for (i = 0; i < L_SUBFR_G7222; i++)
    {
        Word32 L_tmp;
        L_tmp = L_shl((x_hi[i] << 16) + (x_lo[i] << 4), 3);
        L_tmp = L_add(L_tmp, (*mem * (PREEMPH_FAC >> 1)) << 1);
        L_tmp = L_shl(L_tmp, 1);           /* saturation can occur here */
        *mem = y[i] = round(L_tmp);               
    }
}
