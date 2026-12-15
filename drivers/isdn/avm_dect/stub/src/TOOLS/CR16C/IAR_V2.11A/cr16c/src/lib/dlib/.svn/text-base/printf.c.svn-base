/* printf function */
#include "xstdio.h"
_STD_BEGIN

/* IAR, the true prout has been moved to another file. */

int (printf)(const char *fmt, ...)
	{	/* print formatted to stdout */
	int ans;
	va_list ap;

	va_start(ap, fmt);
	ans = _Printf(&_Prout, (void *)1, fmt, &ap);
	va_end(ap);
	return (ans);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
