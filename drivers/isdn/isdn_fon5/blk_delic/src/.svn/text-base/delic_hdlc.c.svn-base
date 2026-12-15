/*-------------------------------------------------------------------------------------*\
 * handling of HDLC data 
 * =====================
 *
 * each hdlc channel has a control struct of type hchn_ctrl_t in g_blk_ctrlr
 * 
 *
 * 
\*-------------------------------------------------------------------------------------*/
#include <linux/kernel.h>
#include <linux/spinlock.h>
#include <linux/time.h>
#include <linux/timer.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"
#include "delic.h"
#include "delic_queue.h"
#include "delic_hdlc.h"
#include "delic_vip.h"
#include "blk_gen.h"
#if defined(_USE_X31_D_)  /* X.31 Pakete vom Co-Controller senden */ 
#include "e1.h"
#include "trace.h"
#endif

#include "delic_debug.h"

WORD delic_get_subscr_addr( int dir/*_RX_|_TX_*/, blk_chn_t *p_chn );
static void hdlc_on_tx_ready( hchn_ctrl_t *p_hchn );

/*-------------------------------------------------------------------------------------*\
 * local function declarations
\*-------------------------------------------------------------------------------------*/
static BOOL hdlc_send( hchn_ctrl_t *p_hchn );

/*-------------------------------------------------------------------------------------*\
 *            RX                                      TX
 * p_buf  :   static ALLOC, never set to NULL         pointer to buffer from E1
 * n      :   buffer size                             size of block to send
 * n_rx_tx:   bytes received                          bytes already sent
 *
\*-------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL hbuf_is_free( hdlc_buf_t *p_hbuf )
{
     return p_hbuf->in_use == FALSE ;
}
/*-------------------------------------------------------------------------------------*\
 * buffer wird nicht zurückgesetzt wegen RX statischer Buffer
\*-------------------------------------------------------------------------------------*/
void hbuf_free( hdlc_buf_t *p_hbuf )
{
    if ( p_hbuf == NULL )
    {
        DBG( ERR, ( HEAD_F "NULL" _LF_, HEAD )); 
        return ;
    }
#if !defined(NDEBUG) && 0
    if ( p_hbuf->in_use )
        DBG( ERR, ( HEAD_F "{%s} n: %d, n_rx_tx: %d, %*B" _LF_, __func__, HEAD, 
                    p_hbuf->n, 
                    p_hbuf->n_rx_tx, 
                    p_hbuf->n - p_hbuf->n_rx_tx, 
                    p_hbuf->p_buf[p_hbuf->n_rx_tx] ));
#endif
    /* TX: number of bytes to send must be set */ 
    p_hbuf->n_rx_tx = 0;
    p_hbuf->in_use = 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hbuf_reserve( hdlc_buf_t *p_hbuf )
{
    if ( _ASSERT( 0 == p_hbuf->in_use ))
        return ;
    p_hbuf->in_use = 1;
}
/*-------------------------------------------------------------------------------------*\
 * RX: number of bytes yet free in buffer ...
 * TX: number of bytes yet to send
\*-------------------------------------------------------------------------------------*/
unsigned int hbuf_get_avail( hdlc_buf_t *p_hbuf )
{
    if ( hbuf_is_free( p_hbuf ))
        return 0;
    return p_hbuf->n - p_hbuf->n_rx_tx;
}
/*-------------------------------------------------------------------------------------*\
 * data is appended to buffer if space available 
\*-------------------------------------------------------------------------------------*/
unsigned int hbuf_append_data( hdlc_buf_t *p_hbuf, unsigned char *p_data, unsigned n )
{
    unsigned char *p_buf;
    if ( hbuf_is_free( p_hbuf ))
        hbuf_reserve( p_hbuf );
    if ( n > hbuf_get_avail( p_hbuf ))
        return 0;
    p_buf = &p_hbuf->p_buf[p_hbuf->n_rx_tx];
    EnterCritical(  );
    memcpy( p_buf, p_data, n  );
    p_hbuf->n_rx_tx += n;
    LeaveCritical( );
    return n;
}
/*-------------------------------------------------------------------------------------*\
 * globals 
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * deactivation on inactivity for NT mode 
 * activity is detected with means of sending/ receiving on these d-channels
\*-------------------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void hdlc_deact_timer_start( hchn_ctrl_t *p_hchn )
{
    blk_chn_t *p_blk_chn;
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    if ( _ASSERT( NULL != ( p_blk_chn = p_hchn->p_parent )))
        return ;
    if ( _ASSERT( NULL != ( p_blk_chn->p_parent )))
        return ;
    /* LT_S only  */ 
    if (( p_blk_chn->p_parent->mode & ( CTRLR_MODE_LT_S_PP | CTRLR_MODE_LT_S_SP )) == 0 )
        return ;
    vchn_deact_timer_start( p_blk_chn->p_vchn_ctrl );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void hdlc_deact_timer_stop( hchn_ctrl_t *p_hchn )
{
    blk_chn_t *p_blk_chn;
    
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    if ( _ASSERT( NULL != ( p_blk_chn = p_hchn->p_parent )))
        return ;
    if ( _ASSERT( NULL != ( p_blk_chn->p_parent )))
        return ;
    /* LT_S only  */ 
    if (( p_blk_chn->p_parent->mode & ( CTRLR_MODE_LT_S_PP | CTRLR_MODE_LT_S_SP )) == 0 )
        return ;
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    /* nur für NT */ 
    if (( p_hchn->p_parent->p_parent->mode & ( CTRLR_MODE_LT_S_PP | CTRLR_MODE_LT_S_SP )) == 0 )
        return ;
    vchn_deact_timer_stop( p_blk_chn->p_vchn_ctrl );
}
#if defined(_USE_X31_D_)  /* X.31 Pakete werden transparent zum Partner-S0 geroutet */ 
static hdlc_buf_t g_x31_bufs[N_X31_BUFFER];
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int x31_bufs_init( void )
{
    unsigned int i;
    /* X.31 Blöcke allozieren */ 
    for ( i=0; i<N_X31_BUFFER; i++ )
    {
        if ( _ASSERT( NULL != ( g_x31_bufs[i].p_buf = MALLOC( N_X31_BLOCK_SIZE ))))
            return FALSE;
        EnterCritical( );
        g_x31_bufs[i].n = 0;       
        g_x31_bufs[i].n_rx_tx = 0; 
        g_x31_bufs[i].in_use = 0; 
        LeaveCritical( );
    }
    DBG( TRC_INIT, ( HEAD_F "done. %d available" _LF_, HEAD, N_X31_BUFFER ));
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void x31_bufs_exit( void )
{
    unsigned int i;
    EnterCritical( );
    for ( i=0; i<N_X31_BUFFER; i++ )
    {
        g_x31_bufs[i].n = 0;       
        g_x31_bufs[i].n_rx_tx = 0; 
        g_x31_bufs[i].in_use = 0; 
        FREE( g_x31_bufs[i].p_buf );
        g_x31_bufs[i].p_buf = NULL;
    }
    DBG( TRC_INIT, ( HEAD_F "done" _LF_, HEAD ));
    LeaveCritical( );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline hdlc_buf_t *x31_alloc_buf( void )
{
    unsigned int i = 0;
    while ( i < N_X31_BUFFER )
    {
        if ( _ASSERT( NULL != g_x31_bufs[i].p_buf ))
            return NULL;
        EnterCritical( );
        if ( FALSE == g_x31_bufs[i].in_use )
        {
            g_x31_bufs[i].in_use = TRUE;
            g_x31_bufs[i].n_rx_tx = 0;   /* for sending: bytes yet sent */ 
            g_x31_bufs[i].n = 0;         /* bytes to send at all */ 
            LeaveCritical( );
            DBG( TRC_X31, ( HEAD_F "%d" _LF_, HEAD, i ));
            return &g_x31_bufs[i];
        }
        LeaveCritical( );
        i++;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline void x31_free_buf( hdlc_buf_t *p_hdlc_buf )
{
    DBG( TRC_X31, ( HEAD_F "" _LF_, HEAD ));
    EnterCritical( );
    p_hdlc_buf->in_use = FALSE;
    LeaveCritical( );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hchn_x31_init( hchn_ctrl_t *p_hchn )
{

    if ( _ASSERT( NULL != p_hchn ))
        return ;
    if ( _ASSERT( NULL != p_hchn->p_hchn_ctrl_x31 ))
        return ;

    DBG( TRC_INIT, ( HEAD_F "%d -> %d" _LF_, HEAD, p_hchn->chn, p_hchn->p_hchn_ctrl_x31->chn ));

    p_hchn->p_x31_queue = MALLOC( sizeof( dq_t ));
    if ( _ASSERT( NULL != p_hchn->p_x31_queue ))
        return ;
    EnterCritical( );
    if ( _ASSERT( 0 != Q_CREATE( p_hchn->p_x31_queue, N_X31_QUEUE_NODES )))
    {
        LeaveCritical( );
        return ;
    }
    LeaveCritical( );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hchn_x31_exit( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    DBG( TRC_INIT, ( HEAD_F "%d" _LF_, HEAD, p_hchn->chn ));
    p_hchn->p_hchn_ctrl_x31 = NULL;
    Q_EXIT( p_hchn->p_x31_queue );
    FREE( p_hchn->p_x31_queue );
    p_hchn->p_x31_queue = NULL;
}
/*-------------------------------------------------------------------------------------*\
 * X.31 Block in die Queue der Partnerinstanz einqueuen
\*-------------------------------------------------------------------------------------*/
int x31_enqueue( hchn_ctrl_t *p_hchn, unsigned char *p_buf, unsigned int n )
{
    hchn_ctrl_t *p_hchn_dst;
    hdlc_buf_t *p_hbuf;

    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;
    if ( _ASSERT( NULL != p_buf ))
        return FALSE;
    if ( _ASSERT( N_X31_BLOCK_SIZE >= n ))
        return FALSE;
    if ( 0 == n )
        return TRUE;
    p_hchn_dst = p_hchn->p_hchn_ctrl_x31;
    if ( _ASSERT( NULL != p_hchn_dst ))
        return FALSE;

    DBG( TRC_X31, ( HEAD_F "(%d->%d) " BPRINT_F _LF_, HEAD, 
                p_hchn->chn, p_hchn_dst->chn,
                BPRINT_A(( n < 3 ? n : 3 ), p_buf )));

    /* first get a free buffer to copy the data to  */ 
    p_hbuf = x31_alloc_buf( );
    if ( _ASSERT( NULL != p_hbuf ))
        return FALSE;
    memcpy( p_hbuf->p_buf, p_buf, n );
    p_hbuf->n = n;                   
    Q_ENQUEUE( p_hchn_dst->p_x31_queue, p_hbuf );  

    /* ... hier muss der Zielchannel aktiviert werden .... */
    dchn_act_req( p_hchn_dst->p_parent->chan );
    hdlc_trigger_tx( p_hchn_dst );

    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * returns pointer to data buffer if one, otherwise NULL
 * !! Freigabe des Buffers muss ausserhalb erfolgen ...
\*-------------------------------------------------------------------------------------*/
static hdlc_buf_t *x31_dequeue( hchn_ctrl_t *p_hchn )
{
    hdlc_buf_t *p_buf;
    
    if ( _ASSERT( NULL != p_hchn ))
        return NULL;
    p_buf = ( hdlc_buf_t * ) Q_DEQUEUE( p_hchn->p_x31_queue ); 
    if ( NULL == p_buf )
        return NULL;
    if ( _ASSERT( p_buf->in_use ))
        return NULL;
    DBG( TRC_X31, ( HEAD_F "(%d)" _LF_, HEAD, p_hchn->chn ));
    return p_buf;
}
#endif /* defined(_USE_X31_D_)  */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hchn_tx_ready_timer_hdlr( unsigned long _p_hchn )
{
    hchn_ctrl_t *p_hchn = ( hchn_ctrl_t * ) _p_hchn;
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    /* DBG( TRC_INIT, ( HEAD_F"(%d) "_LF_, HEAD, p_hchn->chn )); */
    printk( KERN_EMERG "{BLK: hchn_tx_ready_timer_hdlr} (%d) \n", p_hchn->chn );
    hdlc_on_tx_ready( p_hchn );
}
/*-------------------------------------------------------------------------------------*\
 * initialization of control struct of one channel
\*-------------------------------------------------------------------------------------*/
void hchn_init( hchn_ctrl_t *p_hchn, unsigned chn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    if ( _ASSERT( NULL != ( p_hchn->rx_buf.p_buf = MALLOC( HDLC_RX_BUF_SIZE ))))
        return ;

    p_hchn->state = HDLC_INITIAL;
    p_hchn->chn = chn;

    p_hchn->rx_buf.n = HDLC_RX_BUF_SIZE;   /* RX: contains buffer size */ 
    p_hchn->rx_buf.n_rx_tx = 0;            /* RX: counts received bytes */ 
    p_hchn->rx_buf.in_use = 0;            

    /* a pointer is handled from E1 */ 
    p_hchn->tx_buf.p_buf = NULL;            
    p_hchn->tx_buf.n = 0;                  /* TX: number of data in buf */ 
    p_hchn->tx_buf.n_rx_tx = 0;            /* TX: number of bytes already sent */ 
    p_hchn->tx_buf.in_use = 0; 

    p_hchn->chn_def = ( typeof( p_hchn->chn_def )) -1; 

#if defined(_USE_X31_D_)   /* kann erst initialisiert werden, wenn der blk_ctrlr init. ist */ 
    p_hchn->p_hchn_ctrl_x31 = NULL;
#endif

    init_timer( &p_hchn->tx_ready_timer );
    p_hchn->tx_ready_timer.expires = 0;  
    p_hchn->tx_ready_timer.data = ( unsigned long ) p_hchn;
    p_hchn->tx_ready_timer.function = hchn_tx_ready_timer_hdlr;
    spin_lock_init( &p_hchn->tx_lock );

    DBG( TRC_INIT, ( HEAD_F" done."_LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
 * write config. data to DELIC-HDLC registers
\*-------------------------------------------------------------------------------------*/
void hdlc_setup_delic( void )
{
    int type;
    unsigned int ctrlr;
    blk_ctrlr_t *p_ctrlr;

    for ( ctrlr=0; ctrlr<N_BLK_CTRLR; ctrlr++ )
    {
        if ( _ASSERT( NULL != ( p_ctrlr = blk_get_ctrlr( ctrlr ))))
            return ;
        type=TYPE_D;  
        {   /* if hchn control struct is setup ... */ 
            blk_chn_t *p_chn = &p_ctrlr->chns[type];
            if ( p_chn->p_hchn_ctrl )
            {
                if ( _ASSERT( NULL != p_chn->p_vchn_ctrl ))
                    return;
                
                p_chn->p_hchn_ctrl->chn_def = delic_setup_hdlc_chn( 
                        p_chn->p_hchn_ctrl->chn, 
                        delic_get_subscr_addr( _RX_, p_chn ), 
                        delic_get_subscr_addr( _TX_, p_chn ), 
                        p_ctrlr->mode );

                /* reset the hdlc channel */ 
                hchn_reset(  p_chn->p_hchn_ctrl );
            }
        }
    }
    DBG( INF, ( HEAD_F " done"_LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
 * initialization of one channel
\*-------------------------------------------------------------------------------------*/
void hchn_exit( hchn_ctrl_t *p_hchn )
{
    p_hchn->state = HDLC_INITIAL;
    p_hchn->chn = 0xff;

    if ( NULL == p_hchn )
        return ;

    hdlc_deact_ind( p_hchn );
    
    if ( _ASSERT( NULL != p_hchn->rx_buf.p_buf ))
        return ;
    FREE( p_hchn->rx_buf.p_buf );

    DBG( INF, ( HEAD_F" done."_LF_, HEAD ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hchn_reset( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    if ( _ASSERT( NULL != p_hchn->rx_buf.p_buf ))
        return ;

    DBG( TRC_INIT, ( HEAD_F HDLC_HF "reset" _LF_, HEAD, HDLC_H( p_hchn )));

    hbuf_free( &p_hchn->rx_buf );
    hbuf_free( &p_hchn->tx_buf );
    
    delic_cmd_hdlc_reset( p_hchn->chn );

    p_hchn->state = HDLC_DEACTIVATED;

    return ;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hchn_flush_tx( hchn_ctrl_t *p_hchn )
{
    struct _blk_chn *p_blk_chn;              /* reference to containing struct if any */ 
    vchn_ctrl_t     *p_vchn;    /* handling of vip channel control  */ 

    if ( _ASSERT( NULL != p_hchn ))
        return ;

    DBG( TRC_INIT, ( HEAD_F HDLC_HF "flush tx" _LF_, HEAD, HDLC_H( p_hchn )));

    p_blk_chn = p_hchn->p_parent;
    p_vchn = p_blk_chn->p_vchn_ctrl;

    printk( KERN_INFO "{BLK: hchn_flush_tx} chn: %d mode: %s\n",
                p_vchn->addr.chn,
                get_mode_str( p_vchn ));

    EnterCritical( );
    hbuf_free( &p_hchn->tx_buf );
    delic_cmd_hdlc_reset( p_hchn->chn );
    LeaveCritical( );

    /*--- SendDTraceMessage(DChanToBChan( p_hchn->p_parent->chan ), "TX Flush done", sizeof("TX Flush done")); ---*/ 
    return ;
}
/*-------------------------------------------------------------------------------------*\
 * activate/deactivate of one hdlc channel in channel definition array
\*-------------------------------------------------------------------------------------*/
void hchn_act_deact( hchn_ctrl_t *p_hchn, int onoff )
{
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    DBG( TRC, ( HEAD_F HDLC_HF "%s ..."_LF_, HEAD, HDLC_H( p_hchn ), onoff == _OFF_ ? "OFF" : "ON" ));
    if ( _ASSERT((( WORD ) -1 ) != p_hchn->chn_def ) )
        return ;
    EnterCritical( );
    if ( onoff == _OFF_ )
        hchn_reset( p_hchn );
    delic_hdlc_chn_act_deact( p_hchn->chn, p_hchn->chn_def, onoff );
    LeaveCritical( );
}
/*-------------------------------------------------------------------------------------*\
 * aborting of pending RX transaction ( specific to hdlc channel )
\*-------------------------------------------------------------------------------------*/
static void hdlc_abort_rx(  hchn_ctrl_t *p_hchn )
{
    struct _blockhandler *pblk = &BlockLayer;
    hdlc_buf_t *p_hdlc_buf;
    if ( _ASSERT( NULL != p_hchn ))
        return ;
    p_hdlc_buf = &p_hchn->rx_buf;

    if (( 0 == hbuf_is_free( p_hdlc_buf )) || ( HDLC_ACTIVATED != p_hchn->state ))
    {
        return ;
    }
    EnterCritical();
    pblk->E1_RxFunc( DChanToBChan( p_hchn->p_parent->chan ), p_hdlc_buf->p_buf, p_hdlc_buf->n_rx_tx, BLK_BS_ERROR );
    LeaveCritical();
    hbuf_free( p_hdlc_buf );
    DBG( INF, ( HEAD_F HDLC_HF " RX aborted"_LF_, HEAD, HDLC_H( p_hchn )));
}
/*-------------------------------------------------------------------------------------*\
 * causes: RX bit0..2, TX bit 4..6
\*-------------------------------------------------------------------------------------*/
static void hdlc_error( hchn_ctrl_t *p_hchn, WORD causes )
{
    unsigned tx_e, rx_e; 
    char *p_msg = NULL;

    if ( _ASSERT( NULL != p_hchn ))
        return ;

    tx_e = ( causes & 0x70 ) >> 4;
    rx_e = causes & 0x7;


    if ( HDLC_ERR_CAUSE_TX_UNDERRUN == tx_e )
    {
        printk( KERN_ERR "{hdlc_error} %s\n", "HDLC_ERR_CAUSE_TX_UNDERRUN" ); 
        hbuf_free( &p_hchn->tx_buf );
        hdlc_trigger_tx( p_hchn );  
    }
    if ( 0 == rx_e )
        return ;
    switch ( rx_e )
    {
        case HDLC_ERR_CAUSE_RX_ABORT:
            p_msg = "HDLC_ERR_CAUSE_RX_ABORT";
            break;
        case HDLC_ERR_CAUSE_RX_CRC:
            p_msg = "HDLC_ERR_CAUSE_RX_CRC";
            break;
        case HDLC_ERR_CAUSE_RX_NON_OCTET:
            p_msg = "HDLC_ERR_CAUSE_RX_NON_OCTET";
            break;
        case HDLC_ERR_CAUSE_RX_OVERFLOW:
            p_msg = "HDLC_ERR_CAUSE_RX_OVERFLOW";
            break;
        default:
            p_msg = "invalid error code";
            break;
    }
    if ( p_msg )
        printk( KERN_ERR "{hdlc_error} rx: %#x, %s\n", rx_e );
    hdlc_abort_rx( p_hchn );
}

unsigned long iflags;

/*-------------------------------------------------------------------------------------*\
 * p_hchn == NULL: all active hdlc channels are scanned for buffers to start to send
 * all other sending of data is done on recepetion of data indication
\*-------------------------------------------------------------------------------------*/
void hdlc_trigger_tx( hchn_ctrl_t *p_hchn )
{
    hdlc_buf_t *p_hdlc_buf;
    struct _blockhandler *pblk = &BlockLayer;
    
    if ( _ASSERT( NULL != p_hchn ))
        return ;

    p_hdlc_buf = &p_hchn->tx_buf;

    /* DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "in use: %d, n: %d, n_rx_tx: %d"_LF_, HEAD, HDLC_H( p_hchn ), */
    /*             p_hdlc_buf->in_use, */
    /*             p_hdlc_buf->n, */
    /*             p_hdlc_buf->n_rx_tx )); */

    if ( HDLC_ACTIVATED != p_hchn->state )
    {
        DBG( ERR, ( HEAD_F HDLC_HF "invalid state: %d"_LF_, HEAD, 
                    HDLC_H( p_hchn ), p_hchn->state ));
        return ;
    }
    if ( hbuf_is_free( p_hdlc_buf ))
    {   /* no tx sending pending */ 
        if ( _ASSERT( NULL != pblk->E1_TxFunc ))
            return ; 
        spin_lock_irqsave( &p_hchn->tx_lock, p_hchn->iflags );
        hbuf_reserve( p_hdlc_buf );
        EnterCritical();
        if ( 0 == pblk->E1_TxFunc( DChanToBChan( p_hchn->p_parent->chan ), &p_hdlc_buf->p_buf, &p_hdlc_buf->n ))
        {
            DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "nothing to send from E1"_LF_, HEAD, HDLC_H( p_hchn )));
            LeaveCritical();
            hbuf_free( p_hdlc_buf );
#if defined(_USE_X31_D_)  /* X.31 Pakete vom Co-Controller senden */ 
            p_hdlc_buf = x31_dequeue( p_hchn );
            if ( NULL != p_hdlc_buf )
            {   /* X.31 Buffer available  */ 
                E1_TXDATA IrqTxInfo;
                BCHAN BChan; 
                if ( _ASSERT( SAPI_X31 == (( p_hdlc_buf->p_buf[0] >> 2 ) & 0x3f )))
                    return ;
                p_hchn->tx_buf = *p_hdlc_buf;  /* Umkopieren der Daten ... */ 
                x31_free_buf( p_hdlc_buf );
#if 1 
               /* DTRACE */ 
                memset( &IrqTxInfo, 0, sizeof(IrqTxInfo));
                IrqTxInfo[0].Bufferlen = p_hchn->tx_buf.n; 
                IrqTxInfo[0].pBuffer = p_hchn->tx_buf.p_buf;
                BChan = DChanToBChan( p_hchn->p_parent->chan );
                TraceTxIRQ( BChan, IrqTxInfo);
#endif
                hdlc_send( p_hchn );
                return ;
            }
#endif
            spin_unlock_irqrestore( &p_hchn->tx_lock, p_hchn->iflags );
            return ;                   /* no data from BLK  */ 
        } else {
            LeaveCritical();
        }
        /* DBG_HDLC_BUF( TRC_HDLC_MSGS, "{hdlc_trigger_tx} got:", p_hchn, _TX_ ); */
        /* DBG( TRC, ( HEAD_F HDLC_HF "got %d bytes" _LF_, HEAD, HDLC_H( p_hchn ), p_hdlc_buf->n )); */
        hdlc_send( p_hchn );
    }
    else if ( 0 == p_hdlc_buf->n_rx_tx )  /* nothing sent yet, otherwise sending is triggered on rx */ 
    {
        DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "yet %d bytes available" _LF_, HEAD, HDLC_H( p_hchn ), p_hdlc_buf->n ));
        DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "sent: %d" _LF_, HEAD, HDLC_H( p_hchn ), p_hdlc_buf->n_rx_tx ));
        hdlc_send( p_hchn );
    }
    else
    {
        DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "sending already active"_LF_, HEAD, HDLC_H( p_hchn ))); 
    }
}
/*-------------------------------------------------------------------------------------*\
 * IND_HDLC_TRANSMIT_READY received --> 
 * return: number of bytes still to send, 0 if complete
\*-------------------------------------------------------------------------------------*/
static void hdlc_on_tx_ready( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return ;

    del_timer_sync( &p_hchn->tx_ready_timer );
	p_hchn->tx_ready_timer.expires = 0;

    spin_unlock_irqrestore( &p_hchn->tx_lock, p_hchn->iflags );

    /* DBG_HDLC_BUF( TRC_HDLC_MSGS, "hdlc_on_tx_ready", p_hchn, _TX_ ); */

    EnterCritical();
    if ( p_hchn->tx_buf.in_use )
    {
        if ( 0 == hbuf_get_avail( &p_hchn->tx_buf ))
        {  /* sending complete */ 
#if 0
            DBG( INF, ( HEAD_F HDLC_HF "(%d bytes) completely sent"_LF_, HEAD, 
                        HDLC_H( p_hchn ), 
                        p_hchn->tx_buf.n_rx_tx ));
#endif
            hbuf_free( &p_hchn->tx_buf );
            hdlc_trigger_tx( p_hchn );  /* get new data from E1 */ 
        }
        else
            hdlc_send( p_hchn );
    }
    LeaveCritical();

    return ;
}
/*-------------------------------------------------------------------------------------*\
 * handling of hdlc data indications
 *  every incomplete received frame is stored to g_hdlc_chns[hdlc_chn].p_rx_tbuf
 *  after received last bytes from frame -> write to RX_QUEUE and trigger next transport
 * return: 
\*-------------------------------------------------------------------------------------*/
void hdlc_ind_hdlr( mailbox_t *p_mb )
{
    struct _blockhandler *pblk = &BlockLayer;
    hchn_ctrl_t *p_hchn;
    WORD hdlc_chn, n;

    if ( _ASSERT( NULL != p_mb ))
        return ;

    hdlc_chn = p_mb->gen_data & 0x1f;

    /* DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "%s %#x" _LF_, HEAD, hdlc_chn, dbg_get_str( g_dbg_table_inds, p_mb->cmd ), p_mb->gen_data )); */

    p_hchn = blk_get_hchn_by_chn( hdlc_chn );
    if ( _ASSERT( NULL != p_hchn ))
        return ;

    switch ( p_mb->cmd )
    {
        case IND_HDLC_RECEIVE:
        case IND_HDLC_RECEIVE_CONTINUOUS:
            /* retrigger timer on reception of frames */ 
            hdlc_deact_timer_start( p_hchn );
                
            n = ( p_mb->gen_data & 0x3F00 ) >> 8;
            if ( _ASSERT( n == hbuf_append_data( 
                    &p_hchn->rx_buf, 
                    ( unsigned char * ) p_mb->data.data, 
                    n )))
            {
                return ;
            }
            if ( IND_HDLC_RECEIVE == p_mb->cmd )
            {   /* messg. complete ... */ 
                p_hchn->rx_buf.n_rx_tx -= 2;  /* DELIC delivers CRC */ 
#if defined(_USE_X31_D_)  /* X.31 Pakete werden transparent zum Partner-S0 geroutet */ 
                if ( SAPI_X31 == (( p_hchn->rx_buf.p_buf[0] >> 2 ) & 0x3f ))
                {  /* copy data to x31 queue of coctrlr */ 
                    x31_enqueue( p_hchn, p_hchn->rx_buf.p_buf, p_hchn->rx_buf.n_rx_tx );
                    hbuf_free( &p_hchn->rx_buf );
                    return ;
                }
#endif
                /* DBG_HDLC_BUF( TRC_HDLC_MSGS, "IND_HDLC_RECEIVE", p_hchn, _RX_ ); */
                EnterCritical();
                pblk->E1_RxFunc( DChanToBChan( p_hchn->p_parent->chan ), p_hchn->rx_buf.p_buf, p_hchn->rx_buf.n_rx_tx, BLK_BS_END );
                LeaveCritical();
                hbuf_free( &p_hchn->rx_buf );
            }
            break;
        case IND_HDLC_TRANSMIT_READY:
            hdlc_on_tx_ready( p_hchn );
            break;
        case IND_HDLC_ERROR:
            hdlc_error(  p_hchn, p_mb->data.data[0] );
            break;
        default:
            DBG( ERR, ( HEAD_F HDLC_HF "invalid indication"_LF_, HEAD, HDLC_H( p_hchn )));
            break;
    }
}
/*-------------------------------------------------------------------------------------*\
 * sending data for one hdlc channel
\*-------------------------------------------------------------------------------------*/
static BOOL hdlc_send( hchn_ctrl_t *p_hchn )
{
    unsigned char *p_data;
    unsigned int n_requested, cmd;
    hdlc_buf_t *p_hbuf;
    unsigned int n_to_send;

    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;

    p_hbuf = &p_hchn->tx_buf;
    n_to_send = hbuf_get_avail( p_hbuf );

    /* DBG( TRC_HDLC_MSGS, ( HEAD_F HDLC_HF "%u bytes to send" _LF_, HEAD, HDLC_H( p_hchn ), n_to_send )); */

    if ( n_to_send )
    {   /* something to send ... */ 
        hdlc_deact_timer_start( p_hchn );  /* retrigger deactivation timer */ 
        n_requested = N_MB_DT_WORDS * 2;
        if ( n_requested >= n_to_send )
        {   /* all to send fits to mailbox */ 
            cmd = CMD_HDLC_TRANSMIT;
            n_requested = n_to_send;
        }
        else
            cmd = CMD_HDLC_TRANSMIT_CONTINUOUS;

        DBG_HDLC_BUF( TRC_HDLC_MSGS, "hdlc_send", p_hchn, _TX_ );
        /* DBG( TRC, ( HEAD_F HDLC_HF "cmd=0x%#x, %u %u " _LF_, HEAD, HDLC_H( p_hchn ), cmd, p_hbuf->n, p_hbuf->n_rx_tx )); */

        p_data = &( p_hbuf->p_buf[p_hbuf->n_rx_tx] );
        if ( _ASSERT( NULL != p_data ))
            return FALSE;
        p_hbuf->n_rx_tx += n_requested;
        if ( _ASSERT( TRUE == delic_cmd_hdlc_send( p_hchn->chn, p_data, n_requested, cmd )))
        {
            p_hbuf->n_rx_tx -= n_requested;
            return FALSE;
        }
        if ( p_hchn->tx_ready_timer.expires != 0 )
        {
           del_timer_sync( &p_hchn->tx_ready_timer );
           p_hchn->tx_ready_timer.expires = 0;
        }
        /* DBG( TRC, ( HEAD_F "(%d) tx_ready_timer started" _LF_, HEAD, p_hchn->chn ));     */
	    p_hchn->tx_ready_timer.expires  = EXPIRE_JIFFIES( 500 ); 
        add_timer( &p_hchn->tx_ready_timer );
    }
    else
    {
        /* DBG( TRC, ( HEAD_F HDLC_HF "nothing to send" _LF_, HEAD, HDLC_H( p_hchn ))); */
        return FALSE;
    }
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * hdlc activation procedure
\*-------------------------------------------------------------------------------------*/
BOOL hdlc_act_ind( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;
    
    DBG( TRC_HDLC, ( HEAD_F HDLC_HF _LF_, HEAD, HDLC_H( p_hchn )));

    hdlc_deact_timer_start( p_hchn );
    
    p_hchn->state = HDLC_ACTIVATED;
    if ( _ASSERT( NULL != p_hchn->p_parent ))
        return FALSE;
    /* e1 notification */ 
    dchn_act_ind( p_hchn->p_parent );
    
    hdlc_trigger_tx( p_hchn );
    
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * hdlc completion of deactivation
\*-------------------------------------------------------------------------------------*/
BOOL hdlc_deact_ind( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;

    DBG( TRC_HDLC, ( HEAD_F HDLC_HF _LF_, HEAD, HDLC_H( p_hchn )));

    hdlc_deact_timer_stop( p_hchn );
    hchn_reset( p_hchn );
    if ( _ASSERT( NULL != p_hchn->p_parent ))
        return FALSE;
    /* e1 notification */ 
    dchn_deact_ind( p_hchn->p_parent );
    return TRUE;
}
/*-------------------------------------------------------------------------------------*\
 * hdlc activation procedure
\*-------------------------------------------------------------------------------------*/
BOOL hdlc_act_req( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;

    DBG( TRC_HDLC, ( HEAD_F HDLC_HF _LF_, HEAD, HDLC_H( p_hchn )));

    if ( HDLC_ACTIVATED == p_hchn->state )
    {
        return hdlc_act_ind( p_hchn );
    }
    if ( FALSE == delic_cmd_hdlc_act_deact( p_hchn->chn, HDLC_ACTIVATE ))  
        return FALSE;
    /* no acknowledge of activation */ 
    return hdlc_act_ind( p_hchn );
}
/*-------------------------------------------------------------------------------------*\
 * hdlc deactivation procedure
\*-------------------------------------------------------------------------------------*/
BOOL hdlc_deact_req( hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return FALSE;
    
    DBG( TRC_HDLC, ( HEAD_F HDLC_HF "%d" _LF_, HEAD, HDLC_H( p_hchn ), p_hchn->state ));

    if ( HDLC_ACTIVATED != p_hchn->state )
        DBG( TRC_HDLC, ( HEAD_F HDLC_HF "is already inactive ... " _LF_, HEAD, HDLC_H( p_hchn )));

    _ASSERT( FALSE != delic_cmd_hdlc_act_deact( p_hchn->chn, HDLC_DEACTIVATE ));

    return hdlc_deact_ind( p_hchn );
}
