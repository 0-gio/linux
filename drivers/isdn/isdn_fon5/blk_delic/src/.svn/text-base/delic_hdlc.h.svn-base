#ifndef DELIC_HDLC_H
#define DELIC_HDLC_H

#include "critical.h"

#define HDLC_RX_BUF_SIZE 264

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
    HDLC_INITIAL = 1,
    HDLC_DEACTIVATED,
    HDLC_ACTIVATED,
} hdlc_state_t;

typedef enum 
{
    HDLC_ACT_IND = 0,
    HDLC_DEACT_IND,
    HDLC_ACT_REQ = 1 << 8 ,
    HDLC_DEACT_REQ,
} hdlc_indcmds_t;

typedef struct 
{
    int in_use;
    unsigned char *p_buf;
    unsigned int n;                         /* RX: buffer size, TX: number of bytes to send  */ 
    unsigned int n_rx_tx;                   /* RX: bytes received, TX: already sent */ 
} hdlc_buf_t;

typedef struct _hchn_ctrl                   /* hdlc channel control  */ 
{
    hdlc_state_t state;
    unsigned chn;                           /* hdlc channel number as appearing in HDLC ind/cmd */
    struct _blk_chn *p_parent;              /* reference to containing struct if any */ 
    hdlc_buf_t rx_buf;
    hdlc_buf_t tx_buf;
    /* struct timer_list deact_timer;          [+ supervision of inaktivity +]  */
    WORD chn_def;
#if defined(_USE_X31_D_)  /* X.31 Pakete werden transparent zum Partner-S0 geroutet */ 
    struct _hchn_ctrl *p_hchn_ctrl_x31;     /* the hdlc controller X.31 packets are send to */ 
    dq_t *p_x31_queue;                      /* store X.31 data frames to be sent, the X.31 co controller writes his rx to this queue */ 
#endif
    struct timer_list tx_ready_timer;       /* Transmit Ready indication (128 bit bei 16000 sind spätestens nach 8 ms gesendet) */ 
    spinlock_t tx_lock;                     /* delic-bugfix: Verhindern von CMD:CONNECT/DISCONNECT wenn noch tx message pending */ 
    unsigned long iflags; 
} hchn_ctrl_t;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hdlc_setup_delic( void );
BOOL hchns_init( void );
void hchns_exit( void );
void hchn_reset( hchn_ctrl_t *p_hchn );
void hchn_flush_tx( hchn_ctrl_t *p_hchn );
void hchn_init( hchn_ctrl_t *p_hchn, unsigned chn );
void hchn_exit( hchn_ctrl_t *p_hchn );
void hchn_act_deact( hchn_ctrl_t *p_hchn, int onoff );
void hdlc_ind_hdlr( mailbox_t *p_mb );
void hdlc_trigger_tx( hchn_ctrl_t *p_hchn );

BOOL hdlc_act_req( hchn_ctrl_t *p_hchn );
BOOL hdlc_deact_req( hchn_ctrl_t *p_hdlc_ctrl );
BOOL hdlc_act_ind( hchn_ctrl_t *p_hchn );
BOOL hdlc_deact_ind( hchn_ctrl_t *p_hchn );

BOOL hbuf_is_free( hdlc_buf_t *p_hbuf );
unsigned int hbuf_get_avail( hdlc_buf_t *p_hbuf );

#if defined(_USE_X31_D_)
void hchn_x31_init( hchn_ctrl_t *p_hchn );
void hchn_x31_exit( hchn_ctrl_t *p_hchn );
int x31_bufs_init( void );
void x31_bufs_exit( void );
#endif


#endif /* DELIC_HDLC_H */
