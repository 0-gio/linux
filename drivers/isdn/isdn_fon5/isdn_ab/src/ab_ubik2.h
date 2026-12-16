/*--------------------------------------------------------------------------------*\

    $Id: ab_ubik2.h 1.49 2005/10/04 16:24:22Z strevisany Exp $

    $Log: ab_ubik2.h $
    Revision 1.49  2005/10/04 16:24:22Z  strevisany
    Revision 1.48  2005/07/13 16:02:49Z  strevisany
    Revision 1.47  2005/07/01 09:27:47Z  strevisany
    - POTS Antirauschhack mit #614*1*#91** von Telefon an analoger NS aktivierbar
      #614*0*#91** zum deaktivieren
    Revision 1.46  2005/05/20 09:16:03Z  strevisany
    - Bugfix für Sprachkanal bei Durchwahl bei F!Box
    Revision 1.45  2005/04/26 11:02:13Z  strevisany
    - Powerdown Unterstützung
    Revision 1.44  2005/03/19 20:24:56Z  strevisany
    - Routingslots für Ubik2 dazu
    Revision 1.43  2005/03/17 12:43:48Z  strevisany
    Revision 1.42  2005/03/15 14:34:10Z  strevisany
    Revision 1.41  2005/03/14 12:49:26Z  strevisany
    Revision 1.40  2005/03/07 12:02:37Z  strevisany
    Revision 1.39  2005/01/31 08:37:53Z  broesicke
    DTMF_CLIP: Start/Stop in SetDTMF_TGS...
    Revision 1.38  2005/01/28 14:34:41Z  broesicke
    NL: DTMF CLIP
    Revision 1.37  2004/11/25 10:46:51Z  broesicke
    Revision 1.36  2004/11/23 14:45:36Z  ugillieron
    Revision 1.35  2004/11/23 13:59:44Z  broesicke
    pcm_route_manhattan
    
    Revision 1.34  2004/11/23 13:55:03Z  broesicke
    pcm_route_manhattan
    Revision 1.33  2004/11/19 15:01:29Z  broesicke
    SoftOszillator optimiert
    Revision 1.32  2004/11/18 07:15:11Z  broesicke
    Revision 1.31  2004/11/04 13:25:16Z  broesicke
    Revision 1.30  2004/10/29 15:51:20Z  strevisany
    Revision 1.29  2004/10/22 13:46:45Z  strevisany
    - 12kHZ Gebührenimpuls für Oestereich
    - Pfeifen auf Port 1 weg und Rauschen reduziert durch TTX auf input
    Revision 1.28  2004/10/19 07:27:49Z  broesicke
    Revision 1.27  2004/10/18 14:55:35Z  broesicke
    Revision 1.26  2004/10/18 10:28:03Z  broesicke
    Revision 1.25  2004/10/13 15:24:43Z  strevisany
    Revision 1.24  2004/10/12 15:02:19Z  broesicke
    Revision 1.23  2004/10/08 12:39:42Z  broesicke
    Revision 1.22  2004/10/05 08:58:57Z  broesicke
    Revision 1.21  2004/10/01 11:36:27Z  broesicke
    Revision 1.20  2004/09/30 15:43:06Z  broesicke
    Revision 1.19  2004/09/29 16:42:26Z  ugillieron
    Revision 1.18  2004/09/29 13:26:18Z  broesicke
    Revision 1.17  2004/09/24 11:30:37Z  broesicke
    Revision 1.16  2004/09/20 12:04:51Z  broesicke
    Revision 1.15  2004/09/16 13:42:27Z  broesicke
    Revision 1.14  2004/09/10 12:33:21Z  broesicke
    Revision 1.13  2004/09/08 08:52:28Z  broesicke
    Revision 1.12  2004/09/07 14:08:11Z  broesicke
    Revision 1.11  2004/09/06 08:56:44Z  broesicke
    Revision 1.10  2004/08/30 12:20:26Z  broesicke
    Revision 1.9  2004/08/09 13:02:07Z  broesicke
    Revision 1.8  2004/08/04 11:45:54Z  broesicke
    Revision 1.7  2004/08/04 09:22:00Z  broesicke
    Revision 1.6  2004/07/29 10:29:16Z  broesicke
    Revision 1.5  2004/07/22 14:05:16Z  broesicke
    Revision 1.4  2004/07/21 14:11:32Z  broesicke
    Revision 1.3  2004/07/21 13:47:28Z  ugillieron
    Revision 1.2  2004/06/25 13:12:46Z  broesicke

\*--------------------------------------------------------------------------------*/

#ifndef _AB_UBIK2_AB_H 
#define _AB_UBIK2_AB_H 

#ifdef __cplusplus
extern "C" {
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define PACKED 
//#define PACKED __packed
#define INLINE __inline

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define MAX_AB_SLOTS maxSlots    
#if defined(AR7_FON2)
#define MAX_ROUTING_SLOTS maxRoutingSlots 
#else /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/
#define MAX_ROUTING_SLOTS 2 
#endif /*--- #else ---*/ /*--- #if defined(__linux__) || defined(AR7_FON2) ---*/

/* LMR */ 
#define LMR_LEVEL_OFF       				0
#define LMR_MAX_NORMAL_LEVEL				8
#if defined(_USE_POTS_)
	#define POTS_VOICE_CALLINGTONE_LEVEL 	(LMR_MAX_NORMAL_LEVEL + 1) /* Pegel für Sprach/Rufton Erkennung */
	#define POTS_DIALTONE_LEVEL 			(POTS_VOICE_CALLINGTONE_LEVEL + 1) /* Pegel nur für Waehlton Erkennung */
	#define POTS_BUSYTONE_LEVEL 			(POTS_DIALTONE_LEVEL + 1) /* Pegel nur für Waehl-/Bestetztton Erkennung */
	#define LMR_MAX_LEVEL       			POTS_BUSYTONE_LEVEL
#else /*--- #if defined(_USE_POTS_) ---*/
	#define LMR_MAX_LEVEL       			LMR_MAX_NORMAL_LEVEL
#endif /*--- #if defined(_USE_POTS_) ---*/
#define LMR_DEF_THRESH      				0x3
#define LMR_MAX_THRESH      				0xFFFF
#define LMR_INACTIVE_CTR    				0
#define LMR_MAX_CTR         				0xFFFF

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define EOT (( unsigned ) -1 )
#define KEY_INVALID     0

#define _OFFHOOK 0
#define _ONHOOK  1    

#define SET_BITS_32( p_dest, value, bit_offs, mask ) \
    assert( p_dest != NULL );\
     *(( unsigned long * ) p_dest ) &= ~((( unsigned long )( mask )) << ( bit_offs ));\
     *(( unsigned long * ) p_dest ) |= (( value ) & ((  unsigned long )( mask ))) << ( bit_offs );

#define PTY3_A_IDX  0
#define PTY3_B_IDX  1
#define ALAW 0
#define ULAW 1

#define PCMSLOT_CODEC( slot ) (( unsigned int )( CO1 + (slot) ))
#define PCMSLOT_DTMF( slot )  (( unsigned int )( DTMF1 + (slot) ))
#define PCMSLOT_3PTY( idx )   (( unsigned int )( PTY1 + (idx) ))
#define PCMSLOT_MANH( manh )  (( unsigned int )( M1 + (manh)*2 ))     /* pcm slots: 12, 14, 16 */ 

#if ( USE_MONITOR == 1 )
typedef enum _MONITOR_MODE { MM_BOTH = 0, MM_NORMAL_ONLY = 1, MM_MONITOR_ONLY = 2 } t_monitor_mode;
#endif

enum _3pty_state { _3PTY_OFF, _3PTY_ON_PENDING, _3PTY_ON, _3PTY_OFF_PENDING };

struct _rx_codec
{
    int f_changed;
    int f_lock;
    int next;  /*  */ 
    int curr;
    int adder;  /*  */ 
};
struct _tx_codec
{
    int f_changed;
    int next;  /*  */ 
    int curr;
};
struct _slot_set 
{
    struct _rx_codec    rx;
    struct _tx_codec    tx;
    enum _3pty_state    s_3pty;
    int                 ptys[3];            /* other parties, pty0 is codec */ 
};

typedef unsigned long REGTYPE;

/*-------------------------------------------------------------------------------------*\
 * CODEC specific registers
\*-------------------------------------------------------------------------------------*/
typedef enum _CODPWRMGMT 
{ 
    ALL_PWR_DOWN = 0,
    STDBY, 
    RX_ONLY, 
    TX_ONLY, 
    ALL_PWR_UP
} e_pwr_mgmt;

typedef enum _MICSEL
{
    MICS_MUTED = 1, 
    MIC1 = 1, 
    MIC2, 
    MIC3 
} e_mic_sel;

typedef enum _AOUTSEL
{
    AOUT1 = 1, 
    AOUT2, 
    AOUT3 
} e_aout_sel;

typedef enum _VOLCTR
{
    VOL_MAX = 0,
    VOL_MED,
    VOL_MIN = 0x0f
} e_vol_ctrl;

PACKED union _CODPTSEL
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int :2;
        volatile unsigned int REN:1;
        volatile unsigned int OSS:2;
        volatile unsigned int STEN:1;
        volatile unsigned int ISS:2;
    } b;
};

PACKED union _CODMICVOLCTR
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int TGN:4;
        volatile unsigned int :3;
        volatile unsigned int T20DB:1;
    } b;
};

PACKED union _CODMISCCTRL
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int DBYP:1;
        volatile unsigned int CALDIS:1;
    } b;
};

PACKED union _CODTMCTRL
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int DBLM:1;
        volatile unsigned int ALBM:1;
        volatile unsigned int ABYP:1;
        volatile unsigned int AMOPI:1;
        volatile unsigned int MOBYP:1;
        volatile unsigned int TLBM:1;
        volatile unsigned int DIBYP:1;
    } b;
};

PACKED struct _CODEC_REG
{
   volatile const REGTYPE       CODSTAT;           /* Status   RO          */
   volatile REGTYPE             CODPWRMGMT;        /* Power-Management     */
   PACKED union _CODPTSEL       CODPTSEL;          /* Path-Selection       */
   PACKED union _CODMICVOLCTR   CODMICVOLCTR;      /* Mic-Volume-Control   */
   volatile REGTYPE             CODSPKVOLCTR;      /* Speaker-Volume-Control  */
   volatile REGTYPE             CODSTVOLCTRL;      /* Sidetone-Volume-Control */
   PACKED union _CODMISCCTRL    CODMISCCTRL;       /* Miscellanceous-Control  */
   PACKED union _CODTMCTRL      CODTMCTRL;         /* Test-Mode-Control    */
};

PACKED union _RESET_CFG
{
    REGTYPE   r;
    struct 
    {
        int :8;
        int CODECS:4;
    } b;
};

PACKED struct _PWM_REG
{
    volatile REGTYPE      CMP[2];
    volatile REGTYPE      CTRL;
};    


/*-------------------------------------------------------------------------------------*\
 * DTMF specific 
\*-------------------------------------------------------------------------------------*/

#define DTMF_NOT_CONSUMED ( 1 << 7 )
/* write one to clear, nur jeweiliges Bit schreiben, kein Zugriff über Reg.-Struktur ! */ 
#define CLR_INT_DTMF      ( 1 << 0 )
#define CLR_INT_SUM       ( 1 << 1 )

PACKED union _DTMFCFG
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int ENABLE:1;
        volatile unsigned int :7;
        volatile unsigned int RECURSIONS:8;
    } b;
};

PACKED union _DTMFSTAT
{
    volatile REGTYPE   r;
    PACKED struct 
    {
        volatile unsigned int INT_DTMF:1;
        volatile unsigned int INT_SUM:1;
        volatile unsigned int :14;
        volatile unsigned int STAT_SUM:4;
    } b;
};

PACKED union _THRESH_REG
{
    volatile REGTYPE   r[2];
    PACKED struct 
    {
        volatile unsigned int TH0:16;
        volatile unsigned int TH1:16;
        volatile unsigned int TH2:16;
        volatile unsigned int TH3:16;
    } b;
}; 

PACKED struct _DTMF_REG
{
    PACKED union _DTMFCFG    CFG;
    volatile const REGTYPE   ID;
    PACKED union _THRESH_REG THRESHOLD;  
    PACKED union _DTMFSTAT   STAT;
    const  REGTYPE           reserved[3];
    volatile REGTYPE         COEF[8];
    volatile const REGTYPE   RESULT[16];
};

enum _slot_state
{
    DTMF_NO_STATE = 0,
    DTMF_WAIT_FOR_TONE = 1,
    DTMF_TONE_FOUND,
    DTMF_WAIT_FOR_PAUSE,
    DTMF_PAUSE_FOUND,
    DTMF_PAUSE_COMPLETE,
    DTMF_DIFF_TONE_FOUND = ( 1 << 7 )    /* not a real state but flag to show that diff. than prev. key was found */
};

enum _dtmf_error 
{
    DTMF_INVALID = 0,
    DTMF_NO_CROSSPOINT = 1,
    DTMF_NO_MIN_PWR,
    DTMF_BAD_TWIST,
    DTMF_BAD_SNR,
    DTMF_BAD_HARMONIC,
    DTMF_TONE_VALID,
    DTMF_BAD_PWR_DEV
};

/*-------------------------------------------------------------------------------------*\
 * SLIC control 
 * common register structure
 *          RING
 * SLIC     A/B           HOOK 
 * 0        8/9            10
 * 1        11/12          13 
 * 2        14/15          16
 * 3        17/18          19
 *
\*-------------------------------------------------------------------------------------*/

#define UBIK2_GPIO_RING_A_BIT(slot) ( 8 + ( slot ) * 3 ) 
#define UBIK2_GPIO_RING_B_BIT(slot) ( 9 + ( slot ) * 3 ) 
#define UBIK2_GPIO_PWM_BIT(slot) (( slot )) 
#define UBIK2_GPIO_TTX_BIT(slot) ( 4 + ( slot )) 

#define UBIK2_PWM_CTRL_AB_HIGHVOL     ( 3 << 16 ) /* generation of 48V */ 
#define PWM_TTXCTRL                   0x0UL        /* set source of 12/16 kHz for TTX  */ 
#define UBIK2_PWM_CTRL_AB_TTX( slot ) ( PWM_TTXCTRL << ( 24 + (( slot ) * 2U )))

#if defined(AR7_FON2)
#define GPIO_SLIC_EN_BIT( slot ) (( slot ))
#else
#define GPIO_SLIC_EN_BIT( slot ) ((( slot ) == 0 ) ? 20 : ( slot ))
#endif

#define RING_A_MASK( slot )  ( 1L << ( 8 + ( slot ) * 3 )) 
#define RING_B_MASK( slot )  ( 2L << ( 8 + ( slot ) * 3 )) 
#define RING_MASK( slot )    ( 3L << ( 8 + ( slot ) * 3 )) 
#define OFFHOOK_MASK( slot ) ( 1L << ( 10 + (slot ) * 3 )) 

PACKED struct _GPIO_CTRl 
{
    PACKED union _GPDIR
    {
        volatile REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :4;
            volatile unsigned int TTX_0_3:4;
            volatile unsigned int RINGAB_0:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_1:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_2:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_3:2;
        } b;
    } DIR;
    PACKED union _GPIN
    {
        volatile REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :10;
            volatile const unsigned int HOOK_0:1;
            volatile unsigned int :2;
            volatile const unsigned int HOOK_1:1;
            volatile unsigned int :2;
            volatile const unsigned int HOOK_2:1;
            volatile unsigned int :2;
            volatile const unsigned int HOOK_3:1;
            volatile unsigned int :2;
        } b;
    } IN;
    PACKED union _GPOUT
    {
        volatile const REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :8;
            volatile unsigned int RINGAB_0:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_1:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_2:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_3:2;
        } slots;
    } OUT;
    PACKED union _GPSET
    {
        volatile REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :8;
            volatile unsigned int RINGAB_0:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_1:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_2:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_3:2;        
        } b;
    } SET;
    PACKED union _GPCLR
    {
        volatile REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :8;
            volatile unsigned int RINGAB_0:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_1:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_2:2;
            volatile unsigned int :1;
            volatile unsigned int RINGAB_3:2;       
        } b;
    } CLR;
    PACKED union _GPDIS
    {
        volatile REGTYPE   r[2];
        PACKED struct 
        {
            volatile unsigned int :3;
            volatile unsigned int AB_HIGH_PWR:1;
            volatile unsigned int TTX_0_3:4;
            volatile unsigned int :10;
            volatile unsigned int RINGB_3:1;
            volatile unsigned int HOOK_3:1;
        } b;
    } DIS;
    PACKED union _EXTLVL
    {
        volatile REGTYPE   r;
        PACKED struct 
        {
            volatile unsigned int :8;
            volatile unsigned int OFFHOOK_0_3:4;
        } b;
    } EXTLVL;
} ;    

/*-------------------------------------------------------------------------------------*\
 * SLOTMAP / PCMROUTER
\*-------------------------------------------------------------------------------------*/
#define PCM_INVALID_SLOT      (( enum _pcm_tx_slot ) -1 )
#define INVALID_ADDR          (( int ) -1 )
#define N_3PTY_ADD 6
/* fixvalue register usage */

#define FIX_SILENCE       FIXVAL1
#define FIX_DEFAULT_TONE  FIXVAL2
#define FIX_SPECIAL_TONE  FIXVAL3
#define FIX_V23CLIP       FIXVAL4
#define FIX_DTMF          FIXVAL5

#define PCM_SILENCE 0xAA

/*-------------------------------------------------------------------------------------*\
 * 6 3-pty adder are grouped into 2 groups
\*-------------------------------------------------------------------------------------*/
#define NOT_IN_USE  ( -1 )

struct _3PTY_ADD 
{
    int dest;           /* pcm rec., if -1 -> not used */ 
};
struct _3PTY_GROUP 
{
    unsigned adds[3];  /* idx of used adders */ 
};    

/* don't change, numbers according to slots on PCM bus*/
enum _pcm_tx_slot 
{ 
    S0B1 = 0, S0B2, S0E, S0D, CO1, CO2, CO3, CO4, EX1, EX2, EX3, EX4, 
    M1, M1_16Mode, M2, M2_16Mode, M3, M3_16Mode, M4_D, RESERVED/*BUG: ist leider 0x00 !!!!*/, 
/* 20 */  PTY1, PTY2, _PTY3_, PTY4, PTY5, PTY6, 
    FIXVAL1, FIXVAL2, FIXVAL3, FIXVAL4, FIXVAL5, 
    TX_MAX,
    /* following: just for reference, not real slots on pcm bus */
    DTMF1, DTMF2, DTMF3, DTMF4 
}; 
/* don't change, high byte: offset in slotmap register set, low byte: slot number */
enum  _pcm_rx_map_idx
{
    RX_B1 =      0 << 8, RX_B2 = RX_B1 + 1, 
    RX_CO1 =     1 << 8, RX_CO2, RX_CO3, RX_CO4,
    RX_EX1 =     2 << 8, RX_EX2, RX_EX3, RX_EX4,
    RX_M1 =      3 << 8, RX_M2, RX_M3, RX_M4D, 
    RX_P1A =     4 << 8, RX_P2A, RX_P3A, RX_P4A, 
    RX_P5A =     5 << 8, RX_P6A, 
    RX_P1B =     6 << 8, RX_P2B, RX_P3B, RX_P4B, 
    RX_P5B =     7 << 8, RX_P6B,
    RX_DTMF1=    8 << 8 ,RX_DTMF2, RX_DTMF3, RX_DTMF4,
    RX_MAX
};

enum _tone 
{
    TONE_OFF,
    TONE_STD,
    TONE_RED
};

PACKED union _FIXVAL_REG
{
    volatile REGTYPE   r[2];
    PACKED struct 
    {
        volatile unsigned int SILENCE:8;
        volatile unsigned int EMPTY_:24;
        volatile unsigned int DEFAULT_TONE:8;
        volatile unsigned int SPECIAL_TONE:8;
        volatile unsigned int V23:8;
        volatile unsigned int _DTMF_:8;
    } b;
};

struct _PCMROUTER_REG_NAMED 
{
    volatile REGTYPE   S0;
    volatile REGTYPE   CODEC;
    volatile REGTYPE   EXT;
    volatile REGTYPE   MAN;
    volatile REGTYPE   PTY3_A[2];
    volatile REGTYPE   PTY3_B[2];
    volatile REGTYPE   _DTMF_;
};

enum _PCM_ROUTER_REG_OFFS
{
    OFFS_S0, OFFS_CODECS, OFFS_EXT, OFFS_MAN, 
    OFFS_3PTY_0, OFFS_3PTY_1, OFFS_3PTY_2, OFFS_3PTY_3,
    OFFS_DTMF
};

union _PCM_ROUTER_REG
{
    REGTYPE   r[9];
};
#if defined(USE_PCM_SYNTH) 
typedef struct 
{
   int x;
   int y;
   int ta;
} t_sinus_gen;
typedef struct 
{
    t_sinus_gen f1; 
    t_sinus_gen f2; 
} t_dtmf_gen;
#endif

struct _dtmf_clip
{
   unsigned ctr;                /* Anzahl der Sample, die gesendet werdet sollen, if != 0 is occupied */ 
   unsigned char const *p_buf;  /* set to char buffer in ChangeState */ 
   int slot;                    /* the slot has occupied the fixval register currently  */ 
#if defined(USE_PCM_SYNTH) 
    t_dtmf_gen osc;           /* der Generator */ 
#endif   
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern PACKED union _PCM_ROUTER_REG *PCM_ROUTER_REG;
extern PACKED union _FIXVAL_REG *FIXVAL_REG;
extern PACKED union _FIXVAL_REG FIXVAL_REG_SHADOW;  

#define NO_DTMF_SAMPLES 800 /* 100ms */
extern const unsigned char g_dtmf_tone[17][NO_DTMF_SAMPLES];

#define N_DTMF_SAMPLES  800  /* == 100 ms */ 
#define FIX_V23_IDX 0 
#define FIX_DTMF_IDX 1 

extern struct _dtmf_clip g_dtmf_clip[2];
#if defined(AR7_FON2)
extern void Set_ExternalTone_UBIK2_AB(int Slot, int Value);
extern int Set_Powerdown_UBIK2_AB(void);
extern void Set_POTS_FRX_UBIK2_AB(int slot,unsigned short FRX); /*--- ANTIRAUSCHHACK ---*/ 
#endif /*--- #if defined(AR7_FON2) ---*/
#if defined(_USE_POTS_)
extern int Init_POTS_UBIK2_AB(void);
extern void Set_POTS_Line_UBIK2_AB(int Slot, int Linestate);
extern void Set_POTS_Timeslot_UBIK2_AB(int Slot, char R1_Timeslot, char X1_Timeslot);
extern unsigned int Get_POTS_LineState_UBIK2_AB(int Slot);
extern unsigned int GetLMR_POTS_UBIK2_AB(int Slot); 
extern int SetDTMF_TGS_POTS_UBIK2_AB(int Slot, char DTMFTone);
#endif /*--- #if defined(_USE_POTS_) ---*/
extern int Init_UBIK2_AB( void );
extern void Reset_UBIK2_AB( void );
extern int Start_UBIK2_AB( void ); 
extern unsigned char *GetSlicError_UBIK2_AB( void ); 
extern unsigned int Handle_Ints_UBIK2_AB( int PendingInt ); 
extern unsigned int GetLMR_UBIK2_AB( int Slot, int DetectLevel ); 
extern unsigned char GetDTMF_UBIK2_AB( int Slot ); 
extern int GetSlots_UBIK2( void );
extern int SetDTMF_TGS_UBIK2_AB( int Slot, char DTMFTone ); 
extern void ChangeState_UBIK2_AB( int Slot, unsigned int NewState ); 
extern void Set_Timeslot_UBIK2_AB( int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot ); 
extern void V23Sendstart_UBIK2_AB( int Slot, unsigned char *data, int CLIP_OFFHOOK ); 
extern int V23Sendrunning_UBIK2_AB( int Slot ); 
extern void V23Sendstop_UBIK2_AB( int Slot ); 
extern void SetStatusLED_UBIK2_AB( unsigned int StatusLED, char OnOff ); 
extern void pcm_write_dtmf( void );
#if defined(PCM_SOF_IN_C)
extern void pcm_set_fixvalues( void );
#endif
extern void pcm_route_manhattan( unsigned manh, int rx, int tx );

#ifdef __cplusplus
}
#endif
#endif /* define _AB_UBIK2_AB_H  */
