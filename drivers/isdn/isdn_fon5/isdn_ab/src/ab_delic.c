/*-------------------------------------------------------------------------------------*\u
\*-------------------------------------------------------------------------------------*/
#include <linux/param.h>
#include <linux/sched.h>
#include <linux/ubik2_ul.h>
#include <linux/string.h>  

#include "ab_cpu.h"


#if defined(_USE_DELIC_)

#include "pcmroute.h"

#include "bconsts.h"

#include "blk_priv.h"
#include "blk.h"

#include "critical.h"
#include "ab_timer.h"

#include "capidef.h"
#include "analogab.h"
#include "ab_debug.h"

#include "delic.h"
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"

#include "ab_delic.h"


#if defined(_USE_POTS_)
#error shall not be defined
#endif 

#define NO_DTMF 0

/*--- #define DBG_TRC(arg...)     CA_PRINTF(arg) ---*/
#define DBG_TRC(arg...)
/*-------------------------------------------------------------------------------------*\
 * channel testing 
\*-------------------------------------------------------------------------------------*/
static inline BOOL is_voip_chn( int chn )
{
    if (( chn >= VIRTUAL_SIP_BCHANNEL ) && ( chn < ( B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL )))
        return TRUE;
    return FALSE;
}
static inline BOOL is_isdn_chn( int chn )
{
    if (( chn >= 0  ) && ( chn < VIRTUAL_SIP_BCHANNEL ))
        return TRUE;
    return FALSE;
}
static inline BOOL is_valid_bchn( int chn )
{
    if ( is_isdn_chn( chn ) || is_voip_chn( chn ))
        return TRUE;
    return FALSE;
}
/* Byte 1...n: Status der slics, Byte 0: Anzahl der Slots */ 
static unsigned char SLIC_Error_[1 + MAX_SLOTS + MAX_ROUTING_SLOTS];  /* FIXME */ 
static unsigned char *SLIC_Error_slot = &SLIC_Error_[1];
static unsigned int NoSLICSlots = (unsigned int)(-1);
/* static int ringtoggle[MAX_SLOTS]; */

typedef struct 
{
    int slot;
    int conn_id;
    int dst_chn;
    int src_chn;
    int ct_idx;
    int is_initialized;
} slot_ctrl_t;

#define SLOT_CTRL_IS_INITIALIZED 1

slot_ctrl_t g_slot_ctrl[N_VALID_SLOTS];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline slot_ctrl_t *get_slot_ctrl( int slot )
{
#if !defined(NDEBUG)
    if ( _ASSERT( slot >= 0 && slot < N_VALID_SLOTS ))
        return NULL;
#endif
    return &g_slot_ctrl[slot];
}
/*-------------------------------------------------------------------------------------*\
 * if dst_chn receives from another channel (is routed) the slot_ctrl is returnde, 
 * otherwise NULL
\*-------------------------------------------------------------------------------------*/
static inline slot_ctrl_t *find_slot_ctrl( int dst_chn )
{
    unsigned slot;
    slot_ctrl_t *p_slot_ctrl;

    for ( slot=0; slot<N_VALID_SLOTS; slot++ )
    {
        p_slot_ctrl = get_slot_ctrl( slot );
        if ( _ASSERT( NULL != p_slot_ctrl ))
            return NULL;
#if !defined(NDEBUG)
        if ( _ASSERT( SLOT_CTRL_IS_INITIALIZED == p_slot_ctrl->is_initialized ))
            return NULL;
#endif
        if (( p_slot_ctrl->dst_chn == dst_chn ) && ( p_slot_ctrl->conn_id != CONN_ID_INVALID ))
            return p_slot_ctrl;
    }
    /* DBG( DID_TRC, ( "{%s} number of slots: %d" _LF_, __func__, slot )); */
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
 * connection ids must be stored in order to reference from chan to id and discard connection 
\*-------------------------------------------------------------------------------------*/
static void conn_init( void )
{
    unsigned slot;
    slot_ctrl_t *p_slot_ctrl;

    DBG( DID_INFO, ( "{%s} number of valid slots: %d" _LF_, __func__, N_VALID_SLOTS ));
    
    for ( slot=0; slot<N_VALID_SLOTS; slot++ )
    {
        p_slot_ctrl = get_slot_ctrl( slot );
        if ( _ASSERT( NULL != p_slot_ctrl ))
            return ;
        EnterCritical( );
        p_slot_ctrl->slot = slot;
        p_slot_ctrl->conn_id = CONN_ID_INVALID;
        p_slot_ctrl->src_chn = NO_CHAN;
        p_slot_ctrl->dst_chn = NO_CHAN;
        p_slot_ctrl->ct_idx = IDX_INVALID;
        p_slot_ctrl->is_initialized = SLOT_CTRL_IS_INITIALIZED;
        LeaveCritical( );
    }
}
/*-------------------------------------------------------------------------------------*\
 * returns old connection id || CONN_ID_INVALID if failed
\*-------------------------------------------------------------------------------------*/
static int conn_free( int slot )
{
    int conn_id;
    slot_ctrl_t *p_slot_ctrl;
    
    if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( slot ))))
        return CONN_ID_INVALID;

    conn_id = p_slot_ctrl->conn_id;
    if ( _ASSERT(( conn_id >= 0 && conn_id < N_CONN_ID ) || ( conn_id == CONN_ID_INVALID )))
        return CONN_ID_INVALID;
    if ( conn_id == CONN_ID_INVALID )
        return CONN_ID_INVALID;
    
    DBG( DID_INFO, ( "{%s} slot: %d released conn_id: %d" _LF_, __func__, slot, conn_id ));

    EnterCritical( );
    conn_id_free( conn_id );
    p_slot_ctrl->conn_id = CONN_ID_INVALID;
    p_slot_ctrl->src_chn = NO_CHAN;
    p_slot_ctrl->dst_chn = NO_CHAN;
    LeaveCritical( );

    return conn_id;
}
/*-------------------------------------------------------------------------------------*\
 * allocates conn_id for DELIC switch 
 * return: pointer to control struct or NULL if failed
\*-------------------------------------------------------------------------------------*/
static inline slot_ctrl_t *conn_alloc( int slot, int src_chn, int dst_chn )
{
    slot_ctrl_t *p_slot_ctrl;
    
#if !defined(NDEBUG) /* every channel only once as src and dest */ 
    unsigned int s;
    for ( s=0; s<N_VALID_SLOTS; s++ )
    {
        if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( s ))))
            return NULL;
        if ( s == slot ) /* possibly yet assigned on same slot, see below */ 
            continue ;
        if ( p_slot_ctrl->src_chn == src_chn || p_slot_ctrl->dst_chn == dst_chn )
        {
            DBG( DID_ERR, ( "{%s} (%d) one of chn %#x %#x is yet assigned for slot %d. Abort. " _LF_, 
                        __func__, slot, ( unsigned char ) src_chn, ( unsigned char ) dst_chn, s ));
            return NULL;
        }
    }
#endif
    if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( slot ))))
        return NULL;
    if ( p_slot_ctrl->src_chn != NO_CHAN && p_slot_ctrl->src_chn != CHAN_RESERVED )
    {   /* test for state of connection */ 
        if ( p_slot_ctrl->src_chn == src_chn && p_slot_ctrl->dst_chn == dst_chn )
        {
            DBG( DID_WARN, ( "{%s} (%d) same connection is yet assigned, " _LF_, __func__, slot ));
            return NULL;
        }
        /* bestehende ANDERE Verbindungen auf diesem slot implizit beenden */ 
        DBG( DID_ERR, ( "{%s} slot (%d) is yet assigned to connection: %#x -> %#x, release ..." _LF_, 
                    __func__, slot, p_slot_ctrl->src_chn, p_slot_ctrl->dst_chn ));
        if ( _ASSERT( CONN_ID_INVALID != p_slot_ctrl->conn_id ))
        {
            conn_free( slot );
            return NULL;
        }
        delic_cmd_disconn( p_slot_ctrl->conn_id );
        conn_free( slot );
    }
    EnterCritical( );
    if ( _ASSERT( CONN_ID_INVALID != ( p_slot_ctrl->conn_id = conn_id_alloc( p_slot_ctrl ))))
    {
        LeaveCritical( );
        return NULL;
    }
    p_slot_ctrl->src_chn = src_chn;
    p_slot_ctrl->dst_chn = dst_chn;
    LeaveCritical( );

    DBG( DID_INFO, ( "{%s} slot: %d allocated conn_id: %d for %#x -> %#x" _LF_, __func__, 
                slot, 
                p_slot_ctrl->conn_id,
                ( unsigned char ) src_chn,
                ( unsigned char ) dst_chn ));

    return p_slot_ctrl;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int conn_reset( void )
{
    int slot, n = 0;
    slot_ctrl_t *p_slot_ctrl;

    for ( slot=0; slot<N_VALID_SLOTS; slot++ )
    {
        p_slot_ctrl = get_slot_ctrl( slot );
        if ( _ASSERT( NULL != p_slot_ctrl ))
            return 0;
        if ( _ASSERT( SLOT_CTRL_IS_INITIALIZED == p_slot_ctrl->is_initialized ))
            return 0;
        if ( p_slot_ctrl->conn_id != CONN_ID_INVALID )
        {
            _ASSERT( CONN_ID_INVALID != conn_free( p_slot_ctrl->slot ));
            n++;
        }
        p_slot_ctrl->src_chn = NO_CHAN;
        p_slot_ctrl->dst_chn = NO_CHAN;
        p_slot_ctrl->ct_idx = IDX_INVALID;
        p_slot_ctrl->is_initialized = ! SLOT_CTRL_IS_INITIALIZED;
    }
    DBG( DID_INFO, ( "{%s} done, %d connections where active" _LF_, __func__, n ));
    return n;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void chan_release_connection( int chan )
{
    slot_ctrl_t *p_slot_ctrl;
    DBG( DID_TRC, ( "{%s} %#x" _LF_, __func__, ( unsigned char ) chan ));
    p_slot_ctrl = find_slot_ctrl( chan );
    if ( NULL == p_slot_ctrl )
    {
        DBG( DID_TRC, ( "{%s} is not connected %#x" _LF_, __func__, chan ));
        return ;
    }
    delic_cmd_disconn( p_slot_ctrl->conn_id );
    conn_free( p_slot_ctrl->slot );
}
/*-------------------------------------------------------------------------------------*\
 * store conference table index for slot 
\*-------------------------------------------------------------------------------------*/
static inline slot_ctrl_t *slots_alloc_ct( int slot, int ct_idx )
{
    slot_ctrl_t *p_slot_ctrl;
    
    if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( slot ))))
        return NULL;

#if defined( NDEBUG )
    if ( IDX_INVALID != p_slot_ctrl->ct_idx )
    {
        ASSERT( 0 );
        DBG( TRC, ( "{%s} (%d) 3PTY: slot yet used from Call Table Index: %d" _LF_, __func__,  
                    slot, p_slot_ctrl->ct_idx ));
        return NULL;
    }
#endif
    p_slot_ctrl->ct_idx = ct_idx;
    return p_slot_ctrl;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline int slots_get_ct_idx( int slot )
{
    slot_ctrl_t *p_slot_ctrl;
    
    if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( slot ))))
        return IDX_INVALID;

    return p_slot_ctrl->ct_idx;
}
/*-------------------------------------------------------------------------------------*\
 * gibt Call Table Index Eintrag für slot wieder frei 
\*-------------------------------------------------------------------------------------*/
static inline slot_ctrl_t *slots_free_ct( int slot )
{
    slot_ctrl_t *p_slot_ctrl;
    
    if ( _ASSERT( NULL != ( p_slot_ctrl = get_slot_ctrl( slot ))))
        return NULL;

#if defined( NDEBUG )
    if ( IDX_INVALID == p_slot_ctrl->ct_idx )
    {
        ASSERT( 0 );
        DBG( DID_WARN, ( "{%s} (%d) 3PTY: NO Call Table Index stored for slot" _LF_, __func__,  ));
        return NULL;
    }
#endif
    p_slot_ctrl->ct_idx = IDX_INVALID;
    return p_slot_ctrl;
}

int DELIC_initialized = FALSE;
int POTS_initialized = FALSE;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Init_DELIC( void )
{
    int slot;

#if !defined(NDEBUG)
    BT_DebugLevel[DEBUG_ID_AB][DEBUG_SUBID_AB] = DID_INFO;
#endif
    DBG( DID_INFO, ( "{%s} available routing slots: %d" _LF_, __func__, MAX_ROUTING_SLOTS ));

    if ( DELIC_initialized )
        return MAX_SLOTS; 
    SLIC_Error_[0] = ( unsigned char ) ( MAX_SLOTS + MAX_ROUTING_SLOTS );
    for ( slot=0; slot<(MAX_SLOTS + MAX_ROUTING_SLOTS); slot++ ) 
    {
        SLIC_Error_slot[slot] = SLIC_ERROR_NOSLIC;
    }
    conn_init( );

    DELIC_initialized  = TRUE;

    return MAX_SLOTS; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Reset_DELIC( void )
{
    DBG( DID_INFO, ( "{%s}" _LF_, __func__ ));

    conn_reset(  );
    
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Start_DELIC( void )
{
    DBG( DID_INFO, ( "{%s}" _LF_, __func__ ));

    if ( ! DELIC_initialized )
    {
        DBG( DID_ERR, ( "{%s} Error: is not initialized" _LF_, __func__ ));
        return -1;
    }
    conn_init( );
#if defined(_USE_ISDN_PASS_THROUGH_)
    /* D2L_NT_TE_PassThru( 0x80, 1 ); */
    /* D2L_NT_TE_PassThru( 0x80, 0 ); */
#endif
    return -1; /* Bitmaske alle 1 -> kein SLIC für alle */ 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char *GetSlicError_DELIC( void )
{
    DBG( DID_INFO, ( "{%s} number of slots: 0x%X"_LF_, __func__, SLIC_Error_[0] ));
    return (unsigned char *) &SLIC_Error_[0];
}
/*-------------------------------------------------------------------------------------*\
    wir periodisch alle 10 Msec aufegrufen
\*-------------------------------------------------------------------------------------*/
unsigned int Handle_Ints_DELIC( int PendingInt )
{
    unsigned int HOOKState = 0;

    if ( N_SLICS == 0 ) 
        return NoSLICSlots;
    return ( NoSLICSlots | HOOKState );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_DELIC( int slot, int DetectLevel )
{
    return 0; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char GetDTMF_DELIC( int slot )
{
    unsigned char dtmf; 

    if ( N_SLICS == 0 )
        return NO_DTMF;
    return dtmf; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int GetSlots_DELIC( void )
{
    DBG( DID_TRC, ( "{%s} returning: %d"_LF_, __func__, MAX_SLOTS ));
    return ( int ) MAX_SLOTS;
}
/*-------------------------------------------------------------------------------------*\
 * Dual Tone Alerting Signal         
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_DELIC( int slot, char DTMFTone )
{
    if ( N_SLICS == 0 )
        return DTMF_DONE;
    return DTMF_DONE;
}
/*-------------------------------------------------------------------------------------*\
 * chan soll TON1 oder TON2 empfangen 
 * chan: 
 * ausschalten über ( Value & ( CODEC_TG1ON_TG2ON )) == 0 )
 * wenn chan schon von woanders empfängt (es besteht ein Routing), dann igorieren
 * Ton auch sendeseitig ( auf den Kanal, der von chan empfängt) schalten
 \*-------------------------------------------------------------------------------------*/
void Set_ExternalTone_DELIC( int chan, int Value ) 
{
    unsigned int tone_id;
    
	if ( _ASSERT( chan < N_CHANS_B )) 
        return;  

    DBG( DID_TRC, ( "Set_ExternalTone_DELIC (%d) TG%s%s"_LF_, 
                chan, (Value & CODEC_TG1ON) ? "_1ON" : ((Value & CODEC_TG2ON) ? "" : "_OFF"),
                (Value & CODEC_TG2ON) ? "_2ON" : "" ));

    if ( Value )
    {
        if ( CODEC_TG1ON == Value )
        {
            tone_id = TEL_TONE_425; 
        }
        else if ( CODEC_TG2ON == Value )
        {
            tone_id = TEL_TONE_400; 
        }
        else if (( CODEC_TG2ON | CODEC_TG1ON ) == Value )
        {
            tone_id = TEL_TONE_SPECIAL; 
        }
        else 
        {
            _ASSERT( 0 );
            return ;
        }
        if ( TEL_TONE_425 == tone_id )
        {   /* avoid this tone if chan is already connected to other channel ... */ 
            slot_ctrl_t *p_slot_ctrl;
            p_slot_ctrl = find_slot_ctrl( chan );
            if ( NULL != p_slot_ctrl )
            {
                DBG( DID_TRC, ( "Set_ExternalTone_DELIC ( %#x ) ignored. %#x receives from %#x"_LF_, 
                            ( unsigned char ) chan,
                            ( unsigned char ) p_slot_ctrl->dst_chn, 
                            ( unsigned char ) p_slot_ctrl->src_chn ));
                return ; 
                }
        }
        tone_switch( chan, tone_id );
    }
    else
    {
        tone_switch( chan, TEL_TONE_INVALID );      /* off */ 
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ChangeState_DELIC( int slot, unsigned int NewState ) 
{
    if ( N_SLICS == 0 )
        return;
    return; 
}
/*-------------------------------------------------------------------------------------*\
 * Rx1:       channel which is sending    == src_chn
 * Tx1:       channel which is receiving  == dst_chn
 * Rx2, Tx2 : 3rd party conference
 *
 * slot is used as connection id for switching in DELIC
 *
 * switch on: 
 * ======================================================================
 * {Set_Timeslot_DELIC}(3) 0x0 0x4 0xFF 0xFF //  channel 0 -> channel 4
 * {Set_Timeslot_DELIC}(2) 0x4 0x0 0xFF 0xFF
 *
 * switch off: e.g. send anywere  and receive from own channel
 * OFFTIMESLOT (0xB) is not useable in this implementation
 * ======================================================================
 * {Set_Timeslot_DELIC}(2) 0xB 0x82 0xFF 0xFF
 * {Set_Timeslot_DELIC}(3) 0xB 0x83 0xFF 0xFF
 *
 * 3pty conference on
 * ======================================================================
 * ??? hier implizit ein channel in slot codiert?
 * {Set_Timeslot_FPGA}(4) 0x04 0x00 0x05 0xFF    // NT0-B1, NT0-B2, TE0  

\*-------------------------------------------------------------------------------------*/
void Set_Timeslot_DELIC( int slot, char Rx1, char Tx1, char Rx2, char Tx2 ) 
{
    int dst_chn, src_chn;
#if defined( _USE_3PTY_ )
    int n_parties = 0, parties[3], ct_idx;
#endif
    slot_ctrl_t *p_slot_ctrl = NULL;

    DBG_TRC( "{%s}(%d) 0x%X 0x%X 0x%X 0x%X\n", 
                __func__,
                slot,
                ( unsigned char ) Rx1,
                ( unsigned char ) Tx1,
                ( unsigned char ) Rx2,
                ( unsigned char ) Tx2 );

    src_chn = ( unsigned char ) Rx1;
    dst_chn = ( unsigned char ) Tx1;
    

    if (( 0xff == src_chn ) || ( 0xff == dst_chn ))
    {
        DBG( DID_ERR, ( "{%s} not handled" _LF_, __func__ ));
        return ;
    }
    /* on or off? */ 
    if ( dst_chn == ( slot + 0x80 ))
    {   /* switch off */ 
        if ( _ASSERT( src_chn == 0xB ))
            return ;
        p_slot_ctrl = get_slot_ctrl( slot ); 
        if ( _ASSERT( p_slot_ctrl ))
            return ;
        src_chn = p_slot_ctrl->src_chn;
        dst_chn = p_slot_ctrl->dst_chn;
    }
#if defined(_USE_ISDN_PASS_THROUGH_)  /* dont connect if channel is bypassed */ 
    if ( is_isdn_chn( src_chn ) || is_isdn_chn( dst_chn ))
    {
        if ( blk_is_pass_throughed( src_chn ) || blk_is_pass_throughed( dst_chn ))
        {
            DBG( DID_WARN, ( "{%s} chan %#x or %#x is bypassed, ignoring ..." _LF_, __func__, src_chn, dst_chn ));
            return;
        }
    }
#endif
#if defined( _USE_3PTY_ )  /* FIXME */ 

    if ( 0xFF != ( unsigned char ) Rx2 )
    {
        parties[0] = ( unsigned char ) Rx1;
        parties[1] = ( unsigned char ) Tx1;
        parties[2] = ( unsigned char ) Rx2;
        n_parties = 3;
        if ( is_valid_bchn( parties[0] ) && 
             is_valid_bchn( parties[1] ) && 
             is_valid_bchn( parties[2] ))
        {
            ct_idx = delic_conf_activate( n_parties, parties );
            if ( IDX_INVALID == ct_idx )
            {
                ASSERT( 0 );
                return ;
            }
            slots_alloc_ct( slot, ct_idx );
            return ;
        }
        else 
        {
            ASSERT( 0 );
            DBG( DID_ERR, ( "{%s}(%d) 3PTY: invalid 0x%X 0x%X 0x%X" _LF_, __func__, 
                        slot, parties[0], parties[1], parties[2] ));
            return ;
        }
    }
    else 
    {
        ct_idx = slots_get_ct_idx( slot );
        if ( IDX_INVALID != ct_idx )
        {
            delic_conf_release( ct_idx );
            slots_free_ct(  slot );
            /* hier kein return, da ggf. implizite Neuverschaltung bei Angabe von gültigen slots */ 
        }
    }
#endif /* defined( _USE_3PTY_ ) */ 
    if ( p_slot_ctrl )
    {   /* switch off */ 
        delic_cmd_disconn( p_slot_ctrl->conn_id );
        conn_free( slot );
    }
    else 
    {   /* connect the slots ..  */ 
        delic_loopfix_off( );
        /* immer Tongenerator ausschalten, wenn dst_chn von anderem channel empfängt */ 
        Set_ExternalTone_DELIC( dst_chn, 0 );
        p_slot_ctrl = conn_alloc( slot, src_chn, dst_chn );
        if ( NULL == p_slot_ctrl )  /* nothing to do */ 
            return ;
        delic_conn_bchan( p_slot_ctrl->conn_id, src_chn, dst_chn );
    }
    return; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetStatusLED_DELIC( unsigned int StatusLED, char OnOff )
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
int Init_POTS_DELIC(void)
{
    if ( ! DELIC_initialized )
    {
        ASSERT( DELIC_initialized );
        return 0; 
    }
    return 0; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Line_DELIC( int slot, int Linestate )
{
    if ( -1 >= FirstPotsCodecSlot )
    {
        DBG( DID_TRC, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return; 
    }
    return; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Timeslot_DELIC( int pots_slot, char Rx1, char Tx1 )
{
    return; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Get_POTS_LineState_DELIC( int slot )
{

    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
	return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_POTS_DELIC(int slot)
{
    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
    return 0; 
}
/*-------------------------------------------------------------------------------------*\
 * slot ist hier 1 für POTS
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_POTS_DELIC( int slot, char DTMFTone )
{
    if ( -1 == FirstPotsCodecSlot )
    {
        DBG( DID_INFO, ( "{%s}(%d) no POTS available"_LF_, __func__, slot ));
        return 0; 
    }
    return DTMF_DONE;
}
#endif /*--- #if defined(_USE_POTS_) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void Set_HwWidebandMode_DELIC(int Slot, int Mode){
    FPGA_SetHwWidebandMode(Slot, Mode);
}
#endif  /* _USE_DELIC_ */ 
