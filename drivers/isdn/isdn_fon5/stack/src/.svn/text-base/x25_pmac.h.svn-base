/*---------------------------------------------------------------------------*\

 * $Id: x25_pmac.h 1.9 2000/03/10 13:38:21Z HJOrtmann Exp $

 * $Log: x25_pmac.h $
 * Revision 1.9  2000/03/10 13:38:21Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.8  1999/05/04 13:20:07Z  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.7  1999/03/01 16:36:57  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.6  1998/03/02 17:15:23  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.5  1997/06/03 14:25:04  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.4  1997/04/24 12:45:31  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.3  1996/09/27 10:44:28  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/09/24 15:36:28  HJORTMANN
 * - HJO/MP: X25Pm_GetNcci hat sich erledigt ?!
 * Revision 1.1  1996/03/08 16:22:15  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/* PM steht fÅr P-Machine */

#ifndef _X25PM_H
#define _X25PM_H

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "x25_buil.h"
#include "x25_dmac.h"
#include "x25_even.h"
#include "li.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef enum
{
    X25BPm_StateUnknown         = (1 << 0),
    X25BPm_StateToDMachine      = (1 << 1),
    X25BPm_StateWaitCallAccept  = (1 << 2),
    X25BPm_StateWaitClearConf   = (1 << 3),
    X25BPm_StateWaitCapiAccept  = (1 << 4),
    X25BPm_StateWaitDlReleaseInd= (1 << 5)
} X25TPm_States;
/*-------------------------------------------------------------------------*\
 * Liste von Ncpi's, die mit SetNcpi an X25 Åbergeben auf NL_ESTABLISH_REQ
 * warten
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Pointer auf den letzten Ncpi */
    BYTE                     *Ncpi;
    /* LÑnge des letzten Ncpi */
    BYTE                     Laenge;
} X25TPm_Ncpi;
/*-------------------------------------------------------------------------*\
 * Beschreibung einer PMachine
\*-------------------------------------------------------------------------*/
typedef struct
{
    /* Damit die RMachine die PMachinen dynamisch erzeugen kann */
    LI                       ListenInfo;
    /* Zustand der P-Machine */
    X25TPm_States            State;
    /* Logische Kanalnummer */
    X25TBu_ChannelNumber     ChannelNumber;
    /* Ncci nach NL */
    NCCI                     Ncci;
    /* Pakete die der Builder im Auftrag der PMachine erzeugt hat & die */
    /* noch nicht bestÑtigt sind */
    X25TBu_Buffer            *TxList;
    /* Windowsize & PaketSize */
    X25T_Facility            Facility;
    /* Zeiger auf den Ncpi.*/
    X25TPm_Ncpi              OwnNcpi;
    /* Zeiger auf den letzten empfangenen und von Capi noch nicht */
    /* zerstîrten Ncpi. Der Ncpi ist als Default-Pascal-String abgelegt. */
    BYTE                     *RemoteNcpi;
    /* D-Machine */
    X25TDm_Machine           DMachine;
} X25TPm_Machine;
/*-------------------------------------------------------------------------*\
 * Zugriff auf die PMachine
\*-------------------------------------------------------------------------*/
#define X25VPm_ChannelNumber X25Pm_Current->ChannelNumber
#define X25VPm_Ncci          X25Pm_Current->Ncci
#define X25VPm_CapiNcpi      X25Pm_Current->OwnNcpi.Ncpi
#define X25VPm_CapiNcpiLen   X25Pm_Current->OwnNcpi.Laenge
#define X25VPm_RemoteNcpi    X25Pm_Current->RemoteNcpi
#define X25VPm_State         X25Pm_Current->State
#define X25VPm_Facility      X25Pm_Current->Facility
#define X25VPm_FacIndication X25Pm_Current->Facility.Indication
#define X25VPm_TxWinSize     X25Pm_Current->Facility.TxWindowSize
#define X25VPm_RxWinSize     X25Pm_Current->Facility.RxWindowSize
#define X25VPm_TxPaketSize   X25Pm_Current->Facility.TxPaketSize
#define X25VPm_RxPaketSize   X25Pm_Current->Facility.RxPaketSize
#define X25VPm_TxList        X25Pm_Current->TxList
/*-------------------------------------------------------------------------*\
 * Prototypen
\*-------------------------------------------------------------------------*/
extern X25TSc_Paket         X25Pm_ScanPaket;
extern X25TPm_Machine       *X25Pm_Current;
/*-------------------------------------------------------------------------*/
extern X25TBu_ChannelNumber X25Pm_FindFreeChannelNumber(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_Init(void);
/*-------------------------------------------------------------------------*/
extern BOOL X25Pm_CreateMachine
       ( X25TBu_ChannelNumber ChannelNumber,
         NCCI                 Ncci
       );
/*-------------------------------------------------------------------------*/
extern X25TPm_Machine *X25Pm_FindMachineWithChannelNumber
       (X25TBu_ChannelNumber ChannelNumber);
/*-------------------------------------------------------------------------*/
extern BOOL X25Pm_SelectMachineWithChannelNumber
       (X25TBu_ChannelNumber ChannelNumber);
/*-------------------------------------------------------------------------*/
extern BOOL X25Pm_SelectMachineWithNcci
       (NCCI                 Ncci);
/*-------------------------------------------------------------------------*/
extern void X25Pm_DestroyAllMachines(void);
/*-------------------------------------------------------------------------*/
extern USHORT X25Pm_CheckFacilityToMaxValues
       ( X25T_Facility       *X25_Facility,
         X25T_NcpiTestMode   NcpiTestMode
       );
/*-------------------------------------------------------------------------*/
extern void X25Pm_OverwritePmLocalFacilitys
       (X25T_Facility        *X25_Facility);
/*-------------------------------------------------------------------------*/
extern void X25Pm_ScanHandle(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_DlDataConf(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlEstablishResp(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlReadyReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlResetReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_DlDataInd(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlDataReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlReleaseReq(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_NlEstablishReq(void);
/*-------------------------------------------------------------------------*/
extern USHORT X25Pm_GetCountLivingPMachine(void);
/*-------------------------------------------------------------------------*/
extern void X25Pm_PvcCallReq(void);

#endif /* X25 */

#endif /* _X25PM_H */
