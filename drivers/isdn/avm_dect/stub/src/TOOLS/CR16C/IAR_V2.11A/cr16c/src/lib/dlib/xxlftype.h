/* xxlftype.h -- parameters for long double floating-point type */
#include <float.h>
#include <xmath.h>

#define FTYPE	long double
#define FCOMP	long double
#define FCTYPE	_L_CTYPE
/* #define FBITS	LDBL_MANT_DIG */
 #define FBITS	(_LMANTISSA + 1)
/* #define FMAXEXP	LDBL_MAX_EXP */
#define FMAXEXP	(_LMAX_ - _FBIAS - 1)
#define FFUN(fun)	_L_FUN(fun)
#define FMACRO(x)	L##x
#define FNAME(fun)	_L_FNAME(fun)
#define FCONST(obj)	_L_CONST(obj)
#define FLIT(lit)	lit##L
#define FISNEG(exp)	LSIGN(exp)
#define HFFUN(fun)      fun##l
#define _D_PTRCAST     _L_PTRCAST

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
