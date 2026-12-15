/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _STDIO
#define _STDIO

#include "sysdefs.h"
#include "_stdarg.h"

/*--- void DebugPrintf(const char * fmt, ...) __attribute__ ((format (printf, 1, 2))); ---*/
void DebugPrintf(const char * fmt, ...);
int sprintf(char *s, const char *format, ...);

#endif
