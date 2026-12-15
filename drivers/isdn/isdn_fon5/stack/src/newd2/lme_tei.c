/*--------------------------------------------------------------------------------------*\



    $Log: lme_tei.c $
    Revision 1.14  2006/10/16 11:25:24Z  broesicke
    Revision 1.13  2006/06/07 11:14:28Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.12  2006/06/06 10:43:34Z  strevisany
    Revision 1.11  2006/06/02 11:50:34Z  broesicke
    Revision 1.10  2006/06/02 08:12:21Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.9  2005/08/25 07:36:31Z  strevisany
    Revision 1.8  2005/07/11 12:01:06Z  strevisany
    Revision 1.7  2005/06/29 08:38:48Z  broesicke
    SVN-Abgleich
    Revision 1.6  2005/04/29 13:50:45Z  broesicke
    Bugfix
    Revision 1.5  2005/04/25 06:43:36Z  strevisany
    - CR/LF abgeglichen
    Revision 1.4  2005/03/21 15:10:25Z  broesicke
    SVN Abgleich
    Revision 1.3  2005/03/18 11:33:25Z  broesicke
    TEI-REMOVE initial und bei invalid TEI
    Revision 1.2  2005/03/18 07:59:12Z  strevisany
    Revision 1.1  2005/03/17 09:49:30Z  broesicke
    Initial revision
    Revision 1.5  2005/03/16 06:55:15Z  broesicke
    tei check
    Revision 1.4  2005/03/10 17:06:24Z  strevisany
    Revision 1.3  2005/03/08 16:55:13Z  strevisany
    Revision 1.2  2005/02/10 10:12:03Z  MPlein
    Neu von Bernd/Nils
    Revision 1.22  2005/01/24 09:15:36Z  broesicke
    Revision 1.21  2005/01/24 08:56:54Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.20  2004/12/22 07:58:02Z  broesicke
    Revision 1.19  2004/12/22 07:47:45Z  broesicke
    LAPB
    Revision 1.18  2004/12/10 11:45:58Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.17  2004/11/18 14:14:14Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.16  2004/11/18 07:15:06Z  broesicke
    Revision 1.15  2004/11/10 14:30:22Z  broesicke
    Revision 1.14  2004/11/08 13:06:40Z  broesicke
    CMD/RSP geändert (LOCAL_.../REMOTE_...)
    Revision 1.13  2004/10/29 09:26:30Z  broesicke
    network side, TEI verify
    Revision 1.12  2004/10/20 13:51:34Z  strevisany
    Revision 1.11  2004/09/01 08:42:04Z  broesicke
    Revision 1.10  2004/09/01 08:27:20Z  broesicke
    Revision 1.9  2004/08/26 08:21:19Z  broesicke
    Revision 1.8  2004/07/26 14:37:11Z  broesicke
    Revision 1.7  2004/06/03 10:49:18Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.6  2004/06/02 07:44:16Z  broesicke
    Revision 1.5  2004/06/01 11:49:34Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.4  2004/05/25 11:44:24Z  broesicke
    Revision 1.3  2004/05/25 11:30:25Z  broesicke
    Revision 1.2  2004/05/25 11:25:45Z  ugillieron
    Revision 1.1  2004/05/24 08:36:04Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/**************************************************************************************\
 *
 * TEI handling: coding/decoding messg., finding D2 inst. by TEI, calling event_hdlr for
 *               TEI actions ( REMOVE, ASSIGN, ... )
 *
\**************************************************************************************/

#include "ext.h"
#if !defined(C_PASSIV)
#include "clock.h"
#endif
#include "impl_def.h"
#include "zugriff.h"
#include "x75.h"
#include "d2l.h"
#include "frmcodec.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "d1_intf.h"
#include "d2l_d1.h"
#include "d2l_sysi.h"
#include "d2_error.h"
#include "lower.h"
#include "d2_debug.h"
#include "lme_tei.h"

#if defined(D2L_NT)
static void lme_tei_check_rsp( ctrlr_mgmt_t *p_ctrlr, BYTE tei  );
#endif

/*-------------------------------------------------------------------------------------*\
 * description: parsing of incomming frame for tei management
 * parameter:   pointer to info in UI frame
 * return:		TRUE if successfull parsed
\*-------------------------------------------------------------------------------------*/
INLINE static BOOL tei_msg_parser( BYTE *p_tei_msg_buf, s_tei_msg_data *p_tei_msg_data )
{
	BYTE *p_buf, action_id;
    DWORD i;
    BOOL is_ext = TRUE;

	ASSERT( p_tei_msg_buf );
	ASSERT( p_tei_msg_data );

	p_buf = p_tei_msg_buf;

	p_tei_msg_data->mgmt_id = MGMT_ID_NOT_INITIALIZED;
	p_tei_msg_data->ref_no = (DWORD)INVALID;
	p_tei_msg_data->msg_id = TEI_MSG_INVALID;

	p_tei_msg_data->mgmt_id = *p_buf++;
	if ( p_tei_msg_data->mgmt_id != MGMT_ID )
	{
		p_tei_msg_data->mgmt_id = MGMT_ID_INVALID;
		TRACE_LAPD_EXCEPT(( "TEI handling: MGMT_INVALID" ));
		return FALSE;
	}

	p_tei_msg_data->ref_no = EXTRACT_WORD( p_buf );
    DBG( DID_TRC, ("p_tei_msg_data->ref_no = 0x%X", p_tei_msg_data->ref_no ));
	p_buf += 2;
	p_tei_msg_data->msg_id =  ( e_tei_msg_id ) *p_buf++;
	if ( p_tei_msg_data->msg_id < 1 || p_tei_msg_data->msg_id > 7 )
	{
		p_tei_msg_data->msg_id = TEI_MSG_INVALID;
		TRACE_LAPD_EXCEPT(( "TEI handling: TEI_MSG_INVALID" ));
		return FALSE;
	}
    is_ext = TRUE;
    i = 0;
    while ( is_ext )
    {
        action_id = ( BYTE ) (( *p_buf >> 1 ) & 0x7F );
        if ( *p_buf & 0x1 )
           is_ext = FALSE;
        p_tei_msg_data->action_ids[i].id = ( BYTE ) action_id;
        p_tei_msg_data->action_ids[i].is_ext = is_ext;
        i++;
        if ( i >= MAX_D2N ) 
        {
            DBG( DID_ERR, ("error: MAX_D2N (%d) < i (%d)", MAX_D2N, i ));
            return FALSE;
        }
        p_buf++;
    }

	/* p_tei_msg_data */
	switch( p_tei_msg_data->msg_id )
	{
#if !defined(D2L_NT)
	case TEI_MSG_ASSIGNED:
		if ( p_tei_msg_data->action_ids[0].id < 64 || p_tei_msg_data->action_ids[0].id > 126 )
		{	/* invalid range for Action indicator for this message */
            TRACE_LAPD_EXCEPT(( "TEI handling: TEI_MSG_ASSIGNED, invalid TEI assigned" ));
			return FALSE;
		}
		break;
	case TEI_MSG_DENIED:
		break;
	case TEI_MSG_CHECK_REQUEST:
	case TEI_MSG_REMOVE:
		p_tei_msg_data->ref_no = (DWORD)INVALID; /* no ref. no in these frames */
		break;
#else
    case TEI_MSG_REQUEST:       		/* (user to network) */
		if ( p_tei_msg_data->action_ids[0].id != 127 )
        {
            TRACE_LAPD_EXCEPT(( "TEI handling: invalid TEI_MSG_REQUEST" ));
			return FALSE;
		}
		break;
	case TEI_MSG_CHECK_RESPONSE:		/* (user to network) A = 0 - 126: TEI value in use */
		p_tei_msg_data->ref_no = INVALID;  /* ignored */
        break;
    case TEI_MSG_VERIFY:				/* (user to network) A = 0 - 126: TEI value to be checked */
		p_tei_msg_data->ref_no = INVALID; /* no ref. no in these frames */
        break;
#endif
	default:
		TRACE_LAPD_EXCEPT(( "TEI handling: invalid tei message id" ));
		return FALSE;
	}

	return TRUE;
}

/*-------------------------------------------------------------------------------------*\
 * description: coding of outgoing msg for tei management
 * parameter:   data struct for tei msg, destination buffer
 * return:		bytes in tei msg buffer
\*-------------------------------------------------------------------------------------*/
static DWORD tei_msg_coder( s_tei_msg_data *p_tei_msg_data, BYTE *p_tei_msg_buf )
{
	BYTE *p_buf;
	DWORD len = 0, i;
    BOOL is_ext = TRUE;

    p_buf = p_tei_msg_buf;

	*p_buf++ = p_tei_msg_data->mgmt_id;
    SET_WORD( p_buf, ( USHORT ) p_tei_msg_data->ref_no );
	p_buf += 2;
	*p_buf++ = ( BYTE ) p_tei_msg_data->msg_id;

    len = 4;

    is_ext = TRUE;
    i = 0;
    while ( is_ext )
    {
        len++;
        *p_buf = p_tei_msg_data->action_ids[i].id << 1;
        if ( p_tei_msg_data->action_ids[i].is_ext )
            *p_buf &= ~0x1;
        else
        {
            *p_buf |= 0x1;
            break;
        }
        p_buf++;
        i++;
        ASSERT( i < MAX_D2N );
    }
	return len;
}

#if defined(D2L_NT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static s_d2n *lm_get_free_d2n( ctrlr_mgmt_t *p_ctrlr )
{
    unsigned i;
    s_d2n *p_d2n;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return NULL;
    }
    for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
    {
        p_d2n = p_ctrlr->d2n[i];
        ASSERT( p_d2n != NULL );
        if ( HAS_STATE( TEI_NOT_ASSIGNED ))
        {
            return p_d2n;
        }
    }
    DBG( DID_ERR, ( "no TEI available ..." ));
    return NULL;
}
#endif /*D2L_NT*/

/*-------------------------------------------------------------------------------------*\
 * description: find an d2l instance which has initiated TEI assignement procedure
 *				by ref_no
 * parameter:
 * return:
\*-------------------------------------------------------------------------------------*/
s_d2n *tei_find_d2n_ref_no( ctrlr_mgmt_t *p_ctrlr, DWORD ref_no )
{
	DWORD   i;
	s_d2n *d2l_found[MAX_D2N];
	DWORD  n = 0;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return NULL;
    }

	for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
	{
		if ( p_ctrlr->d2n[i] != NULL )
		{
	    	if ( p_ctrlr->d2n[i]->tei_assign_data.ref_no == ref_no )
			{	/* found instance -> look for other instances */
				d2l_found[n] = p_ctrlr->d2n[i];
				n++;
			}
		}
	}

	if ( n )
	{
		if ( n > 1 )
        {
			TRACE_LAPD_EXCEPT(( "multiple D2L instances with same ref_no" ));
            return NULL;
        }
		return d2l_found[0];
	}
	else
    {
        TRACE_LAPD_EXCEPT(( "no D2N instance with ref_no ... " ));
		return NULL;
    }
}
/*-------------------------------------------------------------------------------------*\
 * description: find an d2l instance by a tei value assigned
 * returns number of d2n found
 * tei == TEI_BROADCAST -> return all
 * p_d2n_found == NULL -> return only count
\*-------------------------------------------------------------------------------------*/
static DWORD tei_find_d2n_tei( ctrlr_mgmt_t *p_ctrlr, DWORD tei, s_d2n *p_d2n_found[] )
{
    DWORD   i, n = 0;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return 0;
    }
    for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
    {
        ASSERT( p_ctrlr->d2n[i] != NULL );
        if ( p_ctrlr->d2n[i]->state >= STATE_TEI_ASSIGNED )
        {
#if ISIMPL( FIX_TEI )
            if ( p_ctrlr->d2n[i]->tei == FIX_TEI_UNASSIGNED )
                continue ;
#endif
            if ( p_ctrlr->d2n[i]->tei == tei || tei == TEI_BROADCAST )
            {
                if ( p_d2n_found != NULL )
                {
                    p_d2n_found[n] = p_ctrlr->d2n[i];
                }
                n++;
            }
        }
    }
    if ( n )
    {
#if ISIMPL( FIX_TEI )
        if ( n > 1 && tei != TEI_BROADCAST && tei != FIX_TEI_UNASSIGNED )
#else
        if ( n > 1 && tei != TEI_BROADCAST )
#endif
        {
            TRACE_LAPD_EXCEPT(( "multiple TEI assignement" ));
        }
    }
    return n;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL tei_send_msg( ctrlr_mgmt_t *p_ctrlr, e_tei_msg_id tei_msg_id, DWORD ref_no, s_tei_action_id *p_action_ids )
{
    DWORD i;
    s_tei_msg_data *p_tei_msg_data;
    s_frm_data frm_data;
    struct _kanal_transfer *p_transfer = NULL;

    ASSERT( NULL != p_ctrlr );

    p_tei_msg_data = ( s_tei_msg_data * ) MEM_SubAlloc( NULL, sizeof( s_tei_msg_data ));
    if ( NULL == p_tei_msg_data )
    {
        DBG( DID_ERR, ( "ALLOC: memory allocation failed" ));
        return FALSE;
    }
    /* collect x75 tei handling frame data */
    set_tei_frm_data( &frm_data );

    /* init tei msg data */
    p_tei_msg_data->mgmt_id = MGMT_ID;
    p_tei_msg_data->ref_no = (DWORD)INVALID;
    p_tei_msg_data->msg_id = tei_msg_id;
    p_tei_msg_data->action_ids[0].id = 0;
    p_tei_msg_data->action_ids[0].is_ext = FALSE;
    frm_data.cr = LOCAL_CMD;

    DBG( DEBUG_LEVEL_TRACE, ( "TX-TEI (%s)",
        p_tei_msg_data->msg_id == TEI_MSG_REQUEST ? "TEI_MSG_REQUEST" :
        p_tei_msg_data->msg_id == TEI_MSG_ASSIGNED ? "TEI_MSG_ASSIGNED" :
        p_tei_msg_data->msg_id == TEI_MSG_DENIED  ? "TEI_MSG_DENIED" :
        p_tei_msg_data->msg_id == TEI_MSG_CHECK_REQUEST ? "TEI_MSG_CHECK_REQUEST " :
        p_tei_msg_data->msg_id == TEI_MSG_CHECK_RESPONSE ? "TEI_MSG_CHECK_RESPONSE" :
        p_tei_msg_data->msg_id == TEI_MSG_REMOVE ? "TEI_MSG_REMOVE " :
        p_tei_msg_data->msg_id == TEI_MSG_INVALID ? "TEI_MSG_INVALID" :
        p_tei_msg_data->msg_id == TEI_MSG_VERIFY ? "TEI_MSG_VERIFY" : "???" ));

    if ( p_action_ids != NULL )  /* only for CHECK_RESPONSE */
    {
        for ( i=0;;i++ )
        {
            p_tei_msg_data->action_ids[i].id = p_action_ids[i].id;
            p_tei_msg_data->action_ids[i].is_ext = p_action_ids[i].is_ext;
            if ( p_action_ids[i].is_ext == FALSE )
                break;
            ASSERT( i < MAX_D2N );
            if ( i >= MAX_D2N )
            {
                MEM_SubFree( NULL, p_tei_msg_data );
                return FALSE;
            }
        }
    }
    /* complete data */
    switch ( tei_msg_id  )
    {
#if !defined(D2L_NT)
    case TEI_MSG_REQUEST:
        p_tei_msg_data->ref_no = ref_no;
        p_tei_msg_data->action_ids[0].id = TEI_BROADCAST;
        p_tei_msg_data->action_ids[0].is_ext = FALSE;
        break;
#if ISIMPL(TEI_VERIFY)
    case TEI_MSG_VERIFY:
        ASSERT( p_tei_msg_data->action_ids[0].id < TEI_BROADCAST );
        ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE );
        p_tei_msg_data->ref_no = 0;
        break;
#endif
    case TEI_MSG_CHECK_RESPONSE:
        ASSERT( p_tei_msg_data->action_ids[0].id < TEI_BROADCAST );
        p_tei_msg_data->ref_no = ref_no;
        break;
#else
    case TEI_MSG_ASSIGNED:   			/* (network to user) Ai = 64 - 126 Assigned TEI value*/
        ASSERT( p_tei_msg_data->action_ids[0].id < TEI_BROADCAST );
        ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE );
        p_tei_msg_data->ref_no = ref_no;
        break;
    case TEI_MSG_DENIED: 				/* (network to user) Ai = 64 - 126 Denied TEI value, Ai = 127 No TEI value available */
        ASSERT( p_tei_msg_data->action_ids[0].id <= TEI_BROADCAST );
        ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE );
        p_tei_msg_data->ref_no = ref_no;
        break;
    case TEI_MSG_CHECK_REQUEST: 		/* (network to user) Ai = 127: Check all TEI values, Ai = 0 - 126: TEI value to be checked */
        ASSERT( p_tei_msg_data->action_ids[0].id <= TEI_BROADCAST );
        ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE );
        p_tei_msg_data->ref_no = 0;
        break;
    case TEI_MSG_REMOVE:				/* (network to user) Ai = 127: Request for removal of all TEI values, Ai = 0 - 126: TEI value to be removed*/
        ASSERT( p_tei_msg_data->action_ids[0].id <= TEI_BROADCAST );
        ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE );
        p_tei_msg_data->ref_no = 0;
        break;
#endif /*D2L_NT*/
    default:
        STOP( "Invalid tei_msg_id" );
    }
    p_transfer = alloc_transfer_buf( );
    if ( p_transfer == NULL )
    {
        D2L_SYSTEM_ERROR( ERR_MEMORY_ALLOCATION, 0, 0 );
        MEM_SubFree( NULL, p_tei_msg_data );
        return FALSE;
    }

    /* length is set including later inserted header  */
    p_transfer->Header.DataLength =
        ( unsigned int ) tei_msg_coder( p_tei_msg_data, &p_transfer->Data[3] ) + 3;

    frm_data.p_transfer = p_transfer;

    MEM_SubFree( NULL, p_tei_msg_data );

    return send_frm_data( p_ctrlr, &frm_data );
}
#if defined(D2L_NT)
/*-------------------------------------------------------------------------------------*\
 * removes tei for all d2n on network and user side
\*-------------------------------------------------------------------------------------*/
BOOL tei_discard( ctrlr_mgmt_t *p_ctrlr, BYTE tei )
{
    s_tei_action_id action_ids[1];
    s_d2n *p_d2n_found[MAX_D2N];
    DWORD n, i;

    ASSERT( tei > 63 );
    if ( tei <= 63 )
        return FALSE;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }
    n = tei_find_d2n_tei( p_ctrlr, tei, p_d2n_found );
    for ( i=0; i<n; i++ )
    {
        if ( ! d2n_event_hdlr( p_d2n_found[i], E_MDL_REMOVE_REQ, NULL ))
        {
            STOP( "TEI-REMOVE invalid" );
            return FALSE; /* FIXME */
        }
    }
    action_ids[0].id = tei;
    action_ids[0].is_ext = FALSE;
    /* must be sent twice  */ 
    DBG( DID_WAR, ( "(ctrlr: %d) sending TEI_MSG_REMOVE with action id %#x", 
                p_ctrlr->d3_ctrlr, 
                action_ids[0].id  ));
    tei_send_msg( p_ctrlr, TEI_MSG_REMOVE, 0, &action_ids[0] );
    tei_send_msg( p_ctrlr, TEI_MSG_REMOVE, 0, &action_ids[0] );

    return TRUE;
}
#endif

/*-------------------------------------------------------------------------------------*\
 * description: handling of incomming d2 msg with sapi = 63 for tei handling
 * parameter:   ptr to buffer with information part of UI message
 * return:
\*-------------------------------------------------------------------------------------*/
BOOL tei_msg_handler( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data )
{
	s_tei_msg_data *p_tei_msg_data;
	s_d2n *p_d2n = NULL;
	BYTE *p_tei_msg_buf;
    DWORD ai;
    s_tei_action_id action_ids[MAX_D2N];
    BOOL ret;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }
	ASSERT( p_frm_data != NULL );

    if ( IS_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_MISSING_INFO ))
    {
        TRACE_LAPD_EXCEPT(( "TEI-ASSIGNMENT: no info in UI frame -> ignored ... " ));
        return FALSE;
    }
	ASSERT( p_frm_data->p_transfer != NULL );
	if( p_frm_data->p_transfer->Header.DataLength <= 4 )
    {
        ASSERT( p_frm_data->p_transfer->Header.DataLength > 4 );
        return FALSE;
    }

    p_tei_msg_data = ( s_tei_msg_data * ) MEM_SubAlloc( NULL, sizeof( s_tei_msg_data ));
    if ( NULL == p_tei_msg_data )
    {
        DBG( DID_ERR, ( "ALLOC: memory allocation failed" ));
        return FALSE;
    }
	p_tei_msg_buf = &p_frm_data->p_transfer->Data[0];

	if ( FALSE == tei_msg_parser( p_tei_msg_buf, p_tei_msg_data ))
	{
		TRACE_LAPD_EXCEPT(( "TEI-ASSIGNMENT: parsing of incomming frame failed" ));
        MEM_SubFree( NULL, p_tei_msg_data );
		return FALSE;
	}

    DBG( DEBUG_LEVEL_TRACE, ( "RX-TEI (%s)",
        p_tei_msg_data->msg_id == TEI_MSG_INVALID ? "TEI_MSG_INVALID" :
        p_tei_msg_data->msg_id == TEI_MSG_REQUEST ? "TEI_MSG_REQUEST" :
        p_tei_msg_data->msg_id == TEI_MSG_ASSIGNED ? "TEI_MSG_ASSIGNED" :
        p_tei_msg_data->msg_id == TEI_MSG_DENIED  ? "TEI_MSG_DENIED" :
        p_tei_msg_data->msg_id == TEI_MSG_CHECK_REQUEST ? "TEI_MSG_CHECK_REQUEST " :
        p_tei_msg_data->msg_id == TEI_MSG_CHECK_RESPONSE ? "TEI_MSG_CHECK_RESPONSE" :
        p_tei_msg_data->msg_id == TEI_MSG_REMOVE ? "TEI_MSG_REMOVE " :
        p_tei_msg_data->msg_id == TEI_MSG_VERIFY ? "TEI_MSG_VERIFY" : "invalid" ));

    ai = p_tei_msg_data->action_ids[0].id;
#if !defined(D2L_NT)
    ASSERT( p_tei_msg_data->action_ids[0].is_ext == FALSE ); /* TEI_CHECK_RESPONSE may supply list of teis in Ai */
#endif

    action_ids[0].is_ext = FALSE;

#if defined(D2L_NT)
    if ( p_ctrlr->tei_reassign_blocked )   /* block new TEI assignment after TEI-REMOVE  (passthrough mode) */ 
    {
        if ( TEI_MSG_REQUEST == p_tei_msg_data->msg_id )
        {
            DBG( DID_TRC, ( "reassignement of TEI blocked" ));
            MEM_SubFree( NULL, p_tei_msg_data );
            return TRUE;
        }
    }
#endif

    ret =  FALSE;
    switch ( p_tei_msg_data->msg_id )
	{
#if !defined(D2L_NT)
	case TEI_MSG_ASSIGNED:
    {
        s_d2n *p_d2n_found[MAX_D2N];
        DWORD n;
        /* TEI yet assigned? */
        ASSERT( ai < TEI_BROADCAST );
        if ( ai >= TEI_BROADCAST )
        {
            DBG( DID_TRC, ( "TEI_MSG_ASSIGNED: broadcast tei invalid" ));
            break;
        }
        n = tei_find_d2n_tei( p_ctrlr, ai, p_d2n_found );
        if ( n > 0 )
        {   /* reassignement of TEI */
#if ISIMPL(TEI_VERIFY)
            unsigned int j;
            for ( j=0; j<n; j++ )
                d2n_event_hdlr( p_d2n_found[j] , E_TEI_VERIFY, NULL );        
#else
            /* K1197 expects TEI REMOVE if established TEI is reassigned */
#if K1197_WRONG == 1
            ret =  d2n_event_hdlr( p_d2n_found[0], E_MDL_REMOVE_REQ, NULL );
#else
            ret =  TRUE;
#endif
            break;
#endif
        }
        p_d2n = tei_find_d2n_ref_no( p_ctrlr, p_tei_msg_data->ref_no );
        if ( p_d2n == NULL )
        {   /* did not found pending TEI ASSIGNEMENT REQ */
            TRACE_LAPD_EXCEPT(( "TEI-ASSIGNMENT: received ref. no not found" ));
            break;
        }
		if ( p_frm_data->cr != REMOTE_CMD )
		{
			TRACE_LAPD_EXCEPT(( "CR bit in received LAPD frame has bad format" ));
            break;
		}
		/* tei valid for automatic assignment */
		if ( IS_AUTO_TEI( ai ))
		{
			ret =  d2n_event_hdlr( p_d2n, E_MDL_ASSIGN_REQ, &ai );
		}
		else
		{
			TRACE_LAPD_EXCEPT(( "msg TEI_MSG_ASSIGNED has invalid TEI" ));
		}
        break;
    }
	case TEI_MSG_DENIED:
        p_d2n = tei_find_d2n_ref_no( p_ctrlr, p_tei_msg_data->ref_no );
        if ( p_d2n == NULL )
        {   /* did not found pending TEI ASSIGNEMENT REQ */
            TRACE_LAPD_EXCEPT(( "TEI_MSG_DENIED: received ref. no invalid" ));
            break;
        }
		if ( p_frm_data->cr != REMOTE_RSP )
		{
			TRACE_LAPD_EXCEPT(( "CR bit in received LAPD frame has bad format" ));
            break;
		}
		ret =  d2n_event_hdlr( p_d2n, E_MDL_ERROR_RSP, &ai );
        break;
	case TEI_MSG_CHECK_REQUEST:
        if ( ai < TEI_BROADCAST )
        {   /* send check response for single tei */
            s_tei_action_id action_ids[1];

            if ( p_frm_data->cr != REMOTE_CMD )
            {
                TRACE_LAPD_EXCEPT(( "TEI_MSG_CHECK_REQUEST: CR bit in received LAPD frame has bad format" ));
                break;
            }
            p_d2n = lme_get_d2n_by_tei( p_ctrlr, ai );
            if ( p_d2n == NULL )
            {
                TRACE_LAPD_EXCEPT(( "TEI_MSG_CHECK_REQUEST: tei not found" ));
                break;
            }
#if ISIMPL(TEI_VERIFY)
            tei_verify_cancel( p_d2n );
#endif
            action_ids[0].id = ( BYTE ) p_d2n->tei ;
            action_ids[0].is_ext = FALSE;
            tei_send_msg( p_ctrlr, TEI_MSG_CHECK_RESPONSE, get_random_word(), &action_ids[0] );
            ret = TRUE;
        }
        else
        {
            DWORD i, j;
            s_tei_action_id action_ids[MAX_D2N];

            j = 0;
            for ( i=0; i<g_d2l_mgmt.ctrlrs[0]->d2n_cnt; i++ )
            {
                p_d2n = lme_get_d2n_by_handle( p_ctrlr, i );
                ASSERT( p_d2n != NULL );
                if ( p_d2n->tei < TEI_BROADCAST )  /* valid TEI ? */
                {
#if ISIMPL(TEI_VERIFY)
                    tei_verify_cancel( p_d2n );
#endif
                    if ( j )
                        action_ids[j-1].is_ext = TRUE;
                    action_ids[j].id = ( BYTE ) p_d2n->tei;
                    action_ids[j].is_ext = FALSE;
                    j++;
                }
            }
            if ( j )
            {
                tei_send_msg( p_ctrlr, TEI_MSG_CHECK_RESPONSE, get_random_word(), &action_ids[0] );
            }
            else
            {
                DBG( DID_TRC, ("TEI_MSG_CHECK_REQUEST: no TEIs for check ..."));
            }
            ret = TRUE;
        }
        break;
	case TEI_MSG_REMOVE:
        if ( ai < TEI_BROADCAST )
        {
            p_d2n = lme_get_d2n_by_tei( p_ctrlr, ai );
            if ( p_d2n == NULL )
            {
                TRACE_LAPD_EXCEPT(( "TEI_MSG_REMOVE: found no tei to remove" ));
                break;
            }
            if ( p_frm_data->cr != REMOTE_CMD )
            {
                TRACE_LAPD_EXCEPT(( "CR bit in received LAPD frame has bad format" ));
                break;
            }
		    ret =  d2n_event_hdlr( p_d2n, E_MDL_REMOVE_REQ, NULL );
        }
        else
        {   /* remove tei for all instances with tei assigned */
            DWORD i;
            s_d2n *p_d2l_tei;

            for ( i=0; i<g_d2l_mgmt.ctrlrs[0]->d2n_cnt; i++ )
            {
                p_d2l_tei = lme_get_d2n_by_handle( p_ctrlr, i );
                ASSERT( p_d2l_tei != NULL );
                d2n_event_hdlr( p_d2l_tei, E_MDL_REMOVE_REQ, NULL );
            }
            ret = TRUE;
        }
        break;
#else /* D2L_NT */
    case TEI_MSG_REQUEST:  /* see 5.3.2 */
        if ( ai == TEI_BROADCAST )
        {
            p_d2n = lm_get_free_d2n( p_ctrlr );
            if ( p_d2n != NULL  )
            {
                DWORD tei;
                tei = d2n_net_get_auto_tei( p_d2n );
                ASSERT( IS_AUTO_TEI( tei ));
                /* assert TEI to own d2 */
                if ( ! d2n_event_hdlr( p_d2n, E_MDL_ASSIGN_REQ, &tei ))
                {
                    STOP( "TEI-ASSIGNMENT failed" );
                    break;
                }
                /* send to peer */
                action_ids[0].id = tei;
                tei_send_msg( p_d2n->p_parent, TEI_MSG_ASSIGNED, p_tei_msg_data->ref_no, &action_ids[0] );
                /* check "old" teis currently not in use */ 
                tei_check_idle_start( p_ctrlr );
            }
            else
            { /* no more TEI available */
                lme_tei_check_start( p_ctrlr, TEI_BROADCAST );
            }
        }
        else if ( IS_AUTO_TEI( ai ))
        { /* deny req. for a specific auto TEI */
            TRACE_LAPD_EXCEPT( "TEI_REQUEST: only broadcast tei allowed" );
            tei_send_msg( p_ctrlr, TEI_MSG_DENIED, p_tei_msg_data->ref_no, &p_tei_msg_data->action_ids[0] );
        }
#if ISIMPL( FIX_TEI )
        else if ( IS_FIX_TEI( ai ))
        { /* kommt nie vor ? sondern gleich Verbindungsaufbau mit SABME ? */
            DBG( DID_WAR, ( "FIX-TEI requested -> ignored" ));
            break;
        }
#endif        
        else
        { /* ignore fix tei req. */
            DBG( DID_WAR, ( "invalid TEI requested -> ignored" ));
        }
        ret = TRUE;
        break;
    case TEI_MSG_CHECK_RESPONSE:  /* can contain a list of TEIs */
    {
        DWORD i = 0;
        BOOL is_ext = FALSE;
        DWORD tei;

        do
        {
            tei = p_tei_msg_data->action_ids[i].id;
            is_ext = p_tei_msg_data->action_ids[i].is_ext;

            if ( IS_AUTO_TEI( tei ))
            {
                lme_tei_check_rsp( p_ctrlr, tei );
            }
            else if ( tei == TEI_BROADCAST )
            {
                DBG( DID_WAR, ( "BROADCAST TEI invalid -> ignored" ));
                break;
            }
#if ISIMPL( FIX_TEI )
            else if ( IS_FIX_TEI( tei ))
            { /* kann auch für FIX-TEI vorkommen -> normal behandeln */
                DBG( DID_WAR, ( "TEI_MSG_CHECK_RESPONSE for FIX-TEI" ));
                lme_tei_check_rsp( p_ctrlr, tei );
            }
#endif
            else
            {
                DBG( DID_WAR, ( "TEI_MSG_CHECK_RESPONSE invalid -> ignored" ));
                break;
            }
            i++;
        }
        while( is_ext );
        ret = TRUE;
    }
    break;
#if ISIMPL(TEI_VERIFY)
    case TEI_MSG_VERIFY:
        action_ids[0].id = ai;
        if ( IS_AUTO_TEI( ai ))
        {   /* always check all */
            lme_tei_check_start( p_ctrlr, TEI_BROADCAST );
        }
        else if ( ai == TEI_BROADCAST )
        {
            DBG( DID_WAR, ( "BROADCAST TEI invalid -> ignored" ));
            break;
        }
#if ISIMPL( FIX_TEI )
        else if ( IS_FIX_TEI( ai ))
        { /* kommt nie vor? */
            DBG( DID_WAR, ( "TEI_MSG_VERIFY: FIX-TEI [%d]", ai ));
            lme_tei_check_start( p_ctrlr, TEI_BROADCAST );
            break;
        }
#endif
        else
        {
            DBG( DID_WAR, ( "TEI_VERIFY: invalid tei -> ignored" ));
            break;
        }
        ret =  TRUE;
#endif
        break;
#endif  /* D2L_NT */
	default:
        DBG( DID_WAR, ( "TEI msg not handled " ));
        break;
	}
    MEM_SubFree( NULL, p_tei_msg_data );
    return ret;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void set_tei_frm_data( s_frm_data *p_frm_data )
{
	p_frm_data->sapi = M_SAPI;
	p_frm_data->tei = TEI_BROADCAST;
	p_frm_data->cr = LOCAL_CMD;			/*  default value -> set to TE_ANSWER if its a reply to NT */
	p_frm_data->ctrl.frm_type = FRM_UI;
	p_frm_data->ctrl.nr = 0;
	p_frm_data->ctrl.ns = 0;
	p_frm_data->ctrl.pf = 0;
	p_frm_data->frm_error = FRM_ERR_VALID;
    p_frm_data->p_transfer = NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DWORD get_random_word( void )
{
    DWORD rnd;
#if 0
    static WORD randomizer;

    rnd = clock();
    if ( ++randomizer > 5 )
        randomizer = 0;
    rnd ^= randomizer;
#else
#if defined(C_PASSIV)
    rnd = CA_MSEC();
#else
    rnd = clock();
#endif
#endif
    rnd &= 0xffffL;
    /*--- DBG( DID_TRC, ( "get_random_word: 0x%X", rnd )); ---*/
    return rnd;
}
#if defined(D2L_NT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tei_send_remove( ctrlr_mgmt_t *p_ctrlr, BYTE tei )
{
    s_tei_action_id action_ids[1];

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }
    if ( tei < 64 || tei >= TEI_BROADCAST )
    {
        DBG( DID_WAR, ( "tei_send_remove: invalid TEI" ));
        return;
    }
    action_ids[0].id = tei;
    action_ids[0].is_ext = FALSE;
    tei_send_msg( p_ctrlr, TEI_MSG_REMOVE, 0, &action_ids[0] );
    tei_send_msg( p_ctrlr, TEI_MSG_REMOVE, 0, &action_ids[0] );
}
/*-------------------------------------------------------------------------------------*\
 * 
\*-------------------------------------------------------------------------------------*/
void lme_tei_check_start( ctrlr_mgmt_t *p_ctrlr, int tei )
{
    DWORD  i, n;
    s_tei_action_id action_ids[1];
    s_d2n *p_d2n_found[MAX_D2N];

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }

    DBG( DID_TEI_CHECK, ( HEAD_F HEAD_CTRLR_F "tei: %d" , HEAD, HEAD_CTRLR( p_ctrlr ), tei ));

#if ISIMPL( FIX_TEI )
	if (IS_FIX_TEI( tei )) {
    	s_d2n *p_d2n;
		p_d2n = lme_get_d2n_by_tei( p_ctrlr, tei );
		if (p_d2n != NULL) {
			p_d2n->tei = FIX_TEI_UNASSIGNED;
		}
		return;
	}
#endif
    if ( ! IS_AUTO_TEI( tei ) && ! ( tei == TEI_BROADCAST ))
    {
        DBG( DID_ERR, ( "{lme_tei_check_start} invalid tei: %d ", tei ));
        return ; 
    }
    n = tei_find_d2n_tei( p_ctrlr, tei, p_d2n_found );
    if ( TEI_BROADCAST != tei && n > 1 )
    { /* mulitiple assignement of teis */ 
        DBG( DID_ERR, ( "{lme_tei_check_start} multiple assignment of tei: %d %d, clearing all  ", tei ));
        tei_discard( p_ctrlr, tei );
        return ;
    }
    for ( i=0; i<n; i++ )
    {
        ASSERT( p_d2n_found[i] != NULL );
        if ( IS_FIX_TEI( p_d2n_found[i]->tei ) || ( FIX_TEI_UNASSIGNED == p_d2n_found[i]->tei ))
            continue ; 
        if ( p_d2n_found[i]->tei_check_pending )
        {
            DBG( DID_ERR, ( "{lme_tei_check_start} already pending, ignored ...: %d ", p_d2n_found[i]->tei ));
            return; /* da lauft entweder ein Broadcast Check oder ein spezieller Check */
        }
        EnterCritical( );
        p_d2n_found[i]->tei_check_pending = TRUE;
        p_d2n_found[i]->tei_check_rsps[0] = 0;
        p_d2n_found[i]->tei_check_rsps[1] = 0;
        p_d2n_found[i]->tei_check_cnt = 0;
        timer_start( &p_d2n_found[i]->tei_check_timer, T201_ID );
        LeaveCritical( );
        DBG( DID_TEI_CHECK, ( "[%d] TEI check start (%d)", p_d2n_found[i]->handle, p_d2n_found[i]->tei_check_pending ));
    }
    /* senden von TEI_CHECK */
    action_ids[0].id = tei;
    action_ids[0].is_ext = FALSE;
    if ( ! tei_send_msg( p_ctrlr, TEI_MSG_CHECK_REQUEST, 0, action_ids ))
        return;
}
/*-------------------------------------------------------------------------------------*\
 * input of TEI_CHECK_RESPONSE, single tei only
\*-------------------------------------------------------------------------------------*/
static void lme_tei_check_rsp( ctrlr_mgmt_t *p_ctrlr, BYTE tei  )
{
    DWORD  n;
    s_d2n *p_d2n_found[MAX_D2N], *p_d2n;

    ASSERT( tei < TEI_BROADCAST );

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }
    n = tei_find_d2n_tei( p_ctrlr, tei, p_d2n_found );
    ASSERT( n < 2 );
    if ( n == 0 )
    {
        tei_send_remove( p_ctrlr, tei );
        return;
    }
    /* genau eine muss gefunden worden sein */
    p_d2n = p_d2n_found[0];
    if ( p_d2n->tei_check_pending == FALSE )
    {
        DBG( DID_WAR, ( "TEI_CHECK_RSP invalid" ));
        tei_send_remove( p_ctrlr, tei );
        return;
    }
    /* test for multiple assignment, more than one answer -> remove all */
    p_d2n->tei_check_rsps[p_d2n->tei_check_cnt]++;
    if ( p_d2n->tei_check_rsps[p_d2n->tei_check_cnt] > 1 )
    {
        tei_check_cancel( p_d2n );
        tei_discard( p_d2n->p_parent, tei );
    }
}
/*-------------------------------------------------------------------------------------*\
 * T201 timeout on NT side
\*-------------------------------------------------------------------------------------*/
void lme_tei_check_timeout( s_d2n *p_d2n )
{
    s_tei_action_id action_ids[1];

    if ( NULL == p_d2n )
    {
        ASSERT( 0 );
        return ;
    }

    ASSERT( p_d2n->tei_check_pending == TRUE );
    ASSERT( p_d2n->tei_check_cnt < 2 );
    ASSERT( IS_AUTO_TEI( p_d2n->tei ));
    ASSERT( p_d2n->state > STATE_TEI_NOT_ASSIGNED );

    DBG( DID_TEI_CHECK, ( "TEI check timeout: %d", p_d2n->tei ));

    p_d2n->tei_check_cnt++;

    /* NOTE: multiple answers on one tei are handled in lme_tei_check_rsp */ 
    if ( p_d2n->tei_check_cnt > 1 )
    {
        DBG( DID_TEI_CHECK, ( "D2N [%d] TEI %d, pending = %s, %d | %d  responses",
                    p_d2n->handle,
                    p_d2n->tei,
                    p_d2n->tei_check_pending ? "TRUE" : "FALSE",
                    p_d2n->tei_check_rsps[0],
                    p_d2n->tei_check_rsps[1] ));
        if ( p_d2n->tei_check_rsps[0] == 0 && p_d2n->tei_check_rsps[1] == 0 )
        { /* tei not in use -> remove locally */
            if ( ! d2n_event_hdlr( p_d2n, E_MDL_REMOVE_REQ, NULL ))
            {
                STOP( "TEI-REMOVE invalid" );
            }
            DBG( DID_TEI_CHECK, ( "D2N [%d] TEI removed.", p_d2n->handle ));
        }
        /* tei check procedure done */
        tei_check_cancel( p_d2n );
    }
    else
    {  /* restart tei check procedure */
        DBG( DID_TEI_CHECK, ( "TEI check procedure restarted .." ));
        action_ids[0].id = p_d2n->tei;
        action_ids[0].is_ext = FALSE;
        if ( ! tei_send_msg( p_d2n->p_parent, TEI_MSG_CHECK_REQUEST, 0, action_ids ))
            return;
        timer_start( &p_d2n->tei_check_timer, T201_ID );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tei_check_cancel( s_d2n *p_d2n )
{
    DBG( DID_TEI_CHECK, ( "D2N [%d] TEI check cancel", p_d2n->handle ));
    EnterCritical( );
    timer_stop( &p_d2n->tei_check_timer, T201_ID );
    p_d2n->tei_check_pending = FALSE;
    p_d2n->tei_check_cnt = 0;
    p_d2n->tei_check_rsps[0] = 0;
    p_d2n->tei_check_rsps[1] = 0;
    LeaveCritical( );
}
/*-------------------------------------------------------------------------------------*\
 * trigger tei check procedure for all teis older than 2 s 
 * dadurch wird verhindert, dass teis erst dann weggeschmissen werden, wenn keine mehr zur 
 * Verfügung stehen, Verhindern von Wartezeiten ...
\*-------------------------------------------------------------------------------------*/
void tei_check_idle_start( ctrlr_mgmt_t *p_ctrlr )
{
    DWORD  n;
    int i;
    s_d2n *p_d2n_found[MAX_D2N];
    unsigned long ca_msec = CA_MSEC( ), age_ms; 

    n = tei_find_d2n_tei( p_ctrlr, TEI_BROADCAST, p_d2n_found );
    DBG( DID_TEI_CHECK, ( "{tei_check_idle_start}" ));

    for ( i=0; i<(int)n; i++ )
    {
        ASSERT( p_d2n_found[i] != NULL );
        if ( IS_FIX_TEI( p_d2n_found[i]->tei ) || FIX_TEI_UNASSIGNED == p_d2n_found[i]->tei )
        {
            DBG( DID_TEI_CHECK, ( "{tei_check_idle_start} tei %d, fix TEIs not handled", p_d2n_found[i]->tei ));
            continue; 
        }
        if ( p_d2n_found[i]->state != STATE_TEI_ASSIGNED )
        {
            DBG( DID_TEI_CHECK, ( "{tei_check_idle_start} tei %d, state %s not handled", 
                p_d2n_found[i]->tei,
                db_get_state_name( p_d2n_found[i]->state )));
            continue; 
        }
        if ( ca_msec <  p_d2n_found[i]->tei_birth )
        { /* overflow */ 
            age_ms = ca_msec + ((( unsigned long ) -1 ) - p_d2n_found[i]->tei_birth );
        }
        else 
            age_ms = ca_msec - p_d2n_found[i]->tei_birth; 
        if ( age_ms < 2000 )
        {
            DBG( DID_TEI_CHECK, ( "{tei_check_idle_start} tei %d, too young (%lu)", p_d2n_found[i]->tei, age_ms ));
            continue; 
        }
        lme_tei_check_start( p_ctrlr, p_d2n_found[i]->tei );
    }
}

#elif ISIMPL(TEI_VERIFY)

/*-------------------------------------------------------------------------------------*\
 * timeout for tei verify occured
\*-------------------------------------------------------------------------------------*/
void lme_tei_check_timeout( s_d2n *p_d2n )
{
    s_tei_action_id action_ids[1];

    ASSERT( p_d2n != NULL );

    if ( ! p_d2n->tei_check_pending )
    {
        DBG( DID_TRC, ( "invalid timeout" ));
        tei_verify_cancel( p_d2n );
        return;
    }
    p_d2n->tei_check_cnt++;
    /* see 5.3.5.3 */
    if ( p_d2n->tei_check_cnt < 2 )
    {  /* one verify send, no check req. received */
        ASSERT( p_d2n->state >= STATE_TEI_ASSIGNED );
        action_ids[0].id = ( BYTE ) p_d2n->tei;
        action_ids[0].is_ext = FALSE;
        if ( ! tei_send_msg( p_d2n->p_parent, TEI_MSG_VERIFY, 0, action_ids ))
            return;
        timer_start( &p_d2n->tei_check_timer, T202_ID );
    }
    else
    {  /* second verify not answered with tei check -> remove tei */
        tei_verify_cancel( p_d2n );
        if ( ! d2n_event_hdlr( p_d2n, E_MDL_REMOVE_REQ, NULL ))
        {
            DBG( DID_WAR, ( "E_MDL_REMOVE_REQ failed " ));
            return;
        }
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tei_verify_cancel( s_d2n *p_d2n )
{
    ASSERT( p_d2n != NULL );

    timer_stop( &p_d2n->tei_check_timer, T202_ID );
    p_d2n->tei_check_pending = FALSE;
    p_d2n->tei_check_cnt = 0;
}
#endif
