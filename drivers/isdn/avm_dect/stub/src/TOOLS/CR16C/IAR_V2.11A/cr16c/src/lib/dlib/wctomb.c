/* wctomb function */
#include <stdlib.h>
#include "xtls.h"
#include "xwchar.h"
_STD_BEGIN

_TLS_DATA_DEF(static, mbstate_t, _Wctomb_mbst, {0});

		/* static data */
int (wctomb)(char *s, wchar_t wchar)
	{	/* translate wide character to multibyte string */
	return (_Wctomb(s, wchar, _TLS_DATA_PTR(mbstate_t, _Wctomb_mbst)));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
