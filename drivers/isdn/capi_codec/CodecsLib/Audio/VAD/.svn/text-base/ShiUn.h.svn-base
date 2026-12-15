#ifndef SHIUN_H_INCLUDED
#define SHIUN_H_INCLUDED

#include "typedef.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct SShiUn {							/* Shifted Unsigned: represents a number man * ( 1 << exp ) */
	unsigned		man;			
	unsigned char	exp;
} SShiUn;

SHLIB_LOCAL_SYMBOL struct SShiUn * NewShiUn( unsigned initMan, unsigned char initExp );
void SHLIB_LOCAL_SYMBOL SetShiUn( struct SShiUn * pThis, unsigned initMan, unsigned char initExp );
void SHLIB_LOCAL_SYMBOL AddSquare( struct SShiUn * psSum, __int16 pcmVal );
void SHLIB_LOCAL_SYMBOL DivideShiUn( struct SShiUn * pShiUn, size_t div );
void SHLIB_LOCAL_SYMBOL MultiplyShiUnByUnsigned( struct SShiUn * pShiUn, unsigned factor );
SHLIB_LOCAL_SYMBOL struct SShiUn * CopyConShiUn( struct SShiUn * pOrig );
unsigned SHLIB_LOCAL_SYMBOL ShiUnSmallerThanShiUn( const struct SShiUn * const s1, const struct SShiUn * const s2 );

#ifdef __cplusplus
}
#endif

#endif
