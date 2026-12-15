/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_debug.h 1.11 2006/10/16 11:25:22Z broesicke Exp $

    $Id: d2_debug.h 1.11 2006/10/16 11:25:22Z broesicke Exp $

    $Log: d2_debug.h $
    Revision 1.11  2006/10/16 11:25:22Z  broesicke
    Revision 1.10  2006/07/12 07:10:45Z  strevisany
    - Virtuelle BChans fuer SIP-controller
    Revision 1.9  2006/06/02 11:50:34Z  broesicke
    Revision 1.8  2006/06/02 08:44:41Z  strevisany
    Revision 1.7  2006/06/02 08:12:18Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.6  2005/07/21 11:00:05Z  strevisany
    Revision 1.5  2005/06/29 08:38:43Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/06/21 13:53:45Z  strevisany
    Revision 1.3  2005/04/25 06:43:34Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/18 11:32:47Z  broesicke
    trace D3 Msg.-name
    Revision 1.1  2005/03/17 09:50:31Z  broesicke
    Initial revision
    Revision 1.9  2005/03/12 19:37:11Z  strevisany
    Revision 1.8  2005/03/11 11:19:26Z  broesicke
    Revision 1.7  2005/03/10 17:06:23Z  strevisany
    Revision 1.6  2005/03/10 09:14:45Z  broesicke
    Revision 1.5  2005/03/08 16:55:12Z  strevisany
    Revision 1.4  2005/03/04 15:15:28Z  MPlein
    -BR/MP: Debugs entfernt
    Revision 1.3  2005/02/10 10:44:40Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.20  2004/12/10 11:45:33Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.19  2004/12/02 13:33:25Z  broesicke
    Anpassung an C_PASSIV
    Revision 1.18  2004/11/29 07:41:06Z  broesicke
    Revision 1.17  2004/11/26 09:40:30Z  broesicke
    Revision 1.16  2004/11/22 14:58:18Z  broesicke
    Revision 1.15  2004/11/18 14:14:00Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.14  2004/11/18 07:15:01Z  broesicke
    Revision 1.13  2004/10/29 09:26:24Z  broesicke
    network side, TEI verify
    Revision 1.12  2004/10/20 12:38:06Z  broesicke
    Revision 1.11  2004/10/18 09:08:15Z  broesicke
    Revision 1.10  2004/10/12 14:02:22Z  broesicke
    Revision 1.9  2004/08/27 12:00:41Z  strevisany
    Revision 1.8  2004/08/03 13:19:23Z  ugillieron
    Revision 1.7  2004/07/28 06:02:04Z  broesicke
    Revision 1.6  2004/07/23 08:57:54Z  broesicke
    Revision 1.5  2004/05/28 13:34:18Z  broesicke
    Revision 1.4  2004/05/28 12:30:49Z  broesicke
    Revision 1.3  2004/05/27 13:30:05Z  broesicke
    Revision 1.2  2004/05/27 12:52:38Z  broesicke
    Revision 1.1  2004/05/24 08:35:25Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _D2_DEBUG_H
#define _D2_DEBUG_H
#ifdef __cplusplus
extern "C" {
#endif

#include "lower.h"
#include "debug.h"
    

#define DID_ERR    DEBUG_LEVEL_ERROR
#define DID_WAR    DEBUG_LEVEL_WARNING
#define DID_INF    DEBUG_LEVEL_INFO
#define DID_TRC    DEBUG_LEVEL_TRACE
#define DID_OFF    (DEBUG_LEVEL_TRACE+1)

#define ERR    DEBUG_LEVEL_ERROR
#define WAR    DEBUG_LEVEL_WARNING
#define INF    DEBUG_LEVEL_INFO
#define TRC    DEBUG_LEVEL_TRACE

#define D3_ALERTING                    0x01  
#define D3_CALL_PROCEEDING             0x02 
#define D3_CONNECT                     0x07 
#define D3_CONNECT_ACKNOWLEDGE         0x0F 
#define D3_PROGRESS                    0x03 
#define D3_SETUP                       0x05 
#define D3_SETUP_ACKNOWLEDGE           0x0D 
#define D3_RESUME                      0x26 
#define D3_RESUME_ACKNOWLEDGE          0x2E 
#define D3_RESUME_REJECT               0x22 
#define D3_SUSPEND                     0x25 
#define D3_SUSPEND_ACKNOWLEDGE         0x2D 
#define D3_SUSPEND_REJECT              0x21 
#define D3_USER_INFORMATION            0x20 
#define D3_DISCONNECT                  0x45 
#define D3_RELEASE                     0x4D 
#define D3_RELEASE_COMPLETE            0x5A 
#define D3_RESTART                     0x46 
#define D3_RESTART_ACKNOWLEDGE         0x4E 
#define D3_SEGMENT                     0x60 
#define D3_CONGESTION_CONTROL          0x79 
#define D3_INFORMATION                 0x7B 
#define D3_FACILITY                    0x62 
#define D3_NOTIFY                      0x6F 
#define D3_STATUS                      0x7D 
#define D3_STATUS_ENQUIRY              0x75 

/* for setting special units temp. higher */ 
#define DID_TEI_CHECK DID_INF

#define D2L_TRACE_HEADER
#define D2L_TRACE_LEVEL
#if !defined(C_PASSIV)
#define D2L_TRACE_TIME
#endif
#if defined(NT_D_CHANNEL)
#define TRACE_D3_MSG_NAME
#endif

#if defined(C_PASSIV)

void db_set_level( unsigned level );
void db_dbg( char *format, ... );
void db_trace_buf( char *comment, unsigned level, unsigned char *p_buf, unsigned len );
#endif
struct _deb_table
{
    int code;
    char *p_deb_str;
};

extern struct _deb_table err_ind_table[];
extern struct _deb_table db_table_system_error[];
const char *db_get_event_str( e_event_no event );
const char *db_get_frame_name( e_frm_types frm_type );
const char *db_get_state_name( e_d2n_state state );
int print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len );
void db_trace_d2n( unsigned level, s_d2n *p_d2n, e_event_no event_no );
void db_trace_frm_error( s_frm_data *p_frm_data );
char *db_mdl_error_ind( s_d2n *p_d2n, e_mdl_error_ind err_ind );
char *get_deb_str( struct _deb_table *p_deb_table, int code );
void db_trace_lapd_frm( unsigned dlevel, const char *dir_str, s_frm_data *p_frm_data, const unsigned char *p_buf, unsigned len );
char *get_deb_impl_str( void );

#if defined(D2L_TRACE_HEADER)
#define DBG_HEADER              "[D2L]"
#else
#define DBG_HEADER              ""
#endif

#if defined(D2L_TRACE_LEVEL)
#define DBG_LEVEL_FORMAT       "%s"
#define DBG_LEVEL( level )   \
            level == DID_ERR ? "[E]" : \
            level == DID_WAR ? "[W]" : \
            level == DID_INF ? "[I]" : \
            level == DID_TRC ? "[T]" : "[?]"
#else
#define DBG_LEVEL_FORMAT        ""
#define DBG_LEVEL               ""
#endif

#if defined(D2L_TRACE_TIME)
#define DBG_TIME_HEADER     "[%d]"
#define DBG_TIME CA_MSEC( )
#else
#define DBG_TIME_HEADER     "%s"
#define DBG_TIME            ""
#endif

#if !defined(NDEBUG)
#define HEAD_F "[D2L: %s] "
#define HEAD_CTRLR_F "(%d) "
#define HEAD_CTRLR( p_ctrlr ) (p_ctrlr)->d3_ctrlr
#if defined( __linux__ )
#define HEAD __func__
#else
#define HEAD ""
#endif
#define _LF_ "\n"

#if defined(C_PASSIV)
/* #define TRACE_ALLOC */ /* Anzahl allozierter Buffer wird bei Transfer_Alloc und Transfer_Unlink angezeigt */ 
#define DBG(level,params)  \
{ \
    if ( BT_DebugLevel[DEBUG_ID_D2L][DEBUG_SUBID_D2L_GLOBAL] >= (level)) { \
        db_dbg params ; \
    } \
}
#define _DBG( level, params )\
{ \
    if ( BT_DebugLevel[DEBUG_ID_D2L][DEBUG_SUBID_D2L_GLOBAL] >= (level)) { \
        CA_PRINTF params; \
    } \
}
#else
#define DBG(level,params) \
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, level, ( "%s%s" DBG_TIME_HEADER " ", DBG_HEADER, DBG_LEVEL( level ), DBG_TIME )); \
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, level, params ); \
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, level, ("\n" ));
#endif

#define EVENT_IGNORED( state, event ) \
    DBG( DID_INF, ( "IGNORED: (%s) {%s}", db_get_event_str( event), db_get_state_name(state)))

#define TRACE_LAPD_EXCEPT(str)  \
    DBG( DID_INF, ( "LAPD_EXCEPT: %s", str ));

#if !defined(C_PASSIV)
#define TRACE_BUF( comment,level,buf,len )  \
    D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, level, ( "%s%s"DBG_TIME_HEADER"%s [%*B]\n", DBG_HEADER, DBG_LEVEL( level ), DBG_TIME, comment, (len), buf ));
#else
#define TRACE_BUF( comment,level,buf,len )  \
    db_trace_buf( comment, level, buf, len )
#endif

#define TRACE_X75_FRM( dir_str, p_frm_data, p_buf, len ) \
	db_trace_lapd_frm( DID_INF, dir_str, p_frm_data, p_buf, len );

#define TRACE_IN_EVENT( p_d2n, event_no, state ) \
	DBG( DID_INF, ( "(%d/%d, EVENT IN: %s), {%s}", (( ctrlr_mgmt_t * ) p_d2n->p_parent )->d3_ctrlr, p_d2n->handle, db_get_event_str( event_no ), db_get_state_name(state)));
#define TRACE_OUT_EVENT( p_d2n, event_no ) \
	DBG( DID_INF, ( "(%d/%d, EVENT OUT: %s)", (( ctrlr_mgmt_t * ) p_d2n->p_parent )->d3_ctrlr, p_d2n->handle, db_get_event_str( event_no )))

#define TRACE_FRM_ERROR( p_frm_data ) \
    db_trace_frm_error( p_frm_data )

#define TRACE_D2N( level, p_d2n, event_no ) \
    db_trace_d2n( level, p_d2n, event_no )

#define STOP(msg) \
	{				  \
		DBG( DID_ERR, ("[D2L] {FATAL LOGICAL ERROR} %s", msg ));\
		ASSERT( 0 );			  \
	}

#define NOT_IMPLEMENTED(msg) \
    { \
	D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, DEBUG_LEVEL_ERROR, ( "[D2L] NOT IMPLEMENTED: ")); \
	D_PRINTF_D2L(DEBUG_SUBID_D2L_GLOBAL, DEBUG_LEVEL_ERROR, ( "%s \n", msg )); \
    }

#else  /* NDEBUG */

#define DBG(level,params)
#define EVENT_IGNORED( state, event )

#define TRACE_BUF( comment,level,buf,len )
#define TRACE_X75_FRM( dir_str, p_frm_data, p_buf, len )
#define TRACE_IN_EVENT( p_d2n, event_no, state )
#define TRACE_OUT_EVENT( p_d2n, event_no )
#define TRACE_D2N( level, p_d2n, event_no )
#define TRACE_FRM_ERROR( p_frm_data )
#define NOT_IMPLEMENTED(msg)
#define TRACE_LAPD_EXCEPT(str)

#define STOP(msg) \
    {                 \
        ASSERT( 0 );  \
    }

#endif

#ifdef __cplusplus
}
#endif
#endif /* #ifndef _D2_DEBUG_H */
