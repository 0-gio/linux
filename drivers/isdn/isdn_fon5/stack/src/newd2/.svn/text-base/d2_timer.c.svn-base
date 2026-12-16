/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_timer.c 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Id: d2_timer.c 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Log: d2_timer.c $
    Revision 1.6  2006/10/16 11:25:22Z  broesicke
    Revision 1.5  2005/07/19 11:27:29Z  strevisany
    Revision 1.4  2005/06/29 08:38:43Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:34Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/04/19 07:48:10Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.1  2005/03/17 09:49:24Z  broesicke
    Initial revision
    Revision 1.4  2005/03/16 06:49:55Z  broesicke
    debug 
    Revision 1.3  2005/03/10 17:06:23Z  strevisany
    Revision 1.2  2005/02/10 10:11:55Z  MPlein
    Neu von Bernd/Nils
    Revision 1.10  2004/12/22 07:47:44Z  broesicke
    LAPB
    Revision 1.9  2004/12/10 11:45:37Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.8  2004/11/18 14:14:12Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.7  2004/11/18 07:15:04Z  broesicke
    Revision 1.6  2004/10/29 09:26:28Z  broesicke
    network side, TEI verify
    Revision 1.5  2004/10/21 09:55:14Z  broesicke
    Revision 1.4  2004/07/23 08:57:04Z  broesicke
    Revision 1.3  2004/06/07 11:32:50Z  broesicke
    Revision 1.2  2004/05/28 12:30:50Z  broesicke
    Revision 1.1  2004/05/24 08:36:00Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * timer functionallity for D2L
 * every D2 instance has a d2_timer struct containing status, time of expiry and timer id
 * each of these instance is to be scaned in order to detect expiry  by d2_scan_timer(void)
\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l_d3.h"
#include "d2l.h"
#include "frmcodec.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2_error.h"
#include "d2_timer.h"

#include "d2_debug.h"

#if ISIMPL( TIMER )

s_d2_timer_prop timers[] = 
{
    { T200_ID, "T200", T200, E_T200 },
#if !defined(LAPB)
    { T202_ID, "T202", T202, E_T202 },
#endif
    { T203_ID, "T203", T203, E_T203 },
#if defined(D2L_NT) && !defined(LAPB)    
    { T201_ID, "T201", T201, E_T201 },
#if defined(D1_CLOSE_ON_INACTIVITY)
    { T_D1_CLOSE_ID, "T_D1_CLOSE", 0, E_T_D1_CLOSE },
#endif
#endif    
    { T_INVALID_ID, "INVALID", 0, ( unsigned long ) E_INVALID }
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static s_d2_timer_prop *get_timer_id_struct( e_timer_id timer_id )
{
    int i = 0;
    while ( timers[i].timer_id != T_INVALID_ID )
    {
        if ( timers[i].timer_id == timer_id ) 
            return &timers[i]; 
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void timer_id_set_timeout( e_timer_id timer_id, DWORD timeout )
{
    s_d2_timer_prop *p_timer_id_struct; 
    p_timer_id_struct = get_timer_id_struct( timer_id );
    ASSERT( p_timer_id_struct != NULL );
    p_timer_id_struct->timeout = timeout;
    return ;
}
/*-------------------------------------------------------------------------------------*\
 * timer start clean implicitly running timer with other id
\*-------------------------------------------------------------------------------------*/
e_timer_state timer_start( s_d2_timer *p_timer, e_timer_id timer_id )
{
    unsigned long now;
    ASSERT( p_timer != NULL );
#if !defined(NDEBUG)    
    if ( ! ( timer_id == T200_ID || timer_id == T203_ID 
#if defined(D2L_NT)    
    || timer_id == T201_ID 
#if defined(D1_CLOSE_ON_INACTIVITY)
    || timer_id == T_D1_CLOSE_ID 
#endif
#endif    
#if !defined(LAPB)    
    || timer_id == T202_ID 
#endif    
))
    {
        STOP( "invalid Timer-ID" );
    }
#endif

#if !defined(NDEBUG)
    if ( p_timer->state == TIMER_IS_RUNNING )
    {
        DBG( DID_INF, ( "%s stoped by %s", 
            timers[p_timer->timer_id].p_name, timers[timer_id].p_name ));
    }
#endif
    if ( timers[timer_id].timeout == 0 )
    {
        DBG( DID_WAR, ( "%s timeout not set -> ignored", timers[timer_id].p_name ));
        return  p_timer->state;
    }
    now = CA_MSEC( );
    EnterCritical( );
    p_timer->timer_id = timer_id;
    p_timer->state = TIMER_IS_RUNNING;
    p_timer->exp_ms = now + timers[timer_id].timeout;
    if ( now > p_timer->exp_ms )
        p_timer->start_time = now;
    else 
        p_timer->start_time = 0;
    LeaveCritical( );

    DBG( DID_INF, ("%s started [%d]", timers[timer_id].p_name, timers[timer_id].timeout));

    return p_timer->state;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
e_timer_state timer_stop( s_d2_timer *p_timer, e_timer_id timer_id  __attribute__((unused)))
{
    ASSERT( p_timer != NULL );

#if !defined(NDEBUG) && 0
    if ( p_timer->timer_id != T_INVALID_ID ) 
        if ( p_timer->timer_id != timer_id ) 
            DBG( DID_WAR, ( "Wrong timer_stop: %s != %s", timers[p_timer->timer_id].p_name, timers[timer_id].p_name ));
#endif
    EnterCritical( );
    p_timer->state = TIMER_IDLE;
    p_timer->exp_ms = 0;
    p_timer->start_time = 0;
    p_timer->timer_id = T_INVALID_ID;
    LeaveCritical( );

    DBG( DID_TRC, ("%s stoped", timers[timer_id].p_name ));

    return p_timer->state;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL timer_is_running( s_d2_timer *p_timer, e_timer_id timer_id )
{
    ASSERT( p_timer != NULL );

    if ( p_timer->state == TIMER_IS_RUNNING ) 
    {
        if ( p_timer->timer_id == timer_id ) 
        {
            return TRUE;
        }
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned long timer_get_event( s_d2_timer *p_timer )
{
    unsigned long evt = ( unsigned long ) E_INVALID, now;

    /* ASSERT( p_timer != NULL ); */
    if ( p_timer == NULL ) 
    {    
        DBG( DID_ERR, ( "[D2L] timer_get_event: %d\n", p_timer->timer_id ));
        return E_INVALID;
    }

    if ( p_timer->timer_id >= T_INVALID_ID ) /* wenn inaktiv -> hier T_INVALID_ID -> nichts tun */ 
        return E_INVALID;

    if ( p_timer->state == TIMER_IS_RUNNING )
    {
        now = CA_MSEC( );
        if ( p_timer->start_time )
        {  /* exp_ms after clock overflow expected */ 
            if ( p_timer->start_time > now )
                p_timer->start_time = 0;   /* hier auch gleich noch prüfen auf timeout */ 
            else 
                return ( unsigned long ) E_INVALID;  /* noch kein overflow */ 
        }
        if ( p_timer->exp_ms < now ) 
        {
            DBG( DID_TRC, ("%s expired", timers[p_timer->timer_id].p_name )); 
            evt = timers[p_timer->timer_id].event; 
            timer_stop( p_timer, p_timer->timer_id );
            return evt;
        }
    }
    return ( unsigned long ) E_INVALID;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void timer_init( s_d2_timer *p_timer )
{
    DBG( DID_TRC, ("timer init ... "));

    p_timer->state = TIMER_IDLE;
    p_timer->exp_ms = 0;
    p_timer->start_time = 0;
    p_timer->timer_id = T_INVALID_ID;
}
#endif
