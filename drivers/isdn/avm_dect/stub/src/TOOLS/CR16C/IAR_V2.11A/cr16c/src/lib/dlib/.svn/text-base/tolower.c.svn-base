/* tolower function */
/* Copyright (C) 2003 IAR Systems.  All rights reserved. */

#include <yvals.h>
#include <ctype.h>
#include <locale.h>
#include <xlocale.h>

#if _DLIB_FULL_LOCALE_SUPPORT

int tolower(int c)
{
  switch (_LocaleForCat(_LC_CTYPE))
  {
  default:

#define _LOCALE_LIST_HELPER(n)                  \
  case _Locale##n##_id:                         \
  {                                             \
    extern int _Locale##n##_tolower(int);       \
    return _Locale##n##_tolower(c);             \
  }

_LOCALE_LIST
  }
}

#undef _LOCALE_LIST_HELPER

#else /* ! _DLIB_FULL_LOCALE_SUPPORT */

#include <xinstantiate.h>

_INSTANTIATE(tolower);

#endif /* _DLIB_FULL_LOCALE_SUPPORT */
