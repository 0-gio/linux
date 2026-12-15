/* locale.h standard header */
#ifndef _LOCALE
#define _LOCALE

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>

_C_STD_BEGIN


                /* Module consistency. */
#pragma rtmodel="__dlib_full_locale_support",\
  _STRINGIFY(_DLIB_FULL_LOCALE_SUPPORT)

                /* MACROS */
#ifndef NULL
  #define NULL   _NULL
#endif /* NULL */


                /* LOCALE CATEGORY INDEXES */
#define _LC_COLLATE             0
#define _LC_CTYPE               1
#define _LC_MONETARY            2
#define _LC_NUMERIC             3
#define _LC_TIME                4
#define _LC_MESSAGE             5
                /* ADD YOURS HERE, THEN UPDATE _NCAT */
#define _NCAT                   6       /* one more than last index */

                /* LOCALE CATEGORY MASKS */
#define _CATMASK(n)     (1 << (n))

#define _M_COLLATE      _CATMASK(_LC_COLLATE)
#define _M_CTYPE        _CATMASK(_LC_CTYPE)
#define _M_MONETARY     _CATMASK(_LC_MONETARY)
#define _M_NUMERIC      _CATMASK(_LC_NUMERIC)
#define _M_TIME         _CATMASK(_LC_TIME)
#define _M_MESSAGE      _CATMASK(_LC_MESSAGE)
#define _M_ALL          (_CATMASK(_NCAT) - 1)



#if __TAABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __TAABI_PORTABLE
    #define __TAABI_PORTABLE
  #endif

  #pragma language=save
  #pragma language=extended
  extern _DLIB_DATA_ATTR int const __taabi_LC_COLLATE;
  extern _DLIB_DATA_ATTR int const __taabi_LC_CTYPE;
  extern _DLIB_DATA_ATTR int const __taabi_LC_MONETARY;
  extern _DLIB_DATA_ATTR int const __taabi_LC_NUMERIC;
  extern _DLIB_DATA_ATTR int const __taabi_LC_TIME;
  extern _DLIB_DATA_ATTR int const __taabi_LC_MESSAGE;
  extern _DLIB_DATA_ATTR int const __taabi_LC_MESSAGES;
  extern _DLIB_DATA_ATTR int const __taabi_LC_ALL;
  #pragma language=restore
  #define LC_COLLATE    __taabi_LC_COLLATE
  #define LC_CTYPE      __taabi_LC_CTYPE
  #define LC_MONETARY   __taabi_LC_MONETARY
  #define LC_NUMERIC    __taabi_LC_NUMERIC
  #define LC_TIME       __taabi_LC_TIME
  #define LC_MESSAGE    __taabi_LC_MESSAGE
  #define LC_MESSAGES   __taabi_LC_MESSAGES
  #define LC_ALL        __taabi_LC_ALL

#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

                /* LOCALE CATEGORY HANDLES */
  #define LC_COLLATE      _CATMASK(_LC_COLLATE)
  #define LC_CTYPE        _CATMASK(_LC_CTYPE)
  #define LC_MONETARY     _CATMASK(_LC_MONETARY)
  #define LC_NUMERIC      _CATMASK(_LC_NUMERIC)
  #define LC_TIME         _CATMASK(_LC_TIME)
  #define LC_MESSAGE      _CATMASK(_LC_MESSAGE)
  #define LC_MESSAGES     _CATMASK(_LC_MESSAGE)
  #define LC_ALL          (_CATMASK(_NCAT) - 1)

#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */



                /* MACROS FOR LOCKING GLOBAL LOCALES */
#if _GLOBAL_LOCALE
  #define _Locklocale()         __iar_Locksyslock(_LOCK_LOCALE)
  #define _Unlocklocale()       __iar_Unlocksyslock(_LOCK_LOCALE)

#else /* _GLOBAL_LOCALE */
  #define _Locklocale()         (void)0
  #define _Unlocklocale()       (void)0
#endif /* _GLOBAL_LOCALE */

                /* TYPE DEFINITIONS */

#if __TAABI_PORTABILITY_INTERNAL_LEVEL

  #include <xlocale_alconv.h>

#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

  #include <xlocale_lconv.h>

#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

                /* DECLARATIONS */
_C_LIB_DECL
#if _DLIB_SUPPORT_FOR_TAABI
__INTRINSIC struct __taabi_lconv *__taabi_localeconv(void);
#endif
#if !__TAABI_PORTABILITY_INTERNAL_LEVEL
__INTRINSIC struct lconv *localeconv(void);
#endif
#if _DLIB_FULL_LOCALE_SUPPORT
  __INTRINSIC char *setlocale(int, const char *);
#endif
_END_C_LIB_DECL

_C_STD_END
#endif /* _LOCALE */

#ifdef _STD_USING
  using _CSTD lconv; using _CSTD localeconv;
  #if _DLIB_FULL_LOCALE_SUPPORT
    using _CSTD setlocale;
  #endif
#endif /* _STD_USING */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
