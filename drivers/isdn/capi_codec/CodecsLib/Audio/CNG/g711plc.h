#ifndef G711PLC_H_INCLUDED
#define G711PLC_H_INCLUDED

#ifdef __KERNEL__
#include <linux/types.h>
#endif

#include "g711cng.h"

#define PITCH_MAX	120		/* maximum allowed pitch, 66 Hz */
#define	POVERLAPMAX	(PITCH_MAX >> 2)/* maximum pitch OLA window */
#define	HISTORYLEN	(PITCH_MAX * 3 + POVERLAPMAX) /* history buffer length*/

#ifdef __cplusplus
extern "C" {
#endif

struct SPLCState  {
	struct SCNGDecoderState CNGDecoderState;
	int		erasecnt;		/* consecutive erased frames */
	int		i_poverlap;		/* overlap based on pitch */
	int		i_poffset;			/* offset into pitch period */
	int		i_pitch;			/* pitch estimate */
	int		i_pitchblen;		/* current pitch buffer length */
	int		*i_pitchbufend;		/* end of pitch buffer */
	int		*i_pitchbufstart;		/* start of pitch buffer */
	int		i_pitchbuf[HISTORYLEN];	/* buffer for cycles of speech */
	int		i_lastq[POVERLAPMAX];	/* saved last quarter wavelength */
	short	i_history[HISTORYLEN];	/* history buffer */
};

/* Initialize PLC */
void PLCInit( struct SPLCState *This );

/* Inform PLC about audio data output. */
void PLCAddToHistory(struct SPLCState *This, short *s, size_t nSamples);

/* Let PLC generate output data for Frame Erasure. */
void PLCDoFe(struct SPLCState *This, short *i_out, size_t *pSamplesOut);

/* Load CNG Decoder of PLC. */
void PLCCNGDecoderLoad( struct SPLCState *This, const unsigned char *payload, size_t payload_len );

/* Is CNG active? */
int PLCIsCNGActive(struct SPLCState *This);

#ifdef __cplusplus
}
#endif

#endif
