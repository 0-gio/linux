/* xxfrexp.h -- common frexp[fl] functionality */
#include "xmath.h"
_STD_BEGIN

FTYPE (HFFUN(frexp))(FTYPE x, int *pexp)
	{	/* compute frexp(x, &i) */
	short binexp;

	FNAME(Dunscale)(&binexp, _D_PTRCAST &x);
	*pexp = binexp;
	return (x);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
