/* _PrintfSmall function. */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include <yvals.h>

/* Accept incompatible macro redifinitions. */
#pragma diag_remark=Pe047
#pragma diag_suppress=Pe236
#pragma diag_suppress=Pe177

/* #define _DLIB_PRINTF_FLAGS               0 */
/* #define _DLIB_PRINTF_QUALIFIERS          0 */
/* #define _DLIB_PRINTF_WIDTH_AND_PRECISION 0 */
/* #define _DLIB_PRINTF_SPECIFIER_N         0 */
/* #define _DLIB_PRINTF_SPECIFIER_UNSIGNED  0 */
/* #define _DLIB_PRINTF_SPECIFIER_SIGNED    0 */

#undef  _DLIB_PRINTF_SPECIFIER_FLOAT
#define _DLIB_PRINTF_SPECIFIER_FLOAT 0
#undef  _DLIB_PRINTF_LONG_LONG
#define _DLIB_PRINTF_LONG_LONG       0
#undef  _DLIB_PRINTF_SPECIFIER_N
#define _DLIB_PRINTF_SPECIFIER_N     0

#define _PRINTF_SUFFIX Small

#include "xprintfxxx.c"
