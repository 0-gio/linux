/* swscanf function */
#include "xwstdio.h"
_STD_BEGIN

int (swscanf)(const wchar_t *buf, const wchar_t *fmt, ...)
	{	/* read formatted from wide string */
	int ans;
	va_list ap;

	va_start(ap, fmt);
	ans = _WScanf(&_WSScin, (void **)&buf, fmt, &ap);
	va_end(ap);
	return (ans);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
