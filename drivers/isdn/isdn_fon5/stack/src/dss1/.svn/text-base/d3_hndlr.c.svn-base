/*---------------------------------------------------------------------------*\
 * $Id: d3_hndlr.c 1.209 2006/10/16 17:09:34Z strevisany Exp $

 * $Log: d3_hndlr.c $
 * Revision 1.209  2006/10/16 17:09:34Z  strevisany
 * Revision 1.208  2006/07/18 10:37:29Z  strevisany
 * - Zusatzfunktionen f¸r SIP-DTrace
 * Revision 1.207  2006/06/27 14:26:29Z  strevisany
 * Revision 1.206  2005/11/28 13:30:51Z  strevisany
 * - CCBS/CCNR Nummernarray war ein Byte zu kurz
 * Revision 1.205  2005/09/01 08:32:14Z  strevisany
 * - Bkanal bei incomming calls fest erst beim Connect reservieren
 * Revision 1.204  2005/08/29 09:38:39Z  strevisany
 * - UserUser Info auch in State 6,7,9
 * Revision 1.203  2005/06/24 07:22:50Z  strevisany
 * - D2 Abbau sofort wieder mit Aufbau begegnen wenn D2_ON und F!Box
 * Revision 1.202  2005/06/21 09:49:54Z  strevisany
 * - einige Speicherfreigabefehler in Fehlerf‰llen berichtigt
 * Revision 1.201  2005/06/20 08:54:37Z  strevisany
 * - bei D2_ON sofort Wiederaufbau versuchen, wenn vom Netz abgebaut wird
 * Revision 1.200  2005/03/02 13:50:34Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.199  2005/02/18 12:05:54Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.198  2005/02/16 14:39:54Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.197  2005/02/08 16:18:32Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.196  2005/02/08 13:52:53Z  MPlein
 * -MP: Warnings entfernt
 * Revision 1.195  2005/02/08 13:33:44Z  MPlein
 * -MP: D3_Handler() im externen File
 * Revision 1.194  2005/02/03 15:02:12Z  MPlein
 * -MP: SIP/POTS getrennt
 * Revision 1.193  2005/02/02 15:46:31Z  strevisany
 * Revision 1.192  2005/02/02 15:39:15Z  strevisany
 * - Hold/Retrieve f¸r SIP-NT-Seite jetzt richtig
 * Revision 1.191  2005/02/02 12:27:04Z  strevisany
 * Revision 1.190  2005/01/31 16:17:54Z  strevisany
 * - POTS-Bugfix: 10s Incomplete-Timer wird auch in Releaseversion nach jeder Ziffer gestartet
 * - POTS-Bugfix: 40s Proceeding-Timer wird auch in Releaseversion gestartet
 * Revision 1.189  2005/01/28 13:15:07Z  strevisany
 * - POTS-Timer_IND konnten illegalen Speicher freigeben
 * - POTS-Incomming kommt mit fehlender HW Resource klar
 * Revision 1.188  2005/01/20 13:17:44Z  strevisany
 * - POTS: CLIP-Erkennung komplett ¸berarbeitet
 * Revision 1.187  2004/12/20 13:31:11Z  strevisany
 * - BChannel vor RETRIEVE_IND bei SIP
 * Revision 1.186  2004/12/17 13:01:18Z  strevisany
 * - Early B3 auch f¸r SIP NT Seite
 * Revision 1.185  2004/12/14 08:32:25Z  strevisany
 * Revision 1.184  2004/12/10 11:46:03Z  broesicke
 * ƒnderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.183  2004/12/02 14:47:37Z  strevisany
 * Revision 1.182  2004/12/01 14:49:17Z  strevisany
 * - ECT fuer SIP dazu
 * Revision 1.181  2004/11/25 14:52:58Z  strevisany
 * - Hold/Retrieve auch f¸r SIP
 * Revision 1.180  2004/11/25 09:31:38Z  strevisany
 * - *31# bei aol wieder raus- > voipd Verantwortung
 * Revision 1.179  2004/11/18 14:15:12Z  broesicke
 * Anpassung an C_PASSIV Umgebung
 * Revision 1.178  2004/11/05 11:05:27Z  broesicke
 * Revision 1.177  2004/11/05 10:33:14Z  broesicke
 * Revision 1.176  2004/10/01 10:39:18Z  strevisany
 * - Auch ein Release_req gehoert in die LocalQueue
 * Revision 1.175  2004/09/10 20:12:35Z  strevisany
 * - POTS Klingel WA gegen Gleichtaktstˆrungen
 * Revision 1.174  2004/09/09 14:24:53Z  JGlagau
 * - NP/JG: 64Bit Bugfix typecasting f¸r Channel.
 * Revision 1.173  2004/08/31 12:48:54Z  strevisany
 * - SIP Overlaped Sending Timer 4-10s je nach 'Mittelwert der Tipgeschwindigkeit'
 * Revision 1.172  2004/08/25 16:06:33Z  strevisany
 * - Bei AOL '*31#' vor Rufnummern, wenn CLIR
 * Revision 1.171  2004/08/24 08:10:46Z  JGlagau
 * - JGlagau: 64Bit Anpassungen.
 * Revision 1.170  2004/08/23 07:27:29Z  NPansch
 * - NP/JG: Bugfix 64-Bit
 * Revision 1.169  2004/08/20 08:21:10Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.168  2004/08/11 15:30:45Z  strevisany
 * - POTS: Keypads sammeln und nach 5s im FacilityData als Keypads weiterreichen
 * Revision 1.167  2004/08/06 13:50:11Z  strevisany
 * - POTS-Hanler verbessert
 * Revision 1.165  2004/07/26 09:39:39Z  strevisany
 * - SendingComplete bei POTS und Timer ab 2 Ziffern (sendet '#')
 * Revision 1.164  2004/07/20 14:31:00Z  strevisany
 * - Cause im FacilityData bei SIP und Mapper SIP->Capi
 * Revision 1.163  2004/07/14 16:37:16Z  strevisany
 * - Progresstoene jetzt bei SIP von Blockebene generiert
 * - NL_Establish_Ind an Caufbauende Seite bei SIP erst nach NL_Establish_Resp von anderer seite
 * Revision 1.162  2004/06/25 08:27:03Z  strevisany
 * - POTS Keypad¸berwachung jetzt in Telefonaplikation
 * Revision 1.161  2004/06/23 09:50:28Z  strevisany
 * Revision 1.160  2004/06/18 08:04:19Z  strevisany
 * Revision 1.159  2004/06/18 08:03:04Z  strevisany
 * Revision 1.158  2004/06/17 13:55:20Z  strevisany
 * Revision 1.157  2004/06/17 07:56:21Z  strevisany
 * Defines bereinigt
 * Revision 1.156  2004/06/16 06:09:34Z  strevisany
 * Revision 1.155  2004/06/15 17:36:07Z  strevisany
 * - SIP Nummern-Regeln im UserUserData beim Connect_Req
 * Revision 1.154  2004/06/15 16:25:22Z  strevisany
 * Revision 1.153  2004/06/15 16:23:02Z  strevisany
 * Revision 1.152  2004/06/10 13:16:25Z  strevisany
 * Revision 1.151  2004/06/10 09:28:12Z  strevisany
 * Revision 1.150  2004/06/10 08:13:55Z  strevisany
 * Revision 1.149  2004/06/07 11:31:34Z  broesicke
 * Revision 1.148  2004/06/07 09:14:19Z  strevisany
 * Revision 1.147  2004/06/07 09:10:05Z  strevisany
 * Revision 1.146  2004/06/01 11:49:35Z  broesicke
 * DEFINES f¸r Schnittstellenimplementierung entfernt
 * Revision 1.145  2004/05/28 12:43:34Z  ugillieron
 * Revision 1.144  2004/05/28 12:30:52Z  broesicke
 * Revision 1.143  2004/05/26 11:20:27Z  broesicke
 * Revision 1.142  2004/05/26 08:14:08Z  broesicke
 * Revision 1.141  2004/05/17 20:38:16Z  strevisany
 * Revision 1.140  2004/05/17 19:25:17Z  strevisany
 * Revision 1.139  2004/05/17 14:55:47Z  strevisany
 * Revision 1.138  2004/05/14 15:19:44Z  strevisany
 * Revision 1.137  2004/05/11 16:34:58Z  klinde
 * erste POTS-Handler Implementation
 * Revision 1.136  2004/05/10 10:09:44Z  strevisany
 * Revision 1.135  2004/05/07 11:27:50Z  strevisany
 * Revision 1.134  2004/04/28 15:41:15Z  strevisany
 * Revision 1.133  2004/04/27 12:59:27Z  klinde
 * CA_PRINTF mit #ifdef DEBUG geklammert
 * Revision 1.132  2004/04/27 12:38:24Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.131  2004/04/21 13:26:01Z  strevisany
 * Revision 1.130  2004/04/15 15:35:22Z  strevisany
 * Revision 1.129  2004/04/05 09:39:16Z  strevisany
 * Revision 1.128  2004/03/30 11:49:26Z  strevisany
 * Revision 1.127  2004/03/18 16:58:52Z  strevisany
 * Revision 1.126  2004/03/16 14:36:00Z  strevisany
 * - SIP mit B-Kanalnutzung ¸ber 2. Controller
 * Revision 1.125  2004/03/15 12:22:18Z  strevisany
 * - SIP-Routing hinzugefuegt
 * Revision 1.123  2002/11/14 16:11:27Z  mpommerenke
 * - MaPom: Apassungen f¸r DSL_2AB (BlackFin)
 * Revision 1.122  2002/09/06 11:47:07Z  klinde
 * - KL: TROJA incl. Overlap Sending & Call Forwarding
 * Revision 1.121  2002/06/10 12:01:48Z  klinde
 * - KL: neue TROJA Implementation
 * Revision 1.120  2002/04/15 14:10:29Z  klinde
 * - KL: TROJA: Fix, Rufnummer bei ankommenden Rufen
 * Revision 1.119  2002/04/02 10:30:28Z  klinde
 * Call Reference wird mit Ablauf des Netzwerktimers T312 ung¸ltig gemacht
 * Revision 1.118  2002/02/28 10:10:08Z  klinde
 * neue Troja Implementation
 * Revision 1.117  2001/06/27 10:39:47Z  klinde
 * akzeptieren der Facility Message in den States 7 und 9 f¸r Call Deflection
 * Revision 1.116  2001/02/06 10:58:11Z  Strevisany
 * - ST: ALERT_REQ mit SendingComplete erzeugt CallProceeding statt Alert
 * Revision 1.115  2001/02/01 10:23:55Z  HJOrtmann
 * - HOJ/ST: CallProc nur erstes Mal nach RemoteWakeup
 * Revision 1.114  2001/01/31 16:13:31Z  HJOrtmann
 * - HOJ/KL: memsets
 * Revision 1.113  2001/01/31 15:07:49Z  HJOrtmann
 * - HJO/KL: memset f¸r CF vergessen
 * Revision 1.112  2000/12/01 10:26:26Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.111  2000/09/25 11:14:27Z  HJOrtmann
 * - KL: SupplService 0x3303 bei Timeout unterst¸tzen
 * Revision 1.110  2000/08/16 11:45:05Z  HJOrtmann
 * - Sven: FRITZX aufraeumen
 * Revision 1.109  2000/08/11 10:51:07Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.108  2000/08/10 15:08:07Z  HJOrtmann
 * - Sven: wg. 16bit Compiler include Pfad ‰ndern
 * Revision 1.107  2000/08/02 14:51:41Z  HJOrtmann
 * - HJO/Sven: CallProc final
 * Revision 1.106  2000/08/02 07:56:59Z  HJOrtmann
 * - HJO: CallProceeding senden (patchbar, default=ja)
 * Revision 1.105  2000/07/28 12:00:57Z  HJOrtmann
 * - HJO: CA_WakeupControl nut bei LISTE_ƒnderung aufrufen )ScheduleKontext)
 * Revision 1.104  2000/07/10 14:23:01Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.103  2000/05/24 15:11:25Z  HJOrtmann
 * - HJO: Speicher freigeben, wenn D2 nicht aktiv und Abbruch von 'oben'
 * Revision 1.102  2000/03/20 13:50:59Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.101  2000/03/10 13:46:10Z  HJOrtmann
 * - HJO: VN3 entf‰llt in Zukunft
 * Revision 1.100  2000/02/15 10:40:24Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung
 * Revision 1.99  2000/02/08 14:26:10Z  HJOrtmann
 * - HJO/ST: 2nd try...
 * Revision 1.98  2000/02/08 14:13:36Z  HJOrtmann
 * - HJO/ST: D2_ON Timer konfigurierbar - default: 3min
 * Revision 1.97  2000/02/02 15:58:38Z  HJOrtmann
 * - HJO/KL: Infos auch im Zustand 4 senden
 * Revision 1.96  1999/12/06 14:17:34Z  HJOrtmann
 * - HJO: auch PICO ¸bersetzbar
 * Revision 1.95  1999/11/17 13:02:51Z  HJOrtmann
 * - HJO/ST: D3Cause merken
 * Revision 1.94  1999/11/08 16:42:39Z  HJOrtmann
 * - HJO: CCBS Call im Fehlerfall korrigiert
 * Revision 1.93  1999/11/08 16:35:44Z  HJOrtmann
 * - HJO: EarlyB3, D2_ON
 * Revision 1.92  1999/09/15 07:28:44Z  MPommerenke
 * - MaPom/Sven: defines korrigiert
 * Revision 1.91  1999/09/14 10:35:28Z  MPommerenke
 * - MaPom/Klinde: MCID erg‰nzt
 * Revision 1.90  1999/09/10 14:11:58Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.89  1999/09/08 12:01:59Z  HJOrtmann
 * - HJO: T310 nur starten, wenn kein Progress IE 1 oder 2 vorher kam
 * Revision 1.88  1999/09/06 13:10:48Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.87  1999/08/18 15:00:59Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.86  1999/08/17 10:08:43Z  HJOrtmann
 * Revision 1.85  1999/08/05 14:38:33Z  HJOrtmann
 * - HJO: Syntax
 * Revision 1.84  1999/08/05 12:51:24Z  HJOrtmann
 * - HJO: CAPIParam immer richtig initalisiert; D2Reestablish ok
 * Revision 1.83  1999/08/05 08:03:43Z  HJOrtmann
 * - HJO/MaPom: SetTimer korrigiert
 * Revision 1.82  1999/08/04 15:41:51Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.81  1999/08/02 14:13:59Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.80  1999/08/02 11:54:09Z  HJOrtmann
 * - HJO/Sven: Setup Wiederholung Bugfix
 * Revision 1.79  1999/07/26 09:51:24  HJOrtmann
 * - Sven: no warnings
 * Revision 1.78  1999/07/26 08:56:37  HJOrtmann
 * - HJO/Sven: Setup Wiederholung Parameter, NotifyInd
 * Revision 1.77  1999/07/01 11:08:47  HJOrtmann
 * - HJO: PICO ¸bersetzbar
 * Revision 1.76  1999/06/29 14:44:18  MPommerenke
 * - MaPom/Klinde: signed/unsigned, timer bchan, 0x34xx causes
 * Revision 1.75  1999/06/11 12:15:25  MPommerenke
 * - Sven/MaPom: fehlende cast's (fritz)
 * Revision 1.74  1999/06/11 09:21:16  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.73  1999/06/09 13:16:49  MPommerenke
 * -KLinde: #ifdef SUPPL_SERVICE
 * Revision 1.72  1999/06/09 12:02:03  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.71  1999/06/08 16:05:30  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.70  1999/06/08 13:51:08  HJOrtmann
 * - HJO: Fehler 3301 korrigiert
 * Revision 1.69  1999/06/08 12:45:03  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.68  1999/06/07 16:43:38  HJOrtmann
 * - HJO: Compilerwarnungen
 * Revision 1.67  1999/06/03 13:20:29  HJOrtmann
 * - HJO: Fehler f¸r C4 korrigiert
 * Revision 1.66  1999/06/02 12:30:51  HJOrtmann
 * - HJO/MaPom: dummer ARM Compiler
 * Revision 1.65  1999/06/01 12:43:10  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.64  1999/05/31 12:40:35  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.63  1999/05/04 13:20:08  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.62  1999/04/22 13:32:24  HJOrtmann
 * - HJO: VCOMM DL_RELEASE_IND in D3 verlagert (wg. D2_State Abfrage)
 * Revision 1.61  1999/03/02 13:02:16  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.60  1999/02/08 09:21:13  HJOrtmann
 * - HJO/ST: DISC in State15 (Suspend)
 * Revision 1.59  1998/11/11 17:28:55  HJOrtmann
 * - HJO: ¸bersetzbar f¸r PICO
 * Revision 1.58  1998/11/03 14:09:35  HJOrtmann
 * - HJO/KL: CancelLocalQueue muss Ressourcen freigeben
 * Revision 1.57  1998/10/06 13:54:00  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.56  1998/10/01 11:30:20  HJOrtmann
 * - HJO: nach senden (NNP) auch wieder lˆschen
 * Revision 1.55  1998/09/24 11:46:36  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.54  1998/08/14 14:53:56  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.53  1998/07/27 08:25:12  HJOrtmann
 * - HJO: DL__ --> DL_
 * Revision 1.52  1998/07/24 10:49:16  HJOrtmann
 * - HJO/MP: bei USA kann ein PH_DATA_IND vor einem Establish
 *           kommen, dann Ressourcen freigeben
 * Revision 1.51  1998/04/20 12:07:05  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.50  1998/03/04 13:44:58  HJOrtmann
 * - HJO: f¸r FRITZX
 * Revision 1.49  1998/03/03 17:47:40  HJOrtmann
 * - HJO: FRITZX neu: State12 Support
 * Revision 1.48  1998/03/03 13:11:11  HJOrtmann
 * - HJO: ƒnderungen FRITZX: Tx CallProc ermˆglicht
 * Revision 1.47  1998/02/25 12:59:15  HJOrtmann
 * - HJO/KL: 3PTY verbessert
 * Revision 1.46  1998/02/24 10:22:28  HJOrtmann
 * - HJO: RESUME auch bei abgebauter Ebene2 mˆglich
 * Revision 1.45  1998/02/23 14:13:49  HJOrtmann
 * Revision 1.44  1998/02/13 10:29:08  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.43  1998/02/10 14:48:04  HJOrtmann
 * - HJO: RelCause doch drin lassen
 * Revision 1.41  1998/02/06 11:50:47  HJOrtmann
 * - HJO: im State 19 INFO ignorieren
 * Revision 1.40  1998/02/05 12:50:27  HJOrtmann
 * - HJO: bei RELEASE_REQ wieder DISC senden (auﬂer im State 6)
 * Revision 1.39  1998/02/02 17:39:19  HJOrtmann
 * - HJO: f¸r Zulassung Timerwerte modifizieren
 * Revision 1.38  1998/01/22 15:19:18  HJOrtmann
 * - HJO: UAS (MultiD2) not yet
 * Revision 1.37  1998/01/16 15:26:43  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.36  1998/01/13 09:57:16  HJOrtmann
 * Revision 1.35  1998/01/13 09:01:24  HJOrtmann
 * - HJO/KL: FAC senden auch f¸r PLCI orientierte Verbindungen
 * Revision 1.34  1997/12/12 13:25:21  HJOrtmann
 * - HJO: Resume integriert
 * Revision 1.33  1997/10/17 15:38:50  hjortmann
 * - HJO/JS: T1 ohne SupplServices
 * Revision 1.32  1997/10/01 16:38:00  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.31  1997/09/18 14:33:37  hjortmann
 * - HJO: TROJA vorbereitet
 * Revision 1.30  1997/08/01 10:08:07  HJOrtmann
 * - HJO: CHI nicht in Abbau ÅberprÅfen
 * Revision 1.29  1997/05/07 14:37:26  HJORTMANN
 * - HJO: kosmetische Aenderungen
 * Revision 1.28  1997/05/07 13:44:40  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.27  1997/05/06 16:13:44  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.26  1997/05/05 14:42:52  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.25  1997/04/28 07:43:46  HJORTMANN
 * HJO: bei W_LEN(BC)==0, bei P2P kein RelComp
 * Revision 1.24  1997/04/25 11:33:12  HJORTMANN
 * - HJO: bei P2P Verbindungen Setup immer beantworten
 * Revision 1.23  1997/04/25 11:17:13  HJORTMANN
 * - HJO: bei fehlender LISTEN Anforderung Ruf ignorieren (kein RelAck)
 * Revision 1.22  1997/04/18 10:32:00  HJORTMANN
 * - HJO: neue Behandlung des Ablehnens einer Verbindung
 * Revision 1.21  1997/04/09 13:37:36  JSchieberlein.sw.avm
 * - JOSH: Switch_Led -> CM_Switch_Led
 * Revision 1.20  1997/03/14 14:48:22  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.19  1997/02/05 11:23:01  HJORTMANN
 * - HJO: Timer im State 6 eingefÅgt, damit CONNECT_IND aufgelîst werden kann
 * Revision 1.18  1997/02/04 12:02:59  HJORTMANN
 * - HJO: Ignorieren des eingehenden Rufes ohne senden von RelAck
 * Revision 1.17  1997/01/30 15:00:08  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.16  1997/01/23 16:42:00  HJORTMANN
 * - HJO: keine unnîtigen RELEASE_IND bei ankolopfendem Ruf
 * Revision 1.15  1996/12/18 11:16:32  HJORTMANN
 * - HJO: DL_RESET_IND beachten (Abbau im State overlapping send/receive)
 * Revision 1.14  1996/10/31 12:11:49  HJORTMANN
 * - HJO: T1 Led wg. D2 unterstÅtzen
 * Revision 1.13  1996/10/18 14:31:53  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.12  1996/10/14 17:39:42  HJORTMANN
 * - HJO: NL_RELEASE_REQ mit ignore --> SendRelAck
 * Revision 1.11  1996/10/10 18:22:13  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.10  1996/10/07 14:06:35  HJORTMANN
 * - HJO: PLCIKnownToAppl komplett auf D-Kanal verwalten
 * Revision 1.9  1996/10/04 10:57:08  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.8  1996/09/27 10:44:31  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.7  1996/09/24 18:21:02  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.6  1996/09/24 11:36:35  HJORTMANN
 * - HJO/JOSH: T1 énderungen
 * Revision 1.5  1996/09/17 12:27:47  HJORTMANN
 * - HJO: Festverbindungen mit D-Kanal: ConnectAck senden und BKanal aushandeln
 * Revision 1.4  1996/09/09 15:10:07  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.3  1996/09/09 10:52:52  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.2  1996/08/27 13:56:02  HJORTMANN
 * - HJO: lt. ETS 300 102 5.1.6 mu· bei Progress jeder Timer gestoppt werden
 * Revision 1.1  1996/08/19 17:40:38  HJORTMANN
 * Initial revision
 * Revision 1.12  1996/07/26 17:53:20  HJORTMANN
 * Revision 1.11  1996/07/26 12:04:08  HJORTMANN
 * - HJO: incomming call mit CHI D-Kanal
 * Revision 1.10  1996/07/25 22:21:13  DFRIEDEL
 * - Diego: Integration USA
 *          Behandlung der SPID-Registrierung jetzt in d2_link/d2_multi
 *          D3-Message-Filter fÅr USA
 * Revision 1.9  1996/07/19 14:21:06  HJORTMANN
 * - HJO: DEBUG auskommentiert
 * Revision 1.8  1996/07/18 15:22:08  HJORTMANN
 * - HJO: INFO_REQ/IND auf Controller mit Dummy CR
 * Revision 1.7  1996/07/03 13:42:43  HJORTMANN
 * - HJO/Diego: CHI abhÑngig vom D3_State mandatory im Scanner prÅfen
 * Revision 1.6  1996/06/14 08:38:22  HJORTMANN
 * - HJO: Timeout fÅr Release D2 auf 15 Sekunden
 * Revision 1.5  1996/06/11 09:09:52  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.4  1996/06/03 16:20:21  HJORTMANN
 * - HJO: Vorsichtshalber auch im Zustand 11 noch USER_USER akzeptieren
 * Revision 1.3  1996/06/03 13:47:11  HJORTMANN
 * - HJO: User-User Message ab ALERT ohne STATUS Message akzeptieren
 * Revision 1.2  1996/05/28 11:04:44  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.2  1996/05/24 13:11:25  HJORTMANN
 * - HJO: Testausgaben geÑndert
 * Revision 1.1  1996/03/08 16:22:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#include "channel.h"
#include "capi20.h"
#include "cap20.h"
#include "cip.h"
#include "cm.h"

#include "queues.h"
#include "mytimer.h"
#if !defined(D2L) || defined(D2L_NT)
#include "ddata.h"
#endif
#include "d3data.h"
#include "d3_data.h"
#include "d3_scan.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "d3_send.h"
#include "d3_cause.h"
#include "d3_hndlr.h"
#include "facility.h"
#include "lower.h"
#include "d3_te.h"
#if !defined(D2L) || defined(D2L_NT)
#include "d2_multi.h"
#endif
#include "mem_sub.h"
#include "patch.h"
#if defined(T1)
#include "t1_led.h"
#endif

#if defined(FRITZX) && defined(__linux__)
#include "d2_base.h"
#include "b2.h"

#if !defined(KILL_NT_MODE)
#if defined(NT_D_CHANNEL)            
#include "d3n_interface.h"
#endif            
#endif /* #if !defined(KILL_NT_MODE) */
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/

#if !defined(NDEBUG)
#include "debug.h"
#endif
/*--- #define DEBUG ---*/
/*--- #define CA_PRINTF printk ---*/
/*--- #define MSGTYPE(t)              "" ---*/

#if defined(ECT)
#include "fac_ect.h"
#endif
#if defined(PTY3)
#include "fac_3pty.h"
#endif
#if defined(CCBS)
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

#if defined(D2L) && !defined(D2L_NT)
#include "d3_d2l.h"
#if !defined(ALADIN4)
#include "card.h"
#endif
#include "transfer.h"
#endif
#if defined(FRITZX)
#include "manufxi.h"
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

D3_SETUP_INFO DEFAULTCapiParam;
void   *pD3_CAPIParam = &DEFAULTCapiParam;

#if defined(SUPPL_SERVICES)
static D3_SupplServiceSETUP_INFO *pD3_SuppServParam;
#endif

static void Nop(void) {}
static void State_0(void);
static void State_1(void);
static void State_2(void);
static void State_3(void);
static void State_4(void);
static void State_6_9(void);
static void State_7(void);
static void State_8(void);
static void State_10(void);
static void State_11(void);
static void State_12(void);
static void State_15(void);
static void State_17(void);
static void State_19(void);

static struct {
    void(*PFkt) (void);
    USHORT TimerValue;
} D3_STATE[20] = {
    /*---  0 ---*/  { State_0,  0 } ,
    /*---  1 ---*/  { State_1,  0 } ,
    /*---  2 ---*/  { State_2,  0 } ,
    /*---  3 ---*/  { State_3,  0 } ,
    /*---  4 ---*/  { State_4,  0 } ,
    /*---  5 ---*/  { Nop    ,  0 } ,
    /*---  6 ---*/  { State_6_9,0 } ,
    /*---  7 ---*/  { State_7,  0 } ,
    /*---  8 ---*/  { State_8,  0 } ,
    /*---  9 ---*/  { State_6_9,0 } ,
    /*--- 10 ---*/  { State_10, 0 } ,
    /*--- 11 ---*/  { State_11, 0 } ,
    /*--- 12 ---*/  { State_12, 0 } ,
    /*--- 13 ---*/  { Nop    ,  0 } ,
    /*--- 14 ---*/  { Nop    ,  0 } ,
    /*--- 15 ---*/  { State_15, 0 } ,
    /*--- 16 ---*/  { Nop    ,  0 } ,
    /*--- 17 ---*/  { State_17, 0 } ,
    /*--- 18 ---*/  { Nop    ,  0 } ,
    /*--- 19 ---*/  { State_19, 0 }
};


#define D3_Protocoll(x)     D3_STATE[x].PFkt
#define D3_Timer(x)         D3_STATE[x].TimerValue

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocD3Info(void) {
    D3_INFO *pD3Info;

    pD3Info = (D3_INFO *)MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (pD3Info != 0) {
        memcpy( pD3Info, &D3_MsgDataCAPIINFO, sizeof(D3_INFO) );
        pD3Info->BChan = D3_BCh;
    }
    return pD3Info;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeCAPIParams(void) {
    MEM_SubFree(NULL, pD3_CAPIParam);
    pD3_CAPIParam = &DEFAULTCapiParam;
}

static BYTE PENDING_STATUS_FROM_DISC = 0;
static BYTE PENDING_STATUS = 0;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void _SendStatus (BYTE Cause) {
    D3_Send_Status(Cause);
    PENDING_STATUS = 0;
}
#define D3_Send_Status(x)   _SendStatus(x)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CheckPendingStatus(void) {
    if (D3Data.plci == NO_PLCI) return;
    if (PENDING_STATUS) {
        D3_Send_Status(PENDING_STATUS);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(__linux__)
static void D3_SetHoldActiveTimer(void) {
	/* Wir wollen keinen E1-Abbau, daher auch D2-Abbau verhindern! */
    D3I_SetTimerFBOX(D3_Interface, 800); /* wegen bloeder Vst's 800ms Warten */
}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_SetIdleTimer(void) {
    D3I_SetTimer(
    D3_Interface,
    (USHORT) (D2_ON[D3_Interface] ?
    (BYTE)*GET_PATCH_VALUE(D3_Interface, PATCH_D2_ON_TIMER) : 15),
    1);
}

/*---------------------------------------------------------------------------*\
    Setzen eines Ebene 3 Timers pro plci und Ebene
    Bei Bedarf Idle Timer neu aufsetzen
    ACHTUNG: TIMER_IND kommt zweimal (wg. Setup/Rel)
\*---------------------------------------------------------------------------*/
void D3_SETTIMER(int State) {
    if (D3Data.plci >= D3_MAX_PLCI) {
        D3_SetTimer(D3_ChanId, 4, 1, (BYTE) D3Data.plci, State);
    }
    else {
        D3_SetTimer(D3_ChanId, D3_Timer(State), 2, (BYTE)D3Data.plci, State);
    }
    if (!D2_ON[D3_Interface] && (State == 0)) D3_SetIdleTimer();
}

/*---------------------------------------------------------------------------*\
    Bei Bedarf Idle Timer neu aufsetzen
    ACHTUNG: TIMER_IND kommt nur einmal !
\*---------------------------------------------------------------------------*/
void D3_SETTIMER_EXPLICIT(int State, int TimerValue) {
    D3_SetTimer(D3_ChanId, TimerValue, 1, (BYTE) D3Data.plci, State);
    if (!D2_ON[D3_Interface] && (State == 0)) D3_SetIdleTimer();
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_STOPTIMER(PLCI plci) {
    if (plci != NO_PLCI)
        D3_SetTimer(D3_ChanId, 0, 0, (BYTE) plci, 0);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_FrameOK(USHORT Msg, DDATA x, DDATA x1) {

#if !defined(D2L) || defined(D2L_NT)
    if (Msg == DL_DATA_IND)
        D2_Enqueue32(DL_READY_REQ, x1, 0, D3_ChanId);
    DDATA_Free( x );
#else
    Transfer_Unlink(( struct _kanal_transfer * ) x );
#endif

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_SetErrorLayer(int Reason) {
    if (! D3_ReleaseReason) {
        D3_ReleaseReason = Reason;
        if (Reason == D3_REASON_DISCONNECTFROMNETWORK) {
            D3_ReleaseCause = W_CAU_Cause(D3_MsgData.CAU);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void ActivateLocalQueue(void) {
    USHORT      msg;
    int32       P1, P2;
    BCHAN C;

#if !defined(D2L) || defined(D2L_NT)
    while (D3_MsgAvail()) {
        msg = D3_Dequeue32(&P1, &P2, &C);
        D3_LocalEnqueue32 (msg, P1, P2, C);
    }
#endif

    while (D3_LocalMsgAvail()) {
        msg = D3_LocalDequeue32(&P1, &P2, &C);
        D3_Enqueue32 (msg, P1, P2, C);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CancelLocalQueue(USHORT Param) {
    USHORT  msg;
    int32   p1;
    int32   p2;
    BCHAN   p3;	/* KEIN int32!! */
    D3_INFO *pD3Info;

    while ((msg = D3_LocalDequeue32(&p1, &p2, &p3)) != 0) {
#       if (D_MAXCHANNEL > 1)
        if ((signed)D3_ChanId != p3) {
            /*--- Msg merken, da f¸r anderes Interface ---*/
            D3_TmpEnqueue32 (msg, p1, p2, p3);
            continue;
        }
#       endif
        assert (D3_Interface == (int) ChM_GetChannelNr(D3_ChanId));
        switch (msg) {
        case DL_UNIT_DATA_IND:
        case DL_DATA_IND:
            D3_FrameOK(msg, (DDATA)p1, (DDATA)p2);
            break;
        case NL_DEACTIVATE_REQ:
        case NL_RELEASE_REQ:
            Param = D3_REASON_LAYER3;
            /*----- kein break -----*/
        case NL_ESTABLISH_REQ:
            D3_SetTransAction((PLCI)p1);
            D3_CRFree();
            D3_SetErrorLayer(Param);
            pD3Info = AllocD3Info();
            if (pD3Info) {
            pD3Info->ReleaseReason = D3_ReleaseReason;
            pD3Info->ReleaseCause = D3_ReleaseCause;
            }
            CAPI_DEnqueue32(NL_RELEASE_IND, (PLCI)p1, QUEUE_Ptr2Param(pD3Info), (BCHAN)p3);
            if (msg != NL_DEACTIVATE_REQ) {
            MEM_SubFree(NULL, QUEUE_Param2Ptr(p2));
            }
            break;

		case NL_ESTABLISH_RESP: /* NL_ESTABLISH_RESP hat kein CapiParam -> also auch nicht freigeben */
			break;
		case DL_EARLYB3_CONF: /*--- kommt nur wenn DL_EARLYB3_REQ nicht geht, weil Appl kein EarlyB3 will ---*/
        case NL_ALERT_REQ:
        case NL_ACTIVATE_RESP:
        case NL_INFO_REQ:
#       if defined(HOLD)
        case HOLD_REQ:
        case RETRIEVE_REQ:
#       endif
#       if defined(SUSPEND)
        case SUSPEND_REQ:
        case RESUME_REQ:
#       endif
#       if defined(ECT)
        case ECT_REQ:
#       endif
#       if defined(PTY3)
        case PTY3_BEGIN_REQ:
        case PTY3_END_REQ:
#       endif
#       if defined(SUPPL_SERVICES)
        case SUPPLSERVICE_REQ:
        case SUPPLSERVICE_RESP:
#       endif
            MEM_SubFree(NULL, QUEUE_Param2Ptr(p2));
            break;
        }
    }
#   if (D_MAXCHANNEL > 1)
    /*--- gemerke Msgs wiederherstellen ---*/
    while (D3_TmpMsgAvail()) {
        msg = D3_TmpDequeue32(&p1, &p2, &p3);
        D3_LocalEnqueue32 (msg, p1, p2, p3);
    }
#   endif
}

static void NEXT(int NewState, BYTE Cause);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_Prolog(BYTE Cause) {
    D3_INFO     *pD3Info;

#   if defined(HOLD)
    switch (D3_State) {
    case 3:
    case 4:
    case 7:
    case 8:
    case 9:
    case 10:
        break;
    case 19:
        if (D3_AuxState < 3) D3_AuxState = 0;
        break;
    default:
        D3_AuxState = 0;
    }
#   endif

    /* bei Bedarf LastParameter freigeben. */
    if (D3_State != 1) {
        if (D3_pSetupParam != NULL) {
            MEM_SubFree (NULL, D3_pSetupParam);
            D3_pSetupParam = NULL;
        }
    }

    switch (D3_State) {
    case 0:
        D3_CRFree();
        break;
    case 2:
        if (D3_NNP_CPN[0] == 0) break;
        D3_SETTIMER(2);
        goto SendOverlappedInfos;
    case 3:
        if (D3_NoT310) {
            D3_STOPTIMER(D3Data.plci);
            D3_NoT310 = FALSE;
        }
        if (D3_NNP_CPN[0] == 0) break;
    SendOverlappedInfos:
        assert (pD3_CAPIParam == &DEFAULTCapiParam);
        pD3_CAPIParam = MEM_SubAlloc(NULL, sizeof(D3_SETUP_INFO) );
        memcpy (D3_CAPIParam.CalledPartyNumber, D3_NNP_CPN, D3_NNP_CPN[0]+1);
        D3_NNP_CPN[0] = 0;
        /*-- pending CalledPartyNumber senden wie overlapped sending ---*/
        D3_Send_Info();
        FreeCAPIParams();
        break;
    case 10:
        if (D3_BOpen(FALSE) != 0) {
			D3_Send_RelAck(D3_ChannelBusy);
            /* Achtung: rekursiver Aufruf */
			NEXT (-1,0);
            return;
		}
        pD3Info = AllocD3Info();
        CAPI_DEnqueue32(NL_ESTABLISH_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), D3_ChanId);
        break;
    case 11:
        D3_LastCause = Cause;
        if(pD3_CAPIParam == NULL) {
            /*--- Fix: i.d.R State 11 durch Timeout - Timer setzt pD3_CAPIParam NICHT um! ---*/
            pD3_CAPIParam = &DEFAULTCapiParam;
        }
        if (D3_Send_Disc(Cause) == -1) {
            /* Achtung: rekursiver Aufruf */
            NEXT (-1, 0);
            return;
        }
        break;
    case 19:
        D3_BClose();
        if (Cause == D3_TimerExpired) {
            if (D3_Send_Rel(D3_LastCause, D3_TimerExpired) == -1) {
                /* Achtung: rekursiver Aufruf */
                NEXT (-1, 0);
                return;
            }
        }
        else {
            if (D3_Send_Rel(Cause, 0) == -1) {
                /* Achtung: rekursiver Aufruf */
                NEXT (-1, 0);
                return;
            }
        }
        break;
    }
}

/*---------------------------------------------------------------------------*\
 *
 * void ChangeState (int NewState)
 *
 *      Die einzige legale Mîglichkeit, einen ZustandsÅbergang in der
 *      Statusmaschine zu erreichen
 *
 *  Aktionen (siehe Spezifikation D3-Protokoll, HJO):
 *      1) Bei Bedarf eine Disconnect-Indication fÅr den Benutzer (CAPI) zu
 *         erzeugen
 *      2) neuen gÅltigen Timer starten
 *      3) die Prolog-Funktion des neuen States aufzurufen
 *      4) die Status-Variable zu setzen
\*---------------------------------------------------------------------------*/
static void NEXT(int NewState, BYTE Cause) {

    /*----- nur zur Sicherheit, sollte  nicht vorkommen! -----*/
    if (D3Data.plci == NO_PLCI)
        return;

    if (NewState != D3_State) {

        if (NewState == -1) NewState = 0;
        if (NewState == 0)  PENDING_STATUS = 0;

        /*----- 1) Bei Bedarf Disconnect-Indication -----*/
        if ( ((NewState == 0) && (D3_State != 0)) || (NewState == 12) ) {

#if defined(FRITZX)
    		if (D3_BCh != -1) {
    			unsigned char WidebandOff[4] = "\x02\0\0";
    			unsigned char* WBPtr = &(WidebandOff[0]);
    			int i = D3_BCh;
#if ((D_MAXCHANNEL <= 5) && defined(POTS_D_CHANNEL))
				/* Controller 1 und 2 benutzen den gleichen S0 */
    			if ((i >= D_MAX_CHANs) && (i<(2*D_MAX_CHANs))) {
					i -= D_MAX_CHANs;
				}
#endif
    			if ((i >= 0) && (i<(D_MAXCHANNEL*D_MAX_CHANs))) {
    			 	WidebandOff[1] = (unsigned char)i;
					AnalogCodecReq(WIDEBAND, (unsigned char __far **)&(WBPtr));
				}
    		}
#endif
            {
                D3_INFO *pD3Info;
                pD3Info = AllocD3Info();
                if (pD3Info) {
                    pD3Info->ReleaseReason = D3_ReleaseReason;
                    pD3Info->ReleaseCause = D3_ReleaseCause;
                    pD3Info->EarlyB3 = (NewState == 12);
                }
                CAPI_DEnqueue32(NL_RELEASE_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), D3_ChanId);
            }
        }

        /*----- 2) neuen gÅltigen Timer starten -----*/
        D3_SETTIMER(NewState);

#       if defined (DEBUG)
        CA_PRINTF ("NEXT(%d)-->(%d)\n", D3_State, NewState);
#       endif

        /*----- 3) neuen Zustand setzen -----*/
        D3_State = NewState;

        /*----- 4) Prolog der (neuen) Statusmaschine ausfÅhren -----*/
        D3_Prolog(Cause);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void HandleRestart(void) {
    int BCh, plci;
    if (W_RESTART_IND_Class(D3_MsgData.RESTART_IND) == 0) {
        /* Restart of indicated channel */
        BCh = D3_BGetBChFromCHI(W_CHI_Channel(D3_MsgData.CHI));
        for (plci = 0; plci < D3_MAX_PLCI; plci++) {
            D3_SetTransAction(plci);
            if (D3_PLCIInUseByD3 && (D3_BCh == BCh)) {
                assert (D3_CRInterface == D3_Interface);
                D3_SetErrorLayer(D3_REASON_LAYER3);
                NEXT (0,0);
            }
        }
        D3_Send_RestartAck(0x80, BCh);
    }
    else {
        /* Restart of interface */
        for (plci = 0; plci < D3_MAX_PLCI; plci++) {
            D3_SetTransAction(plci);
            if (D3_PLCIInUseByD3) {
                if (D3_CRInterface != D3_Interface) continue;
                D3_SetErrorLayer(D3_REASON_LAYER3);
                NEXT (0,0);
            }
        }
        D3_Send_RestartAck(0x86, 0);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void HandleGlobalCallReference(unsigned CR, PLCI plci) {
    D3_INFO     *pD3Info;

    if (plci >= D3_MAX_PLCI) {
        /*----- dummy CR -----*/
        /*----- Facilities an CAPI -----*/
        D3_SetTransAction(plci);
        pD3Info = AllocD3Info();
        D3_HandleFacilities(D3_MsgDataCAPIINFO.FacilityDataArray, pD3Info);
        /*--- CAPI gibt *pD3Info wieder frei ---*/
        CAPI_DEnqueue32(NL_INFO_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), D3_ChanId);
        return;
    }

    /*----- global CR -----*/
    switch (D3_MsgData.MessageTyp) {
    case D3_MSG_STATUS:
        return;
    case D3_MSG_RESTART:
        HandleRestart();
        return;
    default:
        D3_Send_GlobalStatus(CR, 0, D3_InvalidCR);
        return;
    }
}

/*---------------------------------------------------------------------------*\
 * FRAME_ACTION HandleUnknownCallReference(void)
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleUnknownCallReference(void) {

    PLCI plci;

    switch (D3_MsgData.MessageTyp) {
    case D3_MSG_STATUS:
        if (W_STATUS_Info(D3_MsgData.STATUS) != 0) {
            plci = D3_CRAlloc(D3_MsgData.CallReference);
            if (plci == NO_PLCI) break;
            D3_Send_RelAck(D3_CallStatusInvalid);
            D3_CRFree();
        }
        return IGNORE_FRAME;

    case D3_MSG_REL_ACK:
        return IGNORE_FRAME;

    case D3_MSG_SETUP:
        /*----- 'global' call reference ? -----*/
        if ((D3_MsgData.CallReference & ~0x80) == 0)
            break;
        return (FRAME_ACTION)( (D3_MsgData.CallReference & D3_DIRECTION) ?
        IGNORE_FRAME : HANDLE_FRAME );

    case D3_MSG_REL:
        plci = D3_CRAlloc(D3_MsgData.CallReference);
        if (plci == NO_PLCI) break;
        D3_Send_RelAck(D3_InvalidCR);
        D3_CRFree();
        return IGNORE_FRAME;
    }

    plci = D3_CRAlloc(D3_MsgData.CallReference);
    if (plci == NO_PLCI) return IGNORE_FRAME;

    if ((D3_MsgData.CallReference & ~0x80) == 0) {
        /*----- 'global' call reference -----*/
        D3_Send_Status(D3_InvalidCR);
        D3_CRFree();
        return IGNORE_FRAME;
    }

    NEXT (19, D3_InvalidCR);
    return IGNORE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleNewCR(void) {

    PLCI plci;

    if (D3_MsgData.MessageTyp != D3_MSG_SETUP)
        return IGNORE_FRAME;
    if (W_LEN(D3_MsgData.BC) == 0)
        return IGNORE_FRAME;

    plci = D3_CRAlloc(D3_MsgData.CallReference);
    if (plci == NO_PLCI) return IGNORE_FRAME;

    if (Message2CIP(D3_MsgData.BC+1, D3_MsgData.HLC+1, D3_CIPmask, NULL) < 0) {
        if (P2P[D3_Interface]) D3_Send_RelAck(D3_IncompatibleDestination);
        D3_CRFree();
        return IGNORE_FRAME;
    }

    return HANDLE_FRAME;
}

/*---------------------------------------------------------------------------*\
 * FRAME_ACTION ScanMsg(void)
\*---------------------------------------------------------------------------*/
static FRAME_ACTION ScanMsg(void) {

    PLCI    plci;
#if !defined(D2L) || defined(D2L_NT)
    USHORT dummy;
#endif
    int ScanResult;
    BYTE Cause;

#if defined(D2L) && !defined(D2L_NT)
    ScanResult = D3_MsgScan(
                    (( struct _kanal_transfer * ) D3_Param)->Data,
                    (( struct _kanal_transfer * ) D3_Param)->Header.DataLength,
                    &plci);
#else
    ScanResult = D3_MsgScan(
                    DDATA_GetBlock((DDATA)D3_Param),
                    DDATA_GetActLength((DDATA)D3_Param, &dummy),
                    &plci);
#endif

    if (ScanResult == D3_MSG_IGNORE)  return IGNORE_FRAME;

    if (plci == D3_MAX_PLCI) {
        /* adjust plci */
        plci = D3_MAX_PLCI + D3_Interface;
    }

    if ((D3_MsgData.CallReference & ~0x80) == 0) {
        HandleGlobalCallReference(D3_MsgData.CallReference, plci);
        return IGNORE_FRAME;
    }

    if (plci == NO_PLCI) {
        if (HandleUnknownCallReference() == IGNORE_FRAME)
            return IGNORE_FRAME;
    }

    /*----- D3-Msg has known PLCI or is SETUP -----*/

    if (ScanResult == D3_MSG_OK) {
        return (FRAME_ACTION)( (plci == NO_PLCI) ? HandleNewCR(): HANDLE_FRAME );
    }

    if (plci == NO_PLCI) {
        /*----- SETUP only (!) -----*/
        plci = D3_CRAlloc(D3_MsgData.CallReference);
        if (plci == NO_PLCI) return IGNORE_FRAME;
    }

    D3_SetTransAction(plci);

    switch (ScanResult) {

    case D3_MSG_MSGTYP:
        D3_Send_Status(D3_MsgTypeError);
        return IGNORE_FRAME;

    case D3_MSG_MANDATMISSING:
    case D3_MSG_MANDATCODING:
        Cause = (BYTE) ((ScanResult == D3_MSG_MANDATMISSING) ? D3_MandatoryMissing: D3_ElementCoding);
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_DISC:
            PENDING_STATUS_FROM_DISC = Cause;
            /*----- kein break, weiter wie D3_MSG_REL_ACK -----*/
        case D3_MSG_REL_ACK:
            /* assume normal clearing */
            memcpy(D3_MsgData.CAU, D3_CAU_DEFAULT, sizeof(D3_MsgData.CAU));
            return HANDLE_FRAME;
        case D3_MSG_SETUP:
        case D3_MSG_REL:
            /* clear call */
            D3_Send_RelAck(Cause);
            NEXT (-1,0);
            return IGNORE_FRAME;
        default:
            D3_Send_Status(Cause);
            return IGNORE_FRAME;
        }

    case D3_MSG_ELEMUNKNOWN:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_DISC:
            NEXT (19, D3_WElementError);
            return IGNORE_FRAME;
        case D3_MSG_REL:
            D3_Send_RelAck(D3_WElementError);
            NEXT (-1,0);
            return IGNORE_FRAME;
        case D3_MSG_REL_ACK:
            return HANDLE_FRAME;
        case D3_MSG_SETUP:
            /*----- CR erst mal freigeben -----*/
            D3_SETTIMER(0);
            D3_CRFree();
            /*----- und (ev. !!!) wieder alloziieren -----*/
            if (HandleNewCR() == HANDLE_FRAME) {
                PENDING_STATUS = D3_WElementError;
                return HANDLE_FRAME;
            }
            return IGNORE_FRAME;
        default:
            PENDING_STATUS = D3_WElementError;
            return HANDLE_FRAME;
        }

    case D3_MSG_ELEMCODING:
        if (D3_MsgData.MessageTyp == D3_MSG_SETUP) {
            /*----- CR erst mal freigeben -----*/
            D3_SETTIMER(0);
            D3_CRFree();
            /*----- und (ev. !!!) wieder alloziieren -----*/
            if (HandleNewCR() == IGNORE_FRAME)
                return IGNORE_FRAME;
        }
        PENDING_STATUS = D3_ElementCoding;
        return HANDLE_FRAME;
    }

    /*----- MUST NOT HAPPEN -----*/
    D3_CRFree();
    return IGNORE_FRAME;
}

/*---------------------------------------------------------------------------*\
 * Scannen 'normaler' Frames, die alle eine bekannte Call Reference haben
 * mÅssen (d.h. ein PLCI mu· zugeordnet werden kînnen)
 * Alloziiertes D3_INFO wird vom Aufrufer freigegeben
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleDataIndication(void) {
    D3_INFO     *pD3Info;
    PLCI plci;

    if (ScanMsg() == IGNORE_FRAME)
        return IGNORE_FRAME;
    plci = D3_CRGet(D3_MsgData.CallReference);
    D3_SetTransAction(plci);
    pD3Info = AllocD3Info();
    D3_HandleFacilities(D3_MsgDataCAPIINFO.FacilityDataArray, pD3Info);
    /*--- CAPI gibt *pD3Info wieder frei ---*/
    CAPI_DEnqueue32(NL_INFO_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), D3_ChanId);

    return HANDLE_FRAME;
}

/*---------------------------------------------------------------------------*\
 * return: 1: don't start T310
 *         2: inband info available
\*---------------------------------------------------------------------------*/
static int EvaluateProgressIndicator(void) {
    /* Coding standard CCITT ? ---*/
    if (W_LEN(D3_MsgData.PRO) < 2) return 0;
    if ( (W_PRO_Info(D3_MsgData.PRO) & 0xF0)  != 0x80) return 0;
    if ( (W_PRO_Desc(D3_MsgData.PRO) == 0x81) ||
         (W_PRO_Desc(D3_MsgData.PRO) == 0x88)
       ) {
    /*--- inband information available ---*/
        D3_BOpen(TRUE);
    }
    switch (W_PRO_Desc(D3_MsgData.PRO)) {
        case 0x81: return 1;
        case 0x82: return 1;
        case 0x88: return 2;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
 * FRAME_ACTION HandleGlobalConditions(void)
 *
 * Behandlung globaler (optimierter) Ereignisse por Transaktion
 * d.h., hier ist immer ein PLCI bekannt
 * -----------------------------------------------------------
 * Behandlung von Release, Release Ack, Disc, Status, StatusEnq
\*---------------------------------------------------------------------------*/
static FRAME_ACTION HandleGlobalConditions(void) {

    switch (D3_MsgData.MessageTyp) {

    default:
        return HANDLE_FRAME;

    case D3_MSG_STATUS:
        if (W_STATUS_Info(D3_MsgData.STATUS) != D3_State) {
            if (W_STATUS_Info(D3_MsgData.STATUS) == 0) {
                NEXT (0,0);
            }
            else
                if (D3_State != 19) {
                    if (!FV2[D3_Interface]) D3_Send_Status(D3_CallStatusInvalid);
                }
        }
        break;
    case D3_MSG_STATUS_ENQ:
        D3_Send_Status(D3_RespondToStatusEnq);
        break;
    case D3_MSG_DISC:
        D3_SetErrorLayer(D3_REASON_DISCONNECTFROMNETWORK);
        if (D3_State == 15) {
            /*--- force REL and DISCONNECT_IND ---*/
            NEXT (19, 0);
        }
        else if (D3_State == 17) {
            NEXT (19, 0);
        }
        else if (D3_State <= 11) {
			if (EvaluateProgressIndicator() == 2) {
                NEXT (12, 0);
            }
            else
            {
                NEXT (19, PENDING_STATUS_FROM_DISC);
            }
        }
        PENDING_STATUS_FROM_DISC = 0;
        break;
    case D3_MSG_REL:
        if (D3_State != 19) {
            D3_SetErrorLayer(D3_REASON_DISCONNECTFROMNETWORK);
            D3_Send_RelAck(0);
        }
        NEXT (0,0);
        break;
    case D3_MSG_REL_ACK:
        D3_SetErrorLayer(D3_REASON_DISCONNECTFROMNETWORK);
        NEXT (0,0);
        break;
    }
    return IGNORE_FRAME;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SUPPL_SERVICES)
static void NotifyInd(void) {
    int len;
    len = min(W_LEN(D3_MsgData.NOTIFY)+2, W_NOTIFY_LEN);
    if (len) {
        void *p;
        p = MEM_SubAlloc(NULL, len);
        if (p) {
            memcpy (p, D3_MsgData.NOTIFY, len);
            CAPI_DEnqueue32(NOTIFY_IND,
            D3Data.plci,
            QUEUE_Ptr2Param(p),
            D3_ChanId);
        }
    }
}
#endif /* defined (SUPPL_SERVICES) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (CF)
static void State_0_CF(void) {
    D3_CFSETUPINFO      *pCFInfo;

    pCFInfo = &pD3_SuppServParam->SupplServiceInfo.CFInfo;
    D3_FacApplId = pCFInfo->ApplId;
    switch ( pCFInfo->Operation) {
    case CFActivationDiversion:
        D3_FacRequestPending = FAC_CF;
        D3_FacHandle = pCFInfo->FacilityHandle;
        D3_InvokeID = CF_SendActivate_Inv(pCFInfo->FacilityDataArray,
                                          D3_NextInvokeID(),
                                          (BYTE)pCFInfo->TypeOfCallForwarding,
                                          (BYTE)pCFInfo->BasicService,
                                          pCFInfo->ServedUserNumber,
                                          pCFInfo->ForwardedToNumber,
                                          pCFInfo->ForwardedToSubaddress);
        D3_Send_SuppServ(pCFInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case CFDeactivationDiversion:
        D3_FacRequestPending = FAC_CF;
        D3_FacHandle = pCFInfo->FacilityHandle;
        D3_InvokeID = CF_SendDeactivate_Inv(pCFInfo->FacilityDataArray,
                                            D3_NextInvokeID(),
                                            (BYTE)pCFInfo->TypeOfCallForwarding,
                                            (BYTE)pCFInfo->BasicService,
                                            pCFInfo->ServedUserNumber);
        D3_Send_SuppServ(pCFInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case CFInterrogationDiversion:
        D3_FacRequestPending = FAC_CF;
        D3_FacHandle = pCFInfo->FacilityHandle;
        D3_InvokeID = CF_SendInterrogationDiversion_Inv(pCFInfo->FacilityDataArray,
                                                        D3_NextInvokeID(),
                                                        (BYTE)pCFInfo->TypeOfCallForwarding,
                                                        (BYTE)pCFInfo->BasicService,
                                                        pCFInfo->ServedUserNumber);
        D3_Send_SuppServ(pCFInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case CFInterrogateServedUserNumbers:
        D3_FacRequestPending = FAC_CF;
        D3_FacHandle = pCFInfo->FacilityHandle;
        D3_InvokeID = CF_SendInterrogateServedUserNumbers_Inv(pCFInfo->FacilityDataArray,
                                                              D3_NextInvokeID());
        D3_Send_SuppServ(pCFInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case CFCallDeflection:
        D3_FacRequestPending = FAC_CF;
        D3_InvokeID = CF_SendCD_Inv(pCFInfo->FacilityDataArray,
                                   (BYTE)pCFInfo->PresentationAllowed,
                                   pCFInfo->ForwardedToNumber,
                                   pCFInfo->ForwardedToSubaddress);
        D3_Send_SuppServ(pCFInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    default:
#   if defined (DEBUG)
        CA_PRINTF("State_0: Unknown CF REQ %u", pCFInfo->Operation);
#   endif
        break;
    }
}
#endif /* defined (CF) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (CCBS)
static void State_0_CCBS(void) {
    D3_CCBSSETUPINFO    *pCCBSInfo;

    pCCBSInfo = &pD3_SuppServParam->SupplServiceInfo.CCBSInfo;
    D3_FacApplId = pCCBSInfo->ApplId;
    switch ( pCCBSInfo->Operation) {
    case CCBSRequest:
        D3_FacRequestPending = FAC_CCBS;
        D3_FacHandle = pCCBSInfo->FacilityHandle;
        D3_InvokeID = CCBS_SendRequest_Inv(pCCBSInfo->FacilityDataArray,
                                           (BYTE)pCCBSInfo->CCBSCallLinkageID);
        D3_Send_SuppServ(pCCBSInfo->FacilityDataArray);
        D3_SETTIMER_EXPLICIT(0, 10);
        break;
    case CCBSDeactivate:
        D3_FacRequestPending = FAC_CCBS;
        D3_FacHandle = pCCBSInfo->FacilityHandle;
        D3_InvokeID = CCBS_SendDeactivate_Inv(pCCBSInfo->FacilityDataArray,
                                             (BYTE)pCCBSInfo->CCBSReference);
        D3_Send_SuppServ(pCCBSInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case CCBSInterrogate: {
        BYTE TypeOfPartyNumber, PublicTypeOfNumber;
        BYTE NumberDigits[CAP20_FACILITYPN_LEN + 1];

        D3_FacRequestPending = FAC_CCBS;
        D3_FacHandle = pCCBSInfo->FacilityHandle;
        if (pCCBSInfo->FacilityPartyNumber[0] < 4) {
            TypeOfPartyNumber = 0;
            PublicTypeOfNumber = 0;
            NumberDigits[0] = 0;
        }
        else {
            TypeOfPartyNumber = pCCBSInfo->FacilityPartyNumber[1];
            PublicTypeOfNumber = (BYTE) ((pCCBSInfo->FacilityPartyNumber[2] & 0x70) >> 4);
            NumberDigits[0] = (BYTE)(pCCBSInfo->FacilityPartyNumber[0] - 3);
            memcpy(&NumberDigits[1], &pCCBSInfo->FacilityPartyNumber[4], NumberDigits[0]);
        }
        D3_InvokeID = CCBS_SendInterrogate_Inv(pCCBSInfo->FacilityDataArray,
                                               (BYTE)pCCBSInfo->CCBSReference,
                                               TypeOfPartyNumber,
                                               PublicTypeOfNumber,
                                               NumberDigits );
        D3_Send_SuppServ(pCCBSInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    }
    case CCBSCall:
        assert (1==0);  /*----- Darf nicht passieren, da establish_req benutzt wird -----*/
        break;
    case CCBSStatusRequest:
        CCBS_SendStatusRequest_RR(pCCBSInfo->FacilityDataArray,
                                  D3_InvokeID,
                                  (BYTE)pCCBSInfo->CCBSStatusReport);
        D3_Send_SuppServ(pCCBSInfo->FacilityDataArray);
        /* kein Timer, da auf _RESP keine Antwort kommt */
        break;
    default:
#   if defined (DEBUG)
        CA_PRINTF("State_0: Unknown CCBS REQ/RESP %u", pCCBSInfo->Operation);
#   endif
        break;
    }
}
#endif /* defined (CCBS) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (CCNR)
static void State_0_CCNR(void) {
    D3_CCNRSETUPINFO    *pCCNRInfo;

    pCCNRInfo = &pD3_SuppServParam->SupplServiceInfo.CCNRInfo;
    D3_FacApplId = pCCNRInfo->ApplId;
    switch ( pCCNRInfo->Operation) {
    case CCNRRequest:
        D3_FacRequestPending = FAC_CCNR;
        D3_FacHandle = pCCNRInfo->FacilityHandle;
        D3_InvokeID = CCNR_SendRequest_Inv(pCCNRInfo->FacilityDataArray,
                                           (BYTE)pCCNRInfo->CCBSCallLinkageID);
        D3_Send_SuppServ(pCCNRInfo->FacilityDataArray);
        D3_SETTIMER_EXPLICIT(0, 10);
        break;
    case CCNRInterrogate: {
        BYTE TypeOfPartyNumber, PublicTypeOfNumber;
        BYTE NumberDigits[CAP20_FACILITYPN_LEN + 1];

        D3_FacRequestPending = FAC_CCNR;
        D3_FacHandle = pCCNRInfo->FacilityHandle;
        if (pCCNRInfo->FacilityPartyNumber[0] < 4) {
            TypeOfPartyNumber = 0;
            PublicTypeOfNumber = 0;
            NumberDigits[0] = 0;
        }
        else {
            TypeOfPartyNumber = pCCNRInfo->FacilityPartyNumber[1];
            PublicTypeOfNumber = (BYTE) ((pCCNRInfo->FacilityPartyNumber[2] & 0x70) >> 4);
            NumberDigits[0] = (BYTE)(pCCNRInfo->FacilityPartyNumber[0] - 3);
            memcpy(&NumberDigits[1], &pCCNRInfo->FacilityPartyNumber[4], NumberDigits[0]);
        }
        D3_InvokeID = CCNR_SendInterrogate_Inv(pCCNRInfo->FacilityDataArray,
                                               (BYTE)pCCNRInfo->CCBSReference,
                                               TypeOfPartyNumber,
                                               PublicTypeOfNumber,
                                               NumberDigits );
        D3_Send_SuppServ(pCCNRInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    }
    default:
#   if defined (DEBUG)
        CA_PRINTF("State_0: Unknown CCNR REQ/RESP %u", pCCNRInfo->Operation);
#   endif
        break;
    }
}
#endif /* defined (CCNR) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MWI)
static void State_0_MWI(void) {
    D3_MWISETUPINFO    *pMWIInfo;

    pMWIInfo = &pD3_SuppServParam->SupplServiceInfo.MWIInfo;
    D3_FacApplId = pMWIInfo->ApplId;
    switch ( pMWIInfo->Operation) {
    case MWIActivate:
        D3_FacRequestPending = FAC_MWI;
        D3_InvokeID = MWI_Activate_Inv(pMWIInfo->FacilityDataArray,
                                       D3_NextInvokeID(),
                                       pMWIInfo->ReceivingUserNumber,
                                       pMWIInfo->BasicService,
                                       pMWIInfo->ControllingUserNumber,
                                       pMWIInfo->NumberOfMessages,
                                       pMWIInfo->ControllingUserProvidedNumber,
                                       pMWIInfo->GeneralizedTime,
                                       pMWIInfo->MessageReference,
                                       pMWIInfo->MessageStatus,
                                       pMWIInfo->InvocationMode );

        D3_Send_SuppServ(pMWIInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    case MWIDeactivate:
        D3_FacRequestPending = FAC_MWI;
        D3_InvokeID = MWI_Deactivate_Inv(pMWIInfo->FacilityDataArray,
                                         D3_NextInvokeID(),
                                         pMWIInfo->ReceivingUserNumber,
                                         pMWIInfo->BasicService,
                                         pMWIInfo->ControllingUserNumber,
                                         pMWIInfo->InvocationMode );

        D3_Send_SuppServ(pMWIInfo->FacilityDataArray);
        D3_SETTIMER(0);
        break;
    default:
#   if defined (DEBUG)
        CA_PRINTF("State_0: Unknown MWI REQ %u", pMWIInfo->Operation);
#   endif
        break;
    }
}
#endif /* defined (MWI) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static void State_0_Suppl_Timer(void) {
        switch (D3_FacRequestPending) {
#       if defined (CF)
        case FAC_CF:
            {
                D3_SupplServiceINFO *pSupplServInfo;
                D3_CFINFO           *pInfo;

                pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
                if (!pSupplServInfo) return;
                memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
                pSupplServInfo->SupplServiceTyp = TypCF;
                pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
                pInfo->SuppServReason = 0x3303;
                pInfo->ApplId = D3_FacApplId;
                pInfo->FacilityHandle = D3_FacHandle;
                pInfo->Operation = (enum _CFOperations)D3_FacOperationValue;
                CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
                D3_FacRequestPending = FAC_NOTHING;
                break;
            }
#       endif /* defined (CF) */
#       if defined(CCBS)
        case FAC_CCBS:
            {
                D3_SupplServiceINFO *pSupplServInfo;
                D3_CCBSINFO         *pInfo;

                pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
                if (!pSupplServInfo) return;
                memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
                pSupplServInfo->SupplServiceTyp = TypCCBS;
                pInfo = &pSupplServInfo->SupplServiceInfo.CCBSInfo;
                pInfo->SuppServReason = 0x3303;
                pInfo->ApplId = D3_FacApplId;
                pInfo->FacilityHandle = D3_FacHandle;
                pInfo->Operation = (enum _CCBSOperations)D3_FacOperationValue;
                CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
                D3_FacRequestPending = FAC_NOTHING;
                break;
            }
#       endif /* defined (CCBS) */
#       if defined(CCNR)
        case FAC_CCNR:
            {
                D3_SupplServiceINFO *pSupplServInfo;
                D3_CCNRINFO         *pInfo;

                pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
                if (!pSupplServInfo) return;
                memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
                pSupplServInfo->SupplServiceTyp = TypCCNR;
                pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
                pInfo->SuppServReason = 0x3303;
                pInfo->ApplId = D3_FacApplId;
                pInfo->FacilityHandle = D3_FacHandle;
                pInfo->Operation = (enum _CCNROperations)D3_FacOperationValue;
                CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
                D3_FacRequestPending = FAC_NOTHING;
                break;
            }
#       endif /* defined (CCNR) */
#       if defined(MWI)
        case FAC_MWI: {
            D3_SupplServiceINFO *pSupplServInfo;
            D3_MWIINFO          *pInfo;

            pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
            if (!pSupplServInfo) return;
            memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
            pSupplServInfo->SupplServiceTyp = TypMWI;
            pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
            pInfo->SuppServReason = 0x3303;
            pInfo->ApplId = D3_FacApplId;
            pInfo->Operation = (enum _MWIOperations)D3_FacOperationValue;
            CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
        }
#       endif /* defined (MWI) */
        case FAC_NOTHING:
            break;
        default:
            break;
        }
}
#endif /* defined (SUPPL_SERVICES) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_0(void) {
    D3_INFO     *pD3Info;

    switch (D3_Msg.Msg) {
    case NL_ESTABLISH_REQ:
        if (D3_Send_Setup() == -1) {
            D3_State = 1;
            NEXT (-1,0);
        }
        else {
#           if defined(CCBS)
            if (D3_CAPIParam.CCBS_CallInvocation)
                D3_FacRequestPending = FAC_CCBS;
#           endif
            assert (D3_pSetupParam == NULL);
            /* remember parameter for potential retransmission */
            D3_pSetupParam = MEM_SubAlloc(NULL, sizeof(D3_SETUP_INFO) );
            if (D3_pSetupParam) *(D3_SETUP_INFO *)D3_pSetupParam = D3_CAPIParam;
            NEXT (1,0);
        }
        return;
    case DL_UNIT_DATA_IND:
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_SETUP:
            D3_PLCIInUseByAppl = TRUE;
            pD3Info = AllocD3Info();
            CAPI_DEnqueue32(NL_ACTIVATE_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), D3_ChanId);
            if (P2P[D3_Interface] && (D3_MsgData.COMPLETE[0]==0)) {
                D3_Send_SetupAck();
                NEXT (6,0);
                return;
            }
            if (D3_RemoteWakeup) {
                D3_Send_CallSent();
                NEXT (9,0);
                return;
            }
            NEXT (6,0);
            return;
        default:
            NEXT (19,0);
        }
        return;

#   if defined (SUPPL_SERVICES)
#   if defined(SUSPEND)
    case RESUME_REQ:
        D3_Send_Resume();
        NEXT(17, 0);
        return;
#   endif
    case SUPPLSERVICE_REQ:
    case SUPPLSERVICE_RESP:
        switch (pD3_SuppServParam->SupplServiceTyp ) {
#       if defined(CF)
        case TypCF:
            State_0_CF();
            return;
#       endif
#       if defined (CCBS)
        case TypCCBS:
            State_0_CCBS();
            return;
#       endif
#       if defined (CCNR)
        case TypCCNR:
            State_0_CCNR();
            return;
#       endif
#       if defined (MWI)
        case TypMWI:
            State_0_MWI();
            return;
#       endif
        default:
            return;
        }
    case TIMER_IND:
        State_0_Suppl_Timer();
        return;
#   endif /* defined (SUPPL_SERVICES) */

    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_1(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        if (TimerGetRep(D3_Param) == 0) {
            D3_SetErrorLayer(D3_REASON_LAYER3);
            D3_Send_RelAck(D3_TimerExpired);
            NEXT (0,0);
        }
        else {
            assert (D3_pSetupParam != NULL);
            assert (pD3_CAPIParam == &DEFAULTCapiParam);
            pD3_CAPIParam = (D3_SETUP_INFO *)D3_pSetupParam;
            D3_Send_Setup();
#       if defined(CCBS)
            if (D3_CAPIParam.CCBS_CallInvocation)
        D3_FacRequestPending = FAC_CCBS;
#       endif
            pD3_CAPIParam = &DEFAULTCapiParam;
        }
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_SETUP_ACK:
        EvaluateProgressIndicator();
            NEXT (2,0);
            return;
        case D3_MSG_CALL_SENT:
        if (!D3_NoT310)
        D3_NoT310 = (EvaluateProgressIndicator() == 1);
            NEXT (3,0);
            return;
        case D3_MSG_ALERT:
        EvaluateProgressIndicator();
            NEXT (4,0);
            return;
        case D3_MSG_CONN:
            if (P2P[D3_Interface]) D3_Send_ConnAck();
            NEXT (10,0);
            return;
        case D3_MSG_FAC:
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_2(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        D3_SETTIMER(2);
        return;
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_RESET_IND:
        D3_SetErrorLayer(D3_REASON_LAYER2);
        NEXT (11,D3_TemporaryFailure);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CALL_SENT:
        if (!D3_NoT310)
            D3_NoT310 = (EvaluateProgressIndicator() == 1);
            NEXT (3,0);
            return;
        case D3_MSG_ALERT:
        EvaluateProgressIndicator();
            NEXT (4,0);
            return;
        case D3_MSG_CONN:
            if (P2P[D3_Interface]) D3_Send_ConnAck();
            NEXT (10,0);
            return;
        case D3_MSG_PROGRESS:
            if (W_LEN(D3_MsgData.PRO)) {
        D3_STOPTIMER(D3Data.plci);
            if (!D3_NoT310)
            D3_NoT310 = (EvaluateProgressIndicator() == 1);
        }
            return;
        case D3_MSG_INFO:
            return;
        case D3_MSG_CONN_ACK:
        case D3_MSG_SETUP_ACK:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_3(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        return;
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_ALERT:
        EvaluateProgressIndicator();
            NEXT (4,0);
            return;
        case D3_MSG_CONN:
            if (P2P[D3_Interface]) D3_Send_ConnAck();
            NEXT (10,0);
            return;
        case D3_MSG_PROGRESS:
        EvaluateProgressIndicator();
            if (W_LEN(D3_MsgData.PRO)) D3_STOPTIMER(D3Data.plci);
            return;
        case D3_MSG_INFO:
            return;
        case D3_MSG_NOTIFY:
#           if defined(SUPPL_SERVICES)
            NotifyInd();
#           endif
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (CCNR)
static void State_4_CCNR(void) {
    D3_CCNRSETUPINFO    *pCCNRInfo;

    pCCNRInfo = &pD3_SuppServParam->SupplServiceInfo.CCNRInfo;
    D3_FacApplId = pCCNRInfo->ApplId;
    switch ( pCCNRInfo->Operation) {
    case CCNRRequest:
        D3_FacRequestPending = FAC_CCNR;
        D3_FacHandle = pCCNRInfo->FacilityHandle;
        D3_InvokeID = CCNR_SendRequest_Inv(pCCNRInfo->FacilityDataArray,
                                           (BYTE)pCCNRInfo->CCBSCallLinkageID);
        D3_Send_SuppServ(pCCNRInfo->FacilityDataArray);
        D3_SETTIMER_EXPLICIT(0, 10);
        break;
    default:
#   if defined (DEBUG)
        CA_PRINTF("State_4: Unknown CCNR REQ/RESP %u", pCCNRInfo->Operation);
#   endif
        break;
    }
}
#endif /* defined (CCNR) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static void State_4_Suppl_Timer(void) {
    switch (D3_FacRequestPending) {
#   if defined(CCNR)
    case FAC_CCNR: {
        D3_SupplServiceINFO *pSupplServInfo;
        D3_CCNRINFO         *pInfo;

        pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
        if (!pSupplServInfo) return;
        memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
        pSupplServInfo->SupplServiceTyp = TypCCNR;
        pInfo = &pSupplServInfo->SupplServiceInfo.CCNRInfo;
        pInfo->SuppServReason = 0x3303;
        pInfo->ApplId = D3_FacApplId;
        pInfo->FacilityHandle = D3_FacHandle;
        pInfo->Operation = (enum _CCNROperations)D3_FacOperationValue;
        CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
        D3_FacRequestPending = FAC_NOTHING;
        break;
    }
#   endif /* defined (CCNR) */
    case FAC_NOTHING:
        break;
    default:
        break;
    }
}
#endif /* defined (SUPPL_SERVICES) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_4(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        D3_Send_UserInformation();
        return;
    case TIMER_IND:
#   if defined (SUPPL_SERVICES)
        if (D3_FacRequestPending != FAC_NOTHING) {
            State_4_Suppl_Timer();
            /* den State 4 Standardtimer wieder setzen */
            D3_SETTIMER(4);
        }
#   endif /* defined (SUPPL_SERVICES) */
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CONN:
            if (P2P[D3_Interface]) D3_Send_ConnAck();
            NEXT (10,0);
            return;
        case D3_MSG_PROGRESS:
        EvaluateProgressIndicator();
            if (W_LEN(D3_MsgData.PRO)) D3_STOPTIMER(D3Data.plci);
            return;
        case D3_MSG_FAC:
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
        case D3_MSG_NOTIFY:
#           if defined(SUPPL_SERVICES)
            NotifyInd();
#           endif
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
#   if defined (SUPPL_SERVICES)
    case SUPPLSERVICE_REQ:
        switch (pD3_SuppServParam->SupplServiceTyp ) {
#       if defined (CCNR)
        case TypCCNR:
            State_4_CCNR();
            return;
#       endif
        default:
            return;
        }
#   endif /* defined (SUPPL_SERVICES) */
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_7(void) {
    switch (D3_Msg.Msg) {
	case NL_INFO_REQ:
        D3_Send_UserInformation();
        return;
    case NL_ACTIVATE_RESP:
        D3_Send_Conn();
        NEXT (8,0);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_FAC:
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
        case D3_MSG_NOTIFY:
#           if defined(SUPPL_SERVICES)
            NotifyInd();
#           endif
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
#   if defined (SUPPL_SERVICES)
    case SUPPLSERVICE_REQ:
        switch (pD3_SuppServParam->SupplServiceTyp ) {
#   if defined (CF)
        case TypCF:
            {
                D3_CFSETUPINFO      *pCFInfo;

                pCFInfo = &pD3_SuppServParam->SupplServiceInfo.CFInfo;
                D3_FacApplId = pCFInfo->ApplId;
                switch ( pCFInfo->Operation) {
                case CFCallDeflection:
                    D3_FacRequestPending = FAC_CF;
                    D3_InvokeID = CF_SendCD_Inv(pCFInfo->FacilityDataArray,
                    (BYTE)pCFInfo->PresentationAllowed,
                    pCFInfo->ForwardedToNumber,
                    pCFInfo->ForwardedToSubaddress);
                    D3_Send_SuppServ(pCFInfo->FacilityDataArray);
                    D3_SETTIMER_EXPLICIT(7, 4);
                    break;
                default:
#               if defined (DEBUG)
                    CA_PRINTF("State_7: Unknown CF REQ %u", pCFInfo->Operation);
#               endif
                    break;
                } /* switch ( pCFInfo->Operation) */
                return;
            } /* case TypCF: */
#   endif /* defined (CF) */
        default:
            break;
        } /* switch (SupplServiceTyp) */
        break;
    case TIMER_IND:
        switch (D3_FacRequestPending) {
#       if defined (CF)
        case FAC_CF:
            {
                D3_SupplServiceINFO *pSupplServInfo;
                D3_CFINFO           *pInfo;

                pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
                if (!pSupplServInfo) return;
                memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
                pSupplServInfo->SupplServiceTyp = TypCF;
                pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
                pInfo->SuppServReason = 0x3303;
                pInfo->ApplId = D3_FacApplId;
                pInfo->FacilityHandle = D3_FacHandle;
                pInfo->Operation = (enum _CFOperations)D3_FacOperationValue;

                CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
                D3_FacRequestPending = FAC_NOTHING;
            }
            break;
#       endif /* defined (CF) */
        case FAC_NOTHING:
            break;
        default:
            break;
        }
        return;
#   endif /* defined (SUPPL_SERVICES) */
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_8(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_CONN_ACK:
            NEXT (10,0);
            return;
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (SUPPL_SERVICES)
static void State_6_9_SupplServReq(void) {
    switch (pD3_SuppServParam->SupplServiceTyp ) {
#   if defined(CF)
    case TypCF:
        {
            D3_CFSETUPINFO      *pCFInfo;

            pCFInfo = &pD3_SuppServParam->SupplServiceInfo.CFInfo;
            D3_FacApplId = pCFInfo->ApplId;
            switch ( pCFInfo->Operation) {
            case CFCallDeflection:
                if (D3_State == 6) {
                    /*--- first send an CallProc ---*/
                    D3_Send_CallSent();
                    NEXT (9,0);
                }
                /*--- now do the deflection ---*/
                D3_FacRequestPending = FAC_CF;
                D3_InvokeID = CF_SendCD_Inv(pCFInfo->FacilityDataArray,
                (BYTE)pCFInfo->PresentationAllowed,
                pCFInfo->ForwardedToNumber,
                pCFInfo->ForwardedToSubaddress);
                D3_Send_SuppServ(pCFInfo->FacilityDataArray);
                D3_SETTIMER_EXPLICIT(9, 4);
                break;
            default :
                break;
            } /* switch ( pCFInfo->Operation) */
            return;
        } /* case TypCF: */
#   endif
    default:
        return;
    } /* switch (SupplServiceTyp) */
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int State_6_9_SupplServTimerInd(void) {
    switch (D3_FacRequestPending) {
#   if defined (CF)
    case FAC_CF: {
        D3_SupplServiceINFO *pSupplServInfo;
        D3_CFINFO           *pInfo;

        pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
        if (!pSupplServInfo) return 1;
        memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
        pSupplServInfo->SupplServiceTyp = TypCF;
        pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
        pInfo->SuppServReason = 0x3303;
        pInfo->ApplId = D3_FacApplId;
        pInfo->FacilityHandle = D3_FacHandle;
        pInfo->Operation = (enum _CFOperations)D3_FacOperationValue;

        CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
        D3_FacRequestPending = FAC_NOTHING;
        return 1;
    }
#   endif /* defined (CF) */
    case FAC_NOTHING:
        return 0;
    default :
        break;
    }
    info (D3_FacRequestPending == FAC_NOTHING);
    return 1;
}

#endif /* defined (SUPPL_SERVICES) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_6_9(void) {
    switch (D3_Msg.Msg) {
    case DL_RESET_IND:
    	if (D3_State == 6) {
           D3_SetErrorLayer(D3_REASON_LAYER2);
           NEXT (11,D3_TemporaryFailure);
    	}
        return;
    case NL_ALERT_REQ:
        /*--- if SendingComplete is set send a CallProc ---*/
        if (D3_CAPIParam.SendingComplete != 0) {
            if (D3_State == 6) {
                D3_Send_CallSent();
                NEXT (9,0);
            }
            return;
        }
        D3_Send_Alert();
        NEXT (7,0);
        return;
	case NL_INFO_REQ:
        D3_Send_UserInformation();
        return;
    case NL_ACTIVATE_RESP:
        D3_Send_Conn();
        NEXT (8,0);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_INFO:
            if (D3_State == 6) D3_SETTIMER(6);
            return;
        case D3_MSG_NOTIFY:
#           if defined(SUPPL_SERVICES)
            if (D3_State == 9) {
        NotifyInd();
                return;
        }
#           endif
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        case D3_MSG_FAC:
        case D3_MSG_USER_USER:
            if (D3_State == 9) return;
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    case TIMER_IND:
#       if defined (SUPPL_SERVICES)
    if (State_6_9_SupplServTimerInd()) return;
#       endif
        if (D3_State == 6) {
            NEXT (0, D3_TimerExpired);
            return;
        }
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (11, D3_TimerExpired);
        return;
#   if defined (SUPPL_SERVICES)
    case SUPPLSERVICE_REQ:
    State_6_9_SupplServReq();
    return;
#   endif /* defined (SUPPL_SERVICES) */
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MCID)
static void State_10_MCID(void) {
    D3_MCIDSETUPINFO    *pMCIDInfo;

    pMCIDInfo = &pD3_SuppServParam->SupplServiceInfo.MCIDInfo;
    D3_FacApplId = pMCIDInfo->ApplId;
    switch ( pMCIDInfo->Operation) {
    case MCIDRequest:
        D3_FacRequestPending = FAC_MCID;
        D3_InvokeID = MCID_Request_Inv(pMCIDInfo->FacilityDataArray,
                                        D3_NextInvokeID()
                                       );

        D3_Send_SuppServ(pMCIDInfo->FacilityDataArray);
        D3_SETTIMER_EXPLICIT(10, 4);
        break;
#   if defined (DEBUG)
    default:
        CA_PRINTF("State_0: Unknown MCID REQ %u", pMCIDInfo->Operation);
#   endif
    }
}
#endif /* defined (MCID) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_10(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        D3_Send_UserInformation();
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_FAC:
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
#       if defined(HOLD)
        case D3_MSG_HOLD_ACK:
            if (D3_AuxState == 1) {
                CAPI_DEnqueue32(HOLD_IND, D3Data.plci, 0, D3_ChanId);
                D3_BClose();
                D3_BFree();
                D3_AuxState = 3;
                D3_FacRequestPending = FAC_NOTHING;
            }
            return;
        case D3_MSG_HOLD_REJECT:
            if (D3_AuxState == 1) {
                CAPI_DEnqueue32(HOLD_IND,
                D3Data.plci,
                W_CAU_Cause(D3_MsgData.CAU) | D3_REASON_DISCONNECTFROMNETWORK,
                D3_ChanId);
                D3_AuxState = 0;
                D3_FacRequestPending = FAC_NOTHING;
            }
            return;
        case D3_MSG_RETRIEVE_ACK:
            if (D3_AuxState == 4) {
				if (D3_BOpen(FALSE) != 0) {
					CAPI_DEnqueue32(RETRIEVE_IND,
						D3Data.plci,
						D3_ChannelBusy | 0x80 | D3_REASON_DISCONNECTFROMNETWORK,
						D3_ChanId);
					D3_AuxState = 0;
					D3_FacRequestPending = FAC_NOTHING;
					D3_Send_RelAck(D3_ChannelBusy);
					NEXT (-1,0);
		            return;
				}
                CAPI_DEnqueue32(RETRIEVE_IND, D3Data.plci, 0, D3_ChanId);
                D3_AuxState = 0;
                D3_FacRequestPending = FAC_NOTHING;
            }
            return;
        case D3_MSG_RETRIEVE_REJECT:
            if (D3_AuxState == 4) {
                CAPI_DEnqueue32(RETRIEVE_IND,
                D3Data.plci,
                W_CAU_Cause(D3_MsgData.CAU) | D3_REASON_DISCONNECTFROMNETWORK,
                D3_ChanId);
                D3_AuxState = 3;
                D3_FacRequestPending = FAC_NOTHING;
            }
            return;
#       endif
        case D3_MSG_NOTIFY:
#           if defined(SUPPL_SERVICES)
            NotifyInd();
#           endif
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
#   if defined(SUSPEND)
    case SUSPEND_REQ:
        if (D3_AuxState == 0) {
            D3_Send_Suspend();
            NEXT(15, 0);
        }
        return;
#   endif
#   if defined(HOLD)
    case HOLD_REQ:
        if (D3_AuxState == 0) {
            D3_Send_Hold();
            D3_SETTIMER_EXPLICIT(10, 4);
            D3_AuxState = 1;
            D3_FacRequestPending = FAC_HOLD;
        }
        return;
    case RETRIEVE_REQ:
        if (D3_AuxState == 3) {
            D3_Send_Retrieve();
            D3_SETTIMER_EXPLICIT(10, 4);
            D3_AuxState = 4;
            D3_FacRequestPending = FAC_RETRIEVE;
        }
        return;
#   endif
#   if defined (ECT)
    case ECT_REQ:
        {
            PLCI PLCIActive = D3Data.plci;
            PLCI PLCIHeld;

            PLCIHeld = D3_CAPIParam.HeldPlci;
            if (PLCIActive == PLCIHeld) {
                /*----- implicit call tranfer -----*/
                if (D3_AuxState == 3) {
                    D3_InvokeID = ECT_SendExecute_Inv(D3_CAPIParam.FacilityDataArray);
                    D3_Send_Fac();
                    D3_SETTIMER_EXPLICIT(10, 4);
                    D3_FacRequestPending = FAC_ECT;
                }
            }
            else {
                /*----- explizit call tranfer -----*/
                if (D3_AuxState == 0) {
                    D3_InvokeID = ECT_SendLinkIDRequest_Inv(D3_CAPIParam.FacilityDataArray);
                    D3_Send_Fac();
                    D3_SETTIMER_EXPLICIT(10, 4);
                    D3_FacRequestPending = FAC_ECT;
                }
            }
        }
        return;
#   endif
#   if defined (PTY3)
    case PTY3_BEGIN_REQ:
        {
            PLCI PLCIActive = D3Data.plci;
            D3_SetTransAction(D3_CAPIParam.HeldPlci);
            if (D3_AuxState == 3) {
                D3_InvokeID = PTY3_SendBegin3PTY_Inv(D3_CAPIParam.FacilityDataArray);
                D3_Send_Fac();
                D3_SETTIMER_EXPLICIT(10, 4);
                D3_FacRequestPending = FAC_3PTY_BEGIN;
                D3_3PTYReqPLCI = PLCIActive;
            }
            D3_SetTransAction(PLCIActive);
            return;
        }
    case PTY3_END_REQ:
        D3_InvokeID = PTY3_SendEnd3PTY_Inv(D3_CAPIParam.FacilityDataArray);
        D3_Send_Fac();
        D3_SETTIMER_EXPLICIT(10, 4);
        D3_FacRequestPending = FAC_3PTY_END;
        return;
#   endif
#   if defined (MCID)
    case SUPPLSERVICE_REQ:
    case SUPPLSERVICE_RESP:
        switch (pD3_SuppServParam->SupplServiceTyp ) {
        case TypMCID:
            State_10_MCID();
            return;
        default :
            break;
        }
        return;
#   endif
#   if defined(HOLD) || defined(ECT) || defined(PTY3) || defined(MCID)
    case TIMER_IND:
        switch (D3_FacRequestPending) {
        case FAC_HOLD:
            CAPI_DEnqueue32(HOLD_IND, D3Data.plci, 0x3303, D3_ChanId);
            D3_AuxState = 0;
            D3_FacRequestPending = FAC_NOTHING;
            break;
        case FAC_RETRIEVE:
            CAPI_DEnqueue32(RETRIEVE_IND, D3Data.plci, 0x3303, D3_ChanId);
            D3_AuxState = 3;
            D3_FacRequestPending = FAC_NOTHING;
            break;
        case FAC_ECT:
            CAPI_DEnqueue32(ECT_IND, D3Data.plci, 0x3303, D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
        case FAC_3PTY_BEGIN:
            CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_3PTYReqPLCI, 0x3303, D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
        case FAC_3PTY_END:
            CAPI_DEnqueue32(PTY3_END_IND, D3Data.plci, 0x3303, D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
#       if defined(MCID)
        case FAC_MCID: {
            D3_SupplServiceINFO *pSupplServInfo;
            D3_MCIDINFO          *pInfo;

            pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
            if (!pSupplServInfo) return;
            memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
            pSupplServInfo->SupplServiceTyp = TypMCID;
            pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
            pInfo->SuppServReason = 0x3303;
            pInfo->ApplId = D3_FacApplId;
            pInfo->Operation = (enum _MCIDOperations)D3_FacOperationValue;
            CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
        }
#       endif /* defined (MCID) */
        case FAC_NOTHING:
            break;
        default:
            break;
        }
        return;
#   endif
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_11(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        D3_SetErrorLayer(D3_REASON_LAYER3);
        NEXT (19, D3_TimerExpired);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
        }
        return;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_12(void) {
    switch (D3_Msg.Msg) {
    case NL_INFO_REQ:
        D3_Send_Info();
        D3_Send_UserInformation();
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_FAC:
        case D3_MSG_INFO:
        case D3_MSG_USER_USER:
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
        }
        return;
#   if defined (MCID)
    case SUPPLSERVICE_REQ:
    case SUPPLSERVICE_RESP:
        switch (pD3_SuppServParam->SupplServiceTyp ) {
        case TypMCID:
            State_10_MCID();
            return;
        default :
            break;
        }
        return;
    case TIMER_IND:
        switch (D3_FacRequestPending) {
        case FAC_MCID: {
            D3_SupplServiceINFO *pSupplServInfo;
            D3_MCIDINFO          *pInfo;

            pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
            if (!pSupplServInfo) return;
            memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
            pSupplServInfo->SupplServiceTyp = TypMCID;
            pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
            pInfo->SuppServReason = 0x3480 | D3_TimerExpired;
            pInfo->ApplId = D3_FacApplId;
            pInfo->Operation = (enum _MCIDOperations)D3_FacOperationValue;
            CAPI_DEnqueue32(SUPPLSERVICE_IND, D3Data.plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
            D3_FacRequestPending = FAC_NOTHING;
            break;
            }
        default:
            break;
        }
        return;
#   endif /* defined (MCID) */
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_15(void) {
#if defined(SUSPEND)
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        CAPI_DEnqueue32(SUSPEND_IND, D3Data.plci, 0x3303, D3_ChanId);
        NEXT(10, 0);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_FAC:
        case D3_MSG_USER_USER:
        case D3_MSG_INFO:
            return;
        case D3_MSG_SUSPEND_ACK:
            CAPI_DEnqueue32(SUSPEND_IND, D3Data.plci, 0, D3_ChanId);
            D3_BClose();
            NEXT(0, 0);
            return;
        case D3_MSG_SUSPEND_REJECT:
            CAPI_DEnqueue32(SUSPEND_IND,
            D3Data.plci,
            W_CAU_Cause(D3_MsgData.CAU) | D3_REASON_DISCONNECTFROMNETWORK,
            D3_ChanId);
            NEXT(10, 0);
            return;
        case D3_MSG_NOTIFY:
            NotifyInd();
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_17(void) {
#if defined(SUSPEND)
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        CAPI_DEnqueue32(RESUME_IND, D3Data.plci, 0x3303, D3_ChanId);
        NEXT(0, 0);
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_RESUME_ACK:
            CAPI_DEnqueue32(RESUME_IND, D3Data.plci, 0, D3_ChanId);
            NEXT(10, 0);
            return;
        case D3_MSG_RESUME_REJECT:
            CAPI_DEnqueue32(RESUME_IND,
            D3Data.plci,
            W_CAU_Cause(D3_MsgData.CAU) | D3_REASON_DISCONNECTFROMNETWORK,
            D3_ChanId);
            NEXT(0, 0);
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void State_19(void) {
    switch (D3_Msg.Msg) {
    case TIMER_IND:
        if (TimerGetRep(D3_Param) == 0) {
            D3_SetErrorLayer(D3_REASON_LAYER3);
            NEXT (0,0);
        }
        else {
            D3_Send_Rel(D3_LastCause, 0);
        }
        return;
    case DL_DATA_IND:
        switch (D3_MsgData.MessageTyp) {
        case D3_MSG_INFO:
            return;
        default:
            D3_Send_Status(D3_CallStatusInvalid);
            return;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void HandleNotConnected(void) {
    switch (D3_Msg.Msg) {
    case DL_DATA_IND:
        /*--- ev. Daten werden ignoriert (z.B. USA wg. SPID) ---*/
        D3_FrameOK(DL_DATA_IND, (DDATA)D3_Param, (DDATA)D3_Param2);
        return;
    case DL_UNIT_DATA_IND:
        /*--- bei UIDaten entweder ignorieren oder aufbauen ---*/
        if (D3_D2Status == D2_DISCONNECTED) {
            USHORT dummy;
            PLCI   dummy1;
            /* pr¸fen, ob aufbauen oder ignorieren */
#if defined(D2L) && !defined(D2L_NT)
            if ( D3_MsgScan(
                    (( struct _kanal_transfer * ) D3_Param)->Data,
                    (( struct _kanal_transfer * ) D3_Param)->Header.DataLength,
                    &dummy1 ) == D3_MSG_IGNORE )
#else
            if (D3_MsgScan(DDATA_GetBlock((DDATA)D3_Param),
                           DDATA_GetActLength((DDATA)D3_Param, &dummy),
                           &dummy1 ) == D3_MSG_IGNORE )
#endif
            {
                /*--- ignorieren ---*/
                D3_FrameOK(DL_UNIT_DATA_IND, (DDATA)D3_Param, (DDATA)D3_Param2);
                return;
            }
        }
        /*--- kein break ---*/
    case NL_INFO_REQ:
#if defined(FRITZX) && defined(__linux__)
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        if ((D3_Msg.Msg == NL_INFO_REQ) && (D3_Param >= D3_MAX_PLCI) && (pD3_CAPIParam != NULL) &&
        	(D3_CAPIParam.CalledPartyNumber[0] >= 8) && (D3_CAPIParam.CalledPartyNumber[1] == 0xFF) &&
			(D3_CAPIParam.CalledPartyNumber[2] == 'S') && (D3_CAPIParam.CalledPartyNumber[3] == 'v') &&
			(D3_CAPIParam.CalledPartyNumber[4] == 'e') && (D3_CAPIParam.CalledPartyNumber[5] == 'n')) {
			D2_ON[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[6] != '0');
			P2P[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[7] != '0');
			if ((D3_CAPIParam.CalledPartyNumber[8] >= '0') && (D3_CAPIParam.CalledPartyNumber[8] <= ('0' + 63))) {
				D2_TEI[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[8] - '0');
			} else {
				D2_TEI[D3_Interface] = D2C_TeiBroadcast;
			}
#if !defined(KILL_NT_MODE)
#if defined(NT_D_CHANNEL)            
			D3N_SetClearP2P((D3_Interface + NT_D_CHANNEL), P2P[D3_Interface],
							D2M_IsFixedTei(D2_TEI[D3_Interface]) ? D2_TEI[D3_Interface]: 0);
#endif            
#endif /* #if !defined(KILL_NT_MODE) */
			if ((D2_ON[D3_Interface]) && (D3_D2Status == D2_DISCONNECTED)) {
				B2Co_ChangeTEI(D3_Interface, D2_TEI[D3_Interface]);
                /*--- D2_TEI[D3_Interface] = -1; ---*/
				/*--- und D2 aufbauen ---*/
				/* Status muss f¸r D2L erst gesetzt werden, da dann Funktionsaufruf (rekursiver Aufruf von DL_RELEASE_IND) */
				D3_D2Status = D2_INCONNECT;
				D2_Enqueue32(DL_ESTABLISH_REQ, 10, 0, D3_ChanId);
			}
            FreeCAPIParams();
            break;
		}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
    case NL_ESTABLISH_REQ:
    case NL_RELEASE_REQ:
#   if defined(SUSPEND)
    case RESUME_REQ:
#   endif
#   if defined(SUPPL_SERVICES)
    case SUPPLSERVICE_REQ:
    case SUPPLSERVICE_RESP:
#   endif
        /*--- Messages merken und bei Bedarf aufbauen ---*/
        D3_LocalEnqueue32(D3_Msg.Msg, D3_Param, D3_Param2, D3_ChanId);
        if (D3_D2Status == D2_DISCONNECTED) {
            /*--- und D2 aufbauen ---*/
            /* Status muss f¸r D2L erst gesetzt werden, da dann Funktionsaufruf (rekursiver Aufruf von DL_RELEASE_IND) */
            D3_D2Status = D2_INCONNECT;
            D2_Enqueue32(DL_ESTABLISH_REQ, 10, 0, D3_ChanId);
        }
        PENDING_STATUS = 0;
        return;
    case DL_ESTABLISH_IND:
#       if defined(T1)
        CM_Switch_Led(TRUE, E2_LED);
#       endif
        D3_D2Status = D2_CONNECTED;
        ActivateLocalQueue();
        PENDING_STATUS = 0;
#if defined(FRITZX) && defined(__linux__)
		if (D2_TEI[D3_Interface] != -1) {
            D2_TEI[D3_Interface] = -1;
		}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
        if (!D2_ON[D3_Interface]) D3_SetIdleTimer();
        return;
    case DL_RELEASE_IND:
#       if defined(T1)
        CM_Switch_Led(FALSE, E2_LED);
#       endif
        switch (D3_D2Status) {
        case D2_INCONNECT:
            CancelLocalQueue((USHORT)(0x3300 | D3_Param2));
            break;
        case D2_INDISCONNECT:
            ActivateLocalQueue();
#if defined(FRITZX) && defined(__linux__)
			if (D2_TEI[D3_Interface] != -1) {
				D3_D2Status = D2_DISCONNECTED;
				B2Co_ChangeTEI(D3_Interface, D2_TEI[D3_Interface]);
				/*--- D2_TEI[D3_Interface] = -1; ---*/
				D3_SetHoldActiveTimer();
				return;
			}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
            break;
        default :
            break;
        }
        D3_D2Status = D2_DISCONNECTED;
#if defined(FRITZX) && defined(__linux__)
		if (D2_TEI[D3_Interface] != -1) {
			B2Co_ChangeTEI(D3_Interface, D2_TEI[D3_Interface]);
            /*--- D2_TEI[D3_Interface] = -1; ---*/
		}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
        if (D2_ON[D3_Interface]) D3_SetIdleTimer();
        return;
    case NL_DEACTIVATE_REQ:
        D3_SetTransAction((PLCI)D3_Param);
        D3_CRFree();
        return;
    case TIMER_IND:
        D3_STOPTIMER((PLCI)TimerGetParam(D3_Param));
        return;
    case TIMER2_IND:
        if (D2_ON[D3_Interface] && (D3_D2Status == D2_DISCONNECTED)) {
            /* Status muss f¸r D2L erst gesetzt werden, da dann Funktionsaufruf (rekursiver Aufruf von DL_RELEASE_IND) */
            D3_D2Status = D2_INCONNECT;
            D2_Enqueue32(DL_ESTABLISH_REQ, 10, 0, D3_ChanId);
        }
        return;

    case NL_ESTABLISH_RESP:
 		/* NL_ESTABLISH_RESP hat kein CapiParam -> also auch nicht freigeben */
        return;
    /*--- ignore message, but free CAPI Resource ---*/
	case DL_EARLYB3_CONF: /*--- kommt nur wenn DL_EARLYB3_REQ nicht geht, weil Appl kein EarlyB3 will ---*/
    case NL_ACTIVATE_RESP:
    case NL_ALERT_REQ:
#   if defined(HOLD)
    case HOLD_REQ:
    case RETRIEVE_REQ:
#   endif
#   if defined(SUSPEND)
    case SUSPEND_REQ:
#   endif
#   if defined(ECT)
    case ECT_REQ:
#   endif
#   if defined(PTY3)
    case PTY3_BEGIN_REQ:
    case PTY3_END_REQ:
#   endif
        assert (pD3_CAPIParam == &DEFAULTCapiParam);
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_CAPIParam != NULL);
        FreeCAPIParams();
        break;
    default:
#       if !defined(NDEBUG)
        CA_PRINTF ("WARNING: may result in loss of memory!!!");
#       endif
    break;
    }
#   if !defined(NDEBUG)
    CA_PRINTF ("D3_Handler(NotConnect): %s not handled\n", MSGTYPE(D3_Msg.Msg));
#   endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void HandleDataInd(void) {
    if (HandleDataIndication() == HANDLE_FRAME) {
        if (HandleGlobalConditions() == HANDLE_FRAME) {
            if ( (W_LEN(D3_MsgData.CHI) == 0) ||
                 ((D3_State > 10) && (D3_State != 17))
               ) {
                /*----- Channel muss nicht geprueft werden -----*/
                (*D3_Protocoll(D3_State)) ();
            }
            else {
#               if !defined(T1)
                /*----- D-Kanal-Verbindung ?! -----*/
                if ( (D3_BCh == -1) &&
                     ((W_CHI_Ident(D3_MsgData.CHI) & 0x07) == 0x04)
                   ) {
                    D3_DChannelOnly = TRUE;
                    (*D3_Protocoll(D3_State)) ();
                }
                else
#               endif
                {
                    switch (D3_BAlloc (W_CHI_Channel(D3_MsgData.CHI),
                                       W_CHI_Forced(D3_MsgData.CHI))
                           ) {
                    case 0:
                        (*D3_Protocoll(D3_State)) ();
                        break;
                    default:
                    case - 1:   /*----- B-Kanal wird benutzt !? -----*/
                    case - 2:   /*----- kein freier B-Kanal !   -----*/
                        D3_Send_RelAck(D3_ChannelBusy);
                        NEXT (-1,0);
                        break;
                    case - 3:   /*----- kein B-Kanal angefordert !   -----*/
                        D3_Send_RelAck(D3_NoChannelAvail);
                        NEXT (-1,0);
                        break;
                    }
                }
            }
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void HandleReleaseReq(void) {
    BYTE    Reason = 0;
    switch (D3_CAPIParam.RejCause) {
    case rj_IgnoreCall:
        /*----- ETS300102 Annex B.3.1 -----*/
        if (P2P[D3_Interface]) Reason = D3_IncompatibleDestination;
        break;
    case rj_NormalCallClearing:
        Reason = D3_NormalCallClearung;
        break;
    case rj_UserBusy:
        Reason = D3_ChannelBusy;
        break;
    case rj_ChannelNotAvailable:
        Reason = D3_NoChannelAvail;
        break;
    case rj_FacilityRejected:
        Reason = D3_FacilityRejected;
        break;
    case rj_ChannelUnacceptable:
        Reason = D3_ChannelUnacceptable;
        break;
    case rj_IncompatibleDestination:
        Reason = D3_IncompatibleDestination;
        break;
    case rj_DestinationOutOfOrder:
        Reason = D3_DestinationOutOfOrder;
        break;
    case rj_CallControlSupervision:
        Reason = D3_NormalCallClearung;
        D3_SetErrorLayer(D3_REASON_CALLCONTROLSUPERVISION);
        break;
    default:
        /* 0x34xx causes */
        Reason = (BYTE) (D3_CAPIParam.RejCause & 0x7f);
    }

    if (D3_State <= 10) {
        if (D3_State == 6) {
            if (Reason) D3_Send_RelAck(Reason);
            NEXT (-1,0);
        }
        else {
            NEXT (11, Reason);
        }
    }
    else if (D3_State == 12) {
        NEXT (19, Reason);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3Te_Handler(void) {

    PLCI    plci;

    if (D3_D2Status != D2_CONNECTED) {
        HandleNotConnected();
        return;
    }

    switch (D3_Msg.Msg) {
    case DL_DATA_IND:
        /*--- Zuerst Ressourcen von D2 freigeben ---*/
        /*--- dann bearbeiten ---*/
#if !defined(D2L) || defined(D2L_NT)
        D2_Enqueue32(DL_READY_REQ, D3_Param2, 0, D3_ChanId);
#endif
        HandleDataInd();
        /*--- und jetzt DDATA freigeben ---*/
#if !defined(D2L) || defined(D2L_NT)
        DDATA_Free( (DDATA)D3_Param );
#else
        Transfer_Unlink(( struct _kanal_transfer * ) D3_Param );
#endif

        CheckPendingStatus();
        break;

    case DL_UNIT_DATA_IND:
        /*--- erst bearbeiten ---*/
        HandleDataInd();
        /*--- dann DDATA freigeben ---*/
#if !defined(D2L) || defined(D2L_NT)
        DDATA_Free( (DDATA)D3_Param );
#else
        Transfer_Unlink(( struct _kanal_transfer * ) D3_Param );
#endif
        CheckPendingStatus();
        break;

    case TIMER_IND:
        plci = (PLCI)TimerGetParam(D3_Param);
        assert (plci != NO_PLCI);
        /*--- Spezialfall: SupplService Timer ? ---*/
        if (plci >= D3_MAX_PLCI) {
            D3_SetTransAction(plci);
            assert (D3_State == 0);
            (*D3_Protocoll(D3_State)) ();
            break;
        }
        /*--- normaler Timer ---*/
        D3_SetTransAction(plci);
        if (D3_PLCIInUseByD3 && (D3_Param2 == (USHORT) D3_State)) {
            (*D3_Protocoll(D3_State)) ();
            CheckPendingStatus();
        }
        break;

    case TIMER2_IND:
        if (D2_ON[D3_Interface]) break;
        if (D3_CheckReleaseD2()) {
            /* Status muss f¸r D2L erst gesetzt werden, da dann Funktionsaufruf (rekursiver Aufruf von DL_RELEASE_IND) */
            D3_D2Status = D2_INDISCONNECT;
            D2_Enqueue32(DL_RELEASE_REQ, 0, 0, D3_ChanId);
#           if defined(T1)
            CM_Switch_Led(FALSE, E2_LED);
#           endif
        }
        break;

    case DL_RELEASE_IND:
#       if defined(T1)
        CM_Switch_Led(FALSE, E2_LED);
#       endif
        D3_D2Status = D2_DISCONNECTED;
        for (plci = 0; plci < D3_MAX_PLCI; plci++) {
            D3_SetTransAction(plci);
            if (D3_PLCIInUseByD3) {
                if (D3_CRInterface != D3_Interface) continue;
                D3_SetErrorLayer((int)(0x3300 | D3_Param2));
                NEXT (0,0);
            }
        }
#if defined(FRITZX) && defined(__linux__)
		if (D2_TEI[D3_Interface] != -1) {
			B2Co_ChangeTEI(D3_Interface, D2_TEI[D3_Interface]);
            /*--- D2_TEI[D3_Interface] = -1; ---*/
		}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
        if (D2_ON[D3_Interface]) {
#if defined(FRITZX) && defined(__linux__)
			/* Wir wollen keinen E1-Abbau, daher auch D2-Abbau verhindern! */
			/* Status muss f¸r D2L erst gesetzt werden, da dann Funktionsaufruf (rekursiver Aufruf von DL_RELEASE_IND) */
			D3_SetHoldActiveTimer();
#else /*--- #if defined(FRITZX) && defined(__linux__) ---*/
        	D3_SetIdleTimer();
#endif /*--- #else ---*/ /*--- #if defined(FRITZX) && defined(__linux__) ---*/
		}
        break;

    case DL_RESET_IND:
        for (plci = 0; plci < D3_MAX_PLCI; plci++) {
            D3_SetTransAction(plci);
            if (D3_PLCIInUseByD3) {
                if (D3_CRInterface != D3_Interface) continue;
                (*D3_Protocoll(D3_State)) ();
            }
        }
        break;

	case NL_ESTABLISH_RESP: /* NL_ESTABLISH_RESP hat kein CapiParam -> also auch nicht freigeben */
		break;

	case DL_EARLYB3_CONF: /*--- kommt nur wenn DL_EARLYB3_REQ nicht geht, weil Appl kein EarlyB3 will ---*/
        assert (pD3_CAPIParam == &DEFAULTCapiParam);
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_CAPIParam != NULL);
        FreeCAPIParams();
        break;

    case NL_INFO_REQ:
        assert (pD3_CAPIParam == &DEFAULTCapiParam);
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_CAPIParam != NULL);
#if defined(FRITZX) && defined(__linux__)
        if ((D3_Param >= D3_MAX_PLCI) && (pD3_CAPIParam != NULL) &&
        	(D3_CAPIParam.CalledPartyNumber[0] >= 8) && (D3_CAPIParam.CalledPartyNumber[1] == 0xFF) &&
			(D3_CAPIParam.CalledPartyNumber[2] == 'S') && (D3_CAPIParam.CalledPartyNumber[3] == 'v') &&
			(D3_CAPIParam.CalledPartyNumber[4] == 'e') && (D3_CAPIParam.CalledPartyNumber[5] == 'n')) {
			D2_ON[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[6] != '0');
			P2P[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[7] != '0');
			if ((D3_CAPIParam.CalledPartyNumber[8] >= '0') && (D3_CAPIParam.CalledPartyNumber[8] <= ('0' + 63))) {
				D2_TEI[D3_Interface] = (D3_CAPIParam.CalledPartyNumber[8] - '0');
			} else {
				D2_TEI[D3_Interface] = D2C_TeiBroadcast;
			}
#if !defined(KILL_NT_MODE)
#if defined(NT_D_CHANNEL)            
			D3N_SetClearP2P((D3_Interface + NT_D_CHANNEL), P2P[D3_Interface],
							D2M_IsFixedTei(D2_TEI[D3_Interface]) ? D2_TEI[D3_Interface]: 0);
#endif            
#endif /* #if !defined(KILL_NT_MODE) */
			for (plci = 0; plci < D3_MAX_PLCI; plci++) {
				D3_SetTransAction(plci);
				if (D3_PLCIInUseByD3) {
					if (D3_CRInterface != D3_Interface) continue;
					D3_Send_RelAck(0);
					D3_SetErrorLayer((int)(0x3302));
					NEXT (0,0);
				}
			}
            D3_D2Status = D2_INDISCONNECT;
            D2_Enqueue32(DL_RELEASE_REQ, 0, 0, D3_ChanId);
            FreeCAPIParams();
            break;
		}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
        if (D3_CAPIParam.FacilityDataArray[0]) {
            D3_SetTransAction((PLCI)D3_Param);
            D3_Send_Fac();
        }
        if (D3_Param >= D3_MAX_PLCI) {
            FreeCAPIParams();
            break;
        }
        /*----- kein break -----*/
    case NL_ESTABLISH_REQ:
    case NL_ACTIVATE_RESP:
    case NL_ALERT_REQ:
#   if defined(HOLD)
    case HOLD_REQ:
    case RETRIEVE_REQ:
#   endif
#   if defined(SUSPEND)
    case SUSPEND_REQ:
    case RESUME_REQ:
#   endif
#   if defined(ECT)
    case ECT_REQ:
#   endif
#   if defined(PTY3)
    case PTY3_BEGIN_REQ:
    case PTY3_END_REQ:
#   endif
        assert ((pD3_CAPIParam == QUEUE_Param2Ptr(D3_Param2)) || (pD3_CAPIParam == &DEFAULTCapiParam));
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_CAPIParam != NULL);
        D3_SetTransAction((PLCI)D3_Param);
        if (D3_PLCIInUseByD3) {
            (*D3_Protocoll(D3_State)) ();
            CheckPendingStatus();
        }
        FreeCAPIParams();
        break;

#   if defined(SUPPL_SERVICES)
    case SUPPLSERVICE_REQ:
    case SUPPLSERVICE_RESP:
        pD3_SuppServParam = (D3_SupplServiceSETUP_INFO *)QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_SuppServParam != NULL);
        D3_SetTransAction((PLCI)D3_Param);
        (*D3_Protocoll(D3_State)) ();
        MEM_SubFree(NULL, pD3_SuppServParam);
        break;
#   endif

    case NL_RELEASE_REQ:
        assert (pD3_CAPIParam == &DEFAULTCapiParam);
        pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
        assert (pD3_CAPIParam != NULL);
        D3_SetTransAction((PLCI)D3_Param);
        if (D3_PLCIInUseByD3 && (D3_State!=0)) {
            HandleReleaseReq();
        }
        FreeCAPIParams();
        break;

    case NL_DEACTIVATE_REQ:
        D3_SetTransAction((PLCI)D3_Param);
        if (!D3_PLCIInUseByD3 || (D3_State==0)) break;
        NEXT (19,0);    /*----- RelAck fÅhrt bei PABX -----*/
        break;          /*----- zu Problemen ! -----*/

    case DL_ESTABLISH_IND:
        /* Reestablish happened, DL_RESET_IND already handled. */
        break;

    case DL_DEAKT_IND:
        info(D3_Msg.Msg != DL_DEAKT_IND);
        break;

    default:
        assert (0);
    }   /*----- switch(D3_Msg.Msg) -----*/

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define NO  300     /*----- 5 Minuten gegen AufhÑngen -----*/
static USHORT _D3_T303[MAXProtocol] = {  4,  4, 10,  4, NO,  3 };
static USHORT _D3_T304[MAXProtocol] = { 30, 30, 60, 30, 15, NO };
static USHORT _D3_T305[MAXProtocol] = { 30, 30,  4, 30, 30,  4 };
static USHORT _D3_T308[MAXProtocol] = {  4,  4,  4,  4,  4,  4 };
static USHORT _D3_T310[MAXProtocol] = {120,120, 60,120, NO,  5 };
static USHORT _D3_T313[MAXProtocol] = {  4,  4,  4,  4, NO, NO };
#if (MAXProtocol != 6)
# error TIMER anpassen !!!
#endif

/*---------------------------------------------------------------------------*\
 * Annahme: Protokoll des Interfaces 0 ist zulassungsrelevant
\*---------------------------------------------------------------------------*/
void D3_ProtocolInit() {
    D3_STATE[0].TimerValue = 0;
    D3_STATE[1].TimerValue = _D3_T303[*PROTOCOL[0]];
    D3_STATE[2].TimerValue = _D3_T304[*PROTOCOL[0]];
    D3_STATE[3].TimerValue = _D3_T310[*PROTOCOL[0]];
    D3_STATE[4].TimerValue = NO;
    D3_STATE[6].TimerValue =  15;       /*----- CAPI intern ... -----*/
    D3_STATE[7].TimerValue =  NO;       /*----- CAPI intern ... -----*/
#   if defined (AT_C)
    D3_STATE[8].TimerValue = NO;        /*--- handled by AT-Layer 1 ---*/
#   else
    D3_STATE[8].TimerValue = _D3_T313[*PROTOCOL[0]];
#   endif
    D3_STATE[9].TimerValue =  NO;       /*----- CAPI intern ... -----*/
    D3_STATE[11].TimerValue = _D3_T305[*PROTOCOL[0]];
    D3_STATE[12].TimerValue =  NO;       /*----- CAPI intern ... -----*/
    D3_STATE[15].TimerValue = 4;
    D3_STATE[17].TimerValue = 4;
    D3_STATE[19].TimerValue = _D3_T308[*PROTOCOL[0]];

    memset (&DEFAULTCapiParam, 0, sizeof(DEFAULTCapiParam));
    D3_ScanInit();
}
#undef NO

