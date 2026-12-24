/*---------------------------------------------------------------------------*\
 * Modul : d2_links.cpp created at Sun 23-Jun-1996 17:23:34 by Diego
 *
 * $Id: d2_links.c 1.24 2006/02/16 18:00:15Z strevisany Exp $
 *
 * $Log: d2_links.c $
 * Revision 1.24  2006/02/16 18:00:15Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.23  2005/03/02 14:14:36Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.22  2005/03/02 13:50:22Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.21  2005/02/14 13:38:40Z  MPlein
 * -MP: Messagekodierung mit Etsi-Namen
 * Revision 1.20  2005/02/09 14:18:51Z  MPlein
 * -KL/MP: Messages und Info-Elemente nach Etsi benannt
 * Revision 1.19  2001/11/26 14:09:36Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.18  2001/01/23 10:18:09Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.17  2000/07/10 14:22:46Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.16  1999/09/14 07:56:32Z  MPommerenke
 * - MaPom: Patch Values auf neue Methode
 * Revision 1.15  1999/09/10 14:11:57Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.14  1999/05/04 13:20:01  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.13  1999/03/02 13:02:08  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.12  1999/01/26 12:55:51  DFriedel
 * - Diego/MP: assert korrigiert (raus)
 * Revision 1.11  1999/01/22 15:10:44  HJOrtmann
 * - HJO/MP: SPID Aushandlung und RessourceHandling
 * Revision 1.10  1998/11/11 16:14:09  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.9  1998/04/20 12:07:02  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.8  1997/04/24 09:42:16  HJORTMANN
 * - HJO: Testausgaben Åber DEBUG
 * Revision 1.7  1997/02/04 14:19:33  DFRIEDEL
 * - Diego: Keine parallele Nutzung von D3-Timern mehr. Jetzt wird ein extra
 *          Timer, der der D2 zugeordnet ist, eingesetzt.
 *          Serialisierung der Spid-Managment Aktionen: Es lÑuft zu einem
 *          Zeitpunkt nur eine Spid Registrierung.
 *          Abfangen von 5ESS Managment Frames, so da· diese nicht die D3
 *          verwirren
 * Revision 1.6  1996/10/21 12:58:46  DFRIEDEL
 * - Diego: kein wiederholtes Setzen einer erfolgreich registrierten SPID
 *          mehr mîglich
 *          DL_ESTABLISH_CONF in DL_ESTABLISH_IND umgesetzt
 * Revision 1.5  1996/10/04 10:57:03  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.4  1996/10/01 16:03:24  DFRIEDEL
 * - Diego: Korrektur Mapping CR<->D2Link
 * Revision 1.3  1996/09/09 15:09:15  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.2  1996/08/23 17:48:53  DFRIEDEL
 * - Diego: CPP->C
 * Revision 1.1  1996/08/23 17:47:59  DFRIEDEL
 * Initial revision
 * Revision 1.4  1996/08/13 16:06:21  DFRIEDEL
 * - Diego: unmîgliche/mîgliche RÅckgabewerte erweitert
 * Revision 1.3  1996/08/01 18:15:35  DFRIEDEL
 * - Diego: Registrierung der SPID zeitÅberwacht - es werden D3 Timer
 *          fÅr plci 0/1 benutzt, da D3 noch nicht aktiv
 * Revision 1.2  1996/07/26 22:45:10  DFRIEDEL
 * - Diego: EinfÅhrung SPID-Managment-Funktionen fÅr USA
 * Revision 1.1  1996/07/25 22:26:54  DFRIEDEL
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "basetype.h"

#if !defined(__linux__)
#include <stddef.h>
#endif/*--- #else ---*//*--- #if !defined(__linux__) ---*/
#include "queues.h"
#include "ddata.h"
#include "patch.h"
#include "channel.h"
#include "b2_queue.h"
#include "messages.h"
#include "b2.h"
#include "manu.h"
#include "mytimer.h"

#include "dconsts.h"
#include "d2_multi.h"
#include "d2_links.h"
#include "d3_etsi.h"

/*---------------------------------------------------------------------------*\
 * In diesen Messages vorkommende W-Elemente, Kodierung lt. ETS 300102-1
 * DEFINED BY NI1/5ESS
\*---------------------------------------------------------------------------*/
#define _W_INFO                 0x32
#define _W_SPID                 0x3A
#define _W_EID                  0x3B
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MAX_D2_LINKS        (2 * D_MAXCHANNEL)
#define MAX_CR_PER_LINK     MAX_PLCI
#define D3_DESTINATION      0x80
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _D2linkState {
    Down,                   /*----- keine E1 -----*/
    Connecting,             /*----- im Aufbau -----*/
    Disconnecting,          /*----- im Abbau -----*/
    Connected,              /*----- D2 aufgebaut -----*/
    USIDRequested,          /*----- SPID Zuweisung lÑuft -----*/
    USIDAssigned,           /*----- SPID zugewiesen -----*/
    USIDNotSupported        /*----- SPID Zuweisung nicht erfolgreich -----*/
                            /*----- oder SPID nicht konfiguriert -----*/
} D2linkState;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _D2link {
    ChT_Channel     ChanId;
    D2linkState     State;
    const char     *DN;
    const char     *SPID;
    BYTE            USID;
    BYTE            TID;
    BYTE            CRFreedByD3[MAX_CR_PER_LINK];
    BYTE            CR[MAX_CR_PER_LINK];
} D2link;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _FrameAction {
    FrameNotHandled,
    FrameHandled,
    ChannelEstablished
} FrameAction;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned    NoOfD2links;
static unsigned    MapCRtoD2link (BYTE CR, ChT_Channel *ChanId);
static unsigned    AllocateD2link (BYTE CR, ChT_Channel *ChanId);
static unsigned    AllocateD2linkForChan (BYTE CR, ChT_Channel ChanId);
static unsigned    DeallocateD2link (BYTE CR);
static unsigned    IndicateEstablishedState (USHORT *Message, USHORT *Param);
static unsigned    MapChan2Index (ChT_Channel ChanId);
static unsigned    IsThisEndPoint
                   ( BYTE Interpreter, BYTE USID, BYTE TID,
                     ChT_Channel *ChanId
                   );
static unsigned    IsThisDN
                   (unsigned len, const BYTE *DAD, ChT_Channel *ChanId);
static void        GetIE
                   ( const BYTE *Msg, unsigned MsgLen, BYTE WElem,
                     const BYTE **IE, unsigned *IELen
                   );
static void        SendSPID (unsigned j, const char *curSPID);
static FrameAction HandleDummyCallReference (BYTE *Msg, unsigned j);
static FrameAction HandleCallReference (BYTE *Msg, unsigned j);
static FrameAction HandleIncomingSetup
                   (BYTE *Msg, USHORT MsgLen, ChT_Channel *NewCH);
static ChT_Channel MapD3FrameToD2link
                   (BYTE *Message, USHORT MsgLen, BYTE CR);
static void        RegisterSPID (ChT_Channel ChanId);
static unsigned    SpidRegistrationInProgress (void);

/* #define DEBUG */
#   if defined (DEBUG)
#include "debug.h"
static void        ShowCRTable (void);
#   endif

static D2link      I[MAX_D2_LINKS];
static unsigned    GlobalD2Connected;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define NOTHING_DONE_SO_FAR     2
#define HANDLED_BY_D2_LINK      1
#define TO_BE_HANDLED_BY_D3     0
#define SPID_TIMEOUT            6
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if D_MAXCHANNEL > 1
#error "kein Multi D2 wenn D_MAXCHANNEL > 1"
#endif

#define     dn1    GET_PATCH_VALUE(0, PATCH_DN_INDEX)
#define     spid   GET_PATCH_VALUE(0, PATCH_SPID_INDEX)
#define     dn2    GET_PATCH_VALUE(0, PATCH_DN2_INDEX)
#define     spid2  GET_PATCH_VALUE(0, PATCH_SPID2_INDEX)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void StartTimer (unsigned i) {

    TIMER_Set (T_D_SPID, SPID_TIMEOUT, 1, i);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void StopTimer (void) {

    TIMER_Reset (T_D_SPID, 0);
}

/*---------------------------------------------------------------------------*\
 * Restart-FÑhigkeit beachten. Ggf. in <B2Co_ResetAllRessourcen> Code fÅr
 * Deinitialisierung hinzufÅgen
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_Init (void)
{
    unsigned j, i;

    for (j = 0; j < MAX_D2_LINKS; j++) {
        I[j].ChanId         = (ChT_Channel)ChM_CreateChanId(ChC_DChanId, j);
        I[j].State          = Down;
        I[j].DN             = "";
        I[j].SPID           = "";
        for (i = 0; i < MAX_CR_PER_LINK; i++) {
            I[j].CRFreedByD3[i] = FALSE;
            I[j].CR[i] = 0xff;
        }
    }
    GlobalD2Connected = 0;
    NoOfD2links = 0;

    if (spid[0] != '\0' && dn1[0] != '\0') {
        I[0].SPID = spid;
        I[0].DN   = dn1;
#       if defined (DEBUG)
        CA_PRINTF ("D2links: DN1: %s, SPID1: %s", I[0].DN, I[0].SPID);
#       endif
        NoOfD2links++;
    }

    if (spid2[0] != '\0' && dn2[0] != '\0') {
        I[1].SPID = spid2;
        I[1].DN   = dn2;
#       if defined (DEBUG)
        CA_PRINTF ("D2links: DN2: %s, SPID2: %s", I[1].DN, I[1].SPID);
#       endif
        NoOfD2links++;
    }
    if (!NoOfD2links) NoOfD2links = 1;

#   if defined (DEBUG)
    CA_PRINTF ("D2links: %d number of D2 links", NoOfD2links);
#   endif

    return NoOfD2links;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_SpidQueryStatus (unsigned index) {

    if (index < NoOfD2links) {
        switch (I[index].State) {
        case Down:
                return SpidStateNoLayer1;
        case Connected:
                return SpidStateNotRegistered;
        case Connecting:
        case Disconnecting:
        case USIDRequested:
                return SpidStateInProcess;
        case USIDAssigned:
                return SpidStateRegistered;
        case USIDNotSupported:
                return SpidStateRegisterFailed;
        }
    } else {
        return SpidStateInvalidChannel;
    }
    return SpidNotSupported;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_SpidChange
         ( unsigned          index,
           const char        *DN,
           const char        *SPID
         )
{
    if (index < NoOfD2links) {
        ChT_Channel Ch = (ChT_Channel)ChM_CreateChanId(ChC_DChanId, index);
        char *lDN, *lSPID;

        /*----- index kann nur 0,1 sein -----*/
        if (index == 0) {
            lSPID = spid;
            lDN = dn1;
        }
        if (index == 1) {
            lSPID = spid2;
            lDN = dn2;
        }

        /*----- Setzen der SPID -----*/
        if ((strcmp (lSPID, SPID) == 0) && (strcmp (lDN, DN) == 0)) {
            if (I[index].State == USIDAssigned) {
                /*----- hier machen wir nichts weiter -----*/
                return SpidStateRegistered;
            }
        }
        strcpy (lDN, DN);
        strcpy (lSPID, SPID);

        switch (I[index].State) {
        case Down:
                D2_Enqueue32(DL_ESTABLISH_REQ, 10, 0, Ch);
                return SpidStateRegisterInitiated;

        case Connecting:
        case Disconnecting:
                return SpidStateInProcess;

        case Connected:
        case USIDRequested:
        case USIDAssigned:
        case USIDNotSupported:
                RegisterSPID (Ch);
                return SpidStateRegisterInitiated;
        }
    } else {
        return SpidStateInvalidChannel;
    }
    return SpidNotSupported;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void TriggerOutstandingSpidRegistrations (void) {
    unsigned i;

    for (i = 0; i < NoOfD2links; i++) {
        if (I[i].State == Connected) {
#           if defined (DEBUG)
            CA_PRINTF ("D2link: register other SPID");
#           endif
            if (!SpidRegistrationInProgress ()) RegisterSPID (I[i].ChanId);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_TimerInd (USHORT Message, USHORT Param) {

    unsigned j;

    assert (Message == TIMER_IND);

    /*----- auf jeden Fall stoppen -----*/
    StopTimer ();

    /*----- im Rep-Parameter steht der index des Kanals -----*/
    j = TimerGetParam (Param);

#   if defined (DEBUG)
    CA_PRINTF ("D2links: Timer Ind for Chan %d", j);
#   endif

    if (I[j].State == USIDRequested) {
#       if defined (DEBUG)
        CA_PRINTF ("D2links: Timer Ind failed for Spid on Chan %d", j);
#       endif

        /*----- wir warten auf diesen Timer -----*/
        I[j].State = USIDNotSupported;
        SpidNotifyResult (j, SpidStateRegisterFailed);

        /*----- ggf. andere SPID registrieren -----*/
        TriggerOutstandingSpidRegistrations ();

        /*----- evntl. EstablishInd -----*/
        if ( IndicateEstablishedState(&Message, &Param)
             == TO_BE_HANDLED_BY_D3
           )
        {
            D3_Enqueue32 (Message, (int32)Param, 0, 0);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (DEBUG)
static void ShowCRTable (void) {

    unsigned j, i;

    CA_PRINTF ("D2link: ShowCRTable: ");
    for (j = 0; j < NoOfD2links; j++) {
        CA_PRINTF ("Chan: %x: ", I[j].ChanId);
        for (i = 0; i < MAX_CR_PER_LINK; i++) {
            CA_PRINTF ("%x(%d) ", I[j].CR[i], I[j].CRFreedByD3[i]);
        }
    }
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned MapCRtoD2link (BYTE CR, ChT_Channel *ChanId) {

    unsigned i, j;

    for (j = 0; j < NoOfD2links; j++) {
        for (i = 0; i < MAX_CR_PER_LINK; i++) {
            if (I[j].CR[i] == CR) {
                *ChanId = I[j].ChanId;
#               if defined (DEBUG)
                CA_PRINTF ("D2link: MapCRtoD2 (%x) -> %d,%x", CR, i, *ChanId);
#               endif
                return 1;
            }
        }
    }
#   if defined (DEBUG)
    CA_PRINTF ("MapCRtoD2 (%x) -> failed go 0", CR);
#   endif
    *ChanId = ChC_IsDChan0;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned AllocateD2linkForChan (BYTE CR, ChT_Channel ChanId) {

    unsigned i, j;

    j = MapChan2Index (ChanId);
    for (i = 0; i < MAX_CR_PER_LINK; i++) {
        if (I[j].CR[i] == 0xff) {
            I[j].CR[i] = CR;
#           if defined (DEBUG)
            CA_PRINTF( "D2link: allocate fixed D2 link (%x) -> %x,%d",
                       CR, ChanId, i
                     );
#           endif
            return 1;
        }
    }

    /*----- alle belegt jetzt die bei D3 nicht mehr bekannten -----*/
    for (i = 0; i < MAX_CR_PER_LINK; i++) {
        if (I[j].CRFreedByD3[i]) {
            I[j].CRFreedByD3[i] = FALSE;
            I[j].CR[i] = CR;
#           if defined (DEBUG)
            CA_PRINTF( "D2link:allocate D3-freed fixed D2 link (%x) -> %x,%d",
                       CR, ChanId, i
                     );
#           endif
            return 1;
        }
    }

#   if defined (DEBUG)
    CA_PRINTF ("D2link: allocate fixed D2 link failed for %x", CR);
#   endif
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned AllocateD2link (BYTE CR, ChT_Channel *ChanId) {

    unsigned i, j;

    for (i = 0; i < MAX_CR_PER_LINK; i++) {
        for (j = 0; j < NoOfD2links; j++) {
            if (I[j].CR[i] == 0xff) {
                *ChanId = I[j].ChanId;
                I[j].CR[i] = CR;
#               if defined (DEBUG)
                CA_PRINTF( "D2link: allocate D2 link %d (%x) -> %x", i, CR,
                           *ChanId
                         );
#               endif
                return 1;
            }
        }
    }

    /*----- alle belegt jetzt die bei D3 nicht mehr bekannten -----*/
    for (i = 0; i < MAX_CR_PER_LINK; i++) {
        for (j = 0; j < NoOfD2links; j++) {
            if (I[j].CRFreedByD3[i]) {
                I[j].CRFreedByD3[i] = FALSE;
                *ChanId = I[j].ChanId;
                I[j].CR[i] = CR;
#               if defined (DEBUG)
                CA_PRINTF ("D2link: allocate D3-freed D2 link %d (%x) -> %x", i, CR, *ChanId);
#               endif
                return 1;
            }
        }
    }

#   if defined (DEBUG)
    CA_PRINTF ("D2link: allocate D2 link failed for %x", CR);
#   endif
    *ChanId = ChC_IsDChan0;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned DeallocateD2link (BYTE CR) {

    unsigned i, j;

#   if defined (DEBUG)
    ShowCRTable ();
#   endif

    for (j = 0; j < NoOfD2links; j++) {
        for (i = 0; i < MAX_CR_PER_LINK; i++) {
            if (I[j].CR[i] == CR) {
                I[j].CR[i]          = 0xff;
                I[j].CRFreedByD3[i] = FALSE;

#               if defined (DEBUG)
                CA_PRINTF ("D2link: deallocate D2 link for %x", CR);
#               endif

                return 1;
            }
        }
    }
#   if defined (DEBUG)
    CA_PRINTF ("D2link: deallocate failed D2 link for %x", CR);
#   endif

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_D3FreeCR (BYTE CR) {

    ChT_Channel ChanId;

#   if defined (DEBUG)
    CA_PRINTF ("D2link: D3FreeCR %x", CR);
#   endif

    if (MapCRtoD2link (CR, (ChT_Channel *)&ChanId)) {
        unsigned i, j;

        j = MapChan2Index (ChanId);
        for (i = 0; i < MAX_CR_PER_LINK; i++) {
            if (I[j].CR[i] == CR) {
                I[j].CRFreedByD3[i] = TRUE;
                break;
            }
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void SendSPID (unsigned j, const char *curSPID) {

    /*----- setup a SPID request message -----*/
    BYTE    Message[128];
    BYTE   *Msg = &Message[0];
    DDATA   hSlot = UNDEF_DDATA;

#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   endif
    switch (*PROTOCOL[0]) { /*--- !!! ACHTUNG z.Z fest auf 0 ---*/
    case NI1Protocol:
            *Msg++ = D3N_PROTOCOL_N1;
            *Msg++ = 0x00;
            *Msg++ = MT_INFORMATION;
            *Msg++ = _W_SPID;
            *Msg++ = (BYTE)strlen (curSPID);
            strcpy ((char *)Msg, curSPID);
            hSlot = DDATA_TxAlloc
                    ( Message,
                      (ptrdiff_t) ((Msg+strlen(curSPID)) - &Message[0])
                    );
            break;

    case ESSProtocol:
            *Msg++ = D3N_PROTOCOL_N1;
            *Msg++ = 0x01;  /*----- global call-reference -----*/
            *Msg++ = 0x00;
            *Msg++ = 0x00;  /*----- extend -----*/
            *Msg++ = 0xF7;  /*----- MIM -----*/
            *Msg++ = 0x96;  /*----- SS6 -----*/
            *Msg++ = 0x7A;  /*----- MIE -----*/
            *Msg++ = (BYTE) (strlen (curSPID) + 6); /*----- IE length -----*/
            *Msg++ = 0x03;  /*----- Managment Protocol Discr fest 3 -----*/
            *Msg++ = 0x80;  /*----- Transaction Reference + Ext -----*/
            *Msg++ = 0x81;  /*----- Operation Class + Operation Type: Unconfirmed Operation + Event Report -----*/
            *Msg++ = 0x81;  /*----- Code: Initialization Request -----*/
            *Msg++ = 0x81;  /*----- Parameter Identifier: SPID -----*/
            *Msg++ = (BYTE)strlen(curSPID); /*----- Len Data -----*/
            strcpy ((char *)Msg, curSPID); /*----- Data -----*/
            hSlot = DDATA_TxAlloc
                    ( Message,
                      (ptrdiff_t) ((Msg+strlen(curSPID)) - &Message[0])
                    );
            break;

    default:
            break;
    }

    if (hSlot != UNDEF_DDATA) {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: Register SPID for %x <%s>", I[j].ChanId, curSPID);
#       endif

        D2_SingleHandler (I[j].ChanId, DL_DATA_REQ, hSlot, 0);
        I[j].State = USIDRequested;
        StartTimer (j);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned SpidRegistrationInProgress (void) {
    unsigned j;

    for (j = 0; j < NoOfD2links; j++) {
        if (I[j].State == USIDRequested) return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_FilterEstablish
         ( ChT_Channel       ChanId,
           USHORT            *Message,
           USHORT            *Param
         )
{
    const char *curSPID;
    unsigned j;

    j = MapChan2Index (ChanId);

    I[j].State = Connected;

    /*----- haben wir Åberhaupt eine SPID -----*/
    curSPID = I[j].SPID;
    if (curSPID[0] != '\0') {
        /*----- wird eine andere SPID gerade registriert? -----*/
        /*----- wenn ja warten -----*/
        if (!SpidRegistrationInProgress ()) {
            SendSPID (j, curSPID);
        }
#       if defined (DEBUG)
        else CA_PRINTF("D2link: establish ind SPID registration in progress");
#       endif
        return HANDLED_BY_D2_LINK;
    } else {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: no SPID configured");
#       endif
        I[j].State = USIDNotSupported;
        /*----- keine SPID da -----*/
        return IndicateEstablishedState (Message, Param);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void RegisterSPID (ChT_Channel ChanId) {

    const char *curSPID;
    unsigned j;

    j = MapChan2Index (ChanId);

    /*----- haben wir Åberhaupt eine SPID -----*/
    curSPID = I[j].SPID;
    if (curSPID[0] != '\0') {
        SendSPID (j, curSPID);
    } else {
        I[j].State = USIDNotSupported;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_ResetD2link (ChT_Channel ChanId) {
    unsigned i, j;

    j = MapChan2Index (ChanId);
    I[j].State = Down;
    SpidNotifyResult (j, SpidStateNoLayer1);
    for (i = 0; i < MAX_CR_PER_LINK; i++) I[j].CR[i] = 0xff;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_ReleaseD2links (USHORT Param) {
    unsigned j;

    for (j = 0; j < NoOfD2links; j++) {
        if (I[j].State != Down) {
            D2_SingleHandler (I[j].ChanId, DL_RELEASE_REQ, Param, 0);
        }
    }
    GlobalD2Connected = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned MapChan2Index (ChT_Channel ChanId) {
    unsigned j;

    for (j = 0; j < NoOfD2links; j++) {
        if (I[j].ChanId == ChanId) {
            return j;
        }
    }
#   if defined (DEBUG)
    CA_PRINTF ("D2link: MapChan2Index(%x) failed", ChanId);
#   endif
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_SendToAllD2links
     (USHORT Message, USHORT Param, int32 Param2)
{
    unsigned j;

    for (j = 0; j < NoOfD2links; j++) {
        switch (Message) {
        case DL_ESTABLISH_REQ:
                I[j].State = Connecting;
                break;
        case DL_RELEASE_REQ:
                I[j].State = Disconnecting;
                break;
        }
        D2_SingleHandler (I[j].ChanId, Message, Param, Param2);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static ChT_Channel MapD3FrameToD2link (BYTE *Msg, USHORT MsgLen, BYTE CR) {

    USHORT      IELength;
    const BYTE *IE;
    ChT_Channel ChanId;

    /*----- hier OAD auswerten -----*/
    GetIE (&Msg[4], MsgLen - 4, IET_CALLING_PARTY_NUMBER, &IE, &IELength);

    if ((IELength > 0) && IsThisDN(IELength-2, IE+2, (ChT_Channel *)&ChanId))
    {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: new CR from us on %x", ChanId);
#       endif
        AllocateD2linkForChan (CR, ChanId);
    } else {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: new CR from us: no OAD info");
#       endif
        AllocateD2link (CR, (ChT_Channel *)&ChanId);
    }
    return ChanId;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D2LinkMgt_RouteToD2link (DDATA hSlot) {

    BYTE           *Msg;
    BYTE            CR;
    ChT_Channel     ChanId;
    USHORT          MsgLen, usOrgLen;

    Msg = DDATA_GetBlock (hSlot);
    assert (Msg != NULL);

    if (Msg[1] == 0) {
        /*----- Dummy-CR nicht berÅcksichtigen und direkt raus -----*/
#       if defined (DEBUG)
        CA_PRINTF ("D2link: send Dummy-CR don't care");
#       endif
        D2_SingleHandler (ChC_IsDChan0, DL_DATA_REQ, hSlot, 0);
        return;
    }

    /*----- wir setzen unserer Outgoings auf eine andere CR -----*/
    CR = (BYTE)(Msg[2] ^ D3_DESTINATION);

    /*----- kennen wir diese CR schon ? -----*/
    if (!MapCRtoD2link (CR, (ChT_Channel *)&ChanId)) {
        /*----- wenn nicht mapping auf einen D2-link -----*/
        MsgLen = DDATA_GetActLength (hSlot, &usOrgLen);
        ChanId = MapD3FrameToD2link (Msg, MsgLen, CR);
    }

    /*----- Frame senden -----*/
    D2_SingleHandler (ChanId, DL_DATA_REQ, hSlot, 0);

    /*----- wird D3info wieder freigegeben ? -----*/
    switch (Msg[3]) {
    case MT_RELEASE_COMPLETE:
            DeallocateD2link (CR);
            break;
    default:
            break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned IndicateEstablishedState (USHORT *Message, USHORT *Param) {

    unsigned j;

    for (j = 0; j < NoOfD2links; j++)
    {
        if (I[j].State < USIDAssigned)
        {
            return HANDLED_BY_D2_LINK;
        }
    }
    if (GlobalD2Connected)
    {
        return HANDLED_BY_D2_LINK;
    }
#   if defined (DEBUG)
    CA_PRINTF ("D2link: Established");
#   endif
    *Message = DL_ESTABLISH_IND;
    *Param = 0;
    GlobalD2Connected = 1;
    return TO_BE_HANDLED_BY_D3;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Send_AckUSID (ChT_Channel ChanId) {

    BYTE    Message[128];
    BYTE   *Msg = &Message[0];
    DDATA   hSlot;

    *Msg++ = D3N_PROTOCOL_N1;
    *Msg++ = 0x01;  /*----- global call-reference -----*/
    *Msg++ = 0x00;
    *Msg++ = 0x00;
    *Msg++ = 0xF7;  /*----- MIM -----*/
    *Msg++ = 0x96;  /*----- SS6 -----*/
    *Msg++ = 0x7A;  /*----- MIE -----*/
    *Msg++ = 0x04;
    *Msg++ = 0x03;
    *Msg++ = 0x80;
    *Msg++ = 0xA3;
    *Msg++ = 0x81;
    /*
    *Msg++ = 0x82;
    *Msg++ = 0x02;
    *Msg++ = USID_TID[0];
    *Msg++ = USID_TID[1];
    */
    hSlot = DDATA_TxAlloc (Message, (ptrdiff_t) (Msg - &Message[0]));
    if (hSlot != UNDEF_DDATA) {
        D2_SingleHandler (ChanId, DL_DATA_REQ, hSlot, 0);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FrameAction HandleDummyCallReference (BYTE *Msg, unsigned j) {

    /*--- z.Z. nur Controller 0 ---*/
#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   endif
    if (*PROTOCOL[0] != NI1Protocol) return FrameNotHandled;
    if (Msg[2] != MT_INFORMATION) return FrameNotHandled;

#   if defined (DEBUG)
    CA_PRINTF ("D2link: DummyCallReference Info-Frame");
#   endif

    switch (Msg[3]) {
    case _W_EID:    /*----- USID/ACK -----*/
            if (Msg[4] != 2) break;
            StopTimer ();
            I[j].USID   = (BYTE)(Msg[5] & 0x7f);
            I[j].TID    = (BYTE)(Msg[6] & 0x3f);
#           if defined (DEBUG)
            CA_PRINTF("D2link: received USID %x TID %x", I[j].USID, I[j].TID);
#           endif
            I[j].State  = USIDAssigned;
            SpidNotifyResult (j, SpidStateRegistered);
            return ChannelEstablished;

    case _W_INFO:   /*----- Req for Init -----*/
            if (Msg[4] != 0x32) break;
            if (Msg[5] != 0x01) break;
            if (Msg[6] != 0xC3) break;
#           if defined (DEBUG)
            CA_PRINTF ("D2link: received init req");
#           endif
            StopTimer ();
            I[j].State = Connected;
            return FrameHandled;

    case IET_CAUSE:
#           if defined (DEBUG)
            CA_PRINTF ("D2link: received reject");
#           endif
            if (I[j].State == USIDRequested) {
                /*----- SPID zurÅckgewiesen -----*/
                StopTimer ();
                I[j].State = USIDNotSupported;
                SpidNotifyResult (j, SpidStateRegisterFailed);
                return ChannelEstablished;
            }
            break;

    default:
            break;
    }

    return FrameNotHandled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FrameAction HandleCallReference (BYTE *Msg, unsigned j) {

    if (*PROTOCOL != ESSProtocol || (Msg[2] & 0x7f) != 0)
       return FrameNotHandled;

    if (memcmp (&Msg[3], "\x00\xF7\x96\x7A", 4) == 0) {
        /*----- global call-reference for 5ESS MIE Messages -----*/
#       if defined (DEBUG)
        CA_PRINTF ("D2link: Broadcast NullCR");
#       endif

        if (memcmp (&Msg[7], "\x08\x03\x80\x93\x81\x82\x02", 7) == 0)
        {
            /*----- ID assign received -----*/
            StopTimer ();
            if (Msg[15] & 0x80) {
                I[j].USID   = Msg[14];
                I[j].TID    = (BYTE)(Msg[15] & 0x7f);
#               if defined (DEBUG)
                CA_PRINTF( "D2link: received USID %x TID %x", I[j].USID,
                           I[j].TID
                         );
#               endif
                I[j].State  = USIDAssigned;
                Send_AckUSID (I[j].ChanId);
                SpidNotifyResult (j, SpidStateRegistered);
                return ChannelEstablished;
            } else {
#               if defined (DEBUG)
                CA_PRINTF ("D2link: SPID registry not successful");
#               endif
                I[j].State = USIDNotSupported;
                SpidNotifyResult (j, SpidStateRegisterFailed);
                return ChannelEstablished;
            }
        }

        if (memcmp (&Msg[7], "\x04\x03\x80\x81\x81", 5) == 0) {
            /*----- ID assign request -----*/
            unsigned i;

#           if defined (DEBUG)
            CA_PRINTF ("D2link: Req for Init bekommen");
#           endif
            StopTimer ();

            /*----- SPID Zustand zurÅcksetzen -----*/
            for (i = 0; i < NoOfD2links; i++) {
                I[i].State = Connected;
            }
            return FrameHandled;
        }
    }

    if (Msg[3] == MT_RELEASE_COMPLETE) {
        if (I[j].State == USIDRequested) {
            /*----- unsere SPID stimmt nicht -----*/
#           if defined (DEBUG)
            CA_PRINTF ("D2link: SPID not correct");
#           endif
            StopTimer ();
            I[j].State = USIDNotSupported;
            SpidNotifyResult (j, SpidStateRegisterFailed);
            return ChannelEstablished;
        }
    }

    return FrameNotHandled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FrameAction HandleIncomingSetup
       ( BYTE                *Msg,
         USHORT              MsgLen,
         ChT_Channel         *NewCH
       )
{
    BOOL        fForThisEndPoint;
    const BYTE *IE;
    USHORT      IELength;
    BYTE        CR = (BYTE)Msg[2];
    ChT_Channel Ch;

#   if defined (DEBUG)
    CA_PRINTF ("D2link: incoming SETUP");
#   endif

    fForThisEndPoint = FALSE;

    /*----- erst Åber IE -----*/
    GetIE (&Msg[4], MsgLen - 4, _W_EID, &IE, &IELength);
    if (IELength > 0) {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: _W_EID in SETUP USID %x TID %x", IE[0], IE[1]);
#       endif

        if (IELength == 1) {
            fForThisEndPoint = IsThisEndPoint
                               ( 2, (BYTE) (IE[0] & 0x7f),
                                 (BYTE) (IE[1] & 0x3f),
                                 (ChT_Channel *) NewCH
                               );
        }
        if (IELength == 2) {
            fForThisEndPoint = IsThisEndPoint
                               ( (IE[1] & 0x40) ? 1 : 0,
                                 (BYTE) (IE[0] & 0x7f),
                                 (BYTE) (IE[1] & 0x3f),
                                 (ChT_Channel *) NewCH
                               );
        }

        if (fForThisEndPoint) {
            /*----- erst schauen, ob es das schon gibt -----*/
            if (!MapCRtoD2link (CR, (ChT_Channel *)&Ch)) {
                AllocateD2linkForChan (CR, *NewCH);
            }
            return FrameNotHandled;
        } else {
#           if defined (DEBUG)
            CA_PRINTF ("Frame verworfen");
#           endif
            return FrameHandled;
        }
    }

    GetIE (&Msg[4], MsgLen - 4, IET_CALLED_PARTY_NUMBER, &IE, &IELength);
    if (IELength > 0) {
#       if defined (DEBUG)
        CA_PRINTF ("D2link: IET_CALLED_PARTY_NUMBER in Setup");
#       endif
        if (IsThisDN (IELength-1, IE+1, (ChT_Channel *)NewCH)) {
#           if defined (DEBUG)
            CA_PRINTF ("D2link: Setup is for us on %d", *NewCH);
#           endif
            /*----- erst schauen, ob es das schon gibt -----*/
            if (!MapCRtoD2link (CR, (ChT_Channel *)&Ch)) {
                /*----- neue Callreference fÅr diesen Link -----*/
                AllocateD2linkForChan (CR, *NewCH);
            }
            return FrameNotHandled;
        } else {
#           if defined (DEBUG)
            CA_PRINTF ("not for us");
#           endif
            if (NoOfD2links > 1) {
                return FrameHandled;
            } else {
                AllocateD2link (CR, (ChT_Channel *)NewCH);
                return FrameNotHandled;
            }
        }
    }
    return FrameHandled;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D2LinkMgt_FilterData
         ( ChT_Channel       ChanId,
           USHORT            *Message,
           USHORT            *Param,
           USHORT            *Param2,
           unsigned          fIsBroadcast
         )
{
    BYTE        *Msg;
    BYTE        CR;
    USHORT      MsgLen, usOrgLen;
    DDATA       hSlot;
    unsigned    j, action;

    hSlot = (DDATA)*Param;
    j = MapChan2Index (ChanId);

    Msg     = DDATA_GetBlock (hSlot);
    MsgLen  = DDATA_GetActLength (hSlot, &usOrgLen);

    /*----- Fehlerbehandlung von D3 -----*/
    if (Msg[0] != D3N_PROTOCOL_N1) return TO_BE_HANDLED_BY_D3;
    if (MsgLen < 4) return TO_BE_HANDLED_BY_D3;

    CR      = 0xFF;
    action  = NOTHING_DONE_SO_FAR;

    /*----- check CR -----*/
    switch (Msg[1]) {
    case 0: /*----- dummy call-reference -----*/
            switch (HandleDummyCallReference (Msg, j)) {
            case FrameHandled:
                    D2_SingleHandler (I[j].ChanId, DL_READY_REQ, *Param2, 0);
                    action = HANDLED_BY_D2_LINK;
                    break;
            case ChannelEstablished:
                    D2_SingleHandler (I[j].ChanId, DL_READY_REQ, *Param2, 0);
                    action = IndicateEstablishedState (Message, Param);
                    break;
            case FrameNotHandled:
                    break;
            }
            break;
    case 1: /*----- one-byte CR -----*/
            switch (HandleCallReference (Msg, j)) {
            case FrameHandled:
                    D2_SingleHandler (I[j].ChanId, DL_READY_REQ, *Param2, 0);
                    action = HANDLED_BY_D2_LINK;
                    break;
            case ChannelEstablished:
                    D2_SingleHandler (I[j].ChanId, DL_READY_REQ, *Param2, 0);
                    action = IndicateEstablishedState (Message, Param);
                    break;
            case FrameNotHandled:
                    CR = (BYTE)Msg[2];
                    break;
            }
            break;
    }
    /* an dieser Stelle sind alle SPID Managment Frames bearbeitet */
    /* worden und der I[x].State steht aktuell */
    if (action != TO_BE_HANDLED_BY_D3)
    {
        /* mu· noch eine Spid registriert werden */
        TriggerOutstandingSpidRegistrations();
    }
    if (action != NOTHING_DONE_SO_FAR)
    {
        DDATA_Free(hSlot);
        return action;
    }

    if (CR != 0xFF) {
        /*----- evntl. neue CR alloziieren -----*/
        ChT_Channel NewCH;

        /*----- bei einer Setup-Message link zuordnen -----*/
        if (fIsBroadcast && (Msg[3] == MT_SETUP))
        {
            switch (HandleIncomingSetup(Msg, MsgLen, (ChT_Channel *)&NewCH))
            {
            case FrameHandled:
                    D2_SingleHandler (I[j].ChanId, DL_READY_REQ, *Param2, 0);
                    DDATA_Free(hSlot);
                    return HANDLED_BY_D2_LINK;
            }
        }
        else
        {
            if (!MapCRtoD2link (CR, (ChT_Channel *)&NewCH)) {
                /*----- neue Callreference fÅr diesen Link -----*/
                AllocateD2linkForChan (CR, ChanId);
            }
        }

        switch (Msg[3]) {
        case MT_RELEASE_COMPLETE:
                DeallocateD2link (CR);
                break;
        default:
                break;
        }
    }
    return TO_BE_HANDLED_BY_D3;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned IsThisEndPoint
       ( BYTE                Interpreter,
         BYTE                USID,
         BYTE                TID,
         ChT_Channel         *ChanId
       )
{
    unsigned j;

    switch (Interpreter)
    {
    case 0: /*----- Interpreter bit 0 -----*/
            for (j = 0; j < NoOfD2links; j++) {
                if ((USID == 0x7f) || (I[j].USID == USID && I[j].TID == TID)) {
                    *ChanId = I[j].ChanId;
                    return 1;
                }
            }
            return 0;

    case 1: /*----- Interpreter bit 1 -----*/
            for (j = 0; j < NoOfD2links; j++) {
                if ((USID == 0x7f) || (I[j].USID == USID && I[j].TID != TID)) {
                    *ChanId = I[j].ChanId;
                    return 1;
                }
            }
            return 0;

    case 2: /*----- Interpreter bit not present -----*/
            for (j = 0; j < NoOfD2links; j++) {
                if (I[j].USID == USID) {
                    *ChanId = I[j].ChanId;
                    return 1;
                }
            }
            return 0;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned IsThisDN
       ( unsigned            len,
         const BYTE          *DAD,
         ChT_Channel         *ChanId
       )
{
    unsigned j;

    for (j = 0; j < NoOfD2links; j++) {
        unsigned    cmpLen;
        const BYTE *p1;
        const BYTE *p2;

        p1 = (BYTE *)&(I[j].DN[strlen (I[j].DN) - 1]);
        p2 = DAD + len - 1;

        /*----- Vergleich vom Ende her -----*/
        for (cmpLen = 0; *p1 == *p2; p1--, p2--, cmpLen++) {
            if (p1 <= (BYTE *)I[j].DN) break;
            if (p2 <= DAD) break;
        }
        if ((cmpLen+1) == min (len, strlen (I[j].DN))) {
            *ChanId = I[j].ChanId;
            return 1;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void GetIE
       ( const BYTE          *Msg,
         unsigned            MsgLen,
         BYTE                WElem,
         const BYTE          **IE,
         unsigned *IELen
       )
{
    BYTE        CurrentCodeSet = 0;
    unsigned    len;

    *IELen = 0;

    while (MsgLen > 0) {
        if (CurrentCodeSet == 0) {
            if (*Msg & 0x80) {
                len = 1;
                if ((*Msg & 0x90) == 0x90) {
                    CurrentCodeSet = (BYTE)(*Msg & 0x7);
                }
            } else {
                if (*Msg == WElem) {
                    /*----- wir haben es gefunden -----*/
                    *IELen = Msg[1];
                    *IE    = &Msg[2];
                    return;
                }
                len = Msg[1] + 2;
            }
        } else {
            if (*Msg & 0x80) {
                len = 1;
            } else {
                len = Msg[1] + 2;
            }
        }
        Msg += len;
        MsgLen -= len;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
