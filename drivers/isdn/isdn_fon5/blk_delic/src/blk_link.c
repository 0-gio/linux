/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/string.h>
#include <linux/ubik2_ul.h>
#include <linux/ubik2_debug.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "hdlc.h"
#include "critical.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"
#include "blk_pcm.h"

#include "pcmroute.h"
#include "pcmroute_tg.h"
#include "analog.h"

#if defined(PCMROUTE_SUPPORT_CODECS)
#include <linux/capi_codec.h>                   /*--- benoetigt Codectreiber! ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#include <asm/mach_avm.h>

/*--- #undef NDEBUG ---*/
/*--- #define FPGA_DEBUG_IO  ---*/

#if !defined(NDEBUG)
#define DBG_ERR(arg...)  CA_PRINTF(arg)   
#else/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg...)
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

/*--- #define DBG_TRC(arg...) ---*/
#define DBG_TRC                DBG_ERR
#define DBG_TRC_MSG(arg...)                 /*--- Msg-Manipulation ---*/
/*--- #define DBG_TRC_MSG            DBG_ERR ---*/
#define DBG_TRC_SWITCH(arg...)
/*--- #define DBG_TRC_SWITCH         DBG_ERR ---*/
#define DBG_TRC_CT         DBG_ERR
/*--- #define DBG_TRC_CT ---*/

#define STATIC 
extern void os_trigger_scheduler(void);
extern  void pcmroute_statistic_disp(unsigned int cycle_clock);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _Calltrough {
    unsigned int  BChan_ta;              /*--- RxSlot des Anrufers ---*/   
    unsigned char slot_ct_idx;           /*--- idx des Anrufers ---*/ 
    unsigned char slot_ta_idx;           /*--- idx der Telefonapplikation ---*/
};
#define CALLTROUGH_ENTRIES      1
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _blk_linkstruct {
    spinlock_t avm_isdn_lock;
#define LOCAL_LOCKINIT()                spin_lock_init(&gBlklink.avm_isdn_lock)
#define LOCAL_LOCK()                    spin_lock_irqsave(&gBlklink.avm_isdn_lock, flags)
#define LOCAL_UNLOCK()                  spin_unlock_irqrestore(&gBlklink.avm_isdn_lock, flags)
    void *        LinkHandle;
    struct _Calltrough Calltrough[CALLTROUGH_ENTRIES];
    unsigned char slot_SIPLoop[N_VOIP_CTRLR];       /*--- SIPLoop merken wegen Nebenläufigkeit ---*/
    /*--- unsigned char saved_slot_idx[maxSlots + MAX_ROUTING_SLOTS];  ---*//*--- sink_slot bei virtuelle Slots merken ---*/
    unsigned int  slot_G722Wideband[N_TE_CTRLR + N_NT_CTRLR];
};
static struct _blk_linkstruct gBlklink;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC void init_calltrough_entry(struct _Calltrough *CalltroughTab) {
    unsigned int i;
    for(i = 0; i < CALLTROUGH_ENTRIES; i++) {
        CalltroughTab[i].BChan_ta = NO_CHAN;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC struct _Calltrough *get_free_calltrough_entry(struct _Calltrough *CalltroughTab, unsigned int BChan_ta) {
    unsigned int i, flags;
    LOCAL_LOCK();
    for(i = 0; i < CALLTROUGH_ENTRIES; i++) {
        if(CalltroughTab[i].BChan_ta == NO_CHAN) {
            CalltroughTab[i].BChan_ta = BChan_ta;
            LOCAL_UNLOCK();
            return &CalltroughTab[i];
        }
    }
    LOCAL_UNLOCK();
    return NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC struct _Calltrough *get_calltrough_entry(struct _Calltrough *CalltroughTab, unsigned int BChan_ta) {
    unsigned int i, flags;
    LOCAL_LOCK();
    for(i = 0; i < CALLTROUGH_ENTRIES; i++) {
        if(CalltroughTab[i].BChan_ta == BChan_ta) {
            LOCAL_UNLOCK();
            return &CalltroughTab[i];
        }
    }
    LOCAL_UNLOCK();
    return NULL;
}
#define free_calltrough_entry(Calltrough) Calltrough->BChan_ta = NO_CHAN
/*--- STATIC void set_calltrough_from_tecaller(struct _blk_linkstruct *pblk_linkstruct, unsigned int BChan_ta, unsigned int BChan_caller, unsigned int BChan_dest); ---*/

/*--------------------------------------------------------------------------------*\
 * Daten von der Blockebene zum FPGA/Blockebene (SIPLOOP)
\*--------------------------------------------------------------------------------*/
unsigned short blk_rxget(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned char **buf){
    struct _blockinst *pchan_inst = getchan_inst(RefChan);

    *buf = NULL;
    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return 0;
    }
#if !defined(NDEBUG)
    assert(pchan_inst->txbuffer_prepared == NULL);
#endif/*--- #if !defined(NDEBUG) ---*/
    if(pchan_inst->Active == 0) {
        return 0;
    }
    if(pchan_inst->Active < 3) {
        /*--------------------------------------------------------------------------------*\
            verzoegertes Senden, da evtl. Router noch nicht komplett verschaltet, 
            dann gehen die Startdaten verloren - kritisch bei Verwendung von CapiCodecs
        \*--------------------------------------------------------------------------------*/
        pchan_inst->Active++;
        return 0;
    }
    if(pchan_inst->Proto == BLK_PROTO_HDLC) {
        pchan_inst->txbuffer_prepared = pchan_inst->hdlc_txbuffer; 
        pchan_inst->txbuffer_len      = PCM_TRANSFER_SIZE;
        /*--- Daten als softhdlc'd zerkruemmelt rausschicken ---*/
        assert(pchan_inst->HDLCCodec);
        hdlc_tx(pchan_inst->HDLCCodec, pchan_inst->hdlc_txbuffer, 1, pchan_inst->txbuffer_len);
        *buf = pchan_inst->txbuffer_prepared; 
    } else {
        /*--- das Protokoll bestimmt wie gross das Datenpacket zum Aufsammeln(Codec)/versenden ist ---*/
        pchan_inst->txbuffer_len = (pchan_inst->Proto == BLK_PROTO_TRANSP_LINEAR)      ? LIN_TRANSFER_SIZE : 
                                   (pchan_inst->Proto == BLK_PROTO_TRANSP_PACKET)      ? pchan_inst->txblocksize :
#if defined(PCMROUTE_SUPPORT_16KHZ)
                                   (pchan_inst->Proto == BLK_PROTO_TRANSP_LINEAR16KHZ) ? LIN16KHZ_TRANSFER_SIZE :
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
#if defined(PLC)
                                   (pchan_inst->Proto == BLK_PROTO_TRANSP)             ? LIN_TRANSFER_SIZE :
#else /*--- #if defined(PLC) ---*/
                                   (pchan_inst->Proto == BLK_PROTO_TRANSP)             ? PCM_TRANSFER_SIZE :
#endif/*--- #else  ---*//*--- #if defined(PLC) ---*/
                                   0;
        if(pchan_inst->txbuffer_len) {
            pchan_inst->txbuffer_len = Block_Tx(RefChan, (char **)&pchan_inst->txbuffer_prepared, pchan_inst->txbuffer_len);
        }
        *buf = pchan_inst->txbuffer_prepared;
    }
    return pchan_inst->txbuffer_len;
}
#if !defined(NDEBUG)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void blk_rxfree(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan){
    struct _blockinst *pchan_inst = getchan_inst(RefChan);

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }
    pchan_inst->txbuffer_prepared = NULL; 
}
#else /*--- #if !defined(NDEBUG) ---*/
#define blk_rxfree     NULL
#endif/*--- #else  ---*//*--- #if !defined(NDEBUG) ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC unsigned char *blk_txalloc(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan){
    struct _blockhandler *pblk = &BlockLayer;
    return pblk->RxBuffer;
}
/*--------------------------------------------------------------------------------*\
 * Daten an die Blockebene
\*--------------------------------------------------------------------------------*/
STATIC void blk_txput(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned short len){
    struct _blockhandler *pblk = &BlockLayer;
    struct _blockinst *pchan_inst = getchan_inst(RefChan);
    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }
    if(pchan_inst->Proto == BLK_PROTO_HDLC) {
        hdlc_rx(pchan_inst->HDLCCodec, pblk->RxBuffer, 1, len);
    } else if(len){
        Block_Rx(RefChan, pblk->RxBuffer, len);
    }
}

#define fpga_rxfree    ubik2_ul_rxfree_slotdata_pcmrouter
#define fpga_rxget     ubik2_ul_rxget_slotdata_pcmrouter
#define fpga_txput     ubik2_ul_txput_slotdata_pcmrouter
#define fpga_txalloc   ubik2_ul_txalloc_slotdata_pcmrouter
#define fpga_userset   (void (*)(unsigned char, unsigned int , unsigned char *))ubik2_ul_setslotparam_pcmrouter

#define INVAL_REF        ( (unsigned int)(-1))

STATIC struct _slotentry gSlotTable[] = {
 /*---  Blockebene ISDN-Kanaele ---*/
 /*0x00 */ { Name: "BCHAN_TE1B1 ", RefChan: BCHAN_TE1B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x01 */ { Name: "BCHAN_TE1B2 ", RefChan: BCHAN_TE1B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x02 */ { Name: "BCHAN_TE2B1 ", RefChan: BCHAN_TE2B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x03 */ { Name: "BCHAN_TE2B1 ", RefChan: BCHAN_TE2B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x04 */ { Name: "BCHAN_TE3B1 ", RefChan: BCHAN_TE3B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x05 */ { Name: "BCHAN_TE3B2 ", RefChan: BCHAN_TE3B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x06 */ { Name: "BCHAN_TE4B1 ", RefChan: BCHAN_TE4B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x07 */ { Name: "BCHAN_TE4B2 ", RefChan: BCHAN_TE4B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x08 */ { Name: "BCHAN_NT1B1 ", RefChan: BCHAN_NT1B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x09 */ { Name: "BCHAN_NT1B2 ", RefChan: BCHAN_NT1B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0A */ { Name: "BCHAN_NT2B1 ", RefChan: BCHAN_NT2B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: blk_txput},
 /*0x0B */ { Name: "BCHAN_NT2B2 ", RefChan: BCHAN_NT2B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: blk_txput},
 /*0x0C */ { Name: "BCHAN_NT3B1 ", RefChan: BCHAN_NT3B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: blk_txput},
 /*0x0D */ { Name: "BCHAN_NT3B2 ", RefChan: BCHAN_NT3B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: blk_txput},
 /*0x0E */ { Name: "BCHAN_NT4B1 ", RefChan: BCHAN_NT4B1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: blk_txput},
 /*0x0F */ { Name: "BCHAN_NT4B2 ", RefChan: BCHAN_NT4B2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,  rxget_slotdata: blk_rxget, txalloc_slotdata: blk_txalloc, txput_slotdata: fpga_txput},
 /*---  Blockebene VOIP-Kanaele ---*/
 /*0x10 */ { Name: "BCHAN_VOIP1 ", RefChan: BCHAN_VOIP1,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x11 */ { Name: "BCHAN_VOIP2 ", RefChan: BCHAN_VOIP2,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x12 */ { Name: "BCHAN_VOIP3 ", RefChan: BCHAN_VOIP3,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x13 */ { Name: "BCHAN_VOIP4 ", RefChan: BCHAN_VOIP4,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x14 */ { Name: "BCHAN_VOIP5 ", RefChan: BCHAN_VOIP5,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x15 */ { Name: "BCHAN_VOIP6 ", RefChan: BCHAN_VOIP6,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x16 */ { Name: "BCHAN_VOIP7 ", RefChan: BCHAN_VOIP7,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x17 */ { Name: "BCHAN_VOIP8 ", RefChan: BCHAN_VOIP8,  rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x18 */ { Name: "BCHAN_VOIP1_", RefChan: BCHAN_VOIP1_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x19 */ { Name: "BCHAN_VOIP2_", RefChan: BCHAN_VOIP2_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1A */ { Name: "BCHAN_VOIP3_", RefChan: BCHAN_VOIP3_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1B */ { Name: "BCHAN_VOIP4_", RefChan: BCHAN_VOIP4_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1C */ { Name: "BCHAN_VOIP5_", RefChan: BCHAN_VOIP5_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1D */ { Name: "BCHAN_VOIP6_", RefChan: BCHAN_VOIP6_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1E */ { Name: "BCHAN_VOIP7_", RefChan: BCHAN_VOIP7_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1F */ { Name: "BCHAN_VOIP8_", RefChan: BCHAN_VOIP8_, rxCodecParam: SLOT_LIN,              txCodecParam: SLOT_LIN,                                               rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*--- die FPGA-Channel ---*/
 /*0x20 */ { Name: "DELIC_TE1B1 ", RefChan: FPGA_TE1B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x21 */ { Name: "DELIC_TE1B2 ", RefChan: FPGA_TE1B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x22 */ { Name: "DELIC_TE2B1 ", RefChan: FPGA_TE2B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x23 */ { Name: "DELIC_TE2B2 ", RefChan: FPGA_TE2B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x24 */ { Name: "DELIC_TE3B1 ", RefChan: FPGA_TE3B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x25 */ { Name: "DELIC_TE3B2 ", RefChan: FPGA_TE3B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x26 */ { Name: "DELIC_TE4B1 ", RefChan: FPGA_TE4B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x27 */ { Name: "DELIC_TE4B2 ", RefChan: FPGA_TE4B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x28 */ { Name: "DELIC_NT1B1 ", RefChan: FPGA_NT1B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x29 */ { Name: "DELIC_NT1B2 ", RefChan: FPGA_NT1B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2A */ { Name: "DELIC_NT2B1 ", RefChan: FPGA_NT2B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2B */ { Name: "DELIC_NT2B2 ", RefChan: FPGA_NT2B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2C */ { Name: "DELIC_NT3B1 ", RefChan: FPGA_NT3B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2D */ { Name: "DELIC_NT3B2 ", RefChan: FPGA_NT3B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2E */ { Name: "DELIC_NT4B1 ", RefChan: FPGA_NT4B1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2F */ { Name: "DELIC_NT4B2 ", RefChan: FPGA_NT4B2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x30 */ { Name: "DELIC_VOIP1 ", RefChan: FPGA_VOIP1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x31 */ { Name: "DELIC_VOIP2 ", RefChan: FPGA_VOIP2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x32 */ { Name: "DELIC_VOIP3 ", RefChan: FPGA_VOIP3,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x33 */ { Name: "DELIC_VOIP4 ", RefChan: FPGA_VOIP4,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x34 */ { Name: "DELIC_VOIP5 ", RefChan: FPGA_VOIP5,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x35 */ { Name: "DELIC_VOIP6 ", RefChan: FPGA_VOIP6,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x36 */ { Name: "DELIC_VOIP7 ", RefChan: FPGA_VOIP7,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x37 */ { Name: "DELIC_VOIP8 ", RefChan: FPGA_VOIP8,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,  txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT,         rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
  /*---  Tongeneratoren ---*/
 /*0x38 */ { Name: "DIALTONE    ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: dialtone_rxfree_slotdata,         rxget_slotdata: dialtone_rx_getslotdata },
 /*0x39 */ { Name: "ALERTTONE   ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: alerttone_rxfree_slotdata,        rxget_slotdata: alerttone_rx_getslotdata },
 /*0x3A */ { Name: "BUSYTONE    ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: busytone_rxfree_slotdata,         rxget_slotdata: busytone_rx_getslotdata},
 /*0x3B */ { Name: "FBBUSYTONE  ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: fallbackbusytone_rxfree_slotdata, rxget_slotdata: fallbackbusytone_rx_getslotdata},
 /*0x3C */ { Name: "TONE425     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tone425_rxfree_slotdata,          rxget_slotdata: tone425_rx_getslotdata},
 /*0x3D */ { Name: "TONE450     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tone450_rxfree_slotdata,          rxget_slotdata: tone450_rx_getslotdata},
 /*0x3E */ { Name: "TONEMIXED   ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tonemixed_rxfree_slotdata,        rxget_slotdata: tonemixed_rx_getslotdata},
 /*0x3F */ { Name: "SILENCE     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC  },
 /*0x40 */ { Name: "MOH         ", RefChan: INVAL_REF,    rxCodecParam: SLOT_PCM | SLOT_MULTISRC,  rxfree_slotdata: moh_rxfree_slotdata,              rxget_slotdata: moh_rx_getslotdata},
 /*0x41 */ { Name: "SPECDIALTONE", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: specialdialtone_rxfree_slotdata,  rxget_slotdata: specialdialtone_rx_getslotdata },
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC struct _dialtonemapper {
    unsigned char slot_idx;    /*--- Tabelleneintrag entsprechend gSlotTable ---*/
    unsigned char BlockProto;       /*--- Mapping auf BChan ---*/
} gDialToneMapper[] = {
/*--- #define BLK_PROTO_CLIP_DETECT				 8 ---*/
    { slot_idx: SLOTIDX_DIALTONE,   BlockProto: BLK_PROTO_DIALTONE },
	{ slot_idx: SLOTIDX_SPECDIALTONE,   BlockProto: BLK_PROTO_SPECDIALTONE },
    { slot_idx: SLOTIDX_ALERTTONE,  BlockProto: BLK_PROTO_ALERT_TONE},
    { slot_idx: SLOTIDX_ALERTTONE,  BlockProto: BLK_PROTO_HOLD_ALERT_TONE},
    { slot_idx: SLOTIDX_BUSYTONE,   BlockProto: BLK_PROTO_BUSY_TONE},
    { slot_idx: SLOTIDX_FBBUSYTONE, BlockProto: BLK_PROTO_FALLBACK_BUSY_TONE},
    { slot_idx: SLOTIDX_MOH,        BlockProto: BLK_PROTO_HOLDTONE},
};

#define PREFIX    "isdn_"
#define PREFIX2    "support_"
#define SETSLOT   "set"
#define PARAMSLOT "param"
#define ROUTELIST "list"
#define PLCSET    "plc"
#define PHONE_HW  "phone_hw"
#define STATISTIK "stat"

#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++ 
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++ 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline) {
    char *p;
#if !defined(NDEBUG) | 1
    int flags, context;
    unsigned int sink_idx, src1_idx, src2_idx, param, param2;
#endif/*--- #if !defined(NDEBUG) ---*/
    /*--- DBG_ERR("isdn: '%s'\n", cmdline); ---*/
    p = strstr(cmdline, PREFIX);
    if(p) {
        p += sizeof(PREFIX) - 1;
    } else { 
        p = strstr(cmdline, PREFIX2);
        if(p) {
            p += sizeof(PREFIX2) - 1;
        }
    }
    CA_PRINTF("\n");
    if((p = strstr(cmdline, ROUTELIST))) {
        CA_PRINTF("\n");
        PCMRoute_ListRouting();
#if !defined(NDEBUG) | 1
    } else if((p = strstr(cmdline, SETSLOT))) {
        p += sizeof(SETSLOT) - 1;
        sscanf(p, "%x %x %x", &sink_idx, &src1_idx, &src2_idx);
        PCMRoute_SetTimeSlot(sink_idx, src1_idx, src2_idx); 
    } else if((p = strstr(cmdline, PARAMSLOT))) {
        p += sizeof(PARAMSLOT) - 1;
        sscanf(p, "%x %x %x", &sink_idx, &param, &param2);
        LOCAL_LOCK();
        context = PCMRoute_SetContext(2);
        PCMRoute_SetSlotCodecParam(sink_idx, param, param2);
        PCMRoute_SetContext(context);
        LOCAL_UNLOCK();
    } else if((p = strstr(cmdline, PLCSET))) {
        p += sizeof(PLCSET) - 1;
        sscanf(p, "%x %x", &sink_idx, &param);
        PCMRoute_PLC(sink_idx, param);
#if defined(USE_SUPPORT_DATA)
    } else if((p = strstr(cmdline, PHONE_HW))) {
        support_phone_hw_print( );
#endif
    } else if((p = strstr(cmdline, STATISTIK))) {
        pcmroute_statistic_disp((avm_get_clock(avm_clock_id_cpu)) / 2);
    } else {
        DBG_ERR(SETSLOT" \t<sink_idx> <src1_idx> <src2_idx>\n");
        DBG_ERR(PARAMSLOT" \t<sink_idx> <txparam> <rxparam>\n");
        DBG_ERR(PLCSET" \t<sink_idx> <on>\n");
        DBG_ERR(ROUTELIST" \n");
#endif/*--- #if !defined(NDEBUG) ---*/
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromBlockProto(unsigned int BlockProto) {
    unsigned int i;
    for(i = 0; i < sizeof(gDialToneMapper) / sizeof(struct _dialtonemapper); i++) {
        if(gDialToneMapper[i].BlockProto == BlockProto) {
            /*--- DBG_TRC("FPGA_SlotIdxFromBlockProto: Proto=%d -> idx=%x\n", BlockProto, gDialToneMapper[i].slot_idx); ---*/
            if(gDialToneMapper[i].slot_idx == SLOTIDX_ALERTTONE) {
                /*--- sonst nervende bis zu 4 Sekunden bis Alert-Tone kommt, da der index nach letzten Aufruf nicht resetet wurde ---*/
                if(PCMRoute_NumConnectedwithSrc(SLOTIDX_ALERTTONE, 0) == 0){
                    /*--- CA_PRINTF("Reset alert-index\n"); ---*/
                    alerttone_reset();
                }
            } else if(gDialToneMapper[i].slot_idx == SLOTIDX_FBBUSYTONE) {
                /*--- muss resetet werden, da evt. schon vorher unterbrochen - beim Neuaufsetzen nicht "mittendrin" beginnen ---*/
                fallbackbusytone_reset();
            }
            return gDialToneMapper[i].slot_idx;
        }
    }
    return PCMROUTE_NO_HANDLE;
}
/*--------------------------------------------------------------------------------*\
 * Falls das Protokoll ein ... _TONE dann hier den Rx auf entsprechenden SLOT_MULTISRC schalten
\*--------------------------------------------------------------------------------*/
void FPGA_SetTimeslotbyProto(unsigned int sink_idx, unsigned int Protocol, unsigned int LocalProto, unsigned int RestoreDuplex){
    unsigned int tone_idx;
    unsigned char Rx;
    if(sink_idx == PCMROUTE_NO_HANDLE || sink_idx == PCMROUTE_OFF){
        return;
    }
    /*--- ermittle tone_idx anhand des Protokolls ---*/
    tone_idx = FPGA_SlotIdxFromBlockProto(Protocol);
    if(PCMRoute_GetTimeSlot(sink_idx, &Rx, NULL)) {
        /*--- es existiert keine Connection: dieser Slot hoert auf sich selbst ---*/
        PCMRoute_SetTimeSlot(sink_idx, sink_idx, PCMROUTE_NO_HANDLE);
        DBG_TRC("FPGA_SetTimeslotbyProto: no Connection %x\n", sink_idx);
        if(RestoreDuplex) {
            /*--- wegen Nebenlaeufigkeit z.B. VOIP_Close(Wideband) und kein Settimeslot danach, dann wieder VOIP_Open(narrowband) ---*/
            /*--- falls slot_voip schon irgendwo als Quelle verbunden, dann hier duplex restaurieren ---*/
            PCMRoute_RestoreDuplexTimeSlot(sink_idx);    
        }
    } 
    if(tone_idx == PCMROUTE_NO_HANDLE) {
        DBG_TRC("FPGA_SetTimeslotbyProto: %x restore (Proto=%d)\n", sink_idx, Protocol);
        PCMRoute_RestoreRxTimeSlot(sink_idx);
    } else {
        DBG_TRC("FPGA_SetTimeslotbyProto: %x %x (Proto=%d/%d)\n", sink_idx, tone_idx, Protocol, LocalProto);
        PCMRoute_SetTimeSlot(sink_idx, tone_idx, PCMROUTE_NO_HANDLE);
    }
    if(LocalProto & ( 1 << CAP20_B1_Bit64)) {
        /*--- Clearchannel-Mode: EC aus ---*/
        PCMRoute_SetSlotFeatureParam(sink_idx, SLOT_NO_EC, SLOT_NO_EC);
    } else {
        PCMRoute_SetSlotFeatureParam(sink_idx, 0, SLOT_NO_EC);
    }
}
/*--------------------------------------------------------------------------------*\
 * Falls das Protokoll ein ... _TONE dann hier den Rx auf entsprechenden SLOT_MULTISRC schalten
 * Suche dabei Senke anhand von src_idx
\*--------------------------------------------------------------------------------*/
void FPGA_ReplaceTimeslotbyProto(unsigned int src_idx, unsigned int Protocol){
    unsigned int tone_idx;
    if(src_idx == PCMROUTE_NO_HANDLE || src_idx == PCMROUTE_OFF) {
        return;
    }
    /*--- ermittle tone_idx anhand des Protokolls ---*/
    tone_idx = FPGA_SlotIdxFromBlockProto(Protocol);
    if(tone_idx == PCMROUTE_NO_HANDLE) {
        DBG_TRC("FPGA_ReplaceTimeslotbyProto: %x -> %x (Proto=%d)\n", src_idx, src_idx, Protocol);
        PCMRoute_ReplaceRxTimeSlot(src_idx, src_idx);
    } else {
        DBG_TRC("FPGA_ReplaceTimeslotbyProto: %x -> %x (Proto=%d)\n", src_idx, tone_idx, Protocol);
        PCMRoute_ReplaceRxTimeSlot(tone_idx, src_idx);
    }
}
/*--------------------------------------------------------------------------------*\
 * Nur sinnvoll fuer Hardwarechannel
 * Setzt den Wideband-Mode G722 over ISDN
 * Mode: 0: aus
 * Mode: 1: an
\*--------------------------------------------------------------------------------*/
void FPGA_SetHwWidebandMode(unsigned int BChan, unsigned char Mode) {
    struct _blk_linkstruct *pblk_linkstruct = &gBlklink;
    unsigned int offset;

    if((BChan >= BCHAN_B_TE_FIRST) && (BChan <= BCHAN_B_TE_LAST)) {
        offset = BChan - BCHAN_B_TE_FIRST;
        pblk_linkstruct->slot_G722Wideband[offset] = Mode;
    } else if((BChan >= BCHAN_B_NT_FIRST) && (BChan <= BCHAN_B_NT_LAST)) {
        offset = BChan - BCHAN_B_NT_FIRST + N_TE_CTRLR;
        pblk_linkstruct->slot_G722Wideband[offset] = Mode;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(PCMROUTE_SUPPORT_G722_64)
unsigned int slot_g722usable(unsigned char slot_fpga) {
    struct _blk_linkstruct *pblk_linkstruct = &gBlklink;
    unsigned int offset;

    if((slot_fpga >= SLOT_IDX_FPGA_TE_FIRST) && (slot_fpga <= SLOT_IDX_FPGA_TE_LAST)) {
        offset = slot_fpga - BCHAN_B_TE_FIRST;
        return pblk_linkstruct->slot_G722Wideband[offset];
    } else if((slot_fpga >= SLOT_IDX_FPGA_NT_FIRST) && (slot_fpga <= SLOT_IDX_FPGA_NT_LAST)) {
        offset = slot_fpga - SLOT_IDX_FPGA_NT_FIRST + N_TE_CTRLR;
        return pblk_linkstruct->slot_G722Wideband[offset];
    }
    return 0;
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
/*-------------------------------------------------------------------------------------*\
 * Oeffnet den fpga-slot (wird verwendet, um DSP-Msg zu verschicken)
 * mode: 0 aus 
 * mode: 1 nur Empfangen 
 * mode: 2 RX/TX 
 * mode: verodert mit 0x80: inklusive Echocanceler (nicht für HDLC verwenden!)
\*-------------------------------------------------------------------------------------*/
STATIC void fpga_swopen(int slot_fpga, int mode, enum _slotparameter CodecParam) {
    struct _chan_message_voip Message;
    unsigned int chan;

    if((CodecParam & SLOT_FPGA) == 0) {
        /*--- kein Channel ueber PCM-Bus ---*/
        return;
    }
    chan = PCMRoute_GetRefChan(slot_fpga);
    if(chan >= logic_chan_MaxChan){
        DBG_ERR("fpga_swopen: false slot_fpga: %x chan: %x\n", slot_fpga, chan);
        return;
    }
    DBG_TRC_MSG("fpga_swopen: %s(%x) -> %s%s\n", gSlotTable[slot_fpga].Name, slot_fpga,
                                                (mode & ~(0x80)) == 0 ? "off " :
                                                (mode & ~(0x80)) == 1 ? "rcv " : "rxtx ",
                                                (mode & 0x80)  ? "DSP-EC on "  : ""
                                                 );
    Message.Chanx_16khz   = 0;
    Message.Reserved      = 0;
    Message.EchoCanceler  = (mode & 0x80) ? 1 : 0;
    Message.ManhattanChan = chan;
    Message.Config        = (mode & ~(0x80)) == 0 ? voip_chanx_off :
                            (mode & ~(0x80)) == 1 ? voip_chanx_8khz_only_rcv : voip_chanx_8khz;
    /*--- 16 KHz gibt es fuer transparente Channels nicht! ---*/
    if(((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP)) {
        /*--- nothing to change! ---*/
#if defined(PCMROUTE_SUPPORT_16KHZ)
#if defined(PCMROUTE_SUPPORT_G722_64)
    } else if(slot_g722usable(slot_fpga)) {
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_I722, SLOT_I722);
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#endif/*--- #if !defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    } else {
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_LIN, SLOT_LIN);
    }
    PCMRoute_SetSlotUserParam(slot_fpga, (unsigned char *)&Message, sizeof(Message));
    return;
}
/*--------------------------------------------------------------------------------*\
 * der Trigger vom UBIK2-Treiber: hier ist der eigentliche Router eingehängt
 * Kontext: tasklet
\*--------------------------------------------------------------------------------*/
void FPGA_PCMRouter(unsigned char *Msg, unsigned int len) {
    static unsigned int Period, XDU, OVR, MIPS_OVR;

#if defined(CONFIG_AVM_SIMPLE_PROFILING)
    avm_simple_profiling_log(avm_profile_data_type_func_begin, (unsigned int)FPGA_PCMRouter, 0);
#endif /*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
    PCMRoute(); /*--- hier erfolgt die Verschaltung entsprechend den TimeSloteinstellungen ! ---*/
    fpga_rxfree(FPGA_TE1B1); /*-- damit keine OVR kumuliert werden, wenn wir keine Daten abnehmen ---*/
	os_trigger_scheduler(); /*  Scheduler triggern */
    
    if(len) {
        struct _chan_message_dsptomips *pMsg = (struct _chan_message_dsptomips *)Msg; 
        if(pMsg->ulRxMask != (unsigned int)(-1)) {
            XDU         += pMsg->DSP_XDU &  0xFFFF;
            XDU         |= pMsg->DSP_XDU & ~0xFFFF; /*--- obere Bits sagt welche Slot ---*/
            OVR         += pMsg->DSP_OVR &  0xFFFF;
            MIPS_OVR    += pMsg->MIPS_OVR;
        }
        Period++;
        if(Period  >= 1250) {
            if(XDU || OVR || MIPS_OVR) {         /*--- alle 10 Sekunden ---*/
                CA_PRINTF("DSP: XDU=%u OVR=%u MIPS_OVR=%u\n",  XDU, OVR, MIPS_OVR);
                XDU = 0, OVR = 0, MIPS_OVR = 0;
                Period = 0;
            }
        }
    }
#if defined(CONFIG_AVM_SIMPLE_PROFILING)
    avm_simple_profiling_log(avm_profile_data_type_func_end, (unsigned int)FPGA_PCMRouter, 0);
#endif /*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
}
/*--------------------------------------------------------------------------------*\
 * Callback - Aufruf aus Routercontext 
 * Der Router teilt mit, das sich die Verschaltung geaendert hat
 * Hier gilt: source1_idx, source2_idx: PCMROUTE_NO_HANDLE (0xFF): keine Quellen für Senke -> komplett auschalten
 *            sink_idx == source1_idx (+ source2_idx aus): Hoeren auf sich selbst (also nur Rx an: Horch-Modus)
 * hwcross_possible: sagt ob eine exklusive Verschaltung zwischen sink_idx und source1_idx existiert,
 *                   also ein Hw-Cross-Switch moeglich waere
 * Beispiele:   idx 0xFF 0xFF     -> Rx/Tx fuer idx ausschalten
 *              idx idx 0xFF      -> Tx fuer idx aus, Rx an
 *              idx idx2 0xFF     -> Rx/Tx an
 * Beim EC wird auf beide Quelle und Senke geschaut, ob angeschaltet werden soll
\*--------------------------------------------------------------------------------*/
void FPGA_Switch(struct _user_settimeslotparam *user_slotparam) {
    unsigned int sink_idx, source1_idx, source2_idx, hwcross_possible;
    enum _slotparameter CodecParam_src1, CodecParam_src2, CodecParam_sink;
    unsigned int SwSinkMode, SwSrcMode, TxOn, RxOn;

    sink_idx         = user_slotparam->sink_idx; 
    source1_idx      = user_slotparam->source1_idx;
    source2_idx      = user_slotparam->source2_idx;
    hwcross_possible = user_slotparam->hwcross_possible;
    CodecParam_sink  = user_slotparam->sink_idx_txcodecparam;
    CodecParam_src1  = user_slotparam->source1_idx_rxcodecparam;
    CodecParam_src2  = user_slotparam->source2_idx_rxcodecparam;
    RxOn             = user_slotparam->hwrcv_on;
    TxOn             = user_slotparam->hwsend_on;
    SwSinkMode = 0x82;

    DBG_ERR("{%s} %x %x %x sw=%x(%x %x %x)%s%s%s\n", __func__,  sink_idx, 
                                                                              source1_idx, 
                                                                              source2_idx, 
                                                                              SwSinkMode, 
                                                                              CodecParam_sink, 
                                                                              CodecParam_src1, 
                                                                              CodecParam_src2, 
                                                                              hwcross_possible ? " hwcross_possible" : "",
                                                                              TxOn ? " tx" : "", RxOn ? " rx" : ""
                                                                              );
    /*--- falls nicht nur auf sich selbst hoert ---*/
    if(TxOn == 0) {
        DBG_TRC_SWITCH("{%s} %s\n", __func__, RxOn ? "rcv only" : "all off");
        /*--- kann nur rcv oder AUS sein ---*/
        fpga_swopen(sink_idx, RxOn ? 1 : 0, CodecParam_sink);
        return;
    }
    if((source1_idx != PCMROUTE_NO_HANDLE) && !(CodecParam_src1 & SLOT_MULTISRC)) {
        SwSrcMode = 0x82;
        if(CodecParam_src1 & SLOT_NO_EC) {
            SwSrcMode &= ~0x80; /*--- kein EC ---*/
        }
        /*--- evtl. Hw-Cross dieser Quelle muss natuerlich auch aufgehoben werden + Kanal-Open mit maximaler Einstellung ---*/
        DBG_TRC_SWITCH("{%s} src1 open: %x mode=%x param=%x\n", __func__, source1_idx, SwSrcMode, CodecParam_src1);
        fpga_swopen(source1_idx, SwSrcMode, CodecParam_src1);
    }
    if((source2_idx != PCMROUTE_NO_HANDLE) && !(CodecParam_src2 & SLOT_MULTISRC)) {
        SwSrcMode = 0x82;
        if(CodecParam_src2 & SLOT_NO_EC) {
            SwSrcMode &= ~0x80; /*--- kein EC ---*/
        }
        /*--- evtl. Hw-Cross dieser Quelle muss natuerlich auch aufgehoben werden + Kanal-Open mit maximaler Einstellung ---*/
        DBG_TRC_SWITCH("{%s} src2 open: %x mode=%x param=%x\n", __func__, source2_idx, SwSrcMode, CodecParam_src2);
        fpga_swopen(source2_idx, SwSrcMode, CodecParam_src2);
    }
    if(CodecParam_sink & SLOT_NO_EC) {
        SwSinkMode &= ~0x80; /*--- kein EC ---*/
    }
    DBG_TRC_SWITCH("{%s} sink open: %x mode=%x param=%x\n", __func__, sink_idx, SwSinkMode, CodecParam_sink);
    fpga_swopen(sink_idx, SwSinkMode, CodecParam_sink);
}
/*--------------------------------------------------------------------------------*\
 * Callback - Aufruf aus Routercontext
 * fuer BCHAN (DTMF_SINK_SCAN)
\*--------------------------------------------------------------------------------*/
void mipsdtmf_ind(unsigned char slot_idx, unsigned char dtmf){
    unsigned int BChan;
    BChan = FPGA_BChanFromSlotIdx(slot_idx);
    if(BChan != BCHAN_MAX) {
        DBG_TRC("mipsdtmf_ind: slot_idx: %x -> BChan %x '%c'\n", slot_idx, BChan, dtmf);
        DTMF_Indication(BChan, dtmf);
        return;
    }
    DBG_ERR("mipsdtmf_ind: false slot_idx: %x %c\n", slot_idx, dtmf);
}
/*-------------------------------------------------------------------------------------*\
 * von der Blockebene aufrufen
\*-------------------------------------------------------------------------------------*/
unsigned int FPGA_Init(void) {
    struct _chan_configmessage_dsptomips_fw116 *fwversion;
    unsigned int Timeout;
    if(gBlklink.LinkHandle) {
        return 1;
    }
    LOCAL_LOCKINIT();
    DBG_TRC("%s()\n", __func__);
    /*--- Router initialisieren ---*/
    PCMRoute_Init(NULL, 0, NULL, NULL); /*--- Initialisierung ---*/
    PCMRoute_Init(gSlotTable, sizeof(gSlotTable) / sizeof(struct _slotentry), 
                    FPGA_Switch,
                    mipsdtmf_ind);
    /*--- Router starten ---*/
    gBlklink.LinkHandle = ubik2_ul_register_pcmrouter(FPGA_PCMRouter);
    init_calltrough_entry(gBlklink.Calltrough);
    for(Timeout = 0; Timeout < 150; Timeout++) {
        /*--- wenn wir Fw-Version bekommen haben, dann laufen die DSP-Irqs, sonst ist sowieso panic angesagt ---*/
        ubik2_ul_dspfwversion_pcmrouter(&fwversion);
        if(fwversion){
            break;
        }
        set_current_state(TASK_UNINTERRUPTIBLE);
        schedule_timeout(HZ / 100);
    }
    CA_PRINTF("DSP-Fw: Version 3.%c%c%c%c EC=%u DTMF=%u Slots=%u BChan=%u(Analog=%u) DChan=%u Fifo=%u\n",
            (fwversion->svnVersion >> 24) & 0xFF,
            (fwversion->svnVersion >> 16) & 0xFF,
            (fwversion->svnVersion >> 8)  & 0xFF,
            (fwversion->svnVersion >> 0)  & 0xFF,
            fwversion->MaxEcChan,
            fwversion->MaxDTMFChan,
            fwversion->MaxCodecChan,
            fwversion->MaxBChan,
            fwversion->MaxAnalogChan,
            fwversion->MaxCodecChan - fwversion->MaxBChan,
            fwversion->FifoSize
            );
    ubik2_ul_register_cmdline(cmdlineparse);
    return gBlklink.LinkHandle ? 0 : 1;
}
/*--------------------------------------------------------------------------------*\
 * von der Blockebene aufrufen
\*--------------------------------------------------------------------------------*/
void FPGA_Deinit(void) {
    unsigned int flags;
    if(gBlklink.LinkHandle) {
        LOCAL_LOCK();
        ubik2_ul_release_pcmrouter(gBlklink.LinkHandle);
        gBlklink.LinkHandle = NULL;
        PCMRoute_Exit();
        LOCAL_UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
 * slot_blk:  Slot der Blockebene d.h. IMMER die Anbindung an dem CAPI-Stack
 *            Nur hier ist die Aenderung der Codec-Parameter sinnvoll (da verschiedene
 *            Ziel/Quellformate: HDLC, PCM, LIN, LIN16)
 * Aussnahme: LIN16 fuer Nebenstellen die Aenderung erfolgt in FPGA-Switch()
\*--------------------------------------------------------------------------------*/
STATIC void set_codec_param_by_proto(unsigned int slot_blk, unsigned int slot_fpga, unsigned int Protocol) { 
    unsigned int ec = 1;
    DBG_ERR("set_codec_param_by_proto: slot_blk=%x slot_fpga=%x Protocol %d\n", slot_blk, slot_fpga, Protocol);
    if(Protocol == BLK_PROTO_TRANSP_LINEAR) {
        /*--- Blockebene mit 8 KHz ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN, SLOT_LIN);
    } else if(Protocol == BLK_PROTO_TRANSP) {
#if defined(PLC)
        /*--- von Blockebene Daten bereits linear/ Sende an Blockebene aber weitherhin 8 Bit PCM !  ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_PCM, SLOT_LIN);
#else/*--- #if defined(PLC) ---*/
        /*--- Blockebene mit 8 KHz ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_PCM, SLOT_PCM);
#endif/*--- #else ---*//*--- #if defined(PLC) ---*/
    } else if(Protocol == BLK_PROTO_HDLC) {
        /*--- Blockebene mit 8 KHz PCM UND EC des FPGA-Channels aus ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_PCM, SLOT_PCM);
        ec = 0;
#if defined(PCMROUTE_SUPPORT_16KHZ)
    } else if(Protocol == BLK_PROTO_TRANSP_LINEAR16KHZ){
        /*--- Blockebene mit 16 KHz ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN16, SLOT_LIN16);
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    }
    PCMRoute_SetSlotFeatureParam(slot_blk, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    if((slot_fpga != PCMROUTE_NO_HANDLE)) {
        PCMRoute_SetSlotFeatureParam(slot_fpga, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    }
}
/*--------------------------------------------------------------------------------*\
 * Codec entsprechend lokalem Protokoll einschleifen
 * slot_blk:  hier wird die Codec eingeschleift 
\*--------------------------------------------------------------------------------*/
static void set_codec_param_by_localproto(unsigned int slot_blk,unsigned int slot_fpga, struct _blockinst *pchan_inst) {
#if defined(PCMROUTE_SUPPORT_CODECS)
    unsigned int LocalB1_Protocol;
    void *codec_specificparam;
    unsigned int ec = 1;
    struct _capicodec_openparam param; 
    memset(&param, 0, sizeof(param));
    LocalB1_Protocol    = pchan_inst->LocalProto;
    codec_specificparam = pchan_inst->codec_specificparam;

    DBG_ERR("set_codec_param_by_localproto: slot_blk=%x rxlen=%d txlen=%d %p\n", slot_blk, pchan_inst->rxblocksize, pchan_inst->txblocksize, codec_specificparam);
    if((LocalB1_Protocol & (1 << CAP20_B1_Bit64))) {
        /*--- ClearChannel-Mode: Ec aus, PCM-Mode ---*/
        ec = 0;
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_PCM, SLOT_PCM);
    } else if((LocalB1_Protocol & (1 << CAP20_B1_T30))) {
        if((LocalB1_Protocol & 0x1) == 0) {
            /*--- wir empfangen ein Fax ---*/
            param.FromSrc_MaxInDataSize  = 0;                 /*---- Handshaking wird ohne Stack gemacht ---*/
            param.FromSrc_MaxOutDataSize = LIN_TRANSFER_SIZE; /*--- Handshaking-Daten gehen linear raus ---*/
            param.FromSrc_InSlotParam    = SLOT_CODEC;
            param.FromSrc_OutSlotParam   = SLOT_LIN;

            param.ToSink_MaxInDataSize   = LIN_TRANSFER_SIZE; /*---- T30-Daten von der Faxquelle ---*/
            param.ToSink_MaxOutDataSize  = pchan_inst->rxblocksize;    /*--- SFF-Daten zum Stack ---*/
            param.ToSink_InSlotParam     = SLOT_LIN; 
            param.ToSink_OutSlotParam    = SLOT_CODEC;
            param.codec_specificparam          = codec_specificparam;
            /*--- Fall: T30 Input soll in SFF gewandelt werden ---*/
            /*--- zur Senke (Blockebene)  Daten an Blockebene als Pakete, von Blockebene nichts ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_CODEC, SLOT_CODEC);
            /*--- Codec in die Senke einschleifen ---*/
            PCMRoute_SetCODEC(slot_blk, capicodec_T30_to_sff, &param);
        } else {
            /*--- wir senden ein Fax ---*/
            param.FromSrc_MaxInDataSize  = pchan_inst->txblocksize;        /*---- die SFF-Daten ---*/
            param.FromSrc_MaxOutDataSize = LIN_TRANSFER_SIZE;     /*--- T30-Daten gehen linear raus ---*/
            param.FromSrc_InSlotParam    = SLOT_CODEC;
            param.FromSrc_OutSlotParam   = SLOT_LIN;

            param.ToSink_MaxInDataSize   = LIN_TRANSFER_SIZE;    /*---- T30-Daten von der Faxquelle ---*/
            param.ToSink_MaxOutDataSize  = 0;                    /*--- keine Daten zum Stack ---*/
            param.ToSink_InSlotParam     = SLOT_LIN; 
            param.ToSink_OutSlotParam    = SLOT_CODEC;
            param.codec_specificparam          = codec_specificparam;
            /*--- Fall: T30 Input soll in SFF gewandelt werden ---*/
            /*--- zur Senke (Blockebene)  Daten an Blockebene als Pakete, von Blockebene nichts ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_CODEC, SLOT_CODEC);
            /*--- Codec in die Senke einschleifen ---*/
            PCMRoute_SetCODEC(slot_blk, capicodec_sff_to_T30, &param);
        }
        ec = 0;
    } else if((LocalB1_Protocol & (1 << CAP20_B1_CAPICODEC))) {
        /*--- Decoder konfigurieren: ---*/
        param.FromSrc_MaxInDataSize  = pchan_inst->txblocksize;
        param.FromSrc_MaxOutDataSize = LIN_TRANSFER_SIZE;
        param.FromSrc_InSlotParam    = SLOT_CODEC;
        param.FromSrc_OutSlotParam   = SLOT_LIN;
        /*--- Encoder konfigurieren: ---*/
        param.ToSink_MaxInDataSize   = LIN_TRANSFER_SIZE;
        param.ToSink_MaxOutDataSize  = pchan_inst->rxblocksize;
        param.ToSink_InSlotParam     = SLOT_LIN; 
        param.ToSink_OutSlotParam    = SLOT_CODEC;
        /*--- Fall: Codec-Input soll in LIN gewandelt werden ---*/
        /*--- zur Senke (Blockebene)  Daten an/von Blockebene als Pakete ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_CODEC, SLOT_CODEC);
        /*--- Codec in die Senke einschleifen ---*/
        PCMRoute_SetCODEC(slot_blk, capicodec_flexible, &param);
    }
    PCMRoute_SetSlotFeatureParam(slot_blk, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    if((slot_fpga != PCMROUTE_NO_HANDLE)) {
        PCMRoute_SetSlotFeatureParam(slot_fpga, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt aus BChan PCM-Router-Slot-Idx fuer FPGA und BLK
 * (soweit moeglich)
\*--------------------------------------------------------------------------------*/
void FPGA_SlotIdxFromBChan(unsigned int BChan, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk){
    unsigned char fpga, blk, offset;
    if((BChan >= BCHAN_B_TE_FIRST) && (BChan <= BCHAN_B_TE_LAST)) {
        offset = BChan - BCHAN_B_TE_FIRST;
        fpga = SLOT_IDX_FPGA_TE_FIRST  + offset;
        blk  = SLOT_IDX_BCHAN_TE_FIRST + offset;
        /*--- DBG_TRC("FPGA_SlotIdxFromBChan: TE-BChan=%x fpga=%x blk=%x\n", BChan, fpga, blk); ---*/
    } else if((BChan >= BCHAN_B_NT_FIRST) && (BChan <= BCHAN_B_NT_LAST)) {
        offset =  BChan - BCHAN_B_NT_FIRST;
        fpga = SLOT_IDX_FPGA_NT_FIRST  + offset;
        blk  = SLOT_IDX_BCHAN_NT_FIRST + offset;
        /*--- DBG_TRC("FPGA_SlotIdxFromBChan: NT-BChan=%x fpga=%x blk=%x\n", BChan, fpga, blk); ---*/
    } else if((BChan >= BCHAN_B_VOIP_FIRST) && (BChan <= BCHAN_B_VOIP_LAST)) {
        offset = BChan - BCHAN_B_VOIP_FIRST;
        fpga = SLOT_IDX_FPGA_VOIP_FIRST  + offset;
        blk  = SLOT_IDX_BCHAN_VOIP_FIRST + offset;
        /*--- DBG_TRC("FPGA_SlotIdxFromBChan: VOIP-BChan=%x fpga=%x blk=%x\n", BChan, fpga, blk); ---*/
    } else if((BChan >= BCHAN_B_VOIP_FIRST_) && (BChan <= BCHAN_B_VOIP_LAST_)) {
        offset = BChan - BCHAN_B_VOIP_FIRST_;
        fpga = SLOT_IDX_BCHAN_VOIP_FIRST  + offset;
        blk  = SLOT_IDX_BCHAN_VOIP_FIRST_ + offset;
        /*--- DBG_TRC("FPGA_SlotIdxFromBChan: SIPLOOP-VOIP-BChan=%x fpga=%x blk=%x\n", BChan, fpga, blk); ---*/
    } else {
        fpga = blk = PCMROUTE_NO_HANDLE;
    }
    if(slot_idx_fpga) *slot_idx_fpga = fpga;
    if(slot_idx_blk)  *slot_idx_blk  = blk;
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt BChan aus slot_idx
 * (soweit moeglich)
 * slot_idx: FPGA-Slotidx ODER BlockSlot-Idx
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_BChanFromSlotIdx(unsigned char slot_idx) {
    struct _slotentry *pslot = &gSlotTable[slot_idx];
    if(slot_idx >= sizeof(gSlotTable) / sizeof(gSlotTable[0])) {
        return NO_CHAN;
    }
    if(pslot->rxCodecParam & SLOT_FPGA) {
        unsigned int BChan = 0;
        unsigned int slot_idx_fpga, slot_idx_blk;
        /*--- wir muessen komplementaeren slot_idx_fpga suchen ---*/
        for(;;) {
            FPGA_SlotIdxFromBChan(BChan, &slot_idx_fpga, &slot_idx_blk);
            if(slot_idx_fpga == PCMROUTE_NO_HANDLE) {
                break;
            }
            if(slot_idx_fpga == slot_idx) {
                return BChan;
            }
            BChan++;
        }
        return NO_CHAN;
    }
    return pslot->RefChan;
}
/*--------------------------------------------------------------------------------*\
 *  Calltrough:
 *        +---------+           DTMF-Scan +--------------------+
 *        | Anrufer |-------------------> | Telefonapplikation | 
 *        |         |<-------+<-----------|                    | (z.B. VOIP1_: 0x18)
 *        |         |        ^   "tuuut"  +--------------------+
 *        |         |        |            +--------------------+    
 *        |         |        +------------| Zielkanal          |
 *        |         |-------------------->|                    | (z.B. VOIP2: 0x11, TE: 0x0 )
 *        +---------+                     +--------------------+
 *    (z.B. VOIP1: 0x10)
 *
 *   - Anrufer TE -> Ziel TE:
 *     muss nicht explizit erkannt werden: zusaetzliche Verbindung von Telefonapplikation BCHAN_TE <-> FPGA_TE durch FPGA_Open(0x0-0x7)
 *     Wird dann im Delic einfach auf den PCM-Bus "aufaddiert" / Daten werden nach oben geliefert
 *
 *   - Anrufer TE -> Ziel VOIP: 
 *     muss nicht explizit erkannt werden: zusaetzliche Verbindung von Telefonapplikation BCHAN_TE <-> FPGA_TE durch FPGA_Open(0x0-0x7)
 *     Wird dann im Delic einfach auf den PCM-Bus "aufaddiert" / Daten werden nach oben geliefert
 *
 *   - Anfrufer VOIP -> Ziel TE oder VOIP: 
 *     FPGA_Open auf den virtuellen VOIP-Channels (0x18 - 0x1F) von Telefonapplikation, wobei der Rx-Slot (NUR VOIP: 0x10 - 0x17) dem Anrufer entspricht.
 *     Der Adder kann dabei NICHT im Delic verwendet, da dieser keine Verbindung zu den virtuellen VOIP-Channels hat,
 *     d.h. es wird der Adder im PCM-Router verwendet.
 *
 * Beispiele: 
 * Calltrough TE -> TE:
 * keine Calltrough-Erkennung noetig
 * 0x0 <-> 0x20    0x0 Telefonapplikation mit Anrufer-TE (0x0) verbinden
 * + vebunden:
 * der Delic routet dann noch: 0x0 (Anrufer-TE) <-> 0x1 (Ziel-TE)
 *
 * Calltrough TE -> VOIP:
 * keine Calltrough-Erkennung noetig
 * 0x0 <-> 0x20    0x0 Telefonapplikation mit Anrufer-TE (0x0) verbinden
 * + verbunden:
 * 0x10 <-> 0x30  (VOIP-Ziel zum Delic routen)
 * der Delic routet dann noch: 0x0 (Anrufer-TE) <-> 0x10 (Ziel-VOIP)
 *
 * Calltrough VOIP -> VOIP:   
 *    0x18 <- 0x10 
 *    0x10 <- 0x11 0x18 
 *    0x30 <-> 0x10  (VOIP-Anrufer mit Hw-Channel)
 *    + verbunden:   
 *    0x11 <-> 0x31  (VOIP-Ziel mit Hw-Channel)
 *    -> durch Routing im Delic bedeutet dies letzlich 0x10 <-> 0x11
 *
 * Calltrough VOIP -> TE
 *    0x18 <- 0x10 
 *    0x10 <- 0x11 0x18 
 *    0x30 <-> 0x10  (Anrufer mit Hw-Channel)
 *    + vebunden: kein Eintrag da der VOIP-Channel (0x10) direkt im Delic 
\*--------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*\
 * Anfrufer VOIP -> Ziel TE oder VOIP: 
 * BChan_ta     Telefonapplikation
 * BChan_caller Anrufer
 *
 * FPGA_Open auf den virtuellen VOIP-Channels (0x18 - 0x1F) von Telefonapplikation , wobei der Rx-Slot (NUR VOIP: 0x10 - 0x17) dem Anrufer entspricht.
 * Der Adder kann dabei NICHT im Delic verwendet, da dieser keine Verbindung zu den virtuellen VOIP-Channels hat,
 * d.h. es wird der Adder im PCM-Router verwendet.
\*--------------------------------------------------------------------------------*/
STATIC void set_calltrough_from_voipcaller(struct _blk_linkstruct *pblk_linkstruct, unsigned int BChan_ta, unsigned int BChan_caller) {
    unsigned int slot_ct, slot_ta;
    struct _Calltrough *pCalltrough;
    assert(BChan_ta != BChan_caller);
    pCalltrough = get_free_calltrough_entry(pblk_linkstruct->Calltrough, BChan_ta);
    if(pCalltrough == NULL) {
        assert(0);
        return;
    }
    FPGA_SlotIdxFromBChan(BChan_ta, NULL, &slot_ta);
    FPGA_SlotIdxFromBChan(BChan_caller, NULL, &slot_ct);  /*--- der Anrufer ist ein VOIP-Channel: es muss der Blockchannel (BHCAN_VOIP) verwendet werden ---*/
    DBG_TRC_CT("set_calltrough_from_voipcaller(%x) idx %x -> %x\n", BChan_ta, slot_ta, slot_ct);
    pCalltrough->slot_ct_idx = slot_ct;
    pCalltrough->slot_ta_idx = slot_ta;
    PCMRoute_SetTimeSlot(slot_ta, slot_ct, PCMROUTE_NO_HANDLE); /*--- Telefonapplikation bekommt Daten des Anrufers  ---*/
    PCMRoute_SetTimeSlot(slot_ct, PCMROUTE_NO_HANDLE, slot_ta); /*--- Telefonapplikation sendet an den Anrufer per Rx2 ---*/
}
/*--------------------------------------------------------------------------------*\
 * ret = 0: gefunden und entfernt
\*--------------------------------------------------------------------------------*/
STATIC int delete_calltrough(struct _blk_linkstruct *pblk_linkstruct, unsigned int BChan) {
    struct _Calltrough *pCalltrough;

    pCalltrough = get_calltrough_entry(pblk_linkstruct->Calltrough, BChan);
    if(pCalltrough == NULL) {
        return 1;
    }
    DBG_TRC_CT("delete_calltrough(%x): Calltrough exist: delete adder to %x\n", BChan, pCalltrough->slot_ct_idx);
    PCMRoute_SetTimeSlot(pCalltrough->slot_ct_idx,  PCMROUTE_NO_HANDLE, PCMROUTE_OFF);
    PCMRoute_SetTimeSlot(pCalltrough->slot_ta_idx,  PCMROUTE_OFF, PCMROUTE_OFF);
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
    PCMRoute_PLC(pCalltrough->slot_ct_idx, 0);
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
    free_calltrough_entry(pCalltrough);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Oeffnet von der Blockebene einen BChan
 * RetVal = 0: ok
 * LocalProtocol: lokale Codecs (z.B. Fax)
\*-------------------------------------------------------------------------------------*/
unsigned int FPGA_Open(unsigned int BChan, unsigned int RxSlot, unsigned int TxSlot, unsigned int Protocol, unsigned int LocalProtocol) {
    struct _blk_linkstruct *pblk_linkstruct = &gBlklink;
    unsigned int slot_fpga, slot_blk, tone_idx, offset;
    struct _blockinst *pchan_inst = getchan_inst(BChan);

    DBG_TRC( "FPGA_Open(%x):%x/%x Protocol=%d(LocalProto:%x)\n", BChan, RxSlot, TxSlot, Protocol, LocalProtocol);
    if(pchan_inst == NULL) {
        DBG_ERR("FPGA_Open: error: Bchan %d\n", BChan);
        return 1;
    }
    pchan_inst->LocalProto = LocalProtocol; 
    FPGA_SlotIdxFromBChan(BChan, &slot_fpga, &slot_blk);
    if(BChan >= BCHAN_B_VOIP_FIRST_  && BChan <= BCHAN_B_VOIP_LAST_) {
        offset = BChan - BCHAN_B_VOIP_FIRST_;
        if(RxSlot != BChan) {
            /*--- Calltrough:  Anrufer merken bzw. wenn Anrufer schon offen gleich adder anschalten ---*/
            set_calltrough_from_voipcaller(pblk_linkstruct, BChan, RxSlot);
        } else {
            /*--- SIP-LOOP ---*/
            gBlklink.slot_SIPLoop[offset]           = 1;
            DBG_TRC("FPGA_Open(%x): SIP_Loop-Chan idx  %x <-> %x\n", BChan, slot_fpga, slot_blk);
            PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_NO_HANDLE);
            PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
        }
        if(LocalProtocol) {
            set_codec_param_by_localproto(slot_blk, PCMROUTE_NO_HANDLE, pchan_inst);
        } else {
            set_codec_param_by_proto(slot_blk, PCMROUTE_NO_HANDLE, Protocol);
        }
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
        if(LocalProtocol & (1 << CAP20_B1_T30)) {
            PCMRoute_PLC(slot_blk, 2);
        } else if(LocalProtocol & (1 << CAP20_B1_Bit64)) {
            /*--- ClearChannel-Mode: PLC aus ---*/
            PCMRoute_PLC(slot_blk, 0);
        } else if((Protocol != BLK_PROTO_HDLC)){
            PCMRoute_PLC(slot_blk, 1);
        } else {
            PCMRoute_PLC(slot_blk, 0);
        }
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
    } else if(BChan >= BCHAN_B_VOIP_FIRST  && BChan <= BCHAN_B_VOIP_LAST) {
        /*--- normal VOIP ---*/
        offset = BChan - BCHAN_B_VOIP_FIRST;
        if(RxSlot != BChan) {
            /*--- der HwVOIP-Channel wir mittels RxSlot gesetzt---*/
            FPGA_SlotIdxFromBChan(RxSlot, &slot_fpga, NULL);
            DBG_TRC("FPGA_Open(%x): HwVOIP-Channel from RxSlot idx %x <-> %x\n", BChan, slot_fpga, slot_blk);
        } else {
            DBG_TRC("FPGA_Open(%x): HwVOIP-Chan idx  %x <-> %x\n", BChan, slot_fpga, slot_blk);
        }
        if(LocalProtocol) {
            set_codec_param_by_localproto(slot_blk, slot_fpga, pchan_inst);
        } else {
            set_codec_param_by_proto(slot_blk, slot_fpga, Protocol); /*--- lokales Protokoll fuer die Quelle aktivieren ---*/
        }
        /*--- Normales Routen der VOIP-Channels zum Delic ---*/
        PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_NO_HANDLE);
        PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
        FPGA_SetTimeslotbyProto(slot_blk, Protocol, LocalProtocol, 1); /*--- Daten/Toene zur Blockebene ---*/
        FPGA_ReplaceTimeslotbyProto(slot_blk, Protocol); /*--- Daten/Toene zur Senke von diesen Blockebenenslot ---*/
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
        if(LocalProtocol & (1 << CAP20_B1_T30)) {
            PCMRoute_PLC(slot_blk, 2);
        } else if(LocalProtocol & (1 << CAP20_B1_Bit64)) {
            /*--- ClearChannel-Mode: PLC aus ---*/
            PCMRoute_PLC(slot_blk, 0);
        } else if((Protocol != BLK_PROTO_HDLC)){
            PCMRoute_PLC(slot_blk, 1);
        } else {
            PCMRoute_PLC(slot_blk, 0);
        }
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
    } else {
        if(RxSlot != BChan) {
            /*--- der Hw-Channel wird mittels RxSlot gesetzt---*/
            FPGA_SlotIdxFromBChan(RxSlot, &slot_fpga, NULL);
            DBG_TRC("FPGA_Open(%x): Hw-Channel from RxSlot idx %x <-> %x\n", BChan, slot_fpga, slot_blk);
        } else {
            DBG_TRC("FPGA_Open(%x): HW-Chan idx  %x <-> %x\n", BChan, slot_fpga, slot_blk);
        }
        if(LocalProtocol) {
            set_codec_param_by_localproto(slot_blk, slot_fpga, pchan_inst);
        } else {
            set_codec_param_by_proto(slot_blk, slot_fpga, Protocol); /*--- lokales Protokoll fuer die Quelle aktivieren ---*/
        }
        tone_idx = FPGA_SlotIdxFromBlockProto(Protocol);
        PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_NO_HANDLE);
        PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
        if(tone_idx != PCMROUTE_NO_HANDLE) {
            PCMRoute_SetTimeSlot(slot_fpga, tone_idx, PCMROUTE_NO_HANDLE);
            PCMRoute_SetTimeSlot(slot_blk, tone_idx, PCMROUTE_NO_HANDLE);
        }
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
        if(LocalProtocol & (1 << CAP20_B1_T30)) {
            PCMRoute_PLC(slot_blk, 2);
        } else if(LocalProtocol & (1 << CAP20_B1_Bit64)) {
            /*--- ClearChannel-Mode: PLC aus ---*/
            PCMRoute_PLC(slot_blk, 0);
        } else if((Protocol != BLK_PROTO_HDLC)){
            PCMRoute_PLC(slot_blk, 1);
        } else {
            PCMRoute_PLC(slot_blk, 0);
        }
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * PLC, CODEC-Ressourcen freigeben
\*--------------------------------------------------------------------------------*/
static void reset_plccodec(unsigned char sink, unsigned char rx1, unsigned char rx2) {
    unsigned char tab[3];
    int i;
    tab[0] = sink, tab[1] = rx1, tab[2] = rx2;
    for(i = 0; i < 3; i++) {
        if(tab[i] != PCMROUTE_NO_HANDLE) {
            PCMRoute_SetCODEC(tab[i], capicodec_off, NULL);
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
            PCMRoute_PLC(tab[i], 0);
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
        }
    }
}
/*-------------------------------------------------------------------------------------*\
  Schliesst von der Blockebene einen BChan
  FromHold: wird benoetigt für HOLD 
  es wird die Verbindung nicht komplett beendet sondern nur der Multislot entfernt
  (FromHold vom BLK_Activate) 
\*-------------------------------------------------------------------------------------*/
void FPGA_Close(unsigned int BChan, unsigned int FromHold) {
    struct _blk_linkstruct *pblk_linkstruct = &gBlklink;
    unsigned int slot_fpga, slot_blk, offset;
    unsigned char Rx1, Rx2;

    FPGA_SlotIdxFromBChan(BChan, &slot_fpga, &slot_blk);
    DBG_TRC("FPGA_Close(%x): %s slot_fpga %x slot_blk %x\n", BChan, FromHold ? "FromHold" : "", slot_fpga, slot_blk);
    if(BChan >= BCHAN_B_VOIP_FIRST && BChan <= BCHAN_B_VOIP_LAST) {
        offset = BChan - BCHAN_B_VOIP_FIRST;
        if(FromHold) {
            /*--- ein evtl. SLOT_MULTISRC kriegt seinen alten Slot wieder nach HOLD-Retrieve ---*/
            DBG_TRC("FPGA_Close(%x): restore slot after hold\n", BChan, slot_blk);
            PCMRoute_RestoreRxTimeSlot(slot_blk);
            return;
        } 
        if(gBlklink.slot_SIPLoop[offset]) {
            /*--- Nebenlaeufigkeit:  SIP-Loop aufgebaut, aber asychrones Close vom voipd zerstoert SIP-Loop-Connection !! ---*/
            DBG_TRC("FPGA_Close(%x): SIP-Loop exist -> set slot only to silence %x\n", BChan, slot_blk);
            PCMRoute_SetTimeSlot(slot_blk, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE); /*--- auf Ruhe schalten  ---*/
            return;
        }
    } else if(BChan >= BCHAN_B_VOIP_FIRST_ && BChan <= BCHAN_B_VOIP_LAST_) {
        offset = BChan - BCHAN_B_VOIP_FIRST_;
        gBlklink.slot_SIPLoop[offset]   = 0;
    }
    if(delete_calltrough(pblk_linkstruct, BChan) == 0) {
        /*--- war Calltrough -> nur Telefonapplikation austragen ---*/
        return;
    }
    /*--- all disconnect ---*/
    PCMRoute_GetTimeSlot(slot_blk, &Rx1, &Rx2);
    PCMRoute_SetTimeSlot(slot_blk,  PCMROUTE_OFF, PCMROUTE_OFF);
    PCMRoute_SetTimeSlot(slot_fpga, PCMROUTE_OFF, PCMROUTE_OFF);
    reset_plccodec(slot_blk, Rx1, Rx2);
    PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN, SLOT_LIN);
#if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC)
    PCMRoute_PLC(slot_blk, 0);
#endif/*--- #if !defined(PLC) && defined(PCMROUTE_SUPPORT_PLC) ---*/
}
/*--------------------------------------------------------------------------------*\
 * DTMF-Abbildung wie im Stack
 * Das Filtern passiert immer nur Richtung Blockebene
\*--------------------------------------------------------------------------------*/
void DTMF_Listen( unsigned int BChan, unsigned int Listen){
    int slot_blk;
    FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
    DBG_ERR("[blk]DTMF_Listen(%x,%d) -> slot_blk %x\n", BChan, Listen, slot_blk);
    PCMRoute_DTMFListen(slot_blk, Listen, 1);
}
/*--------------------------------------------------------------------------------*\
 * Das Filtern passiert immer nur Richtung Blockebene
\*--------------------------------------------------------------------------------*/
void DTMF_InbandDTMFbehandlung(unsigned int BChan, unsigned int loeschen){
    int slot_blk;
    FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
    DBG_ERR("[blk]DTMF_InbandDTMFbehandlung(%x,%d) -> slot_blk %x\n", BChan, loeschen, slot_blk);
    PCMRoute_DTMFListen(slot_blk, 1, 1 | 1 << (loeschen ? 1 : 0));
}
/*-------------------------------------------------------------------------------------*\
    Veranlasst das Senden von DTMF Signalen (0..9,*,#,A..D)

    Parameter:
        BChan             B-Kanal
        ToneDuration      länge des Tons  (in ms, default: 40)
        GapDuration       länge der Pause (in ms, default: 40)
        DTMFCharacters    Zeiger auf Zeichen (acsii codiert)
        LenOfCharacters   Anzahl der zu sendenden Zeichen

    return:
        FALSE alles ok
        TRUE  keine DTMF codierbaren Zeichen
\*-------------------------------------------------------------------------------------*/
unsigned int DTMF_SendDigits(
        unsigned int          BChan,
        unsigned int          ToneDuration,
        unsigned int          GapDuration,
        unsigned char __far  *DTMFCharacters,
        unsigned              len){
	unsigned i;
    int slot_blk;
    unsigned char Rx1, Rx2;
    FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
    /*--- die Senke fuer den DTMF ist natuerlich die hierzu gehoerende Quelle ---*/
    if(PCMRoute_GetTimeSlot(slot_blk, &Rx1, &Rx2)) {
	    return 1;
    }
    DBG_ERR("[blk]DTMF_SendDigits(%x, slot_blk: %x to %02x %02x len: %d: '%s')\n", BChan, slot_blk, Rx1, Rx2, len, DTMFCharacters);
	for( i = 0; i < len; i++ ) {
        if( (DTMFCharacters[i] >= '0' &&  DTMFCharacters[i] <= '9' )
	     || ( DTMFCharacters[i] >= 'A' &&  DTMFCharacters[i] <= 'D' )
	     ||	DTMFCharacters[i] == '#' ||  DTMFCharacters[i] == '*' );
	    else return( 1 );
	}
	for( i = 0; i < len; i++ ) {
        if(Rx1 != PCMROUTE_NO_HANDLE) PCMRoute_DTMFGen(Rx1, DTMFCharacters[i], 0);
        if(Rx2 != PCMROUTE_NO_HANDLE) PCMRoute_DTMFGen(Rx2, DTMFCharacters[i], 0); /*--- fuer Durchwahl: die Daten muessen zur Telefonapplikation! ---*/
    }
    return 0;
}
