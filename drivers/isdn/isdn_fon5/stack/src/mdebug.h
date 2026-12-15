/*-------------------------------------------------------------------------*\
 *
 * $Id: mdebug.h 1.52 2005/02/18 12:24:49Z MPlein Exp $
 *
 * $Log: mdebug.h $
 * Revision 1.52  2005/02/18 12:24:49Z  MPlein
 * -MP: Kommentar am Endif vergessen
 * Revision 1.51  2005/02/18 12:16:25Z  MPlein
 * -MP: Kosmetik
 * Revision 1.50  2005/02/18 12:05:56Z  broesicke
 * Anpassung für D2L-Integration in FritzBox
 * Revision 1.49  2005/02/16 15:03:02Z  MPlein
 * -MP: Kosmetik
 * Revision 1.48  2005/02/16 14:39:57Z  broesicke
 * D2L repariert für ALADIN4
 * Revision 1.47  2005/02/08 15:55:22Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.46  2005/02/04 11:59:53Z  MPlein
 * -MP: Macrosyntaxfehler
 * Revision 1.45  2005/02/04 11:52:05Z  MPlein
 * -MP: Assertfehler
 * Revision 1.44  2004/10/15 08:45:38Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.43  2004/08/18 10:05:47Z  NPansch
 * -MP: Debug
 * Revision 1.42  2004/08/17 10:18:47Z  MPlein
 * -MP: Debug
 * Revision 1.41  2004/08/05 15:45:41Z  MPlein
 * -MP: Schweinerei bei 64Bit nicht mehr möglich.
 * -MP: Deshalb neue Schweinere
 * Revision 1.40  2004/08/04 12:59:42Z  MPlein
 * -MP: Debug CrFreeReq
 * Revision 1.39  2004/08/02 09:38:00Z  MPlein
 * -MP: Debug X25 NoData
 * Revision 1.38  2004/07/30 08:41:12Z  MPlein
 * -MP: debug
 * Revision 1.37  2004/07/29 13:38:25Z  MPlein
 * -MP: Konstantenumbenennung & debug
 * Revision 1.36  2004/07/28 14:45:09Z  NPansch
 * -NP/MP: Debug && SelectNonBMachine wegen Assert geändert
 * Revision 1.35  2004/06/17 07:56:24Z  strevisany
 * Defines bereinigt
 * Revision 1.34  2004/06/02 07:50:49Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.33  2004/05/26 12:25:05Z  MPlein
 * -MP: Kosmetik & Sicherheitshinweis
 * Revision 1.32  2004/05/26 11:48:14Z  MPlein
 * -MP: Kosmetik
 * Revision 1.31  2004/05/26 08:13:53Z  broesicke
 * Revision 1.30  2004/05/04 10:15:51Z  klinde
 * weniger History-Speicher für C4
 * Revision 1.29  2004/05/04 10:08:02Z  klinde
 * Erweiterung für C4
 * Revision 1.28  2003/03/19 10:56:03Z  Mplein
 * -MP: Debug mit Daten global an/abschaltbar
 * Revision 1.27  2002/05/14 12:04:15Z  MPlein
 * -MP: MDebug: ManuiInd-Debugs für Releasevarianten
 * Revision 1.26  2002/01/31 13:51:17Z  mplein
 * -MP: Speichertest für T1
 * Revision 1.25  2002/01/18 10:56:15Z  mplein
 * -MP: Falsche Telefonnummer
 * Revision 1.24  2002/01/18 09:27:15Z  mplein
 * -MP: PPPoEExit() vo timercb_exit()
 * Revision 1.23  2002/01/17 12:17:54Z  mplein
 * -MP: Möglichkeit über eine bestimmte Telefonnummer in das
 *      Treibergeschehen einzugreifen
 * Revision 1.22  2001/08/30 10:25:41Z  mplein
 * -MP: Postdebug (ohne Post) für C_Passiv therotisch möglich
 * Revision 1.21  2001/07/18 09:40:55Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.20  2001/05/08 15:37:13Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.19  2001/01/31 14:47:53Z  mplein
 * -MP: Postdebugger nur, wenn selbes T4-File erneut geladen.
 * Revision 1.18  2001/01/23 10:18:11Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.17  2000/08/24 11:20:34Z  HJOrtmann
 * - MP: mdebugs
 * Revision 1.16  2000/02/02 15:02:37Z  HJOrtmann
 * - MP: Flaggen et al
 * Revision 1.15  1999/11/22 16:37:22Z  HJOrtmann
 * - MP: MPs Änderungen
 * Revision 1.14  1999/09/06 13:10:51Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.13  1999/05/04 13:20:05  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.12  1999/03/30 12:22:27  HJOrtmann
 * - MP: magic...
 * Revision 1.11  1999/02/09 08:51:50  HJOrtmann
 * - MP: magic debugging...
 * Revision 1.10  1998/12/16 15:20:51  HJOrtmann
 * - MP: debug Änderungen
 * Revision 1.9  1998/12/09 15:33:17  HJOrtmann
 * - HJO/MP: oW (ohne Worte)
 * Revision 1.8  1998/11/25 10:55:26  HJOrtmann
 * - MP: V.120
 * Revision 1.7  1998/11/20 12:06:39  HJOrtmann
 * - MP: Timer und X.25 special
 * Revision 1.6  1998/11/11 16:14:19  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1998/05/20 08:04:44  HJOrtmann
 * - MP: Vereinfachung
 * Revision 1.4  1998/05/14 08:47:47  HJOrtmann
 * - HJO/MP: erweiterte MDebugMöglichkeiten (X.31/X.25)
 * Revision 1.3  1998/03/31 12:42:39  HJOrtmann
 * - MP: KVP
 * Revision 1.2  1998/03/02 17:15:20  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.1  1998/01/16 14:10:32  HJOrtmann
 * Initial revision
 *
\*-------------------------------------------------------------------------*/

#ifndef _MDEBUG_H
#define _MDEBUG_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "channel.h"
#if (! defined(D2L)) || defined(D2L_NT)
#include "x25_pmac.h"
#include "bconsts.h"
#include "b2_base.h"
#endif /* (! defined(D2L)) || defined(D2L_NT) */
#include "capi20.h"
/*-------------------------------------------------------------------------*\
 * Sind die Voraussetzungen gegeben
\*-------------------------------------------------------------------------*/
#define MDebug_Possible      (! defined(NDEBUG))
/*-------------------------------------------------------------------------*\
 * Entweder <MDebug_HistoryB1Karte> oder beliebige Kombination
 * der drei <MDebug_HistoryT1_[BTD]Prozessor-Defines.
\*-------------------------------------------------------------------------*/
#define MDebug_HistoryB1Karte           (0 && (! defined(T1)))
#define MDebug_HistoryFritzKarte        (0 && defined(C_PASSIV))
#define MDebug_HistoryT1_BProzessor     (0 && defined(T1_B))
#define MDebug_HistoryT1_TProzessor     (0 && defined(T1_T))
#define MDebug_HistoryT1_DProzessor     (0 && defined(T1_D))
/* Wer folgende Option anschaltet muß sicherstellen, dass in startup.c */
/* die Speichergröße und Startadresse übereinstimmt. Sonst=0 (default) */
#define MDebug_HistoryC4                (0 && defined(C4))
/*-------------------------------------------------------------------------*\
 * NICHT ver„ndern:::
\*-------------------------------------------------------------------------*/
#define MDebug_HistoryAfterLoading ( MDebug_Possible \
                                     && ( 0 \
                                          || MDebug_HistoryB1Karte \
                                          || MDebug_HistoryFritzKarte \
                                          || MDebug_HistoryT1_BProzessor \
                                          || MDebug_HistoryT1_TProzessor \
                                          || MDebug_HistoryT1_DProzessor \
                                          || MDebug_HistoryC4 \
                                        ) \
                                   )
/*-------------------------------------------------------------------------*\
 * In der History und DirectDebugging
\*-------------------------------------------------------------------------*/
#define MDebug_TimeStamps                (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*\
 * Trigger-Pr„fix in der Telefonnummern. Ergibt sich aus dem Wort "AVMTRIGGER"
 * auf dem Alpha-Telefon.
\*-------------------------------------------------------------------------*/
#define CMd_SpecialTriggerCallNumber      "2868744437"
#if defined(T1)
#define CMd_SpecialT1Fv2TriggerCallNumber "&9"
#endif /* defined(T1) */
#define MDebug_SpecialTriggerCallNumber   (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CMd_T1Speichertest               ( 0 && defined(T1) \
                                           && \
                                           MDebug_SpecialTriggerCallNumber \
                                         )
/*-------------------------------------------------------------------------*\
 * Nur in der History vorhanden
\*-------------------------------------------------------------------------*/
#define MDebug_HistoryFlaggen            (0 && MDebug_HistoryAfterLoading)
#define MDebug_HistoryAfterLoadingSplitt (0 && MDebug_HistoryAfterLoading)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define MDebug_ApplicationToCapi        (0 && MDebug_Possible)
#define MDebug_CapiToApplication        (0 && MDebug_Possible)
#define MDebug_CapiIncomingMessages     (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_B3NoX25IncomingMessages  (0 && MDebug_Possible)
#define MDebug_B3NoX25QueueToCapi       (0 && MDebug_Possible)
#define MDebug_B3NoX25QueueToB2         (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_X25IncomingMessages      (0 && MDebug_Possible)
#define MDebug_X25RmDataInd             (0 && MDebug_Possible)
#define MDebug_X25PmDataInd             (0 && MDebug_Possible)
#define MDebug_X25QueueToCapi           (0 && MDebug_Possible)
#define MDebug_X25QueueToB2             (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_X31IncomingMessages      (0 && MDebug_Possible)
#define MDebug_X31RmDataInd             (0 && MDebug_Possible)
#define MDebug_X31PmDataInd             (0 && MDebug_Possible)
#define MDebug_X31QueueToCapi           (0 && MDebug_Possible)
#define MDebug_X31QueueToB2             (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_E2SetProtokoll           (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_B2IncomingMessages       (0 && MDebug_Possible)
#define MDebug_B2ScanRxFrame            (0 && MDebug_Possible)
#define MDebug_B2ScanRxIrqFrame         (0 && MDebug_Possible)
#define MDebug_B2ScanTxIrqFrame         (0 && MDebug_Possible)
#define MDebug_B2QueueToB3              (0 && MDebug_Possible)
#define MDebug_B2QueueToB1              (0 && MDebug_Possible)
#define MDebug_B2ShowPendingCrFree      (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_D2IncomingMessages       (0 && MDebug_Possible)
#define MDebug_D2ScanRxFrame            (0 && MDebug_Possible)
#define MDebug_D2ScanRxIrqFrame         (0 && MDebug_Possible)
#define MDebug_D2ScanTxIrqFrame         (0 && MDebug_Possible)
#define MDebug_D2ShowPendingCrFree      (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_Mix2IncomingMessages     (0 && MDebug_Possible)
#define MDebug_Mix2ScanRxFrame          (0 && MDebug_Possible)
#define MDebug_Mix2ScanRxIrqFrame       (0 && MDebug_Possible)
#define MDebug_Mix2ScanTxIrqFrame       (0 && MDebug_Possible)
#define MDebug_MixShowPendingCrFree     (0 && MDebug_Possible)
#define MDebug_D2QueueToB3              (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#if defined(DTRANSP_OVER_B)
#define MDebug_DOverB2IncomingMessages  (0 && MDebug_Possible)
#define MDebug_DOverBScanRxFrame        (0 && MDebug_Possible)
#define MDebug_DOverBScanRxIrqFrame     (0 && MDebug_Possible)
#define MDebug_DOverBScanTxIrqFrame     (0 && MDebug_Possible)
#define MDebug_B2QueueToD1              (0 && MDebug_Possible)
#define MDebug_D2OverBShowPendingCrFree (0 && MDebug_Possible)
#else /* defined(DTRANSP_OVER_B) */
#define MDebug_DOverB2IncomingMessages  0
#define MDebug_DOverBScanRxFrame        0
#define MDebug_DOverBScanRxIrqFrame     0
#define MDebug_DOverBScanTxIrqFrame     0
#define MDebug_B2QueueToD1              0
#define MDebug_D2OverBShowPendingCrFree 0
#endif /* defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*/
#define MDebug_D2QueueToD3              (0 && MDebug_Possible)
#define MDebug_D2QueueToD1              (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_Tei                      (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_D2Timer                  (0 && MDebug_Possible)
#define MDebug_B2Timer                  (0 && MDebug_Possible)
#define MDebug_MixTimer                 (0 && MDebug_Possible)
#define MDebug_DOverBTimer              (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_SourcePosition           (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*/
#define MDebug_Hexdump                  (0 && MDebug_Possible)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define MDebug_NoDataTimerMessages      (1 && MDebug_Possible)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define MDebug_ManuFacturer             (0 && MDebug_Possible)
#define MDebug_ManuFacturerByNumber     ( MDebug_ManuFacturer \
                                          && MDebug_SpecialTriggerCallNumber \
                                        )
/*-------------------------------------------------------------------------*\
 * Nicht von Hand modifizieren !!!!
\*-------------------------------------------------------------------------*/
#define MDebug_Timer               ( MDebug_D2Timer || MDebug_MixTimer \
                                     || MDebug_B2Timer || MDebug_DOverBTimer \
                                   )
#define MDebug_E2IncomingMessages  ( MDebug_B2IncomingMessages \
                                     || MDebug_D2IncomingMessages \
                                     || MDebug_Mix2IncomingMessages \
                                     || MDebug_DOverB2IncomingMessages \
                                   )
#define MDebug_E2X75ScanRxFrame    ( MDebug_Mix2ScanRxFrame \
                                     || MDebug_D2ScanRxFrame \
                                     || MDebug_B2ScanRxFrame \
                                     || MDebug_DOverBScanRxFrame \
                                   )
#define MDebug_E2X75ScanRxIrqFrame ( MDebug_Mix2ScanRxIrqFrame \
                                     || MDebug_D2ScanRxIrqFrame \
                                     || MDebug_B2ScanRxIrqFrame \
                                     || MDebug_DOverBScanRxIrqFrame \
                                   )
#define MDebug_E2X75ScanTxIrqFrame ( MDebug_B2ScanTxIrqFrame \
                                     || MDebug_D2ScanTxIrqFrame \
                                     || MDebug_Mix2ScanTxIrqFrame \
                                     || MDebug_DOverBScanTxIrqFrame \
                                   )
#define MDebug_E2QueueToE3         ( MDebug_B2QueueToB3 \
                                     || MDebug_D2QueueToB3 \
                                     || MDebug_D2QueueToD3 \
                                   )
#define MDebug_E2QueueToE1         ( MDebug_B2QueueToB1 \
                                     || MDebug_D2QueueToD1 \
                                     || MDebug_B2QueueToD1 \
                                   )
#define MDebug_X25X31IncomingMessages ( MDebug_X25IncomingMessages \
                                        || MDebug_X31IncomingMessages \
                                      )
#define MDebug_X25X31PmDataInd     ( MDebug_X25PmDataInd \
                                     || MDebug_X31PmDataInd \
                                   )
#define MDebug_X25X31RmDataInd     ( MDebug_X25RmDataInd \
                                     || MDebug_X31RmDataInd \
                                   )
#define MDebug_X25X31QueueToCapi   ( MDebug_X25QueueToCapi \
                                     || MDebug_X31QueueToCapi \
                                   )
#define MDebug_X25X31QueueToE2     ( MDebug_X25QueueToB2 \
                                     || MDebug_X31QueueToB2 \
                                   )
#define MDebug_E2PendingCrFree     ( MDebug_MixShowPendingCrFree \
                                     || MDebug_D2ShowPendingCrFree \
                                     || MDebug_B2ShowPendingCrFree \
                                     || MDebug_D2OverBShowPendingCrFree \
                                   )
#define MDebug_TraceDirect         ( MDebug_E2IncomingMessages \
                                     || MDebug_E2PendingCrFree \
                                     || MDebug_E2X75ScanRxFrame \
                                     || MDebug_E2X75ScanRxIrqFrame \
                                     || MDebug_E2X75ScanTxIrqFrame \
                                     || MDebug_E2QueueToE1 \
                                     || MDebug_B3NoX25IncomingMessages \
                                     || MDebug_B3NoX25QueueToB2 \
                                     || MDebug_B3NoX25QueueToCapi \
                                     || MDebug_X25X31QueueToCapi \
                                     || MDebug_B2QueueToB3 \
                                     || MDebug_X25X31QueueToE2 \
                                     || MDebug_X25X31PmDataInd \
                                     || MDebug_X25X31RmDataInd \
                                     || MDebug_X25X31IncomingMessages \
                                     || MDebug_E2SetProtokoll \
                                     || MDebug_ApplicationToCapi \
                                     || MDebug_CapiToApplication \
                                     || MDebug_CapiIncomingMessages \
                                     || MDebug_SourcePosition \
                                     || MDebug_Timer \
                                   )
/*-------------------------------------------------------------------------*\
 * L„nge der Nummer plus ein Byte (hier \0) fr 0x80/0x81
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
#define CMd_BaseLengthSpecialTriggerCallNumber \
        sizeof(CMd_SpecialTriggerCallNumber)
#define CMd_BaseLengthSpecialT1Fv2TriggerCallNumber \
        sizeof(CMd_SpecialT1Fv2TriggerCallNumber)
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 * Minimale L„nge der Auftr„ge am Ende der Trigger-Telefonnummern
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
#define CMd_AuftragMinLengthSpecialTriggerCallNumber 2
#define CMd_AuftragMaxLengthSpecialTriggerCallNumber (2 + 4)
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 * Minimale L„nge der Trigger-Telefonnummern
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
#define CMd_MinLengthSpecialTriggerCallNumber \
        ( CMd_BaseLengthSpecialTriggerCallNumber \
          + CMd_AuftragMinLengthSpecialTriggerCallNumber \
        )
#define CMd_MaxLengthSpecialTriggerCallNumber \
        ( CMd_BaseLengthSpecialTriggerCallNumber \
          + CMd_AuftragMaxLengthSpecialTriggerCallNumber \
        )
#if defined(T1)
#define CMd_MinLengthSpecialT1Fv2TriggerCallNumber \
        ( CMd_BaseLengthSpecialT1Fv2TriggerCallNumber \
          + CMd_AuftragMinLengthSpecialTriggerCallNumber \
        )
#define CMd_MaxLengthSpecialT1Fv2TriggerCallNumber \
        ( CMd_BaseLengthSpecialT1Fv2TriggerCallNumber \
          + CMd_AuftragMaxLengthSpecialTriggerCallNumber \
        )
#endif /* defined(T1) */
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#define CMd_Stop                     0
#define CMd_E2SetProtokoll           1
#define CMd_E2QueueToE3              2
#define CMd_E2QueueToE1              3
#define CMd_E2IncomingMessages       4
#define CMd_E2X75ScanRxFrame         5
#define CMd_E2X75ScanRxIrqFrame      6
#define CMd_E2X75ScanTxIrqFrame      7
#define CMd_B3NoX25QueueToCapi       8
#define CMd_B3NoX25QueueToB2         9
#define CMd_B3NoX25IncomingMessages  10
#define CMd_X25X31PmDataInd          11
#define CMd_X25X31RmDataInd          12
#define CMd_X25X31IncomingMessages   13
#define CMd_X25X31QueueToE2          14
#define CMd_X25X31QueueToCapi        15
#define CMd_ApplicationToCapi        16
#define CMd_CapiToApplication        17
#define CMd_CapiIncomingMessages     18
#define CMd_TimerStart               19
#define CMd_TimerStop                20
#define CMd_TimerIndication          21
#define CMd_SourcePosition           22
#define CMd_E2ShowPendingCrFreeReq   23
#define CMd_Temporaer                0x4000
#else /* MDebug_HistoryAfterLoading */
#define CMd_TimerStart               1
#define CMd_TimerStop                2
#define CMd_TimerIndication          3
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#define CMd_CountParams      7
typedef struct
{
    int                      Aktionsnummer;
    #if MDebug_TimeStamps
    long                     TicValue;
    #endif /* MDebug_TimeStamps */
    int                      Value[CMd_CountParams];
} TMd_Entry;
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 * Auf T1_D oder T1_T kein Splitting m”glich/sinnvoll !!!
\*-------------------------------------------------------------------------*/
#if defined(T1_D) || defined(T1_T)
#undef MDebug_HistoryAfterLoadingSplitt
#define MDebug_HistoryAfterLoadingSplitt (0 && MDebug_HistoryAfterLoading)
#endif /* defined(T1_D) || defined(T1_T) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoadingSplitt
#define CMd_BChanIds         B_MAXCHANNEL
#define CMd_DChanId          (CMd_BChanIds + 1)

#if defined(DTRANSP_OVER_B)
#define CMd_DOverBChanId     (CMd_DChanId + 1)
#else /* defined(DTRANSP_OVER_B) */
#define CMd_DOverBChanId     CMd_DChanId
#endif /* defined(DTRANSP_OVER_B) */
#if defined(X31)
#define CMd_X31ChanId        (CMd_DOverBChanId + 1)
#else /* defined(X31) */
#define CMd_X31ChanId        CMd_DOverBChanId
#endif /* defined(X31) */
#define CMd_ChanIds          CMd_X31ChanId
#else /* MDebug_HistoryAfterLoadingSplitt */
#define CMd_ChanIds          1
#endif /* MDebug_HistoryAfterLoadingSplitt */
/*-------------------------------------------------------------------------*\
 * Buffersizes
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#if defined(C4)
#define CMd_BufferSizeDBoardOrB1 (4 * 80)
#else /* defined(C4) */
#define CMd_BufferSizeDBoardOrB1 80
#endif /* defined(C4) */
#if defined(T1)
#define CMd_BufferSizeTBBoard    480
#endif /* defined(T1) */
#if defined(T1_T) || defined(T1_B)
#define CMd_BufferSize       (CMd_BufferSizeTBBoard * 1024)
#else /* defined(T1_T) || defined(T1_B) */
#define CMd_BufferSize       (CMd_BufferSizeDBoardOrB1 * 1024)
#endif /* defined(T1_T) || defined(T1_B) */
#define CMd_BufferHeader     2048
#define CMd_CountItems       ( ( ( CMd_BufferSize - CMd_BufferHeader) \
                                 / (sizeof(TMd_Entry) * CMd_ChanIds) \
                               ) - 10 \
                             )
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 * CMd_BoardKennung
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
 #if defined(T1)
  #if defined(T1_B)
   #define CMd_BoardKennung  "B"
  #elif defined(T1_T) /* T1_B */
   #define CMd_BoardKennung  "T"
  #elif defined(T1_D) /* T1_B T1_T */
   #define CMd_BoardKennung  "D"
  #endif /* T1_B T1_T T1_D */
 #else /* defined(T1) */
  #define CMd_BoardKennung   ""
 #endif /* defined(T1) */
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 * CMd_KByteBaseAdr
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading && (! MDebug_HistoryFritzKarte)
 #if defined(T1)
  #if defined(T1_B)
   #define CMd_KByteBaseAdr  (4000 - 10 - CMd_BufferSizeTBBoard)
  #elif defined(T1_T) /* T1_B */
   #define CMd_KByteBaseAdr  (4000 - 10 - CMd_BufferSizeTBBoard)
  #elif defined(T1_D) /* T1_B T1_T */
   #define CMd_KByteBaseAdr  (1000 - 10 - CMd_BufferSizeDBoardOrB1)
  #endif /* T1_B T1_T T1_D */
 #else /* defined(T1) */
  #if defined(C4)
   /* Speichergröße und Startadresse muß mit startup.c übereinstimmen */
   #define CMd_KByteBaseAdr   ((1 << 24) - ((1 << 20) * 2))
  #else /* defined(C4) */
   #define CMd_KByteBaseAdr   (1000 - 10 - CMd_BufferSizeDBoardOrB1)
  #endif /* defined(C4) */
 #endif /* defined(T1) */
#endif /* MDebug_HistoryAfterLoading && (! MDebug_HistoryFritzKarte) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
#define CMd_MaxManuInd       0x3f
#define MMd_ManuIndNextBuffer(Index) Index = ((Index) + 1) % CMd_MaxManuInd
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
#define CMd_ManuIndKennung              "AVM_STACK_DEBUG:"
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
typedef struct
{
    BOOL                     ManuIndIsInit;
    USHORT                   Filled;
    USHORT                   NextWriteBuffer;
    USHORT                   NextReadBuffer;
    BYTE                     *Buffer[CMd_MaxManuInd];
} TMd_ManuIndInfo;
#define MMd_ManuIndFilled          Md_DebugManuIndInfo.Filled
#define MMd_ManuIndNextWriteBuffer Md_DebugManuIndInfo.NextWriteBuffer
#define MMd_ManuIndNextReadBuffer  Md_DebugManuIndInfo.NextReadBuffer
#define MMd_ManuIndBuffer          Md_DebugManuIndInfo.Buffer
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
extern char *Md_PreambleFix
       ( long                Tics,
         char                *BoardKennung,
         char                *FormatString
       );
#define MMd_PreambleFix(Text) \
        Md_PreambleFix(MMd_GetTimerUnits(), CMd_BoardKennung, Text)
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_TraceDirect
extern char *Md_Preamble
       ( long                Tics,
         char                *BoardKennung,
         int                 AktionsNummer,
         char                *FormatString
       );
#if MDebug_TraceDirect
#define MMd_Preamble(Text) \
        Md_Preamble( MMd_GetTimerUnits(), CMd_BoardKennung, AktionsNummer, \
                     Text \
                   )
#else /* MDebug_TraceDirect */
#if MDebug_TimeStamps
#define MMd_Preamble(Text) \
        Md_Preamble(TicValue, CMd_BoardKennung, AktionsNummer, Text)
#else /* MDebug_TimeStamps */
#define MMd_Preamble(Text) \
        Md_Preamble(0, CMd_BoardKennung, AktionsNummer, Text)
#endif /* MDebug_TimeStamps */
#endif /* MDebug_TraceDirect */
#endif /* MDebug_HistoryAfterLoading || MDebug_TraceDirect */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#if MDebug_HistoryFritzKarte
extern BYTE                  Md_PassivBuffer[CMd_BufferSize];
 #define CMd_BufferAdr        Md_PassivBuffer
#else /* MDebug_HistoryFritzKarte */
 #if defined(C4)
  #define CMd_BufferAdr        (CMd_KByteBaseAdr)
 #else /* defined(C4) */
  #define CMd_BufferAdr        ((CMd_KByteBaseAdr * 1024) | 0x80000000)
 #endif /* defined(C4) */
#endif /* MDebug_HistoryFritzKarte */
#define CMd_FirstFree        (1 * 1024)
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#define CMd_WaitSecondsTilFirstMessage 10
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
#define CMd_TicsPerSecLow    15625
#define MMd_LowTicsToBaseTics(Tics)  ((long) (Tics))
#define MMd_HighTicsToBaseTics(Tics) (((long) (Tics)) / 64)
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#define CMd_FirstFreeMuster  0xa5
#define CMd_Kennung0         0x12345678
#define CMd_Kennung1         0x23456789
#if MDebug_HistoryAfterLoadingSplitt
#define CMd_Kennung2         0x9a45e433
#else /* MDebug_HistoryAfterLoadingSplitt */
#define CMd_Kennung2         0x9aefe433
#endif /* MDebug_HistoryAfterLoadingSplitt */
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
typedef struct
{
    int                      NextFree;
    int                      Overrun;
    int                      ChanId;
} TMd_ChannelHead;
#define VMd_NextFree         VMd_EntryChannelHead.NextFree
#define VMd_Overrun          VMd_EntryChannelHead.Overrun
#define VMd_ChanId           VMd_EntryChannelHead.ChanId
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
typedef struct
{
    TMd_ChannelHead          ChannelHead;
    TMd_Entry                Values[CMd_CountItems];
} TMd_Channel;
#define VMd_Entry            Md_InfoChannel->Values
#define VMd_EntryChannelHead Md_InfoChannel->ChannelHead
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
typedef struct
{
    int                     B2Proto;
    int                     Initiator;
    int                     B3IsX25;
} TMd_BProtocolInfo;
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
#define CMd_AnzahlFlaggen    10
typedef struct
{
    BYTE                     FreeBuffer[CMd_FirstFree];
    int                      Kennung[5];
    BOOL                     Printed;
    BOOL                     Stopped;
    TMd_BProtocolInfo        BProtocolInfo[B_MAXCHANNEL];
    int                      Eindeutig;
    char                     DebugWithVersion[5];
#   if defined(T1) && defined(MDebug_TimeStamps)
    long                     ProzessorTTime[2];
    long                     ProzessorTime[2];
#   endif /* defined(T1) && defined(MDebug_TimeStamps) */
    int                      Flagge[CMd_AnzahlFlaggen];
} TMd_InfoForAll;
#define VMd_FreeBuffer       VMd_InfoForAll.FreeBuffer
#define VMd_DebugWithVersion VMd_InfoForAll.DebugWithVersion
#define VMd_Kennung          VMd_InfoForAll.Kennung
#define VMd_Stopped          VMd_InfoForAll.Stopped
#define VMd_Eindeutig        VMd_InfoForAll.Eindeutig
#define VMd_Printed          VMd_InfoForAll.Printed
#define VMd_BProtocolInfo    VMd_InfoForAll.BProtocolInfo
#define VMd_Flagge           VMd_InfoForAll.Flagge
#if MDebug_TimeStamps
#define VMd_ProzessorTTime   VMd_InfoForAll.ProzessorTTime
#define VMd_ProzessorTime    VMd_InfoForAll.ProzessorTime
#endif /* MDebug_TimeStamps */
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
typedef struct
{
    TMd_InfoForAll           ForAll;
    TMd_Channel              Channel[CMd_ChanIds];
} TMd_Info;
#define VMd_Info             ((TMd_Info *) CMd_BufferAdr)
#define VMd_InfoForAll       VMd_Info->ForAll
#define VMd_Channel          VMd_Info->Channel
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CMd_FlaggeScheduler     0
#define CMd_FlaggeTimer         1
#define CMd_FlaggeRpcFunktion   2
#define CMd_FlaggeServer        3
#define CMd_FlaggeMessageServer 4
#define CMd_FlaggeIrqHandler    9
#define CMd_FlaggeApplHandler   9
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryFlaggen
extern void Md_OrtFlagge
       ( int                 Ort,
         int                 Flagge
       );
#define Md_Flagge(Ort, Flagge) Md_OrtFlagge(Ort, Flagge)
#else /* MDebug_HistoryFlaggen */
#define Md_Flagge(Ort, Flagge)
#endif /* MDebug_HistoryFlaggen */
#define CMd_FlaggeForIdle   (__LINE__ + 10000)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoadingSplitt
#define MMd_SelectChannel(BChan) \
        switch (ChM_GetChannelTyp(BChan)) \
        { \
            case ChC_DChanId : \
                Md_InfoChannel = &VMd_Channel[CMd_DChanId - 1]; \
                break; \
            case ChC_BChanId : \
                if ((BChan) >= CMd_BChanIds) \
                { \
                    Md_InfoChannel = &VMd_Channel[CMd_BChanIds - 1]; \
                } \
                else \
                { \
                    Md_InfoChannel = &VMd_Channel[BChan]; \
                } \
                break; \
            default : \
                Md_InfoChannel = &VMd_Channel[CMd_X31ChanId - 1]; \
                break; \
        }
#define MMd_SelectChannelStruct(ChanStruct) \
        Md_InfoChannel = &VMd_Channel[ChanStruct]
#else /* MDebug_HistoryAfterLoadingSplitt */
#define MMd_SelectChannel(ChanStruct) \
        Md_InfoChannel = &VMd_Channel[0]
#define MMd_SelectChannelStruct(BChan) \
        MMd_SelectChannel(BChan)
#endif /* MDebug_HistoryAfterLoadingSplitt */
/*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
extern void Md_Show(void);
extern void Md_ShowChan
       (int                  ChanId);
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
extern void Md_Add
     ( int                   ChanId,
       ...
     );
#endif /* MDebug_HistoryAfterLoading */
/*---------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
extern void Md_Stop
       ( int                 BChan,
         char                *Name,
         int                 Line
       );
#define MMd_Stop(BChan)      Md_Stop(BChan, __FILE__, __LINE__)
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
extern void Md_Init(void);
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading
extern BOOL Md_PanicInFreeBuffer(void);
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*/
#if MDebug_Hexdump
void Md_Hexdump
     ( ChT_Channel           ChanId,
       int                   Transaktion,
       char                  *Message,
       BYTE                  *Buffer1,
       int                   Laenge1,
       BYTE                  *Buffer2,
       int                   Laenge2,
       BYTE                  *Buffer3,
       int                   Laenge3
     );
#endif /* MDebug_Hexdump */
/*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
extern char *Md_B2State
       (int                  Typ);
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
extern char *Md_B2FrameTyp
       ( USHORT              FrameTyp,
         USHORT              Message
       );
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
extern char *Md_E2X75TxIsCommand
       ( ChT_Channel         ChanId,
         BYTE                *B2Frame,
         int                 OwnCommandAdresse
       );
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG))
extern char *Md_B2X75Frame
       ( ChT_Channel         ChanId,
         BYTE                *B2Frame,
         int                 OwnCommandAdresse
       );
#endif /* ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG))
extern char *Md_D2X75Frame
       ( ChT_Channel         ChanId,
         BYTE                *B2Frame,
         int                 OwnCommandAdresse,
         B2T_Service         Service
       );
#endif  /* ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG))
extern char *Md_E2X75Frame
       ( ChT_Channel         ChanId,
         int                 OwnCommandAdresse,
         BYTE                *B2Frame,
         B2T_Service         Service
       );
#endif  /* ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG))
extern char *Md_GetE2Service
       (B2T_Service          Service);
#endif  /* ((! defined(D2L)) || defined(D2L_NT)) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
extern char *Md_X25FrameTyp
       (int32                PaketTyp);
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
extern char *Md_X25RmState
       (int                  State);
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
extern char *Md_X25PmState
       (X25TPm_States        State);
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*/
#if defined(X25) && (! defined(NDEBUG))
extern char *Md_X25DmState
       (int                  State);
#endif /* defined(X25) && (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NDEBUG)
extern char *Md_B3Proto
       (int                  B3Protokoll);
#endif /* ! defined(NDEBUG) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
char *Md_TimerUnitsToString
     (long                   Tics);
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
#if MDebug_TimeStamps
#if defined(T1)
#define MMd_GetTimerUnits()  ProcTime()
#else /* defined(T1) */
extern long Md_GetTimerUnits(void);
#define MMd_GetTimerUnits()  Md_GetTimerUnits()
#endif /* defined(T1) */
#else /* MDebug_TimeStamps */
#define MMd_GetTimerUnits()  0
#endif /* MDebug_TimeStamps */
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_TimeStamps && MDebug_HistoryAfterLoading
extern void Md_TimeStampDelta
       ( long                ProzessorTTime,
         long                ProzessorTime
       );
#endif /* MDebug_TimeStamps && MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SourcePosition || MDebug_HistoryAfterLoading
extern void Md_SourcePosition
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         char                *FileName,
         int                 Zeile
       );
#if MDebug_SourcePosition
#define MMd_SourcePosition(ChanId) \
        Md_SourcePosition( 0, MMd_GetTimerUnits(), ChanId, __FILE__, \
                           __LINE__ \
                         )
#else /* MDebug_SourcePosition */
#define MMd_SourcePosition(ChanId) \
        Md_Add(ChanId, CMd_SourcePosition, __FILE__, __LINE__)
#endif /* MDebug_SourcePosition */
#endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanTxIrqFrame
extern void Md_PrintE2X75ScanTxIrqFrame
       ( int                 ChanId,
         int                 CommandAdresse,
         BYTE                *Buffer,
         B2DATA              Handle,
         B2T_Service         Service
       );
#define MMd_E2X75ScanTxIrqFrame(Layer) \
        if (IrqTxInfo[Layer].Bufferlen != 0) \
        { \
            assert(IrqTxInfo[Layer].pBuffer != NULL); \
            Md_PrintE2X75ScanTxIrqFrame \
            ( B2Vc_ChanId, B2Vc_CommandAdresse, IrqTxInfo[Layer].pBuffer, \
              Handle, B2Vc_Service \
            ); \
        }
#endif /* MDebug_E2X75ScanTxIrqFrame */
#if MDebug_HistoryAfterLoading
#define MMd_E2X75ScanTxIrqFrame(Layer) \
        if (Handle != UNDEF_B2DATA) \
        { \
            int              Buffer[2]; \
            assert(IrqTxInfo[Layer].pBuffer != NULL); \
            memcpy(&Buffer[0], &IrqTxInfo[Layer].pBuffer[0], 4); \
            memcpy(&Buffer[1], &IrqTxInfo[Layer].pBuffer[4], 4); \
            Md_Add( B2Vc_ChanId, CMd_E2X75ScanTxIrqFrame, \
                    B2Vc_CommandAdresse, Buffer[0], Buffer[1], B2Vc_Service \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanRxFrame
extern void Md_PrintE2X75ScanRxFrame
       ( int                 ChanId,
         int                 IsCommand,
         int                 IsPFBitSet,
         int                 FrameTyp,
         int                 FrameCommand,
         int                 NrNsNumber
       );
#define MMd_E2X75ScanRxFrame() \
        Md_PrintE2X75ScanRxFrame \
        ( B2Vc_ChanId, B2VSc_IsCommand, B2VSc_IsPFBitSet, B2VSc_FrameTyp, \
          B2VSc_FrameCommand, (B2VSc_NrNumber << 16) | B2VSc_NsNumber \
        )
#endif /* MDebug_E2X75ScanRxFrame */
#if MDebug_HistoryAfterLoading
#define MMd_E2X75ScanRxFrame() \
        Md_Add( B2Vc_ChanId, CMd_E2X75ScanRxFrame, B2VSc_IsCommand, \
                B2VSc_IsPFBitSet, B2VSc_FrameTyp, B2VSc_FrameCommand, \
                (B2VSc_NrNumber << 16) | B2VSc_NsNumber \
              )
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2X75ScanRxIrqFrame
extern void Md_PrintE2X75ScanRxIrqFrame
       ( int                 ChanId,
         int                 Count,
         BYTE                *IncomingBuffer
       );
#define MMd_E2X75ScanRxIrqFrame() \
        Md_PrintE2X75ScanRxIrqFrame(ChanId, Count, IncomingBuffer)
#endif /* MDebug_E2X75ScanRxIrqFrame */
#if MDebug_HistoryAfterLoading
#define MMd_E2X75ScanRxIrqFrame() \
        { \
            int              Buffer[2]; \
            memcpy(&Buffer[0], &IncomingBuffer[0], 4); \
            memcpy(&Buffer[1], &IncomingBuffer[4], 4); \
            Md_Add( ChanId, CMd_E2X75ScanRxIrqFrame, Count, Buffer[0], \
                    Buffer[1] \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_NoDataTimerMessages
extern BOOL Md_StackMessageDebuggen
       (int                  Message);
extern BOOL Md_CapiMessageDebuggen
       (unsigned char        Command);
#if defined(X25)
extern BOOL Md_X25MessageDebuggen
       (X25T_PaketTyp        PaketTyp);
#endif /* defined(X25) */
#else /* MDebug_NoDataTimerMessages */
#define Md_StackMessageDebuggen(Message) TRUE
#define Md_CapiMessageDebuggen(Command)  TRUE
#define Md_X25MessageDebuggen(PaketTyp)  TRUE
#endif /* MDebug_NoDataTimerMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_E2IncomingMessages
extern void Md_PrintE2IncomingMessages
       ( int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2,
         int                 X75Service,
         int                 X75State
       );
#define MMd_E2IncomingMessages() \
        if (Md_StackMessageDebuggen(B2Vc_Message)) \
        { \
            Md_PrintE2IncomingMessages \
            ( B2Vc_ChanId, B2Vc_Message, B2Vc_Handle, B2Vc_Param2, \
              B2Vc_Service, B2Vc_State \
            ); \
        }
#endif /* MDebug_E2IncomingMessages */
#if MDebug_HistoryAfterLoading
#define MMd_E2IncomingMessages() \
        if (Md_StackMessageDebuggen(B2Vc_Message)) \
        { \
            Md_Add( B2Vc_ChanId, CMd_E2IncomingMessages, B2Vc_Message, \
                    B2Vc_Handle, B2Vc_Param2, B2Vc_Service, B2Vc_State \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2QueueToE3
extern void Md_DebugE2QueueToE3
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#if MDebug_E2QueueToE3
#define MMd_E2QueueToE3() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_DebugE2QueueToE3 \
            (0, MMd_GetTimerUnits(), B2Vc_ChanId, Message, Param1, Param2); \
        }
#else /* MDebug_E2QueueToE3 */
#define MMd_E2QueueToE3() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add(B2Vc_ChanId, CMd_E2QueueToE3, Message, Param1, Param2); \
        }
#endif /* MDebug_E2QueueToE3 */
#endif /* MDebug_HistoryAfterLoading || MDebug_E2QueueToE3 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree
extern void Md_PrintE2ShowPendingCrFreeReq
       ( int                 ChanId,
         BOOL                PendingCrFreeReq,
         int32               PendingCrFreeReqNcci
       );
#if MDebug_E2PendingCrFree
#define Md_E2ShowPendingCrFreeReq() \
        Md_PrintE2ShowPendingCrFreeReq \
        (B2Vc_ChanId, B2Vc_PendingCrFreeReq, B2Vc_PendingCrFreeReqNcci)
#else /* MDebug_E2PendingCrFree */
#define Md_E2ShowPendingCrFreeReq() \
        Md_Add( B2Vc_ChanId, CMd_E2ShowPendingCrFreeReq, \
                B2Vc_PendingCrFreeReq, B2Vc_PendingCrFreeReqNcci \
              );
#endif /* MDebug_E2PendingCrFree */
#endif /* MDebug_HistoryAfterLoading || MDebug_E2PendingCrFree */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2QueueToE1
extern void Md_DebugE2QueueToE1
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#if MDebug_E2QueueToE1
#define MMd_E2QueueToE1() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_DebugE2QueueToE1 \
            (0, MMd_GetTimerUnits(), B2Vc_ChanId, Message, Param1, Param2); \
        }
#else /* MDebug_E2QueueToE1 */
#define MMd_E2QueueToE1() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add(B2Vc_ChanId, CMd_E2QueueToE1, Message, Param1, Param2); \
        }
#endif /* MDebug_E2QueueToE1 */
#endif /* MDebug_HistoryAfterLoading || MDebug_E2QueueToE1 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_E2SetProtokoll
extern void Md_DebugE2SetProtokoll
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 E2Proto,
         int                 Initiator,
         int                 B3IsX25
       );
#if MDebug_E2SetProtokoll
#define MMd_E2SetProtokoll() \
        if (ChanId != UNDEF_BCHAN) \
        Md_DebugE2SetProtokoll \
        (0, MMd_GetTimerUnits(), ChanId, B2Proto, Initiator, B3IsX25)
#else /* MDebug_E2SetProtokoll */
#define MMd_E2SetProtokoll() \
        if (ChanId != UNDEF_BCHAN) \
        Md_Add(ChanId, CMd_E2SetProtokoll, B2Proto, Initiator, B3IsX25);
#endif /* MDebug_E2SetProtokoll */
#endif /* MDebug_HistoryAfterLoading || MDebug_E2SetProtokoll */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31PmDataInd
extern void Md_PrintX25X31PmDataInd
       ( int                 ChanId,
         int32               Param1,
         int32               Param2,
         int                 PaketTyp,
         int                 PmState,
         int                 DmState
       );
#define MMd_X25X31PmDataInd() \
        if (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
        { \
            Md_PrintX25X31PmDataInd \
            ( B3_BChan,  B3_Param1, B3_Param2, X25VSc_PaketTyp, \
              X25VPm_State, X25VDm_State \
            ); \
        }
#endif /* MDebug_X25X31PmDataInd */
#if MDebug_HistoryAfterLoading
#define MMd_X25X31PmDataInd() \
        if (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
        { \
            Md_Add( B3_BChan, CMd_X25X31PmDataInd, B3_Param1, B3_Param2, \
                    X25VSc_PaketTyp, X25VPm_State, X25VDm_State \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31RmDataInd
extern void Md_PrintX25X31RmDataInd
       ( int                 ChanId,
         int32               Param1,
         int32               Param2,
         int                 PaketTyp,
         int                 RmState
       );
#define MMd_X25X31RmDataInd() \
        if (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
        { \
            Md_PrintX25X31RmDataInd \
            (B3_BChan, B3_Param1, B3_Param2, X25VSc_PaketTyp, X25VRm_State); \
        }
#endif /* MDebug_X25X31RmDataInd */
#if MDebug_HistoryAfterLoading
#define MMd_X25X31RmDataInd() \
        if (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
        { \
            Md_Add( B3_BChan, CMd_X25X31RmDataInd, B3_Param1, B3_Param2, \
                    X25VSc_PaketTyp, X25VRm_State \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31IncomingMessages
extern void Md_PrintX25X31IncomingMessages
       ( int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2,
         int                 RmState,
         int                 RmProtokoll
       );
#define MMd_X25X31IncomingMessages() \
        if (Md_StackMessageDebuggen(B3_Msg.Msg)) \
        { \
            Md_PrintX25X31IncomingMessages \
            ( B3_BChan, B3_Msg.Msg, B3_Param1, B3_Param2, X25VRm_State, \
              X25VRm_Protokoll \
            ); \
        }
#endif /* MDebug_X25X31IncomingMessages */
#if MDebug_HistoryAfterLoading
#define MMd_X25X31IncomingMessages() \
        if (Md_StackMessageDebuggen(B3_Msg.Msg)) \
        { \
            Md_Add( B3_BChan, CMd_X25X31IncomingMessages, B3_Msg.Msg, \
                    B3_Param1, B3_Param2, X25VRm_State, X25VRm_Protokoll\
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToCapi
extern void Md_PrintX25X31QueueToCapi
       ( int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#define MMd_X25X31QueueToCapi() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_PrintX25X31QueueToCapi(B3_BChan, Message, Param1, Param2); \
        }
#endif /* MDebug_X25X31QueueToCapi */
#if MDebug_HistoryAfterLoading
#define MMd_X25X31QueueToCapi() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add( B3_BChan, CMd_X25X31QueueToCapi, Message, Param1, \
                    Param2 \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_X25X31QueueToE2
extern void Md_PrintX25X31QueueToE2
       ( int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#define MMd_X25X31QueueToE2() \
        if ( Md_StackMessageDebuggen(Message) \
             || ( (Message == DL_DATA_REQ) \
                  && (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
                ) \
           ) \
        { \
            X25TBu_Buffer    *X25Bu_Buffer; \
            X25Bu_Buffer = (X25TBu_Buffer *) Param1; \
            Md_PrintX25X31QueueToE2 \
            ( B3_BChan, Message, \
              (Message != DL_DATA_REQ) ? Param1 : X25VBu_MsgTyp, \
              Param2 \
            ); \
        }
#endif /* MDebug_X25X31QueueToE2 */
#if MDebug_HistoryAfterLoading
#define MMd_X25X31QueueToE2() \
        if ( Md_StackMessageDebuggen(Message) \
             || ( (Message == DL_DATA_REQ) \
                  && (Md_X25MessageDebuggen(X25VSc_PaketTyp)) \
                ) \
           ) \
        { \
            X25TBu_Buffer    *X25Bu_Buffer; \
            X25Bu_Buffer = (X25TBu_Buffer *) Param1; \
            Md_Add( B3_BChan, CMd_X25X31QueueToE2, Message, \
                    (Message != DL_DATA_REQ) ? Param1 : X25VBu_MsgTyp, \
                    Param2 \
                  ); \
        }
#endif /* MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages
extern void Md_DebugB3NoX25IncomingMessages
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2,
         int                 B3Protokoll
       );
#if MDebug_B3NoX25IncomingMessages
#define MMd_B3NoX25IncomingMessages() \
        if (Md_StackMessageDebuggen(B3_Msg.Msg)) \
        { \
            Md_DebugB3NoX25IncomingMessages \
            ( 0, MMd_GetTimerUnits(), B3_BChan, B3_Msg.Msg, B3_Param1, \
              B3_Param2, B3_Protokoll \
            ); \
        }
#else /* MDebug_B3NoX25IncomingMessages */
#define MMd_B3NoX25IncomingMessages() \
        if (Md_StackMessageDebuggen(B3_Msg.Msg)) \
        { \
            Md_Add( B3_BChan, CMd_B3NoX25IncomingMessages, B3_Msg.Msg, \
                    B3_Param1, B3_Param2, B3_Protokoll \
                  ); \
        }
#endif /* MDebug_B3NoX25IncomingMessages */
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25IncomingMessages */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi
extern void Md_DebugB3NoX25QueueToCapi
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#if MDebug_B3NoX25QueueToCapi
#define MMd_B3NoX25QueueToCapi() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_DebugB3NoX25QueueToCapi \
            (0, MMd_GetTimerUnits(), B3_BChan, Message, Param1, Param2); \
        }
#else /* MDebug_B3NoX25QueueToCapi */
#define MMd_B3NoX25QueueToCapi() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add( B3_BChan, CMd_B3NoX25QueueToCapi, Message, Param1, \
                    Param2 \
                  ); \
        }
#endif /* MDebug_B3NoX25QueueToCapi */
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToCapi */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2
extern void Md_DebugB3NoX25QueueToB2
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#if MDebug_B3NoX25QueueToB2
#define MMd_B3NoX25QueueToB2() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_DebugB3NoX25QueueToB2 \
            (0, MMd_GetTimerUnits(), B3_BChan, Message, Param1, Param2); \
        }
#else /* MDebug_B3NoX25QueueToB2 */
#define MMd_B3NoX25QueueToB2() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add(B3_BChan, CMd_B3NoX25QueueToB2, Message, Param1, Param2); \
        }
#endif /* MDebug_B3NoX25QueueToB2 */
#endif /* MDebug_HistoryAfterLoading || MDebug_B3NoX25QueueToB2 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi
extern void Md_DebugApplicationToCapi
       ( int                 AktionsNummer,
         long                TicValue,
         int                 MsgTyp,
         int                 MsgRegTyp,
         int                 ApplId,
         int                 Controller,
         int                 MsgNr
       );
#if MDebug_ApplicationToCapi
#define MMd_ApplicationToCapi() \
        if (Md_CapiMessageDebuggen(cmsg->Command)) \
        { \
            Md_DebugApplicationToCapi \
            ( 0, MMd_GetTimerUnits(), cmsg->Command, cmsg->Subcommand, \
              cmsg->ApplId, (int) cmsg->adr.adrController, \
              cmsg->Messagenumber \
            ); \
        }
#else /* MDebug_ApplicationToCapi */
#define MMd_ApplicationToCapi() \
        if (Md_CapiMessageDebuggen(cmsg->Command)) \
        { \
            Md_Add( 0, CMd_ApplicationToCapi, cmsg->Command, \
                    cmsg->Subcommand, cmsg->ApplId, \
                    (int) cmsg->adr.adrController, cmsg->Messagenumber \
                  ); \
        }
#endif /* MDebug_ApplicationToCapi */
#endif /* MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_CapiToApplication
extern void Md_DebugCapiToApplication
       ( int                 AktionsNummer,
         long                TicValue,
         int                 MsgTyp,
         int                 MsgRegTyp,
         int                 ApplId,
         int                 Controller,
         int                 MsgNr
       );
#if MDebug_CapiToApplication
#define MMd_CapiToApplication() \
        if (Md_CapiMessageDebuggen(c20->Command)) \
        { \
            Md_DebugCapiToApplication \
            ( 0, MMd_GetTimerUnits(), c20->Command, c20->Subcommand, \
              c20->ApplId, (int) c20->adr.adrController, c20->Messagenumber \
            ); \
        }
#else /* MDebug_CapiToApplication */
#define MMd_CapiToApplication() \
        if (Md_CapiMessageDebuggen(c20->Command)) \
        { \
            Md_Add( 0, CMd_CapiToApplication, c20->Command, c20->Subcommand, \
                    c20->ApplId, (int) c20->adr.adrController, \
                    c20->Messagenumber \
                  ); \
        }
#endif /* MDebug_CapiToApplication */
#endif /* MDebug_HistoryAfterLoading || MDebug_CapiToApplication */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages
extern void Md_DebugCapiIncomingMessages
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 Message,
         int32               Param1,
         int32               Param2
       );
#if MDebug_CapiIncomingMessages
#define MMd_CapiIncomingMessages() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_DebugCapiIncomingMessages \
            (0, MMd_GetTimerUnits(), ChanId, Message, Param1, Param2); \
        }
#else /* MDebug_CapiIncomingMessages */
#define MMd_CapiIncomingMessages() \
        if (Md_StackMessageDebuggen(Message)) \
        { \
            Md_Add( ChanId, CMd_CapiIncomingMessages, Message, Param1, \
                    Param2 \
                  ); \
        }
#endif /* MDebug_CapiIncomingMessages */
#endif /* MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages*/
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Timer || MDebug_HistoryAfterLoading
extern void Md_DebugTimer
       ( int                 AktionsNummer,
         long                TicValue,
         int                 ChanId,
         int                 DoWhat,
         int                 Handle,
         int                 RetransCount,
         int                 Timeout
       );
#if MDebug_Timer
#define MMd_StopTimer() \
        Md_DebugTimer( 0, MMd_GetTimerUnits(), B2Vc_ChanId, CMd_TimerStop, \
                       B2Vc_RunningTimerHandle, 0, 0 \
                     )
#else /* MDebug_Timer */
#define MMd_StopTimer() \
        Md_Add(B2Vc_ChanId, CMd_TimerStop, B2Vc_RunningTimerHandle, 0, 0)
#endif /* MDebug_Timer */
#endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Timer || MDebug_HistoryAfterLoading
#if MDebug_Timer
#define MMd_StartTimer() \
        Md_DebugTimer( 0, MMd_GetTimerUnits(), B2Vc_ChanId, CMd_TimerStart, \
                       Handle, RetransCount, Timeout \
                     )
#else /* MDebug_Timer */
#define MMd_StartTimer() \
        Md_Add(B2Vc_ChanId, CMd_TimerStart, Handle, RetransCount, Timeout)
#endif /* MDebug_Timer */
#endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Timer || MDebug_HistoryAfterLoading
#if MDebug_Timer
#define MMd_StartTimerT203() \
        Md_DebugTimer( 0, MMd_GetTimerUnits(), B2Vc_ChanId, \
                       CMd_TimerStart, B2CTx_SpecialHandleLifeT203, \
                       B2C_LifeCheckRetransCountN203, \
                       B2C_LifeCheckTimeoutT203 \
                     )
#else /* MDebug_Timer */
#define MMd_StartTimerT203() \
        Md_Add( B2Vc_ChanId, CMd_TimerStart, B2CTx_SpecialHandleLifeT203, \
                B2C_LifeCheckRetransCountN203, B2C_LifeCheckTimeoutT203 \
              )
#endif /* MDebug_Timer */
#endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_Timer || MDebug_HistoryAfterLoading
#if MDebug_Timer
#define MMd_TimerIndication() \
        Md_DebugTimer( 0, MMd_GetTimerUnits(), B2Vc_ChanId, \
                       CMd_TimerIndication, Handle, Repeat, 0 \
                     )
#else /* MDebug_Timer */
#define MMd_TimerIndication() \
        Md_Add(B2Vc_ChanId, CMd_TimerIndication, Handle, Repeat, 0)
#endif /* MDebug_Timer */
#endif /* MDebug_Timer || MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
typedef struct
{
    BYTE                     *Adresse;
    BYTE                     Length;
} TMd_ManuIndParameter;
#define MMd_ManuIndParam(Index, Adr, Laenge) \
        { \
        Parameter[Index].Adresse = (unsigned char *) (Adr); \
        Parameter[Index].Length = Laenge; \
        }
#define MMd_ManuIndParamEnd(Index) \
        { \
        Parameter[Index].Adresse = (unsigned char *) 0; \
        Parameter[Index].Length = 0; \
        }
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
extern void Md_ManuIndStore
       ( char                 *Text,
         TMd_ManuIndParameter *Parameter
       );
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
extern void Md_ManuExit(void);
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
extern BOOL Md_ManuRespIsLocal
       (_cmsg                *cmsg);
#define MMd_ReturnIfManuRespIsLocal(cmsg) \
        if (Md_ManuRespIsLocal(cmsg)) \
        { \
            return; \
        }
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
#define MDg_ManuIndPositon() \
        { \
            ULONG                 Line; \
            TMd_ManuIndParameter  Parameter[2]; \
            MMd_ManuIndParam(0, &Line, sizeof(Line)); \
            MMd_ManuIndParamEnd(1); \
            Line = __LINE__; \
            Md_ManuIndStore(__FILE__, Parameter); \
        }
#else /* MDebug_ManuFacturer */
#define MDg_ManuIndPositon()
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
#define MDg_VoidReturn \
        { \
          MDg_ManuIndPositon(); \
          return; \
        }
#else /* MDebug_ManuFacturer */
#define MDg_VoidReturn       return;
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_ManuFacturer
#define MDg_Return(Value) \
        { \
          MDg_ManuIndPositon(); \
          return Value; \
        }
#else /* MDebug_ManuFacturer */
#define MDg_Return(Value) return Value;
#endif /* MDebug_ManuFacturer */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (defined(T1_B) || (defined(T1_D))) && MDebug_HistoryAfterLoading
extern void Md_TBoardStop(void);
#endif /* (defined(T1_B) || (defined(T1_D))) && MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(T1_T) && MDebug_HistoryAfterLoading
extern void Md_BBoardStop(void);
extern void Md_DBoardStop(void);
#endif /* defined(T1_T) && MDebug_HistoryAfterLoading */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NDEBUG))
typedef unsigned int         TMd_KommandoCallValue;
#endif /* (! defined(NDEBUG)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
extern BOOL Md_KommandoCall
       ( TMd_KommandoCallValue Auftrag,
         BYTE                  Parameter[4],
         USHORT                ApplId,
         ULONG                 Controller
       );
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber && defined(T1_T)
extern void Md_KommandoCallToBProzessor
       ( TMd_KommandoCallValue Auftrag,
         BYTE                  Parameter[4]
       );
#endif /* MDebug_SpecialTriggerCallNumber && defined(T1_T) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber && defined(T1_T)
extern void Md_KommandoCallToDProzessor
       ( TMd_KommandoCallValue Auftrag,
         BYTE                  Parameter[4]
       );
#endif /* MDebug_SpecialTriggerCallNumber && defined(T1_T) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
extern BOOL Md_IsKommando
       ( char                *CalledPartyNumber,
         USHORT              ApplId,
         ULONG               Controller
       );
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if MDebug_SpecialTriggerCallNumber
#define MMd_SpecialTriggerCallNumber() \
        if (cmsg->Command == CAPI_CONNECT) \
        { \
            if ( Md_IsKommando( (char *) cmsg->CalledPartyNumber, \
                                cmsg->ApplId, \
                                cmsg->adr.adrController \
                              ) \
               ) \
            { \
                CONNECT_CONF_INFO(cmsg) = ERR_OSResource; \
                CAPI_PUT_CMSG(cmsg); \
                return; \
            } \
        }
#endif /* MDebug_SpecialTriggerCallNumber */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CMd_T1Speichertest && defined(T1_B)
extern void Rpc_InitSpeichertest(void);
#endif /* CMd_T1Speichertest && defined(T1_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CMd_T1Speichertest && defined(T1_B)
extern void Rpc_StopSpeichertest(void);
#endif /* CMd_T1Speichertest && defined(T1_B) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if CMd_T1Speichertest && defined(T1_B)
extern void Rpc_ShowRangesSpeichertest(void);
#endif /* CMd_T1Speichertest && defined(T1_B) */

#endif /* _MDEBUG_H */
