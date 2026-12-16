#ifndef BLK_GEN_H
#define BLK_GEN_H

#include <linux/slab.h>

#define NO_TIMESLOT -1

#if defined(_USE_TEST_MODES_)
#define TIMEOUT_TEST_MODE_MS 5000
#endif

/*-------------------------------------------------------------------------------------*\
 * file for general definitions and BLK specific utilities 
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
    BLK_CHN_S_INIT,
    BLK_CHN_S_ACT_PEND,
    BLK_CHN_S_ACTIVATED,
    BLK_CHN_S_DEACT_PEND,
    BLK_CHN_S_DEACTIVATED,
} blk_chn_state_t;

typedef struct 
{
    int ctrlr;           /* number of controller */ 
    int unit;            /* IOM, PCM, IOM2000 */ 
    int port;            /* VIPP(0..2)/PCM port (0..3)*/ 
} blk_ctrlr_addr_t;

typedef struct 
{
    int unit;            /* IOM, PCM, IOM2000 */ 
    int port;            /* number of VIP or PCM */ 
    int timeslots[2];    /* timeslot per direction */ 
} blk_chn_addr_t;

struct _blk_ctrlr;

/* definition of one controller channel */ 
typedef struct _blk_chn 
{
    struct _blk_chn    *p_self;          /* points to own addr. */ 
    struct _blk_ctrlr  *p_parent;        /* to controller */ 
    blk_chn_addr_t      addr;
    int                 chan;            /* physical channel: for B-channels == pcm_slot, see blk_priv.h CHAN_... */ 
    unsigned int        tone_gen;        /* dmtf generator used as tone gen. */ 
#if defined( _USE_3PTY_ )
#if !defined( _USE_DYN_CONF_  )
    unsigned int        subscr_idx;      /* delic internal ref to subscr table */ 
#endif
#endif
    int                 conn_ids[2];     /* keep conn_ids for  */ 
    unsigned int        pcm_slot;        /* timeslot on pcm bus to DSP */ 
    blk_chn_state_t     state; 

    vchn_ctrl_t         *p_vchn_ctrl;    /* handling of vip channel control  */ 
    hchn_ctrl_t         *p_hchn_ctrl;    /* handling of hdlc channel control  */ 

#if defined(_USE_ISDN_PASS_THROUGH_)
    int                 pass_through_conn_id;
#endif
#if defined(_USE_TEST_MODES_)
    int tmode_conn_ids[2];                    /* für test_mode */ 
#endif
} blk_chn_t;

/* definition of one controller */ 
typedef struct _blk_ctrlr 
{
    struct _blk_ctrlr *p_self;          /* points to own addr. */ 
    int                 ctrlr;          /* controller number */ 
    blk_ctrlr_addr_t    addr;           /* unit: IOM-2000 | PCM | IOM-2 */ 
    ctrlr_mode_t        mode;
    struct _blk_chn     chns[3];        /* D/B1/B2 if available */ 
#if defined(_USE_ISDN_PASS_THROUGH_)
    struct _blk_ctrlr *p_pass_through_dst_ctrlr;
#endif
#if defined(_USE_TEST_MODES_)
    delic_test_mode_t test_mode;        /* vchn is going to be restarted */ 
#endif
} blk_ctrlr_t; 

/*-------------------------------------------------------------------------------------*\
 * declaration of globals
\*-------------------------------------------------------------------------------------*/
extern blk_ctrlr_t g_blk_ctrlr[N_BLK_CTRLR];  /* config. point for every vip chan and hdlc chan */ 

/*-------------------------------------------------------------------------------------*\
 * function declaration
\*-------------------------------------------------------------------------------------*/

blk_chn_t *blk_get_blk_chn_by_chan( int chan );

vchn_ctrl_t *blk_get_vchn_unconfg( void );
vchn_ctrl_t *blk_get_vchn_by_addr( vchn_addr_t *p_addr );
hchn_ctrl_t *blk_get_hchn_by_chn( unsigned hdlc_chn );
ctrlr_mode_t blk_get_ctrlr_mode( unsigned ctrlr );
blk_ctrlr_t *blk_get_ctrlr( unsigned int ctrlr );

int blk_act_conn( unsigned int chan );
int blk_act_disconn( unsigned int chan );

void dchn_act_req( int chan );
void dchn_act_ind( blk_chn_t *p_blk_chn );
void dchn_deact_req( int chan );
void dchn_deact_ind( blk_chn_t *p_blk_chn );
void dchn_trigger_tx( int chan );
void dchn_flush_tx( int chan );

void blk_sleep( unsigned long ms );
void blk_init( void );
void blk_exit( void );
void blk_chns_exit( void );
void blk_chns_reset( void );

void blk_hchns_lock( int onoff );

#if defined(_USE_ISDN_PASS_THROUGH_)
void blk_isdn_pass_through_reset( void );
int blk_isdn_pass_through( int ctrlr_lt_s, int ctrlr_lt_t, int onoff );
int blk_is_pass_throughed( int chan );
void D2L_NT_TE_PassThru( unsigned int DChan, unsigned long Mode );
#endif 
#if defined(_USE_TEST_MODES_)
void blk_set_test_mode( int dchn, int test_mode );
#endif
#if defined( _USE_DELIC_MOH_ )
int moh_onoff( int chan, int onoff );
#endif
typedef enum 
{
    VCHN_POWER_DOWN,
    VCHN_POWER_UP,
} vchn_power_mode_t;

typedef struct 
{
    int vchn;
    vchn_power_mode_t power_mode;
    int chans[3];  /* D/B1/B2 */ 
} blk_chan_vchn_ref_t;
void blk_map_vchns( blk_chan_vchn_ref_t *p_ref );

#if defined(PROCFS_PRINT_IOM_2000_STAT)
int snprint_ctrlrs_info( char *str, int len );
#endif
    
/*-------------------------------------------------------------------------------------*\
 * inline functions
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define SLEEP(ms) blk_sleep( ms )
#define MALLOC( n ) CA_MALLOC( n ) 
#define FREE( p )   CA_FREE( p )

#define PCM_SLOT_INVALID -1

#endif /* BLK_GEN_H */
