/* xxfftype.h -- parameters for float floating-point type */
#include <float.h>
#include <xmath.h>

#define FTYPE	float
#define FCOMP	double
#define FCTYPE	_F_CTYPE
/* #define FBITS	FLT_MANT_DIG */
#define FBITS	(_FMANTISSA + 1)
/* #define FMAXEXP	FLT_MAX_EXP */
#define FMAXEXP	(_FMAX_ - _FBIAS - 1)
#define FFUN(fun)	_F_FUN(fun)
#define FMACRO(x)	F##x
#define FNAME(fun)	_F_FNAME(fun)
#define FCONST(obj)	_F_CONST(obj)
#define FLIT(lit)	lit##F
#define FISNEG(exp)	FSIGN(exp)
#define HFFUN(fun)      fun##f
#define _D_PTRCAST     _F_PTRCAST

/*
* Copyright (c) 1992-2002 by P.J. Plauger.  ALL RIGHTS RESERVED.
 * Consult your license regarding permissions and restrictions.
V3.12:0576 */
