/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * faster and better plc 
\*--------------------------------------------------------------------------------*/
/*--- #define PLC_STATISTIC ---*/

#if defined(PLC_TEST)

#define PCMROUTE_SUPPORT_16KHZ
#define PCMROUTE_SUPPORT_PLC    2
#define MAX_ROUTING_BUFFERSIZE 128
#define sint32 signed int
#define uint32 unsigned int
#define slong  long long
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#define DBG_ERR(a)  printf a
#define STD_PRINTF(a)  printf a
#else/*--- #if defined(PLC_TEST) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

#endif /*--- #else ---*//*--- #if defined(PLC_TEST) ---*/

/*--- #define DBG_TRC     DBG_ERR ---*/
#define DBG_TRC(arg) 

#if !defined(PCMROUTE_SUPPORT_PLC)
#define PCMROUTE_SUPPORT_PLC 0
#endif/*--- #if !defined(PCMROUTE_SUPPORT_PLC) ---*/

#if PCMROUTE_SUPPORT_PLC > 32
#error plc-instance limit is 32
#endif

#if defined(__DSP__)
/*--- long 40 Bit gross: sonst Multiplikationsueberlauf, gibt es 64 Bit ?? ---*/
#define FRACTION_SHIFT32     11
#else/*--- #if defined(__DSP__) ---*/
#define FRACTION_SHIFT32     13
#endif/*--- #else ---*//*--- #if defined(__DSP__) ---*/

#include "math_fixplc.h"

/*--------------------------------------------------------------------------------*\
The PLC code implements an algorithm similar to the one described in Appendix 1 of G.711.

While good packets are being received, the plc_rx() routine keeps a record of the trailing
section of the known speech signal. If a packet is missed, plc_fillin() is called to produce
a synthetic replacement for the real speech signal. The average mean difference function
(AMDF) is applied to the last known good signal, to determine its effective pitch.
Based on this, the last pitch period of signal is saved. Essentially, this cycle of speech
will be repeated over and over until the real speech resumes. However, several refinements
are needed to obtain smooth pleasant sounding results.

- The two ends of the stored cycle of speech will not always fit together smoothly. This can
  cause roughness, or even clicks, at the joins between cycles. To soften this, the
  1/4 pitch period of real speech preceeding the cycle to be repeated is blended with the last
  1/4 pitch period of the cycle to be repeated, using an overlap-add (OLA) technique (i.e.
  in total, the last 5/4 pitch periods of real speech are used).

- The start of the synthetic speech will not always fit together smoothly with the tail of
  real speech passed on before the erasure was identified. Ideally, we would like to modify
  the last 1/4 pitch period of the real speech, to blend it into the synthetic speech. However,
  it is too late for that. We could have delayed the real speech a little, but that would
  require more buffer manipulation, and hurt the efficiency of the no-lost-packets case
  (which we hope is the dominant case). Instead we use a degenerate form of OLA to modify
  the start of the synthetic data. The last 1/4 pitch period of real speech is time reversed,
  and OLA is used to blend it with the first 1/4 pitch period of synthetic speech. The result
  seems quite acceptable.

- As we progress into the erasure, the chances of the synthetic signal being anything like
  correct steadily fall. Therefore, the volume of the synthesized signal is made to decay
  linearly, such that after 50ms of missing audio it is reduced to silence.

- When real speech resumes, an extra 1/4 pitch period of synthetic speech is blended with the
  start of the real speech. If the erasure is small, this smoothes the transition. If the erasure
  is long, and the synthetic signal has faded to zero, the blending softens the start up of the
  real signal, avoiding a kind of "click" or "pop" effect that might occur with a sudden onset.

    Exemplarische MOS-Werte (mbahr: 9.1.2008)
    (./plcstat EVERS8_in.pcm 0 200 <Aussetzer> )

    200 msec ok 5 msec Aussetzer (2.5 % Verlust)
    Silence:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 3.099  2.969   2.897
    PLC-Fast: P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 3.141  3.032   2.963
    PLC-Old:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 3.038  2.879   2.802

    200 msec ok 10 msec Aussetzer (5 % Verlust)
    Silence:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.998  2.819   2.739
    PLC-Fast: P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 3.065  2.919   2.844
    PLC-Old:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 3.010  2.836   2.758

    200 msec ok 20 msec Aussetzer (10 % Verlust)
    Silence:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.478  2.108   1.938
    PLC-Fast: P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.981  2.793   2.712
    PLC-Old:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.893  2.666   2.575

    200 msec ok 40 msec Aussetzer (20 % Verlust)
    Silence:    P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 1.055  1.174   1.000
    PLC-Fast:   P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.558  2.207   2.057
    PLC-Old:    P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.610  2.274   2.136

    200 msec ok 50 msec Aussetzer (25 % Verlust)
    Silence:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 0.836  1.127   1.000
    PLC-Fast: P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.125  1.738   1.453
    PLC-Old:  P.862 Prediction (Raw MOS, P.862.1, MOS-LQO):  = 2.237  1.844   1.599

    Der alte PLC ist also bei grossen Verlusten (>= 20 %) effektiver.
\*--------------------------------------------------------------------------------*/


#define STATIC static


#if defined(PCMROUTE_SUPPORT_16KHZ)
#define PLCDEF_16KHZ       1    
#define PLCFLAG_16KHZ      (s->b16KHz)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define PLCDEF_16KHZ       0
#define PLCFLAG_16KHZ      0    
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

/*! Minimum allowed pitch (66 Hz) */
#define PLC_PITCH_MIN(b16KHz)      (120 << (b16KHz))
/*! Maximum allowed pitch (200 Hz) */
#define PLC_PITCH_MAX(b16KHz)      (40 << (b16KHz))
/*! Maximum pitch OLA window */
#define PLC_PITCH_OVERLAP_MAX(b16KHz) (PLC_PITCH_MIN(b16KHz) >> 2)
/*! The length over which the AMDF function looks for similarity (20 ms) */
#define CORRELATION_SPAN(b16KHz)   (160 << (b16KHz))
/*! History buffer length. The buffer much also be at leat 1.25 times
    PLC_PITCH_MIN, but that is much smaller than the buffer needs to be for
    the pitch assessment. */
#define PLC_HISTORY_LEN(b16KHz)     (CORRELATION_SPAN(b16KHz) + PLC_PITCH_MIN(b16KHz))

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline short saturate(real damp) {
    if(REAL_TO_LONG(damp) >  32767) return  INT16_MAX;
    if(REAL_TO_LONG(damp) < -32768) return  INT16_MIN;
    return (CONVERT_TOSAMPLE(damp));
}
/*--------------------------------------------------------------------------------*\
    The generic packet loss concealer context.
\*--------------------------------------------------------------------------------*/
struct _plc_state {
    short b16KHz;                    /* wideband-mode */
    short faxmode;                   /* special fax-plc (make a gap from 10 msec)  */
    unsigned short missing_samples;  /* Consecutive erased samples */
    union {
        unsigned short pitch_offset; /* Current offset into pitch period */
        unsigned short fax_gap_countdown;/* gapcountdown for 10 msec  */
    } f1;
    union {
        unsigned short pitch;           /* Pitch estimate */
        unsigned short fax_historycnt;  /* outstanding fax-data */
    } f2;
    long *pitchbuf;                  /* Buffer for a cycle of speech */
    short *history;                  /* History buffer */
    uint32 bufhandle;                /* handle for plcpool */
    unsigned short buf_ptr;          /* Current pointer into the history buffer */
#if defined(PLC_STATISTIC)
    enum { plc_syn_state, plc_rcv_state } statstate;
    unsigned int statleak;
    unsigned int statleaksum;
    unsigned int statleakcnt;
    unsigned int statmaxleak;
    unsigned int statfill;
    unsigned int statfillcnt;
    unsigned int statfillsum;
    unsigned int statmaxoverlap;
    unsigned int statoverlap;
#endif/*--- #if defined(PLC_STATISTIC) ---*/
} gPLC[PCMROUTE_SUPPORT_PLC];


#if PCMROUTE_SUPPORT_PLC == 1 
#if defined(PCMROUTE_SUPPORT_16KHZ)
#error PLC-Pool to small for wideband
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#endif/*--- #if PCMROUTE_SUPPORT_PLC == 1  ---*/

#if PCMROUTE_SUPPORT_PLC  > 32
#error PLC-Pool support  only 32 instances
#endif/*--- #if PCMROUTE_SUPPORT_PLC  > 32 ---*/
/*--------------------------------------------------------------------------------*\
 * pro PLC: 1040 Byte (Wideband: 2 PLC's) + Fix: 564 Byte
\*--------------------------------------------------------------------------------*/
struct _plcbufferpool {
    unsigned int poolmask;
    long pitchbuf[PCMROUTE_SUPPORT_PLC][PLC_PITCH_MIN(0)];
    short history[PCMROUTE_SUPPORT_PLC][PLC_HISTORY_LEN(0)];
    short tmp[PLC_HISTORY_LEN(PLCDEF_16KHZ)];   /*--- fuer normalise_history ---*/
#if !defined(NDEBUG)
    unsigned int magicword;
#endif/*--- #if !defined(NDEBUG) ---*/
} gPLCBufPool;

#define MAGIC_PLC_POOL 0x21131981
/*--------------------------------------------------------------------------------*\
 * Achtung! ALLE PLC-Routinen duerfen nur in einem Kontext verwendet werden!!!
\*--------------------------------------------------------------------------------*/
static inline short *get_plctmpbuf(void) {
    assert(gPLCBufPool.magicword == MAGIC_PLC_POOL);
    return gPLCBufPool.tmp;
}
/*--------------------------------------------------------------------------------*\
 * ret: Handle: 0 -> konnte keinen Buffer allozieren
\*--------------------------------------------------------------------------------*/
STATIC uint32 alloc_plcbuf(int b16KHz, long **pitchbuf, short **history) {
    uint32 chanmask = b16KHz ? 3 : 1;
    int i;
    assert(b16KHz <= 1);

#if !defined(NDEBUG)
    {
    static int start;
    if(start == 0) {
        start = 1;
        gPLCBufPool.magicword = MAGIC_PLC_POOL;
    }
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    assert(gPLCBufPool.magicword == MAGIC_PLC_POOL);
    for(i = 0; i < (PCMROUTE_SUPPORT_PLC) - b16KHz; i++) {
        if((gPLCBufPool.poolmask & (chanmask << i)) == 0) {
            *pitchbuf = gPLCBufPool.pitchbuf[i];
            *history  = gPLCBufPool.history[i];
            memset(gPLCBufPool.pitchbuf[i], 0, PLC_PITCH_MIN(b16KHz));
            memset(gPLCBufPool.history[i], 0,  PLC_HISTORY_LEN(b16KHz));
            gPLCBufPool.poolmask |= (chanmask << i);
            DBG_TRC(("alloc_plcbuf: %s %x %x pitchbuf %p  history %p tmp %p\n", b16KHz ? "16KHz" :"", gPLCBufPool.poolmask, chanmask << i, *pitchbuf, *history, gPLCBufPool.tmp));
            return (chanmask << i);
        }
    }
    DBG_ERR(("alloc_plcbuf: can't alloc %s %x\n", b16KHz ? "16KHz" :"", gPLCBufPool.poolmask));
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC inline void free_plcbuf(uint32 handle) {
    gPLCBufPool.poolmask &= ~handle;
}
/* We do a straight line fade to zero volume in 50 msec when we are filling in for missing data. */
/*--- (1 / att) / 8000 msec ---*/
static real ATTENUATION_INCREMENT    = CONST(0.0025f);         /* Attenuation per sample */
static real ATTENUATION_INCREMENT_16 = CONST(0.0025f / 2);     /* Attenuation per sample */
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void save_history(struct _plc_state *s, short *buf, unsigned int smp) {
    if (smp >= (unsigned int)PLC_HISTORY_LEN(PLCFLAG_16KHZ)) {
        /* Just keep the last part of the new data, starting at the beginning of the buffer */
        memcpy(s->history, buf + smp - PLC_HISTORY_LEN(PLCFLAG_16KHZ), sizeof(short) * PLC_HISTORY_LEN(PLCFLAG_16KHZ));
        s->buf_ptr = 0;
        return;
    }
    if(s->buf_ptr > PLC_HISTORY_LEN(PLCFLAG_16KHZ)) {
        /*--- Wechsel 16 KHz -> 8 KHz ! -> negativer Index!!! ---*/
        s->buf_ptr = 0;
        DBG_TRC(("<%s:PTR_RESET %p>\n", __func__, s));
    }
    if (s->buf_ptr + smp > (unsigned int)PLC_HISTORY_LEN(PLCFLAG_16KHZ)) {
        /* Wraps around - must break into two sections */
        memcpy(s->history + s->buf_ptr, buf, sizeof(short) * (PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->buf_ptr));
        smp -= (PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->buf_ptr);
        memcpy(s->history, buf + (PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->buf_ptr), sizeof(short) * smp);
        s->buf_ptr = smp;
        assert(s->buf_ptr <= PLC_HISTORY_LEN(PLCFLAG_16KHZ));
        return;
    }
    /* Can use just one section */
    memcpy(s->history + s->buf_ptr, buf, sizeof(short) * smp);
    s->buf_ptr += smp;
    assert(s->buf_ptr <= PLC_HISTORY_LEN(PLCFLAG_16KHZ));
}
#if defined(PLC_STATISTIC)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define SAMPLE_TO_MSEC(a, samp_per_msec)  ((a) /  (samp_per_msec))
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void _plc_stat(char *prefix, struct _plc_state *plc) {
        int smp_per_msec = plc->b16KHz ? 16 : 8;
        if(plc->statfillcnt) {
            unsigned int statleakcnt = plc->statleakcnt ? plc->statleakcnt : 1;
            unsigned int statfillcnt = plc->statfillcnt ? plc->statfillcnt : 1;
            STD_PRINTF(("[%s%d][%p] avg good %d gap %d max %d  maxoverlap %d msec\n", prefix, smp_per_msec, plc,
                                                 SAMPLE_TO_MSEC((plc->statfillsum + smp_per_msec / 2) / (statfillcnt) , smp_per_msec),
                                                 SAMPLE_TO_MSEC((plc->statleaksum + smp_per_msec / 2) / (statleakcnt), smp_per_msec),
                                                 SAMPLE_TO_MSEC(plc->statmaxleak, smp_per_msec),
                                                 SAMPLE_TO_MSEC(plc->statmaxoverlap, smp_per_msec)
                      ));
             plc->statfillsum = plc->statfillcnt = 0;
             plc->statleaksum = plc->statleakcnt = 0;
             plc->statmaxleak = plc->statmaxoverlap = 0;
        } else if(plc->statfill) {
            STD_PRINTF(("[%s%d][%p] good %d msec\n", prefix, smp_per_msec, plc, SAMPLE_TO_MSEC(plc->statfill, smp_per_msec)));
            plc->statfill = 0;
        } else if(plc->statleak) {
            STD_PRINTF(("[%s%d][%p] gap %d msec\n", prefix, smp_per_msec,  plc, SAMPLE_TO_MSEC(plc->statleak, smp_per_msec)));
            plc->statleak = 0;
        }
}
#endif/*--- #if defined(PLC_STATISTIC) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void plc_stat() {
#if defined(PLC_STATISTIC)
    int i;
    for(i = 0; i < PCMROUTE_SUPPORT_PLC; i++) {
        _plc_stat("PLC", &gPLC[i]);

    }
#endif/*--- #if defined(PLC_STATISTIC) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void normalise_history(struct _plc_state *s) {

    if (s->buf_ptr) {
        short *tmp = get_plctmpbuf();
        memcpy(tmp, s->history, sizeof(short) * s->buf_ptr);
        memcpy(s->history, s->history + s->buf_ptr, sizeof(short) * (PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->buf_ptr));
        memcpy(s->history + PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->buf_ptr, tmp, sizeof(short) * s->buf_ptr);
        s->buf_ptr = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * len: CORRELATION_SPAN <= 320 acc muss nicht auf overflow getestet werden
\*--------------------------------------------------------------------------------*/
static unsigned short amdf_pitch(int min_pitch, int max_pitch, short *amp, int len) {
    int i, j;
    int acc, min_acc;
    unsigned short pitch;

    pitch = min_pitch;
    min_acc = INT_MAX;
    for (i = max_pitch; i <= min_pitch;  i++) {
        acc = 0;
        for (j = 0;  j < len;  j++) {
            acc += abs(amp[i + j] - amp[j]);
        }
        if (acc < min_acc) {
            min_acc = acc;
            pitch = i;
            /*--- DBG_TRC(("pitchval maxpitch %d(%d) min_pitch %d: %d\n",  max_pitch, acc, min_pitch, pitch)); ---*/
        }
    }
    /*--- DBG_TRC(("pitchval maxpitch %d min_pitch %d: %d\n",  max_pitch, min_pitch, pitch)); ---*/
    return pitch;
}
/*--------------------------------------------------------------------------------*\
 * Testet ob plc_rcv amp modifizieren wird (im Normalfall nicht: umkopieren sparen!)
\*--------------------------------------------------------------------------------*/
static inline int plc_willmodifyamp(struct _plc_state *s) {
    return s->missing_samples;
}
#if 0
/*--------------------------------------------------------------------------------*\
 * Mips-Code very fine :-): 
0000873c <testmultfunc>:
    873c:	00850018 	mult	a0,a1
    8740:	00001012 	mflo	v0
    8744:	00021342 	srl	v0,v0,0xd
    8748:	00001810 	mfhi	v1
    874c:	000324c0 	sll	a0,v1,0x13
    8750:	03e00008 	jr	ra
    8754:	00441025 	or	v0,v0,a0
\*--------------------------------------------------------------------------------*/
real testmultfunc(real a, real b) {
    return MUL(a,b);
}
EXPORT_SYMBOL(testmultfunc);
#endif
/*--------------------------------------------------------------------------------*\
 Process a block of received audio samples for PLC.
 s The packet loss concealer context.
 amp The audio sample buffer.
 smp The number of samples in the buffer
 Achtung! amp wird unter Umstaenden modifiziert
\*--------------------------------------------------------------------------------*/
STATIC void plc_rcv(struct _plc_state *s, short *amp, unsigned int smp) {
    int i;
    unsigned short pitch_overlap, pitchoffset;
    real old_step;
    real new_step;
    real old_weight;
    real new_weight;
    real gain;
    real const1 = CONST(1);
    real const0 = CONST(0);

#if defined(PLC_STATISTIC)
    if(s->statstate == plc_syn_state) {
        s->statstate = plc_rcv_state;
        s->statleaksum += s->statleak;
        s->statleakcnt++;
        if(s->statleak > s->statmaxleak) {
           s->statmaxleak = s->statleak;
        }
        s->statleak = 0;
    }
    s->statfill += smp;
#endif/*--- #if defined(PLC_STATISTIC) ---*/
    assert(smp);
    if(s->missing_samples) {
        real attinc = s->b16KHz ? ATTENUATION_INCREMENT_16 : ATTENUATION_INCREMENT;
        /* Although we have a real signal, we need to smooth it to fit well
           with the synthetic signal we used for the previous block */

        /* The start of the real data is overlapped with the next 1/4 cycle
           of the synthetic data. */
        pitch_overlap = s->f2.pitch >> 2;
        gain = SUB(const1, MUL_LR(s->missing_samples, attinc)); /*--- gain = 1.0f - s->missing_samples*ATTENUATION_INCREMENT; ---*/
        if(IS_NEG(gain)) {
            gain = const0;
        }
        new_step   = RECIPROCAL_TO_REAL(pitch_overlap);          /*--- new_step = 1.0f/pitch_overlap; ---*/
        old_step   = MUL(new_step, gain);                        /*--- old_step = new_step*gain; ---*/
        new_weight = new_step;
        old_weight = MUL(SUB(const1, new_step), gain);           /*--- old_weight = (1.0f - new_step) * gain; ---*/
        pitchoffset = s->f1.pitch_offset;
        assert(pitchoffset < PLC_PITCH_MIN(PLCFLAG_16KHZ));
        if(pitch_overlap > smp) {
            pitch_overlap = smp;
        }
        for(i = 0;  i < pitch_overlap; i++) {
            long val1, val2;
            val1 =  s->pitchbuf[pitchoffset];
            val2 =  (long)amp[i];
            amp[i] = saturate(ADD(MUL_LR(val1, old_weight), MUL_LR(val2, new_weight)));
            if (++pitchoffset >= s->f2.pitch) {
                pitchoffset = 0;
            }
            new_weight = ADD(new_weight, new_step);
            old_weight = SUB(old_weight, old_step);
            if (IS_NEG(old_weight)) {
                /*--- printf("%d: zero\n", i); ---*/
                old_weight = const0;
            }
        }
#if defined(PLC_STATISTIC)
        s->statoverlap += smp;
        if(s->statoverlap > s->statmaxoverlap) {
            s->statmaxoverlap = s->statoverlap;
        }
#endif/*--- #if defined(PLC_STATISTIC) ---*/
        s->f1.pitch_offset = pitchoffset;
        if(s->missing_samples > pitch_overlap) {
            if(old_weight == const0) {
                s->missing_samples = 0;
#if defined(PLC_STATISTIC)
                s->statoverlap         = 0;
#endif/*--- #if defined(PLC_STATISTIC) ---*/
            } else {
                s->missing_samples -= pitch_overlap;
            }
        } else {
            s->missing_samples = 0;
#if defined(PLC_STATISTIC)
                s->statoverlap         = 0;
#endif/*--- #if defined(PLC_STATISTIC) ---*/
        }
        /*--- printf("missing: %d %d %d\n", s->missing_samples, pitch_overlap, old_weight); ---*/
    }
    save_history(s, amp, smp);
}
/*--------------------------------------------------------------------------------*\
 Fill-in a block of missing audio samples.
 s   The packet loss concealer context.
 amp The audio sample buffer.
 smp The number of samples to be synthesised.
\*--------------------------------------------------------------------------------*/
STATIC void plc_synthesized(struct _plc_state *s, short *amp, unsigned int smp) {
    int i;
    unsigned short pitchoffset;
    int pitch_overlap;
    real old_step;
    real new_step;
    real old_weight;
    real new_weight;
    real gain;
    real const1 = CONST(1);
    real const0 = CONST(0);
    real attinc = s->b16KHz ? ATTENUATION_INCREMENT_16 : ATTENUATION_INCREMENT;
    int orig_smp;

#if defined(PLC_STATISTIC)
    if(s->statstate == plc_rcv_state) {
        s->statstate = plc_syn_state;
        s->statfillsum += s->statfill;
        s->statfillcnt++;
        s->statfill    = 0;
    }
    s->statleak += smp;
#endif/*--- #if defined(PLC_STATISTIC) ---*/

    orig_smp = smp;
    if(s->missing_samples == 0) {
        short *hbuf, *hbufprev;
        /* As the gap in real speech starts we need to assess the last known pitch,
           and prepare the synthetic data we will use for fill-in */
        normalise_history(s);
        s->f2.pitch = amdf_pitch(PLC_PITCH_MIN(PLCFLAG_16KHZ), PLC_PITCH_MAX(PLCFLAG_16KHZ), s->history + PLC_HISTORY_LEN(PLCFLAG_16KHZ) - CORRELATION_SPAN(PLCFLAG_16KHZ) - PLC_PITCH_MIN(PLCFLAG_16KHZ), CORRELATION_SPAN(PLCFLAG_16KHZ));
        assert(s->f2.pitch <= PLC_PITCH_MIN(PLCFLAG_16KHZ));
        /* We overlap a 1/4 wavelength */
        pitch_overlap = s->f2.pitch >> 2;
        /* Cook up a single cycle of pitch, using a single of the real signal with 1/4
           cycle OLA'ed to make the ends join up nicely */
        /* The first 3/4 of the cycle is a simple copy */
        hbuf     = &s->history[PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->f2.pitch];
        hbufprev = &s->history[PLC_HISTORY_LEN(PLCFLAG_16KHZ) - 2 * s->f2.pitch];
        for (i = 0;  i < (int)s->f2.pitch - pitch_overlap;  i++) {
            s->pitchbuf[i] = (long)(hbuf[i]);
        }
        /* The last 1/4 of the cycle is overlapped with the end of the previous cycle */
        new_step = RECIPROCAL_TO_REAL(pitch_overlap); /*--- new_step = 1.0f/pitch_overlap; ---*/
        new_weight = new_step;
        for(; i < s->f2.pitch; i++) {
            long val1, val2;
            val1 =  hbuf[i];
            val2 =  hbufprev[i];
            s->pitchbuf[i] = REAL_TO_LONG(ADD(MUL_LR(val1, (SUB(const1, new_weight))), MUL_LR(val2, new_weight)));/*--- s->pitchbuf[i] = val1 *(1.0f - new_weight) + val2 *new_weight; ---*/
            new_weight     = ADD(new_weight, new_step);
        }
        /* We should now be ready to fill in the gap with repeated, decaying cycles
           of what is in pitchbuf */
        gain = const1;
        /* We need to OLA the first 1/4 wavelength of the synthetic data, to smooth
           it into the previous real data. To avoid the need to introduce a delay
           in the stream, reverse the last 1/4 wavelength, and OLA with that. */
        old_step   = new_step;
        new_weight = new_step;
        old_weight = SUB(const1, new_step); /*--- old_weight = 1.0f - new_step; ---*/
        if(pitch_overlap > (int)smp) {
            pitch_overlap = smp;
        }
        for(i = 0;  i < pitch_overlap;  i++) {
            long val1, val2;
            val1 =  s->history[(PLC_HISTORY_LEN(PLCFLAG_16KHZ) - 1) - i]; /*--- reverse last 1/4 wavelength ---*/
            val2 =  s->pitchbuf[i];
            amp[i] = saturate(ADD(MUL_LR(val1, old_weight), MUL_LR(val2, new_weight)));
            new_weight = ADD(new_weight, new_step);
            old_weight = SUB(old_weight, old_step);
            if (IS_NEG(old_weight)) {
                old_weight = const0;
            }
        }
        s->f1.pitch_offset = i;
    } else {
        gain = SUB(const1, MUL_LR(s->missing_samples, attinc)); /*--- gain = 1.0f - s->missing_samples*ATTENUATION_INCREMENT; ---*/
        i = 0;
    }
    pitchoffset = s->f1.pitch_offset;
    for( ; (GT_ZERO(gain)) && (i < (int)smp); i++) {
        amp[i] = CONVERT_TOSAMPLE(MUL_LR(s->pitchbuf[pitchoffset], gain)); /*--- amp[i] = (int16_t) (s->pitchbuf[pitchoffset]*gain); ---*/
        gain   = SUB(gain, attinc);                          /*--- gain -= ATTENUATION_INCREMENT; ---*/
        if(++pitchoffset >= s->f2.pitch) {
            pitchoffset = 0;
        }
    }
    s->f1.pitch_offset = pitchoffset;
    for( ; i < (int)smp; i++) {
        amp[i] = 0;
    }
    /*--- overflow-protection ---*/
    if(s->missing_samples < INT16_MAX) {
        s->missing_samples += orig_smp;
    }
    save_history(s, amp, smp);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _plc_state *plc_init(struct _plc_state *s, short b16KHz, short faxmode) {  
    free_plcbuf(s->bufhandle);
    memset(s, 0, sizeof(*s));

    s->b16KHz  = b16KHz;
    if(b16KHz == 0) {
        s->faxmode = faxmode; 
#if !defined(NDEBUG)
    } else {
        if(faxmode) DBG_ERR(("plc_init: no support for fax-plc and 16 khz\n"));
#endif/*--- #if !defined(NDEBUG) ---*/
    }
    s->bufhandle = alloc_plcbuf(s->b16KHz, &s->pitchbuf, &s->history);
    return s->bufhandle ? s : NULL;
}
#if defined(PLC_TEST)
/*--------------------------------------------------------------------------------*\
 * spezielle Routine um FAX zu handlen: falls es zu Aussetzern kommt, wird
 * eine 10 msec Gap eingefuegt. Theroretisch sollte dies Faxabbrueche verhindern 
 * outbuf: modifizierbarer outbuf
\*--------------------------------------------------------------------------------*/
STATIC short *plc_fax(struct _plc_state *s, short *buf, short *outbuf, unsigned short smp_count, unsigned short smp_countout, uint32 *plc_count) {
    unsigned short zerofill, fill, rest;
    short tail = smp_countout - smp_count;

    /*--- DBG_TRC(("plc_fax: in: %d demand %d\n", smp_count, smp_countout)); ---*/
    if(s->f1.fax_gap_countdown || s->f2.fax_historycnt || (tail > 0)) {
        /*--- gap in Progress oder noch history-Buffer oder zu wenig Daten, dass gap notwendig ---*/
        unsigned short histcnt = min((unsigned short)(PLC_HISTORY_LEN(PLCFLAG_16KHZ) - s->f2.fax_historycnt), smp_count); 
        /*--- DBG_TRC(("plc_fax: save history  oldcnt %d add newcnt %d\n", s->f2.fax_historycnt, histcnt)); ---*/
        if(histcnt) {
            /*--- aktuelle Daten erstmal mal in die History: ---*/
            assert(histcnt == smp_count); /*--- sollte moeglichst nie auftreten ---*/
            memcpy(&s->history[s->f2.fax_historycnt], buf, histcnt * sizeof(short));
            s->f2.fax_historycnt += histcnt;
        }
        zerofill = min(s->f1.fax_gap_countdown, smp_countout);
        /*--- DBG_TRC(("plc_fax: fill zero %d\n", zerofill)); ---*/
        if(zerofill) {
            /*--- outstanding gap: ---*/
            memset(outbuf, 0, zerofill * sizeof(short));
            s->f1.fax_gap_countdown -= zerofill;
        }
        fill = min(s->f2.fax_historycnt, (unsigned short)(smp_countout - zerofill));   
        /*--- DBG_TRC(("plc_fax: fill %d\n", fill)); ---*/
        if(fill) {
            /*--- nach evtl. gap die angesammelten Daten ---*/
            memcpy(&outbuf[zerofill], s->history, fill * sizeof(short));
            s->f2.fax_historycnt -= fill;
            /*--- rest-history normieren: ---*/
            memmove(s->history, &s->history[fill], s->f2.fax_historycnt * sizeof(short));
        }
        rest = smp_countout - (zerofill + fill);
        /*--- DBG_TRC(("plc_fax: rest %d\n", rest)); ---*/
        if(rest) {
            /*--- da ist noch eine Restmenge mit gap zu fuellen ---*/
            memset(&outbuf[zerofill+fill], 0, rest * sizeof(short));
            s->f1.fax_gap_countdown = 80 - rest; /*--- insgesamt 10 msec gap notwendig ---*/
            *plc_count += 1;
        }
        return outbuf;   /*--- out-Buffer ist jetzt dieser ---*/
    }
    return buf;
}
#endif
#if !defined(PLC_TEST)
/*--------------------------------------------------------------------------------------------------------------------*\
 * PCMROUTER-INTERFACE - PCMROUTER-INTERFACE - PCMROUTER-INTERFACE - PCMROUTER-INTERFACE - PCMROUTER-INTERFACE - 
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * dest dürfen nicht identisch sein, dest muss Elements * sizeof(short) Bytes gross sein
 * RetVal: BufferLen in Bytes
\*-------------------------------------------------------------------------------------------------------------------*/
static inline void l_pcm_to_lin(signed short *dest, unsigned char *src, unsigned int smp_cnt) {
    signed short *end = dest + smp_cnt;
    while(dest < end) {
        *dest++ = pcmrouter_convpcm_8to16[*src++]; 
    }
}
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
    if(plc->used) {
        plc->used = 0;
        free_plcbuf(gPLC[plc->bkanal].bufhandle);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_plc(struct _pcmroute_plc *plc, enum _slotparameter *RxCodecParam, unsigned char **rxbuf, unsigned short *rxlen){
    struct _plc_state *plcinst = &gPLC[plc->bkanal];
    unsigned short smp_count, out_len, smp_countout;
    unsigned char rx_pcm, b16KHz;
    short *outbuf;
    short tail, error = 0;

    out_len = pcmroute_getlenbycodecparam(*RxCodecParam, &rx_pcm, &b16KHz);
    smp_count    = rx_pcm ? *rxlen  : *rxlen >> 1;
    smp_countout = rx_pcm ? out_len : out_len >> 1; 
    plc->ts_count++;
#if defined(PCMROUTE_SUPPORT_G722_64)
    if((*RxCodecParam & SAMPLEMATRIX_MASK) == SLOT_G722) {
        /*--- Falls G722-Daten: fehlende Bytes mit 0xFEFE auffuellen ---*/
        tail = (int)smp_countout - (int)smp_count;
        if(tail) {
            plc->plc_count += tail;
            memcpy(plc->outbuf, *rxbuf, smp_count * sizeof(short));
            memset(&plc->outbuf[smp_count], 0xFE, tail * sizeof(short));
            *rxbuf = (unsigned char *)plc->outbuf;
            *rxlen = out_len;
        }
        return;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
    if(*RxCodecParam != plc->CodecParam) {
        if(plc_init(plcinst, b16KHz, (*RxCodecParam & SLOT_FAXPLC) ? 1 : 0 ) == NULL) {
            DBG_ERR(("pcmroute_plc: bkanal=%d slot=%x %s error: can't alloc poolbuffer\n", plc->bkanal, plc->slot, b16KHz ? "16KHz" : ""));
            error = 1;
            plc->plc_count = (unsigned int)-1;
            plc->ts_count  = 0;
        } else {
            plc->CodecParam = (unsigned int)*RxCodecParam;
            DBG_TRC(("pcmroute_plc: init: bkanal=%d slot=%x %s\n", plc->bkanal, plc->slot, b16KHz ? "16KHz" : ""));
            plc->plc_count = 0;
            plc->ts_count  = 0;
        }
        plc->plc_block = b16KHz ? (LIN16KHZ_TRANSFER_SIZE / sizeof(short)) : (LIN_TRANSFER_SIZE / sizeof(short));
    }
    tail = (int)smp_countout - (int)smp_count;
    if(rx_pcm) {
        /*--- linear wandeln ---*/
        l_pcm_to_lin(plc->outbuf, *rxbuf, smp_count);
        outbuf = plc->outbuf;
    } else if(plc_willmodifyamp(plcinst) || tail || error) {
        /*--- rxbuf wird modifiziert oder weniger Samples als erwartet: in den eigenen Buffer kopieren ---*/
        memcpy(plc->outbuf, *rxbuf, smp_count * sizeof(short));
        outbuf = plc->outbuf;
    } else {
        /*--- Daten nur durchschleusen ---*/
        outbuf = (signed short *)*rxbuf;
    }
    if(error && (tail > 0)) {
        /*--- keine buffer aus Pool fuer plc  ---*/
        memset(&plc->outbuf[smp_count], 0, tail * sizeof(short));
    } else if(plcinst->faxmode) {
#if 0
        /*--- momentan deaktiviert, da nicht wirklich gut ---*/
        outbuf = plc_fax(plcinst, outbuf, plc->outbuf, smp_count, smp_countout, &plc->plc_count);
#else
        if(tail) {
            memset(&plc->outbuf[smp_count], 0, tail * sizeof(short));
            plc->plc_count += tail;
            /*--- printk("<fax:%d>", smp_count * 2); ---*/
        }
        out_len = smp_count * sizeof(short); /*--- keine Fillbytes - aber lineare Daten ---*/
#endif/*--- #else ---*/
    } else {
        if(smp_count) {
            /*--- i.d.R. wird hier direkt der PLC-History-Buffer verwendet (umkopieren sparen)! ---*/
            plc_rcv(plcinst, outbuf, smp_count);
            /*--- DBG_TRC(("pcmroute_plc: bkanal=%d slot=%x %s smp=%d\n", plc->bkanal, plc->slot, b16KHz ? "16KHz" : "", smp_count)); ---*/
        }
        if(tail > 0) {
            plc->plc_count += tail;
            plc_synthesized(plcinst, &plc->outbuf[smp_count], tail);
            /*--- DBG_TRC(("pcmroute_plc: bkanal=%d slot=%x %s fill_smp=%d\n", plc->bkanal, plc->slot, b16KHz ? "16KHz" : "", tail)); ---*/
        }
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
    *rxbuf = (unsigned char *)outbuf;
    *rxlen = out_len;
}

#if defined(PLC_TEST)
#define ms_to_samples(t, rate)            (((t)* (rate))/1000)
#include <sys/time.h>

unsigned int  XDU_START;
unsigned int  XDU_OFFSET;
#define MIN_OFFSET      500
#define RANDOM           0
/*--------------------------------------------------------------------------------*\
 * time in msec
\*--------------------------------------------------------------------------------*/
char *human_time(char *buf, double time) {
    if(time < 1e-6) {
        sprintf(buf, "%lf psec", time * 1e9);
    } else if(time < 1e-3) {
        sprintf(buf, "%lf nsec", time * 1e6);
    } else if(time < 1e-0) {
        sprintf(buf, "%lf usec", time * 1e3);
    } else if(time < 1e3) {
        sprintf(buf, "%lf msec", time * 1e0);
    } else {
        sprintf(buf, "%lf sec", time / 1e3);
    }
    return buf;
}
/*--------------------------------------------------------------------------------*\
gcc -Wall -ggdb -O0 pcmroute_fastplc.c -DPLC_TEST -DMAINTEST -o plc 
./plc <infile> <16khzflag> <start> <gap>
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    struct _plc_state plc;
    /*--- struct _plc_state plcfax; ---*/
    char tmp[128], tmp2[128];
    /*--- char faxout[128]; ---*/
    short *p;
    FILE *fw, *fplc, *fnoplc, *fr;
    int smp_cnt, gsmp_cnt = 0, xdu_start = XDU_START, xdu_offset = XDU_OFFSET, random = RANDOM, XDU_RandOffset = 0, XDU_RandGap = 7;
    struct timeval ta, te;
    long tta, tte, b16KHz = 0;
    char *file = "test.pcm";
    if(argc > 1) {
        file = argv[1];
    }
    if(argc > 2) {
        b16KHz = atoi(argv[2]);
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
        XDU_START  = ms_to_samples(250, b16KHz ? 16000 : 8000); 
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
    fw      = fopen("plc_result.pcm", "wb");
    fplc    = fopen("plc_out.pcm", "wb");
    fnoplc  = fopen("plc_off.pcm", "wb");
    plc_init(&plc, b16KHz, 0);
    /*--- plc_init(&plcfax, 0, 1); ---*/

    printf("PLC-StructSize: %ld Pool(%d PLC's) %ld\n", sizeof(struct _plc_state), PCMROUTE_SUPPORT_PLC, sizeof(gPLCBufPool));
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
                if(tail) {
                    plc_rcv(&plc, (short *)p, tail);
                }
                /*--- memset(faxout, 0xAA, sizeof(faxout)); ---*/
                /*--- pfaxout = plc_fax(&plcfax, (short *)tmp, (short *)faxout, tail, sizeof(faxout) / 2, &plccount); ---*/
                /*--- fwrite(pfaxout, 2, sizeof(faxout) / 2, fplcfax); ---*/
                /*--- printf("plc_rcv: %d %d %d\n", gsmp_cnt, tail, xdu_start); ---*/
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
                    plc_synthesized(&plc, (short *)tmp2, tail);
                    fwrite(tmp2, 2, tail, fw);
                    /*--- memset(faxout, 0xAA, sizeof(faxout)); ---*/
                    /*--- pfaxout = plc_fax(&plcfax, NULL, (short *)faxout, 0, tail, &plccount); ---*/
                    /*--- fwrite(pfaxout, 2, tail, fplcfax); ---*/
                    if(fplc) fwrite(tmp2, 2, tail, fplc);
                    if(fnoplc) {
                        memset(tmp2, 0, tail * 2);
                        fwrite(tmp2, 2, tail, fnoplc);
                    }
                    /*--- printf("plc_synthesized: %d %d %d\n", gsmp_cnt, tail, xdu_offset); ---*/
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
    display_stat();
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("plc done samples: %d time %ld msec - %s per sample\n", gsmp_cnt, tte - tta, human_time(tmp, (double)(tte - tta) / (double)(gsmp_cnt + 1)));
    _plc_stat("PLC", &plc);
    return 0;
}
#endif/*--- #if define(PLC_TEST) ---*/

#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
