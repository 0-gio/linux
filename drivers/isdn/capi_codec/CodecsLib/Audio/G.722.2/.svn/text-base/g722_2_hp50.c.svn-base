/*-----------------------------------------------------------------------*
 *                         HP50.C										 *
 *-----------------------------------------------------------------------*
 * 2nd order high pass filter with cut off frequency at 31 Hz.           *
 * Designed with cheby2 function in MATLAB.                              *
 * Optimized for fixed-point to get the following frequency response:    *
 *                                                                       *
 *  frequency:     0Hz    14Hz  24Hz   31Hz   37Hz   41Hz   47Hz         *
 *  dB loss:     -infdB  -15dB  -6dB   -3dB  -1.5dB  -1dB  -0.5dB        *
 *                                                                       *
 * Algorithm:                                                            *
 *                                                                       *
 *  y[i] = b[0]*x[i] + b[1]*x[i-1] + b[2]*x[i-2]                         *
 *                   + a[1]*y[i-1] + a[2]*y[i-2];                        *
 *                                                                       *
 *  Word16 b[3] = {4053, -8106, 4053};       in Q12                     *
 *  Word16 a[3] = {8192, 16211, -8021};       in Q12                     *
 *                                                                       *
 *  float -->   b[3] = {0.989501953, -1.979003906,  0.989501953};        *
 *              a[3] = {1.000000000,  1.978881836, -0.979125977};        *
 *-----------------------------------------------------------------------*/

#include <memory.h>

#include "typedef.h"
#include "basop.h"
#include "oper_32b.h"
#include "g722_2_cnst.h"
#include "g722_2_acelp.h"


/* Initialization of static values */

void HP50_12k8(
     Word16 signal[],                      /* input/output signal */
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
        L_tmp += mem[3] * 16211;
        L_tmp += mem[1] * -8021;
        L_tmp >>= 14;
        L_tmp <<= 2;    /* coeff Q12 --> Q14 */
        L_tmp += ((mem[2] * 16211) + (mem[0] * -8021) +
                  (mem[4] * -8106) + ((signal[i] + mem[5]) * 4053)) << 3;

        mem[5] = mem[4];                           
        mem[4] = signal[i];                    
        mem[0] = mem[2];                     
        mem[1] = mem[3];                     
        L_Extract(L_tmp, &mem[2], &mem[3]);

        L_tmp = L_shl(L_tmp, 1);           /* coeff Q14 --> Q15 with saturation */
        signal[i] = round(L_tmp);          
    }
}
