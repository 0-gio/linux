/*--------------------------------------------------------------------------------*\
 * Nur Ikanos!
 * Bitfileunabhängiger Part fuer Kommunikation mit MIPS unter Verwendung der ADSP's
 * OS-unabhaengig !
 *
 *  ExportFkt.: 
 *  ADSPLink_...
 *
 *  Wenn Part im MIPS:  Interruptfkt. /AllocFkt.  wird im pcm_link_ll.c bereitgestellt / tasklet triggert adsp_link.c
 *                      Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *                      ruft regelmaessig ADSPLink_Poll() auf.    
 *
 *       +------------+       +--------------+             +----------------+ 
 *  TDM  |  ADSP      |       | adsp_link.c  |-------------|                | 
 *       |   (DSP0)   |  <->  |              | shared memory | pcmlink_ul.c |  <-> PCMRouter
 *       |            |       | adsp_load.c  |-------------|                |  <-> Register write/read 
 *       +------------+       +--------------+             +----------------+ 
 *                            | pcmlink_ll.c |
 *                            +--------------+                                                      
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
#include <linux/avm_debug.h>
#include <asm/mach_avm.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ikan_mips/vx180.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/
#include <vx180.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/

#include "mcsptdm_os.h"
#include "pcmlink_main.h"

#include <linux/pcmlink_ul.h>
#include <linux/ar7wdt.h>

#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_os.h"
#include "adsp_link.h"

#include "svnversion.h"

/*--- #define DEBUG_ADSPLINK ---*/

#if defined(DEBUG_ADSPLINK)
#define DBG_TRC(args...)    printk(args)     
#else/*--- #define DBG_TRC ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #define DBG_TRC ---*/


#define TDM_SYNC_ADDR       0x48  
#define TDM_SYNC_WORD       0x540
#define TDM_SYNC_WORD_RESET 0x670
#define TDM_SYNC_MASK       0xFFFF
#define DSP_IDX     0
#define ADSP_OFFSET(ctrl, type) (((unsigned int)&(ctrl)->adspSharedMem.type - (unsigned int)&(ctrl)->adspSharedMem) / sizeof(short))
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _adsp_state { adsp_reset, 
                   adsp_initialized, 
                   adsp_exit, 
                   adsp_activate,
                   adsp_deactivate,
                   adsp_reactivate,
                   adsp_sync  = 0x100,
                   adsp_sync_setloop1,
                   adsp_sync_setloop2,
                   adsp_ready,
                   adsp_deact_logicchan,
                   adsp_activ_sendversionmsg,
                   adsp_activ   = 0x200,      /*--- auf Ctrl-Chan etwas empfangen ---*/
                   adsp_suspend = 0x201,
                   adsp_resume  = 0x202
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _adsp_ctrl {
    enum _adsp_state State;
    unsigned int SuspendMode;                            /*--- Suspend erlauben ---*/
    unsigned int SuspendCountdown;                       /*--- Suspendcountdown ---*/
    unsigned int SyncCount;
    unsigned int SyncFailed;
    unsigned int regfailed;
    unsigned int ReactivState;
    unsigned int MaxCodecChannel;
    unsigned int MaxBChannel;
    unsigned int adspPingPongOffset;
    unsigned int adspDkanalOffset;
    struct _adsp_sharedmem adspSharedMem;
    struct _ulchan_codecchan ConstChanTab[MAX_LOGICAL_CHAN];
    unsigned short CodecChanToTabIndex[MAX_LOGICAL_CHAN];
    unsigned int LastTxOpenMask;
    unsigned int LastRxOpenMask;
    unsigned char MsgToMipsData[sizeof(struct _chan_message_dsptomips)];
    struct _pcmlink_dsp_mips *SharedMem;
    unsigned int MIPS_OVR;
    unsigned int DSP_XDU;
    unsigned int DSP_OVR;
    unsigned int  TxNoCompleteChan;
    unsigned char *TmpTxDData;
    unsigned char *TmpRxDData;
};

static struct  _adsp_ctrl ADSP_Ctrl;
static spinlock_t gLock;

/*--- Export fuer pcmlink_ll.c ---*/
struct _pcmlink_dsp_mips SharedMemory;

static void ladsplink_ioadspbuffer(struct _adsp_ctrl *padsp_ctrl);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
inline void ladsp_settxopen(struct _adsp_ctrl *padsp_ctrl, unsigned short TxOpen) {
    LOCK();
    DBG_TRC("ladsp_settxopen TxOpen %x p=%x\n", TxOpen, ADSP_OFFSET(padsp_ctrl, txopen));
    adsp_writedataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl, txopen), TxOpen);
    UNLOCK();
}
/*-------------------------------------------------------------------------------------*\
 * Messages vom pcmlink handeln
 * Context: 0 Timer
\*-------------------------------------------------------------------------------------*/
static void ladsplink_SharedMemoryStatusMessage(struct _adsp_ctrl *padsp_ctrl, unsigned int Context) {
    struct _chan_message_dsptomips *MsgToMips = (struct _chan_message_dsptomips *)padsp_ctrl->SharedMem->MsgToMipsData;
    unsigned int CodecChanMask;

    switch(padsp_ctrl->SharedMem->MsgReq) {
        case ulctrl_msg_lifetime_req:
            /*--- DBG_TRC("<life>"); ---*/
            padsp_ctrl->SharedMem->MsgReq  = ulctrl_msg_debug;
            padsp_ctrl->SharedMem->MsgResp = ulctrl_msg_lifetime_resp;
            break;
        case ulctrl_msg_activate_req:
            DBG_TRC("--->CtrlChan:act\n");
            padsp_ctrl->State           = adsp_activ_sendversionmsg;
            break;
        case ulctrl_msg_deactivate_req:
            padsp_ctrl->State = adsp_deact_logicchan;
            DBG_TRC("<---CtrlChan:deact\n");
            padsp_ctrl->SharedMem->MsgReq  = ulctrl_msg_debug;
            padsp_ctrl->SharedMem->MsgResp = ulctrl_msg_deactivate_resp;
            padsp_ctrl->LastRxOpenMask = 0, \
            padsp_ctrl->LastTxOpenMask = 0;
            ladsp_settxopen(padsp_ctrl, padsp_ctrl->LastTxOpenMask);
            break;
    }
    if(padsp_ctrl->State != adsp_activ) {
        return;
    }
    if(Context == 0) {
        /*--- der Timercontext darf nur Ctrls behandeln ---*/
        return;
    }
    CodecChanMask = padsp_ctrl->SharedMem->TxOpenMask;
    if(padsp_ctrl->LastTxOpenMask != CodecChanMask) {
        /*--- Änderung im TxOpen-Status ---*/ 
        DBG_TRC("TxOpen: %x -> %x\n", padsp_ctrl->LastTxOpenMask, CodecChanMask);
        padsp_ctrl->LastTxOpenMask = CodecChanMask;
        ladsp_settxopen(padsp_ctrl, padsp_ctrl->LastTxOpenMask);
    }
    CodecChanMask = padsp_ctrl->SharedMem->RxOpenMask;
    if(padsp_ctrl->LastRxOpenMask != CodecChanMask) {
        /*--- Änderung im RxOpen-Status ---*/ 
        DBG_TRC("RxOpen: %x -> %x\n", padsp_ctrl->LastRxOpenMask, CodecChanMask);
        padsp_ctrl->LastRxOpenMask = CodecChanMask;
    }
    if(padsp_ctrl->SharedMem->MsgToMipsDataLen) {
        DEB_ERR("VOIP2VOIP-Message overrun\n");
        padsp_ctrl->MIPS_OVR++;
        return;
    }
    ladsplink_ioadspbuffer(padsp_ctrl);

    MsgToMips->TriggerCount = adsp_readdataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl,lifecounter));
    MsgToMips->DSP_XDU      = padsp_ctrl->DSP_XDU,   \
    MsgToMips->DSP_OVR      = padsp_ctrl->DSP_OVR,   \
    MsgToMips->MIPS_OVR     = padsp_ctrl->MIPS_OVR,  \
    MsgToMips->ulRxMask     = padsp_ctrl->SharedMem->RxOpenMask;
    padsp_ctrl->DSP_XDU = 0, padsp_ctrl->DSP_OVR = 0, padsp_ctrl->MIPS_OVR = 0;
    padsp_ctrl->SharedMem->MsgToMipsDataLen = sizeof(struct _chan_message_dsptomips);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int ADSPLink_ReadReg(unsigned int addr) {
    struct _adsp_ctrl *padsp_ctrl = &ADSP_Ctrl;
    unsigned short val_low, val_high, failed;
    LOCK();
    if((padsp_ctrl->State < adsp_sync)) {
        /*--- DEB_ERR("%s error: false state %x addr=%x\n", __func__, padsp_ctrl->State, addr); ---*/
        UNLOCK();
        return 0;
    }
    val_high = adsp_readdataword(DSP_IDX, padsp_ctrl->adspSharedMem.prxreg + addr / 2 );
    val_low  = adsp_readdataword(DSP_IDX, padsp_ctrl->adspSharedMem.prxreg + addr / 2 + 1);

    failed= adsp_readdataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl, addressfail_counter));
    if(failed) {
        adsp_writedataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl, addressfail_counter), 0);
        UNLOCK();
        if((padsp_ctrl->State >= adsp_activ) && (padsp_ctrl->regfailed++ > 10)) {
            DEB_ERR("[pcmlink] corrupt pcmbus: adress-fail-counter %d/%d\n", failed, padsp_ctrl->regfailed);
            padsp_ctrl->regfailed    = 0;   
            padsp_ctrl->SyncCount    = 10;
            padsp_ctrl->SyncFailed   = 0;
            padsp_ctrl->ReactivState = 1;
            padsp_ctrl->State        = adsp_reactivate;
        }
    } else {
        UNLOCK();
    }
    /*--- DEB_ERR("ADSPLink_ReadReg addr=%x val=%x\n", addr, val_low | (((unsigned int)val_high) << 16)); ---*/
    return (unsigned int)val_low | (((unsigned int)(val_high)) << 16);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ADSPLink_WriteReg(unsigned short addr, unsigned int value) {
    struct _adsp_ctrl *padsp_ctrl = &ADSP_Ctrl;
    struct _adspqueue adspqueue;
    unsigned short data[3], idx;
    LOCK();
    if(padsp_ctrl->State < adsp_sync) {
        /*--- DEB_ERR("ADSPLink_WriteReg error: false state %x addr=%x val=%x\n", padsp_ctrl->State, addr, value); ---*/
        UNLOCK();
        return;
    }
    adsp_readdatamemory(DSP_IDX, (unsigned short *)&adspqueue, padsp_ctrl->adspSharedMem.ptxregqueue, sizeof(adspqueue)/ sizeof(short));
    idx =  adspqueue.wr_idx;
    adspqueue.wr_idx++;
    if(adspqueue.wr_idx >= adspqueue.size) {
        adspqueue.wr_idx = 0;
    }
    if(adspqueue.wr_idx == adspqueue.rd_idx) {
        UNLOCK();
        DEB_ERR("ADSPLink_WriteReg queue overflow w=%d r=%d s=%d addr=%x val=%x\n", adspqueue.wr_idx, adspqueue. rd_idx, adspqueue.size, addr, value);
        return;
    }
    data[0] = addr;
    data[1] = (unsigned short)((value) >> 16);
    data[2] = (unsigned short)(value);

    DBG_TRC("ADSPLink_WriteReg queue w=%d r=%d s=%d p=%x addr=%x val=%x %x\n", adspqueue.wr_idx, adspqueue. rd_idx, adspqueue.size, padsp_ctrl->adspSharedMem.ptxregqueue, data[0], data[1], data[2]);
    adsp_writedatamemory(DSP_IDX, 
                            padsp_ctrl->adspSharedMem.ptxregqueue + (sizeof(adspqueue) / sizeof(short)) + (idx * 3),
                            data, 
                            3);
    adsp_writedataword(DSP_IDX, padsp_ctrl->adspSharedMem.ptxregqueue, adspqueue.wr_idx);
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
 * Dkanaele kommen als ein BKanal interleaved (Aufwand des Deinterleaven auf DSP recht hoch)
\*--------------------------------------------------------------------------------*/
static void ladsplink_ioadspbuffer(struct _adsp_ctrl *padsp_ctrl) {
    unsigned int CodecChanMask = padsp_ctrl->SharedMem->TxReadyChan & padsp_ctrl->TxNoCompleteChan; /*--- folgende Fifo-Buffer noch zu füllen ---*/
    unsigned int CodecChan     = 0;
    unsigned int act_readidx, adsp_txidx, adsp_rxidx, d_readed = 0, d_towrite = 0;
    /*--- static int bla, start; ---*/
    LOCK();
    act_readidx   = adsp_readdataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl, fifoready_idx)) ? 1 : 0;

#if 0
    DEB_ERR("%s ---- act_readidx=%d\n", __FUNCTION__, act_readidx);
    if(bla != act_readidx) {
        DEB_ERR("ERROR: %d usec act_readidx = %d/%d %x maxcount =%d\n", 
                                (get_cycles() - start) / 250,
                                act_readidx,
                                adsp_readdataword(DSP_IDX, ADSP_OFFSET(padsp_ctrl, fifoready_idx)),
                                *VX180_IDMA_ERROR_STATUS_REGISTER(DSP_IDX),
                                *VX180_IACK_MAXIMUMCOUNT_REGISTER          
                                );
    }
    start = get_cycles();
    bla = !act_readidx;
#endif
    UNLOCK();
    adsp_txidx     = (act_readidx * padsp_ctrl->adspPingPongOffset) + padsp_ctrl->adspSharedMem.ptxfifo;
    adsp_rxidx     = (act_readidx * padsp_ctrl->adspPingPongOffset) + padsp_ctrl->adspSharedMem.prxfifo;

    /*----------------------------------------*\
     * Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx-Tx
    \*----------------------------------------*/
    while(CodecChanMask) {
        unsigned int TabIndex =  padsp_ctrl->CodecChanToTabIndex[CodecChan];
        if((CodecChanMask & 1) && (TabIndex != 0xFF)) {
            if(((TabIndex == logic_chan_D_Kanal_TE) || (TabIndex == logic_chan_D_Kanal_NT))) {
                unsigned int fifosize = padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_TE].fifo_size; 
                unsigned char *ptx =  (unsigned char *)padsp_ctrl->SharedMem->TxData + padsp_ctrl->ConstChanTab[TabIndex].fifo_index;
                unsigned char *tmp = padsp_ctrl->TmpTxDData;
                unsigned int i, offset = (TabIndex == logic_chan_D_Kanal_TE) ? 0 : 1;
                for(i = 0; i < fifosize; i++) {
                    tmp[(i*2)+offset] = ptx[i];
                }
                d_towrite |= 1 << TabIndex;
            } else {
                register unsigned short *ptx    = (unsigned short *)((unsigned char *)padsp_ctrl->SharedMem->TxData + padsp_ctrl->ConstChanTab[TabIndex].fifo_index);
                register unsigned int adspdest  = adsp_txidx + padsp_ctrl->ConstChanTab[TabIndex].fifo_index / sizeof(short);
                register unsigned int cnt       = padsp_ctrl->ConstChanTab[TabIndex].fifo_size / sizeof(short);
                LOCK();
#if 0
                if(TabIndex == logic_chan_DECT_Kanal_1) {
                    static short set = 1, i;
                    DEB_ERR("%s %d send(%d, %d all %x)\n", __FUNCTION__, TabIndex, act_readidx, adsp_txidx, set);
                    /*--- for(i = 0; i < 128; i++) { ---*/
                    /*---     ((unsigned char *)ptx)[i] = i + set; ---*/
                    /*--- } ---*/
                    set++;
                }
#endif
                adsp_writedatamemory(DSP_IDX, adspdest, ptx, cnt);
                UNLOCK();
            }
            padsp_ctrl->TxNoCompleteChan       &= ~(1 << CodecChan);
        }
        CodecChanMask >>= 1;
        CodecChan++;
    }
    if(padsp_ctrl->TxNoCompleteChan) {
        padsp_ctrl->DSP_XDU++;
        padsp_ctrl->DSP_XDU |= padsp_ctrl->TxNoCompleteChan << 16;
    }
    /*--- D-Kanaele senden: ---*/
    if(d_towrite) {
        unsigned int fifosize = padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_TE].fifo_size; /* beide Kanaele auf einmal schreiben ---*/
        LOCK();
        adsp_writedatamemory(DSP_IDX, adsp_txidx + padsp_ctrl->adspDkanalOffset, 
                                      (unsigned short *)(padsp_ctrl->TmpTxDData), fifosize);
        UNLOCK();
    }
    padsp_ctrl->TxNoCompleteChan   = ((1 << padsp_ctrl->MaxCodecChannel) -1) & padsp_ctrl->LastTxOpenMask;   /*--- alle Fifo-Buffer noch zu füllen ---*/

    /*----------------------------------------*\
     * Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx-Rx
    \*----------------------------------------*/
    CodecChanMask = padsp_ctrl->LastRxOpenMask;   /*--- folgende Fifo-Buffer noch zu füllen ---*/
    CodecChan     = 0;
    while(CodecChanMask) {
       unsigned int TabIndex =  padsp_ctrl->CodecChanToTabIndex[CodecChan];
       if((CodecChanMask & 1) && (TabIndex != 0xFF)) {
           LOCK();
           if(((TabIndex == logic_chan_D_Kanal_TE) || (TabIndex == logic_chan_D_Kanal_NT))) {
               unsigned int fifosize = padsp_ctrl->ConstChanTab[TabIndex].fifo_size / sizeof(short) * 2; /* beide Kanaele auf einmal auslesen ---*/
               /*--- Dkanal erst mal interleaved auslesen ---*/
               if(d_readed == 0) {
                   adsp_readdatamemory(DSP_IDX, (unsigned short *)padsp_ctrl->TmpRxDData,
                                  adsp_rxidx + padsp_ctrl->adspDkanalOffset,
                                  fifosize);
               }
               d_readed |= 1 << TabIndex;
#if 0
               {
                   static int bla, i;
                   for(i = 0; i < fifosize * 2; i++) {
                       if(padsp_ctrl->TmpRxDData[i] != 0xFF) {
                           bla = 650;
                           break;
                       }
                   }
                   if(bla++ == 650) {
DBG_TRC("rx %d: %d %32B\n", CodecChan, fifosize, (unsigned short *)((unsigned char *)padsp_ctrl->TmpRxDData));
                    bla = 0;
                   }
               }
#endif
           } else {
               register unsigned short *prx = (unsigned short *)((unsigned char *)padsp_ctrl->SharedMem->RxData + padsp_ctrl->ConstChanTab[TabIndex].fifo_index); 
               register unsigned int adspsrc  = adsp_rxidx + padsp_ctrl->ConstChanTab[TabIndex].fifo_index / sizeof(short);
               register unsigned int cnt      = padsp_ctrl->ConstChanTab[TabIndex].fifo_size / sizeof(short);
               adsp_readdatamemory(DSP_IDX, prx, adspsrc, cnt); 

               /*--- if(TabIndex == logic_chan_DECT_Kanal_1) { ---*/
               /*---     DEB_ERR("%s %d read %d, %d cnt=%d %*B\n", __FUNCTION__, TabIndex, act_readidx, adspsrc, cnt, cnt, prx); ---*/
               /*--- } ---*/
#if 0
               {
                   static int bla;
                   if(bla++ == 650) {
DBG_TRC("rx %d: %32B\n", CodecChan, (unsigned short *)((unsigned char *)padsp_ctrl->SharedMem->RxData + padsp_ctrl->ConstChanTab[TabIndex].fifo_index));
                    bla = 0;
                   }
               }
#endif
           }
           UNLOCK();
       }
       CodecChanMask = CodecChanMask >> 1;
       CodecChan++;
    }
    /*--- Nun D-Kanaele deinterleaven: ---*/
    if(d_readed & (1 << logic_chan_D_Kanal_TE)) {
        int i, fifosize = padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_TE].fifo_size; 
        unsigned char *prx =  (unsigned char *)padsp_ctrl->SharedMem->RxData + padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_TE].fifo_index;
        unsigned char *tmp = padsp_ctrl->TmpRxDData;
        for(i = 0; i < fifosize; i++) {
            prx[i] = tmp[(i*2)];
        }
    }
    if(d_readed & (1 << logic_chan_D_Kanal_NT)) {
        int i, fifosize = padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_NT].fifo_size; 
        unsigned char *prx =  (unsigned char *)padsp_ctrl->SharedMem->RxData + padsp_ctrl->ConstChanTab[logic_chan_D_Kanal_NT].fifo_index;
        unsigned char *tmp = padsp_ctrl->TmpRxDData;
        for(i = 0; i < fifosize; i++) {
            prx[i] = tmp[(i*2)+1];
        }
    }
}
/*-------------------------------------------------------------------------------------*\
 * darf aus mehreren Kontexten getriggert werden
 * context == 0: Aufruf aus Timerkontext (nicht vom Irq getriggert!)
 * context == 1: aus tasklet/irq
\*-------------------------------------------------------------------------------------*/
void ADSPLink_Poll(unsigned context) {
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;
    unsigned int val;
    LOCK();
    if(padspctrl->State < adsp_initialized) {
        UNLOCK();
        return;
    }
    switch(padspctrl->State) {
        case adsp_exit:
            padspctrl->State = adsp_reset;
            adsp218x_exit(DSP_IDX);
            if(padspctrl->SharedMem->RxData) {
                kfree((void *)padspctrl->SharedMem->RxData);
                padspctrl->SharedMem->RxData = NULL;
            }
            break;
        case adsp_deactivate:
            adsp218x_activate(DSP_IDX, 0);
            adsp218x_unregistercompletetrigger();
            padspctrl->State        = adsp_initialized;
            break;
        case adsp_reactivate:
            if(context == 0) {
                break;
            }
            adsp218x_reactivate(adsp_file, DSP_IDX);
            padspctrl->regfailed = 0;
            padspctrl->State     = adsp_sync;
            break;
        case adsp_activate:
            adsp218x_activate(DSP_IDX, 1);
            padspctrl->ReactivState = 0;
            padspctrl->SyncCount    = 10;
            padspctrl->SyncFailed   = 0;
            padspctrl->regfailed    = 0;
            padspctrl->State        = adsp_sync;
            break;
        case adsp_sync:
            if(context == 0) {
                break;
            }
            ADSPLink_WriteReg(TDM_SYNC_ADDR, TDM_SYNC_WORD);
            padspctrl->State = adsp_sync_setloop1;
            break;
        case adsp_sync_setloop1:
            if(context == 0) {
                break;
            }
            val = ADSPLink_ReadReg(TDM_SYNC_ADDR) & TDM_SYNC_MASK;
            ADSPLink_WriteReg(TDM_SYNC_ADDR, TDM_SYNC_WORD_RESET);
            if(val == TDM_SYNC_WORD) {
                /*--- DEB_ERR("[adsp_link]ok #1: syncword get %d - %x\n", padspctrl->SyncCount, val); ---*/
                padspctrl->State = adsp_sync_setloop2;
                break;
            }
            DEB_ERR("[adsp_link]error #1: syncword  %x\n", val);
            if(padspctrl->SyncCount) {
                if(padspctrl->SyncFailed++ >= 2) {
                    padspctrl->State = adsp_reactivate;
                }
                padspctrl->SyncCount--;
                break;
            }
            PANIC("[adsp_link]Can't get TDM_SYNC_WORD #1 %x\n", val);
            break;
        case adsp_sync_setloop2:
            if(context == 0) {
                break;
            }
            val = ADSPLink_ReadReg(TDM_SYNC_ADDR) & TDM_SYNC_MASK;
            ADSPLink_WriteReg(TDM_SYNC_ADDR, TDM_SYNC_WORD_RESET);
            if(val == TDM_SYNC_WORD_RESET) {
                /*--- DEB_ERR("[adsp_link]ok #2 syncword get %d - %x\n", padspctrl->SyncCount, val); ---*/
                if(padspctrl->ReactivState) {
                    padspctrl->ReactivState = 0;
                    padspctrl->State = adsp_activ;
                } else {
                    padspctrl->State = adsp_ready;
                }
                break;
            }
            DEB_ERR("[adsp_link]error #2:pre syncword  %x\n", val);
            if(padspctrl->SyncCount) {
                padspctrl->State = adsp_reactivate;
                padspctrl->SyncCount--;
                break;
            }
            PANIC("[adsp_link]Can't get TDM_SYNC_WORD #2 %x\n", val);
            break;
            break;
        case adsp_ready:
        case adsp_activ:
        case adsp_deact_logicchan:
            ladsplink_SharedMemoryStatusMessage(padspctrl, context); 
            break;
        case adsp_suspend:
            if(padspctrl->SuspendCountdown) {
                padspctrl->SuspendCountdown--;
                if(padspctrl->SuspendCountdown == 0) {
                    DEB_ERR("ADSPLink_SuspendResume: suspend now\n");
                    /*--- adsp218x_powerdown(0); ---*/
                }
            }
            break;
        case adsp_resume:
            /*--- adsp218x_resume(0); ---*/
            padspctrl->State = adsp_activ;
            break;
        case adsp_activ_sendversionmsg:{
            /*--- Aktiviere DMA ---*/
            struct _chan_configmsg_dsptomips *ConfigToMips = (struct _chan_configmsg_dsptomips *)padspctrl->SharedMem->MsgToMipsData;
            const char *p = AVM_Ubik2_Version;

            padspctrl->State = adsp_activ;
            /*--- Fw-Version liefern ---*/ 
            ConfigToMips->Flag          = (unsigned int)(-1);   /*--- Kennung, dass Config gesendet wird ---*/
            ConfigToMips->svnVersion    = ('6' << 24) | (p[1] << 16) | (p[2] << 8) | (p[3] << 0);
            ConfigToMips->SupportFlag   = PCMBUS_SUPPORTFLAG(0, 0, padspctrl->MaxCodecChannel, 
                                                                ADSP_MAX_TECHAN(&padspctrl->adspSharedMem),
                                                                ADSP_MAX_NTCHAN(&padspctrl->adspSharedMem),
                                                                ADSP_MAX_DECTCHAN(&padspctrl->adspSharedMem),
                                                                ADSP_MAX_SLICCHAN(&padspctrl->adspSharedMem),
                                                                ADSP_MAX_POTSCHAN(&padspctrl->adspSharedMem), 0 ,0); 
            ConfigToMips->Reserved1     = 0;
            ConfigToMips->Reserved2     = 0;

            padspctrl->SharedMem->MsgReq           = ulctrl_msg_debug;
            padspctrl->SharedMem->MsgResp          = ulctrl_msg_activate_resp;
            padspctrl->SharedMem->MsgToMipsDataLen = sizeof(struct _chan_configmsg_dsptomips);
            break;
        }
        case adsp_initialized:
        case adsp_reset:
            break;
    }
    UNLOCK();
    return;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int ADSPLink_PreInit(unsigned int flag __attribute__((unused))) {
    DBG_TRC("use ADSP-Interface\n");
    adsp218x_maininit();
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ADSPLink_Init(void) {
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;
    unsigned int i, svnVersion, len, buflen, dchan, byte_fifo_idx = 0, byte_fifosize, tmp_dlen;
    unsigned int MaxBChannel;
    unsigned char *p;

    DBG_TRC("%s(State=%u)\n", __func__, padspctrl->State);
    memset(&SharedMemory, 0, sizeof(SharedMemory));
    LOCK_INIT();
    for(i = 0; i < MAX_LOGICAL_CHAN; i ++) {
        padspctrl->ConstChanTab[i].codec_chan = 0xFF;
    }
    padspctrl->SharedMem                    = &SharedMemory;   
    padspctrl->SharedMem->UlChanToCodecChan = padspctrl->ConstChanTab;
    padspctrl->SharedMem->MsgToMipsData     = padspctrl->MsgToMipsData;

    if(adsp218x_init(adsp_file, DSP_IDX, &svnVersion)) {
        PANIC("[%s]can't start adsp0\n", __func__);
        return;
    }
    ladsp_settxopen(padspctrl, 0); /*--- erzwinge initialen fifo-fill auf DSP, damit Bkanaele nicht platt gemacht werden ---*/
    DEB_ERR("PCMLINK-Version(Fusiv): 6.%s - dsp: %d time %s date %s\n", &AVM_Ubik2_Version[1], svnVersion, __TIME__, __DATE__);
    /*--- read shared-memory ---*/
    adsp_readdatamemory(DSP_IDX, (unsigned short *)&padspctrl->adspSharedMem, 0, sizeof(padspctrl->adspSharedMem) / sizeof(short));
    DBG_TRC("%s: lc=%x sf1=%x sf2=%x fifosize=%d, regsize=%d\n" 
            "prxreg=0x%x prxfifo=0x%x ptxfifo=0x%x ptxregqueue=0x%x padsp_register=0x%x adrfail-cnt=%d\n", 
            __func__,
            padspctrl->adspSharedMem.lifecounter, padspctrl->adspSharedMem.supportflag1,
            padspctrl->adspSharedMem.supportflag2, padspctrl->adspSharedMem.fifosize,
            padspctrl->adspSharedMem.regsize, padspctrl->adspSharedMem.prxreg,
            padspctrl->adspSharedMem.prxfifo, padspctrl->adspSharedMem.ptxfifo,
            padspctrl->adspSharedMem.ptxregqueue, padspctrl->adspSharedMem.padsp_register,
            padspctrl->adspSharedMem.addressfail_counter);

    MaxBChannel     = ADSP_MAX_TECHAN(&padspctrl->adspSharedMem)   +
                      ADSP_MAX_NTCHAN(&padspctrl->adspSharedMem)   +
                      ADSP_MAX_DECTCHAN(&padspctrl->adspSharedMem) +
                      ADSP_MAX_SLICCHAN(&padspctrl->adspSharedMem) +
                      ADSP_MAX_POTSCHAN(&padspctrl->adspSharedMem); 

    dchan           = ADSP_MAX_TECHAN(&padspctrl->adspSharedMem) / 2 +
                      ADSP_MAX_NTCHAN(&padspctrl->adspSharedMem) / 2;
    padspctrl->MaxCodecChannel = MaxBChannel + dchan;

    if(padspctrl->MaxCodecChannel > MAX_LOGICAL_CHAN) {
        PANIC("[%s]obscure MaxCodecChannel %d\n", __func__, padspctrl->MaxCodecChannel);
        return;
    }
    len         = (MaxBChannel * padspctrl->adspSharedMem.fifosize * sizeof(short)) + (dchan * (padspctrl->adspSharedMem.fifosize / 4));
    tmp_dlen    = dchan / 2 * padspctrl->adspSharedMem.fifosize / 4 * sizeof(short);
    buflen      = len * 2 + tmp_dlen * 2; 
    p = kmalloc(buflen, GFP_ATOMIC);   /*--- Rx + Tx  ---*/
    padspctrl->adspPingPongOffset = len / sizeof(short);
    DBG_TRC("[%s]adspPingPongOffset =%d\n", __func__, padspctrl->adspPingPongOffset);
    if(p == NULL) {
        PANIC("[%s]can't allocate memory %d\n", __func__, len);
        return;
    }
    memset(p, 0xFF, buflen);
    padspctrl->SharedMem->RxData            = (void *)p;
    padspctrl->SharedMem->TxData            = (void *)(p + len);
    padspctrl->TmpTxDData                   = (void *)(p + 2 * len);
    padspctrl->TmpRxDData                   = (void *)(p + 2 * len + tmp_dlen);
    /*--- CodecChan to UlChan auslesen ---*/
    adsp_readdatamemory(DSP_IDX, (unsigned short *)&padspctrl->CodecChanToTabIndex, padspctrl->adspSharedMem.pcodectoulchan, padspctrl->MaxCodecChannel);
    /*--- die BKanaele ---*/
    byte_fifosize = padspctrl->adspSharedMem.fifosize * sizeof(short);
    for(i = 0; i < padspctrl->MaxCodecChannel; i++) {
        unsigned int ulchan   =  padspctrl->CodecChanToTabIndex[i];
        if((ulchan < MAX_LOGICAL_CHAN)) {
           if((ulchan != logic_chan_D_Kanal_NT) && (ulchan != logic_chan_D_Kanal_TE)) {
                padspctrl->ConstChanTab[ulchan].codec_chan = i;
                padspctrl->ConstChanTab[ulchan].fifo_size  = byte_fifosize; 
                padspctrl->ConstChanTab[ulchan].fifo_index = byte_fifo_idx;
                DBG_TRC("[%s]idx=%d ulchan=%d offset %d bytes\n", __func__, i, ulchan, byte_fifo_idx);
                byte_fifo_idx += byte_fifosize;
           }
        } else {
            DEB_ERR("[%s]error:obscure ulchan - idx=%d ulchan=%d\n", __func__, i, ulchan);
        }
    }
    /*--- die DKanaele hintenan ---*/
    byte_fifosize = padspctrl->adspSharedMem.fifosize / 4;
    padspctrl->adspDkanalOffset   = byte_fifo_idx / sizeof(short);
    for(i = 0; i < padspctrl->MaxCodecChannel; i++) {
        unsigned int ulchan   =  padspctrl->CodecChanToTabIndex[i];
        if((ulchan == logic_chan_D_Kanal_NT) || (ulchan == logic_chan_D_Kanal_TE)) {
            padspctrl->ConstChanTab[ulchan].codec_chan = i;
            padspctrl->ConstChanTab[ulchan].fifo_size  = byte_fifosize; 
            padspctrl->ConstChanTab[ulchan].fifo_index = byte_fifo_idx;
            DBG_TRC("[%s]idx=%d ulchan=%d offset %d bytes\n", __func__, i, ulchan, byte_fifo_idx);
            byte_fifo_idx += byte_fifosize;
        }
    }
    padspctrl->State = adsp_initialized;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ADSPLink_Activate(unsigned int (*rxtxcomplete)(void)) {
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;

    if(padspctrl->State != adsp_initialized) {
        DEB_ERR("%s: false state\n", __func__);
        return;
    }
    adsp218x_registercompletetrigger(rxtxcomplete);
    padspctrl->State        = adsp_activate;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ADSPLink_Deactivate(void) {
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;

    if(padspctrl->State < adsp_ready) {
        DEB_ERR("%s: false state\n", __func__);
        return;
    }
    padspctrl->State = adsp_deactivate;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ADSPLink_Exit(void) {
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;

    DBG_TRC("%s(state=%x)\n", __func__, padspctrl->State);
    if(padspctrl->State == adsp_reset) {
        DEB_ERR("%s never opened\n", __func__);
        return;
    }
    padspctrl->State = adsp_exit;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ADSPLink_PostExit(void) {
    adsp218x_mainexit();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ADSPLink_ReinitPCMBus(void){
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;
    DBG_TRC("%s(state=%x)\n", __func__, padspctrl->State);
    if(padspctrl->State >= adsp_reactivate) {
        LOCK();
        padspctrl->regfailed    = 0;   
        padspctrl->SyncCount    = 10;
        padspctrl->SyncFailed   = 0;
        padspctrl->ReactivState = 1;
        padspctrl->State        = adsp_reactivate;
        UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int ADSPLink_SuspendResume(unsigned int resume){
    struct _adsp_ctrl *padspctrl = &ADSP_Ctrl;
    LOCK();
    if(padspctrl->State < adsp_activ) {
        /*--- DEB_ERR("%s: false state - resume %x\n", __func__, padspctrl->State); ---*/
        UNLOCK();
        return 0;
    }
    if(resume) {
        if(padspctrl->State == adsp_suspend) {
            DBG_TRC("%s: resume\n", __func__);
            padspctrl->State = adsp_resume;
        }
        UNLOCK();
        return 0;
    }
    if(padspctrl->SuspendMode == 0) {
        UNLOCK();
        return 0;
    }
    DEB_ERR("%s: suspend countdown\n", __func__);
    padspctrl->SuspendCountdown = 10; /*--- um 80 msec verzoegern ---*/
    padspctrl->State            = adsp_suspend;
    UNLOCK();
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *ADSPLink_SharedMemory(void){
    return &SharedMemory;
}
