/*------------------------------------------------------------------------*
 *                         CONVOLVE.C                                     *
 *------------------------------------------------------------------------*
 * Perform the convolution between two vectors x[] and h[] and            *
 * write the result in the vector y[].                                    *
 * All vectors are of length L.                                           *
 *------------------------------------------------------------------------*/

#include "typedef.h"
#include "basop.h"
#include "g722_2_acelp.h"

void Convolve(
     const Word16 x[],                     /* (i)        : input vector                           */
     const Word16 h[],                     /* (i) Q15    : impulse response                       */
     Word16 y[]                            /* (o) 12 bits: output vector                          */
)
{
    int i, n;
    Word32 L_sum;

    for (n = 0; n < 64; n++)
    {
        const Word16 *ph = h + n;
        L_sum = 0x00004000L;
        for (i = 0; i <= n; i++)
            L_sum += x[i] * *ph--;

        y[n] = (__int16)(L_sum >> 15);
    }
}
