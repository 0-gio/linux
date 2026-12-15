/*---------------------------------------------------------------------------*\

 * $Id: cm_a.c 1.36 2005/11/21 14:17:34Z broesicke Draft $

 * $Log: cm_a.c $
 * Revision 1.36  2005/11/21 14:17:34Z  broesicke
 * limits.h nur für linux nicht
 * Revision 1.35  2005/11/21 13:19:55Z  broesicke
 * limits.h wird benötigt
 * Revision 1.34  2005/10/28 09:16:37Z  strevisany
 * - limits.h nicht mehr für linux, für alle anderen auch nicht?
 * Revision 1.33  2005/02/18 12:05:53Z  broesicke
 * Anpassung für D2L-Integration in FritzBox
 * Revision 1.32  2005/02/16 14:39:53Z  broesicke
 * D2L repariert für ALADIN4
 * Revision 1.31  2005/02/08 15:54:50Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.30  2004/12/10 11:46:02Z  broesicke
 * Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.29  2004/11/29 13:22:29Z  broesicke
 * stack size für Aladin4
 * Revision 1.28  2004/11/18 07:42:16Z  broesicke
 * Header d3_d2l_intf.h -> d3_intf.h
 * Revision 1.27  2004/10/20 13:43:33Z  strevisany
 * Revision 1.26  2004/10/05 14:46:32Z  strevisany
 * Revision 1.25  2004/08/05 09:28:10Z  ugillieron
 * Revision 1.24  2004/07/28 15:13:59Z  ugillieron
 * Weniger Stack (== Speicher) fuer Aladin4 CAPI Applikation
 * Revision 1.23  2004/06/17 07:56:20Z  strevisany
 * Defines bereinigt
 * Revision 1.22  2004/06/11 08:35:43Z  ugillieron
 * D-Kanal Aufbau darf bei ALADIN4 CM_Activate() nicht blockieren; deshalb am Anfang von sched() ausfuehren.
 * Revision 1.21  2004/06/02 07:52:09Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.20  2004/05/26 08:13:51Z  broesicke
 * Revision 1.19  2002/11/15 12:17:36Z  mpommerenke
 * - MaPom: Anpassungen für DSL_2AB
 * Revision 1.18  2002/11/14 16:11:27Z  mpommerenke
 * - MaPom: Apassungen für DSL_2AB (BlackFin)
 * Revision 1.17  2001/10/24 12:06:46Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.16  2001/10/11 14:02:17Z  MPommerenke
 * Revision 1.15  2001/10/11 13:25:34Z  strevisany
 * Revision 1.14  2001/10/09 21:01:02Z  strevisany
 * Revision 1.13  2001/08/30 15:54:00Z  Strevisany
 * - ST: Anpassung an ARM/Aladin3
 * Revision 1.12  2001/06/07 07:41:09Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.11  2001/02/01 11:23:55Z  HJOrtmann
 * - HJO/ST: D3_RemoteWakeup support
 * Revision 1.10  2001/01/09 13:45:44Z  HJOrtmann
 * - MaPom/HJO: 4 Bytes Dummydaten bei Powerdown/up

\*---------------------------------------------------------------------------*/
#ifndef _CM_A_C_
#define _CM_A_C_

#if !defined(ALADIN4)
#include <chan.h>
#endif
#include <sema.h>
#if !defined(ALADIN4)
#include <thread.h>
#endif
#include <timer.h>
# if !defined (__linux__)
#include <limits.h>
#endif
#include "critical.h"
#include "mem_sub.h"
#include "d3_data.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "bdata.h"
#endif
#include "lower.h"
#if defined(T1_T)
#  include "t1_led.h"
#  include "rpc_td.h"
#  include "rpc_tb.h"
   extern CHAN **CAPIInports, **CAPIOutports;
#endif /* T1_T */

SEMA     SemaSched[1];

#if defined(D2L) && !defined(D2L_NT)
#include "d3_d2l.h"
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_transputer)
       char 	PATCH_FAXPOLL2[12];	/* faxlib compatibility */
static USHORT   IRQ_STACKSIZE;
static BYTE     *IRQ_STACK;
static CHAN     *IRQ_Chan;
unsigned int 	T1T_LedExitCause = 0;
#if !defined(T1)
void CM_Switch_Led(BOOL LedON, USHORT Led) {NOT_USED(LedON); NOT_USED(Led); }
#endif
#endif /* _transputer */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(MOBILE)
extern void Serial_Interrupt(void);
#define CM_HandleEvents	Serial_Interrupt
#endif

/*---------------------------------------------------------------------------*\
    1. CM_Start (nach CM_Start kann CA_PUTS aufgerufen werden)
    2. CM_Init
    3. CM_Activate
\*---------------------------------------------------------------------------*/
unsigned CM_Start(void) {
    NOT_USED(INTERNALVERSION);
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(_transputer)
BYTE *CM_Init (CHAN *Irq, BYTE *Stack, unsigned Size)
#else
BYTE *CM_Init (void)
#endif
{
    BYTE            *Version;
    BYTE            *MEMPOOL;

#if 0
static BYTE version[256];
#define add(s,l) (memcpy(version+version[0]+1, s, l+1), \
                  version[version[0]]=l, \
                  version[0]+=l+1)

    add("Josh", 5);
    add("Dummy", 6);
    add("HardWareId", 11);
    add("00000000", 9);
    add("Option", 7);
    add("Profil", 7);
    add("Profile", 8);
    add("\x02", 1);
    version[0]--;
    return version;
#endif

    InitProtocols();
#   if defined(_transputer)
    IRQ_Chan = Irq;
    IRQ_STACKSIZE = Size;
    IRQ_STACK = Stack;
#   endif


    MEMPOOL = CA_MALLOC(CmC_Malloc);
    if (!MEMPOOL) return NULL;
    MEM_SubGlobalInit(MEMPOOL, CmC_Malloc, TRUE);

    QUEUE_Init();

    Version = (BYTE *)BuildVersionString(0);

    /*----- timer modul -----*/
    if (!TIMER_Init()) return NULL;
#if defined(D2L) && !defined(D2L_NT)
    if ( ! d3_d2l_init( ))
        return NULL;
#endif
    /*----- E1 -----*/
#if !defined(D2L) || defined(D2L_NT)
    if (E1_Init (0,0)) {
        TIMER_Exit();
        return NULL;
    }
#endif

#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    B2_Init();
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
#   if !defined(MOBILE) && !defined(D2L)
    D2_Init();
#   endif
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    BDATA_Init();
    B3_Init();
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
    D3_Init();
    #ifdef X25
    X25_Init();
    #endif

    if (CAPI_Init()) return NULL;
#   if !defined (CAPI20_ONLY)
    InitAdapter();
#   endif

#   if defined(T1_T)
    InitLeds();
#   endif

    return Version;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(T1_T) && !defined(C4) && !defined(ARM) && !defined(BLKFN)
static void irq (void) {
    char    b;
    for (;;) {
            chan_in_byte (&b, IRQ_Chan);
            CM_HandleEvents();
    }
}
#endif /*--- #if !defined(T1_T) && !defined(C4) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void sched() {
    static unsigned long OldMSec = 0;
           unsigned long MSec;
    unsigned int Controller;

#   if !defined(MOBILE)
    for(Controller = 0 ; Controller < D_MAXCHANNEL ; Controller++) {
        if (D2_ON[Controller]) {
            D2_Enqueue32 (DL_ESTABLISH_REQ, 10, 0, ChM_CreateChanId(ChC_DChanId, Controller));
        }
    }
#   endif

    for (;;) {
        sema_wait (SemaSched);
        CM_Schedule();
        MSec = CA_MSEC();
        if (MSec < OldMSec) {
            MSec += (ULONG_MAX - OldMSec);
        }
        else {
            MSec -= OldMSec;
        }
        if (MSec > 50) {
            OldMSec = CA_MSEC();
            CA_TIMER_POLL();
        }
        sema_signal (SemaSched);
#if !defined(C4) && (defined(ARM) || defined(BLKFN))
        CA_Schedule_Wait();
#else /*--- #if !defined(C4) && defined(ARM) ---*/
        thread_deschedule();
#endif /*--- #else ---*/ /*--- #if !defined(C4) && defined(ARM) ---*/
    }
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CM_Activate (void) {

    Process * pp;

    sema_init (SemaSched, 1);

#   if defined(T1_T)
    RPC_CAPI_BChannel_Init (CAPIOutports[3],  /*----- Req --###*/
                            CAPIInports[3],   /*----- Conf --###*/
                            CAPIInports[2],   /*----- Ind --###*/
                            CAPIOutports[2]); /*----- Resp --###*/

    RPC_CAPI_DChannel_Init (CAPIOutports[1],  /*----- Req --###*/
                            CAPIInports[1],   /*----- Conf --###*/
                            CAPIInports[4],   /*----- Ind --###*/
                            CAPIOutports[4]); /*----- Resp --###*/
    pp = (Process *)CA_MALLOC (sizeof (Process));
    ProcInit (pp, sched, (int *)IRQ_STACK, IRQ_STACKSIZE, 0);
    ProcRun (pp);
#   else
#   if defined(C4)
    pp = ProcAlloc (sched, 32 * 1024, 0);
#   elif defined(ALADIN4)
    pp = ProcAlloc (sched, 512, 0);
#   else
    pp = ProcAlloc (sched, 2048, 0);
#   endif /* C4 */
    ProcRun (pp);
#   endif /* T1_T */

#   if !defined(T1_T) && !defined(C4) && !defined(ARM) && !defined(BLKFN)
    thread_start (irq, IRQ_STACK, IRQ_STACKSIZE, THREAD_URGENT, 0);
#   endif /*--- #if !defined(T1_T) && !defined(C4) && !defined(ARM) && !defined(BLKFN) ---*/
#if !defined(D2L) || defined(D2L_NT)
    E1_Activate();
    timer_delay (150);
#endif

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CM_Exit (void) {
#if !defined(D2L) || defined(D2L_NT)
    E1_Exit();
#endif
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void CM_RestoreData(void *pStackData, unsigned pStackDataLen) {
    NOT_USED(pStackData);
    NOT_USED(pStackDataLen);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CM_SaveData(void *pStackData, unsigned *pStackDataLen) {
    NOT_USED(pStackData);
    assert (*pStackDataLen >= 4);
    *pStackDataLen = 4;
    return TRUE;
}

/*---------------------------------------------------------------------------*\
	Ist es überhaupt sinnvoll wakeup zu unterstützen, wird für User-Control
	genutzt. Wakeup macht z.B. keinen Sinn bei D2_ON

	A: CM_WakeupSupportable () == TRUE --> es gibt mind. eine Situtation in der
	   CM_PowerControl (x, TRUE, y) == TRUE liefern kann
	U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
unsigned CM_WakeupSupportable(void) {
    int Interface;
    for(Interface = 0 ; Interface < D_MAXCHANNEL ; Interface++) {
        if (D2_ON[Interface]) return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
	PowerManagement Control

	bPowerDown == TRUE: Device soll runtergefahren werden
	    bForce == TRUE:	unbedingt, ohne Möglichkeit zur Ablehnung
				in diesem Fall bWakeupControl ohne Bedeutung
	    bForce == FALSE:	Ablehnung, wenn nicht möglich/sinnvoll
		bWakeupEnabled == TRUE:	wenn keine IRQs/Aktivitäten mehr
		bWakeupEnabled == FALSE: wenn keine Anwendung im LISTEN o.ä.

	bPowerDown == FALSE:Aufwecken nach erfolgtem Powerdown
	    bForce == TRUE:	HW komplett neu aufsetzen
	    bForce == FALSE:	HW ist in altem Zustand
	    bWakeupEnabled n/a

	Returnwert:
	    0: Anforderung abgelehnt, sollte nur bei (BPowerDown && !bForce) auftreten
	    ansonsten: ok

	U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
unsigned CM_PowerControl (unsigned bPowerDown, unsigned bWakeupEnabled, unsigned bForce,
                          void *pStackData, unsigned *pStackDataLen) {
    if (bPowerDown == FALSE) {
	if (pStackData) {
	    CM_RestoreData(pStackData, *pStackDataLen);
            CAPI_RebuildD3Mask(-1, TRUE);
	}
	return TRUE;
    }
    if (bForce == FALSE) {
        if (bWakeupEnabled) {
            D3_RemoteWakeup = TRUE;
        } else {
            if (CAPI_RebuildD3Mask(-1, FALSE)) return FALSE;
        }
    }
    return CM_SaveData(pStackData, pStackDataLen);
}

/*---------------------------------------------------------------------------*\
	Register dynamic CA_Functions ()
	Wird VOR dem CM_Start aufgerufen
\*---------------------------------------------------------------------------*/
void CM_RegisterDynamicCAFunctions (PDynamicCAFunctions pFunctions) {
   int Nr = pFunctions->NoOfFunctions;
   if (Nr < 1) return;
   pfCA_SchedulerControl = pFunctions->SchedulerControl;
   if (Nr < 2) return;
   pfCA_WakeupControl =    pFunctions->WakeupControl;
}
#endif /*--- #ifndef _CM_A_C_ ---*/

