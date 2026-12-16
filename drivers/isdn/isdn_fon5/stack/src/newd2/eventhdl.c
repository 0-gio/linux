/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/eventhdl.c 1.11 2006/10/16 11:25:23Z broesicke Exp $

    $Id: eventhdl.c 1.11 2006/10/16 11:25:23Z broesicke Exp $

    $Log: eventhdl.c $
    Revision 1.11  2006/10/16 11:25:23Z  broesicke
    Revision 1.10  2006/06/02 08:12:18Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.9  2005/10/28 09:24:29Z  strevisany
    Revision 1.8  2005/10/20 12:18:12Z  strevisany
    Revision 1.7  2005/07/19 11:27:29Z  strevisany
    Revision 1.6  2005/07/11 12:01:04Z  strevisany
    Revision 1.5  2005/06/29 08:19:19Z  broesicke
    D1-Abbau nur bei D2L_NT
    Revision 1.4  2005/06/24 07:23:46Z  strevisany
    - D2 Abbau wenn D3_NT sie nicht mehr braucht -> E1 Abbau
    Revision 1.3  2005/04/25 06:43:35Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/04/19 07:48:10Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.1  2005/03/17 09:49:28Z  broesicke
    Initial revision
    Revision 1.5  2005/03/16 06:53:12Z  broesicke
    tei check
    Revision 1.4  2005/03/10 17:06:23Z  strevisany
    Revision 1.3  2005/02/10 10:44:41Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.6  2005/01/24 09:15:36Z  broesicke
    Revision 1.5  2005/01/24 08:56:53Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.4  2004/12/22 07:47:44Z  broesicke
    LAPB
    Revision 1.3  2004/12/10 11:45:57Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.2  2004/11/18 14:14:12Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.1  2004/11/18 08:21:47Z  broesicke
    Initial revision
    Revision 1.17  2004/11/18 07:15:05Z  broesicke
    Revision 1.16  2004/11/08 13:06:39Z  broesicke
    CMD/RSP geändert (LOCAL_.../REMOTE_...)
    Revision 1.15  2004/11/05 10:31:05Z  broesicke
    Revision 1.14  2004/10/29 09:26:29Z  broesicke
    network side, TEI verify
    Revision 1.13  2004/10/21 09:55:15Z  broesicke
    Revision 1.12  2004/09/01 08:27:20Z  broesicke
    Revision 1.11  2004/07/29 10:29:06Z  broesicke
    Revision 1.10  2004/07/28 06:06:50Z  broesicke
    Revision 1.9  2004/06/07 11:32:51Z  broesicke
    Revision 1.8  2004/06/03 10:49:17Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.7  2004/06/02 07:44:16Z  broesicke
    Revision 1.6  2004/06/01 11:49:33Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.5  2004/05/28 12:30:51Z  broesicke
    Revision 1.4  2004/05/27 12:52:22Z  broesicke
    Revision 1.3  2004/05/26 11:20:19Z  broesicke
    Revision 1.2  2004/05/26 08:13:46Z  broesicke
    Revision 1.1  2004/05/24 08:36:02Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/**************************************************************************************\
 *
 * state machine for D2 instance: all events ( frames, DL..._REQ, TIMER ) are handled 
 * 
\**************************************************************************************/

/*--- #include "nucleus.h" ---*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "frmcodec.h"
#include "d2n.h"
#include "lm.h"
/*--- #include "d1_intf.h" ---*/
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2_error.h"

#include "d2_debug.h"

#include "lower.h"   /* \stack\src\utils\lower.h */
#include "d2_mini.h"

#if ( CONFIG_FBOX_UBIK2 == 3 ) || ( CONFIG_FBOX_UBIK2 == 4 )
extern unsigned int   Block_DECTExists;
#endif

extern int is_d2_in_use( D2_HANDLE handle );

#define CLR_PEER_REC_BUSY( p_d2n ) p_d2n->peer_rec_busy = FALSE
#define SET_PEER_REC_BUSY( p_d2n ) p_d2n->peer_rec_busy = TRUE
#define IS_PEER_REC_BUSY( p_d2n ) ( p_d2n->peer_rec_busy == TRUE )

#define CLR_OWN_REC_BUSY( p_d2n ) p_d2n->own_rec_busy = FALSE
#define SET_OWN_REC_BUSY( p_d2n ) p_d2n->own_rec_busy = TRUE
#define IS_OWN_REC_BUSY( p_d2n ) ( p_d2n->own_rec_busy == TRUE )

#define DECLARE_STATE_HDLR(state)  \
	BOOL hdlr_##state( s_d2n *p_d2n, e_event_no event_no, void *p_param )

DECLARE_STATE_HDLR( NOT_INITIALIZED );
#if !defined(LAPM)
DECLARE_STATE_HDLR( TEI_NOT_ASSIGNED );
#if ISIMPL( TEI_ASSIGN_AWAITING )
DECLARE_STATE_HDLR( TEI_ASSIGN_AWAITING );
#endif
DECLARE_STATE_HDLR( ESTABLISH_AWAITING_TEI );
#endif
DECLARE_STATE_HDLR( TEI_ASSIGNED );
DECLARE_STATE_HDLR( AWAITING_ESTABLISHMENT );
DECLARE_STATE_HDLR( AWAITING_RELEASE );
DECLARE_STATE_HDLR( MULTIPLE_FRAME_ESTABLISHED );
#if ISIMPL( TIMER )
DECLARE_STATE_HDLR( TIMER_RECOVERY );
#endif

#define STATE_TABLE_ENTRY(state)  \
	{ STATE_##state, hdlr_##state }

const struct _state
{
	DWORD state;
	BOOL ( *state_hdlr )( s_d2n *p_d2n, e_event_no event_no, void *p_param );
}
state_table[] =
{
#if !defined(LAPB)
	STATE_TABLE_ENTRY( TEI_NOT_ASSIGNED ),
#if ISIMPL( TEI_ASSIGN_AWAITING )
	STATE_TABLE_ENTRY( TEI_ASSIGN_AWAITING ),
#endif    
	STATE_TABLE_ENTRY( ESTABLISH_AWAITING_TEI ),
#endif
	STATE_TABLE_ENTRY( TEI_ASSIGNED ),
	STATE_TABLE_ENTRY( AWAITING_ESTABLISHMENT ),
	STATE_TABLE_ENTRY( AWAITING_RELEASE ),
	STATE_TABLE_ENTRY( MULTIPLE_FRAME_ESTABLISHED ),
#if ISIMPL( TIMER )
	STATE_TABLE_ENTRY( TIMER_RECOVERY ),
#endif /* ISIMPL( TIMER )	 */

	{ state:EOT },
};

/*-------------------------------------------------------------------------------------*\
 * I-frm is build in transfer buffer from DL_DATA_REQ -> move data to enable 4 byte D2 header
\*-------------------------------------------------------------------------------------*/
static void move_idata( struct _kanal_transfer *p_transfer )
{
    memmove( &p_transfer->Data[4], 
             &p_transfer->Data[0], 
             ( int ) p_transfer->Header.DataLength );
    /* length is set including later inserted I-frame header  */
    p_transfer->Header.DataLength += 4;
}

#if ISIMPL( UI_DATA_REQ )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
INLINE static BOOL check_ui_queue( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

    /* first check if ui queue contains data -> send if tei assigned  */

    if ( p_d2n->p_d3_ui_data != NULL )
    {
#if !defined(LAPM)
        if ( ! ( HAS_STATE( TEI_NOT_ASSIGNED ) ||
#if ISIMPL( TEI_ASSIGN_AWAITING )
                 HAS_STATE( TEI_ASSIGN_AWAITING ) ||
#endif                 
                 HAS_STATE( ESTABLISH_AWAITING_TEI )))
#endif
        {
            TRACE_BUF( "sending UI-QUEUE", DEBUG_LEVEL_TRACE, p_d2n->p_d3_ui_data->Data, ( unsigned int ) p_d2n->p_d3_ui_data->Header.DataLength );
            d2n_send_frm( p_d2n, FRM_UI, LOCAL_CMD, 0, p_d2n->p_d3_ui_data );
            return TRUE;
        }
    }    
    return FALSE;
}
#endif
#if !defined(LAPB)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
INLINE static BOOL ui_hdlr( s_d2n *p_d2n, e_event_no event_no, void *p_param )
{
    ASSERT( p_d2n != NULL );

#if ISIMPL( UI_DATA_REQ )
    if ( event_no == E_DL_UI_DATA_REQ )
    {
        ASSERT( p_param != NULL );
        if ( p_param == NULL )
            return FALSE;
#if !defined(LAPM)
        if ( HAS_STATE( TEI_NOT_ASSIGNED ) ||
#if ISIMPL( TEI_ASSIGN_AWAITING )
             HAS_STATE( TEI_ASSIGN_AWAITING ) ||
#endif             
             HAS_STATE( ESTABLISH_AWAITING_TEI ))
        {
            /* data is enqueued if queue is empty */
            if ( p_d2n->p_d3_ui_data == NULL )
            {
                d2_enqueue_ui_data( p_d2n, ( struct _kanal_transfer * ) p_param );
                return TRUE;
            }
            else
            {
                DBG( DID_WAR, (" Failed to enqueue E_DL_UI_DATA_REQ (queue full) " ));
                return FALSE;
            }
        }
        else 
#endif            
        { 
            d2n_send_frm( p_d2n, FRM_UI, LOCAL_CMD, 0, ( struct _kanal_transfer * ) p_param );
            return TRUE;
        }
    } 
    else    
#endif   
    if ( event_no == E_FRM_UI )
    {
       ASSERT( p_param != NULL );  /* *s_frm_data expected */
       if ( p_param == NULL )
           return FALSE;
       ASSERT((( s_frm_data * ) p_param )->p_transfer != NULL ); 
       if ( (( s_frm_data * ) p_param )->p_transfer == NULL )
           return FALSE;
       if (((( s_frm_data * ) p_param )->p_transfer )->Header.DataLength == 0 )
       {
           DBG( DID_WAR, ( " empty UI data ...\n" ));
           return TRUE;
       }
       D2L_UI_DATA_IND( p_d2n, (( s_frm_data * ) p_param )->p_transfer );
       return TRUE;
    }
    return FALSE;
}
#endif
/*-------------------------------------------------------------------------------------*\
 * handle entry in iqueue, one only at a call
\*-------------------------------------------------------------------------------------*/
INLINE void d2n_iqueue_hdlr( s_d2n *p_d2n )
{  
    DWORD n; 
    struct _kanal_transfer *p_data;

    ASSERT( p_d2n != NULL );

    n = queue_get_frms_to_send( &p_d2n->iqueue );
    DBG( DID_TRC, ( "handling I-QUEUE: %d frames to send", n ));
    if ( n == 0 )
        return ;

    switch ( MAIN_STATE( p_d2n->state ))
    {   
    case STATE_MULTIPLE_FRAME_ESTABLISHED:
        if ( ! p_d2n->peer_rec_busy )
        {
            if (( p_d2n->vs - p_d2n->va ) < NK )    /* max. window size pending? */
            {
                p_data = queue_get_next( &p_d2n->iqueue );
                ASSERT( p_data != NULL );
                ASSERT( p_data->Header.DataLength > 0 );

#if ISIMPL( TIMER )                
                if ( ! timer_is_running( &p_d2n->timer, T200_ID ))
                {
                    /*--- STOP_TIMER( T203_ID, p_d2n ); ---*/
                    START_TIMER( T200_ID, p_d2n );
                }
#endif                
                d2n_send_frm( p_d2n, FRM_I, LOCAL_CMD, 0, p_data );

                INCR_MOD_127( p_d2n->vs );
                CLR_ACKN_PENDING( p_d2n );
                return ;
            }
            else
            {
                TRACE_LAPD_EXCEPT(( "handlig I queue,  max. window size reached" ));
            }
        }
        else
        {
            DBG( DID_INF, ( "handlig I queue, peer receiver busy" ));
        }
        return ;
    default:
        break;
    }
}
/*-------------------------------------------------------------------------------------*\
 * handling of pending acknowledges, i.g. 
\*-------------------------------------------------------------------------------------*/
INLINE void d2n_ackn_hdlr( s_d2n *p_d2n )
{  
    ASSERT( p_d2n != NULL );

    if ( p_d2n->ackn_pending  )
    {
        DBG( DID_TRC, ( "handling pending acknowledge" ));

        switch ( MAIN_STATE( p_d2n->state ))
        {   
        case STATE_MULTIPLE_FRAME_ESTABLISHED:
#if ISIMPL( TIMER )        
        case STATE_TIMER_RECOVERY:
#endif        
        {
            if ( IS_ACKN_PENDING( p_d2n ))
            {
                CLR_ACKN_PENDING( p_d2n );
                d2n_send_frm( p_d2n, FRM_RR, LOCAL_RSP, 0, NULL );
            }
            return ;
        }    
        default:
            return ;
        }
    }
}
/*-------------------------------------------------------------------------------------*\
 * data_ind to D3 are saved in order to not intercept current event handling
\*-------------------------------------------------------------------------------------*/
INLINE void d2n_d3_ind_delayed( s_d2n *p_d2n, s_frm_data *p_frm_data )
{
    ASSERT( p_d2n != NULL );
    ASSERT( p_frm_data != NULL );

    p_d2n->p_d3_data_ind = p_frm_data;
}
/*-------------------------------------------------------------------------------------*\
 * pending data_ind to D3 is excecuted 
\*-------------------------------------------------------------------------------------*/
INLINE void d2n_d3_ind_hdlr( s_d2n *p_d2n )
{  
    ASSERT( p_d2n != NULL );
    ASSERT( p_d2n->handle != INVALID );

    if ( p_d2n->p_d3_data_ind != NULL )
    {
        s_frm_data *p_frm_data = p_d2n->p_d3_data_ind;
        p_d2n->p_d3_data_ind = NULL;
        D2L_DATA_IND( p_d2n, p_frm_data->p_transfer );
    }
}
#if !defined(D2L_NT) && ISIMPL(TEI_VERIFY) && !defined(LAPB)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static BOOL d2n_tei_verify_handler( s_d2n *p_d2n, e_event_no event_no )
{
    s_tei_action_id action_ids[1];

    ASSERT( p_d2n != NULL );

    if ( event_no == E_TEI_VERIFY )
    {
        if ( p_d2n->state >= STATE_TEI_ASSIGNED )
        {
            action_ids[0].id = ( BYTE ) p_d2n->tei;
            action_ids[0].is_ext = FALSE;
            tei_send_msg( p_d2n->p_parent, TEI_MSG_VERIFY, 0, action_ids );
            timer_start( &p_d2n->tei_check_timer, T202_ID );
            p_d2n->tei_check_pending = TRUE;
            p_d2n->tei_check_cnt = 0;
        }
        else
        {
            DBG( DID_WAR, ( "E_TEI_VERIFY invalid" )); 
        }
        return TRUE; 
    }
    return FALSE; 
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2n_event_hdlr( s_d2n *p_d2n, e_event_no event_no, void *p_param )
{
    DWORD i;
    BOOL f_handled = FALSE;

    ASSERT( p_d2n != NULL );

    ASSERT( event_no != E_INVALID );
    TRACE_IN_EVENT( p_d2n, event_no, p_d2n->state );

#if ISIMPL( TIMER )
    if ( event_no & E_CLASS_TIMER )
    {  /* protect event_hdlr from asynch. timer events */
        if ( p_d2n->sema_events_running )
        {
#if !defined(NDEBUG)
            if ( p_d2n->pending_timer_event != E_INVALID ) 
            {
                DebugPrintf( "\n\n[D2L] ERROR: state = %s, pending_timer_event = %s, new event = %s, sema_events_running = %d\n\n", 
                db_get_state_name(p_d2n->state),
                db_get_event_str( p_d2n->pending_timer_event ), 
                db_get_event_str( event_no ), 
                p_d2n->sema_events_running );
            }
#endif
            ASSERT( p_d2n->pending_timer_event == E_INVALID ); 
            DBG( DID_INF, ( "queueing timer event ... " ));
            p_d2n->pending_timer_event = event_no; 
            return TRUE;
        }    
        else    
        {
            p_d2n->pending_timer_event = E_INVALID;  
        }    
    }
    /* DBG( DID_TRC, ( "d2n_event_hdlr recursion: %d", p_d2n->sema_events_running )); */
    EnterCritical( );
    p_d2n->sema_events_running++;
    LeaveCritical( );
#endif    

#if defined(LAPB) && ISIMPL(FRM_FRMR_RSP_TX)
    /* check for unsolicited DM/UA frames */ 
    if ( p_d2n->state < STATE_TEI_ASSIGNED )
    {   /* see X.75, 2.3.4.9 */ 
        if ( event_no == E_FRM_DM || event_no == E_FRM_UA )
        {
            ASSERT( p_param != NULL );
            (( s_frm_data * ) p_param )->frmr_info_data.w = 1;
            event_no = E_FRM_REJ_COND;
        }
    }   
    /* see X.75, 2.3.4.9 5.) S-frm. with F==1, if not timer recovery or reply to command with P==1 */ 
    if ( event_no & FRM_CLASS_S )
    {
        if ( ! HAS_STATE( TIMER_RECOVERY ))
        {
            ASSERT( p_param != NULL );
            if (((( s_frm_data * ) p_param )->ctrl.pf == 1 ) && ( p_d2n->exp_f1 ))
            {
                (( s_frm_data * ) p_param )->frmr_info_data.w = 1;
                event_no = E_FRM_REJ_COND;
            }
        }
    }
#endif

    /* allg. frame reject condition ermittelt in frm_parser */
    if ( event_no == E_FRM_REJ_COND )
    {   /* always send MDL_ERROR_IND */
        ASSERT( p_param != NULL );
        MDL_ERROR_IND( p_d2n, is_frm_rej_cond(( s_frm_data * ) p_param )); 

        if ( HAS_STATE( MULTIPLE_FRAME_ESTABLISHED ) || HAS_STATE( TIMER_RECOVERY ))
        {
            if ( p_d2n->vs > p_d2n->va )
            {
                DISCARD_I_QUEUE( p_d2n );
                D2L_ESTABLISH_IND( p_d2n );
            }    
            CLR_L3_INITIATED( p_d2n );
            ESTABLISH_DATA_LINK( p_d2n );

        }
#if defined(LAPB) && ISIMPL(FRM_FRMR_RSP_TX)
        d2n_send_frmr( p_d2n, ( s_frm_data * ) p_param ); 
#endif
        f_handled = TRUE;
    }

#if !defined(LAPB)
    /* handling of in/out UI events */
#if ISIMPL( UI_DATA_REQ )
    check_ui_queue( p_d2n );
#endif    

    if ( ! f_handled )
        f_handled = ui_hdlr( p_d2n, event_no, p_param );
#if !defined(D2L_NT) && ISIMPL(TEI_VERIFY)
    if ( ! f_handled )
        f_handled = d2n_tei_verify_handler( p_d2n, event_no );
#endif        
#endif            
    if ( ! f_handled )
    {
#if defined(D2L_NT)
        int state_0;  /* handling of D1_Close on release of last D2 connection */ 
#endif
        i = 0;
        while( state_table[i].state != EOT )
        {
            if ( state_table[i].state == ( DWORD ) ( p_d2n->state ))
            {
#if defined(D2L_NT)
                state_0 = p_d2n->state;
#endif                
                f_handled = state_table[i].state_hdlr( p_d2n, event_no, p_param );
                if ( ! f_handled )
                {
                    EVENT_IGNORED( p_d2n->state , event_no );
#if ! ISIMPL( NONESS_EVENTS )
                    if ( event_no & E_CLASS_FRM )  /* incomming frames not handled -> indicate to layer 3 */
                    {
                        D2L_SYSTEM_ERROR( ERR_IMPLEMENTATION, 0, 0 );
                    }    
#endif                    
                }
#if defined(D1_CLOSE_ON_INACTIVITY)  /* D1 close wenn inaktiv */ 
                else
                {   /* auch wenn TE nach TEI_ASSIGN kein SABME schickt -> Abbau von D1 */ 
                    if ( state_0 < STATE_TEI_ASSIGNED && p_d2n->state == STATE_TEI_ASSIGNED )
                        d1_close_check( p_d2n->p_parent, T_D1_CLOSE_D2_UP );
                    /* if D2 connection is being closed -> start D1 close procedure
                     * else -> if close is pending -> terminate  */ 
                    else if ( state_0 > STATE_TEI_ASSIGNED && p_d2n->state <= STATE_TEI_ASSIGNED )
                        d1_close_check( p_d2n->p_parent, T_D1_CLOSE_D2_DOWN );
                    else if ( state_0 <= STATE_TEI_ASSIGNED && p_d2n->state > STATE_TEI_ASSIGNED )
                        d1_terminate_close_check( p_d2n->p_parent );
                }
#endif
                break;
            }
            i++;
        }
        ASSERT( state_table[i].state != EOT ) ;
    }

    d2n_ackn_hdlr( p_d2n );   /* do pending ackn. by RR */ 
    d2n_iqueue_hdlr( p_d2n ); /* sending pending d3 data */
    d2n_d3_ind_hdlr( p_d2n ); /* sending DATA_IND to D3 */
    
    TRACE_D2N( DID_INF, p_d2n, event_no );

#if ISIMPL( TIMER )
    /* handling pending timer events from D2L timers */
    EnterCritical( );
    if ( p_d2n->sema_events_running > 0 ) 
        p_d2n->sema_events_running--;
    LeaveCritical( );

    if ( p_d2n->sema_events_running == 0 )
    {
        if ( p_d2n->pending_timer_event != E_INVALID )
        { /* timer event pending */
            ASSERT( p_d2n->pending_timer_event & E_CLASS_TIMER );
            DBG( DID_INF, ( "calling event_hdlr from queued timer event ... " ));
            f_handled = d2n_event_hdlr( p_d2n, p_d2n->pending_timer_event, NULL );
        }
    }    
#endif

#if !defined(D2L_NT)
    /* save  TEI and NR in order to keep D2 alive during remote update */
    D2_BootloaderSaveFrameInfo(( unsigned char ) p_d2n->tei, ( unsigned char ) p_d2n->vr );
#endif

    return f_handled;
}

#if !defined(LAPB)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( TEI_NOT_ASSIGNED )
{
#if ISIMPL( FIX_TEI )
    DWORD fix_tei;
#endif

    /* setup instance struct -> store ref_no, set initial state */
    ASSERT( HAS_STATE( TEI_NOT_ASSIGNED ));

    switch ( event_no )
    {
#if defined(D2L_NT)        
    case E_MDL_ASSIGN_REQ:
        ASSERT( p_param != NULL );
        p_d2n->tei = *(( DWORD * ) p_param ) & 0x7fUL;
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        p_d2n->tei_birth = CA_MSEC( );
        if ( 0 == p_d2n->tei_birth ) 
            p_d2n->tei_birth = 1;
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
        return TRUE;
#else
#if !defined(LAPB)
    case E_DL_ESTABLISH_REQ:
        SET_REP_CTR( p_d2n, N202 ); /* N202: max. transmissions, NOT retransmissions */ 
        SET_STATE( p_d2n->state, ESTABLISH_AWAITING_TEI );
        START_TIMER( T202_ID, p_d2n );
        p_d2n->tei_assign_data.ref_no = get_random_word( );
        tei_send_msg( p_d2n->p_parent, TEI_MSG_REQUEST, p_d2n->tei_assign_data.ref_no, NULL );
#endif        
        return TRUE;
#endif        
#if ISIMPL( FIX_TEI )        
    case E_MDL_ASSIGN_REQ_FIX:                          /* non automatic tei assignment */
        ASSERT( p_param != NULL );
        STOP_TIMER( T202_ID, p_d2n );
        fix_tei = *(( DWORD * ) p_param );
        if ( ! IS_FIX_TEI( fix_tei ) && ( fix_tei != FIX_TEI_UNASSIGNED ))
        {
            ASSERT( 0 );
            return FALSE;
        }
        p_d2n->tei = fix_tei;
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        p_d2n->tei_birth = CA_MSEC( );
        if ( 0 == p_d2n->tei_birth ) 
            p_d2n->tei_birth = 1;
        return TRUE;
#endif        
    default:
        break;
    }
    return FALSE;
}

#if ISIMPL( TEI_ASSIGN_AWAITING ) 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( TEI_ASSIGN_AWAITING )
{
    ASSERT( HAS_STATE( TEI_ASSIGN_AWAITING ));

    switch ( event_no )
    {
    case E_DL_ESTABLISH_REQ:
        SET_STATE( p_d2n->state, ESTABLISH_AWAITING_TEI );
        return TRUE;
    case E_MDL_ASSIGN_REQ:      /* kommt vom tei_frm_handler */
        ASSERT( p_param != NULL );
        STOP_TIMER( T202_ID, p_d2n );
        p_d2n->tei = *(( DWORD * ) p_param ) & 0x7fUL;
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        p_d2n->tei_birth = CA_MSEC( );
        if ( 0 == p_d2n->tei_birth ) 
            p_d2n->tei_birth = 1;
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
        return TRUE;
    case E_MDL_ERROR_RSP:       /* kommt vom tei_frm_handler -> rejection of TEI */
        ASSERT( p_param != NULL );
        STOP_TIMER( T202_ID, p_d2n );
        p_d2n->tei = TEI_UNASSIGNED;
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        return TRUE;
#if ISIMPL( PERSISTENT_DEACT )
    case E_PERSISTENT_DEACTIVATION:
#error PERSISTENT_DEACT not implemented
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
        return TRUE;
#endif
#if ISIMPL( TIMER ) && !defined(LAPB)
    case E_T202:
        if ( --p_d2n->rep_ctr )
        {
            START_TIMER( T202_ID, p_d2n );
            p_d2n->tei_assign_data.ref_no = get_random_word( );
            tei_send_msg( p_d2n->p_parent, TEI_MSG_REQUEST, p_d2n->tei_assign_data.ref_no, NULL );
        }
        else
        {   /* maximum repetion exceeded ... */
            SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
            STOP_TIMER( T202_ID, p_d2n );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        }
        return TRUE;
#endif
    default:
        break;
    }
    return FALSE;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( ESTABLISH_AWAITING_TEI )
{
    ASSERT( HAS_STATE( ESTABLISH_AWAITING_TEI ));

    switch ( event_no )
    {
    case E_MDL_ASSIGN_REQ:
    {   /* tei assigned from remote */
        ASSERT( p_param != NULL );
        p_d2n->tei = *(( DWORD * ) p_param ) & 0x7fUL;
        /*--- STOP_TIMER( T202_ID, p_d2n ); ---*/
        SET_L3_INITIATED( p_d2n );
        p_d2n->tei_birth = CA_MSEC( );
        if ( 0 == p_d2n->tei_birth ) 
            p_d2n->tei_birth = 1;
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
        ESTABLISH_DATA_LINK( p_d2n );
        return TRUE;
    }
    case E_MDL_ERROR_RSP:
    {   /* tei denied from remote instance */
        ASSERT( p_param != NULL );
        p_d2n->tei = TEI_UNASSIGNED;
        STOP_TIMER( T202_ID, p_d2n );
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
        return TRUE;
    }

#if ISIMPL( PERSISTENT_DEACT )
    case E_PERSISTENT_DEACTIVATION:
#error PERSISTENT_DEACT not implemented
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
        break;
#endif
#if ISIMPL( TIMER )
    case E_T202:
        if ( --p_d2n->rep_ctr )
        {
            START_TIMER( T202_ID, p_d2n );
            p_d2n->tei_assign_data.ref_no = get_random_word( );
            tei_send_msg( p_d2n->p_parent, TEI_MSG_REQUEST, p_d2n->tei_assign_data.ref_no, NULL ); 
        }
        else
        {   /* maximum repetion exceeded ... */
            STOP_TIMER( T202_ID, p_d2n );
            SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        }
        return TRUE;
#endif
    default:
        break;
    }
    return FALSE;
}

#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( TEI_ASSIGNED )
{
#if ISIMPL( FIX_TEI )        
    DWORD fix_tei;
#endif
    ASSERT( HAS_STATE( TEI_ASSIGNED ));

    switch ( event_no )
    {
#if !defined(LAPB) /* FIXME */ 
    case E_MDL_REMOVE_REQ:
        d2n_remove_tei( p_d2n );
        return TRUE;
#endif
#if ISIMPL( FIX_TEI )        
    case E_MDL_ASSIGN_REQ_FIX:                          /* non automatic tei assingement */
        ASSERT( p_param != NULL );
        STOP_TIMER( T202_ID, p_d2n );
        fix_tei = *(( DWORD * ) p_param );
        if ( ! IS_FIX_TEI( fix_tei ) && ( fix_tei != FIX_TEI_UNASSIGNED ))
        {
            ASSERT( 0 );
            return FALSE;
        }
        p_d2n->tei = fix_tei;
        p_d2n->tei_birth = CA_MSEC( );
        if ( 0 == p_d2n->tei_birth ) 
            p_d2n->tei_birth = 1;
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
        return TRUE;
#endif        
    case E_DL_ESTABLISH_REQ:
        SET_L3_INITIATED( p_d2n );
        ESTABLISH_DATA_LINK( p_d2n );
        return TRUE;
    case E_DL_RELEASE_REQ:
        D2L_RELEASE_CNF( p_d2n );
        return TRUE;
#if ISIMPL( PERSISTENT_DEACT )
    case E_PERSISTENT_DEACTIVATION:
#error PERSISTENT_DEACT not implemented
        DISCARD_UI_QUEUE
        return TRUE;
#endif
    case E_FRM_SABME:
        ASSERT( p_param != NULL );
        if ( ABLE_TO_ESTABLISH )
        {
            CLR_EXCEPTION_CONDITION( p_d2n );
            SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
            START_TIMER( T203_ID, p_d2n );
            d2n_reset_on_MFE( p_d2n );
            d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
            D2L_ESTABLISH_IND( p_d2n );
        }
        else
        {
            d2n_send_frm( p_d2n, FRM_DM, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
        }
        return TRUE;
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_DISC:
        ASSERT( p_param != NULL );
        d2n_send_frm( p_d2n, FRM_DM, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
        return TRUE;
#endif        
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_UA:
    {   
        ASSERT( p_param != NULL );
        if ((( s_frm_data * ) p_param )->ctrl.pf == 1 ) 
        {
            MDL_ERROR_IND( p_d2n, ERR_C_UA_FRM_F1 );
        }
        else 
        {
            MDL_ERROR_IND( p_d2n, ERR_D_UA_FRM_F0 );
        }
        return TRUE;
    }
#endif        
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_DM:
        ASSERT( p_param != NULL );
        if ((( s_frm_data * ) p_param )->ctrl.pf != 1 )
        { 
            if ( ABLE_TO_ESTABLISH )
            {
                SET_L3_INITIATED( p_d2n );
                ESTABLISH_DATA_LINK( p_d2n );
            }
        }
        return TRUE;
#endif        
    default:
        break;
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * waiting for Answer on SABME
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( AWAITING_ESTABLISHMENT )
{
    ASSERT( HAS_STATE( AWAITING_ESTABLISHMENT ));

    switch ( event_no )
    {
#if !defined(LAPB) /* FIXME */ 
#if ISIMPL( NONESS_EVENTS )
    case E_MDL_REMOVE_REQ:
        d2n_remove_tei( p_d2n );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        return TRUE;      
#endif        
#endif
#if ISIMPL( NONESS_EVENTS )
     case E_DL_ESTABLISH_REQ:
        DISCARD_I_QUEUE( p_d2n );
        SET_L3_INITIATED( p_d2n );
        return TRUE;
#endif        
#if ISIMPL( PERSISTENT_DEACT )
    case E_PERSISTENT_DEACTIVATION:
#error PERSISTENT_DEACT not implemented
        DISCARD_UI_QUEUE( p_d2n );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_1 );
        STOP_TIMER( T200_ID, p_d2n );
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
#if !defined(LAPB)
#if defined(D2L_NT)
        tei_check_cancel( p_d2n );
#elif ISIMPL(TEI_VERIFY)
        tei_verify_cancel( p_d2n );
#endif        
        D2L_TEI_CHANGED( p_d2n, p_d2n->tei );
#endif
        return TRUE;
#endif
#if ISIMPL( NONESS_EVENTS )
    case E_DL_DATA_REQ:
        if ( ! IS_L3_INITIATED( p_d2n ))
        {
            ASSERT( p_param != NULL );
            return PUT_IN_IQUEUE( p_d2n, p_param );
        }
        return TRUE;
#endif
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_SABME:
        ASSERT( p_param != NULL );
        d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
        return TRUE;
#endif
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_DISC:
        ASSERT( p_param != NULL );
        d2n_send_frm( p_d2n, FRM_DM, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
        return TRUE;
#endif
    case E_FRM_UA:
        ASSERT( p_param != NULL );
        if ((( s_frm_data * ) p_param )->ctrl.pf == 0 )
        {
            MDL_ERROR_IND( p_d2n, ERR_D_UA_FRM_F0 );
        }
        else
        {
            BOOL discard_iq = FALSE;

            /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
            START_TIMER( T203_ID, p_d2n );
            SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
            if ( p_d2n->vs != p_d2n->va )
                discard_iq = TRUE;
            d2n_reset_on_MFE( p_d2n ); 

            if ( IS_L3_INITIATED( p_d2n ))
            {
                D2L_ESTABLISH_CNF( p_d2n );
            }
            else
            {
                if ( discard_iq )
                {
                    DISCARD_I_QUEUE( p_d2n );
                    D2L_ESTABLISH_IND( p_d2n );
                }
            }
        }
        return TRUE;
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_DM:
        ASSERT( p_param != NULL );
        if ( (( s_frm_data * ) p_param )->ctrl.pf )
        {
            DISCARD_I_QUEUE( p_d2n );
            STOP_TIMER( T200_ID, p_d2n );
            SET_STATE( p_d2n->state, TEI_ASSIGNED );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        }
        return TRUE;
#endif        
#if ISIMPL( TIMER )
    case E_T200:
        if ( p_d2n->rep_ctr )
        {
            p_d2n->rep_ctr--;
            START_TIMER( T200_ID, p_d2n );
            d2n_send_frm( p_d2n, FRM_SABME, LOCAL_CMD, 1, NULL );
        }
        else
        {   /* maximum repetion N200 exceeded ... */
#if K1197_WRONG == ON
            SET_REP_CTR( p_d2n, N202 ); 
            SET_STATE( p_d2n->state, ESTABLISH_AWAITING_TEI );
            START_TIMER( T202_ID, p_d2n );
            p_d2n->tei_assign_data.ref_no = get_random_word( );
            tei_send_msg( p_d2n->p_parent, TEI_MSG_REQUEST, p_d2n->tei_assign_data.ref_no, NULL );
#else
            DISCARD_I_QUEUE( p_d2n );
            STOP_TIMER( T200_ID, p_d2n );
            SET_STATE( p_d2n->state, TEI_ASSIGNED );
            MDL_ERROR_IND( p_d2n, ERR_G_SABME_FRM );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
#endif
        }
        return TRUE;
#endif
    default:
        break;
    }
    return FALSE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( MULTIPLE_FRAME_ESTABLISHED )
{
	ASSERT( HAS_STATE( MULTIPLE_FRAME_ESTABLISHED ));

	if ( event_no & E_CLASS_FRM )
	{
		s_frm_data *p_frm_data;

		ASSERT( p_param != NULL );
		p_frm_data = ( s_frm_data * ) p_param;
        
		switch ( event_no )
		{
		case E_FRM_I:
#if ISIMPL( OWN_REC_BUSY )
            NOT_IMPLEMENTED(( "OWN_REC_BUSY" ));
#endif
			/* check NS */
			if ( p_frm_data->ctrl.ns != p_d2n->vr )
			{   /* NS invalid */ 
				TRACE_LAPD_EXCEPT(( "SEQUENCE ERROR: NS != VR" ));
#if defined(LAPB) && ISIMPL(FRM_FRMR_RSP_TX)
                p_frm_data->frmr_info_data.w = 1;
                d2n_send_frmr( p_d2n, p_frm_data );
#endif
				if ( IS_REJ_EXCEPT( p_d2n ))
				{
					if ( p_frm_data->ctrl.pf )
					{
						d2n_send_frm( p_d2n, FRM_RR, LOCAL_RSP, 1, NULL );
					}
				}
				else 
				{
					SET_REJ_EXCEPT( p_d2n );
					d2n_send_frm( p_d2n, FRM_REJ, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
                    CLR_ACKN_PENDING( p_d2n );
				}
			}
			else
			{
                CLR_REJ_EXCEPT( p_d2n );
				INCR_MOD_127( p_d2n->vr );
                if ( p_frm_data->p_transfer->Header.DataLength > 0 )
                {   
                    ASSERT( p_frm_data->p_transfer->Header.DataLength > 0 );
                    DL_DATA_IND_DELAYED( p_d2n, p_frm_data );
                }    
                if ( p_frm_data->ctrl.pf == 0 )
                {
                    if ( ! IS_ACKN_PENDING( p_d2n ))
                    {
                        SET_ACKN_PENDING( p_d2n );
                    }
                }
                else
                {
                    d2n_send_frm( p_d2n,  FRM_RR, LOCAL_RSP, 1, NULL );
                    CLR_ACKN_PENDING( p_d2n );
                }
			}
			if ( is_nr_valid( p_d2n, p_frm_data->ctrl.nr ))
			{ /* NR is valid ! */ 
                if ( p_d2n->peer_rec_busy )
                {
                    p_d2n->va = p_frm_data->ctrl.nr;
                }
                else
                {
                    if ( p_frm_data->ctrl.nr == p_d2n->vs )
                    {
                        p_d2n->va = p_frm_data->ctrl.nr;
                        if ( p_d2n->va == p_d2n->vs ) 
                        {
                            REMOVE_FROM_IQUEUE( p_d2n );
                        }
#if ISIMPL( TIMER )                        
                        /* see 5.6.3.2. NOTE 2 */ 
                        if ( ! p_d2n->peer_rec_busy )
                        {
                            /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
                            START_TIMER( T203_ID, p_d2n );
                        }
#endif                        
                    }
                    else
                    {
#if ISIMPL( TIMER )                        
                        if ( p_frm_data->ctrl.nr != p_d2n->va )
                        {  /* outstanding acknowledges */
                            START_TIMER( T200_ID, p_d2n );
                        }
#endif                        
                        p_d2n->va = p_frm_data->ctrl.nr;
                    }
                }
            }
			else
			{
				NR_ERROR_RECOVERY( p_d2n );
			}
			return TRUE;
#if ISIMPL( NONESS_EVENTS )
        case E_FRM_SABME:
			CLR_EXCEPTION_CONDITION( p_d2n );
			MDL_ERROR_IND( p_d2n, ERR_F_SABME_FRM );
			if ( p_d2n->vs != p_d2n->va )   /* frames to acknoledge? */
			{
				DISCARD_I_QUEUE( p_d2n );
				D2L_ESTABLISH_IND( p_d2n );
			}
            /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
			START_TIMER( T203_ID, p_d2n );
			p_d2n->vs = p_d2n->va = p_d2n->vr = 0;
            d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
			return TRUE;
#endif
		case E_FRM_DISC:
			DISCARD_I_QUEUE( p_d2n );
            CLR_REJ_EXCEPT( p_d2n );
            /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
			STOP_TIMER( T203_ID, p_d2n );
			SET_STATE( p_d2n->state, TEI_ASSIGNED )
            d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
			return TRUE;
#if ISIMPL( NONESS_EVENTS )
		case E_FRM_UA:
			if ( p_frm_data->ctrl.pf == 1 ) 
            {
                MDL_ERROR_IND( p_d2n, ERR_C_UA_FRM_F1 );
            }
            else 
            {
                MDL_ERROR_IND( p_d2n, ERR_D_UA_FRM_F0 );
            }
			return TRUE;
#endif
#if ISIMPL( NONESS_EVENTS )
		case E_FRM_DM:
			if ( p_frm_data->ctrl.pf )
			{
				MDL_ERROR_IND( p_d2n, ERR_B_DM_FRM_F1 );
				return TRUE;
			}
			MDL_ERROR_IND( p_d2n, ERR_E_DM_FRM_F0 );
            CLR_L3_INITIATED( p_d2n );
			ESTABLISH_DATA_LINK( p_d2n );
			return TRUE;
#endif
#if  ISIMPL( OWN_REC_BUSY )
		case E_SET_OWN_REC_BUSY:
			...
			break;
		case E_CLR_OWN_REC_BUSY:
			...
			break;
#endif
        case E_FRM_RNR:
        case E_FRM_REJ:
        case E_FRM_RR:
        {
            if ( event_no == E_FRM_RNR )
            {
                SET_PEER_REC_BUSY( p_d2n );
            }
            else
            {
                CLR_PEER_REC_BUSY( p_d2n );
            }
            if ( p_frm_data->cr == REMOTE_CMD && p_frm_data->ctrl.pf  )
            {
                ENQUIRY_RSP( p_d2n );
            }
            else if ( p_frm_data->cr == REMOTE_RSP && p_frm_data->ctrl.pf )
            {
                p_d2n->sfrm_rsp_pending  = FALSE;
                MDL_ERROR_IND( p_d2n, ERR_A_S_FRM_F1 );
            }
            if ( is_nr_valid( p_d2n, p_frm_data->ctrl.nr ))
            { /* nr valid ! */
                /* NR is valid ! */ 
                /* T200 handling, see 5.6.3.2. */
                if ( event_no == E_FRM_RNR )
                {   
                    if ( p_frm_data->ctrl.nr != p_d2n->va )
                    {  /* actually ackn. a frame */
                        REMOVE_FROM_IQUEUE( p_d2n );
                    }
                    /* see 5.6.5. note the difference to 5.6.3.2. */
                    if ( ! p_d2n->sfrm_rsp_pending )
                    {
                        START_TIMER( T200_ID, p_d2n );
                    }                              
                }
                else if ( event_no == E_FRM_RR ) 
                {
                    if ( p_frm_data->ctrl.nr != p_d2n->va )
                    { /* actually ackn. a frame */
                        REMOVE_FROM_IQUEUE( p_d2n );
                    }
                    if ( p_frm_data->ctrl.nr == p_d2n->vs )
                    {
                        /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
                        START_TIMER( T203_ID, p_d2n );
                    }
                    else if ( p_frm_data->ctrl.nr != p_d2n->va ) /* e.g.: p_frm_data->ctrl.nr != p_d2n->vs */
                    { /* actually ackn. a frame */
                        if ( ! p_d2n->sfrm_rsp_pending )
                        {
                            START_TIMER( T200_ID, p_d2n );
                        }    
                    }    
                    /* in all other cases ( va == nr, nr < vs ), nothing ackn. but still pending, do nothing */
                }
                else if ( event_no == E_FRM_REJ && p_frm_data->ctrl.nr == p_d2n->va ) 
                {
                    /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
                    /*--- START_TIMER( T203_ID, p_d2n ); ---*/
                    INVOKE_RETRANSMISSION( p_d2n, p_frm_data->ctrl.nr );               
                }
                p_d2n->va = p_frm_data->ctrl.nr; 

#if ISIMPL( TIMER )                
                /* handling T200 expiry during RNR condition -> retransmission immediatly */
                if (  event_no == E_FRM_RR && p_d2n->retrans_pending )
                { 
                    struct _kanal_transfer *p_data;

                    p_d2n->retrans_pending = FALSE;
                    CLR_ACKN_PENDING( p_d2n );
                    /* SET_STATE( p_d2n->state, TIMER_RECOVERY ); */
                    p_data = queue_get_pending( &p_d2n->iqueue );
                    if ( p_data != NULL )
                    {
                        START_TIMER( T200_ID, p_d2n );
                        DECR_MOD_127( p_d2n->vs );
                        d2n_send_frm( p_d2n, FRM_I, LOCAL_CMD, 0, p_data );
                        INCR_MOD_127( p_d2n->vs );
                    }    
                }            
#endif                
            }
            else    
            {   /* common to all S-frames */
                NR_ERROR_RECOVERY( p_d2n ); /* contains T203, T200, N200 handling */
            }
            return TRUE;
        }
#if ISIMPL( FRM_FRMR_RSP_RX )
		case E_FRM_FRMR:
			MDL_ERROR_IND( p_d2n, ERR_K_FRMR_RESP );
            CLR_L3_INITIATED( p_d2n );
			ESTABLISH_DATA_LINK( p_d2n );
			return TRUE;
#endif
        default:
            break;
		}
	}
	else if ( event_no & E_CLASS_DL )
	{
		switch ( event_no )
		{
		case E_DL_ESTABLISH_REQ:
#if ISIMPL( ESTAB_IN_MFE )
			DISCARD_I_QUEUE( p_d2n );
            CLR_L3_INITIATED( p_d2n );
			ESTABLISH_DATA_LINK( p_d2n );
			return TRUE;
#else            
            STOP( "E_DL_ESTABLISH_REQ not implemented" )
            return FALSE;
#endif
		case E_DL_RELEASE_REQ:
            d2n_disconnect( p_d2n );
			return TRUE;
		case E_DL_DATA_REQ:
            ASSERT( p_param != NULL );
            ASSERT((( struct _kanal_transfer * ) p_param )->Header.DataLength > 0 );
            return PUT_IN_IQUEUE( p_d2n, p_param );
        default:
            break;
		}
	}
#if ISIMPL( TIMER )
	else if ( event_no & E_CLASS_TIMER )
	{
		switch ( event_no )
		{
		case E_T200:
#if ( CONFIG_FBOX_UBIK2 == 3 ) || ( CONFIG_FBOX_UBIK2 == 4 )
            if (Block_DECTExists)
                p_d2n->rep_ctr = N200 - 1 + 5;  /* WORKARAOUND: Swissvoice DECT antwortet manchm. erst nach 6..8 s */
            else
#endif
            p_d2n->rep_ctr = N200 - 1;  /* was sent once */
            if ( p_d2n->peer_rec_busy )
            {
                p_d2n->retrans_pending = TRUE;
            }
            SET_STATE( p_d2n->state, TIMER_RECOVERY );
            TRANSMIT_ENQUIRY( p_d2n );
            return TRUE;            
        case E_T203:  /* inactivity */ 
#if defined(LAPB) /* FIXME: oder gleich nach TEI_ASSIGNED */ 
            SET_STATE( p_d2n->state, AWAITING_RELEASE );
            p_d2n->rep_ctr = 0;
            START_TIMER( T200_ID, p_d2n );
            d2n_send_frm( p_d2n, FRM_DISC, LOCAL_CMD, 1, NULL );
#else
            /* wenn D2N von D3 nicht mehr verwendet -> aktiver Abbau der D2-Verbindung 
             * ( wegen Release von BLK bei DECT Sync. Problem ) */ 
#if ( CONFIG_FBOX_UBIK2 != 5 )            
#if defined(D2L_NT)            
#if (NT_D_CHANNEL == NT_D_CHANNEL_MAX)
			if ((D2_ON[1] == FALSE) && (P2P[0] == FALSE))
				/* D2_On vom 2. ISDN-TE-Controller legt D2_On fuer NT fest oder P2P vom 1. ISDN-TE-Controller */
#endif
			{
            	if ( FALSE == is_d2_in_use( BUILD_D2_HANDLE( p_d2n ) ) )
            	{
            	    d2n_disconnect( p_d2n );
            	    return TRUE;            
            	}
			}
#endif            
#endif
            SET_STATE( p_d2n->state, TIMER_RECOVERY );
            TRANSMIT_ENQUIRY( p_d2n );
            p_d2n->rep_ctr = N200;
#endif            
            return TRUE;            
        default:
            break;
		}
	}
#endif
#if !defined(LAPB) /* FIXME */ 
	else if ( event_no & E_CLASS_MDL )
	{
        switch ( event_no )
        {
        case E_MDL_REMOVE_REQ:
            d2n_remove_tei( p_d2n );
            D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
            return TRUE;      		
        default:
            break;
        }
	}
#endif
	return FALSE;
}
#if ISIMPL( TIMER )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( TIMER_RECOVERY )
{
    s_frm_data *p_frm_data;

    ASSERT( HAS_STATE( TIMER_RECOVERY ));
    p_frm_data = ( s_frm_data * ) p_param;

    switch ( event_no )
    {
    case E_DL_ESTABLISH_REQ:
        DISCARD_I_QUEUE( p_d2n );
        SET_L3_INITIATED( p_d2n );
        ESTABLISH_DATA_LINK( p_d2n );
        return TRUE;        
    case E_DL_RELEASE_REQ:
        d2n_disconnect( p_d2n );
        return TRUE;        
    case E_DL_DATA_REQ:
        ASSERT( p_param != NULL );
        return PUT_IN_IQUEUE( p_d2n, p_param );
    case E_T200:
        if ( p_d2n->rep_ctr )    /* N200 */
        {
            p_d2n->rep_ctr--;
            TRANSMIT_ENQUIRY( p_d2n );
        }
        else
        {
            MDL_ERROR_IND( p_d2n, ERR_I_STATUS_INQ );
            CLR_L3_INITIATED( p_d2n );
            ESTABLISH_DATA_LINK( p_d2n );
        }
        return TRUE;        
#if !defined(LAPB) /* FIXME */ 
    case E_MDL_REMOVE_REQ:
        d2n_remove_tei( p_d2n );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 );
        return TRUE;        
#endif
#if ISIMPL( PERSISTENT_DEACT )
    case E_PERSISTENT_DEACTIVATION:
        DISCARD_I_QUEUE( p_d2n );
        DISCARD_UI_QUEUE( p_d2n );
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        STOP_TIMER( T200_ID, p_d2n );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_1 );
        return TRUE;        
#endif
    case E_FRM_SABME:
    {   
        ASSERT( p_frm_data != NULL );
        CLR_EXCEPTION_CONDITION( p_d2n );
        MDL_ERROR_IND( p_d2n, ERR_F_SABME_FRM );
        if ( p_d2n->vs != p_d2n->va )   /* frames in  */
        {
            DISCARD_I_QUEUE( p_d2n );
            D2L_ESTABLISH_IND( p_d2n );
        }
        /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
        START_TIMER( T203_ID, p_d2n );
        p_d2n->vs = p_d2n->va = p_d2n->vr = 0;
        SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
        d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
        return TRUE;
    }        
    case E_FRM_DISC:
    {   
        ASSERT( p_frm_data != NULL );
        CLR_EXCEPTION_CONDITION( p_d2n );
        DISCARD_I_QUEUE( p_d2n );
        STOP_TIMER( T200_ID, p_d2n );
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_1 );
        d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
        return TRUE;
    }    
#if ISIMPL( NONESS_EVENTS )
    case E_FRM_UA:
        ASSERT( p_frm_data != NULL );
        if ( p_frm_data->ctrl.pf == 1 ) 
        {
            MDL_ERROR_IND( p_d2n, ERR_C_UA_FRM_F1 );
        }
        else 
        {
            MDL_ERROR_IND( p_d2n, ERR_D_UA_FRM_F0 );
        }
        return TRUE;
#endif
    case E_FRM_DM:
    {   
        ASSERT( p_frm_data != NULL );
        CLR_EXCEPTION_CONDITION( p_d2n );
        if ( p_frm_data->ctrl.pf )
        {
            MDL_ERROR_IND( p_d2n, ERR_B_DM_FRM_F1 );
        }
        else    
        {
            MDL_ERROR_IND( p_d2n, ERR_E_DM_FRM_F0 );
        }
        CLR_L3_INITIATED( p_d2n );
        ESTABLISH_DATA_LINK( p_d2n );
        return TRUE;
    }
#if ISIMPL( OWN_REC_BUSY )
    case E_CLR_OWN_REC_BUSY:
    case E_SET_OWN_REC_BUSY:
        STOP( "Invalid event in state TIMER_RECOVERY " );
        return FALSE;
#endif
    case E_FRM_RNR:
    case E_FRM_RR:
    case E_FRM_REJ:
    {   
        ASSERT( p_frm_data != NULL );

        if ( event_no == E_FRM_RNR )
        {
            SET_PEER_REC_BUSY( p_d2n );
        }
        else
        {
            CLR_PEER_REC_BUSY( p_d2n );
        }
        /* handle enquiry response */
        if ( p_frm_data->cr == REMOTE_CMD && p_frm_data->ctrl.pf == 1 )
        {
            ENQUIRY_RSP( p_d2n );
        }
        if ( is_nr_valid( p_d2n, p_frm_data->ctrl.nr ))
        { /* nr valid ! */
            if ( event_no != E_FRM_REJ && p_frm_data->ctrl.nr != p_d2n->va )
            { /* actually ackn. a frame */
                REMOVE_FROM_IQUEUE( p_d2n );
            }
            /* T200 handling, see 5.6.3.2. */
            if ( event_no == E_FRM_RNR )
            {   
                p_d2n->va = p_frm_data->ctrl.nr;
                if ( p_frm_data->cr == REMOTE_RSP && p_frm_data->ctrl.pf == 1 )
                {
                    START_TIMER( T200_ID, p_d2n );
                    /* p_d2n->vs = p_frm_data->ctrl.nr; */
                    INVOKE_RETRANSMISSION( p_d2n, p_frm_data->ctrl.nr );               
                    SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
                }
            }
            else if ( event_no == E_FRM_RR ) 
            {
                p_d2n->va = p_frm_data->ctrl.nr;
                if ( p_frm_data->cr == REMOTE_RSP && p_frm_data->ctrl.pf == 1 )
                {
                    /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
                    START_TIMER( T203_ID, p_d2n );
                    p_d2n->vs = p_frm_data->ctrl.nr;
                    SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
                    { 
                        struct _kanal_transfer *p_data;

                        p_d2n->retrans_pending = FALSE;
                        p_data = queue_get_pending( &p_d2n->iqueue );
                        if ( p_data != NULL )
                        {
                            CLR_ACKN_PENDING( p_d2n );
                            START_TIMER( T200_ID, p_d2n );
                            d2n_send_frm( p_d2n, FRM_I, LOCAL_CMD, 0, p_data );
                            INCR_MOD_127( p_d2n->vs );
                        }    
                    }                      
                }
            }
            else if ( event_no == E_FRM_REJ ) 
            {
                if ( p_frm_data->cr == REMOTE_RSP && p_frm_data->ctrl.pf == 1 )
                {
                    /*--- STOP_TIMER( T200_ID, p_d2n ); ---*/
                    /*--- START_TIMER( T203_ID, p_d2n ); ---*/
                    SET_STATE( p_d2n->state, MULTIPLE_FRAME_ESTABLISHED );
                    INVOKE_RETRANSMISSION( p_d2n, p_frm_data->ctrl.nr );
                }
                else
                {
                    if ( p_frm_data->ctrl.nr != p_d2n->va )
                    { /* actually ackn. a frame */
                        REMOVE_FROM_IQUEUE( p_d2n );
                    }
                }    
                p_d2n->va = p_frm_data->ctrl.nr;
            }
        }
        else    
        {   /* common to all S-frames */
            NR_ERROR_RECOVERY( p_d2n ); /* contains T203, T200, N200, MDL_ERROR_IND handling */
        }
        return TRUE;
    }    
#if ISIMPL( FRM_FRMR_RSP_RX )
    case E_FRM_FRMR:
    {   
        MDL_ERROR_IND( p_d2n, ERR_K_FRMR_RESP );
        CLR_L3_INITIATED( p_d2n );
        ESTABLISH_DATA_LINK( p_d2n );
        return TRUE;
    }
#endif
    case E_FRM_I:
    {   
        ASSERT( p_frm_data != NULL );

#if ISIMPL( OWN_REC_BUSY )
        if ( p_d2n->own_rec_busy  && p_frm_data->ctrl.pf == 1 )
        {
            d2n_send_frm( p_d2n, FRM_RNR, LOCAL_RSP, 1, NULL );
        }
        else
#endif
        {
            /* check NS */
            if ( p_frm_data->ctrl.ns != p_d2n->vr )
            {
                TRACE_LAPD_EXCEPT(( "SEQUENCE ERROR: NS != VR" ));
#if defined(LAPB) && ISIMPL(FRM_FRMR_RSP_TX)
                p_frm_data->frmr_info_data.w = 1;
                d2n_send_frmr( p_d2n, p_frm_data );
#endif
                if ( IS_REJ_EXCEPT( p_d2n ))
                {
                    if ( p_frm_data->ctrl.pf )
                    {
                        d2n_send_frm( p_d2n, FRM_RR, LOCAL_RSP, 1, NULL );
                    }
                }
                else
                {
                    SET_REJ_EXCEPT( p_d2n );
                    d2n_send_frm( p_d2n, FRM_REJ, LOCAL_RSP, p_frm_data->ctrl.pf, NULL );
                    CLR_ACKN_PENDING( p_d2n );
                }
            }
            else
            {
                CLR_REJ_EXCEPT( p_d2n );
                INCR_MOD_127( p_d2n->vr );
                if ( p_frm_data->p_transfer->Header.DataLength > 0 )
                {   
                    DL_DATA_IND_DELAYED( p_d2n, p_frm_data );
                }    
                if ( p_frm_data->ctrl.pf == 0 )
                {
                    if ( ! IS_ACKN_PENDING( p_d2n ))
                    {
                        SET_ACKN_PENDING( p_d2n );
                    }
                }
                else
                {
                    d2n_send_frm( p_d2n, FRM_RR, LOCAL_RSP, 1, NULL );
                    CLR_ACKN_PENDING( p_d2n );
                }
            }
        }
        if ( is_nr_valid( p_d2n, p_frm_data->ctrl.nr ))
        {
            if ( p_frm_data->ctrl.nr != p_d2n->va )
            { /* actually ackn. a frame */
                REMOVE_FROM_IQUEUE( p_d2n );
            }
            p_d2n->va = p_frm_data->ctrl.nr;
        }
        else
        {
            NR_ERROR_RECOVERY( p_d2n );
        }
        return TRUE;
    }
    default:
        return FALSE;
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DECLARE_STATE_HDLR( AWAITING_RELEASE )
{
	ASSERT( HAS_STATE( AWAITING_RELEASE ));

	if ( event_no & E_CLASS_FRM )
	{
		ASSERT( p_param != NULL );

		switch ( event_no )
		{
#if ISIMPL( NONESS_EVENTS )
		case E_FRM_SABME:
 			d2n_send_frm( p_d2n, FRM_DM, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
			return TRUE;
#endif
#if ISIMPL( NONESS_EVENTS )
		case E_FRM_DISC:
			d2n_send_frm( p_d2n, FRM_UA, LOCAL_RSP, (( s_frm_data * ) p_param )->ctrl.pf, NULL );
			return TRUE;
#endif
		case E_FRM_DM:
		case E_FRM_UA:
			if ( (( s_frm_data * ) p_param )->ctrl.pf )
			{
				STOP_TIMER( T200_ID, p_d2n );
				SET_STATE( p_d2n->state, TEI_ASSIGNED );
                D2L_RELEASE_CNF( p_d2n );
			}
			else
			{
				if ( event_no == E_FRM_UA ) 
                    MDL_ERROR_IND( p_d2n, ERR_D_UA_FRM_F0 );
			}
			return TRUE;
        default:
            break;
		}
        return FALSE;
	}
#if !defined(LAPB) /* FIXME */ 
#if ISIMPL( NONESS_EVENTS )
	else if ( event_no & E_CLASS_MDL )
	{
        switch ( event_no )
        {
        case E_MDL_REMOVE_REQ:
            d2n_remove_tei( p_d2n );
            D2L_RELEASE_CNF( p_d2n );
            return TRUE;
        default:
            break;
        }    
        return FALSE;
	}
#endif    
#endif
#if ISIMPL( TIMER )
	else if ( event_no & E_CLASS_TIMER )
	{
		switch ( event_no )
		{
		case E_T200:
            if ( p_d2n->rep_ctr )
            {
                p_d2n->rep_ctr--;
                START_TIMER( T200_ID, p_d2n );
                d2n_send_frm( p_d2n, FRM_DISC, LOCAL_CMD, 1, NULL );
            }
            else
            {
                MDL_ERROR_IND( p_d2n, ERR_H_DISC_FRM );
                D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 ); 
                SET_STATE( p_d2n->state, TEI_ASSIGNED );
            }
			return TRUE;
        default:
            break;
		}
        return FALSE;
	}
#endif
#if !defined( NDEBUG )
    else 
    {
        /*--- STOP(("invalid event ..." )); ---*/
    }    
#endif    
    return FALSE;
}
