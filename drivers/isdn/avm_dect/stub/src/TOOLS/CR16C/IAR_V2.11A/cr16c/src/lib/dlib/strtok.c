/* strtok function */
#include <string.h>
#include "xtls.h"
_STD_BEGIN

typedef char *_Strtok_pchar_t;

_TLS_DATA_DEF(static, _Strtok_pchar_t, _Strtok_ssave, "");

char *(strtok)(char *s1, const char *s2)
	{	/* find next token in s1[] delimited by s2[] */
	char *sbegin, *send;
	_Strtok_pchar_t *pssave = _TLS_DATA_PTR(_Strtok_pchar_t, _Strtok_ssave);

	sbegin = s1 ? s1 : *pssave;
	sbegin += strspn(sbegin, s2);
	if (*sbegin == '\0')
		{	/* end of scan */
		*pssave = "";	/* for safety */
		return (0);
		}
	send = sbegin + strcspn(sbegin, s2);
	if (*send != '\0')
		*send++ = '\0';
	*pssave = send;
	return (sbegin);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
