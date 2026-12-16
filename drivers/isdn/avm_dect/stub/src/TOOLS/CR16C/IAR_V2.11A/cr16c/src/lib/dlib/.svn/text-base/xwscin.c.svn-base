/* Scanf input function - stdio version */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xwstdio.h"
#include <wchar.h>
#include <yfuns.h>

_STD_BEGIN

#pragma diag_suppress = Pe826

wint_t _WScin(void *str, wint_t ch, int getfl)
{	/* get or put a character */
  return (getfl ? getwchar()
          : __ungetwchar(ch));
}

_STD_END

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
