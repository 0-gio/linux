/* difftime function */
#include "xtime.h"
_STD_BEGIN

double (difftime)(time_t t1, time_t t0)
	{	/* compute difference in times */
	t0 -= _TBIAS, t1 -= _TBIAS;
	return (t0 <= t1 ? (double)(t1 - t0) : -(double)(t0 - t1));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
