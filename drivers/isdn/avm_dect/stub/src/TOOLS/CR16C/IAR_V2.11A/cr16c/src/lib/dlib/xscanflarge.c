/* _ScanfLarge function. */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include <yvals.h>

/* Accept incompatible macro redifinitions. */
#pragma diag_remark=Pe047
#pragma diag_suppress=Pe236

#undef  _DLIB_SCANF_LONG_LONG
#define _DLIB_SCANF_LONG_LONG           0
#undef  _DLIB_SCANF_SPECIFIER_FLOAT
#define _DLIB_SCANF_SPECIFIER_FLOAT     0
#undef  _DLIB_SCANF_SPECIFIER_N
#define _DLIB_SCANF_SPECIFIER_N         0

#define _SCANF_SUFFIX Large

#include "xscanfxxx.c"
