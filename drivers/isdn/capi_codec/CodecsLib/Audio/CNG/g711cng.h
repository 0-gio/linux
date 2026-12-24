#ifndef G711CNG_H_INCLUDED
#define G711CNG_H_INCLUDED

#ifdef __KERNEL__
#include <linux/types.h>
#endif

#define CNG_MAX_ORDER 1
#define CNG_LPSIZE 0

#ifdef __cplusplus
extern "C" {
#endif

struct SCNGDecoderState {
	/* is CNG active? */
	int bActive;
	/* payload */
	unsigned char levels[CNG_MAX_ORDER];
	int maxorder;
	int order;
	int changed;
	/* random */
	unsigned long randx;
	/* CNG */
	short noise_level;
	short curr_noise_level;
#if CNG_LPSIZE
	short lp[CNG_LPSIZE];
	int   lpw;
	long  lpsum;
#endif
};

void CNGDecoderInit( struct SCNGDecoderState *pCNGDecoderState );
void CNGDecoderLoad( struct SCNGDecoderState *pCNGDecoderState, const unsigned char *payload, size_t payload_len );
void CNGDecode( struct SCNGDecoderState *pCNGDecoderState, short *pDataOut, size_t pSamplesOut );
int CNGActive( struct SCNGDecoderState *pCNGDecoderState );

#ifdef __cplusplus
}
#endif

#endif
