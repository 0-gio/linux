/*---------------------------------------------------------------------------*\

 * $Id: cap_pro.c 1.78 2006/10/16 17:09:31Z strevisany Exp $

 * $Log: cap_pro.c $
 * Revision 1.78  2006/10/16 17:09:31Z  strevisany
 * Revision 1.77  2006/07/12 07:10:41Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.76  2005/11/24 11:51:36Z  strevisany
 * - B-channel Maske fuer Leased line wird nicht korrekt kopiert, bei linux jetzt schon
 * Revision 1.75  2005/08/05 15:08:51Z  strevisany
 * Revision 1.74  2005/06/20 08:50:22Z  strevisany
 * - 16Bit-Linear-B-Protokoll dazu
 * Revision 1.73  2005/02/23 14:46:33Z  strevisany
 * - Zugrif.h berichtigt
 * Revision 1.72  2005/02/18 13:41:05Z  strevisany
 * - V110 raus bei FritzX
 * Revision 1.71  2005/02/18 12:05:52Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.70  2005/02/16 14:39:52Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.69  2005/02/10 13:40:47Z  MPlein
 * -MP:Warnings
 * Revision 1.68  2005/02/10 13:09:47Z  MPlein
 * Warnings
 * Revision 1.67  2005/02/08 16:10:10Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.66  2004/08/06 10:22:08Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.65  2004/07/07 12:41:40Z  ugillieron
 * Revision 1.64  2004/06/17 07:56:18Z  strevisany
 * Defines bereinigt
 * Revision 1.63  2004/06/02 07:55:31Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.62  2004/05/26 08:13:50Z  broesicke
 * Revision 1.61  2002/02/13 16:07:10Z  NPansch
 * - NP: Konvertierungsfehler beim Auslesen der ATM-Parameter beseitigt
 * Revision 1.60  2002/01/10 08:44:21Z  MPommerenke
 * Revision 1.59  2001/08/30 15:57:48Z  Strevisany
 * - ST: Anpassung an ARM/Aladin3
 * Revision 1.58  2001/07/18 09:40:54Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.57  2001/06/07 07:41:09Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.56  2001/05/31 11:41:07Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.55  2001/05/18 11:36:20Z  mplein
 * -MP: ATM-Patchvalues an falscher Stelle kopiert
 * Revision 1.54  2001/05/16 15:50:43Z  mplein
 * -MP: Warning eleminiert f¸r ATM
 * Revision 1.53  2001/05/16 15:46:49Z  mplein
 * -MP: ATM-Default-Parameter als Patchvalue
 * Revision 1.52  2001/05/08 15:37:06Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.51  2000/10/23 14:26:24Z  HJOrtmann
 * Revision 1.50  2000/07/10 14:22:43Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.49  2000/05/10 10:51:45Z  HJOrtmann
 * - HJO: ISO3309  und FRITZ!DataServer (B3Protokoll) ermˆglicht
 * Revision 1.48  2000/03/27 10:27:27Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (Slash)
 * Revision 1.47  2000/02/02 13:07:21Z  MPommerenke
 * - MaPom: ‰nderungen wegen GSM:HSCSD
 * Revision 1.46  2000/01/26 09:13:56Z  HJOrtmann
 * - HJO/KL: Fehler wg. Festverbindungen und SelectBProtocol
 * Revision 1.45  2000/01/24 14:38:28Z  MPommerenke
 * - MaPom:/Klinde: misaligned word access
 * Revision 1.44  1999/12/09 09:38:12Z  HJOrtmann
 * - HJO: Cut&Paste Fehler AUTOCOMPRESS fixed
 * Revision 1.43  1999/09/10 14:11:54Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.42  1999/09/10 09:03:17Z  HJOrtmann
 * - HJO: analog.h unterst¸tzt a/u law Coding
 * Revision 1.41  1999/08/23 14:18:26Z  HJOrtmann
 * - HJO: Fehler bei Protokollwahl: erst komplett alle Parameter sammeln
 * Revision 1.40  1999/08/19 13:47:05Z  HJOrtmann
 * - HJO: bei Fehlern Defaultwert incl. BChannelOperation restaurieren
 * Revision 1.39  1999/08/03 09:53:22Z  HJOrtmann
 * - HJO: E1 Schnittstelle
 * Revision 1.38  1999/08/02 12:02:15Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.37  1999/05/31 12:40:31  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.36  1999/04/06 10:42:54  HJOrtmann
 * - MP: AUTOFRAME auch ohne COMPRESSION
 * Revision 1.35  1999/03/30 11:21:29  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.34  1999/03/02 13:02:06  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.33  1999/02/25 13:49:30  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.32  1999/01/06 10:35:37  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.31  1998/11/20 13:03:49  HJOrtmann
 * - MP: neues B3 Protokoll FritzServer (X.25/X.75)
 * Revision 1.30  1998/11/11 14:44:05  HJOrtmann
 * - HJO: VCOMM1(hd) ohne V.110, VCOMM2 (fd) mit V.110
 * Revision 1.29  1998/09/01 15:46:13  HJOrtmann
 * - HJO/Diego: VCOMM zur Zeit ohne V.110
 * Revision 1.28  1998/09/01 10:39:02  HJOrtmann
 * - HJO: CAPI_ProtocolSetParameter neue Schnittstelle
 *        SELECT_B_PROTOCOL ignoriert CAPI Parameter
 *        BChannelInformation wg. Festverbindungen und CAPI 1.1
 * Revision 1.27  1998/07/27 08:23:12  HJOrtmann
 * - HJO: BChannelInformation 4 zulassen
 * Revision 1.26  1998/04/21 13:32:08  HJOrtmann
 * - HJO: bei DKanal only vorerst kein ChannelAlloc testen
 * Revision 1.25  1998/04/15 11:28:44  HJOrtmann
 * - HJO/KL: ChannelAlloc/Leased Line nach CAPI 2.0
 * Revision 1.24  1998/03/02 17:15:19  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.23  1998/02/16 14:13:49  HJOrtmann
 * - HJO: Default f¸r MODEM: max. Baudrate
 * Revision 1.22  1997/12/19 11:41:14  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.21  1997/12/12 13:25:20  HJOrtmann
 * - HJO: Resume integriert
 * Revision 1.20  1997/10/28 17:18:24  hjortmann
 * - HJO: Support of B3 Protocol MODEM
 * Revision 1.19  1997/08/22 13:37:16  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.18  1997/07/28 14:37:56  HJOrtmann
 * - HJO: BChannelInfo tolerant behandeln
 * Revision 1.17  1997/04/23 08:36:31  HJORTMANN
 * - HJO: BChannelAlloc ein Byte mehr kopieren (fÅr D-Kanal)
 * Revision 1.16  1997/04/22 12:46:52  HJORTMANN
 * - HJO: BChannelAlloc mu· leere Struktur berÅcksichtigen
 * Revision 1.15  1997/04/21 15:38:42  HJORTMANN
 * - HJO: BChannelAlloc integriert; erweiterte E1 Schnittstelle
 * Revision 1.14  1997/03/07 09:52:45  HJORTMANN
 * - HJO: Syntax
 * Revision 1.13  1997/03/07 09:32:49  HJORTMANN
 * - HJO/MP: MODEM UnterstÅtzung
 * Revision 1.12  1997/01/30 14:59:54  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.11  1997/01/14 16:25:42  HJORTMANN
 * - HJO: statt D3_BCh lieber CAP_PLCIBCHAN benutzen
 * Revision 1.10  1996/12/04 09:47:42  HJORTMANN
 * - HJO: Parameter fÅr AKT_REQ Åber MEM_Sub* alloziieren
 *        ACHTUNG: mu· in B1 ebenfalls geÑndert sein!
 * Revision 1.9  1996/11/01 12:32:28  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.8  1996/10/28 16:19:59  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.7  1996/10/24 12:24:25  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.6  1996/10/10 13:04:36  HJORTMANN
 * - HJO: Default Stopbits auch fÅr ISO3309
 * Revision 1.5  1996/10/10 13:01:53  DFRIEDEL
 * - Diego: V110 Default Stopbits korrigiert
 * Revision 1.4  1996/09/17 10:25:50  HJORTMANN
 * - HJO/MaPom : Integration GSM (M1 Festnetz) erster Schritt
 * Revision 1.3  1996/09/09 10:48:37  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.2  1996/09/05 17:54:17  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.1  1996/08/19 17:39:13  HJORTMANN
 * Initial revision
 * Revision 1.15  1996/07/24 16:33:01  HJORTMANN
 * - HJO: Support von T30Ext. und 'neue' T30 B3 Schnittstelle
 * Revision 1.14  1996/07/23 16:03:13  HJORTMANN
 * - HJO: Protokoll T30Ext hinzu
 * Revision 1.13  1996/07/19 10:52:08  HJORTMANN
 * - HJO: und nun die richtigen V.120 Defaultwerte...
 * Revision 1.12  1996/07/19 10:41:40  HJORTMANN
 * - HJO: Defaultwerte fÅr V.120 beachten
 * Revision 1.11  1996/07/18 16:47:51  HJORTMANN
 * - HJO: V.120 als Protokoll freigeben
 * Revision 1.10  1996/07/05 16:42:39  HJORTMANN
 * - HJO: Compression per Default patchbar
 * Revision 1.9  1996/06/17 17:39:13  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.8  1996/06/10 10:32:53  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          T30configuration-Parameter T30initiator berÅcksichtigen
 * Revision 1.7  1996/05/28 17:40:23  HJORTMANN
 * - HJO: V.110 sync erlauben
 * Revision 1.6  1996/05/14 11:46:58  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.5  1996/05/03 10:17:46  HJORTMANN
 * -HJO: öbersetzbar fÅr #define PICO
 * Revision 1.4  1996/04/23 16:50:22  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.3  1996/04/16 13:05:36  DFRIEDEL
 * -Diego: Funktion CAPI_SetProtocolParameter wird u.U. fÅr einen PLCI
 *         aufgerufen, der nicht Owned ist, deshalb wird die ApplId aus
 *         der cmsg geholt
 * Revision 1.2  1996/03/11 16:52:47  HJORTMANN
 * - MP: DefaultAdresse X.31 richtig setzen
 * Revision 1.1  1996/03/08 16:21:40  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include <stdarg.h>


#include "queues.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "b3_data.h"
#endif
#include "capi20.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "b3_mgt.h"
#endif
#include "cap20.h"
#include "cap20d.h"
#include "cap20b.h"
#include "cap_pro.h"
#include "err20.h"
#if !defined(D2L) || defined(D2L_NT)
#include "b2.h"
#endif
#include "mem_sub.h"
#include "utils/lower.h"
#include "channel.h"
#if !defined(_transputer)
#include "zugriff.h"
#endif
#include "e1.h"
#if defined (AUTOFRAME) || defined(COMPRESSION)
# include "patch.h"
#endif /*--- #if defined (AUTOFRAME) || defined(COMPRESSION) ---*/
#if defined (GSM)
#include "gsm.h"
#endif

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#define     B1_PROTOKOLL(x) (         ( (_cdword)(x) & 0xff)        )
#define     B2_PROTOKOLL(x) (         ( (_cdword)(x) & 0xff)  << 8  )
#define     B3_PROTOKOLL(x) (         ( (_cdword)(x) & 0xff)  << 16 )

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cdword ValidProtocolCombinations[] = {
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
#   if (! defined(NO_BCHANNEL))
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined (T90)
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined (X25)
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined(COMPRESSION)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   if defined (T90)
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined (X25)
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_V42) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_V42) | B1_PROTOKOLL(CAP20_B1_V110sync)),
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   endif /* COMPRESSION */
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_HDLC64)),
#   if (! defined(NO_BCHANNEL))
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined (V120)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_ASYNC)  | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_ASYNC)  | B1_PROTOKOLL(CAP20_B1_V110sync)),
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_TRANSP) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_TRANSP) | B1_PROTOKOLL(CAP20_B1_V110sync)),
#   endif
#   if defined (X31)
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_LAPD) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
#   endif
#   if defined(DTRANSP_OVER_B)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_DTranspOverB) | B1_PROTOKOLL(CAP20_B1_HDLC64)),
#   endif /* defined(DTRANSP_OVER_B) */
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_Bit64 )),
#   if !defined(VCOMM1) && (!defined(FRITZX) || defined(V110))
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_V110  )),
#   endif
#if defined(FAX) || defined(PCMROUTER_FAX)
    B3_PROTOKOLL(CAP20_B3_T30   )  | (B2_PROTOKOLL(CAP20_B2_T30 ) | B1_PROTOKOLL(CAP20_B1_T30   )),
    B3_PROTOKOLL(CAP20_B3_T30Ext)  | (B2_PROTOKOLL(CAP20_B2_T30 ) | B1_PROTOKOLL(CAP20_B1_T30   )),
#   endif
#if defined(PCMROUTER_CLEARCHANNEL)
    B3_PROTOKOLL(CAP20_B3_MODEM)  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_Bit64)),
#if defined(PCMROUTER_CODEC)
    B3_PROTOKOLL(CAP20_B3_MODEM)  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_CAPICODEC)),
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
#   endif
#   if defined (BCHAN_EXTERNAL)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_EXTERNAL)),
#   endif
#   if defined(MODEM)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_MODEM)),
    B3_PROTOKOLL(CAP20_B3_MODEM )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_MODEM)),
#   if defined(B2V42LAPM)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V42LAPM) | B1_PROTOKOLL(CAP20_B1_V42LAPM)),
    B3_PROTOKOLL(CAP20_B3_MODEM )  | (B2_PROTOKOLL(CAP20_B2_V42LAPM) | B1_PROTOKOLL(CAP20_B1_V42LAPM)),
#   endif /* defined(B2V42LAPM) */
#   endif

#   if defined (MOBILE)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_RLP_SYNC)),
#   endif

#   if defined (GSM)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   if defined (T90)
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   endif
#   if defined (X25)
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_X75 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   endif
#   if defined(COMPRESSION)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   if defined (T90)
    B3_PROTOKOLL(CAP20_B3_T90   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   endif
#   if defined (X25)
    B3_PROTOKOLL(CAP20_B3_X25   )  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
    B3_PROTOKOLL(CAP20_B3_AVMFRITZSERVER)  | (B2_PROTOKOLL(CAP20_B2_V42) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
    B3_PROTOKOLL(CAP20_B3_X25DCE)  | (B2_PROTOKOLL(CAP20_B2_V42 ) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   endif
#   endif /* COMPRESSION */
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul)  | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   if defined (V120)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_ASYNC)  | B1_PROTOKOLL(CAP20_B1_ISO3309)),
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_V120_TRANSP) | B1_PROTOKOLL(CAP20_B1_ISO3309)),
#   endif
#   endif   /*----- GSM -----*/
#if defined(LINEAR_SUPPORT)
    /*--- 5010 & 5012 ---*/
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_Bit64Linear)),
#endif/*--- #if defined(LINEAR_SUPPORT) ---*/
#if defined(PCMROUTER_WIDEBAND)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_Bit64Linear16KHZ)),
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_CODEC)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_CAPICODEC)),
#if defined(PCMROUTER_WIDEBAND)
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_CAPICODEC16KHZ)),
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
    (_cdword) -1
};
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(ATM)
static _cdword DslValidProtocolCombinations[] = {
    B3_PROTOKOLL(CAP20_B3_Nul   )  | (B2_PROTOKOLL(CAP20_B2_Nul ) | B1_PROTOKOLL(CAP20_B1_ATM)),
#   if defined(PPPoEther)
    B3_PROTOKOLL(CAP20_B3_PPPOE )  | (B2_PROTOKOLL(CAP20_B2_PPPOE ) | B1_PROTOKOLL(CAP20_B1_ATM)),
#   endif
    (_cdword) -1
};
#endif /* defined(ATM) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword CAP_ProtocolSetProfile (PLCI p, _cword B3Protocol, _cword B2Protocol, _cword B1Protocol) {
    _cdword Profile;
    int i;
    /*--- !!!! ist PLCI.Interface schon init ??? ---*/
    _cdword *i32 = (_cdword *)CAPI_GetProfile(CAP_PLCIInterface(p));
    _cdword *pValidProtocolCombinations;

    /*--- CA_PRINTF("CAP_PLCIProtocol CAP_ProtocolSetProfile=%x %x %x\n", B3Protocol, B2Protocol, B1Protocol); ---*/

    if ( ! (((_cdword)1 << B1Protocol) & EXTRACT_DWORD(&i32[2])))
        return ERR_B1ProtocolNotSupported;

    if ( ! (((_cdword)1 << B2Protocol) & EXTRACT_DWORD(&i32[3])))
        return ERR_B2ProtocolNotSupported;

    if ( ! (((_cdword)1 << B3Protocol) & EXTRACT_DWORD(&i32[4])))
        return ERR_B3ProtocolNotSupported;

    Profile = B3_PROTOKOLL(B3Protocol) | B2_PROTOKOLL(B2Protocol) | B1_PROTOKOLL(B1Protocol);

#   if defined(ATM)
    if (CAP_PLCIInterface(p) == *GET_PATCH_VALUE(CAP_PLCIInterface(p), PATCH_DSLCONTROLLER_INDEX)) {
        pValidProtocolCombinations = &DslValidProtocolCombinations[0];
    }
    else
#   endif /* defined(ATM) */
    {
        pValidProtocolCombinations = &ValidProtocolCombinations[0];
    }
    for (i = 0; (*pValidProtocolCombinations) != (_cdword) -1; i++) {
        if ((*(pValidProtocolCombinations++)) == Profile) {
            CAP_PLCIProtocol(p)->B3Proto = (_cap20_B3Protocol) B3Protocol;
            CAP_PLCIProtocol(p)->B2Proto = (_cap20_B2Protocol) B2Protocol;
            CAP_PLCIProtocol(p)->B1Proto = (_cap20_B1Protocol) B1Protocol;
            return 0;
        }
    }
    return ERR_BProtocolCombinationNotSupported;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CopyElems (_cstruct Parameter, char *format, ...) {
    va_list marker;
    _cword      structlen, actpos;
    unsigned char   *b;
    int             *i;


    structlen = (_cword) *Parameter;
    if (structlen == 0) return 0;

    Parameter += 1;

    if (structlen == 0xff) {
        structlen = EXTRACT_WORD(Parameter);
        Parameter += sizeof (_cword);
    }

    actpos = 0;
    va_start(marker, format);
    while (*format) {
        switch (*format) {
        case 'b':
            b = va_arg(marker, unsigned char *);
            *b = *(Parameter + actpos);
            actpos += sizeof (unsigned char);
            break;
        case 'w':
            i = (int *) va_arg(marker, _cword *);
            *i = (int) EXTRACT_WORD(Parameter + actpos);
            actpos += sizeof (_cword);
            break;
        }
        if (actpos == structlen) return 0;
        if (actpos > structlen) return -1;
        format++;
    }
    return 0;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL))
static _cap20_B1ParamsV110 DefaultB1ParamsV110 = { 0, 8, 0, 0};
#endif
#if defined (ATM)
static _cap20_B1ParamsATM   DefaultB1ParamsATM = { 1, 0, 32 };
#endif
#if defined (MODEM)
static _cap20_B1ParamsModem DefaultB1ParamsModem = { 0, 8, 0, 0, 0, 0};
#endif
#if defined (GSM)
static _cap20_B1ParamsISO3309 DefaultB1ParamsISO3309 = { 9600, 8, 0, 0, ISO3309_MODE_DEFAULT};
static _cap20_B1ParamsISO3309 DefaultB1ParamsISO3309HSCSD = { 38400, 8, 0, 0, ISO3309_MODE_DEFAULT};
#endif
static _cap20_B2ParamsX75  DefaultB2ParamsX75  = {{0x03, 0x01, 8, 7}, {0} };
#if defined(V120)
static _cap20_B2ParamsX75  DefaultB2ParamsV120 = {{0x00, 0x01, 128, 7}, {0} };
#endif
#if defined(COMPRESSION)
static _cap20_B2ParamsV42  DefaultB2ParamsV42  = {{0x03, 0x01, 8, 7},
                                                   0, 2048, 250
                                                 };
#endif
#if defined(B2V42LAPM)
static _cap20_B2ParamsV42LapM  DefaultB2ParamsV42LapM  = 0;
#endif /* defined(B2V42LAPM) */
#if defined (X31)
static _cap20_B2ParamsX75  DefaultB2ParamsX31  = { 0x03, 0x01, 128, 3, {0} };
#endif
#if defined (X25)
static _cap20_B3ParamsX25  DefaultB3ParamsX25  = { 0, 0, 1, 1, 0, 0, 8, 2};
#endif
#if defined(FAX) || defined(PCMROUTER_FAX)
static _cap20_B1ParamsT30  DefaultB1ParamsT30    = { 0, 0};
static _cap20_B3ParamsT30  DefaultB3ParamsT30    = { 0, 0, {0}, {0} };
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _cword SetBChannelAllocMode (_cmsg *cmsg, PLCI plci) {
    _cword __far *pi;

    /*----- initial: kein besonderes ChannelAlloc -----*/
    CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation = (unsigned) -1;
    memset (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_MaskArray,
            0xff,
            sizeof (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_MaskArray)
           );

    if (cmsg->BProtocol == CAPI_DEFAULT)
        return 0;
    if (cmsg->AdditionalInfo == CAPI_DEFAULT)
        return 0;
    if (cmsg->BChannelinformation == NULL)
        return 0;
    if (cmsg->BChannelinformation[0] == 0)
        return 0;
    if (cmsg->BChannelinformation[0] < 2)
        return 0;
    pi = (_cword __far *)&cmsg->BChannelinformation[1];
    switch (EXTRACT_WORD(&pi[0])) {
    case 0:
    case 1:
    case 2:
    case 4:
        return 0;
    case 3:
        if (cmsg->BChannelinformation[0] < (2*sizeof(_cword)+ 1 + B_MAXCHANNEL
#if defined(VIRTUAL_SIP_BCHANNEL)
											- VIRTUAL_SIP_BCHANNEL
#endif       /*----- BChannel allocation  -----*/
        									))
            return ERR_IllegalMessageParameterCoding;

        CAP_PLCIProtocol(plci)->BChannelInformation.BCH_Operation = EXTRACT_WORD(&pi[1]);
        CAP_PLCIInitiator(plci) = ((EXTRACT_WORD(&pi[1])) == 0);
        _fmemcpy (
            CAP_PLCIProtocol(plci)->BChannelInformation.BCH_MaskArray,
            (BYTE __far *)&pi[2],
#if defined __linux__
            /*--- mbahr: erst mal nur f¸r FBox gefixed ---*/
            min(((cmsg->BChannelinformation[0] - 2* sizeof(_cword))), sizeof (CAP_PLCIProtocol(plci)->BChannelInformation.BCH_MaskArray))
#else/*--- #if defined __linux__ ---*/
            /*--- mbahr: ????? ---*/
            1+B_MAXCHANNEL
#endif/*--- #else ---*//*--- #if defined __linux__ ---*/
        );
        return 0;
    }
    return ERR_IllegalMessageParameterCoding;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cword CAPI_ProtocolSetParameter (_cmsg *cmsg, PLCI p, int ApplIndex, BOOL ChannelAlloc) {
    _cword                      ApplId;
    _cword                      RetVal;
#   if defined (GSM)
    BOOL                        ISO3309Mapped = CALL_TYPE__NORMAL;
#   endif


    if (cmsg->BProtocol == CAPI_DEFAULT) {
        memset (CAP_PLCIProtocol(p), 0, sizeof (*CAP_PLCIProtocol(p)));
    }

#   if defined(GSM)
    switch(CAP_PLCIIsMobile(p)) {
        case ISO3309_MODE_OFF:
            break;
        case ISO3309_MODE_DEFAULT:
        case ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST:
        case ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST:
        case ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST:
            switch(SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg)) {
                case CAP20_B1_HDLC64:
                case CAP20_B1_V110sync:
                    SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg) = CAP20_B1_ISO3309;
                    ISO3309Mapped = CALL_TYPE__GSM9600;
                    break;
            }
            break;
        case ISO3309_MODE_PPP_CRC_HSCSD:
            switch(SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg)) {
                case CAP20_B1_HDLC64:
                case CAP20_B1_V110sync:
                    SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg) = CAP20_B1_ISO3309;
                    ISO3309Mapped = CALL_TYPE__GSM38400;
                    break;
            }
            break;
    }
#   endif

    /* check protocol combination */
    RetVal = CAP_ProtocolSetProfile (p,
                SELECT_B_PROTOCOL_REQ_B3PROTOCOL(cmsg),
                SELECT_B_PROTOCOL_REQ_B2PROTOCOL(cmsg),
                SELECT_B_PROTOCOL_REQ_B1PROTOCOL(cmsg)
            );

    if (RetVal) return RetVal;

    if (ApplIndex == -1) {
        ApplId = CAP_PLCIApplId(p);
    }
    else {
        ApplId = CAP_PLCIApplIdbyI(p, ApplIndex);
    }

    CAP_PLCIProtocol(p)->MaxDataBlkSize = CA_BLOCKSIZE(ApplId);
    CAP_PLCIProtocol(p)->Initiator = CAP_PLCIInitiator(p);
    CAP_PLCIProtocol(p)->aLaw = U_LAW ? 0 : 1;

    if (ChannelAlloc) {
        RetVal = SetBChannelAllocMode (cmsg, p);
        if (RetVal) return RetVal;
    }


    RetVal = ERR_IllegalMessageParameterCoding;

#   define CStructIsEmpty(s)   (((s == 0) || (*s == 0)))
/*---------------------------------------------------------------------------*\
    check B1protocol parameter format and fill PLCIProtocol->B1Params
\*---------------------------------------------------------------------------*/
    switch (CAP_PLCIProtocol(p)->B1Proto) {

#   if defined (GSM)
    case CAP20_B1_ISO3309:
        if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg)) || ISO3309Mapped) {
            if(ISO3309Mapped == CALL_TYPE__GSM38400) {
                memcpy (&CAP_PLCIProtocol(p)->B1Params,
                        &DefaultB1ParamsISO3309HSCSD,
                        sizeof(DefaultB1ParamsISO3309HSCSD));
            } else {
                memcpy (&CAP_PLCIProtocol(p)->B1Params,
                        &DefaultB1ParamsISO3309,
                        sizeof(DefaultB1ParamsISO3309));
            }
            CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_options = CAP_PLCIIsMobile(p);
        }
        else {
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg),
                    "wwwww",
                    &CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_rate,
                    &CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_bits,
                    &CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_parity,
                    &CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_stopbits,
                    &CAP_PLCIProtocol(p)->B1Params.p_ISO3309.ISO3309_options)
                ) {
                    goto ERROR;
            }
        }
        break;
#   endif

#   if defined(MODEM)
    case CAP20_B1_MODEM:
        if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg))) {
            memcpy (&CAP_PLCIProtocol(p)->B1Params,
                    &DefaultB1ParamsModem,
                    sizeof(DefaultB1ParamsModem));
        }
        else {
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg),
                    "wwwwww",
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_rate,
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_bits,
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_parity,
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_stopbits,
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_options,
                    &CAP_PLCIProtocol(p)->B1Params.p_Modem.Modem_speed_neg)
                ) {
                    goto ERROR;
            }
        }
        break;
#   endif

#   if (! defined(NO_BCHANNEL))
    case CAP20_B1_V110:
        if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg))) {
            memcpy (&CAP_PLCIProtocol(p)->B1Params,
                    &DefaultB1ParamsV110,
                    sizeof(DefaultB1ParamsV110));
        }
        else {
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg),
                    "wwww",
                    &CAP_PLCIProtocol(p)->B1Params.p_V110.V110_rate,
                    &CAP_PLCIProtocol(p)->B1Params.p_V110.V110_bits,
                    &CAP_PLCIProtocol(p)->B1Params.p_V110.V110_parity,
                    &CAP_PLCIProtocol(p)->B1Params.p_V110.V110_stopbits)
                ) {
                    goto ERROR;
            }
        }
        break;
#   endif

#if defined(FAX) || defined(PCMROUTER_FAX)
    case CAP20_B1_T30:
        if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg))) {
            memcpy (&CAP_PLCIProtocol(p)->B1Params,
                    &DefaultB1ParamsT30,
                    sizeof(DefaultB1ParamsT30));
        }
        else {
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg),
                    "ww",
                    &CAP_PLCIProtocol(p)->B1Params.p_T30.T30_Rate,
                    &CAP_PLCIProtocol(p)->B1Params.p_T30.T30_Level)
            ) {
                goto ERROR;
            }
        }
        break;
#   endif

#   if defined(ATM)
    case CAP20_B1_ATM:
        if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg))) {
            char *AtmAdr;

            AtmAdr = GET_PATCH_VALUE
                     (CAP_PLCIInterface(p), PATCH_ATMVCC_INDEX);
            DefaultB1ParamsATM.ATM_VCC = (unsigned)
                                         (((unsigned char)AtmAdr[1]) | (((unsigned char)AtmAdr[0]) << 8));
            AtmAdr = GET_PATCH_VALUE
                     (CAP_PLCIInterface(p), PATCH_ATMVPI_INDEX);
            DefaultB1ParamsATM.ATM_VPI = (unsigned)
                                         (((unsigned char)AtmAdr[1]) | (((unsigned char)AtmAdr[0]) << 8));
            AtmAdr = GET_PATCH_VALUE
                     (CAP_PLCIInterface(p), PATCH_ATMVCI_INDEX);
            DefaultB1ParamsATM.ATM_VCI = (unsigned)
                                         (((unsigned char)AtmAdr[1]) | (((unsigned char)AtmAdr[0]) << 8));

            memcpy (&CAP_PLCIProtocol(p)->B1Params,
                    &DefaultB1ParamsATM,
                    sizeof(DefaultB1ParamsATM));
        }
        else {
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B1CONFIGURATION(cmsg),
                    "www",
                    &CAP_PLCIProtocol(p)->B1Params.p_ATM.ATM_VCC,
                    &CAP_PLCIProtocol(p)->B1Params.p_ATM.ATM_VPI,
                    &CAP_PLCIProtocol(p)->B1Params.p_ATM.ATM_VCI)
            ) {
                goto ERROR;
            }
        }
        break;
#   endif
    case CAP20_B1_HDLC64:
    case CAP20_B1_Bit64:
#if defined(LINEAR_SUPPORT)
    case CAP20_B1_Bit64Linear:
#endif/*--- #if defined(LINEAR_SUPPORT) ---*/
#if defined(PCMROUTER_WIDEBAND)
    case CAP20_B1_Bit64Linear16KHZ:       
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#if defined(PCMROUTER_CODEC)
    case CAP20_B1_CAPICODEC:       
#if defined(PCMROUTER_WIDEBAND)
    case CAP20_B1_CAPICODEC16KHZ:       
#endif/*--- #if defined(PCMROUTER_WIDEBAND) ---*/
#endif/*--- #if defined(PCMROUTER_CODEC) ---*/
    case CAP20_B1_V110sync:
    case CAP20_B1_HDLC64Inv:
    case CAP20_B1_Bit56:
    case CAP20_B1_EXTERNAL:
        break;
    }


/*---------------------------------------------------------------------------*\
    check B2protocol parameter format and fill PLCIProtocol->B2Params
\*---------------------------------------------------------------------------*/
    switch (CAP_PLCIProtocol(p)->B2Proto)
    {
        case CAP20_B2_X75:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B2Params,
                        &DefaultB2ParamsX75,
                        sizeof(DefaultB2ParamsX75));
                break;
            }
            goto GET_X75_PARAMS;

#       if defined(V120)
        case CAP20_B2_V120_ASYNC:
        case CAP20_B2_V120_TRANSP:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B2Params,
                        &DefaultB2ParamsV120,
                        sizeof(DefaultB2ParamsV120));
                break;
            }
            goto GET_X75_PARAMS;
#       endif

#       if defined (X31)
        case CAP20_B2_LAPD:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B2Params,
                        &DefaultB2ParamsX31,
                        sizeof(DefaultB2ParamsX75));
                break;
            }
            goto GET_X75_PARAMS;
#       endif

        GET_X75_PARAMS:
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg),
                    "bbbb",
                    &CAP_PLCIProtocol(p)->B2Params.p_X75.X75_Base.X75_addressA,
                    &CAP_PLCIProtocol(p)->B2Params.p_X75.X75_Base.X75_addressB,
                    &CAP_PLCIProtocol(p)->B2Params.p_X75.X75_Base.X75_ModuloMode,
                    &CAP_PLCIProtocol(p)->B2Params.p_X75.X75_Base.X75_WindowSize)
            ) {
                goto ERROR;
            }
            break;

#       if defined(B2V42LAPM)
        case CAP20_B2_V42LAPM:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B2Params,
                        &DefaultB2ParamsV42LapM,
                        sizeof(DefaultB2ParamsV42LapM));
                break;
            }
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg),
                    "w",
                    &CAP_PLCIProtocol(p)->B2Params.p_V42LapM.LapM_Options)
            ) {
                goto ERROR;
            }
            break;
#       endif /* defined(B2V42LAPM) */
#       if defined(COMPRESSION)
        case CAP20_B2_V42:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B2Params,
                        &DefaultB2ParamsV42,
                        sizeof(DefaultB2ParamsV42));
                break;
            }
            if (
                CopyElems (SELECT_B_PROTOCOL_REQ_B2CONFIGURATION(cmsg),
                    "bbbbwww",
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.X75_Base.X75_addressA,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.X75_Base.X75_addressB,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.X75_Base.X75_ModuloMode,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.X75_Base.X75_WindowSize,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.V42_Direction,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.V42_ParameterP1,
                    &CAP_PLCIProtocol(p)->B2Params.p_V42.V42_ParameterP2)
            ) {
                goto ERROR;
            }
            break;
#           endif
#if defined(FAX) || defined(PCMROUTER_FAX)
        case CAP20_B2_T30:
#endif/*--- #if defined(FAX) || defined(PCMROUTER_FAX) ---*/
        case CAP20_B2_Nul:
        case CAP20_B2_SDLC:
        case CAP20_B2_PPP:
        case CAP20_B2_NulIgnoreErrors:
            break;
    }

/*---------------------------------------------------------------------------*\
    check B3protocol parameter format and fill PLCIProtocol->B3Params
\*---------------------------------------------------------------------------*/
    switch (CAP_PLCIProtocol(p)->B3Proto)
    {
#       if defined (T90)
        case CAP20_B3_T90:
#       endif
#       if defined (X25)
        case CAP20_B3_AVMFRITZSERVER :
        case CAP20_B3_X25:
        case CAP20_B3_X25DCE:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B3Params,
                        &DefaultB3ParamsX25,
                        sizeof(DefaultB3ParamsX25));
            }
            else {
                if (
                    CopyElems (SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg),
                        "wwwwwwww",
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_LIC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_HIC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_LTC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_HTC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_LOC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_HOC,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_ModuloMode,
                        &CAP_PLCIProtocol(p)->B3Params.p_X25.X25_WindowSize)
                ) {
                    goto ERROR;
                }
            }
            break;
#       endif

#if defined(FAX) || defined(PCMROUTER_FAX)
        case CAP20_B3_T30:
        case CAP20_B3_T30Ext:
            if (CStructIsEmpty(SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg))) {
                memcpy (&CAP_PLCIProtocol(p)->B3Params,
                        &DefaultB3ParamsT30,
                        sizeof(DefaultB3ParamsT30));
            }
            else {
                if (
                    CopyElems (SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg),
                        "ww",
                        &CAP_PLCIProtocol(p)->B3Params.p_T30.T30_Resolution,
                        &CAP_PLCIProtocol(p)->B3Params.p_T30.T30_Format)
                ) {
                    goto ERROR;
                }
                SCopy (CAP_PLCIProtocol(p)->B3Params.p_T30.T30_StationID,
                       SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg) + 5,
                       64);

                SCopy (CAP_PLCIProtocol(p)->B3Params.p_T30.T30_HeadLine,
                       SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg) + 5 + 1 +
                       SELECT_B_PROTOCOL_REQ_B3CONFIGURATION(cmsg)[5],
                       64);
            }
            break;
#       endif
#if defined(PCMROUTER_CLEARCHANNEL)
        case CAP20_B3_MODEM:
#endif/*--- #if defined((PCMROUTER_CLEARCHANNEL) ---*/
        case CAP20_B3_Nul:
            break;
    }


    /* Test B1protocol parameter */
    RetVal = (_cword) E1B_ProtocolTest(CAP_PLCIProtocol(p));
    if (RetVal != INF_NoError) goto ERROR;

    /* Test B2protocol parameter */
#   if defined(COMPRESSION)

    if (*GET_PATCH_VALUE(CAP_PLCIInterface(p), PATCH_AUTOCOMPRESS_INDEX) &&
        (CAP_PLCIProtocol(p)->B2Proto == CAP20_B2_X75))
    {
        CAP_PLCIProtocol(p)->B2Params.p_V42.V42_Direction = 0;
        CAP_PLCIProtocol(p)->B2Params.p_V42.V42_ParameterP1 = 2048;
        CAP_PLCIProtocol(p)->B2Params.p_V42.V42_ParameterP2 = 250;
        RetVal = (_cword) B2_ProtocolTest( CAP20_B2_V42,
                                           &CAP_PLCIProtocol(p)->B2Params,
                                           CA_BLOCKSIZE(ApplId),
                                           CAP_PLCIInitiator(p)
                                         );
    }
    else
#   endif
    {
        RetVal = (_cword) B2_ProtocolTest( CAP_PLCIProtocol(p)->B2Proto,
                                           &CAP_PLCIProtocol(p)->B2Params,
                                           CA_BLOCKSIZE(ApplId),
                                           CAP_PLCIInitiator(p)
                                         );
    }
    if (RetVal != INF_NoError) goto ERROR;

    /* Test B3protocol parameter */
    RetVal = (_cword) B3_ProtocolTest( CAP_PLCIProtocol(p)->B3Proto,
                                       &CAP_PLCIProtocol(p)->B3Params,
                                       CA_BLOCKSIZE(ApplId)
                                     );
    if (RetVal != INF_NoError) goto ERROR;

    /* everything ok, accept parameter */
    return INF_NoError;

ERROR:
    /* do not accept the new values */
    memset (CAP_PLCIProtocol(p), 0, sizeof (*CAP_PLCIProtocol(p)));
    CAP_PLCIProtocol(p)->BChannelInformation.BCH_Operation = (unsigned)-1;
    return RetVal;

#   undef CStructIsEmpty

}

/*---------------------------------------------------------------------------*\
 * Aufgerufen VOR!!! Aktivierung des B-Kanals
\*---------------------------------------------------------------------------*/
void CAPI_ProtocolActivate(PLCI p) {
    _cap20_proto    *Params;

    if (CAP_PLCIBChan(p) == UNDEF_BCHAN) {
        /*----- D Channel only ?-----*/
        return;
    }

    Params = (_cap20_proto *)MEM_SubAlloc(NULL, sizeof(_cap20_proto));
    assert (Params != NULL);
    if (!Params) return;
    *Params = *CAP_PLCIProtocol(p);

#   if defined (AUTOFRAME)
    if ((*GET_PATCH_VALUE(CAP_PLCIInterface(p), PATCH_AUTOFRAME_INDEX)) &&
         (CAP_PLCIProtocol(p)->B2Proto==CAP20_B2_Nul))
    {
        Params->B2Proto = CAP20_B2_AVM_AutoFrameMode;
#   if defined(COMPRESSION)
        Params->B2Params.p_V42 = DefaultB2ParamsV42;
#   else
        Params->B2Params.p_X75 = DefaultB2ParamsX75;
#   endif /* COMPRESSION */
    }
#   endif /* AUTOFRAME */
#   if defined(COMPRESSION)
    if (*GET_PATCH_VALUE(CAP_PLCIInterface(p), PATCH_AUTOCOMPRESS_INDEX) &&
        (CAP_PLCIProtocol(p)->B2Proto == CAP20_B2_X75))
    {
        Params->B2Proto = CAP20_B2_V42;
        Params->B2Params.p_V42 = DefaultB2ParamsV42;
        Params->B2Params.p_V42.X75_Base =
            CAP_PLCIProtocol(p)->B2Params.p_X75.X75_Base;
    }
#   endif
    Params->MaxDataBlkSize = CA_BLOCKSIZE(CAP_PLCIApplId(p));
    Params->Initiator = CAP_PLCIInitiator(p);
    Params->aLaw = U_LAW ? 0 : 1;
    B3_Enqueue32 (DL_AKT_REQ, QUEUE_Ptr2Param(Params), 0, CAP_PLCIBChan(p));
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

