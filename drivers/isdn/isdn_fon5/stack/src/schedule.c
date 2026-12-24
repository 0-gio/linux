/*---------------------------------------------------------------------------*\


 * $Log: schedule.c $
 * Revision 1.71  2006/05/30 10:06:03Z  strevisany
 * - NEIN: D3_Handler gibt es immer noch und muss auch aufgerufen werden!
 * - d3_main.c mit einbinden!
 * Revision 1.70  2006/05/11 11:39:09Z  klinde
 * D3_Handler wurde in D3Te_Handler umbenannt
 * Revision 1.69  2006/02/16 18:00:42Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.68  2005/08/23 15:26:18Z  strevisany
 * Revision 1.67  2005/07/28 08:09:19Z  strevisany
 * Revision 1.66  2005/03/16 06:57:49Z  broesicke
 * d2l_scan_timer auch f¸r D2L_NT
 * Revision 1.65  2005/02/18 12:05:58Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.64  2005/02/17 10:47:12Z  broesicke
 * Revision 1.63  2005/02/16 14:39:58Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.62  2005/02/10 13:42:29Z  MPlein
 * -MP:Warnings
 * Revision 1.61  2005/02/09 10:14:41Z  MPlein
 * -KL/MP: NT-MODE
 * Revision 1.60  2004/12/10 11:46:05Z  broesicke
 * ƒnderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.59  2004/11/18 07:49:08Z  broesicke
 * Header d3_d2l_intf.h -> d3_intf.h
 * Revision 1.58  2004/10/29 09:26:31Z  broesicke
 * network side, TEI verify
 * Revision 1.57  2004/10/05 14:46:32Z  strevisany
 * Revision 1.56  2004/09/14 12:28:16Z  strevisany
 * Revision 1.55  2004/09/14 10:19:18Z  NPansch
 * - NP: AMA: CA_IndicateVersion(); statisch als Funktion verf¸gbar
 * Revision 1.54  2004/09/14 10:02:41Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung f¸r den CAPI-Filter-Treiber
 * Revision 1.53  2004/08/26 15:52:11Z  strevisany
 * Revision 1.52  2004/07/28 15:13:36Z  ugillieron
 * Weniger Stack (== Speicher) fuer Aladin4 CAPI Applikation
 * Revision 1.51  2004/06/17 08:28:49Z  broesicke
 * Revision 1.50  2004/06/17 07:56:24Z  strevisany
 * Defines bereinigt
 * Revision 1.49  2004/06/02 08:13:53Z  broesicke
 * keine Queues f¸r D2L
 * Revision 1.48  2004/06/02 07:50:14Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.47  2004/05/26 08:14:30Z  broesicke
 * Revision 1.46  2004/02/12 15:15:21Z  NPansch
 *
 * Revision 1.45  2004/02/10 12:28:40Z  NPansch
 * - NP/ST: f¸r AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.44  2003/12/11 13:26:19Z  NPansch
 * - NP: CA_MAP_GET_CMSG() kˆnnte bei Relase eine Message einqueuen
 *       -> "SomethingDone" im Scheduler nˆtig
 * Revision 1.43  2002/12/02 11:57:52Z  NPansch
 * - NP: Polling der Ebene1 auch f¸r ATM-Karten
 * Revision 1.42  2002/10/24 12:27:55Z  NPansch
 * - NP: Bugfix Scheduler-Stopp/PPPoE: Abfrage, ob PPPoE-Timer l‰uft
 * Revision 1.41  2001/10/30 13:22:42Z  broesicke
 * Revision 1.40  2001/10/09 21:00:43Z  strevisany
 * Revision 1.39  2001/10/09 11:03:18Z  MPommerenke
 * - MaPom: neuer Watchdog
 * Revision 1.38  2001/06/07 11:06:31Z  broesicke
 * Scheduling f¸r M3 wie bei Passiv
 * Revision 1.37  2001/05/08 15:37:15Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.36  2001/04/03 07:19:48Z  mplein
 * -MP: B2M_CompileForK1197 als Ein/Ausschalter (ohne Warnings)
 * Revision 1.35  2001/03/30 10:37:05Z  mplein
 * -MP: Abnahmetest K1197 braucht Schedule der D2 nach D3 um
 *      die erwarteten Frames zu generieren.
 * Revision 1.34  2001/02/01 10:53:18Z  HJOrtmann
 * - HJO: f¸r FaxLib wg. 128byte fifo der PCIv2
 * Revision 1.33  2000/09/27 13:20:19Z  HJOrtmann
 * - HOJ/MB: bei ATC muﬂ Scheduler immer laufen
 * Revision 1.32  2000/09/18 14:08:19Z  NPansch
 * - NP/HJO: f¸r OS-Lib
 * Revision 1.31  2000/07/26 14:27:30Z  HJOrtmann
 * - HJO: Namens‰nderungen pfCA
 * Revision 1.30  2000/07/21 10:04:30Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.29  2000/07/13 13:23:41Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.28  2000/07/10 14:22:55Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.27  2000/03/16 14:21:08Z  HJOrtmann
 * - MP: bei T1 assert raus
 * Revision 1.26  2000/03/10 13:51:02Z  HJOrtmann
 * - HJO: neuer Scheduler
 * Revision 1.25  2000/02/02 15:02:11Z  HJOrtmann
 * - HJO/MP: Md_Flaggen (f¸r PostMortemDump im DEBUG Fall)
 * Revision 1.24  1999/09/07 14:09:07Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.23  1999/09/06 14:27:21Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.22  1999/08/02 12:02:17Z  HJOrtmann
 * - HJO et al: neue Analaog Schnittstelle (analog.h)
 * Revision 1.21  1999/07/01 08:53:48Z  HJOrtmann
 * - HJO: Kosmetik
 * Revision 1.20  1999/06/11 08:44:26  MPommerenke
 * - MaPom/Sven: Fritz!X no bchan, fax_handler auch bei b-karte
 * Revision 1.19  1999/06/02 12:31:34  HJOrtmann
 * - HJO/MaPom: C4 ber¸cksichtigen
 * Revision 1.18  1999/05/04 13:20:06  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.17  1999/03/01 15:51:49  HJOrtmann
 * - HJO: Anpassung ARM_CC
 * Revision 1.16  1998/11/11 16:14:21  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.15  1998/11/11 14:48:24  HJOrtmann
 * - HJO: E1_Handler - PollFunktion bei VCOMM Nutzung (V.24/USB)
 * Revision 1.14  1998/01/22 11:01:42  HJOrtmann
 * - HJO: Intelligentes IRQ Management (passive Karten)
 * Revision 1.13  1997/05/20 17:11:13  DFriedel
 * - Diego: Integration FAX/DTMF in Passiv
 *          FÅr C_PASSIV und FAX wird FAX_Handler aufgerufen
 * Revision 1.12  1997/03/14 14:48:58  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.11  1997/03/13 16:00:42  HJORTMANN
 * - HJO/JOSH: fÅr T1 par_malloc --> CA_MALLOC
 * Revision 1.10  1997/03/07 09:40:30  HJORTMANN
 * - HJO: vorlÑufig: wenn COMPRESSION, B nur in eine Richtung . TO DO !!!!
 * Revision 1.9  1997/03/06 14:56:28  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.8  1997/02/12 16:30:50  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.7  1996/12/19 09:41:46  HJORTMANN
 * - HJO: #if defined (CHECK_SCHED) eingefÅhrt
 * Revision 1.6  1996/09/09 10:48:47  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.5  1996/06/10 10:28:34  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Kein Aufruf des Fax-Handlers mehr
 * Revision 1.4  1996/05/28 18:40:04  DFRIEDEL
 * - Diego: MapNULL auch fÅr VxD nicht mehr notwendig
 * Revision 1.3  1996/05/14 11:47:03  HJORTMANN
 * -HJO: optimierter Scheduler/Mapper
 * Revision 1.2  1996/03/14 14:14:06  Diego
 * - Diego: Behandlung von defined (FAX) fÅr C_PASSIV korrigiert
 * Revision 1.1  1996/03/08 16:22:07  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "schedule.h"
#include "queues.h"
#include "e1.h"
#include "d3_hndlr.h"
#if !defined(D2L) || defined(D2L_NT)
#include "b2.h"
#endif
#if defined(NT_D_CHANNEL)
#include "d3n_capiinterface.h"
#include "d3n_timer.h"
#endif

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "b3_hdl.h"
#include "bdata.h"
#endif /*--- #if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) ---*/

#include "cap20d.h"
#include "ca_map.h"
#include "utils/cm.h"

#if defined(RTOS)
# include <sema.h>
#if !defined(ALADIN4)
# include <thread.h>
#endif
# if defined (T1_T)
#  include <process.h>
# endif
#endif

#if defined(AMA_OS)
#include "lower.h"
#include "a_msgmgr.h"
#include "capistatemachine.h"
#if !defined(NDEBUG)
#include "debug.h"
#endif
void Register(void *pvoid, _cword ApplId);
AMA_HANDLE AMAInterfaceHandle = AMA_HANDLE_INVALID;
#define CCDS_UNASSIGNED 0
#define CCDS_REMOVED    1
#define CCDS_ACTIVE     2
unsigned int CACADeviceState = CCDS_UNASSIGNED;
unsigned int CACAHandlerBusy;
#endif /* AMA_OS */

#if defined(FRITZX)
# include "manu.h"
#endif

#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
# include "mytimer.h"
# include "d3_data.h"
# include "critical.h"
#endif
#if defined(PPPoEther)
# include "timercb.h"
# include "b2_base.h"
#endif

#include "analog.h"

#if defined(D2L) || defined(D2L_NT)
#include "d2l_d3.h"
#if !defined(D2L_NT)
#include "d3_d2l.h"
#endif
#endif
extern void CAPI_Handler (void);
extern void CAPI_AppHandler(_cmsg *cmsg);

#include "mdebug.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(RTOS)
extern SEMA CA_SemaCAPIApp[1];
static void Handle_App()  {
    _cmsg *map_cmsg;
    for (;;) {
        Md_Flagge(CMd_FlaggeApplHandler, CMd_FlaggeForIdle);
        sema_wait(CA_SemaCAPIApp);
        Md_Flagge(CMd_FlaggeApplHandler, __LINE__);
        sema_wait(SemaSched);
        Md_Flagge(CMd_FlaggeApplHandler, __LINE__);
        if (CA_MAP_GET_CMSG (&map_cmsg) == 1) {
            Md_Flagge(CMd_FlaggeApplHandler, __LINE__);
            CAPI_AppHandler(map_cmsg);
        }
        sema_signal(SemaSched);
    }
}
#endif

#if defined(AMA_OS)
/*---------------------------------------------------------------------------*\
 * AMA General Management
 *   TRUE:  Event wurde bearbeitet
 *   FALSE: nichts getan, es liegt nichts vor
\*---------------------------------------------------------------------------*/
unsigned int GeneralManagement(void)
{
    AMA_GENERAL_MANAGEMENT_ACTION Action;
    AMA_CONTEXT                   Context;
    unsigned int                  Answer = AMA_COMPLETE_ERROR;
    unsigned int                  Result;
    char*                         Version;

    if (AMA_GET_GENERAL_MANAGEMENT(&Action, &Context) != AMA_COMPLETE_OK)
    {
        return FALSE;    /* nichts zu tun */
    }
    switch (Action)
    {
        case avmapi_general_start:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: general start\n");
#endif
            AMAInterfaceHandle = AMA_HANDLE_INVALID;
            CACADeviceState = CCDS_UNASSIGNED;
            Result = CM_Start();
            assert(Result == 0);
            CACA_Init();
            Answer = AMA_COMPLETE_OK;
            break;
        case avmapi_general_init:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: general init\n");
#endif
            /* Der Version-String, den CM_Init() zur¸ckgibt, wird verworfen */
            /* und sp‰ter bei Erscheinen eines AMA-Interfaces mit           */
            /* CA_IndicateVersion() hochgeliefert.                          */
            Version = CM_Init(0, 0);
            Answer = AMA_COMPLETE_OK;
            break;
        case avmapi_general_activate:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: general activate\n");
#endif
            Result = AMA_SELECT_INTERFACE_TYPE(avmapi_handle_typemini_capi);
            assert(Result == (unsigned int)AMA_COMPLETE_OK);
            Result = CM_Activate();
            Answer = AMA_COMPLETE_OK;
            break;
        case avmapi_general_query_exit:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: general query exit\n");
#endif
            /* reine Statusabfrage, in beiden F‰llen keine Aktion ausf¸hren */
            /*--- Answer = (ReadyForExit() ? AMA_COMPLETE_OK : AMA_COMPLETE_ERROR); ---*/
            /*--- ToDo: erster Ansatz: immer erlaubt, sp‰ter verfeinern ---*/
            Answer = AMA_COMPLETE_OK;
            break;
        case avmapi_general_exit:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: general exit\n");
#endif
            CA_IndicateVersion(NULL);
            if (AMAInterfaceHandle != AMA_HANDLE_INVALID)
            {
                if (CACADeviceState == CCDS_ACTIVE)
                {
                    CACA_RemoveDevice(AMAInterfaceHandle); /* ??? nˆtig? */
                }
                /* absichern, falls vor dem Exit kein interface management */
                /* remove gekommen ist                                     */
                AMAInterfaceHandle = AMA_HANDLE_INVALID;
                CACADeviceState = CCDS_UNASSIGNED;
            }
            CACA_Exit();
            Result = CM_Exit();
            assert(Result == 0);
            Answer = AMA_COMPLETE_OK;
            break;
        default:
            Answer = AMA_COMPLETE_ERROR;
            break;
    }
    /* Behandlung einer Aktion immer mit "Complete" abschlieﬂen */
    AMA_GET_GENERAL_MANAGEMENT_Complete(Answer, Context);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * AMA Power Management
 *   TRUE:  Event wurde bearbeitet
 *   FALSE: nichts getan, es liegt nichts vor
\*---------------------------------------------------------------------------*/
unsigned int PowerManagement(void)
{
    AMA_POWER_MANAGEMENT_ACTION Action;
    AMA_CONTEXT                 Context;
    unsigned int                WakeupEnabled;
    unsigned int                WakeupSource;
    unsigned int                ReinitHW;
    unsigned int                Answer = AMA_COMPLETE_ERROR;

    if (AMA_GET_POWER_MANAGEMENT(&Action, &Context, &WakeupEnabled,
                                 &WakeupSource, &ReinitHW)
        != AMA_COMPLETE_OK)
    {
        return FALSE;    /* nichts zu tun */
    }
    switch (Action)
    {
        case avmapi_power_query_down:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: power query down\n");
#endif
            if (ReadyForPowerDown(WakeupEnabled) == FALSE)
            {
                Answer = AMA_COMPLETE_ERROR;
                break;
            }
            /* -- hier kein break / PowerDown durchf¸hren -- */
        case avmapi_power_down:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: power down\n");
#endif
            if (AMAInterfaceHandle != AMA_HANDLE_INVALID)
            {
                if (CACADeviceState == CCDS_ACTIVE)
                {
                    CACA_RemoveDevice(AMAInterfaceHandle);
                }
                CACADeviceState = CCDS_REMOVED;
                /* nur tempor‰res Entfernen f¸r den Standby */
                /* Das Interface ist weiterhin g¸ltig, deshalb darf die */
                /* AMAInterfaceHandle-Variable nicht gelˆscht werden!   */
            }
            PowerDown();
            Answer = AMA_COMPLETE_OK;
            break;
        case avmapi_power_up:
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: power up\n");
#endif
            PowerUp(ReinitHW);
            if (AMAInterfaceHandle != AMA_HANDLE_INVALID)
            {
                CACA_AddDevice(AMAInterfaceHandle);
                CACADeviceState = CCDS_ACTIVE;
            }
            Answer = AMA_COMPLETE_OK;
            break;
        default:
            Answer = AMA_COMPLETE_ERROR;
            break;
    }
    /* Behandlung einer Aktion immer mit "Complete" abschlieﬂen */
    AMA_GET_POWER_MANAGEMENT_Complete(Answer, Context);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 *  Hilfsfunktion f¸r Entfernen eines Interface
\*---------------------------------------------------------------------------*/
void InterfaceManagementRemove(AMA_HANDLE* IFHandle, unsigned int* DevState)
{
    assert(*IFHandle != AMA_HANDLE_INVALID);
    /*--- ToDo: rauswerfen ---*/
    /*--- CA_IndicateVersion(NULL); ---*/
    if (*DevState == CCDS_ACTIVE)
    {
        CACA_RemoveDevice(*IFHandle);
    }
    AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE(*IFHandle);
    *IFHandle = AMA_HANDLE_INVALID;
    *DevState = CCDS_UNASSIGNED;
}

/*---------------------------------------------------------------------------*\
 * AMA Interface Management
 *   TRUE:  Event wurde bearbeitet
 *   FALSE: nichts getan, es liegt nichts vor
\*---------------------------------------------------------------------------*/
unsigned int InterfaceManagement(void)
{
    AMA_INTERFACE_MANAGEMENT_ACTION Action;
    AMA_CONTEXT                     Context;
    AMA_HANDLE_TYPE                 HandleType;
    AMA_HANDLE                      Handle;
    unsigned int                    Answer = AMA_COMPLETE_ERROR;

    if (AMA_GET_INTERFACE_MANAGEMENT(&Action, &Context, &HandleType, &Handle)
        != AMA_COMPLETE_OK)
    {
        return FALSE;    /* nichts zu tun */
    }
    /* Interface-Typ ¸berpr¸fen */
    if (HandleType != avmapi_handle_typemini_capi)
    {
        AMA_GET_INTERFACE_MANAGEMENT_Complete(AMA_COMPLETE_ERROR, Context);
        return TRUE;
    }
    /* Aktion auswerten */
    switch (Action)
    {
        case avmapi_interface_management_add:
            /* "Add" immer annehmen, dadurch wird der Handle g¸ltig, und */
            /* kann man diesen g¸ltigen Handle ggfs. ablehnen.           */
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: interface management add\n");
#endif
            AMA_GET_INTERFACE_MANAGEMENT_Complete(AMA_COMPLETE_OK, Context);
            assert(AMAInterfaceHandle == AMA_HANDLE_INVALID);
            if (CACA_AddDevice(Handle) || AMAInterfaceHandle != AMA_HANDLE_INVALID)
            {
                /* falls Fehler: Interface wieder schlieﬂen */
                AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE(Handle);
                return FALSE;
            }
#if !defined(NDEBUG)
            CA_PRINTF("STACK: AMA event: interface management add / register ok, call BuildVersionString\n");
#endif
            AMAInterfaceHandle = Handle;
            CACADeviceState = CCDS_ACTIVE;
            /*--- ToDo: rauswerfen BuildVersionString(0); ---*/
            /* raus: Completion ist schon erledigt */
            return TRUE;
        case avmapi_interface_management_query_remove:
            assert(AMAInterfaceHandle != AMA_HANDLE_INVALID);
            /*--- ToDo: Answer = (ReadyForRemove() ? AMA_COMPLETE_OK : AMA_COMPLETE_ERROR); ---*/
    Answer = AMA_COMPLETE_OK;
            /* remove sofort durchf¸hren, falls mˆglich */
            if (Answer == AMA_COMPLETE_OK)
            {
                InterfaceManagementRemove(&AMAInterfaceHandle, &CACADeviceState);
            }
            break;
        case avmapi_interface_management_remove:
            assert(AMAInterfaceHandle != AMA_HANDLE_INVALID);
            InterfaceManagementRemove(&AMAInterfaceHandle, &CACADeviceState);
            Answer = AMA_COMPLETE_OK;
            break;
        default:
            Answer = AMA_COMPLETE_ERROR;
            break;
    }
    /* Behandlung einer Aktion immer mit "Complete" abschlieﬂen */
    AMA_GET_INTERFACE_MANAGEMENT_Complete(Answer, Context);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * AMA Application Management
 *   Input: TRUE: es ist ein Interface aktiv
 *   TRUE:  Event wurde bearbeitet
 *   FALSE: nichts getan, es liegt nichts vor
\*---------------------------------------------------------------------------*/
unsigned int ApplManagement(void)
{
    AMA_APPL_MANAGEMENT_ACTION Action;
    AMA_CONTEXT                Context;
    unsigned int*              Data;
    unsigned int               Id;
    unsigned int               Answer = AMA_COMPLETE_ERROR;

    if (AMA_GET_APPL_MANAGEMENT(&Action, &Context, &Data, &Id)
        != AMA_COMPLETE_OK)
    {
        return FALSE;    /* nichts zu tun */
    }

    /* ToDo: rauswerfen */
    /* falls kein Interface verf¸gbar ist, die gelesene Aktion verwerfen */
    /* und raus.                                                         */
    /*--- if (AMAInterfaceHandle == FALSE) ---*/
    /*--- { ---*/
        /*--- AMA_GET_APPL_MANAGEMENT_Complete(AMA_COMPLETE_ERROR, Context); ---*/
        /*--- return TRUE; ---*/
    /*--- } ---*/

    /* Aktion auswerten */
    switch (Action)
    {
        case avmapi_appl_register:
            /* Register durchf¸hren */
            Register(Data, (_cword)Id);
            /* zun‰chst das "Register" als erfolgreich melden, */
            /* damit wird die Registrierung g¸ltig.            */
            AMA_GET_APPL_MANAGEMENT_Complete(AMA_COMPLETE_OK, Context);
            /* anschlieﬂend den VersionString melden */
            /*--- BuildVersionString(0); ---*/
            /* dann raus, weil Completion schon erledigt ist */
            return TRUE;
        case avmapi_appl_release:
            Answer = AMA_COMPLETE_OK;
            break;
        default:
            Answer = AMA_COMPLETE_ERROR;
            break;
    }
    /* Behandlung einer Aktion immer mit "Complete" abschlieﬂen */
    AMA_GET_APPL_MANAGEMENT_Complete(Answer, Context);
    return TRUE;
}
#endif /* AMA_OS */

#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
static unsigned Scheduler_Poll = TRUE;
void Scheduler_InitResetAllRessourcen(void) {
    Scheduler_Poll = TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Scheduler_PollStart(unsigned CalledByIRQ) {
    if (pfCA_SchedulerControl) {
        if (!CalledByIRQ) {
           (*pfCA_SchedulerControl)(TRUE);
        }
    }
    else {
        EnterCritical();
        if (!Scheduler_Poll) {
            Scheduler_Poll = TRUE;
            CM_TimerIrqControl(TRUE);
        }
        LeaveCritical();
    }
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void Scheduler_PollStop(void) {
    if (pfCA_SchedulerControl) {
        (*pfCA_SchedulerControl)(FALSE);
    }
    else {
        EnterCritical();
        if (Scheduler_Poll) {
            Scheduler_Poll = FALSE;
            CM_TimerIrqControl(FALSE);
        }
        LeaveCritical();
    }
}

/*---------------------------------------------------------------------------*\
 * Aufruf aus IRQHandler, wenn Verbindung aufgebaut wird und initiales
 * PH_AKT_IND eingequed ist. Danach liefert D1_GetState() TRUE
\*---------------------------------------------------------------------------*/
void CM_CheckedTriggerTimerIrq(void) {
        Scheduler_PollStart(TRUE);
}
void CM_TriggerTimerIrq(void)
{
    CM_CheckedTriggerTimerIrq();
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int _CM_Schedule (void) {

    BOOL                SomethingDone = FALSE;

#   if !defined(RTOS)
    _cmsg *map_cmsg;
    _cmsg cmsg[1];
#   endif

#   define SOMETHING_DONE   {SomethingDone = TRUE;}

#   if !defined(MOBILE)

#if !defined(D2L) || defined(D2L_NT)
    if (D1_MsgAvail())      { D1_Handler(); SOMETHING_DONE; }
    if (D2_MsgAvail())      { D2_Handler(); SOMETHING_DONE; }
#endif
#if defined(D2L) || defined(D2L_NT)
	d2l_scan_timer( );
#if !defined(D2L_NT) 
    if ( d3_handle_timer( ))
        SOMETHING_DONE;
#endif
#endif/* defined(D2L)  */
#   endif

#if !defined(D2L) || defined(D2L_NT)
    if (D3_MsgAvail())      { D3_Handler(); SOMETHING_DONE; }
#endif    

#if defined(NT_D_CHANNEL)
    if (D3N_TIMER_ENABLED)  { D3N_TimerPoll(); }
#endif/* defined(D2L)  */

#   if (! defined(MOBILE)) && defined(B2M_CompileForK1197) && (B2M_CompileForK1197 != 0)
    /* FÅr den Abnahmetest mÅssen D3-Messages noch vor dem */
    /* D1-Handler verarbeitet werden. */
    if (D2_MsgAvail())      { D2_Handler(); SOMETHING_DONE; }
#   endif

#   if !defined(NO_BCHANNEL)
#   if !defined(MOBILE)
    if (B1_MsgAvail())      { B1_Handler(); SOMETHING_DONE; }
#   endif
#   endif

#   if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    if (B2_MsgAvail())      { B2_Handler(); SOMETHING_DONE; }
    if (B3_MsgAvail())      { B3_Handler(); SOMETHING_DONE; }
#   endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */

    if (CAPI_MsgAvail())    { CAPI_Handler();SOMETHING_DONE; }

#   if !defined(RTOS)
    switch (CA_MAP_GET_CMSG (&map_cmsg))
    {
        case 1:
            *cmsg = *map_cmsg;
             CAPI_AppHandler (cmsg);
            /* kein break */
        case 2:
            SOMETHING_DONE;
    }
#   endif

#   if defined(C_PASSIV) && (!defined(FRITZX) /* || defined(__linux__)*/ ) && !defined(AT_C) && !defined(M3)
    {
        static int EntryLevel = 0;
        if (
            (SomethingDone == FALSE) &&
            (EntryLevel == 0) &&
            (D1_GetState(0x80) == FALSE) &&
#           if defined(PPPoEther)
            (B2_PPPoETimerIsActive() == FALSE) &&
#           endif
#           if defined(AMA_OS)
            (CACAHandlerBusy == FALSE) &&
#           endif
            (TIMER_NotActive() == TRUE)
        ) {

            Scheduler_PollStop();
            /*----- pr¸fen, ob ein Trigger '¸berschrieben' wurde -----*/
            EntryLevel++;
            if (_CM_Schedule()) {
                info (FALSE);
                EntryLevel--;
                /*----- nanu, doch noch was zu tun ?! -----*/
                Scheduler_PollStart(FALSE);
                return TRUE;
            }
            EntryLevel--;
        }
    }
#   endif

    return SomethingDone;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CM_Schedule (void) {

    int Cnt;

#   if defined(RTOS)
    static int          first = 1;
    if (first) {
#       if defined (T1_T)
        Process *p = (Process *)CA_MALLOC (sizeof (Process));
        ProcInit (p, Handle_App, (void*)0x80000800, 0x800, 0);
        ProcRun (p);
        first = 0;
#       else
        Process * pp;
        first = 0;
#if defined(ALADIN4)
        pp = ProcAlloc (Handle_App, 256, 0);
#else
        pp = ProcAlloc (Handle_App, 2048, 0);
#endif
        ProcRun (pp);
#       endif
    }
#   endif

#if defined(AMA_OS)
    /* Vorgabe: die General-, Power- und Interface-AMA-Events m¸ssen    */
    /* in dieser Reihenfolge abgerufen werden. Falls ein Event auftrat, */
    /* Scheduler verlassen und erneut aufrufen lassen.                  */
    if (GeneralManagement())
    {
        return TRUE;
    }
    if (PowerManagement())
    {
        return TRUE;
    }
    if (InterfaceManagement())
    {
        return TRUE;
    }
    if (ApplManagement())
    {
        return TRUE;
    }
    /* Ebene1-CAPI-Maschine triggern */
    CACAHandlerBusy = (AMAInterfaceHandle == AMA_HANDLE_INVALID)
                      ? FALSE
                      : CACA_Handler();
#endif /* AMA_OS */

#   if defined(FRITZX)
    ManuINDHandler();
#   endif

#   if defined(VCOMM) || defined(ATM) || (CONFIG_FBOX_UBIK2 == 3)  || (CONFIG_FBOX_UBIK2 == 4)
    E1_Handler();
#   endif

#   if defined(FAX)
    FAX_Handler();
    FAX_Handler();
    FAX_Handler();
#   endif

#   if defined(PPPoEther)
    B2_PPPoETimerPolling();
#   endif

    for (Cnt = 0; _CM_Schedule() && (Cnt < 50); Cnt++);

#   if ! defined(T1)
    assert (Cnt < 50);
#   endif

#   if defined (AT_C)
    return TRUE;
#   else
    return Cnt != 0;
#   endif
}

