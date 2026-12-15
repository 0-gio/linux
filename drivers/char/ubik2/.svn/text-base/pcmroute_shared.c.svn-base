/*--------------------------------------------------------------------------------*\
 *  Diese Funktionen werden auf DSP und Remote-Seite benoetigt
\*--------------------------------------------------------------------------------*/

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/string.h>
#if defined(PCMROUTE_SUPPORT_CODECS) 
#include <linux/capi_codec.h>
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS)  ---*/

#endif/*--- #if defined(__KERNEL__) ---*/

#include "ecdebug.h"
#include "config.h"
#include "pcmroute.h"
#include "pcmroute_intern.h"

#if !defined(NDEBUG)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void l_check_pcmrouterqueue(struct _pcmroute_memshared *pspcm, unsigned char slot, unsigned int typ){
#if defined(__KERNEL__) || defined(MAINTEST_KERNEL)
    struct _slotqueue_to_router *pSlotQueue = &pspcm->SlotQueueToRouter;
#endif/*--- #if defined(__KERNEL__) ---*/
#if defined(__DSP__) || defined(MAINTEST_DSP)
    struct _slotqueue_from_router *pSlotQueue = &pspcm->SlotQueueFromRouter;
#endif/*--- #if defined(__KERNEL__) ---*/
    unsigned int max;
    static unsigned Max;
    if(pSlotQueue->write_idx >= pSlotQueue->read_idx){
        max = pSlotQueue->write_idx - pSlotQueue->read_idx;
    } else {
        max = MAX_SLOTQUEUEENTRIES - pSlotQueue->read_idx + pSlotQueue->write_idx;
    }
    if((max > Max) && (max > MAX_SLOTQUEUEENTRIES / 2)){
        Max = max;
        DBG_ERR(("l_check_pcmrouterqueue: %d, typ %s slot %x\n", max, name_queueexectype(typ), slot));
        if(Max == MAX_SLOTQUEUEENTRIES -1) Max = 0;
    }
}
#endif/*--- #if !defined(NDEBUG) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(__KERNEL__) || defined(MAINTEST_KERNEL)
void pcmroute_enqueue_torouter(struct _pcmroute_memshared *pspcm, unsigned char slot, unsigned int typ, void *param, unsigned int param_len) {
    struct _slotqueue_to_router *pSlotQueue = &pspcm->SlotQueueToRouter;
#elif defined(__DSP__) || defined(MAINTEST_DSP)
void pcmroute_enqueue_fromrouter(struct _pcmroute_memshared *pspcm, unsigned char slot, unsigned int typ, void *param, unsigned int param_len) {
    struct _slotqueue_from_router *pSlotQueue = &pspcm->SlotQueueFromRouter;
#endif/*--- #if defined(__KERNEL__) ---*/
    unsigned int write_idx, postwrite_idx;

    if(slot >= pspcm->SlotConnectionList.SlotTabEntries) {
        DBG_ERR(("pcmroute_enqueue: invalid slot %x typ %s!\n", slot, name_queueexectype(typ)));
        return;
    }
    {
    write_idx = pSlotQueue->write_idx;
    postwrite_idx = pcmroute_inc_idx(write_idx, MAX_SLOTQUEUEENTRIES);
#if !defined(NDEBUG)
    l_check_pcmrouterqueue(pspcm, slot, typ);
#endif/*--- #if !defined(NDEBUG) ---*/
    if(postwrite_idx == pSlotQueue->read_idx) {
        STD_PRINTF(("pcmroute_enqueue: error - queue overflow\n"));
        return;
    }
    pSlotQueue->queue[write_idx].typ  = typ;
    pSlotQueue->queue[write_idx].slot = slot;
    if(param)memcpy(&pSlotQueue->queue[write_idx].typstruct, param, param_len);
    pSlotQueue->write_idx = postwrite_idx;
    }
}
#if defined(__KERNEL__) || defined(MAINTEST_KERNEL) || defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * nur von Kernel-IF
\*--------------------------------------------------------------------------------*/
void *pcmroute_alloc_cstruct(struct _pcmroute_memshared *SharedMem, unsigned char *cstruct){ 
    unsigned int len = cstruct[0], i;
    if(len >= sizeof(SharedMem->CStructToRouter[i].cstructbuf)) {
        assert(len < sizeof(SharedMem->CStructToRouter[i].cstructbuf));
        return NULL;
    }
    for(i = 0; i < MAX_CSTRUCTENTRIES; i++) {
        if(SharedMem->CStructToRouter[i].used == 0) {
            memcpy(SharedMem->CStructToRouter[i].cstructbuf, cstruct, len);
            SharedMem->CStructToRouter[i].used = 1;
            return &SharedMem->CStructToRouter[i];
        }
    }
    assert(SharedMem->CStructToRouter[0].used == 0);
    return NULL;
}
#endif/*--- #if defined(__KERNEL__) || defined(MAINTEST_KERNEL) ---*/
#if defined(__DSP__) || defined(MAINTEST_DSP) || defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
 * nur vom DSP/PCMRouterpart
 * Aufruf mit NULL erlaubt
\*--------------------------------------------------------------------------------*/
void pcmroute_free_cstruct(void *cstruct){ 
    if(cstruct) {
        struct _slotcstructmem *p = cstruct;
        p->used = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * MemShared initial vorbereiten
\*--------------------------------------------------------------------------------*/
void pcmroute_memshared_routerinit(void){
    struct _pcmroute_memshared *pmc = (struct _pcmroute_memshared *)pcmroute_getsharedmem();
    memset(pmc, 0, sizeof(struct _pcmroute_memshared));

    /*--- vom DSP zu setzen - im Kernel vergleichen mit define SIGNATURE_A (nur bei Uebereinstimmung starten!) ---*/
    pmc->signature_a = SIGNATURE_A();             
    pmc->signature_b = SIGNATURE_B();

#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
    pcmroute_dtmfscan_init();
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
#if defined(PCMROUTE_SUPPORT_EC)
    pcmroute_ecinit(pmc->ecinstance);
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
#if defined(PCMROUTE_SUPPORT_G722_64)
    g722_freeallinst();
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#if defined(PCMROUTE_SUPPORT_EQUALIZE)
    equalize_freeall();
#endif/*--- #if defined(PCMROUTE_SUPPORT_EQUALIZE) ---*/
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
const struct _pcmrouter_convlentable pcmrouter_convtable[SAMPLE_CONV_DIM] = {
    /*--- SLOT_LIN        = 0x0, ---*/ { LIN_TRANSFER_SIZE, 0, 0}
    /*--- SLOT_PCM        = 0x1, ---*/,{ PCM_TRANSFER_SIZE, 1, 0}
#if defined(PCMROUTE_SUPPORT_16KHZ)
    /*--- SLOT_LIN16      = 0x2, ---*/,{LIN16KHZ_TRANSFER_SIZE, 0, 1}
    /*--- SLOT_PCM16      = 0x3, ---*/,{PCM16KHZ_TRANSFER_SIZE, 1, 1}          
#if defined(PCMROUTE_SUPPORT_G722_64)
    /*--- SLOT_G722       = 0x4, ---*/,{LIN_TRANSFER_SIZE, 0, 1}
    /*--- SLOT_I722       = 0x5, ---*/,{LIN_TRANSFER_SIZE, 0, 1}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
};
#endif/*--- #if defined(__DSP__) || defined(MAINTEST_DSP) ---*/
#if defined(__KERNEL__) || defined(MAINTEST_KERNEL) || defined(PCMLINK_NO_VOICE_DSP)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
const char *name_queueexectype(unsigned short typ) {
                return 
                typ == set_timeslot         ? "set_timeslot" :
                typ == set_slotparam        ? "set_slotparam" :
                typ == set_slotparam_feat   ? "set_slotparam_feat" : 
                typ == set_userparam        ? "set_userparam" : 
                typ == set_rxtimeslot       ? "set_rxtimeslot" : 
                typ == reset_multislot      ? "reset_multislot" : 
                typ == set_dtmftone         ? "set_dtmftone" : 
                typ == set_codec            ? "set_codec" : 
                typ == set_plc              ? "set_plc" : 
                typ == set_ec               ? "set_ec" : 
                typ == set_lmr              ? "set_lmr" : 
                typ == set_dtmfscan         ? "set_dtmfscan" : 
                typ == set_txrxonoff        ? "set_txrxonoff" :
                typ == set_eq               ? "set_eq" :
                typ == unset_eq             ? "unset_eq" :
                typ == reset_timeslot_duplex ? "reset_timeslot_duplex" : "set_???";
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
const char *name_slot_codecparam(unsigned int CodecParam) { 
    return (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP ? "TRANSP   " :
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN    ? "LIN      " :
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM    ? "PCM      " :
#if defined(PCMROUTE_SUPPORT_16KHZ)
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN16  ? "LIN16    " :
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_PCM16  ? "PCM16    " :
#if defined(PCMROUTE_SUPPORT_G722_64)
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_G722  ?  "G722     " :
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_I722  ?  "I722     " :
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
           (CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_CODEC  ? "CODEC    " :
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
           "??";
}
#endif/*--- #if defined(__KERNEL__) ---*/
