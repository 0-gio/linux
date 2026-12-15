/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * Diese Datei wird fuer die Kernelschnittstelle benoetigt
\*--------------------------------------------------------------------------------*/

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#if defined(PCMROUTE_SUPPORT_CODECS) 
#include <linux/capi_codec.h>
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS)  ---*/
#define LOCK_INIT()                     spin_lock_init(&pkcm->lock)
#define LOCAL_LOCK()                    unsigned long flags; spin_lock_irqsave(&pkcm->lock, flags)
#define LOCAL_UNLOCK()                  spin_unlock_irqrestore(&pkcm->lock, flags)

#endif/*--- #if defined(__KERNEL__) ---*/

#if defined(MAINTEST)
#define LOCK_INIT()
#define LOCAL_LOCK()
#define LOCAL_UNLOCK()
#define min(a,b)    ((a) > (b) ? (b) : (a))
#endif/*--- #if defined(MAINTEST) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"

/*--- #define DEBUG_PCMROUTEKERNEL_C ---*/

#if defined(DEBUG_PCMROUTEKERNEL_C)
#define DBG_TRC               DBG_ERR
/*--- #define DBG_TRC(arg)   ---*/
#define DBG_TRC_HEAD                DBG_ERR
/*--- #define DBG_TRC_HEAD(arg) ---*/
#else/*--- #if defined(DEBUG_PCMROUTE_C) ---*/
#define DBG_TRC(arg)  
#define DBG_TRC_HEAD(arg)
/*--- #define DBG_TRC_HEAD        DBG_ERR ---*/
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_C) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_kernel {
    /*--- Callback(Kernel) wird getriggert, wenn sich die Verschaltung aendert  ---*/
    void (*user_settimeslot)(struct _user_settimeslotparam *usersettimeslotparam);
    /*--- Callback(Kernel) wird getriggert, DTMF's empfangen werden ---*/
    void (*DTMF_Ind)(unsigned char slot_idx, unsigned char dtmf);
#if defined(__KERNEL__)
    spinlock_t lock;
#endif/*--- #if defined(__KERNEL__) ---*/
    struct _pcmroute_memshared *SharedMemory;
    struct _slotentry *SlotTabKernel;
    struct _slotlistentrymem SlotListKernel[MAX_LISTENTRIES];        /*--- wird fuer set-timeslots - AKtionen parallel gehalten, damit GetTimeSlot synchron funktioniert ---*/
    struct _slotconnection_list SlotConnectionListKernel;
#if defined(PCMROUTE_SUPPORT_CODECS)
    void (*codec_availstatus)(enum _capicodec_id codec_id, uint32 on);
    void (*codec_disconnectind)(unsigned char slot, enum _capicodec_id codec_id, uint32 error, unsigned char *param);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
};
static struct _pcmroute_kernel gPcmrouteKernel;

/*--------------------------------------------------------------------------------*\
 * PCMLINK_NO_VOICE_DSP: Funktion aus PCMRoute()
 * DSP-Mode: Aufruf beim dequeue
\*--------------------------------------------------------------------------------*/
#if !defined(PCMLINK_NO_VOICE_DSP)
void l_pcmroute_signalize_usersettimeslot(struct _user_settimeslotparam *usersettimeslotparam){
#else/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
void pcmroute_signalize_usersettimeslot(struct _user_settimeslotparam *usersettimeslotparam){
#endif/*--- #else ---*//*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    assert(pkcm->SharedMemory);
#if defined(PCMLINK_NO_VOICE_DSP)
    pkcm->SharedMemory->context++;
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    if(pkcm->user_settimeslot) {
        pkcm->user_settimeslot(usersettimeslotparam);
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    pkcm->SharedMemory->context--;
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
}
/*--------------------------------------------------------------------------------*\
 * wird vom Kernelpart gesetzt
\*--------------------------------------------------------------------------------*/
static void l_pcmroute_setslottab(struct _slotconnection_list *pscl, struct _slotentry *SlotTab, unsigned char SlotEntries) {
    unsigned char slot_idx;
    for(slot_idx = 0; slot_idx < SlotEntries; slot_idx++) {
        struct _slotentry_priv *pslot    = pscl->pSlotTab + slot_idx;
        struct _slotentry *srcslot = SlotTab + slot_idx;
        pslot->RefChan          = srcslot->RefChan;
        pslot->rxCodecParam     = srcslot->rxCodecParam;
        pslot->txCodecParam     = srcslot->txCodecParam;
        /*--- die Callbacks sind dsp-seitig natuerlich eigene, dient hier nur als Kennung (wo eben benoetigt) ---*/
        pslot->rxfree_slotdata  = (void *)srcslot->rxfree_slotdata;
        pslot->rxget_slotdata   = (void *)srcslot->rxget_slotdata;
        pslot->txalloc_slotdata = (void *)srcslot->txalloc_slotdata;
        pslot->txput_slotdata   = (void *)srcslot->txput_slotdata;
        pslot->user_slotparam   = (void *)srcslot->user_slotparam;
        pslot->userfilter       = (void *)srcslot->userfilter;
#if defined(MAINTEST)
        DBG_ERR(("[%02x] %s rx %s tx %s %p \n", slot_idx, srcslot->Name, name_slot_codecparam(pslot->rxCodecParam), name_slot_codecparam(pslot->txCodecParam), pslot->userfilter));
#endif/*--- #if defined(MAINTEST) ---*/
    }
    /*--- der PCM-Router soll dann zum 2. mal initialisieren ---*/
    pscl->SlotTabEntries  = SlotEntries | PCMROUTER_INITPART_SLOTLIST;
}
/*--------------------------------------------------------------------------------*\
 * user_settimeslot: wird getriggert wenn sich Timeslots aendern -> sinnvoll fuer Hw-Verschaltung
 * hwcross_possible: falls die 2 Slots exklusiv miteinander verschaltet, so ist Hw-Cross moeglich
 * SlotTab: NULL: Aufruf initial (noch in modul_init) um SharedMemory zu holen, 
 * da mit verlassen von modul_init schon der Codec-Treiber geladen wird
 * (eigentlich nur im Modus PCMLINK_NO_VOICE_DSP relevant)
\*--------------------------------------------------------------------------------*/
void PCMRoute_Init(struct _slotentry *SlotTab, unsigned char SlotEntries, 
                   void (*user_settimeslot)(struct _user_settimeslotparam *usersettimeslotparam),
                   void (*DTMF_Ind)(unsigned char slot_idx, unsigned char dtmf)){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _pcmroute_memshared *SharedMemory;
    
    if(SlotTab == NULL) {
        /*--- hack wegen Codec-Anmeldung ---*/
        memset(&gPcmrouteKernel, 0, sizeof(gPcmrouteKernel));
        LOCK_INIT();
#if defined(PCMLINK_NO_VOICE_DSP)
        /*--- Router initialisieren (Signature etc.) ---*/
        pcmroute_memshared_routerinit();
#endif/*--- #else ---*//*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
        pkcm->SharedMemory = pcmroute_getsharedmem();
        return;
    }
    SharedMemory = pkcm->SharedMemory;
    if(SharedMemory == NULL) {
        DBG_ERR(("%s: Can't get SharedMemory\n", __func__));
        return;
    }
    if(SharedMemory->signature_a != SIGNATURE_A()) {
        DBG_ERR(("%s:invalid signature_a %x %x\n", __func__, SharedMemory->signature_a, SIGNATURE_A()));
    }
    if(SharedMemory->signature_b != SIGNATURE_B()) {
        DBG_ERR(("%s:invalid signature_b %x %x\n", __func__, SharedMemory->signature_b, SIGNATURE_B()));
    }
    if(SlotEntries > MAX_SLOTENTRIES) {
        assert(SlotEntries < MAX_SLOTENTRIES);
        return;
    }
    DBG_TRC(("%s: %d %x %x\n", __func__, SlotEntries, SIGNATURE_A(), SIGNATURE_B()));
    pkcm->user_settimeslot  = user_settimeslot;
    pkcm->DTMF_Ind          = DTMF_Ind;
    pkcm->SlotTabKernel     = SlotTab;

    /*--- wird fuer set-timeslots - AKtionen parallel gehalten, damit GetTimeSlot synchron funktioniert ---*/
    pcmroute_slotconnectionlist_init(&pkcm->SlotConnectionListKernel,
                                           SlotEntries,
                                           SharedMemory->SlotTab,
                                           MAX_LISTENTRIES,  
                                           pkcm->SlotListKernel, 0);
    
    pcmroute_slotconnectionlist_init(&SharedMemory->SlotConnectionList,
                                           SlotEntries, 
                                           SharedMemory->SlotTab,
                                           MAX_LISTENTRIES,  
                                           SharedMemory->SlotList, 1);
    l_pcmroute_setslottab(&SharedMemory->SlotConnectionList, SlotTab, SlotEntries);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_Init);
#endif/*--- #if defined(PCM_LINK) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRoute_Exit(void){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory) {
        pcmroute_slotconnectionlist_exit(&pkcm->SharedMemory->SlotConnectionList);
        PCMRoute_Init(NULL, 0, NULL, NULL);
    }
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_Exit);
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/

#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *codec_name(enum e_Audio codec) {
    unsigned int bitorder = 0;

    if(codec & 0x8000) {
        bitorder = 1, codec &= ~0x8000;
    }
    switch(codec) {                        
        case AudioG711A:        return " G711A ";
        case AudioG711u:        return " G711u ";
        case AudioVAD:          return "  VAD  ";
        case AudioCNG:          return "  CNG  ";
        case AudioG729:         return "  G729 ";
        case AudioG722_64:      return "G722-64";
        case AudioG722_56:      return "G722-56";
        case AudioG722_48:      return "G722-48"; 
        case AudioG7231:        return "  G7231";
        case AudioGSM:          return "  GSM  "; 
        case AudioSpeex8:       return " Speex8";
        case AudioSpeex16:      return "Speex16";
        case Audio1015:         return "  1015 ";
        case AudioG726_16:      return bitorder ? "G726R16" : "G726-16"; 
        case AudioG726_24:      return bitorder ? "G726R24" : "G726-24";
        case AudioG726_32:      return bitorder ? "G726R32" : "G726-32";
        case AudioG726_40:      return bitorder ? "G726R40" : "G726-40";
        case AudioILBC_20:      return "ILBC-20";
        case AudioILBC_30:      return "ILBC-30";
        case AudioG7222:        return " G722.2";
        case AudioLinear:       return "  LIN  ";
        case AudioISDN:         return "  ISDN ";
        case AudioG711A_16000:  return "G711AWB";
        case AudioG711u_16000:  return "G711uWB";
        case AudioLinear_16000: return "LIN_WB ";
        case AudioClearMode:    return " CLEAR ";
        /* User by the answering machine. Fixed values for easier coding of the answering machine's persistant storage. */
        case AudioSpeexNB3:     return "SpxNB3 "; 
        case AudioSpeexNB4:     return "SpxNB4 "; 
        case AudioSpeexNB5:     return "SpxNB5 ";    
        case AudioG722_64_Transp: return " G722T ";
        default:
            return "   ?   ";
    }
    return "   ?   ";
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

#if defined(PCM_LINK)
extern void pcmlink_ul_display_transpchannel(void);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Abfrage der Einstellungen des Routers
\*--------------------------------------------------------------------------------*/
void PCMRoute_ListRouting(void) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotconnection_list *pscl;
    struct _slotlistentry *pslotlist;
    struct _slotentry_priv *pslot;
    struct _slotentry      *pslot_mips;
    unsigned int slot_idx, rx_idx, set;
    char textbuf[128], textbuf_pre[20];
#if defined(PCMROUTE_SUPPORT_CODECS)
    char codecbuf[32];
    struct _capicodec_statistic codecstat;
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
     char eqbuf[32];
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    pscl = &pkcm->SharedMemory->SlotConnectionList;
    pslotlist = DSP_TO_MIPS_ADDR(pscl->Anker);
    while(pslotlist) {
        set = 0;
        slot_idx     = pslotlist->SinkIdx;
        sprintf(textbuf_pre, "%02x<-%02x %02x:", pslotlist->SinkIdx,pslotlist->SourceIdx[0], pslotlist->SourceIdx[1]);
        if(slot_idx != PCMROUTE_NO_HANDLE) {
            pslot      = pscl->pSlotTab + slot_idx;
            pslot_mips = pkcm->SlotTabKernel + slot_idx;
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
            if(pslot->inst_eq) {
                strcpy(eqbuf, "EQ ");
            } else {
                strcpy(eqbuf, "   ");
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
            codecbuf[0] = 0;
            if(pslot->CODEC_Handle) {
                enum _capicodec_id codec_id = pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].codec_id;
                if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_encodetosink) {
                    if((codec_id == capicodec_flexible) && pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec) {
                        enum e_Audio audio = pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec(pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].handle) >> 16;
                        sprintf(codecbuf, "E:%s", codec_name(audio));
                    } else {
                        sprintf(codecbuf, "E:%s", codec_id == capicodec_T30_to_sff ? "T30_SFF" :
                                                  codec_id == capicodec_sff_to_T30 ? "SFF_T30" : "NEW    ");
                    }
                }
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
            snprintf(textbuf, sizeof(textbuf), " %s%c%s %s%s%s[%02x] %s", 
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
                                        pslot->dtmfgen.ToneIdx ? "[DTMF_GEN: '" : 
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
                                        "",
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
                                        pslot->dtmfgen.ToneIdx ? pcmroute_dtmf_getchar(pslot->dtmfgen.ToneIdx) :
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
                                        ' ',
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
                                        pslot->dtmfgen.ToneIdx  ? "'] ->" : 
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
                                        "",
                                        pslot->DTMFSinkScan_Handle ? "DTMF "  : "     ",
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
                                        eqbuf,
#else/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                                        "",    
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                                        pslot_mips->Name ? pslot_mips->Name : "", slot_idx, 
#if defined(PCMROUTE_SUPPORT_CODECS)
                                        codecbuf[0] ? codecbuf :
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                                        name_slot_codecparam(pslot->txCodecParam)
                                        );
        } else {
            textbuf[0] = 0;
        }
        for(rx_idx = 0 ; rx_idx < 2; rx_idx++) {
            slot_idx     = pslotlist->SourceIdx[rx_idx];
            if(slot_idx != PCMROUTE_NO_HANDLE) {
                unsigned int out_is_packet = 0;
#if defined(PCMROUTE_SUPPORT_LMR)
                char lmrbuf[32];
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
                char plcbuf[32];
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
                set = 1;
                pslot      = pkcm->SharedMemory->SlotTab + slot_idx;
                pslot_mips = pkcm->SlotTabKernel + slot_idx;
#if defined(PCMROUTE_SUPPORT_LMR)
                strcpy(lmrbuf, "      ");
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
                strcpy(plcbuf, "             ");
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
                codecbuf[0] = 0;
                memset(&codecstat, 0, sizeof(codecstat));
                if(pslot->CODEC_Handle) { 
                    unsigned int codec_id;
                    LOCAL_LOCK();
                    codec_id = pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].codec_id;
                    if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_decodefromsrc) {
                        if((codec_id == capicodec_flexible) && pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec) {
                            enum e_Audio audio = pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec(pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].handle) & ((1 << 16) - 1);
                            sprintf(codecbuf, "D:%s", codec_name(audio));
                        } else {
                            sprintf(codecbuf, "D:%s", codec_id == capicodec_T30_to_sff ? "T30_SFF" :
                                                      codec_id == capicodec_sff_to_T30 ? "SFF_T30" : "NEW    ");
                        }
                        if(pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].param.FromSrc_OutSlotParam == SLOT_CODEC) {
                            out_is_packet = 1;
                        }
                    }
                    if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_statistic) {
                        void *handle = pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].handle;
                        pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_statistic(handle, &codecstat);
                    }
                    LOCAL_UNLOCK();
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                if(out_is_packet == 0) {
#if defined(PCMROUTE_SUPPORT_LMR)
                    if(pslot->LMR_Handle) {
                        snprintf(lmrbuf, sizeof(lmrbuf), "LMR(%x)", pkcm->SharedMemory->lmrinstance[pslot->LMR_Handle -1].level);
                    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
                    if(pslot->PLC_Handle) {
                        uint32 ts_sample;
                        unsigned short smp_count;
                        uint32 ts_count  = pkcm->SharedMemory->plcinstance[pslot->PLC_Handle -1].ts_count;
                        uint32 plc_count = pkcm->SharedMemory->plcinstance[pslot->PLC_Handle -1].plc_count
#if defined(PCMROUTE_SUPPORT_CODECS)
                                        +  codecstat.PLC
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                                           ;
                        smp_count        = pkcm->SharedMemory->plcinstance[pslot->PLC_Handle -1].plc_block;
                        pkcm->SharedMemory->plcinstance[pslot->PLC_Handle -1].plc_count = 0;
                        pkcm->SharedMemory->plcinstance[pslot->PLC_Handle -1].ts_count  = 0;
#define PLC_MAX_RANGE   (((1U << 31) / 200) - 1)
                        if(plc_count > PLC_MAX_RANGE) {
                            int divider = plc_count / PLC_MAX_RANGE | 1;
                            plc_count   = PLC_MAX_RANGE;
                            ts_count    = (ts_count / divider) | 1;
                        }
                        ts_sample = ts_count * smp_count;
                        if(ts_sample == 0){
                            ts_sample = 1;
                        }
                        if(plc_count > ts_sample) {
                            /*--- mehr als 100 % sinnfrei, jedoch durch "unlocked"-Abfrage denkbar ---*/
                            plc_count = ts_sample;
                        }
                        if((ts_count > 2 /* sec */ * 125) && (plc_count * 400) / ts_sample) {
                            /*--- ab 0.25 % in Prozent ---*/
                            uint32 percent, fpercent;
                            percent   = (plc_count * 100) / ts_sample;
                            fpercent  = (((plc_count * 400) / ts_sample) & 0x3) * 25;
                            snprintf(plcbuf, sizeof(plcbuf), "%cLC(%3u.%02u %%)", pslot->CEDDetect ? 'F' : 'P', percent, fpercent);
                        } else {
                            snprintf(plcbuf, sizeof(plcbuf), "%cLC(%8u)", pslot->CEDDetect ? 'F' : 'P', plc_count);
                        }
                    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
                    if(pslot->DECTFilter_Handle) {
                        unsigned int cnt;
                        unsigned short gainfiltercnt, dectfilter_cnt;
                        cnt = pcmroute_dectfiltercount(pslot->DECTFilter_Handle, &gainfiltercnt, &dectfilter_cnt);
                        if(cnt != -1) {
                            int len;
                            snprintf(plcbuf, sizeof(plcbuf), "DF%x(%u/%u/%u)", pslot->DECTFilter_Handle, cnt, dectfilter_cnt, gainfiltercnt);
                            len = strlen(plcbuf);
                            /*--- an plcausgabe-groesse ausrichten: ---*/
                            while(len < 13) {
                                plcbuf[len++] = ' ';
                            }
                            plcbuf[len] = 0;
                        }
                    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                }
                STD_PRINTF(("%s Rx%u:%s[%02x(%02x)] %s%s %s %s%s%s%s%s%s\n", 
                                        textbuf_pre,
                                        rx_idx + 1, pslot_mips->Name ? pslot_mips->Name : "",
                                        slot_idx, pslotlist->SaveSourceIdx[rx_idx],
                                        pslot->TxOff ? "[STOP]" : "",
#if defined(PCMROUTE_SUPPORT_CODECS)
                                        codecbuf[0] ? codecbuf :
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                                        name_slot_codecparam(pslot->rxCodecParam),
                                        "",
                                        pslot->EC_Handle &&  (out_is_packet == 0)       ? "EC " : "   ", 
                                        pslot->DTMFScan_Handle &&  (out_is_packet == 0) ? "DTMF "  : "     ",
#if defined(PCMROUTE_SUPPORT_LMR)
                                        lmrbuf,
#else/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
                                        "",
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
                                        plcbuf,
#else/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
                                                              "",
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            							((pslotlist->SinkIdx < pscl->SlotTabEntries) && (pkcm->SharedMemory->SlotTab + pslotlist->SinkIdx)->RxOff) ? "[STOP]" : " ->   ",
                                        (pslotlist->SourceIdx[rx_idx] == pslotlist->SinkIdx) ? "" : textbuf));
            }
        }
        if(set == 0) {
            STD_PRINTF(("%s - fatal error: no src exist\n", textbuf_pre));
        }
        pslotlist = DSP_TO_MIPS_ADDR(pslotlist->next);
    }
#if defined(PCMROUTE_SUPPORT_CODECS)
    /*--- Suche jetzt nicht verbundene aber vom Capistack weiterhin "gefuetterte" Verbindungen ---*/
    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        unsigned int codec_id, val;
        pslot      = pkcm->SharedMemory->SlotTab + slot_idx;
        pslot_mips = pkcm->SlotTabKernel + slot_idx;
        codecbuf[0] = 0;
        /*--- nun alle Slots die CodecHandle haben also wo der Decoder noch arbeitet ---*/
        if(pslot->CODEC_Handle == 0) { 
            continue;
        }
        val = pcmroute_is_slot_activ(pscl, slot_idx, 0);
        if(((val & 0x1) == 1) && ((val & 0x2) == 0x2)) {
            /*--- existiert bereits in einer Senke und Quelle: also bereits angezeigt  ---*/
            continue;
        }
        codec_id = pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].codec_id;
        if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_decodefromsrc) {
            if((codec_id == capicodec_flexible) && pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec) {
                enum e_Audio audio = pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec(pkcm->SharedMemory->codecinstance[pslot->CODEC_Handle -1].handle) & ((1 << 16) - 1);
                sprintf(codecbuf, "D:%s", codec_name(audio));
            } else {
                sprintf(codecbuf, "D:%s", codec_id == capicodec_T30_to_sff ? "T30_SFF" :
                                          codec_id == capicodec_sff_to_T30 ? "SFF_T30" : "NEW    ");
            }
            STD_PRINTF(("ff <- %02x ff:      %s[  (  )] %s\n", 
                                    slot_idx,  pslot_mips->Name ? pslot_mips->Name : "",
                                    codecbuf));
        }
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCM_LINK)
    pcmlink_ul_display_transpchannel();
#endif/*--- #if defined(PCM_LINK) ---*/
    plc_stat();
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_ListRouting);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Charakteristik wie: Laenge, PCM, 16 KHz aus dem uebergebenen CodecParam ermitteln
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_GetCodecParamProfile(enum _slotparameter CodecParam,  unsigned char *pcm, unsigned char *b16khz) {
    return (unsigned int)pcmroute_getlenbycodecparam(CodecParam, pcm, b16khz);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_GetCodecParamProfile);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Vorsicht ! Direkter Zugriff, Fehlerzugriff möglich wenn RefChan per Queue gerade 
 * gesetzt wurde
 * Return: -1 wenn Fehler
 * Empfiehlt sich für Channels, wor RefChan immer Fix
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_GetRefChan(unsigned char slot_idx) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotentry *pslot;

    if(pkcm->SharedMemory == NULL){
        return (unsigned int)-1;
    }
    pslot = pkcm->SlotTabKernel + slot_idx;
    return pslot->RefChan;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_GetRefChan);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define l_pcmroute_enqueue(a,b,c,d, e) {                            \
                                    LOCAL_LOCK();                   \
                                    pcmroute_enqueue_torouter(a,b,c,d, e);   \
                                    LOCAL_UNLOCK();                 \
                                    }    
/*--------------------------------------------------------------------------------*\
 *  sinkslot: Senke nach hierhin sollen die Daten gehen
 *  Rx:  Quelle 1
 *  Rx2: Quelle 2 (Konferenz)
 *
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetTimeSlot(unsigned char sinkslot, unsigned char Rx, unsigned char Rx2){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_entry_timeslot timeslot;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x %x %x\n", __func__, sinkslot, Rx, Rx2));
    {
    LOCAL_LOCK();
    pcmroute_settimeslot(&pkcm->SlotConnectionListKernel, sinkslot, Rx, Rx2);
    LOCAL_UNLOCK();
    }
    timeslot.SourceIdx[0] = Rx;
    timeslot.SourceIdx[1] = Rx2;
    l_pcmroute_enqueue(pkcm->SharedMemory, sinkslot, set_timeslot, &timeslot, sizeof(timeslot));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * sinkslot: Senke 
 * Es wird zusaetzlich geschaut, ob Rx1/Rx2 als Senke fuer sinkslot dient, diese
 * werden dann auch komplett getrennt
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_DisconnectDuplexTimeSlot(unsigned char sinkslot){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x\n", __func__, sinkslot));
    {
    LOCAL_LOCK();
    pcmroute_resetimeslot_duplex(&pkcm->SlotConnectionListKernel, sinkslot);
    LOCAL_UNLOCK();
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, sinkslot, reset_timeslot_duplex, NULL, 0);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_DisconnectDuplexTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * sinkslot: Senke 
 * Es wird geschaut, ob der Timeslot <sinkslot> EINMALIG als Quelle vermerkt
 * Dann wird dessen Senke als Quelle fuer diesen Timeslot verwendet
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RestoreDuplexTimeSlot(unsigned char sinkslot){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x\n", __func__,  sinkslot));
    {
    LOCAL_LOCK();
    pcmroute_restoretimeslot_duplex(&pkcm->SlotConnectionListKernel, sinkslot);
    LOCAL_UNLOCK();
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, sinkslot, restore_timeslot_duplex, NULL, 0);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_RestoreDuplexTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Ermittelt, mit welchen Quellen Senke verbunden
 * verwendet dazu die synchrone SlotConnectionlist  wegen pending queues
 * Funktion kontextfest
 * falls Quelle MULTI_SLOT: MULTI_SLOT wird nur geliefert, wenn SaveSourceIdx = PCMROUTE_NO_HANDLE
 * sonst wird die "echte" Quelle zurueckgeliefert
 * ret: 0 ok (gefunden) sonst nicht gefunden
\*--------------------------------------------------------------------------------*/
unsigned PCMRoute_GetTimeSlot(unsigned char slot, unsigned char *Rx, unsigned char *Rx2) {
    struct _slotlistentry *pslotlist;
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned char _Rx, _Rx2;
    
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        if(Rx) *Rx   = PCMROUTE_NO_HANDLE;
        if(Rx2) *Rx2 = PCMROUTE_NO_HANDLE;
        return 1;
    }
    {
    LOCAL_LOCK();
    pslotlist = pcmroute_findslot_by_sink(&pkcm->SlotConnectionListKernel, NULL, slot);
    if(pslotlist == NULL) {
        LOCAL_UNLOCK();
        DBG_TRC_HEAD(("%s: no found slot %x\n", __func__, slot));
        if(Rx) *Rx   = PCMROUTE_NO_HANDLE;
        if(Rx2) *Rx2 = PCMROUTE_NO_HANDLE;
        return 2;
    }
    LOCAL_UNLOCK();
    }
    _Rx  = pcmroute_get_realsource_idx(&pkcm->SlotConnectionListKernel, pslotlist, 0);
    _Rx2 = pcmroute_get_realsource_idx(&pkcm->SlotConnectionListKernel, pslotlist, 1);
    if(Rx) *Rx   = _Rx;
    if(Rx2) *Rx2 = _Rx2;
    DBG_TRC_HEAD(("%s: slot %x %x %x\n", __func__, slot, _Rx , _Rx2));
    return 0;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_GetTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Ermittelt, wieviele Senken mit folgender Quelle verbunden sind - Slot[num]
 * num: 0 oder 1
 * Funktion kontextfest
 * ret: 0 ok (gefunden) sonst nicht gefunden
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_NumConnectedwithSrc(unsigned char src_idx, unsigned char num) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned int ret = 0;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return ret;
    }
    if(num > 1) {
        DBG_ERR(("%s: invalid num %x!\n", __func__, num));
        return ret;
    }
    {
    LOCAL_LOCK();
    ret = pcmroute_numconnectedwithsrc(&pkcm->SlotConnectionListKernel, src_idx, num);
    LOCAL_UNLOCK();
    }
    DBG_TRC_HEAD(("%s: slot %x connections: %d\n",  __func__, src_idx, ret));
    return ret;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_NumConnectedwithSrc);
#endif/*--- #if defined(PCM_LINK) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int l_slot_confcmp(unsigned char *slotcmp, unsigned char *slotref) {
    unsigned char used[3] = {0,0,0};
    unsigned int i, ii, cnt = 0;
    for(i = 0; i < 3; i++) {
        for(ii = 0; ii < 3; ii++) {
            if(slotref[i] == slotcmp[ii]) {
                if(used[i]) {
                    return 0;
                }
                used[i] = 1;
                cnt++;
                break;
            }
        }
    }
    return cnt == 3 ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
 * Testet ob diese Slot in einer Konferenz involviert
 * Schaut dabei auch die noch zu bearbeitende Queue durch
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
unsigned PCMRoute_IsConference(unsigned char slot, unsigned char *Rx, unsigned char *Rx2) {
    unsigned char slotref[3];
    unsigned char slotcmp[3];
    unsigned int i;

    if(Rx)  *Rx  = PCMROUTE_NO_HANDLE;
    if(Rx2) *Rx2 = PCMROUTE_NO_HANDLE;

    slotref[0] = slot;
    for(i = 0; i < 3; i++) {
        slotcmp[0] = slotref[i];
        if(PCMRoute_GetTimeSlot(slotcmp[0], &slotcmp[1], &slotcmp[2])) {
            return 0;
        }
        if((slotcmp[1] == PCMROUTE_NO_HANDLE) ||(slotcmp[2] == PCMROUTE_NO_HANDLE)) {
            return 0;
        }
        if((slotcmp[0] == slotcmp[1]) || (slotcmp[0] == slotcmp[2]) || (slotcmp[1] == slotcmp[2])) {
            return 0;
        }
        if(i == 0) {
            slotref[1] = slotcmp[1], slotref[2] = slotcmp[2];
        }
        if(l_slot_confcmp(slotcmp, slotref) == 0) {
            return 0;
        }
    }
    if(Rx)  *Rx  = slotref[1];
    if(Rx2) *Rx2 = slotref[2];
    return 1;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_IsConference);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 *  Tausche ALLE OldRx durch NewRx
 *  NewRx:  neue Quelle oder PCMROUTE_OFF
 *  OldRx: alte Quelle aus SaveSlot (first match) oder RxSlot !
 *  Nebeneffekt: MULTI_SLOTS koennen ueber diesen Mechanismus auch ausgetragen werden
 * (OldRx "echter" Slot, aktuell: MULTI_SLOT - ersetzt MULTI_SLOT mit NewRx, da OldRx im SavedSlot) 
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_ReplaceRxTimeSlot(unsigned char NewRx, unsigned char OldRx){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned int lNewRx;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x -> %x\n",  __func__, OldRx, NewRx));
    {
    LOCAL_LOCK();
    pcmroute_setrxtimeslot(&pkcm->SlotConnectionListKernel, OldRx, NewRx);
    LOCAL_UNLOCK();
    }
    lNewRx = NewRx;
    l_pcmroute_enqueue(pkcm->SharedMemory, OldRx, set_rxtimeslot, &lNewRx, sizeof(lNewRx));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_ReplaceRxTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Falls die Quellen dieses Slots durch einen MultiSrcSlot "verdraengt" wurde, wird dieser 
 * hiermit wieder restauriert
 * Es wird NUR Quelle1 restauriert !
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RestoreRxTimeSlot(unsigned char slot){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x -> saved\n", __func__,  slot));
    {
    LOCAL_LOCK();
    pcmroute_resetmultislot(&pkcm->SlotConnectionListKernel, slot);
    LOCAL_UNLOCK();
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, reset_multislot, NULL, 0);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_RestoreRxTimeSlot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Triggert userset-Funktion fuer slot (auch ohne Aenderung)
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RefreshTimeslot(unsigned char slot){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
#if defined(PCMLINK_NO_VOICE_DSP)
    assert(pkcm->SharedMemory->context != 2); /*--- nicht aus Callback user_settimeslot() verwenden (Rekursionsgefahr!) ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC_HEAD(("%s: %x -> saved\n",  __func__, slot));
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, refresh_timeslot, NULL, 0);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_RefreshTimeslot);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Aendere Routingdaten: CodecParam (SLOT_LIN,...)
 * Das setzen der Codec erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotCodecParam(unsigned char slot, enum _slotparameter TxCodec, enum _slotparameter RxCodec) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_entry_slotparam slotparam;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("%s: slot %x SinkCodec: %s(%x) SrcCodec%s(%x)\n", __func__, slot, 
                                                                name_slot_codecparam(TxCodec),
                                                                TxCodec, 
                                                                name_slot_codecparam(RxCodec),
                                                                RxCodec));
    assert((TxCodec & ~SLOT_PARAM_CODEC_MASK) == 0);
    assert((RxCodec & ~SLOT_PARAM_CODEC_MASK) == 0);
    slotparam.txCodecParam = TxCodec & SLOT_PARAM_CODEC_MASK;
    slotparam.rxCodecParam = RxCodec & SLOT_PARAM_CODEC_MASK;
#if defined(PCMLINK_NO_VOICE_DSP)
    /*--- dieser Part wird auc direkt aus dem context user_settimeslot() aufgerufen -> rekursion verhindern! ---*/
    slotparam.context      = pkcm->SharedMemory->context;
#else/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    slotparam.context      = 0;
#endif/*--- #else ---*//*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_slotparam, &slotparam, sizeof(slotparam));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetSlotCodecParam);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Aendere Feature des Slots: 
 * Param: veroderbar:
 *        SLOT_CED_NO_ANSam/ 0      
 *        SLOT_NO_EC/0
 *        SLOT_QUANT/0 (wird nur initial fuer FPGA-Channel benoetigt - nur Bedeutung fuer EC "oben" + FPGA-Slot aus G711-Quelle (7330, 6312...)) 
 * ParamMask: (veroderbar - welches Featurebit soll geaendert werden)       
 *        SLOT_CED_NO_ANSam / 0      
 *        SLOT_NO_EC / 0
 *        SLOT_QUANT/0 
 * Das setzen der Codec erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotFeatureParam(unsigned char slot, enum _slotparameter Param, enum _slotparameter ParamMask) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_entry_slotparam slotparam;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("%s: slot %x %x %x\n", __func__, slot, Param, ParamMask));
    slotparam.txCodecParam       = Param & SLOT_PARAM_FEAT_MASK;
    slotparam.rxCodecParam       = Param & SLOT_PARAM_FEAT_MASK;
    slotparam.rxtxCodecParamMask = ParamMask & SLOT_PARAM_FEAT_MASK;
#if defined(PCMLINK_NO_VOICE_DSP)
    /*--- dieser Part wird auch direkt aus dem context user_settimeslot() aufgerufen -> rekursion verhindern! ---*/
    slotparam.context      = pkcm->SharedMemory->context;
#else/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    slotparam.context      = 0;
#endif/*--- #else ---*//*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_slotparam_feat, &slotparam, sizeof(slotparam));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetSlotFeatureParam);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * setze slotspezifische Userdaten (UserCallback)
 * Wird z.B. benötigt um DSP-Linkebene die Konfigurationen Rx/Tx/EC/16KHz 
 * zu vermitteln
 * 
 * Das Setzen der Userparam erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotUserParam(unsigned char slot, unsigned char *Userdata, unsigned int UserLen) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    if(UserLen > sizeof(union _typedata)) {
        DBG_ERR(("%s: to much userdata \n", __func__));
        return;
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_userparam, Userdata, UserLen);
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetSlotUserParam);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Alle Daten zu diesem Slot werden blockiert, d.h es geht auch kein DTMF-Scan etc.
 * Das setzen von RxOff erfolgt erst in PCMRoute()
 * Achtung! bei Aenderung der Verschaltung wird dieses Flag NICHT resetet
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RxOff(unsigned char slot, unsigned int RxOff){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("PCMRoute_RxOff: slot %x %s\n", slot, (RxOff) ? "off" : "on"));
    RxOff = RxOff ? 0x1 : 0;
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_txrxonoff, &RxOff, sizeof(RxOff));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_RxOff);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Alle Slots die von diesem Slot empfangen bekommen nur Ruhedaten
 * Ausnahme: PCMRoute_DTMFGen() funktioniert weiterhin
 * Das setzen von TxOff erst in PCMRoute()
 * Achtung! bei Aenderung der Verschaltung wird dieses Flag IMMER resetet
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_TxOff(unsigned char slot, unsigned int TxOff){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("PCMRoute_TxOff: slot %x %s\n", slot, (TxOff) ? "off" : "on"));
    TxOff = TxOff ? 0x81 : 0x80;
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_txrxonoff, &TxOff, sizeof(TxOff));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_TxOff);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * nur fuer Debug-Zwecke!
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_SetContext(unsigned int context){
#if defined(PCMLINK_NO_VOICE_DSP)
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned int ret = pkcm->SharedMemory->context;
    pkcm->SharedMemory->context = context;
    return ret;
#else/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
    context = context;
    return 0;
#endif/*--- #else ---*//*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetContext);
#endif/*--- #if defined(PCM_LINK) ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRoute_LMR(unsigned char slot, unsigned int on){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    on = on ? 1 : 0;
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_lmr, &on, sizeof(on));
    return;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_LMR);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRoute_LMRReset(unsigned char slot){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned int on = 2;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_lmr, &on, sizeof(on));
    return;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_LMRReset);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Schaltet den Equalizer hinzu/ab
 * eq == NULL: ausschalten
\*--------------------------------------------------------------------------------*/
void PCMRoute_Equalizer(unsigned char slot, struct _pcmroute_eq *eq){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    if(eq == NULL) {
        l_pcmroute_enqueue(pkcm->SharedMemory, slot, unset_eq, NULL, 0);
    } else {
        l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_eq, eq, sizeof(struct _pcmroute_eq));
    }
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_Equalizer);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * DetectLevel: < 0 Abfragen sonst setzen wobei 0 OFF entspricht !
 * Returnwert: 0 nicht detektiert
\*--------------------------------------------------------------------------------*/
int PCMRoute_LMRSetGetLevel(unsigned char slot, int DetectLevel){
    struct _slotconnection_list *pscl;
    int ret = 0;
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotentry_priv *pslot;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return 0;
    }
    pscl = &pkcm->SharedMemory->SlotConnectionList;
    if(slot >= pscl->SlotTabEntries) {
        DBG_ERR(("%s: invalid slot %x DetectLevel %d\n", __func__, slot, DetectLevel));
        return 0;
    }
#if !defined(NDEBUG)
    if(DetectLevel > 0) {DBG_TRC_HEAD(("%s: slot %x DetectLevel %d\n", __func__, slot, DetectLevel));}
#endif/*--- #if !defined(NDEBUG) ---*/
    pslot = pscl->pSlotTab + slot;
    if(DetectLevel < 0) {
        LOCAL_LOCK();
        if(pslot->LMR_Handle) {
            ret = pcmroute_lmrsetgetlevel(&pkcm->SharedMemory->lmrinstance[pslot->LMR_Handle - 1], DetectLevel);
        }
        LOCAL_UNLOCK();
    } else {
        DetectLevel <<= 8;  /*--- die oberen bits zum setget ---*/
        l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_lmr, &DetectLevel, sizeof(DetectLevel));
    }
    return ret; 
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_LMRSetGetLevel);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/

#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot auf DTMF-Listen an/aus + herausfiltern der DTMF's
 * Momentan nur fuer Lineardaten!
 * flag: 0x0 fuer SLICS (direkt am Quelleingang)
 * flag: 0x1 Senken-DTMF 
 * verodert mit: 0x2 Delete-Sample
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFListen(unsigned char slot, unsigned int on, unsigned int flag){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    if(on) {
        on |= flag << 1; 
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_dtmfscan, &on, sizeof(on));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_DTMFListen);
#endif/*--- #if defined(PCM_LINK) ---*/
#if !defined(NDEBUG)
/*--------------------------------------------------------------------------------*\
 * nur fuer Testzwecke
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFTestScan(unsigned char slot, enum _slotparameter CodecParam, unsigned char *rxbuf, unsigned short *rxlen){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotconnection_list *pscl;
    struct _slotentry_priv *pslot;
    if(*rxlen == 0 || rxbuf == NULL) {
        return;
    }
    pscl = &pkcm->SharedMemory->SlotConnectionList;
    if(slot  >= pscl->SlotTabEntries) {
        DBG_ERR(("%s: invalid slot %x\n", __func__, slot));
        return;
    }
    pslot = pscl->pSlotTab + slot;
    if(pslot->DTMFScan_Handle) {
        if(pslot->DTMFScan_Handle) {
            /*--- testweise DTM-Scanner aufrufen ---*/
            /*--- DBG_ERR(("<%x:%d %10B\n", slot, *rxlen, rxbuf)); ---*/
            pcmroute_dtmfscan(&pkcm->SharedMemory->dtmfscaninstance[pslot->DTMFScan_Handle-1], CodecParam, &rxbuf, rxlen);
        }
    }
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_DTMFTestScan);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if !defined(NDEBUG) ---*/
#if defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * PCMLINK_NO_VOICE_DSP: Funktion aus DTMF pcmroute_dtmfscan() 
 * DSP-Mode: Aufruf beim dequeue
\*--------------------------------------------------------------------------------*/
void pcmroute_dtmf_indication(unsigned char slot_idx, unsigned char dtmf){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    DBG_TRC(("%s: slot %x DTMF '%c'\n", __func__, slot_idx, dtmf));
    if(pkcm->DTMF_Ind) {
        pkcm->DTMF_Ind(slot_idx, dtmf);
    }
}
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/

#if defined(PCMROUTE_SUPPORT_DTMFGEN)
/*--------------------------------------------------------------------------------*\
 * DTMFTone: ASCII: '0'-'9', '*', '#', 'A', 'B' 'C' 'D' (maximal 100 msec)
 * *                'T' (maximal 75 msec) 
 * Sondertoene:     'P': (pieps) 425 Hz 'Q':(quietsch) 450 Hz 'S': 425 Hz + 450 Hz  (maximal 200 msec)
 * 0: Ende
 * gain: Bit 0 - 6 Daempfung/Verstaerkung (0: normal)
 *       Bit 7: wenn gesetzt trotz RxOff Daten raussenden    
 * Nach versendeten DTMF steht automatisch die "vorhergehende" Quelle wieder zur
 * Verfuegung 
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFGen(unsigned char slot, char DTMFTone, char gain) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_entry_dtmftone dtmftone;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    dtmftone.toneidx =  DTMFTone ? PCMRoute_dtmf_getid(DTMFTone) : 0;
    dtmftone.gain    =  gain;

    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_dtmftone, &dtmftone, sizeof(dtmftone));
    return;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_DTMFGen);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot EC an/aus
 * Momentan nur fuer Lineardaten!
 * on > 1: force retrain
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_EC(unsigned char slot, unsigned int on){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    DBG_TRC_HEAD(("%s: slot %x %s\n", __func__, slot, on ? "on" : "off"));
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_ec, &on, sizeof(on));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_EC);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/

#if defined(PCMROUTE_SUPPORT_PLC)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot PLC an/aus
 * Funktion kontextfest
 * on: 2 Faxmode
\*--------------------------------------------------------------------------------*/
void PCMRoute_PLC(unsigned char slot, unsigned int on){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    DBG_TRC_HEAD(("%s: slot %x %s\n", __func__, slot, on ? (on == 1 ? "on" : "fax") : "off"));
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_plc, &on, sizeof(on));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_PLC);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/

#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
 * PCMLINK_NO_VOICE_DSP: Funktion aus  PCMRoute()
 * DSP-Mode: Aufruf beim dequeue
\*--------------------------------------------------------------------------------*/
void pcmroute_signalize_codec_disconnectind(unsigned char slot, enum _capicodec_id codec_id, unsigned int error, unsigned char *param) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;

    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    if(slot  >= pkcm->SharedMemory->SlotConnectionList.SlotTabEntries) {
        DBG_ERR(("%s: invalid slot %x\n", __func__, slot));
        return;
    }
    if(pkcm->codec_disconnectind) {
        /*--- Abbauwunsch mitteilen ---*/
        pkcm->codec_disconnectind(slot, codec_id, error, param);
    }
}
#if defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * Exportiert fuer capi-Codec-Treiber
 * Ret: 0 ok 
 * sonst 1: fehlerhafte struct (NULL oder fehlende obligatorische Fkt.)
 *       2: fehlerhafte codec_id
 *       3: bereits angemeldet
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_RegisterCODEC(struct _capicodec_ctrlstruct *capicodec_ctrlstruct){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    enum _capicodec_id codec_id;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return 1;
    }
    if(capicodec_ctrlstruct == NULL) {
        DBG_ERR(("%s invalid param\n", __func__));
        return 1;
    }
    codec_id =  capicodec_ctrlstruct->codec_id;
    DBG_TRC_HEAD(("%s: id %d\n", __func__, codec_id));
    if((codec_id == capicodec_off) || (codec_id >= capicodec_max)) {
        DBG_ERR(("%s codec_id %d invalid\n", __func__, codec_id));
        return 2;
    }
    if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_open) {
        DBG_ERR(("%s codec_id %d already exist\n", __func__, codec_id));
        return 3;
    }
    {
    LOCAL_LOCK();
    if((capicodec_ctrlstruct->capicodec_open == NULL) || 
       (capicodec_ctrlstruct->capicodec_close == NULL) ||
       ((capicodec_ctrlstruct->capicodec_decodefromsrc == NULL) && ((capicodec_ctrlstruct->capicodec_encodetosink == NULL)))) {
        DBG_ERR(("%s %d function not defined\n", __func__, codec_id));
        LOCAL_UNLOCK();
        return 2;
    }
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].codec_id                   = codec_id;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_open             = capicodec_ctrlstruct->capicodec_open;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_close            = capicodec_ctrlstruct->capicodec_close;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_decodefromsrc    = capicodec_ctrlstruct->capicodec_decodefromsrc;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_encodetosink     = capicodec_ctrlstruct->capicodec_encodetosink;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_supported_codecs = capicodec_ctrlstruct->capicodec_supported_codecs;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec        = capicodec_ctrlstruct->capicodec_get_codec;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_postprocess      = capicodec_ctrlstruct->capicodec_postprocess;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_statistic        = capicodec_ctrlstruct->capicodec_statistic;
    LOCAL_UNLOCK();
    }
    if(pkcm->codec_availstatus) pkcm->codec_availstatus(codec_id, 1);
    return 0;
}
EXPORT_SYMBOL(PCMRoute_RegisterCODEC);
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
#if defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * Exportiert fuer capi-Codec-Treiber
\*--------------------------------------------------------------------------------*/
void PCMRoute_ReleaseCODEC(enum _capicodec_id codec_id){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("%s id %d\n", __func__,  codec_id));
    if((codec_id == capicodec_off) || (codec_id >= capicodec_max)) {
        DBG_ERR(("%s codec_id %d invalid\n", __func__, codec_id));
        return;
    }
    {
    LOCAL_LOCK();
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].codec_id                   = capicodec_off;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_open             = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_close            = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_decodefromsrc    = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_encodetosink     = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_supported_codecs = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_get_codec        = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_postprocess      = NULL;
    pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_statistic        = NULL;
    LOCAL_UNLOCK();
    }
    if(pkcm->codec_availstatus) pkcm->codec_availstatus(codec_id, 0);
}
EXPORT_SYMBOL(PCMRoute_ReleaseCODEC);
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/
/*--------------------------------------------------------------------------------*\
 * Codec adden 
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetCODEC(unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_entry_codecparam codecparam;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s no shared mem !\n", __func__));
        return;
    }
    DBG_TRC_HEAD(("%s: slot %x %s\n", __func__, slot, (codec_id == capicodec_off) ? "off" : "on"));
    if((unsigned int)codec_id == capicodec_signalize_off) {
        /*--- Abbauwunsch signalisieren, Abbau muss dann aber aktiv von Capicodec erfolgen ---*/
        codecparam.codec_id = codec_id;
        l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_codec, &codecparam, sizeof(codecparam));
        return;
    }
    if((unsigned int)codec_id >= capicodec_max) {
        DBG_ERR(("%s: invalid codec_id %x!\n", __func__,  codec_id));
        return;
    }
    codecparam.codec_id = codec_id;
    if(param) {
        memcpy(&codecparam.param, param, sizeof(struct _capicodec_openparam));
        if(param->codec_specificparam) {
            /*--- ist cstruct -> umkopieren ---*/
            codecparam.param.codec_specificparam = pcmroute_alloc_cstruct(pkcm->SharedMemory, param->codec_specificparam); 
        }
    } else {
        assert(codec_id == capicodec_off); /*--- param muss gesetzt sein (ausser wenn off)! ---*/
    }
    l_pcmroute_enqueue(pkcm->SharedMemory, slot, set_codec, &codecparam, sizeof(codecparam));
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetCODEC);
#endif/*--- #if defined(PCM_LINK) ---*/

/*--------------------------------------------------------------------------------*\
 * Interne CODECS (i.d.R. Maske) bzw. interne Parameter der Codec abfragen
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_InternalCODEC(enum _capicodec_id codec_id){
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    unsigned int ret = 0;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return ret;
    }
    if((codec_id > capicodec_off) && (codec_id < capicodec_max)) {
        if(pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_supported_codecs) {
            ret = pkcm->SharedMemory->capicodec_ctrlstructtab[codec_id].capicodec_supported_codecs();
        }
    }
    /*--- DBG_ERR(("%s(id=%d): %x\n", __func__, codec_id, ret)); ---*/
    return ret;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_InternalCODEC);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Installiere Callbacks fuer Blockebene
 * codec_availstatus: Router ruft diese Callback immer auf, wenn ein Register/Release
 * von einem Codectreiber erfolgt
 * codec_disconnectind: vorzeitiges Disconnect aus dem Codec erwuenscht
\*--------------------------------------------------------------------------------*/
void PCMRoute_CODECCallbackIndications(
        void (*codec_availstatus)(enum _capicodec_id codec_id, unsigned int on),
        void (*codec_disconnectind)(unsigned char slot, enum _capicodec_id codec_id, unsigned int error, unsigned char *param)) {
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    if(pkcm->SharedMemory == NULL){
        DBG_ERR(("%s: no shared mem !\n", __func__));
        return;
    }
    pkcm->codec_availstatus     = codec_availstatus;
    pkcm->codec_disconnectind   = codec_disconnectind;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_CODECCallbackIndications);
#endif/*--- #if defined(PCM_LINK) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

#if !defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * falls der eigentliche Router im DSP ist, werden hier die Resultate verarbeitet
 *
\*--------------------------------------------------------------------------------*/
#if defined(MAINTEST)
void MainTestPCMRoute(void){
#else/*--- #if defined(MAINTEST) ---*/
void PCMRoute(void){
#endif/*--- #else ---*//*--- #if defined(MAINTEST) ---*/
    struct _pcmroute_kernel *pkcm = &gPcmrouteKernel;
    struct _slotqueue_from_router *pSlotQueue;
    unsigned int slot_idx;
    unsigned char *rxbuf, *txbuf;
    unsigned char *sharedmem_rx, *sharedmem_tx;
    struct _pcmroute_memshared *pmc = pkcm->SharedMemory;

    if(pmc == NULL){
        DBG_ERR(("PCMRoute: no shared mem !\n"));
        return;
    }
    /*--- die FromRouter-Queue ---*/
    pSlotQueue = &pmc->SlotQueueFromRouter;
    while(pSlotQueue->read_idx != pSlotQueue->write_idx){
        struct _slotqueue_contents_from_router *contents = &pSlotQueue->queue[pSlotQueue->read_idx];
        switch(contents->typ) {
            case dtmf_ind:
                DBG_TRC(("PCMRoute: signalize user_settimeslot: slot=%x dtmf=%c\n", contents->slot, contents->typstruct.dtmf));
                if(pkcm->DTMF_Ind) {
                    pkcm->DTMF_Ind(contents->slot, contents->typstruct.dtmf);
                }
                break;
            case usersettimeslot_ind:
                DBG_TRC(("PCMRoute: signalize user_settimeslot: slot=%x\n", contents->typstruct.user_settimeslotparam.sink_idx));
                pcmroute_signalize_usersettimeslot(&contents->typstruct.user_settimeslotparam);
                break;
        }
        pSlotQueue->read_idx = pcmroute_inc_idx(pSlotQueue->read_idx, MAX_SLOTQUEUEENTRIES);
    }
    sharedmem_rx = DSP_TO_MIPS_ADDR(pmc->rxbuffer);
    sharedmem_tx = DSP_TO_MIPS_ADDR(pmc->txbuffer);
    /*--- Daten zum Router ---*/
    for(slot_idx = 0; slot_idx < pmc->SlotEntries; slot_idx++) {
        struct _pcmrouter_rxbuffer_blk *prx_blk = pmc->rx_blk + slot_idx;
        
        if(prx_blk->actsize && (prx_blk->demandsize == 0)) {
            /*--- actsize gesetzt und demandsize == 0: keine Buffer mehr fuellen ! ---*/
            DBG_TRC(("PCMRoute: rxget_slotdata: stop process\n"));
            prx_blk->actsize = 0;
            continue;
        }
        if(prx_blk->demandsize) {
            struct _slotentry *pslot = pkcm->SlotTabKernel + slot_idx;
            if(pslot->rxget_slotdata) {
                unsigned char *dst = sharedmem_rx + prx_blk->offset; 
                assert(prx_blk->offset);
                prx_blk->actsize = pslot->rxget_slotdata(pslot->RefChan, &rxbuf);
                memcpy(dst, rxbuf, min(prx_blk->actsize, prx_blk->demandsize));
                prx_blk->demandsize = 0;
                DBG_TRC(("PCMRoute: rxget_slotdata: %x offset=%x len=%d  %x %x %x %x\n", slot_idx, prx_blk->offset, prx_blk->actsize,
                            dst[0],dst[1],dst[2],dst[3]));
            }
            if(pslot->rxfree_slotdata) {
                pslot->rxfree_slotdata(pslot->RefChan); 

            }
        }
    }
    /*--- Multislot-Daten zum Router ---*/
    for(slot_idx = 0; slot_idx < MULTI_SLOT_ENTRIES(pmc); slot_idx++) {
        struct _pcmrouter_rxbuffer_multislot *prx_multislot = pmc->rx_multislot + slot_idx;
        
        if(prx_multislot->actsize && (prx_multislot->demandsize == 0)) {
            prx_multislot->slot_idx = PCMROUTE_NO_HANDLE;
            prx_multislot->actsize  = 0;
            /*--- actsize gesetzt und demandsize == 0: keinen Buffer mehr fuellen ! ---*/
            DBG_TRC(("PCMRoute: rxget_slotdatamulti[%x]: stop process\n", slot_idx));
            continue;
        }
        if(prx_multislot->demandsize && (prx_multislot->slot_idx != PCMROUTE_NO_HANDLE)) {
            struct _slotentry *pslot = pkcm->SlotTabKernel + prx_multislot->slot_idx;
            if(pslot->rxget_slotdata) {
                unsigned char *dst = sharedmem_rx + prx_multislot->offset; 
                assert(prx_multislot->offset);
                prx_multislot->actsize = pslot->rxget_slotdata(prx_multislot->RefChan, &rxbuf);
                memcpy(dst, rxbuf, min(prx_multislot->actsize, prx_multislot->demandsize));
                prx_multislot->demandsize = 0;
                DBG_TRC(("PCMRoute: rxget_slotdatamulti[%x]: %x offset=%x len=%d\n", slot_idx, prx_multislot->slot_idx, prx_multislot->offset, prx_multislot->actsize));
            }
            if(pslot->rxfree_slotdata) {
                pslot->rxfree_slotdata(prx_multislot->RefChan); 

            }
        }
    }
    /*--- Daten vom Router ---*/
    for(slot_idx = 0; slot_idx < pmc->SlotEntries; slot_idx++) {
        struct _pcmrouter_txbuffer_blk *ptx_blk = pmc->tx_blk + slot_idx;
        struct _slotentry *pslot                = pkcm->SlotTabKernel + slot_idx;
        if(pslot->userfilter) {
            struct _pcmrouter_txbuffer_userfilter *puserfilter = pmc->tx_userfilter;  /*--- userfilter - wird nur fuer POTS gebraucht ---*/
            assert(sizeof(pmc->tx_userfilter) / sizeof(struct _pcmrouter_txbuffer_userfilter) == 1);  /*--- userfilter - wird nur fuer POTS gebraucht ---*/
            if(puserfilter->actsize) {
                unsigned char *dst = sharedmem_tx + puserfilter->offset; 
                assert(puserfilter->offset);
                /*--- DBG_TRC(("PCMRoute: userfilter: %x %x len=%d\n", slot_idx, puserfilter->offset, puserfilter->actsize)); ---*/
                pslot->userfilter(pslot->RefChan, pslot->rxCodecParam, dst, puserfilter->actsize); 
                puserfilter->actsize = 0;
            }
        }
        if(ptx_blk->actsize) {
            assert(ptx_blk->offset);
            if(pslot->txalloc_slotdata) {
                txbuf = pslot->txalloc_slotdata(pslot->RefChan);
                if(txbuf) {
                    unsigned char *dst = sharedmem_tx + ptx_blk->offset; 
                    DBG_TRC(("PCMRoute: txput_slotdata: %x offset=%x len=%d\n", slot_idx, ptx_blk->offset, ptx_blk->actsize));
                    assert(pslot->txput_slotdata);
                    memcpy(txbuf, dst, ptx_blk->actsize);
                    pslot->txput_slotdata(pslot->RefChan, ptx_blk->actsize);
                }
            }
            ptx_blk->actsize = 0;
        }
    }
}
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/

#if defined(MAINTEST)
#include <termios.h>
#include <sys/param.h>
#include <sys/stat.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <glob.h>
#include <errno.h>
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int _getch() {
    static int ch = -1, fd = 0;
    struct termios neu, alt;
    fd = fileno(stdin);
    tcgetattr(fd, &alt);
    neu = alt;
    neu.c_lflag &= ~(ICANON|ECHO);
    tcsetattr(fd, TCSANOW, &neu);
    ch = getchar();
    tcsetattr(fd, TCSANOW, &alt);
    return ch;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _teststruct {
    FILE *rfp;
    FILE *wfp;
    unsigned char rxbuf[MAX_ROUTING_BUFFERSIZE]; 
    unsigned char txbuf[MAX_ROUTING_BUFFERSIZE];
#define ms_to_samples(t, rate)            (((t)* (rate))/1000)
    unsigned int xdu_count, xdu_smp;
    unsigned int PlcUnderRunLen;
    unsigned int PlcUnderRunStart;
    unsigned int rflag;
    unsigned int tflag;
    unsigned int multislotflag;
} teststruct[MAX_LISTENTRIES];

unsigned short rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short rx_getmultislotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void rxfree_multislotdata(unsigned char slot_idx, unsigned int RefChan);
void userfilter(unsigned char slot_idx, uint32 RefChan, uint32 RxCodecParam, unsigned char *buf, unsigned short len);
unsigned char *txalloc_slotdata(unsigned char slot_idx, unsigned int RefChan);
void tx_put_slotdata(unsigned char slot_idx, unsigned int RefChan, unsigned short len);

struct _slotentry gSlotTable[] = {
/* 0x00 */ { Name: "SLIC1",     RefChan: 0,  rxCodecParam: SLOT_FPGA | SLOT_LIN,                    txCodecParam: SLOT_FPGA| SLOT_LIN,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x01 */ { Name: "SLIC2",     RefChan: 1,  rxCodecParam: SLOT_FPGA | SLOT_LIN,                    txCodecParam: SLOT_FPGA| SLOT_LIN,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x02 */ { Name: "SLIC3",     RefChan: 2,  rxCodecParam: SLOT_FPGA | SLOT_LIN,                    txCodecParam: SLOT_FPGA| SLOT_LIN,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x03 */ { Name: "TMP",       RefChan: 3,  rxCodecParam: SLOT_LIN,                                txCodecParam: SLOT_LIN,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x04 */ { Name: "NT_B1",     RefChan: 4,  rxCodecParam: SLOT_FPGA | SLOT_G722_AVAIL | SLOT_PCM,  txCodecParam: SLOT_FPGA| SLOT_G722_AVAIL | SLOT_PCM,   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x05 */ { Name: "NT_B2",     RefChan: 5,  rxCodecParam: SLOT_FPGA | SLOT_G722_AVAIL | SLOT_I722, txCodecParam: SLOT_FPGA| SLOT_G722_AVAIL | SLOT_I722,  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x06 */ { Name: "POTS",      RefChan: 6,  rxCodecParam: SLOT_FPGA | SLOT_LIN,                    txCodecParam: SLOT_FPGA| SLOT_LIN,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata, userfilter: userfilter},
/* 0x07 */ { Name: "VOIP1",     RefChan: 7,  rxCodecParam: SLOT_DECTFILTER_AVAIL | SLOT_LIN,        txCodecParam: SLOT_LIN,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x08 */ { Name: "VOIP2",     RefChan: 8,  rxCodecParam: SLOT_LIN16,                              txCodecParam: SLOT_LIN16,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x09 */ { Name: "VOIP3",     RefChan: 9,  rxCodecParam: SLOT_PCM16,                              txCodecParam: SLOT_PCM16,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0A */ { Name: "D_TE",      RefChan: 10, rxCodecParam: SLOT_FPGA | SLOT_TRANSP,                 txCodecParam: SLOT_FPGA| SLOT_TRANSP,                  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0B */ { Name: "D_NT",      RefChan: 11, rxCodecParam: SLOT_FPGA | SLOT_TRANSP,                 txCodecParam: SLOT_FPGA| SLOT_TRANSP,                  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0C */ { Name: "TE_B1",     RefChan: 12, rxCodecParam: SLOT_FPGA | SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_QUANT | SLOT_LIN,  txCodecParam: SLOT_FPGA| SLOT_G722_AVAIL | SLOT_LIN,   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0D */ { Name: "TE_B2",     RefChan: 13, rxCodecParam: SLOT_FPGA | SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_QUANT | SLOT_LIN,  txCodecParam: SLOT_FPGA| SLOT_G722_AVAIL | SLOT_LIN,   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0C */ { Name: "TE_BX",     RefChan: 12, rxCodecParam: SLOT_FPGA | SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_QUANT | SLOT_I722,  txCodecParam: SLOT_FPGA| SLOT_G722_AVAIL | SLOT_LIN,   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x0E */ { Name: "MULTI",     RefChan: 14, rxCodecParam: SLOT_LIN | SLOT_MULTISRC,                txCodecParam: SLOT_LIN,                     rxfree_slotdata:  rxfree_multislotdata, rxget_slotdata: rx_getmultislotdata },
/* 0x0F */ { Name: "TRANS16",   RefChan: 15, rxCodecParam: SLOT_LIN16,                              txCodecParam: SLOT_LIN16,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x10 */ { Name: "PLCPCM8",   RefChan: 16, rxCodecParam: SLOT_PCM,                                txCodecParam: SLOT_PCM,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x11 */ { Name: "PLCPCM16",  RefChan: 17, rxCodecParam: SLOT_PCM16,                              txCodecParam: SLOT_PCM16,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x12 */ { Name: "EVERS8",    RefChan: 18, rxCodecParam: SLOT_LIN,                                txCodecParam: SLOT_LIN,                     rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x13 */ { Name: "EVERS16",   RefChan: 19, rxCodecParam: SLOT_LIN16,                              txCodecParam: SLOT_LIN16,                   rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x14 */ { Name: "DECT1",     RefChan: 20, rxCodecParam: SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_G722,  txCodecParam: SLOT_G722_AVAIL | SLOT_G722,  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x15 */ { Name: "DECT2",     RefChan: 21, rxCodecParam: SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_G722,             txCodecParam: SLOT_G722_AVAIL | SLOT_G722,  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x16 */ { Name: "DECT3",     RefChan: 22, rxCodecParam: SLOT_DECTFILTER_AVAIL | SLOT_G722_AVAIL | SLOT_G722,             txCodecParam: SLOT_G722_AVAIL | SLOT_G722,  rxfree_slotdata:  rxfree_slotdata, rxget_slotdata: rx_getslotdata, txalloc_slotdata: txalloc_slotdata, txput_slotdata: tx_put_slotdata },
/* 0x17 *//*---  { Name: "TONE425     ", RefChan: -1,    rxCodecParam: SLOT_PCM | SLOT_MULTISRC,  rxfree_slotdata: PCMRoute_tone425_rxfree_slotdata, rxget_slotdata: PCMRoute_tone425_rx_getslotdata}, ---*/
/* 0x18 *//*---  { Name: "TONE450     ", RefChan: -1,    rxCodecParam: SLOT_PCM | SLOT_MULTISRC,  rxfree_slotdata: PCMRoute_tone450_rxfree_slotdata, rxget_slotdata: PCMRoute_tone450_rx_getslotdata}, ---*/
/* 0x19 *//*---  { Name: "TONEMIXED   ", RefChan: -1,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: PCMRoute_tonemixed_rxfree_slotdata, rxget_slotdata: PCMRoute_tonemixed_rx_getslotdata} ---*/
};
/*--------------------------------------------------------------------------------*\
 * Mappe RefChans nach FPGA-Chans initial
\*--------------------------------------------------------------------------------*/
struct _mapref2fpgachan {
    unsigned char refchan;
    unsigned char hw_chan;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_MapRefChan2FPGAChan(unsigned int RefChan) {
    return RefChan;   
}
signed short Sample[] = {
       2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,   2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,
       2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,   2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,
       2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,   2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,
       2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666,   2341,   9977,  11769,   6666,  -2341,  -9977, -11769,  -6666
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short rx_getmultislotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned char **buf){
    /*--- printf("[main]rx_getmultislotdata: RefChan %x\n", RefChan); ---*/
    *buf = (unsigned char *)Sample;
    RefChan = RefChan;
    return 128;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void rxfree_multislotdata(unsigned char slot_idx __attribute__((unused)),unsigned int RefChan){
    /*--- printf("[main]rx_freemultislot: RefChan %x\n", RefChan); ---*/
    RefChan = RefChan;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short rx_getslotdata(unsigned char slot_idx __attribute__((unused)),unsigned int RefChan, unsigned char **buf) {
    struct _teststruct *ptest;
    char filename[256];
    unsigned char rxbuf[MAX_ROUTING_BUFFERSIZE]; 
    int len, readedlen, CodecParam, idx = 0, smp_cnt, pcm_shift = 0;
    if(RefChan >= MAX_LISTENTRIES) {
        printf("[main]rx_getslotdata: error - for test RefChan %x should be slot_idx\n", RefChan);
        *buf = NULL;
        return 0;
    }
    ptest = &teststruct[RefChan];
    *buf = ptest->rxbuf;

    if(ptest->rflag) {
        *buf = NULL;
        return 0;
    }
    if(ptest->rfp == NULL) {
        sprintf(filename, "%s_in.pcm", gSlotTable[RefChan].Name);    
        printf("[main]rx_getslotdata: open file %s\n", filename);
        ptest->rfp = fopen(filename, "rb");
    }
    if(ptest->rfp == NULL) {
        printf("[main]rx_getslotdata: error - can't open file %s\n", filename);
        ptest->rflag = 1;
        *buf = NULL;
        return 0;
    }
    CodecParam =  gSlotTable[RefChan].rxCodecParam;
    len        = (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN   ? LIN_TRANSFER_SIZE :
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM   ? PCM_TRANSFER_SIZE : 
#if defined(PCMROUTE_SUPPORT_16KHZ)
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16 ? LIN16KHZ_TRANSFER_SIZE  : 
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM16 ? PCM16KHZ_TRANSFER_SIZE  : 
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
                     /*--- jedes zweite Wort ist Dummy! ---*/
                     (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_G722 ? PCM_TRANSFER_SIZE : 
                     (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_I722 ? PCM_TRANSFER_SIZE : 
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
                     0;
    pcm_shift  = (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN   ? 1 :
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM   ? 0 : 
#if defined(PCMROUTE_SUPPORT_16KHZ)
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16 ? 1 : 
                 (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM16 ? 0 
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                : 0;
    smp_cnt = len >> pcm_shift;
    for(;;) {
        unsigned int pos;
        readedlen = fread(&rxbuf[idx], 1, len, ptest->rfp);
        if(readedlen == len) {
            break;
        }
        pos = ftell(ptest->rfp);
        if(pos == 0) {
            break;
        }
        len -= readedlen;
        idx += readedlen;
        fseek(ptest->rfp, SEEK_SET, 0);
    }
    if((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_G722){
        unsigned int src_idx = 0;
        for(idx = 0; idx < len; idx +=2) {
            ptest->rxbuf[src_idx++] = rxbuf[idx]; 
            ptest->rxbuf[src_idx++] = rxbuf[idx + 1]; 
            ptest->rxbuf[src_idx++] = rxbuf[idx]; 
            ptest->rxbuf[src_idx++] = rxbuf[idx + 1];
            /*--- printf("%x %x %x %x\n", ptest->rxbuf[idx], ptest->rxbuf[idx+1], ptest->rxbuf[idx+2], ptest->rxbuf[idx +3]); ---*/
        }
        len = idx;
        smp_cnt = len;
    } else if((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_I722){
        short *p = (short *)ptest->rxbuf;
        for(idx = 0; idx < len; idx++) {
            *p++ = pcmrouter_convpcm_8to16[rxbuf[idx]]; 
            /*--- printf("%x %x %x %x\n", ptest->rxbuf[idx], ptest->rxbuf[idx+1], ptest->rxbuf[idx+2], ptest->rxbuf[idx +3]); ---*/
        }
        len = idx;
        smp_cnt = len;
    } else {
        memcpy(&ptest->rxbuf[idx], rxbuf, len);
    }
    if(ptest->PlcUnderRunStart) {
        if((unsigned int)smp_cnt > ptest->PlcUnderRunStart) {
            smp_cnt = ptest->PlcUnderRunStart;
        }
        ptest->PlcUnderRunStart -= smp_cnt;
    } else {
        if(ptest->PlcUnderRunLen) {
            if(ptest->PlcUnderRunLen > (unsigned int)smp_cnt) {
                ptest->PlcUnderRunLen -= smp_cnt;
                smp_cnt = 0;
            } else {
                *buf = &ptest->rxbuf[ptest->PlcUnderRunLen];
                smp_cnt  = smp_cnt - ptest->PlcUnderRunLen;
                ptest->PlcUnderRunStart = ms_to_samples(ptest->xdu_count, 8000);
                ptest->PlcUnderRunLen   = ms_to_samples(ptest->xdu_smp, 8000);
            }
        }
    }
    /*--- printf("[main]rx_getslotdata(%s) %p len=%d (%d, %d)\n", gSlotTable[RefChan].Name, buf, smp_cnt << pcm_shift, ptest->PlcUnderRunStart, ptest->PlcUnderRunLen); ---*/
    return smp_cnt << pcm_shift;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *txalloc_slotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan){
    struct _teststruct *ptest;
    /*--- printf("[main]txalloc_slotdata(%x)\n", RefChan); ---*/
    if(RefChan >= MAX_LISTENTRIES) {
        printf("[main]txalloc_slotdata: error - for test RefChan %x should be slot_idx\n", RefChan);
        return NULL;
    }
    ptest = &teststruct[RefChan];
    if(ptest->wfp == NULL) {
        char filename[256];
        sprintf(filename, "%s_out.pcm", gSlotTable[RefChan].Name);    
        ptest->wfp = fopen(filename, "wb");
        printf("[main]txalloc_slotdata: open file for write %s\n", filename);
    }
    return ptest->txbuf;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void tx_put_slotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned short len) {
    struct _teststruct *ptest;
    unsigned int CodecParam, idx;
    if(RefChan >= MAX_LISTENTRIES) {
        printf("[main]tx_put_slotdata: error - for test RefChan %x should be slot_idx\n", RefChan);
        return;
    }
    CodecParam =  gSlotTable[RefChan].txCodecParam;
    ptest = &teststruct[RefChan];
    /*--- printf("[main]tx_put_slotdata(%x) len=%d %p\n", RefChan, len, ptest->wfp); ---*/
    if(ptest->wfp) {
        if((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_G722){
            for(idx = 0; idx < len;) {
                fputc(ptest->txbuf[idx++], ptest->wfp);
                fputc(ptest->txbuf[idx++], ptest->wfp);
                idx +=2;
                /*--- assert(ptest->txbuf[idx * 2 + 1] == 0);  ---*/
            }
        } else if((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_I722){
            short *tx = (short *)ptest->txbuf;
/*--- printf("tx_put_slotdata: len: %d: %x %x %x\n", len, tx[0], tx[1], tx[2]);  ---*/
            for(idx = 0; idx < len / 2; idx++) {
                fputc(pcm4ALaw(*tx), ptest->wfp);
                tx++;
            }
        } else {
            fwrite(ptest->txbuf, 1, len, ptest->wfp);
        }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void rxfree_slotdata(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan) {
    /*--- printf("[main]rxfree_slotdata(%x)\n", RefChan); ---*/
    RefChan = RefChan;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void DTMF_Ind(unsigned char RefChan, unsigned char dtmf){
    printf("[main]DTMF: %s %c\n", gSlotTable[RefChan].Name, dtmf);
    return;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void userfilter(unsigned char slot_idx __attribute__((unused)), uint32 RefChan, uint32 RxCodecParam, unsigned char *buf, unsigned short len){
    static FILE *fu;
    if(fu == NULL) {
        fu = fopen("userfilter.pcm", "wb");
        printf("[main]userfilter: RefChan %x len=%d fu=%p\n", RefChan, len, fu);
    }
    if(fu) {
        fwrite(buf, 1, len, fu);
    }
    RxCodecParam = RxCodecParam;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRouteAll(void) {
    DBG_TRC(("\n-------------- DSP ----------------\n"));
#if !defined(PCMLINK_NO_VOICE_DSP)
    pcmroute_dspnewirq();
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
    PCMRoute();
    DBG_TRC(("\n+++++++++++++++ KERNEL ++++++++++++++++\n"));
#if !defined(PCMLINK_NO_VOICE_DSP)
    MainTestPCMRoute();
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
    DBG_TRC(("\n--------------- xxx ----------------\n"));
}
struct _cmd {
    unsigned char cmd;
    unsigned int var1;
    unsigned int var2;
    unsigned int var3;
    unsigned int var4;
};

struct _cmd plctest[] = {
    {cmd: 's', var1: 0x0, var2: 0x12, var3: 0xff },
    {cmd: 's', var1: 0x2, var2: 0x8 , var3: 0xff },
    {cmd: 's', var1: 0x1, var2: 0x7 , var3: 0xff },
    {cmd: 'p', var1: 0x12, var2: 0x1},
    {cmd: 'p', var1: 0x8,  var2: 0x1 },
    {cmd: 'p', var1: 0x7,  var2: 0x1 },
    {cmd: 'u', var1: 0x12, var2: 200, var3: 16},
    {cmd: 'u', var1: 0x7,  var2: 200, var3: 16},
    {cmd: 'l'},
    {cmd: 'n'},
    {cmd: 'u', var1: 0x7,  var2: 0, var3: 8},
    {cmd: 'n'},
    {cmd: 'n'},
    { cmd: 0}
};
struct _cmd equalizelintest[] = {
    {cmd: 'e', var1: 0x1,  var2: 20, var3: -20, var4: 20},  /*--- lin -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x0, var3: 0xff },
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- lin -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x0, var3: 0xff },
    {cmd: 'e', var1: 0x04, var2: 20, var3: -20, var4: 20},  /*--- lin -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x0, var3: 0xff },
    {cmd: 'e', var1: 0x09, var2: 20, var3: -20, var4: 20},  /*--- lin -> pcm16 ---*/
    {cmd: 's', var1: 0x09, var2: 0x0, var3: 0xff },
    {cmd: 'e', var1: 0x14, var2: 20, var3: -20, var4: 20},  /*--- lin -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x0, var3: 0xff },
    { cmd: 0}
};
struct _cmd equalizelin16test[] = {
    {cmd: 'e', var1: 0x1,  var2: 20, var3: -20, var4: 20},  /*--- lin16 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0xf, var3: 0xff },
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- lin16 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0xf, var3: 0xff },
    {cmd: 'e', var1: 0x04, var2: 20, var3: -20, var4: 20},  /*--- lin16 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0xf, var3: 0xff },
    {cmd: 'e', var1: 0x09, var2: 20, var3: -20, var4: 20},  /*--- lin16 -> pcm16 ---*/
    {cmd: 's', var1: 0x09, var2: 0xf, var3: 0xff },
    {cmd: 'e', var1: 0x14, var2: 20, var3: -20, var4: 20},  /*--- lin16 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0xf, var3: 0xff },
    { cmd: 0}
};
struct _cmd equalizepcmtest[] = {
    {cmd: 'e', var1: 0x1,  var2: 20, var3: -20, var4: 20},  /*--- pcm -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x10, var3: 0xff },
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- pcm -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x10, var3: 0xff },
    {cmd: 'e', var1: 0x4,  var2: 20, var3: -20, var4: 20},  /*--- pcm -> pcm ---*/
    {cmd: 's', var1: 0x4,  var2: 0x10, var3: 0xff },
    {cmd: 'e', var1: 0x09, var2: 20, var3: -20, var4: 20},  /*--- pcm -> pcm16 ---*/
    {cmd: 's', var1: 0x09, var2: 0x10, var3: 0xff },
    {cmd: 'e', var1: 0x14, var2: 20, var3: -20, var4: 0},  /*--- pcm -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x10, var3: 0xff },
    { cmd: 0}
};
struct _cmd equalizepcm16test[] = {
    {cmd: 'e', var1: 0x1,  var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x11, var3: 0xff },
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x11, var3: 0xff },
    {cmd: 'e', var1: 0x04, var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x11, var3: 0xff },
    {cmd: 'e', var1: 0x9,  var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> pcm16 ---*/
    {cmd: 's', var1: 0x9,  var2: 0x11, var3: 0xff },
    {cmd: 'e', var1: 0x14, var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x11, var3: 0xff },
    { cmd: 0}
};
struct _cmd equalizeg722test[] = {
    {cmd: 'e', var1: 0x1,  var2: 20, var3: -20, var4: 20},  /*--- g722 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x15, var3: 0xff },
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- g722 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x15, var3: 0xff },
    {cmd: 'e', var1: 0x04, var2: 20, var3: -20, var4: 20},  /*--- g722 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x15, var3: 0xff },
    {cmd: 'e', var1: 0x09, var2: 20, var3: -20, var4: 20},  /*--- g722 -> pcm16 ---*/
    {cmd: 's', var1: 0x09, var2: 0x15, var3: 0xff },
    {cmd: 'e', var1: 0x15, var2: 20, var3: -20, var4: 20},  /*--- g722 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x15, var3: 0xff },
    { cmd: 0}
};
struct _cmd equalizetest[] = {
    {cmd: 'e', var1: 0x8,  var2: 20, var3: -20, var4: 20},  /*--- pcm16 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x11, var3: 0xff },
    {cmd: 'l'},
    { cmd: 0}
};
struct _cmd lintest[] = {
    /*--- lin -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x0, var3: 0xff },
    /*--- lin -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x0, var3: 0xff },
    /*--- lin -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x0, var3: 0xff },
    /*--- lin -> pcm16 ---*/
    {cmd: 's', var1: 0x11, var2: 0x0, var3: 0xff },
    /*--- lin -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x0, var3: 0xff },
    { cmd: 0}
};
struct _cmd lin16test[] = {
    /*--- lin16 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0xf, var3: 0xff },
    /*--- lin16 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0xf, var3: 0xff },
    /*--- lin16 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0xf, var3: 0xff },
    /*--- lin16 -> pcm16 ---*/
    {cmd: 's', var1: 0x11, var2: 0xf, var3: 0xff },
    /*--- lin16 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0xf, var3: 0xff },
    { cmd: 0}
};
struct _cmd pcmtest[] = {
    /*--- pcm -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x10, var3: 0xff },
    /*--- pcm -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x10, var3: 0xff },
    /*--- pcm -> pcm ---*/
    {cmd: 's', var1: 0x4,  var2: 0x10, var3: 0xff },
    /*--- pcm -> pcm16 ---*/
    {cmd: 's', var1: 0x11, var2: 0x10, var3: 0xff },
    /*--- pcm -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x10, var3: 0xff },
    { cmd: 0}
};
struct _cmd pcm16test[] = {
    /*--- pcm16 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x11, var3: 0xff },
    /*--- pcm16 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x11, var3: 0xff },
    /*--- pcm16 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x11, var3: 0xff },
    /*--- pcm16 -> pcm16 ---*/
    {cmd: 's', var1: 0x9,  var2: 0x11, var3: 0xff },
    /*--- pcm16 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x11, var3: 0xff },
    { cmd: 0}
};
struct _cmd g722test[] = {
    /*--- g722 -> lin  ---*/
    {cmd: 's', var1: 0x1,  var2: 0x15, var3: 0xff },
    /*--- g722 -> lin16 ---*/
    {cmd: 's', var1: 0x8,  var2: 0x15, var3: 0xff },
    /*--- g722 -> pcm ---*/
    {cmd: 's', var1: 0x04, var2: 0x15, var3: 0xff },
    /*--- g722 -> pcm16 ---*/
    {cmd: 's', var1: 0x09, var2: 0x15, var3: 0xff },
    /*--- g722 -> g722 ---*/
    {cmd: 's', var1: 0x14, var2: 0x15, var3: 0xff },
    { cmd: 0}
};
struct _cmd conf1[] = {
    {cmd: 's', var1: 0x0,  var2: 0x1, var3: 0x14 },
    {cmd: 's', var1: 0x1,  var2: 0x0, var3: 0x14 },
    {cmd: 's', var1: 0x14,  var2: 0x1, var3: 0x0 },
    {cmd: 'l'},
    { cmd: 0}
};
struct _cmd conf2[] = {
    {cmd: 's', var1: 0x16,  var2: 0x15, var3: 0x14 },
    {cmd: 's', var1: 0x15,  var2: 0x16, var3: 0x14 },
    {cmd: 's', var1: 0x14,  var2: 0x16, var3: 0x15 },
    {cmd: 'l'},
    { cmd: 0}
};
struct _cmd plcpcmtest[] = {
    {cmd: 's', var1: 0x0, var2: 0x10, var3: 0xff },
    {cmd: 'p', var1: 0x10, var2: 0x1},
    {cmd: 'u', var1: 0x10, var2: 200, var3: 16},
    {cmd: 'l'},
    { cmd: 0}
};
#define cmdarg2(format, a, b) if(initial) a = initial->var1, b = initial->var2; else scanf(format, &a, &b); 
#define cmdarg3(format, a, b, c) if(initial) a = initial->var1, b = initial->var2, c = initial->var3; else scanf(format, &a, &b, &c); 
#define cmdarg4(format, a, b, c, d) if(initial) a = initial->var1, b = initial->var2, c = initial->var3, d = initial->var4;  else scanf(format, &a, &b, &c, &d); 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int main(int argc, char **argv) {
    int c, slot, Rx, Rx2, change = 0, Count = 0, on;
    unsigned  lmr_slot = -1;
    struct _cmd *initial = NULL;
    unsigned int xdu_count, xdu_smp, start = 0;
    int lgain, mgain, hgain;
    struct _pcmroute_eq eq;

    pcmroute_memshared_routerinit();
#if !defined(PCMLINK_NO_VOICE_DSP)
    UBIK2_Init();
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
    PCMRoute_Init(NULL, 0, NULL, NULL);
    PCMRoute_Init(gSlotTable, sizeof(gSlotTable) / sizeof(struct _slotentry), NULL, DTMF_Ind);
    if(argc > 1) {
        start = atoi(argv[1]);
    }
    switch(start) {
        case 1: initial = plctest; break;
        case 2: initial = plcpcmtest; break;
        case 3: initial = equalizelintest; break;
        case 4: initial = equalizelin16test; break;
        case 5: initial = equalizepcmtest; break;
        case 6: initial = equalizepcm16test; break;
        case 7: initial = equalizeg722test; break;
        case 8: initial = equalizetest; break;

        case 9: initial  = lintest; break;
        case 10: initial = lin16test; break;
        case 11: initial = pcmtest; break;
        case 12: initial = pcm16test; break;
        case 13: initial = g722test; break;
        case 14: initial = conf1; break;
        case 15: initial = conf2; break;
    }
    do {
        if(initial) {
            c = initial->cmd;
            if(c == 0) {
                initial = NULL;
            }
        } else {
            c = _getch();
        }
        switch(c) {
            case 's':
                printf("setslot: <sinkslot> <rx> <rx2>\n");
                cmdarg3("%x %x %x", slot, Rx, Rx2);
                PCMRoute_SetTimeSlot((unsigned char)slot,(unsigned char) Rx, (unsigned char)Rx2);
                change = 1;
                break;
            case 'q':
                break;
            case 'p':
                printf("plc: <slot> <on>\n");
                cmdarg2("%x %x", slot, on);
                PCMRoute_PLC(slot, on);
                if(slot >= (int)MAX_LISTENTRIES) { 
                    break;
                }
                if(on == 0) {
                    teststruct[slot].PlcUnderRunLen = 0;
                    break;
                }
                break;
            case 'u':
                printf("underrun <slot>: after <x> msec for <y> msec (base 8 KHz)\n");
                cmdarg3("%x %d %d", slot, xdu_count, xdu_smp);
                if(slot >= (int)MAX_LISTENTRIES) { 
                    break;
                }
                teststruct[slot].xdu_count = xdu_count, teststruct[slot].xdu_smp = xdu_smp;
                teststruct[slot].PlcUnderRunStart = ms_to_samples(xdu_count, 8000);
                teststruct[slot].PlcUnderRunLen   = ms_to_samples(xdu_smp, 8000);
                printf("PLC slot %x after %d samples for %d samples (%d, %d)\n", slot, teststruct[slot].PlcUnderRunStart, teststruct[slot].PlcUnderRunLen, xdu_count, xdu_smp);
                break;
            case 'n':
                Count = 125 * 5;    /*--- 1 sec * x ---*/
                printf("Calc %d msec\n", (Count * 1000) / 125);
                break;
            case 'L':
                printf("lmr: <slot> <level> (1-8)\n");
                cmdarg2("%x %x", lmr_slot, on);
                PCMRoute_SetTimeSlot((unsigned char)slot,(unsigned char) slot, (unsigned char)PCMROUTE_NO_HANDLE);
                PCMRoute_LMR(slot, on);
                PCMRoute_LMRSetGetLevel(lmr_slot, on);
                change = 1;
                break;
            case 'l':
                PCMRouteAll();
                PCMRoute_ListRouting();
                break;
            case 'e':
                printf("equalize: <slot> low mid high (-20 ... 20 dB)\n");
                cmdarg4("%x %d %d %d", slot, lgain, mgain, hgain);

                eq.lowfreq  = 226;
                eq.highfreq = 2000;
                eq.lowgain  = lgain;  
                eq.midgain  = mgain, 
                eq.highgain = hgain;
                PCMRoute_Equalizer(slot , &eq);
                break;
            case 'E':
                printf("equalize: <slot> <dummy>\n");
                cmdarg2("%x %x", slot, on);
                PCMRoute_Equalizer(slot , NULL);
                break;
            case 'd':
                printf("dtmf listen: <slot> <on(1/2)>\n");
                cmdarg2("%x %x", slot, on);
                PCMRoute_DTMFListen(slot, on, on == 2 ? 1 : 0);
                break;
        }
        while(Count) {
            Count--;
            if(change && Count == 0) {
                PCMRoute_ListRouting();
            }
            PCMRouteAll();
            if(lmr_slot < MAX_LISTENTRIES) {
                if(PCMRoute_LMRSetGetLevel(lmr_slot, -1) == 1) {
                    printf("lmr detect %d\n", lmr_slot);
                    PCMRoute_LMRSetGetLevel(lmr_slot, 0) ;
                    lmr_slot = -1;
                }
            }
        }
        if(initial) initial++;
    } while(c != 'q'); 

    PCMRoute_Exit();
    return 0;
}
#endif/*--- #if defined(MAINTEST) ---*/
