/* Template definitons for double type. 
   xmath.h must have been included before this. */

#define FNAME(fun) _##fun
#define FTYPE      double
#define _X0        _D0
#define _X1        _D1
#define _X2        _D2
#define _X3        _D3
#define _XMASK     _DMASK
#define _XOFF      _DOFF
#define _XMAX      _DMAX
#define _XFRAC     _DFRAC
#define _XSIGN     _DSIGN
#define _XBIAS     _DBIAS
#define _FCONST(na) _##na._Double 

