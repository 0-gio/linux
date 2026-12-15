/*---------------------------------------------------------------------------*\

 * $Id: mytimer.h 1.13 2006/06/27 14:26:33Z strevisany Exp $

 * $Log: mytimer.h $
 * Revision 1.13  2006/06/27 14:26:33Z  strevisany
 * Revision 1.12  1999/08/04 15:41:54Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.11  1999/06/09 12:02:03Z  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.10  1999/05/31 12:40:33  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.9  1999/05/05 09:26:14  HJOrtmann
 * - HJO: E1 muﬂ auch D_MAXCHANNEL (Interface) unterst¸tzen
 * Revision 1.8  1999/05/04 13:20:06  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.7  1999/03/01 16:36:54  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.6  1998/01/22 11:01:41  HJOrtmann
 * - HJO: Intelligentes IRQ Management (passive Karten)
 * Revision 1.5  1997/05/30 08:10:05  HJOrtmann
 * - HJO: added TIMER_Stop
 * Revision 1.4  1997/02/04 14:17:47  DFRIEDEL
 * - Diego: Bei MULTI_D2 wird ein Timer mehr benîtigt. Dieser wird logisch
 *          zu den D2-Timern gesetzt. Die Identifizierung erfolgt Åber die
 *          ChanId. Entsprechende Timer-Events werden in D2_MultiHandler
 *          abgefangen und bearbeitet.
 * Revision 1.3  1996/07/24 17:44:24  DFRIEDEL
 * - Diego/MP: MULTI_D2 mehrere D2-Timers (derzeit 2)
 * Revision 1.2  1996/06/10 10:29:52  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine Fax-Timer mehr
 * Revision 1.1  1996/03/08 16:22:03  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _TIMER_H
#define _TIMER_H


#ifdef __cplusplus
extern "C" {
#endif

#include "dconsts.h"
#include "bconsts.h"


#if defined(MULTI_D2)
    /*----- SPID Managment Timer wird auf einen der D2 nicht bekannten -----*/
    /*----- Chan abgebildet -----*/
#   define MAX_D2_TIMER    (D_MAXCHANNEL * (2+1))
#else
#   define MAX_D2_TIMER    D_MAXCHANNEL
#endif
#define MAX_TIMER       (D_MAXCHANNEL + MAX_D2_TIMER + D3_MAXX_PLCI + D_MAXCHANNEL + \
			(3 * B_MAXCHANNEL) + (B_MAXX31CHANNEL))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define _T_D1                       0
#define _T_D2                       (_T_D1 + D_MAXCHANNEL)
#define _T_D3                       (_T_D2 + MAX_D2_TIMER)
#define _T_D3I                      (_T_D3 + D3_MAXX_PLCI)
#define _T_B1                       (_T_D3I+ D_MAXCHANNEL)
#define _T_B2                       (_T_B1 + B_MAXCHANNEL)
#define _T_B2_X31                   (_T_B2 + B_MAXCHANNEL)
#define _T_B3                       (_T_B2_X31 + B_MAXX31CHANNEL)

#define T_D1(c)                     (_T_D1 + (c))
#define T_D2(c)                     (_T_D2 + (c))
#define T_D3(plci)                  (_T_D3 + (plci))
#define T_D3I(c)                    (_T_D3I+ (c))
#define T_B1(BChan)                 (_T_B1 + BChan)
#define T_B2(BChan)                 (_T_B2 + BChan)
#define T_B2_X31(BChan)             (_T_B2_X31 + BChan)
#define T_B3(BChan)                 (_T_B3 + BChan)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern BOOL TIMER_Init(void);
extern void TIMER_Exit(void);

#define TimerGetRep(p)                          ((p) & 0xFF)
#define TimerGetParam(p)                        (((p) >> 8) & 0xFF)

#if defined(FRITZX) && defined(__linux__)
extern void     TIMER_SetFBOX (USHORT usLayer, USHORT usMilliSekunden);
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
extern void     TIMER_Set (USHORT, USHORT, BYTE, BYTE, int);
extern void     TIMER_SetD3 (USHORT, USHORT, BYTE, int, int);
extern void     TIMER_SetTics (USHORT, USHORT, BYTE, BYTE, int);
extern void     TIMER_Reset (USHORT, BYTE);
extern void     TIMER_Sleep (USHORT usTics);
#define         TIMER_Stop(t)   TIMER_Reset ((t),0)
#if defined (C_PASSIV)
extern BOOL     TIMER_NotActive(void);
#endif

/*---------------------------------------------------------------------------*\
    void D1_SetTimer(UHSORT usSekunden, BYTE bRep, BYTE bParam);
    void D2_SetTimer(UHSORT usSekunden, BYTE bRep, BYTE bParam);
        void D3_SetTimer(BYTE   bPLCI,  USHORT usSekunden, BYTE bRep);

    Der Timer fÅr die Ebene wird gestartet. Wenn er nach usSekunden aus-
    lÑuft, wird die Message TIMER_IND in die Queue der entsprechenden Ebene
    gesteckt; der Messageparameter kann Åber die Macros TimerGetRep und
    TimerGetParam auseinandergenommen werden. TimerGetRep liefert wie oft
    der Timer schon abgelaufen ist und TimerGetParam liefert den beim TimerSet
    Åbergebenen Parameter bParam.
    FÅr D3 gibt es MAX_PLCI Timer, die gestartet werden kînnen. Wenn ein Timer
    auslÑuft, dann wird die Message D3 in die Queue gesteckt.
\*---------------------------------------------------------------------------*/
#define D1_SetTimer(c,t,n,p)            TIMER_SetTics (T_D1(c), t, n, p, 0)
#define D2_SetTimer(c,t,n,p)            TIMER_Set   (T_D2(c), t, n, p, 0)
#define D3I_SetTimer(c,t,n)             TIMER_Set   (T_D3I(c), t, n, 0, 0)
#define D3I_SetTimerFBOX(c,t)           TIMER_SetFBOX   (T_D3I(c), t)
#define D3_SetTimer(c,t,n,plci,state)   TIMER_SetD3 (T_D3(plci), t, n, state, c)

/*---------------------------------------------------------------------------*\
    void Bx_SetTimer(USHORT usSekunden, BYTE bRep, BYTE bParam, BCHAN BChan);

    Der Timer fÅr die Ebene wird gestartet. Wenn er nach usSekunden aus-
    lÑuft, wird die Message TIMER_IND in die Queue der entsprechenden Ebene
    gesteckt; der Messageparameter kann Åber die Macros TimerGetRep und
    TimerGetParam auseinandergenommen werden. TimerGetRep liefert wie oft
    der Timer schon abgelaufen ist und TimerGetParam liefert den beim TimerSet
    Åbergebenen Parameter bParam.
\*---------------------------------------------------------------------------*/
#define B1_SetTimer(t,n,p,c)            TIMER_Set (T_B1(c), t, n, p, 0)
#define B2_SetTimer(t,n,p,c)        TIMER_Set (T_B2(c), t, n, p, 0)
#define B2_X31SetTimer(t,n,p,c)     TIMER_Set (T_B2_X31(c), t, n, p, 0)
#define B3_SetTimer(t,n,p,c)            TIMER_Set (T_B3(c), t, n, p, 0)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define D1_ResetTimer(c,n)                      TIMER_Reset (T_D1(c), n)
#if defined (MULTI_D2)
#define D2_ResetTimer(c,n)                      TIMER_Reset (T_D2(c), n)
#else
#define D2_ResetTimer(n)                        TIMER_Reset (T_D2(0), n)
#endif
#define D3_ResetTimer(plci,n)       TIMER_Reset (T_D3(plci), n)
#define B1_ResetTimer(n,c)                      TIMER_Reset (T_B1(c), n)
#define B2_ResetTimer(n,c)                      TIMER_Reset (T_B2(c), n)
#define B2_X31ResetTimer(n,c)       TIMER_Reset (T_B2_X31(c), n)
#define B3_ResetTimer(n,c)                      TIMER_Reset (T_B3(c), n)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define D1_StopTimer(c)                         TIMER_Reset (T_D1(c), 0)
#if defined (MULTI_D2)
#define D2_StopTimer(c)                         TIMER_Reset (T_D2(c), 0)
#else
#define D2_StopTimer()                          TIMER_Reset (T_D2(0), 0)
#endif
#define D3_StopTimer(plci)                      TIMER_Reset (T_D3(plci), 0)
#define D3I_StopTimer(c)                        TIMER_Reset (T_D3I(c), 0)
#define B1_StopTimer(c)                         TIMER_Reset (T_B1(c), 0)
#define B2_StopTimer(c)                         TIMER_Reset (T_B2(c), 0)
#define B2_X31StopTimer(c)          TIMER_Reset (T_B2_X31(c), 0)
#define B3_StopTimer(c)                         TIMER_Reset (T_B3(c), 0)


#ifdef __cplusplus
}
#endif


#endif
