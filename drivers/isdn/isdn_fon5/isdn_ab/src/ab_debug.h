/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/ab_debug.h 1.43 2006/10/16 17:15:47Z strevisany Exp $

    $Id: ab_debug.h 1.43 2006/10/16 17:15:47Z strevisany Exp $

    $Log: ab_debug.h $
    Revision 1.43  2006/10/16 17:15:47Z  strevisany
    Revision 1.42  2006/06/27 14:22:30Z  strevisany
    Revision 1.41  2006/05/31 10:04:27Z  strevisany
    Revision 1.40  2006/02/16 10:46:02Z  broesicke
    Revision 1.39  2005/12/13 15:17:21Z  strevisany
    Revision 1.38  2005/11/18 13:12:22Z  strevisany
    Revision 1.37  2005/11/09 10:28:10Z  strevisany
    Revision 1.36  2005/09/27 14:44:32Z  strevisany
    Revision 1.35  2005/09/01 11:47:22Z  strevisany
    Revision 1.34  2005/08/25 07:46:55Z  strevisany
    Revision 1.33  2005/08/23 15:18:32Z  strevisany
    Revision 1.32  2005/08/17 09:13:23Z  strevisany
    Revision 1.31  2005/07/21 10:58:58Z  strevisany
    Revision 1.30  2005/07/19 11:29:40Z  strevisany
    Revision 1.29  2005/07/14 13:47:19Z  strevisany
    Revision 1.28  2005/07/13 16:02:45Z  strevisany
    Revision 1.27  2005/07/11 12:01:46Z  strevisany
    Revision 1.26  2005/07/06 11:51:13Z  strevisany
    Revision 1.25  2005/07/06 10:56:29Z  strevisany
    Revision 1.24  2005/07/06 10:52:57Z  strevisany
    Revision 1.23  2005/07/01 09:41:51Z  strevisany
    Revision 1.22  2005/06/27 13:34:11Z  strevisany
    Revision 1.21  2005/06/10 12:02:29Z  strevisany
    Revision 1.20  2005/05/30 13:33:20Z  strevisany
    Revision 1.19  2005/05/25 08:42:08Z  strevisany
    Revision 1.18  2005/03/14 12:49:24Z  strevisany
    Revision 1.17  2004/11/08 14:10:24Z  ugillieron
    Revision 1.16  2004/10/20 12:38:07Z  broesicke
    Revision 1.15  2004/10/19 07:27:46Z  broesicke
    Revision 1.14  2004/10/18 14:55:34Z  broesicke
    Revision 1.13  2004/10/18 10:28:01Z  broesicke
    Revision 1.12  2004/10/12 15:02:17Z  broesicke
    Revision 1.11  2004/10/04 14:10:27Z  broesicke
    Revision 1.10  2004/09/20 12:04:50Z  broesicke
    Revision 1.9  2004/09/16 13:42:26Z  broesicke
    Revision 1.8  2004/09/10 12:33:20Z  broesicke
    Revision 1.7  2004/09/07 14:08:10Z  broesicke
    Revision 1.6  2004/09/06 09:14:09Z  broesicke
    Revision 1.5  2004/08/30 12:20:24Z  broesicke
    Revision 1.4  2004/08/09 13:02:07Z  broesicke
    Revision 1.3  2004/08/04 12:08:47Z  broesicke
    Revision 1.2  2004/08/04 09:19:08Z  broesicke
    Revision 1.1  2004/07/29 08:03:38Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _AB_DEBUG_H
#define _AB_DEBUG_H

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(NDEBUG) || defined( DBG_FORCE )

#include "debug.h"

#if defined(_USE_FPGA_) || defined(_USE_DELIC_)
#define AB_PRINTF ubik2_DebugPrintf 
/* #define AB_PRINTF printk   */
#define XPRINTF( a ) AB_PRINTF a
// #define XPRINTF( a ) 
//

#undef D_PRINTF
#define D_PRINTF(id, subid, level, params) if(BT_DebugLevel[id][subid] >= (level)) { AB_PRINTF params; } 
#endif

#define DID_ERR   DEBUG_LEVEL_ERROR
#define DID_WARN  DEBUG_LEVEL_WARNING
#define DID_INFO  DEBUG_LEVEL_INFO
#define DID_TRC   DEBUG_LEVEL_TRACE

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(_USE_FPGA_) && !defined(_USE_DELIC_)
#define DID_CODECS  DEBUG_LEVEL_TRACE
#define DID_CLIP    DEBUG_LEVEL_TRACE
#define DID_3PTY    DEBUG_LEVEL_TRACE
#else
#define DID_3PTY    DEBUG_LEVEL_INFO
#define DID_ROUTE   DEBUG_LEVEL_TRACE
#endif

#define DID_LMR     DEBUG_LEVEL_INFO

// #define USE_STATISTIC  
#if defined(USE_STATISTIC)
// #define STAT_POWER 
#define POWER_STEP 5

typedef enum 
{
    L_UL = 0,
    L_BLK,
    N_LOCATIONS
} stat_locations_t;

#define N_STATISTIC_CHANS 50
typedef struct 
{
    int chan;
    unsigned n;
    unsigned long power;
} cocalls_t;
   
typedef struct 
{
    unsigned n;             /* number of calls */
    unsigned n_cochans;     /* Anzahl verschiedener cochans */ 
    cocalls_t cochans[10];
} statistic_t;
#endif

typedef struct _deb_table 
{
    int value;
    char *p_string;
} t_deb_table;   

#define AB_TRACE_TIME
#undef AB_HEADER

#if defined(AB_HEADER)
#if defined(AB_TRACE_TIME)
#define DEB_AB_HEADER( level ) \
    D_PRINTF(DEBUG_ID_AB, DEBUG_SUBID_AB, level, ("[AB][%s][%d] ", \
                ( level == DID_ERR ) ? "ERR" : \
                ( level == DID_WARN ) ?  "WAR" : \
                ( level == DID_INFO ) ?  "INF" : "TRC", \
                clock()))
#else    
#define DEB_AB_HEADER( level ) \
    D_PRINTF(DEBUG_ID_AB, DEBUG_SUBID_AB, level, ("[AB][%s] ", \
                ( level == DID_ERROR ) ? "ERR" : \
                ( level == DID_WARN ) ?  "WAR" : \
                ( level == DID_INFO ) ?  "INF" : "TRC", \
                 ));
#endif
#else
#define DEB_AB_HEADER( level )
#endif

#if !defined(_USE_FPGA_) && !defined(_USE_DELIC_)
#define _LF_
#define DBG(level,params) \
    { \
    DEB_AB_HEADER( level ) \
    D_PRINTF(DEBUG_ID_AB, DEBUG_SUBID_AB, level, params ) \
	D_PRINTF(DEBUG_ID_AB, DEBUG_SUBID_AB, level, ("\n")) \
    }
#else
#define _LF_ "\n"
#define DBG(level,params) \
    { \
    D_PRINTF(DEBUG_ID_AB, DEBUG_SUBID_AB, level, params ) \
    }
#endif

#if !defined(_USE_FPGA_)
#define DBG_AB_STATE(level, comment, state ) \
    dbg_print_ab_state( level, comment, state ) 
#endif

#if !defined(_USE_FPGA_)
extern t_deb_table dbg_dtmf_states[];
extern t_deb_table g_debug_rx_slot[];
extern t_deb_table g_debug_tx_slot[];
extern t_deb_table g_debug_rx_unit[];
extern t_deb_table dbg_dtmf_res[];
#else
extern t_deb_table dbg_fpga_reg[];
extern t_deb_table dbg_fpga_pots_state[];
#endif

extern t_deb_table g_debug_ul_chans[];

char *dbg_value( t_deb_table *p_deb_table, unsigned int value );
#if !defined(_USE_DELIC_)
char *dbg_ab_state( unsigned state, char *p_dest, unsigned max_len );
#endif
#if defined(_USE_FPGA_)
void dbg_fpga_dump_regs( const char *comment );
void dbg_dump_routing_table( int chan, const char *func, unsigned int line );
void dbg_dump_slot_chans( int slot );

#if defined(USE_STATISTIC)
void ab_statistic_reset( stat_locations_t loc, int chan, int dir );
void ab_statistic_add_call( stat_locations_t loc, int chan, int dir, int cochan, short *p_data );
void ab_statistic_print( unsigned chan_types );
#endif

// void dbg_assert( int condition );
#define DIR_STR(dir) ( dir == _SRC_ ? "_SRC_" : "_DST_" )
#define DBG_DUMP_FPGA( level, a )
// #define DBG_DUMP_FPGA( level, a )   if ( BT_DebugLevel[DEBUG_ID_AB][DEBUG_SUBID_AB] >= ( level )) { dbg_fpga_dump_regs  a ; }
#define DUMP_SLOT_CTRL( level, a )
// #define DUMP_ROUTING_TABLE( level, a )
#define DUMP_ROUTING_TABLE( level, a )  if ( BT_DebugLevel[DEBUG_ID_AB][DEBUG_SUBID_AB] >= ( level )) { dbg_dump_routing_table a  ; }
// #define DUMP_ROUTING_TABLE( level, a )  dbg_dump_routing_table a  ;
#define DUMP_SLOT_CHANS( level, a )  if ( BT_DebugLevel[DEBUG_ID_AB][DEBUG_SUBID_AB] >= ( level )) { dbg_dump_slot_chans a  ; }
#endif

#if !defined(_USE_FPGA_)
#define ASSERT( x ) ( void )(( x ) || ( CA_PRINTF( "assert: %s at %s (%d)\n", #x, __FILE__, __LINE__ ), 0 )) 
#else
// #include "basetype.h"
// #define ASSERT( a ) dbg_assert( a, __FILE__, __LINE__, __func__ );
// #define ASSERT assert
#define ASSERT( x ) ( void )(( x ) || ( AB_PRINTF( "assert: %s at %s (%d)\n", #x, __FILE__, __LINE__ ), 0 )) 
#endif

#else /* NDEBUG */ 

#define XPRINTF( a ) 

#define DBG(level,params)
#if !defined(_USE_FPGA_)
#define DBG_DTMF_STATE( level, olds, news )
#define DBG_DTMF_RES( level, res )
#define DBG_AB_STATE(level, comment, state )
#else
#define DBG_DUMP_FPGA( level, a ) 
#define DUMP_SLOT_CTRL( level, a )
#define DUMP_ROUTING_TABLE( level, a )
#define DUMP_SLOT_CHANS( level, a )
#endif

#define ASSERT( a )

#endif

#endif /*--- _AB_DEBUG_H ---*/
