/****************************************************************************
 * AnalogModul                                                              * 
 * $Id: analogab.c 1.176 2007/02/23 08:57:00Z strevisany Exp $

 * $Log: analogab.c $
 * Revision 1.176  2007/02/23 08:57:00Z  strevisany
 * - Busyerkennung für Östereich und Spanien
 * - Klingelpause für D auf 7s wegenblöder Vst's
 * Revision 1.175  2006/08/17 13:24:26Z  strevisany
 * - 2. CLIP-Test erst 200ms nach letztem Ringpuls starten
 * Revision 1.174  2006/08/17 13:18:33Z  strevisany
 * - Workaround fuer POLREV-Vst.'s gegen zu zeitiges RINGOFF
 * Revision 1.173  2006/07/28 11:09:25Z  strevisany
 * - max Routing Slots auf 12 bei normalen Anlagen ab VAG2 und auf 24 fuer Profivoip
 * Revision 1.172  2006/07/27 07:12:43Z  strevisany
 * Revision 1.171  2006/07/27 06:10:26Z  strevisany
 * Revision 1.170  2006/07/21 16:16:47Z  strevisany
 * - Ungewollte Klingeln/Nichtmehrklingeln meldinggen nicht mehr senden
 * Revision 1.169  2006/07/19 10:52:45Z  strevisany
 * Revision 1.168  2006/07/19 07:34:49Z  strevisany
 * Revision 1.167  2006/06/30 08:02:31Z  strevisany
 * - POTS-DTMF 80ms und 90ms Pause, damit die Spec auch bei VAG3+x eingehalten wird
 * Revision 1.166  2006/06/21 13:01:38Z  strevisany
 * Revision 1.165  2006/06/21 12:58:45Z  strevisany
 * Revision 1.164  2006/06/20 15:30:07Z  strevisany
 * Revision 1.163  2006/06/20 14:52:38Z  strevisany
 * - CLIP-OFFHOOK-Erkennung bei POTS
 * Revision 1.162  2006/06/15 12:25:43Z  strevisany
 * Revision 1.161  2006/06/15 10:05:12Z  strevisany
 * Revision 1.160  2006/06/14 07:54:35Z  strevisany
 * Revision 1.159  2006/06/06 14:56:56Z  strevisany
 * - einzelne Polarity-Reversals besser filtern (Stecken/Ziehen des POTS)
 * - Nach externem POTS-Flash normale Progresstonprüfung (Vorbereitung für Hold/Retrieve)
 * - CLIP-Onhook-Erkennung nach jedem Ringburst
 * Revision 1.158  2006/05/31 10:04:33Z  strevisany
 * Revision 1.157  2006/04/21 09:32:30Z  strevisany
 * - Schweitzer SMSC und deutsche SMSC's mit zusätzlicher 0 hinzugefügt
 * Revision 1.156  2006/04/19 06:30:39Z  strevisany
 * Revision 1.155  2006/03/20 09:58:16Z  strevisany
 * - Sourceabgleich
 * - Keine NoLine-Erkennung im Connect-Zustand mehr
 * Revision 1.154  2006/02/06 14:01:38Z  strevisany
 * Revision 1.153  2006/02/06 12:43:56Z  strevisany
 * Revision 1.152  2006/02/06 12:40:27Z  strevisany
 * - SMSC-Erkennung fuer POTS (senden von SMS vom ISDN-Telefon sollte gehen)
 * Revision 1.151  2005/12/13 15:15:34Z  strevisany
 * - DK-POTS Klingelpause auf 10s erhoeht
 * Revision 1.150  2005/11/16 09:34:57Z  strevisany
 * - T--Com langer Flash 200ms (*102#)
 * Revision 1.149  2005/10/18 14:43:09Z  strevisany
 * - Internen Waehlzeichen ausser fuer Spanien 300/300/300/2000
 * Revision 1.148  2005/09/01 11:49:10Z  strevisany
 * - Auch nach NOLINE 100 ms POLREV/Ring ignorieren
 * Revision 1.147  2005/08/24 12:04:43Z  strevisany
 * Revision 1.146  2005/08/24 11:49:36Z  strevisany
 * - Unötige Verzögerung bei POTS-Incomming ohne CLIP behoben
 * Revision 1.145  2005/08/23 15:18:35Z  strevisany
 * Revision 1.144  2005/07/22 13:10:08Z  strevisany
 * - Antirausch NLP optimiert; bei deaktiviertem NLP (#614*1*#91**) keine 6dB Dämpfung mehr
 * Revision 1.143  2005/07/15 12:30:12Z  strevisany
 * - Antirausch NLP schwingen entfernt
 * Revision 1.142  2005/07/15 09:39:30Z  strevisany
 * - POTS-Noise-Trace fue 40ms
 * Revision 1.141  2005/07/14 13:07:31Z  strevisany
 * - NLP fuer POTS und erste x050 HW
 * Revision 1.140  2005/07/06 15:48:32Z  strevisany
 * Revision 1.139  2005/07/06 11:51:14Z  strevisany
 * Revision 1.138  2005/07/06 10:59:57Z  strevisany
 * - CLIP-Erkennung für Microvoip
 * Revision 1.137  2005/07/01 09:41:53Z  strevisany
 * Revision 1.136  2005/07/01 09:27:47Z  strevisany
 * - POTS Antirauschhack mit #614*1*#91** von Telefon an analoger NS aktivierbar
 *   #614*0*#91** zum deaktivieren
 * Revision 1.135  2005/06/28 13:02:38Z  strevisany
 * - Klingelpause bei POTS auf max. 6s, da Tlekom 5,5s in Spec.
 * Revision 1.134  2005/06/27 17:06:38Z  strevisany
 * Revision 1.133  2005/06/27 15:53:49Z  strevisany
 * - POTS-Trace eingebaut
 * Revision 1.132  2005/06/15 13:59:53Z  strevisany
 * - Callthru Bugfix '#' wird nicht 'geechot'
 * Revision 1.131  2005/06/13 08:35:46Z  strevisany
 * Revision 1.130  2005/05/25 08:42:09Z  strevisany
 * Revision 1.129  2005/05/23 12:32:44Z  strevisany
 * - x050 CLIP-Problem an Anschlüssen mit Polarity-Reversal behoben
 * Revision 1.128  2005/05/18 13:41:08Z  strevisany
 * Revision 1.127  2005/05/10 07:55:30Z  strevisany
 * - POTS OnHook nicht mehr bestaetigen, wenn schon OnHook
 * Revision 1.126  2005/05/09 09:28:02Z  strevisany
 * - Bugfix Busyton bei NT
 * Revision 1.125  2005/05/04 15:49:53Z  strevisany
 * - POTS-Flash richtig
 * Revision 1.124  2005/05/04 05:56:46Z  strevisany
 * Revision 1.123  2005/04/28 08:42:39Z  strevisany
 * Revision 1.122  2005/04/27 13:40:41Z  strevisany
 * - POTS-Flash implementiert
 * Revision 1.121  2005/03/24 16:12:07Z  strevisany
 * Revision 1.120  2005/03/24 10:53:21Z  strevisany
 * - Leveldetect bei POTS und UBIK2 per IPAC-B-Kanal-Kontroller
 * Revision 1.119  2005/03/23 20:06:19Z  strevisany
 * Revision 1.118  2005/03/22 16:58:15Z  strevisany
 * Revision 1.117  2005/03/19 20:24:57Z  strevisany
 * - Routingslots für Ubik2 dazu
 * Revision 1.116  2005/03/17 17:07:32Z  strevisany
 * Revision 1.115  2005/03/17 17:02:41Z  strevisany
 * Revision 1.114  2005/03/17 12:43:48Z  strevisany
 * Revision 1.113  2005/03/16 11:22:53Z  strevisany
 * Revision 1.112  2005/03/15 11:39:05Z  strevisany
 * Revision 1.111  2005/03/14 13:50:44Z  strevisany
 * Revision 1.110  2005/03/14 12:49:26Z  strevisany
 * Revision 1.109  2005/03/08 09:28:30Z  strevisany
 * - Internes Klingeln 400/300/400/4000
 * Revision 1.108  2005/03/01 11:09:33Z  strevisany
 * Revision 1.107  2005/02/28 17:49:30Z  ugillieron
 * Revision 1.106  2005/02/25 12:03:41Z  strevisany
 * Revision 1.105  2005/02/24 19:09:46Z  strevisany
 * - Analog_ab_Ind _Handler verschoben
 * Revision 1.104  2005/02/24 13:47:22Z  strevisany
 * Revision 1.103  2005/01/31 16:55:06Z  strevisany
 * Revision 1.102  2005/01/28 16:08:47Z  strevisany
 * - DT_AS-Tone nur noch per Codec_SetDTMF_TGS-Funktion anschalten
 * Revision 1.101  2005/01/28 14:34:42Z  broesicke
 * NL: DTMF CLIP
 * Revision 1.100  2005/01/28 12:07:32Z  strevisany
 * - Linux: R-Taste bei gleichzeitigem ISDN-E1-Aufbau ignorieren
 * Revision 1.99  2005/01/27 08:51:52Z  strevisany
 * Revision 1.98  2005/01/14 12:38:51Z  strevisany
 * Revision 1.97  2004/12/17 14:24:05Z  strevisany
 * - 'Mithören' bei AnlagenECT aus
 * Revision 1.96  2004/10/20 13:11:21Z  strevisany
 * Revision 1.95  2004/10/20 12:38:11Z  broesicke
 * Revision 1.94  2004/09/13 12:03:24Z  strevisany
 * - RingTrip bei V23Clip verhindern
 * Revision 1.93  2004/09/13 08:54:36Z  strevisany
 * Revision 1.92  2004/09/10 20:11:21Z  strevisany
 * - CLIP-Power-WA fuer Diskrete SLIC's nur bei ARM und Duslic
 * - POTS Klingel WA gegen Gleichtaktstörungen
 * Revision 1.91  2004/09/08 08:52:27Z  broesicke
 * Revision 1.90  2004/08/25 17:38:00Z  strevisany
 * - WA für diskrete SLIC's nicht stabile VBATH und CLIP bei Eumex 2220
 * Revision 1.89  2004/08/12 09:47:38Z  strevisany
 * - Clip Offhook und GB AlertTone schon einige ms früher mal kurz an, sonst gehts mit DuSlic irgend wie nicht sicher
 * Revision 1.88  2004/08/06 14:20:40Z  strevisany
 * - 1. Klingeln bei nicht CLIP ca. 1s
 * - CLIP-Offhook DT_AS jetzt nicht mehr unterbrochen
 * Revision 1.87  2004/08/05 07:00:52Z  strevisany
 * Revision 1.85  2004/07/22 14:32:03Z  strevisany
 * - Ungarn Klingeln 1250/3800ms implementiert
 * Revision 1.84  2004/07/07 09:38:09Z  ugillieron
 * Revision 1.83  2004/07/06 10:03:37Z  strevisany
 * Revision 1.82  2004/07/05 11:07:34Z  ugillieron
 * Revision 1.81  2004/06/25 13:12:46Z  broesicke
 * Revision 1.79  2004/06/09 10:32:21Z  broesicke
 * Revision 1.78  2004/06/09 08:06:39Z  broesicke
 * Revision 1.77  2004/05/12 08:47:35Z  strevisany
 * Revision 1.76  2004/05/04 15:20:38Z  strevisany
 * - bei Ringtrip gleich in Active mode, zum Stromsparen
 * Revision 1.75  2004/03/31 14:36:28Z  strevisany
 * Revision 1.74  2004/03/11 15:14:52Z  strevisany
 * Revision 1.73  2004/03/02 09:44:42Z  strevisany
 * Revision 1.72  2004/02/26 10:59:14Z  strevisany
 * Revision 1.71  2004/02/13 15:35:51Z  ugillieron
 * Time & Date fuer Bluetooth durchschleifen
 * Revision 1.70  2004/02/10 16:04:14Z  strevisany
 * Revision 1.69  2004/02/10 14:51:06Z  strevisany
 * Revision 1.68  2004/02/09 16:29:30Z  mpommerenke
 * Revision 1.67  2003/12/01 13:48:35Z  strevisany
 * - Flash/IWF fuer 500ms nach abheben untergrücken
 * Revision 1.66  2003/11/20 11:01:57Z  strevisany
 * Revision 1.65  2003/11/05 09:41:18Z  strevisany
 * Revision 1.64  2003/11/03 08:21:07Z  strevisany
 * Revision 1.63  2003/10/27 10:23:50Z  strevisany
 * Revision 1.62  2003/06/30 12:47:08Z  strevisany
 * - CLIP Offhook nacht ETS 300659-2 implementiert
 * Revision 1.61  2003/06/11 11:10:13Z  strevisany
 * Revision 1.60  2003/05/08 16:20:45Z  strevisany
 * Revision 1.59  2003/05/05 07:27:58Z  strevisany
 * Revision 1.58  2003/04/28 13:51:01Z  strevisany
 * - OHT CLIP jetzt mit SLIC_POWERDOWN_MODE
 * Revision 1.57  2003/04/16 15:08:55Z  strevisany
 * Revision 1.56  2003/04/01 11:50:36Z  strevisany
 * - V23 Clip 'CLIR involved' statt 'unavailable'
 * Revision 1.55  2003/04/01 09:07:54Z  strevisany
 * Revision 1.54  2003/03/24 13:00:29Z  strevisany
 * Revision 1.53  2003/03/07 12:40:47Z  strevisany
 * Revision 1.52  2003/03/06 16:38:31Z  ugillieron
 * Revision 1.51  2003/02/26 14:41:00Z  strevisany
 * Revision 1.50  2002/12/09 11:14:30Z  strevisany
 * Revision 1.49  2002/11/28 16:07:17Z  strevisany
 * - V23 jetzt auch für ARM, da DuSlic da muell macht
 * Revision 1.48  2002/11/26 16:27:39Z  strevisany
 * Revision 1.47  2002/11/26 16:00:10Z  strevisany
 * - V23 jetzt auch bei DuSlic von 'Hand' (noch nicht für ARM)
 * Revision 1.46  2002/11/26 11:54:33Z  strevisany
 * Revision 1.45  2002/11/26 11:45:15Z  strevisany
 * Revision 1.44  2002/11/25 08:32:10Z  strevisany
 * Revision 1.43  2002/11/15 12:18:29Z  strevisany
 * Revision 1.42  2002/11/14 14:56:44Z  strevisany
 * Revision 1.41  2002/11/14 14:06:20Z  strevisany
 * - MOH dazu
 * Revision 1.40  2002/11/06 12:45:23Z  strevisany
 * Revision 1.39  2002/11/05 16:51:40Z  strevisany
 * Revision 1.38  2002/11/04 14:02:23Z  strevisany
 * Revision 1.37  2002/11/04 14:00:14Z  strevisany
 * Revision 1.36  2002/10/30 12:51:47Z  strevisany
 * Revision 1.35  2002/10/28 13:37:59Z  strevisany
 * Revision 1.34  2002/10/25 13:45:56Z  strevisany
 * Revision 1.33  2002/10/22 10:38:34Z  strevisany
 * Revision 1.32  2002/10/21 14:11:39Z  strevisany
 * Revision 1.31  2002/10/21 11:17:48Z  strevisany
 * Revision 1.30  2002/10/21 11:12:59Z  strevisany
 * Revision 1.29  2002/04/23 11:34:14Z  strevisany
 * - Oestereich Klingeln 1s:5s
 * Revision 1.28  2002/02/27 10:01:15Z  strevisany
 * - Spanien Impulswahl max. 70ms
 * Revision 1.27  2002/02/04 11:24:41Z  strevisany
 * - Klingeln geht auch wieder bei deaktiviertem DTMF-CLIP
 * Revision 1.26  2001/10/25 12:14:33Z  strevisany
 * Revision 1.25  2001/10/04 15:51:17Z  strevisany
 * Revision 1.24  2001/09/25 10:18:11Z  strevisany
 * Revision 1.23  2001/09/18 16:24:30Z  strevisany
 * - NL Charge nun mit Polrev bis disconnect
 * Revision 1.22  2001/09/07 10:25:45Z  Strevisany
 * - Namensaenderung fuer a/b-Funktionen wegen Doppelten Auftreten bei  Aladin3
 * Revision 1.21  2001/08/15 11:42:33Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.20  2001/01/22 09:51:38Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.19  2001/01/04 13:47:27Z  Strevisany
 * Gebuehrenimpulse: 16kHz Impulse bei DUSLIC und nicht NL / Polrev bei NL
 * Revision 1.17  2000/11/27 09:36:39Z  Strevisany
 * - CLIP (DTMF) gar nicht mehr senden, wenn deaktiviert
 * Revision 1.14  2000/11/07 13:44:16Z  Strevisany
 * DUSLIC Unterstützung
 * Revision 1.11  2000/08/22 13:36:33Z  Strevisany
 * Auf fehlenden Codec vorbereitet
 * Revision 1.8.1.3  2000/06/06 15:51:06Z  Strevisany
 * V23 Clip fuer NL deaktiviert, wegen Ringingsequence
 * Revision 1.8.1.2  2000/06/05 15:00:37Z  Strevisany
 * Klingleln für Webvox 1/4/1/4/1...
 * DTMF-CLIP mit -6dB
 * Revision 1.7  2000/03/02 13:31:44Z  Strevisany
 * CLIP fuer GB und Time fuer alle V23-Versionen
 * Revision 1.3  1999/10/06 07:47:56Z  Strevisany
 * V23Clip bei Land NL korrigiert
 * Revision 1.2  1999/10/04 10:23:52Z  Strevisany
 * Landeseinstellungen programmierbar
 * Revision 1.29  1999/06/28 10:41:39Z  Strevisany
 * Aenderungen für Aladin1
 * Revision 1.26  1999/06/01 13:09:49  Strevisany
 * 1,2 s Klingeln fuer Spanien
 * Revision 1.25  1999/05/07 15:47:54  Strevisany
 * Spanien Polrev vor 1. Klingeln wieder raus
 * Revision 1.24  1999/03/26 13:09:13  ooseven
 * Abschalten des B-Kanals beim Waehlen entfernt
 * Revision 1.23  1999/03/18 14:48:16  ooseven
 * Polarity change 200 ms vor Klingel beginn bei POLREV_Communication
 * Revision 1.22  1999/03/15 12:12:31  ooseven
 * Aenderung für PTT CLIP alte Version Umschalten auf -24V nach 240ms
 * Revision 1.20  1999/01/28 11:49:13  ooseven
 * Polrev jetzt auch bei Intern und Standby bei Ringoff
 * Revision 1.19  1999/01/27 15:57:02  ooseven
 * Spanien Clip und Polrev dazu
 * Revision 1.16  1999/01/10 17:46:59  ooseven
 * Fehler bei DTMF-Clip durch TDK behoben
 * Revision 1.15  1999/01/08 14:41:57  ooseven
 * Fehler bei Ringfaktor 32 (endlosklingeln) behoben
 * Revision 1.13  1998/11/24 15:59:01  ooseven
 * CLIP nochmal verbessert (Klingelzeiten)
 * Revision 1.12  1998/11/09 09:54:03  ooseven
 * Clip V23 -6dB
 * Revision 1.11  1998/11/06 17:10:05  ooseven
 * CLIP V23 jetzt besser
 * Revision 1.7  1998/09/01 12:38:21  ooseven
 * PTT Aenderungen CLIP UB=24V
 * Revision 1.5  1998/07/23 09:47:34  ooseven
 * defines geaendert
 * Revision 1.4  1998/07/22 14:02:41  ooseven
 * _80188_ def's entfernt
 * Revision 1.3  1998/07/13 12:00:35  ooseven
 * Init Fehler bei abhehobenen Hoerer behoben
 * Revision 1.2  1998/06/11 15:11:03  ooseven
 * Versions ID's eingefuehrt
 ****************************************************************************/
#if defined(_M_I86)
#pragma warning(disable:4001)
#endif /*--- #if defined(_M_I86) ---*/

#include "ab_cpu.h"
#include "ssi_io.h"

#include "capidef.h"
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
#include "analogab.h"
#include "sicofiio.h"
#include "v23pcm.h"
#define NO_PEB3265_STRUCT
#if defined(_USE_UBIK2_AB_)
#include "ubik2.h"
#include "ab_ubik2.h"
#elif defined(_USE_FPGA_)
#include "debug.h"
#include "ab_fpga.h"
#include "clip_rx.h"
#elif defined(_USE_DELIC_)
#include "debug.h"
#include "ab_debug.h"
#include "ab_delic.h"
#else
#include "peb3265.h"
#endif
#include "ab_timer.h"
#if defined(_USE_POTS_)
#include "pots.h"
#endif /*--- #if defined(_USE_POTS_) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(_M_I86)
  #define _enable() 
  #define _disable() 
#endif /*--- #if !defined(_M_I86) ---*/

/*==========================================================================*/
#if (defined(DEBUG) || !defined(NDEBUG)) && !defined(NO_ANALOG_DEBUG)
    /*--- #define DebugPrintf ubik2_DebugPrintf ---*/ 
    #define DebugANALOG(a)  DebugPrintf a
	#define InfoANALOG(a) DebugPrintf a 

#else
    /*--- #define DebugANALOG(a)  DebugPrintf a ---*/
	/*--- #define InfoANALOG(a) DebugPrintf a ---*/
    #define DebugANALOG(a)
	#define InfoANALOG(a)
#endif
#if defined(__linux__) || defined(AR7_FON2)
	extern int sprintf( char *, const char *, ... );
	static char tmp_trc_buffer[128];
#if defined(__linux__)
static inline void TraceANALOG(char *string, unsigned int param1, unsigned int param2) {
	/*--- #define TraceANALOG(a,b,c) SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, sprintf(tmp_trc_buffer, a,b,c)) ---*/
	SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, sprintf(tmp_trc_buffer, string, param1, param2));
}
#else /*--- #if defined(__linux__) ---*/
	#define TraceANALOG(a,b,c) {sprintf(tmp_trc_buffer, a,b,c); SendDTraceMessage(0x81,(unsigned char*)tmp_trc_buffer, strlen(tmp_trc_buffer));}
#endif /*--- #else ---*/ /*--- #if defined(__linux__) ---*/
#else
	#define TraceANALOG(a,b,c) 
#endif
/*==========================================================================*/

/*=========================Konstanten=======================================*/

#define R_OffDigits 2      /* die ersten x Wahlziffern wird RX abgeschalten */
#define RINGCOUNTMASK 0xe0
#define RINGINTERN    0x00
#define RINGEXTERN    0x20

/*===========================Exporte========================================*/
static signed char SlotTon_Analog[maxSlots];
signed char StateSL_Analog[maxSlots];
static signed char FLASH_Analog[maxSlots];
static signed char DigitP_Analog[maxSlots];
static signed char DigitT_Analog[maxSlots];
signed char RingFaktor_Analog[maxSlots];

/*==========================================================================*/
/*==========================================================================*/
#if defined(__linux__) || defined(AR7_FON2)
static unsigned char _Country;
unsigned char *CountryAddrPtr = &_Country;
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

/*===========================Importe========================================*/
/*==========================================================================*/
#if defined(_M_I86)
#pragma message("")
#endif /*--- #if defined(_M_I86) ---*/
    #define INSTALLED_CODEC_NO 0
#if defined(_USE_SICOFI_uC_)
    #define INSTALLED_CODEC_SICOFI 1
#if defined(_M_I86)
    #pragma message("Use of SICOFI uC PEB2466")
#endif /*--- #if defined(_M_I86) ---*/
#endif /*#if defined(_USE_SICOFI_uC_)*/
#if defined(_USE_DUSLIC_)
#if defined(_M_I86)
    #pragma message("Use of DUSLIC_E PEB3265/PEB4265")
#endif /*--- #if defined(_M_I86) ---*/
    #define INSTALLED_CODEC_DUSLIC_E 2
    #define INSTALLED_CODEC_XSC_ONLY 3
#endif /*--- #if defined(_USE_DUSLIC_) ---*/
#if defined(_USE_UBIK2_AB_)
#if defined(_M_I86)
    #pragma message("Use of UBIK2 codecs")
#endif /*--- #if defined(_M_I86) ---*/
    #define INSTALLED_CODEC_UBIK2 4
#endif /*--- #if defined(_USE_DUSLIC_) ---*/
#if defined(_USE_FPGA_)
    #define INSTALLED_CODEC_FPGA 5
#endif
#if defined(_USE_DELIC_)
    #define INSTALLED_CODEC_DELIC 6
#endif
#if defined(_V23CLIP_) || defined(BT_ACCESS)
    #define V23_CLIP_NO           0
    #define V23_CLIP_ETS_611      1   /* D A default */
    #define V23_CLIP_ETS_612b     2   /* E */
    #define V23_CLIP_ETS_612c     3   /* GB */
    #define V23_CLIP_ETS_OFFHOOK  4   /* Offhook CLIP */

#if defined(_M_I86)
    #pragma message("V23 Clip ETS 300659-1 6.1.2b (E)")
    #pragma message("V23 Clip ETS 300659-1 6.1.2c (GB)")
    #pragma message("V23 Clip ETS 300659-1 6.1.1 (D)")
    #pragma message("V23 Clip ETS 300659-2 6.1")
#endif /*--- #if defined(_M_I86) ---*/
#endif /*#ifdef _V23CLIP_*/
#if defined( _DTMF_CLIP_ )
#if defined(_M_I86)
    #pragma message("DTMF Clip (DK)")
    #pragma message("DTMF Clip (NL)")
#endif /*--- #if defined(_M_I86) ---*/
#endif /*#if defined( _DTMF_CLIP_ )*/
#if defined(_M_I86)
    #pragma message("Polarity Change if connected for ESPAN")
#endif /*--- #if defined(_M_I86) ---*/
#if defined (PTT_NL_RELAIS)
#if defined(_M_I86)
    #pragma message("PTT_NL_RELAIS will be controlled")
#endif /*--- #if defined(_M_I86) ---*/
#endif /*#if defined (PTT_NL_RELAIS)*/
#if defined(_M_I86)
#pragma message("")
#endif /*--- #if defined(_M_I86) ---*/

/*==================Lokale Variablen und Funktionen=========================*/

static unsigned int LEDBit[maxSlots];
#if defined( _PC_V24_DATA_ )
    static BYTE  StatusLEDBit[2];
#endif /*_PC_V24_DATA_*/

static BYTE BesetztCount[maxSlots];
static BYTE TonCount[maxSlots];
static BYTE RingCount[maxSlots];
static BYTE RingCycleCount[maxSlots];
static signed char RingTrip[maxSlots];
static signed char RingerSlot;
static signed char IWF_RXOff[maxSlots];
static BYTE HOOK_State;

static unsigned int TimerSL[maxSlots];
static unsigned int TimerFLASH[maxSlots];
static unsigned int TimerRing[maxSlots];
static unsigned int ChargeTimer[maxSlots];
static unsigned int ChargeSum[maxSlots];
static unsigned int Off2OnHookmin[maxSlots];

#if defined(_DTMF_CLIP_) || defined(_V23CLIP_) || defined(BT_ACCESS)
    static signed char CLIPNumber[maxSlots][32];
#endif /*defined(_DTMF_CLIP_) || defined(_V23CLIP_) || defined(BT_ACCESS)*/
#if defined(_V23CLIP_) || defined(BT_ACCESS)
	static int V23CLIPState[maxSlots];
	static signed char V23CLIPTime[maxSlots][13];
	static signed char V23CLIPName[maxSlots][33];
#endif /*defined(_V23CLIP_) || defined(BT_ACCESS)*/
#if defined(_DTMF_CLIP_)
	static int CLIPIndex[maxSlots];
	static int CLIPState[maxSlots];
#endif /*defined(_DTMF_CLIP_)*/

static BYTE InitAB_TRUE;
static unsigned int Timer;
/*==========================================================================*/
#define MAX_DIAL_BUFFER 32
#if defined(_USE_POTS_)
#define supportedmaxPotsSlots 1
static unsigned int MaxPotsSlot = 0; 
#if defined(AR7_FON2)
static unsigned POTS_FRX[supportedmaxPotsSlots]; 
static unsigned POTS_CauseSlot[supportedmaxPotsSlots]; 
static char *POTS_NumberSlot[supportedmaxPotsSlots]; 
#endif /*--- #if defined(AR7_FON2) ---*/
#if defined(AR7_FON2) || defined(_USE_FPGA_)
static int POTS_ToneDetect[supportedmaxPotsSlots];
#endif /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
static unsigned int POTS_NoLine[supportedmaxPotsSlots];
static unsigned int POTS_LastRingPuls[supportedmaxPotsSlots];
static unsigned int POTS_Ring[supportedmaxPotsSlots];
static unsigned int POTS_Ring_IgnoreCount[supportedmaxPotsSlots];
static unsigned int POTS_Dial_OutCount[supportedmaxPotsSlots];
static unsigned int POTS_Dial_InCount[supportedmaxPotsSlots];
static unsigned int POTS_Dial_IgnoreCount[supportedmaxPotsSlots];
static unsigned int POTS_LastBusyCount[supportedmaxPotsSlots];
static unsigned int POTS_Busy[supportedmaxPotsSlots];
static char POTS_Dial_String[supportedmaxPotsSlots][MAX_DIAL_BUFFER];
static char POTS_Dialed_Number[supportedmaxPotsSlots][MAX_DIAL_BUFFER];
static unsigned int POTS_OH[supportedmaxPotsSlots];
static int POTS_OffHook[supportedmaxPotsSlots];
#endif /*--- #if defined(_USE_POTS_) ---*/

#if defined(__linux__) || defined(AR7_FON2)
#if defined(_FPGA_)
static unsigned char External_DTMF_String[maxRoutingSlots][MAX_DIAL_BUFFER];
static unsigned int External_DTMF_String_InCount[maxRoutingSlots];
static unsigned int External_DTMF_String_OutCount[maxRoutingSlots];
#endif 
static unsigned int ExternalTonAnalog[maxRoutingSlots];
static unsigned int ExternalTonAnalogCount[maxRoutingSlots];
static unsigned int ExternalTonAnalogTimer[maxRoutingSlots];
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

#if defined(_FPGA_)
void FPGA_Deinit( void );
#endif

/*========================== Landesspezifische Werte =======================*/
static unsigned char PolChangeIfConnect[maxSlots];
/*==========================================================================*/
static unsigned char Installed_CODEC = INSTALLED_CODEC_NO;
static unsigned int CODEC_State[maxSlots];

#define Codec_SetState(Slot, State) CODEC_State[(int)Slot] = (State)
#define Codec_TestState(Slot, State) (CODEC_State[(int)Slot] & (State))

#define Codec_AddState(Slot, State) CODEC_State[(int)Slot] |= (State)
#define Codec_ClearState(Slot, State) CODEC_State[(int)Slot] &= ~(State)
#define Codec_ToggleState(Slot, State) CODEC_State[(int)Slot] ^= (State)
#define Codec_SetAndHoldState(Slot, State, HoldState) CODEC_State[(int)Slot] = ((CODEC_State[(int)Slot] & (HoldState)) | (State));


/*========================== Makros fuer Handle Analog =====================*/
#if defined(QVOX1)
    #define DTMFCLIP_PAUSE_CORRECTION 0U
#else /*#if defined (QVOX1)*/
    #define DTMFCLIP_PAUSE_CORRECTION 15U
#endif /*#if defined (QVOX1)*/

/****************************************************************************
 ****************************************************************************/
static void (*Codec_Reset)(void);
static int (*Codec_Init)(void);
static int (*Codec_Start)(void);
static unsigned char __far*(*Codec_GetSlicError)(void);
static unsigned int (*Codec_Handle_Ints)(int PendingInt);
static int (*Codec_SetDTMF_TGS)(int Slot, char DTMFTone);
static void (*Codec_ChangeState)(int Slot, unsigned int NewState);
static void (*Codec_Set_Timeslot)(int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot);
#if defined(_USE_POTS_)
static void (*Codec_Set_POTS_Line)(int Slot, int Linestate);
static void (*Codec_Set_POTS_Timeslot)(int Slot, char R_Timeslot, char X_Timeslot);
static unsigned int (*Codec_Get_POTS_LineState)(int Slot);
static unsigned int (*Codec_GetLMR_POTS)(int Slot); 
static int (*Codec_SetDTMF_TGS_POTS)(int Slot, char DTMFTone);
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
static void (*Codec_Set_ExternalTone)(int Slot, int Value);
static void (*Codec_Set_HwWidebandMode)(int Slot, int Mode);
static int  (*Codec_ChannelControl)(unsigned char *Data);   
static void (*Codec_Set_DTMF_NT)(int Slot, char DTMFTone, char Gainmode); /*--- generelles Absetzen von DTMF's inklusive gain ---*/
static void (*Codec_Set_Equalizer)(int Slot, char GainLow, char GainMid, char GainHigh);

#if defined(_USE_UBIK2_AB_) || defined(_USE_DUSLIC_)
static void Set_ExternalTone_Dummy(int Slot, int Value) {
	Slot = Slot; Value = Value;
}
#endif/*--- #if defined(_USE_UBIK2_AB_) || defined(_USE_DUSLIC_) ---*/
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
static unsigned int (*Codec_GetLMR)(int Slot, int DetectLevel);
static unsigned char (*Codec_GetDTMF)(int Slot);
#if defined( _V23CLIP_ )
    static void (*Codec_V23Sendstart)(int Slot, unsigned char *data, int CLIP_OFFHOOK);
    static int  (*Codec_V23Sendrunning)(int Slot);
    static void (*Codec_V23Sendstop)(int Slot);
#endif /*#if defined( _V23CLIP_ )*/

    static void (*Codec_SetStatusLED)(unsigned int StatusLED, char OnOff);
#ifdef AnalogDEBUG
    static char *(*Codec_ReadRegister)(void);
#endif
#if defined(__linux__) || defined(AR7_FON2)
static void HandleExternalTonAnalog(void);
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

/****************************************************************************
 ****************************************************************************/
#if defined(_USE_POTS_)
static void Init_POTS(int Slots) {
	unsigned int Slot;
	if (Slots > supportedmaxPotsSlots) MaxPotsSlot = supportedmaxPotsSlots;
	else MaxPotsSlot = Slots;

	for (Slot = 0; Slot < supportedmaxPotsSlots; Slot++) {
#if defined(AR7_FON2)
		POTS_FRX[Slot] = 0;
		POTS_CauseSlot[Slot] = (unsigned)-1;
		POTS_NumberSlot[Slot] = NULL;
#endif /*--- #if defined(AR7_FON2) ---*/
#if defined(AR7_FON2) || defined(_USE_FPGA_)
		POTS_ToneDetect[Slot] = 0;
#endif /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
		POTS_NoLine[Slot] = 0;
		POTS_LastRingPuls[Slot] = 0;
		POTS_Ring[Slot] = 0;
		POTS_OH[Slot] = 0;
		POTS_OffHook[Slot] = 0;
		POTS_Dial_IgnoreCount[Slot] = 0;
		POTS_Ring_IgnoreCount[Slot] = 0;
		POTS_LastBusyCount[Slot] = 0;
		POTS_Busy[Slot] = 0;
	}
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 * Initialisierungsroutiene                                                 *
 * wird vom Hauptprogramm aufgerufen                                        *
 ****************************************************************************/
int InitAnalog(void) {

    InitAB_TRUE = 0;

    Analog_CPU_Init();
#if defined(__linux__) || defined(AR7_FON2)
	{
		int Slot;
		for (Slot = 0; Slot < maxRoutingSlots; Slot++) {
			ExternalTonAnalog[Slot] = 0;
			ExternalTonAnalogCount[Slot] = 0;
			ExternalTonAnalogTimer[Slot] = 0;
		}
	}
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

    if (Installed_CODEC == INSTALLED_CODEC_NO) {
#if defined(_USE_DUSLIC_) && !defined(_M_I86) && defined(_USE_XSC_)
        if (DataOnly_Test()) {
            Installed_CODEC = INSTALLED_CODEC_XSC_ONLY;
            goto Codec_XSC_only;
        }
#endif /*--- #if defined(_USE_DUSLIC_) && !defined(_M_I86) && defined(_USE_XSC_) ---*/
        InitSSI(); /* DataOnly_test zerstört evt. SPI */
#if defined(_USE_SICOFI_uC_)
        if (Init_SICOFI() != 0) {
            Installed_CODEC = INSTALLED_CODEC_SICOFI;
            Codec_Reset                 = Reset_SICOFI;
            Codec_Init                  = Init_SICOFI;
            Codec_Start                 = Start_SICOFI;
            Codec_GetSlicError          = GetSlicError_SICOFI;
            Codec_Handle_Ints           = Handle_Ints_SICOFI;
            Codec_GetLMR                = GetLMR_SICOFI;
            Codec_GetDTMF               = GetDTMF_SICOFI;
            Codec_SetDTMF_TGS           = SetDTMF_TGS_SICOFI;
            Codec_ChangeState           = ChangeState_SICOFI;
            Codec_Set_Timeslot          = Set_Timeslot_SICOFI;
#if defined( _V23CLIP_ )
            V23Init();
            Codec_V23Sendstart          = V23Sendstart;
            Codec_V23Sendrunning        = V23Sendrunning;
            Codec_V23Sendstop           = V23Sendstop;
#endif /*#if defined( _V23CLIP_ )*/
            Codec_SetStatusLED          = SetStatusLED_SICOFI;
#ifdef AnalogDEBUG
            Codec_ReadRegister          = ReadRegister_SICOFI;
#endif
        } else 
#endif /*#if defined(_USE_SICOFI_uC_)*/
#if defined(_USE_DUSLIC_)
        if (Init_DUSLIC() != 0) {
            Installed_CODEC = INSTALLED_CODEC_DUSLIC_E;
#if defined(_USE_POTS_)
			Init_POTS(Init_POTS_DUSLIC());
			Codec_Set_POTS_Line			= Set_POTS_Line_DUSLIC;
			Codec_Set_POTS_Timeslot		= Set_POTS_Timeslot_DUSLIC;	
			Codec_Get_POTS_LineState	= Get_POTS_LineState_DUSLIC;
			Codec_GetLMR_POTS			= GetLMR_POTS_DUSLIC;
			Codec_SetDTMF_TGS_POTS		= SetDTMF_TGS_POTS_DUSLIC;
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(_USE_DUSLIC_) && !defined(_M_I86) && defined(_USE_XSC_)
Codec_XSC_only:
#endif /*--- #if defined(_USE_DUSLIC_) && !defined(_M_I86) && defined(_USE_XSC_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
			Codec_Set_ExternalTone		= Set_ExternalTone_Dummy;
            Codec_Set_HwWidebandMode    = Set_ExternalTone_Dummy;
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
            Codec_Reset                 = Reset_DUSLIC;
            Codec_Init                  = Init_DUSLIC;
            Codec_Start                 = Start_DUSLIC;
            Codec_GetSlicError          = GetSlicError_DUSLIC;
            Codec_Handle_Ints           = Handle_Ints_DUSLIC;
            Codec_GetLMR                = GetLMR_DUSLIC;
            Codec_GetDTMF               = GetDTMF_DUSLIC;
            Codec_SetDTMF_TGS           = SetDTMF_TGS_DUSLIC;
            Codec_ChangeState           = ChangeState_DUSLIC;
            Codec_Set_Timeslot          = Set_Timeslot_DUSLIC;
#if defined( _V23CLIP_ )
            if (V23Init() == 0) {
                DebugANALOG(("Use V23 FSK SW-Workaround\r\n"));
                Codec_V23Sendstart          = V23Sendstart;
                Codec_V23Sendrunning        = V23Sendrunning;
                Codec_V23Sendstop           = V23Sendstop;
            } else {
                Codec_V23Sendstart          = V23Sendstart_DUSLIC;
                Codec_V23Sendrunning        = V23Sendrunning_DUSLIC;
                Codec_V23Sendstop           = V23Sendstop_DUSLIC;
            }
#endif /*#if defined( _V23CLIP_ )*/
            Codec_SetStatusLED          = SetStatusLED_DUSLIC;
#ifdef AnalogDEBUG
            Codec_ReadRegister          = ReadRegister_DUSLIC;
#endif
        } else
#endif /*--- #if defined(_USE_DUSLIC_) ---*/

#if defined(_USE_UBIK2_AB_)
        if (Init_UBIK2_AB() != 0) 
        {
            Installed_CODEC = INSTALLED_CODEC_UBIK2;
#if defined(_USE_POTS_)
			Init_POTS(Init_POTS_UBIK2_AB()); 
			Codec_Set_POTS_Line			= Set_POTS_Line_UBIK2_AB;
			Codec_Set_POTS_Timeslot		= Set_POTS_Timeslot_UBIK2_AB;	
			Codec_Get_POTS_LineState	= Get_POTS_LineState_UBIK2_AB;
			Codec_GetLMR_POTS			= GetLMR_POTS_UBIK2_AB;
			Codec_SetDTMF_TGS_POTS		= SetDTMF_TGS_POTS_UBIK2_AB;
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
			Codec_Set_ExternalTone		= Set_ExternalTone_UBIK2_AB;
            Codec_Set_HwWidebandMode    = Set_ExternalTone_Dummy;
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
            Codec_Reset                 = Reset_UBIK2_AB;
            Codec_Init                  = GetSlots_UBIK2;
            Codec_Start                 = Start_UBIK2_AB;
            Codec_GetSlicError          = GetSlicError_UBIK2_AB;  /* dummy 0  */
            Codec_Handle_Ints           = Handle_Ints_UBIK2_AB;   /* dtmf erkennung OFF/ON-HOOK */
            Codec_GetLMR                = GetLMR_UBIK2_AB;        /* level lesen und programmieren */
            Codec_GetDTMF               = GetDTMF_UBIK2_AB; 
            Codec_SetDTMF_TGS           = SetDTMF_TGS_UBIK2_AB;   /* setzen */
            Codec_ChangeState           = ChangeState_UBIK2_AB;   /* state handler */
            Codec_Set_Timeslot          = Set_Timeslot_UBIK2_AB; 
#if defined( _V23CLIP_ )
            if (V23Init() == 0) 
            {
                DebugANALOG(("Use V23 FSK SW-Workaround\r\n"));
                Codec_V23Sendstart          = V23Sendstart;
                Codec_V23Sendrunning        = V23Sendrunning;
                Codec_V23Sendstop           = V23Sendstop;
            }    

#endif /*#if defined( _V23CLIP_ )*/
            Codec_SetStatusLED          = SetStatusLED_UBIK2_AB;
#ifdef AnalogDEBUG
            Codec_ReadRegister          = ReadRegister_UBIK2_AB;
#endif
        } else
#endif /* #if defined(_USE_UBIK2_AB_) */
#if defined(_USE_FPGA_)
        if (Init_FPGA() != 0) {
            Installed_CODEC = INSTALLED_CODEC_FPGA;
#if defined(_USE_POTS_)
			Init_POTS(Init_POTS_FPGA());
			Codec_Set_POTS_Line			= Set_POTS_Line_FPGA;
			Codec_Set_POTS_Timeslot		= Set_POTS_Timeslot_FPGA;	
			Codec_Get_POTS_LineState	= Get_POTS_LineState_FPGA;
			Codec_GetLMR_POTS			= GetLMR_POTS_FPGA;
			Codec_SetDTMF_TGS_POTS		= SetDTMF_TGS_POTS_FPGA;
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
			Codec_Set_ExternalTone		= Set_ExternalTone_FPGA;
            Codec_Set_HwWidebandMode    = Set_HwWidebandMode_FPGA;
#if defined(_USE_FPGA_)
            Codec_Set_DTMF_NT           = Set_DTMF_NT_FPGA;
            Codec_Set_Equalizer         = Set_Equalizer_FPGA;
            Codec_ChannelControl        = ChannelControl_FPGA;    
#endif/*--- #if defined(_USE_FPGA_) ---*/
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
            Codec_Reset                 = Reset_FPGA;
            Codec_Init                  = Init_FPGA;
            Codec_Start                 = Start_FPGA;
            Codec_GetSlicError          = GetSlicError_FPGA;
            Codec_Handle_Ints           = Handle_Ints_FPGA;
            Codec_GetLMR                = GetLMR_FPGA;
            Codec_GetDTMF               = GetDTMF_FPGA;
            Codec_SetDTMF_TGS           = SetDTMF_TGS_FPGA;
            Codec_ChangeState           = ChangeState_FPGA;
            Codec_Set_Timeslot          = Set_Timeslot_FPGA;
#if defined( _V23CLIP_ )
            if (V23Init() == 0) {
                Codec_V23Sendstart          = V23Sendstart;
                Codec_V23Sendrunning        = V23Sendrunning;
                Codec_V23Sendstop           = V23Sendstop;
            }
            else
            {
                DebugANALOG(("NO V23 SW-FSK\r\n"));
                return -1;
            }
#endif /*#if defined( _V23CLIP_ )*/
            Codec_SetStatusLED          = SetStatusLED_FPGA;
#ifdef AnalogDEBUG
            Codec_ReadRegister          = ReadRegister_FPGA;
#endif
        } else
#endif /*--- #if defined(_USE_FPGA_) ---*/
#if defined(_USE_DELIC_)
        if (Init_DELIC() != 0) {
            Installed_CODEC = INSTALLED_CODEC_DELIC;
#if defined(_USE_POTS_)
#error invalid config
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
			Codec_Set_ExternalTone		= Set_ExternalTone_DELIC;
            Codec_Set_HwWidebandMode    = Set_HwWidebandMode_DELIC;
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
            Codec_Reset                 = Reset_DELIC;
            Codec_Init                  = Init_DELIC;
            Codec_Start                 = Start_DELIC;
            Codec_GetSlicError          = GetSlicError_DELIC;
            Codec_Handle_Ints           = Handle_Ints_DELIC;
            Codec_GetLMR                = GetLMR_DELIC;
            Codec_GetDTMF               = GetDTMF_DELIC;
            Codec_SetDTMF_TGS           = SetDTMF_TGS_DELIC;
            Codec_ChangeState           = ChangeState_DELIC;
            Codec_Set_Timeslot          = Set_Timeslot_DELIC;
#if defined( _V23CLIP_ )
            if (V23Init() == 0) {
                Codec_V23Sendstart          = V23Sendstart;
                Codec_V23Sendrunning        = V23Sendrunning;
                Codec_V23Sendstop           = V23Sendstop;
            }
            else
            {
                DebugANALOG(("NO V23 SW-FSK\r\n"));
                return -1;
            }
#endif /*#if defined( _V23CLIP_ )*/
            Codec_SetStatusLED          = SetStatusLED_DELIC;
#ifdef AnalogDEBUG
            Codec_ReadRegister          = NULL;
#endif
        } else
#endif /* _USE_DELIC_ */
        return -1;
    }
    return 0;
}

/****************************************************************************
 * Initialisierungsroutiene                                                 *
 * wird vom Hauptprogramm aufgerufen                                        *
 ****************************************************************************/
int StartAnalog(unsigned char Country) { 
    int Slot;
    unsigned int Codec_Slots;

    if (Installed_CODEC == INSTALLED_CODEC_NO) {
    	if (InitAnalog() != 0) return -1;
	}

	if (Country != _COUNTRY_DEFAULT_) {
		*CountryAddrPtr = Country;
	}
#if defined(_USE_DUSLIC_)
    if (Installed_CODEC == INSTALLED_CODEC_XSC_ONLY) {
        Codec_Slots = 0;
    } else 
#endif /*--- #if defined(_USE_DUSLIC_) ---*/
    {
        Codec_Slots = Codec_Init();
    }

    HOOK_State = (BYTE)Codec_Start();

    RingerSlot = -1;

    for(Slot = 0; Slot < maxSlots; Slot++) {
        Codec_SetState(Slot, CODEC_POWERDOWN);
        TimerSL[Slot] = 0;
        TimerRing[Slot] = 0;
        RingCount[Slot] = 0;
        Off2OnHookmin[Slot] = OFFONHOOKTIME_DEF;
        SlotTon_Analog[Slot] = OFF;
        TonCount[Slot] = 0;
        RingFaktor_Analog[Slot] = 0;

        if (((HOOK_State & (1<<Slot)) == 0)) {
            if (Slot < (int)Codec_Slots) {
                StateSL_Analog[Slot] = ONHOOK;
            } else {
                DebugANALOG(("Slot%d NOCODEC\r\n", Slot));
                StateSL_Analog[Slot] = NOCODEC;
            }
        }
        else {
            DebugANALOG(("Slot%d NOSLIC\r\n", Slot));
            StateSL_Analog[Slot] = NOSLIC;
        }
        FLASH_Analog[Slot] = 0;
        DigitP_Analog[Slot] = 0;
        DigitT_Analog[Slot] = 0;
        ChargeSum[Slot] = 0;
#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)
        CLIPNumber[Slot][0] = 0;
        CLIPNumber[Slot][31] = 0;
#endif /*defined(_DTMF_CLIP_) || defined(_V23CLIP_)*/
#if defined(_V23CLIP_) || defined(BT_ACCESS)
        V23CLIPState[Slot] = V23_CLIP_NO;
#endif /*defined(_V23CLIP_) || defined(BT_ACCESS)*/
#if defined(_DTMF_CLIP_)
        CLIPState[Slot] = 0;
#endif /*defined(_DTMF_CLIP_)*/
        LEDBit[Slot] = (1<<Slot);
    }

#if defined( _PC_V24_DATA_ )
    if ((StateSL_Analog[2] != ONHOOK) &&   /* 2-Portanlage Eumex 302 PC (F!X PC 1.0) */
        (StateSL_Analog[3] != ONHOOK)) {
        LEDBit[0] = 0x02;
        LEDBit[1] = 0x04;
        LEDBit[2] = 0x00;
        LEDBit[3] = 0x00;
        StatusLEDBit[0] = 0x01;
        StatusLEDBit[1] = 0x08;
    } else {
        StatusLEDBit[0] = 0;
        StatusLEDBit[1] = 0;
    }
#endif /*_PC_V24_DATA_*/

#if defined (QVOX1)
    *CountryAddrPtr = _COUNTRY_NL_;
#endif /*#if defined (QVOX1)*/
    
    switch (*CountryAddrPtr) {
    case _COUNTRY_ESPAN_:
        memset(PolChangeIfConnect, TRUE, sizeof(PolChangeIfConnect));
        break;
    default:
        memset(PolChangeIfConnect, FALSE, sizeof(PolChangeIfConnect));
        break;
    }

    InitAB_TRUE = 1;

    Analog_CPU_Activate();

#if defined(BT_ACCESS)
    BT_Telefon_Init();
#endif /*--- #if defined(BT_ACCESS) ---*/

    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ExitAnalog( void )
{
    ResetAnalog();
#if defined(_FPGA_)
    FPGA_Deinit( );
#endif
}

/****************************************************************************
 * Reset Analog 
 ****************************************************************************/
void ResetAnalog(void)
{
    if (InitAB_TRUE) {
        Analog_CPU_Init();

        InitAB_TRUE = 0;

        Codec_Reset();
#if defined(_V23CLIP_)
        V23Deinit();
#endif /*#if defined(_V23CLIP_)*/
    }
}

/****************************************************************************
 ****************************************************************************/
#ifdef _V23CLIP_
unsigned char *BuildCLIPmsg(char *time, char *number, char *name) {
    int i,j;
    unsigned char checksum;
    static unsigned char data[1/*gesammtlen*/+ 1/*typ*/+ 1/*len*/+ 1/*param1*/+ 1/*param1len*/+
                                        8/*msg1*/+ 1/*param2*/+ 1/*param2len*/+ 32/*msg2*/+
                                        + 1/*param3*/+ 1/*param3len*/+ 32/*msg3*/+ 1/*chksum*/];

    checksum = (unsigned char)(0 - 0x80); /* Supplementary Services */
    data[1] = 0x80;
    j = 3;
    if (time[0]!=0) {
        data[j] = 0x01;  /* Date/Time */
        checksum = (unsigned char)(checksum - data[j]);
        j +=2;
        for (i=0;(time[i]!=0) && i < 8;i++,j++) {
            data[j] = time[i];
            checksum = (unsigned char)(checksum - (unsigned char)time[i]);
        }
        data[j-i-1] = (unsigned char)i; /*laenge param1*/
        checksum = (unsigned char)(checksum - (unsigned char)i);
    }
    if (number[0]!=0) {
        if (number[0]=='D') {
            data[j] = 0x04; /* Reason for CPN missing */
            checksum = (unsigned char)(checksum - data[j]);
            j +=2;
            /*--- data[j] = 'O'; ---*/ /* Number unavailable */
            data[j] = 'P'; /* CLIR involved , will Telekom so! */
            checksum = (unsigned char)(checksum - data[j]);
            j++;
            i = 1;            
        } else {
            data[j] = 0x02; /* Calling Party Nr. */
            checksum = (unsigned char)(checksum - data[j]);
            j +=2;
            for (i=0;(number[i]!=0) && i < 32;i++,j++) {
                data[j] = (unsigned char)(number[i]);
                checksum = (unsigned char)(checksum - (unsigned char)number[i]);
            }
        }
        data[j-i-1] = (unsigned char)i; /*laenge param2*/
        checksum = (unsigned char)(checksum - (unsigned char)i);
    }
    if (name[0]!=0) {
		data[j] = 0x07; /* Calling Party Name */
		checksum = (unsigned char)(checksum - data[j]);
		j +=2;
		for (i=0;(name[i]!=0) && i < 32;i++,j++) {
			data[j] = (unsigned char)(name[i]);
			checksum = (unsigned char)(checksum - (unsigned char)name[i]);
		}
        data[j-i-1] = (unsigned char)i; /*laenge param3*/
        checksum = (unsigned char)(checksum - (unsigned char)i);
    }
    data[2] = (unsigned char)(j-3); /*eingetragene Länge ohne Gesammtlaengenbyte, Typ, Längenbyte und Chksumbyte*/
    checksum = (unsigned char)(checksum - (unsigned char)(j-3));
    data[j] = checksum;
    data[0] = (unsigned char)(j-1); /*len-1*/
    return data;
}
#endif /* _V23CLIP_ */

/****************************************************************************
 ****************************************************************************/
#ifdef _DTMF_CLIP_
void Analog_CLIPSlot(int Slot) {
    if ((unsigned int)(Timer - TimerRing[Slot] + DTMFCLIP_PAUSE_CORRECTION) >= (unsigned int)(60+DTMFCLIP_PAUSE_CORRECTION)) {
        TimerRing[Slot] = Timer;
        switch (CLIPState[Slot]) {
        case 1: /*Polarity Reversal*/
            {
                int i;
                for (i=0;i< maxSlots;i++) {
                    if ((CLIPState[i]>0) && (CLIPNumber[i][CLIPIndex[i]]!=0) &&
                    	((CLIPState[i]>1) || (i < Slot))) break;
                }
                if (i!=maxSlots) break;
            }
            CLIPIndex[Slot] = 0;
            CLIPState[Slot] = 12; /* mit dem ersten DTMF erst in 420ms Starten, da vorheriger Slot noch ca. 375ms braucht */
            if (CLIPNumber[Slot][0]!= 'Z') {
                Codec_SetAndHoldState(Slot,
                                      ((*CountryAddrPtr == _COUNTRY_DK_) ? (CODEC_POWERDOWN | CODEC_CLIP | CODEC_RXOFF) :
                                                                           (CODEC_POWERDOWN | CODEC_POLREV | CODEC_CLIP | CODEC_RXOFF)),
                                      CODEC_PCMLOOP);
            };
            break;
        case 15: /*nach ca. 240 ms spannung auf 24V */
#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)
            if (CLIPNumber[Slot][0]!= 'Z') { /*Polrev OHT aber Spannung auf 24V*/
                UBto24V(Slot); /*Polrev OHT aber Spannung auf 24V*/
            };
#endif /*#if defined (QVOX1) && defined(_PTT_CLIP_UBto24V_)*/
            CLIPState[Slot]++;
            break;
        case 18: /*nach ca. 420(min. 300) ms DTMF_START_DIGIT senden */
            if ((CLIPNumber[Slot][0] != 'Z') && ((BYTE)(CLIPNumber[Slot][0] ^ 0x40) > (BYTE)4)) {
                if (*CountryAddrPtr == _COUNTRY_DK_) {
                    if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'A'))
                        break;
                } else {
                    if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'D'))
                        break;
                }
            };
            CLIPState[Slot]++;
            break;
        case 20: /*Pause*/
            TimerRing[Slot] += DTMFCLIP_PAUSE_CORRECTION; /* Korrektur bei Webvox +15 ms */
        case 23: /*EndePause*/
            if (CLIPNumber[Slot][0] != 'Z') {
                Codec_SetDTMF_TGS(Slot,0);
            }
            CLIPState[Slot]++;
            break;
        case 21: /*Ton*/
            if (CLIPNumber[Slot][CLIPIndex[Slot]]!=0) {
	            CLIPState[Slot] = 19;
	            if (CLIPNumber[Slot][0] != 'Z') {
	                if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,CLIPNumber[Slot][CLIPIndex[Slot]]))
                        break;
	            }
	            CLIPIndex[Slot]++;
	            break;
			}
        	/*Ende Code DTMF_END_DIGIT senden */
            if (CLIPNumber[Slot][0] != 'Z') {
                if (*CountryAddrPtr == _COUNTRY_DK_) {
                    if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'#'))
                        break;
                } else {
                    if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'C'))
                        break;
                }
            }
            CLIPState[Slot]++;
            break;
        case 24: /*Polarity Reversal zurueck */
            TimerRing[Slot] += RingTIME;
            CLIPState[Slot] = 0;
            Codec_SetDTMF_TGS(Slot,0); /*TG's auf normale Freq's*/
            Codec_SetAndHoldState(Slot, CODEC_POWERDOWN, (RingCount[Slot] == 0 ? CODEC_PCMLOOP :
                                                                                 (CODEC_PCMLOOP | CODEC_POLREV)));
            break;
        default:
            CLIPState[Slot]++;
            break;
        }
    }
}
#endif /*_DTMF_CLIP_*/

/****************************************************************************
 ****************************************************************************/
static int Analog_RingSlot(int Slot) {
    if (((unsigned int)(Timer - TimerRing[Slot]+200U) > (unsigned int)RingTIME+200U)) { /* +200 auf beiden Seiten wegen Ueberlauf bei TimerRing korrektur */
        TimerRing[Slot] = Timer;
        /*--- if (RingCount[Slot]) DebugANALOG(("Slot%d: RingCount: %d Timer: %d\n", Slot, RingCount[Slot], clock())); ---*/
        switch (RingCount[Slot]) {
        case 4: /* Intern 2. Klingeln 0,4s / Ignore bei extern Klingeln oder CLIP */
            #ifdef _V23CLIP_
             switch (V23CLIPState[Slot]) {
             case V23_CLIP_ETS_612c:                
                if (CLIPNumber[Slot][0] != 'Z') {
                    if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'T')) {/*TG auf Alert Ton 2130Hz/2750Hz vorbereiten*/
                		TimerRing[Slot] -= 150; /* in 50 ms nochmal probieren */
                        break;
					}
                }
                TimerRing[Slot] -= 100; /* 88-110 ms Alert Ton */
                RingCount[Slot] += 2;
                return 1;
             default:
                RingCount[Slot]++;
                return 1;
             case V23_CLIP_NO:
                break;
             }
            #endif /* _V23CLIP_ */
            if (RingFaktor_Analog[Slot] & RINGEXTERN) { /* wenn extern Klingeln und kein CLIP dann hier nichts tun */
                RingCount[Slot]++;
                return 1;
            }
        case 1: /* Extern Klingeln 1s / Intern 1. Klingeln 0,4s */
            if (RingerSlot == -1) {
                RingerSlot = (char)Slot;
            };
            if (RingerSlot==Slot) {
                #ifdef _V23CLIP_
                 switch (V23CLIPState[Slot]) {
                     case V23_CLIP_ETS_612c:
                        TimerRing[Slot] += 120; /* 1. Zyklus auf ca. 965ms Verlängern  (120 < 2 * 64ms) */
                        RingCount[Slot]++;
                        return 1;
                     case V23_CLIP_ETS_612b:
                        TimerRing[Slot] -= 130; /* 1. Klingeln bei CLIP 250 ms (130 > 2 * 64ms) */
                        break;
                     default:
                        TimerRing[Slot] += 120; /* 1. Klingeln bei CLIP 500 ms (120 < 2 * 64ms) */
                        break;
                     case V23_CLIP_NO:
                #endif /* _V23CLIP_ */
                        if (!(RingFaktor_Analog[Slot] & RINGEXTERN)) {
                            /*--- TimerRing[Slot] -= 70; ---*/ /* Doppelklingeln bei nicht CLIP ca. 310 ms */
                            TimerRing[Slot] += 20; /* Doppelklingeln bei nicht CLIP ca. 400 ms */
                        }
                #ifdef _V23CLIP_
                        break;
                 }
                #endif /* _V23CLIP_ */
                Codec_SetStatusLED(LEDBit[Slot], TRUE);
                Codec_SetAndHoldState(Slot, (PolChangeIfConnect[Slot] ? (CODEC_POWERUP | CODEC_RING | CODEC_POLREV) :
                                                                        (CODEC_POWERUP | CODEC_RING)),
                                            CODEC_PCMLOOP);

                RingTrip[Slot] = 0;
                RingCount[Slot]++;
            }
            else {
                TimerRing[Slot] = 0;
            };
            return 1;
        case 3: /* Intern kurze Pause 0,2s / bei CLIP Klingeln aus nach 0,25/0,5s */
            #ifdef _V23CLIP_
             switch (V23CLIPState[Slot]) {
             case V23_CLIP_ETS_612c:
                if (CLIPNumber[Slot][0] != 'Z') {
                    /* CODEC_V23 hier nicht, sonst hoert er schon was falsches */
                    Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_CLIP | CODEC_RXOFF | CODEC_POLREV), CODEC_PCMLOOP);
                    /* silence >=100ms */
                    RingTrip[Slot]++; /* zufaelliges RingTrip verhindern(wuerde OHT wieder abschalten) */
                }
                break;
             default:
                if (CLIPNumber[Slot][0] != 'Z') {
                    RingTrip[Slot]++; /* zufaelliges RingTrip verhindern(wuerde OHT wieder abschalten) */
                    Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_CLIP | CODEC_RXOFF), (CODEC_POLREV | CODEC_PCMLOOP));
                }
                break;
             case V23_CLIP_NO:
            #endif /*_V23CLIP_*/
                if (RingFaktor_Analog[Slot] & RINGEXTERN) { /* wenn extern Klingeln und kein CLIP dann hier nichts tun */
                    RingCount[Slot]++;
                    return 1;
                } else { /* wenn kein CLIP dann pause verlaengern */
                    /*--- TimerRing[Slot] += 100; ---*/ /* Doppelklingelpause ca. 290 ms */
                    TimerRing[Slot] += 200; /* Doppelklingelpause ca. 390 ms */
                };
                Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_RING), (CODEC_POLREV | CODEC_PCMLOOP));
            #ifdef _V23CLIP_
                break;
             }
            #endif /* _V23CLIP_ */
            Codec_SetStatusLED(LEDBit[Slot], FALSE);
            RingCount[Slot]++;
            return 1;
        case 6: /* Intern 2. Pause 4s (weitergeben) */
            #ifdef _V23CLIP_
             switch (V23CLIPState[Slot]) {
                case V23_CLIP_ETS_612c:
                    if (CLIPNumber[Slot][0] != 'Z') { /* CODEC_V23 hier erst, sonst hoert er schon was falsches */
                        Codec_SetDTMF_TGS(Slot, 0); /* TG's auf normale Freq's */
                        Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_CLIP | CODEC_V23 | CODEC_RXOFF), (CODEC_POLREV | CODEC_PCMLOOP));
                    }
                    /* silence >=45ms */
                    RingCount[Slot]++;
					TimerRing[Slot] -= (RingTIME-50); /* CLIP in 50ms Starten */
                    return 1;
                default:
#if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM)
					if (CLIPPowerWA_DUSLIC(Slot) == 0) /* bei 2 Port, ARM und diskreten SLIC kein Klingeln während CLIP */
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM) ---*/
                    if (RingerSlot==Slot) {
                        RingerSlot = -1;
                    }
                case V23_CLIP_ETS_612b: /* Eigentlich nur bei _COUNTRY_ESPAN_ */
                    if (CLIPNumber[Slot][0] != 'Z') { /* CODEC_V23 hier erst, sonst hoert er schon was falsches */
                        Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_CLIP | CODEC_V23 | CODEC_RXOFF), (CODEC_POLREV | CODEC_PCMLOOP));
                    } else {
                		Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_RING), (CODEC_POLREV | CODEC_PCMLOOP));
					}
                    RingCount[Slot]++;
					TimerRing[Slot] -= (RingTIME-10); /* CLIP in 10ms Starten */
                    return 1;
                case V23_CLIP_NO:
                    break;
             };
            #endif /*_V23CLIP_*/
            if (*CountryAddrPtr == _COUNTRY_HUN_) {
				TimerRing[Slot] += 110; /* aus 1140 ms wegen 6 * 190ms -> 1250ms */
            } else if ((RingerSlot==Slot) && (*CountryAddrPtr != _COUNTRY_ESPAN_)) {
                RingerSlot = -1;
                RingCycleCount[Slot]--;
                Codec_SetStatusLED(LEDBit[Slot], FALSE);
                Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_RING), (CODEC_POLREV | CODEC_PCMLOOP));
            }
            RingCount[Slot]++;
            return 1;
        case 7:
            #ifdef _V23CLIP_
             /* Analog_V23CLIPRun(Slot) */
             /* CLIP aktivieren(Tarsis C geht besser wenn hier!) */
             if (V23CLIPState[Slot] != V23_CLIP_NO) {
                /* Clip braucht 400ms(GB: 317ms) für Preambel + max. 400ms für Daten / 1 Byte dauert 8,333ms, 12 Byte 100ms*/
                /* Clip dauert max. 608ms (20 Ziffern), min. 459ms(Reason for misssing) ohne Uhrzeit  (25 Zeichen) */
                /* Clip dauert max. 692ms (20 Ziffern), min. 542ms(Reason for misssing) mit Uhrzeit (35 Zeichen) */
                if (CLIPNumber[Slot][0] != 'Z') {
                    Codec_V23Sendstart(Slot, BuildCLIPmsg(&(V23CLIPTime[Slot][4]), &(CLIPNumber[Slot][0]), &(V23CLIPName[Slot][0])), FALSE);
                    RingCount[Slot] += 2; /* nach 400 ms Testen ob CLIP zuende ist */
                } else {
                    /* nur bis 24 Bytes waere CLIP nach max. 600ms zuende (die 34 Bytes bie GB wird hier ignoriert) */
                    if (BuildCLIPmsg(&(V23CLIPTime[Slot][4]), &(CLIPNumber[Slot][0]), &(V23CLIPName[Slot][0]))[0]/*hier steht len-1*/ < 24) RingCount[Slot]++;
                }
#if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM)
				if (CLIPPowerWA_DUSLIC(Slot) == 0) /* bei 2 Port, ARM und diskreten SLIC kein Klingeln während CLIP */
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM) ---*/
                if (RingerSlot==Slot) { /* bei V23_CLIP_ETS_612b (_COUNTRY_ESPAN_) und V23_CLIP_ETS_612c in State 6 ignoriert*/
                    RingerSlot = -1;
                }
                RingCount[Slot]++;
                return 1;
             }
            #endif /* _V23CLIP_ */
            if (RingerSlot==Slot) {  /* _COUNTRY_ESPAN_ und _COUNTRY_HUN_ hat State 6 ignoriert */
                RingerSlot = -1;
                RingCycleCount[Slot]--;
                Codec_SetStatusLED(LEDBit[Slot], FALSE);
                Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_RING), (CODEC_POLREV | CODEC_PCMLOOP));
            }
            RingCount[Slot]++;
            return 1;
        case 11:  /* Fuer GB Intern/Extern 2. Pause kuerzen auf 3s / CLIP-Ende abwarten */
            #ifdef _V23CLIP_
             if (V23CLIPState[Slot]) {
                if (Codec_V23Sendrunning(Slot) == 0) {
                    V23CLIPState[Slot] = V23_CLIP_NO;
#if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM)
					if (RingerSlot==Slot) { /* bei 2 Port, ARM und diskreten SLIC kein Klingeln während CLIP */
						RingerSlot = -1;
					}
#endif /*--- #if defined(_USE_DISCRET_SLIC_) && defined(_USE_DUSLIC_) && defined(ARM) ---*/

                    /* Ruftonloop hier, sonst geht das bei DUSLIC nicht mehr */
                    Codec_SetAndHoldState(Slot,
                                         (CODEC_POWERDOWN | CODEC_TGLOOP | CODEC_RXOFF | CODEC_TG1ON),
                                         (CODEC_POLREV | CODEC_PCMLOOP));
                    if (*CountryAddrPtr == _COUNTRY_GB_) {
                        RingCount[Slot] = 22; /* Naechstes klingeln in 1000ms (max. 1200ms seit CLIP-Ende)*/
                    } else {
                        RingCount[Slot] = 30; /* Naechstes klingeln in 400ms (max. 600ms seit CLIP-Ende)*/
                    }

                }
                return 1;
             }
            #endif /* _V23CLIP_ */
            if (*CountryAddrPtr == _COUNTRY_GB_) { /* Fuer GB Pause um 1s kuerzen -> 3s */
                RingCount[Slot] += 5;
                return 1;
            }
            RingCount[Slot]++;
            return 1;
        case 21: /* Ruftonloop hier, sonst geht das bei DUSLIC nicht mehr */
            Codec_SetAndHoldState(Slot,
                                 (CODEC_POWERDOWN | CODEC_RING | CODEC_TGLOOP | CODEC_RXOFF | CODEC_TG1ON),
                                 (CODEC_POLREV | CODEC_PCMLOOP));
            RingCount[Slot]++;
            return 1;
        case 26:
            Codec_ClearState(Slot, (CODEC_TGLOOP | CODEC_RXOFF | CODEC_TG1ON)); /* für Oestereich internen Klingelton aus*/
            RingCount[Slot]++;
            break;
        case 25: /* Intern/Extern lange Pause 4s Ende [(20-1)* 0,2s] / Fuer GB Pause 3s Ende [(15-1)* 0,2s] */
            if (RingFaktor_Analog[Slot] & RINGEXTERN) { /* intern nicht verlaengern */
                if ((*CountryAddrPtr == _COUNTRY_OEST_) || (*CountryAddrPtr == _COUNTRY_BRD_)) {
                    RingCount[Slot]++;
                    return 1;
                }
            }
        case 30: /* Intern/Extern lange Pause 5s Ende [(25-1)* 0,2s] fuer Oestereich und Deutschlan nach 1TR110-2007 */
            if ((RingCycleCount[Slot]) && (RingFaktor_Analog[Slot] != 0)) {
                RingCount[Slot] = 1; /* Neustart*/
                return 1;
            }
        case 0: /* Klingeln/CLIP ausschalten */
            if ((RingerSlot!=Slot) && (RingFaktor_Analog[Slot] == 0)
                #ifdef _V23CLIP_
                 && (V23CLIPState[Slot] == V23_CLIP_NO)
                #endif /* _V23CLIP_ */
                ) {
                return 0;
            };
            #ifdef _V23CLIP_
             switch (V23CLIPState[Slot]) {
             case V23_CLIP_ETS_612c:
                Codec_SetDTMF_TGS(Slot, 0); /* TG's auf normale Freq's */
             default:
                Codec_V23Sendstop((char)Slot);
                V23CLIPState[Slot] = V23_CLIP_NO;
                break;
             case V23_CLIP_NO:
                break;
             }
            #endif /* _V23CLIP_ */
            if (RingerSlot==Slot) {
                RingerSlot = -1;
            }
            RingFaktor_Analog[Slot] = 0;
            RingCount[Slot] = 0;
            RingCycleCount[Slot] = 0;
            Codec_SetStatusLED(LEDBit[Slot], FALSE);
            Codec_SetAndHoldState(Slot, CODEC_POWERDOWN, CODEC_PCMLOOP);
            return 0;
        default:
            RingCount[Slot]++;
            return 1;
        };
    }
    return 1;
}

/****************************************************************************
 ****************************************************************************/
void Analog_Frei(int Slot) {
    if  (BesetztCount[Slot] >= MaxFreiCount){
        SlotTon_Analog[Slot] = BESETZT;
        BesetztCount[Slot] = 0;
    }
    else if ((unsigned int)(Timer - TimerRing[Slot]) >
             (unsigned int)((*CountryAddrPtr == _COUNTRY_ESPAN_) ? FreiTIME_ESPAN : FreiTIME_DEF)) {
        TimerRing[Slot] = Timer;
        switch (TonCount[Slot]) {
        case 0:
        case 2:
        case 4:
            if (SlotTon_Analog[Slot] == UMLEITUNGINT) {
                Codec_AddState(Slot, CODEC_TG1ON_TG2ON);
            } else {
                Codec_AddState(Slot, CODEC_TG1ON);
            }
            TonCount[Slot]++;
            break;
        case 7:
			if (*CountryAddrPtr == _COUNTRY_ESPAN_) {
				TonCount[Slot] = 0;
				BesetztCount[Slot]++;
            	break;
			}
			TonCount[Slot]++;
			break;
		case 11:
			TimerRing[Slot] -= 200; /* damit werden es ca. 2s auf allen Platformen */
			TonCount[Slot] = 0;
			BesetztCount[Slot]++;
			break;
        case 1:
        case 3:
        case 5:
            if (SlotTon_Analog[Slot] != TONON) {
                Codec_ClearState(Slot, CODEC_TG1ON_TG2ON);
            }
        default:
            TonCount[Slot]++;
            break;
        };
    };
}

/****************************************************************************
 ****************************************************************************/
#if !defined(CODEC_TONE_MOH)
void Analog_MOH_Tone(int Slot, unsigned int TonONTime) {
    if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)TonONTime) {
        TimerRing[Slot] = Timer;
        if (Codec_TestState(Slot, CODEC_TG1ON)) {
            Codec_ClearState(Slot, CODEC_TG1ON);
            Codec_AddState(Slot, CODEC_TG2ON);
            BesetztCount[Slot]++;
        } else {
            if (BesetztCount[Slot]<3) {
                Codec_ClearState(Slot, CODEC_TG2ON);
                Codec_AddState(Slot, CODEC_TG1ON);
            } else if (BesetztCount[Slot] < 10) {
                Codec_ClearState(Slot, CODEC_TG1ON_TG2ON);
                BesetztCount[Slot]++;
            } else {
                BesetztCount[Slot] = 0;
            }
        }
    }
}
#endif /*--- #if !defined(CODEC_TONE_MOH) ---*/

/****************************************************************************
 ****************************************************************************/
void Analog_TogleTone(int Slot, unsigned int TonOFFTime, unsigned int TonONTime) {
    if (Codec_TestState(Slot, CODEC_TG1ON)) {
        if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)TonONTime) {
            Codec_ClearState(Slot, CODEC_TG1ON_TG2ON);
            BesetztCount[Slot]++;
            TimerRing[Slot] = Timer;
        }
    } else {
        if (BesetztCount[Slot]<30) {
            if (((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)TonOFFTime) || (BesetztCount[Slot] == 0)) {
                if ((TonOFFTime >= PosQuitToneOffTIME) && (BesetztCount[Slot])) {
                    SlotTon_Analog[Slot] = BESETZT;
                } else {
                    Codec_AddState(Slot, ((SlotTon_Analog[Slot] == UMLEITUNG) ? CODEC_TG1ON_TG2ON : CODEC_TG1ON));
                }
                TimerRing[Slot] = Timer;
            }
        } else if ((SlotTon_Analog[Slot] != BESETZT) && (SlotTon_Analog[Slot] != UMLEITUNG)) {
            SlotTon_Analog[Slot] = BESETZT;
            BesetztCount[Slot] = 0;
        }
    }
}

/****************************************************************************
 ****************************************************************************/
void Analog_AnklopfTone(int Slot, unsigned int QuietRepeatCount, unsigned int KnockRepeatCount) {
	BYTE tmpcnt;
	unsigned int anklopfzeit;
	if (*CountryAddrPtr == _COUNTRY_HUN_) {
		tmpcnt = BesetztCount[Slot] / ((AnklopfTIME + 15) / AnklopfTIME_HUN);
		anklopfzeit = AnklopfTIME_HUN;
	} else {
		tmpcnt = BesetztCount[Slot];
		anklopfzeit = AnklopfTIME;
	}
    if (tmpcnt < KnockRepeatCount) {
        if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)anklopfzeit) {
            TimerRing[Slot] = Timer;
            switch (TonCount[Slot]) {
            case 2:
				if (*CountryAddrPtr == _COUNTRY_HUN_) break;
            case 0:
                Codec_AddState(Slot, CODEC_TG1ON);
                TonCount[Slot]++;
                break;
            /*--- case 49: ---*/
            case 29/*(26+3)*/:
                BesetztCount[Slot]++;
                TonCount[Slot] = 0;
                break;
            case 1:
            case 3:
                Codec_ClearState(Slot, CODEC_TG1ON_TG2ON);
            default:
                TonCount[Slot]++;
                break;
            };
        }
    }
    else {
        if (tmpcnt < QuietRepeatCount) {
            if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)anklopfzeit) {
                TimerRing[Slot] = Timer;
                switch (TonCount[Slot]) {
                /*--- case 49: ---*/
                case 29/*(26+3)*/:
                    BesetztCount[Slot]++;
                    TonCount[Slot] = 0;
                    break;
                default:
                    TonCount[Slot]++;
                    break;
                };
            }
        }
        else {
            SlotTon_Analog[Slot] = OFF;
        };
    };
}

/****************************************************************************
 ****************************************************************************/
void Analog_Levelmeter(int Slot, int DetectLevel) {
    if (Codec_TestState(Slot, (CODEC_LMR | CODEC_TG1ON_TG2ON)) != CODEC_LMR) {
        if (((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)1000) ||
            (DetectLevel == 0)) {
            TimerRing[Slot] = Timer;
            Codec_ClearState(Slot, CODEC_TG1ON_TG2ON);
            Codec_AddState(Slot, CODEC_LMR);
            Codec_GetLMR(Slot, (DetectLevel - 1));
            DebugANALOG(("Level=%d\r\n", DetectLevel));
        }
    } else if (DetectLevel) {
        if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)60) {
            TimerRing[Slot] = Timer;
            if (Codec_GetLMR(Slot, -1)) {
                TonCount[Slot] += 3;
                DebugANALOG(("%d ", TonCount[Slot]));
            } else if (TonCount[Slot] > 0) {
                TonCount[Slot]--;
            }
                
            if (TonCount[Slot] > 60) { /* ca 1,2 s */
                TonCount[Slot] = 0;
                DigitT_Analog[Slot] = 16;
            }
        }
    }
}

/****************************************************************************
 ****************************************************************************/
static void ChargePulse(int Slot) {
    if ((signed int)(Timer - ChargeTimer[Slot]) >= (signed int)0) {
        if (Codec_TestState(Slot, CODEC_CHARGE)) {
            Codec_ClearState(Slot, CODEC_CHARGE);
            ChargeSum[Slot]--;
            if (ChargeSum[Slot]) {
                /* Pause DE: > 132ms */
                ChargeTimer[Slot] = (unsigned int)(Timer + 200);
            }
        } else {
            Codec_AddState(Slot, CODEC_CHARGE);
            /* DE: 78-370ms */
            ChargeTimer[Slot] = (unsigned int)(Timer + 100);
        }
    }
}

/****************************************************************************
 * Handle Analog
 ****************************************************************************/
void HandleAnalog(void)
{
    BYTE Change_HOOK_State;
    int Slot;

    if (InitAB_TRUE==0) return;

    Timer = (unsigned int)clock();

    Change_HOOK_State = HOOK_State;
    HOOK_State = (unsigned char) Codec_Handle_Ints(Analog_CPU_Test_Codec_Int());

    Change_HOOK_State = (BYTE) (HOOK_State ^ Change_HOOK_State);

#if defined(_USE_POTS_)
	HandlePOTS();
#endif /*--- #if defined(_USE_POTS_) ---*/

#if defined(__linux__) || defined(AR7_FON2)
	HandleExternalTonAnalog();
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

    for(Slot =0; Slot < maxSlots; Slot++) {
#if defined(BT_ACCESS)
        if (StateSL_Analog[Slot] == BT_CODEC_ONHOOK) {

            if (RingFaktor_Analog[Slot] != 0) { 
                if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)RingTIME) {
                    TimerRing[Slot] = Timer;
                    switch (RingCount[Slot]) {
                    case 1:
                        BT_Telefon_Ring(Slot, (RingFaktor_Analog[Slot] & RINGEXTERN) ? 1 : 2, (unsigned char*)CLIPNumber[Slot],(unsigned char*)V23CLIPTime[Slot]);
                        BT_Telefon_Set_Tone(Slot, (CODEC_TGLOOP | CODEC_TG1ON)); 
                        RingCount[Slot]++;
                        break;
                    case 6:
                        BT_Telefon_Set_Tone(Slot, 0); 
                        RingCount[Slot]++;
                        break;
                    case 20:
                        if (*CountryAddrPtr != _COUNTRY_GB_) { /* Fuer GB Pause um 1s kuerzen -> 3s */
                            RingCount[Slot]++;
                            break;
                        }
                    case 25: /* Intern/Extern lange Pause 4s Ende [(20-1)* 0,2s] / Fuer GB Pause 3s Ende [(15-1)* 0,2s] */
                        if (*CountryAddrPtr == _COUNTRY_OEST_) {
                            RingCount[Slot]++;
                            break;
                        }
                    case 30: /* Intern/Extern lange Pause 5s Ende [(25-1)* 0,2s] fuer Oestereich */
                        if (RingCycleCount[Slot]) {
                            RingCycleCount[Slot]--;
                            RingCount[Slot] = 1; /* Neustart*/
                            break;
                        }
                    case 0: /* Klingeln ausschalten */
                        TimerSL[Slot] = 1;
                        break;
                    default:
                        RingCount[Slot]++;
                    }
                }
            } else if (RingCount[Slot]) {
                TimerSL[Slot] = 1;
            }
            if (TimerSL[Slot]) {
                RingFaktor_Analog[Slot] = 0;
                RingCount[Slot] = 0;
                RingCycleCount[Slot] = 0;
                FLASH_Analog[Slot] = 0;
                DigitT_Analog[Slot] = 0;
                if (SlotTon_Analog[Slot] != UMLEITUNG) {
                    SlotTon_Analog[Slot] = OFF;
                }
                TimerSL[Slot] = 0;
                BT_Telefon_Set_Tone(Slot, 0); 
                BT_Telefon_Ring(Slot, 0, NULL, NULL);
            } 
            Codec_SetAndHoldState(Slot, CODEC_POWERDOWN, CODEC_PCMLOOP);
        } else if (StateSL_Analog[Slot] == BT_CODEC_OFFHOOK) {
            if (TimerSL[Slot] == 0) {
                if (RingFaktor_Analog[Slot]) {
                    BT_Telefon_Connected(Slot);
                    RingFaktor_Analog[Slot] = 0;
                }
                RingCount[Slot] = 0;
                FLASH_Analog[Slot] = 0;
                DigitT_Analog[Slot] = 0;
                if (SlotTon_Analog[Slot] != UMLEITUNG) {
                    SlotTon_Analog[Slot] = OFF;
                }
                TimerSL[Slot] = (Timer | 1);
            } else if ((unsigned int)((Timer + 1) - TimerSL[Slot]) > (unsigned int)ONOFFHOOKTIME) {
                if ((FLASH_Analog[Slot] == 0) && (DigitT_Analog[Slot] == 0)) {
                    char i = BT_Telefon_GetDTMF(Slot);
                    if (i == -1) {
                        FLASH_Analog[Slot] = 1; 
                        TimerSL[Slot] = (Timer | 1); /* alle Weiteren Ziffern verzögern! */
                    } else if (i != 0) {
                        DigitT_Analog[Slot] = i;
                    }
                }
                if ((SlotTon_Analog[Slot] == BESETZT) && (BesetztCount[Slot]>=30)) {
                    StateSL_Analog[Slot] = BT_CODEC_ONHOOK;
                } else goto HandleTon;
            }
        } else
#endif /*--- #if defined(BT_ACCESS) ---*/
        {
          if (Change_HOOK_State & (1<<Slot)) TimerSL[Slot] = Timer;    /* Hookstate hat sich geaendert */
          if ((HOOK_State & (1<<Slot)) == 0) {
            if (StateSL_Analog[Slot] > ONHOOK) { /* OFFHOOK to ONHOOK Pending */                     
                if ((unsigned int)(Timer - TimerSL[Slot]) > (unsigned int)Off2OnHookmin[Slot]) {
                    Codec_SetStatusLED(LEDBit[Slot], FALSE);
                    Codec_SetAndHoldState(Slot, CODEC_POWERDOWN, CODEC_PCMLOOP); /* Powerdown: PCMLOOP bleibt bestehen */
                    RingFaktor_Analog[Slot] = 0;                               /* verhindert Klingeln auf jeden Fall */
                    RingCount[Slot] = 0;
                    StateSL_Analog[Slot] = ONHOOK;                      /* On Hook      */
                    if (*CountryAddrPtr == _COUNTRY_NL_) {
                        PolChangeIfConnect[Slot] = FALSE;
                    }
                }
                else if ((FLASH_Analog[Slot] == 0) || 
                         ((FLASH_Analog[Slot] == -2) && ((unsigned int)(Timer - TimerFLASH[Slot]) > 500))) { /* No Flash for 500 ms! */
                    Codec_GetDTMF(Slot);                                /* evt. DTMF vor Flash loeschen */
                    FLASH_Analog[Slot] = -1;                            /* posible Flash */
                    TimerFLASH[Slot] = Timer;
                }
#if defined(_V23CLIP_)
                if (V23CLIPState[Slot] == V23_CLIP_ETS_OFFHOOK) {
                    if (RingerSlot == Slot) RingerSlot = -1;
                    Codec_V23Sendstop((char)Slot);
                    Codec_SetDTMF_TGS(Slot, 0); /* TG's auf normale Freq's */
                    V23CLIPState[Slot] = V23_CLIP_NO;
                }
#endif /*#if defined(_V23CLIP_)*/
            } else {      /* ONHOOK State */
#ifdef _DTMF_CLIP_
                if (CLIPState[Slot]) {
                    Analog_CLIPSlot(Slot);
                }
                if (CLIPState[Slot]==0)
#endif /*_DTMF_CLIP_*/
                if (Analog_RingSlot(Slot) == 0) { /* alle RingTIME ms kommen wir hier bei RINOFF heraus */
                    /* Powerdown: PCMLOOP bleibt mit blinkender LED bestehen */
                    if ((LEDBit[Slot]) && Codec_TestState(Slot, CODEC_PCMLOOP)) {
                        Codec_SetStatusLED(LEDBit[Slot], (char)((RingTrip[Slot]++) & 0x01));
                    }
                }
            };
          } else {
            if (StateSL_Analog[Slot] >= NOSLIC) {
                if ((unsigned int)(Timer - TimerRing[Slot]) > (unsigned int)RingTIME) {
                    TimerRing[Slot] = Timer;
                    /* Powerdown: PCMLOOP bleibt mit blinkender LED bestehen */
                    if ((LEDBit[Slot]) && Codec_TestState(Slot, CODEC_PCMLOOP)) {
                        Codec_SetStatusLED(LEDBit[Slot], (char)((RingTrip[Slot]++) & 0x01));
                    }
                    Codec_SetAndHoldState(Slot, CODEC_POWERDOWN, CODEC_PCMLOOP);
                }
            }
            else if (StateSL_Analog[Slot] == ONHOOK) { /* ONHOOK to OFFHOOK */
                if ((RingerSlot==Slot) && (RingTrip[Slot] == 0)) {
                    RingTrip[Slot]++;
                    Codec_SetStatusLED(LEDBit[Slot], FALSE);
                    /* Ring offhook pending: POLREV & PCMLOOP bleibt bestehen */
                    /*--- Codec_SetAndHoldState(Slot, (CODEC_POWERDOWN | CODEC_RING), (CODEC_POLREV | CODEC_PCMLOOP)); ---*/
                    Codec_SetAndHoldState(Slot, (CODEC_POWERUP), (CODEC_POLREV | CODEC_PCMLOOP));
                }
                else if ((unsigned int)(Timer - TimerSL[Slot]) > (unsigned int)ONOFFHOOKTIME) {
                    Codec_SetStatusLED(LEDBit[Slot], TRUE);
                    if (SlotTon_Analog[Slot] != UMLEITUNG) {
                        SlotTon_Analog[Slot] = OFF;
                        /* PU + LED: PCMLOOP bleibt bestehen, POLREV nur wenn Flag gesetzt */
                        Codec_SetAndHoldState(Slot,
                                              (CODEC_POWERUP),
                                              (PolChangeIfConnect[Slot] ? (CODEC_POLREV | CODEC_PCMLOOP) : CODEC_PCMLOOP));
                    } else {
                        Codec_SetState(Slot, (CODEC_POWERUP | CODEC_PCMLOOP | CODEC_RXOFF));
                    }

#if defined(_V23CLIP_)
                    if (V23CLIPState[Slot] != V23_CLIP_NO) {
                        Codec_V23Sendstop((char)Slot);
                        if (V23CLIPState[Slot] == V23_CLIP_ETS_612c) {
                            Codec_SetDTMF_TGS(Slot, 0); /* TG's auf normale Freq's */
                        }
                        V23CLIPState[Slot] = V23_CLIP_NO;
                    };
#endif /*#if defined(_V23CLIP_)*/
#ifdef _DTMF_CLIP_
                    if (CLIPState[Slot]) {
                        CLIPState[Slot] = 0;
                        Codec_SetDTMF_TGS(Slot,0);      /* TG's auf normale Freq's */
                    };
#endif /*_DTMF_CLIP_*/

                    if (RingerSlot==Slot) {
                        RingerSlot = -1;
                    }
                    if (RingFaktor_Analog[Slot]) {
                        RingFaktor_Analog[Slot] = 0;
                        IWF_RXOff[Slot] = 0;            /* Ausschalten des RX nicht notwendig */
                    }
                    else {
                        IWF_RXOff[Slot] = R_OffDigits;   /* bei ersten R_OffDigits wird RX fuer DialTononTIME abgeschalten */
                    };
                    
                    FLASH_Analog[Slot] = -2;                    /* No Flash for 500 ms! */
                    TimerFLASH[Slot] = Timer;
                    DigitP_Analog[Slot] = 0;
                    DigitT_Analog[Slot] = 0;

                    if (ChargeSum[Slot] != 0) {
                        ChargeTimer[Slot] = (unsigned int)(Timer + 500); /* Telefon 500 ms Zeit geben */
                    }
                    StateSL_Analog[Slot] = OFFHOOK;            /* Off Hook */          

                };
            }
            else { /* OFFHOOK State */
                if (FLASH_Analog[Slot] == -1) {    /* Flash and IWF Digit Generating */
#if defined(__linux__) && defined(_USE_DUSLIC_)
					extern unsigned int LastSBC_Indication; 
                    if ((DigitP_Analog[Slot] >= 0) && /* wenn nicht gerade Impulswahl */
                    	((unsigned int)((Timer + 10 /*sicherheitshalber, falls irq zwischen kam*/) - LastSBC_Indication) < 100U)) {
						DebugPrintf("Slot%d: FLASH %d ignored\n\r\n\r",Slot, (unsigned int)(Timer - TimerFLASH[Slot])); 
						FLASH_Analog[Slot] = 0;
					} else
#endif
                    if ((unsigned int)(Timer - TimerFLASH[Slot]) > DialimpulsTIME_DEF) {  
                        /*--- (unsigned int)((*CountryAddrPtr == _COUNTRY_ESPAN_) ? DialimpulsTIME_ESPAN : DialimpulsTIME_DEF) ---*/
                        /* Zeit seit letztem Flash zu lang für IWF-Digit */
                        if (DigitP_Analog[Slot] < 0) {
                            if ((unsigned int)(Timer - TimerFLASH[Slot]) > DialimpulsTIME_ESPAN) {  
                                DigitP_Analog[Slot] = 0;         /* Zu langer Impuls -> FLASH */
                                goto IsFlash;
                            } else {
                                DigitP_Analog[Slot]--;
                                FLASH_Analog[Slot] = 0;
                            }
                        } else {
IsFlash:
                            if ((unsigned int)(Timer - TimerSL[Slot]) >= (unsigned int)FLASHpauseTIME) {
                                /* Stellt sicher, dass beim aulegen kein Flash signalisiert wird */
                                IWF_RXOff[Slot] = R_OffDigits;
                                FLASH_Analog[Slot] = 1;
                            }
                       }
                    }
                    else if ((unsigned int)(Timer - TimerFLASH[Slot]) >= (unsigned int)DialimpulsminTIME) {
                        /* Zeit seit letztem Flash entspricht Impuls fuer IWF-Digit */
                        if (DigitP_Analog[Slot] >= 0) {
                            DigitP_Analog[Slot] = -1;
                            if (IWF_RXOff[Slot] > 0) {
                                if (Codec_TestState(Slot, CODEC_RXOFF)) { /* Wenn RXOFF schon gesetzt, dann nicht veraendern */
                                    IWF_RXOff[Slot] = 0;
                                } else {
                                    Codec_AddState(Slot, CODEC_RXOFF);
                                    IWF_RXOff[Slot] = (char)(-IWF_RXOff[Slot]);
                                };
                            };
                        }
                        else DigitP_Analog[Slot]--;
                        FLASH_Analog[Slot] = 0;
                    }
                    else FLASH_Analog[Slot] = 0;
                }
                else {
                    int i;
                    if ((DigitP_Analog[Slot] < 0) && ((unsigned int)(Timer - TimerSL[Slot]) >= (unsigned int)DialpauseTIME)) {
                        DigitP_Analog[Slot] = (char)(-DigitP_Analog[Slot]);
                    }
                    else if ((IWF_RXOff[Slot] < 0) &&
                             ((unsigned int)(Timer - TimerFLASH[Slot]) > (unsigned int)DialTononTIME)) { 

                        Codec_ClearState(Slot, CODEC_RXOFF);
                        IWF_RXOff[Slot] = (char)(-IWF_RXOff[Slot] - 1);
                    }
#if defined(_V23CLIP_)
                    if (V23CLIPState[Slot] != V23_CLIP_ETS_OFFHOOK)
#endif /*#if defined(_V23CLIP_)*/
                        if ((i = Codec_GetDTMF(Slot)) != 0) {
                        DigitT_Analog[Slot] = (BYTE)i;
                    }
                };
                if (ChargeSum[Slot]) {
                    ChargePulse(Slot);
                }
#if defined(_V23CLIP_)
                #define TIME_CLIPOH_INIT                (TIME_CLIPOH_DT_AS_START - 100/* T10 0-150ms; S100 wenigstens 100ms */)
                #define TIME_CLIPOH_DT_AS_START         800
#if defined(_FPGA_)
                #define DURATION_CLIPOH_DT_AS           100 /* 80ms +-5ms */
#else
                #define DURATION_CLIPOH_DT_AS           80 /* 80ms +-5ms */
#endif
                #define TIME_CLIPOH_DT_AS_STOP          (TIME_CLIPOH_DT_AS_START + DURATION_CLIPOH_DT_AS)
                #define DURATION_CLIPOH_DT_AS_TIMEOUT   160 /* T14 160ms +-5ms */
                #define TIME_CLIPOH_DT_AS_TIMEOUT       (TIME_CLIPOH_DT_AS_STOP + DURATION_CLIPOH_DT_AS_TIMEOUT)
                #define DURATION_CLIPOH_DT_AS_TO_FSK     60 /* T12 55 ms - 200 ms !!!kleiner als Timeout wählen !!! */
                #define DURATION_CLIPOH_FSK_TO_SPEECH    50 /* T13 40 ms - 120 ms */
                if (V23CLIPState[Slot] == V23_CLIP_ETS_OFFHOOK) {
                    if (TimerRing[Slot] == 0) {
                        if (RingerSlot == -1) {
                            RingerSlot = (char)Slot;
                            TimerRing[Slot] = Timer;
							TonCount[Slot] = 0;
                        }
                    } else if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)(TIME_CLIPOH_DT_AS_TIMEOUT)) {
                        if (Codec_TestState(Slot, CODEC_V23)) {
                            if (RingerSlot == Slot) {
                                TonCount[Slot] = 0;
                                Codec_V23Sendstart(Slot, BuildCLIPmsg(&(V23CLIPTime[Slot][4]), &(CLIPNumber[Slot][0]), &(V23CLIPName[Slot][0])), TRUE);
                                RingerSlot = -1;
                            } else if (TonCount[Slot] == 0) {
                                if (Codec_V23Sendrunning(Slot) == 0) {
                                    TonCount[Slot] = (BYTE)Timer;
                                }
                            } else if ((BYTE)(Timer - TonCount[Slot]) >= DURATION_CLIPOH_FSK_TO_SPEECH) {
                                TonCount[Slot] = 0;
                                Codec_SetAndHoldState(Slot, (CODEC_POWERUP), (CODEC_POLREV));
                                V23CLIPState[Slot] = V23_CLIP_NO;
                            }
                        } else {
                            if (RingerSlot == Slot) RingerSlot = -1;
                            Codec_SetAndHoldState(Slot, (CODEC_POWERUP), (CODEC_POLREV));
                            V23CLIPState[Slot] = V23_CLIP_NO;
                        }
                    } else if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)(TIME_CLIPOH_DT_AS_STOP)) {
                        if (TonCount[Slot]) {
							TonCount[Slot] = 0;
                            Codec_SetDTMF_TGS(Slot, 0); /* TG's auf normale Freq's */
                        } else if (Codec_TestState(Slot, CODEC_V23) == 0) {
                            if (Codec_GetDTMF(Slot) == 16) {
                                Codec_SetAndHoldState(Slot, (CODEC_POWERUP | CODEC_CLIP | CODEC_V23 | CODEC_RXOFF), (CODEC_POLREV));
                                if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)(TIME_CLIPOH_DT_AS_TIMEOUT - DURATION_CLIPOH_DT_AS_TO_FSK)) {
                                    TimerRing[Slot] += DURATION_CLIPOH_DT_AS_TO_FSK; /* min. 55 ms,  max. 200 ms bis zum begin der FSK */
                                }
                            }
                        }
                    } else if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)(TIME_CLIPOH_DT_AS_START)) {
                        if (TonCount[Slot] == 0) {
							if ( DTMF_BUSY == Codec_SetDTMF_TGS(Slot,'T')) /*TG auf Alert Ton 2130Hz/2750Hz vorbereiten*/
								TimerRing[Slot] += 50;  /* wird das nächste Mal in ca. 50 ms aufufen -> Korrektur für nachfolgende Zeiten */ 
							else
								TonCount[Slot] = 1;
                        }
                    } else if ((unsigned int)(Timer - TimerRing[Slot]) >= (unsigned int)(TIME_CLIPOH_INIT)) {
                        if (Codec_TestState(Slot, CODEC_RXOFF) == 0) {
                                Codec_SetAndHoldState(Slot, (CODEC_POWERUP | CODEC_CLIP | CODEC_RXOFF), (CODEC_POLREV));
                        }
                    }

                } else
#endif /*#if defined(_V23CLIP_)*/
                {
#if defined(BT_ACCESS)
HandleTon:
#endif /*--- #if defined(BT_ACCESS) ---*/
                    switch(SlotTon_Analog[Slot]) {
                    case OFF:
                        Codec_ClearState(Slot, (
#if defined(CODEC_TONE_WAKEUP)
                                    CODEC_TONE_WAKEUP |
#endif/*--- #if defined(CODEC_TONE_WAKEUP) ---*/
                                    CODEC_TG1ON_TG2ON | CODEC_LMR));
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        break;
                    case TONON:
                    case UMLEITUNGINT:
                    case FREI:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_Frei(Slot);
                        break;
                    case RINGTONE:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TG1ON_TG2ON | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_ALERT);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_TogleTone(Slot, RingTonOffTIME, RingTonTIME);
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
                        break;
                    case POSQUIT:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        if (*CountryAddrPtr == _COUNTRY_NL_) {
                            Analog_TogleTone(Slot, PosQuitNLToneOffTIME, PosQuitNLToneTIME);
                        } else {
                            Analog_TogleTone(Slot, PosQuitToneOffTIME, PosQuitToneTIME);
                        }
                        break;
                    case POSQUIT_HN:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_POSQUIT_HN);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
						Analog_TogleTone(Slot, PosQuitToneOffTIME, PosQuitToneTIME);
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
                        break;
                    case NEGQUIT:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_TogleTone(Slot, NegQuitToneOffTIME, NegQuitToneTIME);
                        break;
                    case NEGQUIT_HN:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_NEGQUIT_HN);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_TogleTone(Slot, NegQuitToneOffTIME, NegQuitToneTIME);
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
                        break;
                    case UMLEITUNG:
                    case BESETZT:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TG1ON_TG2ON | CODEC_TONE_MOH | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_BUSY);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_TogleTone(Slot, BesetztTonOffTIME, BesetztTonTIME);
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
                        break;
                    case WAKEUP_TONE:
#if defined(AR7_FON2)
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TG1ON_TG2ON | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_ALERT);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_TogleTone(Slot, RingTonOffTIME, RingTonTIME);
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
#else/*--- #if defined(AR7_FON2) ---*/
#if defined(CODEC_TONE_WAKEUP)
						Codec_ClearState(Slot, (CODEC_TG1ON_TG2ON | CODEC_TONE_MOH | CODEC_TONE_ALERT | CODEC_TONE_BUSY | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_WAKEUP);
#endif/*--- #if defined(CODEC_TONE_WAKEUP) ---*/
#endif/*--- #else ---*//*--- #if defined(AR7_FON2) ---*/
                        break;    
                    case ANKLOPFEN:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_AnklopfTone(Slot, MaxAnklopfCount, MaxAnklopfCount);
                        break;
                    case CWINT:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_AnklopfTone(Slot, MaxAnklopfCountInt, MaxAnklopfCountInt);
                        break;
                    case CWONCE:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_AnklopfTone(Slot, MaxAnklopfCountInt, 1);
                        break;
                    case LEVELMETER0:
                    case LEVELMETER1:
                    case LEVELMETER2:
                    case LEVELMETER3:
                    case LEVELMETER4:
                    case LEVELMETER5:
                    case LEVELMETER6:
                    case LEVELMETER7:
                    case LEVELMETER8:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TONE_MOH | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
#endif /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_Levelmeter(Slot, (SlotTon_Analog[Slot] - LEVELMETER0));
                        break;
                    case MOH_TONE:
#if defined(CODEC_TONE_MOH)
						Codec_ClearState(Slot, (CODEC_TONE_WAKEUP | CODEC_TG1ON_TG2ON | CODEC_TONE_BUSY | CODEC_TONE_ALERT | CODEC_TONE_POSQUIT_HN | CODEC_TONE_NEGQUIT_HN));
						Codec_AddState(Slot, CODEC_TONE_MOH);
#else /*--- #if defined(CODEC_TONE_MOH) ---*/
                        Analog_MOH_Tone(Slot, 250); 
#endif /*--- #else ---*/ /*--- #if defined(CODEC_TONE_MOH) ---*/
                    default:
                        break;
                    };
#if defined(BT_ACCESS)
                    if (StateSL_Analog[Slot] == BT_CODEC_OFFHOOK) {
                        if (V23CLIPState[Slot] == V23_CLIP_ETS_OFFHOOK) {
                            V23CLIPState[Slot] = V23_CLIP_NO;
                            BT_Telefon_Ring(Slot, 3, (unsigned char*)CLIPNumber[Slot], (unsigned char*)V23CLIPTime[Slot]);
                        }
                        BT_Telefon_Set_Tone(Slot, CODEC_State[Slot] & (CODEC_TGLOOP | CODEC_TG1ON_TG2ON)); 
                    }
#endif /*--- #if defined(BT_ACCESS) ---*/
                }
            }
          }
        }
        Codec_ChangeState(Slot, CODEC_State[Slot]);
    } /* for */
}  
      
/****************************************************************************
 * RingSlotAnalog     
 ****************************************************************************/
#if defined(_M_I86)
#pragma warning(disable:4100)
#endif /*--- #if defined(_M_I86) ---*/
void RingSlotAnalog(char Slot, unsigned char Faktor, char _far *Number, char _far *Time, char _far *Name)
{
    _disable();
    if (StateSL_Analog[(int)Slot] == ONHOOK) {
        TimerRing[(int)Slot] = 0;
        if (Faktor == 0) {
#if defined(_DTMF_CLIP_)
            if (CLIPState[(int)Slot]) {
                CLIPState[(int)Slot] = 24;
            };
#endif /*defined(_DTMF_CLIP_)*/
            RingCycleCount[(int)Slot] = 0;
            RingCount[(int)Slot] = 0;
            _enable();
            return;
        }
        RingFaktor_Analog[(int)Slot] = Faktor;
        /* (Faktor == 32) --> 15 s Extern (3x) Klingeln 1s */
        /* (Faktor == 2)  --> 15 s Intern (3x) Klingeln 1s */
        RingCycleCount[(int)Slot] = (BYTE)((*CountryAddrPtr == _COUNTRY_GB_) ? 
                                        (((Faktor == 2) || (Faktor == 32)) ? MaxRingCount3_GB  : MaxRingCount_GB) : 
                                        (((Faktor == 2) || (Faktor == 32)) ? MaxRingCount3_DEF : MaxRingCount_DEF)); 
        RingCount[(int)Slot] = 1; /* Neustart*/
#if defined(_DTMF_CLIP_) || defined(_V23CLIP_)
        if (Number) {
            if (
#if defined(_DTMF_CLIP_)
                (CLIPState[(int)Slot]==0)
#endif /*defined(_DTMF_CLIP_)*/
#if defined(_V23CLIP_)
#if defined(_DTMF_CLIP_)
                &&
#endif /*defined(_DTMF_CLIP_)*/
                (V23CLIPState[(int)Slot] == V23_CLIP_NO)
#endif /*defined(_V23CLIP_)*/
                ) {
                _fstrncpy(CLIPNumber[(int)Slot],Number,31);
#if defined(_V23CLIP_)
                if (Time) {
                    _fmemcpy(V23CLIPTime[(int)Slot],Time,12);
                    V23CLIPTime[(int)Slot][12] = 0;
                } else {
                    memset(V23CLIPTime[(int)Slot],0,13);
                }
                if (Name) {
                    _fmemcpy(V23CLIPName[(int)Slot],Name,33);
                    V23CLIPName[(int)Slot][32] = 0;
                } else {
                    memset(V23CLIPName[(int)Slot],0,33);
                }
#endif /*defined(_V23CLIP_)*/
                switch (*CountryAddrPtr) {
#if defined(_DTMF_CLIP_)
                case _COUNTRY_NL_:
                    /* bei NL kein V23 */
                    if (CLIPNumber[(int)Slot][0] == 'D') {
                        strcpy(&(CLIPNumber[(int)Slot][1]),"0000000000");
                    }
                    CLIPIndex[(int)Slot] = 0;
                    CLIPState[(int)Slot] = 1;
                    break;
                case _COUNTRY_DK_:
#if defined(_V23CLIP_)
                    V23CLIPState[(int)Slot] = V23_CLIP_ETS_611;
#endif /*defined(_V23CLIP_)*/
                    CLIPIndex[(int)Slot] = 0;
                    CLIPState[(int)Slot] = 1;
                break;
#endif /*defined(_DTMF_CLIP_)*/
#if defined(_V23CLIP_)
                case _COUNTRY_ESPAN_:
            	case _COUNTRY_HUN_:
                    V23CLIPState[(int)Slot] = V23_CLIP_ETS_612b;
                    break;
                case _COUNTRY_GB_:
                    V23CLIPState[(int)Slot] = V23_CLIP_ETS_612c;
                    break;
                default:
                    V23CLIPState[(int)Slot] = V23_CLIP_ETS_611;
                    break;
#endif /*defined(_V23CLIP_)*/
                }
            }
        }
#endif /*defined(_DTMF_CLIP_) || defined(_V23CLIP_)*/
#if defined(BT_ACCESS)
    } else if (StateSL_Analog[(int)Slot] == BT_CODEC_ONHOOK) {
        TimerRing[(int)Slot] = 0;
        if (Faktor == 0) {
            RingCycleCount[(int)Slot] = 0;
            RingCount[(int)Slot] = 0;
        } else {
            if (Number) {
                strncpy(CLIPNumber[(int)Slot],Number,31);
            } else {
                CLIPNumber[(int)Slot][0] = 0;
            }
            if (Time) {
                _fmemcpy(V23CLIPTime[(int)Slot],Time,12);
                V23CLIPTime[(int)Slot][12] = 0;
            } else {
                memset(V23CLIPTime[(int)Slot],0,13);
            }
			if (Name) {
				_fmemcpy(V23CLIPName[(int)Slot],Name,33);
				V23CLIPName[(int)Slot][32] = 0;
			} else {
				memset(V23CLIPName[(int)Slot],0,33);
			}
            RingFaktor_Analog[(int)Slot] = Faktor;
            /* (Faktor == 32) --> 15 s Extern (3x) Klingeln 1s */
            /* (Faktor == 2)  --> 15 s Intern (3x) Klingeln 1s */
            RingCycleCount[(int)Slot] = (BYTE)(((Faktor == 2) || (Faktor == 32)) ? MaxRingCount3_DEF : MaxRingCount_DEF);
            RingCount[(int)Slot] = 1;
        }
#endif /*--- #if defined(BT_ACCESS) ---*/
    }
    _enable();
}
#if defined(_M_I86)
#pragma warning(default:4100)
#endif /*--- #if defined(_M_I86) ---*/

/****************************************************************************
 * SetSlotTonAnalog(Slot, Ton, char _far *Number, char _far *Time)     
 ****************************************************************************/
void SetSlotTonAnalog(char Slot,char Value, char _far *Number, char _far *Time, char _far *Name) {
    _disable();
    if (Value == UMLEITUNG) {
        Codec_AddState(Slot, (CODEC_PCMLOOP | CODEC_RXOFF));
    } else if (Codec_TestState(Slot, CODEC_PCMLOOP)) {
        Codec_SetStatusLED(LEDBit[(int)Slot], FALSE);
        Codec_ClearState(Slot, (CODEC_PCMLOOP | CODEC_RXOFF));
    }
#if defined(BT_ACCESS)
    if (StateSL_Analog[(int)Slot] == BT_CODEC_OFFHOOK) {
        if ((Value == ANKLOPFEN) || (Value == CWONCE) || (Value == CWINT)) {
            if (Number) {
                strncpy(CLIPNumber[(int)Slot],Number,31);
            } else {
                CLIPNumber[(int)Slot][0] = 0;
            }
            if (Time) {
                _fmemcpy(V23CLIPTime[(int)Slot],Time,12);
                V23CLIPTime[(int)Slot][12] = 0;
            } else {
                memset(V23CLIPTime[(int)Slot],0,13);
            }
			if (Name) {
				_fmemcpy(V23CLIPName[(int)Slot],Name,33);
				V23CLIPName[(int)Slot][32] = 0;
			} else {
				memset(V23CLIPName[(int)Slot],0,33);
			}
            V23CLIPState[(int)Slot] = V23_CLIP_ETS_OFFHOOK;
        }
    }
#if defined(_V23CLIP_)
	 else 
#endif /*defined(_V23CLIP_)*/
#endif /*--- #if defined(BT_ACCESS) ---*/
#if defined(_V23CLIP_)
    if ((Number) && (Number[0] != 'Z') &&
        ((Value == ANKLOPFEN) || (Value == CWONCE) || (Value == CWINT))) {
        switch (*CountryAddrPtr) {
        case _COUNTRY_NL_:
        case _COUNTRY_DK_:
        break;
        default:
            TimerRing[(int)Slot] = 0;
            V23CLIPState[(int)Slot] = V23_CLIP_ETS_OFFHOOK;
            _fstrncpy(CLIPNumber[(int)Slot],Number,31);
            if (Time) {
                _fmemcpy(V23CLIPTime[(int)Slot],Time,12);
                V23CLIPTime[(int)Slot][12] = 0;
            } else {
                memset(V23CLIPTime[(int)Slot],0,13);
            }
			if (Name) {
				_fmemcpy(V23CLIPName[(int)Slot],Name,33);
				V23CLIPName[(int)Slot][32] = 0;
			} else {
				memset(V23CLIPName[(int)Slot],0,33);
			}
            break;
        }
    }
#else /*defined(_V23CLIP_)*/
    Number = Number;
    Time = Time;
#endif /*--- #else ---*/ /*defined(_V23CLIP_)*/
    SlotTon_Analog[(int)Slot] = (char)Value;
    TonCount[(int)Slot] = 0;
    BesetztCount[(int)Slot] = 0;
    _enable();
}

/****************************************************************************
 * Set the Receive and Transmission Time Slot     
 ****************************************************************************/
void Set_TimeslotAnalog(char Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot)
{
    Codec_Set_Timeslot( Slot, R1_Timeslot, X1_Timeslot, R2_Timeslot, X2_Timeslot);
	if (Slot >= maxSlots) return;
#if defined(BT_ACCESS)
    if (SlotTon_Analog[(int)Slot] != UMLEITUNG) {
        if (StateSL_Analog[(int)Slot] == BT_CODEC_ONHOOK) {
            BT_Telefon_SetTimeSlot(Slot, R1_Timeslot, X1_Timeslot);
        } else if (StateSL_Analog[(int)Slot] == BT_CODEC_OFFHOOK) {
            BT_Telefon_SetTimeSlot(Slot, R1_Timeslot, X1_Timeslot);
            /*--- if ( ((((BYTE)(X1_Timeslot ^ 0x80)) == (BYTE)Slot) && (((BYTE)(R1_Timeslot ^ 0x80)) < (BYTE)maxSlots)) || ---*/ /*interne Verb.*/
                 /*--- ((((BYTE)X1_Timeslot) <= 1) && (X1_Timeslot == R1_Timeslot))) ---*/ /*externe Verbindung*/
            if (X1_Timeslot != -1) 
            {
                BT_Telefon_Connected(Slot);
            }
        }
    }
#endif /*--- #if defined(BT_ACCESS) ---*/
    if (PolChangeIfConnect[(int)Slot]) {
        _disable();
        if (StateSL_Analog[(int)Slot] == OFFHOOK) {
            if ( ((((BYTE)(X1_Timeslot ^ 0x80)) == (BYTE)Slot) && (((BYTE)(R1_Timeslot ^ 0x80)) < (BYTE)maxSlots)) || /*interne Verb.*/
                 ((((BYTE)X1_Timeslot) <= (BYTE)0x7F) && (X1_Timeslot == R1_Timeslot)) /*externe Verbindung*/
                )
            {
                Codec_AddState(Slot, CODEC_POLREV);
            } else {
                Codec_ClearState(Slot, CODEC_POLREV);
            }
        }
        _enable();
    }

}

/****************************************************************************
 ****************************************************************************/
void ChargeSlotAnalog(char Slot, unsigned short chargesum)
{
    if (*CountryAddrPtr == _COUNTRY_NL_) {
        PolChangeIfConnect[(int)Slot] = TRUE;
    } else {
        /* gebühren impuls(e) */
        if (ChargeSum[(int)Slot] == 0) {
            ChargeTimer[(int)Slot] = (unsigned int)clock();
        }
        ChargeSum[(int)Slot] += chargesum;
    }
}

/****************************************************************************
 * Set Slot on IC Time Slot and init Goerzel    
 ****************************************************************************/
#ifdef GOERZEL
unsigned int Set_DTMFAnalog(char Slot)
{
}

/****************************************************************************
 * Free Slot from IC Time Slot and free Goerzel    
 ****************************************************************************/
void Free_DTMFAnalog(char Slot)
{
}
#endif

/****************************************************************************
 * SetFLASHTimeAnalog    
 ****************************************************************************/
void SetFLASHTimeAnalog(char Slot, unsigned short FlashTime) {
    Off2OnHookmin[(int)Slot] = FlashTime;
#if defined(_USE_FPGA_) 
	if (Slot == (maxSlots-1)) {
        Set_POTS_ForceEC_FPGA(0, (unsigned)((FlashTime == 850) ? 0 : 1));
    }
#endif/*--- #if defined(_USE_FPGA_)  ---*/
#if defined(AR7_FON2) /* ANTIRAUSCHHACK */
	if (Slot == (maxSlots-1)) {
		if (( GetDeviceVersion() & 0xff ) < 5) {
			POTS_FRX[0] = (unsigned)((FlashTime == 850) ? -1 : 0); /* NLP deaktivieren */
			Set_POTS_FRX_UBIK2_AB(0, POTS_FRX[0]);
		} else { /* NLP deaktivieren */
			POTS_FRX[0] = (unsigned)-1;
		}
	}
#endif /*--- #if defined(AR7_FON2) ---*/
}

#ifdef _STATUS_LED_
/****************************************************************************
 * SetStatusLEDAnalog
 ****************************************************************************/
void SetStatusLEDAnalog(unsigned int StatusLED, char OnOff) {
#if defined( _PC_V24_DATA_ )
    if ((StatusLED & 0x0ff) <= 1) StatusLED = StatusLEDBit[StatusLED & 0x0ff];
    else StatusLED = (StatusLED >> 4) & 0x0f;
#else /*#if defined( _PC_V24_DATA_ )*/
    if (StatusLED == 0xffff) {
        if (OnOff) {
            unsigned int i;
            for (i=0; i<maxSlots; i++) {
                LEDBit[i] = (1<<i);
            }
        }
        else
        {
            memset(&(LEDBit[0]), 0, sizeof(LEDBit));
        }
        OnOff = 0; /*alle LED's aus*/
    } else if ((StatusLED & 0xff00) == 0xff00) {
        StatusLED = (StatusLED >> 4) & 0x0f;
    }
#endif /*#if defined( _PC_V24_DATA_ )*/
    Codec_SetStatusLED(StatusLED,OnOff);
}
#endif /*_STATUS_LED_*/

/****************************************************************************
 ****************************************************************************/
unsigned char __far *GetSlicErrorAnalog(void) {
    return Codec_GetSlicError();
}

#ifdef AnalogDEBUG
/****************************************************************************
 * Read and Print SICOF Register     
 ****************************************************************************/
char __far *ReadRegisterAnalog(void)
{
    return Codec_ReadRegister();
}
#endif

#if defined(_USE_POTS_)
/****************************************************************************
 ****************************************************************************/
#define POTS_RING_POLREV_COUNT 5 
#define POTS_RING_MIN_COUNT (POTS_RING_POLREV_COUNT + 1)
#define POTS_RING_MAX_COUNT (POTS_RING_MIN_COUNT + 700)  /* ca. 7 s */
#define POTS_RING_MAX_COUNT_DK (POTS_RING_MIN_COUNT + 1000)  /* ca. 10 s */
#define POTS_CLIP_START_TIME 20 
#define POTS_CLIP_PERIOD_TIME (POTS_CLIP_START_TIME + 500) /* ca. 5 s */
#define POTS_CLIP_END_TIME (POTS_CLIP_PERIOD_TIME + 20) /* ca. 200ms */

/****************************************************************************
 ****************************************************************************/
#define POTS_OFFHOOK_COUNT 100 /**/
#define POTS_OFFHOOK_PRELL_COUNT (POTS_OFFHOOK_COUNT + 100) /* erst nach 2s überprüfen */
#define POTS_OFFHOOK_2_ONHOOK_COUNT (POTS_OFFHOOK_PRELL_COUNT + 100) /* ca. 1000 ms wenigstens auflegen */

/****************************************************************************
 ****************************************************************************/
#if defined(AR7_FON2)
	#define Send_POTS_EstablishConf(slot, Cause) {POTS_CauseSlot[slot] = Cause;};
	/* D3_Handler macht Connect_IND */
	#define Send_POTS_IncomingInd_WithoutNumber(slot) {POTS_NumberSlot[slot] = "U";};
	/* D3_Handler startet FSK/DTMF-Erkennung und macht Connect_IND auch bei Timeout */
	#define Send_POTS_IncomingInd_TestforNumber(slot) ISACSX_Setmode(CHAN_CLIP_RX, BLK_PROTO_CLIP_DETECT, 0);
	/* D3_Handler startet FSK/DTMF-Erkennung und macht ggf. Connect_IND aber nicht bei Timeout */
	#define Send_POTS_TestforNumber(slot) ISACSX_Setmode(CHAN_CLIP_RX, BLK_PROTO_CLIP_DETECT, 0);
	/* CLIP und Busy-Erkennung per ISAC-B_kanal-Kontroller */
	#define Stop_POTS_CLIPandBusyDetect(slot) ISACSX_Setmode(CHAN_CLIP_RX,BLK_PROTO_HDLC, 0);
	#define Start_POTS_BusyDetect(slot) {POTS_ToneDetect[slot] = 0; ISACSX_Setmode(CHAN_CLIP_RX, BLK_PROTO_BUSY_DETECT, 0);};
	#define Get_POTS_Level(slot) (POTS_ToneDetect[slot] >= 32)
	#define Get_POTS_425HZ(slot) (POTS_ToneDetect[slot] == 33)
	#define Get_POTS_CLIP_OH_ALERT(slot) (POTS_ToneDetect[slot] == 34)
	/* CLIP Rx Polling */
void Test_POTS_CLIP(int Slot) {
	if (((unsigned int)Slot) < MaxPotsSlot) for (;;) {
		unsigned int status;
		status = ISACSX_IRStatus(CHAN_CLIP_RX);
		if (status & IRQ_STATUS_RFO) {
			InfoANALOG(("{CLIPOVR}"));	
		}
		if (status & IRQ_STATUS_RPF) {
            if (POTS_OH[Slot] == 0) {
				char * Number;
				Number = Block_RxCLIP(CHAN_CLIP_RX, FifoBase[CHAN_CLIP_RX], FifoSize[CHAN_CLIP_RX]);
				ISACSX_ReleaseRFifo(CHAN_CLIP_RX);
				if (Number != NULL) {
					Stop_POTS_CLIPandBusyDetect(Slot);
                    if (POTS_LastBusyCount[Slot] == POTS_CLIP_END_TIME) {
						if (Number[0] != 0) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RINGOFF -> NEW CALL\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):RINGOFF_NEW", clock(),0);
							POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 1;
Send_POTS_EstablishConf(Slot, 2); /* Release Normal Call Clearing */
							POTS_NumberSlot[Slot] = Number;
						} else {
							POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 2;
						}
                    } else {
						if ((POTS_Ring_IgnoreCount[Slot] >= 5) || (Number[0] != 0)) {
							if (Number[0] == 0) POTS_NumberSlot[Slot] = "U";
							else POTS_NumberSlot[Slot] = Number;
							POTS_LastRingPuls[Slot] = 0;
						}
						POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 1;
					}
				}
            } else if (POTS_OH[Slot] > POTS_OFFHOOK_PRELL_COUNT) {
				if (POTS_ToneDetect[Slot] < 34) {
					int ret = tuut_filter(CHAN_CLIP_RX, FifoBase[CHAN_CLIP_RX], FifoSize[CHAN_CLIP_RX]);
					ISACSX_ReleaseRFifo(CHAN_CLIP_RX);
					if ((POTS_FRX[0] == 0) && (POTS_ToneDetect[Slot] != ret)) {
						if (ret == 0) { /* eine ganze weile ruhe : 12dB runter */
							Set_POTS_FRX_UBIK2_AB(Slot, 2);
						} else if (ret == 8) { /* kurze ruhe : 6dB runter */
							Set_POTS_FRX_UBIK2_AB(Slot, 1);
						} else if (ret > 30) { /* ruhe -> Ton : 12dB hoch */
							Set_POTS_FRX_UBIK2_AB(Slot, 0);
						}
					}
					POTS_ToneDetect[Slot] = ret;
					if (ret == 34) {
						POTS_Ring_IgnoreCount[Slot] = 0;
					}
				} else if (POTS_Ring_IgnoreCount[Slot] == 10) {
					char * Number;
					Number = Block_RxCLIP(CHAN_CLIP_RX, FifoBase[CHAN_CLIP_RX], FifoSize[CHAN_CLIP_RX]);
					ISACSX_ReleaseRFifo(CHAN_CLIP_RX);
					if (Number != NULL) {
						if (Number[0] != 0) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Callwaiting\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):CALLWAITING", clock(),0);
							POTS_NumberSlot[Slot] = Number;
						}
						Codec_Set_POTS_Line(Slot, 7); /* beide Richtungen aktiv schalten */
						POTS_ToneDetect[Slot] = 0;
					}
				} else {
					ISACSX_ReleaseRFifo(CHAN_CLIP_RX);
				}
			} else {
				ISACSX_ReleaseRFifo(CHAN_CLIP_RX);
				POTS_ToneDetect[Slot] = 0;
			}
		} else {
			break;
		}
	}
}
#elif defined(_USE_FPGA_)

	#define Send_POTS_EstablishConf(slot, cause) POTS_EstablishConf(cause)
	/* D3_Handler macht Connect_IND */
	#define Send_POTS_IncomingInd_WithoutNumber(slot) POTS_IncomingInd("U")
	/* D3_Handler startet FSK/DTMF-Erkennung und macht Connect_IND auch bei Timeout */
	#define Send_POTS_IncomingInd_TestforNumber(slot)
	/* D3_Handler startet FSK/DTMF-Erkennung und macht ggf. Connect_IND aber nicht bei Timeout */
	#define Send_POTS_TestforNumber(slot)
	/* CLIP und Busy-Erkennung per ISAC-B_kanal-Kontroller */
	#define Stop_POTS_CLIPandBusyDetect(slot)
	#define Start_POTS_BusyDetect(slot) {POTS_ToneDetect[slot] = 0;};
	#define Get_POTS_Level(slot) (POTS_ToneDetect[slot] >= 32)
	#define Get_POTS_425HZ(slot) (POTS_ToneDetect[slot] == 33)
	#define Get_POTS_CLIP_OH_ALERT(slot) (POTS_ToneDetect[slot] == 34)
	void Test_POTS_CLIP_And_Busy(int Slot, unsigned int Chan, unsigned char *fifo, int len) {
		if (((unsigned int)Slot) < MaxPotsSlot) {
			if (POTS_OH[Slot] == 0) {
                if ((POTS_Ring[Slot] != 0) &&
					(POTS_LastBusyCount[Slot] > POTS_CLIP_START_TIME) && 
                    ((POTS_LastBusyCount[Slot] < POTS_CLIP_PERIOD_TIME) ||
                     (POTS_LastBusyCount[Slot] == POTS_CLIP_END_TIME))
                    ) {
					char * Number;
					Number = Block_RxCLIP(Chan, fifo, len);
					if (Number != NULL) {
						Stop_POTS_CLIPandBusyDetect(Slot);
						if (POTS_LastBusyCount[Slot] == POTS_CLIP_END_TIME) {
							if (Number[0] != 0) {
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RINGOFF -> NEW CALL\r\n", Slot, clock()));
								TraceANALOG("POTS(%d):RINGOFF_NEW", clock(),0);
								POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 1;
Send_POTS_EstablishConf(Slot, 2); /* Release Normal Call Clearing */
								POTS_IncomingInd(Number);
							} else {
								POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 2;
							}
						} else {
							if ((POTS_Ring_IgnoreCount[Slot] >= 5) || (Number[0] != 0)) {
								if (Number[0] == 0) POTS_IncomingInd("U");
								else POTS_IncomingInd(Number);
								POTS_LastRingPuls[Slot] = 0;
							}
							POTS_LastBusyCount[Slot] = POTS_CLIP_PERIOD_TIME + 1;
						}
					}
                }
			} else if (POTS_OH[Slot] > POTS_OFFHOOK_PRELL_COUNT) {
				if (POTS_ToneDetect[Slot] < 34) {
					POTS_ToneDetect[Slot] = tuut_filter(Chan, fifo, len);
#if defined(_USE_FAX_WEICHE_)
					if (POTS_ToneDetect[Slot] == 35) {
						POTS_ToneDetect[Slot] = 32;
						InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): FAX CNG detected\r\n", Slot, clock()));
						POTS_IncomingInd("F");
					} else
#endif /*--- #if defined(_USE_FAX_WEICHE_) ---*/
					if (POTS_ToneDetect[Slot] == 34) {
						POTS_Ring_IgnoreCount[Slot] = 0;
					}
				} else if (POTS_Ring_IgnoreCount[Slot] == 10) {
					char * Number;
					Number = Block_RxCLIP(Chan, fifo, len);
					if (Number != NULL) {
						if (Number[0] != 0) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Callwaiting\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):CALLWAITING", clock(),0);
							POTS_IncomingInd(Number);
						}
						Codec_Set_POTS_Line(Slot, 7); /* beide Richtungen aktiv schalten */
						POTS_ToneDetect[Slot] = 0;
					}
				}
			} else {
				POTS_ToneDetect[Slot] = 0;
			}
		}
	}
#else /*--- #if defined(AR7_FON2) ---*/ /*--- #elif defined(_USE_FPGA_) ---*/
	#define Send_POTS_EstablishConf(slot, cause) POTS_EstablishConf(cause)
	/* D3_Handler macht Connect_IND */
	#define Send_POTS_IncomingInd_WithoutNumber(slot) POTS_IncomingInd("U")
	/* D3_Handler startet FSK/DTMF-Erkennung und macht Connect_IND auch bei Timeout */
	#define Send_POTS_IncomingInd_TestforNumber(slot) POTS_IncomingInd("")
	/* D3_Handler startet FSK/DTMF-Erkennung und macht ggf. Connect_IND aber nicht bei Timeout */
	#define Send_POTS_TestforNumber(slot) POTS_IncomingInd(NULL)
	/* wird unter linux nicht unterstuetzt */
	#define Stop_POTS_CLIPandBusyDetect(slot)
	#define Start_POTS_BusyDetect(slot)
	#define Get_POTS_Level(slot) Codec_GetLMR_POTS(slot)
	#define Get_POTS_425HZ(slot) Codec_GetLMR_POTS(slot)
	#define NO_CLIP_TEST_AFTER_EVERY_RING 1
#endif /*--- #else ---*/ /*--- #if defined(AR7_FON2) ---*/ /*--- #elif defined(_USE_FPGA_) ---*/
 
/****************************************************************************
 ****************************************************************************/
void HandlePOTS(void) {
	int Slot, i;
    for (Slot = 0; Slot < (int)MaxPotsSlot; Slot++) {
        unsigned int RingDetect;
		RingDetect = Codec_Get_POTS_LineState(Slot);
		if (RingDetect & 0x0100) {
			POTS_NoLine[Slot] = 0;
		} else if (POTS_NoLine[Slot] == 0) {
			POTS_NoLine[Slot] = (unsigned int)clock();
		}
        switch (POTS_OH[Slot]) {
        case 0:
            if (POTS_OffHook[Slot] == 0) {
                if (POTS_Ring[Slot] == 0) {
					if (RingDetect == 0x1000) {
						if (POTS_LastBusyCount[Slot] == 99) {
							break;
						} else if ((clock() - POTS_NoLine[Slot]) > 300) { /* 300ms -> No_Line */
							POTS_Ring_IgnoreCount[Slot] = 30; /* IA3222 300 ms Ring ignorieren, wenn Leitung gesteckt wird */
                        	POTS_LastBusyCount[Slot] = 99;
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): NO_LINE_ONHOOK(%x)\r\n", Slot, clock(), (RingDetect)));
							TraceANALOG("POTS(%d):NO_LINE(ONHOOK)", clock(),0);
							break;
						}
					} else if (POTS_LastBusyCount[Slot]) {
						if ((RingDetect & 0x0100) && (POTS_LastBusyCount[Slot] == 99)) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): LINE_AVAIL(%x)\r\n", Slot, clock(), (RingDetect)));
							TraceANALOG("POTS(%d):LINE_AVAIL", clock(),0);
						}
                        POTS_LastBusyCount[Slot] = 0;
					}
					if (POTS_Ring_IgnoreCount[Slot]) { /* Klingeln Ignorieren */
						POTS_Ring_IgnoreCount[Slot]--;
						break;
					}	
                    if (RingDetect & 0xFF) {
                        POTS_LastBusyCount[Slot] = 1;
						POTS_LastRingPuls[Slot] = (unsigned int)clock();
                        POTS_Ring[Slot] = POTS_RING_POLREV_COUNT;
                        InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): POLREV(%d)\r\n", Slot, clock(), (RingDetect & 0xFF)));
						TraceANALOG("POTS(%d):POLREV", clock(),0);
                    }
                } else if (RingDetect & 0xFF) {
                    if (RingDetect & 1) {
						if (POTS_Ring_IgnoreCount[Slot] < 5) {
                            if (*CountryAddrPtr == _COUNTRY_NAM_) {
                                if (((unsigned int)clock()- POTS_LastRingPuls[Slot]) < ((RingDetect & 0x10) ? 200 /* NoEmif releaxed Timing */ : 60 /* Claire/Emif */)) {
                                    POTS_Ring_IgnoreCount[Slot]++; 
                                } else {
                                    POTS_Ring_IgnoreCount[Slot] = 0; 
                                }
                            } else {
							    if (((unsigned int)clock()- POTS_LastRingPuls[Slot]) < ((RingDetect & 0x10) ? 100 /* NoEmif releaxed Timing */ : 28 /* Claire/Emif */)) {
							    	POTS_Ring_IgnoreCount[Slot]++; 
							    } else {
							    	POTS_Ring_IgnoreCount[Slot] = 0; 
                                }
							}
						}
						POTS_LastRingPuls[Slot] = (unsigned int)clock();
                		if (*CountryAddrPtr == _COUNTRY_DK_) {
                        	POTS_Ring[Slot] = POTS_RING_MAX_COUNT_DK; /* ca. 10 s */
                		} else {
                        	POTS_Ring[Slot] = POTS_RING_MAX_COUNT; /* ca. 6 s */
                        }
                        if (POTS_LastBusyCount[Slot] <= POTS_CLIP_START_TIME) {
                            POTS_LastBusyCount[Slot] = 1;
							if (POTS_Ring_IgnoreCount[Slot] == 5) {
								POTS_Ring_IgnoreCount[Slot]++; 
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RING0\r\n", Slot, clock()));
								TraceANALOG("POTS(%d):RING0", clock(),0);
							}
                        } else if (POTS_Ring_IgnoreCount[Slot] == 5) {
                            /*--- POTS_Ring_IgnoreCount[Slot]++; ---*/ 
							POTS_Ring_IgnoreCount[Slot] = 10;
Send_POTS_IncomingInd_WithoutNumber(Slot); /* D3_Handler macht Connect_IND */
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RING1\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):RING1", clock(),0);
							if (*CountryAddrPtr != _COUNTRY_DK_) {
								/* nochmal eine Sekunde dazu wegen POLREV-Vst's mit anschliessendem nichterkennen des Klingelns in CLIP-Detect und fehlerhaftem Ringpausen */
								POTS_Ring[Slot] += 100;
							}
						} else if (POTS_Ring_IgnoreCount[Slot] > 5 && POTS_Ring_IgnoreCount[Slot] < 10) {
							POTS_Ring_IgnoreCount[Slot]++; 
							if (POTS_Ring_IgnoreCount[Slot] == 10) {
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RING2\r\n", Slot, clock()));
								TraceANALOG("POTS(%d):RING2", clock(),0);
							}
						}
                    }
                } else {
                    if (POTS_LastBusyCount[Slot] < POTS_CLIP_END_TIME) {
						if (POTS_LastBusyCount[Slot] == POTS_CLIP_START_TIME) {
#if defined(AR7_FON2)
							Set_POTS_FRX_UBIK2_AB(Slot, 0);
#endif /*--- #if defined(AR7_FON2) ---*/
                            Codec_Set_POTS_Line(Slot, 1);
							if (POTS_Ring_IgnoreCount[Slot] >= 5) { /* echtes Klingeln */
Send_POTS_IncomingInd_TestforNumber(Slot); /* D3_Handler startet FSK/DTMF-Erkennung und macht Connect_IND auch bei Timeout */
								TraceANALOG("POTS(%d):TestCLIP1", clock(),0);
							} else { /* Polrev only */
Send_POTS_TestforNumber(Slot); /* D3_Handler startet FSK/DTMF-Erkennung und macht ggf. Connect_IND aber nicht bei Timeout */
								TraceANALOG("POTS(%d):TestCLIP0", clock(),0);
							}
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Test(%d) for CLIP\r\n", Slot, clock(), POTS_Ring_IgnoreCount[Slot]));
						}
                    	if (POTS_LastBusyCount[Slot] >= POTS_CLIP_PERIOD_TIME) {
                            Codec_Set_POTS_Line(Slot, 0);
                            /* Timeslot nicht zurücksetzen!!! */
                    		if (POTS_LastBusyCount[Slot] < (POTS_CLIP_PERIOD_TIME + 2)) {
								if (*CountryAddrPtr == _COUNTRY_DK_) {
									POTS_Ring[Slot] = POTS_RING_MAX_COUNT_DK; /* ca. 10 s */
								} else {
									POTS_Ring[Slot] = POTS_RING_MAX_COUNT; /* ca. 6 s */
								}
								if (POTS_Ring_IgnoreCount[Slot] < 5) { /* nur Polrev, dann von vorne zaehlen */
									POTS_Ring_IgnoreCount[Slot] = 0;
#if defined(CLIP_TEST_AFTER_EVERY_RING)
									if ((POTS_LastRingPuls[Slot] != 0) &&
										(((unsigned int)clock() - POTS_LastRingPuls[Slot]) < 2000)) {
                            			POTS_LastBusyCount[Slot] = 1;
										InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Ring after Polrev\r\n", Slot, clock()));
										TraceANALOG("POTS(%d):POLREV-RING", clock(),0);
                            			goto TryCLIPAgain;
									}
#endif /*--- #if defined(CLIP_TEST_AFTER_EVERY_RING) ---*/
                            	} else if (POTS_LastBusyCount[Slot] == POTS_CLIP_PERIOD_TIME) {
Send_POTS_IncomingInd_WithoutNumber(Slot); /* D3_Handler macht Connect_IND */
								}
							}
                            POTS_LastBusyCount[Slot] = (POTS_CLIP_END_TIME+1);
                            InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): End of CLIP-Period\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):CLIP-END", clock(),0);
#if defined(CLIP_TEST_AFTER_EVERY_RING)
TryCLIPAgain:
#endif /*--- #if defined(CLIP_TEST_AFTER_EVERY_RING) ---*/
							POTS_LastRingPuls[Slot] = 0;
						} else {
							POTS_LastBusyCount[Slot]++;
						}
                    } else if ((POTS_Ring[Slot] == POTS_RING_MIN_COUNT) || (POTS_Ring[Slot] == 1)) {
                        InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): %s\r\n", Slot, clock(), (POTS_Ring_IgnoreCount[Slot] >= 5) ? "RINGOFF" : "Spike ignored"));
						TraceANALOG(((POTS_Ring_IgnoreCount[Slot] >= 5) ? "POTS(%d):RINGOFF" : "POTS(%d):SPIKE"), clock(),0);
                        POTS_Ring[Slot] = 0;
						POTS_Ring_IgnoreCount[Slot] = 0;
						POTS_LastBusyCount[Slot] = 0;
                        Codec_Set_POTS_Line(Slot, 0);
                        Codec_Set_POTS_Line(Slot, 0); /*--- PCM-Router 2. mal deaktiviert POTS-Slot ---*/ 
						Stop_POTS_CLIPandBusyDetect(Slot);
						Codec_Set_POTS_Timeslot(Slot,OFFTIMESLOT, OFFTIMESLOT);
Send_POTS_EstablishConf(Slot, 2); /* Release Normal Call Clearing */
                    } else {
                        POTS_Ring[Slot]--;
#if defined(CLIP_TEST_AFTER_EVERY_RING)
						if ((POTS_LastRingPuls[Slot] != 0) &&
							(((unsigned int)clock() - POTS_LastRingPuls[Slot]) >= (POTS_CLIP_START_TIME * 10))) {
							if (POTS_Ring_IgnoreCount[Slot] >= 10) { /* echtes 2. Klingeln */
								POTS_Ring_IgnoreCount[Slot] = 6;
#if defined(AR7_FON2)
								Set_POTS_FRX_UBIK2_AB(Slot, 0);
#endif /*--- #if defined(AR7_FON2) ---*/
                            	Codec_Set_POTS_Line(Slot, 1);
Send_POTS_IncomingInd_TestforNumber(Slot); /* D3_Handler startet FSK/DTMF-Erkennung und macht Connect_IND auch bei Timeout */
                            	POTS_LastBusyCount[Slot] = POTS_CLIP_END_TIME;
								TraceANALOG("POTS(%d):TestCLIP2", clock(),0);
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Test2(%d) for CLIP\r\n", Slot, clock(), POTS_Ring_IgnoreCount[Slot]));
							}
							POTS_LastRingPuls[Slot] = 0;
						}
#endif /*--- #if defined(CLIP_TEST_AFTER_EVERY_RING) ---*/
                    }
                }
            } else {
                POTS_OH[Slot] = 1;
#if defined(AR7_FON2)
				Set_POTS_FRX_UBIK2_AB(Slot, POTS_FRX[0]);
#endif /*--- #if defined(AR7_FON2) ---*/
                Codec_Set_POTS_Line(Slot, 2);
            }
            break;
        default:
            if (POTS_OffHook[Slot] == 0) {
                Codec_Set_POTS_Line(Slot, 0);
                Codec_Set_POTS_Line(Slot, 0); /*--- PCM-Router 2. mal deaktiviert POTS-Slot ---*/ 
                if (POTS_OH[Slot] >= POTS_OFFHOOK_2_ONHOOK_COUNT) {
                    POTS_Ring[Slot] = 0;
					Stop_POTS_CLIPandBusyDetect(Slot);
					Codec_Set_POTS_Timeslot(Slot,OFFTIMESLOT, OFFTIMESLOT);
                    if (POTS_OH[Slot] == POTS_OFFHOOK_2_ONHOOK_COUNT) {
                        POTS_OH[Slot] = 0;
						POTS_Ring_IgnoreCount[Slot] = 10; /* Klingeln 100ms Ignorieren */
						POTS_LastBusyCount[Slot] = 0;
                        InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): ONHOOK\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):ONHOOK", clock(),0);
Send_POTS_EstablishConf(Slot, 2); /* Release Normal Call Clearing */
                    } else {
                        POTS_OH[Slot] = 0;
						POTS_Ring_IgnoreCount[Slot] = 10; /* Klingeln 100ms Ignorieren */
						POTS_LastBusyCount[Slot] = 0;
                        InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): NO_LINE\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):NO_LINE", clock(),0);
Send_POTS_EstablishConf(Slot, 0x3301); /* Release NOLINE */
                    }
                } else {
                    POTS_OH[Slot]++;
                }
                break;
            }
			/*-------------------------------------------------------------------------------------*\
				OffHook Entprellung 
			\*-------------------------------------------------------------------------------------*/
            if (POTS_OH[Slot] <= POTS_OFFHOOK_PRELL_COUNT) {
                if (POTS_OH[Slot] < POTS_OFFHOOK_COUNT) {
                    if (POTS_NoLine[Slot] == 0) {
                        if (POTS_OffHook[Slot] > 0) {
                            InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): OFFHOOK\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):OFFHOOK", clock(),0);
							Start_POTS_BusyDetect(Slot);
                            if (POTS_Ring[Slot] == 0) {
Send_POTS_EstablishConf(Slot, 1); /* Setup Ack if Outgoing */
                				Codec_Set_POTS_Line(Slot, 3);
                            } else {
Send_POTS_EstablishConf(Slot, 0); /* Connect if Incomming */
                				Codec_Set_POTS_Line(Slot, 6);
                            }
                        }
                        POTS_OH[Slot] = POTS_OFFHOOK_COUNT;
                        break;
                    } else if (POTS_OH[Slot] == (POTS_OFFHOOK_COUNT - 1)) {
                        POTS_OH[Slot] = POTS_OFFHOOK_2_ONHOOK_COUNT + 1;
                        POTS_OffHook[Slot] = 0;
                        break;
                    }
                } else if (POTS_OH[Slot] == POTS_OFFHOOK_PRELL_COUNT) {
                    if (POTS_OffHook[Slot] == -1) {
                        InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Reject Ring\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):RINGREJECT", clock(),0);
                        POTS_OffHook[Slot] = 0; /* reject */
                    }
                }
                POTS_OH[Slot]++;
                break;
            };
#if defined(AR7_FON2) || defined(_USE_FPGA_)
			/*-------------------------------------------------------------------------------------*\
				OffHook:  CLIP-Offhook
			\*-------------------------------------------------------------------------------------*/
			if (Get_POTS_CLIP_OH_ALERT(Slot)) {
				switch (POTS_Ring_IgnoreCount[Slot]) {
				case 0:
					if (POTS_Ring[Slot] == 0) {
						InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Connect (Callwaiting)\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):CON_CW", clock(),0);
						POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect if Outgoing */
					}
					POTS_Ring_IgnoreCount[Slot]++;
					break;
				case 1: 
					Codec_SetDTMF_TGS_POTS(Slot, 'D'); /* DTMF 'D' */
					POTS_Ring_IgnoreCount[Slot]++;
					break;
				case 9: 
					Codec_SetDTMF_TGS_POTS(Slot, 0); /* DTMF aus */
					Codec_Set_POTS_Line(Slot, 8);/* beide Richtungen stumm schalten */
					POTS_Ring_IgnoreCount[Slot]++;
					break;
				case 10: 
					break;
				case 11:
					break;
				default:
					POTS_Ring_IgnoreCount[Slot]++;
					break;
				}
				break;
			}
#endif /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
			/*-------------------------------------------------------------------------------------*\
				OffHook:  Dialing / Dialtontest bei Offhook nach Ring
			\*-------------------------------------------------------------------------------------*/
			i = POTS_Dial_OutCount[Slot];
			if (i <= MAX_DIAL_BUFFER) { 
				if (i == MAX_DIAL_BUFFER) goto DetectSignal;
				if (i < (int)POTS_Dial_InCount[Slot]) {
					unsigned char dtmf = POTS_Dial_String[Slot][i];
					switch (dtmf) {
					case 8:
						Codec_SetDTMF_TGS_POTS(Slot, 0); /* DTMF aus */
						if (POTS_Ring[Slot] != 0) {
							Codec_Set_POTS_Line(Slot, 5);
						}
					case 1:
					case 2:
					case 3:
					case 4:
					case 5:
					case 6:
					case 7:
					case 9:
					case 10:
					case 11:
					case 12:
                    case 13:
                    case 14:
                    case 15:
						dtmf++;
						POTS_Dial_String[Slot][i] = dtmf;
						break;
					case 16:
						dtmf = (unsigned char)('9');
					default:
						i++;
						if (i < (int)POTS_Dial_InCount[Slot]) { /* neuer DTMF da? */
							POTS_Dial_OutCount[Slot] = (unsigned char)(i);
						} else if (dtmf >= (unsigned char)('9' + 30)) { /* nach ca. 300ms auf level detect an */
							POTS_Dial_OutCount[Slot] = (unsigned char)(i);
#if defined(_UBIK2_) || defined(_USE_FPGA_)
							if (i == 3) do_noisetrace(10);
#endif /*--- #if defined(_UBIK2_) || defined(_USE_FPGA_) ---*/

							switch (*CountryAddrPtr) {
							case _COUNTRY_BRD_: 
								if (((i == 8) && (memcmp("01930100", POTS_Dialed_Number[Slot], i) == 0)) ||
									((i == 9) && (memcmp("001930100", POTS_Dialed_Number[Slot], i) == 0)) ||
									((i == 13) && (memcmp("0103301930100", POTS_Dialed_Number[Slot], i) == 0)) ||
									((i == 12) && (memcmp("090032669000", POTS_Dialed_Number[Slot], i) == 0)) ||
									((i == 13) && (memcmp("0090032669000", POTS_Dialed_Number[Slot], i) == 0)) ||
									((i == 17) && (memcmp("01033090032669000", POTS_Dialed_Number[Slot], i) == 0)) ||
 									((i==10) && (memcmp("0622100000", POTS_Dialed_Number[Slot], i) == 0)) || /* schweitzer SMSC */
 									((i==11) && (memcmp("00622100000", POTS_Dialed_Number[Slot], i) == 0))
                                     /*--- ((i==14) && (memcmp("00493039103448", POTS_Dialed_Number[Slot], i) == 0)) || ---*/ /* Testnummer */
                                     /*--- ((i==15) && (memcmp("000493039103448", POTS_Dialed_Number[Slot], i) == 0)) ---*/
									) {
									InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): SMSC detected\r\n", Slot, clock()));
									TraceANALOG("POTS(%d):CON_SMSC", clock(),0);
									POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect if Outgoing */
									goto SMSC_Connect;
								}
								break;
							default:
								break;
							}
						} else {
							if (dtmf == (unsigned char)('9' + 27)) { /* nach ca. 270ms auf hören schalten */
								Codec_Set_POTS_Line(Slot, 5); /* loest stoerpegel aus -> erst 30ms spaeter level detect */
							}
							POTS_Dial_String[Slot][i-1] = (dtmf+1);
						}
						break;
					case 0:
						POTS_Dial_OutCount[Slot] = (unsigned char)(MAX_DIAL_BUFFER);
						Codec_Set_POTS_Line(Slot, 5);
						goto DetectSignal;
					case '0':
					case '1':
					case '2':
					case '3':
					case '4':
					case '5':
					case '6':
					case '7':
					case '8':
					case '9':
					case '*':
					case '#':
					case '-':
						if (POTS_Ring[Slot] == 0) {
							if (((dtmf == '*') || (dtmf == '#')) &&
								(((int)(i - POTS_Dial_IgnoreCount[Slot])) <= 2)) POTS_Dial_IgnoreCount[Slot] = i + 1;
							else if (dtmf == '-') {
								Codec_Set_POTS_Line(Slot, 5);
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): FLASH_Connect\r\n", Slot, clock()));
								TraceANALOG("POTS(%d):CON_FLASH1", clock(),0);
								POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect after FLASH + '0-9,*,#' + '-' */
								goto SMSC_Connect;
							}
						} else {
							if (Get_POTS_425HZ(Slot) == 0) {
								InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): RING_Connect\r\n", Slot, clock()));
								TraceANALOG("POTS(%d):CON_RING", clock(),0);
								goto SMSC_Connect;
							}
						}
						Codec_Set_POTS_Line(Slot, 4);
						if (Codec_SetDTMF_TGS_POTS(Slot, dtmf) == DTMF_BUSY) break; /* DTMF an */
						DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): (%d)DTMF '%c'\r\n", Slot, clock(), i, dtmf));
						TraceANALOG("POTS(%d):DIAL '%c'", clock(),dtmf);
						POTS_Dial_String[Slot][i] = 1;
						break;
					case '!':
						dtmf = '8';
						switch (POTS_Dial_String[Slot][i+1]) {
						case '5':
							dtmf += 40;/*--- 100 ---*/
						case '4':
							dtmf += 23;/*--- 60 ---*/
						case '3':
							dtmf += 17;/*--- 37 ---*/
						case '2':
							dtmf += 8;/*--- 20 T-Com langer Flash ---*/
						case '1':
							dtmf += 3;/*--- 12 ---*/
						case '0':
						case '*':
						case '#':
							dtmf += 9;/*--- 9 ---*/
							DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): FLASH_%d0ms\r\n", Slot, clock(), dtmf-'8'));
							TraceANALOG("POTS(%d):FLASH %d0ms", clock(),dtmf-'8');
                			Codec_Set_POTS_Line(Slot, 0);
							Codec_Set_POTS_Line(Slot, 4);
                            /* Timeslot nicht zurücksetzen!!! */
							POTS_Dial_String[Slot][i+1] = dtmf;
            				break;
						case '6':
						case '7':
						case '8':
						case '9':
							POTS_Dial_OutCount[Slot] = (unsigned char)(i+2);
                			Codec_Set_POTS_Line(Slot, 2); /* offhook */
							Codec_Set_POTS_Line(Slot, 3);
							Codec_Set_POTS_Line(Slot, 5);
							POTS_Ring[Slot] = 0;
                        	POTS_OH[Slot] = POTS_OFFHOOK_COUNT;
							POTS_Dial_IgnoreCount[Slot] = (unsigned char)(i+2+1);
							DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): FLASH_END\r\n", Slot, clock()));
							break;
						default:
							POTS_Dial_String[Slot][i+1] -= 1;
							break;
						}
						break;
					}
				} else if (i > (int)POTS_Dial_IgnoreCount[Slot]) {
DetectSignal:
					if ((POTS_Ring[Slot] != 0) || (Get_POTS_Level(Slot))) {
						InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Signal detected\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):SIGNAL", clock(),0);
SMSC_Connect:
						POTS_Busy[Slot] = 1;
						POTS_Dial_IgnoreCount[Slot] = 1;
						POTS_Dial_OutCount[Slot] = MAX_DIAL_BUFFER + 1;
						POTS_LastBusyCount[Slot] = 0;
						if (POTS_Ring[Slot] == 0) {
Send_POTS_EstablishConf(Slot, 1); /* Alert/Progress if Outgoing */
						}
						Codec_Set_POTS_Line(Slot, 7);
					}
				}
				break;
			}
			/*-------------------------------------------------------------------------------------*\
				OffHook: Voice-/Freizeichen- und Besetztzeichenerkennung
			\*-------------------------------------------------------------------------------------*/
			if (Get_POTS_425HZ(Slot)) {
				if ((POTS_Busy[Slot] & 0x01) == 0) {
					if (POTS_Busy[Slot] != 0) {
						if (POTS_Busy[Slot] != (30 * 2)) {
							if (!((POTS_LastBusyCount[Slot] == 15) && (POTS_Dial_IgnoreCount[Slot] >= 35) && (POTS_Dial_IgnoreCount[Slot] < 60)) &&
								!((POTS_LastBusyCount[Slot] == 25) && (POTS_Dial_IgnoreCount[Slot] >= /*18*/15) && (POTS_Dial_IgnoreCount[Slot] < 32)) &&
								!((POTS_LastBusyCount[Slot] == 50) && (POTS_Dial_IgnoreCount[Slot] >= /*40*/32) && (POTS_Dial_IgnoreCount[Slot] < 60))) {
								if ((POTS_LastBusyCount[Slot] == 25) && (POTS_Dial_IgnoreCount[Slot] >= 35) && (POTS_Dial_IgnoreCount[Slot] < 60)) {
									POTS_LastBusyCount[Slot] = 15;
									DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): Busydetect(%d, %d0ms, %d0ms)\r\n", 
										Slot, clock(),POTS_Busy[Slot], POTS_LastBusyCount[Slot], POTS_Dial_IgnoreCount[Slot]));
								} else {
									POTS_Busy[Slot] = 0;
								}
							} else {
								DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): Busydetect(%d, %d0ms, %d0ms)\r\n", 
									Slot, clock(),POTS_Busy[Slot], POTS_LastBusyCount[Slot], POTS_Dial_IgnoreCount[Slot]));
							}
						}
					} else if ((POTS_Ring[Slot] == 0) && /* 2. Alert Pause < 3,6s */
						(POTS_Dial_IgnoreCount[Slot] < 360)) {
						InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Connect [pause(%d0ms)<3600 ms]\r\n", Slot, clock(),POTS_Dial_IgnoreCount[Slot]));
						TraceANALOG("POTS(%d):CON_P<3600", clock(),0);
						POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect if Outgoing */
					}
					POTS_Busy[Slot]++;
					POTS_Dial_IgnoreCount[Slot] = 1;
				} else if (POTS_Dial_IgnoreCount[Slot] < ((POTS_LastBusyCount[Slot] != 0) ? 125 : 250)) {
					POTS_Dial_IgnoreCount[Slot]++;
				} else if (POTS_Ring[Slot] == 0) {
					InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Connect [tone>%d0ms]\r\n", Slot, clock(), POTS_Dial_IgnoreCount[Slot]));
					TraceANALOG("POTS(%d):CON_T>%d0", clock(), POTS_Dial_IgnoreCount[Slot]);
					POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect if Outgoing */
				}

			} else {
				if (POTS_Busy[Slot] & 0x01) {
					switch (POTS_Busy[Slot]) {
					case ((30 * 2) + 1): /* warten auf ruhe */
						POTS_Busy[Slot] = (30 * 2);
						break;
#if defined(AR7_FON2) || defined(_USE_FPGA_)
					case ((10 * 2) - 1): /* ca 5s bei 250/250 +70 -100 */
#else /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
					case ((28 * 2) - 1): /* ca 10-15s bei 250/250 +70 -100 */
#endif /*--- #else ---*/ /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
						if ((POTS_LastBusyCount[Slot] == 25) && (POTS_Dial_IgnoreCount[Slot] >= /*18*/15) && (POTS_Dial_IgnoreCount[Slot] < 32)) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Route-Busy detected\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):BUSY_ROUTE", clock(),0);
							POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0x349f); /* Disc D3_NormalUnspecified */
							POTS_Busy[Slot] = (30 * 2);
							break;
						}
						POTS_Busy[Slot] = 0;
						break;
#if defined(AR7_FON2) || defined(_USE_FPGA_)
					case ((8 * 2) - 1): /* ca. 7s bei 500/500 +100 -180 */
#else /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
					case ((15 * 2) - 1): /* ca 11s-17s bei 500/500 +100 -180 */
#endif /*--- #else ---*/ /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
						if ((POTS_LastBusyCount[Slot] == 15) && (POTS_Dial_IgnoreCount[Slot] >= 9) && (POTS_Dial_IgnoreCount[Slot] < 21)) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Old User-Busy detected\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):BUSY_OLD", clock(),0);
							POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 3); /* Disc User Busy */
							POTS_Busy[Slot] = (30 * 2);
							break;
						}
#if defined(AR7_FON2) || defined(_USE_FPGA_)
					case ((3 * 2) - 1): /* ca. 3s bei 500/500 +100 -180 */ /* T-bloed: Rueckrufansage kommt nach 3 Busy-Zeichen! */
					case ((5 * 2) - 1): /* ca. 5s bei 500/500 +100 -180 */
						if ((POTS_Ring[Slot] == 0) || (POTS_Busy[Slot] != ((3 * 2) - 1))) /*--- nach 3s nur wenn noch nicht Connected ---*/
#endif /*--- #if defined(AR7_FON2) || defined(_USE_FPGA_) ---*/
						if ((POTS_LastBusyCount[Slot] == 50) && (POTS_Dial_IgnoreCount[Slot] >= /*40*/32) && (POTS_Dial_IgnoreCount[Slot] < 60)) {
							InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): User-Busy detected\r\n", Slot, clock()));
							TraceANALOG("POTS(%d):BUSY_USER", clock(),0);
							POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 3); /* Disc User Busy */
							POTS_Busy[Slot] = (30 * 2);
							break;
						}
						/*--- kein break; ---*/
					default:
						if (((POTS_LastBusyCount[Slot] == 15) && (POTS_Dial_IgnoreCount[Slot] >=  9) && (POTS_Dial_IgnoreCount[Slot] < 21)) ||
							((POTS_LastBusyCount[Slot] == 25) && (POTS_Dial_IgnoreCount[Slot] >= /*18*/15) && (POTS_Dial_IgnoreCount[Slot] < 32)) ||
							((POTS_LastBusyCount[Slot] == 50) && (POTS_Dial_IgnoreCount[Slot] >= /*40*/32) && (POTS_Dial_IgnoreCount[Slot] < 60))) {
							POTS_Busy[Slot]++;
							break;
						}
						/*--- kein break; ---*/
					case 1:
						if ((POTS_Dial_IgnoreCount[Slot] >= 9) && (POTS_Dial_IgnoreCount[Slot] < /*18*/15)) {
							POTS_LastBusyCount[Slot] = 15;
						} else if ((POTS_Dial_IgnoreCount[Slot] >= /*18*/15) && (POTS_Dial_IgnoreCount[Slot] < 32)) {
							if ((POTS_LastBusyCount[Slot] != 15) || (POTS_Dial_IgnoreCount[Slot] >= 21)) 
								POTS_LastBusyCount[Slot] = 25;
						} else if ((POTS_Dial_IgnoreCount[Slot] >= /*35*/32) && (POTS_Dial_IgnoreCount[Slot] < 60)) {
							POTS_LastBusyCount[Slot] = 50;
						} else if ((POTS_Ring[Slot] == 0) &&
								   ((POTS_LastBusyCount[Slot] < 100) ||
								   	((POTS_Dial_IgnoreCount[Slot] >= 75) && (POTS_Dial_IgnoreCount[Slot] < 125)))) {
							if (POTS_LastBusyCount[Slot] == 100) {
								POTS_Busy[Slot] = 2;
								break;
							}
							POTS_LastBusyCount[Slot] = 100;
						} else {
							DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): Reset Busydetect tone no match(%d, %d0ms, %d0ms)\r\n",
								Slot, clock(),POTS_Busy[Slot], POTS_LastBusyCount[Slot], POTS_Dial_IgnoreCount[Slot]));
							POTS_Busy[Slot] = 0;
							break;
						}
						DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): Start Busy/Alert detect (New Time: %d0ms, %d0ms)\r\n",
							Slot, clock(), POTS_LastBusyCount[Slot], POTS_Dial_IgnoreCount[Slot]));
						POTS_Busy[Slot] = 2;
						break;
					}
					POTS_Dial_IgnoreCount[Slot] = 1;
				} else if (POTS_Dial_IgnoreCount[Slot] < 440) { /* Alert Pausenlaenge < 4,4s */
					POTS_Dial_IgnoreCount[Slot]++;
				} else {
#if 0
					/* erst mal keine NoLine-Erkennung mehr im Connect-Zustand */
					if ((POTS_NoLine[Slot] != 0) && ((clock() - POTS_NoLine[Slot]) > 2000)) {
						POTS_OH[Slot] = POTS_OFFHOOK_2_ONHOOK_COUNT + 1;
						POTS_OffHook[Slot] = 0;
					} else 
#endif
					if (POTS_Busy[Slot] == (30 * 2)) {
						if (POTS_Dial_IgnoreCount[Slot]++ > 3000) { /* nach spätestens 30s Ruhe auflegen */
							POTS_OH[Slot] = POTS_OFFHOOK_PRELL_COUNT;
							POTS_OffHook[Slot] = 0;
						}
					} else if (POTS_Ring[Slot] == 0) {
						InfoANALOG(("\r\nPOTS_Slot%d (Time: %d): Connect [pause>4400ms]\r\n", Slot, clock()));
						TraceANALOG("POTS(%d):CON_P>4400", clock(),0);
						POTS_Ring[Slot] = 1;
Send_POTS_EstablishConf(Slot, 0); /* Connect if Outgoing */
					}
				}
			}
            break;
        } /* switch (POTS_OH[Slot]) */
    } /* for (Slot = 0; Slot < MaxPotsSlot; Slot++) */
}

/****************************************************************************
 ****************************************************************************/
void Set_POTS_OHState(int Slot, int Offhook) {
	if (((unsigned int)Slot) < MaxPotsSlot) {
        if (Offhook > 0) {
            if (POTS_OH[Slot] == 0) {
                if (POTS_Ring[Slot]) {
                    if (Offhook == 2) {
                        POTS_Dial_String[Slot][0] = '#'; /* Simuliertes Sending Complete */
                        POTS_Dial_String[Slot][1] = 0;
						POTS_Dialed_Number[Slot][0] = 0;
                        POTS_Dial_OutCount[Slot] = 0;
                        POTS_Dial_InCount[Slot] = 2;
                        POTS_Dial_IgnoreCount[Slot] = 0;
                        POTS_OffHook[Slot] = 1; 
DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): OFFHOOK Req Ringing\r\n", Slot, clock()));
                    } else { /* Klingelt noch, also auch nicht 'normal' abheben */
Send_POTS_EstablishConf(Slot, 0x34A2); /* Release No Channel */
DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): OFFHOOK Req ignored, Ringing\r\n", Slot, clock()));
                    }
                } else {
                    if (Offhook == 2) { /* Klingelt nicht mehr, also auch nicht abheben */
Send_POTS_EstablishConf(Slot, 2); /* Release Normal Call Clearing */
DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): OFFHOOK Req ignored, NotRinging\r\n", Slot, clock()));
                    } else {
                        POTS_Dial_OutCount[Slot] = 0;
                        POTS_Dial_InCount[Slot] = 0;
                        POTS_Dial_IgnoreCount[Slot] = 1; /* unter 2 Ziffern eh keine gültige Nr. */
                        POTS_OffHook[Slot] = 1; 
DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): OFFHOOK Req\r\n", Slot, clock()));
                    }
                }
            } else {
                DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): Second OFFHOOK Req\r\n", Slot, clock()));
Send_POTS_EstablishConf(Slot, 1); /* Setup Ack if Outgoing */
            }
        } else { 
            if (POTS_OH[Slot] != 0) {
                POTS_OffHook[Slot] = 0;
				DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): ONHOOK Req(%d)\r\n", Slot, clock(),POTS_OH[Slot]));
            } else {
                if ((Offhook < 0) && (POTS_Ring[Slot])) { /* Abweisen, wenn noch Klingelt */
                    POTS_OffHook[Slot] = -1; 
					DebugANALOG(("\r\nPOTS_Slot%d (Time: %d): RingReject (%d)\r\n", Slot, clock(),POTS_Ring[Slot]));
                } else {
					if (POTS_OffHook[Slot] > 0) POTS_OffHook[Slot] = 0;
                	if ((POTS_Ring[Slot]) && (POTS_LastBusyCount[Slot] < POTS_CLIP_PERIOD_TIME)) { /* Klingel erkennung wieder an */
						POTS_LastBusyCount[Slot] = (POTS_CLIP_PERIOD_TIME + 1);
					}
                }
            }
        }
    } else {
Send_POTS_EstablishConf(Slot, 0x3301); /* Release NOLINE */
    }
}

/****************************************************************************
 ****************************************************************************/
void Set_POTS_Timeslot(int Slot, char R_Timeslot, char X_Timeslot) {
	if (((unsigned int)Slot) < MaxPotsSlot)
		Codec_Set_POTS_Timeslot(Slot, R_Timeslot, X_Timeslot);	
}

/****************************************************************************
 ****************************************************************************/
void Dial_POTS(int Slot, char *number, int len) {
	if (((unsigned int)Slot) < MaxPotsSlot) {
        unsigned char i = (unsigned char)(POTS_Dial_InCount[Slot]);
        if ((number == NULL) || (len == 0)) {
            if (i < MAX_DIAL_BUFFER) {
				POTS_Dialed_Number[Slot][i] = 0;
                POTS_Dial_String[Slot][i++] = 0;
            }
        } else if (len) {
        	if (((i==0) || ((i==2) && (POTS_Dialed_Number[Slot][0] == '!'))) &&
        		(len == 4) && (memcmp("*31#", number, 4) == 0)) { /* CLIR */
				switch (*CountryAddrPtr) {
    			case _COUNTRY_BRD_: 
					break;
				case _COUNTRY_OEST_:
					number = "*31*";
					break;
				default:
					return;
				}
        	}
			if ((len >= 2) && (number[0] == '!')) { 
				if ((POTS_OffHook[Slot] == 1) && (POTS_OH[Slot] > POTS_OFFHOOK_PRELL_COUNT)) {
					i = 0;
					POTS_Dial_InCount[Slot] = 0;
					POTS_Dial_OutCount[Slot] = 0;
					POTS_Dial_IgnoreCount[Slot] = 1+2;
				} else {
					POTS_Dial_IgnoreCount[Slot] += 2;
				}
			}
			while(len--) {
                if (i >= MAX_DIAL_BUFFER) {
                    break;
                }
				POTS_Dialed_Number[Slot][i] = *number;
                POTS_Dial_String[Slot][i++] = *number++;
            }
        }
        POTS_Dial_InCount[Slot] = i;
    } else {
Send_POTS_EstablishConf(Slot, 0x3301); /* Release NOLINE */
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int POTS_E1_ActiveState(void){
#if ((CONFIG_FBOX_UBIK2 != 1) && (CONFIG_FBOX_UBIK2 != 2))
    return Get_POTS_E1_Active(0);
#else 
    return 0;
#endif
}
#endif /*--- #if defined(_USE_POTS_) ---*/

/****************************************************************************
 ****************************************************************************/
#if defined(__linux__) || defined(AR7_FON2)
static void HandleExternalTonAnalog(void) {
	int Slot;
#if defined(CONFIG_FBOX_UBIK2) && ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5))
	for (Slot = 0; Slot < maxRoutingSlots; Slot++)
#else
	for (Slot = 4; Slot < 6; Slot++) /* nur die beiden NT-Kanaele */
#endif
	{
		switch (ExternalTonAnalog[Slot]) { 
		case NT_TONE_CW:
			if ((unsigned int)(Timer - ExternalTonAnalogTimer[Slot]) > (unsigned int)AnklopfTIME) {
				ExternalTonAnalogTimer[Slot] = Timer;
				switch (ExternalTonAnalogCount[Slot]) {
				case 0:
				case 2:
#if defined(_USE_FPGA_)
                    Codec_Set_DTMF_NT(Slot, 'P', 0);
#else
					Codec_Set_ExternalTone(Slot, CODEC_TG2ON); 
#endif/*--- #if defined(_USE_FPGA_) ---*/
					ExternalTonAnalogCount[Slot]++;
					break;
                /*--- case 49: ---*/
                case 29/*(26+3)*/:
					ExternalTonAnalogCount[Slot] = 0;
					break;
				case 1:
				case 3:
#if defined(_USE_FPGA_)
                    Codec_Set_DTMF_NT(Slot, 0, 0);
#else
					Codec_Set_ExternalTone(Slot, 0);
#endif/*--- #if defined(_USE_FPGA_) ---*/
				default:
					ExternalTonAnalogCount[Slot]++;
					break;
				};
			}
            break;
		case NT_TONE_DIAL:
			if ((ExternalTonAnalogCount[Slot] & 0x01) == 0) {
				Codec_Set_ExternalTone(Slot, CODEC_TG1ON);
				ExternalTonAnalogCount[Slot] = 1;
			}
            break;
		case NT_TONE_WAKEUP:
#if defined(CODEC_TONE_WAKEUP)
			if ((ExternalTonAnalogCount[Slot] & 0x01) == 0) {
				Codec_Set_ExternalTone(Slot, CODEC_TONE_WAKEUP);
				ExternalTonAnalogCount[Slot] = 1;
			}
#endif/*--- #if defined(CODEC_TONE_WAKEUP) ---*/
            break;
		case NT_TONE_ALERT:
		case NT_TONE_BUSY:
			if (ExternalTonAnalogCount[Slot] & 0x01) {
				if ((unsigned int)(Timer - ExternalTonAnalogTimer[Slot]) >
					 (unsigned int)((ExternalTonAnalog[Slot] == NT_TONE_BUSY) ? BesetztTonTIME : RingTonTIME)) {
					Codec_Set_ExternalTone(Slot, 0);
					ExternalTonAnalogTimer[Slot] = Timer;
					ExternalTonAnalogCount[Slot] = 2;
				}
			} else {
				if ((unsigned int)(Timer - ExternalTonAnalogTimer[Slot]) >
					 (unsigned int)((ExternalTonAnalog[Slot] == NT_TONE_BUSY) ? BesetztTonOffTIME : RingTonOffTIME)) {
					Codec_Set_ExternalTone(Slot, /*(ExternalTonAnalog[Slot] == NT_TONE_BUSY) ? CODEC_TG2ON :*/ CODEC_TG1ON);
					ExternalTonAnalogTimer[Slot] = Timer;
					ExternalTonAnalogCount[Slot] = 1;
				}
			}
            break;
		case NT_TONE_OK:
			if (ExternalTonAnalogCount[Slot] & 0x01) {
				if ((unsigned int)(Timer - ExternalTonAnalogTimer[Slot]) > 1000) {
					Codec_Set_ExternalTone(Slot, 0);
					ExternalTonAnalogCount[Slot] = 0;
					ExternalTonAnalog[Slot] = NT_TONE_OFF;
				}
			} else {
				Codec_Set_ExternalTone(Slot, CODEC_TG2ON);
				ExternalTonAnalogTimer[Slot] = Timer;
				ExternalTonAnalogCount[Slot] = 1;
			}
            break;
#if defined(_USE_FPGA_)
        case NT_TONE_DTMF:
			if ((unsigned int)(Timer - ExternalTonAnalogTimer[Slot]) > 80) {
				unsigned int i = External_DTMF_String_OutCount[Slot];
				if (i != External_DTMF_String_InCount[Slot]) {
					unsigned char dtmf = External_DTMF_String[Slot][i];
					ExternalTonAnalogTimer[Slot] = Timer;
					Codec_Set_DTMF_NT(Slot, dtmf, 0);
					if (dtmf != 0) {
						External_DTMF_String[Slot][i] = 0;
					} else {
						External_DTMF_String_OutCount[Slot] = ((i + 1) & (MAX_DIAL_BUFFER-1));
					}
				} else {
					Codec_Set_DTMF_NT(Slot, 0, 0);
					ExternalTonAnalog[Slot] = NT_TONE_OFF;
				}
			}
            break;
#endif/*--- #if defined(_USE_FPGA_) ---*/
		case NT_TONE_OFF:
		default:
			if (ExternalTonAnalogCount[Slot] != 0) {
				Codec_Set_ExternalTone(Slot, 0);
				ExternalTonAnalogCount[Slot] = 0;
			}
            break;
		}
	}
}
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

/****************************************************************************
 ****************************************************************************/
static char OldSlotTon[maxSlots];
static char OldStateSL[maxSlots];
static char OldRingFaktor[maxSlots];

unsigned int AnalogCodecReq(unsigned int Function, unsigned char __far **manudata) {
	unsigned char __far *Data = *manudata; 
	switch (Function) 
	{
        case (AnalogInit):
            ResetAnalog(); /* sicheheitshalber erst mal reseten, wenn schon initialisiert */
            {
				unsigned int retval;
                for (retval = 0; retval<maxSlots; retval++) 
                {
                    OldSlotTon[retval] = OFF;
                    OldStateSL[retval] = ONHOOK;
                    OldRingFaktor[retval] = 0;
                };
            	if ((Data == NULL) || (*Data == 0x00)) {
					retval = (unsigned int)(StartAnalog(_COUNTRY_DEFAULT_)); 
            	} else {
                	retval = (unsigned int)(StartAnalog((unsigned char)Data[1]));
				}
                if (retval==0)
                {
                    *manudata = GetSlicErrorAnalog();
                };
                return retval;
            };
            break;
        case (AnalogReset):
            ResetAnalog();
            return 0;
        case (AnalogRingSlot):
            if (*Data >= 0x02)
            {
                if (*Data == 0x02)
                {
                    RingSlotAnalog((char)Data[1], (unsigned char)Data[2], 0, 0, 0);
                }
                else if (*Data > 2+32+4+13)
                {
                    RingSlotAnalog((char)Data[1], (unsigned char)Data[2], (char _far *)&(Data[3]), (char _far *)&(Data[3+32+4]), (char _far *)&(Data[3+32+4+13]));
                }
                else if (*Data > 2+32+4)
                {
                    RingSlotAnalog((char)Data[1], (unsigned char)Data[2], (char _far *)&(Data[3]), (char _far *)&(Data[3+32+4]), 0);
                }
                else
                {
                    RingSlotAnalog((char)Data[1], (unsigned char)Data[2], (char _far *)&(Data[3]), 0, 0);
                };
                OldRingFaktor[(unsigned int)Data[1]] = (unsigned char)Data[2];
                return 0;
            };
            break;
        case (AnalogTon):
            if (*Data >= 0x02)
            {
                if (*Data == 0x02)
                {
                    SetSlotTonAnalog((char)Data[1],(char)Data[2], 0, 0, 0);
                }
                else if (*Data > 2+32+4+13)
                {
                    SetSlotTonAnalog((char)Data[1],(char)Data[2], (char _far *)&(Data[3]), (char _far *)&(Data[3+32+4]), (char _far *)&(Data[3+32+4+13]));
                }
                else if (*Data > 2+32+4)
                {
                    SetSlotTonAnalog((char)Data[1],(char)Data[2], (char _far *)&(Data[3]), (char _far *)&(Data[3+32+4]), 0);
                }
                else
                {
                    SetSlotTonAnalog((char)Data[1],(char)Data[2], (char _far *)&(Data[3]), 0, 0);
                }
                OldSlotTon[(unsigned int)Data[1]] = Data[2];
                return 0;
            };
            break;
        case (AnalogSetFLASHTime):
            if (*Data == 0x03)
            {
                SetFLASHTimeAnalog((char)Data[1],(unsigned short)((unsigned short)Data[2] + (((unsigned short)Data[3]) << 8)));
                return 0;
            };
            break;
        case (AnalogChargeSlot):
            if (*Data == 0x03)
            {
                ChargeSlotAnalog((char)Data[1], (unsigned short)((unsigned short)Data[2] + (((unsigned short)Data[3]) << 8)));
                return 0;
            };
            break;
        case (AnalogSet_Timeslot):
            if (*Data == 0x03)
            {
                Set_TimeslotAnalog((char)Data[1],(char)Data[2],(char)Data[3], (char)-1, (char)-1);
                return 0;
            }
            else if (*Data == 0x05)
            {
                Set_TimeslotAnalog((char)Data[1],(char)Data[2],(char)Data[3],(char)Data[4],(char)Data[5]);
                return 0;
            };
            break;
#       ifdef GOERZEL
        case (AnalogSet_DTMF):
            if (*Data == 0x01)
            {
                return = Set_DTMFAnalog((char)Data[1]);
            };
            break;
        case (AnalogFree_DTMF):
            if (*Data == 0x01)
            {
                Free_DTMFAnalog((char)Data[1]);
                return 0;
            };
            break;
#       endif /*--- #ifdef GOERZEL ---*/
#       ifdef _STATUS_LED_
        case (AnalogStatusLED):
            if (*Data == 0x02)
            {
                SetStatusLEDAnalog((unsigned int)(0xff00 | Data[1]),(char)Data[2]);
                return 0;
            };
            break;
#       endif /*_STATUS_LED_*/
#       ifdef AnalogDEBUG
        case (AnalogReadRegister):
            *manudata = (unsigned char __far*)ReadRegisterAnalog();
            return 0;
#       endif /*--- #ifdef AnalogDEBUG ---*/

#if defined(_USE_POTS_)
		case POTSSet_OHState:
    		if (*Data == 0x02)
            {
				Set_POTS_OHState((int)((char)Data[1]),(int)((char)Data[2]));
                return 0;
            }
            break;
		case POTSSet_Timeslot:
    		if (*Data == 0x03)
            {
                Set_POTS_Timeslot((int)((char)Data[1]),(char)Data[2],(char)Data[3]);
                return 0;
            }
            break;
		case POTSDial:
    		if (*Data >= 0x02)
            {
				Dial_POTS((int)((char)Data[1]),(char *)&(Data[3]),(int)((char)Data[2]));
                return 0;
            }
            break;
#endif /*--- #if defined(_USE_POTS_) ---*/
#if defined(__linux__) || defined(AR7_FON2)
		case NT_TONE_WAKEUP:
#if defined(AR7_FON2)
            /*--- Ubik2: es gibt kein Wakeup ---*/
            Function = NT_TONE_ALERT;
#endif/*--- #if defined(AR7_FON2) ---*/
		case NT_TONE_OFF:
		case NT_TONE_DIAL:
		case NT_TONE_ALERT:
		case NT_TONE_BUSY:
		case NT_TONE_OK:
		case NT_TONE_CW:
    		if (*Data >= 0x01)
            {
				if (Data[1] < maxRoutingSlots) {
					ExternalTonAnalog[(int)((char)Data[1])] = Function; 
					if (Function != NT_TONE_OFF) {
						ExternalTonAnalogCount[(int)((char)Data[1])] = 0;
					}
					ExternalTonAnalogTimer[(int)((char)Data[1])] = 0; 
                	return 0;
				}
            }
            break;
        case WIDEBAND:
    		if (*Data >= 0x02)
            {
				if (Data[1] < maxRoutingSlots) {
                    Codec_Set_HwWidebandMode(Data[1], Data[2]);
                	return 0;
				}
            }
            break;
        case EQUALIZER:
    		if (*Data >= 0x04)
            {
				if (Data[1] < maxRoutingSlots) {
                    Codec_Set_Equalizer(Data[1], Data[2], Data[3], Data[4]);
                	return 0;
				}
            }
            break;
        case NT_TONE_DTMF:
#if defined(_USE_FPGA_)
    		if (*Data >= 0x03)
            {
				if (Data[1] < maxRoutingSlots) {
					unsigned int i = (External_DTMF_String_InCount[(int)((char)Data[1])] & (MAX_DIAL_BUFFER-1));
					External_DTMF_String[(int)((char)Data[1])][i] = Data[2];
					i = ((i + 1) & (MAX_DIAL_BUFFER-1));
					if (i != External_DTMF_String_OutCount[(int)((char)Data[1])]) {
						External_DTMF_String_InCount[(int)((char)Data[1])] = i;
						ExternalTonAnalog[(int)((char)Data[1])] = Function; 
					}
                	return 0;
				}
            }
#endif/*--- #if defined(_USE_FPGA_) ---*/
            break;
#endif /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
        default:
    		return 2;
    };
	return (unsigned int)CLASSab;
}

/****************************************************************************
 ****************************************************************************/
void AnalogCodecInd(void (*ManuINDCodec)(unsigned int Function, unsigned char* Data)) {
    int         i;
    char        Data[3];

    if (InitAB_TRUE == 0) return;

	Data[0] = 2;
	for (i = 0; i<maxSlots; i++)
	{
		Data[1] = (char)i;
		if (StateSL_Analog[i] != OldStateSL[i])
		{
			Data[2] = (char)(StateSL_Analog[i] & (ONHOOK | OFFHOOK | NOSLIC | NOCODEC));
			OldStateSL[i] = StateSL_Analog[i];
			OldSlotTon[i] = SlotTon_Analog[i];
			OldRingFaktor[i] = RingFaktor_Analog[i];
			DigitP_Analog[i] = 0;
			ManuINDCodec(AnalogINDHookStatus, (unsigned char*)Data);
		};
		if ((char)SlotTon_Analog[i] != (char)OldSlotTon[i])
		{
			Data[2] = SlotTon_Analog[i];
			OldSlotTon[i] = SlotTon_Analog[i];
			ManuINDCodec(AnalogINDTonStatus, (unsigned char*)Data);
		};
		if (StateSL_Analog[i] & OFFHOOK)
		{
			if (DigitT_Analog[i] > 0)
			{
				Data[2] = DigitT_Analog[i];
				DigitT_Analog[i] = 0;
				ManuINDCodec(AnalogINDDTMFStatus, (unsigned char*)Data);
			};
			if (DigitP_Analog[i] > 0)
			{
				Data[2] = DigitP_Analog[i];
				DigitP_Analog[i] = 0;
				ManuINDCodec( AnalogINDIWFStatus, (unsigned char*)Data);
			};
			if (FLASH_Analog[i] > 0)
			{
				Data[2] = FLASH_Analog[i];
				FLASH_Analog[i] = 0;
				ManuINDCodec(AnalogINDFlashStatus, (unsigned char*)Data);
			};
		}
		else
		{
			if (((char)RingFaktor_Analog[i] == 0) && ((char)OldRingFaktor[i] != 0)) 
			{ /* nur eigenstaendiges Ringoff nach oben melden */
				Data[2] = (char)RingFaktor_Analog[i];
				OldRingFaktor[i] = RingFaktor_Analog[i];
				ManuINDCodec(AnalogINDRingStatus, (unsigned char*)Data);
			}
		}
	}
#if defined(_USE_POTS_) && defined(AR7_FON2)
	for (i = 0; i<MaxPotsSlot; i++) {
		if (POTS_CauseSlot[i] != -1) {
				char Data[4];
				Data[0] = 3;
				Data[1] = (char)i;
				Data[2] = (char)POTS_CauseSlot[i];
				Data[3] = (char)(POTS_CauseSlot[i]>>8);
				POTS_CauseSlot[i] = (unsigned)-1;
				ManuINDCodec(POTSEstablishConf, (unsigned char*)Data);
		}
		if (POTS_NumberSlot[i] != NULL) {
			char Data[32+2];
			int j = 0;
			Data[1] = (char)i;
			while(j<31) {
				if (POTS_NumberSlot[i][j] == 0) break;
				Data[2+j] = POTS_NumberSlot[i][j];
				j++;
			}
			Data[2+j] = 0;
			Data[0] = 2 + j;
			POTS_NumberSlot[i] = NULL;
			ManuINDCodec(POTSIncomingInd, (unsigned char*)Data);
		}
	}
#endif /*--- #if defined(_USE_POTS_) && defined(AR7_FON2) ---*/
#if defined(_USE_FPGA_)
    {
        unsigned char CtrlData[13];
        if(Codec_ChannelControl(&CtrlData[1])) {
            CtrlData[0] = 12;
            ManuINDCodec(ChannelControlInd, CtrlData);
        }
    }
#endif/*--- #if defined(_USE_FPGA_) ---*/
}


