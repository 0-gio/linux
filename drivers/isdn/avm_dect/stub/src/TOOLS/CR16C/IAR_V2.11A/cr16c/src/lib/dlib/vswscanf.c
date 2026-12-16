/* vswscanf function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xwstdio.h"

_STD_BEGIN

int (vswscanf)(const wchar_t * buf, const wchar_t * fmt, va_list args)
{	/* read formatted from wide string using arg list */
  return _WScanf(&_WSScin, (void **)&buf, fmt, &args);
}

_STD_END
