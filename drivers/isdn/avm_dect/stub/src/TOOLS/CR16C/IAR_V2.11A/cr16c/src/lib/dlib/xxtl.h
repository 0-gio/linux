/* Template definitons for long double type. 
   xmath.h must have been included before this. */

#define FNAME(fun) _L##fun
#define FTYPE      long double
#define _X0        _L0
#define _X1        _L1
#define _X2        _L2
#define _X3        _L3
#define _XMASK     _LMASK
#define _XOFF      _LOFF
#define _XMAX      _LMAX
#define _XFRAC     _LFRAC
#define _XSIGN     _LSIGN
#define _XBIAS     _LBIAS
#define _FCONST(na) _L##na._Long_double 
