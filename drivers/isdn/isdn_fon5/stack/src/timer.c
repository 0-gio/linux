/*---------------------------------------------------------------------------*\

 * $Id: timer.c 1.30 2006/06/27 14:26:33Z strevisany Exp $

 * $Log: timer.c $
 * Revision 1.30  2006/06/27 14:26:33Z  strevisany
 * Revision 1.29  2005/02/18 12:05:58Z  broesicke
 * Anpassung für D2L-Integration in FritzBox
 * Revision 1.28  2005/02/16 14:39:58Z  broesicke
 * D2L repariert für ALADIN4
 * Revision 1.27  2005/02/08 16:29:10Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.26  2004/12/10 11:46:06Z  broesicke
 * Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.25  2004/11/23 17:22:44Z  strevisany
 * Revision 1.24  2004/11/18 07:50:23Z  broesicke
 * D2L nicht mehr ben”tigt
 * Revision 1.23  2004/09/14 12:59:37Z  strevisany
 * - Es gibt auch noch 16Bit Plattform!
 * Revision 1.22  2004/08/06 10:57:41Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.21  2004/06/02 08:20:21Z  broesicke
 * Revision 1.20  2004/06/02 08:13:54Z  broesicke
 * keine Queues für D2L
 * Revision 1.19  2004/06/02 07:49:54Z  MPlein
 * -MP: Kosmetik
 * Revision 1.18  2004/05/26 08:13:54Z  broesicke
 * Revision 1.17  2001/10/24 12:06:48Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.16  2000/07/10 14:22:56Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.15  1999/08/04 15:41:54Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.14  1999/07/01 08:17:30Z  HJOrtmann
 * - HJO: zur Sicherheit initialisieren...
 * Revision 1.13  1999/06/11 09:21:15  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.12  1999/06/09 12:02:03  HJOrtmann
 * - HJO/MaPom: weiter für C4
 * Revision 1.11  1999/05/31 12:40:34  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.10  1999/05/04 13:20:07  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.9  1998/01/22 11:01:43  HJOrtmann
 * - HJO: Intelligentes IRQ Management (passive Karten)
 * Revision 1.8  1997/03/14 14:48:59  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.7  1996/10/04 15:56:57  HJORTMANN
 * - HJO: Cut/Paste Fehler
 * Revision 1.6  1996/10/04 10:57:06  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.5  1996/09/27 10:44:26  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.4  1996/07/24 17:44:49  DFRIEDEL
 * - Diego/MP: MULTI_D2 mehrere D2-Timers (derzeit 2)
 * Revision 1.3  1996/06/10 10:29:36  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine Fax-Timer mehr
 * Revision 1.2  1996/04/22 11:10:51  HJORTMANN
 * -HJO: MODEM_* auskommentiert
 * Revision 1.1  1996/03/08 16:22:08  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"

#include "bchannel.h"
#include "queues.h"
#include "messages.h"
#include "mytimer.h"
#include "critical.h"
#include "channel.h"
#include "lower.h"

#if defined(D2L) 
#include "d2l_d3.h"
#if !defined(D2L_NT) 
#include "d3_d2l.h"
#endif
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct _TIMER {
    void    (*CallBack)(USHORT, USHORT, BCHAN);
    BCHAN   BChan;
    int     bRep;
    int     bParam;
    int     bParam1;
} TIMER[MAX_TIMER+1];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Timer_D1(USHORT param, USHORT param1, ChT_Channel C)    { D1_Enqueue32 (TIMER_IND, param, param1, C); }
static void Timer_D2(USHORT param, USHORT param1, ChT_Channel C) { D2_Enqueue32 (TIMER_IND, param, param1, C); }

static void Timer_D3(USHORT param, USHORT param1, ChT_Channel C) { D3_Enqueue32 (TIMER_IND, param, param1, C); }
static void Timer_D3I(USHORT param, USHORT param1, ChT_Channel C) { D3_Enqueue32 (TIMER2_IND, param, param1, C); }

#if !defined(NO_BCHANNEL)
static void Timer_B1(USHORT param, USHORT param1, BCHAN BCh)     { B1_Enqueue32 (TIMER_IND, param, param1, BCh); }
static void Timer_B2(USHORT param, USHORT param1, BCHAN BCh)     { B2_Enqueue32 (TIMER_IND, param, param1, BCh); }
static void Timer_B3(USHORT param, USHORT param1, BCHAN BCh)     { B3_Enqueue32 (TIMER_IND, param, param1, BCh); }
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static CA_RESTARTTIMER TimerFkt (void __far*     Param) {
    struct _TIMER __far *pT;

    pT = (struct _TIMER __far *)Param;

    if (!pT->bRep) return CA_TIMER_END;
    pT->bRep--;

    EnterCritical();
    (*pT->CallBack)(MAKEUSHORT(pT->bRep, pT->bParam), pT->bParam1, pT->BChan);
    LeaveCritical();

    return (CA_RESTARTTIMER)(pT->bRep ? CA_TIMER_RESTART : CA_TIMER_END);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL TIMER_Init() {

    USHORT  usCount;
#   if !defined(NO_BCHANNEL)
    BCHAN   BChan;
#   endif

    memset (TIMER, 0, sizeof(TIMER));
    if (CA_TIMER_NEW(MAX_TIMER)) return FALSE;

    /*----- D-Kanal -----*/
    for (usCount = 0; usCount < D_MAXCHANNEL; usCount++) {
        TIMER[T_D1(usCount)].CallBack = (void (*)(USHORT,USHORT,BCHAN)) Timer_D1;
        TIMER[T_D1(usCount)].BChan = ChM_CreateChanId(ChC_DChanId, usCount);
    }

    for (usCount = 0; usCount < MAX_D2_TIMER; usCount++) {
        TIMER[T_D2(usCount)].CallBack = (void (*)(USHORT,USHORT,BCHAN)) Timer_D2;
        TIMER[T_D2(usCount)].BChan = ChM_CreateChanId(ChC_DChanId, usCount);
    }

    for (usCount = 0; usCount < D3_MAXX_PLCI; usCount++) {
        TIMER[T_D3(usCount)].CallBack = (void (*)(USHORT,USHORT,BCHAN)) Timer_D3;
        TIMER[T_D3(usCount)].bParam = usCount;
    }

    for (usCount = 0; usCount < D_MAXCHANNEL; usCount++) {
        TIMER[T_D3I(usCount)].CallBack = (void (*)(USHORT,USHORT,BCHAN)) Timer_D3I;
        TIMER[T_D3I(usCount)].BChan = ChM_CreateChanId(ChC_DChanId, usCount);
    }

#   if !defined(NO_BCHANNEL)
    /*----- jetzt B-Kanal -----*/
    for (BChan = 0; BChan < B_MAXCHANNEL; BChan++) {
        TIMER[T_B1(BChan)].CallBack = Timer_B1;
        TIMER[T_B1(BChan)].BChan = BChan;

        TIMER[T_B2(BChan)].CallBack = Timer_B2;
        TIMER[T_B2(BChan)].BChan = BChan;

        TIMER[T_B3(BChan)].CallBack = Timer_B3;
        TIMER[T_B3(BChan)].BChan = BChan;
    }
#   endif

#if defined(X31)
    /*----- jetzt X31-Kanal -----*/
    for (BChan = 0; BChan < B_MAXX31CHANNEL; BChan++) {
        TIMER[T_B2_X31(BChan)].CallBack = Timer_B2;
        TIMER[T_B2_X31(BChan)].BChan = ChM_CreateChanId(ChC_MixChanId, BChan);
    }
#endif

    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TIMER_Exit() {
    CA_TIMER_DELETE();
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(__linux__)
void TIMER_SetFBOX (USHORT usLayer, USHORT usMilliSekunden) {
    struct _TIMER   *pT = &TIMER[usLayer];


    if (usMilliSekunden) {
        pT->bRep   = 1;
        pT->bParam = 0;
        pT->bParam1= 0;
        CA_TIMER_START (usLayer, usMilliSekunden, pT, TimerFkt);
    }
    else {
        pT->bRep   = 0;
        CA_TIMER_STOP (usLayer);
    }
}
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TIMER_Set (USHORT usLayer, USHORT usSekunden, BYTE bWiederholung, BYTE bParam, int bParam1) {
    struct _TIMER   *pT = &TIMER[usLayer];


    if (usSekunden) {
        pT->bRep   = bWiederholung;
        pT->bParam = bParam;
        pT->bParam1= bParam1;
        CA_TIMER_START (usLayer, usSekunden * MSEC_PER_SEC, pT, TimerFkt);
    }
    else {
        pT->bRep   = 0;
        CA_TIMER_STOP (usLayer);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TIMER_SetD3 (USHORT usLayer, USHORT usSekunden, BYTE bWiederholung, int Param1, int Interface) {
    struct _TIMER   *pT = &TIMER[usLayer];


    if (usSekunden) {
        pT->bRep   = bWiederholung;
        pT->bParam1= Param1;
        pT->BChan  = Interface;
        CA_TIMER_START (usLayer, usSekunden * MSEC_PER_SEC, pT, TimerFkt);
    }
    else {
        pT->bRep   = 0;
        CA_TIMER_STOP (usLayer);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TIMER_SetTics (USHORT usLayer, USHORT usmsec, BYTE bWiederholung, BYTE bParam, int bParam2) {
    struct _TIMER   *pT = &TIMER[usLayer];

    if (usmsec) {
        pT->bRep   = bWiederholung;
        pT->bParam = bParam;
        pT->bParam1= bParam2;
        CA_TIMER_START (usLayer, usmsec, pT, TimerFkt);
    }
    else {
        pT->bRep   = 0;
        CA_TIMER_STOP (usLayer);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TIMER_Reset (USHORT usLayer, BYTE bWiederholung) {
    TIMER[usLayer].bRep = bWiederholung;
    if (!bWiederholung) CA_TIMER_STOP (usLayer);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (C_PASSIV)
BOOL TIMER_NotActive() {
    USHORT  i;
    for (i = 0; i <= MAX_TIMER; i++) {
        if (TIMER[i].bRep != 0) return FALSE;
    }
    return TRUE;
}
#endif
