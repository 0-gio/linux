/*---------------------------------------------------------------------------*\
 * $Id: d3_main.c 1.11 2006/10/16 17:09:36Z strevisany Exp $

 * $Log: d3_main.c $
 * Revision 1.11  2006/10/16 17:09:36Z  strevisany
 * Revision 1.10  2006/07/12 07:10:44Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.9  2005/02/23 10:34:57Z  strevisany
 * Revision 1.8  2005/02/18 12:05:55Z  broesicke
 * Anpassung für D2L-Integration in FritzBox
 * Revision 1.7  2005/02/16 14:39:55Z  broesicke
 * D2L repariert für ALADIN4
 * Revision 1.6  2005/02/14 09:15:34Z  strevisany
 * Revision 1.5  2005/02/09 15:52:59Z  MPlein
 * -MP: Syntaxerror & fehlende Includes
 * Revision 1.4  2005/02/09 10:14:41Z  MPlein
 * -KL/MP: NT-MODE
 * Revision 1.3  2005/02/08 16:28:53Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.2  2005/02/08 16:20:28Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.1  2005/02/08 13:33:03Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "channel.h"
#include "queues.h"
#include "d3_data.h"
#include "cap20.h"
#if !defined(D2L) || defined(D2L_NT)
#include "d2_multi.h"
#endif
#include "d3_te.h"
#if defined (NT_D_CHANNEL)
#include "d3n_capiinterface.h"
#endif
#if !defined(NDEBUG)
#include "debug.h"
#include "mytimer.h"
#endif
/*--- #define DEBUG ---*/
/*--- #define CA_PRINTF printk ---*/
#if defined(SIP)
#include "sipd3_hdl.h"
#endif
#if defined(POTS_D_CHANNEL)
#include "potsd3_hdl.h"
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_Handler(void)
{
#   if defined (MULTI_D2)
    if (D3_MultiDequeue (&D3_Msg.Msg, &D3_Param, &D3_Param2)) return;
#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   else
    D3_ChanId = ChC_DChanId;
    D3_Interface = (int) ChM_GetChannelNr(D3_ChanId);
#   endif
#   else    /*--- defined(MULTI_D2) ---*/

#if !defined(D2L) || defined(D2L_NT)
    int32   P1;
    int32   P2;
    BCHAN   P3;

    D3_Msg.Msg = D3_Dequeue32(&P1, &P2, &P3);
    D3_Param = P1;
    D3_Param2 = P2;
    D3_ChanId = (ChT_ChannelId) P3;
#endif

    D3_Interface = (int) ChM_GetChannelNr(D3_ChanId);
    assert ( (unsigned)D3_Interface < D_MAXCHANNEL);
    if (   !((unsigned)D3_Interface < D_MAXCHANNEL)) return;

#   endif
#	if defined (NT_D_CHANNEL)
    if ((D3_Interface >= NT_D_CHANNEL) && (D3_Interface <= NT_D_CHANNEL_MAX)) {
        D3N_CapiInterfaceHandler(D3_Msg.Msg, P1, P2, P3);
        return;
    }
#	endif
#   if defined(DEBUG)
    if((D3_Msg.Bits.Type == MSG_TYPE_REQ) || (D3_Msg.Bits.Type == MSG_TYPE_RESP)
    ) {
        D3_SetTransAction(D3_Param);
        /* CA_PRINTF ("\n[%x]D3 %d[%x:%d]: %s(%x) ", D3_ChanId, D3_Param, D3_D2Status, D3_State, MSGTYPE(D3_Msg.Msg), D3_Param); */
    }
    else if (D3_Msg.Msg == TIMER_IND) {
        D3_SetTransAction(TimerGetParam(D3_Param));
        /* CA_PRINTF ("\n[%x]D3 %d:%d[%x:%d]: %s(%x) ", D3_ChanId, TimerGetParam(D3_Param), TimerGetRep(D3_Param), D3_D2Status, D3_State, MSGTYPE(D3_Msg.Msg), D3_Param); */
    }
    else {
        CA_PRINTF ("\n[%x]D3 ??[%x:??]: %s(%x) ", D3_ChanId, D3_D2Status, MSGTYPE(D3_Msg.Msg), D3_Param);
    }
#   endif

#   if defined (VCOMM)
    if (D3_Msg.Msg == DL_RELEASE_IND)
    {
        /* eventuell 'Füße hoch'. */
        CAPI_RebuildD3Mask(-1, FALSE);
    }
#   endif /* defined (VCOMM) */


    if (D3_RemoteWakeup) {
        if ((D3_Msg.Bits.Type == MSG_TYPE_REQ) || (D3_Msg.Bits.Type == MSG_TYPE_RESP))
            D3_RemoteWakeup = FALSE;
    }

#   if defined(SIP)

    /* vor oder nach Remote Wakeup ?? */
    if (CheckForSip(D3_Param) == TRUE) {
#       if defined (DEBUG)
        CA_PRINTF("SIP-Nachricht ausgefiltert\n");
#       endif
        return;
    }
#   endif /* defined(SIP) */

#   if defined(POTS_D_CHANNEL)
    if (D3_Interface == POTS_D_CHANNEL) {
        HandlePots(D3_Param);
#       if defined (DEBUG)
        CA_PRINTF("POTS-Nachricht ausgefiltert\n");
#       endif
        return;
    }
#   endif /* defined(POTS_D_CHANNEL) */
    D3Te_Handler();
}

