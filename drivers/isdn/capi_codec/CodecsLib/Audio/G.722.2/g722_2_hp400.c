/*-----------------------------------------------------------------------*
 *                         HP400.C										 *
 *-----------------------------------------------------------------------*
 * 2nd order high pass filter with cut off frequency at 400 Hz.          *
 * Designed with cheby2 function in MATLAB.                              *
 * Optimized for fixed-point to get the following frequency response:    *
 *                                                                       *
 *  frequency:     0Hz   100Hz  200Hz  300Hz  400Hz  630Hz  1.5kHz  3kHz *
 *  dB loss:     -infdB  -30dB  -20dB  -10dB  -3dB   +6dB    +1dB    0dB *
 *                                                                       *
 * Algorithm:                                                            *
 *                                                                       *
 *  y[i] = b[0]*x[i] + b[1]*x[i-1] + b[2]*x[i-2]                         *
 *                   + a[1]*y[i-1] + a[2]*y[i-2];                        *
 *                                                                       *
 *  Word16 b[3] = {3660, -7320,  3660};       in Q12                     *
 *  Word16 a[3] = {4096,  7320, -3540};       in Q12                     *
 *                                                                       *
 *  float -->   b[3] = {0.893554687, -1.787109375,  0.893554687};        *
 *              a[3] = {1.000000000,  1.787109375, -0.864257812};        *
 *-----------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"
#include "g722_2_acelp.h"


void HP400_12k8(
     Word16 signal[],                      /* input signal / output is divided by 16 */
     Word16 lg,                            /* lenght of signal    */
     Word16 mem[]                          /* filter memory [6]   */
)
{
    Word16 i;
    for (i = 0; i < lg; i++)
    {
        Word32 L_tmp;

        /* y[i] = b[0]*x[i] + b[1]*x[i-1] + b140[2]*x[i-2]  */
        /* + a[1]*y[i-1] + a[2] * y[i-2];  */
        L_tmp = 0x2000;                    /* rounding to maximise precision */
        L_tmp += 29280 * mem[3];
        L_tmp += mem[1] * -14160;
        L_tmp >>= 14;
        L_tmp <<= 1;           /* coeff Q12 --> Q13 */
        L_tmp += ((29280 * mem[2]) + (mem[0] * -14160) +
                  (mem[4] * -1830) + ((signal[i] + mem[5]) * 915)) << 2;

        mem[5] = mem[4];                           
        mem[4] = signal[i];                    
        mem[0] = mem[2];                     
        mem[1] = mem[3];                     
        L_Extract(L_tmp, &mem[2], &mem[3]);

        /* signal is divided by 16 to avoid overflow in energy computation */
        signal[i] = round(L_tmp);          
    }
}
