/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/delay.h>

#include <linux/string.h>

#include <linux/pcmlink_ul.h>
#include <linux/pcmroute.h>
#include <linux/avm_debug.h>

#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#if defined(CONFIG_AVM_SIMPLE_PROFILING) 
#include <linux/avm_profile.h>
#endif/*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING)  ---*/
#include "ab_cpu.h"
#include "lower.h"
#include "critical.h"
#include "debug.h"
#include "ab_debug.h"
#include "capidef.h"
#include "analogab.h"
#include "v23pcm.h"
#include "ab_fpga.h"
#include "blk_priv.h"
#include "blk.h"
#include "hdlc.h"
#include "pots.h"
#include "pcmroute_tg.h"
#include "analog.h"
#include <linux/capi_oslib.h>

#if defined(PCMROUTE_SUPPORT_CODECS)
#include <linux/capi_codec.h>                   /*--- benoetigt Codectreiber! ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

/*--- #undef NDEBUG ---*/
/*--- #define FPGA_DEBUG_IO  ---*/

#if !defined(NDEBUG)
#define DBG_ERR(arg...)  CA_PRINTF(arg)   
#else/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg...)
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

/*--- #define DBG_TRC(arg...) ---*/
#define DBG_TRC                DBG_ERR 
#define DBG_TRC_HW(arg...)                  /*--- HW-Manipulation ---*/
/*--- #define DBG_TRC_HW             DBG_ERR ---*/
/*--- #define DBG_TRC_MSG(arg...)                  ---*//*--- Msg-Manipulation ---*/
#define DBG_TRC_MSG            DBG_ERR
#define DBG_TRC_SWITCH(arg...)
/*--- #define DBG_TRC_SWITCH         DBG_ERR ---*/

#if !defined(NDEBUG)
/*--- Tracen der Daten zum DSP ---*/
#endif/*--- #if !defined(NDEBUG) ---*/

#define ARRAY_EL(a) (sizeof(a) / sizeof(a[0]))
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _blk_linkstruct {
    spinlock_t avm_isdn_lock;
#define LOCAL_LOCKINIT()                spin_lock_init(&gBlklink.avm_isdn_lock)
#define LOCAL_LOCK()                    spin_lock_irqsave(&gBlklink.avm_isdn_lock, flags)
#define LOCAL_UNLOCK()                  spin_unlock_irqrestore(&gBlklink.avm_isdn_lock, flags)
    void *         LinkHandle;
    unsigned int   LocalDTMFScan;               /*--- DTMF's lokal scannen ---*/
    char           cDTMF[FPGA_MAXCHAN];
    unsigned char  FirstDECTChannel;
    unsigned char  MaxDECTChannel;
    unsigned char  ChannelCtrlTrigger;
#define MAX_ECCHAN_TO_USE                  7
    unsigned short DSP_EC;                      /*--- Information wievel DSP-EC's existieren ---*/
    unsigned short HOST_EC;                     /*--- Information wievel HOST-EC's existieren ---*/
    short          DSP_EC_Count;                /*--- Information wievel DSP-EC's aktuell verwendet ---*/
    short          HOST_EC_Count;               /*--- Information wievel MIPS-EC's aktuell verwendet ---*/
    unsigned char  ECChan[FPGA_MAXCHAN];        /*--- Information welcher EC (MIPS: 2/DSP: 1) gerade verwendet wird) ---*/
    unsigned char  slot_Callthrough[2];         /*--- CallTrough-Aufloesung erfolgt erst beim FPGA_Close() ---*/
    unsigned char  slot_SIPLoop[5];             /*--- SIPLoop merken wegen Nebenläufigkeit ---*/
    unsigned int   slot_SIPLoopProto[5];        /*--- SIPLoopProto von VOIP  ---*/
    unsigned int   LeasedLineBChan[5];          /*--- ignoriere nachfolgendes SetTimeSlot ---*/
    unsigned int   SniffBChan[5];
    unsigned int   HwCrossOff;
    unsigned int   EC_Config;                   /*--- konfigurierbar: EC-Probleme durch Ausschalten des HwCross (->EC an) beheben ---*/
    unsigned int   InitDone;
    unsigned int   HwSupport;                   /*--- 0: VOIP-Anlage, d.h. nur MINI/VOIP faehig ---*/
    void          *DbgHandle;
#if defined(CONFIG_AVM_POWER)
    void          *PowerHandle;
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    void  *DectControlHandle;
    unsigned char loopbuffer[MAX_ROUTING_BUFFERSIZE];
    unsigned short looplen;
};
static struct _blk_linkstruct gBlklink;

/*--- #include "driver.h" ---*/
extern void os_trigger_scheduler(void);

static int fpga_swopen(int slot_fpga, int mode, enum _slotparameter CodecParam);
static inline void codecs_on(unsigned int on);
static inline void fpga_codecrxtxon(unsigned int HwCodecRegister, unsigned int RxOn, unsigned int TxOn);
/*--------------------------------------------------------------------------------*\
 * Daten von der Blockebene zum FPGA/Blockebene (SIPLOOP)
\*--------------------------------------------------------------------------------*/
unsigned short blk_rxget(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned char **buf){
    struct _blockchan_inst *pchan_inst = getchan_inst(RefChan);
    unsigned int txbuffer_len;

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
    switch(RefChan) {
        case BCHAN_D:
        case BCHAN_DNT:
            pchan_inst->txbuffer_prepared = pchan_inst->hdlc_txbuffer; 
            txbuffer_len      = DKANAL_TRANSFER_SIZE;
            hdlc_tx(pchan_inst->HDLCCodec, pchan_inst->hdlc_txbuffer, 1, txbuffer_len);
            *buf = pchan_inst->txbuffer_prepared; 
#if 0
            {
            unsigned int i;
            unsigned char *p = *buf;
            for(i = 0; i < 16; i++) {
                if(p[i] != 0xFF) {
                    CA_PRINTF("%s-Chan tx %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x \n",
                               RefChan == BCHAN_DNT ? "DNT" : "DTE", p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7],
                               p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15]);
                    break;
                }
            }
            }
#endif
            break;
        default:
            if(pchan_inst->Proto == BLK_PROTO_HDLC) {
                pchan_inst->txbuffer_prepared = pchan_inst->hdlc_txbuffer; 
                txbuffer_len      = PCM_TRANSFER_SIZE;
                /*--- Daten als softhdlc'd zerkruemmelt rausschicken ---*/
                hdlc_tx(pchan_inst->HDLCCodec, pchan_inst->hdlc_txbuffer, 1, txbuffer_len);
                *buf = pchan_inst->txbuffer_prepared; 
            } else {
                /*--- das Protokoll bestimmt wie gross das Datenpacket zum Aufsammeln(Codec)/versenden ist ---*/
                txbuffer_len = (pchan_inst->Proto == BLK_PROTO_TRANSP_LINEAR)      ? LIN_TRANSFER_SIZE : 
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
                if(txbuffer_len) {
                    txbuffer_len = Block_Tx(RefChan, (char **)&pchan_inst->txbuffer_prepared, txbuffer_len);
#if defined(CAPIOSLIB_CHECK_LATENCY)
                    capi_parse_timestamp(RefChan, (char *)__func__, pchan_inst->txbuffer_prepared, txbuffer_len);
#endif/*--- #if defined(CAPOSLIB_CHECK_LATENCY) ---*/
                }
                *buf = pchan_inst->txbuffer_prepared;
            }
            break;
    }
    return txbuffer_len;
}
#if !defined(NDEBUG)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void blk_rxfree(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan){
    struct _blockchan_inst *pchan_inst = getchan_inst(RefChan);

    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }
    pchan_inst->txbuffer_prepared = NULL; 
}
#else /*--- #if !defined(NDEBUG) ---*/
#define blk_rxfree     NULL
#endif/*--- #else  ---*//*--- #if !defined(NDEBUG) ---*/

/*--- Es ist gewaehrleistet, das nach dem alloc sofort das zugehoerige txput kommt - also ein Buffer ausreichend ---*/
static unsigned char RxBuffer[4096 + 256];
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *blk_txalloc(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused))){
    return RxBuffer;
}
/*--------------------------------------------------------------------------------*\
 * Daten an die Blockebene
\*--------------------------------------------------------------------------------*/
void blk_txput(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan, unsigned short len){
    struct _blockchan_inst *pchan_inst = getchan_inst(RefChan);
    if(pchan_inst == NULL) {
        assert(pchan_inst != NULL);
        return;
    }
    switch(RefChan) {
        case BCHAN_D:
        case BCHAN_DNT:
#if 0
            {
            unsigned int i;
            unsigned char *p = RxBuffer;
            for(i = 0; i < len; i++) {
                if(p[i] != 0xFF) {
                    CA_PRINTF("%s-Chan rx %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x %x \n",
                               RefChan == BCHAN_DNT ? "DNT" : "DTE", p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7],
                               p[8], p[9], p[10], p[11], p[12], p[13], p[14], p[15]);
                    break;
                }
            }
            }
#endif
            hdlc_rx(pchan_inst->HDLCCodec, RxBuffer, 1, len);
            break;
        default:
            if(pchan_inst->Active && (pchan_inst->Proto == BLK_PROTO_HDLC)) {
                hdlc_rx(pchan_inst->HDLCCodec, RxBuffer, 1, len);
            } else if(len){
#if defined(CAPIOSLIB_CHECK_LATENCY)
                capi_generate_timestamp(RefChan, RxBuffer, len);
#endif/*--- #if defined(CAPIOSLIB_CHECK_LATENCY) ---*/
                Block_Rx(RefChan, RxBuffer, len, 0);
            }
            break;
    }
}
/*--------------------------------------------------------------------------------*\
 * Inband Signalisierung von POTS detektieren
\*--------------------------------------------------------------------------------*/
void pots_tuutfilter(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned int RxCodecParam __attribute__((unused)), unsigned char *buf, unsigned short len){
    assert((RxCodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_LIN);
    Test_POTS_CLIP_And_Busy( 0, 0, buf, len / sizeof(short)); /*-- Anzahl der Samples ---*/
}

#define fpga_rxfree    pcmlink_ul_rxfree_slotdata_pcmrouter
#define fpga_rxget     pcmlink_ul_rxget_slotdata_pcmrouter
#define fpga_txput     pcmlink_ul_txput_slotdata_pcmrouter
#define fpga_txalloc   pcmlink_ul_txalloc_slotdata_pcmrouter
#define fpga_userset   (void (*)(unsigned char, unsigned int , unsigned char *))pcmlink_ul_setslotparam_pcmrouter

#define INVAL_REF        ( (unsigned int)(-1))

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char *loop_txalloc(unsigned char slot_idx __attribute__((unused)),  unsigned int ul_chan __attribute__((unused))){
    return gBlklink.loopbuffer;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void loop_txput(unsigned char slot_idx __attribute__((unused)), unsigned int ul_chan __attribute__((unused)), unsigned short len __attribute__((unused))){
    gBlklink.looplen = len;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned short loop_rxget(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), unsigned char **buf __attribute__((unused))){
    *buf = gBlklink.loopbuffer;
    /*--- printk("<%d>", gBlklink.looplen); ---*/
    return gBlklink.looplen;
}

struct _slotentry gSlotTable[] = {
 /*--- die FPGA-Channel ---*/
 /*0x00 */ { Name: "SLIC1       ", RefChan: FPGA_SLIC1,   rxCodecParam: SLOT_FPGA | SLOT_LIN,                                txCodecParam: SLOT_FPGA | SLOT_LIN,                                rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x01 */ { Name: "SLIC2       ", RefChan: FPGA_SLIC2,   rxCodecParam: SLOT_FPGA | SLOT_LIN,                                txCodecParam: SLOT_FPGA | SLOT_LIN,                                rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x02 */ { Name: "TE_B1       ", RefChan: FPGA_TEB1,    rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x03 */ { Name: "TE_B2       ", RefChan: FPGA_TEB2,    rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x04 */ { Name: "NT_B1       ", RefChan: FPGA_NTB1,    rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x05 */ { Name: "NT_B2       ", RefChan: FPGA_NTB2,    rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_QUANT | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x06 */ { Name: "POTS        ", RefChan: FPGA_POTS,    rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_POTS  | SLOT_NO_EC,      txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_POTS  | SLOT_NO_EC,      rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset,  userfilter: pots_tuutfilter},
 /*--- die Blockebene ---*/
 /*0x07 */ { Name: "BCHAN_TMP   ", RefChan: BCHAN_TMP,    rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x08 */ { Name: "BCHAN_B1    ", RefChan: BCHAN_B1,     rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x09 */ { Name: "BCHAN_B2    ", RefChan: BCHAN_B2,     rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0A */ { Name: "BCHAN_B1_   ", RefChan: BCHAN_B1_,    rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0B */ { Name: "BCHAN_B2_   ", RefChan: BCHAN_B2_,    rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0C */ { Name: "BCHAN_B1NT  ", RefChan: BCHAN_B1NT,   rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0D */ { Name: "BCHAN_B2NT  ", RefChan: BCHAN_B2NT,   rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0E */ { Name: "BCHAN_POTS  ", RefChan: BCHAN_POTS,   rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x0F */ { Name: "BCHAN_VOIP1 ", RefChan: BCHAN_VOIP1,  rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x10 */ { Name: "BCHAN_VOIP2 ", RefChan: BCHAN_VOIP2,  rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x11 */ { Name: "BCHAN_VOIP3 ", RefChan: BCHAN_VOIP3,  rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x12 */ { Name: "BCHAN_VOIP4 ", RefChan: BCHAN_VOIP4,  rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x13 */ { Name: "BCHAN_VOIP5 ", RefChan: BCHAN_VOIP5,  rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x14 */ { Name: "BCHAN_VOIP1_", RefChan: BCHAN_VOIP1_, rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x15 */ { Name: "BCHAN_VOIP2_", RefChan: BCHAN_VOIP2_, rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x16 */ { Name: "BCHAN_VOIP3_", RefChan: BCHAN_VOIP3_, rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x17 */ { Name: "BCHAN_VOIP4_", RefChan: BCHAN_VOIP4_, rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x18 */ { Name: "BCHAN_VOIP5_", RefChan: BCHAN_VOIP5_, rxCodecParam: SLOT_LIN,                                            txCodecParam: SLOT_LIN,                                            rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
  /*--- die FPGA-Channel (D-Kanal) ---*/
 /*0x19 */ { Name: "D_TE        ", RefChan: FPGA_TED,     rxCodecParam: SLOT_FPGA | SLOT_TRANSP,                             txCodecParam: SLOT_FPGA | SLOT_TRANSP,                             rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x1A */ { Name: "D_NT        ", RefChan: FPGA_NTD,     rxCodecParam: SLOT_FPGA | SLOT_TRANSP,                             txCodecParam: SLOT_FPGA | SLOT_TRANSP,                             rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
  /*--- die Blockebene (D-Kanal) ---*/
 /*0x1B */ { Name: "BCHAN_D     ", RefChan: BCHAN_D,      rxCodecParam: SLOT_TRANSP,                                         txCodecParam: SLOT_TRANSP,                                         rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*0x1C */ { Name: "BCHAN_DNT   ", RefChan: BCHAN_DNT,    rxCodecParam: SLOT_TRANSP,                                         txCodecParam: SLOT_TRANSP,                                         rxfree_slotdata:  blk_rxfree,   rxget_slotdata: blk_rxget,  txalloc_slotdata: blk_txalloc,  txput_slotdata: blk_txput },
 /*---  Tongeneratoren ---*/
 /*0x1D */ { Name: "DIALTONE    ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: dialtone_rxfree_slotdata,         rxget_slotdata: dialtone_rx_getslotdata },
 /*0x1E */ { Name: "ALERTTONE   ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: alerttone_rxfree_slotdata,        rxget_slotdata: alerttone_rx_getslotdata },
 /*0x1F */ { Name: "BUSYTONE    ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: busytone_rxfree_slotdata,         rxget_slotdata: busytone_rx_getslotdata},
 /*0x20 */ { Name: "FBBUSYTONE  ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: fallbackbusytone_rxfree_slotdata, rxget_slotdata: fallbackbusytone_rx_getslotdata},
 /*0x21 */ { Name: "TONE425     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tone425_rxfree_slotdata,          rxget_slotdata: tone425_rx_getslotdata},
 /*0x22 */ { Name: "TONE450     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tone450_rxfree_slotdata,          rxget_slotdata: tone450_rx_getslotdata},
 /*0x23 */ { Name: "TONEMIXED   ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: tonemixed_rxfree_slotdata,        rxget_slotdata: tonemixed_rx_getslotdata},
 /*0x24 */ { Name: "SILENCE     ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC  },
 /*0x25 */ { Name: "MOH         ", RefChan: INVAL_REF,    rxCodecParam: SLOT_PCM | SLOT_MULTISRC,  rxfree_slotdata: moh_rxfree_slotdata,              rxget_slotdata: moh_rx_getslotdata},
 /*0x26 */ { Name: "SPECDIALTONE", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: specialdialtone_rxfree_slotdata,  rxget_slotdata: specialdialtone_rx_getslotdata },
 /*0x27 */ { Name: "WAKEUPTONE  ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: wakeup_rxfree_slotdata,           rxget_slotdata: wakeup_rx_getslotdata },
 /*0x28 */ { Name: "FAST_BSYTONE", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: fastbusytone_rxfree_slotdata,     rxget_slotdata: fastbusytone_rx_getslotdata },
 /*0x29 */ { Name: "SITONE      ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: sitone_rxfree_slotdata,           rxget_slotdata: sitone_rx_getslotdata },
 /*0x2A */ { Name: "POSQUIT_HN  ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: posquit_rxfree_slotdata,          rxget_slotdata: posquit_rx_getslotdata },
 /*0x2B */ { Name: "NEGQUIT_HN  ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: negquit_rxfree_slotdata,          rxget_slotdata: negquit_rx_getslotdata },
/*---  Clip ---*/
 /*0x2C */ { Name: "V23         ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN | SLOT_MULTISRC,  rxfree_slotdata: PCMRoute_v23_rxfree_slotdata,     rxget_slotdata: PCMRoute_v23_rx_getslotdata},
/*---  DECT ---*/
 /*0x2D */ { Name: "DECT1       ", RefChan: FPGA_DECT1,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2E */ { Name: "DECT2       ", RefChan: FPGA_DECT2,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x2F */ { Name: "DECT3       ", RefChan: FPGA_DECT3,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x30 */ { Name: "DECT4       ", RefChan: FPGA_DECT4,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x31 */ { Name: "DECT5       ", RefChan: FPGA_DECT5,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*0x32 */ { Name: "DECT6       ", RefChan: FPGA_DECT6,   rxCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL | SLOT_DECTFILTER_AVAIL, txCodecParam: SLOT_FPGA | SLOT_LIN | SLOT_G722_AVAIL, rxfree_slotdata:  fpga_rxfree,  rxget_slotdata: fpga_rxget, txalloc_slotdata: fpga_txalloc, txput_slotdata: fpga_txput, user_slotparam: fpga_userset},
 /*---  MINI ---*/
 /*0x33 */ { Name: "MINI1       ", RefChan: FPGA_MINI1,   rxCodecParam: SLOT_LIN,   txCodecParam: SLOT_LIN, rxfree_slotdata:  fpga_rxfree,   rxget_slotdata: fpga_rxget,  txalloc_slotdata: fpga_txalloc,  txput_slotdata: fpga_txput },
 /*0x34 */ { Name: "MINI2       ", RefChan: FPGA_MINI2,   rxCodecParam: SLOT_LIN,   txCodecParam: SLOT_LIN, rxfree_slotdata:  fpga_rxfree,   rxget_slotdata: fpga_rxget,  txalloc_slotdata: fpga_txalloc,  txput_slotdata: fpga_txput },
 /*0x35 */ { Name: "MINI3       ", RefChan: FPGA_MINI3,   rxCodecParam: SLOT_LIN,   txCodecParam: SLOT_LIN, rxfree_slotdata:  fpga_rxfree,   rxget_slotdata: fpga_rxget,  txalloc_slotdata: fpga_txalloc,  txput_slotdata: fpga_txput },
 /*0x36 */ { Name: "LOOP        ", RefChan: INVAL_REF,    rxCodecParam: SLOT_LIN,   txCodecParam: SLOT_LIN, rxfree_slotdata:  NULL,          rxget_slotdata: loop_rxget,  txalloc_slotdata: loop_txalloc,  txput_slotdata: loop_txput },
};
/*--------------------------------------------------------------------------------*\
 * Wird heruntermodifiziert, wenn DSP-Fw und/oder Bitfile nur 8 Khz unterstuetzen
\*--------------------------------------------------------------------------------*/
struct _slotmapper {
    unsigned char slot_idx_fpga;    /*--- Tabelleneintrag entsprechend gSlotTable: FPGA-Slot ---*/
    unsigned char slot_idx_blk;     /*--- Tabelleneintrag entsprechend gSlotTable: Blockebenen-Slot ---*/
    unsigned char BChan;            /*--- Mapping auf BChan ---*/
    unsigned char FPGAChan;         /*--- Mapping auf FPGAChan ---*/
    unsigned char RxTxSlot;         /*--- physikalisches Mapping RxTxSlot (Svens Notation) i.d.R. identisch mit BChan (ausser Slics/D-Kanal) ! ---*/
    unsigned char HwLoopRegister;   /*--- Hw-Register ---*/   
#define CROSSLOOP_OFFSET    3       /*--- beim UR8 sind unteren 3 Slots nicht fuer Crosswitch geeignet (Address + Datum) ---*/
    unsigned char HwLoopBitOffset;  /*--- Unterscheidung untere 4 Bit: B1, B2 obere 4 Bit: LoopNmb ---*/
    unsigned char HwCodecRegister;  /*--- HwCodecRegister ---*/   
    unsigned char SwMode;           /*--- Mode 0 1 2 - verodert mit 0x80 (EC) 0x40, (16 KHz) und 0x20 (G722), 0x10 G722-ISDN ---*/
    unsigned char WidebandMode;     /*--- Mode: 0 aus 1 an ---*/
} gSlotMapper[] = {
    { slot_idx_fpga: PCMROUTE_NO_HANDLE,   slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_MAXCHAN, BChan: 0xFF,            RxTxSlot: 0xFF },    /*--- don't touch ---*/
    { slot_idx_fpga: PCMROUTE_OFF,         slot_idx_blk: PCMROUTE_OFF,          FPGAChan: FPGA_MAXCHAN, BChan: 0xFF,            RxTxSlot: OFFTIMESLOT },    /*--- Ausschalten ---*/
    /*--- alle BCHAN (+ DKanal!) hinter der ein Hw-Channel steht: ---*/
    { slot_idx_fpga: SLOTIDX_SLIC1,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_SLIC1,   BChan: 0xFF,            RxTxSlot: 0x80,       HwCodecRegister: REG_CODEC_SLIC1, HwLoopRegister: REG_CODEC_SLIC1, HwLoopBitOffset: ((1 + CROSSLOOP_OFFSET) << 4), SwMode: 0x82 },
    { slot_idx_fpga: SLOTIDX_SLIC2,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_SLIC2,   BChan: 0xFF,            RxTxSlot: 0x81,       HwCodecRegister: REG_CODEC_SLIC2, HwLoopRegister: REG_CODEC_SLIC2, HwLoopBitOffset: ((2 + CROSSLOOP_OFFSET) << 4), SwMode: 0x82 },
    { slot_idx_fpga: SLOTIDX_NT_B1,        slot_idx_blk: SLOTIDX_BCHAN_B1NT,    FPGAChan: FPGA_NTB1,    BChan: BCHAN_B1NT,      RxTxSlot: BCHAN_B1NT, HwLoopRegister: REG_PCM_CTRL_NT, HwLoopBitOffset: 0 |  ((5 + CROSSLOOP_OFFSET)    << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_NT_B2,        slot_idx_blk: SLOTIDX_BCHAN_B2NT,    FPGAChan: FPGA_NTB2,    BChan: BCHAN_B2NT,      RxTxSlot: BCHAN_B2NT, HwLoopRegister: REG_PCM_CTRL_NT, HwLoopBitOffset: 1 |  ((6 + CROSSLOOP_OFFSET)    << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_POTS,         slot_idx_blk: SLOTIDX_BCHAN_POTS,    FPGAChan: FPGA_POTS,    BChan: BCHAN_POTS,      RxTxSlot: BCHAN_POTS, HwCodecRegister: REG_CODEC_POTS, HwLoopRegister: REG_CODEC_POTS, HwLoopBitOffset: ((0 + CROSSLOOP_OFFSET)    << 4) , SwMode: 0x82},
    { slot_idx_fpga: SLOTIDX_TE_B1,        slot_idx_blk: SLOTIDX_BCHAN_B1,      FPGAChan: FPGA_TEB1,    BChan: BCHAN_B1,        RxTxSlot: BCHAN_B1,   HwLoopRegister: REG_PCM_CTRL_TE, HwLoopBitOffset: 0 | ((3 + CROSSLOOP_OFFSET )   << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_TE_B2,        slot_idx_blk: SLOTIDX_BCHAN_B2,      FPGAChan: FPGA_TEB2,    BChan: BCHAN_B2,        RxTxSlot: BCHAN_B2,   HwLoopRegister: REG_PCM_CTRL_TE, HwLoopBitOffset: 1 | ((4 + CROSSLOOP_OFFSET )   << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_TE_B1,        slot_idx_blk: SLOTIDX_BCHAN_B1_,     FPGAChan: FPGA_TEB1,    BChan: BCHAN_B1_,       RxTxSlot: 0xFF,       HwLoopRegister: REG_PCM_CTRL_TE, HwLoopBitOffset: 0 | ((3 + CROSSLOOP_OFFSET )   << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_TE_B2,        slot_idx_blk: SLOTIDX_BCHAN_B2_,     FPGAChan: FPGA_TEB2,    BChan: BCHAN_B2_,       RxTxSlot: 0xFF,       HwLoopRegister: REG_PCM_CTRL_TE, HwLoopBitOffset: 1 | ((4 + CROSSLOOP_OFFSET )   << 4), SwMode: 0x82 | 0x10},
    { slot_idx_fpga: SLOTIDX_D_TE,         slot_idx_blk: SLOTIDX_BCHAN_D,       FPGAChan: FPGA_TED,     BChan: BCHAN_D,         RxTxSlot: 0xFF, SwMode: 0x2 },
    { slot_idx_fpga: SLOTIDX_D_NT,         slot_idx_blk: SLOTIDX_BCHAN_DNT,     FPGAChan: FPGA_NTD,     BChan: BCHAN_DNT,       RxTxSlot: 0xFF, SwMode: 0x2 },
    /*--- definitiv kein EC fuer DECT (moderne DECT-Geraete: 45 dB Daempfung gefordert)  ---*/
    { slot_idx_fpga: SLOTIDX_DECT1,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT1,   BChan: BCHAN_DECT1,     RxTxSlot: BCHAN_DECT1, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 5 | ((9 + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    { slot_idx_fpga: SLOTIDX_DECT2,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT2,   BChan: BCHAN_DECT2,     RxTxSlot: BCHAN_DECT2, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 6 | ((0xA + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    { slot_idx_fpga: SLOTIDX_DECT3,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT3,   BChan: BCHAN_DECT3,     RxTxSlot: BCHAN_DECT3, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 7 | ((0xB + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    { slot_idx_fpga: SLOTIDX_DECT4,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT4,   BChan: BCHAN_DECT4,     RxTxSlot: BCHAN_DECT4, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 0 | ((0x0 + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    { slot_idx_fpga: SLOTIDX_DECT5,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT5,   BChan: BCHAN_DECT5,     RxTxSlot: BCHAN_DECT5, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 0 | ((0x0 + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    { slot_idx_fpga: SLOTIDX_DECT6,        slot_idx_blk: PCMROUTE_NO_HANDLE,    FPGAChan: FPGA_DECT6,   BChan: BCHAN_DECT6,     RxTxSlot: BCHAN_DECT6, HwLoopRegister: REG_PCM_CTRL_DECT, HwLoopBitOffset: 0 | ((0x0 + CROSSLOOP_OFFSET) << 4), SwMode: 0x2 | 0x20, WidebandMode: 0},
    /*--- VOIP-Channel, die auch per SetTimeslot aufgerufen werden: virtuelle FPGA-Slots_idx ---*/
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP1,  slot_idx_blk: SLOTIDX_BCHAN_VOIP1,   FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP1, RxTxSlot: BCHAN_VOIP1},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP2,  slot_idx_blk: SLOTIDX_BCHAN_VOIP2,   FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP2, RxTxSlot: BCHAN_VOIP2},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP3,  slot_idx_blk: SLOTIDX_BCHAN_VOIP3,   FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP3, RxTxSlot: BCHAN_VOIP3},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP4,  slot_idx_blk: SLOTIDX_BCHAN_VOIP4,   FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP4, RxTxSlot: BCHAN_VOIP4},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP5,  slot_idx_blk: SLOTIDX_BCHAN_VOIP5,   FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP5, RxTxSlot: BCHAN_VOIP5},
    /*--- alle BCHAN für SIP-Loops - virtuelle FPGA-Slots_idx ---*/
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP1_, slot_idx_blk: SLOTIDX_BCHAN_VOIP1_,  FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP1_, RxTxSlot: BCHAN_VOIP1_},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP2_, slot_idx_blk: SLOTIDX_BCHAN_VOIP2_,  FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP2_, RxTxSlot: BCHAN_VOIP2_},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP3_, slot_idx_blk: SLOTIDX_BCHAN_VOIP3_,  FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP3_, RxTxSlot: BCHAN_VOIP3_},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP4_, slot_idx_blk: SLOTIDX_BCHAN_VOIP4_,  FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP4_, RxTxSlot: BCHAN_VOIP4_},
    { slot_idx_fpga: SLOTIDX_BCHAN_VOIP5_, slot_idx_blk: SLOTIDX_BCHAN_VOIP5_,  FPGAChan: FPGA_MAXCHAN, BChan: BCHAN_VOIP5_, RxTxSlot: BCHAN_VOIP5_},
    /*--- die Standleitung ---*/
    { slot_idx_fpga: PCMROUTE_NO_HANDLE, slot_idx_blk: SLOTIDX_BCHAN_TMP,   FPGAChan: FPGA_MAXCHAN,     BChan: BCHAN_TMP,   RxTxSlot: 0xFF}
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _dialtonemapper {
    unsigned char slot_idx;    /*--- Tabelleneintrag entsprechend gSlotTable ---*/
    unsigned char BlockProto;       /*--- Mapping auf BChan ---*/
} gDialToneMapper[] = {
/*--- #define BLK_PROTO_CLIP_DETECT				 8 ---*/
    { slot_idx: SLOTIDX_DIALTONE,   BlockProto: BLK_PROTO_DIALTONE },
	{ slot_idx: SLOTIDX_SPECDIALTONE,   BlockProto: BLK_PROTO_SPECDIALTONE },
    { slot_idx: SLOTIDX_ALERTTONE,      BlockProto: BLK_PROTO_ALERT_TONE},
    { slot_idx: SLOTIDX_ALERTTONE,      BlockProto: BLK_PROTO_HOLD_ALERT_TONE},
    { slot_idx: SLOTIDX_BUSYTONE,       BlockProto: BLK_PROTO_BUSY_TONE},
    { slot_idx: SLOTIDX_FBBUSYTONE,     BlockProto: BLK_PROTO_FALLBACK_BUSY_TONE},
    { slot_idx: SLOTIDX_MOH,            BlockProto: BLK_PROTO_HOLDTONE},
    { slot_idx: SLOTIDX_FASTBUSYTONE,   BlockProto: BLK_PROTO_FAST_BUSY_TONE},
    { slot_idx: SLOTIDX_SITONE,         BlockProto: BLK_PROTO_SITONE}
};
#define SETSLOT   "set"
#define PARAMSLOT "param"
#define REGISTER  "reg"
#define SWOPEN    "open"
#define ROUTELIST "list"
#define HWCROSS   "hwcross"
#define ECCONFIG  "ecconfig"
#define MIPSDTMF  "mipsdtmf"
#define DSPEC     "dspec"
#define HOSTEC    "hostec"
#define ECMODE    "ec"
#define PLCSET    "plc"
#define DTMFGEN   "dtmf"
#define EQUALIZE  "eq"
#define LOOP      "loop"
#define COUNTRY  "country"
#define FPGA_DISPLAY(a) CA_PRINTF("%s\t(%02x)\t: %08x\n",#a, a, pcmlink_ul_readregister(a))
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++ 
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++ 

extern unsigned char Troja_Country;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused))) {
    char *p;
#if !defined(NDEBUG) | 1
    unsigned long flags;
    int context;
    unsigned int sink_idx, src1_idx, src2_idx, param, param2, reg, val = 0;
    unsigned char tone;
    int gain = 0;
#endif/*--- #if !defined(NDEBUG) ---*/
    /*--- DBG_ERR("isdn: '%s'\n", cmdline); ---*/
    DBG_ERR("\n");
    if((p = strstr(cmdline, ROUTELIST))) {
        p += sizeof(ROUTELIST) - 1;
        param = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &param);
        if(param != (unsigned int)-1) {
            PCMRoute_SetDebug(param);
        }
        CA_PRINTF("\n");
        PCMRoute_ListRouting();
        if(gBlklink.DSP_EC_Count) {
            char txtbuf[64];
            txtbuf[0] = 0;
            for(val = 0; val < FPGA_MAXCHAN; val++) {
                if(gBlklink.ECChan[val] != 1) {
                    continue;
                }
                switch(val) {
                    case FPGA_SLIC1: strcat(txtbuf, "S1 ");break;
                    case FPGA_SLIC2: strcat(txtbuf, "S2 ");break;
                    case FPGA_POTS:  strcat(txtbuf, "P ");break;
                    case FPGA_NTB1:  strcat(txtbuf, "NTB1 ");break;
                    case FPGA_NTB2:  strcat(txtbuf, "NTB2 ");break;
                    case FPGA_TEB1:  strcat(txtbuf, "TEB1 ");break;
                    case FPGA_TEB2:  strcat(txtbuf, "TEB2 ");break;
                    case FPGA_DECT1:  strcat(txtbuf, "DECT1");break;
                    case FPGA_DECT2:  strcat(txtbuf, "DECT2");break;
                    case FPGA_DECT3:  strcat(txtbuf, "DECT3");break;
                }
            }
            if(txtbuf[0]) {
                CA_PRINTF("DSP EC: %s\n",  txtbuf);
            }
        }
#if !defined(NDEBUG) | 1
    } else if((p = strstr(cmdline, SETSLOT))) {
        p += sizeof(SETSLOT) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x %x %x", &sink_idx, &src1_idx, &src2_idx);
        PCMRoute_SetTimeSlot(sink_idx, src1_idx, src2_idx); 
    } else if((p = strstr(cmdline, LOOP))) {
        p += sizeof(LOOP) - 1;
        sink_idx = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &sink_idx);
        PCMRoute_DisconnectDuplexTimeSlot(SLOTIDX_LOOP);
        if(sink_idx != (unsigned int)-1) {
            PCMRoute_SetTimeSlot(SLOTIDX_LOOP, sink_idx, PCMROUTE_NO_HANDLE);
            PCMRoute_SetTimeSlot(sink_idx, SLOTIDX_LOOP, PCMROUTE_NO_HANDLE);
        }
    } else if((p = strstr(cmdline, PARAMSLOT))) {
        p += sizeof(PARAMSLOT) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x %x %x", &sink_idx, &param, &param2);
        LOCAL_LOCK();
        context = PCMRoute_SetContext(2);
        PCMRoute_SetSlotCodecParam(sink_idx, param, param2);
        PCMRoute_SetContext(context);
        LOCAL_UNLOCK();
    } else if((p = strstr(cmdline, REGISTER))) {
        p += sizeof(REGISTER) - 1;
        val = (unsigned int)-1;
        reg = 0;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        if((reg == 0) || (reg > REG_CODEC_COMMON) || (val == (unsigned int)-1)) {
            FPGA_DISPLAY(REG_TE_REV);
            FPGA_DISPLAY(REG_TE_FRM_SAMPLE_CTRL);
            FPGA_DISPLAY(REG_TE_TRANSMIT_CTRL);
            FPGA_DISPLAY(REG_TE_CMD_STATUS);
            FPGA_DISPLAY(REG_NT_REV); 
            FPGA_DISPLAY(REG_NT_FRM_SAMPLE_CTRL);
            FPGA_DISPLAY(REG_NT_TRANSMIT_CTRL);
            FPGA_DISPLAY(REG_NT_CMD_STATUS);
            FPGA_DISPLAY(REG_PCM_CTRL_TE); 
            FPGA_DISPLAY(REG_PCM_CTRL_NT); 
            FPGA_DISPLAY(REG_PCM_CTRL_DECT);
            FPGA_DISPLAY(REG_IAPOTS);
            FPGA_DISPLAY(REG_DIR);
            FPGA_DISPLAY(REG_IN);
            FPGA_DISPLAY(REG_OUT);
            FPGA_DISPLAY(REG_EDGE_CTRL);
            FPGA_DISPLAY(REG_EDGE_DETECT);
            FPGA_DISPLAY(REG_CODEC_POTS);
            FPGA_DISPLAY(REG_CODEC_SLIC1);
            FPGA_DISPLAY(REG_CODEC_SLIC2);
            FPGA_DISPLAY(REG_CODEC_SLIC3);
            FPGA_DISPLAY(REG_CODEC_COMMON);
        } else {
            pcmlink_ul_writeregister(reg, val, ~0x0);
            /*--- DBG_ERR("%x: val=%x (after: %x)\n", reg, val, fpga_read(reg)); ---*/
        }
    } else if((p = strstr(cmdline, SWOPEN))) {
        p += sizeof(SWOPEN) - 1; SKIP_SPACE(p);
        sscanf(p, "%x %x", &sink_idx, &param);
        LOCAL_LOCK();
        context = PCMRoute_SetContext(2);
        fpga_swopen(sink_idx, param, SLOT_LIN);
        PCMRoute_SetContext(context);
        LOCAL_UNLOCK();
    } else if((p = strstr(cmdline, HWCROSS))) {
        p += sizeof(HWCROSS) - 1; SKIP_SPACE(p);
        sscanf(p, "%x", &val);
        gBlklink.HwCrossOff = !val;
    } else if((p = strstr(cmdline, ECCONFIG))) {
        p += sizeof(ECCONFIG) - 1; SKIP_SPACE(p);
        sscanf(p, "%x", &val);
        gBlklink.EC_Config = val;
    } else if((p = strstr(cmdline, DSPEC))) {
        p += sizeof(DSPEC) - 1; SKIP_SPACE(p);
        sscanf(p, "%x", &val);
        gBlklink.DSP_EC = val;
    } else if((p = strstr(cmdline, HOSTEC))) {
        p += sizeof(HOSTEC) - 1; SKIP_SPACE(p);
        sscanf(p, "%x", &val);
        gBlklink.HOST_EC = val;
    } else if((p = strstr(cmdline, MIPSDTMF))) {
        p += sizeof(MIPSDTMF) - 1; SKIP_SPACE(p);
        sscanf(p, "%x", &val);
        gBlklink.LocalDTMFScan = val;
    } else if((p = strstr(cmdline, PLCSET))) {
        p += sizeof(PLCSET) - 1; SKIP_SPACE(p);
        sscanf(p, "%x %x", &sink_idx, &param);
        PCMRoute_PLC(sink_idx, param);
#if defined(PCMROUTE_SUPPORT_EC)
    } else if((p = strstr(cmdline, ECMODE))) {
        p += sizeof(ECMODE) - 1; SKIP_SPACE(p);
        sscanf(p, "%x %x", &sink_idx, &param);
        PCMRoute_EC(sink_idx, param);
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
    } else if((p = strstr(cmdline, DTMFGEN))) {
        p += sizeof(DTMFGEN) - 1;
        sink_idx = -1, tone = 0, param2 = 0;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &sink_idx); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%c", &tone); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &gain); SKIP_UNTIL_SPACE(p);
        if(sink_idx != (unsigned int)-1 && 
           tone     != 0) {
           PCMRoute_DTMFGen(sink_idx, tone, (char)gain);
        }
    } else if((p = strstr(cmdline, EQUALIZE))) {
        unsigned int lf = 0, hf = 0, lg=0, mg=0, hg=0;
        p += sizeof(EQUALIZE) - 1;
        sink_idx = -1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &sink_idx); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &lf); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &hf); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &lg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &mg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &hg); SKIP_UNTIL_SPACE(p);
        if((lf != 0) && (hf != 0)) {
            struct _pcmroute_eq eq;
            eq.lowfreq  = lf;
            eq.highfreq = hf;
            eq.lowgain  = lg,  eq.midgain = mg, eq.highgain = hg; /*--- in -20 ... 20 dB ---*/
            PCMRoute_Equalizer(sink_idx, &eq);
            return;
        } 
        PCMRoute_Equalizer(sink_idx, NULL);
    } else if((p = strstr(cmdline, COUNTRY))) {
        p += sizeof(COUNTRY) - 1;
        val = -1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &val);
        if(val != (unsigned int)-1) {
            Troja_Country = (unsigned char )val;
        }
    } else {
        CA_PRINTF(SETSLOT" \t<sink_idx> <src1_idx> <src2_idx>\n");
        CA_PRINTF(PARAMSLOT" \t<sink_idx> <txparam> <rxparam>\n");
        CA_PRINTF(REGISTER" \t<addr> <val> (addr == 0: read)\n");
        CA_PRINTF(SWOPEN" \t<sink_idx> <val>\n");
        CA_PRINTF(HWCROSS" \t<on>\n");
        CA_PRINTF(PLCSET" \t<sink_idx> <on>\n");
        CA_PRINTF(DSPEC" \t<maxcount>\n");
        CA_PRINTF(MIPSDTMF" \t<on> (on & 0x2): show scanned dtmfs\n");
        CA_PRINTF(ECMODE" \t<sink_idx> <on>\n");
        CA_PRINTF(DTMFGEN" \t<sink_idx> <tone> [<gain>]\n");
        CA_PRINTF(EQUALIZE" \t<sink_idx> <hf> <lf> <lgain> <mgain> <hgain> [+-20dB]\n");
        CA_PRINTF(ROUTELIST" \n");
#endif/*--- #if !defined(NDEBUG) ---*/
    }
}
#if defined(CONFIG_AVM_POWER)
/*--------------------------------------------------------------------------------*\
 *  state:  
 *  0x10        SLIC 1 aus
 *  0x11        SLIC 1 an
 *  0x20        SLIC 2 aus
 *  0x21        SLIC 2 an
 *  0x100       DKanal aus inklusive TE-Slots ausschalten (da Potsbitfile aktiv)
  \*--------------------------------------------------------------------------------*/
static int isdn_CallBackPowerManagmentControl(int state) {
    reg_gpio_t mask, val;

    if(state == 0x100) {
        /*--- wir sind zum POTS-Biftile gewechselt: Dkanal deaktivieren + TE-Slots austragen ---*/
        int slot_fpga;
        BLK_Deactivate(BCHAN_D);
        FPGA_SlotIdxFromBChan(BCHAN_D, &slot_fpga, NULL);
        PCMRoute_DisconnectDuplexTimeSlot(slot_fpga);
        return 0;
    }
    mask.r = 0;

    if(state & 0x10) {
        mask.b.slic1_on = 1;
    } else if(state & 0x20) {
        mask.b.slic2_on = 1;
    }
    if(state & 1) {
        val.r = mask.r;
    } else {
        val.r = 0;
    }
    /*--- CA_PRINTF("isdn_CallBackPowerManagmentControl: %x: %x %x\n", state, val.r, mask.r); ---*/
    pcmlink_ul_writeregister(REG_OUT, val.r, mask.r);
    return 0;
}
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
/*--------------------------------------------------------------------------------*\
 * slot_sink:       slot des Anrufers
 * slot_leasedline: slot der Standleitung
\*--------------------------------------------------------------------------------*/
void FPGA_SetCallthrough(unsigned char slot_sink, unsigned char slot_leasedline) {

    if(slot_sink == PCMROUTE_NO_HANDLE) {
        DBG_TRC("FPGA_Callthrough off: %x %x\n", gBlklink.slot_Callthrough[0], gBlklink.slot_Callthrough[1]);
        gBlklink.slot_Callthrough[0] = PCMROUTE_NO_HANDLE;
        gBlklink.slot_Callthrough[1] = PCMROUTE_NO_HANDLE;
        return;
    }
    if(slot_leasedline != PCMROUTE_NO_HANDLE) {
        gBlklink.slot_Callthrough[0] = slot_sink;
        gBlklink.slot_Callthrough[1] = slot_leasedline;
        DBG_TRC("FPGA_Callthrough set: %x %x\n", gBlklink.slot_Callthrough[0], gBlklink.slot_Callthrough[1]);
    }
}
/*--------------------------------------------------------------------------------*\
 * ret: 0 kein Callthrough
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_GetCallthrough(unsigned char slot_sink, unsigned char *slot_leasedline) {
    if((gBlklink.slot_Callthrough[0] == slot_sink) && (gBlklink.slot_Callthrough[1] != PCMROUTE_NO_HANDLE)) {
        DBG_TRC("FPGA_Callthrough add: %x %x\n", gBlklink.slot_Callthrough[0], gBlklink.slot_Callthrough[1]);
        *slot_leasedline =  gBlklink.slot_Callthrough[1];
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * CodecTone 0: RUHE
   CodecTone & (CODEC_TG1ON)                425 Hz
   CodecTone & (CODEC_TG2ON)                450 Hz
   CodecTone & (CODEC_TG1ON |CODEC_TG2ON)   425 Hz + 450 Hz
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_SlotIdxFromCodecTone(unsigned int CodecTone){
    unsigned int tone_idx;
    DBG_TRC("FPGA_SlotIdxFromCodecTone: %x\n", CodecTone);
    if((CodecTone & (CODEC_TG1ON |CODEC_TG2ON)) == (CODEC_TG1ON | CODEC_TG2ON)) {
        tone_idx =  SLOTIDX_TONEMIXED;
    } else if(CodecTone & (CODEC_TG1ON)) {
        tone_idx = SLOTIDX_TONE425;
    } else if(CodecTone & (CODEC_TG2ON)) {
        tone_idx = SLOTIDX_TONE450;
    } else if(CodecTone & (CODEC_TONE_ALERT)) {
        tone_idx = SLOTIDX_ALERTTONE;
    } else if(CodecTone & (CODEC_TONE_BUSY)) {
        tone_idx = SLOTIDX_BUSYTONE;
    } else if(CodecTone & (CODEC_TONE_MOH)) {
        tone_idx = SLOTIDX_MOH;
    } else if(CodecTone & (CODEC_TONE_WAKEUP)) {
        wakeup_reset();
        tone_idx = SLOTIDX_WAKEUPTONE;
    } else if(CodecTone & (CODEC_TONE_POSQUIT_HN)) {
        tone_idx = SLOTIDX_POSQUIT_HN;
    } else if(CodecTone & (CODEC_TONE_NEGQUIT_HN)) {
        tone_idx = SLOTIDX_NEGQUIT_HN;
    } else {
        tone_idx = PCMROUTE_OFF;
    }
    return tone_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int slotab_to_tab(unsigned int slot_idx) {
    switch(slot_idx) {
        case SLOTIDX_SLIC1: return 0;
        case SLOTIDX_SLIC2: return 1;
    }
    return -1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int fpga_check_sniffline(unsigned int BChan, unsigned int reset) {
    unsigned int i;
    DBG_TRC("%s: BChan %x\n", __func__, BChan);
    for(i = 0; i < ARRAY_EL(gBlklink.SniffBChan); i++) {
        if(gBlklink.SniffBChan[i] == BChan){
            if(reset) gBlklink.SniffBChan[i] = NO_BCHAN;
            return 1;
        }
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * slot_idx: PCMROUTE_NO_HANDLE ausschalten
\*--------------------------------------------------------------------------------*/
static void fpga_set_sniffline(unsigned int BChan, unsigned int set) {
    unsigned int i;
    DBG_TRC("%s: BChan %x\n", __func__, BChan);
    for(i = 0; i < ARRAY_EL(gBlklink.SniffBChan); i++) {
        if(set){
            if((gBlklink.SniffBChan[i] == NO_BCHAN) || (gBlklink.SniffBChan[i] == BChan)) {
                gBlklink.SniffBChan[i] = BChan;
                return;
            }
        } else {
            if(gBlklink.SniffBChan[i] == BChan) {
                gBlklink.SniffBChan[i] = NO_BCHAN;
                return;
            }
        }
    }
}
/*--------------------------------------------------------------------------------*\
 * Teste ob auf diesem slot_idx gerade Standleitung existiert
 * Wird benoetigt um nachfolgende SetTimeSlots zu ignorieren
 * nur fuer SLIC's notwendig!!
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_CheckLeasedLine(unsigned int slot_idx) {
    int idx = slotab_to_tab(slot_idx);
    if(idx >= 0) {
        return gBlklink.LeasedLineBChan[idx] != NO_BCHAN ? 1 : 0;
    }
   return 0;
}
/*--------------------------------------------------------------------------------*\
 * slot_idx: PCMROUTE_NO_HANDLE ausschalten
\*--------------------------------------------------------------------------------*/
void FPGA_SetLeasedLine(unsigned int slot_idx, unsigned int BChan) {
    int idx = slotab_to_tab(slot_idx);
    if(idx >= 0) {
        DBG_TRC("FPGA_SetLeasedLine: Leased line =%x BChan %x\n", slot_idx, BChan);
        gBlklink.LeasedLineBChan[idx] = BChan;
        return;
    }
    if(slot_idx == PCMROUTE_NO_HANDLE) {
       for(idx = 0; idx < (int)ARRAY_EL(gBlklink.LeasedLineBChan); idx++) {
            if(gBlklink.LeasedLineBChan[idx] == BChan) {
                gBlklink.LeasedLineBChan[idx] = NO_BCHAN;
                return;
            }
       }
    }
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt SlotIdx anhand des codecslot 
 *  codecslot: 0 POTS
 *  sonst: AB
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromCodecSlot(unsigned int codecslot) {
    unsigned int slot_idx_fpga;
    unsigned char RxTxSlot;
    switch(codecslot) {
        case 0:  RxTxSlot = BCHAN_POTS; 
            break;
        default:
            assert(codecslot <= 4);
            RxTxSlot = (codecslot - 1) | 0x80;
    }
    FPGA_SlotIdxFromRxTxSlot(RxTxSlot, &slot_idx_fpga, NULL);
    return slot_idx_fpga;
}
/*--------------------------------------------------------------------------------*\
 * Es handelt sich um ein external Tone
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_IsExternalSlotIdx(unsigned char slot_idx){
    return (slot_idx == SLOTIDX_TONE450) || (slot_idx == SLOTIDX_TONE425) || (slot_idx == SLOTIDX_TONEMIXED) ||
           (slot_idx == SLOTIDX_WAKEUPTONE) /* ||
           (slot_idx == SLOTIDX_ALERTTONE)|| (slot_idx == SLOTIDX_BUSYTONE) || (slot_idx == SLOTIDX_MOH)*/;
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt SlotIdx anhand der ABSlots 
 *  abslot: 0 ... 
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromABSlot(unsigned int abslot) {
    unsigned int slot_idx_fpga;
    FPGA_SlotIdxFromRxTxSlot(abslot | 0x80, &slot_idx_fpga, NULL);
    return slot_idx_fpga;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_SlotIdxFromBlockProto(unsigned int BlockProto) {
    unsigned int i;
    for(i = 0; i < ARRAY_EL(gDialToneMapper); i++) {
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
 * Wandelt Svens Rx/Tx-Slot-Notation in PCM-Router-Slot-Idx
 * Prinzipiell entspricht RxTxSlot dem BCHAN ausser bei SLICS und
 * es gibt keinen RxTxSlot fuer D-Kanal(Doppdeldeutig mit SLICS)
 * also RxTxSlot: 0x80 - 0x82 -> SLICs:  slot_idx_fpga = SLOTIDX_SLIC1 - SLOTIDX_SLIC3
 *                0x8<val>    -> aus:    slot_idx_fpga = PCMROUTE_OFF
 *                OFFTIMESLOT -> Ruhe:   slot_idx_fpga = PCMROUTE_OFF
 *                0x4, 0x5    -> NT:     slot_idx_fpga = SLOTIDX_NT_B1/2        slot_idx_blk = SLOTIDX_BCHAN_B1/2NT
 *                0x6         -> POTS:   slot_idx_fpga = SLOTIDX_POTS           slot_idx_blk= SLOTIDX_BCHAN_POTS 
 *                0x0, 0x1    -> TE      slot_idx_fpga = SLOTIDX_TE_B1/2        slot_idx_blk= SLOTIDX_TE_B1/2
\*--------------------------------------------------------------------------------*/
void FPGA_SlotIdxFromRxTxSlot(unsigned char RxTxSlot, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk) {
    unsigned int i;
    /*--- Ist es ein fixer Hw-Channel ? ---*/
    for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
        if(gSlotMapper[i].RxTxSlot == RxTxSlot) {
            if(slot_idx_fpga) *slot_idx_fpga = gSlotMapper[i].slot_idx_fpga;
            if(slot_idx_blk)  *slot_idx_blk  = gSlotMapper[i].slot_idx_blk;
            return;
        }
    }
    if(RxTxSlot | 0x80) {
        if(slot_idx_fpga) *slot_idx_fpga = PCMROUTE_OFF;
        if(slot_idx_blk)  *slot_idx_blk  = PCMROUTE_OFF;
        return;
    }
    if(slot_idx_fpga) *slot_idx_fpga = PCMROUTE_NO_HANDLE;
    if(slot_idx_blk)  *slot_idx_blk  = PCMROUTE_NO_HANDLE;
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt aus Svens Rx/Tx-Slot-Notation den dazugehoerigen BChan
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_BChanFromRxTxSlot(unsigned char RxTxSlot) {
    unsigned int i;
    for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
        if(gSlotMapper[i].RxTxSlot == RxTxSlot) {
            return gSlotMapper[i].BChan;
        }
    }
    return BCHAN_MAX;
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt aus BChan PCM-Router-Slot-Idx fuer FPGA und BLK
 * (soweit moeglich)
\*--------------------------------------------------------------------------------*/
void FPGA_SlotIdxFromBChan(unsigned int BChan, unsigned int *slot_idx_fpga, unsigned int *slot_idx_blk){
    unsigned int i;
    /*--- Ist es ein fixer Hw-Channel ? ---*/
    for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
        if(gSlotMapper[i].BChan == BChan) {
            if(slot_idx_fpga) *slot_idx_fpga = gSlotMapper[i].slot_idx_fpga;
            if(slot_idx_blk)  *slot_idx_blk  = gSlotMapper[i].slot_idx_blk;
            return;
        }
    }
    if(slot_idx_fpga) *slot_idx_fpga = PCMROUTE_NO_HANDLE;
    if(slot_idx_blk)  *slot_idx_blk  = PCMROUTE_NO_HANDLE;
}
/*--------------------------------------------------------------------------------*\
 * Ermittelt aus PCM-Router-Slot-Idx den dazugehoerigen BChan
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_BChanFromSlotIdx(unsigned int slot_idx){
    unsigned int i;
    for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
        if((gSlotMapper[i].slot_idx_fpga == slot_idx) ||  
           (gSlotMapper[i].slot_idx_blk == slot_idx) 
                ) {
            return gSlotMapper[i].BChan;
        }
    }
    return BCHAN_MAX;
}
/*--------------------------------------------------------------------------------*\
 * Falls das Protokoll ein ... _TONE dann hier den Rx auf entsprechenden SLOT_MULTISRC schalten
 * oder falls Protocol 16 KHz und DECT-G722 Avail 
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
        PCMRoute_RestoreRxTimeSlot(sink_idx);
    } else {
        PCMRoute_SetTimeSlot(sink_idx, tone_idx, PCMROUTE_NO_HANDLE);
    }
    if(sink_idx == SLOTIDX_POTS) {
        /*--- fuer POTS ist Clearchannel obsolet, aber EC-on/off wird POTS-stateabhaengig genutzt ---*/
        return;
    }
    if(LocalProto & (1 << CAP20_B1_Bit64)) {
        /*--- Clearchannel-Mode: EC aus ---*/
        PCMRoute_SetSlotFeatureParam(sink_idx, SLOT_NO_EC, SLOT_NO_EC);
    } else {
        PCMRoute_SetSlotFeatureParam(sink_idx, 0, SLOT_NO_EC);
    }
    DBG_TRC("FPGA_SetTimeslotbyProto: %x %x %x (Proto=%d/%d)\n", sink_idx, Rx, tone_idx, Protocol, LocalProto);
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
        PCMRoute_ReplaceRxTimeSlot(src_idx, src_idx); /*--- MULTI_SLOT tone_idx wird entfernt ---*/
    } else {
        PCMRoute_ReplaceRxTimeSlot(tone_idx, src_idx);
    }
    DBG_TRC("FPGA_ReplaceTimeslotbyProto: %x -> %x %x (Proto=%d)\n", src_idx, src_idx, tone_idx, Protocol);
}
/*--------------------------------------------------------------------------------*\
 * Suche aus gSlotMapper-Tabelle die FPGA-Register fuer Codec/Crossloop
 * ReturnWert: SwMode - notwendig fuer Oeffnen des logischen FPGA-Channels
 *                    (maximal moeglicher Mode 0x2 Rx/Tx, verodert: Ec-faehig 0x80, 
 *                                                        verodert: 16KHz-faehig 0x40)
 *                                                        verodert: G722: 0x20
 *                                                        verodert: I722: 0x10
\*--------------------------------------------------------------------------------*/
unsigned FPGA_HwRegisterFromSlotIdx(unsigned int slot_idx, unsigned int *HwLoopRegister,
                                unsigned int *HwLoopBitOffset,    /*--- Unterscheidung B1, B2 ---*/
                                unsigned int *HwCodecRegister,
                                unsigned int *HwWidebandMode
                                ) {
    unsigned int i;
    if(slot_idx != PCMROUTE_NO_HANDLE && slot_idx != PCMROUTE_OFF) {
        for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
            if(gSlotMapper[i].slot_idx_fpga == slot_idx) {
                if(HwLoopRegister)  *HwLoopRegister   = gSlotMapper[i].HwLoopRegister;
                if(HwLoopBitOffset) *HwLoopBitOffset  = gSlotMapper[i].HwLoopBitOffset;
                if(HwCodecRegister) *HwCodecRegister  = gSlotMapper[i].HwCodecRegister;
                if(HwWidebandMode)  *HwWidebandMode   = gSlotMapper[i].WidebandMode;
                return  gSlotMapper[i].SwMode;
            }
        }
    }
    if(HwLoopRegister)  *HwLoopRegister   = 0;
    if(HwLoopBitOffset) *HwLoopBitOffset  = 0;
    if(HwCodecRegister) *HwCodecRegister  = 0;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * liefere DTMF-Zeichen als ASCII
 * SlicNmb: 0 - 2: SLIC1 - SLIC3
 * 0: kein DTMF
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_GetSlicDTMF(unsigned char SlicNmb) {
    unsigned long flags;
    unsigned int idx;
    unsigned char dtmf;
    switch(SlicNmb) {
        case 0: idx = FPGA_SLIC1; break;
        case 1: idx = FPGA_SLIC2; break;
        case 2: idx = FPGA_SLIC3; break;
        default: return 0;
    }
    LOCAL_LOCK();
    dtmf = gBlklink.cDTMF[idx];
    gBlklink.cDTMF[idx] = 0;
    LOCAL_UNLOCK();
    return dtmf;
}
/*--------------------------------------------------------------------------------*\
 * Schaltet DTMF-Scanner an/aus: aber nur wenn DTMF's auf dem MIPS
 * geparst werden muessen
\*--------------------------------------------------------------------------------*/
void FPGA_DTMFListen(unsigned int slot_idx, unsigned int mode) {
    if((gBlklink.LocalDTMFScan == 0) && (slot_idx != SLOTIDX_POTS)) {
        /*--- DTMF's fuer SLICS werden auf dem DSP geparst (falls DTMF-Scanner dort vorhanden - im C55 nicht!) ---*/
        return;
    }
#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
    PCMRoute_DTMFListen(slot_idx, mode, 0); /*--- Daten nicht filtern ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/
}
/*--------------------------------------------------------------------------------*\
 * liefere DTMF als ASCII - nur POTS
 * 0: kein DTMF
\*--------------------------------------------------------------------------------*/
unsigned char FPGA_GetPotsDTMF(void){
    unsigned long flags;
    unsigned char dtmf;
    LOCAL_LOCK();
    dtmf = gBlklink.cDTMF[FPGA_POTS];
    gBlklink.cDTMF[FPGA_POTS] = 0;
    LOCAL_UNLOCK();
    return dtmf;
}
static char *codecbus[16]         = {"P ", "S1 ", "S2 ", "TE1 ", "TE2 ", "NT1 ", "NT2 ", "DTE ", "DNT ", "D1", "D2", "D3", "D4", "", ""};
static char *codecbusdectonly[16] = {"D1 ", "D2 ", "D3 ", "D4 ", "S1 ", "P", "", "", "", "", "", "", "", "", ""};
static char **pcodecbus = codecbus;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
char *debug_codecdisplay(char *buf, unsigned int Val) {
    unsigned int i;
    buf[0] = 0;
    for(i = 16; i < 32; i++) {
        if(Val & (1 << i)) {
            strcat(buf, pcodecbus[i-16]);
        }
    }
    return buf;
}
/*--------------------------------------------------------------------------------*\
 * der Trigger vom UBIK2-Treiber: hier ist der eigentliche Router eingehängt
 * Kontext: tasklet
\*--------------------------------------------------------------------------------*/
void FPGA_PCMRouter(unsigned char *Msg, unsigned int len) {
    unsigned int Next;
    static unsigned int Period, XDU, OVR, MIPS_OVR;

	if (gBlklink.InitDone == 0) {
        return;
    }
#if defined(CONFIG_AVM_SIMPLE_PROFILING)
    avm_simple_profiling_log(avm_profile_data_type_func_begin, (unsigned int)FPGA_PCMRouter, 0);
#endif /*--- #if defined(CONFIG_AVM_SIMPLE_PROFILING) ---*/
    PCMRoute(); /*--- hier erfolgt die Verschaltung entsprechend den TimeSloteinstellungen ! ---*/
/*--- 	os_trigger_scheduler();  ---*//*  Scheduler triggern */
    
    if(len) {
        struct _chan_message_dsptomips *pMsg = (struct _chan_message_dsptomips *)Msg; 
        if(len > sizeof(struct _chan_message_dsptomips)) {
            /*--- da haengen DTMF's dran: vom DSP detektiert ---*/
            struct _chan_dtmf *dtmf = (struct _chan_dtmf *)&Msg[sizeof(struct _chan_message_dsptomips)];
            if(gBlklink.LocalDTMFScan == 0) {
                do {
                    Next = dtmf->Next;
                    DBG_TRC("DSPDTMF(%u): %c\n",  dtmf->ManhattanChan, dtmf->DTMF_Sign);
                    if(dtmf->ManhattanChan < FPGA_MAXCHAN) {
                         assert(gBlklink.cDTMF[dtmf->ManhattanChan] == 0); 
                         gBlklink.cDTMF[dtmf->ManhattanChan] = dtmf->DTMF_Sign;
                    }
                    dtmf++;
                }while(Next);
            }
        }
        if(pMsg->ulRxMask != (unsigned int)(-1)) {
            XDU         += pMsg->DSP_XDU &  0xFFFF;
            XDU         |= pMsg->DSP_XDU & ~0xFFFF; /*--- obere Bits sagt welche Slot ---*/
            OVR         += pMsg->DSP_OVR &  0xFFFF;
            MIPS_OVR    += pMsg->MIPS_OVR;
        }
        Period++;
        if(Period  >= 1250) {
            if(XDU || OVR || MIPS_OVR) {         /*--- alle 10 Sekunden ---*/
                unsigned char txtbuf[64];
                CA_PRINTF("DSP: XDU=%u( %s) OVR=%u MIPS_OVR=%u\n",  XDU & 0xFFFF, debug_codecdisplay(txtbuf, XDU), OVR, MIPS_OVR);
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
\*--------------------------------------------------------------------------------*/
static inline unsigned int setloopmode(unsigned int reg, unsigned int offset, unsigned int loop) {
    unsigned int loop_nmb   = (loop >> 4); 
    unsigned int loopconfig, oldval;
    unsigned long flags;

	offset <<= 2; /*--- immer mal 4 Bits ---*/
    LOCAL_LOCK();
    loopconfig = loop_nmb << offset;
    oldval = pcmlink_ul_readregister(reg);
    pcmlink_ul_writeregister(reg, loopconfig, 0xF << offset);
    LOCAL_UNLOCK();
    DBG_TRC_HW("{%s} %s (loop: %d) -> %x\n", __func__,
                               reg == REG_CODEC_SLIC1 ? "SLIC1" :
                               reg == REG_CODEC_SLIC2 ? "SLIC2" :
                               reg == REG_CODEC_SLIC3 ? "SLIC3" :
                               reg == REG_CODEC_POTS ? "POTS" : 
                               reg == REG_PCM_CTRL_TE && (offset == 0) ? "TE-B1" : 
                               reg == REG_PCM_CTRL_TE && (offset) ? "TE-B2" : 
                               reg == REG_PCM_CTRL_NT && (offset == 0) ? "NT-B1" : 
                               reg == REG_PCM_CTRL_NT && (offset) ? "NT-B2" :
                               reg == REG_PCM_CTRL_DECT && (offset == 0) ? "DECT1" : 
                               reg == REG_PCM_CTRL_DECT && (offset == 1) ? "DECT2" : 
                               reg == REG_PCM_CTRL_DECT && (offset == 2) ? "DECT3" : 
                               reg == REG_PCM_CTRL_DECT && (offset == 3) ? "DECT4" : 
                               reg == REG_PCM_CTRL_DECT && (offset == 4) ? "DECT5" : 
                               reg == REG_PCM_CTRL_DECT && (offset == 5) ? "DECT6" : 
                               "?",
                               loop_nmb,
                               loopconfig);
    return oldval;
}
/*--------------------------------------------------------------------------------*\
 * Codecs über FPGA-Register global an/ausschalten
\*--------------------------------------------------------------------------------*/
static inline void codecs_on(unsigned int on) {
    reg_common_codec_cfg_t s_reg_common_codec, mask;

    mask.r = 0;
    mask.b.reset = 1;
    s_reg_common_codec.b.reset = on ? 0 : 1;
    pcmlink_ul_writeregister( REG_CODEC_COMMON, s_reg_common_codec.r, mask.r); 
}

/*--------------------------------------------------------------------------------*\
 * Detektion der Fähigkeiten des Bitfiles
 * FPGA-Register Checke ob 16 KHz faehig
\*--------------------------------------------------------------------------------*/
static inline int check16KHzmode(unsigned int reg, unsigned int valid) {
    unsigned long flags;
    reg_codec_cfg_t codec;
    if(reg == 0) {
        return 0;
    }
    if(valid == 0) {
        return 0;
    }
#if !defined(PCMROUTE_SUPPORT_16KHZ)
    return 0;
#else/*--- if !defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    codec.r = 0;
    codec.b.mode16KHz = 1;
    LOCAL_LOCK();
    pcmlink_ul_writeregister(reg, codec.r, codec.r);
    DBG_ERR("todo 16 khz detection\n");
    /*--- codec.r = fpga_read(reg); ---*/
    LOCAL_UNLOCK();
    /*--- return codec.b.mode16KHz ? 1 : 0;  ---*/
    return 0; 
#endif/*--- #else ---*//*--- if !defined(PCMROUTE_SUPPORT_16KHZ) ---*/
}
/*--------------------------------------------------------------------------------*\
 * FPGA-Register 8/16 setzen KHz
 * valid: aus der gSlotTable ermitteln !
\*--------------------------------------------------------------------------------*/
static inline void setKHzmode(unsigned int reg, unsigned int mode16KHz, unsigned int valid) {
#if defined(PCMROUTE_SUPPORT_16KHZ)
    unsigned long flags;
    reg_codec_cfg_t codec;
    reg_codec_cfg_t mask;
    if(reg == 0) {
        return;
    }
    if(valid == 0) {
        return;
    }
    mode16KHz = mode16KHz ? 1 : 0;
    LOCAL_LOCK();
    mask.r  = 0;
    mask.b.mode16KHz = 1;
    codec.b.mode16KHz = mode16KHz;
    pcmlink_ul_writeregister(reg, codec.r, mask.r);
    LOCAL_UNLOCK();
    DBG_TRC_HW("{%s} %s %s (%x)\n", __func__,
                               reg == REG_CODEC_SLIC1 ? "SLIC1" :
                               reg == REG_CODEC_SLIC2 ? "SLIC2" :
                               reg == REG_CODEC_SLIC3 ? "SLIC3" : "?", codec.b.mode16KHz ? "-> 16 KHz" : "-> 8 KHz", codec.r);
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
}
/*--------------------------------------------------------------------------------*\
 * CrossSwitch aus
\*--------------------------------------------------------------------------------*/
static inline void fpga_hwcross_off(int slot_idx) {
    unsigned int HwLoopRegister, HwLoopBitOffset, HwCodecRegister;

    FPGA_HwRegisterFromSlotIdx(slot_idx, &HwLoopRegister, &HwLoopBitOffset, &HwCodecRegister, NULL);
    if(HwLoopRegister) {
        /*--- auf Normal-Modus schalten ---*/
        setloopmode(HwLoopRegister, HwLoopBitOffset & 0xF, HwLoopBitOffset);
    }
}
/*--------------------------------------------------------------------------------*\
 * Setze CrossSwitch mittels FPGA-Register - wenn es geht 
 * maxmode: korrigiert 16 KHz falls nicht moeglich, EC aus wenn HWCrossLoop
\*--------------------------------------------------------------------------------*/
unsigned int fpga_hwcross_switch(int slot_sink, int slot_src, unsigned int *maxmode) {
    unsigned int HwLoopRegister1, HwLoopBitOffset1, HwCodecRegister1, SwMode1;
    unsigned int HwLoopRegister2, HwLoopBitOffset2, HwCodecRegister2, SwMode2;

    SwMode1 = FPGA_HwRegisterFromSlotIdx(slot_sink, &HwLoopRegister1, &HwLoopBitOffset1, &HwCodecRegister1, NULL);
    SwMode2 = FPGA_HwRegisterFromSlotIdx(slot_src,  &HwLoopRegister2, &HwLoopBitOffset2, &HwCodecRegister2, NULL);
    if(HwLoopRegister1 == 0) {
        /*--- dieser FPGA-Slot kann nicht geschaltet werden ---*/
        if(HwLoopRegister2) {
            setloopmode(HwLoopRegister2, HwLoopBitOffset2 & 0xF, HwLoopBitOffset2);   /*--- auf Normal-Modus schalten ---*/
            *maxmode &= SwMode2;
        }
        return 0; 
    }
    if(HwLoopRegister2 == 0) {
        /*--- dieser FPGA-Slot kannn nicht geschaltet werden ---*/
        if(HwLoopRegister1) {
            setloopmode(HwLoopRegister1, HwLoopBitOffset1 & 0xF, HwLoopBitOffset1);   /*--- auf Normal-Modus schalten ---*/
            *maxmode &= SwMode1;
        }
        return 0;
    }
    *maxmode &= (SwMode1 & SwMode2) & ~(0x80 | 0x2);    /*--- EC ist auch Unsinn ---*/
    *maxmode |= 1;  /*--- maximal Rcv moeglich ---*/
#if 1
    DBG_TRC_HW("{%s} %x <-> %x maxmode=%x\n", __func__, slot_sink, slot_src, *maxmode);
    setloopmode(HwLoopRegister1, HwLoopBitOffset1 & 0xF, HwLoopBitOffset2);
    fpga_codecrxtxon(HwCodecRegister1, 1, 1);       /*--- unbedingt Codecs komplett anschalten ---*/
    setloopmode(HwLoopRegister2, HwLoopBitOffset2 & 0xF, HwLoopBitOffset1);
    fpga_codecrxtxon(HwCodecRegister2, 1, 1);       /*--- unbedingt Codecs komplett anschalten ---*/
#else 
    /*--- Loop im Router! ---*/
    DBG_TRC_HW("{%s} !softwareloop! %x <-> %x\n", __func__, slot_sink, slot_src);
    setloopmode(HwLoopRegister1, HwLoopBitOffset1 & 0xF, HwLoopBitOffset2);
    fpga_codecrxtxon(HwCodecRegister1, 1, 1);       /*--- unbedingt Codecs komplett anschalten ---*/    
    setloopmode(HwLoopRegister2, HwLoopBitOffset2 & 0xF, HwLoopBitOffset1);
    fpga_codecrxtxon(HwCodecRegister2, 1, 1);       /*--- unbedingt Codecs komplett anschalten ---*/    
    return 0;
#endif
    return 1;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1: DSP-Ec verwenden
 *      2: MIPS-EC verwenden
\*--------------------------------------------------------------------------------*/
static inline int fpga_choose_ec(int slot_fpga, unsigned int chan, int ec) {
    struct _blk_linkstruct *pblkl = &gBlklink;
    /*--- EC Entry erstmal IMMER loeschen ---*/
    if(pblkl->ECChan[chan] == 1) {
        /*--- DSP-EC austragen ---*/
        assert(pblkl->DSP_EC_Count);
        pblkl->DSP_EC_Count--;
#if defined(PCMROUTE_SUPPORT_EC)
    } else if(pblkl->ECChan[chan] == 2) {
        /*--- MIPS-EC austragen ---*/
        assert(pblkl->HOST_EC_Count);
        pblkl->HOST_EC_Count--;
        PCMRoute_EC(slot_fpga, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
    }
    pblkl->ECChan[chan] = 0;
    if(ec == 0) {
        return 0;
    }
    if( (pblkl->DSP_EC > pblkl->DSP_EC_Count)
#if !defined(CONFIG_LANTIQ)
         && slot_fpga != SLOTIDX_POTS           /*--- patch da C55-DSP momentan POTS nicht sauber canceln kann ---*/
#endif/*--- #if !defined(CONFIG_LANTIQ) ---*/
            ) {
        /*--- es sind noch DSP-Ec's frei ---*/
        pblkl->DSP_EC_Count++;
        pblkl->ECChan[chan] = 1;
        return 1;
    }
#if defined(PCMROUTE_SUPPORT_EC)
    if((min((short)PCMROUTE_SUPPORT_EC, (short)pblkl->HOST_EC) > pblkl->HOST_EC_Count) &&
       ((pblkl->HOST_EC_Count + pblkl->DSP_EC_Count) < MAX_ECCHAN_TO_USE)) {
        /*--- wir haben noch lokale EC's, und wir sind noch nicht am eingestellten Limit MAX_ECCHAN_TO_USE ---*/
        pblkl->HOST_EC_Count++;
        pblkl->ECChan[chan] = 2;
        PCMRoute_EC(slot_fpga, 1);
        return 2;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Nur sinnvoll fuer Hardwarechannel
 * Setzt den Wideband-Mode z.B. G722 over DECT bzw. G722 over ISDN
 * Mode: 0: aus
 * Mode: 1: an
\*--------------------------------------------------------------------------------*/
void FPGA_SetHwWidebandMode(unsigned char BChan, unsigned char Mode) {
    unsigned int i;

    for(i = 0; i < ARRAY_EL(gSlotMapper); i++) {
        if(gSlotMapper[i].BChan == BChan) {
            DBG_TRC("FPGA_SetHwWidebandMode:BChan=%d slot_idx=%x %d\n", BChan, gSlotMapper[i].slot_idx_fpga, Mode);
            if(Mode != gSlotMapper[i].WidebandMode) {
                gSlotMapper[i].WidebandMode = Mode;
                PCMRoute_RefreshTimeslot(gSlotMapper[i].slot_idx_fpga);
            }
            return;
        }
    }
    DBG_ERR("FPGA_SetHwWidebandModeBChan=%d %d\n", BChan, Mode);
}
/*-------------------------------------------------------------------------------------*\
 * Oeffnet den fpga-slot (wird verwendet, um DSP-Msg zu verschicken)
 * mode: 0 aus 
 * mode: 1 nur Empfangen 
 * mode: 2 RX/TX 
 * mode: verodert mit 0x10: I722
 * mode: verodert mit 0x20: G722
 * mode: verodert mit 0x40: 16 KS
 * mode: verodert mit 0x80: inklusive Echocanceler (nicht für HDLC verwenden!)
 *
 * ret: 0: 8 KHz, 1 16 KHz
 * setzt auch HW-technisch die 16 KHz um
\*-------------------------------------------------------------------------------------*/
static int fpga_swopen(int slot_fpga, int mode, enum _slotparameter CodecParam) {
    unsigned int HwCodecRegister, chan, SwMode, wideband;
    int ec;
    struct _chan_message_voip Message;
    int ret = 0;

    SwMode = FPGA_HwRegisterFromSlotIdx(slot_fpga, NULL, NULL, &HwCodecRegister, &wideband);
    if(SwMode == 0){
        /*--- kein Hardwarechannel ---*/
        PCMRoute_SetSlotFeatureParam(slot_fpga, CodecParam, SLOT_CED_NO_ANSam);
        return 0;
    }
    /*--- 16 KHz gibt es fuer transparente Channels nicht! ---*/
    if(((CodecParam & SLOT_PARAM_CODEC_MASK) == SLOT_TRANSP)) {
        Message.Chanx_16khz   = 0;
        mode &= ~0x80;  /*--- kein EC ---*/
        /*--- nothing to change! ---*/
#if defined(PCMROUTE_SUPPORT_16KHZ)
    } else if(mode & 0x40) {
        /*--- Router für den FPGA-Slot ab jetzt mit 16 KHz setzen ---*/
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_LIN16, SLOT_LIN16);
        setKHzmode(HwCodecRegister, 1, SwMode & 0x40); /*--- auf 16 KHz schalten ---*/
        Message.Chanx_16khz   =  1; /*--- statt 8 kHz 16 kHz ---*/
        ret = 1;
#if defined(PCMROUTE_SUPPORT_G722_64)
    } else if((mode & 0x20) && wideband) {
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_G722, SLOT_G722);
        mode &= ~0x80;  /*--- kein EC ---*/
        Message.Chanx_16khz   =  0;
        ret = 1;
    } else if((mode & 0x10) && wideband) {
        mode &= ~0x80;  /*--- kein EC ---*/
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_I722, SLOT_I722);
        Message.Chanx_16khz   =  0;
        ret = 1;
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#endif/*--- #if !defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    } else {
        PCMRoute_SetSlotCodecParam(slot_fpga, SLOT_LIN, SLOT_LIN);
        setKHzmode(HwCodecRegister, 0, SwMode & 0x40); /*--- auf 8 KHz schalten ---*/
        Message.Chanx_16khz   =  0; /*--- 8 kHz ---*/
    }
    chan = PCMRoute_GetRefChan(slot_fpga);
    if(chan < logic_chan_MaxChan){
        /*--- echter Hardwarechannel ---*/
        ec = fpga_choose_ec(slot_fpga, chan, (mode & 0x80) ? 1 : 0);
        DBG_TRC_MSG("fpga_swopen: %s(%x) -> %s%s%s\n", gSlotTable[slot_fpga].Name, slot_fpga,
                                                (mode & ~(0x80|0x40|0x20|0x10)) == 0 ? "off " :
                                                (mode & ~(0x80|0x40|0x20|0x10)) == 1 ? "rcv " : "rxtx ",
                                                 ec == 1 ? "DSP-EC on "  :
                                                 ec == 2 ? "MIPS-EC on " : "",
                                                 mode & 0x40 ? "16 KHz" : 
                                                 ((mode & 0x20) && wideband) ? "G722" : "",
                                                 ((mode & 0x10) && wideband) ? "I722" : "" 
                                                 );
        Message.Reserved      = 0;
        Message.EchoCanceler  = ec == 1 ? 1 : 0;
        Message.ManhattanChan = chan;
        Message.Config        = (mode & ~(0x80|0x40|0x20|0x10)) == 0 ? voip_chanx_off :
                                (mode & ~(0x80|0x40|0x20|0x10)) == 1 ? voip_chanx_8khz_only_rcv : voip_chanx_8khz;
        
        PCMRoute_SetSlotUserParam(slot_fpga, (unsigned char *)&Message, sizeof(Message));
    } else {
        /*--- dynamischer Hardwarechannel: like MINI ---*/
        PCMRoute_PLC(slot_fpga, (mode & ~(0x80|0x40|0x20)) == 0 ? 0 : 1);
    }
    PCMRoute_SetSlotFeatureParam(slot_fpga, CodecParam, SLOT_CED_NO_ANSam);
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * Bei Codecs wird Rx-Pfad/Tx-Pfad ueber FPGA-Register ausgeschaltet
\*--------------------------------------------------------------------------------*/
static inline void fpga_codecrxtxon(unsigned int HwCodecRegister, unsigned int RxOn, unsigned int TxOn){
    reg_codec_cfg_t s_reg_codec, mask;
    unsigned long flags;
    if(HwCodecRegister) {
        mask.r = 0;
        mask.b.rx_off = 1;
        mask.b.tx_off = 1;
        LOCAL_LOCK();
        /*--- Senke ist Codec ---*/
        s_reg_codec.b.rx_off = RxOn ? 0 : 1;
        s_reg_codec.b.tx_off = TxOn ? 0 : 1;

        pcmlink_ul_writeregister(HwCodecRegister, s_reg_codec.r, mask.r);
        LOCAL_UNLOCK();
        DBG_TRC_HW("{%s} %s -> rx: %s tx: %s (%x)\n", __func__,
                                       HwCodecRegister == REG_CODEC_SLIC1 ? "SLIC1" :
                                       HwCodecRegister == REG_CODEC_SLIC2 ? "SLIC2" :
                                       HwCodecRegister == REG_CODEC_SLIC3 ? "SLIC3" :
                                       HwCodecRegister == REG_CODEC_POTS ?  "POTS" : "???",
                                       s_reg_codec.b.rx_off ? "off" : "on",
                                       s_reg_codec.b.tx_off ? "off" : "on", s_reg_codec.r);

    }
}

/*--------------------------------------------------------------------------------*\
 * Callback - Aufruf aus Routercontext
 * die DTMF's werden auf dem MIPS geparst
 * einmal fuer SLIC's ansonsten fuer BCHAN (DTMF_SINK_SCAN)
 *
\*--------------------------------------------------------------------------------*/
void mipsdtmf_ind(unsigned char slot_idx, unsigned char dtmf){
    unsigned int BChan;
    unsigned long flags;
    int idx = slotab_to_tab(slot_idx);
    if(idx >= 0) {
        /*--- nur Slics ! ---*/
        unsigned int chan = PCMRoute_GetRefChan(slot_idx);
        if(chan >= logic_chan_MaxChan){
             DBG_ERR("mipsdtmf_ind: false slot_idx: %x chan: %x '%c'\n", slot_idx, chan, dtmf);
             return;
        }
        LOCAL_LOCK();
        gBlklink.cDTMF[chan] = dtmf;
        LOCAL_UNLOCK();

        if(gBlklink.LocalDTMFScan & 0x2) {
            CA_PRINTF("MIPS_DTMF(%u): %c\n",  chan, dtmf);
        }
        return;
    }
    BChan = FPGA_BChanFromSlotIdx(slot_idx);
    if(BChan < BCHAN_MAX) {
        DBG_TRC("mipsdtmf_ind: slot_idx: %x -> BChan %x '%c'\n", slot_idx, BChan, dtmf);
        if(gBlklink.LocalDTMFScan & 0x2) {
            CA_PRINTF("DTMF_IND(slot %x BChan %d): %c\n",  slot_idx, BChan, dtmf);
        }
        DTMF_Indication(BChan, dtmf);
        return;
    }
    DBG_ERR("mipsdtmf_ind: false slot_idx: %x %c\n", slot_idx, dtmf);
}
/*--------------------------------------------------------------------------------*\
 * da es Echo-Probleme (POTS <-> TE/ISDN) geben kann, wird Hw-Cross je nach 
 * Konfiguration ausgeschaltet (und somit EC verwendet)
\*--------------------------------------------------------------------------------*/
void FPGA_Set_POTSEC_Config(unsigned int force_potsec){
    gBlklink.EC_Config = force_potsec;
}
/*--------------------------------------------------------------------------------*\
 * je nach Verbindungsart wird geprueft, ob ein evtl. CED modifiziert werden soll
 * Eigentlich nur bei T.38 notwendig, das muesste dann aber per Manu mitgeteilt werden (todo ?)
 * aktuell nur fuer Verbindungen: internes S0/Ab's <-> Voip 
 * ret: 0 keine Modifikation
\*--------------------------------------------------------------------------------*/
static unsigned int check_for_ced_no_ansam(unsigned char sink_idx, unsigned char src_idx) {

    if((src_idx  >= SLOTIDX_BCHAN_VOIP1) && (src_idx  <= SLOTIDX_BCHAN_VOIP5)) {
        if((sink_idx == SLOTIDX_NT_B1) || (sink_idx == SLOTIDX_NT_B2) || 
           (sink_idx == SLOTIDX_SLIC1) || (sink_idx == SLOTIDX_SLIC2)) {
            return 1;
        }
        return 0;
    }
    if((sink_idx  >= SLOTIDX_BCHAN_VOIP1) && (sink_idx  <= SLOTIDX_BCHAN_VOIP5)) {
        if((src_idx == SLOTIDX_NT_B1) || (src_idx == SLOTIDX_NT_B2) || 
           (src_idx == SLOTIDX_SLIC1) || (src_idx == SLOTIDX_SLIC2)) {
            return 1;
        }
        return 0;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * 1.) da es Echo-Probleme (POTS <-> TE/ISDN/DECT) geben kann, wird Hw-Cross je nach 
 *     Konfiguration ausgeschaltet (und somit EC verwendet)
 * 2.) Es muss getestet werden, ob z.B. nur ein Channel evtl. auf Wideband steht, 
 *     und der andere auf Narrowband bzw. Wideband-DECT nach Wideband-ISDN
 *     Dann muss der HwCross ebenfalls aufgehoben werden  
 * 3.) zwischen DECT auch kein HwCross verwenden: unschoene DTMF-Klackser wenn HwCross aufgehoben wird
 * 4.) bei IA3222-Verwendung POTS <-> any channel HwCross aus
\*--------------------------------------------------------------------------------*/
static unsigned int check_for_no_hwcross(unsigned int hwcross_possible, unsigned char sink_idx, unsigned char src_idx) {
#if defined(PCMROUTE_SUPPORT_G722_64)
    unsigned SwMode_sink, SwMode_src, wb_src, wb_sink;
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
    if(gBlklink.EC_Config == 0) {
        /*--- nicht enabled: hwcross_possible unveraendert lassen ---*/
        return hwcross_possible;
    }
#if defined(PCMROUTE_SUPPORT_DECTFILTER) 
    if(((src_idx  >= SLOTIDX_DECT1) && (src_idx  <= SLOTIDX_DECT6)) || 
       ((sink_idx >= SLOTIDX_DECT1) && (sink_idx <= SLOTIDX_DECT6))) {
           /*--- Dectfilter: hwcross_possible aus, wenn DECT-Slot beteiligt ---*/
           return 0;
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER)  ---*/
     if(sink_idx == SLOTIDX_POTS) {
        if(FPGA_POTS_IA3222()) {
            /*--- hwcross_possible immer aus, da POTS IA <-> any Chan ---*/
            return 0;
        }
        if((src_idx == SLOTIDX_NT_B1) || (src_idx == SLOTIDX_NT_B2) || 
           (src_idx == SLOTIDX_TE_B1) || (src_idx == SLOTIDX_TE_B2) ||
          ((src_idx >= SLOTIDX_DECT1) && (src_idx  <= SLOTIDX_DECT6))
           ) {
            /*--- hwcross_possible aus, da POTS <- TE/NT/DECT ---*/
            return 0;
        }
    } else if(src_idx == SLOTIDX_POTS) {
        if(FPGA_POTS_IA3222()) {
            /*--- hwcross_possible immer aus, da POTS IA <-> any Chan ---*/
            return 0;
        }
        if((sink_idx == SLOTIDX_NT_B1) || (sink_idx == SLOTIDX_NT_B2) || 
           (sink_idx == SLOTIDX_TE_B1) || (sink_idx == SLOTIDX_TE_B2) ||
          ((sink_idx >= SLOTIDX_DECT1) && (sink_idx  <= SLOTIDX_DECT6))
           ) {
            /*--- hwcross_possible aus, da TE/NT/DECT <- POTS ---*/
            return 0;
        }
    }
     if((src_idx  >= SLOTIDX_DECT1) && (src_idx  <= SLOTIDX_DECT6) && 
        (sink_idx >= SLOTIDX_DECT1) && (sink_idx <= SLOTIDX_DECT6)) {
            /*--- hwcross_possible aus, wenn DECTx <- DECTy ---*/
            return 0;
     }
#if defined(PCMROUTE_SUPPORT_G722_64)
    SwMode_sink = FPGA_HwRegisterFromSlotIdx(sink_idx, NULL, NULL, NULL, &wb_sink);
    if(SwMode_sink == 0) {
        /*--- kein FPGA-Slot: Hw-Cross sinnfrei ---*/
        return 0;
    }
    SwMode_src = FPGA_HwRegisterFromSlotIdx(src_idx, NULL, NULL, NULL, &wb_src);
    if(SwMode_src == 0) {
        /*--- kein FPGA-Slot: Hw-Cross sinnfrei ---*/
        return 0;
    }
    if(wb_sink != wb_src) {
        /*--- hwcross_possible aus, da einer wideband <-> narrowband ---*/
        return 0;
    }
    if(wb_sink == 1) {
        if((SwMode_src & 0x10) != (SwMode_sink & 0x10)) {
            /*--- hwcross_possible aus, da einer wideband isdn anderes wideband ---*/
            return 0;
        }
        if((SwMode_src & 0x20) != (SwMode_sink & 0x20)) {
            /*--- hwcross_possible aus, da einer wideband dect <-> anderes wideband ---*/
            return 0;
        }
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
    return hwcross_possible;
}
/*--------------------------------------------------------------------------------*\
 * Callback - Aufruf aus Routercontext
 * Der Router teilt mit, das sich die Verschaltung geaendert hat
 * Hier gilt: source1_idx, source2_idx: PCMROUTE_NO_HANDLE (0xFF): keine Quellen für Senke -> komplett auschalten
 *            sink_idx == source1_idx (+ source2_idx aus): Hoeren auf sich selbst (also nur Rx an: Horch-Modus)
 * aber - Ausnahme: falls gerade im DTMF-Sendmode, so muss auch das Senden angeschaltet werden!             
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
    unsigned int HwCodecRegister, HwLoopRegister, HwLoopBitOffset, SwMode, SwSrcMode, TxOn, Mod16KHz, RxOn;
    unsigned char b16_sink, b16_src1, b16_src2;

    sink_idx         = user_slotparam->sink_idx; 
    source1_idx      = user_slotparam->source1_idx;
    source2_idx      = user_slotparam->source2_idx;
    hwcross_possible = user_slotparam->hwcross_possible;
    CodecParam_sink  = user_slotparam->sink_idx_txcodecparam;
    CodecParam_src1  = user_slotparam->source1_idx_rxcodecparam;
    CodecParam_src2  = user_slotparam->source2_idx_rxcodecparam;
    RxOn             = user_slotparam->hwrcv_on;
    TxOn             = user_slotparam->hwsend_on;

    if(gBlklink.HwCrossOff) {
        hwcross_possible = 0;
    }
    if(hwcross_possible) {
        hwcross_possible = check_for_no_hwcross(hwcross_possible, sink_idx, source1_idx);
    }
    PCMRoute_GetCodecParamProfile(CodecParam_sink, NULL, &b16_sink);
    assert(sink_idx <= ARRAY_EL(gSlotTable));
    SwMode = FPGA_HwRegisterFromSlotIdx(sink_idx, &HwLoopRegister, &HwLoopBitOffset, &HwCodecRegister, NULL);
    if(CodecParam_sink & SLOT_NO_EC) {
        SwMode &= ~0x80; /*--- kein EC ---*/
    }
    DBG_ERR("{%s} %x %x %x sw=%x(%x %x %x)%s%s%s\n", __func__,  sink_idx, 
                                                                              source1_idx, 
                                                                              source2_idx, 
                                                                              SwMode, 
                                                                              CodecParam_sink, 
                                                                              CodecParam_src1, 
                                                                              CodecParam_src2, 
                                                                              hwcross_possible ? " hwcross_possible" : "",
                                                                              TxOn ? " tx" : "", RxOn ? " rx" : ""
                                                                              );
    if((sink_idx == SLOTIDX_D_TE) || sink_idx == SLOTIDX_D_NT) {
        /*--- D-Kanal ---*/
        fpga_swopen(sink_idx, RxOn ? 2 : 0, CodecParam_sink);
        return;
    }
    fpga_codecrxtxon(HwCodecRegister, RxOn, TxOn | RxOn); /*--- falls Codec: RxTx-Mode schalten, wenn aber RxCodec an TxCodec anlassen: sonst unschoene "Clicks" ---*/
    if(TxOn == 0) {
        DBG_TRC_SWITCH("{%s} %s\n", __func__, RxOn ? "rcv only" : "all off");
        /*--- crossswitch aufheben  ---*/
        fpga_hwcross_off(sink_idx);
        /*--- kann nur rcv oder AUS sein ---*/
        fpga_swopen(sink_idx, RxOn ? 1 : 0, CodecParam_sink);
        return;
    }
    if(hwcross_possible) {
        if((source2_idx == PCMROUTE_NO_HANDLE) && (sink_idx != source1_idx)) {
            if(fpga_hwcross_switch(sink_idx, source1_idx, &SwMode)) {
                /*--- Hardwarecross-Switch mit Src1 ---*/
                DBG_TRC_SWITCH("{%s} hw cross 1 mode=%x\n", __func__, SwMode);
                fpga_swopen(sink_idx, RxOn ? SwMode : 0, CodecParam_sink);
                fpga_swopen(source1_idx, RxOn ? SwMode : 0, CodecParam_src1);
                return;
            }
        } else if((source1_idx == PCMROUTE_NO_HANDLE) && (sink_idx != source2_idx)) {
            /*--- Hardwarecross-Switch mit Src2 ---*/
            if(fpga_hwcross_switch(sink_idx, source1_idx, &SwMode)) {
                DBG_TRC_SWITCH("{%s} hw cross 2 mode=%x\n", __func__, SwMode);
                fpga_swopen(sink_idx, RxOn ? SwMode : 0, CodecParam_sink);
                fpga_swopen(source2_idx, RxOn ? SwMode : 0, CodecParam_src2);
                return;
            }
        }
    }
    /*--- nun kann es sich nur noch um Verbindung zu anderen Blockebene oder Konferenz (auch intern) handeln  ---*/
    fpga_hwcross_off(sink_idx);
    if(source1_idx != PCMROUTE_NO_HANDLE) {
        SwSrcMode= FPGA_HwRegisterFromSlotIdx(source1_idx, NULL, NULL, NULL, NULL);
        if(SwSrcMode) {
            /*--- Verbindung zu anderen SLIC/NT: schau was die maximal kann ---*/
            if(CodecParam_src1 & SLOT_NO_EC) {
                SwSrcMode &= ~0x80; /*--- kein EC ---*/
            }
            if(b16_sink == 0) {
                SwSrcMode &= ~0x40; /*--- Senke auf 8 KHz: 16 KHz macht kein Sinn ---*/
            }
            /*--- evtl. Hw-Cross dieser Quelle muss natuerlich auch aufgehoben werden + Kanal-Open mit maximaler Einstellung ---*/
            fpga_hwcross_off(source1_idx);
            DBG_TRC_SWITCH("{%s} src1 open: %x mode=%x param=%x\n", __func__, source1_idx, SwSrcMode, CodecParam_src1);
            if(check_for_ced_no_ansam(sink_idx, source1_idx)) {
                CodecParam_src1 |= SLOT_CED_NO_ANSam;
            } else {
                CodecParam_src1 &= ~SLOT_CED_NO_ANSam;
            }
            fpga_swopen(source1_idx, SwSrcMode, CodecParam_src1);
        }
    }
    if(source2_idx != PCMROUTE_NO_HANDLE) {
        SwSrcMode = FPGA_HwRegisterFromSlotIdx(source2_idx, NULL, NULL, NULL, NULL);
        if(SwSrcMode) {
            if(CodecParam_src2 & SLOT_NO_EC) {
                SwSrcMode &= ~0x80; /*--- kein EC ---*/
            }
            if(b16_sink == 0) {
                SwSrcMode &= ~0x40; /*--- Senke auf 8 KHz: 16 KHz macht kein Sinn ---*/
            }
            /*--- evtl. Hw-Cross dieser Quelle muss natuerlich auch aufgehoben werden + Kanal-Open mit maximaler Einstellung ---*/
            fpga_hwcross_off(source2_idx);
            DBG_TRC_SWITCH("{%s} src2 open: %x mode=%x param=%x\n", __func__, source2_idx, SwSrcMode, CodecParam_src2);
            fpga_swopen(source2_idx, SwSrcMode, CodecParam_src2);
        }
    }
    PCMRoute_GetCodecParamProfile(CodecParam_src1, NULL, &b16_src1);
    PCMRoute_GetCodecParamProfile(CodecParam_src2, NULL, &b16_src2);
    if(b16_src1 || b16_src2) {
        /*--- mindestens eine Quelle steht auf 16 KHz -> also versuche 16 KHz ---*/
        Mod16KHz = ~0x0;
        DBG_TRC_SWITCH("{%s} 16 KHz hw <-> blk\n", __func__);
    } else {
        Mod16KHz = ~0x40;
        DBG_TRC_SWITCH("{%s} hw <-> blk\n", __func__);
    }
    if(check_for_ced_no_ansam(sink_idx, source1_idx)) {
        CodecParam_sink |= SLOT_CED_NO_ANSam; 
    } else {
        CodecParam_sink &= ~SLOT_CED_NO_ANSam;
    }
    DBG_TRC_SWITCH("{%s} sink open: %x mode=%x param=%x\n", __func__, sink_idx, SwMode, CodecParam_sink);
    fpga_swopen(sink_idx, Mod16KHz & SwMode, CodecParam_sink);
}
/*--------------------------------------------------------------------------------*\
 * IA3222 anstelle Claire-Chip-Loesung
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_POTS_IA3222(void){
    reg_iapots_cfg_t iacfg;
    iacfg.r = pcmlink_ul_readregister(REG_IAPOTS);
    return (iacfg.r & 0x1000) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
 * Return Bit 0: Isdn exist
 * Return Bit 1: Analog  exist  
 * Return Bit 2-3: Anzahl der Slics
 * Return Bit 0x10: No-EMIF Interface
 * nop-Funktion - wird aber verwendet in ab-fpgapcmroute.c aber nur im fon4-Treiber:
 * Unterscheidung 5012 (gespiegelte Register!) von 7170
 *
 * Falls: 0 eine VoipOnly-Anlage!
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_HardwareSupport(void) {
    return gBlklink.HwSupport;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void DECT_notification(unsigned int FirstDECTChannel, unsigned int MaxDECTChannel) {
    if(FirstDECTChannel != gBlklink.FirstDECTChannel) {
        gBlklink.FirstDECTChannel = (unsigned char)FirstDECTChannel;
        gBlklink.MaxDECTChannel   = (unsigned char)MaxDECTChannel;
        gBlklink.ChannelCtrlTrigger++;
        DBG_ERR("DECT_notification: first %d max %d\n", FirstDECTChannel, MaxDECTChannel);
    }
}
/*--------------------------------------------------------------------------------*\
 * Teilt BCHAN-Offset etc. fuer DECT, MINI und Standleitung mit 
 * CtrlData: [0] OffsetDECT       [1] FirstDECT       [2] MaxDECT 
 *           [3] OffsetMINI       [4] FirstMINI       [5] MaxMINI
 *           [6] OffsetLeasedLine [7] FirstLeasedLine [8] MaxLeasedLine
 *           [9] OFFTIMESLOT      [A] Reserved        [B] Reserved
 * Returnwert: != 0 wenn Aenderung aufgetreten
\*--------------------------------------------------------------------------------*/
int FPGA_ChannelCtrl(unsigned char *CtrlData){
    if(CtrlData == NULL) {
        gBlklink.ChannelCtrlTrigger = 1;
        return 0;
    }
    if(gBlklink.ChannelCtrlTrigger) {
        gBlklink.ChannelCtrlTrigger--;
        CtrlData[0] = BCHAN_DECT1, CtrlData[1] = gBlklink.FirstDECTChannel, CtrlData[2] = gBlklink.MaxDECTChannel;
        CtrlData[3] = BCHAN_MINI1, CtrlData[4] = 0,                         CtrlData[5] = (BCHAN_MINI3 - BCHAN_MINI1);
        /*--- CtrlData[3] = 0, CtrlData[4] = 0,                                   CtrlData[5] = 0; ---*/
        CtrlData[6] = BCHAN_AB1,   CtrlData[7] = 0,                         CtrlData[8] = (BCHAN_AB2 - BCHAN_AB1);
        CtrlData[9] = OFFTIMESLOT, CtrlData[0xA] = 0,                       CtrlData[0xB] = 0;
        return 1;
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * von der Blockebene aufrufen
\*-------------------------------------------------------------------------------------*/
unsigned int FPGA_Init(void) {
     struct _chan_configmsg_dsptomips *fwversion;
     unsigned int i, Timeout = 2000;
     if(gBlklink.LinkHandle) {
         return 1;
     }
     LOCAL_LOCKINIT();
     DBG_TRC("%s()\n", __func__);
     /*--- Router initialisieren ---*/
     PCMRoute_Init(gSlotTable, ARRAY_EL(gSlotTable), 
                    FPGA_Switch,
                    mipsdtmf_ind);

    for(i = 0; i < ARRAY_EL(gBlklink.LeasedLineBChan); i++) {
        gBlklink.LeasedLineBChan[i] = NO_BCHAN;
    }
    for(i = 0; i < ARRAY_EL(gBlklink.SniffBChan); i++) {
        gBlklink.SniffBChan[i] = NO_BCHAN;
    }
    gBlklink.slot_Callthrough[0] = PCMROUTE_NO_HANDLE;
    gBlklink.slot_Callthrough[1] = PCMROUTE_NO_HANDLE;
    /*--- Router starten ---*/
    gBlklink.LinkHandle = pcmlink_ul_register_pcmrouter(FPGA_PCMRouter);
    if(gBlklink.LinkHandle == NULL) {
        DBG_ERR("FPGA_Init: Can't Register\n");
        return 1;
    }
    for(;;) {
        /*--- wenn wir Fw-Version bekommen haben, dann laufen die DSP-Irqs, sonst ist sowieso panic angesagt ---*/
        pcmlink_ul_dspfwversion_pcmrouter(&fwversion);
        if(fwversion == NULL) {
            set_current_state(TASK_UNINTERRUPTIBLE);
            schedule_timeout(HZ / 100);
            if(Timeout-- == 0) {
                break;
            }
            continue;
        } 
        break;
    }
    if(fwversion == NULL) {
        CA_PRINTF("FPGA_Init: fatal Error on get PCMLink\n");
        FPGA_Deinit();
        return 1;
    }

    /*--- detektiere ob FPGA CrossSwitch-faehig: ---*/
    gBlklink.HwCrossOff = ((pcmlink_ul_readregister(REG_CODEC_POTS)  & 0xF)  |
                           (pcmlink_ul_readregister(REG_CODEC_SLIC1) & 0xF)  |
                           (pcmlink_ul_readregister(REG_PCM_CTRL_TE) & 0xFF) |
                           (pcmlink_ul_readregister(REG_PCM_CTRL_NT) & 0xFF)) ? 0 : 1;
        ;
    CA_PRINTF("PCMLINK: Version %c.%c%c%c Codecslots=%d Slics=%u Pots=%u TE=%u NT=%u DECT=%u %s%s DSP-EC: %u\n",
            (fwversion->svnVersion >> 24) & 0xFF,
            (fwversion->svnVersion >> 16) & 0xFF,
            (fwversion->svnVersion >> 8)  & 0xFF,
            (fwversion->svnVersion >> 0)  & 0xFF,
            PCMBUS_MAX_CODECCHAN(fwversion),
            PCMBUS_MAX_SLICCHAN(fwversion),
            PCMBUS_MAX_POTSCHAN(fwversion),
            PCMBUS_MAX_TECHAN(fwversion), 
            PCMBUS_MAX_NTCHAN(fwversion), 
            PCMBUS_MAX_DECTCHAN(fwversion), 
            FPGA_POTS_IA3222() ? "(IA3222) " : "",
            gBlklink.HwCrossOff    ? "no HwCross" : "",  
            PCMBUS_MAX_ECCHAN(fwversion)
            );
    if(PCMBUS_DTMF_SUPPORT(fwversion) == 0) {
        /*--- es ist erforderlich im Router die DTMF's zu scannen ---*/
        gBlklink.LocalDTMFScan = 1;
    }
    gBlklink.DSP_EC  = PCMBUS_MAX_ECCHAN(fwversion);
#if defined(PCMROUTE_SUPPORT_EC)
    gBlklink.HOST_EC = PCMROUTE_SUPPORT_EC;
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/
    gBlklink.HwSupport = PCMBUS_MAX_CODECCHAN(fwversion) ? 0x10 : 0x0;
    if(gBlklink.HwSupport) {
        gBlklink.HwSupport |= (PCMBUS_MAX_TECHAN(fwversion) | PCMBUS_MAX_NTCHAN(fwversion)) ? 0x1 : 0;
        gBlklink.HwSupport |= (PCMBUS_MAX_SLICCHAN(fwversion) | PCMBUS_MAX_POTSCHAN(fwversion)) ? 0x2 : 0;
        gBlklink.HwSupport |= PCMBUS_MAX_SLICCHAN(fwversion) << 2;
    }
    if((PCMBUS_MAX_SLICCHAN(fwversion) <= 1) && (PCMBUS_MAX_CODECCHAN(fwversion)) <= 6){
        /*--- direkte DECT-Anbindung: die Quelle ist G711, deshalb Quantisierungsbit fuer Slic und Pots patchen ---*/
        pcodecbus = codecbusdectonly;
        PCMRoute_SetSlotFeatureParam(SLOTIDX_SLIC1, SLOT_QUANT, SLOT_QUANT);
        PCMRoute_SetSlotFeatureParam(SLOTIDX_POTS, SLOT_QUANT, SLOT_QUANT);
    }
    gBlklink.DbgHandle = avm_DebugCallRegister("isdn_", cmdlineparse, NULL);
    codecs_on(1);
#if defined(CONFIG_AVM_POWER)
    gBlklink.PowerHandle = PowerManagmentRegister("isdn", isdn_CallBackPowerManagmentControl);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    gBlklink.ChannelCtrlTrigger = 1;
    gBlklink.DectControlHandle = pcmlink_ul_register_dectcontrolnotification(DECT_notification);
	gBlklink.InitDone = 1;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * von der Blockebene aufrufen
\*--------------------------------------------------------------------------------*/
void FPGA_Deinit(void) {
    unsigned long flags;
    LOCAL_LOCK();
    if(gBlklink.InitDone == 0) {
        LOCAL_UNLOCK();
        return;
    }
	gBlklink.InitDone = 0;
    LOCAL_UNLOCK();
#if defined(CONFIG_AVM_POWER)
  if(gBlklink.PowerHandle) {
      PowerManagmentRelease(gBlklink.PowerHandle);
      gBlklink.PowerHandle = NULL;
  }
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    if(gBlklink.DbgHandle) {
        avm_DebugCallUnRegister(gBlklink.DbgHandle);
        gBlklink.DbgHandle = NULL;
    }
    if(gBlklink.DectControlHandle) {
        pcmlink_ul_unregister_dectcontrolnotification(gBlklink.DectControlHandle);
        gBlklink.DectControlHandle = NULL;
    }
    if(gBlklink.LinkHandle) {
        pcmlink_ul_release_pcmrouter(gBlklink.LinkHandle);
        gBlklink.LinkHandle = NULL;
        PCMRoute_Exit();
    }
}
/*--------------------------------------------------------------------------------*\
 * slot_blk:  Slot der Blockebene d.h. IMMER die Anbindung an dem CAPI-Stack
 *            Nur hier ist die Aenderung der Codec-Parameter sinnvoll (da verschiedene
 *            Ziel/Quellformate: HDLC, PCM, LIN, LIN16)
 * Aussnahme: LIN16 fuer Nebenstellen die Aenderung erfolgt in FPGA-Switch()
\*--------------------------------------------------------------------------------*/
static void set_codec_param_by_proto(unsigned int slot_blk, unsigned int slot_fpga, unsigned int Protocol, unsigned int ec) { 
    DBG_ERR("set_codec_param_by_proto: slot_blk=%x slot_fpga=%x Protocol %d ec=%d\n", slot_blk, slot_fpga, Protocol, ec);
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
    } else if(Protocol >= BLK_PROTO_DIALTONE) {
        /*--- hier wird kein EC benoetigt ---*/
        ec = 0;
    }
    PCMRoute_SetSlotFeatureParam(slot_blk, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    if((slot_fpga != PCMROUTE_NO_HANDLE) && (slot_fpga != SLOTIDX_POTS)) {
        /*--- falls Hardwarechannel uebergeben: EC/NO_EC setzen (Ausnahme: POTS EC wird ueber Statemachine gesetzt) ---*/
        PCMRoute_SetSlotFeatureParam(slot_fpga, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    }
}
/*--------------------------------------------------------------------------------*\
 * Codec entsprechend lokalem Protokoll einschleifen
 * slot_blk:  hier wird die Codec eingeschleift 
\*--------------------------------------------------------------------------------*/
static void set_codec_param_by_localproto(unsigned int slot_blk,unsigned int slot_fpga, struct _blockchan_inst *pchan_inst) {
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

            param.ToSink_MaxInDataSize   = LIN_TRANSFER_SIZE;          /*---- T30-Daten von der Faxquelle ---*/
            param.ToSink_MaxOutDataSize  = pchan_inst->rxblocksize;    /*--- SFF-Daten zum Stack ---*/
            param.ToSink_InSlotParam     = SLOT_LIN; 
            param.ToSink_OutSlotParam    = SLOT_CODEC;
            param.codec_specificparam    = codec_specificparam;
            /*--- Fall: T30 Input soll in SFF gewandelt werden ---*/
            /*--- zur Senke (Blockebene)  Daten an Blockebene als Pakete, von Blockebene nichts ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_CODEC, SLOT_CODEC);
            /*--- Codec in die Senke einschleifen ---*/
            PCMRoute_SetCODEC(slot_blk, capicodec_T30_to_sff, &param);
        } else {
            /*--- wir senden ein Fax ---*/
            param.FromSrc_MaxInDataSize  = pchan_inst->txblocksize;  /*---- die SFF-Daten ---*/
            param.FromSrc_MaxOutDataSize = LIN_TRANSFER_SIZE;        /*--- T30-Daten gehen linear raus ---*/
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
    } else if((LocalB1_Protocol & (1 << CAP20_B1_CAPICODEC16KHZ))) {
        /*--- Decoder konfigurieren: ---*/
        param.FromSrc_MaxInDataSize  = pchan_inst->txblocksize;
        param.FromSrc_MaxOutDataSize = LIN16KHZ_TRANSFER_SIZE;
        param.FromSrc_InSlotParam    = SLOT_CODEC;
        param.FromSrc_OutSlotParam   = SLOT_LIN16;
        /*--- Encoder konfigurieren: ---*/
        param.ToSink_MaxInDataSize   = LIN16KHZ_TRANSFER_SIZE;
        param.ToSink_MaxOutDataSize  = pchan_inst->rxblocksize;
        param.ToSink_InSlotParam     = SLOT_LIN16; 
        param.ToSink_OutSlotParam    = SLOT_CODEC;
        /*--- zur Senke (Blockebene)  Daten an/von Blockebene als Pakete ---*/
        PCMRoute_SetSlotCodecParam(slot_blk, SLOT_CODEC, SLOT_CODEC);
        /*--- Codec in die Senke einschleifen ---*/
        PCMRoute_SetCODEC(slot_blk, capicodec_flexible, &param);
    }
    PCMRoute_SetSlotFeatureParam(slot_blk, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    if((slot_fpga != PCMROUTE_NO_HANDLE) && (slot_fpga != SLOTIDX_POTS)) {
        /*--- falls Hardwarechannel uebergeben: EC/NO_EC setzen (Ausnahme: POTS EC wird ueber Statemachine gesetzt) ---*/
        PCMRoute_SetSlotFeatureParam(slot_fpga, ec ? 0 : SLOT_NO_EC, SLOT_NO_EC);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
}
/*--------------------------------------------------------------------------------*\
 * Oeffnet von der Blockebene einen BChan
 * LocalProtocol: B1-Protocol-Maske (z.B. Fax)
 * TxFlag: 1: BChan emfaengt Daten vom RxSlot (nur Mithoeren!)
 * TxFlag: 2: BChan emfaengt Daten vom RxSlot und der dazugehoerigen Verbindung ("Mitheorkonferenz") 
\*--------------------------------------------------------------------------------*/
unsigned int FPGA_Open(unsigned int BChan, unsigned int RxSlot, unsigned int TxFlag, unsigned int Protocol, unsigned int LocalProtocol){
    unsigned int slot_fpga, slot_blk, tone_idx, slot_voip, index;
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);

    DBG_TRC( "%s(%x) %x  TxFlag %x Protocol=%d(LocalProto:%x)\n", __func__, BChan, RxSlot, TxFlag, Protocol, LocalProtocol);
    if(pchan_inst == NULL) {
        DBG_ERR("%s: error: Bchan %d\n", __func__, BChan);
        return 1;
    }
    pchan_inst->LocalProto = LocalProtocol; 
    if(TxFlag && (BChan != BCHAN_D) && (BChan != BCHAN_DNT)) {
        unsigned char Rx1, Rx2;
        /*--- die Mithoerfunktion ---*/
        FPGA_SlotIdxFromRxTxSlot(RxSlot, &slot_fpga, NULL);
        FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
        if(slot_fpga == PCMROUTE_NO_HANDLE) {
            DBG_ERR("%s: invalid RxSlot %d\n", __func__, RxSlot);
            return 0;
        }
        fpga_set_sniffline(BChan, 1);
        pcmlink_ul_activity((long long)1 << BChan, 1); /*--- FS/Timer reanimieren ---*/
        set_codec_param_by_proto(slot_blk, slot_fpga, Protocol, 1);
        if(TxFlag == 1) {
            PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
        } else if(TxFlag == 2){
            PCMRoute_GetTimeSlot(slot_fpga, &Rx1, &Rx2);
            if(Rx1 == PCMROUTE_NO_HANDLE) {
                /*--- falls Rx2 verschaltet war !?  ---*/
                Rx1 = Rx2;
            }
            PCMRoute_SetTimeSlot(slot_blk, slot_fpga, Rx1);
        }
        return 0;
    }
    switch(BChan) {
       case BCHAN_D:
       case BCHAN_DNT:
           if(FPGA_HardwareSupport() & 0x1) {
               FPGA_SlotIdxFromBChan(BChan, &slot_fpga, &slot_blk);
               PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_OFF);  /*--- blk -> fpga ---*/
               PCMRoute_SetTimeSlot(slot_blk,  slot_fpga, PCMROUTE_OFF); /*--- fpga -> blk ---*/
           }
           break;
       case BCHAN_TMP:
            /*--- Standleitung ---*/
            pcmlink_ul_activity((long long)1 << BChan, 1); /*--- FS/Timer reanimieren ---*/
            FPGA_SlotIdxFromRxTxSlot(RxSlot, &slot_fpga, NULL);
            FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
            if(slot_fpga != PCMROUTE_NO_HANDLE) {
                FPGA_SetLeasedLine(slot_fpga, BChan); /*--- nur fuer Slics ---*/
                set_codec_param_by_proto(slot_blk, slot_fpga, Protocol, 1);
                PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
                PCMRoute_SetTimeSlot(slot_fpga, PCMROUTE_NO_HANDLE, slot_blk);
                /*--- PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_NO_HANDLE); ---*/
            }
#if defined(PCMROUTE_SUPPORT_PLC)
            if(Protocol != BLK_PROTO_HDLC) {
                PCMRoute_PLC(slot_blk, 1);
            } else {
                PCMRoute_PLC(slot_blk, 0);
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
        case BCHAN_VOIP1_:
        case BCHAN_VOIP2_:
        case BCHAN_VOIP3_:
        case BCHAN_VOIP4_:
        case BCHAN_VOIP5_:
            /*--- SIP-Loop ---*/
            pcmlink_ul_activity((long long)1 << BChan, 1); /*--- FS/Timer reanimieren ---*/
            /*--- hier erhalte ich den Slot-Idx von BCHAN_VOIPx ---*/
            FPGA_SlotIdxFromRxTxSlot(RxSlot, NULL, &slot_voip);
            FPGA_SlotIdxFromBChan(BChan, NULL, &slot_blk);
            DBG_TRC("%s: SIP-Loop =%x/%x\n", __func__, slot_blk, slot_voip);
            /*--- lokale Protokoll fuer die Quelle aktivieren ---*/
            index = BChan - BCHAN_VOIP1_;
            gBlklink.slot_SIPLoop[index] |= 0x2;
            if(LocalProtocol) {
                set_codec_param_by_localproto(slot_blk, PCMROUTE_NO_HANDLE, pchan_inst);
            } else {
                set_codec_param_by_proto(slot_blk, PCMROUTE_NO_HANDLE, Protocol, 1);
            }
            PCMRoute_SetTimeSlot(slot_voip, slot_blk, PCMROUTE_NO_HANDLE);
            PCMRoute_SetTimeSlot(slot_blk, slot_voip, PCMROUTE_NO_HANDLE);
            if(gBlklink.slot_SIPLoopProto[index]) {
                /*--- eine SIP-Loop: der  BCHAN_VOIPx schon verschaltet z.B. mit ALERT-TONES: diese muessen erhalten bleiben! ---*/
                FPGA_SetTimeslotbyProto(slot_blk, gBlklink.slot_SIPLoopProto[index], LocalProtocol, 0); /*--- Daten/Toene zur Blockebene ---*/
                FPGA_SetTimeslotbyProto(slot_voip, gBlklink.slot_SIPLoopProto[index], LocalProtocol, 0); /*--- Daten/Toene zur Senke von diesen Blockebenenslot ---*/
            }
#if defined(PCMROUTE_SUPPORT_PLC)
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
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
        case BCHAN_VOIP1:
        case BCHAN_VOIP2:
        case BCHAN_VOIP3:
        case BCHAN_VOIP4:
        case BCHAN_VOIP5:
            pcmlink_ul_activity((long long)1 << BChan, 1); /*--- FS/Timer reanimieren ---*/
            /*--- die VOIP-Channel: hier gibt es keine Hw-Channel dahinter ---*/
            FPGA_SlotIdxFromBChan(BChan, NULL, &slot_voip);
            DBG_TRC("%s: VOIP idx = %x\n", __func__, slot_voip);
            index = BChan - BCHAN_VOIP1;
            if(LocalProtocol) {
                set_codec_param_by_localproto(slot_voip, PCMROUTE_NO_HANDLE, pchan_inst);
            } else {
                set_codec_param_by_proto(slot_voip, PCMROUTE_NO_HANDLE, Protocol, 1);
            }
            gBlklink.slot_SIPLoop[index] |= 0x1;
            gBlklink.slot_SIPLoopProto[index]   = Protocol; /*--- hier merken, falls ... VOIP_ danach kommt, Protocol nicht zerstoeren ---*/ 
            FPGA_SetTimeslotbyProto(slot_voip, Protocol, LocalProtocol, 1); /*--- Daten/Toene zur Blockebene ---*/
            FPGA_ReplaceTimeslotbyProto(slot_voip, Protocol); /*--- Daten/Toene zur Senke von diesen Blockebenenslot ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
            if(LocalProtocol & (1 << CAP20_B1_T30)) {
                PCMRoute_PLC(slot_voip, 2);
            } else if(LocalProtocol & (1 << CAP20_B1_Bit64)) {
                /*--- ClearChannel-Mode: PLC aus ---*/
                PCMRoute_PLC(slot_voip, 0);
            } else if((Protocol != BLK_PROTO_HDLC)){
                PCMRoute_PLC(slot_voip, 1);
            } else {
                PCMRoute_PLC(slot_voip, 0);
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
       case BCHAN_POTS:
       case BCHAN_B1:
       case BCHAN_B2:
       case BCHAN_B1_:
       case BCHAN_B2_:
       case BCHAN_B1NT:
       case BCHAN_B2NT:
       /*--- case BCHAN_DECT1: ---*/
       /*--- case BCHAN_DECT2: ---*/
       /*--- case BCHAN_DECT3: ---*/
       /*--- case BCHAN_DECT4: ---*/
       /*--- case BCHAN_DECT5: ---*/
       /*--- case BCHAN_DECT6: ---*/
            pcmlink_ul_activity((long long)1 << BChan, 1); /*--- FS/Timer reanimieren ---*/
            /*--- hier gibt es Hw-Channel ---*/
            FPGA_SlotIdxFromBChan(BChan, &slot_fpga, &slot_blk);
            if(RxSlot != BChan) {
                /*--- der Hw-Channel wir mittels RxSlot gesetzt---*/
            	FPGA_SlotIdxFromRxTxSlot(RxSlot, &slot_fpga, NULL);
                DBG_TRC("%s: Hw-Channel from RxSlot idx %x <-> %x\n", __func__, slot_fpga, slot_blk);
                FPGA_SetLeasedLine(slot_fpga, BChan); /*--- nur fuer Slics ---*/
            } else {
                DBG_TRC("%s: HW-Chan idx  %x <-> %x\n", __func__, slot_fpga, slot_blk);
            }
            if(LocalProtocol) {
                set_codec_param_by_localproto(slot_blk, slot_fpga, pchan_inst);
            } else {
                /*--- falls PCM und Hw-BCHAN kein EC an! ---*/
                set_codec_param_by_proto(slot_blk, slot_fpga, Protocol, (Protocol == BLK_PROTO_TRANSP) ? 0 : 1); /*--- lokales Protokoll fuer die Quelle aktivieren ---*/
            }
            tone_idx =FPGA_SlotIdxFromBlockProto(Protocol);
            PCMRoute_SetTimeSlot(slot_fpga, slot_blk, PCMROUTE_NO_HANDLE);
            PCMRoute_SetTimeSlot(slot_blk, slot_fpga, PCMROUTE_NO_HANDLE);
            if(tone_idx != PCMROUTE_NO_HANDLE) {
                PCMRoute_SetTimeSlot(slot_fpga, tone_idx, PCMROUTE_NO_HANDLE);
                PCMRoute_SetTimeSlot(slot_blk, tone_idx, PCMROUTE_NO_HANDLE);
            }
#if defined(PCMROUTE_SUPPORT_PLC)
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
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
       default:
            DBG_ERR("%s:unknown Chan %x\n", __func__, BChan);
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
  Schliesst von der Blockebene einen BChan
  FromHold: wird benoetigt für HOLD 
  es wird die Verbindung nicht komplett beendet sondern nur der Multislot entfernt
  (FromHold vom BLK_Activate, aber nur fuer VOIP-Verbindungen) 
\*-------------------------------------------------------------------------------------*/
void FPGA_Close(unsigned int BChan, unsigned int FromHold) {
    unsigned char ConfRx, ConfRx2;
    int slot_fpga, slot_blk, slot_voip;
    unsigned int index;

    FPGA_SlotIdxFromBChan(BChan, &slot_fpga, &slot_blk);
    DBG_TRC( "%s:(%x) %x %x %s\n", __func__, BChan, slot_fpga, slot_blk, FromHold ? "FromHold" : "");
    if(fpga_check_sniffline(BChan, 1)) {
        /*--- Mithoerfunktion ---*/
        PCMRoute_SetTimeSlot(slot_blk, PCMROUTE_OFF, PCMROUTE_OFF);
        pcmlink_ul_activity((long long)1 << BChan, 0); /*--- FS/Timer aus, wenn kein BCHAN mehr offen ---*/
        return;
    }
    if((slot_blk != PCMROUTE_NO_HANDLE) && (gBlklink.slot_Callthrough[1] == slot_blk)) {
        /*--- Callthrough komplett aufloesen ---*/
        FPGA_SetCallthrough(PCMROUTE_NO_HANDLE, PCMROUTE_NO_HANDLE);
    }
    if(PCMRoute_IsConference(slot_fpga, &ConfRx, &ConfRx2)){
        /*--------------------------------------------------------------------------------*\
        ueber SetTimeslot kommt (evtl.) erst spaeter die Aufloesung der Konferenz, dann ist
        sie durch dieses FPGA_Close() nicht mehr "vollwertig" existent und es bleiben Verbindungs-
        leichen bestehen -> also hier schon komplett aufloesen
        \*--------------------------------------------------------------------------------*/
        DBG_TRC("[BLK]%s:(%x) Conferencing off (slot_idx=%x)\n", __func__ , BChan, slot_fpga);
        PCMRoute_SetTimeSlot(ConfRx, PCMROUTE_OFF, PCMROUTE_OFF);
        PCMRoute_SetTimeSlot(ConfRx2, PCMROUTE_OFF, PCMROUTE_OFF);
    }
    switch(BChan) {
       case BCHAN_D:
       case BCHAN_DNT:
            /*--- PCMRoute_DisconnectDuplexTimeSlot(slot_fpga); ---*/
            /* wegen extremer Verzögerung der Indications der E1-Zustandsmaschine
               muß ein einmal geöffneter D-Kanal immer offen bleiben, sonst verlieren wir das erste Packet */
            break;
       case BCHAN_TMP:
            pcmlink_ul_activity((long long)1 << BChan, 0); /*--- FS/Timer aus, wenn kein BCHAN mehr offen ---*/
            /*--- kein break ---*/
       case BCHAN_POTS:
       case BCHAN_B1:
       case BCHAN_B2:
       case BCHAN_B1_:
       case BCHAN_B2_:
       case BCHAN_B1NT:
       case BCHAN_B2NT:
       /*--- case BCHAN_DECT1: ---*/
       /*--- case BCHAN_DECT2: ---*/
       /*--- case BCHAN_DECT3: ---*/
       /*--- case BCHAN_DECT4: ---*/
       /*--- case BCHAN_DECT5: ---*/
       /*--- case BCHAN_DECT6: ---*/
            /*--- die HW-Channel immer komplett abbauen ---*/
            FPGA_SetLeasedLine(PCMROUTE_NO_HANDLE, BChan); /*--- passiert nur fuer SLIC's ---*/
            /*--- PCMRoute_GetTimeSlot(slot_blk, &Rx1, &Rx2); ---*/
            PCMRoute_DisconnectDuplexTimeSlot(slot_blk);
#if defined(PCMROUTE_SUPPORT_CODECS)
            PCMRoute_SetCODEC(slot_blk, capicodec_off, NULL);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN, SLOT_LIN);
#if defined(PCMROUTE_SUPPORT_PLC)
            PCMRoute_PLC(slot_blk, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            pcmlink_ul_activity((long long)1 << BChan, 0); /*--- FS/Timer aus, wenn kein BCHAN mehr offen ---*/
            break;
       /*--- die SIP-Loops  komplett abbauen ---*/
        case BCHAN_VOIP1_:
        case BCHAN_VOIP2_:
        case BCHAN_VOIP3_:
        case BCHAN_VOIP4_:
        case BCHAN_VOIP5_:
            index =  BChan - BCHAN_VOIP1_;
            if((gBlklink.slot_SIPLoop[index] & 0x1) == 0) {
                /*--- nur wenn voipd abgebaut: wenn dies nicht gemacht, so würde bei CT im "Codec unten"-Fall eine "VOIPx-Leiche" entstehen -> 2. CT geht nicht ---*/
                /*--- wenn es immer gemacht würde:im "Codec unten"-Fall geht Codec-Einstellung verloren ---*/
                gBlklink.slot_SIPLoopProto[index]   = 0; /* SVENT: wurde unten nicht zurück gesetzt */
                FPGA_SlotIdxFromBChan(index + BCHAN_VOIP1, NULL, &slot_voip);
                DBG_TRC("%s: SIP-Loop: set codec off/plc off: voip_idx %x\n", __func__, slot_voip);
#if defined(PCMROUTE_SUPPORT_CODECS)
                PCMRoute_SetCODEC(slot_voip, capicodec_off, NULL);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
#if defined(PCMROUTE_SUPPORT_PLC)
                PCMRoute_PLC(slot_voip, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            }
            gBlklink.slot_SIPLoop[index] &= ~0x2;
            /*--- PCMRoute_GetTimeSlot(slot_blk, &Rx1, &Rx2); ---*/
            PCMRoute_DisconnectDuplexTimeSlot(slot_blk);
#if defined(PCMROUTE_SUPPORT_CODECS)
            PCMRoute_SetCODEC(slot_blk, capicodec_off, NULL);/* SVENT: diese Seite muß doch auch der CODEC ausgeschaltet werden!?  */
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN, SLOT_LIN);
#if defined(PCMROUTE_SUPPORT_PLC)
            PCMRoute_PLC(slot_blk, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            pcmlink_ul_activity(((long long)1 << BChan) |
                                ((long long)1 << (index + BCHAN_VOIP1)), 0); /*--- FS/Timer aus, wenn kein BCHAN mehr offen ---*/
            break;
        case BCHAN_VOIP1:
        case BCHAN_VOIP2:
        case BCHAN_VOIP3:
        case BCHAN_VOIP4:
        case BCHAN_VOIP5:
            if(FromHold) {
                /*--- ein evtl. SLOT_MULTISRC kriegt seinen alten Slot wieder nach HOLD-Retrieve ---*/
                DBG_TRC("%s: restore slot after hold\n", __func__, slot_blk);
                PCMRoute_RestoreRxTimeSlot(slot_blk);
                break;
            }
            index =  BChan - BCHAN_VOIP1;
            gBlklink.slot_SIPLoop[index] &= ~0x1;
            if(gBlklink.slot_SIPLoop[index] & 0x2) {
                /*--- Nebenlaeufigkeit:  SIP-Loop aufgebaut, aber asychrones Close vom voipd zerstoert SIP-Loop-Connection !! ---*/
                DBG_TRC("%s: SIP-Loop exist -> set slot only to silence %x\n", __func__, slot_blk);
                PCMRoute_SetTimeSlot(slot_blk, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE); /*--- auf Ruhe schalten  ---*/
                break;
            }
            gBlklink.slot_SIPLoopProto[index]   = 0;
            /*--- die VOIP-Channel: hier gibt es keine Hw-Channel dahinter ---*/
            pcmlink_ul_activity((long long)1 << BChan, 0); /*--- FS/Timer aus, wenn kein BCHAN mehr offen ---*/
            PCMRoute_SetTimeSlot(slot_blk,  PCMROUTE_OFF, PCMROUTE_OFF);   /*--- blk  <- off ---*/
            PCMRoute_ReplaceRxTimeSlot(slot_blk, slot_blk);  /*---  Suche Senke: dort Ton aus - aber weiter vom VOIP-Chan hoeren ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
            PCMRoute_SetCODEC(slot_blk, capicodec_off, NULL);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
            PCMRoute_SetSlotCodecParam(slot_blk, SLOT_LIN, SLOT_LIN);
#if defined(PCMROUTE_SUPPORT_PLC)
            PCMRoute_PLC(slot_blk, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/
            break;
        default:
            DBG_ERR("%s:unknown Chan %x\n", __func__, BChan);
    }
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
    DBG_ERR("[BLK]%s(%x,%d) -> slot_blk %x\n", __func__, BChan, loeschen, slot_blk);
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
        unsigned int          ToneDuration __attribute__((unused)),
        unsigned int          GapDuration __attribute__((unused)),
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
    DBG_ERR("[BLK]%s(%x, slot_blk: %x to %02x %02x len: %d: '%s')\n", __func__, BChan, slot_blk, Rx1, Rx2, len, DTMFCharacters);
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
