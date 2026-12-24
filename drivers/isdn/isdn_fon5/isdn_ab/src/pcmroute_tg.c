/*--------------------------------------------------------------------------------*\
 * Tongeneratoren
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/string.h>
#include "zugriff.h"
#endif/*--- #if defined(__KERNEL__) ---*/

#if !defined(MAINTEST)
#include "capidef.h"
#include "blk_priv.h"
#include "blk.h"

extern unsigned char Troja_Country;
unsigned char MOH_BUFFER[MOH_BUFFER_SIZE];
#else/*--- #if !defined(MAINTEST) ---*/
#include <string.h>
#include <assert.h>
#include "../src/capidef.h"
#define unlikely(a)     (a)
unsigned char Troja_Country;
#endif/*--- #if !defined(MAINTEST) ---*/

#if CONFIG_FBOX_UBIK2 == 4 
#include <linux/pcmroute.h>
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include "pcmroute.h"
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
/*--------------------------------------------------------------------------------*\
 * bei Abtastrate von 8 KHz
\*--------------------------------------------------------------------------------*/
static signed short sinus_5hz_14000[] = {
         13,     68,    123,    178,    233,    288,    343,    398,    453,    508,    563,    618,    673,    728,    783,    837,
        892,    947,   1002,   1057,   1112,   1167,   1221,   1276,   1331,   1386,   1440,   1495,   1550,   1604,   1659,   1713,
       1768,   1822,   1877,   1931,   1986,   2040,   2095,   2149,   2203,   2258,   2312,   2366,   2420,   2474,   2528,   2583,
       2637,   2691,   2744,   2798,   2852,   2906,   2960,   3013,   3067,   3121,   3174,   3228,   3281,   3335,   3388,   3441,
       3495,   3548,   3601,   3654,   3707,   3760,   3813,   3866,   3919,   3972,   4024,   4077,   4129,   4182,   4234,   4287,
       4339,   4391,   4444,   4496,   4548,   4600,   4652,   4703,   4755,   4807,   4858,   4910,   4961,   5013,   5064,   5115,
       5166,   5217,   5268,   5319,   5370,   5421,   5472,   5522,   5573,   5623,   5673,   5724,   5774,   5824,   5874,   5923,
       5973,   6023,   6073,   6122,   6171,   6221,   6270,   6319,   6368,   6417,   6466,   6515,   6563,   6612,   6660,   6708,
       6757,   6805,   6853,   6901,   6948,   6996,   7044,   7091,   7138,   7186,   7233,   7280,   7327,   7374,   7420,   7467,
       7513,   7560,   7606,   7652,   7698,   7744,   7789,   7835,   7881,   7926,   7971,   8016,   8061,   8106,   8151,   8196,
       8240,   8285,   8329,   8373,   8417,   8461,   8505,   8548,   8592,   8635,   8678,   8721,   8764,   8807,   8850,   8892,
       8935,   8977,   9019,   9061,   9103,   9145,   9186,   9228,   9269,   9310,   9351,   9392,   9433,   9473,   9513,   9554,
       9594,   9634,   9674,   9713,   9753,   9792,   9831,   9871,   9909,   9948,   9987,  10025,  10064,  10102,  10140,  10178,
      10215,  10253,  10290,  10327,  10364,  10401,  10438,  10474,  10511,  10547,  10583,  10619,  10655,  10690,  10726,  10761,
      10796,  10831,  10866,  10900,  10935,  10969,  11003,  11037,  11071,  11104,  11138,  11171,  11204,  11237,  11270,  11302,
      11335,  11367,  11399,  11431,  11462,  11494,  11525,  11556,  11587,  11618,  11649,  11679,  11709,  11739,  11769,  11799,
      11828,  11858,  11887,  11916,  11944,  11973,  12001,  12030,  12058,  12086,  12113,  12141,  12168,  12195,  12222,  12249,
      12275,  12302,  12328,  12354,  12380,  12405,  12431,  12456,  12481,  12506,  12530,  12555,  12579,  12603,  12627,  12650,
      12674,  12697,  12720,  12743,  12766,  12788,  12810,  12833,  12854,  12876,  12898,  12919,  12940,  12961,  12982,  13002,
      13022,  13042,  13062,  13082,  13102,  13121,  13140,  13159,  13177,  13196,  13214,  13232,  13250,  13268,  13285,  13302,
      13319,  13336,  13353,  13369,  13386,  13402,  13417,  13433,  13448,  13464,  13479,  13493,  13508,  13522,  13536,  13550,
      13564,  13578,  13591,  13604,  13617,  13630,  13642,  13654,  13666,  13678,  13690,  13701,  13712,  13723,  13734,  13745,
      13755,  13765,  13775,  13785,  13794,  13804,  13813,  13822,  13830,  13839,  13847,  13855,  13863,  13870,  13878,  13885,
      13892,  13899,  13905,  13911,  13917,  13923,  13929,  13934,  13940,  13945,  13949,  13954,  13958,  13963,  13967,  13970,
      13974,  13977,  13980,  13983,  13986,  13988,  13990,  13992,  13994,  13996,  13997,  13998,  13999,  14000,  14000,  14000,
      14000
};
/*--------------------------------------------------------------------------------*\
 * 5 Hz-Schritte
\*--------------------------------------------------------------------------------*/
#define QUANT_FREQ(a) (((a)+3) / 5)
#define SINTAB_QUADRANT() (sizeof(sinus_5hz_14000)/ sizeof(short) -1)
#define SINTAB(a) (sinus_5hz_14000[a])

/*--------------------------------------------------------------------------------*\
 * aktuell nur vielfache von 33 Hz + Modulationgrad: m= U(NF) / U(T) = 0.8
\*--------------------------------------------------------------------------------*/
static signed short sinus_33hz[] = {
        116,    581,   1046,   1510,   1974,   2435,   2896,   3354,   3810,   4264,   4714,   5162,   5606,   6046,   6483,   6915,
       7342,   7764,   8182,   8593,   9000,   9400,   9793,  10180,  10561,  10934,  11300,  11659,  12009,  12352,  12686,  13012,
      13329,  13638,  13937,  14227,  14507,  14778,  15038,  15289,  15529,  15760,  15979,  16188,  16386,  16573,  16749,  16914,
      17067,  17210,  17340,  17459,  17567,  17662,  17746,  17818,  17878,  17926,  17962,  17986,  17998,  
      18000
};
#define TG_MODULATION  0x8000
#define QUANTMODULATION_FREQ(a) (TG_MODULATION | ((a)+ 33 / 2) / 33)
#define SINMODULATION_TAB_QUADRANT() (sizeof(sinus_33hz)/ sizeof(short) -1)
#define SINMODULATION_TAB(a) (sinus_33hz[a])
#define MODULATION_MAXAMPLITUDE() sinus_33hz[SINMODULATION_TAB_QUADRANT()]
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _toneinst {
    unsigned short freqcount[2];
    unsigned int msec_countdown;
    unsigned int table_idx;
    unsigned int prepared;
    short tone_buf[LIN_TRANSFER_SIZE / sizeof(short)];
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _tonetable {
    unsigned int msec;           /*--- 0 Dauerton ---*/
    unsigned short freq[2];
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _tonetable dialtone_std[] = {
    {  msec: 0, {QUANT_FREQ(425), 0 }}  /*--- 425 HZ Dauerton ---*/
};
static struct _tonetable tone450[] = {
    {  msec: 0, {QUANT_FREQ(450), 0 }}  /*--- 450 HZ Dauerton ---*/
};
static struct _tonetable tonemixed[] = {
    {  msec: 0, {QUANT_FREQ(450), QUANT_FREQ(425) }}  /*--- 425 + 450 HZ Dauerton ---*/
};
/*--- Italien: 425 200 ms ON / 200 ms OFF / 600 ms ON / 1000 ms OFF ---*/
static struct _tonetable dialtone_it[] = {
    {  msec: 200,  {QUANT_FREQ(425), 0 }},
    {  msec: 200,  {QUANT_FREQ(  0), 0 }},
    {  msec: 600,  {QUANT_FREQ(425), 0 }},
    {  msec: 1000, {QUANT_FREQ(  0), 0 }}
};
/*--- Suedafrika: 400 x 33  ---*/
static struct _tonetable dialtone_sa[] = {
    {  msec: 0,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33)}},
};
/*--- Italien: 425 350 ms ON / 350 ms OFF / 650 ms ON / 650 ms OFF ---*/
static struct _tonetable dialtone_cz[] = {
    {  msec: 350,  {QUANT_FREQ(425), 0 }},
    {  msec: 350,  {QUANT_FREQ(  0), 0 }},
    {  msec: 650,  {QUANT_FREQ(425), 0 }},
    {  msec: 650,  {QUANT_FREQ(  0), 0 }}
};
/*--- UK: 350 Hz + 440 Hz Dauerton ---*/
static struct _tonetable dialtone_gb[] = {
    {  msec: 0, {QUANT_FREQ(350), QUANT_FREQ(440)}} /*--- UK: 350 Hz + 440 Hz Dauerton ---*/
};
/*--- Mazedonien: 425 200 ms ON / 300 ms OFF / 700 ms ON / 800 ms OFF ---*/
static struct _tonetable dialtone_maz[] = {
    {  msec: 200,  {QUANT_FREQ(425), 0 }},
    {  msec: 300,  {QUANT_FREQ(  0), 0 }},
    {  msec: 700,  {QUANT_FREQ(425), 0 }},
    {  msec: 800,  {QUANT_FREQ(  0), 0 }}
};
#define dialtone_gr dialtone_maz

/*--- Mazedonien: 400 ms ON / 40 ms OFF ---*/
static struct _tonetable specialdialtone_maz[] = {
    {  msec: 400,  {QUANT_FREQ(425), 0 }},
    {  msec:  40,  {QUANT_FREQ(  0), 0 }},
};
/*--- Suedafrika: 400 x 33  4 x 250 ms ON/OFF, dann normaler Dialtone (siehe specialdialtone_rxfree_slotdata) ---*/
static struct _tonetable specialdialtone_sa[] = {
    {  msec: 250,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33) }},
    {  msec: 250,  {QUANT_FREQ(  0), 0 }},
    {  msec: 250,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33) }},
    {  msec: 250,  {QUANT_FREQ(  0), 0 }},
    {  msec: 250,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33) }},
    {  msec: 250,  {QUANT_FREQ(  0), 0 }},
    {  msec: 250,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33) }},
    {  msec: 250,  {QUANT_FREQ(  0), 0 }},
};
/*--------------------------------------------------------------------------------*\
    Oesterreich:
    f1 + f2
    340 < f1 < 425 Hz
    400 < f2 < 450 Hz
    f2 - f1 > 25 Hz
\*--------------------------------------------------------------------------------*/
#define specialdialtone_oest  dialtone_gb

/*--- Italien: 100 ms ON / 100 ms OFF / 100 ms ON / 100 ms OFF/ 100 ms ON / 500 ms OFF ---*/ 
/*--- Duration 3 seconds (this is equal to 3 tone repetitions) ---*/
static struct _tonetable specialdialtone_it[] = {
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 500,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 500,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 100,  {QUANT_FREQ(  0), 0 }},
    {  msec: 100,  {QUANT_FREQ(425), 0 }},
    {  msec: 500,  {QUANT_FREQ(  0), 0 }}
};
/*--- signal/pause: 1000 msec /4000 msec ---*/
static struct _tonetable alerttone_std[] = {
    {  msec: 1000,  {QUANT_FREQ(425), 0 }},
    {  msec: 4000,  {QUANT_FREQ(  0), 0 }}
};
/*--- Ungarn: signal/pause: 1250 msec /3750 msec ---*/
static struct _tonetable alerttone_hun[] = {
    {  msec: 1250,  {QUANT_FREQ(425), 0 }},
    {  msec: 3750,  {QUANT_FREQ(  0), 0 }}
};
/*--- UK: 400 msec on 200 msec off 400 msec on 2000 msec off ---*/
static struct _tonetable alerttone_gb[] = {
    {  msec:  400,  {QUANT_FREQ(400), QUANT_FREQ(450)}},
    {  msec:  200,  {QUANT_FREQ(  0), 0 }},
    {  msec:  400,  {QUANT_FREQ(400), QUANT_FREQ(450)}},
    {  msec: 2000,  {QUANT_FREQ(  0), 0 }}
};
/*--- Suedafrika: 400 x 33  ---*/
static struct _tonetable alerttone_sa[] = {
    {  msec: 400,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33)}},
    {  msec: 200,  {QUANT_FREQ(  0), 0 }},
    {  msec: 400,  {QUANT_FREQ(400), QUANTMODULATION_FREQ(33)}},
    {  msec:2000,  {QUANT_FREQ(  0), 0 }},
};
static struct _tonetable fallbackbusytone_std[] = {
    {  msec: 100, {QUANT_FREQ(950), 0 }},
    {  msec:  50, {QUANT_FREQ(  0), 0 }},
    {  msec: 100, {QUANT_FREQ(700), 0 }},
    {  msec:  50, {QUANT_FREQ(  0), 0 }},
    {  msec: 100, {QUANT_FREQ(950), 0 }},
    {  msec:4100, {QUANT_FREQ(  0), 0 }}
};
/*--- Standard: 425 Hz signal/pause: 500 msec / 500 msec ---*/
static struct _tonetable busytone_std[] = {
    {  msec: 500,  {QUANT_FREQ(425), 0 }},
    {  msec: 500,  {QUANT_FREQ(  0), 0 }}
};
/*--- Finnland/Ungarn: 425 Hz signal/pause: 300 msec / 300 msec ---*/
static struct _tonetable busytone_hun[] = {
    {  msec: 300,  {QUANT_FREQ(425), 0 }},
    {  msec: 300,  {QUANT_FREQ(  0), 0 }}
};
#define busytone_fin busytone_hun
#define busytone_gr busytone_hun

/*--- UK: signal/pause 400 Hz: 375 msec / 375 msec ---*/
static struct _tonetable busytone_gb[] = {
    {  msec: 375,  {QUANT_FREQ(400), 0 }},
    {  msec: 375,  {QUANT_FREQ(  0), 0 }}
};

/*--- Oesterreich: signal/pause 425 Hz: 400 msec / 400 msec ---*/
static struct _tonetable busytone_oest[] = {
    {  msec: 400,  {QUANT_FREQ(425), 0 }},
    {  msec: 400,  {QUANT_FREQ(  0), 0 }}
};
/*--- Oesterreich: signal/pause 425 Hz: 200 msec / 200 msec (Gassenbesetzt) ---*/
static struct _tonetable fastbusytone_oest[] = {
    {  msec: 200,  {QUANT_FREQ(425), 0 }},
    {  msec: 200,  {QUANT_FREQ(  0), 0 }}
};
/*--- Oesterreich: Special Internal Tone ---*/
static struct _tonetable sitone_oest[] = {
    {  msec:  330,  {QUANT_FREQ( 950), 0 }},
    {  msec:  330,  {QUANT_FREQ(1450), 0 }},
    {  msec:  330,  {QUANT_FREQ(1850), 0 }},
    {  msec: 1000,  {QUANT_FREQ(   0), 0 }}
};
/*--- Hansenet Posquit: 200ms with 850Hz + 10%, 40ms pause, 200ms with 1320Hz + 10%, 40ms pause, 200ms with 1560Hz ---*/
static struct _tonetable posquit_hn[] = {
    {  msec:  200,  {QUANT_FREQ( 850), 0 }},
    {  msec:   40,  {QUANT_FREQ(   0), 0 }},
    {  msec:  200,  {QUANT_FREQ(1320), 0 }},
    {  msec:   40,  {QUANT_FREQ(   0), 0 }},
    {  msec:  200,  {QUANT_FREQ(1560), 0 }},
    {  msec: 1000,  {QUANT_FREQ(   0), 0 }}
};
/*--- Hansenet Negquit: 1 loop, 400ms with 1320Hz, 40ms pause, 800ms with 850Hz ---*/
static struct _tonetable negquit_hn[] = {
    {  msec: 400,   {QUANT_FREQ(1320), 0 }},
    {  msec:  40,   {QUANT_FREQ(   0), 0 }},
    {  msec: 800,   {QUANT_FREQ( 850), 0 }},
    {  msec: 10000, {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }},
    {  msec: 500,   {QUANT_FREQ( 425), 0 }},
    {  msec: 500,   {QUANT_FREQ(   0), 0 }}
};
/*--- der Weckton ---*/
static struct _tonetable wakeup_tone[] = {
    /*--- ueberlagert mit Besetzt-Tone wegen AB (soll gleich wieder Disconnecten) ---*/
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(425) }},
    {  msec: 200,  {QUANT_FREQ(950), QUANT_FREQ(  0) }},
    {  msec: 50,   {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 200,  {QUANT_FREQ(950), QUANT_FREQ(  0) }},
    {  msec: 50,   {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 200,  {QUANT_FREQ(750), QUANT_FREQ(425) }},
    {  msec: 50,   {QUANT_FREQ(  0), QUANT_FREQ(425) }},
    {  msec: 200,  {QUANT_FREQ(750), QUANT_FREQ(425) }},
    {  msec: 50,   {QUANT_FREQ(  0), QUANT_FREQ(425) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(425) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(425) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(  0) }},
    {  msec: 500,  {QUANT_FREQ(  0), QUANT_FREQ(425) }}
};

/*--------------------------------------------------------------------------------*\
 * cos oder sin
\*--------------------------------------------------------------------------------*/
static inline signed short freqval(unsigned short tonefreq, unsigned short *startfreq, int cosinus) {
    unsigned int actfreq;
    if(tonefreq == 0) {
        /*--- DC-frei ---*/
        return 0;
    }
    actfreq = *startfreq;
    *startfreq += tonefreq;
    if(*startfreq >= (SINTAB_QUADRANT() * 4)) {
        *startfreq -= (SINTAB_QUADRANT() * 4);
    }
    /*--- actfreq = *startfreq; ---*/
    /*--- printf("freqval(%d, %d, %ld)\n", tonefreq, actfreq, SINTAB_QUADRANT()); ---*/
    if(cosinus == 0) {
        if(actfreq < SINTAB_QUADRANT()) {
            return SINTAB(actfreq);  /*--- erste Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 2)) {
            /*--- printf("quad2(%d, %d)\n", 2 * SINTAB_QUADRANT() - actfreq, SINTAB(2 * SINTAB_QUADRANT() - actfreq)); ---*/
            return SINTAB(2 * SINTAB_QUADRANT() - actfreq); /*--- zweite Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 3)) {
            /*--- printf("quad3(%d)\n", actfreq - (2 * SINTAB_QUADRANT())); ---*/
            return -SINTAB(actfreq - (2 * SINTAB_QUADRANT()));  /*--- dritte Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 4)) {
            /*--- printf("quad4(%d)\n", 4 * SINTAB_QUADRANT() - actfreq); ---*/
            return -SINTAB(4 * SINTAB_QUADRANT() - actfreq); /*--- vierte Quadrant ---*/
        }
    } else {
        if(actfreq <= SINTAB_QUADRANT()) {
            return SINTAB(SINTAB_QUADRANT() - actfreq); /*--- erster Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 2)) {
            return -SINTAB(actfreq - SINTAB_QUADRANT());  /*--- zweiter Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 3)) {
            /*--- printf("quad3(%d)\n", actfreq - (2 * SINTAB_QUADRANT())); ---*/
            return -SINTAB(3 * SINTAB_QUADRANT() - actfreq); /*--- dritter Quadrant ---*/
        } else if(actfreq < (SINTAB_QUADRANT() * 4)) {
            /*--- printf("quad4(%d)\n", 4 * SINTAB_QUADRANT() - actfreq); ---*/
            return SINTAB(actfreq - 3 * SINTAB_QUADRANT());  /*--- vierter Quadrant ---*/
        }
    }
    assert(0);
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * cos()
\*--------------------------------------------------------------------------------*/
static inline signed short freqmodulationval(unsigned short tonefreq, unsigned short *startfreq) {
    unsigned int actfreq;
    if(tonefreq == 0) {
        /*--- DC-frei ---*/
        return 0;
    }
    actfreq = *startfreq;
    *startfreq += tonefreq;
    if(*startfreq >= (SINMODULATION_TAB_QUADRANT() * 4)) {
        *startfreq -= (SINMODULATION_TAB_QUADRANT() * 4);
    }
    /*--- actfreq = *startfreq; ---*/
    /*--- printf("freqval(%d, %d, %ld)\n", tonefreq, actfreq, SINMODULATION_TAB_QUADRANT()); ---*/
    if(actfreq < SINMODULATION_TAB_QUADRANT()) {
        return SINMODULATION_TAB(SINMODULATION_TAB_QUADRANT() - actfreq); /*--- erster Quadrant ---*/
    } else if(actfreq < (SINMODULATION_TAB_QUADRANT() * 2)) {
        /*--- printf("quad2(%d, %d)\n", 2 * SINMODULATION_TAB_QUADRANT() - actfreq, SINMODULATION_TAB(2 * SINMODULATION_TAB_QUADRANT() - actfreq)); ---*/
        return -SINMODULATION_TAB(actfreq - SINMODULATION_TAB_QUADRANT());  /*--- zweiter Quadrant ---*/
    } else if(actfreq < (SINMODULATION_TAB_QUADRANT() * 3)) {
        /*--- printf("quad3(%d)\n", actfreq - (2 * SINMODULATION_TAB_QUADRANT())); ---*/
        return -SINMODULATION_TAB(3 * SINMODULATION_TAB_QUADRANT() - actfreq); /*--- dritter Quadrant ---*/
    } else if(actfreq < (SINMODULATION_TAB_QUADRANT() * 4)) {
        /*--- printf("quad4(%d)\n", 4 * SINMODULATION_TAB_QUADRANT() - actfreq); ---*/
        return SINMODULATION_TAB(actfreq - 3 * SINMODULATION_TAB_QUADRANT());  /*--- vierter Quadrant ---*/
    }
    assert(0);
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Schreibt Sinus in Buffer
 * tonefreq: genormte Frequenz
\*--------------------------------------------------------------------------------*/
static void sin_tone(unsigned short tonefreq, unsigned short *startfreq, short *buffer, unsigned int smp_cnt) {
    unsigned int i;
    short val;
    
    for(i = 0; i < smp_cnt; i++) {
        val = freqval(tonefreq, startfreq, 0);
        *buffer = val;
        buffer++;
    }
}
/*--------------------------------------------------------------------------------*\
 * Schreibt Sinus inklusive Sample-Offset in Buffer
 * tonefreq: genormte Frequenz mittels pcmroute_tonefreq()
\*--------------------------------------------------------------------------------*/
static void sin_sumtone(unsigned short tonefreq[], unsigned short startfreq[], short *buffer, unsigned int smp_cnt) {
    unsigned int i;
    short val;
    
    for(i = 0; i < smp_cnt; i++) {
        val = freqval(tonefreq[0], &startfreq[0], 0) +  freqval(tonefreq[1], &startfreq[1], 0);
        *buffer = val;
        buffer++;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void modulation_tone(unsigned short tonefreq[], unsigned short startfreq[], short *buffer, unsigned int smp_cnt) {
    unsigned int i;
    unsigned int modulationfreq =  tonefreq[1] & ~TG_MODULATION;

    for(i = 0; i < smp_cnt; i++) {
        short erg;
        int val = freqval(tonefreq[0], &startfreq[0], 1); /*--- cosinus ---*/
        int modval = (int)freqmodulationval(modulationfreq, &startfreq[1]);
        erg = (short)((((int)MODULATION_MAXAMPLITUDE() + val) * modval) >> 15);
        *buffer++ = erg;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *do_tonelist(struct _tonetable tonetable[], struct _toneinst *inst) {
    if(unlikely(inst->prepared)) {
        return (unsigned char *)inst->tone_buf;
    }
    if(tonetable[inst->table_idx].freq[1] == 0) {
        sin_tone(tonetable[inst->table_idx].freq[0], &inst->freqcount[0], inst->tone_buf, LIN_TRANSFER_SIZE / sizeof(short));
    } else if(unlikely((tonetable[inst->table_idx].freq[1] & TG_MODULATION) == TG_MODULATION)) {
        modulation_tone(tonetable[inst->table_idx].freq, inst->freqcount, inst->tone_buf, LIN_TRANSFER_SIZE / sizeof(short));
    } else {
        sin_sumtone(tonetable[inst->table_idx].freq, inst->freqcount, inst->tone_buf, LIN_TRANSFER_SIZE / sizeof(short));
    }
    inst->prepared = 1;
    return (unsigned char *)inst->tone_buf;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1: Tabelle am Ende
\*--------------------------------------------------------------------------------*/
static int _do_tonelistfree(struct _tonetable tonetable[], unsigned int table_entries, struct _toneinst *inst) {
    inst->prepared = 0;
    if(tonetable[inst->table_idx].msec) {
        inst->msec_countdown += 8;
        if(inst->msec_countdown >= tonetable[inst->table_idx].msec) {
            inst->msec_countdown  = 0;
            inst->freqcount[0]    = 0;
            inst->freqcount[1]    = 0;
            if(inst->table_idx + 1 >= table_entries) {
                inst->table_idx = 0;
                return 1;
            } else {
                inst->table_idx++;
            }
        }
    }
    return 0;
}
#define do_tonelistfree(tontable, inst) _do_tonelistfree(tontable, sizeof(tontable) / sizeof(struct _tonetable), inst)

static struct _toneinst dialinst;
/*--------------------------------------------------------------------------------*\
    BLK_PROTO_DIALTONE
\*--------------------------------------------------------------------------------*/
unsigned short dialtone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_IT_:  *buf = do_tonelist(dialtone_it,  &dialinst); break;
        case _COUNTRY_CZ_:  *buf = do_tonelist(dialtone_cz,  &dialinst); break;
        case _COUNTRY_GB_:  *buf = do_tonelist(dialtone_gb,  &dialinst); break;
        case _COUNTRY_GR_:  *buf = do_tonelist(dialtone_gr,  &dialinst); break;
        case _COUNTRY_MAZ_: *buf = do_tonelist(dialtone_maz, &dialinst); break;
        case _COUNTRY_SA_:  *buf = do_tonelist(dialtone_sa,  &dialinst); break;
        default:            *buf = do_tonelist(dialtone_std, &dialinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dialtone_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_IT_:  do_tonelistfree(dialtone_it,  &dialinst); break;
        case _COUNTRY_CZ_:  do_tonelistfree(dialtone_cz,  &dialinst); break;
        case _COUNTRY_GB_:  do_tonelistfree(dialtone_gb,  &dialinst); break;
        case _COUNTRY_GR_:  do_tonelistfree(dialtone_gr,  &dialinst); break;
        case _COUNTRY_MAZ_: do_tonelistfree(dialtone_maz, &dialinst); break;
        case _COUNTRY_SA_:  do_tonelistfree(dialtone_sa,  &dialinst); break;
        default:            do_tonelistfree(dialtone_std, &dialinst); break;
    }
}

static struct _toneinst specialdialinst;
/*--------------------------------------------------------------------------------*\
    BLK_PROTO_SPECDIALTONE
\*--------------------------------------------------------------------------------*/
unsigned short specialdialtone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_IT_:   *buf = do_tonelist(specialdialtone_it,  &specialdialinst); break;
        case _COUNTRY_OEST_: *buf = do_tonelist(specialdialtone_oest,&specialdialinst); break;
        case _COUNTRY_GB_:   *buf = do_tonelist(dialtone_gb,         &specialdialinst); break;
        case _COUNTRY_MAZ_:  *buf = do_tonelist(specialdialtone_maz, &specialdialinst); break;
        case _COUNTRY_SA_:   *buf = do_tonelist(specialdialtone_sa,  &specialdialinst); break;
        default:             *buf = do_tonelist(dialtone_std,        &specialdialinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void specialdialtone_rxfree_slotdata(unsigned char sink_idx, unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_IT_: 
            if(do_tonelistfree(specialdialtone_it,  &specialdialinst)){
#if !defined(MAINTEST)
                /*--- Umschalten auf normalen Dialtone: ---*/
                /*--- lokal einfach das Protokoll fuer diese Senke umsetzen ---*/
                FPGA_SetTimeslotbyProto(sink_idx, BLK_PROTO_DIALTONE, 0, 0);
#endif/*--- #if !defined(MAINTEST) ---*/
            }
            break;
        case _COUNTRY_SA_:   
            if(do_tonelistfree(specialdialtone_sa,  &specialdialinst)){
#if !defined(MAINTEST)
                /*--- Umschalten auf normalen Dialtone: ---*/
                /*--- lokal einfach das Protokoll fuer diese Senke umsetzen ---*/
                FPGA_SetTimeslotbyProto(sink_idx, BLK_PROTO_DIALTONE, 0, 0);
#endif/*--- #if !defined(MAINTEST) ---*/
            }
            break;
        case _COUNTRY_GB_:   do_tonelistfree(dialtone_gb,          &specialdialinst); break;
        case _COUNTRY_OEST_: do_tonelistfree(specialdialtone_oest, &specialdialinst); break;
        case _COUNTRY_MAZ_:  do_tonelistfree(specialdialtone_maz,  &specialdialinst); break;
        default:             do_tonelistfree(dialtone_std,         &specialdialinst); break;
    }
}
static struct _toneinst alertinst;
/*--------------------------------------------------------------------------------*\
  BLK_PROTO_ALERT_TONE
\*--------------------------------------------------------------------------------*/
unsigned short alerttone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_HUN_: *buf = do_tonelist(alerttone_hun, &alertinst); break;
        case _COUNTRY_GB_:  *buf = do_tonelist(alerttone_gb,  &alertinst); break;
        case _COUNTRY_SA_:  *buf = do_tonelist(alerttone_sa,  &alertinst); break;
        default:            *buf = do_tonelist(alerttone_std, &alertinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void alerttone_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_HUN_: do_tonelistfree(alerttone_hun, &alertinst); break;
        case _COUNTRY_GB_:  do_tonelistfree(alerttone_gb,  &alertinst); break;
        case _COUNTRY_SA_:  do_tonelistfree(alerttone_sa,  &alertinst); break;
        default:            do_tonelistfree(alerttone_std, &alertinst); break;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void alerttone_reset(void) {
    alertinst.msec_countdown  = 0;
    alertinst.table_idx       = 0;
    alertinst.freqcount[0]    = 0;
    alertinst.freqcount[1]    = 0;
}
static struct _toneinst fallbackbusyinst;
/*--------------------------------------------------------------------------------*\
 * Neuinitalisierung notwendig, da "mittendrin" abgebrochen sein konnte
\*--------------------------------------------------------------------------------*/
void fallbackbusytone_reset(void) {
    fallbackbusyinst.msec_countdown  = 0;
    fallbackbusyinst.table_idx       = 0;
    fallbackbusyinst.freqcount[0]    = 0;
    fallbackbusyinst.freqcount[1]    = 0;
}
/*--------------------------------------------------------------------------------*\
  BLK_PROTO_FALLBACK_BUSY_TONE
\*--------------------------------------------------------------------------------*/
unsigned short fallbackbusytone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(fallbackbusytone_std, &fallbackbusyinst);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fallbackbusytone_rxfree_slotdata(unsigned char sink_idx, unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    if(do_tonelistfree(fallbackbusytone_std, &fallbackbusyinst)){
#if !defined(MAINTEST)
        /*--- als RefChan kommt der BCHAN der Senke: Z.B. SLIC1, SLIC2, ... ---*/
        /*--- CA_PRINTF("FallbackBusy: set to RefChan %d -> slot_idx_fpga %x busytone\n", RefChan, slot_idx); ---*/
        /*--- lokal einfach das Protokoll fuer diese Senke umsetzen ---*/
        FPGA_SetTimeslotbyProto(sink_idx, BLK_PROTO_BUSY_TONE, 0, 0);
#endif/*--- #if !defined(MAINTEST) ---*/
    }
}
static struct _toneinst busyinst;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short busytone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_HUN_:  *buf = do_tonelist(busytone_hun, &busyinst); break;
        case _COUNTRY_GB_:   *buf = do_tonelist(busytone_gb,  &busyinst); break;
        case _COUNTRY_GR_:   *buf = do_tonelist(busytone_gr,  &busyinst); break;
        case _COUNTRY_FIN_:  *buf = do_tonelist(busytone_fin, &busyinst); break;
        case _COUNTRY_OEST_: *buf = do_tonelist(busytone_oest, &busyinst); break;
        default:            *buf = do_tonelist(busytone_std, &busyinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void busytone_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_HUN_:  do_tonelistfree(busytone_hun, &busyinst); break;
        case _COUNTRY_GB_:   do_tonelistfree(busytone_gb,  &busyinst); break;
        case _COUNTRY_GR_:   do_tonelistfree(busytone_gr,  &busyinst); break;
        case _COUNTRY_FIN_:  do_tonelistfree(busytone_fin, &busyinst); break;
        case _COUNTRY_OEST_: do_tonelistfree(busytone_oest, &busyinst); break;
        default:             do_tonelistfree(busytone_std, &busyinst); break;
    }
}
static struct _toneinst fastbusyinst;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short fastbusytone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_OEST_: *buf = do_tonelist(fastbusytone_oest, &fastbusyinst); break;
        default:             *buf = do_tonelist(busytone_std, &fastbusyinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void fastbusytone_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_OEST_: do_tonelistfree(fastbusytone_oest, &fastbusyinst); break;
        default:             do_tonelistfree(busytone_std, &fastbusyinst); break;
    }
}
static struct _toneinst sitinst;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short sitone_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        default:
        case _COUNTRY_OEST_: *buf = do_tonelist(sitone_oest, &sitinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void sitone_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        default:
        case _COUNTRY_OEST_: do_tonelistfree(sitone_oest, &sitinst); break;
    }
}

static struct _toneinst posquitinst;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short posquit_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(posquit_hn, &posquitinst);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void posquit_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    do_tonelistfree(posquit_hn, &posquitinst);
}
static struct _toneinst negquitinst;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short negquit_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(negquit_hn, &negquitinst);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void negquit_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    do_tonelistfree(negquit_hn, &negquitinst);
}

static struct _toneinst inst425;
/*--------------------------------------------------------------------------------*\
 * external Tone 425 Hz
\*--------------------------------------------------------------------------------*/
unsigned short tone425_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(dialtone_std, &inst425);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void tone425_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    do_tonelistfree(dialtone_std, &inst425);
}

static struct _toneinst inst450;
/*--------------------------------------------------------------------------------*\
 * external Tone 450 Hz
\*--------------------------------------------------------------------------------*/
unsigned short tone450_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(tone450, &inst450);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void tone450_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    do_tonelistfree(tone450, &inst450);
}

static struct _toneinst instmixed;
/*--------------------------------------------------------------------------------*\
 * external Tone mixed 425 + 450 Hz
 * Achtung LINEAR-Daten !!!
\*--------------------------------------------------------------------------------*/
unsigned short tonemixed_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    *buf = do_tonelist(tonemixed, &instmixed);
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void tonemixed_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    do_tonelistfree(tonemixed, &instmixed);
}
static struct _toneinst wakupinst;
/*--------------------------------------------------------------------------------*\
 * Wakeup-Tone
 * Achtung LINEAR-Daten !!!
\*--------------------------------------------------------------------------------*/
unsigned short wakeup_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    switch(Troja_Country) {
        case _COUNTRY_HUN_: *buf = do_tonelist(busytone_hun, &busyinst); break;
        case _COUNTRY_GB_:  *buf = do_tonelist(busytone_gb,  &busyinst); break;
        default:            *buf = do_tonelist(wakeup_tone, &wakupinst); break;
    }
    return LIN_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void wakeup_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    switch(Troja_Country) {
        case _COUNTRY_HUN_: do_tonelistfree(busytone_hun, &busyinst); break;
        case _COUNTRY_GB_:  do_tonelistfree(busytone_gb,  &busyinst); break;
        default:            do_tonelistfree(wakeup_tone, &wakupinst); break;
    }
}
/*--------------------------------------------------------------------------------*\
 * Neuinitialisierung notwendig, da "mittendrin" abgebrochen sein konnte
\*--------------------------------------------------------------------------------*/
void wakeup_reset(void) {
    wakupinst.msec_countdown = 0;
    wakupinst.table_idx      = 0;
    wakupinst.freqcount[0]   = 0;
}
#if !defined(MAINTEST)
/*-------------------------------------------------------------------------------------------------------------------*\
    sinus - Tabelle 25 Hz Traeger bei 8000 Hz Abtastrate
    PCM codiert
    Generierung von Toenen nur in 25Hz Schritten!
\*-------------------------------------------------------------------------------------------------------------------*/
static unsigned char SinPCMtab[320] = {
         0xaa,  0xda,  0x92,  0x0e,  0x9e,  0x26,  0x06,  0xb6,
         0x76,  0x56,  0x28,  0x68,  0x88,  0xc8,  0xb8,  0x38,
         0x78,  0x18,  0xd8,  0xa0,  0x20,  0x20,  0xe0,  0x60,
         0x80,  0x00,  0x00,  0xc0,  0x40,  0xb0,  0xb0,  0x30,
         0xf0,  0xf0,  0x70,  0x90,  0x10,  0x10,  0xd0,  0xd0,
         0x50,  0xac,  0xac,  0xac,  0xac,  0x2c,  0x2c,  0x2c,
         0xec,  0xec,  0xec,  0xec,  0x6c,  0x6c,  0x6c,  0x6c,
         0x6c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x0c,
         0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,
         0xcc,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,
         0x0c,  0x0c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,
         0x6c,  0x6c,  0x6c,  0x6c,  0x6c,  0xec,  0xec,  0xec,
         0xec,  0x2c,  0x2c,  0x2c,  0xac,  0xac,  0xac,  0xac,
         0x50,  0xd0,  0xd0,  0x10,  0x10,  0x90,  0x70,  0xf0,
         0xf0,  0x30,  0xb0,  0xb0,  0x40,  0xc0,  0x00,  0x00,
         0x80,  0x60,  0xe0,  0x20,  0x20,  0xa0,  0xd8,  0x18,
         0x78,  0x38,  0xb8,  0xc8,  0x88,  0x68,  0x28,  0x56,
         0x76,  0xb6,  0x06,  0x26,  0x9e,  0x0e,  0x92,  0xda,
         0xaa,  0xdb,  0x93,  0x0f,  0x9f,  0x27,  0x07,  0xb7,
         0x77,  0x57,  0x29,  0x69,  0x89,  0xc9,  0xb9,  0x39,
         0x79,  0x19,  0xd9,  0xa1,  0x21,  0x21,  0xe1,  0x61,
         0x81,  0x01,  0x01,  0xc1,  0x41,  0xb1,  0xb1,  0x31,
         0xf1,  0xf1,  0x71,  0x91,  0x11,  0x11,  0xd1,  0xd1,
         0x51,  0xad,  0xad,  0xad,  0xad,  0x2d,  0x2d,  0x2d,
         0xed,  0xed,  0xed,  0xed,  0x6d,  0x6d,  0x6d,  0x6d,
         0x6d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x0d,
         0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,
         0xcd,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,
         0x0d,  0x0d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,
         0x6d,  0x6d,  0x6d,  0x6d,  0x6d,  0xed,  0xed,  0xed,
         0xed,  0x2d,  0x2d,  0x2d,  0xad,  0xad,  0xad,  0xad,
         0x51,  0xd1,  0xd1,  0x11,  0x11,  0x91,  0x71,  0xf1,
         0xf1,  0x31,  0xb1,  0xb1,  0x41,  0xc1,  0x01,  0x01,
         0x81,  0x61,  0xe1,  0x21,  0x21,  0xa1,  0xd9,  0x19,
         0x79,  0x39,  0xb9,  0xc9,  0x89,  0x69,  0x29,  0x57,
         0x77,  0xb7,  0x07,  0x27,  0x9f,  0x0f,  0x93,  0xdb
};
/*--------------------------------------------------------------------------------*\
 * fuer 4 KHz MOH
\*--------------------------------------------------------------------------------*/
static unsigned int oversample_moh(unsigned char *dest, unsigned int moh_idx) {
    unsigned int i, k;
    for (i = 0; i < PCM_TRANSFER_SIZE;) {
        k = MOH_BUFFER[moh_idx++];
        dest[i++] = (unsigned char)k;
        dest[i++] = (unsigned char)k;
    }
    return moh_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int SetToneOnBuffer(unsigned int   Tonefreq,
                                    unsigned int   Startfreq,
                                    unsigned char* Buffer,
                                    unsigned int   Length) {
    unsigned int i;
    for (i = 0; i < Length; i++) {
        Startfreq += Tonefreq;
        if (Startfreq >= sizeof(SinPCMtab)) Startfreq -= sizeof(SinPCMtab);
        Buffer[i] = SinPCMtab[Startfreq];
    }
    return Startfreq; /* for next call */
}

#define Freq_Hz_2_Step_For_SinPCMtab(freq) ((freq + ((8000/sizeof(SinPCMtab)) / 2)) / (8000/sizeof(SinPCMtab)))
static unsigned int moh_prepared, moh_txlength, moh_4khzidx, moh_startfreq;
static unsigned char moh_buf[PCM_TRANSFER_SIZE], *pmoh_buf;
/*--------------------------------------------------------------------------------*\
 * Music on HOLD
 * Der Buffer wird mittels Manufacture gefüllt, kann dabei verschiedene Formate 
 * haben (u.a. eine Version mit 4 KHz)
\*--------------------------------------------------------------------------------*/
unsigned short moh_rx_getslotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf) {
    if(moh_prepared) {
        *buf = pmoh_buf;
        return PCM_TRANSFER_SIZE;
    }
    /*--- die verschiedenen Formate des MOH-Buffers: ---*/
    switch (extract_le_aligned_dword(MOH_BUFFER)) {
        case 0xAAAAABAB: /*--- 8kHz MOH data ---*/
            if(moh_txlength == 0) {
                moh_txlength = MOH_BUFFER_SIZE;
                pmoh_buf     = MOH_BUFFER;
            } else {
                pmoh_buf     += PCM_TRANSFER_SIZE;
            }
            break;
        case 0xAAAAABAA: /*--- 8kHz MOH data with Pause ---*/
            if (moh_txlength == 0) {
                moh_txlength = MOH_BUFFER_SIZE + (1024 * 8);
                memset(moh_buf, 0xAA, PCM_TRANSFER_SIZE);
                pmoh_buf = moh_buf;
            } else if (moh_txlength > MOH_BUFFER_SIZE) {
                memset(moh_buf, 0xAA, PCM_TRANSFER_SIZE);
                pmoh_buf = moh_buf;
            } else if (moh_txlength == MOH_BUFFER_SIZE) {
                pmoh_buf     = MOH_BUFFER;
            } else {
                pmoh_buf     += PCM_TRANSFER_SIZE;
            }
            break;
       case 0xAAAAAAAB: /*--- 4kHz MOH data ---*/
            if (moh_txlength  == 0) {
                moh_txlength = MOH_BUFFER_SIZE * 2;
                moh_4khzidx = oversample_moh(moh_buf, 0);
            } else {
                moh_4khzidx = oversample_moh(moh_buf, moh_4khzidx);
            }
            pmoh_buf = moh_buf;
            break;
       case 0xAAAAAAAA: /*--- 4kHz MOH data with Pause ---*/
            if (moh_txlength == 0) {
                moh_txlength = (MOH_BUFFER_SIZE * 2) + (1024 * 8);
                memset(moh_buf, 0xAA, PCM_TRANSFER_SIZE);
            } else if (moh_txlength > (MOH_BUFFER_SIZE *2)) {
                memset(moh_buf, 0xAA, PCM_TRANSFER_SIZE);
            } else if (moh_txlength == (MOH_BUFFER_SIZE *2)) {
                moh_4khzidx = oversample_moh(moh_buf, 0);
            } else {
                moh_4khzidx = oversample_moh(moh_buf, moh_4khzidx);
            }
            pmoh_buf = moh_buf;
            break;
       default: 
            if (moh_txlength == 0) {
                moh_txlength = (2560 * 8);
                moh_startfreq = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(450), moh_startfreq, moh_buf, PCM_TRANSFER_SIZE);
            } else if (moh_txlength > (1024 * 8)) {
                moh_startfreq  = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(moh_txlength & (256 * 8) ? 450: 400), moh_startfreq, moh_buf, PCM_TRANSFER_SIZE);
            } else { /* ~1s Ruhe */
                memset(moh_buf, 0xAA, sizeof(moh_buf));
            }
            pmoh_buf = moh_buf;
            break;
    }
    *buf = pmoh_buf;
    moh_prepared = 1;
    return PCM_TRANSFER_SIZE;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void moh_rxfree_slotdata(unsigned char sink_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){   /*--- Callback zum Freigeben der Daten  ---*/
    moh_prepared = 0;

    if(moh_txlength > PCM_TRANSFER_SIZE) {
        moh_txlength -= PCM_TRANSFER_SIZE; 
    } else {
        pmoh_buf     = MOH_BUFFER;
        moh_txlength = 0; 
    }
}
#endif/*--- #if !defined(MAINTEST) ---*/

#if defined(MAINTEST)
#include <stdio.h>
/*--------------------------------------------------------------------------------*\
 gcc pcmroute_tg.c -DMAINTEST -o tg
\*--------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {
    int i, ii, len;
    unsigned char *buf;
    FILE *fdial; 
    if(argc > 1) {
        char txt[200];
        sprintf(txt, "tones-%s.pcm", argv[1]);
        Troja_Country = atoi(argv[1]);
        fdial = fopen(txt, "wb");
    } else {
        fdial = fopen("tones.pcm", "wb");
    }
#if 1
    for(i = 0; i < 8 * 1000; i++) {
        len = dialtone_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        dialtone_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = specialdialtone_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        specialdialtone_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = alerttone_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        alerttone_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = busytone_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        busytone_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = fallbackbusytone_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        fallbackbusytone_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = tone450_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        tone450_rxfree_slotdata(0, 0);
    }
    for(i = 0; i < 8 * 1000; i++) {
        len = tonemixed_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        tonemixed_rxfree_slotdata(0, 0);
    }
#endif
    for(i = 0; i < 8 * 1000; i++) {
        len = wakeup_rx_getslotdata(0, 0, &buf);
        if(fdial) fwrite(buf, len, 1, fdial);
        wakeup_rxfree_slotdata(0, 0);
    }
}
#endif/*--- #if defined(MAINTEST) ---*/
