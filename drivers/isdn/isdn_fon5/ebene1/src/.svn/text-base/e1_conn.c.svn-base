/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_conn.c 1.4 2004/04/15 15:30:37Z strevisany Exp $
 * 
 *  $Log: e1_conn.c $
 *  Revision 1.4  2004/04/15 15:30:37Z  strevisany
 *  Revision 1.3  2004/04/07 14:10:26Z  strevisany
 *  Revision 1.2  2004/04/07 12:29:16Z  strevisany
 *  Revision 1.1  2004/01/26 12:22:39Z  mpommerenke
 *  Initial revision
 *  Revision 1.23  2003/02/13 15:05:58Z  NPansch
 *  - NP: neues Fax-Modell: Daten hoch-/runterreichen innerhalb der Fax-Lib
 *  Revision 1.22  2002/02/18 16:08:41Z  NPansch
 *  - NP: Bugfix: bei PH_DEAKT_IND Error-Value 1 übergeben
 *  Revision 1.21  2001/06/26 09:55:54Z  NPansch
 *  - NP: fehlendes DEBUG-define ergänzt
 *  Revision 1.20  2001/06/01 11:38:13Z  NPansch
 *  - NP/MB/RS: Ergänzungen für M3
 *  Revision 1.19  2001/05/31 13:57:38Z  NPansch
 *  - NP: ATM: "WAZ control channel" eingeführt
 *  Revision 1.18  2001/05/11 09:22:48Z  NPansch
 *  - NP: Meldung von Ebene1-Close-Fehlerwerten an Ebene 2
 *  Revision 1.17  2001/04/05 14:15:59Z  NPansch
 *  - NP: warning beseitigt
 *  Revision 1.16  2001/04/05 13:32:50Z  NPansch
 *  - NP: Umsortierung gemäß CAP20_B1-Konstantenreihenfolge
 *  Revision 1.15  2001/03/14 15:17:45Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.14  2000/07/31 08:32:37Z  NPansch
 *  - NP: Definition von assert() jetzt in basetype.h
 *  Revision 1.13  2000/02/08 09:27:06Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert;
 *        Behandlung von ISO 3309 als "Remote"-Protokoll geändert;
 *        Verhalten ISO 3309 Rx bei fehlenden B2-Handles korrigiert;
 *  Revision 1.12  2000/01/25 15:12:44Z  NPansch
 *  - NP: Channel Allocation zurücksetzen
 *  Revision 1.11  1999/11/30 13:26:53Z  NPansch
 *  - NP: Analog-Rx-Blockgröße merken für Öffnen ohne Protokollinfo
 *  Revision 1.10  1999/10/21 13:34:48Z  NPansch
 *  - NP: B-Kanal Rx-Überlauf-Behandlung eingefügt (Fax)
 *  Revision 1.9  1999/09/10 11:28:33Z  NPansch
 *  - NP: Anpassung für Analog-Schnittstellenänderung
 *  Revision 1.8  1999/08/06 13:38:13Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.6  1999/03/18 13:22:36  NPANSCH
 *  - NP: Funktionen für Transparent-Kanal und GetEEPROMData
 *        in BLK-Ebene verlagert; Bildung BChannelInfo (56k) korrigiert
 *  Revision 1.5  1999/01/22 12:17:38  NPANSCH
 *  - NP: Aufteilung E1-Header; kein automatischer Sendestart bei
 *        "transparent"; Anpassung für neue CRC im ISO3309-Modul
 *  Revision 1.4  1998/12/22 13:03:52  HJOrtmann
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
#include "blk.h"
#include "debug.h"
#include "analog.h"
#include "i33.h"
#include "trace.h"
#if defined(NT_MODE)
#include "d2l_d1.h"
#endif

#if defined(ATM)
#include "atm.h"
#endif
/*--- #define E1_DEBUG ---*/
/*--- #define CA_PRINTF printk ---*/
/*---------------------------------------------------------------------------*\
 * Prüfen, ob Protokoll in Block-Ebene realisiert ist
\*---------------------------------------------------------------------------*/
static void CheckProtocol(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);

    switch (GET_MODE_MAIN(E1_Mode))     
    {                                  
        case MODE_MAIN_V110:
            if(E1_RemoteProtocol & (1 << CAP20_B1_V110))
            {
                E1_B1Protocol = CAP20_B1_HDLC64; 
                E1_Mode = MODE_MAIN_HDLC;
            }
            break;

#if defined(FAX)
        case MODE_MAIN_FAX:
            if(E1_RemoteProtocol & (1 << CAP20_B1_T30)) 
            {
                E1_B1Protocol = CAP20_B1_HDLC64; 
                E1_Mode = MODE_MAIN_HDLC;
            }
            break;
#endif /*--- #if defined(FAX) ---*/

#if defined(MODEM)
        case MODE_MAIN_MODEM:
            if(E1_RemoteProtocol & (1 << CAP20_B1_MODEM)) 
            {
                E1_B1Protocol = CAP20_B1_HDLC64; 
                E1_Mode = MODE_MAIN_HDLC;
            }
            break;
#endif /*--- #if defined(MODEM) ---*/

        /* Bei ISO3309 bleibt das Protokoll nicht geändert, sondern */
        /* ISO3309 in der E1 und V.110 in der Blockebene behandelt. */
    }   
}

/*---------------------------------------------------------------------------*\
 * Öffnen eines Kanals
\*---------------------------------------------------------------------------*/
void E1_Open(BCHAN                       BChan,
             _cap20_B1Protocol           B1Protocol,
             _cap20_protoB1Params*       B1ProtoParams,
             _cap20_B3Protocol           B3Protocol,
             _cap20_protoB3Params*       B3ProtoParams,
             _cap20_BChannelInformation* BChannelInfo,
             BOOL                        Initiator,
             BOOL                        ALaw,
             unsigned int                RxBlockSize,
             unsigned int                TxBlockSize)
{
    E1_DATA* E1DataPtr;
    BOOL     ProtoChanged;

#if !defined(FAX) && !defined(PCMROUTER_FAX)
    PARAM_NOT_USED(B3Protocol);
    PARAM_NOT_USED(B3ProtoParams);
#endif

    E1_ACCESS(BChan);

    E1_TxIrqHandler = B2Tx_IrqHandler;

#if defined(E1_DEBUG)
    CA_PRINTF("[%x]E1: Open(RxBlockSize:%d, TxBlockSize:%d)\n", BChan, RxBlockSize, TxBlockSize);
#endif

    /*----- Prüfung, ob mit geändertem Protokoll geöffnet wird --------------*/

    if (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE)              
    {
        E1_RemoteProtocol  = 0;
        E1_B1ProtoChanged = TRUE;  /* nötige Initialisierung beim 1. Öffnen */ 
    }
    else
    {            
        if (E1_B1Protocol != B1Protocol)         /* gleiches Protokoll ?     */
        {
            ProtoChanged = TRUE;       /* unterschdl. Protokolle -> Änderung */
        }
        else
        {
            switch(E1_B1Protocol)                    /* gleiche Parameter ?  */
            {

#if defined(GSM)  || defined(M3)
            case CAP20_B1_ISO3309 :           /* bei ISO3309 -> V110 prüfen  */
#endif

            case CAP20_B1_V110:               /* V110-Parameter vergleichen  */
                ProtoChanged = memcmp(&(E1_B1ProtoParams.p_V110),
                                      &(B1ProtoParams->p_V110),
                                      sizeof(_cap20_B1ParamsV110))
                               ? TRUE         /* Unterschied                 */
                               : FALSE;       /* gleiche Parameter           */
                break;

#if defined(MODEM)                            /* Modem-Parameter vergleichen */
            case CAP20_B1_MODEM:
                ProtoChanged = memcmp(&(E1_B1ProtoParams.p_Modem),
                                      &(B1ProtoParams->p_Modem),
                                      sizeof(_cap20_B1ParamsModem))
                               ? TRUE         /* Unterschied                 */
                               : FALSE;       /* gleiche Parameter           */
                break;
#endif

#if defined(FAX)                              /* Fax-Parameter vergleichen   */
            case CAP20_B1_T30:
                ProtoChanged = memcmp(&(E1_B1ProtoParams.p_T30),
                                      &(B1ProtoParams->p_T30),
                                      sizeof(_cap20_B1ParamsT30))
                               ? TRUE         /* Unterschied                 */
                               : FALSE;       /* gleiche Parameter           */
                break;
#endif

            default:           /* Alle anderen Prot. haben keine Parameter.  */
                ProtoChanged = FALSE;      /*   gleiches Prot. -> keine Änd. */
            }
        }

        E1_B1ProtoChanged = ((E1_B1ProtoChanged == TRUE) ||
                             (ProtoChanged == TRUE))
                            ? TRUE
                            : FALSE;

        if (E1_B1ProtoChanged == FALSE)            /* Alles beim alten ?     */
        {
#if defined(E1_DEBUG)
	        CA_PRINTF("[%x]E1: Open(): chan already open, no params changed => ignored! \n", BChan);
#endif
            if (E1_WaitForBLKOpen == FALSE)
            {
                if (ChM_IsDChan(BChan))
                {
                    TraceRxIRQ(BChan, E1_TraceAktIndMsg, E1_TraceAktIndMsgSize);
                }
            	E2_ENQUEUE32(PH_AKT_IND, 0, 0, BChan); /* keine Veränderung: */
            }
            return;                                /*   kein erneutes Öffnen */
        }

        /* Re-Open-Maßnahmen */
        E1_Active = FALSE;
        E1_Flush(BChan);                         /* E2-Datenhandle freigeben */
    }

    /*----- eigentliche 'Open'-Maßnahmen ------------------------------------*/

    if (ChM_IsDChan(BChan))
    {
        B1Protocol = CAP20_B1_HDLC64;  /* D-Kanal: mit HDLC-Protokoll öffnen */
        E1_BChannelInfo.BCH_Operation = (unsigned)-1;      /* Default setzen */
    }

    E1_B1Protocol = B1Protocol;
    switch(E1_B1Protocol)         /* Festlegung des Betriebsmodus anhand der */
    {                             /*   B1-Protokoll-Information              */
    case CAP20_B1_HDLC64:         /* HDLC */
    case CAP20_B1_HDLC64Inv:
    case CAP20_B1_V110sync:           /* V110sync -> HDLC */
        E1_Mode = MODE_MAIN_HDLC;
        E1_BLKProto      = BLK_PROTO_HDLC;
        E1_ProgressProto = 0;
        TxBlockSize = E1_MaxBlockSize;  /* bei HDLC empfohlene = max. Blockgr. */
        break;

#if defined(ATM)
    case CAP20_B1_ATM:                /* ATM */
        E1_Mode = MODE_MAIN_ATM;
        E1_BLKProto      = BLK_PROTO_HDLC;
        E1_ProgressProto = 0;
        TxBlockSize = E1_MaxBlockSize;  /* bei HDLC empfohlene = max. Blockgr. */
#if defined(E1_DEBUG)
        CA_PRINTF("E1: ATM_Open(VPI:%d VCI:%d VCC-type:%d)\n",
                  (BYTE)(B1ProtoParams->p_ATM.ATM_VPI),
                  (USHORT)(B1ProtoParams->p_ATM.ATM_VCI),
                  B1ProtoParams->p_ATM.ATM_VCC);
#endif
        assert(E1_ATMVcc == NULL);    /* nicht mehrmals gleichzeitig öffnen! */
        E1_ATMVcc = ATM_Open((BYTE)(B1ProtoParams->p_ATM.ATM_VPI),
                             (unsigned short)(B1ProtoParams->p_ATM.ATM_VCI),
                             B1ProtoParams->p_ATM.ATM_VCC,
                             &E1_ATMDataInd);
        break;
#endif
    case CAP20_B1_Bit56:              /* Transparent (56kBit/s) */
    case CAP20_B1_Bit64:              /* Transparent (64kBit/s) */
        E1_Mode          = MODE_MAIN_TRANSP;
        E1_BLKProto      = BLK_PROTO_TRANSP;
        E1_ProgressProto = 0;
#if defined(PCMROUTER_CLEARCHANNEL)
        if(B3Protocol == CAP20_B3_MODEM) {
            /*--- EC und PLC aus! ---*/
            E1_RemoteProtocol = (1 << CAP20_B1_Bit64);
        }
#endif/*--- #if defined(PCMROUTER_CLEARCHANNEL) ---*/
#if defined(DTMF)
        SET_DTMF(E1_Mode);            /* DTMF zuschalten */
        /*--- if (BChan > (D_MAX_CHANs * POTS_D_CHANNEL)) { ---*/ /* 2. POTS BChan wird schon für SIP vergeben */
            /*--- DTMF_Open(BChan,  0x4711, TxBlockSize, ALaw); ---*/ /*--- aktiviert DTMF filter ---*/
        /*--- } else { ---*/
        	DTMF_Open(BChan, RxBlockSize, TxBlockSize, ALaw);
        /*--- } ---*/
#endif
#if defined(PLC)
#if defined(LINEAR_SUPPORT)
#if defined(E1_DEBUG)
        CA_PRINTF("----> plc-init 8 -> 16 <----\n");
#endif/*--- #if defined(E1_DEBUG) ---*/
        /*--- nur VAG3 konvertiert gleich zu 16 Bit linear ---*/
        E1_plcmode = 1;
        PLCInit(&E1_plc, 1, 0);   
#else/*--- #if defined(LINEAR_SUPPORT) ---*/
#if defined(E1_DEBUG)
        CA_PRINTF("----> plc-init 8 -> 8 <----\n");
#endif/*--- #if defined(E1_DEBUG) ---*/
        E1_plcmode = 2;
        PLCInit(&E1_plc, 1, 1);   
#endif/*--- #else ---*//*--- #if defined(LINEAR_SUPPORT) ---*/
#endif/*--- #if defined(PLC) ---*/              
        break;
#if defined(LINEAR_SUPPORT)
    /*--- 5010 & 5012 ---*/
    case CAP20_B1_Bit64Linear:           
        E1_Mode          = MODE_MAIN_TRANSP;
        E1_BLKProto      = BLK_PROTO_TRANSP_LINEAR;
        E1_ProgressProto = 0;
        ALaw        = 2;
#if defined(DTMF)
        SET_DTMF(E1_Mode);            /* DTMF zuschalten */
        /*--- if (BChan > (D_MAX_CHANs * POTS_D_CHANNEL)) { ---*/ /* 2. POTS BChan wird schon für SIP vergeben */
            /*--- DTMF_Open(BChan,  0x4711, TxBlockSize, ALaw); ---*/ /*--- aktiviert DTMF filter ---*/
        /*--- } else { ---*/
        	DTMF_Open(BChan, RxBlockSize, TxBlockSize, ALaw);
        /*--- } ---*/
#endif
#if defined(PLC)
#if defined(E1_DEBUG)
        CA_PRINTF("----> plc-init 16 -> 16 <----\n");
#endif/*--- #if defined(E1_DEBUG) ---*/
        E1_plcmode = 0;
        PLCInit(&E1_plc, 0, 0);
#endif/*--- #if defined(PLC) ---*/              
        break;
#endif /*--- #if defined(LINEAR_SUPPORT) ---*/
#if defined(PCMROUTER_WIDEBAND)
    case CAP20_B1_Bit64Linear16KHZ:      
        E1_Mode = MODE_MAIN_TRANSP;
        E1_BLKProto      = BLK_PROTO_TRANSP_LINEAR16KHZ;
        E1_ProgressProto = 0;
        ALaw        = 2;

#if defined(DTMF)
        SET_DTMF(E1_Mode);            /* DTMF zuschalten */
        /*--- if (BChan > (D_MAX_CHANs * POTS_D_CHANNEL)) { ---*/ /* 2. POTS BChan wird schon für SIP vergeben */
            /*--- DTMF_Open(BChan,  0x4711, TxBlockSize, ALaw); ---*/ /*--- aktiviert DTMF filter ---*/
        /*--- } else { ---*/
        	DTMF_Open(BChan, RxBlockSize, TxBlockSize, ALaw);
        /*--- } ---*/
#endif
#if defined(PLC)
#if defined(E1_DEBUG) | 1
        CA_PRINTF("----> plc-init 16 -> 16 (16 KHz) <----\n");
#endif/*--- #if defined(E1_DEBUG) ---*/
        E1_plcmode = 0;
        PLCInit(&E1_plc, 0, 0);
#endif/*--- #if defined(PLC) ---*/              
        break;
    case CAP20_B1_CAPICODEC:
#if defined(PCMROUTER_CLEARCHANNEL)
        if(B3Protocol == CAP20_B3_MODEM) {
            /*--- EC und PLC aus! ---*/
            E1_Mode           = MODE_MAIN_HDLC;
            E1_BLKProto       = BLK_PROTO_TRANSP_PACKET;
            E1_ProgressProto  = 0;
            TxBlockSize       = E1_MaxBlockSize;  /* bei HDLC empfohlene = max. Blockgr. */
            E1_RemoteProtocol = (1 << CAP20_B1_Bit64);
            break;
        }
        /*--- kein break ---*/
#endif/*--- #if defined(PCMROUTER_CLEARCHANNEL) ---*/
    case CAP20_B1_CAPICODEC16KHZ:
#if defined(E1_DEBUG)
        CA_PRINTF("[0x%x]----> CODEC-Mode <----\n", BChan);
#endif/*--- #if defined(E1_DEBUG) ---*/
        E1_Mode           = MODE_MAIN_HDLC;
        E1_BLKProto       = BLK_PROTO_TRANSP_PACKET;
        E1_ProgressProto  = 0;
        TxBlockSize       = E1_MaxBlockSize;  /* bei HDLC empfohlene = max. Blockgr. */
        E1_RemoteProtocol = (1 << E1_B1Protocol); /*--- Blockebene waehlt LIN oder LIN16 aus ! ---*/
        break;
#endif /*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(V110)
    case CAP20_B1_V110:               /* V110 */
        E1_Mode = MODE_MAIN_V110;
        E1_BLKProto       = BLK_PROTO_TRANSP;
        E1_ProgressProto  = 0;
        V110_Open(BChan,
                  B1Protocol,
                  (_cap20_B1ParamsV110*)B1ProtoParams,
                  RxBlockSize,
                  TxBlockSize);
        break;
#endif

#if defined(GSM)                      /* ISO3309 */
    case CAP20_B1_ISO3309:
        E1_Mode = MODE_MAIN_ISO3309;
        E1_BLKProto       = BLK_PROTO_TRANSP;
        E1_ProgressProto  = 0;
        V110_Open(BChan,
                  B1Protocol,
                  (_cap20_B1ParamsV110*)B1ProtoParams,
                  RxBlockSize,
                  TxBlockSize); 
        I33_Open(BChan, B1ProtoParams);
        E1_TxIrqHandler = I33_IrqHandler;
        E1_RxI33BuffCnt = 0;
        E1_RxI33B2Fail = FALSE;
        break;
#endif

#if defined(M3)                      /* ISO3309 */
    case CAP20_B1_ISO3309:
#if defined(E1_DEBUG)
        CA_PRINTF("File %s, @ %d",__FILE__, __LINE__);
#endif
        E1_Mode = MODE_MAIN_ISO3309;
        E1_BLKProto       = BLK_PROTO_HDLC;
        E1_ProgressProto  = 0;
        I33_Open(BChan, B1ProtoParams);
        E1_TxIrqHandler = I33_IrqHandler;
        E1_RxI33BuffCnt = 0;
        E1_RxI33B2Fail = FALSE;
        break;
#endif

#if defined(MODEM)
    case CAP20_B1_MODEM:              /* Modem */
        E1_Mode = MODE_MAIN_MODEM;
        E1_BLKProto       = BLK_PROTO_TRANSP;
        E1_ProgressProto  = 0;
        MODEM_Open(BChan,
                   B1Protocol,
                   (_cap20_B1ParamsModem*)B1ProtoParams,
                   RxBlockSize,
                   TxBlockSize,
                   Initiator,
                   ALaw);
        E1_RxTimeoutCnt = 0;

# if defined(DTMF)
        SET_DTMF(E1_Mode);            /* DTMF zuschalten */
        DTMF_Open(BChan, RxBlockSize, TxBlockSize, ALaw);
# endif
        break;
#endif
#if defined(FAX)
    case CAP20_B1_T30:                /* Fax */
        E1_Mode           = MODE_MAIN_FAX;
        E1_BLKProto       = BLK_PROTO_TRANSP;
        E1_ProgressProto  = 0;
        FAX_Open(BChan,
                 B1Protocol,
                 (_cap20_B1ParamsT30*)B1ProtoParams,
                 B3Protocol,
                 (_cap20_B3ParamsT30*)B3ProtoParams,
                 RxBlockSize,
                 TxBlockSize,
                 Initiator,
                 ALaw);
# if defined(DTMF)
        SET_DTMF(E1_Mode);            /* DTMF zuschalten */
        DTMF_Open(BChan, RxBlockSize, TxBlockSize, ALaw);
# endif
        break;
#endif
#if defined(PCMROUTER_FAX)
    case CAP20_B1_T30:                /* Fax */
        /*--- CA_PRINTF("----> Fax-Mode <----\n"); ---*/
        E1_Mode             = MODE_MAIN_HDLC;
        E1_BLKProto         = BLK_PROTO_TRANSP_PACKET;
        E1_ProgressProto    = 0;
        TxBlockSize         = E1_MaxBlockSize;     /* bei HDLC empfohlene = max. Blockgr. */
        E1_RemoteProtocol   = (1 << CAP20_B1_T30); /*--- Sonderfall: Blockebene muss Remoteprotokoll fahren! ---*/
        /*--- kein DTMF, da Daten als SFF die Blockebene verlasssen ---*/
        break;
#endif/*--- #if defined(PCMROUTER_FAX) ---*/

    default:
        /* ToDo:
            case CAP20_B1_EXTERNAL:
        */
        assert(0);
    }

    if (B1ProtoParams)                     /* Protokoll-Parameter bernehmen */
        E1_B1ProtoParams = *B1ProtoParams;
    if (BChannelInfo)
        E1_BChannelInfo = *BChannelInfo;
    if (E1_BChannelInfo.BCH_Operation == (unsigned)-1)     /* Default setzen */
    {
        E1_BChannelInfo.BCH_MaskArray[0] = (BYTE)(ChM_IsDChan(BChan) ? 0xff : 0);
        E1_BChannelInfo.BCH_MaskArray[1] = (BYTE)((ChM_IsBChan(BChan) && (ChM_GetChannelNr(BChan) % 2) == 0) ? 0xff : 0);
        E1_BChannelInfo.BCH_MaskArray[2] = (BYTE)((ChM_IsBChan(BChan) && (ChM_GetChannelNr(BChan) % 2) != 0) ? 0xff : 0);
    }
                             /* ChanInfo anpassen (U.S.-ISDN), falls default */ 
    if ((E1_B1Protocol == CAP20_B1_Bit56 ||
         E1_B1Protocol == CAP20_B1_V110sync) &&
        E1_BChannelInfo.BCH_MaskArray[(ChM_GetChannelNr(BChan) % 2) + 1] == 0xff) 
    {
        E1_BChannelInfo.BCH_MaskArray[(ChM_GetChannelNr(BChan) % 2) + 1] = (BYTE)0x7f;
    }

    E1_Initiator = Initiator;
    E1_ALaw = ALaw;
    E1_RxBlockSize = RxBlockSize;
    E1_CurrentBlkSize = TxBlockSize;       /* aktuelle = empfohlene Blockgr. */

    E1_B2TxDataHandle = UNDEF_B2DATA;    /* Handle auf Datenbereiche init.   */
    E1_B2RxDataHandle = UNDEF_B2DATA;

#if defined(E1_DEBUG)
    if (E1_WaitForBLKOpen == TRUE)
        CA_PRINTF("[%x]E1: Open(): deferred, WaitForBLKOpen == TRUE\n", BChan);
#endif

    if (E1_WaitForBLKOpen == FALSE)
    {
        E1_WaitForBLKOpen  = TRUE;
        E1_WaitForBLKClose = FALSE; 
        E1_B1ProtoChanged  = FALSE;
#if defined(PCMROUTER_FAX)
        /*--- Aufruf VOR dem Aktivieren ---*/
        if(E1_RemoteProtocol & (1 << CAP20_B1_T30)) {
            unsigned T30_Ext     = (B3Protocol == CAP20_B3_T30Ext) ? 1 : 0;
            unsigned T30_ResOpt  = B3ProtoParams ?  ((_cap20_B3ParamsT30 *)B3ProtoParams)->T30_Resolution : 0;
            unsigned T30_Format  = B3ProtoParams ?  ((_cap20_B3ParamsT30 *)B3ProtoParams)->T30_Format : 0;
            unsigned char *T30_StationID  = B3ProtoParams ?  ((_cap20_B3ParamsT30 *)B3ProtoParams)->T30_StationID : (unsigned char *)"";
            unsigned char *T30_HeadLine   = B3ProtoParams ?  ((_cap20_B3ParamsT30 *)B3ProtoParams)->T30_HeadLine :  (unsigned char *)"";
            BLK_SetFaxParam(BChan, T30_Ext, T30_ResOpt, T30_Format, T30_StationID, T30_HeadLine);
            E1_RemoteProtocol |= Initiator ? 1 : 0; /*--- Initiator 0: Server sonst Client ---*/
        }
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
        BLK_Activate(BChan, E1_BLKProto, E1_BChannelInfo.BCH_MaskArray, E1_CurrentBlkSize, E1_RxBlockSize, &E1_RemoteProtocol);
    }
}

/*---------------------------------------------------------------------------*\
 * Öffen-Maßnahmen, nachdem BLOCK-Ebene vollständig geöffnet ist
\*---------------------------------------------------------------------------*/
void E1_OpenReady(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);
	if ((E1_WaitForBLKOpen == FALSE) && (!ChM_IsDChan(BChan)))
		return;

#if defined(E1_DEBUG)
    CA_PRINTF("[%x]E1: OpenReady()\n", BChan);
#endif

#if defined(ATM) && defined(WAZ_ON)
    if (E1_ATMControlChannelState == ATM_CCSTATE_OPENPENDING &&
        E1_ATMControlChannel == BChan)
    {
#if defined(E1_DEBUG)
        CA_PRINTF("[%x]E1: ... for WAZ control channel\n", BChan);
#endif
        E1_ATMControlChannelState = ATM_CCSTATE_ACTIVE;
        return;
    } 
#endif

    if (E1_B1ProtoChanged == TRUE)       /* bei Änderung erneut öffnen       */
    {
#if defined(E1_DEBUG)
        CA_PRINTF("[%x]E1: protocol changed -> re-open \n", BChan);
#endif

        E1_B1ProtoChanged = FALSE;
        BLK_Activate(BChan, E1_BLKProto, E1_BChannelInfo.BCH_MaskArray,
                     E1_CurrentBlkSize, E1_RxBlockSize, &E1_RemoteProtocol);
        return;
    }

    CheckProtocol(BChan);

    E1_WaitForBLKOpen = FALSE;           /* BLK-Open fertig                  */
    E1_Active = TRUE;                    /* Kanal ab jetzt in Betrieb        */

    switch (GET_MODE_MAIN(E1_Mode))      /* bei verbindungslosen Protokollen */
    {                                    /*   aktive Verbindung melden       */
    case MODE_MAIN_HDLC:                        
#if defined(ATM)             
    case MODE_MAIN_ATM:                        
#endif
        if (ChM_IsDChan(BChan))
        {
            TraceRxIRQ(BChan, E1_TraceAktIndMsg, E1_TraceAktIndMsgSize);
#if defined(NT_MODE)
            if (IsDChanNT(BChan) == TRUE)      
            {
                break;    /* kein AKT_IND-Message für D-NT */
            }
#endif
        }
        E2_ENQUEUE32(PH_AKT_IND, 0, 0, BChan);          /* hier auch D-Kanal */
        break;

    case MODE_MAIN_TRANSP:
        E2_ENQUEUE32(PH_AKT_IND, 0, 0, BChan);
        break;

#if defined(GSM) || defined(M3)             
    case MODE_MAIN_ISO3309:
        if(E1_RemoteProtocol & (1 << CAP20_B1_ISO3309)) 
        {
            /* wird sonst von V110-Lib gemacht, die hier übergangen wird */
            E2_ENQUEUE32(PH_AKT_IND, 0, 0, BChan);
        }
        break;
#endif
    }

#if defined(C4) || defined(NT_MODE)
#if defined(NT_MODE)
    if (IsDChanNT(BChan))
#endif
    {
        BLK_TxStart(BChan);
    }
#endif
}

/*---------------------------------------------------------------------------*\
 * Schließen eines Kanals
\*---------------------------------------------------------------------------*/
void E1_Close(BCHAN BChan)
{
    E1_DATA* E1DataPtr;

#if defined(E1_DEBUG)
    CA_PRINTF("[%x]E1: Close()\n", BChan);
#endif

    E1_ACCESS(BChan);
    if (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE)      /* bereits zu */
        return;
    E1_WaitForBLKClose = TRUE; 
#if defined(PCMROUTER_FAX)
    if(E1_RemoteProtocol & (1 << CAP20_B1_T30) && (E1_RemoteProtocol & 1)) {
        BLK_Deactivate(BChan);                /* BLK-Ebene verzoegert schliessen (codec-Treiber gibt Abbau vor) */
        return;
    }
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
    BLK_Deactivate(BChan);                /* BLK-Ebene schließen             */
    E1_Active = FALSE;                    /* E1-Ebene deaktivieren           */
}

/*---------------------------------------------------------------------------*\
 * Schließ-Maßnahmen, nachdem BLOCK-Ebene sicher geschossen ist
\*---------------------------------------------------------------------------*/ 
void E1_CloseReady(BCHAN BChan
#if defined(ATM)
                   , unsigned int Error
#endif
                  )
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);
    if (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE && E1_WaitForBLKClose == FALSE)      /* bereits zu */
        return;

    E1_WaitForBLKOpen = FALSE;      /* muß wieder abgeschaltet werden, falls */
                                    /* während BlockOpen E1_Close von oben   */
                                    /* aufgerufen wird                       */
    E1_Active = FALSE;  /* Falls die BLK-Ebene den Kanal von sich aus        */
                        /* schließt, ruft sie CloseReady auf ohne Umweg über */
                        /* E1_Close, so daß auch hier E1 deaktiviert werden  */
                        /* muß !                                             */
    E1_WaitForBLKClose = FALSE; 

#if defined(E1_DEBUG)
    CA_PRINTF("[%x]E1: CloseReady()\n", BChan);
#endif

#if defined(DTMF)
    if (GET_MODE_DTMF(E1_Mode))
    {
        DTMF_Close(BChan);
        RESET_DTMF(E1_Mode);                    /* DTMF abschalten           */
    }
#endif

    switch (GET_MODE_PROTO(E1_Mode))            /* Protokoll 'schließen'     */
    {
#if defined(V110)
    case MODE_PROTO_V110:                       /* V110-Modul                */
        V110_Close(BChan);
        break;
#endif

#if defined(GSM)                                /* ISO3309-Modul             */
    case MODE_PROTO_ISO3309:                            
        I33_Close(BChan);
        V110_Close(BChan);
        break;
#endif

#if defined(M3)                                /* ISO3309-Modul             */
    case MODE_PROTO_ISO3309:                            
        I33_Close(BChan);
        break;
#endif

#if defined(MODEM)
    case MODE_PROTO_MODEM:
        MODEM_Close(BChan);                     /* Modem-Modul               */
        break;
#endif

#if defined(FAX)
    case MODE_PROTO_FAX:                        /* Fax-Modul                 */
        FAX_Close(BChan);
        break;
#endif

#if defined(ATM)
    case MODE_PROTO_ATM:                        /* ATM-Modul                 */
        ATM_Close(E1_ATMVcc);
        E1_ATMVcc = NULL;
        break;
#endif
    }

    memset(&E1_BChannelInfo, 0, sizeof(E1_BChannelInfo));

    E1_Flush(BChan);                             /* B2-Datenhandle freigeben */

    if (ChM_IsDChan(BChan))
    {
        TraceRxIRQ(BChan, E1_TraceDeaktIndMsg, E1_TraceDeaktIndMsgSize);
    }
#if defined(ATM)
    E2_ENQUEUE32(PH_DEAKT_IND, Error, 0, BChan);     /* an Ebene 2 melden    */
#else
    E2_ENQUEUE32(PH_DEAKT_IND, 1, 0, BChan);     /* an Ebene 2 melden        */
#endif
}

/*---------------------------------------------------------------------------*\
 * Bereitschaftsmeldung der Analog-Protokolle
\*---------------------------------------------------------------------------*/ 
void Analog_Activated(unsigned int BChan)
{
    B1_Enqueue32(PH_AKT_IND, 0, 0, BChan);
}

/*---------------------------------------------------------------------------*\
 * Abmeldung der Analog-Protokolle
\*---------------------------------------------------------------------------*/ 
void Analog_Deactivated(unsigned int BChan)
{
    B1_Enqueue32(PH_DEAKT_IND, 1, 0, BChan);
}

