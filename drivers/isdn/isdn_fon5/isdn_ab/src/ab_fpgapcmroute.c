/*--------------------------------------------------------------------------------*\
 * Nutzt den PCM-Router 
\*--------------------------------------------------------------------------------*/

#include <linux/param.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/ar7wdt.h>

#if CONFIG_FBOX_UBIK2 == 4 
#include <linux/pcmlink_ul.h>
#include <linux/avm_debug.h>
#define fpga_read(a)     pcmlink_ul_readregister(a)
#define fpga_write(a, b, c) pcmlink_ul_writeregister(a, b, c)
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include <linux/ubik2_ul.h>
#define pcmlink_ul_activity(a, b)
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h>
#endif /*--- #ifdef CONFIG_AVM_POWERMETER ---*/
#include "ab_cpu.h"

#include "critical.h"
#include "ab_timer.h"

#include <linux/string.h>  
#include "capidef.h"
#include "analogab.h"
/*--- #include "ab_debug.h" ---*/
#include "ab_fpga.h"
#include "blk_priv.h"

#if CONFIG_FBOX_UBIK2 == 4 
#include <linux/pcmroute.h>
#else/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
#include "pcmroute.h"
#endif/*--- #else ---*//*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/

/*--- #undef NDEBUG ---*/
#if !defined(NDEBUG)
#define DEBUG_TRC_ABFPGAPCMROUTE

#define DBG_ERR(arg...)          CA_PRINTF(arg)
#else /*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg...)
#endif/*--- #else  ---*//*--- #if !defined(NDEBUG) ---*/

#if defined(DEBUG_TRC_ABFPGAPCMROUTE)
#define DBG_TRC_POTS(arg...)      DBG_ERR(arg)
/*--- #define DBG_TRC_POTS(arg...)      ---*/
#define DBG_TRC_TIMESLOTS(arg...) DBG_ERR(arg)
/*--- #define DBG_TRC_TIMESLOTS(arg...) ---*/
#define DBG_TRC_SLICS(arg...)     DBG_ERR(arg)
/*--- #define DBG_TRC_SLICS(arg...)    ---*/
#define DBG_TRC(arg...)           DBG_ERR(arg)
/*--- #define DBG_TRC(arg...)         ---*/
#else /*--- #if defined(DEBUG_TRC_ABFPGAPCMROUTE) ---*/
#define DBG_TRC_POTS(arg...)     
#define DBG_TRC_TIMESLOTS(arg...)
#define DBG_TRC_SLICS(arg...)   
#define DBG_TRC(arg...)        
#endif/*--- #else  ---*//*--- #if defined(DEBUG_TRC_ABFPGAPCMROUTE) ---*/

#if defined(_V23CLIP_)
#include "v23pcm.h" 
#endif/*--- #if defined(_V23CLIP_) ---*/

#if defined(_USE_POTS_)
#include "clip_rx.h"
int FirstPotsCodecSlot = -1;
int MaxPotsCodecSlot   = -1; 
int FirstABCodecSlot   = -1;
int MaxABCodecSlot     = -1;
#endif /*--- #if defined(_USE_POTS_) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef struct {
    int n_slics;
    int n_pots;
} ab_config_t;

static ab_config_t g_ab_config = { -1, -1 };

static unsigned int AB_State[MAX_SLOTS];
static unsigned int POTS_State[1];
static unsigned int POTS_LastLP;        /*--- die Linepolarity ist absolut, wir duerfen aber immer nur Change mitteilen ---*/
static unsigned int POTS_RngCntValid;   
static unsigned int POTS_RngCnt;   

/* Byte 1...n: Status der slics, Byte 0: Anzahl der Slots */ 
static unsigned char SLIC_Error_[1 + MAX_SLOTS + MAX_ROUTING_SLOTS];
static unsigned char *SLIC_Error_slot = &SLIC_Error_[1];
static unsigned int NoSLICSlots = (unsigned int)(-1);
static int ringtoggle[MAX_SLOTS];

int FPGA_initialized = FALSE;
int POTS_initialized = FALSE;
unsigned int ISDN_Exist = 0;
static unsigned char saved_slot_idx[MAX_SLOTS + MAX_ROUTING_SLOTS]; /*--- sink_slot bei virtuelle Slots merken ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_ab( int slot ) {
    if ( -1 < FirstABCodecSlot)
        if ( slot >= FirstABCodecSlot && slot < MaxABCodecSlot )
            return TRUE;
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int slot_is_pots( int slot ) {
    if ( -1 < FirstPotsCodecSlot ) {
        assert( FirstPotsCodecSlot <= MaxPotsCodecSlot );
        if ( slot >= FirstPotsCodecSlot && slot < MaxPotsCodecSlot )
            return TRUE;
    }
    return FALSE;
}
/*-------------------------------------------------------------------------------------*\
 * Nicht blockieren! Wegen PCM-Register Zugriff
\*-------------------------------------------------------------------------------------*/
static void ab_sleep( unsigned long ms ) {
    ms *= HZ;
    ms /= 1000;
    ms += 1;
    set_task_state(current, TASK_UNINTERRUPTIBLE);
    schedule_timeout(ms);
}
/*--------------------------------------------------------------------------------*\
 * Codecs über FPGA-Register global an/ausschalten
\*--------------------------------------------------------------------------------*/
static inline void codecs_reset(unsigned int on) {
    reg_common_codec_cfg_t s_reg_common_codec, mask;

    s_reg_common_codec.b.reset = on ? 0 : 1;
    mask.r = 0;
    mask.b.reset = 1;
    fpga_write( REG_CODEC_COMMON, s_reg_common_codec.r, mask.r); 
}
#if CONFIG_FBOX_UBIK2 == 4 
/*--------------------------------------------------------------------------------*\
 ab Speedport W503 ist ein RingVoltEn notwendig an: (RING | CLIP)
 sonst aus
\*--------------------------------------------------------------------------------*/
static void slic_ringvolt_enable(int slot, int onoff){
    reg_global_misc_t reg, mask;
    mask.r = 0;
    DBG_TRC_SLICS( "{%s}(%d) %s\n", __func__, slot, onoff == ON ? "ON" : "OFF" );
    switch(slot - FirstABCodecSlot) {
        case 0: 
            reg.b.slic1_RingVoltEn  = onoff; 
            mask.b.slic1_RingVoltEn = 1; 
            break;
        case 1: 
            reg.b.slic2_RingVoltEn  = onoff; 
            mask.b.slic2_RingVoltEn = 1; 
            break;
        case 2: 
            reg.b.slic3_RingVoltEn  = onoff; 
            mask.b.slic3_RingVoltEn = 1; 
            break;
        default: assert(0);
    }
    fpga_write( REG_GLOBAL_MISC, reg.r, mask.r);
}
#endif/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void slic_enable_ring( int slot, int onoff ) {
    reg_gpio_t s_reg_gpio, mask;

    assert( onoff == ON || onoff == OFF ); 
    DBG_TRC_SLICS( "{%s}(%d) %s\n", __func__, slot, onoff == ON ? "ON" : "OFF" );
    assert(FirstABCodecSlot > -1);
    
    mask.r = 0;
    switch(slot - FirstABCodecSlot) {
        case 0: 
            s_reg_gpio.b.slic1_EN48V = onoff; 
            mask.b.slic1_EN48V = 1; 
            break;
        case 1: 
            s_reg_gpio.b.slic2_EN48V = onoff; 
            mask.b.slic2_EN48V = 1; 
            break;
        case 2: 
            s_reg_gpio.b.slic3_EN48V = onoff; 
            mask.b.slic3_EN48V = 1; 
            break;
        default: assert(0);
    }
    fpga_write( REG_OUT, s_reg_gpio.r, mask.r);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void slic_tariff_unit(int slot, int val){
    reg_codec_cfg_t s_reg_codec, mask;
    unsigned int reg;

    DBG_TRC_SLICS( "{%s}(%d) %u\n", __func__, slot, val);  
    assert(FirstABCodecSlot > -1);
    mask.r = 0;
    s_reg_codec.b.slic_tariff_unit_counter = val;
    mask.b.slic_tariff_unit_counter        = 1;
    switch(slot - FirstABCodecSlot) {
        case 0: reg = REG_CODEC_SLIC1; break;
        case 1: reg = REG_CODEC_SLIC2; break;
        case 2: reg = REG_CODEC_SLIC3; break;
        default: 
            assert(0);
            return;
    }
    fpga_write( reg, s_reg_codec.r, mask.r);
}
/*-------------------------------------------------------------------------------------*\
 * sets RING_A, RING_B
\*-------------------------------------------------------------------------------------*/
static void slic_set_ring( int slot, int a, int b ) {
    reg_gpio_t s_reg_gpio, mask;

    DBG_TRC_SLICS( "{%s}(%d) %u %u\n", __func__, slot, a, b );  
    assert(FirstABCodecSlot > -1);

    mask.r = 0;
    switch(slot - FirstABCodecSlot) {
        case 0: 
            s_reg_gpio.b.slic1_nRINGA = a;
            s_reg_gpio.b.slic1_nRINGB = b;
            mask.b.slic1_nRINGA = 1;
            mask.b.slic1_nRINGB = 1;
            break;
        case 1:
            s_reg_gpio.b.slic2_nRINGA = a;
            s_reg_gpio.b.slic2_nRINGB = b;
            mask.b.slic2_nRINGA = 1;
            mask.b.slic2_nRINGB = 1;
            break;
        case 2:
            s_reg_gpio.b.slic3_nRINGA = a;
            s_reg_gpio.b.slic3_nRINGB = b;
            mask.b.slic3_nRINGA = 1;
            mask.b.slic3_nRINGB = 1;
            break;
        default: 
            assert(0);
            return;
    }
    fpga_write( REG_OUT, s_reg_gpio.r, mask.r);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void slic_toggle_ring( int slot ) {
    reg_gpio_t s_reg_gpio, mask;

    /* DBG_TRC("{%s}(%d)\n", __func__, slot ); */
    assert(FirstABCodecSlot > -1);
        
    s_reg_gpio.r = fpga_read(REG_OUT);
    mask.r = 0;
    switch(slot - FirstABCodecSlot) {
        case 0: 
            s_reg_gpio.b.slic1_nRINGA = !s_reg_gpio.b.slic1_nRINGA;
            s_reg_gpio.b.slic1_nRINGB = !s_reg_gpio.b.slic1_nRINGB;
            mask.b.slic1_nRINGA = 1;
            mask.b.slic1_nRINGB = 1;
            break;
        case 1:
            s_reg_gpio.b.slic2_nRINGA = !s_reg_gpio.b.slic2_nRINGA;
            s_reg_gpio.b.slic2_nRINGB = !s_reg_gpio.b.slic2_nRINGB;
            mask.b.slic2_nRINGA = 1;
            mask.b.slic2_nRINGB = 1;
            break;
        case 2:
            s_reg_gpio.b.slic3_nRINGA = !s_reg_gpio.b.slic3_nRINGA;
            s_reg_gpio.b.slic3_nRINGB = !s_reg_gpio.b.slic3_nRINGB;
            mask.b.slic3_nRINGA = 1;
            mask.b.slic3_nRINGB = 1;
            break;
        default: 
            assert(0);
    }
    fpga_write( REG_OUT, s_reg_gpio.r, mask.r);
}
/*-------------------------------------------------------------------------------------*\
 * level of hook input of slict no. slot  
 * pin is LOW active
\*-------------------------------------------------------------------------------------*/
static int slic_get_hook_state( int slot ) {
    int hook = 0;
    reg_gpio_t s_reg_gpio;
    assert(FirstABCodecSlot > -1);

    s_reg_gpio.r = fpga_read( REG_IN );
    switch(slot - FirstABCodecSlot) {
        case 0: 
            hook = s_reg_gpio.b.slic1_OFFHOOK;
            break;
        case 1:
            hook = s_reg_gpio.b.slic2_OFFHOOK;
            break;
        case 2:
            hook = s_reg_gpio.b.slic3_OFFHOOK;
            break;
        default: 
            assert(0);
    }
    hook = hook == 1 ? _ONHOOK : _OFFHOOK;

#if !defined(NDEBUG)
    {
    static unsigned long hook_state[MAX_SLOTS] = { 0x80 };
    if ( hook_state[slot] & 0x80 ) {    
        DBG_TRC_SLICS("{%s}(%u) %s\n", __func__, slot, hook == _OFFHOOK ? "_OFFHOOK" : "_ONHOOK"); 
        hook_state[slot] = hook & 1;
    } else if ( hook_state[slot] ^ hook ) {
        DBG_TRC_SLICS("{%s}(%u) %s\n", __func__, slot, hook == _OFFHOOK  ? "_OFFHOOK" : "_ONHOOK"); 
        hook_state[slot] = hook;
    }
    }
#endif    
    return hook;
}

#define CHECK_OFFHOOK(slotx, ringa, ringb, env48v)                              \
    if ( _OFFHOOK == slic_get_hook_state( slotx ))                              \
    {                                                                           \
        reg_gpio_t s_reg_gpio, dir_mask;                                        \
        dir_mask.r = 0;                                                         \
        s_reg_gpio.b.ringb     = IN;                                            \
        s_reg_gpio.b.ringa     = IN;                                            \
        s_reg_gpio.b.env48v    = OFF;                                           \
        dir_mask.b.ringb       = 1;                                             \
        dir_mask.b.ringa       = 1;                                             \
        dir_mask.b.env48v      = 1;                                             \
        fpga_write( REG_DIR, s_reg_gpio.r, dir_mask.r);                         \
        fpga_write( REG_OUT, s_reg_gpio.r, dir_mask.r);                         \
        SLIC_Error_slot[slotx - FirstABCodecSlot] = SLIC_ERROR_NOSLIC;          \
        DBG_ERR("{%s} NO_SLIC found: %u\n", __func__ , slotx);                  \
    } else {                                                                    \
        reg_gpio_t dir_mask;                                                    \
        dir_mask.r = 0;                                                         \
        s_reg_gpio.b.ringb     = RING_B_ACTIVE;                                 \
        s_reg_gpio.b.ringa     = RING_A_ACTIVE;                                 \
        s_reg_gpio.b.env48v    = OFF;                                           \
        dir_mask.b.ringb       = 1;                                             \
        dir_mask.b.ringa       = 1;                                             \
        dir_mask.b.env48v      = 1;                                             \
        fpga_write( REG_OUT, s_reg_gpio.r, dir_mask.r );                        \
        N_SLICS++;                                                              \
    }                                                                           

/*-------------------------------------------------------------------------------------*\
 * Returnwert: Anzahl der detektierten Slics
\*-------------------------------------------------------------------------------------*/
static int slics_reset(void) {
    reg_gpio_t s_reg_gpio, mask;
    int slot;
    N_SLICS = 0;

    DBG_TRC_SLICS( "{%s}\n", __func__ );
    mask.r           = 0;

    if(N_POTS == 0) {
        return 0;
    }
#if(CONFIG_FBOX_UBIK2 == 4)
    /*--- SLIC-Enable ---*/
    s_reg_gpio.r           = 0;
    s_reg_gpio.b.slic1_on  = 1;
    s_reg_gpio.b.slic2_on  = 1;
    mask.r           = s_reg_gpio.r;
    fpga_write(REG_OUT, s_reg_gpio.r, mask.r); /*--- wird auch im DIR-Register gesetzt! ---*/
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
    /*--- AB zaehlt nach POTS-Slots , hier schon temporaer setzen, da von Fkt. slic_... benoetigt ---*/
    FirstABCodecSlot = N_POTS; 
    slot             = FirstABCodecSlot;
    /*--- SLIC1 ---*/
    s_reg_gpio.b.slic1_OFFHOOK    = IN,  mask.b.slic1_OFFHOOK    = 1;
    s_reg_gpio.b.slic1_nRINGB     = OUT, mask.b.slic1_nRINGB     = 1;
    s_reg_gpio.b.slic1_nRINGA     = OUT, mask.b.slic1_nRINGA     = 1;
    s_reg_gpio.b.slic1_EN48V      = OUT, mask.b.slic1_EN48V      = 1;
    /*--- SLIC2 ---*/
    s_reg_gpio.b.slic2_OFFHOOK    = IN,  mask.b.slic2_OFFHOOK    = 1;
    s_reg_gpio.b.slic2_nRINGB     = OUT, mask.b.slic2_nRINGB     = 1;
    s_reg_gpio.b.slic2_nRINGA     = OUT, mask.b.slic2_nRINGA     = 1;
    s_reg_gpio.b.slic2_EN48V      = OUT, mask.b.slic2_EN48V      = 1;
    /*--- SLIC3 ---*/
    s_reg_gpio.b.slic3_OFFHOOK    = IN,  mask.b.slic3_OFFHOOK    = 1;
    s_reg_gpio.b.slic3_nRINGB     = OUT, mask.b.slic3_nRINGB     = 1;
    s_reg_gpio.b.slic3_nRINGA     = OUT, mask.b.slic3_nRINGA     = 1;
    s_reg_gpio.b.slic3_EN48V      = OUT, mask.b.slic3_EN48V      = 1;
    fpga_write(REG_DIR, s_reg_gpio.r, mask.r);

    /* TEST: SLIC vorhanden? auf hochohmig setzen -> wenn offhook -> noslic */ 
    slic_set_ring( slot, RING_A_TEST, RING_B_TEST );
    slic_set_ring( slot + 1, RING_A_TEST, RING_B_TEST );
    slic_set_ring( slot + 2, RING_A_TEST, RING_B_TEST );
    ab_sleep(200);
    SLIC_Error_slot[slot + 0 - FirstABCodecSlot] = SLIC_NOERROR;
    SLIC_Error_slot[slot + 1 - FirstABCodecSlot] = SLIC_NOERROR;
    SLIC_Error_slot[slot + 2 - FirstABCodecSlot] = SLIC_NOERROR;
    CHECK_OFFHOOK(slot + 0, slic1_nRINGA, slic1_nRINGB, slic1_EN48V);
    CHECK_OFFHOOK(slot + 1, slic2_nRINGA, slic2_nRINGB, slic2_EN48V);
    CHECK_OFFHOOK(slot + 2, slic3_nRINGA, slic3_nRINGB, slic3_EN48V);

    /*--- es gibt max. 3 ---*/ 
    SLIC_Error_slot[slot + 3 - FirstABCodecSlot] = SLIC_ERROR_NOSLIC;
    codecs_reset(ON);  /* Einschalten common reset, wenn beide codecs aus sind */ 
    if(N_SLICS == 0) {
        /*--- wieder reseten ---*/
        FirstABCodecSlot = -1;
    }
    MaxABCodecSlot   = FirstABCodecSlot + N_SLICS;
    DBG_TRC_SLICS( "{%s} done, %d available\n", __func__, N_SLICS );
    return ( unsigned ) N_SLICS;
}
#define IA3222_BitSet(a, val)    iacfg.b.a = val, iamask.b.a = 1
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void pots_reset( void ) {
    reg_gpio_t s_reg_gpio, mask;

    if ( N_POTS > 0 ) {
        FirstPotsCodecSlot = POTS_SLOT; 
        MaxPotsCodecSlot = FirstPotsCodecSlot + N_POTS; 
    } else {
        DBG_TRC_POTS( "{%s} done, no POTS available, FirstPots: %d, LastPots: %d\n", __func__,  FirstPotsCodecSlot, MaxPotsCodecSlot);
        return ;
    }

    if(FPGA_POTS_IA3222()) {
        reg_iapots_cfg_t iacfg, iamask;
        iamask.r   = 0;
        IA3222_BitSet(OFH, 0);  /*-- ONHOOK ---*/
        IA3222_BitSet(LSR, 0);
        IA3222_BitSet(SGAIN, 0);
        IA3222_BitSet(PWD, 0);
        IA3222_BitSet(LP5, 0),  IA3222_BitSet(LP4, 1);                             /*--- see IA3222 Register-Set ---*/
        IA3222_BitSet(LP3, 1),  IA3222_BitSet(LP2, 0), IA3222_BitSet(LP0, 0);      /*--- see IA3222 Register-Set ---*/
        IA3222_BitSet(LTH1, 0), IA3222_BitSet(LTH0, 1);                            /*--- see IA3222 Register-Set ---*/
        IA3222_BitSet(RTH1, 0), IA3222_BitSet(RTH0, 1);                            /*--- see IA3222 Register-Set ---*/
        IA3222_BitSet(F2, 0),   IA3222_BitSet(F1, 1),  IA3222_BitSet(F0, 0);       /*--- see IA3222 Register-Set ---*/
        fpga_write(REG_IAPOTS, iacfg.r, iamask.r); 
        return;
    }
    /*--- Claire-Chip:  ---*/
    mask.r       = 0;
    s_reg_gpio.b.pots_OFFHOOK_IN = IN;
    s_reg_gpio.b.pots_OFFHOOK    = OUT;
    s_reg_gpio.b.pots_CID        = OUT;
    s_reg_gpio.b.pots_RING       = IN;
    mask.b.pots_OFFHOOK_IN = 1;
    mask.b.pots_OFFHOOK    = 1;
    mask.b.pots_CID        = 1;
    mask.b.pots_RING       = 1;
    fpga_write( REG_DIR, s_reg_gpio.r, mask.r ); 
    
    mask.r       = 0;
    s_reg_gpio.b.pots_OFFHOOK    = POTS_ONHOOK;
    s_reg_gpio.b.pots_CID        = 1;
    mask.b.pots_OFFHOOK          = 1;
    mask.b.pots_CID              = 1;
    fpga_write(REG_OUT, s_reg_gpio.r, mask.r); 

    mask.r                 = 0;
    s_reg_gpio.r           = fpga_read( REG_EDGE_CTRL ); 
    s_reg_gpio.b.pots_RING = POTS_RING_EDGE;
    mask.b.pots_RING       = 1;
    fpga_write(REG_EDGE_CTRL, s_reg_gpio.r, mask.r); 

    s_reg_gpio.b.pots_RING = 1; /* w1c */ 
    fpga_write(REG_EDGE_DETECT, s_reg_gpio.r, mask.r); 

    DBG_TRC_POTS( "{%s} done, FirstPots: %d, LastPots: %d\n", __func__,  FirstPotsCodecSlot, MaxPotsCodecSlot);
}
/*-------------------------------------------------------------------------------------*\
 * Returnwert verodert 0x1: Isdn existiert
 *            verodert 0x2: Analog existiert
 *            verodert 0x10: no EMIF
\*-------------------------------------------------------------------------------------*/
static unsigned Check_FPGATyp(void) {
    unsigned int hwsupport;
 
    hwsupport = FPGA_HardwareSupport();
    if(hwsupport & 0x2) {
         N_POTS = 1;     /*--- N_SLICS wird in slic_reset ermittelt ---*/
    } else {
        N_POTS = 0;
    }
    DBG_ERR("{%s} fpga support %s %s\n", __func__, (hwsupport & 0x2) ? "analog" : "", (hwsupport & 0x1) ? "ISDN" : "");
    ISDN_Exist = (hwsupport & 0x1) | BLK_DECTExists();
#ifdef CONFIG_AVM_POWERMETER
    PowerManagmentRessourceInfo(powerdevice_dect, BLK_DECTExists() ? 100 : 0);
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
    return (hwsupport & 0x12) | ISDN_Exist;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Reset_FPGA(void) {
#if (CONFIG_FBOX_UBIK2 == 4)
    /*--- vorerst 7270 ---*/
#define TRY_COUNT   3
    int try = TRY_COUNT;
    int hw_slics  = (FPGA_HardwareSupport() >> 2) & 0x3;
    while((slics_reset() < hw_slics)) {
        if(--try == 0) {
#if defined(CONFIG_AVM_WATCHDOG)
            if(ar7wdt_no_reboot == 0)
#endif/*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/
                                       {
                panic("hardware-error: find only %d slics - bye bye\n", N_SLICS);
            }
            return;
        }
        printk(KERN_ERR"hardware-error: find only %d slics - try it again\n", N_SLICS);
    }
#else
    slics_reset();
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
    pots_reset();
#ifdef CONFIG_AVM_POWERMETER
    PowerManagmentRessourceInfo(powerdevice_analog, 0);
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
    return; 
}
/*-------------------------------------------------------------------------------------*\
 * Exportfunktionen Exportfunktionen Exportfunktionen Exportfunktionen Exportfunktionen
\*-------------------------------------------------------------------------------------*/
int Init_FPGA( void ) {
    if ( FPGA_initialized ) {
        return MAX_SLOTS;
    }
    memset(saved_slot_idx, 0xFF, sizeof(saved_slot_idx));

    if(Check_FPGATyp() == 0) {
        /*--- eine VOIP-Only Anlage ---*/
        printk(KERN_ERR"[isdn]no hardware found: voip-only\n");
    }
    Reset_FPGA( );
    FPGA_initialized = 1;
    DBG_TRC( "{%s} ... returned %d\n", __func__, MAX_SLOTS );
    DBG_ERR( "[build at %s, %s]\n", __DATE__, __TIME__ );
    
    return MAX_SLOTS; 
}
/*-------------------------------------------------------------------------------------*\
 * Vor.: slics_reset und pots_reset done
\*-------------------------------------------------------------------------------------*/
int Start_FPGA( void ) {
    int slot;

    if ( ! FPGA_initialized ) {
        assert( 0 ); 
        return ( NoSLICSlots & (( 1<<MAX_SLOTS ) - 1));
    }
    FPGA_ChannelCtrl(NULL);    /*--- trigger Channels ---*/
    pcmlink_ul_activity(PCMLINK_ACTIVITY_SLIC(1), 1); /*--- FS an, wegen SLIC-Test ---*/
    NoSLICSlots = (unsigned int)(-1);  /* set all slots to NOSLIC */ 
    for (slot = FirstABCodecSlot; slot < MaxABCodecSlot; slot++ ) {
        AB_State[slot]   = CODEC_POWERDOWN;
        ringtoggle[slot] = 0;
        if(slot_is_ab(slot)) {
            int slot_index = slot - FirstABCodecSlot;
            slic_set_ring( slot, RING_A_ACTIVE, RING_B_ACTIVE );
            if ( SLIC_Error_slot[slot_index] == SLIC_NOERROR )
            {
                DBG_TRC( "{%s}(%d) slic available\n", __func__, slot);
                NoSLICSlots &= ~( 1<<slot_index );
            }
        }
    }
    if(NoSLICSlots == (unsigned int)-1) {
        pcmlink_ul_activity(PCMLINK_ACTIVITY_SLIC(1), 0);  /*--- kein Slic gefunden ---*/
    }
    SLIC_Error_[0] = ( unsigned char ) MAX_SLOTS + MAX_ROUTING_SLOTS;
    DBG_ERR( "{%s} codecs: %d, slics: %d, all slots: %d\n", __func__, N_CODECS, N_SLICS, SLIC_Error_[0] ); 
    return ( NoSLICSlots & (( 1<<MAX_SLOTS ) - 1));
}
/*-------------------------------------------------------------------------------------*\
    wir periodisch alle 10 Msec aufegrufen
\*-------------------------------------------------------------------------------------*/
unsigned int Handle_Ints_FPGA( int PendingInt __attribute__((unused))) {
    int slot;
    unsigned int HOOKState = 0;
#ifdef CONFIG_AVM_POWERMETER
    unsigned int AB_InOffHook = 0;
    static unsigned int LastAB_InOffHook;
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/

    /*--- ul_channel_statechange();    ---*//*--- Ul-Chan-Countdown! ---*/
    if ( N_SLICS == 0 ) {
        return NoSLICSlots;
    }
    for ( slot = FirstABCodecSlot; slot<(int)MaxABCodecSlot; slot++ ) {
        /* ringing */
        if (( AB_State[slot] & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP | CODEC_RING )) {
            switch (*CountryAddrPtr) 
            { /*--- wir kommen alle 10 ms hier herein -> ---*/
#if 0
            /* Namibische Telefone verkraften auch 25Hz! */
            case _COUNTRY_NAM_: /* Namibia 16,67 Hz nur jedes 3. mal Togeln (60Hz)*/
                if (ringtoggle[slot] <= 3) {
                    ringtoggle[slot]++;
                    break;
                }
                if ( slic_get_hook_state( slot ) == _OFFHOOK ) {
                    if (ringtoggle[slot]++ >= 10) { /* OFFHOOK detection erst nach 100ms toggle */
                        HOOKState |= 1 << (slot - FirstABCodecSlot);
#ifdef CONFIG_AVM_POWERMETER
                        AB_InOffHook += 100;
#endif/*--- #ifdef CONFIG_AVM_POWERMETER ---*/
                    }
                } else {
                    ringtoggle[slot] = 1; /* reseten wegen Offhookdetection */
                }
                slic_toggle_ring( slot );
                break;
#endif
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
        } else if (ringtoggle[slot] < 4) { /* OFFHOOK detection erst nach 40ms */
            ringtoggle[slot]++;
        } else {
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
 * bchan soll TON1 oder TON2 empfangen 
 * ausschalten ueber ( Value & ( CODEC_TG1ON_TG2ON )) == 0 )
 * wenn chan schon von woanders empfaengt (es besteht ein Routing), dann ignorieren
 * Ton auch sendeseitig ( auf den Kanal, der von chan empfaengt) schalten
 \*-------------------------------------------------------------------------------------*/
void Set_ExternalTone_FPGA( int bchan, int Value) {
    unsigned int sink_idx, tone_idx;
    unsigned char Rx;

    FPGA_SlotIdxFromBChan(bchan, &sink_idx, NULL);
    PCMRoute_GetTimeSlot(sink_idx, &Rx, NULL);

    DBG_TRC("{%s} bchan %x Value %s %s %x sink_idx=%x rx_idx=%x %s\n", __func__, bchan, Value & CODEC_TG1ON ? "TG1_ON" : "",
                                                                 Value & CODEC_TG2ON ? "TG2_ON" : "",
                                                                 Value,
                                                                 sink_idx, Rx, 
                                                                 ((Rx == PCMROUTE_NO_HANDLE) || (sink_idx == Rx) ||  FPGA_IsExternalSlotIdx(Rx)) ? "" : " ->ignore"
                                                                 );


    if((Rx == PCMROUTE_NO_HANDLE) || (sink_idx == Rx) ||  FPGA_IsExternalSlotIdx(Rx)) {
        tone_idx = FPGA_SlotIdxFromCodecTone(Value);
        PCMRoute_SetTimeSlot(sink_idx, tone_idx, PCMROUTE_NO_HANDLE);
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char *GetSlicError_FPGA( void ) {
    DBG_TRC_SLICS( "{%s} 0x%X\n", __func__, SLIC_Error_[0]);
    return (unsigned char *) &SLIC_Error_[0];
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
int Init_POTS_FPGA(void) {
    DBG_TRC("{%s}\n", __func__);

    if ( ! FPGA_initialized ) {
        assert( FPGA_initialized );
        return 0; 
    }
    if ( FirstPotsCodecSlot == -1 || TRUE == POTS_initialized ) {
        DBG_ERR( "{%s} ignored ...\n", __func__ ); 
        return (MaxPotsCodecSlot - FirstPotsCodecSlot);
    }
    POTS_RngCntValid = 0;
    POTS_initialized = TRUE;
    DBG_TRC_POTS( "{%s} done, FirstPots: %d, number: %d\n", __func__, FirstPotsCodecSlot, MaxPotsCodecSlot - FirstPotsCodecSlot);
    assert( N_POTS == ( MaxPotsCodecSlot - FirstPotsCodecSlot ));
    return ( MaxPotsCodecSlot - FirstPotsCodecSlot );
}
#if defined(DEBUG_TRC_ABFPGAPCMROUTE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *name_pots_state(unsigned int mode) {
    switch(mode) {
        case ONHOOK_:            return "ONHOOK_";
        case ONHOOK_CLIP:        return "ONHOOK_CLIP";
        case OFFHOOK_REQ:        return "OFFHOOK_REQ";
        case OFFHOOK_OUT:        return "OFFHOOK_OUT";
        case OFFHOOK_OUT_RX_OFF: return "OFFHOOK_OUT_RX_OFF";
        case OFFHOOK_OUT_RX_ON:  return "OFFHOOK_OUT_RX_ON";
        case OFFHOOK_IN:         return "OFFHOOK_IN";
        case CONNECTED:          return "CONNECTED";
        case CONNECTED_CLIP_OH:  return "CONNECTED_CLIP_OH";
    }
    return "?";
}
#endif/*--- #if defined(DEBUG_TRC_ABFPGAPCMROUTE) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Set_POTS_Line_FPGA( int slot, int Linestate ) {
    reg_gpio_t s_reg_gpio, mask;
    reg_iapots_cfg_t iacfg, iamask;
    int pots_slot;
    static unsigned int PotsCompleteOff;
    unsigned int slot_idx;
    unsigned char Rx;

    if ( -1 >= FirstPotsCodecSlot ) {
        DBG_ERR("{%s}(%d) no POTS available\n", __func__, slot );
        return; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( pots_slot >= MaxPotsCodecSlot ) {
        DBG_ERR ( "{%s}(%d) slot invalid\n", __func__, slot );
        return;
    }
    assert((pots_slot - FirstPotsCodecSlot) < sizeof(POTS_State)/ sizeof(unsigned int));
    if((Linestate == ONHOOK_) &&  POTS_State[pots_slot - FirstPotsCodecSlot] == ONHOOK_) {
        /*--- doppelter ON-HOOK schaltet POTS komplett aus ---*/
        if(PotsCompleteOff == 0) {
            PotsCompleteOff = 1;
            DBG_TRC_POTS("{%s} POTS-Slot complete off\n", __func__);
            slot_idx = FPGA_SlotIdxFromCodecSlot(pots_slot);
            PCMRoute_SetSlotFeatureParam(slot_idx, SLOT_NO_EC, SLOT_NO_EC);
            PCMRoute_ReplaceRxTimeSlot(PCMROUTE_OFF, slot_idx);  /* alle Chans, die von POTS empfangen abschalten */ 
            PCMRoute_SetTimeSlot(slot_idx, PCMROUTE_OFF, PCMROUTE_OFF);  /*--- POTS komplett aus  ---*/
            pcmlink_ul_activity(PCMLINK_ACTIVITY_POTS, 0); /*--- FS aus, wenn POTS und Rest aus ---*/
        }
        return;
    }
    PotsCompleteOff = 0;
    if(Linestate && (POTS_State[pots_slot - FirstPotsCodecSlot] == (unsigned int)Linestate)) {
        return;
    }
    pcmlink_ul_activity(PCMLINK_ACTIVITY_POTS, 1); /*--- FS an, wenn POTS an ---*/
    DBG_TRC_POTS( "{%s}(%d/%d) %s -> %s\n", __func__, slot, pots_slot, name_pots_state( POTS_State[pots_slot - FirstPotsCodecSlot] ), name_pots_state( Linestate ));

    slot_idx = FPGA_SlotIdxFromCodecSlot(pots_slot);
    mask.r = 0, iamask.r = 0; 

    switch(Linestate) {
        case ONHOOK_: /* ON-Hook */
            if(FPGA_POTS_IA3222()) {
                IA3222_BitSet(OFH, 0);                       /*--- see IA3222 Register-Set ---*/
            } else {
                s_reg_gpio.b.pots_OFFHOOK = POTS_ONHOOK;
                s_reg_gpio.b.pots_CID     = 1;
                mask.b.pots_OFFHOOK       = 1;
                mask.b.pots_CID           = 1;
            }
            PCMRoute_RestoreRxTimeSlot(slot_idx);
            PCMRoute_RxOff(slot_idx, 0);
            SetDTMF_TGS_POTS_FPGA( pots_slot - FirstPotsCodecSlot, 0); /*--- DTMF-Generator aus  ---*/
            break;
        case ONHOOK_CLIP: /* ON-Hook CLIP-Erkennung */
            Block_InitCLIP( pots_slot - FirstPotsCodecSlot);  /* intern beginnen die pots bei 0 !!! */ 
            tuut_filter_init( pots_slot - FirstPotsCodecSlot);
            PCMRoute_SetTimeSlot(slot_idx, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE);
            if(FPGA_POTS_IA3222()) {
                IA3222_BitSet(OFH, 0);                       /*--- see IA3222 Register-Set ---*/
            } else {
                s_reg_gpio.b.pots_OFFHOOK    = POTS_ONHOOK;
                s_reg_gpio.b.pots_CID        = 0;
                mask.b.pots_OFFHOOK          = 1;
                mask.b.pots_CID              = 1;
            }
            break;
        case OFFHOOK_REQ: /* OFF-Hook Req */
            /*--- eine bestehende Connection z.B. durch FPGA_Open darf NICHT ueberschrieben werden (z.B AnrufBeantworter)! ---*/
            PCMRoute_GetTimeSlot(slot_idx, &Rx, NULL);
            if(Rx == PCMROUTE_NO_HANDLE) {
            	PCMRoute_SetTimeSlot(slot_idx, slot_idx, PCMROUTE_NO_HANDLE);
            }
            if(FPGA_POTS_IA3222()) {
                IA3222_BitSet(OFH, 1);                       /*--- see IA3222 Register-Set ---*/
            } else {
                s_reg_gpio.b.pots_OFFHOOK    = POTS_OFFHOOK;
                s_reg_gpio.b.pots_CID        = 0;  /* ??? */ 
                mask.b.pots_OFFHOOK          = 1;
                mask.b.pots_CID              = 1;
            }
            break;
        case OFFHOOK_OUT: /* OFF-Hook outgoing */
            tuut_filter_init( pots_slot - FirstPotsCodecSlot);
			PCMRoute_SetTimeSlot(slot_idx, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE);
            /*--- POTS empfaengt auch nichts mehr von den Quellen ---*/
            PCMRoute_RxOff(slot_idx, 1);
            break;
        case OFFHOOK_OUT_RX_OFF:
            /* POTS sendet nichts mehr an die Quellen (wegen reflektierten DTMF's etc.) - es gehen nur noch DTMF's raus  */ 
            PCMRoute_TxOff(slot_idx, 1);
            break;
        case OFFHOOK_OUT_RX_ON:
            /* POTS darf wieder senden und empfangen */ 
            PCMRoute_TxOff(slot_idx, 0);
            break;
        case OFFHOOK_IN: /* OFF-Hook incomming */
            tuut_filter_init( pots_slot - FirstPotsCodecSlot);
            break;
        case CONNECTED: /* Connected */
            /*--- ab hier erst darf POTS als Senke dienen ---*/
            PCMRoute_SetSlotFeatureParam(slot_idx, 0, SLOT_NO_EC);  /*--- EC an---*/
            PCMRoute_RestoreRxTimeSlot(slot_idx);
            PCMRoute_RxOff(slot_idx, 0);
            PCMRoute_TxOff(slot_idx, 0);
            break;
        case CONNECTED_CLIP_OH:
            /*--------------------------------------------------------------------------------*\
             * Anklopfen auf POTS-Leitung
            0.) Dual-Tone wurde waehrend Connect empfangen
            1.) es wird ueber POTS ein DTMF-'D' gesendet 
            2.) Verbindung <-> POTS kappen aber POTS weiter auf Listen
            3.) anschliessend wird die FSK ueber POTS detektiert
            4.) Verbindungen restaurieren
            5.) FSK-Generieren fuer Nebenstelle
            \*--------------------------------------------------------------------------------*/
            /*--- POTS empfaengt auch nichts mehr von den Quellen ---*/
            PCMRoute_SetTimeSlot(slot_idx, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE);
            /* alle die von POTS empfangen auf Ruhe schalten */ 
            PCMRoute_TxOff(slot_idx, 1);
            break;
    }
    POTS_State[pots_slot - FirstPotsCodecSlot] = Linestate;
    if(FPGA_POTS_IA3222() && iamask.r) {
        fpga_write(REG_IAPOTS, iacfg.r, iamask.r); 
        /*--- CA_PRINTF("IA322: write %x\n", iacfg.r & iamask.r); ---*/
    } else if(mask.r) {
        fpga_write(REG_OUT, s_reg_gpio.r, mask.r); 
    }
}
#if defined(DEBUG_TRC_ABFPGAPCMROUTE)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static char *name_ab_states(unsigned state, char *buf){
    buf[0] = 0;    
    if(state & CODEC_POWERDOWN) strcat(buf, "POWERDOWN ");
    if(state & CODEC_POWERUP)   strcat(buf, "POWERUP ");
    if(state & CODEC_RING)      strcat(buf, "RING ");
    if(state & CODEC_CLIP)      strcat(buf, "CLIP ");
    if(state & CODEC_POLREV)    strcat(buf, "POLREV ");
    if(state & CODEC_TG1ON)     strcat(buf, "TG1ON ");
    if(state & CODEC_TG2ON)     strcat(buf, "TG2ON ");
    if(state & CODEC_V23)       strcat(buf, "V23 ");
    if(state & CODEC_LEDON)     strcat(buf, "LEDON ");
    if(state & CODEC_PCMLOOP)   strcat(buf, "PCMLOOP ");
    if(state & CODEC_TGLOOP)    strcat(buf, "TGLOOP ");  
    if(state & CODEC_RXOFF)     strcat(buf, "RXOFF ");
    if(state & CODEC_CHARGE)    strcat(buf, "CHARGE ");  
    if(state & CODEC_LMR)       strcat(buf, "LMR ");  
    if(state & CODEC_TONE_ALERT)strcat(buf, "ALERT");  
    if(state & CODEC_TONE_BUSY) strcat(buf, "BUSY ");  
    if(state & CODEC_TONE_MOH)  strcat(buf, "MOH ");  
    return buf;
}
#endif/*--- #if defined(DEBUG_TRC_ABFPGAPCMROUTE) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ChangeState_FPGA( int slot, unsigned int NewState ) {
    unsigned change, switched_off;
    unsigned int slot_idx;
    unsigned int tone_idx;

    slot += FirstABCodecSlot;
    if (slot_is_ab(slot) == FALSE) {
        return;
    }
	change = (AB_State[slot] ^ NewState);
    if (change == 0) {
        if (AB_State[slot] == 0) {
            assert((slot >= 1) && (slot <= 3));
            pcmlink_ul_activity(PCMLINK_ACTIVITY_SLIC(slot), 0); /*--- FS aus, wenn SCLIx und Rest aus ---*/
            return;
        }
        return;
    }
    assert((slot >= 1) && (slot <= 3));
    pcmlink_ul_activity(PCMLINK_ACTIVITY_SLIC(slot), 1); /*--- FS an wenn SLICx an ---*/
	AB_State[slot] = NewState;
    switched_off = change & ~NewState;
#if defined(DEBUG_TRC_ABFPGAPCMROUTE)
    
    {
    static char act_str[160];
    static char on_str[160];
    static char off_str[160];
    unsigned int switched_on  = change & NewState;
    DBG_TRC_SLICS("{%s}(SLIC%u) ACT: %s ON: %s OFF: %s\n", __func__, slot, name_ab_states(NewState, act_str), name_ab_states(switched_on, on_str), name_ab_states(switched_off, off_str));
    }
#endif/*--- #if defined(DEBUG_TRC_ABFPGAPCMROUTE) ---*/
    slot_idx = FPGA_SlotIdxFromCodecSlot(slot);
    if(change & (CODEC_POWERUP | CODEC_RING | CODEC_CLIP | CODEC_POLREV | CODEC_TGLOOP | CODEC_CHARGE)){
        if (change & (CODEC_POWERUP | CODEC_POLREV | CODEC_RING)) {
            if ( NewState & CODEC_POLREV ) {
                slic_set_ring(slot, !RING_A_ACTIVE, !RING_B_ACTIVE);
            } else {
                slic_set_ring(slot, RING_A_ACTIVE, RING_B_ACTIVE);
            }
        }
        if( change & CODEC_CHARGE ) {
            slic_tariff_unit(slot, NewState & CODEC_CHARGE ? 1 : 0);
        }
        if(change & (CODEC_POWERUP | CODEC_RING)) {
            if(NewState & (CODEC_RING | CODEC_CLIP)) {
                DBG_TRC_SLICS("{%s}(SLIC%d) POWERUP-Change and RING/CLIP -> don't touch timeslots\n", __func__, slot);
            } else {
                FPGA_DTMFListen(slot_idx, 1);   /*--- DTMF-Parser an ---*/
                PCMRoute_SetTimeSlot(slot_idx, slot_idx, PCMROUTE_NO_HANDLE);
            }
        }
        if(change & (CODEC_POWERUP | CODEC_RING)) {
            ringtoggle[slot] = ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP ) ? 4 : 0; 
            slic_enable_ring( slot, ( NewState & ( CODEC_POWERUP | CODEC_RING )) == ( CODEC_POWERUP | CODEC_RING ) ? 1 : 0 );
        }
    }
#if CONFIG_FBOX_UBIK2 == 4 
    /*--- ab Speedport W503 ist ein RingVoltEn notwendig: an -> (RING | CLIP)  ---*/
    if(change & (CODEC_CLIP | CODEC_RING)) {
        int enable = (NewState & (CODEC_CLIP | CODEC_RING)) ? 1 : 0;
        slic_ringvolt_enable(slot, enable);
    }
#endif/*--- #if CONFIG_FBOX_UBIK2 == 4  ---*/
    /*--------------------------------------------------------------------------------*\
     * waehrend des Klingeln:
     * 1.) keine Daten fuer diese Quelle
     * 2.) keine Daten zur Senke (Hw-maessig ausschalten!) 
    \*--------------------------------------------------------------------------------*/
    if(change & CODEC_RING) {
       if (NewState & (CODEC_RING)) {
           PCMRoute_TxOff(slot_idx, 1);  /* dieser Quelle sendet ins nichts (da gerade RING) (Fall 1) */ 
       } else {  /* die channel, die daten von OFFTIMESLOT erhalten, auf FILV_CHANGE_STATE ->  wieder zurueckschalten */ 
           PCMRoute_TxOff(slot_idx, 0);  /* diese Quelle an alle seine Ziele  */ 
       }
    }
#if defined(PCMROUTE_SUPPORT_LMR)
    if( switched_off & CODEC_LMR ) {
        PCMRoute_LMR(slot_idx, 0);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
    /*--- Teste hier ob alles aus ist: ---*/
    if(NewState == 0){
        DBG_TRC_SLICS("{%s} SLIC%d complete off\n", __func__, slot);
        FPGA_DTMFListen(slot_idx, 0);   /*--- DTMF-Parser aus ---*/
        PCMRoute_SetTimeSlot(slot_idx, PCMROUTE_OFF, PCMROUTE_OFF);
        PCMRoute_ReplaceRxTimeSlot(PCMROUTE_OFF, slot_idx);  /* alle Chans, die vom SLIC empfangen abschalten */
        return;
    }
    if(change & CODEC_V23) {
        if ( NewState & CODEC_V23 ) {
            /*--- CLIP-Channel anschalten ---*/
            PCMRoute_SetTimeSlot(slot_idx, SLOTIDX_V23, PCMROUTE_OFF);

            if(patchvalue & PATCH_CLIP_BOOST) {
                if(NewState & CODEC_POWERUP) {
                    PCMRoute_v23_boost(0);
                } else {
                    PCMRoute_v23_boost(1); /*--- Patch fuer 504: im ONHOOK-Fall Clipsignal verstaerkt raussenden ---*/
                }
            }
            /*--- CLIP-ECHO der Nebenstelle zum Ziel verhindern (tritt auf bei: Rufweiterleiten ohne Makeln) ---*/
            PCMRoute_TxOff(slot_idx, 1);
        } else {
            /*--- alter Channel vor CLIP ---*/
            PCMRoute_TxOff(slot_idx, 0);
            PCMRoute_RestoreRxTimeSlot(slot_idx);
        }
    }
    if(change & CODEC_RXOFF) {
        if(NewState & CODEC_RXOFF) {
            /*--- Slic darf nur Ruhe empfangen ---*/
            PCMRoute_SetTimeSlot(slot_idx, SLOTIDX_SILENCE, PCMROUTE_NO_HANDLE);
        } else {
            /*--- alter Channel vor RXOFF ---*/
            PCMRoute_RestoreRxTimeSlot(slot_idx);
        }
    }
    if(change & CODEC_TGLOOP) {
        if(PCMRoute_IsConference(slot_idx, NULL, NULL)){
            /*--- wenn bereits verwendet Tone ignorieren ---*/
            DBG_TRC("{%s} ignore TGLOOP: slot_idx %x\n", __func__, slot_idx);
            return;
        }
        /*--- TGLOOP bedeutet, das die zu dieser Quelle gehoerige Senke die Toene bekommt  ---*/
        tone_idx = FPGA_SlotIdxFromCodecTone(NewState);
        if(tone_idx == PCMROUTE_OFF) {
            /*--- imlizit:  ---*/
            if(NewState & CODEC_RING) {
                /*--- Zustand Freizeichen + Klingeln: haessliche Krrrring (vom SLIC) zur Gegenstelle  unterdruecken ---*/
                DBG_TRC("{%s} Supress ugly RING: slot_idx %x\n", __func__, slot_idx);
                PCMRoute_TxOff(slot_idx, 1);
            }
            tone_idx = slot_idx;
        }
        PCMRoute_ReplaceRxTimeSlot(tone_idx, slot_idx);
        return;
    }
    if(change & CODEC_TG_MASK) {
        if(PCMRoute_IsConference(slot_idx, NULL, NULL)){
            /*--- wenn bereits verwendet Toene ignorieren ---*/
            DBG_TRC("{%s} ignore TGLOOP: slot_idx %x\n", __func__, slot_idx);
            return;
        }
        tone_idx = FPGA_SlotIdxFromCodecTone(NewState);
        if(tone_idx == PCMROUTE_OFF) {
            PCMRoute_RestoreRxTimeSlot(slot_idx);
        } else {
            PCMRoute_SetTimeSlot(slot_idx, tone_idx, PCMROUTE_NO_HANDLE);
        }
    }
    return; 
}
/*-------------------------------------------------------------------------------------*\
 * AUFBAU
 * ======
 * Set_POTS_Timeslot_FPGA (1) 0x0B 0x06              // Senden auf POTS gesperrt, Empfangen moeglich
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
void Set_POTS_Timeslot_FPGA( int pots_slot, char Rx1 __attribute__((unused)), char Tx1  __attribute__((unused))) {
    pots_slot += FirstPotsCodecSlot;

    DBG_TRC_POTS("{%s}(%d) 0x%X 0x%X\n", __func__, pots_slot, ( unsigned char ) Rx1, ( unsigned char ) Tx1);
    if ( ! slot_is_pots( pots_slot )) {
        DBG_TRC_POTS ( "{%s}(%d) no POTS available\n", __func__, pots_slot );
        return; 
    }
}
/*--------------------------------------------------------------------------------*\
 * ermittle ob POTS gesteckt
 * da Treshhold auf 30 V nur am echten POTS moeglich (nicht an Nebenstelle)
\*--------------------------------------------------------------------------------*/
unsigned int Get_POTS_E1_Active( int slot) {
    int pots_slot = slot + FirstPotsCodecSlot;
    if(pots_slot >= MaxPotsCodecSlot) {
        DBG_TRC_POTS( "{%s}(%d) slot invalid\n", __func__, slot );
        return 0;
    }
    if(FPGA_POTS_IA3222()) {
        reg_iapots_cfg_t iacfg;
        iacfg.r = fpga_read(REG_IAPOTS); 
        if(iacfg.b.LIU == 0) {
            return 1; 
        }
        return 0; 
    }
    /*--- no detection possible on Claire ---*/
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Get_POTS_LineState_FPGA( int slot ) {
	unsigned int i;
    reg_gpio_t s_reg_gpio, s_reg_gpio_edge, mask;
    int pots_slot;

  /*---   DBG_TRC_POTS("{%s} %d\n", __func__, slot); ---*/

    if ( -1 == FirstPotsCodecSlot ) {
        DBG_TRC_POTS( "{%s}(%d) no POTS available\n", __func__, slot );
        return 0; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( pots_slot >= MaxPotsCodecSlot ) {
        DBG_TRC_POTS( "{%s}(%d) slot invalid\n", __func__, slot );
        return 0;
    }
	i = 0;

    if(FPGA_POTS_IA3222()) {
        reg_iapots_cfg_t iacfg;
        iacfg.r = fpga_read(REG_IAPOTS); 
        if(iacfg.b.LIU == 0) {
            i |= 0x0100;  /* OFFHOOK done or ONHOOK Voltage avail  */
        } else {
            i |= 0x1000;  /* NoLine IA3222 can detect Noline in OnHook state  */
        }
        if(POTS_RngCntValid == 0) {
            if(iacfg.b.RngCnt == 12) POTS_RngCntValid = 1;
        }
        if(POTS_RngCntValid && (*CountryAddrPtr != _COUNTRY_NAM_)) {
            /*--- Messung genauer: es wird statt auf den RNG-Wert: auf den Zaehlercount geschaut ---*/
            if((iacfg.b.RngCnt >= 3) && (iacfg.b.RngCnt <= 10)) {
                POTS_RngCnt++;
                /*--- printk("iacfg.b.RngCnt: %d (%d) - %d\n", iacfg.b.RngCnt, iacfg.b.RNG, POTS_RngCnt); ---*/
                if(POTS_RngCnt > 7) {
                    i |= 0x1; 
                }
            } else {
                POTS_RngCnt = 0;
            }
        } else {
            /*--- printk("Rng Flag: %d %d\n", iacfg.b.RngCnt, iacfg.b.RNG); ---*/
            if(iacfg.b.RNG) {
                i |= 0x11; /* no-EMIF: ring of IA3222, because relaxed Timing for Ringdetection and Ghostringreject nessesary */ 
            }
        }
        if(POTS_LastLP != iacfg.b.LP) {
            i |= 0x2;  /*--- POLREV: without RING ---*/
        }
        POTS_LastLP = iacfg.b.LP ? 1 : 0;
#if !defined(CONFIG_MIPS_FUSIV)
    } else {
        s_reg_gpio.r = fpga_read( REG_IN ); 
        if ( s_reg_gpio.b.pots_OFFHOOK_IN == 0 ) 
        { /* OFFHOOK done */ 
            i |= 0x0100; 
        }
        s_reg_gpio_edge.r = fpga_read( REG_EDGE_DETECT ); 
        if ( s_reg_gpio_edge.b.pots_RING == 1 ){  /* edge detected */ 
#if CONFIG_FBOX_UBIK2 == 4 
            i |= 0x10; /*--- no-EMIF: because relaxed Timing for Ringdetection and Ghostringreject nessesary ---*/
#endif
            i |= 0x01; /* ring */ 
            mask.r = 0;
            /* write one to clear */ 
            s_reg_gpio_edge.b.pots_RING = 1;
            mask.b.pots_RING = 1;
            fpga_write( REG_EDGE_DETECT, s_reg_gpio_edge.r, mask.r); 
        }
#endif/*--- #if !defined(CONFIG_MIPS_FUSIV) ---*/
    }
#if !defined(NDEBUG)
	{
		static unsigned int old = ( unsigned int ) -1;
        if ( old == ( unsigned int ) -1 )
        {
            DBG_TRC_POTS( "{%s}(%d) RING %s OFFHOOK_ACKN: %s\n", __func__, pots_slot, i & 0x01 ? "ON" : "OFF", i & 0x0100 ? "ON" : "OFF" );
            old = i;
        }
        else
        {
            if (( i ^ old ) & 0x0101 ) {
                DBG_TRC_POTS( "{%s}(%d) 0x%04X RING %s OFFHOOK_ACKN: %s\n", __func__, pots_slot, i, i & 0x01 ? "ON" : "OFF", i & 0x0100 ? "ON" : "OFF" );
			    old = i;
            }
		}
	}
#endif 
	return i;
}
/*-------------------------------------------------------------------------------------*\
 * slot ist hier 0 fuer POTS
\*-------------------------------------------------------------------------------------*/
int SetDTMF_TGS_POTS_FPGA( int pots_slot, char DTMFTone ) {
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
    unsigned int slot_idx;

    slot_idx = FPGA_SlotIdxFromCodecSlot(pots_slot);
    if(slot_idx == PCMROUTE_NO_HANDLE) {
        return DTMF_DONE;
    }
    DBG_TRC_POTS("{%s} %d %c\n", __func__, slot_idx, DTMFTone ? DTMFTone : 'X');
    PCMRoute_DTMFGen(slot_idx, DTMFTone, 0x80); /*--- 0x80: RxOff auf POTS ignorieren ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
    return DTMF_DONE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_POTS_FPGA(int slot) {
    int pots_slot;
    DBG_TRC_POTS("{%s} %d\n", __func__, slot);
    if ( -1 == FirstPotsCodecSlot ) {
        DBG_TRC_POTS( "{%s}(%d) no POTS available\n", __func__, slot );
        return 0; 
    }
    pots_slot = slot + FirstPotsCodecSlot;
    if ( -1 >= pots_slot || pots_slot >= MaxPotsCodecSlot ) {
        DBG_TRC_POTS( "{%s}(%d) slot invalid\n", __func__, slot );
        return 0;
    }
    /* DBG( DID_TRC, ( "{%s} (%d)\n", __func__, slot )); */
    return 1; 
}
#endif /*--- #if defined(_USE_POTS_) ---*/
/*-------------------------------------------------------------------------------------*\
 * slot: 0..MAX_SLOTS: phys. slots (AB/POTS), > MAX_SLOTS: virtuelle slots zum Verschalten
 * Rx1,Tx1: Sender/Empfänger
 * Rx2: nur fuer 3pty
 * Tx2: ignorieren
 * AB <-> VOIP: zweimal gleicher slot, slot ist hier phys. slot, d.h. 0 == 0x80, 1 = 0x81, ..
 * ===========
 *  Set_Timeslot( 0, 8, 0xff )          // 8 -> 0x80  
 *  Set_Timeslot( 0, 0xff, 8 )          // 0x80  -> 8
 *  Set_Timeslot( 0, 0x0B, 0x80 )       // aus
 *
 * AB <-> AB
 * ===========
 *  Set_Timeslot( 0, 0x82, 0x80 0xFF )     // 0 <-  2 
 *  Set_Timeslot( 0, 0x80, 0x82 0xFF )     // 2 <-  0
 *  Set_Timeslot( 0, 0x0B, 0x80 )          // aus
 *  Set_Timeslot( 0, 0xFF, 0x80 )          // nur noch 0 <- 2
 *
 * AB <-> POTS
 * ===========
 *  Set_Timeslot_FPGA( 0, 0x46, 0x46 ) -> d.h. 0x80 in beide Richtungen mit pots verbinden 
 *  Set_Timeslot_FPGA( 0, 0x08 0x08 0xFF 0xFF ) ????
 *
 *  Set_Timeslot_FPGA( 0, 0xFF 0x80 0xFF 0xFF )  Rx don't change, Tx ausschalten 
 *
 *
 * !! fuer ISDN: slot ist virtuell, d.h. slot > MAX_SLOTS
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
 *  Set_Timeslot_FPGA 1 0x46 0x46 0x08 0x08   // Dreikonf. fuer AB0, VOIP und POTS ein 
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

 * CALLTHROUGH  (Bsp.: ISDN eingehend nach VOIP) 
 * ===========
    1. Eingehender Ruf + PIN
       {BLK_TO_ISDN_Open}(0),0/0     // wird von TelefonApp geoeffnet und auch getriggert 
    2. Standleitung  -> Inband-Tuut '0' - Nummer wählen
    3. {BLK_TO_ISDN_Open}(1),8/8     // VOIP-channel belegen
    !!! Achtung: der nächste SetTimeslot kommt immer auf slot 3, wird von Telefon als virt. Resource benutzt
    3. {Set_Timeslot_FPGA}(3) 0x8 0x0 0xFF 0xFF  // VOIP fuer RX/TX mit 0 verbinden, aber RX Daten von 0 weiter nach oben
    4. {Set_Timeslot_FPGA}(4) 0x0 0x8 0xFF 0xFF  

   '#' -> Disconnnect -> zu 2.

   Calltrough:
         +---------+           DTMF-Scan +--------------------+
         | Anrufer |-------------------> | Telefonapplikation | 
         |         |<-------+<-----------|                    | 
         |         |        ^   "tuuut"  +--------------------+
         |         |        |            +--------------------+    
         |         |        +------------| Zielkanal          |
         |         |-------------------->|                    | 
         +---------+                     +--------------------+

\*-------------------------------------------------------------------------------------*/
void Set_Timeslot_FPGA( int slot, char Rx1, char Tx1, char Rx2, char Tx2 ) {
    unsigned int BChan, Conf, Proto, LocalProto;
    unsigned int slotrx1_idx, slottx_idx, slotrx2_idx, slottx2_idx, slot_idx = PCMROUTE_NO_HANDLE, Conference;
    unsigned char ConfRx, ConfRx2, CallTrough;
    /*--- 0x40 historisch und ueberfluessig ---*/
    Rx1 = (unsigned char)Rx1 != 0xFF ? Rx1 & ~0x40 : Rx1;
    Rx2 = (unsigned char)Rx2 != 0xFF ? Rx2 & ~0x40 : Rx2;
    Tx1 = (unsigned char)Tx1 != 0xFF ? Tx1 & ~0x40 : Tx1;
    Tx2 = (unsigned char)Tx2 != 0xFF ? Tx2 & ~0x40 : Tx2;
    DBG_TRC_TIMESLOTS("{%s} %d %x %x %x %x\n", __func__, slot, (unsigned char)Rx1, 
                                                  (unsigned char)Tx1, 
                                                  (unsigned char)Rx2,
                                                  (unsigned char)Tx2 
                                                  );
    if((slot < N_SLICS)) {
        /*--- es handelt sich eindeutig um Verbindung zum SLIC ---*/ 
        /*--- hier reicht ein Timeslotbefehl um eine komplette Verschaltung durchzufuehren ---*/

        /*--- die Slot_idx des Slics ermitteln ---*/
        FPGA_SlotIdxFromRxTxSlot(slot | 0x80, &slot_idx, NULL);
        if(((AB_State[slot + FirstABCodecSlot] & (CODEC_POWERUP | CODEC_RING | CODEC_CLIP))) == 0){
            /*--- wenn die SLICs bereits aus, dann SetTimeslots off ---*/
            DBG_TRC("Set_Timeslot_FPGA: SLIC%d: no POWERUP/RING/CLIP -> off\n", slot + FirstABCodecSlot);
            PCMRoute_SetTimeSlot(slot_idx, PCMROUTE_OFF, PCMROUTE_OFF);
            return;
        }
        /*--- Empfange Daten von Rx1/Rx2 ---*/
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Rx1, &slotrx1_idx, NULL);
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Rx2, &slotrx2_idx, NULL);

        if(FPGA_CheckLeasedLine(slot_idx)){
            /*--- das leased line wurde schon korrekt mit FPGA_Open erkannt und gesetzt ---*/
            DBG_TRC("Set_Timeslot_FPGA: idx=%x leased line -> ignore Set_Timeslot_FPGA\n", slot_idx);
            return;
        }
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Tx1, &slottx_idx, NULL);
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Tx2, &slottx2_idx, NULL);
        DBG_TRC_SLICS("{%s} idx %x %x %x %x %x\n", __func__, slot_idx, slotrx1_idx, slottx_idx, slotrx2_idx, slottx2_idx);
        Conference = PCMRoute_IsConference(slot, &ConfRx, &ConfRx2);
        if(Conference){
            /*--- 3-er-Konferenz immer aufloesen ---*/
            DBG_TRC_SLICS("Conferencing off (slic-Mode=%x)\n", slot);
            PCMRoute_SetTimeSlot(slot_idx, PCMROUTE_OFF, PCMROUTE_OFF);
            PCMRoute_SetTimeSlot(ConfRx, PCMROUTE_OFF, PCMROUTE_OFF);
            PCMRoute_SetTimeSlot(ConfRx2, PCMROUTE_OFF, PCMROUTE_OFF);
        }
        if((AB_State[slot + FirstABCodecSlot] & CODEC_TG_MASK) && (slotrx1_idx == PCMROUTE_OFF)) {
            /*--- gerade TGON: SLIC soll weiter TG empfangen ---*/
            DBG_TRC_SLICS("Set_Timeslot_FPGA: idx=%x TGON activ\n", slot_idx);
        } else if((AB_State[slot + FirstABCodecSlot] & CODEC_CLIP)) {
            /*--- Sonderfall: wenn im CLIP-Modus: es aktueller Multislot-V23 nicht angefasst werden: sonst fehlt Feedback V23-Stop ---*/
            DBG_TRC_SLICS("Set_Timeslot_FPGA: idx=%x CLIP activ\n", slot_idx);
        } else {
            if((slottx2_idx != PCMROUTE_NO_HANDLE) && (slottx2_idx == slotrx1_idx)) {
                /* Snoopmode */
                /* Quelle der Gegenrichtung von Rx1 suchen */
                unsigned char tmpRx2;
                PCMRoute_GetTimeSlot(slotrx1_idx, &tmpRx2, NULL);
                PCMRoute_SetTimeSlot(slot_idx, slotrx1_idx, tmpRx2);
                slottx_idx = PCMROUTE_NO_HANDLE; /* keine Normalbehandlung */
                slotrx2_idx = PCMROUTE_NO_HANDLE; /* keine Normalbehandlung */
            } else {
                PCMRoute_SetTimeSlot(slot_idx, slotrx1_idx, slotrx2_idx);
            }
        }
        if(slottx_idx != PCMROUTE_NO_HANDLE) {
            /*--- Neues Tx1: sende Daten dieses slots nach Tx1 ---*/
            if(slottx_idx == slot_idx) {
                if (   (slotrx1_idx != SLOTIDX_SLIC1)
                    && (slotrx1_idx != SLOTIDX_SLIC2) 
#if (CONFIG_FBOX_UBIK2 != 4)
                    && (slotrx1_idx != SLOTIDX_SLIC3)
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
                    ) {
                        /*--- falls nicht mit Nebenstelle verbunden: aufloesen - sonst ignorieren ---*/
                        DBG_TRC_SLICS("SLIC%x receive %s but cant' send something\n", slot_idx +1, (AB_State[slot + FirstABCodecSlot] & CODEC_TG_MASK) ? "TG" : "");
                        /*--- nur wenn TGON aus (kann eigene Quelle sein!) ---*/
                        if((AB_State[slot + FirstABCodecSlot] & CODEC_TG_MASK) == 0) {
                            /*--- suche wo slot_idx Quelle ist (ausschalten!) ---*/
                            PCMRoute_ReplaceRxTimeSlot(PCMROUTE_OFF, slot_idx);
                            if(slotrx1_idx == PCMROUTE_OFF) {
                                /*--- Daten nur an sich selbst: DTMFs empfangen ---*/
                                PCMRoute_SetTimeSlot(slottx_idx , slot_idx, PCMROUTE_OFF);
                            }
                        }
                } else {
                    DBG_TRC_SLICS("SLIC%x: restore connection %d <-> %d\n", slot_idx + 1, slotrx1_idx, slot_idx);
                    PCMRoute_SetTimeSlot(slotrx1_idx, slot_idx, PCMROUTE_OFF);
                }
            } else {
                PCMRoute_SetTimeSlot(slottx_idx, slot_idx, PCMROUTE_OFF);
            }
        }
        if((slotrx2_idx != PCMROUTE_NO_HANDLE) && (slotrx2_idx != PCMROUTE_OFF)) {
            /*--- es handelt sich um 3er Konferenz: alle verschalten - Senken merken ---*/
            DBG_TRC("Conferencing %x %x %x\n", slot_idx, slotrx1_idx, slotrx2_idx);
            PCMRoute_SetTimeSlot(slotrx2_idx, slot_idx, slotrx1_idx);
            PCMRoute_SetTimeSlot(slotrx1_idx, slot_idx, slotrx2_idx);
        } else {
            /*--- Remappe Slot, falls BChan-Proto BUSY, ALERT etc. : Daten kommen aus der Blockebene ---*/
            BChan = FPGA_BChanFromRxTxSlot(Rx1); 
            if(BChan < BCHAN_MAX) {
                Proto      =  getchan_inst(BChan)->ProgressProto ? getchan_inst(BChan)->ProgressProto : getchan_inst(BChan)->Proto;
                LocalProto = getchan_inst(BChan)->LocalProto;
                if(!(AB_State[slot + FirstABCodecSlot] & CODEC_CLIP)) {
                    /*--- Sonderfall: wenn im CLIP-Modus: es darf der Multislot V23 nicht angefasst werden: sonst fehlt Feedback V23 Stop ---*/
                    FPGA_SetTimeslotbyProto(slot_idx, Proto, LocalProto, 0);        /*--- Daten zum FPGA-Slot ---*/
                }
                FPGA_SetTimeslotbyProto(slotrx1_idx, Proto, LocalProto, 0);     /*--- Daten zur Quelle dieses Slots ---*/
                /*--- FPGA_ReplaceTimeslotbyProto(slot_idx, Proto);  ---*//*--- Daten/Toene zur Senke von diesem Slot ---*/
            }
        }
    } else {
        /*--- slot ist virtuell: zum Verschalten sind immer 2 Timeslot-Befehle notwendig ---*/
        /*--- Es muss sich die Senke gemerkt werden, da es beim Ausschalten keinen Bezug mehr gibt  ---*/
        /*--- Empfange Daten von Rx1/Rx2 ---*/
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Rx1, &slotrx1_idx, NULL);
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Rx2, &slotrx2_idx, NULL);
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Tx1, &slottx_idx, NULL);
        FPGA_SlotIdxFromRxTxSlot((unsigned char)Tx2, &slottx2_idx, NULL);
        DBG_TRC("{%s} slot %x - idx: %x %x %x %x saved: %x\n", __func__, slot, slotrx1_idx,
                                                                      slottx_idx, slotrx2_idx, slottx2_idx, 
                                                                      saved_slot_idx[slot]);
        if(slot == 3) {
            /*--- Spezialfall Callthrough: hier den TxSlot merken - dieser wird fuer Adder benoetigt ---*/
            if(slottx_idx != PCMROUTE_OFF) {
                unsigned char Rx;
                /*--- suche die Quelle von diesem Slot und merke fuer Adder (Standleitung, Durchwahl, Anrufer) ---*/
                PCMRoute_GetTimeSlot(slottx_idx, &Rx, NULL);
                if(Rx !=  slotrx1_idx) {
                    FPGA_SetCallthrough(slottx_idx, Rx);
                }
            }
        }
        if(slottx_idx == PCMROUTE_OFF) {
            assert(slot < (MAX_SLOTS + MAX_ROUTING_SLOTS));
            /*--- Ausschalten: bedienen aus gemerkten Slot ---*/
            if(saved_slot_idx[slot] == PCMROUTE_NO_HANDLE) {
                return;
            }
            if(PCMRoute_IsConference(saved_slot_idx[slot], &ConfRx, &ConfRx2)){
                DBG_TRC("Conferencing off (slot_idx=%x) \n",  saved_slot_idx[slot]);
                PCMRoute_SetTimeSlot(ConfRx, PCMROUTE_OFF, PCMROUTE_OFF);
                PCMRoute_SetTimeSlot(ConfRx2, PCMROUTE_OFF, PCMROUTE_OFF);
            }
            /*--- Callthrough: Standleitung erhalten ("tuut"), inband-DTMF-Parser fuer Standleitung ---*/
            if(FPGA_GetCallthrough(saved_slot_idx[slot], &CallTrough)) {
                /*--- abgebaut wird die Durchwahl erst mit FPGA_Close() !! ---*/
                DBG_TRC("CallThrough reswitch (slot_idx=%x) \n",  saved_slot_idx[slot]);
                PCMRoute_SetTimeSlot(saved_slot_idx[slot], CallTrough, PCMROUTE_OFF);
            } else {
                PCMRoute_SetTimeSlot(saved_slot_idx[slot], PCMROUTE_OFF, PCMROUTE_OFF);
                saved_slot_idx[slot] = PCMROUTE_NO_HANDLE;
            }
            return;
        }
        Conf = 0;
        if((slotrx1_idx != PCMROUTE_NO_HANDLE) && (slotrx1_idx != PCMROUTE_OFF)){
            Conf++;
        }
        if((slotrx2_idx != PCMROUTE_NO_HANDLE) && (slotrx2_idx != PCMROUTE_OFF)) {
            Conf++;
        }
        if((slottx2_idx != PCMROUTE_NO_HANDLE) && (slottx2_idx == slotrx1_idx)) {
            /* Snoopmode */
            unsigned char tmpRx2;
            Conf = 0; /* Rx2 sollte eigentlich 0xFF sein, aber sicher ist sicher */
            /* Quelle der Gegenrichtung von Rx1 suchen */
            PCMRoute_GetTimeSlot(slotrx1_idx, &tmpRx2, NULL);
            slotrx2_idx = tmpRx2;
        }
        /*--- Callthrough: keine Konferenz aber der Anrufer muss zusätzlich die Standleitung als Quelle haben ("tuut") ---*/
        if(FPGA_GetCallthrough(slottx_idx, &CallTrough)) {
            /*--- Daten auch bei Slot 3 adden, da sonst Inband fuer DTMF-Parser nicht zu telefon (tx der Standleitung MUSS bedient werden!) ---*/
            Conf = 0;
            slotrx2_idx = CallTrough;
        }
        if((slottx_idx != PCMROUTE_NO_HANDLE) && (slottx_idx != PCMROUTE_OFF)) {
            PCMRoute_SetTimeSlot(slottx_idx, slotrx1_idx, slotrx2_idx);
            saved_slot_idx[slot] = slottx_idx; 
            Conf++;
        } else {
            saved_slot_idx[slot] = PCMROUTE_NO_HANDLE;
        }
        DBG_TRC("{%s} slot %x  saved_sink: %x\n", __func__, slot, saved_slot_idx[slot]);
        if(Conf == 3) {
            /*--- Conferencing! ---*/
            DBG_TRC("Conferencing(virt) %x %x %x\n", slottx_idx, slotrx1_idx, slotrx2_idx);
            PCMRoute_SetTimeSlot(slotrx1_idx, slottx_idx, slotrx2_idx);
            PCMRoute_SetTimeSlot(slotrx2_idx, slottx_idx, slotrx1_idx);
        }
        /*--- Remappe Slot, falls BChan-Proto BUSY, ALERT etc. : Daten kommen aus der Blockebene ---*/
        BChan = FPGA_BChanFromRxTxSlot(Rx1); 
        if((BChan < BCHAN_MAX) && getchan_inst(BChan)->Proto) {
            /*--- Proto = 0: FPGA-Slot bzw. HDLC (hat hier nichts verloren) nur fuer diese Senke umsetzen, es kommt ja noch mal ein Slot: ---*/
            Proto      =  getchan_inst(BChan)->ProgressProto ? getchan_inst(BChan)->ProgressProto : getchan_inst(BChan)->Proto;
            LocalProto = getchan_inst(BChan)->LocalProto;
            FPGA_SetTimeslotbyProto(slottx_idx, Proto, LocalProto, 0);     /*--- Daten zum FPGA-Slot ---*/
            /*--- FPGA_ReplaceTimeslotbyProto(slottx_idx, Proto);  ---*//*--- Daten/Toene zur Senke von diesem Slot ---*/
        }
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void SetStatusLED_FPGA( unsigned int StatusLED __attribute__((unused)), char OnOff __attribute__((unused))) {
    /* DBG( DID_TRC, ( "{%s}\n", __func__ )); */
    return; 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetLMR_FPGA(int abslot, int DetectLevel) {
#if defined(PCMROUTE_SUPPORT_LMR)
    unsigned int slot_idx;
    /*--- DBG_TRC("{%s} slot %d DetectLevel %x\n", __func__, abslot, DetectLevel); ---*/
    slot_idx = FPGA_SlotIdxFromABSlot(abslot);
    if(slot_idx == PCMROUTE_NO_HANDLE) {
        return 0;
    }
    if(DetectLevel >= 0) {
        PCMRoute_LMR(slot_idx, 1);
        PCMRoute_LMRSetGetLevel(slot_idx, DetectLevel + 1);
    } else {
        return PCMRoute_LMRSetGetLevel(slot_idx, DetectLevel);
    }
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/
    return 0; 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned char GetDTMF_FPGA( int slot ) {
    unsigned char dtmf; 

    dtmf = FPGA_GetSlicDTMF(slot);
    if(dtmf) {
        return PCMRoute_dtmf_getid(dtmf);
    }
    return NO_DTMF;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int GetSlots_FPGA( void ) {
    DBG_TRC( "{%s} returning: %d\n", __func__, MAX_SLOTS);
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
int SetDTMF_TGS_FPGA( int abslot, char DTMFTone ) {
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
    unsigned int slot_idx;

    slot_idx = FPGA_SlotIdxFromABSlot(abslot);
    if(slot_idx == PCMROUTE_NO_HANDLE) {
        return DTMF_DONE;
    }
    PCMRoute_DTMFGen(slot_idx, DTMFTone, 0);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
    return DTMF_DONE;
}

/*--------------------------------------------------------------------------------*\
 * abhaengig von Werkseinstellung telefon
 * (Default: kein HwCross fuer POTS <-> TE/NT EC's verwenden, wegen Echoproblemen)
\*--------------------------------------------------------------------------------*/
void Set_POTS_ForceEC_FPGA(int Slot __attribute__((unused)), char force_ec){
    FPGA_Set_POTSEC_Config(force_ec);
}
/*--------------------------------------------------------------------------------*\
 * per Manu-Req einstellbar
\*--------------------------------------------------------------------------------*/
void Set_HwWidebandMode_FPGA(int Slot, int Mode){
    FPGA_SetHwWidebandMode(Slot, Mode);
}
/*--------------------------------------------------------------------------------*\
 * nur HwChannel (kein SLICs), POTS wuerde aber auch unterstüzt
 * Es wird auch immer die Gegenseite bedient, ausser bei Ankloptoenen 
\*--------------------------------------------------------------------------------*/
void Set_DTMF_NT_FPGA(int BChan, char DTMFTone, char Gainmode){
    unsigned int slot_idx_fpga;
    unsigned char Rx1, Rx2;
    FPGA_SlotIdxFromBChan(BChan, &slot_idx_fpga, NULL);
    if(slot_idx_fpga == PCMROUTE_NO_HANDLE) {
        return;
    }
    PCMRoute_DTMFGen(slot_idx_fpga, DTMFTone, Gainmode);
    if(DTMFTone != 'P' &&
       DTMFTone != 'Q' &&
       DTMFTone != 'S') {
       PCMRoute_GetTimeSlot(slot_idx_fpga, &Rx1, &Rx2);
       /*--- keine Ankloptoene in Gegenrichtung ---*/
       PCMRoute_DTMFGen(Rx1, DTMFTone, Gainmode);
       PCMRoute_DTMFGen(Rx2, DTMFTone, Gainmode);
    }
}
/*--------------------------------------------------------------------------------*\
 * GainLow = 0, GainMid = 0, GainHigh = 0: off
\*--------------------------------------------------------------------------------*/
void Set_Equalizer_FPGA(int BChan, char GainLow, char GainMid, char GainHigh){
    struct _pcmroute_eq eq;
    unsigned int slot_idx_fpga;

    FPGA_SlotIdxFromBChan(BChan, &slot_idx_fpga, NULL);
    if(slot_idx_fpga == PCMROUTE_NO_HANDLE) {
        return;
    }
    if((GainLow == 0) && (GainMid == 0) && (GainHigh == 0)){
        PCMRoute_Equalizer(slot_idx_fpga, NULL);
    } else {
        eq.lowfreq  = 300;
        eq.highfreq = 2000;
        eq.lowgain  = GainLow,  eq.midgain = GainMid, eq.highgain = GainHigh; /*--- in -20 ... 20 dB ---*/
        PCMRoute_Equalizer(slot_idx_fpga, &eq);
    }
}
/*--------------------------------------------------------------------------------*\
 * CtrlData: [0] OffsetDECT [1] FirstDECT [2] MaxDECT [3] OffsetMINI [4] FirstMINI [5] MaxMINI
 * [6] OffsetLeasedLine [7] reserved [8] MaxLeasedLine
\*--------------------------------------------------------------------------------*/
int ChannelControl_FPGA(unsigned char *CtrlData) {
    return FPGA_ChannelCtrl(CtrlData);
}
