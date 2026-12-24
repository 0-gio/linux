
#ifndef _d3n_timer_h_
#define _d3n_timer_h_

/*---------------------------------------------------------------------------*/
#include "d3n_interface.h"
#include "lower.h"

#if 0
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
|      |Default |         |                   |                    |                   |                  |              |
|Timer |time-out|State of |                   |                    | At the first      | At the second    | Cross        |
|number|value   |call     | Cause for start   | Normal stop        | expiry            | expiry           | reference    |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T301 |Minimum |Call     |ALERTING received. |CONNECT received.   |Clear the call     |Timer is not      |NOTE 2        |
|      |3 min   |Received |                   |                    |                   |restarted.        |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T302 |10-15s  |Overlap  |SETUP ACK sent.    |With sending        |Clear if call      |Timer is not      |Mandatory     |
|      |        |Sending  |Receipt of INFO    |complete            |information        |restarted.        |              |
|      |NOTE 5  |         |restarts T302      |indication, or      |determined to be   |                  |              |
|      |        |         |                   |network alert, or   |definitely         |                  |              |
|      |        |         |                   |connect request     |incomplete: else   |                  |              |
|      |        |         |                   |received            |send CALL PROC.    |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T303 |4 s     |Call     |SETUP sent         |ALERTING, CONNECT,  |Retransmit SETUP;  |Clear network     |Mandatory     |
|      |        |Present  |                   |CALL PROC, or SETUP |restart T303. If   |connection. Enter |              |
|      |NOTE 1  |         |                   |ACK received. REL   |REL COMP has been  |Call Abort state. |              |
|      |        |         |                   |COMPLETE received if|received, clear    |                  |              |
|      |        |         |                   |SETUP sent on point-|the call.          |                  |              |
|      |        |         |                   |point data link.    |                   |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T304 |20 s    |Overlap  |SETUP ACK received.|Send INFO; receive  |Clear the call.    |Timer is not      |Mandatory     |
|      |        |Receiv.  |sending of INFO    |CALL PROC, ALERTING |                   |restarted         |only if §     |
|      |        |         |restarts T304.     |or CONNECT.         |                   |                  |5.2.4 is      |
|      |        |         |                   |                    |                   |                  |implemented.  |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T305 |30 s    |Disconn. |DISCONNECT without |RELEASE or          |Network sends      |Timer is not      |Mandatory     |
|      |        |Indicat. |progress indicator |DISCONNECT received.|RELEASE            |restarted         |              |
|      |        |         |#8 sent            |                    |                   |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T306 |30 s    |Disconn. |DISCONNECT with    |RELEASE or          |Stop the tone+     |Timer is not      |Mandatory     |
|      |        |Indicat. |progress indicator |DISCONNECT          |announcement.      |restarted.        |when in band  |
|      |NOTE 6  |         |#8 sent.           |received.           |Send RELEASE       |                  |ton+announc.  |
|      |        |         |                   |                    |                   |                  |are provided  |
|      |        |         |                   |                    |                   |                  |§5.4, 5.3.4.1 |
|      |        |         |                   |                    |                   |                  |and Rec.      |
|      |        |         |                   |                    |                   |                  |I.300 series  |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T307 | 3 min  |Null     |SUSPEND ACKNOWLEDGE|RESUME received.    |Clear the network  |Timer is not      |Mandatory     |
|      |        |         |sent.              |                    |connection. Release|restarted.        |              |
|      |        |         |                   |                    |call identity.     |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T308 | 4 s    |Release  |RELEASE sent.      |RELEASE COMPLETE or |Retransmit RELEASE |Place B-channel in|Mandatory     |
|      |        |Request. |                   |RELEASE received.   |and restart T308.  |maintenance       |              |
|      | NOTE 1 |         |                   |                    |                   |condition. Release|              |
|      |        |         |                   |                    |                   |call refer. NOTE 9|              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T309 | 90 s   |Any      |Data Link          |Data link           |Clear network      |Timer is not      |Mandatory     |
|      |        |stable   |disconnection.     |reconnected.        |connection. Release|restarted.        |              |
|      |        |state.   |Calls in stable    |                    |B-channel and call |                  |              |
|      |        |         |states are not lost|                    |reference.         |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
|      |Default |         |                   |                    |                   |                  |              |
|Timer |time-out|State of |                   |                    | At the first      | At the second    | Cross        |
|number|value   |call     | Cause for start   | Normal stop        | expiry            | expiry           | reference    | 
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T310 |        |Incoming |CALL PROCEEDING    |ALERT,CONN,PROGRESS |Clear the call in  |Timer is not      |Mandatory     |
|      | 30-40 s|Call     |received.          |or DISC received.If |accordance with    |restarted.        |              |
|      | NOTE 7 |Proceed. |                   |DISC, retain cause  |§ 5.2.5.3.         |                  |              |
|      |        |         |                   |and continue timing |                   |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T312 | T303 + |Call     |SETUP sent or      |Timeout.            |NOTE 4.            |Timer is not      |Mandatory     |
|      | 2 s    |Present, |resent on broadcast|                    |                   |restarted         |              |
|      |        |Call     |data link.         |                    |                   |                  |              |
|      |        |Abort,   |                   |                    |                   |                  |              |
|      |        |etc.     |                   |                    |                   |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T314 | 4 s    |Receiving|Message segment    |Last message        |Discard message    |Timer is not      |Mandatory     |
|      |        |segmented|received.          |segment received.   |                   |restarted.        |see           |
|      |        |message  |                   |                    |                   |                  |Annex K       |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T316 | 2 min  |Restart  |RESTART sent.      |RESTART ACKNOWLEDGE |RESTART may be     |RESTART may be    |Mandatory     |
|      |        |Request. |                   |received.           |retransmitted      |retransmitted     |when §5.5 is  |
|      |        |         |                   |                    |several times.     |several times.    |implemented.  |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T317 | NOTE 3 |Restart  |RESTART received.  |Internal clearing   |Maintenance        |Timer is not      |Mandatory     |
|      |        |         |                   |of call references  |notification       |restarted.        |when §5.5 is  |
|      |        |         |                   |                    |                   |                  |implemented.  |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T320 |30 s    |B-chann. |B-channel access:  |Call Request packet |B-channel access:  |Timer is not      |Optional,     |
|      |        |access:  |CONNECT sent or    |received; or        |disconnect link    |restarted.        |see §6.3.     |
|      |NOTE 8  |Active   |received.          |Incoming Call       |layer and initiate |                  |              |
|      |        |         |                   |packet delivered;   |clearing.          |                  |              |
|      |        |         |                   |or DISC received;   |                   |                  |              |
|      |        |D-chann. |D-channel access:  |or for D-channel    |D-channel access:  |                  |              |
|      |        |access:  |DL-ESTABLISH-CONFIR|access DL-REL-IND   |send               |                  |              |
|      |        |Null     |or                 |received            |DL-RELEASE-REQUEST |                  |              |
|      |        |         |DL-ESTABLISH-INDIC |                    |                   |                  |              |
|      |        |         |received.          |                    |                   |                  |              |
|      |        |         |                   |                    |                   |                  |              |
|      |        |         |Last logical       |                    |                   |                  |              |
|      |        |         |channel cleared.   |                    |                   |                  |              |
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T321 |30 s    |Any Call |D-channel failure. |Response to layer   |Send               |Timer is not      |Mandatory     |
|      |        |state.   |                   |message received.   |DL-ESTABLISH-REQ   |restarted.        |when Annex F  |
|      |        |         |                   |                    |on both D-channels |                  |is implemented|
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
| T322 |4 s     |Any Call |STATUS ENQUIRY     |STATUS, DISCONNECT, |STATUS ENQUIRY may |STATUS ENQ. may   |Mandatory     |
|      |        |State    |sent.              |RELEASE or RELEASE  |be retransmitted   |be retransmitted  |when §5.8.10  |
|      |        |         |                   |COMPLETE received.  |several times      |several times     |is implemented|
+------+--------+---------+-------------------+--------------------+-------------------+------------------+--------------+
NOTE 1: This default value assumes the use of default values at layer 2 (ie., (N200 + 1) times T200). Whether these values 
        should be modified when layer 2 values are modified by an automatic negotiation procedure is for further study.
NOTE 2: The network may already have applied an internal alerting supervision timing function; eg, incorporated within call 
        control. If such a function is known to be operating on the call, then timer T301 is not used.
NOTE 3: The value of this timer is implementation dependent but should be less than the value of T316.
NOTE 4: If in the Call Abort state, the call reference is released. Otherwise, no action is taken on expiry of timer T312.
NOTE 5: The value of timer T302 may vary beyond these limits; eg., as a result of called party number analysis.
NOTE 6: The value of timer T306 may depend on the length of the announcement.
NOTE 7: The value of timer T310 may be different in order to take into account the characteristics of a private network.
NOTE 8: This value may vary by network-user agreement.
NOTE 9: The restart procedures contained in §5.5 may be used on B-channels in the maintenance condition.
#endif /* #if 0 */

/*---------------------------------------------------------------------------*/
struct D3N_CallData_t_;
/*---------------------------------------------------------------------------*/
typedef struct TimerNode_t_
{
    unsigned long           start_time;
    unsigned long           offset;      /* die absolute Timerlänge */
    unsigned long           offset_diff; /* Offset relativ zum vorigen Timer gerechnet */
    CA_RESTARTTIMER         (*callback)(struct TimerNode_t_ *, void*);
    void                    *user_ptr;
    struct TimerNode_t_     *next;
    struct TimerNode_t_     *prev;
} TimerNode_t;

/*---------------------------------------------------------------------------*/
typedef struct D3N_TimerData_t_ {
    D3N_TIMER_t             TimerType; /* um welchen Timer handelt es sich */
    void                    *UserPointer;
    unsigned                TimerIsRunning;
    unsigned                RepeatCount;
    TimerNode_t             TimerNode;
} D3N_TimerData_t;


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_TimerInit(void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerInit_phase2(void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_TimerExit(void);


/*---------------------------------------------------------------------------*\

 Randbedingung: Es dürfen nur Timeroffsets kleiner als unsigned long / 2
 in msec verwendet werden bedingt durch die Wraparound Logik. Das entspricht
 ca 29,8 Tagen bei einer Timerauflösung in Millisekunden.
 Sollte also kein Problem darstellen.

\*---------------------------------------------------------------------------*/



/*---------------------------------------------------------------------------*\
 Start setzt den Timer neu auf, RepeatCount = 1
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart     (struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart_Ex  (D3N_TimerData_t *TimerData, D3N_TIMER_t timer, void *UserPointer);

/*---------------------------------------------------------------------------*\
  Erweiterte Timer Start Funktion mit Angabe des Timeouts (in Sekunden)
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStart_Ex2(D3N_TimerData_t *TimerData, D3N_TIMER_t timer, unsigned Timeout, void *UserPointer);

/*---------------------------------------------------------------------------*\
 StartAgain setzt den Timer neu auf nach Ablauf, RepeatCount wird dabei erhöht
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStartAgain(struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

/*---------------------------------------------------------------------------*\
 Restart setzt den laufenden Timer zurück, so daß er wieder von vorne anfängt zu laufen
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerRestart   (struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

/*---------------------------------------------------------------------------*\
 Stop hält den Timer an, wenn er nicht läuft gibts keinen Fehler
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStop      (struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerStop_Ex   (D3N_TimerData_t *TimerData);

/*---------------------------------------------------------------------------*\
 RepeatCount == 1 ?
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerIsFirstTimeout(struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_IsTimerRunning (struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_IsTimerRunning_Ex(D3N_TimerData_t *TimerData);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_TimerClearFlag (struct D3N_CallData_t_ *Call, D3N_TIMER_t timer);

extern unsigned      D3N_TIMER_ENABLED;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_TimerPoll(void);

/*---------------------------------------------------------------------------*/
#endif /* #ifndef _d3n_timer_h_ */
