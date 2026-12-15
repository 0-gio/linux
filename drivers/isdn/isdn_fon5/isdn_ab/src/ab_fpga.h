/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/

#ifndef _AB_FPGA_H 
#define _AB_FPGA_H 

#ifdef __cplusplus
extern "C" {
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define PACKED 
//#define PACKED __packed
/*--- #define INLINE __inline ---*/
#if !defined(ARG_NOT_USED)
#define ARG_NOT_USED(p) (p) = (p)
#endif
#define EOT ( -1 )

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define MAX_SLOTS maxSlots 
#define MAX_ROUTING_SLOTS maxRoutingSlots 
#define N_CODECS MAX_SLOTS 
#define N_SLICS g_ab_config.n_slics
#define N_POTS  g_ab_config.n_pots

/* nur bei MICROVOIP wegen ASSERT */ 
#define POTS_SLOT 0
#define AB_SLOT   1

#define LOOP_LOCKED_BIT ( 1 << 8 )
    
#define PCM_INVALID_SLOT -1

#define DTMF_DONE  0
#define NO_DTMF 0

extern unsigned int ISDN_Exist;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#define _OFFHOOK 0
#define _ONHOOK  1    

typedef enum {
    ONHOOK_,
    ONHOOK_CLIP,
    OFFHOOK_REQ,
    OFFHOOK_OUT,
    OFFHOOK_OUT_RX_OFF,
    OFFHOOK_OUT_RX_ON,
    OFFHOOK_IN,
    CONNECTED,
    CONNECTED_CLIP_OH
} pots_linestate_t;
    
/*-------------------------------------------------------------------------------------*\
 * register definitions in FPGA 
 * CS5: 16 bit asynchron
 * unteren 4 Bit sind don't care 
\*-------------------------------------------------------------------------------------*/
typedef enum 
{
#if (CONFIG_FBOX_UBIK2 == 2)
    /*--- 5010 ---*/
    REG_DIR = 0, REG_IN, REG_OUT, REG_EDGE_CTRL, REG_EDGE_DETECT, 
    REG_CODEC_SLIC1, REG_CODEC_POTS, REG_CODEC_COMMON, 
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
#if (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)
    /*--- 5012 und aufwärts ---*/
    REG_TE_REV =                0x00, 
    REG_TE_FRM_SAMPLE_CTRL =    0x04,
    REG_TE_TRANSMIT_CTRL =      0x08,
    REG_TE_CMD_STATUS =         0x0C,

    REG_NT_REV =                0x10, 
    REG_NT_FRM_SAMPLE_CTRL =    0x14,
    REG_NT_TRANSMIT_CTRL =      0x18,
    REG_NT_CMD_STATUS =         0x1C,

    REG_PCM_CTRL_TE =           0x20, 
    REG_PCM_CTRL_NT =           0x24, 
    REG_PCM_CTRL_DECT =         0x28,
    REG_GLOBAL_MISC   =         0x2C,
    REG_IAPOTS =                0x3C,
    REG_DIR =                   0x40,
    REG_IN  =                   0x44,
    REG_OUT =                   0x48,
    REG_EDGE_CTRL =             0x4C,
    REG_EDGE_DETECT =           0x50,
    REG_CODEC_POTS =            0x54,
    REG_CODEC_SLIC1 =           0x58,
    REG_CODEC_SLIC2 =           0x5C,
    REG_CODEC_SLIC3 =           0x60,
    REG_CODEC_COMMON =          0x64,
#endif
    /* do not change */ 
    REG_NO
} fpga_reg_offs_t;

#define ADDR_OFFS( regidx ) (( regidx ) << 4 )

/*
 *    #define FPGA_GPIO_DIR       ( FPGA_BASE + ADDR_OFFS( REG_DIR ))
 *    #define FPGA_GPIO_IN        ( FPGA_BASE + ADDR_OFFS( REG_IN ))
 *    #define FPGA_GPIO_OUT       ( FPGA_BASE + ADDR_OFFS( REG_OUT ))
 *    #define FPGA_GPIO_EDGE_CTRL ( FPGA_BASE + ADDR_OFFS( REG_EDGE_CTRL ))
 *    #define FPGA_GPIO_EDGE_DTCT ( FPGA_BASE + ADDR_OFFS( REG_EDGE_DETECT ))
 *    #define FPGA_CODEC_SLIC     ( FPGA_BASE + ADDR_OFFS( REG_CODEC_SLIC ))
 *    #define FPGA_CODEC_POTS     ( FPGA_BASE + ADDR_OFFS( REG_CODEC_POTS ))
 *    #define FPGA_COMMON_CODEC   ( FPGA_BASE + ADDR_OFFS( REG_COMMON_CODEC ))
 */

#define ON  1
#define OFF 0

#define IN  0
#define OUT 1

/* ab polarity */ 
#define RING_A_ACTIVE 1
#define RING_B_ACTIVE 0
/* for testing of slic presence */ 
#define RING_A_TEST 1
#define RING_B_TEST 1

#define RISING  0
#define FALLING 1
#define POTS_RING_EDGE           FALLING 
#define POTS_RING_EDGE_DETECTED  1
#define POTS_OFFHOOK 0
#define POTS_ONHOOK  1

/*-------------------------------------------------------------------------------------*\
 * CAPITERM:
pots_RING= S:0,0
pots_CID=S:1,1
pots_OFFHOOK=S:2,2
pots_OFFHOOK_IN=S:3,3
slic1_EN48V=S:4,4
slic1_nRINGA=S:5,5
slic1_nRINGB=S:6,6
slic1_OFFHOOK=S:7,7
slic2_EN48V=S:8,8
slic2_nRINGA=S:9,9
slic2_nRINGB=S:10,10
slic2_OFFHOOK=S:11,11
slic3_EN48V=S:12,12
slic3_nRINGA=S:13,13
slic3_nRINGB=S:14,14
slic3_OFFHOOK=S:15,15
\*-------------------------------------------------------------------------------------*/
#ifndef __BIG_ENDIAN
typedef struct {
    volatile unsigned int pots_RING:1;
    volatile unsigned int pots_CID:1;
    volatile unsigned int pots_OFFHOOK:1;
    volatile unsigned int pots_OFFHOOK_IN:1;          /* 0 == OFFHOOK */ 
    volatile unsigned int slic1_EN48V:1;
    volatile unsigned int slic1_nRINGA:1;
    volatile unsigned int slic1_nRINGB:1;
    volatile unsigned int slic1_OFFHOOK:1;
#if (CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)
    volatile unsigned int slic2_EN48V:1;
    volatile unsigned int slic2_nRINGA:1;
    volatile unsigned int slic2_nRINGB:1;
    volatile unsigned int slic2_OFFHOOK:1;
    volatile unsigned int slic3_EN48V:1;
    volatile unsigned int slic3_nRINGA:1;
    volatile unsigned int slic3_nRINGB:1;
    volatile unsigned int slic3_OFFHOOK:1;
#if (CONFIG_FBOX_UBIK2 == 4)
    /*--- UR8 ---*/
    volatile unsigned int unused1:4;
    volatile unsigned int slic1_on:1;
    volatile unsigned int unused2:3;
    volatile unsigned int slic2_on:1;
    volatile unsigned int unused3:7;
#else/*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
    volatile unsigned int unused:16;
#endif/*--- #else ---*//*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
#if (CONFIG_FBOX_UBIK2 == 2)
    volatile unsigned int unused:8;
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
} reg_gpio_bits_t;
#else/*--- #ifndef __BIG_ENDIAN ---*/
typedef struct {
    volatile unsigned int Reserved0:7;          /*--- Bit: 25:31 ---*/
    volatile unsigned int slic2_on:1;           /*--- Bit: 24   ---*/
    volatile unsigned int Reserved1:3;          /*--- Bit: 21:23 ---*/
    volatile unsigned int slic1_on:1;           /*--- Bit: 20   ---*/
    volatile unsigned int Reserved2:4;          /*--- Bit: 16:19 ---*/

    volatile unsigned int slic3_OFFHOOK:1;      /*--- Bit: 15 ---*/
    volatile unsigned int slic3_nRINGB:1;       /*--- Bit: 14 ---*/
    volatile unsigned int slic3_nRINGA:1;       /*--- Bit: 13 ---*/
    volatile unsigned int slic3_EN48V:1;        /*--- Bit: 12 ---*/

    volatile unsigned int slic2_OFFHOOK:1;      /*--- Bit: 11 ---*/
    volatile unsigned int slic2_nRINGB:1;       /*--- Bit: 10 ---*/
    volatile unsigned int slic2_nRINGA:1;       /*--- Bit: 9 ---*/
    volatile unsigned int slic2_EN48V:1;        /*--- Bit: 8 ---*/

    volatile unsigned int slic1_OFFHOOK:1;      /*--- Bit: 7 ---*/
    volatile unsigned int slic1_nRINGB:1;       /*--- Bit: 6 ---*/
    volatile unsigned int slic1_nRINGA:1;       /*--- Bit: 5 ---*/
    volatile unsigned int slic1_EN48V:1;        /*--- Bit: 4 ---*/

    volatile unsigned int pots_OFFHOOK_IN:1;    /*    Bit: 3  0 == OFFHOOK */ 
    volatile unsigned int pots_OFFHOOK:1;       /*--- Bit: 2 ---*/
    volatile unsigned int pots_CID:1;           /*--- Bit: 1 ---*/
    volatile unsigned int pots_RING:1;          /*--- Bit: 0 ---*/
} reg_gpio_bits_t;
#endif/*--- #else ---*//*--- #ifndef __BIG_ENDIAN ---*/

typedef union  
{
#if (CONFIG_FBOX_UBIK2 == 2)
    volatile unsigned short r;
#else/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
    volatile unsigned int r;
#endif/*--- #else ---*//*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
    reg_gpio_bits_t b;
} reg_gpio_t;

#if (CONFIG_FBOX_UBIK2 == 2)
typedef struct 
{
    volatile unsigned int onoff:1;
    volatile unsigned int ab_loop:1;   /* tx from rx of other codec */ 
    volatile unsigned int unused:14;
} reg_codec_cfg_bits_t;
#else
/*-------------------------------------------------------------------------------------*\
 * CAPITERM:
loopmode=S:0,3
rx_off=S:6,6
tx_off=S:7,7
loopback=S:8,8
\*-------------------------------------------------------------------------------------*/
#ifndef __BIG_ENDIAN
typedef struct {
    volatile unsigned int loop_mode:4;
    volatile unsigned int unused:2;
    volatile unsigned int rx_off:1;   
    volatile unsigned int tx_off:1;   
    volatile unsigned int pots_loopback:1;      /*--- Nur POTS: Loopback-Mode wegen Slotverschiebergefahr im DSP ---*/
#define slic_tariff_unit_counter pots_loopback  /*--- Nur SLIC's: Gebuehrenzaehler ---*/
    volatile unsigned int mode16KHz:1;
    volatile unsigned int unused2:22;
} reg_codec_cfg_bits_t;
#else/*--- #ifndef __BIG_ENDIAN ---*/
typedef struct {
    volatile unsigned int unused2:22;           /*--- Bit: 10:31 ---*/
    volatile unsigned int mode16KHz:1;          /*--- Bit: 9    ---*/
#define slic_tariff_unit_counter pots_loopback  /*--- Nur SLIC's: Gebuehrenzaehler ---*/
    volatile unsigned int pots_loopback:1;      /*--- Bit: 8 Nur POTS: Loopback-Mode wegen Slotverschiebergefahr im DSP ---*/
    volatile unsigned int tx_off:1;             /*--- Bit: 7 ---*/
    volatile unsigned int rx_off:1;             /*--- Bit: 6 ---*/
    volatile unsigned int unused:2;             /*--- Bit: 4:5 ---*/
    volatile unsigned int loop_mode:4;          /*--- Bit: 0:3 ---*/
} reg_codec_cfg_bits_t;
#endif/*--- #else ---*//*--- #ifndef __BIG_ENDIAN ---*/
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/

typedef union
{
#if (CONFIG_FBOX_UBIK2 == 2)
    volatile unsigned short r;
#else/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
    volatile unsigned int r;
#endif/*--- #else ---*//*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
    reg_codec_cfg_bits_t b;
} reg_codec_cfg_t;

#ifndef __BIG_ENDIAN
typedef struct {
    volatile unsigned int reset:1;
#if (CONFIG_FBOX_UBIK2 == 2)
    volatile unsigned int dither_off:1;
    volatile unsigned int unused:14;
#else/*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
    volatile unsigned int unused:31;
#endif/*--- #else ---*//*--- #if (CONFIG_FBOX_UBIK2 == 2) ---*/
} reg_common_codec_cfg_bits_t;
#else/*--- #ifndef __BIG_ENDIAN ---*/
typedef struct {
    volatile unsigned int unused:31;
    volatile unsigned int reset:1;
} reg_common_codec_cfg_bits_t;
#endif/*--- #else ---*//*--- #ifndef __BIG_ENDIAN ---*/

typedef union  {
    volatile unsigned int r;
    reg_common_codec_cfg_bits_t b;
} reg_common_codec_cfg_t;

#ifndef __BIG_ENDIAN
/*--- ab Speedport W503 ---*/
typedef struct {
    volatile unsigned int reserved1:17;
    volatile unsigned int slic1_RingVoltEn:1;
    volatile unsigned int slic2_RingVoltEn:1;
    volatile unsigned int slic3_RingVoltEn:1;
    volatile unsigned int reserved2:12;
} reg_global_misc_bits_t;
#else/*--- #ifndef __BIG_ENDIAN ---*/
typedef struct {
    volatile unsigned int reserved1:12;          /*--- Bit: 20-31 ---*/    
    volatile unsigned int slic3_RingVoltEn:1;   /*--- Bit: 19 ---*/    
    volatile unsigned int slic2_RingVoltEn:1;   /*--- Bit: 18 ---*/
    volatile unsigned int slic1_RingVoltEn:1;   /*--- Bit: 17 ---*/
    volatile unsigned int reserved2:17;          /*--- Bit: 0:16 ---*/
} reg_global_misc_bits_t;
#endif/*--- #else ---*//*--- #ifndef __BIG_ENDIAN ---*/

typedef union  {
    volatile unsigned int r;
    reg_global_misc_bits_t b;
} reg_global_misc_t;

#ifndef __BIG_ENDIAN
/*--- Integration-POTS: IA3222  ---*/
typedef struct {
    volatile unsigned int PWD:1;        /*--- Bit 0 ---*/
    volatile unsigned int SGAIN:1;      /*--- Bit 1 ---*/
    volatile unsigned int LSR:1;        /*--- Bit 2 ---*/
    volatile unsigned int OFH:1;        /*--- Bit 3 ---*/
    volatile unsigned int LP2:1;        /*--- Bit 4 ---*/
    volatile unsigned int LP3:1;        /*--- Bit 5 ---*/
    volatile unsigned int LP4:1;        /*--- Bit 6 ---*/
    volatile unsigned int LP5:1;        /*--- Bit 7 ---*/
    volatile unsigned int REVID:1;      /*--- Bit 8 ---*/
    volatile unsigned int Reserved1:1;  /*--- Bit 9 ---*/
    volatile unsigned int LP0:1;        /*--- Bit 10 ---*/
    volatile unsigned int LP1:1;        /*--- Bit 11 ---*/
    volatile unsigned int RTH0:1;       /*--- Bit 12 ---*/
    volatile unsigned int RTH1:1;       /*--- Bit 13 ---*/
    volatile unsigned int LTH0:1;       /*--- Bit 14 definiert mit Hw: muss 1 sein, sonst kein Integration (mit Analog-Frontend) ---*/
    volatile unsigned int LTH1:1;       /*--- Bit 15 ---*/
    volatile unsigned int LP:1;         /*--- Bit 16 read only ---*/
    volatile unsigned int LACT:1;       /*--- Bit 17 read only ---*/           
    volatile unsigned int LIU:1;        /*--- Bit 18 read only ---*/  
    volatile unsigned int RNG:1;        /*--- Bit 19 read only ---*/ 
    volatile unsigned int F0:1;         /*--- Bit 20 ---*/
    volatile unsigned int F1:1;         /*--- Bit 21 ---*/
    volatile unsigned int F2:1;         /*--- Bit 22 ---*/
    volatile unsigned int Reserved2:1;  
    volatile unsigned int RngCnt:4;     /*--- Bit 24-27 Aufloesung mit 5 msec ---*/
    volatile unsigned int Reserved3:4;  
} reg_iapots_bits_cfg_t;
#else/*--- #ifndef __BIG_ENDIAN ---*/
typedef struct {
    volatile unsigned int Reserved3:4; 
    volatile unsigned int RngCnt:4;     /*--- Aufloesung mit 5 msec ---*/
    volatile unsigned int Reserved2:1; 
    volatile unsigned int F2:1;
    volatile unsigned int F1:1;
    volatile unsigned int F0:1;
    volatile unsigned int RNG:1;   /*--- read only ---*/ 
    volatile unsigned int LIU:1;   /*--- read only ---*/  
    volatile unsigned int LACT:1;  /*--- read only ---*/           
    volatile unsigned int LP:1;    /*--- read only ---*/
    volatile unsigned int LTH1:1;
    volatile unsigned int LTH0:1;  /*--- definiert mit Hw: muss 1 sein, sonst kein Integration (mit Analog-Frontend) ---*/
    volatile unsigned int RTH1:1;
    volatile unsigned int RTH0:1;
    volatile unsigned int LP1:1;
    volatile unsigned int LP0:1;
    volatile unsigned int Reserved1:1;
    volatile unsigned int REVID:1;
    volatile unsigned int LP5:1;
    volatile unsigned int LP4:1;
    volatile unsigned int LP3:1;
    volatile unsigned int LP2:1;
    volatile unsigned int OFH:1;
    volatile unsigned int LSR:1;
    volatile unsigned int SGAIN:1;
    volatile unsigned int PWD:1;
} reg_iapots_bits_cfg_t;
#endif/*--- #else ---*//*--- #ifndef __BIG_ENDIAN ---*/

typedef union  {
    volatile unsigned int r;
    reg_iapots_bits_cfg_t b;
} reg_iapots_cfg_t;

int fpga_is_initialized( void ); 

#define MAX_CHAN 10         /* Anzahl der virtuellen Channel, die von der BLK-Ebene angefordert werden können */ 
#if (CONFIG_FBOX_UBIK2 == 3)
#define MAX_OPEN_CHAN MAX_CHAN 
#else 
#define MAX_OPEN_CHAN 2     
#endif

/*-------------------------------------------------------------------------------------*\
 * EXTERN
\*-------------------------------------------------------------------------------------*/
extern int FirstABCodecSlot;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(AR7_FON2)
extern void Set_ExternalTone_FPGA(int Slot, int Value);
extern int Set_Powerdown_FPGA(void);
#endif /*--- #if defined(AR7_FON2) ---*/
#if defined(_USE_POTS_)
extern int Init_POTS_FPGA(void);
extern void Set_POTS_Line_FPGA(int Slot, int Linestate);
extern void Set_POTS_Timeslot_FPGA(int Slot, char R1_Timeslot, char X1_Timeslot);
extern unsigned int Get_POTS_LineState_FPGA(int Slot);
extern unsigned int Get_POTS_E1_Active( int slot);
extern unsigned int GetLMR_POTS_FPGA(int Slot); 
extern int SetDTMF_TGS_POTS_FPGA(int Slot, char DTMFTone);
extern void Set_POTS_ForceEC_FPGA(int Slot, char force_ec);
#endif /*--- #if defined(_USE_POTS_) ---*/
extern void Set_HwWidebandMode_FPGA(int Slot, int Mode);
extern void Set_DTMF_NT_FPGA(int BChan, char DTMFTone, char Gainmode);
void Set_Equalizer_FPGA(int BChan, char GainLow, char GainMid, char GainHigh);
int ChannelControl_FPGA(unsigned char *CtrlData);
extern int Init_FPGA( void );
extern void Reset_FPGA( void );
extern int Start_FPGA( void ); 
extern unsigned char *GetSlicError_FPGA( void ); 
extern unsigned int Handle_Ints_FPGA( int PendingInt ); 
extern unsigned int GetLMR_FPGA( int Slot, int DetectLevel ); 
extern unsigned char GetDTMF_FPGA( int Slot ); 
extern int GetSlots_FPGA( void );
extern int SetDTMF_TGS_FPGA( int Slot, char DTMFTone ); 
extern void Set_ExternalTone_FPGA( int bchan, int Value );
extern void ChangeState_FPGA( int Slot, unsigned int NewState ); 
extern void Set_Timeslot_FPGA( int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot ); 
extern void V23Sendstart_FPGA( int Slot, unsigned char *data, int CLIP_OFFHOOK ); 
extern int V23Sendrunning_FPGA( int Slot ); 
extern void V23Sendstop_FPGA( int Slot ); 
extern void SetStatusLED_FPGA( unsigned int StatusLED, char OnOff ); 
#ifdef __cplusplus
}
#endif
#endif 
