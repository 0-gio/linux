/* Scanf input function - FILE version */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xwstdio.h"
#include <wchar.h>
#include <yfuns.h>

#if _DLIB_FILE_DESCRIPTOR

_STD_BEGIN

wint_t _WFScin(void *str, wint_t ch, int getfl)
{	/* get or put a character */
  return (getfl ? fgetwc((FILE *)str)
          : ungetwc(ch, (FILE *)str));
}

_STD_END

#endif /* _DLIB_FILE_DESCRIPTOR */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
