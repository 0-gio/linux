/* wcrtomb function */
#include <limits.h>
#include "xtls.h"
#include "xwchar.h"
_STD_BEGIN

_TLS_DATA_DEF(static, mbstate_t, _Wcrtomb_mbst, {0});

size_t (wcrtomb)(char *s, wchar_t wchar, mbstate_t *pst)
	{	/* translate wchar_t to multibyte, restartably */
	char buf[MB_LEN_MAX];

	if (pst == 0)
		pst = _TLS_DATA_PTR(mbstate_t, _Wcrtomb_mbst);
	return (s != 0 ? _Wctomb(s, wchar, pst) : _Wctomb(buf, L'0', pst));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
