/*---------------------------------------------------------------------------*\

 * $Id: cm.c 1.237 2006/10/16 17:09:32Z strevisany Exp $

 * $Log: cm.c $
 * Revision 1.237  2006/10/16 17:09:32Z  strevisany
 * Revision 1.236  2006/07/12 07:10:42Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.235  2005/07/04 10:03:45Z  strevisany
 * Revision 1.234  2005/07/04 09:44:55Z  strevisany
 * Revision 1.233  2005/05/25 08:54:09Z  strevisany
 * Revision 1.232  2005/02/18 12:05:53Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.231  2005/02/16 14:39:53Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.230  2005/02/08 15:57:04Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.229  2004/11/24 14:30:41Z  NPansch
 * - NP: Freigabe 3.11-07
 * Revision 1.228  2004/09/14 10:30:41Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung f¸r den CAPI-Filter-Treiber
 * Revision 1.227  2004/09/10 10:23:19Z  ugillieron
 * Revision 1.226  2004/08/23 13:59:38Z  ugillieron
 * Revision 1.225  2004/08/23 13:56:26Z  ugillieron
 * Revision 1.224  2004/08/19 08:28:13Z  NPansch
 * - NP: ReleaseCandidate 3.11-06 f¸r F!C PCI, F!C PCMCIA
 * Revision 1.223  2004/08/06 10:58:12Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.222  2004/07/27 13:51:03Z  ugillieron
 * Weniger Stack Speicher alloziieren, wenn Rahmenbdingungen von ALADIN4: kein B-Kanal, kein X.31, eigenes D-Kanal X.75
 * Revision 1.221  2004/07/16 07:18:22Z  strevisany
 * Revision 1.220  2004/06/17 08:28:48Z  broesicke
 * Revision 1.219  2004/06/17 07:57:54Z  strevisany
 * Revision 1.218  2004/06/17 07:56:19Z  strevisany
 * Defines bereinigt
 * Revision 1.217  2004/05/28 12:30:51Z  broesicke
 * Revision 1.216  2004/05/26 08:13:50Z  broesicke
 * Revision 1.215  2004/04/13 13:35:47Z  NPansch
 * - NP: Freigabe 3.11-05
 * Revision 1.214  2004/03/16 16:52:51Z  strevisany
 * Revision 1.213  2003/09/22 11:06:09Z  NPansch
 * - NP: 3.11-04 f¸r BT AP DSL MasterCD
 * Revision 1.212  2003/06/02 11:32:21Z  NPansch
 * - NP: Freigabe 3.11-03
 * Revision 1.211  2003/03/07 13:59:00Z  NPansch
 * - NP: Freigabe 3.11-02
 * Revision 1.210  2003/02/25 13:14:08Z  NPansch
 * - NP: Freigabe 3.11-01
 * Revision 1.209  2003/02/13 13:31:29Z  NPansch
 * - NP: Revision 3.10-07
 * Revision 1.208  2003/01/17 14:50:03Z  NPansch
 * - NP: Revision 3.10-06
 * Revision 1.207  2002/11/19 12:11:02Z  blabitzke
 * - BL: Update der HDLC_Routinen
 * Revision 1.206  2002/11/04 12:26:25Z  NPansch
 * - NP: Freigabe 3.10-04
 * Revision 1.205  2002/10/04 08:39:18Z  NPansch
 * - NP: Freigabe 3.10-03
 * Revision 1.204  2002/06/10 12:04:52Z  klinde
 * - KL: neue TROJA Implementation
 * Revision 1.203  2002/05/30 15:09:31Z  NPansch
 * - NP: Freigabe 3.10-01 (B1, "DATEV-Bugfix")
 * Revision 1.202  2002/04/08 13:21:44Z  NPansch
 * - NP: Freigabe 3.10-00 (B1, FRITZ!-Serie)
 * Revision 1.201  2002/02/18 16:12:14Z  NPansch
 * - NP: ReleaseCandidate Teledat 320
 * Revision 1.200  2002/02/12 15:32:52Z  NPansch
 * - NP: Freigabe 3.09-13 (F!C DSL)
 * Revision 1.199  2001/06/19 13:26:52Z  mbahr
 * mbahr: Irrtum D2_ON bei AT_C doch nicht notwendig
 * Revision 1.198  2001/06/07 11:19:33Z  broesicke
 * nur ein Controller: auch  f¸r M3
 * Revision 1.197  2001/06/07 07:41:09Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.196  2001/05/31 12:54:18Z  mplein
 * -MP/NP: pfCA_IndicatedVersion bei allen passiven Stacks
 * Revision 1.195  2001/05/31 11:41:08Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.194  2001/05/08 15:37:08Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.193  2001/04/17 11:01:21Z  mbahr
 * mbahr: D2_ON f¸r AT_C ebenfalls notwendig
 * Revision 1.192  2001/04/02 14:36:58Z  HJOrtmann
 * Revision 1.191  2001/02/28 09:43:16Z  HJOrtmann
 * - Freigabe 3.09-10
 * Revision 1.190  2001/01/23 10:19:16Z  HJOrtmann
 * - HJO: Checkpoint 3.09-09
 * Revision 1.189  2000/09/25 12:46:36Z  HJOrtmann
 * - HJO: wg. allpatch Fehler
 * Revision 1.188  2000/09/13 11:00:27Z  HJOrtmann
 * - HJO: RC 3.09-07
 * Revision 1.187  2000/09/13 10:37:56Z  MPommerenke
 * - MaPom: ] am Ende der Revision
 * Revision 1.186  2000/07/21 10:04:27Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.185  2000/07/13 13:23:40Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.184  2000/05/10 10:51:46Z  HJOrtmann
 * - HJO: ISO3309  und FRITZ!DataServer (B3Protokoll) ermˆglicht
 * Revision 1.183  2000/04/06 08:30:28Z  MPommerenke
 * -MaPom: revision String auf 3.09-01 ge‰ndert
 * Revision 1.182  2000/04/04 14:50:00Z  DFriedel
 * - Diego/OStoyke: MS extension __stdcall usw. f¸r __linux__ wegdefiniert
 *                                    CM_GetRevision nicht mehr notwendig
 * Revision 1.181  2000/04/03 10:36:17Z  HJOrtmann
 * QS f¸r Freigabe 3.09
 * Revision 1.180  2000/03/27 10:29:14Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (Slash, memmove, CM_GetRevision)
 * Revision 1.179  2000/03/20 14:25:15Z  MPommerenke
 * - MaPom: Stack fuer Sched auf 32KBytes (nur C4)
 * Revision 1.178  2000/03/10 13:51:31Z  HJOrtmann
 * - HJO: 3.08-14: X.25, neuer Scheduler, kein VN3, ...
 * Revision 1.177  2000/03/07 15:49:26Z  HJOrtmann
 * - HJO: Init und ResetRessources f¸r manu und trace
 * Revision 1.176  2000/02/22 15:38:43Z  HJOrtmann
 * - HJO: T1T_LedExitCause f¸r B1/T1 Lib
 * Revision 1.175  2000/02/22 14:59:32Z  HJOrtmann
 * Revision 1.174  2000/02/02 15:02:10Z  HJOrtmann
 * - HJO/MP: Md_Flaggen (f¸r PostMortemDump im DEBUG Fall)
 * Revision 1.173  2000/01/27 14:54:24Z  HJOrtmann
 * - HJO/KL: Festverbindungen korrigiert
 * Revision 1.172  2000/01/10 15:27:59Z  HJOrtmann
 * - HJO: 3.08-11 mit korrigiertem Facility-Verhalten
 * Revision 1.171  1999/11/30 13:44:46Z  HJOrtmann
 * - HJO: 3.08-10: n‰chster Versuch
 * Revision 1.170  1999/11/22 16:22:41Z  HJOrtmann
 * - HJO/MP: FIXED_TEI_VALUE not used anymore
 * Revision 1.169  1999/11/17 13:16:54Z  HJOrtmann
 * - HJO: Freigabe 3-08--09
 * Revision 1.168  1999/11/11 10:04:46Z  HJOrtmann
 * - HJO/DF: bei wakeup (passiv) ListenMask neu einstellen
 * Revision 1.167  1999/11/08 16:36:02Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.166  1999/11/03 13:21:24Z  HJOrtmann
 * - HJO: 3.08-07: SecurityBug AOC fixed
 * Revision 1.165  1999/10/27 13:11:29Z  DFriedel
 * - Diego/Sven: Anpassung _fmemmove/memmove fÅr MSDOS aus der CLib
 * Revision 1.164  1999/10/21 11:55:15Z  HJOrtmann
 * - HJO/NP: B3-IRQ wg. transparenten Protokollen (Fax)
 * Revision 1.163  1999/10/15 12:56:28Z  MPommerenke
 * - MaPom: C4: memmove selber in lib
 * Revision 1.162  1999/10/04 12:54:55Z  HJOrtmann
 * -05
 * Revision 1.161  1999/10/01 15:01:50Z  HJOrtmann
 * - HJO/Diego: memmove erst mal immer selber
 * Revision 1.160  1999/10/01 13:54:02Z  HJOrtmann
 * - HJO: 3.08-04
 * Revision 1.159  1999/09/23 11:21:50Z  MPommerenke
 * - MaPom: veraltete Kommentare entfernt
 * Revision 1.158  1999/09/15 09:56:03Z  HJOrtmann
 * - HJO/AKO: B1 Faxlib Kompatibilit‰t f¸r FAXPOLL2
 * Revision 1.157  1999/09/15 07:48:12Z  MPommerenke
 * - MaPom: tests entfernt
 * Revision 1.156  1999/09/14 13:19:43Z  HJOrtmann
 * - HJO/NP: Initialisierung passive Karten korrigiert
 * Revision 1.155  1999/09/10 14:11:55Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.154  1999/09/07 14:09:05Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.153  1999/09/06 14:27:18Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.152  1999/09/06 13:10:47Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.151  1999/08/20 08:53:39Z  HJOrtmann
 * - HJO: SELECT_B_PROTOCOL restauriert die alten Protokolle
 * Revision 1.150  1999/08/04 15:41:55Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.149  1999/08/02 12:02:16Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.148  1999/07/02 13:35:49  HJOrtmann
 * - HJO: Patch ResetallRessources
 * Revision 1.147  1999/06/11 09:21:10  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.146  1999/06/07 16:43:37  HJOrtmann
 * - HJO: Compilerwarnungen
 * Revision 1.145  1999/06/07 09:55:53  HJOrtmann
 * - HJO: Korrektur _trransputer
 * Revision 1.144  1999/06/04 12:52:46  HJOrtmann
 * - HJO/Sven: kein MAPMALLOC mehr
 * Revision 1.143  1999/06/04 10:21:05  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.142  1999/05/31 12:40:32  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.141  1999/05/04 13:20:00  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.140  1999/04/22 13:32:53  HJOrtmann
 * - HJO: 3.07-01 ?!
 * Revision 1.139  1999/04/16 11:12:31  HJOrtmann
 * - HJO: keine VCOMM Spezialbehandlung mehr
 * Revision 1.138  1999/03/30 12:22:52  HJOrtmann
 * - HJO: 3.07-00
 * Revision 1.137  1999/03/05 15:50:26  HJOrtmann
 * - HJO: _ICC entfernt (nmalloc und glmalloc nicht mehr benˆtigt)
 * Revision 1.136  1999/03/02 16:13:18  HJOrtmann
 * Revision 1.135  1999/03/02 13:02:07  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.134  1999/03/01 15:51:49  HJOrtmann
 * - HJO: Anpassung ARM_CC
 * Revision 1.133  1999/02/25 13:25:48  HJOrtmann
 * - HJO: ARM_CC
 * Revision 1.132  1999/02/25 13:25:17  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.131  1999/02/16 14:17:12  HJOrtmann
 * - HJO/MP: 3.06-15f (Bugfix ADC?: INVAL_DATA_CONFs nicht in die Anwendung
 *           dadurch keine DATA_B3_REQs w‰hrend des Abbaus
 * Revision 1.130  1999/02/09 08:52:34  HJOrtmann
 * - HJO: 3.06-15e: Reestablish bei V.42bis oder transp. B3
 * Revision 1.129  1999/02/08 09:18:38  HJOrtmann
 * Revision 1.128  1999/01/22 15:10:45  HJOrtmann
 * - HJO/MP: SPID Aushandlung und RessourceHandling
 * Revision 1.127  1999/01/21 12:33:58  HJOrtmann
 * - HJO/MP: V.42bis XID Aushandlungsfehler incoming call
 * Revision 1.126  1999/01/06 13:44:49  HJOrtmann
 * - HJO: release candidate
 * Revision 1.125  1998/11/20 13:27:06  HJOrtmann
 * - MP: Integration B3 Protokoll X.25<-->X.75 (FritzServer)
 * Revision 1.124  1998/11/18 16:29:11  HJOrtmann
 * - HJO: GSM, Generierungsumgebung, neue Geb¸hrenanzeige
 * Revision 1.123  1998/11/11 17:29:49  HJOrtmann
 * - HJO: -14e: ab hier Entwicklung mit Ressourcefreigabe mˆglich
 * Revision 1.122  1998/11/11 16:14:08  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.121  1998/11/11 14:51:22  HJOrtmann
 * Revision 1.120  1998/11/03 14:10:21  HJOrtmann
 * - HJO: D3Hndlr: Ressourcenfreigabe
 * Revision 1.119  1998/10/16 13:42:33  HJOrtmann
 * - HJO: CIP aus BC, Fehler bei FACILITY_REQ fehlerbehandlung
 * Revision 1.118  1998/10/06 15:23:41  HJOrtmann
 * - HJO/KL: D3 <--> CAPI Paramater dynamisch erzeugt
 * Revision 1.117  1998/09/24 11:47:07  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.116  1998/08/28 08:02:21  HJOrtmann
 * - HJO/MaPom: Aktualisierung MOBILE
 * Revision 1.115  1998/08/24 14:20:09  HJOrtmann
 * Revision 1.114  1998/08/14 14:53:58  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.113  1998/08/10 14:48:28  HJOrtmann
 * - HJO: B2 Statemaschine ge‰ndert:
 *        mehrfaches DL_AKT_REQ bearbeiten und ev. Freigabe
 * Revision 1.112  1998/07/22 10:27:04  HJOrtmann
 * - HJO: Checkpoint 3.06-11b
 * Revision 1.111  1998/07/20 10:39:29  HJOrtmann
 * - HJO: Redirection IE Unterst¸tzung
 *        Probleme nach Rufablehnung gelˆst
 * Revision 1.110  1998/05/14 15:37:42  DFriedel
 * - Diego: Version-String 3.06-10
 * Revision 1.109  1998/05/13 14:33:36  HJOrtmann
 * - HJO: neue FAX Schnittstelle, 56kbit, E1 Zulassung
 * Revision 1.108  1998/05/06 10:12:37  HJOrtmann
 * - MP: X.25 ¸berlappender Aufbau (Anwendung / X.75) gefixed
 * Revision 1.107  1998/05/05 11:02:41  HJOrtmann
 * - E1 Aenderung vor Freigabe (wg. E1 Zulassung)
 * Revision 1.106  1998/04/28 08:29:25  HJOrtmann
 * - HJO: Fehler FaxPoll beseitigt
 *        Gebuehren in Betraegen werden in Pfennigen gemeldet
 * Revision 1.105  1998/04/21 13:32:13  HJOrtmann
 * - HJO: bei DKanal only vorerst kein ChannelAlloc testen
 * Revision 1.104  1998/04/20 12:42:22  HJOrtmann
 * - MP: ƒnderungen wg. USA
 * Revision 1.103  1998/04/15 11:28:51  HJOrtmann
 * Revision 1.102  1998/04/08 11:53:48  HJOrtmann
 * - MP: Statusmaschine B2 korrigiert
 * Revision 1.101  1998/04/02 11:44:24  HJOrtmann
 * Revision 1.100  1998/03/31 13:06:35  HJOrtmann
 * - HJO: ReleaseCandidat
 * Revision 1.99  1998/03/02 17:15:30  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.98  1998/02/23 14:13:46  HJOrtmann
 * Revision 1.97  1998/02/10 14:47:58  HJOrtmann
 * - HJO: RelCause doch drin lassen
 * Revision 1.96  1998/02/10 13:49:07  HJOrtmann
 * - HJO: REL nur mit einem CAUSE Parameter (wg. Zulassung Italien)
 * Revision 1.95  1998/02/05 14:58:41  HJOrtmann
 * - HJO/MP: (Fataler?) Listenfehler beseitigt
 * Revision 1.94  1998/02/05 12:50:21  HJOrtmann
 * - HJO: bei RELEASE_REQ wieder DISC senden (auﬂer im State 6)
 * Revision 1.93  1998/02/03 18:20:53  HJOrtmann
 * - HJO: ci vergessen :-(
 * Revision 1.92  1998/01/16 15:25:24  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.91  1998/01/07 13:47:06  HJOrtmann
 * - Lieferung TROJA (3.06-08t)
 * Revision 1.90  1997/11/25 14:48:32  HJOrtmann
 * - HJO: VCOMM: wg. EUMEX322 immer COMM reservieren...
 * Revision 1.89  1997/11/25 08:53:59  HJOrtmann
 * - HJO: Checkpointversion festhalten
 * Revision 1.88  1997/11/13 08:47:21  HJOrtmann
 * - HJO: 3.06-07
 * Revision 1.87  1997/11/10 13:53:57  hjortmann
 * - HJO: Freigabetests 3.06-06c (fÅr 3.06-07)
 * Revision 1.86  1997/10/27 10:32:16  hjortmann
 * - HJO: Freigabe 3.06-06
 * Revision 1.85  1997/10/24 09:46:57  hjortmann
 * - HJO: VCOMM Unterst¸tzung, E1 GSM BugFix
 * Revision 1.84  1997/10/21 16:23:06  hjortmann
 * - HJO/MP: f¸r X.31 DeactReq bearbeiten
 * Revision 1.83  1997/10/17 15:39:06  hjortmann
 * - HJO/JS: T1 ohne SupplServices
 * Revision 1.82  1997/10/17 09:56:59  hjortmann
 * - HJO: Probleme bei B1 V1.4 und Nutzung OnChipSpeicher
 *        Optimierung raus; weitere Untersuchung notwendig !
 * Revision 1.81  1997/10/10 15:24:49  hjortmann
 * - HJO: f¸r B1/T1 B2_CurrentMaschine auf dem 'schnellen' RAM anlegen
 * Revision 1.80  1997/10/02 15:53:48  hjortmann
 * - HJO: 3.06-05b in den Test
 * Revision 1.79  1997/09/26 11:19:14  hjortmann
 * - HJO: 3.06-05 freigabe (V.42bis und X.25 fÅr passive Karten)
 * Revision 1.78  1997/08/29 14:52:04  HJOrtmann
 * - HJO: Freigabe 3.06-04
 * Revision 1.77  1997/07/24 10:41:31  HJOrtmann
 * - HJO: 3.06-03b mit korrigierter HSCX Ansteuerung (RME 32 Bytes)
 * Revision 1.76  1997/07/02 14:23:05  HJOrtmann
 * - HJO: 3.06-03a mit neuer HSCX Ansteuerung und neuem Fax/V110/...
 * Revision 1.75  1997/05/21 12:34:12  HJOrtmann
 * - HJO: Zulassung X.31
 * Revision 1.74  1997/05/07 09:27:28  DFRIEDEL
 * - Diego: VERSION fÅr !transputer auf "A1"
 * Revision 1.73  1997/04/30 13:26:54  HJORTMANN
 * - HJO: X.31 Zulassungstest
 * Revision 1.72  1997/04/22 12:47:23  HJORTMANN
 * - HJO: t1_led includen
 * Revision 1.71  1997/04/09 13:42:19  JSchieberlein.sw.avm
 * - JOSH: Funktion T1 D-CHannel Led entfernt
 * Revision 1.70  1997/04/02 10:59:28  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.69  1997/03/14 14:48:38  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.68  1997/03/12 14:33:54  HJORTMANN
 * - HJO: Freigabe mit Compression
 * Revision 1.67  1997/03/06 14:56:21  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.66  1997/03/03 11:17:18  HJORTMANN
 * - HJO: X.31 ermîglichen
 * Revision 1.65  1997/02/25 15:55:55  DFRIEDEL
 * - Diego: 3.05-03
 * Revision 1.64  1997/02/14 12:12:25  HJORTMANN
 * - HJO: fÅr Stocki (vergessen, die RevNr hochzuzÑhlen)
 * Revision 1.63  1997/02/14 11:55:00  HJORTMANN
 * - HJO: CallWaiting Feature f¸r Stocki patchbar (solange nicht ok)
 * Revision 1.62  1997/02/12 16:30:48  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.61  1997/02/06 11:23:22  HJORTMANN
 * - HJO: Freigabe 3.05-02
 * Revision 1.60  1997/01/30 14:59:55  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.59  1997/01/28 17:39:16  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefÅgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.58  1996/12/20 14:37:23  HJORTMANN
 * - HJO/JOSH: PatchValue Umrechnung korrigiert (nur passive Karten)
 * Revision 1.57  1996/12/20 11:19:09  HJORTMANN
 * - HJO: T.90 Fehler (NCCI Zustand) beseitigt
 * Revision 1.56  1996/12/19 10:34:46  HJORTMANN
 * - HJO: CHECK_SCHED eingebaut
 * Revision 1.55  1996/12/17 14:19:46  HJORTMANN
 * - HJO/AK: Datum/Uhrzeit fÅr Fax setzen
 * Revision 1.54  1996/12/16 14:45:09  HJORTMANN
 * - HJO: Freigabe 3.04-11
 * Revision 1.53  1996/12/12 16:02:31  HJORTMANN
 * - HJO: Freigabe 3.04-10
 * Revision 1.52  1996/12/04 14:13:20  HJORTMANN
 * - HJO: 3.04-09 Freigabe: Fax incomming sowie 8208 SetProtokoll Fehler
 * Revision 1.51  1996/11/22 13:23:27  HJORTMANN
 * - HJO: 3.04-08 fÅr Zulassung B1 freigeben
 * Revision 1.50  1996/11/14 14:01:12  HJORTMANN
 * - HJO: Compression z.Z. Åber externes #define (/D...)
 * Revision 1.49  1996/11/07 17:53:45  HJORTMANN
 * - HJO: Lieferung 3.04-06:
 *        - Festverbindungen mit D-Kanal
 *        - Fehler im CAPI Mapper beseitigt (CA_MAP_RELEASE)
 *        - Testausgaben raus
 * Revision 1.48  1996/11/01 13:02:03  HJORTMANN
 * - HJO: Lieferung Datev 3.04-06 (ohne AutoCompress)
 * Revision 1.47  1996/10/30 18:45:54  HJORTMANN
 * - HJO: AutoCompress aktiviert, GSM Support, T1 first step
 * Revision 1.46  1996/10/28 16:07:45  HJORTMANN
 * - HJO: ledblink raus, neue Versionnummer
 * Revision 1.45  1996/10/25 12:40:32  HJORTMANN
 * - HJO/JOSH: B1nie Libs konsistent mit passiven Karten
 * Revision 1.44  1996/10/18 16:02:17  HJORTMANN
 * - HJO/JOSH: CA_PRINTF ohne Enter/Leave Critical
 * Revision 1.43  1996/10/17 18:25:52  HJORTMANN
 * - HJO: Messages DL_(DE)AKT_REQ erhalten BChan als zusÑtzlichen Parameter
 * Revision 1.42  1996/10/15 18:01:04  HJORTMANN
 * - HJO/JOSH: T1 Leds vorbereiten
 * Revision 1.41  1996/10/07 13:39:05  HJORTMANN
 * - HJO: 3.04-2 ohne MEM_SubAllocs (B1/2 32-bit Ops)
 * Revision 1.40  1996/10/04 12:32:14  HJORTMANN
 * - HJO: 3.04-01 incl. neuen B1,Fax,DTMF Libs...
 * Revision 1.39  1996/10/04 10:57:02  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.38  1996/09/20 12:26:37  HJORTMANN
 * - HJO/PF: ledblink im DEBUG Stack 3L
 * Revision 1.37  1996/09/18 12:25:05  HJORTMANN
 * - HJO: CA_FREE auf par_free abbilden
 * Revision 1.36  1996/09/11 17:20:48  HJORTMANN
 * - HJO/Diego: Fehler bei passiven Karten/Strins als Patchparameter
 * Revision 1.35  1996/09/11 17:20:28  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.34  1996/09/09 15:58:41  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.33  1996/09/09 15:09:14  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.32  1996/09/09 10:48:38  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.31  1996/08/23 18:27:25  DFRIEDEL
 * - Diego: USA unterstÅtzt kein DSS1
 * Revision 1.30  1996/08/23 18:23:48  DFRIEDEL
 * - Diego: Protokoll-String in AbhÑngigkeit von *PROTOCOL
 * Revision 1.29  1996/08/20 11:24:51  HJORTMANN
 * - Diego: CPP->C als 3.04-00
 * Revision 1.28  1996/08/08 20:05:49  DFRIEDEL
 * - Diego: timer.h nur fÅr _transputer
 * Revision 1.27  1996/08/08 17:02:37  DFRIEDEL
 * - Diego: timer.h wg. inline
 * Revision 1.26  1996/08/07 17:49:40  DFRIEDEL
 * - Diego: memcpy nur fÅr _transputer
 * Revision 1.25  1996/08/07 11:21:39  DFRIEDEL
 * - Diego: memcpy selbst wg. B13.0 Absturz (?)
 * Revision 1.24  1996/08/01 09:59:24  DFRIEDEL
 * - Diego: 3.03-01
 * Revision 1.23  1996/07/29 11:45:10  DFRIEDEL
 * - Diego: CA_PRINTF nicht fÅr VxD-Umgebung definieren
 * Revision 1.22  1996/07/25 22:17:15  DFRIEDEL
 * - Diego: Integration USA, Patch-Values DN, SPID, DN2 und SPID2
 * Revision 1.21  1996/07/24 16:33:15  HJORTMANN
 * - HJO: Sytaxfehler 3L Compiler
 * Revision 1.20  1996/07/23 16:21:46  HJORTMANN
 * -HJO: Integration DOS Treiber (Arrays statt Speicher)
 * Revision 1.19  1996/07/23 11:31:16  HJORTMANN
 * - HJO: fÅr TARGET_16BIT Enter/LeaveCritical erst mal hier implementieren
 * Revision 1.18  1996/07/23 10:54:25  HJORTMANN
 * - HJO: :-(
 * Revision 1.17  1996/07/23 10:50:46  HJORTMANN
 * - HJO/Diego: CA_PRINTF nicht fÅr TARGET_16BIT
 * Revision 1.16  1996/07/23 10:09:37  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.15  1996/07/03 13:45:51  HJORTMANN
 * - HJO: Version 3.02 (mit V.42bis, ...)
 * Revision 1.14  1996/06/21 15:58:01  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.13  1996/06/20 14:05:13  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.12  1996/06/17 17:39:14  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.11  1996/06/10 10:26:46  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Fax-Timer gelîscht, kein FAX_Init mehr
 * Revision 1.10  1996/06/03 16:23:33  HJORTMANN
 * - HJO: Freigabe 3.02-01 ...
 * Revision 1.9  1996/05/28 11:05:25  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.9  1996/05/24 14:51:25  HJORTMANN
 * - HJO: Freigabe 3.01-09 /vorraussichtlich heute:-)
 * Revision 1.8  1996/05/14 11:46:59  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.7  1996/05/08 16:11:22  HJORTMANN
 * -HJO: FV2 erhÑlt de Werte 0, '0', '1' oder '2'
 * Revision 1.6  1996/05/08 12:31:02  DFRIEDEL
 * - Diego: Freigabe 3.01-09
 * Revision 1.5  1996/04/29 14:53:54  HJORTMANN
 * -HJO: AutoFrame Åber KonfigFile bei passiven Karten ermîglicht
 * Revision 1.4  1996/04/17 14:17:48  DFRIEDEL
 * - Diego: 3.01-08
 * Revision 1.3  1996/03/25 17:21:43  HJORTMANN
 * -HJO: Checkpoint fÅr Auslieferung 25.3.96
 * Revision 1.2  1996/03/14 14:15:03  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Aufruf der entsprechenden _fxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:42  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "utils/cm.h"
#include "utils/lower.h"
#include "capi20.h"
#include "cap20.h"
#include "queues.h"
#include "messages.h"
#include "ca_map.h"
#include "mytimer.h"
#if !defined(D2L) || defined(D2L_NT)
#include "b2.h"
#endif
#if defined(X25)
#include "x25.h"
#endif
#if !defined(NO_BCHANNEL)
#include "b3_mgt.h"
#endif
#include "d3_data.h"
#include "patch.h"
#include "map_adap.h"
#include "trace.h"
#include "mdebug.h"
#if defined(ALADIN4)
#include "hw_dummy.h"
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *   _REVISION = "[Protokollstack=3.11-07]";
#define                 REVISION  (&_REVISION[16])

static char *INTERNALVERSION="[CAPI2.0=$ProjectRevision: 1.299 $ $Date: 2006/10/16 17:09:32Z $]";
extern char *ADD_SERVICES;
static char  SERIEN_NR[9]  = { '1','0','0','0','0','0','1','a','\0'};
char *BuildVersionString(unsigned BaseAdr);
static void InitProtocols(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BYTE   *PROTOCOL[D_MAXCHANNEL];
int     D2_ON[D_MAXCHANNEL];
int     P2P[D_MAXCHANNEL];
#if defined(FRITZX) && defined(__linux__)
int     D2_TEI[D_MAXCHANNEL];
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
int     FV2[D_MAXCHANNEL];
int     U_LAW;

PCA_WakeupControl       pfCA_WakeupControl = NULL;
PCA_SchedulerControl    pfCA_SchedulerControl = NULL;
PCA_IndicateVersion     pfCA_IndicateVersion = NULL;


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined C_PLATFORM_64

#define CmC_CapiMalloc       1000
#define CmC_X25Malloc        7000  /* 4 log. Machinen pro BChan bei 2 Bchan */
#define CmC_X75Malloc        5000  /* 3 Bchan-Strukts */

#else /* ! C_PLATFORM_64 */

#define CmC_CapiMalloc       2000
#define CmC_X25Malloc        14000  /* 4 log. Machinen pro BChan bei 2 Bchan */
#define CmC_X75Malloc        10000  /* 3 Bchan-Strukts */

#endif /* ! C_PLATFORM_64 */


#if defined(MOBILE)
#define CmC_MobileMalloc     (2 * 72 * 50)
#else
#define CmC_MobileMalloc     0
#endif
#if defined(PPPoEther)
# define CmC_PPPoEMalloc    (16 * 2048)
#else
# define CmC_PPPoEMalloc    0
#endif

#if defined (NT_D_CHANNEL)
# define CmC_MallocNT			40000
#else
# define CmC_MallocNT			0
#endif
#if !defined (DYN_MEM)
#   define CmC_V110             2000
#   if defined (CAPI20_ONLY)
#   define CmC_MapperMalloc    0
#   else
#   define CmC_MapperMalloc    12000
#   endif
#   define CmC_MallocS0         D_MAXCHANNEL * (CmC_X75Malloc + CmC_X25Malloc + CmC_CapiMalloc + CmC_V110 + CmC_MapperMalloc + CmC_MobileMalloc + CmC_PPPoEMalloc + CmC_MallocNT)
#else
#   define CmC_MallocS0         D_MAXCHANNEL * (CmC_X75Malloc + CmC_X25Malloc + CmC_CapiMalloc + CmC_MobileMalloc + CmC_PPPoEMalloc + CmC_MallocNT)
#endif

#if defined(T1)
# define CmC_Malloc           (CmC_MallocS0 * 15)
#else
# define CmC_Malloc           (CmC_MallocS0)
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C4)
static char     *VERSION = "C4";
#elif defined (T1_T)
static char     *VERSION = "T1";
#elif defined (_transputer)
static char     *VERSION = "B1";
#elif defined(FRITZX)
static char *VERSION = "FX";
#else
static char *VERSION = "A1";
#endif


/*---------------------------------------------------------------------------*\
 * CM_Start(), CM_Init(), CM_Exit() und andere runtimespezifischen Funktionen
 * werden getrennt gehalten
\*---------------------------------------------------------------------------*/
#if defined (C_PASSIV)
#include "cm_p.c"
#else
#include "cm_a.c"
#endif


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned __far CAPI_PUT_CMSG(_cmsg __far *cmsg) {
    CA_MAP_PUT_CMSG(cmsg);
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CM_BufSize(void) {
    return sizeof(_cap20_appl);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void InitProtocols() {
    unsigned int Controller;

    SetupPatchValues (CA_PARAMS ());
    for(Controller = 0 ; Controller < D_MAXCHANNEL ; Controller++) {
        PROTOCOL[Controller]        = (unsigned char *)GET_PATCH_VALUE(Controller, PATCH_PROTOCOL_INDEX);
        FV2[Controller]             = *GET_PATCH_VALUE(Controller, PATCH_FV2_INDEX);
        if (FV2[Controller]) {
            FV2[Controller]        -= '0';
            P2P[Controller]         = TRUE;
        } else {
            P2P[Controller]         = *GET_PATCH_VALUE(Controller, PATCH_P2P_INDEX);
        }
        D2_ON[Controller]           = (*PROTOCOL[Controller] == NI1Protocol) ||
                                      (*PROTOCOL[Controller] == ESSProtocol) ||
                                      P2P[Controller];

#if defined(FRITZX) && defined(__linux__)
        D2_TEI[Controller]          = -1;
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
    }
    U_LAW = (int)*GET_PATCH_VALUE(0, PATCH_ULAW_INDEX);
    if (U_LAW == 0)
        /* default: ¸ber Protokoll einstellen */
        U_LAW  = ((*PROTOCOL[0] == NI1Protocol) || (*PROTOCOL[0] == ESSProtocol));
    else
        /* fest extern gepatched: 1 == nein, 2 == ja :-) */
        U_LAW--;

#   if defined(_transputer) && defined(FAX)
#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   endif
    PATCH_FAXPOLL2[10] = *GET_PATCH_VALUE(0, PATCH_FAXPOLL2_INDEX);
#   endif /* if defined(_transputer) && defined(FAX) */

#   if defined (FRITZX) || defined(M3)
#   if ((D_MAXCHANNEL > 1) && defined(M3))
#   error not yet implemented
#   endif
#if defined(K1197) && (K1197 == 1)
    D2_ON[0] = FALSE;   /* erwartet aktives Abbauen von D2 nach 15 s, siehe TC16001 */
#else
    D2_ON[0] = TRUE;    /*--- nur ein Controller ---*/
#endif
#   endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE * strcat_p (void *_dest, void *src, size_t Len) {
    BYTE *dest = (BYTE *)_dest;
    *dest++ = (BYTE) Len;
    if (Len) memcpy (dest, src, Len);
    return dest+Len;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * BuildVersionString(unsigned BaseAdr) {
    static BYTE VERSION_STRING[D_MAXCHANNEL][256];
    BYTE         *p;
    BYTE         *pdata;
    char          Revision[10];
    size_t		  RevisionLength;
    int                       Interface;

    strcpy(Revision, REVISION);
    RevisionLength = strlen(Revision);
    Revision[RevisionLength - 1] = '\0';
    /*--- RevisionLength == Laenge inclusive NULL-Byte am Ende ---*/

    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {

        p = strcat_p (&VERSION_STRING[Interface][1], Revision, RevisionLength);
        p = strcat_p (p, VERSION, strlen(VERSION)+1);
        pdata = GetEEPROMData(BaseAdr > D_MAXCHANNEL ? BaseAdr : (unsigned)Interface, (BYTE *)SERIEN_NR);
        p = strcat_p (p, pdata, 2 + pdata[1]);
        p = strcat_p (p, SERIEN_NR, strlen(SERIEN_NR)+1);
        p = strcat_p (p, ADD_SERVICES, strlen(ADD_SERVICES)+1);


#       if defined (TR6)
        p = strcat_p (p,     "1TR6  ", 7);
#       elif defined(MOBILE)
        p = strcat_p (p,     "GSM   ", 7);
#       elif defined (USA)
        switch (*PROTOCOL[Interface]) {
        case NI1Protocol:
            p = strcat_p (p, "NI1   ", 7);
            break;
        case ESSProtocol:
            p = strcat_p (p, "5ESS  ", 7);
            break;
        default:
            p = strcat_p (p, "????  ", 7);
            PROTOCOL[Interface] = (BYTE *) "0";
            break;
        }
#       else
#		if defined(SIP_D_CHANNEL) 
		if (Interface == SIP_D_CHANNEL) {
            p = strcat_p (p, "SIP   ", 7);
		} else
#		endif
#		if defined(POTS_D_CHANNEL) 
		if (Interface == POTS_D_CHANNEL) {
            p = strcat_p (p, "POTS  ", 7);
		} else
#		endif
#		if defined(NT_D_CHANNEL) 
		if ((Interface >= NT_D_CHANNEL) && (Interface <= NT_D_CHANNEL_MAX)) {
            p = strcat_p (p, "DSS1_N", 7);
		} else
#		endif
        switch (*PROTOCOL[Interface]) {
        case DSS1Protocol:
            p = strcat_p (p, "DSS1  ", 7);
            break;
        default:
            p = strcat_p (p, "????  ", 7);
            PROTOCOL[Interface] = (BYTE *) "0";
            break;
        }
#       endif

        p = strcat_p (p, CAPI_GetProfile(Interface), 64);
        p = strcat_p (p, "\x02", 1);

        VERSION_STRING[Interface][0] = (BYTE)(p - &VERSION_STRING[Interface][1]);
#if defined(AMA_OS)
        CA_IndicateVersion((char *) VERSION_STRING[Interface]);
#else
        if (pfCA_IndicateVersion) {
            (*pfCA_IndicateVersion)((char *) VERSION_STRING[Interface]);
        }
#endif
    }
    return (char *)VERSION_STRING[0];
}


