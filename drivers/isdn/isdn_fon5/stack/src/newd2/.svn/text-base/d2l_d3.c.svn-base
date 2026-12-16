/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_d3.c 1.13 2006/10/16 11:25:23Z broesicke Exp $

    $Id: d2l_d3.c 1.13 2006/10/16 11:25:23Z broesicke Exp $

    $Log: d2l_d3.c $
    Revision 1.13  2006/10/16 11:25:23Z  broesicke
    Revision 1.12  2006/06/12 12:09:49Z  broesicke
    Makros zur Kodierung/Dekodierung von Kontroller/TEI-handle
    Revision 1.11  2006/06/07 11:14:27Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.10  2006/06/02 11:50:34Z  broesicke
    Revision 1.9  2006/06/02 08:44:40Z  strevisany
    Revision 1.8  2006/06/02 08:12:16Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.7  2005/08/17 09:11:53Z  strevisany
    Revision 1.6  2005/06/29 08:38:45Z  broesicke
    SVN-Abgleich
    Revision 1.5  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.4  2005/03/21 15:10:23Z  broesicke
    SVN Abgleich
    Revision 1.3  2005/03/18 11:33:25Z  broesicke
    TEI-REMOVE initial und bei invalid TEI
    Revision 1.2  2005/03/17 12:04:17Z  broesicke
    Revision 1.1  2005/03/17 09:49:26Z  broesicke
    Initial revision
    Revision 1.7  2005/03/16 09:26:07Z  broesicke
    gesäubert
    Revision 1.6  2005/03/12 19:37:10Z  strevisany
    Revision 1.5  2005/03/10 17:06:22Z  strevisany
    Revision 1.4  2005/03/08 16:55:11Z  strevisany
    Revision 1.3  2005/02/10 10:44:32Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.3  2005/01/28 14:35:55Z  broesicke
    d2n handle für D3
    Revision 1.2  2005/01/25 09:31:41Z  broesicke
    Revision 1.1  2004/12/10 11:59:03Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l_sysi.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "frmcodec.h"
#include "d2n.h"
#include "lm.h"
#include "lme_tei.h"
#include "eventhdl.h"
#include "d2_error.h"
#include "d2_debug.h"
#include "d2l_d1.h"

#include "messages.h"
#include "e1.h"
#include "queues.h"
#if !defined(ALADIN4)
#include "ddata.h"
#include "blk.h"
#endif
#include "channel.h"

#if defined(ALADIN4)
#include "usb_prot.h"
#include "zugriff.h"
#include "transparent.h"
#endif

#define MAX_DKANAL_BLOCKSIZE (N201+4)
#define MAX_BKANAL_BLOCKSIZE 128 

void broadcast_UI( ctrlr_mgmt_t *p_ctrlr, struct _kanal_transfer *p_transf );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_init( s_d3_callbacks *p_d3_callbacks, unsigned int n_ctrlrs, unsigned char *p_ctrlr_ids, int n_d2n )
{
#if defined(ALADIN4) || defined(AB_UBIK2)
    /* for MOH bit transparent and remote config via isdn */
    Transparent_Init ();
    DKanal_CB_Init(d2l_ph_activate_ind, d2l_ph_deactivate_ind, d2l_ph_data_ind );
#endif    
#if !defined(NDEBUG)
    BT_DebugLevel[DEBUG_ID_D2L][DEBUG_SUBID_D2L_GLOBAL] = DID_WAR;
#endif

    Transfer_Init( MAX_BKANAL_BLOCKSIZE, MAX_DKANAL_BLOCKSIZE );

    ASSERT( p_d3_callbacks != NULL );
    ASSERT( p_ctrlr_ids != NULL );
    ASSERT( n_ctrlrs > 0  );
    ASSERT( n_d2n > 0  );
    
    if ( FALSE == lm_init( p_d3_callbacks, n_ctrlrs, p_ctrlr_ids, n_d2n ))
        return FALSE;

    g_d2l_mgmt.is_initialized = TRUE;

    return TRUE;
}

#if defined(C_PASSIV)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_exit( void ) 
{
    if(g_d2l_mgmt.is_initialized) {
        Transfer_Exit(  );
        g_d2l_mgmt.is_initialized = FALSE;
        lm_exit( );
    }
}
/*-------------------------------------------------------------------------------------*\
 * Aufruf nach Aktivierung von E1
\*-------------------------------------------------------------------------------------*/
void d2l_activate( void )
{
    unsigned int ctrlr; 
    for ( ctrlr=0; ctrlr<N_CTRLRS; ctrlr++ )
    {
        tei_discard( g_d2l_mgmt.ctrlrs[ctrlr], TEI_BROADCAST );
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_establish_req ( D2_HANDLE h_d2n )
{
	s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }
	p_d2n = lme_get_d2n_by_handle( p_ctrlr, D2L_GET_D2N( h_d2n ));

	ASSERT( p_d2n != NULL );
	return d2n_event_hdlr( p_d2n, E_DL_ESTABLISH_REQ, 0 );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_release_req( D2_HANDLE h_d2n )
{
	s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }
	p_d2n = lme_get_d2n_by_handle( p_ctrlr, D2L_GET_D2N( h_d2n ));
	ASSERT( p_d2n != NULL );
	return d2n_event_hdlr( p_d2n, E_DL_RELEASE_REQ, NULL );
}

/*-------------------------------------------------------------------------------------*\
 * 
\*-------------------------------------------------------------------------------------*/
D2_HANDLE d2l_dl_get_only_one_fix_TEI_handle( D2_HANDLE h_d2n)
{
#if ISIMPL( FIX_TEI )
    s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;
	unsigned int j;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return INVALID_D2N_HANDLE;
    }
	p_d2n = NULL;

	for ( j=0; j<p_ctrlr->d2n_cnt; j++ )
	{
		if (p_ctrlr->d2n[j]->state >= STATE_TEI_ASSIGNED) {
			if (j < FIRST_FIX_TEI_IDX( p_ctrlr )) return INVALID_D2N_HANDLE;
            if ( p_ctrlr->d2n[j]->tei != FIX_TEI_UNASSIGNED ) {
				if (p_d2n != NULL) return INVALID_D2N_HANDLE;
				p_d2n = p_ctrlr->d2n[j];
			}
		}
	}
	if (p_d2n != NULL) return BUILD_D2_HANDLE( p_d2n );
#endif
	return INVALID_D2N_HANDLE;
}


/*-------------------------------------------------------------------------------------*\
 * 
\*-------------------------------------------------------------------------------------*/
D2_HANDLE d2l_dl_set_fix_TEI( D2_HANDLE h_d2n, DWORD fix_tei)
{
#if ISIMPL( FIX_TEI )
    s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return INVALID_D2N_HANDLE;
    }

	if ( ! IS_FIX_TEI( fix_tei ) ) fix_tei = 0;
	p_d2n = lme_get_d2n_by_tei( p_ctrlr, fix_tei );
	if (p_d2n == NULL) {
		p_d2n = p_ctrlr->d2n[FIRST_FIX_TEI_IDX( p_ctrlr )];
		if ( p_d2n->tei != FIX_TEI_UNASSIGNED ) {
			return INVALID_D2N_HANDLE;
		}
		if ( FALSE == d2n_event_hdlr( p_d2n, E_MDL_ASSIGN_REQ_FIX, ( void * ) &fix_tei ))
			return INVALID_D2N_HANDLE;

		d2n_event_hdlr( p_d2n, E_DL_ESTABLISH_REQ, 0 );
		CLR_L3_INITIATED( p_d2n );
	}
	return BUILD_D2_HANDLE( p_d2n );
#else
	return INVALID_D2N_HANDLE;
#endif
}

/*-------------------------------------------------------------------------------------*\
 * Aufrufer muss danach Transfer_Unlink aufrufen
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_data_req( D2_HANDLE h_d2n, struct _kanal_transfer *p_transf )
{
    s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }

	p_d2n = lme_get_d2n_by_handle( p_ctrlr, D2L_GET_D2N( h_d2n ));

    ASSERT( p_d2n != NULL );
	if ( p_d2n == NULL )
        return FALSE;

#if ISIMPL( FIX_TEI )
	if ( IS_FIX_TEI( p_d2n->tei )) {
		if ((p_d2n->state >= STATE_TEI_ASSIGNED) && (p_d2n->state != STATE_MULTIPLE_FRAME_ESTABLISHED)) {
			d2n_event_hdlr( p_d2n, E_DL_ESTABLISH_REQ, 0 );
			CLR_L3_INITIATED( p_d2n );
		}
	}
#endif
    ASSERT( p_transf != NULL );
    ASSERT( p_transf->Header.DataLength <= N201 );     /* max. number of octetts in an information field */ 
    ASSERT( p_transf->Header.DataLength > 0 );
    if ( p_transf->Header.DataLength == 0 )
    {
        return FALSE;
    }
    return d2n_event_hdlr( p_d2n, E_DL_DATA_REQ, p_transf );
}

/*-------------------------------------------------------------------------------------*\
 * sending unnumbered data via broadcast ( h_d2n == BROADCAST_D2N_HANDLE ) or TEI
 * Aufrufer muss danach Transfer_Unlink aufrufen
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_ui_data_req( D2_HANDLE h_d2n, struct _kanal_transfer *p_transf )
{
#if ISIMPL( UI_DATA_REQ )
    s_d2n *p_d2n; 
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }

    ASSERT( p_transf != NULL );

    Transfer_Link( p_transf );
    /* use same buffer for sending -> 3 bytes header */ 
    memmove( &p_transf->Data[3], &p_transf->Data[0], p_transf->Header.DataLength ); 
    p_transf->Header.DataLength += 3; 

	if ( D2L_GET_D2N( h_d2n ) == BROADCAST_D2N_HANDLE )
	{	/* broadcast */
        broadcast_UI( p_ctrlr, p_transf );
		return TRUE;
	}
	else
	{   /* addressed UI */
	    p_d2n = lme_get_d2n_by_handle( p_ctrlr, D2L_GET_D2N( h_d2n ));
		ASSERT( p_d2n != NULL );
        if ( p_d2n == NULL )
            return FALSE;
		return d2n_event_hdlr( p_d2n, E_DL_UI_DATA_REQ, p_transf );
	}
#else
    return TRUE;
#endif
}
/*-------------------------------------------------------------------------------------*\
 * connected or not connected?
\*-------------------------------------------------------------------------------------*/
BOOL d2l_get_state( D2_HANDLE h_d2n )
{
    s_d2n *p_d2n;
    ctrlr_mgmt_t *p_ctrlr;

    p_ctrlr = lm_get_d3n_ctrlr( D2L_GET_CTRLR( h_d2n ));
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }

    ASSERT( h_d2n != INVALID_D2N_HANDLE ); 
    if ( h_d2n == INVALID_D2N_HANDLE )
        return 0;
    
	if ( D2L_GET_D2N( h_d2n ) == BROADCAST_D2N_HANDLE )
	{	/* broadcast */
        ASSERT( 0 );
		return TRUE;
	}
	else
	{   /* addressed UI */
	    p_d2n = lme_get_d2n_by_handle( p_ctrlr, D2L_GET_D2N( h_d2n ));
		ASSERT( p_d2n != NULL );
        if ( p_d2n == NULL )
            return FALSE;
	}

    return d2n_is_connected( p_d2n );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void D2L_NT_TEI_Remove( unsigned int DChan )
{
    ctrlr_mgmt_t *p_ctrlr; 
    p_ctrlr = lm_get_bchan_ctrlr(( BCHAN ) DChan );
    ASSERT( p_ctrlr != NULL );
    if ( NULL == p_ctrlr )
        return ;
    DBG( DID_WAR, ( "D2L_NT_TEI_Remove" ));
    /* avoid reassignment of new TEI for next 2 s */ 
    EnterCritical( );
    p_ctrlr->tei_reassign_blocked = TRUE;  /* block new TEI assignment after TEI-REMOVE  (passthrough mode) */ 
    timer_start( &p_ctrlr->tei_reassign_blocked_timer, T202_ID );  /* wait for 2 s */ 
    LeaveCritical( );
    tei_discard( p_ctrlr, TEI_BROADCAST );
}
