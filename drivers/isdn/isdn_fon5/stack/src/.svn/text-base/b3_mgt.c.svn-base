/*---------------------------------------------------------------------------*\

 * $Id: b3_mgt.c 1.28 2004/06/02 07:57:29Z MPlein Exp $

 * $Log: b3_mgt.c $
 * Revision 1.28  2004/06/02 07:57:29Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.27  2004/04/27 12:38:34Z  klinde
 * Änderungen für Linux-Umgebung
 * Revision 1.26  2003/11/04 09:14:45Z  Mplein
 * -MP: Debugs defaultmäßig aus!
 * Revision 1.25  2003/02/17 11:49:15Z  Mplein
 * -MP: Assert entfernt
 * Revision 1.24  2003/02/13 14:50:21Z  Mplein
 * -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
 * Revision 1.23  2001/08/30 16:17:12Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.22  2001/06/07 07:41:08Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.21  2001/05/31 11:41:05Z  mplein
 * -MP/NP: 2 Controller für ATM
 * Revision 1.20  2001/05/08 15:36:56Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.19  2000/02/02 14:48:51Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.18  1999/09/06 13:10:46Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.17  1999/08/02 12:02:07Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.16  1999/03/02 13:02:02  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.15  1998/11/20 13:19:41  HJOrtmann
 * - MP: Berücksichtigung neues B3 Protokoll FritzServer
 * Revision 1.14  1998/03/02 17:15:17  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.13  1997/12/19 11:41:12  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.12  1997/10/28 17:18:19  hjortmann
 * - HJO: Support of B3 Protocol MODEM
 * Revision 1.11  1997/01/30 14:59:50  HJORTMANN
 * - HJO: Žnderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.10  1996/10/24 12:24:24  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit Parameterbergabe
 * Revision 1.9  1996/09/27 10:44:21  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.8  1996/09/18 15:05:27  HJORTMANN
 * - HJO/MP: zentrale QueueOp benutzen
 * Revision 1.7  1996/09/05 17:54:15  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht ben”tigt
 * Revision 1.6  1996/07/25 17:10:41  HJORTMANN
 * - HJO: ncpi handling unter CAPI Kontrolle
 * Revision 1.5  1996/07/24 16:32:59  HJORTMANN
 * - HJO: Support von T30Ext. und 'neue' T30 B3 Schnittstelle
 * Revision 1.4  1996/06/10 10:28:01  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Aufruf Faxfunktionen der E1
 * Revision 1.3  1996/04/16 17:13:26  HJORTMANN
 * -HJO: PICO bersetzbar (weniger Code)
 * Revision 1.2  1996/03/12 16:52:56  Diego
 * - Diego: !defined (FAX) angepaát
 * Revision 1.1  1996/03/08 16:21:32  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "queues.h"
#include "b3_queue.h"
#include "b3_data.h"
#include "bdata.h"
#include "cap20_pr.h"
#include "cap20d.h"
#include "b3_mgt.h"
#include "b3_t30.h"
#include "b3_irq.h"
#include "err20.h"
#include "critical.h"
#include "x25.h"
#include "e1.h"
#include "b2.h"
#include "patch.h"
#include "mem_sub.h"
#include "listen.h"
#include "analog.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
/* Hier entscheiden, ob Debugs gewünscht sind. Default = 0 */
#define CDebugFaxAccess  0
#else /* (! defined(NDEBUG)) */
/* Immer auf 0 lassen. ---> Finger weg! */
#define CDebugFaxAccess  0
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CDebugFaxAccess
#include "debug.h"
#endif /* CDebugFaxAccess */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T90)
static BYTE FLAGSFromCAPIToT70(USHORT f) {
    register BYTE erg;
    erg = (BYTE) ((f & CAPI_MORE_BIT) ? T70_MORE_BIT : 0);
    if (f & CAPI_QUAL_BIT ) erg |= T70_QUAL_BIT;
    return erg;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PPPoEther)
BYTE *B3_PPPoEGetLastRemoteNcpi
       ( BCHAN               BChan,
         BOOL                Destroy
       )
{
    B3_DATA         *pB3DATA;

    B3_ACCESS(BChan);
    if (B3_Protokoll != CAP20_B3_PPPOE)
    {
        return (BYTE *) "";
    }
    return B2_PPPoEGetLastRemoteNcpi(BChan, Destroy);
}
#endif /* defined(PPPoEther) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PPPoEther)
USHORT B3_PPPoESetNcpi
       ( BCHAN               BChan,
         PBYTE               Ncpi,
         USHORT              Reason
       )
{
    B3_DATA         *pB3DATA;

    B3_ACCESS(BChan);
    if (B3_Protokoll != CAP20_B3_PPPOE)
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    return B2_PPPoESetNcpi(BChan, Ncpi, Reason);
}
#endif /* defined(PPPoEther) */
/*---------------------------------------------------------------------------*\
 * return : INF_NoError
 *          ERR_B3ProtocolNotSupported
 *          ERR_B3ProtocolParameterNotSupported (X25_ProtocolActivate)
\*---------------------------------------------------------------------------*/
USHORT B3_ProtocolActivate
       ( BCHAN                BChan,
         _cap20_B3Protocol    B3Proto,
         _cap20_protoB3Params *B3Params __attribute__((unused)),
         int                  MaxBlkSize __attribute__((unused))
       )
{
#   if defined(X25)
    USHORT                    RetVal;
#   endif
    B3_DATA                   *pB3DATA;

    switch (B3Proto)
    {
#       if defined(T90)
        case CAP20_B3_T90 :
#       endif
#       if defined(X25)
        case CAP20_B3_AVMFRITZSERVER :
        case CAP20_B3_X25 :
        case CAP20_B3_X25DCE :
            RetVal = X25_ProtocolActivate
                     (BChan, B3Proto, &B3Params->p_X25, MaxBlkSize);
            if (B3Proto == CAP20_B3_X25DCE)
            {
                B3Proto = CAP20_B3_X25;
            }
            if (RetVal != INF_NoError)
            {
                return RetVal;
            }
            break;
#       endif /* X25 */
#       if defined(FAX) || defined(PCMROUTER_FAX)
        case CAP20_B3_T30 :
        case CAP20_B3_T30Ext :
            break;
#       endif
#       if defined (MODEM) || defined(PCMROUTER_CLEARCHANNEL)
        case CAP20_B3_MODEM:
            break;
#       endif
#       if defined(PPPoEther)
        case CAP20_B3_PPPOE:
            break;
#       endif
        case CAP20_B3_Nul :
            break;
        default :
            return ERR_B3ProtocolNotSupported;
    }

    if (BChan != UNDEF_BCHAN)
    {
        B3_ACCESS(BChan);
        B3_Protokoll = B3Proto;
    }
    return INF_NoError;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cap20_B3Protocol B3_GetProtocol (BCHAN BChan) {
    B3_DATA         *pB3DATA;
    if (BChan == UNDEF_BCHAN)
       return CAP20_B3_Nul;
    B3_ACCESS(BChan);
    return B3_Protokoll;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FAX)
void B3_FaxRxBufferFinish
     ( unsigned int          BChan,
       unsigned int          Length
     )
{
    B3_DATA                  *pB3DATA;
    B3_MSGDATA               *pB3MSGDATA;

    B3_ACCESS(BChan);
    #if CDebugFaxAccess
    CA_PRINTF
    ( "[%x]B3_FaxRxBufferFinish: enter B3Handle=%x Length=%x", BChan,
      B3_FaxRxBusyFrameHandle, Length
    );
    #endif /* CDebugFaxAccess */
    /* Hat Fax schon einen Buffer in Benutzung ? */
    if (B3_FaxRxBusyFrameHandle == UNDEF_B3DATA)
    {
        #if CDebugFaxAccess
        CA_PRINTF("[%x]B3_FaxRxBufferFinish: leave", BChan);
        #endif /* CDebugFaxAccess */
        return;
    }
    if (B3_FaxRxBusyFrameRxInfo.RealRxLength != NULL)
    {
        *(B3_FaxRxBusyFrameRxInfo.RealRxLength) = Length;
    }
    if (B3_FaxRxBusyFrameRxInfo.TotalRxLength != NULL)
    {
        *(B3_FaxRxBusyFrameRxInfo.TotalRxLength) = Length;
    }
    B3_MSGACCESS(B3_FaxRxBusyFrameHandle);
    #if CDebugFaxAccess
    CA_PRINTF
    ("[%x]B3_FaxRxBufferFinish: CapiHandle=%x", BChan, B3_MsgBData);
    #endif /* CDebugFaxAccess */
    if (B3_MsgBData != UNDEF_BDATA)
    {
        if (Length == 0)
        {
            #if CDebugFaxAccess
            CA_PRINTF
            ( "[%x]B3_FaxRxBufferFinish: NlInvalDataInd, CapiHandle=%x",
              BChan, B3_MsgBData
            );
            #endif /* CDebugFaxAccess */
            B3Qu_ToCapi(NL_INVAL_DATA_IND, B3_MsgBData, 0);
            #if CDebugFaxAccess
            CA_PRINTF
            ( "[%x]B3_FaxRxBufferFinish: Free B3Handle=%x",
              BChan, B3_FaxRxBusyFrameHandle
            );
            #endif /* CDebugFaxAccess */
            B3_MgtFreeEntry(B3_BChan, B3_FaxRxBusyFrameHandle);
        }
        else
        {
            #if CDebugFaxAccess
            CA_PRINTF
            ( "[%x]B3_FaxRxBufferFinish: NlDataInd, CapiHandle=%x",
              BChan, B3_MsgBData
            );
            #endif /* CDebugFaxAccess */
            BDATA_SetFlags(B3_MsgBData, 0);
            B3Qu_ToCapi
            (NL_DATA_IND, B3_MsgBData, B3_FaxRxBusyFrameHandle);
            B3_MsgBData = UNDEF_BDATA;
        }
    }
    else
    {
        #if CDebugFaxAccess
        CA_PRINTF
        ( "[%x]B3_FaxRxBufferFinish: Free B3Handle=%x",
          BChan, B3_FaxRxBusyFrameHandle
        );
        #endif /* CDebugFaxAccess */
        B3_MgtFreeEntry(B3_BChan, B3_FaxRxBusyFrameHandle);
    }
    B3_FaxRxBusyFrameHandle = UNDEF_B3DATA;
    #if CDebugFaxAccess
    CA_PRINTF("[%x]B3_FaxRxBufferFinish: leave", BChan);
    #endif /* CDebugFaxAccess */
}
#endif /* defined(FAX) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FAX)
void *B3_FaxRxBufferRequest
      ( unsigned int         BChan,
        unsigned int         *Length
      )
{
    B3_DATA                  *pB3DATA;
    BDATA                    BDataHandle;
    BOOL                     HeaderStoredInLayer3;

    B3_ACCESS(BChan);
    #if CDebugFaxAccess
    CA_PRINTF("[%x]B3_FaxRxBufferRequest: enter", BChan);
    #endif /* CDebugFaxAccess */
    /* Hat Fax schon einen Buffer in Benutzung ? */
    B3_FaxRxBufferFinish(BChan, B3_FaxRxBusyFrameRxInfo.RestByteLimitRx);
    B3_FaxRxBusyFrameHandle = B3_RxIrqHandler
                              ( BChan, NULL, 0, &BDataHandle,
                                &HeaderStoredInLayer3,
                                &B3_FaxRxBusyFrameRxInfo, B3_NCCIGet(BChan)
                              );
    *Length = B3_FaxRxBusyFrameRxInfo.RestByteLimitRx;
    if (B3_FaxRxBusyFrameHandle == UNDEF_B3DATA)
    {
        #if CDebugFaxAccess
        CA_PRINTF("[%x]B3_FaxRxBufferRequest: leave NULL", BChan);
        #endif /* CDebugFaxAccess */
        return NULL;
    }
    #if CDebugFaxAccess
    CA_PRINTF
    ( "[%x]B3_FaxRxBufferRequest: leave Adr=%x Len=%x B3Handle=%x", BChan,
      B3_FaxRxBusyFrameRxInfo.NextRxAddress,
      B3_FaxRxBusyFrameRxInfo.RestByteLimitRx, B3_FaxRxBusyFrameHandle
    );
    #endif /* CDebugFaxAccess */
    return B3_FaxRxBusyFrameRxInfo.NextRxAddress;
}
#endif /* defined(FAX) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FAX)
static void B3_FaxFreeTxBusyFrame
       (unsigned int         BChan)
{
    B3_DATA                  *pB3DATA;
    B3_MSGDATA               *pB3MSGDATA;

    B3_ACCESS(BChan);
    #if CDebugFaxAccess
    CA_PRINTF
    ("[%x]B3_FaxFreeTxBusyFrame:VwStrukt=%x", BChan, B3_FaxTxBusyFrame);
    #endif /* CDebugFaxAccess */
    if (B3_FaxTxBusyFrame == NULL)
    {
        return;
    }
    #if CDebugFaxAccess
    CA_PRINTF
    ( "[%x]B3_FaxFreeTxBusyFrame: B3Handle=%x", BChan,
      B3_FaxTxBusyFrame->TxHandle
    );
    #endif /* CDebugFaxAccess */
    B3_MSGACCESS(B3_FaxTxBusyFrame->TxHandle);
    info(B3_MsgInUse);
    if (B3_MsgInUse)
    {
        #if CDebugFaxAccess
        CA_PRINTF
        ( "[%x]B3_FaxFreeTxBusyFrame:NL_DATA_CONF->CapiHandle=%x", BChan,
          B3_MsgBData
        );
        #endif /* CDebugFaxAccess */
        /* Confirmation des alten Frames an OS-Lib */
        B3Qu_ToCapi(NL_DATA_CONF, B3_MsgBData, 0);
        /* Alten Handle wegwerfen */
        B3_MgtFreeEntry(B3_BChan, B3_FaxTxBusyFrame->TxHandle);
    }
    #if CDebugFaxAccess
    CA_PRINTF
    ("[%x]B3_FaxFreeTxBusyFrame:Free(%x)", BChan, B3_FaxTxBusyFrame);
    #endif /* CDebugFaxAccess */
    /* Verwaltungsstruktur freigeben */
    MEM_SubFree(NULL, B3_FaxTxBusyFrame);
    B3_FaxTxBusyFrame = NULL;
}
#endif /* defined(FAX) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FAX)
void B3_FaxFreePendingFrames
     (unsigned int           BChan)
{
    B3_DATA                  *pB3DATA;

    B3_ACCESS(BChan);
    #if CDebugFaxAccess
    CA_PRINTF("[%x]B3_FaxFreePendingFrames enter", BChan);
    #endif /* CDebugFaxAccess */
    B3_FaxRxBufferFinish(BChan, 0);
    B3_FaxFreeTxBusyFrame(BChan);
    for (;;)
    {
        /* Hole das erste wartende DataB3Req aus der Queue */
        B3_FaxTxBusyFrame = Liste_RemoveFirst(&B3_FaxTxPendingFrames);
        if (B3_FaxTxBusyFrame == NULL)
        {
            #if CDebugFaxAccess
            CA_PRINTF("[%x]B3_FaxFreePendingFrames leave", BChan);
            #endif /* CDebugFaxAccess */
            return;
        }
        B3_FaxFreeTxBusyFrame(BChan);
    }
}
#endif /* defined(FAX) */
/*-------------------------------------------------------------------------*\
 * Stateprfung entf„llt bis zu dem Zeitpunkt wo Fehler auftritt.
 * Sind die Listen leer (nach Flush/Disconnect) gibt es sowie keine Daten.
\*-------------------------------------------------------------------------*/
#if defined(FAX)
void *B3_FaxTxRequest
      ( unsigned int         BChan,
        unsigned int         *Length
      )
{
    B3_DATA                  *pB3DATA;
    B3_MSGDATA               *pB3MSGDATA;
    BYTE _far                *Buffer;

    B3_ACCESS(BChan);
    #if CDebugFaxAccess
    CA_PRINTF("[%x]B3_FaxTxRequest: enter", BChan);
    #endif /* CDebugFaxAccess */
    assert( (B3_Protokoll == CAP20_B3_T30)
            || (B3_Protokoll == CAP20_B3_T30Ext)
          );
    /* Hat Fax noch ein Handle in Benutzung */
    B3_FaxFreeTxBusyFrame(BChan);
    /* Hole das erste wartende DataB3Req aus der Queue */
    B3_FaxTxBusyFrame = Liste_RemoveFirst(&B3_FaxTxPendingFrames);
    if (B3_FaxTxBusyFrame == NULL)
    {
        /* Nichts mehr zu senden */
        *Length = 0;
        #if CDebugFaxAccess
        CA_PRINTF("[%x]B3_FaxTxRequest: leave NULL", BChan);
        #endif /* CDebugFaxAccess */
        return NULL;
    }
    /* Zugriff auf zu sendendes Frame */
    B3_MSGACCESS(B3_FaxTxBusyFrame->TxHandle);
    Buffer = BDATA_GetBlockTx(B3_MsgBData, Length);
    #if CDebugFaxAccess
    CA_PRINTF
    ( "[%x]B3_FaxTxRequest:leave VwStrukt=%x B3/CapiHandle=%x/%x Len=%x",
      BChan, B3_FaxTxBusyFrame, B3_FaxTxBusyFrame->TxHandle, B3_MsgBData,
      *Length
    );
    #endif /* CDebugFaxAccess */
    return Buffer;
}
#endif /* defined(FAX) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int B3_SendFrame(BCHAN BChan, BDATA BData) {
    B3_DATA         *pB3DATA;
    B3_MSGDATA  *pB3MSGDATA;
    B3DATA      B3Data;
#   if defined(FAX)
    TB3_FaxPendingFrames     *B3_FaxFrameInfo;
#   endif

    B3_ACCESS(BChan);
    B3Data = B3_MgtAllocEntry(BChan, BDATA_GetNCCI(BData));
    if (B3Data == UNDEF_B3DATA) return -1;
    B3_MSGACCESS (B3Data);
    /*----- welches Protokoll -----*/
    switch(B3_Protokoll) {
#       if defined(T90)
        case CAP20_B3_T90:
        case CAP20_B3_T70NL:
            B3_MsgHeader[0] = 0x01;
            B3_MsgHeader[1] = FLAGSFromCAPIToT70(BDATA_GetFlagsTx(BData));
            B3_MsgHeaderLen = 2;
            break;
#       endif
#       if defined(FAX)
        case CAP20_B3_T30:
        case CAP20_B3_T30Ext:
            B3_MsgBData = BData;
            B3_MsgHeaderLen = 0;
            /* Verwaltungsstruktur anfordern */
            B3_FaxFrameInfo = MEM_SubAlloc
                              (NULL, sizeof(TB3_FaxPendingFrames));
            if (B3_FaxFrameInfo == NULL)
            {
                /* Handle wieder freigeben */
                B3_MgtFreeEntry(BChan, B3Data);
                /* Fehler signalisieren */
                return 1;
            }
            /* Handle merken */
            B3_FaxFrameInfo->TxHandle = B3Data;
            #if CDebugFaxAccess
            CA_PRINTF
            ( "[%x]B3_SendFrame: VwStrukt=%x B3/CapiHandle=%x/%x",
              BChan, B3_FaxFrameInfo, B3_FaxFrameInfo->TxHandle, B3_MsgBData
            );
            #endif /* CDebugFaxAccess */
            /* An die Tx-Liste anh„ngen. Warten bis Fax sich meldet */
            Liste_Append(&B3_FaxTxPendingFrames, B3_FaxFrameInfo);
            return 0;
#       endif
        case CAP20_B3_Nul:
#       if defined(PPPoEther)
        case CAP20_B3_PPPOE:
#       endif
        default:
            B3_MsgHeaderLen = 0;
            break;
    }
    B3_MsgBData = BData;
    B3Qu_ToLayerB2 (DL_DATA_REQ, B3Data, B3M_ConnectionIdentifier);
    return 0;
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

