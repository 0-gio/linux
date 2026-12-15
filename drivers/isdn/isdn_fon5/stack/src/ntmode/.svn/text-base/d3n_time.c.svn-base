/*---------------------------------------------------------------------------*\
 * $Id: d3n_time.c 1.13 2006/10/16 17:09:50Z strevisany Exp $
 * $Log: d3n_time.c $
 * Revision 1.13  2006/10/16 17:09:50Z  strevisany
 * Revision 1.12  2006/02/16 18:00:40Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.11  2006/01/16 13:21:42Z  strevisany
 * Revision 1.10  2005/07/04 09:45:02Z  strevisany
 * Revision 1.8  2005/05/18 13:32:49Z  strevisany
 * Revision 1.7  2005/04/28 16:53:53Z  strevisany
 * Revision 1.6  2005/03/22 10:52:40Z  broesicke
 * SVN Abgleich
 * Revision 1.5  2005/03/19 17:49:01Z  strevisany
 * Revision 1.4  2005/03/03 10:56:47Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.3  2005/02/10 13:42:23Z  MPlein
 * -MP:Warnings
\*---------------------------------------------------------------------------*/

#include "d3n_debug.h"
#include "d3n_timer.h"
#include "d3n_const.h"
#include "d3n_handler.h"
#include "lower.h"
#include "critical.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_TIMER, a, b)

/*---------------------------------------------------------------------------*/
/* Timer Zeiten in sec. Achtung, Reihenfolge muﬂ exakt enum D3N_TIMER_t_ entsprechen und den Events in d3n_const.h*/
static unsigned D3N_TimerValue[D3N_MAX_TIMER] = {
    180/*T301*/, 
    32/*T302*/, /* SVEN: Mit absicht erhoeht, wegen 30s Netzwerktimer */
    4/*T303*/,
    20/*T304*/,
    30/*T305*/,
    30/*T306*/,
    180/*T307*/,
    4/*T308*/,
    90/*T309*/,
    40/*T310*/,
    6/*T312*/,
    1/*TSupplService, innerhalb der Zeit muﬂ die Antwort vom CAPI gekommen sein*/,
    3/*TCallForwarding*/
};

static TimerNode_t first_node, last_node, *first, *last;

static unsigned long D3N_TIMER_LASTCHECK;
static unsigned long D3N_TIMER_OFFSET;
       unsigned      D3N_TIMER_ENABLED;

#define Timer_Sys_EnterCriticalSection      EnterCritical
#define Timer_Sys_LeaveCriticalSection      LeaveCritical
/* CA.H: unsigned long CA_MSEC (void); */
#define Timer_GetTime                       CA_MSEC
#define OBERSTES_BIT(x)  (1lu << (sizeof(x) * 8lu - 1lu))

/*-------------------------------------------------------------------------------------*\
 * Timer_Sys_StartTimer: Start Timer
\*-------------------------------------------------------------------------------------*/
void Timer_Sys_StartTimer(unsigned long offset)
{         
    unsigned long now = Timer_GetTime();
    
    D3N_TIMER_LASTCHECK = now;
    D3N_TIMER_OFFSET = offset;

    TRC(DL_TRC, ("**** D3N_Timer_Sys_StartTimer: now(%lu) offset(%lu) **** \n", now, offset));
    D3N_TIMER_ENABLED = 1;
}
/*-------------------------------------------------------------------------------------*\
 * Timer_Sys_KillTimer: Stop Timer
\*-------------------------------------------------------------------------------------*/
void Timer_Sys_KillTimer(void)
{
    TRC(DL_TRC, ("**** Timer_Sys_KillTimer **** \n"));
    D3N_TIMER_ENABLED = 0;
}

typedef CA_RESTARTTIMER(*timercallback_t)(TimerNode_t *,void*);

/*-------------------------------------------------------------------------------------*\
 * Timer_Init: initializes Timer module
 * Returns:     error       (0=success)
\*-------------------------------------------------------------------------------------*/
void D3N_TimerInit(void)
{
    TRC(DL_TRC, ("D3N_TimerInit\n") );
    first = &first_node;
    last  = &last_node;
    
    first->prev = first;
    first->next = last;
    last->prev = first;
    last->next = last;
    D3N_TIMER_ENABLED = 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned D3N_TimerInit_phase2(void) {return 0;}
/*-------------------------------------------------------------------------------------*\
 * Timer_DeInit: de-initializes Timer module
 * Returns:     error       (0=success)
\*-------------------------------------------------------------------------------------*/
int D3N_TimerExit(void)
{
    TRC(DL_TRC, ("D3N_TimerExit\n") );

    /* den Timer deaktivieren */
    Timer_Sys_KillTimer();

    /* die Liste leeren */
    first->next = last;
    last->prev  = first;

    return 0;
}    

#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
 * Liste checken; Returnvalue 0 = OK, alles andere = Fehler
\*-------------------------------------------------------------------------------------*/
unsigned D3N_TimerCheck(void)
{
    TimerNode_t *node;
    unsigned count, result;

    result = 0;
    if (first->next == 0) {
        TRC(DL_ERR, ("D3N_TimerCheck: first->next ist NULL\n") );
        result = 1;
    }
    if (first->prev != first) {
        TRC(DL_ERR, ("D3N_TimerCheck: first->prev ist nicht first\n") );
        result = 2;
    }
    if (last->prev == 0) {
        TRC(DL_ERR, ("D3N_TimerCheck: last->prev ist NULL\n") );
        result = 3;
    }
    if (last->next != last) {
        TRC(DL_ERR, ("D3N_TimerCheck: last->next ist nicht last\n") );
        result = 4;
    }
    if (result != 0) return result;
    count = 0;
    node = first->next;
    while (node != last) {
        count++;
        if (node->next == 0) {
            TRC(DL_ERR, ("D3N_TimerCheck: node[%d]->next ist NULL\n", count) );
            result = 5;
        }
        if (node->prev == 0) {
            TRC(DL_ERR, ("D3N_TimerCheck: node[%d]->prev ist NULL\n", count) );
            result = 6;
        }
        if (result != 0) return result;

        if (node->prev->next != node) {
            TRC(DL_ERR, ("D3N_TimerCheck: node[%d]->prev->next ist nicht node\n", count) );
            result = 7;
        }
        if (node->next->prev != node) {
            TRC(DL_ERR, ("D3N_TimerCheck: node[%d]->next->prev ist nicht node\n", count) );
            result = 8;
        }
        if (result != 0) return result;
        node = node->next;
    }
    //TRC(DL_TRC, ("D3N_TimerCheck: OK count(%d)\n", count) );
    return 0;
}
#else /* #if !defined(NDEBUG) */
#define D3N_TimerCheck()
#endif

#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
 * Liste checken; Returnvalue 0 = OK, alles andere = Fehler
\*-------------------------------------------------------------------------------------*/
unsigned D3N_TimerIsUsed(TimerNode_t *CheckNode)
{
    TimerNode_t *node;

    node = first->next;
    while (node != last) {
        if (node == CheckNode) 
            return 1;
        node = node->next;
    }
    return 0;
}
#endif /* #if !defined(NDEBUG) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned long D3N_TimerGetTimeDiff(unsigned long TimeA, unsigned long TimeB)
{
    if (TimeA < TimeB)
        return TimeB - TimeA;
    else
        return (unsigned long)-1 - TimeA + 1 + TimeB;
}

/*-------------------------------------------------------------------------------------*\
 * Timer_Request: requests a single or cyclic timer
 * Parameters:  new_node        pointer to timer structure
 *              offset          timeout in msec
 *              callback        callback function(handle, user_pointer), returns >0 if
 *                              timer should be restarted
 *              user_ptr        pointer which is given back to callback function
 * Returns:     error           (0=success)
 *                              (!0=error)
\*-------------------------------------------------------------------------------------*/
int Timer_Request(TimerNode_t *new_node,
                  unsigned long offset,
		          CA_RESTARTTIMER(*callback)(TimerNode_t *,void*),
                  void *user_ptr)
{
    TimerNode_t *node;
    unsigned long now = Timer_GetTime();
    unsigned long difftime;

    TRC(DL_TRC, ("Timer_Request: NewNode(0x%08lx) Offset(%lu) Callback(0x%08lx) UserPtr(0x%08lx)\n",
                    new_node, offset, callback, user_ptr) );
#if !defined(NDEBUG)
    if (D3N_TimerIsUsed(new_node)) { 
        TRC(DL_ERR, ("Timer_Request: Fehler, einzutragende Timerstruktur ist bereits in der Liste enthalten\n") );
        return 1;
    }
#endif
       
    Timer_Sys_EnterCriticalSection();

    new_node->start_time = now;
    new_node->offset = offset;
    new_node->offset_diff = offset;  /* vorbelegen, wenn kein anderer Timer l‰uft */
    new_node->user_ptr = user_ptr;
    new_node->callback = callback;

    /* die Eintr‰ge werden nach ihrem Ablaufzeitpunkt geordnet in der Liste abgelegt */
    node = first->next;
    if (node != last) {
        /* Differenz des aktuellen timers korrigieren damit die */
        /* Rechengrundlage f¸r die Einordnung in die Liste stimmt */
        
        /* wieviel Zeit ist seit dem letzten Check vergangen */
        difftime = D3N_TimerGetTimeDiff(D3N_TIMER_LASTCHECK, now);
        if (difftime > node->offset_diff) {
            /* Timer h‰tte schon ausgelˆst werden sollen */
            node->offset_diff = 0;
        }
        else {
            node->offset_diff -= difftime;
        }
        /* Zeit des letzten Checks auf jetzt setzen */
        D3N_TIMER_LASTCHECK = now;           
        /* f¸r schnellen Zugriff in der Pollroutine wird der Offset des */
        /* Timers zus‰tzlich in der globalen Variablen gemerkt */
        D3N_TIMER_OFFSET = node->offset_diff;
    }
        
    while (node != last) {
        TRC(DL_TRC, ("vorhandene Timernode: offset(%lu) offset_diff(%lu)\n", node->offset, node->offset_diff) );
        /* liegt unsere Ablaufzeit vor der des gefundenen Knotens ? */
        if (new_node->offset_diff < node->offset_diff) {
            TRC(DL_TRC, ("neuen Timer vor gefundenem einf¸gen\n") );
            /* Zeitoffset des sp‰teren Timer relativ zum aktuellen korrigieren */
            node->offset_diff -= new_node->offset_diff;
            break;
        }                          
        /* Laufzeit des gefundenen Timers von unserer abziehen */
        new_node->offset_diff -= node->offset_diff;
        /* zum n‰chsten Eintrag */ 
        node = node->next;
    }
    TRC(DL_TRC, ("Timer in Liste einf¸gen, offset_diff(%lu)\n", new_node->offset_diff) );
    /* new_node muﬂ vor node in die Liste eingetragen werden */
    new_node->next = node;
    new_node->prev = node->prev;
    node->prev->next = new_node;
    node->prev = new_node;
    
    Timer_Sys_LeaveCriticalSection();

    /* sind wir der erste Eintrag ? */
    if (new_node->prev == first) {
        TRC(DL_TRC, ("Timer ist jetzt der erste in der Liste\n") );
        /* dann gilt unser Timeout */
        Timer_Sys_StartTimer(offset);
    }
    else {
        TRC(DL_TRC, ("neuer Timer ist nicht der erste Eintrag\n") );
    }
    //TRC(DL_TRC, ("Timer_Request: exit\n") );
    return 0;
}


/*-------------------------------------------------------------------------------------*\
 * Timer_Kill: removes a previously set but unexpired timer, needs
 * valid timer handle.
 * Returns: error code (0=success)
 *                     (1=invalid handle)
\*-------------------------------------------------------------------------------------*/
int Timer_Kill(TimerNode_t *kill_node)
{
#if !defined(NDEBUG)
    unsigned long now = Timer_GetTime();
#endif

    assert(kill_node != 0);
    assert(kill_node->prev != 0);
    assert(kill_node->next != 0);
    if (kill_node == 0) return 1;
    TRC(DL_TRC, ("Timer_Kill: KillNode(0x%08lx) offset(%lu) offset_diff(%lu) now(%lu)\n", 
                            kill_node, kill_node->offset, kill_node->offset_diff, now) );

#if !defined(NDEBUG)
    if (!D3N_TimerIsUsed(kill_node)) { 
        TRC(DL_ERR, ("Timer_Kill: Fehler, Timerstruktur ist nicht in der Liste enthalten\n") );
        return 1;
    }
#endif

    Timer_Sys_EnterCriticalSection();
        
    /* gibt es einen nachfolgenden Timer */
    if (kill_node->next != last) {
        /* die Auslˆsezeit relativ zu unserer korrigieren */
        kill_node->next->offset_diff += kill_node->offset_diff;
        TRC(DL_TRC, ("Timer_Kill: Auslˆsezeit des nachfolgenden Timers korrigiert, offset_diff(%lu)\n",
                                                kill_node->next->offset_diff) );
    }

    /* ist der zu killende Timer der erste in der Liste */
    if (kill_node == first->next) {
        TRC(DL_TRC, ("Timer_Kill: erster Timer in der Liste\n") );

        /* sind wir der einzige Timer */
        if (kill_node->next == last) {

            /* Timer abstellen */
            TRC(DL_TRC, ("Timer_Kill: das war der einzige Timer, abstellen\n") );
            Timer_Sys_KillTimer();
        }
        else {
            /* dann verl‰ngert sich die globale Auslˆsezeit auf die des n‰chsten Timers */
            D3N_TIMER_OFFSET = kill_node->next->offset_diff;
        }
    }
    /* kill_node aus der Liste entfernen */
    kill_node->next->prev = kill_node->prev;
    kill_node->prev->next = kill_node->next;

    Timer_Sys_LeaveCriticalSection();

    /* um Fehlern vorzubeugen die alte Verlinkung lˆschen */
    kill_node->prev = 0;
    kill_node->next = 0;

    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * Timer_Change: changes timer values
 * Parameters:  handle:         handle of timer to be changed
 *              timeout:        new timeout, for non-cyclic timers the timeout is
 *                              measured from time of change (not time of initial creation)
 * Returns:     error           (0=success)
\*-------------------------------------------------------------------------------------*/
int Timer_Change(TimerNode_t *change_node,
                 unsigned long offset)
{
    int Result;
    TRC(DL_TRC, ("Timer_Change: ChangeNode(0x%08lx) Offset(%lu)\n", change_node, offset) );
    if (change_node == 0) return 1;

    Result = Timer_Kill(change_node);
    if (Result != 0)
        return Result;

    return Timer_Request(change_node,
                         offset,
                         change_node->callback,
                         change_node->user_ptr);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_TimerPoll(void)
{                       
    unsigned long now = Timer_GetTime();
    unsigned long difftime;
    TimerNode_t *node;
#if !defined(NDEBUG)
    unsigned result; 
#endif   
    
    difftime = D3N_TimerGetTimeDiff(D3N_TIMER_LASTCHECK, now);
    if (difftime < D3N_TIMER_OFFSET)
        return;

    /* Zeit ist um */        
    TRC(DL_TRC, ("D3N_TimerPoll: now(%lu) difftime(%lu) D3N_TIMER_OFFSET(%lu)\n", 
                                 now, difftime, D3N_TIMER_OFFSET)); 

#if !defined(NDEBUG)
    if ( (result = D3N_TimerCheck()) != 0) {
        TRC(DL_TRC, ("D3N_TimerPoll: D3N_TimerCheck fehlgeschlagen(%u)\n", result) );
        assert(result == 0);
        return;
    }
#endif   

    Timer_Sys_EnterCriticalSection();

    node = first->next;
    assert(first->next != 0);
    if (node == last) {

        /* Liste ist leer, Fehler */
        Timer_Sys_LeaveCriticalSection();
        return;
    }
    
    while (node != last) {
                                       
        /* muﬂ der aktuelle Timer schon ausgelˆst werden ? Sonst raus */
        if (D3N_TimerGetTimeDiff(D3N_TIMER_LASTCHECK, now) < node->offset_diff) break;

        if (node->next != last) {
            /* n‰chsten Timer korrigieren */
            TRC(DL_TRC, ("D3N_TimerPoll: n‰chsten Timer korrigieren von(%u) nach (%u)\n", 
                                            node->next->offset_diff, node->next->offset_diff + node->offset_diff) );
            node->next->offset_diff += node->offset_diff;
        }            
        
        /* Timer aus der Liste entfernen */
        /* prinzipbedingt muﬂ es immer der erste Eintrag sein der entfernt wird */
        first->next = node->next;
        node->next->prev = first;

        node->prev = 0;
        node->next = 0;

        TRC(DL_TRC, ("calling back user\n") );
        (*node->callback)(node, node->user_ptr);

        node = first->next;
    }

    /* wenn keine Timer mehr vorhanden sind dann abschalten */
    if (node == last) {
        Timer_Sys_KillTimer();
        Timer_Sys_LeaveCriticalSection();
        D3N_TimerCheck();
        return;
    }

    /* Pollwerte setzen */
    D3N_TIMER_OFFSET = node->offset_diff;
    D3N_TIMER_LASTCHECK = now;

    Timer_Sys_LeaveCriticalSection();
    D3N_TimerCheck();
}

/*##########################################################################*\
#########################                         ############################
#########################        D3N Timer        ############################
#########################                         ############################
\*##########################################################################*/
CA_RESTARTTIMER D3N_TimerCallback(TimerNode_t *TimerNode __attribute__((unused)), D3N_TimerData_t *TimerData)
{
    D3N_EventData_t EventData;

    assert(TimerNode != 0);
    assert(TimerData != 0);
    TRC(DL_TRC, ("D3N_TimerCallback: TimerNode(0x%p) Timer(%s) RepeatCount(%d)\n", 
                        TimerNode, Name_D3N_TIMER_t_(TimerData->TimerType), TimerData->RepeatCount) );
    TimerData->TimerIsRunning = 0;

    EventData.event = EVENTCLASS_TIMER + TimerData->TimerType;
    EventData.params.timer.Timer = TimerData;
    D3N_Handler(&EventData);
    D3N_TimerCheck();
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart  (D3N_CallData_t *Call, D3N_TIMER_t timer)
{
    unsigned Result;
    assert(Call != 0);
    assert(timer < D3N_MAX_TIMER);
    assert(Call->Timer[timer].TimerIsRunning == 0);

    TRC(DL_INFO, ("D3N_TimerStart: Call(%u)(0x%02x, %d) Timer(%s, %d)\n", Call->CallHandle, Call->cr, Call->d2handle, 
                                        Name_D3N_TIMER_t_(timer), D3N_TimerValue[timer]) );
    if (Call == NULL) {
        TRC(DL_TRC, ("D3N_TimerStart: Call ist NULL\n") ); 
        D3N_TimerCheck();
        return 1;
    }
    Call->Timer[timer].TimerType = timer;
    Call->Timer[timer].RepeatCount = 1;
    Call->Timer[timer].UserPointer = Call;

    D3N_TimerCheck();
    Result = Timer_Request(&Call->Timer[timer].TimerNode,
                  D3N_TimerValue[timer] * MSEC_PER_SEC,
		          (timercallback_t)D3N_TimerCallback, //CA_RESTARTTIMER(*callback)(TimerNode_t *,void*),
                  &Call->Timer[timer]);
    D3N_TimerCheck();
    if (Result == 0)
        Call->Timer[timer].TimerIsRunning = 1;
    return Result;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart_Ex(D3N_TimerData_t *TimerData, D3N_TIMER_t timer, void *UserPointer)
{
    unsigned Result;
    
    assert(!TimerData->TimerIsRunning);
    assert( (UserPointer != NULL) || (timer == T307) );
    TRC(DL_INFO, ("D3N_TimerStart_Ex: Timer(%s, %d) UserPointer(0x%p)\n", Name_D3N_TIMER_t_(timer), 
                                                    D3N_TimerValue[timer], UserPointer) );
    if ((UserPointer == NULL) && (timer != T307)) {
        TRC(DL_TRC, ("D3N_TimerStart_Ex: UserPointer ist NULL\n") ); 
        D3N_TimerCheck();
        return 1;
    }
    TimerData->TimerType = timer;
    TimerData->RepeatCount = 1;
    TimerData->UserPointer = UserPointer;

    D3N_TimerCheck();
    Result = Timer_Request(&TimerData->TimerNode,
                  D3N_TimerValue[timer] * MSEC_PER_SEC,
		          (timercallback_t)D3N_TimerCallback, //CA_RESTARTTIMER(*callback)(TimerNode_t *,void*),
                  TimerData);
    D3N_TimerCheck();
    if (Result == 0)
        TimerData->TimerIsRunning = 1;
    return Result;
}
/*---------------------------------------------------------------------------*\
  Timeout in Sekunden
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart_Ex2(D3N_TimerData_t *TimerData, D3N_TIMER_t timer, unsigned Timeout, void *UserPointer)
{
    unsigned Result;
    
    assert(!TimerData->TimerIsRunning);
    assert( (UserPointer != NULL) || (timer == T307) );
    TRC(DL_INFO, ("D3N_TimerStart_Ex2: Timer(%s) Timeout(%u) UserPointer(0x%p)\n", Name_D3N_TIMER_t_(timer), 
                                                    Timeout, UserPointer) );
    if ((UserPointer == NULL) && (timer != T307)) {
        TRC(DL_TRC, ("D3N_TimerStart_Ex2: UserPointer ist NULL\n") ); 
        D3N_TimerCheck();
        return 1;
    }
    TimerData->TimerType = timer;
    TimerData->RepeatCount = 1;
    TimerData->UserPointer = UserPointer;

    D3N_TimerCheck();
    Result = Timer_Request(&TimerData->TimerNode,
                  Timeout * MSEC_PER_SEC,
		          (timercallback_t)D3N_TimerCallback, //CA_RESTARTTIMER(*callback)(TimerNode_t *,void*),
                  TimerData);
    D3N_TimerCheck();
    if (Result == 0)
        TimerData->TimerIsRunning = 1;
    return Result;
}
/*---------------------------------------------------------------------------*\
 Bei StartAgain ist der Timer bereits abgelaufen und muﬂ neu aufgesetzt werden
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStartAgain  (D3N_CallData_t *Call, D3N_TIMER_t timer)
{               
    unsigned Result;
    
    assert(Call != 0);
    assert(timer < D3N_MAX_TIMER);
    assert(Call->Timer[timer].TimerIsRunning == 0);

    Call->Timer[timer].TimerType = timer;
    Call->Timer[timer].RepeatCount++;
    Call->Timer[timer].UserPointer = Call;
    TRC(DL_INFO, ("D3N_TimerStartAgain: Call(%u)(0x%02x, %d) Timer(%s, %d) RepeatCount(%d)\n", Call->CallHandle, Call->cr, Call->d2handle, 
                                    Name_D3N_TIMER_t_(timer), D3N_TimerValue[timer], Call->Timer[timer].RepeatCount) );
    D3N_TimerCheck();
    Result = Timer_Request(&Call->Timer[timer].TimerNode,
                  D3N_TimerValue[timer] * MSEC_PER_SEC,
		          (timercallback_t)D3N_TimerCallback, //CA_RESTARTTIMER(*callback)(TimerNode_t *,void*),
                  &Call->Timer[timer]);
    D3N_TimerCheck();
    if (Result == 0)
        Call->Timer[timer].TimerIsRunning = 1;
    return 0;
}
/*---------------------------------------------------------------------------*\
 Restart setzt den laufenden Timer zur¸ck, so daﬂ er wieder von vorne anf‰ngt zu laufen
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerRestart(D3N_CallData_t *Call, D3N_TIMER_t timer)
{          
    unsigned Result;
    
    assert(Call != 0);
    assert(timer < D3N_MAX_TIMER);

    assert(Call->Timer[timer].TimerType == timer);
    assert(Call->Timer[timer].RepeatCount != 0);

    TRC(DL_INFO, ("D3N_TimerRestart: Call(%u)(0x%02x, %d) Timer(%s, %d)\n", Call->CallHandle, Call->cr, Call->d2handle, 
                                    Name_D3N_TIMER_t_(timer), D3N_TimerValue[timer]) );
    D3N_TimerCheck();
    Call->Timer[timer].RepeatCount = 1;

    Result = Timer_Change(&Call->Timer[timer].TimerNode, D3N_TimerValue[timer] * MSEC_PER_SEC);
    D3N_TimerCheck();
    return Result;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStop   (D3N_CallData_t *Call, D3N_TIMER_t timer)
{
    unsigned u;

    assert(Call != 0);
    assert( (timer < D3N_MAX_TIMER) || (timer == AnyTimer) );

    if (Call->GlobalCall == 0) {    
        TRC(DL_INFO, ("D3N_TimerStop:  Call(%u)(0x%02x, %d) Timer(%s, %d)\n", Call->CallHandle, Call->cr, Call->d2handle, 
                                        Name_D3N_TIMER_t_(timer), D3N_TimerValue[timer]) );
    }
    else {
        TRC(DL_INFO, ("D3N_TimerStop:  ICall(%u)(0x%02x, %d) Timer(%s, %d)\n", Call->GlobalCall->CallHandle, Call->cr, 
                                        Call->d2handle, Name_D3N_TIMER_t_(timer), D3N_TimerValue[timer]) );
    }
    if (timer == AnyTimer) {
        /* alle Timer beenden */
        for (u = 0; u < D3N_MAX_TIMER; u++)
            if (Call->Timer[u].TimerIsRunning)
                D3N_TimerStop(Call, (D3N_TIMER_t)u);
        return 0;
    }
    if (!Call->Timer[timer].TimerIsRunning)
        return 0;

    D3N_TimerCheck();
    Timer_Kill(&Call->Timer[timer].TimerNode);
    Call->Timer[timer].TimerIsRunning = 0;
    D3N_TimerCheck();
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStop_Ex(D3N_TimerData_t *TimerData)
{
    assert(TimerData != 0);
    TRC(DL_INFO, ("D3N_TimerStop_Ex: Timer(%s, %d)\n", Name_D3N_TIMER_t_(TimerData->TimerType), 
                                                        D3N_TimerValue[TimerData->TimerType]) );
    if (!TimerData->TimerIsRunning)
        return 0;

    D3N_TimerCheck();
    Timer_Kill(&TimerData->TimerNode);
    TimerData->TimerIsRunning = 0;
    D3N_TimerCheck();
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerIsFirstTimeout(D3N_CallData_t *Call, D3N_TIMER_t timer)
{
    assert(Call != 0);
    assert(timer < D3N_MAX_TIMER);
    TRC(DL_TRC, ("D3N_TimerIsFirstTimeout: %s\n", Call->Timer[timer].RepeatCount == 1 ? "true":"false") ); 
    return (Call->Timer[timer].RepeatCount == 1);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_IsTimerRunning(D3N_CallData_t *Call, D3N_TIMER_t timer)
{
    assert(Call != 0);
    assert(timer < D3N_MAX_TIMER);
    TRC(DL_TRC, ("D3N_IsTimerRunning: %s\n", Call->Timer[timer].TimerIsRunning ? "true":"false") ); 
    return (Call->Timer[timer].TimerIsRunning);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_IsTimerRunning_Ex(D3N_TimerData_t *TimerData)
{
    assert(TimerData != 0);
    TRC(DL_TRC, ("D3N_IsTimerRunning_Ex: %s\n", TimerData->TimerIsRunning ? "true":"false") ); 
    return (TimerData->TimerIsRunning);
}

/*---------------------------------------------------------------------------*\
  Funktion ist im State Diagramm ETS 300 102-2 Figure 32  enthalten
  Keine Ahnung was da geflagt sein soll, ffs.
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerClearFlag (struct D3N_CallData_t_ *Call __attribute__((unused)), D3N_TIMER_t timer __attribute__((unused)))
{
    return 0;
}

#endif /* #if !defined(KILL_NT_MODE) */
