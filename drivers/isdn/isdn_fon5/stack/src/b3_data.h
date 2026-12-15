/*---------------------------------------------------------------------------*\

 * $Id: b3_data.h 1.20 2004/06/02 07:57:27Z MPlein Exp $

 * $Log: b3_data.h $
 * Revision 1.20  2004/06/02 07:57:27Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.19  2003/02/13 14:49:50Z  Mplein
 * -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
 * Revision 1.18  2000/08/24 08:09:41Z  HJOrtmann
 * - HJO/MP: Bugfix B3 verzˆgertes Aktivieren
 * Revision 1.17  2000/08/11 10:51:04Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.16  2000/08/02 08:53:29Z  HJOrtmann
 * - HJO: f¸r C4: 4 LCNs
 * Revision 1.15  2000/06/28 09:30:11Z  HJOrtmann
 * - HJO/MP: B3 verzˆgert AKT_REQ mit potentiellem
 *           Protokollumsetzen bis zum sauberen Abbau
 * Revision 1.14  2000/02/02 14:48:50Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.13  1999/11/09 09:27:12Z  HJOrtmann
 * - HJO: weniger warnings
 * Revision 1.12  1999/09/06 13:10:44Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.11  1999/06/11 09:21:04  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.10  1998/03/02 17:15:16  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.9  1998/01/16 15:25:06  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.8  1996/12/12 12:54:34  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.7  1996/10/24 12:24:23  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.6  1996/10/18 14:31:50  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.5  1996/09/25 16:24:59  HJORTMANN
 * - HJO/JOSH: T1 Konstanten
 * Revision 1.4  1996/09/05 17:54:02  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.3  1996/09/05 12:06:53  HJORTMANN
 * - HJO/JOSH: Parameter ApplId wurde bei NCCIAlloc nicht benutzt
 * Revision 1.2  1996/07/18 16:39:56  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.1  1996/03/08 16:21:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B3_H
#define _B3_H

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

#include "bconsts.h"
#include "basetype.h"
#include "messages.h"
#include "cap20_pr.h"
#include "li.h"
#include "e1.h"

# define B3_MAXHEADERLEN    2 /* max. len of E3-Header incl. adresses */

#if defined(T1)
# define B3_MAXLCHANNEL     1
#elif defined(C4)
# define B3_MAXLCHANNEL     10
#else
# define B3_MAXLCHANNEL     4
#endif

/* B3_MAXHEADER darf nicht fÅr X25-Frames verwendet werden, d.h. die */
/* X25 speichert ihre Header selbst */
#if defined(T1)
# define B3_MAXHEADER       (2 * (MAX_BDATA_SLOTS_TX + MAX_BDATA_SLOTS_RX))
#else /* defined(T1) */
# define B3_MAXHEADER       (MAX_BDATA_SLOTS_TX + MAX_BDATA_SLOTS_RX)
#endif /* defined(T1) */

/*----- max. Anzahl unterstÅtzter logischer B-KanÑle -----*/
#define B3_MAX_NCCI         (B_MAXCHANNEL * B3_MAXLCHANNEL)

/* signalisiert, da· noch kein B3_NCCIAlloc() stattgefunden hat */
#define B3_NCCI_NOT_ALLOCATED   0xffff
/*---------------------------------------------------------------------------*\
 * Datenstruktur fÅr Daten pro physikalischem B-Kanal (pro BCHAN)
 * (indiziert durch Typ B3DATA)
\*---------------------------------------------------------------------------*/
typedef struct {
    BYTE        abHeader [B3_MAXHEADERLEN];
    USHORT      usHeaderLen;    /*----- used data length ---*/
    BDATA       BData;          /*----- slot data handle -----*/
    int         B2Handle;
    BOOL        fInUse;         /*----- is entry in use ----*/
    NCCI        Ncci;
    int         MsgConnectionNumber;
} B3_MSGDATA;

#define B3_MSGACCESS(x)         pB3MSGDATA = (&pB3DATA->MsgData[x])
#define B3_MsgHeader            pB3MSGDATA->abHeader
#define B3_MsgHeaderLen         pB3MSGDATA->usHeaderLen
#define B3_MsgBData             pB3MSGDATA->BData
#define B3_B2Handle             pB3MSGDATA->B2Handle
#define B3_MsgInUse             pB3MSGDATA->fInUse
#define B3_MsgNcci              pB3MSGDATA->Ncci
#define B3_MsgConnectionNumber  pB3MSGDATA->MsgConnectionNumber
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(T90)
typedef struct {
        LI      Header;
        int32   P1;
        int32   P2;
} B3_T90PendingDataB3ReqParams;

#endif /* defined(T90) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FAX)
typedef struct
{
    /* Damit die Datenpakete dynamisch erzeugen kînnen */
    LI                       ListenInfo;
    /* Handle der Ebene 3 fÅr Confirmation speichern */
    B3DATA                   TxHandle;
} TB3_FaxPendingFrames;
#endif /* defined(FAX) */
/*---------------------------------------------------------------------------*\
 * Datenstruktur von B3 (NCCI - UNABHéNGIG)
 * (indiziert durch Typ BCHAN)
\*---------------------------------------------------------------------------*/
typedef struct {
    MSG                Msg;
    BCHAN              BChan;
    int32              usParam1;
    int32              Param2;
#   if defined(T90)
    B3_T90PendingDataB3ReqParams        PendingReq;
    B3_T90PendingDataB3ReqParams        PendingConf;
    BOOL               EstablishPending;
    int                T90CountPendingReq;
#   endif
#   if defined(FAX)
    TB3_FaxPendingFrames  *FaxTxPendingFrames;
    TB3_FaxPendingFrames  *FaxTxBusyFrame;
    E1_RX_INFO         FaxRxBusyFrameRxInfo;
    B3DATA             FaxRxBusyFrameHandle;
#   endif /* defined(FAX) */
    BOOL               DeactPending;
    BOOL               ActPending;
    BOOL               ActEstablishPending;
    int32              ActPendingParam1;
    int32              ActEstablishPendingParam1;
    int32              ConnectionNumber;
    B3_MSGDATA         MsgData[B3_MAXHEADER+1];    /* 0: not used */
    _cap20_B3Protocol  Protokoll;
} B3_DATA;
extern  B3_DATA         *pB3DATA;
extern  B3_DATA         _B3_Data[B_MAXCHANNEL];
#if defined(X31)
extern B3_DATA          _B3_DataX31[B_MAXX31CHANNEL];
#endif
#if defined(DTRANSP_OVER_B)
extern B3_DATA          _B3_DataDOverB[B_MAX_DTRANSP_CHANNEL];
#endif /* defined(DTRANSP_OVER_B) */
#if defined(X31) || defined(DTRANSP_OVER_B)
extern B3_DATA *B3_Access
       (BCHAN                BChan);
#define B3_ACCESS(x)             pB3DATA = B3_Access(x)
#else /* defined(X31) || defined(DTRANSP_OVER_B) */
#define B3_ACCESS(x)             pB3DATA = (&_B3_Data[x])
#endif /* defined(X31) || defined(DTRANSP_OVER_B) */
#define B3_Msg                   pB3DATA->Msg
#define B3_Param1                pB3DATA->usParam1
#define B3_Param2                pB3DATA->Param2
#define B3_BChan                 pB3DATA->BChan
#define B3_Protokoll             pB3DATA->Protokoll
#define B3_T90PendingReq         pB3DATA->PendingReq
#define B3_T90PendingConf        pB3DATA->PendingConf
#define B3_T90EstablishPending   pB3DATA->EstablishPending
#define B3_T90CountPendingReq    pB3DATA->T90CountPendingReq
#define B3_ConnectionNumber      pB3DATA->ConnectionNumber
#define B3_DeactPending          pB3DATA->DeactPending
#define B3_ActPending            pB3DATA->ActPending
#define B3_ActPendingParam1      pB3DATA->ActPendingParam1
#define B3_ActEstablishPending   pB3DATA->ActEstablishPending
#define B3_ActEstPendingParam1   pB3DATA->ActEstablishPendingParam1
#if defined(FAX)
#define B3_FaxTxPendingFrames    pB3DATA->FaxTxPendingFrames
#define B3_FaxTxBusyFrame        pB3DATA->FaxTxBusyFrame
#define B3_FaxRxBusyFrameRxInfo  pB3DATA->FaxRxBusyFrameRxInfo
#define B3_FaxRxBusyFrameHandle  pB3DATA->FaxRxBusyFrameHandle
#endif /* defined(FAX) */

typedef enum __B3NCCIState { NCCI_NotAllocated = 0,
                             NCCI_Connected,
                             NCCI_InEstablish,
                             NCCI_InRelease
                           } _B3NCCIState;

#define B3M_ConnectionIncNumber()  B3_ConnectionNumber += 0x10000
#define B3M_BuildConnectionIdentifier(Number, Proto) (int32)((Number | Proto))
#define B3M_ConnectionIdentifier \
        B3M_BuildConnectionIdentifier(B3_ConnectionNumber, B3_Protokoll)
/*---------------------------------------------------------------------------*\
 * Datenstruktur fÅr transaktions-individuelle Daten (pro NCCI)
 * (indiziert durch Typ NCCI)
\*---------------------------------------------------------------------------*/
typedef struct  {
    _B3NCCIState    InUse;
    BCHAN           BChan;      /* Verweis auf physikalischen B-Kanal */
} B3_NCCI;
extern  B3_NCCI                 _B3_NCCI[B3_MAX_NCCI];

#define B3_NCCI_Used(ncci)      (_B3_NCCI[ncci].InUse)
#define B3_NCCI_BChan(ncci)     (_B3_NCCI[ncci].BChan)

#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */
#endif
