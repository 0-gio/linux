#ifndef DELIC_VIP_H
#define DELIC_VIP_H

#include <linux/timer.h>
#include <asm/atomic.h>
#include <linux/jiffies.h>

#define LOCK_T      unsigned int
/* FIXME */ 
#define LOCK( p )   
#define UNLOCK( p )  

#define MOSEL_NOT_USED -1   /* vchn not used at all -> powerdown */ 
#define N_VCHN_QUEUE_EVENTS (N_MB_DT_WORDS+10)

#define TIMEOUT_LT_T_DEACT_MS 700
#define TIMEOUT_LT_S_DEACT_MS 30000

#define ACTIVATION_DELAY_MS 200      /* time between activation message and AKT_IND to stack */ 

#if defined(_USE_ISDN_PASS_THROUGH_)
#define RESET_TIMEOUT_MS 1000      
#endif
#if defined( TEST_SO_CONN )
#define TEST_LINE_MS 1000
#endif

#define TIMEOUT_VCHN_CONFIG_MS 100

#if defined(_USE_TEST_MODES_)
/* see: vip_vip8_Data Sheet.pdf, 6.3. */ 
typedef enum 
{
    TEST_MODE_NO,
    TEST_MODE_EXT_LOOP,       /* S0-RX data is sent on TX on the same interface, via switching in the delic */ 
    TEST_MODE_VIP_LOOP_INT,   /* test loop in VIP, external */ 
    TEST_MODE_VIP_LOOP_EXT,   /* test loop in VIP, internal */
    TEST_MODE_TM_1,           /* single test pulses at 2 kHz */
    TEST_MODE_TM_2,           /* continous test pulses at 96 kHz */
    TEST_MODE_TONE_DETECT,    /* listen to 425 Hz*/
    N_TEST_MODES
} delic_test_mode_t;
#define TEST_MODE TEST_MODE_EXT_LOOP
#endif

/* abstraction of l1 cmds */ 
typedef enum 
{
    CMD_RES = 0,   /* don't change: index */ 
    CMD_ACT, 
    CMD_DEACT,
    CMD_DC,
    CMD_NOP = (( unsigned int ) -1 ),
} vchn_cmd_e;
    
typedef struct 
{
    vchn_cmd_e cmd;
    unsigned int cmd_lt_s;
    unsigned int cmd_lt_t;
    unsigned int cmd_upn;
} cmd_transl_t;

/* types for VIP channel state machine */ 
typedef enum 
{
    VCHN_S_INVALID = 0,                        /* channel is not used */ 

    VCHN_S_LT_S_INITIAL,                        /* goes to VCHN_S_LT_S_RESET after finish channel configuration */ 
    VCHN_S_LT_S_RESET,
    VCHN_S_LT_S_CONFIGURED,
    VCHN_S_LT_S_DEACTIVATED,
    VCHN_S_LT_S_PENDING_ACTIVATION,
    VCHN_S_LT_S_ACTIVATED,
    VCHN_S_LT_S_LOST_FRAMING,
    VCHN_S_LT_S_PENDING_DEACTIVATION,
    VCHN_S_LT_S_WAIT_FOR_NOT_DR,
    VCHN_S_LT_S_TEST_MODE_1,
    VCHN_S_LT_S_TEST_MODE_2,
        
    VCHN_S_LT_T_INITIAL,                        /* goes to VCHN_S_LT_T_RESET after finish channel configuration */ 
    VCHN_S_LT_T_RESET,
    VCHN_S_LT_T_CONFIGURED,
    VCHN_S_LT_T_POWER_DOWN,
    VCHN_S_LT_T_POWER_UP,
    VCHN_S_LT_T_PENDING_ACTIVATION,
    VCHN_S_LT_T_PENDING_DEACTIVATION,
    VCHN_S_LT_T_UNSYNCHRONIZED,
    VCHN_S_LT_T_SYNCHRONIZED,
    VCHN_S_LT_T_ACTIVATED,
    VCHN_S_LT_T_LOST_FRAMING,
    VCHN_S_LT_T_TEST_MODE_1,
    VCHN_S_LT_T_TEST_MODE_2,
        
    VCHN_S_UPN_INITIAL,
    /* UPN not implemented */ 

} vchn_state_t;


#define VCHN_IS_CONFIG( p_vchn ) ( VCHN_S_LT_T_INITIAL != p_vchn->state && VCHN_S_LT_S_INITIAL != p_vchn->state )

typedef enum 
{
    VCHN_SUBS_NO,
    VCHN_SUBS_TIM,
    VCHN_SUBS_AR,
    VCHN_SUBS_RESET,
    VCHN_SUBS_TEST_MODE_1,
    VCHN_SUBS_TEST_MODE_2,
    VCHN_SUBS_PENDING_DEACTIVATION
} vchn_substate_t;

typedef struct 
{
    int vip;            /* IOM2000: vip [0..2]] */ 
    int chn;            /* IOM2000: vip_chn [0..7]] */
    chn_type_t type;    /* IOM-2000: D/B1/B2 */ 
} vchn_addr_t;

/* vip channel control struct, one per vip channel */ 
typedef struct s_vchn
{
    LOCK_T       lock;                  
    volatile vchn_state_t state;        /* interface state */ 
    volatile vchn_state_t dst_state;    /* final state to reach */ 
    volatile vchn_substate_t substate;  /* some states require an instable substate */ 
    ctrlr_mode_t mode;                  /* same as in corresponding controller struct ( NT/TE ) */ 
    vchn_addr_t  addr;                  /* VIP/Channel of VIP */ 
    TICCMR_t ticcmr;                    /* this is used to keep track of the status */ 
    int ( *pf_state_machine )( struct s_vchn *p_vchn, int event );  /* state handler */ 
    struct _blk_chn *p_parent;          /* reference to containing struct if any */ 
    atomic_t events_running;            /* counts number of events currently handled */ 
    dq_t *p_event_queue;                /* events from CI indications, cmds etc.  */ 
    struct timer_list deact_timer;      /* controls deact process, LT-T: 700 ms , */ 
    unsigned long deact_timeout_ms;     /* LT-T: deactivate L1 if lost state ACTIVE, LT_S: deactivate L1 if inactivity on D-channel (in/out) */ 
    struct timer_list act_delay_timer;  /* activation FROM STACK is delayed, avoiding loss of messages */ 
    int config_event;                   /* event for state machine after channel config. finish, req. for serializing ... */ 
#if defined( TEST_SO_CONN )
    struct timer_list test_line_timer;  /* if dest state is not reached after a given time --> timeout */ 
    BOOL test_is_running;
#endif
#if defined(_USE_ISDN_PASS_THROUGH_)
    atomic_t restart_pending;           /* vchn is going to be restarted */ 
    struct timer_list reset_timer;
#endif

} vchn_ctrl_t; 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL vchns_init( void );
void vchns_exit( void );
void vchn_init( vchn_ctrl_t *p_vchn, ctrlr_mode_t mode );
void vchn_exit( vchn_ctrl_t *p_vchn );
void vchn_send_config( vchn_ctrl_t *p_vchn );
void vchn_ind_hdlr( mailbox_t * p_mail_ind );

int vchn_act_req( vchn_ctrl_t *p_vchn );
void vchn_act_ind_delayed( vchn_ctrl_t *p_vchn );
void vchn_act_ind( vchn_ctrl_t *p_vchn );
int vchn_deact_req(  vchn_ctrl_t *p_vchn );
void vchn_deact_ind( vchn_ctrl_t *p_vchn );
void vchn_deact_timer_start( vchn_ctrl_t *p_vchn );
void vchn_deact_timer_stop( vchn_ctrl_t *p_vchn );

void vchn_act_delay_timer_hdlr( unsigned long vchn_addr );
void vchn_act_delay_timer_start( vchn_ctrl_t *p_vchn );
void vchn_act_delay_timer_stop( vchn_ctrl_t *p_vchn );

#if defined(_USE_ISDN_PASS_THROUGH_)
void vchn_restart( vchn_ctrl_t *p_vchn );
#endif
#if defined(PROCFS_PRINT_IOM_2000_STAT)
const char *vip_get_status( char *p_txt, vchn_ctrl_t *p_vchn );
#endif

#endif /* DELIC_VIP_H */
