/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * show pcmroute.h for principal function
\*--------------------------------------------------------------------------------*/
#if defined(PCMLINK_NO_VOICE_DSP) || defined(__DSP__) || defined(MAINTEST)

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#if defined(PCMROUTE_SUPPORT_CODECS) 
#include <linux/capi_codec.h>
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS)  ---*/
#endif/*--- #if defined(__KERNEL__) ---*/

#include "pcmroute.h"
#include "pcmroute_intern.h"
//#include "ecdebug.h"
#include "config.h"

/*--- #define DEBUG_PCMROUTE_C ---*/

#if defined(DEBUG_PCMROUTE_C)
#define DBG_TRC               DBG_ERR
/*--- #define DBG_TRC(arg)   ---*/
#else/*--- #if defined(DEBUG_PCMROUTE_C) ---*/
#define DBG_TRC(arg)  
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMROUTE_C) ---*/
/*--- #define DBG_CMD                DBG_ERR ---*/
#define DBG_CMD(arg)
#if PETERS_SILENCE
#   define DBG_CMD_DTMFGEN(arg)
#else
#   define DBG_CMD_DTMFGEN              DBG_ERR
#endif
/*--- #define DBG_CMD_DTMFGEN ---*/
#define DBG_CMD_TIMESLOT(arg)
/*--- #define DBG_CMD_TIMESLOT        DBG_ERR ---*/
/*--- #define DBG_WARN(arg)        ---*/
#if PETERS_SILENCE
#   define DBG_WARN(arg)
#else
#   define DBG_WARN                      DBG_ERR
#endif

#define STATIC

/*--------------------------------------------------------------------------------*\
  private: nonmemshared
\*--------------------------------------------------------------------------------*/
struct _pcmroute_mgr {
    struct _pcmroute_memshared MemShared;
    unsigned char tmp_buf[2][MAX_ROUTING_BUFFERSIZE];
    struct _rxtmp_param rxtmp[MAX_LISTENTRIES];
    unsigned int debug;
    unsigned long fpga_hwmask;
};

#if defined(PCMLINK_NO_VOICE_DSP)
/*--- #define PCMROUTER_STATISTIC ---*/
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) ---*/

#if defined(PCMROUTER_STATISTIC)
#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
#define CLK_TO_USEC(a) ((a) / cycle_clock)

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _pcmroute_statmode {
    stat_enter = 0,
    stat_decoder_leave,
    stat_encoder_leave,
    stat_ec_tx_leave,
    stat_ec_rx_leave,
    stat_postprocess
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_statchunk {
    unsigned long max_consumption;
    unsigned long min_consumption;
    unsigned long triggercount;
    unsigned long sum_consumption;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_statistic {
    struct _pcmroute_statchunk decoder[MAX_LISTENTRIES];
    struct _pcmroute_statchunk encoder[MAX_LISTENTRIES];
    struct _pcmroute_statchunk ec_tx[MAX_LISTENTRIES];
    struct _pcmroute_statchunk ec_rx[MAX_LISTENTRIES];
    struct _pcmroute_statchunk postprocess[1];
} gPcmroute_Stat;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline void pcmroute_statistic_count(enum _pcmroute_statmode mode, unsigned char slot) {
    struct _pcmroute_statchunk *statchunk;
    static unsigned long start_time;
    unsigned long timediff;

    switch(mode) {
        case stat_enter: start_time =  get_cycles(); return;
        case stat_decoder_leave: statchunk = &gPcmroute_Stat.decoder[slot]; break;
        case stat_encoder_leave: statchunk = &gPcmroute_Stat.encoder[slot]; break;
        case stat_ec_tx_leave:   statchunk = &gPcmroute_Stat.ec_tx[slot]; break;
        case stat_ec_rx_leave:   statchunk = &gPcmroute_Stat.ec_rx[slot]; break;
        case stat_postprocess:   statchunk = &gPcmroute_Stat.postprocess[0]; break;
        default: return;
    }
    timediff = TIME_DIFF(get_cycles(), start_time);
    if(statchunk->max_consumption < timediff) {
        statchunk->max_consumption = timediff;
    }
    if((statchunk->min_consumption == 0) || (statchunk->min_consumption > timediff)) {
        statchunk->min_consumption = timediff;
    }
    statchunk->sum_consumption += ((timediff + 128)>> 8);
    statchunk->triggercount++;
}
/*--------------------------------------------------------------------------------*\
 * ret: Gesamtverbrauch (usec)
\*--------------------------------------------------------------------------------*/
static int lpcmroute_stat(struct _pcmroute_statchunk in[], struct _pcmroute_statchunk out[], int maxentries, char *intxt, char *outtxt) {
    int slot;
    unsigned long in_avg, in_avgsum = 0, out_avg, out_avgsum = 0;

    for(slot = 0; slot < maxentries; slot++) {
        if((in && in[slot].triggercount) || (out && out[slot].triggercount)) {
            if(out && out[slot].triggercount) {
                out_avg = CLK_TO_USEC((out[slot].sum_consumption / out[slot].triggercount) << 8);
            } else {
                out_avg = 0;
            }
            if(in && in[slot].triggercount) {
                in_avg = CLK_TO_USEC((in[slot].sum_consumption / in[slot].triggercount) << 8);
            } else {
                in_avg = 0;
            }
            STD_PRINTF(("[%x]%s(%.4d): max: %.4d min %.4d avg %.4d - %s(%.4d): max %.4d min %.4d avg %.4d usec\n", slot,
                          outtxt,
                          out ? out[slot].triggercount : 0, 
                          out ? CLK_TO_USEC(out[slot].max_consumption) : 0, 
                          out ? CLK_TO_USEC(out[slot].min_consumption) : 0, 
                          out_avg,
                          intxt,
                          in ? in[slot].triggercount : 0, 
                          in ? CLK_TO_USEC(in[slot].max_consumption) : 0, 
                          in ? CLK_TO_USEC(in[slot].min_consumption) : 0, 
                          in_avg
                    ));
                in_avgsum += in_avg;
                out_avgsum += out_avg;
        }
    }
    if(in_avgsum | out_avgsum) {
        STD_PRINTF(("SUM: %s: avg %.4d (%.3d %%) - %s: avg %.4d (%.3d %%) usec\n",
                intxt, in_avgsum, (in_avgsum * 100) / 8000, 
                outtxt, out_avgsum, (out_avgsum * 100) / 8000));
    }
    return in_avgsum + out_avgsum;
} 
#else/*--- #if defined(PCMROUTER_STATISTIC) ---*/
#define pcmroute_statistic_count(a,b)
#endif/*--- #else ---*//*--- #if defined(PCMROUTER_STATISTIC) ---*/
/*--------------------------------------------------------------------------------*\
 * refclock get_cycle-Clock
\*--------------------------------------------------------------------------------*/
void pcmroute_statistic_disp(void) {
#if defined(PCMROUTER_STATISTIC)
    unsigned int sum = 0;
    
    sum += lpcmroute_stat(gPcmroute_Stat.decoder, gPcmroute_Stat.encoder, MAX_LISTENTRIES, "DEC", "ENC");
    sum += lpcmroute_stat(gPcmroute_Stat.ec_tx, gPcmroute_Stat.ec_rx, MAX_LISTENTRIES, "EC_TX", "EC_RX");
    sum += lpcmroute_stat(gPcmroute_Stat.postprocess, NULL, 1, "POSPROCESS", "");
    if(sum) {
        STD_PRINTF(("ALL_SUM: %.4d (%.3d %%) usec\n", sum, (sum * 100) / 8000));
    }
    memset(&gPcmroute_Stat, 0, sizeof(gPcmroute_Stat));
#endif/*--- #if defined(PCMROUTER_STATISTIC) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _smp_conv_matrix {
    unsigned short (*smp_conv)(struct _smp_convparam *param);
};
static __far struct _pcmroute_mgr gPcmroute;
#if defined(PCMROUTE_SUPPORT_16KHZ)
#if !defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _smp_conv_matrix gSmp_conv_matrix[SAMPLE_CONV_DIM][SAMPLE_CONV_DIM] = {
                                          /*--- SLOT_LIN       SLOT_PCM          SLOT_LIN16           SLOT_PCM16 ---*/
    { /*--- SLOT_LIN  ---*/               {(*linear_cpy)},   {(*lin_to_pcm)},   {(*lin_to_lin16)},  {(*lin_to_pcm16)} },
    { /*--- SLOT_PCM  ---*/               {(*pcm_to_lin)},   {(*pcm_cpy)},      {(*pcm_to_lin16)},  {(*pcm_to_pcm16)} },
    { /*--- SLOT_LIN16 ---*/              {(*lin16_to_lin)}, {(*lin16_to_pcm)}, {(*linear_cpy)},    {(*lin_to_pcm)}   }, 
    { /*--- SLOT_PCM16  ---*/             {(*pcm16_to_lin)}, {(*pcm16_to_pcm)}, {(*pcm_to_lin)},    {(*pcm_cpy)}      }
};
#else/*--- #if !defined(PCMROUTE_SUPPORT_G722_64) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _smp_conv_matrix gSmp_conv_matrix[SAMPLE_CONV_DIM][SAMPLE_CONV_DIM] = {
                                            /*--- SLOT_8KS        SLOT_PCM          SLOT_16KS         SLOT_PCM16          SLOT_G722          SLOT_I722 ---*/
    { /*--- SLOT_LIN  ---*/               {(*linear_cpy)},    {(*lin_to_pcm)},   {(*lin_to_lin16)},  {(*lin_to_pcm16)}, {(*lin_to_g722)},   {(*lin_to_i722)}   },
    { /*--- SLOT_PCM  ---*/               {(*pcm_to_lin)},    {(*pcm_cpy)},      {(*pcm_to_lin16)},  {(*pcm_to_pcm16)}, {(*pcm_to_g722)},   {(*pcm_to_i722)}   },
    { /*--- SLOT_LIN16  ---*/             {(*lin16_to_lin)},  {(*lin16_to_pcm)}, {(*linear_cpy)},    {(*lin_to_pcm)},   {(*lin16_to_g722)}, {(*lin16_to_i722)} }, 
    { /*--- SLOT_PCM16  ---*/             {(*pcm16_to_lin)},  {(*pcm16_to_pcm)}, {(*pcm_to_lin)},    {(*pcm_cpy)},      {(*pcm16_to_g722)}, {(*pcm16_to_i722)} },
    { /*--- SLOT_G722 ---*/               {(*g722_to_lin)},   {(*g722_to_pcm)},  {(*g722_to_lin16)}, {(*g722_to_pcm16)},{(*g722_cpy)},      {(*g722_to_i722)}  },
    { /*--- SLOT_I722 ---*/               {(*i722_to_lin)},   {(*i722_to_pcm)},  {(*i722_to_lin16)}, {(*i722_to_pcm16)},{(*i722_to_g722)},  {(*i722_cpy)}      }
};
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _smp_conv_matrix gSmp_conv_matrix[SAMPLE_CONV_DIM][SAMPLE_CONV_DIM] = {
                                    /*--- SLOT_8KS        SLOT_PCM  ---*/    
    {/*--- SLOT_8KS  ---*/                {(*linear_cpy)},   {(*lin_to_pcm)} },
    {/*--- SLOT_PCM  ---*/                {(*pcm_to_lin)},   {(*pcm_cpy)}    }
};
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/

static signed short gSilence_lin[LIN_TRANSFER_SIZE]; 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC unsigned int l_pcmroute_fill(struct _pcmroute_mgr *ppcm, struct _slotlistentry *pslotlist, unsigned char Rx, unsigned char Rx2);
#if defined(PCMROUTE_SUPPORT_CODECS)
STATIC void l_pcmroute_codecset(struct _pcmroute_mgr *ppcm, unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

STATIC void l_pcmroute_resetimeslot_duplex(struct _pcmroute_mgr *ppcm, unsigned char slot);
STATIC void l_pcmroute_filterset(struct _pcmroute_mgr *ppcm, unsigned char slot, unsigned int typ, unsigned int on_param);

/*--------------------------------------------------------------------------------*\
 * Achtung! Diese Funktion muss immer aufgerufen werden, wenn sich etwas an
 * Filterhandlen ändert, / der userfilter sollte nicht aus der Slot-Tabelle ausgetragen werden
\*--------------------------------------------------------------------------------*/
STATIC void l_pcmroute_updatefiltermode(struct _slotentry_priv *pslot) {
    pslot->FilterOn = (pslot->DTMFScan_Handle || pslot->LMR_Handle || pslot->userfilter || pslot->PLC_Handle || pslot->EC_Handle || pslot->CODEC_Handle);
}
/*--------------------------------------------------------------------------------*\
 * RxOff/CodecParamChange kann sich auf Hw auswirken
 * Also auch an Callback 'user_settimeslot' melden ohne aber die Liste zu aendern!
\*--------------------------------------------------------------------------------*/
void l_user_slotparam_signalize(struct _slotconnection_list *pscl, unsigned char slot, struct _slotentry_priv *pslot) {
    struct _slotlistentry *pslotlist;
    struct _slotlistentry *last; 
    DBG_TRC(("%s: %x RxOff %x TxOff %x\n", __func__, slot, pslot->RxOff, pslot->TxOff));
    /*--- Senke sollte vorhanden sein ---*/
    pslotlist = pcmroute_findslot_by_sink(pscl, &last, slot);
    if(pslotlist) {
        /*--- noch melden, das sich Verschaltung geaendert: HwCrossLoop aufheben: rx wird per Router geblockt ---*/
        pcmroute_userset(pscl, slot, pslotlist->SourceIdx[0], pslotlist->SourceIdx[1]);
    }
    /*--- nun noch fuer TxOff: alle Slots raussuchen, die slot als Quelle haben und diese ab/anschalten ---*/
    pslotlist = pscl->Anker;
    while(pslotlist) {
        if(slot == pslotlist->SourceIdx[0]) {
            /*--- noch melden, das sich Verschaltung geaendert: wenn TxOff HwCrossLoop aufheben/ nur noch RxOn ---*/
            pcmroute_userset(pscl, pslotlist->SinkIdx, pslot->TxOff ? pslotlist->SinkIdx : pslotlist->SourceIdx[0], pslotlist->SourceIdx[1]);
        }
        if(slot == pslotlist->SourceIdx[1]) {
            pcmroute_userset(pscl, pslotlist->SinkIdx, pslotlist->SourceIdx[0], pslot->TxOff ? pslotlist->SinkIdx : pslotlist->SourceIdx[1]);
        }
        pslotlist = pslotlist->next;
    }
}
#if defined(PCMROUTE_SUPPORT_CODECS) && defined(PCMROUTE_SUPPORT_G722_64)
/*--------------------------------------------------------------------------------*\
 * immer mit einer Modfikation der Timeslots aufrufen
 * ermoeglicht es, dass G722-Decoder im CapiCodec die Daten transparent liefern kann
\*--------------------------------------------------------------------------------*/
static void l_pcmroute_update_codechandle_for_g722transp(struct _pcmroute_mgr *ppcm, struct _slotconnection_list *pscl) {
    struct _slotentry_priv *pslot;
    unsigned int handle;
    unsigned char slot_idx, sink_idx;

    for(handle = 0; handle < PCMROUTE_SUPPORT_CODECS; handle++) {

        slot_idx = pcmroute_getcodecslot(&ppcm->MemShared.codecinstance[handle]);
        if(slot_idx == PCMROUTE_NO_HANDLE) {
            continue;
        }
        sink_idx = pcmroute_checkduplex_connection(pscl, slot_idx);
        if(sink_idx == PCMROUTE_NO_HANDLE) {
            DBG_ERR(("%s[%x] delete g722-transp #1\n", __func__, slot_idx));
            pcmroute_setcodecslot_g722transp(&ppcm->MemShared.codecinstance[handle], 0);
            continue;
        }
        pslot = pscl->pSlotTab + sink_idx;
        if(pslot->txCodecParam & SLOT_G722_AVAIL) {
            /*--- Die Senke ist G722-faehig - Decoder soll gleich G722 transparent durchreichen ---*/
            DBG_ERR(("%s[%x -> %x] set g722-transp\n", __func__, slot_idx, sink_idx));
            pcmroute_setcodecslot_g722transp(&ppcm->MemShared.codecinstance[handle], 1);
        } else {
            DBG_ERR(("%s[%x -> %x] delete g722-transp #2\n", __func__, slot_idx, sink_idx));
            pcmroute_setcodecslot_g722transp(&ppcm->MemShared.codecinstance[handle], 0);
        }
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
/*--------------------------------------------------------------------------------*\
 * immer mit einer Modfikation der Timeslots aufrufen
\*--------------------------------------------------------------------------------*/
static void l_pcmroute_update_dectfilter(struct _slotconnection_list *pscl) {
    unsigned int slot_idx, handle;

    /*--- erstmal schauen ob ueberhaupt noch verschaltet: ---*/
    for(handle = 1; handle < PCMROUTE_SUPPORT_DECTFILTER + 1; handle++) {
        struct _slotlistentry *pslotlist = pscl->Anker;
        unsigned int delete = 1;
        slot_idx = pcmroute_getdectfilterslot(handle);

        if(slot_idx == PCMROUTE_NO_HANDLE) {
            continue;
        }
        while(pslotlist) {
            unsigned int i;

            for(i = 0; i < 2; i++) {
                if(slot_idx == pslotlist->SourceIdx[i]) {
                    delete = 0;
                    break;
                }
                if(pcmroute_ismultisrcslot(pscl, slot_idx)) {
                    if(slot_idx == pslotlist->SaveSourceIdx[i]) {
                        delete = 0;
                        break;
                    }
                }
            }
            pslotlist     = pslotlist->next;
        }
        if(delete) {
            struct _slotentry_priv *pslot = pscl->pSlotTab + slot_idx;
            pcmroute_dectfilterfree(handle);
            /*--- STD_PRINTF(("kill Handle for slot %x ->%x\n", slot_idx, pslot->DECTFilter_Handle)); ---*/
            pslot->DECTFilter_Handle = 0;
            l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag setzen ---*/
        }
    }
    /*--- So und nun noch neu allocen wenn noetig ---*/
    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        struct _slotentry_priv *pslot = pscl->pSlotTab + slot_idx;
        if(pslot->rxCodecParam & SLOT_DECTFILTER_AVAIL) {
            unsigned int bit = pcmroute_is_slot_activ(pscl, slot_idx, 0); 
            if((bit & 0x2) || (bit & 0x4)) {
                if((pslot->rxCodecParam & SLOT_QUANT) && ((pslot->rxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN)) {
                    /*--- im ISDN-TE-Fall nur fuer I722 den Filter einsetzen ---*/
                    /*--- STD_PRINTF(("no DECT-Filter for TE because LIN Param %x slot %x\n", pslot->rxCodecParam, slot_idx)); ---*/
                    if(pslot->DECTFilter_Handle) {
                        pcmroute_dectfilterfree(pslot->DECTFilter_Handle);
                        /*--- STD_PRINTF(("kill#2 Handle for slot %x ->%x\n", slot_idx, pslot->DECTFilter_Handle)); ---*/
                        pslot->DECTFilter_Handle = 0;
                        l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag setzen ---*/
                    }
                } else {
                    pslot->DECTFilter_Handle = pcmroute_dectfilteralloc(slot_idx);
                    l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag setzen ---*/
                    /*--- STD_PRINTF(("(re-)new Param %x Handle for slot %x ->%x\n", pslot->rxCodecParam, slot_idx, pslot->DECTFilter_Handle)); ---*/
                }
            }
        }
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
/*--------------------------------------------------------------------------------*\
 * wird benoetigt um festzustellen, ob DECT-SlotTransp sich mit Telefonie beiszt
\*--------------------------------------------------------------------------------*/
void l_pcmroute_fpga_hwmask(struct _pcmroute_mgr *ppcm, struct _slotconnection_list *pscl) {
    unsigned long fpga_hwmask = 0;
    struct _slotentry_priv *pslot;
    struct _slotlistentry *pslotlist  = pscl->Anker;

    while(pslotlist) {
        pslot = pscl->pSlotTab + pslotlist->SinkIdx;
        if(pslot->rxCodecParam & SLOT_FPGA) {
            /*--- Definition: RefChan fuer FPGA-Channel == logic_chan vom ul ---*/
            fpga_hwmask |= 1 << pslot->RefChan;
        }
        pslotlist = pslotlist->next;
    }
    ppcm->fpga_hwmask = fpga_hwmask;
}
/*--------------------------------------------------------------------------------*\
 * retval: 1   bearbeiteter Eintrag
 * retvav: < 0 Queue gestoppt (nicht austragen!)
 * Das Queue stoppen passiert nur falls mitten in DTMF-GEN-Phase ein neuer DTMF versendet 
 * werden soll
 * Gilt aber dann natuerlich global, d.h. Kommandos fuer andere Slots werden ebenfalls
 * geblockt (evtl. noch nicht bedachte Nebenlaeufigkeiten!)
\*--------------------------------------------------------------------------------*/
STATIC inline signed short l_pcmrouteexecqueueentry(struct _pcmroute_mgr *ppcm, struct _slotqueue_contents_to_router *contents){
    struct _slotconnection_list *pscl = &ppcm->MemShared.SlotConnectionList;
    struct _slotentry_priv *pslot;
    unsigned char slot;

    slot = contents->slot;
    if((slot >= pscl->SlotTabEntries)) {
        DBG_ERR(("%s: %s slot to great %x\n", __func__, name_queueexectype(contents->typ), slot));
        return 0;
    }
    pslot = pscl->pSlotTab + slot;
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
    if(pslot->dtmfgen.ToneIdx) {
        DBG_WARN(("%s: while dtmf: slot=%x %s\n", __func__, slot, name_queueexectype(contents->typ)));
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
    switch(contents->typ) {
        case set_timeslot:  
            DBG_CMD_TIMESLOT(("%s: set_timeslot: %x %x %x\n", __func__, slot,
                                                   contents->typstruct.timeslot.SourceIdx[0],
                                                   contents->typstruct.timeslot.SourceIdx[1]));
            pcmroute_settimeslot(pscl, slot, 
                                 contents->typstruct.timeslot.SourceIdx[0], 
                                 contents->typstruct.timeslot.SourceIdx[1]);

#if defined(PCMROUTE_SUPPORT_PLC)
            /*--- immer CED-Detect wieder zuruecknehmen (wichtig falls EC vom DSP genutzt) ---*/
            if (pslot->CEDDetect != 0) {
                pslot->CEDDetect = 0; 
                memset(&pslot->CED_Handle, 0, sizeof(pslot->CED_Handle));
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
        case refresh_timeslot:
            l_user_slotparam_signalize(pscl, slot, pslot);
            break;
        case set_rxtimeslot:
            DBG_CMD_TIMESLOT(("%s: set_rxtimeslot: %x %x\n", __func__, slot, contents->typstruct.MiscParam));
            pcmroute_setrxtimeslot(pscl, slot, contents->typstruct.MiscParam);
            break;
        case set_slotparam_feat: {
            int changed = 0;
            uint32 codec_rxparam = contents->typstruct.slotparam.rxCodecParam & contents->typstruct.slotparam.rxtxCodecParamMask;
            uint32 codec_txparam = contents->typstruct.slotparam.txCodecParam & contents->typstruct.slotparam.rxtxCodecParamMask;
            if((pslot->rxCodecParam & contents->typstruct.slotparam.rxtxCodecParamMask) != codec_rxparam){
                pslot->rxCodecParam &= ~contents->typstruct.slotparam.rxtxCodecParamMask;
                pslot->rxCodecParam |= codec_rxparam;
                changed++;
            }
            if((pslot->txCodecParam & contents->typstruct.slotparam.rxtxCodecParamMask) != codec_txparam){
                changed++;
                pslot->txCodecParam &= ~contents->typstruct.slotparam.rxtxCodecParamMask;
                pslot->txCodecParam |= codec_txparam; 
            }
            DBG_CMD(("%s: set_slotparam_feat: slot: %x rx: %x -> %x tx %x -> %x mask %x\n", __func__, slot,
                                                         contents->typstruct.slotparam.rxCodecParam, 
                                                         pslot->rxCodecParam, 
                                                         contents->typstruct.slotparam.txCodecParam,
                                                         pslot->txCodecParam, 
                                                         contents->typstruct.slotparam.rxtxCodecParamMask
                                                         ));
            if(changed && (contents->typstruct.slotparam.context == 0)) {
                /*--- dieser Befehl wurde nicht vom PCMRoute()-Kontext ausgefuehrt: signalisiere Change an user_settimeslot() ---*/
               DBG_TRC(("%s: slot: %x signalize change FeatParam\n", __func__, slot));
               l_user_slotparam_signalize(pscl, slot, pslot);
            }
            break;
        }
        case set_slotparam: {
            unsigned int param_change = 0;
            uint32 codec_param = contents->typstruct.slotparam.rxCodecParam; 
            DBG_CMD(("%s: set_slotparam: slot: %x rx: %x tx %x\n", __func__, slot,
                                                         contents->typstruct.slotparam.rxCodecParam, 
                                                         contents->typstruct.slotparam.txCodecParam));
#if defined(PCMROUTE_SUPPORT_G722_64)
            if(((codec_param & SLOT_PARAM_CODEC_MASK) == SLOT_G722) ||
               ((codec_param & SLOT_PARAM_CODEC_MASK) == SLOT_I722) ){
                /*--- auch fuer Decoder smp_srcparam.inst_g722-Handle abfragen und verwenden (Handle im Gegensatz zu smp_sinkparam.inst_g722 immer konstant) ---*/
                if(pslot->smp_srcparam.inst_g722 == NULL) {
                   DBG_ERR(("%s: slot: %x can't set slotparam (rx) -> G722\n", __func__, slot));
                   break;
                }
                g722_decoderinit(pslot->smp_srcparam.inst_g722);
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
            if(pslot->rxCodecParam & SLOT_MULTISRC) {
               DBG_ERR(("%s: slot: %x can't set slotparam (rx) -> SLOT_MULTISRC\n", __func__, slot));
            } else if((pslot->rxCodecParam & SLOT_PARAM_CODEC_MASK) != codec_param){
                param_change = 1;
                pslot->rxCodecParam &= ~SLOT_PARAM_CODEC_MASK;
                pslot->rxCodecParam |= codec_param; 
            }
            codec_param = contents->typstruct.slotparam.txCodecParam & SLOT_PARAM_CODEC_MASK;
#if defined(PCMROUTE_SUPPORT_G722_64)
            if(((codec_param & SLOT_PARAM_CODEC_MASK) == SLOT_G722) ||
               ((codec_param & SLOT_PARAM_CODEC_MASK) == SLOT_I722) ){
                if(pslot->smp_srcparam.inst_g722 == NULL) {
                   DBG_ERR(("%s: slot: %x can't set slotparam (tx) -> G722\n", __func__, slot));
                   break;
                }
                g722_encoderinit(pslot->smp_srcparam.inst_g722);
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
            if(pslot->txCodecParam & SLOT_MULTISRC) {
               DBG_ERR(("%s: slot: %x can't set slotparam (tx) -> SLOT_MULTISRC\n", __func__, slot));
            } else if((pslot->txCodecParam & SLOT_PARAM_CODEC_MASK) != codec_param){
                param_change = 1;
                pslot->txCodecParam &= ~SLOT_PARAM_CODEC_MASK;
                pslot->txCodecParam |= codec_param; 
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
                if(pslot->inst_eq) {
                    /*--- schaue ob durch evtl. Wideband-Aenderung Equalizereinstellungen geandert werden muessen notwendig ---*/
                    unsigned char wb;
                    pcmroute_getlenbycodecparam(pslot->txCodecParam, NULL, &wb);
                    equalize_change_wb(pslot->inst_eq, wb);
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
            }
            if(param_change && (contents->typstruct.slotparam.context == 0)) {
                /*--- dieser Befehl wurde nicht von PCMRoute()-Context ausgefuehrt: signalisiere Change an user_settimeslot() ---*/
               DBG_TRC(("%s: slot: %x signalize change CodecParam\n", __func__, slot));
               l_user_slotparam_signalize(pscl, slot, pslot);
            }
            break;
        }
        case set_userparam:
            if(pslot->user_slotparam) {
                pslot->user_slotparam(slot, pslot->RefChan, contents->typstruct.userparam.UserData);
            } else {
                DBG_ERR(("%s: slot: %x can't set userparam\n", __func__, slot));
            }
            break;
        case set_txrxonoff:
            DBG_CMD(("%s: set_txrxonoff: %x RxOff %d TxOff %d RxTxOff %x\n", __func__, slot, pslot->RxOff, pslot->TxOff, contents->typstruct.MiscParam));
            if(contents->typstruct.MiscParam & 0x80) {
                if(pslot->TxOff != (contents->typstruct.MiscParam & 0x1)) {
                    pslot->TxOff = contents->typstruct.MiscParam & 0x1; 
                    l_user_slotparam_signalize(pscl, slot, pslot);
                }
            } else {
                if(pslot->RxOff != (contents->typstruct.MiscParam & 0x1)) {
                    pslot->RxOff = contents->typstruct.MiscParam & 0x1;
                    l_user_slotparam_signalize(pscl, slot, pslot);
                }
            }
            break;
        case reset_multislot:
            DBG_CMD_TIMESLOT(("%s: reset_multislot: slot %x\n", __func__, slot));
            pcmroute_resetmultislot(pscl, slot);
            break;
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
        case set_dtmftone:
            if(pslot->dtmfgen.ToneIdx) {
                if(pcmroute_findslot_by_sink(pscl, NULL, slot)) {
                    /*--- nur wenn Senke vorhanden! Sonst kann es hier Dauerblockade geben !! ---*/
                    DBG_CMD_DTMFGEN(("%s: set_dtmftone(%x): slot %x tone_idx=%x stopp queue\n", __func__, contents->typstruct.dtmftone.toneidx, slot, pslot->dtmfgen.ToneIdx));
                    return -1;
                } else {
                    DBG_CMD_DTMFGEN(("%s: set_dtmftone(toneidx %x): slot %x is no sink -> ignore actual (toneidx %x)\n", __func__, contents->typstruct.dtmftone.toneidx, slot, pslot->dtmfgen.ToneIdx));
                }
            }
            pslot->dtmfgen.SampleIdx  = 0;
            pslot->dtmfgen.ToneIdx      = contents->typstruct.dtmftone.toneidx;
            pslot->dtmfgen.gain         = contents->typstruct.dtmftone.gain & 0x7F;
            pslot->dtmfgen.ignore_rxoff = contents->typstruct.dtmftone.gain >> 7;
            DBG_CMD_DTMFGEN(("%s: set_dtmftone: slot %x tone_idx=%x\n", __func__, slot, pslot->dtmfgen.ToneIdx));
            l_user_slotparam_signalize(pscl, slot, pslot); /*--- HwCross aufloesen/setzen ---*/
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
        case set_codec:
            DBG_CMD(("%s: set_codec: slot %x id=%x\n", slot, contents->typstruct.codecparam.codec_id));
            l_pcmroute_codecset(ppcm, slot, contents->typstruct.codecparam.codec_id, &contents->typstruct.codecparam.param);
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
        case reset_timeslot_duplex:
            DBG_CMD_TIMESLOT(("%s: reset_timeslot_duplex: slot %x\n", __func__, slot));
            pcmroute_resetimeslot_duplex(pscl, slot);
            break;
        case restore_timeslot_duplex:
            DBG_CMD_TIMESLOT(("%s: restore_timeslot_duplex: slot %x\n", __func__, slot));
            pcmroute_restoretimeslot_duplex(pscl, slot);
            break;
        case set_lmr:
        case set_ec:
        case set_dtmfscan:
        case set_plc:
            DBG_CMD(("%s: %s: slot %x param=%x\n",__func__, name_queueexectype(contents->typ), slot, contents->typstruct.MiscParam));
            l_pcmroute_filterset(ppcm, slot, contents->typ, contents->typstruct.MiscParam);
            break;
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
        case set_eq:{    
            unsigned char wb;
            pcmroute_getlenbycodecparam(pslot->txCodecParam, NULL, &wb);
            if(pslot->inst_eq) {
                equalize_freeinst(pslot->inst_eq);
            }
            pslot->inst_eq = equalize_init(contents->typstruct.eq.lowfreq, contents->typstruct.eq.highfreq, wb);
            if(pslot->inst_eq) {
                equalize_setgain(pslot->inst_eq, contents->typstruct.eq.lowgain, contents->typstruct.eq.midgain, contents->typstruct.eq.highgain);
                l_user_slotparam_signalize(pscl, slot, pslot);
            }
            break;
        }
        case unset_eq:
            if(pslot->inst_eq) {
                equalize_freeinst(pslot->inst_eq);
                pslot->inst_eq = NULL;
                l_user_slotparam_signalize(pscl, slot, pslot);
            }
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
        default:
            assert(0);
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetDebug(unsigned int debug) {
    struct _pcmroute_mgr *ppcm = &gPcmroute;
    if(debug == 0x2) {
        ppcm->debug |= 0x2; /*--- nur Trigger setzen ---*/
    } else {
        ppcm->debug = debug;
    }
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_SetDebug);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
 * Aktualisiert SlotTab-Tabelle am Ende vom PCMRoute()
 * Bedient sich dabei aus den Werten aus der Queue
 * Führt hier also die Fkt. 
\*--------------------------------------------------------------------------------*/
STATIC void l_pcmroutereadqueue(struct _pcmroute_mgr *ppcm){
    struct _slotqueue_to_router *pSlotQueue;
    unsigned short read_idx;
    unsigned short changed = 0;
    signed short ret;
    struct _slotqueue_contents_to_router contents;

    pSlotQueue = &ppcm->MemShared.SlotQueueToRouter;
    read_idx = pSlotQueue->read_idx;
    while(read_idx != pSlotQueue->write_idx){
        memcpy(&contents, &pSlotQueue->queue[read_idx], sizeof(contents));
        ret = l_pcmrouteexecqueueentry(ppcm, &contents);
        if(ret > 0) {
            changed++;
        } else if(ret < 0) {
            /*---  Queueeintrag nicht bearbeitet! ---*/
            break;
        } 
        read_idx = pcmroute_inc_idx(read_idx, MAX_SLOTQUEUEENTRIES);
        pSlotQueue->read_idx = read_idx;
        if(changed > MAX_SLOTQUEUEENTRIES) {
            DBG_ERR(("%s: too much loops in l_pcmroutereadqueue - stop now !!\n", __func__));
            break;
        }
    }
    if(changed) {
        struct _slotconnection_list *pscl = &ppcm->MemShared.SlotConnectionList;
#if defined(PCMROUTE_SUPPORT_CODECS) && defined(PCMROUTE_SUPPORT_G722_64)
        l_pcmroute_update_codechandle_for_g722transp(ppcm, pscl);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) && defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
        l_pcmroute_update_dectfilter(pscl);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
        l_pcmroute_fpga_hwmask(ppcm, pscl);
    }
#if defined(__KERNEL__)
    if((ppcm->debug & 0x1) && (changed || (ppcm->debug & 0x2))) {
        STD_PRINTF(("\n"));
        PCMRoute_ListRouting();
        ppcm->debug &= ~0x2; /*--- trigger ruecksetzen ---*/
    }
#endif/*--- #if defined(__KERNEL__) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long PCMRoute_GetFPGAHwMask(void) {
    struct _pcmroute_mgr *ppcm = &gPcmroute;
    return ppcm->fpga_hwmask;
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute_GetFPGAHwMask);
#endif/*--- #if defined(PCM_LINK) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC inline void l_pcmroute_fillsmpconv(struct _smp_convparam *smp_param, enum _slotparameter srcCodecParam, unsigned char *src, unsigned char *dst, unsigned use_saved, void *eqhandle) {
    if(src == NULL) {
        assert(src);
        src = (unsigned char *)gSilence_lin;
    }
    /*--- assert(dst); ---*/
    smp_param->dst = dst;
    smp_param->src = src;
    smp_param->len = pcmroute_getlenbycodecparam(srcCodecParam, NULL, NULL);
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    smp_param->inst_eq = eqhandle;
#else 
    eqhandle = eqhandle;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
    /*--- DBG_TRC(("%s [%s]: dest:%p src:%p(%d) use_saved:%d(%d) g722: %p\n", __func__, name_slot_codecparam(srcCodecParam), dst, src, smp_param->len, use_saved, smp_param->use_saved, smp_param->inst_g722)); ---*/
    /*--- DBG_TRC(("%s: %p %p %p\n", __func__,  smp_param->inst_g722, smp_param->inst_dectfilter, eqhandle)); ---*/
    if(use_saved) {
        /*--- nur fuer Quelle notwendig! ---*/
        smp_param->use_saved |=  USE_SAVED_FLAG;
    }
}
/*--------------------------------------------------------------------------------*\
 * Status des letzten Aufrufs in save
\*--------------------------------------------------------------------------------*/
STATIC inline void l_pcmroute_initsmpconv(struct _smp_convparam *smp_param) {

    if((smp_param->use_saved & USE_SAVED_MASK) != 0) {
        memcpy(&smp_param->saved, &smp_param->filter, sizeof(struct _smp_downupsample));
        smp_param->use_saved = 0;
    }
    /*--- DBG_ERR(("%s: %p %p\n", __func__, smp_param->inst_g722, smp_param->inst_dectfilter)); ---*/
}
#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
 * Codec adden im PCM-Router-Kontext
 * ret= 0: konnte aktiviert werden
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
STATIC void l_pcmroute_codecset(struct _pcmroute_mgr *ppcm, unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param){
    struct _slotentry_priv *pslot;

    pslot = ppcm->MemShared.SlotConnectionList.pSlotTab + slot;
    if(codec_id == capicodec_signalize_off) {
        if(pslot->CODEC_Handle) {
            pcmroute_codecsignalize(&ppcm->MemShared.codecinstance[pslot->CODEC_Handle - 1], 1);
        }
        return;
    }
    if(codec_id != capicodec_off) {
        pslot->CODEC_Handle = pcmroute_codecalloc(&ppcm->MemShared.capicodec_ctrlstructtab[0], &ppcm->MemShared.codecinstance[0], slot, codec_id, param);
        l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag setzen ---*/
        if(pslot->CODEC_Handle == 0) {
            DBG_ERR(("%s: can't alloc slot %x\n", __func__, slot));
            return;
        }
        return;
    }
    assert(pslot->CODEC_Handle <= PCMROUTE_SUPPORT_CODECS);
    if(pslot->CODEC_Handle) {
        pcmroute_codecfree(&ppcm->MemShared.codecinstance[pslot->CODEC_Handle - 1]);
        pslot->CODEC_Handle = 0;
        l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag setzen ---*/
    }
    return;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
/*--------------------------------------------------------------------------------*\
 * EC oder PLC
 * ret= 0: konnte aktiviert werden
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
STATIC void l_pcmroute_filterset(struct _pcmroute_mgr *ppcm, unsigned char slot, unsigned int typ, unsigned int on_param){
    struct _slotconnection_list *pscl = &ppcm->MemShared.SlotConnectionList;
    struct _slotentry_priv *pslot;

    pslot = pscl->pSlotTab + slot;
    if(on_param) {
        switch(typ) {
#if defined(PCMROUTE_SUPPORT_PLC)
            case set_plc:
                if(on_param == 1) {
                    if (pslot->CEDDetect != 0) {
                        pslot->CEDDetect  = 0;
                        memset(&pslot->CED_Handle, 0, sizeof(pslot->CED_Handle));
                    }
                } else {
                    pslot->CEDDetect  = 1;
                }
                pslot->PLC_Handle = pcmroute_plcalloc(ppcm->MemShared.plcinstance, slot);
#if !defined(NDEBUG)
                if(pslot->PLC_Handle == 0) DBG_ERR(("%s: can't alloc PLC slot %x\n", __func__, slot));
#endif/*--- #if !defined(NDEBUG) ---*/
                break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
            case set_ec:
                if (pslot->CEDDetect != 0) {
                    pslot->CEDDetect  = 0;
                    memset(&pslot->CED_Handle, 0, sizeof(pslot->CED_Handle));
                }
                pslot->EC_Handle = pcmroute_ecalloc(ppcm->MemShared.ecinstance, slot, pslot->rxCodecParam, on_param > 1 ? 1 : 0);
#if !defined(NDEBUG)
                if(pslot->EC_Handle == 0) DBG_ERR(("%s: can't alloc EC slot %x\n", __func__, slot));
#endif/*--- #if !defined(NDEBUG) ---*/
                break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
            case set_dtmfscan:
                if(on_param & 0x2) {
                    assert(pslot->DTMFScan_Handle == 0); /*--- schliessen sich gegenseitig aus!  ---*/
                    pslot->DTMFSinkScan_Handle = pcmroute_dtmfscanalloc(ppcm->MemShared.dtmfscaninstance, slot, on_param & 0x4 ? 1 : 0);
                    if(pslot->DTMFSinkScan_Handle == 0) {DBG_ERR(("%s: can't alloc DTMFSinkScan slot %x\n", __func__,  slot)); }
                } else {
                    assert(pslot->DTMFSinkScan_Handle == 0); /*--- schliessen sich gegenseitig aus!  ---*/
                    pslot->DTMFScan_Handle = pcmroute_dtmfscanalloc(ppcm->MemShared.dtmfscaninstance, slot, on_param & 0x4 ? 1 : 0);
                    if(pslot->DTMFScan_Handle == 0) {DBG_ERR(("%s: can't alloc DTMFScan slot %x\n", __func__, slot)); }
                }
                break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
            case set_lmr:
                if(on_param == 2) {
                    if(pslot->LMR_Handle) {
                        pcmroute_lmrreset(&ppcm->MemShared.lmrinstance[pslot->LMR_Handle - 1]);
                    }
                    break;
                } else if(on_param == 1) {
                    pslot->LMR_Handle = pcmroute_lmralloc(ppcm->MemShared.lmrinstance, slot);
#if !defined(NDEBUG)
                    if(pslot->LMR_Handle == 0) DBG_ERR(("%s: can't alloc LMR slot %x\n", __func__, slot));
#endif/*--- #if !defined(NDEBUG) ---*/
                } else {
                    /*--- das level ist um 8 bit geshiftet ---*/
                    if(pslot->LMR_Handle) pcmroute_lmrsetgetlevel(&ppcm->MemShared.lmrinstance[pslot->LMR_Handle -1], on_param >> 8);
                }
                break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
        }
        l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag aendern ! ---*/
        return;
    }
    switch(typ) {
#if defined(PCMROUTE_SUPPORT_PLC)
        case set_plc:
            if(pslot->PLC_Handle) {
                pcmroute_plcfree(&ppcm->MemShared.plcinstance[pslot->PLC_Handle - 1]);
                pslot->PLC_Handle = 0;
            }
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
        case set_ec:
            if(pslot->EC_Handle) {
                pcmroute_ecfree(&ppcm->MemShared.ecinstance[pslot->EC_Handle - 1]);
                pslot->EC_Handle= 0;
            }
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
        case set_dtmfscan:
            if(pslot->DTMFScan_Handle) {
                pcmroute_dtmfscanfree(&ppcm->MemShared.dtmfscaninstance[pslot->DTMFScan_Handle - 1]);
                pslot->DTMFScan_Handle = 0;
            } else if(pslot->DTMFSinkScan_Handle) {
                pcmroute_dtmfscanfree(&ppcm->MemShared.dtmfscaninstance[pslot->DTMFSinkScan_Handle- 1]);
                pslot->DTMFSinkScan_Handle = 0;
            }
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
        case set_lmr:
            if(pslot->LMR_Handle) {
                pcmroute_lmrfree(&ppcm->MemShared.lmrinstance[pslot->LMR_Handle - 1]);
                pslot->LMR_Handle = 0;
            }
            break;
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
    }
    l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag aendern ! ---*/
    return;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_memshared *pcmroute_getsharedmem(void){
    struct _pcmroute_mgr *ppcm = &gPcmroute;
    return &ppcm->MemShared;
}
/*--------------------------------------------------------------------------------*\
 * MemShared SlotTab (re-)initialisieren
\*--------------------------------------------------------------------------------*/
STATIC void l_pcmroute_setslottab_routerinit(struct _slotconnection_list *pscl) {
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    unsigned int  refchan = (unsigned int)-1;
    unsigned char df_slot = PCMROUTE_NO_HANDLE;
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    unsigned char slot_idx;
    assert(pscl->SlotTabEntries < MAX_SLOTQUEUEENTRIES);
    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        struct _slotentry_priv *pslot    = pscl->pSlotTab + slot_idx;
        pslot->CEDDetect  = 0;
        memset(&pslot->CED_Handle, 0, sizeof(pslot->CED_Handle));
#if defined(PCMROUTE_SUPPORT_G722_64)
        if(((pslot->rxCodecParam & SLOT_G722_AVAIL) == SLOT_G722_AVAIL)) {
            assert((pslot->txCodecParam & SLOT_G722_AVAIL) == SLOT_G722_AVAIL);
            pslot->smp_sinkparam.inst_g722 = pslot->smp_srcparam.inst_g722 = g722_newinst();
            assert(pslot->smp_sinkparam.inst_g722 != NULL);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
        if(((pslot->rxCodecParam & SLOT_DECTFILTER_AVAIL) == SLOT_DECTFILTER_AVAIL)) {
            if(pslot->RefChan < refchan) {
                refchan = pslot->RefChan;
                df_slot = slot_idx;
            }
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
#if !defined(PCMLINK_NO_VOICE_DSP)
        /*--- todo dsp-eigene funktionen , alloc dafuer ---*/
        if(pslot->rxfree_slotdata)   pslot->rxfree_slotdata  = (pslot->rxCodecParam & SLOT_FPGA) ?     pcmroute_rxfree_fpga      :
                                                               (pslot->rxCodecParam & SLOT_MULTISRC) ? pcmroute_rxfree_multislot : pcmroute_rxfree_blk;
        if(pslot->rxget_slotdata)    pslot->rxget_slotdata   = (pslot->rxCodecParam & SLOT_FPGA) ?     pcmroute_rxget_fpga       : 
                                                               (pslot->rxCodecParam & SLOT_MULTISRC) ? pcmroute_rxget_multislot  : pcmroute_rxget_blk;
        if(pslot->txalloc_slotdata)  pslot->txalloc_slotdata = (pslot->rxCodecParam & SLOT_FPGA) ?     pcmroute_txalloc_fpga     : pcmroute_txalloc_blk;
        if(pslot->txput_slotdata)    pslot->txput_slotdata   = (pslot->rxCodecParam & SLOT_FPGA) ?     pcmroute_txput_fpga       : pcmroute_txput_blk;
        if(pslot->userfilter)        pslot->userfilter       = pcmroute_userfilter;
        if(pslot->rxCodecParam & SLOT_FPGA) {
            pslot->RefChan = FPGA_MapRefChan2FPGAChan(pslot->RefChan);    /*--- logic-Chan in FPGA-Chan ---*/
        }
        /*--- if(pslot->user_slotparam)    pslot->user_slotparam   = pcmrouter_userslotparam; ---*/
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
        l_pcmroute_updatefiltermode(pslot); /*--- Filtersummenflag updaten (userfilter) ! ---*/
    }
    memset(&gSilence_lin, 0xFF, sizeof(gSilence_lin));
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    pcmroute_dectfilterinit(df_slot);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
}
/*--------------------------------------------------------------------------------*\
 * Hauptroutine fuer Handling des PCM-Routers
\*--------------------------------------------------------------------------------*/
void PCMRoute(void){
    struct _pcmroute_mgr *ppcm = &gPcmroute;
    struct _slotconnection_list *pscl = &ppcm->MemShared.SlotConnectionList;
    struct _slotlistentry *pslotlist  = pscl->Anker;
    struct _slotentry_priv *pslot, *pslot_sink;
    unsigned char slot_idx, rx_idx, sink_idx;
    uint32 RefChan;
    unsigned short rxlen, txlen;
    unsigned char *rxbuf, *txbuf, SourceIdx[2];
    unsigned short (*smp_conv)(struct _smp_convparam *param);
    enum _slotparameter RxCodecParam, TxCodecParam;

    if(pscl->SlotTabEntries & PCMROUTER_INITPART_SLOTLIST){
        pscl->SlotTabEntries  &= ~PCMROUTER_INITPART_SLOTLIST;
        l_pcmroute_setslottab_routerinit(pscl);
    }
    ppcm->MemShared.context = 1; 
    /*--- erst mal die Rx-Filter durchlaufen: dies muss unbedingt erfolgen, da nicht alle Quellen verschaltet sind (nur horchen) ---*/
    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        pslot = pscl->pSlotTab + slot_idx;
        RxCodecParam = pslot->rxCodecParam; /*--- kann durch Filter manipuliert werden! ---*/
        /*--- die Quelle kann mehrfach downgesampelt werden: filter_state/last_sample hier merken (wenn zuletzt geaendert) ---*/
        l_pcmroute_initsmpconv(&pslot->smp_srcparam);

        if(RxCodecParam & SLOT_MULTISRC) {
            /*--- keine Filter fuer Multi-Slot-Quellen ---*/
            continue;
        }
        if((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP){
            /*--- keine Filter fuer TRANSP-Quellen ---*/
            continue;
#if defined(PCMROUTE_SUPPORT_G722_64)
        } else if(((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_G722) ||
                  ((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_I722)){
            /*--- keine Filter fuer G722-Quellen ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
             if(pcmroute_dectfilteractive(pslot->DECTFilter_Handle) == 0) 
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                continue;
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
        }
        if(pslot->rxget_slotdata == NULL) {
            /*--- keine Quelle bzw. soll momentan nicht hoeren ---*/
            continue;
        }
        if((pslot->FilterOn == 0)
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
            && (pcmroute_dectfilteractive(pslot->DECTFilter_Handle) == 0)
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
                                  ){
            /*--- kein Filter aktiv ---*/
            continue;
        }
        if(0) {
#if defined(PCMROUTE_SUPPORT_CODECS)
        } else if(pslot->CODEC_Handle && pcmroute_codecfilter_datastopped(&ppcm->MemShared.codecinstance[pslot->CODEC_Handle-1])) {
            rxlen = 0, rxbuf = NULL;
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
        } else {
            rxlen = pslot->rxget_slotdata(slot_idx, pslot->RefChan, &rxbuf);
            ppcm->rxtmp[slot_idx].rxfree_slotdata = pslot->rxfree_slotdata;
            ppcm->rxtmp[slot_idx].RefChan         = pslot->RefChan;
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
             if(pcmroute_dectfilteractive(pslot->DECTFilter_Handle)) {
                 /*--- Achtung! Momentan darf der DECT-Filter nur fuer G722 -> LIN16 und LIN -> LIN verwendet werden! ---*/
                 unsigned int CodecParam    = RxCodecParam & SLOT_PARAM_CODEC_MASK;
                 unsigned int NewCodecParam;
                 unsigned char b16khz;
                 assert(rxlen);
                 /*--- G722, LIN, I722 ---*/
                 assert((CodecParam == SLOT_G722) || (CodecParam == SLOT_I722) || (CodecParam == SLOT_LIN));
                 pcmroute_getlenbycodecparam(CodecParam, NULL, &b16khz);
                 NewCodecParam =  b16khz ? SLOT_LIN16 : SLOT_LIN;
                 pslot->smp_srcparam.inst_dectfilter = pcmroute_dectfilterinstance(pslot->DECTFilter_Handle);
                 /*--- in dem DECT-Filterfall holen wir uns den Zielbuffer danach ---*/
                 l_pcmroute_fillsmpconv(&pslot->smp_srcparam, RxCodecParam, rxbuf, NULL, 0, NULL); 
                 smp_conv = gSmp_conv_matrix[CodecParam][NewCodecParam].smp_conv;
                 /*--- Konvertiere mit DECT-Filter anschliessend liegt der Buffer als LIN oder LIN16 vor ---*/
                 rxlen        = smp_conv(&pslot->smp_srcparam);
                 rxbuf        = (unsigned char *)dectfilter_getbuffer(pslot->smp_srcparam.inst_dectfilter);
                 assert(rxbuf);
                 assert(rxlen);
                 RxCodecParam = NewCodecParam;
                 pslot->smp_srcparam.inst_dectfilter = NULL;
             }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
            if(((pslot->TxOff == 0) || (pslot->RxOff == 0)) && /* nur wenn RxOff und TXOff dann auch keinen Tuutfilter/LMR (z.B. POTS-Waehlen, Echo der DTMF's) */
                (rxlen)) {
                /*--- diverse Scanner ---*/
#if defined(PCMROUTE_SUPPORT_LMR)
                if(pslot->LMR_Handle) {
                    /*--- Level-Detector-Scanner aufrufen ---*/
                    pcmroute_lmr(&ppcm->MemShared.lmrinstance[pslot->LMR_Handle-1], RxCodecParam, rxbuf, rxlen);
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
                if(pslot->userfilter) {
                    /*--- userdefined slot: i.e. Linie fuer Inband-Signalisierungs-Erkennung von POTS gedacht ---*/
                    pslot->userfilter(slot_idx, pslot->RefChan, RxCodecParam, rxbuf, rxlen);
                }
            } else {
                rxlen = 0, rxbuf = NULL;
            }
        }
#if defined(PCMROUTE_SUPPORT_CODECS)
        if(pslot->CODEC_Handle) {
            unsigned char *param = NULL;
            uint32 ret;
            /*--- if(rxlen)DBG_ERR(("<[pcmroute][%d]idx=%x RxCodecParam=%x rxlen=%d>\n", pslot->CODEC_Handle, slot_idx, RxCodecParam, rxlen)); ---*/
            pcmroute_statistic_count(stat_enter, slot_idx);
            ret = pcmroute_codecdecodefromsrc(&ppcm->MemShared.codecinstance[pslot->CODEC_Handle-1], &RxCodecParam, &rxbuf, &rxlen, &param);
            pcmroute_statistic_count(stat_decoder_leave, slot_idx);
            if(ret) {
                /*--- Abbauwunsch mitteilen ---*/
                /*--- DBG_ERR(("[pcmroute][%d]codec_disconnectind: idx=%x id=%d ret=%d\n", pslot->CODEC_Handle, slot_idx, ppcm->MemShared.codecinstance[pslot->CODEC_Handle-1].codec_id, ret)); ---*/
                pcmroute_signalize_codec_disconnectind(slot_idx, ppcm->MemShared.codecinstance[pslot->CODEC_Handle-1].codec_id, ret, param);
            }
            /*--- if(rxlen)DBG_ERR(("<[pcmroute][%d]idx=%x RxCodecParam=%x rxlen=%d>", pslot->CODEC_Handle, slot_idx, RxCodecParam, rxlen)); ---*/
            if(RxCodecParam & SLOT_NO_EC) {
                /*--- hiermit werden evtl. Ec's ausgeknippst ---*/
                DBG_ERR(("[%d] codec wan't ec-off\n", slot_idx));
                pslot->CEDDetect = 2;
            }
            ppcm->rxtmp[slot_idx].CodecParam = RxCodecParam;
            if(RxCodecParam == SLOT_CODEC){
                /*--- keine weiteren Filter fuer CODEC-Quellen (ist Paket direkt fuer die Blockebene/VOIP) ---*/
                ppcm->rxtmp[slot_idx].buf        = (rxbuf != NULL ) ? rxbuf : (unsigned char *)gSilence_lin; /*--- wenigstens Dummybuffer setzen ---*/
                ppcm->rxtmp[slot_idx].len        = rxlen;
                continue;
            }
        } else if((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_CODEC){
            /*--- wir haben da ein Packet aber keine Codec ist an -> Silence ---*/
            DBG_ERR(("[pcmroute][%d]idx=%x RxCodecParam=%x rxlen=%d - error no CODEC-Handle\n", pslot->CODEC_Handle, slot_idx, RxCodecParam, rxlen));
            RxCodecParam = SLOT_LIN;    /*--- PLC/EC nicht mit SLOT_CODEC aufrufen ! usw. ---*/
            rxlen = 0;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
        if(pslot->PLC_Handle) {
            /*--- auch mit Laenge 0 aufrufbar ! dann werden Daten generiert  ---*/
            /*--- kann CodecParam aendern ! ---*/
            if(pslot->CEDDetect) RxCodecParam |=  SLOT_FAXPLC;
            pcmroute_plc(&ppcm->MemShared.plcinstance[pslot->PLC_Handle-1], &RxCodecParam, &rxbuf, &rxlen);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
        if(pslot->EC_Handle) {
            /*--- assert(RxCodecParam == pslot->txCodecParam); ---*/
            pcmroute_statistic_count(stat_enter, slot_idx);
            pcmroute_ecrx(&ppcm->MemShared.ecinstance[pslot->EC_Handle - 1], RxCodecParam, &rxbuf, rxlen);
            pcmroute_statistic_count(stat_ec_rx_leave, slot_idx);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
        /*--- CED-Detektor sollte hinter dem EC-Canceler angesiedelt sein, da sonst ungecancelte Signale der Gegenseite stoeren ---*/
        /*--------------------------------------------------------------------------------*\
            Folgende Optimierung nicht moeglich: if((pslot->CEDDetect == 0) && (pslot->EC_Handle || pslot->PLC_Handle)) 
            Fall: Incoming Fax -> Slic mit Faxgeraet (Faxgeraet generiert bei Incoming CED) 
            Da falls der EC im DSP laeuft gibt es kein EC_Handle fuer Slic gibt, wird pcmroute_ced nicht aufgerufen
            -> deshalb den CED-Detektor bedingungslos immer laufen lassen
        \*--------------------------------------------------------------------------------*/
        if((pslot->CEDDetect == 0)) {
            if(pcmroute_ced(slot_idx, RxCodecParam, &pslot->CED_Handle, &rxbuf, &rxlen)) {
                pslot->CEDDetect = 2; 
                pcmroute_dtmf_indication(slot_idx, 'Y');
                DBG_WARN(("[pcmroute][%d]CED (src) detected\n", slot_idx));
            }
        }
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
            /*--- DTMF-Scanner hinter EC aufrufen da sonst ungecancelte Signale der Gegenseite stoeren ---*/
        if(pslot->DTMFScan_Handle && ((pslot->TxOff == 0) || (pslot->RxOff == 0)) && /* nur wenn RxOff und TXOff dann auch keinen DTMFScan (z.B. POTS-Waehlen, Echo der DTMF's) */
            (rxlen)) {
            pcmroute_dtmfscan(&ppcm->MemShared.dtmfscaninstance[pslot->DTMFScan_Handle-1], RxCodecParam, &rxbuf, &rxlen);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMF) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
        if((pslot->CEDDetect) && pslot->EC_Handle) {
            pcmroute_ecfree(&ppcm->MemShared.ecinstance[pslot->EC_Handle - 1]);
            pslot->EC_Handle = 0;
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
        if(pslot->TxOff) {
            /*--- diese Quelle darf die empfangenen Daten nicht weiterreichen ---*/
            rxlen = 0;
        }
        if(rxlen == 0){
            /*--- Silence-Buffer validieren wenn keine Daten empfangen ---*/
            ppcm->rxtmp[slot_idx].buf        = (unsigned char *)gSilence_lin;
            ppcm->rxtmp[slot_idx].CodecParam = SLOT_LIN;
        } else {
            ppcm->rxtmp[slot_idx].buf        = rxbuf;
            /*--- Konvertierung durchlaufen ---*/
            ppcm->rxtmp[slot_idx].CodecParam = RxCodecParam & SAMPLEMATRIX_MASK;
        }
        ppcm->rxtmp[slot_idx].len = rxlen; /*--- merken fuer Sonderfaelle (internes Fax) ---*/
    }
    /*--- nun die evtl. schon vorbereiteten/gefilterten Buffer (oder eben nicht) an die Senken  ---*/
    while(pslotlist) {
        /*--- DBG_TRC(("pslotlist %p\n", pslotlist)); ---*/
        rxlen = 0;
        for(rx_idx = 0 ; rx_idx < 2; rx_idx++) {
            /*--- die beiden Sourcequellen verarbeiten ---*/
            slot_idx = pslotlist->SourceIdx[rx_idx];
            if(slot_idx != PCMROUTE_NO_HANDLE) {
                /*--- Quelldaten holen - nur wenn nicht schon verarbeitet/gefiltert - Ausnahme: MULTISRC: hier wird als RefChan der Wert der Senke verwendet ---*/
                pslot = pscl->pSlotTab + slot_idx;
                RxCodecParam = pslot->rxCodecParam; /*--- kann durch Filter manipuliert werden! ---*/
                if((ppcm->rxtmp[slot_idx].buf == NULL) || (RxCodecParam & SLOT_MULTISRC)) {
                    /*--- wenn SLOT_MULTISRC: immer aufrufen (RefChan der Senke verwenden) ---*/
                    if(pslot->rxget_slotdata) {
                        unsigned char idx;
                        if((RxCodecParam & SLOT_MULTISRC) && (pslotlist->SinkIdx != PCMROUTE_NO_HANDLE)){
                            /*--- RefChan der Senke verwenden ---*/
                            RefChan   = (pscl->pSlotTab + pslotlist->SinkIdx)->RefChan;
                            idx  =  pslotlist->SinkIdx;
                        } else {
                            RefChan = pslot->RefChan;
                            idx     = slot_idx;
                        }
                        rxlen = pslot->rxget_slotdata(slot_idx, RefChan, &rxbuf);
                        ppcm->rxtmp[slot_idx].rxfree_slotdata = pslot->rxfree_slotdata;
                        ppcm->rxtmp[slot_idx].RefChan         = RefChan;
                        ppcm->rxtmp[slot_idx].slot_idx        = idx;
                    } else {
                        rxlen = 0;
                    }
                    if(pslot->TxOff) {
                        /*--- diese Quelle darf die empfangenen Daten nicht weiterreichen ---*/
                        rxlen = 0;
                    }
                    if(rxlen == 0){
                        /*--- Silence-Buffer validieren wenn keine Daten empfangen ---*/
                        ppcm->rxtmp[slot_idx].buf        = (unsigned char *)gSilence_lin;
                        ppcm->rxtmp[slot_idx].CodecParam = SLOT_LIN;
                    } else {
                        ppcm->rxtmp[slot_idx].buf        = rxbuf;
                        /*--- Konvertierung durchlaufen ---*/
                        ppcm->rxtmp[slot_idx].CodecParam = RxCodecParam & SAMPLEMATRIX_MASK;
                    }
                    ppcm->rxtmp[slot_idx].len = rxlen;
                    if(((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP) 
#if defined(PCMROUTE_SUPPORT_CODECS)
                        || ((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_CODEC)
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                        ) {
                        /*--- nur Rx1 darf transparent sein ---*/
                        assert(rx_idx == 0);
                    }
                }
            }
        }
        sink_idx = pslotlist->SinkIdx;
        assert(sink_idx != PCMROUTE_NO_HANDLE);
        if(sink_idx == PCMROUTE_NO_HANDLE) {
            /*--- keine Senke ---*/
            pslotlist = pslotlist->next;
            continue;
        }
        pslot_sink = pscl->pSlotTab + sink_idx;
        if(pslot_sink->txalloc_slotdata == NULL) {
            /*--- Slot kann nicht empfangen ---*/
            pslotlist = pslotlist->next;
            continue;
        }
        assert(pslot_sink->txput_slotdata);
        txbuf = pslot_sink->txalloc_slotdata(sink_idx, pslot_sink->RefChan);
        if(txbuf == NULL) {
            /*--- Schutz bei "Fehlverhalten" der oberen Fkt. ---*/
            pslotlist = pslotlist->next;
            continue;
        }
        if(((pslot_sink->txCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP)) {
            /*--- nur auf Tx schauen - will Daten transparent: nur Rx1 checken! ---*/
            if(pslotlist->SourceIdx[0] != PCMROUTE_NO_HANDLE) {
                slot_idx     = pslotlist->SourceIdx[0];
                rxbuf        = ppcm->rxtmp[slot_idx].buf;
                if(rxbuf != (unsigned char *)gSilence_lin) {
                    /*--- nur echte Daten senden ---*/
                    rxlen = ppcm->rxtmp[slot_idx].len;
                    memcpy(txbuf, rxbuf, rxlen);
                    /*--- Daten an Senke:  ---*/
                    /*--- DBG_TRC(("Transp-Mode: %p(%d) <- %p(%d) len=%d\n", txbuf, sink_idx, rxbuf, pslotlist->SourceIdx[0], rxlen)); ---*/
                    pslot_sink->txput_slotdata(sink_idx, pslot_sink->RefChan, rxlen); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param !) ---*/
                } else {
                    pslot_sink->txput_slotdata(sink_idx, pslot_sink->RefChan, 0);
                }
            }
            pslotlist = pslotlist->next;
            continue;
        }
#if defined(PCMROUTE_SUPPORT_CODECS)
        if(pslot_sink->CODEC_Handle) {
            /*--- CodecDaten duerfen nicht konvertiert/Added werden! ---*/
            assert((pslot_sink->txCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_CODEC);
            TxCodecParam = ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1].param.ToSink_InSlotParam;
            if(TxCodecParam == SLOT_CODEC) {
                /*--- nur auf Tx schauen - Daten transparent hoch nur Rx1 checken! ---*/
                if(pslotlist->SourceIdx[0] != PCMROUTE_NO_HANDLE) {
                    slot_idx     = pslotlist->SourceIdx[0];
                    rxbuf        = ppcm->rxtmp[slot_idx].buf;
                    rxlen        = ppcm->rxtmp[slot_idx].len;
                    memcpy(txbuf, rxbuf, rxlen);
                    /*--- Daten an Senke:  ---*/
                    DBG_TRC(("Codec-Mode: %p(%d) <- %p(%d) len=%d\n", txbuf, sink_idx, rxbuf, pslotlist->SourceIdx[0], rxlen));
                    pslot_sink->txput_slotdata(sink_idx, pslot_sink->RefChan, rxlen); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param !) ---*/
                }
                pslotlist = pslotlist->next;
                continue;
            }
        } else {
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
            TxCodecParam = pslot_sink->txCodecParam & SAMPLEMATRIX_MASK;
#if defined(PCMROUTE_SUPPORT_CODECS)
            if(TxCodecParam == SLOT_CODEC){
                assert(TxCodecParam != SLOT_CODEC);
                pslotlist = pslotlist->next;
                continue;
            }
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
        assert(TxCodecParam != SLOT_TRANSP);
        /*--- ab hier duerfen RxCodecParam und TxCodecParam nur noch per Samplekonvertierungen-Matix handlebar sein ---*/
        SourceIdx[0] = pslotlist->SourceIdx[0];
        if(SourceIdx[0] == sink_idx) {
            /*--- hoert auf sich selbst -> nur Ruhedaten schicken, bzw. nicht adden ---*/
            SourceIdx[0] = PCMROUTE_NO_HANDLE;
        }
        SourceIdx[1] = pslotlist->SourceIdx[1];
        if(SourceIdx[1] == sink_idx) {
            /*--- hoert auf sich selbst -> nur Ruhedaten schicken, bzw. nicht adden ---*/
            SourceIdx[1] = PCMROUTE_NO_HANDLE;
        }
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
        if(pslot_sink->dtmfgen.ToneIdx && pslot_sink->DTMFSinkScan_Handle) {
            if(pcmroute_dtmfscan_filtermode(&ppcm->MemShared.dtmfscaninstance[pslot_sink->DTMFSinkScan_Handle-1])){
                /*--- DTMF's sollen gleich wieder auf dieser Senke herausgefiltert werden: also gar nicht erst schicken und DTMF-Indikation nach oben ---*/
                pcmroute_dtmf_indication(sink_idx, pcmroute_dtmf_getchar(pslot_sink->dtmfgen.ToneIdx));
                DBG_CMD_DTMFGEN(("pcmroute][%d] direct DTMF-Ind without generate '%c'\n", sink_idx, pcmroute_dtmf_getchar(pslot_sink->dtmfgen.ToneIdx)));
                pslot_sink->dtmfgen.ToneIdx = 0;
                l_user_slotparam_signalize(pscl, sink_idx, pslot_sink);
            }
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
        if(pslot_sink->dtmfgen.ToneIdx) {
            RxCodecParam = SLOT_LIN;
            rxbuf = pcmroute_dtmfgen(&pslot_sink->dtmfgen, LIN_TRANSFER_SIZE);
            if(pslot_sink->dtmfgen.ToneIdx == 0) {    
                /*--- alten Zustand restaurieren ---*/
                l_user_slotparam_signalize(pscl, sink_idx, pslot_sink);
            }
            /*--- in Abhaengigkeit von RxOff und ignore_rxoff Ruhen senden ---*/
            if((pslot_sink->dtmfgen.ignore_rxoff == 0) && (pslot_sink->RxOff)) {
                /*--- Die Senke bekommt Ruhe -> Dialtone unterdruecken ---*/
                rxbuf        = (unsigned char *)gSilence_lin;
                RxCodecParam = SLOT_LIN;
                DBG_TRC(("<RxOff while DTMF %d>\n", sink_idx));
            } else {
#if !defined(NDEBUG)
                if(pslot_sink->RxOff) 
                {  
					DBG_WARN(("force DTMF while ignore_rxoff == 1\n"));
                } 
#endif/*--- #if !defined(NDEBUG) ---*/
            }
        } else 
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
		if(pslot_sink->RxOff) {
            /*--- RxOff Silence nach oben  ---*/
            rxbuf        = (unsigned char *)gSilence_lin;
            RxCodecParam = SLOT_LIN;
            /*--- DBG_TRC(("RxOff route with silence\n")); ---*/
        } else if((SourceIdx[0] != PCMROUTE_NO_HANDLE) && (SourceIdx[1] != PCMROUTE_NO_HANDLE)) {
            unsigned int src_idx1, src_idx2;

            assert(SourceIdx[0] < pscl->SlotTabEntries);
            assert(SourceIdx[1] < pscl->SlotTabEntries);

            src_idx1 = SourceIdx[0], src_idx2 = SourceIdx[1];
            /*--- Conferencing - die Senke ist die Grundlage wie nach linear konvertiert werden muss ---*/
            /*--- DBG_TRC(("Conferencing (%x, %x) -> (%x)\n", SourceIdx[0], SourceIdx[1], sink_idx));     ---*/
            if((TxCodecParam == ppcm->rxtmp[src_idx1].CodecParam) && 
               (TxCodecParam == ppcm->rxtmp[src_idx2].CodecParam)
#if defined(PCMROUTE_SUPPORT_G722_64)
               && (TxCodecParam != SLOT_G722)
               && (TxCodecParam != SLOT_I722)
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
                ) {
                /*--- Schnell: Format der Samples identisch -> direkt in tx_buffer adden ---*/
                /*--- DBG_TRC(("Conferencing: fast mode %p <- %p %p\n", txbuf, ppcm->rxtmp[src_idx1].buf, ppcm->rxtmp[src_idx2].buf)); ---*/
                assert(ppcm->rxtmp[src_idx1].buf);
                assert(ppcm->rxtmp[src_idx2].buf);
                txlen = pcm_addbuffer((short *)txbuf, (short *)ppcm->rxtmp[src_idx1].buf, (short *)ppcm->rxtmp[src_idx2].buf, TxCodecParam, pslot_sink->inst_eq);
                /*--- Daten an Senke:  ---*/
#if defined(PCMROUTE_SUPPORT_EC)
                if(pslot_sink->EC_Handle) {
                    /*--- assert(pslot_sink->rxCodecParam == pslot_sink->txCodecParam); ---*/
                    pcmroute_statistic_count(stat_enter, sink_idx);
                    pcmroute_ectx(&ppcm->MemShared.ecinstance[pslot_sink->EC_Handle - 1], pslot_sink->txCodecParam, txbuf, txlen);
                    pcmroute_statistic_count(stat_ec_tx_leave, sink_idx);
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
                if(pslot_sink->CODEC_Handle) {
                    /*--- Daten nochmal manipulieren ---*/
                    assert(pslot_sink->rxCodecParam == pslot_sink->txCodecParam);
                    pcmroute_statistic_count(stat_enter, sink_idx);
                    txlen = pcmroute_codecencodetosink(&ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1], pslot_sink->txCodecParam, txbuf, txlen);
                    pcmroute_statistic_count(stat_encoder_leave, sink_idx);
                }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
                /*--- if(sink_idx == 6) {pcmlink_socket_writebuffer(2, txbuf, txlen/ sizeof(short));} ---*/
                pslot_sink->txput_slotdata(sink_idx, pslot_sink->RefChan, txlen); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param !) ---*/
                pslotlist = pslotlist->next;
                continue;
            } else {
                enum _slotparameter TxCodecParamConf = SLOT_LIN;
                /*--- Langsam: Formate nicht komaptibel: Samplekonvertierungen notwendig ---*/
                if((TxCodecParam == SLOT_LIN) || (TxCodecParam) == SLOT_PCM) {
                    TxCodecParamConf = SLOT_LIN;
                } else {
#if defined(PCMROUTE_SUPPORT_16KHZ)
                    TxCodecParamConf = SLOT_LIN16;
#else/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                    assert(0);
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
                }
                /*--- DBG_TRC(("Conferencing: slow mode %s\n", name_slot_codecparam(TxCodecParamConf))); ---*/
                for(rx_idx = 0 ; rx_idx < 2; rx_idx++) {
                    /*--- Fkt. aus Matrix auswählen:  ---*/
                    slot_idx     = SourceIdx[rx_idx];
                    pslot        = pscl->pSlotTab + slot_idx;
                    RxCodecParam = ppcm->rxtmp[slot_idx].CodecParam;
                    rxbuf        = ppcm->rxtmp[slot_idx].buf;
                    /*--- Fkt. aus Matrix auswaehlen:  ---*/
                    assert(RxCodecParam < SAMPLE_CONV_DIM);
                    assert(TxCodecParamConf < SAMPLE_CONV_DIM);
                    smp_conv     = gSmp_conv_matrix[RxCodecParam][TxCodecParamConf].smp_conv;
                    /*--- Struktur 2 fuellen: der filter_state/last_sample muss Original sein (wird mit smp_conv geaendert!) ---*/
                    l_pcmroute_fillsmpconv(&pslot->smp_srcparam, RxCodecParam, rxbuf, ppcm->tmp_buf[rx_idx], 1, NULL);
                    /*--- Konvertieren in tmpbuf[rx_idx]: ---*/
                    txlen = smp_conv(&pslot->smp_srcparam);
                    /*--- DBG_TRC(("smp_conv (for add %x)[%s][%s]: %p(%d) -> %p(%d)\n", rx_idx, name_slot_codecparam(RxCodecParam), name_slot_codecparam(TxCodecParamConf),pslot->smp_srcparam.src, pslot->smp_srcparam.len, pslot->smp_srcparam.dst, txlen)); ---*/
                }
                /*--- Source sind immer lineare Daten -> Zielbuffer ist tmp_buf[0] ---*/
                pcm_addbuffer((short *)ppcm->tmp_buf[0], (short *)ppcm->tmp_buf[0], (short *)ppcm->tmp_buf[1], TxCodecParamConf, NULL);
                rxbuf = ppcm->tmp_buf[0];
                RxCodecParam = TxCodecParamConf; /*--- dieser ist jetzt Vorlage fuer die Konvertierung zum endgueltigen Tx ---*/
            }
        } else if(SourceIdx[0] != PCMROUTE_NO_HANDLE) {
            assert(SourceIdx[0] < pscl->SlotTabEntries);
            slot_idx     = SourceIdx[0];
            RxCodecParam = ppcm->rxtmp[slot_idx].CodecParam;
            rxbuf        = ppcm->rxtmp[slot_idx].buf;
            /*--- auf Senke auch aus ---*/
            pslot = pscl->pSlotTab + SourceIdx[0];
            if(pslot->CEDDetect) {
                if(pslot_sink->CEDDetect == 0) {
                    DBG_ERR(("[%x]pending ec-off for clearmode\n", sink_idx));
                    pslot_sink->CEDDetect = 2; /*--- CED-Detect pending ---*/
                }
            }
            /*--- DBG_TRC(("normal route with 0: %p\n", rxbuf)); ---*/
        } else if(SourceIdx[1] != PCMROUTE_NO_HANDLE) {
            slot_idx     = SourceIdx[1];
            RxCodecParam = ppcm->rxtmp[slot_idx].CodecParam;
            rxbuf        = ppcm->rxtmp[slot_idx].buf;
            /*--- DBG_TRC(("normal route with 1: %p\n", rxbuf)); ---*/
        } else {
            /*--- keine Quelle: Silence nach oben  ---*/
            rxbuf        = (unsigned char *)gSilence_lin;
            RxCodecParam = SLOT_LIN;
            /*--- DBG_TRC(("normal route with silence\n")); ---*/
        }
        if(pslot_sink->CEDDetect == 2) { /*--- CED-Detect/EC off pending ---*/
            DBG_ERR(("[%x]signalize ec-off #2\n", sink_idx));
            pcmroute_userset(pscl, sink_idx, SourceIdx[0], SourceIdx[1]);
            pcmroute_dtmf_indication(sink_idx, 'Y');
            pslot_sink->CEDDetect = 1;
        }
#if defined(PCMROUTE_SUPPORT_CODECS)
        if((RxCodecParam == SLOT_G722) && pslot_sink->CODEC_Handle && pcmroute_codec_is_g722_encoder(&ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1])){
            /*--- G722 Daten transparent an den Codec durchreichen ---*/
            TxCodecParam = SLOT_G722;
        } else if(RxCodecParam == SLOT_CODEC){
            DBG_ERR(("[%x %x %x] invalid RxCodecParam %x\n", sink_idx, SourceIdx[0], SourceIdx[1], RxCodecParam));
            rxbuf        = (unsigned char *)gSilence_lin;
            RxCodecParam = SLOT_LIN;
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
        } else if((RxCodecParam == SLOT_G722) ||
                  (RxCodecParam == SLOT_I722)) {
            /*--- Senke: von der Source(DECT-Channel) den Decoder: smp_srcparam.inst_g722 wird NICHT modifiziert!---*/
            assert(slot_idx < pscl->SlotTabEntries);
            if(pslot_sink->smp_srcparam.inst_g722 == NULL) {
                /*--------------------------------------------------------------------------------*\
                 ... aber nur, wenn die Senke nicht G722-faehig, sonst wird falsche Instanz eingetragen
                 "Borgen" nur fuer Decoder also G722 -> LIN/LIN16/PCM/PCM16 erlaubt
                 NIEMALS fuer Encoder also LIN... -> G722
                \*--------------------------------------------------------------------------------*/
                pslot_sink->smp_sinkparam.inst_g722 = (pscl->pSlotTab + slot_idx)->smp_srcparam.inst_g722;
            }
        } else 
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
        /*--- todo: was ist mit G722/I722 ??? ---*/
        if(pslot_sink->DTMFSinkScan_Handle && !pslot_sink->CEDDetect) {
            /*--- Damit der Scanner laufen kann, sind LIN/LIN16-Daten notwendig ! Dies sollte durch den PLC (liefert immer linear) gewaehrleistet sein ---*/
            /*--- DTMF-Senken-Scanner - jetzt hier vor dem CapiCodec-Encoder notwendig (frueher in der Ebene 1) ---*/
            rxlen =  pcmroute_getlenbycodecparam(RxCodecParam, NULL, NULL);
            /*--- Achtung! Kommt nicht mit DC-Offset (bei CallTrough der Telefonieapplikation) klar ! ---*/
            pcmroute_dtmfscan(&ppcm->MemShared.dtmfscaninstance[pslot_sink->DTMFSinkScan_Handle-1], RxCodecParam, &rxbuf, &rxlen);
            if(rxlen == 0) {
                /*--- die Samples muessen geloescht werden ---*/
                DBG_WARN(("[pcmroute][%x] filter dtmf\n", sink_idx));
                rxbuf        = (unsigned char *)gSilence_lin;
                RxCodecParam = SLOT_LIN;
            }
        }
#else/*--- #if defined(PCMROUTE_SUPPORT_DTMF) ---*/
        ;
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_DTMF) ---*/
        assert(RxCodecParam < SAMPLE_CONV_DIM);
        assert(TxCodecParam < SAMPLE_CONV_DIM);
        assert(rxbuf);
        /*--- Fkt. aus Matrix auswaehlen:  ---*/
        smp_conv = gSmp_conv_matrix[RxCodecParam][TxCodecParam].smp_conv;
        /*--- Struktur fuellen: ---*/
        l_pcmroute_fillsmpconv(&pslot_sink->smp_sinkparam, RxCodecParam, rxbuf, txbuf, 0, pslot_sink->inst_eq);
        /*--- Konvertieren: ---*/
        txlen = smp_conv(&pslot_sink->smp_sinkparam);
        /*--- DBG_ERR(("[%x]smp_conv[%s][%s]: %p(%d) -> %p(%d)\n", sink_idx, name_slot_codecparam(RxCodecParam), name_slot_codecparam(TxCodecParam),pslot_sink->smp_sinkparam.src, pslot_sink->smp_sinkparam.len, pslot_sink->smp_sinkparam.dst, txlen));   ---*/
#if defined(PCMROUTE_SUPPORT_EC)
        if(pslot_sink->EC_Handle) {
            assert((pslot_sink->txCodecParam & SLOT_PARAM_CODEC_MASK) == TxCodecParam);
            /*--- assert(pslot_sink->rxCodecParam == pslot_sink->txCodecParam); ---*/

            pcmroute_statistic_count(stat_enter, sink_idx);
            pcmroute_ectx(&ppcm->MemShared.ecinstance[pslot_sink->EC_Handle - 1], pslot_sink->txCodecParam, txbuf, txlen);
            pcmroute_statistic_count(stat_ec_tx_leave, sink_idx);
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
        if(pslot_sink->CODEC_Handle) {
            /*--- Daten nochmal manipulieren ---*/
            /*--- assert(pslot_sink->rxCodecParam == pslot_sink->txCodecParam); ---*/
            if((ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1].codec_id == capicodec_T30_to_sff)) {
                /*--- interne Fax: kein PLC verwenden (Fillsamples "rausrechnen"), der PLC hat aber bereits LIN-Daten gemacht, so dass rxlen == txlen ---*/
                if((rxbuf == (unsigned char *)gSilence_lin) || (RxCodecParam != SLOT_LIN)) {
                    /*--- wenn gar keine Quelle existent bzw. diese nicht 8 KHz Linear-Daten enthaelt ---*/
                    txlen = 0;
                } else {
                    txlen        = ppcm->rxtmp[slot_idx].len;
                }
#if 0
                if(txlen != pcmroute_getlenbycodecparam(TxCodecParam, NULL, NULL)) {
                    printk("<[%x->%x]%d>", slot_idx, sink_idx, txlen);
                }
                /*--- txlen = pcmroute_getlenbycodecparam(TxCodecParam, NULL, NULL); ---*/
#endif
            }
            pcmroute_statistic_count(stat_enter, sink_idx);
            txlen = pcmroute_codecencodetosink(&ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1], TxCodecParam, txbuf, txlen);
            pcmroute_statistic_count(stat_encoder_leave, sink_idx);
            if((pslot_sink->CEDDetect == 0)) {
                if((ppcm->MemShared.codecinstance[pslot_sink->CODEC_Handle-1].codec_id == capicodec_T30_to_sff)) {
                    /*--- txlen hier nicht durch 32, ( > 128!) teilbar: deshalb NICHT pcmroute_ced() verwenden, sondern "künstliches" CED erzeugen ---*/
                    pslot_sink->CEDDetect = 2;
                    pcmroute_dtmf_indication(sink_idx, 'Y');
                    DBG_ERR(("[pcmroute][%d]CED (sink) detected\n", sink_idx));
                }
            }
        }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
        /*--- an den Slot uebergeben: ---*/
        /*--- if(sink_idx == 6) {pcmlink_socket_writebuffer(2, txbuf, txlen/ sizeof(short));} ---*/
        pslot_sink->txput_slotdata(sink_idx, pslot_sink->RefChan, txlen); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param !) ---*/
        pslotlist = pslotlist->next;
    }
    /*--- Aufraeumen ! ---*/
    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        pslot = pscl->pSlotTab + slot_idx;
        if(ppcm->rxtmp[slot_idx].rxfree_slotdata) {
            /*--- jetzt kann der naechste Block angefordert werden: beim Multislot wird sink-idx uebergeben ---*/
            ppcm->rxtmp[slot_idx].rxfree_slotdata(ppcm->rxtmp[slot_idx].slot_idx, ppcm->rxtmp[slot_idx].RefChan);
            ppcm->rxtmp[slot_idx].rxfree_slotdata = NULL;
        }
        ppcm->rxtmp[slot_idx].buf = NULL;
        ppcm->rxtmp[slot_idx].len = 0;
    }
#if defined(PCMROUTE_SUPPORT_G722_64)
    g722_freeprepared();
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
    dectfilter_freeprepared();
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    /*--- Set_Timeslots etc. aktualisisieren ---*/
    l_pcmroutereadqueue(ppcm);
    ppcm->MemShared.context = 0; 
#if defined(PCMROUTE_SUPPORT_CODECS)
    /*--- nachgelagerte Rechenprozesse im Capi-Codec ---*/
    pcmroute_statistic_count(stat_enter, 0);
    pcmroute_codec_postprocess(&ppcm->MemShared.capicodec_ctrlstructtab[0]);
    pcmroute_statistic_count(stat_postprocess, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
}
#if defined(PCM_LINK)
EXPORT_SYMBOL(PCMRoute);
#endif/*--- #if defined(PCM_LINK) ---*/

/*--------------------------------------------------------------------------------*\
 * Dem Ec werden Informationen bzgl. XDU/OVR mitgeteilt
 * aus RefChan muss dann noch der eigentliche Slot extrahiert werden
\*--------------------------------------------------------------------------------*/
void pcmroute_hwchanviolation(unsigned int RefChan, unsigned int violation) {
#if defined(PCMROUTE_SUPPORT_EC)
    struct _pcmroute_mgr *ppcm = &gPcmroute;
    struct _slotconnection_list *pscl = &ppcm->MemShared.SlotConnectionList;
    struct _slotentry_priv *pslot;
    unsigned int slot_idx;

    for(slot_idx = 0; slot_idx < pscl->SlotTabEntries; slot_idx++) {
        pslot = pscl->pSlotTab + slot_idx;
        if((pslot->rxCodecParam & SLOT_FPGA) && (RefChan == pslot->RefChan)) {
            /*--- printk("RefChan: %x -> slot_idx=%x %d\n", RefChan, slot_idx, violation); ---*/
            if(pslot->EC_Handle) {
                pcmroute_ecviolation(&ppcm->MemShared.ecinstance[pslot->EC_Handle - 1], violation);
            }
            break;
        }
    }
#else/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
    RefChan = RefChan;
    violation = violation;
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
}
#endif/*--- #if defined(PCMLINK_NO_VOICE_DSP) || defined(__DSP__) ---*/
