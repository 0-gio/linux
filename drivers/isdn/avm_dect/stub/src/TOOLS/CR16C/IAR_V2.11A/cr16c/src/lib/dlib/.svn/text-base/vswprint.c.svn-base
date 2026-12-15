/* vswprintf function */
#include "xwstdio.h"
_STD_BEGIN

int (vswprintf)(wchar_t *s, size_t max,
	const wchar_t *fmt, va_list ap)
	{	/* print formatted to wide string from arg list */
	int ans = 0;
	_WSPftArgs x;

	x.s = s;
	x.max = max;
	ans = _WPrintf(&_WSProut, &x, fmt, &ap);
	if (0 <= ans)
		s[ans] = L'\0';
	return (ans);
	}

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
