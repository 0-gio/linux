/* _WPutstr function */
#include <stdlib.h>
#include <stdint.h>
#include "xwstdio.h"
#include "xwchar.h"
_STD_BEGIN

#define BUF_SIZE	64

int _WPutstr(_WPft *px, const char *pc)
	{	/* convert byte string to wchar_ts */
	int m = px->prec < 0 ? INT_MAX : px->prec;
	int n, stat;
	size_t acsize = px->width;
	wchar_t ac[BUF_SIZE], *pac;
	_Mbstinit(mbst);

	if (px->flags & _FMI ||
		acsize <= sizeof (ac) / sizeof (wchar_t))
		pac = ac, acsize = sizeof (ac);
	else if ((pac = (wchar_t *)malloc(acsize)) == 0)
		return (EOF);
	for (stat = 0; 0 < m; pc += n, ++px->n0, --m)
		{	/* generate a wide character */
		if (acsize <= px->n0)
			{	/* drain buffer */
			px->width = 0;
			_WPuttxt(px, pac);
			px->n0 = 0;
			}
		if ((n = _Mbtowc(&pac[px->n0], pc, SIZE_MAX,
			&mbst)) < 0)
			{	/* stop on bad conversion */
			stat = EOF;
			break;
			}
		else if (n == 0 && pac[px->n0] == L'\0')
			break;
		}
	_WPuttxt(px, pac);
	px->n0 = px->width = 0;
	if (pac != ac)
		free(pac);
	return (stat);
	}
_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
