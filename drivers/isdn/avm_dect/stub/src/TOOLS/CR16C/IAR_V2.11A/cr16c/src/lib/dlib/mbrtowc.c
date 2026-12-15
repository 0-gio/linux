/* mbrtowc function */
#include "xtls.h"
#include "xwchar.h"
_STD_BEGIN

_TLS_DATA_DEF(static, mbstate_t, _Mbrtowc_mbst, {0});

size_t (mbrtowc)(wchar_t *pwc, const char *s, size_t n,
	mbstate_t *pst)
	{	/*	translate multibyte to wchar_t, restartably */
	if (pst == 0)
		pst = _TLS_DATA_PTR(mbstate_t, _Mbrtowc_mbst);

	return (s != 0 ? _Mbtowc(pwc, s, n, pst) : _Mbtowc(0, "", n, pst));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
