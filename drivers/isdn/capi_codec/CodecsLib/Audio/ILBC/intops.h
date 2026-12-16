#ifndef INTOPS_H_INCLUDED 
#define INTOPS_H_INCLUDED

#include "basop.h"

//int qabs( int q );
//int mul_q31_q15( int q31, int q15 );
//void i_CLIP_16(int *po);
//Word32 I_SQRT(Word32 L_x);

extern inline int mul_q31_q15( int q31, int q15 ) 
{
    return (int)(((__int64)q31 * q15) >> 16);
}

extern inline int i_CLIP_16(int po) {
		if (po>46000)
			return 46000;
		else if (po<-46000)
			 return -46000;
		else
			return po;
}

extern int const SHLIB_LOCAL_SYMBOL i_tabsqr[];


#if 1
static inline Word32 I_SQRT(   /* (o) Q30 : output value   (range: 0<=val<1)           */
  Word32 L_x       /* (i) Q0  : input value    (range: 0<=val<=7fffffff)   */
)
{
	int exp;
	Word32 i, a;
//	int vgl;
		
	if (L_x<=0) return 0;
	
//	vgl=(Word32)sqrt((float)L_x);
	exp = norm_l_p(L_x);
	L_x <<= exp;               /* L_x is normalize */

    if(exp & 1)  /* If exponant odd -> shift right */
        L_x >>= 1;

    exp = ((exp) >> 1);

	i   = (L_x >> 25) - 16;             /* Extract b25-b31 */
	a   = (L_x >> 10) & 0x7fff;         /* Extract b10-b24 */

//  return ((tabsqr[i] << 15) - (tabsqr[i] - tabsqr[i+1]) * a) >> exp;

	return (i_tabsqr[i] + (((i_tabsqr[i+1] - i_tabsqr[i]) * a )>> 15)) >> exp;

//	return ((i_tabsqr[i] >> exp));
}
#endif
#endif
