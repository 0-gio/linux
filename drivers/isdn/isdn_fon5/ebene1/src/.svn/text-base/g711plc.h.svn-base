#ifndef G711PLC_H_INCLUDED
#define G711PLC_H_INCLUDED

/* #include <import.h> */
#define NOEXPORT


#define	FRAMESZ		80				/* 10 ms at 8 KHz */
#define	SYNBUFLEN	6 * FRAMESZ		/* 480*/


#define PITCH_MAX	120								/* maximum allowed pitch, 66 Hz */
#define	POVERLAPMAX	(PITCH_MAX >> 2)				/* maximum pitch OLA window */
#define	HISTORYLEN	(PITCH_MAX * 3 + POVERLAPMAX)	/* history buffer length, 390*/

#define FLEXIBLE			0		/* don't change this, PLC function is called with a flexible number of required samples*/
#define BASED_ON_10MSFRAMES	1		/* don't change this, G.711, based on 10 ms*/
#define RANDOM				0		/* don't change this, generate random sequence of bad frames*/
#define REGULAR				1		/* don't change this, generate regular sequence of bad frames*/
#define FLEXIBLE_BUNCHES	0		/* don't change this, work with flexible number of received and synthesizes samples (bunches)*/
#define BUNCHES_64SAMPLES	1		/* don't change this, work with number of received and synthesizes samples (bunches), */
									/*  which are a multiple of 64*/
#define	RECEIVED_SAMPLES	0		/* don't change this*/
#define	SYNTHETIC_SAMPLES	1		/* don't change this*/
#define INPUT_LIN_16BIT		0		/* don't change this. The input data is 16 bit linear PCM*/
#define INPUT_PCMA_8BIT		1		/* don't change this. The input data is 8 bit PCMA*/
#define OUTPUT_LIN_16BIT	0		/* don't change this. The output data is 16 bit linear PCM*/
#define OUTPUT_PCMA_8BIT	1		/* don't change this. The output data is 8 bit PCMA*/
#define PCL_MAGICWORD		0x3F58A037

/*#define PLC_CALL	BASED_ON_10MSFRAMES		// The G.711-PLC is based on 10 ms frames as proposed in the specification */
#define PLC_CALL	FLEXIBLE				/* The G.711-PLC is based arbitrary numbers of samples. Inbuffers and outbuffers */
											/*  are seperated. Both linear PCM and PCMA (A-law) can be processed. */

#ifdef WIN32
#	define WRITE_TMP_ARRAYS	0				/* change this! Write temporary arrays for debugging*/
//#	define WRITE_TMP_ARRAYS	1				/* change this! Write temporary arrays for debugging
#else
#	define WRITE_TMP_ARRAYS	0				/* don't change this! Only write temporary arrays for debugging with win32*/
#endif

#ifdef WIN32
#	define WIN32ASSERT(x)	assert( x )
#else
#	define WIN32ASSERT(x)
#endif

#define G711_USE_CNG_OF_PLC
#undef  G711_USE_CNG_OF_PLC

#ifdef  G711_USE_CNG_OF_PLC
#include "g711cng.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

struct SPLCState  {
#ifdef  G711_USE_CNG_OF_PLC
	struct SCNGDecoderState CNGDecoderState;
#endif
	int		magicWord;
	int		bValid;
	int		erasecnt;				/* consecutive erased frames. In the flexible approach, this refers to 
									    the number of erased 10ms-frames synthesized*/
	int		i_poverlap;				/* overlap based on pitch */
	int		i_poffset;				/* offset into pitch period */
	int		i_pitch;				/* pitch estimate */
	int		i_pitchblen;			/* current pitch buffer length */
	int		*i_pitchbufend;			/* end of pitch buffer */
	int		*i_pitchbufstart;		/* start of pitch buffer */
	int		i_pitchbuf[HISTORYLEN];	/* buffer for cycles of speech */
	int		i_lastq[POVERLAPMAX];	/* saved last quarter wavelength */
	short	i_history[HISTORYLEN];	/* history buffer */
#if PLC_CALL == FLEXIBLE
	int		bPrevSyn;				/* previous samples where synthesized */
	/* for the buffer of synthesized frames*/
	short   i_synbuf[SYNBUFLEN];	/* buffer for synthesized 10ms-frame for flexible approach*/
	short   *pReadSB;				/* read pointer in synbuf */
	short	*pWriteSB;				/* write pointer in synbuf */
	
	/* for the OLA buffer at the transition between the last synthesized and received data*/
	short   i_overlapbuf[FRAMESZ];	/* buffer for overlap add for the transition between the last synthesized and received dat */
	int		bOverlapAtEndPending;	/* the transition between synthesized and received data is not yet complete */
	int		olaAtEndPos;			/* position in the transition between the last synthesized and received data */
	int		olaAtEndLen;			/* length of transition between the last synthesized and received data */
	int		bIncompleteRxRampUp;	/* indicates that the last transition was not complete, so a longer transition
										at the next ramp up must be chosen.*/
	int		bInputIs8BitPCMA;		/* the input data is 8-bit PCM data, not 16-bit signed linear*/
	int		bOutputIs8BitPCMA;		/* the output data is 8-bit PCM data, not 16-bit signed linear*/
#endif
};

/* Initialize PLC */
int NOEXPORT PLCInit( struct SPLCState *This, int bInputIs8BitPCMA, int bOutputIs8BitPCMA );	/* 16 bit linear: bInputIs8BitPCMA = 0, 8 bit PCMA: bInputIs8BitPCMA = 1 */

#if PLC_CALL ==	BASED_ON_10MSFRAMES
/* Inform PLC about audio data output. */
void NOEXPORT PLCAddToHistory(		struct SPLCState *This, short *s, size_t nSamples);
/* Let PLC generate output data for Frame Erasure. */
void NOEXPORT PLCDoFe(struct SPLCState *This, short *i_out, size_t *pSamplesOut);
#endif

#if PLC_CALL ==	FLEXIBLE
void NOEXPORT PLCProcessReceivedSamples(	struct SPLCState *This, const void *pIn, void *pOut, size_t nSam );
void NOEXPORT PLCSynthesizeSamples(			struct SPLCState *This,                  void *pOut, size_t nSam );
#endif


/* Load CNG Decoder of PLC. */
#ifdef  G711_USE_CNG_OF_PLC
void NOEXPORT PLCCNGDecoderLoad( struct SPLCState *This, const unsigned char *payload, size_t payload_len );
#endif

#ifdef __cplusplus
}
#endif

#endif
