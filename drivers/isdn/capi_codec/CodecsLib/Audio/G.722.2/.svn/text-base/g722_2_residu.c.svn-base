/*-----------------------------------------------------------------------*
 *                         RESIDU.C										 *
 *-----------------------------------------------------------------------*
 * Compute the LPC residual by filtering the input speech through A(z)   *
 *-----------------------------------------------------------------------*/

#include "typedef.h"
#include "basop.h"
#include "g722_2_acelp.h"

void g722_2_Residu(
    const Word16 * restrict a,            /* (i) Q12 : prediction coefficients                     */
    const Word16 * restrict x,            /* (i)     : speech (values x[-m..-1] are needed         */
    Word16 * restrict y,                  /* (o)     : residual signal                             */
    Word16 lg                             /* (i)     : size of filtering                           */
)
{
    int i;
    for (i = 0; i < lg; i++)
    {
        Word32 s = 0x0400;
        const Word16 *p1 = a, *p2 = x + i;
        int j;
        for (j = 0; j <= 16; j++)
            s += *p1++ * *p2--;
        y[i] = sature(s >> 11);
    }
}
