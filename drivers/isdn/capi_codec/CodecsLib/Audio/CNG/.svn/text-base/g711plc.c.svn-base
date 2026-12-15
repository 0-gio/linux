/* 
 * Packet Loss Concealment
 * Integer Version of G.711 Appendix I
 * 29.09.04 First Version
 */

#ifdef __KERNEL__
#include <linux/string.h>
#else
#include <memory.h>
#include <string.h>
#endif
#ifdef WIN32
#include <stdio.h>
#endif

#include "g711plc.h"

#define	PITCH_MIN	40		/* minimum allowed pitch, 200 Hz */
#define	PITCHDIFF	(PITCH_MAX - PITCH_MIN)
#define	NDEC		2		/* 2:1 decimation */
#define	CORRLEN		160		/* 20 ms correlation length */
#define	CORRBUFLEN	(CORRLEN + PITCH_MAX) /* correlation buffer length */
#define	CORRMINPOWER	((Float)250.)	/* minimum power */
#define	EOVERLAPINCR	32		/* end OLA increment per frame, 4 ms */
#define	FRAMESZ		80		/* 10 ms at 8 KHz */
#define	ATTENFAC	((Float).2)	/* attenuation factor per 10 ms frame */
#define	ATTENINCR	(ATTENFAC/FRAMESZ) /* attenuation per sample */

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

static void PLCGetFeSpeech(struct SPLCState *This, short *out, int sz)
{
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

void PLCInit( struct SPLCState *This ) {
    memset(This,0,sizeof (struct SPLCState));
	CNGDecoderInit(&This->CNGDecoderState);
	This->erasecnt = 0;
	This->i_pitchbufend = &This->i_pitchbuf[HISTORYLEN];
	memset(This->i_history, 0, HISTORYLEN * sizeof This->i_history[0]);
}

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
			if( This->CNGDecoderState.bActive ) {
                CNGDecode(&This->CNGDecoderState,i_overlapbuf, olen);
                This->CNGDecoderState.bActive = 0;
			}
			else {
                PLCGetFeSpeech(This,i_overlapbuf, olen);
			}
			i_overlapaddatend(s, i_overlapbuf, olen, This->erasecnt);
			This->erasecnt = 0;
		}
		savespeech(This->i_history, s);

		nSamples -= FRAMESZ;
		s += FRAMESZ;
	}
#ifdef WIN32
	if(nSamples)  puts("PLC-Problem: Empfang muss n*10ms sein!");
#endif
}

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
	//This->erasecnt++;
	//savespeech(This->i_history, i_out);
}

void PLCDoFe(struct SPLCState *This, short *i_out, size_t *pSamplesOut)
{
/* TODO: Sauber! */
	const size_t nSamplesMax = *pSamplesOut;
	*pSamplesOut = 0;
	while(*pSamplesOut + FRAMESZ <= nSamplesMax) {
		if( This->CNGDecoderState.bActive ) {
			PLCDoCNG(This, i_out, FRAMESZ);
		}
		else 
		{
			if (This->erasecnt == 0) {
				convertsi(This->i_history, This->i_pitchbuf, HISTORYLEN); /* get history */
				This->i_pitch = i_findpitch(This->i_pitchbufend);	/* find pitch */
				This->i_poverlap = This->i_pitch >> 2;	/* OLA 1/4 wavelength */
				/* save original last poverlap samples */
				memcpy(This->i_lastq, This->i_pitchbufend - This->i_poverlap, This->i_poverlap * sizeof(int));
				This->i_poffset = 0;		/* create pitch buffer with 1 period */
				This->i_pitchblen = This->i_pitch;
				This->i_pitchbufstart = This->i_pitchbufend - This->i_pitchblen;
				i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap);
				/* update last 1/4 wavelength in history buffer */
				convertis(This->i_pitchbufend - This->i_poverlap, &This->i_history[HISTORYLEN-This->i_poverlap], This->i_poverlap);
				PLCGetFeSpeech(This, i_out, FRAMESZ);	/* get synthesized speech */
			} else if (This->erasecnt == 1 || This->erasecnt == 2) {
				/* tail of previous pitch estimate */
				short i_tmp[POVERLAPMAX];
				int i_saveoffset = This->i_poffset;	/* save offset for OLA */
				PLCGetFeSpeech(This, i_tmp, This->i_poverlap);	/* continue with old pitchbuf */
				/* add periods to the pitch buffer */
				This->i_poffset = i_saveoffset;
				while (This->i_poffset > This->i_pitch)
					This->i_poffset -= This->i_pitch;
				This->i_pitchblen += This->i_pitch;		/* add a period */
				This->i_pitchbufstart = This->i_pitchbufend - This->i_pitchblen;
				i_overlapadd(This->i_lastq, This->i_pitchbufstart - This->i_poverlap, This->i_pitchbufend - This->i_poverlap, This->i_poverlap);
				/* overlap add old pitchbuffer with new */
				PLCGetFeSpeech(This, i_out, FRAMESZ);
				s_overlapadd(i_tmp, i_out, i_out, This->i_poverlap);
				i_scalespeech(i_out, This->erasecnt);
			} else if (This->erasecnt > 5) {
				memset(i_out, 0, FRAMESZ * sizeof(short));
			} else {
				PLCGetFeSpeech(This, i_out, FRAMESZ);
				i_scalespeech(i_out, This->erasecnt);
			}
		}
    	This->erasecnt++;
		savespeech(This->i_history, i_out);

		*pSamplesOut += FRAMESZ;
		i_out += FRAMESZ;
	}
}

void PLCCNGDecoderLoad( struct SPLCState *This, const unsigned char *payload, size_t payload_len )
{
	CNGDecoderLoad(&This->CNGDecoderState,payload,payload_len);
	if( !This->CNGDecoderState.bActive ) {
		This->erasecnt=0;
	}
}

int PLCIsCNGActive(struct SPLCState *This)
{
	return CNGActive(&This->CNGDecoderState);
}
