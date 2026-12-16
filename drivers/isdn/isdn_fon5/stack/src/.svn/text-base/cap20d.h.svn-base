/*---------------------------------------------------------------------------*\

 * $Id: cap20d.h 1.42 2006/01/30 16:20:04Z strevisany Exp $

 * $Log: cap20d.h $
 * Revision 1.42  2006/01/30 16:20:04Z  strevisany
 * - Calllog wenn Troja aktiviert
 * Revision 1.41  2005/08/25 08:43:19Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.40  2005/08/19 07:32:49Z  strevisany
 * Revision 1.39  2003/12/08 12:11:11Z  klinde
 * Fix: HOLD_IND wird verzögert bis B-Kanal abgebaut ist
 * Revision 1.38  2002/09/06 11:47:05Z  klinde
 * - KL: TROJA incl. Overlap Sending & Call Forwarding
 * Revision 1.37  2002/06/10 12:03:06Z  klinde
 * - KL: neue TROJA Implementation
 * Revision 1.36  2001/11/09 14:27:02Z  mplein
 * -MP: Prototyp CAP_MgtFinitPLCI(p)
 * Revision 1.35  2001/06/07 11:15:06Z  broesicke
 * _cap20_appl für M3 angepasst
 * Revision 1.34  2000/11/16 12:17:04Z  HJOrtmann
 * - HJO: FacilityWakeupRequest Support für C2/C4 (first try)
 * Revision 1.33  2000/10/26 11:25:02Z  MPommerenke
 * - MaPom: Syntax
 * Revision 1.32  2000/10/25 14:15:11Z  HJOrtmann
 * - HJO: Powermanagement
 * Revision 1.31  2000/07/10 14:22:45Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.30  2000/02/22 14:59:28Z  HJOrtmann
 * Revision 1.28  1999/12/02 13:19:13Z  MPommerenke
 * - MaPom: funktionsname CAPI_RELEASE ---> __CAPI_RELEASE
 * Revision 1.27  1999/11/08 16:36:05Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.26  1999/06/09 12:01:59Z  HJOrtmann
 * - HJO/MaPom: weiter für C4
 * Revision 1.25  1999/06/08 16:05:25  HJOrtmann
 * - HJO: ListenReq Parameter für mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.24  1999/06/08 12:45:02  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.23  1999/06/01 12:43:04  HJOrtmann
 * - HJO/MaPom: AT_C Unterstüzung
 * Revision 1.22  1999/05/04 13:19:57  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.21  1999/01/06 10:35:37  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.20  1998/12/03 10:56:38  HJOrtmann
 * - HJO: CAP_DIsAnyPLCIInUse immer deklarieren
 * Revision 1.19  1998/10/12 15:30:48  HJOrtmann
 * - HJO/KL: D3->CAPI Parameter lokal halten
 * Revision 1.18  1998/10/06 13:53:55  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.17  1997/12/12 13:25:18  HJOrtmann
 * - HJO: Resume integriert
 * Revision 1.16  1997/10/24 09:46:08  hjortmann
 * - HJO: VCOMM Unterstützung
 * Revision 1.15  1997/08/22 13:37:15  HJOrtmann
 * - HJO/MaPom: Änderungen für S10 (demnächst auch S3/4)
 * Revision 1.14  1997/05/07 13:44:34  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.13  1997/05/05 14:42:50  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.12  1997/01/14 16:25:41  HJORTMANN
 * - HJO: statt D3_BCh lieber CAP_PLCIBCHAN benutzen
 * Revision 1.11  1996/10/17 18:25:51  HJORTMANN
 * - HJO: Messages DL_(DE)AKT_REQ erhalten BChan als zus„tzlichen Parameter
 * Revision 1.10  1996/09/17 10:25:50  HJORTMANN
 * - HJO/MaPom : Integration GSM (M1 Festnetz) erster Schritt
 * Revision 1.9  1996/09/13 12:30:06  HJORTMANN
 * - HJO/JOSH: D3_Initiator --> CAPID (keine D3 variable)
 * Revision 1.8  1996/09/09 10:48:36  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.7  1996/09/05 17:53:04  HJORTMANN
 * - HJO: capi20 included
 * Revision 1.6  1996/07/23 10:09:37  HJORTMANN
 * - KL/HJO: CAPI20_ONLY erm”glicht
 * Revision 1.5  1996/06/10 10:32:18  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine B3_Enqueue Funktionsreferenz mehr
 * Revision 1.4  1996/04/17 10:49:27  HJORTMANN
 * -HJO: PLCI/NCCI erhalten ja eigenes adr-Feld (mehrere NCCIs pro PLCI)
 * Revision 1.3  1996/04/16 13:11:11  DFRIEDEL
 * - Diego, HJO: Einfhrung Broadcasting von ConnectIndications durch neue
 *               _cap20_plci Struktur, die eine Abbildung eines D3-plcis
 *               auf mehrere ApplIds zul„át
 * Revision 1.1  1996/03/08 16:21:39  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _CAP20D_H_
#define _CAP20D_H_

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#include "capi20.h"
#include "cap20_pr.h"
#include "map11_20.h"
#include "dconsts.h"
#if defined (TROJA)
#include "manu.h"
#endif

typedef enum {
    CAP_PLCI_STATE_0,
    CAP_PLCI_STATE_1,
    CAP_PLCI_STATE_2,
    CAP_PLCI_STATE_3,
    CAP_PLCI_STATE_4,
    CAP_PLCI_STATE_5,
    CAP_PLCI_STATE_6,
    CAP_PLCI_STATE_ACT,
    CAP_PLCI_STATE_HELD,
    CAP_PLCI_STATE_RES
} CAP_PLCISTATE;



#if defined(FACILITY_AWAKE_REQUEST)
typedef struct {
    BYTE	CalledPartyNumber[28];
    _cdword	CIPmask;
} AwakeRequestParamsT;
#endif


typedef struct __cap20_appl {
    _cword          ApplId;
    BOOL            inuse;
    _cdword         InfoMask[D_MAXCHANNEL];
#   if defined(SUPPL_SERVICES)
    _cdword         NotificationMask[D_MAXCHANNEL];
#   endif
    _cdword         CIPmask[D_MAXCHANNEL];
    _cdword         CIPmask2[D_MAXCHANNEL];
    int             CIP;  /* temporär genutzt */
#   if defined(TROJA)
    int             TrojaFlag;
#   endif
#   if !defined (CAPI20_ONLY)
    CA_MAP_IDstruct Map11_20Data;
#   endif
#   if defined(MOBILE) || defined(AT_C) || defined(M3)
#   if (D_MAXCHANNEL != 1)
#   error not implemented
#   endif
     _cdword        GSMServiceMask;
#   endif /*-- #if defined(MOBILE) --*/
#   if defined(FACILITY_AWAKE_REQUEST)
#   define MAX_FACILITY_AWAKE_PARAMS 20
    AwakeRequestParamsT AwakeRequestParams[D_MAXCHANNEL][MAX_FACILITY_AWAKE_PARAMS];
#   endif /*--- #if defined (FACILITY_AWAKE_REQUEST) ---*/
} _cap20_appl;

typedef struct __cap20_plci {
    _cdword         ApplAdr;
    _cap20_proto    Protocol;
    BOOL            fAlertSend;
    unsigned        numAppls;
    _cap20_appl     **pAppl;
    _cap20_appl     *pActAppl;          /*----- dieser Appl geh”rt der PLCI -----*/
    CAP_PLCISTATE   *States;
    CAP_PLCISTATE   *ActState;          /*----- PLCI State -----*/
    BCHAN           BChan;
    BOOL            Initiator;
    void            *DiscPending;
    int             Interface;
    BCHAN           DChan;
#   if defined(_transputer)
    void            *PreparedNCCI;
#   endif
#   if defined (GSM)
    unsigned int IsMobile;
#   endif
#   if defined (TROJA)
    BYTE            TROJA_CalledPartyNumber[TROJA_MAX_NUM_LENGTH];
    BYTE            TROJA_CallingPartyNumber[TROJA_MAX_NUM_LENGTH];
	_cword			TROJA_CIPValue;
	unsigned long 	TROJA_Duration;
	_cword			TROJA_Direction;
#   endif
#   if defined (HOLD)
    int32           HoldPending;
#   endif
} _cap20_plci;

extern _cap20_plci  *CAP20_P;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define CAP_PLCIAdr(p)                          CAP20_P[p].ApplAdr
#define CAP_PLCIProtocol(p)                     (&CAP20_P[p].Protocol)
#define CAP_PLCINumAppls(p)                     CAP20_P[p].numAppls
#define CAP_PLCIStates(p)                       CAP20_P[p].States
#define CAP_PLCIpAppls(p)                       CAP20_P[p].pAppl
#define CAP_PLCIActAppl(p)                      CAP20_P[p].pActAppl
#define CAP_PLCIActState(p)                     CAP20_P[p].ActState
#define CAP_PLCIBChan(p)                        CAP20_P[p].BChan
#define CAP_PLCIAlertSend(p)                    CAP20_P[p].fAlertSend
#define CAP_PLCIInitiator(p)                    CAP20_P[p].Initiator
#define CAP_PLCIDiscPending(p)                  CAP20_P[p].DiscPending
#define CAP_PLCIHoldPending(p)                  CAP20_P[p].HoldPending
#define CAP_PLCIIsMobile(p)                     CAP20_P[p].IsMobile
#define CAP_PLCIInterface(p)                    CAP20_P[p].Interface
#define CAP_PLCIDChan(p)                        CAP20_P[p].DChan
#define CAP_PLCIPreparedNCCI(p)                 CAP20_P[p].PreparedNCCI
#define CAP_PLCICalledPartyNumber(p)            CAP20_P[p].TROJA_CalledPartyNumber
#define CAP_PLCICallingPartyNumber(p)           CAP20_P[p].TROJA_CallingPartyNumber
#define CAP_PLCITROJA_CIPValue(p)               CAP20_P[p].TROJA_CIPValue
#define CAP_PLCITROJA_Duration(p)               CAP20_P[p].TROJA_Duration
#define CAP_PLCITROJA_Direction(p)				CAP20_P[p].TROJA_Direction

#define CAP_PLCIpApplbyI(p,i)                   CAP20_P[p].pAppl[i]
#define CAP_PLCIApplIdbyI(p,i)                  CAP20_P[p].pAppl[i]->ApplId
#define CAP_PLCIStatebyI(p,i)                   CAP20_P[p].States[i]
#define CAP_PLCIApplInfoMaskbyI(p,i)            CAP20_P[p].pAppl[i]->InfoMask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplNotificationMaskbyI(p,i)    CAP20_P[p].pAppl[i]->NotificationMask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplCIPmaskbyI(p,i)             CAP20_P[p].pAppl[i]->CIPmask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplCIPmask2byI(p,i)            CAP20_P[p].pAppl[i]->CIPmask2[CAP_PLCIInterface(p)]

#define CAP_PLCIApplId(p)                       CAP_PLCIActAppl(p)->ApplId
#define CAP_PLCIState(p)                        (*CAP20_P[p].ActState)
#define CAP_PLCIApplInfoMask(p)                 CAP_PLCIActAppl(p)->InfoMask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplNotificationMask(p,i)       CAP_PLCIActAppl(p)->NotificationMask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplCIPmask(p)                  CAP_PLCIActAppl(p)->CIPmask[CAP_PLCIInterface(p)]
#define CAP_PLCIApplCIPmask2(p)                 CAP_PLCIActAppl(p)->CIPmask2[CAP_PLCIInterface(p)]

#define CAP_PLCIIsOwned(p)                      (CAP_PLCIActAppl(p) != 0)
#define CAP_PLCIIsOwningAppl(p,i)               (CAP_PLCIActAppl(p) == CAP_PLCIpApplbyI(p,i))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void     CAP_MgtFinitPLCI(PLCI p);
extern void     CAP_DREQHandler(_cmsg *cmsg);
extern void     CAP_DRESPHandler(_cmsg *cmsg);
extern _cword   CAP_DCheckPLCI(PLCI plci, CAP_PLCISTATE *state, _cword ApplId);
extern void     CAP_DHandler(USHORT Msg, int32 Param, int32 Param2, int32 Interface);
extern PLCI     CAP_DGetPLCI(BCHAN BCh);
extern void     CAP_DFinitPLCI(PLCI p);
extern void     CAP_DDoDisconnectResponse(PLCI plci);
extern BOOL     CAP_DIsAnyPLCIInUse(void);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define CAP_GetPLCIFromCmsg(cmsg)   (PLCI)(((((_cword)(cmsg->adr.adrPLCI) >> 8) & 0xFF) - 1))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void __CAPI_RELEASE (_cap20_appl *pAppl);


#ifdef __cplusplus
}
#endif

#endif
