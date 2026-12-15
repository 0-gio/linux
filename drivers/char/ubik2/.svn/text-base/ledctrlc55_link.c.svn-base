/*--------------------------------------------------------------------------------*\
 * Nur UR8 (C55)
 * Bitfileunabhängiger Part fuer Kommunikation mit MIPS unter Verwendung des C55
 * OS-unabhaengig !
 *
 *  ExportFkt.: 
 *  C55Link_...
 *
 *  c55 triggert pcmlink_ll.c
 *  Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *  ruft regelmaessig C55Link_Poll() auf.    
 *
 *       +------------+             +--------------------+
 *  TDM  |  C55       |-------------|  ledctrlc55_link.c |  
 *       |           | shared memory | pcmlink_spi.c     |   -> /var/led_write
 *       |            |-------------|  c55x_load.c       |   <- /var/led_read
 *       +------------+             +--------------------+   -> pcmlink_audio-Callbacks
 *                                  | pcmlink_ll.c       |   <-> pcmlink_spi Read/Write
 *                                  +--------------------+                                                      
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/mm.h> 
#include <linux/avm_debug.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#include <asm/mach_avm.h>
#ifdef CONFIG_FUSIV
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ikan_mips/vx180.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/
#include <vx180.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/
#endif /*--- #ifdef CONFIG_FUSIV ---*/
#include "mcsptdm_os.h"
#include "pcmlink_main.h"
#include "c55_link.h"

#include <linux/pcmlink_ul.h>
#include <linux/pcmlink_audio.h>
#include <linux/ar7wdt.h>

#include "pcmroute.h"
#include "pcmroute_intern.h"

#define PRINTK avm_DebugPrintf
#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_os.h"
#include "mcsptdm_link.h"

#include "ledctrl_intern.h"
#include "fpga_memshared.h"
#include "c55_interface.h"
#include "ledctrl.h"
#include "audio.h"
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
#include <linux/avm_event.h>
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/

/*--- #define DEBUG_C55LEDCTRLLINK ---*/

static spinlock_t gLock;

#if defined(DEBUG_C55LEDCTRLLINK)
#define DBG_TRC(args...)    printk(args)     
#else/*--- #define DBG_TRC ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #define DBG_TRC ---*/

#define REG_IDX(a)              ((a) /  sizeof(unsigned int))
#define REG_LEDCTRLTDM_MAX  REG_IDX(0x4C)

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _c55ledctrl_priv {
    void *ll_handle;
    void *DbgHandle;
    struct _pcmlink_audio audio;
    struct _audio_dbg_if audio_dbg;
    struct _ledctrl_mmap_if ledctrl_mmap;
    unsigned int dump;
    unsigned char *pLedTx;
    unsigned char *pLedRx;
    unsigned char *pAudio;
    unsigned char *pMsgToMipsData;
    enum {nlr_init = 0, nlr_activate_req, nlr_activate_wait_for_resp, nlr_activate, nlr_deactivate } State;
    unsigned int life_resp;
    unsigned int stopped;
    void *PowerHandle;
    struct  _pcmlink_dsp_mips *sharedmem;
    struct _chan_configmsg_dsptomips dspfw_version;
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    void *ledtouchevent;
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
}gC55LedCtrl;

#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ledtouch_notify(void *context, enum _avm_event_id id) {
    struct _c55ledctrl_priv *pledc55ctrl = (struct _c55ledctrl_priv *)context;
    struct _avm_event_push_button *event;
    unsigned int idx;
    int handled;
    if(id != avm_event_id_push_button) {
        return;
    }
    for(idx = 0; idx < 4; idx++) {
        /*--- RxReadyChan wird fuer Touch missbraucht ---*/
        if(pledc55ctrl->sharedmem->RxReadyChan & (1 << idx)) { 
            printk(KERN_WARNING "TOUCH(%d)\n", idx);
            break;
        }
    }
    if(idx == 4) {
        return;
    }
    pledc55ctrl->sharedmem->RxReadyChan = 0;
    event = (struct _avm_event_push_button *)kmalloc(sizeof(struct _avm_event_push_button), GFP_ATOMIC);
    if(event == NULL) {
        printk(KERN_WARNING "[ledctrl]can't alloc event: %d\n", id);
        return;
    }
    event->id  = id;
    event->key = idx == 0 ?  avm_event_push_button_key_13 :
                 idx == 1 ?  avm_event_push_button_key_15 :
                 idx == 2 ?  avm_event_push_button_key_17 : avm_event_push_button_key_19;
    event->pressed         = 300;
    handled = avm_event_source_trigger(pledc55ctrl->ledtouchevent, id, sizeof(struct _avm_event_push_button), event);
    if(handled == 0) {
        printk(KERN_WARNING "[ledctrl]event: %d not handled\n", id);
    }
}
#endif/*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
/*--------------------------------------------------------------------------------*\
 * Audio anmelden am pcmlink-Treiber
 * pcmlink_audio:  Callbacks
 * smp_fifo_count: liefert die Anzahl der Samples pro Aufruf (pro Channel) zurueck
 * channels: Anzahl Channel (momentan Fix auf 2)
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
static int ledctrlc55_audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels){
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;

    if(pledc55ctrl->ll_handle == NULL) {
        DBG_ERR(("[pcmlink]audio_register: no ledctrl_init\n"));
        return -1;
    }
    if((pcmlink_audio == NULL) || (smp_fifo_count == NULL)) {
        DBG_ERR(("[pcmlink]audio_register: inval param\n"));
        return -2;
    }
    if(pledc55ctrl->audio.pcmlink_audio_get) {
        DBG_ERR(("[pcmlink]audio_register: already registered\n"));
        return -3;
    }
    memcpy(&pledc55ctrl->audio, pcmlink_audio, sizeof(pledc55ctrl->audio));
    *smp_fifo_count = LEDCTRL_FIFO_SIZE * (AUDIO_SLOTS / 2) / sizeof(short);
    *channels       = 2;
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Audio abmelden am pcmlink-Treiber
\*--------------------------------------------------------------------------------*/
static void ledctrlc55_audio_unregister(void){
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    memset(&pledc55ctrl->audio, 0, sizeof(pledc55ctrl->audio));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ledctrlc55_audio_readconfig(unsigned int addr) {
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    unsigned int addr_idx  = REG_IDX(addr);

    if(pledc55ctrl->State != nlr_activate) {
        return 0;
    }
    if(addr_idx > REG_LEDCTRLTDM_MAX){
        return 0;
    }
    return pledc55ctrl->sharedmem->PCMRegister.Value[addr_idx];
}
/*--------------------------------------------------------------------------------*\
 * Achtung! Asynchron - ein nachfolgendes (sofortiges) Lesen ergibt nicht diesen Wert
\*--------------------------------------------------------------------------------*/
static void ledctrlc55_audio_writeconfig(unsigned int addr, unsigned int val) {
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    struct _fpga_register *pfpga_reg;
    unsigned int addr_idx  = REG_IDX(addr);

    if(pledc55ctrl->State != nlr_activate) {
        return;
    }
    if(addr_idx > REG_LEDCTRLTDM_MAX){
        return;
    }
    pfpga_reg = &pledc55ctrl->sharedmem->PCMRegister;
    {
    LOCK();
    fpgareg_queue_write(pfpga_reg, val, addr_idx, 0);
    UNLOCK();
    }
}
#if defined(CONFIG_AVM_POWER)
/*--------------------------------------------------------------------------------*\
 * PCM-Bus anhalten
 * 0: deaktivieren
 * 1: aktivieren
\*--------------------------------------------------------------------------------*/
static int ledctrl_CallBackPowerManagmentControl(int state){
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    LOCK();
    switch(state) {
        case 0:
            if(pledc55ctrl->State == nlr_activate) {
                pledc55ctrl->stopped = 1;
                pledc55ctrl->State   = nlr_deactivate;
                UNLOCK();
                return 0;
            }
            UNLOCK();
            return 1;
        case 1:
            if(pledc55ctrl->stopped) {
                C55LEDCtrlLink_ReinitPCMBus();
                pledc55ctrl->State   = nlr_activate_req;
                pledc55ctrl->stopped = 0;
                UNLOCK();
                return 0;
            }
            UNLOCK();
            return 1;
    }
    UNLOCK();
    return 1;
}
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int C55LEDCtrlLink_PreInit(unsigned int flag __attribute__((unused))) {
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    int ret;
    DBG_TRC("use C55-Interface\n");
    LOCK_INIT();
    if((ret = c55xmaininit(c55x_hexfile))) {
        return ret;
    }
    if(ledctrl_mmap_init(&pledc55ctrl->ledctrl_mmap, LED_FRAMEBUFFER)){
        C55LEDCtrlLink_PostExit();
        return -1;
    }
    audio_dbg_init(&pledc55ctrl->audio_dbg, LEDCTRL_FIFO_SIZE * AUDIO_SLOTS);
    gpledctrlaudio_dbg = &pledc55ctrl->audio_dbg;

    pledc55ctrl->ll_handle = pcmlink_ll_init(pcmlink_getlinktype());
    if(pledc55ctrl->ll_handle == NULL) {
        C55LEDCtrlLink_PostExit();
        return -1;
    }
    audio_register_audio_and_reg( ledctrlc55_audio_register, ledctrlc55_audio_unregister, 
                                  ledctrlc55_audio_readconfig, ledctrlc55_audio_writeconfig);
    if(pcmlink_audio_spiinit() != 0) {
        C55LEDCtrlLink_PostExit();
        return -1;
    }
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    pledc55ctrl->ledtouchevent =  avm_event_source_register( "ledtouch", (
                               (((unsigned long long) 1) << avm_event_id_push_button)),
                                ledtouch_notify,
						        pledc55ctrl);
#endif

    pledc55ctrl->DbgHandle = avm_DebugCallRegister("pcmlink_", ledctrl_cmdlineparse, pledc55ctrl);
#if defined(CONFIG_AVM_POWER)
    pledc55ctrl->PowerHandle = PowerManagmentRegister("pcmlink", ledctrl_CallBackPowerManagmentControl);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    pcmlink_ll_activate(pledc55ctrl->ll_handle); /*--- gleich starten ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_Init(void){
    DBG_TRC("%s()\n", __func__);
    if(c55xinit(c55x_hexfile)) {
        PANIC("[%s]can't start c55\n", __func__);
        return;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_Activate(unsigned int (*rxtxcomplete)(void)){
    struct _c55ledctrl_priv *pc55ledctrl = &gC55LedCtrl;
    DBG_TRC("%s()\n", __func__);
    pc55ledctrl->State = nlr_activate_req;
    c55_tdminit(1);
    c55xregistercompletetrigger(rxtxcomplete);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_Deactivate(void){
    struct _c55ledctrl_priv *pc55ledctrl = &gC55LedCtrl;
    DBG_TRC("%s()\n", __func__);
    pc55ledctrl->State = nlr_deactivate;
    c55xunregistercompletetrigger();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_Exit(void) {
    struct _c55ledctrl_priv *pc55ledctrl = &gC55LedCtrl;
    DBG_TRC("%s()\n", __func__);
    pc55ledctrl->State = nlr_init;
    c55xexit();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_PostExit(void) {
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;

    if(pledc55ctrl->ll_handle) {
        pcmlink_ll_exit(pledc55ctrl->ll_handle);
    }
    gpledctrlaudio_dbg = NULL;
    audio_dbg_exit(&pledc55ctrl->audio_dbg);
    ledctrl_mmap_exit(&pledc55ctrl->ledctrl_mmap);

    if(pledc55ctrl->DbgHandle) {
        avm_DebugCallUnRegister(pledc55ctrl->DbgHandle);
        pledc55ctrl->DbgHandle = NULL;
    }
    c55xmainexit();
    pcmlink_audio_spiexit();
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
    if(pledc55ctrl->ledtouchevent) {
        avm_event_source_release(pledc55ctrl->ledtouchevent);
    }
#endif
#if defined(CONFIG_AVM_POWER)
    if(pledc55ctrl->PowerHandle) {
        PowerManagmentRelease(pledc55ctrl->PowerHandle);
        pledc55ctrl->PowerHandle = NULL;
    }
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    if(pledc55ctrl->ll_handle) {
        DBG_TRC("[pcmlink]%s done\n", __func__);
    }
    memset(pledc55ctrl, 0, sizeof(struct _c55ledctrl_priv));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int C55LEDCtrl_Handler(void *ll_handle __attribute__((unused))){
    struct _c55ledctrl_priv *pledc55ctrl = &gC55LedCtrl;
    struct _audio_dbg_if *paudio_dbg = &pledc55ctrl->audio_dbg;
    unsigned int *ptx = (unsigned int *)(pledc55ctrl->pLedTx);
    unsigned short *prx = (unsigned short *)(pledc55ctrl->pLedRx);
    short *buf = NULL;

    /*--- LED ---*/
    ledctrl_rwbufferfordma(&pledc55ctrl->ledctrl_mmap, ptx, prx, LEDCTRL_FIFO_SIZE);

    /*--- Audio  ---*/
    if(paudio_dbg->dbg_bufsize && (paudio_dbg->freq_l || paudio_dbg->freq_r)) {
        pcmroute_sintone(paudio_dbg->freq_l, &paudio_dbg->startfreq_l, paudio_dbg->pdbgbuf, paudio_dbg->amp_l, 2, paudio_dbg->dbg_bufsize  / sizeof(short) / 2);
        pcmroute_sintone(paudio_dbg->freq_r, &paudio_dbg->startfreq_r, &paudio_dbg->pdbgbuf[1], paudio_dbg->amp_r, 2, paudio_dbg->dbg_bufsize / sizeof(short) / 2);
        /*--- DBG_TRC("audio:%x %x %x %x\n", paudio_dbg->dbgbuf[0], paudio_dbg->dbgbuf[1], paudio_dbg->dbgbuf[2], paudio_dbg->dbgbuf[3]); ---*/
        buf = paudio_dbg->pdbgbuf;
    } else if(pledc55ctrl->audio.pcmlink_audio_get) {
        pledc55ctrl->audio.pcmlink_audio_get(&buf);
    }
    if(buf) {
        memcpy(pledc55ctrl->pAudio, buf, LEDCTRL_FIFO_SIZE * AUDIO_SLOTS);
        dma_cache_wback((unsigned int)pledc55ctrl->pAudio, LEDCTRL_FIFO_SIZE * AUDIO_SLOTS);
        if(pledc55ctrl->audio.pcmlink_audio_free) {
            (pledc55ctrl->audio.pcmlink_audio_free)(buf);
        }
    } else {
        /*--- nothing todo: das Loeschen des Buffers erfolgt im C55 nach inteleaven in den DMA-Buffer ---*/
    }
    return 0;
}

/*--------------------------------------------------------------------------------*\
 * context: 0 NonIrq-Context
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_Poll(unsigned context){
    int MsgId, len;
    struct _c55ledctrl_priv *pc55ledctrl = &gC55LedCtrl;

    switch(pc55ledctrl->State) {
        case nlr_init:
            break;
        case nlr_activate_req:
            if(context == 0) {
                pc55ledctrl->sharedmem         = c55xsharedmem();
                pc55ledctrl->sharedmem->MsgReq = ulctrl_msg_activate_req;
                pc55ledctrl->pLedTx            = (unsigned char *)C55LEDCtrlLink_DSP_HOST_ADDR((unsigned long)pc55ledctrl->sharedmem->RxData, 0);
                pc55ledctrl->pLedRx            = pc55ledctrl->pLedTx +  ALIGN_16(LEDCTRL_FIFO_SIZE);
                pc55ledctrl->pAudio            = (unsigned char *)C55LEDCtrlLink_DSP_HOST_ADDR((unsigned long)pc55ledctrl->sharedmem->TxData, 0);
                pc55ledctrl->pMsgToMipsData    = (unsigned char *)C55LEDCtrlLink_DSP_HOST_ADDR((unsigned long)pc55ledctrl->sharedmem->MsgToMipsData, 0);
                pc55ledctrl->State             = nlr_activate_wait_for_resp;
                pc55ledctrl->life_resp         = 100;
                DBG_TRC("Shared Memory: %p pLedTx %p pLedRx %p pAudio %p\n", pc55ledctrl->sharedmem, pc55ledctrl->pLedTx, pc55ledctrl->pLedRx, pc55ledctrl->pAudio);
            }
            break;
        case nlr_activate_wait_for_resp:
            MsgId = pc55ledctrl->sharedmem->MsgResp;
            if(MsgId !=  ulctrl_msg_activate_resp) {
                pc55ledctrl->sharedmem->MsgResp = ulctrl_msg_debug;
                pc55ledctrl->sharedmem->MsgToMipsDataLen = 0;
                if((context == 0) && pc55ledctrl->life_resp) {
                    pc55ledctrl->life_resp--;
                }
                if(pc55ledctrl->life_resp == 0) {
                    printk(KERN_ERR"error: no response of c55link: deactivate link\n");
                    pc55ledctrl->State = nlr_deactivate;
                }
                break;
            }
            DBG_TRC("---- nlr link ready %d %p ----\n",pc55ledctrl->sharedmem->MsgToMipsDataLen, &pc55ledctrl->sharedmem->MsgResp);
            pc55ledctrl->life_resp  = 10;
            pc55ledctrl->State      = nlr_activate;
            /*--- kein break; ---*/
        case nlr_activate:
            MsgId = pc55ledctrl->sharedmem->MsgResp;
            pc55ledctrl->sharedmem->MsgResp = ulctrl_msg_debug;
            len = pc55ledctrl->sharedmem->MsgToMipsDataLen;
            if(len) {
                /*--- DBG_TRC("<len %d>", len); ---*/
                /*--- initiale Version  ---*/
                if((pc55ledctrl->dspfw_version.Flag != -1) && (len == sizeof(pc55ledctrl->dspfw_version)) && 
                  ((struct _chan_configmsg_dsptomips *)pc55ledctrl->pMsgToMipsData)->Flag == -1) {
                    memcpy(&pc55ledctrl->dspfw_version, pc55ledctrl->pMsgToMipsData, len);

                    printk(KERN_ERR"PCMLINK(C55): Version %c.%c%c%c Slots=%u AudioChans %d\n",
                                    (pc55ledctrl->dspfw_version.svnVersion >> 24) & 0xFF,
                                    (pc55ledctrl->dspfw_version.svnVersion >> 16) & 0xFF,
                                    (pc55ledctrl->dspfw_version.svnVersion >> 8)  & 0xFF,
                                    (pc55ledctrl->dspfw_version.svnVersion >> 0)  & 0xFF,
                                    PCMBUS_MAX_CODECCHAN(&pc55ledctrl->dspfw_version),
                                    PCMBUS_MAX_AUDIOCHAN(&pc55ledctrl->dspfw_version)
                                    );
                }
                pc55ledctrl->sharedmem->MsgToMipsDataLen = 0;
            }
            if(MsgId == ulctrl_msg_lifetime_resp) {
                pc55ledctrl->life_resp  = 10;
                /*--- DBG_TRC("<life %d>", pc55ledctrl->life_resp); ---*/
                pc55ledctrl->life_resp++;
            }
            if(context == 0) {
                /*--- Timer-Context ---*/
                pc55ledctrl->sharedmem->MsgReq = ulctrl_msg_lifetime_req;
                if(pc55ledctrl->life_resp == 0) {
                    printk(KERN_ERR"error: no response of c55link: deactivate link\n");
                    pc55ledctrl->State = nlr_deactivate;
                    break;
                }
                pc55ledctrl->life_resp--;
            }
#if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)
            ledtouch_notify(pc55ledctrl, avm_event_id_push_button);
#endif/*--- #else ---*//*--- #if defined(CONFIG_AVM_EVENT) || defined(CONFIG_AVM_EVENT_MODULE)  ---*/
            break;
        case nlr_deactivate:
            pc55ledctrl->sharedmem->MsgReq = ulctrl_msg_deactivate_req;
            pc55ledctrl->State             = nlr_init;
            break;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *C55LEDCtrlLink_SharedMemory(void){
    return c55xsharedmem();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long C55LEDCtrlLink_DSP_HOST_ADDR(unsigned long addr, unsigned int cacheable){
    return c55xtohostaddr(addr, cacheable);
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int  C55LEDCtrlLink_SuspendResume(unsigned int resume __attribute__((unused))){
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_ReinitPCMBus(void){
    DBG_TRC("%s()\n", __func__);
    c55_tdminit(0);
    mdelay(10);
    c55_tdminit(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55LEDCtrlLink_StatusPCMBus(char *prefix, unsigned int checktdm){
    mcsptdm_debug(prefix);
    dsp_checkhw();
    if(checktdm) {
        mcsptdm_checkhw();
    }
}
