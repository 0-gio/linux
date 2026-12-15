/* vsprintf function */
#include <string.h>
#include "xstdio.h"
_STD_BEGIN

/* IAR, moved sprout to separate file. */

int (vsprintf)(char *s, const char *fmt, va_list ap)
	{	/* print formatted to string from arg list */
	int ans;
        _SProutInfo x;

        x.s = s;

        ans = _Printf(&_SProut, &x, fmt, &ap);
        *x.s = '\0';

	return ans < 0 ? ans : (x.s - s);
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
