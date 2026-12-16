/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef _AB_DELIC_H 
#define _AB_DELIC_H 

#ifdef __cplusplus
extern "C" {
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define PACKED 
#define INLINE __inline
#if !defined(ARG_NOT_USED)
#define ARG_NOT_USED(p) (p) = (p)
#endif
#if !defined( EOT )
#define EOT ( -1 )
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define MAX_SLOTS maxSlots 
#define MAX_ROUTING_SLOTS maxRoutingSlots 
#define N_SPECIAL_SLOTS 0    /* Router-intern verwendete Slots ( external tone ) */ 
#define N_VALID_SLOTS ( MAX_SLOTS + MAX_ROUTING_SLOTS + N_SPECIAL_SLOTS ) 
#define N_SLICS 0
#define N_POTS  0

#define PCM_INVALID_SLOT -1
    
#define DTMF_DONE  0
#define NO_DTMF 0

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/


#if !defined( _TX_ )
#define _TX_ 0
#else
#   if ( _TX != 0 )
#       error ambigous define
#   endif 
#endif

#if !defined( _RX_ )
#define _RX_ 0
#else
#   if ( _RX != 0 )
#       error ambigous define
#   endif 
#endif

#define MAX_CHAN 10         /* Anzahl der virtuellen Channel, die von der BLK-Ebene angefordert werden können */ 
#if (CONFIG_FBOX_UBIK2 == 3)
#define MAX_OPEN_CHAN MAX_CHAN 
#else 
#define MAX_OPEN_CHAN 2     
#endif

#define SUCCESS 0
#define FAILED  1

typedef enum 
{
    CHAN_CLOSED = 1, CHAN_PENDING, CHAN_OPENED
} status_chan_t;

typedef enum {  /* handle von blk */ 
    H_CHAN_FREE = -1,
} h_chan_t;

typedef enum 
{
    CHAN_T_ISDN =     ( 1 << 0 ), 
    CHAN_T_VOIP =     ( 1 << 1 ), 
    CHAN_T_ANALOG =   ( 1 << 2 ),
    CHAN_T_TONE  =    ( 1 << 3 ),
#if defined(_USE_3PTY_)
    CHAN_T_3PTY  =    ( 1 << 4 ),
#endif
    CHAN_T_VIRTUAL =  ( 1 << 5 ),  
    CHAN_T_INVALID =  0
} chan_type_t;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef struct 
{
    int n_slics;
    int n_pots;
} ab_config_t;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
    TX_NOTHING = 0,
    TX_OFF,
    TX_TONE,
    TX_DTMF
} tx_source_e;

/*-------------------------------------------------------------------------------------*\
 * EXTERN
\*-------------------------------------------------------------------------------------*/
extern int FirstABCodecSlot;

void ISDNUL_Deinit(void);
void ISDNUL_TxTrigger(unsigned int LChan);

void rx_put_next_buf( int src_chan, unsigned char *p_rx_data );
unsigned int tx_get_next_buf( int dst_chan, unsigned char **buf );

void chan_release_connection( int chan );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(AR7_FON2)
extern void Set_ExternalTone_DELIC(int Slot, int Value);
extern int Set_Powerdown_DELIC(void);
#endif /*--- #if defined(AR7_FON2) ---*/
#if defined(_USE_POTS_)
extern int Init_POTS_DELIC(void);
extern void Set_POTS_Line_DELIC(int Slot, int Linestate);
extern void Set_POTS_Timeslot_DELIC(int Slot, char R1_Timeslot, char X1_Timeslot);
extern unsigned int Get_POTS_LineState_DELIC(int Slot);
extern unsigned int GetLMR_POTS_DELIC(int Slot); 
extern int SetDTMF_TGS_POTS_DELIC(int Slot, char DTMFTone);
#endif /*--- #if defined(_USE_POTS_) ---*/
extern void Set_HwWidebandMode_DELIC(int Slot, int Mode);
extern int Init_DELIC( void );
extern void Reset_DELIC( void );
extern int Start_DELIC( void ); 
extern unsigned char *GetSlicError_DELIC( void ); 
extern unsigned int Handle_Ints_DELIC( int PendingInt ); 
extern unsigned int GetLMR_DELIC( int Slot, int DetectLevel ); 
extern unsigned char GetDTMF_DELIC( int Slot ); 
extern int GetSlots_DELIC( void );
extern int SetDTMF_TGS_DELIC( int Slot, char DTMFTone ); 
extern void Set_ExternalTone_DELIC( int bchan, int Value );
extern void ChangeState_DELIC( int Slot, unsigned int NewState ); 
extern void Set_Timeslot_DELIC( int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot ); 
extern void V23Sendstart_DELIC( int Slot, unsigned char *data, int CLIP_OFFHOOK ); 
extern int V23Sendrunning_DELIC( int Slot ); 
extern void V23Sendstop_DELIC( int Slot ); 
extern void SetStatusLED_DELIC( unsigned int StatusLED, char OnOff ); 
void ul_channel_activate(unsigned int ul_chan, unsigned int Mode);

#ifdef __cplusplus
}
#endif
#endif /*  _AB_DELIC_H */ 
