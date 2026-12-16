/* asctime function */
#include "xtime.h"
#include "xtls.h"
_STD_BEGIN

#define _ASCTIME_TBUF_SIZE	sizeof("Day Mon dd hh:mm:ss yyyy\n")

_TLS_ARR_DEF(static, char, _Asctime_tbuf, _ASCTIME_TBUF_SIZE);

extern const _Tinfo _LocaleC_Tinfo;

char *(asctime)(const struct tm *t)
	{	/* format time as "Day Mon dd hh:mm:ss yyyy\n" */
	char *ptr = _TLS_ARR(char, _Asctime_tbuf);

        extern _Tinfo _LocaleC_Tinfo;
	_CStrftime(ptr, _ASCTIME_TBUF_SIZE, "%c\n", t, &_LocaleC_Tinfo);
	return (ptr);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
