/*-------------------------------------------------------------------*
 *                         HP6K.C									 *
 *-------------------------------------------------------------------*
 * 15th order band pass 6kHz to 7kHz FIR filter.                     *
 *                                                                   *
 * frequency:  4kHz   5kHz  5.5kHz  6kHz  6.5kHz 7kHz  7.5kHz  8kHz  *
 * dB loss:   -60dB  -45dB  -13dB   -3dB   0dB   -3dB  -13dB  -45dB  *
 *-------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "g722_2_acelp.h"

#include "g722_2_cnst.h"

#define L_FIR 31

/* filter coefficients (gain=4.0) */

static const Word16 fir_6k_7k[L_FIR] =
{
    -32, 47, 32, -27, -369,
    1122, -1421, 0, 3798, -8880,
    12349, -10984, 3548, 7766, -18001,
    22118, -18001, 7766, 3548, -10984,
    12349, -8880, 3798, 0, -1421,
    1122, -369, -27, 32, 47,
    -32
};


void Filt_6k_7k(
     Word16 signal[],                      /* i/o:  signal                  */
     Word16 mem[]                          /* in/out: memory (size=30)        */
)
{
    int i;
    Word16 x[L_SUBFR16k + (L_FIR - 1)];

    memcpy( x, mem, ( L_FIR - 1) * sizeof(Word16));

    for (i = 0; i < L_SUBFR16k; i++) 
        x[i + L_FIR - 1] = signal[i] >> 2;     /* gain of filter = 4 */

    for (i = 0; i < L_SUBFR16k; i++)
    {
        Word32 L_tmp = 0x00004000L;
        int j;
        const Word16 *px = x + i;
        for (j = 0; j < L_FIR; j++)
            L_tmp += px[j] * fir_6k_7k[j];
        signal[i] = (__int16)(L_tmp >> 15);
    }

    memcpy( mem, x + L_SUBFR16k, ( L_FIR - 1) * sizeof(Word16));
}
