/*--------------------------------------------------------------------------------------*\

    $Id: cm_p.c 1.41 2006/10/16 17:09:33Z strevisany Exp $

    $Log: cm_p.c $
    Revision 1.41  2006/10/16 17:09:33Z  strevisany
    Revision 1.40  2006/07/12 07:10:43Z  strevisany
    - Virtuelle BChans fuer SIP-controller
    Revision 1.39  2005/11/09 10:25:45Z  strevisany
    Revision 1.38  2005/06/13 08:38:14Z  strevisany
    Revision 1.37  2005/05/11 13:17:59Z  NPansch
    - NP: Bugfix NT_D_Channel-Abhängigkeit korrigiert
    Revision 1.36  2005/03/23 12:02:46Z  strevisany
    Revision 1.35  2005/03/23 10:10:29Z  broesicke
    d2l_activate nur für NT
    Revision 1.34  2005/03/18 11:26:31Z  broesicke
    d2l_activate
    Revision 1.33  2005/02/24 13:50:24Z  strevisany
    - neue Codec-Schnittstelle für POTS und Ubik2
    Revision 1.32  2005/02/23 07:21:28Z  strevisany
    Revision 1.31  2005/02/18 12:36:24Z  strevisany
    Revision 1.30  2005/02/18 11:26:59Z  strevisany
    Revision 1.29  2005/02/09 15:53:11Z  MPlein
    -MP: Fehlende Includes
    Revision 1.28  2005/02/09 10:42:16Z  MPlein
    -KL/MP: NT_MODE
    Revision 1.27  2005/02/09 09:21:54Z  MPlein
    -MP: Neue D2l
    Revision 1.26  2004/09/14 10:34:14Z  NPansch
    - NP: Integration der AMA-OS-Lib-Ansteuerung für den CAPI-Filter-Treiber
    Revision 1.25  2004/06/02 07:52:09Z  MPlein
    -MP: DTRANSP_OVER_B
    Revision 1.24  2004/04/27 12:38:30Z  klinde
    Änderungen für Linux-Umgebung
    Revision 1.23  2004/02/20 09:50:36Z  strevisany
    Revision 1.22  2004/02/12 11:23:08Z  strevisany
    Revision 1.21  2004/02/10 12:28:38Z  NPansch
    - NP/ST: für AR7: Teile trotz gesetztem FRITZX reinnehmen
    Revision 1.20  2003/12/10 10:59:24Z  mbahr
    Revision 1.19  2003/08/06 08:18:13Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.18  2003/02/18 15:20:03Z  NPansch
    - NP: F!X PC PowerManagement: bei LISTEN wieder Aufbau nach PowerUp
    Revision 1.17  2001/07/24 13:12:05Z  broesicke
    M3_Init() entfernt
    Revision 1.12  2001/06/07 11:24:57Z  broesicke
    M3_Init() eingefügt
    Revision 1.11  2001/06/07 07:41:10Z  HJOrtmann
    - HJO/MP: ATM 2 Interfaces
    Revision 1.10  2001/05/31 12:53:19Z  mplein
    -MP/NP: D_MAXCHANNEL > 1 darf bei ATM nicht zum Compilefehler führen
    Revision 1.9  2001/05/31 11:41:09Z  mplein
    -MP/NP: 2 Controller für ATM
    Revision 1.8  2001/01/09 13:44:55Z  HJOrtmann
    - HJO: Header

\*-------------------------------------------------------------------------------------*/

#include "mem_sub.h"
#include "manuint.h"
#if defined(FRITZX) && !defined(__linux__)
#define                 Scheduler_InitResetAllRessourcen()
#define                 CM_ResetAllRessources()
#else /* FRITZX */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#include "e1.h"
#include "b2.h"
#include "manu.h"
#if defined(D2L_NT)
#include "d2l_d3.h"
#endif /*--- #if defined(D2L_NT) ---*/
#include "bdata.h"
#include "cm.h"
#include "patch.h"
#include "queues.h"
#if defined(NT_D_CHANNEL)
#include "d3n_interface.h"
#endif
extern  void            Scheduler_InitResetAllRessourcen(void);
static  void            CM_ResetAllRessources(void);
#endif /* FRITZX */

#if defined(FRITZX)
extern  int             InitAnalog(void);
extern  void            ExitAnalog(void);
#else /* FRITZX */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define                 InitAnalog()    (0)
#define                 ExitAnalog()
#endif /* FRITZX */

#if defined(M3)
extern void M3_Init(void);
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(__linux__) && !defined(FAX) && defined(DTMF)
unsigned int FAXisHardWorking(void) {
    return 0;
}
#endif /*--- #if defined(__linux__) && !defined(FAX) && defined(DTMF) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CM_Start () {

/*--- #undef DYN_MEM ---*/
#if !defined(RM_MEMSUB)
#   if !defined(DYN_MEM)
    static char MEMPOOL[CmC_Malloc];
#   else
    BYTE   *MEMPOOL;
#   endif
#endif
    int                       Interface;

    NOT_USED(INTERNALVERSION);

    InitProtocols();

    if (!TIMER_Init()) return 1;

#if !defined(RM_MEMSUB)
#   if !defined(DYN_MEM)
    memset (MEMPOOL, 0, CmC_Malloc);
#   else
    MEMPOOL = CA_MALLOC (CmC_Malloc);
    if (!MEMPOOL) {
        printk("ERROR: no memory ! (need %u bytes)\n", CmC_Malloc);
        return 1;
    }
#   endif /*--- #if !defined(RM_MEMSUB) ---*/
    MEM_SubGlobalInit(MEMPOOL, CmC_Malloc, TRUE);

#endif
    QUEUE_Init();

    /*----- Init der E2 -----*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    B2_Init();
#endif
    D2_Init();

    /*----- Init der E3 -----*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    BDATA_Init();
    B3_Init();
#endif
    D3_Init();
#if defined(NT_D_CHANNEL)
    D3N_Init(NT_D_CHANNEL_MAX - NT_D_CHANNEL + 1/*Anzahl*/, NT_D_CHANNEL/*Offset*/);
#endif /*--- #if defined(NT_D_CHANNEL) ---*/

#if defined(M3)
    M3_Init();
#endif

    #ifdef X25
    X25_Init();
    #endif

    if (CAPI_Init()) return 1;
#   if !defined (CAPI20_ONLY)
    InitAdapter();
#   endif

    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {
        CAPI_GetProfile(Interface);
    }

    return 0;
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if !defined(FRITZX) || defined(__linux__)
static void CM_ResetAllRessources(void)
{
    BYTE                     *MEMPOOL;

    B2Co_ResetAllRessourcen();
#   ifdef X25
    X25Rm_ResetAllRessourcen();
#   endif
    CAPI_GetProfileResetAllRessourcen();
    CAPI_InitResetAllRessourcen();
#   if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    BDATA_InitResetAllRessourcen();
#   endif
    InitAdapter_ResetAllRessourcen();
    Scheduler_InitResetAllRessourcen();
    QUEUE_ResetAllRessourcen();
    Patch_ResetAllRessourcen();
    MEMPOOL = MEM_SubResetAllRessourcen();
#   if defined(DYN_MEM)
    if (MEMPOOL != NULL)
    {
        CA_FREE(MEMPOOL);
    }
#   endif
    pfCA_WakeupControl = NULL;
    pfCA_SchedulerControl = NULL;
    pfCA_IndicateVersion = NULL;
}
#endif /* !defined(FRITZX) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *CM_Init (unsigned BaseAdr, unsigned IRQ) {
    char            *Version;
    Version = BuildVersionString(BaseAdr);

/*--- CA_PRINTF("STACK: CM_Init(IO=%x, IRQ=%d)\n", BaseAdr, IRQ); ---*/
#if defined(NT_D_CHANNEL)
    if (D3N_Init_phase2() != 0) {
        TIMER_Exit();
        return NULL;
    }
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
    if (E1_Init (BaseAdr, IRQ)) {
        TIMER_Exit();
        return NULL;
    }
    return Version;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CM_Activate (void) {
    int Interface;

    if (E1_Activate()) return -1;

    /*----- jetzt geht's los -----*/
    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {

        /*--- aktualisieren (wakeup) ---*/
        CAPI_RebuildD3Mask(Interface, FALSE);
		#if defined (NT_D_CHANNEL)
		if (Interface >= NT_D_CHANNEL) continue;
		#endif
		#if defined(POTS_D_CHANNEL)
		if (Interface >= POTS_D_CHANNEL) continue;
		#endif
		#if defined(SIP)
		if (Interface >= SIP_D_CHANNEL) continue;
		#endif
		if (D2_ON[Interface])
		{
			D2_Enqueue32 ( DL_ESTABLISH_REQ, 10, 0,
						   ChM_CreateChanId(ChC_DChanId, Interface)
						 );
		}
    }
    Interface = InitAnalog();
#if defined(D2L_NT)
    d2l_activate( );
#endif
   return Interface; 
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CM_Exit (void) {
    ExitAnalog( );
    E1_Exit();
#if defined(NT_D_CHANNEL)
    D3N_Exit();
#endif /*--- #if defined(NT_D_CHANNEL) ---*/
    TIMER_Exit();
    CM_ResetAllRessources();
    return 0;
}


#if !defined(FRITZX) || defined(__linux__)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PowerUp(unsigned Initialize) {
    unsigned Interface;
    D2_PowerUp();
    E1_PowerUp(Initialize);
    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {
        CAPI_RebuildD3Mask(Interface, FALSE);
    }
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
    CAP_MPowerUp();
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PowerDown (void) {
    E1_PowerDown();
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CM_TimerIrqControl (unsigned bEnable) {
    if (bEnable)
        E1_EnableTimer();
    else
        E1_DisableTimer();
}

/*---------------------------------------------------------------------------*\
        Ist es überhaupt sinnvoll wakeup zu unterstützen, wird für User-Control
        genutzt. Wakeup macht z.B. keinen Sinn bei D2_ON

        A: CM_WakeupSupportable () == TRUE --> es gibt mind. eine Situtation in der
           CM_PowerControl (x, TRUE, y) == TRUE liefern kann
        U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
unsigned CM_WakeupSupportable(void) {
    unsigned Interface;
    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {
        if (D2_ON[Interface] == TRUE) return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
        Ist der Stack bereit für PowerDown?
        Return: TRUE bereit
                FALSE nicht bereit
\*---------------------------------------------------------------------------*/
unsigned int ReadyForPowerDown(unsigned bWakeupEnabled) {
    unsigned Interface;
    for (Interface = 0; Interface < D_MAXCHANNEL; Interface++) {
        if (D2_GetState(Interface)) return FALSE;
        if (!bWakeupEnabled && CAPI_RebuildD3Mask(Interface, FALSE)) return FALSE;
    }
    return TRUE;
}

/*---------------------------------------------------------------------------*\
        PowerManagement Control

        bPowerDown == TRUE: Device soll runtergefahren werden
            bForce == TRUE:     unbedingt, ohne Möglichkeit zur Ablehnung
                                in diesem Fall bWakeupControl ohne Bedeutung
            bForce == FALSE:    Ablehnung, wenn nicht möglich/sinnvoll
                bWakeupEnabled == TRUE:         wenn keine IRQs/Aktivitäten mehr
                bWakeupEnabled == FALSE: wenn keine Anwendung im LISTEN o.ä.

        bPowerDown == FALSE:Aufwecken nach erfolgtem Powerdown
            bForce == TRUE:     HW komplett neu aufsetzen
            bForce == FALSE:    HW ist in altem Zustand
            bWakeupEnabled n/a

        Returnwert:
            0: Anforderung abgelehnt, sollte nur bei (BPowerDown && !bForce) auftreten
            ansonsten: ok

        U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
unsigned CM_PowerControl (unsigned bPowerDown, unsigned bWakeupEnabled, unsigned bForce) {
    if (bPowerDown == FALSE) {
        PowerUp(bForce);
        return TRUE;
    }
    if (bForce == FALSE && ReadyForPowerDown(bWakeupEnabled) == FALSE) {
        return FALSE;
    }
    PowerDown();
    return TRUE;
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
   if (Nr < 3) return;
   pfCA_IndicateVersion = pFunctions->IndicateVersion;
}


#endif /* ! FRITZX  || __linux__ */

#if defined(_MSDOS)
#include <stdarg.h>
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (_MSC_VER == 800)
#pragma warning(disable:4704)
#endif
static volatile unsigned short NoOfEnterCritical = 0;
static volatile unsigned short FlagsBeforeCLI;
#if defined (NDEBUG)
void EnterCritical (void)
#else
void _EnterCritical (char *file, int line)
#endif
{
    unsigned short Flags;
    __asm {
        pushf
        cli
        pop     ax
        mov     [Flags], ax
    }
    if (++NoOfEnterCritical == 1) {
        FlagsBeforeCLI = Flags;
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined (NDEBUG)
void LeaveCritical (void)
#else
void _LeaveCritical (char *file, int line)
#endif
{
    if (--NoOfEnterCritical == 0) {
        if (FlagsBeforeCLI & 0x200) {
            __asm sti;
        }
    }
}

#if !defined (NDEBUG)
void _Enable(char *file, int line) {_EnterCritical (file, line); }
void _Disable(char *file, int line) {_LeaveCritical (file, line); }
#undef EnterCritical
#undef LeaveCritical
void EnterCritical() {_EnterCritical (__FILE__, __LINE__); }
void LeaveCritical() {_LeaveCritical (__FILE__, __LINE__); }
#endif

#if (_MSC_VER == 800)
#pragma warning(default:4704)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_PRINTF (char *fmt, ...) {
#   if defined(NDEBUG)
    NOT_USED(fmt);
#   else
    va_list marker;
    char buffer[256];
    va_start( marker, fmt );
    vsprintf( buffer, fmt, marker );
    va_end( marker );
    CA_PUTS (buffer);
#   endif
}

#endif  /* _MSDOS */

