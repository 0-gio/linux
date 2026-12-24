/*--------------------------------------------------------------------------------*\
 * der LMR-Filter
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#include <linux/kernel.h>
#endif/*--- #if defined(__KERNEL__) ---*/
#include "pcmroute.h"
#include "pcmroute_intern.h"

#if defined(PCMROUTE_SUPPORT_LMR)

/*--- #define DEBUG_PCMROUTE_LMR ---*/

#if defined(DEBUG_PCMROUTE_LMR)
#define DBG_TRC          DBG_ERR   
#else/*--- #if defined(DEBUG_PCMROUTE_LMR) ---*/
#define DBG_TRC(arg)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_LMR) ---*/

#define TAU             200
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _lmr_level_set {
    int level;
    int thresh;
} const lmr_level_table[] = {
    {    LMR_OFF,           LMR_THRESH_OFF },  /* level 0 = OFF */ 
    {          1,           50 },
    {          2,           100 },
    {          3,           200 },
    {          4,           400 },
    {          5,           800 },
    {          6,           3200 },
    {          7,           6400 },  /* 7 */ 
    {          8,           12000 },  /* 8 = LMR_MAX_NORMAL_LEVEL */
};

/*-------------------------------------------------------------------------------------*\
 * LMR allozieren und reseten
 * Returnwert: Handle (!= 0)
\*-------------------------------------------------------------------------------------*/
unsigned char pcmroute_lmralloc(struct _pcmroute_lmr *lmrtab, unsigned char slot) {
    struct _pcmroute_lmr *savelmrtab = NULL;
    unsigned int i;
    int idx = -1; 

    for(i = 0; i < PCMROUTE_SUPPORT_LMR; i++) {
        if(lmrtab->used == 0) {
            if(idx == -1) {
                savelmrtab = lmrtab;
                idx = i;
            }
        } else if(lmrtab->slot == slot) {
            DBG_TRC(("pcmroute_lmralloc: re-use\n"));
            savelmrtab = lmrtab;
            idx = i;
            break;
        }
        lmrtab++;
    }
    if(savelmrtab == NULL) {
        DBG_ERR(("pcmroute_lmralloc: failed\n"));
        return 0;
    }
    savelmrtab->used   = 1;
    savelmrtab->slot   = slot;
    savelmrtab->max    = 0;
    savelmrtab->res    = -1;
    savelmrtab->thresh = LMR_THRESH_OFF;
    return idx + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_lmrfree(struct _pcmroute_lmr *lmr) {
    assert(lmr);
    lmr->used = 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmroute_lmrreset(struct _pcmroute_lmr *lmr) {
    assert(lmr);
    lmr->max = 0, lmr->res = 0;
    /* threshold nicht zurücksetzen, ist bereits eingestellt */ 
}
/*-------------------------------------------------------------------------------------*\
 * level < 0: nur abfragen, sonst setzen
\*-------------------------------------------------------------------------------------*/
short pcmroute_lmrsetgetlevel(struct _pcmroute_lmr *lmr, sint32 level) {
    assert(lmr);
    if(level < 0) {
        return (lmr->res >= lmr->thresh) && (lmr->thresh != LMR_THRESH_OFF);
    }
    if(level >= (sint32)(sizeof(lmr_level_table)/sizeof(lmr_level_table[0]))){
        level = LMR_MAX_NORMAL_LEVEL;
    }
    lmr->thresh = lmr_level_table[level].thresh;
    lmr->level  = level;
    DBG_TRC(("pcmroute_lmrsetgetlevel: thresh =%d level=%d\n", lmr->thresh, lmr->level));
    return 0;
}
#if defined(PCMROUTE_SUPPORT_16KHZ)
#define TABSIZE (SLOT_PCM16 + 1)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define TABSIZE (SLOT_PCM + 1)
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned char offset[TABSIZE][2] = {
    /*--- SLOT_LIN   = 0x0, ---*/  { 2, 0  },
    /*--- SLOT_PCM   = 0x1, ---*/  { 1, 1  },
#if defined(PCMROUTE_SUPPORT_16KHZ)
    /*--- 16 KHz nur jeden 2. Sample ??? ---*/
    /*--- SLOT_LIN16 = 0x2, ---*/  { 4, 0 },
    /*--- SLOT_PCM16 = 0x3, ---*/  { 2, 1 }
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmroute_lmr(struct _pcmroute_lmr *lmr, uint32 RxCodecParam, unsigned char *rxbuf, unsigned short rxlen){
    unsigned short rx_offset, rx_pcm;
    signed short act_len = rxlen;
    signed short val;
    signed short *linbuf = (signed short *)rxbuf;
    assert(lmr);
    /*--- DBG_TRC(("pcmroute_lmr rxlen %d tresh %d res %d max %d\n", rxlen, lmr->thresh, lmr->res, lmr->max)); ---*/
    if (lmr->thresh == LMR_THRESH_OFF){
        return;
    }
    RxCodecParam &= SLOT_PARAM_CODEC_MASK;
    rx_offset = offset[RxCodecParam][0];
    rx_pcm    = offset[RxCodecParam][1];

    while(act_len > 0) {
        if(rx_pcm) {
            val    = pcmrouter_convpcm_8to16[*rxbuf];
            rxbuf += rx_offset;
        } else {
            val     = *linbuf;
            linbuf += rx_offset / sizeof(short);
        }
        act_len -= rx_offset;
        /* Gewichtung von aktuellem Sample und Vorgeschichte, je größer TAU, je länger dauert Anstieg */ 
        if (val > 0) {
            lmr->res = (lmr->res * TAU + val) / (TAU + 1);
        }
    }
    if (lmr->res > lmr->max) {
        lmr->max = lmr->res;
        DBG_TRC(("pcmroute_lmr:(%d) MAX: %d offset=%d %s %d\n", lmr->slot, lmr->max, rx_offset, rx_pcm ? "PCM" : "LIN", rxlen));
        DBG_TRC(("pcmroute_lmr: %x %x %x %x \n", rxbuf[0], rxbuf[1], rxbuf[2], rxbuf[3]));
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
