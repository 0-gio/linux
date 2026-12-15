/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include "pcmroute.h"
#include "pcmroute_intern.h"

#if defined(PCMROUTE_SUPPORT_DECTFILTER)
#include "c55_link.h"

/*--- #define DECTFILTER_DEBUG ---*/
/*--- #define DECTFILTER_SNIFFER      1 ---*//*--- snifferport ---*/

#if defined(DECTFILTER_SNIFFER)
#include "pcmlink_main.h"
#endif/*--- #if defined(DECTFILTER_SNIFFER) ---*/

/* Anzahl 8ms Frames (-1) als Betrachtungszeitraum (max 256ms moeglich) */
#define DECTFILTER_BER_HIST_LENGTH 15
/* Anzahl Fehler im Betrachtungszeitraum fuer Umschaltung */
#define DECTFILTER_BER_HIST_LEVEL 5
/* Anzahl Samples fuer die Suche nach Knacks */
#define DECTFILTER_SCAN_INTERVAL 128
/* Anzahl Samples, waehrend der nicht nach Knacks gesucht wird (u.a. weil GPIO Vorlauf hat) */
#define DECTFILTER_WAIT_INTERVAL 48

/*--- static char attenuation_level[] = {0, 9, 12, 15, 18}; ---*/
static char attenuation_level[] = {0, 9, 13, 18, 18};

/* moeglichst kurz, um unnotig langes Muten vermeiden */
static char filter_level[] = { /* Tabelle fuer 8kHz Samplerate; 8 Werte pro 1ms (von hinten nach vorne) */
     0,  0,  1,  1,  2,  2,  3,  3,
     4,  4,  5,  5,  6,  6,  7,  7,
     8,  8,  9,  9, 10, 10, 11, 11,
    12, 12, 13, 13, 14, 14, 15, 15,

    16, 16, 17, 17, 18, 18, 19, 19,
    20, 20, 21, 21, 22, 22, 23, 23,
    24, 24, 25, 25, 26, 26, 27, 27,
    28, 28, 29, 29, 30, 30, 30, 30,

    30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30,
    30, 30, 30, 30, 30, 30, 30, 30,

    30, 30, 30, 30, 30, 30, 30, 30,
    29, 28, 27, 26, 25, 24, 23, 22,
    21, 20, 19, 18, 17, 16, 15, 14,
    13, 12, 11, 10,  9,  8,  7,  6 };

#define DF_SMP_DELAY
static short db_attenuationval[] = {
/*---   0 dB ---*/ 32756,
/*---  -1 dB ---*/ 29193,
/*---  -2 dB ---*/ 26019,
/*---  -3 dB ---*/ 23189,
/*---  -4 dB ---*/ 20667,
/*---  -5 dB ---*/ 18420,
/*---  -6 dB ---*/ 16416,
/*---  -7 dB ---*/ 14631,
/*---  -8 dB ---*/ 13040,
/*---  -9 dB ---*/ 11622,
/*--- -10 dB ---*/ 10358,
/*--- -11 dB ---*/ 9231,
/*--- -12 dB ---*/ 8227,
/*--- -13 dB ---*/ 7333,
/*--- -14 dB ---*/ 6535,
/*--- -15 dB ---*/ 5824,
/*--- -16 dB ---*/ 5191,
/*--- -17 dB ---*/ 4626,
/*--- -18 dB ---*/ 4123,
/*--- -19 dB ---*/ 3675,
/*--- -20 dB ---*/ 3275,
/*--- -21 dB ---*/ 2919,
/*--- -22 dB ---*/ 2601,
/*--- -23 dB ---*/ 2318,
/*--- -24 dB ---*/ 2066,
/*--- -25 dB ---*/ 1842,
/*--- -26 dB ---*/ 1641,
/*--- -27 dB ---*/ 1463,
/*--- -28 dB ---*/ 1304,
/*--- -29 dB ---*/ 1162,
/*--- -30 dB ---*/ 1035,
/*--- -31 dB ---*/ 923,
/*--- -32 dB ---*/ 822,
/*--- -33 dB ---*/ 733,
/*--- -34 dB ---*/ 653,
/*--- -35 dB ---*/ 582,
/*--- -36 dB ---*/ 519
};
/*--- #define DECTFILTER_SINTEST ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline short attenuation(int dB, short in) {
    if(dB >= sizeof(db_attenuationval) / sizeof(short)) {
        dB = sizeof(db_attenuationval) / sizeof(short) -1;
    }
    return (short)(((int)in * (int)db_attenuationval[dB]) >> 15);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _dectfilter {
#if !defined(NDEBUG)
#define DECTFILTER_MAGIC       0x21121981
    unsigned int magicword;
#endif/*--- #if !defined(NDEBUG) ---*/
    unsigned char slot;
    unsigned int prepared;
    short preparedbuf[MAX_ROUTING_BUFFERSIZE / sizeof(short)];
    short *extbuf;
    unsigned int gain;
    long threshold;
    long pwr1;
    long pwr2;
    unsigned short AverageCnt;
    unsigned short dectfilter_cnt;
#define PWR2BUF_MODULO 15
    long pwr2buf[PWR2BUF_MODULO + 1];
#if defined(DF_SMP_DELAY)
#define DF_SMP_DELAY_MODULO 15
    short smp[DF_SMP_DELAY_MODULO + 1];
#endif/*--- #if defined(DF_SMP_DELAY) ---*/
#if defined(DECTFILTER_SINTEST)
    unsigned short startfreq;
    unsigned short tonefreq;
#endif/*--- #if DECTFILTER_SINTEST ---*/
    unsigned int one_per_irq;
    unsigned int framerrors;
    
    unsigned short gainfilter_cnt;
    unsigned short att_index;       /* Fehlerdichte fuer Abschwaechungslevel (wenn viele Fehler) */
    unsigned short att_level;       /* zugehoerige Daempfung in -dB */
    unsigned short cur_att;         /* aktuelle Daempfung in -dB */
#if defined(DECTFILTER_DEBUG)
    unsigned short ber_sum;
    unsigned short ber_cnt;
    unsigned short ber_avg;
#endif/*--- DECTFILTER_DEBUG ---*/
    unsigned short ber_hist_level;  /* Schaltkriterium zwischen Daempfer und Filter */
    unsigned short ber_hist_cnt;    /* Anzahl der Fehler im Bewertungszeitraum */
    unsigned int ber_hist;          /* Bewertungszeitraum */
    unsigned short filter_wait;     /* gpio erkannt, wg. Vorlauf Scan Phase verzogern; in samples */
    unsigned short filter_scan;     /* Scan Phase: Filter sucht nach Knacks; in samples */
    unsigned short filter_active;   /* Aktive Filterphase: Knacks gefunden; in samples */
} gDectFilter[PCMROUTE_SUPPORT_DECTFILTER];

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(DECTFILTER_SINTEST)
inline short sintest(struct _dectfilter *pdf) {
    short val;
    if(pdf->tonefreq == 0) {
        pdf->tonefreq =  pcmroute_tonefreq(320, 8000);
    }
    pcmroute_sintone(pdf->tonefreq, &pdf->startfreq, &val, 1, 0, 1);
    return val;
}
#endif/*--- #else ---*//*--- #if define(DECTFILTER_SINTEST) ---*/
unsigned int  gSmp_dectfilterInst_idx = 0;
unsigned char gFirstDectSlot = PCMROUTE_NO_HANDLE;
unsigned int  gFrameFailed;
/*--------------------------------------------------------------------------------*\
 * ret: Handle: ok != 0 
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_dectfilteralloc(unsigned char slot) {
    unsigned int i, idx = 0;
    for(i = 0; i < PCMROUTE_SUPPORT_DECTFILTER;i++) {
        if((idx == 0) && (gDectFilter[i].slot == PCMROUTE_NO_HANDLE)) {
            idx = i+1;
        }
        if(slot == gDectFilter[i].slot) {
            return i+1;
        }
    }
    if(idx) {
        gDectFilter[idx-1].slot = slot;
    }
    return idx;
}
#if defined(CONFIG_MIPS_UR8)
/*--- #define DECTFILTER_CHECK_GPIO ---*/
/*--------------------------------------------------------------------------------*\
 * Einzige Hardwareabhaengigkeit des PCM-Routers! 
 * Schaue auf GPIO's vom DECT-Chip um zu sehen, ob aktuelles Frame gestoert
 *
 * die Zeit zwischen Gpio-Detect und liegt bei DECTFILTER_GPIO_LATENCY_MSEC * 8 msec
 * zum Ausklingen werden DECTFILTER_GPIO_ACTIVITY * 8 msec angesetzt
 * das Delay betraegt zwischen 10 - 18 msec
\*--------------------------------------------------------------------------------*/
#define DECTFILTER_GPIO_LATENCY         1 /*--- x 8 msec */
#define DECTFILTER_GPIO_ACTIVITY        4 /*--- x 8 msec */    
unsigned int pcmroute_dectfilterframefailed(unsigned char handle) {
    struct _dectfilter *pdf = &gDectFilter[handle];
    unsigned char val = pdf->slot -gFirstDectSlot;
#if defined(DECTFILTER_CHECK_GPIO)
    static unsigned oldFrameFailed;
#endif/*--- #if defined(CHECK_GPIO) ---*/

    if (gFrameFailed == 0x80) {
        /*--- nur einmal pro 8 msec lesen ---*/
        gFrameFailed = c55xdectframe_gpioread();
        /* muss per slot gemacht werden */
#if defined(DECTFILTER_CHECK_GPIO)
        if(gFrameFailed != oldFrameFailed) {
            printk("<GPIO:%x>", 
                gFrameFailed);
            oldFrameFailed = gFrameFailed;
        }
#endif/*--- #if defined(DECTFILTER_CHECK_GPIO) ---*/
    }
    if(pdf->one_per_irq) {
        /*--- nur einmal pro Irq die Counter setzen ---*/
#if defined(DECTFILTER_SNIFFER)
        /*--- immer ueber DECT-Filter laufen lassen ---*/
        return 1;
#else
        return pdf->filter_wait || pdf->filter_scan || pdf->filter_active || pdf->ber_hist_cnt;
#endif
    }
    pdf->one_per_irq++;
#if defined(DECTFILTER_DEBUG)
    pdf->ber_cnt++;
    if(pdf->ber_cnt >= 256) {
        /*--- alle 1 Sekunde neuer Mittelwert ---*/
        pdf->ber_avg   = pdf->ber_sum;
        pdf->ber_cnt >>= 1;
        pdf->ber_sum >>= 1;
        printk("[%d]BER-AVG: %d\n", val, pdf->ber_avg);
    }
#endif/*--- #if defined(DECTFILTER_DEBUG) ---*/
    /* Anzahl der Fehler im Betrachtungszeitraum bestimmen */
    /* Kriterium, ob einzelne Stoerungen (Filter) oder hoehere Fehlerdichte (Abschwaechungsarray) */
    /* vorliegt */
    if (pdf->ber_hist & (1 << DECTFILTER_BER_HIST_LENGTH)) {
        pdf->ber_hist_cnt--;
    }
    pdf->ber_hist <<= 1;

    if(((1 << val) & gFrameFailed) == (1 << val)) {
        pdf->framerrors++;
#if defined(DECTFILTER_DEBUG)
        pdf->ber_sum++;
#endif/*--- #if defined(DECTFILTER_DEBUG) ---*/

        /* Anzahl der Fehler im Betrachtungszeitraum bestimmen */
        pdf->ber_hist |= 1;
        pdf->ber_hist_cnt++;
        if (pdf->ber_hist_cnt >= pdf->ber_hist_level) {
            pdf->filter_wait = 0;
            pdf->filter_scan = 0;
            pdf->filter_active = 0;
        }
        if (pdf->att_index < sizeof (attenuation_level) - 1) {
            pdf->att_index++;
            pdf->att_level = attenuation_level[pdf->att_index];
        }
        if (pdf->filter_active) {
            /* 10ms gpio wird mit 8ms abgetastet: zur Vermeidung von Pseudo-Doppelfehlern */
            if (!(pdf->ber_hist & 2) || (pdf->ber_hist & 4)) {
                /* parallel nach weiterem Knacks suchen */
                pdf->filter_scan = DECTFILTER_SCAN_INTERVAL;  
            }
        } else if (pdf->filter_scan) {
            /* 10ms gpio wird mit 8ms abgetastet: zur Vermeidung von Pseudo-Doppelfehlern */
            if (!(pdf->ber_hist & 2) || (pdf->ber_hist & 4)) {
                /* Suche nach Knacks verlaengern */
                pdf->filter_scan = DECTFILTER_SCAN_INTERVAL;  
            }
        } else if (!pdf->filter_wait) {
            pdf->filter_wait = DECTFILTER_WAIT_INTERVAL;  /* gpio hat Vorlauf zum Erhalt der Daten */
        }
        return 1;
    }
    if (pdf->att_index) {
        pdf->att_index--;
        pdf->att_level = attenuation_level[pdf->att_index];
    }
#if defined(DECTFILTER_SNIFFER)
    /*--- immer ueber DECT-Filter laufen lassen ---*/
    return 1;
#else
    return pdf->filter_wait || pdf->filter_scan || pdf->filter_active || pdf->ber_hist_cnt;
#endif/*--- #if defined(DECTFILTER_SNIFFER) ---*/
}
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dectfilterfree(unsigned char slot) {
    unsigned int i;
    for(i = 0; i < PCMROUTE_SUPPORT_DECTFILTER;i++) {
        if(gDectFilter[i].slot == slot) {
            gDectFilter[i].slot = PCMROUTE_NO_HANDLE;
        }
    }
}
/*--------------------------------------------------------------------------------*\
 * ret: Slot
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_getdectfilterslot(unsigned char handle) {
    handle--;
    assert(handle < PCMROUTE_SUPPORT_DECTFILTER);
    return gDectFilter[handle].slot;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *pcmroute_dectfilterinstance(unsigned char handle) {
    handle--;
    assert(handle < PCMROUTE_SUPPORT_DECTFILTER);
    return &gDectFilter[handle];
}
#define THRESHOLD (32678*32768/15) // ca .1 power ratio
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dectfilterinit(unsigned char firstslot) {
    unsigned int i;
    memset(gDectFilter, 0, sizeof(gDectFilter));
    if(firstslot == PCMROUTE_NO_HANDLE) {
        STD_PRINTF(("[pcmlink]warning:  no dectfilter activ\n"));
        return;
    }
    gFirstDectSlot = firstslot;
    for(i = 0; i < PCMROUTE_SUPPORT_DECTFILTER;i++) {
        gDectFilter[i].slot = PCMROUTE_NO_HANDLE;
        gDectFilter[i].gain        = 1;
        gDectFilter[i].threshold   = THRESHOLD;
        gDectFilter[i].ber_hist_level = DECTFILTER_BER_HIST_LEVEL;  /* .gain == 4: 0xffff */
#if !defined(NDEBUG)
        gDectFilter[i].magicword   = DECTFILTER_MAGIC;
#endif/*--- #if !defined(NDEBUG) ---*/
    }
}
/*--------------------------------------------------------------------------------*\
decrement: 1 fuer 16kHz (2 Aufrufe pro 125us), 2 fuer 8kHz (1 Aufruf pro 125us)
\*--------------------------------------------------------------------------------*/
static inline int dectfilter(struct _dectfilter *pdectfilter, int org_in, unsigned short decrement) {
    int mod_in;
    register long y= org_in*org_in;
#if defined(DF_SMP_DELAY)
    pdectfilter->smp[pdectfilter->AverageCnt & DF_SMP_DELAY_MODULO] = org_in;
#endif/*--- #if defined(DF_SMP_DELAY) ---*/
#if defined(MAINTEST)
    static int t;
    t++;
#endif/*--- #if defined(MAINTEST) ---*/

    /*------------ 1 order IIR for pwr 1 ---*/
    pdectfilter->pwr1 += (y -pdectfilter->pwr1)>>10;
    /*--- MA mit 1/16 * ones(16)   for pwr2 ----*/
    pdectfilter->AverageCnt++; 
    pdectfilter->pwr2 += -pdectfilter->pwr2buf[pdectfilter->AverageCnt & PWR2BUF_MODULO] +(y>>4); 
    pdectfilter->pwr2buf[pdectfilter->AverageCnt & PWR2BUF_MODULO]=(y>>4);
    if ((pdectfilter->pwr2 - pdectfilter->pwr1) > pdectfilter->threshold) {
        if (pdectfilter->filter_scan) {
          pdectfilter->filter_scan = 0;
          pdectfilter->filter_active = sizeof (filter_level) - 1;
        }
    }
#if defined(DF_SMP_DELAY)
    org_in = pdectfilter->smp[pdectfilter->AverageCnt & DF_SMP_DELAY_MODULO];
#endif/*--- #if defined(DF_SMP_DELAY) ---*/
    mod_in = org_in;
    switch(pdectfilter->gain) {
        case 0:
            break;
        case 2:    
             /*--- nur Daempfer ---*/
             if (pdectfilter->ber_hist_cnt >= pdectfilter->ber_hist_level) {
                mod_in = attenuation(pdectfilter->att_level, org_in);
             }
            break;
        default:    
            /*--- Dectfilter + Daempfer ---*/
            if (pdectfilter->ber_hist_cnt >= pdectfilter->ber_hist_level) {
                /* mit Rampen */
                if (decrement) {
                  /* bei 16kHz Samplerate nur jedes 2. Mal Rampe weiterschalten */
                  if (pdectfilter->cur_att < pdectfilter->att_level) {
                      pdectfilter->cur_att++;
                  } else if (pdectfilter->cur_att > pdectfilter->att_level) {
                      pdectfilter->cur_att--;
                  }
                }
                mod_in = attenuation(pdectfilter->cur_att, org_in);
            } else 
              /* fall-through */
        case 4:
            /* Filter (neu) */
            if (pdectfilter->filter_active) {
                /* Knacks wurde gefunden: Filtertabelle wird angewendet */
                pdectfilter->cur_att = filter_level[pdectfilter->filter_active];
                mod_in = attenuation(pdectfilter->cur_att, org_in); /*--- langsam wieder einblenden ---*/
                pdectfilter->filter_active -= decrement;
                if (pdectfilter->filter_scan) {
                    /* falls parallel zum aktiven Filter ein weiterer Scan laeuft */
                    pdectfilter->filter_scan -= decrement;
                }
            } else if (pdectfilter->filter_scan) {
                /* waehrend des Scans schonmal gleichmaessig um -6 dB daempfen (mit Rampen) */
                if (pdectfilter->filter_scan < 6) {
                    /* Daempfung ausschalten */
                    pdectfilter->cur_att = pdectfilter->filter_scan;
                } else {
                    pdectfilter->cur_att = DECTFILTER_SCAN_INTERVAL - pdectfilter->filter_scan;
                    if (pdectfilter->cur_att > 6) {
                        pdectfilter->cur_att = 6;
                    } /* else: Daempfung einschalten */
                }
                mod_in = attenuation(pdectfilter->cur_att, org_in);
                pdectfilter->filter_scan -= decrement;
            } else if (pdectfilter->filter_wait) {
                pdectfilter->filter_wait -= decrement;
                if (!pdectfilter->filter_wait) {
                    pdectfilter->filter_scan = DECTFILTER_SCAN_INTERVAL;   /* ab naechstem Sample auf Knacks pruefen */
                }
            }
            break;
    }
#if defined(DECTFILTER_SNIFFER)
    if(pdectfilter == &gDectFilter[0]) {
        pcmlink_socket_write_2el(DECTFILTER_SNIFFER, org_in, mod_in); 
    }
#endif/*--- #if defined(DECTFILTER_SNIFFER) ---*/
#if defined(DECTFILTER_SINTEST)
    if (pdf->filter_wait || pdf->filter_scan || pdf->filter_active ||
        (pdectfilter->ber_hist_cnt >= pdectfilter->ber_hist_level)) {
        mod_in += sintest(pdectfilter);
    }
#endif/*--- #if defined(DECTFILTER_SINTEST) ---*/
    return mod_in;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dectfilter_modify_two_samples(void *_dectfilter, short *samples) {
    struct _dectfilter *pdectfilter = (struct _dectfilter *)_dectfilter;

    assert(pdectfilter->magicword == DECTFILTER_MAGIC);
#if !defined(DF_SMP_DELAY)
    if(pdectfilter->gain == 0) {
        return;
    }
#endif/*--- #if !defined(DF_SMP_DELAY) ---*/
        *samples = dectfilter(pdectfilter, (int)*samples, 0);
        samples++;
        *samples = dectfilter(pdectfilter, (int)*samples, 1);   /* zaehler nur einmal pro 125us weiterschalten */
}
/*--------------------------------------------------------------------------------*\
 * falls mittels dectfilter_modify_two_samples() ein "externer" buffer genutzt wurde
\*--------------------------------------------------------------------------------*/
void dectfilter_epilog(void *_dectfilter, short *buf) {
    struct _dectfilter *pdectfilter = (struct _dectfilter *)_dectfilter;
    assert(pdectfilter->magicword == DECTFILTER_MAGIC);
    pdectfilter->extbuf   = buf;
    pdectfilter->prepared = 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
short *dectfilter_getbuffer(void *_dectfilter){
    struct _dectfilter *pdectfilter = (struct _dectfilter *)_dectfilter;

    if(pdectfilter->prepared) {
        return pdectfilter->extbuf;
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * Aufruf wenn prepared Buffer wieder freigegeben werden soll
\*--------------------------------------------------------------------------------*/
void dectfilter_freeprepared(void) {
    unsigned int i;

    for(i = 0; i < PCMROUTE_SUPPORT_DECTFILTER;i++) {
        struct _dectfilter *pdectfilter = &gDectFilter[i];
        pdectfilter->prepared    = 0;
        pdectfilter->one_per_irq = 0;

        if (pdectfilter->ber_hist_cnt >= pdectfilter->ber_hist_level) {
            if (pdectfilter->att_level) {
                pdectfilter->gainfilter_cnt++;
            }
        } else if (pdectfilter->filter_active) {
            pdectfilter->dectfilter_cnt++;
        }
    }
    gFrameFailed = 0x80;
}
/*--------------------------------------------------------------------------------*\
 * Lineardatenbasis in einem Rutsch
 * ret: Zeiger auf lokalen Buffer
\*--------------------------------------------------------------------------------*/
short *dectfilter_lin(void *_dectfilter, short *src, unsigned int len) {
    struct _dectfilter *pdectfilter = (struct _dectfilter *)_dectfilter;
    short *buf;
    unsigned int smp_cnt = len / sizeof(short);

    assert(pdectfilter->magicword == DECTFILTER_MAGIC);

#if !defined(DF_SMP_DELAY)
    if(pdectfilter->gain == 0) {
        return src;
    }
#endif/*--- #if !defined(DF_SMP_DELAY) ---*/
    buf = pdectfilter->preparedbuf;
    if(pdectfilter->prepared) {
        return buf;
    }
    while(smp_cnt--) {
        *buf++ = dectfilter(pdectfilter, (int)*src++, 1);
    }
    pdectfilter->extbuf   = pdectfilter->preparedbuf;
    pdectfilter->prepared = 1;
    return pdectfilter->preparedbuf;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dectfilter_onoff(unsigned int on){
    unsigned int i;

    for(i = 0; i < PCMROUTE_SUPPORT_DECTFILTER;i++) {
#if !defined(NDEBUG)
        gDectFilter[i].magicword = DECTFILTER_MAGIC;
#endif/*--- #if !defined(NDEBUG) ---*/
        gDectFilter[i].gain = on;
#ifdef undef
        gDectFilter[i].threshold= (on <= 4) ? THRESHOLD : 32678 * on;
        if(i == 0) STD_PRINTF(("DF: %s threshold=%lu\n", 
                                                            on == 0 ? "off" : 
                                                            on == 2 ? "gain" : 
                                                            on == 4 ? "df2" : "on", gDectFilter[i].threshold));
#else
        gDectFilter[i].threshold= THRESHOLD;
        gDectFilter[i].ber_hist_level = (on <= 4) ? DECTFILTER_BER_HIST_LEVEL : on;
        if(i == 0) STD_PRINTF(("DF: %s level=%u\n", 
                                                            on == 0 ? "off" : 
                                                            on == 2 ? "gain" : 
                                                            on == 4 ? "df2" : "on", gDectFilter[i].ber_hist_level));
#endif
        gDectFilter[i].filter_wait = 0;
        gDectFilter[i].filter_scan = 0;
        gDectFilter[i].filter_active = 0;
        gDectFilter[i].cur_att = 0;
        gDectFilter[i].att_index = 0;
        gDectFilter[i].att_level = 0;
        if (on == 4) {
            gDectFilter[i].ber_hist_level = 0xffff; /* nie erreichbar -> nur filtern */
        } else {
            gDectFilter[i].ber_hist_level = DECTFILTER_BER_HIST_LEVEL;
        }
        gDectFilter[i].ber_hist = 0;
        gDectFilter[i].ber_hist_cnt = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * ret: -1 nicht aktiv
\*--------------------------------------------------------------------------------*/
unsigned int pcmroute_dectfiltercount(unsigned char handle, unsigned short *gainfilter_cnt, unsigned short *dectfilter_cnt) {
    struct _dectfilter *pdectfilter;
    unsigned int cnt;
    handle--;
    assert(handle < PCMROUTE_SUPPORT_DECTFILTER);
    pdectfilter = &gDectFilter[handle];
    cnt = pdectfilter->framerrors;
    
    if(gainfilter_cnt) *gainfilter_cnt = pdectfilter->gainfilter_cnt;
    if(dectfilter_cnt) *dectfilter_cnt = pdectfilter->dectfilter_cnt;

    pdectfilter->dectfilter_cnt = 0;
    pdectfilter->gainfilter_cnt = 0;
    pdectfilter->framerrors     = 0;
    if(pdectfilter->gain == 0) {
        return -1;
    }
    return cnt;
}
#if defined(DECTFILTER_TEST)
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
gcc -Wall -ggdb -O0 pcmroute_dectfilter.c -DPCMROUTE_SUPPORT_DECTFILTER -DDECTFILTER_TEST -DMAINTEST -o dectfilter
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    char tmp[128];
    short *dst;
    FILE *fw, *fr;
    int smp_cnt, gsmp_cnt = 0, val;
    struct timeval ta, te;
    long tta, tte;
    char *file = "test.pcm";
    if(argc > 1) {
        file = argv[1];
    }
    fr = fopen(file, "rb");
    if(fr == NULL) {
        return 1;
    }
    fw      = fopen("dectfilter_result.pcm", "wb");
    if(argc > 2) {
        val = atoi(argv[2]);
    } else {
        val = 1;
    }
    dectfilter_onoff(val);

    gettimeofday(&ta, NULL);  
    tta = (ta.tv_sec * 1000) + ta.tv_usec / 1000;  

    for(;;) {
        smp_cnt = fread(tmp, 2, sizeof(tmp) / 2, fr);
        if(smp_cnt == 0) {
            break;
        }
        gsmp_cnt += smp_cnt;
        dst  = dectfilter_lin(&gDectFilter[0], (short *)tmp, smp_cnt * 2);
        fwrite(dst, 2, smp_cnt, fw);
        gDectFilter[0].prepared = 0;
    }
    gettimeofday(&te, NULL);  
    tte = (te.tv_sec * 1000) + te.tv_usec / 1000;  
    printf("dectfilter done samples: %d time %ld msec - %s per sample\n", gsmp_cnt, tte - tta, human_time(tmp, (double)(tte - tta) / (double)(gsmp_cnt + 1)));
    return 0;
}
#endif/*--- #if defined(DECTFILTER_TEST) ---*/
#endif /*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
