/*--------------------------------------------------------------------------------*\
 * Vom Aufbau des PCM-Buses unabhengiger Part fuer Kommunikation mit MIPS (ohne VOICE-DSP)
 * OS-unabhaengig !
 *
 *  ExportFkt.: 
 *  void FPGALink_Init(void);
 *  void FPGALink_Activate();
 *  void FPGALink_Deactivate(void);
 *  void FPGALink_Exit(void);   (Achtung! Nachfolgend FPGALink_Poll() aufrufen, wenn Treiber verlassen wird)
 *  void FPGALink_Poll(unsigned context);
 *
 *  Interruptfkt. /AllocFkt.  wird im pcm_link_ll.c bereitgestellt / tasklet triggert fpga_link.c
 *  Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *  ruft regelmaessig FPGALink_Poll() auf.    
 *
 *       +------------+       +--------------+             +----------------+ 
 *  TDM  |tdm_link.c  |       | fpga_link.c  |-------------|                | 
 *       |   ODER     |  <->  |             | shared memory | pcmlink_ul.c  |  <-> PCMRouter
 *  McSP |mcsp_link.c |       | isdnanalog.c |-------------|                |  <-> Register write/read 
 *       +------------+       +--------------+             +----------------+ 
 *                            | pcmlink_ll.c |
 *                            +--------------+                                                      
\*--------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/delay.h>
#include <linux/mm.h> 
#include <linux/version.h>
#include <linux/avm_debug.h>
#include <linux/pcmlink_ul.h>
#include "pcmlink_main.h"
#include "pcmlink_ll.h"

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"
#include "fpga_link.h"
#include "fpga_memshared.h"

#include "svnversion.h"

#if defined(PCMBUS_ON_HOSTCPU)

/*--- #define DBG_TRC(args...)   avm_DebugPrintf(args) ---*/
#define DBG_TRC(args...)
#define DBG_ERR(args...)   avm_DebugPrintf(args)
/*--- #define DBG_ERR(args...) ---*/

/*--- falls im MIPS: Export fuer pcmlink_ll.c ---*/

enum _fpga_state { fpga_reset, 
                   fpga_initialized, 
                   fpga_exit, 
                   fpga_deactivate,
                   fpga_stop_dma,
                   fpga_init_dma,
                   fpga_start_dma,
                   fpga_reinit_dma,
                   fpga_checkslot = 0x100, /*--- versuche "Sync" durch Slotloopback ---*/
                   fpga_activ_sendversionmsg,
                   fpga_activ   = 0x200,      /*--- auf Ctrl-Chan etwas empfangen ---*/
                   fpga_suspend = 0x201
};
/*--------------------------------------------------------------------------------*\
    Verwaltungdaten fuer fgpa_link.c
\*--------------------------------------------------------------------------------*/
struct  _fpga_ctrl {
    unsigned int SlotSync;                      /*--- fuer Synchronisierung notwendig ---*/
    unsigned int MIPS_OVR;                    
    unsigned int DMAInitialized;                    
    unsigned int (*rxtxcomplete)(void);
    enum _fpga_state State;
    struct _mcsptdm_definitions *pmcspdma;
    struct _pcmlink_dsp_mips *pFPGAMemShared;
    unsigned int SuspendCountdown;                       /*--- Suspendcountdown ---*/
    unsigned int abmode;                                 /*--- abmode: 0x0: patche slic weg ---*/
    volatile int locked;
} FPGA_Ctrl;

static spinlock_t gLock;
/*-------------------------------------------------------------------------------------*\
 * Messages vom pcmlink handeln
 * Context: 0 Timer-Context
\*-------------------------------------------------------------------------------------*/
static void lfpgalink_SharedMemoryStatusMessage(struct _fpga_ctrl *pfpga_ctrl, int context) {
    struct _chan_message_dsptomips *MsgToMips = (struct _chan_message_dsptomips *)pfpga_ctrl->pFPGAMemShared->MsgToMipsData;

    switch(pfpga_ctrl->pFPGAMemShared->MsgReq) {
        case ulctrl_msg_lifetime_req:
            /*--- DBG_TRC("<life>"); ---*/
            pfpga_ctrl->pFPGAMemShared->MsgReq  = ulctrl_msg_debug;
            pfpga_ctrl->pFPGAMemShared->MsgResp = ulctrl_msg_lifetime_resp;
            break;
        case ulctrl_msg_activate_req:
            DBG_TRC("--->CtrlChan:act\n");
            pfpga_ctrl->State = fpga_init_dma;
            pfpga_ctrl->pFPGAMemShared->MsgReq  = ulctrl_msg_debug;
            break;
        case ulctrl_msg_deactivate_req:
            pfpga_ctrl->State = fpga_stop_dma;
            DBG_TRC("<---CtrlChan:deact\n");
            pfpga_ctrl->pFPGAMemShared->MsgReq  = ulctrl_msg_debug;
            pfpga_ctrl->pFPGAMemShared->MsgResp = ulctrl_msg_deactivate_resp;
            break;
    }
    if(pfpga_ctrl->State != fpga_activ) {
        return;
    }
    if(context == 0) {
        return;
    }
    if(fpgadata_handler()) {
        return;
    }
    if(pfpga_ctrl->pFPGAMemShared->MsgToMipsDataLen) {
        /*--- DBG_ERR("VOIP2VOIP-Message overrun\n"); ---*/
        pfpga_ctrl->MIPS_OVR++;
        /*--- FPGAMCSP_StatusMsg(pfpga_ctrl, status_rx_avail); ---*/
        return;
    }
    MsgToMips->TriggerCount = mcsptdm_linkrxirqcount();
    MsgToMips->DSP_XDU      = pfpga_ctrl->pFPGAMemShared->DSP_XDU,   \
    MsgToMips->DSP_OVR      = pfpga_ctrl->pFPGAMemShared->DSP_OVR,   \
    MsgToMips->MIPS_OVR     = pfpga_ctrl->MIPS_OVR,  \
    MsgToMips->ulRxMask     = pfpga_ctrl->pFPGAMemShared->RxOpenMask;
    pfpga_ctrl->pFPGAMemShared->DSP_XDU = 0, pfpga_ctrl->pFPGAMemShared->DSP_OVR = 0, pfpga_ctrl->MIPS_OVR = 0;
    pfpga_ctrl->pFPGAMemShared->MsgToMipsDataLen = sizeof(struct _chan_message_dsptomips);
}
/*-------------------------------------------------------------------------------------*\
 * darf aus mehreren Kontexten getriggert werden
 * context == 0: Aufruf aus Timerkontext (nicht vom Irq getriggert!)
 * context == 1: aus tasklet/irq
\*-------------------------------------------------------------------------------------*/
void FPGALink_Poll(unsigned context) {
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;
    int pollret;
    LOCK();
    if(pfpga_ctrl->State < fpga_initialized) {
        UNLOCK();
        return;
    }
    if(pfpga_ctrl->locked) {
        UNLOCK();
        return;
    }
    if(pfpga_ctrl->State != fpga_activ) {
        pfpga_ctrl->locked = 1;
    }
    UNLOCK();
    switch(pfpga_ctrl->State) {
        case fpga_exit:
            pfpga_ctrl->State = fpga_reset;
            mcsptdm_linkexit();
            fpgadata_exit();
            break;
        case fpga_stop_dma:
            mcsptdm_linkdeactivate();
            pfpga_ctrl->rxtxcomplete = NULL;
            pfpga_ctrl->State        = fpga_deactivate;
            break;
        case fpga_init_dma:
            mcsptdm_linkinit(pfpga_ctrl->pmcspdma);
            /*--- kein break ---*/
        case fpga_start_dma:
            if(context == 0) {
                pfpga_ctrl->State = fpga_checkslot;
                fpgadata_restart(mcsptdm_linkdmadescriptorcount());
                mcsptdm_linkactivate(pfpga_ctrl->rxtxcomplete);
            }
            break;
        case fpga_reinit_dma:
            DBG_TRC("FPGALink_Poll: reinit dma\n");
            if(context == 0) {
                fpgadata_restart(mcsptdm_linkdmadescriptorcount());
                pfpga_ctrl->State = fpga_checkslot;
                mcsptdm_linkdeactivate();
                mcsptdm_linkactivate(pfpga_ctrl->rxtxcomplete);
            }
            break;
        case fpga_activ:
            lfpgalink_SharedMemoryStatusMessage(pfpga_ctrl, context); 
            if(context == 0) {
                if((pollret = mcsptdm_linkpoll())) {
                    FPGALink_StatusPCMBus("FATAL ERROR (state activ)", 0);
                    pfpga_ctrl->State = fpga_checkslot;
                    if(pollret == 1) {
                        mcsptdm_linkdeactivate();
                        pfpga_ctrl->State = fpga_reinit_dma;
                    } else {
                        mcsptdm_linkrxirqcountreset();
                        pfpga_ctrl->State = fpga_checkslot;
                    }
                }
            }
            /*--- kein break; ---*/
        case fpga_suspend:
            if(pfpga_ctrl->SuspendCountdown) {
                pfpga_ctrl->SuspendCountdown--;
                if(pfpga_ctrl->SuspendCountdown == 0) {
                    DBG_TRC("FPGALink_SuspendResume: suspend now\n");
                    mcsptdm_linksupendresume(0);
                }
            }
            break;
        case fpga_checkslot:
            if((context == 0) && (mcsptdm_linkpoll() == 1)) {
                FPGALink_StatusPCMBus("FATAL ERROR (state checkslot)", 0);
                mcsptdm_linkdeactivate();
                pfpga_ctrl->State = fpga_reinit_dma;
                break;
            }
            if(fpgadata_synced() == 0) {
                break;
            }
            /*--- kein break; ---*/
        case fpga_activ_sendversionmsg:{
            /*--- Aktiviere DMA ---*/
            struct _chan_configmsg_dsptomips *ConfigToMips = (struct _chan_configmsg_dsptomips *)pfpga_ctrl->pFPGAMemShared->MsgToMipsData;
            const char *p = AVM_Ubik2_Version;

            /*--- Fw-Version liefern ---*/ 
            DBG_TRC("Send Version\n");
            ConfigToMips->Flag          = (unsigned int)(-1);   /*--- Kennung, dass Config gesendet wird ---*/
            ConfigToMips->SupportFlag   = pfpga_ctrl->pFPGAMemShared->SupportFlag;
            ConfigToMips->svnVersion    = (p[0]  << 24) | (p[1] << 16) | (p[2] << 8) | (p[3] << 0);
            ConfigToMips->Reserved1     = 0;
            ConfigToMips->Reserved2     = 0;

            pfpga_ctrl->pFPGAMemShared->MsgReq           = ulctrl_msg_debug;
            pfpga_ctrl->pFPGAMemShared->MsgResp          = ulctrl_msg_activate_resp;
            pfpga_ctrl->pFPGAMemShared->MsgToMipsDataLen = sizeof(struct _chan_configmsg_dsptomips);
            pfpga_ctrl->State = fpga_activ;
            break;
        }
        case fpga_initialized:
        case fpga_reset:
        case fpga_deactivate:
            break;
    }
    pfpga_ctrl->locked = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int FPGALink_PreInit(unsigned int flag) {
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;
    pfpga_ctrl->abmode = flag;
#if defined(CONFIG_LANTIQ)  || defined(CONFIG_MACH_ATHEROS)
    mcsptdm_linkpreinit();
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void FPGALink_Init(void) {
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;
    DBG_TRC("PCMLINK-Version: %s\n", Version);
    DBG_TRC("FPGALink_Init(State=%x)\n", pfpga_ctrl->State);

    /*--- die reine MIPS-Loesung ---*/
    LOCK_INIT();
    fpgadata_init(&pfpga_ctrl->pFPGAMemShared, &pfpga_ctrl->pmcspdma, pfpga_ctrl->abmode);
    pfpga_ctrl->State = fpga_initialized;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void FPGALink_Activate(unsigned int (*rxtxcomplete)(void)){
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;

    if(pfpga_ctrl->State != fpga_initialized) {
        DBG_ERR("FPGALink_Activate: false state\n");
        return;
    }
    pfpga_ctrl->rxtxcomplete = rxtxcomplete;
    pfpga_ctrl->State        = fpga_init_dma;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void FPGALink_Deactivate(void) {
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;

    if(pfpga_ctrl->State <= fpga_deactivate) {
        DBG_ERR("FPGALink_Deactivate: false state\n");
        return;
    }
    pfpga_ctrl->State = fpga_stop_dma;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void FPGALink_Exit(void) {
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;

    DBG_TRC("FPGALink_Exit(State=%x)\n", pfpga_ctrl->State);
    if(pfpga_ctrl->State == fpga_reset) {
        DBG_ERR("FPGALink_Exit never opened\n");
        return;
    }
    pfpga_ctrl->State = fpga_exit;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void FPGALink_PostExit(void) {
#if defined(CONFIG_LANTIQ)  || defined(CONFIG_MACH_ATHEROS)
    mcsptdm_linkpostexit();
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int  FPGALink_SuspendResume(unsigned int resume){
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;
    LOCK();
    if(pfpga_ctrl->State < fpga_activ) {
        /*--- DBG_ERR("FPGALink_SuspendResume: false state - resume %u\n", pfpga_ctrl->State); ---*/
        mcsptdm_linksupendresume(1);
        UNLOCK();
        return 0;
    }
    if(resume) {
        if(pfpga_ctrl->State == fpga_suspend) {
            DBG_TRC("FPGALink_SuspendResume: resume\n");
            mcsptdm_linksupendresume(1);
            pfpga_ctrl->State = fpga_activ;
        }
        UNLOCK();
        return 0;
    }
    DBG_TRC("FPGALink_SuspendResume: suspend countdown\n");
    pfpga_ctrl->SuspendCountdown = 10; /*--- um 80 msec verzoegern ---*/
    pfpga_ctrl->State            = fpga_suspend;
    UNLOCK();
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void FPGALink_StatusPCMBus(char *prefix, unsigned int checktdm){
    mcsptdm_debug(prefix);
    fpgadata_status(prefix);
    if(checktdm) {
        mcsptdm_checkhw();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void FPGALink_SetBehaviour(unsigned int value __attribute__((unused))) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *FPGALink_SharedMemory(void){
    struct _fpga_ctrl *pfpga_ctrl = &FPGA_Ctrl;
    return pfpga_ctrl->pFPGAMemShared;
}
#endif/*--- #if defined(PCMBUS_ON_HOSTCPU) ---*/
