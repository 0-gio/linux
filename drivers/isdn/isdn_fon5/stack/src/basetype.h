/*---------------------------------------------------------------------------*\

 * $Id: basetype.h 1.123 2006/10/16 17:09:30Z strevisany Exp $

 * $Log: basetype.h $
 * Revision 1.123  2006/10/16 17:09:30Z  strevisany
 * Revision 1.122  2006/04/19 06:33:20Z  strevisany
 * Revision 1.121  2006/02/16 18:00:11Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.120  2006/01/16 13:21:33Z  strevisany
 * Revision 1.119  2005/08/23 15:26:08Z  strevisany
 * Revision 1.118  2005/08/19 07:32:49Z  strevisany
 * Revision 1.117  2005/08/17 09:11:52Z  strevisany
 * Revision 1.116  2005/08/09 13:58:22Z  strevisany
 * Revision 1.115  2005/08/03 08:26:12Z  strevisany
 * Revision 1.114  2005/07/05 08:42:54Z  strevisany
 * Revision 1.113  2005/07/04 09:44:55Z  strevisany
 * Revision 1.112  2005/05/18 13:32:44Z  strevisany
 * Revision 1.111  2005/04/25 06:17:52Z  strevisany
 * Revision 1.110  2005/03/23 12:02:46Z  strevisany
 * Revision 1.109  2005/03/03 07:40:16Z  strevisany
 * Revision 1.108  2005/02/23 14:46:27Z  strevisany
 * - Zugrif.h berichtigt
 * Revision 1.107  2005/02/23 12:35:13Z  strevisany
 * - FBox nun auch mit richtigen Zugriifsfunktionen
 * Revision 1.106  2005/02/23 08:33:22Z  MPlein
 * -ST: kˆnnte falsch sein
 * Revision 1.105  2005/02/22 09:29:20Z  MPlein
 * -MP: Bei Linux brauchen wir assert/info unbedingt!!!
 * Revision 1.104  2005/02/18 13:41:04Z  strevisany
 * - V110 raus bei FritzX
 * Revision 1.103  2005/02/18 12:36:50Z  strevisany
 * Revision 1.102  2005/01/27 16:17:17Z  NPansch
 * - NP/SK: Int-Typ 64-Bit Linux
 * Revision 1.101  2004/12/14 15:09:38Z  strevisany
 * Revision 1.100  2004/10/21 14:33:31Z  NPansch
 * - NP/JG: int32 bei 64-Bit auch "unsigned"
 * Revision 1.99  2004/08/06 11:10:52Z  MPlein
 * -MP: Kein C++ Kommentar!
 * Revision 1.98  2004/08/06 10:22:06Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.97  2004/04/27 12:38:33Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.96  2004/03/16 16:52:51Z  strevisany
 * Revision 1.95  2004/03/11 15:16:40Z  strevisany
 * Revision 1.94  2004/03/08 17:16:44Z  strevisany
 * Revision 1.93  2004/02/10 12:28:37Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.92  2003/07/07 07:23:13Z  mpommerenke
 * Revision 1.91  2003/07/01 10:12:40Z  NPansch
 * - NP: Vorgabe von OS-Abteilung: _OSassert und _OSinfo jetzt wieder _assert und _info
 * Revision 1.90  2003/06/23 13:06:26Z  NPansch
 * - NP: kein TROJA bei 1TR6; B1 k¸nftig ohne CAPI 1.1
 * Revision 1.89  2003/05/21 10:36:50Z  NPansch
 * - NP: Bugfix: Einbinden von mbuf.h
 * Revision 1.88  2003/04/02 13:05:29Z  mpommerenke
 * Revision 1.87  2003/03/05 18:32:44Z  mpommerenke
 * Revision 1.86  2003/03/04 12:21:46Z  strevisany
 * Revision 1.85  2003/03/03 15:04:27Z  mpommerenke
 * Revision 1.84  2002/11/19 08:18:52Z  mpommerenke
 * - MaPom: Anpassungen f¸r BLKFN
 * Revision 1.83  2002/11/15 15:28:52Z  mpommerenke
 * Revision 1.82  2002/11/15 12:17:35Z  mpommerenke
 * - MaPom: Anpassungen f¸r DSL_2AB
 * Revision 1.81  2002/11/14 16:11:26Z  mpommerenke
 * - MaPom: Apassungen f¸r DSL_2AB (BlackFin)
 * Revision 1.80  2002/08/08 14:52:00Z  strevisany
 *  * - ST: TROJA auch nicht f¸r BT-AP
 * Revision 1.79  2002/06/11 10:31:19Z  Mplein
 * -MP: Warning bzgl. "assert.h" durch <assert.h> f¸r B1/T1 entfernt
 * Revision 1.78  2002/04/12 13:19:43Z  strevisany
 * - ST: TROJA nicht f¸r Fritz!X-en ohne BT
 * Revision 1.77  2002/04/08 13:14:42Z  NPansch
 * - NP: ab jetzt TROJA standardm‰ﬂig enthalten
 * Revision 1.76  2002/01/10 08:44:21Z  MPommerenke
 * Revision 1.75  2001/12/03 13:11:40Z  MPommerenke
 * Revision 1.74  2001/11/12 12:48:52Z  HJOrtmann
 * - HJO/Sven: BCHAN_EXTERNAL aktiviert f¸r BT AP
 * Revision 1.73  2001/11/09 12:28:42Z  MPommerenke
 * Revision 1.72  2001/11/01 13:58:32Z  strevisany
 * -ST/NP BLUETOOTH define f¸r Accespoint dazu
 * Revision 1.71  2001/08/30 16:15:19Z  Strevisany
 *
 * --- Added comments ---  Strevisany [2001/08/30 16:15:48Z]
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.70  2001/06/07 10:59:45Z  broesicke
 * M3 globale Defines angepasst
 * Revision 1.69  2001/05/08 15:37:00Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.68  2001/03/16 15:48:42Z  mbahr
 * mbahr: undef CCNR f¸r ATC
 * Revision 1.67  2001/02/16 11:18:04Z  DFriedel
 * - Diego/OStoyke: f¸r __linux__ wird aus __inline extern inline
 * Revision 1.66  2000/12/01 10:26:21Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.65  2000/11/16 12:17:04Z  HJOrtmann
 * - HJO: FacilityWakeupRequest Support f¸r C2/C4 (first try)
 * Revision 1.64  2000/08/10 15:06:24Z  HJOrtmann
 * - HJO/Diego/Sven: assert/info --> leer statt (void)0
 * Revision 1.63  2000/07/31 08:20:51Z  HJOrtmann
 * - HJO: assert vorher undefinieren
 * Revision 1.62  2000/07/13 13:23:39Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.61  2000/07/10 14:22:38Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.60  2000/04/05 09:28:44Z  DFriedel
 * - Diego: __fastcall wegdefinieren f¸r _transputer/RTOS
 * Revision 1.59  2000/04/04 14:49:59Z  DFriedel
 * - Diego/OStoyke: MS extension __stdcall usw. f¸r __linux__ wegdefiniert
 *                                    CM_GetRevision nicht mehr notwendig
 * Revision 1.58  2000/03/10 13:46:10Z  HJOrtmann
 * - HJO: VN3 entf‰llt in Zukunft
 * Revision 1.57  2000/02/02 13:42:07Z  MPommerenke
 * - MaPom: TRACE bei AT_C
 * Revision 1.56  1999/11/22 16:22:42Z  HJOrtmann
 * - HJO/MP: FIXED_TEI_VALUE not used anymore
 * Revision 1.55  1999/11/08 08:41:43Z  HJOrtmann
 * - HJO: const auch bei TransputerCompiler unterst¸tzt
 * Revision 1.54  1999/10/27 13:11:53Z  DFriedel
 * - Diego/Sven: Anpassung _fmemmove/memmove fÅr MSDOS aus der CLib
 * Revision 1.53  1999/09/14 10:12:19Z  MPommerenke
 * - MaPom/Klinde: add define MCID
 * Revision 1.52  1999/09/10 14:11:48Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.51  1999/09/08 10:24:48Z  MPommerenke
 * - MaPom: RTOS korrektur
 * Revision 1.50  1999/09/07 14:09:05Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.49  1999/09/06 14:27:18Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.48  1999/08/02 14:14:02Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.47  1999/06/11 09:21:05Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.46  1999/06/09 14:35:32  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.45  1999/06/08 16:05:25  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.44  1999/06/04 12:51:36  HJOrtmann
 * - HJO/Sven: NotUsed
 * Revision 1.43  1999/06/04 10:21:04  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.42  1999/06/01 12:43:04  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.41  1999/05/31 12:40:28  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.40  1999/05/04 13:19:56  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.39  1999/03/02 13:02:03  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.38  1999/02/25 13:25:14  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.37  1998/02/24 16:11:43  HJOrtmann
 * - HJO: PICO ohne SupplServices
 * Revision 1.36  1998/02/23 14:13:35  HJOrtmann
 * - HJO/KL: 3PTY implementiert
 * Revision 1.35  1998/02/13 10:29:02  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.34  1997/10/17 15:39:09  hjortmann
 * - HJO/JS: T1 ohne SupplServices
 * Revision 1.33  1997/10/17 09:57:03  hjortmann
 * - HJO: Probleme bei B1 V1.4 und Nutzung OnChipSpeicher
 *        Optimierung raus; weitere Untersuchung notwendig !
 * Revision 1.32  1997/10/10 15:24:47  hjortmann
 * - HJO: f¸r B1/T1 B2_CurrentMaschine auf dem 'schnellen' RAM anlegen
 * Revision 1.31  1997/10/01 16:37:45  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.30  1997/08/27 09:15:54  HJOrtmann
 * - HJO/MP: S10 f¸r M1/2 vorbereitet
 * Revision 1.29  1997/05/06 16:12:33  HJORTMANN
 * - HJO: Zugriffe auf int32 fuer _transputer ueber Funktionen
 * Revision 1.28  1997/05/05 14:42:50  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.27  1997/04/14 12:41:48  HJORTMANN
 * - HJO: GSM nicht doppelt definieren
 * Revision 1.26  1997/03/07 09:11:57  HJORTMANN
 * - HJO/MP: neues define MODEM hinzugefÅgt
 * Revision 1.25  1997/03/06 14:56:17  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.24  1997/02/12 12:25:20  DFRIEDEL
 * - Diego: DYN_MEM gilt allg. bei TARGET_32BIT
 * Revision 1.23  1997/01/30 17:42:25  HJORTMANN
 * - HJO: second try...
 * Revision 1.22  1997/01/30 14:59:50  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.21  1997/01/28 17:39:17  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefÅgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.20  1996/12/10 12:04:40  DFRIEDEL
 * - Diego: Datentype "bool" gelîscht
 * Revision 1.19  1996/11/14 14:00:42  HJORTMANN
 * - HJO: Compression z.Z. Åber externes #define (/D...)
 * Revision 1.18  1996/11/01 13:07:48  HJORTMANN
 * - HJO: Lieferung Datev 3.04-06 ohne V.42bis
 * Revision 1.17  1996/10/30 19:12:25  HJORTMANN
 * - HJO: T1 ohne V.42bis,DTMF,FAX,..
 * Revision 1.16  1996/10/28 16:02:20  HJORTMANN
 * - HJO: ab jetzt auch immer GSM (d.h. incomming Mobile ISDN)
 * Revision 1.15  1996/09/27 10:44:21  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.14  1996/09/09 15:09:04  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.13  1996/09/09 10:48:33  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.12  1996/08/01 10:00:09  DFRIEDEL
 * - Diego: 3.03-01 ohne COMPRESSION
 * Revision 1.11  1996/07/29 13:19:02  HJORTMANN
 * - HJO: DTMF Erweiterung
 * Revision 1.10  1996/07/25 22:23:46  DFRIEDEL
 * - Diego: Integration USA, MULTI_D2 falls USA
 * Revision 1.9  1996/07/23 16:08:01  HJORTMANN
 * - HJO: Kommentare zu #defines
 * Revision 1.8  1996/07/18 16:39:57  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.7  1996/06/20 14:05:12  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.6  1996/06/17 19:59:18  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.5  1996/04/23 16:50:20  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.4  1996/04/19 12:16:52  HJORTMANN
 * -HJO: D3 Trace eingebaut
 * Revision 1.3  1996/03/22 09:30:26  HJORTMANN
 * - HJO: _fmemcmp fehlte auch noch
 * Revision 1.2  1996/03/14 14:11:17  Diego
 * - Diego: Makro min nun fÅr alle Umgebungen und _fstrcmp aufgenommen
 * Revision 1.1  1996/03/08 16:21:34  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _BASETYPE_H
#define _BASETYPE_H

#if defined(__linux__)
#include <linux/string.h>                     /* for mem* clib functions */
#include <linux/kernel.h>                     /* for byteorder */
#include <linux/capi_oslib.h>
#else
/*--- #include <memory.h>                      ---*//* for mem* clib functions */
#include <string.h>                     /* for mem* clib functions */
#endif/*--- #if defined(__linux__) ---*/

/* #define DTRANSP_OVER_B */

#ifdef __cplusplus
extern "C" {
#endif

#define PATCH_CLIP_BOOST     0x1
extern int patchvalue;

/*---------------------------------------------------------------------------*\
 * Sammlung aller mîglichen #defines...
 *
 * _transputer       fÅr (aktive) B/C/T-Karten
 * DYN_MEM           fÅr BS-Umgebungen mit der Mîglichkeit des dynamischen
 *                       Speicheralloziierens
 * TARGET_32BIT      fÅr 32-bit Umgebungen
 * C_PASSIV          fÅr passive Karten
 * FRITZX            f¸r Fritz!X
 * C4                f¸r C4 (4x S0)
 * T1                fÅr T1 (S2M)
 * T1_D              fÅr T1 (S2M) D-Kanal Board
 * T1_T              fÅr T1 (S2M) B-Kanal Board
 * T1_B              fÅr T1 (S2M) Main    Board
 *
 * X25,X31,T90 immer fÅr 32-bit au·er PICO-Version
 * AUTOFRAME   immer fÅr 32-bit auch (gerade) in PICO-Versionen
 * TRACE       immer fÅr 32-bit auch          in PICO-Versionen
 * FAX         immer fÅr B1     au·er PICO-Version
 * V120        immer fÅr 32-bit au·er PICO-Version
 * BCHAN_EXT.. immer fÅr Bluetooth AP wg. Telefonie Anwendung
 * GSM         immer fÅr B1
 * COMPRESSION       fÅr B1     au·er PICO-Version
 * MULTI_D2    immer fÅr USA
 * MODEM       immer fÅr MOBILE
 * D2_NO_LAPD        f¸r AT/C Ebene1, die D3 Frames simuliert
 *
 *
 * SUPPL_SERVICES   immer fÅr !1TR6 und !PICO
 *                  HOLD
 *                  SUSPEND
 *                  ECT
 *                  PTY3
 *                  CCBS
 *                  CF
 *                  MWI
 *                  MCID
                    CCNR
 *
 * MOBILE            fÅr M1/M2 Stack (GSM Seite) und F!GSM f¸r S10
 * AT_C              fÅr F!GSM f¸r AT/C
\*---------------------------------------------------------------------------*/

#if !defined(TR6) && !defined(PICO) && !defined(M3)
#  define SUPPL_SERVICES
#  define HOLD
#  define SUSPEND
#  define ECT
#  define PTY3
# if !defined(KILL_NT_MODE) || defined(NO_KILL_SUPPL_MODE)
#  define CCBS
#  define CCNR
#  define CF
#  define MWI
#  define MCID
# endif
#endif

/*-------------------------------------------------------------------------------------*\
    Bluetooth Access Point
\*-------------------------------------------------------------------------------------*/
#if defined(BT_ACCESS)
# define BLUETOOTH
# define CAPI20_ONLY
#if !defined(TARGET_32BIT)
# define TARGET_32BIT
#endif /*--- #if !defined(TARGET_32BIT) ---*/
# define RTOS
# define GSM
# define X31
# define X25
# define T90
# define V120
# define BCHAN_EXTERNAL
# define TRACE
/*--- # define COMPRESSION ---*/
/*-------------------------------------------------------------------------------------*\
    ALADIN3, DSL_2AB
\*-------------------------------------------------------------------------------------*/
#elif defined(FRITZX)
#if defined(_M_I86)
#pragma warning(disable:4001)
#endif /*--- #if defined(_M_I86) ---*/
# define CAPI20_ONLY
# define BCHAN_EXTERNAL
# if defined (__linux__)
#  define SIP
#  define TROJA
#if ((CONFIG_FBOX_UBIK2 == 1) || (CONFIG_FBOX_UBIK2 == 2) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5)) && !defined(KILL_NT_MODE)
#define D2L_NT
/*-----------------------*/
#  define SUPPL_SERVICES_NT
#  define MWI_NT
#  define PTY3_NT
#  define ECT_NT
#  define MCID_NT
#  define CF_NT
//#  define CCBS_NT
//#  define AOC_NT
#endif    
#if (CONFIG_FBOX_UBIK2 == 2) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5)
#define LINEAR_SUPPORT
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 2) || (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4) || (CONFIG_FBOX_UBIK2 == 5) ---*/
#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) || (CONFIG_FBOX_UBIK2 == 5)
#define PCMROUTER_FAX
#define PCMROUTER_CODEC
#define PCMROUTER_CLEARCHANNEL
#define PCMROUTER_WIDEBAND
#define PCMROUTER_DTMF

#if defined(DTMF)
/*--- DTMF's duerfen nicht mehr in der Ebene1 gescannt und generiert werden! ---*/
#error DTMF on E1 should be off !
#endif

#endif/*--- #if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) || (CONFIG_FBOX_UBIK2 == 5) ---*/
#  if defined (MODEM)
#   define GSM
# 	define X31
#   define X25
#   define T90
#   define V110
#   define V120
#  endif /*--- # if defined (MODEM) ---*/
#  define TRACE
# else /*--- #if defined(__linux__) ---*/
#  ifndef NO_BCHANNEL
#   define NO_BCHANNEL
#  endif /*--- #ifndef NO_BCHANNEL ---*/
# undef COMPRESSION
# endif /*--- # else ---*/ /*--- #if defined(__linux__) ---*/
# if defined(ARM) || defined(BLKFN)
#  if !defined(TARGET_32BIT)
#   define TARGET_32BIT
#  endif /*--- #if !defined(TARGET_32BIT) ---*/
#  define RTOS
# endif /*--- #if defined(ARM) ---*/
/*-------------------------------------------------------------------------------------*\
    Alle Anderen
\*-------------------------------------------------------------------------------------*/
#else
#if !defined(TR6)
# define TROJA
#endif /* #if !defined(TR6) */
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C4)
# define TARGET_32BIT
# define RTOS
# define FAX
# define DTMF
# define FACILITY_AWAKE_REQUEST
# define GSM
# define CAPI20_ONLY
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_transputer)
# define TARGET_32BIT
# define RTOS
# if !defined (PICO) && !defined(T1)
#  define FAX
#  define DTMF
#  define CAPI20_ONLY
# endif
# define GSM
#endif

#if defined (TARGET_32BIT) || defined (C_PLATFORM_64)
# define DYN_MEM
# if !defined(FRITZX)
#  define TRACE
#  if !defined(NO_BCHANNEL)
#   define AUTOFRAME
#   if !defined (PICO)
#    define X31
#    define X25
#    define T90
#    define V120
#   endif /*--- # if !defined (PICO) ---*/
#  endif /*--- #if !defined(NO_BCHANNEL) ---*/
# endif /*--- #if !defined(FRITZX) ---*/
#endif

#if defined (USA)
#  define MULTI_D2
#endif

#if defined (MOBILE)
# define GSM
# define MODEM
# define COMPRESSION
# undef X31
# undef DTMF
# undef TRACE
# if defined (MULTI_D2)
#  error "SPIDs not implemented !"
# endif
#endif

#if defined (M3)
# define VCOMM
# define D2_NO_LAPD
/*--- # define FAX ---*/
/*--- # define MODEM ---*/
# define COMPRESSION
# undef X31
# undef DTMF
#endif /*--- #if defined (M3) ---*/

#if defined (AT_C)
# define D2_NO_LAPD
# define FAX
# define GSM
# define MODEM
# define COMPRESSION
# undef X31
# undef DTMF
# undef CCNR
# if defined (MULTI_D2)
#  error "SPIDs not implemented !"
# endif
#endif

#if defined (CCNR)
# undef  CCBS
# define CCBS
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if (defined(BT_ACCESS) || defined(FRITZX)) && defined(ATM)
#error Beim AccessPoint, DSL_2AB und alles FritzX anlagen darf ATM nicht definiert sein !
#endif /*--- #if (defined(BT_ACCESS) || defined(FRITZX)) && defined(ATM) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined (ATM)
# define PPPoEther
# define STACK
#endif

/*---------------------------------------------------------------------------*\
 * 16/32/64 Bit Umgebung
\*---------------------------------------------------------------------------*/

# if defined (TARGET_32BIT) || defined (C_PLATFORM_64)

#  define far
#  define _far
#  define __far
#  define __near

#ifndef _fmemset
#  define _fmemset                      memset
#endif /*--- #ifndef _fmemset ---*/

#ifndef _fmemcpy
#  define _fmemcpy                      memcpy
#endif /*--- #ifndef _fmemcpy ---*/

#ifndef _fmemcmp
#  define _fmemcmp                      memcmp
#endif /*--- #ifndef _fmemcmp ---*/

#ifndef _fstrcmp
#  define _fstrcmp                      strcmp
#endif /*--- #ifndef _fstrcmp ---*/

#ifndef _fmemmove
#  define _fmemmove                     memmove
#endif /*--- #ifndef _fmemmove ---*/

   typedef unsigned char   byte;
   typedef unsigned short int16;

#if defined (C_PLATFORM_64)
# if defined (__linux__)
#  if defined (__LP64__)
   typedef unsigned long int32;
#  else
#  error No LP64-System!
#  endif
# else /* __linux__ */
   typedef unsigned __int64 int32;
# endif /* __linux__ */
#else
   typedef unsigned         int32;
#endif

# else
   typedef unsigned char   byte;
   typedef unsigned       int16;
   typedef unsigned long  int32;
# endif

/*---------------------------------------------------------------------------*\
 * einige defines
\*---------------------------------------------------------------------------*/
#ifndef min
#define min(a,b)        (((a) < (b)) ? (a) : (b))
#endif /*--- #ifndef min ---*/
#define         NOT_USED(x)     { (x) = (x) ; }
#ifndef TRUE
#define TRUE            1
#endif

#ifndef FALSE
#define FALSE           0
#endif

#ifndef NULL
#ifdef __cplusplus
#define NULL            0
#else
#define NULL            ((void *)0)
#endif
#endif


/*---------------------------------------------------------------------------*\
 * Compiler/OS abh‰ngige Definitionen
\*---------------------------------------------------------------------------*/
#if defined (C4) || defined(ARM) || defined(BLKFN) || (defined(FRITZX) && defined(__linux__))
#   define __stdcall
#   define __cdecl
#   define __fastcall
#	ifndef __far
#	   define __far
#	endif /*--- #ifndef __far ---*/
#   if defined (__linux__)
#       undef __inline   
#       define __inline                         extern inline
#   endif
#elif defined (C_PASSIV)
#   if defined (__linux__)
#       define __stdcall
#       define __cdecl
#       define __fastcall
#       define __inline                         extern inline
#   endif

#	if defined (C_PLATFORM_64)
#	   define EXTRACT_DWORD(a) (*((unsigned __far *)(a)))
#	   define SET_DWORD(a,b)   (*(unsigned  __far *)(a)=(b))
#	else
#	   define EXTRACT_DWORD(a) (*((int32 __far *)(a)))
#	   define SET_DWORD(a,b)   (*(int32  __far *)(a)=(b))
#	endif

#   define EXTRACT_WORD(x)  (*((int16 __far *)(x)))
#   define SET_WORD(a,b)    (*(int16 __far *)(a)=(b))
#elif defined (_transputer)
#   define __stdcall
#   define __cdecl
#   define __fastcall
#   define __inline
    extern unsigned long    EXTRACT_DWORD(unsigned char *Msg);
    extern void             SET_DWORD(unsigned char *Msg, unsigned long w);
#   define EXTRACT_WORD(x)  (*((int16 *)(x)))
#   define SET_WORD(a,b)    (*(int16 *)(a)=(b))
#else
#error UNKNOWN OS ENVIRONMENT
#endif

/*---------------------------------------------------------------------------*\
 * Typ Definitionen
 *              BYTE    : 8 bit
 *              USHORT  : min. 16 bit
 *              ULONG   : min. 32 bit
 *              PBYTE   : 32-bit-Zeiger
 *              BOOL
 *              PLCI
 *              NCCI
\*---------------------------------------------------------------------------*/
#ifndef _BYTE_T_
#define _BYTE_T_
typedef unsigned char           BYTE;
#endif /*--- #ifndef _BYTE_T_ ---*/
#ifndef _USHORT_T_
#define _USHORT_T_
typedef unsigned int            USHORT;
#endif /*--- #ifndef _USHORT_T_ ---*/
#ifndef _ULONG_T_
#define _ULONG_T_
typedef unsigned long           ULONG;
#endif /*--- #ifndef _ULONG_T_ ---*/
#ifndef _BOOL_T_
#define _BOOL_T_
typedef unsigned int            BOOL;
#endif /*--- #ifndef _BOOL_T_ ---*/
#ifndef _PBYTE_T_
#define _PBYTE_T_
typedef BYTE                    __far *PBYTE;
#endif /*--- #ifndef _PBYTE_T_ ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef int                     PLCI;           /* Index in D3CALL[] */
typedef int                     NCCI;           /* Index in B3CALL[] */
typedef int                     BCHAN;          /* Index in B2DATA[] */

#define NO_PLCI                 ((PLCI)(-1))
#define NO_NCCI                 ((NCCI)(-1))
#define UNDEF_BCHAN             ((BCHAN)(-1))

typedef USHORT                  DDATA;
typedef int32                   BDATA;
typedef int32                   B3DATA;         /* Index in B3_MSGDATA */
typedef BCHAN                   DCHAN;

#define UNDEF_DDATA             ((DDATA)0)
#define UNDEF_BDATA             ((BDATA)0)
#define UNDEF_B3DATA            ((B3DATA)(0))

/*---------------------------------------------------------------------------*\
 * CAPI Queues transportieren immer int32
 * Macros zum Umwandel dieser und anderer Parameter
\*---------------------------------------------------------------------------*/
typedef union {
    int32   i32;
    void    *p;
} UNIVERSAL_QUEUE_PARAM;

#define QUEUE_Param2Ptr(Param)  (((UNIVERSAL_QUEUE_PARAM *)&(Param))->p)
#define QUEUE_Ptr2Param(Param)  (((UNIVERSAL_QUEUE_PARAM *)&(Param))->i32)

#define MAKEULONG(l, h)                 (((ULONG) (l)) | ((ULONG) (h)) << 16)
#define MAKEUSHORT(l, h)        (((USHORT)(l)) | ((USHORT)(h)) << 8 )

#ifndef LOBYTE
#define LOBYTE(word)        ((unsigned char) ((word) & 0xFF))
#endif /*--- #ifndef LOBYTE ---*/
#ifndef HIBYTE
#define HIBYTE(word)        ((unsigned char) ((word) >> 8))
#endif /*--- #ifndef HIBYTE ---*/

/*---------------------------------------------------------------------------*\
 * Protokollvarianten
\*---------------------------------------------------------------------------*/
# define DSS1Protocol       0
/*--- # define CT1Protocol        1 ---*/
/*--- # define VN3Protocol        2 ---*/
/*--- # define AUSTELProtocol     4 ---*/
# define NI1Protocol        3
# define ESSProtocol        5
# define MAXProtocol        6



/*---------------------------------------------------------------------------*\
 * globale Variablen
\*---------------------------------------------------------------------------*/
#include "dconsts.h"
extern int                   U_LAW;
extern BYTE                 *PROTOCOL[D_MAXCHANNEL];
extern int                   D2_ON[D_MAXCHANNEL];
extern int                   P2P[D_MAXCHANNEL];
#if defined(FRITZX) && defined(__linux__)
extern int                   D2_TEI[D_MAXCHANNEL];
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
extern int                   FV2[D_MAXCHANNEL];

/*---------------------------------------------------------------------------*\
 * assert / info
\*---------------------------------------------------------------------------*/
#if defined(ARM)
#include <assert.h>
#else /*--- #if defined(ARM) ---*/
#if !defined(BLKFN) || !defined(assert)

#if defined(assert)
#undef assert
#endif

#if defined(info)
#undef info
#endif

#if !defined (NDEBUG)
#if defined(C_PASSIV)
#define assert(exp) (void) ((exp) || (_assert (#exp, __FILE__, __LINE__), 0))
#define info(exp)   (void) ((exp) || (_info   (#exp, __FILE__, __LINE__), 0))
void __cdecl _assert (void *exp, void *file, unsigned line);
void __cdecl _info   (void *exp, void *file, unsigned line);
#else /*--- #if defined(C_PASSIV) ---*/
#define assert(exp) (void) ((exp) || (_OSassert (#exp, __FILE__, __LINE__), 0))
#define info(exp)   (void) ((exp) || (_OSinfo   (#exp, __FILE__, __LINE__), 0))
void __cdecl _OSassert (void *exp, void *file, unsigned line);
void __cdecl _OSinfo   (void *exp, void *file, unsigned line);
#endif /*--- #else ---*/ /*--- #if defined(C_PASSIV) ---*/
#else
#define assert(exp)
#define info(exp)
#endif

#endif /*--- #if !defined(BLKFN) || !defined(assert) ---*/
#endif /*--- #else ---*/ /*--- #if defined(ARM) ---*/

extern int sprintf( char *buffer, const char *format, ... );

#ifdef __cplusplus
}
#endif

#endif      /*----- _BASETYPE.H_ -----*/
