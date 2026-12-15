
#ifdef __KERNEL__
#else
#include <stdlib.h>
#endif

#include "ShiUn.h"

/*-----------------------------------------------------------------------------------------------*/
/* creates a struct of a "shifted unsigned int"													*/
/*-----------------------------------------------------------------------------------------------*/
struct SShiUn * NewShiUn( unsigned initMan, unsigned char initExp ){
	struct SShiUn * const p	= malloc( sizeof( struct SShiUn ) );
	if( !p )
		return NULL;
	p->man = initMan;
	p->exp = initExp;
	return p;
}

void SetShiUn( struct SShiUn * pThis, unsigned initMan, unsigned char initExp )
{
    pThis->exp = initExp;
    pThis->man = initMan;
}

/*-----------------------------------------------------------------------------------------------*/
/* adds the square of an __int16 to a "shifted unsigned int"*/
/*-----------------------------------------------------------------------------------------------*/
void AddSquare( struct SShiUn * psSum, __int16 pcmVal ){
	unsigned square	= (unsigned)pcmVal * (unsigned)pcmVal ;
	psSum->man += ( square >> psSum->exp );				// shift the PCM value to the same exponent
	if( psSum->man & 0x80000000UL ){
		psSum->man >>= 1;
		psSum->exp++;		
	}
}

/*-----------------------------------------------------------------------------------------------*/
/* divides a "shifted unsigned int" by a size_t													 */
/*-----------------------------------------------------------------------------------------------*/
void DivideShiUn( struct SShiUn * pShiUn, size_t div ){
	pShiUn->man /= ( unsigned )div;
	while( !( pShiUn->man & 0xC0000000 ) && pShiUn->exp )
	{
		pShiUn->man <<= 1; 
		pShiUn->exp--;
	}
}

/*-----------------------------------------------------------------------------------------------*/
/* multiplies a "shifted unsigned int" by an unsigned integer									 */
/*-----------------------------------------------------------------------------------------------*/
void MultiplyShiUnByUnsigned( struct SShiUn * pShiUn, unsigned factor ){
	unsigned i;
	unsigned summand	= pShiUn->man; 
	unsigned sumMan		= pShiUn->man;	/* mantisse of the temporary sum*/
	for( i = 1; i < factor; i++ ){
		sumMan += summand;
		if( sumMan & 0x80000000 ){
			sumMan	>>= 1;
			summand >>= 1;
			pShiUn->exp++;
		}
	}
	pShiUn->man	= sumMan;
}

/*-----------------------------------------------------------------------------------------------*/
/* copy constructor a "shifted unsigned int"													 */
/*-----------------------------------------------------------------------------------------------*/
struct SShiUn *  CopyConShiUn( struct SShiUn * pOrig ){
	struct SShiUn * pCopy	= NewShiUn( pOrig->man, pOrig->exp );
	return pCopy;
}

/*-----------------------------------------------------------------------------------------------*/
/* compares two "shifted unsigned int"*/
/*-----------------------------------------------------------------------------------------------*/
unsigned ShiUnSmallerThanShiUn( const struct SShiUn * const s1, const struct SShiUn * const s2 ){
	
	unsigned char	expDiff;
	if( s1->exp > s2->exp ){
		expDiff	= s1->exp - s2->exp;
		return s1->man < ( s2->man >> expDiff );
	}
	else{
		expDiff	= s2->exp - s1->exp;
		return ( s1->man >> expDiff ) < s2->man;
	}
}
