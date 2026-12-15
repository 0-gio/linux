/* _WPrintf function */
#include "xwstdio.h"
_STD_BEGIN

#pragma diag_suppress = Pe236

int _WPrintf(void *(*pfn)(void *, const wchar_t *, size_t),
	void *arg, const wchar_t *fmt, va_list *pap)
	{	/* print wide formatted */
	_WPft x;
	static const wchar_t percent[] = {L'%', L'\0'};

	x.pfn = pfn, x.arg = arg, x.nchar = 0;
	for (; ; )
		{	/* scan format string */
		 {	/* put literal text */
		int n;

		if ((n = wcscspn(fmt, &percent[0])) <= 0)
			;
		else if ((x.arg = (*x.pfn)(x.arg, fmt, n)) == 0)
			return (EOF);
		else
			x.nchar += n;
		if (fmt[n] == L'\0')
			return (x.nchar);
		fmt += n + 1;
		 }
		 {	/* process a conversion specifier */
		const wchar_t *t;
		static const wchar_t fchar[] = {
			L' ', L'+', L'-', L'#', L'0', L'\0'};
		static const wchar_t qchar[] = {
			L'h', L'j', L'l', L't',
			L'z', L'L', L'\0'};
		static const unsigned int fbit[] = {
			_FSP, _FPL, _FMI, _FNO, _FZE, 0};

		x.n0 = x.nz0 = x.n1 = x.nz1 = x.n2 = x.nz2 = 0;
		for (x.flags = 0; (t = wcschr(&fchar[0], *fmt)) != 0;
			++fmt)
			x.flags |= fbit[t - &fchar[0]];
		if (*fmt == L'*')
			{	/* get width argument */
			x.width = va_arg(*pap, int);
			if (x.width < 0)
				{	/* same as '-' flag */
				x.width = -x.width;
				x.flags |= _FMI;
				}
			++fmt;
			}
		else	/* accumulate width digits */
			for (x.width = 0; iswdigit(*fmt); ++fmt)
				if (x.width < _WMAX)
					x.width = x.width * 10 + *fmt - L'0';
		if (*fmt != L'.')
			x.prec = -1;
		else if (*++fmt == L'*')
			{	/* get precision argument */
			x.prec = va_arg(*pap, int);
			++fmt;
			}
		else	/* accumulate precision digits */
			for (x.prec = 0; iswdigit(*fmt); ++fmt)
				if (x.prec < _WMAX)
					x.prec = x.prec * 10 + *fmt - L'0';
		x.qual = wcschr(&qchar[0], *fmt) != 0 ? *fmt++ : L'\0';
		if (x.qual == L'h' && *fmt == L'h')
			x.qual = L'b', ++fmt;
		else if (x.qual == L'l' && *fmt == L'l')
			x.qual = L'q', ++fmt;
		 }
		 {	/* do the conversion */
		wchar_t ac[_MAX_SIG_DIG + _MAX_EXP_DIG + 16];

		if (_WPutfld(&x, pap, *fmt++, ac) < 0
			|| _WPuttxt(&x, ac) < 0)
			return (EOF);
		 }
		}
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
