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
#include <linux/pcmlink_ul.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"
#include "lower.h"
#include "zugriff.h"
#include "debug.h"
#include "hdlc.h"
#include "trace.h"
#include <linux/pcmroute.h>
#include <linux/capi_codec.h>

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif /*--- #ifdef CONFIG_AVM_POWERMETER ---*/

/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg) ---*/
#define DBG_TRC(arg...)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void lset_protocol(struct _blockchan_inst *pchan_inst, unsigned int proto) {
    if(proto > BLK_PROTO_TRANSP) {
        pchan_inst->ProgressProto = proto;
    } else {
        pchan_inst->Proto         = proto;
        pchan_inst->ProgressProto = 0;
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal öffnen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Activate(BCHAN          BChan,
                  unsigned int   Protocol,
                  BYTE*          ChannelAlloc,
                  unsigned int   TxBlockSize,
                  unsigned int   RxBlockSize,
                  unsigned long* RemoteProtocol) {
    unsigned char RxSlot = 0;
    unsigned char TxFlag = 0;
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    if(pchan_inst == NULL){
        assert(pchan_inst != NULL);
        return;
    }
    if(TxBlockSize) {
        pchan_inst->txblocksize = TxBlockSize;
    }
    if(RxBlockSize) {
        pchan_inst->rxblocksize = RxBlockSize;
    }
    DBG_TRC("{%s} BChan=%x %s Protocol=%d(%x) TxBlockSize=%d RxBlockSize=%d\n", __func__, BChan, ChannelAlloc ? "" : "EARLY_B3_CLOSE", Protocol, *RemoteProtocol, TxBlockSize, RxBlockSize);
	if (Protocol == BLK_PROTO_CLIP_DETECT) {
        return; /* macht schon der Ubik2, aufruf von Close nicht noetig */
    }
	if (ChannelAlloc == NULL) {   /* close von PH_EARLYB3_REQ */	
        unsigned int FromHold = pchan_inst->ProgressProto >= BLK_PROTO_HOLDTONE ? TRUE : FALSE; 
        if(pchan_inst->ProgressProto >= BLK_PROTO_HOLDTONE) {
            pchan_inst->ProgressProto = Protocol;
        }
        if(pchan_inst->Active == 0) {
            Block_EventHandler(pchan_inst->BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        } else {
           pchan_inst->ClosePending = 1;
           Block_Deactivate(pchan_inst, TRUE, FromHold); /*--- es muss bei Hold ein FPGA_Close ohne kompletten Verbindungsabbau erfolgen ! ---*/
        }
        return;
    }
    BChan = SelectChan(BChan, ChannelAlloc, &RxSlot, &TxFlag);    /* Zuordnung BChan -> RxTxSlots festlegen */
    switch(BChan) {
        case BCHAN_DNT:
#if !defined(NT_D_CHANNEL)
            return;
#endif
        case BCHAN_D:
            /*--- Der NT-Kanal wird immer offengehalten: kein hdlc_reset(), da die Verzoegerung zu lang ist zwischen S0-Activate und Chan-Activate ---*/
            /*--- hdlc_reset(Block_HDLCCodec[Chan], HDLC_INTERFRAME_ONES, 8); ---*/
            pchan_inst->Proto = BLK_PROTO_HDLC;
            /*--- FPGA_Open(BChan, 0, 0, 0, 0); ---*/ /* wegen nicht mehr zu machendem Close erst mit ACK_IND machen */
            TraceRxIRQ(BChan, TRACE_SPEC_D2_MSG("BLK:AKT_REQ"), TRACE_SPEC_D2_MSGSIZE("BLK:AKT_REQ"));
            Block_S0Activate(pchan_inst);
            return;
        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: activate\n", BChan));
            if (pchan_inst->Active) {
                /* bereits offen? */
                if ((pchan_inst->Proto != BLK_PROTO_HDLC) && (Protocol != BLK_PROTO_HDLC)) {
                    lset_protocol(pchan_inst, Protocol);
                    if (pchan_inst->ClosePending != 0) {
                        pchan_inst->ClosePending = 2; /* sorgt fuer Reopen, falls Close noch nicht durch ist */
                    }
                    pchan_inst->TxLength = 0;
                    pchan_inst->Active   = 1;    /* Ruecksetzen wegen Wait-to-Send-Countdown */
                    Block_EventHandler(BChan, EVENT_OPEN_SUCCESS);
                    FPGA_Open(BChan, RxSlot, TxFlag, Protocol, *RemoteProtocol);
                    return;
                }
                hdlc_reset(pchan_inst->HDLCCodec, 0, 8);
                /* Kanal bereits offen: erst lokal schließen und anschließend neu öffnen */
                Block_Deactivate(pchan_inst, FALSE, FALSE);
            }
            lset_protocol(pchan_inst, Protocol);
            Block_Activate(pchan_inst);    /* Aufbau lokal bestätigen, es gibt keine Message von unten */
            FPGA_Open(BChan, RxSlot, TxFlag, Protocol, *RemoteProtocol);
            return;
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aktivierungs-Prozedur abschließen, Kanal ist erfolgreich geöffnet
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Activate(struct _blockchan_inst *pchan_inst) {

    pchan_inst->codec_error  = 0;
    pchan_inst->ClosePending = 0;
    pchan_inst->TxLength     = 0;
    pchan_inst->Active       = 1;    /* ab hier ist Tx/Rx initialisiert */

    switch (pchan_inst->BChan) {
        case BCHAN_B1:
        case BCHAN_B2:
        case BCHAN_B1_:
        case BCHAN_B2_:
        case BCHAN_B1NT:
        case BCHAN_B2NT:
			if (pchan_inst->Proto != BLK_PROTO_HDLC) {
				BLK_TxStart(pchan_inst->BChan);
			}
            break;

        case BCHAN_DNT:
#ifdef CONFIG_AVM_POWERMETER
            PowerManagmentRessourceInfo(powerdevice_isdnnt, PM_ISDN_SET_E1STATUS(1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DNT, 1); /*--- FS an wenn DNT aktiviert wird ---*/
            FPGA_Open(pchan_inst->BChan, 0, 0, 0, 0);
            break;
        case BCHAN_D:
#ifdef CONFIG_AVM_POWERMETER
            PowerManagmentRessourceInfo(powerdevice_isdnte, PM_ISDN_SET_E1STATUS(1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DTE, 1); /*--- FS an wenn DTE aktiviert wird ---*/
            FPGA_Open(pchan_inst->BChan, 0, 0, 0, 0);
            break;
    }
    Block_EventHandler(pchan_inst->BChan, EVENT_OPEN_SUCCESS); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal schließen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    if(pchan_inst == NULL){
        assert(pchan_inst != NULL);
        return;
    }
    DBG_TRC("BLK_Deactivate: BChan=%x Active=%d Proto=%d (Progress=%d)\n", BChan, pchan_inst->Active, pchan_inst->Proto, pchan_inst->ProgressProto);
#if !defined(NT_D_CHANNEL)
    if (BChan == BCHAN_DNT) {
        return;
    }
#endif
    if((pchan_inst->BChan == BCHAN_D) || (pchan_inst->BChan == BCHAN_DNT)) {
        TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("BLK:DEAKT_REQ"), TRACE_SPEC_D2_MSGSIZE("BLK:DEAKT_REQ"));
        Block_S0Deactivate(pchan_inst);
        Block_Deactivate(pchan_inst, TRUE, FALSE);
        return;
    }
    if(pchan_inst->Active == 0) {
        Block_EventHandler(pchan_inst->BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        return;
    }
                              
	if (pchan_inst->ProgressProto >= BLK_PROTO_HOLDTONE) {     /* oder Holdtone !! */
		if (E1_CloseReadyFunc != NULL) {
			E1_CloseReadyFunc(BChan); 				  /* nur Close Success nach oben */
        }
        return;
	}
    /* Wenn nichts mehr zu senden ist, sofort schließen,              */
    /* sonst erst alles senden (Deaktivierung dann im Tx-Callback).   */
   pchan_inst->ClosePending = 1;
   Block_Deactivate(pchan_inst, TRUE, FALSE);    /* Abbau lokal bestätigen */
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * interne Schließaktionen
 * FromHold: fuer FPGA_Close: nur MULTISRC-Slot rausschmeissen 
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Deactivate(struct _blockchan_inst *pchan_inst, unsigned int E1Ind, unsigned int FromHold) {
    DBG_TRC("Block_Deactivate: BChan=%x E1Ind=%d FromHold=%d\n", pchan_inst->BChan, E1Ind, FromHold);
    if((pchan_inst->LocalProto & (1 << CAP20_B1_T30)) && (pchan_inst->LocalProto & 1)) { 
        /*--- im Modus Fax senden: Abbauwunsch, aber den Abbau muss der CodecTreiber bestimmen! ---*/
        int slot_blk;
        FPGA_SlotIdxFromBChan(pchan_inst->BChan, NULL, &slot_blk);
        DBG_TRC("Block_Deactivate: BChan=%x fax signalize disconnect to codec-driver\n", pchan_inst->BChan);
        PCMRoute_SetCODEC(slot_blk, capicodec_signalize_off, NULL);
        pchan_inst->LocalProto = 0;
        return;
    }
#if defined(DECT)
    pchan_inst->TxBusy   = FALSE;
#endif/*--- #if defined(DECT) ---*/
    lset_protocol(pchan_inst, 0);
    /*--- nach Hold darf nicht die Verbindung abgebaut werden! ---*/
    FPGA_Close(pchan_inst->BChan, FromHold);
    if(pchan_inst->ClosePending == 2) {
		if (E1Ind == TRUE) {
            /*--- nicht Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS); aufrufen, würde Chan freigeben!!! ---*/
        	if (pchan_inst->Active) {
                if (E1_CloseReadyFunc != NULL)
                    E1_CloseReadyFunc(pchan_inst->BChan);
            }
		}
	} else if (E1Ind == TRUE) {
        Block_EventHandler(pchan_inst->BChan, EVENT_CLOSE_SUCCESS);
    }
    switch (pchan_inst->BChan) {
        case BCHAN_DNT:
#ifdef CONFIG_AVM_POWERMETER
            PowerManagmentRessourceInfo(powerdevice_isdnnt, PM_ISDN_RESET_E1STATUS(1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DNT, 0); /*--- FS aus wenn DNT und Rest aus ---*/
            break;
        case BCHAN_D:
#ifdef CONFIG_AVM_POWERMETER
            PowerManagmentRessourceInfo(powerdevice_isdnte, PM_ISDN_RESET_E1STATUS(1));
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DTE, 0); /*--- FS aus wenn DTE und Rest aus ---*/
            break;
    }
    pchan_inst->ClosePending = 0;
    pchan_inst->Active       = 0;
    EnterCritical();
    if(pchan_inst->codec_specificparam) {
        CA_FREE(pchan_inst->codec_specificparam);
        pchan_inst->codec_specificparam = NULL;
    }
    LeaveCritical();
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Meldungen an E1
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_EventHandler(BCHAN BChan, unsigned int Event) {
	switch (Event) {
        case EVENT_OPEN_SUCCESS:
            DBG_TRC("[%x]BLK: activation successfully finished! \n", BChan);
            if (E1_OpenReadyFunc != NULL)
                E1_OpenReadyFunc(BChan);
            break;
        case EVENT_ALREADY_OPEN:
            DBG_TRC("[%x]BLK: already open! \n", BChan);
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_ALREADY_OPEN);
            return; /* return, da nicht auf anderem D-Kanal signalisiert werden muss */
        case EVENT_CAPICODEC_ERROR:
            DBG_TRC("[%x]BLK: capi-codec error! \n", BChan);
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_CAPICODEC_ERROR);
            break;
        case EVENT_CLOSE_SUCCESS: {
            DBG_TRC("[%x]BLK: deactivation successfully finished! \n", BChan);
            if (E1_CloseReadyFunc != NULL)
                E1_CloseReadyFunc(BChan);
            break;
        }
        case EVENT_DATA_OVERFLOW_UNDERRUN:
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_DATA);
            break;
        default:
            DBG_TRC("[%x]BLK: unknown event?! \n", BChan);
            return;
    }    
    if (BChan == BCHAN_D) {
        Block_EventHandler(BCHAN_D_ , Event);
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Loopback-Steuerung
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HardwareLoopback(unsigned int Activate) {
    PARAM_NOT_USED(Activate);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("BLK: BLK_HardwareLoopback() not supported!\n"));
    hdlc_rx(NULL, 0, 0, 0); /*--- Dummy da sonst nicht uebersetzbar ---*/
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
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
    unsigned int len = 1;
    if(pchan_inst == NULL){
        assert(pchan_inst != NULL);
        return;
    }
    EnterCritical();
    if(pchan_inst->codec_specificparam) {
        CA_FREE(pchan_inst->codec_specificparam);
        pchan_inst->codec_specificparam = NULL;
    }
    LeaveCritical();
    len += sizeof(T30_Ext) + sizeof(T30_ResOpt) + sizeof(T30_Format) + T30_StationID[0] + 1 + T30_HeadLine[0] + 1;
    DBG_TRC("SetFAXParam: %d %d %d '%s' '%s'\n", T30_Ext, T30_ResOpt, T30_Format, T30_StationID, T30_HeadLine);
    param = CA_MALLOC(len);
    if(param) {
        p = param;
        *p++ = len - 1;
        SET_WORD(p, T30_Ext),        p += 2;
        SET_WORD(p, T30_ResOpt),     p += 2;
        SET_WORD(p, T30_Format),     p += 2;
        memcpy(p, T30_StationID,  T30_StationID[0] + 1), p +=  T30_StationID[0] + 1;
        memcpy(p, T30_HeadLine,  T30_HeadLine[0] + 1);
        DBG_TRC("SetFAXParam: len=%d, %*B", len, len, param);
        pchan_inst->codec_specificparam = param;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int BLK_GetCodecErrorCode(unsigned BChan, unsigned char **ncpi) {
    struct _blockchan_inst *pchan_inst = getchan_inst(BChan);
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
