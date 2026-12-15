/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * Os-unabhaengig
 * Benoetigte ein wenig clib-Funktionalitaet (memset)
 * und folgende Funktionen: 
 *                          LOCK()
 *                          UNLOCK()
\*--------------------------------------------------------------------------------*/

#if defined(__KERNEL__)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/version.h>
#include <linux/delay.h>

#include <asm/io.h>
#include <atheros.h>
#include <atheros_slic.h>
#include <atheros_mbox.h>

#include <linux/pcmlink_ul.h>
#include <linux/pcmlink_ul.h>
#include <linux/avm_debug.h>
#include <linux/ioport.h>
#include <linux/dma-mapping.h>
#include <asm/mach_avm.h>
#define PRINTK avm_DebugPrintf
#endif/*--- #if defined(__KERNEL__) ---*/

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"
#include "pcmlink_main.h"

/*--- #define DEBUG_TDM_LINK ---*/

#if defined(DEBUG_TDM_LINK)
#define DBG_TRC(arg)     PRINTK arg
#else/*--- #if defined(DEBUG_TDM_LINK) ---*/
#define DBG_TRC(arg)
#endif/*--- #else ---*//*--- #if defined(DEBUG_TDM_LINK) ---*/

/*--- #if !defined(NDEBUG) ---*/
#define DBG_ERR(arg)         PRINTK arg
/*--- #else ---*//*--- #if !defined(NDEBUG) ---*/
/*--- #define DBG_ERR(arg) ---*/
/*--- #endif ---*//*--- #else ---*//*--- #if !defined(NDEBUG) ---*/

static spinlock_t gLock;
/*--- #define TDM_ATH_MASTER ---*/
#define MAX_DMA_DESCRIPTOR 32
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource pcmlinktdm_ressource[] = {
    {
    .name  = "pcmlink_slic",
    .flags = IORESOURCE_IO | IORESOURCE_DMA | IORESOURCE_BUSY,		 
    .start = (unsigned int)ATH_SLIC_BASE,
    .end   = (unsigned int)ATH_SLIC_BASE + sizeof(struct _ath_slic_base)
    },
    {
    .name  = "pcmlink_mbox",
    .flags = IORESOURCE_IO | IORESOURCE_DMA | IORESOURCE_BUSY,		 
    .start = (unsigned int)ATH_DMA_BASE,
    .end   = (unsigned int)ATH_DMA_BASE + sizeof(struct _ath_mbox_base)
    }
};

static struct resource pcmlinktdm_gpioressource = {
    .name  = "pcmlink_tdm(func)",
    .flags = IORESOURCE_IO,		 
    .start = ATH_SLIC_PCM_FS,
    .end   = ATH_SLIC_PCM_DI
};

static struct _ath_slic_base *slicbase = (struct _ath_slic_base *)KSEG1ADDR(ATH_SLIC_BASE);
static struct _ath_mbox_base *mboxbase = (struct _ath_mbox_base *)KSEG1ADDR(ATH_DMA_BASE);

/*-------------------------------------------------------------------------------------*\
 * für Rx und Tx Irq-Funktion (Funktionen sind identisch!)
\*-------------------------------------------------------------------------------------*/
struct _tdm_dma {
    struct _ath_mbox_dma_descriptor *dma_desc[MAX_DMA_DESCRIPTOR];
    volatile unsigned int desc_idx;
    void   *(*DeQueueFunction)(void *ptdm_ctrl);          /*--- Rx: Alloc für Ziel, Tx: Funktion für Get-SrcBuffer ---*/ 
    int     (*EnQueueFunction)(void *ptdm_ctrl, void *p); /*--- Rx: empfangenen Buffer umqueuen, Tx: queue FreeBuffer p == NULL! ---*/
    union _ath_mbox_dma_control *control;
    volatile struct _ath_mbox_dma_descriptor **descriptor;           /*--- Bit 2-27 ---*/
    unsigned int DMA_BufferSize;
    unsigned int DMA_ElementSize;                          /*--- DMA: 2: 32 Bit 1: 16 Bit 0: 8 Bit ---*/
    volatile unsigned long TriggerCount;
    volatile unsigned short Busy;
    unsigned short fatalerror;
    void *RefData;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _tdm_dmairq {
    struct _tdm_dma TxDMAHandler;
    struct _tdm_dma RxDMAHandler;
    volatile unsigned int *int_enable;
    volatile unsigned int *int_status;
    volatile unsigned int *fifo_reset;
    unsigned int int_enable_val;
    unsigned int fifo_reset_val;
    int irq;
    unsigned int IrqId;
    unsigned int IrqCount;
    unsigned int mbox_ovr;
    unsigned int mbox_udr;
    unsigned int fatal_error;
    unsigned int latestart;
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static struct _tdm_ctrl {
    struct _tdm_dmairq IRQ_Handler;
    unsigned int TDM_Slots;                      /*--- TDM: Anzahl TDM-Slots ---*/
    enum { noninitalized, initalized, activated} state;
    unsigned long LastTxTriggerCount;
    unsigned long LastRxTriggerCount;
    unsigned long lastjiffies;
    unsigned int rxtxcount;
    unsigned int startcycle;
    unsigned int diffcycle;                 /*--- Abstand zwischen rx und tx irq ---*/
    unsigned int tx_is_first;
    unsigned int (*rxtxcomplete)(void);     /*--- Aufrufen wenn rx und tx ready   ---*/
    dma_addr_t dma_handle;
    unsigned long workarround_usb_host_reset;
} TDMCtrl;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_initdmairq(struct _tdm_dmairq *IRQ_Handler);
static void ltdm_stopdmairq(struct _tdm_dmairq *IRQ_Handler);
static void ltdm_startdma(struct _tdm_dma *DMA_Handler);
static void ltdm_handledma(struct _tdm_dma *DMA_Handler);
static void ltdm_reset(struct _tdm_ctrl *pctrl);
static void ltdm_stopdma(struct _tdm_dma *DMA_Handler);

#if defined(TDM_ATH_MASTER)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void audio_pll(unsigned int pll, unsigned int frac) {
    printk(KERN_ERR"AUDIPLL pre: to write: pll=%x frac=%x: *%x= %x *%x=%x\n", 
            pll, frac,
            ATH_AUDIO_PLL_CONFIG, ath_reg_rd(ATH_AUDIO_PLL_CONFIG),
            ATH_FRAC_FREQ_CONFIG, ath_reg_rd(ATH_FRAC_FREQ_CONFIG));

        ath_reg_wr(ATH_AUDIO_PLL_CONFIG, ATH_AUDIO_PLL_CFG_PWR_DWN);
        ath_reg_wr(ATH_FRAC_FREQ_CONFIG, frac);
        ath_reg_wr(ATH_AUDIO_PLL_CONFIG, pll | (1 << 4));
        ath_reg_wr(ATH_AUDIO_PLL_CONFIG, (pll & ~ATH_AUDIO_PLL_CFG_PWR_DWN));

    printk(KERN_ERR"AUDIPLL post: *%x= %x *%x=%x\n", 
            ATH_AUDIO_PLL_CONFIG, ath_reg_rd(ATH_AUDIO_PLL_CONFIG),
            ATH_FRAC_FREQ_CONFIG, ath_reg_rd(ATH_FRAC_FREQ_CONFIG));
}
#endif/*--- #if defined(TDM_ATH_MASTER) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_difftime(struct _tdm_ctrl *pctrl, unsigned int txcontext) {
    if(pctrl->rxtxcount == 0) {
        pctrl->startcycle = get_cycles();
        pctrl->tx_is_first = txcontext;
        return;
    }
    if(pctrl->rxtxcount & (1 << txcontext)) {
        printk(KERN_ERR"<[pcmlink]error on diff>");
    }
    pctrl->diffcycle = get_cycles() - pctrl->startcycle;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t ltdm_irqfunc(int irq __attribute__((unused)), void *handle) {
    struct _tdm_ctrl *pctrl = (struct _tdm_ctrl *)handle;
    struct _tdm_dmairq *IRQ_Handler;
    unsigned int status;

    IRQ_Handler = &pctrl->IRQ_Handler;
    IRQ_Handler->IrqCount++;
    status = *IRQ_Handler->int_status;
    do {
        /*--- printk(KERN_ERR"<[%08lx]IRQ %d status %x enable %x>\n", jiffies, irq, status, *IRQ_Handler->int_enable); ---*/
        if(status & ATH_MBOX_SLIC_TX_DMA_COMPLETE) {
            /*--- Sichtweise: Senden vom TDM-Bus in die Mbox completed !!!  ---*/
            ltdm_difftime(pctrl, 1);
            ltdm_handledma(&IRQ_Handler->RxDMAHandler);
            pctrl->rxtxcount |= 0x2;
        }
        if(status & ATH_MBOX_SLIC_RX_DMA_COMPLETE) {
            /*--- Sichtweise: Empfang der Daten aus der Mbox zum TDM-Bus completed !!!  ---*/
            ltdm_difftime(pctrl, 0);
            ltdm_handledma(&IRQ_Handler->TxDMAHandler);
            pctrl->rxtxcount |= 0x1;
        } 
        if(status & ATH_MBOX_SLIC_TX_OVERFLOW) {
            if(IRQ_Handler->mbox_ovr == 0) {
                ltdm_stopdma(&IRQ_Handler->RxDMAHandler);
                ltdm_startdma(&IRQ_Handler->RxDMAHandler);
            }
            IRQ_Handler->mbox_ovr++;
        }
        if(status & ATH_MBOX_SLIC_RX_UNDERFLOW) {
            if(IRQ_Handler->mbox_udr == 0) {
                ltdm_stopdma(&IRQ_Handler->TxDMAHandler);
                ltdm_startdma(&IRQ_Handler->TxDMAHandler);
            }
            IRQ_Handler->mbox_udr++;
        }
        if((pctrl->rxtxcount == 0x3) && pctrl->rxtxcomplete) {
            pctrl->rxtxcount = 0;
            pctrl->rxtxcomplete();
        }
       *IRQ_Handler->int_status = status;
        status = *IRQ_Handler->int_status;
        if(status & *IRQ_Handler->int_enable) {
            /*--- printk(KERN_ERR"retry status: %x\n", status); ---*/
        }
    } while(status & *IRQ_Handler->int_enable);

    return IRQ_HANDLED;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void ltdm_startdmairq(struct _tdm_ctrl *pctrl) {
    struct _tdm_dmairq *IRQ_Handler = &pctrl->IRQ_Handler;

    *IRQ_Handler->int_enable = IRQ_Handler->int_enable_val; 
    if(IRQ_Handler->irq == 0) {
        int ret;
        if((ret = request_irq(IRQ_Handler->IrqId, ltdm_irqfunc, IRQF_DISABLED,
                                                                "ATH_MISC_IRQ_DMA", pctrl)) < 0) {
            printk(KERN_CRIT"[tdmlink]error on request_irq: %d\n", ret);
        } else {
            IRQ_Handler->irq = 0x3;
        }
    } else if(IRQ_Handler->irq == 1) {
        IRQ_Handler->irq = 0x3;
        enable_irq(IRQ_Handler->IrqId);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void ltdm_exitdmairq(struct _tdm_dmairq *IRQ_Handler) {
    *IRQ_Handler->int_enable = 0;
    *IRQ_Handler->int_status = IRQ_Handler->int_enable_val;
    if(IRQ_Handler->irq) {
        IRQ_Handler->irq = 0;
        free_irq(IRQ_Handler->IrqId, IRQ_Handler);
    }
}
/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom TDM-Interface
 * ret 0: ok
 * ret 1: TDM-Framsync fehlt (veroderbar)
 * ret 2: TDM-Clock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
unsigned int mcsptdm_checkhw(void) {
    unsigned int ret = 0;
    unsigned int old_fs, old_clk;
    register unsigned int sum_fs = 0, sum_clk = 0;
    register unsigned long start_cycle, cpu_takt;
#define GPIO_TDM_FS_PIN   (1 << ATH_SLIC_PCM_FS)
#define GPIO_TDM_CLK_PIN  (1 << ATH_SLIC_PCM_CLK)
    void read_gpios(unsigned int *fs, unsigned int *clk) {
        *fs  = *clk = ath_reg_rd(ATH_GPIO_IN);
    }
    LOCK();
    avm_gpio_ctrl( ATH_SLIC_PCM_FS,  GPIO_PIN, GPIO_INPUT_PIN);   /*--- FSC ---*/
    avm_gpio_ctrl( ATH_SLIC_PCM_CLK, GPIO_PIN, GPIO_INPUT_PIN);   /*--- CLK ---*/

    read_gpios(&old_fs, &old_clk);
    cpu_takt    = avm_get_clock(avm_clock_id_cpu) / 20;

    start_cycle = get_cycles();
    for(;;) {
        unsigned int FsVal, ClkVal;
        read_gpios(&FsVal, &ClkVal);

        if((FsVal & GPIO_TDM_FS_PIN) != old_fs) {
            old_fs  = FsVal & GPIO_TDM_FS_PIN;
            sum_fs++;
        }
        if((ClkVal & GPIO_TDM_CLK_PIN) != old_clk) {
            old_clk  = ClkVal & GPIO_TDM_CLK_PIN;
            sum_clk++;
        }
        if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
            break;
        }
    }
    printk(KERN_ERR"[tdmlink]TDM: FS: %d Hz CLK:%d Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2 );
    if(sum_fs  / 1400 == 0)   ret  = 1;
    if(sum_clk / 180000 == 0) ret |= 2; 
    UNLOCK();
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_debug(const char *prefix) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    /*--------------------------------------------------------------------------------*\
     * txdata_fs_sync_ext + txdata_fs_sync: 
     * 0 Tx data will be sent at the first posedge after fs
     * 1 Tx data will be sent at the first negedge after fs
     * 2 Tx data will be sent at the second posedge after fs
     * 3 Tx data will be sent at the second negedge after fs
     * 4 Tx data will be sent at the third posedge after fs
     * 5 Tx data will be sent at the third negedge after fs
     *
     * rxdata_sample_pos_ext + rxdata_sample_pos: 
     * 0 Rx data will be sampled at the second posedge after fs
     * 1 Rx data will be sampled at the second negedge after fs
     * 2 Rx data will be sampled at the third posedge after fs
     * 3 Rx data will be sampled at the third negedge after fs
     * 4 Rx data will be sampled at the fourth posedge after fs
     * 5 Rx data will be sampled at the first posedge after fs
    \*--------------------------------------------------------------------------------*/
    printk(KERN_ERR"%s Irqs(%u) mbox_ovr(%u) mbox_udr(%u) fatal_error(%u) diff %s(%lu us)\n"
                   "\nSLIC(%p):\n"
                   "slot-nmb      %p %08x     clock_control %p %x\n"
                   "ctrl          %p %08x     clk_en %x master %x slic_en %x\n"
                   "slots txmask  %p %08x:%08x rxmask %p %08x:%08x\n"
                   "timing_ctrl   %p %08x rxdata_sample_pos  %x txdata_fs_sync %x data_oen %x long_fsclks %x fs_pos %x long_fs %x\n"
                   "intr          %p %08x status %x  tx_data %x\n"
                   "swap          %p %08x rx_data %x tx_data %x\n",
                   prefix ? prefix : "", 
                   pctrl->IRQ_Handler.IrqCount, pctrl->IRQ_Handler.mbox_ovr, pctrl->IRQ_Handler.mbox_udr,pctrl->IRQ_Handler.fatal_error,
                   pctrl->tx_is_first ? "tx-rx" : "rx-tx", CLK_TO_USEC(pctrl->diffcycle), 
                   slicbase,
                   &slicbase->slic_slot, slicbase->slic_slot, &slicbase->slic_clock_control, slicbase->slic_clock_control,
                   &slicbase->slic_ctrl.Register, slicbase->slic_ctrl.Register, slicbase->slic_ctrl.Bits.clk_en, slicbase->slic_ctrl.Bits.master_slave, slicbase->slic_ctrl.Bits.slic_en, 
                   &slicbase->slic_tx_slots1, slicbase->slic_tx_slots1, slicbase->slic_tx_slots2, &slicbase->slic_rx_slots1, slicbase->slic_rx_slots1, slicbase->slic_rx_slots2, 
                   &slicbase->slic_timing_ctrl.Register, slicbase->slic_timing_ctrl.Register,
                   slicbase->slic_timing_ctrl.Bits.rxdata_sample_pos_ext << 2 | slicbase->slic_timing_ctrl.Bits.rxdata_sample_pos,     
                   slicbase->slic_timing_ctrl.Bits.txdata_fs_sync_ext << 2 | slicbase->slic_timing_ctrl.Bits.txdata_fs_sync,     
                   slicbase->slic_timing_ctrl.Bits.dataoen_always, slicbase->slic_timing_ctrl.Bits.long_fsclks, 
                   slicbase->slic_timing_ctrl.Bits.fs_pos, slicbase->slic_timing_ctrl.Bits.long_fs, 
                   &slicbase->slic_intr.Register, slicbase->slic_intr.Register, slicbase->slic_intr.Bits.status, slicbase->slic_intr.Bits.tx_data, 
                   &slicbase->slic_swap.Register, slicbase->slic_swap.Register, slicbase->slic_swap.Bits.rx_data, slicbase->slic_swap.Bits.tx_data);

    print_ath_mbox_register(prefix, 0x2);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkinit(struct _mcsptdm_definitions *def){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    struct _tdm_dma *DMA_Handler;
    struct _tdm_dmairq *IRQ_Handler;
    struct _ath_mbox_dma_descriptor *dma_desc;
    unsigned int i;

    if(pctrl->state != noninitalized) {
        return 1;
    }
    LOCK_INIT();
    memset(&TDMCtrl, 0, sizeof(TDMCtrl));
    if(def == NULL) {
        return 1;
    }
    if(request_resource(&iomem_resource, &pcmlinktdm_ressource[0])) {
        printk(KERN_ERR"[%s]ERROR: resource not available\n", __func__);  
        return 1;
    }
    if(request_resource(&iomem_resource, &pcmlinktdm_ressource[1])) {
        release_resource(&pcmlinktdm_ressource[0]);
        printk(KERN_ERR"[%s]ERROR: resource not available\n", __func__);  
        return 1;
    }
    if(request_resource(&gpio_resource, &pcmlinktdm_gpioressource)) {
        printk(KERN_ERR"[%s]ERROR: resource gpio %u-%u not available\n", __func__, (unsigned int)pcmlinktdm_gpioressource.start, (unsigned int)pcmlinktdm_gpioressource.end);  
        release_resource(&pcmlinktdm_ressource[0]);
        release_resource(&pcmlinktdm_ressource[1]);
        return 1;
    }
    dma_desc = dma_alloc_coherent(NULL, 2 * MAX_DMA_DESCRIPTOR * sizeof(struct _ath_mbox_dma_descriptor), &pctrl->dma_handle, GFP_DMA);
    if (dma_desc == NULL) {
        printk(KERN_CRIT"[%s]DMA desc alloc failed\n", __func__);
        release_resource(&pcmlinktdm_ressource[0]);
        release_resource(&pcmlinktdm_ressource[1]);
        return 1;
    }
    IRQ_Handler = &pctrl->IRQ_Handler;
    IRQ_Handler->fifo_reset     = &mboxbase->slic_fifo_reset.Register;
    IRQ_Handler->int_enable     = &mboxbase->slic_mbox_int_enable.Register;
    IRQ_Handler->int_status     = &mboxbase->slic_mbox_int_status.Register;
    IRQ_Handler->fifo_reset_val = ATH_SLIC_MBOX_FIFO_RESET_TX | ATH_SLIC_MBOX_FIFO_RESET_RX;
    IRQ_Handler->int_enable_val = ATH_MBOX_SLIC_TX_DMA_COMPLETE | ATH_MBOX_SLIC_RX_DMA_COMPLETE |
                                  ATH_MBOX_SLIC_TX_OVERFLOW | ATH_MBOX_SLIC_RX_UNDERFLOW
                                   ;
    IRQ_Handler->IrqId          = ATH_MISC_IRQ_DMA; 

    pctrl->TDM_Slots       = def->FrameElementNmb * (1 <<  def->DMA_ElementSize);  
    
    /*--- Tx-DMA-Handler initialisieren ---*/
    DMA_Handler = &IRQ_Handler->TxDMAHandler;
    for(i = 0; i < MAX_DMA_DESCRIPTOR; i++) {
        DMA_Handler->dma_desc[i]  = dma_desc++;
    }
    DMA_Handler->RefData                   = def->RefData;
    DMA_Handler->DMA_BufferSize            = def->DMA_ElementNumber * (1 << def->DMA_ElementSize);
    DMA_Handler->DMA_ElementSize           = def->DMA_ElementSize;    /*--- 2: 32 Bit 1 16 Bit 0: 8 Bit ---*/
    DMA_Handler->Busy                      = 0;
    DMA_Handler->DeQueueFunction           = def->GetTxDMA;
    DMA_Handler->EnQueueFunction           = def->FreeTxDMA;           
    /*--- Sichtweise: Empfang der Daten aus der Mbox zum TDM-Bus !!!  ---*/
    DMA_Handler->descriptor                = &mboxbase->slic_dma_rx_descriptor_base;
    DMA_Handler->control                   = &mboxbase->slic_dma_rx_control;
    DMA_Handler->control->Register         = ATH_MBOX_DMA_PAUSE;
    /*--- Rx-DMA-Handler initialisieren ---*/
    DMA_Handler = &IRQ_Handler->RxDMAHandler;
    for(i = 0; i < MAX_DMA_DESCRIPTOR; i++) {
        DMA_Handler->dma_desc[i]  = dma_desc++;
    }
    DMA_Handler->RefData                   = def->RefData;
    DMA_Handler->DMA_BufferSize            = def->DMA_ElementNumber * (1 << def->DMA_ElementSize);
    DMA_Handler->DMA_ElementSize           = def->DMA_ElementSize;    /*--- 2: 32 Bit 1 16 Bit 0: 8 Bit ---*/
    DMA_Handler->Busy                      = 0;
    DMA_Handler->DeQueueFunction           = def->AllocRxDMA;
    DMA_Handler->EnQueueFunction           = def->PutRxDMA;           
    /*--- Sichtweise: Senden vom TDM-Bus in die Mbox !!!  ---*/
    DMA_Handler->descriptor                = &mboxbase->slic_dma_tx_descriptor_base;
    DMA_Handler->control                   = &mboxbase->slic_dma_tx_control;
    DMA_Handler->control->Register         = ATH_MBOX_DMA_PAUSE;

    ltdm_initdmairq(IRQ_Handler);
    pctrl->state = initalized;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkactivate(unsigned int (*rxtxcomplete)(void)){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state != initalized) {
        return 1;
    }
    {
    LOCK();
    ltdm_reset(pctrl);

    slicbase->slic_ctrl.Bits.slic_en      = 0;
#if !defined(TDM_ATH_MASTER)
    slicbase->slic_slot                   = 16;
    slicbase->slic_ctrl.Bits.clk_en       = 1;
    slicbase->slic_ctrl.Bits.master_slave = 0;
    slicbase->slic_clock_control    = 0; 
#else/*--- #if !defined(TDM_ATH_MASTER) ---*/
    /*--- slicbase->slic_slot             = 16;  ---*//* FS leitet sich direkt aus Anzahl der Slots ab fs = vco/div/slots/8 */
    /*--- slicbase->slic_clock_control    = 11;  ---*//*--- bei 16 Slots und vco=12,32 MHz ist FS = 8 KHz ---*/

    slicbase->slic_slot                   =  pctrl->TDM_Slots;
    slicbase->slic_clock_control    = 15; /*--- bei 12 Slots und vco=12,32 MHz ist FS = 8 KHz ---*/
    audio_pll(0x61a2, 0xfb7e83a);   /*--- Werte ergeben 12,32 MHz - AUDIO-PLL-Config aber nicht verstanden!!!! ---*/
    slicbase->slic_ctrl.Bits.clk_en       = 1;
    slicbase->slic_ctrl.Bits.master_slave = 1;
#endif/*--- #else ---*//*--- #if !defined(TDM_ATH_MASTER) ---*/

    slicbase->slic_tx_slots1 = (1 << pctrl->TDM_Slots) - 1;
    slicbase->slic_tx_slots2 = 0;
    slicbase->slic_rx_slots1 = (1 << pctrl->TDM_Slots) - 1;
    slicbase->slic_rx_slots2 = 0;

    slicbase->slic_timing_ctrl.Bits.rxdata_sample_pos_ext = 1;
    slicbase->slic_timing_ctrl.Bits.rxdata_sample_pos     = 1;     
    slicbase->slic_timing_ctrl.Bits.txdata_fs_sync_ext    = 0;  
    slicbase->slic_timing_ctrl.Bits.txdata_fs_sync        = 0;      
    slicbase->slic_timing_ctrl.Bits.dataoen_always        = 0; 
    slicbase->slic_timing_ctrl.Bits.long_fsclks           = 0;
    slicbase->slic_timing_ctrl.Bits.fs_pos                = 0;
    slicbase->slic_timing_ctrl.Bits.long_fs               = 1;     /*--- fs is high for more/equal than 1 BIT_CLK duration !! ---*/ 
    slicbase->slic_intr.Bits.tx_data                      = 0; 
    slicbase->slic_swap.Bits.rx_data                      = 0; 
    slicbase->slic_swap.Bits.tx_data                      = 0;


    pctrl->rxtxcomplete = rxtxcomplete;

    mboxbase->fifo_timeout.Bits.enable    = 0;
    /*--- DMA-Policy: ---*/
    mboxbase->slic_dma_policy.Bits.tx_fifo_tresh0 = 2;
    mboxbase->slic_dma_policy.Bits.tx_fifo_tresh1 = 2;
    mboxbase->slic_dma_policy.Bits.tx_quantum     = 0; /* prio choice forcable after completion of every descriptor */
    mboxbase->slic_dma_policy.Bits.rx_quantum     = 0; /* prio choice forcable after completion of every descriptor */
    mboxbase->slic_dma_policy.Bits.tx_order       = 0; /*--- 1: strict prio 0: round robin ---*/
    mboxbase->slic_dma_policy.Bits.rx_order       = 0; /*--- 1: strict prio 0: round robin ---*/

    slicbase->slic_ctrl.Bits.slic_en      = 1;

    ltdm_startdmairq(pctrl);
    ltdm_startdma(&pctrl->IRQ_Handler.RxDMAHandler);
    udelay(275);
    ltdm_startdma(&pctrl->IRQ_Handler.TxDMAHandler);
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug(__func__);
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    UNLOCK();
    }
    pctrl->state = activated;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkentercritical(void) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkleavecritical(void) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkdeactivate(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state != activated) {
        return 1;
    }
    pctrl->state = initalized;
    /*--- DMA-Irq (falls laufen) stoppen ---*/
    ltdm_stopdmairq(&pctrl->IRQ_Handler);
    ltdm_reset(pctrl);
    pctrl->rxtxcomplete = NULL;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkexit(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state == noninitalized) {
        return;
    }
    {
    LOCK();
    /*--- DMA-Irq (falls laufen) stoppen ---*/
    ltdm_stopdmairq(&pctrl->IRQ_Handler);
    ltdm_reset(pctrl);
    ltdm_exitdmairq(&pctrl->IRQ_Handler);
    dma_free_coherent(NULL, 4 * sizeof(struct _ath_mbox_dma_descriptor), pctrl->IRQ_Handler.TxDMAHandler.dma_desc[0], pctrl->dma_handle);
    pctrl->state = noninitalized;
    release_resource(&pcmlinktdm_ressource[0]);
    release_resource(&pcmlinktdm_ressource[1]);
    release_resource(&pcmlinktdm_gpioressource);
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long mcsptdm_linkrxirqcount(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    return pctrl->IRQ_Handler.RxDMAHandler.TriggerCount;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkrxirqcountreset(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    pctrl->IRQ_Handler.RxDMAHandler.TriggerCount = 0;
}
/*--------------------------------------------------------------------------------*\
 * Return 0: alles laeuft 
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkpoll(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    int ret = 0;

    if(pctrl->state == activated) {
        /*--- wenn USB den USB-Host wieder in den Reset bringt -> resync slots - aber stark verzoegert ---*/
        if(pctrl->workarround_usb_host_reset && 
           (TIME_DIFF(jiffies, pctrl->workarround_usb_host_reset) > 2 * HZ)) {
            PRINTK("[ath_tdm]workarround: usb_host out of reset -> resync\n");
            pctrl->workarround_usb_host_reset = 0;
            ret = 2;
        } else if(ath_reg_rd(ATH_RESET) & ATH_RESET_USB_HOST) {
            pctrl->workarround_usb_host_reset = jiffies;
        }
        if(TIME_DIFF(jiffies, pctrl->lastjiffies) > 5 * HZ / 100) {
            ret = pctrl->IRQ_Handler.TxDMAHandler.fatalerror + pctrl->IRQ_Handler.RxDMAHandler.fatalerror;
            pctrl->IRQ_Handler.TxDMAHandler.fatalerror = pctrl->IRQ_Handler.RxDMAHandler.fatalerror = 0;
            pctrl->IRQ_Handler.fatal_error += ret;
            if(ret) ret = 1;
            if(pctrl->LastTxTriggerCount == pctrl->IRQ_Handler.TxDMAHandler.TriggerCount) {
                ret = 1;
            } else {
                pctrl->LastTxTriggerCount = pctrl->IRQ_Handler.TxDMAHandler.TriggerCount;
            }
            if(pctrl->LastRxTriggerCount == pctrl->IRQ_Handler.RxDMAHandler.TriggerCount) {
                ret = 1;
            } else {
                pctrl->LastRxTriggerCount = pctrl->IRQ_Handler.RxDMAHandler.TriggerCount;
            }
            pctrl->lastjiffies = jiffies;
        }
    }
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * Umsetzen des TDM-Tx fuer Suspend/Resume-Mechanismus
\*--------------------------------------------------------------------------------*/
void mcsptdm_linksupendresume(unsigned int resume __attribute__((unused))){
}
/*-------------------------------------------------------------------------------------*\
 * Lokale Funktionen
\*-------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_stopdma(struct _tdm_dma *DMA_Handler) {
    DMA_Handler->control->Register = ATH_MBOX_DMA_PAUSE;
    DMA_Handler->Busy              = 0;
    DMA_Handler->TriggerCount      = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_initdmairq(struct _tdm_dmairq *IRQ_Handler){
    *IRQ_Handler->int_enable  = 0;
    *IRQ_Handler->int_status  = *IRQ_Handler->int_status;
    ltdm_stopdma(&IRQ_Handler->RxDMAHandler);
    ltdm_stopdma(&IRQ_Handler->TxDMAHandler);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_stopdmairq(struct _tdm_dmairq *IRQ_Handler){
    *IRQ_Handler->int_enable &= ~IRQ_Handler->int_enable_val; 
    *IRQ_Handler->int_status  = *IRQ_Handler->int_status;

    ltdm_stopdma(&IRQ_Handler->RxDMAHandler);
    ltdm_stopdma(&IRQ_Handler->TxDMAHandler);

    *IRQ_Handler->fifo_reset  = IRQ_Handler->fifo_reset_val;
    if(IRQ_Handler->irq & !(IRQ_Handler->irq & 0x2)) {
        IRQ_Handler->irq = 0x1;
        disable_irq(IRQ_Handler->IrqId);
    }
}
/*--------------------------------------------------------------------------------*\
 * TDM reseten und initialisieren
\*--------------------------------------------------------------------------------*/
static void ltdm_reset(struct _tdm_ctrl *pctrl){
    enum _hw_gpio_direction pin_dir = GPIO_INPUT_PIN;
    DBG_TRC(("%s(State=%u)\n", __func__, pctrl->state));
    {
    LOCK();
    /*--- PINs konfigurieren ---*/
#if defined(TDM_ATH_MASTER)
    pin_dir = GPIO_OUTPUT_PIN;
#endif
    avm_gpio_ctrl( ATH_SLIC_PCM_FS , FUNCTION_PIN, pin_dir);   /*--- FSC ---*/
    avm_gpio_ctrl( ATH_SLIC_PCM_CLK, FUNCTION_PIN, pin_dir);   /*--- CLK ---*/
    avm_gpio_ctrl( ATH_SLIC_PCM_DO,  FUNCTION_PIN, GPIO_OUTPUT_PIN);  /*--- DO ---*/
    avm_gpio_ctrl( ATH_SLIC_PCM_DI,  FUNCTION_PIN, GPIO_INPUT_PIN);   /*--- DI ---*/

	ath_reset(ATH_RESET_SLIC | ATH_RESET_MBOX);
#if defined(DEBUG_TDM_LINK)
    ath_avm_gpio_dump_registers(__func__);
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    mdelay(1);
    if(ath_reg_rd(ATH_RESET) & ATH_RESET_USB_HOST) {
        /*--- nur wenn zusaetzlich der USB_HOST aus dem Reset genommen wird, funktioniert MBOX-DMA zuverlässig ---*/
        ath_reg_wr(ATH_RESET, (ath_reg_rd(ATH_RESET) & ~(ATH_RESET_USB_HOST)));
        PRINTK("[ath_tdm]workarround: usb_host out of reset: %x %x\n", ATH_RESET, ath_reg_rd(ATH_RESET));
    }
    UNLOCK();
    }
}
/*-------------------------------------------------------------------------------------*\
 * Routine fuer Rx UND Tx !!
\*-------------------------------------------------------------------------------------*/
static void ltdm_startdma(struct _tdm_dma *DMA_Handler) {
    unsigned short *TimeSlotLoad;
    unsigned int i;

#if !defined(NDEBUG) & 0
    if(DMA_Handler->EnQueueFunction == NULL) {
        DBG_ERR(("%s: no EnQueue-Function installed!\n", __func__));
        return;
    }
    if(DMA_Handler->DeQueueFunction == NULL) {
        DBG_ERR(("%s: no DeQueue-Function installed!\n", __func__));
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if(DMA_Handler->Busy != 0) {
        return;
    }
    DMA_Handler->desc_idx = 0;
    for(i = 0; i < MAX_DMA_DESCRIPTOR; i++) {
        void *next_p = (i == (MAX_DMA_DESCRIPTOR-1)) ? DMA_Handler->dma_desc[0] : DMA_Handler->dma_desc[i+1];
        memset(DMA_Handler->dma_desc[i], 0, sizeof(struct _ath_mbox_dma_descriptor));
        TimeSlotLoad = (unsigned short *)DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
        if(TimeSlotLoad == NULL) {
            DBG_ERR(("%s: DeQueue-Function gave NULL!\n", __func__));
            return;
        }
        /*--- DMA_Handler->dma_desc[i]->bufptr           = (i & 0x1) ? (void *)MAPDMA_ADDR(TimeSlotReload) : (void *)MAPDMA_ADDR(TimeSlotLoad); ---*/
        DMA_Handler->dma_desc[i]->bufptr           = (void *)MAPDMA_ADDR(TimeSlotLoad);
        DMA_Handler->dma_desc[i]->bufptr           = DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
        DMA_Handler->dma_desc[i]->next             = next_p;
        DMA_Handler->dma_desc[i]->Ctrl.Bits.Length = DMA_Handler->DMA_BufferSize;
        DMA_Handler->dma_desc[i]->Ctrl.Bits.Size   = DMA_Handler->DMA_BufferSize;
        DMA_Handler->dma_desc[i]->Ctrl.Bits.OWN    = 1;
        /*--- DMA_Handler->dma_desc[i]->Ctrl.Bits.EOM    = 1; ---*/
    }
    DMA_Handler->Busy = 2;
    {
    LOCK();
    *DMA_Handler->descriptor       = (void *)DMA_Handler->dma_desc[0];
    DMA_Handler->control->Register = ATH_MBOX_DMA_START;
    UNLOCK();
    }
#if 0
    DBG_TRC(("%s-%s:(Busy=%u %p %p %x %x)\n", __func__, DMA_Handler == &TDMCtrl.IRQ_Handler.RxDMAHandler ? "RX" : "TX", 
                                                        DMA_Handler->Busy, TimeSlotLoad, TimeSlotReload, 
                                                       *DMA_Handler->descriptor, *TDMCtrl.IRQ_Handler.int_enable));
#if defined(DEBUG_TDM_LINK)
    for(i = 0; i < MAX_DMA_DESCRIPTOR; i++) {
        print_dma_descriptor(__func__, DMA_Handler->dma_desc[i]);
    }
    /*--- mcsptdm_debug(__func__); ---*/
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
#endif
}
/*-------------------------------------------------------------------------------------*\
 * Routine fuer Rx UND Tx !!
\*-------------------------------------------------------------------------------------*/
static void ltdm_handledma(struct _tdm_dma *DMA_Handler) {
    int dma_reoffset;
    unsigned char *TimeSlotBuffer;
    /*--- union _TDM_TransferControl StartDMA; ---*/
    unsigned int desc_idx = DMA_Handler->desc_idx;

#if !defined(NDEBUG)    
    if(DMA_Handler->EnQueueFunction == NULL) {
        DBG_ERR(("%s:no EnQueue-Function installed!\n", __func__));
        return;
    }
    if(DMA_Handler->DeQueueFunction == NULL) {
        DBG_ERR(("%s:no DeQueue-Function installed!\n", __func__));
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/    
    if(DMA_Handler->Busy == 0){
        return;
    }
    DMA_Handler->TriggerCount++;

    /*--- bei Tx: Buffer steht wieder zur Berabeitung, bei Rx: aktuellen empfangen Buffer einqueuen ---*/
    dma_reoffset = DMA_Handler->EnQueueFunction(DMA_Handler->RefData, (void *)CKSEG0ADDR(DMA_Handler->dma_desc[desc_idx]->bufptr));
    if(dma_reoffset < 0) {
        dma_reoffset = 0;
        DMA_Handler->fatalerror++;
        PRINTK("[ath_tdm]error: no slot-synchronize -> reinit dma\n"); 
    }
    if(DMA_Handler->Busy == 1){
        DMA_Handler->Busy--;
        return;
    }
    /*--- bei Tx: Buffer zum Versenden holen bei Rx: FreeBuffer holen ---*/
    TimeSlotBuffer = DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
    if(TimeSlotBuffer == NULL) {
        DMA_Handler->Busy--;
        return;
    }
#if 0
    printk("<%cxDMA %d %d>", DMA_Handler == &TDMCtrl.IRQ_Handler.RxDMAHandler ? 'R' : 'T', desc_idx, 
                             DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.OWN);
#endif
    if(DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.OWN == 1) {
        DMA_Handler->fatalerror++;
        DMA_Handler->Busy = 0;
        printk(KERN_ERR"<ERROR: OWN-Set SLIC-%cxDMA %d>", DMA_Handler == &TDMCtrl.IRQ_Handler.RxDMAHandler ? 'R' : 'T', desc_idx);
        return;
    }
    /*--- DMA_Handler->control->Register = ATH_MBOX_DMA_RESUME; ---*/
    DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.Length = DMA_Handler->DMA_BufferSize - dma_reoffset;
    DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.Size   = DMA_Handler->DMA_BufferSize - dma_reoffset;
    DMA_Handler->dma_desc[desc_idx]->bufptr        = (void *)MAPDMA_ADDR(TimeSlotBuffer);
    DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.OWN = 1;
    desc_idx++;
    if(desc_idx >= MAX_DMA_DESCRIPTOR) {
        desc_idx = 0;
    }
    DMA_Handler->desc_idx = desc_idx;

    if(DMA_Handler->dma_desc[desc_idx]->Ctrl.Bits.OWN == 0) {
        DMA_Handler->fatalerror++;
        DMA_Handler->Busy = 0;
        printk(KERN_ERR"<ERROR: SLIC-%cxDMA %d>", DMA_Handler == &TDMCtrl.IRQ_Handler.RxDMAHandler ? 'R' : 'T', desc_idx);
    }
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused)));
void *DebugHandle;
#define DBG_TDM        "act"
#define DBG_TDMSTOP    "stop"
#define DBG_TDMREG     "reg"
#define DBG_TDMLOCK    "lock"
#define DBG_SLICREG    "slic"
#define DBG_SLOT       "slot"
#define DBG_GENERALREG "greg"
#define DBG_DMADESC    "desc"
#define DBG_DMAPLL     "pll"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkpreinit(void) {
    DebugHandle = avm_DebugCallRegister("tdm_", cmdlineparse, NULL);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkpostexit(void) {
    if(DebugHandle) {
        avm_DebugCallUnRegister(DebugHandle);
        DebugHandle = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int mcsptdm_linkdmadescriptorcount(void){
    return MAX_DMA_DESCRIPTOR;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ath_reg_debug(unsigned int reg, unsigned int val, volatile unsigned int *base){
    unsigned int written;
    base += reg / sizeof(int);
    *base = val;
    written = *base;
    printk(KERN_ERR"set %p val %x -> %x\n", base, val, written);

}

#include "pcmlink_ll.h"
#include "pcmlink_main.h"
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused))) {
    static void *ll_handle;
    char *p = cmdline; 
    unsigned int reg, val = 0, i;

    if((p = strstr(cmdline, DBG_GENERALREG))) {
        p += sizeof(DBG_GENERALREG) - 1;
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        p += sizeof(DBG_TDMREG) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(reg != (unsigned int)-1) {
           if(val != (unsigned int)-1){
                unsigned int *preg = (unsigned int *)(KSEG1ADDR(0x18000000 + reg));
                *preg= val;
                printk(KERN_ERR"set %p val %x -> %x\n", preg, val, *preg);
            } else {
                unsigned int *preg = (unsigned int *)(KSEG1ADDR(0x18000000 + reg));
                printk(KERN_ERR"%p val %x\n", preg, *preg);
            }
        }
    } else if((p = strstr(cmdline, DBG_TDMREG))) {
        p += sizeof(DBG_TDMREG) - 1;
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(reg < sizeof(struct _ath_mbox_base) && (val != (unsigned int)-1)) {
            ath_reg_debug(reg, val, (volatile unsigned int *)mboxbase);
        } else {
            mcsptdm_debug("cmd");
        }
    } else if((p = strstr(cmdline, DBG_SLOT))) {
        p += sizeof(DBG_SLOT) - 1;
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        fpgadata_mask(val, reg);
    } else if((p = strstr(cmdline, DBG_SLICREG))) {
        p += sizeof(DBG_SLICREG) - 1;
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(reg < sizeof(struct _ath_slic_base) && (val != (unsigned int)-1)) {
            ath_reg_debug(reg, val, (volatile unsigned int *)slicbase);
        }
    } else if((p = strstr(cmdline, DBG_TDM))) {
        if(ll_handle == NULL) {
            ll_handle = pcmlink_ll_init(pcmlink_getlinktype());
            pcmlink_ll_activate(ll_handle);
        } else {
            pcmlink_ll_exit(ll_handle);
            ll_handle = NULL;
        }
        return;
    } else if((p = strstr(cmdline, DBG_TDMLOCK))) {
        LOCK();
        p += sizeof(DBG_TDMLOCK) - 1;
        val = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(val > 1000) val = 1000;
        mdelay(val); 
        printk(KERN_ERR"long lock %u\n", val);
        UNLOCK();
    } else if((p = strstr(cmdline, DBG_TDMSTOP))) {
        if(ll_handle) {
            pcmlink_ll_exit(ll_handle);
            ll_handle = NULL;
        }
    } else if((p = strstr(cmdline, DBG_DMAPLL))) {
        p += sizeof(DBG_DMAPLL) - 1;
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        slicbase->slic_ctrl.Bits.clk_en         = 0;
#if defined(TDM_ATH_MASTER)
        audio_pll(reg, val);
#endif/*--- #if defined(TDM_ATH_MASTER) ---*/
        slicbase->slic_ctrl.Bits.clk_en         = 1;
    } else if((p = strstr(cmdline, DBG_DMADESC))) {
        struct _tdm_ctrl *pctrl = &TDMCtrl;
        for(i = 0; i < MAX_DMA_DESCRIPTOR; i++) {
            if(pctrl->IRQ_Handler.RxDMAHandler.dma_desc[i]) {
                print_dma_descriptor("rx-dmadesc", pctrl->IRQ_Handler.RxDMAHandler.dma_desc[i]);
            }
            if(pctrl->IRQ_Handler.TxDMAHandler.dma_desc[i]) {
                print_dma_descriptor("tx-dmadesc", pctrl->IRQ_Handler.TxDMAHandler.dma_desc[i]);
            }
        }
    }
}
