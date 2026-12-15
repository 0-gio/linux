/* 
 * Comfort Noise Generation
 * Integer Version of G.711 Appendix II
 */

#include "g711cng.h"

void CNGDecoderInit( struct SCNGDecoderState *pCNGDecoderState )
{
#if CNG_LPSIZE
	short *lp = pCNGDecoderState->lp;
	int   j;
	for( j=0 ; j<CNG_LPSIZE ; j++ ) lp[j]=0;
	pCNGDecoderState->lpw = 0;
	pCNGDecoderState->lpsum=0;
#endif
	pCNGDecoderState->bActive = 0;
	/* payload */
	pCNGDecoderState->maxorder = CNG_MAX_ORDER;
	pCNGDecoderState->order = 0;
	pCNGDecoderState->changed = 0;
	/* random */
	pCNGDecoderState->randx = 7; /* seed */
	/* CNG */
	pCNGDecoderState->noise_level = 0;
	pCNGDecoderState->curr_noise_level = 0;
}

#if CNG_LPSIZE
static const short CNG_Attenuation[128] = {
 32767, 32767, 32767, 32767, 32767, 32767, 32767, 32767,
 32767, 32767, 32767, 32767, 32767, 32767, 32021, 28538,
 25435, 22669, 20203, 18006, 16048, 14303, 12747, 11361,
 10125,  9024,  8043,  7168,  6389,  5694,  5075,  4523,
  4031,  3592,  3202,  2853,  2543,  2266,  2020,  1800,
  1604,  1430,  1274,  1136,  1012,   902,   804,   716,
   638,   569,   507,   452,   403,   359,   320,   285,
   254,   226,   202,   180,   160,   143,   127,   113,
   101,    90,    80,    71,    63,    56,    50,    45,
    40,    35,    32,    28,    25,    22,    20,    18,
    16,    14,    12,    11,    10,     9,     8,     7,
     6,     5,     5,     4,     4,     3,     3,     2,
     2,     2,     2,     1,     1,     1,     1,     1,
     1,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0
};
#else
static const short CNG_Attenuation[128] = {
 32767, 32767, 32767, 32767, 32767, 31910, 28440, 25347,
 22591, 20134, 17944, 15993, 14253, 12703, 11322, 10091,
  8993,  8015,  7143,  6367,  5674,  5057,  4507,  4017,
  3580,  3191,  2844,  2534,  2259,  2013,  1794,  1599,
  1425,  1270,  1132,  1009,   899,   801,   714,   636,
   567,   505,   450,   401,   358,   319,   284,   253,
   225,   201,   179,   159,   142,   127,   113,   100,
    89,    80,    71,    63,    56,    50,    45,    40,
    35,    31,    28,    25,    22,    20,    17,    15,
    14,    12,    11,    10,     8,     8,     7,     6,
     5,     5,     4,     4,     3,     3,     2,     2,
     2,     2,     1,     1,     1,     1,     1,     1,
     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,
     0,     0,     0,     0,     0,     0,     0,     0,
};
#endif

void CNGDecoderLoad( struct SCNGDecoderState *pCNGDecoderState, const unsigned char *payload, size_t payload_len )
{
	int i, act_order = (int)(payload_len<=CNG_MAX_ORDER ? payload_len : CNG_MAX_ORDER);
	short noise_level = 0;

	for( i=0 ; i<act_order ; i++ )
		pCNGDecoderState->levels[i] = payload[i];

	pCNGDecoderState->order = (int)act_order;
	if( pCNGDecoderState->order ) {
		noise_level = CNG_Attenuation[pCNGDecoderState->levels[0] & 0x7f];
		if( noise_level!=pCNGDecoderState->noise_level ) {
			pCNGDecoderState->noise_level = noise_level;
			pCNGDecoderState->changed = 1;
		}
	}

	if( !pCNGDecoderState->bActive ) {
		pCNGDecoderState->curr_noise_level = noise_level;
	}
	pCNGDecoderState->bActive = pCNGDecoderState->order>0 && pCNGDecoderState->noise_level>0;
}

void CNGDecode( struct SCNGDecoderState *pCNGDecoderState, short *pDataOut, size_t pSamplesOut )
{
	size_t i;
	short curr_noise_level = pCNGDecoderState->curr_noise_level;
	unsigned long randx    = pCNGDecoderState->randx;
#if CNG_LPSIZE
	short *lp   = pCNGDecoderState->lp;
	int   lpw   = pCNGDecoderState->lpw;
	long  lpsum = pCNGDecoderState->lpsum;
#endif

	if( curr_noise_level != pCNGDecoderState->noise_level ) {
		/*            curr_noise_level = 7/8  * curr_noise_level + 1/8  * noise_level */
		/* laut spec: curr_noise_level = 9/10 * curr_noise_level + 1/10 * noise_level */
		curr_noise_level = ((curr_noise_level<<3) - curr_noise_level + pCNGDecoderState->noise_level)>>3;
		if( pCNGDecoderState->curr_noise_level==curr_noise_level ) 
			curr_noise_level = pCNGDecoderState->noise_level;
		pCNGDecoderState->curr_noise_level = curr_noise_level;
	}

	for( i=0 ; i<pSamplesOut ; i++ ) {
        short value;
		/* -32768 <= rand() <= 32767 */
		randx *= 1234512345;
		randx += 12347;
		value = ((short)(randx & 0x0FFFF) * curr_noise_level )>>16;
#if CNG_LPSIZE
		lpsum-=lp[lpw];
		lpsum+=value;
		lp[lpw++]=value;
		if( lpw>=CNG_LPSIZE ) lpw=0;
		value = (short)(lpsum / CNG_LPSIZE);
#endif
		pDataOut[i] = value;
	}

	pCNGDecoderState->randx = randx;
	pCNGDecoderState->changed = 0;
#if CNG_LPSIZE
	pCNGDecoderState->lpw   = lpw;
	pCNGDecoderState->lpsum = lpsum;
#endif
}

int CNGActive( struct SCNGDecoderState *pCNGDecoderState )
{
	return pCNGDecoderState->bActive;
}
