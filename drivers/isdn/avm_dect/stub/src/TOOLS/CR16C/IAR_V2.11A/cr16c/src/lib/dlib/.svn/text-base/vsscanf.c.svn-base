/* vscanf function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xstdio.h"

_STD_BEGIN

int (vsscanf)(const char * buf, const char * fmt, va_list args)
{	/* read formatted from string using arg list */
  return _Scanf(&_SScin, (void **)&buf, fmt, &args);
}

_STD_END
