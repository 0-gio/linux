/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_debug.c 1.14 2006/06/06 10:43:33Z strevisany Exp $

    $Id: d2_debug.c 1.14 2006/06/06 10:43:33Z strevisany Exp $

    $Log: d2_debug.c $
    Revision 1.14  2006/06/06 10:43:33Z  strevisany
    Revision 1.13  2006/06/02 08:12:17Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.12  2005/07/11 12:01:03Z  strevisany
    Revision 1.11  2005/06/29 08:38:42Z  broesicke
    SVN-Abgleich
    Revision 1.10  2005/04/25 06:43:33Z  strevisany
    - CR/LF abgeglichen
    Revision 1.9  2005/04/19 07:48:09Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.8  2005/03/23 08:29:04Z  broesicke
    IMPLEMENT_DEBUG_FUNCTIONS
    Revision 1.7  2005/03/18 13:59:00Z  broesicke
    Revision 1.6  2005/03/18 13:05:18Z  broesicke
    Revision 1.5  2005/03/18 12:17:50Z  broesicke
    Revision 1.4  2005/03/18 11:38:02Z  broesicke
    Revision 1.3  2005/03/18 11:24:39Z  broesicke
    Revision 1.2  2005/03/17 13:17:56Z  broesicke
    D3-Msg-Name Trace korrigiert
    Revision 1.1  2005/03/17 09:49:23Z  broesicke
    Initial revision
    Revision 1.9  2005/03/12 19:37:11Z  strevisany
    Revision 1.8  2005/03/11 11:11:38Z  broesicke
    Revision 1.7  2005/03/10 17:06:22Z  strevisany
    Revision 1.6  2005/03/10 09:14:44Z  broesicke
    Revision 1.5  2005/03/08 16:55:12Z  strevisany
    Revision 1.4  2005/02/23 10:34:53Z  strevisany
    Revision 1.3  2005/02/10 10:44:40Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.17  2005/01/24 08:56:53Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.16  2004/12/22 07:47:43Z  broesicke
    LAPB
    Revision 1.15  2004/12/10 11:45:36Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.14  2004/12/02 13:32:10Z  broesicke
    Anpassung an C_PASSIV
    Revision 1.13  2004/11/29 07:41:36Z  broesicke
    Revision 1.12  2004/11/26 09:40:31Z  broesicke
    Revision 1.11  2004/11/19 13:33:02Z  broesicke
    Revision 1.10  2004/11/19 08:53:54Z  broesicke
    kein \n für C_PASSIV
    Revision 1.9  2004/11/18 14:14:11Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.8  2004/11/18 07:15:03Z  broesicke
    Revision 1.7  2004/10/29 09:26:27Z  broesicke
    network side, TEI verify
    Revision 1.6  2004/10/20 12:38:06Z  broesicke
    Revision 1.5  2004/08/26 15:52:04Z  strevisany
    Revision 1.4  2004/06/03 10:49:16Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.3  2004/05/27 12:52:14Z  broesicke
    Revision 1.2  2004/05/26 11:20:19Z  broesicke
    Revision 1.1  2004/05/24 08:35:59Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "stdarg.h"

#include "impl_def.h"
#include "d2l.h"
#include "x75.h"
#include "frmcodec.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "d2l_sysi.h"
#include "d2_error.h"

#include "d2_debug.h"
#if defined(TRACE_D3_MSG_NAME) 
#include "d3_etsi.h"
#include "d3_etsi_debug.h"
#endif
#if !defined(D2L_NT)
#define IMPLEMENT_DEBUG_FUNCTIONS
#endif


#if defined(C_PASSIV) && !defined(NDEBUG)
int vsnprintf(char *buf, size_t size, const char *fmt, va_list args);
#endif

static char g_deb_str[0x100];

#define DEF_IMPL_ENTRY( name_id ) { IMPL_##name_id, #name_id }

struct _deb_table db_table_implementation[] =
{
    DEF_IMPL_ENTRY( TIMER),
    DEF_IMPL_ENTRY( OWN_REC_BUSY ),
#if defined(LAPB)
    DEF_IMPL_ENTRY( FRM_FRMR_RSP_TX ),
#endif
    DEF_IMPL_ENTRY( FRM_FRMR_RSP_RX ),
    DEF_IMPL_ENTRY( FRM_XID ),
    DEF_IMPL_ENTRY( ESTAB_IN_MFE ),
    DEF_IMPL_ENTRY( PERSISTENT_DEACT ),
    DEF_IMPL_ENTRY( TEI_VERIFY ),
    DEF_IMPL_ENTRY( FIX_TEI ),
    DEF_IMPL_ENTRY( NONESS_EVENTS ),
    DEF_IMPL_ENTRY( TEI_ASSIGN_AWAITING ),
    DEF_IMPL_ENTRY( MDL_ERROR_IND ),
    DEF_IMPL_ENTRY( UI_DATA_REQ ),
    { EOT, NULL }
};

#define DEF_DEB_ENTRY( name_id ) { name_id, #name_id }
struct _deb_table err_ind_table[] =
{
    DEF_DEB_ENTRY( EI_D2_PROTOCOLL_ERR ),
    DEF_DEB_ENTRY( EI_D2_LEAN_FRM_EXCEPT ),
    DEF_DEB_ENTRY( EI_D1_ACTIVATION_TIMEOUT ),
    DEF_DEB_ENTRY( EI_D1_FRM_SENDING_FAILED ),
    DEF_DEB_ENTRY( EI_IQUEUE_FULL ),
    DEF_DEB_ENTRY( EI_UNSPECIFIED ),
    DEF_DEB_ENTRY( EOT )
};

struct _deb_table db_table_system_error[] =
{
    DEF_DEB_ENTRY(ERR_MEMORY_ALLOCATION),
    DEF_DEB_ENTRY(ERR_PH_LAYER_RESOURCE),
    DEF_DEB_ENTRY(ERR_IMPLEMENTATION),
    DEF_DEB_ENTRY(ERR_IQUEUE),
    DEF_DEB_ENTRY(EOT)
};

struct _deb_table db_table_d3_msg[] =
{
    DEF_DEB_ENTRY(D3_ALERTING),
    DEF_DEB_ENTRY(D3_CALL_PROCEEDING     ),
    DEF_DEB_ENTRY(D3_CONNECT             ),
    DEF_DEB_ENTRY(D3_CONNECT_ACKNOWLEDGE ),
    DEF_DEB_ENTRY(D3_PROGRESS            ),
    DEF_DEB_ENTRY(D3_SETUP              ), 
    DEF_DEB_ENTRY(D3_SETUP_ACKNOWLEDGE  ), 
    DEF_DEB_ENTRY(D3_RESUME             ), 
    DEF_DEB_ENTRY(D3_RESUME_ACKNOWLEDGE ), 
    DEF_DEB_ENTRY(D3_RESUME_REJECT      ), 
    DEF_DEB_ENTRY(D3_SUSPEND            ), 
    DEF_DEB_ENTRY(D3_SUSPEND_ACKNOWLEDGE), 
    DEF_DEB_ENTRY(D3_SUSPEND_REJECT     ), 
    DEF_DEB_ENTRY(D3_USER_INFORMATION   ), 
    DEF_DEB_ENTRY(D3_DISCONNECT         ), 
    DEF_DEB_ENTRY(D3_RELEASE            ), 
    DEF_DEB_ENTRY(D3_RELEASE_COMPLETE   ), 
    DEF_DEB_ENTRY(D3_RESTART            ), 
    DEF_DEB_ENTRY(D3_RESTART_ACKNOWLEDGE), 
    DEF_DEB_ENTRY(D3_SEGMENT            ), 
    DEF_DEB_ENTRY(D3_CONGESTION_CONTROL ), 
    DEF_DEB_ENTRY(D3_INFORMATION        ), 
    DEF_DEB_ENTRY(D3_FACILITY           ), 
    DEF_DEB_ENTRY(D3_NOTIFY             ), 
    DEF_DEB_ENTRY(D3_STATUS             ),     
    DEF_DEB_ENTRY(D3_STATUS_ENQUIRY     ), 
    DEF_DEB_ENTRY(EOT)
};

typedef struct
{
	e_mdl_error_ind err_code;
	int            err_name;
	char           *p_err_str;
} s_d2_error_ind_tab;

s_d2_error_ind_tab d2_error_ind_tab[] =
{
    { ERR_NO_IND              , 0 , "ERR_NO_IND" },
    { ERR_A_S_FRM_F1          , 'A', "ERR_A_S_FRM_F1              CLASS_UNSOLICETED_FRM" },
    { ERR_B_DM_FRM_F1         , 'B', "ERR_B_DM_FRM_F1             CLASS_UNSOLICETED_FRM" },
    { ERR_C_UA_FRM_F1         , 'C', "ERR_C_UA_FRM_F1             CLASS_UNSOLICETED_FRM" },
    { ERR_D_UA_FRM_F0         , 'D', "ERR_D_UA_FRM_F0             CLASS_UNSOLICETED_FRM" },
    { ERR_E_DM_FRM_F0         , 'E', "ERR_E_DM_FRM_F0             CLASS_UNSOLICETED_FRM" },
    { ERR_F_SABME_FRM         , 'F', "ERR_F_SABME_FRM             CLASS_REEST_FROM_PEER" },
    { ERR_G_SABME_FRM         , 'G', "ERR_G_SABME_FRM             CLASS_RETRANS_FAILED" },
    { ERR_H_DISC_FRM          , 'H', "ERR_H_DISC_FRM              CLASS_RETRANS_FAILED" },
    { ERR_I_STATUS_INQ        , 'I', "ERR_I_STATUS_INQ            CLASS_RETRANS_FAILED" },
    { ERR_J_NR                , 'J', "ERR_J_NR                    CLASS_OTHERS" },
    { ERR_K_FRMR_RESP         , 'K', "ERR_K_FRMR_RESP             CLASS_OTHERS" },
    { ERR_L_CTRL_INVALID      , 'L', "ERR_L_CTRL_INVALID          CLASS_OTHERS" },
    { ERR_M_ILLEGAL_INFO      , 'M', "ERR_M_ILLEGAL_INFO          CLASS_OTHERS" },
    { ERR_N_LEN               , 'N', "ERR_N_LEN                   CLASS_OTHERS" },
    { ERR_O_N201              , 'O', "ERR_O_N201                  CLASS_OTHERS" },

    {( e_mdl_error_ind ) EOT   , 0,   "invalid MDL ERROR IND"  }
};

#define DECLARE_FRM_TABLE( name_id ) { name_id, #name_id },
static struct _db_frm_table
{
	e_frm_types frm_type;
	const char *p_frm_name;
} frm_table[] =
{
	DECLARE_FRM_TABLE( FRM_I	)
	DECLARE_FRM_TABLE( FRM_RR	)
	DECLARE_FRM_TABLE( FRM_RNR	)
	DECLARE_FRM_TABLE( FRM_REJ	)
	DECLARE_FRM_TABLE( FRM_SABME)
	DECLARE_FRM_TABLE( FRM_DM	)
#if !defined(LAPB)
	DECLARE_FRM_TABLE( FRM_UI	)
#endif
	DECLARE_FRM_TABLE( FRM_DISC	)
	DECLARE_FRM_TABLE( FRM_UA	)
#if ISIMPL( FRM_FRMR_RSP_TX )|| ISIMPL( FRM_FRMR_RSP_RX )
	DECLARE_FRM_TABLE( FRM_FRMR	)
#endif
#if ISIMPL( FRM_XID )
	DECLARE_FRM_TABLE( FRM_XID	)
#endif

	DECLARE_FRM_TABLE(( e_frm_types ) EOT )
};


#define DECLARE_E_TABLE( name_id ) { name_id, #name_id },

struct _db_event_table
{
	e_event_no event;
	const char *p_event_str;
} db_event_table[] =
{
	DECLARE_E_TABLE( E_NO_EVENT )

	DECLARE_E_TABLE( E_PERSISTENT_DEACTIVATION )

    DECLARE_E_TABLE( E_MDL_REMOTE_TEI_CHECK_REQUEST )
#if !defined(D2L_NT) && ISIMPL(TEI_VERIFY)
    DECLARE_E_TABLE( E_TEI_VERIFY )
#endif
#if ISIMPL( FIX_TEI )
	DECLARE_E_TABLE( E_MDL_ASSIGN_REQ_FIX )
#endif
	DECLARE_E_TABLE( E_MDL_ASSIGN_REQ )
	DECLARE_E_TABLE( E_MDL_ASSIGN_IND )
	DECLARE_E_TABLE( E_MDL_ERROR_RSP )
    DECLARE_E_TABLE( E_MDL_REMOVE_REQ )

	DECLARE_E_TABLE( E_DL_ESTABLISH_REQ )
	DECLARE_E_TABLE( E_DL_RELEASE_REQ )
	DECLARE_E_TABLE( E_DL_DATA_REQ )
	DECLARE_E_TABLE( E_DL_ESTABLISH_CNF )
	DECLARE_E_TABLE( E_DL_ESTABLISH_IND )
	DECLARE_E_TABLE( E_DL_RELEASE_REQ )
	DECLARE_E_TABLE( E_DL_RELEASE_CNF )
	DECLARE_E_TABLE( E_DL_RELEASE_IND )
	DECLARE_E_TABLE( E_DL_DATA_REQ )
	DECLARE_E_TABLE( E_DL_DATA_IND )
	DECLARE_E_TABLE( E_DL_UI_DATA_REQ )
	DECLARE_E_TABLE( E_DL_UI_DATA_IND )

	DECLARE_E_TABLE( E_PH_ACTIVATE_REQ )
	DECLARE_E_TABLE( E_PH_ACTIVATE_IND )
	DECLARE_E_TABLE( E_PH_DEACTIVATE_IND )
	DECLARE_E_TABLE( E_PH_DATA_REQ )
	DECLARE_E_TABLE( E_PH_DATA_IND )

	DECLARE_E_TABLE( E_T200 )
#if defined(D2L_NT) && !defined(LAPB)
	DECLARE_E_TABLE( E_T201 )
	DECLARE_E_TABLE( E_T_D1_CLOSE )
#endif
#if !defined(LAPB)
	DECLARE_E_TABLE( E_T202 )
#endif
	DECLARE_E_TABLE( E_T203 )

	DECLARE_E_TABLE( E_FRM_I )
	DECLARE_E_TABLE( E_FRM_RR )
	DECLARE_E_TABLE( E_FRM_RNR )
	DECLARE_E_TABLE( E_FRM_REJ )
	DECLARE_E_TABLE( E_FRM_SABME )
	DECLARE_E_TABLE( E_FRM_DM )
	DECLARE_E_TABLE( E_FRM_UI )
	DECLARE_E_TABLE( E_FRM_DISC )
	DECLARE_E_TABLE( E_FRM_UA )
#if ISIMPL( FRM_FRMR_RSP_RX )
	DECLARE_E_TABLE( E_FRM_FRMR )
#endif
#if ISIMPL( FRM_XID )
	DECLARE_E_TABLE( E_FRM_XID )
#endif

	DECLARE_E_TABLE( E_FRM_REJ_COND )
#if ISIMPL(OWN_REC_BUSY)
    DECLARE_E_TABLE( E_CLR_OWN_REC_BUSY )
    DECLARE_E_TABLE( E_SET_OWN_REC_BUSY )
#endif

	DECLARE_E_TABLE( E_INVALID )
};

#define DEB_TAB_ENTRY( name_id ) { STATE_##name_id, #name_id },

struct _db_state_table
{
	e_d2n_state state;
	const char *p_name;
} db_state_table[] =
{
	DEB_TAB_ENTRY( NOT_INITIALIZED )
#if !defined(LAPB)
	DEB_TAB_ENTRY( TEI_NOT_ASSIGNED )
#if ISIMPL( TEI_ASSIGN_AWAITING )
	DEB_TAB_ENTRY( TEI_ASSIGN_AWAITING )
#endif
	DEB_TAB_ENTRY( ESTABLISH_AWAITING_TEI )
#endif
	DEB_TAB_ENTRY( TEI_ASSIGNED )
	DEB_TAB_ENTRY( AWAITING_ESTABLISHMENT )
	DEB_TAB_ENTRY( AWAITING_RELEASE )
	DEB_TAB_ENTRY( MULTIPLE_FRAME_ESTABLISHED )
#if ISIMPL( TIMER )
	DEB_TAB_ENTRY( TIMER_RECOVERY )
#endif

	{( e_d2n_state ) EOT, NULL }
};

#if defined(C_PASSIV) && !defined(NDEBUG)
/*--- * für C_PASSIV notwendig, da CA_PRINTF an jede Ausgabe \n anhängt  ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void db_dbg( char *format, ... )
{
    char buf[0x200];
    va_list argp;
    int n;

    assert( format != NULL );

    va_start( argp, format );
    n = vsnprintf( buf, sizeof( buf )-1, format, argp );
    va_end( argp );
    if ( n == -1 ) 
    {
        buf[sizeof(buf)-2] = '\n';
        buf[sizeof(buf)-1] = '\0';
    }
    /* level wird vorher behandelt */ 
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, DID_ERR, ( "%s" DBG_TIME_HEADER " %s\n", DBG_HEADER, DBG_TIME, buf )); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void db_trace_buf( char *comment, unsigned level, unsigned char *p_buf, unsigned len )
{
    char dest[0x200];

    if ( comment == NULL )
        comment = "";

    print_hex_buf( dest, sizeof( dest ), p_buf, len );
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, level, ( "%s%s"DBG_TIME_HEADER" %s [%s]\n", DBG_HEADER, DBG_LEVEL(level), DBG_TIME, comment, dest ));
}

#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *db_get_event_str( e_event_no event_no )
{
	unsigned i = 0;

	do
	{
		if ( db_event_table[i].event == event_no )
			return db_event_table[i].p_event_str;
		i++;
	} while ( db_event_table[i].event != (int)EOT );

	return "UNKNOWN EVENT";
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *db_get_frame_name( e_frm_types frm_type )
{
	unsigned i = 0;

	do
	{
		if ( frm_table[i].frm_type == frm_type )
			return frm_table[i].p_frm_name;
		i++;
	} while ( frm_table[i].frm_type != EOT );

	return "UNKNOWN FRM";
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *db_get_state_name( e_d2n_state state )
{
	unsigned i = 0;

	do
	{
		if ( db_state_table[i].state == MAIN_STATE( state ))
			return db_state_table[i].p_name;
		i++;
	} while ( db_state_table[i].state != EOT );

	return "UNKNOWN STATE";
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *db_get_deb_str( struct _deb_table *p_deb_table, int code )
{
   	unsigned i = 0;

    ASSERT( p_deb_table != NULL );

    while ( p_deb_table[i].code != (int)EOT )
    {
        if ( p_deb_table[i].code == code )
        {
            return p_deb_table[i].p_deb_str;
        }
        i++;
    }
	return "???";
}
/*-------------------------------------------------------------------------------------*\
 * Ausgabe von len Bytes in p_src als HEX "FF " nach p_dest
 * Anfügen von "..." falls unvollständig wegen dest_len < len * 3
 * return: Anzahl von geschriebenen Zeichen ohne '\0'
\*-------------------------------------------------------------------------------------*/
int print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len )
{
	char hex_chars[] = "0123456789ABCDEF";
	unsigned i, _len;
	int j;

	ASSERT( p_dest != NULL );
	ASSERT( p_src != NULL );
	ASSERT( dest_len > 3 );

	_len = ( dest_len - 1 ) / 3;
	_len = min( len, _len - 1 );   /* - 1 wegen Anfügen von "..." */

	for ( i=0; i<_len; i++ )
	{
		*p_dest++ = hex_chars[( *p_src & 0xf0 ) >> 4 ];
		*p_dest++ = hex_chars[*p_src & 0xf];
		*p_dest++ = ' ';
		p_src++;
	}
	j=0;
	if ( _len < len )
	{ /* unvollständig */
		for ( ; j<3; j++ )
			*p_dest++ = '.';
	}
	else
	{
		p_dest--;
		j--;
	}
	*p_dest = '\0';
	return i * 3 + j;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void db_trace_lapd_frm(
        unsigned dlevel __attribute__((unused)),
        const char *dir_str,
        s_frm_data *p_frm_data,
        const unsigned char *p_buf,
        unsigned len )
{
	char dbuf[0x20] = "";
	char d3buf[0x20] = "";

    ASSERT ( p_frm_data != NULL );
    ASSERT ( dir_str != NULL );

	if ( p_frm_data->frm_error != FRM_ERR_VALID )
	{
		TRACE_LAPD_EXCEPT(( "lapd frame error, no trace ... " ));
		return ;
	}
	print_hex_buf( dbuf, sizeof( dbuf ), p_buf, len );

#if defined(TRACE_D3_MSG_NAME) 
    if ( p_frm_data->ctrl.frm_type == FRM_I )
    {
        unsigned l;
        if ( len > 4 && p_buf != NULL )
            if ( *(p_buf + 4 ) == 0x08 )
            {
                l = *(p_buf + 4 + 1 );
                sprintf( d3buf, "(%s)", Name_MessageType_t_(( enum MessageType_t_ ) *( p_buf + 4 + l + 2 )));
            }
    }
#endif
    
#if !defined(LAPB)
	DBG( dlevel, ( "LAPD (%s):SAPI=%d,TEI=0x%X,CR=%d,(MSG=%s),NS=%d,NR=%d,PF=%d,LEN=%d,[%s] %s",
	    dir_str, p_frm_data->sapi, p_frm_data->tei, p_frm_data->cr,
		db_get_frame_name( p_frm_data->ctrl.frm_type ), p_frm_data->ctrl.ns, p_frm_data->ctrl.nr,
		p_frm_data->ctrl.pf, len, dbuf, d3buf )
	);
#else
	DBG( dlevel, ( "LAPB (%s): ADDR=%d,CR=%d,(MSG=%s),NS=%d,NR=%d,PF=%d,LEN=%d, [%s]",
	    dir_str,
        p_frm_data->tei,
        p_frm_data->cr,
		db_get_frame_name( p_frm_data->ctrl.frm_type ),
        p_frm_data->ctrl.ns,
        p_frm_data->ctrl.nr,
		p_frm_data->ctrl.pf,
        len,
        dbuf )
	);
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void db_trace_d2n( unsigned level __attribute__((unused)), s_d2n *p_d2n, e_event_no event_no  __attribute__((unused)))
{
    DWORD rep_ctr;
	ASSERT( p_d2n != NULL );

#if ISIMPL( TIMER )
    rep_ctr = p_d2n->rep_ctr;
#else
    rep_ctr = -1;
#endif

#if !defined(LAPB)
	DBG( level, ( "CTRLR=%d,D2N=%d,{%s},(%s),VS=%d,VA=%d,VR=%d,TEI=0x%X,RC=%d,D3I=%d,PB=%d,RX=%d,ap=%d,iq=%d",
        (( ctrlr_mgmt_t * ) p_d2n->p_parent)->d3_ctrlr,
	    p_d2n->handle, db_get_state_name( p_d2n->state ), db_get_event_str( event_no ),
		p_d2n->vs, p_d2n->va, p_d2n->vr, p_d2n->tei, rep_ctr, p_d2n->d3_initiated,
        p_d2n->peer_rec_busy, p_d2n->rej_exception, p_d2n->ackn_pending, p_d2n->iqueue.frms_to_send )
	);
#else
	DBG( level, ( "D2N=%d,{%s},(%s),VS=%d,VA=%d,VR=%d,ADDR=0x%X,RC=%d,D3I=%d,PB=%d,RX=%d,ap=%d,iq=%d",
	    p_d2n->handle, db_get_state_name( p_d2n->state ), db_get_event_str( event_no ),
		p_d2n->vs, p_d2n->va, p_d2n->vr, p_d2n->tei, rep_ctr, p_d2n->d3_initiated,
        p_d2n->peer_rec_busy, p_d2n->rej_exception, p_d2n->ackn_pending, p_d2n->iqueue.frms_to_send )
	);
#endif
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void db_trace_frm_error( s_frm_data *p_frm_data  __attribute__((unused)))
{
#if !defined(NDEBUG)
    if ( p_frm_data->frm_error & FRM_ERR_TYPE_INVALID )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_TYPE_INVALID" ));
    if ( p_frm_data->frm_error & FRM_ERR_LEN )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_LEN" ));
    if ( p_frm_data->frm_error & FRM_ERR_ILLEGAL_INFO )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_ILLEGAL_INFO" ));
    if ( p_frm_data->frm_error & FRM_ERR_N201 )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_N201" ));
    if ( p_frm_data->frm_error & FRM_ERR_SAPI )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_SAPI" ));
    if ( p_frm_data->frm_error & FRM_ERR_ADDR_LEN )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_ADDR_LEN" ));
    if ( p_frm_data->frm_error & FRM_ERR_MISSING_INFO )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_MISSING_INFO" ));
    if ( p_frm_data->frm_error & FRM_ERR_CR )
        DBG( DID_INF, ("Error in incomming frame: FRM_ERR_CR" ));
#endif/*--- #if !defined(NDEBUG) ---*/
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *db_mdl_error_ind( s_d2n *p_d2n, e_mdl_error_ind err_ind )
{
    unsigned i = 0;

    PARAM_NOT_USED(p_d2n);

    while ( d2_error_ind_tab[i].err_code != EOT )
    {
        if ( d2_error_ind_tab[i].err_code == err_ind )
        {
            break;
        }
        i++;
    }
    return d2_error_ind_tab[i].p_err_str;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *get_deb_str( struct _deb_table *p_deb_table, int code )
{
   int i;
   ASSERT( p_deb_table != NULL );

   i = 0;
   while ( p_deb_table[i].code != (int)EOT )
   {
       if ( p_deb_table[i].code == code )
       {
           return  p_deb_table[i].p_deb_str;
       }
       i++;
   }
   return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *get_deb_impl_str( void )
{
   int i;
   DWORD impl;

   impl = g_d2l_mgmt.version_info.implementation;
   g_deb_str[0] = '\0';

   i = 0;
   while ( db_table_implementation[i].code != (int)EOT )
   {
       if ( db_table_implementation[i].code & impl )
       {
           strcat( g_deb_str, " " );
           strcat( g_deb_str, db_table_implementation[i].p_deb_str );
       }
       i++;
   }
   return g_deb_str;
}

