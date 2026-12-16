/* strftime function */
#include "xmtloc.h"
#include "xtime.h"
#include "xtinfo.h"
_STD_BEGIN

size_t (strftime)(char *s, size_t n, const char *fmt,
	const struct tm *t)
	{	/* format time to string */
	return (_CStrftime(s, n, fmt, t, _Getptimes()));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
