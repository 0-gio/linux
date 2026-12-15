/* sscanf function */
#include "xstdio.h"
_STD_BEGIN

int (sscanf)(const char *buf, const char *fmt, ...)
	{	/* read formatted from string */
	int ans;
	va_list ap;

	va_start(ap, fmt);
	ans = _Scanf(&_SScin, (void **)&buf, fmt, &ap);
	va_end(ap);
	return (ans);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
