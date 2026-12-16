/*-------------------------------------------------------------------------------------*\
 * debug functionality for the delic interface
\*-------------------------------------------------------------------------------------*/
#ifndef DELIC_DEBUG_H
#define DELIC_DEBUG_H

#if !defined(NDEBUG) || defined(PROCFS_PRINT_IOM_2000_STAT)
typedef struct
{
    int val;
    char *p_str;
} dbg_table_t;   

extern dbg_table_t g_dbg_vchn_states[];
char *dbg_get_str( dbg_table_t *p_dbg_table, int val );

#endif

#if !defined(NDEBUG)

#define TRACE_ALLOC

#if !defined(__GNUC__)
#error written for GNU C compiler only 
#endif

#include "debug.h"

#define ASSERT (void) _ASSERT

void ubik2_DebugPrintf(const char *format, ...);

#define DBG_INIT( level ) dbg_init( level )

#define DBG_HAS_LEVEL( level )  (( BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MAIN] >= level ) ? 1 : 0 )

#define XPRINTF( a ) BLK_PRINTF a

#undef  D_PRINTF
#define D_PRINTF(id, level, params) if(BT_DebugLevel[id][DEBUG_SUBID_BLK_MAIN]>=(level)) BLK_PRINTF params

#define ERR  DEBUG_LEVEL_ERROR
#define WRN  DEBUG_LEVEL_WARNING
#define INF  DEBUG_LEVEL_INFO
#define TRC  DEBUG_LEVEL_TRACE
#define OFF  (DEBUG_LEVEL_TRACE+1)

#define TRC_INIT        OFF
#define TRC_HDLC_MSGS   OFF
#define TRC_HDLC        OFF
#define TRC_X31         TRC

#undef DELIC_HEADER
#define DELIC_TRACE_TIME

#if defined(DELIC_HEADER)
#if defined(DELIC_TRACE_TIME)
#define DEB_DELIC_HEADER( level ) \
    D_PRINTF(DEBUG_ID_BLK, level, ("[DELIC][%s][%d] ", \
                ( level == DID_ERR ) ? "ERR" : \
                ( level == DID_WARN ) ?  "WAR" : \
                ( level == DID_INFO ) ?  "INF" : "TRC", \
                CA_MSEC()))
#else    
#define DEB_DELIC_HEADER( level ) \
    D_PRINTF(DEBUG_ID_BLK, level, ("[DELIC][%s] ", \
                ( level == DID_ERROR ) ? "ERR" : \
                ( level == DID_WARN ) ?  "WAR" : \
                ( level == DID_INFO ) ?  "INF" : "TRC", \
                 ));
#endif
#else
#define DEB_DELIC_HEADER( level )
#endif

#define _LF_ "\n"
#define DBG(level,params) do { D_PRINTF( DEBUG_ID_BLK, level, params ); } while ( 0 ) 
/* #define ASSERT( expr ) (!(expr)?DELIC_PRINTF("%s(%d): assert (%s) failed\n", __FILE__, __LINE__, #expr):((void)0))  */

#define DUMP_MAILBOX_IND( dbg_level, p_mailb ) dbg_dump_mb( NULL, p_mailb, dbg_level )
#define DUMP_MAILBOX_CMD( dbg_level, p_mailb ) dbg_dump_mb( NULL, p_mailb, dbg_level )

#define DUMP_MAILBOX( dbg_level, p_mailb ) dbg_dump_mb( p_mailb, dbg_level )

/*-------------------------------------------------------------------------------------*\
 * globals
\*-------------------------------------------------------------------------------------*/
extern dbg_table_t g_dbg_table_error_ind[];
extern dbg_table_t g_dbg_table_fw_version[];
extern dbg_table_t g_dbg_table_inds[];
extern dbg_table_t g_dbg_table_cmds[]; 
extern dbg_table_t g_dbg_vchn_event[];
extern dbg_table_t g_dbg_dtmf_chns[];
extern dbg_table_t g_dbg_chn_modes[];
extern dbg_table_t g_dbg_tccr_mode[];
extern dbg_table_t g_dbg_proto[];
extern dbg_table_t g_dbg_substates[];

/*-------------------------------------------------------------------------------------*\
 * functions
\*-------------------------------------------------------------------------------------*/
static inline char *dbg_get_delic_state( void )
{
    return g_delic_ctrl.state == DELIC_S_INITIAL ? "INITIAL" :
           g_delic_ctrl.state == DELIC_S_IRQ ? "IRQ enabled" : 
           g_delic_ctrl.state == DELIC_S_AUTOPOLL ? "polling automaticlly" : "__INVALID__" ;
}

void dbg_dump_vchn( int level, char *text, vchn_ctrl_t *p_vchn );
void dbg_dump_hchn( int level, hchn_ctrl_t *p_hchn );
void dbg_dump_mailb( int type );
int  dbg_print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len );
void dbg_dump_hdlc_buf( int level, char *text, hchn_ctrl_t *p_hchn, int dir );
void dbg_dump_conf( const char *str, int level, int ct_idx );
void dbg_init( unsigned int level );

#define DBG_HDLC_CHN( lvl, p ) dbg_dump_hchn( lvl, p )
#define DBG_VIP_CHN( lvl, text, p ) dbg_dump_vchn( lvl, ( char * ) text, p )
#define DBG_HDLC_BUF( lvl, text, p_hchn, dir ) dbg_dump_hdlc_buf( lvl, text, p_hchn, dir )

#define HEAD_F "{BLK: %s} "
#define HEAD __func__
#define VHEAD_F "(vchn: %d) "
#define VHEAD( p ) p->addr.chn
#define CHAN_HF "(chan: 0x%x) "
#define CHAN_H( b ) ((unsigned char)(b))
#define HDLC_HF "(hchn: %d) "
#define HDLC_H( b ) (b->chn)
#define HEAD_BCHAN_F "(bchan: 0x%X) "
#define HEAD_BCHAN(bchan) ( unsigned char )( bchan )
#if defined( _USE_3PTY_ )
#define DUMP_CONF( str, lvl, idx ) dbg_dump_conf( str, lvl, idx )
#define HEAD_3PTY_F "[3PTY: %u]"
#define HEAD_3PTY( idx ) (idx)
#endif

#define NOT_IMPLEMENTED( )  DBG( WRN, ( HEAD_F " %s:%d, not implemented"_LF_, HEAD, __FILE__, __LINE__ ))
#define FATAL_ERROR( )  DBG( ERR, ( "FATAL ERROR at %s:%d \n", __FILE__, __LINE__ ))

#else /* NDEBUG */ 

#define DBG_INIT( level )
#define XPRINTF( a ) 
#define DBG(level,params)
#define ASSERT( a )
#define NOT_IMPLEMENTED( )
#define DUMP_MAILBOX_IND( dbg_level, p_mailb ) 
#define DUMP_MAILBOX_CMD( dbg_level, p_mailb ) 

#define DBG_HDLC_CHN( lvl, p )
#define DBG_VIP_CHN( lvl, text, p )
#define DBG_HDLC_BUF( lvl, text, p_hchn, dir )
#define FATAL_ERROR( )
#define DUMP_CONF( str, lvl, idx )

#define DBG_HAS_LEVEL( level )  0

#endif

char *get_mode_str( vchn_ctrl_t *p_vchn );

#endif /*--- _DELIC_DEBUG_H ---*/
