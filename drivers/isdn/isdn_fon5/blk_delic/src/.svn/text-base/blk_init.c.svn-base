/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/* Es muss ein Controller definiert sein, sonst fehlen wichtige Zeilen. */
#if !defined(__AR7__)
#error unkown controller
#endif

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <asm/mips-boards/prom.h>
#include <linux/kernel.h>
#include <linux/ubik2_ul.h>
#include <linux/ubik2_debug.h>
#include <linux/string.h>

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "lower.h"
#include "critical.h"
#include "zugriff.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"
#include "hdlc.h"

#include "delic_debug.h"
#include "pcmroute.h"

#if defined(PCMROUTE_SUPPORT_CODECS)
#include <linux/capi_codec.h>                   /*--- benoetigt Codectreiber! ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

#if !defined(NDEBUG)
#define DBG_ERR(arg...)  CA_PRINTF(arg)   
#else/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg...)
#endif/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

#define DBG_TRC(arg...)
/*--- #define DBG_TRC                DBG_ERR ---*/
/*-------------------------------------------------------------------------------------------------------------------*\
 * global
\*-------------------------------------------------------------------------------------------------------------------*/
struct _blockhandler BlockLayer;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B1Protocol(_cap20_B1Protocol CAPI20_B1Proto){
    struct _blockhandler *pblk = &BlockLayer;
    /*--- DBG_TRC("BLK_Support_B1Protocol: %x %d\n", pblk->B1_Protocol, CAPI20_B1Proto); ---*/
    return (pblk->B1_Protocol & (1 << CAPI20_B1Proto)) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B2Protocol(_cap20_B2Protocol CAPI20_B2Proto){
    struct _blockhandler *pblk = &BlockLayer;
    /*--- DBG_TRC("BLK_Support_B2Protocol: %x %d\n", pblk->B2_Protocol, CAPI20_B2Proto); ---*/
    return (pblk->B2_Protocol & (1 << CAPI20_B2Proto)) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_B3Protocol(_cap20_B3Protocol CAPI20_B3Proto){
    struct _blockhandler *pblk = &BlockLayer;
    /*--- DBG_TRC("BLK_Support_B2Protocol: %x %d\n", pblk->B3_Protocol, CAPI20_B3Proto); ---*/
    return (pblk->B3_Protocol & (1 << CAPI20_B3Proto)) ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int BLK_Support_InternalCODECS(_cap20_B1Protocol CAPI20_B1Proto){
#if defined(PCMROUTE_SUPPORT_CODECS)
    if((CAPI20_B1Proto == CAP20_B1_CAPICODEC)) {
        return PCMRoute_InternalCODEC(capicodec_flexible);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    return 0;
}
#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void capicodec_availstatus(enum _capicodec_id codec_id, unsigned int on){
    struct _blockhandler *pblk = &BlockLayer;
    unsigned int BitVal = 0;
    DBG_ERR("capicodec_availstatus: codec_id %d %d\n", codec_id, on);
    switch(codec_id) {
        case capicodec_T30_to_sff:
            BitVal = 1 << CAP20_B1_T30;
            /*--- bei Fax muessen auch B2 und B3 auf T30 gesetzt werden ---*/
            if(on) {
                pblk->B2_Protocol |= 1 << CAP20_B2_T30;
                pblk->B3_Protocol |= 1 << CAP20_B3_T30;
                pblk->B3_Protocol |= 1 << CAP20_B3_T30Ext;
            } else {
                pblk->B2_Protocol &= ~(1 << CAP20_B2_T30);
                pblk->B3_Protocol &= ~(1 << CAP20_B3_T30);
                pblk->B3_Protocol &= ~(1 << CAP20_B3_T30Ext);
            }
            break;
        case capicodec_flexible:
            BitVal = (1 << CAP20_B1_CAPICODEC) |
#if defined(PCMROUTE_SUPPORT_16KHZ) 
                (1 << CAP20_B1_CAPICODEC16KHZ) |
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ)  ---*/
                0;
            break;
        default:
            break;
    }
    if(on) {
        pblk->B1_Protocol |= BitVal;
    } else {
        pblk->B1_Protocol &= ~BitVal;
    }
    CAPI_Add_GlobalOption(0);   /*--- triggere "Neubau" von CAPI_GetProfile ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void capicodec_disconnectind(unsigned char slot_idx, enum _capicodec_id codec_id, unsigned int error, unsigned char *param) {
    struct _blockhandler *pblk = &BlockLayer;
    unsigned int BChan = PCMRoute_GetRefChan(slot_idx);
    struct _blockinst *pchan_inst = getchan_inst(BChan);

    if(pchan_inst) {
        EnterCritical();
        if(pchan_inst->codec_specificretparam) {
            CA_FREE(pchan_inst->codec_specificretparam);
            pchan_inst->codec_specificretparam = NULL;
        }
        if(param) {
            /*--- cstruct  ---*/
            unsigned int cstruct_len;
            unsigned char *p;
            p = extract_length(param, &cstruct_len);
            pchan_inst->codec_specificretparam = CA_MALLOC(cstruct_len + p - param);
            if(pchan_inst->codec_specificretparam) {
                memcpy(pchan_inst->codec_specificretparam, param, cstruct_len + p - param);
            }
        }
		LeaveCritical();
        if(pchan_inst->codec_error == 0) {
            DBG_ERR("capicodec_disconnectind: slot_idx %x -> BChan %d id=%x error =%x\n", slot_idx, BChan, codec_id, error);
            pchan_inst->codec_error = error;
            Block_EventHandler(pblk, BChan, EVENT_CAPICODEC_ERROR);
        }
    }
}
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * Auswahl des HW-Channels anhand der channel-allocation-info - nur fuer BKanaele !
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int SelectChan(unsigned int BChan, unsigned char *ChannelAlloc, unsigned char* RxSlot, unsigned char* TxSlot) {
    unsigned int i;
    *RxSlot = BChan;
    *TxSlot = BChan;
    DBG_TRC("SelectChan: %x ChannelAlloc %p\n", BChan,  ChannelAlloc);

	if(BChan >= BCHAN_MAX) {
        DBG_ERR("SelectChan: wrong BChan %x\n", BChan); 
		return NO_CHAN;
	}
    /* ab hier nur noch B-Channel */ 
    EnterCritical();
    if (ChannelAlloc == NULL){
        LeaveCritical();
        return NO_CHAN;
    }
    assert(ChannelAlloc[0] == 0); /*--- nur BKanaele ---*/
    if((!(BChan & 0x1) && ((ChannelAlloc[1] & 0x7f) == 0x7f) && ((ChannelAlloc[2] & 0x7f) == 0x00)) ||
       ( (BChan & 0x1) && ((ChannelAlloc[1] & 0x7f) == 0x00) && ((ChannelAlloc[2] & 0x7f) == 0x7f))) {
        /*--- keine Standleitung wenn gerade BKanaele: 0x0 0xff 0x0, ungerade BKanaele: 0x0 0x0 0xff  ---*/
        if( BChan >= BCHAN_B_VOIP_FIRST_ ){
            LeaveCritical();
            return CHAN_MAX;
        }
        LeaveCritical();
        return BChan;
    }
    assert(BChan < BCHAN_B_VOIP_FIRST_);
    for(i = 1; i < BCHAN_B_VOIP_FIRST_; i++) {
        if((ChannelAlloc[i] & 0x7f) == 0x7f) {
            *RxSlot = i-1;
            *TxSlot = i-1;
            break;
        }
    }
    DBG_TRC("SelectChan: %x leased line with %x\n", BChan, *RxSlot, ChannelAlloc);
    LeaveCritical();
    return BChan;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanalnummern-Konvertierung
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BChanToDChan(unsigned int BChan) {
    if(ChM_IsDChan( BChan)){
        return (ChM_GetChannelNr(BChan) + CHAN_D_FIRST); 
    }
    return NO_CHAN;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BCHAN DChanToBChan(int Chan) {
    assert(Chan >= CHAN_D_FIRST);
    return ChM_CreateChanId(ChC_DChanId, Chan - CHAN_D_FIRST);
}
/*-------------------------------------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------------------------------------*/ 
static void BlockFree_BlockHandler(struct _blockhandler *pblk) {
    int chan;
    for(chan = 0; chan < CHAN_MAX; chan++) {
		if(pblk->inst[chan].HDLCCodec) {
            hdlc_deactivate(pblk->inst[chan].HDLCCodec);
        }
        if(pblk->inst[chan].hdlc_txbuffer) {
            CA_FREE(pblk->inst[chan].hdlc_txbuffer);
            pblk->inst[chan].hdlc_txbuffer = NULL;
        }
        if(pblk->inst[chan].codec_specificparam) {
            CA_FREE(pblk->inst[chan].codec_specificparam);
            pblk->inst[chan].codec_specificparam = NULL;
        }
        if(pblk->inst[chan].codec_specificretparam) {
            CA_FREE(pblk->inst[chan].codec_specificretparam);
            pblk->inst[chan].codec_specificretparam = NULL;
        }
    }
    memset(pblk, 0, sizeof(struct _blockhandler));
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialisierung
 * return: 1 if error else 0
\*-------------------------------------------------------------------------------------------------------------------*/ 
int BLK_Init(unsigned int Base,                                      /* base addr. of DELIC */ 
              unsigned int Irq,
              void (*OnOpenReady)(BCHAN),
              void (*OnCloseReady)(BCHAN),
              void (*OnRx)(BCHAN, BYTE *, unsigned int, unsigned int),
              unsigned int (*OnTx)(BCHAN, BYTE **, unsigned int *),
              void (*OnError)(BCHAN, unsigned int),
              void (*SetTimer)(unsigned int, unsigned int),
              void (*StopTimer)(unsigned int),
              unsigned int MaxBlockSize) {
    int chan, ret;
    struct _blockhandler *pblk = &BlockLayer; 
    char *p_hw_revision = NULL;
    
    DBG_INIT( TRC );  /* init of debug level */ 

    PRINT_BLK_CFG( "DELIC-BLK" );

    p_hw_revision = prom_getenv("HWRevision");
    if ( NULL != p_hw_revision ) {
        DBG( TRC, ( HEAD_F "HWRevision: %s" _LF_, HEAD, p_hw_revision ));
        if ( _ASSERT( VIP_TYPE_INVALID == g_vip_type ))
            return 1;
        if ( NULL != strstr( p_hw_revision, "103" ))
            g_vip_type = VIP_TYPE_VIP;
        else if ( NULL != strstr( p_hw_revision, "104" ))
            g_vip_type = VIP_TYPE_VIP_8;
        else 
        {
            DBG( ERR, ( HEAD_F "invalid HWRevision: %s" _LF_, HEAD, p_hw_revision ));
            return 1;
        }
    } else {
        DBG( ERR, ( HEAD_F "HWRevision not found" _LF_, HEAD ));
        return 1;
    }
    g_isdn_base = Base;
    g_irq = Irq;

    delic_hw_init( );

    memset(pblk, 0, sizeof(struct _blockhandler));

    pblk->E1_OpenReadyFunc  = OnOpenReady;   
    pblk->E1_CloseReadyFunc = OnCloseReady;
    pblk->E1_TxFunc         = OnTx;
    pblk->E1_RxFunc         = OnRx;
    pblk->E1_ErrFunc        = OnError;
    pblk->E1_SetTimerFunc   = SetTimer;
    pblk->E1_StopTimerFunc  = StopTimer;

    pblk->BuffSize = MaxBlockSize;

    DBG_TRC("BLK_Init:BASE ADDR: %#x, IRQ: %d\n", g_isdn_base, Irq); 
    E1_SetTxBlockSize(0, MAX_ROUTING_BUFFERSIZE); /* setzt die Blocksize für alle B-Channel */

    hdlc_init();
    for(chan = 0; chan < sizeof(pblk->inst) / sizeof(pblk->inst[0]); chan++) {
		pblk->inst[chan].BChan    = chan;
        pblk->inst[chan].HDLCCodec  = hdlc_activate(chan,
                                              Block_TxHDLCFrame,
                                              Block_TxHDLCFrameIdle,
                                              Block_RxHDLCFrame,
                                              0,
                                              8, 
                                              pblk->BuffSize);
		if(pblk->inst[chan].HDLCCodec == NULL) {
			BlockFree_BlockHandler(pblk);
            return 1;
        }
        pblk->inst[chan].hdlc_txbuffer = CA_MALLOC(PCM_TRANSFER_SIZE);
        if(pblk->inst[chan].hdlc_txbuffer == NULL) {
			BlockFree_BlockHandler(pblk);
            return 1;
        }
        /*--- DBG_TRC("BLK_Init: %x HDLCCodec =%p\n", chan, pblk->inst[chan].HDLCCodec); ---*/
    }
    blk_init();
    if (! delic_init()) {
        DBG( INF, ( HEAD_F "delic_init failed ...\n", HEAD )); 
        BlockFree_BlockHandler(pblk);
        return 1;                                       /* 1 == error  */ 
    }
    /*--- erst NACH aufsetzen der HDLC-Coder Callbacks registrieren ---*/
    ret = FPGA_Init();
    if(ret) {
        BlockFree_BlockHandler(pblk);
        return 1;
    }
#if defined(_USE_PROC_FS_)
    delic_proc_init( );
#endif
#if defined(PCMROUTE_SUPPORT_16KHZ) 
    pblk->B1_Protocol = (1 << CAP20_B1_Bit64Linear16KHZ);
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ)  ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
    PCMRoute_CODECCallbackIndications(capicodec_availstatus, capicodec_disconnectind);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    return 0;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Verlassen des Moduls
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deinit(void) {
    struct _blockhandler *pblk = &BlockLayer; 
    DBG( INF, ( HEAD_F" "_LF_, HEAD )); 
    delic_exit( );
    FPGA_Deinit();
    BlockFree_BlockHandler(pblk);
    hdlc_deinit();
    blk_exit( );
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Hardware scharfschalten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Start(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*---------------------------------------------------------------------------*\
 * if HW channel is free -> return TRUE
\*---------------------------------------------------------------------------*/
unsigned int BLK_TestForFreeHWChannel(unsigned int BChan) {
#if defined(NEW_CHNS) && 0
    struct _blockhandler *pblk = &BlockLayer; 
    unsigned int chan = 0; 
    while ( chan < N_CHANS ) {
	    if ( ChanToBChan( chan ) == NO_CHAN ) {
            DBG( INF, ( HEAD_F HEAD_BCHAN_F "is free: %d" _LF_, HEAD, HEAD_BCHAN( BChan ), chan )); 
            return TRUE;
        }
    }
#else
    DBG( INF, ( HEAD_F HEAD_BCHAN_F "" _LF_, HEAD, HEAD_BCHAN( BChan ))); 
#endif
    return TRUE;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Einschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_EnableTimer(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Ausschalten des Timer-IRQ
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_DisableTimer(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * EEPROM auslesen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int BLK_EepromReadBuffer(unsigned int Controller, unsigned char* Buffer, unsigned int ByteCount) {
    PARAM_NOT_USED(Controller);
    PARAM_NOT_USED(Buffer);
    PARAM_NOT_USED(ByteCount);
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
    return 0;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * "Power Down"-Zustand vorbereiten
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerDown(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Aufwachen aus "Power Down"
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_PowerUp(unsigned int Initialize) {
    PARAM_NOT_USED(Initialize);
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Scheduler-Poll
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Poll(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * E1-Timer-Handler, wird nicht verwendet
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HandleTimer(void) {
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Karten-Controller prüfen
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int CheckController(unsigned int CardBase, unsigned int* CardInfo) {
    PARAM_NOT_USED(CardBase);
    PARAM_NOT_USED(CardInfo);
    DBG( INF, ( HEAD_F _LF_, HEAD )); 
    return 0;
}
