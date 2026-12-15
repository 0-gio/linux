/*--------------------------------------------------------------------------------*\
 * es gibt keine FPGA-Hardware, wir emulieren einfach per Timer 
 * dann geht nur noch VOIP <-> Mini etc. 
 *
 *  Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *  ruft regelmaessig VOIPOnlyLink_Poll() auf.    
 *
 *  +------------------+             +----------------+ 
 *  | voiponly_link.c  |-------------|                | 
 *  |      8 msec     | shared memory | pcmlink_ll.c  | <-> PCMRouter
 *  | trigger by timer |-------------|                | 
 *  +------------------+             +----------------+ 
 *  | pcmlink_ll.c     |
 *  +------------------+
 * 
\*--------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/time.h>
#include <linux/timer.h>

#include <linux/avm_debug.h>
#include <linux/pcmlink_ul.h>
#include <linux/ioport.h>
#include <asm/mach_avm.h>
#if defined(CONFIG_ARCH_PUMA5)
#include <mach/hw_timer.h>
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#include "pcmlink_main.h"
#define PRINTK avm_DebugPrintf

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"

#include "pcmlink_ll.h"

#include "svnversion.h"

/*--- #define DBG_TRC(args)   PRINTK args ---*/
#define DBG_TRC(args...)
#define DBG_ERR   PRINTK

#if CONFIG_HZ == 250 
#define VOIPMSEC(msec)   ((HZ * (msec)) / 1000)
#elif CONFIG_HZ == 100/*--- #if CONFIG_HZ == 250  ---*/
#define VOIPMSEC(msec)   (1)
#else
#warning false timerclock for pcmlink
#define VOIPMSEC(msec)   (1)
#endif

#define VOIPREM(msec) ((VOIPMSEC(8) * 1000) - (HZ * (msec)))

static spinlock_t gLock;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _voiponly_state { voiponly_reset, 
                       voiponly_initialized, 
                       voiponly_exit, 
                       voiponly_deactivate,
                       voiponly_activate,
                       voiponly_suspend,
                       voiponly_ready= 0x100,
                       voiponly_sendversionmsg,
                       voiponly_activ
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ulchan_codecchan DummyConst_ulChanToCodecChan[32] = {
    {0xFF, 0, 0},	/*--- logic_chan_controlchan = 0, ---*/
    {0xFF, 0, 0},   /*--- logic_chan_Messages, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_D_Kanal_TE, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_D_Kanal_NT, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_AnalogPOTS, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_AnalogAB1, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_AnalogAB2 ---*/ 
	{0xFF, 0, 0},   /*--- logic_chan_AnalogAB3 ---*/ 
	{0xFF, 0, 0},   /*--- logic_chan_B1_Kanal_TE, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_B2_Kanal_TE, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_B1_Kanal_NT, ---*/
	{0xFF, 0, 0},   /*--- logic_chan_B2_Kanal_NT, ---*/
    {0xFF, 0, 0},   /*--- logic_chan_DECT_Kanal_1 ---*/
    {0xFF, 0, 0},   /*--- logic_chan_DECT_Kanal_2 ---*/
    {0xFF, 0, 0},   /*--- logic_chan_DECT_Kanal_3 ---*/
    {0xFF, 0, 0},  /*--- logic_chan_DECT_Kanal_4 ---*/
    {0xFF, 0, 0}, 
    {0xFF, 0, 0}, 
    {0xFF, 0, 0}, 
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0},
    {0xFF, 0, 0}
};
static struct _pcmlink_dsp_mips SharedMemory;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _voiponly_ctrl {
    enum _voiponly_state State;
    struct _pcmlink_dsp_mips *SharedMem;
    unsigned int  Counter;
    unsigned int  StopCount;
    unsigned char MsgToMipsData[sizeof(struct _chan_message_dsptomips)];
    unsigned int (*rxtxcomplete)(void);
    unsigned int tsum;
    struct timer_list VoipTimer;
};
static struct _voiponly_ctrl VOIPOnly_Ctrl;

/*--------------------------------------------------------------------------------*\
 * Abbildung direkt ueber Timerfunktion
\*--------------------------------------------------------------------------------*/
static void voiponly_irq(unsigned long handle) {
    struct _voiponly_ctrl *pvoiponly_ctrl = (struct _voiponly_ctrl *)handle;

    while(pvoiponly_ctrl->tsum / 1000 >= VOIPMSEC(8)) {
        pvoiponly_ctrl->tsum -= VOIPMSEC(8) * 1000;
        if(pvoiponly_ctrl->rxtxcomplete) {
            pvoiponly_ctrl->rxtxcomplete();
        }
    }
    if(pvoiponly_ctrl->rxtxcomplete) {
        pvoiponly_ctrl->rxtxcomplete();
    }
    if(pvoiponly_ctrl->State >= voiponly_ready) {
        pvoiponly_ctrl->VoipTimer.function = voiponly_irq;
        pvoiponly_ctrl->VoipTimer.data     = handle;
        pvoiponly_ctrl->VoipTimer.expires  = jiffies + VOIPMSEC(8);   /*--- alle 8 msec ---*/
        pvoiponly_ctrl->tsum += VOIPREM(8);
        add_timer(&pvoiponly_ctrl->VoipTimer);
    } else {
        DBG_TRC("%s: no addtimer: state=%x\n", __func__, pvoiponly_ctrl->State);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void lvoiponlylink_timerirqstart(struct _voiponly_ctrl *pvoiponly_ctrl) {
    pvoiponly_ctrl->VoipTimer.function = voiponly_irq;
    pvoiponly_ctrl->VoipTimer.data     = (unsigned long) pvoiponly_ctrl;
    pvoiponly_ctrl->VoipTimer.expires  = jiffies + VOIPMSEC(8);   /*--- alle 8 msec ---*/
    DBG_TRC(("[%s]\n", __func__));
    init_timer(&pvoiponly_ctrl->VoipTimer);
    add_timer(&pvoiponly_ctrl->VoipTimer);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void lvoiponlylink_timerirqreset(struct _voiponly_ctrl *pvoiponly_ctrl) {
    DBG_TRC(("[%s]\n", __func__));
    del_timer_sync(&pvoiponly_ctrl->VoipTimer);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VOIPOnlyLink_Init(void){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;

    DBG_TRC(("VOIPOnlyLink_Init(State=%u)\n", pvoiponly_ctrl->State));
    LOCK_INIT();
    /*--- Pointer, die der MIPS braucht ---*/
    pvoiponly_ctrl->SharedMem                    = &SharedMemory;   
    pvoiponly_ctrl->SharedMem->UlChanToCodecChan = DummyConst_ulChanToCodecChan;
    pvoiponly_ctrl->SharedMem->RxData            = NULL;
    pvoiponly_ctrl->SharedMem->TxData            = NULL;
    pvoiponly_ctrl->SharedMem->MsgToMipsData     = pvoiponly_ctrl->MsgToMipsData;

    pvoiponly_ctrl->State = voiponly_initialized;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VOIPOnlyLink_Activate(unsigned int (*rxtxcomplete)(void)){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;

    DBG_TRC(("VOIPOnlyLink_Activate(State=%u)\n", pvoiponly_ctrl->State));
    if(pvoiponly_ctrl->State != voiponly_initialized) {
        DBG_ERR(("VOIPOnlyLink_Activate: false state\n"));
        return;
    }
    pvoiponly_ctrl->rxtxcomplete = rxtxcomplete;
    pvoiponly_ctrl->State        = voiponly_activate;
}
/*-------------------------------------------------------------------------------------*\
 * Messages vom pcmlink handeln
 * Context: 0 Timer-Context
\*-------------------------------------------------------------------------------------*/
static void lvoiponly_SharedMemoryStatusMessage(struct _voiponly_ctrl *pvoiponly_ctrl, unsigned int Context) {
    struct _chan_message_dsptomips *MsgToMips = (struct _chan_message_dsptomips *)pvoiponly_ctrl->MsgToMipsData;

    switch(pvoiponly_ctrl->SharedMem->MsgReq) {
        case ulctrl_msg_lifetime_req:
            /*--- DBG_TRC(("<life>")); ---*/
            pvoiponly_ctrl->SharedMem->MsgReq  = ulctrl_msg_debug;
            pvoiponly_ctrl->SharedMem->MsgResp = ulctrl_msg_lifetime_resp;
            break;
        case ulctrl_msg_activate_req:
            DBG_TRC(("--->CtrlChan:act\n"));
            pvoiponly_ctrl->State = voiponly_sendversionmsg;
            break;
        case ulctrl_msg_deactivate_req:
            pvoiponly_ctrl->State = voiponly_ready;
            DBG_TRC(("<---CtrlChan:deact\n"));
            pvoiponly_ctrl->SharedMem->MsgReq  = ulctrl_msg_debug;
            pvoiponly_ctrl->SharedMem->MsgResp = ulctrl_msg_deactivate_resp;
            break;
    }
    if(pvoiponly_ctrl->State != voiponly_activ) {
        return;
    }
    if(Context == 0) {
        /*--- der Timercontext darf nur Ctrls behandeln ---*/
        return;
    }
    MsgToMips->TriggerCount = ++pvoiponly_ctrl->Counter;
    MsgToMips->DSP_XDU      = 0, \
    MsgToMips->DSP_OVR      = 0, \
    MsgToMips->MIPS_OVR     = 0, \
    MsgToMips->ulRxMask     = 0;
    pvoiponly_ctrl->SharedMem->MsgToMipsDataLen = sizeof(struct _chan_message_dsptomips);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VOIPOnlyLink_Poll(unsigned context){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;
    struct _fpga_register *pvoip_reg      = &pvoiponly_ctrl->SharedMem->PCMRegister;
    unsigned short addr_idx;
    LOCK();

    switch(pvoiponly_ctrl->State) {
        case voiponly_initialized:
        case voiponly_reset:
           break;
        case voiponly_activate:
           pvoiponly_ctrl->State = voiponly_ready;
           lvoiponlylink_timerirqstart(pvoiponly_ctrl);
           break;
        case voiponly_exit:
            pvoiponly_ctrl->State = voiponly_reset;
            lvoiponlylink_timerirqreset(pvoiponly_ctrl);
            break;
        case voiponly_deactivate:
            pvoiponly_ctrl->State = voiponly_initialized;
            lvoiponlylink_timerirqreset(pvoiponly_ctrl);
            pvoiponly_ctrl->rxtxcomplete = NULL;
            break;
        case voiponly_activ:
        case voiponly_ready:
        case voiponly_suspend:
            lvoiponly_SharedMemoryStatusMessage(pvoiponly_ctrl, context);
            /*--- Dummy-Read um Registerqueue zu leeren ---*/
            while(fpgareg_queue_contents(pvoip_reg)) {
                fpgareg_queue_read(pvoip_reg, &addr_idx);
            }
            if(pvoiponly_ctrl->StopCount) {   /*--- verzoegert stoppen, damit der PCMRouter aufraeumen kann ---*/
                pvoiponly_ctrl->StopCount--;
                if(pvoiponly_ctrl->StopCount == 0) {
                    pvoiponly_ctrl->State = voiponly_suspend;
                    lvoiponlylink_timerirqreset(pvoiponly_ctrl);
                }
            }
            break;
        case voiponly_sendversionmsg: {
            struct _chan_configmsg_dsptomips *ConfigToMips = (struct _chan_configmsg_dsptomips *)pvoiponly_ctrl->MsgToMipsData;
            const char *p = AVM_Ubik2_Version;

            /*--- Fw-Version liefern ---*/ 
            ConfigToMips->Flag          = (unsigned int)(-1);   /*--- Kennung, dass Config gesendet wird ---*/
            ConfigToMips->SupportFlag   = 0;
            ConfigToMips->svnVersion    = (p[0]  << 24) | (p[1] << 16) | (p[2] << 8) | (p[3] << 0),       
            ConfigToMips->Reserved1     = 0;
            ConfigToMips->Reserved2     = 0;

            pvoiponly_ctrl->SharedMem->MsgReq           = ulctrl_msg_debug;
            pvoiponly_ctrl->SharedMem->MsgResp          = ulctrl_msg_activate_resp;
            pvoiponly_ctrl->SharedMem->MsgToMipsDataLen = sizeof(struct _chan_configmsg_dsptomips);
            pvoiponly_ctrl->State = voiponly_activ;
            UNLOCK();
            pcmlink_ul_activity(0, -1); /*--- hack: - "timer aus": pcmlink_ul-Interface muss dies wegen panic-control registrieren ---*/
            return;
        }
    }
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VOIPOnlyLink_Deactivate(void){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;

    DBG_TRC(("VOIPOnlyLink_Deactivate(State=%u)\n", pvoiponly_ctrl->State));
    if(pvoiponly_ctrl->State < voiponly_activate) {
        DBG_ERR(("VOIPOnlyLink_Deactivate: false state\n"));
        return;
    }
    pvoiponly_ctrl->State = voiponly_deactivate;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VOIPOnlyLink_Exit(void){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;

    DBG_TRC(("VOIPOnlyLink_Exit(State=%u)\n", pvoiponly_ctrl->State));
    if(pvoiponly_ctrl->State == voiponly_reset) {
        DBG_ERR(("VOIPOnlyLink_Exit: never opened\n"));
        return;
    }
    pvoiponly_ctrl->State = voiponly_exit;
}

/*--------------------------------------------------------------------------------*\
 * ret: 2 timer aus
\*--------------------------------------------------------------------------------*/
int VOIPOnlyLink_SuspendResume(unsigned int resume){
    struct _voiponly_ctrl *pvoiponly_ctrl = &VOIPOnly_Ctrl;
    int ret = 0;
    LOCK();
    /*--- printk("VOIPOnlyLink_Activity(%d) State = %x\n", on, pvoiponly_ctrl->State); ---*/
    if((pvoiponly_ctrl->State == voiponly_activ) || (pvoiponly_ctrl->State == voiponly_suspend)) {
        if(resume) {
            pvoiponly_ctrl->State = voiponly_activ;
            lvoiponlylink_timerirqstart(pvoiponly_ctrl);
        } else {
            pvoiponly_ctrl->StopCount = 10;   /*--- verzoegert stoppen ---*/
            ret = 2;
        }
    }
    UNLOCK();
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *VOIPOnlyLink_SharedMemory(void){
    return &SharedMemory;
}
