/* wprintf support function */
#include "xwstdio.h"
_STD_BEGIN

void *_WProut(void *arg, const wchar_t *buf, size_t n)
	{	/* write to wide stdout */
	for (; 0 < n; --n, ++buf)
		if (putwchar(*buf) == WEOF)
			return (0);
	return (arg);
	}

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
