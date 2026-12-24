/*---------------------------------------------------------------------------*\
 * Modul : powermgt.h created at Mon 18-Aug-1997 11:08:23 by Diego
 *
 * $Id: powermgt.h 1.1 1997/12/18 09:02:00Z HJOrtmann Rel $
 *
 * $Log: powermgt.h $
 * Revision 1.1  1997/12/18 09:02:00Z  HJOrtmann
 * Initial Revision
 *
 * Funktionen fÅr die UnterstÅtzung von Power-Managment/Idle-Erkennung
\*---------------------------------------------------------------------------*/
#ifndef _powermgt_h_
#define _powermgt_h_
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif
/*---------------------------------------------------------------------------*\
    UnterstÅtzung von Suspend/Resume

    E: -
    A: IsPowerSuspendPossible () <--> PowerMgt_Suspend kann
       erfolgreich aufgerufen werden
\*---------------------------------------------------------------------------*/
unsigned PowerMgt_IsSuspendPossible (void);

/*---------------------------------------------------------------------------*\
    UnterstÅtzung von Suspend/Resume

    E: PowerMgt_IsSuspendPossible ()
    A: PowerMgt_Suspend () == 0
        Zustand des Stacks und der Hardware ist im Hauptspeicher gesichert,
        die Hardware ist deaktiviert --> Strom kann ausgeschaltet werden
       sonst
        Fehler, wobei sich der Zustand des Stacks/Hardware nicht verÑndert
        hat
\*---------------------------------------------------------------------------*/
unsigned PowerMgt_Suspend (void);

/*---------------------------------------------------------------------------*\
    UnterstÅtzung von Suspend/Resume

    E: PowerMgt_Suspend ()
    A: PowerMgt_Resume () == 0
        Zustand des Stacks und der Hardware ist in den Zustand vor dem
        PowerMgt_Suspend zurÅckversetzt worden
       sonst
        Fehler (fatal)
\*---------------------------------------------------------------------------*/
unsigned PowerMgt_Resume (void);

/*---------------------------------------------------------------------------*\
    UnterstÅtzung einer selbsttÑtigen Idle-Erkennung

    E: pIdleStateEntered != 0 --> SetIdleDetection
       pIdleStateEntered == 0 --> ResetIdleDetection

    A: pIdleStateEntered != 0:
        PowerMgt_EnableIdleDetection () == 0
            Der Stack minimiert die erzeugten Hardware-Irqs und erkennt, wenn
            der Stack in den Ruhezustand (Idle) versetzt werden kann, d.h.
            es werden Åberhaupt keine Irqs benîtigt
        sonst
            Funktion kann nicht bereitgestellt werden

       pIdleStateEntered == 0:
        selbsttÑtigen Idle-Erkennung deaktiviert

    Wenn der Stack den kompletten Ruhezustand erkannt hat, wird die Funktion
    (*pEnterIdleState) () aufgerufen. Innerhalb dieser Funktion kann
    PowerMgt_Suspend aufgerufen werden. Es liegt dann in der Verantwortung
    des aufgerufenen bei Applikationsrequests den Stack Åber PowerMgr_Resume
    wieder zu aktivieren.
\*---------------------------------------------------------------------------*/
unsigned PowerMgt_EnableIdleDetection (void (*pEnterIdleState) (void));

/*---------------------------------------------------------------------------*\
    UnterstÅtzung einer selbsttÑtigen Idle-Erkennung

    E: Eine Applikation hat eine Message in die CAPI-Applikations-Queue
       eingefÅgt.
    A: der Timer-Irq ist aktiviert, um den Scheduler anstossen zu kînnen

    Die Funktion wird benutzt, um bei einer selbsttÑtigen Idle-Erkennung die
    eventuell die Timer-Irqs abgeschaltet hat, diese wieder zu aktivieren, um
    den Scheduler anzustossen.
\*---------------------------------------------------------------------------*/
unsigned PowerMgt_ReqScheduler (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
