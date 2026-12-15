/*-------------------------------------------------------------------------------------*\
 * support functions to access DELIC -MP- interface
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * 2Do
\*-------------------------------------------------------------------------------------*/
#include <linux/config.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/time.h>
#include <linux/jiffies.h>
#include <linux/interrupt.h>
#if defined ( _VERIFY_TELEFONE_TONES_ )
#include <linux/timer.h>
#include <linux/completion.h>
#endif
#include <linux/delay.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#include <asm/mach_avm.h>
#else
#include <asm/avalanche/avalanche_map.h>
#include <asm/avalanche/sangam/hw_gpio.h>
#define avm_gpio_ctrl(gpio_bit, function, dir)      avalanche_gpio_ctrl(gpio_bit, function, dir)
#define avm_gpio_out_bit(gpio_bit, on)              avalanche_gpio_out_bit(gpio_bit, on)
#define avm_gpio_in_bit(gpio_bit)                   avalanche_gpio_in_bit(gpio_bit)
#define avm_gpio_set_bitmask(gpio_mask, value)      avalanche_gpio_out_value(value, gpio_mask, 0)
#endif
#include <asm/io.h>
#include <asm/irq.h>
#include <asm/uaccess.h>
#include <linux/spinlock.h>

#include "driver.h"

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h" 

#if defined(_USE_PROC_FS_)
#if defined(USE_SUPPORT_DATA)
#include <linux/avm_debug.h>
#endif
#endif
#include "delic.h"
#include "delic_firmware.h"

#include "delic_queue.h"
#include "delic_hdlc.h"
#include "delic_vip.h"
#include "blk_gen.h"

#include "debug.h"
#include "delic_debug.h"

vip_type_e g_vip_type = VIP_TYPE_INVALID;

#if ( N_TONE_DETECTION_CHNS > 0 )
int tone_ind_hdlr( mailbox_t *p_mailb );
void tone_detect_ind_hdlr( int chn );
void tone_detect_stop( int chn );
#endif
#if defined ( _VERIFY_TELEFONE_TONES_ )
void verify_telefone_tones( void );
#endif

#if defined( _USE_IMPUSLE_GEN_ )
void impulse_gen_init( void );
#endif

#if defined(_USE_PROC_FS_)
void delic_proc_incr_ind_error( int ind );
#endif 

WORD delic_get_subscr_addr( int dir/*_RX_|_TX_*/, blk_chn_t *p_chn );

#if !defined(NDEBUG)
/* #define DEBUG_DELIC_IO  [+ debug single mailbox operations +]  */
/* #define TRACE_MAILB_ALLOC */
#endif

#if !defined(NDEBUG)
void dbg_dump_mb( char *text, void *p_mb, int level );
#endif
void delic_enable_irq( void );
BOOL delic_cmd_iom2000_select_ref_chn( vchn_ctrl_t *p_vchn );

#define POLL_INDICATIONS 1

const TICCMR_t g_ticcmr_default = 
{
    {
       .WR       = 1,                /* Write Command (S/T, UPN)     */
       .RD       = 0,                /* Read Request to VIP Command Bits (S/T, UPN) */
       .MOSEL    = MOSEL_S_T_MODE,   /* Interface Mode Selection (S/T, UPN)*/ 
       .MODE     = XXX,              /* Mode Configuration (S/T, UPN) */
       .MF_EN    = 1,                /* Multiframe Enable (S/T) */ 
       .OWIN     = 1,                /* Oversampling Window Size (S/T, UPN), FIXME: Widerspruch zwischen VIP-Doku und DELIC-Datasheet */ 
       .BBC      = 0,                /* Balancing Bit Control (UPN) */ 
       .AAC      = 0,                /* Adaptive Amplifier Control (S/T, UPN)  */ 
       .PLLINT   = 1,                /* Receive PLL Integrator (UPN), see VIP-DS page 29 */ 
       .TX_EN    = 1,                /* Transmitter Enable (S/T, UPN) */ 
       .LOOP     = 0,                /* Loop-back Mode in VIP Enable (S/T, UPN) */ 
       .PDOWN    = 1,                /* Power Down Mode (S/T, UPN), 1 = is in power down */ 
       .DHEN     = 0,                /* D-channel Handling Enable (LT-T) */ 
       .FIL1     = 0,                /* Test Filter enable (applicable only in VIP V2.1 and higher versions) */ 
       .PD       = 0,                /* Phase Deviation Selection (LT-T) */ 
       .PLLS     = 0,                /* Receive PLL Adjustment (S/T, UPN) */ 
       .EXLP     = 0,                /* External Loop (S/T, UPN) */     
       .FIL      = 0,                /* Filter Enable (UPN only) */     
       .CHADR    = 0,                /* Channel_m Address for Commands */ 
       .VIPADR   = 0,                /* VIP_n Address for Commands */ 
    }
};

/* strap pins settings of DELIC */ 
CSTRAP_t g_strap_settings = 
{
    {
        0,    /* !!! not controlled by STRAP Pins, INTERNAL_SOURCE_CLOCK_STRAP:1; PFS, PDC, DCL, FSC, DCL2000 are delayed by some ns (default)*/ 
        1,    /* !!! not controlled by STRAP Pins, DCXO_FAST_SYNCHRONIZATION_ENABLE:1; 1 = Fast synchronization (default) */
        1,    /* RESET_COUNTER_BYPASS_STRAP:1; The internal reset lasts 4-5 8 kHz cycles (> 500 us) after a deactivation of RESET*/
        0,    /* BOOT_STRAP:1; 0 == DSP starts from address FFFEH, and executes the MP boot routine. */
        1,    /* DSP_PLL_POWER_DOWN_STRAP:1; 1 == The PLL is on.*/
        1,    /* PLL_BYPASS_STRAP:1; 1 == The PLL output is used as the source for the 61 MHz clock division chain.*/
        0,    /* EMULATION_BOOT_STRAP:1; 0 = After reset the boot-routine loads the program RAM via the MP-interface */
        0x7,  /* TEST_MODE_STRAP:3; 111 == Regular Work Mode */
        1,    /* PCM_CLOCK_MASTER_STRAP:1; 1 = Clock master, PCM clock pins PDC, PFS are outouts from DELIC */
    }
};

unsigned int g_isdn_base; 
unsigned int g_irq = ( unsigned int ) -1; 
void *g_conn_ids[N_CONN_ID];
struct timer_list timer_vchn_config;   /* timeout to response to vip channel config. cmd */ 

/*-------------------------------------------------------------------------------------*\
 * global DELIC control
\*-------------------------------------------------------------------------------------*/
delic_ctrl_t g_delic_ctrl = 
{ 
    state:              DELIC_S_INITIAL, 
    pf_on_read_reg:     NULL, 
    on_read_reg_n:      0, 
    loopfix_conn_id:    CONN_ID_INVALID, 
};

void on_read_register_IOM2000( mailbox_t *p_mailb );
void on_read_statistics( mailbox_t *p_mailb );
void on_read_strap( mailbox_t *p_mailb );
void on_read_vip_version( mailbox_t *p_mailb );

BOOL delic_cmd_iom2000_write_cfg( vchn_ctrl_t *p_vchn, BOOL reply );

/*-------------------------------------------------------------------------------------*\
 * mailboxes
\*-------------------------------------------------------------------------------------*/
static mailbox_t g_mailboxes[N_MAILBOXES];

#if defined(TRACE_MAILB_ALLOC)
int mailb_get_n_free( void )
{
    unsigned i,n=0;
    for ( i=0; i<N_MAILBOXES; i++ )
    {
        if ( IS_FREE( &g_mailboxes[i] ))
            n++;
    }
    return n;
}
#define DBG_MAILB_POOL( lvl, comment ) \
    DBG( lvl, ( "MAILBOX POOL: %s, %d of %d available"_LF_, \
               comment == NULL ? "" : comment, \
               mailb_get_n_free( ), \
               N_MAILBOXES ));
#else
#define DBG_MAILB_POOL( lvl, comment ) 
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
mailbox_t *mailb_alloc( WORD cmd )
{
    unsigned int i;

    DBG_MAILB_POOL( TRC, "mailb_alloc ... " );

    for ( i=0; i<N_MAILBOXES; i++ )
    {
        EnterCritical(  );
        if ( IS_FREE( &g_mailboxes[i] ))
        {
            g_mailboxes[i].cmd = cmd;          /* cmd may contain flags .... */ 
            g_mailboxes[i].data.n = 0;
            RESERVE_MAILBOX( &g_mailboxes[i] );
            /* DBG( INF, ( HEAD_F "%d for cmd: %s (%x)\n", HEAD,  */
            /*             i,  */
            /*             dbg_get_str( g_dbg_table_cmds, g_mailboxes[i].cmd ), */
            /*             g_mailboxes[i].cmd )); */
            LeaveCritical(  );
            return &g_mailboxes[i];
        }
        LeaveCritical(  );
    }
    DBG( ERR, ( HEAD_F" no mailbox available"_LF_, HEAD ));
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mailb_free( mailbox_t *p_mailb )
{
    if ( _ASSERT( p_mailb != NULL ))
        return ;
    EnterCritical(  );
    /* DBG( TRC, ( HEAD_F "released for cmd: %s\n", HEAD, dbg_get_str( g_dbg_table_cmds, p_mailb->cmd ))); */
    RELEASE_MAILBOX( p_mailb );
    LeaveCritical(  );
    DBG_MAILB_POOL( TRC, "mailb_free done" );
}
/*-------------------------------------------------------------------------------------*\
 * local declarations
\*-------------------------------------------------------------------------------------*/
static BOOL delic_cmd_write_dsp_fw( DWORD cmd, hex_file_t *p_dsp_data, WORD n_values );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static BYTE delic_read_byte( WORD offs )
{
    BYTE reg;
    reg = *(( volatile BYTE * ) ( REG_BASE_MP + offs ));
#if defined(DEBUG_DELIC_IO)
    DBG( TRC, ( "{%s} 0x%x : %#x\n", __func__, ( BYTE * ) ( REG_BASE_MP + offs ), reg ));
#endif    
    return reg;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static WORD delic_read_word( WORD offs )
{
    WORD word = 0;
    word = (*(( volatile BYTE * ) ( REG_BASE_MP + offs ))) & 0xff;
    word |= (( *(( volatile BYTE * ) ( REG_BASE_MP + offs + 1 )) & 0xff ) << 8 ) & 0xff00;
#if defined(DEBUG_DELIC_IO)
    DBG( TRC, ( "{%s} 0x%x : %#x\n", __func__, ( BYTE * ) ( REG_BASE_MP + offs ), word ));
#endif
    return word;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void delic_write_byte( WORD offs, unsigned char val )
{
#if defined(DEBUG_DELIC_IO)
    DBG( TRC, ( "{%s} 0x%x : %#x\n", __func__, ( BYTE * ) ( REG_BASE_MP + offs ), val ));
#endif
    *(( volatile BYTE * ) ( REG_BASE_MP + offs )) = val;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void delic_write_word( WORD offs, unsigned short val )
{
#if defined(DEBUG_DELIC_IO)
    DBG( TRC, ( "{%s} 0x%x : %#x\n", __func__, ( BYTE * ) ( REG_BASE_MP + offs ), val ));
#endif
    *(( volatile BYTE * ) ( REG_BASE_MP + offs )) = ( BYTE ) ( val & 0xff );
    *(( volatile BYTE * ) ( REG_BASE_MP + offs + 1 )) = ( BYTE )(( val >> 8 ) & 0xff );
}
/*-------------------------------------------------------------------------------------*\
 * writes data to MP mailbox
\*-------------------------------------------------------------------------------------*/
BOOL delic_mbox_write( mailbox_t *p_mailb )
{
    __label__ L_FREE_MAILBOX;
    unsigned int i, starttime ;
    BOOL success = TRUE;

    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    /* DUMP_MAILBOX_CMD( TRC, p_mailb ); */
        
    /* wait for busy bit to become released */ 
    starttime = CLOCK( );
    while ( 0x80 == ( delic_read_byte( REG_OFFS_MP_MBUSY )))
    {
        SLEEP( POLL_CYCLE_MB_WRITE_MS );
        if (( CLOCK( ) - starttime ) > TIMEOUT_WRITE )
        {
            DBG( ERR, ( HEAD_F" timeout writing mailbox, cmd %s aborted ..."_LF_, HEAD, dbg_get_str( g_dbg_table_cmds, p_mailb->cmd )));
            success = FALSE;
            goto L_FREE_MAILBOX;
        }
    }
    delic_write_word( REG_OFFS_MP_MGEN, ( WORD ) p_mailb->gen_data );
    for ( i=0; i<p_mailb->data.n; i++ )
        delic_write_word( REG_OFFS_MP_MP_MDTX + i * 2, p_mailb->data.data[i] );
    /* zum Schluss cmd schreiben -> Interrupt wird gesetzt */ 
    delic_write_byte( REG_OFFS_MP_MCMD, ( unsigned char ) ( p_mailb->cmd & 0xff ));

L_FREE_MAILBOX:
    MAILB_FREE( p_mailb );
#if defined( POLL_INDICATIONS )
    if ( g_delic_ctrl.state == DELIC_S_AUTOPOLL )
    {
        mailbox_t *p_mailb;
        if ( NULL == ( p_mailb = delic_mbox_read( 10 )))
            return success;
        delic_ind_hdlr( p_mailb );
    }
#endif
    return success;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline BOOL delic_is_data_avail( void )
{
    if ( 0x80 & delic_read_byte( REG_OFFS_MP_OBUSY ))
        return TRUE;
    else
        return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * reads data from dsp mailbox 
 * timeout: ms to wait for indication
 * return: indication value
\*-------------------------------------------------------------------------------------*/
#define N_FROM_OGEN_LOW   0xff
#define N_FROM_OGEN_HIGH  0xfe

typedef struct 
{
   unsigned int ind;
   unsigned int mgen;   /* mgen used, 0 == not coded */ 
   unsigned n_data;     /* number of data, 0 == no data, 0xff == according to MGEN LOW */ 
} delic_ind_format_t;

#define IND( a ) (( unsigned char )(( IND_##a ) & 0xff ))

delic_ind_format_t g_ind_formats[] = 
{
    { IND(START_LOADING_PROGRAM_RAM),			 0,				0 },
    { IND(START_LOADING_DATA_RAM),				 0,				0 },
    { IND(ERROR),				                 0,				0 },
    { IND(FIRMWARE_VERSION),                     0,				2 },
    { IND(READ_REGISTER),                        1,				N_FROM_OGEN_LOW },
    { IND(QUEUE_OVERFLOW),                       0,				0 },
    { IND(COMMAND_ERROR),                        0,				0 },
    { IND(IOM_2000_DELAY),                       1,				0 } ,
    { IND(FINISH_VIP_CHANNEL_CONFIGURATION),	 1,				2 },
    { IND(IOM2_CHANGE_DETECTED),				 1,				N_FROM_OGEN_HIGH },
    { IND(IOM2_TRANSFER_READY),                  0,				0 },
    { IND(IOM2_RECEIVE_CONTINUOUS),              1,				N_FROM_OGEN_HIGH },
    { IND(IOM2_RECEIVE),	            		 1,				N_FROM_OGEN_HIGH },
    { IND(IOM2_TRANSMIT_ABORT),                  0,				0 },	
    { IND(IOM2_MONITOR_ACTIVE),                  1,				0 },
    { IND(IOM2000_CHANGE_DETECTED),				 1,				N_FROM_OGEN_HIGH },
    { IND(HDLC_ERROR),				             1,				1 },
    { IND(HDLC_TRANSMIT_READY),				     1,				0 },
    { IND(HDLC_RECEIVE),				         1,				N_FROM_OGEN_HIGH },
    { IND(HDLC_RECEIVE_CONTINUOUS),              1,				N_FROM_OGEN_HIGH },
    { IND(GHDLC_RECEIVE),		        		 1,				N_FROM_OGEN_HIGH },
    { IND(GHDLC_RECEIVE_CONTINUOUS),			 1,				N_FROM_OGEN_HIGH },
    { IND(GHDLC_TRANSMIT_READY),                 0,				0 },
    { IND(GHDLC_ERROR),                          1,				1 },
    { IND(GHDLC_FATAL_ERROR),                    1,				1 },
    { IND(PB_TONE_DETECT),                       1,				1 },
    { IND(PB_DTMF_TONE_START_DETECT),            1,				0 },
    { IND(PB_DTMF_TONE_END_DETECT),              1,				0 },
    { IND(PB_NO_DELIC_PB_CHIP_DETECT),           0,				0 },
    { IND(CONF_OVERFLOW_INDICATION),             1,				0 },
    { NO_CMD_IND,                                0,				0 }   /* end of table */ 
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline delic_ind_format_t *get_ind_format( unsigned int ind )
{
    unsigned int i = 0;

    while ( g_ind_formats[i].ind != NO_CMD_IND )
    {
        if ( g_ind_formats[i].ind == ind )
        {
            return &g_ind_formats[i];
        }
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
mailbox_t *delic_mbox_read( unsigned int timeout )
{
    unsigned int i, n, starttime;
    mailbox_t *p_mailb;
    WORD cmd;
    BYTE busy;
    delic_ind_format_t *p_format;

    /* wait for busy bit becomes set -> indication available */ 
    starttime = CLOCK( );
    do 
    {
        busy = delic_read_byte( REG_OFFS_MP_OBUSY ); 
        if ( busy & 0x80  )
            break;
        SLEEP( timeout ? 1 : 0 );
        if (( CLOCK( ) - starttime ) > timeout )
        {
            /* DBG( TRC, ( HEAD_F" timeout reading mailbox"_LF_, HEAD )) */
            return NULL;
        }
    }
    while ( 1 );

    cmd = delic_read_byte( REG_OFFS_MP_OCMD );
    p_mailb = MAILB_ALLOC( I_IND( cmd ));
    if ( _ASSERT( NULL != p_mailb ))
        return NULL;

    p_format = get_ind_format( cmd );
    if ( _ASSERT( NULL != p_format ))
    {
        DBG( TRC, ( HEAD_F "ind: %#x format not found" _LF_, HEAD, ( unsigned char ) cmd ));
        MAILB_FREE( p_mailb );
        return FALSE;
    }
    if ( p_format->mgen )
        p_mailb->gen_data = delic_read_word( REG_OFFS_MP_OGEN ); 
    else
        p_mailb->gen_data = 0xff;  

#if !defined( NDEBUG )
    if ( p_format->n_data == N_FROM_OGEN_LOW || p_format->n_data == N_FROM_OGEN_HIGH ) 
    {
        if ( _ASSERT( p_format->mgen != 0 ))
        {
            MAILB_FREE( p_mailb );
            return NULL;
        }
    }
#endif
    n = p_format->n_data == N_FROM_OGEN_LOW ? p_mailb->gen_data & 0xff :
        p_format->n_data == N_FROM_OGEN_HIGH ? ( p_mailb->gen_data >> 8 ) & 0xff :
        p_format->n_data;

#if 0
    DBG( TRC, ( HEAD_F "%s, %#x(%#x), %#x, n = %d" _LF_, HEAD, 
                dbg_get_str( g_dbg_table_inds, p_mailb->cmd ), 
                p_format->mgen, p_mailb->gen_data, 
                p_format->n_data, 
                n ));
#endif
    
    for ( i=0; i<n; i++ )
        p_mailb->data.data[i] = delic_read_word( REG_OFFS_MP_ODTX + ( 2 * i ));
    p_mailb->data.n = n;
    
#if !defined(NDEBUG) && 0
    dbg_dump_mailb( F_IND );
#endif
    delic_write_byte( REG_OFFS_MP_OBUSY, 0 );  /* writing to this reg. resets the busy bit automaticly */ 

    /* DUMP_MAILBOX_IND( TRC, p_mailb ); */

    return p_mailb; 
}
#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------------------*/
void dbg_send_test_pulse( void )
{
    delic_cmd_iom2000_write_ci( 0, 0, 0x02 );  /* VIP0, chan 1, testmode */ 
    delic_cmd_iom2000_write_ci( 0, 1, 0x02 );  /* VIP0, chan 1, testmode */ 
    delic_cmd_iom2000_write_ci( 0, 2, 0x02 );  /* VIP0, chan 1, testmode */ 
    delic_cmd_iom2000_write_ci( 0, 3, 0x02 );  /* VIP0, chan 1, testmode */ 
}
/*-------------------------------------------------------------------------------------*\
 * switching of loops via VIP
 * in LT-S/T mode there are internal loops are switched by LOOP bit in 
\*-------------------------------------------------------------------------------------*/
BOOL delic_handle_VIP_loops( vchn_ctrl_t *p_vchn, BOOL onoff )
{
    BOOL success;

    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;

    DBG( INF, ( HEAD_F" %s"_LF_, HEAD, onoff ? "ON" : "OFF" ));

    if ( onoff )
        p_vchn->ticcmr.LOOP = 1;   
    else
        p_vchn->ticcmr.LOOP = 0;

    success = delic_cmd_iom2000_write_cfg( p_vchn, TRUE );

    return success;
}

#endif

vchn_ctrl_t *gp_vchn_default = NULL;  /* the NT- channel which delivers the ref. channel if no TE is active */ 
vchn_ctrl_t *gp_vchn_active = NULL;    /* the channel which currently delivers the ref. channel */ 
/*-------------------------------------------------------------------------------------*\
 * selection of ref. channel for DELIC-XCLK
 * if first TE becomes active choose this and keep until inactivity 
 * if currently active TE becomes inactive first look for other active TEs ->
 *  if found 
 *      choose this 
 *  else
 *      choose default (NT0) 
 *
 * args:   ptr to changed channel      
 * return: ptr to currently active reference channel
\*-------------------------------------------------------------------------------------*/
vchn_ctrl_t *delic_handle_ref_chn( vchn_ctrl_t *p_vchn_changed )
{
    vchn_ctrl_t *p_vchn, *p_vchn_active_old;
    vchn_addr_t addr;

    /* if standard NT-ref channel is not choosen -> doing it here */ 
    if ( NULL == gp_vchn_default ) 
    {
        addr.vip = 0; addr.chn = 0; addr.type = TYPE_D;
        do  
        {
            p_vchn = blk_get_vchn_by_addr( &addr );
            if ( _ASSERT( NULL != p_vchn ))
                return NULL;
            if ( p_vchn->mode == CTRLR_MODE_LT_T )
            {
                DBG( INF, ( HEAD_F "set default ref. channel: %d" _LF_, HEAD, addr.chn ));
                break;
            }
            p_vchn = NULL;
            addr.chn++;
        } while ( addr.chn < N_BLK_CTRLR );
        if ( _ASSERT( NULL != p_vchn ))
            return NULL;
        gp_vchn_default = p_vchn;   /* first TE channel is used */ 
    }
    if ( NULL == gp_vchn_active )
    {
        gp_vchn_active = gp_vchn_default;
        delic_cmd_iom2000_select_ref_chn( gp_vchn_active );
    }
    p_vchn_active_old = gp_vchn_active;

    /* handle changed channel */ 
    if ( NULL != p_vchn_changed )
    {
        if ( CTRLR_MODE_LT_T == p_vchn_changed->mode )
        {   /* only changes in TE channels are to be handled */ 
            if ( VCHN_S_LT_T_ACTIVATED == p_vchn_changed->state )
            {   /* TE channel was activated */ 
#if 1
                if ( gp_vchn_active->addr.vip >= p_vchn_changed->addr.vip )
                    if ( gp_vchn_active->addr.chn > p_vchn_changed->addr.chn )
                       gp_vchn_active = p_vchn_changed;
#else
                if ( gp_vchn_default == gp_vchn_active )
                {   /* currently NT default is used -> switch to new channel */ 
                   gp_vchn_active = p_vchn_changed;
                }
#endif
            }
            else
            {   /* TE channel became inactive */ 
                if ( gp_vchn_active == p_vchn_changed )
                {   /* the changed channel is currently the reference -> look for first active TE */ 
                    addr.vip = 0; addr.chn = 0; addr.type = TYPE_D;
                    do  
                    {
                        p_vchn = blk_get_vchn_by_addr( &addr );
                        if ( _ASSERT( NULL != p_vchn ))
                            return NULL;
                        if ( p_vchn->mode == CTRLR_MODE_LT_T )
                        {
                            if ( VCHN_S_LT_T_ACTIVATED == p_vchn->state )
                                break;
                        }
                        p_vchn = NULL;
                        addr.chn++;
                    } while ( addr.chn < N_S0_CTRLR );
                    if ( NULL != p_vchn )
                        gp_vchn_active = p_vchn;
                    else
                        gp_vchn_active = gp_vchn_default;
                }
            }
        }
    }
    DBG( INF, ( HEAD_F "old: %d, new: %d" _LF_ , HEAD, p_vchn_active_old->addr.chn, gp_vchn_active->addr.chn ));
    if ( p_vchn_active_old != gp_vchn_active )
        delic_cmd_iom2000_select_ref_chn( gp_vchn_active );
    return gp_vchn_active;
}
/*-------------------------------------------------------------------------------------*\
 * initialization of IOM 2000
\*-------------------------------------------------------------------------------------*/
BOOL delic_init_transiu( void )
{
    vchn_ctrl_t *p_vchn;

    DBG( TRC_INIT, ( HEAD_F _LF_, HEAD ));

    delic_cmd_write_register( REG_TICR, SETUP_TICR );     /* rate, DX, CDM line enabling  */ 
    /* scrambler register, for Upn only */ 
    delic_cmd_write_register( REG_SCMOD, 0x0001 );        /* von Konfig.: Scrambling compatible to OCTAT-P PEB 2096*/ 
    /* test loop register for Upn mode ( 32 bit ), all loops off */ 
    delic_cmd_write_register( REG_TUTLR, 0x0000 );   
    delic_cmd_write_register( REG_TUTLR + 1, 0x0000 );  

    delic_cmd_write_register( REG_SW_IOM2000_N_CHANS, IOM2000_N_CHANS_SETUP );  /* Number of IOM-2000 Channels Used */ 

    /* Read VIP Version Number */
    if ( ! delic_cmd_read_register( REG_VIPSTR0, 1, on_read_vip_version ))
        return FALSE;

    /*-------------------------------------------------------------------------------------*\
     * trigger the channel configuration:
     * The IOM-2000 command/status exchange mechanism allows only one channel to be
     * configured in one FSC cycle. This means that a channel can be configured every 125 ¿s.
     * To give the ¿P a notification that the DELIC-PB is able to receive the next channel
     * configuration command, an indication is sent.
     * -> send to first channel, the others are config on ind. to finish channel channel ind.
    \*-------------------------------------------------------------------------------------*/
    p_vchn = blk_get_vchn_unconfg(  );
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;
    vchn_send_config( p_vchn );

    DBG( TRC_INIT, ( HEAD_F " done."_LF_, HEAD ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
WORD delic_setup_hdlc_chn( int chn, WORD subs_addr_rx, WORD subs_addr_tx, ctrlr_mode_t ctrl_mode )
{
    int chn_def;
    
    delic_cmd_write_register( REG_HCCV + chn, SETUP_HCCV | 1 << 5 );    /* HDLCU command RAM, Channel n, Reset */  
    delic_cmd_write_register( REG_HCCV + chn, SETUP_HCCV );             /* HDLCU command RAM, Channel n,  */  
    /* receive addr. to Software Register Array (SRA) */ 
    delic_cmd_write_register( SRA_SRC_ADDR( chn ), subs_addr_rx );
    /* transmit addr. to Software Register Array (SRA) */ 
    delic_cmd_write_register( SRA_DST_ADDR( chn ), subs_addr_tx );
    /* Channel Definition Array */ 
    if ( CTRLR_MODE_LT_T == ctrl_mode )  /* collision handling only in this mode */ 
        chn_def = CHDEF_DEF_GEN | 1 << 6 | 0 << 7;
    else if ( CTRLR_MODE_LT_S_PP == ctrl_mode || CTRLR_MODE_LT_S_SP == ctrl_mode )
        chn_def = CHDEF_DEF_GEN;
    else
    {
        _ASSERT( 0 );
        DBG( ERR, ( HEAD_F" invalid channel parameter"_LF_, HEAD ));
        return 0;
    }
    chn_def |= 1 << 4; /* channel active */ 
    delic_cmd_write_register( CHDEF_ADDR( chn ), chn_def );           /* Channel definition array */ 
    
    DBG( TRC_INIT, ( HEAD_F "chn: %d done, src: %#x, dst: %#x" _LF_, HEAD, chn, subs_addr_rx, subs_addr_tx ));
    return chn_def;
}
/*-------------------------------------------------------------------------------------*\
 * activate/deactivate of one hdlc channel in channel definition array
\*-------------------------------------------------------------------------------------*/
void delic_hdlc_chn_act_deact( int chn, WORD chn_def, int onoff )
{
    if ( _OFF_ == onoff )
        chn_def &= ~( 1 << 4 ) ;
    else
        chn_def |= 1 << 4;
    delic_cmd_write_register( CHDEF_ADDR( chn ), chn_def );           /* Channel definition array */ 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static BOOL delic_init_clocks( void )
{
    mailbox_t *p_mailb;

    delic_cmd_write_register( REG_CPDC,    SETUP_CPDC ); 
    delic_cmd_write_register( REG_CPFS,    SETUP_CPFS ); 
    delic_cmd_write_register( REG_CLKOUT,  SETUP_CLKOUT );  
    delic_cmd_write_register( REG_CREFSEL, SETUP_CREFSEL ); 
    SLEEP( 1 );   /* see: DELIC SW Manual 3.5.2 */ 
    /* SLEEP( 1000 );   [+ see: DELIC SW Manual 3.5.2 +]  */
    delic_cmd_write_register( REG_CREFCLK, SETUP_CREFCLK  );  
    delic_cmd_write_register( REG_CDCL2,   SETUP_CDCL2 );  
    delic_cmd_write_register( REG_CDCL,    SETUP_CDCL  );  
    delic_cmd_write_register( REG_CFSC,    SETUP_CFSC  );  
    
    delic_cmd_write_register( REG_CL1CLK,  SETUP_CL1CLK );  
    /* has to written once during initialization (dont care) to bring the rising edge of FSC close to PFS. */
    delic_cmd_write_register( REG_CPFSSY,  SETUP_CPFSSY );  
    
    /* select channel wich delivers 1.536 MHz ref. clock to delic in LT-T mode */ 
    p_mailb = MAILB_ALLOC( CMD_IOM_2000_REFERENCE_CHANNEL_SELECT );
    if ( NULL == p_mailb )
        return FALSE;
    p_mailb->gen_data = ( SAD_BUILD( CFG_REFCLK_VIP, CFG_REFCLK_CHN ) & 0x1f ) | ( 0 << 7 );  /* no external clock ref. source for VIP */ 
    p_mailb->data.n = 0;          
    delic_mbox_write( p_mailb );

    DBG( INF, ( HEAD_F" done."_LF_, HEAD ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_register_ticcmr( mailbox_t *p_mailb )
{
    TICCMR_t ticcmr; 

    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }

    _ASSERT( p_mailb->data.n == 2 );

    ticcmr.r[0] = p_mailb->data.data[1];
    ticcmr.r[1] = p_mailb->data.data[0];

    DBG( INF, ( HEAD_F "N: %d, WR: %d, READ: %d, MOSEL: %d, MODE: %d" _LF_, HEAD, 
                p_mailb->gen_data, 
                ticcmr.WR,
                ticcmr.RD,
                ticcmr.MOSEL,
                ticcmr.MODE ));

    g_delic_ctrl.pf_on_read_reg = NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_register_IOM2000( mailbox_t *p_mailb )
{
    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }
    DBG( INF, ( HEAD_F "N: %d, VAL: %#x %#x" _LF_, HEAD, 
                p_mailb->gen_data, 
                p_mailb->data.data[0],
                p_mailb->data.data[1] ));

    g_delic_ctrl.pf_on_read_reg = NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_strap( mailbox_t *p_mailb )
{
    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }
    /* see DelicAddendum.pdf: */
    /* 1. After Boot read register CSTRAP to detect the value */
    /* 2. Set only bit CSTRAP:DCXO to ¿0¿ and set the others as detected before */
    if ( _ASSERT( 0 == (( g_strap_settings.r ^ (( WORD ) p_mailb->data.data[0] )) & ~STRAP_REGISTER_MASK )))
    {
        DBG( ERR, ( HEAD_F "ERROR: difference: 0x%04X != 0x%04X (from pins)" _LF_, HEAD, 
                    g_strap_settings.r, 
                    p_mailb->data.data[0] ));
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }

    DBG( TRC, ( HEAD_F "STRAP REG: %#x" _LF_, HEAD, p_mailb->data.data[0] ));
    
    delic_cmd_write_register( REG_CSTRAP, g_strap_settings.r & ~0x2 );
    g_delic_ctrl.pf_on_read_reg = NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_vip_version( mailbox_t *p_mailb )
{
#if !defined(NDEBUG)
    unsigned int version; 
#endif
    
    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }

#if !defined(NDEBUG)
    version = (( p_mailb->data.data[0] & 0x600 ) >> 9 ) & 0x3; 
    DBG( INF, ( HEAD_F "%s, VIP-Version: V%s"_LF_, HEAD, 
        g_vip_type == VIP_TYPE_VIP_8 ? "VIP-8" : "VIP", 
        version == 0 ? "1.1" :
        version == 1 ? "2.1" :
        version == 2 ? "2.2" : "???" ));
#endif
    g_delic_ctrl.pf_on_read_reg = NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_register_tccr( mailbox_t *p_mailb )
{
    unsigned int n, i, j; 

    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }
    n = p_mailb->gen_data;
    for ( i=0; i<n; i++ )
    {
        DBG( TRC_INIT, ( HEAD_F "Mode of channel on VIP %d ... " _LF_, HEAD, i ));
        for ( j=0; j<8; j++ )
        {
            DBG( TRC_INIT, ( HEAD_F "chn: %d is in mode %s" _LF_, HEAD, 
                        j,
                        dbg_get_str( g_dbg_tccr_mode, ( p_mailb->data.data[i] >> j*2 ) & 0x3 )));
        }
    }
    g_delic_ctrl.pf_on_read_reg = NULL;
}
/*-------------------------------------------------------------------------------------*\
 * EMIF async bank configuration register: from include/asm/mach-ohio/hw_emif.h
\*-------------------------------------------------------------------------------------*/
union EMIF_AsyncBankCR {
    struct _EMIF_AsyncBankCR {
        volatile unsigned int asize : 2;
        volatile unsigned int ta : 2;
        volatile unsigned int r_hold : 3;
        volatile unsigned int r_strobe : 6;
        volatile unsigned int r_setup : 4;
        volatile unsigned int w_hold : 3;
        volatile unsigned int w_strobe : 6;
        volatile unsigned int w_setup : 4;
        volatile unsigned int ew : 1;
        volatile unsigned int ss : 1;
    } Bits;
    volatile unsigned int i;
};
/*-------------------------------------------------------------------------------------*\
 * register map for EMIF: we use AsyncBankCR only 
\*-------------------------------------------------------------------------------------*/
struct EMIF_register_memory_map {
    volatile unsigned int   RevCodeSR : 32;
    volatile unsigned int   AsyncWaitCycleCR : 32;
    volatile unsigned int   SDRAMBankCR : 32;
    volatile unsigned int   SDRAMRefreshCR : 32;
    union EMIF_AsyncBankCR  AsyncBankCR[4];
    volatile unsigned int   SDRAMTimingReg : 32;
    volatile unsigned int   empty0 : 32;
    volatile unsigned int   empty1 : 32;
    volatile unsigned int   empty2 : 32;
    volatile unsigned int   TotalAccesses : 32;
    volatile unsigned int   TotalActivate : 32;
};
#if defined(PROCFS_PRINT_SWITCHING_TABLE)

#define N_MAX_WORDS ( Max_Channel_To_Switch * 2 )    /* max. is size of switching table */ 

struct s_mem_read 
{
    WORD start_addr;
    WORD n_to_read;
    WORD n_read;
    WORD n_block;      /* words to read with one command */ 
    WORD idx;
    WORD data[N_MAX_WORDS];
} g_mem_read;

/*-------------------------------------------------------------------------------------*\
 * one block of memory was read
\*-------------------------------------------------------------------------------------*/
static void on_read_mem( mailbox_t *p_mailb )
{
    unsigned int n = 0, i;
    WORD n_words;
    WORD *p_data;

    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }
    n = p_mailb->gen_data & 0xf;

    p_data = &g_mem_read.data[g_mem_read.n_read];
    for ( i=0; i<n; i++ )
    {
        *p_data++ = p_mailb->data.data[i];
    }
    g_mem_read.n_read += n;
    g_delic_ctrl.pf_on_read_reg = NULL;

    if ( g_mem_read.n_to_read > g_mem_read.n_read )
    {   /* read next */ 
        n_words = g_mem_read.n_to_read - g_mem_read.n_read >= g_mem_read.n_block ? 
            g_mem_read.n_block : 
            g_mem_read.n_to_read - g_mem_read.n_read;
        delic_cmd_read_register( g_mem_read.start_addr + g_mem_read.n_read, n_words, on_read_mem );
    }
    else
    {
        int n_colums = 2, c = 0, n, n_remain;
        char line[0xff], *p_line = &line[0];
        const char *p_cont = "...";
        WORD addr = g_mem_read.start_addr;

        DBG( TRC, ( HEAD_F "complete ..." _LF_, HEAD )); 

        for ( i=0; i<g_mem_read.n_read; i++ )
        {
            if ( 0 == c )
            {
                p_line = &line[0];
                n_remain = sizeof( line ) - strlen( p_cont ) - 1;
                
                n = snprintf( p_line, n_remain, "%#x: ", addr );
                p_line += n;
                n_remain -= n;
            }
            if ( n_remain <= 0 )
            {
                DBG( INF, ( "%s" _LF_, p_cont ));
                break; 
            }
            n = snprintf( p_line, n_remain, "%#x ", g_mem_read.data[i] );
            p_line += n;
            n_remain -= n;
            if ( ++c >= n_colums )
            {
                DBG( INF, ( "%s" _LF_, line ));
                addr += n_colums;
                c = 0;
            }
        }
        g_mem_read.start_addr = 0;
        g_mem_read.n_to_read = 0;
        g_mem_read.n_read = 0;
    }
}
/*-------------------------------------------------------------------------------------*\
 * starts reading of a block of memory
\*-------------------------------------------------------------------------------------*/
void mem_read_start( WORD start_addr, WORD n_words_to_read )
{
    WORD n_words;

    DBG( INF, ( HEAD_F "reading %d words from addr: %#x" _LF_, HEAD, n_words_to_read, start_addr )); 

    if ( _ASSERT( g_delic_ctrl.pf_on_read_reg == NULL ))
        return ;
    if ( _ASSERT( N_MAX_WORDS >= n_words_to_read ))
        return ;

    g_mem_read.start_addr = start_addr;
    g_mem_read.n_to_read = n_words_to_read;
    g_mem_read.n_read = 0;
    g_mem_read.n_block = 8;
    memset( &g_mem_read.data[0], sizeof( g_mem_read.data ), 0 );

    n_words = g_mem_read.n_to_read - g_mem_read.n_read >= g_mem_read.n_block ? 
        g_mem_read.n_block : 
        g_mem_read.n_to_read - g_mem_read.n_read;

    delic_cmd_read_register( g_mem_read.start_addr + g_mem_read.n_read, n_words, on_read_mem );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_switching_table_addr( mailbox_t *p_mailb )
{
    WORD addr;

    if ( _ASSERT( NULL != p_mailb ))
        return ;
    if ( _ASSERT( 1 == ( p_mailb->gen_data & 0xf )))
        return ;
    addr = p_mailb->data.data[0];
    DBG( TRC, ( HEAD_F "table start address: 0x%x" _LF_, HEAD, addr ));

    g_delic_ctrl.pf_on_read_reg = NULL;  /* new call to read_register */ 
    mem_read_start( addr, Max_Channel_To_Switch * 2 );
}
#endif
#if defined( SHOW_DSP_STATISTIC )
struct timer_list timer_dsp_perf;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void on_read_perf_reg( mailbox_t *p_mailb )
{
    WORD stati;

    if ( _ASSERT( NULL != p_mailb ))
    {
        g_delic_ctrl.pf_on_read_reg = NULL;
        return ;
    }
    stati = p_mailb->data.data[0] & 0xff;
    g_delic_ctrl.pf_on_read_reg = NULL;
    
#if defined(_USE_PROC_FS_)
    if ( stati > g_delic_proc_info.stati )
        g_delic_proc_info.stati = stati;
#else
    DBG( TRC, ( "DELIC-DSP statistic: %d (%u%%)" _LF_, stati, (stati*100)/125 ));
#endif

    if ( stati == 0 )
    {
        DBG( ERR, ( HEAD_F "ERROR: DSP dead?" _LF_, HEAD ));
    }
    else if ( stati >= 125 )
    {
        DBG( ERR, ( HEAD_F "ERROR: DSP performance" _LF_, HEAD ));
        delic_cmd_write_register( REG_STATI, 0 );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dsp_perf_timer_func( unsigned long dummy )
{
    delic_cmd_read_register( REG_STATI, 1, on_read_perf_reg );
    
    timer_dsp_perf.expires = jiffies + ( TIMEOUT_DSP_PERFORMANCE_MS * HZ ) / 1000;
    add_timer( &timer_dsp_perf );
}
#endif
/*-------------------------------------------------------------------------------------*\
 * active reset of delic
\*-------------------------------------------------------------------------------------*/
void delic_reset_pin( int level )
{
    DBG( INF, ( HEAD_F "level: %d" _LF_, HEAD, level )); 
    if ( level == 0 )
    {
        avm_gpio_out_bit( GPIO_DELIC_RESET, 0 );
        SLEEP( 100 );
    }
    else 
    {
        avm_gpio_out_bit( GPIO_DELIC_RESET, 1 );
    }
}
/*-------------------------------------------------------------------------------------*\
 * first level init, keep delic in reset
\*-------------------------------------------------------------------------------------*/
void delic_hw_init( void )
{
    struct EMIF_register_memory_map *p_emif_regs = ( struct EMIF_register_memory_map * ) 0xa8610800;
    /* EMIF für DELIC konfigurieren: siehe drivers/char/Piglet/piglet_file.c */ 
    union EMIF_AsyncBankCR EMIF_Config = 
    {
        {   /*--- program mode ---*/
            0,      /*--- asize (0=8-Bit, 1=16-Bit, 2=32 Bit ---*/
            0x3,    /*--- ta ---*/
            0x3,    /*--- r_hold ---*/
            0x5,   /*--- r_strobe ---*/
            0x1,    /*--- r_setup ---*/
            0x3,    /*--- w_hold ---*/
            0x5,   /*--- w_strobe ---*/
            0x1,    /*--- w_setup ---*/
            0x0,    /*--- ew (1=extendend wait mode enabled) ---*/
            0x0     /*--- ss (1=select strobe mode) ---*/
        }
    };

    /* reset pin  */ 
    avm_gpio_ctrl( GPIO_DELIC_RESET, GPIO_PIN, GPIO_OUTPUT_PIN );
    delic_reset_pin( 0 ); 

    p_emif_regs->AsyncBankCR[3] = EMIF_Config;
    DBG( TRC, ( HEAD_F "DELIC-EMIF Async Bank 5 Config = %x" _LF_, HEAD, ( unsigned int ) ( p_emif_regs->AsyncBankCR[3].i ))); 

    if ( _ASSERT(( unsigned int ) - 1 != g_irq ))
        return ;
    DBG( TRC, ( HEAD_F "IRQ: %d" _LF_, HEAD, g_irq ));
    /* configure irq from DELIC to falling level triggered, */ 
    avm_gpio_ctrl( GPIO_DELIC_IREQ, FUNCTION_PIN, GPIO_INPUT_PIN );
    ohioint_set_type( g_irq, ohio_interrupt_type_edge, ohio_interrupt_type_active_low );

#if !defined(NDEBUG) && 0
    avm_gpio_ctrl( GPIO_DELIC_TEST, GPIO_PIN, GPIO_OUTPUT_PIN );
#endif
    
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int delic_init( void )
{
    int i, conn_id;
    mailbox_t *p_mailb;

    init_timer( &timer_vchn_config );
    timer_vchn_config.expires = 0;
    
    delic_reset_pin( 1 ); /* release reset pin  */ 

    SET_STATE( DELIC_S_INITIAL );

    /* polling, interrupt ist noch inaktiv */ 
    if ( NULL == ( p_mailb = delic_mbox_read( TIMEOUT_IND_START_LOADING_PROGRAM_RAM )))
    {
        DBG( ERR, ( HEAD_F "booting aborted. missing IND_START_LOADING_PROGRAM_RAM" _LF_, HEAD ));
        return FALSE;
    }
    if ( IND_START_LOADING_PROGRAM_RAM != p_mailb->cmd )
    {
        if ( IND_ERROR == p_mailb->cmd )
        {
            DBG( ERR, ( "ERROR: %s"_LF_, dbg_get_str( g_dbg_table_error_ind, GET_BOOT_ERROR( p_mailb->cmd ))));
        }
        else
        {
            DBG( ERR, ( HEAD_F "invalid indication: %#x (expecting IND_START_LOADING_PROGRAM_RAM)" _LF_, HEAD, p_mailb->cmd ));
        }
        MAILB_FREE( p_mailb );
        return FALSE;
    }
    MAILB_FREE( p_mailb );

    DBG( ERR, ( HEAD_F "now loading firmware for DELIC: %s, build at %s" _LF_, HEAD, 
                g_delic_fw_file_str, 
                g_delic_fw_gen_date_str ));

    p_mailb = MAILB_ALLOC( CMD_START_BOOT );
    if ( _ASSERT( delic_mbox_write( p_mailb )))
        return FALSE;

    /* code is written to delic, including CMD_FINISH_BOOT */ 
    if ( _ASSERT( delic_cmd_write_dsp_fw( CMD_WRITE_PROGRAM_MEMORY, &g_dsp_code[0], sizeof( g_dsp_code ) / sizeof( hex_file_t ))))
        return FALSE;
    
    /* DELIC has to send IND_START_LOADING_DATA_RAM */ 
    if ( NULL == ( p_mailb = delic_mbox_read( TIMEOUT_IND_START_LOADING_DATA_RAM )))
    {
        DBG( ERR, ( HEAD_F "booting aborted. missing IND_START_LOADING_DATA_RAM" _LF_, HEAD ));
        return FALSE;
    }
    if ( IND_START_LOADING_DATA_RAM != p_mailb->cmd )
    {
#if !defined( NDEBUG )
        if ( IND_ERROR == ( p_mailb->cmd & ~0x3 ))
            DBG( ERR, ( "BOOT ERROR: %s"_LF_, dbg_get_str( g_dbg_table_error_ind, GET_BOOT_ERROR( p_mailb->cmd ))));
        else
            DBG( ERR, ( HEAD_F "invalid indication: %#x (expecting IND_START_LOADING_DATA_RAM)" _LF_, HEAD, p_mailb->cmd ));
#endif
        MAILB_FREE( p_mailb );
        return FALSE;
    }
    MAILB_FREE( p_mailb );
    p_mailb = MAILB_ALLOC( CMD_START_BOOT );
    if ( _ASSERT( delic_mbox_write( p_mailb )))
        return FALSE;
    /* data is written to delic, including CMD_FINISH_BOOT */ 
    if ( _ASSERT( delic_cmd_write_dsp_fw( CMD_WRITE_DATA_MEMORY, &g_dsp_data[0], sizeof( g_dsp_data ) / sizeof( hex_file_t ))))
        return FALSE;

    /* DELIC has to send IND_FIRMWARE */ 
    if ( NULL == ( p_mailb = delic_mbox_read( TIMEOUT_IND_FIRMWARE )))
    {
        DBG( ERR, ( HEAD_F "booting aborted. missing TIMEOUT_IND_FIRMWARE" _LF_, HEAD ));
        return FALSE;
    }
    if ( IND_FIRMWARE_VERSION != p_mailb->cmd )
    {
#if !defined( NDEBUG )
        if ( IND_ERROR == p_mailb->cmd )
            DBG( ERR, ( "ERROR: %s"_LF_, dbg_get_str( g_dbg_table_error_ind, GET_BOOT_ERROR( p_mailb->cmd ))));
        else
            DBG( ERR, ( "invalid indication ..."_LF_ ));
#endif
        MAILB_FREE( p_mailb );
        return FALSE;
    }
    else
    {
        DBG( INF, ( "DELIC-Firmware loaded, FW: %d.%d, %s, ROM: %s" _LF_, 
                    ( p_mailb->data.data[0] & 0xf0 ) >> 4,  
                    p_mailb->data.data[0] & 0xf,  
                    (( p_mailb->data.data[0] & 0xff00 ) >> 8 ) == 0xA0 ? "dev." : "rel.", 
                    dbg_get_str( g_dbg_table_fw_version, p_mailb->data.data[1] & 0xff )));
#if defined(_USE_PROC_FS_)
        snprintf( &g_delic_proc_info.fw_version[0], FW_VERSION_LEN-1, "%d.%d, ROM: %s", 
            ( p_mailb->data.data[0] & 0xf0 ) >> 4,
            p_mailb->data.data[0] & 0xf,  
            (( p_mailb->data.data[0] & 0xff00 ) >> 8 ) == 0xA0 ? "dev." : "rel." );
#endif
    }
    MAILB_FREE( p_mailb );

    SET_STATE( DELIC_S_AUTOPOLL );

    /*=====================================================================================*\
     * 2. Configure the ¿P interface
    \*=====================================================================================*/
    /* delic_enable_irq(  ); */

    /*=====================================================================================*\
     * check for strap pins 
    \*=====================================================================================*/
    /* Note: The values of the strap pins sampled are stored in the Strap Status Register */
    /* at address 0xD08F (see DELIC data sheet for details). The content of this */
    /* register should be checked in order to ensure that the strap pins were */
    /* sampled properly. */
    delic_cmd_read_register( REG_CSTRAP, 1, on_read_strap );

    /*=====================================================================================*\
     * 3. Configure DELIC-LC/PB Hardware Registers
    \*=====================================================================================*/
    delic_init_clocks(  );

    /* IOM-2 */ 
    delic_cmd_write_register( REG_ICR, SETUP_ICR );                     /* IOM is idle */ 
    delic_cmd_write_register( REG_ITSCR_SET, SETUP_ITSCR );             /* all outputs in tristate */ 
    /* software register */ 
    delic_cmd_write_register( REG_SW_IOM_CHN_ACTIVE, 0xffff );          /* all IOM-2 channels inactive and usable by PCM */ 
    delic_cmd_write_register( REG_SW_IOM_CI_WIDTH, 0xffff );            /* type: digital subscriber connected, not used */ 

    /* PCM */ 
    delic_cmd_write_register( REG_PCR, SETUP_PCR );
    /* Tristate control, see DS 6.2.3.3, Note: is don't care with current circuit, no tristate handling */ 
    for ( i=0; i<8; i++ )                         /* RESET */ 
        delic_cmd_write_register( REG_PTSC0 + 2 * i + 1, 0x0000 );         /* reset all tristate control register bits */ 
    /* enable first 24 TS of PCM Port: CFG_USED_PCM_PORT */
#if ( PCM_MODE == PCM_MODE_4_32  )
    delic_cmd_write_register( REG_PTSC0 + CFG_USED_PCM_PORT * 4, 0xffff );
    delic_cmd_write_register( REG_PTSC0 + CFG_USED_PCM_PORT * 4 + 2, 0xff );
#elif
#error not implemented
#endif
    /* slots for tone generation */ 
    delic_cmd_write_register( REG_PTSC0 + CFG_PCM_PORT_TEL_TONES * 4, 0xffff );       
    delic_cmd_write_register( REG_PTSC0 + CFG_PCM_PORT_TEL_TONES * 4 + 2, 0xffff );

    /* enable also 2. port (externally looped */ 
    delic_cmd_write_register( REG_PTSC2, 0xffff );  /* FIXME: for testing  */ 

    /* delic_init_hdlc( ); */
    /* HDLC */ 
    hdlc_setup_delic( );
    delic_cmd_write_register( REG_HCR, SETUP_HCR );                     /* HDLCU control register */ 
    /* GHDLC */ 
    delic_cmd_write_register( REG_MUXCTRL, SETUP_MUXCTRL );             /* GHDLC pin usage */ 

    /*=====================================================================================*\
     * init TRANSIU module and VIP Channel Configuration
    \*=====================================================================================*/
    if ( _ASSERT( TRUE == delic_init_transiu( )))
        return FALSE;

    /*=====================================================================================*\
     * 7. Finish initialization Command, see note on SW-manual page 137
    \*=====================================================================================*/
    p_mailb = MAILB_ALLOC( CMD_FINISH_INITIALIZATION );
    if ( _ASSERT( delic_mbox_write( p_mailb )))
        return FALSE;

    /*-------------------------------------------------------------------------------------*\
     * intialization done, operating phase ..
    \*-------------------------------------------------------------------------------------*/
    delic_enable_irq(  );
    
    if ( _ASSERT( NULL != delic_handle_ref_chn( NULL )))
        return FALSE;

#if defined( SHOW_DSP_STATISTIC )
    /* register STATC is reseted by the FSC and incremented every 1 us, if all tasks of the task chain are processed the value of 
     * STATC is written to STATI, this value 0 < x < 125 indicates the DELIC load and the DELIC calculation time needed */ 
    init_timer( &timer_dsp_perf );
    timer_dsp_perf.function = dsp_perf_timer_func;
    timer_dsp_perf.data = 0;
    timer_dsp_perf.expires = jiffies + ( TIMEOUT_DSP_PERFORMANCE_MS * HZ / 1000 );
    add_timer( &timer_dsp_perf );
#endif
    /* first slot of used PCM port looped, used to sync. McBSP to timeslots */ 
    if ( _ASSERT(CONN_ID_INVALID == g_delic_ctrl.loopfix_conn_id ))
        return FALSE;
    conn_id = conn_id_alloc( &g_delic_ctrl.loopfix_conn_id );
    if ( _ASSERT( CONN_ID_INVALID != conn_id ))
        return FALSE;
    delic_cmd_conn( conn_id, UNIT_PCM, 0 + ( CFG_USED_PCM_PORT * 32 ), UNIT_PCM, 0 + ( CFG_USED_PCM_PORT * 32 ));
    /* erst hier eintragen */ 
    g_delic_ctrl.loopfix_conn_id = conn_id;

#if defined( _USE_3PTY_ )
    if ( _ASSERT( TRUE == delic_conf_init( )))
        return FALSE;
#endif
    tone_init( );
#if defined( _USE_IMPUSLE_GEN_ )
    impulse_gen_init( );
#endif

#if !defined( NDEBUG )
    delic_cmd_read_register( REG_TCCR0, 1, on_read_register_tccr );
#endif

#if defined ( _VERIFY_TELEFONE_TONES_ )
    verify_telefone_tones( );                  /* check tones on incomming PCM */ 
#endif

    DBG( INF, ( HEAD_F" done."_LF_, HEAD ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void delic_exit( void )
{
    DBG( INF, ( HEAD_F" "_LF_, HEAD  ));

    delic_disable_irq( );
    delic_reset_pin( 0 ); 

    del_timer_sync( &timer_vchn_config );
#if defined( SHOW_DSP_STATISTIC )
    del_timer_sync( &timer_dsp_perf );
    timer_dsp_perf.function = NULL;
    timer_dsp_perf.expires = 0; 
#endif
#if ( N_TONE_DETECTION_CHNS > 0 )
    tone_detect_exit( );
#endif
#if defined( _USE_IMPUSLE_GEN_ )
   impulse_gen_exit( );
#endif
#if defined(_USE_PROC_FS_)
    delic_proc_exit( );
#endif
}
/*-------------------------------------------------------------------------------------*\
 * delic interrupt context
\*-------------------------------------------------------------------------------------*/
int delic_ind_hdlr( mailbox_t *p_mailb )
{
    BOOL success = TRUE;

    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    
    /* DBG( TRC, ( HEAD_F" %s"_LF_, HEAD, dbg_get_str( g_dbg_table_inds, p_mailb->cmd ))); */

#if defined(_USE_PROC_FS_)
    delic_proc_incr_ind_error( p_mailb->cmd );
#endif

    switch ( p_mailb->cmd )
    {   
        case IND_READ_REGISTER:
            if ( NULL == g_delic_ctrl.pf_on_read_reg )
            {
                DBG( WRN, ( HEAD_F "WARNING: no handler installed, ignoring" _LF_, HEAD ));
                break;
            }
            g_delic_ctrl.pf_on_read_reg( p_mailb );  /* new handler may be set inside */ 
            break;
        case IND_QUEUE_OVERFLOW:
            DBG( ERR, ( HEAD_F" %s, overflow in send queue of DELIC"_LF_, HEAD, dbg_get_str( g_dbg_table_inds, IND_QUEUE_OVERFLOW )));
            break;
        case IND_COMMAND_ERROR:
            DBG( ERR, ( HEAD_F" %s, DELIC received invalid command"_LF_, HEAD, dbg_get_str( g_dbg_table_inds, IND_COMMAND_ERROR )));
            break;
        case IND_FINISH_VIP_CHANNEL_CONFIGURATION:
        case IND_IOM2000_CHANGE_DETECTED:
            vchn_ind_hdlr( p_mailb );
            break;
        case IND_HDLC_ERROR:
            /* fall through */ 
        case IND_HDLC_TRANSMIT_READY:
        case IND_HDLC_RECEIVE:
        case IND_HDLC_RECEIVE_CONTINUOUS:
            hdlc_ind_hdlr( p_mailb );
            break;
        case IND_CONF_OVERFLOW_INDICATION:
            DBG( ERR, ( HEAD_F "WARNING: conf: %d: data overflow" _LF_, HEAD, p_mailb->gen_data  ));
            break;
#if ( N_DTMF_DETECTION_CHNS > 0 )
        case IND_PB_DTMF_TONE_START_DETECT:
        case IND_PB_DTMF_TONE_END_DETECT:  
            success = dtmf_ind_hdlr( p_mailb );
            break;
#endif
#if ( N_TONE_DETECTION_CHNS > 0 )
        case IND_PB_TONE_DETECT:
            success = tone_ind_hdlr( p_mailb );
            break;
#endif
        default: 
            DBG( WRN, ( HEAD_F "WARNING: indication (%#x) not handled" _LF_, HEAD, ( unsigned char ) p_mailb->cmd ));
            success = FALSE;
            break;
    }
    MAILB_FREE( p_mailb );
    return success;
}
/*-------------------------------------------------------------------------------------*\
 * IRQ enable
\*-------------------------------------------------------------------------------------*/
void delic_enable_irq( void )
{
    if ( _ASSERT( DELIC_S_IRQ != GET_STATE(  )))
        return ;
    
    EnterCritical(  );
    SET_STATE( DELIC_S_IRQ );
    delic_write_word( REG_OFFS_MP_MCFG, SETUP_MCFG );     /* enable IREQ pin */ 
    LeaveCritical(  );
}
/*-------------------------------------------------------------------------------------*\
 * IRQ enable
\*-------------------------------------------------------------------------------------*/
void delic_disable_irq( void )
{
    EnterCritical(  );
    SET_STATE( DELIC_S_AUTOPOLL );
    delic_write_word( REG_OFFS_MP_MCFG, SETUP_MCFG & ~(MCFG_IMASK));     /* enable IREQ pin */ 
    LeaveCritical(  );
}
/*-------------------------------------------------------------------------------------*\
 * triggered by interrupt from delic ...
\*-------------------------------------------------------------------------------------*/
unsigned int _cdecl CM_HandleEvents(void)
{
    return delic_is_data_avail( );
}
/*-------------------------------------------------------------------------------------*\
 * triggered by interrupt from delic ...
\*-------------------------------------------------------------------------------------*/
void delic_tasklet_func( unsigned long data )
{
    mailbox_t *p_mailb;

    if ( DELIC_S_IRQ != GET_STATE(  ))
        return ;

    if ( 0 == ( 0x80 & delic_read_byte( REG_OFFS_MP_OBUSY )))
    {
        DBG( ERR, ( HEAD_F "\n****\ninterrupt without data" _LF_, HEAD ));
        return ;
    }
    if ( NULL == ( p_mailb = delic_mbox_read( 0 )))  /* timeout muss hier 0 sein da im tasklet kein sleep möglich ist */ 
    {
        DBG( ERR, ( HEAD_F "\n****\nno indication available" _LF_, HEAD ));
        return;
    }
    delic_ind_hdlr( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * returns addr in rx or tx buffer for specified interface 
\*-------------------------------------------------------------------------------------*/
WORD delic_get_subscr_addr( int dir/*_RX_|_TX_*/, blk_chn_t *p_chn )
{
    WORD base_addr, addr = 0;
    
    if ( _ASSERT( dir == _RX_ || dir == _TX_ ))
        return 0;
    if ( _ASSERT( NULL != p_chn )) 
        return 0;

    switch ( p_chn->p_parent->addr.unit )
    {
        case UNIT_IOM_2000:
            base_addr = dir == _RX_ ? TRANSIU_RECEIVE_DATA_BUFFER : TRANSIU_TRANSMIT_DATA_BUFFER;
            break;
        case UNIT_PCM:
            base_addr = dir == _RX_ ? PCMU_RECEIVE_DATA_BUFFER : PCMU_TRANSMIT_DATA_BUFFER;
            break;
        case UNIT_IOM_2:
            base_addr = dir == _RX_ ? IOMU_RECEIVE_DATA_BUFFER : IOMU_TRANSMIT_DATA_BUFFER;
            NOT_IMPLEMENTED(  );
            return 0;
        default:
            DBG( ERR, ( HEAD_F "invalid unit" _LF_, HEAD ));
            return 0;
    }
    if ( _ASSERT( NO_TIMESLOT != p_chn->addr.timeslots[dir] ))
        return 0;

    addr = base_addr + p_chn->addr.timeslots[dir];

    DBG( TRC_INIT, ( HEAD_F "%s ctrlr: %d, unit: %d, ts: %d [0x%04X]" _LF_, HEAD, 
             dir == _RX_ ? "RX" : "TX", 
             p_chn->p_parent->addr.ctrlr,
             p_chn->addr.unit,
             p_chn->addr.timeslots[dir],
             addr ));

    return addr;         
}
/*-------------------------------------------------------------------------------------*\
 * write blocks of contigious code/data for OAK DSP to delic via mailbox 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_write_dsp_fw( DWORD cmd, hex_file_t *p_dsp_data, WORD n_values )
{
    unsigned i, j;
    mailbox_t *p_mailb; 
    unsigned int addr;
    
    if ( _ASSERT( NULL != p_dsp_data ))
        return FALSE;

    if ( _ASSERT( CMD_WRITE_PROGRAM_MEMORY == cmd || CMD_WRITE_DATA_MEMORY == cmd ))
        return FALSE;

    DBG( INF, ( HEAD_F "(%s) going to write %d words" _LF_, HEAD, 
                dbg_get_str( g_dbg_table_cmds, cmd ),
                n_values ));

    p_mailb = MAILB_ALLOC( cmd );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->data.n = 0;

    i = 0;
    while ( i < n_values )
    {
        addr = p_mailb->data.data[0] = p_dsp_data[i].addr;
        j = 1;/* data index in mailbox, first address, remaining data */ 
        while ( j < N_MB_DT_WORDS )
        {
            if ( i == n_values )
            {
                /* DBG( INF, ( "[FW] end of data"_LF_ ));  */
                break; 
            }
            /* only write contigious chunks of data */ 
            if ( p_dsp_data[i].addr != addr )
            {
                /* DBG( INF, ( "[FW] address discontinouty"_LF_ ));  */
                break;
            }
            p_mailb->data.data[j] = p_dsp_data[i].data;

            /* DBG( INF, ( "[FW] addr: %04x, data: %04x"_LF_,  */
                        /* addr, p_mailb->data.data[j] )); */

            i++ ; j++; addr++;
        }
        p_mailb->cmd &= ~0xf;       /* bit 0-3 contain number of data words */ 
        p_mailb->cmd |=   j - 1;    /* bit 0-3 contain number of data words */ 
        p_mailb->data.n = j;    /* bit 0-3 contain number of data words */ 
        if ( _ASSERT( delic_mbox_write( p_mailb )))
            return FALSE;
    }
    p_mailb = MAILB_ALLOC( CMD_FINISH_BOOT );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = 0;
    p_mailb->data.n = 0;

    if ( _ASSERT( delic_mbox_write( p_mailb )))
        return FALSE;

    DBG( INF, ( HEAD_F "done." _LF_, HEAD ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * number of words to write
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_write_register( WORD reg_addr, WORD reg_val  )
{
    mailbox_t *p_mailb;

    /* DBG( TRC, ( HEAD_F "addr: %#x,  val: %#x"_LF_, HEAD, reg_addr, reg_val )); */

    p_mailb = MAILB_ALLOC( CMD_WRITE_REGISTER );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = 1;
    p_mailb->data.n = 2;
    p_mailb->data.data[0] = reg_addr;
    p_mailb->data.data[1] = reg_val;
    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * writing a block of max. N_MB_DT_WORDS - 1 words to reg
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_write_register_block( WORD reg, unsigned n, WORD *p_data )
{
    unsigned i;
    mailbox_t *p_mailb;

    p_mailb = MAILB_ALLOC( CMD_WRITE_REGISTER );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    if ( _ASSERT( n < N_MB_DT_WORDS && NULL != p_data ))
    {
        MAILB_FREE( p_mailb );
        return FALSE;
    }
    p_mailb->gen_data = n;
    p_mailb->data.n = n + 1;
    p_mailb->data.data[0] = reg;
    for ( i=1; i<=n; i++ )
        p_mailb->data.data[i] = *p_data++;
    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * CMD_READ_REGISTER is written, content is read during indication
 * reg: register address of DSP address space to read 
 * n:   number of words to read starting from reg
 * on_read_register: callback function handling the read register value
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_read_register( WORD reg, unsigned int n, void ( *on_read_register )( mailbox_t *p_mailb ))
{
    mailbox_t *p_mailb;

    if ( _ASSERT( 0 < n && n <= N_MB_DT_WORDS ))
        return FALSE;
    if ( _ASSERT( NULL != on_read_register ))
        return FALSE;

    /* DBG( TRC, ( HEAD_F "reg: %#x, n: %d" _LF_, HEAD, reg, n )); */

    p_mailb = MAILB_ALLOC( CMD_READ_REGISTER );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = n;
    p_mailb->data.n = 1;
    p_mailb->data.data[0] = reg;

    if ( _ASSERT( NULL == g_delic_ctrl.pf_on_read_reg ))
        return FALSE;

    g_delic_ctrl.pf_on_read_reg = on_read_register;
    g_delic_ctrl.on_read_reg_n = n;

    /* DUMP_MAILBOX_CMD( TRC, p_mailb ); */

    if ( _ASSERT( delic_mbox_write( p_mailb )))
    {
        on_read_register( NULL );
        g_delic_ctrl.pf_on_read_reg = NULL;
        return FALSE;
    }
    if ( DELIC_S_INITIAL == g_delic_ctrl.state )
    {
        DBG( WRN, ( HEAD_F" interrupt not activated -> waiting"_LF_, HEAD ));
        if ( NULL == ( p_mailb = delic_mbox_read( 10 )))
        {
            on_read_register( NULL );
            g_delic_ctrl.pf_on_read_reg = NULL;
            return FALSE;
        }
        if ( IND_READ_REGISTER == p_mailb->cmd )
            on_read_register( p_mailb );
        else
            on_read_register( NULL );
        MAILB_FREE( p_mailb );
    }
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * reply: the status is reflected by the VIP
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_iom2000_write_cfg( vchn_ctrl_t *p_vchn, BOOL reply )
{
    mailbox_t *p_mailb;
    
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_IOM_2000_VIP_CHANNEL_CONFIGURATION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
   
    p_mailb->gen_data = 0;  /* don't care */ 
    p_mailb->data.n = 2;
    /* ticcmr and p_mailb->data: WORDS little endian, MTD0 LOW: 31 ..24 HIGH: 23..16, MTD1 LOW ... */ 
    p_mailb->data.data[0] = p_vchn->ticcmr.r[1];
    p_mailb->data.data[1] = p_vchn->ticcmr.r[0];

    if ( reply )
        p_mailb->data.data[1] |= 2;     /* RD bit, only set temporarily, not in control struct */ 
    
    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_iom2000_select_ref_chn( vchn_ctrl_t *p_vchn )
{
    mailbox_t *p_mailb;
    
    if ( _ASSERT( NULL != p_vchn ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_IOM_2000_REFERENCE_CHANNEL_SELECT );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = SAD_BUILD( p_vchn->addr.vip, p_vchn->addr.chn ) & 0x1f ;
    p_mailb->data.n = 0;
    
    DBG( TRC, ( HEAD_F "vch: %d"_LF_, HEAD, p_vchn->addr.chn ));

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * write C/I value to IOM 2000 interface 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_iom2000_write_ci( int vip, int chan, BYTE ci )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "vip: %d, chan: %d, ci: %#x"_LF_, HEAD, vip, chan, ci ));

    p_mailb = MAILB_ALLOC( CMD_IOM2000_WRITE_CI_VALUE );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = 1 << 8;
    p_mailb->data.n = 1;
    p_mailb->data.data[0] = ( EXTRACT_CI( ci )) << 8 | SAD_BUILD( vip, chan );
    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * get timeslot
\*-------------------------------------------------------------------------------------*/
BYTE delic_get_iom2000_ts( int dir/*_RX_|_TX_*/, int port /*VIPNO|IOMNO*/, int chan, int type /* B1|B2|D */ )
{
    WORD type_offs;
    BYTE timeslot;
    
    if ( _ASSERT( dir == _RX_ || dir == _TX_ ))
        return 0;
    if ( _ASSERT( type == TYPE_B1 || type == TYPE_B2 || type == TYPE_D )) 
        return 0;
    if ( _ASSERT( CFG_N_VIPS > port ))
        return 0;

    type_offs = type == TYPE_D ? 2 : 
                type == TYPE_B1 ? 0 : 
                type == TYPE_B2 ? 1 : 0xff;

    timeslot = port * 8 * 4 + chan * 4 + type_offs;

    DBG( TRC_INIT, ( HEAD_F "dir: %s, port: %d, chan: %d, type: %s -> timeslot: %d" _LF_, HEAD, 
                dir == _RX_ ? "RX" : "TX",
                port, chan,
                type == TYPE_D ? "D" : type == TYPE_B1 ? "B1" : "B2",
                timeslot ));

    return timeslot; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int conn_id_alloc( void *p_data )
{
    int i, conn_id = CONN_ID_INVALID;

    /* if ( _ASSERT( NULL != p_data )) */
        /* return CONN_ID_INVALID; */

    for ( i=0; i<N_CONN_ID; i++ )
    {
        EnterCritical(  );
        if ( NULL == g_conn_ids[i]  )
        {
            if ( NULL == p_data )
                g_conn_ids[i] = &g_conn_ids[i];
            else
                g_conn_ids[i] = p_data;
            conn_id = i;
            LeaveCritical( );
            break;
        }
        LeaveCritical( );
    }
    if ( CONN_ID_INVALID == conn_id )
        panic( "DELIC: no connection ids available ...\n" );
    /* DBG( TRC, ( HEAD_F "conn_id %d allocated .." _LF_, HEAD, conn_id )); */
    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int conn_id_free( int conn_id )
{
    if ( _ASSERT( conn_id >= 0 && conn_id < N_CONN_ID ))
        return CONN_ID_INVALID;
    /* DBG( TRC, ( HEAD_F "conn_id %d released .." _LF_, HEAD, conn_id )); */
    g_conn_ids[conn_id] = NULL;
    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
 * unidirectional switching between two timeslots
 * conn_id: unique id for this connection [0..0xff]
 * RETURN: conn_id if success, else -1
\*-------------------------------------------------------------------------------------*/
int delic_cmd_conn( int conn_id, int src_unit, int src_ts, int dst_unit, int dst_ts )
{
    mailbox_t *p_mailb;
    unsigned long iflags;
    BOOL success; 

    DBG( TRC, ( HEAD_F "(%d) %s src_ts=0x%x, %s dst_ts=0x%X" _LF_, HEAD, 
                                    conn_id, 
                                    src_unit == UNIT_IOM_2    ? "IOM_2" :
                                    src_unit == UNIT_IOM_2000 ? "IOM_2000" :
                                    src_unit == UNIT_PCM      ? "PCM" : "unknown",
                                    src_ts, 
                                    dst_unit == UNIT_IOM_2     ? "IOM_2" :
                                    dst_unit == UNIT_IOM_2000  ? "IOM_2000" :
                                    dst_unit == UNIT_PCM ? "PCM" : "unknown",
                                    dst_ts ));

    if ( _ASSERT( conn_id >= 0 && conn_id < N_CONN_ID ))
        return CONN_ID_INVALID;

    p_mailb = MAILB_ALLOC( CMD_CONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return -1;
    
    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 2;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = ( conn_id & 0xff ) | ( src_unit  << 8 ) | ( dst_unit << ( 8 + 4 ));
    p_mailb->data.data[1] = src_ts | ( dst_ts << 8 );

    /* delic bugfix: no switch cmd to any controller if any controller has pending hdlc_message */ 
    blk_hchns_lock( 1 );
    success = delic_mbox_write( p_mailb );
    blk_hchns_lock( 0 );
    if ( ! success )
        return -1;

#if defined(PROCFS_PRINT_CONN_STAT)          /* connection statistics as open connections, connections at all and so on .. */ 
    g_delic_proc_info.conn.n_conn++;
    g_delic_proc_info.conn.n_open_conn++;
    if ( g_delic_proc_info.conn.n_max_simult_conn < g_delic_proc_info.conn.n_open_conn )
        g_delic_proc_info.conn.n_max_simult_conn = g_delic_proc_info.conn.n_open_conn;
#endif
    
    return conn_id;
}

/*-------------------------------------------------------------------------------------*\
 * unidirectional switching between two timeslots
 * conn_id: unique id for this connection [0..0xff]
 * src_chn, dst_chn: BCHANs
 * RETURN: conn_id if success, else -1
\*-------------------------------------------------------------------------------------*/
int delic_conn_bchan( int conn_id, int src_chn, int dst_chn )
{
    unsigned char src_unit, dst_unit;
    unsigned char src_ts, dst_ts;
    blk_chn_t *p_blk_chn;

    if ( _ASSERT( 0xff >= conn_id && 0 <= conn_id ))
        return CONN_ID_INVALID;

    DBG( TRC, ( HEAD_F "conn_id: %d, src: %#x, dst: %#x" _LF_, HEAD, conn_id, src_chn, dst_chn ));

    if ( _ASSERT( NULL != ( p_blk_chn = blk_get_blk_chn_by_chan( src_chn ))))
        return CONN_ID_INVALID;
    src_unit = p_blk_chn->addr.unit;
    src_ts = p_blk_chn->addr.timeslots[_TX_];

    if ( _ASSERT( NULL != ( p_blk_chn = blk_get_blk_chn_by_chan( dst_chn ))))
        return CONN_ID_INVALID;
    dst_unit = p_blk_chn->addr.unit;
    dst_ts = p_blk_chn->addr.timeslots[_RX_];

    return delic_cmd_conn( conn_id, src_unit, src_ts, dst_unit, dst_ts );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int delic_cmd_disconn( int conn_id )
{
    mailbox_t *p_mailb;
    unsigned long iflags;
    BOOL success;

    DBG( TRC, ( HEAD_F "%d"_LF_, HEAD, conn_id ));

    if ( _ASSERT(( conn_id >= 0 && conn_id < N_CONN_ID ) || ( conn_id == CONN_ID_INVALID )))
        return CONN_ID_INVALID;
    if ( conn_id == CONN_ID_INVALID )
        return CONN_ID_INVALID;

    p_mailb = MAILB_ALLOC( CMD_DISCONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return -1;

    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 1;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = conn_id & 0xff;

    /* delic bugfix: no switch cmd to any controller if any controller has pending hdlc_message */ 
    blk_hchns_lock( 1 );
    success = delic_mbox_write( p_mailb );
    blk_hchns_lock( 0 );
    if ( ! success )
        return -1;

#if defined(PROCFS_PRINT_CONN_STAT)          /* connection statistics as open connections, connections at all and so on .. */ 
    g_delic_proc_info.conn.n_open_conn--;
#endif
    return conn_id;
}
#if defined(_USE_ISDN_PASS_THROUGH_)
conn_id_release_func_t g_multi_switch_conn_ids[N_MULTI_SWITCH_CONNS];
/* FIXME: zusammenfassen mit normaler conn_id-Verwaltung */ 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int multi_switch_conn_id_alloc( conn_id_release_func_t cb_release_func )
{
    int i, conn_id = CONN_ID_INVALID;

    if ( NULL == cb_release_func )
        cb_release_func = multi_switch_conn_id_free; 
    for ( i=N_MULTI_SWITCH_CONNS-1; i>=0; i-- )
    {
        EnterCritical(  );
        if ( NULL == g_multi_switch_conn_ids[i]  )
        {
            g_multi_switch_conn_ids[i] = cb_release_func;
            conn_id = i;
            LeaveCritical( );
            break;
        }
        LeaveCritical( );
    }
    if ( CONN_ID_INVALID == conn_id )
        panic( "DELIC: no multi switch connection ids available ...\n" );
    DBG( TRC, ( HEAD_F "conn_id %d allocated .." _LF_, HEAD, conn_id ));
    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int multi_switch_conn_id_free( int conn_id )
{
    if ( _ASSERT( conn_id >= 0 && conn_id < N_MULTI_SWITCH_CONNS ))
        return CONN_ID_INVALID;
    EnterCritical( );
    g_multi_switch_conn_ids[conn_id] = NULL;
    LeaveCritical( );
    DBG( TRC, ( HEAD_F "conn_id %d released .." _LF_, HEAD, conn_id ));
    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
 * multi switching of n bits from src timeslot to dst timeslot
 * conn_id: unique id for this connection [0..0xff]
 * RETURN: conn_id if success, else -1
\*-------------------------------------------------------------------------------------*/
int delic_cmd_multi_switch_conn( int src_unit, int src_ts, int dst_unit, int dst_ts, int src_shift, int src_mask )
{
    mailbox_t *p_mailb;
    int conn_id;

    if ( _ASSERT( src_shift >= 0 && src_shift <= 7 ))
        return CONN_ID_INVALID;
    if ( _ASSERT( src_mask > 0 && src_mask <= 0xff )) /* 8 bit maximum shifting */ 
        return CONN_ID_INVALID;

    conn_id = multi_switch_conn_id_alloc( NULL );
    if ( _ASSERT( CONN_ID_INVALID != conn_id ))
        return CONN_ID_INVALID;

    DBG( TRC, ( HEAD_F "(%d) %s src_ts=0x%x, %s dst_ts=0x%X, shift: %d, mask: %#x" _LF_, HEAD, 
                                    conn_id, 
                                    src_unit == UNIT_IOM_2    ? "IOM_2" :
                                    src_unit == UNIT_IOM_2000 ? "IOM_2000" :
                                    src_unit == UNIT_PCM      ? "PCM" : "unknown",
                                    src_ts, 
                                    dst_unit == UNIT_IOM_2     ? "IOM_2" :
                                    dst_unit == UNIT_IOM_2000  ? "IOM_2000" :
                                    dst_unit == UNIT_PCM ? "PCM" : "unknown",
                                    dst_ts,
                                    src_shift,
                                    (unsigned char)src_mask ));

    p_mailb = MAILB_ALLOC( CMD_MULTI_SWITCH_CONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return -1;
    
    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 3;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = ( conn_id & 0xff ) | ( src_unit  << 8 ) | ( dst_unit << ( 8 + 4 ));
    p_mailb->data.data[1] = src_ts | ( dst_ts << 8 );
    p_mailb->data.data[2] = ((unsigned char) src_mask) | ((unsigned char) src_shift << 8 );

    /* DUMP_MAILBOX_CMD( TRC, p_mailb ); */

    if ( ! delic_mbox_write( p_mailb ))
        return -1;
        
    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int delic_cmd_multi_switch_disconn( int conn_id )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "%d"_LF_, HEAD, conn_id ));

    if ( _ASSERT(( conn_id >= 0 && conn_id < N_CONN_ID ) || ( conn_id == CONN_ID_INVALID )))
        return CONN_ID_INVALID;
    if ( conn_id == CONN_ID_INVALID )
        return CONN_ID_INVALID;

    p_mailb = MAILB_ALLOC( CMD_MULTI_SWITCH_DISCONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return -1;

    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 1;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = conn_id & 0xff;

    ( void ) _ASSERT( TRUE == delic_mbox_write( p_mailb ));
        
    multi_switch_conn_id_free( conn_id );
        
    return conn_id;
}
#endif
#if 0
/*-------------------------------------------------------------------------------------*\
 * attenuated switching between IOM2000 slot and PCM
 * con_id: unique id for this connection [0..0xff]
 * att: attenuation in -dB == 16384 * 10 EXP -att[dB]/10]
 * RETURN: con_id if success, else -1
\*-------------------------------------------------------------------------------------*/
int delic_cmd_att_conn( int con_id, int iom2000_ts, int pcm_ts, WORD att )
{
    mailbox_t *p_mailb;

    if ( _ASSERT( 0xff >= con_id && 0 <= con_id && CFG_N_VIPS * VIP_N_CHNS > iom2000_ts && CFG_N_VIPS * 2 > pcm_ts ))
        return -1;

    p_mailb = MAILB_ALLOC( CMD_CONNECT_WITH_ATTENUATION );
    
    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 3;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = ( con_id & 0xff ) | (( UNIT_IOM_2000 & 0x7 ) << 8 ) | ( UNIT_PCM << ( 8 + 4 ));  /* source is iom 2000, dest always PCM */ 
    p_mailb->data.data[1] = iom2000_ts | pcm_ts << 4;
    p_mailb->data.data[2] = att;

    if ( ! delic_mbox_write( p_mailb ))
        return -1;
        
    return con_id;
}

/*-------------------------------------------------------------------------------------*\
 * disconnect attenuated switching between IOM2000 slot and PCM
 * con_id: unique id for this connection
 * RETURN: con_id if success, else -1
\*-------------------------------------------------------------------------------------*/
int delic_cmd_att_disconn( int con_id )
{
    mailbox_t *p_mailb;

    if ( _ASSERT( 0xff >= con_id && 0 <= con_id ))
        return -1;

    p_mailb = MAILB_ALLOC( CMD_DISCONNECT_WITH_ATTENUATION );
    
    p_mailb->gen_data = 1 << 8;         /* number of entries in high byte */ 
    p_mailb->data.n = 1;                /* 3 regs per entry */ 
    p_mailb->data.data[0] = con_id & 0xff;
        
    if ( ! delic_mbox_write( p_mailb ))
        return -1;

    return con_id;
}
#endif
/*-------------------------------------------------------------------------------------*\
 * hdlc channel
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_hdlc_act_deact( int chn, int act_deact )
{
    mailbox_t *p_mailb;
    if ( _ASSERT( 0 <= chn && chn < N_VCHNS ))
        return FALSE;
    if ( _ASSERT( HDLC_ACTIVATE == act_deact || HDLC_DEACTIVATE == act_deact ))
        return FALSE;

    /* DBG( TRC, ( HEAD_F "(%d) %s" _LF_, HEAD, chn, act_deact == HDLC_ACTIVATE ? "ACT" : "DEACT" ));         */

    p_mailb = MAILB_ALLOC( CMD_HDLC_ACTIVATION_DEACTIVATION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = 1 << 8;
    p_mailb->data.n = 1;
    p_mailb->data.data[0] = chn | ( act_deact << 7 );
    if ( ! delic_mbox_write( p_mailb ))
        return FALSE;
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * reset hdlc channel
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_hdlc_reset( int chn )
{
    mailbox_t *p_mailb;

    if ( _ASSERT( chn < N_VCHNS ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_HDLC_RESET );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    /* DBG( TRC, ( HEAD_F "(%d)" _LF_, HEAD, chn ));         */

    p_mailb->gen_data = 1 << 8;  /* just one channel */ 
    p_mailb->data.data[0] = ( unsigned short ) chn;
    p_mailb->data.n = 1;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * hdlc channel send
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_hdlc_send( int chn, unsigned char *p_buf, unsigned int n, unsigned int cmd )
{
    mailbox_t *p_mailb;
    unsigned i, j;

    if ( _ASSERT( p_buf && n && chn < N_VCHNS ))
        return FALSE;
    if ( _ASSERT( cmd == CMD_HDLC_TRANSMIT || cmd == CMD_HDLC_TRANSMIT_CONTINUOUS ))
        return FALSE;
#if !defined( NDEBUG ) && 0
    char line[0xff];
    dbg_print_hex_buf( line, sizeof( line ) - 1, p_buf, n );
    DBG( TRC, ( HEAD_F "(hchn: %d), %s %s" _LF_, HEAD, chn, 
                cmd == CMD_HDLC_TRANSMIT ? "TRANSMIT" : "TRANSMIT_CONTINUOUS", 
                line ));
#endif

    p_mailb = MAILB_ALLOC( cmd );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = chn & 0x1f;             /* hdlc channel address */ 
    p_mailb->gen_data |= n << 8;                /* number of bytes */ 

    j = 0;
    for ( i=0; i<n; i++ )
    {
        if ( 0 == ( i & 1 ))   /* even */ 
            p_mailb->data.data[j] = *p_buf++;
        else
        {
            p_mailb->data.data[j] |= *p_buf << 8;
            p_buf++;
            j++;
        }
    }
    p_mailb->data.n = n%2 ? n/2+1 : n/2;

    return delic_mbox_write( p_mailb );
}
#if defined( _USE_3PTY_ )
#if !defined ( _USE_DYN_CONF_ )
/*-------------------------------------------------------------------------------------*\
 * referencing chan and subsriber index in ST
\*-------------------------------------------------------------------------------------*/
static inline unsigned int mp_bchan_to_subscr_idx( int chan )
{
    blk_chn_t *p_chn;

    p_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_chn ))
        return IDX_INVALID;
    return p_chn->subscr_idx;
}
#endif
#if defined ( _USE_CONF_ )
/*-------------------------------------------------------------------------------------*\
 *  Conferencing
 *  ============
 *  96 subscr, 32 conf.
 *  in and out attenuation configurable 
 *  input noise level to mute silent subscribers
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * enabling a conference by defining the index of the first subscr or 
 * 0xffff for releasing the conference
\*-------------------------------------------------------------------------------------*/
static BOOL delic_cmd_conf_setup( unsigned int conf_idx, unsigned short first_subscr_idx )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F HEAD_3PTY_F "%s" _LF_, HEAD, HEAD_3PTY( conf_idx ),
                first_subscr_idx == ( unsigned short ) IDX_INVALID ? "OFF" : "to first subscr" ));

    if ( _ASSERT( conf_idx < N_CONF ))
        return FALSE;
    if ( _ASSERT( first_subscr_idx < N_CONF_SUBSCR || first_subscr_idx == MP_OFF_IDX ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_CONF_SETUP );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data =  1 << 8;                /* entries, always one */ 
    p_mailb->data.data[0] = conf_idx;
    p_mailb->data.data[1] = first_subscr_idx;
    p_mailb->data.n = 2;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * fill one entry in subscriber table
 * subscr_idx: index in table 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_conf_subscr_connect( unsigned int subscr_idx, conf_subscr_params_t *p_subscr_params )
{
    mailbox_t *p_mailb;

    if ( _ASSERT( NULL != p_subscr_params ))
        return FALSE;

    DBG( TRC, ( HEAD_F "subscr_idx: %u, in: %#x/%d/%d, out: %#x/%d" _LF_, 
                HEAD, 
                subscr_idx, 
                p_subscr_params->in_addr, p_subscr_params->noise_level, p_subscr_params->in_att,
                p_subscr_params->out_addr, p_subscr_params->out_att ));

    if ( _ASSERT( subscr_idx < N_CONF_SUBSCR ))
        return FALSE;
    p_mailb = MAILB_ALLOC( CMD_CONF_SUBSCRIBER_CONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = subscr_idx;             /* BID */ 
    p_mailb->gen_data |= 1 << 8;                /* entries */ 

    p_mailb->data.data[0] = p_subscr_params->in_addr;
    p_mailb->data.data[1] = p_subscr_params->noise_level;
    p_mailb->data.data[2] = p_subscr_params->in_att;
    p_mailb->data.data[3] = p_subscr_params->out_addr;
    p_mailb->data.data[4] = p_subscr_params->out_att;

    p_mailb->data.n = 5;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * changing max. 8 entries in subscriber table, e.g. set new pointer value or delete 
\*-------------------------------------------------------------------------------------*/
static BOOL delic_cmd_conf_id_change( unsigned int n, conf_id_change_t *p_id_change )
{
    unsigned i;
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "n: %u" _LF_, HEAD, n ));

    if ( 0 == n )
        return TRUE;
    if ( _ASSERT( NULL != p_id_change ))
        return FALSE;
    if ( _ASSERT( n < 8 ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_CONF_ID_CHANGE );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = n << 8;                /* entries */ 

    p_mailb->data.n = 0;
    for ( i=0; i<n; i++ )
    {
        p_mailb->data.data[2*i] = p_id_change[i].changed_idx;      /* subscr_idx to change */ 
        p_mailb->data.data[2*i+1] = p_id_change[i].linked_to;    /* subscr_idx to point to */ 
        DBG( TRC, ( HEAD_F "changing %u -> %u" _LF_, HEAD, p_id_change[i].changed_idx, p_id_change[i].linked_to ));
        p_mailb->data.n += 2;
    }
    return delic_mbox_write( p_mailb );
}
#if 0
/*-------------------------------------------------------------------------------------*\
 * A/U-law and inversion of every second subscr
\*-------------------------------------------------------------------------------------*/
static BOOL delic_cmd_conf_setting( int law, int inv )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "%s %s" _LF_, HEAD, law == 0 ? "A-law" : "u-law", inv == 1 ? "inv" : "no inv" ));
    
    p_mailb = MAILB_ALLOC( CMD_CONF_SETTING );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = ( unsigned short ) law | (( unsigned short ) inv ) << 8;                /* entries */ 
    p_mailb->data.n = 0;
    return delic_mbox_write( p_mailb );
}
#endif
/*-------------------------------------------------------------------------------------*\
 * A/U-law and inversion of every second subscr
\*-------------------------------------------------------------------------------------*/
void delic_conf_handle_overflow( int conf_idx )
{
    DBG( TRC, ( HEAD_F "%d" _LF_, HEAD, conf_idx ));
    return ;
}
#else /* use multipoint switching */ 
/*-------------------------------------------------------------------------------------*\
 * Multipoint switching: conferencing 
 * ==================================
 * - not restriceted to 3 PTYs
 * DELIC: 
 *  -subscriber table (ST) with max. 62 entries: array of subscr. with link to next or 0xFFFF
 *      (only the first is written to MT)
 *      * idx in ST is setup in blk_init(  ) in blk_chn_t
 *      * ST is build during init and never changed
 *  -mp switching table (MT) (with max. 42 entries: contains idx of first subscr. (from ST) 
 *      index in this table is equal to slot value from Set_Timeslot(  )
 *      
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * enabling an MP switch connection by defining the index of the first subscr or 
 * 0xffff for releasing the conference
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_mp_setup( unsigned int conf_idx, unsigned short first_subscr_idx )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F HEAD_3PTY_F "first subscr: %u" _LF_, HEAD, HEAD_3PTY( conf_idx ), first_subscr_idx ));

    if ( _ASSERT( conf_idx < N_MP_SWITCHES ))
        return FALSE;
    if ( _ASSERT( first_subscr_idx < N_MP_SUBSCR || first_subscr_idx == MP_OFF_IDX ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_MULTIPOINT_SETUP );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data =  1 << 8;                /* entries */ 
    p_mailb->data.data[0] = conf_idx;
    p_mailb->data.data[1] = first_subscr_idx;
    p_mailb->data.n = 2;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * fill one entry in subscriber table, setup once during boot
 * subscr_idx: index in table 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_mp_subscr_connect( unsigned int subscr_idx, unsigned short in_addr, unsigned short out_addr )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "subscr_idx: %u, in_addr: %#x, out_addr: %#x" _LF_, HEAD, subscr_idx, in_addr, out_addr ));

    if ( _ASSERT( subscr_idx < N_MP_SUBSCR ))
        return FALSE;
    p_mailb = MAILB_ALLOC( CMD_MULTIPOINT_SUBSCRIBER_CONNECT );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = subscr_idx;             /* BID */ 
    p_mailb->gen_data |= 1 << 8;                /* entries */ 

    p_mailb->data.data[0] = in_addr;
    p_mailb->data.data[1] = out_addr;
    p_mailb->data.n = 2;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * changing max. 8 entries in subscriber table, e.g. set new pointer value or delete 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_mp_id_change( unsigned int n, unsigned short p_id_change_array[][2] )
{
    unsigned i;
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "n: %u" _LF_, HEAD, n ));
    
    if ( _ASSERT( NULL != p_id_change_array ))
        return FALSE;
    if ( _ASSERT( n < 8 ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_MULTIPOINT_ID_CHANGE );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = n << 8;                /* entries */ 

    p_mailb->data.n = 0;
    for ( i=0; i<n; i++ )
    {
        p_mailb->data.data[2*i] = p_id_change_array[i][0];
        p_mailb->data.data[2*i+1] = p_id_change_array[i][1]; 
        p_mailb->data.n += 2;
    }
    return delic_mbox_write( p_mailb );
}
#endif  
#if defined( _USE_DELIC_MOH_ )
/*-------------------------------------------------------------------------------------*\
 * switch on/off music on hold for out_ts_addr 
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_moh( int onoff, unsigned short out_addr, unsigned short att, unsigned short speed )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "" _LF_, HEAD ));
    
    p_mailb = MAILB_ALLOC( CMD_PB_MUSIC_ON_HOLD );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = ( onoff ?  4 : 2 ) << 8;                /* entries */ 
    p_mailb->data.n = onoff ? 4 : 2;
    p_mailb->data.data[0] = onoff ? 1 : 0;
    p_mailb->data.data[1] = out_addr;
    if ( onoff )
    {
        p_mailb->data.data[2] = att; 
        p_mailb->data.data[3] = speed; 
    }
    DUMP_MAILBOX_CMD( TRC, p_mailb );
    return delic_mbox_write( p_mailb );
}
#endif /* defined(_USE_DELIC_MOH_) */ 

#if defined( _USE_DYN_CONF_  )
/* 
 * subscriber table (ST) is setup dynamically for every conference
 * 
 * g_st_mirror[N_CONF_SUBSCR] - contains an mirror of the current ST
 * g_ct_mirror[N_CONF]        - contains an mirror of the current CT
 * 
 */ 
subscr_table_t g_st_mirror[N_CONF_SUBSCR];
conf_table_t g_ct_mirror[N_CONF];

/*-------------------------------------------------------------------------------------*\
 * allocate idx, set to chan and returns index in ct_mirror or IDX_INVALID
\*-------------------------------------------------------------------------------------*/
static inline int st_alloc_idx( int chan )
{
    int i = 0; 
    while ( i< N_CONF_SUBSCR )
    {
        EnterCritical(  );
        if ( g_st_mirror[i].chan == NO_CHAN )
        {
            g_st_mirror[i].chan = chan;
            LeaveCritical(  );
            return i;
        }
        LeaveCritical(  );
        i++;
    }
    DBG( ERR, ( HEAD_F "failed, no resources available"_LF_, HEAD ));
    return IDX_INVALID;
}
/*-------------------------------------------------------------------------------------*\
 * returns free index in ct_mirror or IDX_INVALID
\*-------------------------------------------------------------------------------------*/
static inline int ct_alloc_idx( int first_st_idx )
{
    int i = 0; 
    while ( i < N_CONF )
    {
        EnterCritical(  );
        if ( g_ct_mirror[i].first_st_idx == IDX_INVALID )
        {
            g_ct_mirror[i].first_st_idx = first_st_idx;
            LeaveCritical(  );
            return i;
        }
        LeaveCritical(  );
        i++;
    }
    DBG( ERR, ( HEAD_F "failed, no resources available"_LF_, HEAD ));
    return IDX_INVALID;
}
/*-------------------------------------------------------------------------------------*\
 * initialization of conf. data 
\*-------------------------------------------------------------------------------------*/
BOOL delic_conf_init( void )
{
    unsigned int i;
    
    DBG( INF, ( HEAD_F "number of conf.: %d, max. number of subscr.: %d"_LF_, HEAD, N_CONF, N_CONF_SUBSCR ));
    
    for ( i=0; i<N_CONF; i++ )
    {
        g_ct_mirror[i].first_st_idx = IDX_INVALID;
    }
    for ( i=0; i<N_CONF_SUBSCR; i++ )
    {
        g_st_mirror[i].chan = NO_CHAN;
        g_st_mirror[i].next_st_idx = IDX_INVALID;
    }
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * ct_mirror and st_mirror are released
 * NO release of real resources
\*-------------------------------------------------------------------------------------*/
void conf_mirror_release( int ct_idx, int n, int *p_st_idx )
{
    int i;
    
    if ( _ASSERT(( ct_idx == IDX_INVALID ) || ( ct_idx > 0 && ct_idx < N_CONF )))
        return ;
    if ( _ASSERT( NULL != p_st_idx ))
        return ;
    if ( _ASSERT( n > 0 && n <= N_MAX_SUBSCR_PER_CONF ))
        return ;
    EnterCritical(  );
    for ( i=0; i<n; i++ )
    {
        if ( IDX_INVALID != p_st_idx[i] )
        {
            if ( _ASSERT( p_st_idx[i] > 0 && p_st_idx[i] < N_CONF_SUBSCR ))
            {
                LeaveCritical(  );
                return ;
            }
            g_st_mirror[p_st_idx[i]].chan = NO_CHAN;
            g_st_mirror[p_st_idx[i]].next_st_idx = IDX_INVALID;
        }
    }
    if ( IDX_INVALID != ct_idx )
        g_ct_mirror[ct_idx].first_st_idx = IDX_INVALID;
    LeaveCritical(  );
}
/*-------------------------------------------------------------------------------------*\
 * setup one conf. 
 * n:           number of conf. parties
 * p_chans:    array of conf. parties
 * returns idx of conf
\*-------------------------------------------------------------------------------------*/
int delic_conf_activate( int n, BCHAN *p_chans )
{
    int i, j, st_idx[n], ct_idx;
    blk_chn_t *p_chn;
    conf_subscr_params_t conf_subscr_params;
    conf_id_change_t conf_id_change[n];

    if ( _ASSERT( NULL != p_chans ))
        return IDX_INVALID;
    if ( _ASSERT( n > 0 && n <= N_MAX_SUBSCR_PER_CONF ))
        return IDX_INVALID;

    DBG( INF, ( HEAD_F "%d: %#x %#x %#x %s"_LF_, HEAD, n, 
                n > 0 ? p_chans[0] : NO_CHAN, 
                n > 1 ? p_chans[1] : NO_CHAN, 
                n > 2 ? p_chans[2] : NO_CHAN,
                n > 3 ? "..." : "" ));

    /* allocate an entry in mirrors of ST and CT */ 
    ct_idx = IDX_INVALID;
    for ( i=0; i<n; i++ )
    {
        st_idx[i] = st_alloc_idx( p_chans[i] );
        if ( 0 == i )
        {   
            if ( IDX_INVALID == st_idx[i] )
                return IDX_INVALID;
            ct_idx = ct_alloc_idx( st_idx[i] );
            if ( IDX_INVALID == ct_idx )
            {
                conf_mirror_release( ct_idx, i+1, st_idx );
                return IDX_INVALID;
            }
        }
        else if ( IDX_INVALID == st_idx[i] )
        {
            conf_mirror_release( ct_idx, i+1, st_idx );
            return IDX_INVALID;
        }
    }
    g_ct_mirror[ct_idx].first_st_idx = st_idx[0];
    for ( i=0; i<n; i++ )
    {
        g_st_mirror[st_idx[i]].next_st_idx = (i+1) == n ? IDX_INVALID : st_idx[i+1];
    }
    /* resources are allocated -> link conf. participants */ 
    DUMP_CONF( __func__, TRC, ct_idx );
    /* now write to real ST */ 
    conf_subscr_params.noise_level  = 0;
    conf_subscr_params.in_att = ATT_3_dB;      
    conf_subscr_params.out_att = ATT_3_dB;
    j = 0;
    for ( i=0; i<n; i++ )
    {
        p_chn = blk_get_blk_chn_by_chan( g_st_mirror[st_idx[i]].chan );
        if ( _ASSERT( NULL != p_chn ))
            return IDX_INVALID;
        conf_subscr_params.in_addr = delic_get_subscr_addr( _RX_, p_chn );
        conf_subscr_params.out_addr = delic_get_subscr_addr( _TX_, p_chn );
        if ( _ASSERT( TRUE == delic_cmd_conf_subscr_connect( st_idx[i], &conf_subscr_params )))
            return IDX_INVALID;
        conf_id_change[j].changed_idx = st_idx[i];
        conf_id_change[j].linked_to = g_st_mirror[st_idx[i]].next_st_idx;
        j++;
        if ( j == 8 )  /* max. 8 entries can be written at once */ 
        {
            if ( _ASSERT( TRUE == delic_cmd_conf_id_change( 8, conf_id_change )))
                return IDX_INVALID;
            j = 0;
        }
    }
    /* write remaining, 0 is allowed */ 
    if ( _ASSERT( TRUE == delic_cmd_conf_id_change( j, conf_id_change )))
            return IDX_INVALID;
    /* index of first subsrc to CT */ 
    if ( _ASSERT( TRUE == delic_cmd_conf_setup( ct_idx, st_idx[0] )))
            return IDX_INVALID;
    
#if defined(PROCFS_PRINT_CONN_STAT)
    g_delic_proc_info.conn.n_3pty_conn++;
    g_delic_proc_info.conn.n_open_3pty_conn++;
    if ( g_delic_proc_info.conn.n_max_simult_3pty_conn < g_delic_proc_info.conn.n_open_3pty_conn )
        g_delic_proc_info.conn.n_max_simult_3pty_conn = g_delic_proc_info.conn.n_open_3pty_conn;
#endif
    
    return ct_idx;
}
/*-------------------------------------------------------------------------------------*\
 * releasing conference
 * ct_idx: index of conference in CT
\*-------------------------------------------------------------------------------------*/
void delic_conf_release( int ct_idx )
{
    int i, n, st_idx[N_MAX_SUBSCR_PER_CONF];
    conf_id_change_t conf_id_change;
    
    if ( _ASSERT( ct_idx >= 0 && ct_idx < N_CONF ))
        return ;

    DUMP_CONF( __func__, TRC, ct_idx );

    n = 0;    
    st_idx[n] = g_ct_mirror[ct_idx].first_st_idx;
    while ( st_idx[n] != IDX_INVALID )
    {
        n++;
        if ( _ASSERT( n <= N_MAX_SUBSCR_PER_CONF ))
            return ;
        st_idx[n] = g_st_mirror[st_idx[n-1]].next_st_idx;
    }
    EnterCritical(  );
    /* disable the conference */ 
    if ( _ASSERT( TRUE == delic_cmd_conf_setup( ct_idx, IDX_INVALID )))
    {
        LeaveCritical(  );
        return ;
    }
#if defined(PROCFS_PRINT_CONN_STAT)
    g_delic_proc_info.conn.n_open_3pty_conn--;
#endif
    g_ct_mirror[ct_idx].first_st_idx = IDX_INVALID;
    /* unlink in ST */
    for ( i=0; i<n; i++ )
    { 
        conf_id_change.changed_idx = st_idx[i];
        conf_id_change.linked_to = IDX_INVALID;
        if ( _ASSERT( TRUE == delic_cmd_conf_id_change( 1, &conf_id_change )))
        {
            LeaveCritical(  );
            return ;
        }
        /* invalidate in g_st_mirror */ 
        g_st_mirror[st_idx[i]].chan = NO_CHAN;
    }
    LeaveCritical(  );

    return ;
}
#else /* defined( _USE_DYN_CONF_  ) */ 

/*-------------------------------------------------------------------------------------*\
 * setup the subscriber table (ST), every BCHAN is one entry
 * idx in ST == BCHAN
 * for every bchan an entry is setup
\*-------------------------------------------------------------------------------------*/
BOOL delic_conf_init( void )
{
    unsigned int i, n_entries = 0;
    unsigned short in_addr, out_addr;
    blk_ctrlr_t *p_blk_ctrlr;
    blk_chn_t *p_chn;
#if defined( _USE_CONF_ )
    conf_subscr_params_t conf_subscr_params;
#endif 
    
    DBG( INF, ( HEAD_F _LF_, HEAD ));

    if _ASSERT( N_BLK_CTRLR * 2 <= N_CONF_SUBSCR )
        return FALSE;
    
    for ( i=0; i<N_BLK_CTRLR; i++ )
    {
        p_blk_ctrlr = blk_get_ctrlr( i );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return FALSE;
        p_chn = &p_blk_ctrlr->chns[TYPE_B1];
        if ( NO_CHAN == p_chn->chan )
            continue; 
        if ( _ASSERT( IDX_INVALID != p_chn->subscr_idx ))
            continue; 

        in_addr = delic_get_subscr_addr( _RX_, p_chn );
        out_addr = delic_get_subscr_addr( _TX_, p_chn );

#if defined( _USE_CONF_ )
        conf_subscr_params.in_addr = in_addr;
        conf_subscr_params.noise_level  = 0;
        conf_subscr_params.in_att = 0x4000;      /* 0dB, attenuation: = 16384 * 10 exp( - att(dB)/10 ) */ 
        conf_subscr_params.out_addr = out_addr;
        conf_subscr_params.out_att = 0x4000;
        if ( FALSE == delic_cmd_conf_subscr_connect( p_chn->subscr_idx, &conf_subscr_params ))
            return FALSE;
#else
        if ( FALSE == delic_cmd_mp_subscr_connect( p_chn->subscr_idx, in_addr, out_addr ))
            return FALSE;
#endif
        n_entries++;

        if ( p_chn->addr.unit == UNIT_IOM_2000 )  /* 2 B-channels */ 
        {
            p_chn = &p_blk_ctrlr->chns[TYPE_B2];
            if ( NO_CHAN == p_chn->chan )
                continue; 
            if ( _ASSERT( IDX_INVALID != p_chn->subscr_idx ))
                continue; 

            in_addr = delic_get_subscr_addr( _RX_, p_chn );
            out_addr = delic_get_subscr_addr( _TX_, p_chn );

#if defined( _USE_CONF_ )
        conf_subscr_params.in_addr = in_addr;
        conf_subscr_params.noise_level  = 0;
        conf_subscr_params.in_att = 0x4000;      /* 0dB, attenuation: = 16384 * 10 exp( - att(dB)/10 ) */ 
        conf_subscr_params.out_addr = out_addr;
        conf_subscr_params.out_att = 0x4000;
        if ( FALSE == delic_cmd_conf_subscr_connect( p_chn->subscr_idx, &conf_subscr_params ))
            return FALSE;
#else
            if ( FALSE == delic_cmd_mp_subscr_connect( p_chn->subscr_idx, in_addr, out_addr ))  /* write to internal ST */ 
                return FALSE;
#endif
            n_entries++;
        }
    }
    DBG( INF, ( HEAD_F "done, wrote %d entries to subscriber table" _LF_, HEAD, n_entries ));
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * 3pty conference switching on
 * not limited to 3 ptys
 * pty0, pty1, pty2: BCHANs
\*-------------------------------------------------------------------------------------*/
BOOL delic_conf_switch( int slot, unsigned int n, int *ptys, int onoff )
{
    unsigned i;
    unsigned int conf_idx;
#if defined( _USE_CONF_ )
    conf_id_change_t conf_id_change[n];
#else
    unsigned short id_change_array[n][2]; /* 0: subscr_idx in ST, 1: subscr_idx of linked subscr, see CMD_MULTIPOINT_ID_CHANGE */ 
#endif

    if ( _ASSERT( onoff == _ON_ || onoff == _OFF_ ))
        return FALSE;
    if ( _ASSERT( n <= N_CONF_SUBSCR && n > 0 ))
        return FALSE;
    if ( _ASSERT( slot >= 0 && slot < N_MP_SWITCHES ))
        return FALSE;

    conf_idx = SLOT_TO_CONF_IDX( slot );

    DBG( INF, ( HEAD_F HEAD_3PTY_F "ptys: %s %#x %#x %#x" _LF_, 
                HEAD, HEAD_3PTY( conf_idx ), 
                onoff == _ON_ ? "ON" : "OFF",
                n == 3 ? ptys[0] : -1,
                n == 3 ? ptys[1] : -1,
                n == 3 ? ptys[2] : -1 ));

#if defined( _USE_CONF_ )
    /* init array for id change cmd */
    for ( i=0; i<n; i++ )
    {
        if ( _ASSERT( NO_CHAN != ptys[i] ))
            return FALSE;
        conf_id_change[i].changed_idx = CHAN_TO_SUBSCR_IDX( ptys[i] );
        if ( _ASSERT( IDX_INVALID != conf_id_change[i].changed_idx ))
            return FALSE;
        conf_id_change[i].linked_to = MP_OFF_IDX;                          /* set link to NULL */ 
    }
    
    if ( onoff == _ON_ )
    { /* link entries in subscr. table for the mp switch */ 
        for ( i=0; i<n-1; i++ )
            conf_id_change[i].linked_to = conf_id_change[i+1].changed_idx;
        /* the single linked list of subscr. is setup */ 
        if ( _ASSERT( TRUE == delic_cmd_conf_id_change( n, &conf_id_change[0] )))
            return FALSE;
        if ( _ASSERT( TRUE == delic_cmd_conf_setup( conf_idx, conf_id_change[0].changed_idx )))
            return FALSE;
    }
    else
    {   /* link first subscriber of conf. to NULL */ 
        if ( _ASSERT( TRUE == delic_cmd_conf_setup( conf_idx, MP_OFF_IDX )))
            return FALSE;
        /* unlink all subscribers  */ 
        if ( _ASSERT( TRUE == delic_cmd_conf_id_change( n, &conf_id_change[0] )))
            return FALSE;
    }
#else
    /* init array for id change cmd */
    for ( i=0; i<n; i++ )
    {
        if ( _ASSERT( NO_CHAN != ptys[i] ))
            return FALSE;
        id_change_array[i][0] = CHAN_TO_SUBSCR_IDX( ptys[i] );
        if ( _ASSERT( IDX_INVALID  != id_change_array[i][0] ))
            return FALSE;
        id_change_array[i][1] = MP_OFF_IDX;                          /* set link to NULL */ 
    }
    
    if ( onoff == _ON_ )
    { /* link entries in subscr. table for the mp switch */ 
        for ( i=0; i<n-1; i++ )
            id_change_array[i][1] = id_change_array[i+1][0];
        /* the single linked list of subscr. is setup */ 
        if ( _ASSERT( TRUE == delic_cmd_mp_id_change( n, id_change_array )))
            return FALSE;
        if ( _ASSERT( TRUE == delic_cmd_mp_setup( conf_idx, id_change_array[0][0] )))
            return FALSE;
    }
    else
    { /* the first entry of the list is put to the switching table */ 
        if ( _ASSERT( TRUE == delic_cmd_mp_setup( conf_idx, MP_OFF_IDX )))
            return FALSE;
        if ( _ASSERT( TRUE == delic_cmd_mp_id_change( n, id_change_array )))
            return FALSE;
    }
#endif
    return TRUE;
}
#endif
#endif /* defined( _USE_3PTY_ ) */ 

#if ( N_TONE_GENERATION_CHNS > 0 )

delic_tone_params_t g_tone_chns[N_TONE_CHNS] = 
{
    {{ .word = 1U }, .freq = FRQ_425_HZ, .out_addr = 0xffff, .pulse_length = 0xffff, .pause = 0, .att = ATT_0_dB },  /* permanent signal .. */ 
    {{ .word = 1U }, .freq = FRQ_400_HZ, .out_addr = 0xffff, .pulse_length = 0xffff, .pause = 0, .att = ATT_0_dB },  /* permanent signal .. */ 
};
/*-------------------------------------------------------------------------------------*\
 * tone generation cmd
 * size: number of shorts from p_parent written to the register
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_tone_gen( unsigned short tchn, delic_tone_params_t *p_params, unsigned short size )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "chn: %u, size: %u" _LF_, HEAD, tchn, size ));
    
    if ( _ASSERT( NULL != p_params ))
        return FALSE;
    if ( _ASSERT( size <= 6 && size > 0 ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_PB_TONE_GENERATION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = tchn | size << 8;
    p_mailb->data.data[0] = p_params->activation.word;

    if ( size == 6 )
    {
        p_mailb->data.data[1] = p_params->freq;
        p_mailb->data.data[2] = p_params->out_addr;
        p_mailb->data.data[3] = p_params->pulse_length;
        p_mailb->data.data[4] = p_params->pause;
        p_mailb->data.data[5] = p_params->att;
    }
    else if ( size != 1 )
    {
        _ASSERT( 0 );
        MAILB_FREE( p_mailb );
        return 0;
    }

    p_mailb->data.n = size;

    return delic_mbox_write( p_mailb );
}
#endif 

#if ( N_TONE_DETECTION_CHNS > 0 )
/*-------------------------------------------------------------------------------------*\
 * tone detection cmd
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_tone_detect_start( unsigned short chn, delic_tone_detect_params_t *p_params )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "chn: %u" _LF_, HEAD, chn ));
    
    if ( _ASSERT( NULL != p_params ))
        return FALSE;
    if ( _ASSERT( chn < N_TONE_DETECTION_CHNS ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_PB_START_TONE_DETECTION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = chn & 0xff;
    p_mailb->gen_data |= 8 << 8;
    p_mailb->data.n = 8;

    p_mailb->data.data[0] = p_params->cf;
    p_mailb->data.data[1] = p_params->bw;
    p_mailb->data.data[2] = p_params->lim;
    p_mailb->data.data[3] = p_params->level;
    p_mailb->data.data[4] = p_params->delta;
    p_mailb->data.data[5] = p_params->rtim << 8;
    p_mailb->data.data[5] |= p_params->rbrk;
    p_mailb->data.data[6] = p_params->etim << 8;
    p_mailb->data.data[6] |= p_params->ebrk;
    p_mailb->data.data[7] = p_params->in_addr;

    DUMP_MAILBOX_CMD( TRC, p_mailb );

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
 * tone detection reset
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_tone_detect_reset( unsigned short chn )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "chn: %u" _LF_, HEAD, chn ));
    
    if ( _ASSERT( chn < N_TONE_DETECTION_CHNS ))
        return FALSE;

    p_mailb = MAILB_ALLOC( CMD_PB_RESET_TONE_DETECTION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    p_mailb->gen_data = chn;  /* low part contains channel */ 
    p_mailb->data.n = 0;

    return delic_mbox_write( p_mailb );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int tone_ind_hdlr( mailbox_t *p_mailb )
{
    unsigned short chn;

    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    chn = p_mailb->gen_data & 0xff;
    if ( _ASSERT( chn < N_TONE_DETECTION_CHNS ))
        return FALSE;

    DBG( TRC, ( HEAD_F" %s, chn: %d" _LF_, HEAD, dbg_get_str( g_dbg_table_inds, p_mailb->cmd ), chn ));

    switch ( p_mailb->cmd )
    {   
        case IND_PB_TONE_DETECT:
            tone_detect_ind_hdlr(( int ) chn );
            return TRUE;
        default:
            _ASSERT( 0 );
            return FALSE;
    }
    return FALSE;   
}
#endif 

#if !defined( NDEBUG )
static inline int check_out_addr( unsigned short out_addr )
{
    if (( out_addr >= 0xA080 && out_addr <= 0xA0FF ) ||
        ( out_addr >= 0x8040 && out_addr <= 0x807F ) ||
        ( out_addr >= 0x6080 && out_addr <= 0x60FF ) ||
        ( out_addr == 0xffff ))
        return TRUE;
    else
        return FALSE;
}
static inline int check_in_addr( unsigned short addr )
{
    if (( addr >= 0xA000 && addr <= 0xA07F ) ||  /* PCM */ 
        ( addr >= 0x8000 && addr <= 0x803F ) ||  /* IOM-2 */ 
        ( addr >= 0x6000 && addr <= 0x607F ) ||  /* IOM-2000 */ 
        ( addr == 0xffff ))
        return TRUE;
    else
        return FALSE;
}
#endif

#if ( N_DTMF_DETECTION_CHNS > 0 )

static dtmf_detect_chn_t g_dtmf_detect_chns[N_DTMF_DETECT_CHNS];

const static dtmf_symbol_t g_dtmf_ref[] = 
{
	{{ 0x11, 0x11 }, '1', { 0x164D, 0x26B0 }},       /* 697 Hz    0x164D */
	{{ 0x12, 0x12 }, '2', { 0x164D, 0x2AC0 }},       /* 770 Hz    0x18A3 */
	{{ 0x13, 0x13 }, '3', { 0x164D, 0x2F43 }},       /* 852 Hz    0x1B43 */
	{{ 0x1D, 0x1C }, 'A', { 0x164D, 0x3441 }},       /* 941 Hz    0x1E1C */
	{{ 0x14, 0x14 }, '4', { 0x18A3, 0x26B0 }},       /* 1209 Hz    0x26B0 */
	{{ 0x15, 0x15 }, '5', { 0x18A3, 0x2AC0 }},       /* 1336 Hz   0x2AC0 */
	{{ 0x16, 0x16 }, '6', { 0x18A3, 0x2F43 }},       /* 1477 Hz   0x2F43 */
	{{ 0x1E, 0x1D }, 'B', { 0x18A3, 0x3441 }},       /* 1633 Hz   0x3441 */
    {{ 0x17, 0x17 }, '7', { 0x1B43, 0x26B0 }},       
    {{ 0x18, 0x18 }, '8', { 0x1B43, 0x2AC0 }},
    {{ 0x19, 0x19 }, '9', { 0x1B43, 0x2F43 }},
    {{ 0x1F, 0x1E }, 'C', { 0x1B43, 0x3441 }},
    {{ 0x1B, 0x1A }, '*', { 0x1E1C, 0x26B0 }},
    {{ 0x1A, 0x10 }, '0', { 0x1E1C, 0x2AC0 }},
    {{ 0x1C, 0x1B }, '#', { 0x1E1C, 0x2F43 }},
    {{ 0x10, 0x1F }, 'D', { 0x1E1C, 0x3441 }},
       
    {{ 0, 0 }, NO_SYMBOL, { 0, 0 }},
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline char get_symbol( int table_no, int value )
{
    int i = 0;

    if ( _ASSERT( table_no == 0 || table_no == 1 ))
        return NO_SYMBOL;

    while ( g_dtmf_ref[i].symbol != NO_SYMBOL )
    { 
        if ( g_dtmf_ref[i].value[table_no] == value )
            return g_dtmf_ref[i].symbol;
        i++;
    }
    return NO_SYMBOL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline unsigned short *get_freqs( char symbol )
{
    int i = 0;

    while ( g_dtmf_ref[i].symbol != NO_SYMBOL )
    { 
        if ( g_dtmf_ref[i].symbol == symbol )
            return g_dtmf_ref[i].freqs;
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_detect_init( void )
{
    int i;

    DBG( INF, ( HEAD_F "number of usable detect channel: %d" _LF_, HEAD, N_DTMF_DETECT_CHNS ));

    for ( i=0; i<N_DTMF_DETECT_CHNS; i++ )
    {
        g_dtmf_detect_chns[i].detected_symbol = NO_SYMBOL;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int dtmf_ind_hdlr( mailbox_t *p_mailb )
{
    int success = TRUE; 
    unsigned short chn;

    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;

    chn = p_mailb->gen_data & 0xff;
    if ( _ASSERT( 4 > chn ))
        return FALSE;

    DBG( INF, ( HEAD_F "" _LF_, HEAD ));

    switch ( p_mailb->cmd )
    {
        case IND_PB_DTMF_TONE_START_DETECT:
            g_dtmf_detect_chns[chn].detected_symbol = 
                get_symbol( g_dtmf_detect_chns[chn].params.activation.tbl, ( p_mailb->gen_data >> 8 ) & 0xff );
            if ( NO_SYMBOL == g_dtmf_detect_chns[chn].detected_symbol )
            {
                DBG( WRN, ( HEAD_F "WARNING: invalid symbol value: %#x" _LF_, HEAD, 
                            ( p_mailb->gen_data >> 8 ) & 0xff ));
                return FALSE;
            }
            break;
        case IND_PB_DTMF_TONE_END_DETECT:  
            DBG( WRN, ( HEAD_F "DTMF (%d): %c detected" _LF_, HEAD, chn, g_dtmf_detect_chns[chn].detected_symbol ));
            break;
        default:
            DBG( WRN, ( HEAD_F "WARNING: indication (%#x) not handled" _LF_, HEAD, ( unsigned char ) p_mailb->cmd ));
            success = FALSE;
            break;
    }
    return success;
}
#endif 

#if ( N_DTMF_GENERATION_CHNS > 0 )
/*-------------------------------------------------------------------------------------*\
 * dtmf generation cmd
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_dtmf_gen( unsigned short chn, delic_dtmf_params_t *p_params, unsigned short size )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "chn: %u, size: %u" _LF_, HEAD, chn, size ));
    
    if ( _ASSERT( NULL != p_params ))
        return FALSE;
    if ( _ASSERT( size <= 7 ))
        return FALSE;
#if !defined( NDEBUG )
    if ( _ASSERT( TRUE == check_out_addr( p_params->out_addr )))
        return FALSE;
#endif

    p_mailb = MAILB_ALLOC( CMD_PB_DTMF_GENERATION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = chn | size << 8;
    p_mailb->data.data[0] = p_params->activation.word;

    if ( size == 7 )
    {
        p_mailb->data.data[1] = p_params->freq0;
        p_mailb->data.data[2] = p_params->freq1;
        p_mailb->data.data[3] = p_params->out_addr;
        p_mailb->data.data[4] = p_params->att0;
        p_mailb->data.data[5] = p_params->att1;
        p_mailb->data.data[6] = p_params->len;
    }
    else if ( size != 1 )
    {
       _ASSERT( 0 );
       MAILB_FREE( p_mailb );
       return FALSE;
    }
    p_mailb->data.n = size;

    return delic_mbox_write( p_mailb );
}
#endif

#if ( N_DTMF_DETECTION_CHNS > 0 )
/*-------------------------------------------------------------------------------------*\
 * dtmf detection cmd
\*-------------------------------------------------------------------------------------*/
BOOL delic_cmd_dtmf_detect( unsigned short chn, delic_dtmf_detect_params_t *p_params, unsigned short size )
{
    mailbox_t *p_mailb;

    DBG( TRC, ( HEAD_F "chn: %u" _LF_, HEAD, chn ));
    
    if ( _ASSERT( NULL != p_params ))
        return FALSE;
    if ( _ASSERT( chn < 4 ))
        return FALSE;
    if ( _ASSERT( size <= 7 ))
        return FALSE;
#if !defined( NDEBUG )
    if ( _ASSERT( TRUE == check_in_addr( p_params->in_addr )))
        return FALSE;
#endif

    p_mailb = MAILB_ALLOC( CMD_PB_DTMF_DETECTION );
    if ( _ASSERT( NULL != p_mailb ))
        return FALSE;
    p_mailb->gen_data = chn | size << 8;
    p_mailb->data.data[0] = p_params->activation.word;
    if ( size == 7 )
    {
        p_mailb->data.data[1] = p_params->in_addr;
        p_mailb->data.data[2] = p_params->pass_level;
        p_mailb->data.data[3] = p_params->twist;
        p_mailb->data.data[4] = p_params->tcmin;
        p_mailb->data.data[5] = p_params->tbmax;
        p_mailb->data.data[6] = p_params->tpmin;
    }
    else if ( size != 1 )
    {
       _ASSERT( 0 );
       return FALSE;
    }
    p_mailb->data.n = size;

    return delic_mbox_write( p_mailb );
}
#endif

#if defined( _GENERATE_TELEFONE_TONES_ )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const delic_dtmf_params_t g_dtmf_gens[N_TELEFONE_TONES] = 
{   /* att on, not activated */ 
    { TEL_TONE_425,         { .word = 0x2 }, .freq0 = FRQ_425_HZ, .freq1 = FRQ_0_HZ, .out_addr = 0xffff, .att0 = ATT_5_dB, .att1 = ATT_0_dB, .len = DTMF_LEN_CONTINOUS }, 
    { TEL_TONE_400,         { .word = 0x2 }, .freq0 = FRQ_400_HZ, .freq1 = FRQ_0_HZ, .out_addr = 0xffff, .att0 = ATT_5_dB, .att1 = ATT_0_dB, .len = DTMF_LEN_CONTINOUS }, 
    { TEL_TONE_SPECIAL,     { .word = 0x2 }, .freq0 = FRQ_425_HZ, .freq1 = FRQ_400_HZ, .out_addr = 0xffff, .att0 = ATT_5_dB, .att1 = ATT_5_dB, .len = DTMF_LEN_CONTINOUS } 
    /* { DTMF_CHN_SILENCE,     { .word = 0x2 }, .freq0 = FRQ_0_HZ,   .freq1 = FRQ_0_HZ, .out_addr = 0xffff, .att0 = ATT_0_dB, .att1 = ATT_0_dB, .len = DTMF_LEN_CONTINOUS },  */
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline const delic_dtmf_params_t *get_dtfm_params( tone_id_t tone_id )
{
    int i;
    for ( i=0; i<N_TELEFONE_TONES; i++ )
    {
        if ( g_dtmf_gens[i].id == tone_id )
            return &g_dtmf_gens[i];
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * copies data from global to p_params
\*-------------------------------------------------------------------------------------*/
delic_dtmf_params_t const *set_dtmf_params( delic_dtmf_params_t *p_params, tone_id_t tone_id )
{
    delic_dtmf_params_t const *p_params_setup;
        
    if ( _ASSERT( NULL != p_params ))
        return NULL;
    p_params_setup = get_dtfm_params( tone_id );
    if ( _ASSERT( NULL != p_params_setup ))
        return NULL;
    *p_params = *p_params_setup;        
    return p_params;
}
/*-------------------------------------------------------------------------------------*\
 * on dtmf
\*-------------------------------------------------------------------------------------*/
static void dtmf_gen_on( tone_id_t tone_id, int pcm_slot )
{
    int i;
    delic_dtmf_params_t dtmf_params;

    if ( _ASSERT( NULL != set_dtmf_params( &dtmf_params, tone_id )))
        return ;

    dtmf_params.out_addr = PCMU_TRANSMIT_DATA_BUFFER + pcm_slot;  
    dtmf_params.activation.act = 1;

    DBG( INF, ( HEAD_F "%s, slot: %d, out_addr: %#x" _LF_, HEAD, 
                dbg_get_str( g_dbg_dtmf_chns, tone_id ),
                pcm_slot,
                dtmf_params.out_addr ));
    if ( _ASSERT( delic_cmd_dtmf_gen( g_tone_gens[i].dtmf_gen, &dtmf_params, 7 )))
    return ;
}
#endif /* defined( _GENERATE_TELEFONE_TONES_ ) */ 

const pcm_tel_tone_t g_tel_tones[N_TELEFONE_TONES] = 
{
    { TEL_TONE_425,     PCM_SLOT_TONE_GEN_425     },
    { TEL_TONE_400,     PCM_SLOT_TONE_GEN_400     },
    { TEL_TONE_950,     PCM_SLOT_TONE_GEN_950     },
    { TEL_TONE_SPECIAL, PCM_SLOT_TONE_GEN_SPECIAL }
    /* { DTMF_CHN_SILENCE, PCM_SLOT_TONE_GEN_SILENCE }, */
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const pcm_tel_tone_t *get_tel_tone( int tone_id )
{
    int i;
    for ( i=0; i<N_TELEFONE_TONES; i++ )
    {
        if ( g_tel_tones[i].tone_id == tone_id )
            return &g_tel_tones[i];
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * switches pcm channel for tone_id to chan
\*-------------------------------------------------------------------------------------*/
void tone_switch( int chan, int tone_id )
{
    blk_chn_t *p_blk_chn;
    unsigned char dst_unit, dst_ts;
    int conn_id; 
    pcm_tel_tone_t const *p_tel_tone = NULL;
        
    if ( _ASSERT( chan >= 0 && chan < N_CHANS ))
        return ;
    if ( _ASSERT((( tone_id < N_TELEFONE_TONES ) && ( tone_id >= 0 )) || tone_id == TEL_TONE_INVALID ))
        return ;
    
    DBG( TRC, ( HEAD_F "%s, chan: %#x" _LF_, HEAD, dbg_get_str( g_dbg_dtmf_chns, tone_id ), chan ));

    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;

#if defined(_USE_ISDN_PASS_THROUGH_)
    if ( NULL != p_blk_chn->p_parent->p_pass_through_dst_ctrlr )
    {
        DBG( INF, ( HEAD_F "controller %d is in pass through mode: %#x" _LF_, HEAD, p_blk_chn->p_parent->ctrlr, chan ));
        return ;
    }
#endif

    if ( tone_id != TEL_TONE_INVALID )
    {   /* switch on */ 
        if ( p_blk_chn->tone_gen != -1 )
        {
            DBG( WRN, ( HEAD_F "chan: %#x yet tone assigned (%d). deleting" _LF_, 
                        HEAD, 
                        chan,
                        p_blk_chn->tone_gen ));
            delic_cmd_disconn( p_blk_chn->tone_gen );
            conn_id_free( p_blk_chn->tone_gen );
            p_blk_chn->tone_gen = -1;
        }
        conn_id = conn_id_alloc( p_blk_chn );
        if ( _ASSERT( CONN_ID_INVALID != conn_id ))
            return ;
        dst_unit = p_blk_chn->addr.unit;
        dst_ts = p_blk_chn->addr.timeslots[_RX_];
        if ( _ASSERT( NULL != ( p_tel_tone = get_tel_tone( tone_id ))))
            return ;
        if ( -1 == delic_cmd_conn( conn_id, UNIT_PCM, ( unsigned char ) p_tel_tone->pcm_slot, dst_unit, dst_ts ))
            return ;
        p_blk_chn->tone_gen = conn_id;
    }
    else
    {   /* switch off */ 
        if ( -1 == p_blk_chn->tone_gen )
        {
            DBG( TRC, ( HEAD_F "chan %#x: no tone generator connection activ. ignored ... " _LF_, HEAD, chan ));
            return ;
        }
        /* disconnect from tone_gen pcm channel  */ 
        delic_cmd_disconn( p_blk_chn->tone_gen );
        conn_id_free( p_blk_chn->tone_gen );
        p_blk_chn->tone_gen = -1;
    }
}
#if ( N_TONE_DETECTION_CHNS > 0 )

static tone_detect_ctrl_t g_tone_detect_ctrl[N_TONE_DETECTION_CHNS];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline tone_detect_ctrl_t *get_tone_detect_ctrl( int chn )
{
    int i;
    for ( i=0; i<N_TONE_DETECTION_CHNS; i++ )
    {
        if ( g_tone_detect_ctrl[i].chn == chn )
            return &g_tone_detect_ctrl[i];
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * should be replaced by user specific handler
\*-------------------------------------------------------------------------------------*/
void tone_detect_hdlr( int detect_chn, int found )
{
    DBG( INF, ( HEAD_F "detect_chn: %d, found: %s" _LF_, HEAD, detect_chn, found ? "yes" : "no" ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void tone_detect_timeout_hdlr( unsigned long chn )
{
    tone_detect_ctrl_t *p_tone_detect_ctrl;

    tone_detect_stop( chn );             
    p_tone_detect_ctrl = get_tone_detect_ctrl( chn );
    if ( _ASSERT( NULL != p_tone_detect_ctrl ))
        return ;
    del_timer_sync( &p_tone_detect_ctrl->timer_timeout );
    if ( p_tone_detect_ctrl->tone_detect_hdlr )
        p_tone_detect_ctrl->tone_detect_hdlr( chn, 0 );
    p_tone_detect_ctrl->tone_detect_hdlr = NULL;
}
/*-------------------------------------------------------------------------------------*\
 * called if tone de
\*-------------------------------------------------------------------------------------*/
void tone_detect_ind_hdlr( int chn )
{
    tone_detect_ctrl_t *p_tone_detect_ctrl;
    tone_detect_stop( chn );             
    p_tone_detect_ctrl = get_tone_detect_ctrl( chn );
    if ( _ASSERT( NULL != p_tone_detect_ctrl ))
        return ;
    /* if called the tone detection is stopped at all */ 
    if ( p_tone_detect_ctrl->tone_detect_hdlr )
        p_tone_detect_ctrl->tone_detect_hdlr( chn, 1 );
    p_tone_detect_ctrl->tone_detect_hdlr = NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tone_detect_init( void )
{
    int i;
    DBG( INF, ( HEAD_F "number of used detect channel: %u" _LF_, HEAD, N_TONE_DETECTION_CHNS ));
    for ( i=0; i<N_TONE_DETECTION_CHNS; i++ )
    {
        g_tone_detect_ctrl[i].chn = ( unsigned short ) i;
        g_tone_detect_ctrl[i].is_running = 0;
        g_tone_detect_ctrl[i].tone_detect_hdlr = tone_detect_hdlr;   /* default handler */ 
        init_timer( &g_tone_detect_ctrl[i].timer_timeout );
        EnterCritical( );
        g_tone_detect_ctrl[i].timer_timeout.function = tone_detect_timeout_hdlr;
        g_tone_detect_ctrl[i].timer_timeout.expires = 0;
        g_tone_detect_ctrl[i].timer_timeout.data = g_tone_detect_ctrl[i].chn;
        LeaveCritical( );
        if ( _ASSERT( delic_cmd_tone_detect_reset( i )))
            return ;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tone_detect_exit( void )
{
    int i;
    DBG( INF, ( HEAD_F _LF_, HEAD ));
    for ( i=0; i<N_TONE_DETECTION_CHNS; i++ )
    {
        del_timer( &g_tone_detect_ctrl[i].timer_timeout );
        g_tone_detect_ctrl[i].tone_detect_hdlr = NULL;
    }
}
/*-------------------------------------------------------------------------------------*\
 * timeout_ms == 0 : keep detection running until tone_detect_stop is called
 * hdlr is called both on timeout and ind
\*-------------------------------------------------------------------------------------*/
void tone_detect_start( int chn, delic_tone_detect_params_t *p_params, unsigned long timeout_ms, void ( *hdlr )( int chn, int found ))
{
    tone_detect_ctrl_t *p_tone_detect_ctrl;

    DBG( INF, ( HEAD_F "chn: %d, timeout: %d" _LF_, HEAD, chn, timeout_ms ));

    if ( _ASSERT( NULL != p_params ))
        return ;
    p_tone_detect_ctrl = get_tone_detect_ctrl( chn );
    if ( _ASSERT( NULL != p_tone_detect_ctrl ))
        return ;
    
    if ( p_tone_detect_ctrl->is_running )
    {
        DBG( INF, ( HEAD_F "chn: %d already activ, ignoring " _LF_, HEAD, chn ));
        return ;
    }
    p_tone_detect_ctrl->is_running = 1;
    
    if ( _ASSERT( NULL != p_tone_detect_ctrl->timer_timeout.function ))  /* yet initialized */ 
        return ;
    p_tone_detect_ctrl->params = *p_params;
    delic_cmd_tone_detect_start( chn, &p_tone_detect_ctrl->params );
    
    if ( hdlr )
        p_tone_detect_ctrl->tone_detect_hdlr = hdlr;

    p_tone_detect_ctrl->timeout_ms = timeout_ms;
    if ( p_tone_detect_ctrl->timeout_ms )
    {
        p_tone_detect_ctrl->timer_timeout.expires = EXPIRE_JIFFIES( p_tone_detect_ctrl->timeout_ms );
        add_timer( &p_tone_detect_ctrl->timer_timeout );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tone_detect_stop( int chn )
{
    tone_detect_ctrl_t *p_tone_detect_ctrl;
    DBG( INF, ( HEAD_F "chn: %d" _LF_, HEAD, chn ));
    p_tone_detect_ctrl = get_tone_detect_ctrl( chn );
    if ( _ASSERT( NULL != p_tone_detect_ctrl ))
        return ;
    if ( ! p_tone_detect_ctrl->is_running )
    {
        DBG( INF, ( HEAD_F "chn: %d not activ, ignoring " _LF_, HEAD, chn ));
        return ;
    }
    if ( 0 != p_tone_detect_ctrl->timer_timeout.expires )
    {
        del_timer( &p_tone_detect_ctrl->timer_timeout );
        p_tone_detect_ctrl->timer_timeout.expires = 0;
    }
    p_tone_detect_ctrl->is_running = 0;
    if ( _ASSERT( delic_cmd_tone_detect_reset( chn )))
        return ;
}
#endif

#if defined( _USE_IMPUSLE_GEN_ )
#error *************** TESTERROR, file: ./blk_delic/src/delic.c, line: 3516
impulse_gen_t g_impulse_gens[N_IMPULSE_GEN];
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static impulse_gen_t *impulse_gen_alloc( void )
{
    int i = 0;
    while ( i < N_IMPULSE_GEN )
    {
        EnterCritical( );
        if ( IMPULSE_GEN_STATE_OFF == g_impulse_gens[i].state )
        {
            g_impulse_gens[i].state = IMPULSE_GEN_STATE_TONE;  /* assign default repetion rate */ 
            LeaveCritical( );
            return &g_impulse_gens[i];
        }
        LeaveCritical( );
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static impulse_gen_t *impulse_gen_get( int chan )
{
    int i = 0;
    while ( i < N_IMPULSE_GEN )
    {
        if ( chan == g_impulse_gens[i].chan )
            return &g_impulse_gens[i];
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void impulse_gen_timer_hdlr( unsigned long impulse_gen_addr )
{
    impulse_gen_t *p_impulse_gen = ( impulse_gen_t * ) impulse_gen_addr;
    if ( _ASSERT( NULL != p_impulse_gen ))
        return ;
    if ( _ASSERT( 0 != p_impulse_gen->repeat ))
        return ;
    if ( p_impulse_gen->repeat > 0 )
    {
        if ( --p_impulse_gen->repeat == 0 )
        {
            impulse_gen_stop( p_impulse_gen );
            return ;
        }
    }
    if ( IMPULSE_GEN_STATE_TONE == p_impulse_gen->state )
    {
        p_impulse_gen->state = IMPULSE_GEN_STATE_BREAK;
        p_impulse_gen->timer.expires = EXPIRE_JIFFIES( p_impulse_gen->off_ms );
        tone_switch( p_impulse_gen->chan, TEL_TONE_INVALID );
    }
    else if ( IMPULSE_GEN_STATE_BREAK == p_impulse_gen->state )
    {
        p_impulse_gen->state = IMPULSE_GEN_STATE_TONE;
        p_impulse_gen->timer.expires = EXPIRE_JIFFIES( p_impulse_gen->on_ms );
        tone_switch( p_impulse_gen->chan, p_impulse_gen->tone_id );
    }
    else
    {
        _ASSERT( 0 );
        return ;
    }
    add_timer( &p_impulse_gen->timer );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void impulse_gen_init( void )
{
    int i;
    DBG( TRC_INIT, ( HEAD_F "number of generators: %d" _LF_, HEAD, N_IMPULSE_GEN ));
    for ( i=0; i<N_IMPULSE_GEN; i++ )
    {
        g_impulse_gens[i].idx = i;
        g_impulse_gens[i].state = IMPULSE_GEN_STATE_OFF; 
        g_impulse_gens[i].chan = -1;
        g_impulse_gens[i].tone_id = TEL_TONE_INVALID;
        init_timer( &g_impulse_gens[i].timer );
        g_impulse_gens[i].timer.expires = 0;
        g_impulse_gens[i].timer.function = impulse_gen_timer_hdlr;
        g_impulse_gens[i].timer.data = ( unsigned long ) &g_impulse_gens[i];
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void impulse_gen_exit( void )
{
    int i;
    DBG( TRC_INIT, ( HEAD_F _LF_, HEAD ));
    for ( i=0; i<N_IMPULSE_GEN; i++ )
    {
        del_timer( &g_impulse_gens[i].timer );
        g_impulse_gens[i].timer.function = NULL;
        g_impulse_gens[i].timer.expires = 0;
    }
}
/*-------------------------------------------------------------------------------------*\
 * repeat: -1 forever, < ( unsigned int ) -1: number of repetitions
\*-------------------------------------------------------------------------------------*/
impulse_gen_t *impulse_gen_start( int chan, int tone_id, unsigned long on_ms, unsigned long off_ms, int repeat )
{
    impulse_gen_t *p_impulse_gen;

    if ( _ASSERT( N_TELEFONE_TONES > tone_id ))
        return NULL;
    DBG( INF, ( HEAD_F "chan: %d, tone_id: %d, on_ms: %lu, off_ms: %lu, repeat: %d" _LF_, HEAD, 
                chan, tone_id, on_ms, off_ms, repeat ));
    if ( _ASSERT( NULL != ( p_impulse_gen = impulse_gen_alloc( ))))
        return NULL;
    EnterCritical( );
    p_impulse_gen->state = IMPULSE_GEN_STATE_TONE; 
    LeaveCritical( );
    p_impulse_gen->chan = chan;
    p_impulse_gen->tone_id = tone_id;
    p_impulse_gen->on_ms = on_ms;
    p_impulse_gen->off_ms = off_ms;
    p_impulse_gen->repeat = repeat;
    p_impulse_gen->timer.expires = EXPIRE_JIFFIES( p_impulse_gen->on_ms );
    add_timer( &p_impulse_gen->timer );
    tone_switch( chan, tone_id );
    return p_impulse_gen;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void impulse_gen_stop( impulse_gen_t *p_impulse_gen )
{
    DBG( INF, ( HEAD_F "" _LF_, HEAD ));
    if ( _ASSERT( NULL != p_impulse_gen ))
        return ;
    if ( IMPULSE_GEN_STATE_OFF == p_impulse_gen->state )
        return ;
    tone_switch( p_impulse_gen->chan, TEL_TONE_INVALID );
    if ( 0 != p_impulse_gen->timer.expires )
    {
        del_timer( &p_impulse_gen->timer );
        p_impulse_gen->timer.expires = 0;
    }
    EnterCritical( );
    p_impulse_gen->chan = -1;
    p_impulse_gen->tone_id = TEL_TONE_INVALID;
    p_impulse_gen->state = IMPULSE_GEN_STATE_OFF; 
    p_impulse_gen->repeat = 0;
    LeaveCritical( );
}
#endif

#if defined ( _VERIFY_TELEFONE_TONES_ )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void verify_telefone_tones_hdlr( int chn, int found )
{
    DBG( INF, ( HEAD_F "" _LF_, HEAD ));

    if ( found )
        DBG( INF, ( HEAD_F "found tone." _LF_, HEAD ));
    else
        DBG( INF, ( HEAD_F "error: did not found tone." _LF_, HEAD ));
    
}
/*-------------------------------------------------------------------------------------*\
 * try to detect the tones in order to verify connection to 
\*-------------------------------------------------------------------------------------*/
void verify_telefone_tones( void )
{
    delic_tone_detect_params_t params;
    pcm_tel_tone_t const *p_tel_tone = NULL;
    int conn_id;

    DBG( INF, ( HEAD_F "" _LF_, HEAD ));
    
    if ( _ASSERT( NULL != ( p_tel_tone = get_tel_tone( TEL_TONE_425 ))))
        return ;
    /* generate burst with connecting for just a short time  */ 
    conn_id = conn_id_alloc( NULL );
    if ( _ASSERT( CONN_ID_INVALID != conn_id ))
        return ;
    if ( -1 == delic_cmd_conn( conn_id, UNIT_PCM, p_tel_tone->pcm_slot, UNIT_PCM, 32 ))
        return ;

    params.cf = 0x78ef;    /* center freq.: 425 Hz */ 
    params.bw = 0x9ad;     /* 100 Hz bandwidth */ 
    params.lim = 0x20;     /* -60 dB noise limit */ 
    params.level = 0xccc;  /* inband detection level: -40 dB */ 
    params.delta = 0x4026; /* 6 dB difference inband/outband */ 
    params.rtim = 10;     /* tone recognition time in 8 ms */ 
    params.rbrk = 10;      /* tone recognition break time in ms */ 
    params.etim = 10;     /* tone end time in 8 ms, time for tone to considered to be ended */ 
    params.ebrk = 10;       /* tone end break time in ms, time of tone which is max. ignored */ 
    params.in_addr =  PCMU_RECEIVE_DATA_BUFFER + 32;
        
    tone_detect_start( 
            VERIFY_TELEFONE_TONES_CHN, 
            &params, 
            VERIFY_TELEFONE_TONES_TIMEOUT_MS, 
            verify_telefone_tones_hdlr );  /* wait forever */ 

    SLEEP( 100 );
    delic_cmd_disconn( conn_id );

    return ;
}
#endif

#if ( N_DTMF_DETECTION_CHNS > 0 )

# error not implemented yet

/*-------------------------------------------------------------------------------------*\
 * !!!!: dtmf detection is not usable because of missing RAM resources
 * function to detect external loop on used PCM port in order to verify the right hardware
 * sending dtmf on channel 0 and if detected -> success
\*-------------------------------------------------------------------------------------*/
int dtmf_verify_pcm_loop( void )
{
    delic_dtmf_detect_params_t params_detect;
    delic_dtmf_params_t params_send;
    unsigned short *p_freqs; 

    DBG( INF, ( HEAD_F "" _LF_, HEAD ));

    /* activate detection ... */ 
    params_detect.activation.act = 1;
    params_detect.activation.tbl = 1;
    params_detect.in_addr = PCMU_RECEIVE_DATA_BUFFER + USED_VERIFY_SLOT;
    params_detect.pass_level = 0xffd3;
    params_detect.twist = 0x1214; 
    params_detect.tcmin = 50;
    params_detect.tbmax = 0;  /* no interruption */ 
    params_detect.tpmin = 10;

    if ( _ASSERT( delic_cmd_dtmf_detect( DTMF_DETECT_CHN, &params_detect, 7 )))
        return FALSE;

    /* send 50 ms burst with symbol '#' */ 
    p_freqs = get_freqs( USED_VERIFY_SYMBOL );
    if ( _ASSERT( NULL != p_freqs ))
        return FALSE;
    params_send.activation.act = 1;
    params_send.activation.att = 1;
    params_send.freq0 = p_freqs[0];
    params_send.freq1 = p_freqs[1];
    params_send.out_addr = PCMU_TRANSMIT_DATA_BUFFER + USED_VERIFY_SLOT;
    params_send.att0 = ATT_5_dB;    
    params_send.att1 = ATT_0_dB;    
    params_send.len = 100;

    if ( _ASSERT( delic_cmd_dtmf_gen( 0, &params_send, 7 )))
        return FALSE;
 
    /* wait for completion ... */ 

    /* TODO */ 

    /* report status ... */ 

    /* params.  */
    
}
#endif 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tone_init( void )
{
#if ( N_DTMF_GENERATION_CHNS > 0 )
    dtmf_generation_init( );
#endif
#if ( N_TONE_DETECTION_CHNS > 0 )
    tone_detect_init( );
#endif
}
#if defined(_USE_IOM_2000_MIRROR_)
/*-------------------------------------------------------------------------------------*\
 * see: IOM2000Monitoring.pdf
 * The IOM-2000 transmit direction is copied to IOM-2 port 0 (DD0).
 * The IOM-2000 receive direction is copied to IOM-2 port 1 (DD1).
\*-------------------------------------------------------------------------------------*/
void delic_enable_switch_iom2k_mirror( int onoff )
{
    delic_cmd_write_register( REG_IMIRSW, (( onoff == _OFF_ ? 1 : 0 ) << 2 ) | ( CFG_VIP_ADDR & 0x3 ));
}
#endif

#if defined(_USE_PROC_FS_)
#include <linux/proc_fs.h>
#include <linux/stat.h>

delic_proc_info_t g_delic_proc_info;

const static char *gp_proc_dir_name = NULL;  /* setup dir name if subdirectory in /proc is required */ 
const static char *gp_proc_name = "delic" ;

static struct proc_dir_entry *gp_delic_proc = NULL, *gp_proc_dir = NULL;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void delic_reset_proc_info( void )
{
    DBG( INF, ( HEAD_F "" _LF_, HEAD ));
    memset( &g_delic_proc_info, sizeof( g_delic_proc_info ), 0 );
    g_delic_proc_info.last_reset_jiffies = jiffies;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int read_delic_proc( char *page, char **start, off_t off, int count, int *eof, void *data )
{
    __label__ l_error;
    int n_written = 0, total = 0; 
    char *p_page = page;
    int len = 0;
    
    /* DBG( TRC, ( HEAD_F "page: 0x%p, start: 0x%p, off: %d, count: %d, *eof: %d" _LF_, HEAD,  */
            /* page, start, off, count, *eof )); */

    /*-------------------------------------------------------------------------------------*\
     * returns remaining bytes in *dst,
     * all now visible vars from the enclosing function are global to this
    \*-------------------------------------------------------------------------------------*/
    void _proc_print( const char *fmt, ... )
    {
        int n;
	    va_list args;
        if ( 0 >= count )
            goto l_error;
	    va_start(args, fmt);
        n = vsnprintf( p_page, count, fmt, args );
	    va_end(args);
        n_written=n>count?count:n;
        total+=n_written;
        count-=n_written;
        p_page+=n_written;
        return ;
    }
    if ( 0 != off )
    {   /* FIXME: obwohl beim 1. Aufruf *efo = 1 gesetzt erfolgt 2. Aufruf */ 
        /* DBG( ERR, ( HEAD_F "off (%d) != 0 not supported, start: 0x%p" _LF_, HEAD, off, *start )); */
        *eof = 1;
        return 0;
    }
    if ( _ASSERT( NULL != page ))
        return 0;
    if ( _ASSERT( PROC_MAGIC == ( unsigned int ) data ))
        return 0;
    /* delic firmware */ 
    _proc_print( "firmware:            %s\n", g_delic_proc_info.fw_version );
    _proc_print( "uptime:              %lu seconds\n", ( jiffies - g_delic_proc_info.last_reset_jiffies ) / HZ );
#if defined( SHOW_DSP_STATISTIC )
    _proc_print( "DSP load:            %d%%\n", g_delic_proc_info.stati * 100 / 125 );
#endif
    _proc_print( "command errors:      %lu\n", g_delic_proc_info.ind_errors.command_error );
    _proc_print( "queue overflows:     %lu\n", g_delic_proc_info.ind_errors.queue_overflow );
    _proc_print( "HDLC errors:         %lu\n", g_delic_proc_info.ind_errors.hdlc_error );
    _proc_print( "conf. overflows:     %lu\n", g_delic_proc_info.ind_errors.conf_overflow );
#if defined(PROCFS_PRINT_CONN_STAT)          /* connection statistics     as open connections, connections at all and so on .. */ 
    _proc_print( "open conn.:          %lu\n", g_delic_proc_info.conn.n_open_conn );
    _proc_print( "all conn.:           %lu\n", g_delic_proc_info.conn.n_conn );
    _proc_print( "simu. conn.:         %lu\n", g_delic_proc_info.conn.n_max_simult_conn );
    _proc_print( "open 3pty conn.:     %lu\n", g_delic_proc_info.conn.n_open_3pty_conn );
    _proc_print( "all 3pty conn.:      %lu\n", g_delic_proc_info.conn.n_3pty_conn );
    _proc_print( "simu. 3pty conn.:    %lu\n", g_delic_proc_info.conn.n_max_simult_3pty_conn );
#endif
#if defined(PROCFS_PRINT_IOM_2000_STAT)
    {
    int n;
    n=snprint_ctrlrs_info( p_page, count );
    n_written=n>count?count:n;
    total+=n_written;
    count-=n_written;
    p_page+=n_written;
    }
#endif
    len = strlen( page );
    delic_reset_proc_info( );
    *eof = 1;    /* everything was written */ 
    *start = NULL;
    DBG( TRC, ( HEAD_F "len: %d, total: %d, *eof: %d" _LF_, HEAD, len, total, *eof ));
    return len + 1;
l_error:    
    DBG( ERR, ( HEAD_F "incomplete, written: %d bytes" _LF_, HEAD, n_written ));
    return n_written;
}

#if defined(PROCFS_WRITE)

#define PROC_ERR( args... ) __printk( KERN_ERR args )
#define PROC_TRC( args... ) __printk( KERN_ERR args )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef struct 
{
    char *cmd;
    char *info;
    int ( *func )( char *arg );
} procfs_cmds_t;

static int procfs_help( char *args );
static int procfs_testmode( char *args );
static int procfs_read_table( char *args );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
procfs_cmds_t g_cmds[] = 
{
    { "help",       "displays a short usage message",                       procfs_help },
    { "testmode",   "switch vip port to testmode, args: <port> <mode>",     procfs_testmode },
    { "read",       "reading of switching table",                           procfs_read_table },
    { NULL  }
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int procfs_help( char *arg )
{
    int i;
    PROC_ERR( "syntax: <cmd> [<argument> ..]\n" );
    PROC_ERR( "commands ...\n" );

    i = 0;
    while ( g_cmds[i].cmd != NULL )
    {
        PROC_ERR( "%s      %s\n", g_cmds[i].cmd, g_cmds[i].info );
        i++;
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int procfs_read_table( char *args )
{
    delic_cmd_read_register( ADDR_SWITCHING_TABLE, 1, on_read_switching_table_addr );
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int procfs_testmode( char *args )
{
    char *p_buf_pos, *p_buf = args, *p_buf_pos_end; 
    int n = 0;
    unsigned long port = 0, mode = 5; /* TM2 */ 
    vchn_ctrl_t *p_vchn;
    vchn_addr_t addr;

    PROC_TRC( "testmode %s\n", p_buf ? p_buf : "no arguments" );
    
    p_buf_pos = NULL;
    while ( p_buf ) 
    {
         p_buf_pos = strpbrk( p_buf, " " );
         if ( p_buf_pos )
            *p_buf_pos = '\0';
    
        if ( 0 == strncmp( p_buf, "help", strlen( "help" )))
        {
            PROC_ERR( "testmode <port> <mode>\n" );
            PROC_ERR( "   port: 0..7, 0 = first NT, 4 = first TE\n" );
            PROC_ERR( "   mode: TM1 (single 2 kHz pulses), TM2 (continous 96 kHz pulses)\n" );

            PROC_ERR( "      0  off \n" );
            PROC_ERR( "      1  S0-RX data is sent on TX on the same interface, via switching in the delic\n" ); 
            PROC_ERR( "      2  test loop in VIP, external \n" );
            PROC_ERR( "      3  test loop in VIP, internal \n" );
            PROC_ERR( "      4  single test pulses at 2 kHz \n" );
            PROC_ERR( "      5  continous test pulses at 96 kHz \n" );
            PROC_ERR( "      6  listen to 425 Hz \n" );

            return 0;
        } 
        else if ( n == 0 )
        {
            port = simple_strtoul( p_buf, &p_buf_pos_end, 10 );
            if ( port > 7 )
            {
                PROC_ERR( "error: invalid argument\n" );
                return 1;
            }
        }
        else if ( n == 1 )
        {
            mode = simple_strtoul( p_buf, &p_buf_pos_end, 10 );
            if ( mode >= N_TEST_MODES )
            {
                PROC_ERR( "error: invalid argument\n" );
                return 1;
            }
            break; 
        }
        else 
            break ;

        n++;
        
        if ( p_buf_pos )
            p_buf = ++p_buf_pos;
        else 
            break ;
    };
    
    addr.vip = 0;
    addr.chn = ( int ) port;
    addr.type = TYPE_D;
    
    if ( NULL == ( p_vchn = blk_get_vchn_by_addr( &addr )))
    {
        PROC_ERR( "error: invalid argument\n" );
        return 1;
    }
    blk_set_test_mode( DChanToBChan( p_vchn->p_parent->chan ), ( int ) mode );

    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static procfs_cmds_t *get_cmd( char *cmd_str )
{
    int i = 0;
    
    while ( NULL != g_cmds[i].cmd )
    {
        if ( strlen( g_cmds[i].cmd ) < strlen( cmd_str ))
        {
            i++;
            continue; 
        }
        if ( 0 == strncmp( g_cmds[i].cmd, cmd_str, strlen( cmd_str )))
            return &g_cmds[i];
        i++;
    }
    return NULL;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int write_delic_proc( struct file *instanz, const char __user *userbuffer, unsigned long count, void *data )
{
    char *p_buf, *p_buf_pos;
    int not_copied;
    procfs_cmds_t *p_cmd;
    
    if ( _ASSERT( NULL != userbuffer ))
        return 0;
    if ( _ASSERT( PROC_MAGIC == ( unsigned int ) data ))
        return 0;

    if ( count == 0 )
        return 0;

    
    p_buf = MALLOC( count );
    if( ! p_buf ) 
        return 0;

    /* geht nur für MIPS */ 
    memcpy( p_buf, userbuffer, count );
    
    PROC_TRC( "%10s (%u bytes)\n", p_buf, count );

    /* not_copied = copy_from_user( p_buf, userbuffer, count );  */
    p_buf[count-1] = '\0';  /* ignoring the trailing newline */

    /* cmd is sep. from remaining arg string with white space  */
    p_buf_pos = strpbrk( p_buf, " " );
    if ( p_buf_pos )
        *p_buf_pos++ = '\0';
    
    p_cmd = get_cmd( p_buf );
    if ( p_cmd )
    {
        if ( p_cmd->func )
           p_cmd->func( p_buf_pos );
        else
            PROC_ERR( "%s: no function specified\n", p_cmd->cmd );
    }
    else 
        PROC_ERR( "invalid command: %s\n", p_buf );

    FREE( p_buf );

    return count;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int delic_proc_init( void )
{
    if ( gp_proc_dir_name )
    {
        gp_proc_dir = proc_mkdir( gp_proc_dir_name, NULL );
        if ( _ASSERT( gp_proc_dir ))
            return FALSE;
    }
    else 
        gp_proc_dir = NULL;

    if ( gp_proc_name )
    {   /* owner is allowed to write read and execute */ 
#if defined(PROCFS_WRITE)
        gp_delic_proc = create_proc_entry( gp_proc_name, S_IRUGO | S_IWUGO, gp_proc_dir ); 
#else
        gp_delic_proc = create_proc_entry( gp_proc_name, 0, gp_proc_dir ); 
#endif
        if ( _ASSERT( gp_delic_proc ))
            return FALSE;
        gp_delic_proc->read_proc  = read_delic_proc;
#if defined(PROCFS_WRITE)
        gp_delic_proc->write_proc = write_delic_proc;
#else
        gp_delic_proc->write_proc = NULL;
#endif
        gp_delic_proc->data = ( void * ) PROC_MAGIC;
    }
    else 
        gp_delic_proc = NULL;

    delic_reset_proc_info( );

    DBG( INF, ( HEAD_F "%s" _LF_, HEAD, gp_delic_proc == NULL ? "ignored" : "created delic proc fs" ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void delic_proc_exit( void )
{
    if( gp_delic_proc ) 
        remove_proc_entry( gp_proc_name, gp_proc_dir );
    if( gp_proc_dir ) 
        remove_proc_entry( gp_proc_dir_name, NULL );
    DBG( INF, ( HEAD_F "done." _LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void delic_proc_incr_ind_error( int ind )
{
    switch ( ind )
    {
        case IND_COMMAND_ERROR:
            g_delic_proc_info.ind_errors.command_error++;
            break;
        case IND_QUEUE_OVERFLOW:
            g_delic_proc_info.ind_errors.queue_overflow++;
            break;
        case IND_HDLC_ERROR:
            g_delic_proc_info.ind_errors.hdlc_error++;
            break;
        case IND_CONF_OVERFLOW_INDICATION:
            g_delic_proc_info.ind_errors.conf_overflow++;
            break;
        default:
            break;
    }
}
#if defined(USE_SUPPORT_DATA)
#define HEADER "[DELIC] "
#define PRINTF( args... ) CA_PRINTF( HEADER args )

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void support_phone_hw_print( void )
{
#if defined(PROCFS_PRINT_IOM_2000_STAT)
    int ctrlr;
#endif
    PRINTF( "firmware:            %s\n", g_delic_proc_info.fw_version );
    PRINTF( "uptime:              %lu seconds\n", ( jiffies - g_delic_proc_info.last_reset_jiffies ) / HZ );
#if defined( SHOW_DSP_STATISTIC )
    PRINTF( "DSP load:            %d%%\n", g_delic_proc_info.stati * 100 / 125 );
#endif
    PRINTF( "command errors:      %lu\n", g_delic_proc_info.ind_errors.command_error );
    PRINTF( "queue overflows:     %lu\n", g_delic_proc_info.ind_errors.queue_overflow );
    PRINTF( "HDLC errors:         %lu\n", g_delic_proc_info.ind_errors.hdlc_error );
    PRINTF( "conf. overflows:     %lu\n", g_delic_proc_info.ind_errors.conf_overflow );
#if defined(PROCFS_PRINT_CONN_STAT)          /* connection statistics     as open connections, connections at all and so on .. */ 
    PRINTF( "open conn.:          %lu\n", g_delic_proc_info.conn.n_open_conn );
    PRINTF( "all conn.:           %lu\n", g_delic_proc_info.conn.n_conn );
    PRINTF( "simu. conn.:         %lu\n", g_delic_proc_info.conn.n_max_simult_conn );
    PRINTF( "open 3pty conn.:     %lu\n", g_delic_proc_info.conn.n_open_3pty_conn );
    PRINTF( "all 3pty conn.:      %lu\n", g_delic_proc_info.conn.n_3pty_conn );
    PRINTF( "simu. 3pty conn.:    %lu\n", g_delic_proc_info.conn.n_max_simult_3pty_conn );
#endif
#if defined(PROCFS_PRINT_IOM_2000_STAT)
    /* pass through, vip-state, lost syncs,  */
    for ( ctrlr=0; ctrlr<N_S0_CTRLR; ctrlr++ )
    {
        blk_ctrlr_t *p_blk_ctrlr = blk_get_ctrlr( ctrlr );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return ;
        PRINTF( "isdn-ctrlr %d: passth.=%s, chans %#x/%02d/%02d, %s\n", ctrlr,
                NULL == p_blk_ctrlr->p_pass_through_dst_ctrlr ? "off" : "on", 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_D].chan, 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_B1].chan, 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_B2].chan,
                vip_get_status( NULL, p_blk_ctrlr->chns[TYPE_D].p_vchn_ctrl ));
    }
#endif
}
#undef PRINTF
#endif
#endif
