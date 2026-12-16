/* Scanf input function - stdio version */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include "xstdio.h"
#include <yfuns.h>

_STD_BEGIN

#pragma diag_suppress = Pe826

int _Scin(void *str, int ch, int getfl)
{	/* get or put a character */
  return (getfl ? getchar()
          : __ungetchar(ch));
}

_STD_END
