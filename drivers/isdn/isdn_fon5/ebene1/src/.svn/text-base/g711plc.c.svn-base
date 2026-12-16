/*  
 * Packet Loss Concealment 
 * Integer Version of G.711 Appendix I 
 * 29.09.04 First Version 
 */ 
#if defined(PLC) 
/* #include <memory.h> */ 
#if defined(__linux__)
#include "linux/kernel.h"
#include <linux/string.h>
#include "basetype.h"
#include "e1_priv.h"
#include "blk.h"
#else
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
#include "blk_pcm.h"
#endif/*--- #else ---*/
 
#include "g711plc.h"

#define	PITCH_MIN	40						/* minimum allowed pitch, 200 Hz */ 
#define	PITCHDIFF	(PITCH_MAX - PITCH_MIN) 
#define	NDEC		2						/* 2:1 decimation */ 
#define	CORRLEN		160						/* 20 ms correlation length */ 
#define	CORRBUFLEN	(CORRLEN + PITCH_MAX)	/* correlation buffer length */ 
#define	CORRMINPOWER	((Float)250.)		/* minimum power */ 
#define	EOVERLAPINCR	32					/* end OLA increment per frame, 4 ms */ 
#define	FRAMESZ		80						/* 10 ms at 8 KHz */ 
#define	ATTENFAC	((Float).2)				/* attenuation factor per 10 ms frame */ 
#define	ATTENINCR	(ATTENFAC/FRAMESZ)		/* attenuation per sample */ 
 
// for PLCDoFe_Flexible(). Don't change these! 
#define VIAHISTORY			1	// The reconstructed data is written to the history and pOut data is taken from the history  
#define DIRECTLY_TO_POUT	0	// The reconstructed data is written directly to pOut 
 
static void PLCGetFeSpeech(struct SPLCState *This, short *out, int sz); 
 
#if PLC_CALL ==	FLEXIBLE 
static void PLCOverlapAtEnd_Flexible( struct SPLCState *This, const void *pIn, void *pOut,  size_t nSam); 
/*--- static void PLCAddToHistory_Flexible( struct SPLCState *This, const void *pIn, void *pOut,  size_t nSam, int bSynthetic);  ---*/
static void PLCDoFe_Flexible(		  struct SPLCState *This,				   void *pOut, size_t nSam, int bViaHistory ); 
static void Savespeech_Flexible(	  struct SPLCState *This, const void *pIn, void *pOut,  size_t nSam, int bInputbIs8BitPCM ); 
static short * History_MakeSpace(	  struct SPLCState *This,                               size_t nSam ); 
static void History_GiveData(		  struct SPLCState *This,                  void *pOut,	size_t nSam ); 
static int  CheckIntegrity_SPLCState( struct SPLCState *This ); 

#if WRITE_TMP_ARRAYS 
static int  WriteArrayofShortsToFile( const char fName[], const short *buf, int len ); 
#endif/*--- #if WRITE_TMP_ARRAYS  ---*/
#endif 
 
#ifdef WIN32
#	define DBG_ERR(a)     printf a
#	define CA_PRINTF(a)   printf a
#else
#	define DBG_ERR(a)     printk a
#endif

#define DEBUG_PLC

#ifdef DEBUG_PLC
#	define DBG_TRC        CA_PRINTF 
#else
#	define DBG_TRC(a)
#endif 
 
static int iabs( int i )  
{ 
	int sign = i>>31; 
	return i^sign; 
} 
 
static void convertsi(short *f, int *t, int cnt) 
{ 
	int i; 
	for (i = 0; i < cnt; i++) 
		*t++ = (int)(*f++); 
} 
 
static void convertis(int *f, short *t, int cnt) 
{ 
	int i; 
	for (i = 0; i < cnt; i++) 
		*t++ = (short)(*f++); 
} 
 
#if PLC_CALL == BASED_ON_10MSFRAMES	 
static void savespeech(short *history, short *s) 
{ 
	/* s = SS, history = HHhhhhhhhh */ 
	/* make room for new signal */ 
	memmove(history, &history[FRAMESZ], (HISTORYLEN - FRAMESZ) * sizeof history[0]); 
	/* s = SS, history = hhhhhhhh__ */ 
	/* copy in the new frame */ 
	memcpy(&history[HISTORYLEN - FRAMESZ], s, FRAMESZ * sizeof history[0]); 
	/* s = SS, history = hhhhhhhhSS */ 
	/* copy out the delayed frame */ 
	memcpy(s, &history[HISTORYLEN - FRAMESZ - POVERLAPMAX], FRAMESZ * sizeof history[0]); 
	/* s = hS, history = hhhhhhhhSS */ 
} 
#endif 
 
#if PLC_CALL == FLEXIBLE	 
static void Savespeech_Flexible( struct SPLCState *This, const void *pIn, void *pOut, size_t nSam, int bInputbIs8BitPCM ){ 
	short *history	= This->i_history; 
	WIN32ASSERT( HISTORYLEN > nSam ); 
	/* s = SS, history = HHhhhhhhhh */ 
	/* make room for new signal */ 
	memmove(history, &history[nSam], (HISTORYLEN - nSam) * sizeof history[0]); 
	/* s = SS, history = hhhhhhhh__ */ 
	/* copy in the new frame */ 
	if( bInputbIs8BitPCM ) 
		Block_PCM8to16( &history[HISTORYLEN - nSam], (unsigned char*)pIn, (unsigned int)nSam ); 
	else 
		memcpy(&history[HISTORYLEN - nSam], (short*)pIn, nSam * sizeof history[0]); 
	/* s = SS, history = hhhhhhhhSS */ 
	/* copy out the delayed frame */ 
	if( This->bOutputIs8BitPCMA == OUTPUT_PCMA_8BIT ){ 
		Block_PCM16to8( (unsigned char*)pOut, &history[HISTORYLEN - nSam - POVERLAPMAX], (unsigned int)nSam * sizeof(short) ); 
	} 
	else{ 
		memcpy( pOut, &history[HISTORYLEN - nSam - POVERLAPMAX], nSam * sizeof history[0] ); 
		WIN32ASSERT( This->bOutputIs8BitPCMA == OUTPUT_LIN_16BIT ); 
	} 
	/* s = hS, history = hhhhhhhhSS */ 
} 
#endif 
 
#if PLC_CALL == FLEXIBLE	 
// makes space for new data in the history by shifting to the left 
static short * History_MakeSpace( struct SPLCState *This, size_t nSam ){ 
	short *history	= This->i_history; 
	WIN32ASSERT( HISTORYLEN > nSam ); 
	/* s = SS, history = HHhhhhhhhh */ 
	/* make room for new signal */ 
	memmove(history, &history[nSam], (HISTORYLEN - nSam) * sizeof history[0]); 
	/* s = SS, history = hhhhhhhh__ */ 
	return &history[HISTORYLEN - nSam]; 
} 
#endif 
 
#if PLC_CALL == FLEXIBLE	 
// writes the current data to the output pointer 
static void History_GiveData( struct SPLCState *This, void *pOut, size_t nSam ){ 
	short *history	= This->i_history; 
	WIN32ASSERT( HISTORYLEN > nSam ); 
	/* s = SS, history = hhhhhhhhSS */ 
	/* copy out the delayed frame */ 
	if( This->bOutputIs8BitPCMA == OUTPUT_PCMA_8BIT ){ 
		Block_PCM16to8( (unsigned char*)pOut, &history[HISTORYLEN - nSam - POVERLAPMAX], (unsigned int)nSam * sizeof(short) ); 
	} 
	else{ 
		memcpy( (short *)pOut, &history[HISTORYLEN - nSam - POVERLAPMAX], nSam * sizeof history[0] ); 
		WIN32ASSERT( This->bOutputIs8BitPCMA == OUTPUT_LIN_16BIT ); 
	} 
	/* s = hS, history = hhhhhhhhSS */ 
} 
#endif 
 
 
 
/* required in BASED_ON_10MSFRAMES and FLEXIBLE*/ 
static void i_overlapadd(int *l, int *r, int *o, int cnt) 
{ 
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
 
/* required in BASED_ON_10MSFRAMES and FLEXIBLE*/ 
static void s_overlapadd(short *l, short *r, short *o, int cnt) 
{ 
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
 
#if PLC_CALL ==	BASED_ON_10MSFRAMES 
static void i_overlapaddatend(short *s, short *f, int cnt, int erasecnt) 
{ 
	int i, t; 
	int gain = 0; 
	int lw = cnt-1; 
	int rw = 1; 
 
	if (erasecnt < 6) 
		gain = 5 - (erasecnt - 1); 
 
	for (i = 0; i < cnt; i++) { 
		t = (lw * f[i]*gain/5 + rw * s[i])/cnt; 
#if 0 
		/* no overflow */ 
		     if (t >  32767) t =  32767; 
		else if (t < -32768) t = -32768; 
#endif 
		s[i] = (short)t; 
		lw --; 
		rw ++; 
	} 
} 
#endif 
 
 
#if PLC_CALL ==	FLEXIBLE 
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
 
#if WRITE_TMP_ARRAYS 
	if( !(This->bInputIs8BitPCMA) ) 
		WriteArrayofShortsToFile( "01_speech.dat", pIn, (int)nSam ); 
#endif 
 
	if( !This->bOverlapAtEndPending ){			/* continue an unfinished Rx ramp-up*/ 
		olen	= This->i_poverlap + (This->erasecnt - 1) * EOVERLAPINCR; 
		WIN32ASSERT( olen > 0 ); 
		if (olen > FRAMESZ) 
			olen = FRAMESZ; 
		PLCDoFe_Flexible( This, (void*)This->i_overlapbuf, olen, DIRECTLY_TO_POUT ); 
 
		This->pReadSB	= This->i_synbuf; 
		This->pWriteSB	= This->i_synbuf; 
		This->erasecnt	= 0; 
#if WRITE_TMP_ARRAYS 
		WriteArrayofShortsToFile( "02_i_overlapbuf.dat", This->i_overlapbuf, olen ); 
#endif 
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
		WIN32ASSERT( This->olaAtEndPos < This->olaAtEndLen ); 
	} 
 
	if( This->bInputIs8BitPCMA ){	/* input 8 bit PCMA*/ 
		for( i = olaPos; i < olaPos + nOLASam; i++ ){ 
			/*t = ( lw * This->i_overlapbuf[i] + rw * ((short*)pIn)[i - olaPos] ) / olen;  */ 
			t = ( lw * This->i_overlapbuf[i] + rw * PCM8toLinPCM16( ((unsigned char*)pIn)[i - olaPos] ) ) / olen;  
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
		WIN32ASSERT( nOLASam <= (int)nSam ); 
		if( nSam - nOLASam ) 
			Block_PCM8to16( &pHist[ i - olaPos ], &((unsigned char *)pIn)[i - olaPos ], (unsigned int)( ( nSam - nOLASam ) ) ); 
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
		if( This->bOutputIs8BitPCMA ) 
			DBG_ERR( ( "In PLCOverlapAtEnd_Flexible(): input linear and output PCMA is not allowed!\n" ) ); 
 
		/* copy the remaining unchanged input data to the out buffer */ 
		WIN32ASSERT( nOLASam <= (int)nSam ); 
		if( nSam - nOLASam ) 
			memcpy( &pHist[ i - olaPos ], &((short*)pIn)[i - olaPos ], ( nSam - nOLASam ) * sizeof( *pHist ) ); 
	} 
 
	History_GiveData( This, pOut, nSam );	// The current data from the history is copied to pOut 
 
#if WRITE_TMP_ARRAYS 
	WriteArrayofShortsToFile( "03_speech.dat", pHist, (int)nSam ); 
#endif 
} 
#endif 
 
 
 
 
 
/* required in BASED_ON_10MSFRAMES and FLEXIBLE */ 
static void i_scalespeech(short *out, int erasecnt) 
{ 
	int i, g; 
	int index = FRAMESZ * (5-(erasecnt - 1)); 
	for (i = 0; i < FRAMESZ; i++) { 
		g = 32767 * index / (5*FRAMESZ); 
		out[i] = (short)((out[i] * g)>>15); 
		index--; 
	} 
} 
 
/* required in BASED_ON_10MSFRAMES and FLEXIBLE */ 
/* ADMF simpler as cross correllation */ 
static int i_findpitch(int *i_pitchbufend) 
{ 
	int	i, j, k; 
	int	bestmatch; 
	int	bestcorr, bestscale; 
	int	corr, corrscale;		/* correlation Q15 */ 
	int	*rp;		/* segment to match */ 
	int	*l = i_pitchbufend - CORRLEN; 
	int	*r = i_pitchbufend - CORRBUFLEN; 
 
	/* coarse search */ 
	rp = r; 
	bestmatch = 0; 
	bestcorr = 0; 
	bestscale = 0; 
	for (i = 0; i < CORRLEN; i += NDEC) { 
		bestcorr += iabs(rp[i] - l[i])>>bestscale; 
		if( bestcorr & 0x80000000 ) { 
			bestcorr = (bestcorr>>1) & 0x7fffffff; 
			bestscale++; 
		} 
	} 
	/* NDEC=2, PITCHDIFF=80 */  
	rp = r; 
	for( j = NDEC; j <= PITCHDIFF; j+=NDEC ) { 
		corr = 0; 
		corrscale = 0; 
		for (i = 0; i < CORRLEN; i += NDEC) { 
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
	if (k > PITCHDIFF) 
		k = PITCHDIFF; 
	rp = &r[j]; 
	bestcorr = 0; 
	bestscale = 0; 
	for (i = 0; i < CORRLEN; i++) { 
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
		for (i = 0; i < CORRLEN; i++) { 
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
	return PITCH_MAX - bestmatch; 
} 
 
/* required in BASED_ON_10MSFRAMES and FLEXIBLE */ 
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
 
 
#if PLC_CALL ==	BASED_ON_10MSFRAMES 
void PLCAddToHistory(struct SPLCState *This, short *s, size_t nSamples) 
{ 
/* TODO: Sauber! */ 
	while(nSamples >= FRAMESZ) { 
		if (This->erasecnt) { 
			short   i_overlapbuf[FRAMESZ]; 
			/* 
			* longer erasures require longer overlaps 
			* to smooth the transition between the synthetic 
			* and real signal. 
			*/ 
			int olen = This->i_poverlap + (This->erasecnt - 1) * EOVERLAPINCR; 
			if (olen > FRAMESZ) 
				olen = FRAMESZ; 
 
#ifdef  G711_USE_CNG_OF_PLC 
			if( This->CNGDecoderState.bActive ) { 
				CNGDecode(&This->CNGDecoderState,i_overlapbuf, olen); 
				This->CNGDecoderState.bActive = 0; 
			} 
			else { 
				PLCGetFeSpeech(This,i_overlapbuf, olen); 
			} 
#else 
			PLCGetFeSpeech(This,i_overlapbuf, olen); 
#endif 
			i_overlapaddatend(s, i_overlapbuf, olen, This->erasecnt); 
 
			This->erasecnt = 0; 
		} 
		savespeech(This->i_history, s); 
 
		nSamples	-= FRAMESZ; 
		s			+= FRAMESZ; 
	} 
#ifdef WIN32 
	if(nSamples) puts("PLC-Problem: Empfang muss n*10ms sein!"); 
#endif 
} 
#endif 
 
#if PLC_CALL == FLEXIBLE & 0
/* version for flexible approach (i.e. PLC function is called with a flexible number of required samples)*/ 
static void PLCAddToHistory_Flexible( struct SPLCState *This, const void *pIn, void *pOut, size_t nSam, int bSynthetic ){ 
	if( bSynthetic ) 
		Savespeech_Flexible( This, pIn, pOut, nSam, INPUT_LIN_16BIT );	 
	else 
		if( !bSynthetic && (This->erasecnt || This->bOverlapAtEndPending) ){ 
			/* the nSam samples are received samples. These are the first received samples after synthesized samples */ 
			/*  ( This->erasecnt != 0 ) or they are part of the transition from synthesized to received samples */ 
			/*  ( This->bOverlapAtEndPending != 0 )*/ 
			PLCOverlapAtEnd_Flexible( This, pIn, pOut, nSam ); 
			This->bPrevSyn	= 0; 
		} 
		else 
			Savespeech_Flexible( This, pIn, pOut, nSam, This->bInputIs8BitPCMA );	 
 
#if WRITE_TMP_ARRAYS 
	WriteArrayofShortsToFile( "00_history.dat", This->i_history, HISTORYLEN ); 
#endif 
} 
 
#endif 
 
 
 
#ifdef  G711_USE_CNG_OF_PLC 
static void PLCDoCNG(struct SPLCState *This, short *i_out, size_t pSamplesOut) 
{ 
	if (This->erasecnt == 0) { 
		short i_tmp[POVERLAPMAX]; 
		This->i_poverlap = POVERLAPMAX; 
		/* generate POVERLAPMAX CNG Data in i_tmp */ 
		CNGDecode(&This->CNGDecoderState,i_tmp,This->i_poverlap); 
		/* fade-in of CNG into delayed data */ 
		s_overlapadd(&This->i_history[HISTORYLEN-POVERLAPMAX], i_tmp, i_out, POVERLAPMAX); 
	}  
	/* generate FRAMESZ CNG Data in i_out */ 
	CNGDecode(&This->CNGDecoderState,i_out,pSamplesOut); 
	/*--- This->erasecnt++; ---*/ 
	/*--- savespeech(This->i_history, i_out); ---*/ 
} 
#endif 
 
#if PLC_CALL ==	BASED_ON_10MSFRAMES 
void PLCDoFe(struct SPLCState *This, short *i_out, size_t *pSamplesOut) 
{ 
/* TODO: Sauber! */ 
	const size_t nSamplesMax = *pSamplesOut; 
	*pSamplesOut = 0; 
	while(*pSamplesOut + FRAMESZ <= nSamplesMax) { 
		if (This->erasecnt == 0) { 
			convertsi(This->i_history, This->i_pitchbuf, HISTORYLEN);		/* get history */ 
			This->i_pitch			= i_findpitch(This->i_pitchbufend);		/* find pitch */ 
			This->i_poverlap		= This->i_pitch >> 2;					/* OLA 1/4 wavelength */ 
 
			/* save original last poverlap samples */ 
			memcpy(This->i_lastq, This->i_pitchbufend - This->i_poverlap, This->i_poverlap * sizeof(int)); 
			 
			/* create pitch buffer with 1 period */ 
			This->i_poffset			= 0;								 
			This->i_pitchblen		= This->i_pitch;					 
			This->i_pitchbufstart	= This->i_pitchbufend - This->i_pitchblen; 
 
			i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap); 
			/* update last 1/4 wavelength in history buffer */ 
			convertis(This->i_pitchbufend - This->i_poverlap, &This->i_history[HISTORYLEN-This->i_poverlap], This->i_poverlap); 
			PLCGetFeSpeech(This, i_out, FRAMESZ);						/* get synthesized speech */ 
		}  
		else if (This->erasecnt == 1 || This->erasecnt == 2) {	/* the pitch buffer must be made longer*/ 
			/* tail of previous pitch estimate */ 
			short	i_tmp[POVERLAPMAX]; 
			int		i_saveoffset = This->i_poffset;						/* save offset for OLA */ 
			PLCGetFeSpeech(This, i_tmp, This->i_poverlap);				/* continue with old pitchbuf */ 
			 
			/* add periods to the pitch buffer */ 
			This->i_poffset = i_saveoffset; 
			while (This->i_poffset > This->i_pitch) 
				This->i_poffset -= This->i_pitch; 
 
			This->i_pitchblen		+= This->i_pitch;					/* add a period */ 
			This->i_pitchbufstart	 = This->i_pitchbufend - This->i_pitchblen; 
			i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap); 
			 
			/* overlap add old pitchbuffer with new */ 
			PLCGetFeSpeech(This, i_out, FRAMESZ); 
			s_overlapadd(i_tmp, i_out, i_out, This->i_poverlap); 
			i_scalespeech(i_out, This->erasecnt); 
 
		}  
		else if (This->erasecnt > 5) { 
			memset(i_out, 0, FRAMESZ * sizeof(short)); 
		}  
		else { 
			PLCGetFeSpeech(This, i_out, FRAMESZ); 
			i_scalespeech(i_out, This->erasecnt); 
		} 
		This->erasecnt++; 
		savespeech(This->i_history, i_out); 
 
		*pSamplesOut += FRAMESZ; 
		i_out += FRAMESZ; 
	} 
} 
#endif 
 
/* Initialize the struct needed for PLC */ 
/* 16 bit linear: bInputIs8BitPCMA = 0, 8 bit PCMA: bInputIs8BitPCMA = 1 */ 
int PLCInit( struct SPLCState *This, int bInputIs8BitPCMA, int bOutputIs8BitPCMA  ) {  
    memset((void*)This, 0, sizeof(struct SPLCState));
#ifdef  G711_USE_CNG_OF_PLC 
	CNGDecoderInit(&This->CNGDecoderState); 
#endif 
	if( !bInputIs8BitPCMA && bOutputIs8BitPCMA ){ 
		This->bValid = 0; 
		DBG_ERR( ( "PLCInit(): input linear and output PCMA is not allowed!\n" ) ); 
		return 0; 
	} 
	This->magicWord	= PCL_MAGICWORD; 
	This->bValid	= 1; 
 
	This->erasecnt = 0; 
	This->i_pitchbufend = &This->i_pitchbuf[HISTORYLEN]; 
	memset(This->i_history, 0, HISTORYLEN * sizeof This->i_history[0]); 
 
#if PLC_CALL == FLEXIBLE 
	This->bPrevSyn				= 0;				 
	memset( This->i_synbuf, 0, SYNBUFLEN * sizeof This->i_synbuf[0] ); 
	This->pReadSB				= This->i_synbuf;				 
	This->pWriteSB				= This->i_synbuf; 
	memset( This->i_overlapbuf, 0, FRAMESZ * sizeof This->i_overlapbuf[0] ); 
	This->bOverlapAtEndPending	= 0;	 
	This->olaAtEndPos			= 0;			 
	This->olaAtEndLen			= 0;			 
	This->bIncompleteRxRampUp	= 0; 
	This->bInputIs8BitPCMA		= bInputIs8BitPCMA; 
	This->bOutputIs8BitPCMA		= bOutputIs8BitPCMA; 
#endif 
	return 1; 
} 
 
static int CheckIntegrity_SPLCState( struct SPLCState *This ){ 
	if( !This  ){ 
		DBG_ERR( ( "CheckIntegrity_SPLCState(): Null pointer\n" ) ); 
		return 0; 
	} 
	if( !This->bValid ){ 
		DBG_ERR( ( "CheckIntegrity_SPLCState(): bValid = 0\n" ) ); 
		return 0; 
	} 
	if( This->magicWord != PCL_MAGICWORD ){ 
		DBG_ERR( ( "CheckIntegrity_SPLCState(): magic word corrupt\n" ) ); 
		return 0; 
	} 
	return 1; 
} 
 
 
#if PLC_CALL ==	FLEXIBLE 
/*	Process samples which were received and which don't need to to synthesized be the PLC algorithm. 
	The function receives nSam samples in the buffer pOut, puts them into the history buffer and  
	writes nSam Samples to pOut. The intention is to delay received samples by using the history buffer. */ 
void PLCProcessReceivedSamples(	struct SPLCState *This, const void *pIn, void *pOut, size_t nSam ){ 
	if( !CheckIntegrity_SPLCState( This ) ){  
		DBG_ERR( ( "PLCProcessReceivedSamples(): struct SPLCState invalid\n" ) ); 
		return; 
	} 
	if( /*!bSynthetic &&*/ (This->erasecnt || This->bOverlapAtEndPending) ){ 
		/* the nSam samples are received samples. These are the first received samples after synthesized samples */ 
		/*  ( This->erasecnt != 0 ) or they are part of the transition from synthesized to received samples */ 
		/*  ( This->bOverlapAtEndPending != 0 )*/ 
		PLCOverlapAtEnd_Flexible( This, pIn, pOut, nSam ); 
		This->bPrevSyn	= 0; 
	} 
	else 
		Savespeech_Flexible( This, pIn, pOut, nSam, This->bInputIs8BitPCMA );	 
 
#	if WRITE_TMP_ARRAYS 
	WriteArrayofShortsToFile( "00_history.dat", This->i_history, HISTORYLEN ); 
#	endif 
} 
 
#endif 
 
 
#if PLC_CALL == FLEXIBLE  
/*	nSam samples are synthesized by the PLC algorithm. They are written to pOut. */ 
void PLCSynthesizeSamples( struct SPLCState *This, void *pOut, size_t nSam ){ 
	if( !CheckIntegrity_SPLCState( This ) ){  
		DBG_ERR( ( "PLCSynthesizeSamples(): struct SPLCState invalid\n" ) ); 
		return; 
	} 
	PLCDoFe_Flexible( This, pOut, nSam, VIAHISTORY ); 
} 
#endif 
 
#if PLC_CALL == FLEXIBLE 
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
 
	WIN32ASSERT( !(posW % FRAMESZ) ); 
	WIN32ASSERT( !(SYNBUFLEN % FRAMESZ) ); 
	WIN32ASSERT( posW <= SYNBUFLEN ); 
 
	/* determine number of 10ms-frames to be synthesized*/ 
	if( nextPosR > posW ){		/* new frames are needed*/ 
		if( nextPosR > SYNBUFLEN ) 
			nZeroSam	= nextPosR - SYNBUFLEN; 
 
		if( nextPosR >= SYNBUFLEN )					/* The number nSam of samples to be synthesized exceeds the */ 
			nNewFrames	= (int)  ( SYNBUFLEN - posW ) / FRAMESZ ;	/*  number of remaining samples in the synthbuf*/ 
		else 
			if( ( nextPosR - posW ) % FRAMESZ == 0 ) 
				nNewFrames	= (int)( nextPosR - posW ) / FRAMESZ;			 
			else 
				nNewFrames	= (int)( nextPosR - posW ) / FRAMESZ + 1;		 
	} 
	else{ 
		/* no new frames are needed												*/ 
	} 
	 
	/* synthesize required 10ms-frames and write them to synbuf (This->pWriteSB)*/ 
	while( frCnt < nNewFrames ){ 
		if (This->erasecnt == 0) { 
			WIN32ASSERT( This->pWriteSB == This->i_synbuf ); 
			WIN32ASSERT( This->pReadSB  == This->i_synbuf ); 
			convertsi(This->i_history, This->i_pitchbuf, HISTORYLEN);		/* get history */ 
			This->i_pitch			= i_findpitch(This->i_pitchbufend);		/* find pitch */ 
			This->i_poverlap		= This->i_pitch >> 2;					/* OLA 1/4 wavelength */ 
			/* save original last poverlap samples */ 
			memcpy(This->i_lastq, This->i_pitchbufend - This->i_poverlap, This->i_poverlap * sizeof(int)); 
			 
			/* create pitch buffer with 1 period */ 
			This->i_poffset			= 0;								 
			This->i_pitchblen		= This->i_pitch;					 
			This->i_pitchbufstart	= This->i_pitchbufend - This->i_pitchblen; 
 
			i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap); 
			/* update last 1/4 wavelength in history buffer */ 
			convertis(This->i_pitchbufend - This->i_poverlap, &This->i_history[HISTORYLEN-This->i_poverlap], This->i_poverlap); 
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ);					/* write synthesized frame to synbuf */ 
			This->pWriteSB += FRAMESZ; 
			This->bPrevSyn	= 1; 
		}  
		else if (This->erasecnt == 1 || This->erasecnt == 2) {	/* the pitch buffer must be made longer*/ 
			/* tail of previous pitch estimate */ 
			short	i_tmp[POVERLAPMAX]; 
			int		i_saveoffset = This->i_poffset;						/* save offset for OLA */ 
			PLCGetFeSpeech(This, i_tmp, This->i_poverlap);				/* continue with old pitchbuf */ 
		 
			if( This->erasecnt == 1 ){ 
				WIN32ASSERT( This->pWriteSB == This->i_synbuf + FRAMESZ ); 
			} 
			else{ 
				WIN32ASSERT( This->pWriteSB == This->i_synbuf + 2 * FRAMESZ ); 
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
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ); 
 
			s_overlapadd(i_tmp, This->pWriteSB, This->pWriteSB, This->i_poverlap); 
			i_scalespeech(This->pWriteSB, This->erasecnt); 
			This->pWriteSB += FRAMESZ; 
 
		}  
		else if (This->erasecnt > 5) { 
			WIN32ASSERT( This->pWriteSB == This->i_synbuf + SYNBUFLEN /**  sizeof( This->i_synbuf[0])*/ ); 
			WIN32ASSERT( This->pReadSB  == This->i_synbuf + SYNBUFLEN /**  sizeof( This->i_synbuf[0])*/ ); 
		}  
		else{	/* This->erasecnt == 3, 4, 5*/ 
#			ifdef WIN32 
			int tmp = (int)(This->pWriteSB - This->i_synbuf ) / FRAMESZ; 
				WIN32ASSERT( 2 < tmp && tmp < 6 ); 
#			endif 
 
			PLCGetFeSpeech(This, This->pWriteSB, FRAMESZ); 
			i_scalespeech(This->pWriteSB, This->erasecnt); 
			This->pWriteSB += FRAMESZ; 
 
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
		WIN32ASSERT( This->pWriteSB == This->i_synbuf + SYNBUFLEN /**  sizeof( This->i_synbuf[0])*/ ); 
		WIN32ASSERT( This->pReadSB  <= This->i_synbuf + SYNBUFLEN /**  sizeof( This->i_synbuf[0])*/ ); 
		//memcpy( pOut, This->pReadSB, nNonZeroSam * sizeof( pOut[0]) ); 
		memcpy( pWrite, This->pReadSB, nNonZeroSam * sizeof( pWrite[0]) ); 
		This->pReadSB	+= nNonZeroSam; 
		WIN32ASSERT( This->pReadSB  <=  This->i_synbuf + SYNBUFLEN /**  sizeof( This->i_synbuf[0])*/ ); 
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
		WIN32ASSERT( This->pReadSB <= This->pWriteSB ); 
	} 
	if( bViaHistory ) 
		History_GiveData( This, pOut, nSam );	// The current data from the history is copied to pOut 
 
#if WRITE_TMP_ARRAYS 
	WriteArrayofShortsToFile( "pOut.dat", pOut, (int)nSam ); 
	WriteArrayofShortsToFile( "synbuf.dat", This->i_synbuf, SYNBUFLEN ); 
#endif 
} 
#endif 
 
 
#if PLC_CALL ==	FLEXIBLE 
#	ifdef WIN32 
#       ifdef WRITE_TMP_ARRAYS 
int WriteArrayofShortsToFile( const char fName[], const short *buf, int len ){ 
	int i;	 
	FILE * pFile = fopen( fName, "wb" ); 
	if( !pFile ) { printf( "error in fopen (WriteArrayofShortsToFile) !\n" ); return -1; } 
	 
	for( i = 0; i < len; i ++ ) 
		fprintf( pFile, "%d\t%d\n", i, buf[i] ); 
 
	fclose( pFile );	pFile = NULL; 
	return 0; 
} 
#       endif
#	endif 
#endif 
 
 
#ifdef  G711_USE_CNG_OF_PLC 
void PLCCNGDecoderLoad( struct SPLCState *This, const unsigned char *payload, size_t payload_len ) 
{ 
	CNGDecoderLoad(&This->CNGDecoderState,payload,payload_len); 
    if( !This->CNGDecoderState.bActive ) {
        This->erasecnt=0;
    }
} 
#endif 

#endif/*--- #if defined(PLC)  ---*/
