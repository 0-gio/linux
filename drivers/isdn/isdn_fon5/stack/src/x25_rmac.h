/*---------------------------------------------------------------------------*\

 * $Id: x25_rmac.h 1.10 2001/01/23 10:18:13Z HJOrtmann Exp $

 * $Log: x25_rmac.h $
 * Revision 1.10  2001/01/23 10:18:13Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.9  2000/03/10 13:38:22Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.8  1999/05/04 13:20:07Z  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.7  1999/03/01 16:36:57  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.6  1998/11/20 13:26:11  HJOrtmann
 * - MP: Behandlung neues B3Protokoll FritzServer (X.25/Nul)
 * Revision 1.5  1998/03/02 17:15:29  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.4  1997/06/03 14:25:09  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.3  1997/04/24 12:45:35  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.2  1996/09/05 17:54:18  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.1  1996/03/08 16:22:18  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* RM steht fÅr R-Machine */

#ifndef _X25RM_H
#define _X25RM_H

#if defined(X25)

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "b3_data.h"
#include "x25_pmac.h"
#include "x25_even.h"
/*-------------------------------------------------------------------------*\
 * VerbindungsÅbergreifende Channelnumber
\*-------------------------------------------------------------------------*/
#define X25CRm_ChannelNumber 0
/*-------------------------------------------------------------------------*\
 * Alle ZustÑnde, welche die R-Machine annehmen kann.
\*-------------------------------------------------------------------------*/
#define X25CRm_CountStates   4
    /* Wenn noch keine B2-Verbindung existiert U N D auch noch nicht */
    /* eingeleitet worden ist, befindet sich die R-Machine in folgendem */
    /* Status. Dieser Status existiert nicht in der X25-Beschreibung */
#define X25CRm_StateB2Dead            0
    /* B2-Verbindung und Restart sind durchgefÅhrt worden. Jetzt kînnen */
    /* logische KanÑle auf dem B3Kanal existieren. */
#define X25CRm_StateRestarted         1
    /* Status R2 und R3 der X25-Beschreibung werden unter folgenden Status */
    /* zusammengefasst */
#define X25CRm_StateWaitRestartConf   2
    /* Wenn noch keine B2-Verbindung existiert A B E R bereits eingeleitet */
    /* worden ist, befindet sich die R-Machine in folgendem */
    /* Status. Dieser Status existiert nicht in der X25-Beschreibung */
#define X25CRm_StateWaitB2Activ       3
/*-------------------------------------------------------------------------*\
 * R-Machine = DCE or DTE ?
\*-------------------------------------------------------------------------*/
#define X25CRm_IsDce         1
#define X25CRm_IsDte         2
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(T1_B)
/* Im Falle der Hardware MUNICH: DMA Operation im Hintergrund, deswegen */
/* mÅssen auch die S Frames kopiert werden. */
/* <X25CRm_CountSframeIrqBufferMask> mu· Zweierpotenz -1 sein (sonst mu· */
/* Nachfolgerberechnung geÑndert werden) */
#define X25BRm_CountSframeIrqBufferMask  ((B3_MAXLCHANNEL * 16) - 1)
/* Maximale Grî·e eines Sframes */
#define X25CRm_SframeIrqBufferSize       4
#endif /* defined(T1_B) */
/*-------------------------------------------------------------------------*\
 * Liste von Ncpi's, die mit SetNcpi an X25 Åbergeben auf NL_ESTABLISH_REQ
 * warten
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Informationen um das Datenfeld als Liste zu verketten */
    LI                       ListenInfo;
    /* Ncci zu dem der Ncpi gehîrt */
    NCCI                     Ncci;
    /* Zeiger auf den Ncpi.*/
    X25TPm_Ncpi              Pm;
} X25TRm_NcpiListe;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25CRm_X25,
    X25CRm_AvmFritzServer
#   if defined(T90)
    , X25CRm_T90
#   endif
} X25TRm_Protokoll;
/*-------------------------------------------------------------------------*\
 * diese Struktur beschreibt e i n e n B3Kanal
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Welcher Channel ist diese RMachine ? */
    BCHAN                    ChanId;
    /* Zustand der R-Machine */
    BYTE                     State;
    /* Info ob DCE oder DTE  */
    BYTE                     DceDte;
    /* range fÅr lic */
    X25TBu_ChannelNumber     Lic;
    /* range fÅr hic */
    X25TBu_ChannelNumber     Hic;
    /* range fÅr ltc */
    X25TBu_ChannelNumber     Ltc;
    /* range fÅr htc */
    X25TBu_ChannelNumber     Htc;
    /* range fÅr loc */
    X25TBu_ChannelNumber     Loc;
    /* range fÅr hoc */
    X25TBu_ChannelNumber     Hoc;
    /* Handelt es sich um einen Pvc-Channel */
    BOOL                     ChannelIsPvc;
    /* Maximale WindowSize */
    BYTE                     DefaultWindowSize;
    /* Byte 0 aus dem FacilityFeld. */
    BYTE                     DBitUsage;
    /* Byte 2 aus dem FacilityFeld. */
    X25TBu_ChannelNumber     ChannelNumber;
    /* Maximale Paketgrî·e */
    USHORT                   DefaultPaketSize;
    /* Ncpi, die mit SetNcpi an X25 Åbergeben auf NL_ESTABLISH_REQ warten */
    X25TRm_NcpiListe         *PendingNcpis;
    /* Alle PMachinen */
    X25TPm_Machine           *PMachine;
    /* enthÑlt alle eintreffenden Telexe, wÑhrend die B2-Verbindung */
    /* aufgebaut wird. Liste enthÑlt nur NL_ESTABLISH_REQ und */
    /* NL_RELEASE_REQ */
    X25TEv_Pending           *PendingEvents;
    /* Pakete die von DL angefordert worden sind */
    X25TBu_Buffer            *RxList;
    /* Pakete zum senden */
    X25TBu_Buffer            *TxList;
    /* Zeiger auf das aktuelle bearbeitete DataInd-Frame oder NULL. */
    X25TBu_Buffer            *FreeFrame;
    /* Liste aller Frames die vom Peer bestÑtigt, aber noch nicht von Ebene */
    /* 2 konfirmiert wurden. */
    X25TBu_Buffer            *WaitForConfList;
#   if defined(T90)
    /* aktuelles Protokoll. */
    X25TRm_Protokoll         Protokoll;
#   endif
#   if defined(T1_B)
    /* Die T1 puffert die Tx-Adressen zwischen. Deshalb darf die */
    /* nachtrÑgliche N(R)-Optimierung nicht mehr erfolgen. Grund. N(R) */
    /* kînnte sonst in ein RR-Frame gepatched werden obwohl Iframe noch */
    /* nicht auf Leitung (auch diese Adresse von T1 gespeichert). */
    BYTE                     T1SFrameIrqBuffer
                             [X25BRm_CountSframeIrqBufferMask + 1]
                             [X25CRm_SframeIrqBufferSize];
    /* Index auf nÑchsten SframeIrq-Buffer */
    USHORT                   NextT1SFrameIrqBuffer;
#   endif /* defined(T1_B) */
} X25TRm_MachineInfo;
#define X25VRm_CurrentMachine X25Rm_Current->Machine
#define X25VRm_ChanId         X25VRm_CurrentMachine.ChanId
#define X25VRm_State          X25VRm_CurrentMachine.State
#define X25VRm_DceDte         X25VRm_CurrentMachine.DceDte
#define X25VRm_Lic            X25VRm_CurrentMachine.Lic
#define X25VRm_Hic            X25VRm_CurrentMachine.Hic
#define X25VRm_Ltc            X25VRm_CurrentMachine.Ltc
#define X25VRm_Htc            X25VRm_CurrentMachine.Htc
#define X25VRm_Loc            X25VRm_CurrentMachine.Loc
#define X25VRm_Hoc            X25VRm_CurrentMachine.Hoc
#define X25VRm_ChannelIsPvc   X25VRm_CurrentMachine.ChannelIsPvc
#define X25VRm_DefWindowSize  X25VRm_CurrentMachine.DefaultWindowSize
#define X25VRm_DBitUsage      X25VRm_CurrentMachine.DBitUsage
#define X25VRm_ChannelNumber  X25VRm_CurrentMachine.ChannelNumber
#define X25Rm_FreeFrame       X25VRm_CurrentMachine.FreeFrame
#define X25VRm_DefPaketSize   X25VRm_CurrentMachine.DefaultPaketSize
#define X25VRm_PendingNcpis   X25VRm_CurrentMachine.PendingNcpis
#define X25VRm_PMachine       X25VRm_CurrentMachine.PMachine
#define X25VRm_PendingEvents  X25VRm_CurrentMachine.PendingEvents
#define X25VRm_RxList         X25VRm_CurrentMachine.RxList
#define X25VRm_TxList         X25VRm_CurrentMachine.TxList
#define X25VRm_TxWaitConfList X25VRm_CurrentMachine.WaitForConfList
#define X25VRm_Protokoll      X25VRm_CurrentMachine.Protokoll
#if defined(T1_B)
#define X25VRm_NextT1SFrameIrqBuffer \
                              X25VRm_CurrentMachine.NextT1SFrameIrqBuffer
#define X25VRm_T1SFrameIrqBuffer X25VRm_CurrentMachine.T1SFrameIrqBuffer
#endif /* defined(T1_B) */
/*-------------------------------------------------------------------------*\
 * diese Struktur beschreibt e i n e n B3Kanal
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Informationen um das Datenfeld als Liste zu verketten */
    LI                       ListenInfo;
    /* Die eigentliche Info */
    X25TRm_MachineInfo       Machine;
} X25TRm_ChanInfo;
/*-------------------------------------------------------------------------*\
 * StateMachineVerteilerTable
\*-------------------------------------------------------------------------*/
typedef void                 (*X25TRm_StateFunc)(void);
typedef struct
{
    USHORT                   Message;
    X25TRm_StateFunc         Callback;
} X25TRm_Dispatcher;
/*-------------------------------------------------------------------------*/
extern X25TRm_ChanInfo       *X25Rm_Current;
/*-------------------------------------------------------------------------*\
 * Prototypen
\*-------------------------------------------------------------------------*/
extern void X25Rm_ClearAllPendingNcpi(void);
/*-------------------------------------------------------------------------*/
extern void X25Rm_SendResponse(void);
/*-------------------------------------------------------------------------*/
extern BYTE *X25Rm_GetNcpiAndForget
       ( NCCI                Ncci,
         BYTE                *NcpiLen
       );
/*-------------------------------------------------------------------------*/
extern void X25Rm_InitRxListAndState
       (BCHAN                BChan);
/*-------------------------------------------------------------------------*/
extern X25TRm_ChanInfo *X25Rm_SelectRMachine
       (BCHAN                BChan);

#endif /* defined(X25) */

#endif /* _X25RM_H */
