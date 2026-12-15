/*-------------------------------------------------------------------------------------*\u
 * 2do / FIXME
\*-------------------------------------------------------------------------------------*/
#if test
#include <linux/param.h>
#include <linux/sched.h>
#include <linux/ubik2_ul.h>


#include "ab_cpu.h"

#include "blk_priv.h"
#include "blk.h"

#if defined(_USE_FPGA_)
#if 0

#include "critical.h"
#include "ab_timer.h"

#include <linux/string.h>  
#include "capidef.h"
#include "analogab.h"
#include "ab_debug.h"
#include "ab_fpga.h"

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif /*--- #ifdef CONFIG_AVM_POWERMETER ---*/

#if defined(_V23CLIP_)
#include "v23pcm.h" 
int   g_clip_is_running = 0;
int   g_idx_clip_buf = 0;
#define V23_BLOCKSIZE UL_VOIP_TRANSFERSIZE/2
short g_clip_buf[V23_BLOCKSIZE];  /* hier nur für AB_SLOT sinnvoll */ 
#endif

static ab_config_t g_ab_config = { -1 };

#if defined(_USE_POTS_)
#include "clip_rx.h"
int FirstPotsCodecSlot = -1;
int MaxPotsCodecSlot   = -1; 
int FirstABCodecSlot   = -1;
int MaxABCodecSlot     = -1;
#endif /*--- #if defined(_USE_POTS_) ---*/

static unsigned int AB_State[MAX_SLOTS];
static unsigned int POTS_State[1];

/* Byte 1...n: Status der slics, Byte 0: Anzahl der Slots */ 
static unsigned char SLIC_Error_[1 + MAX_SLOTS + MAX_ROUTING_SLOTS];
static unsigned char *SLIC_Error_slot = &SLIC_Error_[1];
static unsigned int NoSLICSlots = (unsigned int)(-1);
static int ringtoggle[MAX_SLOTS];

int FPGA_initialized = FALSE;
int POTS_initialized = FALSE;

static const short g_dtmfs[17][800];
static const short g_sin_25_hz[320];
static const short * const g_sin_25_hz_border = &g_sin_25_hz[0] + sizeof( g_sin_25_hz );

int g_pots_blocked[2];  /* sperren von POTS für Senden (_DST_) und Empfangen (_SRC_), 1 = POTS in diese Richtung nicht schalten, sonst 0 */ 
int g_clip_detect_on = 0;
unsigned int ISDN_Exist = 0;

typedef struct
{
    /* int src_chan_stack;  [+ hier wird der vorher geschaltetet channel gehalten und beim Abschalten wieder hergestellt +]  */
    int dtmf_idx;
    char *ptr;
} dtmf_ctrl_t;

#define ULCHAN_DELAY        5000
struct _ulchan_activate {
#define ULCHAN_IS_16KHZ(Mode) (Mode & 0x40) ? 1 : 0
    unsigned int ActMode;
    unsigned int ChangeMode;
    unsigned int ChangeCountdown;
}UlChan[logic_chan_MaxChan];

static dtmf_ctrl_t dtmf_ctrl[MAX_SLOTS]; /* wird ueber slot indiziert */ 
int gf_filv_changed = 0;

filv_module_def_t g_filv_modules[] =  /* prioritäten der Modulen beim Routen ( 1 ist am niedrigsten ) */ 
{
    { FILV_BLK_OPEN, 10 },
    { FILV_SET_TIMESLOT, 20 },
    { FILV_TG_LOOP, 80 },
    { FILV_SET_POTS_TIMESLOT, 30 },
    { FILV_SET_POTS_LINE, 40 },
    { FILV_TONE_GEN, 15 },
    { FILV_CLIP_GEN, 60 },
    { FILV_DTMF_GEN, 70 },
    { FILV_CHANGE_STATE, 50 },
    { EOT, -1 }
};

static unsigned char DTMF_Value[MAX_SLOTS]; 
/* Referenz: slot -> tx_chan, der slot in Set_Timeslot( slot, tx_chan, rx_chan ), der verwendet wurde, um 
 * für tx_chan _SRC_ festlegt */ 
int g_slot_chans[N_VALID_SLOTS][2];
/*-------------------------------------------------------------------------------------*\
 * external functions
\*-------------------------------------------------------------------------------------*/

void ISDNUL_TxTrigger(unsigned int LChan);
unsigned int ISDNUL_Activate( enum _logic_chan_ul chan, int mode );

unsigned char g_silence_buf[MAX_VOIP_TRANSFERSIZE];
extern unsigned int (*pBLK_TO_ISDN_TxGetBuffer)(unsigned int Chan, unsigned char **Buffer, unsigned int mode16KHz);
extern void (*pBLK_TO_ISDN_RxPutBuffer)(unsigned int Chan,  unsigned char *Buffer, unsigned int Length);

extern void set_silence( int slot );
extern void set_tone( int slot, int value );
extern void ttx_switch( int slot, int onoff );
extern void set_dtmf( int slot, int dtmf );     /* AB out, */ 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void slic_enable_ring( int slot, int onoff );
static void slic_set_ring( int slot, int a, int b );
static void slic_toggle_ring( int slot );
static int slic_get_hook_state( int slot );
static void codec_onoff( int slot, int onoff );
static void ul_channel_statechange(void);
static unsigned int DoAnalogCodecOn(int chan);
#if (CONFIG_FBOX_UBIK2 == 2)
static void codec_switch_loop( int slot, chan_dir_t dir, int onoff );
#endif
static int codecs_reset( int onoff, int force );
char *tone_get_next_block( int dst_chan_idx, int src_chan_idx );
void tone_init( void );
void isdnanalog_loop( unsigned char rxchan, unsigned char txchan );

void dtmf_start_send( int slot, char DTMFTone );
char *dtmf_get_next_block( int slot, unsigned bytes );

#if defined(MIPS_DTMFSCAN)
extern char Block_RxDTMF( unsigned int Chan, long RxData );
extern void Block_InitDTMF( unsigned int Chan );
#endif/*--- #if defined(MIPS_DTMFSCAN) ---*/

void route_init( void );
void route_rx_put_blk( int src_chan_idx, int dst_chan_idx, unsigned char *p_buf );
unsigned int route_tx_get_blk( int dst_chan_idx, int src_chan_idx, unsigned char **buf );
unsigned int route_tx_get_silence( int dst_chan_idx, int src_not_used, unsigned char **buf );
unsigned int route_tx_get_tone( int dst_chan_idx, int src_chan_idx, unsigned char **buf );

int chan_get_slot( int chan );

#if defined(CODECS_ALWAYS_ON)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ul_init( void )
{
    if(N_POTS) {
        ul_channel_activate(logic_chan_AnalogPOTS, 0x82);
    }
    if(N_SLICS) {
        ul_channel_activate(logic_chan_AnalogAB, 0x82);
    }
    if(N_SLICS > 1) {
        ul_channel_activate(logic_chan_Manhattan1_Data, 0x82);
    }
    if(N_SLICS > 2) {
        ul_channel_activate(logic_chan_Manhattan2_Data, 0x82);
    }
    /*--- ob wirklich existiert wird in ISDNUL_Activate abgefangen ---*/
    ul_channel_activate(logic_chan_B1_Kanal_TE, 0x2);
    ul_channel_activate(logic_chan_B2_Kanal_TE, 0x2);
    ul_channel_activate(logic_chan_B1_Kanal_NT, 0x2);
    ul_channel_activate(logic_chan_B2_Kanal_NT, 0x2);
    return;
}
#endif/*--- #if defined(CODECS_ALWAYS_ON) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline int ul_chan_is_pots(int ul_chan){
    return ul_chan == logic_chan_AnalogPOTS ? 1 : 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_ab( int slot )
{
    if ( -1 < FirstABCodecSlot)
        if ( slot >= FirstABCodecSlot && slot < MaxABCodecSlot )
            return TRUE;
    return FALSE;
}
/*--------------------------------------------------------------------------------*\
 * 16 KHz oder 8 KHz ??? 
 * 16 KHz siegt !
\*--------------------------------------------------------------------------------*/
int inline slot_rxtxlen(int src_chan_idx, int dst_chan_idx) {
    int mode;
    mode  = (src_chan_idx == -1) ? 0 : routing_table[src_chan_idx].mode16KHz;
    mode |= (dst_chan_idx == -1) ? 0 : routing_table[dst_chan_idx].mode16KHz;
    return mode ? MAX_VOIP_TRANSFERSIZE : UL_VOIP_TRANSFERSIZE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_pots( int slot )
{
    if ( -1 < FirstPotsCodecSlot )
    {
        ASSERT( FirstPotsCodecSlot <= MaxPotsCodecSlot );
        if ( slot >= FirstPotsCodecSlot && slot < MaxPotsCodecSlot )
            return TRUE;
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_analog( int slot )
{
    if ( slot_is_pots( slot ) || slot_is_ab( slot ))
        return TRUE;
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_valid( int slot )
{
    if ( -1 < slot && slot <= N_VALID_SLOTS )
        return TRUE;
    return FALSE;
}

/*-------------------------------------------------------------------------------------*\
 * liefert den chan zurück der für dir via slot gesetzt worden ist
\*-------------------------------------------------------------------------------------*/
void slot_set_chan( int slot, int dir, int chan )
{
    if ( slot < 0 || slot >= N_VALID_SLOTS || ( dir != _SRC_ && dir != _DST_ ))
    {
        ASSERT( 0 ) ;
        return ;
    }
    g_slot_chans[slot][dir] = chan;
    DBG( DID_TRC, ( "{%s}(%d) %s 0x%X"_LF_, __func__, slot, DIR_STR( dir ), chan ));
}
/*-------------------------------------------------------------------------------------*\
 * liefert den chan zurück der für dir via slot gesetzt worden ist
\*-------------------------------------------------------------------------------------*/
int slot_get_chan( int slot, int dir )
{
    if ( slot < 0 || slot >= N_VALID_SLOTS || ( dir != _SRC_ && dir != _DST_ ))
    {
        ASSERT( 0 ) ;
        return -1;
    }
    if ( slot_is_ab( slot ))
        return slot + 0x80;
    else if ( slot_is_pots( slot ))
        return CHAN_POTS;
    else
        return g_slot_chans[slot][dir];
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int chan_get_idx( int chan )
{
    int i = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == chan )
            return i;
        i++; 
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int chan_get_type( int chan )
{
    int i = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == chan )
           return  routing_table[i].type;
        i++;
    }
    return CHAN_T_INVALID;
}
/*-------------------------------------------------------------------------------------*\
 * woher bekommt chan seine daten?
\*-------------------------------------------------------------------------------------*/
int chan_get_src_chan( int chan )
{
    int chan_idx, cochan;

    if ( -1 == ( chan_idx = chan_get_idx( chan ))) 
    {
        ASSERT( 0 );
        return -1;
    }
    cochan = routing_table[chan_idx].src_chan;

    DBG( DID_TRC, ( "{%s} 0x%X 0x%X"_LF_, 
                __func__,
                chan,
                cochan ));
    
    return cochan;
}
/*-------------------------------------------------------------------------------------*\
 * welche chans bekommen ihre Daten von chan, d.h. welche haben chan als src_chan
 * dst_chans_idx enhält danach die indizes aller gefundenen
\*-------------------------------------------------------------------------------------*/
int chan_get_dst_idxs( int chan, int mod_id, int dst_chans_idx[] )
{
    int i = 0, n = 0, src_chan;
    
    dst_chans_idx[0] = CHAN_NO;
    
    for ( i=0;; i++ )
    {
        if ( -2 == routing_table[i].chan )
            break ;
        if ( CHAN_T_TONE == chan_get_type( routing_table[i].chan ))
            continue;
        /* if ( chan == routing_table[i].chan ) */
            /* continue; */
        if ( mod_id < 0 )
            src_chan = routing_table[i].src_chan;
        else if ( FILV_MODULE_N > mod_id )
            src_chan = routing_table[i].filv_src_chan[mod_id];
        else
        {
            ASSERT( 0 );
            return 0;
        }
        if ( chan == src_chan )
        {
            dst_chans_idx[n] = i;
            n++;
        }
    }
    return n;
}
/*-------------------------------------------------------------------------------------*\
 * nur ISDN, POTS: BLK ist geöffnet, aber zugehöriger hw-channel ist nicht auf sich selbst 
 * geroutet, d.h. er wird nicht gelesen 
\*-------------------------------------------------------------------------------------*/
static inline int is_blk_open_unread( int chan_idx )
{
    if ( 0 == ( routing_table[chan_idx].type & ( CHAN_T_ANALOG | CHAN_T_ISDN )))
        return FALSE;

    if (( routing_table[chan_idx].filv_src_chan[FILV_BLK_OPEN] == routing_table[chan_idx].chan ) && /* BLK is open */ 
        ( routing_table[chan_idx].src_chan != routing_table[chan_idx].chan  ))                        /* not routed to itself */ 
    {
        return TRUE;
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * es muessen EINMALIG die Nebenstellen korrigiert werden
\*-------------------------------------------------------------------------------------*/
void chan_init_abchanoffset(unsigned int FirstABSlot)
{
    int i = 0, FirstChange = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == 0x80) {
            FirstChange = 1;
        }
        if(FirstChange && routing_table[i].chan & 0x80) {
            routing_table[i].chan += FirstABSlot;
        }
        i++; 
    }
}
/*-------------------------------------------------------------------------------------*\
 * den handle von der block ebene merken
 * return h_chan if succcess
 * otherwise H_CHAN_FREE1 ( chan yet in use )
 * FIXME: hack es wird davon ausgegangen, dass beide Richtungen gleiches Handle und 
 * gleichen channel haben -> nur _SRC_ verwendet
\*-------------------------------------------------------------------------------------*/
int chan_handle_alloc( int h_chan, int chan, int mode16KHz)
{
    int i = 0;
    DBG( DID_ERR, ( "{%s} %d %d %s" _LF_, __func__, h_chan, chan, mode16KHz ? "16KHz" : ""));
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == chan )
        {
            if ( H_CHAN_FREE == routing_table[i].h_chan[_SRC_] )
            {
                routing_table[i].h_chan[_SRC_] = h_chan;
                routing_table[i].h_chan[_DST_] = h_chan;
                routing_table[i].mode16KHz     = mode16KHz; /*--- nur Analog-Channel suporten 16 KHz ---*/

                /* if ( chan == CHAN_POTS || routing_table[i].type == CHAN_T_ISDN ) */
                if ( 0 != ( routing_table[i].type & ( CHAN_T_ISDN | CHAN_T_ANALOG )))
                {   /* offene, noch nicht geroutete BLK channel auf ul_chans routen */ 
                    router_filv_set( FILV_BLK_OPEN, chan, chan );
                    router_filv( );
                }
                return h_chan;
            }
            else
            {
                DBG( DID_ERR, ( "{%s} %d already used" _LF_, __func__, chan ));
                return H_CHAN_FREE;
            }
                
        }
        i++;
    }
    DBG( DID_ERR, ( "{%s} %d not found" _LF_, __func__, chan ));
    return H_CHAN_FREE;
}
/*-------------------------------------------------------------------------------------*\
 * chan der von h_chan belegt ist wieder freigeben
 * return h_chan if succcess
 * otherwise H_CHAN_FREE ( chan yet in use )
\*-------------------------------------------------------------------------------------*/
int chan_handle_free( int h_chan )
{
    int i = 0, chan;

    if ( H_CHAN_FREE == h_chan )
    {
        DBG( DID_ERR, ( "{%s} %d is invalid" _LF_, __func__, h_chan ));
        return H_CHAN_FREE;
    }
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].h_chan[_SRC_] == h_chan )
        {
            chan = routing_table[i].chan;
            router_filv_del( FILV_BLK_OPEN, chan );
            router_filv( );
            routing_table[i].h_chan[_SRC_] = H_CHAN_FREE;
            routing_table[i].h_chan[_DST_] = H_CHAN_FREE;
            routing_table[i].mode16KHz     = 0;
            DBG( DID_ERR, ( "{%s} %d: chan %d released" _LF_,
                        __func__, h_chan, routing_table[i].chan ));
            return h_chan;
        }
        i++;
    }
    DBG( DID_ERR, ( "{%s} %d not found" _LF_, __func__, h_chan ));
    return H_CHAN_FREE;
}
/*-------------------------------------------------------------------------------------*\
 * returns handle to chan as in BLK_TO_ISDN_Open if open otherwise H_CHAN_FREE
\*-------------------------------------------------------------------------------------*/
int chan_get_hchan( int chan )
{
    int i = 0;

    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == chan )
        {
            /*--- DBG( DID_TRC, ( "{%s} %d: h_chan = %d" _LF_, ---*/ 
                        /*--- __func__, chan, routing_table[i].h_chan )); ---*/
            return routing_table[i].h_chan[_SRC_];
        }
        i++;
    }
    DBG( DID_ERR, ( "{%s} %d not found" _LF_, __func__, chan ));
    return H_CHAN_FREE; 
}
/*-------------------------------------------------------------------------------------*\
 * gibt bchan für h_chan zurück
 * wenn h_chan nicht gefunden wird -> CHAN_NO is returned
\*-------------------------------------------------------------------------------------*/
int chan_get_bchan( int h_chan )
{
    int i = 0;

    if ( H_CHAN_FREE == h_chan )
    {
        DBG( DID_ERR, ( "{%s} %d is invalid" _LF_, __func__, h_chan ));
        return CHAN_NO;
    }
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].h_chan[_SRC_] == h_chan )
        {
            DBG( DID_TRC, ( "{%s} %d: chan = %d" _LF_, 
                        __func__, h_chan, routing_table[i].chan ));
            return routing_table[i].chan;
        }
        i++;
    }
    DBG( DID_ERR, ( "{%s} %d not found" _LF_, __func__, h_chan ));
    return CHAN_NO;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int chan_get_ul_chan( int bchan, int *mode16Khz)
{
    int i = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == bchan ) {
            if(mode16Khz) {
                *mode16Khz = routing_table[i].mode16KHz;
                DBG( DID_ERR, ( "{%s} bchan %d idx=%d %s" _LF_, __func__, bchan, i, *mode16Khz ? "16KHz" :""));
            }
            return routing_table[i].ul_chan;
        }
        i++;
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
 * setzt mod16Khz zurueck, falls POTS oder ISDN ...
\*-------------------------------------------------------------------------------------*/
void chan_reset_mod16KHz_ifnotpossible( int chan, int cochan) {
    DBG(DID_ERR, ("{%s} todo\n", __func__));
    return;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int chan_get_slot( int chan )
{
    if ( chan & 0x80 )
        return ( chan & ~0x80 ); 
    else if ( CHAN_POTS == chan )
        return FirstPotsCodecSlot;
    else 
        return -1;    
}
/*-------------------------------------------------------------------------------------*\
 * liefert die mod_id, die ggw. src_chan bestimmt
\*-------------------------------------------------------------------------------------*/
int chan_get_curr_mod_id( int chan )
{
    int chan_idx, module_id, curr_src_chan;

    if ( -1 == ( chan_idx = chan_get_idx( chan )))
    {
        ASSERT( 0 );
        return -1; 
    }
    if ( CHAN_NO == ( curr_src_chan = routing_table[chan_idx].src_chan ))
        return -1;
    /* Finden des höchstpriorisierten Moduls */ 
    for ( module_id=0; module_id<FILV_MODULE_N; module_id++ )
    {
        if ( curr_src_chan == routing_table[chan_idx].filv_src_chan[module_id] )
            return module_id; 
    }
    ASSERT( 0 );
    return -1;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int ul_chan_get_chan( int ulchan )
{
    int i = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].ul_chan == ulchan )
            return routing_table[i].chan;
        i++;
    }
    return -1;
}

#if defined(_USE_3PTY_)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

add_group_t g_add_groups[N_ADDER_GROUPS];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int add_get_connected_group( int slot )
{
    int i;

    i = 0;
    while ( i < N_ADDER_GROUPS )
    {
        if ( slot == g_add_groups[i].used_slot )
            return i;
        i++;
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
inline static void add_add( add_t *p_add, int input, unsigned char *p_data )
{
    short *p_buf, i;
    short *_p_data;
    int val; 

    if ( NULL == p_add || NULL == p_data || input < 0 || N_ADD_INPUTS <= input )
    {
        ASSERT( 0 );
        return ;
    }

    _p_data = ( short * ) p_data;
    p_buf = p_add->buf[p_add->idx_wr[input]];
    
    /* XPRINTF(( "[3PTY] + 0x%X %d/%d %d/%d"_LF_, p_add->chan[ADD_OUT], p_add->idx_wr, p_add->idx_rd, p_add->wr_cnt, p_add->rd_cnt )); */

    if ( 0 == p_add->wr_cnt[p_add->idx_wr[input]] )
    {
        for ( i=0; i<ADD_BUF_SIZE; i++ )
            p_buf[i] = *_p_data++;
    }
    else if ( 1 == p_add->wr_cnt[p_add->idx_wr[input]] )
    {   /* addieren */ 
        for ( i=0; i<ADD_BUF_SIZE; i++ )
        {
            p_buf[i] = val = p_buf[i] + *_p_data++;
            if ( val > 32767 )
                p_buf[i] = 32767;
            else if ( val < -32768 )
                p_buf[i] = -32768;
        }
    }
    p_add->wr_cnt[p_add->idx_wr[input]]++;
    if ( p_add->wr_cnt[p_add->idx_wr[input]] > N_ADD_INPUTS )
    {
        DBG( DID_ERR, ( "[3PTY] buffer overrun %d:%d %d/%d"_LF_,
                   p_add->idx_self, 
                   input, 
                   p_add->idx_wr[input],
                   p_add->wr_cnt[p_add->idx_wr[input]] ));
        p_add->wr_cnt[p_add->idx_wr[input]] = 0;
    }
    EnterCritical(  );
    if ( ++p_add->idx_wr[input] >= N_ADD_BUFS )
        p_add->idx_wr[input] = 0;
    LeaveCritical(  );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
inline static unsigned char *add_read( add_t *p_add )
{
    unsigned char * p_add_buf = NULL;
    ASSERT( NULL != p_add );

    if ( p_add->wr_cnt[p_add->idx_rd] < N_ADD_INPUTS )
    {
        DBG( DID_ERR, ( "[3PTY] buffer underrun %d %d/%d"_LF_,
                   p_add->idx_self, 
                   p_add->idx_rd,
                   p_add->wr_cnt[p_add->idx_rd] ));

        return g_silence_buf;
    }
    else
    {
        p_add->wr_cnt[p_add->idx_rd] = 0;
        p_add_buf = ( unsigned char * ) p_add->buf[p_add->idx_rd];
        if ( ++p_add->idx_rd >= N_ADD_BUFS )
            p_add->idx_rd = 0;
        return p_add_buf;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void add_reset( add_t *p_add )
{
    int i;
    for ( i=0; i<N_ADD_INPUTS; i++ )
        p_add->idx_wr[i] = 0;
    for ( i=0; i<N_ADD_BUFS; i++ )
        p_add->wr_cnt[i] = 0;      
    p_add->idx_rd = 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void add_init( void )
{
    int i, j;

    for ( j=0; j<N_ADDER_GROUPS; j++ ) 
    {
        g_add_groups[j].idx_self = j;
        g_add_groups[j].used_slot = -1;
        for ( i=0; i<N_ADDS; i++ ) 
        {
            add_reset( &g_add_groups[j].adds[i] );
            
            g_add_groups[j].adds[i].idx_self = i;
            g_add_groups[j].adds[i].chan[ADD_IN_0] = CHAN_BUILD_3PTY_CHAN( j, i, ADD_IN_0 );
            g_add_groups[j].adds[i].chan[ADD_IN_1] = CHAN_BUILD_3PTY_CHAN( j, i, ADD_IN_1 );
            g_add_groups[j].adds[i].chan[ADD_OUT] = CHAN_BUILD_3PTY_CHAN( j, i, ADD_OUT );

            DBG( DID_TRC, ( "{%s} %d 0x%X 0x%X 0x%X"_LF_, 
                        __func__, 
                        g_add_groups[j].adds[i].idx_self, 
                        g_add_groups[j].adds[i].chan[ADD_IN_0], 
                        g_add_groups[j].adds[i].chan[ADD_IN_1],
                        g_add_groups[j].adds[i].chan[ADD_OUT] ));
        }
    }
    DBG( DID_INFO, ( "{%s} [3PTY] done ..."_LF_, __func__ ));
}
/*-------------------------------------------------------------------------------------*\
 * routing 
 * chan_1 = chan_2 + chan_3, empfängt von 3pty 1
 * chan_2 = chan_1 + chan_3, empfängt von 3pty 2
 * chan_3 = chan_1 # chan_2, empfängt von 3pty 3
\*-------------------------------------------------------------------------------------*/
add_group_t *add_connect( int slot, int chans[3] )
{
    int i, j, add_idx,  port_idx[3] = { 0, 0, 0 };
    int chan_idxs[3];
    add_group_t *p_add_group = NULL; 

    if ( NULL == chans || !slot_is_valid( slot ))
    {
        ASSERT( 0 );
        return NULL; 
    }
    for ( i=0; i<N_ADDER_GROUPS; i++ )
    {
        if ( -1 == g_add_groups[i].used_slot )
        {
            if ( NULL == p_add_group )  /* erste freie adder-group zuteilen */ 
               p_add_group = &g_add_groups[i];
        }
        else
        {
            int src_chan,k,l; 
            int add_ports[2] = { ADD_IN_0, ADD_IN_1 };

            /* wenn chan schon in anderer 3pty aktiv, 3PTY ablehnen */ 
            for ( j=0; j<3; j++ )
            {
                for ( k=0; k<2; k++ )
                { /* beide Eingänge mit allen chans[] vergleichen */ 
                    src_chan = chan_get_src_chan( g_add_groups[i].adds[j].chan[add_ports[k]] );
                    for ( l=0; l<3; l++ )
                    {
                        if ( chans[l] == src_chan )
                        {
                            DBG( DID_ERR, ( "{%s} [3PTY] 0x%X is yet in 3PTY, new 3PTY will be ignored ... "_LF_, __func__, chans[l] ));
                            return NULL; 
                        }
                    }
                }
            }
        }
    }
    if ( NULL == p_add_group )
    {
        DBG( DID_ERR, ( "{%s} [3PTY] no resources ..."_LF_, __func__ )); 
        return NULL; 
    }
    /* erst hier belegen ... */ 
    p_add_group->used_slot = slot;

    DBG( DID_INFO, ( "{%s} [3PTY] 0x%X/0x%X/0x%X using group: %d"_LF_, 
                __func__, 
                ( unsigned short ) chans[0],
                ( unsigned short ) chans[1],
                ( unsigned short ) chans[2],
                p_add_group->idx_self )); 

    for ( i=0; i<3; i++ )
    {
        if ( -1 == ( chan_idxs[i] = chan_get_idx( chans[i] )))
        {
            DBG( DID_ERR, ( "{%s} i = %d, invalid chan: %#x"_LF_, __func__, i, chans[i] ));
            ASSERT( 0 );
            return NULL; 
        }
        if ( 0 == (( CHAN_T_ANALOG | CHAN_T_ISDN | CHAN_T_VOIP ) & routing_table[chan_idxs[i]].type ))
        {
            ASSERT( 0 );
            return NULL; 
        }
        /* chans[i] empfängt seine Daten von add[i].Ausgang */ 
        router_filv_set( FILV_SET_TIMESLOT, chans[i], p_add_group->adds[i].chan[ADD_OUT] );  
        /* jeweils zwei adder empfangen von chans ... */ 
        add_idx = i + 1;
        add_idx = add_idx > 2 ? add_idx - 3  : add_idx;
        router_filv_set( FILV_SET_TIMESLOT, p_add_group->adds[add_idx].chan[port_idx[add_idx]], chans[i] );
        port_idx[add_idx]++;
        add_idx = i + 2;
        add_idx = add_idx > 2 ? add_idx - 3  : add_idx;
        router_filv_set( FILV_SET_TIMESLOT, p_add_group->adds[add_idx].chan[port_idx[add_idx]], chans[i] );
        port_idx[add_idx]++;
    }
    router_filv( );

    return p_add_group;
}
/*-------------------------------------------------------------------------------------*\
 * Release aller add_groups, in dem einer von chans[3] Mitglied ist
 *
 * 5010: Set_Timeslot( slot, 0xb, 0x80+slot, ... )
 * 5012: erfolgt implizit, durch Schalten einer Verbindung EINES beteiligten channels
 *       ist einer von chans[3] Mitglied einer 3pty -> freigeben
 * return: FALSE für nichts, sonst TRUE
\*-------------------------------------------------------------------------------------*/
int add_release( int chans[3] )
{
    int chan_idx;
    int i, group_idx, add_idx;
    int n, dst_chan_idxs[N_CHANS];
    int res = FALSE;

    /* DBG( DID_INFO, ( "{%s} [3PTY] 0x%X 0x%X 0x%X"_LF_, __func__, chans[0], chans[1], chans [2])); */
    
    for ( i=0; i<3; i++ )
    {
        if ( CHAN_NO == chans[i] )
            continue ;
        if ( -1 == ( chan_idx = chan_get_idx( chans[i] )))
        {
            ASSERT( 0 ) ;
            return FALSE;
        }
        /* ist src_chan 3pty adder */ 
        if ( 0 == ( CHAN_T_3PTY & chan_get_type( routing_table[chan_idx].src_chan )))
            continue ;
        /* hier ist ein chan gefunden, der von einem Adder empfängt -> gesamte Gruppe freigeben */ 
        group_idx = CHAN_GET_GROUP_IDX( routing_table[chan_idx].src_chan );
        if ( N_ADDER_GROUPS <= group_idx )
        {
            DBG( DID_ERR, ( "{%s} [3PTY] ERROR 0x%X, %d"_LF_, __func__, routing_table[chan_idx].src_chan, group_idx ));
            return FALSE;
        }
        if ( -1 == g_add_groups[group_idx].used_slot )
        {
            ASSERT( 0 ) ;
            return FALSE;
        }
        
        DBG( DID_INFO, ( "{%s} [3PTY] releasing group %d"_LF_, __func__, group_idx ));

        for ( add_idx=0; add_idx<N_ADDS; add_idx++ )
        {   /* adder sollen nicht mehr empfangen von chans  */ 
            router_filv_del( FILV_SET_TIMESLOT, g_add_groups[group_idx].adds[add_idx].chan[ADD_IN_0] );
            router_filv_del( FILV_SET_TIMESLOT, g_add_groups[group_idx].adds[add_idx].chan[ADD_IN_1] );
            /* chan freigeben, der vom Ausgang empfängt */ 
            n = chan_get_dst_idxs( g_add_groups[group_idx].adds[add_idx].chan[ADD_OUT], FILV_SET_TIMESLOT, dst_chan_idxs );
            if ( 1 != n )
            {
                ASSERT( 0 );
                DBG( DID_INFO, ( "{%s} [3PTY] ERROR %d %d %d/%d/%d"_LF_, 
                            __func__, 
                            add_idx,
                            n,
                            dst_chan_idxs[0],
                            dst_chan_idxs[1],
                            dst_chan_idxs[2] ));
                return FALSE; 
            }
            router_filv_del( FILV_SET_TIMESLOT, routing_table[dst_chan_idxs[0]].chan );
            router_filv( );
            add_reset( &g_add_groups[group_idx].adds[add_idx] );
            g_add_groups[group_idx].used_slot = -1;
            res = TRUE;
        }
    }
    /* DBG( DID_INFO, ( "{%s} [3PTY] %s"_LF_, __func__, res ? "done" : "ignored" )); */
    return res;
}
/*-------------------------------------------------------------------------------------*\
 * dst_chan_idx: Empfänger der Daten
 * src_chan_idx: index des 3Pty-Adders
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_3pty( int dst_chan_idx, int src_chan_idx, unsigned char **buf )
{
    int group_idx, add_idx, port_idx;
    add_t *p_add;

    group_idx = CHAN_GET_GROUP_IDX( routing_table[src_chan_idx].chan );
    add_idx = CHAN_GET_ADD_IDX( routing_table[src_chan_idx].chan );
    port_idx = CHAN_GET_PORT_IDX( routing_table[src_chan_idx].chan );

    if (( 0 == ( routing_table[src_chan_idx].type & CHAN_T_3PTY )) ||
        ( N_ADDER_GROUPS <= group_idx ) || 
        ( N_ADDS <= add_idx ) || 
        ( ADD_OUT != port_idx ))
    {
        ASSERT( 0 );
        return route_tx_get_silence( dst_chan_idx, src_chan_idx, buf ); 
    }
    p_add = &g_add_groups[group_idx].adds[add_idx]; 

    *buf = add_read( p_add );
    return slot_rxtxlen(src_chan_idx, dst_chan_idx); 
}
/*-------------------------------------------------------------------------------------*\
 * src_chan_idx: Sender der Daten
 * dst_chan_idx: index des 3Pty-Adders, & 0x7 == index des Zielbuffers
\*-------------------------------------------------------------------------------------*/
void route_rx_put_3pty( int src_chan_idx, int dst_chan_idx, unsigned char *p_data )
{
    int group_idx, add_idx, port_idx;
    add_t *p_add;

    group_idx = CHAN_GET_GROUP_IDX( routing_table[dst_chan_idx].chan );
    add_idx = CHAN_GET_ADD_IDX( routing_table[dst_chan_idx].chan );
    port_idx = CHAN_GET_PORT_IDX( routing_table[dst_chan_idx].chan );

    if (( 0 == ( routing_table[dst_chan_idx].type & CHAN_T_3PTY )) ||
        ( NULL == p_data ) || 
        ( N_ADDER_GROUPS <= group_idx ) || 
        ( N_ADDS <= add_idx ) ||
        (( port_idx != ADD_IN_0 ) && ( port_idx != ADD_IN_1 )))
    {
        ASSERT( 0 );
        return ; 
    }
    p_add = &g_add_groups[group_idx].adds[add_idx]; 

    add_add( p_add, port_idx, p_data );
    return ;
}
#endif /* _USE_3PTY_ */ 
/*-------------------------------------------------------------------------------------*\
 * txchan: this channel is sending and shall be received by rxchan
 * example: tx==6 (POTS), rxchan=0x80 (AB 0) -> SLIC0-Loop schalten, d.h. in SLIC0-Register 
 * Loop ein
\*-------------------------------------------------------------------------------------*/
void local_loop_switch( int txchan, int rxchan, int onoff )
{
    int txchan_idx;
    
    if ( -1 == ( txchan_idx = chan_get_idx( txchan )))
    {
        ASSERT( 0 ) ;
        return ;
    }
    if ( -1 == chan_get_idx( rxchan ))
    {
        rxchan = CHAN_NO;
        onoff = OFF;
    }
    if ( onoff != OFF )
        onoff = ON;

    DBG( DID_TRC, ( "{%s} %X %X %s"_LF_,
                __func__, 
                ( unsigned short ) txchan, 
                ( unsigned short ) rxchan,
                onoff == ON ? "ON" : onoff == OFF ? "OFF" : "???" ));
#if (CONFIG_FBOX_UBIK2 == 2)
    if ( txchan == rxchan )
    {
        DBG( DID_TRC, ( "{%s} %X == %X -> loop off"_LF_, __func__,
                ( unsigned short ) txchan, 
                ( unsigned short ) rxchan ));
        onoff = OFF;
    }
    if ( CHAN_POTS == txchan )
        codec_switch_loop( POTS_SLOT, _DST_, onoff );
    else if ( CHAN_POTS == rxchan )
        codec_switch_loop( POTS_SLOT, _SRC_, onoff ) ;
    else 
    {
        ASSERT( 0 );
        return ;
    }
#elif (CONFIG_FBOX_UBIK2 == 3)  /* nur isdn */ 
    if ( OFF == onoff )
        isdnanalog_loop( rxchan, rxchan );
    else
        isdnanalog_loop( rxchan, txchan );
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int mod_id_get_prio( filv_module_ids_e id )
{
    int i = 0;
    while ( EOT != g_filv_modules[i].id )
    {
        if ( id == g_filv_modules[i].id )
            return g_filv_modules[i].prio;
        i++;
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mod_id_set_prio( filv_module_ids_e id, unsigned int prio )
{
    int i = 0;
    while ( EOT != g_filv_modules[i].id )
    {
        if ( id == g_filv_modules[i].id )
        {
            g_filv_modules[i].prio = prio;
            return ;
        }
        i++;
    }
    DBG( DID_ERR, ( "{%s} module_id %d invalid"_LF_, __func__, id ));
    ASSERT( 0 );
    return;
}
/*-------------------------------------------------------------------------------------*\
 * Eintragen des source channel in die first level routing tabelle
\*-------------------------------------------------------------------------------------*/
void router_filv_set( filv_module_ids_e mod_id, int chan, int cochan )
{
    int chan_idx;

    DBG( DID_TRC, ( "{%s}(%d) chan:0x%X cochan:=0x%X"_LF_, 
                __func__, 
                mod_id, 
                ( unsigned short ) chan, 
                ( unsigned short ) cochan ));

    chan_idx = chan_get_idx( chan );
#if !defined(NDEBUG) 
    if ( -1 == mod_id_get_prio( mod_id ))
    {
        ASSERT( 0 );
        return ;
    }
    if ( -1 == chan_idx )
    {
        ASSERT( 0 );
        return ;
    }
#endif
    /* ASSERT( 0 == gf_filv_changed ); */

    routing_table[chan_idx].filv_src_chan[mod_id] = cochan;
    gf_filv_changed = 1;

    DUMP_ROUTING_TABLE( DID_TRC, ( chan, __func__, __LINE__ ));
}
/*-------------------------------------------------------------------------------------*\
 * Entfernen des Routings für dir aus der routing_table für dieses Modul
\*-------------------------------------------------------------------------------------*/
void router_filv_del( filv_module_ids_e mod_id, int chan )
{
    int chan_idx;

    chan_idx = chan_get_idx( chan );
#if !defined(NDEBUG) 
    if ( -1 == chan_idx )
    {
        DBG( DID_ERR, ( "{%s} 0x%X is invalid ..."_LF_, chan ));
        ASSERT( 0 );
        return ;
    }
    if ( -1 == mod_id_get_prio( mod_id ))
    {
        ASSERT( 0 );
        return ;
    }
#endif
    /* ASSERT( 0 == gf_filv_changed ); */

    routing_table[chan_idx].filv_src_chan[mod_id] = CHAN_NO;

    gf_filv_changed = 1;

    DBG( DID_TRC, ( "{%s}(%d) 0x%X "_LF_, 
                __func__, 
                mod_id, 
                ( unsigned short ) chan ));

    DUMP_ROUTING_TABLE( DID_TRC, ( chan, __func__, __LINE__ ));
}
/*-------------------------------------------------------------------------------------*\
 * Übernehmen des first level Routings vom höchstpriorisierten Modul
 * Schalten aller Loops
 * Schalten der ul_chans
\*-------------------------------------------------------------------------------------*/
void router_filv( void )
{
    int chan_idx, cochan, module_id_hprio;
    int module_id, hw_looped;
    unsigned int chan_types; 

    chan_types = CHAN_T_ANALOG | CHAN_T_ISDN | CHAN_T_VOIP 
#if defined(_USE_3PTY_)
        | CHAN_T_3PTY
#endif    
        ;

    if ( gf_filv_changed )
    {
        chan_idx = 0;
        while ( routing_table[chan_idx].chan != -2 )
        {
            if ( 0 == ( chan_types & chan_get_type( routing_table[chan_idx].chan )))
            {
                chan_idx++;
                continue;
            }
            /* Finden des höchstpriorisierten Moduls */ 
            module_id_hprio = -1;
            for ( module_id=0; module_id<FILV_MODULE_N; module_id++ )
            {
                if ( CHAN_NO == routing_table[chan_idx].filv_src_chan[module_id] )
                    continue; 
                if ( -1 == module_id_hprio )
                    module_id_hprio = module_id;
                else if ( g_filv_modules[module_id].prio > g_filv_modules[module_id_hprio].prio )
                    module_id_hprio = module_id;
            }
            if ( -1 != module_id_hprio  )/* Änderung übernehmen */ 
                cochan = routing_table[chan_idx].filv_src_chan[module_id_hprio];
            else 
                cochan = CHAN_NO;  /* alle sind CHAN_NO */ 

            if (( routing_table[chan_idx].src_chan ) != cochan )
            {   
#if defined(USE_STATISTIC)
                if ( cochan == CHAN_NO || CHAN_T_TONE == chan_get_type( cochan )) 
                {
                    ab_statistic_reset( L_BLK, routing_table[chan_idx].src_chan, _TX_ );
                    ab_statistic_reset( L_UL, routing_table[chan_idx].src_chan, _TX_ );
                }
#endif
                if ( CHAN_POTS == cochan )
                { /* chan soll von POTS empfangen -> wenn POTS für senden blockiert, Ruhe einschalten */ 
                    if ( g_pots_blocked[_DST_] && module_id_hprio < g_filv_modules[FILV_SET_POTS_TIMESLOT].prio )
                    {
                        routing_table[chan_idx].filv_src_chan[FILV_SET_POTS_TIMESLOT] = OFFTIMESLOT;
                        routing_table[chan_idx].src_chan = OFFTIMESLOT;
                        DBG( DID_INFO, ( "{%s} 0x%X was blocked receiving from POTS ... "_LF_, 
                                    __func__, 
                                    ( unsigned short ) routing_table[chan_idx].chan ));
                        chan_idx++;
                        continue;
                    }
                }
                DBG( DID_INFO, ( "{%s} 0x%X old:=0x%X new:0x%X from: %d"_LF_, 
                            __func__,  
                            ( unsigned short ) routing_table[chan_idx].chan,
                            ( unsigned short ) routing_table[chan_idx].src_chan,
                            ( unsigned short ) cochan,
                            module_id_hprio ));
                 
                hw_looped = router_handle_loops( 
                        routing_table[chan_idx].chan, 
                        _SRC_, 
                        routing_table[chan_idx].src_chan, 
                        cochan );

                routing_table[chan_idx].src_chan = cochan;

                router_handle_ul_chans( 
                        routing_table[chan_idx].chan, 
                        cochan, hw_looped );

                DUMP_ROUTING_TABLE( DID_TRC, ( routing_table[chan_idx].chan, __func__, __LINE__ ));
            }
            chan_idx++;
        }
    }
    gf_filv_changed = 0;  /* wenn Änderungen gesetzt worden sind */ 
}
/*-------------------------------------------------------------------------------------*\
 * BLK-channel die nicht aktive empfangen/senden (also mit ul_chan verbunden sind) hier 
 *  verarbeiten
\*-------------------------------------------------------------------------------------*/
void router_blk( void )
{
    int i = 0;
    unsigned char *p_buf;
    int src_chan_idx;
#if defined(USE_STATISTIC)
    static unsigned long timeout = 0;

    if ( timeout < clock( ))
    {
        ab_statistic_print( CHAN_T_ISDN | CHAN_T_VOIP | CHAN_T_ANALOG );
        timeout = clock() + 1000;  /* 1000 ms */ 
    }
#endif

    /* zur BLK-Ebene */ 
    i = 0;
    while ( routing_table[i].chan != -2 )
    {
        if ( CHAN_T_VOIP == routing_table[i].type )
        {
            if ( H_CHAN_FREE != routing_table[i].h_chan[_DST_] )  /* empfangender Kanal offen? */ 
            {  /* woher bekommt dieser chan daten ? */
                src_chan_idx = chan_get_idx( routing_table[i].src_chan );
                if ( -1 == src_chan_idx )
                {   /* channel ist offen, aber noch nicht geroutet, Ruhe senden */ 
                    route_rx_put_blk( OFFTIMESLOT, i, g_silence_buf );  
                    i++; 
                    continue;
                }
                /* alle passiven (d.h. nicht aktiv getriggerten Kanäle) von denen VOIP empfängt */ 
#if defined( _USE_3PTY_ )
                if ( 0 != (( CHAN_T_VOIP | CHAN_T_3PTY | CHAN_T_TONE ) & routing_table[src_chan_idx].type ))
#else
                if ( 0 != (( CHAN_T_VOIP | CHAN_T_TONE ) & routing_table[src_chan_idx].type ))
#endif
                {  
                    get_func_t p_get_func = NULL;
                    p_get_func = ( get_func_t ) routing_table[src_chan_idx].tx_func;  
                    if ( NULL == p_get_func ) 
                    {
                        ASSERT( 0 );
                        p_buf = g_silence_buf;
                    }
                    else
                    {
                        p_get_func( i, src_chan_idx, &p_buf );
                    }
                    route_rx_put_blk( src_chan_idx, i, p_buf );
                }
                /* alle anderen Kanäle werden über rx_put und tx_get geroutet */ 
            }
#if defined( _USE_3PTY_ )
            else
            {  /* wenn BLK schon geschlossen, dieser chan aber noch in aktiver 3er-Konf. -> Daten abholen und wegschmeissen */ 
                src_chan_idx = chan_get_idx( routing_table[i].src_chan );
                if ( -1 == src_chan_idx )
                {
                    i++;
                    continue ;
                }
                if ( CHAN_T_3PTY == routing_table[src_chan_idx].type )
                {
                    int group_idx, add_idx, port_idx;
                    add_t *p_add;

                    group_idx = CHAN_GET_GROUP_IDX( routing_table[src_chan_idx].chan );
                    add_idx = CHAN_GET_ADD_IDX( routing_table[src_chan_idx].chan );
                    port_idx = CHAN_GET_PORT_IDX( routing_table[src_chan_idx].chan );

                    if (( N_ADDER_GROUPS <= group_idx ) || ( N_ADDS <= add_idx ) || ( ADD_OUT != port_idx ))
                    {
                        ASSERT( 0 );
                        return ;
                    }
                    p_add = &g_add_groups[group_idx].adds[add_idx]; 
                    add_read( p_add );
                    DBG( DID_TRC, ( "{%s} adder: 0x%x got data for closed BLK chan"_LF_, __func__, routing_table[i].chan ));
                }
            }
#endif
        }
        i++;
    }
    /* Daten von BLK-Ebene abnehmen, wenn auf passiven chan geroutet zustellen, wenn noch nicht geroutet - > abholen, verwerfen */ 
    i = 0;
    while ( routing_table[i].chan != -2 )
    {
        int j, n, dst_chans_idx[N_CHANS];
        put_func_t p_put_func = NULL;

        if ( H_CHAN_FREE != routing_table[i].h_chan[_SRC_] ) /* Senderichtung offen? */ 
        {  /* hatta dest ? */ 
            n = chan_get_dst_idxs( routing_table[i].chan, -1, dst_chans_idx );
            if ( 0 == n )
            {
                route_tx_get_blk( -1, i, &p_buf ); /* hatta nich -> Daten abholen -> wegschmeißen */ 
            }
            else if ( 2 == n )  /* 3pty: beide Empfänger müssen 3pty-EINGÄNGE sein */ 
            {
#if !defined(NDEBUG) || 1
                /* nur auf 3pty geroutet? */ 
                if ( CHAN_T_3PTY != ( routing_table[dst_chans_idx[0]].type & routing_table[dst_chans_idx[1]].type ))
                {
                    ASSERT( 0 );
                    return ;
                }
                /* nur auf 3pty-EINGÄNGE geroutet? */ 
                if (( ADD_OUT <= ( routing_table[dst_chans_idx[0]].chan & 0xf )) ||  
                    ( ADD_OUT <= ( routing_table[dst_chans_idx[1]].chan & 0xf )))
                {
                    ASSERT( 0 );
                    return ;
                }
#endif
                route_tx_get_blk( -1, i, &p_buf ); /* Daten nur einmal abholen und an zwei 3pty-Adder senden */ 
                for ( j=0; j<2; j++ )
                {
                    if ( NULL == ( p_put_func = routing_table[dst_chans_idx[j]].rx_func ))
                    {
                        ASSERT( 0 );
                        return ;
                    }
                    p_put_func( i, dst_chans_idx[j], p_buf );
                }
            }
#if !defined(NDEBUG) || 1
            else if ( 1 == n )
            {   
                if ( is_blk_open_unread( i ))              /* blk_channel der nicht gelesen wird? */ 
                {
                    route_tx_get_blk( -1, i, &p_buf );     /* Daten abholen -> wegschmeißen */ 
                }
                /* Analog und ISDN werden über ul_chans bedient und VOIP wird oben bedient */ 
                if ( 0 == ( routing_table[dst_chans_idx[0]].type & ( CHAN_T_ANALOG | CHAN_T_ISDN | CHAN_T_VOIP | CHAN_T_3PTY )))
                {
                    ASSERT( 0 );
                    return ;
                }
            }
            else
            {
                ASSERT( 0 );
                return ;
            }
#endif
        }
#if defined( _USE_3PTY_ )
        else
        { /* u.U. ist ein BLK-channel geschlossen worden, bevor eine 3-er-Konf. geschlossen worden ist -> 
             3PTY add. auf diesem Eingang mit Ruhedaten schreiben */ 
            if ( CHAN_T_VOIP == routing_table[i].type ) /* betrifft nur VOIP - channel ? */ 
            {   /* alle 3PTY-Adder-Eingänge scannen, ob sie ihre Daten vom geschlossenen channel beziehen  */ 
                unsigned int idx = 0;
                while ( routing_table[idx].chan != -2 )
                {
                    if ( CHAN_T_3PTY == routing_table[idx].type ) 
                    { /* 3PTY - Eingang */ 
                        int group_idx, add_idx, port_idx;
                        add_t *p_add;

                        group_idx = CHAN_GET_GROUP_IDX( routing_table[idx].chan );
                        add_idx = CHAN_GET_ADD_IDX( routing_table[idx].chan );
                        port_idx = CHAN_GET_PORT_IDX( routing_table[idx].chan );

                        if (( N_ADDER_GROUPS <= group_idx ) || ( N_ADDS <= add_idx ))
                        {
                            ASSERT( 0 );
                            return ;
                        }
                        if (( port_idx == ADD_IN_0 ) || ( port_idx == ADD_IN_1 ))
                        {
                            if ( routing_table[i].chan == routing_table[idx].src_chan )
                            {   /* dieser eingang empfängt vom geschlossenen channel */ 
                                p_add = &g_add_groups[group_idx].adds[add_idx]; 
                                add_add( p_add, port_idx, &g_silence_buf[0] );
                            }
                        }
                    }
                    idx++;
                }
            }
        }
#endif
        i++;
    }
    return ; 
}
/*-------------------------------------------------------------------------------------*\
 * switch loop for chan if affected by new_cochan 
 * return:
 *  -1 -> ignored
 *   0 -> off
 *   1 -> on
\*-------------------------------------------------------------------------------------*/
int router_handle_loops( int chan, chan_dir_t dir, int old_cochan, int new_cochan )
{
    unsigned int used_chan_types =
            CHAN_T_ANALOG |
#if ( CONFIG_FBOX_UBIK2 == 3 )                    
            CHAN_T_ISDN |
#endif
            0;
   
    if ( 0 == ( used_chan_types & chan_get_type( chan )) || 
      (( 0 == ( used_chan_types & chan_get_type( old_cochan ))) && ( 0 == ( used_chan_types & chan_get_type( new_cochan )))) ||
       ( old_cochan == new_cochan ))
    {
        DBG( DID_TRC, ( "{%s} ignored ..."_LF_, __func__ ));
        return -1;
    }
    DBG( DID_TRC, ( "{%s} %s 0x%X 0x%X 0x%X"_LF_,
                __func__, DIR_STR( dir ), chan, old_cochan, new_cochan ));

    if ( chan_get_type( old_cochan ) & used_chan_types )
    {
        if ( _DST_ == dir )
            local_loop_switch( chan, old_cochan, OFF );
        else
            local_loop_switch( old_cochan, chan, OFF );
    }
    /* chan == new_cochan wird intern richtig umgesetzt  */ 
    if ( chan_get_type( new_cochan ) & used_chan_types )
    {
        if ( _DST_ == dir )
            local_loop_switch( chan, new_cochan, ON );
        else
            local_loop_switch( new_cochan, chan, ON );
        /* wenn chan == new_cochan, dann ist intern keine Loop geschaltet worden -> 0 zurückgeben */ 
        if ( new_cochan != chan )
            return 1;
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
 * testet ob Analog-Codec an/ausgeschaltet werden koennen
 * Zugriff nur auf globale Variablen/States (AB_State, POTS_State)
\*-------------------------------------------------------------------------------------*/
static unsigned int DoAnalogCodecOn(int chan) {
    int slot = chan_get_slot(chan);
    if(slot != -1) {
        if(slot_is_ab(slot)) {
            if(((AB_State[slot] & CODEC_RING) == CODEC_RING) || (AB_State[slot] & (CODEC_POWERUP | CODEC_CLIP | CODEC_TGLOOP)) == 0) {
                /*--- Codecs aus wenn: es klingelt oder Clip UND Powerup ist aus ---*/
#if 0
                DBG(DID_ERR, ("{%s}Check AB-States slot=%x %s%s%s%s-> off"_LF_, __func__, slot,
                               AB_State[slot] & CODEC_CLIP    ? "CODEC_CLIP " : "",
                               AB_State[slot] & CODEC_RING    ? "CODEC_RING " : "", 
                               AB_State[slot] & CODEC_TGLOOP  ? "CODEC_TGLOOP " : "", 
                               AB_State[slot] & CODEC_POWERUP ? "CODEC_POWERUP " : ""));
#endif
                return 0;
            }
            /*--- Codecs an wenn: CLIP oder Powerup ---*/
#if 0
            DBG(DID_ERR, ("{%s}Check AB-States slot=%x %s%s%s%s-> on"_LF_, __func__, slot,
                               AB_State[slot] & CODEC_CLIP    ? "CODEC_CLIP " : "",
                               AB_State[slot] & CODEC_RING    ? "CODEC_RING " : "", 
                               AB_State[slot] & CODEC_TGLOOP  ? "CODEC_TGLOOP " : "", 
                               AB_State[slot] & CODEC_POWERUP ? "CODEC_POWERUP " : ""));
#endif
            return 1;
        } else if(slot_is_pots(slot)) {
            if(POTS_State[slot - FirstPotsCodecSlot] == ONHOOK_) {
                /*--- kein CLIP etc. ---*/ 
                /*--- DBG(DID_ERR, ("{%s}Check POTS-States slot=%x -> off"_LF_, __func__, slot)); ---*/
                return 0;
            }
            /*--- CLIP und/oder OFFHOOK ---*/
            /*--- DBG(DID_ERR, ("{%s}Check POTS-States slot=%x -> on"_LF_, __func__, slot)); ---*/
            return 1;
        } else {
#if 0
            DBG(DID_ERR, ("{%s}unknown slot = %x(%x)"_LF_, __func__, slot, chan));
            ASSERT(0); 
#endif
        }
    } else {
        DBG(DID_ERR, ("{%s}unknown chan = %x"_LF_, __func__, chan));
        ASSERT(0); 
    }
    return 0;
}

/*-------------------------------------------------------------------------------------*\
 * Setzen des Ul-StateChanges und versucht danach gleich den Chan zu (de-)aktivieren
 * mode: 0 aus 
 * mode: 1 nur Empfangen 
 * mode: 2 RX/TX 
 * mode: verodert mit 0x40: 16 KHz (nicht für HDLC verwenden!)
 * mode: verodert mit 0x80: inklusive Echocanceler (nicht für HDLC verwenden!)
\*-------------------------------------------------------------------------------------*/
void ul_channel_activate(unsigned int ul_chan, unsigned int Mode) {

    if(ul_chan >= logic_chan_MaxChan) 
    {
        DBG(DID_ERR, ("{%s}unknown chan = %#x"_LF_, __func__, ul_chan ));
        ASSERT(0);
        return;
    }

Mode |= 0x40;
    if(Mode & 0x40) {
        /*--- um DSP-Fw nicht zu verwirren: nur wenn DSP-Fw 16 Khz unterstuetzt UND Slicx ---*/
        if(BLK_Support16KHzMode() == 0 || 
        ((ul_chan != logic_chan_AnalogAB) && 
         (ul_chan != logic_chan_Manhattan1_Data) &&
         (ul_chan != logic_chan_Manhattan2_Data) )) {
            Mode &= ~0x40;      /*--- 16 KHz-Modus aus ---*/
    }
    }
    DBG( DID_INFO, ( "{%s} %s = %s %s %s"_LF_,
                __func__, 
                dbg_value( g_debug_ul_chans, ul_chan ),
                ( Mode & ~(0x80|0x40)) == 0 ? "OFF" : 
                ( Mode & ~(0x80|0x40)) == 1 ? "RX"  :
                ( Mode & ~(0x80|0x40)) == 2 ? "RX/TX" : "???", 
                  Mode & 0x80 ? "EC" : "" ,
                  Mode & 0x40 ? "16 KHZ" : "" ));
    
    UlChan[ul_chan].ChangeMode      = Mode;
    UlChan[ul_chan].ChangeCountdown = 0;
    ul_channel_statechange(); /*--- versuche Änderungen sofort zu übernehmen ---*/
}
/*-------------------------------------------------------------------------------------*\
 * De-/Aktiviert Ul-Channel entsprechend ChangeState
 * Dabei wird aber zusätzlich bei den Analog-Channels darauf geachtet, dass dies 
 * auch entsprechend Modi(AB_State, POTS_State) der CLIP_ONHOOK etc.!!! erlaubt ist/gemacht werden muss
\*-------------------------------------------------------------------------------------*/
static void ul_channel_statechange(void) {
    int ul_chan;

    for(ul_chan = logic_chan_D_Kanal_TE; ul_chan < logic_chan_MaxChan; ul_chan++) {
       unsigned int Mode;
       Mode = UlChan[ul_chan].ChangeMode; 
       if(ul_chan != logic_chan_D_Kanal_TE && ul_chan != logic_chan_D_Kanal_NT) { 
           /*--- nicht fuer D-Kanäle ---*/
           int chan = ul_chan_get_chan(ul_chan);

           if ( CHAN_POTS == chan && 0 == N_POTS ) 
               continue ;
           if ( chan & 0x80 && 0 == N_SLICS )
               continue ;

           if((chan_get_type(chan) & CHAN_T_ANALOG) == CHAN_T_ANALOG) {
               unsigned CodecMode = DoAnalogCodecOn(chan); 
               if(CodecMode && Mode == 0) {
                   /*--- POTS-Codec muss zumindest Rx-seitig angeschaltet sein (fuer CLIP-Erkennung ONHOOK) ! ---*/
                   UlChan[ul_chan].ChangeCountdown = 0;
                   Mode = 1;
               } else if(CodecMode == 0 && Mode) {
                   /*--- AB-Codecs auslassen (noch RING) ! ---*/
                   UlChan[ul_chan].ChangeCountdown = 0;
                   Mode = 0;
               }
           }
       }
       if(UlChan[ul_chan].ActMode != Mode) {
           if(UlChan[ul_chan].ActMode > Mode) {
               if(UlChan[ul_chan].ChangeCountdown == 0) { 
                   /*--- Countdown setzen ---*/ 
                   UlChan[ul_chan].ChangeCountdown = CA_MSEC() | 1;
               }
               /*--- den Abbau verzögern ---*/
               if((UlChan[ul_chan].ChangeCountdown + ULCHAN_DELAY) > CA_MSEC()){
                   if((UlChan[ul_chan].ActMode & 0x80) && (Mode & 0x80) == 0) {
                       /*--- EchoCanceler sofort aus! ---*/
                       UlChan[ul_chan].ActMode &= ~0x80;
                       ISDNUL_Activate(ul_chan, (UlChan[ul_chan].ActMode));
                   }
                   continue;
               }
           }
           if (ISDNUL_Activate(ul_chan, Mode) == 1)
           {
               if(Mode > 1 && UlChan[ul_chan].ActMode <= 1) {
                   /*--- nur wenn Tx WIRKLICH neu dazukommt triggern (weniger XDU's/OVR) ---*/
                   ISDNUL_TxTrigger( ul_chan );
               }
               UlChan[ul_chan].ActMode         = Mode;
               UlChan[ul_chan].ChangeCountdown = 0;
           }
       }
   }
}
/*-------------------------------------------------------------------------------------*\
 * upper layer channel ein/aus
\*-------------------------------------------------------------------------------------*/
void router_handle_ul_chans( int chan, int cochan, int hw_looped )
{
    int ul_chan, mode16Khz; 
    const unsigned int used_chan_types =
            CHAN_T_ANALOG |
#if ( CONFIG_FBOX_UBIK2 == 3 )                    
            CHAN_T_ISDN |
#endif
            0;
    DBG( DID_INFO, ( "{%s} 0x%X <- 0x%X (%s)"_LF_,
                __func__, chan, cochan, hw_looped == 1 ? "hwloop" : "\"no hwloop\"" ));

    if ( 0 != ( used_chan_types & chan_get_type( chan ))) 
    {
        ul_chan = chan_get_ul_chan( chan, NULL);
        chan_reset_mod16KHz_ifnotpossible(chan, cochan); /*--- hier 16 KHz ueberhaupt möglich ??  ---*/
        chan_get_ul_chan( cochan, &mode16Khz );          /*--- der Wunsch, das 16 KHz steht im VOIP-Channel, nicht im Analog-Channel ---*/
        mode16Khz = mode16Khz ? 0x40 : 0;
        if ( -1 == chan_get_idx( cochan )) /* ul_chan deaktivieren */ 
        {
            ul_channel_activate( ul_chan, 0 );
        }
        else if ( 1 == hw_looped ) /* wenn HW-loop, dann nur horchen, d.h. RX vom FPGA hochreichen */ 
        {
            ul_channel_activate( ul_chan, 1 );
        }
        else
        {
            int cochan_type = chan_get_type( cochan );
            if ( 0 != (( CHAN_T_VOIP | CHAN_T_3PTY ) & cochan_type))  /* EC nur einschalten wenn VOIP nach extern, sonst u.U. durch EC-Reset DTMF-Verlust */ 
                ul_channel_activate( ul_chan, 0x82 | mode16Khz);
            else
                ul_channel_activate( ul_chan, 0x02 | mode16Khz);
        }
    }
    else
    {
        DBG( DID_INFO, ( "{%s} chan %#x ignored ..."_LF_, __func__, chan ));
    }
    /* cochan musss ggf. auch eingeschaltet werden */ 
    if (( 0 != ( used_chan_types & chan_get_type( cochan ))) && 1 != hw_looped ) /* wenn HW-loop, dann nur horchen, d.h. RX vom FPGA hochreichen */ 
    {
        ul_chan = chan_get_ul_chan( cochan, &mode16Khz);
        mode16Khz = mode16Khz ? 0x40 : 0;
        if ( -1 == ul_chan )
        {
            ASSERT( 0 );
            return ;
        }
        if ( 0 != (( CHAN_T_VOIP | CHAN_T_3PTY ) & chan_get_type( chan )))  /* EC nur einschalten wenn VOIP nach extern, sonst u.U. durch EC-Reset DTMF-Verlust */ 
            ul_channel_activate( ul_chan, 0x82 | mode16Khz);
        else
            ul_channel_activate( ul_chan, 0x02 | mode16Khz);
    }
    else
    {
        DBG( DID_INFO, ( "{%s} cochan %#02x ignored ..."_LF_, __func__, cochan ));
        return;
    }
}
/*-------------------------------------------------------------------------------------*\
 * wenn der Empfänger AB/POTS/ISDN -Gegenstelle ist, dann Loop durch HW
 * hier nur dummy, für den Fall, dass channel trotzdem läuft
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_pots( int dst_not_used, int src_not_used, unsigned char **buf )
{
    ARG_NOT_USED( dst_not_used );
    ARG_NOT_USED( src_not_used );
    *buf = g_silence_buf;
    return UL_VOIP_TRANSFERSIZE; 
}
/*-------------------------------------------------------------------------------------*\
 *-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_ab( int dst_not_used, int src_not_used, unsigned char **buf )
{
    ARG_NOT_USED( dst_not_used );
    ARG_NOT_USED( src_not_used );
    *buf = g_silence_buf;
    return UL_VOIP_TRANSFERSIZE; 
}
/*-------------------------------------------------------------------------------------*\
 * Funktionen zum Senden von VOIP zu AB/POTS/TE/NT/VOIP
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_blk( int dst_chan_idx, int src_chan_idx, unsigned char **buf )
{
    unsigned Len, mode16Khz;
#if !defined(NDEBUG)
    int dst_chan;
#endif/*--- #if !defined(NDEBUG) ---*/

    if ( -1 >= src_chan_idx )
    {
        ASSERT( 0 );
        return 0;
    }
#if !defined(NDEBUG)
    if ( -1 >= dst_chan_idx )
        dst_chan = CHAN_NO;
    else
        dst_chan = routing_table[dst_chan_idx].chan;
#else
    ARG_NOT_USED( dst_chan_idx );
#endif

    if ( pBLK_TO_ISDN_TxGetBuffer == NULL ) 
    {
        ASSERT( 0 );
        Len = route_tx_get_silence( dst_chan_idx, -1, buf );
        goto TX_GET_BLK_EXIT;
    }
    if ( H_CHAN_FREE >= routing_table[src_chan_idx].h_chan[_SRC_] )  /* erst wenn Blk_Open auch buffer zu BLK senden */ 
    {
        Len = route_tx_get_silence( dst_chan_idx, -1, buf );
        goto TX_GET_BLK_EXIT;
    }
    mode16Khz = (dst_chan_idx != -1) ? routing_table[dst_chan_idx].mode16KHz : 0;
    Len =  pBLK_TO_ISDN_TxGetBuffer( routing_table[src_chan_idx].h_chan[_SRC_], buf, mode16Khz);

#if !defined(NDEBUG)
    ASSERT(routing_table[src_chan_idx].h_chan[_SRC_] < CHAN_MAX);
    ASSERT(routing_table[src_chan_idx].h_chan[_SRC_] >= 0);
    if(Len)BLK_TxPacketSum[routing_table[src_chan_idx].h_chan[_SRC_]]++;
    /* XPRINTF(( "(3) %X < %X\n", dst_chan_idx <= -1 ? CHAN_NO : routing_table[dst_chan_idx].chan, routing_table[src_chan_idx].chan ));  */
#endif/*--- #if !defined(NDEBUG) ---*/
TX_GET_BLK_EXIT:
#if defined(USE_STATISTIC)
    ab_statistic_add_call( L_BLK, dst_chan, _TX_, routing_table[src_chan_idx].chan, ( short * ) *buf );
#endif
    return Len;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_silence( int dst_chan_idx, int src_chan_idx, unsigned char **buf )
{
    *buf = g_silence_buf;
    return slot_rxtxlen(src_chan_idx, dst_chan_idx); 
}
/*-------------------------------------------------------------------------------------*\
 * hier online buffer mit CLIP-Daten erzeugen
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_clip( int dst_not_used, int src_not_used, unsigned char **buf )
{
#if defined(_V23CLIP_ )
    int i;
    ARG_NOT_USED( dst_not_used );
    ARG_NOT_USED( src_not_used );

    if ( 0 == g_clip_is_running ) 
        return route_tx_get_silence( -1, -1, buf );
    g_idx_clip_buf = 0; 
    for ( i=0; i<V23_BLOCKSIZE; i++ )
    {/* every call a 8 kHz FSK sample  */ 
        if ( _END_V23_ == V23sendFSK( ))  /* hier erfolgt g_idx_clip_buf++ */ 
        { /* mit Ruhe auffüllen */ 
            while ( g_idx_clip_buf < V23_BLOCKSIZE )
               g_clip_buf[g_idx_clip_buf++] = 0; 
            break;
        }
    }
    ASSERT( g_idx_clip_buf == V23_BLOCKSIZE );
    *buf = ( unsigned char * ) &g_clip_buf[0];
    return UL_VOIP_TRANSFERSIZE;
#else
    return route_tx_get_silence( -1, -1, buf );
#endif
}
/*-------------------------------------------------------------------------------------*\
 * senden von DTMF
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_dtmf( int dst_chan_idx, int src_chan_idx, unsigned char **buf )
{
    int slot; 

    /* XPRINTF( ( "0x%X < 0x%X\n", routing_table[dst_chan_idx].chan, routing_table[src_chan_idx].chan )); */
    if ( -1 == ( slot = chan_get_slot( routing_table[dst_chan_idx].chan )))
    {
        ASSERT( 0 );
        return route_tx_get_silence( dst_chan_idx, src_chan_idx, buf );
    }
    *buf = dtmf_get_next_block( slot, UL_VOIP_TRANSFERSIZE );
    if ( NULL == *buf )
    {
        /* ASSERT( 0 ); */
        return route_tx_get_silence( dst_chan_idx, src_chan_idx, buf );
    }
    return UL_VOIP_TRANSFERSIZE; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int route_tx_get_tone( int dst_chan_idx, int src_chan_idx, unsigned char **buf )
{
    *buf = tone_get_next_block( dst_chan_idx, src_chan_idx );
    if ( NULL == *buf )
        return route_tx_get_silence( dst_chan_idx, -1, buf );
    return slot_rxtxlen(src_chan_idx, dst_chan_idx); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void route_rx_put_pots( int src_chan_idx, int dst_chan_idx, unsigned char *buf_not_used )
{
    ARG_NOT_USED( src_chan_idx );
    ARG_NOT_USED( dst_chan_idx );

    return ; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void route_rx_put_ab( int src_chan_idx, int dst_chan_idx, unsigned char *buf_not_used )
{
    ARG_NOT_USED( src_chan_idx );
    ARG_NOT_USED( dst_chan_idx );

    return ;
}
/*-------------------------------------------------------------------------------------*\
 * Daten in blk_router kopieren, dort werden sie für die offenen channel ausgelesen
\*-------------------------------------------------------------------------------------*/
void route_rx_put_blk( int src_chan_idx, int dst_chan_idx, unsigned char *p_buf )
{
#if !defined(NDEBUG)
    int src_chan;
    if ( -1 >= src_chan_idx )
        src_chan = CHAN_NO;
    else
        src_chan = routing_table[src_chan_idx].chan;
#else
    ARG_NOT_USED( src_chan_idx );
#endif

    ASSERT( NULL != pBLK_TO_ISDN_RxPutBuffer );

    if ( pBLK_TO_ISDN_RxPutBuffer == NULL ) 
        return;
    if ( H_CHAN_FREE == routing_table[dst_chan_idx].h_chan[_DST_] )
        return ; 

#if !defined(NDEBUG)
    ASSERT(routing_table[dst_chan_idx].h_chan[_DST_] < CHAN_MAX);
    ASSERT(routing_table[dst_chan_idx].h_chan[_DST_] >= 0);
    BLK_RxPacketSum[routing_table[dst_chan_idx].h_chan[_DST_]]++;
    /* XPRINTF(( "(2) %X > %X\n", src_chan, routing_table[dst_chan_idx].chan ));  */
#endif/*--- #if !defined(NDEBUG) ---*/
    /*--- CA_PRINTF("call BLK_TO_ISDN_RxPutBuffer src_chan_idx=%x dst_chan_idx=%x len=%u\n", src_chan_idx, dst_chan_idx, slot_rxtxlen(src_chan_idx, dst_chan_idx)); ---*/
    pBLK_TO_ISDN_RxPutBuffer( 
            routing_table[dst_chan_idx].h_chan[_DST_], 
            p_buf, 
            slot_rxtxlen(src_chan_idx, dst_chan_idx));

#if defined(USE_STATISTIC)
    ab_statistic_add_call( L_BLK, routing_table[dst_chan_idx].chan, _RX_, src_chan, ( short * ) p_buf );
#endif
}

/*-------------------------------------------------------------------------------------*\
 * FIXME: notwendig?
 * ruhe nach oben geben, der Block von Unten wird weggeschmissen
\*-------------------------------------------------------------------------------------*/
void route_rx_put_silence( int src_chan_idx, int dst_chan_idx, unsigned char *p_not_used )
{
    ARG_NOT_USED( src_chan_idx );
    ARG_NOT_USED( dst_chan_idx );

    ASSERT( 0 );
    
    return ;

    ASSERT( pBLK_TO_ISDN_RxPutBuffer != NULL ); 
    if ( pBLK_TO_ISDN_RxPutBuffer == NULL ) 
        return;

    pBLK_TO_ISDN_RxPutBuffer( routing_table[dst_chan_idx].h_chan[_DST_], g_silence_buf, slot_rxtxlen(src_chan_idx, dst_chan_idx));  
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *get_route_funct( int chan, int dir )
{
    int i = 0;

    ASSERT( dir == _SRC_ || dir == _DST_ );

    while ( routing_table[i].chan != -2 )
    {
        if ( routing_table[i].chan == chan )
        {
            if ( dir == _DST_ )
                return routing_table[i].rx_func;
            else if ( dir == _SRC_ ) 
                return routing_table[i].tx_func;
            ASSERT( 0 );
            return NULL;
        }
        i++; 
    }
    ASSERT( 0 );
    return NULL;
}
#if (CONFIG_FBOX_UBIK2 == 3)
/*-------------------------------------------------------------------------------------*\
 * rxchan soll von txchan empfangen
 * rxchan: nur isdn 0, 1, 4, 5
 * txchan: kann auch analog sein!
\*-------------------------------------------------------------------------------------*/
static void isdn_loop_switch( unsigned char rxchan, unsigned char txchan )
{
    unsigned char reg, regval, shift, val, SlotOffset = 0;

    if((N_SLICS != 0) || ( 0 != N_POTS)) 
        SlotOffset = 4; /*--- 7170 ISDN-Slots um N_SLIC + N_POTS = 4 verschoben ---*/

    switch(rxchan) {
        case 0:    reg = REG_PCM_CTRL_TE; shift = 0; break; 
        case 1:    reg = REG_PCM_CTRL_TE; shift = 4; break; 
        case 4:    reg = REG_PCM_CTRL_NT; shift = 0; break; 
        case 5:    reg = REG_PCM_CTRL_NT; shift = 4; break; 
        default: ASSERT(0); return;
    }
    switch(txchan) {
        case 0:    val = 0 + SlotOffset; break;
        case 1:    val = 1 + SlotOffset; break;
        case 4:    val = 2 + SlotOffset; break;
        case 5:    val = 3 + SlotOffset; break;
        case 6:    val = 0; break; /*--- POTS = Slot 0 ---*/
        case 0x81: val = 1; break; /*--- AB1  = Slot 1 ---*/ 
        case 0x82: val = 2; break; /*--- AB2D = Slot 2 ---*/ 
        case 0x83: val = 3; break; /*--- AB3  = Slot 3 ---*/ 
        default: ASSERT(0); return;
    }

    regval  = fpga_read( reg );
    regval &= ~(0xF << shift);
    regval |= val << shift;

    DBG( DID_ERR, ( "{%s} 0x%02X 0x%02X" _LF_, __func__, reg, regval ));

    fpga_write( reg, regval ); 
}
/*-------------------------------------------------------------------------------------*\
 * rxchan soll von txchan empfangen
 * rxchan: nur analog 6, 81, ...
 * txchan: kann auch isdn sein!
\*-------------------------------------------------------------------------------------*/
static void analog_loop_switch( unsigned char rxchan, unsigned char txchan )
{
    reg_codec_cfg_t s_reg_codec;
    fpga_reg_offs_t reg = REG_NO;
    unsigned int val;
    /*--- DBG( DID_ERR, ( "{%s} analog_loop_switch(%x, %x)" _LF_, __func__, rxchan, txchan )); ---*/

    if((N_SLICS == 0) && ( 0 == N_POTS)) return; /* wegen 5012, die S0-Register gespiegelt hat */

    switch(rxchan) {
        case 6:    reg = REG_CODEC_POTS;  break;
        case 0x81: reg = REG_CODEC_SLIC1; break;
        case 0x82: reg = REG_CODEC_SLIC2; break;
        case 0x83: reg = REG_CODEC_SLIC3; break;  /*--- 7170 ---*/
        default: 
            if ( 0 == ( rxchan & 0x80 ) || ( rxchan >= ( N_VALID_SLOTS + 0x80 )))
            {
                ASSERT(0); 
            }
            return;
    }

    switch(txchan) {
        case 0:    val = 4; break;  /*--- 7170: TE1 = Slot 4 ---*/
        case 1:    val = 5; break;  /*--- 7170: TE2 = Slot 5 ---*/
        case 4:    val = 6; break;  /*--- 7170: NT1 = Slot 6 ---*/
        case 5:    val = 7; break;  /*--- 7170: NT2 = Slot 7---*/
        case 6:    val = 0; break;  /*--- 71720/7170: POTS = Slot 0---*/ 
        case 0x81: val = 1; break;  /*--- 71720/7170: AB1 = Slot 1 ---*/ 
        case 0x82: val = 2; break;  /*--- 71720/7170: AB2 = Slot 1 ---*/ 
        case 0x83: val = 3; break;  /*--- 7170:       AB3 = Slot 3 ---*/ 
        default: ASSERT(0); return;
    }
    
    if ( REG_NO == reg )
    {
        ASSERT( 0 );
        return ;
    }
    
    s_reg_codec.r           = fpga_read( reg ); 
    s_reg_codec.b.rx_off    = 0;
    s_reg_codec.b.tx_off    = 0;
    s_reg_codec.b.loop_mode = val;
    DBG( DID_ERR, ( "{%s} 0x%X 0x%X" _LF_, __func__, reg, s_reg_codec));
    fpga_write( reg, s_reg_codec.r ); 
}
/*-------------------------------------------------------------------------------------*\
 * slot: slot resource
 * rxchan: empfaenger, fuer den die loop geschaltet wird [0 ... 10]
 * txchan: Sender chan
 * rxchan == txchan: loops werden ausgeschaltet 
\*-------------------------------------------------------------------------------------*/
void isdnanalog_loop( unsigned char rxchan, unsigned char txchan )
{
    if ( CHAN_T_ISDN == chan_get_type( rxchan )) {
        /* 5012: SO-TE1/2=0/1, S0_NT1/2=4/5 -> 0/1/2/3 */ 
        if ( CHAN_T_ISDN   != chan_get_type( txchan ) &&
             CHAN_T_ANALOG != chan_get_type( txchan ))
        {
            DBG( DID_ERR, ( "{%s} 0x%X invalid -> loop off" _LF_, __func__, txchan ));
            txchan = rxchan;
        }
        DBG( DID_ROUTE, ( "{%s} 0x%02X will receive from 0x%02X" _LF_, __func__, rxchan, txchan ));
        isdn_loop_switch( rxchan, txchan );  /* rxchan empfängt die daten von txchan */ 
    } else if(CHAN_T_ANALOG == chan_get_type( rxchan )) {
        if ( CHAN_T_ANALOG != chan_get_type( txchan ) && 
             CHAN_T_ISDN   != chan_get_type( txchan ))
        {
            DBG( DID_ERR, ( "{%s} 0x%X invalid -> loop off" _LF_, __func__, txchan ));
            txchan = rxchan;
        }
        DBG( DID_ROUTE, ( "{%s} 0x%02X will receive from 0x%02X" _LF_, __func__, rxchan, txchan ));
        analog_loop_switch( rxchan, txchan);
    } else {
        DBG( DID_ERR, ( "{%s} 0x%X invalid -> ignored" _LF_, __func__, rxchan ));
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void route_init( void )
{
    int i,j;
    DBG( DID_INFO, ( "{%s} ... "_LF_, __func__ ));
    i = 0;
    while ( routing_table[i].chan != -2 )
    {
         routing_table[i].h_chan[_SRC_] = -1;
         routing_table[i].h_chan[_DST_] = -1;
         routing_table[i].src_chan = CHAN_NO;
         routing_table[i].mode16KHz = 0;
         gf_filv_changed = 0;
         for ( j=0; j<FILV_MODULE_N; j++ )
         {
             routing_table[i].filv_src_chan[j] = CHAN_NO;
             routing_table[i].filv_src_chan[j] = CHAN_NO;
         }
#if (CONFIG_FBOX_UBIK2 == 3)
         if ((( CHAN_T_ANALOG & routing_table[i].type ) && ( MAX_SLOTS > ( routing_table[i].chan & ~0x80 ))) || 
             ( CHAN_T_ISDN & routing_table[i].type )) 
             isdnanalog_loop( routing_table[i].chan, routing_table[i].chan );
#elif (CONFIG_FBOX_UBIK2 == 2)
         if ( CHAN_T_ANALOG & routing_table[i].type )
            codec_switch_loop( chan_get_slot( routing_table[i].chan ), _SRC_, OFF );
#endif
         
         i++;
    }
    for ( j=0; j<N_VALID_SLOTS; j++ )
    {
        g_slot_chans[j][_DST_] = CHAN_NO;
        g_slot_chans[j][_SRC_] = CHAN_NO;
    }
    g_pots_blocked[0] = g_pots_blocked[1] = FALSE;
    
#if defined( _USE_3PTY_ )
    add_init( );
#endif
}
/*-------------------------------------------------------------------------------------*\
 * Sende-Daten fuer dst_chan abholen
 * bchan: destination channel 
\*-------------------------------------------------------------------------------------*/
unsigned int tx_get_next_buf( int dst_chan, unsigned char **buf )
{
    get_func_t p_route_funct = NULL;
    unsigned int len = 0;
    int src_chan = CHAN_NO, dst_chan_idx, src_chan_idx = -1;
    *buf = NULL;

    if ( -1 == ( dst_chan_idx = chan_get_idx( dst_chan )))  /* index in routing_table */ 
    {
        ASSERT( "invalid dst_chan ..." == 0 );
        goto TX_GET_EXIT;
    }
    src_chan = routing_table[dst_chan_idx].src_chan;

    if ( -1 == ( src_chan_idx = chan_get_idx( src_chan )))  /* index in routing_table */ 
        goto TX_GET_EXIT;

    p_route_funct = ( get_func_t ) routing_table[src_chan_idx].tx_func;  
    if ( NULL == p_route_funct ) 
    {
        goto TX_GET_EXIT;
    }
    len = p_route_funct( dst_chan_idx, src_chan_idx, buf );
    /* wenn blk-ebene noch nicht aktiviert -> dann IMMER Ruhe */ 
    if ( len == 0 || NULL == *buf )
    {
        len = 0;
#if !defined(NDEBUG) /* FIXME */ 
        if ( src_chan != dst_chan ) 
        {
            DBG( DID_ERR, ( "[TX] 0x%X <- 0x%X tx_get failed"_LF_, 
                        ( unsigned short ) dst_chan,
                        ( unsigned short ) src_chan  ));
        }
#endif
        goto TX_GET_EXIT;
    }
TX_GET_EXIT:
    if ( 0 == len || -1 == src_chan_idx )
    {
        len = route_tx_get_silence( dst_chan_idx, -1, buf );
        src_chan_idx = chan_get_idx( OFFTIMESLOT );
    }
#if defined(USE_STATISTIC)
    if ( -1 == src_chan_idx ) 
        src_chan = OFFTIMESLOT;
    else
        src_chan = routing_table[src_chan_idx].chan;

    ab_statistic_add_call( L_UL, dst_chan, _TX_, src_chan, ( short * ) *buf );
#endif
    return len;
}
/*-------------------------------------------------------------------------------------*\
 * Daten vom DSP zustellen
\*-------------------------------------------------------------------------------------*/
void rx_put_next_buf( int src_chan, unsigned char *p_rx_data )
{
    put_func_t p_route_funct = NULL;
    int n, i, src_chan_idx;
    int dst_chans_idx[N_CHANS], *p_dest_chans_idx = &dst_chans_idx[0];
    int _dst_chans_idx[N_CHANS], _n = 0;

    ASSERT( NULL != p_rx_data );

    src_chan_idx = chan_get_idx( src_chan );
#if !defined(NDEBUG)
    if ( -1 == src_chan_idx )
    {
        ASSERT( 0 );   
        return ;
    }
#endif
    
    /* welche chans bekommen ihre Daten von hier */ 
    n = chan_get_dst_idxs( src_chan, -1, dst_chans_idx );
    
    /* auf DTMF und auf Töne scannen */ 
    if ( src_chan & 0x80 )
    {
#if defined(MIPS_DTMFSCAN)
        if(capi_oslib_local_ec & 2) {
            dtmf_scan( src_chan & ~0x80, ( short * ) p_rx_data, UL_VOIP_TRANSFERSIZE / 2 );
        }
#endif/*--- #if defined(MIPS_DTMFSCAN) ---*/
#if defined(_USE_LMR_)
        lmr_scan( src_chan & ~0x80, ( short * ) p_rx_data, UL_VOIP_TRANSFERSIZE / 2 );
#endif
    }
    else if ( CHAN_POTS == src_chan )
    {
        int slot = chan_get_slot(src_chan);
        /* if ( CHAN_NO == dst_chan && ! g_clip_detect_on  ) [+ wenn nicht geroutet -> Ruhe für tuut_filter +]  */
        if(slot == -1 || POTS_State[slot - FirstPotsCodecSlot] == ONHOOK_) {  /* falls POTS inaktiv -> Ruhebuffer */ 
            p_rx_data = g_silence_buf;
        }
        Test_POTS_CLIP_And_Busy( 0, 0, /* hier muss als slot = 0 übergeben werden !! */ 
            p_rx_data, UL_VOIP_TRANSFERSIZE / 2 );
    }
#if ( CONFIG_FBOX_UBIK2 == 2 )
    else 
    {
        ASSERT( 0 );
        return ;
    }
#endif
#if 1
    /* Verhindern, dass Daten zum Blk des cochan, wenn via cross-loop geschaltet ( AB/TE/NT untereinander ) 
     * !!! hier werden auch die Verweise auf sich selbst gelöscht FIXME: löschen 
     * d.h. hier werden Daten nur aktiv weitergegeben an VOIP und 3PTY */ 
    _n = 0;
    for ( i=0; i<n; i++ )
    {
        if ( 0 == (( CHAN_T_ANALOG | CHAN_T_ISDN ) & routing_table[dst_chans_idx[i]].type ))
        {
            _dst_chans_idx[_n] = dst_chans_idx[i];
            _n++;
        }
    }
    p_dest_chans_idx = &_dst_chans_idx[0];
    n = _n;
    /* Rx-Daten immer an eigenen Block-Channel hochreichen (Closed wird in route_rx_put_blk abgefangen) */ 
    p_dest_chans_idx[n] = src_chan_idx;
    n++;
#else
    /*-------------------------------------------------------------------------------------*\
     Fall: es wurde ein ISDN_Activate von BLK-Ebene gemacht ohne SetTimeSlot 
           (z.B. reines HDLC /BitTransp für ISDN-Fax!). In dem Fall gibt es keine Slots! 
           Dies gilt nicht für die AB's aber für POTS !!!
    \*-------------------------------------------------------------------------------------*/
    if ((( routing_table[src_chan_idx].chan == CHAN_POTS ) ||  /* Durchwahl: Rx immer zur Blockebene durchreichen, geschlosserner BLK_CHAN wird in  */ 
        ( routing_table[src_chan_idx].chan == BCHAN_B1 ) ||   /* rx_put_blk abgefangen */ 
        ( routing_table[src_chan_idx].chan == BCHAN_B2 )) && 
        ( routing_table[src_chan_idx].src_chan != src_chan ) &&
        ( n < 2 ))
    {
        dst_chans_idx[n++] = src_chan_idx;
        ASSERT( n < 3 );
    }
#endif
    for ( i=0; i<n; i++ )
    {  
#if !defined(NDEBUG)

#if defined(_USE_3PTY_)
        if ( 0 == (( CHAN_T_ISDN | CHAN_T_VOIP | CHAN_T_ANALOG | CHAN_T_3PTY ) &  routing_table[p_dest_chans_idx[i]].type ))
#else
        if ( 0 == (( CHAN_T_ISDN | CHAN_T_VOIP | CHAN_T_ANALOG ) &  routing_table[p_dest_chans_idx[i]].type ))
#endif
        {
            DBG( DID_ERR, ( "{%s} 0x%X %d %d 0x%X" _LF_, __func__, src_chan, i, n, p_dest_chans_idx[i]));
            ASSERT( 0 );
            return ;
        }
#endif
        p_route_funct = routing_table[p_dest_chans_idx[i]].rx_func;
        if ( NULL == p_route_funct ) 
        {
            DBG( DID_ERR, ( "{%s} 0x%X %d %d 0x%X" _LF_, __func__, src_chan, i, n, p_dest_chans_idx[i]));
            ASSERT( 0 );
            return ;
        }
        p_route_funct( src_chan_idx, p_dest_chans_idx[i], p_rx_data );
#if defined(USE_STATISTIC)
        ab_statistic_add_call( L_UL, routing_table[src_chan_idx].chan, _RX_, routing_table[p_dest_chans_idx[i]].chan, ( short * ) p_rx_data );
#endif
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int fpga_is_initialized( void )
{
    if ( FPGA_initialized == TRUE && POTS_initialized == TRUE )
        return 1;
    else
        return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned char dtmf_get_id( unsigned char dtmf_ch )
{
    unsigned char id;

    if ( dtmf_ch >= '1' && dtmf_ch <= '9' )
        id = dtmf_ch - '0';
    else if ( dtmf_ch == '0' )
        id = 10;
    else if ( dtmf_ch == '*' )
        id = 11;
    else if ( dtmf_ch == '#' )
        id = 12;
    else if ( dtmf_ch >= 'A' && dtmf_ch <= 'D' ) 
        id = dtmf_ch - 'A' + 13;
    else if ( dtmf_ch == 'T' )
        id = 17;
    else
    {
        ASSERT( 0 );
        return NO_DTMF;
    }
    return id;
}
/*-------------------------------------------------------------------------------------*\
 * hier senden triggern 
 * slot ist immer analog slot, 
\*-------------------------------------------------------------------------------------*/
void dtmf_start_send( int slot, char DTMFTone )
{
    unsigned dtmf_idx = 0;
    int chan;

    DBG( DID_TRC, ( "{%s} (%d) %c"_LF_, __func__, slot, DTMFTone ));  

    if ( -1 == slot_is_analog( slot ))
    {
        ASSERT( 0 );
        return ; 
    }

    dtmf_idx = dtmf_get_id( DTMFTone );
    if ( dtmf_idx == NO_DTMF )
    {
        ASSERT( 0 );
        return ;
    }

    dtmf_ctrl[slot].dtmf_idx = dtmf_idx - 1;  /* Tabelle fängt mit 0 an */ 
    dtmf_ctrl[slot].ptr = ( char * ) g_dtmfs[dtmf_ctrl[slot].dtmf_idx];

    chan = slot_get_chan( slot, _SRC_ );
    if ( -1 >= chan || -1 == chan_get_idx( chan ))
    {
        ASSERT( 0 );
        return ;
    }
    /* Senden auf chan einschalten */ 
    router_filv_set( FILV_DTMF_GEN, chan, CHAN_DTMF );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *dtmf_get_next_block( int slot, unsigned bytes )
{
    char *p_dtmf;

    if ( -1 >= slot || MAX_SLOTS <= slot )
    {
        ASSERT( 0 );
        return NULL; 
    }
    if ( dtmf_ctrl[slot].dtmf_idx == -1 )
        return NULL;
    if ( NULL == ( p_dtmf = dtmf_ctrl[slot].ptr ))
        return NULL;
    dtmf_ctrl[slot].ptr += bytes;  /* samples sind short  */ 
    if ( dtmf_ctrl[slot].ptr >= ( char * ) g_dtmfs[dtmf_ctrl[slot].dtmf_idx + 1]) /* > alle Samples gesendet? */ 
    {
       dtmf_ctrl[slot].dtmf_idx = -1;
    }
    return p_dtmf;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_stop_send( int slot )
{
    int chan;
    DBG( DID_TRC, ( "{%s} (%d)"_LF_, __func__, slot ));  
    if ( -1 >= slot || MAX_SLOTS <= slot )
    {
        ASSERT( 0 );
        return ; 
    }
    dtmf_ctrl[slot].dtmf_idx = -1;
    chan = slot_get_chan( slot, _SRC_ );
    router_filv_set( FILV_DTMF_GEN, chan, CHAN_NO );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_scan_init( void )
{
    unsigned slot;

    DBG( DID_TRC, ( "{%s}"_LF_, __func__ ));
    for ( slot=FirstABCodecSlot; slot<MaxABCodecSlot; slot++ )
    {
#if defined(MIPS_DTMFSCAN)
        if(capi_oslib_local_ec & 2) {
            Block_InitDTMF( slot );
        }
#endif/*--- #if defined(MIPS_DTMFSCAN) ---*/
        DTMF_Value[slot] = NO_DTMF; 
    }
}
/*-------------------------------------------------------------------------------------*\
 * RX: intialisieren des Empfanges von DTMFs via Goertzel 
\*-------------------------------------------------------------------------------------*/
void dtmf_scan_reset_slot( int slot )
{
    DBG( DID_TRC, ( "{%s} (%d)"_LF_, __func__, slot ));
    if ( -1 >= slot || MAX_SLOTS <= slot )
    {
        ASSERT( 0 );
        return ; 
    }
#if defined(MIPS_DTMFSCAN)
    if(capi_oslib_local_ec & 2) {
        Block_InitDTMF( slot );
    }
#endif/*--- #if defined(MIPS_DTMFSCAN) ---*/
    DTMF_Value[slot] = NO_DTMF; 
}
#if defined(MIPS_DTMFSCAN)
/*-------------------------------------------------------------------------------------*\
 * chan: logische Kanäle von ubik2 - Treiber
\*-------------------------------------------------------------------------------------*/
unsigned char dtmf_scan( int slot, short *p_buf, unsigned len )
{
    unsigned char res = NO_DTMF;
    unsigned i;

    if(slot == -1) {
        return 0;
    }
    for ( i=0; i<len; i+=2 ) /* nur mit 4 kHz aufrufen */ 
    {
        long pcm;
        pcm = (( long ) p_buf[i] ) >> 3;
        res = Block_RxDTMF( slot, pcm );
        if ( res != 0 )
        {
            /* DBG( DID_TRC, ( "(%s) res = %c"_LF_, __func__, ( char ) res )); */ 
            DTMF_Value[slot] = dtmf_get_id( res ); 
            return res;
        }
    }
    return res;
}
#endif/*--- #if defined(MIPS_DTMFSCAN) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_set_fromraptor(int ulChan, unsigned char dtmf) {
    int chan;
    chan = ul_chan_get_chan(ulChan);
    ASSERT(dtmf != NO_DTMF); 

    if(chan == -1) {
        ASSERT(0);
        return;
    }
    DTMF_Value[chan & ~0x80] = dtmf_get_id( dtmf );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_send_init( void )
{
    int i;
    for ( i=0; i<MAX_SLOTS; i++ )
    {
        dtmf_ctrl[i].dtmf_idx = -1;
        dtmf_ctrl[i].ptr = NULL;
        /* dtmf_ctrl[i].src_chan_stack = CHAN_NO; */
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dtmf_init( void )
{
    dtmf_scan_init( );
    dtmf_send_init( );
    DBG( DID_TRC, ( "{%s} done"_LF_, __func__ ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void ab_sleep( unsigned long ms )
{
    /*--- wait_queue_head_t wait; ---*/
    unsigned int i;

    /*--- ASSERT( ms >= 1000 / HZ ); ---*/ /* granularity */ 
    /*--- ASSERT(( ms % ( 1000 / HZ )) == 0 ); ---*/  
    
    ms *= HZ;
    ms /= 1000;
    ms += 1;

    while(ms--) {
        i = jiffies;
        while(i == jiffies) ;
    }

    /*--- init_waitqueue_head (&wait); ---*/
    /*--- interruptible_sleep_on_timeout( &wait, ms * HZ / 1000 ); ---*/
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void slic_enable_ring( int slot, int onoff )
{
    reg_gpio_t s_reg_gpio;

    ASSERT( onoff == ON || onoff == OFF ); 
    DBG( DID_TRC, ( "{%s}(%d) %s"_LF_, __func__, slot, onoff == ON ? "ON" : "OFF" ));
    ASSERT(FirstABCodecSlot > -1);

    s_reg_gpio.r = fpga_read( REG_OUT );
    switch(slot - FirstABCodecSlot) 
    {
        case 0: s_reg_gpio.b.slic1_EN48V = onoff; break;
#if (CONFIG_FBOX_UBIK2 == 3)
        case 1: s_reg_gpio.b.slic2_EN48V = onoff; break;
        case 2: s_reg_gpio.b.slic3_EN48V = onoff; break;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
        default: ASSERT(0);
    }

    fpga_write( REG_OUT, s_reg_gpio.r );
     
}
/*-------------------------------------------------------------------------------------*\
 * sets RING_A, RING_B
\*-------------------------------------------------------------------------------------*/
static void slic_set_ring( int slot, int a, int b )
{
    reg_gpio_t s_reg_gpio;

    DBG( DID_TRC, ( "{%s}(%d) %u %u"_LF_, __func__, slot, a, b ));  
    ASSERT(FirstABCodecSlot > -1);

    s_reg_gpio.r = fpga_read( REG_OUT );
    switch(slot - FirstABCodecSlot) 
    {
        case 0: 
            s_reg_gpio.b.slic1_nRINGA = a;
            s_reg_gpio.b.slic1_nRINGB = b;
            break;
#if (CONFIG_FBOX_UBIK2 == 3)
        case 1:
            s_reg_gpio.b.slic2_nRINGA = a;
            s_reg_gpio.b.slic2_nRINGB = b;
            break;
        case 2:
            s_reg_gpio.b.slic3_nRINGA = a;
            s_reg_gpio.b.slic3_nRINGB = b;
            break;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
        default: 
            ASSERT(0);
            return;
    }
    fpga_write( REG_OUT, s_reg_gpio.r );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void slic_toggle_ring( int slot )
{
    reg_gpio_t s_reg_gpio;

    /* DBG( DID_TRC, ( "{%s}(%d)"_LF_, __func__, slot )); */
    ASSERT(FirstABCodecSlot > -1);
        
    s_reg_gpio.r = fpga_read( REG_OUT );
    switch(slot - FirstABCodecSlot) 
    {
        case 0: 
            s_reg_gpio.b.slic1_nRINGA = ! s_reg_gpio.b.slic1_nRINGA;
            s_reg_gpio.b.slic1_nRINGB = ! s_reg_gpio.b.slic1_nRINGB;
            break;
#if (CONFIG_FBOX_UBIK2 == 3)
        case 1:
            s_reg_gpio.b.slic2_nRINGA = ! s_reg_gpio.b.slic2_nRINGA;
            s_reg_gpio.b.slic2_nRINGB = ! s_reg_gpio.b.slic2_nRINGB;
            break;
        case 2:
            s_reg_gpio.b.slic3_nRINGA = ! s_reg_gpio.b.slic3_nRINGA;
            s_reg_gpio.b.slic3_nRINGB = ! s_reg_gpio.b.slic3_nRINGB;
            break;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
        default: 
            ASSERT(0);
    }
    fpga_write( REG_OUT, s_reg_gpio.r );
}
/*-------------------------------------------------------------------------------------*\
 * level of hook input of slict no. slot  
 * pin is LOW active
\*-------------------------------------------------------------------------------------*/
static int slic_get_hook_state( int slot )
{
    int hook = 0;
    reg_gpio_t s_reg_gpio;
    ASSERT(FirstABCodecSlot > -1);

    s_reg_gpio.r = fpga_read( REG_IN );
    switch(slot - FirstABCodecSlot) 
    {
        case 0: 
            hook = s_reg_gpio.b.slic1_OFFHOOK;
            break;
#if (CONFIG_FBOX_UBIK2 == 3)
        case 1:
            hook = s_reg_gpio.b.slic2_OFFHOOK;
            break;
        case 2:
            hook = s_reg_gpio.b.slic3_OFFHOOK;
            break;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
        default: 
            ASSERT(0);
    }
    hook = hook == 1 ? _ONHOOK : _OFFHOOK;

#if !defined(NDEBUG)
    {
    static unsigned long hook_state[MAX_SLOTS] = { 0x80 };
    if ( hook_state[slot] & 0x80 )
    {    
        DBG( DID_INFO, ("{%s}(%u) %s"_LF_, __func__, slot, hook == _OFFHOOK ? "_OFFHOOK" : "_ONHOOK" )); 
        hook_state[slot] = hook & 1;
    }
    else if ( hook_state[slot] ^ hook )
    {
        DBG( DID_INFO, ("{%s}(%u) %s"_LF_, __func__, slot, hook == _OFFHOOK  ? "_OFFHOOK" : "_ONHOOK" )); 
        hook_state[slot] = hook;
    }
    }
#endif    
    return hook;
}

#define CHECK_OFFHOOK(slotx, ringa, ringb, env48v)                              \
    if ( _OFFHOOK == slic_get_hook_state( slotx ))                              \
    {                                                                           \
        reg_gpio_t s_reg_gpio;                                                  \
        s_reg_gpio.r = fpga_read( REG_DIR );                                    \
        s_reg_gpio.b.ringb     = IN;                                            \
        s_reg_gpio.b.ringa     = IN;                                            \
        fpga_write( REG_DIR, s_reg_gpio.r );                                    \
        SLIC_Error_slot[slotx - FirstABCodecSlot] = SLIC_ERROR_NOSLIC;                             \
        DBG( DID_ERR, ( "{%s} NO_SLIC found: %u"_LF_, __func__ , slotx));       \
    } else {                                                                    \
        s_reg_gpio.r = fpga_read( REG_OUT );                                    \
        s_reg_gpio.b.ringb     = RING_B_ACTIVE;                                 \
        s_reg_gpio.b.ringa     = RING_A_ACTIVE;                                 \
        s_reg_gpio.b.env48v    = OFF;                                           \
        fpga_write( REG_OUT, s_reg_gpio.r );                                    \
        codec_onoff( slotx, ON);                                                \
        N_SLICS++;                                                              \
    }                                                                           

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int slics_reset( void )
{
    reg_gpio_t s_reg_gpio;
    int slot;
    N_SLICS = 0;

    DBG( DID_INFO, ( "{%s}"_LF_, __func__ ));
    if(N_POTS == 0) 
    {
        return 0;
    }
    /*--- AB zaehlt nach POTS-Slots , hier schon temporär setzen, da von Fkt. slic_... benoetigt ---*/
    FirstABCodecSlot = N_POTS; 
    slot             = FirstABCodecSlot;
    s_reg_gpio.r = fpga_read( REG_DIR );
    /*--- SLIC1 ---*/
    s_reg_gpio.b.slic1_OFFHOOK    = IN;
    s_reg_gpio.b.slic1_nRINGB     = OUT;
    s_reg_gpio.b.slic1_nRINGA     = OUT;
    s_reg_gpio.b.slic1_EN48V      = OUT;
#if (CONFIG_FBOX_UBIK2 == 3)
    /*--- SLIC2 ---*/
    s_reg_gpio.b.slic2_OFFHOOK    = IN;
    s_reg_gpio.b.slic2_nRINGB     = OUT;
    s_reg_gpio.b.slic2_nRINGA     = OUT;
    s_reg_gpio.b.slic2_EN48V      = OUT;
    /*--- SLIC3 ---*/
    s_reg_gpio.b.slic3_OFFHOOK    = IN;
    s_reg_gpio.b.slic3_nRINGB     = OUT;
    s_reg_gpio.b.slic3_nRINGA     = OUT;
    s_reg_gpio.b.slic3_EN48V      = OUT;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
    fpga_write( REG_DIR, s_reg_gpio.r ); 

    /* TEST: SLIC vorhanden? auf hochohmig setzen -> wenn offhook -> noslic */ 
    slic_set_ring( slot, RING_A_TEST, RING_B_TEST );
#if (CONFIG_FBOX_UBIK2 == 3)
    slic_set_ring( slot + 1, RING_A_TEST, RING_B_TEST );
    slic_set_ring( slot + 2, RING_A_TEST, RING_B_TEST );
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
    ab_sleep( 100 );
    SLIC_Error_slot[slot + 0 - FirstABCodecSlot] = SLIC_NOERROR;
#if (CONFIG_FBOX_UBIK2 == 3)
    SLIC_Error_slot[slot + 1 - FirstABCodecSlot] = SLIC_NOERROR;
    SLIC_Error_slot[slot + 2 - FirstABCodecSlot] = SLIC_NOERROR;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
    CHECK_OFFHOOK(slot + 0, slic1_nRINGA, slic1_nRINGB, slic1_EN48V);
#if (CONFIG_FBOX_UBIK2 == 3)
    CHECK_OFFHOOK(slot + 1, slic2_nRINGA, slic2_nRINGB, slic2_EN48V);
    CHECK_OFFHOOK(slot + 2, slic3_nRINGA, slic3_nRINGB, slic3_EN48V);
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/

    /*--- es gibt max. 3 ---*/ 
    SLIC_Error_slot[slot + 3 - FirstABCodecSlot] = SLIC_ERROR_NOSLIC;
    codecs_reset( ON, 0 );  /* Einschalten common reset, wenn beide codecs aus sind */ 
    if(N_SLICS == 0) {
        /*--- wieder reseten ---*/
        FirstABCodecSlot = -1;
    }
    MaxABCodecSlot   = FirstABCodecSlot + N_SLICS;

    DBG( DID_INFO, ( "{%s} done, %d available"_LF_, __func__, N_SLICS ));

    return ( unsigned ) N_SLICS;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pots_reset( void )
{
    reg_gpio_t s_reg_gpio;

    if ( N_POTS > 0 )
    {
        FirstPotsCodecSlot = POTS_SLOT; 
        MaxPotsCodecSlot = FirstPotsCodecSlot + N_POTS; 
    }
    else
    {
        DBG( DID_INFO, ( "{%s} done, no POTS available, FirstPots: %d, LastPots: %d"_LF_, __func__,  FirstPotsCodecSlot, MaxPotsCodecSlot));
        return ;
    }

    s_reg_gpio.r = fpga_read( REG_DIR ); 
    s_reg_gpio.b.pots_OFFHOOK_IN = IN;
    s_reg_gpio.b.pots_OFFHOOK    = OUT;
    s_reg_gpio.b.pots_CID        = OUT;
    s_reg_gpio.b.pots_RING       = IN;
    fpga_write( REG_DIR, s_reg_gpio.r ); 
    
    s_reg_gpio.r = fpga_read( REG_OUT ); 
    s_reg_gpio.b.pots_OFFHOOK    = POTS_ONHOOK;
    s_reg_gpio.b.pots_CID        = 1;
    fpga_write( REG_OUT, s_reg_gpio.r ); 

    s_reg_gpio.r = fpga_read( REG_EDGE_CTRL ); 
    s_reg_gpio.b.pots_RING = POTS_RING_EDGE;
    fpga_write( REG_EDGE_CTRL, s_reg_gpio.r ); 

    s_reg_gpio.r = fpga_read( REG_EDGE_DETECT ); 
    s_reg_gpio.b.pots_RING = 1; /* w1c */ 
    fpga_write( REG_EDGE_DETECT, s_reg_gpio.r ); 

    codec_onoff(FirstPotsCodecSlot, ON);
    DBG( DID_INFO, ( "{%s} done, FirstPots: %d, LastPots: %d"_LF_, __func__,  FirstPotsCodecSlot, MaxPotsCodecSlot));
}
#if 0
/*-------------------------------------------------------------------------------------*\
 * /OH assert low for OFFHOOK on POTS
\*-------------------------------------------------------------------------------------*/
static void pots_set_hookstate( int onoff )
{
    reg_gpio_t s_reg_gpio;

    DBG( DID_TRC, ( "{%s} %s"_LF_, __func__, onoff == ON ? "ON" : "OFF" ));
    s_reg_gpio.r = fpga_read( REG_OUT ); 
    s_reg_gpio.b.pots_OFFHOOK    = onoff == ON ? POTS_ONHOOK : POTS_OFFHOOK;
    fpga_write( REG_OUT, s_reg_gpio.r ); 
}

#endif

#if (CONFIG_FBOX_UBIK2 == 2)
/*-------------------------------------------------------------------------------------*\
 * analog loop auf der PCM-Seite 
 * Annahme: Loop nur von AB_SLOT aus schalten
\*-------------------------------------------------------------------------------------*/
static void codec_switch_loop( int slot, chan_dir_t dir, int onoff )
{
    reg_codec_cfg_t s_reg_codec;
    fpga_reg_offs_t reg = REG_CODEC_POTS;

    if(N_POTS == 0) 
    {
        return;
    }
    /* DBG( DID_INFO, ( "{%s}(%d) %s %s"_LF_, __func__, slot,  */
                /* dir == _DST_ ? "_DST_": "_SRC_",   */
                /* onoff == ON ? "ON" : "OFF" ));  */

    if ( slot < 0 || slot >= MaxPotsCodecSlot )
        return; 
    if ( dir != _SRC_ && dir != _DST_ )
    {
        ASSERT( 0 );
        return; 
    }

    if (( slot == AB_SLOT && dir == _SRC_ ) || ( slot == POTS_SLOT && dir == _DST_ ))
        reg = REG_CODEC_SLIC1;
    else if (( slot == POTS_SLOT && dir == _SRC_ ) || ( slot == AB_SLOT && dir == _DST_ ))
        reg = REG_CODEC_POTS;
    else 
        ASSERT( 0 );

    DBG( DID_INFO, ( "{%s} %s %s"_LF_, 
                __func__,  
                reg == REG_CODEC_SLIC1 ? "SLIC1" : "POTS",
                onoff == ON ? "ON" : "OFF" )); 
             
    s_reg_codec.r = fpga_read( reg ); 
    s_reg_codec.b.ab_loop = onoff == ON ? 1 : 0;
    fpga_write( reg, s_reg_codec.r ); 

    DBG_DUMP_FPGA( DID_TRC, ( __func__ ));
}
#endif    
#if 0
/*-------------------------------------------------------------------------------------*\
 * analog loop auf der PCM-Seite 
 * Annahme: Loop nur von AB_SLOT aus schalten
\*-------------------------------------------------------------------------------------*/
static int codec_get_loop_state( int slot, chan_dir_t dir )
{
    reg_codec_cfg_t s_reg_codec;
    fpga_reg_offs_t reg = REG_CODEC_POTS;
    int onoff;

    ASSERT( dir == _SRC_ || dir == _DST_ );

    if (( slot == AB_SLOT && dir == _SRC_ ) || ( slot == POTS_SLOT && dir == _DST_ ))
        reg = REG_CODEC_SLIC1;

    s_reg_codec.r = fpga_read( reg ); 
    onoff = s_reg_codec.b.ab_loop;
     
    DBG( DID_INFO, ( "{%s}(%d) %s %s"_LF_, __func__, slot, 
                dir == _DST_ ? "RX": "_SRC_",  
                onoff == ON ? "ON" : "OFF" )); 
    return onoff;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int codec_get_onoff( int slot ) 
{
    reg_codec_cfg_t s_reg_codec;
    int reg;

    if ( slot == AB_SLOT )
        reg = REG_CODEC_SLIC1;
    else if ( slot == POTS_SLOT )
        reg = REG_CODEC_POTS;
    else 
    {
        ASSERT( 0 ); 
        return 0;
    }
    s_reg_codec.r = fpga_read( reg ); 
    return ( int ) s_reg_codec.b.onoff;
}
#endif
/*-------------------------------------------------------------------------------------*\
 * force: wenn != 0 -> Ausschalten beider codecs
\*-------------------------------------------------------------------------------------*/
static int codecs_reset( int onoff, int force )
{
    reg_common_codec_cfg_t s_reg_common_codec;

    if(N_POTS == 0) 
    {
        return 0;
    }
#if defined(CODECS_ALWAYS_ON)
    /* codecs nie zurücksetzen FIXME */ 
    s_reg_common_codec.r = fpga_read( REG_CODEC_COMMON ); 
    if ( 0 == s_reg_common_codec.b.reset )
        return 1;
    s_reg_common_codec.b.reset = 0;
#if ( CONFIG_FBOX_UBIK2 == 2 )
    s_reg_common_codec.b.dither_off = OFF;
#endif
    fpga_write( REG_CODEC_COMMON, s_reg_common_codec.r ); 
    return 1;
#else
    /* codecs nie zurücksetzen FIXME */ 
    s_reg_common_codec.r = fpga_read( REG_CODEC_COMMON ); 
    s_reg_common_codec.b.reset = 0;
#if ( CONFIG_FBOX_UBIK2 == 2 )
    s_reg_common_codec.b.dither_off = OFF;
#endif/*--- #if ( CONFIG_FBOX_UBIK2 == 2 ) ---*/
    fpga_write( REG_CODEC_COMMON, s_reg_common_codec.r ); 

    return 1; /* codecs nie zurücksetzen */ 
#endif
    return 1;
}
/*-------------------------------------------------------------------------------------*\
 * 71x0: Schaltet Codec an ohne das Routing anzufassen !
\*-------------------------------------------------------------------------------------*/
static void codec_onoff( int slot, int onoff )
{
    reg_codec_cfg_t s_reg_codec;
    fpga_reg_offs_t reg;
#if ( CONFIG_FBOX_UBIK2 == 3 )
    int onoff_state = -1;
#endif
#if ( CONFIG_FBOX_UBIK2 == 2 )

    if ( slot == AB_SLOT )
        reg = REG_CODEC_SLIC1;
    else if ( slot == POTS_SLOT ) 
        reg = REG_CODEC_POTS;
    else 
    {
        ASSERT( 0 );
        return ;
    }
#if defined(CODECS_ALWAYS_ON)
    onoff = 1;
#endif

#if ! defined(CODECS_ALWAYS_ON)
    DBG( DID_TRC, ( "{%s} %s %s"_LF_, 
                __func__, 
                reg == REG_CODEC_POTS ? "POTS" : 
                       REG_CODEC_SLIC1 ? "SLIC1" : "???",
                onoff == 0 ? "OFF" : "ON" ));
#endif

    s_reg_codec.r = fpga_read( reg ); 
    s_reg_codec.b.onoff = onoff == 0 ? 1 : 0;
    fpga_write( reg, s_reg_codec.r ); 

    if ( onoff == OFF )
        codecs_reset( ON, 0 );/* common codec reset whenever no codec is activ */ 
    else /* no reset  */ 
        codecs_reset( OFF, 0 );
#endif
#if ( CONFIG_FBOX_UBIK2 == 3 )
    /*--- unsigned LoopConfig; ---*/

    if(N_POTS == 0) 
    {
        return;
    }

    if(slot == FirstPotsCodecSlot) 
    {
        reg        = REG_CODEC_POTS; 
        /*--- LoopConfig = 0; ---*/
    } else {
        switch(slot - FirstABCodecSlot) 
        {
            case 0: 
                reg        = REG_CODEC_SLIC1; 
                /*--- LoopConfig = 1; ---*/
                break;
            case 1: 
                reg        = REG_CODEC_SLIC2; 
                /*--- LoopConfig = 2; ---*/
                break;
            case 2: 
                reg        = REG_CODEC_SLIC3;
                /*--- LoopConfig = 3; ---*/
                break;
            default: ASSERT(0); return;
        }
    }
    
    s_reg_codec.r = fpga_read( reg ); 

    if ( s_reg_codec.b.rx_off != s_reg_codec.b.tx_off )
    {
        ASSERT( 0 );
        return ;
    }
    if ( s_reg_codec.b.tx_off == 0 )
        onoff_state = ON;
    else
        onoff_state = OFF;

    if ( onoff_state != onoff )
    {
        DBG( DID_TRC, ( "{%s} %s changed to: %s ( %#x )"_LF_, 
                    __func__, 
                    reg == REG_CODEC_POTS ? "POTS" : 
                           REG_CODEC_SLIC1 ? "SLIC1" : 
                           REG_CODEC_SLIC2 ? "SLIC2" : 
                           REG_CODEC_SLIC3 ? "SLIC3" : "???",
                    onoff == 0 ? "OFF" : "ON",
                    s_reg_codec.r ));
        
        s_reg_codec.b.rx_off     = onoff == OFF ? 1 : 0;
        s_reg_codec.b.tx_off     = onoff == OFF ? 1 : 0;
        fpga_write( reg, s_reg_codec.r ); 
    }
#endif/*--- #if ( CONFIG_FBOX_UBIK2 == 3 ) ---*/
}
/*-------------------------------------------------------------------------------------*\
 * slot ist immer AB-slot
 * der chan ( aber auch POTS ), der von slot empfängt, soll jetzt vom tone-gen. tone_chan empfangen bzw. 
 * auf den Empfang von slot zurückgesetzt werden
 * ist der Empfänger der POTS-Slot, so muss hier die LOOP von AB nach POTS abgeschaltet werden
 * und es muss ein Senden des tones auf den slot/chan erfolgen
\*-------------------------------------------------------------------------------------*/
void tgloop_onoff( int slot, int onoff, int tone_chan )
{
    int pots_slot;
    int chan;
    int i, n, dst_chan_idxs[N_CHANS];
    
    pots_slot = FirstPotsCodecSlot;
    
    if ( ! slot_is_ab( slot ) || ! slot_is_pots( pots_slot ))
    {
        ASSERT( 0 );
        return ;
    }
    
    ASSERT( tone_chan == CHAN_TONE_DEF  || 
            tone_chan == CHAN_TONE_SPEC ||
            tone_chan == CHAN_TONE_MIXED );
    

    if ( -1 == ( chan = slot_get_chan( slot, _SRC_ )))
    {
        ASSERT( 0 );
        return ;
    }
    n = chan_get_dst_idxs( chan, FILV_SET_TIMESLOT, dst_chan_idxs );
    /* auf welchen chan sendet chan -> der soll jetzt Ton empfangen */ 
    
    DBG( DID_TRC, ( "{%s}(%d) %s 0x%X (%d) (0x%X->0x%X)"_LF_, 
                __func__, 
                slot, 
                onoff == ON ? "ON" : "OFF",
                chan,
                n,
                tone_chan,
                dst_chan_idxs[0] ));
    
    for ( i=0; i<n; i++ )
    {
        if ( onoff == ON )
            router_filv_set( FILV_TG_LOOP, routing_table[dst_chan_idxs[i]].chan, tone_chan );
        else
            router_filv_set( FILV_TG_LOOP, routing_table[dst_chan_idxs[i]].chan, CHAN_NO );
    }
}
/*-------------------------------------------------------------------------------------*\
 * TONE control: Wähltöne zum AB erzeugen aus g_sin_25_hz[]
 * CHAN_TONE_DEF   -> CODEC_TG1ON: 425 Hz, step = 17
 * CHAN_TONE_SPEC  -> CODEC_TG2ON: 450 Hz, step = 18 
 * CHAN_TONE_MIXED -> beide: additiv gemischt mit gleichem Pegel, eigentlich 1/sqrt( 2 )
\*-------------------------------------------------------------------------------------*/
tone_ctrl_t g_tone_ctrl[2] = 
{
/* 425 */    { NULL, 17, CODEC_TG1ON },
/* 450 */    { NULL, 18, CODEC_TG2ON }
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void tone_init( void )
{
    g_tone_ctrl[0].p_sample = &g_sin_25_hz[0];
    g_tone_ctrl[1].p_sample = &g_sin_25_hz[0];
}
/*-------------------------------------------------------------------------------------*\
 * nächsten Datenblock zusammenstellen
 * chan: CHAN_TONE_DEF, CHAN_TONE_MIXED, CHAN_TONE_SPEC
 * ( eigentlich mit 1/sqrt( 2 ) aber ignoriert )
 * dst_chan_idx: index in routing_table für Empfänger
 * src_chan_idx: index in routing_table für tone channel
\*-------------------------------------------------------------------------------------*/
char *tone_get_next_block( int dst_chan_idx, int src_chan_idx )
{
    int tmp;
    static char next_buf[MAX_VOIP_TRANSFERSIZE];
    const short *p_src = NULL;
    short *p_dest = NULL;
    int doadd = 0, i, j;
    unsigned int tone_mask = 0;
    unsigned int samplelen = slot_rxtxlen(src_chan_idx, dst_chan_idx);
    unsigned int Quotient  = routing_table[dst_chan_idx].mode16KHz + 1;
    unsigned int step; 
    if ( CHAN_TONE_DEF == routing_table[src_chan_idx].chan )
        tone_mask |= CODEC_TG1ON;
    else if ( CHAN_TONE_SPEC == routing_table[src_chan_idx].chan )
        tone_mask |= CODEC_TG2ON;
    else if ( CHAN_TONE_MIXED == routing_table[src_chan_idx].chan )
    {
        tone_mask = CODEC_TG1ON;
        tone_mask |= CODEC_TG2ON;
    }
    else 
        return NULL;  /* wird in route_tx_get_tone abgefangen */ 

    for ( j=0; j<2; j++ )
    {
        if ( 0 == ( tone_mask & g_tone_ctrl[j].mask ))
            continue;

        if ( NULL == routing_table[dst_chan_idx].p_tone_sample[j] )
            routing_table[dst_chan_idx].p_tone_sample[j] = ( short * ) &g_sin_25_hz[0];

        p_src = routing_table[dst_chan_idx].p_tone_sample[j];
        p_dest = ( short * ) &next_buf[0];
        step = g_tone_ctrl[j].step / Quotient;
        for ( i=0; i < samplelen ; i+=2 ) 
        {
            if ( doadd )
            {
                 tmp = *p_dest + *p_src;
                 if ( tmp > 32767 )
                     *p_dest = 32767; 
                 else if ( tmp < -32768 )
                     *p_dest = -32768; 
                 else
                     *p_dest = tmp;
                 
                 p_dest++; 
            }
            else
                *p_dest++ =  *p_src;
            p_src += step;
            if ( p_src >= &g_sin_25_hz[320])
                p_src -= sizeof( g_sin_25_hz ) / sizeof( short );
        }
        /* Rückschreiben des aktuellen nächsten Pointers */ 
        routing_table[dst_chan_idx].p_tone_sample[j] = ( short * ) p_src; 
        doadd = 1; /* zweiten Wert dazu addieren */ 
    }
    return &next_buf[0];
}
#if defined(_V23CLIP_) 
/* FSK: Übertragung mit 1200 Baud */
/* Clip braucht 400ms(GB: 317ms) für Preambel + max. 400ms für Daten / 1 Byte dauert 8,333ms, 12 Byte 100ms*/
/* Clip dauert max. 608ms (20 Ziffern), min. 459ms(Reason for misssing) ohne Uhrzeit  (25 Zeichen) */
/* Clip dauert max. 692ms (20 Ziffern), min. 542ms(Reason for misssing) mit Uhrzeit (35 Zeichen) */
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void clip_v23_start( void )
{
    DBG( DID_TRC, ( "{%s}"_LF_, __func__ ));
    if ( g_clip_is_running )
    {
        DBG( DID_TRC, ( "ignored"_LF_ ));
        return;
    }
    g_clip_is_running = 1;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void clip_v23_stop( void )    
{
    DBG( DID_TRC, ( "{%s}"_LF_, __func__ ));
    g_clip_is_running = 0;
}
/*-------------------------------------------------------------------------------------*\
 * buffer mit CLIP-Info schreiben ( Aufruf mit 8 kHz ) 
\*-------------------------------------------------------------------------------------*/
void clip_v23_write( short sample )    
{
    ASSERT( g_clip_is_running );
    if ( ! g_clip_is_running )
        return;
    ASSERT( g_idx_clip_buf < V23_BLOCKSIZE );
    g_clip_buf[g_idx_clip_buf++] = sample;
}
#endif

#if defined(_USE_LMR_)

lmr_t g_lmr[MAX_SLOTS];

const static level_set_t lmr_level_table[] = 
{
    {    LMR_OFF,           LMR_THRESH_OFF },  /* level 0 = OFF */ 
    {          1,           50 },
    {          2,           100 },
    {          3,           200 },
    {          4,           400 },
    {          5,           800 },
    {          6,           3200 },
    {          7,           6400 },  /* 7 */ 
    {          8,           12000 },  /* 8 = LMR_MAX_NORMAL_LEVEL */
    {        EOT,             -1 },  /* end of table */ 
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lmr_init( void )
{
    int slot;
    DBG( DID_LMR, ( "{%s}"_LF_, __func__ ));
    for ( slot=0; slot<MAX_SLOTS; slot++ )
    {
#if !defined(USE_LMR_TP)
        g_lmr[slot].sum = 0;
        g_lmr[slot].ctr = 0;
#endif
        g_lmr[slot].max = 0;
        g_lmr[slot].res = -1;
        g_lmr[slot].thresh = LMR_THRESH_OFF;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lmr_reset( int slot )
{
    DBG( DID_LMR, ( "{%s}(%d)"_LF_, __func__, slot ));

    ASSERT( slot < MAX_SLOTS );
    if ( slot < MAX_SLOTS )
        return ;

    g_lmr[slot].max = 0;
#if !defined(USE_LMR_TP)
    g_lmr[slot].sum = 0;
    g_lmr[slot].ctr = 0;
#endif
    g_lmr[slot].res = 0;
    /* threshold nicht zurücksetzen, ist bereits eingestellt */ 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lmr_set_level( int slot, int level )
{
    int i;

    if ( level > LMR_MAX_NORMAL_LEVEL )
        level = LMR_MAX_NORMAL_LEVEL;

    i = 0;
    while ( lmr_level_table[i].level != EOT )
    {
        if ( lmr_level_table[i].level == level )
        {
            g_lmr[slot].thresh = lmr_level_table[i].thresh;
            DBG( DID_LMR, ( "{%s}(%d) %d"_LF_, __func__, slot, g_lmr[slot].thresh ));
            return ;
        }
        i++;
    }
    g_lmr[slot].thresh = LMR_THRESH_OFF;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void lmr_scan( int slot, short *p_sample, int len )
{
    if(slot == -1) {
        return;
    }

    ASSERT( slot < MAX_SLOTS );
    if ( slot >= MAX_SLOTS )
        return ;

    if ( g_lmr[slot].thresh == LMR_THRESH_OFF )
        return ;
    while ( len-- ) 
    {
#if defined(USE_LMR_TP)  
        /* Gewichtung von aktuellem Sample und Vorgeschichte, je größer TAU, je länger dauert Anstieg */ 
        if ( *p_sample > 0 )
        {
            g_lmr[slot].res = ( g_lmr[slot].res * TAU + *p_sample ) / ( TAU + 1 );
            /* DBG( DID_LMR, ( "%d"_LF_, g_lmr[slot].res )); */
            if ( g_lmr[slot].max < g_lmr[slot].res )
            {
                g_lmr[slot].max = g_lmr[slot].res;
                /* DBG( DID_LMR, ( "{%s}(%d) MAX: %d"_LF_, __func__, slot, g_lmr[slot].max )); */
            }
        }
#else
        /* if ( *p_sample > 0 ) */
            /* g_lmr[slot].sum  += *p_sample; */
        g_lmr[slot].sum  += *p_sample > 0 ? *p_sample : (*p_sample * -1);
        if ( ++( g_lmr[slot].ctr ) >= LMR_SAMPLES )       
        {
            g_lmr[slot].res = ( short ) ( g_lmr[slot].sum / g_lmr[slot].ctr );
            DBG( DID_LMR, ( "%d %d"_LF_, g_lmr[slot].sum, g_lmr[slot].res ));
            g_lmr[slot].ctr = 0;
            g_lmr[slot].sum = 0;
            if ( g_lmr[slot].max < g_lmr[slot].res )
            {
                g_lmr[slot].max = g_lmr[slot].res;
                DBG( DID_LMR, ( "{%s}(%d) MAX: %d"_LF_, __func__, slot, g_lmr[slot].max ));
            }
        }
#endif        
    }
}
#endif


/*-------------------------------------------------------------------------------------*\
 * Returnwert verodert 0x1: Isdn existiert
 *            verodert 0x2: Analog existiert
\*-------------------------------------------------------------------------------------*/
unsigned FPGA_CheckHardware(void) {
    unsigned int AnalogCodecs = 0x2;
    unsigned int Isdn = 0;
#if (CONFIG_FBOX_UBIK2 == 3)
    unsigned int Val1, Val2;

    Val1 = fpga_read(REG_TE_REV);
    if(Val1 != 0) {
        /*--- da gibt es ISDN (Bereich 0x0 - 0x40) ---*/
        Isdn = 0x1;
    }
    
    Val2 = fpga_read(REG_DIR);
    if(Val1 != 0 && Val1 == Val2) {
        /*--- ab Bereich 0x40 gespiegelter ISDN-Bereich (bei 5012) ---*/
        AnalogCodecs = 0;
    }
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/

    if(AnalogCodecs) {
        N_POTS = 1;     /*--- N_SLICS wird in slic_reset ermittelt ---*/
    }
    DBG( DID_ERR, ( "{%s} fpga support %s %s\n"_LF_, __func__, AnalogCodecs ? "analog" : "", Isdn ? "ISDN" : ""));
    ISDN_Exist = Isdn | BLK_DECTExists();
#ifdef CONFIG_AVM_POWERMETER
    PowerManagmentRessourceInfo(powerdevice_dect, BLK_DECTExists() ? 100 : 0);
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
    return AnalogCodecs | ISDN_Exist;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Init_FPGA( void )
{
    if ( FPGA_initialized )
        return MAX_SLOTS;

#if !defined(NDEBUG) || defined(DBG_FORCE)
    BT_DebugLevel[DEBUG_ID_AB][DEBUG_SUBID_AB] = DID_INFO;
    /* AB_PRINTF( "isdn_fbox: .bss: address of g_ab_config: %p\n", ( void * ) &g_ab_config );  [+ nur wegen address of .bss +]  */
#endif

    if(FPGA_CheckHardware() == 0) {
        /*--- unbekannte Hardware oder Fehler ---*/
        ASSERT(0);
        return 0;
    }

    Reset_FPGA( );
    
#if defined(_USE_LMR_)
    lmr_init( );
#endif
#if defined(CODECS_ALWAYS_ON)
    ul_init( );  /* erst jetzt ul channel aktivieren */ 
#endif/*--- #if defined(CODECS_ALWAYS_ON) ---*/
    
    FPGA_initialized = 1;
    DBG( DID_INFO, ( "{%s} ... returned %d"_LF_, __func__, MAX_SLOTS ));
    DBG( DID_INFO, ( "[build at %s, %s]"_LF_, __DATE__, __TIME__ ));

    return MAX_SLOTS; 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Reset_FPGA( void )
{
    DBG( DID_INFO, ( "{%s}"_LF_, __func__ ));

    /* Initialisieren der slot Steuerung */ 
    tone_init( );

    slics_reset( );
    pots_reset( );
    dtmf_init( );
    route_init( );  /* !! nach slics_reset */ 
#ifdef CONFIG_AVM_POWERMETER
    PowerManagmentRessourceInfo(powerdevice_analog, 0);
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/

    return; 
}
/*-------------------------------------------------------------------------------------*\
 * Vor.: slics_reset und pots_reset done
\*-------------------------------------------------------------------------------------*/
int Start_FPGA( void )
{
    int slot;

    if ( ! FPGA_initialized )
    {
        ASSERT( 0 ); 
        return ( NoSLICSlots & (( 1<<MAX_SLOTS ) - 1));
    }

    NoSLICSlots = (unsigned int)(-1);  /* set all slots to NOSLIC */ 
    for (slot = FirstABCodecSlot; slot < MaxABCodecSlot; slot++ )
    {
        AB_State[slot]   = CODEC_POWERDOWN;
        ringtoggle[slot] = 0;
        if(slot_is_ab(slot))
        {
            int slot_index = slot - FirstABCodecSlot;
            slic_set_ring( slot, RING_A_ACTIVE, RING_B_ACTIVE );
            if ( SLIC_Error_slot[slot_index] == SLIC_NOERROR )
            {
                DBG( DID_INFO, ( "{%s}(%d) slic available"_LF_, __func__, slot ));
                NoSLICSlots &= ~( 1<<slot_index );
            }
        }
    }
    for ( ; slot<(MAX_SLOTS + MAX_ROUTING_SLOTS); slot++ ) 
    {
		SLIC_Error_slot[slot] = SLIC_ERROR_NOSLIC;
    }

    if(N_SLICS) {
        /*--- routing-Tabelle korrigieren für Nebenstellen ---*/
        chan_init_abchanoffset(FirstABCodecSlot);
    }

    SLIC_Error_[0] = ( unsigned char ) MAX_SLOTS + MAX_ROUTING_SLOTS;
    DBG( DID_INFO, ( "{%s} codecs: %d, slics: %d, all slots: %d"_LF_, 
                __func__, 
                N_CODECS,
                N_SLICS,
                SLIC_Error_[0] ));
    return ( NoSLICSlots & (( 1<<MAX_SLOTS ) - 1));
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char *GetSlicError_FPGA( void )
{
    DBG( DID_INFO, ( "{%s} 0x%X"_LF_, __func__, SLIC_Error_[0] ));
    return (unsigned char *) &SLIC_Error_[0];
}
/*-------------------------------------------------------------------------------------*\
    wir periodisch alle 10 Msec aufegrufen
\*-------------------------------------------------------------------------------------*/
unsigned int Handle_Ints_FPGA( int PendingInt )
{
    int slot;
    unsigned int HOOKState = 0;
#ifdef CONFIG_AVM_POWERMETER
    unsigned int AB_InOffHook = 0;
    static unsigned int LastAB_InOffHook;
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/

    ul_channel_statechange();   /*--- Ul-Chan-Countdown! ---*/

    if ( N_SLICS == 0 ) 
        return NoSLICSlots;
    for ( slot = FirstABCodecSlot; slot<(int)MaxABCodecSlot; slot++ ) 
    {
        /* ringing */
        if (( AB_State[slot] & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP | CODEC_RING )) 
        {
            switch (*CountryAddrPtr) 
            { /*--- wir kommen alle 10 ms hier herein -> ---*/
            default: /*--- bei 25 Hz nur jedes 2. mal toglen (25 Hz == 40ms) ---*/
                if (ringtoggle[slot] & 1) {
                    ringtoggle[slot]++;
                    break;
                }
            case _COUNTRY_OEST_: /*--- bei 50 Hz nur jedes mal toglen (50 Hz == 20ms) ---*/
            case _COUNTRY_FR_:
                /* if RING -> OFFHOOK detection only just before change, 
                   because line current used for OFFHOOK detection (capacitor) must settle, 
                   otherwise OFFHOOK is detected false */
                if ( slic_get_hook_state( slot ) == _OFFHOOK ) {
                    if (ringtoggle[slot]++ >= 10) { /* OFFHOOK detection erst nach 100ms toggle */
                        HOOKState |= 1 << (slot - FirstABCodecSlot);
#ifdef CONFIG_AVM_POWERMETER
                        AB_InOffHook += 100;
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
                    }
                } else if (ringtoggle[slot] & 1) {
                    ringtoggle[slot]++;
                } else {
                    ringtoggle[slot] = 1; /* reseten wegen Offhookdetection */
                }
                slic_toggle_ring( slot );
            }
        }
        else if (ringtoggle[slot] < 4) { /* OFFHOOK detection erst nach 40ms */
            ringtoggle[slot]++;
        } 
        else {
            if ( slic_get_hook_state( slot ) == _OFFHOOK ) {
                NoSLICSlots &= ~(1 << (slot - FirstABCodecSlot));
                HOOKState   |=  (1 << (slot - FirstABCodecSlot));
#ifdef CONFIG_AVM_POWERMETER
            AB_InOffHook += 100;
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
            }
        }
    }
#ifdef CONFIG_AVM_POWERMETER
    if(LastAB_InOffHook != AB_InOffHook)  {
        PowerManagmentRessourceInfo(powerdevice_analog, AB_InOffHook);
        LastAB_InOffHook = AB_InOffHook;
    }
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
    return ( NoSLICSlots | HOOKState );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_FPGA( int slot, int DetectLevel )
{
#if defined(_USE_LMR_)        
    if ( N_SLICS == 0 )
        return 0;
    slot += FirstABCodecSlot;

    ASSERT( slot < (N_SLICS + FirstABCodecSlot));
    if ( slot >= (N_SLICS + FirstABCodecSlot))
        return 0;

    if ( DetectLevel >= 0 )
    {
        DetectLevel += 1;
        lmr_set_level( slot, DetectLevel );
    }
    else
    { 
        if ( g_lmr[slot].res >= g_lmr[slot].thresh && g_lmr[slot].thresh != LMR_THRESH_OFF )
        {
            DBG( DID_INFO, ( "{%s}(%d) ON (%d) "_LF_, __func__, slot, g_lmr[slot].res ));
            return 1;
        }
    }    
#endif    
    return 0; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char GetDTMF_FPGA( int slot )
{
    unsigned char dtmf; 

    if ( N_SLICS == 0 )
        return NO_DTMF;
    slot += FirstABCodecSlot;

    if ( -1 >= slot || MAX_SLOTS <= slot )
    {
        ASSERT( 0 );
        return NO_DTMF;
    }
        
    if ( DTMF_Value[slot] != NO_DTMF )
        DBG( DID_INFO, ( "{%s} %d"_LF_, __func__, DTMF_Value[slot] ));
    dtmf = DTMF_Value[slot];
    DTMF_Value[slot] = NO_DTMF;
    return dtmf; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int GetSlots_FPGA( void )
{
    DBG( DID_TRC, ( "{%s} returning: %d"_LF_, __func__, MAX_SLOTS ));
    return ( int ) MAX_SLOTS;
}
/*-------------------------------------------------------------------------------------*\
 * fuer CLIP ONHOOK DTMF (NL) und CLIP OFFHOOK
 * 
 * CLIP DTMF 
 * =========
 * 1. Polarity Reversal
 * 2. 'D' 
 * 3. DTMS fuer die CALLER ID
 * start code for calling number     'A' or 'D'
 * start code for redirecting number 'D'
 * start code for information values 'B'
 * end of information transfer       'C'
 * '0' .. '9'   
 * 
 * CLIP OFFHOOK: ( siehe en_30065902v010301p.pdf) Verwendet in NL
 * =============
 * LE                                             VST
 *                              <--               Dual Tone Alerting Signal 'T'  2130 / 2750 Hz -16dBV +/-3,5 dB 
 * TE-Acknowledgement Signal    -->           
 *                              <--               Info (FSK)
 *
 *
 * Dual Tone Alerting Signal         
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_FPGA( int slot, char DTMFTone )
{
    if ( N_SLICS == 0 )
        return DTMF_DONE;
    slot += FirstABCodecSlot;
    if ( MAX_SLOTS <= slot )
    {
        ASSERT( 0 );
        return DTMF_DONE;
    }
    DBG( DID_INFO, ( "{%s}(%d) %d"_LF_, __func__, slot, DTMFTone ));
    
    if ( DTMFTone == 0 ) { dtmf_stop_send( slot ); }
    else { dtmf_start_send( slot, DTMFTone ); }
    return DTMF_DONE;
}
/*-------------------------------------------------------------------------------------*\
 * bchan soll TON1 oder TON2 empfangen 
 * bchan: einer von chan aus routing_table (0...9) 
 * ausschalten über ( Value & ( CODEC_TG1ON_TG2ON )) == 0 )
 * wenn chan schon von woanders empfängt (es besteht ein Routing), dann igorieren
 * Ton auch sendeseitig ( auf den Kanal, der von chan empfängt) schalten
 \*-------------------------------------------------------------------------------------*/
void Set_ExternalTone_FPGA( int bchan, int Value ) 
{
    int  src_bchan, tchan, dst_chan;
    int n, dst_chans_idx[N_CHANS];
    static int orig_dst_chan = CHAN_NO;

    DBG( DID_TRC, ( "Set_ExternalTone_FPGA (%d) TG%s%s"_LF_, 
                bchan, (Value & CODEC_TG1ON) ? "_1ON" : ((Value & CODEC_TG2ON) ? "" : "_OFF"),
                (Value & CODEC_TG2ON) ? "_2ON" : "" ));

#if (CONFIG_FBOX_UBIK2 == 3) /* nur die beiden NT-Kanaele */
    if ( bchan != 4 && bchan != 5 )
    {
        DBG( DID_ERR, ( "{%s} invalid bchan: %d"_LF_, __func__, bchan ));
        return ;
    }
#else
    return ;
#endif
    /* von welchem bchan empfängt bchan gerade? */ 
    src_bchan = chan_get_src_chan( bchan );
    /* Umsetzen nach chan */ 
    tchan = ( CODEC_TG1ON & Value ) == CODEC_TG1ON ? CHAN_TONE_DEF : 
            ( CODEC_TG2ON & Value ) == CODEC_TG2ON ? CHAN_TONE_SPEC : OFFTIMESLOT;

    DBG( DID_TRC, ( "{%s} 0x%X 0x%X"_LF_, 
                __func__, 
                ( unsigned char ) bchan, 
                ( unsigned char ) tchan ));

	if (( Value & ( CODEC_TG1ON_TG2ON )) == 0 )
    { /* keiner gesetzt -> ausschalten, wenn vorher gesetzt war */ 
        router_filv_del( FILV_TONE_GEN, bchan );
        router_filv( ); /* gleich übernehmen -> jeze is alter Zustand wiederhergestellt */ 
        if ( CHAN_NO != orig_dst_chan )
        {   /* wenn auch der ehemalige dest-chan auf den Tongen. geschaltet worden war -> wiederherstellen */ 
            router_filv_del( FILV_TONE_GEN, orig_dst_chan );
            orig_dst_chan = CHAN_NO;
        }
	} 
    else
    {   /* einschalten */ 
		if ( Value & CODEC_TG1ON )
        {   /* TG1 nur, wenn dieser channel nicht schon von einem anderen empfaengt */ 
            if ( BCHAN_VOIP3 >= src_bchan && src_bchan >= 0 )
            {
                DBG( DID_TRC, ( "{%s} TG1ON ignored, channel is in use"_LF_, __func__  ));
                return ;
            }
		}
		/* TG2 immer */
        router_filv_set( FILV_TONE_GEN, bchan, tchan );
        router_filv( ); 
        /* chan, der bisher von bchan empfangen hat, soll jetzt auch den Ton empfangen */ 
        n = chan_get_dst_idxs( bchan, -1, dst_chans_idx );
        if ( 0 == n )
            dst_chan = CHAN_NO;
        else if ( n == 1 )
            dst_chan = routing_table[dst_chans_idx[0]].chan; 
        else
        {
            ASSERT( 0 );
            return ;
        }
        if ( CHAN_NO != dst_chan )
        {
            ASSERT( CHAN_NO == orig_dst_chan );
            orig_dst_chan = dst_chan;
            router_filv_set( FILV_TONE_GEN, dst_chan, tchan );
        }
    }
    router_filv( ); /* gleich übernehmen -> jeze is alter Zustand wiederhergestellt */ 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ChangeState_FPGA( int slot, unsigned int NewState ) 
{
    unsigned change;
    unsigned switched_on;
    unsigned switched_off;

    if ( N_SLICS == 0 )
        return;

    slot += FirstABCodecSlot;

    if ( FALSE == slot_is_ab( slot ))
        return ;

	change         = ( AB_State[slot] ^ NewState );
	AB_State[slot] = NewState;

    if ( change != 0 ) 
    {
        switched_on  = change & NewState;
        switched_off = change & ~NewState;
#if !defined(NDEBUG)    
        {
            static char on_str[0xff];
            static char off_str[0xff];
            
            if ( switched_on || switched_off )
                DBG( DID_INFO, ("(%u) 0x%04X ON: %s,OFF: %s"_LF_, 
                            slot, 
                            NewState,
                            dbg_ab_state( switched_on, on_str, sizeof( on_str )),
                            dbg_ab_state( switched_off, off_str, sizeof( off_str ))));
        }
#endif    
        if ( change & ( CODEC_POWERUP | CODEC_RING | CODEC_CLIP | CODEC_POLREV | CODEC_TGLOOP | CODEC_CHARGE )) 
        {
            if ( change & ( CODEC_POWERUP | CODEC_POLREV | CODEC_RING )) 
            {
                if ( NewState & CODEC_POLREV )
                    slic_set_ring( slot, ! RING_A_ACTIVE, ! RING_B_ACTIVE );
                else
                    slic_set_ring( slot, RING_A_ACTIVE, RING_B_ACTIVE );
            }
            
#if defined(_USE_TTX_)
#error TTX
            if ( change & CODEC_CHARGE )
            {
                ttx_switch( slot, NewState & CODEC_CHARGE ? 1 : 0 );
            }
#endif
            if ( change & CODEC_POWERUP )
                dtmf_scan_reset_slot( slot );

            if ( change & ( CODEC_POWERUP  | CODEC_RING )) {
                ringtoggle[slot] = ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP ) ? 4 : 0; 
                slic_enable_ring( slot, ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP | CODEC_RING ) ? 1 : 0 );
			}
            if ( change & ( CODEC_POWERUP | CODEC_CLIP | CODEC_RING )) 
                codec_onoff( slot, NewState & ( CODEC_POWERUP | CODEC_CLIP | CODEC_RING ));
        }
        /* FIXME: TTX */ 
        if ( switched_on & CODEC_CLIP )
            ; // GPIO_SetOutput( UBIK2_GPIO_TTX_BIT( slot )); /* sonst fehlen uns 3dB im oberen Bereich*/
        else if ( switched_off & CODEC_CLIP )
            ; /*; GPIO_SetInput( UBIK2_GPIO_TTX_BIT( slot )); [+ TTX Pin als Input, sonst Störungen +]*/

        /* während des Klingelns muss die Empfangsdaten vom CODEC verworfen werden, da sie vom Klingeln gestört werden 
         * hier können nur channel stumm geschaltet werden, die schon geroutet worden sind,
         * alle anderen werden in Set_Timeslot_FPGA gesperrt,
         * Ausschalten immer hier, bzw. in TGLOOP */ 

        /* if ( change & ( CODEC_POWERUP | CODEC_RING ))  */
        if ( change & ( CODEC_RING )) 
        {
            int i, n, dst_chan_idxs[N_CHANS];

            /* if (( CODEC_POWERUP | CODEC_RING ) == ( NewState & ( CODEC_POWERUP | CODEC_RING ))) */
            if (( CODEC_RING ) == ( NewState & ( CODEC_RING )))
            {
                n = chan_get_dst_idxs( slot_get_chan( slot, _SRC_), FILV_SET_TIMESLOT, dst_chan_idxs );
                /* n = chan_get_dst_idxs( slot_get_chan( slot, _SRC_), -1, dst_chan_idxs ); */
                for ( i=0; i<n; i++ )
                    router_filv_set( FILV_CHANGE_STATE, routing_table[dst_chan_idxs[i]].chan, OFFTIMESLOT );   /* diese channel empfangen jetzt Ruhe */ 
            }
            else
            {  /* die channel, die daten von OFFTIMESLOT erhalten, auf FILV_CHANGE_STATE ->  wieder zurückschalten */ 
                n = chan_get_dst_idxs( slot_get_chan( slot, _SRC_), FILV_SET_TIMESLOT, dst_chan_idxs );
                /* n = chan_get_dst_idxs( OFFTIMESLOT, FILV_CHANGE_STATE, dst_chan_idxs ); */
                for ( i=0; i<n; i++ )
                {
                    router_filv_del( FILV_CHANGE_STATE, routing_table[dst_chan_idxs[i]].chan );
                    router_filv_del( FILV_TONE_GEN, routing_table[dst_chan_idxs[i]].chan );
                }
            }
        }
#if defined(_USE_LMR_)
        if ( switched_on & CODEC_LMR )
            lmr_reset( slot );
        else if ( switched_off & CODEC_LMR )
            lmr_set_level( slot, LMR_OFF );
#endif        

        if ( change & CODEC_TGLOOP ) 
        {
			if (( NewState & ( CODEC_TGLOOP | CODEC_TG1ON )) == ( CODEC_TGLOOP | CODEC_TG1ON )) 
            {  /* Rufton zum Anrufer, d.h. Ton auf POTS */ 
                if ( switched_off & CODEC_V23 )
                {
                    router_filv_del( FILV_TONE_GEN, slot_get_chan( slot, _SRC_) );
                }
                tgloop_onoff( slot, ON, CHAN_TONE_DEF );
			} 
            else 
            {
                tgloop_onoff( slot, OFF, CHAN_TONE_DEF );
            }
        }
        /* else if ( change & ( CODEC_TG1ON | CODEC_TG2ON | CODEC_RXOFF | CODEC_V23 ) ) */
        if ( change & ( CODEC_TG1ON | CODEC_TG2ON | CODEC_RXOFF | CODEC_V23 ) )
        {
            if (( NewState & CODEC_TG1ON_TG2ON ) != CODEC_TG1ON_TG2ON )
            {   
                if ( NewState & CODEC_V23 )
                {
                    router_filv_set( FILV_CLIP_GEN, slot_get_chan( slot, _SRC_), _V23_CLIP_SLOT_ );
                    /* codec_onoff( slot, ON ); */
                }
                else if ( NewState & CODEC_RXOFF )
                {   /* slot soll nicht hören */ 
                    router_filv_del( FILV_CHANGE_STATE, slot_get_chan( slot, _SRC_));
                    router_filv_del( FILV_CLIP_GEN, slot_get_chan( slot, _SRC_));
                }
                else if ( NewState & CODEC_TG1ON )
                {
                    router_filv_set( FILV_CHANGE_STATE, slot_get_chan( slot, _SRC_), CHAN_TONE_DEF );
                }
                else if ( NewState & CODEC_TG2ON )
                {
                    router_filv_set( FILV_CHANGE_STATE, slot_get_chan( slot, _SRC_), CHAN_TONE_SPEC );
                }
                else  
                {
                    router_filv_del( FILV_CHANGE_STATE, slot_get_chan( slot, _SRC_));
                    router_filv_del( FILV_CLIP_GEN, slot_get_chan( slot, _SRC_));
                    if (( NewState & CODEC_POWERUP ) == 0 )
                        codec_onoff( slot, OFF );
                }
            }
            else 
            { 
                router_filv_set( FILV_CHANGE_STATE, slot_get_chan( slot, _SRC_), CHAN_TONE_MIXED );
            }
        }    
    }
    router_filv( );
    ul_channel_statechange();   /*--- AB_States geaendert: evtl. Auswirkungen auf aktuelle Ul-Chan-Verbindung! ---*/
    return; 
}

/*-------------------------------------------------------------------------------------*\
 * slot: 0..MAX_SLOTS: phys. slots (AB/POTS), > MAX_SLOTS: virtuelle slots zum Verschalten
 * Rx1,Tx1: Sender/Empfänger
 * Rx2: nur für 3pty
 * Tx2: ignorieren
 * AB <-> VOIP: zweimal gleicher slot, slot ist hier phys. slot, d.h. 0 == 0x80, 1 = 0x81, ..
 * ===========
 *  Set_Timeslot( 0, 8, 0xff )          // 8 -> 0x80  
 *  Set_Timeslot( 0, 0xff, 8 )          // 0x80  -> 8
 *      Set_Timeslot( 0, 0x0B, 0x80 )   // aus
 *
 * AB <-> POTS
 * ===========
 *  Set_Timeslot_FPGA( 0, 0x46, 0x46 ) -> d.h. 0x80 in beide Richtungen mit pots verbinden 
 *  Set_Timeslot_FPGA( 0, 0x08 0x08 0xFF 0xFF ) ????
 *
 *  Set_Timeslot_FPGA( 0, 0xFF 0x80 0xFF 0xFF )  Rx don't change, Tx ausschalten 
 *
 *
 * !! für ISDN: slot ist virtuell, d.h. slot > MAX_SLOTS
 * NT1/2 <-> VOIP
 *  ein ...
 *  Set_Timeslot_FPGA( 4 0x08 0x04 0xFF 0xFF )
 *  Set_Timeslot_FPGA( 5 0x04 0x08 0xFF 0xFF )
 *  aus ...
 *  Set_Timeslot_FPGA( 4 0x0B 0x84 0xFF 0xFF )
 *  Set_Timeslot_FPGA( 5 0x0B 0x85 0xFF 0xFF )
 *
 * 3PTY 
 * ====
 * 7120
 * ====
 *  ein (AB0/AB1/POTS): 
 *      Set_Timeslot_FPGA}(2) 0x81 0x82 0x46 0x46
 *  Auflegen von POTS:
 *      Set_Timeslot_FPGA}(2) 0xB 0x82 0xFF 0xFF  -> alle Verbindungen beenden 
 *      Set_Timeslot_FPGA}(2) 0x81 0x82 0xFF 0xFF -> Verbindung zwischen x81 <-> x82
 * 5010
 * ====
 *  Set_Timeslot_FPGA 1 0x46 0x46 0x08 0x08   // Dreikonf. für AB0, VOIP und POTS ein 
 *  Set_Timeslot_FPGA 1 0x0B 0x81 0xFF 0xFF   // ausschalten
 *
 * 5012
 * ====
 *
 * EIN: TE1 NT1 NT2  , d.h. hier werden die beteiligten nacheinander angegeben
    [00013207]{Set_Timeslot_FPGA}(4) 0x04 0x00 0x05 0xFF  

   AUS: TE1 <-> NT1 (auf gleichem slot), d.h. sobald ein beteiligter chan anderweitig verschaltet wird, 
   ist die Dreierkonf. beendet
    [00014164]{Set_Timeslot_FPGA}(4) 0x04 0x00 0xFF 0xFF  
    [00014164]{Set_Timeslot_FPGA}(5) 0x00 0x04 0xFF 0xFF

 * CALLTHROUGH  (Bsp.: ISDN eingehend nach VOIP 
 * ===========
    1. {BLK_TO_ISDN_Open}(0),0/0     // wird von TelefonApp geöffnet und auch getriggert 
    2. {BLK_TO_ISDN_Open}(1),8/8     // VOIP-channel belegen
    !!! Achtung: der nächste SetTimeslot kommt immer auf slot 3, wird von Telefon als virt. Resource benutzt
    3. {Set_Timeslot_FPGA}(3) 0x8 0x0 0xFF 0xFF  // VOIP für RX/TX mit 0 verbinden, aber RX Daten von 0 weiter nach oben
    4. {Set_Timeslot_FPGA}(4) 0x0 0x8 0xFF 0xFF  
\*-------------------------------------------------------------------------------------*/
void Set_Timeslot_FPGA( int slot, char Rx1, char Tx1, char Rx2, char Tx2 ) 
{
    int rx_chan, tx_chan;
    int chan, cochan[2]; 
    int i;
#if defined( _USE_3PTY_ )
    int chans_3pty[3];
#endif

    if ( slot < MAX_SLOTS ) 
    { /*--- nur für Nebenstellen !!!! ---*/
        if ( N_SLICS == 0 && slot != 3 ) {  /* Durchwahl: initiale Verbindung der CT-Teilnehmer */ 
            /*--- keine SLICS ---*/
            return;
        }    
        if ( 0 != N_SLICS )                 /* siehe Durchwahl oben, FirstABCodecSlot */ 
            slot += FirstABCodecSlot;   

        Rx1 = MapCodecChan(Rx1);
        Tx1 = MapCodecChan(Tx1);
        Rx2 = MapCodecChan(Rx2);
        Tx2 = MapCodecChan(Tx2);
    }
    else if ( Rx2 != -1 )/* bei 3-er Konf. kann einer der beteiligten channel auch ab sein */ 
    {
        Rx1 = MapCodecChan(Rx1);
        Tx1 = MapCodecChan(Tx1);
        Rx2 = MapCodecChan(Rx2);
        Tx2 = MapCodecChan(Tx2);
    }

    DBG( DID_INFO, ( "{%s}(%d) 0x%X 0x%X 0x%X 0x%X"_LF_, 
                __func__,
                slot,
                ( unsigned char ) Rx1,
                ( unsigned char ) Tx1,
                ( unsigned char ) Rx2,
                ( unsigned char ) Tx2 ));

    if ( -1 >= slot || N_VALID_SLOTS <= slot )  /* auch > MAX_ROUTING_SLOTS da rekursiver Aufruf */ 
    {
        DBG( DID_ERR, ( "{%s}(%d) slot invalid"_LF_, __func__, slot ));
        return;
    }
      
    rx_chan = ( unsigned char ) Tx1;
    tx_chan = ( unsigned char ) Rx1;
    if ( 0xff != rx_chan )
        rx_chan &= ~0x40;
    if ( 0xff != tx_chan ) 
        tx_chan &= ~0x40;

    /* wenn für rx_chan  schon ein slot gesetzt war -> jetzt löschen, 
     * um so späteres Ausschalten auf diesen slot und damit den channel zu unterbinden */ 
    for ( i=0; i<N_VALID_SLOTS; i++ )
    {
        if ( rx_chan == g_slot_chans[i][_SRC_] )  /* nur diese Richtung benutzt */ 
        {
            DBG( DID_INFO, ( "{%s}(%d) slot invalidated for 0x%X ..."_LF_, __func__, i, rx_chan ));
            g_slot_chans[i][_SRC_] = CHAN_NO;
        }
    }

#if defined( _USE_3PTY_ )
    chans_3pty[0] = CHAN_NO;
    chans_3pty[1] = CHAN_NO;
    chans_3pty[2] = CHAN_NO;

    if ( 0xFF != ( unsigned char ) Rx2 )
    {   /* nur dann 3pty einschalten */ 
        add_group_t *p_add_group = NULL; 
        
        if ( slot_is_analog( slot ))
        {/* 3PTY über Set_Timeslot( slot, chan1, chan1, chan2, chan2 ), erster (analoger) chan ist in slot codiert */ 
            chans_3pty[0] = slot_get_chan( slot, _SRC_ );
            chans_3pty[1] = tx_chan;
            chans_3pty[2] = ( unsigned char ) Rx2 & ~0x40;
        }
        else
        {/* 3PTY über Set_Timeslot( slot, chan1, chan2, chan3, 0xFF ) */ 
            chans_3pty[0] = tx_chan;
            chans_3pty[1] = rx_chan;
            chans_3pty[2] = ( unsigned char ) Rx2 & ~0x40;
        }
        DBG( DID_INFO, ( "{%s} [3PTY] 0x%X 0x%X 0x%X"_LF_,
                  __func__,
                  chans_3pty[0],
                  chans_3pty[1],
                  chans_3pty[2] ));

        p_add_group = add_connect( slot, chans_3pty );
        if ( NULL == p_add_group )
        {
            DBG( DID_ERR, ( "{%s} switching 3PTY for slot %d failed, ignoring ... "_LF_, __func__, slot ));
            return ;
        }
        slot_set_chan( slot, _SRC_, chans_3pty[0] );

        return ;
    }
#endif  /* _USE_3PTY_ */ 

    chan = CHAN_NO;
    cochan[_DST_] = CHAN_IGNORE;
    cochan[_SRC_] = CHAN_IGNORE;

    if ( -1 >= ( chan = slot_get_chan( slot, _SRC_ )))
    {   /* slot ist noch nicht verwendet worden */ 
        if (( slot + 0x80 ) == rx_chan && OFFTIMESLOT == tx_chan )
        {   /* Abschalten eines nicht benutzten slots .... */ 
            DBG( DID_ERR, ( "{%s}(%d) slot not in use, ignored ... "_LF_, __func__, slot ));
            return ;
        }
        if ( ! slot_is_analog( slot ))
        {
            slot_set_chan( slot, _SRC_, rx_chan );
            chan = rx_chan;
        }
        else
        {
            ASSERT( 0 );
            return ;
        }
    }
#if !defined(NDEBUG)
    DBG( DID_TRC, ( "{%s}(%d) slot assigned to channel: %#x"_LF_, __func__, slot, chan ));
#endif
    /* hier ist chan gesetzt */ 
    if ( 0xff != tx_chan )
    {
        if ( OFFTIMESLOT == tx_chan )
            cochan[_SRC_] = CHAN_NO;
        else
            cochan[_SRC_] = tx_chan;
    }
    if ( slot_is_analog( slot ))    
    { /* hier können auch beide Richtungen festgelegt werden */ 
        if ( 0xff != rx_chan )
        {
            if ( chan == rx_chan ) 
            {
                /* wegen Set_Timeslot( 1, 0x82, 0x81, ... ), d.h intern AB2 <-> AB1  */ 
                if (( 0xff != tx_chan ) && ( 0x80 == ( 0x80 & tx_chan )) && ( tx_chan != rx_chan ))
                    cochan[_DST_] = tx_chan;  /* x81 soll nach x82 senden und von x82 empfangen */ 
                else 
                    cochan[_DST_] = CHAN_NO;
            }
            else
                cochan[_DST_] = rx_chan;
        }
    }
    else 
    {   /* isdn */ 
        if (( slot + 0x80 ) == rx_chan )
        {
           slot_set_chan( slot, _SRC_, CHAN_NO );
        }
        else
        {
            if ( 3 != slot ) /* siehe Durchwahl */ 
                if ( chan != rx_chan )
                {
                    chan = rx_chan;                            
                    slot_set_chan( slot, _SRC_, chan );
                    DBG( DID_TRC, ( "{%s}(%d) slot remapped to chan %#x"_LF_, __func__, slot, chan ));
                    /* ASSERT( chan == rx_chan ); */
                }
        }
    }
    DBG( DID_TRC, ( "{%s}(%d) 0x%X -> 0x%X | 0x%X <- 0x%X"_LF_, 
                __func__, slot, 
                ( unsigned char ) chan, 
                ( unsigned int ) cochan[_DST_],
                ( unsigned char ) chan, 
                ( unsigned int ) cochan[_SRC_] ));

    if ( CHAN_IGNORE != cochan[_DST_] && CHAN_NO != cochan[_DST_] )
    {
        if ( 0 == (( CHAN_T_ANALOG | CHAN_T_ISDN | CHAN_T_VOIP ) & chan_get_type( cochan[_DST_] )))
        {
            ASSERT( 0 );
            return ;
        }
    }
    if ( CHAN_IGNORE != cochan[_SRC_] && CHAN_NO != cochan[_SRC_] )
    {
        if ( 0 == (( CHAN_T_ANALOG | CHAN_T_ISDN | CHAN_T_VOIP | CHAN_T_TONE ) & chan_get_type( cochan[_SRC_] )))
        {
            ASSERT( 0 );
            return ;
        }
    }

#if defined( _USE_3PTY_ )
    /* Release der 3-er Konf. implizit ( Set_Timeslot_FPGA( slot, Rx == new chan, Tx == new chan, xxxx  ) oder 
     * explizit ( Set_Timeslot_FPGA( slot, 0x0B, 0x80 + slot, ... ) */ 
    chans_3pty[0] = chan;

    if ( CHAN_IGNORE == cochan[_DST_] )
        chans_3pty[1] = CHAN_NO; 
    else 
        chans_3pty[1] = cochan[_DST_];

    if ( CHAN_IGNORE == cochan[_SRC_] )
        chans_3pty[2] = CHAN_NO;
    else
        chans_3pty[2] = cochan[_SRC_];

    if ( TRUE == add_release( chans_3pty ))
    {   /* hier kann bei nachfolgender, impliziter Neuverschaltung die oben schon 
           erfolgte Zuordnung verloren gehen, deshalb nur dann slot freigeben, wenn keine Neuverschaltung */ 
        if ( CHAN_NO == chans_3pty[1] && CHAN_NO == chans_3pty[2] )
            slot_set_chan( slot, _SRC_, CHAN_NO );
    }
#endif
    /* jetzt schalten */ 
    if ( CHAN_NO != chan )
    {
        if ( CHAN_NO == cochan[_DST_] )
        { /* alle chans auschalten, die von chan empfangen */ 
            int i, n, dst_chan_idxs[N_CHANS];
            n = chan_get_dst_idxs( chan, FILV_SET_TIMESLOT, dst_chan_idxs );
            for ( i=0; i<n; i++ ) {

				router_filv_del( FILV_CHANGE_STATE, routing_table[dst_chan_idxs[i]].chan );
				router_filv_del( FILV_TONE_GEN, routing_table[dst_chan_idxs[i]].chan );
				router_filv_del( FILV_TG_LOOP, routing_table[dst_chan_idxs[i]].chan );

                router_filv_del( FILV_SET_TIMESLOT, routing_table[dst_chan_idxs[i]].chan );
			}
        }
        else if ( CHAN_IGNORE != cochan[_DST_] )
            router_filv_set( FILV_SET_TIMESLOT, cochan[_DST_] & 0xff, chan );
        if ( CHAN_NO == cochan[_SRC_] )
            router_filv_del( FILV_SET_TIMESLOT, chan );
        else if ( CHAN_IGNORE != cochan[_SRC_] )
            router_filv_set( FILV_SET_TIMESLOT, chan, cochan[_SRC_] & 0xff );
    }
    /*-------------------------------------------------------------------------------------*\
     Vorsicht! es gibt Nebenläufigkeiten (z.B. wenn Open von Blockebene)
     wenn es nicht sofort gemacht wird 
     so wie es aussieht gibt es jedoch keine Probleme bzgl. CLIP falls sofort übernommen.
    \*-------------------------------------------------------------------------------------*/
    router_filv(  ); 
    return; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetStatusLED_FPGA( unsigned int StatusLED, char OnOff )
{
    /* DBG( DID_TRC, ( "{%s}"_LF_, __func__ )); */
    return; 
}
#if defined(_USE_POTS_)
/***********************************************
 * Pin-Belegung POTS
 * CLARE                FPGA
 * I/O   PIN   NAME     PIN     NAME         
 * -----------------------------------
 * I     8     /OH      74      POTS_OFFHOOK    
 * O     9     /RING    72      POTS_RING
 * I    10     /CID     71      POTS_CID
 * O    11     /RX-(OH) 75      OFFHOOK_DONE
 * 
 ***********************************************/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Init_POTS_FPGA(void)
{
    int slot;

    if ( ! FPGA_initialized )
    {
        ASSERT( FPGA_initialized );
        return 0; 
    }
    
    if ( FirstPotsCodecSlot == -1 || TRUE == POTS_initialized ) 
    {
        DBG( DID_ERR, ( "{%s} ignored ..."_LF_, __func__ )); 
        return (MaxPotsCodecSlot - FirstPotsCodecSlot);
    }

    for ( slot=FirstPotsCodecSlot; slot<MaxPotsCodecSlot; slot++ ) 
        codec_onoff( slot, OFF );
    POTS_initialized = TRUE;

    DBG( DID_INFO, ( "{%s} done, FirstPots: %d, number: %d"_LF_, __func__, 
                FirstPotsCodecSlot, MaxPotsCodecSlot - FirstPotsCodecSlot ));

    DBG_DUMP_FPGA( DID_TRC, ( "Init_POTS_FPGA" ));

    ASSERT( N_POTS == ( MaxPotsCodecSlot - FirstPotsCodecSlot ));
    
    return ( MaxPotsCodecSlot - FirstPotsCodecSlot );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Line_FPGA( int slot, int Linestate )
{
    reg_gpio_t s_reg_gpio;
    int codec_onoff_state = -1;
    int pots_slot;
    int i, n, pots_dst_idxs[N_CHANS];

    if ( -1 >= FirstPotsCodecSlot )
    {
        DBG( DID_TRC, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return; 
    }

    pots_slot = slot + FirstPotsCodecSlot;
    if ( pots_slot >= MaxPotsCodecSlot )
    {
        DBG( DID_ERR, ( "{%s}(%d) slot invalid"_LF_, __func__, slot ));
        return;
    }
    ASSERT((pots_slot - FirstPotsCodecSlot) < sizeof(POTS_State)/ sizeof(unsigned int));

    if ( POTS_State[pots_slot - FirstPotsCodecSlot] == Linestate )
        return;

    DBG( DID_INFO, ( "{%s}(%d/%d) %s -> %s"_LF_, __func__, slot, pots_slot, 
                dbg_value( dbg_fpga_pots_state, POTS_State[pots_slot - FirstPotsCodecSlot] ), 
                dbg_value( dbg_fpga_pots_state, Linestate )));

    if ( ONHOOK_CLIP == POTS_State[pots_slot - FirstPotsCodecSlot] ) {
        g_clip_detect_on = 0;
	} else if ( CONNECTED_CLIP_OH == POTS_State[pots_slot - FirstPotsCodecSlot] ) {
		/* alle chans, die auf FILV_SET_POTS_LINE von OFFTIMESLOT empfangen abschalten */ 
		n = chan_get_dst_idxs( OFFTIMESLOT, FILV_SET_POTS_LINE, pots_dst_idxs );
		for ( i=0; i<n; i++ )
			router_filv_del( FILV_SET_POTS_LINE, routing_table[pots_dst_idxs[i]].chan ); /* OFFTIMESLOT in POTS _DST_: Empfang von POTS aus */ 
		router_filv_del( FILV_SET_POTS_LINE, CHAN_POTS ); 
	}
		
    POTS_State[pots_slot - FirstPotsCodecSlot] = Linestate;

    s_reg_gpio.r = fpga_read( REG_OUT ); 

    switch ( Linestate ) 
    {
    case ONHOOK_: /* ON-Hook */
        s_reg_gpio.b.pots_OFFHOOK    = POTS_ONHOOK;
        s_reg_gpio.b.pots_CID        = 1;
        codec_onoff_state = OFF;
        SetDTMF_TGS_FPGA( pots_slot - FirstPotsCodecSlot, 0 );  /* reset tone gen.  */ 
        /* alle chans, die auf FILV_SET_POTS_LINE von OFFTIMESLOT empfangen abschalten */ 
        n = chan_get_dst_idxs( OFFTIMESLOT, FILV_SET_POTS_LINE, pots_dst_idxs );
        for ( i=0; i<n; i++ )
            router_filv_del( FILV_SET_POTS_LINE, routing_table[pots_dst_idxs[i]].chan ); /* OFFTIMESLOT in POTS _DST_: Empfang von POTS aus */ 
		break;
	case ONHOOK_CLIP: /* ON-Hook CLIP-Erkennung */
        Block_InitCLIP( pots_slot - FirstPotsCodecSlot);  /* intern beginnen die pots bei 0 !!! */ 
        tuut_filter_init( pots_slot - FirstPotsCodecSlot);
        s_reg_gpio.b.pots_OFFHOOK    = POTS_ONHOOK;
        s_reg_gpio.b.pots_CID        = 0;
        codec_onoff_state = ON;
        g_clip_detect_on = 1;
		break;
	case OFFHOOK_REQ: /* OFF-Hook Req */
        s_reg_gpio.b.pots_OFFHOOK    = POTS_OFFHOOK;
        s_reg_gpio.b.pots_CID        = 0;  /* ??? */ 
        codec_onoff_state = ON;
		break;
	case OFFHOOK_OUT: /* OFF-Hook outgoing */
        tuut_filter_init( pots_slot - FirstPotsCodecSlot);
        break;
	case OFFHOOK_OUT_RX_OFF:   /* POTS senden aus */ 
        /* alle chans ermitteln, die von POTS empfangen und auf Ruhe schalten */ 
        n = chan_get_dst_idxs( CHAN_POTS, -1, pots_dst_idxs );
        for ( i=0; i<n; i++ )
            router_filv_set( FILV_SET_POTS_LINE, routing_table[pots_dst_idxs[i]].chan, OFFTIMESLOT ); /* OFFTIMESLOT in POTS _DST_: Empfang von POTS aus */ 
		break;
	case OFFHOOK_OUT_RX_ON:    /* POTS senden ein */
        codec_onoff_state = ON;
        /* alle chans, die auf FILV_SET_POTS_LINE von OFFTIMESLOT empfangen abschalten */ 
        n = chan_get_dst_idxs( OFFTIMESLOT, FILV_SET_POTS_LINE, pots_dst_idxs );
        for ( i=0; i<n; i++ )
            router_filv_del( FILV_SET_POTS_LINE, routing_table[pots_dst_idxs[i]].chan ); /* OFFTIMESLOT in POTS _DST_: Empfang von POTS aus */ 
		break;
	case OFFHOOK_IN: /* OFF-Hook incomming */
        tuut_filter_init( pots_slot - FirstPotsCodecSlot);
        codec_onoff_state = ON;
		break;
	case CONNECTED: /* Connected */
        codec_onoff_state = ON;
		break;
	case CONNECTED_CLIP_OH:
        codec_onoff_state = ON;
        /* alle chans ermitteln, die von POTS empfangen und auf Ruhe schalten */ 
        n = chan_get_dst_idxs( CHAN_POTS, -1, pots_dst_idxs );
        for ( i=0; i<n; i++ )
            router_filv_set( FILV_SET_POTS_LINE, routing_table[pots_dst_idxs[i]].chan, OFFTIMESLOT ); /* OFFTIMESLOT in POTS _DST_: Empfang von POTS aus */ 
    	/* wenn in Empfangsrichtung auf Ruhe und LOOP aus  */
		router_filv_set( FILV_SET_POTS_LINE, CHAN_POTS, OFFTIMESLOT ); 
		break;
    }
    fpga_write( REG_OUT, s_reg_gpio.r ); 
    if ( codec_onoff_state > -1 )
        codec_onoff( POTS_SLOT, codec_onoff_state );

    router_filv( );
    ul_channel_statechange();   /*--- POTS_States geändert: evtl. Auswirkungen auf aktuelle Ul-Chan-Verbindung! ---*/

    DBG_DUMP_FPGA( DID_TRC, ( "Set_POTS_Line_FPGA" ));

    return; 
}
/*-------------------------------------------------------------------------------------*\
 * AUFBAU
 * ======
 * Set_POTS_Timeslot_FPGA (1) 0x0B 0x06              // Senden auf POTS gesperrt, Empfangen möglich
 * Set_Timeslot_FPGA      (0) 0x46 0xFF 0xFF 0xFF    // AB 0 bekommt daten von 6
 * Set_Timeslot_FPGA      (0) 0xFF 0x46 0xFF 0xFF    // AB 0 sendet daten nach 6
 * Set_POTS_Timeslot_FPGA (1) 0x06 0x06              // in beide Richtungen durchlassen
 *
 * ABBAU
 * =====
 * Set_Timeslot_FPGA      (0) 0x0B 0x80 0xFF 0xFF    // empfangen von Ruhe, senden auf sich selbst
 * Set_POTS_Timeslot_FPGA (1) 0x0B 0x0B
 *
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Timeslot_FPGA( int pots_slot, char Rx1, char Tx1 )
{
    int dir, pots_chan, pots_idx, cochans[2];
    int i, n, pots_dst_idxs[N_CHANS];

    pots_slot += FirstPotsCodecSlot;

    if ( ! slot_is_pots( pots_slot ))
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, pots_slot ));
        return; 
    }
    pots_chan = slot_get_chan( pots_slot, _SRC_ );
    if ( -1 == ( pots_idx = chan_get_idx( pots_chan )))
    {
        ASSERT( 0 );
        return ; 
    }
    if ( pots_chan != CHAN_POTS )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, pots_chan ));
        return ;
    }
    cochans[_DST_] = ( unsigned char ) Tx1;  /* wenn hier OFFTIMESLOT: kein Empfangen von POTS */ 
    cochans[_SRC_] = ( unsigned char ) Rx1;  /* wenn hier OFFTIMESLOT: kein Senden auf POTS */ 

    if ( OFFTIMESLOT == cochans[_DST_] && OFFTIMESLOT == cochans[_SRC_] )
    { /* wenn beide auf Ruhe, dann ausschalten */ 
        cochans[_DST_] = CHAN_NO;
        cochans[_SRC_] = CHAN_NO;
    }

    DBG( DID_INFO, ( "{%s}(%d) 0x%X 0x%X"_LF_, 
                __func__, 
                pots_slot, 
                ( unsigned char ) cochans[_SRC_], 
                ( unsigned char ) cochans[_DST_] ));

    for ( dir=0; dir<2; dir++ )
    {
        if ( 0xff != ( cochans[dir] & 0xff ))
            cochans[dir] &= ~0x40;
        if ( OFFTIMESLOT == cochans[dir] )/* _DST_: kein Empfang von POTS ; _SRC_: kein Senden auf POTS */ 
            g_pots_blocked[dir] = TRUE;
        else if ( cochans[dir] == pots_chan )
            g_pots_blocked[dir] = FALSE;
        else if ( CHAN_NO == cochans[dir] )
            g_pots_blocked[dir] = FALSE;
        else
        {
            DBG( DID_ERR, ( "{%s} 0x%X invalid"_LF_, 
                __func__, 
                ( unsigned char ) cochans[dir] ));
            return ;
        }
    }
 
    /* wenn in Empfangsrichtung blockiert -> auf Ruhe und LOOP aus  */
    if ( g_pots_blocked[_SRC_] )
        router_filv_set( FILV_SET_POTS_TIMESLOT, pots_chan, OFFTIMESLOT ); 
    else
        router_filv_del( FILV_SET_POTS_TIMESLOT, pots_chan ); 
    
    /* alle channel die ggw. von POTS empfangen ggf. blockieren, d.h. auf Ruhe schalten, LOOP off  */
    /* wird auch bei späterem Einschalten anderer chans geprüft  */
    n = chan_get_dst_idxs( pots_chan, -1, pots_dst_idxs );
    for ( i=0; i<n; i++ )
    {
        if ( g_pots_blocked[_DST_] )
            router_filv_set( FILV_SET_POTS_TIMESLOT, routing_table[pots_dst_idxs[i]].chan, OFFTIMESLOT ); 
        else
            router_filv_del( FILV_SET_POTS_TIMESLOT, routing_table[pots_dst_idxs[i]].chan ); 
    }
    /*-------------------------------------------------------------------------------------*\
     Vorsicht! es gibt Nebenläufigkeiten (z.B. wenn Open von Blockebene)
     wenn es nicht sofort gemacht wird 
     so wie es aussieht gibt es jedoch keine Probleme bzgl. CLIP falls sofort übernommen.
    \*-------------------------------------------------------------------------------------*/
    router_filv( ); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Get_POTS_LineState_FPGA( int slot )
{
	unsigned int i;
    reg_gpio_t s_reg_gpio, s_reg_gpio_edge;
    int pots_slot;

    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( pots_slot >= MaxPotsCodecSlot )
    {
        DBG( DID_ERR, ( "{%s}(%d) slot invalid"_LF_, __func__, slot ));
        return 0;
    }

	i = 0;
    s_reg_gpio.r = fpga_read( REG_IN ); 
	if ( s_reg_gpio.b.pots_OFFHOOK_IN == 0 ) 
    { /* OFFHOOK done */ 
		i |= 0x0100; 
	}
    s_reg_gpio_edge.r = fpga_read( REG_EDGE_DETECT ); 
	if ( s_reg_gpio_edge.b.pots_RING == 1 )  /* edge detected */ 
    {
		i |= 0x01; /* ring */ 
        /* write one to clear */ 
        s_reg_gpio_edge.b.pots_RING = 1;
        fpga_write( REG_EDGE_DETECT, s_reg_gpio_edge.r ); 
	}
    
#if !defined(NDEBUG)
	{
		static unsigned int old = ( unsigned int ) -1;
        if ( old == ( unsigned int ) -1 )
        {
            DBG( DID_TRC, ( "{%s}(%d) RING %s OFFHOOK_ACKN: %s"_LF_, 
                        __func__,
                        pots_slot, 
                        i & 0x01 ? "ON" : "OFF", 
                        i & 0x0100 ? "ON" : "OFF" ));
            old = i;
        }
        else
        {
            if (( i ^ old ) & 0x0101 )
            {
                DBG( DID_TRC, ( "{%s}(%d) 0x%04X RING %s OFFHOOK_ACKN: %s"_LF_, 
                            __func__,
                            pots_slot, 
                            i,
                            i & 0x01 ? "ON" : "OFF", 
                            i & 0x0100 ? "ON" : "OFF" ));
			    old = i;
            }
		}
	}
#endif 
	return i;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_POTS_FPGA(int slot)
{
    int pots_slot;
    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( -1 >= pots_slot || pots_slot >= MaxPotsCodecSlot )
    {
        DBG( DID_ERR, ( "{%s}(%d) slot invalid"_LF_, __func__, slot ));
        return 0;
    }
    /* DBG( DID_TRC, ( "{%s} (%d)"_LF_, __func__, slot )); */
    return 1; 
}
/*-------------------------------------------------------------------------------------*\
 * slot ist hier 1 für POTS
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_POTS_FPGA( int slot, char DTMFTone )
{
    int pots_slot = -1;

    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( pots_slot >= MaxPotsCodecSlot )
    {
        DBG( DID_ERR, ( "{%s}(%d) slot invalid"_LF_, __func__, slot ));
        return 1;
    }
    DBG( DID_INFO, ( "{%s} (%d) %d"_LF_, __func__, pots_slot, DTMFTone ));
    if ( DTMFTone == 0 )
    {
        dtmf_stop_send( pots_slot );
    }
    else 
    {
        dtmf_start_send( pots_slot, DTMFTone ); 
    }
    router_filv(  );   /* gleich verschalten */ 
    return DTMF_DONE;
}
#endif /*--- #if defined(_USE_POTS_) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
routing_table_t routing_table[] = 
{   
    /*                    h_chan    src_chan 16KKhz chan_type_t     ul_chan                  _DST_                  _SRC_            */ 
    { BCHAN_B1,         { -1, -1 }, CHAN_NO,   0,  CHAN_T_ISDN,    logic_chan_B1_Kanal_TE,  route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_B2,         { -1, -1 }, CHAN_NO,   0,  CHAN_T_ISDN,    logic_chan_B2_Kanal_TE,  route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_B1_,        { -1, -1 }, CHAN_NO,   0,  CHAN_T_INVALID, -1,                      NULL,                 NULL      },
    { BCHAN_B2_,        { -1, -1 }, CHAN_NO,   0,  CHAN_T_INVALID, -1,                      NULL,                 NULL      },
    { BCHAN_B1NT,       { -1, -1 }, CHAN_NO,   0,  CHAN_T_ISDN,    logic_chan_B1_Kanal_NT,  route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_B2NT,       { -1, -1 }, CHAN_NO,   0,  CHAN_T_ISDN,    logic_chan_B2_Kanal_NT,  route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_POTS,       { -1, -1 }, CHAN_NO,   0,  CHAN_T_ANALOG,  logic_chan_AnalogPOTS,   route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_VOIP1,      { -1, -1 }, CHAN_NO,   0,  CHAN_T_VOIP,    -1,                      route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_VOIP2,      { -1, -1 }, CHAN_NO,   0,  CHAN_T_VOIP,    -1,                      route_rx_put_blk,     route_tx_get_blk },
    { BCHAN_VOIP3,      { -1, -1 }, CHAN_NO,   0,  CHAN_T_VOIP,    -1,                      route_rx_put_blk,     route_tx_get_blk },
                                    
    { _V23_CLIP_SLOT_,  { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,    -1,                      NULL,                 route_tx_get_clip },
    { OFFTIMESLOT,      { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,     -1,                     NULL,                 route_tx_get_silence },
    { CHAN_DTMF,        { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,    -1,                      NULL,                 route_tx_get_dtmf },
    { CHAN_TONE_DEF,    { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,     -1,                     NULL,                 route_tx_get_tone },  
    { CHAN_TONE_SPEC,   { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,     -1,                     NULL,                 route_tx_get_tone },  
    { CHAN_TONE_MIXED,  { -1, -1 }, CHAN_NO,   0,  CHAN_T_TONE,     -1,                     NULL,                 route_tx_get_tone },  
                                    
#if defined(_USE_3PTY_)
    /*
                     --- port index ( IN_0 IN_1 OUT  )
                    |    
                    v                                */
    { CHAN_3PTY_0 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_0 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_0 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 

    { CHAN_3PTY_1 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_1 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_1 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 

    { CHAN_3PTY_2 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_2 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_2 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 

    { CHAN_3PTY_3 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_3 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_3 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 

    { CHAN_3PTY_4 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_4 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_4 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 

    { CHAN_3PTY_5 | 0,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_5 | 1,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     route_rx_put_3pty,    NULL },  /* Eingang */ 
    { CHAN_3PTY_5 | 2,  { -1, -1 }, CHAN_NO,   0, CHAN_T_3PTY,     -1,                     NULL,                 route_tx_get_3pty },  /* Ausgang */ 
#endif
    { 0x80,             { -1, -1 }, CHAN_NO,   0, CHAN_T_ANALOG,    logic_chan_AnalogAB,        route_rx_put_blk, route_tx_get_blk }, 
    { 0x81,             { -1, -1 }, CHAN_NO,   0, CHAN_T_ANALOG,    logic_chan_Manhattan1_Data, route_rx_put_blk, route_tx_get_blk },
    { 0x82,             { -1, -1 }, CHAN_NO,   0, CHAN_T_ANALOG,    logic_chan_Manhattan2_Data, route_rx_put_blk, route_tx_get_blk },
    { 0x83,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x84,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x85,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x86,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x87,             { -1, -1 }, CHAN_NO,   0,CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x88,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x89,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8A,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8B,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8C,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8D,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8E,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
    { 0x8F,             { -1, -1 }, CHAN_NO,   0, CHAN_T_VIRTUAL,   -1,                    NULL,                 NULL },
                                    
    { -2,               { -1, -1 }, CHAN_NO,   0, CHAN_T_INVALID,  -1,                     NULL,                 NULL }
};
/*-------------------------------------------------------------------------------------*\
 * 25 Hz at 8 kHz 
 * linear 
 * D:\Sources\dtmfgen>obj-debug\dtmfgen.exe -g 14000 -t 40
\*-------------------------------------------------------------------------------------*/
static const short g_sin_25_hz[320] = 
{

	      0,     275,     550,     824,    1098,    1372,    1646,    1918,    2190,    2461,    2731,    3000,    3268,    3535,    3800,    4064, 
	   4326,    4587,    4846,    5103,    5358,    5610,    5861,    6110,    6356,    6600,    6841,    7079,    7315,    7548,    7778,    8005, 
	   8229,    8450,    8667,    8881,    9092,    9300,    9503,    9703,    9899,   10092,   10281,   10465,   10646,   10822,   10994,   11162, 
	  11326,   11486,   11641,   11791,   11937,   12078,   12215,   12347,   12474,   12596,   12714,   12827,   12934,   13037,   13135,   13227, 
	  13315,   13397,   13474,   13546,   13613,   13675,   13731,   13782,   13828,   13868,   13903,   13933,   13957,   13976,   13989,   13997, 
	  14000,   13997,   13989,   13976,   13957,   13933,   13903,   13868,   13828,   13782,   13731,   13675,   13613,   13546,   13474,   13397, 
	  13315,   13227,   13135,   13037,   12934,   12827,   12714,   12596,   12474,   12347,   12215,   12078,   11937,   11791,   11641,   11486, 
	  11326,   11163,   10994,   10822,   10646,   10465,   10281,   10092,    9900,    9703,    9503,    9300,    9092,    8882,    8667,    8450, 
	   8229,    8005,    7778,    7548,    7315,    7079,    6841,    6600,    6356,    6110,    5861,    5611,    5358,    5103,    4846,    4587, 
	   4326,    4064,    3800,    3535,    3268,    3000,    2731,    2461,    2190,    1918,    1646,    1372,    1098,     824,     550,     275, 
	      0,    -274,    -549,    -825,   -1099,   -1373,   -1646,   -1919,   -2191,   -2462,   -2732,   -3001,   -3269,   -3534,   -3801,   -4063, 
	  -4327,   -4586,   -4845,   -5102,   -5357,   -5611,   -5862,   -6109,   -6355,   -6599,   -6840,   -7080,   -7314,   -7547,   -7777,   -8004, 
	  -8228,   -8449,   -8668,   -8882,   -9093,   -9300,   -9504,   -9704,   -9900,  -10091,  -10281,  -10466,  -10645,  -10823,  -10995,  -11163, 
	 -11327,  -11485,  -11640,  -11792,  -11936,  -12079,  -12214,  -12346,  -12475,  -12597,  -12713,  -12826,  -12935,  -13036,  -13134,  -13228, 
	 -13314,  -13398,  -13475,  -13547,  -13614,  -13674,  -13730,  -13781,  -13827,  -13867,  -13902,  -13932,  -13956,  -13975,  -13990,  -13998, 
	 -13999,  -13998,  -13990,  -13975,  -13956,  -13932,  -13902,  -13867,  -13827,  -13781,  -13732,  -13674,  -13614,  -13547,  -13475,  -13398, 
	 -13314,  -13228,  -13134,  -13038,  -12935,  -12826,  -12715,  -12596,  -12475,  -12346,  -12214,  -12079,  -11936,  -11792,  -11640,  -11485, 
	 -11327,  -11162,  -10995,  -10823,  -10645,  -10466,  -10280,  -10091,   -9899,   -9704,   -9504,   -9299,   -9093,   -8881,   -8668,   -8449, 
	  -8230,   -8006,   -7779,   -7547,   -7316,   -7080,   -6840,   -6599,   -6355,   -6109,   -5862,   -5610,   -5357,   -5102,   -4845,   -4586, 
	  -4327,   -4065,   -3801,   -3534,   -3269,   -3001,   -2732,   -2462,   -2191,   -1919,   -1645,   -1373,   -1098,    -825,    -549,    -274, 
	
};

/*-------------------------------------------------------------------------------------*\
 * obj-debug\dtmfgen.exe -g 4080 -t 100
\*-------------------------------------------------------------------------------------*/
static const short g_dtmfs[17][800] =
{
{

	    0,  6768,  9033,  5719,  -164, -4102, -3739,  -566,  1668,   412, -3355, -5922, -4112,  1761,  7804,  9502, 
	 5335, -1920, -7308, -7509, -3270,  1487,  3055,   962, -1881, -1953,  1605,  6028,  7187,  3162, -3877, -9127, 
	-8862, -3345,  3402,  6784,  5172,   915, -1919, -1090,  1977,  3602,  1244, -4021, -8141, -7378, -1506,  5731, 
	 9423,  7258,  1227, -4088, -5213, -2404,   921,  1346, -1496, -4615, -4347,   284,  6390,  9350,  6532,  -461, 
	-6915, -8606, -5001,   568,  3769,  2807,  -341, -1914,   153,  4287,  6545,  4054, -2300, -8265, -9464, -4880, 
	 2296,  7136,  6791,  2515, -1661, -2431,    69,  2613,  1906, -2318, -6820, -7487, -2858,  4374,  9284,  8494, 
	 2791, -3573, -6278, -4264,  -257,  1808,   251, -2963, -4063,  -937,  4751,  8677,  7343,  1065, -6055, -9229, 
	-6637,  -713,  3974,  4422,  1443, -1367,  -954,  2433,  5423,  4499,  -767, -6999, -9552, -6212,   912,  6965, 
	 8075,  4246,  -919, -3349, -1830,  1212,  2080,  -766, -5182, -7071, -3914,  2836,  8634,  9313,  4373, -2621, 
	-6859, -5995, -1765,  1759,  1738, -1100, -3276, -1783,  3040,  7539,  7679,  2502, -4826, -9326, -8030, -2228, 
	 3666,  5678,  3320,  -355, -1618,   625,  3907,  4438,   575, -5451, -9108, -7210,  -605,  6302,  8919,  5951, 
	  227, -3772, -3561,  -489,  1741,   495, -3365, -6150, -4560,  1271,  7539,  9636,  5818, -1339, -6915, -7445, 
	-3468,  1211,  2844,   821, -2037, -2165,  1414,  6030,  7494,  3701, -3354, -8902, -9051, -3829,  2890,  6477, 
	 5132,  1035, -1781,  -985,  2120,  3861,  1589, -3762, -8172, -7763, -2100,  5224,  9255,  7476,  1665, -3679, 
	-4989, -2352,   913,  1350, -1527, -4795, -4721,  -164,  6105,  9430,  6982,   140, -6463, -8498, -5215,   220, 
	 3481,  2643,  -443, -2041,    22,  4280,  6791,  4535, -1787, -7998, -9605, -5358,  1734,  6764,  6728,  2681, 
	-1437, -2262,   205,  2803,  2172, -2088, -6818, -7813, -3419,  3845,  9062,  8682,  3256, -3092, -5995, -4216, 
	 -335,  1725,   180, -3112, -4363, -1327,  4467,  8709,  7744,  1666, -5555, -9069, -6846, -1116,  3606,  4218, 
	 1372, -1410, -1010,  2439,  5616,  4909,  -285, -6705, -9637, -6666,   319,  6530,  7973,  4437,  -617, -3104, 
	-1679,  1345,  2260,  -589, -5162, -7335, -4424,  2305,  8365,  9456,  4844, -2085, -6511, -5931, -1898,  1589, 
	 1609, -1234, -3502, -2101,  2778,  7531,  8022,  3080, -4296, -9112, -8213, -2669,  3223,  5419,  3261,  -323, 
	-1591,   664,  4062,  4774,  1007, -5145, -9144, -7621, -1207,  5813,  8767,  6147,   593, -3446, -3376,  -396, 
	 1836,   604, -3349, -6360, -5005,   761,  7236,  9728,  6273,  -761, -6503, -7349, -3633,   958,  2643,   680, 
	-2201, -2400,  1194,  5999,  7776,  4236, -2811, -8634, -9195, -4284,  2382,  6154,  5065,  1128, -1667,  -895, 
	 2253,  4123,  1953, -3468, -8163, -8122, -2689,  4696,  9048,  7655,  2078, -3274, -4752, -2278,   928,  1379, 
	-1535, -4960, -5092,  -634,  5784,  9469,  7402,   738, -5990, -8354, -5393,  -105,  3200,  2476,  -560, -2188, 
	 -136,  4245,  7014,  5011, -1256, -7689, -9700, -5808,  1176,  6374,  6633,  2817, -1236, -2105,   338,  2999, 
	 2457, -1829, -6777, -8110, -3976,  3295,  8800,  8828,  3694, -2619, -5698, -4145,  -388,  1666,   127, -3246, 
	-4660, -1735,  4149,  8700,  8115,  2261, -5036, -8869, -7016, -1495,  3245,  4006,  1284, -1473, -1094,  2419, 
	 5791,  5317,   216, -6372, -9682, -7090,  -267,  6077,  7837,  4595,  -339, -2868, -1527,  1488,  2460,  -382, 
	-5111, -7573, -4928,  1756,  8057,  9557,  5285, -1552, -6145, -5837, -2000,  1442,  1495, -1362, -3730, -2433, 
	 2484,  7487,  8336,  3650, -3745, -8857, -8357, -3083,  2786,  5149,  3181,  -315, -1588,   681,  4202,  5108, 
	 1455, -4807, -9138, -8004, -1802,  5305,  8579,  6305,   934, -3130, -3186,  -291,  1951,   739, -3304, -6546, 
	-5446,   233,  6895,  9777,  6697,  -190, -6070, -7220, -3766,   730,  2455,   542, -2370, -2651,   945,  5934, 
	 8031,  4763, -2251, -8329, -9300, -4711,  1881,  5817,  4972,  1194, -1574,  -823,  2376,  4386,  2333, -3143, 
	-8115, -8450, -3270,  4148,  8803,  7795,  2463, -2879, -4510, -2189,   967,  1432, -1517, -5104, -5462, -1117, 
	 5428,  9466,  7790,  1327, -5499, -8176, -5534,  -402,  2932,  2307,  -689, -2353,  -323,  4178,  7213,  5480, 
	 -705, -7346, -9755, -6227,   627,  5969,  6510,  2922, -1059, -1962,   464,  3199,  2758, -1542, -6703, -8381, 
	-4521,  2728,  8501,  8932,  4102, -2153, -5390, -4050,  -413,  1631,    96, -3367, -4956, -2160,  3798,  8651, 
	 8455,  2846, -4498, -8635, -7148, -1848,  2894,  3789,  1181, -1559, -1202,  2372,  5943,  5718,   732, -6003, 
	-9683, -7483,  -847,  5606,  7669,  4718,   -86, -2647, -1378,  1638,  2677,  -149, -5026, -7786, -5424,  1190, 
	 7712,  9615,  5694, -1029, -5769, -5720, -2072,  1319,  1399, -1478, -3961, -2782,  2159,  7403,  8619,  4211, 
	-3177, -8566, -8460, -3466,  2360,  4870,  3081,  -331, -1608,   674,  4323,  5437,  1918, -4432, -9088, -8351, 
	-2388,  4781,  8356,  6426,  1247, -2826, -2996,  -171,  2086,   900, -3230, -6707, -5877,  -308,  6518,  9782, 
	 7087,   370, -5626, -7060, -3867,   526,  2282,   410, -2546, -2918,   668,  5833,  8255,  5280, -1673, -7988, 
	-9359, -5107,  1390,  5470,  4856,  1233, -1507,  -770,  2485,  4646,  2728, -2787, -8027, -8745, -3841,  3586, 
	 8523,  7894,  2819, -2495, -4261, -2081,  1026,  1509, -1475, -5229, -5821, -1615,  5038,  9420,  8144,  1905, 
	-4993, -7966, -5641,  -674,  2676,  2139,  -823, -2538,  -535,  4080,  7384,  5938,  -143, -6964, -9764, -6614, 
	   88,  5551,  6360,  2997,  -907, -1838,   580,  3399,  3073, -1223, -6589, -8618, -5055,  2146,  8167,  8994, 
	 4479, -1697, -5074, -3935,  -415,  1620,    87, -3472, -5248, -2595,  3415,  8561,  8760,  3419,     0,     0, 
	
},


{

	    0,  7076,  8561,  4034, -1648, -3310,  -510,  2390,  1042, -4095, -7957, -5934,  1294,  8042,  8867,  3643, 
	-2518, -4360, -1482,  1677,   747, -3832, -7112, -4705,  2495,  8760,  8845,  2942, -3591, -5443, -2316,  1234, 
	  780, -3278, -6097, -3478,  3516,  9177,  8491,  1976, -4785, -6469, -2932,  1105,  1132, -2488, -4999, -2351, 
	 4286,  9264,  7825,   813, -6004, -7349, -3271,  1302,  1767, -1541, -3916, -1408,  4755,  9018,  6897,  -467, 
	-7158, -8000, -3294,  1817,  2628,  -524, -2938,  -717,  4895,  8466,  5775, -1768, -8157, -8368, -2985,  2611, 
	 3637,   469, -2149,  -327,  4707,  7654,  4541, -2998, -8923, -8410, -2357,  3623,  4705,  1347, -1618,  -262, 
	 4218,  6655,  3290, -4068, -9399, -8120, -1455,  4776,  5739,  2027, -1391,  -524,  3478,  5551,  2115, -4902, 
	-9549, -7513,  -334,  5980,  6646,  2441, -1490, -1079,  2558,  4438,  1104, -5443, -9365, -6627,   921,  7141, 
	 7345,  2547, -1911, -1875,  1546,  3407,   330, -5661, -8865, -5530,  2221,  8166,  7771,  2322, -2622, -2841, 
	  533,  2546,  -150, -5549, -8092, -4301,  3472,  8976,  7881,  1775, -3570, -3889,  -385,  1927,  -310, -5123, 
	-7112, -3033,  4584,  9508,  7658,   940, -4678, -4926, -1127,  1604,  -141, -4434, -6008, -1817,  5476,  9721, 
	 7111,  -127, -5859, -5860, -1616,  1603,   334, -3544, -4869,  -745,  6088,  9599,  6276, -1351, -7019, -6603, 
	-1807,  1928,  1064, -2541, -3790,   106,  6380,  9153,  5211, -2644, -8066, -7088, -1669,  2553,  1984, -1513, 
	-2859,   675,  6340,  8422,  3993, -3909, -8916, -7266, -1206,  3429,  3008,  -555, -2156,   926,  5981,  7466, 
	 2713, -5055, -9501, -7111,  -446,  4485,  4045,   245, -1737,   848,  5343,  6364,  1464, -5998, -9773, -6631, 
	  564,  5637,  4999,   810, -1638,   457,  4487,  5204,   337, -6675, -9713, -5849,  1749,  6791,  5785,  1085, 
	-1865,  -205,  3494,  4082,  -584, -7040, -9326, -4823,  3024,  7854,  6328,  1039, -2400, -1075,  2453,  3089, 
	-1237, -7070, -8639, -3626,  4294,  8740,  6574,   664, -3199, -2072,  1460,  2305, -1579, -6778, -7713, -2342, 
	 5468,  9375,  6492,   -18, -4199, -3104,   605,  1792, -1589, -6193, -6617, -1067,  6458,  9708,  6080,  -964, 
	-5316, -4078,   -33,  1592, -1281, -5373, -5443,   107,  7195,  9710,  5359, -2101, -6460, -4905,  -396,  1720, 
	 -690, -4394, -4285,  1095,  7627,  9380,  4379, -3351, -7534, -5503,  -441,  2163,   129, -3344, -3231,  1827, 
	 7728,  8743,  3207, -4620, -8451, -5819,  -157,  2884,  1095, -2319, -2369,  2254,  7500,  7849,  1928, -5815, 
	-9132, -5810,   442,  3823,  2120, -1411, -1766,  2354,  6970,  6768,   634, -6845, -9524, -5470,  1315,  4900, 
	 3110,  -700, -1469,  2128,  6188,  5586,  -580, -7635, -9589, -4815,  2401,  6025,  3973,  -252, -1497,  1607, 
	 5227,  4394, -1626, -8133, -9318, -3886,  3619,  7106,  4628,  -114, -1845,   843,  4174,  3288, -2430, -8303, 
	-8735, -2748,  4878,  8049,  5011,  -304, -2485,   -90,  3120,  2354, -2942, -8140, -7879, -1483,  6084,  8776, 
	 5079,  -816, -3358, -1104,  2160,  1663, -3127, -7664, -6817,  -180,  7148,  9223,  4815, -1611, -4389, -2107, 
	 1380,  1268, -2982, -6923, -5632,  1066,  7989,  9351,  4230, -2638, -5494, -3005,   849,  1197, -2533, -5985, 
	-4414,  2165,  8546,  9144,  3360, -3815, -6574, -3714,   617,  1451, -1826, -4929, -3260,  3038,  8782,  8615, 
	 2263, -5059, -7542, -4164,   711,  2005,  -932, -3851, -2258,  3627,  8684,  7801,  1017, -6271, -8310, -4309, 
	 1129,  2809,    69, -2846, -1484,  3896,  8267,  6765,  -289, -7360, -8812, -4125,  1844,  3792,  1082, -1998, 
	 -995,  3833,  7569,  5584, -1557, -8247, -9001, -3616,  2804,  4869,  2012, -1384,  -826,  3457,  6655,  4348, 
	-2702, -8860, -8858, -2808,  3936,  5947,  2774, -1059,  -986,  2808,  5603,  3153, -3636, -9162, -8388, -1761, 
	 5155,  6932,  3293, -1054, -1453,  1951,  4505,  2089, -4299, -9128, -7622,  -544,  6366,  7739,  3517, -1379, 
	-2184,   968,  3455,  1236, -4649, -8767, -6618,   756,  7477,  8294,  3414, -2006, -3114,   -52,  2544,   657, 
	-4666, -8117, -5446,  2042,  8401,  8547,  2983, -2894, -4160, -1011,  1848,   391, -4362, -7231, -4199,  3223, 
	 9070,  8470,  2247, -3974, -5230, -1823,  1431,   454, -3771, -6187, -2969,  4214,  9431,  8062,  1253, -5163, 
	-6229, -2411,  1329,   833, -2956, -5072, -1851,  4946,  9461,  7348,    72, -6365, -7071, -2713,  1555,  1489, 
	-1994, -3983,  -924,  5371,  9161,  6380, -1213, -7490, -7678, -2695,  2094,  2362,  -970, -3011,  -258,  5465, 
	 8558,  5227, -2506, -8449, -7995, -2347,  2906,  3373,    16, -2238,   102,  5234,  7704,  3975, -3718, -9168, 
	-7984, -1684,  3927,  4431,   876, -1729,   134,  4705,  6672,  2718, -4758, -9589, -7641,  -754,  5077,  5443, 
	 1529, -1529,  -155,  3934,  5547,  1549, -5552, -9682, -6984,   384,  6267,  6317,  1911, -1656,  -736,  2993, 
	 4425,   554, -6050, -9440, -6060,  1646,  7400,  6975,  1978, -2102, -1549,  1971,  3397,  -195, -6220, -8889, 
	-4930,  2940,  8388,  7353,  1717, -2832, -2521,   960,  2549,  -644, -6060, -8070, -3681,  4173,  9151,  7411, 
	 1136, -3791, -3564,    54,  1951,  -769, -5593, -7054, -2404,  5256,  9629,  7136,   272, -4897, -4582,  -663, 
	 1653,  -568, -4869, -5926, -1193,  6109,  9784,  6541,  -815, -6066, -5486, -1123,  1680,   -67, -3953, -4773, 
	 -138,  6676,  9604,  5664, -2045, -7202, -6191, -1280,  2030,   683, -2935, -3695,   688,  6919,  9105,  4567, 
	-3333, -8213, -6631, -1106,  2676,  1613, -1904, -2776,  1226,  6829,  8327,  3329, -4581, -9018, -6759,  -611, 
	 3564,  2637,  -955, -2092,  1443,  6425,  7333,  2039, -5698, -9552, -6557,   179,  4623,  3660,  -173, -1696, 
	 1330,  5747,  6203,   793, -6604, -9767, -6028,  1208,  5766,  4591,   365, -1623,   908,  4861,     0,     0, 
	
},


{

	    0,  7360,  7809,  2173, -2373, -1048,  2997,  2913, -3034, -8841, -7652,    46,  6729,  6374,  1107, -1848, 
	  893,  4852,  3421, -3663, -9418, -7564,   123,  5810,  4607,  -124, -1369,  2723,  6511,  3853, -4050, -9520, 
	-7086,   257,  4670,  2601, -1461,  -961,  4351,  7879,  4162, -4205, -9145, -6220,   469,  3384,   459, -2836, 
	 -643,  5700,  8877,  4302, -4148, -8321, -4995,   772,  2030, -1707, -4176,  -412,  6712,  9444,  4238, -3913, 
	-7102, -3464,  1166,   687, -3782, -5402,  -262,  7349,  9542,  3943, -3537, -5560, -1699,  1640,  -576, -5657, 
	-6431,  -173,  7596,  9160,  3404, -3070, -3782,   219,  2173, -1700, -7239, -7197,  -123,  7460,  8310,  2624, 
	-2559, -1870,  2187,  2733, -2634, -8442, -7639,   -80,  6969,  7033,  1623, -2043,    77,  4103,  3278, -3347, 
	-9211, -7713,   -14,  6170,  5393,   437, -1564,  1954,  5862,  3763, -3828, -9512, -7395,   103,  5125,  3472, 
	 -881, -1148,  3665,  7367,  4140, -4072, -9333, -6683,   297,  3905,  1373, -2270,  -813,  5128,  8531,  4361, 
	-4101, -8693, -5594,   580,  2587,  -796, -3650,  -567,  6278,  9285,  4387, -3938, -7635, -4174,   958,  1249, 
	-2921, -4947,  -400,  7067,  9582,  4186, -3627, -6221, -2485,  1424,   -38, -4891, -6081,  -301,  7473,  9399, 
	 3741, -3207, -4537,  -609,  1959, -1207, -6603, -6974,  -246,  7494,  8738,  3048, -2726, -2676,  1360,  2534, 
	-2206, -7971, -7561,  -207,  7149,  7630,  2121, -2227,  -741,  3320,  3111, -3002, -8925, -7794,  -149,  6479, 
	 6130,   989, -1753,  1165,  5164,  3643, -3569, -9419, -7639,   -47,  5538,  4313,  -299, -1331,  2945,  6792, 
	 4083, -3904, -9438, -7086,   126,  4395,  2274, -1686,  -984,  4509,  8111,  4382, -4016, -8987, -6142,   388, 
	 3125,   120, -3097,  -721,  5787,  9045,  4497, -3932, -8100, -4846,   747,  1804, -2037, -4455,  -539,  6723, 
	 9538,  4392, -3685, -6829, -3249,  1200,   507, -4081, -5677,  -430,  7285,  9555,  4044, -3318, -5255, -1429, 
	 1733,  -700, -5911, -6690,  -368,  7462,  9089,  3443, -2872, -3464,   523,  2318, -1758, -7428, -7419,  -329, 
	 7268,  8160,  2596, -2396, -1557,  2509,  2920, -2626, -8558, -7808,  -283,  6732,  6813,  1529, -1929,   364, 
	 4422,  3494, -3275, -9246, -7817,  -195,  5906,  5116,   281, -1507,  2196,  6158,  3993, -3699, -9461, -7424, 
	  -44,  4851,  3156, -1090, -1150,  3849,  7621,  4366, -3897, -9205, -6634,   196,  3639,  1036, -2518,  -873, 
	 5243,  8727,  4568, -3894, -8495, -5472,   534,  2348, -1132, -3924,  -677,  6318,  9409,  4558, -3716, -7380, 
	-3983,   971,  1051, -3235, -5227,  -555,  7031,  9626,  4309, -3403, -5926, -2235,  1496,  -182, -5164, -6349, 
	 -488,  7366,  9360,  3804, -3000, -4222,  -317,  2086, -1288, -6818, -7211,  -450,  7323,  8618,  3046, -2549, 
	-2359,  1678,  2708, -2222, -8114, -7751,  -412,  6929,  7436,  2051, -2097,  -443,  3643,  3319, -2953, -8988, 
	-7923,  -341,  6224,  5873,   855, -1673,  1425,  5472,  3871, -3459, -9403, -7697,  -209,  5267,  4010,  -492, 
	-1311,  3152,  7065,  4314, -3745, -9341, -7066,     7,  4126,  1943, -1922, -1021,  4651,  8332,  4599, -3821, 
	-8816, -6048,   322,  2875,  -219, -3365,  -813,  5855,  9199,  4684, -3713, -7864, -4677,   739,  1590, -2362, 
	-4736,  -680,  6715,  9614,  4535, -3460, -6549, -3020,  1252,   342, -4372, -5953,  -606,  7204,  9548,  4130, 
	-3104, -4944, -1151,  1842,  -805, -6150, -6940,  -569,  7315,  9000,  3465, -2686, -3146,   835,  2477, -1797, 
	-7601, -7628,  -537,  7065,  7993,  2551, -2248, -1249,  2833,  3118, -2599, -8654, -7962,  -479,  6489,  6578, 
	 1417, -1833,   639,  4739,  3718, -3188, -9260, -7903,  -368,  5639,  4828,   109, -1464,  2424,  6448,  4226, 
	-3558, -9395, -7435,  -177,  4579,  2833, -1313, -1166,  4016,  7864,  4591, -3715, -9060, -6569,   111,  3381, 
	  698, -2779,  -948,  5339,  8907,  4769, -3682, -8283, -5331,   506,  2120, -1464, -4205,  -804,  6339,  9516, 
	 4719, -3492, -7115, -3773,  1002,   867, -3541, -5510,  -721,  6978,  9652,  4418, -3183, -5627, -1973,  1586, 
	 -308, -5426, -6613,  -682,  7243,  9302,  3851, -2802, -3906,   -13,  2229, -1352, -7019, -7439,  -656,  7141, 
	 8480,  3026, -2386, -2048,  2001,  2894, -2221, -8242, -7930,  -615,  6700,  7226,  1963, -1979,  -154,  3966, 
	 3536, -2888, -9036, -8038,  -523,  5965,  5604,   703, -1613,  1673,  5775,  4103, -3338, -9365, -7739,  -359, 
	 4996,  3698,  -697, -1308,  3343,  7328,  4545, -3576, -9225, -7029,   -96,  3862,  1608, -2172, -1076,  4775, 
	 8538,  4812, -3617, -8629, -5933,   272,  2635,  -556, -3639,  -923,  5905,  9335,  4862, -3494, -7620, -4494, 
	  749,  1390, -2680, -5019,  -833,  6690,  9671,  4665, -3240, -6261, -2774,  1322,   194, -4652, -6227,  -793, 
	 7107,  9522,  4201, -2896, -4632,  -861,  1967,  -891, -6375, -7187,  -773,  7155,  8892,  3470, -2508, -2829, 
	 1153,  2650, -1821, -7757, -7829,  -743,  6853,  7810,  2488, -2116,  -950,  3159,  3326, -2557, -8732, -8102, 
	 -673,  6241,  6330,  1288, -1750,   904,  5053,  3947, -3086, -9254, -7971,  -533,  5373,  4531,   -80, -1442, 
	 2637,  6729,  4460, -3405, -9309, -7428,  -300,  4312,  2505, -1550, -1201,  4165,  8095,  4814, -3522, -8898, 
	-6484,    41,  3132,   359, -3046, -1038,  5418,  9073,  4962, -3466, -8059, -5172,   494,  1904, -1792, -4488, 
	 -941,  6342,  9605,  4869, -3270, -6842, -3551,  1051,   700, -3838, -5790,  -897,  6908,  9659,  4512, -2970, 
	-5323, -1696,  1692,  -418, -5674, -6871,  -881,  7106,  9225,  3881, -2614, -3590,   296,  2386, -1400, -7201, 
	-7660,  -865,  6948,  8325,  2988, -2238, -1740,  2327,  3092, -2202, -8349, -8095,  -814,  6465,  7001,  1857, 
	-1879,   124,  4287,  3760, -2806, -9063, -8134,  -700,  5705,  5324,   536, -1567,  1906,  6071,     0,     0, 
	
},


{

	    0,  6964,  9224,  5609,  -788, -5228, -5067, -1590,  1476,  1359, -1355, -3395, -1888,  2821,  7136,  7092, 
	 1800, -5486, -9667, -7720, -1047,  5610,  7839,  4837,  -295, -3357, -2520,   391,  1835,  -102, -3851, -5657, 
	-2932,  3188,  8400,  8534,  2976, -4642, -9117, -7611, -1708,  4036,  5755,  3182,  -548, -1865,    90,  2834, 
	 2917,  -782, -5747, -7721, -4308,  2769,  8697,  9213,  3917, -3402, -7708, -6544, -1680,  2649,  3343,   844, 
	-1594, -1042,  2342,  5340,  4495,  -654, -6779, -9195, -5622,  1815,  8056,  8930,  4265, -2163, -5745, -4615, 
	 -819,  1794,  1028, -1826, -3292, -1006,  3902,  7483,  6208,   112, -6871, -9786, -6480,   691,  6692,  7676, 
	 3785, -1311, -3628, -2105,   824,  1678,  -802, -4402, -5333, -1685,  4588,  8902,  7646,  1203, -6139, -9373, 
	-6570,  -201,  4957,  5635,  2424, -1122, -1774,   591,  3024,  2322, -1880, -6472, -7321, -2829,  4410,  9372, 
	 8436,  2225, -4861, -8036, -5734,  -525,  3262,  3143,   319, -1720,  -512,  3045,  5412,  3563, -2115, -7730, 
	-8839, -4073,  3564,  8859,  8327,  2797, -3421, -6028, -4009,   -69,  1987,   620, -2224, -3026,   -33,  4880, 
	 7566,  5083, -1604, -8026, -9561, -5019,  2386,  7519,  7244,  2635, -2225, -3732, -1615,  1185,  1398, -1521, 
	-4800, -4790,  -334,  5855,  9095,  6482,  -616, -7416, -9301, -5315,  1273,  5667,  5309,  1616, -1596, -1565, 
	 1084,  3074,  1590, -2958, -6984, -6644, -1223,  5912,  9722,  7368,   470, -6127, -8074, -4747,   600,  3710, 
	 2813,  -188, -1724,    92,  3661,  5274,  2463, -3536, -8421, -8168, -2375,  5188,  9346,  7442,  1262, -4521, 
	-6080, -3282,   629,  2050,   160, -2528, -2602,   993,  5711,  7375,  3752, -3284, -8906, -9000, -3392,  3975, 
	 8065,  6567,  1432, -3007, -3667, -1078,  1453,  1008, -2221, -5026, -4041,  1072,  6938,  8967,  5080, -2418, 
	-8426, -8904, -3896,  2665,  6148,  4798,   793, -1952, -1259,  1540,  2974,   744, -3970, -7252, -5711,   450, 
	 7220,  9731,  6045, -1285, -7156, -7827, -3619,  1651,  3981,  2376,  -652, -1605,   744,  4160,  4921,  1232, 
	-4865, -8822, -7201,  -586,  6626,  9503,  6309,  -282, -5422, -5905, -2464,  1247,  1986,  -325, -2717, -2029, 
	 2035,  6358,  6909,  2262, -4868, -9478, -8128, -1657,  5405,  8316,  5674,   223, -3632, -3450,  -525,  1613, 
	  522, -2874, -5057, -3108,  2479,  7795,  8520,  3490, -4134, -9140, -8201, -2365,  3925,  6387,  4131,    -9, 
	-2178,  -871,  1932,  2721,  -185, -4874, -7261, -4549,  2133,  8284,  9400,  4516, -2975, -7919, -7306, -2402, 
	 2592,  4075,  1859, -1047, -1366,  1413,  4513,  4359,   -89, -6051, -8918, -5971,  1228,  7829,  9327,  4972, 
	-1782, -6102, -5519, -1598,  1761,  1801,  -805, -2770, -1330,  3049,  6791,  6178,   663, -6298, -9722, -6970, 
	  124,  6626,  8269,  4606,  -943, -4080, -3097,    17,  1655,   -37, -3442, -4888, -2017,  3837,  8389,  7766, 
	 1768, -5707, -9527, -7221,  -782,  5011,  6384,  3340,  -754, -2271,  -425,  2233,  2318, -1160, -5629, -7002, 
	-3201,  3764,  9064,  8739,  2837, -4544, -8388, -6542, -1138,  3390,  3994,  1290, -1351, -1017,  2066,  4697, 
	 3602, -1450, -7046, -8695, -4519,  3006,  8755,  8827,  3483, -3185, -6539, -4944,  -720,  2152,  1512, -1256, 
	-2683,  -524,  3992,  6984,  5204,  -987, -7519, -9624, -5573,  1885,  7597,  7931,  3405, -2027, -4344, -2631, 
	  516,  1575,  -645, -3896, -4513,  -809,  5091,  8694,  6727,   -26, -7081, -9582, -5998,   796,  5886,  6148, 
	 2462, -1415, -2229,    49,  2425,  1775, -2141, -6201, -6478, -1706,  5284,  9531,  7772,  1068, -5936, -8556, 
	-5565,   119,  4020,  3753,   700, -1549,  -574,  2672,  4696,  2673, -2801, -7808, -8161, -2897,  4682,  9372, 
	 8023,  1897, -4437, -6724, -4211,   132,  2407,  1138, -1645, -2448,   357,  4824,  6925,  4017, -2630, -8490, 
	-9187, -3984,  3565,  8286,  7320,  2121, -2990, -4422, -2081,   949,  1377, -1268, -4208, -3938,   473,  6194, 
	 8694,  5439, -1828, -8204, -9299, -4584,  2313,  6525,  5696,  1536, -1966, -2063,   526,  2490,  1110, -3092, 
	-6562, -5700,  -123,  6636,  9667,  6533,  -728, -7103, -8419, -4415,  1325,  4465,  3369,   122, -1631,   -56, 
	 3197,  4502,  1601, -4091, -8307, -7331, -1159,  6197,  9658,  6948,   272, -5501, -6660, -3354,   925,  2522, 
	  701, -1952, -2069,  1278,  5507,  6606,  2657, -4206, -9169, -8430, -2259,  5104,  8674,  6466,   802, -3796, 
	-4317, -1474,  1292,  1068, -1880, -4361, -3181,  1785,  7101,  8383,  3945, -3575, -9037, -8696, -3031,  3715, 
	 6911,  5053,   602, -2388, -1786,   976,  2419,   347, -3967, -6686, -4695,  1498,  7770,  9463,  5066, -2487, 
	-8008, -7988, -3142,  2435,  4714,  2867,  -417, -1591,   508,  3613,  4112,   423, -5268, -8519, -6228,   633, 
	 7496,  9606,  5642, -1333, -6343, -6358, -2412,  1626,  2498,   229, -2154, -1560,  2202,  6008,  6032,  1169, 
	-5656, -9531, -7373,  -465,  6450,  8751,  5403,  -501, -4424, -4044,  -843,  1529,   666, -2445, -4333, -2263, 
	 3075,  7772,  7768,  2297, -5202, -9554, -7792, -1393,  4954,  7037,  4250,  -302, -2668, -1418,  1373,  2208, 
	 -485, -4730, -6566, -3489,  3094,  8642,  8927,  3424, -4146, -8619, -7285, -1796,  3411,  4766,  2275,  -890, 
	-1432,  1092,  3894,  3534,  -817, -6287, -8427, -4890,  2413,  8533,  9218,  4155, -2858, -6935, -5833, -1426, 
	 2211,  2343,  -249, -2236,  -933,  3089,  6299,  5218,  -393, -6928, -9560, -6059,  1340,  7555,  8520,  4176, 
	-1740, -4857, -3621,  -222,  1650,   189, -2933, -4123, -1215,  4295,  8178,  6866,   553, -6651, -9735, -6627, 
	  265,  5989,  6906,  3324, -1139, -2803,  -981,  1691,  1860, -1350, -5346, -6194, -2126,  4608,  9219,  8075, 
	 1664, -5649, -8919, -6340,  -424,  4221,  4629,  1625, -1276, -1163,  1665,  4019,  2784, -2075,     0,     0, 
	
},


{

	    0,  7272,  8751,  3924, -2273, -4438, -1838,  1367,   850, -3146, -5957, -3407,  3518,  9102,  8199,  1233, 
	-6055, -7923, -3841,  1466,  2971,   292, -2328,  -828,  4080,  7356,  4720, -2694, -8945, -8709, -2292,  4706, 
	 6710,  3255, -1099, -1729,  1320,  3621,  1294, -4544, -8470, -6035,  1578,  8307,  8725,  3023, -3404, -5248, 
	-2219,  1225,   852, -2821, -5099, -2177,  4504,  9169,  7179,  -327, -7277, -8236, -3315,  2318,  3708,   840, 
	-1840,  -436,  4050,  6589,  3353, -3987, -9379, -7998,  -879,  5994,  7286,  3108, -1593, -2266,   737,  2874, 
	  521, -4872, -7914, -4666,  3076,  9079,  8375,  1873, -4621, -5981, -2408,  1324,  1085, -2335, -4211, -1080, 
	 5212,  8917,  5940, -1909, -8318, -8250, -2509,  3339,  4469,  1280, -1555,  -298,  3781,  5689,  2033, -5046, 
	-9482, -7003,   649,  7193,  7627,  2685, -2310, -2920,   159,  2261,   -10, -4916, -7134, -3243,  4419,  9548, 
	 7706,   526, -5853, -6565, -2360,  1671,  1513, -1754, -3363,  -179,  5623,  8375,  4549, -3427, -9111, -7950, 
	-1447,  4467,  5179,  1551, -1505,  -403,  3326,  4731,   831, -5834, -9260, -5771,  2216,  8229,  7686,  1983, 
	-3213, -3628,  -340,  1836,  -286, -4703, -6198, -1845,  5543,  9689,  6744,  -956, -7017, -6934, -2045,  2249, 
	 2084, -1147, -2629,   486,  5737,  7590,  3083, -4808, -9610, -7329,  -177,  5630,  5766,  1603, -1700,  -723, 
	 2746,  3791,  -189, -6320, -8737, -4372,  3742,  9035,  7438,  1023, -4241, -4313,  -695,  1635,  -307, -4279, 
	-5178,  -548,  6398,  9498,  5535, -2496, -8042, -7040, -1457,  3024,  2734,  -592, -2065,   892,  5578,  6625, 
	 1620, -5985, -9785, -6411,  1242,  6752,  6164,  1403, -2133, -1208,  2113,  2940,  -980, -6500, -7950, -2874, 
	 5148,  9560,  6875,  -157, -5328, -4901,  -851,  1677,   -96, -3703, -4152,   581,  6954,  8994,  4138, -4014, 
	-8854, -6850,  -606,  3944,  3391,  -153, -1716,  1036,  5185,  5550,   241, -6900, -9627, -5234,  2739,  7755, 
	 6318,   935, -2774, -1797,  1500,  2241, -1514, -6393, -6963, -1361,  6363,  9768,  6010, -1500, -6396, -5327, 
	 -768,  1961,   301, -3044, -3189,  1489,  7198,  8213,  2625, -5430, -9401, -6350,   471,  4946,  3981,   110, 
	-1603,   935,  4614,  4442,  -987, -7517, -9147, -3855,  4235,  8570,  6190,   206, -3581, -2426,   977,  1744, 
	-1777, -6031, -5841,    88,  7328,  9644,  4877, -2942, -7372, -5532,  -427,  2466,   831, -2376, -2361,  2140, 
	 7140,  7209,  1076, -6673, -9640, -5548,  1727,  5956,  4435,   151, -1738,   624,  3932,  3377, -2003, -7819, 
	-8377, -2339,  5650,  9134,  5760,  -758, -4489, -3016,   608,  1480, -1780, -5468, -4662,  1400,  8000,  9192, 
	 3527, -4401, -8183, -5469,   173,  3151,  1427, -1771, -1721,  2518,  6809,  6049,  -430, -7679, -9552, -4469, 
	 3098,  6897,  4690,   -59, -2100,   155,  3211,  2427, -2764, -7809, -7364,  -770,  6909,  9403,  5030, -1916, 
	-5433, -3496,   443,  1462, -1557, -4763, -3503,  2513,  8355,  8439,  2026, -5801, -8762, -5116,  1015,  3962, 
	 2016, -1295, -1307,  2625,  6253,  4808, -1815, -8398, -9132, -3164,  4508,  7696,  4699,  -523, -2662,  -409, 
	 2525,  1649, -3251, -7508, -6175,   777,  7944,  9350,  4019, -3202, -6332, -3806,   515,  1683, -1148, -3992, 
	-2437,  3377,  8390,  7428,   448, -7065, -9060, -4466,  2060,  4832,  2525, -1004, -1140,  2484,  5531,  3564, 
	-3011, -8799, -8401, -1688,  5880,  8286,  4428, -1235, -3368,  -995,  1944,  1089, -3456, -6963, -4882,  2221, 
	 8701,  8967,  2769, -4552, -7116, -3886,   840,  2116,  -619, -3229, -1529,  3964,  8121,  6221, -1125, -8118, 
	-9043, -3535,  3254,  5686,  2887,  -939, -1218,  2139,  4714,  2393, -3968, -8878, -7402,  -121,  7135,  8612, 
	 3867, -2159, -4159, -1531,  1527,   773, -3398, -6226, -3565,  3491,  9147,  8267,  1337, -5884, -7714, -3705, 
	 1412,  2716,   -36, -2546,  -829,  4262,  7587,  4887, -2612, -8909, -8702, -2353,  4528,  6450,  3044, -1117, 
	-1521,  1643,  3877,  1363, -4649, -8641, -6186,  1464,  8200,  8636,  3023, -3246, -4964, -1946,  1320,   709, 
	-3113, -5366, -2297,  4530,  9265,  7285,  -209, -7120, -8067, -3240,  2207,  3424,   526, -2005,  -368,  4284, 
	 6839,  3506, -3942, -9393, -8038,  -978,  5808,  7053,  2955, -1546, -2009,  1065,  3093,   529, -5034, -8121, 
	-4822,  2982,  9014,  8338,  1923, -4436, -5703, -2182,  1351,   882, -2652, -4461, -1156,  5295,  9060,  6072, 
	-1789, -8186, -8132, -2492,  3180,  4172,   997, -1656,  -165,  4058,  5943,  2155, -5053, -9547, -7086,   530, 
	 7014,  7433,  2593, -2203, -2632,   477,  2430,   -69, -5131, -7366, -3390,  4359,  9531,  7721,   616, -5653, 
	-6309, -2189,  1630,  1260, -2078, -3582,  -196,  5763,  8557,  4693, -3323, -9015, -7884, -1486,  4273,  4886, 
	 1313, -1538,  -209,  3631,  4973,   911, -5892, -9375, -5885,  2090,  8072,  7541,  1953, -3053, -3323,   -48, 
	 1944,  -408, -4963, -6439, -1968,  5527,  9722,  6804,  -838, -6819, -6716, -1936,  2144,  1794, -1467, -2800, 
	  532,  5931,  7800,  3224, -4731, -9560, -7319,  -261,  5417,  5492,  1420, -1666,  -475,  3065,  4005,  -164, 
	-6435, -8892, -4504,  3625,  8913,  7346,  1051, -4041, -4007,  -446,  1677,  -493, -4571, -5412,  -635,  6434, 
	 9581,  5631, -2365, -7861, -6867, -1411,  2864,  2423,  -887, -2180,  1004,  5819,  6848,  1744, -5948, -9785, 
	-6448,  1125,  6536,  5923,  1281, -2033,  -918,  2429,  3112, -1015, -6671, -8138, -3009,  5054,  9481,  6838, 
	  -80, -5103, -4612,  -654,  1650,  -337, -4014, -4360,   545,  7045,  9121,  4257, -3884, -8705, -6732,  -624, 
	 3741,  3075,  -408, -1764,  1211,  5461,  5771,   331, -6910, -9679, -5311,  2603,  7552,  6122,   878, -2617, 
	-1485,  1797,  2359, -1611, -6613, -7166, -1484,  6305,  9738,  6025, -1386, -6164, -5068,  -635,     0,     0, 
	
},


{

	    0,  7557,  7999,  2063, -2998, -2174,  1669,  1890, -3226, -7892, -5652,  2573,  8953,  7434,   438, -4257, 
	-2642,  1288,  1062, -3874, -7195, -3441,  4907,  9685,  6193, -1528, -5493, -2915,  1158,   589, -4026, -6049, 
	-1155,  6789,  9668,  4352, -3655, -6517, -2845,  1358,   477, -3771, -4634,   983,  8062,  8895,  2055, -5733, 
	-7149, -2340,  1903,   668, -3243, -3149,  2781,  8638,  7443,  -493, -7537, -7240, -1358,  2743,  1048, -2607, 
	-1784,  4099,  8508,  5459, -3055, -8862, -6700,    67,  3768,  1471, -2027,  -684,  4867,  7742,  3144, -5393, 
	-9548, -5515,  1833,  4820,  1772, -1645,    50,  5089,  6476,   730, -7290, -9496, -3745,  3777,  5719,  1806, 
	-1563,   393,  4837,  4892, -1550, -8572, -8693, -1518,  5699,  6287,  1460, -1820,   381,  4241,  3196, -3494, 
	-9144, -7204,   969,  7383,  6373,   680, -2385,   112,  3463,  1587, -4941, -8985, -5165,  3488,  8624,  5880, 
	 -521, -3169,  -275,  2679,   234, -5808, -8151, -2775,  5799,  9256,  4774, -2061, -4036,  -622,  2044,  -746, 
	-6081, -6771,  -265,  7679,  9176,  3101, -3798, -4812,  -773,  1677, -1304, -5820, -5033,  2127,  8953,  8355, 
	  979, -5542, -5323,  -606,  1639, -1458, -5147, -3140,  4183,  9509,  6847, -1413, -7091, -5418,   -47,  1927, 
	-1287, -4225, -1310,  5735,  9313,  4780, -3854, -8238, -4987,   908,  2472,  -920, -3234,   279,  6679,  8414, 
	 2346, -6108, -8815, -3985,  2202,  3153,  -518, -2346,  1486,  6986,  6936,  -227, -7948, -8712, -2439,  3711, 
	 3811,  -234, -1695,  2241,  6706,  5056, -2695, -9193, -7890,  -453,  5263,  4276,  -209, -1366,  2542,  5950, 
	 2991, -4834, -9723, -6386,  1812,  6662,  4393,  -528, -1377,  2454,  4882,   959, -6462, -9489, -4320,  4143, 
	 7709,  4044, -1220, -1687,  2097,  3687,  -841, -7459, -8534, -1873,  6309,  8234,  3168, -2252, -2188,  1624, 
	 2547, -2252, -7787, -6967,   726,  8087,  8117,  1777, -3517, -2735,  1197,  1617, -3182, -7477, -4968,  3236, 
	 9288,  7307,   -46, -4861, -3164,   964,  1002, -3615, -6636, -2752,  5426,  9782,  5831, -2150, -6102, -3317, 
	 1031,   747, -3594, -5422,  -546,  7103,  9513,  3796, -4343, -7047, -3067,  1449,   825, -3232, -4028,  1437, 
	 8135,  8508,  1372, -6396, -7522, -2341,  2203,  1154, -2678, -2647,  3027,  8466,  6872, -1220, -8090, -7401, 
	-1131,  3212,  1600, -2099, -1447,  4112,  8120,  4777, -3738, -9231, -6623,   499,  4342,  2004, -1648,  -558, 
	 4654,  7193,  2437, -5947, -9684, -5201,  2418,  5419,  2208, -1454,   -44,  4687,  5841,    87, -7646, -9384, 
	-3225,  4442,  6259,  2076, -1587,    95,  4309,  4258, -2053, -8690, -8341,  -858,  6359,  6690,  1520, -2055, 
	  -71,  3663,  2646, -3794, -9015, -6655,  1690,  7950,  6578,   515, -2801,  -426,  2921,  1192, -5008, -8627, 
	-4489,  4181,  9024,  5851,  -897, -3709,  -820,  2250,    43, -5643, -7616, -2057,  6378,  9434,  4508, -2601, 
	-4621, -1089,  1789,  -715, -5711, -6132,   408,  8074,  9105,  2625, -4436, -5361, -1092,  1632, -1059, -5306, 
	-4374,  2671,  9115,  8042,   348, -6196, -5754,  -726,  1811, -1042, -4561, -2548,  4534,  9420,  6328, -2123, 
	-7669, -5667,    55,  2290,  -762, -3653,  -858,  5854,  8988,  4118, -4554, -8665, -5010,  1225,  2975,  -369, 
	-2758,   532,  6559,  7898,  1623, -6710, -9032, -3772,  2695,  3723,   -22, -2028,  1515,  6650,  6296,  -920, 
	-8377, -8687, -2012,  4317,  4365,   132, -1581,  2049,  6205,  4378, -3276, -9398, -7617,   143,  5903,  4733, 
	  -29, -1470,  2164,  5359,  2361, -5232, -9676, -5898,  2502,  7249,  4683,  -563, -1685,  1949,  4283,   457, 
	-6630, -9199, -3677,  4841,  8163,  4119, -1474, -2149,  1541,  3163, -1152, -7385, -8040, -1152,  6928,  8490, 
	 3011, -2691, -2736,  1101,  2170, -2341, -7486, -6333,  1436,  8548,  8135,  1400, -4085, -3291,   785,  1437, 
	-3044, -6994, -4278,  3849,  9531,  7080,  -599, -5485, -3644,   724,  1041, -3275, -6043, -2092,  5867,  9777, 
	 5383, -2815, -6692, -3648,  1002,   995, -3109, -4802,     2,  7320,  9260,  3178, -5033, -7521, -3195,  1638, 
	 1244, -2675, -3463,  1805,  8107,  8040,   660, -7026, -7813, -2242,  2587,  1680, -2131, -2214,  3174,  8202, 
	 6249, -1938, -8576, -7464,  -808,  3741,  2155, -1641, -1202,  4027,  7660,  4078, -4376, -9512, -6444,  1008, 
	 4943,  2505, -1351,  -532,  4357,  6602,  1750, -6424, -9723, -4793,  3051,  6009,  2579, -1358,  -233,  4225, 
	 5201,  -504, -7908, -9171, -2638,  5121,  6754,  2259, -1709,  -277,  3753,  3655, -2474, -8708, -7904,  -162, 
	 6995,  7018,  1481, -2380,  -571,  3095,  2160, -3996, -8787, -6048,  2412,  8461,  6689,   252, -3285,  -978, 
	 2424,   885, -4977, -8192, -3790,  4839,  9340,  5722, -1355, -4284, -1340,  1894,   -50, -5387, -7031, -1350, 
	 6890,  9513,  4148, -3200, -5206, -1499,  1627,  -584, -5276, -5479,  1033,  8378,  8934,  2074, -5095, -5871, 
	-1327,  1686,  -734, -4753, -3739,  3139,  9175,  7639,  -327, -6833, -6118,  -749,  2074,  -570, -3977, -2014, 
	 4791,  9232,  5742, -2841, -8200, -5823,   255,  2726,  -217, -3117,  -492,  5873,  8580,  3423, -5224, -9015, 
	-4935,  1628,  3520,   167, -2346,   688,  6345,  7326,   903, -7251, -9155, -3464,  3251,  4300,   426, -1800, 
	 1445,  6241,  5636, -1577, -8722, -8558, -1503,  4954,  4890,   421, -1567,  1771,  5662,  3716, -3787, -9500, 
	-7254,   791,  6537,  5128,    57, -1670,  1723,  4759,  1781, -5537, -9529, -5341,  3210,  7794,  4887,  -699, 
	-2068,  1413,  3713,    33, -6700, -8822, -2991,  5521,  8544,  4097, -1818, -2662,   992,  2701, -1371, -7214, 
	-7483,  -425,  7493,  8652,  2756, -3200, -3303,   619,  1879, -2329, -7106, -5671,  2116,  8927,  8053,   938, 
	-4693, -3827,   444,  1355, -2815, -6461, -3592,  4398,  9677,  6757, -1215, -6110, -4069,   576,     0,     0, 
	
},


{

	    0,  7176,  9377,  5347, -1658, -6535, -6285, -2046,  2253,  3346,  1217, -1275, -1247,  1449,  4028,  3334, 
	-1097, -6193, -7646, -3529,  3779,  9132,  8497,  2136, -5496, -9101, -6508,  -112,  5213,  5995,  2637, -1373, 
	-2668,  -832,  1549,  1499, -1438, -4599, -4518,  -181,  5665,  8423,  5367, -1895, -8364, -9360, -4125,  3581, 
	 8350,  7207,  1659, -3805, -5401, -2870,   757,  2102,   401, -2004, -2027,  1125,  4951,  5691,  1710, -4696, 
	-8773, -7030,  -182,  7117,  9708,  5833, -1573, -7203, -7435, -2886,  2442,  4608,  2792,  -438, -1730,   -30, 
	 2549,  2791,  -479, -4988, -6727, -3391,  3314,  8636,  8383,  2311, -5469, -9518, -7152,  -383,  5774,  7218, 
	 3739, -1237, -3735, -2475,   409,  1615,  -178, -3075, -3714,  -491,  4647,  7502,  5094, -1592, -7989, -9317, 
	-4346,  3538,  8818,  8006,  2152, -4191, -6625, -4195,   276,  2896,  2015,  -624, -1774,   145,  3469,  4697, 
	 1736, -3893, -7916, -6686,  -362,  6851,  9757,  6143, -1456, -7672, -8365, -3623,  2587,  5751,  4278,   382, 
	-2196, -1524,  1007,  2196,   181, -3632, -5621, -3171,  2738,  7887,  8029,  2422, -5288, -9661, -7582,  -625, 
	 6182,  8233,  4716, -1094, -4714, -4044,  -719,  1716,  1108, -1462, -2826,  -815,  3479,  6369,  4689, -1231, 
	-7375, -9006, -4441,  3396,  9034,  8568,  2567, -4471, -7663, -5385,  -184,  3634,  3578,   758, -1503,  -863, 
	 1882,  3585,  1737, -2963, -6825, -6158,  -546,  6382,  9522,  6273, -1304, -7927, -9049, -4238,  2680,  6741, 
	 5633,  1164, -2629, -2986,  -552,  1566,   863, -2157, -4367, -2883,  2065,  6903,  7449,  2471, -4948, -9521, 
	-7787,  -841,  6422,  9011,  5541,  -944, -5574, -5495, -1803,  1801,  2383,   187, -1883, -1146,  2195,  5055, 
	 4166,  -813, -6542, -8434, -4412,  3154,  8989,  8877,  2896, -4638, -8488, -6409,  -613,  4291,  5043,  2099, 
	-1220, -1875,   237,  2389,  1717, -1924, -5539, -5468,  -729,  5719,  9012,  6223, -1117, -7952, -9467, -4718, 
	 2713,  7547,  6817,  1887, -3016, -4376, -2084,   922,  1551,  -610, -2998, -2540,  1310,  5714,  6662,  2462, 
	-4457, -9105, -7769, -1030,  6482,  9528,  6193,  -788, -6291, -6785, -2812,  1865,  3610,  1827,  -910, -1475, 
	  830,  3602,  3544,  -352, -5509, -7625, -4264,  2814,  8682,  8928,  3134, -4682, -9069, -7234, -1000,  4845, 
	 6367,  3362,  -932, -2856, -1419,  1144,  1678,  -811, -4089, -4634,  -910,  4879,  8241,  5999,  -892, -7748, 
	-9611, -5054,  2681,  8142,  7797,  2533, -3339, -5653, -3545,   282,  2223,   965, -1555, -2149,   492,  4353, 
	 5694,  2400, -3824, -8423, -7526, -1187,  6356,  9768,  6657,  -624, -6839, -7876, -3721,  1903,  4750,  3409, 
	   63, -1795,  -577,  2051,  2845,   147, -4305, -6598, -4009,  2382,  8120,  8720,  3280, -4592, -9390, -7843, 
	-1343,  5278,  7511,  4510,  -648, -3780, -3036,  -113,  1623,   351, -2523, -3687, -1093,  3883,  7232,  5613, 
	 -630, -7316, -9477, -5237,  2579,  8508,  8546,  3087, -3589, -6776, -4891,  -339,  2861,  2523,   -85, -1728, 
	 -367,  2859,  4575,  2291, -3063, -7496, -7075, -1320,  6044,  9725,  6923,  -456, -7199, -8740, -4503,  1913, 
	 5771,  4888,  1007, -2092, -1983,   449,  2091,   669, -2962, -5391, -3658,  1863,  7318,  8264,  3335, -4370, 
	-9438, -8221, -1632,  5572,  8441,  5513,  -373, -4618, -4566, -1344,  1554,  1526,  -881, -2657, -1271,  2757, 
	 6016,  5078,  -336, -6667, -9068, -5271,  2405,  8630,  9043,  3537, -3755, -7710, -6083,  -920,  3443,  4018, 
	 1374, -1290, -1243,  1275,  3339,  2142, -2195, -6347, -6428, -1424,  5550,  9400,  6988,  -277, -7357, -9346, 
	-5139,  1888,  6639,  6220,  1896, -2363, -3350, -1159,  1305,  1202, -1523, -4034, -3221,  1271,  6296,  7573, 
	 3302, -4017, -9213, -8357, -1865,  5715,  9129,  6343,  -111, -5344, -5967, -2515,  1473,  2679,   783, -1571, 
	-1441,  1533,  4629,  4415,   -13, -5814, -8398, -5158,  2159,  8503,  9276,  3875, -3825, -8429, -7091, -1452, 
	 3951,  5406,  2777,  -844, -2111,  -352,  2024,  1960, -1243, -5011, -5606, -1506,  4885,  8801,  6853,   -92, 
	-7304, -9682, -5616,  1827,  7327,  7368,  2708, -2591, -4638, -2722,   510,  1732,   -23, -2574, -2720,   618, 
	 5084,  6672,  3188, -3539, -8719, -8251, -2042,  5698,  9554,  6980,   134, -5930, -7197, -3592,  1380,  3778, 
	 2424,  -465, -1605,   245,  3111,  3645,   334, -4779, -7488, -4908,  1842,  8127,  9239,  4094, -3792, -8910, 
	-7887, -1922,  4367,  6645,  4084,  -405, -2944, -1978,   669,  1753,  -229, -3525, -4641, -1566,  4064,  7947, 
	 6526,   101, -7039, -9736, -5924,  1725,  7813,  8297,  3421, -2772, -5804, -4199,  -270,  2242,  1490, -1049, 
	-2167,   -79,  3715,  5587,  3001, -2941, -7969, -7910, -2162,  5517,  9702,  7407,   360, -6361, -8220, -4550, 
	 1275,  4788,  3994,   629, -1754, -1070,  1507,  2794,   698, -3595, -6366, -4529,  1458,  7511,  8935,  4196, 
	-3654, -9133, -8447, -2317,  4675,  7698,  5259,    15, -3721, -3551,  -685,  1528,   817, -1937, -3558, -1608, 
	 3109,  6862,  6021,   303, -6566, -9508, -6058,  1579,  8078,  8983,  4018, -2896, -6815, -5546, -1017,  2718, 
	 2973,   494, -1580,  -803,  2229,  4352,  2750, -2241, -6985, -7346, -2228,  5172,  9568,  7616,   567, -6615, 
	-9004, -5359,  1158,  5678,  5445,  1681, -1883, -2375,  -137,  1888,  1073, -2290, -5065, -4038,  1015,  6670, 
	 8376,  4181, -3409, -9095, -8758, -2636,  4862,  8532,  6270,   410, -4411, -5025, -2001,  1291,  1865,  -287, 
	-2391, -1630,  2045,  5578,  5355,   512, -5892, -9004, -6020,  1390,  8112,  9406,  4486, -2953, -7639, -6724, 
	-1706,  3144,  4384,  2010,  -981, -1533,   668,  3006,  2446, -1455, -5792, -6577, -2243,  4670,  9156,  7604, 
	  753, -6685, -9525, -5999,  1029,  6419,  6737,  2661, -1990, -3632, -1769,   954,  1447,  -901,     0,     0, 
	
},


{

	    0,  7484,  8905,  3661, -3142, -5743, -3055,   910,  1628, -1160, -3386, -1285,  4161,  7730,  5092, -2526, 
	-8951, -8630, -1818,  5657,  7797,  3814, -1669, -3530, -1120,  1611,   733, -3198, -5567, -2610,  4197,  8990, 
	 6974,  -766, -7948, -8763, -3094,  3663,  5891,  2887, -1097, -1648,  1191,  3229,   909, -4472, -7618, -4502, 
	 3213,  9214,  8257,  1094, -6192, -7815, -3435,  2058,  3664,  1069, -1599,  -568,  3316,  5360,  2076, -4699, 
	-9019, -6422,  1526,  8366,  8566,  2501, -4173, -6006, -2692,  1292,  1672, -1214, -3064,  -541,  4750,  7459, 
	 3890, -3875, -9418, -7831,  -358,  6696,  7786,  3026, -2448, -3783, -1006,  1591,   413, -3410, -5129, -1540, 
	 5166,  8990,  5835, -2277, -8732, -8313, -1883,  4666,  6088,  2473, -1495, -1699,  1229,  2894,   183, -4990, 
	-7258, -3263,  4510,  9565,  7354,  -382, -7161, -7708, -2587,  2835,  3885,   933, -1590,  -269,  3478,  4873, 
	 1005, -5594, -8908, -5212,  3012,  9046,  8007,  1247, -5141, -6134, -2229,  1706,  1724, -1239, -2719,   162, 
	 5195,  7017,  2622, -5111, -9651, -6833,  1126,  7588,  7579,  2123, -3220, -3969,  -847,  1594,   139, -3523, 
	-4597,  -476,  5980,  8769,  4562, -3728, -9305, -7649,  -594,  5591,  6142,  1960, -1923, -1749,  1246,  2539, 
	 -492, -5361, -6737, -1974,  5677,  9676,  6267, -1865, -7972, -7402, -1634,  3596,  4035,   746, -1604,   -21, 
	 3545,  4302,   -43, -6324, -8578, -3887,  4421,  9505,  7239,   -72, -6016, -6113, -1667,  2142,  1774, -1249, 
	-2360,   804,  5492,  6420,  1321, -6202, -9642, -5661,  2598,  8308,  7174,  1125, -3964, -4078,  -631,  1623, 
	  -87, -3546, -3992,   549,  6622,  8337,  3190, -5084, -9646, -6782,   744,  6410,  6044,  1353, -2365, -1794, 
	 1249,  2180, -1099, -5584, -6070,  -670,  6686,  9547,  5021, -3318, -8596, -6900,  -596,  4317,  4100,   503, 
	-1648,   182,  3526,  3668, -1041, -6876, -8047, -2478,  5716,  9728,  6278, -1419, -6771, -5935, -1018,  2587, 
	 1811, -1250, -2002,  1373,  5641,  5691,    22, -7122, -9392, -4348,  4019,  8834,  6577,    54, -4655, -4098, 
	 -361,  1678,  -266, -3486, -3335,  1513,  7082,  7709,  1756, -6309, -9749, -5731,  2095,  7097,  5788,   664, 
	-2809, -1821,  1250,  1829, -1628, -5661, -5283,   616,  7512,  9181,  3650, -4698, -9018, -6208,   501,  4976, 
	 4069,   203, -1716,   338,  3431,  2993, -1966, -7241, -7327, -1028,  6863,  9710,  5147, -2763, -7383, -5601, 
	 -292,  3026,  1825, -1253, -1659,  1861,  5648,  4853, -1241, -7851, -8913, -2927,  5352,  9146,  5797, -1065, 
	-5275, -4014,   -31,  1758,  -402, -3360, -2647,  2394,  7354,  6905,   297, -7373, -9609, -4525,  3423,  7629, 
	 5373,   -95, -3240, -1821,  1257,  1496, -2071, -5599, -4401,  1851,  8139,  8592,  2188, -5973, -9220, -5342, 
	 1632,  5549,  3933,  -153, -1805,   455,  3273,  2298, -2796, -7420, -6446,   430,  7834,  9450,  3873, -4067, 
	-7831, -5107,   495,  3444,  1805, -1267, -1341,  2260,  5520,  3934, -2438, -8374, -8217, -1434,  6561,  9235, 
	 4850, -2200, -5796, -3824,   352,  1858,  -501, -3174, -1950,  3172,  7438,  5951, -1150, -8247, -9229, -3192, 
	 4694,  7986,  4802,  -905, -3641, -1779,  1280,  1192, -2427, -5410, -3451,  3003,  8554,  7795,   674, -7108, 
	-9192, -4319,  2767,  6015,  3686,  -564, -1914,   538,  3066,  1604, -3518, -7409, -5426,  1856,  8606,  8953, 
	 2488, -5296, -8095, -4459,  1325,  3824,  1742, -1299, -1052,  2570,  5270,  2960, -3541, -8678, -7325,    91, 
	 7614,  9093,  3756, -3325, -6202, -3520,   786,  1971,  -570, -2947, -1262,  3832,  7337,  4875, -2546, -8911, 
	-8620, -1766,  5872,  8153,  4083, -1750, -3994, -1692,  1323,   922, -2690, -5104, -2462,  4047,  8749,  6814, 
	 -853, -8072, -8935, -3161,  3874,  6356,  3324, -1020, -2031,   595,  2822,   929, -4114, -7222, -4300,  3213, 
	 9158,  8232,  1027, -6416, -8163, -3672,  2179,  4150,  1626, -1355,  -801,  2789,  4912,  1959, -4521, -8765, 
	-6263,  1610,  8482,  8721,  2541, -4408, -6473, -3102,  1262,  2090,  -618, -2692,  -605,  4364,  7063,  3708, 
	-3855, -9349, -7792,  -279,  6926,  8120,  3228, -2606, -4286, -1547,  1392,   691, -2866, -4698, -1457,  4958, 
	 8725,  5676, -2356, -8839, -8452, -1898,  4925,  6554,  2850, -1512, -2149,   637,  2556,   291, -4579, -6864, 
	-3099,  4469,  9479,  7305,  -472, -7395, -8026, -2757,  3032,  4404,  1450, -1438,  -590,  2923,  4465,   960, 
	-5357, -8632, -5058,  3084,  9143,  8126,  1234, -5418, -6595, -2571,  1770,  2204,  -655, -2420,     9,  4761, 
	 6628,  2481, -5050, -9550, -6773,  1225,  7824,  7882,  2257, -3452, -4499, -1339,  1490,   500, -2961, -4214, 
	 -469,  5718,  8488,  4412, -3792, -9389, -7748,  -557,  5887,  6597,  2268, -2031, -2255,   672,  2281,  -295, 
	-4909, -6356, -1857,  5592,  9562,  6197, -1974, -8207, -7686, -1732,  3862,  4572,  1210, -1549,  -418,  2978, 
	 3946,   -12, -6035, -8293, -3744,  4473,  9578,  7320,  -132, -6326, -6558, -1939,  2296,  2302,  -690, -2145, 
	  566,  5021,  6052,  1230, -6095, -9514, -5583,  2711,  8541,  7438,  1188, -4260, -4619, -1065,  1616,   347, 
	-2979, -3667,   481,  6311,  8047,  3057, -5125, -9708, -6843,   828,  6733,  6475,  1585, -2561, -2343,   709, 
	 2010,  -819, -5101, -5718,  -604,  6557,  9408,  4936, -3436, -8825, -7141,  -626,  4642,  4640,   901, -1689, 
	 -285,  2962,  3376,  -935, -6542, -7757, -2355,  5744,  9776,  6322, -1525, -7105, -6352, -1211,  2826,  2374, 
	 -733, -1879,  1055,  5146,  5355,   -15, -6973, -9244, -4258,  4139,  9055,  6797,    48, -5007, -4633,  -721, 
	 1769,   230, -2930, -3077,  1369,  6730,  7421,  1646, -6324, -9784, -5757,  2218,  7437,  6184,   815, -3086, 
	-2397,   759,  1751, -1271, -5160, -4969,   624,  7341,  9022,  3556, -4819, -9231, -6404,   540,     0,     0, 
	
},


{

	    0,  7768,  8152,  1800, -3867, -3481,   451,  1432, -2447, -5905, -3078,  4695,  9595,  6062, -2670, -8015, 
	-5538,   581,  3085,   318, -2370,    81,  5564,  6984,   994, -7272, -9480, -3419,  4536,  6686,  2462, -1763, 
	 -891,  2768,  2817, -2683, -8070, -6477,  1751,  8789,  7850,   615, -5022, -4094,   246,  1400, -2158, -4986, 
	-1716,  5650,  9308,  4583, -4337, -8790, -5160,  1527,  3927,   904, -1859,   429,  5273,  5785,  -583, -8145, 
	-8963, -1888,  5985,  7236,  2157, -2376, -1494,  2058,  1955, -3230, -7639, -5006,  3395,  9467,  7157,  -808, 
	-6179, -4518,   327,  1656, -1662, -4029,  -539,  6242,  8650,  2929, -5888, -9231, -4417,  2703,  4801,  1347, 
	-1611,   467,  4731,  4524, -1966, -8635, -8070,  -192,  7318,  7479,  1519, -3218, -2170,  1446,  1346, -3436, 
	-6920, -3463,  4830,  9754,  6101, -2386, -7235, -4676,   716,  2161, -1045, -3134,   381,  6462,  7682,  1205, 
	-7222, -9289, -3330,  4030,  5606,  1567, -1655,   226,  4022,  3302, -3076, -8728, -6861,  1566,  8436,  7364, 
	  561, -4221, -2821,  1016,  1029, -3328, -5998, -1955,  5976,  9633,  4737, -4018, -8095, -4509,  1406,  2850, 
	 -406, -2393,   995,  6328,  6486,  -483, -8254, -8944, -1954,  5411,  6245,  1502, -1996,  -236,  3243,  2217, 
	-3860, -8441, -5415,  3276,  9253,  6866,  -670, -5295, -3351,   837,  1016, -2955, -4967,  -580,  6773,  9116, 
	 3144, -5596, -8669, -3990,  2360,  3638,   161, -1877,  1286,  5891,  5161, -2027, -8921, -8206,  -361,  6742, 
	 6630,  1118, -2600,  -838,  2492,  1349, -4295, -7817, -3836,  4832,  9704,  5992, -2105, -6335, -3669,   948, 
	 1284, -2393, -3930,   575,  7193,  8247,  1420, -7014, -8891, -3119,  3513,  4429,   564, -1636,  1267,  5223, 
	 3810, -3336, -9193, -7114,  1354,  7919,  6696,   410, -3416, -1486,  1864,   754, -4383, -6927, -2224,  6141, 
	 9754,  4779, -3653, -7245, -3706,  1364,  1786, -1738, -2985,  1445,  7235,  7096,  -329, -8178, -8727, -1931, 
	 4781,  5122,   727, -1690,   978,  4414,  2537, -4343, -9065, -5739,  3082,  8847,  6398,  -596, -4361, -2085, 
	 1439,   464, -4162, -5864,  -690,  7127,  9397,  3292, -5212, -7924, -3415,  2067,  2449, -1081, -2221,  1991, 
	 6930,  5752, -1991, -9008, -8163,  -485,  6065,  5625,   598, -2034,   486,  3562,  1435, -5002, -8565, -4168, 
	 4715,  9447,  5725, -1848, -5344, -2538,  1277,   477, -3691, -4728,   669,  7744,  8657,  1617, -6670, -8298, 
	-2779,  3010,  3186,  -524, -1703,  2207,  6338,  4317, -3470, -9456, -7222,  1136,  7261,  5855,   154, -2630, 
	 -125,  2767,   577, -5300, -7750, -2504,  6152,  9667,  4693, -3266, -6265, -2763,  1410,   764, -3056, -3618, 
	 1774,  7971,  7589,  -143, -7929, -8310, -1808,  4122,  3898,  -153, -1473,  2115,  5538,  2897, -4676, -9500, 
	-5956,  2833,  8266,  5756,  -602, -3409,  -756,  2121,    11, -5254, -6695,  -856,  7304,  9480,  3352, -4754, 
	-7019, -2697,  1840,  1268, -2351, -2636,  2569,  7821,  6270, -1879, -8899, -7931,  -547,  5314,  4486,   -33, 
	-1540,  1766,  4626,  1594, -5552, -9146, -4440,  4497,  8993,  5294, -1632, -4294, -1313,  1697,  -242, -4906, 
	-5500,   671,  8106,  8893,  1773, -6211, -7522, -2304,  2542,  1912, -1673, -1858,  3027,  7337,  4797, -3486, 
	-9514, -7164,   936,  6485,  4861,  -209, -1886,  1232,  3701,   495, -6064, -8433, -2773,  6022,  9371,  4468, 
	-2877, -5184, -1703,  1547,  -191, -4331, -4267,  1985,  8521,  7942,    50, -7526, -7703, -1573,  3460,  2603, 
	-1117, -1345,  3150,  6585,  3275, -4863, -9730, -6044,  2552,  7531,  4949,  -695, -2469,   603,  2862,  -334, 
	-6207, -7431, -1057,  7309,  9358,  3307, -4252, -5979, -1849,  1693,   125, -3611, -3100,  3014,  8542,  6691, 
	-1709, -8605, -7513,  -530,  4518,  3242,  -764, -1129,  2970,  5652,  1810, -5939, -9537, -4629,  4199,  8355, 
	 4701, -1478, -3214,   -23,  2197,  -853, -6007, -6221,   596,  8279,  8941,  1867, -5659, -6583, -1697,  2130, 
	  640, -2848, -2088,  3711,  8191,  5227, -3398, -9367, -6937,   774,  5620,  3733,  -674, -1210,  2547,  4637, 
	  501, -6658, -8959, -3005,  5767,  8875,  4097, -2514, -4032,  -549,  1773, -1052, -5525, -4907,  2085,  8876, 
	 8136,   231, -6988, -6912, -1220,  2821,  1272, -2140, -1308,  4059,  7522,  3649, -4913, -9750, -5989,  2264, 
	 6666,  3992,  -886, -1564,  1960,  3642,  -572, -6999, -8042, -1271,  7153,  9031,  3144, -3729, -4828,  -888, 
	 1632,  -950, -4831, -3595,  3325,  9075,  6991, -1504, -8142, -6907,  -420,  3704,  1925, -1578,  -811,  4071, 
	 6609,  2066, -6161, -9730, -4712,  3844,  7553,  3953, -1400, -2134,  1303,  2763, -1351, -6968, -6861,   461, 
	 8265,  8792,  1882, -5040, -5502,  -969,  1788,  -596, -4023, -2382,  4250,  8878,  5580, -3229, -9023, -6532, 
	  669,  4695,  2500, -1239,  -617,  3788,  5546,   583, -7074, -9304, -3178,  5409,  8191,  3577, -2193, -2844, 
	  674,  2083, -1806, -6608, -5513,  2085,  9031,  8155,   377, -6340, -5960,  -750,  2226,   -62, -3199, -1358, 
	 4825,  8322,  3995, -4834, -9564, -5777,  1989,  5699,  2905, -1171,  -722,  3279,  4435,  -706, -7613, -8506, 
	-1476,  6853,  8505,  2853, -3211, -3603,   169,  1660, -1935, -5978, -4098,  3504,  9408,  7150, -1283, -7525, 
	-6126,  -210,  2900,   567, -2457,  -589,  5041,  7468,  2341, -6225, -9714, -4674,  3456,  6612,  3062, -1404, 
	-1088,  2629,  3377, -1730, -7767, -7394,   286,  8074,  8445,  1800, -4380, -4307,  -131,  1529, -1767, -5163, 
	-2721,  4639,  9379,  5834, -2993, -8500, -5950,   638,  3740,  1191, -1886,  -122,  4925,  6399,   727, -7314, 
	-9454, -3270,  4971,  7338,  2914, -1932, -1652,  1934,  2465, -2434, -7552, -6054,  2000,  8989,  7990,   467, 
	-5605, -4863,  -165,  1695, -1363, -4264, -1485,  5434,  8961,  4288, -4648, -9174, -5406,  1750,     0,     0, 
	
},


{

	    0,  7701,  8997,  3221, -4218, -7061, -3851,  1334,  3420,  1361, -1355,  -953,  2297,  4280,  1610, -4242, 
	-7794, -4851,  2956,  9118,  8086,   510, -7211, -8725, -3372,  3602,  6244,  3323, -1176, -2602,  -375,  1876, 
	  680, -3156, -5156, -1991,  4491,  8421,  5475, -2594, -9087, -8347,  -995,  6635,  8304,  3394, -3029, -5365, 
	-2667,  1148,  1852,  -637, -2500,  -541,  3919,  6022,  2458, -4596, -8924, -6063,  2158,  8907,  8469,  1427, 
	-5997, -7748, -3280,  2521,  4453,  1897, -1253, -1190,  1648,  3211,   534, -4565, -6850, -2992,  4561,  9286, 
	 6588, -1669, -8589, -8446, -1785,  5326,  7068,  3023, -2101, -3532, -1035,  1488,   633, -2629, -3985,  -658, 
	 5079,  7616,  3566, -4398, -9499, -7027,  1153,  8148,  8270,  2046, -4646, -6284, -2626,  1785,  2632,    99, 
	-1852,  -199,  3553,  4800,   899, -5454, -8292, -4158,  4118,  9560,  7362,  -637, -7601, -7943, -2195,  3982, 
	 5420,  2095, -1588, -1777,   883,  2331,  -107, -4397, -5628, -1247,  5682,  8861,  4738, -3742, -9467, -7573, 
	  146,  6971,  7473,  2216, -3364, -4497, -1440,  1520,   993, -1886, -2914,   276,  5141,  6441,  1680, -5764, 
	-9302, -5282,  3288,  9227,  7645,   293, -6280, -6868, -2103,  2811,  3545,   675, -1584,  -299,  2882,  3579, 
	 -309, -5765, -7214, -2180,  5707,  9603,  5765, -2783, -8850, -7572,  -658,  5556,  6142,  1850, -2348, -2588, 
	  180,  1778,  -285, -3845, -4305,   214,  6254,  7922,  2720, -5520, -9754, -6161,  2250,  8348,  7350,   927, 
	-4825, -5316, -1458,  1989,  1656, -1104, -2100,   744,  4747,  5070,     2, -6601, -8541, -3278,  5214,  9752, 
	 6453, -1718, -7743, -6978, -1085,  4112,  4413,   936, -1749,  -773,  2069,  2535, -1071, -5565, -5846,  -324, 
	 6798,  9048,  3824, -4812, -9595, -6620,  1210,  7054,  6465,  1116, -3444, -3455,  -293,  1639,   -37, -3052, 
	-3073,  1262,  6279,  6605,   732, -6850, -9427, -4333,  4332,  9292,  6653,  -753, -6307, -5819, -1015,  2846, 
	 2472,  -457, -1659,   753,  4023,  3690, -1315, -6869, -7321, -1207,  6758,  9664,  4781, -3800, -8852, -6541, 
	  372,  5529,  5058,   775, -2336, -1489,  1294,  1812, -1355, -4956, -4368,  1238,  7324,  7971,  1722, -6535, 
	-9750, -5145,  3240,  8289,  6280,   -85, -4746, -4199,  -400,  1935,   532, -2195, -2088,  1832,  5827,  5082, 
	-1038, -7632, -8529, -2255,  6194,  9683,  5401, -2680, -7624, -5872,   -93,  3983,  3267,  -104, -1653,   371, 
	 3133,  2481, -2174, -6609, -5805,   734,  7789,  8974,  2776, -5754, -9464, -5536,  2147,  6877,  5326,   144, 
	-3268, -2285,   725,  1499, -1197, -4086, -2971,  2375,  7284,  6509,  -340, -7797, -9291, -3260,  5239,  9096, 
	 5537, -1664, -6076, -4650,   -65,  2623,  1279, -1451, -1478,  1923,  5023,  3543, -2438, -7831, -7169,  -118, 
	 7663,  9464,  3684, -4671, -8595, -5394,  1254,  5243,  3863,  -152, -2068,  -278,  2258,  1587, -2535, -5919, 
	-4174,  2367,  8240,  7761,   620, -7396, -9487, -4022,  4075,  7972,  5107,  -940, -4408, -2983,   500,  1624, 
	 -689, -3127, -1823,  3016,  6747,  4837, -2174, -8501, -8260, -1136,  7010,  9358,  4257, -3479, -7249, -4674, 
	  735,  3598,  2031,  -976, -1301,  1601,  4030,  2172, -3359, -7485, -5509,  1875,  8609,  8645,  1644, -6526, 
	-9075, -4369,  2911,  6446,  4106,  -653, -2836, -1035,  1568,  1106, -2432, -4942, -2620,  3562,  8110,  6160, 
	-1486, -8566, -8900, -2114,  5966,  8648,  4350, -2393, -5592, -3413,   704,  2149,    19, -2259, -1045,  3159, 
	 5837,  3147, -3622, -8606, -6768,  1032,  8381,  9015,  2524, -5354, -8088, -4188,  1948,  4709,  2609,  -889, 
	-1553,   987,  3031,  1117, -3768, -6686, -3732,  3549,  8962,  7304,  -534, -8062, -8978, -2851,  4715,  7408, 
	 3885, -1599, -3827, -1718,  1204,  1070, -1956, -3859, -1314,  4243,  7466,  4349, -3353, -9168, -7748,    21, 
	 7624,  8790,  3072, -4076, -6632, -3438,  1359,  2973,   759, -1645,  -708,  2865,  4721,  1623, -4579, -8150, 
	-4974,  3047,  9220,  8077,   483, -7088, -8451, -3174,  3465,  5778,  2859, -1243, -2170,   241,  2200,   479, 
	-3689, -5587, -2033,  4769,  8722,  5578, -2653, -9121, -8277,  -950,  6477,  7967,  3145, -2906, -4875, -2159, 
	 1256,  1444, -1255, -2851,  -385,  4405,  6433,  2521, -4818, -9162, -6135,  2190,  8877,  8336,  1358, -5814, 
	-7352, -2978,  2421,  3949,  1352, -1402,  -813,  2254,  3581,   422, -4999, -7231, -3065,  4729,  9458,  6623, 
	-1685, -8499, -8245, -1681,  5127,  6623,  2668, -2031, -3027,  -459,  1680,   296, -3213, -4365,  -586,  5458, 
	 7954,  3643, -4517, -9602, -7018,  1165,  8006,  8004,  1903, -4440, -5799, -2219,  1750,  2134,  -495, -2082, 
	   96,  4108,  5177,   863, -5773, -8581, -4227,  4194,  9594,  7298,  -652, -7415, -7613, -2007,  3783,  4901, 
	 1641, -1593, -1296,  1485,  2594,  -355, -4913, -5992, -1239,  5942,  9093,  4789, -3781, -9432, -7450,   177, 
	 6747,  7082,  1979, -3178, -3957,  -943,  1567,   539, -2486, -3202,   477,  5607,  6785,  1696, -5965, -9472, 
	-5307,  3302,  9128,  7460,   239, -6030, -6421, -1814,  2648,  2994,   145, -1673,   119,  3468,  3884,  -466, 
	-6177, -7525, -2208,  5852,  9705,  5752, -2780, -8689, -7324,  -572,  5291,  5649,  1511, -2214, -2037,   735, 
	 1908,  -663, -4407, -4618,   327,  6607,  8192,  2753, -5613, -9787, -6105,  2239,  8135,  7037,   804, -4553, 
	-4784, -1073,  1891,  1116, -1673, -2266,  1077,  5274,  5380,   -72, -6890, -8758, -3305,  5262,  9713,  6344, 
	-1708, -7484, -6604,  -918,  3846,  3852,   505, -1690,  -252,  2645,  2733, -1355, -6049, -6144,  -279,  7026, 
	 9208,  3834, -4821, -9488, -6454,  1214,  6761,  6032,   904, -3194, -2877,   177,  1622,  -528, -3620, -3295, 
	 1497,  6712,  6879,   712, -7016, -9522, -4319,  4313,  9120,  6427,  -779, -5990, -5334,  -755,     0,     0, 
	
},


{

	    0,  7393,  9469,  4906, -2734, -7853, -7081, -1623,  4045,  5867,  3246,  -941, -3109, -2001,   546,  1617, 
	   59, -2414, -2872,   -69,  4067,  5828,  2956, -3059, -7747, -7111,  -997,  6409,  9602,  6003, -1936, -8485, 
	-8963, -3225,  4341,  8272,  6147,   159, -4936, -5661, -2324,  1725,  3182,  1510,  -970, -1495,   465,  2717, 
	 2471,  -857, -4747, -5538, -1708,  4405,  8111,  6066,  -805, -7668, -9352, -4371,  3792,  9238,  8104,  1431, 
	-5754, -8354, -4987,  1272,  5594,  5229,  1347, -2387, -3095,  -967,  1304,  1257,  -995, -2889, -1919,  1796, 
	 5247,  4999,   351, -5603, -8151, -4761,  2595,  8633,  8729,  2561, -5498, -9622, -6930,   399,  6916,  8100, 
	 3652, -2612, -6002, -4594,  -359,  2900,  2858,   408, -1532,  -919,  1498,  2916,  1238, -2702, -5538, -4227, 
	 1062,  6602,  7861,  3241, -4304, -9260, -7756,  -645,  6982,  9621,  5492, -2192, -7788, -7529, -2202,  3807, 
	 6151,  3795,  -596, -3251, -2492,   136,  1643,   498, -1943, -2785,  -453,  3531,  5602,  3250, -2471, -7353, 
	-7245, -1570,  5858,  9523,  6468, -1296, -8188, -9241, -3847,  3878,  8335,  6667,   700, -4814, -6041, -2868, 
	 1476,  3427,  2024,  -636, -1629,   -21,  2304,  2498,  -402, -4242, -5423, -2100,  3818,  7819,  6324,  -190, 
	-7195, -9407, -4918,  3190,  9065,  8495,  2065, -5388, -8541, -5558,   794,  5594,  5685,  1862, -2245, -3433, 
	-1481,  1062,  1495,  -484, -2554, -2059,  1288,  4799,  5004,   825, -5043, -7975, -5131,  1967,  8256,  8916, 
	 3168, -4956, -9580, -7417,  -219,  6666,  8405,  4248, -2218, -6123, -5108,  -821,  2872,  3273,   899, -1392, 
	-1249,   986,  2671,  1483, -2166, -5169, -4353,   527,  6093,  7810,  3708, -3687, -8997, -8065, -1285,  6527, 
	 9715,  6054, -1619, -7662, -7936, -2797,  3514,  6384,  4340,  -205, -3336, -2964,  -308,  1612,   904, -1456, 
	-2645,  -793,  2991,  5326,  3489, -1898, -6919, -7323, -2111,  5283,  9387,  6889,  -653, -7836, -9463, -4459, 
	 3374,  8338,  7160,  1267, -4634, -6378, -3423,  1175,  3622,  2532,  -258, -1708,  -486,  1861,  2467,    19, 
	-3725, -5254, -2444,  3233,  7479,  6526,   405, -6685, -9404, -5431,  2568,  8835,  8838,  2701, -4976, -8675, 
	-6113,   279,  5534,  6109,  2399, -2047, -3727, -2001,   769,  1681,    16, -2177, -2139,   806,  4325,  4951, 
	 1259, -4472, -7745, -5450,  1345,  7835,  9045,  3751, -4386, -9481, -7867,  -848,  6361,  8660,  4840, -1777, 
	-6186, -5598, -1317,  2785,  3652,  1406, -1197, -1531,   473,  2378,  1674, -1645, -4762, -4419,    22,  5562, 
	 7701,  4130, -3067, -8684, -8323, -1913,  6031,  9749,  6587, -1022, -7478, -8301, -3400,  3169,  6566,  4877, 
	  227, -3364, -3412,  -779,  1524,  1273,  -954, -2450, -1086,  2454,  5004,  3672, -1346, -6451, -7339, -2620, 
	 4689,  9193,  7262,    -6, -7438, -9630, -5055,  2833,  8283,  7619,  1854, -4398, -6668, -3979,   825,  3763, 
	 3027,   157, -1730,  -922,  1393,  2379,   398, -3195, -5035, -2738,  2656,  7096,  6670,   976, -6144, -9339, 
	-5905,  1933,  8549,  9131,  3331, -4517, -8750, -6644,  -266,  5417,  6496,  2951, -1793, -3972, -2520,   430, 
	 1812,   500, -1765, -2163,   356,  3830,  4842,  1648, -3896, -7466, -5713,   735,  7373,  9114,  4305, -3788, 
	-9321, -8270, -1486,  6003,  8862,  5422, -1298, -6190, -6065, -1840,  2641,  3993,  1925,  -951, -1765,   -36, 
	 2041,  1808, -1144, -4322, -4426,  -447,  5013,  7536,  4504, -2444, -8319, -8521, -2525,  5498,  9723,  7086, 
	 -402, -7235, -8620, -4007,  2774,  6693,  5399,   697, -3334, -3830, -1276,  1379,  1599,  -443, -2204, -1324, 
	 1926,  4640,  3798,  -817, -5953, -7299, -3088,  4083,  8944,  7584,   633, -6992, -9740, -5627,  2262,  8168, 
	 8041,  2457, -4105, -6912, -4535,   428,  3848,  3503,   606, -1696, -1325,   906,  2235,   733, -2663, -4763, 
	-2975,  2091,  6674,  6755,  1518, -5580, -9218, -6335,  1291,  8211,  9369,  3950, -4015, -8766, -7149,  -838, 
	 5241,  6843,  3514, -1488, -4169, -3034,    48,  1887,   961, -1321, -2129,   -57,  3318,  4678,  1990, -3322, 
	-7138, -5921,   144,  6876,  9123,  4825, -3172, -9106, -8627, -2128,  5596,  9008,  5989,  -779, -6138, -6499, 
	-2385,  2440,  4289,  2450,  -652, -1947,  -532,  1664,  1886,  -668, -3855, -4376,  -878,  4452,  7317,  4828, 
	-1828, -7913, -8664, -3112,  4935,  9638,  7547,   230, -6940, -8890, -4609,  2334,  6764,  5901,  1200, -3245, 
	-4215, -1789,  1179,  1879,    68, -1910, -1510,  1412,  4239,  3866,  -317, -5434, -7200, -3511,  3469,  8644, 
	 7851,  1263, -6506, -9788, -6169,  1664,  7994,  8420,  3068, -3761, -7101, -5082,   -11,  3876,  3955,  1083, 
	-1603, -1689,   404,  2038,  1019, -2133, -4447, -3158,  1545,  6218,  6781,  2025, -4998, -9037, -6719,   648, 
	 7824,  9551,  4553, -3478, -8723, -7623, -1433,  5008,  7144,  4081, -1133, -4310, -3534,  -372,  1905,  1395, 
	 -853, -2040,  -432,  2797,  4461,  2280, -2753, -6765, -6072,  -424,  6348,  9074,  5306, -2542, -8833, -8935, 
	-2764,  5143,  9096,  6533,  -231, -6024, -6897, -2946,  2184,  4539,  2975,  -309, -2076, -1014,  1251,  1906, 
	 -224, -3366, -4270, -1262,  3886,  7048,  5097, -1224, -7463, -8746, -3669,  4346,  9494,  7964,   871, -6589, 
	-9104, -5200,  1852,  6776,  6377,  1731, -3101, -4558, -2314,   926,  2110,   575, -1570, -1642,   918,  3805, 
	 3875,   146, -4896, -7044, -3888,  2856,  8295,  8063,  1875, -5984, -9779, -6681,  1045,  7764,  8752,  3682, 
	-3369, -7238, -5613,  -487,  3847,  4378,  1585, -1452, -2014,  -106,  1790,  1254, -1611, -4090, -3284,  1023, 
	 5732,  6749,  2493, -4400, -8803, -7049,     9,  7392,  9675,  5134, -2909, -8620, -8058, -2042,  4720,  7396, 
	 4646,  -732, -4397, -4016,  -827,  1865,  1796,  -365, -1892,  -761,  2272,  4195,  2517, -2195,     0,     0, 
	
},


{

	    0,  7985,  8245,  1360, -4946, -4799,  -344,  1857,  -656, -3384, -1050,  5027,  7732,  2611, -6150, -9734, 
	-4383,  4360,  7859,  3779, -2081, -3224,    24,  1790, -1258, -5282, -3969,  3103,  8925,  6694, -2109, -8878, 
	-7186,   377,  5609,  4089,  -486, -1718,  1335,  3308,  -141, -6083, -7207,  -690,  7642,  9267,  2430, -5850, 
	-7594, -2415,  2903,  2852,  -644, -1513,  2195,  5492,  2721, -4759, -9184, -5067,  4115,  9332,  5810, -2020, 
	-5941, -3212,  1180,  1391, -1957, -2980,  1425,  6876,  6295, -1311, -8777, -8358,  -392,  7016,  6968,  1017, 
	-3480, -2312,  1156,  1041, -3089, -5400, -1256,  6239,  8997,  3179, -5914, -9332, -4196,  3484,  5943,  2230, 
	-1698,  -909,  2463,  2403, -2734, -7351, -5034,  3291,  9500,  7053, -1630, -7806, -6026,   337,  3796,  1653, 
	-1513,  -399,  3873,  4990,  -355, -7457, -8367, -1126,  7422,  8886,  2431, -4703, -5632, -1213,  2010,   314, 
	-2807, -1601,  3988,  7465,  3476, -5149, -9770, -5418,  3535,  8190,  4834, -1575, -3847,  -934,  1686,  -369, 
	-4487, -4268,  2029,  8344,  7317,  -992, -8562, -8022,  -611,  5624,  5043,   227, -2108,   339,  2947,   607, 
	-5111, -7199, -1697,  6786,  9570,  3539, -5230, -8163, -3463,  2631,  3648,   217, -1657,  1215,  4879,  3257, 
	-3680, -8842, -5895,  3070,  9283,  6794, -1173, -6210, -4227,   665,  1993,  -995, -2858,   525,  6031,  6548, 
	 -221, -8119, -8911, -1511,  6632,  7738,  1994, -3459, -3231,   444,  1421, -2075, -5005, -2000,  5216,  8918, 
	 4166, -5002, -9552, -5268,  2826,  6448,  3248, -1411, -1685,  1594,  2532, -1732, -6684, -5535,  2178,  9077, 
	 7823,  -567, -7680, -6952,  -514,  4022,  2642,  -993,  -996,  2889,  4838,   554, -6553, -8555, -2215,  6694, 
	 9359,  3531, -4271, -6342, -2171,  1968,  1220, -2082, -1972,  2946,  7016,  4198, -4077, -9606, -6362,  2586, 
	 8330,  5860,  -899, -4308, -1932,  1390,   405, -3591, -4369,  1008,  7610,  7762,   136, -8062, -8723, -1672, 
	 5442,  5914,  1070, -2310,  -641,  2413,  1200, -4090, -6994, -2598,  5820,  9677,  4603, -4449, -8558, -4528, 
	 2172,  4314,  1162, -1603,   306,  4126,  3609, -2605, -8324, -6573,  1967,  9036,  7678,  -209, -6288, -5207, 
	  -11,  2429,    -1, -2549,  -254,  5092,  6604,   809, -7314, -9281, -2632,  6066,  8363,  3038, -3240, -4062, 
	 -392,  1613, -1088, -4441, -2581,  4152,  8644,  5038, -3987, -9574, -6286,  2016,  6777,  4277,  -940, -2329, 
	  648,  2464,  -811, -5883, -5849,  1080,  8480,  8437,   548, -7361, -7770, -1474,  4056,  3586,  -316, -1421, 
	 1883,  4497,  1334, -5559, -8545, -3230,  5826,  9647,  4623, -3661, -6901, -3190,  1730,  2029, -1240, -2152, 
	 1939,  6402,  4753, -2974, -9251, -7184,  1542,  8272,  6822,   -79, -4588, -2932,   913,  1039, -2628, -4276, 
	   76,  6748,  8017,  1239, -7389, -9259, -2775,  5066,  6671,  2015, -2320, -1567,  1727,  1618, -3055, -6606, 
	-3362,  4776,  9586,  5585, -3537, -8765, -5579,  1539,  4826,  2158, -1355,  -497,  3261,  3767, -1574, -7644, 
	-7078,   840,  8600,  8434,   842, -6167, -6116,  -829,  2683,   985, -2059,  -888,  4092,  6463,  1741, -6390, 
	-9459, -3717,  5335,  8822,  4113, -2829, -4773, -1325,  1608,  -162, -3728, -2986,  3082,  8187,  5768, -2904, 
	-9397, -7216,  1080,  6916,  5281,  -300, -2810,  -339,  2203,    -2, -4978, -5966,    35,  7728,  8875,  1676, 
	-6852, -8454, -2511,  3892,  4451,   494, -1661,   891,  3983,  1960, -4516, -8337, -4142,  4846,  9741,  5671, 
	-2893, -7290, -4228,  1304,  2710,  -313, -2134,  1000,  5646,  5125, -1875, -8716, -7858,   438,  8017,  7687, 
	  859, -4678, -3898,   272,  1508, -1630, -3990,  -737,  5789,  8075,  2281, -6569, -9616, -3882,  4508,  7286, 
	 3029, -2132, -2404,   914,  1848, -2045, -6044, -3968,  3688,  9300,  6454, -2519, -8776, -6574,   752,  5163, 
	 3167,  -920, -1169,  2318,  3728,  -622, -6827, -7399,  -273,  7987,  9034,  1943, -5850, -6919, -1757,  2743, 
	 1930, -1413, -1351,  3067,  6133,  2546, -5374, -9439, -4734,  4462,  9097,  5182, -2242, -5335, -2315,  1409, 
	  668, -2896, -3197,  2045,  7563,  6332, -1785, -9026, -8024,    47,  6858,  6223,   488, -3114, -1332,  1760, 
	  666, -4001, -5887,  -925,  6846,  9123,  2780, -6175, -8976, -3589,  3534,  5203,  1408, -1706,   -51,  3313, 
	 2413, -3455, -7943, -4920,  3785,  9635,  6640, -1989, -7494, -5255,   703,  3239,   669, -1923,   164,  4776, 
	 5304,  -817, -8021, -8359,  -692,  7572,  8425,  1886, -4572, -4796,  -511,  1796,  -634, -3523, -1404,  4768, 
	 7935,  3228, -5627, -9782, -4956,  3783,  7735,  4076, -1753, -3125,     5,  1882, -1092, -5334, -4397,  2592, 
	 8829,  7182, -1430, -8587, -7483,  -161,  5310,  4154,  -318, -1681,  1330,  3496,   222, -5905, -7523, -1335, 
	 7219,  9458,  3060, -5345, -7586, -2764,  2607,  2797,  -630, -1629,  2054,  5627,  3199, -4305, -9222, -5647, 
	 3475,  9177,  6209, -1493, -5726, -3333,  1020,  1374, -1975, -3213,  1075,  6796,  6714,  -667, -8477, -8683, 
	-1047,  6603,  7070,  1396, -3229, -2295,  1152,  1173, -2987, -5617, -1767,  5866,  9174,  3825, -5347, -9318, 
	-4674,  2993,  5815,  2394, -1554,  -906,  2515,  2677, -2413, -7377, -5541,  2678,  9334,  7498,  -977, -7499, 
	-6228,   -51,  3594,  1666, -1526,  -539,  3825,  5285,   164, -7187, -8675, -1808,  6950,  9008,  2965, -4268, 
	-5590, -1405,  1891,   320, -2898, -1903,  3718,  7604,  4050, -4594, -9748, -5961,  2915,  8002,  5120, -1195, 
	-3699,  -967,  1720,  -230, -4502, -4632,  1527,  8190,  7746,  -303, -8208, -8273, -1174,  5262,  5081,   435, 
	-2015,   334,  3080,   927, -4909, -7449, -2313,  6320,  9694,  4155, -4669, -8097, -3814,  2277,  3554,   260, 
	-1712,  1089,  4964,  3680, -3218, -8817, -6425,  2406,  9059,  7159,  -608, -5933, -4336,   456,     0,     0, 
	
},


{

	    0,  7600,  6740,   363, -1898,  2344,  5059,  -129, -8092, -8863, -1489,  4655,  2933, -1677,  -445,  5987, 
	 8204,  1549, -6773, -7333, -1245,  1981, -1707, -5274, -1178,  7118,  9408,  2857, -4065, -3444,  1333,  1155, 
	-5104, -8574, -3054,  5745,  7738,  2170, -1921,  1052,  5300,  2399, -5972, -9706, -4195,  3299,  3847,  -887, 
	-1742,  4127,  8702,  4471, -4540, -7937, -3102,  1712,  -411, -5150, -3497,  4687,  9751,  5458, -2378, -4120, 
	  360,  2188, -3088, -8591, -5762,  3193,  7916,  4009, -1360,  -184,  4835,  4445, -3305, -9538, -6609,  1322, 
	 4241,   218, -2485,  2028,  8254,  6888, -1739, -7665, -4855,   876,   706, -4379, -5217,  1865,  9071,  7611, 
	 -163, -4197,  -820,  2626,  -983, -7703, -7821,   222,  7188,  5603,  -274, -1132,  3807,  5799,  -411, -8368, 
	-8431, -1067,  3981,  1412, -2615,   -14,  6965,  8536,  1319, -6489, -6223,  -421,  1439, -3147, -6177, -1012, 
	 7444,  9039,  2332, -3588, -1966,  2457,   931, -6065, -9015, -2836,  5586,  6689,  1188, -1615,  2432,  6352, 
	 2367, -6331, -9417, -3591,  3026,  2450, -2168, -1738,  5039,  9246,  4288, -4499, -6974, -1993,  1652, -1692, 
	-6325, -3615,  5058,  9547,  4803, -2303, -2839,  1768,  2411, -3921, -9227, -5633,  3255,  7060,  2807, -1543, 
	  963,  6107,  4720, -3663, -9423, -5931,  1440,  3107, -1278, -2936,  2751,  8965,  6830, -1890, -6935, -3593, 
	 1295,  -274, -5716, -5654,  2190,  9049,  6934,  -459, -3238,   728,  3298, -1566, -8471, -7847,   439,  6597, 
	 4321,  -917,  -346,  5173,  6397,  -678, -8428, -7782,  -612,  3215,  -146, -3494,   407,  7763,  8653,  1054, 
	-6044, -4957,   422,   872, -4505, -6931,  -825,  7581,  8440,  1741, -3030,  -440,  3527,   693, -6868, -9227, 
	-2546,  5289,  5469,   167, -1283,  3745,  7246,  2281, -6528, -8887, -2888,  2685,   994, -3402, -1699,  5819, 
	 9556,  3996, -4345, -5834,  -827,  1561, -2925, -7341, -3644,  5298,  9101,  4020, -2182, -1490,  3136,  2584, 
	-4650, -9628, -5361,  3238,  6027,  1527, -1699,  2077,  7224,  4880, -3929, -9073, -5095,  1531,  1902, -2746, 
	-3321,  3398,  9448,  6598, -1994, -6033, -2237,  1694, -1237, -6905, -5953,  2457,  8796,  6078,  -751, -2202, 
	 2258,  3896, -2103, -9019, -7671,   650,  5843,  2927, -1547,   436,  6405,  6838,  -926, -8276, -6933,  -133, 
	 2376, -1697, -4296,   809,  8361,  8550,   758, -5451, -3561,  1266,   294, -5747, -7510,  -621,  7525,  7625, 
	 1097, -2407,  1096,  4515,   447, -7495, -9208, -2190,  4864,  4111,  -866,  -927,  4959,  7959,  2140, -6560, 
	-8129, -2108,  2286,  -483, -4556, -1629,  6447,  9623,  3601, -4088, -4548,   370,  1443, -4076, -8176, -3587, 
	 5405,  8424,  3129, -2015,  -112,  4430,  2700, -5253, -9786, -4951,  3145,  4845,   202, -1825,  3130,  8160, 
	 4920, -4092, -8490, -4126,  1594,   655, -4149, -3632,  3952,  9690,  6196, -2056, -4982,  -821,  2061, -2160, 
	-7920, -6104,  2660,  8322,  5064, -1036, -1122,  3733,  4403, -2580, -9339, -7302,   850,  4946,  1455, -2148, 
	 1198,  7473,  7108, -1148, -7916, -5904,   359,  1486, -3208, -4995,  1184,  8746,  8230,   439, -4726, -2076, 
	 2087,  -282, -6839, -7903,  -404,  7280,  6615,   417, -1732,  2600,  5395,   198, -7928, -8953, -1771,  4322, 
	 2650, -1887,  -560,  6042,  8473,  1947, -6427, -7166, -1263,  1841, -1942, -5600, -1524,  6909,  9446,  3109, 
	-3735, -3149,  1564,  1300, -5116, -8802, -3440,  5375,  7533,  2152, -1808,  1266,  5615,  2755, -5722, -9694, 
	-4410,  2980,  3543, -1135, -1914,  4097,  8889,  4838, -4156, -7694, -3048,  1628,  -601, -5448, -3859,  4401, 
	 9686,  5635, -2071, -3811,   623,  2387, -3018, -8734, -6103,  2798,  7639,  3916, -1306,   -20,  5113,  4807, 
	-2988, -9421, -6744,  1035,  3930,   -57, -2706,  1920,  8351,  7201, -1342, -7357, -4723,   853,   569, -4634, 
	-5575,  1523,  8908,  7699,   101, -3890,  -535,  2866,  -838, -7753, -8099,  -173,  6853,  5436,  -285, -1022, 
	 4037,  6144,   -50, -8157, -8470, -1302,  3678,  1122, -2871,  -191,  6969,  8773,  1704, -6134, -6020,  -380, 
	 1360, -3349, -6507, -1386,  7193,  9028,  2534, -3297, -1671,  2726,  1135, -6023, -9207, -3204,  5213,  6452, 
	 1112, -1567,  2605,  6662,  2748, -6040, -9356, -3754,  2748,  2156, -2447, -1968,  4954,  9393,  4634, -4114, 
	-6706, -1885,  1632, -1836, -6610, -3996,  4735,  9436,  4927, -2043, -2546,  2054,  2663, -3794, -9326, -5949, 
	 2867,  6764,  2664, -1554,  1074,  6366,  5095, -3315, -9264, -6012,  1203,  2822, -1568, -3204,  2586,  9015, 
	 7111, -1503, -6615, -3420,  1337,  -352, -5945, -6019,  1819,  8843,  6970,  -247, -2960,  1019,  3582, -1367, 
	-8470, -8089,    62,  6257,  4116,  -988,  -300,  5369,  6743,  -294, -8180, -7769,  -792,  2950,  -435, -3789, 
	  175,  7715,  8852,  1416, -5690, -4721,   525,   856, -4669, -7255, -1220,  7294,  8381,  1886, -2782,  -156, 
	 3827,   952, -6773, -9381, -2887,  4923,  5208,    35, -1297,  3873,  7543,  2676, -6207, -8780, -2998,  2456, 
	  718, -3705, -1981,  5680,  9659,  4310, -3976, -5547,  -665,  1608, -3015, -7609, -4035,  4949,  8947,  4089, 
	-1975, -1224,  3438,  2882, -4469, -9682, -5642,  2869,  5721,  1339, -1775,  2132,  7457,  5258, -3555, -8874, 
	-5123,  1350,  1649, -3044, -3632,  3179,  9449,  6841, -1632, -5709, -2023,  1799, -1256, -7101, -6315,  2067, 
	 8555,  6061,  -599, -1965,  2549,  4216, -1852, -8970, -7872,   301,  5506,  2689, -1680,   422,  6563,  7175, 
	 -527, -7998, -6870,  -253,  2157, -1979, -4618,   528,  8263,  8706,  1088, -5107, -3303,  1425,   342, -5865, 
	-7819, -1023,  7211,  7519,  1183, -2208,  1363,  4838,   752, -7348, -9315, -2493,  4514,  3832, -1050, -1009, 
	 5037,  8235,  2538, -6216, -7979, -2156,  2112,  -733, -4874, -1951,  6257,  9679,  3875, -3740,     0,     0, 
	
},


{

	    0,  7796,  6930,   253, -2523,  1218,  3731, -1153, -8284, -7916,   511,  7182,  5157,  -617, -1115,  3577, 
	 4669, -2015, -9133, -7544,   978,  6105,  3078, -1399,   407,  5714,  5282, -2779, -9418, -6708,  1357,  4626, 
	  825, -2040,  1945,  7496,  5543, -3385, -9116, -5470,  1616,  2834, -1461, -2504,  3399,  8811,  5443, -3784, 
	-8248, -3912,  1728,   836, -3635, -2766,  4673,  9579,  5001, -3936, -6858, -2140,  1682, -1243, -5566, -2814, 
	 5680,  9752,  4254, -3821, -5036,  -269,  1476, -3273, -7136, -2656,  6347,  9321,  3261, -3434, -2890,  1586, 
	 1125, -5123, -8247, -2313,  6623,  8313,  2093, -2796,  -551,  3305,   655, -6678, -8839, -1817,  6480,  6793, 
	  832, -1935,  1831,  4785,   100, -7835, -8875, -1217,  5918,  4856,  -437,  -907,  4111,  5936,  -495, -8512, 
	-8364,  -557,  4964,  2624, -1634,   228,  6145,  6694, -1081, -8665, -7339,   105,  3671,   237, -2680,  1395, 
	 7806,  7018, -1608, -8278, -5871,   721,  2113, -2157, -3513,  2514,  8987,  6897, -2033, -7365, -4056,  1244, 
	  386, -4409, -4085,  3509,  9615,  6348, -2314, -5983, -2010,  1637, -1402, -6381, -4372,  4308,  9647,  5414, 
	-2423, -4209,   134,  1874, -3141, -7948, -4361,  4849,  9080,  4163, -2344, -2155,  2245,  1943, -4715, -9016, 
	-4065,  5087,  7948,  2681, -2071,    57,  4189,  1843, -6019, -9520, -3514,  4996,  6320,  1066, -1616,  2286, 
	 5848,  1589, -6970, -9435, -2758,  4571,  4296,  -575, -1009,  4395,  7123,  1208, -7494, -8765, -1850,  3829, 
	 2002, -2140,  -288,  6248,  7938,   735, -7554, -7556,  -863,  2810,  -419, -3532,   498,  7728,  8250,   212, 
	-7138, -5887,   138,  1572, -2820, -4664,  1293,  8739,  8045,  -314, -6261, -3862,  1082,   191, -5045, -5473, 
	 2038,  9212,  7345,  -800, -4971, -1613,  1908, -1247, -6962, -5915,  2674,  9115,  6199, -1199, -3346,   721, 
	 2565, -2648, -8447, -5972,  3149,  8448,  4686, -1482, -1484,  2994,  3013, -3917, -9407, -5649,  3422,  7250, 
	 2906, -1622,   505,  5065,  3232, -4971, -9787, -4980,  3462,  5591,   975, -1609,  2493,  6807,  3217, -5734, 
	-9559, -4017,  3256,  3572,  -986, -1439,  4355,  8115,  2979, -6144, -8737, -2827,  2809,  1316, -2851, -1129, 
	 5971,  8909,  2544, -6171, -7377, -1495,  2140, -1034, -4505,  -705,  7236,  9145,  1954, -5797, -5559,  -110, 
	 1289, -3337, -5852,  -197,  8063,  8814,  1257, -5042, -3400,  1238,   306, -5444, -6809,   346,  8395,  7939, 
	  509, -3941, -1036,  2462,  -743, -7224, -7323,   882,  8204,  6581,  -233, -2557,  1390,  3487, -1791, -8564, 
	-7374,  1363,  7495,  4829,  -917,  -976,  3724,  4254, -2760, -9378, -6962,  1747,  6306,  2796, -1490,   706, 
	 5822,  4721, -3584, -9611, -6127,  1995,  4706,   610, -1918,  2383,  7554,  4868, -4201, -9249, -4924,  2083, 
	 2791, -1591, -2174,  3947,  8812,  4697, -4557, -8311, -3442,  1997,   677, -3669, -2248,  5295,  9521,  4228, 
	-4618, -6854, -1775,  1735, -1502, -5496, -2138,  6334,  9638,  3504, -4374, -4963,   -34,  1312, -3615, -6962, 
	-1866,  6993,  9158,  2581, -3825, -2759,  1671,   754, -5523, -7979, -1456,  7219,  8113,  1526, -2999,  -378, 
	 3233,   100, -7106, -8488,  -948,  6991,  6570,   416, -1941,  2035,  4555,  -604, -8261, -8466,  -386,  6313, 
	 4628,  -675,  -717,  4327,  5561, -1301, -8910, -7921,   179,  5221,  2409, -1675,   598,  6355,  6194, -1942, 
	-9011, -6889,   703,  3776,    52, -2521,  1920,  7993,  6423, -2469, -8547, -5447,  1143,  2064, -2294, -3162, 
	 3161,  9138,  6243, -2840, -7546, -3686,  1462,   189, -4487, -3563,  4236,  9717,  5675, -3018, -6065, -1720, 
	 1638, -1733, -6388, -3709,  5067,  9695,  4766, -2980, -4193,   322,  1658, -3577, -7880, -3597,  5594,  9071, 
	 3581, -2720, -2045,  2314,  1521, -5230, -8876, -3246,  5771,  7884,  2203, -2243,   250,  4131,  1243, -6578, 
	-9316, -2693,  5578,  6208,   725, -1577,  2546,  5664,   848, -7534, -9176, -1985,  5015,  4147,  -756,  -763, 
	 4700,  6820,   371, -8032, -8469, -1176,  4110,  1830, -2146,   151,  6577,  7534,  -147, -8028, -7245,  -326, 
	 2913,  -601, -3358,  1101,  8056,  7767,  -657, -7521, -5581,   499,  1493, -2992, -4322,  2021,  9044,  7513, 
	-1118, -6530, -3584,  1244,   -61, -5195, -4978,  2844,  9474,  6797, -1487, -5116, -1384,  1860, -1654, -7072, 
	-5298,  3508,  9317,  5671, -1731, -3359,   882,  2308, -3182, -8511, -5271,  3960,  8579,  4212, -1823, -1366, 
	 3072,  2563, -4546, -9419, -4906,  4158,  7304,  2519, -1750,   741,  5052,  2615, -5651, -9740, -4243,  4079, 
	 5568,   702, -1517,  2828,  6699,  2470, -6420, -9459, -3328,  3717,  3477, -1123, -1133,  4765,  7915,  2148, 
	-6795, -8594, -2235,  3085,  1160, -2841,  -629,  6427,  8628,  1682, -6745, -7198, -1035,  2217, -1239, -4346, 
	  -42,  7706,  8799,  1113, -6264, -5359,   185,  1163, -3570, -5547,   586,  8517,  8423,   491, -5369, -3198, 
	 1347,   -11, -5686, -6377,  1203,  8805,  7530,  -136, -4113,  -844,  2376, -1233, -7458, -6790,  1757,  8544, 
	 6181,  -714, -2569,  1551,  3210, -2418, -8772, -6769,  2203,  7745,  4465, -1204,  -826,  3841,  3801, -3485, 
	-9545, -6325,  2498,  6453,  2494, -1566,  1003,  5882,  4119, -4361, -9729, -5497,  2613,  4744,   393, -1775, 
	 2806,  7550,  4153, -4981, -9308, -4342,  2529,  2722, -1704, -1823,  4466,  8741,  3911, -5291, -8307, -2944, 
	 2244,   510, -3669, -1706,  5875,  9386,  3422, -5263, -6790, -1398,  1769, -1753, -5378, -1444,  6938,  9446, 
	 2727, -4886, -4850,   198,  1131, -3928, -6728, -1058,  7581,  8921,  1882, -4177, -2606,  1739,   371, -5878, 
	-7642,  -585,  7756,  7847,   951, -3173,  -200,  3130,  -460, -7475, -8069,   -71,  7443,  6295,     1, -1928, 
	 2222,  4285, -1306, -8621, -7988,   444,  6654,  4363,  -902,  -519,  4507,  5138, -2100, -9237,     0,     0, 
	
},


{

	    0,  8007,  7084,   -10, -3392,   -90,  2513, -1609, -7508, -5930,  3084,  9303,  5799, -1988, -4221,  -180, 
	 1772, -2722, -7109, -3353,  5804,  9627,  3735, -4099, -4792,   -32,  1296, -3283, -6038,  -611,  7846,  8910, 
	 1089, -6062, -4907,   460,  1128, -3345, -4519,  1962,  8988,  7220, -1847, -7581, -4418,  1316,  1229, -3037, 
	-2815,  4076,  9133,  4752, -4729, -8406, -3266,  2468,  1485, -2538, -1180,  5527,  8312,  1800, -7198, -8352, 
	-1500,  3766,  1730, -2042,   177,  6219,  6682, -1282, -8949, -7356,   733,  4999,  1788, -1709,  1124,  6171, 
	 4495, -4126, -9754, -5475,  3188,  5930,  1505, -1643,  1622,  5504,  2057, -6413, -9511, -2892,  5562,  6335, 
	  786, -1861,  1725,  4417,  -315, -7898, -8252,   111,  7537,  6049,  -380, -2305,  1559,  3141, -2345, -8457, 
	-6140,  3182,  8826,  4996, -1906, -2838,  1294,  1907, -3827, -8091, -3442,  5955,  9216,  3210, -3620, -3281, 
	 1105,   899, -4663, -6925,  -498,  8097,  8607,   842, -5288, -3440,  1136,   229, -4859, -5177,  2337,  9355, 
	 7029, -1859, -6644, -3153,  1468,   -80, -4516, -3126,  4738,  9593,  4639, -4579, -7434, -2328,  2100,   -91, 
	-3807, -1058,  6453,  8808,  1707, -6973, -7466,  -954,  2944,    65, -2946,   761,  7340,  7126, -1423, -8726, 
	-6640,   873,  3841,   222, -2131,  2143,  7373,  4786, -4383, -9593, -4972,  2962,  4589,   208, -1523,  2988, 
	 6646,  2100, -6823, -9437, -2599,  5056,  4975,  -106, -1209,  3300,  5348,  -593, -8469, -8256,   229,  6860, 
	 4822,  -789, -1194,  3170,  3725, -2972, -9154, -6177,  3192,  8094,  4021, -1816, -1399,  2758,  2040, -4791, 
	-8845, -3446,  5931,  8533,  2561, -3079, -1681,  2251,   531, -5888, -7630,  -392,  8107,  8046,   540, -4393, 
	-1861,  1832,  -629, -6228, -5716,  2619,  9444,  6623, -1843, -5527, -1771,  1635, -1351, -5876, -3385,  5237, 
	 9772,  4384, -4313, -6247, -1281,  1725, -1646, -4996,  -952,  7173,  9051,  1561, -6554, -6352,  -335,  2082, 
	-1600, -3808,  1277,  8236,  7374, -1523, -8252, -5709,  1031,  2604, -1369, -2544,  3060,  8362,  4958, -4502, 
	-9149, -4300,  2690,  3130, -1130, -1416,  4240,  7610,  2110, -7024, -9085, -2210,  4433,  3468, -1043,  -576, 
	 4767,  6153,  -819, -8784, -8018,   360,  6003,  3436, -1228,   -92,  4695,  4241, -3484, -9582, -6035,  3123, 
	 7134,  2899, -1727,    53,  4166,  2163, -5585, -9341, -3355,  5742,  7597,  1801, -2492,   -42,  3373,   199, 
	-6925, -8124,  -287,  7883,  7238,   184, -3404,  -221,  2527, -1420, -7411, -6110,  2810,  9256,  6009, -1810, 
	-4271,  -312,  1812, -2546, -7077, -3578,  5567,  9663,  3985, -3951, -4886,  -158,  1357, -3131, -6068,  -858, 
	 7668,  9029,  1358, -5963, -5041,   340,  1207, -3219, -4600,  1716,  8883,  7411, -1584, -7546, -4592,  1210, 
	 1325, -2939, -2933,  3852,  9107,  4996, -4493, -8441, -3474,  2386,  1597, -2468, -1321,  5341,  8364,  2075, 
	-7018, -8463, -1722,  3717,  1859, -1997,    23,  6082,  6803, -1002, -8837, -7536,   510,  4994,  1931, -1688, 
	  969,  6088,  4669, -3868, -9724, -5709,  2986,  5976,  1660, -1644,  1474,  5474,  2265, -6197, -9568, -3161, 
	 5401,  6437,   946, -1885,  1588,  4434,   -93, -7743, -8387,  -172,  7437,  6205,  -223, -2354,  1436,  3198, 
	-2129, -8373, -6340,  2914,  8799,  5199, -1764, -2915,  1185,  1993, -3634, -8080, -3690,  5726,  9269,  3447, 
	-3511, -3386,  1011,  1005, -4502, -6984,  -767,  7929,  8739,  1094, -5221, -3575,  1058,   347, -4737, -5292, 
	 2073,  9264,  7230, -1614, -6632, -3317,  1408,    44, -4437, -3281,  4501,  9586,  4891, -4365, -7486, -2513, 
	 2063,    37, -3769, -1240,  6263,  8882,  1988, -6811, -7584, -1148,  2936,   196, -2940,   571,  7208,  7272, 
	-1141, -8633, -6821,   682,  3869,   353, -2154,  1959,  7305,  4988, -4123, -9581, -5201,  2793,  4657,   339, 
	-1570,  2823,  6642,  2337, -6610, -9511, -2863,  4927,  5087,    19, -1278,  3159,  5400,  -343, -8322, -8410, 
	  -43,  6787,  4976,  -673, -1281,  3057,  3822, -2736, -9084, -6394,  2937,  8089,  4212, -1717, -1501,  2672, 
	 2169, -4581, -8853, -3709,  5717,  8601,  2779, -3009, -1800,  2192,   679, -5723, -7713,  -674,  7955,  8187, 
	  768, -4360, -1996,  1796,  -473, -6115, -5862,  2346,  9370,  6829, -1627, -5545, -1922,  1622, -1199, -5818, 
	-3576,  4995,  9782,  4637, -4126, -6319, -1442,  1734, -1503, -4989, -1168,  6983,  9144,  1841, -6416, -6477, 
	 -498,  2115, -1469, -3843,  1056,  8112,  7541, -1243, -8181, -5888,   879,  2663, -1253, -2613,  2852,  8311, 
	 5182, -4250, -9159, -4521,  2560,  3219, -1025, -1510,  4060,  7631,  2368, -6819, -9174, -2457,  4339,  3588, 
	 -954,  -685,  4624,  6237,  -551, -8648, -8181,   108,  5959,  3586, -1157,  -212,  4593,  4375, -3231, -9528, 
	-6262,  2888,  7151,  3074, -1675,   -74,  4104,  2331, -5368, -9372, -3625,  5549,  7680,  1993, -2467,  -171, 
	 3348,   385, -6760, -8232,  -571,  7751,  7386,   381, -3408,  -351,  2534, -1234, -7308, -6283,  2534,  9200, 
	 6215, -1624, -4315,  -444,  1846, -2372, -7038, -3796,  5326,  9691,  4233, -3798, -4973,  -288,  1412, -2976, 
	-6089, -1100,  7483,  9139,  1628, -5856, -5174,   216,  1281, -3088, -4672,  1471,  8770,  7594, -1316, -7500, 
	-4765,  1099,  1417, -2836, -3043,  3626,  9073,  5236, -4253, -8467, -3680,  2297,  1706, -2393, -1460,  5151, 
	 8408,  2348, -6829, -8565, -1949,  3662,  1985, -1947,  -128,  5940,  6916,  -720, -8718, -7707,   283,  4982, 
	 2074, -1662,   816,  5999,  4836, -3605, -9687, -5939,  2778,  6016,  1816, -1639,  1326,  5437,  2468, -5975, 
	-9616, -3430,  5234,  6533,  1109, -1903,  1451,  4444,   125, -7580, -8515,  -454,  7328,  6357,   -61, -2399, 
	 1311,  3247, -1912, -8280, -6536,  2643,  8763,  5399, -1618, -2988,  1073,  2073, -3437, -8061,     0,     0, 
	
},


{

	    0,  8225,  7176,  -450, -4468, -1408,  1717, -1186, -5714, -3409,  5114,  9636,  3936, -5438, -7704, -1899, 
	 2928,  1056, -2335,   109,  6093,  6323, -1806, -9294, -7044,  1960,  6807,  3238, -1649,  -601,  3274,  1797, 
	-5204, -8452, -2113,  7233,  8713,  1414, -4935, -3520,   998,   523, -4032, -4176,  2978,  9182,  5818, -3901, 
	-8693, -3990,  2728,  3021, -1036, -1129,  4088,  6432,   279, -8202, -8505,    32,  7153,  5347,  -806, -2227, 
	 1521,  2442, -3074, -7889, -3935,  5615,  9602,  3536, -4609, -5437,  -404,  1648, -1998, -4162,   935,  7997, 
	 7192, -1920, -8925, -6091,  1762,  4560,   786, -1646,  1969,  5754,  2029, -6515, -9289, -2111,  6704,  7217, 
	  699, -3236,  -544,  2296, -1083, -6612, -5216,  3594,  9719,  5622, -3529, -6893, -2296,  2033,   105, -3367, 
	 -733,  6246,  7869,   231, -8360, -7909,   163,  5457,  2878, -1366,    34,  4386,  3203, -4464, -9292, -4170, 
	 5520,  8588,  2655, -3490, -2629,  1382,   494, -4803, -5775,  1448,  9047,  7384, -1845, -7680, -4414,  1621, 
	 1980, -1906, -1792,  4174,  7756,  2254, -7081, -9193, -1849,  5585,  4945,  -332, -1447,  2520,  3641, -2335, 
	-8515, -5864,  3762,  9266,  4790, -2951, -4441,  -173,  1435, -2714, -5543,  -525,  7679,  8576,   212, -7685, 
	-6457,   470,  3363,    16, -2101,  2070,  6871,  3870, -5261, -9763, -3995,  4922,  6696,  1312, -2265,   420, 
	 3282,  -422, -7063, -6958,  1673,  9156,  6808, -1688, -5727, -2147,  1609,  -641, -4551, -2050,  5805,  9036, 
	 2357, -6908, -8145, -1262,  4059,  2127, -1612,   228,  5341,  4856, -3151, -9541, -5976,  3559,  7886,  3339, 
	-2304, -1620,  2180,  1005, -5144, -7304,  -457,  8272,  8428,   120, -6304, -4267,   991,  1126, -2940, -2920, 
	 3688,  8700,  4294, -5455, -9241, -3332,  3969,  4131,  -399, -1095,  3380,  5079, -1046, -8556, -7522,  1683, 
	 8347,  5464, -1559, -3310,   491,  1751, -3026, -6851, -2336,  6736,  9426,  2228, -6090, -6234,  -332,  2341, 
	 -939, -3016,  1620,  7616,  5756, -3523, -9588, -5456,  3102,  5746,  1369, -1714,  1264,  4509,   763, -6945, 
	-8417,  -449,  8013,  7392,  -133, -4416, -1548,  1713, -1003, -5670, -3705,  4761,  9662,  4341, -5110, -7775, 
	-2175,  2830,  1170, -2324,  -111,  5938,  6541, -1381, -9141, -7340,  1578,  6746,  3445, -1540,  -709,  3229, 
	 2026, -4935, -8539, -2539,  6929,  8853,  1781, -4781, -3651,   897,   642, -3926, -4372,  2620,  9104,  6170, 
	-3499, -8668, -4285,  2526,  3093,  -942, -1261,  3901,  6544,   676, -7961, -8719,  -394,  6987,  5538,  -601, 
	-2264,  1419,  2569, -2807, -7872, -4304,  5242,  9644,  3915, -4349, -5523,  -583,  1677, -1864, -4251,   610, 
	 7832,  7460, -1477, -8792, -6363,  1467,  4558,   932, -1674,  1789,  5767,  2363, -6209, -9404, -2544,  6434, 
	 7356,   977, -3182,  -666,  2319,  -854, -6512, -5494,  3187,  9654,  5973, -3177, -6899, -2522,  1957,   225, 
	-3359,  -988,  6022,  8034,   673, -8128, -8125,  -200,  5359,  3037, -1291,  -102,  4319,  3447, -4128, -9300, 
	-4570,  5162,  8643,  2972, -3331, -2730,  1311,   651, -4651, -5953,  1047,  8881,  7671, -1429, -7586, -4645, 
	 1442,  2049, -1824, -1956,  3928,  7815,  2657, -6762, -9322, -2247,  5380,  5077,  -168, -1504,  2406,  3780, 
	-2012, -8422, -6196,  3345,  9219,  5108, -2689, -4488,  -312,  1496, -2546, -5613,  -881,  7432,  8773,   655, 
	-7486, -6656,   204,  3350,   138, -2160,  1842,  6835,  4201, -4887, -9787, -4386,  4617,  6766,  1542, -2224, 
	  297,  3318,  -150, -6895, -7198,  1233,  9003,  7088, -1342, -5687, -2324,  1564,  -497, -4529, -2333,  5510, 
	 9128,  2789, -6609, -8278, -1586,  3946,  2252, -1569,    54,  5233,  5091, -2761, -9459, -6327,  3173,  7867, 
	 3598, -2160, -1713,  2127,  1199, -4934, -7437,  -882,  8023,  8636,   521, -6161, -4440,   847,  1210, -2854, 
	-3104,  3380,  8687,  4677, -5079, -9280, -3681,  3750,  4219,  -273, -1185,  3234,  5208,  -680, -8379, -7795, 
	 1247,  8224,  5714, -1317, -3338,   376,  1845, -2808, -6881, -2707,  6414,  9538,  2646, -5842, -6364,  -556, 
	 2337,  -822, -3094,  1341,  7513,  6059, -3101, -9521, -5791,  2787,  5764,  1552, -1702,  1120,  4537,  1071, 
	-6701, -8593,  -895,  7785,  7593,   188, -4354, -1689,  1702,  -819, -5613, -3991,  4399,  9667,  4738, -4768, 
	-7829, -2450,  2724,  1281, -2303,  -325,  5772,  6745,  -953, -8970, -7618,  1190,  6669,  3647, -1425,  -815, 
	 3175,  2248, -4659, -8607, -2959,  6609,  8975,  2146, -4613, -3776,   789,   756, -3811, -4558,  2258,  9008, 
	 6508, -3087, -8626, -4573,  2315,  3158,  -843, -1388,  3707,  6641,  1070, -7702, -8915,  -823,  6805,  5720, 
	 -390, -2295,  1313,  2688, -2535, -7840, -4659,  4858,  9665,  4287, -4076, -5596,  -764,  1698, -1728, -4331, 
	  287,  7651,  7711, -1034, -8642, -6624,  1165,  4545,  1077, -1697,  1607,  5766,  2688, -5889, -9496, -2971, 
	 6150,  7479,  1256, -3117,  -787,  2333,  -625, -6401, -5762,  2774,  9568,  6312, -2819, -6888, -2742,  1873, 
	  342, -3345, -1241,  5787,  8181,  1113, -7877, -8322,  -566,  5246,  3190, -1211,  -234,  4243,  3680, -3787, 
	-9286, -4961,  4793,  8680,  3286, -3159, -2826,  1234,   802, -4490, -6115,   645,  8696,  7943, -1010, -7475, 
	-4867,  1257,  2111, -1739, -2112,  3676,  7857,  3053, -6430, -9430, -2642,  5162,  5199,     2, -1557,  2287, 
	 3908, -1687, -8313, -6514,  2921,  9153,  5417, -2418, -4523,  -454,  1550, -2376, -5671, -1234,  7171,  8952, 
	 1098, -7269, -6842,   -65,  3328,   261, -2211,  1612,  6784,  4521, -4505, -9790, -4771,  4300,  6822,  1772, 
	-2177,   174,  3343,   122, -6715, -7419,   791,  8830,  7354,  -990, -5635, -2495,  1513,  -354, -4497, -2605, 
	 5204,  9200,  3215, -6297, -8391, -1913,  3821,  2372, -1521,  -117,  5114,  5314, -2367, -9357,     0,     0, 
	
},


{

	    0,  8808, -6104, -2775,  5659, -2043,  -161,    92, -2737,  5649, -1292, -7369,  7878,  2098, -9316,  4589, 
	 4072, -5420,  1342,   358,  -403,  3389, -5369,  -312,  8313, -6565, -4096,  9384, -2901, -5129,  4957,  -671, 
	 -511,   775, -3955,  4819,  1963, -8885,  4931,  5896, -9012,  1124,  5905, -4310,    57,   635, -1197,  4397, 
	-4008, -3580,  9047, -3050, -7415,  8227,   654, -6377,  3526,   477,  -743,  1659, -4678,  2959,  5086, -8783, 
	 1014,  8578, -7071, -2349,  6540, -2649,  -916,   854, -2136,  4764, -1712, -6398,  8100,  1084, -9332,  5607, 
	 3881, -6400,  1733,  1258,  -978,  2606, -4636,   321,  7450, -7023, -3139,  9646, -3909, -5186,  5979,  -821, 
	-1503,  1129, -3038,  4278,  1155, -8179,  5595,  5056, -9506,  2064,  6206, -5313,   -39,  1658, -1311,  3397, 
	-3690, -2647,  8540, -3883, -6738,  8921,  -162, -6905,  4451,   816, -1738,  1523, -3654,  2886,  4079, -8505, 
	 1964,  8107, -7925, -1703,  7263, -3443, -1480,  1762, -1761,  3780, -1889, -5380,  8068,    71, -9094,  6571, 
	 3447, -7276,  2346,  2010, -1747,  2012, -3746,   734,  6477, -7236, -2125,  9654, -4926, -4986,  6956, -1219, 
	-2400,  1710, -2260,  3537,   529, -7310,  6044,  4097, -9759,  3075,  6255, -6334,   119,  2647, -1671,  2482, 
	-3142, -1843,  7828, -4539, -5893,  9407, -1106, -7200,  5455,   905, -2762,  1643, -2656,  2562,  3147, -7993, 
	 2790,  7425, -8613,  -883,  7784, -4371, -1812,  2758, -1631,  2757, -1807, -4374,  7782,  -877, -8616,  7421, 
	 2796, -7994,  3144,  2565, -2658,  1642, -2759,   902,  5457, -7197, -1112,  9408, -5888, -4544,  7828, -1839, 
	-3146,  2483, -1672,  2645,   123, -6337,  6251,  3081, -9759,  4091,  6049, -7309,   525,  3540, -2259,  1710, 
	-2396, -1224,  6956, -4981, -4933,  9653, -2119, -7241,  6475,   738, -3749,  2011, -1746,  2007,  2349, -7274, 
	 3441,  6576, -9093,    65,  8070, -5377, -1893,  3781, -1759,  1760, -1477, -3446,  7262, -1697, -7930,  8103, 
	 1970, -8508,  4075,  2890, -3656,  1522, -1738,   813,  4453, -6904,  -168,  8923, -6733, -3887,  8540, -2641, 
	-3693,  3398, -1310,  1656,   -36, -5316,  6203,  2070, -9507,  5050,  5600, -8178,  1151,  4280, -3036,  1128, 
	-1501,  -824,  5979, -5180, -3914,  9646, -3133, -7027,  7448,   326, -4638,  2606,  -978,  1256,  1735, -6398, 
	 3876,  5612, -9332,  1077,  8103, -6395, -1718,  4765, -2135,   852,  -914, -2653,  6539, -2344, -7076,  8575, 
	 1020, -8785,  5082,  2963, -4677,  1657,  -743,   474,  3528, -6375,   649,  8230, -7409, -3058,  9047, -3577, 
	-4012,  4397, -1197,   633,    59, -4313,  5902,  1129, -9015,  5891,  4937, -8883,  1958,  4822, -3956,   773, 
	 -509,  -672,  4958, -5124, -2905,  9384, -4089, -6571,  8311,  -307, -5373,  3388,  -401,   356,  1344, -5420, 
	 4068,  4594, -9316,  2092,  7881, -7365, -1297,  5650, -2737,    90,  -159, -2045,  5659, -2770, -6109,  8806, 
	    6, -8810,  6101,  2781, -5661,  2040,   162,   -93,  2739, -5648,  1288,  7371, -7873, -2105,  9318, -4585, 
	-4077,  5419, -1339,  -359,   406, -3391,  5368,   317, -8314,  6561,  4101, -9383,  2895,  5132, -4957,   668, 
	  513,  -776,  3956, -4817, -1968,  8885, -4925, -5902,  9011, -1119, -5907,  4309,   -54,  -636,  1200, -4398, 
	 4004,  3585, -9045,  3045,  7418, -8224,  -659,  6380, -3523,  -480,   746, -1661,  4676, -2954, -5089,  8782, 
	-1008, -8580,  7068,  2354, -6540,  2647,   919,  -855,  2138, -4762,  1708,  6402, -8098, -1089,  9335, -5602, 
	-3887,  6399, -1729, -1261,   980, -2608,  4633,  -317, -7451,  7018,  3146, -9646,  3904,  5189, -5977,   819, 
	 1504, -1131,  3038, -4276, -1159,  8179, -5589, -5062,  9504, -2058, -6209,  5312,    43, -1659,  1311, -3398, 
	 3688,  2650, -8539,  3876,  6743, -8918,   157,  6908, -4449,  -820,  1740, -1524,  3654, -2883, -4082,  8505, 
	-1958, -8110,  7923,  1710, -7264,  3440,  1482, -1764,  1761, -3779,  1884,  5382, -8066,   -78,  9097, -6568, 
	-3453,  7276, -2342, -2013,  1747, -2011,  3745,  -729, -6479,  7233,  2130, -9656,  4922,  4991, -6956,  1216, 
	 2401, -1712,  2259, -3536,  -532,  7312, -6040, -4102,  9759, -3070, -6260,  6333,  -115, -2648,  1672, -2483, 
	 3140,  1847, -7829,  4534,  5899, -9406,  1100,  7203, -5453,  -908,  2763, -1642,  2656, -2560, -3150,  7991, 
	-2785, -7430,  8611,   888, -7787,  4367,  1814, -2760,  1632, -2755,  1804,  4377, -7781,   870,  8620, -7418, 
	-2801,  7994, -3139, -2569,  2658, -1643,  2758,  -897, -5460,  7193,  1119, -9409,  5884,  4550, -7827,  1836, 
	 3148, -2484,  1671, -2642,  -126,  6338, -6246, -3087,  9760, -4085, -6054,  7308,  -520, -3541,  2260, -1708, 
	 2394,  1227, -6956,  4977,  4937, -9653,  2112,  7244, -6472,  -743,  3750, -2012,  1744, -2004, -2353,  7274, 
	-3435, -6581,  9090,   -59, -8074,  5373,  1896, -3781,  1759, -1760,  1473,  3448, -7261,  1692,  7933, -8099, 
	-1975,  8509, -4072, -2894,  3656, -1520,  1736,  -811, -4454,  6901,   174, -8926,  6729,  3894, -8541,  2638, 
	 3697, -3397,  1308, -1655,    34,  5317, -6200, -2075,  9507, -5044, -5604,  8176, -1145, -4282,  3037, -1126, 
	 1498,   828, -5979,  5177,  3920, -9646,  3128,  7030, -7446,  -331,  4639, -2604,   976, -1253, -1739,  6399, 
	-3871, -5617,  9329, -1070, -8106,  6393,  1722, -4766,  2135,  -850,   912,  2654, -6537,  2338,  7079, -8572, 
	-1027,  8788, -5077, -2968,  4678, -1655,   741,  -471, -3530,  6374,  -644, -8233,  7406,  3063, -9047,  3572, 
	 4015, -4398,  1195,  -632,   -61,  4314, -5898, -1134,  9015, -5885, -4943,  8883, -1952, -4825,  3954,  -772, 
	  508,   675, -4959,  5121,  2911, -9383,  4084,  6575, -8310,   301,  5375, -3386,   400,  -353, -1347,  5419, 
	-4064, -4599,  9314, -2086, -7886,  7363,  1303, -5651,  2735,   -87,   156,  2046, -5657,  2766,     0,     0, 
	
}
};

#endif
#endif  /* #if defined(_USE_FPGA_) */ 
#endif
