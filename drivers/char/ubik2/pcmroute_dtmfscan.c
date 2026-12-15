/*---------------------------------------------------------------------------*\
 * PCM-Router-Wrapper fuer dtmf_decoder.c
\*---------------------------------------------------------------------------*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

#if defined(PCMROUTE_SUPPORT_DTMFSCAN)

#if defined(DEBUG_PCMROUTE_DTMFSCAN)
#define DBG_TRC          DBG_ERR   
#else/*--- #if defined(DEBUG_PCMROUTE_DTMFSCAN) ---*/
#define DBG_TRC(arg)
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_DTMFSCAN) ---*/

#include "dtmf_decoder.h"

static DTMF_DECODER rxDTMFs[PCMROUTE_SUPPORT_DTMFSCAN];

/*--------------------------------------------------------------------------------*\
 * DTMF-Scan allozieren und reseten
 * Returnwert: Handle (!= 0)
\*--------------------------------------------------------------------------------*/
unsigned char pcmroute_dtmfscanalloc(struct _pcmroute_dtmfscan *dtmfscantab, unsigned char slot, unsigned char deleteSample) {
    struct _pcmroute_dtmfscan *savedtmfscantab = NULL;
    unsigned int i;
    int idx = -1; 

    for(i = 0; i < PCMROUTE_SUPPORT_DTMFSCAN; i++) {
        if(dtmfscantab->used == 0) {
            if(idx == -1) {
                savedtmfscantab = dtmfscantab;
                idx = i;
            }
        } else if(dtmfscantab->slot == slot) {
            DBG_ERR(("pcmroute_dtmfscanalloc(%x): re-use\n", slot));
            savedtmfscantab = dtmfscantab;
            idx = i;
            break;
        }
        dtmfscantab++;
    }
    if(savedtmfscantab == NULL) {
        DBG_ERR(("pcmroute_dtmfscanalloc(%x): failed\n", slot));
        return 0;
    }
    savedtmfscantab->used         = 1;
    savedtmfscantab->slot         = slot;
    savedtmfscantab->bkanal       = idx;
    savedtmfscantab->CodecParam   = (uint32)-1;
    savedtmfscantab->deleteSample = deleteSample;
    if(deleteSample) memset(savedtmfscantab->delaybuf, 0, sizeof(savedtmfscantab->delaybuf));
    return idx + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmfscanfree(struct _pcmroute_dtmfscan *dtmfscan) {
    assert(dtmfscan);
    dtmfscan->used = 0;
}

#if defined(PCMROUTE_SUPPORT_16KHZ)
#define TABSIZE (SLOT_PCM16 + 1)
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#define TABSIZE (SLOT_PCM + 1)
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned char offset[TABSIZE][2] = {
    /*--- SLOT_LIN   = 0x0, ---*/  { 1, 0  },
    /*--- SLOT_PCM   = 0x1, ---*/  { 1, 1  },
#if defined(PCMROUTE_SUPPORT_16KHZ)
    /*--- 16 KHz nur jeden 2. Sample ??? ---*/
    /*--- SLOT_LIN16 = 0x2, ---*/  { 2, 0 },
    /*--- SLOT_PCM16 = 0x3, ---*/  { 2, 1 }
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
};
/*--------------------------------------------------------------------------------*\
 * Falls DeleteSample gesetzt, so wird der Buffer um 8 msec verzoegert, 
 * um vorhergehenden Buffer noch zu loeschen
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmfscan(struct _pcmroute_dtmfscan *dtmfscan, uint32 RxCodecParam, unsigned char **rxbuf, unsigned short *rxlen)
{
    struct DTMF_DECODER *prxDTMF;
    unsigned short rx_pcm, rx_incr, smpcnt, i;
    int dtmf;
    short *p = (short *)*rxbuf;
    int Delete = 0;
    assert(dtmfscan);
    RxCodecParam &= SLOT_PARAM_CODEC_MASK;
    if(RxCodecParam >= TABSIZE) {
        DBG_ERR(("pcmroute_dtmfscan: no support for format %d\n", RxCodecParam));
        return; 
    }
    rx_incr = offset[RxCodecParam][0];
    rx_pcm  = offset[RxCodecParam][1];

    if(rx_pcm) {
        DBG_TRC(("pcmroute_dtmfscan: no support for pcm %d\n", RxCodecParam));
        return;
    }
    prxDTMF =  &rxDTMFs[dtmfscan->bkanal];
    smpcnt = *rxlen >> rx_incr;    /*--- cnt in Samples ---*/
    assert((smpcnt & 0x1F) == 0); /*--- nur vielfaches von 32 erlaubt ---*/
    if(RxCodecParam != dtmfscan->CodecParam) {
        /*--- Reinitialisierung notwendig ---*/
        dtmfscan->CodecParam = RxCodecParam;
        if(dtmfscan->deleteSample) memset(dtmfscan->delaybuf, 0, sizeof(dtmfscan->delaybuf));
        dtmf_decode_reset(prxDTMF);
    }
    for(i = 0; i < smpcnt; i += 32) {    
        dtmf = dtmf_decode_32_samples_8kHz(prxDTMF, p, rx_incr, &Delete);
		if(dtmf != -1) {
            pcmroute_dtmf_indication(dtmfscan->slot, (unsigned char)dtmf);
	    	prxDTMF->nDTMFScanned++;
	    	DBG(("nDTMF %d DTMF %c min_off_f_count %d\n", prxDTMF->nDTMFScanned, (unsigned char)dtmf, prxDTMF->min_off_f_count));
        }
        p += 32 << (rx_incr-1);
    }
    if(dtmfscan->deleteSample) {
        if(Delete) {
            *rxlen = 0;
        }
        if(*rxlen == 0) {
            memset(dtmfscan->delaybuf[dtmfscan->delay_idx], 0,
#if defined(PCMROUTE_SUPPORT_16KHZ)
                                                            rx_incr == 2 ? LIN16KHZ_TRANSFER_SIZE : 
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                                                            LIN_TRANSFER_SIZE); /*--- falls deleteSample gesetzt muss DTMF-Buffer um 8 Mswec verzoegert werden ---*/
        } else {
            memcpy(dtmfscan->delaybuf[dtmfscan->delay_idx], *rxbuf, *rxlen); /*--- falls deleteSample gesetzt muss DTMF-Buffer um 8 Mswec verzoegert werden ---*/
        }
        dtmfscan->delay_idx = (dtmfscan->delay_idx + 1) & 0x1;
        *rxbuf = dtmfscan->delaybuf[dtmfscan->delay_idx]; /*--- um 8msec vezoegerter Buffer zurueck ---*/
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmfscan_init(void) {
    unsigned int i;
    for(i = 0; i < PCMROUTE_SUPPORT_DTMFSCAN; i++)  {
        dtmf_decode_init(&rxDTMFs[i], 0); 
    }
}

#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
