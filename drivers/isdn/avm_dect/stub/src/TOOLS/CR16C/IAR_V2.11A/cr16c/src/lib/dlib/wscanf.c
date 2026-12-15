/* wscanf function */
#include "xwstdio.h"
_STD_BEGIN

int (wscanf)(const wchar_t *fmt, ...)
	{	/* read formatted from wide stdin */
	int ans;
	va_list ap;

	va_start(ap, fmt);
	ans = _WScanf(&_WScin, 0, fmt, &ap);
	va_end(ap);
	return (ans);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
