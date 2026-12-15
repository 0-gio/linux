/*---------------------------------------------------------------------------*\

 * $Id: cm.h 1.23 2006/02/16 18:00:43Z strevisany Exp $

 * $Log: cm.h $
 * Revision 1.23  2006/02/16 18:00:43Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.22  2004/09/14 10:00:09Z  NPansch
 * - NP: Integration der AMA-OS-Lib-Ansteuerung f¸r den CAPI-Filter-Treiber
 * Revision 1.21  2004/08/20 09:14:56Z  NPansch
 * - NP: 64-Bit: BaseAdr bleibt wie gehabt
 * Revision 1.20  2004/08/06 10:57:41Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.19  2002/11/14 16:11:29Z  mpommerenke
 * - MaPom: Apassungen f¸r DSL_2AB (BlackFin)
 * Revision 1.18  2001/08/30 15:55:07Z  Strevisany
 * - ST: Anpassung an ARM/Aladin3
 * Revision 1.17  2001/06/07 07:41:10Z  HJOrtmann
 * - HJO/MP: ATM 2 Interfaces
 * Revision 1.16  2001/05/31 11:41:14Z  mplein
 * -MP/NP: 2 Controller f¸r ATM
 * Revision 1.15  2000/12/13 10:22:22Z  Strevisany
 * - ST: keine WakeupControl bei FRITZX
 * Revision 1.14  2000/12/01 10:39:24Z  HJOrtmann
 * - OS/HJO: linux-freundliche Variante
 * Revision 1.13  2000/10/25 10:17:19Z  HJOrtmann
 * Revision 1.12  2000/10/25 09:42:36Z  HJOrtmann
 * Revision 1.11  2000/07/27 12:00:16Z  HJOrtmann
 * - HJO/Diego: Kompatibilit‰t
 * Revision 1.10  2000/07/26 14:23:49Z  HJOrtmann
 * Revision 1.9  2000/07/21 10:04:28Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.8  2000/07/13 13:23:42Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.7  2000/04/04 14:50:01Z  DFriedel
 * - Diego/OStoyke: MS extension __stdcall usw. f¸r __linux__ wegdefiniert
 *                                    CM_GetRevision nicht mehr notwendig
 * Revision 1.6  2000/03/27 10:55:25Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (CM_HandleEvents, CM_GetRevision)
 * Revision 1.5  1999/09/08 10:24:48Z  MPommerenke
 * - MaPom: RTOS korrektur
 * Revision 1.4  1999/09/06 14:27:21Z  MPommerenke
 * - MaPom: defines f¸r C4 in RTOS/C4 ge‰ndert
 * Revision 1.3  1999/06/04 12:56:13Z  HJOrtmann
 * - HJO/MaPom: C4
 * Revision 1.2  1997/10/10 12:49:52  DFriedel
 * - Diego: RÅckgabewert fÅr CM_HandleEvents wg. unified Deklaration
 * Revision 1.1  1996/03/08 16:22:36  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _cm_h
#define _cm_h

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * Startup passiv 
\*---------------------------------------------------------------------------*/
#if defined (C_PASSIV) || defined(__linux__)
extern unsigned	CM_Start (void);
extern char	*CM_Init (unsigned BaseAdr, unsigned IRQ);
/*---------------------------------------------------------------------------*\
 * Startup B1/T1
\*---------------------------------------------------------------------------*/
#elif defined (_transputer)
#include <chan.h>
extern unsigned CM_Start (void);
extern BYTE     *CM_Init (CHAN *Irq, unsigned char *Stack, unsigned Size);
extern void     CM_Switch_Led(unsigned LedON, unsigned Led);
extern char     PATCH_FAXPOLL2[12];
extern unsigned T1T_LedExitCause;
/*---------------------------------------------------------------------------*\
 * Startup Cx
\*---------------------------------------------------------------------------*/
#elif defined (C4) || defined(ARM) || defined(BLKFN)
extern unsigned CM_Start (void);
extern BYTE     *CM_Init (void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#else
#error UNKNOWN OS ENVIRONMENT
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(RTOS)
#include <sema.h>
extern SEMA     SemaSched[1];
#endif

/*---------------------------------------------------------------------------*\
  Aktivieren - ab jetzt IRQs
\*---------------------------------------------------------------------------*/
int CM_Activate (void);

/*---------------------------------------------------------------------------*\
  Stack incl. HW runterfahren, Ressourcen freigeben
\*---------------------------------------------------------------------------*/
int CM_Exit (void);

/*---------------------------------------------------------------------------*\
  CM_Schedule - der Scheduler
\*---------------------------------------------------------------------------*/
int CM_Schedule (void);

/*---------------------------------------------------------------------------*\
  CM_HandleEvent - IRQ-Handler-Aufruf
\*---------------------------------------------------------------------------*/
#if defined (C_PASSIV) && !defined(__linux__)
unsigned __cdecl CM_HandleEvents(void);
#else
unsigned CM_HandleEvents(void);
#endif

/*---------------------------------------------------------------------------*\
  CM_BufSize - aufgerufen im Callback liefert Grˆsse des ApplBuffers
\*---------------------------------------------------------------------------*/
unsigned CM_BufSize (void);

/*---------------------------------------------------------------------------*\
        Steuerung eines Timer-Interrupt durch die OS-Umgebung

        U: Wird erst nach CM_Activate, dann aber aus beliebigen Kontext auch
           ggf. mehrfach aufgerufen.
\*---------------------------------------------------------------------------*/
void CM_TimerIrqControl (unsigned bEnable);

/*---------------------------------------------------------------------------*\
        Ist es ¸berhaupt sinnvoll wakeup zu unterst¸tzen, wird f¸r User-Control
        genutzt. Wakeup macht z.B. keinen Sinn bei D2_ON

        A: CM_WakeupSupportable () == TRUE --> es gibt mind. eine Situtation in der
           CM_PowerControl (x, TRUE, y) == TRUE liefern kann
        U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
unsigned CM_WakeupSupportable (void);

#if !defined(C_PASSIV)
/*---------------------------------------------------------------------------*\
 * Aufwecken des Hosts
\*---------------------------------------------------------------------------*/
void CM_Wakeup(void);
#endif

/*---------------------------------------------------------------------------*\
        PowerManagement Control

        bPowerDown == TRUE: Device soll runtergefahren werden
            bForce == TRUE:     unbedingt, ohne Mˆglichkeit zur Ablehnung
                                in diesem Fall bWakeupControl ohne Bedeutung
            bForce == FALSE:    Ablehnung, wenn nicht mˆglich/sinnvoll
                bWakeupControl == TRUE:         wenn keine IRQs/Aktivit‰ten mehr
                bWakeupControl == FALSE: wenn keine Anwendung im LISTEN o.‰.

        --- nur aktive Karten: ---
            pStackData : Daten des Stacks f¸r sp‰teres Aufwecken
            pStackDataLen : Input:  MaxStackDatalen
                            Output: ActStackDataLen
        --- nur aktive Karten ---


        bPowerDown == FALSE:Aufwecken nach erfolgtem Powerdown
            bForce == TRUE:     HW komplett neu aufsetzen
            bForce == FALSE:    HW ist in altem Zustand
            bWakeupControl == TRUE: Powerup wegen Wakeup (aus der E1)
            bWakeupControll == FALSE: PowerUp wegen Useraktivit‰t (z.B. CAPIMessage)

        --- nur aktive Karten: ---
            pStackData : Daten des Stacks vom fr¸heren PowerDown
            pStackDataLen : StackDatalen
        --- nur aktive Karten: ---

        Returnwert:
            0: Anforderung abgelehnt, sollte nur bei (BPowerDown && !bForce) auftreten
            ansonsten: ok

        U: Wird erst nach CM_Activate () aufgerufen
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV)
unsigned CM_PowerControl (unsigned bPowerDown, unsigned bWakeupEnabled, unsigned bForce);
#else
unsigned CM_PowerControl (unsigned bPowerDown, unsigned bWakeupEnabled, unsigned bForce,
                          void *pStackData, unsigned *pStackDataLen);
#endif

/*---------------------------------------------------------------------------*\
        Power-Management Wakeup Control

        E: CA_WakeupControl (TRUE) -- Remote Wakeup erw¸nscht
           CA_WakeupControl (FALSE) -- Remote Wakeup nicht sinnvoll

        U: darf erst nach CM_Activate () aufgerufen werden
\*---------------------------------------------------------------------------*/
typedef void (*PCA_WakeupControl) (unsigned bEnable);

/*---------------------------------------------------------------------------*\
        Scheduler Control

        CA_SchedulerControl (FALSE) --> Scheduler muﬂ nicht mehr aufgerufen werden bis
        n‰chste CAPI-Message bzw. CM_HandleEvents () auftritt;
        Powerdown jetzt sinnvoll, es laufen keine CAPI Timer mehr

        CA_SchedulerControl (TRUE) --> Scheduler muﬂ weiterhin aufgerufen werden
        Powerdown jetzt nicht erlaubt, es laufen CAPI Aktivit‰ten
\*---------------------------------------------------------------------------*/
typedef void (*PCA_SchedulerControl) (unsigned bEnable);

/*---------------------------------------------------------------------------*\
        Indicate Version

        Innerhalb von CM_Init wird CA_IndicateVersion genau einmal fÅr jeden
        virtuellen CAPI-Controller aufgerufen. Die Aufrufe geschehen in der
        Reihenfolge aufsteigender CAPI-Controllernummern.

        E: pVersion != 0 enhÑlt den Versionsstring
        U: CA_IndicateVersion darf nur innerhalb von CM_Init aufgerufen werden

        CM_Init beendet mit dem Wert 0 (keine Fehler), wenn alle Versionsstrings
        mittels CA_IndicateVersion an die OS-Lib Åbergeben worden sind. Tritt ein
        Fehler auf wird != 0 returniert.
\*---------------------------------------------------------------------------*/
typedef void (*PCA_IndicateVersion) (char *pVersion);

/*---------------------------------------------------------------------------*\
        never change the order of functions, add new functons only to the end
\*---------------------------------------------------------------------------*/
typedef struct _DynamicCAFunctions{
        unsigned                        NoOfFunctions;
        PCA_SchedulerControl            SchedulerControl;
        PCA_WakeupControl               WakeupControl;
        PCA_IndicateVersion             IndicateVersion;
} DynamicCAFunctions, *PDynamicCAFunctions;

/*---------------------------------------------------------------------------*\
        Register dynamic CA_Functions ()
        Wird VOR dem CM_Start aufgerufen
\*---------------------------------------------------------------------------*/
extern PCA_SchedulerControl             pfCA_SchedulerControl;
extern PCA_WakeupControl                pfCA_WakeupControl;
extern PCA_IndicateVersion              pfCA_IndicateVersion;

void CM_RegisterDynamicCAFunctions (PDynamicCAFunctions pFunctions);

#if defined(AMA_OS) || defined(__linux__)
char* BuildVersionString(unsigned BaseAdr);
unsigned int ReadyForPowerDown(unsigned int WakeupEnabled);
void PowerDown(void);
void PowerUp(unsigned int Initialize);
#endif

#ifdef __cplusplus
}
#endif

#endif

