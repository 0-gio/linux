/* errno.h standard header */
#ifndef _ERRNO
#define _ERRNO

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>
_C_STD_BEGIN


#if __TAABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __TAABI_PORTABLE
    #define __TAABI_PORTABLE
  #endif

                /* ERROR CODES */
  #pragma language=save
  #pragma language=extended
  extern _DLIB_DATA_ATTR int const __taabi_EDOM;
  extern _DLIB_DATA_ATTR int const __taabi_ERANGE;
  extern _DLIB_DATA_ATTR int const __taabi_EFPOS;
  extern _DLIB_DATA_ATTR int const __taabi_EILSEQ;
  extern _DLIB_DATA_ATTR int const __taabi_ERRMAX;
  #pragma language=restore
  #define EDOM    __taabi_EDOM
  #define ERANGE  __taabi_ERANGE
  #define EFPOS   __taabi_EFPOS
  #define EILSEQ  __taabi_EILSEQ
                /* ADD YOURS HERE */
  #define _NERR   __taabi_ERRMAX /* one more than last code */
#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

                /* ERROR CODES */
  #define EDOM    33
  #define ERANGE  34
  #define EFPOS   35
  #define EILSEQ  36
                /* ADD YOURS HERE */
  #define _NERR   37 /* one more than last code */

#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */


               /* DECLARATIONS */
_C_LIB_DECL
__INTRINSIC int volatile *__taabi_errno_addr(void);

#if    __TAABI_PORTABILITY_INTERNAL_LEVEL \
    || (_MULTI_THREAD && (!_COMPILER_TLS || _GLOBAL_LOCALE))

    #define errno (*__taabi_errno_addr())
#else
    #pragma language=save
    #pragma language=extended
    extern _DLIB_DATA_ATTR int _TLS_QUAL __iar_Errno;
    #pragma language=restore
    #define errno __iar_Errno
#endif
_END_C_LIB_DECL


_C_STD_END
#endif /* _ERRNO */

#ifdef _STD_USING
  #ifndef errno
    using _CSTD errno;
  #endif
#endif /* _STD_USING */
/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
