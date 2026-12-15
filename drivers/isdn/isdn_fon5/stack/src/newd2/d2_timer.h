/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_timer.h 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Id: d2_timer.h 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Log: d2_timer.h $
    Revision 1.6  2006/10/16 11:25:22Z  broesicke
    Revision 1.5  2005/07/19 11:27:29Z  strevisany
    Revision 1.4  2005/06/29 08:38:44Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:34Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/04/19 07:48:10Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.1  2005/03/17 09:50:32Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:11:56Z  MPlein
    Neu von Bernd/Nils
    Revision 1.4  2004/12/22 07:47:40Z  broesicke
    LAPB
    Revision 1.3  2004/11/18 14:14:08Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.2  2004/10/29 09:26:24Z  broesicke
    network side, TEI verify
    Revision 1.1  2004/05/24 08:35:26Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D2_TIMER_H
#define D2_TIMER_H

#ifdef __cplusplus
extern "C" {
#endif

#if ISIMPL( TIMER )

#include "lower.h"  /* \stack\src\utils\lower.h -> unsigned long CA_MSEC (void);*/

#if defined(D2L_NT)    
#define T_D1_CLOSE_D2_DOWN  1000   /* Abbau von D1 nach Abbau der letzten D2-Verb.  */ 
#define T_D1_CLOSE_D2_UP   10000   /* Abbau von D1 nach TEI_ASSIGN und nicht erfolgtem SABME/UA */ 
#endif

typedef enum 
{
    TIMER_IDLE = 1,
    TIMER_IS_RUNNING,
    TIMER_EXPIRED
} e_timer_state;

typedef enum 
{
    T200_ID=0,  /* do not change -> used as index */
#if !defined(LAPB)    
    T202_ID,
#endif
    T203_ID,
#if defined(D2L_NT)    
    T201_ID,
#if defined(D1_CLOSE_ON_INACTIVITY)
    T_D1_CLOSE_ID,
#endif
#endif    

    T_INVALID_ID
} e_timer_id;


typedef struct 
{
    e_timer_id timer_id;
    char *p_name;
    unsigned long timeout;
    unsigned long event;
} s_d2_timer_prop;

typedef struct _d2_timer
{
    e_timer_id timer_id;
    e_timer_state state;
    unsigned long exp_ms;
    unsigned long start_time; 
} s_d2_timer;

void timer_id_set_timeout( e_timer_id timer_id, DWORD timeout );
e_timer_state timer_start( s_d2_timer *p_timer, e_timer_id timer_id );
e_timer_state timer_stop( s_d2_timer *p_timer, e_timer_id timer_id );
BOOL timer_is_running( s_d2_timer *p_timer, e_timer_id timer_id );
void timer_init( s_d2_timer *p_timer );
unsigned long timer_get_event( s_d2_timer *p_timer );

#endif 


#ifdef __cplusplus
}
#endif
#endif /*--- D2_TIMER_H ---*/

