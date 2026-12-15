/*---------------------------------------------------------------------------*\

 * $Id: b3_hdl.c 1.63 2004/10/15 08:46:56Z JGlagau Exp $

 * $Log: b3_hdl.c $
 * Revision 1.63  2004/10/15 08:46:56Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.62  2004/08/20 08:33:11Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.61  2004/06/02 07:57:27Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.60  2004/04/27 12:38:35Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.59  2003/03/18 14:58:06Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *      B2 setzt Ncci=NO_NCCI bei DlAktReq. (Betrifft: jede Karte)
 *      Problem war: T1, passiv (Mail mit Hr. Klein/Syborg.de)
 *      Aufbau 30 Kan‰le
 *      Abbau 30 Kan‰le
 *         bevor ConnectB3ActiveResp mit DlEstablishReq(Ncci) in B2
 *      Noch kein Ncci in B2 bekannt, aber ReleaseInd(BadNcci)->B3
 * Revision 1.58  2003/02/13 14:50:05Z  Mplein
 * -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
 * Revision 1.57  2002/11/22 13:19:44Z  Mplein
 * -MP: Negation bei MessageInUse war falsch
 * Revision 1.56  2002/11/21 10:44:51Z  Mplein
 * -MP: assert bei Data_(Inval)_Conf entsch‰rft
 * Revision 1.55  2002/01/17 12:14:19Z  mplein
 * -MP: Kosmetik
 * Revision 1.54  2001/12/05 11:41:04Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.53  2001/08/30 16:17:10Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.52  2001/05/08 15:36:52Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.51  2001/01/23 10:18:07Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.50  2000/08/24 11:20:48Z  HJOrtmann
 * - MP: der letzte Fehler bzgl. DeAkt...
 * Revision 1.49  2000/08/24 08:09:42Z  HJOrtmann
 * - HJO/MP: Bugfix B3 verzˆgertes Aktivieren
 * Revision 1.48  2000/08/11 10:51:05Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.47  2000/07/10 14:22:37Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.46  2000/06/28 09:30:11Z  HJOrtmann
 * - HJO/MP: B3 verzˆgert AKT_REQ mit potentiellem
 *           Protokollumsetzen bis zum sauberen Abbau
 * Revision 1.45  2000/02/02 14:48:51Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.44  1999/12/06 14:17:33Z  HJOrtmann
 * - HJO: auch PICO ¸bersetzbar
 * Revision 1.43  1999/11/22 16:32:47Z  HJOrtmann
 * - HJO/MP: Fehlerausgabe f¸r T1 korrigiert
 * Revision 1.42  1999/09/06 13:10:44Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.41  1999/08/02 12:02:17Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.40  1999/07/02 13:15:05  HJOrtmann
 * - HJO/MP: Fehler bei F!Protkoll gefixed
 * Revision 1.39  1999/04/23 11:44:34  HJOrtmann
 * - HJO/MP: Fritz!Server Mode Bugfix
 * Revision 1.38  1999/04/13 10:44:34  HJOrtmann
 * - HJO: DL_RESET_IND baut nicht unbedingt ab (wg. Sprache)
 * Revision 1.37  1999/03/02 13:02:02  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.36  1999/02/09 08:48:23  HJOrtmann
 * - HJO/MP: bei B3 transparent f¸hrt Reestablish zum Abbau
 * Revision 1.35  1998/12/16 15:20:40  HJOrtmann
 * - HJO/MP: einmal zuviel gedacht...
 * Revision 1.34  1998/12/09 16:02:32  HJOrtmann
 * - HJO/MP: DL_RESET_REQ/IND bearbeiten
 * Revision 1.33  1998/11/20 13:19:40  HJOrtmann
 * - MP: Ber¸cksichtigung neues B3 Protokoll FritzServer
 * Revision 1.32  1998/11/11 16:14:05  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.31  1998/03/31 12:41:47  HJOrtmann
 * - MP: #define T90 vergessen
 * Revision 1.30  1998/03/02 17:28:06  HJOrtmann
 * - MP: Sytaxfehler :-(( (daf¸r buf kleiner gemacht)
 * Revision 1.29  1998/03/02 17:15:16  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.28  1998/02/26 14:13:37  HJOrtmann
 * - HJO/MP: erst mal wg. T.90
 * Revision 1.27  1998/02/24 12:04:30  HJOrtmann
 * - HJO/MP: erst BDATA_SetFlags, dann NL_DATA_IND (wg. T1)
 * Revision 1.26  1998/02/23 09:07:56  HJOrtmann
 * - HJO/MP: X.25/T.90 Resourcenverwaltung bei Abbau
 * Revision 1.25  1998/01/16 15:25:07  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.24  1997/10/02 13:26:36  hjortmann
 * - HJO/MP: VORAB-BugFix wg. V.42bis u. Fax:
 *           Laufzeitproblem wg. Resourcenfreigabe
 * Revision 1.23  1997/09/29 11:57:45  hjortmann
 * - HJO/MP: Umschaltung T.90/T.70 richtig und sicher
 * Revision 1.22  1997/04/09 13:38:39  JSchieberlein.sw.avm
 * - JOSH: Confirmation Spezialfall fÅr T1 entfernt
 * Revision 1.21  1997/03/14 14:48:31  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.20  1997/02/12 16:30:45  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.19  1997/01/30 14:59:49  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.18  1996/12/12 12:55:11  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.17  1996/12/04 09:47:09  HJORTMANN
 * - HJO: bei AKT_REQ zuerst(!) Protokoll setzen, dann Handler aufrufen
 * Revision 1.16  1996/10/31 12:14:34  HJORTMANN
 * - HJO: Testausgaben korrigiert
 * Revision 1.15  1996/10/29 18:11:04  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.13  1996/10/18 14:31:50  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.12  1996/10/17 18:23:14  HJORTMANN
 * - HJO: Falls B3 Problem (kein Speicher), wenigstens INVAL_CONF senden
 * Revision 1.11  1996/10/10 18:22:02  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.10  1996/10/04 10:57:00  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.9  1996/09/30 10:14:48  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.8  1996/09/27 10:44:20  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.7  1996/09/09 15:09:02  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.6  1996/09/09 10:48:33  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.5  1996/07/29 11:40:22  HJORTMANN
 * - HJO: DTMF Erweiterung
 * Revision 1.4  1996/07/24 16:32:40  HJORTMANN
 * - HJO: Support von T30Ext. und 'neue' T30 B3 Schnittstelle
 * Revision 1.3  1996/07/18 16:39:56  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/03/12 16:52:54  Diego
 * - Diego: !defined (FAX) angepa·t
 * Revision 1.1  1996/03/08 16:21:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "critical.h"
#include "queues.h"
#include "bdata.h"
#include "bchannel.h"
#include "capi20.h"
#include "b3_data.h"
#include "b3_hdl.h"
#include "b3_irq.h"
#include "b3_queue.h"
#include "b3_mgt.h"
#include "channel.h"
#include "x25.h"
#include "debug.h"
#include "mem_sub.h"
#include "listen.h"
#include "b2.h"
#include "mdebug.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
B3_DATA        *pB3DATA;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T90)
static USHORT FLAGSFromT70ToCAPI(USHORT f) {
    register USHORT     erg;

    if (f & T70_MORE_BIT)
    {
        erg = CAPI_MORE_BIT;
    }
    else
    {
        erg = 0;
    }
    if (f & T70_QUAL_BIT)
    {
        erg |= CAPI_QUAL_BIT;
    }
    return erg;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void T70NL_Handler (void)
{
    B3_MSGDATA          *pB3MSGDATA;
    NCCI                ncci;

    switch (B3_Msg.Msg)
    {
        default:
#           ifndef NDEBUG
            CA_PRINTF("[%x]B3:%s ignored", B3_BChan, MSGTYPE(B3_Msg.Msg));
#           endif
            break;
        case NL_READY_REQ:
            if (B3_Param1 != UNDEF_B3DATA)
            {
                B3_MSGACCESS(B3_Param1);
#               if defined(FAX)
                if ( (B3_Protokoll != CAP20_B3_T30)
                     && (B3_Protokoll != CAP20_B3_T30Ext)
                   )
#               endif /* defined(FAX) */
                {
                    B3Qu_ToLayerB2(DL_READY_REQ, B3_B2Handle, 0);
                }
                B3_MgtFreeEntry(B3_BChan, B3_Param1);
            }
            return;
        case DL_DATA_IND:
#           if defined(FAX)
            assert( (B3_Protokoll != CAP20_B3_T30)
                    && (B3_Protokoll != CAP20_B3_T30Ext)
                  );
#           endif /* defined(FAX) */
            B3_MSGACCESS (B3_Param1);
            if (B3_MsgBData == UNDEF_BDATA)
            {
                B3Qu_ToLayerB2(DL_READY_REQ, B3_Param2, 0);
            }
            else
            {
#               if defined(T90)
                if (B3_Protokoll == CAP20_B3_T70NL)
                {
                    assert (B3_MsgHeaderLen > 1);
                    BDATA_SetFlags
                    (B3_MsgBData, FLAGSFromT70ToCAPI(B3_MsgHeader[1]));
                }
#               endif /* defined(T90) */
                BDATA_SetFlags
                ( B3_MsgBData,
                  B2_V120GetBDataFlags((ChT_Channel) (B3_BChan), (int)B3_Param1)
                );
                B3Qu_ToCapi(NL_DATA_IND, B3_MsgBData, B3_Param1);
                B3_MsgBData = UNDEF_BDATA;
                B3_B2Handle = (int)B3_Param2;
            }
            return;
        case DL_INVAL_DATA_IND:
#           if defined(FAX)
            assert( (B3_Protokoll != CAP20_B3_T30)
                    && (B3_Protokoll != CAP20_B3_T30Ext)
                  );
#           endif /* defined(FAX) */
            B3_MSGACCESS(B3_Param1);
            B3Qu_ToCapi(NL_INVAL_DATA_IND, B3_MsgBData, 0);
            B3_MgtFreeEntry(B3_BChan, B3_Param1);
            return;
        case DL_DATA_CONF:
        case DL_INVAL_DATA_CONF:
            #if defined(FAX)
            assert( (B3_Protokoll != CAP20_B3_T30)
                    && (B3_Protokoll != CAP20_B3_T30Ext)
                  );
            #endif /* defined(FAX) */
#           if defined(T90)
            if ( (B3_Param2 != B3M_ConnectionIdentifier)
                 && ( B3_Param2 != B3M_BuildConnectionIdentifier
                                   (B3_ConnectionNumber, CAP20_B3_T90)
                    )
               )
            {
                return;
            }
#           endif
            B3_MSGACCESS(B3_Param1);
            info(B3_MsgInUse);
            if (B3_MsgInUse)
            {
                B3Qu_ToCapi( (B3_Msg.Msg == DL_DATA_CONF)
                             ? NL_DATA_CONF : NL_INVAL_DATA_CONF, B3_MsgBData, 0
                           );
                B3_MgtFreeEntry(B3_BChan, B3_Param1);
            }
            return;
        case NL_DATA_REQ:
            if (B3_SendFrame(B3_BChan, B3_Param1) != 0) {
#               if !defined(NDEBUG)
                CA_PRINTF("[%x]:NL_DATA_REQ lost", B3_BChan);
#               endif
                B3Qu_ToCapi(NL_INVAL_DATA_CONF, B3_Param1, 0);
            }
            return;
        case NL_ESTABLISH_REQ:
        case NL_ESTABLISH_RESP:
            B3Qu_ToLayerB2(DL_ESTABLISH_REQ, B3_Param1, 0);
            return;
        case NL_RELEASE_REQ:
             B3Qu_ToLayerB2(DL_RELEASE_REQ, B3_Param1, 0);
            return;
        case DL_AKT_IND:
            /* Signalisiert, an ConnectB3Ind, da· noch kein B3_NCCIALloc() */
            /* stattgefunden hat */
            B3Qu_ToCapi(NL_ACTIVATE_IND, B3_NCCI_NOT_ALLOCATED, 0);
            return;
        case DL_ESTABLISH_IND:
            B3Qu_ToCapi(NL_ESTABLISH_IND, B3_Param1, 0);
            return;
        case DL_RELEASE_IND:
            ncci = (NCCI)B3_Param1;
            if (ncci != NO_NCCI) {
                #if defined(FAX)
                B3_FaxFreePendingFrames(B3_BChan);
                #endif /* defined(FAX) */
                B3_NCCISetInRelease(ncci);
                B3Qu_ToCapi(NL_RELEASE_IND, ncci, B3_Param2);
            }
#           if (!defined(NDEBUG)) && (! defined(T1))
            /*--- kann bei T1 wg. Laufzeit z.Z. noch auftreten ---*/
            else CA_PRINTF( "[%d]B3_Hdl: %s ohne ncci ?!", B3_BChan,
                            MSGTYPE(B3_Msg.Msg)
                          );
#           endif
            return;
        case NL_RESET_REQ :
            B3Qu_ToLayerB2(DL_RESET_REQ, B3_Param1, 0);
            return;
        case DL_RESET_IND:
            B3Qu_ToCapi(NL_RESET_IND, B3_Param1, 0);
            if (B3_Param2 != 1)
            {
                B3Qu_ToLayerB2(DL_RELEASE_REQ, B3_Param1, 0);
            }
            return;
        case NL_CR_FREE_REQ:
            B3Qu_ToLayerB2(DL_CR_FREE_REQ, B3_Param1, 0);
            break;
        case DL_CR_FREE_IND:
            B3Qu_ToCapi(NL_CR_FREE_IND, B3_Param1, 0);
            break;
#       if defined (DTMF) || defined(PCMROUTER_DTMF)
        case DTMF_IND:
            B3Qu_ToCapi(DTMF_IND, B3_Param1, 0);
            return;
#       endif
/*---------------------------------------------------------------------------*\
 * Messages von D3 (Management-Funktionen des D-Kanals)
\*---------------------------------------------------------------------------*/
        case DL_DEAKT_REQ:
            ncci = B3_NCCIGet(B3_BChan);
            if (ncci == NO_NCCI)
            {
                ncci = B3_NCCI_NOT_ALLOCATED;
            }
            B3Qu_ToLayerB2(DL_DEAKT_REQ, ncci, 0);
            return;
        case DL_AKT_REQ:
            B3Qu_ToLayerB2(DL_AKT_REQ, B3_Param1, 0);
            return;
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T90)
void B3_RememberT90PendingReq(int32 Param1, int32 Param2)
{
    B3_T90PendingDataB3ReqParams        *T90Element;

    T90Element = MEM_SubAlloc(NULL, sizeof(B3_T90PendingDataB3ReqParams));
    if (T90Element == NULL) return;
    T90Element->P1 = Param1;
    T90Element->P2 = Param2;
    Liste_Append(&B3_T90PendingReq, T90Element);
    /* Wird bei neuem Aufbau reseted. Es erfolgt niemals dekrementieren. */
    B3_T90CountPendingReq++;
}
#endif
/*---------------------------------------------------------------------------*\
ˇ* MSG_FKT_NOP : Von T90 auf T70NL umgeschaltet. 1. Frame ist schon gesendet.
 *               Rest an T70-Handler Åbergeben.
 * NL_(INVAL)_DATA_CONF : Von T90 auf T70NL umgeschaltet ODER Deakt/Release.
\*---------------------------------------------------------------------------*/
#if defined(T90)
BOOL B3_FreeT90PendingDataReqs
     ( B3_T90PendingDataB3ReqParams *Anker,
       USHORT                       Message,
       BOOL                         IsFirstPendingFrame
     )
{
    B3_T90PendingDataB3ReqParams *T90Element;
    BOOL                         First;
    USHORT                       OldMsg;
    int32                        OldParam1;
    int32                        OldParam2;
    B3_T90PendingDataB3ReqParams *LocalAnker;

    B3_T90CountPendingReq = 0;
    First = IsFirstPendingFrame;
    OldMsg = B3_Msg.Msg;
    OldParam1 = B3_Param1;
    OldParam2 = B3_Param2;
    LocalAnker = Anker;
    Anker = NULL;
    for (;;)
    {
        T90Element = LI_RemoveFirst(LocalAnker);
        if (T90Element == NULL)
        {
            B3_Msg.Msg = OldMsg;
            B3_Param1 = OldParam1;
            B3_Param2 = OldParam2;
            return First;
        }
        switch (Message)
        {
            case MSG_FKT_NOP :
                if (First)
                {
                    /* Der erste DataReq ist schon an Ebene 2 gesandt. */
                    First = FALSE;
                }
                else
                {
                    B3_Msg.Msg = NL_DATA_REQ;
                    B3_Param1 = T90Element->P1;
                    B3_Param2 = T90Element->P2;
                    T70NL_Handler();
                }
                break;
            case NL_INVAL_DATA_CONF :
            case NL_DATA_CONF :
                B3Qu_ToCapi(Message, T90Element->P1, T90Element->P2);
                First = FALSE;
                break;
            default :
                assert(0);
                return First;
        }
        MEM_SubFree(NULL, T90Element);
    }
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(X25)
static void T90_Handler (void)
{
    B3_MSGDATA                    *pB3MSGDATA;
    B3_T90PendingDataB3ReqParams  *T90Element;
    int32                         Param1;
    int32                         Param2;
    BOOL                          IsFirstPendingFrame;

    switch (B3_Msg.Msg)
    {
        case DL_DATA_CONF:
        case DL_INVAL_DATA_CONF:
            if (B3_Param2 != B3M_ConnectionIdentifier)
            {
                return;
            }
            assert(B3_Protokoll != CAP20_B3_AVMFRITZSERVER);
            T90Element = LI_RemoveFirst(&B3_T90PendingReq);
            assert(T90Element != NULL);
#           if ! defined(NDEBUG)
            B3_MSGACCESS(B3_Param1);
            assert(T90Element->P1 == B3_MsgBData);
#           endif /* ! defined(NDEBUG) */
            LI_Append(&B3_T90PendingConf, T90Element);
            B3_MgtFreeEntry(B3_BChan, B3_Param1);
            return;
        case NL_ESTABLISH_REQ:
            B3_T90EstablishPending = TRUE;
            break;
        case NL_DATA_REQ:
            if (B3_Protokoll == CAP20_B3_AVMFRITZSERVER)
            {
                /* Server senden kein DataReq als erstes. */
                /* Deshalb hier auf Nul umschalten. */
                B3_Protokoll = CAP20_B3_Nul;
            }
            else
            {
                /* Normale T.90 Behandlung. */
                B3_RememberT90PendingReq(B3_Param1, B3_Param2);
                if (B3_T90CountPendingReq > 1)
                {
                    /* Nur ein DataReq durchlassen */
                    return;
                }
            }
            break;
        case DL_RESET_IND :
        case DL_RELEASE_IND:
        case DL_DEAKT_REQ:
            B3_T90EstablishPending = FALSE;
            B3_FreeT90PendingDataReqs
            (&B3_T90PendingConf, NL_DATA_CONF, FALSE);
            B3_FreeT90PendingDataReqs
            (&B3_T90PendingReq, NL_INVAL_DATA_CONF, FALSE);
            break;
        case DL_DATA_IND:
            B3_MSGACCESS (B3_Param1);
            switch (B3_Protokoll)
            {
#               if defined(T90)
                case CAP20_B3_T90 :
                    /*--- b3_irq sorgt f¸r Vorhandensein eines Headers ---*/
                    assert(B3_MsgHeaderLen >= 2);
                    /*--- jetzt Protokoll setzen ---*/
                    B3_Protokoll = (_cap20_B3Protocol)
                                   ( ( (B3_MsgHeader[0] == 0x01)
                                       && ((B3_MsgHeader[1] & 0x0F) == 0x00)
                                     ) ? CAP20_B3_T70NL : CAP20_B3_X25
                                   );
                    break;
#               endif /* defined(T90) */
                case CAP20_B3_AVMFRITZSERVER :
                    /* Falls X25, dann vom Irq "ÅberlÑnge" abgelegt */
                    if (B3_MsgHeaderLen == (B3_MAXHEADERLEN + 1))
                    {
                        B3_MsgHeaderLen = B3_MAXHEADERLEN;
                        B3_Protokoll = CAP20_B3_X25;
                    }
                    else
                    {
                        B3_Protokoll = CAP20_B3_Nul;
                    }
                    /* Fritzserver wird niemals selbst aktiv */
                    assert(! B3_T90EstablishPending);
                    break;
                default :
                    assert(0);
                    return;
            }
            switch (B3_Protokoll)
            {
                case CAP20_B3_T70NL :
                    IsFirstPendingFrame = B3_FreeT90PendingDataReqs
                                          ( &B3_T90PendingConf, NL_DATA_CONF,
                                            TRUE
                                          );
                    B3_FreeT90PendingDataReqs
                    (&B3_T90PendingReq, MSG_FKT_NOP, IsFirstPendingFrame);
                    /* Weiter mit <CAP20_B3_Nul> */
                case CAP20_B3_Nul :
                    B3_T90EstablishPending = FALSE;
                    T70NL_Handler();
                    return;
                default :
                    assert(B3_Protokoll == CAP20_B3_X25);
                    break;
            }
            /*--- merken der Parameter ---*/
            Param1 = B3_Param1;
            Param2 = B3_Param2;
            /*--- Umschalten auf X.25 ---*/
            B3Qu_ToCapi(NL_T90SWITCH_IND, B3_NCCIGet(B3_BChan), 0);
            if (B3_T90EstablishPending)
            {
                B3_T90EstablishPending = FALSE;
                B3_Msg.Msg = NL_ESTABLISH_REQ;
                B3_Param1 = B3_NCCIGet(B3_BChan);
                B3_Param2 = 0;
                X25_Handler();
            }
            /*--- eigentliche DATA_IND bearbeiten... ---*/
            B3_MSGACCESS(Param1);
            if (B3_MsgBData != UNDEF_BDATA)
            {
                BYTE            buf[128];
                int             cnt;
                E1_RX_INFO      IrqRxInfo;
                BDATA           BData;
                BOOL            Stored;
                PBYTE           pData;
                USHORT          DataLen;
                USHORT          DataHandle;
                USHORT          Flags;
                /*--- Informationen ¸ber BDATA holen ---*/
                BDATA_GetDataB3IndParams
                (B3_MsgBData, Param1, &pData, &DataLen, &DataHandle, &Flags);
                /*--- Original Frame zusammenkopieren ---*/
                buf[0] = B3_MsgHeader[0];
                buf[1] = B3_MsgHeader[1];
                cnt = min (DataLen, sizeof(buf) - 2);
                _fmemcpy (&buf[2], pData, cnt);
                /*--- und an X.25 uebergeben ---*/
                EnterCritical();
                B3_Param1 = (int32) X25Ir_Rx( B3_BChan, buf, cnt + 2, &BData,
                                              &Stored, &IrqRxInfo
                                            );
                LeaveCritical();
                B3_Msg.Msg = DL_DATA_IND;
                B3_Param2 = Param2;
                X25_Handler();
                /*--- original BDATA freigeben ---*/
                BDATA_FreeHandle (B3_MsgBData);
                B3_MgtFreeEntries(B3_BChan, B3_NCCIGet(B3_BChan));
                return;
            }
            B3Qu_ToLayerB2(DL_READY_REQ, Param2, 0);
            B3_MgtFreeEntry(B3_BChan, Param1);
            return;
        default:
            break;
    }
    T70NL_Handler();
}
#endif

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X31) || defined(DTRANSP_OVER_B)
B3_DATA *B3_Access
     (BCHAN                  BChan)
{
#   if defined(DTRANSP_OVER_B)
    if (ChM_IsDOverBChan(BChan))
    {
        return &_B3_DataDOverB[ChM_GetChannelNr(BChan)];
    }
#   endif /* defined(DTRANSP_OVER_B) */
    #if defined(X31)
    if (ChM_IsMixChan(BChan))
    {
        return &_B3_DataX31[ChM_GetChannelNr(BChan)];
    }
    #endif
    return &_B3_Data[BChan];
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void B3_Verteiler (void)
{
#   if MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages
    MMd_B3NoX25IncomingMessages();
#   endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages */
    switch (B3_Protokoll)
    {
#       if defined(X25)
        case CAP20_B3_X25:
            X25_Handler();
            return;
        case CAP20_B3_AVMFRITZSERVER :
#       if defined(T90)
        case CAP20_B3_T90:
#       endif
            T90_Handler();
            return;
#       endif
#       if defined (PPPoEther)
        case CAP20_B3_PPPOE:
#       endif
        default:
            T70NL_Handler();
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B3_Activate
     ( BCHAN                 BChan,
       int32                 Param1
     )
{
    _cap20_proto             *p1;

    p1 = (_cap20_proto *)QUEUE_Param2Ptr(Param1);
    B3_ProtocolActivate( BChan, p1->B3Proto, &(p1->B3Params),
                         p1->MaxDataBlkSize
                       );
    EnterCritical();
    /* Nur die oberen 16 Bits verwenden. Low-Bits fÅr Protokoll */
    B3M_ConnectionIncNumber();
    LeaveCritical();
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_Handler (void)
{
    USHORT      Msg;
    BCHAN       BChan;
    int32       Param1;
    int32       Param2;

    /*----- Message holen - es mu· eine da sein -----*/
    Msg = B3_Dequeue32(&Param1, &Param2, &BChan);

    /*----- g l o b a l e n  B-Kanal-Handle setzen -----*/
    B3_ACCESS(BChan);
    assert (B3_BChan == BChan);
    switch (Msg)
    {
        case DL_AKT_REQ :
            assert(B3_ActEstablishPending == FALSE);
            if (B3_DeactPending) {
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_AKT_REQ: DeactPending\n", B3_BChan);
#               endif
                info (B3_ActPending == FALSE);
                if (B3_ActPending) {
#                   if !defined(NDEBUG)
                    CA_PRINTF ("[%d] DL_AKT_REQ: DeactPending ActPending\n", B3_BChan);
#                   endif
                    MEM_SubFree(NULL, QUEUE_Param2Ptr(B3_ActPendingParam1));
                }
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_AKT_REQ: --> ActPending\n", B3_BChan);
#               endif
                B3_ActPending = TRUE;
                B3_ActPendingParam1 = Param1;
                return;
            }
            B3_Activate(BChan, Param1);
            break;
        case NL_ESTABLISH_REQ :
            if (B3_ActPending) {
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] NL_ESTABLISH_REQ: ActPending\n", B3_BChan);
#               endif
                B3_ActEstablishPending = TRUE;
                B3_ActEstPendingParam1 = Param1;
                return;
            }
            break;
        case DL_DEAKT_REQ :
            if (B3_ActPending) {
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_DEAKT_REQ: ActPending\n", B3_BChan);
#               endif
                if (B3_ActEstablishPending) {
#                   if !defined(NDEBUG)
                    CA_PRINTF ("[%d] DL_DEAKT_REQ: ActPending ActEstablishPending\n", B3_BChan);
                    CA_PRINTF ("[%d] DL_DEAKT_REQ: --> RELEASE_IND\n", B3_BChan);
                    CA_PRINTF ("[%d] DL_DEAKT_REQ: --> ActEstablishPending = FALSE\n", B3_BChan);
#                   endif
                    B3_ActEstablishPending = FALSE;
                    assert (B3_ActEstPendingParam1 != NO_NCCI);
                    #if defined(FAX)
                    B3_FaxFreePendingFrames(B3_BChan);
                    #endif /* defined(FAX) */
                    B3_NCCISetInRelease((NCCI)B3_ActEstPendingParam1);
                    B3Qu_ToCapi(NL_RELEASE_IND, B3_ActEstPendingParam1, 1);
                }
                MEM_SubFree(NULL, QUEUE_Param2Ptr(B3_ActPendingParam1));
                B3_ActPending = FALSE;
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_DEAKT_REQ: --> ActPending = FALSE\n", B3_BChan);
#               endif
                return;
            }
            info (B3_DeactPending == FALSE);
            if (B3_DeactPending) {
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_DEAKT_REQ: DeactPending --> ignore\n", B3_BChan);
#               endif
                return;
            }
            B3_DeactPending = TRUE;
            break;
        case DL_DEAKT_IND :
            info (B3_DeactPending != FALSE);
            B3_DeactPending = FALSE;
            if (B3_ActPending) {
#               if !defined(NDEBUG)
                CA_PRINTF ("[%d] DL_DEAKT_IND: ActPending --> DL_AKT_REQ\n", B3_BChan);
#               endif
                B3_ActPending = FALSE;
                /* AKT_REQ bearbeiten */
                B3_Msg.Msg = DL_AKT_REQ;
                B3_Param1 = B3_ActPendingParam1;
                B3_Activate(BChan, B3_Param1);
                B3_Verteiler();
                if (B3_ActEstablishPending) {
#                   if !defined(NDEBUG)
                    CA_PRINTF ("[%d] DL_DEAKT_IND: ActEstablishPending --> NL_ESTABLISH_REQ\n", B3_BChan);
#                   endif
                    B3_ActEstablishPending = FALSE;
                    /* NL_ESTABLISH_REQ bearbeiten */
                    B3_Msg.Msg = NL_ESTABLISH_REQ;
                    B3_Param1 = B3_ActEstPendingParam1;
                    B3_Verteiler();
                }
            }
            return;
    }
    B3_Msg.Msg = Msg;
    B3_Param1 = Param1;
    B3_Param2 = Param2;
    B3_Verteiler();
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

