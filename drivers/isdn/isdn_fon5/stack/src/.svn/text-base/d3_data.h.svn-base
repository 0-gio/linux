/*---------------------------------------------------------------------------*\

 * $Id: d3_data.h 1.39 2004/08/06 10:48:28Z MPlein Exp $

 * $Log: d3_data.h $
 * Revision 1.39  2004/08/06 10:48:28Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.38  2004/07/14 16:37:15Z  strevisany
 * - Progresstoene jetzt bei SIP von Blockebene generiert
 * - NL_Establish_Ind an Caufbauende Seite bei SIP erst nach NL_Establish_Resp von anderer seite
 * Revision 1.37  2004/03/15 12:22:17Z  strevisany
 * - SIP-Routing hinzugefuegt
 * Revision 1.36  2002/02/28 10:10:08Z  klinde
 * neue Troja Implementation
 * Revision 1.35  2001/02/01 11:24:01Z  HJOrtmann
 * - HJO/ST: D3_RemoteWakeup nicht instanziiert (nur ein PC)
 * Revision 1.34  2001/02/01 10:23:54Z  HJOrtmann
 * - HOJ/ST: CallProc nur erstes Mal nach RemoteWakeup
 * Revision 1.33  2000/12/01 10:26:25Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.32  2000/03/20 13:51:01Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.31  1999/11/08 16:36:04Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.30  1999/09/14 10:35:28Z  MPommerenke
 * - MaPom/Klinde: MCID ergänzt
 * Revision 1.29  1999/09/08 12:01:59Z  HJOrtmann
 * - HJO: T310 nur starten, wenn kein Progress IE 1 oder 2 vorher kam
 * Revision 1.28  1999/08/18 14:59:49Z  HJOrtmann
 * - HJO: D3_LastFrame entfernt
 * Revision 1.27  1999/08/02 14:13:58Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.26  1999/07/26 09:51:23Z  HJOrtmann
 * - Sven: no warnings
 * Revision 1.25  1999/07/26 08:56:36  HJOrtmann
 * - HJO/Sven: Setup Wiederholung Parameter, NotifyInd
 * Revision 1.24  1999/06/09 12:02:02  HJOrtmann
 * - HJO/MaPom: weiter für C4
 * Revision 1.23  1999/06/08 12:45:02  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.22  1999/05/31 12:40:33  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.21  1999/05/04 13:20:02  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.20  1998/11/11 16:14:10  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.19  1998/10/06 13:53:57  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.18  1998/09/24 11:47:08  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.17  1998/03/04 13:44:59  HJOrtmann
 * - HJO: für FRITZX
 * Revision 1.16  1998/02/25 12:59:09  HJOrtmann
 * - HJO/KL: 3PTY verbessert
 * Revision 1.15  1998/02/23 14:13:47  HJOrtmann
 * Revision 1.14  1998/02/13 10:29:05  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.13  1997/05/06 16:13:40  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.12  1996/10/10 18:22:06  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.11  1996/09/24 18:21:01  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.10  1996/09/13 12:30:07  HJORTMANN
 * - HJO/JOSH: D3_Initiator --> CAPID (keine D3 variable)
 * Revision 1.9  1996/09/11 09:59:58  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.8  1996/09/09 16:14:18  HJORTMANN
 * - HJO: extern D3_GetTransaction
 * Revision 1.7  1996/09/09 15:58:58  HJORTMANN
 * - HJO/JOSH: Vorbereitung fr T1
 * Revision 1.6  1996/09/09 10:48:38  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.5  1996/07/19 14:24:10  HJORTMANN
 * - HJO: User Signalling Bearer Service: UserUser mit CHI D-Kanal, dann
 *        CHI als Antwort nicht mandatory
 * Revision 1.4  1996/07/18 15:22:46  HJORTMANN
 * - HJO: INFO_REQ/IND fr Controller auf Dummy-CR
 * Revision 1.3  1996/06/11 09:09:00  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.2  1996/05/28 11:05:26  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.2  1996/05/24 13:13:40  HJORTMANN
 * - HJO: D3_D2Status muá initial auf DISCONNECTED stehen !?
 * Revision 1.1  1996/03/08 16:21:46  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _D3_DATA
#define _D3_DATA


#ifdef __cplusplus
extern "C" {
#endif

#include "messages.h"
#include "dconsts.h"
#include "bconsts.h"
#include "channel.h"
#include "capi20.h"

#define D3_MAX_BCHAN    B_MAXCHANNEL    /* Anzahl der phys. Kan„le auf S0-Bus */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define D3_DIRECTION            0x80

typedef enum {
        D2_DISCONNECTED, D2_INCONNECT, D2_CONNECTED, D2_INDISCONNECT }
D3_D2STATUS;


/*---------------------------------------------------------------------------*\
 * Datenstruktur fr transaktions-individuelle Daten (pro PLCI)
\*---------------------------------------------------------------------------*/
typedef struct {
    int     State;              /* Status der Protokoll-Maschine */
    int     ReleaseRepitition;  /* Anzahl der wiederholten REL's */
    int     LastCause;          /* letzter gesendeter Cause im Abbaufall */
    int     BCh;                /* benutzer phys. B-Kanal bzw. (-1) */

    int     ReleaseReason;      /* eigendlich Parameter fr RELEASE_IND */
    int     ReleaseCause;       /* eigendlich Parameter fr RELEASE_IND */
    BOOL    DChannelOnly;       /* dann ist CHI nicht mandatory (Scanner) */

    int     CR;                 /* Abbildung CR --> PLCI */
    int     Interface;
    enum {
	BCH_FREE = 0,
	BCH_ALLOCATED,
	BCH_EARLY_B3_PROGRESS,
	BCH_EARLY_B3,
	BCH_ACTIVATED,
	BCH_DEACTIVATED
    }	    BKanal;             
    BOOL    InUseByAppl;
    BOOL    InUseByD3;
    BOOL    D3CRFreePending;
    void    *pSetupParam;	/* if != 0, Last CAPI parameter */
#   if defined(TR6)
    BYTE    ConnectedPartyNumber[24];
#   else
    BOOL    NoT310;
    BYTE    NNP_CalledPartyNumber[24];
#   endif
#   if defined(SUPPL_SERVICES)
#   if defined(HOLD)
    int     	AuxState;       /* auxiliary state for Hold/Retrieve */
#   endif
#   if defined(ECT)
    PLCI        HeldPLCI;
#   endif
#   if defined(PTY3)
    PLCI        PTY3ReqPLCI;
#   endif
    int   	InvokeID;       /* 0 == no Invoke pending */
    enum {
        FAC_NOTHING = 0,
        FAC_HOLD,
        FAC_RETRIEVE,
        FAC_ECT,
        FAC_3PTY_BEGIN,
        FAC_3PTY_END,
        FAC_CCBS,
        FAC_CF,
        FAC_MWI,
        FAC_MCID,
        FAC_CCNR
    }           FacRequestPending;
    unsigned    FacOperationClass;
    unsigned    FacOperationValue;
    _cword      FacApplId;
    _cdword     FacHandle;
#   endif
#   if defined(SIP)
    BOOL        SIP_UnrestrictedData;
    PLCI        SIP_ConnectedPlci;
#   endif
} D3CALL;

/*---------------------------------------------------------------------------*\
 * Datenstruktur fr transaktionsunabh„ngige Daten
\*---------------------------------------------------------------------------*/
typedef struct  {
        D3CALL          *pD3Call;                       /* Poiter auf aktuellen D3CALL */
        PLCI            plci;                           /* aktueller PLCI */

        MSG             Msg;
        int32           Param;
        int32           Param2;
        int             Interface;
        ChT_ChannelId   ChanId;

        ULONG           CIPmask[D_MAXCHANNEL];
        D3_D2STATUS     D2_Status[D_MAXCHANNEL];
        int		RemoteWakeup;

        PLCI            BChannelUsedByPLCI[D3_MAX_BCHAN]; /* max. Number of phys. BChannels */
} D3DATA;

/*---------------------------------------------------------------------------*\
 * Zugriffe auf Daten pro Transaktion (PLCI)
\*---------------------------------------------------------------------------*/

#define     D3_CallReference        ( D3Data.pD3Call->CR )
#define     D3_CRInterface          ( D3Data.pD3Call->Interface )
#define     D3_BKanal               ( D3Data.pD3Call->BKanal )
#define     D3_PLCIInUseByAppl      ( D3Data.pD3Call->InUseByAppl )
#define     D3_PLCIInUseByD3        ( D3Data.pD3Call->InUseByD3 )
#define     D3_PLCICRFreePending    ( D3Data.pD3Call->D3CRFreePending )
#define     D3_PLCIInUse            ( D3_PLCIInUseByD3 || D3_PLCIInUseByAppl )
#define     D3_pSetupParam          ( D3Data.pD3Call->pSetupParam )

#define     D3_State                ( D3Data.pD3Call->State )
#define     D3_AuxState             ( D3Data.pD3Call->AuxState )
#define     D3_InvokeID             ( D3Data.pD3Call->InvokeID )
#define     D3_HeldPlci             ( D3Data.pD3Call->HeldPLCI )
#define     D3_3PTYReqPLCI          ( D3Data.pD3Call->PTY3ReqPLCI )
#define     D3_FacRequestPending    ( D3Data.pD3Call->FacRequestPending )
#define     D3_FacOperationClass    ( D3Data.pD3Call->FacOperationClass )
#define     D3_FacOperationValue    ( D3Data.pD3Call->FacOperationValue )
#define     D3_FacApplId            ( D3Data.pD3Call->FacApplId )
#define     D3_FacHandle            ( D3Data.pD3Call->FacHandle )
#define     D3_ReleaseRepitition    ( D3Data.pD3Call->ReleaseRepitition )
#define     D3_LastCause            ( D3Data.pD3Call->LastCause)
#define     D3_BCh                  ( D3Data.pD3Call->BCh )
#define     D3_ErrorLayer           ( D3Data.pD3Call->ErrorLayer )

#define     D3_ReleaseReason        ( D3Data.pD3Call->ReleaseReason )
#define     D3_ReleaseCause         ( D3Data.pD3Call->ReleaseCause )
#define     D3_DChannelOnly         ( D3Data.pD3Call->DChannelOnly )
#define     D3_NoT310               ( D3Data.pD3Call->NoT310 )
#define     D3_NNP_CPN              ( D3Data.pD3Call->NNP_CalledPartyNumber )
#define     D3_ConnectedPN          ( D3Data.pD3Call->ConnectedPartyNumber )
#define     D3_SIP_UnrestrictedData ( D3Data.pD3Call->SIP_UnrestrictedData )
#define     D3_SIP_ConnectedPlci    ( D3Data.pD3Call->SIP_ConnectedPlci )

#define     D3_REASON_LAYER1                    0x3301
#define     D3_REASON_LAYER2                    0x3302
#define     D3_REASON_LAYER3                    0x3303
#define     D3_REASON_OTHERAPPLICATION          0x3304
#define     D3_REASON_CALLCONTROLSUPERVISION    0x3305
#define     D3_REASON_DISCONNECTFROMNETWORK     0x3400

/*---------------------------------------------------------------------------*\
 * Zugriffe auf Daten, global D-Kanal Ebene 3
\*---------------------------------------------------------------------------*/
#define     D3_RemoteWakeup         ( D3Data.RemoteWakeup)
#define     D3_D2Status             ( D3Data.D2_Status[D3_Interface])
#define     D3_Msg                  ( D3Data.Msg)
#define     D3_Param                ( D3Data.Param)
#define     D3_Param2               ( D3Data.Param2)
#define     D3_CIPmask              ( D3Data.CIPmask[D3_Interface])
#define     D3_Interface            ( D3Data.Interface)
#define     D3_ChanId               ( D3Data.ChanId)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern  D3DATA      D3Data;

extern void D3_Init (void);
extern void D3_SetTransAction(PLCI);
extern void D3_InitTransAction(PLCI);
extern void D3_SetCIPMask(unsigned long, int);
extern void D3_ForceLocalReleaseInd(PLCI plci, int Reason, int Cause, ChT_ChannelId ChanId);

extern D3CALL *D3_GetTransAction (PLCI plci);

typedef enum {HANDLE_FRAME, IGNORE_FRAME } FRAME_ACTION;


#ifdef __cplusplus
}
#endif

#endif
