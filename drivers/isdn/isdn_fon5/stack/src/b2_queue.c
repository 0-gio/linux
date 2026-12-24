/*---------------------------------------------------------------------------*\

 * $Id: b2_queue.c 1.28 2004/07/14 17:52:32Z NPansch Exp $

 * $Log: b2_queue.c $
 * Revision 1.28  2004/07/14 17:52:32Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.27  2004/06/02 08:00:47Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.26  2000/07/10 14:22:28Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.25  2000/02/17 15:56:12Z  HJOrtmann
 * - HJO/KL: Trace f¸r unterschiedliche Controller
 * Revision 1.24  1999/09/06 13:10:36Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.23  1999/06/11 09:20:58  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.22  1999/05/04 13:19:51  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.21  1999/04/22 13:32:23  HJOrtmann
 * - HJO: VCOMM DL_RELEASE_IND in D3 verlagert (wg. D2_State Abfrage)
 * Revision 1.20  1999/04/20 08:56:06  HJOrtmann
 * - HJO/MP: D2_State umfassend (wg. VCOMM)
 * Revision 1.19  1999/04/19 12:21:58  HJOrtmann
 * - HJO: wg. VCOMM: bei RELEASE_IND der D2 ev. F¸ﬂe hoch
 * Revision 1.18  1998/11/11 16:14:02  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.17  1998/01/16 15:23:35  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.16  1997/03/12 09:02:30  HJORTMANN
 * - HJO/MaPom: assert.h vergessen
 * Revision 1.15  1997/03/07 09:02:38  HJORTMANN
 * - HJO: bei MOBILE immer B2->D1
 * Revision 1.14  1997/03/06 14:56:15  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.13  1997/02/13 10:48:02  DFRIEDEL
 * - Diego: Korrektur D3TraceRx/Tx unknown
 * Revision 1.12  1997/02/12 16:30:45  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.11  1997/01/31 10:19:08  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.10  1996/10/29 18:11:01  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.8  1996/10/04 10:56:58  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.7  1996/09/30 10:13:53  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.6  1996/09/27 10:44:18  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/07/24 18:36:51  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.4  1996/07/18 16:39:50  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.3  1996/06/17 17:39:07  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/03/28 09:40:11  HJORTMANN
 * - HJO: ReqtoE1Sent Behandlung leichter, weniger fehleranfÑllig
 * (ReqtoE1Sent wird nur noch fÅr X.31/D-Kanal genutzt)
 * Revision 1.1  1996/03/08 16:21:21  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_base.h"
#include "b2_queue.h"
#include "messages.h"
#include "ddata.h"
#include "critical.h"
#if defined(MULTI_D2)
#include "d2_multi.h"
#endif
#include "mdebug.h"
#if defined (TRACE)
#include "trace.h"
#endif
#include "debug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Qu_ToLayerDl
     ( USHORT                Message,
       int32                 Param1,
       int32                 Param2
     )
{
#   if MDebug_E2QueueToE3 || MDebug_HistoryAfterLoading
    MMd_E2QueueToE3();
#   endif /* MDebug_E2QueueToE3 || MDebug_HistoryAfterLoading */
    /* Mit wem kommuniziert die B2 nach Layer 3 (DChan/BChan) */
    switch (ChM_GetChannelTyp(B2Vc_ChanId))
    {
#       if (! defined(NO_BCHANNEL))
#       if defined(X31)
        case ChC_MixChanId :
            /* Kein break. Weiter mit <ChC_BChanId> */
#       endif /* defined(X31) */
        case ChC_BChanId :
            B3_Enqueue32(Message, Param1, Param2, B2Vc_ChanId);
            return;
#       endif /* (! defined(NO_BCHANNEL)) */
#       if defined(DTRANSP_OVER_B)
        case ChC_IsDOverBChan :
            B3_Enqueue32(Message, Param1, Param2, B2Vc_ChanId);
            return;
#       endif /* defined(DTRANSP_OVER_B) */
        case ChC_DChanId :
            switch (Message)
            {
                case DL_UNIT_DATA_IND :
                case DL_DATA_IND :
#                   if defined(TRACE)
                    if (Param1 != UNDEF_DDATA)
                    {
                        BYTE    *pMsg;
                        USHORT  usLen, usOrgLen;

                        pMsg  = DDATA_GetBlock((DDATA) Param1);
                        usLen = DDATA_GetActLength
                                ((DDATA) Param1, &usOrgLen);
#                       if (! defined(T1)) || defined(T1_D)
                        TraceD3Rx(B2Vc_ChanId, pMsg, usLen);
#                       endif /* (! defined(T1)) || defined(T1_D) */
                    }
#                   endif /* defined(TRACE) */
                    /* Kein break. Weiter mit <DL_INVAL_DATA_IND> */
                case DL_INVAL_DATA_IND :
                    if (Param1 == UNDEF_DDATA)
                    {
                        return;
                    }
                    break;
            }
            switch (Message)
            {
                case DL_INVAL_DATA_IND :
                case DL_DATA_CONF :
                case DL_INVAL_DATA_CONF :
                    DDATA_Free((DDATA) Param1);
                    return;
            }
            D3_Enqueue32(Message, Param1, Param2, B2Vc_ChanId);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Qu_ToLayer1
     ( USHORT                Message,
       int32                 Param1,
       int32                 Param2
     )
{
#   if MDebug_E2QueueToE1 || MDebug_HistoryAfterLoading
    MMd_E2QueueToE1();
#   endif /* MDebug_E2QueueToE1 || MDebug_HistoryAfterLoading */
    /* Mit wem kommuniziert die B2 nach Layer 1 (DChan/BChan) */
    switch (ChM_GetChannelTyp(B2Vc_ChanId))
    {
#       if (! defined(NO_BCHANNEL))
        case ChC_BChanId :
#           if (! defined(MOBILE))
            B1_Enqueue32(Message, Param1, Param2, B2Vc_ChanId);
#           else /* (! defined(MOBILE)) */
            D1_Enqueue32(Message, Param1, Param2, B2Vc_ChanId);
#           endif /* (! defined(MOBILE)) */
            return;
#       endif /* (! defined(NO_BCHANNEL)) */
#       if defined(DTRANSP_OVER_B)
        case ChC_IsDOverBChan :
            if (Message == PH_DATA_REQ)
            {
                /* B2VTx_ReqToE1Send schÅtzen vor Irq-Handler */
                EnterCritical();
                B2VrTx_ReqToE1Send = TRUE;
                LeaveCritical();
            }
            D1_Enqueue32(Message, Param1, Param2, ChC_IsDChan0);
            return;
#       endif /* defined(DTRANSP_OVER_B) */
#       if defined(MOBILE)
        default:
            assert (FALSE);
            return;
#       else /* defined(MOBILE) */
        case ChC_DChanId :
#       if defined(X31)
        case ChC_MixChanId :
#       endif /* defined(X31) */
            if (Message == PH_DATA_REQ)
            {
                /* B2VTx_ReqToE1Send schÅtzen vor Irq-Handler */
                EnterCritical();
                B2VrTx_ReqToE1Send = TRUE;
                LeaveCritical();
            }
            D1_Enqueue32( Message, Param1, Param2,
                          ChM_CreateChanId( ChC_DChanId,
                                            B2Co_GetDAnker(B2Vc_ChanId)
                                          )
                        );
            return;
#       endif /* defined(MOBILE) */
    }
}
