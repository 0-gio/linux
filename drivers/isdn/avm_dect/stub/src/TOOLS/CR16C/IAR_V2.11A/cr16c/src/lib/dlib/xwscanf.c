/* _WScanf function */
#include <string.h>
#include "xwstdio.h"
_STD_BEGIN

#pragma diag_suppress = Pe236

int _WScanf(wint_t (*pfn)(void *, wint_t, int), void *arg,
	const wchar_t *fmt, va_list *pap)
	{	/* read formatted */
	int nconv = 0;
	_WSft x;

	x.pfn = pfn;
	x.arg = arg;
	x.ap = *pap;
	x.nchar = 0;
	for (x.s = fmt; ; ++x.s)
		{	/* parse format string */
		wint_t ch;

		for (; *x.s != L'%'; ++x.s)
			if (*x.s == L'\0')
				return (nconv);
			else if (iswspace(*x.s))
				{	/* match any white-space */
				while (iswspace(ch = WGET(&x)))
					;
				WUNGETN(&x, ch);
				}
			else if (*x.s != (ch = WGET(&x)))
				{	/* bad literal match */
				WUNGETN(&x, ch);
				return (nconv);
				}
		 {	/* process a conversion specifier */
		int code;
		static const wchar_t qchar[] = {
			L'h', L'j', L'l', L't',
			L'z', L'L', L'\0'};
		static const wchar_t schar[] = {
			L'c', L'C', L'n', L'[', L'\0'};

		x.noconv = *++x.s == L'*' ? *x.s++ : L'\0';
		for (x.width = 0; iswdigit(*x.s); ++x.s)
			if (x.width < _WMAX)
				x.width = x.width * 10 + *x.s - L'0';
		x.qual = wcschr(&qchar[0], *x.s) ? *x.s++ : L'\0';
		if (x.qual == L'h' && *x.s == L'h')
			x.qual = L'b', ++x.s;
		else if (x.qual == L'l' && *x.s == L'l')
			x.qual = L'q', ++x.s;
		if (!wcschr(&schar[0], *x.s))
			{	/* match leading white-space */
			while (iswspace(ch = WGET(&x)))
				;
			WUNGETN(&x, ch);
			}
		if ((code = _WGetfld(&x)) <= 0)
			return (nconv == 0 ? code : nconv);
		if (x.stored)
			++nconv;
		 }
		}
	}
_STD_END

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
