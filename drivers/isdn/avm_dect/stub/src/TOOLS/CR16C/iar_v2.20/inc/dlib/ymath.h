/* ymath.h internal header */
#ifndef _YMATH
#define _YMATH

#ifndef _SYSTEM_BUILD
  #pragma system_include
#endif

#include <ycheck.h>
#include <yvals.h>

_C_STD_BEGIN
_C_LIB_DECL

                /* MACROS FOR _X_FNAME(Dtest) RETURN (0 => ZERO) */
#define _DENORM         (-2)    /* C9X only */
#define _FINITE         (-1)
#define _INFCODE        1
#define _NANCODE        2

                /* TYPE DEFINITIONS */

#if __SHORT_SIZE__ != 2
#error "Float implementation assumes short is 2 bytes"
#endif

typedef union
{       /* pun float types as integer array */
  unsigned short _Word[__LONG_DOUBLE_SIZE__ / 2];
  float _Float;
  double _Double;
  long double _Long_double;
} _Dconst;

                /* double DECLARATIONS */
__INTRINSIC double _D_FNAME(Cosh)(double, double);
__INTRINSIC short  _D_FNAME(Dtest)(double);
__INTRINSIC int    _D_FNAME(Dsign)(double);
__INTRINSIC short  _D_FNAME(Exp)(double *, double, short);
__INTRINSIC double _D_FNAME(Log)(double, int);
__INTRINSIC double _D_FNAME(Sin)(double, unsigned int);
__INTRINSIC double _D_FNAME(Sinh)(double, double);
#pragma language=save
#pragma language=extended
  extern _DLIB_DATA_ATTR double const __taabi_HUGE_VAL;
#pragma language=restore

                /* float DECLARATIONS */
#ifndef _FLOAT_IS_DOUBLE
  __INTRINSIC float _F_FNAME(Cosh)(float, float);
  __INTRINSIC short _F_FNAME(Dtest)(float);
  __INTRINSIC int   _F_FNAME(Dsign)(float);
  __INTRINSIC short _F_FNAME(Exp)(float *, float, short);
  __INTRINSIC float _F_FNAME(Log)(float, int);
  __INTRINSIC float _F_FNAME(Sin)(float, unsigned int);
  __INTRINSIC float _F_FNAME(Sinh)(float, float);
#endif /* _FLOAT_IS_DOUBLE */
#pragma language=save
#pragma language=extended
  extern _DLIB_DATA_ATTR float const __taabi_HUGE_VALF;
  extern _DLIB_DATA_ATTR float const __taabi_INFINITY;
  extern _DLIB_DATA_ATTR float const __taabi_NAN;
#pragma language=restore

                /* long double DECLARATIONS */
#ifndef _LONG_DOUBLE_IS_DOUBLE
  __INTRINSIC long double _L_FNAME(Cosh)(long double, long double);
  __INTRINSIC short       _L_FNAME(Dtest)(long double);
  __INTRINSIC int         _L_FNAME(Dsign)(long double);
  __INTRINSIC short       _L_FNAME(Exp)(long double *, long double, short);
  __INTRINSIC long double _L_FNAME(Log)(long double, int);
  __INTRINSIC long double _L_FNAME(Sin)(long double, unsigned int);
  __INTRINSIC long double _L_FNAME(Sinh)(long double, long double);
#endif /* _LONG_DOUBLE_IS_DOUBLE */
#pragma language=save
#pragma language=extended
  extern _DLIB_DATA_ATTR long double const __taabi_HUGE_VALL;
#pragma language=restore

                /* long double ADDITIONS TO math.h NEEDED FOR complex */
__INTRINSIC long double (atan2l)(long double, long double);
__INTRINSIC long double (cosl)(long double);
__INTRINSIC long double (expl)(long double);
__INTRINSIC long double (ldexpl)(long double, int);
__INTRINSIC long double (logl)(long double);
__INTRINSIC long double (powl)(long double, long double);
__INTRINSIC long double (sinl)(long double);
__INTRINSIC long double (sqrtl)(long double);
__INTRINSIC long double (tanl)(long double);
                /* float ADDITIONS TO math.h NEEDED FOR complex */
__INTRINSIC float (atan2f)(float, float);
__INTRINSIC float (cosf)(float);
__INTRINSIC float (expf)(float);
__INTRINSIC float (ldexpf)(float, int);
__INTRINSIC float (logf)(float);
__INTRINSIC float (powf)(float, float);
__INTRINSIC float (sinf)(float);
__INTRINSIC float (sqrtf)(float);
__INTRINSIC float (tanf)(float);
_END_C_LIB_DECL
_C_STD_END
#endif /* _YMATH */

/*
 * Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
