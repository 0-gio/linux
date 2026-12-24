/*--------------------------------------------------------------------------------*\
 * Packet Loss Concealment 
 * Integer Version of G.711 Appendix I 
 * 29.09.04 First Version 
 * ... for pcmrouter by mbahr 13.04.2007
\*--------------------------------------------------------------------------------*/


/*--- #define DEBUG_PCMROUTE_PLC ---*/
#include "pcmroute.h"
#include "pcmroute_intern.h"

#if defined(PLC_TEST)
#define PCMROUTE_SUPPORT_16KHZ
#define PCMROUTE_SUPPORT_PLC    1
#include <stdio.h>
#endif/*--- #if defined(PLC_TEST) ---*/


#if defined(MAINTEST)
#define WRITE_TMP_ARRAYS
#endif/*--- #if defined(MAINTEST) ---*/

#if defined(PCMROUTE_SUPPORT_PLC)

#if defined(DEBUG_PCMROUTE_PLC)
#define DBG_TRC          DBG_ERR       
#else/*--- #if defined(DEBUG_PCMROUTE_PLC) ---*/
#define DBG_TRC(arg)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_PLC) ---*/

#if defined(PCMROUTE_SUPPORT_16KHZ)
#define PLCDEF_16KHZ       1    
#define PLCFLAG_16KHZ      (This->b16KHz)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define PLCDEF_16KHZ       0
#define PLCFLAG_16KHZ      0    
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/


#define	FRAMESZ(b16KHz)	(80 << (b16KHz))		/* 10 ms at 8/16 KHz */

#define	SYNBUFLEN(b16KHz)	(6 * FRAMESZ(b16KHz))	/* 480*/

#define PITCH_MAX(b16KHz)   (120 << (b16KHz))	    /* maximum allowed pitch, 66 Hz */
#define	PITCH_MIN(b16KHz)	(40  << (b16KHz))	    /* minimum allowed pitch, 200 Hz */ 
#define	PITCHDIFF(b16KHz)	(PITCH_MAX(b16KHz) - PITCH_MIN(b16KHz)) 
#define	POVERLAPMAX(b16KHz)	(PITCH_MAX(b16KHz) >> 2)				        /* maximum pitch OLA window */
#define	HISTORYLEN(b16KHz)	(PITCH_MAX(b16KHz) * 3 + POVERLAPMAX(b16KHz))	/* history buffer length, 390*/

#define INPUT_LIN_16BIT		0		/* don't change this. The input data is 16 bit linear PCM*/
#define INPUT_PCMA_8BIT		1		/* don't change this. The input data is 8 bit PCMA*/
 
#define	NDEC		2						                        /* 2:1 decimation */ 
#define	CORRLEN(b16KHz)		    (160 << (b16KHz))	                /* 20 ms correlation length */ 
#define	CORRBUFLEN(b16KHz)	    (CORRLEN(b16KHz) + PITCH_MAX(b16KHz))   /* correlation buffer length */ 
#define	EOVERLAPINCR(b16KHz)	(32	<< (b16KHz))				/* end OLA increment per frame, 4 ms */ 
 
// for PLCDoFe_Flexible(). Don't change these! 
#define VIAHISTORY			1	// The reconstructed data is written to the history and pOut data is taken from the history  
#define DIRECTLY_TO_POUT	0	// The reconstructed data is written directly to pOut 
 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct SPLCState  {
	int		erasecnt;				                /* consecutive erased frames. In the flexible approach, this refers to the number of erased 10ms-frames synthesized*/
	int		i_poverlap;				                /* overlap based on pitch */
	int		i_poffset;			    	            /* offset into pitch period */
	int		i_pitch;				                /* pitch estimate */
	int		i_pitchblen;			                /* current pitch buffer length */
	int		*i_pitchbufend;			                /* end of pitch buffer */
	int		*i_pitchbufstart;		                /* start of pitch buffer */
	int		i_pitchbuf[HISTORYLEN(PLCDEF_16KHZ)];	/* buffer for cycles of speech */
	int		i_lastq[POVERLAPMAX(PLCDEF_16KHZ)];	    /* saved last quarter wavelength */
	short	i_history[HISTORYLEN(PLCDEF_16KHZ)];	/* history buffer */

	int		bPrevSyn;				                /* previous samples where synthesized */
	/* for the buffer of synthesized frames*/
	short   i_synbuf[SYNBUFLEN(PLCDEF_16KHZ)];	    /* buffer for synthesized 10ms-frame for flexible approach*/
	short   *pReadSB;				                /* read pointer in synbuf */
	short	*pWriteSB;				                /* write pointer in synbuf */
	
	/* for the OLA buffer at the transition between the last synthesized and received data*/
	short   i_overlapbuf[FRAMESZ(PLCDEF_16KHZ)];	/* buffer for overlap add for the transition between the last synthesized and received dat */
	int		bOverlapAtEndPending;	/* the transition between synthesized and received data is not yet complete */
	int		olaAtEndPos;			/* position in the transition between the last synthesized and received data */
	int		olaAtEndLen;			/* length of transition between the last synthesized and received data */
	int		bIncompleteRxRampUp;	/* indicates that the last transition was not complete, so a longer transition
										at the next ramp up must be chosen.*/
	short   bInputIs8BitPCMA;		/* the input data is 8-bit PCM data, not 16-bit signed linear*/
#if defined(PCMROUTE_SUPPORT_16KHZ)
	short	b16KHz;		            /* the input data is 16 KHz */
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
}gPLC[PCMROUTE_SUPPORT_PLC];
 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void PLCGetFeSpeech(struct SPLCState *This, short *out, int sz); 
static void PLCOverlapAtEnd_Flexible( struct SPLCState *This, const void *pIn, void *pOut,  size_t nSam); 
static void PLCDoFe_Flexible(struct SPLCState *This,void *pOut, size_t nSam, int bViaHistory ); 
static void Savespeech_Flexible(struct SPLCState *This, const void *pIn, void **pOut,  size_t nSam, int bInputbIs8BitPCM ); 
static short * History_MakeSpace(struct SPLCState *This, size_t nSam ); 
static void History_GiveData(struct SPLCState *This, void *pOut, size_t nSam ); 

#if defined(WRITE_TMP_ARRAYS)
static int  WriteArrayofShortsToFile(const char fName[], const short *buf, int len);
#endif/*--- #if WRITE_TMP_ARRAYS  ---*/
 
/*-------------------------------------------------------------------------------------------------------------------*\
 * dest dürfen nicht identisch sein, dest muss Elements * sizeof(short) Bytes gross sein
 * RetVal: BufferLen in Bytes
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int l_pcm_to_lin(signed short *dest, unsigned char *src, unsigned int BufferLen) {
    signed short *end = dest + BufferLen;
    while(dest < end) {
        *dest++ = pcmrouter_convpcm_8to16[*src++]; 
    }
    return (BufferLen * 2);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int iabs( int i )  { 
	int sign = i>>31; 
	return i^sign; 
} 
 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void convertsi(short *f, int *t, int cnt) { 
	int i; 
	for (i = 0; i < cnt; i++) 
		*t++ = (int)(*f++); 
} 
 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void convertis(int *f, short *t, int cnt) { 
	int i; 
	for (i = 0; i < cnt; i++) 
		*t++ = (short)(*f++); 
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void Savespeech_Flexible( struct SPLCState *This, const void *pIn, void **pOut, size_t nSam, int bInputbIs8BitPCM ){ 
	short *history	= This->i_history; 
	assert( HISTORYLEN(PLCFLAG_16KHZ) > nSam ); 
	/* s = SS, history = HHhhhhhhhh */ 
	/* make room for new signal */ 
	memmove(history, &history[nSam], (HISTORYLEN(PLCFLAG_16KHZ) - nSam) * sizeof history[0]); 
	/* s = SS, history = hhhhhhhh__ */ 
	/* copy in the new frame */ 
	if( bInputbIs8BitPCM ) {
		l_pcm_to_lin( &history[HISTORYLEN(PLCFLAG_16KHZ) - nSam], (unsigned char*)pIn, (unsigned int)nSam ); 
    } else {
		memcpy(&history[HISTORYLEN(PLCFLAG_16KHZ) - nSam], (short*)pIn, nSam * sizeof history[0]); 
        /* s = SS, history = hhhhhhhhSS */ 
	}
#if 1
    *pOut = &history[HISTORYLEN(PLCFLAG_16KHZ) - nSam - POVERLAPMAX(PLCFLAG_16KHZ)]; 
#else
    /* copy out the delayed frame */ 
    /*--- memcpy( *pOut, &history[HISTORYLEN(PLCFLAG_16KHZ) - nSam - POVERLAPMAX(PLCFLAG_16KHZ)], nSam * sizeof history[0] );  ---*/
#endif/*--- #else ---*/
	/* s = hS, history = hhhhhhhhSS */ 
}
/*--------------------------------------------------------------------------------*\
    makes space for new data in the history by shifting to the left 
\*--------------------------------------------------------------------------------*/
static inline short *History_MakeSpace( struct SPLCState *This, size_t nSam ){ 
	short *history	= This->i_history; 
	assert( HISTORYLEN(PLCFLAG_16KHZ) > nSam ); 
	/* s = SS, history = HHhhhhhhhh */ 
	/* make room for new signal */ 
	memmove(history, &history[nSam], (HISTORYLEN(PLCFLAG_16KHZ) - nSam) * sizeof history[0]); 
	/* s = SS, history = hhhhhhhh__ */ 
	return &history[HISTORYLEN(PLCFLAG_16KHZ) - nSam]; 
}
/*--------------------------------------------------------------------------------*\
    writes the current data to the output pointer 
\*--------------------------------------------------------------------------------*/
static inline void History_GiveData( struct SPLCState *This, void *pOut, size_t nSam ){ 
	short *history	= This->i_history; 
	assert( HISTORYLEN(PLCFLAG_16KHZ) > nSam ); 
	/* s = SS, history = hhhhhhhhSS */ 
	/* copy out the delayed frame */ 
	memcpy( (short *)pOut, &history[HISTORYLEN(PLCFLAG_16KHZ) - nSam - POVERLAPMAX(PLCFLAG_16KHZ)], nSam * sizeof history[0] ); 
	/* s = hS, history = hhhhhhhhSS */ 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void i_overlapadd(int *l, int *r, int *o, int cnt) { 
	int i, t; 
	int lw = cnt-1; 
	int rw = 1; 
	for (i = 0; i < cnt; i++) { 
		t = (lw * l[i] + rw * r[i])/cnt; 
#if 0 
		/* no overflow */ 
		     if (t >  32767) t =  32767; 
		else if (t < -32768) t = -32768; 
#endif 
		o[i] = t; 
		lw --; 
		rw ++; 
	} 
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void s_overlapadd(short *l, short *r, short *o, int cnt) { 
	int i, t; 
	int lw = cnt-1; 
	int rw = 1; 
	for (i = 0; i < cnt; i++) { 
		t = (lw * l[i] + rw * r[i])/cnt; 
#if 0 
		/* no overflow */ 
		     if (t >  32767) t =  32767; 
		else if (t < -32768) t = -32768; 
#endif 
		o[i] = (short)t; 
		lw --; 
		rw ++; 
	} 
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void PLCOverlapAtEnd_Flexible(struct SPLCState *This, const void *pIn, void *pOut, size_t nSam){
	int i, t; 
	int olen		= This->olaAtEndLen; 
	int lw			= olen - 1 - This->olaAtEndPos; 
	int rw			= 1 + This->olaAtEndPos; 
	int olaPos;									/* position in the ramp where to start*/ 
	int nextOlaPos; 
	int nOLASam;								/* number of received samples to be overlapped with synthesized samples*/ 
	short * pHist	= History_MakeSpace( This, nSam );	// new data is written directly to the history starting at the  
												// position pHist 
 
#if defined(WRITE_TMP_ARRAYS)
	if( !(This->bInputIs8BitPCMA) ) 
		WriteArrayofShortsToFile( "01_speech.dat", pIn, (int)nSam ); 
#endif /*--- #if defined(WRITE_TMP_ARRAYS) ---*/
 
	if( !This->bOverlapAtEndPending ){			/* continue an unfinished Rx ramp-up*/ 
		olen	= This->i_poverlap + (This->erasecnt - 1) * EOVERLAPINCR(PLCFLAG_16KHZ); 
		assert( olen > 0 ); 
		if (olen > FRAMESZ(PLCFLAG_16KHZ)) {
			olen = FRAMESZ(PLCFLAG_16KHZ); 
        }
		PLCDoFe_Flexible( This, (void*)This->i_overlapbuf, olen, DIRECTLY_TO_POUT ); 
 
		This->pReadSB	= This->i_synbuf; 
		This->pWriteSB	= This->i_synbuf; 
		This->erasecnt	= 0; 
#if defined(WRITE_TMP_ARRAYS)
		WriteArrayofShortsToFile( "02_i_overlapbuf.dat", This->i_overlapbuf, olen ); 
#endif /*--- #if defined(WRITE_TMP_ARRAYS) ---*/
		lw					= olen - 1; 
		rw					= 1; 
		This->olaAtEndLen	= olen; 
		This->olaAtEndPos	= 0; 
	} 
 
	olaPos		= This->olaAtEndPos; 
	nextOlaPos	= olaPos + (int)nSam; 
 
	if( nextOlaPos >= olen ){			/* some received samples must be overlapped with synthesized samples, and some not*/ 
		nOLASam						= olen  - olaPos; 
		This->bOverlapAtEndPending	= 0; 
		This->olaAtEndPos			= 0; 
	} 
	else{								/* nextOlaPos < olen, all received samples must be overlapped with synthesized samples*/ 
		nOLASam						= (int)nSam; 
		This->bOverlapAtEndPending	= 1; 
		This->olaAtEndPos			= olaPos + nOLASam; 
		assert( This->olaAtEndPos < This->olaAtEndLen ); 
	} 
 
	if( This->bInputIs8BitPCMA ){	/* input 8 bit PCMA*/ 
		for( i = olaPos; i < olaPos + nOLASam; i++ ){ 
			/*t = ( lw * This->i_overlapbuf[i] + rw * ((short*)pIn)[i - olaPos] ) / olen;  */ 
			t = ( lw * This->i_overlapbuf[i] + rw * pcmrouter_convpcm_8to16[((unsigned char*)pIn)[i - olaPos]] ) / olen;  
#if 1 
			/* no overflow */ 
				if (t >  32767) t =  32767; 
			else if (t < -32768) t = -32768; 
#endif 
			pHist[i - olaPos] = (short)t; 
			lw --; 
			rw ++; 
		} 
		/* copy the remaining unchanged input data to the out buffer */ 
		assert( nOLASam <= (int)nSam ); 
		if( nSam - nOLASam ) 
			l_pcm_to_lin( &pHist[ i - olaPos ], &((unsigned char *)pIn)[i - olaPos ], (unsigned int)( ( nSam - nOLASam ) ) ); 
	} 
	else{	/* input 16 bit linear PCM */ 
		for( i = olaPos; i < olaPos + nOLASam; i++ ){ 
			t = ( lw * This->i_overlapbuf[i] + rw * ((short*)pIn)[i - olaPos] ) / olen;  
#if 1 
			/* no overflow */ 
			if (t >  32767)			t =  32767; 
			else if (t < -32768)	t = -32768; 
#endif 
			pHist[i - olaPos] = (short)t; 
			lw --; 
			rw ++; 
		} 
		/* copy the remaining unchanged input data to the out buffer */ 
		assert( nOLASam <= (int)nSam ); 
		if( nSam - nOLASam ) 
			memcpy( &pHist[ i - olaPos ], &((short*)pIn)[i - olaPos ], ( nSam - nOLASam ) * sizeof( *pHist ) ); 
	} 
	History_GiveData( This, pOut, nSam );	// The current data from the history is copied to pOut 
#if defined(WRITE_TMP_ARRAYS)
	WriteArrayofShortsToFile( "03_speech.dat", pHist, (int)nSam ); 
#endif /*--- #if defined(WRITE_TMP_ARRAYS) ---*/
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void i_scalespeech(struct SPLCState *This, short *out, int erasecnt) { 
	int i, g; 
	int index = FRAMESZ(PLCFLAG_16KHZ) * (5-(erasecnt - 1)); 
	for (i = 0; i < FRAMESZ(PLCFLAG_16KHZ); i++) { 
		g = 32767 * index / (5*FRAMESZ(PLCFLAG_16KHZ)); 
		out[i] = (short)((out[i] * g)>>15); 
		index--; 
	} 
} 
/*--------------------------------------------------------------------------------*\
    ADMF simpler as cross correllation 
\*--------------------------------------------------------------------------------*/
static int i_findpitch(struct SPLCState *This, int *i_pitchbufend) { 
	int	i, j, k; 
	int	bestmatch; 
	int	bestcorr, bestscale; 
	int	corr, corrscale;		/* correlation Q15 */ 
	int	*rp;		/* segment to match */ 
	int	*l = i_pitchbufend - CORRLEN(PLCFLAG_16KHZ); 
	int	*r = i_pitchbufend - CORRBUFLEN(PLCFLAG_16KHZ); 
 
	/* coarse search */ 
	rp = r; 
	bestmatch = 0; 
	bestcorr = 0; 
	bestscale = 0; 
	for (i = 0; i < CORRLEN(PLCFLAG_16KHZ); i += NDEC) { 
		bestcorr += iabs(rp[i] - l[i])>>bestscale; 
		if( bestcorr & 0x80000000 ) { 
			bestcorr = (bestcorr>>1) & 0x7fffffff; 
			bestscale++; 
		} 
	} 
	/* NDEC=2, PITCHDIFF=80 */  
	rp = r; 
	for( j = NDEC; j <= PITCHDIFF(PLCFLAG_16KHZ) ; j+=NDEC ) { 
		corr = 0; 
		corrscale = 0; 
		for (i = 0; i < CORRLEN(PLCFLAG_16KHZ); i += NDEC) { 
			corr += iabs(rp[i] - l[i])>>corrscale; 
			if( corr & 0x80000000 ) { 
				corr = (corr>>1) & 0x7fffffff; 
				corrscale++; 
			} 
		} 
		if( corrscale < bestscale) { 
			bestcorr = corr; 
			bestscale = corrscale; 
			bestmatch = j; 
		} 
		else { 
			if( corrscale==bestscale &&  
				corr <= bestcorr 
			) { 
				bestcorr = corr; 
				bestmatch = j; 
			} 
		} 
		rp+=NDEC; 
	} 
#if 1 
	/* fine search */ 
	j = bestmatch - (NDEC - 1); 
	if (j < 0) 
		j = 0; 
	k = bestmatch + (NDEC - 1); 
	if (k > PITCHDIFF(PLCFLAG_16KHZ)) 
		k = PITCHDIFF(PLCFLAG_16KHZ); 
	rp = &r[j]; 
	bestcorr = 0; 
	bestscale = 0; 
	for (i = 0; i < CORRLEN(PLCFLAG_16KHZ); i++) { 
		bestcorr += iabs(rp[i] - l[i])>>bestscale; 
		if( bestcorr & 0x80000000 ) { 
			bestcorr = (bestcorr>>1) & 0x7fffffff; 
			bestscale++; 
		} 
	} 
	bestmatch = j; 
	for (j++; j <= k; j++) { 
		rp++; 
		corr = 0; 
		corrscale = 0; 
		for (i = 0; i < CORRLEN(PLCFLAG_16KHZ); i++) { 
			corr += iabs(rp[i] - l[i])>>corrscale; 
			if( corr & 0x80000000 ) { 
				corr = (corr>>1) & 0x7fffffff; 
				corrscale++; 
			} 
		} 
		if( corrscale < bestscale) { 
			bestcorr = corr; 
			bestscale = corrscale; 
			bestmatch = j; 
		} 
		else { 
			if( corrscale==bestscale &&  
				corr <= bestcorr 
			) { 
				bestcorr = corr; 
				bestmatch = j; 
			} 
		} 
	} 
#endif 
    /*--- printf("pitch: %d\n", PITCH_MAX(PLCFLAG_16KHZ) - bestmatch); ---*/
	return PITCH_MAX(PLCFLAG_16KHZ) - bestmatch; 
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void PLCGetFeSpeech(struct SPLCState *This, short *out, int sz){
	while (sz) { 
		int cnt = This->i_pitchblen - This->i_poffset; 
		if (cnt > sz) 
			cnt = sz; 
		convertis(&This->i_pitchbufstart[This->i_poffset], out, cnt); 
		This->i_poffset += cnt; 
		if (This->i_poffset == This->i_pitchblen) 
			This->i_poffset = 0; 
		out += cnt; 
		sz -= cnt; 
	} 
} 
/*--------------------------------------------------------------------------------*\
    Initialize the struct needed for PLC 
    16 bit linear: bInputIs8BitPCMA = 0
    Output ist immer linear
\*--------------------------------------------------------------------------------*/
static int PLCInit( struct SPLCState *This, short bInputIs8BitPCMA, short b16KHz) {  
	This->erasecnt = 0; 
#if defined(PCMROUTE_SUPPORT_16KHZ)
    This->b16KHz   = b16KHz;  /*--- PLCFLAG_16KHZ ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
	This->i_pitchbufend = &This->i_pitchbuf[HISTORYLEN(PLCFLAG_16KHZ)]; 
	memset(This->i_history, 0, HISTORYLEN(PLCFLAG_16KHZ) * sizeof This->i_history[0]); 
 
	This->bPrevSyn				= 0;				 
	memset( This->i_synbuf, 0, SYNBUFLEN(PLCFLAG_16KHZ) * sizeof This->i_synbuf[0] ); 
	This->pReadSB				= This->i_synbuf;				 
	This->pWriteSB				= This->i_synbuf; 
	memset( This->i_overlapbuf, 0, FRAMESZ(PLCFLAG_16KHZ) * sizeof This->i_overlapbuf[0] ); 
	This->bOverlapAtEndPending	= 0;	 
	This->olaAtEndPos			= 0;			 
	This->olaAtEndLen			= 0;			 
	This->bIncompleteRxRampUp	= 0; 
	This->bInputIs8BitPCMA		= bInputIs8BitPCMA; 
	return 1; 
} 
/*--------------------------------------------------------------------------------*\
	Process samples which were received and which don't need to to synthesized be the PLC algorithm. 
	The function receives nSam samples in the buffer pOut, puts them into the history buffer and  
	writes nSam Samples to pOut. The intention is to delay received samples by using the history buffer.
\*--------------------------------------------------------------------------------*/
static inline void PLCProcessReceivedSamples(struct SPLCState *This, const void *pIn, void **pOut, size_t nSam ){ 

    /*--- DBG_TRC(("PLCProcessReceivedSamples: nSam=%d %p\n", nSam, pOut)); ---*/
	if(This->erasecnt || This->bOverlapAtEndPending){ 
		/* the nSam samples are received samples. These are the first received samples after synthesized samples */ 
		/*  ( This->erasecnt != 0 ) or they are part of the transition from synthesized to received samples */ 
		/*  ( This->bOverlapAtEndPending != 0 )*/ 
		PLCOverlapAtEnd_Flexible( This, pIn, *pOut, nSam ); 
		This->bPrevSyn	= 0; 
	} else {
		Savespeech_Flexible( This, pIn, pOut, nSam, This->bInputIs8BitPCMA );
    }
#if defined(WRITE_TMP_ARRAYS)
	WriteArrayofShortsToFile( "00_history.dat", This->i_history, HISTORYLEN(PLCFLAG_16KHZ)); 
#endif /*--- #if defined(WRITE_TMP_ARRAYS) ---*/
}
/*--------------------------------------------------------------------------------*\
    nSam samples are synthesized by the PLC algorithm. They are written to pOut. 
\*--------------------------------------------------------------------------------*/
static inline void PLCSynthesizeSamples( struct SPLCState *This, void *pOut, size_t nSam ){ 
    /*--- DBG_TRC(("PLCSynthesizeSamples: nSam=%d %p\n", nSam, pOut)); ---*/
	PLCDoFe_Flexible( This, pOut, nSam, VIAHISTORY ); 
}
#if !defined(PLC_TEST)
/*--------------------------------------------------------------------------------*\
 * PLC allozieren und reseten
 * Returnwert: Handle (!= 0)
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_plcalloc(struct _pcmroute_plc *plctab, unsigned char slot) {
    struct _pcmroute_plc *saveplctab = NULL;
    unsigned int i;
    int idx = -1; 

    for(i = 0; i < PCMROUTE_SUPPORT_PLC; i++) {
        if(plctab->used == 0) {
            if(idx == -1) {
                saveplctab = plctab;
                idx = i;
            }
        } else if(plctab->slot == slot) {
            DBG_TRC(("pcmroute_plcalloc: re-use\n"));
            saveplctab = plctab;
            idx = i;
            break;
        }
        plctab++;
    }
    if(saveplctab == NULL) {
        DBG_ERR(("pcmroute_plcalloc: failed\n"));
        return 0;
    }
    saveplctab->used         = 1;
    saveplctab->slot         = slot;
    saveplctab->bkanal       = idx;
    saveplctab->CodecParam   = (unsigned int)-1;
    return idx + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_plcfree(struct _pcmroute_plc *plc) {
    assert(plc);
    plc->used = 0;
}
#if defined(PCMROUTE_SUPPORT_16KHZ)
#define TABSIZE (SLOT_PCM16 + 1)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define TABSIZE (SLOT_PCM + 1)
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_plc(struct _pcmroute_plc *plc, enum _slotparameter *RxCodecParam, unsigned char **rxbuf, unsigned short *rxlen){
    unsigned short smp_count, out_len, smp_countout;
    unsigned char rx_pcm, b16KHz;
    void *outbuf;
    short tail;

    out_len = pcmroute_getlenbycodecparam(*RxCodecParam, &rx_pcm, &b16KHz);
    smp_count    = rx_pcm ? *rxlen  : *rxlen >> 1;
    smp_countout = rx_pcm ? out_len : out_len >> 1; 
    if(*RxCodecParam != plc->CodecParam) {
        plc->CodecParam = *RxCodecParam;
        PLCInit(&gPLC[plc->bkanal], rx_pcm, b16KHz);
        DBG_TRC(("pcmroute_plc: init: bkanal=%d slot=%x %s\n", plc->bkanal, plc->slot, b16KHz ? "16KHz" : ""));
        plc->plc_count = 0;
    }
    outbuf =  plc->outbuf;
    if(smp_count) {
        /*--- i.d.R. wird hier direkt der PLC-History-Buffer verwendet (umkopieren sparen)! ---*/
        PLCProcessReceivedSamples(&gPLC[plc->bkanal], *rxbuf, &outbuf, smp_count);
    }
    tail = (int)smp_countout - (int)smp_count;
    if(tail > 0) {
        plc->plc_count++;
        if(smp_count != 0) {
            /*--- jetzt brauchen wir unseren eigenen Buffer !! ---*/
            memcpy(plc->outbuf, outbuf, smp_count * (sizeof(short)));
            outbuf =  plc->outbuf;
        }
        PLCSynthesizeSamples(&gPLC[plc->bkanal], &plc->outbuf[smp_count], tail);
    }
    *RxCodecParam &= ~SLOT_PARAM_CODEC_MASK;
    if(b16KHz) {
#if defined(PCMROUTE_SUPPORT_16KHZ)
        *RxCodecParam |= SLOT_LIN16;  /*--- output ist immer linear ---*/
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
        assert(0);
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    } else {
        *RxCodecParam |= SLOT_LIN;    /*--- output ist immer linear ---*/
    }
    *rxbuf = outbuf;
    *rxlen = out_len;
}
#endif/*--- #if !defined(PLC_TEST) ---*/
/*-------------------------------------------------------------------------------------------------------*\  
 *	bViaHistory = 1: The reconstructed data is written to the history and pOut data is taken from the history  
 *  bViaHistory = 0: The reconstructed data 16-bit linear PCM and is written directly to pOut 
\*-------------------------------------------------------------------------------------------------------*/ 
static void PLCDoFe_Flexible( struct SPLCState *This, void *pOut, size_t nSam, int bViaHistory ){
	int		nNewFrames		= 0; 
	int		frCnt			= 0; 
	size_t	nZeroSam		= 0; 
	size_t	posR;	 
	size_t	posW;	 
	size_t  nextPosR; 
	short * pWrite			= NULL; 
 
	if( This->bOverlapAtEndPending ){		/* the synbuffer must be reset at the first erased samples after */ 
		This->pReadSB				= This->i_synbuf;	/*  a transition synthesized -> received samples*/ 
		This->pWriteSB				= This->i_synbuf; 
		This->erasecnt				= 0;
		This->bOverlapAtEndPending	= 0; 
		This->bIncompleteRxRampUp	= 1; 
	} 
 
	posR		= This->pReadSB  - This->i_synbuf; 
	posW		= This->pWriteSB - This->i_synbuf; 
	nextPosR	= posR + nSam; 
 
	assert( !(posW % FRAMESZ(PLCFLAG_16KHZ))); 
	assert( !(SYNBUFLEN(PLCFLAG_16KHZ) % FRAMESZ(PLCFLAG_16KHZ))); 
	assert( posW <= SYNBUFLEN(PLCFLAG_16KHZ)); 
 
	/* determine number of 10ms-frames to be synthesized*/ 
	if( nextPosR > posW ){		/* new frames are needed*/ 
		if( nextPosR > SYNBUFLEN(PLCFLAG_16KHZ)) 
			nZeroSam	= nextPosR - SYNBUFLEN(PLCFLAG_16KHZ); 
 
		if( nextPosR >= SYNBUFLEN(PLCFLAG_16KHZ))					/* The number nSam of samples to be synthesized exceeds the */ 
			nNewFrames	= (int)  ( SYNBUFLEN(PLCFLAG_16KHZ) - posW ) / FRAMESZ(PLCFLAG_16KHZ) ;	/*  number of remaining samples in the synthbuf*/ 
		else 
			if( ( nextPosR - posW ) % FRAMESZ(PLCFLAG_16KHZ) == 0 ) 
				nNewFrames	= (int)( nextPosR - posW ) / FRAMESZ(PLCFLAG_16KHZ);			 
			else 
				nNewFrames	= (int)( nextPosR - posW ) / FRAMESZ(PLCFLAG_16KHZ) + 1;		 
	} 
	else{ 
		/* no new frames are needed												*/ 
	} 
	 
	/* synthesize required 10ms-frames and write them to synbuf (This->pWriteSB)*/ 
	while( frCnt < nNewFrames ){ 
		if (This->erasecnt == 0) { 
			assert( This->pWriteSB == This->i_synbuf ); 
			assert( This->pReadSB  == This->i_synbuf ); 
			convertsi(This->i_history, This->i_pitchbuf, HISTORYLEN(PLCFLAG_16KHZ));		/* get history */ 
			This->i_pitch			= i_findpitch(This, This->i_pitchbufend);		/* find pitch */ 
			This->i_poverlap		= This->i_pitch >> 2;					/* OLA 1/4 wavelength */ 
			/* save original last poverlap samples */ 
			memcpy(This->i_lastq, This->i_pitchbufend - This->i_poverlap, This->i_poverlap * sizeof(int)); 
			 
			/* create pitch buffer with 1 period */ 
			This->i_poffset			= 0;								 
			This->i_pitchblen		= This->i_pitch;					 
			This->i_pitchbufstart	= This->i_pitchbufend - This->i_pitchblen; 
 
			i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap); 
			/* update last 1/4 wavelength in history buffer */ 
			convertis(This->i_pitchbufend - This->i_poverlap, &This->i_history[HISTORYLEN(PLCFLAG_16KHZ)-This->i_poverlap], This->i_poverlap); 
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ(PLCFLAG_16KHZ));					/* write synthesized frame to synbuf */ 
			This->pWriteSB += FRAMESZ(PLCFLAG_16KHZ); 
			This->bPrevSyn	= 1; 
		}  
		else if (This->erasecnt == 1 || This->erasecnt == 2) {	/* the pitch buffer must be made longer*/ 
			/* tail of previous pitch estimate */ 
			short	i_tmp[POVERLAPMAX(PLCDEF_16KHZ)]; 
			int		i_saveoffset = This->i_poffset;						/* save offset for OLA */ 
			PLCGetFeSpeech(This, i_tmp, This->i_poverlap);				/* continue with old pitchbuf */ 
		 
			if( This->erasecnt == 1 ){ 
				assert( This->pWriteSB == This->i_synbuf + FRAMESZ(PLCFLAG_16KHZ)); 
			} 
			else{ 
				assert( This->pWriteSB == This->i_synbuf + 2 * FRAMESZ(PLCFLAG_16KHZ)); 
			} 
			 
			/* add periods to the pitch buffer */ 
			This->i_poffset = i_saveoffset; 
			while (This->i_poffset > This->i_pitch) 
				This->i_poffset -= This->i_pitch; 
 
			This->i_pitchblen		+= This->i_pitch;					/* add a period */ 
			This->i_pitchbufstart	 = This->i_pitchbufend - This->i_pitchblen; 
			/* make the 2 or 3 periods periodic*/ 
			i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap); 
			 
			/* overlap add old pitchbuffer with new */ 
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ(PLCFLAG_16KHZ)); 
 
			s_overlapadd(i_tmp, This->pWriteSB, This->pWriteSB, This->i_poverlap); 
			i_scalespeech(This, This->pWriteSB, This->erasecnt); 
			This->pWriteSB += FRAMESZ(PLCFLAG_16KHZ); 
 
		} else if (This->erasecnt > 5) { 
			assert( This->pWriteSB == This->i_synbuf + SYNBUFLEN(PLCFLAG_16KHZ) /**  sizeof( This->i_synbuf[0])*/ ); 
			assert( This->pReadSB  == This->i_synbuf + SYNBUFLEN(PLCFLAG_16KHZ) /**  sizeof( This->i_synbuf[0])*/ ); 
		} else {	/* This->erasecnt == 3, 4, 5*/ 
#if !defined(NDEBUG)
			int tmp = (int)(This->pWriteSB - This->i_synbuf ) / FRAMESZ(PLCFLAG_16KHZ); 
			assert( 2 < tmp && tmp < 6 ); 
#endif/*--- #if !defined(NDEBUG) ---*/
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ(PLCFLAG_16KHZ)); 
			i_scalespeech(This, This->pWriteSB, This->erasecnt); 
			This->pWriteSB += FRAMESZ(PLCFLAG_16KHZ); 
		} 
		This->erasecnt++; 
		frCnt++; 
	} 
	 
	if( bViaHistory ) 
		pWrite	= History_MakeSpace( This, nSam ); 
	else 
		pWrite	= (short *)pOut; 
 
	/* write to pOut*/ 
	if( nZeroSam ){	/* more than 6 10ms-frames are synthesized, some zero samples must be added*/ 
		size_t nNonZeroSam	= nSam - nZeroSam; 
		assert( This->pWriteSB == This->i_synbuf + SYNBUFLEN(PLCFLAG_16KHZ) /**  sizeof( This->i_synbuf[0])*/ ); 
		assert( This->pReadSB  <= This->i_synbuf + SYNBUFLEN(PLCFLAG_16KHZ) /**  sizeof( This->i_synbuf[0])*/ ); 
		//memcpy( pOut, This->pReadSB, nNonZeroSam * sizeof( pOut[0]) ); 
		memcpy( pWrite, This->pReadSB, nNonZeroSam * sizeof( pWrite[0]) ); 
		This->pReadSB	+= nNonZeroSam; 
		assert( This->pReadSB  <=  This->i_synbuf + SYNBUFLEN(PLCFLAG_16KHZ) /**  sizeof( This->i_synbuf[0])*/ ); 
		//pOut			+= nNonZeroSam; 
		pWrite			+= nNonZeroSam; 
		//memset( pOut, 0, nZeroSam * sizeof( pOut[0] ) ); 
		memset( pWrite, 0, nZeroSam * sizeof( pWrite[0] ) ); 
		//pOut			+= nZeroSam; 
		pWrite			+= nZeroSam; 
	} 
	else{ /* no zero samples must be added*/ 
		//memcpy( pOut, This->pReadSB, nSam * sizeof( pOut[0]) ); 
		memcpy( pWrite, This->pReadSB, nSam * sizeof( pWrite[0]) ); 
		This->pReadSB += nSam; 
		assert( This->pReadSB <= This->pWriteSB ); 
	} 
	if( bViaHistory ) 
		History_GiveData( This, pOut, nSam );	// The current data from the history is copied to pOut 
 
#if defined(WRITE_TMP_ARRAYS)
	WriteArrayofShortsToFile( "pOut.dat", pOut, (int)nSam ); 
	WriteArrayofShortsToFile( "synbuf.dat", This->i_synbuf, SYNBUFLEN(PLCFLAG_16KHZ)); 
#endif/*--- #if defined(WRITE_TMP_ARRAYS) ---*/
} 
#if defined(WRITE_TMP_ARRAYS)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int WriteArrayofShortsToFile( const char fName[], const short *buf, int len ){ 
	int i;	 
	FILE * pFile = fopen( fName, "wb" ); 
	if( !pFile ) { printf( "error in fopen (WriteArrayofShortsToFile) !\n" ); return -1; } 
	 
	for( i = 0; i < len; i ++ ) 
		fprintf( pFile, "%d\t%d\n", i, buf[i] ); 
 
	fclose( pFile );	pFile = NULL; 
	return 0; 
}
#endif /*--- #ifdef WRITE_TMP_ARRAYS  ---*/
#endif /*--- #if defined(PCMROUTE_SUPPORT_PLC)  ---*/

#if defined(PLC_TEST)

/*-------------------------------------------------------------------------------------*\
 * Wandelt 8 Bit PCM direkt in 16 Bit - kein zu revbyte Zugriff notwendig
\*-------------------------------------------------------------------------------------*/
const signed short pcmrouter_convpcm_8to16[256] = {
	  -5504,   5504,   -344,    344, -22016,  22016,  -1376,   1376,
	  -2752,   2752,    -88,     88, -11008,  11008,   -688,    688,
	  -7552,   7552,   -472,    472, -30208,  30208,  -1888,   1888,
	  -3776,   3776,   -216,    216, -15104,  15104,   -944,    944,
	  -4480,   4480,   -280,    280, -17920,  17920,  -1120,   1120,
	  -2240,   2240,    -24,     24,  -8960,   8960,   -560,    560,
	  -6528,   6528,   -408,    408, -26112,  26112,  -1632,   1632,
	  -3264,   3264,   -152,    152, -13056,  13056,   -816,    816,
	  -6016,   6016,   -376,    376, -24064,  24064,  -1504,   1504,
	  -3008,   3008,   -120,    120, -12032,  12032,   -752,    752,
	  -8064,   8064,   -504,    504, -32256,  32256,  -2016,   2016,
	  -4032,   4032,   -248,    248, -16128,  16128,  -1008,   1008,
	  -4992,   4992,   -312,    312, -19968,  19968,  -1248,   1248,
	  -2496,   2496,    -56,     56,  -9984,   9984,   -624,    624,
	  -7040,   7040,   -440,    440, -28160,  28160,  -1760,   1760,
	  -3520,   3520,   -184,    184, -14080,  14080,   -880,    880,
	  -5248,   5248,   -328,    328, -20992,  20992,  -1312,   1312,
	  -2624,   2624,    -72,     72, -10496,  10496,   -656,    656,
	  -7296,   7296,   -456,    456, -29184,  29184,  -1824,   1824,
	  -3648,   3648,   -200,    200, -14592,  14592,   -912,    912,
	  -4224,   4224,   -264,    264, -16896,  16896,  -1056,   1056,
	  -2112,   2112,     -8,      8,  -8448,   8448,   -528,    528,
	  -6272,   6272,   -392,    392, -25088,  25088,  -1568,   1568,
	  -3136,   3136,   -136,    136, -12544,  12544,   -784,    784,
	  -5760,   5760,   -360,    360, -23040,  23040,  -1440,   1440,
	  -2880,   2880,   -104,    104, -11520,  11520,   -720,    720,
	  -7808,   7808,   -488,    488, -31232,  31232,  -1952,   1952,
	  -3904,   3904,   -232,    232, -15616,  15616,   -976,    976,
	  -4736,   4736,   -296,    296, -18944,  18944,  -1184,   1184,
	  -2368,   2368,    -40,     40,  -9472,   9472,   -592,    592,
	  -6784,   6784,   -424,    424, -27136,  27136,  -1696,   1696,
	  -3392,   3392,   -168,    168, -13568,  13568,   -848,    848
};

#define ms_to_samples(t, rate)            (((t)* (rate))/1000)
#include <sys/time.h>

unsigned int  XDU_START;
unsigned int  XDU_OFFSET;
#define MIN_OFFSET      500
#define RANDOM           0
/*--------------------------------------------------------------------------------*\
 gcc -Wall -ggdb -O0 pcmroute_plc.c -DPLC_TEST -DMAINTEST -o plc
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    char tmp[256], tmp2[256];
    short *p;
    FILE *fw, *fplc, *fnoplc, *fr;
    int smp_cnt, gsmp_cnt = 0, xdu_start = XDU_START, xdu_offset = XDU_OFFSET, random = RANDOM, XDU_RandOffset = 0, XDU_RandGap = 7; 
    void *outbuf;
    struct timeval ta, te;
    long tta, tte, b16KHz = 0;
    char *file = "test.pcm";
    if(argc > 1) {
        file = argv[1];
    }
    if(argc > 2) {
        b16KHz = atoi(argv[2]) ? 1 : 0;
    }
    if(argc > 4) {
        if(random) {
            XDU_RandOffset = atoi(argv[3]);
            XDU_RandGap    = atoi(argv[4]);
        } else {
            XDU_START  = ms_to_samples(atoi(argv[3]), b16KHz ? 16000 : 8000); 
            XDU_OFFSET = ms_to_samples(atoi(argv[4]), b16KHz ? 16000 : 8000); 
        }
    } else {
        XDU_START  = ms_to_samples(500, b16KHz ? 16000 : 8000); 
        XDU_OFFSET = ms_to_samples(100, b16KHz ? 16000 : 8000); 
    }
    if(random) {
        printf("rand:SampleOffset: %04d+%d Gap %03d\n", XDU_RandOffset, MIN_OFFSET, XDU_RandGap);
        XDU_START   = XDU_RandOffset ? rand() % XDU_RandOffset + MIN_OFFSET : 0;
        XDU_OFFSET  = XDU_RandGap    ? rand() % XDU_RandGap + 1 : 0;
        /*--- printf("SampleOffset: %04d Gap %03d\n", XDU_START, XDU_OFFSET); ---*/
    }
    memset(tmp2, 0, sizeof(tmp2));
    fr = fopen(file, "rb");
    if(fr == NULL) {
        return 1;
    }
    fw     = fopen("plc_result_old.pcm", "wb");
    fplc   = fopen("plc_out_old.pcm", "wb");
    fnoplc = fopen("plc_off_old.pcm", "wb");
    PLCInit(&gPLC[0], 0, b16KHz);

    printf("PLC-StructSize: %ld (%d x Wideband-PLC's)\n", sizeof(gPLC[0]), PCMROUTE_SUPPORT_PLC);
    gettimeofday(&ta, NULL);  
    tta = (ta.tv_sec * 1000) + ta.tv_usec / 1000;  

    for(;;) {
        smp_cnt = fread(tmp, 2, sizeof(tmp) / 2, fr);
        if(smp_cnt == 0) {
            break;
        }
        p = (short *)tmp;
        gsmp_cnt += smp_cnt;
        while(smp_cnt) {
            if(XDU_OFFSET == 0)  {
                xdu_start = smp_cnt;
            }
            if(xdu_start > 0) {
                int tail = xdu_start > smp_cnt ? smp_cnt : xdu_start;
                PLCProcessReceivedSamples(&gPLC[0], tmp, (void **)&outbuf, tail);
                /*--- printf("PLCProcessReceivedSamples: %d %d %d\n", gsmp_cnt, tail, xdu_start); ---*/
                fwrite(tmp, 2, tail, fw);
                if(fnoplc) fwrite(tmp, 2, tail, fnoplc);
                if(fplc) {
                    memset(tmp, 0, tail * 2);
                    fwrite(tmp, 2, tail, fplc);
                }
                xdu_start -= tail;
                smp_cnt   -= tail;
                p         += tail;
            } else {
                if(xdu_offset > 0) {
                    int tail = xdu_offset > smp_cnt ? smp_cnt : xdu_offset;
                    PLCSynthesizeSamples(&gPLC[0], &tmp2, tail);
                    fwrite(tmp2, 2, tail, fw);
                    if(fplc) fwrite(tmp2, 2, tail, fplc);
                    if(fnoplc) {
                        memset(tmp2, 0, tail * 2);
                        fwrite(tmp2, 2, tail, fnoplc);
                    }
                    /*--- printf("PLCSynthesizeSamples: %d %d %d\n", gsmp_cnt, tail, xdu_offset); ---*/
                    xdu_offset -= tail;
                    smp_cnt    -= tail;
                    p          += tail;
                } else {
                    if(random) {
                        XDU_START   = XDU_RandOffset ? rand() % XDU_RandOffset + MIN_OFFSET : 0;
                        XDU_OFFSET  = XDU_RandGap    ? rand() % XDU_RandGap + 1 : 0;
                        /*--- printf("SampleOffset: %04d Gap %03d\n", XDU_START, XDU_OFFSET); ---*/
                    }
                    xdu_offset = XDU_OFFSET, xdu_start = XDU_START;
                }
            }
        }
    }
    gettimeofday(&te, NULL);  
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("plc done samples: %d time %ld msec\n", gsmp_cnt, tte - tta);
    return 0;
}
#endif/*--- #if defined(PLC_TEST) ---*/
