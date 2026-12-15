/*-------------------------------------------------------------------------------------*\
  author: mbahr@avm.de
    UL-Protokoll Emulator (nur zum ISDN-Treiber)
    Dient zum: - De-/Registrieren des PCMRouters
                 read/write serielle Register
                 Dect-Ctrl-RxTxCallbacks
                 Hardwarchannel-RxTxCallback/Open
\*-------------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/time.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/zugriff.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <linux/ar7wdt.h>

#include <linux/version.h>
#include <linux/avm_debug.h>
#include <linux/delay.h>
#include <asm/mach_avm.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#if defined(CONFIG_ARCH_PUMA5)
#include <mach/generic/pal_os.h>
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

#include <linux/fs.h>
/*--- #define DEBUG_PCMLINK_UL ---*/
#define assert(a)          if(!(a)) __printk("\nassert(%s) %s:%u\n", #a,  __FILE__, __LINE__)
/*--- #define assert(a) ---*/
#define DBG_UL_ERR(x...)        printk(KERN_ERR x)
/*--- #define DBG_UL_ERR(x...)         ---*/
/*--- #define DBG_UL_WRN(x...)        printk(x) ---*/
#define DBG_UL_WRN(x)
/*--- #define DBG_UL_TRC(x...)        printk(x) ---*/
#define DBG_UL_TRC(x...)
/*--- #define DBG_UL_INF(x...)        printk(x) ---*/
#define DBG_UL_INF(x...)
#define DBG_UL_STAT          snprintf

/*--- #include <linux/pcmlink_ul.h> ---*/
#include "pcmlink_main.h"
#include "linux_pcmlink_ul.h"
#include "pcmlink_ll.h"
#include "fpga_memshared.h"
#include "c55_interface.h"
#include "audio.h"
#include "pcmroute.h"
#include "pcmroute_intern.h"
#if defined(PCMROUTE_SUPPORT_EC) && ( PCMROUTE_SUPPORT_EC != 0 )
#	include "config.h"
#	include "ecdebug.h"
#endif
#include "echok.h"

#define my_max(a,b)        (a) > (b) ? (a) : (b)
#define INVALID_CHANNEL_ID                      (unsigned int)(-1)
#undef DSP_TO_MIPS_ADDR
#define DSP_TO_MIPS_ADDR(a, b)                  pcmlink_ll_dsp_to_mips_addr(a, (unsigned long)b, 0)
#define DSP_TO_MIPS_ADDR_CACHEABLE(a, b, len)   pcmlink_ll_dsp_to_mips_addr(a, (unsigned long)b, len)
#define UL_MAGICWORD_V3       0x53428431

#define STATIC static

#define TIME_DIFF(act, last) (act - last)
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)

#define TIMEDIFF_VALID_AFTER_WRITE 64 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: ca. 30 msec ---*/
#define MAX_WRITEDELAY                25       /*--- maximaler Delay zwischen 2 Writes ---*/

#elif defined(CONFIG_MIPS_FUSIV)/*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define TIMEDIFF_VALID_AFTER_WRITE 2 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: eigentlich nur ein Fs ---*/
#define MAX_WRITEDELAY                1       /*--- maximaler Delay zwischen 2 Writes ---*/

#elif defined(CONFIG_AMAZON_S)/*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define TIMEDIFF_VALID_AFTER_WRITE 64 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: ca. 30 msec ---*/
#define MAX_WRITEDELAY                25       /*--- maximaler Delay zwischen 2 Writes ---*/

#elif defined(CONFIG_LANTIQ)/*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define TIMEDIFF_VALID_AFTER_WRITE 64 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: ca. 30 msec ---*/
#define MAX_WRITEDELAY                25       /*--- maximaler Delay zwischen 2 Writes ---*/

#elif defined(CONFIG_VR9)/*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define TIMEDIFF_VALID_AFTER_WRITE 64 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: ca. 30 msec ---*/
#define MAX_WRITEDELAY                25       /*--- maximaler Delay zwischen 2 Writes ---*/

#elif defined(CONFIG_MACH_ATHEROS)

#define TIMEDIFF_VALID_AFTER_WRITE 64 /*--- Zeit bis der Wert vom schreiben bis zum Neulesen gueltig ist gemessen: ca. 30 msec ---*/
#define MAX_WRITEDELAY                25       /*--- maximaler Delay zwischen 2 Writes ---*/

#endif

#define SLOTFAILURE_COUNTDOWN   (4 * 10)    /*--- 4 * 80 msec nur aus Shadow bedienen ---*/

#define SLIC_MASK   ((1 << 24) | (1 << 20) | 0xFFF)     /*--- nur SLIC1/SLIC2/POTS todo: bei IA-POTS-Chip ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _pcmlink_regstatus {
    unsigned int reg_shadowmask;         /*--- Maskenwerte nicht gesetzt: Lesen nur aus Shadowregister ---*/
    unsigned int reg_onewriteclearmask;  /*--- Maskenwerte gesetzt: loescht den Wert im Shadowregister (aber schickt 1) ---*/
    unsigned int reg_readonlymask;       /*--- ReadOnly-Bits werden immer geupdatet (unabhaengig von read-valid) ---*/
#if defined(DEBUG_PCMLINK_UL) || 1
#define TRACE_0 ,trace: 0
#define TRACE_1 ,trace: 1
#define TRACE_2 ,trace: 2
    unsigned int trace;                  /*--- ---*/
    unsigned int oldvalue;               /*--- ---*/
#else
#define TRACE_0
#define TRACE_1
#define TRACE_2
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
} gPcmlinkregstatus[MAX_TDMREGISTER_ADDR / 4 + 1] = {
    /* 0x00 TE_REV */       {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0xFF      TRACE_0},
    /* 0x04 TE_SCTRL */     {reg_shadowmask: 0xFFFFFFFF,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x08 TE_TCTRL */     {reg_shadowmask: 0xFFFFFFE0,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x0C TE_STATUS */    {reg_shadowmask: 0xF0000007,reg_onewriteclearmask: 0x7,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x10 NT_REV */       {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x14 NT_SCTRL */     {reg_shadowmask: 0xFFFFFFFF,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x18 NT_TCTRL */     {reg_shadowmask: 0xFFFFFFE0,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x1C NT_STATUS */    {reg_shadowmask: 0xF0000007,reg_onewriteclearmask: 0x7,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x20 TE_TDMCTRL */   {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x24 NT_TDMCTRL */   {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x28 DECT_CTRL */    {reg_shadowmask: 0xFFFF0000,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x2C GLOB_MISC */    {reg_shadowmask: 0x0,       reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x30 TDM_SYNC */     {reg_shadowmask: 0xFFFF,    reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x34 - */            {reg_shadowmask: 0x0,       reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x38 - */            {reg_shadowmask: 0x0,       reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x3C REG_IAPOTS  */  {reg_shadowmask: 0xF0F1000, reg_onewriteclearmask: 0x0,       reg_readonlymask: 0xF0F1000 TRACE_0}, /*--- mit 0x1000 wegen Autodetect IA3222 ---*/
    /* 0x40 DIR_CTRL */     {reg_shadowmask: ~SLIC_MASK,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0}, /*--- wegen Slotfailure: nur aus Shadow lesen! ---*/
    /* 0x44 IN_CTRL */      {reg_shadowmask: SLIC_MASK, reg_onewriteclearmask: 0x0,       reg_readonlymask: SLIC_MASK TRACE_0},
    /* 0x48 OUT_CTRL */     {reg_shadowmask: ~SLIC_MASK,reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0}, /*--- wegen Slotfailure: nur aus Shadow lesen! ---*/
    /* 0x4C EDGE_CTRL */    {reg_shadowmask: 0x1111,    reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x50 EDGE_DETECT */  {reg_shadowmask: 0x1111,    reg_onewriteclearmask: 0x1111,    reg_readonlymask: 0x0       TRACE_0},
    /* 0x54 POTS */         {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x58 SLIC1 */        {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x5C SLIC2 */        {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x60 SLIC3 */        {reg_shadowmask: 0xFF,      reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0},
    /* 0x64 COMMON */       {reg_shadowmask: 0x1,       reg_onewriteclearmask: 0x0,       reg_readonlymask: 0x0       TRACE_0}  /*--- wegen Slotfailure: nur aus Shadow lesen! ---*/
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _pcmlink_ul_instance {
    unsigned int MagicWord;
    enum _logic_chan_ul chan;
    void *ul_manager;
    unsigned int Mode16KHz;
    unsigned int CodecChan_16KHz;       /*--- der zugehörige codecChannel bei 16 KHz ---*/
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_msectimer {
    unsigned long long last_msec;
    unsigned long last_cycles;
};
#define MAX_BUNDLE_SLOTCHANS           10
#define MAX_SLOTTRANSP_INSTANCE        3
/*--------------------------------------------------------------------------------*\
 * fuer transparente Nutzung
\*--------------------------------------------------------------------------------*/
struct _pcmlink_ul_slottranspmask {
    volatile unsigned int ctrlslotmask;
    volatile unsigned int ctrlslots;
    volatile unsigned int ctrlslotlen;
    unsigned char *txbuf[MAX_BUNDLE_SLOTCHANS];
    unsigned char *rxbuf[MAX_BUNDLE_SLOTCHANS];
    void          *ref;
    void         (*RxTxCallback)(void *ref, short slotentries, unsigned char *prxslottab[], unsigned char *ptxslottab[], size_t slotlen);
    unsigned short bobstartfreq;
    void *pbobfilter;
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
STATIC struct _pcmlink_ul_manager {
#define MAGIC_UL_V3		0x984A9434
    unsigned int Magic;
    void   *ll_handle;                    /*--- Handle vom pcmlink_ll_init ---*/
    struct _pcmlink_audio audio;
    struct _audio_dbg_if audio_dbg;
    struct _pcmlink_ul_instance inst[MAX_LOGICAL_CHAN];  /*--- inklusive serverchan ---*/
    struct _dynhwchan dynhwchan[PCMLINK_MAX_DYNHW_CHAN];
    struct timer_list ControlTimer;
    volatile unsigned int ControlCounter;
    volatile enum _pcmlink_ulctrlchan_msg ControlState;
    wait_queue_head_t wait_for_deactivate;
    unsigned char CodecChanToTabIndex[MAX_LOGICAL_CHAN];
    struct _ulchan_codecchan *UlChanToCodecChan;        /*--- liefert MIPS zum ulChannel den Codec-Channel und die Position im FIFO-Buffer ---*/
    unsigned int CodecChanFifoSumSize;
    unsigned int MaxCodecChannel;                       /*--- ohne 16 KHz, diese schliessen sich dann an! ---*/
    unsigned char *TxData;
    unsigned char *RxData;
    unsigned char *pAudio;
    unsigned char *MsgToMipsData;
    struct _pcmlink_dsp_mips *SharedMemory;
    /*--- PCM-Routermodell ---*/
    void (*pcmrouter)(unsigned char *dsptomips, unsigned int dsptomipslen);
    struct _chan_configmsg_dsptomips dspfw_version;
    unsigned char MsgBuffer[sizeof(struct _chan_message_dsptomips) + (sizeof(struct _chan_dtmf) * 20)];
    void *DbgHandle;
#if defined(CONFIG_AVM_POWER)
    void *PowerHandle;
    unsigned int te_active;
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    /*--- DECT-Control ---*/
    void (*DECTCtrlRxTxCallback)(unsigned char **p_rx, unsigned char **p_tx);
#define MAX_DECTCHANNEL 4
    enum _logic_chan_ul DECTCtrltxMask;
    enum _logic_chan_ul DECTCtrlrxMask;
    void (*DECTnotification)(unsigned int FirstDECTChannel, unsigned int MaxDECTCchannel);
    unsigned int FirstDECTChannel;
    unsigned int DECTCtrl_TxReadyMask;
    unsigned char *DECTCtrl_txbuf[MAX_DECTCHANNEL];
    unsigned char *DECTCtrl_rxbuf[MAX_DECTCHANNEL];

    struct _pcmlink_ul_slottranspmask SlotTransp[MAX_SLOTTRANSP_INSTANCE];
    unsigned int ReadMaskValid;
    unsigned int WriteMaskInitial;
    unsigned int LocalShadowValue[MAX_TDMREGISTER_ADDR / sizeof(unsigned int) + 1];
    unsigned long long LocalTimeStamp[MAX_TDMREGISTER_ADDR / sizeof(unsigned int) + 1];
    unsigned long long TimerCount_Max;
    unsigned long long TimerCount_LastWrite;
    struct _pcmlink_msectimer MsecTimer;
    unsigned int SlotFailureCountDown;
    unsigned int nopanic;
    int suspend;
    int stopped;
    unsigned long long activity_mask;
    unsigned int show_act;
    unsigned int bobamp;
    unsigned int bobfreq;
} pcmlink_ul_manager;

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
STATIC void workaround_regfailure(struct _pcmlink_ul_manager *ul_m);
#endif/*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) ---*/
/*--- STATIC void pcmlink_handle_dynhwchans(struct _pcmlink_ul_manager *ul_m); ---*/
void lpcmlink_slottranspdata(struct _pcmlink_ul_manager *ul_m);
static int audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels);
static void audio_unregister(void);
#if defined(PCMLINK_UK0_HACK)
void pcmlink_uk0data(struct _pcmlink_ul_manager *ul_m);
unsigned int lpcmlink_uk0_te_state(void);
void lpcmlink_uk0_te_set(unsigned int cmd);
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/

static spinlock_t stdlock;
static spinlock_t mseclock;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long pcmlink_ul_lock(void) {
    unsigned long flags;
    spin_lock_irqsave(&stdlock, flags);
    return flags;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_unlock(unsigned long flags) {
    spin_unlock_irqrestore(&stdlock, flags);
}
/*--------------------------------------------------------------------------------*\
 * nach Slotfailure sollten ein paar Werte restauriert werden
\*--------------------------------------------------------------------------------*/
static void lpcmlink_restore_register(struct _pcmlink_ul_manager *ul_m){
    unsigned int i;
    for(i = 0; i <= (MAX_TDMREGISTER_ADDR >> 2); i++) {
        if((ul_m->WriteMaskInitial & (1 << i)) &&
           ul_m->SharedMemory->PCMRegister.Value[i] != ul_m->LocalShadowValue[i]) {
           avm_DebugPrintf("[pcmlink]restore: addr=%02x %08x -> %08x\n", i << 2, ul_m->LocalShadowValue[i], ul_m->SharedMemory->PCMRegister.Value[i]);
           pcmlink_ul_writeregister(i << 2, ul_m->LocalShadowValue[i], ~0);
        }
    }
}
/*--------------------------------------------------------------------------------*\
 * Update exakt alle 8 Msec
\*--------------------------------------------------------------------------------*/
static void lpcmlink_updatemsec(struct _pcmlink_msectimer *pmsec) {
    register unsigned long act_cycle   = get_cycles();
    unsigned long flags;

    spin_lock_irqsave(&mseclock, flags);
    pmsec->last_cycles  = act_cycle;
    pmsec->last_msec   += 8;
    spin_unlock_irqrestore(&mseclock, flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned long long lpcmlink_msec(struct _pcmlink_msectimer *pmsec) {
    register unsigned int act_cycle, dcycle, last_cycle;
    register unsigned long long act_msec;
    unsigned long flags;

    spin_lock_irqsave(&mseclock, flags);
    act_msec     =  pmsec->last_msec;
    last_cycle   =  pmsec->last_cycles;
    spin_unlock_irqrestore(&mseclock, flags);
    act_cycle   = get_cycles();
    dcycle = TIME_DIFF(act_cycle, last_cycle);
    /*--- DBG_UL_ERR("!%lu %lu!", dcycle, CLK_TO_MSEC(dcycle) + pmsec->last_msec); ---*/
    return (long long)(CLK_TO_MSEC(dcycle)) + act_msec;
}
/*--------------------------------------------------------------------------------*\
 * teste ob letzte write schon lang genug her, so dass Wert gueltig sein kann
\*--------------------------------------------------------------------------------*/
static inline unsigned int fpgareg_checkvalid(struct _pcmlink_ul_manager *ul_m, unsigned int addr_idx) {
    unsigned int read_valid =  ul_m->ReadMaskValid << addr_idx;

    if(read_valid) {
        unsigned long long TimerCount = lpcmlink_msec(&ul_m->MsecTimer);
        read_valid = (TimerCount >= ul_m->LocalTimeStamp[addr_idx]) ? 1 : 0;
        if(ul_m->SlotFailureCountDown) {
            /*--- nur aus Shadow-Value bedienen, da evtl. noch Slotfailure ---*/
            read_valid = 0;
        }
    }
    return read_valid;
}
/*--------------------------------------------------------------------------------*\
 * hier beim Write den Timestamp setzen + Read-Countdown
\*--------------------------------------------------------------------------------*/
static inline void fpgareg_setlocaltimestamp(struct _pcmlink_ul_manager *ul_m, unsigned int addr_idx, unsigned int timestamp) {
    unsigned long long TimerCount = lpcmlink_msec(&ul_m->MsecTimer);

    if(ul_m->TimerCount_Max > TimerCount) {
        TimerCount =  ul_m->TimerCount_Max;
    }
    ul_m->LocalTimeStamp[addr_idx] = ul_m->TimerCount_Max = TimerCount;
    ul_m->LocalTimeStamp[addr_idx] += timestamp + TIMEDIFF_VALID_AFTER_WRITE;
    ul_m->TimerCount_Max           += timestamp;
}
/*--- lokal: ---*/
#if defined(DEBUG_PCMLINK_UL)
STATIC void print_shared_memory(struct _pcmlink_ul_manager *ul_m, struct _pcmlink_dsp_mips *p, unsigned int all);
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
STATIC void print_activity_mask(unsigned long long mask);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
STATIC inline struct _pcmlink_ul_manager *get_ul_manager_from_ll_Handle(void *ll_handle) {
    struct _pcmlink_ul_manager *ul_m = &pcmlink_ul_manager;

    if(ul_m->ll_handle == ll_handle) {
        return ul_m;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
STATIC inline struct _pcmlink_ul_manager *get_ul_manager(void) {
    struct _pcmlink_ul_manager *ul_m = &pcmlink_ul_manager;
    static int repeat;
    if(ul_m->ll_handle) {
        repeat = 0;
        return ul_m;
    }
    if(repeat == 0) {
        DBG_UL_ERR("get_ul_manager: error: ll_handle=%p\n", ul_m->ll_handle);
        repeat = 1;
    }
    return NULL;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
STATIC inline struct _pcmlink_ul_manager *get_free_ul_manager(void) {
    struct _pcmlink_ul_manager *ul_m = &pcmlink_ul_manager;

    if(ul_m->ll_handle == NULL) {
        return ul_m;
    }
    return NULL;
}
#if defined(CONFIG_AVM_POWER)
/*--------------------------------------------------------------------------------*\
 * (momentan) nur UR8/PUMA/Ikanos: PCM-Bus anhalten
 * Achtung! der idleTimer läuft absichtlich weiter, um Piglet-Reload-Fehler per
 * Watchdog zu detektieren!
 * 0: deaktivieren
 * 1: aktivieren
\*--------------------------------------------------------------------------------*/
static int pcmlink_CallBackPowerManagmentControl(int state){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    unsigned interrupt_flags;
    if(ul_m == NULL) {
        return 1;
    }
    switch(state) {
        case 0:
            interrupt_flags = pcmlink_ul_lock();
            if(ul_m->ControlState != ulctrl_msg_deactivate_req) {
                ul_m->SlotFailureCountDown  = SLOTFAILURE_COUNTDOWN;     /*--- 4 * 80 msec nur aus Shadow bedienen ---*/
                ul_m->stopped               = 1;
                ul_m->ControlState          = ulctrl_msg_deactivate_req;
                ul_m->te_active             = 0;
                pcmlink_ul_unlock(interrupt_flags);
                return 0;
            }
            pcmlink_ul_unlock(interrupt_flags);
            return 1;
        case 1:
            interrupt_flags = pcmlink_ul_lock();
            if(ul_m->stopped) {
                pcmlink_ll_reinit_pcmbus();
                ul_m->ControlCounter       = 0;
                ul_m->ControlState         = ulctrl_msg_activate_req;
                ul_m->SharedMemory->MsgReq = ulctrl_msg_activate_req;
                ul_m->stopped              = 0;
                /*--- avm_DebugPrintf("[pcmlink]%s: %d\n", __func__, state); ---*/
                pcmlink_ul_unlock(interrupt_flags);
                if(timer_pending(&ul_m->ControlTimer) == 0) {
                    /*--- Timer neu aufsetzen (wurde u.U. beendet) ---*/
                    add_timer(&ul_m->ControlTimer);
                }
                return 0;
            }
            pcmlink_ul_unlock(interrupt_flags);
            return 1;
    }
    return 1;
}
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
STATIC void pcmlink_ul_idle_timeout(unsigned long context) {
    struct _pcmlink_ul_manager *ul_m = (struct _pcmlink_ul_manager *) context;

    DBG_UL_TRC("%s: State=%u Suspend=%d MsgReq=%d MsgResp=%d\n", __func__, ul_m->ControlState, ul_m->suspend, ul_m->SharedMemory->MsgReq, ul_m->SharedMemory->MsgResp);

    if(ul_m->suspend == 2) {
        ul_m->ControlCounter = 0;
    }
    if((ul_m->ControlCounter >= 10) && (ul_m->nopanic == 0)) {
        ul_m->ControlState = ulctrl_msg_deactivate_resp;
        wake_up(&(ul_m->wait_for_deactivate));
        pcmlink_ll_status_pcmbus("PANIC:", 1);
        PANIC("\nNo answer on upper layer Control channel! PCMLINK probably dead!\n");
        return;
    }
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
    workaround_regfailure(ul_m);
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    ul_m->ControlCounter++;
    ul_m->ControlTimer.function = pcmlink_ul_idle_timeout;
    ul_m->ControlTimer.data     = (unsigned long) ul_m;
    ul_m->ControlTimer.expires  = jiffies + HZ;
    add_timer(&ul_m->ControlTimer);
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
STATIC void pcmlink_ul_control(struct _pcmlink_ul_manager *ul_m) {
    int MsgId;
    MsgId = ul_m->SharedMemory->MsgResp;
    if(ul_m->ControlCounter && (ul_m->SharedMemory->MsgReq == 0) &&
            (ul_m->ControlState == ulctrl_msg_lifetime_req || ul_m->ControlState == ulctrl_msg_deactivate_req)) {
        ul_m->SharedMemory->MsgReq = ulctrl_msg_lifetime_req;
        /*--- DBG_UL_INF("<MIPS:life>"); ---*/
        /*--- print_shared_memory(ul_m, ul_m->SharedMemory, 0); ---*/
    }
    if(MsgId == 0) {
        return;
    }
    DBG_UL_TRC("pcmlink_ul_control: MsgId=%u State=%u\n", MsgId, ul_m->ControlState);

    switch(MsgId) {
        case ulctrl_msg_activate_resp:
            if(ul_m->ControlState != ulctrl_msg_activate_req) {
                break;
            }
            DBG_UL_INF("**** [rx:ulctrl_msg_activate_resp] ****\n");
            ul_m->ControlState          = ulctrl_msg_lifetime_req;
            ul_m->SharedMemory->MsgResp = 0;
            ul_m->SharedMemory->MsgReq  = ulctrl_msg_lifetime_req;
            break;
        case ulctrl_msg_lifetime_resp:
            ul_m->ControlCounter        = 0;
            ul_m->SharedMemory->MsgResp = 0;

            if(ul_m->ControlState == ulctrl_msg_deactivate_req) {
                ul_m->SharedMemory->MsgReq  = ulctrl_msg_deactivate_req;
                break;
            }
            break;
        case ulctrl_msg_deactivate_resp:
            DBG_UL_INF("**** [rx:ulctrl_msg_deactivate_resp] ****\n");
            ul_m->SharedMemory->MsgResp = 0;
            if(ul_m->ControlState != ulctrl_msg_deactivate_req) {
                break;
            }
            del_timer_sync(&ul_m->ControlTimer);
            ul_m->ControlState = ulctrl_msg_deactivate_resp;
            wake_up(&(ul_m->wait_for_deactivate));
            break;
        case ulctrl_msg_lifetime_req:
        case ulctrl_msg_activate_req:
        case ulctrl_msg_deactivate_req:
        case ulctrl_msg_debug:
        default:
            ul_m->SharedMemory->MsgResp = 0;
            break;
    }
}
#define DBG_REGISTER   "reg"
#define DBG_ECMIPSAWK  "ecmipsawk"
#define DBG_TRACE      "trace"
#define DBG_FAIL       "fail"
#define DBG_DECTFILTER "dectfilter"
#define DBG_MCSPDMA    "dma"
#define DBG_NOPANIC    "nopanic"
#define DBG_STAT       "stat"
#define DBG_ACT        "act"
#define DBG_DECTSYNC   "dectsync"
#define DBG_AUDIOSINUS "freq"
#define DBG_BOBSINUS   "dectsin"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++

extern void FPGALink_SetBehaviour(unsigned int value);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    unsigned int reg, val = 0;
    char *p = cmdline;

    if(ul_m == NULL) {
        return;
    }
    if(strstr(p, DBG_TRACE)) {
        p += sizeof(DBG_TRACE) - 1;
        val =  (unsigned int)-1;
        reg = 0;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        if((reg <= MAX_TDMREGISTER_ADDR) && val != ((unsigned int)-1)) {
            gPcmlinkregstatus[reg >> 2].trace = val;
            avm_DebugPrintf("trace addr %x -> %d\n", reg, val);
        }
    } else if(strstr(p, DBG_ACT)) {
        p += sizeof(DBG_ACT) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        ul_m->show_act = val;
        print_activity_mask(ul_m->activity_mask);
    } else if(strstr(p, DBG_AUDIOSINUS)) {
        int chan = 0;
        int freq = 0;
        int amp  = 0;
        p += sizeof(DBG_AUDIOSINUS) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &chan); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &freq); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &amp); SKIP_UNTIL_SPACE(p);
        if(ul_m->pAudio == NULL) {
            return;
        }
        if(chan == 0) {
            if(amp == 0) {
                ul_m->audio_dbg.freq_l = 0;
            } else {
                ul_m->audio_dbg.amp_l  = amp;
                ul_m->audio_dbg.freq_l = pcmroute_tonefreq(freq, 48000);
            }
        } else {
            if(amp == 0) {
                ul_m->audio_dbg.freq_r = 0;
            } else {
                ul_m->audio_dbg.amp_r  = amp;
                ul_m->audio_dbg.freq_r = pcmroute_tonefreq(freq, 48000);
            }
        }
        avm_DebugPrintf("set %s chan %d Hz %d %%\n", chan == 0 ? "left" : "right", freq, amp);
    } else if(strstr(p, DBG_BOBSINUS)) {
        int freq = 0;
        int amp  = 0;
        p += sizeof(DBG_BOBSINUS) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &freq); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &amp); SKIP_UNTIL_SPACE(p);

        ul_m->bobamp  = amp;
        ul_m->bobfreq = pcmroute_tonefreq(freq, 16000);
        avm_DebugPrintf("set sin %d Hz %d %%\n", freq, amp);
	} else if(strstr(p, DBG_REGISTER)) {
        p += sizeof(DBG_REGISTER) - 1;
        reg = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        if((reg == 0) || (reg > MAX_TDMREGISTER_ADDR) || (reg == (unsigned int)-1)) {
            avm_DebugPrintf("ReadMaskValid=%x %x\n", ul_m->ReadMaskValid, ul_m->SharedMemory->PCMRegister.ReadMaskValid);
            for(val = 0; val <= (MAX_TDMREGISTER_ADDR >> 2); val++) {
                unsigned int read_valid = fpgareg_checkvalid(ul_m, val);
#if defined(CONFIG_MIPS_FUSIV)
                ul_m->SharedMemory->PCMRegister.Value[val] = ADSPLink_ReadReg(val << 2);
#endif /*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
                avm_DebugPrintf("addr=%02x value=%08x %s(real: %08x shadow: %08x)\n",
                                    val << 2,
                                    ul_m->SharedMemory->PCMRegister.Value[val],
                                    read_valid ? "real" : "shadow",
                                    ul_m->SharedMemory->PCMRegister.Value[val],
                                    ul_m->LocalShadowValue[val]);
            }
#if defined(DEBUG_PCMLINK_UL)
        } else {
            /*--- dient zum Ausmessen der Zeit bis Wert Valid ---*/
            unsigned long long t = lpcmlink_msec(&ul_m->MsecTimer);
            int Count = 1000;
            pcmlink_ul_writeregister(reg, val, ~0);
            while(ul_m->SharedMemory->PCMRegister.Value[reg >> 2] != val) {
                set_task_state(current, TASK_UNINTERRUPTIBLE);
                schedule_timeout(1);
#if defined(CONFIG_MIPS_FUSIV)
                ul_m->SharedMemory->PCMRegister.Value[reg >> 2] = ADSPLink_ReadReg(reg);
#endif /*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
                if(Count) {
                    Count--;
                    continue;
                }
                break;
            }
            DBG_UL_ERR("time until register valid %u\n", (unsigned int)(lpcmlink_msec(&ul_m->MsecTimer)- t));
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
        }
    } else if(strstr(p, DBG_FAIL)) {
        ul_m->SlotFailureCountDown = SLOTFAILURE_COUNTDOWN;
    } else if(strstr(p, DBG_MCSPDMA)) {
        pcmlink_ll_status_pcmbus("TDM:", 0);
#if defined(CONFIG_AVM_POWER) && defined(DECTSYNC_PATCH)
        /*--- Dectsync-Status ausgeben ---*/
        PowerManagmentRessourceInfo(powerdevice_dectsync, -4);
#endif/*--- #if defined(CONFIG_AVM_POWER) && defined(DECTSYNC_PATCH) ---*/
    } else if(strstr(p, DBG_DECTSYNC)) {
#if defined(CONFIG_AVM_POWER) && defined(DECTSYNC_PATCH) || defined(CONFIG_LANTIQ)
        p += sizeof(DBG_DECTSYNC) - 1;
        val = -3;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
#if defined(CONFIG_LANTIQ)
        dsp_zerberus(val);
        STD_PRINTF(("zerberus -> %s\n", val ? "on" : "off"));
#else/*--- #if defined(CONFIG_LANTIQ) ---*/
        if((val == 0) || (val == 1)) {
            /*--- Dectsync-Mode an oder aus ---*/
            PowerManagmentRessourceInfo(powerdevice_dectsync, val - 2);
        } else if(val == 2) {
            PowerManagmentRessourceInfo(powerdevice_dectsync, -3);
        } else {
            /*--- Dectsync-Status ausgeben ---*/
            PowerManagmentRessourceInfo(powerdevice_dectsync, -4);
        }
#endif/*--- #else ---*//*--- #if defined(CONFIG_LANTIQ) ---*/
#endif/*--- #if defined(CONFIG_AVM_POWER) && defined(DECTSYNC_PATCH) ---*/
    } else if(strstr(p, DBG_NOPANIC)) {
        ul_m->nopanic = 1;
#if defined(CONFIG_MIPS_UR8)
        FPGALink_SetBehaviour(ul_m->nopanic); /*--- kein link deactivate ---*/
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    } else if(strstr(p, DBG_DECTFILTER)) {
        p += sizeof(DBG_DECTFILTER) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &val);
#if defined(PCMROUTE_SUPPORT_DECTFILTER)
        dectfilter_onoff(val);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DECTFILTER) ---*/
    } else if(strstr(p, DBG_STAT)) {
        pcmlink_ll_stat();
    } else {
        avm_DebugPrintf("usage: %s %s %s %s %s %s %s\n",
                        DBG_REGISTER,
                        "[<reg> <val>], "DBG_TRACE" <reg> <tracemode>",
                       ","DBG_STAT",",
                       DBG_NOPANIC,
#if defined(CONFIG_MIPS_UR8)
                       "," DBG_DECTSYNC,
                       ","DBG_MCSPDMA
#else/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
                       "", "",
#endif/*--- #else ---*//*--- #if defined(DEBUG_PCMLINK_UL) ---*/
                       DBG_BOBSINUS" <freq> <amp> (freq: 0 off, amp %%)"
                       );
        if(ul_m->pAudio) {
            avm_DebugPrintf(DBG_AUDIOSINUS"<chan> <freq> <amp> (chan: 0 left, 1 right freq: 0 off, amp %%)\n");
        }

    }
    dummy = dummy;
}
/*------------------------------------------------------------------------------*\
 * nur noch ein Trigger pro 8 msec vom Tx-Irq-Handler
\*------------------------------------------------------------------------------*/
int pcmlink_ul_handler(void *ll_Handle) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager_from_ll_Handle(ll_Handle);
    unsigned int len;
    if(ul_m == NULL){
        return 1;
    }
#if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER)
    /*--- Achtung! Nicht auf den RxBuffer schreiben (darf nicht wbacked werden!)! ---*/
    if(ul_m->RxData) dma_cache_inv((unsigned int)ul_m->RxData, ul_m->CodecChanFifoSumSize);
#endif/*--- #if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER) ---*/
#if defined(PCMLINK_UK0_HACK)
    pcmlink_uk0data(ul_m);
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/
    assert(ul_m->Magic == MAGIC_UL_V3);
    assert(ul_m->SharedMemory != NULL);
    assert(ul_m->UlChanToCodecChan);
    if(ul_m->SharedMemory->PCMRegister.SlotFailure) {
        ul_m->SharedMemory->PCMRegister.SlotFailure = 0;
        ul_m->SlotFailureCountDown = SLOTFAILURE_COUNTDOWN;     /*--- 4 * 80 msec nur aus Shadow bedienen ---*/
    }
    pcmlink_ul_control(ul_m);    /*--- "handling" des Control-Channels ---*/
    if(ul_m->DECTCtrlrxMask || ul_m->DECTCtrltxMask ) {
        /*--- Handling der DECT-Ctrl-Channel ---*/
        ul_m->DECTCtrlRxTxCallback(ul_m->DECTCtrl_rxbuf, ul_m->DECTCtrl_txbuf);
        ul_m->SharedMemory->TxReadyChan |= ul_m->DECTCtrl_TxReadyMask;
        ul_m->SharedMemory->RxReadyChan &= ~(ul_m->DECTCtrl_TxReadyMask);
    }
    if(ul_m->pcmrouter) {
        /*--- das PCM-RouterModell ---*/
#if defined(CONFIG_MIPS_FUSIV)
        ul_m->ReadMaskValid   = 0xFFFFFFFF;
#else
        ul_m->ReadMaskValid   = ul_m->SharedMemory->PCMRegister.ReadMaskValid;
#endif/*--- #else ---*/
        len = ul_m->SharedMemory->MsgToMipsDataLen;
        if(len) {
            assert(len < sizeof(ul_m->MsgBuffer));
            memcpy(ul_m->MsgBuffer, ul_m->MsgToMipsData, len);
            /*--- initiale Version  ---*/
            if((ul_m->dspfw_version.Flag != (unsigned int)-1) && (len == sizeof(ul_m->dspfw_version)) &&
              ((struct _chan_configmsg_dsptomips *)ul_m->MsgBuffer)->Flag == (unsigned int)-1) {
                memcpy(&ul_m->dspfw_version, ul_m->MsgBuffer, len);
                len = 0;
                pcmlink_ul_writeregister(0x30, 0, ~0); /*--- Loopback-Register zuruecksetzen ---*/
            } else if(len >= sizeof(struct _chan_message_dsptomips)) {
                /*--- Signalisiere XDU und OVR an PCM-Router (fuer EC) ---*/
                struct _chan_message_dsptomips *pMsg = (struct _chan_message_dsptomips *)ul_m->MsgBuffer; 
                unsigned int HwChan, HwMaskXDU = 0, HwMaskOVR = 0;
                if(pMsg->MIPS_OVR) {
                    HwMaskXDU = 0xFFFF;
                    HwMaskOVR = 0xFFFF;
                } else {
                    HwMaskXDU = pMsg->DSP_XDU >> 16;
                    HwMaskOVR = pMsg->DSP_OVR >> 16;
                }
                HwChan = 0;
                while(HwMaskXDU | HwMaskOVR) {
                    if(HwMaskXDU & 1) {
                        if(ul_m->CodecChanToTabIndex[HwChan] != 0xFF) {
                            pcmroute_hwchanviolation(ul_m->CodecChanToTabIndex[HwChan], 1);
                        }
                    }
                    HwMaskXDU >>= 1;
                    if(HwMaskOVR & 1) {
                        if(ul_m->CodecChanToTabIndex[HwChan] != 0xFF) {
                            pcmroute_hwchanviolation(ul_m->CodecChanToTabIndex[HwChan], 2);
                        }
                    }
                    HwMaskOVR >>= 1;
                    HwChan++;
                }
            }
            ul_m->SharedMemory->MsgToMipsDataLen = 0;
        }
        ul_m->pcmrouter(ul_m->MsgBuffer, len);
        /*--- pcmlink_handle_dynhwchans(ul_m); ---*/
        lpcmlink_slottranspdata(ul_m);
        /*--- falls die Daten nicht abgeholt worden sind, so liegt es nicht, daran, das wir zu langsam waren: ---*/
        ul_m->SharedMemory->RxReadyChan = 0;
    }
    if(ul_m->pAudio) {
        short *buf = NULL;
        struct _audio_dbg_if *paudio_dbg = &ul_m->audio_dbg;
        if(paudio_dbg->dbg_bufsize && (paudio_dbg->freq_l || paudio_dbg->freq_r)) {
            pcmroute_sintone(paudio_dbg->freq_l, &paudio_dbg->startfreq_l, paudio_dbg->pdbgbuf, paudio_dbg->amp_l, 2, paudio_dbg->dbg_bufsize / sizeof(short) / 2);
            pcmroute_sintone(paudio_dbg->freq_r, &paudio_dbg->startfreq_r, &paudio_dbg->pdbgbuf[1], paudio_dbg->amp_r, 2, paudio_dbg->dbg_bufsize / sizeof(short) / 2);
            /*--- DBG_UL_TRC("audio:%x %x %x %x\n", paudio_dbg->dbgbuf[0], paudio_dbg->dbgbuf[1], paudio_dbg->dbgbuf[2], paudio_dbg->dbgbuf[3]); ---*/
            buf = paudio_dbg->pdbgbuf;
        } else if(ul_m->audio.pcmlink_audio_get) {
            ul_m->audio.pcmlink_audio_get(&buf);
        }
        if(buf) {
            memcpy(ul_m->pAudio, buf, VOIP_FIFO_SIZE * AUDIO_SLOTS);
#if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER)
            dma_cache_wback((unsigned int)ul_m->pAudio, VOIP_FIFO_SIZE * AUDIO_SLOTS);
#endif/*--- #if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER) ---*/
            if(ul_m->audio.pcmlink_audio_free) {
                (ul_m->audio.pcmlink_audio_free)(buf);
            }
        } else {
            /*--- nothing todo: das Loeschen des Buffers erfolgt im C55 nach interleaven in den DMA-Buffer ---*/
        }
    }
    lpcmlink_updatemsec(&ul_m->MsecTimer);
    if(ul_m->SlotFailureCountDown) {
        if(ul_m->SlotFailureCountDown == 1) {
            /*--- nun Diskrepanzen zwischen Shadowregister und RealValue aufloesen ---*/
            lpcmlink_restore_register(ul_m);
        }
        ul_m->SlotFailureCountDown--;
    }
#if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER)
    if(ul_m->TxData) dma_cache_wback((unsigned int)ul_m->TxData, ul_m->CodecChanFifoSumSize);
#endif/*--- #if !defined(PCMLINK_NO_DMA_FOR_FLATBUFFER) ---*/
    return 0;
}
#if defined(DEBUG_PCMLINK_UL)
/*-----------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------*/
STATIC void print_shared_memory(struct _pcmlink_ul_manager *ul_m, struct _pcmlink_dsp_mips *p, unsigned int all){
    struct _ulchan_codecchan *UlChanToCodecChan;        /*--- liefert MIPS zum ulChannel den Codec-Channel und die Position im FIFO-Buffer ---*/
    int i;
    if(all) {
        DBG_UL_ERR("---- SharedMemory: addr(Mips) %p\n", p);
        DBG_UL_ERR("UlChanToCodecChan %p\n", p->UlChanToCodecChan);
        UlChanToCodecChan = (struct _ulchan_codecchan *)DSP_TO_MIPS_ADDR(ul_m->ll_handle, p->UlChanToCodecChan);
        for(i = 0; i < MAX_LOGICAL_CHAN;i++) {
            if(UlChanToCodecChan[i].codec_chan != 0xFF) {
                DBG_UL_ERR("[%u] codec_chan %x fifo_size %u fifo_index %u\n",
                        i,
                        UlChanToCodecChan[i].codec_chan,
                        UlChanToCodecChan[i].fifo_size,
                        UlChanToCodecChan[i].fifo_index);
            }
        }
    }
    DBG_UL_ERR("MsgToMipsData %p MsgToMipsDataLen=%u\n", p->MsgToMipsData, p->MsgToMipsDataLen);
    DBG_UL_ERR("MsgReq %x MsgResp=%x\n", p->MsgReq, p->MsgResp);
    DBG_UL_ERR("TxData %p RxData=%p\n", p->TxData, p->RxData);
    DBG_UL_ERR("TxOpenMask %x RxOpenMask=%x EcMask=%x\n", p->TxOpenMask, p->RxOpenMask, p->EcMask);
    DBG_UL_ERR("TxOpenMask %x RxOpenMask=%x EcMask=%x\n", p->TxOpenMask, p->RxOpenMask, p->EcMask);
    DBG_UL_ERR("TxReadyChan %x RxReadyChan=%x\n", p->TxReadyChan, p->RxReadyChan);
}
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell anmelden
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_register_pcmrouter(void (*pcmrouter)(unsigned char *dsptomips, unsigned int dsptomipslen)){
    struct _pcmlink_ul_manager *ul_m;
    struct _pcmlink_ul_instance *pinst;
    unsigned int chan, i, ii, datalen;
    void *ll_Handle;

    DBG_UL_TRC("[pcmlink_ul]register_pcmrouter:\n");
    ul_m = get_free_ul_manager();
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]no free ul_manager:\n");
        return NULL;
    }
    spin_lock_init(&stdlock);
    spin_lock_init(&mseclock);
    memset(ul_m, 0, sizeof(struct _pcmlink_ul_manager));
    ll_Handle = pcmlink_ll_init(pcmlink_getlinktype());
    if(ll_Handle == NULL) {
        DBG_UL_ERR("[pcmlink_ul]pcmlink_ll_init failed\n");
        return NULL;
    }
    /*--- die SharedMemory-Adresse muss VOR dem Aufsetzen der Irqs existieren ---*/
    ul_m->SharedMemory      = pcmlink_ll_sharedmemory(ll_Handle);
    if(ul_m->SharedMemory  == NULL) {
        pcmlink_ll_exit(ll_Handle);
        return NULL;
    }
    ul_m->UlChanToCodecChan = (struct _ulchan_codecchan *)DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->UlChanToCodecChan);
    ul_m->MsgToMipsData     = (unsigned char *)DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->MsgToMipsData);
    /*--------------------------------------------------------------------------------*\
    Achtung! TxData und RxData muessen bzgl. Cacheline aligned sein - Ueberschneidungen fuehren zu falschen Daten !!!!
    implizit: RxData hinter/vor TxData
    \*--------------------------------------------------------------------------------*/
    datalen =  ul_m->SharedMemory->TxData > ul_m->SharedMemory->RxData ?
               DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->TxData) - DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->RxData) :
               DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->RxData) - DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->TxData);
    if(ul_m->SharedMemory->TxData) {
        ul_m->TxData            = (unsigned char *)DSP_TO_MIPS_ADDR_CACHEABLE(ll_Handle, ul_m->SharedMemory->TxData, datalen);
    /*--- ul_m->TxData            = (unsigned char *)DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->TxData); ---*/
    } else {
        ul_m->TxData            = NULL;
    }
    if(ul_m->SharedMemory->RxData) {
        ul_m->RxData            = (unsigned char *)DSP_TO_MIPS_ADDR_CACHEABLE(ll_Handle, ul_m->SharedMemory->RxData, datalen);
    /*--- ul_m->RxData            = (unsigned char *)DSP_TO_MIPS_ADDR(ll_Handle, ul_m->SharedMemory->RxData); ---*/
    } else {
        ul_m->RxData            = NULL;
    }
    /*--- CodecChan auf Ul-TabIndex ---*/
    ul_m->CodecChanFifoSumSize = 0;
    for(i = 0; i < MAX_LOGICAL_CHAN; i++) {
        for(ii = 0; ii < MAX_LOGICAL_CHAN; ii++) {
            if(ul_m->UlChanToCodecChan[ii].codec_chan == i)  {
                ul_m->CodecChanToTabIndex[i] = ii;   /*----  CodecChan -> Const_ulChanToCodecChan-TabIndex ---*/
                break;
            }
            ul_m->CodecChanToTabIndex[i] = 0xFF;
        }
        if(ul_m->UlChanToCodecChan[i].codec_chan < MAX_LOGICAL_CHAN)  {
            /*--- ermittle maximalen codecChannel danach beginnen evtl. die 16 KHz Channel ---*/
            ul_m->MaxCodecChannel = my_max(ul_m->MaxCodecChannel, (ul_m->UlChanToCodecChan[i].codec_chan) + 1);
        }
        ul_m->CodecChanFifoSumSize += ul_m->UlChanToCodecChan[i].fifo_size;
    }
    if(PCMBUS_MAX_AUDIOCHAN(ul_m->SharedMemory)) {
        /*--- implizit vorgegeben: Audiodaten hinter Fifodaten ---*/
        audio_register_audio_and_reg(audio_register, audio_unregister, NULL, NULL);
        ul_m->pAudio = (unsigned char *)DSP_TO_MIPS_ADDR_CACHEABLE(ll_Handle, AUDIO_DATA_POINTER(ul_m->SharedMemory), VOIP_FIFO_SIZE * AUDIO_SLOTS);
        /*--- printk("pAudio: %p c55audio %x c55rx %x c55tx %x\n", ul_m->pAudio, AUDIO_DATA_POINTER(ul_m->SharedMemory), ul_m->SharedMemory->RxData, ul_m->SharedMemory->TxData); ---*/
        audio_dbg_init(&ul_m->audio_dbg, VOIP_FIFO_SIZE * AUDIO_SLOTS);
    } else {
        ul_m->pAudio = NULL;
    }
    for(chan = 0; chan < MAX_LOGICAL_CHAN; chan++) {
        pinst = &ul_m->inst[chan];

        pinst->ul_manager           = ul_m;
        pinst->chan                 = chan;

        pinst->CodecChan_16KHz = MAX_LOGICAL_CHAN;
        if(ul_m->UlChanToCodecChan[chan].codec_chan < MAX_LOGICAL_CHAN) {
            for(i = 0; i < MAX_LOGICAL_CHAN; i++) {
                /*--- alle Eintraege, die mit 0x80 verodert sind, sind 16 KHz Einträge, dazugehoerig zu Channel (Chan ~0x80)  ---*/
                if((ul_m->UlChanToCodecChan[i].codec_chan & 0x80) &&    /*--- Indiz: 16 KHz Slot ---*/
                   ((ul_m->UlChanToCodecChan[i].codec_chan & ~0x80) == ul_m->UlChanToCodecChan[chan].codec_chan))  {
                    /*--- der dazugehoerige 16 Khz-Slot ---*/
                    pinst->CodecChan_16KHz = ul_m->MaxCodecChannel + ul_m->UlChanToCodecChan[chan].codec_chan;
                    DBG_UL_TRC("[pcmlink_ul]register_pcmrouter: 16 KHz %p: codec_chan=%u + %u\n", pinst, ul_m->UlChanToCodecChan[chan].codec_chan, pinst->CodecChan_16KHz);
                    break;
                }
            }
        }
        pinst->MagicWord            = UL_MAGICWORD_V3;
    }
    ul_m->Magic     = MAGIC_UL_V3;
    ul_m->pcmrouter = pcmrouter;
    ul_m->ll_handle = ll_Handle;
#if defined(DEBUG_PCMLINK_UL)
    print_shared_memory(ul_m, ul_m->SharedMemory, 1);
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/

    /*--- jetzt scharf schalten: ---*/
    pcmlink_ll_activate(ul_m->ll_handle);

    init_waitqueue_head(&(ul_m->wait_for_deactivate));
    ul_m->ControlState         = ulctrl_msg_activate_req;
    ul_m->SharedMemory->MsgReq = ulctrl_msg_activate_req;
    ul_m->ControlCounter       = 0;
    init_timer(&ul_m->ControlTimer);
    ul_m->ControlTimer.function = pcmlink_ul_idle_timeout;
    ul_m->ControlTimer.data = (unsigned long) ul_m;
    ul_m->ControlTimer.expires = jiffies;
    add_timer(&ul_m->ControlTimer);
    ul_m->DbgHandle = avm_DebugCallRegister("pcmlink_", cmdlineparse, NULL);
#if defined(CONFIG_AVM_POWER)
    ul_m->PowerHandle = PowerManagmentRegister("pcmlink", pcmlink_CallBackPowerManagmentControl);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    lpcmlink_updatemsec(&ul_m->MsecTimer);
    /*--- Msec-Timer initialisieren, damit der Wert gleich uebernommen wird ---*/
    ul_m->TimerCount_LastWrite = lpcmlink_msec(&ul_m->MsecTimer);
    DBG_UL_INF("[pcmlink_ul]register_pcmrouter: done %p chan=%u\n", pinst, pinst->chan);
    return (void *)ul_m;
}
EXPORT_SYMBOL(pcmlink_ul_register_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell abmelden
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_release_pcmrouter(void *handle){
    struct _pcmlink_ul_manager *ul_m = (struct _pcmlink_ul_manager *)handle;

    assert(ul_m->Magic == MAGIC_UL_V3);
    DBG_UL_TRC("[pcmlink_ul]%s:\n", __func__);
    if(ul_m->ControlState != ulctrl_msg_deactivate_resp) {
        /* Kontrollkanal noch nicht als deaktiviert markiert (Normalfall) */
        ul_m->ControlState        = ulctrl_msg_deactivate_req;
        ul_m->ControlCounter      = 0;
        mod_timer(&ul_m->ControlTimer, jiffies);
        interruptible_sleep_on_timeout(&(ul_m->wait_for_deactivate), 15 * HZ);
        del_timer_sync(&ul_m->ControlTimer);
    }
    if(ul_m->ll_handle) {
        void *ll_Handle = ul_m->ll_handle;
        ul_m->ll_handle = NULL;
        pcmlink_ll_exit(ll_Handle);
        ul_m->pcmrouter = NULL;
    }
    audio_dbg_exit(&ul_m->audio_dbg);
    audio_register_audio_and_reg(NULL, NULL, NULL, NULL);
    if(ul_m->DbgHandle) {
        avm_DebugCallUnRegister(ul_m->DbgHandle);
        ul_m->DbgHandle = NULL;
    }
#if defined(CONFIG_AVM_POWER)
    if(ul_m->PowerHandle) {
        PowerManagmentRelease(ul_m->PowerHandle);
        ul_m->PowerHandle = NULL;
    }
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
}
EXPORT_SYMBOL(pcmlink_ul_release_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell - NUR aus PCM-Trigger-Kontext bedienen
\*--------------------------------------------------------------------------------*/
unsigned short pcmlink_ul_rxget_slotdata_pcmrouter(unsigned char slot_idx __attribute__((unused)), unsigned int ul_chan, unsigned char **buf){
    struct _pcmlink_ul_instance *pinst;
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    unsigned int len;
    *buf = NULL;
/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]rxget_slotdata: no register\n");
        return 0;
    }
/*--- #endif ---*//*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_chan >= MAX_LOGICAL_CHAN) {
        ul_chan -=  PCMLINK_FIRST_DYNHW_CHAN;
        if(ul_chan < PCMLINK_MAX_DYNHW_CHAN) {
            *buf                                = ul_m->dynhwchan[ul_chan].buf_from_dynhwchan;
            ul_m->dynhwchan[ul_chan].channel_id = ul_chan;
            return ul_m->dynhwchan[ul_chan].fromdyn_hwchansize;
        }
        DBG_UL_ERR("[pcmlink_ul]rxget_slotdata: ul_chan=%d unknown\n", ul_chan + PCMLINK_FIRST_DYNHW_CHAN);
        return 0;
    }
    if(ul_m->UlChanToCodecChan[ul_chan].codec_chan >= MAX_LOGICAL_CHAN) {
        /*--- DBG_UL_ERR("[pcmlink_ul]rxget_slotdata: ul_chan=%d referenced no codec_chan\n", ul_chan); ---*/
        return 0;
    }
    pinst = &ul_m->inst[ul_chan];
    len = ul_m->UlChanToCodecChan[ul_chan].fifo_size;
    if(pinst->Mode16KHz) {
        len *= 2;
    }
    assert(ul_m->RxData != NULL);
    *buf = ul_m->RxData + ul_m->UlChanToCodecChan[ul_chan].fifo_index;
    return len;
}
EXPORT_SYMBOL(pcmlink_ul_rxget_slotdata_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell - NUR aus PCM-Trigger-Kontext bedienen
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_rxfree_slotdata_pcmrouter(unsigned char slot_idx __attribute__((unused)), unsigned int ul_chan){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]rxfree_slotdata: no register\n");
        return;
    }
/*--- #endif ---*//*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_chan >= MAX_LOGICAL_CHAN) {
        ul_chan -=  PCMLINK_FIRST_DYNHW_CHAN;
        if(ul_chan < PCMLINK_MAX_DYNHW_CHAN) {
            return;
        }
        DBG_UL_ERR("[pcmlink_ul]rxfree_slotdata: ul_chan=%d unknown\n", ul_chan + PCMLINK_FIRST_DYNHW_CHAN);
        return;
    }
    if(ul_m->UlChanToCodecChan[ul_chan].codec_chan >=  MAX_LOGICAL_CHAN) {
        /*--- DBG_UL_ERR("[pcmlink_ul]rxfre_slotdata: ul_chan=%d referenced no codec_chan\n", ul_chan); ---*/
        return;
    }
    /*--- bei PCM-Router-Modell werden sowieso erst NACHDEM alle Daten verabeitet sind rxfree aufgerufen: einmal loeschen reicht! ---*/
    ul_m->SharedMemory->RxReadyChan = 0;
    /*--- ul_m->SharedMemory->RxReadyChan &= ~(1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan); ---*/
}
EXPORT_SYMBOL(pcmlink_ul_rxfree_slotdata_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell - NUR aus PCM-Trigger-Kontext bedienen
\*--------------------------------------------------------------------------------*/
unsigned char *pcmlink_ul_txalloc_slotdata_pcmrouter(unsigned char slot_idx __attribute__((unused)), unsigned int ul_chan){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]txalloc_slotdata: no register\n");
        return NULL;
    }
/*--- #endif ---*//*--- #if dedined(DEBUG_PCMLINK_UL) ---*/
    if(ul_chan >=  MAX_LOGICAL_CHAN) {
        ul_chan -=  PCMLINK_FIRST_DYNHW_CHAN;
        if(ul_chan < PCMLINK_MAX_DYNHW_CHAN) {
            ul_m->dynhwchan[ul_chan].channel_id = ul_chan;
            return ul_m->dynhwchan[ul_chan].buf_to_dynhwchan;
        }
        DBG_UL_ERR("[pcmlink_ul]txalloc_slotdata: ul_chan=%d unknown\n", ul_chan + PCMLINK_FIRST_DYNHW_CHAN);
        return NULL;
    }
    if(ul_m->UlChanToCodecChan[ul_chan].codec_chan >= MAX_LOGICAL_CHAN) {
        /*--- DBG_UL_ERR("[pcmlink_ul]txalloc_slotdata: ul_chan=%d referenced no codec_chan\n", ul_chan); ---*/
        return NULL;
    }
    assert(ul_m->TxData != NULL);
    return (ul_m->TxData + ul_m->UlChanToCodecChan[ul_chan].fifo_index);
}
EXPORT_SYMBOL(pcmlink_ul_txalloc_slotdata_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell - NUR aus PCM-Trigger-Kontext bedienen
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_txput_slotdata_pcmrouter(unsigned char slot_idx __attribute__((unused)), unsigned int ul_chan, unsigned short len) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
#if defined(DEBUG_PCMLINK_UL)
    struct _pcmlink_ul_instance *pinst;
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]txput_slotdata: no register\n");
        return;
    }
    if(ul_chan >=  MAX_LOGICAL_CHAN) {
        ul_chan -=  PCMLINK_FIRST_DYNHW_CHAN;
        if(ul_chan < PCMLINK_MAX_DYNHW_CHAN) {
            ul_m->dynhwchan[ul_chan].todyn_hwchansize = len;
            return;
        }
        DBG_UL_ERR("[pcmlink_ul]txput_slotdata: ul_chan=%d unknown\n", ul_chan + PCMLINK_FIRST_DYNHW_CHAN);
        return;
    }
    if(ul_m->UlChanToCodecChan[ul_chan].codec_chan >=  MAX_LOGICAL_CHAN) {
        DBG_UL_ERR("[pcmlink_ul]txput_slotdata: ul_chan=%d referenced no codec_chan\n", ul_chan);
        return;
    }
#if defined(DEBUG_PCMLINK_UL)
    pinst = &ul_m->inst[ul_chan];
    if(pinst->Mode16KHz) {
        len /= 2;
    }
    if(len > ul_m->UlChanToCodecChan[ul_chan].fifo_size) {
        DBG_UL_ERR("[pcmlink_ul]txput_slotdata: error fatal overwrite chan=%d %d\n", ul_chan, len);
    }
#endif/*--- #if defined(DEBUG_PCMLINK_UL) ---*/
    /*--- Buffer ready zum versenden ---*/
    ul_m->SharedMemory->TxReadyChan |= (1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
}
EXPORT_SYMBOL(pcmlink_ul_txput_slotdata_pcmrouter);
/*--------------------------------------------------------------------------------*\
 * PCM-Router-Modell - es empfiehlt sich dies aus PCM-Trigger-Kontext zu bedienen
 * (Synchron)
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_setslotparam_pcmrouter(unsigned char slot_idx __attribute__((unused)), unsigned int RefChan __attribute__((unused)), struct _chan_message_voip *VoipConfig){
    unsigned CodecMask, EcCodecMask, NegCodecMask;
    int interrupt_flags;
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();

    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]setslotparam: no register\n");
        return;
    }
    if(ul_m->UlChanToCodecChan[VoipConfig->ManhattanChan].codec_chan >= MAX_LOGICAL_CHAN) {
        return;
    }
    CodecMask    = (1 << ul_m->UlChanToCodecChan[VoipConfig->ManhattanChan].codec_chan);
    EcCodecMask  = CodecMask;
    NegCodecMask = ~CodecMask;
#if 0
    DBG_UL_ERR("VoipConfig ManChan=%d CodecChan=%d: 16KHz=%u CodecChan_16KHz=%x\n",VoipConfig->ManhattanChan, ul_m->UlChanToCodecChan[VoipConfig->ManhattanChan].codec_chan,
                                                                                   VoipConfig->Chanx_16khz, ul_m->inst[VoipConfig->ManhattanChan].CodecChan_16KHz);
#endif
    ul_m->inst[VoipConfig->ManhattanChan].Mode16KHz = 0;
    if(ul_m->inst[VoipConfig->ManhattanChan].CodecChan_16KHz < MAX_LOGICAL_CHAN) {
        if(VoipConfig->Chanx_16khz == 1) {
            /*--- dieser Kanal soll 16 KHz und unterstuezt 16 KHz also entsprechend setzen ---*/
            CodecMask |= (1 << ul_m->inst[VoipConfig->ManhattanChan].CodecChan_16KHz);
            ul_m->inst[VoipConfig->ManhattanChan].Mode16KHz = 1;
        }
        /*--- beim Auschalten immer auch oberes "16 KHz Bit" loeschen ---*/
        NegCodecMask &= ~(1 << ul_m->inst[VoipConfig->ManhattanChan].CodecChan_16KHz);
    }
    interrupt_flags = pcmlink_ul_lock();
    ul_m->SharedMemory->TxOpenMask &= NegCodecMask;
    ul_m->SharedMemory->RxOpenMask &= NegCodecMask;
    switch(VoipConfig->Config) {
        case voip_chanx_8khz:
            ul_m->SharedMemory->TxOpenMask |= CodecMask;
            ul_m->SharedMemory->RxOpenMask |= CodecMask;
            if(VoipConfig->EchoCanceler) {
                ul_m->SharedMemory->EcMask |= EcCodecMask;
            } else {
                ul_m->SharedMemory->EcMask &= ~EcCodecMask;
            }
            break;
        case voip_chanx_8khz_only_rcv:
            ul_m->SharedMemory->RxOpenMask |=  CodecMask;
            if(VoipConfig->EchoCanceler) {
                ul_m->SharedMemory->EcMask |= EcCodecMask;
            } else {
                ul_m->SharedMemory->EcMask &= ~EcCodecMask;
            }
            break;
        case voip_chanx_off:
            ul_m->SharedMemory->EcMask     &= ~EcCodecMask;
            break;
    }
    pcmlink_ul_unlock(interrupt_flags);
    /*--- DBG_UL_ERR("VoipConfig: TxOpenMask=%x RxOpenMask=%x EcMask=%x\n",ul_m->SharedMemory->TxOpenMask, ul_m->SharedMemory->RxOpenMask, ul_m->SharedMemory->EcMask); ---*/
}
EXPORT_SYMBOL(pcmlink_ul_setslotparam_pcmrouter);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_dspfwversion_pcmrouter(struct _chan_configmsg_dsptomips **fwversion) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    *fwversion = NULL;
    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul]pcmlink_ul_getdspfw_version: no register\n");
        return;
    }
    if(ul_m->dspfw_version.Flag != (unsigned int)-1) {
        /*--- DBG_UL_ERR("[pcmlink_ul]pcmlink_ul_getdspfw_version: no version get\n"); ---*/
        return;
    }
    *fwversion = &ul_m->dspfw_version;
}
EXPORT_SYMBOL(pcmlink_ul_dspfwversion_pcmrouter);

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
/*--------------------------------------------------------------------------------*\
 * ret: 0 konsistent
 * mask relevanter Bereich in addr
\*--------------------------------------------------------------------------------*/
inline static unsigned l_fpgacheckconsistreg(struct _pcmlink_ul_manager *ul_m, unsigned int addr, unsigned int mask) {
    unsigned int addr_idx = addr / sizeof(unsigned int);
    unsigned int ret = 0;
    if(fpgareg_checkvalid(ul_m, addr_idx)) {
        ret = ((ul_m->SharedMemory->PCMRegister.Value[addr_idx] & mask) != (ul_m->LocalShadowValue[addr_idx] & mask));
        if(ret){
            printk(KERN_ERR"[pcmlink_ul]workaround_regfailure: addr= %x act %x shadow %x\n", addr, ul_m->SharedMemory->PCMRegister.Value[addr_idx], ul_m->LocalShadowValue[addr_idx]);
        }
    }
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * es werden die 3 wichtigsten Register beobachtet und bei Abweichung "geheilt"
\*--------------------------------------------------------------------------------*/
STATIC void workaround_regfailure(struct _pcmlink_ul_manager *ul_m) {
    unsigned int Mask = ~0x110000F;  /*--- nicht SlicBits auswerten ----*/
    if(ul_m->SharedMemory == NULL) {
        return;
    }
    /*--- nicht den POTS-Bereich checken (sonst Dauerworkaround bei Wechsel von TE <-> POTS Bitfile im Betrieb)  ---*/
    if(l_fpgacheckconsistreg(ul_m, 0x40, Mask)) {
        pcmlink_ul_writeregister(0x8, ul_m->LocalShadowValue[0x8 / sizeof(unsigned int)], 0x7);
        pcmlink_ul_writeregister(0x40, ul_m->LocalShadowValue[0x40 / sizeof(unsigned int)], ~0);
    }
    if(l_fpgacheckconsistreg(ul_m, 0x48, Mask)){
        pcmlink_ul_writeregister(0x8, ul_m->LocalShadowValue[0x8 / sizeof(unsigned int)], 0x7);
        pcmlink_ul_writeregister(0x48, ul_m->LocalShadowValue[0x48 / sizeof(unsigned int)], ~0);
    }
}
#endif/*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) ---*/
/*--------------------------------------------------------------------------------*\
 * Telekom-Hack: TE-Detektion fuer den Wechsel des Bitfiles im laufenden Betrieb
 * da FPGA_OK-GPIO was abgefragt wird (im Piglet-Treiber ueber AVM-Powermodul)
 * das ist aber kein wirklicher State nur die Daten die im TE-Activ-Fall meistens "1" sind.
\*--------------------------------------------------------------------------------*/
int check_te_mode(struct _pcmlink_ul_manager *ul_m) {
    int ret = -1;
#if defined(CONFIG_AVM_POWER)
    int te_active, old;
    old = ul_m->te_active;
    te_active = PowerManagmentActivatePowerMode("te_active");
    if(((te_active & 0x80) == 0) ||  /*--- komplettes Bitfile ---*/
       (te_active & 0x20) ||         /*--- TE-Bitfile ---*/
       (te_active & 0x40)            /*--- manueller Mode (um telefon-Applikation nicht zu verwirren) ---*/
        ) {
        /*--- ... also ignorieren ---*/
        ul_m->te_active = 0;
        return ret;
    }
    if((te_active & 0x1) == 0) {
        if(ul_m->te_active) {
            ul_m->te_active--;
        }
    } else {
        if(ul_m->te_active < 100) {
            ul_m->te_active += 2;
        }
        if(ul_m->te_active >= 100) {
            ul_m->te_active = 200;
        }
    }
    if((old > 100) != (ul_m->te_active > 100)) {
        if(ul_m->te_active < 100) {
            printk("TE off\n");
            ul_m->te_active = 0;
        } else {
            printk("TE active\n");
        }
    }
    ret = (ul_m->te_active > 100)  ? (0x7 << 28) : (0x3 << 28);
#else
    ul_m = ul_m;
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_ul_readregister(unsigned int addr){
    struct _pcmlink_regstatus *pregstatus;
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags;
    unsigned int value, addr_idx, read_valid;

    if(ul_m == NULL) {
        /*--- DBG_UL_ERR("[pcmlink_ul]readegister: not registered addr=%x\n", addr); ---*/
        return 0;
    }
    if(addr > MAX_TDMREGISTER_ADDR) {
        DBG_UL_ERR("[pcmlink_ul]readregister: false addr=%x\n", addr);
        return 0;
    }
#if defined(PCMLINK_UK0_HACK)
    if(addr == 0xC) {
        return lpcmlink_uk0_te_state();
    }
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_FUSIV)
    if(addr == 0xC) {
        /*--- detektiere im POTS-File TE und setze Register, so dass isdn-Treiber den Status kennt ---*/
        int ret = check_te_mode(ul_m);
        if(ret != -1) {
            return ret;
        }
    }
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    addr_idx = addr >> 2;
    pregstatus = &gPcmlinkregstatus[addr_idx];
    interrupt_flags = pcmlink_ul_lock();

#if defined(CONFIG_MIPS_FUSIV)
    ul_m->SharedMemory->PCMRegister.Value[addr_idx] = ADSPLink_ReadReg(addr);
#endif /*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
    read_valid = fpgareg_checkvalid(ul_m, addr_idx);
    if(read_valid) {
        value  = ul_m->SharedMemory->PCMRegister.Value[addr_idx];
        value &= pregstatus->reg_shadowmask;
        value |= (ul_m->LocalShadowValue[addr_idx] & ~pregstatus->reg_shadowmask);
    } else {
        value  = ul_m->SharedMemory->PCMRegister.Value[addr_idx];
        value &= pregstatus->reg_readonlymask;
        value |= ul_m->LocalShadowValue[addr_idx];
    }
    if(pregstatus->trace) {
        if((pregstatus->oldvalue != ul_m->SharedMemory->PCMRegister.Value[addr_idx]) || (pregstatus->trace > 1)) {
            pregstatus->oldvalue  = ul_m->SharedMemory->PCMRegister.Value[addr_idx];
            DBG_UL_ERR("[pcmlink_ul]%llu readregister: addr=%x value=%x %s (real: %x shadow: %x)\n",
                    lpcmlink_msec(&ul_m->MsecTimer), addr, value , read_valid ? "real" : "shadow",
                    ul_m->SharedMemory->PCMRegister.Value[addr_idx],
                    ul_m->LocalShadowValue[addr_idx]
                    );
        }
    }
    pcmlink_ul_unlock(interrupt_flags);
    return value;
}
EXPORT_SYMBOL(pcmlink_ul_readregister);
/*--------------------------------------------------------------------------------*\
 * Verwendung von (temporären) Shadowregistern, da bis zum nächsten DMA-Read der
 * ReadValue noch nicht anliegt
 * Da der Aufruf dieser Funktion vollkommen asynchron zum immer exakten Aufsetzen
 * des DSP-DMA's (8 msec) ist, ist es notwendig die Zeitdifferenz zwischen 2 Writes
 * zu merken. Diese wird im DSP in SampleCount umgerechnet (8 Samples pro Msec)
 * Das Schreiben in den DMA-Buffer darf dann nur nach entsprechendem Diff an
 * Samples (ergo TimeDiff) passieren.
 * Da jiffies zu ungenau ist, wird der Msec-Timer per Timediff von get_cycles() im Bezug
 * zum letzen tasklet-Aufruf errechnet
 * Dies setzt konstante Takte (360 MHz) !!! vorraus
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_writeregister(unsigned int addr, unsigned int value, unsigned int mask){
    struct _pcmlink_regstatus *pregstatus;
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags, read_valid;
    short addr_idx;
    struct _fpga_register *pfpga_reg;
    register unsigned int actvalue;
    unsigned long long TimerCount;
    register unsigned short TimerDiff;

    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink_ul] writeregister: not registered=%x\n", addr);
        return;
    }
    if(mask == 0) {
        DBG_UL_ERR("[pcmlink_ul] warning writeregister with mask=0x0: addr=%x value=%x\n", addr, value);
        return;
    }
#if defined(PCMLINK_UK0_HACK)
    if(addr == 0xC) {
        lpcmlink_uk0_te_set(value & mask);
        return;
    }
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/
    /*--- DBG_UL_ERR("[pcmlink_ul]%llu writeregister: addr=%x -> %x(%x)\n", lpcmlink_msec(&ul_m->MsecTimer), addr, value, mask); ---*/
    pfpga_reg =  &ul_m->SharedMemory->PCMRegister;
    addr_idx = addr >> 2;
    if(addr > MAX_TDMREGISTER_ADDR) {
        DBG_UL_ERR("[pcmlink_ul]writeregister: false addr=%x\n", addr);
        return;
    }
    pregstatus = &gPcmlinkregstatus[addr_idx];
    /*--- mit letzten gueltigen readvalue maskieren und verodern ---*/
    interrupt_flags = pcmlink_ul_lock();

    if(fpgareg_queue_ovr(pfpga_reg)) {
        DBG_UL_ERR("[pcmlink_ul]writeregister: registerqueueoverflow\n");
        pcmlink_ul_unlock(interrupt_flags);
        return;
    }
#if defined(CONFIG_MIPS_FUSIV)
    pfpga_reg->Value[addr_idx] = ADSPLink_ReadReg(addr);
#endif /*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
    read_valid = fpgareg_checkvalid(ul_m, addr_idx);
    if(read_valid) {
        actvalue  = pfpga_reg->Value[addr_idx];
        actvalue &= pregstatus->reg_shadowmask;
        actvalue |= (ul_m->LocalShadowValue[addr_idx] & ~pregstatus->reg_shadowmask);
    } else {
        actvalue  = pfpga_reg->Value[addr_idx];
        actvalue &= pregstatus->reg_readonlymask;
        actvalue |= ul_m->LocalShadowValue[addr_idx];
    }
    TimerCount = lpcmlink_msec(&ul_m->MsecTimer);
    TimerDiff  = (unsigned short)(TimerCount - ul_m->TimerCount_LastWrite);
    if(TimerDiff > MAX_WRITEDELAY) {
        /*--- alles beachtet ? Zwangspause kann zu lang werden ? - etwas Fuzzylogik ;-) ---*/
        TimerDiff = MAX_WRITEDELAY;
    }
    value &= mask;
    actvalue &= ~mask;
    actvalue |= value;
    fpgareg_setlocaltimestamp(ul_m, addr_idx, TimerDiff);
    if(pregstatus->trace) {
        if((value != (actvalue & mask)) || (pregstatus->trace > 1)) {
            DBG_UL_ERR("[pcmlink_ul]%llu (tdiff=%d treadvalid =%llu):writeregister: addr=%x newvalue=%x masked=%x - %x (old shadow: %x real: %x) %s\n",
                        TimerCount,
                        TimerDiff,
                        ul_m->LocalTimeStamp[addr_idx],
                        addr, actvalue, value, mask,
                        ul_m->LocalShadowValue[addr_idx],
                        pfpga_reg->Value[addr_idx],
                        read_valid ? "real" : "shadow");
        }
    }
    ul_m->LocalShadowValue[addr_idx] = actvalue & ~(value & pregstatus->reg_onewriteclearmask);
    ul_m->WriteMaskInitial |= 1 << addr_idx;
#if defined(CONFIG_MIPS_FUSIV)
    ADSPLink_WriteReg(addr, actvalue);
#else /*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
    fpgareg_queue_write(pfpga_reg, actvalue, addr_idx, TimerDiff);
#endif /*--- #else  ---*//*--- #if defined(CONFIG_MIPS_FUSIV)  ---*/
    ul_m->TimerCount_LastWrite = TimerCount;
    pcmlink_ul_unlock(interrupt_flags);
}
EXPORT_SYMBOL(pcmlink_ul_writeregister);

/*--------------------------------------------------------------------------------*\
 * maxslotlen: liefert maximale Slotlaenge
 * p[maxdectslots] : Pointertabelle: hier Daten hineinschreiben/lesen - Pointer nicht modifizieren!
 * Achtung es muessen immer auch die (Dummy-)Daten fuer Tx komplett geschrieben werden!
 * Returnwert: Handle
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_register_dectcontrol(unsigned int *maxslotlen, unsigned int *maxdectslots,
                                      void RxTxCallback(unsigned char **p_rx, unsigned char **p_tx)){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags;

    if(ul_m == NULL) {
        *maxslotlen   = 0;
        *maxdectslots = 0;
        printk("pcmlink_ul_register_dectcontrol: start after isdn-driver\n");
        return NULL;
    }
    if(ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].fifo_size == 0) {
        printk("pcmlink_ul_register_dectcontrol: error - dect not supported\n");
        return NULL;
    }
    interrupt_flags = pcmlink_ul_lock();
    ul_m->DECTCtrlRxTxCallback = RxTxCallback;
    ul_m->DECTCtrlrxMask       = 0;
    ul_m->DECTCtrltxMask       = 0;
    pcmlink_ul_unlock(interrupt_flags);

    *maxslotlen   = ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].fifo_size;
    *maxdectslots = MAX_DECTCHANNEL;
    return ul_m;
}
EXPORT_SYMBOL(pcmlink_ul_register_dectcontrol);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_release_dectcontrol(void *handle){
    struct _pcmlink_ul_manager *ul_m =( struct _pcmlink_ul_manager *)handle;
    if(ul_m == NULL || ul_m->ll_handle == NULL) {
        return;
    }
    assert(ul_m->Magic == MAGIC_UL_V3);
    pcmlink_ul_config_dectcontrol(handle, 0, 0);
    ul_m->DECTCtrlRxTxCallback = NULL;
}
EXPORT_SYMBOL(pcmlink_ul_release_dectcontrol);
/*--------------------------------------------------------------------------------*\
 * nur fuer dect-Treiber: rxmask/txmask: die in mask angegebenen Bits werden als dect-control geroutet
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_config_dectcontrol(void *handle, enum  _logic_chan_ul rxmask, enum _logic_chan_ul txmask){
    int interrupt_flags, i;
    struct _pcmlink_ul_manager *ul_m =( struct _pcmlink_ul_manager *)handle;
    if((ul_m == NULL) || (ul_m->ll_handle == NULL)) {
        return;
    }
    interrupt_flags = pcmlink_ul_lock();
    if(ul_m->DECTCtrlRxTxCallback == NULL) {
        pcmlink_ul_unlock(interrupt_flags);
        printk("pcmlink_ul_config_dectcontrol: error - dect no callback installed\n");
        return;
    }
    ul_m->FirstDECTChannel = 0;
    ul_m->DECTCtrlrxMask = rxmask;
    ul_m->DECTCtrltxMask = txmask;
    for(i = 0; i < MAX_DECTCHANNEL; i++) {
        enum _logic_chan_ul ul_chan = logic_chan_DECT_Kanal_1 + i;
        if(rxmask & (1 << ul_chan)){
            ul_m->DECTCtrl_rxbuf[i] = ul_m->RxData + ul_m->UlChanToCodecChan[ul_chan].fifo_index;
            ul_m->SharedMemory->RxOpenMask |= (1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
            ul_m->FirstDECTChannel = i + 1;
        } else {
            ul_m->DECTCtrl_rxbuf[i] = NULL;
            ul_m->SharedMemory->RxOpenMask &= ~(1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
        }
        if(txmask & (1 << ul_chan)){
            ul_m->DECTCtrl_txbuf[i]         = ul_m->TxData + ul_m->UlChanToCodecChan[ul_chan].fifo_index;
            ul_m->SharedMemory->TxOpenMask |= (1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
            ul_m->DECTCtrl_TxReadyMask     |= (1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
            ul_m->FirstDECTChannel = i + 1;
        } else {
            ul_m->DECTCtrl_txbuf[i] = NULL;
            ul_m->SharedMemory->TxOpenMask &= ~(1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
            ul_m->DECTCtrl_TxReadyMask     &= ~(1 << ul_m->UlChanToCodecChan[ul_chan].codec_chan);
        }
        /*--- printk("pcmlink_ul_config_dectcontrol: ul_m->DECTCtrl_txbuf[%d] = %p (%p %d %d) \n", i, ul_m->DECTCtrl_txbuf[i], ul_m->TxData, ul_m->UlChanToCodecChan[ul_chan].codec_chan, ul_m->UlChanToCodecChan[ul_chan].fifo_index); ---*/
        /*--- printk("pcmlink_ul_config_dectcontrol: ul_m->DECTCtrl_rxbuf[%d] = %p (%p %d %d)\n", i, ul_m->DECTCtrl_rxbuf[i],  ul_m->RxData, ul_m->UlChanToCodecChan[ul_chan].codec_chan, ul_m->UlChanToCodecChan[ul_chan].fifo_index); ---*/
    }
    if(ul_m->DECTnotification) {
        ul_m->DECTnotification(ul_m->FirstDECTChannel, MAX_DECTCHANNEL - ul_m->FirstDECTChannel);
    }
    pcmlink_ul_unlock(interrupt_flags);
}
EXPORT_SYMBOL(pcmlink_ul_config_dectcontrol);

/*--------------------------------------------------------------------------------*\
 * nur fuer ISDN-Treiber: Notifikation ab welchen DECT-Channel VOICE-Daten moeglich sind
 * MaxDECTCchannel: maximale Anzahl der DECT-Kanaele fuer VOICE
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_register_dectcontrolnotification(void notification(unsigned int FirstDECTChannel, unsigned int MaxDECTCchannel)){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();

    if(ul_m == NULL) {
        return NULL;
    }
    if(ul_m->DECTnotification) {
        return NULL;
    }
    ul_m->DECTnotification = notification;
    return ul_m;
}
EXPORT_SYMBOL(pcmlink_ul_register_dectcontrolnotification);

/*--------------------------------------------------------------------------------*\
 * nur fuer ISDN-Treiber: Notification abmelden
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_unregister_dectcontrolnotification(void *handle){
    struct _pcmlink_ul_manager *ul_m =( struct _pcmlink_ul_manager *)handle;
    if((ul_m == NULL) || (ul_m->ll_handle == NULL)) {
        return;
    }
    ul_m->DECTnotification = NULL;
}
EXPORT_SYMBOL(pcmlink_ul_unregister_dectcontrolnotification);

static const char *activity_table[] =  {
    "B1 ",   "B2 ",   "B1_ ", "B2_ ", "B1NT ", "B2NT ", "BP ",   "BT",
    "BV1 ",  "BV2 ",  "BV3 ", "BV4 ", "BV5",   "BV1_ ", "BV2_ ", "BV3_ ",
    "BV4_ ", "BV5_ ", "BD1 ", "BD2 ", "BD3 ",  "BD4 ",  "BD5 ",  "BD6 ",
    "BM1 ",  "BM2 ",  "BM3 ", "B? ",  "B? ",   "B? ",   "B? ",   "B? ",
    "DTE ",  "DNT ",  "P ",   "D ",   "S1 ",   "S2 ",   "S3 ",   "? ",
    "? ",    "? ",    "? ",   "? ",   "? ",    "? ",    "? ",    "? ",
    "? ",    "? ",    "? ",   "? ",   "? ",    "? ",    "? ",    "? ",
    "? ",    "? ",    "? ",   "? ",   "? ",    "? ",    "? ",    "? "
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC void print_activity_mask(unsigned long long mask) {
    int i;
    char buf[4 * 64 +1];
    buf[0] = 0;
    for(i = 0; i < 64; i++) {
        if(mask & ((unsigned long long)1 << i)) {
            strcat(buf, activity_table[i]);
        }
    }
    printk(KERN_ERR"ACTIVITY(%llx): %s\n", mask, buf);
}
/*--------------------------------------------------------------------------------*\
 * Ausschalten des FS/Timers bei Nichtaktivitaet
 * set: -1 intern reserviert !
\*--------------------------------------------------------------------------------*/
int pcmlink_ul_activity(long long mask, int set){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags;
    unsigned long long new;

    if(ul_m == NULL) {
        return 0;
    }
    /*--- printk("pcmlink_ul_activity: %llx %x\n", mask, set); ---*/
    if(set == -1) {
        ul_m->suspend = pcmlink_ll_resumesuspend(0);
        return 1;
    }
    interrupt_flags = pcmlink_ul_lock();
    if(set == 0) {
        new = ul_m->activity_mask & ~mask;
        if((new == 0) && ul_m->activity_mask) {
            ul_m->suspend = pcmlink_ll_resumesuspend(0);
        }
    } else {
        new = ul_m->activity_mask | mask;
        if((new) && (ul_m->activity_mask == 0)) {
            ul_m->suspend = pcmlink_ll_resumesuspend(1);
        }
    }
    if(ul_m->activity_mask != new) {
        ul_m->activity_mask = new;
        if(ul_m->show_act) {
            print_activity_mask(new);
        }
    }
    pcmlink_ul_unlock(interrupt_flags);
    return ul_m->suspend;
}
EXPORT_SYMBOL(pcmlink_ul_activity);
/*--------------------------------------------------------------------------------*\
   Meldet dynamischen HwChannel-Support (z.B. Mini) am PCM-Router an
   maxslotlen: liefert die maximale Groesse des Buffers pro Callback in Bytes (Wideband 16 Bit-linear)
   maxslots:   liefert maximal gleichzeitig anmeldbare HwChannels
   idname:      Identifikator (Mini: "MINI")
   RxTxCallback(): Callback: wird mit festen 8 msec Trigger bei aktivierter Verbindung regelmaessig aufgerufen
                   channel_id:  die mit fonctrl ausgehandelte Channel-ID - Achtung - durch Ab/Aufbauverzoegerung
                   durchaus auch nicht zugeordnet (DynHwChan muss Callbackaufruf entsprechend ignorieren)!
                   *p_txrx:  Pointer auf Daten zum DynHwChan -> muss umgesetzt werden auf Pointer mit Daten fuer Router
                             Daten muessen bis zum naechsten Aufruf der RxTxCallback() gueltig bleiben!
                   *slotlen: Laenge zum DynHwChan (Byte) -> gleichzeitig "Loadbalance"-Wert: soviel Daten erwartet der Router.
                             Muss umgesetzt werden auf Laenge der zum Router zu sendenden Daten.
                             Falls DynHwChan nicht soviel Daten liefern kann, so kann er auch weniger Daten liefern, aber nie mehr!
                             (PLC des Routers schlaegt zu)
                   Kontext:  Achtung! Interrupt/Tasklet-Kontext: Nur sehr eingeschraenkte Verwendung von Kernelfunktionen
                             in der Callback erlaubt
    Returnwert: Handle
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_register_dynhwchannel_control(unsigned short *maxslotlen, unsigned short *maxslots, const char *idname,
                                       void RxTxCallback(unsigned int channel_id, unsigned char **p_txrx, unsigned short *slotlen)){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int i;
    *maxslotlen = 0;
    *maxslots   = 0;

    if(ul_m == NULL) {
        return NULL;
    }
    /*--- momentan nur Mini-Support ---*/
    if(strcmp(idname, "MINI")) {
        return NULL;
    }
    *maxslotlen = sizeof(ul_m->dynhwchan[0].buf_to_dynhwchan);
    *maxslots   = PCMLINK_MAX_DYNHW_CHAN;
    for(i = 0; i < PCMLINK_MAX_DYNHW_CHAN; i++) {
        ul_m->dynhwchan[i].channel_id = INVALID_CHANNEL_ID;
        ul_m->dynhwchan[i].dynhwchan_rxtxcallback = RxTxCallback;
    }
    return &ul_m->dynhwchan[0];
}
EXPORT_SYMBOL(pcmlink_ul_register_dynhwchannel_control);
/*--------------------------------------------------------------------------------*\
 * Meldet HwChannel-Support am PCM-Router ab
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_release_dynhwchannel_control(void *handle){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags;
    unsigned int i;
    if(ul_m == NULL) {
        return;
    }
    /*--- momentan nur Mini-Support ---*/
    if(handle != &ul_m->dynhwchan[0]) {
        printk(KERN_ERR"pcmlink_ul_release_dynhwchannel_control: invalid handle %p\n", handle);
        return;
    }
    interrupt_flags = pcmlink_ul_lock();
    for(i = 0; i < PCMLINK_MAX_DYNHW_CHAN; i++) {
        ul_m->dynhwchan[i].channel_id = INVALID_CHANNEL_ID;
        ul_m->dynhwchan[i].dynhwchan_rxtxcallback = NULL;
    }
    pcmlink_ul_unlock(interrupt_flags);
}
EXPORT_SYMBOL(pcmlink_ul_release_dynhwchannel_control);
#if 0
/*--------------------------------------------------------------------------------*\
 * am Ende des Routers handlen
\*--------------------------------------------------------------------------------*/
STATIC void pcmlink_handle_dynhwchans(struct _pcmlink_ul_manager *ul_m) {
    static unsigned char linear_silencebuf[LIN_TRANSFER_SIZE];
    unsigned int i;

    for(i = 0; i < PCMLINK_MAX_DYNHW_CHAN; i++) {
        if(ul_m->dynhwchan[i].dynhwchan_rxtxcallback) {
            if(ul_m->dynhwchan[i].channel_id != INVALID_CHANNEL_ID) {
                unsigned char *buf = ul_m->dynhwchan[i].buf_to_dynhwchan;
                unsigned short len = ul_m->dynhwchan[i].todyn_hwchansize;
                if(len == 0) {
                    /*--- immer Duplex bedienen ---*/
                    len  = LIN_TRANSFER_SIZE;
                    buf  = linear_silencebuf;
                }
                ul_m->dynhwchan[i].dynhwchan_rxtxcallback(ul_m->dynhwchan[i].channel_id, &buf, &len);
                ul_m->dynhwchan[i].fromdyn_hwchansize = len;
                ul_m->dynhwchan[i].buf_from_dynhwchan = buf;
                ul_m->dynhwchan[i].todyn_hwchansize   = 0;
                ul_m->dynhwchan[i].channel_id         = INVALID_CHANNEL_ID;
            } else {
                ul_m->dynhwchan[i].fromdyn_hwchansize = 0;
                ul_m->dynhwchan[i].buf_from_dynhwchan = NULL;
            }
        }
    }
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_display_transpchannel(void) {
    unsigned int i, chan;
    unsigned int mask;
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();

    if(ul_m == NULL) {
        return;
    }
    for(i = 0; i < MAX_SLOTTRANSP_INSTANCE; i++) {
        struct _pcmlink_ul_slottranspmask *pslottransp = &ul_m->SlotTransp[i];
        mask = pslottransp->ctrlslotmask;
        if(pslottransp->ctrlslotmask == 0) {
            continue;
        }
        chan = 0;
        while(mask) {
            if((mask & 1) == 1) {
                STD_PRINTF(("DECT%x <- DECT_TRANSP(%x): %s(%d)\n", chan, i, pslottransp->pbobfilter ? "G722" : "DATA", pslottransp->ctrlslotlen));
            }
            mask >>= 1;
            chan++;
       }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void lpcmlink_slottranspdata(struct _pcmlink_ul_manager *ul_m) {
    unsigned int mask, chan;
    unsigned int i, ii;
    unsigned short *prxdst, *prxsrc, *ptxsrc, *ptxdst;
    unsigned long  fpga_hwmask;

    fpga_hwmask = PCMRoute_GetFPGAHwMask();
    
    for(i = 0; i < MAX_SLOTTRANSP_INSTANCE; i++) {
        struct _pcmlink_ul_slottranspmask *pslottransp = &ul_m->SlotTransp[i];
        int idx = 0;
        if(pslottransp->ctrlslots == 0) {
            continue;
        }
        assert(pslottransp->RxTxCallback);
        pslottransp->RxTxCallback(pslottransp->ref, pslottransp->ctrlslots, pslottransp->rxbuf, pslottransp->txbuf, pslottransp->ctrlslotlen);
        /*--- da nur 8 bittig muss jetzt in den Fifobuffer interleaved werden ---*/
        mask = pslottransp->ctrlslotmask;
        if(fpga_hwmask & (pslottransp->ctrlslotmask << logic_chan_DECT_Kanal_1)) {
            STD_PRINTF(("[pcmlink]error: conflict DECT_TRANSP(%d: slot:%x-%s) -  with telefon (ulmask: %x)\n", i, pslottransp->ctrlslotmask, pslottransp->pbobfilter ? "G722" : "DATA", fpga_hwmask));
            pcmlink_ul_closeslots(&ul_m->SlotTransp[i]);
            continue;
        }
        chan = 0;
        while(mask) {
            if((mask & 1) == 0) {
                mask >>= 1;
                chan++;
                continue;
            }
            prxsrc = (unsigned short *)(ul_m->RxData + ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1 + chan].fifo_index);
            ptxdst = (unsigned short *)(ul_m->TxData + ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1 + chan].fifo_index);

            assert(pslottransp->rxbuf[idx]);
            assert(pslottransp->txbuf[idx]);

            prxdst = (unsigned short *)pslottransp->rxbuf[idx];
            ptxsrc = (unsigned short *)pslottransp->txbuf[idx];
#if defined(PCMROUTE_SUPPORT_G722_64)
            if(pslottransp->pbobfilter) {
                if(ul_m->bobfreq) {
                    pcmroute_sintone(ul_m->bobfreq, &pslottransp->bobstartfreq, ptxsrc, ul_m->bobamp, 1, pslottransp->ctrlslotlen / sizeof(short));
                }
                filter_bob_g722(pslottransp->pbobfilter, ptxsrc, (unsigned char *)ptxdst);
            } else
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
                    {
                for(ii = 0; ii < pslottransp->ctrlslotlen / sizeof(short); ii++) {
                    *prxdst++ = extract_le_aligned_word(prxsrc);
                    prxsrc += 2;
                    set_le_aligned_word(ptxdst++, *ptxsrc);
                    set_le_aligned_word(ptxdst++, *ptxsrc++);
                }
            }
            idx++;
            chan++;
            mask >>= 1;
        }
        ul_m->SharedMemory->TxReadyChan |=  (pslottransp->ctrlslotmask << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan);
        ul_m->SharedMemory->RxReadyChan &= ~(pslottransp->ctrlslotmask << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan);
    }
}
/*--------------------------------------------------------------------------------*\
 * Oeffnet definierte Slots
 * linkhandle:   Maske fuer zu verwendenden Slots (inklusive Ctrl-Channel)
 * ref:          Referenz fuer Aufrufer
 * RxTxCallback: Callback fuer die Slotdaten. Der Aufruf erfolgt direkt aus dem Irq-Kontext
 *               im 8 msec Takt. Achtung! Irq-Kontext bedeutet eingeschraenkter Funktionsumfang
 *               und spezielle dynamische Speichernutzung (GFP_ATOMIC)
 *  transp_flag: 0: Samples 16 KHz (wird in G722 konvertiert), 1 : transp
 *   Parameter RxTxCallback:
 *              ref:          oben angebene Referenz
 *              slotentries:  Anzahl der Slots (prxslottab[slotentries]/ptxslottab[slotentries])
 *              prxslottab[]: Slotzeigertabelle fuer vom PCM-Bus empfangene Daten
 *                            im Aufruf muessen die Daten ausgewertet/umkopiert werden
 *              ptxslottab[]: Slotzeigertabelle fuer zum PCM-Bus zu verschickende Daten -
 *                            im Aufruf zu fuellen
 *              slotlen:      Laenge der Daten pro Slot in Byte
 *
 *  Returnparameter: Slothandle
 *              NULL: falls Slots bereits belegt
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_openslots(void *linkhandle, void *ref,
                           void (*RxTxCallback)(void *ref, short slotentries, unsigned char *prxslottab[], unsigned char *ptxslottab[], size_t slotlen),
                           unsigned int transp_flag) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int interrupt_flags, i, ii, mask, cnt, maxchan = 0;
    unsigned char *p;

    if(ul_m == NULL) {
        printk(KERN_ERR"pcmlink_ul_openslots: use only after isdn-driver start\n");
        return NULL;
    }
    if(ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_2].fifo_size == 0) {
        printk(KERN_ERR"pcmlink_ul_openslots: error - transparent channels not supported\n");
        return NULL;
    }
    interrupt_flags = pcmlink_ul_lock();
    for(i = 0; i < MAX_SLOTTRANSP_INSTANCE; i++) {
        struct _pcmlink_ul_slottranspmask *pslottransp = &ul_m->SlotTransp[i];
        if(pslottransp->ctrlslotmask == 0) {
            pslottransp->ctrlslotmask = ((unsigned int)linkhandle & 0xFF);
            pcmlink_ul_unlock(interrupt_flags);
            if(pslottransp->ctrlslotmask == 0) {
                printk(KERN_ERR"pcmlink_ul_openslots: error: no valid slots linkhandle=%x\n", (unsigned int)linkhandle);
                return NULL;
            }
            if(pslottransp->ctrlslotmask & 0x1){
                /*--- Ctrl_Channel ---*/
                printk(KERN_ERR"pcmlink_ul_openslots: error: ctrl-slot used linkhandle=%x\n", (unsigned int)linkhandle);
                return NULL;
            }
            mask = pslottransp->ctrlslotmask, cnt = 0;
            while(mask) {
                if(mask & 0x1) cnt++;
                mask >>= 1;
                maxchan++;
            }
            if((maxchan > (logic_chan_MaxChan - logic_chan_DECT_Kanal_1)) || (maxchan == 0)) {
                printk(KERN_ERR"pcmlink_ul_openslots: error: invalid linkhandle (%x)\n", (unsigned int)linkhandle);
                return NULL;
            }
            if(transp_flag == 0) {
                pslottransp->ctrlslotlen = 128 * 2;
            } else {
                pslottransp->ctrlslotlen = ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_2].fifo_size / sizeof(short); /*--- 8 Bit Slotsize ---*/
            }
            p = kmalloc(cnt * 2 * pslottransp->ctrlslotlen, GFP_ATOMIC);
            if(p == NULL) {
                printk(KERN_ERR"pcmlink_ul_openslots: error: can't allocate memory\n");
                return NULL;
            }
            for(ii = 0; ii < cnt; ii++) {
                pslottransp->rxbuf[ii] = p;
                p +=  pslottransp->ctrlslotlen;
                pslottransp->txbuf[ii] = p;
                p +=  pslottransp->ctrlslotlen;
                if(transp_flag == 0) {
                    if(cnt != 1) {
                        printk(KERN_ERR"pcmlink_ul_openslots: error: to much channel for audio\n");
                        kfree(pslottransp->rxbuf[0]);
                        return NULL;
                    }
#if defined(PCMROUTE_SUPPORT_G722_64)
                    pslottransp->pbobfilter = open_bob_g722();
#endif/*--- #else ---*//*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
                    if(pslottransp->pbobfilter == NULL) {
                        printk(KERN_ERR"pcmlink_ul_openslots: error: can't allocate G722-Codec\n");
                        kfree(pslottransp->rxbuf[0]);
                        return NULL;
                    }
                }
            }
	        pslottransp->RxTxCallback = RxTxCallback;
	        pslottransp->ref = ref;
            interrupt_flags = pcmlink_ul_lock();
            ul_m->SharedMemory->TxOpenMask |= (pslottransp->ctrlslotmask) << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan;
            ul_m->SharedMemory->RxOpenMask |= (pslottransp->ctrlslotmask) << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan;
            PCMRoute_SetDebug(0x2); /*--- gelockt ausfuehren!! ---*/
            pcmlink_ul_unlock(interrupt_flags);
            pslottransp->ctrlslots = cnt;
            DBG_UL_TRC("pcmlink_ul_openslots: %d(%p) open slots: %d mask %x(%x)\n", i, pslottransp, pslottransp->ctrlslots, pslottransp->ctrlslotmask, ul_m->SharedMemory->TxOpenMask);
            return pslottransp;
        }
    }
    pcmlink_ul_unlock(interrupt_flags);
    return NULL;
}
EXPORT_SYMBOL(pcmlink_ul_openslots);
/*--------------------------------------------------------------------------------*\
 * Schliesst aktuelle Slotverbindung
 * slothandle: Handle von pcmlink_ul_openslots()
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_closeslots(void *slothandle) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int i, interrupt_flags;
    if(ul_m == NULL) return;
    interrupt_flags = pcmlink_ul_lock();
    for(i = 0; i < MAX_SLOTTRANSP_INSTANCE; i++) {
        struct _pcmlink_ul_slottranspmask *pslottransp = &ul_m->SlotTransp[i];
        if(pslottransp == slothandle) {
            DBG_UL_TRC("pcmlink_ul_closeslots: %d(%p) %d(%x)\n", i, pslottransp, pslottransp->ctrlslots, ul_m->SharedMemory->TxOpenMask);
            ul_m->SharedMemory->TxOpenMask &= ~((pslottransp->ctrlslotmask) << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan);
            ul_m->SharedMemory->RxOpenMask &= ~((pslottransp->ctrlslotmask) << ul_m->UlChanToCodecChan[logic_chan_DECT_Kanal_1].codec_chan);
            pslottransp->ctrlslotmask = 0;
            pslottransp->ctrlslots    = 0;
#if defined(PCMROUTE_SUPPORT_G722_64)
            if(pslottransp->pbobfilter) {
                close_bob_g722(pslottransp->pbobfilter);
                pslottransp->pbobfilter = NULL;
            }
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
            PCMRoute_SetDebug(0x2); /*--- gelockt ausfuehren!! ---*/
            pcmlink_ul_unlock(interrupt_flags);
            kfree(pslottransp->rxbuf[0]);
            return;
        }
    }
    pcmlink_ul_unlock(interrupt_flags);
    printk(KERN_ERR"pcmlink_ul_closeslots: error - invalid slothandle %p\n", slothandle);
}
EXPORT_SYMBOL(pcmlink_ul_closeslots);
/*--------------------------------------------------------------------------------*\
 * Anhand des linkhandles wird ein evtl. schon existierendes Open-Handle
 * ermittelt. Falls nicht wird NULL zurueckgeliefert
\*--------------------------------------------------------------------------------*/
void *pcmlink_ul_linkhandle_to_handle(void *linkhandle) {
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();
    int i;

    if(ul_m == NULL) return NULL;
    for(i = 0; i < MAX_SLOTTRANSP_INSTANCE; i++) {
    }
    linkhandle = linkhandle;
    return NULL;
}
EXPORT_SYMBOL(pcmlink_ul_linkhandle_to_handle);

/*--------------------------------------------------------------------------------*\
 * Audio anmelden am pcmlink-Treiber
 * pcmlink_audio:  Callbacks
 * smp_fifo_count: liefert die Anzahl der Samples pro Aufruf (pro Channel) zurueck
 * channels: Anzahl Channel (momentan Fix auf 2)
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
static int audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();

    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink]audio_register: no init\n");
        return -1;
    }
    if((pcmlink_audio == NULL) || (smp_fifo_count == NULL)) {
        DBG_UL_ERR("[pcmlink]audio_register: inval param\n");
        return -2;
    }
    if(ul_m->audio.pcmlink_audio_get) {
        DBG_UL_ERR("[pcmlink]audio_register: already registered\n");
        return -3;
    }
    memcpy(&ul_m->audio, pcmlink_audio, sizeof(ul_m->audio));
    *smp_fifo_count = VOIP_FIFO_SIZE * (AUDIO_SLOTS / 2) / sizeof(short);
    *channels       = PCMBUS_MAX_AUDIOCHAN(ul_m->SharedMemory);
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Audio abmelden am pcmlink-Treiber
\*--------------------------------------------------------------------------------*/
static void audio_unregister(void){
    struct _pcmlink_ul_manager *ul_m = get_ul_manager();

    if(ul_m == NULL) {
        DBG_UL_ERR("[pcmlink]audio_unregister: no init\n");
        return;
    }
    memset(&ul_m->audio, 0, sizeof(ul_m->audio));
}
#if defined(PCMLINK_UK0_HACK)
#include "pcmroute_intern.h"
struct _uk0struct {
    unsigned char txbuf[64+64+16];
    int (*RxTxCallback)(unsigned char **p_txrx, int activate);
    int te_activate;
    int te_state;
    int te_noprepare;
} uk0struct;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void lpcmlink_uk0_te_set(unsigned int cmd) {
    if(cmd & 1) {
        uk0struct.te_activate = 1;
    } else if(cmd & 2) {
        uk0struct.te_activate = 0;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int lpcmlink_uk0_te_state(void) {
    return uk0struct.te_state ? (0x7 << 28) : (0x3 << 28);
}
/*--------------------------------------------------------------------------------*\
 * RxTxCallback: Returnwert State von TE
 * RxTxCallback wird alle 8 msec getriggert - es gibt Daten B1/B2/D entsprechend S0-Bus interleaved
 * activate:    0: Deaktivieren 1: TE aktiv
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_register_uk0(int RxTxCallback(unsigned char **p_txrx, int activate)){
    uk0struct.RxTxCallback = RxTxCallback;
}
EXPORT_SYMBOL(pcmlink_ul_register_uk0);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_ul_release_uk0(void){
    uk0struct.RxTxCallback = NULL;
}
EXPORT_SYMBOL(pcmlink_ul_release_uk0);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_uk0data(struct _pcmlink_ul_manager *ul_m) {
    unsigned int i, ii;
    if(uk0struct.RxTxCallback) {
        short *teb1_buf = (short *)(ul_m->TxData + ul_m->UlChanToCodecChan[logic_chan_B1_Kanal_TE].fifo_index);
        short *teb2_buf = (short *)(ul_m->TxData + ul_m->UlChanToCodecChan[logic_chan_B2_Kanal_TE].fifo_index);
        unsigned char *ted_buf  = (ul_m->TxData + ul_m->UlChanToCodecChan[logic_chan_D_Kanal_TE].fifo_index);
        unsigned char  *rxtx    = uk0struct.txbuf;
        unsigned char *tx;

        tx = rxtx;

        if(uk0struct.te_noprepare == 0) {
            for(i = 0 ; i < 8; i++) {
                /*--- 8 B1 + 8 B2 + 2 D ---*/
                for(ii = 0 ; ii < 8; ii++) {
                    *tx++ = _pcm4ALaw(*teb1_buf++);
                }
                for(ii = 0 ; ii < 8; ii++) {
                    *tx++ = _pcm4ALaw(*teb2_buf++);
                }
                *tx++ = *ted_buf++;
                *tx++ = *ted_buf++;
            }
        }
        uk0struct.te_state = uk0struct.RxTxCallback(&rxtx, uk0struct.te_activate);
        teb1_buf = (short *)(ul_m->RxData + ul_m->UlChanToCodecChan[logic_chan_B1_Kanal_TE].fifo_index);
        teb2_buf = (short *)(ul_m->RxData + ul_m->UlChanToCodecChan[logic_chan_B2_Kanal_TE].fifo_index);
        ted_buf  = (ul_m->RxData + ul_m->UlChanToCodecChan[logic_chan_D_Kanal_TE].fifo_index);
        if(uk0struct.te_state) {
            uk0struct.te_noprepare = 0; /*--- ab jetzt auch Daten fuellen ---*/
            for(i = 0 ; i < 8 && rxtx; i++) {
                unsigned char dkanal, b1, b2;
                /*--- 8 B1 + 8 B2 + 2 D ---*/
                for(ii = 0 ; ii < 8; ii++) {
                    *teb1_buf++ = pcmrouter_convpcm_8to16[revbyte[*rxtx++]];
                }
                for(ii = 0 ; ii < 8; ii++) {
                    *teb2_buf++ = pcmrouter_convpcm_8to16[revbyte[*rxtx++]];
                }
                *ted_buf++ = *rxtx++;
                *ted_buf++ = *rxtx++;
            }
        } else {
            if(uk0struct.te_noprepare == 0) {
                /*--- nur einmal leeren wenn S0-Bus deaktiviert ---*/
                memset(uk0struct.txbuf, 0xFF, sizeof(uk0struct.txbuf));
                uk0struct.te_noprepare = 1;
            }
            /*--- immer leeren, falls wir Schrott über Slot reinbekommen haben ---*/
            for(i = 0; i < 64; i++) {
                *teb1_buf++ = 0x350;
                *teb2_buf++ = 0x350;
            }
            memset(ted_buf, 0xFF, 16);
        }
    }
}
#endif/*--- #if defined(PCMLINK_UK0_HACK) ---*/
