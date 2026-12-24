/*---------------------------------------------------------------------------*\

 * $Id: b2_conf.c 1.72 2006/10/16 17:09:29Z strevisany Exp $

 * $Log: b2_conf.c $
 * Revision 1.72  2006/10/16 17:09:29Z  strevisany
 * Revision 1.71  2005/02/10 13:39:54Z  MPlein
 * -MP:Warnings
 * Revision 1.70  2005/02/04 12:10:23Z  MPlein
 * -MP. Unreachable Code entfernt
 * Revision 1.69  2004/08/18 08:34:05Z  MPlein
 * -MP: DOverBChan fehlerhafter Default-Service
 * Revision 1.68  2004/08/04 11:38:05Z  MPlein
 * -MP: B2State101* umbenannt - in X31 andere Bedeutung als sonst
 * Revision 1.67  2004/08/03 10:07:15Z  NPansch
 * - NP/MP: StopTimer in DOverB ignorieren
 * Revision 1.66  2004/08/03 09:38:33Z  MPlein
 * -MP: Vorbereitung DOverB - Deakt/Akt Verhalten wie X31.
 * Revision 1.65  2004/07/30 13:39:26Z  NPansch
 * - NP/MP: Initiator-Flag im DOverB aktualisert
 * Revision 1.64  2004/07/28 14:44:37Z  NPansch
 * -NP/MP: Debugs & SelectNonBMachine wegen Assert ge‰ndert
 * Revision 1.63  2004/07/14 17:45:52Z  NPansch
 * - MP:D-X75 nach B-Transparent
 * Revision 1.62  2004/06/02 08:02:38Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.61  2004/05/26 12:24:40Z  MPlein
 * -MP: Kosmetik
 * Revision 1.60  2004/02/10 12:28:35Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.59  2002/03/18 13:01:35Z  mplein
 * -MP: Usb-Kabel ziehen->V42bis_Close() auf allen BChans
 * Revision 1.58  2002/01/18 09:29:18Z  mplein
 * -MP: PPPoEExit() vo timercb_exit()
 * Revision 1.57  2002/01/17 12:12:56Z  mplein
 * -MP: Kosmetik
 * Revision 1.56  2001/12/05 11:41:02Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.55  2001/10/24 12:06:41Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.54  2001/07/18 09:40:48Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.53  2001/06/08 13:46:50Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr mˆglich
 * Revision 1.52  2001/05/16 13:37:37Z  mplein
 * -MP: MacAdr f¸r PPPoE wird jetzt per Patchvalue ermittelt
 * Revision 1.51  2001/05/09 13:23:46Z  mplein
 * -MP: Variablenumbenennung und kleine Korrektur
 * Revision 1.50  2001/05/09 13:12:19Z  mplein
 * -MP: PPPoEInit()/PPPoEExit() ¸berarbeitet.
 *      Jetzt BChanId statt fixed 0.  PPPoEInit() nur bei AktInd
 *      ‹berfl¸ssige Parameter weg bei MBuf
 * Revision 1.49  2001/05/08 15:36:38Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.48  2001/02/15 15:01:39Z  mplein
 * -MP: C4 + X.31: Incoming Call auf Controller 2..4 failed
 *      Machinenselektion war ¸ber Channeltyp und Tei:
 *      ChannelNr damit immer 0
 * Revision 1.47  2000/07/10 14:22:27Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.46  2000/06/29 11:27:51Z  HJOrtmann
 * - HJO/MP: IsX25 behalten wg. V.42bis
 * Revision 1.45  1999/11/22 16:36:31Z  HJOrtmann
 * - MP: Kosmetik
 * Revision 1.44  1999/11/18 12:59:50Z  HJOrtmann
 * - HJO/MP: ActivateProtocol nur f¸r BKanal
 * Revision 1.43  1999/11/17 13:16:19Z  HJOrtmann
 * - HJO/MP: bei pending AKT_REQs Protokoll richtig umschalten (T1)
 * Revision 1.42  1999/11/09 09:27:11Z  HJOrtmann
 * - HJO: weniger warnings
 * Revision 1.41  1999/09/10 14:11:47Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.40  1999/09/06 11:20:28Z  HJOrtmann
 * - HJO/MP: AUTOFRAME und !COMPRESSION
 * Revision 1.39  1999/07/02 13:45:59  HJOrtmann
 * - HJO: ResetAllRessources
 * Revision 1.38  1999/06/11 09:20:56  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.37  1999/06/07 16:34:07  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.36  1999/05/04 13:19:49  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.35  1999/03/30 11:21:24  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.34  1998/12/09 15:41:28  HJOrtmann
 * - HJO/MP: neue Variable(nname) f¸r Reset und X25
 * Revision 1.33  1998/11/11 16:14:00  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.32  1998/03/09 10:47:00  HJOrtmann
 * - HJO/MP: T1 ƒnderungen (Speichern der B2 Header)
 * Revision 1.31  1998/01/16 15:23:20  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.30  1997/12/19 11:40:55  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.29  1997/12/18 15:55:39  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.28  1997/10/21 16:22:58  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.27  1997/10/17 10:24:16  hjortmann
 * - HJO: Probleme bei B1 V1.4 und Nutzung OnChipSpeicher
 *        Optimierung raus; weitere Untersuchung notwendig !
 * Revision 1.26  1997/10/10 15:24:45  hjortmann
 * - HJO: f¸r B1/T1 B2_CurrentMaschine auf dem 'schnellen' RAM anlegen
 * Revision 1.25  1997/03/27 09:35:18  HJORTMANN
 * - HJO: Erzeugen der B-Kanal-Maschinen als Array; damit Selektion Åber Index
 *        mîglich; kein lineares Suchen mehr
 * Revision 1.24  1997/01/30 14:59:44  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.23  1996/11/22 13:22:23  HJORTMANN
 * - HJO: X.75 Parameter abhÑngig von der Ebene1 patchbar setzen (wg. GSM)
 * Revision 1.22  1996/11/01 12:32:23  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.21  1996/10/29 18:11:00  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.20  1996/10/24 12:24:21  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.19  1996/10/07 12:16:31  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.18  1996/10/02 15:32:40  HJORTMANN
 * - HJO/MP: U/SFrame Handles verschieden von I Frame Handles
 * Revision 1.17  1996/09/27 10:44:17  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.16  1996/09/23 12:46:50  HJORTMANN
 * - HJO/MP: fÅr T1 (MUNICH) SFrames kopieren (T1_B)
 * Revision 1.15  1996/09/09 15:08:36  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.14  1996/07/26 14:58:22  HJORTMANN
 * - HJO/MP: V.42bis XID Parameter ist abhÑngig von DTE/DCE
 * Revision 1.13  1996/07/24 18:36:49  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.12  1996/07/23 14:23:57  HJORTMANN
 * - HJO/MP: B2 Timerwerte nur bei X.31 oder V.120 Ñndern
 * Revision 1.11  1996/07/23 11:14:49  HJORTMANN
 * - HJO: ohne V.120
 * Revision 1.10  1996/07/23 10:36:38  HJORTMANN
 * - HJO/MP: V.120 define falsch
 * Revision 1.9  1996/07/18 16:39:48  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.8  1996/06/21 15:57:55  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.7  1996/06/17 19:57:33  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.6  1996/06/17 17:46:44  HJORTMANN
 * - HJO/MP: D2 nach CTS/2
 *           V.42bis first try...
 * Revision 1.5  1996/05/28 14:29:52  HJORTMANN
 * - HJO/MP: T1/N2 fÅr X.75 (B-Kanal) patchbar machen
 * Revision 1.4  1996/04/23 16:50:18  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.3  1996/04/16 17:13:07  HJORTMANN
 * -HJO: PICO Åbersetzbar (weniger Code)
 * Revision 1.2  1996/03/12 16:52:35  Diego
 * - Diego: !defined (FAX) angepa·t
 * Revision 1.1  1996/03/08 16:21:19  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b2_send.h"
#include "b2_queue.h"
#include "err20.h"
#include "d2_base.h"
#include "mem_sub.h"
#include "critical.h"
#include "b2_reset.h"
#include "patch.h"
#include "b2_v42.h"
#include "bconsts.h"
#include "mdebug.h"
#include "b2_base.h"
#include "timercb.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
static  B2T_Machine          *B2_BMachinen = NULL;
#endif /* ! defined(NO_BCHANNEL) */
B2T_Machine                  *B2_DMachineAnker[D_MAXCHANNEL] = {NULL};
B2T_D1State                  B2_D1State[D_MAXCHANNEL] = {B2C_D1Disconnect};
B2TSc_Info                   B2Sc_Info;
B2T_Machine                  *B2_CurrentMachine = NULL;
#if defined(X31) || defined(MULTI_D2)
static B2T_Machine           *B2Co_LastDX31Machine[D_MAXCHANNEL] = {NULL};
static int                   B2Co_X31AnkerTabelle[B_MAXX31CHANNEL];
#endif /* definded(X31) */
#if defined(DTRANSP_OVER_B)
static B2T_Machine           *B2Co_DOverBAnker[B_MAX_DTRANSP_CHANNEL]
                             = {NULL};
#endif /* defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION)
/* So steht der Defaultstring in der Capi-Spec */
BYTE                         B2_XidV42bisDefault[B2C_X75XidInfoSize + 1]
="\xf0\x00\x16\x00\x0a""CAPI20/X75""\x01\x01\x03\x02\x02\x08\x00\x03\x01\xfa";
                                          /* ^           ^               ^ */
                                          /* Direction   P1              P2*/
#endif /* defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NDEBUG)
static int _B2Co_GetDAnker
#else /* ! defined(NDEBUG) */
int B2Co_GetDAnker
#endif /* ! defined(NDEBUG) */
     (ChT_Channel            ChanId)
{
    assert(! ChM_IsBChan(ChanId));
    if ( ChM_IsDChan(ChanId)
#        if defined(DTRANSP_OVER_B)
         || (ChM_IsDOverBChan(ChanId))
#        endif /* defined(DTRANSP_OVER_B) */
       )
    {
        return ChM_GetChannelNr(ChanId);
    }
#   if defined(X31)
    return B2Co_X31AnkerTabelle[ChM_GetChannelNr(ChanId)];
#   else /* defined(X31) */
    return 0;
#   endif /* defined(X31) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NDEBUG)
int B2Co_GetDAnker
     (ChT_Channel            ChanId)
{
    int                      ret;

    ret = _B2Co_GetDAnker(ChanId);
    assert(ret < D_MAXCHANNEL);
    return ret;
}
#endif /* ! defined(NDEBUG) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Co_SetCapiDefaults(void)
{
    /* per Default wird X75 eingestellt */
#   if defined(AUTOFRAME)
    EnterCritical();
    B2Vc_Service = B2C_ServiceX75;
    LeaveCritical();
    B2Vc_ServiceFromSetProtocol = B2C_ServiceX75;
#   else /* defined(AUTOFRAME) */
    B2Vc_Service = B2C_ServiceX75;
#   endif /* defined(AUTOFRAME) */
    B2Vc_B3AdresseB = B2CCo_B3DefaultAdresseB;
    B2Vc_B3AdresseA = B2CCo_B3DefaultAdresseA;
    /* Default Adressen setzen. Beachte DKanal, da durch SetProtokoll die */
    /* Adressen im DKanal nicht verÑndert werden. */
    B2Vc_ResponseAdresse = B2Vc_B3AdresseB;
    B2Vc_CommandAdresse = B2Vc_B3AdresseA;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X31) || defined(MULTI_D2)
BOOL B2Co_SelectDMachinesByTeiAndChanId
     ( B2T_Tei               Tei,
       ChT_Channel           ChanId
     )
{
#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
    B2_CurrentMachine = Liste_SelectFirst
                        (B2_DMachineAnker[B2Co_GetDAnker(ChanId)]);
    while (B2_CurrentMachine != NULL)
    {
        if ((B2Vc_Tei == Tei) && (B2Vc_ChanId == ChanId))
        {
            return TRUE;
        }
        B2_CurrentMachine = Liste_SelectNext(B2_CurrentMachine);
    }
#   if ! defined(NDEBUG)
    CA_PRINTF("[%x]SelectByTei invalid", ChanId);
#   endif /* ! defined(NDEBUG) */
    return FALSE;
}
#endif /* definded(X31) */
/*-------------------------------------------------------------------------*\
 * Selektiere NéCHSTE und SENDEWILLIGE Mixed-/D-Kanal-Machine
\*-------------------------------------------------------------------------*/
#if defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B)
void B2Co_TxIrqSelectNextNonBMachine
     (ChT_Channel            ChanId)
{
    int                      Index;

    Index = B2Co_GetDAnker(ChanId);
    /* Nachfolger Machine selektieren */
    if (B2Co_LastDX31Machine[Index] == NULL)
    {
        /* Bisher noch keine Machine selektiert (Direkt nach Treiberstart) */
        B2_CurrentMachine = B2_DMachineAnker[Index];
        B2Co_LastDX31Machine[Index] = B2_CurrentMachine;
    }
    else
    {
        /* Finde die "NéCHSTE" Machine. */
#       if defined(DTRANSP_OVER_B)
        if ( B2Co_LastDX31Machine[Index]
             == B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)]
           )
        {
            B2_CurrentMachine = B2_DMachineAnker[Index];
        }
        else
#       endif /* defined(DTRANSP_OVER_B) */
        {
            B2_CurrentMachine = Liste_SelectNext(B2Co_LastDX31Machine[Index]);
            if (B2_CurrentMachine == NULL)
            {
#               if defined(DTRANSP_OVER_B)
                B2_CurrentMachine = B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)];
#               else /* defined(DTRANSP_OVER_B) */
                /* Es gab keine Nachfolgermachine. Also nimm die erste */
                B2_CurrentMachine = B2_DMachineAnker[Index];
#               endif /* defined(DTRANSP_OVER_B) */
            }
        }
    }
    assert(B2_CurrentMachine != NULL);
    /* Habe jetzt irgendeine NACHFOLGER-Machine. Selektiere NICHT-B-Kanal- */
    /* Machine die "sendewillig" ist. */
    do
    {
        assert(! ChM_IsBChan(B2Vc_ChanId));
        /* Mixed/D-Kanal wÑre schon mal gefunden. */
        if (B2VrTx_ReqToE1Send)
        {
            /* Machine ist sogar sendewillig. Treffer */
            B2Co_LastDX31Machine[Index] = B2_CurrentMachine;
            assert(B2_CurrentMachine != NULL);
            return;
        }
#       if defined(DTRANSP_OVER_B)
        if (B2_CurrentMachine == B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)])
        {
            B2_CurrentMachine = B2_DMachineAnker[Index];
        }
        else
#       endif /* defined(DTRANSP_OVER_B) */
        {
            B2_CurrentMachine = Liste_SelectNext(B2_CurrentMachine);
            if (B2_CurrentMachine == NULL)
            {
#               if defined(DTRANSP_OVER_B)
                B2_CurrentMachine = B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)];
#               else /* defined(DTRANSP_OVER_B) */
                /* Es gab keine Nachfolgermachine. Also nimm die erste */
                B2_CurrentMachine = B2_DMachineAnker[Index];
#               endif /* defined(DTRANSP_OVER_B) */
            }
        }
    } while (B2_CurrentMachine != B2Co_LastDX31Machine[Index]);
    assert(B2_CurrentMachine != NULL);
}
#endif /* defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(DTRANSP_OVER_B)
void B2Co_SendToAllDOverBChannels
     ( USHORT                Message,
       USHORT                Param1,
       USHORT                Param2
     )
{
    B2T_Machine              *Machine;

    assert(ChM_IsDChan(B2Vc_ChanId));
    Machine = B2Co_DOverBAnker[ChM_GetChannelNr(B2Vc_ChanId)];
    B2_Enqueue32
    (Message, Param1, Param2, Machine->Config.Descript.ChanId);
}
#endif /* defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X31)
void B2Co_SendToAllMixedChannels
     ( USHORT                Message,
       USHORT                Param1,
       USHORT                Param2
     )
{
    B2T_Machine              *Machine;

#   if defined(DTRANSP_OVER_B)
    assert(! ChM_IsDOverBChan(B2Vc_ChanId));
#   endif /* defined(DTRANSP_OVER_B) */
    /* Selectiere erste B2-Kanal-Struktur */
    Machine = Liste_SelectFirst
              (B2_DMachineAnker[B2Co_GetDAnker(B2Vc_ChanId)]);
    while (Machine != NULL)
    {
        if (ChM_IsMixChan(Machine->Config.Descript.ChanId))
        {
            B2_Enqueue32( Message, Param1, Param2,
                          Machine->Config.Descript.ChanId
                        );
        }
        /* Selektiere nÑchste B2-Struktur */
        Machine = Liste_SelectNext(Machine);
    }
}
#endif /* definded(X31) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Co_SelectChanInfo
     (ChT_Channel            ChanId)
{
    B2T_Machine              *Machine;

#   if ! defined(NO_BCHANNEL)
    if (ChM_IsBChan(ChanId))
    {
        /* Sicherstellen der Optimierung. Nur gÅltig im B-Kanal! */
        assert(ChM_GetChannelNr(ChanId) == ChanId);
        EnterCritical();
        B2_CurrentMachine = &B2_BMachinen[ChanId];
        LeaveCritical();
        assert(B2Vc_ChanId == ChanId);
        return;
    }
#   endif /* ! defined(NO_BCHANNEL) */
#   if defined(DTRANSP_OVER_B)
    if (ChM_IsDOverBChan(ChanId))
    {
        EnterCritical();
        B2_CurrentMachine = B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)];
        LeaveCritical();
        assert(B2Vc_ChanId == ChanId);
        return;
    }
#   endif /* defined(DTRANSP_OVER_B) */
    /* Selectiere erste D2/Mix-Kanal-Struktur */
    Machine = Liste_SelectFirst(B2_DMachineAnker[B2Co_GetDAnker(ChanId)]);
    while (Machine != NULL)
    {
        if (Machine->Config.Descript.ChanId == ChanId)
        {
            EnterCritical();
            B2_CurrentMachine = Machine;
            LeaveCritical();
            return;
        }
        /* Selektiere nÑchste B2-Struktur */
        Machine = Liste_SelectNext(Machine);
    }
#   if ! defined(NDEBUG)
    CA_PRINTF("B2Co_SelectChanInfo(INVALCHAN)");
#   endif /* ! defined(NDEBUG) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Co_InitKanalMachine
       ( ChT_Channel         ChanId,
         B2T_Tei             Tei,
         B2T_Sapi            Sapi,
         BYTE                CountSequenzNumber
       )
{
    B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
    B2Vc_Tei = Tei;
    B2Vc_Sapi = Sapi;
    /* B2-Protokoll einstellen. */
    B2Vc_ChanId = ChanId;
    /* Einstellen der Defaults laut Capi-Spec */
    B2Co_SetCapiDefaults();
    /* Es gibt zur Zeit keine Frames die confirmiert werden sollen. */
    Liste_Init(B2VrTx_PendingConf);
    /* Es gibt zur Zeit keine Frames die gesendet werden sollen. */
    Liste_Init(B2VrTx_PendingFrames);
    /* Anzahl Frame-Numbers */
    B2Vc_CountSeqNumbers = CountSequenzNumber;
    /* Kein Frame alloziert. */
    B2MRx_SetAllFramesFree();
    /* Ebene 2 == D-Kanal und Ebene 3 == DKanal */
    switch (ChM_GetChannelTyp(ChanId))
    {
#       if defined(DTRANSP_OVER_B)
        case ChC_IsDOverBChan :
#       endif /* defined(DTRANSP_OVER_B) */
        case ChC_DChanId:
            B2Vc_TxWindowSize = B2CCo_X75MinimumWindowSize;
            B2Vc_RxWindowSize = B2CCo_X75MinimumWindowSize;
            B2Vc_AckTimeout = B2CCo_LapdAckTimeoutT200;
            /* Count plus 1 !!! WICHTIG !!! */
            B2Vc_RetransCount = B2CCo_LapdRetransCountN200 + 1;
            break;
#       if (! defined(NO_BCHANNEL))
        case ChC_BChanId:
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE) (B2CCo_X75NumberOfHandles - 1);
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE) (B2CCo_X75NumberOfHandles - 1);
            B2Vc_AckTimeout = *GET_PATCH_VALUE
                              ( ChM_GetChannelInterface(ChanId),
                                PATCH_X75_T1_INDEX
                              );
            B2Vc_RetransCount = *GET_PATCH_VALUE
                                ( ChM_GetChannelInterface(ChanId),
                                  PATCH_X75_N2_INDEX
                                );
            break;
#       endif /* (! defined(NO_BCHANNEL)) */
        #if defined(X31)
        case ChC_MixChanId:
            B2Vc_TxWindowSize = B2CCo_X75MixChanWindowSize;
            B2Vc_RxWindowSize = B2CCo_X75MixChanWindowSize;
            B2Vc_AckTimeout = B2CCo_LapdAckTimeoutT200;
            /* Count plus 1 !!! WICHTIG !!! */
            B2Vc_RetransCount = B2CCo_LapdRetransCountN200 + 1;
            break;
        #endif /* definded(X31) */
    }
    /* SharedInitialiserung */
    B2Re_InitRxTxMachine();
    /* Machine hat noch kein Aktiv-Signal empfangen (Ebene 1 ist tot) */
    B2Vc_State = B2C_State0_Initial;
    /* Zur Zeit lÑuft kein Timer. */
    B2Vc_RunningTimerHandle = B2CTx_NoHandle;
}
/*-------------------------------------------------------------------------*\
 * Configuration der X75-Machine
\*-------------------------------------------------------------------------*/
void B2Co_CreateKanalMachinen
     ( ChT_ChannelId         ChanTyp,
       USHORT                MinChanId,
       USHORT                MaxChanId,
       BYTE                  CountSequenzNumber,
       BYTE                  MaxB2HeaderSize,
       B2T_Tei               Tei,
       B2T_Sapi              Sapi
     )
{
    BYTE                     Handle;
    B2TTx_IframeBuffer       *B2Tx_IFrame;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    ChT_Channel              ChanId;
    USHORT                   Count;
    B2T_Machine              *Machinen;
    BYTE                     *Mempool;
    USHORT                   MempoolSize;
#   if defined(X31)
    int                      AnkerIndex;

    /* Tabelle wird zuviel initialisiert (nur fÅr X.31), aber egal. */
    for (AnkerIndex = 0; AnkerIndex < B_MAXX31CHANNEL; AnkerIndex++)
    {
        B2Co_X31AnkerTabelle[AnkerIndex] = AnkerIndex
                                           / (B_MAXX31CHANNEL / D_MAXCHANNEL);
    }
#   endif /* defined(X31) */
    MempoolSize = (sizeof(B2TTx_IframeBuffer) * B2CCo_X75NumberOfHandles)
                  + (sizeof(B2TRx_X75Buffer) * B2CRx_X75MaxFrames)
                  + (MaxB2HeaderSize * B2CCo_X75NumberOfHandles)
                  + (MaxB2HeaderSize * B2CTx_CountUframeHandle)
                  + (MaxB2HeaderSize * B2CRx_X75MaxFrames);
    Machinen = MEM_SubAlloc( NULL,
                             (MaxChanId - MinChanId + 1)
                             * sizeof(B2T_Machine)
                           );
    assert(Machinen != NULL);
#   if (! defined(NO_BCHANNEL))
    if (ChanTyp == ChC_BChanId)
    {
        B2_BMachinen = Machinen;
    }
#   endif /* (! defined(NO_BCHANNEL)) */
    for (Count = MinChanId; Count <= MaxChanId; Count++)
    {
        ChanId = (ChT_Channel) ChM_CreateChanId(ChanTyp, Count);
        /* Machine Informationen. */
        B2_CurrentMachine = &Machinen[Count];
        memset(B2_CurrentMachine, 0x00, sizeof(B2T_Machine));
        switch (ChM_GetChannelTyp(ChanId))
        {
            #if defined(DTRANSP_OVER_B)
            case ChC_IsDOverBChan :
                B2Co_DOverBAnker[ChM_GetChannelNr(ChanId)]
                = B2_CurrentMachine;
                break;
            #endif /* defined(DTRANSP_OVER_B) */
            #if defined(X31)
            case ChC_MixChanId:
            #endif /* definded(X31) */
            case ChC_DChanId:
                Liste_Append
                ( &B2_DMachineAnker[B2Co_GetDAnker(ChanId)],
                  B2_CurrentMachine
                );
                break;
        }
        Mempool = MEM_SubAlloc(NULL, MempoolSize);
        assert(Mempool != NULL);
        memset(Mempool, 0x00, MempoolSize);
        /* Verteile den Speicher: */
        /* Verwaltungsstrukturen der TxBuffer (IFrames). */
        B2VcTx_Buffer.IFrames = (B2TTx_IframeBuffer *) Mempool;
        Mempool += sizeof(B2TTx_IframeBuffer) * B2CCo_X75NumberOfHandles;
        /* Verwaltungsstrukturen der RxBuffer */
        B2Vc_ConfigPart.RxBuffer = (B2TRx_X75Buffer*) Mempool;
        Mempool += (sizeof(B2TRx_X75Buffer) * B2CRx_X75MaxFrames);
        /* X75-Kîpfe in der TX Iframe-Verwaltungsstruktur. */
        for (Handle = 0; Handle < B2CCo_X75NumberOfHandles; Handle++)
        {
            B2MTx_SelectIframe(Handle);
            /* Alloziere X75-Kopf */
            B2VTx_IframeHeader = Mempool;
            Mempool += MaxB2HeaderSize;
        }
        /* X75-Kîpfe in der RX Verwaltungsstruktur. */
        for (Handle = 0; Handle < B2CRx_X75MaxFrames; Handle++)
        {
            B2MRx_SelectCurrBuffer(Handle);
            /* Alloziere X75-Kopf fÅr Frames. Da mu· ein Frmr-Frame Modulo 8 */
            /* reinpassen */
            B2VcRx_CurrBufferFrame = Mempool;
            Mempool += MaxB2HeaderSize;
        }
        /* X75-Kîpfe Uframe/Sframe */
        for (Handle = 0; Handle < B2CTx_CountUframeHandle; Handle++)
        {
            /* Alloziere X75-Kopf fÅr grî·tes U-Frame (und S-Frame implizit). */
            B2MTx_UFrames(Handle + B2CTx_BaseUframeHandle) = Mempool;
            Mempool += MaxB2HeaderSize;
        }
        if (! ChM_IsBChan(ChanId))
        {
            /* Hole Datenbereich fÅr das TX-UiFrame */
            B2Vc_UiData = MEM_SubAlloc(NULL, B2CSc_Q921TeiManagementLength);
        }
#       if defined(B2V42LAPM)
        Liste_Init(B2Vc_TxSRejQueue);
        Liste_Init(B2VrTx_SRejectedIframeQueue);
#       endif /* defined(B2V42LAPM) */
#       if defined(T1_B)
        /* X75-Sframe-Kîpfe fÅr T1-Kopie reservieren */
        for ( Handle = 0; Handle < (B2CTx_CountSIframeIrqBufferMask + 1);
              Handle++
            )
        {
            B2VcTx_T1SIFrameIrqBuffer[Handle] = MEM_SubAlloc
                                                (NULL, MaxB2HeaderSize);
        }
#       endif /* defined(T1_B) */
        /* Alle Daten alloziiert, jetzt den Rest initialisieren. */
        if (ChanTyp == ChC_DChanId)
        {
            Tei = *GET_PATCH_VALUE(Count, PATCH_TEI_INDEX);
        }
        B2Co_InitKanalMachine(ChanId, Tei, Sapi, CountSequenzNumber);
#       if defined(D2_NO_LAPD)
        if (! ChM_IsBChan(ChanId))
        {
            B2Vc_Service = B2C_ServiceTransparent;
        }
#       endif /* defined(D2_NO_LAPD) */
        #if defined(DTRANSP_OVER_B)
        if (ChM_IsDOverBChan(ChanId))
        {
            B2Vc_Service = B2C_ServiceTransparent;
        }
        #endif /* defined(DTRANSP_OVER_B) */
#       if defined(PPPoEther)
        B2Vc_PPPoEInitDone = FALSE;
        B2Vc_PPPoeDisconnectMessage = NULL;
#       endif /* defined(PPPoEther) */
    }
}

/*-------------------------------------------------------------------------*\
 * ChangeTEI der X75-Machine
\*-------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(__linux__)
void B2Co_ChangeTEI (int Interface, B2T_Tei Tei) {
    B2T_Machine              *B2_OldMachine;
	ChT_Channel              ChanId = (ChT_Channel) ChM_CreateChanId(ChC_DChanId, Interface);
	if (D2M_IsFixedTei(Tei) || D2M_IsBroadcastTei(Tei)) {
		EnterCritical();
    	/* Merke die alte Machine (evtl. gerade unterbrochen) */
    	B2M_SaveOldMachine();
    	/* Selektiere die Machine */
    	B2Co_SelectChanInfo((ChT_Channel) ChanId);
    	B2Vc_Tei = Tei;
        if (D2M_IsFixedTei(Tei)) {
            switch (B2Vc_State)
            {
                case B2C_State3_D2EstablishAwaitingTei :
                case B2C_State2_D2AssignAwaitingTei :
				case B2C_State1_D2TeiUnassigned :
					B2Vc_State = B2C_State4_Disconnect;
					break;	
				default:
					break;	
			}
        } else {
        	if (B2Vc_State == B2C_State4_Disconnect) {
				B2Vc_State = B2C_State1_D2TeiUnassigned;
			}
		}
		B2M_RestoreOldMachine();
		LeaveCritical();
	}
}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/

/*-------------------------------------------------------------------------*\
 * Darf und mu· nur einmal aufgerufen werden. Wird an Welt exportiert.
 * Als Tei mu· ein NON-FIXED-TEI-Wert angegeben werden.
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
void B2Co_Configure(void)
{
    assert(B2_BMachinen == NULL);
#   if defined(COMPRESSION)
    B2_V42bisInit();
#   endif /* defined(COMPRESSION) */
    /* Erzeuge BKanaele */
    B2Co_CreateKanalMachinen
    ( ChC_BChanId, 0, B_MAXCHANNEL - 1, B2CCo_X75Modulo8,
#     if defined(V120)
      B2CCo_X75SizeOfUHeaderFrmr128 + B2CCo_V120MaxHeaderSize,
#     else /* definded(V120) */
      B2CCo_X75SizeOfUHeaderFrmr8,
#     endif /* definded(V120) */
      0, 0
    );
}
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*\
 * TRUE, falls Adressen, Modulomode oder WindowSize fehlerhaft.
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
static BOOL B2Co_X75LapBValuesWrong
       (_cap20_X75Base       *X75)
{
    /* Adresse mÅssen verschieden sein. BKanal nur Modulo 8 und die */
    /* Mindestwindowsize mu· gewahrt sein. */
    return (X75->X75_addressA == X75->X75_addressB)
           || (X75->X75_ModuloMode != B2CCo_X75Modulo8)
           || B2MCo_OutOfRange( B2CCo_X75MinimumWindowSize,
                                X75->X75_WindowSize,
                                (B2CCo_X75NumberOfHandles - 1)
                              );
}
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) && defined(COMPRESSION)
int B2Co_X75DirectionToCapiDirection
    (int                     X75Direction)
{
    BOOL                     IsDTE;

    IsDTE = (B2Vc_CommandAdresse == B2Vc_B3AdresseB);
    switch (X75Direction)
    {
        case 1:
            return (IsDTE) ? 2 : 1;
        case 2:
            return (IsDTE) ? 1 : 2;
        case 3:
            return 0;
    }
    return 3;
}
#endif /* (! defined(NO_BCHANNEL)) && defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) && defined(COMPRESSION)
static int B2Co_CapiDirectionToX75Direction
        (int                 CapiDirection)
{
    BOOL                     IsDTE;

    IsDTE = (B2Vc_CommandAdresse == B2Vc_B3AdresseB);
    switch (CapiDirection)
    {
        case 0:
            return 3;
        case 1:
            return (IsDTE) ? 2 : 1;
        case 2:
            return (IsDTE) ? 1 : 2;
    }
    return 0;
}
#endif /* (! defined(NO_BCHANNEL)) && defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) && defined(COMPRESSION)
void B2Co_CreateCapiXidPlusParameter
     ( int                   Direction,
       int                   ParameterP1,
       int                   ParameterP2
     )
{
    if (B2Vc_TxXidV42bisPart == NULL)
    {
        B2Vc_TxXidV42bisPart = MEM_SubAlloc(NULL, B2C_X75XidInfoSize);
    }
    /* Automat MU· XID-Platz haben */
    assert(B2Vc_TxXidV42bisPart != NULL);
    EnterCritical();
    /* Defaultwerte laut Capi-Spec fÅr XID. */
    memcpy(B2Vc_TxXidV42bisPart, B2_XidV42bisDefault, B2C_X75XidInfoSize);
    /* Jetzt die Variablen Felder ausfÅllen */
    B2Vc_TxXidV42bisPart[B2C_XidDirectionOffset]
                         = (BYTE) B2Co_CapiDirectionToX75Direction(Direction);
    B2Vc_TxXidV42bisPart[B2C_XidParameterP1Offset]
                                                  = (BYTE) (ParameterP1 >> 8);
    B2Vc_TxXidV42bisPart[B2C_XidParameterP1Offset + 1]
                                                = (BYTE) (ParameterP1 & 0xff);
    B2Vc_TxXidV42bisPart[B2C_XidParameterP2Offset] = (BYTE) ParameterP2;
    LeaveCritical();
}
#endif /* (! defined(NO_BCHANNEL)) && defined(COMPRESSION) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
static void B2_SetTimerByProtocol
       (
#        if defined(GSM)
         BOOL                Gsm,
#        endif /* defined(GSM) */
         _cap20_B2Protocol   B2Proto
       )
{
    switch (B2Proto)
    {
#       if defined(V120) || defined(DTRANSP_OVER_B) || defined(X31)
#       if defined(V120)
        case CAP20_B2_V120_ASYNC :
        case CAP20_B2_V120_TRANSP :
#       endif /* definded(V120) */
#       if defined(DTRANSP_OVER_B)
        case CAP20_B2_DTranspOverB :
#       endif /* defined(DTRANSP_OVER_B) */
#       if defined(X31)
        case CAP20_B2_LAPD :
#       endif /* definded(X31) */
            B2Vc_AckTimeout = B2CCo_LapdAckTimeoutT200;
            /* Count plus 1 !!! WICHTIG !!! */
            B2Vc_RetransCount = B2CCo_LapdRetransCountN200 + 1;
            return;
#       endif /* defined(V120) || defined(DTRANSP_OVER_B) || defined(X31) */
        default :
#           if defined(GSM)
            if (Gsm)
            {
                B2Vc_AckTimeout = *GET_PATCH_VALUE
                                  ( ChM_GetChannelInterface(B2Vc_ChanId),
                                    PATCH_GSM_T1_INDEX
                                  );
                B2Vc_RetransCount = *GET_PATCH_VALUE
                                    ( ChM_GetChannelInterface(B2Vc_ChanId),
                                      PATCH_GSM_N2_INDEX
                                    );
            }
            else
#           endif /* defined(GSM) */
            {
                B2Vc_AckTimeout = *GET_PATCH_VALUE
                                  ( ChM_GetChannelInterface(B2Vc_ChanId),
                                    PATCH_X75_T1_INDEX
                                  );
                B2Vc_RetransCount = *GET_PATCH_VALUE
                                    ( ChM_GetChannelInterface(B2Vc_ChanId),
                                      PATCH_X75_N2_INDEX
                                    );
            }
            return;
    }
}
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*\
 * return : INF_NoError
 *          ERR_B2ProtocolNotSupported
 *          ERR_B2ProtocolParameterNotSupported
 *          ERR_MessageNotSupportedInCurrentState
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
static USHORT B2Co_SetProtocolNoTestCurrentMachine
        ( _cap20_B2Protocol    B2Proto,
          _cap20_protoB2Params *B2Values,
          B2T_Service          B2Service,
#         if defined(COMPRESSION) || defined(B2V42LAPM)
          int                  Blocksize,
#         endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
          BOOL                 Initiator
#         if defined(GSM)
          , BOOL               Gsm
#         endif /* defined(GSM) */
        )
{
#   if defined(B2V42LAPM) && defined(COMPRESSION)
    unsigned                 V42_Direction = B2CCo_V42LapMParameterDirection;
    unsigned                 V42_ParameterP1 = B2CCo_V42LapMParameterP1;
    unsigned                 V42_ParameterP2 = B2CCo_V42LapMParameterP2;
#   endif /* if defined(B2V42LAPM) && defined(COMPRESSION) */

    /* Wechseln nur im State Disconnect erlaubt. */
    switch (B2Vc_State)
    {
        case B2C_State0_Initial :
        case B2C_State1_D2TeiUnassigned :
        case B2C_State2_D2AssignAwaitingTei :
        case B2C_State3_D2EstablishAwaitingTei :
        case B2C_State100_InitialPendingAktEstablish :
        case B2C_State110_InitialPendingAktEstablishRelease :
        case B2C_State4_Disconnect :
        case B2C_State101_InitialPendingAkt_X25ActD1Deact :
        case B2C_State102_X31DeactivatedD1Activated :
        case B2C_State109_InitialPendingAktDeakt :
            break;
        case B2C_State5_AwaitingEstablishUa :
        case B2C_State105_AwaitingEstablishPendingRelease :
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State8_TimerRecovery :
        case B2C_State111_B2PendingDeakt :
        case B2C_State112_B2PendingDeaktAkt :
        case B2C_State113_B2PendingDeaktAktEstablish :
        case B2C_State115_B2AwaitingB3Establish :
        case B2C_State108_B2WaitFrmrResp :
        default :
            return ERR_MessageNotSupportedInCurrentState;
    }
#   if defined(COMPRESSION)
    /* Tx-Xid falls vorhanden zerstîren (ggf. Protokollswitch). */
    if (B2Vc_TxXidV42bisPart != NULL)
    {
         MEM_SubFree(NULL, B2Vc_TxXidV42bisPart);
         B2Vc_TxXidV42bisPart = NULL;
    }
#   endif /* defined(COMPRESSION) */
#   if defined(B2V42LAPM)
    if (B2Vc_TxXidV42Part != NULL)
    {
         MEM_SubFree(NULL, B2Vc_TxXidV42Part);
         B2Vc_TxXidV42Part = NULL;
    }
    /* Initial werden SRej verboten */
    B2Vc_WithSRej = FALSE;
#   endif /* defined(B2V42LAPM) */
    /* ProtokollabhÑngig die Werte ablegen */
    switch (B2Proto)
    {
#       if defined(B2V42LAPM)
        case CAP20_B2_V42LAPM :
#           if defined(COMPRESSION)
            B2_V42bisSetParams
            ( B2Vc_ChanId, Blocksize, &V42_Direction, &V42_ParameterP1,
              &V42_ParameterP2
            );
            B2Co_CreateCapiXidPlusParameter
            (V42_Direction, V42_ParameterP1, V42_ParameterP2);
#           endif /* defined(COMPRESSION) */
            B2Vc_TxXidV42Part = B2Bu_CreateCapiXidV42PlusParameter
                                (Blocksize, B2CCo_V42LapMParameterWindowSize);
            /* Initial sind SRej erlaubt */
            B2Vc_WithSRej = TRUE;
            /* Jetzt den X75-Teil */
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE) B2CCo_V42LapMParameterWindowSize;
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE) B2CCo_V42LapMParameterWindowSize;
            /* Erstmal sind wird Dce Åbernehmen. */
            B2Vc_CountSeqNumbers = B2CCo_X75Modulo128;
            B2Vc_Dlci = B2CCo_V42LapMDefaultDlci;
            B2Vc_B3AdresseB = B2CCo_B3DefaultAdresseB;
            B2Vc_B3AdresseA = B2CCo_B3DefaultAdresseA;
            break;
#       endif /* defined(B2V42LAPM) */
#       if defined(AUTOFRAME) && defined(COMPRESSION)
        case CAP20_B2_AVM_AutoFrameMode :
#       endif /* defined(AUTOFRAME) && defined(COMPRESSION) */
#       if defined(COMPRESSION)
        case CAP20_B2_V42 :
            B2_V42bisSetParams( B2Vc_ChanId, Blocksize,
                                &B2Values->p_V42.V42_Direction,
                                &B2Values->p_V42.V42_ParameterP1,
                                &B2Values->p_V42.V42_ParameterP2
                              );
            B2Co_CreateCapiXidPlusParameter
            ( B2Values->p_V42.V42_Direction, B2Values->p_V42.V42_ParameterP1,
              B2Values->p_V42.V42_ParameterP2
            );
            /* Jetzt den X75-Teil */
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE)
                                B2Values->p_V42.X75_Base.X75_WindowSize;
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE)
                                B2Values->p_V42.X75_Base.X75_WindowSize;
            /* Ablage der Addresskodierungen. */
            B2Vc_B3AdresseB = (BYTE) B2Values->p_V42.X75_Base.X75_addressB;
            B2Vc_B3AdresseA = (BYTE) B2Values->p_V42.X75_Base.X75_addressA;
            /* Erstmal sind wird Dce Åbernehmen. */
            B2Vc_CountSeqNumbers = (BYTE)
                                   B2Values->p_V42.X75_Base.X75_ModuloMode;
            break;
#       endif /* defined(COMPRESSION) */
#       if defined(V120)
        case CAP20_B2_V120_TRANSP :
        case CAP20_B2_V120_ASYNC :
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            B2Vc_Lli = (B2Values->p_X75.X75_Base.X75_addressB << 8)
                       | B2Values->p_X75.X75_Base.X75_addressA;
            B2Vc_CountSeqNumbers = B2CCo_X75Modulo128;
            break;
#       endif /* definded(V120) */
#       if defined(AUTOFRAME) && (! defined(COMPRESSION))
        case CAP20_B2_AVM_AutoFrameMode :
#       endif /* defined(AUTOFRAME) && (! defined(COMPRESSION)) */
        case CAP20_B2_X75 :
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            /* Ablage der Addresskodierungen. */
            B2Vc_B3AdresseB = (BYTE) B2Values->p_X75.X75_Base.X75_addressB;
            B2Vc_B3AdresseA = (BYTE) B2Values->p_X75.X75_Base.X75_addressA;
            /* Erstmal sind wird Dce Åbernehmen. */
            B2Vc_CountSeqNumbers = (BYTE)B2Values->p_X75.X75_Base.X75_ModuloMode;
            break;
#       if defined(PPPoEther)
        case CAP20_B2_PPPOE :
            break;
#       endif /* defined(PPPoEther) */
#       if defined(X31)
        case CAP20_B2_LAPD :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
#               if ! defined(NDEBUG)
                CA_PRINTF("LAPD auf normalen BChan");
#               endif /* ! defined(NDEBUG) */
                return ERR_B2ProtocolNotSupported;
            }
            B2Vc_Tei = (BYTE) (B2Values->p_X75.X75_Base.X75_addressA >> 1);
            B2Vc_Sapi = D2C_SapiForX31;
            /* Ablage des WindowSize fÅr TX. */
            B2Vc_TxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            /* Ablage des WindowSize fÅr RX. */
            B2Vc_RxWindowSize = (BYTE)
                                B2Values->p_X75.X75_Base.X75_WindowSize;
            /* Ablage der Addresskodierungen. */
            B2Vc_CountSeqNumbers = B2CCo_X75Modulo128;
#           if defined(D2_NO_LAPD)
#           error "not implemented"
#           endif /* defined(D2_NO_LAPD) */
            break;
#       endif /* defined(X31) */
    case CAP20_B2_Nul :
    case CAP20_B2_SDLC :
    case CAP20_B2_PPP :
#   if defined(FAX) || defined(PCMROUTER_FAX)
    case CAP20_B2_T30 :
#endif /*--- #   if defined(FAX) || defined(PCMROUTER_FAX) ---*/
    case CAP20_B2_NulIgnoreErrors :
        break;
    }
#   if defined(GSM)
    B2_SetTimerByProtocol(Gsm, B2Proto);
#   else /* defined(GSM) */
    B2_SetTimerByProtocol(B2Proto);
#   endif /* defined(GSM) */
    /* Ablage des Service */
#   if defined(AUTOFRAME)
    EnterCritical();
    /* Ablage des Service */
    B2Vc_Service = B2Service;
    B2Vc_AutoFrameToX75 = FALSE;
    LeaveCritical();
    B2Vc_ServiceFromSetProtocol = B2Service;
#   else /* defined(AUTOFRAME) */
    /* Ablage des Service */
    B2Vc_Service = B2Service;
#   endif /* defined(AUTOFRAME) */
    if ( (ChM_IsBChan(B2Vc_ChanId))
#            if defined(DTRANSP_OVER_B)
         || (ChM_IsDOverBChan(B2Vc_ChanId))
#            endif /* defined(DTRANSP_OVER_B) */
       )
    {
        B2Vc_Initiator = Initiator;
        if (Initiator)
        {
            /* X75-Response-Adresse */
            B2Vc_ResponseAdresse = B2Vc_B3AdresseA;
            /* X75-Command-Adresse */
            B2Vc_CommandAdresse = B2Vc_B3AdresseB;
        }
        else
        {
            /* X75-Response-Adresse */
            B2Vc_ResponseAdresse = B2Vc_B3AdresseB;
            /* X75-Command-Adresse */
            B2Vc_CommandAdresse = B2Vc_B3AdresseA;
        }
    }
    return INF_NoError;
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
static BOOL B2Co_IsMacAdrInit()
{
    USHORT                   Index;
    BCHAN                    ChanId;

    for (ChanId = 0; ChanId < (D_MAXCHANNEL * D_MAX_CHANs); ChanId++)
    {
        B2Co_SelectChanInfo(ChM_CreateChanId(ChC_BChanId, ChanId));
        for (Index = 0; Index < B2C_PPPoEMacAdrSize; Index++)
        {
            /* Noch alles 0, dann hat E1 noch nicht die Mac-Adresse */
            /* geliefert. Kann noch nicht arbeiten. */
            if (B2Vc_PPPoEMacAdr[Index] != 0)
            {
                return TRUE;
            }
        }
    }
    return FALSE;
}
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 * return : INF_NoError
 *          ERR_B2ProtocolNotSupported
 *          ERR_B2ProtocolParameterNotSupported
 *          ERR_MessageNotSupportedInCurrentState
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
USHORT B2Co_SetProtocol
       ( BCHAN                ChanId,
         _cap20_B2Protocol    B2Proto,
         _cap20_protoB2Params *B2Values,
         int                  Blocksize __attribute__((unused)),
         BOOL                 Initiator,
         BOOL                 Gsm,
         BOOL                 B3IsX25
       )
{
    B2T_Service              B2Service;

#   if MDebug_E2SetProtokoll || MDebug_HistoryAfterLoading
    MMd_E2SetProtokoll();
#   endif /* MDebug_E2SetProtokoll || MDebug_HistoryAfterLoading */
#   if ! defined(GSM)
    NOT_USED(Gsm);
#   endif /* defined(GSM) */
    /* Ab hier wird erstmal getestet, ob Werte okay sind. */
    switch (B2Proto)
    {
        case CAP20_B2_X75 :
            B2Service = B2C_ServiceX75;
            if (B2Co_X75LapBValuesWrong(&B2Values->p_X75.X75_Base))
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            break;
#       if defined(AUTOFRAME) && (! defined(COMPRESSION))
        case CAP20_B2_AVM_AutoFrameMode :
            B2Service = B2C_ServiceAutoFrame;
            if (B2Co_X75LapBValuesWrong(&B2Values->p_X75.X75_Base))
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            break;
#       endif /* defined(AUTOFRAME) && (! defined(COMPRESSION)) */
#       if defined(V120)
        case CAP20_B2_V120_TRANSP :
        case CAP20_B2_V120_ASYNC :
            B2Service = (B2T_Service) ( (B2Proto == CAP20_B2_V120_ASYNC)
                                        ? B2C_ServiceX75WithV120Asynchron
                                        : B2C_ServiceX75WithV120Transparent
                                      );
            if ( ( B2Values->p_X75.X75_Base.X75_ModuloMode
                   != B2CCo_X75Modulo128
                 )
                 || B2MCo_OutOfRange( B2CCo_X75MinimumWindowSize,
                                      B2Values->p_X75.X75_Base.X75_WindowSize,
                                      (B2CCo_X75NumberOfHandles - 1)
                                    )
               )
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            break;
#       endif /* definded(V120) */
#       if defined(B2V42LAPM)
        case CAP20_B2_V42LAPM :
#           if defined(COMPRESSION)
            B2Service = B2C_ServiceX75WithV42BisLapM;
#           else /* defined(COMPRESSION) */
            B2Service = B2C_ServiceX75WithV42LapM;
#           endif /* defined(COMPRESSION) */
            break;
#       endif /* defined(B2V42LAPM) */
#       if defined(COMPRESSION)
        case CAP20_B2_V42 :
#       if defined(AUTOFRAME)
        case CAP20_B2_AVM_AutoFrameMode :
            B2Service = (B2Proto == CAP20_B2_V42)
                        ? B2C_ServiceX75WithV42Bis : B2C_ServiceAutoFrame;
#       else /* defined(AUTOFRAME) */
            B2Service = B2C_ServiceX75WithV42Bis;
#       endif /* defined(AUTOFRAME) */
            if (B2Co_X75LapBValuesWrong(&B2Values->p_V42.X75_Base))
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            if ( B2_V42bisTestParams( Blocksize,
                                      &B2Values->p_V42.V42_Direction,
                                      &B2Values->p_V42.V42_ParameterP1,
                                      &B2Values->p_V42.V42_ParameterP2
                                    )
               )
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            if (! ChM_IsBChan(ChanId) && (ChanId != UNDEF_BCHAN))
            {
                return ERR_B2ProtocolNotSupported;
            }
            break;
#       endif /* defined(COMPRESSION) */
#       if defined(FAX) || defined(PCMROUTER_FAX)
        case CAP20_B2_T30 :
#       endif /*--- #       if defined(FAX) || defined(PCMROUTER_FAX) ---*/
#       if defined(DTRANSP_OVER_B)
        case CAP20_B2_DTranspOverB :
#       endif /* defined(DTRANSP_OVER_B) */
        case CAP20_B2_Nul :
            B2Service = B2C_ServiceTransparent;
            break;
#       if defined(PPPoEther)
        case CAP20_B2_PPPOE :
            if (! B2Co_IsMacAdrInit())
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            B2Service = B2C_ServicePPPoE;
            break;
#       endif /* defined(PPPoEther) */
#       if defined(X31)
        case CAP20_B2_LAPD :
            if ( ((B2Values->p_X75.X75_Base.X75_addressA & 0x01) == 0x00)
                 || ( B2Values->p_X75.X75_Base.X75_ModuloMode
                      != B2CCo_X75Modulo128
                    )
                 || B2MCo_OutOfRange( B2CCo_X75MinimumWindowSize,
                                      B2Values->p_X75.X75_Base.X75_WindowSize,
                                      (B2CCo_X75NumberOfHandles - 1)
                                    )
               )
            {
                return ERR_B2ProtocolParameterNotSupported;
            }
            B2Service = B2C_ServiceX75;
            break;
#       endif /* definded(X31) */
        default :
            return ERR_B2ProtocolNotSupported;
    }
    /* Sollte nur getestet werden ? */
    if (ChanId == UNDEF_BCHAN)
    {
        /* Werte fÅr Test-Only NICHT abspeichern. */
        return INF_NoError;
    }
    /* Welcher BKanal ist gemeint ? */
    B2Co_SelectChanInfo((ChT_Channel) ChanId);
    B2Vc_B3IsX25 = B3IsX25;
    return B2Co_SetProtocolNoTestCurrentMachine
           ( B2Proto, B2Values, B2Service,
#            if defined(COMPRESSION) || defined(B2V42LAPM)
             Blocksize,
#            endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
             Initiator
#            if defined(GSM)
             , Gsm
#            endif /* defined(GSM) */
           );
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
void B2Co_ProtocolActivate
       ( BCHAN                ChanId,
         _cap20_proto         *ProtocolInfo
       )
{
    B2Co_SetProtocol
    ( ChanId, ProtocolInfo->B2Proto, &ProtocolInfo->B2Params,
      ProtocolInfo->MaxDataBlkSize, ProtocolInfo->Initiator,
#     if defined(GSM)
      ProtocolInfo->B1Proto == CAP20_B1_ISO3309,
#     else
      FALSE,
#     endif /* GSM */
#     if defined(X25)
      (ProtocolInfo->B3Proto == CAP20_B3_X25)
      || (ProtocolInfo->B3Proto == CAP20_B3_X25DCE)
      || (ProtocolInfo->B3Proto == CAP20_B3_AVMFRITZSERVER)
#     if defined(T90)
      || (ProtocolInfo->B3Proto == CAP20_B3_T90)
#     endif  /* T.90 */
#     else   /* X.25 */
      FALSE
#     endif
    );
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 * Voraussetzung :
 *   - Kein Irq-Verhalten mehr.
 *   - Mem_Sub()-Modul gibt ALLE Buffer selbststÑndig frei.
 *   - Timer-Modul stoppt sich selbst.
 *   - DData reseted sich selbst.
 *   - Queues werden automatisch geflusht.
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__))
void B2Co_ResetAllRessourcen(void)
{
    ChT_Channel              ChanId;
#   if ! defined(NO_BCHANNEL)
#   if defined(COMPRESSION) || defined(PPPoEther)
    B2T_Machine              *B2_CurrentMachine;

    for (ChanId = 0; ChanId < B_MAXCHANNEL; ChanId++)
    {
        B2_CurrentMachine = &B2_BMachinen[ChanId];
#       if defined(COMPRESSION)
        if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#            if defined(B2V42LAPM)
             || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#            endif /* defined(B2V42LAPM) */
           )
        {
            B2_V42bisClose(B2Vc_ChanId);
        }
#       endif /* defined(COMPRESSION) */
#       if defined(PPPoEther)
        if (B2Vc_PPPoEInitDone)
        {
            B2_PPPoEForceExit();
        }
#       endif /* defined(PPPoEther) */
    }
#   if defined(COMPRESSION)
    B2_V42bisResetAllRessourcen();
#   endif /* defined(COMPRESSION) */
#   endif /* defined(COMPRESSION) || defined(PPPoEther)*/
    B2_BMachinen = NULL;
#   endif /* ! defined(NO_BCHANNEL) */
    memset(B2_DMachineAnker, 0, sizeof(B2_DMachineAnker));
    for (ChanId = 0; ChanId < D_MAXCHANNEL; ChanId++)
    {
        B2_D1State[ChanId] = B2C_D1Disconnect;
    }
#   if defined(X31) || defined(MULTI_D2)
    memset(B2Co_LastDX31Machine, 0, sizeof(B2Co_LastDX31Machine));
#   endif /* definded(X31) */
#   if defined(DTRANSP_OVER_B)
    memset(B2Co_DOverBAnker, 0, sizeof(B2Co_DOverBAnker));
#   endif /* defined(DTRANSP_OVER_B) */
}
#endif /* defined(C_PASSIV) && (! defined(FRITZX) || defined(__linux__)) */
