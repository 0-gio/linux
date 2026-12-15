/*---------------------------------------------------------------------------*\

 * $Id: x25_send.c 1.11 2006/02/16 18:00:47Z strevisany Exp $

 * $Log: x25_send.c $
 * Revision 1.11  2006/02/16 18:00:47Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.10  2001/01/23 10:18:14Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.9  2000/07/10 14:22:59Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.8  1999/09/06 13:10:54Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.7  1999/06/07 16:34:10  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.6  1998/01/16 15:26:26  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/04/24 12:45:37  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.4  1997/01/30 15:00:07  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.3  1996/09/27 10:44:29  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/07/24 17:42:28  DFRIEDEL
 * - Diego/MP: ErklÑrung fÅr MSVC-warnings (nur Kommentare)
 * Revision 1.1  1996/03/08 16:22:20  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include "bitmacro.h"
#include "x25_rmac.h"
#include "x25_send.h"
#include "x25_queu.h"
#include "critical.h"
#include "debug.h"
/*-------------------------------------------------------------------------*\
 * Eingangsparameter fÅr das Senden von Frames fÅr das Sendemodul.
 * Bzw.
 * RÅckgabeparameter, ob gesendet werden konnte.
\*-------------------------------------------------------------------------*/
X25TSd_Info                  X25Sd_Info;
/*-------------------------------------------------------------------------*\
 * Senden von maximal WindowSize IFrames (ggf. auch schon mal gesendete)
\*-------------------------------------------------------------------------*/
void X25Sd_SendNextIFrames
     (BOOL                  InclGesendete)
{
    X25TBu_Buffer           *X25Bu_Buffer;

    /* Wenn TxBusy, dann sofort einstellen */
    if (IsAnyBit1(X25VDm_RejOrRxrBusy, X25BDm_TxBusy))
    {
        return;
    }
    /* Erste Frame aus Tx-Liste selektieren */
    X25Bu_Buffer = Liste_SelectFirst(X25VDm_TxList);
    /* Wenn noch ein Frame vorhanden UND Windowsize nicht ausgeschîft */
    while ((X25Bu_Buffer != NULL) && (X25VDm_TxCount < X25VPm_TxWinSize))
    {
        /* Nur Data-Frame werden erneut gesendet */
        if (X25VBu_MsgTyp == X25C_Data)
        {
            /* Darf nicht erneut gesendet werden, es sei denn, der Caller */
            /* will es so (REJECT-Behandlung) */
            if ( (AreAllBits0(X25VBu_MsgInfo, X25BBu_Gesendet))
                 || InclGesendete
               )
            {
                /* Markiere als gesendet */
                SetBits(X25VBu_MsgInfo, X25BBu_Gesendet);
                /* Anzeigen, das eins mehr an B2 Åbergeben */
                X25VDm_TxCount++;
                X25VBu_PmDmConfState = X25CBu_B2ConfirmationNotReceived;
                EnterCritical();
                X25VDm_LastDataFrame = X25Bu_Buffer;
                LeaveCritical();
                /* an B2 Åbergeben */
                X25Qu_ToLayerDl( DL_DATA_REQ,
                                 (B3DATA) (void __far *)X25Bu_Buffer,
                                 B3M_ConnectionIdentifier
                               );
            }
        }
        /* nÑchstes Frame selektieren */
        X25Bu_Buffer = X25MBu_ListeSelectNext(X25Bu_Buffer);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static BOOL QueueInListAndSendIfNotBusy
            ( X25TBu_Buffer *X25Bu_Buffer,
              X25TBu_Buffer *(*SendList),
              BYTE           Machine
            )
{
    if (X25Bu_Buffer == NULL)
    {
        return FALSE;
    }
    X25VBu_MsgTyp = X25VSd_Cmd;
    /* Durch die ZUWEISUNG des Machinentypes wird das Bit X25CBu_Gesendet */
    /* automatisch gelîscht. */
    X25VBu_MsgInfo = Machine;
    Liste_Append(SendList, X25Bu_Buffer);
    if (X25VSd_Cmd == X25C_Data)
    {
        X25Sd_SendNextIFrames(FALSE);
    }
    else
    {
        /* Dieses Feld mu· per default in der PMachine immer */
        /* <X25CBu_B2ConfirmationNotReceived> sein. FÅr die RMachine */
        /* ist Feld undefiniert. */
        X25VBu_PmDmConfState = X25CBu_B2ConfirmationNotReceived;
        X25Qu_ToLayerDl( DL_DATA_REQ, (B3DATA) (void __far *)X25Bu_Buffer,
                         B3M_ConnectionIdentifier
                       );
    }
    return TRUE;
}
/*-------------------------------------------------------------------------*\
 * Senden der ersten maximal WindowSize - IFrames
\*-------------------------------------------------------------------------*/
void X25Sd_SendIFramesAgain(void)
{
    X25VDm_TxCount = 0;
    X25Sd_SendNextIFrames(TRUE);
}
/*-------------------------------------------------------------------------*\
 * Senden eines statischen Frames ReceiveNotReady, Reject oder Reset_Conf
\*-------------------------------------------------------------------------*/
void X25Sd_SendStatic(void)
{
    X25TBu_Buffer          *X25Bu_Buffer;

    if (X25VSd_Cmd == X25C_ResetConf)
    {
        X25Bu_Buffer = (X25TBu_Buffer *) &X25VDm_ResetConf;
    }
    else
    {
        /* Es ist ein ReceiveNotReady oder Reject */
        X25Bu_Buffer = (X25TBu_Buffer *) &X25VDm_RrRnrRej;
    }
    X25VBu_MsgTyp = X25VSd_Cmd;
    X25Qu_ToLayerDl( DL_DATA_REQ, (B3DATA) (void __far *)X25Bu_Buffer,
                     B3M_ConnectionIdentifier
                   );
}
/*-------------------------------------------------------------------------*\
 * Senden eines statischen Frames ReceiveReady
\*-------------------------------------------------------------------------*/
void X25Sd_SendStaticReceiveReady(void)
{
    X25TBu_Buffer          *X25Bu_Buffer;
    BOOL                     Senden;

    X25Bu_Buffer = (X25TBu_Buffer *) &X25VDm_RrRnrRej;
    X25VBu_MsgTyp = X25C_Rr;
    EnterCritical();
    /* Ist das letzte Datenframe noch nicht auf der Leitung ? */
    Senden = X25VDm_LastDataFrame == NULL;
    LeaveCritical();
    if (Senden)
    {
        /* Kein Critical, da X25VDm_LastDataFrame == NULL */
        X25Qu_ToLayerDl( DL_DATA_REQ, (B3DATA) (void __far *)X25Bu_Buffer,
                         B3M_ConnectionIdentifier
                       );
    }
}
/*-------------------------------------------------------------------------*\
 * Senden eines nicht statischen Frames der PMachine , ggf. mit Facilitys
\*-------------------------------------------------------------------------*/
BOOL X25Sd_PmSendPaket(void)
{
                             /* !! "MSC: <X25Bu_Buffer> uninitialisiert" */
                             /* !! Grund: Aufruf erfolgt nur mit Kommandos */
                             /* fÅr die Case existiert. */
    X25TBu_Buffer            *X25Bu_Buffer;

    switch (X25VSd_Cmd)
    {
        case X25C_CallReq_IncomingCall :
            X25Bu_Buffer = X25MBu_CallRequest();
            break;
        case X25C_CallConnectedAccepted :
            X25Bu_Buffer = X25MBu_CallAccept();
            break;
        case X25C_ClearReqInd :
            X25Bu_Buffer = X25Bu_ClearRequest();
            break;
        default :
#           if ! defined(NDEBUG)
            CA_PRINTF("X25Sd_PmSendPaket(%x) invalid", X25VSd_Cmd);
#           endif /* ! defined(NDEBUG) */
            return FALSE;
    }
    assert(X25Bu_Buffer != NULL);
    return QueueInListAndSendIfNotBusy
           (X25Bu_Buffer, &X25VPm_TxList, X25BBu_PMachine);
}
/*-------------------------------------------------------------------------*\
 * Senden eines nicht statischen Frames der RMachine
\*-------------------------------------------------------------------------*/
BOOL X25Sd_RmSendPaket(void)
{
                             /* !! "MSC: <X25Bu_Buffer> uninitialisiert" */
                             /* !! Grund: Aufruf erfolgt nur mit Kommandos */
                             /* fÅr die Case existiert. */
    X25TBu_Buffer            *X25Bu_Buffer;

    switch (X25VSd_Cmd)
    {
        case X25C_RestartReqInd :
            X25Bu_Buffer = X25Bu_RestartRequest();
            break;
        case X25C_RestartConf :
            X25Bu_Buffer = X25MBu_RestartConfirmation();
            break;
        case X25C_Diagnostic :
            X25Bu_Buffer = X25Bu_Diagnostic(X25VSd_Diag);
            break;
        case X25C_ClearConf :
            /* Mi·braucht die Rm_TxList, da PMachine zerstîrt wird */
            X25Bu_Buffer = X25MBu_ClearConfirmation();
            break;
        default :
#           if ! defined(NDEBUG)
            CA_PRINTF("X25Sd_RmSendPaket(%x) invalid", X25VSd_Cmd);
#           endif /* ! defined(NDEBUG) */
            return FALSE;
    }
    assert(X25Bu_Buffer != NULL);
    return QueueInListAndSendIfNotBusy
           (X25Bu_Buffer, &X25VRm_TxList, X25BBu_RMachine);
}
/*-------------------------------------------------------------------------*\
 * Senden eines nicht statischen Frames der DMachine
\*-------------------------------------------------------------------------*/
BOOL X25Sd_DmSendPaket(void)
{
    X25TBu_Buffer           *X25Bu_Buffer;

    if (X25VSd_Cmd == X25C_ResetReqInd)
    {
        X25Bu_Buffer = X25Bu_ResetRequest();
    }
    else
    {
        X25Bu_Buffer = X25Bu_DataPaket();
        X25VBu_BDataHandle = X25VSd_BData;
    }
    assert(X25Bu_Buffer != NULL);
    return QueueInListAndSendIfNotBusy
           (X25Bu_Buffer, &X25VDm_TxList, X25BBu_DMachine);
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25SEND_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
