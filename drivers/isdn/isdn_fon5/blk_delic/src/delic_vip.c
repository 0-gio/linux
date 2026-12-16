/*-------------------------------------------------------------------------------------*\
 * setup and control of vip channel ( vchn ), 
 * layer 1 state machine handling
 * all indications / cmds are processed here
 * abstraction of modes for layer 1 handling
 *
 * configuration, state, ... are stored in blk_chns[][].vchn struct 
\*-------------------------------------------------------------------------------------*/

#include <linux/kernel.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_hdlc.h"
#include "delic_vip.h"
#include "blk_gen.h"

#include "debug.h"
#include "delic_debug.h"

#if defined(TRACE)
#include "trace.h"
#endif

#if !defined( NDEBUG )
#define DBG_LEVEL_L1_SM  TRC 
#endif

/* LT-S: deactivate if 30 s after PENDING_ACTIVATION not activated */ 
#define _LT_S_PENDING_ACTIVATION_TIMEOUT_  


#if !defined(NDEBUG)
static BOOL lt_s_is_cicmd_valid( vchn_ctrl_t *p_vchn, unsigned ci_cmd );
static BOOL lt_t_is_cicmd_valid( vchn_ctrl_t *p_vchn, unsigned ci_cmd );
#endif

/* external functions */ 
vchn_ctrl_t *delic_handle_ref_chn( vchn_ctrl_t *p_vchn_changed );
BOOL delic_cmd_iom2000_write_cfg( vchn_ctrl_t *p_vchn, BOOL reply );

#if defined(_USE_ISDN_PASS_THROUGH_)
static void vchn_reset_timer_hdlr( unsigned long vchn_addr );
static void vchn_reset_timer_start( vchn_ctrl_t *p_vchn );
static void vchn_reset_timer_stop( vchn_ctrl_t *p_vchn );
#endif

/*-------------------------------------------------------------------------------------*\
 * returns UPN/LT-S/LT-T mode from central struct
\*-------------------------------------------------------------------------------------*/
static inline unsigned get_mode( vchn_ctrl_t *p_vchn )
{
    ctrlr_mode_t mode;

    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    if ( _ASSERT( NULL != p_vchn->p_parent ))
        return FALSE;
    if ( _ASSERT( NULL != p_vchn->p_parent->p_parent ))
        return FALSE;
    
    mode = blk_get_ctrlr_mode( p_vchn->p_parent->p_parent->addr.ctrlr );
        
    return ( unsigned ) mode;
}
/*-------------------------------------------------------------------------------------*\
 * makes internal ci value with type and mode flags set
\*-------------------------------------------------------------------------------------*/
static inline unsigned build_internal_ci( vchn_ctrl_t *p_vchn, unsigned ci, int cmdind )
{
    unsigned blk_chn_mode, mode;

    if ( _ASSERT( NULL != p_vchn ))
        return CI_INVALID;
    if ( _ASSERT( CI_CMD == cmdind || CI_IND == cmdind ))
        return CI_INVALID;

    blk_chn_mode = get_mode( p_vchn );

    switch ( blk_chn_mode )
    {
    case CTRLR_MODE_LT_T:
        mode = CI_MODE_LT_T;
        break;
    case CTRLR_MODE_LT_S_PP: 
    case CTRLR_MODE_LT_S_SP: 
        mode = CI_MODE_LT_S;
        break;
    case CTRLR_MODE_UPN:
        mode = CI_MODE_UPN;
        break;
    default:
        FATAL_ERROR(  );
        return CI_INVALID;
    }
    return BUILD_CI( ci, CI_IND , mode ); 
}
#if defined(TRACE_S0_STATEMACHINE)
typedef struct 
{
    const int val; 
    const char *p_str;
} dtrace_table_t;

dtrace_table_t g_dtrace_vip_cmds[] = 
{
    { CI_INVALID, "CI_INVALID" },

#define DTRACE_ENTRY( val ) { CI_LT_S_##val, #val }

    DTRACE_ENTRY( CMD_DR     ),
    DTRACE_ENTRY( CMD_RES    ),
    DTRACE_ENTRY( CMD_TM1    ),
    DTRACE_ENTRY( CMD_TM2    ),
    DTRACE_ENTRY( CMD_AR     ),
    DTRACE_ENTRY( CMD_DC     ),
    DTRACE_ENTRY( IND_TIM    ),
    DTRACE_ENTRY( IND_RSY    ),
    DTRACE_ENTRY( IND_AR     ),
    DTRACE_ENTRY( IND_CVR    ),
    DTRACE_ENTRY( IND_AI     ),	
    DTRACE_ENTRY( IND_DI     ),	
    
#undef DTRACE_ENTRY
#define DTRACE_ENTRY( val ) { CI_LT_T_##val, #val }
    
    DTRACE_ENTRY( CMD_TIM    ), 
    DTRACE_ENTRY( CMD_RES    ), 
    DTRACE_ENTRY( CMD_TM1    ), 
    DTRACE_ENTRY( CMD_TM2    ), 
    DTRACE_ENTRY( CMD_AR8    ), 
    DTRACE_ENTRY( CMD_AR10   ),
    DTRACE_ENTRY( CMD_ARL    ), 
    DTRACE_ENTRY( CMD_DI     ),	
    DTRACE_ENTRY( IND_DR 	  ),
    DTRACE_ENTRY( IND_RES    ),
    DTRACE_ENTRY( IND_TM1    ),
    DTRACE_ENTRY( IND_SLIP   ),
    DTRACE_ENTRY( IND_RSY    ),
    DTRACE_ENTRY( IND_PU 	 ),
    DTRACE_ENTRY( IND_AR 	 ),
    DTRACE_ENTRY( IND_ARL    ),
    DTRACE_ENTRY( IND_CVR    ),
    DTRACE_ENTRY( IND_AIL    ),
    DTRACE_ENTRY( IND_AI8    ),
    DTRACE_ENTRY( IND_AI10   ),
    DTRACE_ENTRY( IND_DC 	 ),
#undef DTRACE_ENTRY
    { EOT,  "???" }
};

dtrace_table_t g_dtrace_vchn_states[] = 
{
    { VCHN_S_INVALID, "INVALID" },

#define DTRACE_ENTRY( val ) { VCHN_S_LT_S_##val, #val }
                                  
    DTRACE_ENTRY( INITIAL ),
    DTRACE_ENTRY( CONFIGURED               ),
    DTRACE_ENTRY( RESET                    ),
    DTRACE_ENTRY( DEACTIVATED              ),
    DTRACE_ENTRY( ACTIVATED                ),
    DTRACE_ENTRY( LOST_FRAMING             ),
    DTRACE_ENTRY( PENDING_ACTIVATION       ),
    DTRACE_ENTRY( PENDING_DEACTIVATION     ),
    DTRACE_ENTRY( WAIT_FOR_NOT_DR          ),
    DTRACE_ENTRY( TEST_MODE_1              ),
    DTRACE_ENTRY( TEST_MODE_2              ),
#undef DTRACE_ENTRY
#define DTRACE_ENTRY( val ) { VCHN_S_LT_T_##val, #val }
    DTRACE_ENTRY( INITIAL                 ),
    DTRACE_ENTRY( RESET                   ),
    DTRACE_ENTRY( CONFIGURED              ),
    DTRACE_ENTRY( POWER_DOWN              ),
    DTRACE_ENTRY( POWER_UP                ),
    DTRACE_ENTRY( PENDING_ACTIVATION      ),
    DTRACE_ENTRY( PENDING_DEACTIVATION    ),
    DTRACE_ENTRY( UNSYNCHRONIZED          ),
    DTRACE_ENTRY( SYNCHRONIZED            ),
    DTRACE_ENTRY( ACTIVATED               ),
    DTRACE_ENTRY( LOST_FRAMING            ),
    DTRACE_ENTRY( TEST_MODE_1             ),
    DTRACE_ENTRY( TEST_MODE_2             ),
#undef DTRACE_ENTRY
    { EOT, "???" }                     
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dtrace_vchn( vchn_ctrl_t *p_vchn, int ci )
{
    int i = 0;
    static char string[0xff] = { 0xfe, 0xff, 0xfc, 'B', 'L', 'K', ':', ' ', 0 };
    char *p_str = &string[8];

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    
    /* copy the state */ 
    while( EOT != g_dtrace_vchn_states[i].val )
    {
        if ( p_vchn->state == g_dtrace_vchn_states[i].val )
        {
            strcpy( p_str, g_dtrace_vchn_states[i].p_str );
            break ;
        }
        i++;
    }
    if ( EOT == g_dtrace_vchn_states[i].val )
        strcpy( p_str, "???" );
    strcat( p_str, ": " );
    p_str = string + strlen( string );

    /* copy the cmd */ 
    i = 0;
    while( EOT != g_dtrace_vip_cmds[i].val )
    {
        if ( ci == g_dtrace_vip_cmds[i].val )
        {
            strcpy( p_str, g_dtrace_vip_cmds[i].p_str );
            break ;
        }
        i++;
    }
    if ( EOT == g_dtrace_vip_cmds[i].val )
        strcpy( p_str, "???" );

    TraceRxIRQ( 0x80 | ( p_vchn->p_parent->chan - CHAN_D_FIRST ), string, strlen( string ) + 1 ); 
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline void set_dst_state( vchn_ctrl_t *p_vchn, int state )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
#if defined(_USE_TEST_MODES_)
    if ( TEST_MODE_EXT_LOOP == p_vchn->p_parent->p_parent->test_mode )
    {
        DBG( INF, ( HEAD_F VHEAD_F "is looped, ignoring ..." _LF_, HEAD, VHEAD( p_vchn ))); 
        return ;
    }
#endif
    DBG( TRC, ( HEAD_F VHEAD_F "changing destination state: %s -> %s" _LF_, HEAD, VHEAD( p_vchn ), 
                dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state ),
                dbg_get_str( g_dbg_vchn_states, state )));
    p_vchn->dst_state = state; 
}
/*-------------------------------------------------------------------------------------*\
 * xci: ci vip command in internal repr. 
\*-------------------------------------------------------------------------------------*/
static BOOL vchn_send_cmd( vchn_ctrl_t *p_vchn, unsigned int xci )
{
#if !defined( NDEBUG )
    unsigned mode;
#endif
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    if ( _ASSERT( CI_CMD == EXTRACT_CMD_IND_FLAG( xci )))
        return FALSE;
#if !defined( NDEBUG )
    mode = get_mode( p_vchn );
    if ( mode == CTRLR_MODE_LT_S_PP || mode == CTRLR_MODE_LT_S_SP )
    {
        if ( ! lt_s_is_cicmd_valid( p_vchn, xci ) || _ASSERT( CI_MODE_LT_S == EXTRACT_ST_MODE( xci )))
            return FALSE;
    }
    else if ( mode == CTRLR_MODE_LT_T )
    {
        if ( ! lt_t_is_cicmd_valid( p_vchn, xci ) || _ASSERT( CI_MODE_LT_T == EXTRACT_ST_MODE( xci )))
            return FALSE;
    }
    else if ( mode == CTRLR_MODE_UPN )
    {
        NOT_IMPLEMENTED();
        return FALSE;
    }
    else
    {
        FATAL_ERROR( );
        return FALSE;
    }
#endif
#if defined(TRACE_S0_STATEMACHINE)
    dtrace_vchn( p_vchn, xci );
#endif
    return delic_cmd_iom2000_write_ci( p_vchn->addr.vip, p_vchn->addr.chn, xci );
}

struct _track_cmd
{
    vchn_state_t state;
    unsigned int act_cmd;
    unsigned int deact_cmd;
};

#define S_CMD( c ) CI_LT_S_CMD_##c
#define T_CMD( c ) CI_LT_T_CMD_##c

struct _track_cmd g_lt_s_tracks[] = 
{
    { VCHN_S_LT_S_INITIAL,                    CI_INVALID,  CI_INVALID    }, 
    { VCHN_S_LT_S_RESET,                      S_CMD( DC ), S_CMD( DC )   }, 
    { VCHN_S_LT_S_CONFIGURED,                 S_CMD( DC ), S_CMD( DC )   },
    { VCHN_S_LT_S_DEACTIVATED,                S_CMD( AR ), CI_INVALID    },
    { VCHN_S_LT_S_PENDING_ACTIVATION,         CI_INVALID,  S_CMD( DR )   },
    { VCHN_S_LT_S_ACTIVATED,                  CI_INVALID,  S_CMD( DR )   },
    { VCHN_S_LT_S_LOST_FRAMING,               CI_INVALID,  S_CMD( DR )   },
    { VCHN_S_LT_S_PENDING_DEACTIVATION,       S_CMD( AR ), CI_INVALID    },
    { VCHN_S_LT_S_WAIT_FOR_NOT_DR,            S_CMD( AR ), S_CMD( DC )   },
    { VCHN_S_LT_S_TEST_MODE_1,                S_CMD( DC ), S_CMD( DR )   },
    { VCHN_S_LT_S_TEST_MODE_2,                S_CMD( DC ), S_CMD( DR )   },
    { VCHN_S_INVALID }
};
struct _track_cmd g_lt_t_tracks[] =      
{                                            /* no activation in LT_T, but power up */ 
    { VCHN_S_LT_T_INITIAL,                    CI_INVALID,  CI_INVALID    }, 
    { VCHN_S_LT_T_RESET,                      T_CMD( DI ), T_CMD( DI )   },
    { VCHN_S_LT_T_CONFIGURED,                 T_CMD( TIM ),T_CMD( DI )   },
    { VCHN_S_LT_T_POWER_DOWN,                 T_CMD( AR8 ),CI_INVALID    },                
    /* { VCHN_S_LT_T_POWER_DOWN,                 T_CMD( TIM ),CI_INVALID    },                 */
    { VCHN_S_LT_T_POWER_UP,                   T_CMD( AR8 ), T_CMD( DI )   },
    { VCHN_S_LT_T_PENDING_ACTIVATION,         CI_INVALID,  T_CMD( DI )   },
    { VCHN_S_LT_T_PENDING_DEACTIVATION,       CI_INVALID,  T_CMD( DI )   },
    { VCHN_S_LT_T_UNSYNCHRONIZED,             CI_INVALID,  T_CMD( DI )   },
    { VCHN_S_LT_T_SYNCHRONIZED,               CI_INVALID,  CI_INVALID    },
    /* { VCHN_S_LT_T_ACTIVATED,                  CI_INVALID,  T_CMD( DI )   }, */
    { VCHN_S_LT_T_ACTIVATED,                  CI_INVALID,  CI_INVALID    },
    { VCHN_S_LT_T_LOST_FRAMING,               CI_INVALID,  T_CMD( DI )   },
    { VCHN_S_LT_T_TEST_MODE_1,                T_CMD( TIM ),T_CMD( DI )   },
    { VCHN_S_LT_T_TEST_MODE_2,                T_CMD( TIM ),T_CMD( DI )   },
    { VCHN_S_INVALID }
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int get_dst_cmd( vchn_ctrl_t *p_vchn )
{
    unsigned int i = 0, mode, ci_cmd = CI_INVALID, act_state, deact_state, reset_state;
    struct _track_cmd *p_track_cmds = NULL; 

    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    mode = get_mode( p_vchn );
    if ( CTRLR_MODE_LT_T == mode )
    {
        p_track_cmds = g_lt_t_tracks; 
        act_state = VCHN_S_LT_T_ACTIVATED; 
        deact_state = VCHN_S_LT_T_POWER_DOWN; 
        reset_state = VCHN_S_LT_T_RESET;
    }
    else if ( CTRLR_MODE_LT_S_SP == mode || CTRLR_MODE_LT_S_PP == mode )
    {
        p_track_cmds = g_lt_s_tracks; 
        act_state = VCHN_S_LT_S_ACTIVATED; 
        deact_state = VCHN_S_LT_S_DEACTIVATED; 
        reset_state = VCHN_S_LT_S_RESET;
    }
    else
    {
        FATAL_ERROR(  );
        return CI_INVALID;
    }
    i = 0;
    while ( VCHN_S_INVALID != p_track_cmds[i].state )
    {
        if ( p_vchn->state == p_track_cmds[i].state )
        {
            if ( p_vchn->dst_state == act_state )
            {
                ci_cmd = p_track_cmds[i].act_cmd;
                break;
            }
            else if ( p_vchn->dst_state == deact_state || p_vchn->dst_state == reset_state )
            {
                ci_cmd = p_track_cmds[i].deact_cmd;
                break;
            }
            else
            {
                FATAL_ERROR(  );
                return CI_INVALID;
            }
        }
        i++;
    }
    DBG( DBG_LEVEL_L1_SM, ( HEAD_F "ci_cmd: %s" _LF_, HEAD, dbg_get_str( g_dbg_vchn_event, ci_cmd )));
    return ci_cmd;
}
/*-------------------------------------------------------------------------------------*\
 * state machine for LT_S mode 
 * event: ci from/to VIP AND general INDICATIONS
 * return: 1 -> event was handled, otherwise 0
\*-------------------------------------------------------------------------------------*/
#define STATE( s ) VCHN_S_LT_S_##s
#define CHANGE_STATE( s ) p_vchn->state=VCHN_S_LT_S_##s
#define CI_EVENT( e ) CI_LT_S_##e
#define NON_CI_EVENT( e ) NON_CI_##e
#define SEND_CMD( cmd ) vchn_send_cmd( p_vchn, CI_LT_S_CMD_##cmd )

#if !defined( NDEBUG )
/*-------------------------------------------------------------------------------------*\
 * check cmd 
 * return: TRUE if able to send cmd in this state
 * FIXME: nur DEBUG?
\*-------------------------------------------------------------------------------------*/
static BOOL lt_s_is_cicmd_valid( vchn_ctrl_t *p_vchn, unsigned ci_cmd )
{
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    if ( _ASSERT(  CTRLR_MODE_LT_S_PP == get_mode( p_vchn ) || CTRLR_MODE_LT_S_SP == get_mode( p_vchn )))
        return FALSE;
    if ( ci_cmd == CI_EVENT( CMD_RES ) || ci_cmd == CI_EVENT( CMD_TM1 ) || ci_cmd == CI_EVENT( CMD_TM2 ))
        return TRUE;

    /* check commands for this state, if not valid return */ 
    if ( CI_CMD == EXTRACT_CMD_IND_FLAG( ci_cmd ))
    {   /* lists all valid commands for the states */ 
        switch( p_vchn->state )
        {
            case STATE( RESET ):
            case STATE( CONFIGURED ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_DR ):
                    case CI_EVENT( CMD_DC ):
                        return TRUE;
                }
                break;
            case STATE( DEACTIVATED ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_DR ):
                    case CI_EVENT( CMD_AR ):
                        return TRUE;
                }
                break;
            case STATE( PENDING_ACTIVATION ):
            case STATE( ACTIVATED ):
            case STATE( LOST_FRAMING ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_DR ):
                        return TRUE;
                }
                break;
            case STATE( PENDING_DEACTIVATION ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_AR ):
                        return TRUE;
                }
                break;
            case STATE( WAIT_FOR_NOT_DR ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_AR ):
                    case CI_EVENT( CMD_DC ):
                        return TRUE;
                }
                break;
            case STATE( TEST_MODE_1 ):
            case STATE( TEST_MODE_2 ):
                switch ( ci_cmd )
                {
                    case CI_EVENT( CMD_DR ):
                    case CI_EVENT( CMD_DC ):
                        return TRUE;
                }
                break;
            default:            /* just avoid gcc warning */ 
                break;
        }
    }
    DBG( ERR, ( HEAD_F VHEAD_F "ERR: ci cmd: %s invalid" _LF_, HEAD, VHEAD( p_vchn ), dbg_get_str( g_dbg_vchn_event, ci_cmd )));
    return FALSE;
}
#endif /* !defined( NDEBUG ) */ 

/*-------------------------------------------------------------------------------------*\
 * the state machine for LT-S mode
 * no cmds as event, but events trigger sending of cmds appear here
\*-------------------------------------------------------------------------------------*/
static int vchn_lt_s_hdlr( vchn_ctrl_t *p_vchn, int event )
{
    __label__ LABEL_END;
    int f_handled = TRUE;
    vchn_state_t old_state;

    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    if ( _ASSERT(  CTRLR_MODE_LT_S_PP == get_mode( p_vchn ) || CTRLR_MODE_LT_S_SP == get_mode( p_vchn )))
        return FALSE;

#if !defined( NDEBUG )
    if ( DBG_HAS_LEVEL( DBG_LEVEL_L1_SM ))
    {
        char dstr[0xff];
        sprintf( dstr, "(LT-S) event: %s", dbg_get_str( g_dbg_vchn_event, event ));
        DBG_VIP_CHN( DBG_LEVEL_L1_SM, dstr, p_vchn );
    }
#endif

    LOCK( &p_vchn->lock );

    old_state = p_vchn->state;

    switch ( event )
    {
#if defined(_USE_TEST_MODES_)
        case E_VIP_EXT_LOOP:
            p_vchn->dst_state = STATE( ACTIVATED );
            /* fall through */ 
#endif
        case E_RESET: 
            if ( STATE( TEST_MODE_1 ) == p_vchn->state || STATE( TEST_MODE_2 ) == p_vchn->state )
            {
                CHANGE_STATE( RESET );
            }
            else if ( STATE( RESET ) == p_vchn->state )
                goto LABEL_END;
            else
            {
                p_vchn->substate = VCHN_SUBS_RESET;
            }
            SEND_CMD( RES );
            goto LABEL_END;
        case E_TM_1:
            p_vchn->substate = VCHN_SUBS_TEST_MODE_1;
            SEND_CMD( TM1 );
            goto LABEL_END;
        case E_TM_2:
            p_vchn->substate = VCHN_SUBS_TEST_MODE_2;
            SEND_CMD( TM2 );
            goto LABEL_END;
        case E_ACT_REQ:
            event = E_SEND_DST_CMD; 
            set_dst_state( p_vchn, STATE( ACTIVATED ));
            break;
        case E_DEACT_REQ:
            event = E_SEND_DST_CMD; 
            set_dst_state( p_vchn, STATE( DEACTIVATED ));
            break;
    }
    if (( E_SEND_DST_CMD == event ) && ( p_vchn->state == p_vchn->dst_state ))
    {  /* is already active */ 
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F "is already in state %s, ignoring ..." _LF_, HEAD, VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
        set_dst_state( p_vchn, VCHN_S_INVALID );
        goto LABEL_END;
    }
    /* generating and sending cmds to reach dst state ACTIVATED/DEACTIVATES */  
    if ( E_SEND_DST_CMD == event )  
    {  
        unsigned ci_cmd;

        if ( VCHN_S_INVALID == p_vchn->dst_state )
        {
            DBG( INF, ( HEAD_F" invalid dst_state"_LF_, HEAD ));
            goto LABEL_END;
        }
        if ( _ASSERT( STATE( DEACTIVATED ) == p_vchn->dst_state || STATE( ACTIVATED ) == p_vchn->dst_state ))
            return FALSE;
        if ( p_vchn->state == p_vchn->dst_state )
        {
            DBG( INF, ( HEAD_F" dst_state yet reached"_LF_, HEAD ));
            goto LABEL_END;
        }
        ci_cmd = get_dst_cmd( p_vchn );
        if ( CI_INVALID == ci_cmd )
        {
            DBG( DBG_LEVEL_L1_SM, ( HEAD_F "nothing to do ..." _LF_, HEAD ));
            goto LABEL_END;
        }
        /* immediatly state change is done within the state switch, sending of the command at the end */ 
        if ( ! vchn_send_cmd( p_vchn, ci_cmd ))
            goto LABEL_END;
        event = ci_cmd; /* must be handled in state machine, commands can change state ... */ 
    }

    if ( CI_EVENT( IND_TIM ) == event )
    {
        switch ( p_vchn->substate )
        {
            case VCHN_SUBS_RESET:
                CHANGE_STATE( RESET );
                p_vchn->substate = VCHN_SUBS_NO;
#if defined(_USE_ISDN_PASS_THROUGH_)
                if ( atomic_read( &p_vchn->restart_pending ))
                    vchn_reset_timer_start( p_vchn );
#endif
                goto LABEL_END;
            case VCHN_SUBS_TEST_MODE_1:
                CHANGE_STATE( TEST_MODE_1 );
                goto LABEL_END;
            case VCHN_SUBS_TEST_MODE_2:
                CHANGE_STATE( TEST_MODE_2 );
                goto LABEL_END;
            default:
                break;    
        }
        /* PENDING_DEACTIVATION: is handled in state machine  */ 
    }
    /* the real state machine */ 
    switch( p_vchn->state )
    {
        case STATE( INITIAL ):
            switch ( event )
            {
                case E_FINISH_VCHN_CONFIG:             /* vip channel config. successfully sent */ 
                    CHANGE_STATE( CONFIGURED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( RESET ):
            switch ( event )
            {
                case E_FINISH_VCHN_CONFIG:             /* vip channel config. successfully sent */ 
                    CHANGE_STATE( CONFIGURED );
                    break;
                 case CI_EVENT( IND_TIM ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                case CI_EVENT( IND_DI ):
                    CHANGE_STATE( DEACTIVATED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( CONFIGURED ):
            switch ( event )
            {
                case CI_EVENT( IND_DI ):
                    CHANGE_STATE( DEACTIVATED );
                    break;
                case CI_EVENT( CMD_DR ):
                    CHANGE_STATE( PENDING_DEACTIVATION );  /* both state (current and G4 ind. TIM */ 
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( PENDING_DEACTIVATION ):
            switch ( event )
            {
                case CI_EVENT( IND_DI ):
                    CHANGE_STATE( WAIT_FOR_NOT_DR );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( PENDING_ACTIVATION );
#if defined(_LT_S_PENDING_ACTIVATION_TIMEOUT_)
                    vchn_deact_timer_start( p_vchn );
#endif
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( DEACTIVATED ):
            switch ( event )
            {
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( PENDING_ACTIVATION );
                    /* p_vchn->dst_state = STATE( ACTIVATED ); */
#if defined(_LT_S_PENDING_ACTIVATION_TIMEOUT_)
                    vchn_deact_timer_start( p_vchn );
#endif
                    break;
                case CI_EVENT( IND_TIM ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( PENDING_ACTIVATION ):
            switch ( event )
            {
                case CI_EVENT( IND_AI ):
                    CHANGE_STATE( ACTIVATED );
#if defined(_LT_S_PENDING_ACTIVATION_TIMEOUT_)
                    vchn_deact_timer_stop( p_vchn );
#endif
                    break;
                case CI_EVENT( IND_TIM ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( ACTIVATED ):
            switch ( event )
            {
                case CI_EVENT( IND_TIM ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                case CI_EVENT( IND_RSY ):
                    CHANGE_STATE( LOST_FRAMING );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( WAIT_FOR_NOT_DR ):
            switch ( event )
            {
                case CI_EVENT( CMD_DC ):
                    CHANGE_STATE( DEACTIVATED );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( PENDING_ACTIVATION );
#if defined(_LT_S_PENDING_ACTIVATION_TIMEOUT_)
                    vchn_deact_timer_start( p_vchn );
#endif
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( LOST_FRAMING ):
            switch ( event )
            {
                case CI_EVENT( IND_TIM ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                case CI_EVENT( IND_AI ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( TEST_MODE_1 ):
        case STATE( TEST_MODE_2 ):
            switch ( event )
            {   /* TIM is handled outside via substates */ 
                case CI_EVENT( IND_DI ):
                    CHANGE_STATE( DEACTIVATED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        default:
            DBG( ERR, ( HEAD_F" [%d] invalid state"_LF_, HEAD, p_vchn->addr.chn ));
            f_handled = FALSE;
            break;
    }

LABEL_END:

    UNLOCK( &p_vchn->lock );

    DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F "%s caused: [%s -> %s], handled: %d, dst: %s"_LF_, HEAD, VHEAD( p_vchn ), 
                dbg_get_str( g_dbg_vchn_event, event ), 
                dbg_get_str( g_dbg_vchn_states, old_state ), 
                dbg_get_str( g_dbg_vchn_states, p_vchn->state ),
                f_handled,
                dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));

    if ( old_state != p_vchn->state )  
    {
        if ( STATE( ACTIVATED ) == p_vchn->state )
        {
#if defined( TEST_SO_CONN )
            if ( p_vchn->test_is_running ) 
            {
                DBG( TRC, ( HEAD_F "[TEST_SO_CONN]" VHEAD_F "is connected" _LF_, HEAD, VHEAD( p_vchn ) ));
                p_vchn->test_is_running = FALSE;
                set_dst_state( p_vchn, VCHN_S_LT_S_DEACTIVATED );
                del_timer_sync( &p_vchn->test_line_timer );
	            p_vchn->test_line_timer.expires = 0;
            }
#endif
            vchn_act_ind_delayed( p_vchn );  /* dst_state darf erst in der richtigen act_ind zurückgesetzt werden */ 
        }
        else if ( STATE( DEACTIVATED ) == p_vchn->state || STATE( RESET ) == p_vchn->state )
        {
            vchn_deact_ind( p_vchn );
            if ((( STATE( CONFIGURED ) != old_state ) &&
                  ( STATE( RESET ) != old_state )) 
#if defined(_USE_TEST_MODES_)
                  && ( TEST_MODE_NO == p_vchn->p_parent->p_parent->test_mode )
#endif
               )
                set_dst_state( p_vchn, VCHN_S_INVALID );
        }
        if ( VCHN_S_INVALID != p_vchn->dst_state && p_vchn->state != p_vchn->dst_state )  
        {/* state has changed and destination state is not reached ... */ 
            Q_ENQUEUE( p_vchn->p_event_queue, E_SEND_DST_CMD ); 
        }
    }
    return f_handled;
}

#undef STATE
#undef CHANGE_STATE
#undef CI_EVENT
#undef NON_CI_EVENT
#undef SEND_CMD

/*-------------------------------------------------------------------------------------*\
 * LT-T state machine ( trunk mode )
 * return: TRUE if event (cmd or indication) was handled
\*-------------------------------------------------------------------------------------*/
#define STATE( s ) VCHN_S_LT_T_##s
#define CHANGE_STATE( s ) p_vchn->state=VCHN_S_LT_T_##s
#define CI_EVENT( e ) CI_LT_T_##e
#define NON_CI_EVENT( e ) NON_CI_##e
#define SEND_CMD( cmd ) vchn_send_cmd( p_vchn, CI_LT_T_CMD_##cmd )

#if !defined( NDEBUG )
/*-------------------------------------------------------------------------------------*\
 * check cmd 
 * return: TRUE if able to send cmd in this state
\*-------------------------------------------------------------------------------------*/
static BOOL lt_t_is_cicmd_valid( vchn_ctrl_t *p_vchn, unsigned ci_cmd )
{
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    if ( _ASSERT(  CTRLR_MODE_LT_T == get_mode( p_vchn )))
        return FALSE;
    if ( CI_CMD != EXTRACT_CMD_IND_FLAG( ci_cmd )) /* if not a cmd -> ignore */ 
        return TRUE;
    if ( ci_cmd == CI_EVENT( CMD_RES ) || ci_cmd == CI_EVENT( CMD_TM1 ) || ci_cmd == CI_EVENT( CMD_TM2 ))
        return TRUE;

    /* check commands for this state, if not valid return */ 
    switch( p_vchn->state )
    {
        case STATE( CONFIGURED ):
        case STATE( RESET ):
        case STATE( TEST_MODE_1 ):
        case STATE( TEST_MODE_2 ):
            switch ( ci_cmd )
            {
                case CI_EVENT( CMD_TIM ):
                case CI_EVENT( CMD_DI ):
                    return TRUE;
            }
            break;
        case STATE( POWER_UP ):
            switch ( ci_cmd )
            {
                case CI_EVENT( CMD_AR8 ):
                case CI_EVENT( CMD_DI ):
                    return TRUE;
            }
            break;
        case STATE( POWER_DOWN ):
            switch ( ci_cmd )
            {
                case CI_EVENT( CMD_AR8 ):
                case CI_EVENT( CMD_TIM ):
                    return TRUE;
            }
            break;
        case STATE( UNSYNCHRONIZED ):
        case STATE( PENDING_ACTIVATION ):
        case STATE( LOST_FRAMING ):
        case STATE( PENDING_DEACTIVATION ):
            switch ( ci_cmd )
            {
                case CI_EVENT( CMD_DI ):
                case CI_EVENT( CMD_TIM ):
                    return TRUE;
            }
            break;
        default:  /* just avoid gcc warnings ... */ 
            break;
    }
    DBG( ERR, ( HEAD_F VHEAD_F "ERROR: ci cmd: %s invalid" _LF_, HEAD, VHEAD( p_vchn ), dbg_get_str( g_dbg_vchn_event, ci_cmd )));
    return FALSE;
}
#endif /* !defined( NDEBUG ) */ 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int vchn_lt_t_hdlr( vchn_ctrl_t *p_vchn, int event )
{
    __label__ LABEL_END;
    int f_handled = TRUE;
    vchn_state_t old_state;

    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    
    if ( _ASSERT(  CTRLR_MODE_LT_T == get_mode( p_vchn )))
        return FALSE;

#if !defined( NDEBUG )
    if ( DBG_HAS_LEVEL( DBG_LEVEL_L1_SM ))
    {
        char dstr[0xff];
        sprintf( dstr, "(LT-T) event: %s", dbg_get_str( g_dbg_vchn_event, event ));
        DBG_VIP_CHN( DBG_LEVEL_L1_SM, dstr, p_vchn );
    }
#endif

    LOCK( &p_vchn->lock );

    old_state = p_vchn->state;

    /* send commands only, the state changes on INDICATION */ 
    switch ( event )
    {
        case E_RESET: 
            set_dst_state( p_vchn, STATE( RESET ));
            f_handled = SEND_CMD( RES );
            goto LABEL_END;
        case E_TM_1:
            p_vchn->substate = VCHN_SUBS_TEST_MODE_1;
            f_handled = SEND_CMD( TM1 );
            goto LABEL_END;
        case E_TM_2:
            p_vchn->substate = VCHN_SUBS_TEST_MODE_2;
            f_handled = SEND_CMD( TM2 );
            goto LABEL_END;
        case E_ACT_REQ:
            event = E_SEND_DST_CMD; 
            set_dst_state( p_vchn, STATE( ACTIVATED ));
            break;
        case E_DEACT_REQ:
            event = E_SEND_DST_CMD; 
            set_dst_state( p_vchn, STATE( POWER_DOWN ));
            if ( STATE( SYNCHRONIZED ) == p_vchn->state )
            {  /* is already inactive */ 
                DBG( TRC, ( HEAD_F "no deact in this state" _LF_, HEAD ));
                goto LABEL_END;
            }
            break;
    }
    if (( E_SEND_DST_CMD == event ) && ( p_vchn->state == p_vchn->dst_state ))
    {  /* is already active */ 
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F "is already in state %s, ignoring ..." _LF_, HEAD, VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
        set_dst_state( p_vchn, VCHN_S_INVALID );
        goto LABEL_END;
    }
    /*  generating and sending cmds to reach dst states ACTIVATED/DEACTIVATES */  
    if ( E_SEND_DST_CMD == event )  
    {  
        unsigned int ci_cmd;
        if ( VCHN_S_INVALID == p_vchn->dst_state )
        {
            DBG( INF, ( HEAD_F" invalid dst_state"_LF_, HEAD ));
            goto LABEL_END;
        }
        if ( _ASSERT( STATE( POWER_DOWN ) == p_vchn->dst_state || 
                      STATE( ACTIVATED ) == p_vchn->dst_state || 
                      STATE( RESET ) == p_vchn->dst_state ))
        {
            f_handled = FALSE;           
            goto LABEL_END;
        }
        if ( p_vchn->state == p_vchn->dst_state )
        {
            DBG( INF, ( HEAD_F" invalid dst_state"_LF_, HEAD ));
            f_handled = FALSE;           
            goto LABEL_END;
        }
        ci_cmd = get_dst_cmd( p_vchn );
        if ( CI_INVALID == ci_cmd )
        {
            DBG( DBG_LEVEL_L1_SM, ( HEAD_F "nothing to do ..." _LF_, HEAD ));
            goto LABEL_END;
        }
        /* substates to identify ambigous state/ind changes */ 
        if ( CI_CMD == EXTRACT_CMD_IND_FLAG( ci_cmd ))
        { 
#if !defined(NDEBUG)
            unsigned int old_substate;
            old_substate = p_vchn->substate;
#endif
            if ( STATE( POWER_DOWN ) == p_vchn->state )
            {
                if ( CI_EVENT( CMD_TIM ) == ci_cmd )
                    p_vchn->substate = VCHN_SUBS_TIM;
                else if ( CI_EVENT( CMD_AR8 ) == ci_cmd )
                    p_vchn->substate = VCHN_SUBS_AR;
                else
                    p_vchn->substate = VCHN_SUBS_NO;
            }
            /* else if ( STATE( POWER_UP ) == p_vchn->state ) */
            /* { */
            /*     if ( CI_EVENT( CMD_AR8 ) == ci_cmd ) */
            /*         p_vchn->substate = VCHN_SUBS_AR; */
            /*     else */
            /*         p_vchn->substate = VCHN_SUBS_NO; */
            /* } */
            else
                p_vchn->substate = VCHN_SUBS_NO;
#if !defined(NDEBUG)
            if ( old_substate != p_vchn->substate )
            {
                DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F "changed substate from: %s to: %s"_LF_, 
                            HEAD,
                            VHEAD( p_vchn ),
                            dbg_get_str( g_dbg_substates, old_substate ),
                            dbg_get_str( g_dbg_substates, p_vchn->substate )));
            }
#endif
        }
        /* immediatly state change is done within the state switch, sending of the command at the end */ 
        if ( ! vchn_send_cmd( p_vchn, ci_cmd ))
        {
            DBG( ERR, ( HEAD_F VHEAD_F "vchn_send_cmd() failed" _LF_, HEAD, VHEAD( p_vchn ))); 
            f_handled = FALSE;           
            p_vchn->substate = VCHN_SUBS_NO;
            goto LABEL_END;
        }
        event = ci_cmd; /* must be handled in state machine, commands can change state ... */ 
    }
    /* handle indications changing every state ... */ 
    if ( CI_EVENT( IND_RES ) == event )  /* indication after hardware reset */ 
    {
        CHANGE_STATE( RESET );
#if defined(_USE_ISDN_PASS_THROUGH_)
        if ( atomic_read( &p_vchn->restart_pending ))
            vchn_reset_timer_start( p_vchn );
#endif
        goto LABEL_END;
    }
    else if ( p_vchn->substate == VCHN_SUBS_TEST_MODE_1 && CI_EVENT( IND_TM1 ) == event )
    {
        CHANGE_STATE( TEST_MODE_1 );
        p_vchn->substate = VCHN_SUBS_NO;
        goto LABEL_END;
    }
    else if ( p_vchn->substate == VCHN_SUBS_TEST_MODE_2 && CI_EVENT( IND_TM2 ) == event )
    {
        CHANGE_STATE( TEST_MODE_2 );
        p_vchn->substate = VCHN_SUBS_NO;
        goto LABEL_END;
    }

    switch( p_vchn->state )
    {
        case STATE( INITIAL ):  /* IND_RES, IND_TM1/2 are handled above */ 
            switch ( event )
            {
                case E_FINISH_VCHN_CONFIG:             /* vip channel config. successfully sent */ 
                    CHANGE_STATE( CONFIGURED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( CONFIGURED ):
            /* fall through */ 
        case STATE( RESET ):
            switch ( event )
            {
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                case CI_EVENT( IND_AI8 ):               /* not in state chart, but true */ 
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_AR ):               /* not in state chart, but true */ 
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( POWER_UP ):
            switch ( event )
            {
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                case CI_EVENT( IND_PU ):  /* übergang nach F4 ??? */ 
                    if ( p_vchn->substate == VCHN_SUBS_AR )
                        CHANGE_STATE( PENDING_ACTIVATION );
                    else
                    {
                        FATAL_ERROR(  );
                    }
                    p_vchn->substate = VCHN_SUBS_NO;
                    break;
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( POWER_DOWN ):
            switch ( event )
            {
                case CI_EVENT( IND_PU ):
                    /* if ( p_vchn->substate == VCHN_SUBS_TIM ) */
                    /*     CHANGE_STATE( POWER_UP ); */
                    /* else if ( p_vchn->substate == VCHN_SUBS_AR ) */
                        CHANGE_STATE( PENDING_ACTIVATION );
                    /* else */
                    /* { */
                    /*     FATAL_ERROR(  ); */
                    /* } */
                    break;
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            if ( STATE( POWER_DOWN ) != p_vchn->state )
                p_vchn->substate = VCHN_SUBS_NO;
            break;
        case STATE( PENDING_ACTIVATION ):
            switch ( event )
            {
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                case CI_EVENT( IND_RSY ):
                    CHANGE_STATE( UNSYNCHRONIZED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( PENDING_DEACTIVATION ):
            switch ( event )
            {
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( UNSYNCHRONIZED ):
            switch ( event )
            {
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( SYNCHRONIZED ):
            switch ( event )
            {
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_RSY ):
                    CHANGE_STATE( LOST_FRAMING );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( ACTIVATED ):
            switch ( event )
            {
                case CI_EVENT( IND_SLIP ):
                    DBG( DBG_LEVEL_L1_SM, ( HEAD_F "SLIP DETECTED" _LF_, HEAD ));
                    break;
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                case CI_EVENT( IND_RSY ):
                    CHANGE_STATE( LOST_FRAMING );
                    break;
                case CI_EVENT( IND_DR ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            if ( STATE( ACTIVATED ) != p_vchn->state )
            {   /* start timer 700 ms to avoid deactivation inspite of resycnchr. */ 
                vchn_deact_timer_start( p_vchn );
            }
            break;
        case STATE( LOST_FRAMING ):
            switch ( event )
            {
                case CI_EVENT( IND_AR ):
                    CHANGE_STATE( SYNCHRONIZED );
                    break;
                case CI_EVENT( IND_AI8 ):
                    CHANGE_STATE( ACTIVATED );
                    break;
                case CI_EVENT( IND_DR ):
                    CHANGE_STATE( PENDING_DEACTIVATION );
                    break;
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        case STATE( TEST_MODE_1 ):
            /* fall through */ 
        case STATE( TEST_MODE_2 ):
            switch ( event )
            {
                case CI_EVENT( IND_PU ):
                    CHANGE_STATE( POWER_UP );
                    break;
                case CI_EVENT( IND_DC ):
                    CHANGE_STATE( POWER_DOWN );
                    break;
                default:
                    f_handled = FALSE;
                    break;
            }
            break;
        default:
            DBG( ERR, ( HEAD_F VHEAD_F "invalid state"_LF_, 
                        HEAD, VHEAD( p_vchn )));
            f_handled = FALSE;
            break;
    }
LABEL_END:

    UNLOCK( &p_vchn->lock );

    DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F "%s caused: %s -> %s, handled: %d, dst: %s"_LF_, HEAD, VHEAD( p_vchn ), 
                dbg_get_str( g_dbg_vchn_event, event ), 
                dbg_get_str( g_dbg_vchn_states, old_state ), 
                dbg_get_str( g_dbg_vchn_states, p_vchn->state ),
                f_handled,
                dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));

    if ( old_state != p_vchn->state )  
    {
        if ( VCHN_S_INVALID != p_vchn->dst_state && p_vchn->state != p_vchn->dst_state )  
        {/* state has change and destination state is not reached ... */ 
            Q_ENQUEUE( p_vchn->p_event_queue, E_SEND_DST_CMD ); 
        }
        if ( STATE( ACTIVATED ) == p_vchn->state )
        {  
#if defined( TEST_SO_CONN )
        if ( p_vchn->test_is_running ) 
        {
            DBG( TRC, ( HEAD_F "[TEST_SO_CONN]" VHEAD_F "is connected" _LF_, HEAD, VHEAD( p_vchn ) ));
            p_vchn->test_is_running = FALSE;
            set_dst_state( p_vchn, VCHN_S_INVALID );  /* TE kann nicht selber abbauen -> deshalb aktiv lassen */ 
            del_timer_sync( &p_vchn->test_line_timer );
            p_vchn->test_line_timer.expires = 0;
        }
        else
        {
#endif
            vchn_deact_timer_stop( p_vchn );
            vchn_act_ind_delayed( p_vchn );
#if defined( TEST_SO_CONN )
        }
#endif
        }
        else if ( STATE( POWER_DOWN ) == p_vchn->state || STATE( RESET ) == p_vchn->state )
        {
            vchn_deact_timer_stop( p_vchn );
            vchn_deact_ind( p_vchn );
        }
    }
    return f_handled;
}
#undef STATE
#undef CHANGE_STATE
#undef CI_EVENT
#undef NON_CI_EVENT
#undef SEND_CMD

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define STATE( s ) VCHN_S_UPN_##s
#define CHANGE_STATE( s ) p_vchn->state=VCHN_S_UPN_##s
#define CI_EVENT( e ) CI_UPN_##e
#define NON_CI_EVENT( e ) NON_CI_##e

static int vchn_upn_hdlr( vchn_ctrl_t *p_vchn, int event )
{
    NOT_IMPLEMENTED();
    return 0;
}
#undef STATE
#undef CHANGE_STATE
#undef CI_EVENT
#undef NON_CI_EVENT

/*-------------------------------------------------------------------------------------*\
 * timer handler 
\*-------------------------------------------------------------------------------------*/
static void vchn_lt_t_deact_timer_hdlr( unsigned long vchn_addr )
{
    unsigned int dst_state; 
    vchn_ctrl_t *p_vchn = ( vchn_ctrl_t * ) vchn_addr;

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( _ASSERT( CTRLR_MODE_LT_T == get_mode( p_vchn )))
        return ;
     
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
    
    vchn_deact_timer_stop( p_vchn );
    dst_state = VCHN_S_LT_T_POWER_DOWN;

    if ( _ASSERT( VCHN_S_LT_T_ACTIVATED != p_vchn->state ))
        return ;
    if ( _ASSERT( p_vchn->state != dst_state ))
        return ;
    if ( VCHN_S_INVALID != p_vchn->dst_state )
    {
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F"destination (%s) pending, deleted"_LF_, 
                    HEAD, 
                    VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
    }
    set_dst_state( p_vchn, dst_state );
    p_vchn->pf_state_machine( p_vchn, E_SEND_DST_CMD );
}
/*-------------------------------------------------------------------------------------*\
 * timer handler 
\*-------------------------------------------------------------------------------------*/
static void vchn_lt_s_deact_timer_hdlr( unsigned long vchn_addr )
{
    unsigned int dst_state; 
    vchn_ctrl_t *p_vchn = ( vchn_ctrl_t * ) vchn_addr;

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( _ASSERT( CTRLR_MODE_LT_S_MASK & get_mode( p_vchn )))
        return ;
     
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
    
    vchn_deact_timer_stop( p_vchn );
    dst_state = VCHN_S_LT_S_DEACTIVATED;

    /* if ( _ASSERT( VCHN_S_LT_S_DEACTIVATED != p_vchn->state )) */
        /* return ; */
    /* if ( _ASSERT( p_vchn->state != dst_state )) */
        /* return ; */
    if ( p_vchn->state == dst_state )
        return ;
    if ( VCHN_S_INVALID != p_vchn->dst_state )
    {
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F"destination (%s) pending, deleted"_LF_, 
                    HEAD, 
                    VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
    }
    set_dst_state( p_vchn, dst_state );
    p_vchn->pf_state_machine( p_vchn, E_SEND_DST_CMD );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_deact_timer_start( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( p_vchn->deact_timer.expires != 0 )
        vchn_deact_timer_stop( p_vchn );
    /* DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));     */
	p_vchn->deact_timer.expires = jiffies + ( HZ * p_vchn->deact_timeout_ms ) / 1000;
    add_timer( &p_vchn->deact_timer );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_deact_timer_stop( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    /* DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));     */
    if ( 0 == p_vchn->deact_timer.expires )
        return ;
    del_timer_sync( &p_vchn->deact_timer );
	p_vchn->deact_timer.expires = 0;
}
/*-------------------------------------------------------------------------------------*\
 * delay of activation from stack side 
\*-------------------------------------------------------------------------------------*/
void vchn_act_delay_timer_hdlr( unsigned long vchn_addr )
{
    vchn_ctrl_t *p_vchn = ( vchn_ctrl_t * ) vchn_addr;

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    vchn_act_delay_timer_stop( p_vchn );
    if ( p_vchn->state == VCHN_S_LT_S_ACTIVATED || p_vchn->state == VCHN_S_LT_T_ACTIVATED )
    {
        vchn_act_ind( p_vchn );
        return ;
    }
    DBG( TRC, ( HEAD_F "(%d) activation timer discarded" _LF_, HEAD, p_vchn->addr.chn ));    

}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_act_delay_timer_start( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( p_vchn->act_delay_timer.expires != 0 )
        vchn_deact_timer_stop( p_vchn );
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
	p_vchn->act_delay_timer.expires = jiffies + ( HZ * ACTIVATION_DELAY_MS ) / 1000;
    add_timer( &p_vchn->act_delay_timer );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_act_delay_timer_stop( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
    if ( 0 == p_vchn->act_delay_timer.expires )
        return ;
    del_timer_sync( &p_vchn->act_delay_timer );
	p_vchn->act_delay_timer.expires = 0;
}
/*-------------------------------------------------------------------------------------*\
 * getting events from event queue and call state machine
\*-------------------------------------------------------------------------------------*/
static void vchn_event_hdlr( vchn_ctrl_t * p_vchn )
{
    unsigned int event; 

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( _ASSERT( 0 == atomic_read( &p_vchn->events_running )))
        return ;
    atomic_inc( &p_vchn->events_running );
    while ( 0 != ( event = ( unsigned int ) Q_DEQUEUE( p_vchn->p_event_queue )))
    {
        p_vchn->pf_state_machine( p_vchn, event );
    }
    atomic_dec( &p_vchn->events_running );
}
/*-------------------------------------------------------------------------------------*\
 * if no event is handled currently -> handling is triggered
\*-------------------------------------------------------------------------------------*/
static void vchn_trigger_event_hdlr( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    /* DBG( TRC, ( HEAD_F "" VHEAD_F _LF_, HEAD, VHEAD( p_vchn ))); */
    if ( atomic_read( &p_vchn->events_running ))
        return ;
    vchn_event_hdlr( p_vchn );
}
#if defined( TEST_SO_CONN )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void vchn_test_line_timer_hdlr( unsigned long vchn_addr )
{
    vchn_ctrl_t *p_vchn = ( vchn_ctrl_t * ) vchn_addr;

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    
    DBG( TRC, ( HEAD_F "[TEST_SO_CONN]" VHEAD_F "is NOT connected" _LF_, HEAD, VHEAD( p_vchn ) ));
    
    p_vchn->test_is_running = FALSE;
    if ( VCHN_S_INVALID == p_vchn->dst_state )  
        set_dst_state( p_vchn, VCHN_S_LT_S_DEACTIVATED );
    
    if ( VCHN_S_INVALID != p_vchn->dst_state && p_vchn->state != p_vchn->dst_state )  
    {/* state has changed and destination state is not reached ... */ 
        Q_ENQUEUE( p_vchn->p_event_queue, E_SEND_DST_CMD ); 
        vchn_trigger_event_hdlr( p_vchn );
    }
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_init( vchn_ctrl_t *p_vchn, ctrlr_mode_t mode )
{
    if ( _ASSERT( NULL != p_vchn ))
        return;

    /* VIP channel configuration, 
     * structure of this command is like TICCMR register, 
     * registers VIPCMR0-2, TCCR0-2 and TICCMR are written by this command, dont write these registers manually */ 

    /* for sending channel configuration and switching loops */ 
    p_vchn->ticcmr = g_ticcmr_default; 
    p_vchn->ticcmr.CHADR = p_vchn->addr.chn;
    p_vchn->ticcmr.VIPADR = p_vchn->addr.vip;
    p_vchn->ticcmr.PDOWN = 0; 

    p_vchn->config_event = E_FINISH_VCHN_CONFIG;
    p_vchn->dst_state = VCHN_S_INVALID;

    atomic_set( &p_vchn->events_running, 0 );
    p_vchn->p_event_queue = MALLOC( sizeof( dq_t ));
    if ( _ASSERT( NULL != p_vchn->p_event_queue ))
        return ;
    if ( _ASSERT( 0 != Q_CREATE( p_vchn->p_event_queue, N_VCHN_QUEUE_EVENTS )))
        return ;

    init_timer( &p_vchn->deact_timer );
	p_vchn->deact_timer.expires = 0;
	p_vchn->deact_timer.data = ( unsigned long ) p_vchn;

    init_timer( &p_vchn->act_delay_timer );  
    p_vchn->act_delay_timer.expires = 0;  
    p_vchn->act_delay_timer.data = ( unsigned long ) p_vchn;
    p_vchn->act_delay_timer.function = vchn_act_delay_timer_hdlr;

#if defined(_USE_ISDN_PASS_THROUGH_)
    init_timer( &p_vchn->reset_timer );  
    p_vchn->reset_timer.expires = 0;  
    p_vchn->reset_timer.data = ( unsigned long ) p_vchn;
    p_vchn->reset_timer.function = vchn_reset_timer_hdlr;
    atomic_set( &p_vchn->restart_pending, 0 );
#endif

    switch ( mode )
    {
        case CTRLR_MODE_LT_S_PP:
        case CTRLR_MODE_LT_S_SP:
            p_vchn->deact_timer.function = vchn_lt_s_deact_timer_hdlr;
            p_vchn->deact_timeout_ms = TIMEOUT_LT_S_DEACT_MS; 
            break;
        case CTRLR_MODE_LT_T:
            p_vchn->deact_timer.function = vchn_lt_t_deact_timer_hdlr;
            p_vchn->deact_timeout_ms = TIMEOUT_LT_T_DEACT_MS; 
            break;
        default:
            FATAL_ERROR(  );
            p_vchn->state = VCHN_S_INVALID;
            p_vchn->pf_state_machine = NULL;
            return;
    }

    switch ( mode )
    {
        case CTRLR_MODE_UPN:
            p_vchn->state = VCHN_S_UPN_INITIAL;
            p_vchn->pf_state_machine = vchn_upn_hdlr;
            p_vchn->ticcmr.MOSEL = MOSEL_UPN_MODE;
            p_vchn->ticcmr.MODE = XXX;
            break;
        case CTRLR_MODE_LT_S_PP:
            p_vchn->state = VCHN_S_LT_S_INITIAL;
            p_vchn->pf_state_machine = vchn_lt_s_hdlr;
            p_vchn->ticcmr.MOSEL = MOSEL_S_T_MODE;
            p_vchn->ticcmr.MODE = MODE_LT_S_PP;
            /* see: VIP-8 DataSheet, 3.3.3.1  */ 
            p_vchn->ticcmr.OWIN = 5;
            p_vchn->ticcmr.PD = 0;                /* Phase deviation */ 
            break;
        case CTRLR_MODE_LT_S_SP:
            p_vchn->state = VCHN_S_LT_S_INITIAL;
            p_vchn->pf_state_machine = vchn_lt_s_hdlr;
            p_vchn->ticcmr.MOSEL = MOSEL_S_T_MODE;
            p_vchn->ticcmr.MODE = MODE_LT_S_SP;
            p_vchn->ticcmr.OWIN = 1;
            p_vchn->ticcmr.PD = 0;                /* Phase deviation */ 
            break;
        case CTRLR_MODE_LT_T:
            p_vchn->state = VCHN_S_LT_T_INITIAL;
            p_vchn->pf_state_machine = vchn_lt_t_hdlr;
            p_vchn->ticcmr.MOSEL = MOSEL_S_T_MODE;
            p_vchn->ticcmr.MODE = MODE_LT_T;
            p_vchn->ticcmr.OWIN = 3;
            p_vchn->ticcmr.PD = 1;                /* Phase deviation */ 
            break;
        default:
            FATAL_ERROR(  );
            p_vchn->state = VCHN_S_INVALID;
            p_vchn->pf_state_machine = NULL;
            return;
    }
	p_vchn->mode = mode;

#if defined( TEST_SO_CONN )
    p_vchn->test_is_running = FALSE;
    init_timer( &p_vchn->test_line_timer );
	p_vchn->test_line_timer.expires = 0;
	p_vchn->test_line_timer.data = ( unsigned long ) p_vchn;
	p_vchn->test_line_timer.function = vchn_test_line_timer_hdlr;
#endif
    
    DBG_VIP_CHN( INF, "vchn_init done.", p_vchn );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_exit( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return;

    vchn_deact_ind( p_vchn );

    Q_EXIT( p_vchn->p_event_queue );
    FREE( p_vchn->p_event_queue );

    /* kill timer if any  */ 
    vchn_deact_timer_stop( p_vchn );

    del_timer_sync( &p_vchn->act_delay_timer );  
    p_vchn->act_delay_timer.expires = 0;  
    p_vchn->act_delay_timer.function = NULL;

#if defined(_USE_ISDN_PASS_THROUGH_)
    del_timer_sync( &p_vchn->reset_timer );  
    p_vchn->reset_timer.expires = 0;  
    p_vchn->reset_timer.function = NULL;
#endif
#if defined( TEST_SO_CONN )
    del_timer_sync( &p_vchn->test_line_timer );
	p_vchn->test_line_timer.expires = 0;
	p_vchn->test_line_timer.function = NULL;
#endif

    
    DBG( INF, ( HEAD_F VHEAD_F"done"_LF_, HEAD, VHEAD( p_vchn )));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void timeout_hdlr_vchn_config( unsigned long p_vchn )
{
    panic( "BLK: VIP channel config. for %d failed\n", (( vchn_ctrl_t * ) p_vchn)->addr.chn );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_send_config( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;

    if (  0 != timer_vchn_config.expires )  /* only one timer, because one action is allowed to be pending at a time */ 
    {
        DBG( TRC, ( HEAD_F "already pending ..., delayed" _LF_, HEAD ));
        return ;
    }

    DBG_VIP_CHN( TRC, __func__, p_vchn );

    timer_vchn_config.expires = jiffies + TIMEOUT_VCHN_CONFIG_MS * HZ / 1000;
    timer_vchn_config.data = ( unsigned long ) p_vchn;
    timer_vchn_config.function = timeout_hdlr_vchn_config;
    add_timer( &timer_vchn_config );
 
    if ( _ASSERT( delic_cmd_iom2000_write_cfg( p_vchn, TRUE )))
        return ;
}
/*-------------------------------------------------------------------------------------*\
 * all channels out of RESET
\*-------------------------------------------------------------------------------------*/
BOOL vchn_start( vchn_ctrl_t *p_vchn )
{
    unsigned int dst_state, mode;


    if ( _ASSERT( NULL != p_vchn ))
        return 0;

    DBG( INF, ( HEAD_F VHEAD_F _LF_, HEAD, VHEAD( p_vchn )));

#if defined( TEST_SO_CONN )
    p_vchn->test_is_running = TRUE;
    p_vchn->test_line_timer.expires = jiffies + ( HZ * TEST_LINE_MS ) / 1000;
    add_timer( &p_vchn->test_line_timer );
#endif

    mode = get_mode( p_vchn );
    if ( CTRLR_MODE_LT_S_PP == mode || CTRLR_MODE_LT_S_SP == mode )
    {
#if defined( TEST_SO_CONN )
        dst_state = VCHN_S_LT_S_ACTIVATED; 
#else
        dst_state = VCHN_S_LT_S_DEACTIVATED;
#endif
    }
    else if ( CTRLR_MODE_LT_T == mode )
    {
#if defined( TEST_SO_CONN )
        dst_state = VCHN_S_LT_T_ACTIVATED;
#else
        dst_state = VCHN_S_LT_T_POWER_DOWN;
#endif
        if ( VCHN_S_LT_T_SYNCHRONIZED == p_vchn->state )
        {  /* is already inactive */ 
            DBG( TRC, ( HEAD_F "no deact in this state" _LF_, HEAD ));
            return FALSE;
        }
    }
    else 
    {
        FATAL_ERROR(  );
        return FALSE;
    }
    if ( dst_state == p_vchn->state )
    {  /* is already inactive */ 
        DBG( INF, ( HEAD_F VHEAD_F "already in destination state" _LF_, HEAD, VHEAD( p_vchn )));
        return TRUE;
    }
    if ( VCHN_S_INVALID != p_vchn->dst_state )
    {
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F"destination (%s) pending, deleted"_LF_, 
                    HEAD, VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
    }
    set_dst_state( p_vchn, dst_state );
    Q_ENQUEUE( p_vchn->p_event_queue, E_SEND_DST_CMD ); 
    vchn_trigger_event_hdlr( p_vchn );

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * all indications concerning the IOM 2000 are distributed to the channels 
\*-------------------------------------------------------------------------------------*/
void vchn_ind_hdlr( mailbox_t * p_mail_ind )
{
    unsigned sad, ci, n;
    vchn_ctrl_t *p_vchn;
    vchn_addr_t addr = { .vip = 0, .chn = 0, .type = TYPE_D };
    int i;

    if ( _ASSERT( NULL != p_mail_ind ))
        return;

    switch ( p_mail_ind->cmd )
    {
        case IND_FINISH_VIP_CHANNEL_CONFIGURATION:
            {
                TICCMR_t ticcmr;
                
                DBG( TRC_INIT, ( HEAD_F"VIP_CHANNEL_CONFIGURATION: 0x%04X%04X"_LF_, HEAD, p_mail_ind->data.data[0], p_mail_ind->data.data[1] ));

                timer_vchn_config.expires = 0;
                del_timer( &timer_vchn_config );

                /* every time this event occurs -> look for next unconf. vchns to configure */ 
                ticcmr.r[1] = p_mail_ind->data.data[0];
                ticcmr.r[0] = p_mail_ind->data.data[1];

                /* check result of read -> compare to origin */ 
                addr.vip = ticcmr.VIPADR;
                addr.chn = ticcmr.CHADR;

#if !defined( NDEBUG ) && 0
                DBG( TRC, ( HEAD_F "vip: %d, chn: %d, (%d, %d)" _LF_, HEAD, 
                            ticcmr.VIPADR, 
                            ticcmr.CHADR,
                            ticcmr.MOSEL,
                            ticcmr.MODE ));
#endif
                if ( _ASSERT( NULL != ( p_vchn = blk_get_vchn_by_addr( &addr ))))
                    return ;
                if ( _ASSERT( E_NONE != p_vchn->config_event ))
                    return ;
                DBG_VIP_CHN( TRC, "IND_FINISH_VIP_CHANNEL_CONFIGURATION", p_vchn );
                    
#if !defined( NDEBUG ) && 0
                /* this indication occurs only if bit .RD was set */ 
                if ( p_vchn->ticcmr.r[0] != ticcmr.r[0] || p_vchn->ticcmr.r[1] != ticcmr.r[1] )
                {
                    DBG( WRN, ( HEAD_F" difference in TICCMR "_LF_, HEAD ));
                }
#endif
                if ( _ASSERT( VCHN_S_INVALID != p_vchn->state  ))
                    return ;
                p_vchn->pf_state_machine( p_vchn, p_vchn->config_event );

                /* every channel must leave now RESET ( == virtual CONFIGURED state ) to 
                 *  DEACTIVATED (LT-S) or POWER_DOWN (LT-T) */ 
                if ( E_FINISH_VCHN_CONFIG == p_vchn->config_event )
                    vchn_start( p_vchn );

                p_vchn->config_event = E_NONE;

                /* now trigger config. of next channel */ 
                p_vchn = blk_get_vchn_unconfg( );
                if ( NULL == p_vchn )
                {
                    DBG( TRC, ( HEAD_F" no more vip channels to configure ... " _LF_, HEAD ));
                }
                else
                { /* send next channel config. command via IOM-2000 */ 
                    vchn_send_config( p_vchn );
                }
            }
            break;
        case IND_IOM2000_CHANGE_DETECTED:              /* c/I indication */ 
            n = ( p_mail_ind->gen_data >> 8 ) & 0x1f;  /* in MSByte, Bit 4..0 */ 
            if ( _ASSERT( n < N_MB_DT_WORDS ))
                return ;
            /* every ci ind. to handler, oldest one is in ODT0 -> process first */ 
            for ( i=0; i<n; i++ )
            {
                sad = p_mail_ind->data.data[i] & 0x1f;
                ci = ( p_mail_ind->data.data[i] >> 8 ) & 0xf;
                addr.vip = SAD_GET_VIP( sad );
                addr.chn = SAD_GET_CHN( sad );
                if ( _ASSERT( NULL != ( p_vchn = blk_get_vchn_by_addr( &addr ))))
                    return ;
                /* translate indication to internal notation */ 
                ci = build_internal_ci( p_vchn, ci, CI_IND );
#if defined(TRACE_S0_STATEMACHINE)
                dtrace_vchn( p_vchn, ci );
#endif
                /* into event queue ... and trigger handling */ 
                Q_ENQUEUE( p_vchn->p_event_queue, ci );
                vchn_trigger_event_hdlr( p_vchn );
            }
            break;
        default:
            FATAL_ERROR(  );
            break;
    }
}
/*-------------------------------------------------------------------------------------*\
 * activation of vchn   
 * if final state is reached the HDLC controller must be activated and the ind to ul called
\*-------------------------------------------------------------------------------------*/
int vchn_act_req( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    /* DBG( INF, ( HEAD_F VHEAD_F _LF_, HEAD, VHEAD( p_vchn ))); */

    /* wenn configuration noch niht erfolgt ist, bzw. falsch war (z.B. VIP anstatt VIP-8 */ 
    if ( ! VCHN_IS_CONFIG( p_vchn ))
    {
        DBG( INF, ( HEAD_F VHEAD_F "is not configured" _LF_, HEAD, VHEAD( p_vchn )));
        vchn_deact_ind( p_vchn );
        return FALSE;
    }
    if ( VCHN_S_INVALID != p_vchn->dst_state )
    {
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F"destination (%s) pending, deleted"_LF_, 
                    HEAD, 
                    VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
    }
    Q_ENQUEUE( p_vchn->p_event_queue, E_ACT_REQ ); 
    vchn_trigger_event_hdlr( p_vchn );
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_act_ind_delayed( vchn_ctrl_t *p_vchn )
{
    if ( p_vchn->dst_state == VCHN_S_LT_T_ACTIVATED || p_vchn->dst_state == VCHN_S_LT_S_ACTIVATED )
        vchn_act_delay_timer_start( p_vchn );
    else
        vchn_act_ind( p_vchn );
}
/*-------------------------------------------------------------------------------------*\
 * called on change to ACTIVE of layer 1 state machine
\*-------------------------------------------------------------------------------------*/
void vchn_act_ind( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( _ASSERT( p_vchn->state == VCHN_S_LT_T_ACTIVATED || p_vchn->state == VCHN_S_LT_S_ACTIVATED ))
        return ;
    DBG( INF, ( HEAD_F VHEAD_F "[******** ACTIVATED **********]"_LF_, HEAD, VHEAD ( p_vchn )));
    set_dst_state( p_vchn, VCHN_S_INVALID ); 
    delic_handle_ref_chn( p_vchn );
#if defined(_USE_ISDN_PASS_THROUGH_)
    if ( NULL != p_vchn->p_parent->p_parent->p_pass_through_dst_ctrlr )
    {   /* also reactivate cochannel */ 
        blk_ctrlr_t *p_pass_through_dst_ctrlr = p_vchn->p_parent->p_parent->p_pass_through_dst_ctrlr;
        DBG( INF, ( HEAD_F VHEAD_F "pass through mode" _LF_, HEAD, VHEAD( p_vchn )));
        vchn_act_req( p_pass_through_dst_ctrlr->chns[TYPE_D].p_vchn_ctrl );
        return ;
    }
#endif
    /* activate hdlc channel */
    hdlc_act_req( p_vchn->p_parent->p_hchn_ctrl );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int vchn_deact_req( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return 0;

    /* DBG( INF, ( HEAD_F VHEAD_F _LF_, HEAD, VHEAD( p_vchn ))); */

    if ( ! VCHN_IS_CONFIG( p_vchn ))
    {
        DBG( INF, ( HEAD_F VHEAD_F "is not configured" _LF_, HEAD, VHEAD( p_vchn )));
        vchn_deact_ind( p_vchn );
        return FALSE;
    }
    if ( VCHN_S_INVALID != p_vchn->dst_state )
    {
        DBG( DBG_LEVEL_L1_SM, ( HEAD_F VHEAD_F"destination (%s) pending, deleted"_LF_, 
                    HEAD, VHEAD( p_vchn ), 
                    dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
    }
    Q_ENQUEUE( p_vchn->p_event_queue, E_DEACT_REQ ); 
    vchn_trigger_event_hdlr( p_vchn );
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * state machine is in state deactivated
\*-------------------------------------------------------------------------------------*/
void vchn_deact_ind( vchn_ctrl_t *p_vchn )
{
    unsigned int dst_state;
    ctrlr_mode_t  blk_chn_mode;      

    if ( _ASSERT( NULL != p_vchn ))
        return ;

    /* DBG( TRC, ( HEAD_F VHEAD_F _LF_, HEAD, VHEAD( p_vchn ))); */

    blk_chn_mode = get_mode( p_vchn );
    if ( CTRLR_MODE_LT_T == blk_chn_mode )
        dst_state = VCHN_S_LT_T_POWER_DOWN;
    else
        dst_state = VCHN_S_LT_S_DEACTIVATED;

    DBG( INF, ( HEAD_F VHEAD_F "[******** DEACTIVATED **********]"_LF_, HEAD, VHEAD ( p_vchn )));

    delic_handle_ref_chn( p_vchn );

#if defined(_USE_ISDN_PASS_THROUGH_) && 0
    if ( NULL != p_vchn->p_parent->p_parent->p_pass_through_dst_ctrlr )
    {   
        blk_ctrlr_t *p_pass_through_dst_ctrlr = p_vchn->p_parent->p_parent->p_pass_through_dst_ctrlr;
        
        DBG( INF, ( HEAD_F VHEAD_F "pass through mode" _LF_, HEAD, VHEAD( p_vchn )));
        
        blk_chn_mode = p_pass_through_dst_ctrlr->mode;
        if ( CTRLR_MODE_LT_T == blk_chn_mode )
            dst_state = VCHN_S_LT_T_ACTIVATED;
        else
            dst_state = VCHN_S_LT_S_ACTIVATED;
        /* if cochannel is active -> reactivate self */ 
        if ( p_pass_through_dst_ctrlr->chns[TYPE_D].p_vchn_ctrl->state == dst_state )
            vchn_act_req( p_vchn );
        
        return ;
    }
#endif
    hdlc_deact_req( p_vchn->p_parent->p_hchn_ctrl );
}
#if defined(_USE_ISDN_PASS_THROUGH_)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void vchn_reset_timer_start( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    if ( p_vchn->reset_timer.expires != 0 )
        vchn_reset_timer_stop( p_vchn );
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
	p_vchn->reset_timer.expires = jiffies + ( HZ * RESET_TIMEOUT_MS ) / 1000;
    add_timer( &p_vchn->reset_timer );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void vchn_reset_timer_stop( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, p_vchn->addr.chn ));    
    if ( 0 == p_vchn->reset_timer.expires )
        return ;
    del_timer_sync( &p_vchn->reset_timer );
	p_vchn->reset_timer.expires = 0;
    atomic_set( &p_vchn->restart_pending, 0 );

}
/*-------------------------------------------------------------------------------------*\
 * channel was in state reset for given time -> now reactivate
\*-------------------------------------------------------------------------------------*/
static void vchn_reset_timer_hdlr( unsigned long vchn_addr )
{
    vchn_ctrl_t *p_vchn = ( vchn_ctrl_t * ) vchn_addr;

    if ( _ASSERT( NULL != p_vchn ))
        return ;
    DBG( TRC, ( HEAD_F "(%d) reset timeout" _LF_, HEAD, p_vchn->addr.chn ));    
    vchn_reset_timer_stop( p_vchn );
    if (!(( p_vchn->state == VCHN_S_LT_S_RESET ) || 
                ( p_vchn->state == VCHN_S_LT_T_RESET )))
    {
        DBG( ERR, ( HEAD_F "(%d) is not in state RESET" _LF_, HEAD, p_vchn->addr.chn ));    
        return ;
    }
    if ( _ASSERT( NULL != p_vchn->pf_state_machine ))
        return ;
    p_vchn->pf_state_machine( p_vchn, E_ACT_REQ );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void vchn_restart( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return ;
    DBG( TRC, ( HEAD_F VHEAD_F _LF_, HEAD, VHEAD( p_vchn )));
    if ( p_vchn->state == VCHN_S_LT_S_RESET || p_vchn->state == VCHN_S_LT_T_RESET )
    {
        DBG( TRC, ( HEAD_F VHEAD_F "already reseted" _LF_, HEAD, VHEAD( p_vchn )));
        return ;
    }
    if ( atomic_read( &p_vchn->restart_pending ))
    {
        DBG( TRC, ( HEAD_F VHEAD_F "already pending" _LF_, HEAD, VHEAD( p_vchn )));
        return ;
    }
    atomic_set( &p_vchn->restart_pending, 1 );
    p_vchn->pf_state_machine( p_vchn, E_RESET );
}
#endif
#if defined(PROCFS_PRINT_IOM_2000_STAT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *vip_get_status( char *p_txt, vchn_ctrl_t *p_vchn )
{
    int len;
    static char str[0xff];
    if ( _ASSERT( NULL != p_vchn ))
        return "";
    len = snprintf( str, sizeof( str ),  "%svchn: %d mode: %s, state: %s", 
                p_txt == NULL ? "" : p_txt,
                p_vchn->addr.chn, 
                get_mode_str( p_vchn ),
                dbg_get_str( g_dbg_vchn_states, p_vchn->state ));
    if ( len >= sizeof( str ))
        return "exceeded size ... ";
    return str;
}
#endif
