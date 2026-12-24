/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1.c 1.2 2004/03/05 11:39:25Z strevisany Exp $
 * 
 *  $Log: e1.c $
 *  Revision 1.2  2004/03/05 11:39:25Z  strevisany
 *  Revision 1.1  2004/01/26 12:22:33Z  mpommerenke
 *  Initial revision
 *  Revision 1.25  2003/06/26 08:45:23Z  NPansch
 *  - NP: BLK_ManuInd nur für ATM-Controller
 *  Revision 1.24  2003/06/23 12:59:12Z  NPansch
 *  - NP: Bugfix für die B1-Karte
 *  Revision 1.23  2003/05/27 09:17:17Z  NPansch
 *  - NP: E1_ManuIndication() umgebaut zur Weitergabe vollständiger CAPI-Messages
 *  Revision 1.22  2003/01/16 15:49:22Z  NPansch
 *  - NP: ManuIndication-Verarbeitung verallgemeinert
 *  Revision 1.21  2002/02/18 16:08:41Z  NPansch
 *  - NP: Bugfix: bei PH_DEAKT_IND Error-Value 1 übergeben
 *  Revision 1.20  2001/11/19 14:52:21Z  NPansch
 *  - NP: ATM: lästige Debugmeldungen entfernt
 *  Revision 1.19  2001/06/01 11:37:36Z  NPansch
 *  - NP/MB/RS: Ergänzungen für M3
 *  Revision 1.18  2001/05/31 13:56:57Z  NPansch
 *  - NP: ATM: Timer aktiviert, "showtime"/"no showtime"-Signalisierung;
 *        ADSL/ATM auf den zweiten Controller verschoben
 *  Revision 1.17  2001/05/11 09:13:38Z  NPansch
 *  - NP: Meldung von Ebene1-Close-Fehlerwerten an Ebene 2;
 *        Aufteilung des D1-Timer-Handlings auf Controller;
 *        Umstellung der Schnittstellen für ADSL-Manufacturer-Calls
 *  Revision 1.16  2001/04/05 14:50:18Z  NPansch
 *  - NP: Umbau der ATM/ADSL-Manufacturer-Funktionen
 *  Revision 1.15  2001/03/14 15:17:44Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.14  2000/07/31 08:32:47Z  NPansch
 *  
 *  --- Added comments ---  NPansch [2000/07/31 08:34:10Z]
 *  - NP: Definition von assert() jetzt in basetype.h
 *  Revision 1.13  2000/04/03 11:29:18Z  NPansch
 *  - NP: Channel-Belegung pro Controller getrennt behandeln;
 *        PH_AKT_REQ ohne Parameter nur bei offenem Kanal erlaubt
 *  Revision 1.12  2000/02/08 08:56:49Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert;
 *        Korrektur für AT_C (mobile)
 *  Revision 1.11  1999/11/30 13:26:54Z  NPansch
 *  - NP: Analog-Rx-Blockgröße merken für Öffnen ohne Protokollinfo
 *  Revision 1.10  1999/10/28 12:19:38Z  NPansch
 *  - NP: kein E1_CloseReady() im Interrupt-Kontext
 *  Revision 1.9  1999/09/16 15:54:38Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.8  1999/09/10 11:28:33Z  NPansch
 *  - NP: Anpassung für Analog-Schnittstellenänderung
 *  Revision 1.7  1999/08/06 13:38:12Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/03/18 13:22:35  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.4  1999/01/22 12:14:29  NPANSCH
 *  - NP: Aufteilung E1-Header; transparent-receive nur bei externen Geräten
 *  Revision 1.3  1998/12/22 13:03:51  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1.h"
#include "e1_priv.h"

#include "messages.h"
#include "mem_sub.h"
#include "err20.h"
#include "blk.h"
#include "debug.h"
#include "analog.h"
#include "capi20.h"
#include "trace.h"

#if defined(NT_MODE)
#include "d2l_d1.h"
#endif

#if CONFIG_FBOX_UBIK2 == 1 || CONFIG_FBOX_UBIK2 == 3
#include "manu.h"
#endif

void CAP_MVCommCtrlInd(unsigned char* msg, unsigned int len);

#if defined(GSM)  || defined(M3)
#include "i33.h"
#endif 

#if defined(ATM)
#include "atm.h"
void MANU_ADSL_LM_IND(unsigned char *ManuData);
#endif /* defined(ATM) */

#define MANUIND_MAX      20
#define MANUIND_SIZE     2048
#define MANUIND_FREE     0
#define MANUIND_USED     1
#define MANUIND_POOLFULL ((unsigned int)-1)
struct ManuIndBuffer
{
    unsigned char Used;
    unsigned int  Length;
    unsigned char Buffer[MANUIND_SIZE];
} ManuIndPool[MANUIND_MAX];

/*--- #define E1_DEBUG ---*/

/*---------------------------------------------------------------------------*\
 * Manu-Indication reservieren
\*---------------------------------------------------------------------------*/
static unsigned int AllocManuBuffer(void)
{
    unsigned int Cnt;

    /* nächsten freien Buffer suchen */
    for (Cnt = 0; Cnt < MANUIND_MAX; Cnt++)
    {
        if (ManuIndPool[Cnt].Used == MANUIND_FREE)
        {
            ManuIndPool[Cnt].Used = MANUIND_USED;
            return Cnt;
        }
    }
    /* nichts mehr frei ... */
    return MANUIND_POOLFULL;
}

/*---------------------------------------------------------------------------*\
 * Manu-Indication freigeben
\*---------------------------------------------------------------------------*/
static void ReleaseManuBuffer(unsigned int Handle)
{
    ManuIndPool[Handle].Used = MANUIND_FREE; 
}


/*---------------------------------------------------------------------------*\
 * Bearbeitung von Messages an die E1-Schicht
\*---------------------------------------------------------------------------*/
void B1_Handler(void)
{
    E1_DATA*      E1DataPtr;
    unsigned int  Message;
    unsigned int  Param1;
    unsigned int  Param2;
    BCHAN         BChan;
    _cap20_proto* Cap20Pro;

    if (E1_InitStatus == INIT_RESET)
        return;

    Message = B1_Dequeue32(&Param1, &Param2, &BChan);   /* Message holen     */
    E1_ACCESS(BChan);
#if defined(E1_DEBUG)
    if(Message != PH_DATA_REQ) CA_PRINTF("%s %d: BChan: 0x%x Msg %x: Param1 %x Param2 %x\n", __func__, __LINE__, BChan, Message, Param1, Param2);
#endif/*--- #if !defined(E1_DEBUG) ---*/
    switch (Message)
    {
    case PH_EARLYB3_REQ:
		if (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE) { /* nur wenn noch zu */
			unsigned long RemoteProtocol = 0;
			if (E1_WaitForBLKClose) {
		        E1_CloseReady(BChan
#if defined(ATM)
		                      , 0
#endif
		                     );
			}
			if (Param1 == 0) {
				if (E1_ProgressProto) {
                    E1_ProgressProto = 0;
#if defined(E1_DEBUG)
                CA_PRINTF("PH_EARLYB3_REQ: %d: BChan: 0x%x: %d/%d\n", __LINE__, BChan, E1_BLKProto, E1_ProgressProto);
#endif/*--- #if defined(E1_DEBUG) ---*/
					BLK_Activate(BChan, E1_BLKProto, NULL, 0, 0, &RemoteProtocol); /* macht Close */
				}
			} else if (Param1 <= (BLK_PROTO_HOLD_ALERT_TONE - BLK_PROTO_TRANSP)) {
				BYTE ChannelAlloc[3];
				ChannelAlloc[0] = 0;
				ChannelAlloc[1] = (BChan & 0x01) ? 0 : 0xFF;
				ChannelAlloc[2] = (BChan & 0x01) ? 0xFF : 0;
                if((E1_BLKProto == 0) && (Param1 <= BLK_PROTO_TRANSP)) {
                    /*--- eigentlich ein Hack: falls vom voipd bereits E1_Close erfolgte: Early auf HDLC macht keinen Sinn also auf Linear etc. stellen ! ---*/
#if defined(E1_DEBUG)
                    CA_PRINTF("PH_EARLYB3_REQ: %d: BChan: 0x%x: fix E1_BLKProto == 0 to %d\n", __LINE__, BChan, Param1);
#endif/*--- #if defined(E1_DEBUG) ---*/
                    E1_BLKProto = Param1;
                }
#if defined(E1_DEBUG)
                CA_PRINTF("PH_EARLYB3_REQ: %d: BChan: 0x%x: %d/%d\n", __LINE__, BChan, E1_BLKProto, E1_ProgressProto);
#endif/*--- #if defined(E1_DEBUG) ---*/
                /*--- erst die Ebene mit korrektem Protokoll oeffnen ... ---*/
				BLK_Activate(BChan, E1_BLKProto, ChannelAlloc, 0, 0, &E1_RemoteProtocol); 
                /*--- ... anschliessend Progresstone an ---*/
				E1_ProgressProto = BLK_PROTO_TRANSP + Param1;
				BLK_Activate(BChan, E1_ProgressProto, ChannelAlloc, 0, 0, &RemoteProtocol);
			}
    	} else if (E1_Active) {
		    if(((E1_ProgressProto == 0) && (Param1 >= (BLK_PROTO_HOLDTONE - BLK_PROTO_TRANSP)) && (Param1 <= (BLK_PROTO_HOLD_ALERT_TONE - BLK_PROTO_TRANSP))) ||  /* Wartemusik an */
    		   ((E1_ProgressProto >= BLK_PROTO_HOLDTONE) && (E1_ProgressProto <= BLK_PROTO_HOLD_ALERT_TONE) && (Param1 == 0)) /* Wartemusik aus */
               ){
				unsigned long RemoteProtocol = 0;
				BYTE ChannelAlloc[3];
				ChannelAlloc[0] = 0;
				ChannelAlloc[1] = (BChan & 0x01) ? 0 : 0xFF;
				ChannelAlloc[2] = (BChan & 0x01) ? 0xFF : 0;

				/* Wegen Standleitungen prüfen ob gleicher Slot */
				if ((E1_BChannelInfo.BCH_MaskArray[1] == ChannelAlloc[1]) &&
					(E1_BChannelInfo.BCH_MaskArray[2] == ChannelAlloc[2])) {
					E1_ProgressProto = Param1 == 0 ? Param1 : BLK_PROTO_TRANSP + Param1;
#if defined(E1_DEBUG)
                    CA_PRINTF("PH_EARLYB3_REQ: %d: BChan: 0x%x: %d/%d\n", __LINE__, BChan, E1_BLKProto, E1_ProgressProto);
#endif/*--- #if defined(E1_DEBUG) ---*/
					BLK_Activate(BChan, Param1 == 0 ? E1_BLKProto : E1_ProgressProto, ChannelAlloc, 0, 0, Param1 == 0 ? &E1_RemoteProtocol : &RemoteProtocol);
				}
            }
    	}
    	break;
    case PH_AKT_REQ:
        Cap20Pro = (_cap20_proto*)QUEUE_Param2Ptr(Param1);
        if (Cap20Pro)
        {
            assert(BLOCK_SIZE <= MAX_BLOCK_SIZE); /* ToDo: sinnvoll ersetzen */
#if defined(E1_DEBUG)
            CA_PRINTF("PH_AKT_REQ: %d:(BChan: 0x%x): %d %d\n", __LINE__, BChan, Cap20Pro->MaxDataBlkSize, E1_TxBlockSize);
#endif/*--- #if defined(E1_DEBUG) ---*/
            E1_Open(BChan,
                    Cap20Pro->B1Proto,                       /* Kanal öffnen */
                    &Cap20Pro->B1Params,
                    Cap20Pro->B3Proto,                      
                    &Cap20Pro->B3Params,
                    &Cap20Pro->BChannelInformation,
                    Cap20Pro->Initiator,
                    Cap20Pro->aLaw,
                    Cap20Pro->MaxDataBlkSize,
                    E1_TxBlockSize);
            MEM_SubFree(NULL, Cap20Pro);     /* Parameter-Speicher freigeben */
        }
        else
        {
            if (E1_Active == FALSE)
            {
                E2_ENQUEUE32(PH_DEAKT_IND, Param1, Param2, BChan);
                return;
            }
#if defined(E1_DEBUG)
            CA_PRINTF("PH_AKT_REQ: %d:(BChan: 0x%x): %d %d\n", __LINE__, BChan, Cap20Pro->MaxDataBlkSize, E1_TxBlockSize);
#endif/*--- #if defined(E1_DEBUG) ---*/
            E1_Open(BChan,                   /* Kanal öffnen (mit den bereits*/
                    E1_B1Protocol,           /*   eingestellten Parametern)  */
                    &E1_B1ProtoParams,
                    E1_B3Protocol,       
                    &E1_B3ProtoParams,
                    &E1_BChannelInfo,
                    E1_Initiator,
                    E1_ALaw,
                    E1_RxBlockSize,
                    E1_TxBlockSize);
        }
        return;

    case PH_DATA_REQ:
        if (E1_Active == TRUE)    /* bei inaktivem Kanal Message ignorieren ! */
        {
#if defined(E1_DEBUG) && 0
            CA_PRINTF("[0x%x]E1: B1_Handler(Msg=PH_DATA_REQ)\n", BChan); 
#endif
#if defined(GSM)  || defined(M3)
            if (GET_MODE_PROTO(E1_Mode) == MODE_PROTO_ISO3309) 
            {
                I33_Format(BChan);
            }
#endif
            BLK_TxStart(BChan);   /* Senden anstoßen, auch wenn's schon läuft */
        }
        return;

    case PH_RELEASE_REQ:
#if defined(FAX) || defined(PCMROUTER_FAX)
        if (GET_MODE_MAIN(E1_Mode) == MODE_MAIN_FAX)
        {
#if defined(FAX)
            FAX_EndOfFile(BChan);
#endif/*--- #if defined(FAX) ---*/
            return;
        }                      
#endif
        /*--- kein break ---*/

    case PH_DEAKT_REQ:
        E1_Close(BChan);                                /* Kanal schließen   */
        return;

    case PH_AKT_IND:
        E2_ENQUEUE32(PH_AKT_IND, Param1, Param2, BChan);
        return;
 
    case PH_DEAKT_IND:
        switch (GET_MODE_PROTO(E1_Mode))
        {

#if defined(MODEM)
        case MODE_PROTO_MODEM:
#endif

#if defined(FAX)
        case MODE_PROTO_FAX:
#endif

#if defined(GSM)  || defined(M3)
        case MODE_PROTO_ISO3309:
#endif

        case MODE_PROTO_V110:
            E1_Close(BChan);                                /* E1 schließen  */
            return;
        }
        return;

    case PH_CLOSE_ILVL_IND:
        E1_CloseReady(BChan
#if defined(ATM)
                      , 0
#endif
                     );
        return;

    case PH_MANU_IND:
        switch (Param1)
        {
#if defined(ATM)
            case 1:
                BLK_ManuInd(Param2);
                return;    /* kein ReleaseManuBuffer */
            case 2:
                MANU_ADSL_LM_IND(ManuIndPool[Param2].Buffer);
                break;
#endif
            case 3:
                CAP_MVCommCtrlInd(ManuIndPool[Param2].Buffer, 
                                  ManuIndPool[Param2].Length);   
                break;
#if CONFIG_FBOX_UBIK2 == 1
            case 4:
                ManuINDHandlerUBIK2(ManuIndPool[Param2].Buffer);
                break;
#endif
#if (CONFIG_FBOX_UBIK2 == 3) && defined(DECT)
            case 5:
                ManuINDHandler_DECT(ManuIndPool[Param2].Buffer);
                break;
            case 6:
                ManuINDHandler_DECTUpdate(ManuIndPool[Param2].Buffer);
                break;
            case 7:
                ManuINDHandler_DECTTAMStatus(ManuIndPool[Param2].Buffer);
                break;
            case 8:
                ManuINDHandler_DECTPhoneBook(ManuIndPool[Param2].Buffer);
                break;
#endif
        }
        ReleaseManuBuffer(Param2);
        return;

#if defined(ATM)
    case TIMER_IND:
        ATM_Timer((unsigned char)((Param1 >> 8) & 0xFF));
        return;
#endif

    default:                                          /* unbekannte Message! */
        assert(0);
        return;
    }
}

/*---------------------------------------------------------------------------*\
 * Abbrechen eines laufenden Sendevorgangs
\*---------------------------------------------------------------------------*/
void E1_FlushTx(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);

    if (E1_B2TxDataHandle != UNDEF_B2DATA)         /* Handle-Freigabe melden */
    {
        E2_ENQUEUE32(PH_DATA_CONF, E1_B2TxDataHandle, 0, BChan);
        E1_B2TxDataHandle = UNDEF_B2DATA;
    }
}

/*---------------------------------------------------------------------------*\
 * Abbrechen der aktuellen šbertragungen (Senden und Empfang)
\*---------------------------------------------------------------------------*/
void E1_FlushRx(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);

    if (E1_B2RxDataHandle != UNDEF_B2DATA)  /* begonnenen Empfang abschl.    */
    {
        switch (GET_MODE_PROTO(E1_Mode))
        {
#if defined(MODEM)                          /* gültige Daten melden          */
        case MODE_PROTO_MODEM:
#endif

#if defined(FAX)
        case MODE_PROTO_FAX:
#endif

#if defined(GSM)  || defined(M3)
        case MODE_PROTO_ISO3309:
#endif

        case MODE_PROTO_V110:                 
            E2_ENQUEUE32(PH_DATA_IND, E1_B2RxDataHandle, 0, BChan);
            break;

        default:                      /* Standardfall: ungültig Daten melden */
            E2_ENQUEUE32(PH_INVAL_DATA_IND, E1_B2RxDataHandle, 0, BChan);
        }
        E1_B2RxDataHandle = UNDEF_B2DATA;  /* Handle freigeben               */
    }
}

/*---------------------------------------------------------------------------*\
 * internes Tx-Rx-Flush 
\*---------------------------------------------------------------------------*/
void E1_Flush(BCHAN BChan)
{
    BLK_Flush(BChan, FALSE);                /* BLK-Ebene flushen             */
    E1_FlushTx(BChan);                      /* Senden abbrechen              */
    E1_FlushRx(BChan);                      /* Empfang aufräumen             */
}

/*---------------------------------------------------------------------------*\
 * E2-Datenhandle freigeben
\*---------------------------------------------------------------------------*/
void E1B_FlushTxRx(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    if (E1_InitStatus == INIT_RESET)
        return;

    E1_ACCESS(BChan);
    if (E1_Active == FALSE)    /* kein Flush im inaktiven Kanal nötig*/ 
        return;

    E1_Flush(BChan);
}

/*---------------------------------------------------------------------------*\
 * Behandlung von Fehlermeldungen der unteren Schichten
\*---------------------------------------------------------------------------*/
void E1_ErrorHandler(BCHAN BChan, unsigned int Error)
{
    E1_DATA* E1DataPtr;

#if defined(E1_DEBUG) && 0
    CA_PRINTF("[%x]E1: BLK_ErrorHandler[Error=%d]\n", BChan, Error);
#endif

    E1_ACCESS(BChan);

    switch (Error)                               /* Fehlermeldungen          */
    {    
    case E1_ERR_ALREADY_OPEN:                    /* Öffnen abgeschlossen     */
        E1_OpenReady(BChan);
        return;

    case E1_ERR_NOT_OPEN:
        if (E1_Active == TRUE || E1_WaitForBLKOpen == TRUE)                   /* Kanal eigentlich offen ? */
        {
	        E1_WaitForBLKOpen = FALSE;
	        E1_WaitForBLKClose = FALSE;
            E1_Active = FALSE;
            if (ChM_IsDChan(BChan))
            {
                TraceRxIRQ(BChan, E1_TraceDeaktIndMsg, E1_TraceDeaktIndMsgSize);
            }
            E2_ENQUEUE32(PH_DEAKT_IND, 1, 0, BChan);     /* nach oben melden */
        }
        return;
    case E1_CAPICODEC_ERROR:
        if (!ChM_IsDChan(BChan))  { 
            B1_Enqueue32(PH_RELEASE_REQ, 0, 0, BChan);
        }
        break;
    case E1_ERR_DATA:
#if defined(MODEM)
        if (E1_Active == TRUE || E1_WaitForBLKOpen == TRUE)                   /* Kanal eigentlich offen ? */
        {
        	if (GET_MODE_MAIN(E1_Mode) == MODE_MAIN_MODEM)
        	{
        	    MODEM_Retrain(BChan);
        	}
		}
#endif
        return;

    case E1_ERR_CLOSE_ILVL:
        if (ChM_IsDChan(BChan))  
        { 
            D1_Enqueue32(PH_CLOSE_ILVL_IND, 0, 0, BChan); 
        } 
        else 
        { 
            B1_Enqueue32(PH_CLOSE_ILVL_IND, 0, 0, BChan); 
        }
        return;

#if defined(ATM)
    case E1_ERR_ADSL_SHOWTIME:
#if defined(E1_DEBUG)
        CA_PRINTF("[%x]E1: ADSL showtime\n", BChan);
#endif
#if defined(WAZ_ON)
        ATM_Open_ControlChannel();
        E1_Mode = MODE_MAIN_ATM;
        E1_ATMControlChannel = BChan;                /* Channel übernehmen */
        E1_ATMControlChannelState = ATM_CCSTATE_OPENPENDING;
        BLK_Activate(BChan,
                     BLK_PROTO_HDLC,
                     E1_BChannelInfo.BCH_MaskArray,  /* ADSL: not used */
                     E1_TxBlockSize,                 /* ADSL: not used */
                     E1_RxBlockSize,                 /* ADSL: not used */
                     &E1_RemoteProtocol);            /* ADSL: not used */
#endif /* WAZ_ON */
        return;

    case E1_ERR_ADSL_NO_SHOWTIME:
#if defined(E1_DEBUG)
        CA_PRINTF("[%x]E1: ADSL no showtime - now closing WAZ control channel ...\n", BChan);
#endif
#if defined(WAZ_ON)
        BLK_Deactivate(BChan);
        E1_ATMControlChannelState = ATM_CCSTATE_CLOSED;
        E1_ATMControlChannel = (BCHAN)-1;        /* wieder ungültig machen */
        ATM_Close_ControlChannel();
#endif /* WAZ_ON */
        return;
#endif

    default:
        if (ChM_IsDChan(BChan))                  /* D-Kanal-Fehlermeldungen  */
        {
            /*--- CA_PRINTF("[%x]E1: unknown error %d\n", BChan, Error); ---*/
	        E1_WaitForBLKOpen = FALSE;
	        E1_WaitForBLKClose = FALSE;
            E1_Active = FALSE;
            TraceRxIRQ(BChan, E1_TraceDeaktIndMsg, E1_TraceDeaktIndMsgSize);
			D2_Enqueue32(PH_DEAKT_IND, 1, 0, BChan);
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
 * Protokoll-Prüffunktion für höhere Schichten
\*---------------------------------------------------------------------------*/
unsigned int E1B_ProtocolTest(_cap20_proto* Cap20Pro)
{
    E1_DATA*     E1DataPtr;
    unsigned int ChanCnt;
    unsigned int MaskCnt;
#if defined(AT_C)
    unsigned int BLKProtoTest;
#endif

    if (E1_InitStatus == INIT_RESET)
        return ERR_B1ProtocolParameterNotSupported;

#if defined(E1_DEBUG) 
    CA_PRINTF("E1: E1B_ProtocolTest(B1-Proto %d)\n", Cap20Pro->B1Proto);
#endif

    E1_ACCESS(ChC_IsBChan00);    /* für E1_TxBlockSize */

    /* Überschneidungen in BChannelInformation prüfen */
    if (Cap20Pro->BChannelInformation.BCH_Operation != (unsigned)-1)
    {
        /*----- nur B-Kanäle (nicht D-Kanal) prüfen, Schleifenende      -----*/
        /*----- daher bei B_MAXCHANNEL und nicht B_MAXCHANNEL + 1 !!!   -----*/
        for (ChanCnt = 0; ChanCnt < B_MAXCHANNEL; ChanCnt++)
        {
            /* nur die B-Kanäle, die zum betroffenen Interface gehören */
            if (ChM_GetChannelInterface(ChanCnt) != (unsigned int)(Cap20Pro->Interface))
            {
                continue;
            }

            E1_ACCESS(ChanCnt);
            for (MaskCnt = 0; MaskCnt < (D_MAX_CHANs + 1); MaskCnt++)
            {
                if (Cap20Pro->BChannelInformation.BCH_MaskArray[MaskCnt] &
                    E1_BChannelInfo.BCH_MaskArray[MaskCnt])
                {
                    return ERR_B1ProtocolParameterNotSupported;
                }
            }
        }
    }

#if defined(AT_C)
#if defined(E1_DEBUG)
    CA_PRINTF("E1: calling BLK_ProtocolTest(B1Proto=%d) ...\n", Cap20Pro->B1Proto);
#endif
    BLKProtoTest = BLK_ProtocolTest(Cap20Pro->B1Proto, &(Cap20Pro->B1Params));
    if (BLKProtoTest != INF_NoError)
    {
        return BLKProtoTest;
    }
#endif

    switch (Cap20Pro->B1Proto)
    {

#if defined(BCHAN_EXTERNAL)
    case CAP20_B1_EXTERNAL:
#endif

    case CAP20_B1_HDLC64:                          /* HDLC, Transparent      */
    case CAP20_B1_HDLC64Inv:
    case CAP20_B1_Bit64:
    case CAP20_B1_Bit56:
#if defined(LINEAR_SUPPORT)
    case CAP20_B1_Bit64Linear:
#endif/*--- #if define(LINEAR_SUPPORT) ---*/
        return INF_NoError;
#if defined(PCMROUTER_WIDEBAND)
    /*--- 7170 und UR8 ---*/
    case CAP20_B1_Bit64Linear16KHZ:
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_CODEC)
    case CAP20_B1_CAPICODEC:
#if defined(PCMROUTER_WIDEBAND)
    case CAP20_B1_CAPICODEC16KHZ:
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
        if(BLK_Support_B1Protocol(Cap20Pro->B1Proto)) {
            return INF_NoError;
        }
        break;

#if defined(V110)
    case CAP20_B1_V110:                            /* V110-Protokolltest     */
        return V110_ProtocolTest(Cap20Pro->B1Proto,
                                 (_cap20_B1ParamsV110*)&(Cap20Pro->B1Params),
                                 min(Cap20Pro->MaxDataBlkSize, TRANSP_MAX_BLKSIZE),
                                 E1_TxBlockSize);
#endif

    case CAP20_B1_V110sync:                        /* V110sync-Protokolltest */
        if (Cap20Pro->B1Params.p_V110.V110_rate == 0)
            return INF_NoError;
        if ((((USHORT)Cap20Pro->B1Params.p_V110.V110_rate) >= 56000) &&
            (((USHORT)Cap20Pro->B1Params.p_V110.V110_rate) <= 57344))
            return INF_NoError;
        return ERR_B1ProtocolParameterNotSupported;

#if defined(MODEM)                                 /* Modem-Protokolltest    */
    case CAP20_B1_MODEM:
        return MODEM_ProtocolTest(Cap20Pro->B1Proto,
                                  (_cap20_B1ParamsModem*)&(Cap20Pro->B1Params),
                                  min(Cap20Pro->MaxDataBlkSize, TRANSP_MAX_BLKSIZE),
                                  E1_TxBlockSize,
                                  Cap20Pro->Initiator,
                                  Cap20Pro->aLaw);
#endif

#if defined(PCMROUTER_FAX)
    case CAP20_B1_T30:
        if(BLK_Support_B1Protocol(CAP20_B1_T30)) {
            return INF_NoError;
        }
        break;
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
#if defined(FAX)                                   /* Fax-Protokolltest      */
    case CAP20_B1_T30:
        return FAX_ProtocolTest(Cap20Pro->B1Proto,
                                (_cap20_B1ParamsT30*)&(Cap20Pro->B1Params),
                                Cap20Pro->B3Proto,
                                (_cap20_B3ParamsT30*)&(Cap20Pro->B3Params),
                                min(Cap20Pro->MaxDataBlkSize, TRANSP_MAX_BLKSIZE),
                                E1_TxBlockSize,
                                Cap20Pro->Initiator,
                                Cap20Pro->aLaw);
#endif

#if defined(GSM)  || defined(M3)
    case CAP20_B1_ISO3309:
        if (((((USHORT)Cap20Pro->B1Params.p_ISO3309.ISO3309_rate) == 9600) ||
             (((USHORT)Cap20Pro->B1Params.p_ISO3309.ISO3309_rate) == 38400)) &&
            (((USHORT)Cap20Pro->B1Params.p_ISO3309.ISO3309_bits) == 8)    &&
            (((USHORT)Cap20Pro->B1Params.p_ISO3309.ISO3309_parity) == 0)  &&
            (((USHORT)Cap20Pro->B1Params.p_ISO3309.ISO3309_stopbits) == 0))
        {
            return INF_NoError;
        }
        return ERR_B1ProtocolParameterNotSupported;
#endif

#if defined(ATM)
    case CAP20_B1_ATM:
        /* ToDo: check B1 params */
#if defined(E1_DEBUG)
        CA_PRINTF("E1:       => ATM-Protocol detected \n");
#endif
        return INF_NoError;
#endif

    default:                                     /* unbekanntes Protokoll    */
#if defined(E1_DEBUG)
        CA_PRINTF("E1: E1B_ProtocolTest() => unkown B1-protocol: %d \n", Cap20Pro->B1Proto);
#endif
        assert(0);
        return ERR_B1ProtocolNotSupported;
    }
    return ERR_B1ProtocolNotSupported;
}

/*---------------------------------------------------------------------------*\
 * Setzen der TxBlockgröße für Transparent-Funktionen
\*---------------------------------------------------------------------------*/
void E1_SetTxBlockSize(unsigned int BChan, unsigned int TxBlockSize)
{
    E1_DATA*     E1DataPtr;
    unsigned int Cnt;

    if (E1_InitStatus == INIT_RESET)
        return;

    /* BChan wird z.Zt. nicht ausgewertet. Alle B-Kanäle erhalten die        */
    /* gleiche TxBlockSize.                                                  */
    PARAM_NOT_USED(BChan);

    assert((TxBlockSize >= TRANSP_MIN_BLKSIZE) &&
           (TxBlockSize <= TRANSP_MAX_BLKSIZE)    );

    for (Cnt = 0; Cnt < B_MAXCHANNEL; Cnt++)
    {
        E1_ACCESS(ChM_CreateChanId(ChC_BChanId, Cnt));
        E1_TxBlockSize = TxBlockSize;
    }
}

/*---------------------------------------------------------------------------*\
 * DTMF-Signalisierung
\*---------------------------------------------------------------------------*/
void DTMF_Indication(unsigned int BChan, unsigned int Chr)
{
    B2_Enqueue32 (DTMF_IND, Chr, 0, BChan);
}

/*---------------------------------------------------------------------------*\
 *  ADSL-Manufacturer-Requests bearbeiten (AVM ManuFunc #7)
 *  (wird NICHT im E1.H exportiert!)
\*---------------------------------------------------------------------------*/
#if defined(ATM)
_cstruct E1_ADSLManuRequest (_cstruct Request)
{
    /* Länge prüfen */
    assert(Request[0] != 0xFF);
    if (Request[0] == 0xFF)
        return Request;

    /* Request weiterleiten */
    BLK_MessageTx(&Request[1], Request[0]);
    return Request;
}
#endif

/*---------------------------------------------------------------------------*\
 * Manu-Indication 
 *      - Übergang vom IRQ- zum Scheduler-Kontext
 * Type: 
 *   1: einzelne Kennung zur Weiterverarbeitung durch Blockebene (Param)
 *   2: ADSL-Manu-Indication (Data, Len)
 *      - Aufbereitung als cstruct-Indication
 *      - Aufruf der Manu-ADSL-LM-Funktion
 *   3: Transparent-Kanal-Indication
 *      - Aufruf der VCOMM-Ctrl-Funktion
 *   4: Manu-Fx-Indication vom UBIK2 
 *      - Aufruf von ManuINDHandlerUBIK2()
 *   5: wie Type 2, nur für DECT (Manu-Funktion #14)
 *   6: wie Type 2, nur für DECT-Update (Manu-Funktion #15)
 *   7: wie Type 2, nur für DECT-TAM-Status (Manu-Funktion #17)
 *   8: wie Type 2, nur für DECT-PhoneBook (Manu-Funktion #16)
\*---------------------------------------------------------------------------*/
void E1_ManuIndication(unsigned int   Type, 
                       unsigned int   Param,
                       unsigned char* Data, 
                       unsigned int   Len)
{
    unsigned int   Handle;

    if (Type == 1)
    {
        B1_Enqueue32(PH_MANU_IND, 1, Param, 0x00);
        return;
    }

    assert(Len + 3 <= MANUIND_SIZE);
    if (Len + 3 > MANUIND_SIZE)
        return;

    Handle = AllocManuBuffer();
    assert(Handle != MANUIND_POOLFULL);
    if (Handle == MANUIND_POOLFULL)
        return;
    
    if (Type == 2
#if CONFIG_FBOX_UBIK2 == 3
        || (Type >= 5 && Type <= 8)
#endif
       )
    {
        /* Indication als cstruct zusammensetzen */
        unsigned char* Buf = &(ManuIndPool[Handle].Buffer[0]);
        if (Len < 255)
        {
            /* 1 Byte Längenangabe */
            Buf[0] = (unsigned char)Len;
            memcpy(&Buf[1], Data, Len);
        }
        else
        {
            /* Escape-Byte + 2 Byte Längenangabe */
            Buf[0] = 0xFF;
            Buf[1] = (unsigned char)(Len & 0xFF);
            Buf[2] = (unsigned char)((Len >> 8) & 0xFF);
            memcpy(&Buf[3], Data, Len);
        }
    }

    if (Type == 3
#if CONFIG_FBOX_UBIK2 == 1
        || Type == 4
#endif
       )
    {
        /* Buffer direkt weitergeben */
        ManuIndPool[Handle].Length = Len;
        memcpy(&(ManuIndPool[Handle].Buffer[0]), Data, Len);
    }

    /* Indication senden */
    B1_Enqueue32(PH_MANU_IND, Type, Handle, 0x00);
}

/*---------------------------------------------------------------------------*\
 * Trace-Nachrichten an den DTrace-Mechanismus
\*---------------------------------------------------------------------------*/
void SendDTraceMessage(unsigned char Channel, unsigned char* TraceMsg, unsigned int Length)
{
    unsigned char Buff[32];
    unsigned int  Len = (Length > 28) ? 28 : Length;
    unsigned int  Cnt;

    Buff[0] = 0xFE;
    Buff[1] = 0xFF;
    Buff[2] = 0xFC;
    Buff[3 + Len] = 0x00;
    Cnt = Len;
    while (Cnt--)
    {
        Buff[Cnt + 3] = TraceMsg[Cnt];
    }
    TraceRxIRQ(Channel, Buff, Len + 4);
}

