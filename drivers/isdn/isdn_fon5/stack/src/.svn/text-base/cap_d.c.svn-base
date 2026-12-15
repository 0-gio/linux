/*---------------------------------------------------------------------------*\
 * $Id: cap_d.c 1.233 2006/10/16 17:01:28Z strevisany Exp $

 * $Log: cap_d.c $
 * Revision 1.233  2006/10/16 17:01:28Z  strevisany
 * - Sourceabgleich
 * Revision 1.232  2006/07/25 13:37:03Z  strevisany
 * Revision 1.231  2006/07/21 16:15:38Z  strevisany
 * Revision 1.230  2006/07/20 10:40:38Z  strevisany
 * Revision 1.229  2006/07/20 07:51:24Z  strevisany
 * - GetBchannelinfo fuer POTS und SIP korrigiert
 * Revision 1.228  2006/07/18 10:36:57Z  strevisany
 * - Bugfix: DTMF-Pause richtig setzen
 * Revision 1.227  2006/07/12 07:10:39Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.226  2006/05/30 10:10:19Z  strevisany
 * - DTMF-Filter bei FBoxen an/aus mit Funktion 0x8000/0x8001
 * Revision 1.225  2006/03/29 13:04:51Z  strevisany
 * - Notify-IE's hoch reichen
 * Revision 1.224  2006/03/21 12:29:33Z  strevisany
 * Revision 1.223  2006/03/20 10:00:39Z  strevisany
 * - CD-Request aendert nicht CAPI-State
 * Revision 1.222  2006/03/15 10:27:48Z  strevisany
 * Revision 1.221  2006/02/24 12:19:38Z  strevisany
 * - Bugfix f¸r TrojaLog
 * Revision 1.220  2006/02/16 18:00:12Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.219  2006/01/30 17:55:30Z  strevisany
 * - Bei F!Box keine Voipd-Connections und/oder interne S0 Connections mit loggen
 * Revision 1.218  2006/01/30 16:20:04Z  strevisany
 * - Calllog wenn Troja aktiviert
 * Revision 1.217  2006/01/26 14:46:05Z  strevisany
 * Revision 1.216  2006/01/20 10:10:27Z  strevisany
 * - D3 Type 'CONNECT' auch an Anwendung melden, wegen UUS2/UUS3 Unterscheidung
 * Revision 1.215  2006/01/16 13:21:35Z  strevisany
 * Revision 1.214  2005/11/01 14:37:09Z  strevisany
 * - MWI-Typen richtig
 * Revision 1.213  2005/09/06 13:57:19Z  strevisany
 * - Traja betrachtet nicht mehr Controllerbeogenen INFO_Request bis auf Keypad und Facilitydata
 * Revision 1.212  2005/08/25 08:43:20Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.211  2005/08/19 07:32:50Z  strevisany
 * Revision 1.210  2005/08/09 13:30:00Z  strevisany
 * Revision 1.209  2005/08/09 12:08:27Z  strevisany
 * Revision 1.208  2005/08/04 20:24:47Z  strevisany
 * Revision 1.207  2005/08/03 16:50:39Z  strevisany
 * - MCID Ind auch noch, wenn Anwendung Disconnect_Req gesendet hat
 * Revision 1.206  2005/07/28 12:36:07Z  strevisany
 * Revision 1.205  2005/07/19 11:27:23Z  strevisany
 * - Keypad immer mit info Ind hochreichen
 * Revision 1.204  2005/06/27 12:15:11Z  strevisany
 * - Display-IE bei Connect_ind im Facillity hochreichen
 * Revision 1.203  2005/06/24 10:10:18Z  strevisany
 * Revision 1.202  2005/06/07 15:26:40Z  strevisany
 * - Active PLCI hochreichen bei NT-Controller
 * Revision 1.201  2005/05/30 13:25:57Z  strevisany
 * Revision 1.200  2005/05/25 08:54:07Z  strevisany
 * Revision 1.199  2005/05/19 05:39:19Z  strevisany
 * - DTMF's bei SIP min 80ms ton/pause
 * Revision 1.198  2005/05/11 13:23:24Z  JGlagau
 * - JGlagau: warning entfernt: unsigned/signed mismatch
 * Revision 1.197  2005/05/03 10:56:03Z  strevisany
 * - Additional Parameters auch beim Conect_Response-Reject an D3
 * Revision 1.196  2005/03/16 12:05:17Z  strevisany
 * Revision 1.195  2005/03/03 10:56:38Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.194  2005/03/02 14:13:51Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.193  2005/03/02 13:49:51Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.192  2005/02/23 14:46:28Z  strevisany
 * - Zugrif.h berichtigt
 * Revision 1.191  2005/02/18 12:05:50Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.190  2005/02/14 11:01:27Z  strevisany
 * Revision 1.189  2005/02/14 10:47:11Z  MPlein
 * -MP: NT_D_CHANNEL -IFdef
 * Revision 1.188  2005/02/14 09:50:41Z  MPlein
 * -MP: Linkfehler doppelte Definition mit NT-MODE
 * Revision 1.187  2005/02/10 13:09:14Z  MPlein
 * Warnings
 * Revision 1.186  2005/02/09 14:21:55Z  MPlein
 * -KL/MP: Messages und Info-Elemente nach Etsi benannt
 * Revision 1.185  2005/02/03 14:06:24Z  klinde
 * - KL: Facilities auf dem richtigen Controller nach oben melden
 * Revision 1.184  2005/02/02 09:52:51Z  strevisany
 * - HOLD_IND nur bei Fehler == 0 verzoegern
 * Revision 1.183  2005/01/31 13:21:34Z  strevisany
 * - Quickhack: Schleife ¸ber alle Controller bei Suppl.Services, bis Controllerinfo da ist
 * Revision 1.182  2004/12/14 12:52:42Z  strevisany
 * Revision 1.181  2004/12/10 11:46:00Z  broesicke
 * ƒnderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.180  2004/12/01 14:49:40Z  strevisany
 * - ECT fuer SIP dazu
 * Revision 1.179  2004/11/18 08:12:44Z  broesicke
 * Header d3_d2l_intf.h -> d3_intf.h
 * Revision 1.178  2004/08/10 09:21:31Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.177  2004/08/06 13:49:59Z  strevisany
 * - POTS-Hanler verbessert
 * Revision 1.176  2004/07/16 07:18:21Z  strevisany
 * Revision 1.175  2004/07/14 17:52:36Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.174  2004/07/14 11:43:55Z  strevisany
 * - Bei SIP ConnectActiveResponse an D3 weiterreichen
 * Revision 1.173  2004/07/07 12:41:39Z  ugillieron
 * Revision 1.172  2004/06/17 06:54:22Z  strevisany
 * Revision 1.171  2004/06/17 06:50:58Z  strevisany
 * Revision 1.169.1.1  2004/06/02 07:55:28Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.169  2004/05/26 09:31:49Z  ugillieron
 * Revision 1.168  2004/05/26 08:13:48Z  broesicke
 * Revision 1.167  2004/05/25 11:56:48Z  broesicke
 * Revision 1.166  2004/04/27 12:38:31Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.165  2004/04/15 15:34:56Z  strevisany
 * Revision 1.164  2004/03/31 14:37:07Z  strevisany
 * Revision 1.163  2003/12/09 15:25:57Z  strevisany
 * Revision 1.162  2003/12/08 12:11:08Z  klinde
 * Fix: HOLD_IND wird verzˆgert bis B-Kanal abgebaut ist
 * Revision 1.161  2003/08/06 09:28:02Z  NPansch
 * - NP/ST: Warnings beseitigt
 * Revision 1.160  2003/07/02 05:53:54Z  strevisany
 * Revision 1.159  2003/06/12 13:50:52Z  strevisany
 * - ST: Assert bei BChan external beseitigt
 * Revision 1.158  2003/05/26 12:07:13Z  strevisany
 * - ST: ChannelIdetification auch bei T1 richtig kopieren
 * Revision 1.157  2003/05/20 11:41:04Z  strevisany
 * Revision 1.156  2003/05/20 11:21:56Z  hjortmann
 * - ST: ResumeReq unf F!X: kein ÷ffnen des BKanals
 * Revision 1.155  2003/04/03 13:53:53Z  NPansch
 * - NP: Bugfix Operator-Priorit‰t; warnings beseitigt
 * Revision 1.154  2003/02/21 09:33:06Z  hjortmann
 * - HJO: MWI Indication: gen¸gend Bytes alloziieren
 * Revision 1.153  2002/12/16 12:37:53Z  strevisany
 * Revision 1.152  2002/12/16 11:54:50Z  strevisany
 * Revision 1.151  2002/09/10 07:00:06Z  mpommerenke
 * Revision 1.150  2002/09/06 11:47:06Z  klinde
 * - KL: TROJA incl. Overlap Sending & Call Forwarding
 * Revision 1.149  2002/07/30 12:18:11Z  strevisany
 * - Fehler bei nicht TROJA behoben / ARM Warnings raus
 * Revision 1.148  2002/06/10 12:02:52Z  klinde
 * - KL: neue TROJA Implementation
 * Revision 1.147  2002/04/23 15:37:14Z  strevisany
 * Revision 1.146  2002/02/28 10:10:07Z  klinde
 * neue Troja Implementation
 * Revision 1.145  2001/11/12 12:45:20Z  HJOrtmann
 * - HJO/SVEN: BCHAN_EXTERNAL aktiviert
 * Revision 1.144  2001/11/09 14:15:13Z  mplein
 * -MP: (im Auftrag HJO) CAP_MgtFinitPLCI(p)
 * Revision 1.143  2001/05/30 14:40:00Z  broesicke
 * Integration von m3
 * Revision 1.142  2001/02/22 15:11:15Z  klinde
 * - KL: Fix Absturz bei Supp Serv Reason != 0
 * Revision 1.141  2001/02/22 09:44:41Z  HJOrtmann
 * - ST/HJO: SendingComplete im ALERT_REQ (ohne 1TR6)
 * Revision 1.141  2001/02/06 10:58:08Z  Strevisany
 * - ST: ALERT_REQ mit SendingComplete erzeugt CallProceeding statt Alert
 * Revision 1.140  2001/01/23 12:01:22Z  HJOrtmann
 * - NP/HJO: Bugfix VCOMM2
 * Revision 1.139  2001/01/12 11:34:58Z  HJOrtmann
 * - KL: Abfrage bei Facilities
 * Revision 1.138  2001/01/04 10:48:15Z  klinde
 * - KL/ST: MWI Endlosschleife gefixt
 *          MWI Called Party Number Erweiterung
 * Revision 1.137  2000/12/13 10:19:26Z  Strevisany
 * - ST:  warning bei NO_BCHANNEL entfernt
 * Revision 1.136  2000/12/06 17:08:13Z  klinde
 * - KL: Awake abschalten geht jetzt, Bugfix
 * Revision 1.135  2000/12/01 13:15:26Z  HJOrtmann
 * - HJO: Festverbindungen selektieren den richtigen BCh
 * Revision 1.134  2000/12/01 10:26:22Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.133  2000/11/17 14:07:50Z  HJOrtmann
 * - HJO/KL: ConnectInd Bugfix wg. C4 Wakeup
 * Revision 1.132  2000/11/16 13:29:20Z  HJOrtmann
 * - HJO: Wakeupfilter
 * Revision 1.131  2000/11/16 12:17:05Z  HJOrtmann
 * - HJO: FacilityWakeupRequest Support f¸r C2/C4 (first try)
 * Revision 1.130  2000/11/15 08:52:41Z  HJOrtmann
 * - HJO/MP: X.31 f¸r unterschiedliche Controller
 * Revision 1.129  2000/10/24 12:50:24Z  HJOrtmann
 * - HJO/Sven: VCOMM2 und SupplServ halten
 * Revision 1.128  2000/08/29 13:08:50Z  HJOrtmann
 * - HJO/KL: DisconnectToAppl darf keine Message ver‰ndern (wg. CF)
 * Revision 1.127  2000/08/16 11:45:07Z  HJOrtmann
 * - Sven: FRITZX aufraeumen
 * Revision 1.126  2000/07/28 12:00:53Z  HJOrtmann
 * - HJO: CA_WakeupControl nut bei LISTE_ƒnderung aufrufen )ScheduleKontext)
 * Revision 1.125  2000/07/13 14:30:35Z  MPommerenke
 * - MaPom/HJO: assert endfernt
 * Revision 1.124  2000/07/10 14:22:40Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.123  2000/07/06 14:16:28Z  HJOrtmann
 * - HJO: Festverbindungen korrigiert (BCh), SupplServ ¸bersichtlicher
 * Revision 1.122  2000/05/26 13:59:50Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterst¸tzung
 * Revision 1.121  2000/05/15 13:06:58Z  HJOrtmann
 * - HJO: weniger BSODs wegen Abfangen no memory bei D3Param Alloc
 * Revision 1.120  2000/05/15 11:26:05Z  HJOrtmann
 * - HJO/KL: BChannelInfoStruktur: richtige L‰nge
 * Revision 1.119  2000/05/05 10:58:48Z  HJOrtmann
 * - HJO/MP: OLDB1NIE (f¸r T1)
 * Revision 1.118  2000/04/06 08:25:35Z  MPommerenke
 * - MaPom/Nils: nur _transputer: PREPAERE Pointer zur¸cksetzen
 * Revision 1.117  2000/03/28 11:05:22Z  MPommerenke
 * CA_PREPARE in ConnectResp verschoben
 * Revision 1.116  2000/03/27 10:25:54Z  OStoyke
 * DFriedel/Ostoyke: Linux-Anpassungen (Slash)
 * Revision 1.114  2000/03/20 13:50:56Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.113  2000/03/17 15:07:15Z  HJOrtmann
 * - HJO/NP: Protocolparameter muﬂ Interface enthalten
 * Revision 1.112  2000/02/25 09:09:25Z  MPommerenke
 * - MaPom: PREPARE von ConnectInd auf ConnectResp verschoben
 * Revision 1.111  2000/02/22 15:39:04Z  HJOrtmann
 * - HJO/ST: Schˆnheits-Cast
 * Revision 1.110  2000/02/22 14:59:29Z  HJOrtmann
 * Revision 1.108  2000/02/02 15:17:42Z  MPommerenke
 * - MaPom: syntax
 * Revision 1.107  2000/02/02 15:02:54Z  HJOrtmann
 * - HJO: curAppl bei DTMF
 * Revision 1.106  2000/02/02 13:39:58Z  HJOrtmann
 * - HJO: DTMF auch bei EarlyB3 zulassen
 * Revision 1.105  2000/02/02 13:07:19Z  MPommerenke
 * - MaPom: ‰nderungen wegen GSM:HSCSD
 * Revision 1.104  2000/01/27 14:54:22Z  HJOrtmann
 * - HJO/KL: Festverbindungen korrigiert
 * Revision 1.103  2000/01/05 09:31:11Z  HJOrtmann
 * - HJO: Y2K Bug bei Nebenstellenanlagen korrigieren...
 * Revision 1.102  1999/11/30 13:43:43Z  HJOrtmann
 * - HJO:pInfo bei DisconnectInd kann NULL sein
 * Revision 1.101  1999/11/24 15:27:55Z  MPommerenke
 * FacilityResp: EXTRACT_WORD
 * Revision 1.100  1999/11/17 12:41:56Z  HJOrtmann
 * - HJO/ST: EarlyB3 korrigiert
 * Revision 1.99  1999/11/08 16:42:37Z  HJOrtmann
 * - HJO: CCBS Call im Fehlerfall korrigiert
 * Revision 1.98  1999/11/08 16:35:59Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.97  1999/09/14 10:35:25Z  MPommerenke
 * - MaPom/Klinde: MCID erg‰nzt
 * Revision 1.96  1999/09/10 14:11:51Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.95  1999/08/20 08:53:36Z  HJOrtmann
 * - HJO: SELECT_B_PROTOCOL restauriert die alten Protokolle
 * Revision 1.94  1999/08/17 10:08:10Z  HJOrtmann
 * - HJO: beautify
 * Revision 1.93  1999/08/03 09:53:20Z  HJOrtmann
 * - HJO: E1 Schnittstelle
 * Revision 1.92  1999/08/02 14:13:56Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.91  1999/08/02 12:02:13Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.90  1999/07/28 13:47:50Z  HJOrtmann
 * - HJO/KL: unbestimmte L‰ngenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.89  1999/06/29 14:41:16Z  MPommerenke
 * - MaPom/KLinde: facility korrekturen
 * Revision 1.88  1999/06/17 10:02:42  MPommerenke
 * - Sven/MaPom: handle f¸r CCBS/CF auch im Fehlerfall
 * Revision 1.87  1999/06/11 12:23:44  MPommerenke
 * - MaPom/Sven: fehlender cast
 * Revision 1.86  1999/06/11 09:21:07  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.85  1999/06/09 13:31:08  MPommerenke
 * - KLinde/MaPom: Debug raus
 * Revision 1.84  1999/06/09 12:02:00  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.83  1999/06/08 16:05:26  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.82  1999/06/08 12:44:59  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.81  1999/06/07 16:34:03  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.80  1999/06/04 10:21:02  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.79  1999/06/01 12:43:05  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.78  1999/06/01 08:00:15  HJOrtmann
 * - HJO/KL: CCBS_Call korrigiert
 * Revision 1.77  1999/05/31 12:40:29  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.76  1999/05/04 13:19:58  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.75  1999/04/15 09:40:21  HJOrtmann
 * - HJO: VCOMM1 Fehler entfernt (incoming call)
 * Revision 1.74  1999/03/30 15:32:01  HJOrtmann
 * - HJO: Allignment wg. C4; BChanMode 4 lt. CAPI ge‰ndert
 * Revision 1.73  1999/03/08 12:37:01  HJOrtmann
 * - HJO: CheckHeldPLCI nur bei SUPPL_SERVs
 * Revision 1.72  1999/03/03 16:44:24  HJOrtmann
 * - HJO: auch bei 3PTY Held PLCI von anderen Anwendungen nutzbar
 * Revision 1.71  1999/03/02 13:02:05  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.70  1999/02/25 13:49:28  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.69  1999/02/25 13:25:15  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.68  1999/02/08 09:16:51  HJOrtmann
 * - HJO: Unterst¸tzung SecondCallingPartyNumber
 * Revision 1.67  1999/01/06 10:35:36  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.66  1998/12/03 11:15:24  HJOrtmann
 * - HJO: 1TR6 ¸bersetzbar
 * Revision 1.65  1998/11/18 16:28:32  HJOrtmann
 * - HJO/KL: Geb¸hren neu nach CAPI Erweiterung
 * Revision 1.64  1998/10/28 13:52:58  HJOrtmann
 * - HJO/NP: VCOMM1 incoming call nur bei CONNECT_IND pr¸fen
 * Revision 1.63  1998/10/16 13:40:58  HJOrtmann
 * - HJO: bei FACILITY_REQ im Fehlerfall mit dem richtigen PLCI
 *        indizieren
 * Revision 1.62  1998/10/12 15:30:47  HJOrtmann
 * - HJO/KL: D3->CAPI Parameter lokal halten
 * Revision 1.61  1998/10/06 13:53:56  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.60  1998/09/16 15:11:18  HJOrtmann
 * - HJO: VCOMM2 eingef¸hrt f¸r MLPPP ¸ber V24
 * Revision 1.59  1998/09/14 11:54:39  HJOrtmann
 * - HJO/MP: Festverbindungen T1 mehr als zwei Kan‰le zulassen
 * Revision 1.58  1998/09/03 10:11:58  HJOrtmann
 * - HJO: Syntax
 * Revision 1.57  1998/09/03 09:20:36  HJOrtmann
 * - MP: T1 Leds Ansteuerung wg. BChannelAllocation
 * Revision 1.56  1998/09/01 10:39:01  HJOrtmann
 * - HJO: CAPI_ProtocolSetParameter neue Schnittstelle
 *        SELECT_B_PROTOCOL ignoriert CAPI Parameter
 *        BChannelInformation wg. Festverbindungen und CAPI 1.1
 * Revision 1.55  1998/08/20 16:29:20  DFriedel
 * - Diego: A1USB/VCOMM/VCOMM1 workaround, IsAnyPLCI PrÑdikat immer drin
 * Revision 1.54  1998/08/20 15:47:55  HJOrtmann
 * - HJO: first step: Beschr‰nkung nur auf VCOMM1
 *        (USB kann zwei volle Kan‰le)
 * Revision 1.53  1998/07/24 11:59:29  HJOrtmann
 * - HJO: BChannelInformation bearbeiten
 e Revision 1.52  1998/07/22 10:25:48  HJOrtmann
 * - HJO: VCOMM f¸r A1 USB; VCOMM1 f¸r A1 V.24
 * Revision 1.51  1998/07/20 13:39:20  HJOrtmann
 * - HJO: f¸r 1TR6 keine Redirection Elemene
 * Revision 1.50  1998/07/20 10:39:07  HJOrtmann
 * - HJO: Redirection IE Unterst¸tzung
 *        Probleme nach Rufablehnung gelˆst
 *        (PLCI Initialisierung BCH Operation)
 * Revision 1.49  1998/04/15 11:28:38  HJOrtmann
 * - HJO/KL: ChannelAlloc/Leased Line nach CAPI 2.0
 * Revision 1.48  1998/04/08 11:53:09  HJOrtmann
 * - HJO: ECT auch mit gehaltenen PLCIs anderer Anwendungen
 * Revision 1.47  1998/03/04 13:44:52  HJOrtmann
 * - HJO: f¸r FRITZX
 * Revision 1.46  1998/03/03 13:10:37  HJOrtmann
 * - HJO: ƒnderungen f¸r FRITZX: Tx CallProc ermˆglicht
 * Revision 1.45  1998/02/25 16:25:20  HJOrtmann
 * - HJO/KL: Fehler 3PTY beseitigt
 * Revision 1.44  1998/02/23 14:13:45  HJOrtmann
 * Revision 1.43  1998/02/13 10:29:04  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.42  1998/02/11 12:40:42  HJOrtmann
 * - HJO/MP: first try: bei DEAKT_REQ B-Kanal 'zumachen' (NCCI-State)
 * Revision 1.41  1998/01/19 14:36:41  HJOrtmann
 * - HJO: keine ¸berfl¸ssigen Testausgaben
 * Revision 1.40  1998/01/19 14:19:09  HJOrtmann
 * - HJO/KL: (peinlicher)Fehler V42bisGetStatistics
 * Revision 1.39  1997/12/12 13:25:19  HJOrtmann
 * - HJO: Resume integriert
 * Revision 1.38  1997/11/26 10:17:51  HJOrtmann
 * - HJO: SupplServ REQ : kein Speicher¸berschreiben
 * Revision 1.37  1997/11/24 15:35:42  HJOrtmann
 * - HJO/MaPom: VCOMM Unterst¸tzung
 * Revision 1.36  1997/10/24 12:30:21  hjortmann
 * - HJO: PLCIStates mit 0 initialisieren
 * Revision 1.35  1997/10/24 09:46:12  hjortmann
 * Revision 1.34  1997/10/16 13:39:18  hjortmann
 * - KL: COLP
 * Revision 1.33  1997/10/01 16:37:47  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.32  1997/09/25 16:09:28  hjortmann
 * - HJO: Troja ok
 * Revision 1.31  1997/08/22 13:37:16  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.30  1997/08/05 16:35:32  HJORTMANN
 * - HJO: bei Resume immer wie nach aktivem Aufbau verhalten
 * Revision 1.29  1997/05/07 14:37:25  HJORTMANN
 * - HJO: kosmetische Aenderungen
 * Revision 1.28  1997/05/07 13:44:36  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.27  1997/05/06 16:13:19  HJORTMANN
 * - HJO: Zugriffe auf int32 fuer _transputer ueber Funktionen
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.26  1997/05/05 14:42:51  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.25  1997/04/21 15:38:25  HJORTMANN
 * - HJO: BChannelAlloc integriert; erweiterte E1 Schnittstelle
 * Revision 1.24  1997/02/28 17:11:45  HJORTMANN
 * - HJO: X.31 wieder nutzbar machen
 * Revision 1.23  1997/01/30 14:59:53  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.22  1997/01/14 16:25:12  HJORTMANN
 * - HJO: statt D3_BCh lieber CAP_PLCIBCHAN benutzen
 * Revision 1.21  1996/12/17 14:19:45  HJORTMANN
 * - HJO/AK: Datum/Uhrzeit fÅr Fax setzen
 * Revision 1.20  1996/12/11 13:38:29  HJORTMANN
 * - HJO/MaPom: BC fÅr FaxG3 nicht Ñndern
 * Revision 1.19  1996/11/12 15:48:44  DFRIEDEL
 * - Diego: Nachwahlziffern jetzt auch fÅr 1TR6
 * Revision 1.18  1996/11/04 09:53:54  HJORTMANN
 * - HJO/MP: énderungen fÅr Datev (3.04-05)
 * Revision 1.17  1996/10/28 16:19:49  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.16  1996/10/24 12:24:25  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.15  1996/10/18 16:04:46  HJORTMANN
 * - HJO/JOSH: t1_led includen
 * Revision 1.14  1996/10/17 18:25:52  HJORTMANN
 * - HJO: Messages DL_(DE)AKT_REQ erhalten BChan als zusÑtzlichen Parameter
 * Revision 1.13  1996/10/15 18:01:02  HJORTMANN
 * - HJO/JOSH: T1 Leds vorbereiten
 * Revision 1.12  1996/10/11 11:08:28  HJORTMANN
 * - HJO: Festverbindungern ohne D-Kanal mit zwei B-KanÑlen
 * Revision 1.11  1996/10/10 18:22:04  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.10  1996/10/07 14:06:36  HJORTMANN
 * - HJO: PLCIKnownToAppl komplett auf D-Kanal verwalten
 * Revision 1.9  1996/10/04 10:57:02  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.8  1996/09/27 10:44:23  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.7  1996/09/24 18:19:59  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.6  1996/09/17 10:25:30  HJORTMANN
 * - HJO/MaPom : Integration GSM (M1 Festnetz) erster Schritt
 * Revision 1.5  1996/09/13 12:29:44  HJORTMANN
 * - HJO/JOSH: D3_Initiator --> CAPID (keine D3 variable)
 * Revision 1.4  1996/09/11 17:20:27  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.3  1996/09/09 15:09:09  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.2  1996/09/09 10:48:36  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/08/19 17:39:11  HJORTMANN
 * Initial revision
 * Revision 1.26  1996/07/30 13:07:05  HJORTMANN
 * - HJO: DTMF braucht Aufbau/Abbau Informationen
 * Revision 1.25  1996/07/30 12:34:21  DFRIEDEL
 * - Diego: E1B_Flush bei Abbau fÅr passive Karten aufrufen, damit die E1
 *          keine Daten der Applikation nach der DisconnectB3Ind benutzt
 * Revision 1.24  1996/07/29 18:41:47  HJORTMANN
 * - HJO: DTMF static buffer fÅr return values
 * Revision 1.23  1996/07/29 11:40:12  HJORTMANN
 * - HJO: DTMF Erweiterung
 * Revision 1.22  1996/07/26 17:45:54  HJORTMANN
 * - HJO: V.42bis statistics extended
 * Revision 1.21  1996/07/23 17:31:55  HJORTMANN
 * - HJO: auch bei 1TR6 __far berÅcksichtigen
 * Revision 1.20  1996/07/23 16:16:55  HJORTMANN
 * - HJO: bei Integration DOS __far berÅcksichtigen
 * Revision 1.19  1996/07/19 14:24:11  HJORTMANN
 * - HJO: User Signalling Bearer Service: UserUser mit CHI D-Kanal, dann
 *        CHI als Antwort nicht mandatory
 * Revision 1.18  1996/07/18 15:21:37  HJORTMANN
 * - HJO: INFO_REQ/IND auf Controller mit Dummy CR
 * Revision 1.17  1996/07/15 13:37:24  HJORTMANN
 * - HJO: Anzeige CHI als INFO_IND
 * Revision 1.16  1996/07/09 18:09:55  DFRIEDEL
 * - Diego: UnterstÅtzung zusÑtzl. InfoIndications fÅr 1TR6
 *          Date/Time, Display und Call Progression
 * Revision 1.15  1996/06/10 10:34:10  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine B3_Enqueue Funktionsreferenz mehr, T30initiator setzen
 *          Korrektur DDI & 0x40
 * Revision 1.14  1996/05/28 15:42:45  DFRIEDEL
 * - Diego: Fehler CopyAddr fÅr 1TR6
 * Revision 1.13  1996/05/28 11:05:24  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.16  1996/05/24 14:48:10  HJORTMANN
 * - HJO: bei falschem DISCONNECT_REQ Response senden
 * Revision 1.15  1996/05/24 13:13:03  HJORTMANN
 * - HJO: bei Festverbindungen ohne D-Kanal auch den PLCI freigeben...
 * Revision 1.14  1996/05/23 13:49:50  HJORTMANN
 * - HJO: fÅr Festverbindungen ohne D-Kanal nur einen B-Kanal zulassen
 * Revision 1.13  1996/05/23 13:37:03  HJORTMANN
 * - HJO: DDI fÅr CAPI 1.1 Anwendungen
 * Revision 1.12  1996/05/14 11:46:57  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.11  1996/05/08 16:48:15  DFRIEDEL
 * - Diego: E1B_Deactivate fÅr transparente B2-Protokolle bei einem Abbau
 *          vom D-Kanal aus
 * Revision 1.10  1996/05/08 16:11:50  HJORTMANN
 * -HJO: FV2 erhÑlt de Werte 0, '0', '1' oder '2'
 * Revision 1.9  1996/04/29 14:50:06  HJORTMANN
 * -HJO: FV2 first try
 * Revision 1.8  1996/04/18 10:34:58  DFRIEDEL
 * - Diego: Fehler beim SelectBProtocolReq, wenn einer der zugehîrigen
 *          nccis schon aktiv ist
 * Revision 1.7  1996/04/17 10:49:28  HJORTMANN
 * -HJO: PLCI/NCCI erhalten ja eigenes adr-Feld (mehrere NCCIs pro PLCI)
 * Revision 1.6  1996/04/16 13:09:14  DFRIEDEL
 * - Diego, HJO: EinfÅhrung Broadcasting von ConnectIndications durch neue
 *               _cap20_plci Struktur, die eine Abbildung eines D3-plcis
 *               auf mehrere ApplIds zulÑ·t
 * Revision 1.4  1996/03/22 12:19:59  HJORTMANN
 * - HJO: fÅr DEBUG-Version nur unerwartete RESPs ausgeben
 * Revision 1.3  1996/03/14 14:35:24  Diego
 * - Diego: öbersetzungsfehler korrigiert, durch Erweiterung des
 *          !defined (NDEBUG) Blocks
 * Revision 1.2  1996/03/14 13:10:24  HJORTMANN
 * - HJO: gemeinsame Source fÅr 1TR6 und DSS1, neu: State6-Behandlung
 * Revision 1.1  1996/03/14 12:47:18  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
/*--- #include <memory.h> ---*/
#include <stdarg.h>

#include "capi20.h"
#include "err20.h"
#include "utils/lower.h"

#include "queues.h"
#include "d3_data.h"
#include "d3data.h"
#include "d3_cr.h"
#include "manumain.h"

#include "cap20.h"
#include "cap20d.h"
#include "cap20b.h"
#include "cip.h"
#include "cap_pro.h"
#include "mem_sub.h"
#if defined(D2L) && !defined(D2L_NT)
#include "d3_d2l.h"
#endif
#include "e1.h"
#if !defined(_transputer)
#include "zugriff.h"
#endif
#include "d3_etsi.h"
#include "analog.h"
#include "debug.h"
#include "messages.h"
#if defined(NT_D_CHANNEL)
#include "d3n_cause.h"
#include "d3n_const.h"
#include "d3n_scan.h"
#include "d3n_interface.h"
#endif /* defined(NT_D_CHANNEL) */

#if defined(CCBS) || defined(SIP)
#include "fac_ccbs.h"
#endif

#if defined(CF)
#include "fac_cf.h"
#endif

#if defined(MWI)
#include "fac_mwi.h"
#endif

#if defined(MCID)
#include "fac_mcid.h"
#endif

#if defined(CCNR)
#include "fac_ccnr.h"
#endif

#if defined(GSM) || defined(M3)
#include "gsm.h"
#endif

#if defined(T1_T)
#include "t1_led.h"
#endif

#if defined(X31)
#include "channel.h"
#endif

#if defined (TROJA)
#include "manu.h"
#endif

#if defined (COMPRESSION)
#include "v42bis.h"
#endif

#if !defined(NDEBUG)
/*----- #define DEBUG -----*/
#endif

#if defined(AT_C) || defined(M3)
#define VCOMM1
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifndef __min
#define __min(a,b)  (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define __max(a,b)  (((a) > (b)) ? (a) : (b))
#endif

static BOOL AlertReq (_cmsg *cmsg, PLCI plci);
static BOOL DoConnect (_cmsg *cmsg, BYTE CCBSReference);
static BOOL ConnectInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param, int Interface);
static void ConnectResp (_cmsg *cmsg, PLCI plci);
static BOOL ConnectActiveInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param);
static BOOL DisconnectReq (_cmsg *cmsg, PLCI plci);
static void DisconnectResp (_cmsg *cmsg, PLCI plci);
static BOOL DisconnectInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param);
static BOOL FacilityReq (_cmsg *cmsg);
static void FacilityResp (_cmsg *cmsg);
static void _InfoInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param, unsigned curAppl);
static BOOL InfoReq (_cmsg *cmsg, PLCI plci);
static BOOL InfoInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param);
#if defined(HOLD)
static BOOL HoldInd (_cmsg *cmsg, PLCI plci, int32 Param2);
static BOOL RetrieveInd (_cmsg *cmsg, PLCI plci, int32 Param2);
#endif
#if defined(SUSPEND)
static BOOL SuspendInd (_cmsg *cmsg, PLCI plci, int32 Param2);
static BOOL ResumeInd (_cmsg *cmsg, PLCI plci, int32 Param2);
#endif
#if defined(ECT)
static BOOL EctInd (_cmsg *cmsg, PLCI plci, int32 Param2);
#endif
#if defined(PTY3)
static BOOL Pty3BeginInd (_cmsg *cmsg, PLCI plci, int32 Param2);
static BOOL Pty3EndInd (_cmsg *cmsg, PLCI plci, int32 Param2);
#endif
#if defined(SUPPL_SERVICES)
#define DoNotSendConfirmation   0xFFFF
static BOOL SupplServiceInd(_cmsg *cmsg, PLCI plci, D3_SupplServiceINFO *pSupplServInfo);
static BOOL NotifyInd (_cmsg *cmsg, PLCI plci, BYTE *NotificationIndicator);
static BOOL CheckForHeldPLCI (PLCI plci /*, _cword ApplId */);
#endif
static BOOL ListenReq (_cmsg *cmsg);
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
static BOOL SelectBProtocolReq (_cmsg *cmsg, PLCI plci);
#endif
static void CopyAdditionalInformations(_cmsg *cmsg, D3_SETUP_INFO *pD3SetupInfo);
static D3_SETUP_INFO *Alloc_D3CAPIParam(void);
#if defined(VCOMM2)
static BOOL IsNoVCOMMRessourceAvailable(_cmsg *cmsg, int OwnPLCI);
#endif

#if defined(VCOMM1)
#define IsNoRessourceAvailable(c,p)     (CAP_DIsAnyPLCIInUse())
#elif defined(VCOMM2)
#define IsNoRessourceAvailable(c,p)     IsNoVCOMMRessourceAvailable(c,p)
#endif

static int CAP_DInitPLCI(PLCI p, unsigned Num, BOOL Initiator, int Interface);
static int CAP_DAddApplId (PLCI p, _cword ApplId, unsigned i);
static _cword CheckPLCI(PLCI plci, CAP_PLCISTATE *state, _cword ApplId, unsigned *pcurAppl);

static CAP_PLCISTATE    VS_ALERT_REQ[] = { CAP_PLCI_STATE_2, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_INFO_REQ[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_4, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_RES, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_INFO_IND[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_4, CAP_PLCI_STATE_5, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_RES, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_DISCONNECT_REQ[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_4, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_RES, CAP_PLCI_STATE_0 };
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
static CAP_PLCISTATE    VS_SELECT_B_PROTOCOL_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
#endif
static CAP_PLCISTATE    VS_CONNECT_RESP[] = { CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_0 };
#if defined(SIP)
static CAP_PLCISTATE    VS_CONNECT_ACTIVE_RESP[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
#endif /*--- #if defined(SIP) ---*/
static CAP_PLCISTATE    VS_DISCONNECT_RESP[] = { CAP_PLCI_STATE_6, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_CONNECT_ACTIVE_IND[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_4, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_DISCONNECT_IND[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_4, CAP_PLCI_STATE_5, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_RES, CAP_PLCI_STATE_0 };
#if defined(DTMF) || defined(PCMROUTER_DTMF)
static CAP_PLCISTATE    VS_FAC_DTMF_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
#endif
#if defined (COMPRESSION)
static CAP_PLCISTATE    VS_FAC_V42_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
#endif
#if defined (HOLD)
static CAP_PLCISTATE    VS_HOLD_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_HOLD_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_RETRIEVE_REQ[] = { CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_RETRIEVE_IND[] = { CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#endif
#if defined (SUSPEND)
static CAP_PLCISTATE    VS_SUSPEND_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_SUSPEND_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_RESUME_IND[] = { CAP_PLCI_STATE_RES, CAP_PLCI_STATE_0 };
#endif
#if defined(ECT)
static CAP_PLCISTATE    VS_ECT_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_ECT_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#if defined(NT_D_CHANNEL)
/* NT incomming ist erlaubt */
static CAP_PLCISTATE    VS_ECT_NT_REQ[] = { CAP_PLCI_STATE_2, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_ECT_NT_IND[] = { CAP_PLCI_STATE_2, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#endif
#if 0
static CAP_PLCISTATE    VS_HELD[] = { CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#endif
#endif
#if defined(PTY3)
static CAP_PLCISTATE    VS_3PTY_BEGIN_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_3PTY_BEGIN_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_3PTY_END_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_3PTY_END_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#endif
#if defined(CCBS) || defined(SIP)
static CAP_PLCISTATE    VS_CCBS_INFORETAIN[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_0 };
#endif
#if defined(CF)
static CAP_PLCISTATE    VS_CF_CALL_DEFLECTION_REQ[] = { CAP_PLCI_STATE_2, CAP_PLCI_STATE_0 };
#endif
#if defined(MCID)
static CAP_PLCISTATE    VS_MCID_REQUEST_REQ[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_0 };
static CAP_PLCISTATE    VS_MCID_REQUEST_IND[] = { CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_5, CAP_PLCI_STATE_0 };
#endif
#if defined(CCNR)
static CAP_PLCISTATE    VS_CCNR_INFORETAIN[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_0 };
#endif
#if defined(SUPPL_SERVICES)
static CAP_PLCISTATE    VS_NOTIFY_IND[] = { CAP_PLCI_STATE_1, CAP_PLCI_STATE_2, CAP_PLCI_STATE_3, CAP_PLCI_STATE_4, CAP_PLCI_STATE_5, CAP_PLCI_STATE_ACT, CAP_PLCI_STATE_HELD, CAP_PLCI_STATE_0 };
#endif


#define IsEarlyB3(plci) (CAP_PLCIIsOwned(plci) && (CAP_PLCIApplInfoMask(plci) & 0x200))
#if defined (BCHAN_EXTERNAL)
# define IsBChanExternal(plci) (CAP_PLCIProtocol(plci)->B1Proto == CAP20_B1_EXTERNAL)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(NT_D_CHANNEL)
unsigned IsNtChannel(unsigned Chan)
{
    if ( (Chan >= NT_D_CHANNEL) && (Chan <= NT_D_CHANNEL_MAX) )
        return 1;
    return 0;
}
#endif /*--- #if defined(NT_D_CHANNEL) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T1_T)
static void T1_Switch_BchanLeds(PLCI plci, BOOL Activate, BCHAN BChan)
{
    int         TimeSlot;
    /* LedStatus enthÑlt 0 fÅr ausgeschaltet oder (BCHAN+1) */
    static int  LedStatus[30] = { 0 };
    BYTE        *BChanMask;

    assert(BChan < 30);
    if (BChan >= 30) return;

    /* -----------------------LEDs ausschalten ?----------------- */
    if (! Activate)
    {
        for (TimeSlot = 0; TimeSlot < 30; TimeSlot++)
        {
            if (LedStatus[TimeSlot] == (BChan + 1))
            {
                Switch_BchanLed(FALSE, TimeSlot);
                LedStatus[TimeSlot] = 0; /* ausgeschaltet */
            }
        }
        return;
    }
    /* -----------------------LEDs einschalten !----------------- */
    /* Default ? */
    if ( CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation
        == (unsigned) -1) {
        /* 0 ist reserviert fÅr unused */
        LedStatus[BChan] = BChan + 1;
        Switch_BchanLed(TRUE, BChan);
        return;
    }
    /* Channelbundling */
    BChanMask = &CAP_PLCIProtocol(plci)->BChannelInformation.BCH_MaskArray[1];
    for (TimeSlot = 0; TimeSlot < 30; TimeSlot++)
    {
        if (BChanMask[TimeSlot] != 0)
        {
            /* 0 ist reserviert fÅr unused */
            LedStatus[TimeSlot] = BChan + 1;
            Switch_BchanLed(TRUE, TimeSlot);
        }
    }
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define GetInterface(cmsg)  (((_cword)(cmsg)->adr.adrController & 0x7F) - 1 - CAPI_INDEX)

#if (D_MAXCHANNEL > 1)
#include "channel.h"
static int GetD3Interface(_cmsg *cmsg) {
    _cword  Controller;
    Controller = GetInterface(cmsg);
    return ChM_CreateChanId(ChC_DChanId, Controller);
}
#else
#define GetD3Interface(c)    0x80
#endif


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword StructLen (volatile _cstruct volatile * volatile ppb) {
    _cword       len;

    if (*ppb == NULL) {
        info (*ppb != NULL);
        *ppb = (_cstruct)"";
        return 0;
    }
    if (*ppb[0] == 0xff) {
        *ppb += sizeof(_cbyte);
        len = (_cword)EXTRACT_WORD(*ppb);
        *ppb += sizeof(_cword);
    }
    else {
        len = (_cword) *ppb[0];
        *ppb += sizeof(_cbyte);
    }
    return len;
}

/*---------------------------------------------------------------------------*\
 * REQUEST_HANDLER
\*---------------------------------------------------------------------------*/
void CAP_DREQHandler(_cmsg *cmsg) {
    PLCI                plci;

    plci = CAP_GetPLCIFromCmsg(cmsg);

    switch (cmsg->Command) {
    default:
#if !defined (NDEBUG)
        CA_PRINTF ("CAP_DREQHandler: ERR_IllegalCommand\n");
#endif
        cmsg->Info = ERR_IllegalCommandOrSubCommand;
        break;
    case CAPI_CONNECT:
        if (!DoConnect (cmsg, 0xff)) return;
        break;
    case CAPI_LISTEN:
        if (!ListenReq (cmsg)) return;
        break;
    case CAPI_FACILITY:
        if (!FacilityReq (cmsg)) return;
        break;
    case CAPI_SELECT_B_PROTOCOL:
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
        if (!SelectBProtocolReq (cmsg, plci)) return;
        break;
#else
        return;
#endif
    case CAPI_ALERT:
        if (!AlertReq (cmsg, plci)) return;
        break;
    case CAPI_DISCONNECT:
        if (!DisconnectReq (cmsg, plci)) return;
        break;
    case CAPI_INFO:
        if (!InfoReq (cmsg, plci)) return;
        break;
    }
    CAPI_PUT_CMSG (cmsg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SIP)
static void ConnectActiveResp (_cmsg *cmsg, PLCI plci) {
    if (CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_ACTIVE_RESP, cmsg->ApplId, NULL)) return;
	if (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation != (unsigned)(-1)) return;
	D3_Enqueue32 (NL_ESTABLISH_RESP, plci, 0, CAP_PLCIDChan(plci));
}
#endif /*--- #if defined(SIP) ---*/

/*---------------------------------------------------------------------------*\
 * RESPONSE HANDLER
\*---------------------------------------------------------------------------*/
void CAP_DRESPHandler(_cmsg *cmsg) {
    PLCI                plci;

    plci = CAP_GetPLCIFromCmsg(cmsg);

    switch (cmsg->Command) {
    case CAPI_CONNECT :
        ConnectResp (cmsg, plci);
        break;
    case CAPI_DISCONNECT :
        DisconnectResp(cmsg, plci);
        break;
    case CAPI_FACILITY :
        FacilityResp(cmsg);
        break;
    case CAPI_CONNECT_ACTIVE :
#if defined(SIP)
		ConnectActiveResp (cmsg, plci);
#endif /*--- #if defined(SIP) ---*/
        break;
#if !defined (NDEBUG)
    case CAPI_INFO :
    case CAPI_MANUFACTURER :
        break;
    default:
        CA_PRINTF ("CAP_DRESPHandler: unexpected Response\n");
        break;
#endif
    }
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void DlAktReq(PLCI plci, BCHAN BChan) {
    assert ((unsigned)plci < D3_MAX_PLCI);
    CAP_PLCIBChan(plci) = UNDEF_BCHAN; /* erst mal auf UNDEF_BCHAN setzen */
#   if defined(NO_BCHANNEL) && (! defined(DTRANSP_OVER_B))
    NOT_USED(BChan);
    /*--- CAP_PLCIBChan(plci) = UNDEF_BCHAN; ---*/
#   else /* NO_BCHANNEL */
	if (CAP_DGetPLCI(BChan) != NO_PLCI) { /* upps, da hat wohl wer eine Standleitung auf gemacht */
        /*--- CAP_PLCIBChan(plci) = UNDEF_BCHAN; ---*/
		return;
	}
#   if defined(BCHAN_EXTERNAL)
    if (IsBChanExternal(plci)) {
        /*--- CAP_PLCIBChan(plci) = UNDEF_BCHAN; ---*/
        return;
    }
#   endif /* BCHAN_EXTERNAL */
    CAP_PLCIBChan(plci) = BChan;
    CAPI_ProtocolActivate(plci);
#   if defined(T1_T)
    if (ChM_IsBChan(BChan)) {
    /*--- no X.31 channels ---*/
        T1_Switch_BchanLeds(plci, TRUE, BChan);
    }
#   endif /* T1_T */
#   endif /* NO_BCHANNEL */
}


#if !defined(NDEBUG) && 0
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *DumpMem(BYTE *Source, unsigned len)
{
    unsigned u;
    static char buf[1024];
    char *p;

    assert(len * 3 < sizeof(buf));
    p = buf;
    for (u = 0; u < len; u++) {
        sprintf(p, "%02x ", Source[u]);
        p += 3;
    }
    *(p-1) = 0;
    return buf;
}
#endif
/*---------------------------------------------------------------------------*\
 * PROTOCOL HANDLER
\*---------------------------------------------------------------------------*/
void CAP_DHandler(USHORT Msg, int32 Param, int32 Param2, int32 DChan) {

    PLCI        plci;
    _cmsg       cmsg[1];
    BOOL        bReturnValue;
    D3_INFO     *pD3_D3Param = NULL;

    memset (cmsg, 0, sizeof(_cmsg) );
    /* Controller merken um die Facilities korrekt weiterverarbeiten zu kˆnnen */
    cmsg[0].adr.adrController = (int)(ChM_GetChannelNr(DChan) + 1);
    plci = (PLCI) Param;
    switch (Msg) {
#   if defined(TRACE)
    case TRACE_IND: {
        unsigned layer = Param2 & 0xFF00;

        if ((layer & 0x0300) != 0) layer |= 0x0002;
        else {
            switch (ChM_GetChannelTyp(DChan)) {
            case ChC_BChanId:
                layer = (layer | DChan);
	            break;
            case ChC_DChanId:
                layer = (layer | ChC_DChanId);
	            break;
#if defined(X31)
            case ChC_MixChanId:
                layer = (layer | ChC_MixChanId);
	            break;
#endif
            default:
                layer = 0xffffffff;
            }
        }
        //CA_PRINTF("CAP_DHandler(TRACE_IND): ChM_GetChannelInterface(%u) layer(0x%04x) buf(%p) len(%u) mem(%s)\n",
        //            ChM_GetChannelInterface(DChan), layer, QUEUE_Param2Ptr(Param), Param2 & 0x00FF/*len*/,
        //            DumpMem(QUEUE_Param2Ptr(Param), Param2 & 0x00FF/*len*/));
        CAP_MTraceInd(ChM_GetChannelInterface(DChan), layer, QUEUE_Param2Ptr(Param), Param2 & 0x00FF/*len*/);
        MEM_SubFree(NULL, QUEUE_Param2Ptr(Param));
        return;
    }
#   endif /* #if defined(TRACE) */
    case NL_ACTIVATE_IND:
        pD3_D3Param = (D3_INFO *)QUEUE_Param2Ptr(Param2);
        bReturnValue = ConnectInd(cmsg, plci, pD3_D3Param, (int)ChM_GetChannelNr(DChan));
        if (!bReturnValue) goto error;
        break;
    case NL_ESTABLISH_IND:
        pD3_D3Param = (D3_INFO *)QUEUE_Param2Ptr(Param2);
        bReturnValue = ConnectActiveInd(cmsg, plci, pD3_D3Param);
        if (!bReturnValue) goto error;
        break;
    case NL_INFO_IND:
        pD3_D3Param = (D3_INFO *)QUEUE_Param2Ptr(Param2);
        bReturnValue = InfoInd(cmsg, plci, pD3_D3Param);
        if (!bReturnValue) goto error;
        break;
    case NL_RELEASE_IND:
        pD3_D3Param = (D3_INFO *)QUEUE_Param2Ptr(Param2);
        if (!DisconnectInd(cmsg, plci, pD3_D3Param)) return;
        /* nicht freigeben, da eventuell noch g¸ltig und in PLCIPending weiter genutzt */
        pD3_D3Param = NULL;
        break;
#if defined(SUPPL_SERVICES)
#if defined(HOLD)
    case HOLD_IND:
        if (!HoldInd(cmsg, plci, Param2)) return;
        break;
    case RETRIEVE_IND:
        if (!RetrieveInd(cmsg, plci, Param2)) return;
        break;
#endif
#if defined(SUSPEND)
    case SUSPEND_IND:
        if (!SuspendInd(cmsg, plci, Param2)) return;
        break;
    case RESUME_IND:
        if (!ResumeInd(cmsg, plci, Param2)) return;
        break;
#endif
#if defined(ECT)
    case ECT_IND:
        if (!EctInd(cmsg, plci, Param2)) return;
        break;
#endif
#if defined(PTY3)
    case PTY3_BEGIN_IND:
        if (!Pty3BeginInd(cmsg, plci, Param2)) return;
        break;
    case PTY3_END_IND:
        if (!Pty3EndInd(cmsg, plci, Param2)) return;
        break;
#endif
    case SUPPLSERVICE_IND:
        if (!SupplServiceInd(cmsg, plci, (D3_SupplServiceINFO *)QUEUE_Param2Ptr(Param2))) return;
        break;
    case NOTIFY_IND:
        if (!NotifyInd(cmsg, plci, (BYTE *)QUEUE_Param2Ptr(Param2))) return;
        break;
#endif /*--- #if defined(SUPPL_SERVICES) ---*/

#   if defined(MOBILE) || defined(AT_C) || defined(M3)
    case GSM_IND:
        if (!GSMFacilityInd(cmsg, Param, Param2)) return;
        CAPI_PUT_CMSG (cmsg);
        return;
#   endif
    /*----- !!! Message von D3->CAPI->B3 !!! -----*/
    case DL_EARLYB3_REQ:
        if (IsEarlyB3(plci)) {
            DlAktReq(plci, (BCHAN)Param2);
#if defined(POTS_D_CHANNEL)
        } else { /* D3 mitteilen, das es nicht geht */
			D3_SETUP_INFO *pD3SetupInfo = Alloc_D3CAPIParam();
		    if (pD3SetupInfo == 0) return;
        	pD3SetupInfo->RejCause = rj_AcceptCall; /* D3 soll ggf. Establish*/
            D3_Enqueue32 (DL_EARLYB3_CONF, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
#endif /* #if defined(POTS_D_CHANNEL) */
        }
        return;
    case DL_AKT_REQ:
        DlAktReq(plci, (BCHAN)Param2);
        return;
    case DL_DEAKT_REQ:
        assert (
            (CAP_PLCIBChan(plci)==UNDEF_BCHAN) ||
            (CAP_PLCIBChan(plci)==(BCHAN)Param2)
            );
        /*----- D Channel only ?-----*/
        if ((BCHAN)Param2 == UNDEF_BCHAN) return;
        if ((CAP_PLCIBChan(plci) == UNDEF_BCHAN) &&
        	(CAP_DGetPLCI((BCHAN)Param2) != NO_PLCI)) return;
#       if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
#       if defined(BCHAN_EXTERNAL)
        if (IsBChanExternal(plci)) return;
#       endif
        CAP_BDeactivateBChan ((BCHAN) Param2);
#       if defined(T1_T)
        if (ChM_IsBChan(Param2)) {
            /*----- only for B Channels (i.e. no X.31 D Channels) -----*/
            T1_Switch_BchanLeds((PLCI)Param, FALSE, (BCHAN) Param2);
        }
#       endif
#       endif
        CAP_PLCIBChan(plci) = UNDEF_BCHAN;
        return;

    /*----- !!! Message von D3->CAPI->D3 !!! -----*/
    case DL_CR_FREE_IND:
        D3_CRFreeD3FromCapi(plci);
        return;
    default:
#       if !defined (NDEBUG)
        CA_PRINTF ("CAP_DHandler: %s ignored\n", MSGTYPE(Msg));
        if (QUEUE_Param2Ptr(Param2) != 0) MEM_SubFree(NULL, QUEUE_Param2Ptr(Param2));
#       endif
        return;
    }

    cmsg->Messagenumber = CAP_MessageNumber++;

    /*--- PLCI ev. neu setzen (bei PLCI erzeugenden Messages) ---*/
    cmsg->adr.adrPLCI = CAP_PLCIAdr(plci);

    CAPI_PUT_CMSG (cmsg);

error:
    if (pD3_D3Param) { MEM_SubFree(NULL, pD3_D3Param); }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL AlertReq (_cmsg *cmsg, PLCI plci) {
    unsigned        curAppl;
    D3_SETUP_INFO   *pD3SetupInfo;

    ALERT_CONF_INFO(cmsg) = CheckPLCI(plci, (CAP_PLCISTATE *)VS_ALERT_REQ, cmsg->ApplId, &curAppl);
    if (ALERT_CONF_INFO(cmsg) == ERR_MessageNotSupportedInCurrentState
        && CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6) return FALSE;

    if (ALERT_CONF_INFO(cmsg) == 0) {
        if (CAP_PLCIAlertSend(plci)) {
            ALERT_CONF_INFO(cmsg) = INF_ALERTAlreadySent;
        }
        else {
            pD3SetupInfo = Alloc_D3CAPIParam();
            if (pD3SetupInfo == 0) {
                ALERT_CONF_INFO(cmsg) = ERR_OSResource;
                return TRUE;
            }
            CopyAdditionalInformations(cmsg, pD3SetupInfo);
#           if !defined (TR6)
            if (pD3SetupInfo->SendingComplete == 0)
#           endif
            {
                /*--- if SendingComplete is set, a CallProc instead of Alert will be send ---*/
                CAP_PLCIAlertSend(plci) = TRUE;
            }
            D3_Enqueue32 (NL_ALERT_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        }
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (TR6)
static void CopyAddr (BYTE *dest, BYTE __far *src) {
    if (!src) src = (BYTE __far *)"\0";
    *dest = *src;
    if (*src > 0) {
        _fmemcpy (dest + 2, src + 1, *src);
        (*dest)++;
        *(dest + 1) = 0x00;
    }
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) || defined(X31)
static int SimulateDChanConnect(PLCI plci, BCHAN BCh)
{
    DlAktReq(plci, BCh);
    CAPI_DEnqueue32 (NL_ESTABLISH_IND, plci, 0, CAP_PLCIDChan(plci));
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
static BCHAN GetFreeBChan(int Interface, _cap20_BChannelInformation *Info) {
    BCHAN BCh;
    int i;
    BYTE *pMask;

    for (i = 0, pMask = &Info->BCH_MaskArray[1]; i < B_MAXCHANNEL; i++) {
    	if (pMask[i] == 0xff) {
#if defined(SIP)
			if (i >= (B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
#				if (ADD_SIP_BCHANNEL == 0) && defined (NT_D_CHANNEL) && defined(POTS_D_CHANNEL)/* nur 3*SIP */
            	if (CAP_DGetPLCI((BCHAN)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) == NO_PLCI) return (BCHAN)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL);
#				elif defined(POTS_D_CHANNEL)
            	if (CAP_DGetPLCI((BCHAN)((POTS_D_CHANNEL * D_MAX_CHANs) + 1)) == NO_PLCI) return (BCHAN)((POTS_D_CHANNEL * D_MAX_CHANs) + 1);
#				endif
				break; /* Standleitungsrequests fuer a/b's */
			}
            /*--- if ((Interface == SIP_D_CHANNEL) && (i < D_MAX_CHANs)) return UNDEF_BCHAN; ---*/ /* bei SIP keine Standleitung auf B1 oder */
#if (ADD_SIP_BCHANNEL == 0) && defined(POTS_D_CHANNEL)/* nur 3*SIP */
			if (i > (POTS_D_CHANNEL * D_MAX_CHANs)) /* 2. POTS-BChan wird schon f¸r VOIP benutzt */ 
#else /*--- #if defined(POTS_D_CHANNEL) ---*/
			if (i >= (SIP_D_CHANNEL * D_MAX_CHANs)) /* Profivoip hat kein POTS / andere Zuordnung bei 5 VOIP's */ 
#endif /*--- #if defined(POTS_D_CHANNEL) ---*/
			{
				BCh = i + VIRTUAL_SIP_BCHANNEL;
            	if (CAP_DGetPLCI(BCh) == NO_PLCI) return BCh;
				BCh = i;
            	if (CAP_DGetPLCI(BCh) == NO_PLCI) return BCh;
    			return UNDEF_BCHAN;
			} else if ((Interface == SIP_D_CHANNEL) && (i < D_MAX_CHANs)) {
                /*--- BCh = (SIP_D_CHANNEL * D_MAX_CHANs) + i + VIRTUAL_SIP_BCHANNEL; ---*/
				BCh = i; /* auf dem Sip_Controller auch Zugriff auf S0 B1/B2 */
			} else 
#endif /*--- #if defined(SIP) ---*/
			if (i < D_MAX_CHANs) { /* Kompatibilitaet: normalerweise nur B1 und B2 bei S0 */
        		BCh = i + Interface * D_MAX_CHANs;
			} else if ((i/D_MAX_CHANs) == Interface) {
				BCh = i;
			} else {
				continue;
			}
            if (CAP_DGetPLCI(BCh) == NO_PLCI) return BCh;
#       	if defined(BCHAN_EXTERNAL)
            /*--- if (IsBChanExternal(CAP_DGetPLCI(BCh))) return BCh; ---*/
#       	endif
	    }
    }
    for (BCh = ((Interface+1) * D_MAX_CHANs) - 1; ;  BCh--) {
        if (CAP_DGetPLCI(BCh) == NO_PLCI) return BCh;
#      	if defined(BCHAN_EXTERNAL)
        /*--- if (IsBChanExternal(CAP_DGetPLCI(BCh))) return BCh; ---*/
#      	endif
        if (BCh == ((Interface) * D_MAX_CHANs)) break;
    }
    return UNDEF_BCHAN;
}
#endif

/*---------------------------------------------------------------------------*\
  Wenn keine CCBSReference vorhanden (z.B. weil normaler Aufbau), dann
  auf 0xff setzen
\*---------------------------------------------------------------------------*/
static BOOL DoConnect (_cmsg *cmsg, BYTE CCBSReference) {
    PLCI            plci;
    _cstruct        BC;
    _cstruct        LLC;
    D3_SETUP_INFO   *pD3SetupInfo;
    BOOL            bD3SetupInfoUsed = FALSE;
    int             Interface;
#if defined(TROJA)    
    unsigned        TrojaResult;
#endif    

    Interface = GetInterface(cmsg);

    plci = D3_CRAllocFromCapi(NO_PLCI, Interface);
    if (plci == NO_PLCI) {
        CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
        return TRUE;
    }

    if (!CAP_DInitPLCI(plci, 1, TRUE, Interface)) {
        D3_CRFreeFromCapi (plci, TRUE);
        CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
        return TRUE;
    }

    if (!CAP_DAddApplId(plci, cmsg->ApplId, 0)) {
        D3_CRFreeFromCapi (plci, TRUE);
        CAP_DFinitPLCI(plci);
        CONNECT_CONF_INFO(cmsg) = ERR_IllegalApplicationNumber;
        return TRUE;
    }
    CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, 0);
    CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, 0));
    assert (CAP_PLCIActAppl(plci) != 0);
    assert (CAP_PLCIIsOwned (plci));
    assert (CAP_PLCIIsOwningAppl (plci, 0));

    cmsg->adr.adrPLCI = CAP_PLCIAdr(plci);
#	if (defined(FRITZX) && defined(__linux__))
	{
		static volatile int MemerrCount;
		void * test = MEM_SubAlloc( NULL, 2048 );
		if (test == NULL) {
			MemerrCount++;
			while (MemerrCount>5) {};
			D3_CRFreeFromCapi (plci, TRUE);
			CAP_DFinitPLCI(plci);
        	CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
        	return TRUE;
		} else {
			MEM_SubFree( NULL, test);
            MemerrCount = 0;
		}
	}
#  	endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    pD3SetupInfo = Alloc_D3CAPIParam();
    if (pD3SetupInfo == 0) {
        CAP_DFinitPLCI(plci);
        D3_CRFreeFromCapi (plci, TRUE);
        CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
        return TRUE;
    }

    if (!CIP2Message (cmsg->CIPValue, pD3SetupInfo->BC, pD3SetupInfo->HLC)) {
        CONNECT_CONF_INFO(cmsg) = ERR_CIPValueUnknown;
    }
    else {
#if defined(VCOMM1) || defined(VCOMM2)
        if (IsNoRessourceAvailable(cmsg, plci))
        {
            CAP_PLCIState(plci) = CAP_PLCI_STATE_1;
            MEM_SubFree(NULL, pD3SetupInfo);
            #if defined(NT_D_CHANNEL)
 			if (IsNtChannel(GetInterface(cmsg)))
            {
                D3N_ForceLocalReleaseInd (plci, D3_REASON_DISCONNECTFROMNETWORK, 0xA2, CAP_PLCIDChan(plci));
            }
            else
            #endif
            {
                D3_ForceLocalReleaseInd (plci, D3_REASON_DISCONNECTFROMNETWORK, 0xA2, CAP_PLCIDChan(plci));
            }
            return TRUE;
        }
#endif
        SCopy (pD3SetupInfo->CalledPartyNumber, cmsg->CalledPartyNumber, CAP20_ADDRESS_LEN);
        SCopy (pD3SetupInfo->CallingPartyNumber, cmsg->CallingPartyNumber, CAP20_ADDRESS_LEN);
        SCopy (pD3SetupInfo->CalledPartySubaddress, cmsg->CalledPartySubaddress, CAP20_SUBADDRESS_LEN);
        SCopy (pD3SetupInfo->CallingPartySubaddress, cmsg->CallingPartySubaddress, CAP20_SUBADDRESS_LEN);
        BC  = cmsg->BC;
        LLC = cmsg->LLC;

#if defined(GSM)
        CAP_PLCIIsMobile(plci) = GSM_IsOutgoingCallMobile(CAP_PLCIInterface(plci), pD3SetupInfo->CalledPartyNumber);
        /*----- Mobile-Attribut modifizieren ? -----*/
        CAP_PLCIIsMobile(plci) = GSM_SwitchToPatchMobileMode(CAP_PLCIInterface(plci), CAP_PLCIIsMobile(plci));
        if(CAP_PLCIIsMobile(plci) != ISO3309_MODE_OFF) {
            BC = GSM_GetMobileBC(SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg), BC, CAP_PLCIIsMobile(plci));
        /*--- spezielles verhalten f¸r HSCSD z.Z. nur an NOKIA MSC ---*/
        if(CAP_PLCIIsMobile(plci) == ISO3309_MODE_PPP_CRC_HSCSD)
            LLC = GSM_GetMobileBC(SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg), LLC, CAP_PLCIIsMobile(plci));
        }
#endif

#if defined (TR6)
        /*----- Connected Address vorbelegen -----*/
        CopyAddr (pD3SetupInfo->ConnectedPartyNumber, cmsg->CalledPartyNumber);
        CopyAddr (pD3SetupInfo->ConnectedPartySubaddress, cmsg->CalledPartySubaddress);
#endif
        SCopy(pD3SetupInfo->LLC, LLC, CAP20_LLC_LEN);
        if(BC && BC[0])               SCopy(pD3SetupInfo->BC,  BC,        CAP20_BC_LEN);
        if(cmsg->HLC && cmsg->HLC[0]) SCopy(pD3SetupInfo->HLC, cmsg->HLC, CAP20_HLC_LEN);
        CopyAdditionalInformations(cmsg, pD3SetupInfo);
#if defined (CCBS) || defined(SIP)
        if (CCBSReference != 0xff) {
            BYTE *p;
            /* jetzt das CCBS Facility Element dazupacken */
            p = &pD3SetupInfo->FacilityDataArray[1];
            CCBS_SendCall_Inv(p, CCBSReference);
            pD3SetupInfo->FacilityDataArray[0] = (BYTE) (p[1] + 2);
            pD3SetupInfo->CCBS_CallInvocation = TRUE;
#if defined(SIP)
			if (GetInterface(cmsg) == SIP_D_CHANNEL) {
	            pD3SetupInfo->SendingComplete = 1;
				memcpy(pD3SetupInfo->CalledPartyNumber, "\x08\xB0""CCBS000", 9); 
				pD3SetupInfo->CalledPartyNumber[6] += CCBSReference / 100;
				CCBSReference =  CCBSReference % 100;
				pD3SetupInfo->CalledPartyNumber[7] += CCBSReference / 10;
				pD3SetupInfo->CalledPartyNumber[8] += CCBSReference % 10;
			}
#endif /*--- #if defined(SIP) ---*/
        }
#else   /* defined (CCBS) */
        NOT_USED(CCBSReference);
#endif   /* defined (CCBS) */
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
        CONNECT_CONF_INFO(cmsg) = CAPI_ProtocolSetParameter(cmsg, plci, -1, TRUE);
#endif

    }
#   if defined(_transputer) && (! defined(OLDB1NIE))
    if (!CAP_ERROR(CONNECT_CONF_INFO(cmsg))) {
        assert (CAP_PLCIPreparedNCCI(plci) == NULL);
        CAP_PLCIPreparedNCCI(plci) = CA_PREPARE_NCCI(cmsg->ApplId);
        if (CAP_PLCIPreparedNCCI(plci) == NULL) {
            CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
        }
    }
#   endif

    if (CAP_ERROR(CONNECT_CONF_INFO(cmsg))) {
        CAP_DFinitPLCI(plci);
        D3_CRFreeFromCapi (plci, TRUE);
    }
    else {
#ifdef X31
        if (CAP_PLCIProtocol(plci)->B2Proto == CAP20_B2_LAPD)  {
#if defined(SIP)
			if (GetInterface(cmsg) == SIP_D_CHANNEL) {
				CAP_DFinitPLCI(plci);
				D3_CRFreeFromCapi (plci, TRUE);
				CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
				MEM_SubFree(NULL, pD3SetupInfo);
				return TRUE;
			}
#endif /*--- #if defined(SIP) ---*/
            if (SimulateDChanConnect(plci, ChM_CreateChanId(ChC_MixChanId, CAP_PLCIInterface(plci)))) {
				CAP_DFinitPLCI(plci);
				D3_CRFreeFromCapi (plci, TRUE);
                CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
				MEM_SubFree(NULL, pD3SetupInfo);
                return TRUE;
            }
        }
        else
#endif
        {
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
            if (FV2[CAP_PLCIInterface(plci)] > 1) {
                /*----- Treiber ist f¸r leased line gepatcht -----*/
                BCHAN   BCh;
#if defined(SIP)
				if (GetInterface(cmsg) == SIP_D_CHANNEL) {
					CAP_DFinitPLCI(plci);
					D3_CRFreeFromCapi (plci, TRUE);
					CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
					MEM_SubFree(NULL, pD3SetupInfo);
					return TRUE;
				}
#endif /*--- #if defined(SIP) ---*/
                if (plci > 1)
                {
                    /*--- max. 2 BKan‰le ---*/
                    CAP_DFinitPLCI(plci);
                    D3_CRFreeFromCapi (plci, TRUE);
                    CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
                    MEM_SubFree(NULL, pD3SetupInfo);
                    return TRUE;
                }
                BCh = (pD3SetupInfo->CalledPartyNumber
                    [pD3SetupInfo->CalledPartyNumber[0]] == '1') ? 1 : 0;
                if (SimulateDChanConnect(plci, BCh)) {
					CAP_DFinitPLCI(plci);
					D3_CRFreeFromCapi (plci, TRUE);
                    CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
					MEM_SubFree(NULL, pD3SetupInfo);
                    return TRUE;
                }
            }
            else if ((signed)CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation != -1) {
                /*--- Channel Allocation nach CAPI 2.0 heisst leased line ---*/
                BCHAN   BCh;
#if defined(DTRANSP_OVER_B)
                if ( (CAP_PLCIProtocol(plci)->B2Proto == CAP20_B2_DTranspOverB)
                    && (CAP_PLCIProtocol(plci)->B3Proto == CAP20_B3_Nul)
                   )
                {
                    BCh = ChC_IsDOverBChan;
                }
                else
#endif /* defined(DTRANSP_OVER_B) */
                {
		            BCh = GetFreeBChan(CAP_PLCIInterface(plci), &CAP_PLCIProtocol(plci)->BChannelInformation);
                }
                if (BCh == UNDEF_BCHAN) {
                    CAP_DFinitPLCI(plci);
                    D3_CRFreeFromCapi (plci, TRUE);
                    CONNECT_CONF_INFO(cmsg) = ERR_OutOfPLCI;
                    MEM_SubFree(NULL, pD3SetupInfo);
                    return TRUE;
                }
                if (SimulateDChanConnect(plci, BCh)) {
					CAP_DFinitPLCI(plci);
					D3_CRFreeFromCapi (plci, TRUE);
                    CONNECT_CONF_INFO(cmsg) = ERR_OSResource;
					MEM_SubFree(NULL, pD3SetupInfo);
                    return TRUE;
                }
            }
            else
#endif
            {
                /*--- normal operation ---*/
                
#if defined(TROJA)
#if defined(SIP)
    			if (
#if defined(NT_D_CHANNEL)
                    IsNtChannel(GetInterface(cmsg)) ||
#endif /* #if defined(NT_D_CHANNEL) */
    			    ((GetInterface(cmsg) == SIP_D_CHANNEL) &&
    				((cmsg->CIPValue == CIPVALUE_SIP_NT_SPEECH) ||
                     (cmsg->CIPValue == CIPVALUE_SIP_NT_3_1_KHZ) ||
                     (cmsg->CIPValue == CIPVALUE_SIP_NT_UNRESTRICTED)
                     )))
    		    {
#if !defined (NDEBUG)
                    CA_PRINTF("kein Troja Aufruf\n");
#endif
                } else
#endif /*--- #if defined(SIP) ---*/
				{
					unsigned len;
					BYTE *num;
                    /* die Rufnummer zwischenspeichern */
                    num = cmsg->CalledPartyNumber;
                    len = StructLen(&num);
                    if (len >= TROJA_MAX_NUM_LENGTH) len = TROJA_MAX_NUM_LENGTH - 1;
                    memcpy(CAP_PLCICalledPartyNumber(plci) + 1, num, len);
                    CAP_PLCICalledPartyNumber(plci)[0] = (BYTE)len;
        			SCopy (CAP_PLCICallingPartyNumber(plci), cmsg->CallingPartyNumber, CAP20_ADDRESS_LEN);
					CAP_PLCITROJA_CIPValue(plci) = cmsg->CIPValue;
					CAP_PLCITROJA_Duration(plci) = 1;
					CAP_PLCITROJA_Direction(plci) = TROJA_DIRECTION_ABGEHEND;

                    TrojaResult = TrojaCheckCall(CAP_PLCICalledPartyNumber(plci),
                                       TROJA_DIRECTION_ABGEHEND,
                                       cmsg->ApplId,
                                       cmsg->CIPValue,
                                       plci);
                                       
                    switch (TrojaResult) {
                    case TROJA_RUF_ABLEHNEN:
                        CAP_PLCIState(plci) = CAP_PLCI_STATE_1;
                        MEM_SubFree(NULL, pD3SetupInfo);
#if defined(NT_D_CHANNEL)
            			if (IsNtChannel(GetInterface(cmsg)))
                        {       
                            /* Richtung NT-Mode gibts keine Troja ‹berpr¸fung */
                            //D3N_ForceLocalReleaseInd (plci, D3_REASON_CALLCONTROLSUPERVISION, 0, (ChT_ChannelId)CAP_PLCIDChan(plci));
                        }
                        else
#endif /* #if defined(NT_D_CHANNEL) */
                        {
                            D3_ForceLocalReleaseInd (plci, D3_REASON_CALLCONTROLSUPERVISION, 0, (ChT_ChannelId)CAP_PLCIDChan(plci));
                        }
                        return TRUE;
                        
                    case TROJA_RUF_RUECKFRAGE:
                        TROJA_Enqueue32 (NL_ESTABLISH_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
                        return TRUE;
                        
                    case TROJA_RUF_AKZEPTIEREN:
                        break;
                    }
                }
#endif /* #if defined(TROJA) */
                
                D3_Enqueue32 (NL_ESTABLISH_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
                bD3SetupInfoUsed = TRUE;
            }
        }
        CAP_PLCIState(plci) = CAP_PLCI_STATE_1;
    }
    if (!bD3SetupInfoUsed) {
        MEM_SubFree(NULL, pD3SetupInfo);
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendDisconnectToAppls (_cmsg *msg, PLCI plci, _cword reason) {

    _cmsg       cmsg[1];
    unsigned    i;

    cmsg[0] = *msg;

    assert (CAP_PLCIIsOwned (plci));

    for (i = 0; i < CAP_PLCINumAppls(plci); i++) {
        if (!CAP_PLCIIsOwningAppl (plci, i)) {
            if (!CheckPLCI ( plci,
                             (CAP_PLCISTATE *)VS_DISCONNECT_IND,
                             CAP_PLCIApplIdbyI(plci, i),
                             NULL)
               ) {
                DISCONNECT_IND_HEADER(cmsg,
                CAP_PLCIApplIdbyI(plci, i),
                CAP_MessageNumber++,
                CAP_PLCIAdr(plci));
                DISCONNECT_IND_REASON(cmsg) = reason;
                CAPI_PUT_CMSG (cmsg);
                CAP_PLCIStatebyI(plci, i) = CAP_PLCI_STATE_6;
            }
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void ConnectResp (_cmsg *cmsg, PLCI plci) {
    _cword          RejectCause;
    unsigned        curAppl;
    unsigned        i, NumSignalled;
    BOOL            fMapperIgnore;
    D3_SETUP_INFO   *pD3SetupInfo;
    BOOL            bD3SetupInfoUsed = FALSE;

    if (CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_RESP, cmsg->ApplId, &curAppl)) {
#if defined(SIP)
    	if (CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_ACTIVE_RESP, cmsg->ApplId, &curAppl)) return;
		if ((CONNECT_RESP_REJECT(cmsg) == 0) && (GetInterface(cmsg) == SIP_D_CHANNEL)) {
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
			if (CAPI_ProtocolSetParameter(cmsg, plci, (int)curAppl, TRUE) == 0)
#endif
				{
				pD3SetupInfo = Alloc_D3CAPIParam();
				if (pD3SetupInfo == 0) return;
				SCopy (pD3SetupInfo->ConnectedPartyNumber, cmsg->ConnectedNumber, CAP20_ADDRESS_LEN);
				SCopy (pD3SetupInfo->ConnectedPartySubaddress, cmsg->ConnectedSubaddress, CAP20_SUBADDRESS_LEN);
				SCopy (pD3SetupInfo->LLC, cmsg->LLC, CAP20_LLC_LEN);
				CopyAdditionalInformations(cmsg, pD3SetupInfo);
				D3_Enqueue32 (NL_ACTIVATE_RESP, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
				return;
			}
		}
#endif /*--- #if defined(SIP) ---*/
    	return;
	}
    pD3SetupInfo = Alloc_D3CAPIParam();
    if (pD3SetupInfo == 0) return;

    RejectCause = CONNECT_RESP_REJECT(cmsg);
#if defined(VCOMM2)
    if ((RejectCause == 0) && IsNoVCOMMRessourceAvailable(cmsg, plci)) {
        RejectCause = 3;
    }
#endif
    if (RejectCause == 0) {
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
        if (CAPI_ProtocolSetParameter(cmsg, plci, (int)curAppl, TRUE) == 0)
#endif
            {
            SCopy (pD3SetupInfo->ConnectedPartyNumber, cmsg->ConnectedNumber, CAP20_ADDRESS_LEN);
            SCopy (pD3SetupInfo->ConnectedPartySubaddress, cmsg->ConnectedSubaddress, CAP20_SUBADDRESS_LEN);
            SCopy (pD3SetupInfo->LLC, cmsg->LLC, CAP20_LLC_LEN);
            CopyAdditionalInformations(cmsg, pD3SetupInfo);
            D3_Enqueue32 (NL_ACTIVATE_RESP, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
            bD3SetupInfoUsed = TRUE;
            /*----- damit wird diese Applikation die aktive -----*/
            CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
            CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));
            CAP_PLCIState(plci)     = CAP_PLCI_STATE_4;

#if defined(_transputer) && (! defined(OLDB1NIE))
            assert (CAP_PLCIPreparedNCCI(plci) == 0);
            CAP_PLCIPreparedNCCI(plci) = CA_PREPARE_NCCI(cmsg->ApplId);
#endif
            /*----- jetzt die anderen Disconnect'en -----*/
            SendDisconnectToAppls (cmsg, plci, ERR_AnotherApplicationGotCall);
            return;
        }
        /*----- SelectProtokoll scheitert ?! -----*/
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
        RejectCause = 7;
#endif
    }

    /*----- gibt es noch andere Applikationen, die noch nicht geantwortet haben -----*/
    for (i = 0, NumSignalled = 0; i < CAP_PLCINumAppls(plci); i++) {
        if (!CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_RESP, CAP_PLCIApplIdbyI(plci, i), NULL)) {
            NumSignalled++;
        }
    }

    fMapperIgnore = (RejectCause == 0x1001);
    if (fMapperIgnore) RejectCause = 1;
#if defined (FRITZX) && defined(__linux__) && defined(TROJA)
	if ((RejectCause > 1) && (NumSignalled > 1) && (TrojaCheckApplIDisMaster(cmsg->ApplId) == 0)) {
		RejectCause = 1;
	}
#endif /*--- #if defined (FRITZX) && defined(__linux__) && defined(TROJA) ---*/

    if ((RejectCause > 1) || (NumSignalled == 1)) {
        if ((RejectCause & 0x3480) == 0x3480) RejectCause &= 0x00ff;
        else if (RejectCause > 8) RejectCause = rj_NormalCallClearing;
        pD3SetupInfo->RejCause = (D3REJ) RejectCause;
		CopyAdditionalInformations(cmsg, pD3SetupInfo);
        D3_Enqueue32 (NL_RELEASE_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        bD3SetupInfoUsed = TRUE;
        /*----- damit wird diese Applikation die aktive -----*/
        CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
        CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));
        CAP_PLCIState(plci)     = CAP_PLCI_STATE_5;
        SendDisconnectToAppls (cmsg, plci, ERR_AnotherApplicationGotCall);
    }
    else {
        if (fMapperIgnore) {
            CAP_PLCIStatebyI(plci, curAppl) = CAP_PLCI_STATE_0;
        }
        else {
            DISCONNECT_IND_HEADER(cmsg,
            CAP_PLCIApplIdbyI(plci, curAppl),
            CAP_MessageNumber++,
            CAP_PLCIAdr(plci));
            DISCONNECT_IND_REASON(cmsg) = 0;
            CAPI_PUT_CMSG (cmsg);
            CAP_PLCIStatebyI(plci, curAppl) = CAP_PLCI_STATE_6;
        }
    }
    if (!bD3SetupInfoUsed) {
        MEM_SubFree(NULL, pD3SetupInfo);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FACILITY_AWAKE_REQUEST)
static int MatchAwakeRequestParameter(_cap20_appl *pAppl, D3_INFO *pInfo, int Interface) {
    int x;
    _cstruct p1, p2;
    AwakeRequestParamsT *pParams;

    pParams = &pAppl->AwakeRequestParams[Interface][0];
    /* kein Eintrag im AwakeParams, alles annehmen */
    if (pParams->CalledPartyNumber[0] == 0) return TRUE;
    /* Keine CalledPartyNumber --> kein Match */
    if (pInfo->CalledPartyNumber[0] < 2) return FALSE;
    /* jetzt CalledPartyNumber und CIP vergleichen */
    for (x = 0; x < MAX_FACILITY_AWAKE_PARAMS; x++, pParams++) {
        if (pParams->CalledPartyNumber[0] == 0) break;
    p1 = pParams->CalledPartyNumber + pParams->CalledPartyNumber[0];
    p2 = pInfo->CalledPartyNumber + pInfo->CalledPartyNumber[0];
        /*----- Vergleich vom Ende her -----*/
        while (*p1 == *p2) {
            if (p1 <= pParams->CalledPartyNumber + 2) break;
        if (p2 <= pInfo->CalledPartyNumber + 2) break;
            p1--; p2--;
        }
    if (*p1 == *p2) {
        /* CalledPartyNumber matched, jetzt CIP: ---*/
            if (Message2CIP(pInfo->BC, pInfo->HLC, pParams->CIPmask, NULL) >= 0) {
        /*--- match ! ---*/
        return TRUE;
        }
    }
    }
    return FALSE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CallToApplication(_cap20_appl *pAppl, D3_INFO *pInfo, int Interface) {
    int CIP;
    CIP = Message2CIP (pInfo->BC, pInfo->HLC, pAppl->CIPmask[Interface], NULL);
    if (CIP < 0) return CIP;
#if defined(FACILITY_AWAKE_REQUEST)
    if (!MatchAwakeRequestParameter(pAppl, pInfo, Interface)) return -1;
#endif
    return CIP;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void _ConnectInd (_cmsg *cmsg, PLCI plci, _cword ApplId, _cword CIP, D3_INFO *pInfo, unsigned curAppl) {

    if (!CAP_DAddApplId (plci, ApplId, curAppl)) {
        assert (FALSE);
        return;
    }

    assert (CAP_PLCIApplIdbyI(plci, curAppl) == ApplId);

    CONNECT_IND_HEADER(cmsg,
    CAP_PLCIApplIdbyI(plci, curAppl),
    CAP_MessageNumber++,
    CAP_PLCIAdr(plci));
    CONNECT_IND_CIPVALUE(cmsg) = CIP;
    CONNECT_IND_CALLEDPARTYNUMBER(cmsg) = pInfo->CalledPartyNumber;
    CONNECT_IND_CALLINGPARTYNUMBER(cmsg) = pInfo->CallingPartyNumber;
    CONNECT_IND_CALLEDPARTYSUBADDRESS(cmsg) = pInfo->CalledPartySubaddress;
    CONNECT_IND_CALLINGPARTYSUBADDRESS(cmsg) = pInfo->CallingPartySubaddress;
    CONNECT_IND_CALLINGPARTYSUBADDRESS(cmsg) = pInfo->CallingPartySubaddress;
    CONNECT_IND_BC(cmsg) = pInfo->BC;
    CONNECT_IND_LLC(cmsg) = pInfo->LLC;
    CONNECT_IND_HLC(cmsg) = pInfo->HLC;
    CONNECT_IND_ADDITIONALINFO(cmsg) = CAPI_DEFAULT;
    CONNECT_IND_SECONDCALLINGPARTYNUMBER(cmsg) = pInfo->SecondCallingPartyNumber;

    if (pInfo->KeypadFacility[0] ||
        pInfo->UserUserData[0] ||
        pInfo->FacilityDataArray[0] ||
#if defined (FRITZX) && defined(__linux__)
        pInfo->Display[0] ||
#endif /*--- #if defined (FRITZX) && defined(__linux__) ---*/
        (pInfo->ChannelUsage != cu_UseBChannel)
        ) {
        static BYTE BChannelUsage[3] =  { 2, 0, 0 };
        static BYTE DChannelUsage[3] =  { 2, 1, 0 };
        static BYTE NoChannelUsage[3] = { 2, 2, 0 };

        CONNECT_IND_ADDITIONALINFO(cmsg) = CAPI_COMPOSE;
        CONNECT_IND_KEYPADFACILITY(cmsg) = pInfo->KeypadFacility;
        CONNECT_IND_USERUSERDATA(cmsg) = pInfo->UserUserData;
#if defined (FRITZX) && defined(__linux__)
        if (pInfo->Display[0]) {
			BYTE    *dest;
			USHORT  len;

			len = pInfo->Display[0] + 2; /* + IE-Type und laengenbyte*/

			if ((len + pInfo->FacilityDataArray[0]) < sizeof(pInfo->FacilityDataArray)) {

				dest = pInfo->FacilityDataArray + pInfo->FacilityDataArray[0] + 1;
				*dest = IET_DISPLAY;
				dest++;
				memcpy (dest, pInfo->Display, (len-1));
				pInfo->FacilityDataArray[0] = (BYTE)(pInfo->FacilityDataArray[0] + len);
			}
		}
#endif /*--- #if defined (FRITZX) && defined(__linux__) ---*/
        CONNECT_IND_FACILITYDATAARRAY(cmsg) = pInfo->FacilityDataArray;
        switch (pInfo->ChannelUsage) {
        case cu_UseBChannel:
            CONNECT_IND_BCHANNELINFORMATION(cmsg) = BChannelUsage;
            break;
        case cu_UseDChannel:
            CONNECT_IND_BCHANNELINFORMATION(cmsg) = DChannelUsage;
            break;
        case cu_UseNoChannel:
            CONNECT_IND_BCHANNELINFORMATION(cmsg) = NoChannelUsage;
            break;
        }
    }
    CAPI_PUT_CMSG (cmsg);

    CAP_PLCIStatebyI(plci, curAppl) = CAP_PLCI_STATE_2;
    return;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectInd (_cmsg *cmsg, PLCI plci, D3_INFO *pInfo, int Interface) {
    __ApplsFirstNext    ActAppl[1];
    _cap20_appl         *pAppl;
    unsigned            NumOfApps, ActApplIndex;
#if defined(TROJA)
	int LogCall = 1;
#endif /*--- #if defined(TROJA) ---*/

#if defined(VCOMM1)
    if (CAP_DIsAnyPLCIInUse()) {
        D3_CRFreeFromCapi(plci, FALSE);
        return FALSE;
    }
#endif

    if (pInfo == NULL) {
        D3_CRFreeFromCapi(plci, FALSE);
        return FALSE;
    }

    /*----- Anz. der zu signalisierenden Applikationen feststellen -----*/
    NumOfApps = 0;
    CA_APPLDATA_FIRST(ActAppl);
    for (;;) {
        pAppl = (_cap20_appl *)ActAppl->Buffer;
        if (pAppl->inuse && ((pAppl->CIP = CallToApplication(pAppl, pInfo, Interface)) >= 0)) {
#   if defined(TROJA)
#if defined(SIP)
			if (
#if defined(NT_D_CHANNEL)
                IsNtChannel(GetInterface(cmsg)) ||
#endif
			    ((GetInterface(cmsg) == SIP_D_CHANNEL) &&
				 ((pAppl->CIP == CIPVALUE_SIP_NT_SPEECH) ||
                  (pAppl->CIP == CIPVALUE_SIP_NT_3_1_KHZ) ||
                  (pAppl->CIP == CIPVALUE_SIP_NT_UNRESTRICTED)
                  ))) {
                pAppl->TrojaFlag = 1;
                NumOfApps++;
				LogCall = 0;
			} else
#endif /*--- #if defined(SIP) ---*/
            if (TrojaCheckCall(pInfo->CallingPartyNumber,
                TROJA_DIRECTION_ANKOMMEND,
                pAppl->ApplId,
                pAppl->CIP,
                plci) != TROJA_RUF_ABLEHNEN)
            {
                pAppl->TrojaFlag = 1;
                NumOfApps++;
            }
#   else
            NumOfApps++;
#   endif
        }
        if (CA_APPLDATA_NEXT(ActAppl) == NULL) break;
    }

    ActApplIndex = 0;
    if (NumOfApps) {
        if (!CAP_DInitPLCI(plci, NumOfApps, FALSE, Interface)) {
            D3_CRFreeFromCapi(plci, FALSE);
            return FALSE;
        }

		CAP_PLCIBChan(plci) = UNDEF_BCHAN; /*--- CAP_PLCIBChan(plci) = pInfo->BChan;  wird erst beim DlAktReq gemacht ---*/
#if defined(TROJA)
		SCopy (CAP_PLCICalledPartyNumber(plci), pInfo->CalledPartyNumber, CAP20_ADDRESS_LEN);
		SCopy (CAP_PLCICallingPartyNumber(plci), pInfo->CallingPartyNumber, CAP20_ADDRESS_LEN);
		CAP_PLCITROJA_Duration(plci) = LogCall;
		CAP_PLCITROJA_CIPValue(plci) = 0;
		CAP_PLCITROJA_Direction(plci) = TROJA_DIRECTION_ANKOMMEND;
#endif /* #if defined(TROJA) */

        /*----- jetzt wirklich signalisieren -----*/
        CA_APPLDATA_FIRST(ActAppl);
        for (;;) {
            pAppl = (_cap20_appl *)ActAppl->Buffer;
            if (pAppl->inuse && (pAppl->CIP >= 0)) {
#               if defined(GSM)
                CAP_PLCIIsMobile(plci) = GSM_IsIncommingCallMobile(pInfo->BC, pInfo->LLC);
                CAP_PLCIIsMobile(plci) = GSM_SwitchToPatchMobileMode(CAP_PLCIInterface(plci), CAP_PLCIIsMobile(plci));
#               endif
#   if defined(TROJA)
                if (pAppl->TrojaFlag) {
                    pAppl->TrojaFlag = 0;
					if (CAP_PLCITROJA_CIPValue(plci) < (_cword)pAppl->CIP) {
						CAP_PLCITROJA_CIPValue(plci) = (_cword)pAppl->CIP;
					}
                    _ConnectInd (cmsg, plci, pAppl->ApplId, (_cword)pAppl->CIP, pInfo, ActApplIndex);
                    _InfoInd (cmsg, plci, pInfo, ActApplIndex);
                    ActApplIndex++;
                }
#   else
                _ConnectInd (cmsg, plci, pAppl->ApplId, (_cword)pAppl->CIP, pInfo, ActApplIndex);
                _InfoInd (cmsg, plci, pInfo, ActApplIndex);
                ActApplIndex++;
#   endif
            }
            if (CA_APPLDATA_NEXT(ActAppl) == NULL) break;
        }
    }

    if (ActApplIndex == 0) {
        D3_CRFreeFromCapi(plci, FALSE);
    }

    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ConnectActiveInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param) {

    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_CONNECT_ACTIVE_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;

#if defined(TROJA)
	if (CAP_PLCITROJA_Duration(plci) == 1) CAP_PLCITROJA_Duration(plci) = (CA_MSEC() | 2);
#endif /* #if defined(TROJA) */
    CONNECT_ACTIVE_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, plci);
    if (pD3_D3Param) {
        CONNECT_ACTIVE_IND_CONNECTEDNUMBER(cmsg) = pD3_D3Param->ConnectedPartyNumber;
        CONNECT_ACTIVE_IND_CONNECTEDSUBADDRESS(cmsg) = pD3_D3Param->ConnectedPartySubaddress;
        CONNECT_ACTIVE_IND_LLC(cmsg) = pD3_D3Param->LLC;
    }
    CAP_PLCIState(plci) = CAP_PLCI_STATE_ACT;
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL DisconnectReq (_cmsg *cmsg, PLCI plci) {
    unsigned        curAppl;
    unsigned        i, NumSignalled;
    D3_SETUP_INFO   *pD3SetupInfo;
    BOOL            bD3SetupInfoUsed = FALSE;

    DISCONNECT_CONF_INFO(cmsg) = CheckPLCI(plci, (CAP_PLCISTATE *)VS_DISCONNECT_REQ, cmsg->ApplId, &curAppl);
    if (DISCONNECT_CONF_INFO(cmsg) == ERR_MessageNotSupportedInCurrentState
        && CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6) {
        return FALSE;
    }

    if (CAP_ERROR(DISCONNECT_CONF_INFO(cmsg))) return TRUE;

    /*----- jetzt erst mal die DISCONNECT_CONF zur Anwendung senden -----*/
    pD3SetupInfo = Alloc_D3CAPIParam();
    if (pD3SetupInfo == 0) {
        DISCONNECT_CONF_INFO(cmsg) = ERR_OSResource;
        return TRUE;
    }
    CAPI_PUT_CMSG (cmsg);

    /*----- nun gehts los: Verwaltung der Broadcasts  -----*/
    for (i = 0, NumSignalled = 0; i < CAP_PLCINumAppls(plci); i++) {
        /*----- gibt es Anwendungen, die CONNECT_RESP 'offen' haben? -----*/
        if (!CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_RESP, CAP_PLCIApplIdbyI(plci, i), NULL)) {
            NumSignalled++;
        }
    }
    assert (NumSignalled > 0 || CAP_PLCIIsOwned (plci));
    if (NumSignalled > 1) {
        /*----- lokale DisconnectInd, da noch andere den Call annehmen kînnen -----*/
        DISCONNECT_IND_HEADER(cmsg,
        CAP_PLCIApplIdbyI(plci, curAppl),
        CAP_MessageNumber++,
        CAP_PLCIAdr(plci));
        DISCONNECT_IND_REASON(cmsg) = 0;
        CAP_PLCIStatebyI(plci, curAppl) = CAP_PLCI_STATE_6;
        MEM_SubFree(NULL, pD3SetupInfo);
        return TRUE;
    }

    /*----- der letzte bekommt den PLCI -----*/
    CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
    CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));

#ifdef X31
    if (CAP_PLCIProtocol(plci)->B2Proto == CAP20_B2_LAPD)  {
        CAPI_DEnqueue32 (DL_DEAKT_REQ, plci, CAP_PLCIBChan(plci), CAP_PLCIDChan(plci));
        CAPI_DEnqueue32 (NL_RELEASE_IND, plci, 0, CAP_PLCIDChan(plci));
    }
    else
#endif
    {
        if ( (FV2[CAP_PLCIInterface(plci)] > 1) ||
            (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation != (unsigned)(-1)))
        {
            CAPI_DEnqueue32 (DL_DEAKT_REQ, plci, CAP_PLCIBChan(plci), CAP_PLCIDChan(plci));
            CAPI_DEnqueue32 (NL_RELEASE_IND, plci, 0, CAP_PLCIDChan(plci));
        }
        else
        {
            pD3SetupInfo->RejCause = rj_NormalCallClearing;
            CopyAdditionalInformations(cmsg, pD3SetupInfo);
            D3_Enqueue32 (NL_RELEASE_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
            bD3SetupInfoUsed = TRUE;
        }
    }
    CAP_PLCIState(plci) = CAP_PLCI_STATE_5;
    if (!bD3SetupInfoUsed) {
        MEM_SubFree(NULL, pD3SetupInfo);
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
 * CAP_DoDisconnectResponse aufgerufen von ReleaseFunktion, falls
 * DISCONNECT_RESP 'Åberholt' wird
\*---------------------------------------------------------------------------*/
void CAP_DDoDisconnectResponse(PLCI plci) {
#ifdef X31
    if (CAP_PLCIProtocol(plci)->B2Proto == CAP20_B2_LAPD)  {
        D3_CRFreeFromCapi (plci, TRUE);
    }
    else
#endif
    {
        /*----- falls FV ohne D-Kanal, auch D3 freigeben -----*/
        if ( (FV2[CAP_PLCIInterface(plci)] > 1) ||
            (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation != (unsigned)(-1)))
        {
            D3_CRFreeFromCapi (plci, TRUE);
        }
        else
        {
            D3_CRFreeFromCapi (plci, FALSE);
        }
    }
#if defined(TROJA)
	if ((CAP_PLCITROJA_Duration(plci) > 1UL) && (CAP_PLCIActAppl(plci) != 0)) {
		CAP_PLCITROJA_Duration(plci) = (CA_MSEC() - CAP_PLCITROJA_Duration(plci));
		TrojaLogCall(CAP_PLCICalledPartyNumber(plci),
					   CAP_PLCICallingPartyNumber(plci),
					   CAP_PLCITROJA_Direction(plci),
					   CAP_PLCIApplId(plci),
                       CAP_PLCITROJA_CIPValue(plci),
					   CAP_PLCITROJA_Duration(plci),
					   CAP_PLCIInterface(plci));
		CAP_PLCITROJA_Duration(plci) = 0;
	}
#endif /* #if defined(TROJA) */
    CAP_DFinitPLCI(plci);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DisconnectResp (_cmsg *cmsg, PLCI plci) {
    unsigned curAppl;
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_DISCONNECT_RESP, cmsg->ApplId, &curAppl)) {
        return;
    }
    if (CAP_PLCIIsOwningAppl (plci, curAppl)) {
        CAP_DDoDisconnectResponse(plci);
    }
    else {
        CAP_PLCIStatebyI (plci, curAppl) = CAP_PLCI_STATE_0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void _DisconnectInd (_cmsg *cmsg, PLCI plci, unsigned curAppl, D3_INFO *pInfo) {
    int ReleaseReason;

    DISCONNECT_IND_HEADER (cmsg,
        CAP_PLCIApplIdbyI (plci, curAppl),
        CAP_MessageNumber++,
        CAP_PLCIAdr(plci));

    ReleaseReason = pInfo ? pInfo->ReleaseReason : 0;
    switch (ReleaseReason) {
    case D3_REASON_LAYER1:
    case D3_REASON_LAYER2:
    case D3_REASON_LAYER3:
    case D3_REASON_OTHERAPPLICATION:
    case D3_REASON_CALLCONTROLSUPERVISION:
        DISCONNECT_IND_REASON(cmsg) = (_cword) pInfo->ReleaseReason;
        break;
    case D3_REASON_DISCONNECTFROMNETWORK:
        DISCONNECT_IND_REASON(cmsg) = (_cword) (pInfo->ReleaseCause | D3_REASON_DISCONNECTFROMNETWORK);
        break;
    case 0:
    default:
        DISCONNECT_IND_REASON(cmsg) = 0;
    }
    CAP_PLCIStatebyI(plci, curAppl) = CAP_PLCI_STATE_6;
    CAPI_PUT_CMSG (cmsg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL DisconnectInd (_cmsg *cmsg, PLCI plci, D3_INFO *pInfo) {
    unsigned curAppl, i;

    if (pInfo == (D3_INFO *) -1) pInfo = NULL;
#if defined(TROJA)
	if ((CAP_PLCITROJA_Duration(plci) > 1UL) && (CAP_PLCIActAppl(plci) != 0)) {
		CAP_PLCITROJA_Duration(plci) = (CA_MSEC() - CAP_PLCITROJA_Duration(plci));
		TrojaLogCall(CAP_PLCICalledPartyNumber(plci),
					   CAP_PLCICallingPartyNumber(plci),
					   CAP_PLCITROJA_Direction(plci),
					   CAP_PLCIApplId(plci),
                       CAP_PLCITROJA_CIPValue(plci),
					   CAP_PLCITROJA_Duration(plci),
					   CAP_PLCIInterface(plci));
		CAP_PLCITROJA_Duration(plci) = 0;
	}
#endif /* #if defined(TROJA) */
    if (pInfo && pInfo->EarlyB3) {
        D3_SETUP_INFO *pD3SetupInfo;
        /*--- inband information still available ---*/
        if (IsEarlyB3(plci)) {
            /*--- Nichts tun. Anwendung erh‰lt INFO_INDs ---*/
            /*--- und muﬂ selber abbauen. Falls das Netz REL sendet, ---*/
            /*--- kommt die 'echte' DISCONNECT_IND ---*/
            MEM_SubFree(NULL, pInfo);
            return FALSE;
        }
#if defined(NT_D_CHANNEL)
		if (IsNtChannel(CAP_PLCIInterface(plci))) {       
			/*----- nun gehts los: Verwaltung der Broadcasts  -----*/
		    for (i = 0; i < CAP_PLCINumAppls(plci); i++) {
		        /*----- gibt es Anwendungen, die CONNECT_RESP 'offen' haben und EarlyB3 gesetzt? -----*/
		        if (!CheckPLCI (plci, (CAP_PLCISTATE *)VS_CONNECT_RESP, CAP_PLCIApplIdbyI(plci, i), NULL)) {
					if (CAP_PLCIApplInfoMaskbyI(plci, i) & 0x200) {
						/*--- Nichts tun. Anwendung erh‰lt INFO_INDs ---*/
						/*--- und muﬂ selber abbauen. Falls das Netz REL sendet, ---*/
						/*--- kommt die 'echte' DISCONNECT_IND ---*/
                        MEM_SubFree(NULL, pInfo);
						return FALSE;
					}
		        }
		    }
		}
#endif /* #if defined(NT_D_CHANNEL) */
        /*--- keine EarlyB3 Behandlung durch Anwendung, ---*/
        /*--- also selber abbauen ---*/
        pD3SetupInfo = Alloc_D3CAPIParam();
        if (pD3SetupInfo) {
            int ReleaseReason;
            ReleaseReason = pInfo ? pInfo->ReleaseReason : 0;
            switch (ReleaseReason) {
            case D3_REASON_DISCONNECTFROMNETWORK:
                pD3SetupInfo->RejCause = (_cword) (pInfo->ReleaseCause | D3_REASON_DISCONNECTFROMNETWORK);
                break;
            case 0:
            default:
                pD3SetupInfo->RejCause = rj_NormalCallClearing;
            }
            D3_Enqueue32 (NL_RELEASE_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        }
        MEM_SubFree(NULL, pInfo);
        return FALSE;
    }

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    if (CAPI_BActiv (plci))  {
        assert (CAP_PLCIDiscPending(plci) == NULL);
        CAP_PLCIDiscPending(plci) = pInfo ? pInfo : (D3_INFO *) -1;
        /* DisconnectInd() kommt sp‰ter nochmal */
        return FALSE;
    }
#endif
    assert (CAP_PLCIDiscPending(plci) == NULL);
    for (i = 0; i < CAP_PLCINumAppls(plci); i++) {
        if (!CheckPLCI(plci, (CAP_PLCISTATE *)VS_DISCONNECT_IND, CAP_PLCIApplIdbyI (plci, i), &curAppl)) {
            if (!CAP_PLCIIsOwned (plci)) {
                /*----- irgendeiner bekommt den PLCI -----*/
                CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
                CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));
            }
            _DisconnectInd (cmsg, plci, curAppl, pInfo);
        }
    }
    if (pInfo) MEM_SubFree(NULL, pInfo);
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUSPEND)
static _cword ResumeReq (_cmsg *cmsg) {
    PLCI            plci;
    _cbyte          __far *fpb;
    _cword          len;
    D3_SETUP_INFO   *pD3SetupInfo;
    int             Interface;

    Interface = GetInterface(cmsg);

    plci = D3_CRAllocFromCapi(NO_PLCI, Interface);
    if (plci == NO_PLCI) {
        return ERR_OutOfPLCI;
    }

    if (!CAP_DInitPLCI(plci, 1, TRUE, Interface)) {
        D3_CRFreeFromCapi (plci, TRUE);
        return ERR_OutOfPLCI;
    }
#if defined(TROJA)
	CAP_PLCICalledPartyNumber(plci)[0] = 0;
	CAP_PLCICallingPartyNumber(plci)[0] = 0;
	CAP_PLCITROJA_CIPValue(plci) = 0;
#if defined(SIP)
	if (
#if defined(NT_D_CHANNEL)
		IsNtChannel(GetInterface(cmsg)) ||
#endif /* #if defined(NT_D_CHANNEL) */
		(GetInterface(cmsg) == SIP_D_CHANNEL))
		CAP_PLCITROJA_Duration(plci) = 0;
	else
#endif /*--- #if defined(SIP) ---*/
		CAP_PLCITROJA_Duration(plci) = 1;
	CAP_PLCITROJA_Direction(plci) = TROJA_DIRECTION_ABGEHEND;
#endif /* #if defined(TROJA) */

    if (!CAP_DAddApplId(plci, cmsg->ApplId, 0)) {
        D3_CRFreeFromCapi (plci, TRUE);
        CAP_DFinitPLCI(plci);
        return ERR_IllegalApplicationNumber;
    }
    CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, 0);
    CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, 0));

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    cmsg->BProtocol = CAPI_COMPOSE;
#if defined (FRITZX) && defined(BCHAN_EXTERNAL)
    cmsg->B1protocol = CAP20_B1_EXTERNAL;
    cmsg->B2protocol = CAP20_B2_Nul;
#else
    cmsg->B1protocol = 0;
    cmsg->B2protocol = 0;
#endif
    cmsg->B3protocol = 0;
    cmsg->B1configuration = (_cstruct)"\0";
    cmsg->B2configuration = (_cstruct)"\0";
    cmsg->B3configuration = (_cstruct)"\0";

    CAPI_ProtocolSetParameter(cmsg, plci, -1, TRUE);
#endif

    assert (CAP_PLCIActAppl(plci) != 0);
    assert (CAP_PLCIIsOwned (plci));
    assert (CAP_PLCIIsOwningAppl (plci, 0));

    cmsg->adr.adrPLCI = CAP_PLCIAdr(plci);

    pD3SetupInfo = Alloc_D3CAPIParam();
    if (pD3SetupInfo == 0) {
        return ERR_OSResource;
    }

#if defined(VCOMM1) || defined(VCOMM2)
    if (IsNoRessourceAvailable(cmsg, plci))
    {
        D3_CRFreeFromCapi (plci, TRUE);
        CAP_DFinitPLCI(plci);
        MEM_SubFree(NULL, pD3SetupInfo);
        return ERR_OutOfPLCI;
    }
#endif

    fpb = FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg);
    len = StructLen (&fpb);
    fpb += sizeof(_cword);
    len = StructLen (&fpb);
    SCopy (pD3SetupInfo->CallIdentity, fpb, CAP20_CALLIDENTITY_LEN);
    D3_Enqueue32 (RESUME_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
    CAP_PLCIState(plci) = CAP_PLCI_STATE_RES;
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static BOOL SuppServCheck (_cmsg *cmsg, CAP_PLCISTATE *State, PLCI *pplci, D3_SETUP_INFO **ppInfo) {
    unsigned    curAppl;
    PLCI    plci;
    plci = CAP_GetPLCIFromCmsg(cmsg);
    cmsg->Info = CheckPLCI(plci, State, cmsg->ApplId, &curAppl);
    if ((cmsg->Info == ERR_MessageNotSupportedInCurrentState)
        && (CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6)) {
        return FALSE;
    }
    *pplci = plci;
    *ppInfo = NULL;
    if (CAP_ERROR(cmsg->Info)) return TRUE;
    *ppInfo = Alloc_D3CAPIParam();
    if (*ppInfo == 0) cmsg->Info = ERR_OSResource;
    return TRUE;
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES) || defined(SIP)
static D3_SupplServiceSETUP_INFO *SuppServInit(_cmsg *cmsg, D3_SupplServiceTyp D3SupplServiceTyp, int Operation) {

    D3_SupplServiceSETUP_INFO   *pD3SupplServiceSetupInfo;

    pD3SupplServiceSetupInfo = (D3_SupplServiceSETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceSETUP_INFO) );
    if (pD3SupplServiceSetupInfo == 0) {
        cmsg->Info = ERR_OSResource;
        return NULL;
    }
	memset( pD3SupplServiceSetupInfo, 0, sizeof(D3_SupplServiceSETUP_INFO));

    cmsg->Info = 0;
    pD3SupplServiceSetupInfo->SupplServiceTyp = D3SupplServiceTyp;
    switch (D3SupplServiceTyp) {
    case TypCF:
        pD3SupplServiceSetupInfo->SupplServiceInfo.CFInfo.Operation = (enum _CFOperations)Operation;
        pD3SupplServiceSetupInfo->SupplServiceInfo.CFInfo.ApplId = cmsg->ApplId;
        break;
    case TypCCBS:
        pD3SupplServiceSetupInfo->SupplServiceInfo.CCBSInfo.Operation = (enum _CCBSOperations)Operation;
        pD3SupplServiceSetupInfo->SupplServiceInfo.CCBSInfo.ApplId = cmsg->ApplId;
        break;
    case TypMWI:
        pD3SupplServiceSetupInfo->SupplServiceInfo.MWIInfo.Operation = (enum _MWIOperations)Operation;
        pD3SupplServiceSetupInfo->SupplServiceInfo.MWIInfo.ApplId = cmsg->ApplId;
        break;
    case TypMCID:
        pD3SupplServiceSetupInfo->SupplServiceInfo.MCIDInfo.Operation = (enum _MCIDOperations)Operation;
        pD3SupplServiceSetupInfo->SupplServiceInfo.MCIDInfo.ApplId = cmsg->ApplId;
        break;
    case TypCCNR:
        pD3SupplServiceSetupInfo->SupplServiceInfo.CCNRInfo.Operation = (enum _CCNROperations)Operation;
        pD3SupplServiceSetupInfo->SupplServiceInfo.CCNRInfo.ApplId = cmsg->ApplId;
        break;
    default:
        assert(0 == 1);
        return NULL;
    }
    return pD3SupplServiceSetupInfo;
}
#endif
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if (defined (SUPPL_SERVICES) && defined (NT_D_CHANNEL)) || defined(SIP)
static D3_SupplServiceINFO *SuppServInit_NT(_cmsg *cmsg, D3_SupplServiceTyp D3SupplServiceTyp, int Operation) {

    D3_SupplServiceINFO   *pSSI;

    pSSI = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
    if (pSSI == 0) {
        cmsg->Info = ERR_OSResource;
        return NULL;
    }
	memset( pSSI, 0, sizeof(D3_SupplServiceINFO));

    cmsg->Info = 0;
    pSSI->SupplServiceTyp = D3SupplServiceTyp;
    switch (D3SupplServiceTyp) {
    case TypCF:
        pSSI->SupplServiceInfo.CFInfo.Operation = (enum _CFOperations)Operation;
        pSSI->SupplServiceInfo.CFInfo.ApplId = cmsg->ApplId;
        break;
    case TypCCBS:
        pSSI->SupplServiceInfo.CCBSInfo.Operation = (enum _CCBSOperations)Operation;
        pSSI->SupplServiceInfo.CCBSInfo.ApplId = cmsg->ApplId;
        break;
    case TypMWI:
        pSSI->SupplServiceInfo.MWIInfo.Operation = (enum _MWIOperations)Operation;
        pSSI->SupplServiceInfo.MWIInfo.ApplId = cmsg->ApplId;
        break;
    case TypMCID:
        pSSI->SupplServiceInfo.MCIDInfo.Operation = (enum _MCIDOperations)Operation;
        pSSI->SupplServiceInfo.MCIDInfo.ApplId = cmsg->ApplId;
        break;
    case TypCCNR:
        pSSI->SupplServiceInfo.CCNRInfo.Operation = (enum _CCNROperations)Operation;
        pSSI->SupplServiceInfo.CCNRInfo.ApplId = cmsg->ApplId;
        break;
    default:
        assert(0 == 1);
        return NULL;
    }
    return pSSI;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static int CopyElems (_cstruct Parameter, char *format, ...) {
    va_list marker;
    _cword      structlen, actpos;
    unsigned char   *b;
    _cword          *w;
    _cdword         *d;
    int         len, maxlen, orglen;


    structlen = (_cword) *Parameter;
    if (structlen == 0) return 0;

    Parameter += 1;

    if (structlen == 0xff) {
        structlen = (_cword)EXTRACT_WORD(Parameter);
        Parameter += sizeof (_cword);
    }

    actpos = 0;
    va_start(marker, format);
    while (*format) {
        switch (*format) {
        case 'b':
            if ((actpos + sizeof(_cbyte)) > structlen) return -1;
            b = va_arg(marker, _cbyte *);
            *b = *(Parameter + actpos);
            actpos += sizeof (_cbyte);
            break;
        case 'w':
            if ((actpos + sizeof(_cword)) > structlen) return -1;
            w = va_arg(marker, _cword *);
            *w = (_cword)EXTRACT_WORD(Parameter + actpos);
            actpos += sizeof (_cword);
            break;
        case 'd':
            if ((actpos + sizeof(_cdword)) > structlen) return -1;
            d = va_arg(marker, _cdword *);
            *d = EXTRACT_DWORD(Parameter + actpos);
            actpos += sizeof (_cdword);
            break;
        case 's':
            maxlen = (int) va_arg(marker, int);
            b = va_arg(marker, unsigned char *);
            if ((actpos + sizeof(_cbyte)) > structlen) return -1;
            if (Parameter[actpos] == 0xff) {
                if ((actpos + sizeof(_cbyte)+sizeof(_cword)) > structlen) return -1;
                orglen = EXTRACT_WORD(Parameter+actpos+1) + 3;
                if ((actpos + orglen) > structlen) return -1;
                len = (int) min(orglen, maxlen);
                if (len < 258) {
                    b[0] = (unsigned char)min(len-1, 254);
                    _fmemcpy (b+1, Parameter + actpos + 3, min(len-1,254));
                }
                else {
                    _fmemcpy (b, Parameter + actpos, len);
                    if (len < orglen) {
                        SET_WORD (b+1, (_cword)(len-3));
                    }
                }
            }
            else {
                orglen = Parameter[actpos] + 1;
                if ((actpos + orglen) > structlen) return -1;
                len = (int) min(orglen, maxlen);
                _fmemcpy (b, Parameter + actpos, len);
                if (len < orglen) b[0] = (unsigned char) (len - 1);
            }
            actpos = (_cword) (actpos + orglen);
            break;
        }
        format++;
    }
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(CCBS)
static _cword FacilityCCBSCall(_cmsg *cmsg, _cstruct fpb) {
    BYTE        CCBSReference;
    unsigned    len;
    _cstruct    fpbLimit;
    _cstruct    cont;

    len = StructLen (&fpb);
    fpbLimit = fpb + len;

    if ((fpb + sizeof(_cword) + sizeof(_cdword)) > fpbLimit) goto IllegalCoding;
    CCBSReference = (BYTE)EXTRACT_WORD(fpb);
    fpb += sizeof(_cword);
    if ( CCBSReference > 127 ) goto IllegalCoding;
    cmsg->CIPValue = (_cword)EXTRACT_DWORD(fpb);
    fpb += sizeof(_cdword);
    len = StructLen(&fpb);
    if (len != 0) {
        cont = fpb + len; /* Merker hinter struct, falls neue Parameter hinzukommen */
        if ( (fpb + 3*sizeof(_cword)) > fpbLimit) goto IllegalCoding;
        cmsg->B1protocol = (_cword)EXTRACT_WORD(fpb); fpb += sizeof(_cword);
        cmsg->B2protocol = (_cword)EXTRACT_WORD(fpb); fpb += sizeof(_cword);
        cmsg->B3protocol = (_cword)EXTRACT_WORD(fpb); fpb += sizeof(_cword);
        cmsg->B1configuration = fpb; fpb += *fpb + 1;
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->B2configuration = fpb; fpb += *fpb + 1;
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->B3configuration = fpb; fpb += *fpb + 1;
        fpb = cont; /* Falls noch unbekannte Parameter folgen werden die hier ¸bersprungen */
    }
    if (fpb > fpbLimit) goto IllegalCoding;
    cmsg->BC = fpb; fpb += *fpb + 1;
    if (fpb > fpbLimit) goto IllegalCoding;
    cmsg->LLC = fpb; fpb += *fpb + 1;
    if (fpb > fpbLimit) goto IllegalCoding;
    cmsg->HLC = fpb; fpb += *fpb + 1;
    if (fpb > fpbLimit) goto IllegalCoding;
    len = StructLen(&fpb);
    if (len != 0) {
        cont = fpb + len; /* Merker hinter struct, falls neue Parameter hinzukommen */
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->BChannelinformation = fpb; fpb += *fpb + 1;
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->Keypadfacility = fpb; fpb += *fpb + 1;
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->Useruserdata = fpb; fpb += *fpb + 1;
        if (fpb > fpbLimit) goto IllegalCoding;
        cmsg->Facilitydataarray = fpb;
        fpb = cont; /* Falls noch unbekannte Parameter folgen werden die hier ¸bersprungen */
    }
    DoConnect(cmsg, CCBSReference);
    return cmsg->Info;
IllegalCoding:
    cmsg->Info = ERR_IllegalMessageParameterCoding;
    return ERR_SupplServicesNotSupported;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(CCBS) || defined(SIP)
static _cword FacilityCCBS(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceSETUP_INFO *pSSSI;
    D3_CCBSSETUPINFO    *pCCBSInfo;

    switch (function) {
    case 0x800E:  /*----- CCBS status -----*/
        pSSSI = SuppServInit(cmsg, TypCCBS, CCBSStatusRequest);
        pCCBSInfo = &pSSSI->SupplServiceInfo.CCBSInfo;
        if (pCCBSInfo == NULL) break;
        if (CopyElems (fpb, "w",
                &pCCBSInfo->CCBSStatusReport
                )
            ) goto IllegalCoding;
        break;
    case 0x0F:  /*----- CCBS request -----*/
        pSSSI = SuppServInit(cmsg, TypCCBS, CCBSRequest);
        pCCBSInfo = &pSSSI->SupplServiceInfo.CCBSInfo;
        if (pCCBSInfo == NULL) break;
        if (CopyElems (fpb, "dw",
                &pCCBSInfo->FacilityHandle,
                &pCCBSInfo->CCBSCallLinkageID
                )
            ) goto IllegalCoding;
        break;
    case 0x10:  /*----- CCBS deactivate -----*/
        pSSSI = SuppServInit(cmsg, TypCCBS, CCBSDeactivate);
        pCCBSInfo = &pSSSI->SupplServiceInfo.CCBSInfo;
        if (pCCBSInfo == NULL) break;
        if (CopyElems (fpb, "dw",
                &pCCBSInfo->FacilityHandle,
                &pCCBSInfo->CCBSReference
                )
            ) goto IllegalCoding;
        break;
    case 0x11:  /*----- CCBS interrogate -----*/
        pSSSI = SuppServInit(cmsg, TypCCBS, CCBSInterrogate);
        pCCBSInfo = &pSSSI->SupplServiceInfo.CCBSInfo;
        if (pCCBSInfo == NULL) break;
        if (CopyElems (fpb, "dws",
                &pCCBSInfo->FacilityHandle,
                &pCCBSInfo->CCBSReference,
                sizeof(pCCBSInfo->FacilityPartyNumber),
                pCCBSInfo->FacilityPartyNumber
                )
            ) goto IllegalCoding;
        break;
    case 0x12: /*----- CCBS call -----*/
        return FacilityCCBSCall(cmsg, fpb);
    default:
        return ERR_SupplServicesNotSupported;
IllegalCoding:
        MEM_SubFree (NULL, pSSSI);
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (
        SUPPLSERVICE_REQ,
        D3_MAX_PLCI + GetInterface(cmsg),
        QUEUE_Ptr2Param(pSSSI),
        GetD3Interface(cmsg)
        );
    return 0;
}
#endif

#if defined (CCBS_NT) || defined(SIP)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword FacilityCCBS_NT(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceINFO *SSI;
    D3_CCBSINFO         *CCBSInfo;
    _cword              worddummy;
	unsigned			SipFlag = 0;
    PLCI plci = NO_PLCI;

	if (GetInterface(cmsg) == SIP_D_CHANNEL)
		SipFlag = 0x4000;
    switch (function) {
    case 0x400f:  /*----- CCBS request -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSRequest | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wdww",
                &CCBSInfo->SuppServReason,
                &CCBSInfo->FacilityHandle,
                &CCBSInfo->CCBSRecallMode,
                &CCBSInfo->CD[0].CCBSReference
                )
            ) goto IllegalCoding;
        break;
    case 0x4010:  /*----- CCBS deactivate -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSDeactivate | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wd",
                &CCBSInfo->SuppServReason,
                &CCBSInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;
    case 0x4011: { /*----- CCBS interrogate -----*/
        unsigned      u, slen, IntResultLen;
        unsigned char *p, *CallDetail, *ende;
       
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSInterrogate | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;              
        if (CopyElems (fpb, "wdw",
                &CCBSInfo->SuppServReason,
                &CCBSInfo->FacilityHandle,
                &CCBSInfo->CCBSRecallMode
                )
            ) goto IllegalCoding;
        p = fpb;
        slen = StructLen(&p); /* Interrogate Parameters Struct */
        p += 2 + 4 + 2; /* Interrogate Response Struct */
        slen = StructLen(&p); /* erstes Element der Liste */
        ende = p + slen;
        CallDetail = p; /* Pointer merken f¸r Kopiervorgang */
        CCBSInfo->CDcount = 0;
        while (p < ende) {
            CCBSInfo->CDcount++;
            slen = StructLen(&p);
            p += slen;
        }
        if (CCBSInfo->CDcount > 0) {
            for (u = 0; u < CCBSInfo->CDcount; u++) {
                IntResultLen = StructLen(&CallDetail);
                p = CallDetail;
                CCBSInfo->CD[u].CCBSReference = EXTRACT_WORD(p);
                p += 2;
                /* was mit der CIPvalue anfangen ? */
                //CCBSInfo->CD[u].Procedure = EXTRACT_WORD(p);
                p += 2;
                SCopy(CCBSInfo->CD[u].BC, p, CAP20_BC_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(CCBSInfo->CD[u].LLC, p, CAP20_LLC_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(CCBSInfo->CD[u].HLC, p, CAP20_HLC_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(CCBSInfo->CD[u].FacilityPartyNumberOfB, p, CAP20_ETSIPARTYNUMBER_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(CCBSInfo->CD[u].FacilityPartySubaddressOfB, p, CAP20_ETSIPARTYSUBADDRESS_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(CCBSInfo->CD[u].InitiatorPartySubaddressOfA, p, CAP20_ETSIPARTYSUBADDRESS_LEN);
                CallDetail += IntResultLen;
            }
        }
        break;    
    }
    case 0x4012:  /*----- CCBS call -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSCall | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
		plci = CAP_GetPLCIFromCmsg(cmsg);
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "w",
                &CCBSInfo->SuppServReason
                )
            ) goto IllegalCoding;
        break;
    case 0xc00d:  /*----- CCBS erase call linkage id -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, EraseCallLinkageID | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wss",
                &CCBSInfo->CCBSCallLinkageID,
                sizeof(CCBSInfo->CalledPartyNumber),
                CCBSInfo->CalledPartyNumber,
                sizeof(CCBSInfo->CalledPartySubaddress),
                CCBSInfo->CalledPartySubaddress
                )
            ) goto IllegalCoding;
        break;
    case 0xc00e:  /*----- CCBS status -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSStatusRequest | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wwwsssss",
                &CCBSInfo->CCBSRecallMode,
                &CCBSInfo->CD[0].CCBSReference,                     
/* TODO: CIPvalue in BC/LLC/HLC umwandeln ? */                
                &worddummy, /* CIPvalue, ist in BC/LLC/HLC enthalten */
                sizeof(CCBSInfo->CD[0].BC),
                &CCBSInfo->CD[0].BC,
                sizeof(CCBSInfo->CD[0].LLC),
                &CCBSInfo->CD[0].LLC,
                sizeof(CCBSInfo->CD[0].HLC),
                &CCBSInfo->CD[0].HLC,
                sizeof(CCBSInfo->CalledPartyNumber),
                CCBSInfo->CalledPartyNumber,
                sizeof(CCBSInfo->CalledPartySubaddress),
                CCBSInfo->CalledPartySubaddress
                )
            ) goto IllegalCoding;
        break;
    case 0xc00f:  /*----- CCBS remote user free -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSRemoteUserFree | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wwwsssssss",
                &CCBSInfo->CCBSRecallMode,
                &CCBSInfo->CD[0].CCBSReference,                     
/* TODO: CIPvalue in BC/LLC/HLC umwandeln ? */                
                &worddummy, /* CIPvalue, ist in BC/LLC/HLC enthalten */
                sizeof(CCBSInfo->CD[0].BC),
                &CCBSInfo->CD[0].BC,
                sizeof(CCBSInfo->CD[0].LLC),
                &CCBSInfo->CD[0].LLC,
                sizeof(CCBSInfo->CD[0].HLC),
                &CCBSInfo->CD[0].HLC,
                sizeof(CCBSInfo->CalledPartyNumber),
                CCBSInfo->CalledPartyNumber,
                sizeof(CCBSInfo->CalledPartySubaddress),
                CCBSInfo->CalledPartySubaddress,
                sizeof(CCBSInfo->CD[0].FacilityPartyNumberOfB),
                &CCBSInfo->CD[0].FacilityPartyNumberOfB,
                sizeof(CCBSInfo->CD[0].FacilityPartySubaddressOfB),
                &CCBSInfo->CD[0].FacilityPartySubaddressOfB
                )
            ) goto IllegalCoding;
        break;
    case 0xc010:  /*----- CCBS b-free -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSBFree | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wwwsssssss",
                &CCBSInfo->CCBSRecallMode,
                &CCBSInfo->CD[0].CCBSReference,                     
/* TODO: CIPvalue in BC/LLC/HLC umwandeln ? */                
                &worddummy, /* CIPvalue, ist in BC/LLC/HLC enthalten */
                sizeof(CCBSInfo->CD[0].BC),
                &CCBSInfo->CD[0].BC,
                sizeof(CCBSInfo->CD[0].LLC),
                &CCBSInfo->CD[0].LLC,
                sizeof(CCBSInfo->CD[0].HLC),
                &CCBSInfo->CD[0].HLC,
                sizeof(CCBSInfo->CalledPartyNumber),
                CCBSInfo->CalledPartyNumber,
                sizeof(CCBSInfo->CalledPartySubaddress),
                CCBSInfo->CalledPartySubaddress,
                sizeof(CCBSInfo->CD[0].FacilityPartyNumberOfB),
                &CCBSInfo->CD[0].FacilityPartyNumberOfB,
                sizeof(CCBSInfo->CD[0].FacilityPartySubaddressOfB),
                &CCBSInfo->CD[0].FacilityPartySubaddressOfB
                )
            ) goto IllegalCoding;
        break;
    case 0xc011:  /*----- CCBS erase -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSErase | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "wwwwsssssss",
                &CCBSInfo->CCBSRecallMode,
                &CCBSInfo->CD[0].CCBSReference,                     
/* TODO: CIPvalue in BC/LLC/HLC umwandeln ? */                
                &CCBSInfo->CCBSEraseReason,
                &worddummy, /* CIPvalue, ist in BC/LLC/HLC enthalten */
                sizeof(CCBSInfo->CD[0].BC),
                &CCBSInfo->CD[0].BC,
                sizeof(CCBSInfo->CD[0].LLC),
                &CCBSInfo->CD[0].LLC,
                sizeof(CCBSInfo->CD[0].HLC),
                &CCBSInfo->CD[0].HLC,
                sizeof(CCBSInfo->CalledPartyNumber),
                CCBSInfo->CalledPartyNumber,
                sizeof(CCBSInfo->CalledPartySubaddress),
                CCBSInfo->CalledPartySubaddress,
                sizeof(CCBSInfo->CD[0].FacilityPartyNumberOfB),
                &CCBSInfo->CD[0].FacilityPartyNumberOfB,
                sizeof(CCBSInfo->CD[0].FacilityPartySubaddressOfB),
                &CCBSInfo->CD[0].FacilityPartySubaddressOfB
                )
            ) goto IllegalCoding;
        break;
    case 0xc012:  /*----- CCBS stop alerting -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CCBSStopAlerting | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "w",
                &CCBSInfo->CD[0].CCBSReference
                )
            ) goto IllegalCoding;
        break;
    case 0xc013:  /*----- CCBS info retain -----*/
        SSI = SuppServInit_NT(cmsg, TypCCBS, CallInfoRetain | SipFlag);
        CCBSInfo = &SSI->SupplServiceInfo.CCBSInfo;
		plci = CAP_GetPLCIFromCmsg(cmsg);
        if (CCBSInfo == NULL) break;
        if (CopyElems (fpb, "w",
                &CCBSInfo->CCBSCallLinkageID
                )
            ) goto IllegalCoding;
        break;
    default:
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (
        SUPPLSERVICE_REQ,
        (plci == NO_PLCI ? (signed)(D3_MAX_PLCI + GetInterface(cmsg)) : plci),
        QUEUE_Ptr2Param(SSI),
        GetD3Interface(cmsg)
        );
    return 0;

IllegalCoding:
    MEM_SubFree (NULL, SSI);
    return ERR_SupplServicesNotSupported;
}
#endif /* #if defined (CCBS_NT) */






/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(CCNR)
static _cword FacilityCCNR(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceSETUP_INFO *pSSSI;
    D3_CCNRSETUPINFO    *pCCNRInfo;

    switch (function) {
    case 0x0015:  /*----- CCNR request -----*/
        pSSSI = SuppServInit(cmsg, TypCCNR, CCNRRequest);
        pCCNRInfo = &pSSSI->SupplServiceInfo.CCNRInfo;
        if (pCCNRInfo == NULL) break;
        if (CopyElems (fpb, "dw",
                &pCCNRInfo->FacilityHandle,
                &pCCNRInfo->CCBSCallLinkageID
                )
            ) goto IllegalCoding;
        break;
    case 0x0016:  /*----- CCNR interrogate -----*/
        pSSSI = SuppServInit(cmsg, TypCCNR, CCNRInterrogate);
        pCCNRInfo = &pSSSI->SupplServiceInfo.CCNRInfo;
        if (pCCNRInfo == NULL) break;
        if (CopyElems (fpb, "dws",
                &pCCNRInfo->FacilityHandle,
                &pCCNRInfo->CCBSReference,
                sizeof(pCCNRInfo->FacilityPartyNumber),
                pCCNRInfo->FacilityPartyNumber
                )
            ) goto IllegalCoding;
        break;
    default:
        return ERR_SupplServicesNotSupported;
IllegalCoding:
        MEM_SubFree (NULL, pSSSI);
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (
        SUPPLSERVICE_REQ,
        D3_MAX_PLCI + GetInterface(cmsg),
        QUEUE_Ptr2Param(pSSSI),
        GetD3Interface(cmsg)
        );
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (CF)
static _cword FacilityCF(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceSETUP_INFO *pSSSI;
    D3_CFSETUPINFO  *pCFInfo;
    PLCI            plci;
    unsigned        curAppl;
#if defined(TROJA)    
    unsigned        TrojaResult;
#endif    

    switch (function) {
    case 0x09:  /*----- CF activate -----*/
        pSSSI = SuppServInit(cmsg, TypCF, CFActivationDiversion);
        pCFInfo = &pSSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "dwwsss",
                &pCFInfo->FacilityHandle,
                &pCFInfo->TypeOfCallForwarding,
                &pCFInfo->BasicService,
                sizeof(pCFInfo->ServedUserNumber),
                pCFInfo->ServedUserNumber,
                sizeof(pCFInfo->ForwardedToNumber),
                pCFInfo->ForwardedToNumber,
                sizeof(pCFInfo->ForwardedToSubaddress),
                pCFInfo->ForwardedToSubaddress
                )
            ) goto IllegalCoding;
#if defined(TROJA)
        plci = CAP_GetPLCIFromCmsg(cmsg);
        TrojaResult = TrojaCheckCall(pCFInfo->ForwardedToNumber,
                           TROJA_DIRECTION_CALLFORWARDING,
                           cmsg->ApplId,
                           0/* CIP Value */,
                           plci);
                           
        switch (TrojaResult) {
        case TROJA_RUF_AKZEPTIEREN:
            break;
            
        case TROJA_RUF_ABLEHNEN:
            MEM_SubFree (NULL, pSSSI);
            return ERR_CallControlSupervision;
            
        case TROJA_RUF_RUECKFRAGE:
            pCFInfo->MsgNumber = cmsg->Messagenumber; /* f¸r Troja benˆtigt */
            pCFInfo->Controller = cmsg->adr.adrController; /* f¸r Troja benˆtigt */
            TROJA_Enqueue32 (SUPPLSERVICE_REQ, D3_MAX_PLCI + GetInterface(cmsg), QUEUE_Ptr2Param(pSSSI), GetD3Interface(cmsg));
            return DoNotSendConfirmation;
        }
#endif /*--- #if defined(TROJA) ---*/
        break;
    case 0x0a:  /*----- CF deactivate -----*/
        pSSSI = SuppServInit(cmsg, TypCF, CFDeactivationDiversion);
        pCFInfo = &pSSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "dwws",
                &pCFInfo->FacilityHandle,
                &pCFInfo->TypeOfCallForwarding,
                &pCFInfo->BasicService,
                sizeof(pCFInfo->ServedUserNumber),
                pCFInfo->ServedUserNumber
                )
            ) goto IllegalCoding;
        break;
    case 0x0b:  /*----- CF interrogate parameters -----*/
        pSSSI = SuppServInit(cmsg, TypCF, CFInterrogationDiversion);
        pCFInfo = &pSSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "dwws",
                &pCFInfo->FacilityHandle,
                &pCFInfo->TypeOfCallForwarding,
                &pCFInfo->BasicService,
                sizeof(pCFInfo->ServedUserNumber),
                pCFInfo->ServedUserNumber
                )
            ) goto IllegalCoding;
        break;
    case 0x0c:  /*----- CF interrogate numbers -----*/
        pSSSI = SuppServInit(cmsg, TypCF, CFInterrogateServedUserNumbers);
        pCFInfo = &pSSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "d",
                &pCFInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;
    case 0x0d:  /*----- CF call deflection -----*/
        plci = CAP_GetPLCIFromCmsg(cmsg);
        cmsg->Info = CheckPLCI(plci, (CAP_PLCISTATE *)VS_CF_CALL_DEFLECTION_REQ, cmsg->ApplId, &curAppl);
        if (cmsg->Info) return ERR_SupplServicesNotSupported;
        pSSSI = SuppServInit(cmsg, TypCF, CFCallDeflection);
        pCFInfo = &pSSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wss",
                &pCFInfo->PresentationAllowed,
                sizeof(pCFInfo->ForwardedToNumber),
                pCFInfo->ForwardedToNumber,
                sizeof(pCFInfo->ForwardedToSubaddress),
                pCFInfo->ForwardedToSubaddress
                )
            ) goto IllegalCoding;

#if defined(TROJA)
        TrojaResult = TrojaCheckCall(pCFInfo->ForwardedToNumber,
                           TROJA_DIRECTION_CALLFORWARDING,
                           cmsg->ApplId,
                           0/* CIP Value */,
                           plci);
        switch (TrojaResult) {
        case TROJA_RUF_ABLEHNEN:
            MEM_SubFree (NULL, pSSSI);
            return ERR_CallControlSupervision;
            
        case TROJA_RUF_RUECKFRAGE:
            pCFInfo->MsgNumber = cmsg->Messagenumber; /* f¸r Troja benˆtigt */
            pCFInfo->Controller = cmsg->adr.adrController; /* f¸r Troja benˆtigt */
            TROJA_Enqueue32 (SUPPLSERVICE_REQ, plci, QUEUE_Ptr2Param(pSSSI), CAP_PLCIDChan(plci));
            return DoNotSendConfirmation;
            
        case TROJA_RUF_AKZEPTIEREN:
            break;
        }
#endif /*--- #if defined(TROJA) ---*/
        D3_Enqueue32 (SUPPLSERVICE_REQ, plci, QUEUE_Ptr2Param(pSSSI), CAP_PLCIDChan(plci));

        /*----- damit wird diese Applikation die aktive -----*/
        CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
        CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));
        /*--- CAP_PLCIState(plci)     = CAP_PLCI_STATE_5; ---*/ /* SvenT: wir bleiben im STATE2 */
        /*----- jetzt die eventuell anderen Disconnect'en -----*/
        SendDisconnectToAppls(cmsg, plci, ERR_AnotherApplicationGotCall);

        return 0;

    default:
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (
        SUPPLSERVICE_REQ,
        D3_MAX_PLCI + GetInterface(cmsg),
        QUEUE_Ptr2Param(pSSSI),
        GetD3Interface(cmsg)
        );
    return 0;

IllegalCoding:
    MEM_SubFree (NULL, pSSSI);
    return ERR_SupplServicesNotSupported;
}
#endif


#if defined (CF_NT) || defined(SIP)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword FacilityCF_NT(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceINFO *pSSI;
    D3_CFINFO           *pCFInfo;
    PLCI                plci;

    switch (function) {
    case 0x4009:  /*----- CF activate -----*/
        pSSI = SuppServInit_NT(cmsg, TypCF, CFActivationDiversion);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wd",
                &pCFInfo->SuppServReason,
                &pCFInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;
    case 0x400a:  /*----- CF deactivate -----*/
        pSSI = SuppServInit_NT(cmsg, TypCF, CFDeactivationDiversion);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wd",
                &pCFInfo->SuppServReason,
                &pCFInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;
    case 0x400b: { /*----- CF interrogate parameters -----*/
        unsigned      u, slen, IntResultLen;
        unsigned char *p, *IntResult, *ende;
        
        pSSI = SuppServInit_NT(cmsg, TypCF, CFInterrogationDiversion);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;              
        p = fpb;
        slen = StructLen(&p); /* Interrogate Parameters Struct */
        p += 2 + 4; /* Interrogate Response Struct */
        slen = StructLen(&p); /* erstes Element der Liste */
        ende = p + slen;
        IntResult = p; /* Pointer merken f¸r Kopiervorgang */
        pCFInfo->IntResultCount = 0;
        while (p < ende) {
            pCFInfo->IntResultCount++;
            slen = StructLen(&p);
            p += slen;
        }
        if (pCFInfo->IntResultCount > 0) {
            pCFInfo->IntResult = (D3_CFINTRESULT *)MEM_SubAlloc(NULL, sizeof(D3_CFINTRESULT) * pCFInfo->IntResultCount);
            if (pCFInfo->IntResult == NULL) break;
            for (u = 0; u < (unsigned)pCFInfo->IntResultCount; u++) {
                IntResultLen = StructLen(&IntResult);
                p = IntResult;
                pCFInfo->IntResult[u].Procedure = EXTRACT_WORD(p);
                p += 2;
                pCFInfo->IntResult[u].BasicService = EXTRACT_WORD(p);
                p += 2;
                SCopy(pCFInfo->IntResult[u].ServedUserNumber, p, CAP20_FACILITYPN_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(pCFInfo->IntResult[u].ForwardedToNumber, p, CAP20_FACILITYPN_LEN);
                slen = StructLen(&p);
                p += slen;
                SCopy(pCFInfo->IntResult[u].ForwardedToSubaddress, p, CAP20_SUBADDRESS_LEN);
                IntResult += IntResultLen;
            }
        }
        if (CopyElems (fpb, "wd",
                &pCFInfo->SuppServReason,
                &pCFInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;    
    }
    case 0x400c: { /*----- CF interrogate numbers -----*/
        unsigned      u, slen;
        unsigned char *p, *liste, *ende;
        
        pSSI = SuppServInit_NT(cmsg, TypCF, CFInterrogateServedUserNumbers);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;                     
        p = fpb;
        slen = StructLen(&p); /* Interrogate Numbers Struct */
        p += 2 + 4; /* Served User Numbers Struct */
        slen = StructLen(&p); /* erstes Element der Liste */
        ende = p + slen;
        liste = p; /* Pointer merken f¸r Kopiervorgang */
        pCFInfo->ServedUserNumberCount = 0;
        while (p < ende) {
            pCFInfo->ServedUserNumberCount++;
            slen = StructLen(&p);
            p += slen;
        }
        if (pCFInfo->ServedUserNumberCount > 0) {
            p = liste;
            pCFInfo->ServedUserNumberList = (D3_CFSERVEDUSERNUMBER *)MEM_SubAlloc(NULL, sizeof(D3_CFSERVEDUSERNUMBER) * pCFInfo->ServedUserNumberCount);
            if (pCFInfo->ServedUserNumberList == NULL) break;
            for (u = 0; u < (unsigned)pCFInfo->ServedUserNumberCount; u++) {
                SCopy(pCFInfo->ServedUserNumberList[u].ServedUserNumber, p, CAP20_FACILITYPN_LEN);
                slen = StructLen(&p);
                p += slen;
            }
        }
        if (CopyElems (fpb, "wd",
                &pCFInfo->SuppServReason,
                &pCFInfo->FacilityHandle
                )
            ) goto IllegalCoding;
        break;    
    }
    case 0x400d:  /*----- CF call deflection -----*/
        plci = CAP_GetPLCIFromCmsg(cmsg);
        pSSI = SuppServInit_NT(cmsg, TypCF, CFCallDeflection);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "w",
                &pCFInfo->SuppServReason
                )
            ) goto IllegalCoding;
        D3_Enqueue32 (SUPPLSERVICE_REQ, plci, QUEUE_Ptr2Param(pSSI), CAP_PLCIDChan(plci));
        return 0;

    case 0xc006:  /*----- CF activate notification -----*/
        pSSI = SuppServInit_NT(cmsg, TypCF, CFActivationStatusNotificationDiv);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wwsss",
                &pCFInfo->Procedure,
                &pCFInfo->BasicService,
                sizeof(pCFInfo->ServedUserNumber),
                pCFInfo->ServedUserNumber,
                sizeof(pCFInfo->ForwardedToNumber),
                pCFInfo->ForwardedToNumber,
                sizeof(pCFInfo->ForwardedToSubaddress),
                pCFInfo->ForwardedToSubaddress
                )
            ) goto IllegalCoding;
        break;
    case 0xc007:  /*----- CF deactivate notification -----*/
        pSSI = SuppServInit_NT(cmsg, TypCF, CFDeactivationStatusNotificationDiv);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wws",
                &pCFInfo->Procedure,
                &pCFInfo->BasicService,
                sizeof(pCFInfo->ServedUserNumber),
                pCFInfo->ServedUserNumber
                )
            ) goto IllegalCoding;
        break;

    case 0xc008:  /*----- CF diversion information -----*/
        pSSI = SuppServInit_NT(cmsg, TypCF, CFDiversionInformation);
        pCFInfo = &pSSI->SupplServiceInfo.CFInfo;
        if (pCFInfo == NULL) break;
        if (CopyElems (fpb, "wwwssssss",
                &pCFInfo->BasicService,
                &pCFInfo->DiversionReason,
                &pCFInfo->LastDivertingReason,
                sizeof(pCFInfo->ServedUserSubaddress),
                pCFInfo->ServedUserSubaddress,
                sizeof(pCFInfo->CallingNumber),
                pCFInfo->CallingNumber,
                sizeof(pCFInfo->CallingSubaddress),
                pCFInfo->CallingSubaddress,
                sizeof(pCFInfo->OriginalCalledNumber),
                pCFInfo->OriginalCalledNumber,
                sizeof(pCFInfo->LastDivertingNumber),
                pCFInfo->LastDivertingNumber,
                sizeof(pCFInfo->CalledPartyNumber),
                pCFInfo->CalledPartyNumber
                )
            ) goto IllegalCoding;
        break;

    default:
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (
        SUPPLSERVICE_REQ,
        D3_MAX_PLCI + GetInterface(cmsg),
        QUEUE_Ptr2Param(pSSI),
        GetD3Interface(cmsg)
        );
    return 0;

IllegalCoding:
    MEM_SubFree (NULL, pSSI);
    return ERR_SupplServicesNotSupported;
}
#endif /* #if defined (CF_NT) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MWI)
static _cword FacilityMWI(_cmsg *cmsg, _cword function, _cstruct fpb) {
    D3_SupplServiceSETUP_INFO *pSSSI;
    D3_MWISETUPINFO  *pMWIInfo;

    switch (function) {
    case 0x13:  /*----- MWI activate -----*/
        pSSSI = SuppServInit(cmsg, TypMWI, MWIActivate);
        pMWIInfo = &pSSSI->SupplServiceInfo.MWIInfo;
        if (pMWIInfo == NULL) break;
        if (CopyElems (fpb, "wdwwwssss",
                &pMWIInfo->BasicService,
                &pMWIInfo->NumberOfMessages,
                &pMWIInfo->MessageStatus,
                &pMWIInfo->MessageReference,
                &pMWIInfo->InvocationMode,
                sizeof(pMWIInfo->ReceivingUserNumber),
                &pMWIInfo->ReceivingUserNumber,
                sizeof(pMWIInfo->ControllingUserNumber),
                &pMWIInfo->ControllingUserNumber,
                sizeof(pMWIInfo->ControllingUserProvidedNumber),
                &pMWIInfo->ControllingUserProvidedNumber,
                sizeof(pMWIInfo->GeneralizedTime),
                &pMWIInfo->GeneralizedTime
                )
           ) goto IllegalCoding;
        break;
    case 0x14:  /*----- MWI deactivate -----*/
        pSSSI = SuppServInit(cmsg, TypMWI, MWIDeactivate);
        pMWIInfo = &pSSSI->SupplServiceInfo.MWIInfo;
        if (pMWIInfo == NULL) break;
        if (CopyElems (fpb, "wwss",
                &pMWIInfo->BasicService,
                &pMWIInfo->InvocationMode,
                sizeof(pMWIInfo->ReceivingUserNumber),
                &pMWIInfo->ReceivingUserNumber,
                sizeof(pMWIInfo->ControllingUserNumber),
                &pMWIInfo->ControllingUserNumber
               )
           ) goto IllegalCoding;
        break;

IllegalCoding:
        MEM_SubFree (NULL, pSSSI);
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return ERR_SupplServicesNotSupported;

    default:
        return ERR_SupplServicesNotSupported;
    }

    D3_Enqueue32 (SUPPLSERVICE_REQ,
    D3_MAX_PLCI + GetInterface(cmsg),
    QUEUE_Ptr2Param(pSSSI),
    GetD3Interface(cmsg) );
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MCID)
static _cword FacilityMCID(_cmsg *cmsg, _cword function) {
    D3_SupplServiceSETUP_INFO *pSSSI;
    PLCI                plci;
    unsigned            curAppl;

    switch (function) {
    case 0x0e:  /*----- MCID request -----*/
        plci = CAP_GetPLCIFromCmsg(cmsg);
        cmsg->Info = CheckPLCI(plci, (CAP_PLCISTATE *)VS_MCID_REQUEST_REQ, cmsg->ApplId, &curAppl);
        if (cmsg->Info) return ERR_SupplServicesNotSupported;
        pSSSI = SuppServInit(cmsg, TypMCID, MCIDRequest);
        if (pSSSI == NULL) break;
        break;

    default:
        return ERR_SupplServicesNotSupported;
    }
    D3_Enqueue32 (SUPPLSERVICE_REQ, plci, QUEUE_Ptr2Param(pSSSI), CAP_PLCIDChan(plci));
    return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static BOOL FacilitySuppServ (_cmsg *cmsg) {
    _cap20_appl     *pAppl;
    PLCI            plci;
    _cbyte          __far *fpb;
    _cword          function;
    _cword          len, ret;
    D3_SETUP_INFO   *pD3SetupInfo;

    fpb = FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg);
    len = StructLen (&fpb);

    if (len < 3) {
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return TRUE;
    }

    function = (_cword)EXTRACT_WORD(fpb);
    fpb += sizeof(_cword);

    ret = ERR_SupplServicesNotSupported;

    switch (function) {
    case 0x00:  /*----- Get supported Services -----*/
        {
            static BYTE Conf[10] = { 9, 0, 0, 6, 0, 0, 0, 0, 0, 0 };
            _cdword SupportedServices = 0
#if defined(HOLD)
                | 0x00000001
#endif
#if defined(SUSPEND)
                | 0x00000002
#endif
#if defined(ECT)
                | 0x00000004
#endif
#if defined(PTY3)
                | 0x00000008
#endif
#if defined(CF)
                | 0x00000030
#endif
#if defined(MCID)
                | 0x00000040
#endif
#if defined(CCBS) || defined(SIP)
                | 0x00000080
#endif
#if defined(MWI)
                | 0x00000100
#endif
#if defined(CCNR)
                | 0x00000200
#endif
                ;
            SET_DWORD(&Conf[6], SupportedServices);
            FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct) Conf;
        }
        return TRUE;

    case 0x01:  /*----- Listen -----*/
        pAppl = (_cap20_appl *) CA_APPLDATA (cmsg->ApplId);
        if (!pAppl) {
            cmsg->Info = ERR_IllegalApplicationNumber;
            return TRUE;
        }
        len = StructLen (&fpb);
        if (len != sizeof(_cdword)) {
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            return TRUE;
        }
        pAppl->NotificationMask[GetInterface(cmsg)] = EXTRACT_DWORD(fpb);
        ret = 0;
        break;

#if defined(HOLD)
    case 0x02:  /*----- Hold -----*/
        if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_HOLD_REQ, &plci, &pD3SetupInfo))
            return FALSE;
        if (pD3SetupInfo == NULL) break;
#if defined(SIP)
        SCopy (pD3SetupInfo->CallIdentity, fpb, CAP20_CALLIDENTITY_LEN); /* hier wird ggf. der zu generierende Holdtone uebergeben */
#endif
        D3_Enqueue32 (HOLD_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
    case 0x03:  /*----- Retrieve -----*/
        if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_RETRIEVE_REQ, &plci, &pD3SetupInfo))
            return FALSE;
#   if defined(VCOMM2)
        if (IsNoVCOMMRessourceAvailable((_cmsg *)NULL, plci)) {
            cmsg->Info = ERR_BProtocolCombinationNotSupported;
        return FALSE;
        }
#   endif
        if (pD3SetupInfo == NULL) break;
        D3_Enqueue32 (RETRIEVE_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
#endif   /*----- HOLD -----*/
#if defined(SUSPEND)
    case 0x04:  /*----- Suspend -----*/
        if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_SUSPEND_REQ, &plci, &pD3SetupInfo))
            return FALSE;
        if (pD3SetupInfo == NULL) break;
        len = StructLen (&fpb);
        /*----- struct in struct, deswegen: -----*/
        SCopy (pD3SetupInfo->CallIdentity, fpb, CAP20_CALLIDENTITY_LEN);
        D3_Enqueue32 (SUSPEND_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
    case 0x05:  /*----- Resume -----*/
        ret = ResumeReq(cmsg);
        break;
#endif   /*----- SUSPEND -----*/
#if defined(ECT)
    case 0x06:
		if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_ECT_REQ, &plci, &pD3SetupInfo)) /* diese Funktion weist mindestens den plci zu */
			return FALSE;
#if defined(NT_D_CHANNEL)
		if ((pD3SetupInfo == NULL) && (IsNtChannel(CAP_PLCIInterface(plci)))) {
    		unsigned    curAppl;
			if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_ECT_NT_REQ, &plci, &pD3SetupInfo))
				return FALSE;
        	if (pD3SetupInfo == NULL) break;
			if (CAP_PLCIActState(plci) == NULL) {
				CheckPLCI(plci, (CAP_PLCISTATE *)VS_ECT_NT_REQ, cmsg->ApplId, &curAppl); /* ging schon bei SuppServCheck gut, nur noch mal wegen curAppl */
            	/*----- damit wird diese Applikation die aktive -----*/
            	CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, curAppl);
            	CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, curAppl));
            	CAP_PLCIState(plci)     = CAP_PLCI_STATE_2;

            	/*----- jetzt die anderen Disconnect'en -----*/
            	SendDisconnectToAppls (cmsg, plci, ERR_AnotherApplicationGotCall);
			}
		} else 
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
        if (pD3SetupInfo == NULL) break;
        len = StructLen (&fpb);
        if (len < sizeof(_cdword)) {
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        pD3SetupInfo->HeldPlci = (PLCI)(((((_cword)(EXTRACT_DWORD(fpb)) >> 8) & 0xFF) - 1));
#if defined(SIP)
        if (CAP_PLCIInterface(plci) == SIP_D_CHANNEL) {
            /*--- SIP brauchtkein Hold ---*/  
            if (((unsigned)pD3SetupInfo->HeldPlci >= (unsigned)D3_MAX_PLCI) ||
                (CAP_PLCIActState(pD3SetupInfo->HeldPlci) == NULL)) {
                ret = ERR_RequestNotAllowedInThisState;
                MEM_SubFree(NULL, pD3SetupInfo);
                break;
            }
        } else 
#endif /*--- #if defined(SIP) ---*/
        if (CheckForHeldPLCI (pD3SetupInfo->HeldPlci /* ,cmsg->ApplId */ )) {
            ret = ERR_RequestNotAllowedInThisState;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        D3_Enqueue32 (ECT_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
#endif       /*----- ECT -----*/
#if defined(PTY3)
    case 0x07:  /*----- 3PTY Begin -----*/
        if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_3PTY_BEGIN_REQ, &plci, &pD3SetupInfo))
            return FALSE;
        if (pD3SetupInfo == NULL) break;
        len = StructLen (&fpb);
        if (len != sizeof(_cdword)) {
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        pD3SetupInfo->HeldPlci = (PLCI)(((((_cword)(EXTRACT_DWORD(fpb)) >> 8) & 0xFF) - 1));
#if defined(SIP)
        if (CAP_PLCIInterface(plci) == SIP_D_CHANNEL) {
            /*--- SIP brauchtkein Hold ---*/  
            if (((unsigned)pD3SetupInfo->HeldPlci >= (unsigned)D3_MAX_PLCI) ||
                (CAP_PLCIActState(pD3SetupInfo->HeldPlci) == NULL)) {
                ret = ERR_RequestNotAllowedInThisState;
                MEM_SubFree(NULL, pD3SetupInfo);
                break;
            }
        } else 
#endif /*--- #if defined(SIP) ---*/
        if (CheckForHeldPLCI (pD3SetupInfo->HeldPlci /* ,cmsg->ApplId */ )) {
            ret = ERR_RequestNotAllowedInThisState;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        D3_Enqueue32 (PTY3_BEGIN_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
    case 0x08:  /*----- 3PTY End -----*/
        if (!SuppServCheck (cmsg, (CAP_PLCISTATE *)VS_3PTY_END_REQ, &plci, &pD3SetupInfo))
            return FALSE;
        if (pD3SetupInfo == NULL) break;
        len = StructLen (&fpb);
        if (len != sizeof(_cdword)) {
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        pD3SetupInfo->HeldPlci = (PLCI)(((((_cword)(EXTRACT_DWORD(fpb)) >> 8) & 0xFF) - 1));
#if defined(SIP)
        if (CAP_PLCIInterface(plci) == SIP_D_CHANNEL) {
            /*--- SIP brauchtkein Hold ---*/  
            if (((unsigned)pD3SetupInfo->HeldPlci >= (unsigned)D3_MAX_PLCI) ||
                (CAP_PLCIActState(pD3SetupInfo->HeldPlci) == NULL)) {
                ret = ERR_RequestNotAllowedInThisState;
                MEM_SubFree(NULL, pD3SetupInfo);
                break;
            }
        } else 
#endif /*--- #if defined(SIP) ---*/
        if (CheckForHeldPLCI (pD3SetupInfo->HeldPlci /* ,cmsg->ApplId */ )) {
            ret = ERR_RequestNotAllowedInThisState;
            MEM_SubFree(NULL, pD3SetupInfo);
            break;
        }
        D3_Enqueue32 (PTY3_END_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        ret = 0;
        break;
#endif       /*----- PTY3 -----*/
#if defined (CCBS) || defined(SIP)
    case 0x0F:  /*----- CCBS request -----*/
    case 0x10:  /*----- CCBS deactivate -----*/
    case 0x11:  /*----- CCBS interrogate -----*/
    case 0x12:  /*----- CCBS call -----*/
        ret = FacilityCCBS(cmsg, function, fpb);
        break;
    case 0x800E:  /*----- CCBS status -----*/
        /*----- Response, deshalb nur return erlaubt. -----*/
        FacilityCCBS(cmsg, function, fpb);
        return FALSE;
#endif
#if defined(CCBS_NT) || defined(SIP)
    case 0x400f:  /*----- CCBS activate -----*/
    case 0x4010:  /*----- CCBS deactivate -----*/
    case 0x4011:  /*----- CCBS interrogate -----*/
    case 0x4012:  /*----- CCBS call -----*/
    case 0xc00d:  /*----- CCBS erase call linkage id -----*/
    case 0xc00e:  /*----- CCBS status -----*/
    case 0xc00f:  /*----- CCBS remote user free -----*/
    case 0xc010:  /*----- CCBS b-free -----*/
    case 0xc011:  /*----- CCBS erase -----*/
    case 0xc012:  /*----- CCBS stop alerting -----*/
    case 0xc013:  /*----- CCBS info retain -----*/
        ret = FacilityCCBS_NT(cmsg, function, fpb);
        break;
#endif
#if defined(CF)
    case 0x09:  /*----- CF activate -----*/
    case 0x0a:  /*----- CF deactivate -----*/
    case 0x0b:  /*----- CF interrogate parameters -----*/
    case 0x0c:  /*----- CF interrogate numbers -----*/
    case 0x0d:  /*----- CF call deflection -----*/
        ret = FacilityCF(cmsg, function, fpb);
        break;
#endif
#if defined(CF_NT) || defined(SIP)
    case 0x4009:  /*----- CF activate -----*/
    case 0x400a:  /*----- CF deactivate -----*/
    case 0x400b:  /*----- CF interrogate parameters -----*/
    case 0x400c:  /*----- CF interrogate numbers -----*/
    case 0x400d:  /*----- CF call deflection -----*/
    case 0xc006:  /*----- CF activate notification -----*/
    case 0xc007:  /*----- CF deactivate notification -----*/
    case 0xc008:  /*----- CF diversion information -----*/
        ret = FacilityCF_NT(cmsg, function, fpb);
        break;
#endif
#if defined(MWI)
    case 0x13:  /*----- MWI activate -----*/
    case 0x14:  /*----- MWI deactivate -----*/
        ret = FacilityMWI(cmsg, function, fpb);
        break;
#endif
#if defined(MCID)
    case 0x0e:  /*----- MCID request -----*/
        ret = FacilityMCID(cmsg, function);
        break;
#endif
#if defined(CCNR)
    case 0x15:  /*----- CCNR request -----*/
    case 0x16:  /*----- CCNR interrogate -----*/
        ret = FacilityCCNR(cmsg, function, fpb);
        break;
#endif
    }    /*----- switch (Function)-----*/

    if (ret == DoNotSendConfirmation) return FALSE;
    {
        static BYTE Conf[6] = { 5, 0, 0, 2, 0, 0 };   /*----- return value ! -----*/
        SET_WORD (&Conf[1], function);
        SET_WORD (&Conf[4], ret);
        FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct) Conf;
    }
    return TRUE;

}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (COMPRESSION)
static BOOL FacilityV42bisReq (_cmsg *cmsg) {
    static BYTE Confirmation[25];    /*----- return value ! -----*/
    PLCI        plci;
    _cword      *pi;
    _cdword     *pl;
    unsigned    curAppl;

    plci = CAP_GetPLCIFromCmsg(cmsg);
    cmsg->Info = CheckPLCI(plci, (CAP_PLCISTATE *)VS_FAC_V42_REQ, cmsg->ApplId, &curAppl);
    if ((cmsg->Info == ERR_MessageNotSupportedInCurrentState)
        && (CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6)) {
        return FALSE;
    }
    if (CAP_ERROR(cmsg->Info)) return TRUE;

    if (FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0]) {
        if (EXTRACT_WORD(&FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[1]) != 0) {
            cmsg->Info = ERR_IllegalMessageParameterCoding;
            return TRUE;
        }
    }

    Confirmation[0] = 24;
    pi = (_cword *) (&Confirmation[1]);
    if (CAP_PLCIProtocol(plci)->B2Proto != CAP20_B2_V42) {
        SET_WORD (pi, 0xff);
    }
    else {
        unsigned        pu1,pu2,pu3;
        unsigned long   p0,p1,p2,p3;
        SET_WORD (&pi[0], 0);
        V42bis_GetStatistics(CAP_PLCIBChan(plci),
                &pu1, &pu2, &pu3, &p0, &p1, &p2, &p3
        );
        SET_WORD ((_cstruct)&pi[1], (_cword)pu1);
        SET_WORD ((_cstruct)&pi[2], (_cword)pu2);
        SET_WORD ((_cstruct)&pi[3], (_cword)pu3);
        pl = (_cdword *)(pi+4);
        SET_DWORD((_cstruct)&pl[0], p0);
        SET_DWORD((_cstruct)&pl[1], p1);
        SET_DWORD((_cstruct)&pl[2], p2);
        SET_DWORD((_cstruct)&pl[3], p3);
    }
    FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct) Confirmation;
    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(DTMF) || defined(PCMROUTER_DTMF)
static BOOL FacilityDTMFReq (_cmsg *cmsg) {
    static BYTE Confirmation[3];    /*----- return value ! -----*/
    PLCI        plci;
    _cword      *pi;
    _cword      __far *fpi;
    _cstruct     cs;

    plci = CAP_GetPLCIFromCmsg(cmsg);
    /*--- check state and Early B3 ---*/
    cmsg->Info = CAP_DCheckPLCI(plci, (CAP_PLCISTATE *)VS_FAC_DTMF_REQ, cmsg->ApplId);
    if (cmsg->Info == ERR_MessageNotSupportedInCurrentState) {
        unsigned curAppl;
        /*--- get curAppl ---*/
        CheckPLCI(plci, (CAP_PLCISTATE *)VS_FAC_DTMF_REQ, cmsg->ApplId, &curAppl);
        if (CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6) {
            return FALSE;
        }
    }
    if (CAP_ERROR(cmsg->Info)) return TRUE;

    if (CAP_PLCIBChan(plci) == UNDEF_BCHAN) {
		cmsg->Info = ERR_MessageNotSupportedInCurrentState; 
        return TRUE;
    }
    if ( (FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg) == NULL) ||
             (FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0] < sizeof(_cword))
           ) {
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return TRUE;
    }

    Confirmation[0] = sizeof (_cword);
    pi = (_cword *)(&Confirmation[1]);
    SET_WORD (pi, 0);
    fpi = (_cword __far *)&FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[1];

    switch (EXTRACT_WORD(&fpi[0])) {
#if defined(SIP)
        case 0x8000:
			DTMF_InbandDTMFbehandlung(CAP_PLCIBChan(plci), FALSE);
            break;
        case 0x8001:
			DTMF_InbandDTMFbehandlung(CAP_PLCIBChan(plci), TRUE);
            break;
#endif /*--- #if defined(SIP) ---*/
        case 1:
            DTMF_Listen(CAP_PLCIBChan(plci), TRUE);
            break;
        case 2:
#if defined(SIP)
			DTMF_InbandDTMFbehandlung(CAP_PLCIBChan(plci), FALSE);
#endif /*--- #if defined(SIP) ---*/
            DTMF_Listen(CAP_PLCIBChan(plci), FALSE);
            break;
        case 3:
            cs = (_cstruct)&fpi[3];
            if ( (cs[0] == 255) /* please, no extension of DTMF digits... */ ||
                (FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0] < (7+cs[0]))
                ) {
                cmsg->Info = ERR_IllegalMessageParameterCoding;
            }
            else {
                if (DTMF_SendDigits(CAP_PLCIBChan(plci),
#if defined(SIP)
                        (unsigned int)((EXTRACT_WORD(&fpi[1])>80) ? (EXTRACT_WORD(&fpi[1])) : 80),
                        (unsigned int)((EXTRACT_WORD(&fpi[2])>80) ? (EXTRACT_WORD(&fpi[2])) : 80),
#else /*--- #if defined(SIP) ---*/
                        EXTRACT_WORD(&fpi[1]),
                        EXTRACT_WORD(&fpi[2]),
#endif /*--- #else ---*/ /*--- #if defined(SIP) ---*/
                        cs+1, cs[0])
                ) {
                SET_WORD (pi, 1);
                }
            }
            break;
        default:
            SET_WORD (pi, 2);
            break;
    }
    FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct) Confirmation;
    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FACILITY_AWAKE_REQUEST)
static BOOL FacilityAwake (_cmsg *cmsg) {
    static BYTE Confirmation[3];    /*----- return value ! -----*/
    int     len, num, i, j, Interface;
    _cstruct        p;
    _cap20_appl     *pAppl;
    AwakeRequestParamsT *pParams;

    p = &FACILITY_REQ_FACILITYREQUESTPARAMETER(cmsg)[0];
    len = StructLen (&p);
    if (len < sizeof(_cword)) {
        cmsg->Info = ERR_IllegalMessageParameterCoding;
        return TRUE;
    }
    if (len > 4096) {
        /*--- 4096: willk¸rliches Limit ---*/
        return TRUE;
    }
    Interface = GetInterface(cmsg);
    /* Confirmation vorbereiten ---*/
    Confirmation[0] = 2;
    SET_WORD (&Confirmation[1], 0);
    FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(cmsg) = (_cstruct) Confirmation;

    /* wie viele AwakeRequest Parameter sind geplant ---*/
    num = EXTRACT_WORD(p); p += sizeof (_cword); len -= sizeof(_cword);
    pAppl = (_cap20_appl *) CA_APPLDATA (cmsg->ApplId);
    pParams = &pAppl->AwakeRequestParams[Interface][0];
    if (num == 0) {
        pParams->CalledPartyNumber[0] = 0;
        return TRUE;
    }
    if (num > MAX_FACILITY_AWAKE_PARAMS) num = MAX_FACILITY_AWAKE_PARAMS;
    /* jetzt durch die Struktur und die D3Parameter setzen ---*/
    for (i = 0; (i < num) && (len > 0); i++, pParams++) {
        /* L‰nge des Facility Awake Parameter Structs ¸berspringen */
        p++;
        SCopy (pParams->CalledPartyNumber, p, sizeof(pParams->CalledPartyNumber));
        j = StructLen(&p);
        p += j; len -= j;
        if ( (len < sizeof(_cdword)) || (pParams->CalledPartyNumber[0] < 2) ) {
            pParams->CalledPartyNumber[0] = 0;
            break;
        }
        pParams->CIPmask = EXTRACT_DWORD(p);
        p += sizeof(_cdword); len -= sizeof(_cdword);
    }

    info (pParams->CalledPartyNumber[MAX_FACILITY_AWAKE_PARAMS] == 0);
    pParams->CalledPartyNumber[MAX_FACILITY_AWAKE_PARAMS] = 0;
    SET_WORD (&Confirmation[1], i);
    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FacilityResp (_cmsg *cmsg) {
#if defined (SUPPL_SERVICES)
    _cword Value, len;
    _cstruct p;

    switch (FACILITY_RESP_FACILITYSELECTOR(cmsg)) {
    case 3:
        p = &FACILITY_RESP_FACILITYRESPONSEPARAMETERS(cmsg)[0];
        len = StructLen (&p);
        if (len < sizeof(_cword)) return;
        Value = (_cword)EXTRACT_WORD(p);
        switch(Value) {
        case 0x800e:
            /* CCBS Status Response */
            /* bisher die einzige Facility-Response welche Parameter liefert */
            /* wird einfach in die Request-Behandlung eingeschleust */
            cmsg->FacilityRequestParameter = cmsg->FacilityResponseParameters;
            FacilitySuppServ(cmsg);
            break;
        default:
            break;
        }
    default:
        break;
    }
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern BOOL GSM_Facility_Request(_cmsg *cmsg);

static BOOL FacilityReq (_cmsg *cmsg) {

    switch (FACILITY_REQ_FACILITYSELECTOR(cmsg)) {
#if defined(DTMF) || defined(PCMROUTER_DTMF)
    case 1:
        return FacilityDTMFReq(cmsg);
#endif
#if defined (COMPRESSION)
    case 2:
        return FacilityV42bisReq(cmsg);
#endif
#if defined (SUPPL_SERVICES)
    case 3:
        return FacilitySuppServ(cmsg);
#endif
#if defined(FACILITY_AWAKE_REQUEST)
    case 4:
        return FacilityAwake(cmsg);
#endif

#if defined (MOBILE) || defined(AT_C) || defined(M3)
    case 256:   /*--- GSM-API ---*/
    case 257:   /*--- Fritz!gsm ---*/
        return GSM_Facility_Request(cmsg);

#endif   /*----- MOBILE -----*/

    default:
        break;
    }

    cmsg->Info = ERR_FacilitiesNotSupported;
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL InfoReq (_cmsg *cmsg, PLCI plci) {
    unsigned        curAppl = 0;
    D3_SETUP_INFO   *pD3SetupInfo;
#if defined(TROJA)    
    unsigned        TrojaResult = TROJA_RUF_AKZEPTIEREN;
#endif    

    /*----- ToDo: Was ist bei konkurierenden Applikationen ? -----*/

    if (plci == NO_PLCI) {
        /*----- Controllerbezogene Informationen -----*/
#if defined (TR6)
        INFO_CONF_INFO(cmsg) = ERR_MessageNotSupportedInCurrentState;
#else
        INFO_CONF_INFO(cmsg) = 0;
        plci = D3_MAX_PLCI + GetInterface(cmsg);
#endif
    }
    else {
        INFO_CONF_INFO(cmsg) = CheckPLCI(plci, (CAP_PLCISTATE *)VS_INFO_REQ, cmsg->ApplId, &curAppl);
    }

    if (INFO_CONF_INFO(cmsg) == ERR_MessageNotSupportedInCurrentState
        && CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6) return FALSE;

    if (INFO_CONF_INFO(cmsg) == 0) {
        pD3SetupInfo = Alloc_D3CAPIParam();
        if (pD3SetupInfo == 0) {
            INFO_CONF_INFO(cmsg) = ERR_MessageNotSupportedInCurrentState;
            return TRUE;
        }
#       if defined (TROJA)
#		if defined(SIP)
		if (
#		if defined(NT_D_CHANNEL)
            IsNtChannel(GetInterface(cmsg)) ||
#		endif /* #if defined(NT_D_CHANNEL) */
		     ((GetInterface(cmsg) == SIP_D_CHANNEL) && 
			 ((cmsg->Keypadfacility == NULL) || (cmsg->Keypadfacility[0] == 0)))
			)
	    {
#			if !defined (NDEBUG)
            CA_PRINTF("kein Troja Aufruf\n");
#			endif
		} else
#		endif /*--- #if defined(SIP) ---*/
		{
		if (((cmsg->Facilitydataarray != NULL) && (cmsg->Facilitydataarray[0]>0)) ||
			((cmsg->Keypadfacility != NULL) && (cmsg->Keypadfacility[0]>0)))	{
			TrojaResult = TrojaCheckCall(NULL,
							   TROJA_DIRECTION_FACILITY,
							   cmsg->ApplId,
							   cmsg->CIPValue,
							   plci);
			if (TrojaResult != TROJA_RUF_AKZEPTIEREN) {
				INFO_CONF_INFO(cmsg) = ERR_CallControlSupervision;
                MEM_SubFree(NULL, pD3SetupInfo);
				return TRUE;
			}
		}}
        if ((plci < D3_MAX_PLCI) &&
        	(CAP_PLCIStatebyI (plci, curAppl) != CAP_PLCI_STATE_ACT))
        { /* Nur PLCI's von Verbindungen im Aufbau betrachten */
            unsigned len;
            BYTE *num;

            num = cmsg->CalledPartyNumber;
            len = StructLen(&num);
            if (len >= 2) {
                if (CAP_PLCICalledPartyNumber(plci)[0] != 0) {
                    /* Type of Number und Numbering Plan abziehen falls nicht erster Eintrag */
                    len--;
                    num++;
                }
                if (len + CAP_PLCICalledPartyNumber(plci)[0] >= CAP20_ADDRESS_LEN) {
                    /* Nummer mit Nachwahl ist zu lang. Ablehnen ! */
                    goto ablehnen;
                }
                memcpy(&CAP_PLCICalledPartyNumber(plci)[CAP_PLCICalledPartyNumber(plci)[0] + 1],
                        num, len);
                CAP_PLCICalledPartyNumber(plci)[0] = (BYTE)(CAP_PLCICalledPartyNumber(plci)[0] + len);
                
                TrojaResult = TrojaCheckCall(CAP_PLCICalledPartyNumber(plci),
                                   TROJA_DIRECTION_ABGEHEND,
                                   cmsg->ApplId,
                                   cmsg->CIPValue,
                                   plci);
                switch (TrojaResult) {
                case TROJA_RUF_RUECKFRAGE:
                    break;
                    
                case TROJA_RUF_AKZEPTIEREN:
                    break;
                    
                case TROJA_RUF_ABLEHNEN:
                    goto ablehnen;
                }
            }
		}
#       endif
        SCopy (pD3SetupInfo->CalledPartyNumber, cmsg->CalledPartyNumber, CAP20_ADDRESS_LEN);
        CopyAdditionalInformations(cmsg, pD3SetupInfo);
#if defined(TROJA)
        if (TrojaResult == TROJA_RUF_RUECKFRAGE) {
            TROJA_Enqueue32 (NL_INFO_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
        }
        else     
#endif        
            D3_Enqueue32 (NL_INFO_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
    }
    return TRUE;

#   if defined (TROJA)
ablehnen:
    pD3SetupInfo->RejCause = rj_CallControlSupervision;
    D3_Enqueue32 (NL_RELEASE_REQ, plci, QUEUE_Ptr2Param(pD3SetupInfo), CAP_PLCIDChan(plci));
    return TRUE;
#   endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void _InfoInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param, unsigned curAppl) {

    _cdword     InfoMask;
#if (defined(FRITZX) && defined(__linux__))
	unsigned	infosend = FALSE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/

    InfoMask = CAP_PLCIApplInfoMaskbyI(plci, curAppl);

    /*----- als erstes CallProgress/EarlyB3, da hier ev. Messages angezeigt werden -----*/
    /*----- die vor den entsprechenden WElementen angezeigt werden sollten -----*/

    /*----- Bit 4/9: CallProgress/EarlyB3 ----*/
    if (InfoMask & (0x10 | 0x200) ) {
        switch(pD3_D3Param->MessageTyp) {
        case MT_SETUP_ACKNOWLEDGE:
        case MT_CALL_PROCEEDING:
        case MT_ALERTING:
        case MT_PROGRESS:
		case MT_CONNECT:
            /*--- nur bei CallProgress anzeigen ---*/
            if (InfoMask & 0x10) goto IndicateMessage;
            break;
        case MT_DISCONNECT:
            /*--- nur bei EarlyB3 anzeigen ---*/
            if (InfoMask & 0x200) goto IndicateMessage;
            break;
        IndicateMessage:
            /*--- jetzt anzeigen ---*/
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = (_cword) (0x8000 | pD3_D3Param->MessageTyp);
            INFO_IND_INFOELEMENT(cmsg) = NULL;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }

        /*--- bei CallProgress oder EarlyB3: ---*/
        if (pD3_D3Param->Progress[0]) {
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = IET_PROGRESS_INDICATOR;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Progress;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
    }

#if 0 /* SvenT: Cause als letztes, wegen EarlyB3 */
    /*----- Bit 0: Cause -----*/
    if ( (InfoMask & 0x01) && pD3_D3Param->Cause[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_CAUSE;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Cause;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }
#endif
    /*----- Bit 1: Date/Time ----*/
    if ( (InfoMask & 0x02) && pD3_D3Param->Date[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_DATE_TIME;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Date;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }
#if defined (FAX)
    if (pD3_D3Param->Date[0]) {
        extern char AVMTime[80];
        sprintf (&AVMTime[1], "%02u.%02u.%04u-%02u:%02u",
                pD3_D3Param->Date[3],
                pD3_D3Param->Date[2],
                (pD3_D3Param->Date[1] < 50) ?
                    (pD3_D3Param->Date[1]+2000) :
                    (pD3_D3Param->Date[1]+1900),
                pD3_D3Param->Date[4],
                pD3_D3Param->Date[5]
            );
        AVMTime[0] = (char)strlen (&AVMTime[1]);
    }
#endif

    /*----- Bit 2: Display ----*/
    if ( (InfoMask & 0x04) && pD3_D3Param->Display[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_DISPLAY;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Display;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }

#if !defined (TR6)
    /*----- Bit 3: UserUser ----*/
    if ( (InfoMask & 0x08) && pD3_D3Param->UserUserData[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_USER_USER;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->UserUserData;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }
    /*----- Bit 5: Facility ----*/
    if ( (InfoMask & 0x20) && pD3_D3Param->FacilityDataArray[0]) {
        BYTE *Fac = &pD3_D3Param->FacilityDataArray[1];
        int   Len = pD3_D3Param->FacilityDataArray[0];

        while (Len > 0) {
            if (
#if defined(SIP)
                (Fac[0] != IET_KEYPAD_FACILITY) &&
                (Fac[0] != IET_CALLING_PARTY_NUMBER) && /* wegen Voip->Voip Fallback */
#endif /* #if defined(SIP) */
                (Fac[0] != IET_FACILITY)) break;
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = Fac[0];
            INFO_IND_INFOELEMENT(cmsg) = &Fac[1];
            CAPI_PUT_CMSG (cmsg);
            Len -= (Fac[1] + 2);
            Fac += (Fac[1] + 2);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
    }
#endif

    /*----- Bit 6: Charging ----*/
    if ( (InfoMask & 0x40) && pD3_D3Param->ChargingAvailable) {
#if defined (TR6)
        BYTE    charge[5];
        if (pD3_D3Param->ChargingCurrency) {
            charge[0] = 4;
#else
        BYTE charge[12+CAP20_AOC_CURRENCY_SIGN_LEN];
        if (pD3_D3Param->ChargingCurrency) {
            charge[0] = (BYTE) (11 + pD3_D3Param->ExtendedCurrencySign[0]);
            SET_DWORD (&charge[5], (_cdword)pD3_D3Param->ExtendedCharges);
            SET_WORD (&charge[9], (_cword)pD3_D3Param->ExtendedMultiplier);
            memcpy(&charge[11], pD3_D3Param->ExtendedCurrencySign, pD3_D3Param->ExtendedCurrencySign[0] + 1);
#endif
            SET_DWORD (&charge[1], (_cdword)pD3_D3Param->ChargingCurrency);
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = 0x4001;
            INFO_IND_INFOELEMENT(cmsg) = charge;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
        if (pD3_D3Param->ChargingUnits) {
            charge[0] = 4;
            SET_DWORD (&charge[1], (_cdword)pD3_D3Param->ChargingUnits);
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = 0x4000;
            INFO_IND_INFOELEMENT(cmsg) = charge;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
    }

    /*----- Bit 7: CalledPartyNumber -----*/
    if (InfoMask & 0x80) {
		if (pD3_D3Param->KeypadFacility[0]) {
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = IET_KEYPAD_FACILITY;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->KeypadFacility;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
        if (pD3_D3Param->CalledPartyNumber[0]) {
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = IET_CALLED_PARTY_NUMBER;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->CalledPartyNumber;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
        
    }
    /*----- Bit 8: CHI -----*/
    if ( (InfoMask & 0x100) && pD3_D3Param->ChannelInformation[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_CHANNEL_IDENTIFICATION;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->ChannelInformation;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }

#if !defined (TR6)
    /*----- Bit 10: Redirection -----*/
    if (InfoMask & 0x400)  {
        if (pD3_D3Param->Notify[0]) {
			INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) =	IET_NOTIFICATION_INDICATOR;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Notify;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
		}
        if (pD3_D3Param->Redirecting[0]) {
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = IET_REDIRECTING_NUMBER;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Redirecting;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
        if (pD3_D3Param->Redirection[0]) {
            INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
            INFO_IND_INFONUMBER(cmsg) = IET_REDIRECTION_NUMBER;
            INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Redirection;
            CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
			infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
    }

    /*----- Bit 12: SendingComplete -----*/
    if ( (InfoMask & 0x1000) && pD3_D3Param->SendingComplete[0]) {
    static BYTE SendingCompleteIE[2] = { 1, IET_SENDING_COMPLETE };
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci,curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_SENDING_COMPLETE;
        INFO_IND_INFOELEMENT(cmsg) = SendingCompleteIE;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }
#endif
	/* SvenT: Cause als letztes, wegen EarlyB3 */
    /*----- Bit 0: Cause -----*/
    if ( (InfoMask & 0x01) && pD3_D3Param->Cause[0]) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        INFO_IND_INFONUMBER(cmsg) = IET_CAUSE;
        INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->Cause;
        CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
		infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
    }
#if (defined(FRITZX) && defined(__linux__))
	if (infosend != 0) {
        INFO_IND_HEADER (cmsg, CAP_PLCIApplIdbyI(plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
		INFO_IND_INFONUMBER(cmsg) = 0xC000;
		INFO_IND_INFOELEMENT(cmsg) = NULL;
		CAPI_PUT_CMSG (cmsg);
	}
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL InfoInd (_cmsg *cmsg, PLCI plci, D3_INFO *pD3_D3Param) {

    unsigned curAppl, i;
    _cdword CapiController = cmsg->adr.adrController;

    if (!pD3_D3Param) return FALSE;

#if !defined (TR6)
    if (plci >= D3_MAX_PLCI)
    {
        /*----- Controllerbezogene Informationen -----*/
        __ApplsFirstNext    afn[1];
        CA_APPLDATA_FIRST(afn);
        do {
            _cap20_appl *pAppl = (_cap20_appl *)afn->Buffer;
            _cdword InfoMask;
#if (defined(FRITZX) && defined(__linux__))
			unsigned infosend = FALSE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
            assert (pAppl != 0);
            if (!pAppl->inuse) continue;
            InfoMask = pAppl->InfoMask[CAP_PLCIInterface(plci)];
            if ( (InfoMask & 0x20) && pD3_D3Param->FacilityDataArray[0]) {
                BYTE *Fac = &pD3_D3Param->FacilityDataArray[1];
                int   Len = pD3_D3Param->FacilityDataArray[0];
                while (Len > 0) {
                    if (Fac[0] != IET_FACILITY) break;
                    INFO_IND_HEADER (cmsg, pAppl->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + CapiController));
                    INFO_IND_INFONUMBER(cmsg) = IET_FACILITY;
                    INFO_IND_INFOELEMENT(cmsg) = &Fac[1];
                    CAPI_PUT_CMSG (cmsg);
                    Len -= (Fac[1]+2);
                    Fac += (Fac[1]+2);
#if (defined(FRITZX) && defined(__linux__))
					infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
                }
            }

#if defined(SIP)
			if ((CapiController - 1) == SIP_D_CHANNEL) {
				/*----- Bit 3: UserUser ----*/
				if ( (InfoMask & 0x08) && pD3_D3Param->UserUserData[0]) {
					INFO_IND_HEADER (cmsg, pAppl->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + CapiController));
					INFO_IND_INFONUMBER(cmsg) = IET_USER_USER;
					INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->UserUserData;
					CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
					infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
				}
			}
#endif /*--- #if defined(SIP) ---*/
    		/*----- Bit 7: CalledPartyNumber -----*/
    		if ((InfoMask & 0x80) && (pD3_D3Param->CalledPartyNumber[0])) {
				INFO_IND_HEADER (cmsg, pAppl->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + CapiController));
				INFO_IND_INFONUMBER(cmsg) = IET_CALLED_PARTY_NUMBER;
				INFO_IND_INFOELEMENT(cmsg) = pD3_D3Param->CalledPartyNumber;
				CAPI_PUT_CMSG (cmsg);
#if (defined(FRITZX) && defined(__linux__))
				infosend = TRUE;
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
			}
#if (defined(FRITZX) && defined(__linux__))
    		if (infosend != 0) {
#if defined(NT_D_CHANNEL)
				BYTE D2_Handle_struct[3];
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
				INFO_IND_HEADER (cmsg, pAppl->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + CapiController));
				INFO_IND_INFONUMBER(cmsg) = 0xC000;
#if defined(NT_D_CHANNEL)
				if (IsNtChannel(CapiController - 1)) {
					D2_Handle_struct[0] = 2; /* TeiNachObenTunneln */
					SET_WORD(&D2_Handle_struct[1], (_cword) pD3_D3Param->ReleaseReason);
					INFO_IND_INFOELEMENT(cmsg) = D2_Handle_struct;
				} else
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
					INFO_IND_INFOELEMENT(cmsg) = NULL;
				CAPI_PUT_CMSG (cmsg);
    		}
#endif /*--- #if (defined(FRITZX) && defined(__linux__)) ---*/
        }
        while (CA_APPLDATA_NEXT(afn) != NULL);
        return FALSE;
    }
#endif /*----- 1TR6 -----*/

    for (i = 0; i < CAP_PLCINumAppls(plci); i++) {
        if (!CheckPLCI(plci, (CAP_PLCISTATE *)VS_INFO_IND, CAP_PLCIApplIdbyI(plci, i),
        &curAppl)) {
            _InfoInd  (cmsg, plci, pD3_D3Param, curAppl);
        }
    }
    return FALSE;
}

#if defined(HOLD)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL HoldInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x02, 0x00, 0x02, 0x00, 0x00 };
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_HOLD_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
    if ((Param2 == 0) && (CAPI_BActiv (plci)))  { /*  Param2 ist ein Fehlerwert, nur bei 0 kommt auch der DL_DEAKT_REQ */
        assert (CAP_PLCIHoldPending(plci) == 0);
        CAP_PLCIHoldPending(plci) = (int32)-1;
        /* HoldInd kommt nach der DISCONNECT_B3_IND */
        return FALSE;
    }
#endif
    if (Param2 == 0) {
        CAP_PLCIState(plci) = CAP_PLCI_STATE_HELD;
        /*----- bei Resume immer wie bei aktivem Aufbau verhalten: -----*/
        CAP_PLCIInitiator(plci) = TRUE;
    }

    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL RetrieveInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x03, 0x00, 0x02, 0x00, 0x00 };
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_RETRIEVE_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;

    if (Param2 == 0) {
        CAP_PLCIState(plci) = CAP_PLCI_STATE_ACT;
    }

    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}
#endif /*----- HOLD -----*/

#if defined(SUSPEND)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL SuspendInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x04, 0x00, 0x02, 0x00, 0x00 };
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_SUSPEND_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;

    if (Param2 == 0) {
        /*----- nur noch DISCONNECT_IND erlaubt -----*/
        CAP_PLCIState(plci) = CAP_PLCI_STATE_5;
    }

    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ResumeInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x05, 0x00, 0x02, 0x00, 0x00 };
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_RESUME_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;

    if (Param2 == 0) {
        CAP_PLCIState(plci) = CAP_PLCI_STATE_ACT;
    }

    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}
#endif /*----- SUSPEND -----*/

#if defined(ECT)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL EctInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x06, 0x00, 0x02, 0x00, 0x00 };

#if defined(NT_D_CHANNEL)
	if (IsNtChannel(CAP_PLCIInterface(plci))) {
		if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_ECT_NT_IND, CAP_PLCIApplId (plci), NULL))
			return FALSE;
    } else
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
		if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_ECT_IND, CAP_PLCIApplId (plci), NULL))
			return FALSE;

#if defined(SIP)
	if ((CAP_PLCIInterface(plci) == SIP_D_CHANNEL) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x04) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(SIP) ---*/
#if defined(NT_D_CHANNEL)
	if (IsNtChannel(CAP_PLCIInterface(plci)) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x04) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}
#endif

#if defined(PTY3)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL Pty3BeginInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x07, 0x00, 0x02, 0x00, 0x00 };

    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_3PTY_BEGIN_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;
#if defined(SIP)
	if ((CAP_PLCIInterface(plci) == SIP_D_CHANNEL) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x08) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(SIP) ---*/
#if defined(NT_D_CHANNEL)
	if (IsNtChannel(CAP_PLCIInterface(plci)) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x08) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL Pty3EndInd (_cmsg *cmsg, PLCI plci, int32 Param2) {
    static BYTE Ind[6] = { 0x05, 0x08, 0x00, 0x02, 0x00, 0x00 };
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_3PTY_END_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;
#if defined(SIP)
	if ((CAP_PLCIInterface(plci) == SIP_D_CHANNEL) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x08) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(SIP) ---*/
#if defined(NT_D_CHANNEL)
	if (IsNtChannel(CAP_PLCIInterface(plci)) && (Param2 > 0) && (Param2 <= D3_MAX_PLCI)) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x08) == 0) {
	    	return FALSE;
	    }
	    SET_WORD (&Ind[4], (_cword)(CAP_PLCIAdr(Param2 - 1)));
	} else
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
    SET_WORD (&Ind[4], (_cword) Param2);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), 0, 0);
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;

    return TRUE;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(CCBS) || defined(MWI) || defined(CF_NT) || defined(SIP) || defined (MCID)
static void FacilityIndByController(_cmsg *cmsg, BYTE *Msg, _cdword NotificationMask) {
    __ApplsFirstNext    afn[1];
    _cdword CapiController;

    CapiController = cmsg->adr.adrController; /* Controller retten, wird von FACILITY_IND_HEADER ¸berschrieben */
    CA_APPLDATA_FIRST(afn);
    do {
        _cap20_appl *pAppl = (_cap20_appl *)afn->Buffer;
        assert (pAppl != 0);
        if (pAppl->inuse == FALSE) continue;
		if (pAppl->NotificationMask[CAPI_INDEX + CapiController - 1] & NotificationMask) {
			FACILITY_IND_HEADER(cmsg, pAppl->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + CapiController));
			FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
			FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Msg;
			CAPI_PUT_CMSG (cmsg);
        }
    }
    while (CA_APPLDATA_NEXT(afn) != NULL);
}

#endif
#if defined(CCBS) || defined(SIP)

#if defined (SIP)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsInd_SIP (_cmsg *cmsg, D3_CCBSSETUPINFO *pInfo) {
    static BYTE Ind[14] = {
        0x09, 0x0f,0x40,
        0x06, 0x00,0x00, 0x00,0x00,0x00,0x00
    };

    SET_DWORD(&Ind[4], (_cdword) pInfo->FacilityHandle);
    SET_WORD (&Ind[8], (_cword) pInfo->CCBSCallLinkageID);

	/* die CCBS Aktivierung ist verbindungslos, deshalb an alle verteilen */
	FacilityIndByController(cmsg, Ind, 0x80);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsStatusInd_SIP (_cmsg *cmsg, D3_CCBSSETUPINFO *pInfo) {
    static BYTE Ind[6] = {
        0x05, 0x0e,0xc0,
        0x02, 0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword) pInfo->CCBSStatusReport);

	/* die CCBS Aktivierung ist verbindungslos, deshalb an alle verteilen */
	FacilityIndByController(cmsg, Ind, 0x80);
    return FALSE;
}
#endif /* defined (SIP) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    static BYTE Ind[14] = {
        0x0d, 0x0f,0x00,
        0x0a, 0x00,0x00, 0x00,0x00,0x00,0x00, 0x00,0x00, 0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    SET_DWORD(&Ind[6], (_cdword) pInfo->FacilityHandle);

    if (pInfo->SuppServReason == 0x0000) {
        SET_WORD (&Ind[10], (_cword) pInfo->CCBSRecallMode);
        SET_WORD (&Ind[12], (_cword) pInfo->CD[0].CCBSReference);
    }
	FacilityIndByController(cmsg, Ind, 0x80);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsDeactivateInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    static BYTE Ind[10] = {
        0x09, 0x10,0x00,
        0x06, 0x00,0x00, 0x00,0x00,0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    SET_DWORD(&Ind[6], (_cdword) pInfo->FacilityHandle);

	FacilityIndByController(cmsg, Ind, 0x80);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsInterrogateInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned TotalSize, count, size[5];

    assert (pInfo->CDcount <= 5);
    if (pInfo->CDcount > 5) return FALSE;
    memset (&size[0], 0, sizeof(size));

    TotalSize = 0;
    if (pInfo->SuppServReason == 0x0000) {
        for (count=0; count< pInfo->CDcount; count++) {
            size[count] += 1 +                  /* plus dem LÑngenbyte */
                sizeof(_cword) +                /* CCBSReference */
                sizeof(_cword) +                /* CIPValue */
                pInfo->CD[count].BC[0] + 1 +
                pInfo->CD[count].LLC[0] + 1 +
                pInfo->CD[count].HLC[0] + 1 +
                pInfo->CD[count].FacilityPartyNumberOfB[0] + 1 +
                pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1 +
                pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1;
            TotalSize += size[count];
        }
    }
    TotalSize += 4 + sizeof(_cword) + sizeof(_cdword) + sizeof(_cword) + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, TotalSize);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x0011);
    SET_WORD (&Ind[4],  (_cword)  pInfo->SuppServReason);
    SET_DWORD(&Ind[6],  (_cdword) pInfo->FacilityHandle);
    SET_WORD (&Ind[10], (_cword)  pInfo->CCBSRecallMode);
    Ind[12] = 0;     /* LÑnge CCBS Instances struct */
    p = &Ind[13];
    if (pInfo->SuppServReason == 0x0000) {
        /*----- Hier CCBS Instances einfÅgen -----*/
        Ind[12] = (BYTE) (size[0] + size[1] + size[2] + size[3] + size[4]);
        for (count=0; count< pInfo->CDcount; count++) {
            p[0] = (BYTE) (size[count] - 1);
            SET_WORD(&p[1], (_cword) pInfo->CD[count].CCBSReference);
            SET_WORD(&p[3], (_cword) Message2CIP(
                                    pInfo->CD[count].BC,
                                    pInfo->CD[count].HLC,
                                    0xFFFFFFFF, NULL)
            );
            p += 5;
            memcpy(p, pInfo->CD[count].BC,  pInfo->CD[count].BC[0] + 1);
            p += pInfo->CD[count].BC[0] + 1;
            memcpy(p, pInfo->CD[count].LLC, pInfo->CD[count].LLC[0] + 1);
            p += pInfo->CD[count].LLC[0] + 1;
            memcpy(p, pInfo->CD[count].HLC, pInfo->CD[count].HLC[0] + 1);
            p += pInfo->CD[count].HLC[0] + 1;
            memcpy(p, pInfo->CD[count].FacilityPartyNumberOfB, pInfo->CD[count].FacilityPartyNumberOfB[0] + 1);
            p += pInfo->CD[count].FacilityPartyNumberOfB[0] + 1;
            memcpy(p, pInfo->CD[count].FacilityPartySubaddressOfB, pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1);
            p += pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1;
            memcpy(p, pInfo->CD[count].InitiatorPartySubaddressOfA, pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1);
            p += pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1;
        }
    }

    Ind[3] = (BYTE) (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

	FacilityIndByController(cmsg, Ind, 0x80);

#if defined (DEBUG)
    MEM_SubCheck(0);
#endif
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsCallInd (_cmsg *cmsg, PLCI plci, D3_CCBSINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x12,0x00, 0x02, 0x00,0x00 };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), CAP_MessageNumber++, CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsInfoRetainInd (_cmsg *cmsg, PLCI plci, D3_CCBSINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x13,0x80, 0x02, 0x00,0x00 };
    unsigned curAppl;

    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_CCBS_INFORETAIN, CAP_PLCIApplId (plci), &curAppl)) {
        return FALSE;
    }

    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x80) == 0) {
        return FALSE;
    }

    SET_WORD(&Ind[4], (_cword) pInfo->CCBSCallLinkageID);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), CAP_MessageNumber++, CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsEraseLinkIdInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) +
        pInfo->CalledPartyNumber[0] + 1 +
        pInfo->CalledPartySubaddress[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x800D);
    SET_WORD(&Ind[4], (_cword)pInfo->CCBSCallLinkageID);
    p = &Ind[6];
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    memcpy(p, pInfo->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
    p += pInfo->CalledPartySubaddress[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x80);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsStatusInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->CD[0].BC[0] + 1 +
        pInfo->CD[0].LLC[0] + 1 +
        pInfo->CD[0].HLC[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1 +
        pInfo->CalledPartySubaddress [0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x800E);
    SET_WORD(&Ind[4], (_cword)pInfo->CCBSRecallMode);
    SET_WORD(&Ind[6], (_cword)pInfo->CD[0].CCBSReference);
    SET_WORD(&Ind[8], (_cword)Message2CIP(
                                    pInfo->CD[0].BC,
                                    pInfo->CD[0].HLC,
                                    0xFFFFFFFF, NULL)
    );
    p = &Ind[10];
    memcpy(p, pInfo->CD[0].BC, pInfo->CD[0].BC[0] + 1);
    p += pInfo->CD[0].BC[0] + 1;
    memcpy(p, pInfo->CD[0].LLC, pInfo->CD[0].LLC[0] + 1);
    p += pInfo->CD[0].LLC[0] + 1;
    memcpy(p, pInfo->CD[0].HLC, pInfo->CD[0].HLC[0] + 1);
    p += pInfo->CD[0].HLC[0] + 1;
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    memcpy(p, pInfo->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
    p += pInfo->CalledPartySubaddress[0] + 1;
    Ind[3] = (BYTE) (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x80);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsRemoteFreeInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->CD[0].BC[0] + 1 +
        pInfo->CD[0].LLC[0] + 1 +
        pInfo->CD[0].HLC[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1 +
        pInfo->CalledPartySubaddress[0] + 1 +
        pInfo->CD[0].FacilityPartyNumberOfB[0] + 1 +
        pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x800F);
    SET_WORD(&Ind[4], (_cword)pInfo->CCBSRecallMode);
    SET_WORD(&Ind[6], (_cword)pInfo->CD[0].CCBSReference);
    SET_WORD(&Ind[8], (_cword)Message2CIP(
            pInfo->CD[0].BC,
            pInfo->CD[0].HLC,
            0xFFFFFFFF, NULL)
    );
    p = &Ind[10];
    memcpy(p, pInfo->CD[0].BC, pInfo->CD[0].BC[0] + 1);
    p += pInfo->CD[0].BC[0] + 1;
    memcpy(p, pInfo->CD[0].LLC, pInfo->CD[0].LLC[0] + 1);
    p += pInfo->CD[0].LLC[0] + 1;
    memcpy(p, pInfo->CD[0].HLC, pInfo->CD[0].HLC[0] + 1);
    p += pInfo->CD[0].HLC[0] + 1;
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    memcpy(p, pInfo->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
    p += pInfo->CalledPartySubaddress[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartyNumberOfB, pInfo->CD[0].FacilityPartyNumberOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartyNumberOfB[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartySubaddressOfB, pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x80);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsBFreeInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->CD[0].BC[0] + 1 +
        pInfo->CD[0].LLC[0] + 1 +
        pInfo->CD[0].HLC[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1 +
        pInfo->CalledPartySubaddress [0] + 1 +
        pInfo->CD[0].FacilityPartyNumberOfB[0] + 1 +
        pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8010);
    SET_WORD(&Ind[4], (_cword)pInfo->CCBSRecallMode);
    SET_WORD(&Ind[6], (_cword)pInfo->CD[0].CCBSReference);
    SET_WORD(&Ind[8], (_cword)Message2CIP(
            pInfo->CD[0].BC,
            pInfo->CD[0].HLC,
            0xFFFFFFFF, NULL)
    );
    p = &Ind[10];
    memcpy(p, pInfo->CD[0].BC, pInfo->CD[0].BC[0] + 1);
    p += pInfo->CD[0].BC[0] + 1;
    memcpy(p, pInfo->CD[0].LLC, pInfo->CD[0].LLC[0] + 1);
    p += pInfo->CD[0].LLC[0] + 1;
    memcpy(p, pInfo->CD[0].HLC, pInfo->CD[0].HLC[0] + 1);
    p += pInfo->CD[0].HLC[0] + 1;
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    memcpy(p, pInfo->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
    p += pInfo->CalledPartySubaddress[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartyNumberOfB, pInfo->CD[0].FacilityPartyNumberOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartyNumberOfB[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartySubaddressOfB, pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x80);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsEraseInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->CD[0].BC[0] + 1 +
        pInfo->CD[0].LLC[0] + 1 +
        pInfo->CD[0].HLC[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1 +
        pInfo->CalledPartySubaddress[0] + 1 +
        pInfo->CD[0].FacilityPartyNumberOfB[0] + 1 +
        pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8011);
    SET_WORD(&Ind[4], (_cword)pInfo->CCBSRecallMode);
    SET_WORD(&Ind[6], (_cword)pInfo->CD[0].CCBSReference);
    SET_WORD(&Ind[8], (_cword)pInfo->CCBSEraseReason);
    SET_WORD(&Ind[10],(_cword)Message2CIP(
            pInfo->CD[0].BC,
            pInfo->CD[0].HLC,
            0xFFFFFFFF, NULL)
    );
    p = &Ind[12];
    memcpy(p, pInfo->CD[0].BC, pInfo->CD[0].BC[0] + 1);
    p += pInfo->CD[0].BC[0] + 1;
    memcpy(p, pInfo->CD[0].LLC, pInfo->CD[0].LLC[0] + 1);
    p += pInfo->CD[0].LLC[0] + 1;
    memcpy(p, pInfo->CD[0].HLC, pInfo->CD[0].HLC[0] + 1);
    p += pInfo->CD[0].HLC[0] + 1;
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    memcpy(p, pInfo->CalledPartySubaddress, pInfo->CalledPartySubaddress[0] + 1);
    p += pInfo->CalledPartySubaddress[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartyNumberOfB, pInfo->CD[0].FacilityPartyNumberOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartyNumberOfB[0] + 1;
    memcpy(p, pInfo->CD[0].FacilityPartySubaddressOfB, pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1);
    p += pInfo->CD[0].FacilityPartySubaddressOfB[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x80);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcbsStopAlertingInd (_cmsg *cmsg, D3_CCBSINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x12,0x80, 0x02, 0x00,0x00 };

    SET_WORD(&Ind[4], (_cword)pInfo->CD[0].CCBSReference);
    FacilityIndByController(cmsg, Ind, 0x80);
    return FALSE;
}
#endif  /* defined (CCBS) */

#if defined(CCNR)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcnrInfoRetainInd (_cmsg *cmsg, PLCI plci, D3_CCNRINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x15,0x80, 0x02, 0x00,0x00 };
    unsigned curAppl;

    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_CCNR_INFORETAIN, CAP_PLCIApplId (plci), &curAppl)) {
        return FALSE;
    }

    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x80) == 0) {
        return FALSE;
    }

    SET_WORD(&Ind[4], (_cword) pInfo->CCBSCallLinkageID);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), CAP_MessageNumber++, CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcnrInd (_cmsg *cmsg, D3_CCNRINFO *pInfo) {
    static BYTE Ind[14] = {
        0x0d, 0x15,0x00,
        0x0a, 0x00,0x00, 0x00,0x00,0x00,0x00, 0x00,0x00, 0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    SET_DWORD(&Ind[6], (_cdword) pInfo->FacilityHandle);

    if (pInfo->SuppServReason == 0x0000) {
        SET_WORD (&Ind[10], (_cword) pInfo->CCBSRecallMode);
        SET_WORD (&Ind[12], (_cword) pInfo->CD[0].CCBSReference);
    }
    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CcnrInterrogateInd (_cmsg *cmsg, D3_CCNRINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned TotalSize, count, size[5];

    assert (pInfo->CDcount <= 5);
    if (pInfo->CDcount > 5) return FALSE;
    memset (&size[0], 0, sizeof(size));

    TotalSize = 0;
    if (pInfo->SuppServReason == 0x0000) {
        for (count=0; count< pInfo->CDcount; count++) {
            size[count] += 1 +                  /* plus dem L‰ngenbyte */
                sizeof(_cword) +                /* CCBSReference */
                sizeof(_cword) +                /* CIPValue */
                pInfo->CD[count].BC[0] + 1 +
                pInfo->CD[count].LLC[0] + 1 +
                pInfo->CD[count].HLC[0] + 1 +
                pInfo->CD[count].FacilityPartyNumberOfB[0] + 1 +
                pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1 +
                pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1;
            TotalSize += size[count];
        }
    }
    TotalSize += 4 + sizeof(_cword) + sizeof(_cdword) + sizeof(_cword) + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, TotalSize);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x0016);
    SET_WORD (&Ind[4],  (_cword)  pInfo->SuppServReason);
    SET_DWORD(&Ind[6],  (_cdword) pInfo->FacilityHandle);
    SET_WORD (&Ind[10], (_cword)  pInfo->CCBSRecallMode);
    Ind[12] = 0;     /* L‰nge CCBS Instances struct */
    p = &Ind[13];
    if (pInfo->SuppServReason == 0x0000) {
        /*----- Hier CCBS Instances einf¸gen -----*/
        Ind[12] = (BYTE) (size[0] + size[1] + size[2] + size[3] + size[4]);
        for (count=0; count< pInfo->CDcount; count++) {
            p[0] = (BYTE) (size[count] - 1);
            SET_WORD(&p[1], (_cword) pInfo->CD[count].CCBSReference);
            SET_WORD(&p[3], (_cword) Message2CIP(
                                    pInfo->CD[count].BC,
                                    pInfo->CD[count].HLC,
                                    0xFFFFFFFF, NULL)
            );
            p += 5;
            memcpy(p, pInfo->CD[count].BC,  pInfo->CD[count].BC[0] + 1);
            p += pInfo->CD[count].BC[0] + 1;
            memcpy(p, pInfo->CD[count].LLC, pInfo->CD[count].LLC[0] + 1);
            p += pInfo->CD[count].LLC[0] + 1;
            memcpy(p, pInfo->CD[count].HLC, pInfo->CD[count].HLC[0] + 1);
            p += pInfo->CD[count].HLC[0] + 1;
            memcpy(p, pInfo->CD[count].FacilityPartyNumberOfB, pInfo->CD[count].FacilityPartyNumberOfB[0] + 1);
            p += pInfo->CD[count].FacilityPartyNumberOfB[0] + 1;
            memcpy(p, pInfo->CD[count].FacilityPartySubaddressOfB, pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1);
            p += pInfo->CD[count].FacilityPartySubaddressOfB[0] + 1;
            memcpy(p, pInfo->CD[count].InitiatorPartySubaddressOfA, pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1);
            p += pInfo->CD[count].InitiatorPartySubaddressOfA[0] + 1;
        }
    }

    Ind[3] = (BYTE) (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);

#if defined (DEBUG)
    MEM_SubCheck(0);
#endif
    MEM_SubFree (0, Ind);
    return FALSE;
}
#endif /* defined (CCNR) */

#if defined(CF_NT)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfInterrogateNumbersReq (_cmsg *cmsg, D3_CFSETUPINFO *pInfo)
{
    static BYTE Ind[10] = {
        0x07, 0x0c,0x40,
        0x04, 0x00,0x00,0x00,0x00
    };

    SET_DWORD (&Ind[4], (_cdword)pInfo->FacilityHandle);

    FacilityIndByController(cmsg, Ind, 0x0010);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfInterrogateParametersReq (_cmsg *cmsg, D3_CFSETUPINFO *pInfo)
{
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cdword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserNumber[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x400b);
    SET_DWORD(&Ind[4],  (_cdword)pInfo->FacilityHandle);
    SET_WORD (&Ind[8],  (_cword)pInfo->TypeOfCallForwarding);
    SET_WORD (&Ind[10], (_cword)pInfo->BasicService);
    p = &Ind[12];
    memcpy(p, pInfo->ServedUserNumber, pInfo->ServedUserNumber[0] + 1);
    p += pInfo->ServedUserNumber[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x0010);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfActivateReq (_cmsg *cmsg, D3_CFSETUPINFO *pInfo)
{
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cdword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserNumber[0] + 1 +
        pInfo->ForwardedToNumber[0] + 1 +
        pInfo->ForwardedToSubaddress[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x4009);
    SET_DWORD(&Ind[4],  (_cdword)pInfo->FacilityHandle);
    SET_WORD (&Ind[8],  (_cword)pInfo->TypeOfCallForwarding);
    SET_WORD (&Ind[10], (_cword)pInfo->BasicService);
    p = &Ind[12];
    memcpy(p, pInfo->ServedUserNumber, pInfo->ServedUserNumber[0] + 1);
    p += pInfo->ServedUserNumber[0] + 1;
    memcpy(p, pInfo->ForwardedToNumber, pInfo->ForwardedToNumber[0] + 1);
    p += pInfo->ForwardedToNumber[0] + 1;
    memcpy(p, pInfo->ForwardedToSubaddress, pInfo->ForwardedToSubaddress[0] + 1);
    p += pInfo->ForwardedToSubaddress[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x0010);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfDeactivateReq (_cmsg *cmsg, D3_CFSETUPINFO *pInfo)
{
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cdword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserNumber[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x400a);
    SET_DWORD(&Ind[4],  (_cdword)pInfo->FacilityHandle);
    SET_WORD (&Ind[8],  (_cword)pInfo->TypeOfCallForwarding);
    SET_WORD (&Ind[10], (_cword)pInfo->BasicService);
    p = &Ind[12];
    memcpy(p, pInfo->ServedUserNumber, pInfo->ServedUserNumber[0] + 1);
    p += pInfo->ServedUserNumber[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x0010);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfCallDeflectionReq (_cmsg *cmsg, PLCI plci, D3_CFSETUPINFO *pInfo)
{
    BYTE *Ind, *p;
    unsigned size;
                    
    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x0010) == 0) {
    	return FALSE;
    }
    size = 4 + sizeof(_cword) +
        pInfo->ForwardedToNumber[0] + 1 +
        pInfo->ForwardedToSubaddress[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x400d);
    SET_DWORD(&Ind[4], (_cword)pInfo->PresentationAllowed);
    p = &Ind[6];
    memcpy(p, pInfo->ForwardedToNumber, pInfo->ForwardedToNumber[0] + 1);
    p += pInfo->ForwardedToNumber[0] + 1;
    memcpy(p, pInfo->ForwardedToSubaddress, pInfo->ForwardedToSubaddress[0] + 1);
    p += pInfo->ForwardedToSubaddress[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), CAP_MessageNumber++, CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    MEM_SubFree (0, Ind);
    return FALSE;
}
#endif /* #if defined(CT_NT) */

#if defined(CF)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfActivateInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    static BYTE Ind[10] = {
        0x09, 0x09,0x00,
        0x06, 0x00,0x00, 0x00,0x00,0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    SET_DWORD (&Ind[6], (_cdword)pInfo->FacilityHandle);

    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfDeactivateInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    static BYTE Ind[10] = {
        0x09, 0x0a,0x00,
        0x06, 0x00,0x00, 0x00,0x00,0x00,0x00
    };

    SET_WORD(&Ind[4], (_cword)pInfo->SuppServReason);
    SET_DWORD (&Ind[6], (_cdword)pInfo->FacilityHandle);

    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfInterrogateParametersInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    BYTE *Ind, *p, *q;
    unsigned totalsize, size = 0;
    int count, i;

    totalsize = 1 + sizeof(_cword) + 1 + sizeof(_cword) + sizeof(_cdword) + 1;
    if (pInfo->SuppServReason == 0x0000) {
        for (count=0; count< pInfo->IntResultCount; count++) {
            size += 1 +                         /* plus dem Laengenbyte */
                sizeof(_cword) +                /* Type of CF */
                sizeof(_cword) +                /* Basic Service */
                pInfo->IntResult[count].ServedUserNumber[0] + 1 +
                pInfo->IntResult[count].ForwardedToNumber[0] + 1 +
                pInfo->IntResult[count].ForwardedToSubaddress[0] + 1;
        }
        totalsize += size + 6;  /* 6 Byte Sicherheit, falls nach hinten geschoben wird */
    }
    Ind = (BYTE *)MEM_SubAlloc(NULL, totalsize);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x000b);
    SET_WORD (&Ind[4],  (_cword)  pInfo->SuppServReason);
    SET_DWORD(&Ind[6],  (_cdword) pInfo->FacilityHandle);
    Ind[10] = 0;     /* LÑnge Instances struct */
    if (pInfo->SuppServReason == 0x0000) {
        /*----- Hier Interrogate Response Instances einfÅgen -----*/
        if (size < 255) {
            Ind[10] = (_cbyte)size;
            p = &Ind[11];
        }
        else {
            Ind[10] = 255;
            SET_WORD(&Ind[11], (_cword)size);
            p = &Ind[13];
            size += 2;
        }
        q = p;
        for (count=0; count< pInfo->IntResultCount; count++) {
            SET_WORD(&p[1], (_cword) pInfo->IntResult[count].Procedure);
            SET_WORD(&p[3], (_cword) pInfo->IntResult[count].BasicService);
            q += 5;
            memcpy(q,
                pInfo->IntResult[count].ServedUserNumber,
                pInfo->IntResult[count].ServedUserNumber[0] + 1);
            q += pInfo->IntResult[count].ServedUserNumber[0] + 1;
            memcpy(q,
                pInfo->IntResult[count].ForwardedToNumber,
                pInfo->IntResult[count].ForwardedToNumber[0] + 1);
                q += pInfo->IntResult[count].ForwardedToNumber[0] + 1;
            memcpy(q,
                pInfo->IntResult[count].ForwardedToSubaddress,
                pInfo->IntResult[count].ForwardedToSubaddress[0] + 1);
                q += pInfo->IntResult[count].ForwardedToSubaddress[0] + 1;
            p[0] = (BYTE)(q - p - 1);
            p = q;
        }
    }
    size += 1 + sizeof(_cdword) + sizeof(_cword);
    if (size < 255) {
        Ind[3] = (_cbyte)size;
    }
    else {
        Ind[3] = 255;
        i = size - 1;
        for (;;) {
            Ind[6 + i] = Ind[4 + i];  /*----- 2 Byte nach hinten schieben -----*/
            if (i == 0) break;
            i--;
        }
        SET_WORD(&Ind[4], (_cword)size);
        size += 2;
    }
    size += 1 + sizeof(_cword);
    if (size < 255) {
        Ind[0] = (_cbyte)size;
    }
    else {
        Ind[0] = 255;
        i = size - 1;
        for (;;) {
            Ind[3 + i] = Ind[1 + i];  /*----- 2 Byte nach hinten schieben -----*/
            if (i == 0) break;
            i--;
        }
        SET_WORD(&Ind[1], (_cword)size);
    }

    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);

#if defined (DEBUG)
    MEM_SubCheck(0);
#endif
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfInterrogateNumbersInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned totalsize, size = 0;
    int count, i;

    totalsize = 1 + sizeof(_cword) + 1 + sizeof(_cword) + sizeof(_cdword) + 1;
    if (pInfo->SuppServReason == 0x0000) {
        for (count=0; count< pInfo->ServedUserNumberCount; count++) {
            size += pInfo->ServedUserNumberList[count].ServedUserNumber[0] + 1;
        }
        totalsize += size + 6;  /* 6 Byte Sicherheit, falls nach hinten geschoben wird */
    }
    Ind = (BYTE *)MEM_SubAlloc(NULL, totalsize);
    if (Ind == 0) return FALSE;

    SET_WORD (&Ind[1],  0x000c);
    SET_WORD (&Ind[4],  (_cword)  pInfo->SuppServReason);
    SET_DWORD(&Ind[6],  (_cdword) pInfo->FacilityHandle);
    Ind[10] = 0;     /* LÑnge Instances struct */
    if (pInfo->SuppServReason == 0x0000) {
        /*----- Hier Interrogate Response Instances einfÅgen -----*/
        if (size < 255) {
            Ind[10] = (_cbyte)size;
            p = &Ind[11];
        }
        else {
            Ind[10] = 255;
            SET_WORD(&Ind[11], (_cword)size);
            p = &Ind[13];
            size += 2;
        }
        for (count=0; count< pInfo->ServedUserNumberCount; count++) {
            memcpy(p,
                pInfo->ServedUserNumberList[count].ServedUserNumber,
                pInfo->ServedUserNumberList[count].ServedUserNumber[0] + 1);
            p += pInfo->ServedUserNumberList[count].ServedUserNumber[0] + 1;
        }
    }
    size += 1 + sizeof(_cdword) + sizeof(_cword);
    if (size < 255) {
        Ind[3] = (_cbyte)size;
    }
    else {
        Ind[3] = 255;
        i = size - 1;
        for (;;) {
            Ind[6 + i] = Ind[4 + i];  /*----- 2 Byte nach hinten schieben -----*/
            if (i == 0) break;
            i--;
        }
        SET_WORD(&Ind[4], (_cword)size);
        size += 2;
    }
    size += 1 + sizeof(_cword);
    if (size < 255) {
        Ind[0] = (_cbyte)size;
    }
    else {
        Ind[0] = 255;
        i = size - 1;
        for (;;) {
            Ind[3 + i] = Ind[1 + i];  /*----- 2 Byte nach hinten schieben -----*/
            if (i == 0) break;
            i--;
        }
        SET_WORD(&Ind[1], (_cword)size);
    }
    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);

#if defined (DEBUG)
    MEM_SubCheck(0);
#endif
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfCallDeflectionInd (_cmsg *cmsg, PLCI plci, D3_CFINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x0d,0x00, 0x02, 0x00,0x00 };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);

    FACILITY_IND_HEADER(cmsg, CAP_PLCIApplId (plci), CAP_MessageNumber++, CAP_PLCIAdr(plci));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfActivateNotificationInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserNumber[0] + 1 +
        pInfo->ForwardedToNumber[0] + 1 +
        pInfo->ForwardedToSubaddress[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8006);
    SET_WORD(&Ind[4], (_cword)pInfo->Procedure);
    SET_WORD(&Ind[6], (_cword)pInfo->BasicService);
    p = &Ind[8];
    memcpy(p, pInfo->ServedUserNumber, pInfo->ServedUserNumber[0] + 1);
    p += pInfo->ServedUserNumber[0] + 1;
    memcpy(p, pInfo->ForwardedToNumber, pInfo->ForwardedToNumber[0] + 1);
    p += pInfo->ForwardedToNumber[0] + 1;
    memcpy(p, pInfo->ForwardedToSubaddress, pInfo->ForwardedToSubaddress[0] + 1);
    p += pInfo->ForwardedToSubaddress[0] + 1;
    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x30);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfDeactivateNotificationInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserNumber[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8007);
    SET_WORD(&Ind[4], (_cword)pInfo->Procedure);
    SET_WORD(&Ind[6], (_cword)pInfo->BasicService);
    p = &Ind[8];
    memcpy(p, pInfo->ServedUserNumber, pInfo->ServedUserNumber[0] + 1);
    p += pInfo->ServedUserNumber[0] + 1;
    Ind[3] = (BYTE) (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x30);
    MEM_SubFree (0, Ind);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CfDiversionInformationInd (_cmsg *cmsg, D3_CFINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 4 + sizeof(_cword) + sizeof(_cword) + sizeof(_cword) +
        pInfo->ServedUserSubaddress[0] + 1 +
        pInfo->CallingNumber[0] + 1 +
        pInfo->CallingSubaddress[0] + 1 +
        pInfo->OriginalCalledNumber[0] + 1 +
        pInfo->LastDivertingNumber[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8008);
    SET_WORD(&Ind[4], (_cword)pInfo->BasicService);
    SET_WORD(&Ind[6], (_cword)pInfo->DiversionReason);
    SET_WORD(&Ind[8], (_cword)pInfo->LastDivertingReason);
    p = &Ind[10];
    memcpy(p, pInfo->ServedUserSubaddress, pInfo->ServedUserSubaddress[0] + 1);
    p += pInfo->ServedUserSubaddress[0] + 1;
    memcpy(p, pInfo->CallingNumber, pInfo->CallingNumber[0] + 1);
    p += pInfo->CallingNumber[0] + 1;
    memcpy(p, pInfo->CallingSubaddress, pInfo->CallingSubaddress[0] + 1);
    p += pInfo->CallingSubaddress[0] + 1;
    memcpy(p, pInfo->OriginalCalledNumber, pInfo->OriginalCalledNumber[0] + 1);
    p += pInfo->OriginalCalledNumber[0] + 1;
    memcpy(p, pInfo->LastDivertingNumber, pInfo->LastDivertingNumber[0] + 1);
    p += pInfo->LastDivertingNumber[0] + 1;

    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;

    Ind[3] = (BYTE)  (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x30);
    MEM_SubFree (0, Ind);
    return FALSE;
}
#endif  /* defined (CF) */

#if defined (MWI)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL MWIActivateInd (_cmsg *cmsg, D3_MWIINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x13,0x00, 0x02, 0x00,0x00 };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL MWIDeactivateInd (_cmsg *cmsg, D3_MWIINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x14,0x00, 0x02, 0x00,0x00 };

    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
    FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, (_cdword)(_cword)(CAPI_INDEX + cmsg->adr.adrController));
    FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    CAPI_PUT_CMSG (cmsg);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL MWIIndicateInd (_cmsg *cmsg, D3_MWIINFO *pInfo) {
    BYTE *Ind, *p;
    unsigned size;

    size = 1 + 4 + sizeof(_cword) + sizeof(_cdword) +
        sizeof(_cword) + sizeof(_cword) +
        pInfo->ControllingUserNumber[0] + 1 +
        pInfo->ControllingUserProvidedNumber[0] + 1 +
        pInfo->GeneralizedTime[0] + 1 +
        pInfo->CalledPartyNumber[0] + 1;

    Ind = (BYTE *)MEM_SubAlloc(NULL, size);
    if (Ind == 0) return FALSE;

    SET_WORD(&Ind[1], 0x8014);
    SET_WORD(&Ind[4], (_cword)pInfo->BasicService);
    SET_DWORD(&Ind[6], (_cdword)pInfo->NumberOfMessages);
    SET_WORD(&Ind[10], (_cword)pInfo->MessageStatus);
    SET_WORD(&Ind[12], (_cword)pInfo->MessageReference);
    p = &Ind[14];
    memcpy(p, pInfo->ControllingUserNumber, pInfo->ControllingUserNumber[0] + 1);
    p += pInfo->ControllingUserNumber[0] + 1;
    memcpy(p, pInfo->ControllingUserProvidedNumber, pInfo->ControllingUserProvidedNumber[0] + 1);
    p += pInfo->ControllingUserProvidedNumber[0] + 1;
    memcpy(p, pInfo->GeneralizedTime, pInfo->GeneralizedTime[0] + 1);
    p += pInfo->GeneralizedTime[0] + 1;
    memcpy(p, pInfo->CalledPartyNumber, pInfo->CalledPartyNumber[0] + 1);
    p += pInfo->CalledPartyNumber[0] + 1;
    Ind[3] = (BYTE) (p - &Ind[4]);
    Ind[0] = (BYTE) (Ind[3] + 3);

    FacilityIndByController(cmsg, Ind, 0x100);
    MEM_SubFree (NULL, Ind);
    return FALSE;
}
#endif  /* defined (MWI) */
#if defined (MCID)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL MCIDRequestInd (_cmsg *cmsg, PLCI plci, D3_MCIDINFO *pInfo) {
    static BYTE Ind[6] = { 0x05, 0x0e,0x00, 0x02, 0x00,0x00 };
    SET_WORD(&Ind[4], (_cword) pInfo->SuppServReason);
#if defined(SIP)
	if ((CAP_PLCIInterface(plci) == SIP_D_CHANNEL) && (plci >= D3_MAX_PLCI)) {
    	FacilityIndByController(cmsg, Ind, 0x40);
    	return FALSE;
	} else
#endif /*--- #if defined(SIP) ---*/
    if (CheckPLCI(plci, (CAP_PLCISTATE *)VS_MCID_REQUEST_IND, CAP_PLCIApplId (plci), NULL))
        return FALSE;
#if defined(SIP)
	if ((CAP_PLCIInterface(plci) == SIP_D_CHANNEL) && (pInfo->ApplId != CAP_PLCIApplId (plci))) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x40) == 0) {
	    	return FALSE;
	    }
		pInfo->ApplId = CAP_PLCIApplId (plci);
	} else
#endif /*--- #if defined(SIP) ---*/
#if defined(NT_D_CHANNEL)
	if (IsNtChannel(CAP_PLCIInterface(plci))) {
	    if ((CAP_PLCIApplNotificationMask(plci, CAP_PLCIApplId (plci)) & 0x40) == 0) {
	    	return FALSE;
	    }
		pInfo->ApplId = CAP_PLCIApplId (plci);
	}
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
	{
    	FACILITY_IND_HEADER(cmsg, (_cword)pInfo->ApplId, CAP_MessageNumber++, CAP_PLCIAdr(plci));
    	FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
    	FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
    	CAPI_PUT_CMSG (cmsg);
	}
    return FALSE;
}
#endif  /* defined (MCID) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SUPPL_SERVICES)
static BOOL SupplServiceInd(_cmsg *cmsg, PLCI plci, D3_SupplServiceINFO *pSupplServInfo) {
    int     ReturnValue = 0;
    assert (pSupplServInfo != NULL) ;
    switch (pSupplServInfo->SupplServiceTyp) {
#   if defined(CF) || defined(CF_NT)
    case TypCF:
    {    
#       if defined(CF_NT)

    	if (((plci >= D3_MAX_PLCI) && (IsNtChannel(CAP_PLCIInterface(plci - D3_MAX_PLCI)))) ||
	    	(IsNtChannel(CAP_PLCIInterface(plci)))) {
            D3_CFSETUPINFO   *pInfo = &((D3_SupplServiceSETUP_INFO *)pSupplServInfo)->SupplServiceInfo.CFInfo;

            switch (pInfo->Operation) {
            case CFInterrogateServedUserNumbers:
                ReturnValue = CfInterrogateNumbersReq (cmsg, pInfo);
                break;
            case CFInterrogationDiversion:
                ReturnValue = CfInterrogateParametersReq (cmsg, pInfo);
                break;
            case CFActivationDiversion:
                ReturnValue = CfActivateReq (cmsg, pInfo);
                break;
            case CFDeactivationDiversion:
                ReturnValue = CfDeactivateReq (cmsg, pInfo);
                break;
            case CFCallDeflection:
                ReturnValue = CfCallDeflectionReq (cmsg, plci, pInfo);
                break;
            default:
                break;
            }                                         
            MEM_SubFree(NULL, pSupplServInfo);
            return ReturnValue;
        }
        else
#       endif /* #if defined(CF_NT) */
#       if defined(CF)        
        {
        D3_CFINFO   *pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
        switch (pInfo->Operation) {
        case CFActivationDiversion:
            ReturnValue = CfActivateInd (cmsg, pInfo);
            break;
        case CFDeactivationDiversion:
            ReturnValue = CfDeactivateInd (cmsg, pInfo);
            break;
        case CFInterrogationDiversion:
            ReturnValue = CfInterrogateParametersInd (cmsg, pInfo);
            if (pInfo->IntResultCount > 0)
            MEM_SubFree(NULL, pInfo->IntResult);
            break;
        case CFInterrogateServedUserNumbers:
            ReturnValue = CfInterrogateNumbersInd (cmsg, pInfo);
            if (pInfo->ServedUserNumberCount > 0)
            MEM_SubFree(NULL, pInfo->ServedUserNumberList);
            break;
        case CFCallDeflection:
            ReturnValue = CfCallDeflectionInd (cmsg, plci, pInfo);
            break;
        case CFActivationStatusNotificationDiv:
            ReturnValue = CfActivateNotificationInd (cmsg, pInfo);
            break;
        case CFDeactivationStatusNotificationDiv:
            ReturnValue = CfDeactivateNotificationInd (cmsg, pInfo);
            break;
        case CFDiversionInformation:
            ReturnValue = CfDiversionInformationInd (cmsg, pInfo);
            break;
        case CFCallRerouteing:
        case CFDivertingLegInformation1:
        case CFDivertingLegInformation2:
        case CFDivertingLegInformation3:
        case CFIncomingCallAccepted:
        case CFNumberOfDiversionsExceeded:
        case CFNotActivated:
        case CFRequestAlreadyAccepted:
            break;
        }   /* switch (pInfo->Operation) */
        MEM_SubFree(NULL, pSupplServInfo);
        return ReturnValue;
        }
#       endif
    }
#   endif   /* CF */

#   if defined(CCBS) || defined(SIP)
    case TypCCBS:
    {
    D3_CCBSINFO *pInfo = &pSupplServInfo->SupplServiceInfo.CCBSInfo;
    switch (pInfo->Operation) {
#if defined (SIP)
	/* in den SIP Indications ist eine D3_CCBSSETUPINFO Struktur enthalten */
    case CCBSRequest | 0x4000:
        ReturnValue = CcbsInd_SIP(cmsg, (D3_CCBSSETUPINFO *)pInfo);
        break;
    case CCBSStatusRequest | 0x4000:
        ReturnValue = CcbsStatusInd_SIP(cmsg, (D3_CCBSSETUPINFO *)pInfo);
        break;
#endif /* defined (SIP) */
    case CCBSRequest:
        ReturnValue = CcbsInd(cmsg, pInfo);
        break;
    case CCBSInterrogate:
        ReturnValue = CcbsInterrogateInd(cmsg, pInfo);
        break;
    case CCBSDeactivate:
        ReturnValue = CcbsDeactivateInd(cmsg, pInfo);
        break;
    case CCBSCall:
        ReturnValue = CcbsCallInd(cmsg, plci, pInfo);
        break;
    case CCBSStatusRequest:
        ReturnValue = CcbsStatusInd(cmsg, pInfo);
        break;
    case CallInfoRetain:
        ReturnValue = CcbsInfoRetainInd(cmsg, plci, pInfo);
        break;
    case EraseCallLinkageID:
        ReturnValue = CcbsEraseLinkIdInd(cmsg, pInfo);
        break;
    case CCBSRemoteUserFree:
        ReturnValue = CcbsRemoteFreeInd(cmsg, pInfo);
        break;
    case CCBSBFree:
        ReturnValue = CcbsBFreeInd(cmsg, pInfo);
        break;
    case CCBSErase:
        ReturnValue = CcbsEraseInd(cmsg, pInfo);
        break;
    case CCBSStopAlerting:
        ReturnValue = CcbsStopAlertingInd(cmsg, pInfo);
        break;
    case InvalidCallLinkageID:
    case InvalidCCBSReference:
    case LongTermDenial:
    case ShortTermDenial:
    case CCBSIsAlreadyActivated:
    case AlreadyAccepted:
    case OutgoingCCBSQueueFull:
    case CallFailureReasonNotBusy:
    case NotReadyForCall:
        break;

        }   /* switch (pInfo->Operation) */
    MEM_SubFree(NULL, pSupplServInfo);
    return ReturnValue;
    }
#   endif   /* if defined(CCBS) */

#   if defined(CCNR)
    case TypCCNR:
    {
    D3_CCNRINFO *pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
    switch (pInfo->Operation) {
    case CCNRRequest:
        ReturnValue = CcnrInd(cmsg, pInfo);
        break;
    case CCNRInterrogate:
        ReturnValue = CcnrInterrogateInd(cmsg, pInfo);
        break;
    case CCNRCallInfoRetain:
        ReturnValue = CcnrInfoRetainInd(cmsg, plci, pInfo);
        break;
        }   /* switch (pInfo->Operation) */
    MEM_SubFree(NULL, pSupplServInfo);
    return ReturnValue;
    }
#   endif   /* if defined(CCNR) */

#   if defined(MWI)
    case TypMWI:
    {
    D3_MWIINFO *pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
    switch (pInfo->Operation) {
    case MWIActivate:
        ReturnValue = MWIActivateInd(cmsg, pInfo);
        break;
    case MWIDeactivate:
        ReturnValue = MWIDeactivateInd(cmsg, pInfo);
        break;
    case MWIIndicate:
        ReturnValue = MWIIndicateInd(cmsg, pInfo);
        break;
    case MWIInvalidReceivingUserNr:
    case MWIReceivingUserNotSubscribed:
    case MWIControllingUserNotRegistered:
    case MWIIndicationNotDelivered:
    case MWIMaxNumOfControllingUsersReached:
    case MWIMaxNumOfActiveInstancesReached:
        break;
        }
        MEM_SubFree(NULL, pSupplServInfo);
        return ReturnValue;
    }
#   endif /* MWI */

#   if defined(MCID)
    case TypMCID:
    {
    D3_MCIDINFO *pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
    switch (pInfo->Operation) {
    case MCIDRequest:
        ReturnValue = MCIDRequestInd(cmsg, plci, pInfo);
        break;
    }
    MEM_SubFree(NULL, pSupplServInfo);
    return ReturnValue;
    }
#   endif   /* MCID */
    default:
        MEM_SubFree(NULL, pSupplServInfo);
        break;
    }
    return ReturnValue;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void _NotifyInd ( _cmsg *cmsg, PLCI plci, BYTE *NotificationIndicator, unsigned curAppl ) {
#if defined(NT_D_CHANNEL)
    /* zur Unterscheidung zwischen internem und externem Halten */
    static BYTE HoldInd_local[] =           { 3, 0x00, 0xC0, 0    };
    static BYTE RetrieveInd_local[] =       { 3, 0x01, 0xC0, 0    };
#endif
    static BYTE HoldInd[] =                 { 3, 0x00, 0x80, 0    };
    static BYTE RetrieveInd[] =             { 3, 0x01, 0x80, 0    };
    static BYTE SuspendInd[] =              { 3, 0x02, 0x80, 0    };
    static BYTE ResumeInd[] =               { 3, 0x03, 0x80, 0    };
    static BYTE CTAlertInd[] =              { 3, 0x09, 0x80, 0    };
    static BYTE CTActiveInd[] =             { 3, 0x0A, 0x80, 0    };
    static BYTE PTY3EstablInd[] =           { 3, 0x0B, 0x80, 0    };
    static BYTE PTY3DiscInd[] =             { 3, 0x0C, 0x80, 0    };
    static BYTE CFCallIsDivertingInd[] =    { 3, 0x04, 0x80, 0    };
    static BYTE CFDiversionActivatedInd[] = { 3, 0x05, 0x80, 0    };
    BYTE    *Ind = NULL;
    _cdword InfoMask;

    InfoMask = CAP_PLCIApplNotificationMaskbyI(plci, curAppl);

    if (NotificationIndicator[1] == 0) return;
    switch (NotificationIndicator[2] & 0x7F) {
    case 0x79:
        if (InfoMask & 0x01) {
#if defined(NT_D_CHANNEL)
            if (NotificationIndicator[0] == 0) {
            	Ind = HoldInd_local;
		        CAP_PLCIState(plci) = CAP_PLCI_STATE_HELD;
			} else
#endif
            Ind = HoldInd;
        }
        break;
    case 0x7A:
        if (InfoMask & 0x01) {
#if defined(NT_D_CHANNEL)
            if (NotificationIndicator[0] == 0) {
            	Ind = RetrieveInd_local;
        		CAP_PLCIState(plci) = CAP_PLCI_STATE_ACT;
            } else
#endif
            Ind = RetrieveInd;
        }
        break;
    case 0x00:
        if (InfoMask & 0x02) Ind = SuspendInd;
        break;
    case 0x01:
        if (InfoMask & 0x02) Ind = ResumeInd;
        break;
    case 0x69:
        if (InfoMask & 0x04) Ind = CTAlertInd;
        break;
    case 0x6A:
        if (InfoMask & 0x04) Ind = CTActiveInd;
        break;
    case 0x62:
        if (InfoMask & 0x08) Ind = PTY3EstablInd;
        break;
    case 0x63:
        if (InfoMask & 0x08) Ind = PTY3DiscInd;
        break;
    case 0x7b:
        if (InfoMask & 0x10) Ind = CFCallIsDivertingInd;
        break;
    case 0x68:
        if (InfoMask & 0x10) Ind = CFDiversionActivatedInd;
        break;
    }
    if (Ind) {
        FACILITY_IND_HEADER(cmsg, CAP_PLCIApplIdbyI (plci, curAppl), CAP_MessageNumber++, CAP_PLCIAdr(plci));
        FACILITY_IND_FACILITYSELECTOR(cmsg) = 0x0003;
        FACILITY_IND_FACILITYINDICATIONPARAMETER(cmsg) = Ind;
        CAPI_PUT_CMSG (cmsg);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL NotifyInd (_cmsg *cmsg, PLCI plci, BYTE *NotificationIndicator) {
    unsigned i;
    unsigned curAppl;
    assert ((unsigned)plci < D3_MAX_PLCI);
    for (i = 0; i < CAP_PLCINumAppls(plci); i++) {
        if (!CheckPLCI(plci, (CAP_PLCISTATE *)VS_NOTIFY_IND, CAP_PLCIApplIdbyI(plci, i),
        &curAppl)) {
            _NotifyInd  (cmsg, plci, NotificationIndicator, curAppl);
        }
    }
    MEM_SubFree(NULL, NotificationIndicator);
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL CheckForHeldPLCI (PLCI plci /* , _cword ApplId */) {
#if 0
    /*--- nur die 'eigene' Anwendung darf den gehaltenen PLCI verbinden ---*/
    return CheckPLCI (plci, (CAP_PLCISTATE *)VS_HELD, ApplId, NULL);
#else
    /*--- auch andere Anwendungen duerfen den gehaltenen PLCI verbinden ---*/
    /*--- deswegen nur den State pr¸fen ---*/
    return ((unsigned)plci >= (unsigned)D3_MAX_PLCI) ||
        (CAP_PLCIActState(plci) == NULL) ||
        (CAP_PLCIState(plci) != CAP_PLCI_STATE_HELD);
#endif
}

#endif /*----- SUPPL_SERVICES -----*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL ListenReq (_cmsg *cmsg) {
    _cap20_appl *pAppl;
    int     Interface = GetInterface(cmsg);

    pAppl = (_cap20_appl *) CA_APPLDATA (cmsg->ApplId);
    if (!pAppl) {
        LISTEN_CONF_INFO(cmsg) = ERR_IllegalApplicationNumber;
        return TRUE;
    }

    pAppl->InfoMask[Interface] = LISTEN_REQ_INFOMASK(cmsg);
    pAppl->CIPmask[Interface] = LISTEN_REQ_CIPMASK(cmsg);
    pAppl->CIPmask2[Interface] = LISTEN_REQ_CIPMASK2(cmsg);
    cmsg->Info = 0;

    CAPI_RebuildD3Mask(Interface, TRUE);

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
static BOOL SelectBProtocolReq (_cmsg *cmsg, PLCI plci) {

    unsigned                    curAppl;
    static _cap20_proto                 OldProto;

    SELECT_B_PROTOCOL_CONF_INFO(cmsg) = CheckPLCI(plci, (CAP_PLCISTATE *)VS_SELECT_B_PROTOCOL_REQ, cmsg->ApplId, &curAppl);
    /*----- ist einer der zugeordneten KanÑle schon aktiv -----*/
    if (!SELECT_B_PROTOCOL_CONF_INFO(cmsg) && CAPI_BActiv (plci)) {
        SELECT_B_PROTOCOL_CONF_INFO(cmsg) = ERR_MessageNotSupportedInCurrentState;
    }
    if ((SELECT_B_PROTOCOL_CONF_INFO(cmsg) == ERR_MessageNotSupportedInCurrentState)
        && (CAP_PLCIStatebyI (plci, curAppl) == CAP_PLCI_STATE_6)) return FALSE;

#if defined(VCOMM2)
    if (IsNoVCOMMRessourceAvailable(cmsg, plci))
    {
        SELECT_B_PROTOCOL_CONF_INFO(cmsg) = ERR_MessageNotSupportedInCurrentState;
    }
#endif
    if (SELECT_B_PROTOCOL_CONF_INFO(cmsg) == 0) {
        assert (CAP_PLCIIsOwned (plci));
        assert (CAP_PLCIIsOwningAppl (plci, curAppl));

        OldProto = *CAP_PLCIProtocol(plci);
        /*--- kein BChannelAllocMode pruefen (Probleme mit CAPI 1.1) ---*/
        /*--- und wg. TestProtokoll so tun, als sei ChannelAlloc kein Thema ---*/
        CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation = (unsigned) -1;
        SELECT_B_PROTOCOL_CONF_INFO(cmsg) = CAPI_ProtocolSetParameter(cmsg, plci, -1, FALSE);
        if (! CAP_ERROR(SELECT_B_PROTOCOL_CONF_INFO(cmsg))) {
            /*--- jetzt aber ChannelAlloc wieder restaurieren... ---*/
            CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation = OldProto.BChannelInformation.BCH_Operation;
            /*--- und (neue) Protokolle aktivieren ---*/
            CAPI_ProtocolActivate(plci);
        } else {
            /*--- Fehler im SelectProtokoll, d.h. alte Protokolle gelten weiter. ---*/
            *CAP_PLCIProtocol(plci) = OldProto;
        }
    }
    return TRUE;
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CopyAdditionalInformations(_cmsg *cmsg, D3_SETUP_INFO *pD3SetupInfo) {
    if (cmsg->AdditionalInfo == CAPI_COMPOSE) {
        SCopy (pD3SetupInfo->KeypadFacility, cmsg->Keypadfacility, CAP20_KEYPADFACILITY_LEN);
        SCopy (pD3SetupInfo->UserUserData, cmsg->Useruserdata, CAP20_USERUSERDATA_LEN);
        SCopy (pD3SetupInfo->FacilityDataArray, cmsg->Facilitydataarray, CAP20_FACILITYDATAARRAY_LEN);
#   if !defined (TR6)
        if (cmsg->SendingComplete && (cmsg->SendingComplete[0] >= 2)) {
            pD3SetupInfo->SendingComplete = EXTRACT_WORD(&cmsg->SendingComplete[1]);
    }
#   endif
        if (!cmsg->BChannelinformation) return;
        if (cmsg->BChannelinformation[0] < 2) return;

        switch (EXTRACT_WORD(&cmsg->BChannelinformation[1])) {
        case 0:
            pD3SetupInfo->ChannelUsage = cu_UseBChannel;
            break;
        case 1:
            pD3SetupInfo->ChannelUsage = cu_UseDChannel;
            break;
        case 2:
            pD3SetupInfo->ChannelUsage = cu_UseNoChannel;
            break;
        case 3:
            pD3SetupInfo->ChannelUsage = cu_UseBChannel;
            break;
#if !defined(TR6)
        case 4:
            pD3SetupInfo->ChannelUsage = cu_UseBChannel;
            assert (CAP20_CHI_LEN >= cmsg->BChannelinformation[3]);
            SCopy(pD3SetupInfo->ChannelInformation, &cmsg->BChannelinformation[3], CAP20_CHI_LEN);
            break;
#endif
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CAP_DInitPLCI (PLCI p, unsigned NumOfAppls, BOOL Initiator, int Interface) {

    CAP_DFinitPLCI(p);

    CAP_PLCIpAppls(p) = (_cap20_appl **)MEM_SubAlloc (0, NumOfAppls * sizeof (_cap20_appl *));
    if (!CAP_PLCIpAppls (p)) return 0;
    CAP_PLCIStates(p) = (CAP_PLCISTATE *)MEM_SubAlloc (0, NumOfAppls * sizeof (CAP_PLCISTATE));
    if (!CAP_PLCIStates(p)) {
        CAP_DFinitPLCI(p);
        return 0;
    }
    memset (CAP_PLCIpAppls(p), 0, NumOfAppls * sizeof (_cap20_appl *));
    memset (CAP_PLCIStates(p), 0, NumOfAppls * sizeof (CAP_PLCISTATE));
    CAP_PLCIAdr(p) = (_cdword)((_cword)((((p)+1) << 8) | (CAPI_INDEX+Interface+1)));
    CAP_PLCINumAppls(p) = NumOfAppls;
    CAP_PLCIInitiator(p) = Initiator;
    CAP_PLCIProtocol(p)->BChannelInformation.BCH_Operation = (unsigned) -1;
    CAP_PLCIProtocol(p)->Interface = Interface;
    CAP_PLCIInterface(p) = Interface;
    CAP_PLCIDChan(p) = ChM_CreateChanId(ChC_DChanId, Interface);
    return 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CAP_DAddApplId (PLCI p, _cword ApplId, unsigned i) {

    assert (CAP_PLCIpAppls(p) != 0);
    assert (i < CAP_PLCINumAppls(p));

    CAP_PLCIpApplbyI(p, i) = (_cap20_appl *)CA_APPLDATA (ApplId);

    assert (CAP_PLCIpApplbyI(p, i) != 0);
    assert (CAP_PLCIApplIdbyI(p, i) == ApplId);

    return 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CAP_DFinitPLCI(PLCI p) {
#   if defined(_transputer) && (! defined(OLDB1NIE))
    if (CAP_PLCIPreparedNCCI(p))
    {
        CA_UNPREPARE_NCCI(CAP_PLCIApplId(p), CAP_PLCIPreparedNCCI(p));
        CAP_PLCIPreparedNCCI(p) = NULL;
    }
#   endif
    CAP_MgtFinitPLCI(p);
    if (CAP_PLCIpAppls(p) != 0) MEM_SubFree (0, CAP_PLCIpAppls(p));
    if (CAP_PLCIStates(p) != 0) MEM_SubFree (0, CAP_PLCIStates(p));
    memset (&CAP20_P[p], 0, sizeof(CAP20_P[p]));
    CAP_PLCIBChan(p) = UNDEF_BCHAN;
    if (p >= D3_MAX_PLCI) {
        CAP_PLCIInterface(p) = p - D3_MAX_PLCI;
        CAP_PLCIDChan(p) = ChM_CreateChanId(ChC_DChanId, p - D3_MAX_PLCI);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword CheckPLCI(PLCI plci, CAP_PLCISTATE *state, _cword ApplId, unsigned *pcurAppl) {
    unsigned curAppl;
    /* PLCI range ¸berpr¸fen */
    if ((unsigned)plci >= (unsigned)D3_MAX_PLCI) return ERR_IllegalPLCI;
    /* ApplId ¸berpr¸fen */
    for (curAppl = 0; curAppl < CAP_PLCINumAppls(plci); curAppl++) {
        if (CAP_PLCIApplIdbyI(plci, curAppl) == ApplId) break;
    }
    if (curAppl >= CAP_PLCINumAppls(plci)) return ERR_IllegalPLCI;
    /* ApplId setzen */
    if (pcurAppl) *pcurAppl = curAppl;
    /* State ¸berpr¸fen */
    do {
        if (CAP_PLCIStatebyI(plci, curAppl) == *state) {
            return 0;
        }
        state++;
    }
    while (*state != CAP_PLCI_STATE_0);
    if (CAP_PLCIStatebyI(plci, curAppl) == CAP_PLCI_STATE_0) return ERR_IllegalPLCI;
    return ERR_MessageNotSupportedInCurrentState;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cword CAP_DCheckPLCI(PLCI plci, CAP_PLCISTATE *state, _cword ApplId) {
    unsigned curAppl;
    _cword ret = CheckPLCI(plci, state, ApplId, &curAppl);
    if (ret == ERR_MessageNotSupportedInCurrentState) {
        /*--- plci ist zumindest valid, deshalb Zugriffe ok ---*/
        /*--- jetzt Spezialfall EarlyB3 pr¸fen ---*/
        if ( IsEarlyB3(plci) &&
            (CAP_PLCIStatebyI(plci, curAppl) == CAP_PLCI_STATE_1)
           ) {
            return 0;
        }
    }
    return ret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
PLCI CAP_DGetPLCI(BCHAN BCh) {
    PLCI    plci;
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        if (CAP_PLCIBChan(plci) == BCh) return plci;
    }
    return NO_PLCI;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cstruct SCopy (_cstruct Dest, _cstruct Src, int maxlen) {
    if (!Src) Src = (_cstruct) "\0";
    Dest[0] = (BYTE) __min (Src[0], maxlen);
    if (Dest[0]) _fmemcpy (&Dest[1], &Src[1], Dest[0]);
    return Dest;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL CAP_DIsAnyPLCIInUse(void) {
    PLCI    plci;
    unsigned     i;
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
        /*----- CAP_PLCINumAppls (plci) == 0 <==> plci not allocated -----*/
        for (i = 0; i < CAP_PLCINumAppls (plci); i++) {
            if (CAP_PLCIStatebyI (plci, i) !=  CAP_PLCI_STATE_0) {
                return TRUE;
            }
        }
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_SETUP_INFO *Alloc_D3CAPIParam(void) {
    D3_SETUP_INFO *pD3Param;

    pD3Param = (D3_SETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SETUP_INFO) );
    if (pD3Param != 0) {
        memset( pD3Param, 0, sizeof(D3_SETUP_INFO) );
    }
    return pD3Param;
}

#if defined(VCOMM2)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL IsTransparent (_cap20_B1Protocol B1Proto) {
    switch (B1Proto) {
#if defined(FAX)
    case CAP20_B1_T30:
#endif
#if defined (MODEM)
    case CAP20_B1_MODEM:
#endif
#if defined (GSM)
    case CAP20_B1_ISO3309:
#endif
    case CAP20_B1_Bit64:
    case CAP20_B1_V110:
    case CAP20_B1_Bit56:
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL IsNoVCOMMRessourceAvailable(_cmsg *cmsg, PLCI OwnPlci) {
    PLCI    plci;
    int     isTransp = 0;
    int     isHdlc = 0;
    for (plci = 0; plci < D3_MAX_PLCI; plci++) {
    /*--- unused PLCIs z‰hlen nicht ---*/
        if (CAP_PLCINumAppls (plci) == 0) continue;
    /*--- wenn sp‰teres Protokoll in cmsg, eigenen PLCI ignorieren ---*/
    if (cmsg && plci == OwnPlci) continue;
    /*--- gehaltene PLCIs z‰hlen nicht ---*/
    if (CAP_PLCIIsOwned(plci) && CAP_PLCIState(plci) == CAP_PLCI_STATE_HELD) continue;
    /*--- z‰hlen der Verbindungen ---*/
        if (IsTransparent(CAP_PLCIProtocol(plci)->B1Proto))
            isTransp++;
        else
            isHdlc++;
    }
    if (cmsg) {
    /*--- Protokoll in cmsg ist relevant ---*/
        if (cmsg->BProtocol != CAPI_DEFAULT) {
            if (IsTransparent((_cap20_B1Protocol)SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg)))
                isTransp++;
            else
                isHdlc++;
    }
    else {
            isHdlc++;
    }
    }
    return (isTransp > 1) || ((isTransp == 1) && (isHdlc > 0)) ;
}
#endif

