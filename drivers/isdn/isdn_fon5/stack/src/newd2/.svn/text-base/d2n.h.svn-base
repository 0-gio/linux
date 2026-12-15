/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2n.h 1.7 2006/06/02 08:12:17Z strevisany Exp $

    $Id: d2n.h 1.7 2006/06/02 08:12:17Z strevisany Exp $

    $Log: d2n.h $
    Revision 1.7  2006/06/02 08:12:17Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.6  2006/02/20 15:46:50Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.5  2006/02/16 18:00:33Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.4  2005/10/20 12:18:11Z  strevisany
    Revision 1.3  2005/06/29 08:38:46Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:33Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:35Z  broesicke
    Initial revision
    Revision 1.4  2005/03/16 06:52:53Z  broesicke
    tei check
    Revision 1.3  2005/03/10 17:06:22Z  strevisany
    Revision 1.2  2005/02/10 10:11:53Z  MPlein
    Neu von Bernd/Nils
    Revision 1.14  2005/01/24 08:56:52Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.13  2004/12/22 07:47:39Z  broesicke
    LAPB
    Revision 1.12  2004/12/10 11:45:33Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.11  2004/11/18 14:14:00Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.10  2004/11/18 07:15:00Z  broesicke
    Revision 1.9  2004/10/29 09:26:23Z  broesicke
    network side, TEI verify
    Revision 1.8  2004/10/21 09:55:13Z  broesicke
    Revision 1.7  2004/10/01 11:36:24Z  broesicke
    Revision 1.6  2004/06/17 08:29:37Z  broesicke
    Revision 1.5  2004/06/03 10:49:45Z  broesicke
    angepasst an struct _kanal_transfer *
    Revision 1.4  2004/06/02 07:44:31Z  broesicke
    Revision 1.3  2004/06/01 11:49:31Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.2  2004/05/28 12:30:49Z  broesicke
    Revision 1.1  2004/05/24 08:35:24Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D2N_N_H
#define D2N_N_H

#ifdef __cplusplus
extern "C" {
#endif

#if ISIMPL( TIMER )
#include "critical.h"
#include "d2_timer.h"
#endif

#include "d2l_d3.h"
#include "queue_a.h"

/* this is used as pseudo TEI for LAPB */ 
#if defined(LAPB)
#define TEI_LAPB LOCAL_ADDR 
#endif    

#define IQUEUE_SIZE NK + 4  /* max. window size + size to hold DATA_REQ from D3 */

enum _d2_reason
{
   REASON_NO_ERROR = 0,
   REASON_D1_PROTO_ERR,
   REASON_D2_PROTO_ERR
};

#define MAIN_STATE(state) (( e_d2n_state ) state )
#define BYTE_7( v ) (( BYTE )( v & 0x7FU ))
#define HAS_STATE(_state)  \
	( STATE_##_state == ( e_d2n_state )( p_d2n->state ))

/* main states  */
typedef enum _e_d2n_state
{
	STATE_NOT_INITIALIZED = 0,
#if !defined(LAPB)    
	STATE_TEI_NOT_ASSIGNED = 1,
#if ISIMPL( TEI_ASSIGN_AWAITING )
	STATE_TEI_ASSIGN_AWAITING,
#endif    
	STATE_ESTABLISH_AWAITING_TEI,
#endif    
	STATE_TEI_ASSIGNED,
	STATE_AWAITING_ESTABLISHMENT,
	STATE_AWAITING_RELEASE,
	STATE_MULTIPLE_FRAME_ESTABLISHED,
#if ISIMPL( TIMER )
	STATE_TIMER_RECOVERY,
#endif    
	STATE_STATE_INVALID						/* do not remove */
} e_d2n_state;

typedef struct _tei_assign
{
	DWORD ref_no;				/* pseudo-rnd used during tei assignment */
} s_tei_assign_data;

/* Admin. of one layer 2 instance, ca. 200 Byte  */ 
typedef struct _s_d2n
{
	e_d2n_state state;			/* state of instance */

	/*  all modulo 128 */
	DWORD vs;		        /* sequence number of the next I frame to be transmitted. ( 0 <= vs <= 127 ) */
	DWORD va;		        /* last frame that has been acknowledged by its peer */
	DWORD vr;		        /* sequence number of the next in-sequence I frame expected to be received. */

	DWORD	tei;
	D2_HANDLE	handle;

#if ISIMPL( TIMER )
	DWORD rep_ctr;		    /* current number of retransmissions */
#endif    

	BOOL d3_initiated;		/* TRUE if establish was initiated by own l3 */

#if ISIMPL( OWN_REC_BUSY )
	BOOL own_rec_busy;
#endif    

	BOOL peer_rec_busy;
	BOOL rej_exception;		/* after NS sequence error REJ has been sent -> should be sent once only */

    BOOL  ackn_pending;           /* if I frame with with P!=1 RR is sent later  */

#if !defined(LAPB)
	s_tei_assign_data tei_assign_data;
#endif

    s_frm_data *p_d3_data_ind;       /* data ind. are not sent immediately */ 
    
#if ISIMPL( UI_DATA_REQ )
    struct _kanal_transfer *p_d3_ui_data;        
#endif    

    BOOL  retrans_pending;      /* see testcase 27402, if T200 expire while RNR, retransmission immediatly after RR */
    /* see 5.6.3.2, NOTE 1: If a supervisory frame with the P bit set to 1 has been transmitted and not acknowledged, 
       timer T200 shall not be reset.
    */
    BOOL  sfrm_rsp_pending;

    s_queue iqueue;

#if ISIMPL( TIMER )
    s_d2_timer timer;
    DWORD sema_events_running;     /* number of active event_handlers for that instance -> protect against async. timer */
    e_event_no pending_timer_event;
#endif
#if !defined(LAPB)
    BOOL        tei_check_pending;
    int         tei_check_cnt;
#if defined(D2L_NT)
    DWORD       tei_check_rsps[2]; /* number of returned TEI_CHECK_RSP, repeated twice with T201 */ 
    s_d2_timer  tei_check_timer;   /* T201 */
    unsigned long tei_birth;       /* jiffies on tei assign */ 
#endif    
#if !defined(D2L_NT) && ISIMPL(TEI_VERIFY)   
#if !defined(KILL_NT_MODE)
    DWORD       tei_check_cnt;     /* für Wiederholung von TEI_VERIFY */
#endif    
    s_d2_timer  tei_check_timer;   /* T202 */
#endif
#endif
    s_d3_callbacks d3_callbacks;  /* layer 3 callback functions */

#if defined(LAPB)
    BOOL       exp_f1;          /* see X.75 2.3.4.9 frame reject condition 5) */ 
    BOOL       frmr_pending;    /* has sent frmr frame, now waits for DISC -> after 1 s DISC is sent */ 
#endif    
    void       *p_parent;       /* points to controller management struct */ 
} s_d2n;

/*
 * public functions
*/

BOOL d2n_init( s_d2n *p_d2n, D2_HANDLE handle, s_d3_callbacks *p_d3_callbacks );
#if defined(D2L_NT)
void d2n_deinit( s_d2n *p_d2n );
#endif

void d2n_reset_on_MFE( s_d2n *p_d2n );
void d2n_frm_hdlr( s_d2n *p_d2n, s_frm_data *p_frm_data );

s_frm_data *d2n_frm_data_setup( const s_d2n *p_d2n, e_frm_types frm_type, e_cr_bit_value cr, DWORD pf, s_frm_data *p_frm_data );
BOOL d2n_send_frmr( s_d2n *p_d2n, s_frm_data *p_bad_frm_data );
void d2n_clear_exception_condition( s_d2n *p_d2n );
void d2n_establish_data_link( s_d2n *p_d2n );
void d2n_transmit_enquiry( s_d2n *p_d2n );
void d2n_enquiry_response( s_d2n *p_d2n );
void d2n_invoke_retransmission( s_d2n *p_d2n, DWORD nr );
void d2_enqueue_ui_data( s_d2n *p_d2n, struct _kanal_transfer *p_transf );
void d2n_disconnect( s_d2n *p_d2n );
void d2n_remove_tei( s_d2n *p_d2n );
void d2n_nr_err_recovery( s_d2n *p_d2n );
BOOL d2n_send_frm( s_d2n *p_d2n, e_frm_types frm_type,  e_cr_bit_value cr, DWORD pf, struct _kanal_transfer *p_transfer );
void d2n_reset( s_d2n *p_d2n );
BOOL d2n_is_connected( s_d2n *p_d2n );
e_event_no get_frm_event( e_frm_types frm_type );
#if defined(D2L_NT)
BYTE d2n_net_get_auto_tei( s_d2n *p_d2n );
#endif    
BOOL is_nr_valid( s_d2n *p_d2n, DWORD nr );
#if defined(LAPB)
BOOL is_ns_valid( s_d2n *p_d2n, DWORD ns );
#endif

#if !defined( D2L_FULL )
#define D2N_LEAN_EXCEPT( p_d2n, event_no ) return d2n_handle_lean_except( p_d2n, event_no )
#else
#define D2N_LEAN_EXCEPT( p_d2n, event_no ) ASSERT( 0 )
#endif

#if ISIMPL( TIMER )

BOOL d2_timer_event( s_d2n *p_d2n, unsigned long event );

#define START_TIMER( type_id, p_d2n ) timer_start( &p_d2n->timer, ( e_timer_id ) type_id )
#define STOP_TIMER( type_id, p_d2n )  timer_stop( &p_d2n->timer, ( e_timer_id ) type_id )

#define D2L_ENTER_CRITICAL( p ) \
    EnterCritical( );
#define D2L_LEAVE_CRITICAL( p ) \
    LeaveCritical( );
#define SET_REP_CTR( p, n ) \
    p->rep_ctr = n

#else   /* ISIMPL( TIMER ) */

#define D2L_ENTER_CRITICAL( p )
#define D2L_LEAVE_CRITICAL( p )
#define SET_REP_CTR( p, n ) 

#define START_TIMER( type_id, p_d2n ) \
	NOT_IMPLEMENTED(( "START_TIMER_" #type_id ))
#define STOP_TIMER( type_id, p_d2n ) \
	NOT_IMPLEMENTED( "STOP_TIMER " #type_id )

#endif   /* ISIMPL( TIMER ) */

#if ISIMPL( UI_DATA_REQ )
#define DISCARD_UI_QUEUE( p_d2n )   { if ( p_d2n->p_d3_ui_data != NULL ) { Transfer_Unlink( p_d2n->p_d3_ui_data ); p_d2n->p_d3_ui_data = NULL; }}
#else
#define DISCARD_UI_QUEUE( p_d2n )
#endif

#define SET_L3_INITIATED(p)    ( p->d3_initiated = TRUE )
#define CLR_L3_INITIATED(p)  ( p->d3_initiated = FALSE )

#define INVOKE_RETRANSMISSION(p,h)  \
    DBG( DID_TRC, ( "INVOKE_RETRANSMISSION" )); \
    d2n_invoke_retransmission(p, h) 

#define PUT_IN_IQUEUE( p, p_data ) \
    ( move_idata( p_data ) , queue_write( &p->iqueue, p_data ) )
#define DISCARD_I_QUEUE( p ) queue_discard( &p->iqueue )

#define REMOVE_FROM_IQUEUE(p)      \
    DBG( DID_TRC, ( "REMOVE_FROM_IQUEUE" )); \
    queue_ackn( &p_d2n->iqueue )

#define CLR_ACKN_PENDING( p )		\
    DBG( DID_TRC, ( "CLR_ACKN_PENDING" )); \
    p->ackn_pending = FALSE;
#define SET_ACKN_PENDING( p )      \
    DBG( DID_TRC, ( "SET_ACKN_PENDING" )); \
    p->ackn_pending = TRUE;

#define IS_ACKN_PENDING( p )        ( p->ackn_pending )
#define IS_L3_INITIATED( p )        ( p->d3_initiated )

#define ESTABLISH_DATA_LINK( p )	d2n_establish_data_link( p )
#define TRANSMIT_ENQUIRY( p )       d2n_transmit_enquiry( p );
#define ENQUIRY_RSP( p )			d2n_enquiry_response( p );
#define IS_REJ_EXCEPT( p )          ( p->rej_exception )
#define SET_REJ_EXCEPT( p )         p->rej_exception = TRUE
#define CLR_REJ_EXCEPT( p )         p->rej_exception = FALSE
#define CLR_EXCEPTION_CONDITION	d2n_clear_exception_condition
#define NR_ERROR_RECOVERY( p )	    d2n_nr_err_recovery( p )

#define ABLE_TO_ESTABLISH			TRUE

#define SET_STATE(state,state_id) \
    { \
        ASSERT( STATE_##state_id < STATE_STATE_INVALID ); \
        DBG( DID_INF, ( "{%s ... %s}", db_get_state_name( state ), db_get_state_name( STATE_##state_id ))); \
        state = ( e_d2n_state ) STATE_##state_id; \
    }

#define DL_DATA_IND_DELAYED    \
    d2n_d3_ind_delayed

#ifdef __cplusplus
}
#endif
#endif  /* D2N_N_H */
