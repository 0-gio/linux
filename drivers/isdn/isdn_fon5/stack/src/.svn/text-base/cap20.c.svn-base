/*---------------------------------------------------------------------------*\

 * $Id: cap20.c 1.144 2006/07/20 07:51:22Z strevisany Exp $

 * $Log: cap20.c $
 * Revision 1.144  2006/07/20 07:51:22Z  strevisany
 * - GetBchannelinfo fuer POTS und SIP korrigiert
 * Revision 1.143  2006/07/12 07:10:38Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.142  2006/04/19 06:33:20Z  strevisany
 * Revision 1.141  2005/08/05 15:08:46Z  strevisany
 * Revision 1.140  2005/06/24 07:16:40Z  strevisany
 * Revision 1.139  2005/06/20 08:50:21Z  strevisany
 * - 16Bit-Linear-B-Protokoll dazu
 * Revision 1.138  2005/02/23 14:46:27Z  strevisany
 * - Zugrif.h berichtigt
 * Revision 1.137  2005/02/18 13:41:06Z  strevisany
 * - V110 raus bei FritzX
 * Revision 1.136  2005/02/10 13:08:52Z  MPlein
 * -MP: Warnings
 * Revision 1.135  2005/02/08 16:01:43Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.134  2005/02/08 14:56:24Z  MPlein
 * -HJO: Bugfix HoldInd
 * Revision 1.133  2004/10/15 08:45:55Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.132  2004/08/20 08:35:44Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.131  2004/08/06 10:22:07Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.130  2004/08/04 13:36:23Z  NPansch
 * - NP: DataB3Req: maximal bis zu 4096 Bytes mˆglich
 * Revision 1.129  2004/07/07 12:41:38Z  ugillieron
 * Revision 1.128  2004/06/18 08:02:36Z  strevisany
 * - Data B3_Req immer mit bis zu 2048 Bytes
 * Revision 1.127  2004/06/17 08:24:29Z  broesicke
 * zugriff.h
 * Revision 1.126  2004/06/17 07:56:17Z  strevisany
 * Defines bereinigt
 * Revision 1.125  2004/06/02 07:55:26Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.124  2004/05/26 14:46:55Z  ugillieron
 * Revision 1.123  2004/04/27 12:38:30Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.122  2004/02/10 12:28:41Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.121  2003/12/08 12:11:10Z  klinde
 * Fix: HOLD_IND wird verzˆgert bis B-Kanal abgebaut ist
 * Revision 1.120  2003/09/03 12:29:45Z  mpommerenke
 * Revision 1.119  2003/08/06 16:47:25Z  mbahr
 * Revision 1.118  2003/02/14 15:40:35Z  strevisany
 * Revision 1.117  2002/10/30 15:05:19Z  Mplein
 * -MP: Schrottmessage nach Cap_MTRaceInd-Message f¸r T1 weg
 * Revision 1.116  2002/06/11 09:57:14Z  hjortmann
 *
 * --- Added comments ---  hjortmann [2002/06/11 09:58:55Z]
 * - MP/HJO: NCCIAlloc Kollision behandeln
 * Revision 1.115  2002/06/10 12:03:50Z  klinde
 * - KL: neue TROJA Implementation
 * Revision 1.114  2002/05/14 12:04:14Z  MPlein
 * -MP: MDebug: ManuiInd-Debugs f¸r Releasevarianten
 * Revision 1.113  2002/04/30 12:21:46Z  MPlein
 * -MP/DDorau: Cap_IgnoreDataCrc. Wenn Inval-Crc, dann testet Funktion ob Crc notwendig
 * Revision 1.112  2002/01/17 12:17:53Z  mplein
 * -MP: Mˆglichkeit ¸ber eine bestimmte Telefonnummer in das
 *      Treibergeschehen einzugreifen
 * Revision 1.111  2001/07/18 09:40:54Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.110  2001/06/07 11:49:33Z  broesicke
 * B1-Protokollsupport f¸r M3 angepasst
 * Revision 1.109  2001/05/31 11:41:06Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.108  2001/05/08 15:37:02Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.107  2001/01/23 12:00:31Z  HJOrtmann
 * - MP: include file anderer Name
 * Revision 1.106  2001/01/23 10:18:08Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.105  2001/01/23 09:20:59Z  HJOrtmann
 * - MP/HJO: manu.c benˆtigt keine Sched-Semaphore mehr
 * Revision 1.104  2000/10/23 14:26:20Z  HJOrtmann
 * - HJO/NP: ATM first try
 * Revision 1.103  2000/07/10 14:22:44Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.102  2000/05/05 10:58:51Z  HJOrtmann
 * - HJO/MP: OLDB1NIE (f¸r T1)
 * Revision 1.101  2000/04/06 08:49:16Z  MPommerenke
 * - MaPom: define _transputer erg‰ntzt
 * Revision 1.100  2000/04/06 08:26:20Z  MPommerenke
 * - MaPom/Nils: nur _transputer: PREPAERE Pointer zur¸cksetzen
 * Revision 1.99  2000/02/22 14:59:27Z  HJOrtmann
 * Revision 1.97  2000/02/02 14:53:25Z  HJOrtmann
 * - HJO/MP: bei T1 Tx Ressource freigeben (wg. RPC)
 * Revision 1.96  1999/11/08 16:35:58Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.95  1999/09/23 11:20:01Z  MPommerenke
 * - MaPom: anzahl B-Channel in Profile()
 * Revision 1.94  1999/09/14 07:56:08Z  MPommerenke
 * - MaPom: warning vermieden
 * Revision 1.93  1999/09/10 14:11:49Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.92  1999/09/06 13:10:46Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.91  1999/08/04 10:35:55Z  MPommerenke
 * - MaPom: Syntax
 * Revision 1.90  1999/08/04 09:54:25Z  HJOrtmann
 * - HJO/NP: Modem_NCPI neue Schnittstelle
 * Revision 1.89  1999/08/02 12:02:12Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.88  1999/06/11 09:21:06Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.87  1999/06/09 12:01:58  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.86  1999/06/08 12:45:01  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.85  1999/06/04 10:21:00  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.84  1999/05/04 14:09:15  HJOrtmann
 * - HJO/MP: DChan0 --> Interface
 * Revision 1.83  1999/05/04 13:19:57  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.82  1999/04/22 11:36:15  HJOrtmann
 * - HJO/MaPom: Allignment wg. C4
 * Revision 1.81  1999/03/02 13:02:04  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.80  1999/02/25 13:49:27  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.79  1999/02/16 14:17:11  HJOrtmann
 * - HJO/MP: 3.06-15f (Bugfix ADC?: INVAL_DATA_CONFs nicht in die Anwendung
 *           dadurch keine DATA_B3_REQs w‰hrend des Abbaus
 * Revision 1.78  1999/01/21 14:07:29  HJOrtmann
 * - HJO: PICO ‹bersetzung ermˆglicht
 * Revision 1.77  1998/12/09 16:29:17  HJOrtmann
 * - HJO/MP: RESET_REQ/IND
 * Revision 1.76  1998/12/01 13:31:50  HJOrtmann
 * - HJO: unused variables removed
 * Revision 1.75  1998/11/20 13:03:48  HJOrtmann
 * - MP: neues B3 Protokoll FritzServer (X.25/X.75)
 * Revision 1.74  1998/11/11 16:14:07  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.73  1998/11/11 14:44:04  HJOrtmann
 * - HJO: VCOMM1(hd) ohne V.110, VCOMM2 (fd) mit V.110
 * Revision 1.72  1998/09/01 15:46:12  HJOrtmann
 * - HJO/Diego: VCOMM zur Zeit ohne V.110
 * Revision 1.71  1998/05/13 14:29:27  HJOrtmann
 * - HJO/AKO: ƒnderung Schnittstelle B3_T30GetNCPI
 * Revision 1.70  1998/04/28 08:27:38  HJOrtmann
 * - HJO/Diego: FaxLib beachtet leeren NCPI nicht
 * Revision 1.69  1998/04/15 11:27:53  HJOrtmann
 * - HJO/MP: neuer NCCIZustand InDeakt f¸r CONFs beachten
 * Revision 1.68  1998/04/02 11:31:49  HJOrtmann
 * - HJO: f¸r GSM immer 0x40 im GetProfile liefern
 * Revision 1.67  1998/02/11 12:40:36  HJOrtmann
 * - HJO/MP: first try: bei DEAKT_REQ B-Kanal 'zumachen' (NCCI-State)
 * Revision 1.66  1998/01/16 15:25:23  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.65  1997/12/18 09:50:38  HJOrtmann
 * - HJO: ConnectB3T90ActiveInd ncci initialisieren
 * Revision 1.64  1997/11/05 14:45:57  hjortmann
 * - HJO: Syntaxcheck
 * Revision 1.63  1997/11/04 10:07:45  hjortmann
 * - HJO/MP: T90ActiveInd eingebaut
 * Revision 1.62  1997/10/28 17:18:21  hjortmann
 * - HJO: Support of B3 Protocol MODEM
 * Revision 1.61  1997/10/02 13:26:38  hjortmann
 * - HJO/MP: VORAB-BugFix wg. V.42bis u. Fax:
 *           Laufzeitproblem wg. Resourcenfreigabe
 * Revision 1.60  1997/08/22 13:37:14  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.59  1997/08/01 10:08:38  HJOrtmann
 * - HJO/JOSH: fÅr aktive Karten nur MaxcBlkSize senden mîglich
 * Revision 1.58  1997/06/09 11:11:17  DFriedel
 * - Diego: Korrektur "int 16" darf kein Space enthalten
 * Revision 1.57  1997/06/06 10:12:02  HJOrtmann
 * - HJO: GetProfile ManufacturerSpecificData
 * Revision 1.56  1997/05/06 16:13:38  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.55  1997/04/29 12:20:15  HJORTMANN
 * - HJO/MaPom: bei GSM B1 Protokoll Modem mit anzeigen
 * Revision 1.54  1997/04/10 18:17:36  JSCHIEBERLEIN
 * - JOSH: include rpc_tb for T1 only
 * Revision 1.53  1997/04/09 13:40:12  JSchieberlein.sw.avm
 * - JOSH: CA_NEW_DATA_B3_IND fÅr T1 entfernt
 * Revision 1.52  1997/03/11 14:18:20  HJORTMANN
 * - JOSH: fÅr T1 BDATA_FreeTx schon im RPC geschehen
 * Revision 1.51  1997/03/06 14:56:19  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.50  1997/02/12 16:30:46  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.49  1997/01/30 14:59:51  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.48  1997/01/28 17:39:16  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefÅgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.47  1997/01/14 16:25:40  HJORTMANN
 * - HJO: statt D3_BCh lieber CAP_PLCIBCHAN benutzen
 * Revision 1.46  1996/12/17 14:19:25  HJORTMANN
 * - HJO/AK: Datum/Uhrzeit fÅr Fax setzen
 * Revision 1.45  1996/11/07 17:59:07  HJORTMANN
 * - HJO: CheckConfirmation nicht mehr benîtigt
 * Revision 1.44  1996/11/04 12:54:39  HJORTMANN
 * - HJO: CheckConfirmation wg. StarvationProblem
 * Revision 1.43  1996/10/29 10:14:55  HJORTMANN
 * - énderung Testausgaben
 * Revision 1.42  1996/10/25 12:49:46  HJORTMANN
 * - HJO/JOSH: fÅr T1_T zusÑtzliche ParameterÅbergabe
 * Revision 1.41  1996/10/18 14:31:50  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.40  1996/10/17 18:26:36  HJORTMANN
 * - HJO/MP: X.31 auch in B-Kanal routen
 * Revision 1.39  1996/10/17 18:25:23  HJORTMANN
 * - HJO: Messages DL_(DE)AKT_REQ erhalten BChan als zusÑtzlichen Parameter
 * Revision 1.38  1996/10/10 18:22:03  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.37  1996/10/04 10:57:01  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.36  1996/09/30 10:14:49  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.35  1996/09/27 10:44:22  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.34  1996/09/11 17:20:27  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.33  1996/09/09 15:59:00  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.32  1996/09/09 15:09:07  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.31  1996/09/09 11:06:49  HJORTMANN
 * - HJO/JOSH: CA_NEW_NCCI erhÑlt zusÑtzlich die Blocksize
 * Revision 1.30  1996/09/09 10:48:35  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.29  1996/09/05 16:16:30  HJORTMANN
 * - HJO/JOSH: BDATA dem B-Kanal zugeschlagen, CA_* nach CAPI
 * Revision 1.28  1996/09/05 12:06:50  HJORTMANN
 * - HJO/JOSH: Parameter ApplId wurde bei NCCIAlloc nicht benutzt
 * Revision 1.27  1996/08/27 17:56:08  HJORTMANN
 * - HJO: kein zusÑtzlicher Parameter in CheckNCCI
 * Revision 1.26  1996/08/27 17:51:15  HJORTMANN
 * - HJO/Diego: NCCI ÅberprÅfung auch bei PLCI im State 6 zulassen, damit auch
 *              nach einer ev. DISCONNECT_IND vor der DISCONNECT_B3_RESP der
 *              Zustand 'notInCurrentState' erreicht werden kann, um ev.
 *              Antworten zu unterdrÅcken
 * Revision 1.25  1996/08/05 13:45:41  DFRIEDEL
 * - Diego: Aufnahme DTMF in Global Options fÅr defined (DTMF)
 * Revision 1.24  1996/07/30 12:34:18  DFRIEDEL
 * - Diego: E1B_Flush bei Abbau fÅr passive Karten aufrufen, damit die E1
 *          keine Daten der Applikation nach der DisconnectB3Ind benutzt
 * Revision 1.23  1996/07/29 18:41:28  HJORTMANN
 * - HJO: DTMF static buffer fÅr return values
 * Revision 1.22  1996/07/29 11:40:21  HJORTMANN
 * - HJO: DTMF Erweiterung
 * Revision 1.21  1996/07/26 13:29:56  HJORTMANN
 * - HJO: T30Ext leerer ncpi richig behandeln
 * Revision 1.20  1996/07/25 17:43:48  HJORTMANN
 * - HJO/AKO: fÅr T.30 wird SetNCPI genutzt, um ESTABLISH_REQ anzuzeigen
 *            deswegen auch aufrufen, wenn kein ncpi vorhanden ist!
 * Revision 1.19  1996/07/25 17:10:42  HJORTMANN
 * - HJO: ncpi handling unter CAPI Kontrolle
 * Revision 1.18  1996/07/24 16:33:01  HJORTMANN
 * - HJO: Support von T30Ext. und 'neue' T30 B3 Schnittstelle
 * Revision 1.17  1996/07/23 16:21:28  HJORTMANN
 * -HJO: Integration DOS Treiber (Arrays statt Speicher)
 * Revision 1.16  1996/07/23 16:03:01  HJORTMANN
 * - HJO: Protokoll T30Ext hinzu
 * Revision 1.15  1996/07/18 16:48:02  HJORTMANN
 * - HJO: V.120 als Protokoll freigeben
 * Revision 1.14  1996/06/26 14:37:04  HJORTMANN
 * - HJO: Reason_B3 fÅr T30: 0 == no error
 * Revision 1.13  1996/06/17 17:39:12  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.12  1996/06/10 10:36:11  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          NCPI wird Åber T30 Funktion aus E1 geholt, dynamische Alloziierung
 *          der NCPIs, Keine B3_Enqueue Funktionsreferenz mehr
 * Revision 1.11  1996/05/21 18:59:14  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.10  1996/05/14 11:46:56  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.9  1996/04/17 10:48:34  HJORTMANN
 * -HJO: PLCI/NCCI erhalten ja eigenes adr-Feld (mehrere NCCIs pro PLCI)
 * Revision 1.8  1996/04/16 17:13:28  HJORTMANN
 * -HJO: PICO Åbersetzbar (weniger Code)
 * Revision 1.7  1996/04/16 13:08:11  DFRIEDEL
 * -Diego, HJO: Anpassung der wg. Broadcasting geÑnderten CAP_DCheckPLCI
 *              Funktion, NachfÅhrung CAP_PLCIDiscPending
 * Revision 1.5  1996/03/26 12:37:55  Diego
 * - Diego: Deaktivieren der E1 fÅr DisconnectB3Ind fÅr B2-Protokolle
 *          die keinen Abbau im Protokoll haben
 * Revision 1.4  1996/03/25 11:16:41  HJORTMANN
 * - Diego: Anzahl B-KanÑle zurÅckgeben
 * Revision 1.3  1996/03/14 15:23:08  HJORTMANN
 * - HJO: im State5 keine CONFs mehr an die Anwendung
 * Revision 1.2  1996/03/12 16:58:56  Diego
 * - Diego: FÅr defined (C_PASSIV) wird bei der DisconnectB3Ind die E1
 *          deaktiviert, damit nicht auf ungÅltigen UserdatenrÑumen
 *          gearbeitet wird
 * Revision 1.1  1996/03/08 16:21:37  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/
#include "basetype.h"

#include "capi20.h"
#include "cap20.h"
#include "cap20d.h"
#include "cap20b.h"
#include "err20.h"

#include "queues.h"
#include "mytimer.h"
#include "d3_data.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "bdata.h"
#include "b3_data.h"
#include "b3_mgt.h"
#include "b3_t30.h"
#include "x25.h"
#endif
#if !defined(_transputer)
#include "zugriff.h"
#endif
#include "manu.h"
#include "e1.h"
#include "blk.h"
#include "analog.h"

#include "utils/lower.h"
#include "ca_map.h"
#include "mdebug.h"
#include "patch.h"
/*---- #define DEBUG_APPL ----*/
/*---- #define DEBUG_PRO ----*/
#if (defined(DEBUG_APPL) || defined(DEBUG_PRO)) && !defined(NDEBUG)
#include "debug.h"
#endif

#if defined (T1_T)
#include "rpc_tb.h"
#include "rpc_t1.h"
#endif

static void     REQHandler(_cmsg *Msg);
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
static void     RESPHandler(_cmsg *Msg);
static void     BHandler(USHORT Msg, int32 Param, int32 Param2, BCHAN BChan);
static BOOL     ConnectB3Req(_cmsg *Msg);
static BOOL     DisconnectB3Req(_cmsg *cmsg, NCCI ncci);
static BOOL     ResetB3Req(_cmsg *cmsg, NCCI ncci);
static BOOL     DataB3Req(_cmsg *Msg, NCCI ncci);
static BOOL     ConnectB3Ind (_cmsg *Msg, BCHAN BChan, NCCI ncci);
#if defined(X25)
static BOOL     FServerConnectB3Ind (_cmsg *Msg, BCHAN BChan, NCCI ncci);
#endif /* defined(X25) */
static BOOL     ConnectB3ActiveInd (_cmsg *Msg, NCCI ncci);
static BOOL     DisconnectB3Ind (_cmsg *Msg, NCCI ncci, _cword ReasonB3);
static BOOL     ResetB3Ind (_cmsg *Msg, NCCI ncci);
static void     NCCI_Init (NCCI ncci, PLCI p, _cword ApplId, BCHAN Bch);
static _cword   CheckNCCIState(_cmsg *cmsg, CAP_NCCISTATE *state);

static _cstruct CAP_BGetNCPI(NCCI ncci, _cword *Reason_B3);
static void     CAP_BClearNCPI(NCCI ncci, _cstruct ncpi);
static _cword   CAP_BSendMessageWithNCPI(NCCI ncci, _cstruct ncpi, USHORT cmsg);
static void     DoDisconnectB3Resp(NCCI ncci);
#if defined(DTMF) || defined(PCMROUTER_DTMF)
static BOOL     DTMFInd (_cmsg *cmsg, PLCI plci, USHORT Param);
#endif
#if defined(T90)
static BOOL     ConnectB3T90ActiveInd(_cmsg *Msg, NCCI ncci);
#endif
#if defined(MODEM)
extern _cword B3_MODEMGetNCPI (BCHAN BChan, BYTE *ncpi);
#endif

#define CAP_GetNCCIFromCmsg(cmsg)   ((NCCI)(((_cword)(cmsg->adr.adrNCCI >> 16)) - 1))
#endif


/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/

#if defined (FAX)
char AVMTime[80] = {0};
#endif

#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
static CAP_NCCISTATE VS_CONNECT_B3_ACTIVE_IND[] = { CAP_NCCI_STATE_2 , CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_CONNECT_B3_RESP[]       = { CAP_NCCI_STATE_1 , CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DATA_B3_REQ[]           = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DATA_B3_CONF[]          = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_3, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DATA_B3_IND[]           = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_3, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DATA_B3_RESP[]          = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_3, CAP_NCCI_STATE_5 , CAP_NCCI_STATE_IN_DEAKT, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DISCONNECT_B3_REQ[]     = { CAP_NCCI_STATE_1 , CAP_NCCI_STATE_2 , CAP_NCCI_STATE_3 , CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_IN_DEAKT, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DISCONNECT_B3_IND[]     = { CAP_NCCI_STATE_1 , CAP_NCCI_STATE_2 , CAP_NCCI_STATE_3 , CAP_NCCI_STATE_4 , CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_IN_DEAKT, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_DISCONNECT_B3_RESP[]    = { CAP_NCCI_STATE_5 , CAP_NCCI_STATE_IN_DEAKT, CAP_NCCI_STATE_0 };
static CAP_NCCISTATE VS_RESET_B3_REQ[]          = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_0 };

#if defined(X25)
static CAP_NCCISTATE VS_FS_CONNECT_B3_RESP[]    = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_0 };
#endif
#if defined(T90)
static CAP_NCCISTATE VS_CONNECT_B3_T90_ACTIVE_IND[] = { CAP_NCCI_STATE_ACT , CAP_NCCI_STATE_0 };
#endif
#endif


/*---------------------------------------------------------------------------*\
 * Behandeln von CAPI-Messages von Appikationen
\*---------------------------------------------------------------------------*/
void CAPI_AppHandler(_cmsg *cmsg) {

#   if (D_MAXCHANNEL > 1)
    _cword      Controller;
#   endif

#   ifdef DEBUG_APPL
    CA_PRINTF ("\n%s%s(ApplId=%d, Ctrl=0x%08x)", CAPIMSGTYPE(cmsg->Command), CAPIMSGREQTYPE(cmsg->Subcommand),cmsg->ApplId, cmsg->adr.adrController);
#   endif
#   if MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi
    MMd_ApplicationToCapi();
#   endif /* MDebug_HistoryAfterLoading || MDebug_ApplicationToCapi */
#   if MDebug_ManuFacturer
    MMd_ReturnIfManuRespIsLocal(cmsg);
#   endif /* MDebug_ManuFacturer */

    info(CA_APPLDATA(cmsg->ApplId) != 0);
    if(CA_APPLDATA(cmsg->ApplId) == 0) {
            cmsg->Info = ERR_IllegalApplicationNumber;
            CAPI_PUT_CMSG (cmsg);
            return;
    }

    switch (cmsg->Subcommand) {

        case CAPI_REQ:
            CAPI_CMSG_ANSWER (cmsg);
#if (D_MAXCHANNEL > 1)
            Controller = ((_cword)cmsg->adr.adrController & 0x7F) - 1;
            if ((Controller <  (_cword)(CAPI_INDEX)) ||
                (Controller >= (_cword)(CAPI_INDEX + D_MAXCHANNEL))
               )
#else
            if ((((_cword)cmsg->adr.adrController & 0x7F) - 1 ) != (_cword)CAPI_INDEX)
#endif
            {
                cmsg->Info = ERR_IllegalController;
                CAPI_PUT_CMSG (cmsg);
                return;
            }
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
            if ( (cmsg->Command > 0x80) && (cmsg->Command < 0xff) ) {
                REQHandler(cmsg);
            } else
#endif
            if (cmsg->Command == 0xff) {
                ManuREQHandler(cmsg);
            } else {
                #if MDebug_SpecialTriggerCallNumber
                MMd_SpecialTriggerCallNumber();
                #endif /* MDebug_SpecialTriggerCallNumber */
                CAP_DREQHandler(cmsg);
            }
            break;
        case CAPI_RESP:
#if (D_MAXCHANNEL > 1)
            Controller = ((_cword)cmsg->adr.adrController & 0x7F) - 1;
            if ((Controller <  (_cword)(CAPI_INDEX)) ||
                (Controller >= (_cword)(CAPI_INDEX + D_MAXCHANNEL))
               )
#else
            if ((((_cword)cmsg->adr.adrController & 0x7F) - 1 ) != (_cword)CAPI_INDEX)
#endif
            {
                return;
            }
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
            if ( (cmsg->Command > 0x80) && (cmsg->Command < 0xff) ) {
                RESPHandler(cmsg);
            } else if (cmsg->Command == 0xff) {
                ManuRESPHandler(cmsg);
            } else
#endif
            {
                CAP_DRESPHandler(cmsg);
            }
            break;
    }
}

/*--------------------------------------------------------------------------    -*\
 * Behandeln von Messages der unteren Ebenen
\*--------------------------------------------------------------------------    -*/
void CAPI_Handler() {
    USHORT      Message;
    BCHAN       ChanId;
    int32       Param1;
    int32       Param2;

    /*----- Message holen - es mu· eine da sein -----*/
    Message = CAPI_Dequeue32(&Param1, &Param2, &ChanId);
#   ifdef DEBUG_PRO
    CA_PRINTF ("\n[%d]CAP20:%s(%x:%x)", ChanId, MSGTYPE(Message), Param1, Param2);
#   endif
#   if MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages
    MMd_CapiIncomingMessages();
#   endif /* MDebug_HistoryAfterLoading || MDebug_CapiIncomingMessages */
    if (ChM_IsDChan(ChanId)) {
        CAP_DHandler (Message, Param1, Param2, ChanId);
    }
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    else {
        BHandler (Message, Param1, Param2, ChanId);
    }
#endif
}

#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
/*---------------------------------------------------------------------------*\
 * REQUEST_HANDLER
\*---------------------------------------------------------------------------*/
static void  REQHandler(_cmsg *cmsg) {
    NCCI                ncci;

    ncci = CAP_GetNCCIFromCmsg(cmsg);

    switch (cmsg->Command) {
    case CAPI_DATA_B3:
        if (!DataB3Req(cmsg,ncci)) return;
        break;
    case CAPI_CONNECT_B3:
        if (!ConnectB3Req(cmsg)) return;
        goto PutMessage;
    case CAPI_DISCONNECT_B3:
        if (!DisconnectB3Req(cmsg, ncci)) return;
        break;
    case CAPI_RESET_B3:
        if (!ResetB3Req(cmsg, ncci)) return;
        break;
    default:
        cmsg->Info = ERR_IllegalCommandOrSubCommand;
        break;
    }
    if ( (cmsg->Info == ERR_MessageNotSupportedInCurrentState) &&
         (
             /*----- ncci ist gÅltig, jetzt state abfragen -----*/
             (CAP_NCCIState(ncci) == CAP_NCCI_STATE_5) ||
             (CAP_NCCIState(ncci) == CAP_NCCI_STATE_IN_RELEASE) ||
             (CAP_NCCIState(ncci) == CAP_NCCI_STATE_IN_DEAKT)
         )
       ) {
       /*----- State 5: nach DISCONNECT_B3_IND keine Messages mehr -----*/
       return;
    }
PutMessage:
    CAPI_PUT_CMSG (cmsg);
}

/*---------------------------------------------------------------------------*\
 * RESPONSE HANDLER
\*---------------------------------------------------------------------------*/
static void  RESPHandler(_cmsg *cmsg) {
    NCCI    ncci;
    BDATA   Handle;

    ncci = CAP_GetNCCIFromCmsg(cmsg);

    switch (cmsg->Command) {

    case CAPI_DATA_B3 :
        if (CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_DATA_B3_RESP)) return;
        Handle = BDATA_GetHandle_Rx(ncci, cmsg->DataHandle + 1);
        B3_Enqueue32
        (NL_READY_REQ, BDATA_GetB3Handle(Handle), 0, CAP_NCCIBCH(ncci));
        BDATA_FreeHandle(Handle);
        return;

    case CAPI_CONNECT_B3 :
        if (CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_CONNECT_B3_RESP))
        {
#           if defined(X25)
            /* Spezialbehandlung wg. F!Server: */
            if (CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_FS_CONNECT_B3_RESP))
            {
                return;
            }
            if (CAP_PLCIProtocol(CAP_NCCIPLCI(ncci))->B3Proto != CAP20_B3_AVMFRITZSERVER)
            /* Ende Spezialbehandlung wg. F!Server */
#           endif
            {
                return;
            }
        }
        assert ((CAP_NCCIState(ncci) == CAP_NCCI_STATE_1) ||
                (CAP_NCCIState(ncci) == CAP_NCCI_STATE_ACT));

        if (cmsg->Reject) {
            CAP_BSendMessageWithNCPI(ncci, cmsg->NCPI, NL_RELEASE_REQ);
            CAP_NCCIState(ncci) = CAP_NCCI_STATE_4;
        } else {
            CAP_BSendMessageWithNCPI(ncci, cmsg->NCPI, NL_ESTABLISH_RESP);
            /* Spezialbehandlung wg. F!Server: */
            if (CAP_NCCIState(ncci) != CAP_NCCI_STATE_ACT)
            {
                CAP_NCCIState(ncci) = CAP_NCCI_STATE_2;
            }
        }
        break;

    case CAPI_DISCONNECT_B3 :
        if (CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_DISCONNECT_B3_RESP)) return;
        /*----- Resourcen freigeben -----*/
        CAP_BDoDisconnectB3Resp(ncci);
        break;
    }
}

/*---------------------------------------------------------------------------*\
 * B-Handler
\*---------------------------------------------------------------------------*/
static void BHandler(USHORT Msg, int32 Param, int32 Param2, BCHAN BChan) {
    NCCI        ncci = NO_NCCI;
    _cmsg       cmsg[1];
    PBYTE       Data;
    USHORT      Messagenumber, DataHandle;
    _cword      ReasonB3;


    memset (cmsg, 0, sizeof(_cmsg) );

    switch (Msg) {
    case NL_READY_IND :
        assert (BDATA_IsTxHandle(Param) == FALSE);
        /*----- ansonsten wÅrde eine DATA_B3_CONF erzeugt werden mÅssen -----*/
        BDATA_FreeHandle(Param);
        return;
    case NL_DATA_IND:
        ncci = BDATA_GetNCCI(Param);
        if (ncci == NO_NCCI) return;
        {
        USHORT  DataLength, Flags;

        switch (CheckNCCIStateIntern(ncci, (CAP_NCCISTATE *)VS_DATA_B3_IND)) {
            case 0 :
                BDATA_GetDataB3IndParams (Param, Param2,
#               if defined(T1_T)
                                          CAP_NCCIApplId(ncci), CAP_NCCIAdr(ncci),
#               endif
                                          &Data, &DataLength, &DataHandle, &Flags);

                assert(DataLength != 0);
                DATA_B3_IND (cmsg, CAP_NCCIApplId(ncci), CAP_MessageNumber++,
                            CAP_NCCIAdr(ncci),
                            Data,
                            (_cword)  DataLength,
                            (_cword)  DataHandle,
                            (_cword)  Flags);
#if defined(CAPIOSLIB_CHECK_LATENCY)
                capi_parse_timestamp(CAP_NCCIApplId(ncci) & 0x3F, (char *)__func__, Data, DataLength);
#endif/*--- #if defined(CAPIOSLIB_CHECK_LATENCY) ---*/
                return;
#           if defined(T1_T)
            case ERR_MessageNotSupportedInCurrentState:
                B3_Enqueue32(NL_READY_REQ, Param2, 0, BChan);
                BDATA_GetDataB3IndParams (Param, Param2,
                                          CAP_NCCIApplId(ncci), CAP_NCCIAdr(ncci),
                                          &Data, &DataLength, &DataHandle, &Flags);
                /* kein Return, da BDATA-Freigabe */
                break;
#           endif
            }
        }
        /*----- kein break -----*/
    case NL_INVAL_DATA_IND:
        if (Param) {
            assert (BDATA_IsTxHandle(Param) == FALSE);
            /*----- ansonsten wÅrde eine DATA_B3_CONF erzeugt werden mÅssen -----*/
            ncci = BDATA_GetNCCI(Param);
            if (ncci == NO_NCCI) return;
            BDATA_FreeHandle(Param);
        }
        return;

    case NL_DATA_CONF:
    case NL_INVAL_DATA_CONF:
        ncci = BDATA_GetNCCI(Param);

#       if defined (T1)
        /* im Param2 sind Messagenumber und DataHandle codiert */
        /* optimierung der Data B3 Confirmation fÅr T1 RPC */
        BDATA_GetDataB3ConfParams(Param2, &Data, &Messagenumber, &DataHandle);
#       else
        BDATA_GetDataB3ConfParams(Param, &Data, &Messagenumber, &DataHandle);
#       endif
        if (CheckNCCIStateIntern(ncci, (CAP_NCCISTATE *)VS_DATA_B3_CONF) == 0) {
            DATA_B3_CONF(cmsg,
                (_cword) CAP_NCCIApplId(ncci),
                (_cword) Messagenumber,
                (_cdword) CAP_NCCIAdr(ncci),
                (_cword) DataHandle,
                0);
        }
#       if !defined(T1)
        /*----- bei T1 schon vorher passiert -----*/
        CA_FREE_DATA_B3_REQ (CAP_NCCIApplId(ncci), Data);
        BDATA_FreeTx (Param);
#       endif
        return;

    case NL_ACTIVATE_IND:
        if (!ConnectB3Ind (cmsg, BChan, (NCCI)Param)) return;
        ncci = cmsg->p;
        break;

    case NL_ESTABLISH_IND:
        ncci = (NCCI) Param;
        if (!ConnectB3ActiveInd (cmsg, ncci)) return;
        break;

    case NL_RELEASE_IND:        /*----- B3 wurde vom Netz deaktiviert -----*/
        ncci = (NCCI) Param;
        ReasonB3 = (_cword) Param2;
        if (!DisconnectB3Ind (cmsg, ncci, ReasonB3)) return;
        break;

    case NL_RESET_IND:
        ncci = (NCCI) Param;
        if (!ResetB3Ind (cmsg, ncci)) return;
        break;

    case NL_CR_FREE_IND:
        ncci = (NCCI) Param;
        DoDisconnectB3Resp(ncci);
        return;

#   if defined(X25)
    case NL_T90SWITCH_IND:
        ncci = (NCCI) Param;
        switch (Param2) {
#       if defined(T90)
        case 0:
            if (!ConnectB3T90ActiveInd (cmsg, ncci)) return;
            break;
#       endif
        case 1:
            if (!FServerConnectB3Ind (cmsg, BChan, ncci)) return;
            break;
        default:
            assert (0);
        }
        break;
#   endif

#   if defined(DTMF) || defined(PCMROUTER_DTMF)
    case DTMF_IND:
        if (!DTMFInd (cmsg, CAP_DGetPLCI(BChan), (USHORT)Param)) return;
        break;
#   endif
#   if defined(T1)
    case NL_T1_TRACE_IND:
        CAP_T1TraceInd(Param, Param2);
        return;
#   endif /* defined(T1) */
    default:
        return;
    }
    cmsg->Messagenumber = CAP_MessageNumber++;
    CAPI_PUT_CMSG (cmsg);
    if (cmsg->NCPI) CAP_BClearNCPI (ncci, cmsg->NCPI);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectB3ActiveInd (_cmsg *cmsg, NCCI ncci) {

    PLCI plci;

    if (CheckNCCIStateIntern(ncci, (CAP_NCCISTATE *)VS_CONNECT_B3_ACTIVE_IND)) return FALSE;

    plci = CAP_NCCIPLCI(ncci);

    CONNECT_B3_ACTIVE_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, CAP_NCCIAdr(ncci));

    cmsg->NCPI = CAP_BGetNCPI(ncci, NULL);
    CAP_NCCIState(ncci) = CAP_NCCI_STATE_ACT;

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectB3Req(_cmsg *cmsg) {
    static      CAP_PLCISTATE  ValidState[] = {CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0};
    PLCI        plci;
    NCCI        ncci;
    BCHAN       BChan;
    PBYTE       pB3RxApplDataArray[8];
    int         WindowSize;
    int         i;

    plci = CAP_GetPLCIFromCmsg(cmsg);

    cmsg->Info = CAP_DCheckPLCI(plci, (CAP_PLCISTATE *)ValidState, cmsg->ApplId);
    if (cmsg->Info) return TRUE;

    BChan = CAP_PLCIBChan(plci);
    if (BChan == UNDEF_BCHAN) {
        cmsg->Info = ERR_MessageNotSupportedInCurrentState;
        return TRUE;
    }

    switch (CAP_PLCIProtocol(plci)->B3Proto) {
#   if defined(X25)
    case CAP20_B3_AVMFRITZSERVER:
    case CAP20_B3_X25:
    case CAP20_B3_X25DCE:
        ncci = B3_NCCIAlloc (BChan, TRUE);
        break;
#   endif
    default:
        ncci = B3_NCCIAlloc (BChan, FALSE);
        break;
    }

    if (ncci == NO_NCCI) {
        cmsg->Info = ERR_OutOfNCCI;
        return TRUE;
    }

    NCCI_Init (ncci, plci, cmsg->ApplId, BChan);
    CONNECT_B3_RESP_NCCI(cmsg) = CAP_NCCIAdr(ncci);

    if (!CA_MAP_NEW_NCCI (cmsg->ApplId,
                          CONNECT_B3_RESP_NCCI(cmsg),
                          8, CA_BLOCKSIZE(cmsg->ApplId),
#if defined(_transputer)
                          CAP_PLCIPreparedNCCI(plci)
#else
                          NULL
#endif
                          ))  {
#if defined(_transputer)  && (! defined(OLDB1NIE))
        CA_UNPREPARE_NCCI(cmsg->ApplId, CAP_PLCIPreparedNCCI(plci));
        CAP_PLCIPreparedNCCI(plci) = NULL;
#endif /*--- #if defined(_transputer) ---*/
        cmsg->Info = ERR_OutOfNCCI;
        return TRUE;
    }
#if defined(_transputer)
    CAP_PLCIPreparedNCCI(plci) = NULL;
#endif /*--- #if defined(_transputer) ---*/

    memset (pB3RxApplDataArray, 0, sizeof(pB3RxApplDataArray));
    WindowSize = min (8 , (int)CA_WINDOWSIZE(cmsg->ApplId));

    for (i = 0; i < WindowSize; i++) {
        pB3RxApplDataArray[i] =
            CA_MAP_NEW_DATA_B3_IND(cmsg->ApplId, CONNECT_B3_RESP_NCCI(cmsg),i);
    }

    if (!BDATA_InitNCCI (ncci,
                         CA_BLOCKSIZE(cmsg->ApplId),
                         WindowSize,
                         pB3RxApplDataArray)) {
        B3_NCCIFree (ncci);
        CAPI_BFinitNCCI(ncci);
        cmsg->Info = ERR_OutOfNCCI;
        return TRUE;
    }


    cmsg->Info = CAP_BSendMessageWithNCPI(ncci, cmsg->NCPI, NL_ESTABLISH_REQ);

    if (CAP_ERROR(cmsg->Info)) {
        CAPI_BFinitNCCI(ncci);
        B3_NCCIFree (ncci);
    }
    else {
        B3_NCCISetInUse(ncci);
        CAP_NCCIState(ncci) = CAP_NCCI_STATE_2;
    }

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(X25)
static BOOL FServerConnectB3Ind (_cmsg *cmsg, BCHAN BChan, NCCI ncci) {
    PLCI        plci;

    plci = CAP_DGetPLCI(BChan);
    if (plci == NO_PLCI) return FALSE;

    CONNECT_B3_IND_HEADER(cmsg,CAP_PLCIApplId (plci),0,0);

    assert (ncci != B3_NCCI_NOT_ALLOCATED);
    CONNECT_B3_IND_NCCI(cmsg) = CAP_NCCIAdr(ncci);
    CONNECT_B3_IND_NCPI(cmsg) = CAP_BGetNCPI(ncci, NULL);
    return TRUE;
}
#endif /* defined(X25) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectB3Ind (_cmsg *cmsg, BCHAN BChan, NCCI ncci) {
    PLCI        plci;
    PBYTE       pB3RxApplDataArray[8];
    int         WindowSize;
    int         i;

    plci = CAP_DGetPLCI(BChan);
    if (plci == NO_PLCI) return FALSE;

    CONNECT_B3_IND_HEADER(cmsg,CAP_PLCIApplId (plci),0,0);

    if (ncci == B3_NCCI_NOT_ALLOCATED) {
        ncci = B3_NCCIAlloc (BChan, FALSE);
        if (ncci == NO_NCCI) return FALSE;
    }

    NCCI_Init (ncci, plci, cmsg->ApplId, BChan);
    CONNECT_B3_IND_NCCI(cmsg) = CAP_NCCIAdr(ncci);

    if (!CA_MAP_NEW_NCCI (cmsg->ApplId,
                          CONNECT_B3_IND_NCCI(cmsg),
                          8, CA_BLOCKSIZE(cmsg->ApplId),
                          #if defined(_transputer)
                          CAP_PLCIPreparedNCCI(plci)
                          #else
                          NULL
                          #endif
                          ))  {
#if defined(_transputer) && (! defined(OLDB1NIE))
        CA_UNPREPARE_NCCI(cmsg->ApplId, CAP_PLCIPreparedNCCI(plci));
        CAP_PLCIPreparedNCCI(plci) = NULL;
#endif /*--- #if defined(_transputer) ---*/
        B3_NCCIFree (ncci);
        CAPI_BFinitNCCI(ncci);
        return FALSE;
    }
#if defined(_transputer)
    CAP_PLCIPreparedNCCI(plci) = NULL;
#endif /*--- #if defined(_transputer) ---*/

    memset (pB3RxApplDataArray, 0, sizeof(pB3RxApplDataArray));
    WindowSize = min (8 , (int)CA_WINDOWSIZE((unsigned)cmsg->ApplId));

    for (i = 0; i < WindowSize; i++) {
        pB3RxApplDataArray[i] =
            CA_MAP_NEW_DATA_B3_IND(cmsg->ApplId, CONNECT_B3_IND_NCCI(cmsg),i);
    }

    if (!BDATA_InitNCCI (ncci,
                         CA_BLOCKSIZE(cmsg->ApplId),
                         WindowSize,
                         pB3RxApplDataArray)) {
        B3_NCCIFree (ncci);
        CAPI_BFinitNCCI(ncci);
        return FALSE;
    }

    B3_NCCISetInUse(ncci);
    CAP_NCCIState(ncci) = CAP_NCCI_STATE_1;
    CONNECT_B3_IND_NCPI(cmsg) = CAP_BGetNCPI(ncci, NULL);
    cmsg->p = ncci;
    return TRUE;
}

#if defined(T90)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectB3T90ActiveInd (_cmsg *cmsg, NCCI ncci) {

    PLCI plci;

    if (CheckNCCIStateIntern(ncci, (CAP_NCCISTATE *)VS_CONNECT_B3_T90_ACTIVE_IND)) return FALSE;

    plci = CAP_NCCIPLCI(ncci);

    CONNECT_B3_T90_ACTIVE_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, CAP_NCCIAdr(ncci));

    cmsg->NCPI = CAP_BGetNCPI(ncci, NULL);
    CAP_NCCIState(ncci) = CAP_NCCI_STATE_ACT;

    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL DataB3Req(_cmsg *cmsg, NCCI ncci) {
    BDATA   BData;

    DATA_B3_CONF_INFO(cmsg) = CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_DATA_B3_REQ);
    if (DATA_B3_CONF_INFO(cmsg)) {
        return TRUE;
    }

    if (CAP_CHECKFLAGS(cmsg->Flags))
        cmsg->Info = INF_FlagsNotSupported;

    /* Absicherung f¸r Ebene1-Buffer: die E1-Buffer (in Stack und Anlagen)  */
    /* sind auf max. 4k (+ X.75-Header/HDLC-Framing) ausgelegt. Grˆﬂere     */
    /* Datenblˆcke m¸ssen hier abgelehnt werden.                            */
    if (cmsg->DataLength > 4096) {
        cmsg->Info = ERR_DataLengthNotSupported;
        return TRUE;
    }

#   if defined (T1)
    BData = BDATA_AllocTxEnqueue (ncci,
        (PBYTE) cmsg->Data,
        cmsg->DataLength,
        cmsg->DataHandle,
        cmsg->Flags,
        cmsg->Messagenumber,
        CAP_NCCIBCH(ncci)
    );
#   else
    BData = BDATA_AllocTx (ncci,
#		if !defined C_PLATFORM_64
        (PBYTE) cmsg->Data,
#		else
        (PBYTE) cmsg->Data64,
#		endif
        cmsg->DataLength,
        cmsg->DataHandle,
        cmsg->Flags,
        cmsg->Messagenumber
    );
    assert (BData != 0);
    B3_Enqueue32 (NL_DATA_REQ, BData, 0, CAP_NCCIBCH(ncci));
#   endif
    return CAP_ERROR(cmsg->Info) != 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL DisconnectB3Req(_cmsg *cmsg, NCCI ncci) {
    DISCONNECT_B3_CONF_INFO(cmsg) = CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_DISCONNECT_B3_REQ);
    if (DISCONNECT_B3_CONF_INFO(cmsg) == 0) {
        DISCONNECT_B3_CONF_INFO(cmsg) = CAP_BSendMessageWithNCPI(ncci, cmsg->NCPI, NL_RELEASE_REQ);
        if (!CAP_ERROR(DISCONNECT_B3_CONF_INFO(cmsg)))
            CAP_NCCIState(ncci) = CAP_NCCI_STATE_4;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL     DisconnectB3Ind (_cmsg *cmsg, NCCI ncci, _cword ReasonB3) {
    PLCI        plci = CAP_NCCIPLCI(ncci);

    if (CheckNCCIStateIntern(ncci, (CAP_NCCISTATE *)VS_DISCONNECT_B3_IND)) return FALSE;

    DISCONNECT_B3_IND_HEADER(cmsg,CAP_PLCIApplId (plci),0,CAP_NCCIAdr(ncci));

    cmsg->Reason_B3 = ReasonB3;
    cmsg->NCPI = CAP_BGetNCPI (ncci, &cmsg->Reason_B3);
    if (cmsg->Reason_B3) cmsg->Reason_B3 |= 0x3300;

    CAP_NCCIState(ncci) = CAP_NCCI_STATE_5;

    if (CAP_PLCIDiscPending(plci)) {
        CAPI_DEnqueue32 (
            NL_RELEASE_IND,
            plci,
            QUEUE_Ptr2Param(CAP_PLCIDiscPending(plci)),
            CAP_PLCIDChan(plci)
        );
        CAP_PLCIDiscPending(plci) = NULL;
    }
#if defined (HOLD)
    if (CAP_PLCIHoldPending(plci)) {
        CAPI_DEnqueue32 (
            HOLD_IND,
            plci,
            ((signed)CAP_PLCIHoldPending(plci) != -1) ? CAP_PLCIHoldPending(plci) : 0,
            CAP_PLCIDChan(plci)
        );
        CAP_PLCIHoldPending(plci) = 0;
    }
#endif
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ResetB3Req(_cmsg *cmsg, NCCI ncci) {
    RESET_B3_CONF_INFO(cmsg) = CheckNCCIState(cmsg, (CAP_NCCISTATE *)VS_RESET_B3_REQ);
    if (RESET_B3_CONF_INFO(cmsg) == 0) {
        switch (CAP_PLCIProtocol(CAP_NCCIPLCI(ncci))->B2Proto) {
            case CAP20_B2_X75:
            case CAP20_B2_Nul:
            case CAP20_B2_NulIgnoreErrors:
#           if defined(V120)
            case CAP20_B2_V120_ASYNC:
            case CAP20_B2_V120_TRANSP:
#           endif
                RESET_B3_CONF_INFO(cmsg) =
                    CAP_BSendMessageWithNCPI(ncci, cmsg->NCPI, NL_RESET_REQ);
                break;
            default:
                RESET_B3_CONF_INFO(cmsg) = ERR_ResetProcedureNotSupported;
                break;
        }
        if (!CAP_ERROR(RESET_B3_CONF_INFO(cmsg))) {
               CAP_NCCIState(ncci) = CAP_NCCI_STATE_3;
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ResetB3Ind (_cmsg *cmsg, NCCI ncci) {
    PLCI plci = CAP_NCCIPLCI(ncci);

    RESET_B3_IND_HEADER(cmsg,CAP_PLCIApplId (plci),0,CAP_NCCIAdr(ncci));

    cmsg->NCPI = CAP_BGetNCPI (ncci, NULL);
    if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_3)
        CAP_NCCIState(ncci) = CAP_NCCI_STATE_ACT;
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(DTMF) || defined(PCMROUTER_DTMF)
static BOOL DTMFInd (_cmsg *cmsg, PLCI plci, USHORT Param) {
    static      CAP_PLCISTATE  ValidState[] = {CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0};
    static      BYTE           Indication[2]; /*----- return value ! -----*/

    if (CAP_DCheckPLCI(plci, (CAP_PLCISTATE *)ValidState, CAP_PLCIApplId(plci)))
        return FALSE;

    Indication[0] = 1;
    Indication[1] = (BYTE) Param;

    FACILITY_IND_HEADER(cmsg,CAP_PLCIApplId (plci),0,CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 1;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = (_cstruct) Indication;
    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void NCCI_Init (NCCI n, PLCI p, _cword ApplId, BCHAN b) {

    CAP_NCCIAdr(n) = ((_cdword)(_cword)(n+1)<<16) | CAP_PLCIAdr(p);
    CAP_NCCIState(n) = CAP_NCCI_STATE_0;
    CAP_NCCIBCH(n) = b;
    CAP_NCCIPLCI(n) = p;
    CAP_NCCIApplId(n) = ApplId;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CAPI_BFinitNCCI (NCCI n) {
    CAP_NCCIAdr(n) = 0;
    CAP_NCCIState(n) = CAP_NCCI_STATE_0;
    CAP_NCCIBCH(n) = UNDEF_BCHAN;
    CAP_NCCIPLCI(n) = NO_PLCI;
    CAP_NCCIApplId(n) = 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword CheckNCCIState(_cmsg *cmsg, CAP_NCCISTATE *state) {
    static  CAP_PLCISTATE  ValidState[] = {CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_5, CAP_PLCI_STATE_6, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0};
    if (CAP_DCheckPLCI (CAP_GetPLCIFromCmsg(cmsg), (CAP_PLCISTATE *)ValidState, cmsg->ApplId )) {
        return ERR_IllegalNCCI;
    }
    return CheckNCCIStateIntern (CAP_GetNCCIFromCmsg(cmsg), (CAP_NCCISTATE *)state);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void DoDisconnectB3Resp(NCCI ncci) {
    B3_NCCIFree(ncci);
    CAPI_BFinitNCCI(ncci);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CAP_BDoDisconnectB3Resp(NCCI ncci) {
    CA_MAP_FREE_NCCI (CAP_NCCIApplId(ncci), CAP_NCCIAdr(ncci));
    B3_Enqueue32 (NL_CR_FREE_REQ, ncci, 0, CAP_NCCIBCH(ncci));
    CAP_NCCIState(ncci) = CAP_NCCI_STATE_IN_RELEASE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cword CheckNCCIStateIntern(NCCI ncci, CAP_NCCISTATE *state) {
    if ((unsigned)ncci >= (unsigned)CAP_MAX_NCCI) return ERR_IllegalNCCI;
    do {
        if (CAP_NCCIState(ncci) == *state) {
            return 0;
        }
        state++;
    } while (*state != CAP_NCCI_STATE_0);
    if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_0) return ERR_IllegalNCCI;
    return ERR_MessageNotSupportedInCurrentState;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL CAPI_BActiv(PLCI plci) {
    NCCI ncci;

    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++) {
        if (
            (CAP_NCCIState(ncci) != CAP_NCCI_STATE_0) &&
            (CAP_NCCIState(ncci) != CAP_NCCI_STATE_5) &&
            (CAP_NCCIState(ncci) != CAP_NCCI_STATE_IN_RELEASE) &&
            (CAP_NCCIPLCI(ncci) == plci)
           )
            return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword CAP_BSendMessageWithNCPI(NCCI ncci, _cstruct ncpi, USHORT func)
{
#   if defined (FAX)
    _cap20_B3_NCPI_T30 T30_ncpi;
#   endif
    _cword  ret;
    BCHAN   BChan;

    BChan = CAP_NCCIBCH(ncci);
    ret = INF_NoError;

    switch (CAP_PLCIProtocol(CAP_NCCIPLCI(ncci))->B3Proto) {
#   if defined(X25)
    case CAP20_B3_AVMFRITZSERVER:
    case CAP20_B3_X25:
    case CAP20_B3_X25DCE:
        if (ncpi && ncpi[0]) {
            ret = (_cword)X25_SetNcpi(BChan, ncci, ncpi, func);
        }
        break;
#   endif
#   if defined(PPPoEther)
    case CAP20_B3_PPPOE :
        ret = (_cword) B3_PPPoESetNcpi(BChan, ncpi, func);
        break;
#   endif /* defined(PPPoEther) */
#   if defined (FAX)
    /*----- fÅr aktiven Aufbau (ESTABLISH_REQ):  -----*/
    /*----- B3_T30SetNCPI dient zum 'loslaufen' und mu· deswegen -----*/
    /*----- immer aufgerufen werden -----*/
    case CAP20_B3_T30:
        if (ncpi && ncpi[0]) ret = INF_NCPINotSupported;
        if (func == NL_ESTABLISH_REQ) {
            memset (&T30_ncpi, 0, sizeof(T30_ncpi));
            (void)FAX_SetNCPI(BChan, &T30_ncpi);
        }
        break;
    case CAP20_B3_T30Ext:
        if (func == NL_ESTABLISH_REQ) {
            memset (&T30_ncpi, 0, sizeof(T30_ncpi));
            if (ncpi) {
                unsigned len = ncpi[0];
                if (len == 0xff) {
                    len = EXTRACT_WORD(ncpi+1);
                    ncpi += 2;
                }
                if (len >= 2) T30_ncpi.T30_Rate = (unsigned)EXTRACT_WORD(ncpi+1);
                if (len >= 4) T30_ncpi.T30_Resolution = (unsigned)EXTRACT_WORD(ncpi+3);
                if (len >= 6) T30_ncpi.T30_Format = (unsigned)EXTRACT_WORD(ncpi+5);
                if (len >= 8) T30_ncpi.T30_Pages = (unsigned)EXTRACT_WORD(ncpi+7);
                if (len >= 9) memcpy(&T30_ncpi.T30_ReceiveID,
                                          ncpi+9,
                                          min(len-9, sizeof(T30_ncpi.T30_ReceiveID))
                                         );
            }
            ret = (_cword) FAX_SetNCPI(BChan, &T30_ncpi);
            break;
        }
        /*----- kein break, weiter mit default -----*/
#   endif
    default:
        if (ncpi && ncpi[0]) ret = INF_NCPINotSupported;
    }

    if (!CAP_ERROR(ret))
        B3_Enqueue32 (func, ncci, 0, BChan);
    return ret;
}

/*---------------------------------------------------------------------------*\
 *
\*---------------------------------------------------------------------------*/
unsigned int CAP_IgnoreDataCrc
     (unsigned char *MessageBuffer)
{
    NCCI    Ncci;
    PLCI    Plci;

    Plci = (PLCI) (((EXTRACT_DWORD(&MessageBuffer[8]) >> 8) & 0xff) - 1);
    if (((unsigned int) Plci) >= (unsigned int) D3_MAX_PLCI) {
        return TRUE;
    }

    Ncci = (NCCI) ((EXTRACT_DWORD(&MessageBuffer[8]) >> 16) - 1);
    /* Falscher State --> Ignore Crc */
    if ( CheckNCCIStateIntern
         ( Ncci,
           (CAP_NCCISTATE *)
           ((MessageBuffer[5] == CAPI_IND) ? VS_DATA_B3_IND : VS_DATA_B3_REQ)
         )
       )
    {
       return TRUE;
    }

    /* FÅr alle E1-HDLC-Verbindungen den CRC testen */
    if (CAP_PLCIProtocol(CAP_NCCIPLCI(Ncci))->B1Proto == CAP20_B1_HDLC64) {
        /* Wenn aber Ebene 2 und 3 Transparent, dann nicht testen. */
        /* Annahme: TCP/IP und Die testet selber ! */
        if ( (CAP_PLCIProtocol(CAP_NCCIPLCI(Ncci))->B2Proto != CAP20_B2_Nul)
             || (CAP_PLCIProtocol(CAP_NCCIPLCI(Ncci))->B3Proto != CAP20_B3_Nul)
           ) {
           return FALSE;
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * alloziierte Resourcen werden spaeter mit CAP_BClearNCPI freigegeben
\*---------------------------------------------------------------------------*/
static _cstruct CAP_BGetNCPI(NCCI ncci, _cword *ReasonB3) {

    switch (CAP_PLCIProtocol(CAP_NCCIPLCI(ncci))->B3Proto) {
#   if defined(X25)
    case CAP20_B3_AVMFRITZSERVER:
    case CAP20_B3_X25:
    case CAP20_B3_X25DCE:
        return X25Rm_GetLastRemoteNcpi (CAP_NCCIBCH(ncci), ncci, FALSE);
#   endif
#   if defined (FAX)
    case CAP20_B3_T30:
    case CAP20_B3_T30Ext:
    {
        BYTE                *ncpi;
        _cap20_B3_NCPI_T30  _ncpi;
        if (ReasonB3) {
                *ReasonB3 = (_cword)FAX_GetNCPI(CAP_NCCIBCH(ncci), &_ncpi, TRUE);
        }
        else {
                (void)FAX_GetNCPI(CAP_NCCIBCH(ncci), &_ncpi, FALSE);
        }
        ncpi = (BYTE *)CA_MALLOC (1 + 8 + 1 + _ncpi.T30_ReceiveID[0]);
        if (ncpi == NULL) break;
        SET_WORD (&ncpi[1], (_cword) _ncpi.T30_Rate);
        SET_WORD (&ncpi[3], (_cword) _ncpi.T30_Resolution);
        SET_WORD (&ncpi[5], (_cword) _ncpi.T30_Format);
        SET_WORD (&ncpi[7], (_cword) _ncpi.T30_Pages);
        memcpy (&ncpi[9], _ncpi.T30_ReceiveID, _ncpi.T30_ReceiveID[0]+1);
        ncpi[0] = (BYTE) (8 + 1 + _ncpi.T30_ReceiveID[0]);
        return (_cstruct) ncpi;
    }
#   endif
#if defined(PCMROUTER_FAX)
    case CAP20_B3_T30:
    case CAP20_B3_T30Ext:
    {
        BYTE *ncpi = NULL;
        /*--- Errorcode der Codecs zu ermitteln---*/
        if(ReasonB3) *ReasonB3 = BLK_GetCodecErrorCode(CAP_NCCIBCH(ncci), &ncpi);
        if (ncpi == NULL) break;
        return (_cstruct) ncpi;
    }
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
#   if defined (MODEM)
    case CAP20_B3_MODEM:
    {
        _cword                _ReasonB3;
        BYTE                  *ncpi;
        _cap20_B3_NCPI_Modem  _ncpi;
        if (!ReasonB3) ReasonB3 = &_ReasonB3;
        if (ReasonB3) {
                *ReasonB3 = (_cword)MODEM_GetNCPI(CAP_NCCIBCH(ncci), &_ncpi, TRUE);
        }
        else {
                (void)MODEM_GetNCPI(CAP_NCCIBCH(ncci), &_ncpi, FALSE);
        }
        ncpi = (BYTE *)CA_MALLOC (1 + 2 + 2);
        if (ncpi == NULL) break;
        SET_WORD (&ncpi[1], (_cword) _ncpi.Modem_Rate);
        SET_WORD (&ncpi[3], (_cword) _ncpi.Modem_Protocol);
        ncpi[0] = 4;
        return (_cstruct) ncpi;
    }
#   endif
#   if defined(PPPoEther)
    case CAP20_B3_PPPOE:
        return B3_PPPoEGetLastRemoteNcpi(CAP_NCCIBCH(ncci), FALSE);
#   endif /* defined(PPPoEther) */
    default:
        break;
    }
    return (_cstruct) "";
}

/*---------------------------------------------------------------------------*\
 * von CAP_BGetNCPI alloziierte Resourcen
\*---------------------------------------------------------------------------*/
static void CAP_BClearNCPI (NCCI ncci, _cstruct ncpi __attribute__((unused))) {
    PLCI plci = CAP_NCCIPLCI(ncci);
    switch (CAP_PLCIProtocol(plci)->B3Proto) {
#   if defined(X25)
    case CAP20_B3_AVMFRITZSERVER:
    case CAP20_B3_X25:
    case CAP20_B3_X25DCE:
        X25Rm_GetLastRemoteNcpi(CAP_NCCIBCH(ncci), ncci, TRUE);
        return;
#   endif
#   if defined (FAX)
    case CAP20_B3_T30:
    case CAP20_B3_T30Ext:
        if (ncpi) CA_FREE (ncpi);
        return;
#   endif
#   if defined (MODEM)
    case CAP20_B3_MODEM:
        if (ncpi) CA_FREE (ncpi);
        return;
#   endif
#   if defined(PPPoEther)
    case CAP20_B3_PPPOE:
        B3_PPPoEGetLastRemoteNcpi(CAP_NCCIBCH(ncci), TRUE);
        break;
#   endif /* defined(PPPoEther) */
    default:
        break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CAP_BDeactivateBChan (BCHAN BCh) {
    NCCI ncci;
    B3_Enqueue32 (DL_DEAKT_REQ, 0, 0, BCh);
    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++) {
        if (CAP_NCCIBCH(ncci) != BCh) continue;
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_0) continue;
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_5) continue;
        if (CAP_NCCIState(ncci) == CAP_NCCI_STATE_IN_RELEASE) continue;
        CAP_NCCIState(ncci) = CAP_NCCI_STATE_IN_DEAKT;
    }
}

#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *CAPI_GetProfilePointer[D_MAXCHANNEL] = {
#if D_MAXCHANNEL == 4
    NULL, NULL, NULL,
#endif
    NULL
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void CAPI_GetProfileResetAllRessourcen(void) {
#   if defined(DYN_MEM)
    unsigned int Controller;
    for(Controller = 0 ; Controller < D_MAXCHANNEL ; Controller++) {
        if (CAPI_GetProfilePointer[Controller] != NULL) {
            CA_FREE(CAPI_GetProfilePointer[Controller]);
            CAPI_GetProfilePointer[Controller] = NULL;
        }
    }
#   endif
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__)) */

/*---------------------------------------------------------------------------*\
 * fuege 16KHz fuer SLICs hinzu
\*---------------------------------------------------------------------------*/
#if defined(PCMROUTER_FAX) || defined(PCMROUTER_CODEC) || defined(PCMROUTER_WIDEBAND)
void CAPI_Add_GlobalOption(unsigned long Protokoll) {
    int Interface;
    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {
        _cdword *i32 = (_cdword *)CAPI_GetProfile(Interface);
        i32[1] |= ((_cdword)1 << Protokoll );
    }
}
#endif/*--- #if defined(PCMROUTER_FAX) || defined(PCMROUTER_CODEC) || defined(PCMROUTER_WIDEBAND) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BYTE *CAPI_GetProfile(unsigned int Controller) {
#   if !defined(DYN_MEM)
    static BYTE buffer[D_MAXCHANNEL][64];
#   endif

    _cdword *i32;
    int16   *i16;
    BYTE    *b;
#   if defined(ATM)
    BYTE    DslController;
#   endif /* defined(ATM) */

    if (CAPI_GetProfilePointer[Controller] == NULL) {
#   if !defined(DYN_MEM)
        CAPI_GetProfilePointer[Controller] = buffer[Controller];
#   else
        CAPI_GetProfilePointer[Controller] = (BYTE *) CA_MALLOC(64);
        if (!CAPI_GetProfilePointer[Controller]) return (BYTE *)"\0";
#   endif
    }
    memset (CAPI_GetProfilePointer[Controller], 0, 64);

    i32 = (_cdword *)CAPI_GetProfilePointer[Controller];

    i16 = (int16 *) &i32[0];
    /*----- number of controllers/b channels -----*/
    i16[0] = 1;
    /*----- number of b channels -----*/
#   if defined(ATM)
    DslController = (*GET_PATCH_VALUE(Controller, PATCH_DSLCONTROLLER_INDEX));
    if (Controller == DslController)
    {
        /* Dsl-Controller nur ein BCHAN */
        i16[1] = 1;
    }
    else
#   endif /* defined(ATM) */
    {
#       if !defined(MOBILE)
#		if defined(SIP_D_CHANNEL) 
		if (Controller == SIP_D_CHANNEL) {
#			if (ADD_SIP_BCHANNEL == 0) && (defined (NT_D_CHANNEL) || (VIRTUAL_SIP_BCHANNEL == (2 * D_MAX_CHANs))) && defined(POTS_D_CHANNEL)/* 3*SIP */
            SET_WORD(i16 + 1, VIRTUAL_SIP_BCHANNEL - 1);
#			else
            SET_WORD(i16 + 1, VIRTUAL_SIP_BCHANNEL);
#			endif
		} else
#		endif
#		if defined(POTS_D_CHANNEL) 
		if (Controller == POTS_D_CHANNEL) {
            SET_WORD(i16 + 1, 1);
		} else
#		endif
        SET_WORD(i16 + 1, D_MAX_CHANs); /*--- B_MAXCHANNEL / D_MAXCHANNEL geht nicht mehr! SVENT! ---*/
#       else
        SET_WORD(i16 + 1, 1);
#       endif /* if !defined(MOBILE) */
    }

#   if defined(ATM)
    if (Controller == DslController)
    {
        SET_DWORD(i32 + 1, 1);
    }
    else
#   endif /* defined(ATM) */
    {
        /*----- Global Options: internal controller -----*/
        SET_DWORD(i32 + 1, 
                 0x01
#       if defined(DTMF) || defined(PCMROUTER_DTMF)
               | 0x08
#       endif
#       if defined (SUPPL_SERVICES)
               | 0x10
#       endif
               | 0x20   /*----- BChannel Alloc -----*/
               );
    }


#   if defined(ATM)
    if (Controller == DslController)
    {
        SET_DWORD(i32 + 2, ((_cdword)1 << CAP20_B1_ATM          ));
    }
    else
#   endif /* defined(ATM) */
    {
        SET_DWORD(i32 + 2, 0
            /*----- B1 protocol support  -----*/
        |   ((_cdword)1 << CAP20_B1_HDLC64       )
#           if !defined(MOBILE)
        |   ((_cdword)1 << CAP20_B1_Bit64        )
#           endif
#           if !defined(VCOMM1) && (!defined(FRITZX) || defined(V110))
        |   ((_cdword)1 << CAP20_B1_V110         )
#           endif
        |   ((_cdword)1 << CAP20_B1_V110sync     )
#           if defined (FAX)
        |   ((_cdword)1 << CAP20_B1_T30          )
#           endif
#           if defined (NOT_YET_IMPLEMENTED)
        |   ((_cdword)1 << CAP20_B1_HDLC64Inv    )
        |   ((_cdword)1 << CAP20_B1_Bit56        )
#           endif
#           if defined(B2V42LAPM)
        |   ((_cdword)1 << CAP20_B1_V42LAPM      )
#           endif /* defined(B2V42LAPM) */
#           if defined (MODEM)
        |   ((_cdword)1 << CAP20_B1_MODEM        )
#           endif
#if defined(LINEAR_SUPPORT)
        |   ((_cdword)1 << CAP20_B1_Bit64Linear  )
#endif/*--- #if defined(LINEAR_SUPPORT) ---*/
#           if defined(MOBILE)
        |   ((_cdword)1 << CAP20_B1_RLP_SYNC     )
#           endif
#           if defined(GSM) || defined(M3)
        |   ((_cdword)1 << CAP20_B1_ISO3309      )
#           endif
#           if defined (BCHAN_EXTERNAL)
        |   ((_cdword)1 << CAP20_B1_EXTERNAL     )
#           endif
#if defined(PCMROUTER_WIDEBAND) /*--- 7170 und UR8 ---*/
        |   ((BLK_Support_B1Protocol(CAP20_B1_Bit64Linear16KHZ )) ?  ((_cdword)1 << CAP20_B1_Bit64Linear16KHZ ) : 0)
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_CODEC) /*--- 7170 und UR8 ---*/
        |   ((BLK_Support_B1Protocol(CAP20_B1_CAPICODEC)) ?  ((_cdword)1 << CAP20_B1_CAPICODEC) : 0)
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
#if defined(PCMROUTER_WIDEBAND) /*--- 7170 und UR8 ---*/
        |   ((BLK_Support_B1Protocol(CAP20_B1_CAPICODEC16KHZ)) ? ((_cdword)1 << CAP20_B1_CAPICODEC16KHZ) : 0)
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_FAX) /*--- 7170 und UR8 ---*/
        |   ((BLK_Support_B1Protocol(CAP20_B1_T30)) ?  ((_cdword)1 << CAP20_B1_T30) : 0)
#if defined(FAX)
#error FAX-Handling in PCM-Router
#endif/*--- #if #defined(FAX) ---*/
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
        );
    }

#   if defined(ATM)
    if (Controller == DslController)
    {
        SET_DWORD(i32 + 3, 0
        |   ((_cdword)1 << CAP20_B2_Nul              )
#           if defined(PPPoEther)
        |   ((_cdword)1 << CAP20_B2_PPPOE            )
#           endif
        );
    }
    else
#   endif /* defined(ATM) */
    {
        SET_DWORD(i32 + 3, 0
            /*----- B2 protocol support  -----*/
        |   ((_cdword)1 << CAP20_B2_X75              )
        |   ((_cdword)1 << CAP20_B2_Nul              )
#           if defined (NOT_YET_IMPLEMENTED)
        |   ((_cdword)1 << CAP20_B2_SDLC             )
#           endif
#           if defined (X31)
        |   ((_cdword)1 << CAP20_B2_LAPD             )
#           endif
#           if defined (FAX)
        |   ((_cdword)1 << CAP20_B2_T30              )
#           endif
#           if defined(DTRANSP_OVER_B)
        |   ((_cdword)1 << CAP20_B2_DTranspOverB     )
#           endif /* defined(DTRANSP_OVER_B) */
#           if defined (NOT_YET_IMPLEMENTED)
        |   ((_cdword)1 << CAP20_B2_PPP              )
        |   ((_cdword)1 << CAP20_B2_NulIgnoreErrors  )
#           endif
#           if defined (COMPRESSION)
        |   ((_cdword)1 << CAP20_B2_V42              )
#           endif
#           if defined(B2V42LAPM)
        |   ((_cdword)1 << CAP20_B2_V42LAPM          )
#           endif /* defined(B2V42LAPM) */
#           if defined(V120)
        |   ((_cdword)1 << CAP20_B2_V120_ASYNC       )
#           if defined (NOT_YET_IMPLEMENTED)
        |   ((_cdword)1 << CAP20_B2_V120_ASYNC_V42   )
#           endif
        |   ((_cdword)1 << CAP20_B2_V120_TRANSP      )
#           endif
#if defined(PCMROUTER_FAX) /*--- 7170 und UR8 ---*/
        |   ((BLK_Support_B2Protocol(CAP20_B2_T30)) ?  ((_cdword)1 << CAP20_B2_T30) : 0)
#if defined(FAX)
#error FAX-Handling in PCM-Router
#endif/*--- #if #defined(FAX) ---*/
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
        );
    }

#   if defined(ATM)
    if (Controller == DslController)
    {
        SET_DWORD(i32 + 4, 0
            /*----- B3 protocol support  -----*/
        |   ((_cdword)1 << CAP20_B3_Nul              )
#           if defined(PPPoEther)
        |   ((_cdword)1 << CAP20_B3_PPPOE            )
#           endif
        );
    }
    else
#   endif /* defined(ATM) */
    {
        SET_DWORD(i32 + 4, 0
            /*----- B3 protocol support  -----*/
        |   ((_cdword)1 << CAP20_B3_Nul              )
#           if defined (T90)
        |   ((_cdword)1 << CAP20_B3_T90              )
#           endif
#           if defined (X25)
        |   ((_cdword)1 << CAP20_B3_X25              )
        |   ((_cdword)1 << CAP20_B3_X25DCE           )
        |   ((_cdword)1 << CAP20_B3_AVMFRITZSERVER   )
#           endif
#           if defined (FAX)
        |   ((_cdword)1 << CAP20_B3_T30              )
        |   ((_cdword)1 << CAP20_B3_T30Ext           )
#           endif
#           if defined (MODEM) || defined(PCMROUTER_CLEARCHANNEL)
        |   ((_cdword)1 << CAP20_B3_MODEM            )
#           endif
#if defined(PCMROUTER_FAX) /*--- 7170 und UR8 ---*/
        |  ((BLK_Support_B3Protocol(CAP20_B3_T30)) ?  ((_cdword)1 << CAP20_B3_T30) : 0)
        |  ((BLK_Support_B3Protocol(CAP20_B3_T30Ext)) ?  ((_cdword)1 << CAP20_B3_T30Ext) : 0)
#if defined(FAX)
#error FAX-Handling in PCM-Router
#endif/*--- #if #defined(FAX) ---*/
#endif/*--- #if defined(PCMROUTER_FAX) ---*/
        );
    }

    b = CAPI_GetProfilePointer[Controller] + 44;
    /*----- Manufacturer specific data -----*/
    *b++ = 1;
    SET_WORD (b, 0);        /*----- spaeter: KartenVersion... -----*/
#   if defined(TR6)
    SET_WORD (b+2, 0x80);   /* aber: PROTOCOL == 6 */
#   elif defined(MOBILE) || defined(AT_C)
    SET_WORD (b+2, 0x40);   /* aber: PROTOCOL == 7 */
#   else
#	if defined(SIP_D_CHANNEL) 
	if (Controller == SIP_D_CHANNEL) {
    	SET_WORD (b+2, (int16)0x8000);
	} else
#	endif
#	if defined(POTS_D_CHANNEL) 
	if (Controller == POTS_D_CHANNEL) {
    	SET_WORD (b+2, (int16)0x4000);
	} else
#	endif
#	if defined(NT_D_CHANNEL) 
	if ((Controller >= NT_D_CHANNEL) && (Controller <= NT_D_CHANNEL_MAX)) {
    	SET_WORD (b+2, (int16)0x2000);
	} else
#	endif
    	SET_WORD (b+2, (int16)(1 << *PROTOCOL[Controller]));
#   endif

    switch (FV2[Controller]) {
        case 0:
            if (P2P[Controller])
                b[4] = 0x01;
            else
                b[4] = 0x02;
            break;
        case 1:
            b[4] = 0x04;
            break;
        case 2:
            b[4] = 0x08;
            break;
    }
#if defined(PCMROUTER_CODEC)
    SET_DWORD (b + 5,  BLK_Support_InternalCODECS(CAP20_B1_CAPICODEC));
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
    return CAPI_GetProfilePointer[Controller];
}
