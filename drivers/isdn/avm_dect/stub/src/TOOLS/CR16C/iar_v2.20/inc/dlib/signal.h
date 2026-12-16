/* signal.h standard header */
#ifndef _SIGNAL
#define _SIGNAL

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>

_C_STD_BEGIN

_EXTERN_C
                /* type definitions */
typedef void _Sigfun(int);

                /* low-level functions */
__INTRINSIC _Sigfun * signal(int, _Sigfun *);

_C_LIB_DECL     /* signal return values */
extern _Sigfun __taabi_SIG_DFL;
extern _Sigfun __taabi_SIG_IGN;
extern _Sigfun __taabi_SIG_ERR;
_END_C_LIB_DECL

_END_EXTERN_C

#if __TAABI_PORTABILITY_INTERNAL_LEVEL
  #ifndef __TAABI_PORTABLE
    #define __TAABI_PORTABLE
  #endif

  typedef int sig_atomic_t;

              /* signal codes */
  #pragma language=save
  #pragma language=extended
  extern _DLIB_DATA_ATTR int const __taabi_SIGABRT;
  extern _DLIB_DATA_ATTR int const __taabi_SIGINT;
  extern _DLIB_DATA_ATTR int const __taabi_SIGILL;
  extern _DLIB_DATA_ATTR int const __taabi_SIGFPE;
  extern _DLIB_DATA_ATTR int const __taabi_SIGSEGV;
  extern _DLIB_DATA_ATTR int const __taabi_SIGTERM;
  #pragma language=restore

  #define SIGABRT (__taabi_SIGABRT)
  #define SIGINT  (__taabi_SIGINT)
  #define SIGILL  (__taabi_SIGILL)
  #define SIGFPE  (__taabi_SIGFPE)
  #define SIGSEGV (__taabi_SIGSEGV)
  #define SIGTERM (__taabi_SIGTERM)
  #define _NSIG   32 /* one more than last code */

#define SIG_DFL (__taabi_SIG_DFL)
#define SIG_ERR (__taabi_SIG_ERR)
#define SIG_IGN (__taabi_SIG_IGN)

#else /* __TAABI_PORTABILITY_INTERNAL_LEVEL */

  typedef signed char sig_atomic_t;

              /* signal codes */
  #define SIGABRT 22
  #define SIGINT  2
  #define SIGILL  4
  #define SIGFPE  8
  #define SIGSEGV 11
  #define SIGTERM 15
  #define _NSIG   24 /* one more than last code */


                /* signal return values */
  #define SIG_DFL ((_CSTD _Sigfun *)0)
  #define SIG_ERR ((_CSTD _Sigfun *)-1)
  #define SIG_IGN ((_CSTD _Sigfun *)1)
#endif /* __TAABI_PORTABILITY_INTERNAL_LEVEL */


_C_LIB_DECL             /* declarations */
__INTRINSIC int raise(int);
_END_C_LIB_DECL
_C_STD_END
#endif /* _SIGNAL */

#ifdef _STD_USING
using _CSTD sig_atomic_t; using _CSTD raise; using _CSTD signal;
#endif /* _STD_USING */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
