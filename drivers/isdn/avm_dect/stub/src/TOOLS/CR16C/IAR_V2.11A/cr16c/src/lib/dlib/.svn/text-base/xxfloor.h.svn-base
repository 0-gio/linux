/* xxfloor.h -- common floor[fl] functionality */
#include "xmath.h"
_STD_BEGIN

FTYPE (HFFUN(floor))(FTYPE x)
	{	/* compute floor(x) */
	FTYPE y = x;

	return (FNAME(Dint)(_D_PTRCAST &y, 0) < 0 && x < FLIT(0.0) ? y - FLIT(1.0) : y);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
