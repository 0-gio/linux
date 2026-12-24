/* vwprintf function */
#include "xwstdio.h"
_STD_BEGIN

int (vwprintf)(const wchar_t *fmt, va_list ap)
	{	/* print formatted to wide stdout from arg list */
        return _WPrintf(&_WProut, (void *)1, fmt, &ap);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
