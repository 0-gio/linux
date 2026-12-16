/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2n.c 1.13 2006/07/25 13:39:07Z strevisany Exp $

    $Id: d2n.c 1.13 2006/07/25 13:39:07Z strevisany Exp $

    $Log: d2n.c $
    Revision 1.13  2006/07/25 13:39:07Z  strevisany
    Revision 1.12  2006/06/07 11:14:27Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.11  2006/06/02 08:12:17Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.9  2006/02/16 18:00:33Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.8  2005/10/28 09:24:29Z  strevisany
    Revision 1.7  2005/10/20 12:18:11Z  strevisany
    Revision 1.6  2005/07/11 12:01:03Z  strevisany
    Revision 1.5  2005/06/29 08:38:46Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/06/21 13:53:44Z  strevisany
    Revision 1.3  2005/04/25 06:43:33Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/21 15:10:24Z  broesicke
    SVN Abgleich
    Revision 1.1  2005/03/17 09:49:27Z  broesicke
    Initial revision
    Revision 1.5  2005/03/16 06:52:35Z  broesicke
    tei check
    Revision 1.4  2005/03/08 16:55:11Z  strevisany
    Revision 1.3  2005/02/10 10:44:39Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.21  2005/01/24 08:56:53Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.20  2004/12/22 07:47:43Z  broesicke
    LAPB
    Revision 1.19  2004/12/10 11:45:36Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.18  2004/11/18 14:14:10Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.17  2004/11/18 07:15:03Z  broesicke
    Revision 1.16  2004/11/08 13:06:39Z  broesicke
    CMD/RSP geändert (LOCAL_.../REMOTE_...)
    Revision 1.15  2004/11/05 10:29:44Z  broesicke
    Revision 1.14  2004/10/29 09:26:26Z  broesicke
    network side, TEI verify
    Revision 1.13  2004/10/21 09:55:14Z  broesicke
    Revision 1.12  2004/10/20 12:38:06Z  broesicke
    Revision 1.11  2004/10/01 11:36:25Z  broesicke
    Revision 1.10  2004/09/01 08:27:19Z  broesicke
    Revision 1.9  2004/07/23 08:57:25Z  broesicke
    Revision 1.8  2004/06/17 08:29:10Z  broesicke
    Revision 1.7  2004/06/07 11:32:51Z  broesicke
    Revision 1.6  2004/06/03 10:49:16Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.5  2004/06/02 07:44:15Z  broesicke
    Revision 1.4  2004/06/01 11:49:32Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.3  2004/05/28 12:30:50Z  broesicke
    Revision 1.2  2004/05/26 11:20:19Z  broesicke
    Revision 1.1  2004/05/24 08:35:58Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/*
 * handle single instances of D2L
*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "frmcodec.h"
#include "d2n.h"
#include "d2l_sysi.h"
#include "lm.h"
#include "lme_tei.h"
#include "eventhdl.h"
#include "d1_intf.h"
#include "d2l_d1.h"
#include "d2_error.h"
#include "d2_debug.h"

/* set frm -> to event typ */
#define DECLARE_EVENT_TABLE(frm_type)  \
	{ frm_type, E_##frm_type }

const struct _frm_event_table
{
	e_frm_types frm_type;
	e_event_no    event_no;
}
frm_event_table[] =
{
	DECLARE_EVENT_TABLE( FRM_I ),
	DECLARE_EVENT_TABLE( FRM_RR ),
	DECLARE_EVENT_TABLE( FRM_RNR ),
	DECLARE_EVENT_TABLE( FRM_REJ ),
	DECLARE_EVENT_TABLE( FRM_SABME ),
	DECLARE_EVENT_TABLE( FRM_DM ),
#if !defined(LAPB)            
	DECLARE_EVENT_TABLE( FRM_UI ),
#endif
	DECLARE_EVENT_TABLE( FRM_DISC ),
	DECLARE_EVENT_TABLE( FRM_UA ),
#if ISIMPL( FRM_FRMR_RSP_TX ) || ISIMPL( FRM_FRMR_RSP_RX )
	DECLARE_EVENT_TABLE( FRM_FRMR ),
#endif    
#if ISIMPL( FRM_XID )
	DECLARE_EVENT_TABLE( FRM_XID ),
#endif    

	{(e_frm_types) EOT, (e_event_no) EOT }
};
/*-------------------------------------------------------------------------------------*\
 * converts type of received frame to event handled in event_hdlr
\*-------------------------------------------------------------------------------------*/
e_event_no get_frm_event( e_frm_types frm_type )
{
	DWORD i;

	i = 0;
	do
	{
		if ( frm_event_table[i].frm_type == frm_type )
			return frm_event_table[i].event_no;
		i++;
	} while( frm_event_table[i].frm_type  != EOT );

	return E_INVALID;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2n_init( s_d2n *p_d2n, D2_HANDLE handle, s_d3_callbacks *p_d3_callbacks )
{
    ASSERT( p_d3_callbacks != NULL );

#if defined(LAPB)
	SET_STATE(p_d2n->state, TEI_ASSIGNED );
    p_d2n->tei = LOCAL_ADDR;
#else    
	SET_STATE(p_d2n->state, TEI_NOT_ASSIGNED );
    p_d2n->tei = TEI_UNASSIGNED;
#endif
	p_d2n->handle = handle;

    p_d2n->p_d3_data_ind = NULL;

    if ( FALSE == queue_create( &p_d2n->iqueue, IQUEUE_SIZE ))
    {
        STOP(( "Creating IQUEUE failed " ));
        return FALSE;
    }    
    DBG( DID_TRC, ( "IQUEUE created" ));

#if ISIMPL( UI_DATA_REQ )
    p_d2n->p_d3_ui_data = NULL;
#endif    

    d2n_reset_on_MFE( p_d2n );

#if ISIMPL( TIMER )
    timer_init( &p_d2n->timer );
    p_d2n->sema_events_running = 0;
    p_d2n->pending_timer_event = E_INVALID; 
#endif
#if !defined(LAPB)    
    p_d2n->tei_check_pending = FALSE;
#if defined(D2L_NT) 
    p_d2n->tei_check_rsps[0] = 0; 
    p_d2n->tei_check_rsps[1] = 0; 
    p_d2n->tei_birth = 0;
#elif ISIMPL(TEI_VERIFY)
    p_d2n->tei_check_cnt = 0;     
    timer_init( &p_d2n->tei_check_timer );
#endif
#endif    
    p_d2n->d3_callbacks = *p_d3_callbacks;
#if defined(LAPB)    
    p_d2n->exp_f1 = FALSE;
    p_d2n->frmr_pending = FALSE;
#endif

	return TRUE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void d2n_deinit( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );
    queue_remove( &p_d2n->iqueue );
    DBG( DID_TRC, ( "IQUEUE removed" ));
	return ;
}
#endif

/*-------------------------------------------------------------------------------------*\
 * description: resest vars, always on state change to MULTIPLE_FRAME_ESTABLISHED
\*-------------------------------------------------------------------------------------*/
void d2n_reset_on_MFE( s_d2n *p_d2n )
{
	p_d2n->va = 0;
	p_d2n->vr = 0;
	p_d2n->vs = 0;

    SET_REP_CTR( p_d2n, 1 ); 

#if !defined(LAPB)    
	p_d2n->tei_assign_data.ref_no = 0;
#endif    

	p_d2n->peer_rec_busy = FALSE;				/* peer not busy */
#if ISIMPL( OWN_REC_BUSY )    
	p_d2n->own_rec_busy = FALSE;				/* onwn rec. not busy */
#endif    
	p_d2n->rej_exception = FALSE;

    p_d2n->ackn_pending = FALSE;
    p_d2n->retrans_pending = FALSE;
    p_d2n->sfrm_rsp_pending = FALSE;

	return;
}
/*-------------------------------------------------------------------------------------*\
 * description: setup frame data according to type of msg and state in d2n
 *		!!! no changes to ns, nr are made
\*-------------------------------------------------------------------------------------*/
BOOL d2n_send_frm( s_d2n *p_d2n, e_frm_types frm_type, e_cr_bit_value cr, DWORD pf, struct _kanal_transfer *p_transfer )
{
	s_frm_data frm_data;
    DWORD header_len = 0;

	ASSERT( p_d2n != NULL );

    /* init frame data */
    frm_data.sapi = S_SAPI;
    frm_data.tei = BYTE_7( p_d2n->tei );
    frm_data.ctrl.frm_type = frm_type;
    frm_data.ctrl.nr = INVALID;
    frm_data.ctrl.ns = INVALID;
    frm_data.ctrl.pf = pf;
    frm_data.p_transfer = NULL;
    frm_data.frm_error = FRM_ERR_VALID;
    frm_data.cr = LOCAL_CMD;

    switch ( frm_type )
    {
    case FRM_I:
        frm_data.ctrl.ns = p_d2n->vs & 0x7F;
        frm_data.ctrl.nr = p_d2n->vr & 0x7F;
        ASSERT( p_transfer != NULL );
        ASSERT( p_transfer->Header.DataLength > 0 );
        if ( p_transfer->Header.DataLength == 0 )
        {
            return FALSE;
        }
        Transfer_Link( p_transfer );
        break;
#if ISIMPL( UI_DATA_REQ )
    case FRM_UI:
        frm_data.ctrl.pf = 0;
        ASSERT( p_transfer != NULL );
        ASSERT( p_transfer->Header.DataLength > 0 );
        if ( p_transfer->Header.DataLength == 0 )
        {
            return FALSE;
        }
        break; 
#endif        
    case FRM_RR:
    case FRM_RNR:
    case FRM_REJ:
        frm_data.ctrl.nr = p_d2n->vr & 0x7F;
        frm_data.cr = cr;
        header_len = 4;
        break;

    case FRM_SABME:
    case FRM_DISC:
        ASSERT( cr == LOCAL_CMD );
        header_len = 3;
        break;
    case FRM_DM:
    case FRM_UA:
#if defined(LAPB)
#if ISIMPL( FRM_FRMR_RSP_TX )
    case FRM_FRMR:
#endif    
#endif
        ASSERT( cr == LOCAL_RSP );
        frm_data.cr = LOCAL_RSP;
        header_len = 3;
        break;
#if ISIMPL( FRM_XID )
    case FRM_XID:
        frm_data.cr = cr;
        header_len = 3;
        break;
#endif        
    default:
        STOP( "invalid frame tpye " );
    }

    /* for all frames but I / UI a transfer buffer must be allocated */
    if ( p_transfer == NULL )
    {
        p_transfer = alloc_transfer_buf( );
        if ( p_transfer == NULL ) 
        {
            D2L_SYSTEM_ERROR( ERR_MEMORY_ALLOCATION, 0, 0 );
            return FALSE; 
        }
        ASSERT( header_len == 3 || header_len == 4 );
        /* length is set including later inserted header */
        p_transfer->Header.DataLength = ( unsigned int ) header_len;
    }
    frm_data.p_transfer = p_transfer;

#if defined(LAPB)    
    if (( frm_data.cr == LOCAL_CMD ) && ( frm_data.ctrl.pf == 1 ))
        p_d2n->exp_f1 = TRUE;
#endif    

    if ( NULL ==  p_d2n->p_parent )
    {
        ASSERT( 0 );
        return FALSE;
    }
    return send_frm_data( p_d2n->p_parent, &frm_data );
}
#if defined(LAPB)
#if ISIMPL( FRM_FRMR_RSP_TX )
/*-------------------------------------------------------------------------------------*\
 * description: sending of FRMR
 * parameter:   ptr to frm data struct of bad frame received
 * return:
\*-------------------------------------------------------------------------------------*/
BOOL d2n_send_frmr( s_d2n *p_d2n, s_frm_data *p_bad_frm_data )
{
	s_frm_data frm_data;
    struct _kanal_transfer *p_transfer = NULL;

	ASSERT( p_d2n != NULL );
	ASSERT( p_bad_frm_data != NULL );

	/* init frame data */
	frm_data.sapi = S_SAPI;
	frm_data.tei = REMOTE_ADDR;
	frm_data.ctrl.frm_type = FRM_FRMR;
	frm_data.ctrl.nr = INVALID;
	frm_data.ctrl.ns = INVALID;
	frm_data.ctrl.pf = p_bad_frm_data->ctrl.pf;
	frm_data.p_transfer = NULL;
	frm_data.frm_error = FRM_ERR_VALID;
    frm_data.cr = LOCAL_RSP;

	/* if bad frame was response ( == 1 )  set to 1 */
	frm_data.cr = !p_bad_frm_data->cr;

    p_transfer = alloc_transfer_buf( );
    if ( p_transfer == NULL ) 
    {
        D2L_SYSTEM_ERROR( ERR_MEMORY_ALLOCATION, 0, 0 );
        return FALSE; 
    }
    p_transfer->Header.DataLength = 4 + 5;  /* 4 byte header + 5 byte info  */
    frmr_info_coder( &p_transfer->Data[4], &p_bad_frm_data->frmr_info_data );
    frm_data.p_transfer = p_transfer;

    return send_frm_data( p_d2n->p_parent, &frm_data );
}
#endif
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_invoke_retransmission( s_d2n *p_d2n, DWORD nr )
{
    ASSERT( p_d2n != NULL );

    DBG( DID_INF, ( "invoke retransmission: vs=%d, va=%d, vr=%d", p_d2n->vs, p_d2n->va, p_d2n->vr ));  
    START_TIMER( T203_ID, p_d2n );
    while ( p_d2n->vs != nr )
    {
        DECR_MOD_127( p_d2n->vs );
        queue_backstep( &p_d2n->iqueue );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_establish_data_link( s_d2n *p_d2n )
{
	ASSERT( p_d2n != NULL );

    DBG( DID_TRC, ( "ESTABLISH_DATA_LINK"));
    SET_REP_CTR( p_d2n, N200 ); 
	CLR_EXCEPTION_CONDITION( p_d2n );
    /*--- STOP_TIMER( T203_ID, p_d2n ); ---*/
	START_TIMER( T200_ID, p_d2n );
    SET_STATE( p_d2n->state, AWAITING_ESTABLISHMENT );
    d2n_send_frm( p_d2n, FRM_SABME, LOCAL_CMD, 1, NULL );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_transmit_enquiry( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

#if ISIMPL( OWN_REC_BUSY )    
    if  ( p_d2n->own_rec_busy )
    {
        d2n_send_frm( p_d2n, FRM_RNR, LOCAL_CMD, 1, NULL );
    }
    else
#endif        
    {
        d2n_send_frm( p_d2n, FRM_RR, LOCAL_CMD, 1, NULL );
    }
    p_d2n->sfrm_rsp_pending = TRUE;  /* response pending */

    CLR_ACKN_PENDING( p_d2n );
    START_TIMER( T200_ID, p_d2n );
}
/*-------------------------------------------------------------------------------------*\
 * description: answer to the RR-cmd from peer
\*-------------------------------------------------------------------------------------*/
void d2n_enquiry_response( s_d2n *p_d2n )
{
	ASSERT( p_d2n != NULL );

#if ISIMPL( OWN_REC_BUSY )    
	if  ( p_d2n->own_rec_busy )
	{
 		d2n_send_frm( p_d2n, FRM_RNR, LOCAL_RSP, 1, NULL );
	}
	else
#endif        
	{
 		d2n_send_frm( p_d2n, FRM_RR, LOCAL_RSP, 1, NULL );
	}
    CLR_ACKN_PENDING( p_d2n );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_clear_exception_condition( s_d2n *p_d2n )
{
	ASSERT( p_d2n != NULL );

    CLR_REJ_EXCEPT( p_d2n );
#if ISIMPL( OWN_REC_BUSY )
    p_d2n->own_rec_busy = FALSE;
#endif    
    p_d2n->peer_rec_busy = p_d2n->rej_exception = FALSE;
	p_d2n->ackn_pending = FALSE;
}

#if ISIMPL( TIMER )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2_timer_event( s_d2n *p_d2n, unsigned long event_no )
{
    ASSERT( event_no != (unsigned long)E_INVALID );
    return d2n_event_hdlr( p_d2n, ( e_event_no ) event_no, NULL );
}
#endif

#if ISIMPL( UI_DATA_REQ )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2_enqueue_ui_data( s_d2n *p_d2n, struct _kanal_transfer *p_transf )
{
    ASSERT( p_d2n != NULL );
    ASSERT( p_transf != NULL );
    ASSERT( p_d2n->p_d3_ui_data == NULL );  
    ASSERT( p_transf->Header.DataLength <= N201 ); 

    if ( p_d2n->p_d3_ui_data != NULL )
    {
          DBG( DID_WAR, ( "UI-QUEUE not emtpy" )); 
          return;
    }

    TRACE_BUF( "data into UI-QUEUE", DEBUG_LEVEL_TRACE, p_transf->Data, ( unsigned int ) p_transf->Header.DataLength );

    p_d2n->p_d3_ui_data = p_transf;

    return;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_disconnect( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );
#if ISIMPL( TIMER )    
    ASSERT( HAS_STATE( MULTIPLE_FRAME_ESTABLISHED )|| HAS_STATE( TIMER_RECOVERY ));
#else    
    ASSERT( HAS_STATE( MULTIPLE_FRAME_ESTABLISHED ));
#endif            

    DISCARD_I_QUEUE( p_d2n );
    SET_REP_CTR( p_d2n, N200 ); 
    /*--- STOP_TIMER( T203_ID, p_d2n ); ---*/
    START_TIMER( T200_ID, p_d2n );
    SET_STATE( p_d2n->state, AWAITING_RELEASE )
    d2n_send_frm( p_d2n, FRM_DISC, LOCAL_CMD, 1, NULL );

}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_nr_err_recovery( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );
    TRACE_LAPD_EXCEPT(( "NR_ERR_RECOVERY" ));
    CLR_L3_INITIATED( p_d2n );
    MDL_ERROR_IND( p_d2n, ERR_J_NR );
    ESTABLISH_DATA_LINK( p_d2n );

}
#if !defined(LAPB)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_remove_tei( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

    DISCARD_I_QUEUE( p_d2n );
    DISCARD_UI_QUEUE( p_d2n );
#if ( REASSIGN_ON_REMOVE_TEI == ON ) && ISIMPL( TEI_ASSIGN_AWAITING ) /* FIXME: hier ggf. an FIX_TEI anpassen*/ 
    {
    SET_STATE( p_d2n->state, TEI_ASSIGN_AWAITING );
    p_d2n->tei = TEI_UNASSIGNED;
#if defined(D2L_NT)
    tei_check_cancel( p_d2n );
#elif ISIMPL(TEI_VERIFY)
    tei_verify_cancel( p_d2n );
#endif        
    START_TIMER( T202_ID, p_d2n );
    SET_REP_CTR( p_d2n, N202 ); 
    p_d2n->tei_assign_data.ref_no = get_random_word( );
    tei_send_msg( p_d2n->p_parent, TEI_MSG_REQUEST, p_d2n->tei_assign_data.ref_no, NULL );
    /* return;  */
    }
    
#else

#if ISIMPL( FIX_TEI ) && defined(D2L_NT)
    if ( IS_FIX_TEI( p_d2n->tei ) || ( p_d2n->tei == FIX_TEI_UNASSIGNED ))
    {   
        DBG( DID_WAR, ( "d2n_remove_tei: FIX-TEI ignored" )); 
        SET_STATE( p_d2n->state, TEI_ASSIGNED );
        p_d2n->tei = FIX_TEI_UNASSIGNED;   /* wird initial mit  FIX_TEI_UNASSIGNED belegt, durch 1. SABME Zuordnung der angef. TEI */
    }
    else 
#endif    
    {    
        /* steht so in der spec aber K1197 erwartet Neuanforderung einer TEI */
        SET_STATE( p_d2n->state, TEI_NOT_ASSIGNED );
        p_d2n->tei = TEI_UNASSIGNED;
    }
#endif
    STOP_TIMER( T200_ID, p_d2n );
    STOP_TIMER( T203_ID, p_d2n );    
#if defined(D2L_NT)
    tei_check_cancel( p_d2n);
#elif ISIMPL(TEI_VERIFY)
    tei_verify_cancel( p_d2n );
#endif        
    D2L_TEI_CHANGED( p_d2n, INVALID );
    D2L_RELEASE_IND( p_d2n, REL_REASON_LAYER_2 ); 
    return;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2n_reset( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

    DBG( DID_TRC, ( "D2N reset(%s)", db_get_state_name( p_d2n->state )));
    
#if defined(D2L_NT) && !defined(LAPB)
    if ( ! HAS_STATE( TEI_NOT_ASSIGNED ))
        tei_send_remove( p_d2n->p_parent, ( BYTE ) p_d2n->tei );              /* remove TEI at peer side */ 
#endif    

#if defined(LAPB)
	SET_STATE(p_d2n->state, TEI_ASSIGNED );
#else    
	SET_STATE(p_d2n->state, TEI_NOT_ASSIGNED );
#endif

    p_d2n->tei = TEI_UNASSIGNED;
#if !defined(LAPB)
#if defined(D2L_NT)
    tei_check_cancel( p_d2n );
#elif ISIMPL(TEI_VERIFY)
    tei_verify_cancel( p_d2n );
#endif        
#endif
    p_d2n->p_d3_data_ind = NULL;
    DISCARD_I_QUEUE( p_d2n );

#if ISIMPL( UI_DATA_REQ )
    DISCARD_UI_QUEUE( p_d2n );
#endif    

    d2n_reset_on_MFE( p_d2n );

#if ISIMPL( TIMER )
    timer_init( &p_d2n->timer );
    p_d2n->sema_events_running = 0;
    p_d2n->pending_timer_event = E_INVALID; 
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2n_is_connected( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

    return  ( HAS_STATE( AWAITING_RELEASE )) ||
            ( HAS_STATE( MULTIPLE_FRAME_ESTABLISHED )) 
#if ISIMPL( TIMER )
            || ( HAS_STATE( TIMER_RECOVERY ))
#endif    
            ;
}
#if defined(D2L_NT)
/*-------------------------------------------------------------------------------------*\
 * for network side every d2n inststance has TEI handle ( == index in gobal management structure ) + 64 ( first auto TEI )
\*-------------------------------------------------------------------------------------*/
BYTE d2n_net_get_auto_tei( s_d2n *p_d2n )
{
     return ( BYTE ) ( p_d2n->handle + 64 );
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL is_nr_valid( s_d2n *p_d2n, DWORD nr )
{
    DBG( DID_TRC, ( "is_nr_valid: VS = %d, VA = %d, NR = %d", p_d2n->vs, p_d2n->va, nr ));

    /* vs overflow ? */
    if ( p_d2n->vs < p_d2n->va ) 
    {
        return TRUE;
    }
    else
    {
        if ( p_d2n->va > nr || p_d2n->vs < nr )
        {   
            TRACE_LAPD_EXCEPT(( "invalid NR" ));
            return FALSE;
        }
    }
    return TRUE;
}
