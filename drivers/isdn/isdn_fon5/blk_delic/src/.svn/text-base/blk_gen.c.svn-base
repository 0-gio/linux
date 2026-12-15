/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#include <linux/param.h>
#include <linux/kernel.h>
#include <linux/wait.h>
#include <linux/timer.h>

#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"

#include "debug.h"
#include "delic_debug.h"

#include "ab_delic.h"

/* reference between logical controller / logical block channel / physical vip channel */ 
blk_chan_vchn_ref_t g_isdn_channel_map_4_ports[N_S0_CTRLR] = 
{  /* index is controller number ... */ 
/*    vchn     D-channel            2 B-channels */ 
    { 0, VCHN_POWER_DOWN, { CHAN_D_NT_FIRST + 2, CHAN_B_NT_FIRST + 4, CHAN_B_NT_FIRST + 5 }},
    { 1, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 0, CHAN_B_NT_FIRST + 0, CHAN_B_NT_FIRST + 1 }},
    { 2, VCHN_POWER_DOWN, { CHAN_D_NT_FIRST + 3, CHAN_B_NT_FIRST + 6, CHAN_B_NT_FIRST + 7 }},
    { 3, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 1, CHAN_B_NT_FIRST + 2, CHAN_B_NT_FIRST + 3 }},
         
    { 4, VCHN_POWER_DOWN, { CHAN_D_TE_FIRST + 2, CHAN_B_TE_FIRST + 4, CHAN_B_TE_FIRST + 5 }},
    { 5, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 0, CHAN_B_TE_FIRST + 0, CHAN_B_TE_FIRST + 1 }},
    { 6, VCHN_POWER_DOWN, { CHAN_D_TE_FIRST + 3, CHAN_B_TE_FIRST + 6, CHAN_B_TE_FIRST + 7 }},
    { 7, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 1, CHAN_B_TE_FIRST + 2, CHAN_B_TE_FIRST + 3 }},
};
/* reference between logical controller / logical block channel / physical vip channel */ 
blk_chan_vchn_ref_t g_isdn_channel_map_8_ports[N_S0_CTRLR] = 
{  /* index is controller number ... */ 
/*    vchn     D-channel            2 B-channels */ 
    { 0, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 0, CHAN_B_NT_FIRST + 0, CHAN_B_NT_FIRST + 1 }},
    { 1, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 1, CHAN_B_NT_FIRST + 2, CHAN_B_NT_FIRST + 3 }},
    { 2, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 2, CHAN_B_NT_FIRST + 4, CHAN_B_NT_FIRST + 5 }},
    { 3, VCHN_POWER_UP,   { CHAN_D_NT_FIRST + 3, CHAN_B_NT_FIRST + 6, CHAN_B_NT_FIRST + 7 }},
                      
    { 4, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 0, CHAN_B_TE_FIRST + 0, CHAN_B_TE_FIRST + 1 }},
    { 5, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 1, CHAN_B_TE_FIRST + 2, CHAN_B_TE_FIRST + 3 }},
    { 6, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 2, CHAN_B_TE_FIRST + 4, CHAN_B_TE_FIRST + 5 }},
    { 7, VCHN_POWER_UP,   { CHAN_D_TE_FIRST + 3, CHAN_B_TE_FIRST + 6, CHAN_B_TE_FIRST + 7 }},
};
/*-------------------------------------------------------------------------------------*\
 * every block channel has one struct of type blk_chn_t 
 * purpose: ref. BCHAN <-> BLK-channel
 * organized per controller: D, B1, B2 / controller
 * 
 * NT/TE - channels: D+B1+B2 / channel, pointer to vip-channel and hdlc-channel
 * VOIP  - channels: B1 / channel, 
 *
\*-------------------------------------------------------------------------------------*/
blk_ctrlr_t g_blk_ctrlr[N_BLK_CTRLR];  /* config. point for every vip chan and hdlc chan */ 

/*-------------------------------------------------------------------------------------*\
 * locks hchn-tx of all controllers
\*-------------------------------------------------------------------------------------*/
void blk_hchns_lock( int onoff )
{
    int i;

    for ( i=0; i<N_S0_CTRLR; i++ )
    {
        if ( g_blk_ctrlr[i].chns[TYPE_D].p_hchn_ctrl == NULL )
        {
            printk( KERN_ERR "{BLK: %s} invalid hchn\n", __func__ );
            return ;
        }
        if ( onoff )
            spin_lock_irqsave( &g_blk_ctrlr[i].chns[TYPE_D].p_hchn_ctrl->tx_lock, g_blk_ctrlr[i].chns[TYPE_D].p_hchn_ctrl->iflags );
        else 
            spin_unlock_irqrestore( &g_blk_ctrlr[i].chns[TYPE_D].p_hchn_ctrl->tx_lock, g_blk_ctrlr[i].chns[TYPE_D].p_hchn_ctrl->iflags );
    }
}
#if defined(_USE_TEST_MODES_)
static void timer_test_mode_hdlr( unsigned long p_blk_ctrlr ) ;
static struct timer_list g_timer_test_mode;
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void blk_sleep( unsigned long ms )
{
    unsigned long sleeping_ticks = ( HZ * ms ) / 1000;
    if ( 0 == ms ) 
        return ;
	current->state = TASK_INTERRUPTIBLE;
	schedule_timeout( sleeping_ticks );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
ctrlr_mode_t blk_get_ctrlr_mode( unsigned ctrlr )
{
    if ( _ASSERT( ctrlr < N_BLK_CTRLR ))
        return CTRLR_MODE_UNUSED; 
    return g_blk_ctrlr[ctrlr].mode;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
blk_ctrlr_t *blk_get_ctrlr( unsigned int ctrlr )
{
    if ( _ASSERT( ctrlr < N_BLK_CTRLR ))
        return NULL; 
#if !defined( NDEBUG )
    if ( _ASSERT( g_blk_ctrlr[ctrlr].addr.ctrlr == ctrlr ))
        return NULL; 
#endif
    return &g_blk_ctrlr[ctrlr];
}
/*-------------------------------------------------------------------------------------*\
 * setup one channel
\*-------------------------------------------------------------------------------------*/
blk_chn_t *blk_iom2000_chn_init( blk_chn_t *p_blk_chn, chn_type_t type )
{
    if ( _ASSERT( p_blk_chn != NULL ))
        return NULL;
    if ( _ASSERT( NULL != p_blk_chn->p_parent ))
        return NULL;
    if ( _ASSERT( CTRLR_MODE_S0 & p_blk_chn->p_parent->mode ))
        return NULL;

    p_blk_chn->p_self = p_blk_chn; 
       
    /* init the VIP control struct  */ 
    if ( TYPE_D == type )
    {
        p_blk_chn->p_vchn_ctrl = ( vchn_ctrl_t * ) MALLOC( sizeof( vchn_ctrl_t ));
        if ( _ASSERT( NULL != p_blk_chn->p_vchn_ctrl ))
            return NULL;
        p_blk_chn->p_vchn_ctrl->addr.vip  = CFG_VIP_ADDR; 
        p_blk_chn->p_vchn_ctrl->addr.chn  = p_blk_chn->p_parent->addr.ctrlr;     /* vip channel == controller number */ 
        p_blk_chn->p_vchn_ctrl->addr.type = type;
        p_blk_chn->p_vchn_ctrl->p_parent  = p_blk_chn;
        vchn_init( p_blk_chn->p_vchn_ctrl, p_blk_chn->p_parent->mode );
    }
    else
    {
        p_blk_chn->p_vchn_ctrl = NULL;
    }

    /* set blk_chn address  */ 
    p_blk_chn->addr.unit = p_blk_chn->p_parent->addr.unit; 
    p_blk_chn->addr.port = p_blk_chn->p_parent->addr.port; 
    p_blk_chn->addr.timeslots[_RX_] = 
        delic_get_iom2000_ts( _RX_, p_blk_chn->addr.port, p_blk_chn->p_parent->addr.ctrlr, type );
    p_blk_chn->addr.timeslots[_TX_] = 
        delic_get_iom2000_ts( _TX_, p_blk_chn->addr.port, p_blk_chn->p_parent->addr.ctrlr, type );

    /* init HDLC struct  */ 
    if ( TYPE_D == type )
    {
        p_blk_chn->p_hchn_ctrl = ( hchn_ctrl_t * ) MALLOC( sizeof( hchn_ctrl_t ));
        if ( _ASSERT( NULL != p_blk_chn->p_hchn_ctrl ))
            return NULL;
        p_blk_chn->p_hchn_ctrl->p_parent = p_blk_chn;
        hchn_init( p_blk_chn->p_hchn_ctrl, p_blk_chn->p_parent->addr.ctrlr );
        DBG_HDLC_CHN( TRC_INIT, p_blk_chn->p_hchn_ctrl );
    }
    else
    {
        p_blk_chn->p_hchn_ctrl = NULL;
    }
    return p_blk_chn;
}
/*-------------------------------------------------------------------------------------*\
 * initializes one controller 
 * chan_no: assigned number of first B channel
\*-------------------------------------------------------------------------------------*/
static blk_ctrlr_t *blk_ctrlr_init( blk_ctrlr_addr_t *p_addr, ctrlr_mode_t mode, int *chans, int n_chans )
{
    chn_type_t type;
    unsigned int ctrlr = p_addr->ctrlr;

    if ( _ASSERT( ctrlr < N_BLK_CTRLR ))
        return NULL;
    if ( p_addr->unit == UNIT_IOM_2000 ) 
    {
        if ( _ASSERT( mode & CTRLR_MODE_S0 )) 
            return NULL;
    }
    else if ( p_addr->unit == UNIT_PCM ) 
    {
        if ( _ASSERT( mode == CTRLR_MODE_PCM ))
            return NULL;
    }
    else 
    {
        if ( _ASSERT( mode == CTRLR_MODE_UNUSED ))
            return NULL;
    }
#if defined(_USE_ISDN_PASS_THROUGH_)
    blk_isdn_pass_through_reset( );
#endif
    g_blk_ctrlr[ctrlr].p_self = &g_blk_ctrlr[ctrlr];
    g_blk_ctrlr[ctrlr].addr = *p_addr;
    /* g_blk_ctrlr[ctrlr].addr.ctrlr = ctrlr;               [+ controller number == controller +]  */
    g_blk_ctrlr[ctrlr].mode = mode;
    
    g_blk_ctrlr[ctrlr].chns[TYPE_D].tone_gen = TONE_GEN_NO; 
    g_blk_ctrlr[ctrlr].chns[TYPE_B1].tone_gen = TONE_GEN_NO; 
    g_blk_ctrlr[ctrlr].chns[TYPE_B2].tone_gen = TONE_GEN_NO; 

    DBG( TRC_INIT, ( HEAD_F "ctrlr: %d, mode: %s" _LF_, HEAD, 
             ctrlr, 
             dbg_get_str( g_dbg_chn_modes, g_blk_ctrlr[ctrlr].mode )));

    for ( type=0; type<N_TYPES; type++ )
    {
        g_blk_ctrlr[ctrlr].chns[type].conn_ids[0] = CONN_ID_INVALID;
        g_blk_ctrlr[ctrlr].chns[type].conn_ids[1] = CONN_ID_INVALID;
    }
    if ( _ASSERT( n_chans == N_TYPES ))
        return NULL;
    if ( g_blk_ctrlr[ctrlr].addr.unit == UNIT_IOM_2000 )
    {
        for ( type=0; type<N_TYPES; type++ )
        {
            g_blk_ctrlr[ctrlr].chns[type].p_parent = &g_blk_ctrlr[ctrlr];
            if ( _ASSERT( NULL != blk_iom2000_chn_init( &g_blk_ctrlr[ctrlr].chns[type], type )))
                return NULL;
            g_blk_ctrlr[ctrlr].chns[type].chan = chans[type];
        }
#if defined( _USE_3PTY_ )
#if !defined( _USE_DYN_CONF_  )
        g_blk_ctrlr[ctrlr].chns[TYPE_D].subscr_idx = IDX_INVALID;
        g_blk_ctrlr[ctrlr].chns[TYPE_B1].subscr_idx = ctrlr*2;
        g_blk_ctrlr[ctrlr].chns[TYPE_B2].subscr_idx = ctrlr*2+1;
#endif
#endif

        g_blk_ctrlr[ctrlr].chns[TYPE_D].pcm_slot = PCM_SLOT_INVALID;
        g_blk_ctrlr[ctrlr].chns[TYPE_B1].pcm_slot = CHAN_TO_PCMSLOT( g_blk_ctrlr[ctrlr].chns[TYPE_B1].chan );
        g_blk_ctrlr[ctrlr].chns[TYPE_B2].pcm_slot = CHAN_TO_PCMSLOT( g_blk_ctrlr[ctrlr].chns[TYPE_B2].chan );
    }
    else if ( g_blk_ctrlr[ctrlr].addr.unit == UNIT_PCM )
    {   /* voip controller: 8 .. 15, only one B-channel */ 
        blk_chn_t *p_blk_chn;

        for ( type=0; type<3; type++ )
        {
            g_blk_ctrlr[ctrlr].chns[type].p_self = &g_blk_ctrlr[ctrlr].chns[type];
            g_blk_ctrlr[ctrlr].chns[type].p_parent = &g_blk_ctrlr[ctrlr];
            g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl = NULL;
            g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl = NULL;
            /* invalidate addr.  */ 
            g_blk_ctrlr[ctrlr].chns[type].addr.unit = NO_UNIT;
            g_blk_ctrlr[ctrlr].chns[type].addr.port = -1;
            g_blk_ctrlr[ctrlr].chns[type].addr.timeslots[_RX_] = NO_TIMESLOT;
            g_blk_ctrlr[ctrlr].chns[type].addr.timeslots[_TX_] = NO_TIMESLOT;

            g_blk_ctrlr[ctrlr].chns[type].chan = NO_CHAN;
            g_blk_ctrlr[ctrlr].chns[type].pcm_slot = PCM_SLOT_INVALID; /* not routed to DSP */ 
        }
        /* one B-channel only .. */ 
        p_blk_chn = &g_blk_ctrlr[ctrlr].chns[TYPE_B1];

        p_blk_chn->addr.unit = p_blk_chn->p_parent->addr.unit; 
        p_blk_chn->addr.port = p_blk_chn->p_parent->addr.port; 

        /* set channel in blk  */ 
        g_blk_ctrlr[ctrlr].chns[TYPE_D].chan = NO_CHAN;
        g_blk_ctrlr[ctrlr].chns[TYPE_B1].chan = chans[TYPE_B1];
        g_blk_ctrlr[ctrlr].chns[TYPE_B2].chan = NO_CHAN;
    
        /* slot on pcm interface the channel acts on  */ 
        g_blk_ctrlr[ctrlr].chns[TYPE_D].pcm_slot = PCM_SLOT_INVALID;
        g_blk_ctrlr[ctrlr].chns[TYPE_B1].pcm_slot = CHAN_TO_PCMSLOT( g_blk_ctrlr[ctrlr].chns[TYPE_B1].chan );
        g_blk_ctrlr[ctrlr].chns[TYPE_B2].pcm_slot = PCM_SLOT_INVALID;

        /* PCM timeslot: 0 .. 127 in mode 4 * 32, e.g. slot 0 on port 0 == 0 */ 
        p_blk_chn->addr.timeslots[_RX_] = g_blk_ctrlr[ctrlr].chns[TYPE_B1].pcm_slot;  /* in delic data RAM */ 
        p_blk_chn->addr.timeslots[_TX_] = p_blk_chn->addr.timeslots[_RX_];

#if defined( _USE_3PTY_ )
#if !defined( _USE_DYN_CONF_  )
        g_blk_ctrlr[ctrlr].chns[TYPE_D].subscr_idx = IDX_INVALID;
        g_blk_ctrlr[ctrlr].chns[TYPE_B1].subscr_idx = ctrlr * 2;
        g_blk_ctrlr[ctrlr].chns[TYPE_B2].subscr_idx = IDX_INVALID;
#endif
#endif
    }
    else
    {
        NOT_IMPLEMENTED(  );
        return NULL;
    }
    DBG( TRC_INIT, ( HEAD_F "ctrlr: %d, mode: %s, D/B1/B2: %#x/%#x/%#x, pcm_slots B1/B2: %#x/%#x" _LF_, HEAD, 
             ctrlr, 
             dbg_get_str( g_dbg_chn_modes, g_blk_ctrlr[ctrlr].mode ),
             ( unsigned char ) g_blk_ctrlr[ctrlr].chns[TYPE_D].chan,
             ( unsigned char ) g_blk_ctrlr[ctrlr].chns[TYPE_B1].chan,
             ( unsigned char ) g_blk_ctrlr[ctrlr].chns[TYPE_B2].chan,
             ( unsigned char ) g_blk_ctrlr[ctrlr].chns[TYPE_B1].pcm_slot,
             ( unsigned char ) g_blk_ctrlr[ctrlr].chns[TYPE_B2].pcm_slot ));
 
    return &g_blk_ctrlr[ctrlr]; 
}
#if defined(_USE_X31_D_)  /* X.31 Pakete werden transparent zum Partner-S0 geroutet */ 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int x31_init( void )
{
    unsigned int i;
    blk_ctrlr_t *p_blk_ctrlr, *p_blk_co_ctrlr;
    DBG( TRC_INIT, ( HEAD_F "" _LF_, HEAD ));
    if ( _ASSERT( N_TE_CTRLR == N_NT_CTRLR ))
        return FALSE;
    /* Initialisieren der zum Speichern der X.31-Pakete verwendeten Buffer */ 
    x31_bufs_init(  );
    /* hier festlegen, zu welchem co-ctrlr die X.31-Daten geroutet werden sollen */ 
    for ( i=0; i<N_TE_CTRLR; i++ )
    {  
        p_blk_ctrlr = blk_get_ctrlr( CTRL_TE_0 + i );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return FALSE;
        p_blk_co_ctrlr = blk_get_ctrlr( CTRL_NT_0 + i);
        if ( _ASSERT( NULL != p_blk_co_ctrlr ))
            return FALSE;
        EnterCritical( );
        p_blk_ctrlr->chns[TYPE_D].p_hchn_ctrl->p_hchn_ctrl_x31 = 
            p_blk_co_ctrlr->chns[TYPE_D].p_hchn_ctrl;
        p_blk_co_ctrlr->chns[TYPE_D].p_hchn_ctrl->p_hchn_ctrl_x31 = 
            p_blk_ctrlr->chns[TYPE_D].p_hchn_ctrl;

        hchn_x31_init( p_blk_ctrlr->chns[TYPE_D].p_hchn_ctrl );
        hchn_x31_init( p_blk_co_ctrlr->chns[TYPE_D].p_hchn_ctrl );
        LeaveCritical( );
    }
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void x31_exit( void )
{
    unsigned int i;
    blk_ctrlr_t *p_blk_ctrlr, *p_blk_co_ctrlr;
    DBG( TRC_INIT, ( HEAD_F "" _LF_, HEAD ));
    x31_bufs_exit( );
    for ( i=0; i<N_TE_CTRLR; i++ )
    {  
        p_blk_ctrlr = blk_get_ctrlr( CTRL_TE_0 + i );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return ;
        p_blk_co_ctrlr = blk_get_ctrlr( CTRL_NT_0 + i);
        if ( _ASSERT( NULL != p_blk_co_ctrlr ))
            return ;
        EnterCritical( );
        hchn_x31_exit( p_blk_ctrlr->chns[TYPE_D].p_hchn_ctrl );
        hchn_x31_exit( p_blk_co_ctrlr->chns[TYPE_D].p_hchn_ctrl );
        LeaveCritical( );
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
 * setup of all BLK controllers
 * 
 *   CTRL[]                       // array of controllers 8 * ISDN + 8 * VOIP
 *    |
 *    +---CHNS[]                  // IOM 2000, array of channels per controller D,B1,B2
 *    |     |
 *    |     +-----D
 *    |     |     +-- vchn         // physical VIP channel control struct 
 *    |     |     +-- hchn         // physical HDLC channel control struct 
 *    |     |
 *    |     +-----B1
 *    |     |     +-- vchn
 *    |     |     +-- hchn
 *    |     |
 *    |     +-----B2
 *    |           +-- vchn
 *    |           +-- hchn
 *    +---CHNS[]                  // PCM, only B1 channel
 *    |     |
 *    |     +-----B1
 *               +-- vchn
 *               +-- hchn
 *
\*-------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void blk_init( void )
{
    unsigned int i;
    blk_ctrlr_t *p_blk_ctrlr[N_BLK_CTRLR];
    blk_ctrlr_addr_t addr;
    ctrlr_mode_t mode;
    int chans[N_TYPES];

    /* DBG( TRC_INIT, ( HEAD_F "D_MAXCHANNEL: %d, NT_D_CHANNEL: %d, NT_D_CHANNEL_MAX: %d " _LF_,  */
                /* HEAD, D_MAXCHANNEL, NT_D_CHANNEL, NT_D_CHANNEL_MAX )); */
    DBG( TRC_INIT, ( HEAD_F "N_TE_CTRLR: %d, N_NT_CTRLR: %d, N_VOIP_CTRLR: %d " _LF_, 
                HEAD, N_TE_CTRLR, N_NT_CTRLR, N_VOIP_CTRLR ));

#if defined(_USE_TEST_MODES_)
    init_timer( &g_timer_test_mode );
    g_timer_test_mode.function = timer_test_mode_hdlr;
#endif

    addr.unit = UNIT_IOM_2000;
    addr.port = 0;              /* VIP 0 */ 
    /* TE- controller */ 
    mode = CTRLR_MODE_LT_T;
    for ( i=0; i<N_TE_CTRLR; i++ )
    {
        addr.ctrlr = CTRL_TE_0 + i;                         /* v channel von 0 ..., TE-Controller liegen vorne */ 
        chans[TYPE_D] = CHAN_D_TE_FIRST + i;
        chans[TYPE_B1] = CHAN_B_TE_FIRST + i*2; 
        chans[TYPE_B2] = CHAN_B_TE_FIRST + i*2 + 1; 
        p_blk_ctrlr[addr.ctrlr] = blk_ctrlr_init( &addr, mode, chans, N_TYPES );
    }
    /* NT- controller */ 
    mode = CTRLR_MODE_LT_S_SP;
    for ( i=0; i<N_NT_CTRLR; i++ )
    {
        addr.ctrlr = i + CTRL_NT_0;
        chans[TYPE_D] = CHAN_D_NT_FIRST + i;
        chans[TYPE_B1] = CHAN_B_NT_FIRST + i*2; 
        chans[TYPE_B2] = CHAN_B_NT_FIRST + i*2 + 1; 
        p_blk_ctrlr[addr.ctrlr] = blk_ctrlr_init( &addr, mode, chans, N_TYPES );
    }
    /* VOIP */ 
    addr.unit = UNIT_PCM;
    addr.port = CFG_USED_PCM_PORT;
    mode = CTRLR_MODE_PCM;
    for ( i=0; i<N_VOIP_CTRLR; i++ )
    {
        addr.ctrlr = N_S0_CTRLR + i;
        chans[TYPE_D] = NO_CHAN;
        chans[TYPE_B1] = CHAN_B_VOIP_FIRST + i; 
        chans[TYPE_B2] = NO_CHAN; 
        p_blk_ctrlr[addr.ctrlr] = blk_ctrlr_init( &addr, mode, chans, N_TYPES );
    }
#if defined(_USE_X31_D_)  /* erst wenn alle ctrlr initialisiert */ 
    x31_init( );
#endif
    if ( VIP_TYPE_VIP_8 == g_vip_type ) 
        blk_map_vchns( &g_isdn_channel_map_8_ports[0] );
    else if ( VIP_TYPE_VIP == g_vip_type ) 
        blk_map_vchns( &g_isdn_channel_map_4_ports[0] );
    else 
        _ASSERT( 0 );

    DBG( TRC_INIT, ( HEAD_F" done."_LF_, HEAD ));
}

/*-------------------------------------------------------------------------------------*\
 * closing all open channels 
\*-------------------------------------------------------------------------------------*/
void blk_chns_reset( void )
{
    unsigned ctrlr, type;

    DBG( INF, ( HEAD_F _LF_, HEAD ));
    
    for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
    {
#if defined(_USE_ISDN_PASS_THROUGH_)
        blk_isdn_pass_through_reset( );
#endif
        for ( type=0; type<N_TYPES; type++ )
        {
            if ( g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl )
            {
                BLK_Deactivate( DChanToBChan( g_blk_ctrlr[ctrlr].chns[type].chan ));
            }
        }
    }
    DBG( INF, ( HEAD_F" done."_LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void blk_chns_exit( void )
{
    unsigned ctrlr, type;

#if defined(_USE_X31_D_)
    x31_exit( );
#endif

    for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
    {
        for ( type=0; type<N_TYPES; type++ )
        {
            if ( g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl )
            {
                vchn_ctrl_t *p_vchn = g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl; 
                vchn_exit( p_vchn );
                FREE( p_vchn );
                g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl = NULL; 
            }
            if ( g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl )
            {
                hchn_ctrl_t *p_hchn = g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl;
                hchn_exit( p_hchn );
                FREE( p_hchn );
                g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl = NULL;
            }
        }
    }
    DBG( INF, ( HEAD_F" done."_LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void blk_exit( void )
{
#if defined(_USE_TEST_MODES_)
    del_timer_sync( &g_timer_test_mode );
    g_timer_test_mode.function = NULL;
#endif
    blk_chns_exit( );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
blk_chn_t *blk_get_blk_chn_by_chan( int chan )
{
   unsigned int ctrlr, type;

   if ( _ASSERT( chan < N_CHANS && chan >= 0  ))
       return NULL; 

   for ( type=0; type<N_TYPES; type++ )
   {
       for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
       {
           if ( g_blk_ctrlr[ctrlr].chns[type].chan == chan )
               return &g_blk_ctrlr[ctrlr].chns[type];
       }
   }
   DBG( ERR, ( HEAD_F CHAN_HF "invalid chan ..." _LF_, HEAD, CHAN_H( chan )));
   return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * returns ctrlr index is assigned to chan
\*-------------------------------------------------------------------------------------*/
int blk_get_ctrlr_id_by_chan( int chan )
{
   unsigned int ctrlr, type;

   for ( type=0; type<N_TYPES; type++ )
   {
       for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
       {
           if ( g_blk_ctrlr[ctrlr].chns[type].chan == chan )
           {
               DBG( TRC, ( HEAD_F CHAN_HF "controller: %u" _LF_, HEAD, CHAN_H( chan ), ctrlr ));
               return ( int ) ctrlr;
           }
       }
   }
   DBG( ERR, ( HEAD_F CHAN_HF "invalid chan ..." _LF_, HEAD, CHAN_H( chan )));
   return -1;
}
/*-------------------------------------------------------------------------------------*\
 * returns pointer to first channel which vip channel is not configured
 *  or NULL if none
\*-------------------------------------------------------------------------------------*/
vchn_ctrl_t *blk_get_vchn_unconfg( void )
{
    vchn_ctrl_t *p_vchn;
    unsigned ctrlr;

    for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
    {
        p_vchn = g_blk_ctrlr[ctrlr].chns[TYPE_D].p_vchn_ctrl; 
        if ( NULL == p_vchn )
            continue;
        if ( E_NONE != p_vchn->config_event )
        {
            return p_vchn;
        }
        /* if ( p_vchn->state == VCHN_S_LT_S_INITIAL || p_vchn->state == VCHN_S_LT_T_INITIAL ) */
            /* return p_vchn; */
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * returns pointer to vchn control struct with addr if any, else NULL
\*-------------------------------------------------------------------------------------*/
vchn_ctrl_t *blk_get_vchn_by_addr( vchn_addr_t *p_addr )
{
    int ctrlr, type;
    vchn_addr_t *p_addr_vchn;

    if ( _ASSERT( NULL != p_addr ))
        return NULL;

    /* DBG( TRC, ( HEAD_F "vip: %d, chn: %d, type: %d" _LF_, HEAD, p_addr->vip, p_addr->chn, p_addr->type ));    */

    type = p_addr->type;

    if ( _ASSERT( type >= 0 && type < N_TYPES ))
        return NULL;
    
    for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
    {
        if ( NULL != g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl )
        {
            p_addr_vchn = &g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl->addr;
            /* DBG( TRC, ( HEAD_F "... chn: %d" _LF_, HEAD, p_addr_vchn->chn ));    */
            if ( p_addr->vip == p_addr_vchn->vip && 
                 p_addr->chn == p_addr_vchn->chn && 
                 p_addr->type == p_addr_vchn->type ) 
            {
                return g_blk_ctrlr[ctrlr].chns[type].p_vchn_ctrl;
            }
        }
    }
    DBG( ERR, ( HEAD_F "not found" _LF_, HEAD ));   
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * returns pointer to vchn control struct with addr if any, else NULL
\*-------------------------------------------------------------------------------------*/
hchn_ctrl_t *blk_get_hchn_by_chn( unsigned hdlc_chn )
{
    int ctrlr, type;

    for ( type=0; type<N_TYPES; type++ )
    {
        for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
        {
            if ( NULL != g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl )
            {
                if ( g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl->chn == hdlc_chn )
                    return g_blk_ctrlr[ctrlr].chns[type].p_hchn_ctrl;
            }
        }
    }
    DBG( ERR, ( HEAD_F "not found" _LF_, HEAD ));   
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * chan D is assigned to an blk channel
 * activation procedure is triggered
\*-------------------------------------------------------------------------------------*/
void dchn_act_req(int chan ) 
{
    struct _blockhandler *pblk = &BlockLayer;
    blk_chn_t *p_blk_chn;

    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
    {
        DBG( ERR, ( HEAD_F CHAN_HF "invalid"_LF_, HEAD, CHAN_H( chan )));
        return ;
    }
    /* first blk chans are assigned to all D-channels */ 
    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;
    if ( BLK_CHN_S_ACTIVATED == p_blk_chn->state )
    {
        pblk->E1_OpenReadyFunc( DChanToBChan( chan ));
    }
    vchn_act_req( p_blk_chn->p_vchn_ctrl );

    DBG( INF, ( HEAD_F CHAN_HF" done."_LF_, HEAD, CHAN_H( chan )));
}
/*-------------------------------------------------------------------------------------*\
 * chan D is assigned to an blk channel
 * activation procedure is triggered
\*-------------------------------------------------------------------------------------*/
void dchn_act_ind( blk_chn_t *p_blk_chn ) 
{
    struct _blockhandler *pblk = &BlockLayer;
    int chan; 
    
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;
    chan = p_blk_chn->chan;
    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
        return ;
    if ( BLK_CHN_S_ACTIVATED != p_blk_chn->state )
    { 
        p_blk_chn->state = BLK_CHN_S_ACTIVATED;
        pblk->E1_OpenReadyFunc( DChanToBChan( chan ));
    }
    DBG( INF, ( HEAD_F CHAN_HF" done."_LF_, HEAD, CHAN_H( p_blk_chn->chan )));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dchn_deact_req( int chan  ) 
{
    struct _blockhandler *pblk = &BlockLayer;
    blk_chn_t *p_blk_chn;

    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
        return ;
    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;
    if ( BLK_CHN_S_DEACTIVATED == p_blk_chn->state )
    { 
        pblk->E1_CloseReadyFunc( DChanToBChan( chan ));
    }
    vchn_deact_req( p_blk_chn->p_vchn_ctrl );

    DBG( INF, ( HEAD_F CHAN_HF" done."_LF_, HEAD, CHAN_H( chan )));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dchn_deact_ind( blk_chn_t *p_blk_chn ) 
{
    struct _blockhandler *pblk = &BlockLayer;
    int chan; 
    
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;

    chan = p_blk_chn->chan;

    DBG( INF, ( HEAD_F CHAN_HF" done."_LF_, HEAD, CHAN_H( chan )));

    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
        return ;
    if ( _ASSERT( NULL != pblk->E1_CloseReadyFunc ))
        return ;
    /* always ultra */ 
    pblk->E1_CloseReadyFunc( DChanToBChan( chan ));
    p_blk_chn->state = BLK_CHN_S_DEACTIVATED;
}
/*-------------------------------------------------------------------------------------*\
 * starts request of tx data from E1, until available all data is fetched 
\*-------------------------------------------------------------------------------------*/
void dchn_trigger_tx( int chan )
{
    blk_chn_t *p_blk_chn;

    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
        return ;
    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;
#if defined(_USE_ISDN_PASS_THROUGH_)
    if ( _ASSERT( NULL != p_blk_chn->p_parent ))
        return ;
    if ( NULL != p_blk_chn->p_parent->p_pass_through_dst_ctrlr )
    {
        DBG( TRC, ( HEAD_F "controller %d is bypassed"_LF_, HEAD, 
            p_blk_chn->p_parent->ctrlr ));
        return ;
    }
#endif
    if ( BLK_CHN_S_ACTIVATED != p_blk_chn->state )
    { /* nothing to do */ 
        DBG( WRN, ( HEAD_F CHAN_HF" is not activated ..."_LF_, HEAD, CHAN_H( chan )));
        return ;
    }
    hdlc_trigger_tx( p_blk_chn->p_hchn_ctrl );
}

/*-------------------------------------------------------------------------------------*\
 * Flush Tx 
\*-------------------------------------------------------------------------------------*/
void dchn_flush_tx( int chan )
{
    blk_chn_t *p_blk_chn;

    if ( _ASSERT( CHAN_IS_DCHAN( chan )))
        return ;
    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return ;
#if defined(_USE_ISDN_PASS_THROUGH_)
    if ( _ASSERT( NULL != p_blk_chn->p_parent ))
        return ;
    if ( NULL != p_blk_chn->p_parent->p_pass_through_dst_ctrlr )
    {
        DBG( TRC, ( HEAD_F "controller %d is bypassed"_LF_, HEAD, 
            p_blk_chn->p_parent->ctrlr ));
        return ;
    }
#endif
    /*--- if ( BLK_CHN_S_ACTIVATED != p_blk_chn->state ) ---*/
    /*--- { ---*/ /* nothing to do */ 
        /*--- DBG( WRN, ( HEAD_F CHAN_HF" is not activated ..."_LF_, HEAD, CHAN_H( chan ))); ---*/
        /*--- return ; ---*/
    /*--- } ---*/
	hchn_flush_tx(p_blk_chn->p_hchn_ctrl);
}

/*-------------------------------------------------------------------------------------*\
 * bidirectional connection isdn B-channel and PCM channel
\*-------------------------------------------------------------------------------------*/
int blk_act_conn( unsigned int chan )
{
    unsigned char src_unit, dst_unit;
    unsigned char src_ts, dst_ts;
    blk_chn_t *p_blk_chn;
    int conn_id;

    DBG( TRC, ( HEAD_F "chan: %#x" _LF_, HEAD, 
                chan ));

    if ( chan >= CHAN_B_VOIP_FIRST )
    {
        DBG( TRC, ( HEAD_F "chan: %#x is not ISDN channel, ignored" _LF_, HEAD, chan ));
        return TRUE;
    }
    if ( _ASSERT( NULL != ( p_blk_chn = blk_get_blk_chn_by_chan( chan ))))
        return CONN_ID_INVALID;
    src_unit = p_blk_chn->addr.unit;
    src_ts = p_blk_chn->addr.timeslots[_TX_];

    if ( _ASSERT( src_unit == UNIT_IOM_2000 ))
        return FALSE;
    dst_unit = UNIT_PCM;
    dst_ts = p_blk_chn->pcm_slot;

    if ( _ASSERT( CONN_ID_INVALID == p_blk_chn->conn_ids[0] && 
                  CONN_ID_INVALID == p_blk_chn->conn_ids[1] ))
    {
       DBG( ERR, ( HEAD_F "chan: %#x (%d/%d)" _LF_, HEAD, chan, 
            p_blk_chn->conn_ids[0], 
            p_blk_chn->conn_ids[1] ));
       return FALSE; 
    }

    conn_id = conn_id_alloc( p_blk_chn );
    if ( _ASSERT( conn_id != CONN_ID_INVALID ))
        return FALSE;
    p_blk_chn->conn_ids[0] = delic_cmd_conn( conn_id, src_unit, src_ts, dst_unit, dst_ts );
    if ( CONN_ID_INVALID == p_blk_chn->conn_ids[0] )
    {
        conn_id_free( conn_id );
        return FALSE;
    }
    /* andere Richtung ... */ 
    conn_id = conn_id_alloc( p_blk_chn );
    if ( _ASSERT( conn_id != CONN_ID_INVALID ))
        return FALSE;
    p_blk_chn->conn_ids[1] = delic_cmd_conn( conn_id, dst_unit, dst_ts, src_unit, src_ts );
    if ( CONN_ID_INVALID == p_blk_chn->conn_ids[1] )
    {
        conn_id_free( conn_id );
        return FALSE;
    }
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * release connection isdn B-channel and PCM channel
\*-------------------------------------------------------------------------------------*/
int blk_act_disconn( unsigned int chan )
{
    blk_chn_t *p_blk_chn;
    int res = TRUE;

    DBG( TRC, ( HEAD_F "chan: %#x" _LF_, HEAD, chan ));

    if ( chan >= CHAN_B_VOIP_FIRST )
    {
        DBG( TRC, ( HEAD_F "chan: %#x ignored" _LF_, HEAD, chan ));
        return FALSE;
    }

    if ( _ASSERT( NULL != ( p_blk_chn = blk_get_blk_chn_by_chan( chan ))))
        return CONN_ID_INVALID;

    if ( CONN_ID_INVALID != p_blk_chn->conn_ids[0] )
    {
        if (  CONN_ID_INVALID == delic_cmd_disconn( p_blk_chn->conn_ids[0] ))
            res = FALSE;
        conn_id_free( p_blk_chn->conn_ids[0] );
    }
    if ( CONN_ID_INVALID != p_blk_chn->conn_ids[1] )
    {
        if ( CONN_ID_INVALID == delic_cmd_disconn( p_blk_chn->conn_ids[1] ))
            res = FALSE;
        conn_id_free( p_blk_chn->conn_ids[1] );
    }
    p_blk_chn->conn_ids[0] = CONN_ID_INVALID;
    p_blk_chn->conn_ids[1] = CONN_ID_INVALID;

    return res;
}

#if defined(_USE_ISDN_PASS_THROUGH_)
/*  
 * bypass isdn TE <-> NT
 * =======================
 * 1. the D/B1/B2 channels are connected via DELIC switch cmd
 * 2. the layer 1 state machine is short circuit, no req and ind from/to upper layers, 
 *    but activation/deactivation from corresponding channel
 *
 * blk_ctrl is bypassed if p_pass_through_dst_ctrlr != NULL
 */ 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void blk_isdn_pass_through_reset( void )
{
    int i, type;
    
    for ( i=0; i<N_S0_CTRLR; i++ )
    {
        g_blk_ctrlr[i].p_pass_through_dst_ctrlr = NULL;
        for ( type=0; type<N_TYPES; type++ )
            g_blk_ctrlr[i].chns[type].pass_through_conn_id = CONN_ID_INVALID;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int blk_is_pass_throughed( int chan )
{
    int i, type;

    for ( i=0; i<N_S0_CTRLR; i++ )
    {
        for ( type=0; type<N_TYPES; type++ )
        {
            if ( g_blk_ctrlr[i].chns[type].chan == chan )
            {
                if ( g_blk_ctrlr[i].p_pass_through_dst_ctrlr != NULL )
                    return TRUE;
                else
                    return FALSE;
            }
        }
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * one TE controller is bypassed with corresponding NT controller in both directions
\*-------------------------------------------------------------------------------------*/
int blk_isdn_pass_through( int ctrlr_lt_s, int ctrlr_lt_t, int onoff )
{
    unsigned int i, type;
    unsigned char src_unit, dst_unit;
    unsigned char src_ts, dst_ts;
    int conn_id = CONN_ID_INVALID;
    blk_ctrlr_t *p_blk_ctrlr_src, *p_blk_ctrlr_dst;

    DBG( TRC, ( HEAD_F "TE ctrlr: %d, NT ctrlr: %d, %s" _LF_, HEAD, ctrlr_lt_t, ctrlr_lt_s, onoff == _ON_ ? "ON" : "OFF"));

    if ( _ASSERT(( ctrlr_lt_t >= CTRL_TE_0 ) && ( ctrlr_lt_t <= CTRL_TE_0 + N_TE_CTRLR )))
        return FALSE;
    if ( _ASSERT( ctrlr_lt_s >= CTRL_NT_0 && ctrlr_lt_s <= CTRL_NT_0 + N_NT_CTRLR ))
        return FALSE;

    /* TE -> NT */ 
    p_blk_ctrlr_src = &g_blk_ctrlr[ctrlr_lt_t];
    p_blk_ctrlr_dst = &g_blk_ctrlr[ctrlr_lt_s];
    i = 0;
    while ( i < 2 ) 
    {
        for ( type=0; type<N_TYPES; type++ )
        {
            if ( type == TYPE_D )  /* de/activate HDLC for this channel */ 
            {
                hchn_act_deact( p_blk_ctrlr_src->chns[type].p_hchn_ctrl, ! onoff );
            }
            /* disconnect ind to upper layer */ 
            /* BLK_Deactivate( DChanToBChan( p_blk_ctrlr_src->chns[type].chan )); */
            if ( onoff == _ON_ )
            {
                /* disconnect Timeslot connection */ 
                chan_release_connection( p_blk_ctrlr_src->chns[type].chan );

                src_unit = p_blk_ctrlr_src->chns[type].addr.unit;
                src_ts = p_blk_ctrlr_src->chns[type].addr.timeslots[_TX_];
                dst_unit = p_blk_ctrlr_dst->chns[type].addr.unit;
                dst_ts = p_blk_ctrlr_dst->chns[type].addr.timeslots[_RX_];
                
                EnterCritical( );
                if ( type == TYPE_D )
                { /* 2 Bit multi switching */
                    /* auf jeden Fall nach oben als abgebaut melden */ 
                    if ( _ASSERT( CONN_ID_INVALID != ( conn_id = delic_cmd_multi_switch_conn( src_unit, src_ts, dst_unit, dst_ts, 0, 0xc0 ))))
                    {
                        LeaveCritical( );
                        return FALSE;
                    }
                }
                else
                {
                    if ( _ASSERT( CONN_ID_INVALID != ( conn_id = conn_id_alloc( NULL ))))
                    {
                        LeaveCritical( );
                        return FALSE;
                    }
                    if ( _ASSERT( CONN_ID_INVALID != delic_cmd_conn( conn_id, src_unit, src_ts, dst_unit, dst_ts )))
                    {
                        LeaveCritical( );
                        delic_cmd_disconn( conn_id );
                        return FALSE;
                    }
                }
                /* vchn_act_req( p_blk_ctrlr_src->chns[TYPE_D].p_vchn_ctrl ); */
                p_blk_ctrlr_src->p_pass_through_dst_ctrlr = p_blk_ctrlr_dst;
                p_blk_ctrlr_src->chns[type].pass_through_conn_id = conn_id;
                LeaveCritical( );
            }
            else
            {
                EnterCritical( );
                conn_id = p_blk_ctrlr_src->chns[type].pass_through_conn_id;
                if ( _ASSERT( CONN_ID_INVALID != conn_id ))
                {
                    LeaveCritical( );
                    return FALSE;
                }
                if ( type == TYPE_D )  /* 2 Bit multi switching */ 
                    delic_cmd_multi_switch_disconn( conn_id );
                else
                {
                    delic_cmd_disconn( conn_id );
                    conn_id_free( conn_id );
                }

                p_blk_ctrlr_src->chns[type].pass_through_conn_id = CONN_ID_INVALID;
                p_blk_ctrlr_src->p_pass_through_dst_ctrlr = NULL;
                LeaveCritical( );
            }
        }
        /* NT -> TE */ 
        p_blk_ctrlr_src = &g_blk_ctrlr[ctrlr_lt_s];
        p_blk_ctrlr_dst = &g_blk_ctrlr[ctrlr_lt_t];
        i++;
    }
    vchn_restart( p_blk_ctrlr_dst->chns[TYPE_D].p_vchn_ctrl );
    vchn_restart( p_blk_ctrlr_src->chns[TYPE_D].p_vchn_ctrl );
    DBG( TRC, ( HEAD_F "done" _LF_, HEAD ));

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void D2L_NT_TE_PassThru( unsigned int DChan, unsigned long Mode )
{
    ctrlr_mode_t ctrlr_mode;
    int ctrlr, ctrlr_lt_s, ctrlr_lt_t, onoff;

    DBG( TRC, ( HEAD_F "DChan: %#x" _LF_, HEAD, ( unsigned char ) DChan ));

    if ( _ASSERT( ChM_IsDChan( DChan )))
        return ;
    ctrlr = blk_get_ctrlr_id_by_chan( ChM_GetChannelNr( DChan ) + CHAN_D_FIRST );
    if ( _ASSERT( ctrlr != -1 ))
        return ;
    /* get the co-controller */ 
    ctrlr_mode = blk_get_ctrlr_mode( ctrlr );
    if ( ctrlr_mode == CTRLR_MODE_LT_T )
    {
        ctrlr_lt_t = ctrlr;
        ctrlr_lt_s = CTRL_NT_0 + ( ctrlr_lt_t - CTRL_TE_0 );
    }
    else
    {
        ctrlr_lt_s = ctrlr;
        ctrlr_lt_t = CTRL_TE_0 + ( ctrlr_lt_s - CTRL_NT_0 );
    }
    onoff = Mode ? _ON_ : _OFF_;
    blk_isdn_pass_through( ctrlr_lt_s, ctrlr_lt_t, onoff );
}
#else 
void D2L_NT_TE_PassThru( unsigned int DChan, unsigned long Mode )
{
    DBG( TRC, ( HEAD_F "Error: is not supported by BLK" _LF_, HEAD ));
}
#endif
/*-------------------------------------------------------------------------------------*\
 * Zuordnung zwischen den logischen Kanälen der Block-Ebene (chans[3])
 * und den Kanal-Nr. am VIP (vchn)
 * ( ctrlr-Nummer ist für ISDN-Controller identisch mit VIP-channel-no --> aber darauf
 * wird hier nicht Bezug genommen)
 * blk_ctrlr_t->blk_ctrlr_t[TYPE_D].vchn_ctrl_t.vchn_addr_t.chn --> VIP-channel Nummer
 * blk_ctrlr_t->blk_ctrlr_t[3].chan                             --> logical channel numbers
\*-------------------------------------------------------------------------------------*/
void blk_map_vchns( blk_chan_vchn_ref_t *p_ref )
{
    blk_ctrlr_t *p_blk_ctrlr;
    int i, type;

    for ( i=0; i<N_S0_CTRLR; i++ )
    { /* find ctrlr with */
        p_blk_ctrlr = blk_get_ctrlr( i );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return ;
        EnterCritical( );
        p_blk_ctrlr->chns[TYPE_D].p_vchn_ctrl->addr.chn = p_ref[i].vchn ;
        /* set vip channel power down mode */ 
        p_blk_ctrlr->chns[TYPE_D].p_vchn_ctrl->ticcmr.PDOWN = p_ref[i].power_mode == VCHN_POWER_DOWN ? 1 : 0;
        for ( type=0; type<N_TYPES; type++ )
            p_blk_ctrlr->chns[type].chan = p_ref[i].chans[type] ;
        LeaveCritical( );

        DBG( INF, ( HEAD_F "ctrlr: %d, vchn: %d, chns: %d/%d/%d " _LF_, 
                    HEAD,
                    i,
                    p_ref[i].vchn, 
                    p_ref[i].chans[0], p_ref[i].chans[1], p_ref[i].chans[2] )); 
    }
}
#if defined(_USE_TEST_MODES_)
#if defined( _USE_IMPUSLE_GEN_ )
impulse_gen_t *gp_impulse_gen = NULL;
#endif
/*-------------------------------------------------------------------------------------*\
 * timeout of testmode
\*-------------------------------------------------------------------------------------*/
static void timer_test_mode_hdlr( unsigned long p_blk_ctrlr ) 
{
    if ( _ASSERT( p_blk_ctrlr != 0 ))
        return ;
    DBG( TRC, ( HEAD_F "test mode: %d" _LF_, HEAD, (( blk_ctrlr_t * ) p_blk_ctrlr)->test_mode ));
    g_timer_test_mode.expires = 0;
    del_timer( &g_timer_test_mode );

#if defined( _USE_IMPUSLE_GEN_ )
    impulse_gen_stop( gp_impulse_gen );
    gp_impulse_gen = NULL;
#endif
    tone_detect_stop( 0 );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void test_tone_detect_hdlr( int detect_chn, int found )
{
    DBG( INF, ( HEAD_F "detect_chn: %d, found: %s" _LF_, HEAD, detect_chn, found ? "yes" : "no" ));
    if ( 0 != g_timer_test_mode.expires )
    {
        g_timer_test_mode.expires = 0;
        del_timer( &g_timer_test_mode );
    }
#if defined( _USE_IMPUSLE_GEN_ ) && 0
    if ( NULL == gp_impulse_gen )
    {
        impulse_gen_stop( gp_impulse_gen );
        gp_impulse_gen = NULL;
    }
#endif
    tone_detect_stop( 0 );
}

#define _USE_PCM_LOOP_ 
/* -B1 of vchn 4 is connected to PCM TS 32 TX -> this is looped back 
                           on the same port and than detected on PCM TS 32 RX
                           -ergebnis: 400 und 425 Hz damit ja, direkt nicht */

/*-------------------------------------------------------------------------------------*\
 * to switch off any test mode: TEST_MODE_NO, if test mode is yet active -> implicit deactivation 
 * dchn: D-channel of controller which is to be set in testmode ...
 * 
\*-------------------------------------------------------------------------------------*/
void blk_set_test_mode( int dchn, int test_mode )
{
    blk_ctrlr_t *p_blk_ctrlr = NULL;
    blk_chn_t *p_blk_chn_B1;
    ctrlr_mode_t mode;
    vchn_ctrl_t *p_vchn;
    int ctrlr, i, src_ts, dst_ts, tmp_ts, conn_id, type;
    delic_tone_detect_params_t tone_params;

    DBG( WRN, ( HEAD_F "D-channel: %#x, test mode: %d" _LF_, HEAD, dchn, test_mode ));

    /* translate controller to blk  */ 
    for ( ctrlr=0; ctrlr<N_S0_CTRLR; ctrlr++ )
    {
        if ( DChanToBChan( g_blk_ctrlr[ctrlr].chns[TYPE_D].chan ) == dchn )
        {
            p_blk_ctrlr = &g_blk_ctrlr[ctrlr];
            break;
        }
    }
    if ( _ASSERT( NULL != p_blk_ctrlr ))
        return ;
    if ( _ASSERT( UNIT_IOM_2000 == p_blk_ctrlr->addr.unit ))
        return ;
    
    mode = p_blk_ctrlr->mode;

    p_vchn = p_blk_ctrlr->chns[TYPE_D].p_vchn_ctrl;
    if ( _ASSERT( NULL != p_vchn ))
        return ;

    if ( test_mode == p_blk_ctrlr->test_mode )
    {
        DBG( WRN, ( HEAD_F "already set ..." _LF_, HEAD ));
        return ;
    }
    /* switch off implicitly */ 
    if ( test_mode != TEST_MODE_NO && p_blk_ctrlr->test_mode != TEST_MODE_NO )
        blk_set_test_mode( dchn, TEST_MODE_NO );
    p_blk_chn_B1 = &p_blk_ctrlr->chns[TYPE_B1];
        
    switch ( test_mode )
    {
        case TEST_MODE_VIP_LOOP_INT:   /* test loop in VIP, internal */ 
            break;
        case TEST_MODE_VIP_LOOP_EXT:   /* test loop in VIP, external */
            if ( mode == CTRLR_MODE_LT_T )
            {
                DBG( WRN, ( HEAD_F "not implemented ..." _LF_, HEAD ));
                return ;
                p_vchn->ticcmr.TX_EN = 0;   
                p_vchn->ticcmr.LOOP = 1;
                p_vchn->ticcmr.EXLP = 0;    
            }
            else if ( mode == CTRLR_MODE_LT_S_PP || CTRLR_MODE_LT_S_SP == mode )
            {
                p_vchn->ticcmr.TX_EN = 0;   
                p_vchn->ticcmr.LOOP = 1;
                p_vchn->ticcmr.EXLP = 0;    
            }
            else 
                _ASSERT( 0 );

            if ( _ASSERT( E_NONE == p_vchn->config_event ))
                return ;
            p_vchn->config_event = E_VIP_EXT_LOOP;
            vchn_send_config( p_vchn );

#if defined( _USE_IMPUSLE_GEN_ )
            gp_impulse_gen = impulse_gen_start( p_blk_chn_B1->chan, TEL_TONE_425, 1000, 1000, -1 );
#else
            /* switch 425 Hz to B1 channel of VIP and wait for detection  */ 
            tone_switch( p_vchn->p_parent->p_parent->chns[TYPE_B1].chan, TEL_TONE_425 );
#endif
            tone_params.cf = 0x78ef;    /* center freq.: 425 Hz */ 
            tone_params.bw = 0x9ad;     /* 100 Hz bandwidth */ 
            tone_params.lim = 0x20;     /* -60 dB noise limit */ 
            tone_params.level = 0xccc;  /* inband detection level: -40 dB */ 
            tone_params.delta = 0x4026; /* 6 dB difference inband/outband */ 
            tone_params.rtim = 100;     /* tone recognition time in 8 ms */ 
            tone_params.rbrk = 10;      /* tone recognition break time in ms */ 
            tone_params.etim = 100;     /* tone end time in 8 ms, time for tone to considered to be ended */ 
            tone_params.ebrk = 10;       /* tone end break time in ms, time of tone which is max. ignored */ 
            tone_params.in_addr =  TRANSIU_RECEIVE_DATA_BUFFER + p_blk_chn_B1->addr.timeslots[_RX_];

            tone_detect_start( 0, &tone_params, 0, test_tone_detect_hdlr );  /* wait forever */ 

            g_timer_test_mode.expires = EXPIRE_JIFFIES( TIMEOUT_TEST_MODE_MS );
            g_timer_test_mode.data = ( unsigned long ) p_blk_ctrlr;
            add_timer( &g_timer_test_mode );
            /* FIXME: ticcmr wieder herstellen ... */ 
            break;
        case TEST_MODE_EXT_LOOP:  /* rx back to tx , always active */ 
            if ( mode == CTRLR_MODE_LT_T )
                p_vchn->dst_state = VCHN_S_LT_T_ACTIVATED;
            else if ( mode == CTRLR_MODE_LT_S_PP || CTRLR_MODE_LT_S_SP == mode )
                p_vchn->dst_state = VCHN_S_LT_S_ACTIVATED;
            else 
                _ASSERT( 0 );
            /* loop both B-Channels */
            for ( type=TYPE_B1; type<N_TYPES; type++ )
            {
                src_ts = p_blk_ctrlr->chns[type].addr.timeslots[_TX_];
                dst_ts = p_blk_ctrlr->chns[type].addr.timeslots[_RX_];
                for ( i=0; i<2; i++ )
                {
                    if ( _ASSERT( CONN_ID_INVALID != ( conn_id = conn_id_alloc( NULL ))))
                    {
                        p_blk_ctrlr->test_mode = TEST_MODE_NO;
                        return ;
                    }
                    p_blk_ctrlr->chns[type].conn_ids[i] = conn_id;
                    if ( _ASSERT( CONN_ID_INVALID != delic_cmd_conn( conn_id, UNIT_IOM_2000, src_ts, UNIT_IOM_2000, dst_ts )))
                    {
                        p_blk_ctrlr->test_mode = TEST_MODE_NO;
                        return ;
                    }
                    tmp_ts = src_ts;
                    src_ts = dst_ts;
                    dst_ts = tmp_ts;
                }
            }
            break;
        case TEST_MODE_TM_2:  /* rx back to tx , always active */ 
            p_vchn->pf_state_machine( p_vchn, E_TM_2 );
            break;
        case TEST_MODE_TONE_DETECT:
            tone_params.cf = 0x78ef;    /* center freq.: 425 Hz */ 
            /* tone_params.cf = 0x7816;    [+ center freq.: 450 Hz +]  */
            /* tone_params.cf = 0x79BC;       [+ center freq.: 400 Hz +]  */
            tone_params.bw = 0x9ad;     /* 100 Hz bandwidth */ 
            tone_params.lim = 0x20;     /* -60 dB noise limit */ 
            /* tone_params.lim = 0x147;     [+ -40 dB noise limit +]  */
            tone_params.level = 0xccc;  /* inband detection level: -40 dB */ 
            tone_params.delta = 0x4026; /* 6 dB difference inband/outband */ 
            tone_params.rtim = 10;     /* tone recognition time in 8 ms */ 
            tone_params.rbrk = 10;      /* tone recognition break time in ms */ 
            tone_params.etim = 10;     /* tone end time in 8 ms, time for tone to considered to be ended */ 
            tone_params.ebrk = 10;       /* tone end break time in ms, time of tone which is max. ignored */ 

#if defined(_USE_PCM_LOOP_)
            tone_params.in_addr =  PCMU_RECEIVE_DATA_BUFFER + 32;
#else
            tone_params.in_addr =  TRANSIU_RECEIVE_DATA_BUFFER + p_blk_chn_B1->addr.timeslots[_RX_];
#endif
            tone_detect_start( 0, &tone_params, 0, test_tone_detect_hdlr );  /* wait forever */ 

#if defined(_USE_PCM_LOOP_)
            conn_id = conn_id_alloc( NULL );
            if ( _ASSERT( CONN_ID_INVALID != conn_id ))
                return ;
            delic_cmd_conn( conn_id, UNIT_IOM_2000, 16, UNIT_PCM, 32 );
#endif
            /* g_timer_test_mode.expires = EXPIRE_JIFFIES( TIMEOUT_TEST_MODE_MS ); */
            /* g_timer_test_mode.data = ( unsigned long ) p_blk_ctrlr; */
            /* add_timer( &g_timer_test_mode ); */
            break;
        case TEST_MODE_NO:
            switch ( p_blk_ctrlr->test_mode )
            {
                case TEST_MODE_EXT_LOOP: 
                    for ( type=TYPE_B1; type<N_TYPES; type++ )
                    {
                        for ( i=0; i<2; i++ )
                        {
                            if ( CONN_ID_INVALID != p_blk_ctrlr->chns[type].conn_ids[i] )
                            {
                                delic_cmd_disconn( p_blk_ctrlr->chns[type].conn_ids[i] );
                                conn_id_free( p_blk_ctrlr->chns[type].conn_ids[i] );
                                p_blk_ctrlr->chns[type].conn_ids[i] = CONN_ID_INVALID; 
                            }
                        }
                    }
                    break;
                case TEST_MODE_VIP_LOOP_INT: 
                case TEST_MODE_VIP_LOOP_EXT: 
                    p_vchn->ticcmr.LOOP = 0;
                    p_vchn->ticcmr.EXLP = 0;    
                    if ( _ASSERT( E_NONE == p_vchn->config_event ))
                        return ;
                    p_vchn->config_event = E_SEND_VCHN_CONFIG;
                    vchn_send_config( p_vchn );
                    break;
                case TEST_MODE_TONE_DETECT: 
                    tone_detect_stop( 0 );  /* wait forever */ 
                    break;
                case TEST_MODE_TM_2: 
                    p_vchn->pf_state_machine( p_vchn, E_ACT_REQ );
                    break;
                default:
                    DBG( ERR, ( HEAD_F "not handled testmode: %d" _LF_, HEAD, p_blk_ctrlr->test_mode ));
                    break;
            }
            break;
        default:
            p_blk_ctrlr->test_mode = TEST_MODE_NO;
            DBG( ERR, ( HEAD_F "test mode: %d not supported" _LF_, HEAD, test_mode  )); 
    }
    p_blk_ctrlr->test_mode = test_mode;
    DBG( TRC, ( HEAD_F "test mode set to: %d" _LF_, HEAD, test_mode  )); 
}
#endif
#if defined( _USE_DELIC_MOH_ )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int moh_onoff( int chan, int onoff )
{
    blk_chn_t *p_blk_chn;
    unsigned short out_addr;

    DBG( TRC, ( HEAD_F "music on hold chan: %#x, %s" _LF_, HEAD, ( unsigned char ) chan, onoff ? "ON" : "OFF" )); 
    
    p_blk_chn = blk_get_blk_chn_by_chan( chan );
    if ( _ASSERT( NULL != p_blk_chn ))
        return FALSE;
    out_addr = delic_get_subscr_addr( _TX_, p_blk_chn );
    return delic_cmd_moh( onoff, out_addr, ATT_3_dB, MOH_SPEED_MODERATO );
}
#endif /* defined(_USE_DELIC_MOH_) */ 

#if defined(PROCFS_PRINT_IOM_2000_STAT)
/*-------------------------------------------------------------------------------------*\
 * returns status string of all controllers
\*-------------------------------------------------------------------------------------*/
int snprint_ctrlrs_info( char *str, int len )
{
    int ctrlr, n, n_written=0, available=len;
    char *p_str=str;
    if ( _ASSERT( NULL != str && len > 0 ))
        return 0;
    /* pass through, vip-state, lost syncs,  */
    for ( ctrlr=0; ctrlr<N_S0_CTRLR; ctrlr++ )
    {
        blk_ctrlr_t *p_blk_ctrlr = blk_get_ctrlr( ctrlr );
        if ( _ASSERT( NULL != p_blk_ctrlr ))
            return 0;
        n = snprintf( p_str, available, "isdn-ctrlr %d: passth.=%s, chans %#x/%02d/%02d, %s\n", ctrlr,
                NULL == p_blk_ctrlr->p_pass_through_dst_ctrlr ? "off" : "on", 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_D].chan, 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_B1].chan, 
                ( unsigned char ) p_blk_ctrlr->chns[TYPE_B2].chan,
                vip_get_status( NULL, p_blk_ctrlr->chns[TYPE_D].p_vchn_ctrl ));
        available-=n>=available?available:n;
        p_str+=n>=available?available:n;
        n_written+=n>=available?available:n;
    }
    return n_written;
}
#endif
