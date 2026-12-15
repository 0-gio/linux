/* mbrlen function */
#include "xtls.h"
#include "xwchar.h"
_STD_BEGIN

_TLS_DATA_DEF(static, mbstate_t, _Mbrlen_mbst, {0});

size_t (mbrlen)(const char *s, size_t n,
	mbstate_t *pst)
	{	/*	determine next multibyte code, restartably */
	return (_Mbtowc(0, s, n, pst ? pst : _TLS_DATA_PTR(mbstate_t, 
                                                           _Mbrlen_mbst)));
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
