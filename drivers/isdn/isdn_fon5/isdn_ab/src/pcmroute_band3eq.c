/*--------------------------------------------------------------------------------*\

                                3 Band EQ :)
 EQ.H - Header file for 3 band EQ
 (c) Neil C / Etanza Systems / 2K6

 Shouts / Loves / Moans = etanza at lycos dot co dot uk

 This work is hereby placed in the public domain for all purposes, including
 use in commercial applications.

 The author assumes NO RESPONSIBILITY for any problems caused by the use of
 this software.
\*--------------------------------------------------------------------------------*/
#if defined(BANDEQ_TEST)
#define PCMROUTE_SUPPORT_EQUALIZE   1
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <assert.h>
#define DBG_TRC(a)  printf a
#else/*--- #if defined(PLC_TEST) ---*/

#endif /*--- #else ---*//*--- #if defined(BANDEQ_TEST) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

#define DBG_TRC        DBG_ERR

#if defined(PCMROUTE_SUPPORT_EQUALIZE)

#define FRACTION_SHIFT32     10
#include "math_fixplc.h"

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _eqstate {
  /*--- Filter #1 (Low band) ---*/
  real  lf;       // Frequency
  long  f1p0;     // Poles ...
  long  f1p1;    
  long  f1p2;
  long  f1p3;
  /*--- Filter #2 (High band) ---*/
  real  hf;       /*--- Frequency ---*/
  long  f2p0;     /*--- Poles ... ---*/
  long  f2p1;
  long  f2p2;
  long  f2p3;
  /*--- Sample history buffer ---*/
  long  sdm1;     /*--- Sample data minus 1 ---*/
  long  sdm2;     /*---                   2 ---*/
  long  sdm3;     /*---                   3 ---*/
  /*--- Gain Controls ---*/
  real  lg;       /*--- low  gain ---*/
  real  mg;       /*--- mid  gain ---*/
  real  hg;       /*--- high gain ---*/
  unsigned long e_in;
  unsigned long e_out;
  short wb;
  short lowfreq;
  short highfreq;
  real dyn_gain;
};

static struct _eqstate g3Band[PCMROUTE_SUPPORT_EQUALIZE];
static unsigned int g3BandMask;

//---------------------------------------------------------------------------

//----------------------------------------------------------------------------
//
//                                3 Band EQ :)
//
// EQ.C - Main Source file for 3 band EQ
//
// (c) Neil C / Etanza Systems / 2K6
//
// Shouts / Loves / Moans = etanza at lycos dot co dot uk
//
// This work is hereby placed in the public domain for all purposes, including
// use in commercial applications.
//
// The author assumes NO RESPONSIBILITY for any problems caused by the use of
// this software.
//
//----------------------------------------------------------------------------

// NOTES :
//
// - Original filter code by Paul Kellet (musicdsp.pdf)
//
// - Uses 4 first order filters in series, should give 24dB per octave
//
//----------------------------------------------------------------------------
//
#if defined(USE_INT32)
static real vsa = 1; /* Denormal fix */
static real startgain = CONST(0.01); /* dynamic gain */
#else/*--- #if defined(USE_INT32) ---*/
static real vsa  = CONST(1.0 / 4294967295.0); /* Denormal Fix */
#endif/*--- #else ---*//*--- #if defined(USE_INT32) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static real db_tab[] = {
 /*   0 dB: */ CONST(1.000000),
 /*   1 dB: */ CONST(1.122018),
 /*   2 dB: */ CONST(1.258925),
 /*   3 dB: */ CONST(1.412538),
 /*   4 dB: */ CONST(1.584893),
 /*   5 dB: */ CONST(1.778279),
 /*   6 dB: */ CONST(1.995262),
 /*   7 dB: */ CONST(2.238721),
 /*   8 dB: */ CONST(2.511886),
 /*   9 dB: */ CONST(2.818383),
 /*  10 dB: */ CONST(3.162278),
 /*  11 dB: */ CONST(3.548134),
 /*  12 dB: */ CONST(3.981072),
 /*  13 dB: */ CONST(4.466836),
 /*  14 dB: */ CONST(5.011872),
 /*  15 dB: */ CONST(5.623413),
 /*  16 dB: */ CONST(6.309573),
 /*  17 dB: */ CONST(7.079458),
 /*  18 dB: */ CONST(7.943282),
 /*  19 dB: */ CONST(8.912509),
 /*  20 dB: */ CONST(10.000000),
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static real getdbval(signed int gain) {
    if(gain >= 0) {
        if(gain >= (char)(sizeof(db_tab) / sizeof(real))) {
            return db_tab[sizeof(db_tab) / sizeof(real) - 1];
        }
        return db_tab[(unsigned int)gain];
    }
    return (1 << (FRACTION_SHIFT32 * 2)) / getdbval(-gain);
}
/*--------------------------------------------------------------------------------*\
 * gain in dB (-15 ... 15)
\*--------------------------------------------------------------------------------*/
void equalize_setgain(void *_es, char lowgain, char midgain, char highgain) {
    struct _eqstate *es = _es;
    es->lg = getdbval(lowgain);
    es->mg = getdbval(midgain);
    es->hg = getdbval(highgain);
    es->dyn_gain = startgain;
    es->f1p0 = es->f1p1 = es->f1p2 = es->f1p3 = 0;
    es->f2p0 = es->f2p1 = es->f2p2 = es->f2p3 = 0;
    es->sdm1 = es->sdm2 = es->sdm3 = 0;
    es->e_in = es->e_out = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline struct _eqstate *lequalize_getinst(void) {
    unsigned int i;
    for( i = 0; i < PCMROUTE_SUPPORT_EQUALIZE; i++) {
        if((g3BandMask & (1 << i)) == 0) {
            g3BandMask |= (1 << i);
            return &g3Band[i];
        }
    }
    return NULL;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void equalize_freeinst(void *eq_inst) {
    unsigned int i;
    for( i = 0; i < PCMROUTE_SUPPORT_EQUALIZE; i++) {
        if(eq_inst == &g3Band[i]) {
            g3BandMask &= ~(1 << i);
            return;
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void equalize_freeall(void) {
    g3BandMask = 0;
}
/*--------------------------------------------------------------------------------*\
 * change to/from wideband from/to narrowband
\*--------------------------------------------------------------------------------*/
void equalize_change_wb(void *_es, short wb) {
    struct _eqstate *es = (struct _eqstate *)_es; 
    short lowfreq  = es->lowfreq;
    short highfreq = es->highfreq;
    short mixfreq = wb ? 16000 : 8000;

    if(wb == es->wb) {
        return;
    }
    es->wb  = wb;
    if(lowfreq > highfreq) {
        short tmp = lowfreq;
        lowfreq  = highfreq;
        highfreq = tmp;
    }
    highfreq *= wb ? 2 : 1;
    if(highfreq > mixfreq / 4) {
        highfreq = mixfreq / 4;
    }
    es->lf = LONG_TO_REAL(pcmroute_sin(lowfreq, mixfreq)) / (INT16_MAX / 2);
    es->hf = LONG_TO_REAL(pcmroute_sin(highfreq, mixfreq)) / (INT16_MAX / 2);
    es->f1p0 = es->f1p1 = es->f1p2 = es->f1p3 = 0;
    es->f2p0 = es->f2p1 = es->f2p2 = es->f2p3 = 0;
    es->sdm1 = es->sdm2 = es->sdm3 = 0;
    es->e_in = es->e_out = 0;
    DBG_TRC(("equalize_changewb: %p %d %d %d Hz (%d %d)\n", es, lowfreq, highfreq, mixfreq, es->lf, es->hf));
}
/*--------------------------------------------------------------------------------*\
 Set mixfreq to whatever rate your system is using (e.g. 8Khz)
\*--------------------------------------------------------------------------------*/
void *equalize_init(short lowfreq, short highfreq, short wb) {
    struct _eqstate *es = lequalize_getinst();
    short mixfreq = wb ? 16000 : 8000;
    if(es == NULL) {
        return NULL;
    }
    memset(es,0,sizeof(struct _eqstate));
    es->wb       = wb;
    es->lowfreq  = lowfreq;
    es->highfreq = highfreq;
    if(lowfreq > highfreq) {
        unsigned short tmp = lowfreq;
        lowfreq  = highfreq;
        highfreq = tmp;
    }
    highfreq *= wb ? 2 : 1;
    if(highfreq > mixfreq / 4) {
        highfreq = mixfreq / 4;
    }
    /*--- Set Low/Mid/High gains to unity ---*/
    equalize_setgain(es, 0, 0, 0);
    /*--- Calculate filter cutoff frequencies ---*/
#if defined(BANDEQ_TEST)
    REALSET(es->lf, 2 * sin(M_PI * ((double)lowfreq / (double)mixfreq)));
    REALSET(es->hf, 2 * sin(M_PI * ((double)highfreq / (double)mixfreq)));
    printf("%ld %ld\n", es->lf, es->hf);
#endif/*--- #if defined(BANDEQ_TEST) ---*/
    es->lf = LONG_TO_REAL(pcmroute_sin(lowfreq, mixfreq)) / (INT16_MAX / 2);
    es->hf = LONG_TO_REAL(pcmroute_sin(highfreq, mixfreq)) / (INT16_MAX / 2);
    DBG_TRC(("equalize_init: %p %d %d %d Hz (%d %d)\n", es, lowfreq, highfreq, mixfreq, es->lf, es->hf));
    return es;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline short saturate(real damp) {
    if(REAL_TO_LONG(damp) >  32767) return  INT16_MAX;
    if(REAL_TO_LONG(damp) < -32768) return  INT16_MIN;
    return (CONVERT_TOSAMPLE(damp));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
short equalize_do(void *_es, short sample) {
    struct _eqstate *es = _es;
    long l,m,h, lsmp;
    real rl,rm,rh;
    real rsmp;      // Low / Mid / High - Sample Values

    es->e_in += (sample >> 4) * (sample >> 4);
    sample /= 2; /*--- limitieren, da Equalizer ausrasten kann ---*/
    lsmp = (long)sample; 
    /*--- Filter #1 (lowpass) ---*/
    /*--- es->f1p0  += (es->lf * (sample   - es->f1p0)) + vsa; ---*/
    es->f1p0 += REAL_TO_LONG(ADD(MUL_LR(lsmp - es->f1p0, es->lf), vsa));
    /*--- es->f1p1  += (es->lf * (es->f1p0 - es->f1p1)); ---*/
    es->f1p1 += REAL_TO_LONG(MUL_LR(es->f1p0 - es->f1p1, es->lf));
    /*--- es->f1p2  += (es->lf * (es->f1p1 - es->f1p2)); ---*/
    es->f1p2 += REAL_TO_LONG(MUL_LR(es->f1p1 - es->f1p2, es->lf));
    /*--- es->f1p3  += (es->lf * (es->f1p2 - es->f1p3)); ---*/
    es->f1p3 += REAL_TO_LONG(MUL_LR(es->f1p2 - es->f1p3, es->lf)); 
    l         = es->f1p3;
    /*--- Filter #2 (highpass) ---*/
    /*--- es->f2p0  += (es->hf * (sample   - es->f2p0)) + vsa; ---*/
    es->f2p0 += REAL_TO_LONG(ADD(MUL_LR(lsmp - es->f2p0, es->hf), vsa)); 
    /*--- es->f2p1  += (es->hf * (es->f2p0 - es->f2p1)); ---*/
    es->f2p1 += REAL_TO_LONG(MUL_LR(es->f2p0 - es->f2p1, es->hf)); 
    /*--- es->f2p2  += (es->hf * (es->f2p1 - es->f2p2)); ---*/
    es->f2p2 += REAL_TO_LONG(MUL_LR(es->f2p1 - es->f2p2, es->hf)); 
    /*--- es->f2p3  += (es->hf * (es->f2p2 - es->f2p3)); ---*/
    es->f2p3 += REAL_TO_LONG(MUL_LR(es->f2p2 - es->f2p3, es->hf));
    h        = es->sdm3 - es->f2p3;
    /*--- Calculate midrange (signal - (low + high)) ---*/
    m        = es->sdm3 - (h + l);
    /*--- Scale, Combine and store ---*/
    rl       = MUL_LR(l, es->lg);
    rm       = MUL_LR(m, es->mg);
    rh       = MUL_LR(h, es->hg);
    /*--- Shuffle history buffer ---*/
    es->sdm3   = es->sdm2;
    es->sdm2   = es->sdm1;
    es->sdm1   = lsmp;                

    /*--- Return result ---*/
    lsmp = REAL_TO_LONG(ADD3(rl, rm, rh));
    rsmp = MUL_LR(lsmp, es->dyn_gain);
    sample = saturate(rsmp);

    es->e_out += (sample >> 4) * (sample >> 4);
    return sample;
}
/*--------------------------------------------------------------------------------*\
 * Normalisiert den gain
 * SmpCount muss 64 /128 (wb) betragen !!
\*--------------------------------------------------------------------------------*/
void equalize_norm(void *_es) {
    struct _eqstate *es = _es;
    /*--- DBG_TRC(("equalize_norm: %p %ld %ld gain: %ld %s\n", es, es->e_in, es->e_out, es->dyn_gain, es->wb ? "wb" : "")); ---*/
    assert(LIN_TRANSFER_SIZE == (1 << 6) * sizeof(short));
    es->e_out = es->e_out >> (6 + es->wb);
    es->e_in  = es->e_in  >> (6 + es->wb);

    if(es->e_out > es->e_in){
        int step = es->e_out / 2 > es->e_in ? 2 : 1;
        if(es->dyn_gain > CONST(0.01)) {
            es->dyn_gain = SUB(es->dyn_gain, step); 
        }
    } else {
        int step = es->e_in / 2 > es->e_out ? 5 : 2;
        if(es->dyn_gain < CONST(3.0)) {
            es->dyn_gain = ADD(es->dyn_gain, step);
        }
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/

#if defined(BANDEQ_TEST)
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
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
 gcc pcmroute_band3eq.c pcmroute_dtmfgen.c -Wall -DMAINTEST -DPCMROUTE_SUPPORT_DTMFGEN -DBANDEQ_TEST -Wall -ggdb -O0 -lm -o band3eq
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    struct _eqstate *es;
    struct timeval ta, te;
    long tta, tte, i;
    char *file, buf[64];
    short buffer[128];
    long gsmp_cnt = 0;
    FILE *fw1, *fr;
    char lg = 0, mg = 0, hg = 0;

    printf("eqstate-StructSize: %ld\n", sizeof(struct _eqstate));
#if 0 
    for(i =-20 ; i <= 20; i++) {
        printf(" /* %3ld dB: */ CONST(%lf),\n", i, (pow(10, (double)i / 20.0)));
    }
#endif
    if(argc > 1) {
        file = argv[1];
    }
    if(argc > 4) {
        lg = atoi(argv[2]);
        mg = atoi(argv[3]);
        hg = atoi(argv[4]);
    }
    fr = fopen(file, "rb");
    if(fr == NULL) {
        return 1;
    }
    fw1 = fopen("equalized.pcm", "wb");
    if(fw1 == NULL) {
        return 1;
    }
    es = equalize_init( 800, 2000, 0);
    printf("Equalize: %d/%d/%d dB\n", lg, mg, hg); 
    equalize_setgain(es, lg, mg, hg);

    gettimeofday(&ta, NULL);  
    tta = (ta.tv_sec * 1000) + ta.tv_usec / 1000;

    while(fread(buffer, 2, 64, fr) == 64) {
        gsmp_cnt += 64;
        for(i = 0; i < 64; i++) {
            buffer[i] = equalize_do(es, buffer[i]);
        }
        equalize_norm(es);
        fwrite(buffer, 2, 64, fw1);
        gsmp_cnt++;
    }
    gettimeofday(&te, NULL);  
    fclose(fr);
    fclose(fw1);
    display_stat();
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("eqalize done samples: %ld time %ld msec - %s per sample\n", gsmp_cnt, tte - tta, human_time(buf, (double)(tte - tta) / (double)(gsmp_cnt + 1)));
    return 0;
}
#endif/*--- #if defined(BANDEQ_TEST) ---*/
