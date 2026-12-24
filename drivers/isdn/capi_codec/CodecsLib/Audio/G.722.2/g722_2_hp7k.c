/*-------------------------------------------------------------------*
 *                         HP6K.C									 *
 *-------------------------------------------------------------------*
 * 15th order high pass 7kHz FIR filter.                             *
 *                                                                   *
 *-------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "g722_2_cnst.h"
#include "g722_2_acelp.h"



#define L_FIR 31

static const Word16 fir_7k[L_FIR] =
{
    -21, 47, -89, 146, -203,
    229, -177, 0, 335, -839,
    1485, -2211, 2931, -3542, 3953,
    28682, 3953, -3542, 2931, -2211,
    1485, -839, 335, 0, -177,
    229, -203, 146, -89, 47,
    -21
};

void Filt_7k(
     Word16 signal[],                      /* in/out:  signal                  */
     Word16 mem[]                          /* in/out: memory (size=30)        */
)
{
    int i;
    Word16 x[L_SUBFR16k + (L_FIR - 1)];

    memcpy(x, mem, (L_FIR - 1) * sizeof(Word16));
    memcpy(x + L_FIR - 1, signal, L_SUBFR16k * sizeof signal[0]);

    for (i = 0; i < L_SUBFR16k; i++)
    {
        Word32 L_tmp = 0x00004000L;
        int j;
        const Word16 *px = x + i;
        for (j = 0; j < L_FIR; j++)
            L_tmp += px[j] * fir_7k[j];
        signal[i] = (__int16)(L_tmp >> 15);
    }

    memcpy(mem, x + L_SUBFR16k, (L_FIR - 1) * sizeof(Word16));
}
