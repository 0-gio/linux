/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/ubik2_debug.h>
#include "blk_priv.h"
#include "blk.h"
#include "zugriff.h"
#include "e1.h"
#include "critical.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"
#include "hdlc.h"

#include "pcmroute.h"
#include <linux/capi_codec.h>

/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg) ---*/
#define DBG_TRC(arg...)
#define DBG_ERR(arg...)     CA_PRINTF(arg)

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lset_protocol(struct _blockinst *pblkinst, unsigned int proto) {
    if(proto > BLK_PROTO_TRANSP) {
        pblkinst->ProgressProto = proto;
    } else {
        pblkinst->Proto         = proto;
        pblkinst->ProgressProto = 0;
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Meldungen an E1
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_EventHandler(struct _blockhandler *pblk, BCHAN BChan, unsigned int Event) {
	switch (Event) {
        case EVENT_OPEN_SUCCESS:
            DBG_TRC("[%x]Block_EventHandler: activation successfully finished!\n", BChan);
            if (pblk->E1_OpenReadyFunc != NULL)
                pblk->E1_OpenReadyFunc(BChan);
            break;

        case EVENT_ALREADY_OPEN:
            DBG_TRC("[%x]Block_EventHandler: already open!\n", BChan);
            if (pblk->E1_ErrFunc != NULL)
                pblk->E1_ErrFunc(BChan, E1_ERR_ALREADY_OPEN);
            return; /* return, da nicht auf anderem D-Kanal signalisiert werden muss */
        case EVENT_CAPICODEC_ERROR:
            DBG_TRC("[%x]Block_EventHandler: capi-codec error!\n", BChan);
            if (pblk->E1_ErrFunc != NULL)
                pblk->E1_ErrFunc(BChan, E1_CAPICODEC_ERROR);
            break;
        case EVENT_CLOSE_SUCCESS: {
            unsigned char DummySlot;
            DBG_TRC("[%x]Block_EventHandler: deactivation successfully finished!\n", BChan);
			SelectChan(BChan, NULL, &DummySlot, &DummySlot);
            if (pblk->E1_CloseReadyFunc != NULL)
                pblk->E1_CloseReadyFunc(BChan);
            break;
        }

        case EVENT_DATA_OVERFLOW_UNDERRUN:
            if (pblk->E1_ErrFunc != NULL)
                pblk->E1_ErrFunc(BChan, E1_ERR_DATA);
            break;

        default:
            DBG_ERR("[%x]Block_EventHandler: unknown event?!\n", BChan);
    }    
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Aktivierungs-Prozedur abschließen, Kanal ist erfolgreich geöffnet
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Activate(struct _blockinst *pblkinst) {
    struct _blockhandler *pblk = &BlockLayer; 
    assert(pblkinst);

    pblkinst->codec_error   = 0;
    pblkinst->ClosePending  = 0;
    pblkinst->TxLength      = 0;
    pblkinst->Active        = 1;    /* ab hier ist Tx/Rx initialisiert */
    Block_EventHandler(pblk, pblkinst->BChan, EVENT_OPEN_SUCCESS); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * interne Schließaktionen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Deactivate(struct _blockinst *pblkinst, unsigned int E1Ind, unsigned int FromHold){
    struct _blockhandler *pblk = &BlockLayer; 
    assert(pblkinst);
    DBG_TRC("Block_Deactivate: BChan=%x E1Ind=%d FromHold=%d\n", pblkinst->BChan, E1Ind, FromHold);
    if((pblkinst->LocalProto & (1 << CAP20_B1_T30)) && (pblkinst->LocalProto & 1)) { 
        /*--- im Modus Fax senden: Abbauwunsch, aber den Abbau muss der CodecTreiber bestimmen! ---*/
        int slot_blk;
        FPGA_SlotIdxFromBChan(pblkinst->BChan, NULL, &slot_blk);
        DBG_TRC("Block_Deactivate: BChan=%x fax signalize disconnect to codec-driver\n", pblkinst->BChan);
        PCMRoute_SetCODEC(slot_blk, capicodec_signalize_off, NULL);
        pblkinst->LocalProto = 0;
        return;
    }
    lset_protocol(pblkinst, 0);
    pblkinst->Active = 0;
    blk_act_disconn(pblkinst->RxSlot);
    FPGA_Close(pblkinst->BChan, FromHold);
    if(pblkinst->ClosePending == 2) {
		if (E1Ind == TRUE) {
            /*--- nicht Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS); aufrufen, würde chan freigeben!!! ---*/
            if (pblk->E1_CloseReadyFunc != NULL)
                pblk->E1_CloseReadyFunc(pblkinst->BChan);
		}
	} else if (E1Ind == TRUE) {
        Block_EventHandler(pblk, pblkinst->BChan, EVENT_CLOSE_SUCCESS);
    }
    EnterCritical();
    if(pblkinst->codec_specificparam) {
        CA_FREE(pblkinst->codec_specificparam);
        pblkinst->codec_specificparam = NULL;
    }
    LeaveCritical();
    pblkinst->ClosePending = 0;
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal öffnen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Activate( BCHAN         BChan,
                  unsigned int   Protocol,
                  BYTE*          ChannelAlloc,
                  unsigned int   TxBlockSize,
                  unsigned int   RxBlockSize,
                  unsigned long* RemoteProtocol) {
    unsigned int  DChan;
    unsigned char Dummy;
    unsigned int FromHold;
    struct _blockhandler *pblk = &BlockLayer; 
    struct _blockinst *pblkinst;
#if defined(_USE_ISDN_PASS_THROUGH_)
    blk_chn_t *p_blk_chn;
#endif

    if(ChannelAlloc) {
        DBG_TRC("[%x]BLK_Activate: Protocol= %d(%d) TxBlockSize=%d RxBlockSize=%d ChannelAlloc %24B\n", 
                 BChan, Protocol, *RemoteProtocol, TxBlockSize, RxBlockSize, ChannelAlloc);
    } else {
        DBG_TRC("[%x]BLK_Activate: EARLY_B3_CLOSE Protocol= %d(%d)\n", Protocol, *RemoteProtocol);
    }
    if (BChan == NO_CHAN) {
        DBG_ERR("[??]BLK_Activate: illegal BChan=%x\n", BChan);
        return;
    }
    DChan = BChanToDChan(BChan);
    if(DChan != NO_CHAN) {
        /*--- DKanal-Handling ---*/
#if defined(_USE_ISDN_PASS_THROUGH_)
        p_blk_chn = blk_get_blk_chn_by_chan(DChan);
        if(_ASSERT( NULL != p_blk_chn))
            return;
        if(NULL != p_blk_chn->p_parent->p_pass_through_dst_ctrlr){   /* this chan is bypassed */ 
            DBG_ERR("[%x]BLK_Activate: pass through mode, ignoring ...\n", BChan);
            dchn_deact_ind(p_blk_chn); 
            return;
        }
#endif
        dchn_act_req(DChan);
        return;        
    }
    pblkinst = getchan_inst(BChan);
    if(_ASSERT( NULL != pblkinst)) {
        return;
    }
    if(TxBlockSize) {
        pblkinst->txblocksize = TxBlockSize;
    }
    if(RxBlockSize) {
        pblkinst->rxblocksize = RxBlockSize;
    }
	if(ChannelAlloc == NULL) {/* close von PH_EARLYB3_REQ */	
        FromHold = pblkinst ->ProgressProto >= BLK_PROTO_HOLDTONE ? TRUE : FALSE; 
        if(pblkinst->ProgressProto >= BLK_PROTO_HOLDTONE) {
            pblkinst->ProgressProto = Protocol;
        }
        if(pblkinst->Active == 0) {
            Block_EventHandler(pblk, BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        } else {
           pblkinst->ClosePending = 1;
           Block_Deactivate(pblkinst, TRUE, FromHold); /*--- es muss bei Hold ein FPGA_Close ohne kompletten Verbindungsabbau erfolgen ! ---*/
        }
        return;
    }
	if (SelectChan(BChan, ChannelAlloc, &pblkinst->RxSlot, &Dummy) == CHAN_MAX) {
        /*--- SIP_LOOP ---*/
        lset_protocol(pblkinst, Protocol);
        Block_Activate(pblkinst);
        FPGA_Open(BChan, pblkinst->RxSlot, pblkinst->RxSlot, Protocol, *RemoteProtocol);
		return;
	}
    assert(BChan < BCHAN_B_VOIP_FIRST_);
#if defined(_USE_ISDN_PASS_THROUGH_)
    p_blk_chn = blk_get_blk_chn_by_chan(pblkinst->RxSlot);    /*--- leased line: RxSlot, sonst BChan == RxSlot ---*/
    if(_ASSERT( NULL != p_blk_chn))
        return;
    if (NULL != p_blk_chn->p_parent->p_pass_through_dst_ctrlr ){   /* this chan is bypassed */ 
        DBG_ERR("[%x]BLK_Activate: pass through mode, ignoring ...\n", BChan);
        Block_EventHandler(pblk, BChan, EVENT_CLOSE_SUCCESS);
        return;
    }
#endif
    if(pblkinst->Active){
        /* bereits offen? */
        if((pblkinst->Proto != BLK_PROTO_HDLC) && (Protocol != BLK_PROTO_HDLC)) {
            lset_protocol(pblkinst, Protocol);
            if ( pblkinst->ClosePending != 0 ) {
                pblkinst->ClosePending = 2; /* sorgt fuer Reopen, falls Close noch nicht durch ist */
            }
            pblkinst->TxLength = 0;
            /* connect delic vip channel to pcm for ISDN channels */ 
            DBG_TRC("[%x]BLK_Activate: #blk_act_conn(%x)\n", BChan, pblkinst->RxSlot);
            if(_ASSERT(blk_act_conn(pblkinst->RxSlot))) {   /*--- leased line: RxSlot, sonst BChan == RxSlot ---*/
                return;
            }  
            pblkinst->Active   = 1;    /* Ruecksetzen wegen Wait-to-Send-Countdown */
            FPGA_Open(BChan, pblkinst->RxSlot, pblkinst->RxSlot, Protocol, *RemoteProtocol);
            Block_EventHandler(pblk, BChan, EVENT_OPEN_SUCCESS);
            return; 
        }
        hdlc_reset(pblkinst->HDLCCodec, 0, 8);
        /* Kanal bereits offen: erst lokal schließen und anschließend neu öffnen */
        Block_Deactivate(pblkinst, FALSE, 0);
    }
    /* connect delic vip channel to pcm */ 
    DBG_TRC("[%x]BLK_Activate: blk_act_conn(%x)\n", BChan, pblkinst->RxSlot);
    if (_ASSERT(blk_act_conn(pblkinst->RxSlot))){  /*--- leased line: RxSlot, sonst BChan == RxSlot ---*/
        return;
    }
    lset_protocol(pblkinst, Protocol);
    Block_Activate(pblkinst);
    /*--- jetzt den Channel oeffnen ---*/
    FPGA_Open(BChan, pblkinst->RxSlot, pblkinst->RxSlot, Protocol, *RemoteProtocol);
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal schließen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan) {
    unsigned int DChan;
    struct _blockhandler *pblk = &BlockLayer; 
    struct _blockinst *pblkinst;
    
    DBG_TRC("[%x]BLK_Deactivate\n", BChan);
    if (BChan == NO_CHAN) {
        DBG_ERR("[??]BLK_Deactivate illegal BChan=%x\n", BChan);
        return;
    }
    DChan = BChanToDChan(BChan);
    if(DChan != NO_CHAN) {
        /*--- D-Kanal-Handling ---*/
        dchn_deact_req(DChan);
		return;
    }
    pblkinst = getchan_inst(BChan);
    if(pblkinst->Active == 0) {
        Block_EventHandler(pblk, BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        return;
    }
    pblkinst->ClosePending = 1;   
    Block_Deactivate(pblkinst, TRUE, 0);    /* Abbau lokal bestätigen, es gibt keine Message von unten */
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Loopback-Steuerung ( für alle blk-controller ISDN) )
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HardwareLoopback(unsigned int Activate)
{
#if defined(_USE_TEST_MODES_)
    int i;
    blk_ctrlr_t *p_blk_ctrlr;
    for ( i=0; i<N_BLK_CTRLR; i++ )
    {
        if ( _ASSERT( NULL != ( p_blk_ctrlr = blk_get_ctrlr( i ))))
            return ;
        if ( p_blk_ctrlr->mode & CTRLR_MODE_S0 )
        {  /* loop B1/B2 from RX to TX by DELIC crossswitch */ 
           blk_set_test_mode( i, Activate ? TEST_MODE_EXT_LOOP : TEST_MODE_NO );
        }
    }
#else
    DBG_ERR("BLK_HardwareLoopback: NOT IMPLEMENTED\n"); 
    PARAM_NOT_USED(Activate);
#endif
}
/*--------------------------------------------------------------------------------*\
    codec-specific parameter (cstruct)
    T30/T30Ext: 
    len
    short     T30_Ext;
    short     T30_ResOption;
    short     T30_Format;
    cstruct   T30_StationID[]
    cstruct   T30_HeadLine[]
\*--------------------------------------------------------------------------------*/
void BLK_SetFaxParam(unsigned BChan, unsigned T30_Ext, unsigned T30_ResOpt, unsigned T30_Format,
                     unsigned char *T30_StationID, unsigned char *T30_HeadLine) {
    unsigned char *p, *param;
    struct _blockinst *pchan_inst = getchan_inst(BChan);
    unsigned int len = 1;
    if(pchan_inst == NULL){
        assert(pchan_inst != NULL);
        return;
    }
    if(pchan_inst->codec_specificparam) {
        EnterCritical();
        CA_FREE(pchan_inst->codec_specificparam);
        pchan_inst->codec_specificparam = NULL;
        LeaveCritical();
    }
    len += sizeof(T30_Ext) + sizeof(T30_ResOpt) + sizeof(T30_Format) + T30_StationID[0] + 1 + T30_HeadLine[0] + 1;
    DBG_TRC("[%x]SetFAXParam: %d %d %d '%s' '%s'\n", BChan, T30_Ext, T30_ResOpt, T30_Format, T30_StationID, T30_HeadLine);
    param = CA_MALLOC(len);
    if(param) {
        p = param;
        *p++ = len - 1;
        SET_WORD(p, T30_Ext),        p += 2;
        SET_WORD(p, T30_ResOpt),     p += 2;
        SET_WORD(p, T30_Format),     p += 2;
        memcpy(p, T30_StationID,  T30_StationID[0] + 1), p +=  T30_StationID[0] + 1;
        memcpy(p, T30_HeadLine,  T30_HeadLine[0] + 1);
        DBG_TRC("[%x]SetFAXParam: len=%d, %*B\n", BChan, len, len, param);
        pchan_inst->codec_specificparam = param;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int BLK_GetCodecErrorCode(unsigned BChan, unsigned char **ncpi) {
    struct _blockinst *pchan_inst = getchan_inst(BChan);
    /*--- CA_PRINTF("BLK_GetCodecErrorCode: %d: %x", BChan, pchan_inst->codec_error); ---*/
    *ncpi = NULL;
    if(pchan_inst == NULL){
        assert(pchan_inst != NULL);
        return 0x3301;
    }
    EnterCritical();
    if(pchan_inst->codec_specificretparam) {
        *ncpi =  pchan_inst->codec_specificretparam;
        pchan_inst->codec_specificretparam = NULL;
    }
    LeaveCritical();
    return (pchan_inst->codec_error == 0x3490) ? 0 : pchan_inst->codec_error;
}
