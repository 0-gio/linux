/*---------------------------------------------------------------------------*\

 * $Id: dconsts.h 1.17 2006/07/12 07:10:44Z strevisany Exp $

 * $Log: dconsts.h $
 * Revision 1.17  2006/07/12 07:10:44Z  strevisany
 * - Virtuelle BChans fuer SIP-controller
 * Revision 1.16  2005/02/18 08:03:34Z  MPlein
 * -ST/MP: Anzahl Controller aus Makefile bei SIP & Co.
 * Revision 1.15  2005/02/09 09:17:06Z  MPlein
 * -MP: Neue SIP/POPS/NT-Controllernummerierung
 * Revision 1.14  2004/05/11 12:46:50Z  strevisany
 * Revision 1.13  2004/05/06 08:29:45Z  strevisany
 * Revision 1.12  2004/05/05 14:36:38Z  strevisany
 * Revision 1.11  2004/03/30 11:48:44Z  strevisany
 * Revision 1.10  2004/03/16 14:36:00Z  strevisany
 * - SIP mit B-Kanalnutzung über 2. Controller
 * Revision 1.9  2001/05/31 11:41:10Z  mplein
 * -MP/NP: 2 Controller für ATM
 * Revision 1.8  2000/08/07 08:05:21Z  MPommerenke
 * - MaPom: Änderungen für C2
 * Revision 1.7  2000/02/02 15:01:01Z  HJOrtmann
 * - HJO/MP: T1 DDATA_MAXSLOTS erhöht
 * Revision 1.6  1999/11/22 16:46:58Z  HJOrtmann
 * - HJO/MP: DDATA Slots für T1
 * Revision 1.5  1999/06/09 12:02:02Z  HJOrtmann
 * - HJO/MaPom: weiter für C4
 * Revision 1.4  1999/05/04 13:20:03  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.3  1997/03/06 14:56:23  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.2  1996/09/25 16:25:00  HJORTMANN
 * - HJO/JOSH: T1 Konstanten
 * Revision 1.1  1996/03/08 16:21:48  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _D_CONSTS_H
#define _D_CONSTS_H

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * D_MAXCHANNEL : Unterstützte ISDN-Interfaces
 * D_MAX_CHANs  : (B-)Kanäle pro Interface
 * D3_MAX_PLCI  : PLCIs für Verbindungen
 * D3_MAXX_PLCI : PLCIs gesamt (incl. verbindungslose 'Controller' PLCIs)
\*---------------------------------------------------------------------------*/


#if defined (T1)
# define D_MAXCHANNEL           1
# define D_MAX_CHANs            30
# define __DDATA_MAXSLOTS       200       /* estimated, should be enough ... */
# define __D3_MAX_PLCI          35
#elif defined(MOBILE)
# define D_MAXCHANNEL           1
# define D_MAX_CHANs            1
# define __DDATA_MAXSLOTS       8
# define __D3_MAX_PLCI          1
#elif defined (C4)
# define D_MAXCHANNEL           MAX_CONTROLLERS
# define D_MAX_CHANs            2
# define __DDATA_MAXSLOTS       8
# define __D3_MAX_PLCI          5
#elif defined (ATM)
# define D_MAXCHANNEL           2
# define D_MAX_CHANs            2
# define __DDATA_MAXSLOTS       8
# define __D3_MAX_PLCI          5
#elif defined(CONFIG_VCTRLS_NUMBER)
# define D_MAXCHANNEL           CONFIG_VCTRLS_NUMBER
# define D_MAX_CHANs            2
# define __DDATA_MAXSLOTS       8
# define __D3_MAX_PLCI          5
# if (D_MAXCHANNEL <= 2)
#  error (D_MAXCHANNEL <= 2)
# endif
# define SIP_D_CHANNEL          (D_MAXCHANNEL - 1)
# if (D_MAXCHANNEL <= 5)
#  define POTS_D_CHANNEL        (SIP_D_CHANNEL - 1)
# endif
# if (D_MAXCHANNEL == 5)
#  if !defined(KILL_NT_MODE)    
#   define NT_D_CHANNEL          2
#   define NT_D_CHANNEL_MAX      2
#  endif
#if CONFIG_FBOX_UBIK2 == 4
#  define VIRTUAL_SIP_BCHANNEL  5
#  define ADD_SIP_BCHANNEL 	    (VIRTUAL_SIP_BCHANNEL - D_MAX_CHANs) /* Zusätzliche 'echte' B-Kanäle für den Voip-Controller */
#else
#  define ADD_SIP_BCHANNEL 	    0
#  define VIRTUAL_SIP_BCHANNEL  (2 * D_MAX_CHANs)
#endif
# elif (D_MAXCHANNEL > 5)
#  define NT_D_CHANNEL          (SIP_D_CHANNEL / 2)
#  define NT_D_CHANNEL_MAX      (SIP_D_CHANNEL - 1)
#  define VIRTUAL_SIP_BCHANNEL  (NT_D_CHANNEL * D_MAX_CHANs) /* Virtuelle B-Kanäle für Voip-Capi-Anwendungen */
#  define ADD_SIP_BCHANNEL 	    (VIRTUAL_SIP_BCHANNEL - D_MAX_CHANs) /* Zusätzliche 'echte' B-Kanäle für den Voip-Controller */
# else	
#  define ADD_SIP_BCHANNEL 	    0
#  define VIRTUAL_SIP_BCHANNEL  (1 * D_MAX_CHANs)
# endif
#else
# define D_MAXCHANNEL           1
# define D_MAX_CHANs            2
# define __DDATA_MAXSLOTS       8
# define __D3_MAX_PLCI          5
#endif

#define DDATA_MAXSLOTS          (__DDATA_MAXSLOTS * D_MAXCHANNEL)
#define D3_MAX_PLCI             (__D3_MAX_PLCI * D_MAXCHANNEL)
#define D3_MAXX_PLCI            (D3_MAX_PLCI + D_MAXCHANNEL)

#ifdef __cplusplus
}
#endif

#endif
