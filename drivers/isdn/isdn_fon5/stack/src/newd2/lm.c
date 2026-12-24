/*--------------------------------------------------------------------------------------*\



    $Log: lm.c $
    Revision 1.16  2006/10/17 16:17:35Z  broesicke
    diverses
    Revision 1.15  2006/10/16 11:25:24Z  broesicke
    Revision 1.14  2006/07/25 13:39:07Z  strevisany
    Revision 1.13  2006/06/07 11:14:28Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.12  2006/06/06 10:43:34Z  strevisany
    Revision 1.11  2006/06/02 11:50:34Z  broesicke
    Revision 1.10  2006/06/02 08:12:20Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.9  2006/02/16 18:00:33Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.8  2005/07/19 11:27:30Z  strevisany
    Revision 1.7  2005/07/11 12:01:05Z  strevisany
    Revision 1.6  2005/07/04 09:44:57Z  strevisany
    Revision 1.5  2005/06/29 08:38:47Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/04/25 06:43:36Z  strevisany
    - CR/LF abgeglichen
    Revision 1.3  2005/04/19 07:48:11Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.2  2005/03/21 15:10:24Z  broesicke
    SVN Abgleich
    Revision 1.1  2005/03/17 09:49:29Z  broesicke
    Initial revision
    Revision 1.4  2005/03/16 06:54:02Z  broesicke
    bereinigt
    Revision 1.3  2005/03/12 19:37:11Z  strevisany
    Revision 1.2  2005/02/10 10:12:02Z  MPlein
    Neu von Bernd/Nils
    Revision 1.15  2005/01/28 14:35:56Z  broesicke
    d2n handle für D3
    Revision 1.14  2005/01/25 09:31:41Z  broesicke
    Revision 1.13  2004/12/22 07:47:45Z  broesicke
    LAPB
    Revision 1.12  2004/12/10 11:45:58Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.11  2004/11/18 14:14:13Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.10  2004/11/18 07:15:06Z  broesicke
    Revision 1.9  2004/11/05 10:31:25Z  broesicke
    Revision 1.8  2004/10/29 09:26:30Z  broesicke
    network side, TEI verify
    Revision 1.7  2004/10/21 09:55:15Z  broesicke
    Revision 1.6  2004/10/20 12:38:07Z  broesicke
    Revision 1.5  2004/06/17 08:29:11Z  broesicke
    Revision 1.4  2004/06/03 10:49:18Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.3  2004/06/01 11:49:34Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.2  2004/05/27 12:52:22Z  broesicke
    Revision 1.1  2004/05/24 08:36:04Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/**************************************************************************************\
 *
 * layer management: init, access to single D2 instances
 * 
\**************************************************************************************/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "frmcodec.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2_error.h"
#include "d2_debug.h"
#include "e1.h"
#if defined(D2L_NT)
#include "dconsts.h"
#include "e1_d2l.h"
#endif/*--- #if defined(D2L_NT) ---*/

d2l_mgmt_t g_d2l_mgmt;

#if !defined(C_PASSIV)
ctrlr_mgmt_t *gp_ctrlr = NULL;
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
ctrlr_mgmt_t *lm_get_d3n_ctrlr( unsigned char d3_ctrlr )
{
    unsigned int i;

    for ( i=0; i<g_d2l_mgmt.n_ctrlrs; i++ )
    {
        if ( d3_ctrlr == g_d2l_mgmt.ctrlrs[i]->d3_ctrlr )
            return g_d2l_mgmt.ctrlrs[i];
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
ctrlr_mgmt_t *lm_get_bchan_ctrlr( BCHAN BChan )
{
    unsigned int i;

    for ( i=0; i<g_d2l_mgmt.n_ctrlrs; i++ )
    {
        if ( BChan == g_d2l_mgmt.ctrlrs[i]->BChan )
            return g_d2l_mgmt.ctrlrs[i];
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * initialization of whole layer management
 * ====================================================================================
 * n_ctrlrs:            Anzahl der vorhandenen S0 
 * n_d2n:               Anzahl der verwaltbaren TEIs inklusive der FIX-TEIS
 * p_dchns:             zugeordneter D-channel
 *                      
 * FIX-TEIs:
 * - werden wie Auto-TEIs behandelt
 * - letzte Instanz in p_ctrlr->d2n[i] ist reserviert für !! ALLE !! FIX-TEIs
\*-------------------------------------------------------------------------------------*/
BOOL lm_init( s_d3_callbacks *p_d3_callbacks, unsigned int n_ctrlrs, unsigned char *p_dchns, int n_d2n )
{
	DWORD i;
#if ISIMPL( FIX_TEI )
    DWORD fix_tei;
#endif

	DBG( DID_TRC, ( HEAD_F "ctrlrs: %d, TEIs per controller: %d", HEAD, n_ctrlrs, n_d2n ));

    ASSERT( NULL != p_dchns );

	/* init array for d2 instance structs */
    ASSERT( n_ctrlrs > 0 ); 
    if ( n_ctrlrs == 0 )
        return FALSE;

#if !defined(C_PASSIV)
    ASSERT( n_ctrlrs == 1 );
#endif

#if ISIMPL( FIX_TEI )
    ASSERT(( n_d2n > 0 ) && ( n_d2n <= MAX_D2N ) && ( n_d2n > N_FIX_TEIS ));  /* mindestens eine Auto-Tei */ 
#else
    ASSERT(( n_d2n > 0 ) && ( n_d2n <= MAX_D2N )); 
#endif
    if ( n_d2n <= 0 )
        return FALSE;
    
    g_d2l_mgmt.n_ctrlrs = 0;
    g_d2l_mgmt.ctrlrs = ( ctrlr_mgmt_t ** ) MALLOC( sizeof( ctrlr_mgmt_t * ) * n_ctrlrs );
    if ( NULL == g_d2l_mgmt.ctrlrs )
    {
		STOP( "memory allocation" );
        return FALSE;
    }
    for ( i=0; i<n_ctrlrs; i++ )
    {   /* init controller management struct for each controller */ 
        ctrlr_mgmt_t *p_ctrlr;
        unsigned int j;

        g_d2l_mgmt.ctrlrs[i] = ( ctrlr_mgmt_t * ) MALLOC( sizeof( ctrlr_mgmt_t ));
        if ( NULL == g_d2l_mgmt.ctrlrs[i] )
        {
            STOP( "memory allocation" );
            return FALSE;
        }
        p_ctrlr = g_d2l_mgmt.ctrlrs[i];
        p_ctrlr->d3_ctrlr = i;

#if !defined(C_PASSIV)
        p_ctrlr->d1_activated = FALSE;
#endif  /* C_PASSIV */
        p_ctrlr->d2n_cnt = 0;
        p_ctrlr->d2n = ( s_d2n ** ) MALLOC( n_d2n * sizeof( s_d2n ** )); 
        if ( NULL == p_ctrlr->d2n )
        {
            STOP( "memory allocation" );
            return FALSE;
        }
        for ( j=0; j<(unsigned int)n_d2n; j++ )
        {
            p_ctrlr->d2n[j] = MALLOC( sizeof( s_d2n ));
            if ( p_ctrlr->d2n[j] == NULL )
            {
                STOP( "Creation of new d2 instance\n" )
                return FALSE;
            }
            p_ctrlr->d2n[j]->p_parent = p_ctrlr;
            d2n_init( p_ctrlr->d2n[j], j, p_d3_callbacks );
            p_ctrlr->d2n_cnt++;
        }
        /* Zuordnung controller <-> D-channel */ 
        p_ctrlr->BChan = p_dchns[i];
        DBG( DID_WAR, ( "controller %d -> DCHAN: %#x", i, p_ctrlr->BChan ));

#if defined(D2L_NT)
#if ISIMPL( FIX_TEI )
        /* wird initial mit TEI = TEI_INVALID belegt ( state = TEI_ASSIGNED ),
         *  bei D2-Verbindungsaufbau ( SABME mit anderer FIX-TEI ) wird diese neue TEI zugeordnet */ 
        fix_tei = FIX_TEI_UNASSIGNED;
        for ( j=FIRST_FIX_TEI_IDX( p_ctrlr ); j<p_ctrlr->d2n_cnt; j++ )
        {
            if ( FALSE == d2n_event_hdlr( p_ctrlr->d2n[j], E_MDL_ASSIGN_REQ_FIX, ( void * ) &fix_tei ))
            {
                STOP( "FIX_TEI init failed\n" );
                return FALSE;
            }
        }
#endif
#endif
#if defined(D2L_NT)
        timer_init( &p_ctrlr->tei_reassign_blocked_timer );
#if defined(D1_CLOSE_ON_INACTIVITY)
        timer_init( &p_ctrlr->d1_close_timer );
#endif
#endif
        g_d2l_mgmt.n_ctrlrs++;
    }
#if !defined(C_PASSIV)
    gp_ctrlr = g_d2l_mgmt.ctrlrs[0];
    if ( NULL == gp_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }
	gp_ctrlr->d1_activated = FALSE;
#endif
    /* 
     * version information 
     */ 
    g_d2l_mgmt.version_info.implementation = IMPLEMENTATION;
#if defined(VERSION_DEF)    
    g_d2l_mgmt.version_info.p_version = VERSION_DEF;
#else
    g_d2l_mgmt.version_info.p_version = "???";
#endif    
    DBG( DID_WAR, ( "\nD2-PROTOCOL-VERSION: {%s}", g_d2l_mgmt.version_info.p_version ));
    DBG( DID_WAR, ( "IMPL.: %s", get_deb_impl_str( )));
    DBG( DID_WAR, ( "handled controllers: %d, TEIs per controller: %d", g_d2l_mgmt.n_ctrlrs, n_d2n ));
#if defined(K1197) && (K1197 == ON)
    DBG( DID_WAR, ( "\n(VERSION FOR K1197)" ));
#endif
    return TRUE;
}
#if defined(D1_CLOSE_ON_INACTIVITY)
/*-------------------------------------------------------------------------------------*\
 * checks for any active d2 connection, if none -> starts d1_close_timer which on expiry 
 * calls D1_Close()
\*-------------------------------------------------------------------------------------*/
int d1_close_check( ctrlr_mgmt_t *p_ctrlr, DWORD timeout )
{
    unsigned i;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return FALSE;
    }

    DBG( DID_TRC, ( HEAD_F HEAD_CTRLR_F , HEAD, HEAD_CTRLR( p_ctrlr )));

    /* scan each d2n for state  */ 
	for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
	{
		if ( p_ctrlr->d2n[i] != NULL )
		{
            if ( p_ctrlr->d2n[i]->state > STATE_TEI_ASSIGNED )
            {
                DBG( DID_TRC, ( HEAD_F HEAD_CTRLR_F "at least on D2N is connected", HEAD, HEAD_CTRLR( p_ctrlr )));
                return FALSE;
            }
		}
	}
    timer_id_set_timeout( T_D1_CLOSE_ID, timeout );
    return timer_start( &p_ctrlr->d1_close_timer, T_D1_CLOSE_ID );
}
/*-------------------------------------------------------------------------------------*\
 * if closing is pending it is terminated
\*-------------------------------------------------------------------------------------*/
void d1_terminate_close_check( ctrlr_mgmt_t *p_ctrlr )
{
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }
    timer_stop( &p_ctrlr->d1_close_timer, T_D1_CLOSE_ID );
}
#endif

#if defined(C_PASSIV)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lm_exit( void )
{
	unsigned i;

	DBG( DID_TRC, ( "lm_exit" ));

	for ( i=0; i<g_d2l_mgmt.n_ctrlrs; i++ )
	{
		if ( NULL != g_d2l_mgmt.ctrlrs[i] )
		{
            unsigned int j;
            ctrlr_mgmt_t *p_ctrlr = g_d2l_mgmt.ctrlrs[i];

            if ( NULL == p_ctrlr->d2n )
                continue;

            for ( j=0; j<p_ctrlr->d2n_cnt; j++ )
            {
                d2n_deinit( p_ctrlr->d2n[j] );
                FREE( p_ctrlr->d2n[j] );
            }
            FREE( p_ctrlr->d2n );
		}
        FREE( g_d2l_mgmt.ctrlrs[i] );
	}
    FREE( g_d2l_mgmt.ctrlrs );
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
s_d2n *lme_get_d2n_by_handle( ctrlr_mgmt_t *p_ctrlr, unsigned int h_d2n )
{
	ASSERT( p_ctrlr != NULL );

	if ( h_d2n >= p_ctrlr->d2n_cnt  )
	{
		DBG( DID_ERR, ( "invalid handle by lme_get_d2n_by_handle" ));
		return NULL;
	}
	else
	{
		ASSERT( p_ctrlr->d2n[h_d2n] != NULL );
		return p_ctrlr->d2n[h_d2n];
	}
}
/*-------------------------------------------------------------------------------------*\
 * description: returns pointer to d2 instance struct
 * parameter:
 * return:
\*-------------------------------------------------------------------------------------*/
s_d2n *lme_get_d2n_by_tei( ctrlr_mgmt_t *p_ctrlr, DWORD tei )
{
	DWORD   i;

	ASSERT( p_ctrlr != NULL );

#if ISIMPL( FIX_TEI )
    if ( IS_FIX_TEI( tei ))
    {
	    ASSERT( FIRST_FIX_TEI_IDX( p_ctrlr ) < p_ctrlr->d2n_cnt );

        for ( i=FIRST_FIX_TEI_IDX( p_ctrlr ); i<p_ctrlr->d2n_cnt; i++ )
        {
            if ( p_ctrlr->d2n[i]->tei == tei )
            {
                return p_ctrlr->d2n[i];
            }
        }
        for ( i=FIRST_FIX_TEI_IDX( p_ctrlr ); i<p_ctrlr->d2n_cnt; i++ )
        {
            if ( p_ctrlr->d2n[i]->tei == FIX_TEI_UNASSIGNED )
            {
		        DBG( DID_TRC, ( "FIX-TEI: not found, returning first free (%d)", i ));
                return p_ctrlr->d2n[i];
            }
        }
		DBG( DID_ERR, ( "FIX-TEI: no resources available" ));
        return NULL;
    }
#endif
	for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
	{
		if ( p_ctrlr->d2n[i] != NULL )
		{
			if ( p_ctrlr->d2n[i]->tei == tei )
				return p_ctrlr->d2n[i];
		}
	}
	return NULL;
}
#if !defined(LAPB)
/*-------------------------------------------------------------------------------------*\
 * description: handling of received msg for LME ( SAPI = 63 )
 * parameter:   parsed data from D1
 * return:
\*-------------------------------------------------------------------------------------*/
void lme_frm_hdlr( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data )
{
	s_ctrl_data *p_ctrl;
    
    p_ctrl = &( p_frm_data->ctrl );
	if ( p_frm_data->tei == TEI_BROADCAST )
	{	/* msg. for tei assignment */
        if ( p_ctrl->frm_type == FRM_UI )
        {
            if ( FALSE == tei_msg_handler( p_ctrlr, p_frm_data ))
            {
                TRACE_LAPD_EXCEPT(( "Broadcast UI was not handled ... "));
            }
            return;
        }
#if !defined( NDEBUG )    
        else
			TRACE_LAPD_EXCEPT(( "invalid frame type for M_SAPI | TEI_BROADCAST"));
#endif    
	}
#if !defined( NDEBUG )    
	else
	{
		NOT_IMPLEMENTED(( "TEI != TEI_BROADCAST for M_SAPI" ))
	}
#endif    
}
#endif    
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
DWORD lm_get_version( void )
{
    return g_d2l_mgmt.version_info.implementation; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lm_reset_d2n( ctrlr_mgmt_t *p_ctrlr, DWORD reason )
{
    DWORD   i;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }

    DBG( DID_TRC, ( HEAD_F HEAD_CTRLR_F "", HEAD, HEAD_CTRLR( p_ctrlr ))); 

    for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
    {
        ASSERT( p_ctrlr->d2n[i] != NULL );
        if ( p_ctrlr->d2n[i] != NULL )
        {
            d2n_reset( p_ctrlr->d2n[i] );
            
            if ( p_ctrlr->d2n[i]->d3_callbacks.p_dl_release_ind != NULL )
            {
                p_ctrlr->d2n[i]->d3_callbacks.p_dl_release_ind( BUILD_D2_HANDLE( p_ctrlr->d2n[i] ), reason );
            }
        }
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lm_reset( DWORD reason )
{
    unsigned int ctrlr;

    for ( ctrlr=0; ctrlr<g_d2l_mgmt.n_ctrlrs ; ctrlr++ )
    {
        lm_reset_d2n( g_d2l_mgmt.ctrlrs[ctrlr], reason );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(C_PASSIV)
BOOL d2l_get_d1_state( void )
{
    return g_d2l_mgmt.ctrlrs[0]->d1_activated;
}
#endif  /* C_PASSIV */

#if ISIMPL( TIMER )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_scan_timer( void )
{
    DWORD i, ctrlr_idx;
    unsigned long event;
    
    if ( FALSE == g_d2l_mgmt.is_initialized )
    {
        DBG( DID_TRC, ("d2l_scan_timer: D2L not initialized.")); 
        return;
    }

    for ( ctrlr_idx=0; ctrlr_idx<g_d2l_mgmt.n_ctrlrs; ctrlr_idx++ )
    {
        ctrlr_mgmt_t *p_ctrlr = g_d2l_mgmt.ctrlrs[ctrlr_idx];

        if ( NULL == p_ctrlr )
        {
            ASSERT( 0 );
            return ;
        }
        
        for ( i=0; i<p_ctrlr->d2n_cnt; i++ )
        {
            ASSERT( p_ctrlr->d2n[i] != NULL );
            if (!( p_ctrlr && p_ctrlr->d2n[i] ))
            {
                DBG( DID_ERR, ( "d2l_scan_timer(1): %d %d\n", ctrlr_idx, i ));
                return ;
            }
            event = timer_get_event( &p_ctrlr->d2n[i]->timer );
            if ( event != (unsigned long)E_INVALID )
            {
                d2_timer_event( p_ctrlr->d2n[i], event );
            }
#if !defined(D2L_NT) && ISIMPL( TEI_VERIFY ) && !defined(LAPB)
            if (!( p_ctrlr && p_ctrlr->d2n[i] ))
            {
                DBG( DID_ERR, ( "d2l_scan_timer(2): %d %d\n", ctrlr_idx, i ));
                return ;
            }
            event = timer_get_event( &p_ctrlr->d2n[i]->tei_check_timer );
            if ( event != (unsigned long)E_INVALID )
            {
                ASSERT( event == E_T202 );
                lme_tei_check_timeout( p_ctrlr->d2n[i] );  
            }
#endif
#if defined(D2L_NT) && !defined(LAPB)    
            if (!( p_ctrlr && p_ctrlr->d2n[i] ))
            {
                DBG( DID_ERR, ( "d2l_scan_timer(3): %d %d\n", ctrlr_idx, i ));
                return ;
            }
            event = timer_get_event( &p_ctrlr->d2n[i]->tei_check_timer );
            if ( event != (unsigned long)E_INVALID )
            {
                lme_tei_check_timeout( p_ctrlr->d2n[i] );
            }
#endif
        }
#if defined(D2L_NT) && !defined(LAPB)    
        if (!( p_ctrlr ))
        {
            DBG( DID_ERR,( "d2l_scan_timer(4): %d %d\n", ctrlr_idx, i ));
            return ;
        }
        event = timer_get_event( &p_ctrlr->tei_reassign_blocked_timer );
        if ( event != (unsigned long)E_INVALID )
        {
            ASSERT( event == E_T202 );
            ASSERT( p_ctrlr->tei_reassign_blocked == TRUE );
            p_ctrlr->tei_reassign_blocked = FALSE;
        }
#if defined(D1_CLOSE_ON_INACTIVITY)
        /* scan timer in order to close D1 on d2l inactivity, i.e. no D2 connection is active */ 
        if (!( p_ctrlr ))
        {
            DBG( DID_ERR, ( "d2l_scan_timer(5): %d %d\n", ctrlr_idx, i ));
            return ;
        }
        event = timer_get_event( &p_ctrlr->d1_close_timer );
        if ( event != (unsigned long)E_INVALID )
        {
            ASSERT( event == E_T_D1_CLOSE );
            i = 0;
            /* falls ProfiVoip-Abbau: Test auf Aktivität aller TE */ 
#if ( CONFIG_FBOX_UBIK2 == 5 )
#define N_TE_CTRL NT_D_CHANNEL
#else
#define N_TE_CTRL 1
#endif                
            for ( i=0; i<N_TE_CTRL; i++ )
            {
                if ( 0 != D1_GetState( ChM_CreateChanId(ChC_DChanId, i ))) /* wenn externer S0 Ebene1 aktiv -> nicht abbauen */ 
                {
                    DBG( DID_INF, ( "terminating D1 close, TE: %#x is active", ( unsigned char ) ChM_CreateChanId(ChC_DChanId, i ))); 
                    timer_start( &p_ctrlr->d1_close_timer, T_D1_CLOSE_ID );
                    return;
                }
            }
            DBG( DID_INF, ("closing D1 for D-channel %#x ...", ( unsigned char ) p_ctrlr->BChan )); 
            D1_Close( p_ctrlr->BChan );
        }
#endif
#endif
    }
}
#else
void d2l_scan_timer( void ) { return; } 
#endif

