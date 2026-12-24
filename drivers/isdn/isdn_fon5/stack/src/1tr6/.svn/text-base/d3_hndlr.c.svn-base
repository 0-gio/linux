/*---------------------------------------------------------------------------*\

 * $Id: d3_hndlr.c 1.31 2000/07/10 14:22:59Z HJOrtmann Exp $

 * $Log: d3_hndlr.c $
 * Revision 1.31  2000/07/10 14:22:59Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.30  2000/03/20 13:50:55Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.29  1999/12/09 12:38:08Z  HJOrtmann
 * - HJO/NP: const entfernt
 * Revision 1.28  1999/11/08 08:40:54Z  HJOrtmann
 * - HJO: Anpassung wg. C4: 1TR6 nicht f¸r C4
 * Revision 1.27  1999/09/10 14:11:46Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.26  1999/09/06 13:16:06Z  HJOrtmann
 * - HJO/MP: E3->E2->E3 Parameter
 * Revision 1.25  1999/08/18 14:59:48Z  HJOrtmann
 * - HJO: D3_LastFrame entfernt
 * Revision 1.24  1999/08/18 14:07:27Z  HJOrtmann
 * - HJO: D3_Interface fix setzen
 * Revision 1.23  1999/08/04 15:41:50Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.22  1999/06/08 12:45:05  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.21  1999/06/07 16:34:05  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.20  1999/03/02 13:02:14  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.19  1998/11/03 14:09:34  HJOrtmann
 * - HJO/KL: CancelLocalQueue muss Ressourcen freigeben
 * Revision 1.18  1998/10/06 13:53:58  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.17  1998/03/31 13:52:42  HJOrtmann
 * - HJO: D3_Param2 nicht mehr lokal deklarieren
 * Revision 1.16  1998/01/16 15:26:28  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.15  1997/04/09 13:36:33  JSchieberlein.sw.avm
 * - JOSH: Switch_Led -> CM_Switch_Led
 * Revision 1.14  1997/01/28 16:06:40  HJORTMANN
 * - HJO: Ausgaben !NDEBUG korrigiert (fehlendes default)
 * Revision 1.13  1996/12/12 16:26:42  HJORTMANN
 * - HJO: nach 1TR6 DISC, um die Verbindung sofort zu beenden
 * Revision 1.12  1996/12/12 15:52:22  HJORTMANN
 * - HJO: bei Rel auch Cause senden
 * Revision 1.11  1996/12/12 10:29:44  HJORTMANN
 * - HJO: Rufablehnung geÑndert (Senden von Alert/Rel mit Cause)
 * Revision 1.10  1996/10/31 12:13:23  HJORTMANN
 * - HJO: T1 Led wg. D2 untersÅtzen
 * Revision 1.9  1996/10/30 18:45:17  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.8  1996/10/29 09:24:32  HJORTMANN
 * - HJO: Syntaxfehler
 * Revision 1.7  1996/10/18 14:31:54  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.6  1996/10/10 18:22:48  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.5  1996/10/07 14:06:21  HJORTMANN
 * - HJO: PLCIKnownToAppl komplett auf D-Kanal verwalten
 * Revision 1.4  1996/10/04 12:22:20  HJORTMANN
 * - HJO: 32 bit Queues
 * Revision 1.3  1996/09/27 10:44:30  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/09/09 15:10:01  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.1  1996/08/19 17:41:26  HJORTMANN
 * Initial revision
 * Revision 1.9  1996/07/23 16:52:43  HJORTMANN
 * - HJO: :-(
 * Revision 1.8  1996/07/23 16:51:00  HJORTMANN
 * - HJO: INFO_REQ's im State 10 bearbeiten (?)
 * Revision 1.7  1996/07/15 13:37:39  HJORTMANN
 * - HJO: Anzeige CHI als INFO_IND
 * Revision 1.6  1996/07/09 18:06:35  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.5  1996/06/10 11:24:23  HJORTMANN
 * - HJO: d3dqueue wird nicht mehr gebraucht
 * Revision 1.4  1996/03/27 18:01:58  HJORTMANN
 * - HJO: incomming Setup->State 6 (ALERT bei CAPI2.0 von Anwendung)
 * B-Kanal-PrÅfung bei incomming call raus, P2P ist bei FV2 immer gesetzt
 * Revision 1.3  1996/03/27 14:28:39  HJORTMANN
 * - HJO: CR 0 ist gÅltig bei 1TR6
 * Revision 1.2  1996/03/26 15:35:02  HJORTMANN
 * - HJO: ignore call --> REL statt DISC
 * Revision 1.1  1996/03/08 16:22:25  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include <ctype.h>

#include "capi20.h"
#include "cap20.h"
#include "cip.h"
#include "map.h"

#include "queues.h"
#include "mytimer.h"
#include "ddata.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_scan.h"
#include "_d3_scan.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "d3_send.h"
#include "d3_cause.h"
#include "d3_hndlr.h"
#include "aoc.h"
#include "utils/lower.h"
#include "debug.h"
#include "mem_sub.h"
#if defined(T1)
#include "t1_led.h"
#endif

/*---------------------------------------------------------------------------*/
static D3_SETUP_INFO MUST_NOT_BE_USED;
void    *pD3_CAPIParam = &MUST_NOT_BE_USED;

#undef isdigit
#define isdigit(x)      (((x) >= '0') && ((x) <= '9'))
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocD3Info(void) {
    D3_INFO *pD3Info;

    pD3Info = MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (pD3Info != 0) {
        memcpy( pD3Info, &D3_MsgDataCAPIINFO, sizeof(D3_INFO) );
    }
    return pD3Info;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeCAPIParams(void) {
    MEM_SubFree(NULL, pD3_CAPIParam);
    pD3_CAPIParam = &MUST_NOT_BE_USED;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (NDEBUG) && 0
static void PrintWElem (BYTE *CIF) {
    int len = *(CIF + 1);
    CA_PRINTF ("\nWElem: %x, len %d: ", *CIF, *(CIF + 1));
    CIF += 2;
    while (len-- > 0) {
        CA_PRINTF ("%x", *CIF++);
    }
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_FrameOK(USHORT Msg, DDATA x, DDATA x1) {
    if (Msg == DL_DATA_IND) {
	D2_Enqueue32(DL_READY_REQ, x1, 0, ChC_IsDChan0);
    } 
    DDATA_Free(x);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_SetErrorLayer(int Reason) {
    if (! D3_ReleaseReason) {
        D3_ReleaseReason = Reason;
        if (Reason == D3_REASON_DISCONNECTFROMNETWORK) {
	    D3_ReleaseCause = CA_MAP_CauseToDSS1 (W_CAU_Cause(D3_MsgData.CAU));
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void ActivateLocalQueue() {
    USHORT	msg;
    int32	P1, P2;
    ChT_Channel C;

    while (D3_MsgAvail()) {
	msg = D3_Dequeue32(&P1, &P2, &C);
	D3_LocalEnqueue32 (msg, P1, P2, C);
    }
    while (D3_LocalMsgAvail()) {
	msg = D3_LocalDequeue32(&P1, &P2, &C);
	D3_Enqueue32 (msg, P1, P2, C);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CancelLocalQueue(USHORT Param) {
    USHORT  msg;
    int32   p1, p2;
    D3_INFO *pD3Info;
    while ((msg = D3_LocalDequeue32(&p1, &p2, NULL)) != 0) {
	switch (msg) {
	case DL_UNIT_DATA_IND:
	case DL_DATA_IND:
            D3_FrameOK(msg, (DDATA)p1, (DDATA)p2);
	    break;
	case NL_DEACTIVATE_REQ:
	case NL_RELEASE_REQ:
	    Param = D3_REASON_LAYER3;
	    /*----- kein break -----*/
        case NL_ESTABLISH_REQ:
            D3_SetTransAction((PLCI)p1);
	    D3_CRFree();
            D3_SetErrorLayer(Param);
	    pD3Info = AllocD3Info();
	    if (pD3Info) {
		pD3Info->ReleaseReason = D3_ReleaseReason;
		pD3Info->ReleaseCause = D3_ReleaseCause;
	    }
	    CAPI_DEnqueue32(NL_RELEASE_IND, (PLCI)p1, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
            if (msg != NL_DEACTIVATE_REQ) {
		MEM_SubFree(NULL, QUEUE_Param2Ptr(p2));
	    }
	    break;
        case NL_ALERT_REQ:
        case NL_ACTIVATE_RESP:
        case NL_INFO_REQ:
            MEM_SubFree(NULL, QUEUE_Param2Ptr(p2));
            break;
	}
    }
}

static void D3_Prolog(BYTE Cause);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CopyAddr1 (BYTE *dest, BYTE *src) {

    if (*(src + 1) > 0) {
        *dest = *(src + 1);
        memcpy (dest + 1, src + 2, *dest);
        *(dest + 1) = 0x80;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CopyAddr2 (BYTE *dest, BYTE *src) {

    if (*(src + 1) > 0) {
        *dest = *(src + 1);
        memcpy (dest + 2, src + 2, *dest);
        *(dest + 1) = 0x00;
        *(dest + 2) = 0x80;
        (*dest)++;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void MapInfos(void) {

    /*----- nur zur Sicherheit, sollte  nicht vorkommen! -----*/
    assert (D3Data.plci != NO_PLCI);
    if (D3Data.plci == NO_PLCI) return;

    /*----- vorbelegen -----*/
    memcpy (D3_MsgDataCAPIINFO.ConnectedPartyNumber, D3_ConnectedPN, D3_ConnectedPN[0]+1);
    CopyAddr2 (D3_MsgDataCAPIINFO.ConnectedPartyNumber, D3_MsgData.CAD);
    CopyAddr2 (D3_MsgDataCAPIINFO.CallingPartyNumber, D3_MsgData.OAD);
    CopyAddr1 (D3_MsgDataCAPIINFO.CalledPartyNumber, D3_MsgData.DAD);

    if (W_LEN (D3_MsgData.CAU) > 0) {
        /*----- BuildCauseInfoInd (D3_MsgDataCAPIINFO.Cause, D3_MsgData.CAU); -----*/
        D3_SetErrorLayer (D3_REASON_DISCONNECTFROMNETWORK);
    }
    if (W_LEN (D3_MsgData.DTE) > 0) {
        BuildDateTimeInfoInd (D3_MsgDataCAPIINFO.Date, D3_MsgData.DTE);
    }
    if (W_LEN (D3_MsgData.DSP) > 0) {
        BuildDisplayInfoInd (D3_MsgDataCAPIINFO.Display, D3_MsgData.DSP);
    }

    /*----- kein Fehler in MessageTyp steht die 1TR6 Kodierung drin -----*/
    BuildProgressInfoInd (&D3_MsgDataCAPIINFO.MessageTyp, D3_MsgDataCAPIINFO.MessageTyp);

    if (W_LEN (D3_MsgData.CIF) > 0) {
        BuildChargingUnitsInfoInd (&D3_MsgDataCAPIINFO.ChargingUnits, D3_MsgData.CIF);
        D3_MsgDataCAPIINFO.ChargingAvailable = TRUE;
    }
    if (W_LEN (D3_MsgData.CHI) > 0) {
	memcpy (D3_MsgDataCAPIINFO.ChannelInformation,
		&D3_MsgData.CHI[1],
		min(
		    1 + W_LEN(D3_MsgData.CHI),
		    sizeof (D3_MsgDataCAPIINFO.ChannelInformation)
		)
	       );
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Nop(void) { }
static void State_0 (void);
static void State_1 (void);
static void State_2 (void);
static void State_3 (void);
static void State_4 (void);
static void State_6 (void);
static void State_7 (void);
static void State_8 (void);
static void State_10 (void);
static void State_11 (void);
static void State_19 (void);

#define D3_Protocoll(x)     D3_STATE[x].PFkt
#define D3_Timer(x)	    D3_STATE[x].TimerValue

static struct {
    void(*PFkt) (void);
    USHORT TimerValue;
} D3_STATE[20] = {
    /*---  0 ---*/	{State_0, 0},
    /*---  1 ---*/	{State_1, D3_T303},
    /*---  2 ---*/	{State_2, D3_T304},
    /*---  3 ---*/	{State_3, D3_T310},
    /*---  4 ---*/	{State_4, 4*60},	/*----- T3AA trotz P-MP -----*/
    /*---  5 ---*/	{Nop, 0},
    /*---  6 ---*/      {State_6, 15},
    /*---  7 ---*/	{State_7, 0},
    /*---  8 ---*/	{State_8, D3_T313},
    /*---  9 ---*/	{Nop, 0},
    /*--- 10 ---*/	{State_10, 0},
    /*--- 11 ---*/	{State_11, D3_T305},
    /*--- 12 ---*/	{Nop, 0},
    /*--- 13 ---*/	{Nop, 0},
    /*--- 14 ---*/	{Nop, 0},
    /*--- 15 ---*/	{Nop, 0},
    /*--- 16 ---*/	{Nop, 0},
    /*--- 17 ---*/	{Nop, 0},
    /*--- 18 ---*/	{Nop, 0},
    /*--- 19 ---*/	{State_19, D3_T308}
};

/*---------------------------------------------------------------------------*\
    Setzen eines Ebebe 3 Timers pro plci und Ebene
    ACHTUNG: der ZÑhler fÅr Wiederholungen  wird mi·braucht, um den
	     entsprechenden PLCI zu erkennen !!!
\*---------------------------------------------------------------------------*/
void D3_SETTIMER(int State) {
    D3_SetTimer(ChC_IsDChan0, D3_Timer(State), 1, (BYTE) D3Data.plci,  State);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_STOPTIMER(PLCI plci) {
    if (plci != NO_PLCI)
	D3_SetTimer(ChC_IsDChan0, 0, 0, (BYTE) plci, 0);
}

/*---------------------------------------------------------------------------*\
 *
 * void ChangeState (int NewState)
 *
 *	Die einzige legale Mîglichkeit, einen ZustandsÅbergang in der
 *	Statusmaschine zu erreichen
 *
 *  Aktionen (siehe Spezifikation D3-Protokoll, HJO):
 *	1) Bei Bedarf eine Disconnect-Indication fÅr den Benutzer (CAPI) zu
 *	   erzeugen
 *	2) neuen gÅltigen Timer starten
 *	3) die Prolog-Funktion des neuen States aufzurufen
 *	4) die Status-Variable zu setzen
\*---------------------------------------------------------------------------*/
static void NEXT(int NewState, BYTE Cause) {

    /*----- nur zur Sicherheit, sollte	nicht vorkommen! -----*/
    if (D3Data.plci == NO_PLCI) return;

    if (NewState != D3_State) {

        /*----- 1) Bei Bedarf Disconnect-Indication -----*/
        if (NewState == -1) NewState = 0;
	if (NewState == 0) {
	    D3_INFO *pD3Info;
	    pD3Info = AllocD3Info();
	    if (pD3Info) {
		pD3Info->ReleaseReason = D3_ReleaseReason;
		pD3Info->ReleaseCause = D3_ReleaseCause;
	    }
	    CAPI_DEnqueue32(NL_RELEASE_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
	}

	/*----- 2) neuen gÅltigen Timer starten -----*/
	D3_SETTIMER(NewState);

	/*----- 3) neuen Zustand setzen -----*/
	D3_State = NewState;

	/*----- 4) Prolog der (neuen) Statusmaschine ausfÅhren -----*/
        D3_Prolog (Cause);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleUnknownCallReference (void) {

    PLCI    plci;

    switch (D3_MsgData.MessageTyp) {
    case D3_MSG_REL_ACK:
            return IGNORE_FRAME;

    case D3_MSG_SETUP:
            if (D3_MsgData.CallReference & D3_DIRECTION) {
                return IGNORE_FRAME;
            } else {
                MapSI2BC (W_SIN_Service (D3_MsgData.SIN), W_SIN_ServiceAdd (D3_MsgData.SIN), D3_MsgDataCAPIINFO.BC, D3_MsgDataCAPIINFO.LLC, D3_MsgDataCAPIINFO.HLC);
                return HANDLE_FRAME;
            }
            break;

    case D3_MSG_REL:
            plci = D3_CRAlloc(D3_MsgData.CallReference);
            if (plci == NO_PLCI) break;
            D3_Send_RelAck (D3_InvalidCR);
            D3_CRFree();
            return IGNORE_FRAME;
    }

    plci = D3_CRAlloc (D3_MsgData.CallReference);
    if (plci != NO_PLCI) NEXT (19, D3_InvalidCR);
    return IGNORE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleNewCR (void) {

    PLCI        plci;
    _cdword     CIPmask;
    BYTE	SI, EAZ;

    if (D3_MsgData.MessageTyp != D3_MSG_SETUP) return IGNORE_FRAME;

    /*----- check Service Indicator -----*/
    SI = W_SIN_Service (D3_MsgData.SIN);

    if (SI == 0)  return IGNORE_FRAME;
    if (SI == 16) SI = 0;		/*----- Bildtelefon -----*/
    if (SI > 15)  return IGNORE_FRAME;

    MapSI2BC (W_SIN_Service (D3_MsgData.SIN), W_SIN_ServiceAdd (D3_MsgData.SIN), D3_MsgDataCAPIINFO.BC, D3_MsgDataCAPIINFO.LLC, D3_MsgDataCAPIINFO.HLC);
    if (Message2CIP(D3_MsgDataCAPIINFO.BC, D3_MsgDataCAPIINFO.HLC, D3_CIPmask, &CIPmask) < 0) {
        return IGNORE_FRAME;
    }

    /*----- check EAZ -----*/
    if (W_LEN(D3_MsgData.DAD) == 0) {
	EAZ = 0;
    } else {
	EAZ = W_DAD_Info (D3_MsgData.DAD) [W_LEN(D3_MsgData.DAD) - 2];
	if (!isdigit(EAZ)) return IGNORE_FRAME;
	EAZ -= '0';
    }

    plci = D3_CRAlloc (D3_MsgData.CallReference);
    if (plci == NO_PLCI) return IGNORE_FRAME;

    return HANDLE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION ScanMsg (void) {

    PLCI    plci;
    USHORT  dummy;
    int     ScanResult;

    ScanResult = D3_MsgScan(DDATA_GetBlock(D3_Param), DDATA_GetActLength(D3_Param, &dummy));
    if (ScanResult == D3_MSG_IGNORE) {
        return IGNORE_FRAME;
    }

    plci = D3_CRGet(D3_MsgData.CallReference);
    if (plci == NO_PLCI) {
        if (HandleUnknownCallReference() == IGNORE_FRAME)
            return IGNORE_FRAME;
    }

    /*----- D3-Msg has known PLCI or is SETUP -----*/

    if (ScanResult == D3_MSG_OK) {
        return (plci == NO_PLCI) ? HandleNewCR(): HANDLE_FRAME;
    }

    if (plci == NO_PLCI) {
        /*----- SETUP only (!) -----*/
        plci = D3_CRAlloc(D3_MsgData.CallReference);
	if (plci == NO_PLCI) return IGNORE_FRAME;
    }

    D3_SetTransAction(plci);

    switch (ScanResult) {
    case D3_MSG_MSGTYP:
	NEXT (19, D3_ProtocolError);
        return IGNORE_FRAME;

    case D3_MSG_MANDATMISSING:
    case D3_MSG_MANDATCODING:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_REL:
                return HANDLE_FRAME;
        default:
		NEXT (19, D3_MandatoryMissing);
                return IGNORE_FRAME;
        }
        break;

    default:
        return IGNORE_FRAME;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleDataIndication (D3_INFO **pD3Info) {

    PLCI plci;

    if (ScanMsg() == IGNORE_FRAME) return IGNORE_FRAME;

    plci = D3_CRGet(D3_MsgData.CallReference);
    D3_SetTransAction(plci);

    MapInfos ();

    *pD3Info = AllocD3Info();

    return HANDLE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleGlobalConditions (void) {

    if (D3_State < 19) {
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_DISC:
                if (D3_State > 10) break;
        case D3_MSG_REL_ACK:
		NEXT (19,0);
                return IGNORE_FRAME;
        case D3_MSG_REL:
                D3_Send_RelAck (0);
		NEXT (0,0);
                return IGNORE_FRAME;
        }
    }
    return HANDLE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_Handler(void) {

    PLCI    plci;
    int32   P1;
    int32   P2;

    D3_Msg.Msg = D3_Dequeue32(&P1, &P2, NULL);
    D3_Param = (USHORT) P1;
    D3_Param2 = (USHORT) P2;

#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   else
    D3_ChanId = (int) 0x80;
    D3_Interface = (int) ChM_GetChannelNr(D3_ChanId);
#   endif

#ifdef DEBUG
{ char s[80];
sprintf (s, "\nD3[%d:%d]: %s(%d) ", D3_D2Status, D3_State, MSGTYPE(D3_Msg.Msg), D3_Param);
CA_PUTS(s);
}
#endif

    switch (D3_D2Status) {
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
        case D2_DISCONNECTED:
            switch (D3_Msg.Msg) {
		case NL_ESTABLISH_REQ:
                case DL_UNIT_DATA_IND:
                    D3_LocalEnqueue32(D3_Msg.Msg, D3_Param, D3_Param2, ChC_IsDChan0);
		    D2_Enqueue32(DL_ESTABLISH_REQ, 10, 0, ChC_IsDChan0);
                    D3_D2Status = D2_INCONNECT;
                    break;
                case DL_ESTABLISH_IND:
#		    if defined(T1)
                    CM_Switch_Led(TRUE, E2_LED);
#		    endif
                    D3_D2Status = D2_CONNECTED;
		    ActivateLocalQueue();
                    break;
                case NL_DEACTIVATE_REQ:
                    D3_SetTransAction(D3_Param);
                    D3_CRFree();
                    break;
                case TIMER_IND:
		    D3_STOPTIMER(TimerGetParam(D3_Param));
		    break;
#		if !defined(NDEBUG)
		default:
		    CA_PRINTF ("D3_Handler (D2 disconnected): %s ignored\n",
			      MSGTYPE(D3_Msg.Msg));
		    break;
#		endif
            }
            break;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
        case D2_INCONNECT:
            switch (D3_Msg.Msg) {
		case NL_ESTABLISH_REQ:
                case DL_UNIT_DATA_IND:
		case NL_DEACTIVATE_REQ:
                case NL_RELEASE_REQ:
                    D3_LocalEnqueue32(D3_Msg.Msg, D3_Param, D3_Param2, ChC_IsDChan0);
                    break;
                case DL_ESTABLISH_IND:
#		    if defined(T1)
                    CM_Switch_Led(TRUE, E2_LED);
#		    endif
                    D3_D2Status = D2_CONNECTED;
		    ActivateLocalQueue();
		    break;
                case DL_RELEASE_IND:
		    CancelLocalQueue(0x3300 | D3_Param2);
#		    if defined(T1)
                    CM_Switch_Led(FALSE, E2_LED);
#		    endif
                    D3_D2Status = D2_DISCONNECTED;
                    break;
                case TIMER_IND:
		    D3_STOPTIMER(TimerGetParam(D3_Param));
		    break;
#		if !defined(NDEBUG)
		default:
		    CA_PRINTF ("D3_Handler (D2 inconnect): %s ignored\n",
			      MSGTYPE(D3_Msg.Msg));
		    break;
#		endif
            }
            break;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
        case D2_INDISCONNECT:
            switch (D3_Msg.Msg) {
                case NL_ESTABLISH_REQ:
                case DL_UNIT_DATA_IND:
                    D3_LocalEnqueue32(D3_Msg.Msg, D3_Param, D3_Param2, ChC_IsDChan0);
                    break;
                case DL_RELEASE_IND:
#		    if defined(T1)
                    CM_Switch_Led(FALSE, E2_LED);
#		    endif
                    D3_D2Status = D2_DISCONNECTED;
		    ActivateLocalQueue();
                    break;
                case DL_ESTABLISH_IND:
#		    if defined(T1)
                    CM_Switch_Led(TRUE, E2_LED);
#		    endif
                    D3_D2Status = D2_CONNECTED;
		    ActivateLocalQueue();
                    break;
		case NL_DEACTIVATE_REQ:
                    D3_SetTransAction(D3_Param);
                    D3_CRFree();
                    break;
                case DL_DATA_IND:
                    D3_FrameOK(DL_DATA_IND, D3_Param, D3_Param2);
                    break;
                case TIMER_IND:
		    D3_STOPTIMER(TimerGetParam(D3_Param));
                    break;
#		if !defined(NDEBUG)
		default:
		    CA_PRINTF ("D3_Handler (D2 indisconnect): %s ignored\n",
			      MSGTYPE(D3_Msg.Msg));
		    break;
#		endif
            }
            break;

/*---------------------------------------------------------------------------*\
 * Ebene 2 D-Kanal ist aufgebaut
\*---------------------------------------------------------------------------*/
        case D2_CONNECTED:
            switch (D3_Msg.Msg) {
#		if !defined(NDEBUG)
		default:
		    CA_PRINTF ("D3_Handler: %s ignored\n", MSGTYPE(D3_Msg.Msg));
		    break;
#		endif
                case TIMER_IND:
                    plci = TimerGetParam(D3_Param);
                    if (plci != NO_PLCI) {
                        if (D3_Param2 == 0) {
			    if (D3_CheckReleaseD2()) {
				D2_Enqueue32(DL_RELEASE_REQ, 0, 0, ChC_IsDChan0);
#				if defined(T1)
                                CM_Switch_Led(FALSE, E2_LED);
#				endif
				D3_D2Status = D2_INDISCONNECT;
			    }
			    D3_STOPTIMER(plci);
                            break;
                        }
                        D3_SetTransAction(plci);
			if (D3_PLCIInUseByD3 && (D3_Param2 == (USHORT) D3_State)) {
                            (*D3_Protocoll(D3_State)) ();
                        }
                        else {
			    D3_STOPTIMER(plci);
                        }
                    }
                    break;

                case DL_RELEASE_IND:
#		    if defined(T1)
                    CM_Switch_Led(FALSE, E2_LED);
#		    endif
                    D3_D2Status = D2_DISCONNECTED;
		    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
			D3_SetTransAction(plci);
			if (D3_PLCIInUseByD3) {
                            D3_SetErrorLayer(0x3300 | D3_Param2);
			    NEXT (0,0);
                        }
                    }
                    break;

                case DL_RESET_IND:
		    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
			D3_SetTransAction(plci);
			if (D3_PLCIInUseByD3) {
                	    (*D3_Protocoll(D3_State)) ();
                        }
                    }
                    break;

    		case DL_ESTABLISH_IND:
		    /* Reestablish happened, DL_RESET_IND already handled. */
		    break;

                case NL_ESTABLISH_REQ:
                case NL_ACTIVATE_RESP:
                case NL_INFO_REQ:
                case NL_ALERT_REQ:
                    assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
                    pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		    assert (pD3_CAPIParam != NULL);
#                   if defined(TR6)
                    if (D3_Msg.Msg == NL_ESTABLISH_REQ) {
                        memcpy (D3_ConnectedPN, D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.ConnectedPartyNumber[0]+1);
                    }
#                   endif
		    D3_SetTransAction(D3_Param);
		    if (D3_PLCIInUseByD3) {
                        (*D3_Protocoll(D3_State)) ();
                    }
		    FreeCAPIParams();
                    break;

                case NL_RELEASE_REQ:
                    assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
                    pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		    assert (pD3_CAPIParam != NULL);
		    D3_SetTransAction (D3_Param);
		    if (D3_PLCIInUseByD3) {
			if (D3_State > 0 && D3_State <= 10) {
			    if (D3_CAPIParam.RejCause == rj_IgnoreCall) {
				NEXT (19, D3_IncompatibleDestination);
                                FreeCAPIParams();
				break;
			    }
			    if (D3_State == 6) {
				D3_Send_Alert();
				NEXT (7,0);
			    }
			    switch (D3_CAPIParam.RejCause) {
			    default:
			    case rj_NormalCallClearing:
				NEXT (11, D3_NormalCallClearung);
				break;
			    case rj_UserBusy:
				NEXT (11, D3_ChannelBusy);
				break;
			    case rj_ChannelNotAvailable:
				NEXT (11, D3_NoChannelAvail);
				break;
			    case rj_FacilityRejected:
				NEXT (11, D3_FacilityRejected);
				break;
			    case rj_ChannelUnacceptable:
				NEXT (11, D3_ChannelUnacceptable);
				break;
			    case rj_IncompatibleDestination:
				NEXT (11, D3_IncompatibleDestination);
				break;
			    case rj_DestinationOutOfOrder:
				NEXT (11, D3_DestinationOutOfOrder);
				break;
			    }
			}
                    }
		    FreeCAPIParams();
                    break;

		case NL_DEACTIVATE_REQ:
		    D3_SetTransAction(D3_Param);
		    if (D3_PLCIInUseByD3) {
			if (D3_State > 0) {
			    NEXT (19,0);
			    /*----- bringt PABXs zum Absturz: -----*/
			    /*----- D3_Send_RelAck(D3_NormalCallClearung); -----*/
			    /*----- D3_CRFree(); -----*/
                        }
                    }
                    break;

                case DL_DATA_IND:
                    /*----- erst Message an D2 wg. Freigabe, dann -----*/
                    /*----- ev. DATA_REQ -----*/
                    D3_FrameOK(DL_DATA_IND, D3_Param, D3_Param2);
                    /*----- kein break -----*/
                case DL_UNIT_DATA_IND: {
                    D3_INFO *pD3Info;

                    if (HandleDataIndication(&pD3Info) == HANDLE_FRAME) {
                        CAPI_DEnqueue32(NL_INFO_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
                        if (HandleGlobalConditions() == HANDLE_FRAME) {
                            if (W_LEN(D3_MsgData.CHI) == 0) {
				/*----- Channel mu· nicht geprÅft werden -----*/
#				if defined(T1)
				if (D3_MsgData.MessageTyp == D3_MSG_FAC)
				{
				    D3_Send_FacRej(W_NSF_FacCode(D3_MsgData.NSF), W_NSF_Service(D3_MsgData.NSF));
				}
				else
#				endif
				{
				    (*D3_Protocoll(D3_State)) ();
				}
                            }
			    else
				switch (D3_BAlloc (W_CHI_Channel(D3_MsgData.CHI),
						   W_CHI_Forced(D3_MsgData.CHI)
						  )
				       )
				{
                                case 0:
                                    (*D3_Protocoll(D3_State)) ();
                                    break;
                                default:
                                case - 1:   /*----- B-Kanal wird benutzt !? -----*/
                                case - 2:   /*----- kein freier B-Kanal !   -----*/
				    NEXT (19, D3_ChannelBusy);
                                    break;
                                case - 3:   /*----- kein freier B-Kanal !   -----*/
				    NEXT (19, D3_ChannelUnacceptable);
                                    break;
                                }
                        }
                    }
                    if (D3_Msg.Msg == DL_UNIT_DATA_IND)
                        D3_FrameOK(DL_UNIT_DATA_IND, D3_Param, D3_Param2);
                    break;      /*----- DL_DATA_IND -----*/
                }
            }  	/*----- switch(D3_Msg.Msg) -----*/
    }  	/*----- switch (D3_Msg.Msg) -----*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_Prolog(BYTE Cause) {
    D3_INFO *pD3Info;

    switch (D3_State) {
    case 0:
        D3_CRFree();
        break;
    case 10:
        D3_BOpen(FALSE);
        pD3Info = AllocD3Info();
        CAPI_DEnqueue32(NL_ESTABLISH_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
        break;
    case 11:
        D3_Send_Disc(Cause);
        break;
    case 19:
        D3_BClose();
        D3_Send_Rel (Cause);
        D3_ReleaseRepitition = 0;
        break;
    default:
        break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_0(void) {
    D3_INFO *pD3Info;

    switch (D3_Msg.Msg) {
    case NL_ESTABLISH_REQ:
        D3_Send_Setup();
	NEXT (1,0);
        return;
    case DL_UNIT_DATA_IND:
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_SETUP:
#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   endif
	    if (P2P[0]) D3_Send_SetupAck (); /*-- z.Z. nur Controller 0 ---*/
	    D3_PLCIInUseByAppl = TRUE;
            pD3Info = AllocD3Info();
            CAPI_DEnqueue32(NL_ACTIVATE_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
	    NEXT (6,0);
            return;
        default:
            NEXT (19, 0);
            return;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_1(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer (D3_REASON_LAYER3);
	NEXT(11,D3_TimerExpired);
        return;
    case DL_DATA_IND:
    case DL_UNIT_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_SETUP_ACK:
	    NEXT (2,0);
            return;
        case D3_MSG_CALL_SENT:
	    NEXT (3,0);
            return;
        }
        break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_2(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        D3_SETTIMER(2);
        return;
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_RESET_IND:
        D3_SetErrorLayer(D3_REASON_LAYER2);
        NEXT (11, D3_ProtocolError);
        return;
    case DL_DATA_IND:
    case DL_UNIT_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CALL_SENT:
	    NEXT (3,0);
            return;
        case D3_MSG_ALERT:
	    NEXT (4,0);
            return;
        case D3_MSG_CONN:
	    D3_Send_ConnAck();
	    NEXT (10,0);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_3(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
    case DL_UNIT_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_ALERT:
	    NEXT (4,0);
            return;
        case D3_MSG_CONN:
	    D3_Send_ConnAck();
	    NEXT (10,0);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_4(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
    case DL_UNIT_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CONN:
	    D3_Send_ConnAck();
	    NEXT (10,0);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_6(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case NL_ALERT_REQ:
        D3_Send_Alert();
	NEXT (7,0);
        return;
    case NL_ACTIVATE_RESP:
        D3_Send_Conn();
	NEXT (8,0);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_INFO:
            D3_SETTIMER(6);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_7(void) {
    switch (D3_Msg.Msg) {
    case NL_ACTIVATE_RESP:
        D3_Send_Conn();
	NEXT (8,0);
        return;
    case DL_RESET_IND:
        D3_SetErrorLayer(D3_REASON_LAYER2);
        NEXT (11, D3_ProtocolError);
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_8(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
    case DL_UNIT_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CONN_ACK:
	    NEXT (10,0);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_10(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        /*----- D3_Send_UserInformation(); -----*/
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_11(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (19, D3_TimerExpired);
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_19(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        if (D3_ReleaseRepitition++ > 0) {
            D3_SetErrorLayer(D3_REASON_LAYER3);
	    NEXT (0,0);
        }
        else {
            D3_SETTIMER(19);
            D3_Send_Rel(D3_TimerExpired);
        }
        return;
    case DL_UNIT_DATA_IND:
    case DL_DATA_IND:
	switch (D3_MsgData.MessageTyp) {
	case D3_MSG_REL_ACK:
	case D3_MSG_REL:
	    NEXT(0,0);
	    return;
	}
        return;
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define NO          300

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_ProtocolInit() {
    /*--- Patchvalues z.Z. nur Controller 0 ---*/
    if (!D2_ON[0]) D3_STATE[0].TimerValue = 10;
    D3_STATE[1].TimerValue = D3_T303;
    D3_STATE[2].TimerValue = D3_T304;
    D3_STATE[3].TimerValue = D3_T310;
    D3_STATE[4].TimerValue = NO;
    D3_STATE[6].TimerValue = P2P[0] ? 15 : 0; 
    D3_STATE[8].TimerValue = D3_T313;
    D3_STATE[11].TimerValue = D3_T305;
    D3_STATE[19].TimerValue = D3_T308;
    D3_ScanInit();
}
#undef NO

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
