/* xxsqrt.h -- common sqrt[fl] functionality */
#include "xmath.h"
_STD_BEGIN

FTYPE (HFFUN(sqrt))(FTYPE x)
	{	/* compute x^(1/2) */
	short xexp;
	FTYPE y;

	switch (FNAME(Dunscale)(&xexp, _D_PTRCAST &x))
		{	/* test for special codes */
	case _NANCODE:
		return (x);
	case 0:
		return (FLIT(0.0));
	case _INFCODE:
		if (!FISNEG(x))
			return (x);	/* INF */
	default:	/* -INF or finite */
		if (FISNEG(x))
			{	/* sqrt undefined for reals */
			_Feraise(_FE_INVALID);
			return (FCONST(Nan));
			}
		if ((unsigned int)xexp & 1)
			x *= FLIT(2.0), --xexp;
		y = (FLIT(-0.09977) * x + FLIT(0.71035)) * x
			+ FLIT(0.38660);	/* 6 bits */
		y += x / y;
		y = FLIT(0.25) * y + x / y;	/* 27 bits */

 #if   FBITS <= 27
 #elif FBITS <= 56
		y = FLIT(0.5) * (y + x / y);	/* 56 bits */
 #elif FBITS <= 113
		y += x / y;
		y = FLIT(0.25) * y + x / y;	/* 113 bits */
 #else
  #error sqrt has insufficient precision
 #endif

		FNAME(Dscale)(_D_PTRCAST &y, xexp / 2);
		return (y);
		}
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
