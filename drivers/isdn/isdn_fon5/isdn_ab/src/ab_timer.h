/****************************************************************************
 * Headerfile Timer.h                                                       * 
 ****************************************************************************
 * Autor: Sven Trevisany                                                    *
 * Datum: 26.04.96                                                          *
 * $Id: ab_timer.h 1.5 2005/10/18 14:43:09Z strevisany Exp $

 * $Log: ab_timer.h $
 * Revision 1.5  2005/10/18 14:43:09Z  strevisany
 * - Internen Waehlzeichen ausser fuer Spanien 300/300/300/2000
 * Revision 1.4  2005/03/14 12:49:25Z  strevisany
 * Revision 1.3  2002/11/26 12:28:32Z  strevisany
 * - Impulswahl auf ARM-Platform verbessert
 * Revision 1.2  2002/10/21 11:12:58Z  strevisany
 * Revision 1.1  2001/08/15 11:17:05Z  Strevisany
 * Initial revision
 * Revision 1.10  2000/11/20 12:39:27Z  Strevisany
 * FlashPauseTimer auf 100ms verringert
 * Revision 1.9  2000/11/07 13:44:20Z  Strevisany
 * DUSLIC Unterstützung
 * Revision 1.7  1999/10/04 10:23:53Z  Strevisany
 * Landeseinstellungen programmierbar
 * Revision 1.6  1999/09/13 10:34:32Z  Strevisany
 * internes Wahlton nur noch ca. 20s
 * Revision 1.4  1999/05/07 08:06:01  Strevisany
 * Aenderungen IWF und FLASH fuer Spanien
 * Revision 1.2  1998/06/11 15:11:09  ooseven
 * Versions ID's eingefuehrt
 ****************************************************************************/
#ifndef _AB_TIMER_H_
#define _AB_TIMER_H_


/*=========================Konstanten=======================================*/
#define OFFONHOOKTIME_ESPAN     150U    /* 130 ms  */
#define OFFONHOOKTIME_DEF       310U    /* ~310 ms  */
#define ONOFFHOOKTIME           190U    /* ~192 ms  */
#define DialpauseminTIME_ESPAN  20U     /* ~20  ms  */
#define DialpauseminTIME_DEF    30U     /* ~35  ms  */
#define DialpauseTIME           200U    /* (>46ms)  Telekomm eigentlich 680 ms  */
#define DialimpulsminTIME       40U     /* ~50  ms  */
#define DialimpulsTIME_ESPAN    95U     /* ~93  ms  */
#define DialimpulsTIME_DEF      70U     /* ~71  ms  */
#define FLASHpauseTIME          100U    /* ~200 ms nach ende des Flash wird dieser erst signalisiert */
#define DialTononTIME           1000U   /* ~1000 ms  Zeit bis Rx nach IWF wieder angeschalten wird */
#define RingTIME                185U    /* ~192 ms wegen Timerint = 64ms*/

#define BesetztTonTIME          450U    /* 1/2 der Besetztzeiche periode        */
#define BesetztTonOffTIME       450U    /* 1/2 der Besetztzeiche periode        */
#define RingTonTIME             1000U   /* 1s Klingelton */
#define RingTonOffTIME          4000U   /* 4s Pause zw. Klingelton */
#define PosQuitToneTIME         700U    /* 700 ms Positive Quittung  compliant to T-Com PM 171 */
#define PosQuitToneOffTIME      10000U  /* 10s Pause positive Quittung => danach Besetztton */
#define PosQuitNLToneTIME       490U    /* ~500ms Positive Quittung NL */
#define PosQuitNLToneOffTIME    70U     /* ~100ms Pause positive Quittung NL */
#define NegQuitToneTIME         100U    /* 100ms negative Quittung */
#define NegQuitToneOffTIME      100U    /* 100ms Pause negative Quittung */

#define AnklopfTIME             185U    /* Dauer eines Tones beim Anklopfen */
#define AnklopfTIME_HUN         40U    /* Dauer eines Tones beim Anklopfen */
#define MaxBesetztCount         60      /* MaxBesetztCount*2*BesetztTIME = Zeit bis zum PD
                                           (muss groeser als MaxRingCount sein)    */
#define MaxRingCount_DEF        25      /* MaxRingCount*(OnRingTIME + OffRingTIME) = Zeit bis zum PD    */
#define MaxRingCount_GB         31      /* in GB Puase nur 3s */
#define MaxRingCount3_DEF       3       /* MaxRingCount fuer verz. Umleitung   */
#define MaxRingCount3_GB        4       /* in GB Puase nur 3s */
#define MaxFreiCount            10      /* MaxFreiCount * FreiTIME * MaxTonCount = Zeit bis zum PD  */
#define MaxAnklopfCount         6       /* Maximale Anzahl von Anklopftoenen */
#define MaxAnklopfCountInt      24      /* Maximale Anzahl von Anklopftoenen */
#define FreiTIME_ESPAN          190U    /* ~192ms (200ms) Zeit fuer eine Toneinheit (Pause) */
#define FreiTIME_DEF            300U    /* ~320ms Zeit fuer eine Toneinheit (Pause) */

/*==========================================================================*/
#if !defined(AR7_FON2)
unsigned long __cdecl CA_MSEC(void);
#define clock() CA_MSEC()
#endif
/*==========================================================================*/


#endif /*--- #ifndef _AB_TIMER_H_ ---*/
