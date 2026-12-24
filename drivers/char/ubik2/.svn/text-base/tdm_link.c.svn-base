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

#if defined(CONFIG_MIPS_UR8)
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 32)
#include <asm/mach-ur8/ur8.h>
#include <asm/mach-ur8/ur8_tdm.h>
#include <asm/mach-ur8/ur8int.h>
#else
#include <asm/mips-boards/ur8.h>
#include <asm/mips-boards/ur8_tdm.h>
#include <asm/mips-boards/ur8int.h>
#endif
#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_boot.h>
#include <asm/mach-ur8/hw_reset.h>
#include <asm/mach-ur8/hw_clock.h>

#define TDM_BASE        UR8_TDM_BASE
#define PHYS_TDM_BASE   CPHYSADDR(UR8_TDM_BASE)
#define TDM_INT_TXDMA   UR8INT_TDM_TxDMA
#define TDM_INT_RXDMA   UR8INT_TDM_RxDMA

#elif defined(CONFIG_ARCH_PUMA5)
#include <mach/hw_tdm.h>
#include <mach/hw_gpio.h>
#define TDM_BASE        PUMA_TDM_BASE
#define PHYS_TDM_BASE   IO_VIRT2PHY(PUMA_TDM_BASE)
#define TDM_INT_TXDMA   AVALANCHE_TDMTXDMAINT
#define TDM_INT_RXDMA   AVALANCHE_TDMRXDMAINT
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

#include <linux/pcmlink_ul.h>
#include <linux/avm_debug.h>
#include <linux/ioport.h>
#include <asm/mach_avm.h>
#define PRINTK avm_DebugPrintf
#endif/*--- #if defined(__KERNEL__) ---*/

#include "mcsptdm_link.h"
#include "mcsptdm_os.h"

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

#define STATIC static

static spinlock_t gLock;

/*--- void printirq_status(const char *func); ---*/
/*--- #define REG32_DATA(addr)                        (*(volatile Uint32 *)(IO_ADDRESS(addr))) ---*/
/*--- #define REG32_WRITE(addr, data)     REG32_DATA((addr)) = data ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource pcmlinktdm_ressource = {
    .name  = "pcmlink_tdm",
    .flags = IORESOURCE_IO | IORESOURCE_DMA | IORESOURCE_BUSY,		 
    .start = (unsigned int)PHYS_TDM_BASE,
    .end   = (unsigned int)PHYS_TDM_BASE + sizeof(struct _TDM)
};

static struct resource pcmlinktdm_gpioressource = {
    .name  = "pcmlink_tdm(func)",
    .flags = IORESOURCE_IO,		 
#if defined(CONFIG_MIPS_UR8)
    .start = GPIO_BIT_TDMRD,
    .end   = GPIO_BIT_TDMTD
#elif defined(CONFIG_ARCH_PUMA5)
    .start = GPIO_TDM_CLK,
    .end   = GPIO_TDM_RX
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
};
static struct _TDM *TDM = (struct _TDM *)TDM_BASE;


#define TDM_ELEMENTSIZE_FROMDMA(dma_elementsize) ((dma_elementsize)  == 2 ? TDM_CR_WDLEN_32BIT : \
                                                  (dma_elementsize)  == 1 ? TDM_CR_WDLEN_16BIT :  TDM_CR_WDLEN_8BIT )

/*-------------------------------------------------------------------------------------*\
 * für Rx und Tx Irq-Funktion (Funktionen sind identisch!)
\*-------------------------------------------------------------------------------------*/
struct _tdm_dmairq {
    struct _TDM_DMA *TDM_DMA;
    volatile unsigned int *TDM_DestSrcAddr;            /*--- im Rx-Fall DestAddr, Tx-Fall SrcAddr ---*/
    volatile unsigned int *TDM_DestSrcAddr_Reload;     /*--- im Rx-Fall DestAddr, Tx-Fall SrcAddr ---*/
    volatile unsigned int Busy;
    volatile unsigned int LastDMA_Addr;                  /*---- letzte Adresse für den Transfer ---*/
    volatile unsigned int LastLastDMA_Addr;              /*---- nach letzte Adresse für den Transfer ---*/
    union _TDM_DMAStatus DMAStatus;
    void   *(*DeQueueFunction)(void *ptdm_ctrl);          /*--- Rx: Alloc für Ziel, Tx: Funktion für Get-SrcBuffer ---*/ 
    int     (*EnQueueFunction)(void *ptdm_ctrl, void *p); /*--- Rx: empfangenen Buffer umqueuen, Tx: queue FreeBuffer p == NULL! ---*/
    int irq;
    unsigned int IrqId;
    unsigned int DMA_ElementNmb;                           /*--- DMA: in Elementen: beachte 8/32/16 Bit-Configuration !!! ---*/
    unsigned int DMA_ElementSize;                          /*--- DMA: 2: 32 Bit 1: 16 Bit 0: 8 Bit ---*/
    unsigned int TDM_FrameElementNmb;                     /*--- TDM: Anzahl der Elemente per Frame  ---*/
    volatile unsigned long TriggerCount;
    void *RefData;
#if !defined(NDEBUG)
    volatile unsigned int IrqCount;
    unsigned int DataLen;
#endif/*--- #if !defined(NDEBUG) ---*/
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static struct _tdm_ctrl {
    enum { noninitalized, initalized, activated} state;
    struct _tdm_dmairq TxIrqHandler;
    struct _tdm_dmairq RxIrqHandler;
    unsigned long LastTxTriggerCount;
    unsigned long LastRxTriggerCount;
    unsigned long lastjiffies;
    unsigned int (*rxtxcomplete)(void);                   /*--- Aufrufen wenn rx und tx ready   ---*/
} TDMCtrl;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC void ltdm_initdma(struct _tdm_dmairq *DMA_Handler);
STATIC void ltdm_stopdmairq(struct _tdm_dmairq *DMA_Handler);
STATIC void ltdm_dmastart(struct _tdm_dmairq *DMA_Handler);
STATIC void ltdm_dmairq(struct _tdm_dmairq *DMA_Handler);
STATIC void ltdm_reset(struct _tdm_ctrl *pctrl, unsigned int mode);

/*--------------------------------------------------------------------------------*\
 * alles in einem Irq handlen (gehe davon aus beide nahezu zeitgleich eintreffen (wuerden)
\*--------------------------------------------------------------------------------*/
static irqreturn_t ltdm_irqfunc(int irq, void *handle) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    /*--- printk("<IRQ %d>", irq); ---*/
    ltdm_dmairq(&pctrl->RxIrqHandler);
    ltdm_dmairq(&pctrl->TxIrqHandler);
    if(pctrl->rxtxcomplete) {
        pctrl->rxtxcomplete();
    }
    irq    = irq;
    handle = handle;
    return IRQ_HANDLED;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC inline void ltdm_startdmairq(struct _tdm_dmairq *DMA_Handler) {

    if(DMA_Handler->IrqId == TDM_INT_RXDMA) {
        /*--- nur ein Irq verwenden! ---*/
        return;
    }
    if(DMA_Handler->irq == 0) {
        int ret;
        if((ret = request_irq(DMA_Handler->IrqId, ltdm_irqfunc, IRQF_DISABLED,
                          DMA_Handler->IrqId == TDM_INT_TXDMA  ? "TDM_TXIRQ": "TDM_RXIRQ",
                          DMA_Handler)) < 0) {
            printk("[tdmlink]error on request_irq: %d\n", ret);
        } else {
            DMA_Handler->irq = 0x3;
        }
    } else if(DMA_Handler->irq == 1) {
        DMA_Handler->irq = 0x3;
        enable_irq(DMA_Handler->IrqId);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC inline void ltdm_exitdmairq(struct _tdm_dmairq *DMA_Handler) {
    if(DMA_Handler->irq) {
        DMA_Handler->irq = 0;
        free_irq(DMA_Handler->IrqId, DMA_Handler);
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
    register unsigned int old_fs, old_clk, sum_fs = 0, sum_clk = 0, start_cycle, cpu_takt;
#if defined(CONFIG_MIPS_UR8)
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;

    LOCK();
    G->Direction.Bits.tdmclk = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmclk    = GPIO_PIN;
    G->Direction.Bits.tdmfs  = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmfs     = GPIO_PIN;
    old_fs  = G->InputData.Bits.tdmfs;
    old_clk = G->InputData.Bits.tdmclk;

    cpu_takt = avm_get_clock(avm_clock_id_cpu) / 20;
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int Val = G->InputData.Register;
        if((Val & GPIO_MASK_TDMFS) != old_fs) {
            old_fs  = Val & GPIO_MASK_TDMFS;
            sum_fs++;
        }
        if((Val & GPIO_MASK_TDMCLK) != old_clk) {
            old_clk  = (Val & GPIO_MASK_TDMCLK);
            sum_clk++;
        }
        if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
            break;
        }
    }
    UNLOCK();
#elif defined(CONFIG_ARCH_PUMA5)
    register unsigned int cnt = 0;
    PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_CLK, PUMA_GPIO_AS_INPUT); /*--- tmd-clk ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-fs ---*/
    old_fs  = GPIO_R_IN;
    old_clk = old_fs;

    cpu_takt = avm_get_clock(avm_clock_id_cpu) / 20;
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int Val = GPIO_R_IN;
        if((Val & (1 << GPIO_TDM_FS)) != old_fs) {
            old_fs  = Val & (1 << GPIO_TDM_FS);
            sum_fs++;
        }
        if((Val & (1<< GPIO_TDM_CLK)) != old_clk) {
            old_clk  = Val & (1 << GPIO_TDM_CLK);
            sum_clk++;
        }
        if(cnt++ > 5000) {
            /*--- get_cyles() auf ARM unperfomant, deshalb nur selten abfragen ---*/
            cnt = 0;
            if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
                break;
            }
        }
    }
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
    printk(KERN_ERR"[tdmlink]TDM: FS: %d Hz CLK:%d Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2 );
    if(sum_fs  / 750 == 0)    ret  = 1;
    if(sum_clk / 180000 == 0) ret |= 2; 
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_debug(const char *prefix) {
#if defined(CONFIG_MIPS_UR8)
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_clock *C    = (struct _hw_clock *)UR8_CLOCK_BASE;

    if((R->Bits.tdm_unreset == 0) || (C->PDCR.Bits.tdmp == 1)) {
        /*--- TDM im Reset oder im Powerdown ---*/
        printk(KERN_ERR"%s error - tdm not unreset or powerdown\n", prefix ? prefix : "");
        return;
    }
#elif defined(CONFIG_ARCH_PUMA5)
    PAL_SYS_PSC_MODINFO_T info;
    if(PAL_sysPscGetModuleInfo(PSC_TDM, &info)) {
        return;
    }
    if((info.state & 0x3F) != PSC_ENABLE) {
        printk(KERN_ERR"%s error - tdm not unreset or powerdown\n", prefix ? prefix : "");
        return;
    }
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
    printk(KERN_ERR"%s\n"
            "%p TDM_SPCR         =%08x\n"
            "%p TDM_RCR_ADDR     =%08x "
            "%p TDM_XCR_ADDR     =%08x\n"
            "%p TDM_PCMCR1_ADDR  =%08x "
            "%p TDM_PCMCR2_ADDR  =%08x\n",
            prefix ? prefix : "",
            &TDM->TDM_SPCR_ADDR,
            TDM->TDM_SPCR_ADDR.Register,
            &TDM->TDM_RCR_ADDR,
            TDM->TDM_RCR_ADDR.Register,
            &TDM->TDM_XCR_ADDR,
            TDM->TDM_XCR_ADDR.Register,
            &TDM->TDM_PCMCR1,
            TDM->TDM_PCMCR1.Register,
            &TDM->TDM_PCMCR2,
            TDM->TDM_PCMCR2.Register
            );
    printk(KERN_ERR"rx-irqcount:%ld\n"
            "DMA:                       = %p (Tx) %p (Rx)\n"
            "TDM_SRCADDR                = %08x      %08x\n"
            "TDM_DESTADDR               = %08x      %08x\n"
            "TDM_TransferLength         = %08x      %08x\n"
            "TDM_TransferControl        = %08x      %08x\n"
            "TDM_SRCADDR_Reload         = %08x      %08x\n"
            "TDM_DESTADDR_Reload        = %08x      %08x\n"
            "TDM_TransferLength_Reload  = %08x      %08x\n"
            "TDM_TransferControl_Reload = %08x      %08x\n"
            "TDM_DMAStatus              = %08x      %08x\n",
            mcsptdm_linkrxirqcount(),
            &TDM->TDM_TxDMA,
            &TDM->TDM_RxDMA,
            TDM->TDM_TxDMA.TDM_SRCADDR,
            TDM->TDM_RxDMA.TDM_SRCADDR,
            TDM->TDM_TxDMA.TDM_DESTADDR,
            TDM->TDM_RxDMA.TDM_DESTADDR,
            TDM->TDM_TxDMA.TDM_TransferLength.ElementNmb,
            TDM->TDM_RxDMA.TDM_TransferLength.ElementNmb,
            TDM->TDM_TxDMA.TDM_TransferControl.Register,
            TDM->TDM_RxDMA.TDM_TransferControl.Register,
            TDM->TDM_TxDMA.TDM_SRCADDR_Reload,
            TDM->TDM_RxDMA.TDM_SRCADDR_Reload,
            TDM->TDM_TxDMA.TDM_DESTADDR_Reload,
            TDM->TDM_RxDMA.TDM_DESTADDR_Reload,
            TDM->TDM_TxDMA.TDM_TransferLength_Reload.ElementNmb,
            TDM->TDM_RxDMA.TDM_TransferLength_Reload.ElementNmb,
            TDM->TDM_TxDMA.TDM_TransferControl_Reload.Register,
            TDM->TDM_RxDMA.TDM_TransferControl_Reload.Register,
            TDM->TDM_TxDMA.TDM_DMAStatus.Register,
            TDM->TDM_RxDMA.TDM_DMAStatus.Register);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int mcsptdm_linkdmadescriptorcount(void){
    return 2;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkinit(struct _mcsptdm_definitions *def){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    struct _tdm_dmairq *DMA_Handler;

    if(pctrl->state != noninitalized) {
        return 1;
    }
    LOCK_INIT();
    memset(&TDMCtrl, 0, sizeof(TDMCtrl));
    if(def == NULL) {
        return 1;
    }
    if(request_resource(&iomem_resource, &pcmlinktdm_ressource)) {
        printk(KERN_ERR"[mcsptdm_linkinit]ERROR: resource not available\n");  
        return 1;
    }
    if(request_resource(&gpio_resource, &pcmlinktdm_gpioressource)) {
        printk(KERN_ERR"[mcsptdm_linkinit]ERROR: resource gpio %u-%u not available\n", (unsigned int)pcmlinktdm_gpioressource.start, (unsigned int)pcmlinktdm_gpioressource.end);  
        release_resource(&pcmlinktdm_ressource);
        return 1;
    }
    /*--- Tx-DMA-Handler initialisieren ---*/
    DMA_Handler = &pctrl->TxIrqHandler;
    DMA_Handler->RefData                   = def->RefData;
    DMA_Handler->TDM_DMA                   = &TDM->TDM_TxDMA;
    DMA_Handler->TDM_DestSrcAddr           = &TDM->TDM_TxDMA.TDM_SRCADDR;        /*--- Tx-Fall SrcAddr ---*/
    DMA_Handler->TDM_DestSrcAddr_Reload    = &TDM->TDM_TxDMA.TDM_SRCADDR_Reload; /*--- Tx-Fall SrcAddr ---*/
    DMA_Handler->DMA_ElementNmb            = def->DMA_ElementNumber;            /*--- in Elementen: beachte 8/32/16 Bit-Configuration !!! ---*/
    DMA_Handler->TDM_FrameElementNmb       = def->FrameElementNmb;  
    DMA_Handler->DMA_ElementSize           = def->DMA_ElementSize;               /*--- 1: 32 Bit 1 16 Bit 0: 8 Bit ---*/
    DMA_Handler->Busy                      = 0;
    DMA_Handler->DMAStatus.Register        = 0;
    DMA_Handler->DeQueueFunction           = def->GetTxDMA;
    DMA_Handler->EnQueueFunction           = def->FreeTxDMA;           
    DMA_Handler->irq                       = 0; 
    DMA_Handler->IrqId                     = TDM_INT_TXDMA; 
    DMA_Handler->LastDMA_Addr              = 0;
    DMA_Handler->LastLastDMA_Addr          = 0;
    DMA_Handler->TDM_DMA->TDM_TransferControl.Register = 0;
#if !defined(NDEBUG)
    DMA_Handler->DataLen                   = 0;
#endif/*--- #if !defined(NDEBUG) ---*/
    /*--- Rx-DMA-Handler initialisieren ---*/
    DMA_Handler = &pctrl->RxIrqHandler;
    DMA_Handler->RefData                   = def->RefData;
    DMA_Handler->TDM_DMA                   = &TDM->TDM_RxDMA;
    DMA_Handler->TDM_DestSrcAddr           = &TDM->TDM_RxDMA.TDM_DESTADDR;        /*--- Rx-Fall DestAddr ---*/
    DMA_Handler->TDM_DestSrcAddr_Reload    = &TDM->TDM_RxDMA.TDM_DESTADDR_Reload; /*--- Rx-Fall DestAddr ---*/
    DMA_Handler->DMA_ElementNmb            = def->DMA_ElementNumber;             /*--- in Elementen: beachte 8/32/16 Bit-Configuration !!! ---*/
    DMA_Handler->DMA_ElementSize           = def->DMA_ElementSize;                /*--- 2: 32 Bit 1 16 Bit 0: 8 Bit ---*/
    DMA_Handler->TDM_FrameElementNmb       = def->FrameElementNmb;  
    DMA_Handler->Busy                      = 0;
    DMA_Handler->DMAStatus.Register        = 0;
    DMA_Handler->DeQueueFunction           = def->AllocRxDMA;
    DMA_Handler->EnQueueFunction           = def->PutRxDMA;           
    DMA_Handler->irq                       = 0; 
    DMA_Handler->IrqId                     = TDM_INT_RXDMA; 
    DMA_Handler->LastDMA_Addr              = 0;
    DMA_Handler->LastLastDMA_Addr          = 0;
    DMA_Handler->TDM_DMA->TDM_TransferControl.Register = 0;
#if !defined(NDEBUG)
    DMA_Handler->DataLen                   = 0;
#endif/*--- #if !defined(NDEBUG) ---*/
    ltdm_reset(pctrl, 0);
    ltdm_initdma(&pctrl->RxIrqHandler);
    ltdm_initdma(&pctrl->TxIrqHandler);
    pctrl->state = initalized;
    DBG_TRC(("tdm_linkinit: -------------- %p, %p\n", &TDM->TDM_TxDMA.TDM_SRCADDR, &TDM->TDM_RxDMA.TDM_DESTADDR));        /*--- Tx-Fall SrcAddr ---*/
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
    ltdm_reset(pctrl, 1);
    pctrl->rxtxcomplete = rxtxcomplete;
    /*--- printirq_status(__func__); ---*/
    /*--- printk("%s INTC-Set %x INTC-Clear %x NMI %x INTC-Mask %x\n", __func__, REG32_DATA(0x08612300), REG32_DATA(0x08612304), REG32_DATA(0x08612308), REG32_DATA(0x0861230C)); ---*/
    ltdm_startdmairq(&pctrl->RxIrqHandler);
    ltdm_startdmairq(&pctrl->TxIrqHandler);
    /*--- printirq_status(__func__); ---*/
    ltdm_dmastart(&pctrl->RxIrqHandler);
    udelay(1000);
    ltdm_dmastart(&pctrl->TxIrqHandler);
    UNLOCK();
    }
    pctrl->state = activated;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkentercritical(void) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state == noninitalized) {
        return;
    }
    {
    LOCK();
    if(pctrl->TxIrqHandler.irq & 0x3) {
        pctrl->TxIrqHandler.irq = 0x1;
        disable_irq(pctrl->TxIrqHandler.IrqId);
    }
    if(pctrl->RxIrqHandler.irq & 0x3) {
        pctrl->RxIrqHandler.irq = 0x1;
        disable_irq(pctrl->RxIrqHandler.IrqId);
    }
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkleavecritical(void) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state == noninitalized) {
        return;
    }
    {
    LOCK();
    if((pctrl->TxIrqHandler.irq & 0x1) && !(pctrl->TxIrqHandler.irq & 0x2)) {
        pctrl->TxIrqHandler.irq = 0x3;
        enable_irq(pctrl->TxIrqHandler.IrqId);
    }
    if((pctrl->RxIrqHandler.irq & 0x1) && !(pctrl->RxIrqHandler.irq & 0x2)) {
        pctrl->RxIrqHandler.irq = 0x3;
        enable_irq(pctrl->RxIrqHandler.IrqId);
    }
    UNLOCK();
    }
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
    ltdm_stopdmairq(&pctrl->TxIrqHandler);
    ltdm_stopdmairq(&pctrl->RxIrqHandler);
    ltdm_reset(pctrl, 0);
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
    ltdm_stopdmairq(&pctrl->TxIrqHandler);
    ltdm_stopdmairq(&pctrl->RxIrqHandler);
    ltdm_reset(pctrl, 0);
    ltdm_exitdmairq(&pctrl->TxIrqHandler);
    ltdm_exitdmairq(&pctrl->RxIrqHandler);
    pctrl->state = noninitalized;
    release_resource(&pcmlinktdm_ressource);
    release_resource(&pcmlinktdm_gpioressource);
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long mcsptdm_linkrxirqcount(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    return pctrl->RxIrqHandler.TriggerCount;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkrxirqcountreset(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    pctrl->RxIrqHandler.TriggerCount = 0;
}
/*--------------------------------------------------------------------------------*\
 * Return 0: alles laeuft 
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkpoll(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    int ret = 0;

    if(pctrl->state == activated) {
        if(TIME_DIFF(jiffies, pctrl->lastjiffies) > 5 * HZ / 100) {
            if(pctrl->LastTxTriggerCount == pctrl->TxIrqHandler.TriggerCount) {
                /*--- Achtung! Es gibt Boxen, da bleibt der MSCDMA einfach so stehen!  ---*/
                /*--- if(pctrl->TxIrqHandler.TDM_DMA->TDM_DMAStatus.Bits.DMA_Busy == 0) { ---*/
                /*---     DBG_ERR(("mcsptdm_linkpoll:fatal tx-Busy == 0 !!!\n")); ---*/
                    ret = 1;
                /*--- } ---*/
            } else {
                pctrl->LastTxTriggerCount = pctrl->TxIrqHandler.TriggerCount;
            }
            if(pctrl->LastRxTriggerCount == pctrl->RxIrqHandler.TriggerCount) {
                /*--- if(pctrl->RxIrqHandler.TDM_DMA->TDM_DMAStatus.Bits.DMA_Busy == 0) { ---*/
                /*---     DBG_ERR(("mcsptdm_linkpoll:fatal rx-Busy == 0 !!!\n")); ---*/
                    ret = 1;
                /*--- } ---*/
            } else {
                pctrl->LastRxTriggerCount = pctrl->RxIrqHandler.TriggerCount;
            }
            pctrl->lastjiffies = jiffies;
        }
    }
    return ret;
}
/*--------------------------------------------------------------------------------*\
 * Umsetzen des TDM-Tx fuer Suspend/Resume-Mechanismus
\*--------------------------------------------------------------------------------*/
void mcsptdm_linksupendresume(unsigned int resume){
#if defined(CONFIG_MIPS_UR8)
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;
    LOCK();
    if(resume) {
        G->Enable.Bits.tdmtd     = FUNCTION_PIN;
    } else {
        G->OutputData.Register |= GPIO_MASK_TDMTD;
        G->Enable.Bits.tdmtd    = GPIO_PIN;
    }
    UNLOCK();
#else/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    resume = resume;
#endif/*--- #elif ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/
}
/*-------------------------------------------------------------------------------------*\
 * Lokale Funktionen
\*-------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC void ltdm_initdma(struct _tdm_dmairq *DMA_Handler) {

    DMA_Handler->TDM_DMA->TDM_TransferControl.Register        = 0; 
    DMA_Handler->TDM_DMA->TDM_TransferControl_Reload.Register = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
STATIC void ltdm_stopdmairq(struct _tdm_dmairq *DMA_Handler){
    DMA_Handler->TDM_DMA->TDM_TransferControl.Register            =  0;
    DMA_Handler->TDM_DMA->TDM_TransferControl_Reload.Register     =  0;
    if(DMA_Handler->irq & !(DMA_Handler->irq & 0x2)) {
        DMA_Handler->irq = 0x1;
        disable_irq(DMA_Handler->IrqId);
    }
    DMA_Handler->Busy         = 0;
    DMA_Handler->TriggerCount = 0;
}
/*--------------------------------------------------------------------------------*\
 * TDM reseten und initialisieren
 * mode 0: nur tdm-Einheit in den Powerdownmode 
\*--------------------------------------------------------------------------------*/
STATIC void ltdm_reset(struct _tdm_ctrl *pctrl, unsigned int mode){
#if defined(CONFIG_MIPS_UR8)
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;
    struct _hw_boot *BOOT           = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_clock *C    = (struct _hw_clock *)UR8_CLOCK_BASE;
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    DBG_TRC(("ltdm_reset(State=%u) mode=%u\n", pctrl->state, mode));
    {
    LOCK();
    if(mode == 0) {
#if defined(CONFIG_MIPS_UR8)
        R->Bits.tdm_unreset = 0;
#elif defined(CONFIG_ARCH_PUMA5)/*--- #if defined(CONFIG_MIPS_UR8) ---*/
       PAL_sysPscSetModuleState(PSC_TDM, PSC_DISABLE);
       PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_OFF); /*--- tmd-clk ---*/
       PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_OFF); /*--- tmd-fs ---*/
       PUMA_GPIO_ENABLE(GPIO_TDM_RX, PUMA_GPIO_OFF); /*--- tmd-rx ---*/
#endif/*--- #elif defined(CONFIG_ARCH_PUMA5) ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/
        UNLOCK();
        return;
    }
    /*--- PINs konfigurieren ---*/
#if defined(CONFIG_MIPS_UR8)
    G->Direction.Bits.tdmrd  = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmrd     = FUNCTION_PIN;
    G->Direction.Bits.tdmtd  = GPIO_OUTPUT_PIN;
    G->Enable.Bits.tdmtd     = FUNCTION_PIN;
    G->Direction.Bits.tdmclk = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmclk    = FUNCTION_PIN;
    G->Direction.Bits.tdmfs  = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmfs     = FUNCTION_PIN;

    /*--- BOOT->SBRM_Prio.Bits.prio_level  = 1;  ---*//*--- Prio des MCDMA-setzen ---*/   
    /*--- DBG_ERR(("ltdm_reset SBRM %p %p *%p=%x\n", &BOOT->tdmselreg, &BOOT->CPPI_Prio.Register, &BOOT->SBRM_Prio.Register, BOOT->SBRM_Prio.Register)); ---*/

    R->Bits.tdm_unreset  = 1;  /*--- TDM aus dem Reset ---*/
    C->PDCR.Bits.tdmp    = 0;  /*--- Powerdown off ---*/
    BOOT->tdmselreg      = 1;  /*--- TDM statt MCSP ---*/   
#elif defined(CONFIG_ARCH_PUMA5)
    PAL_sysPscSetModuleState(PSC_TDM, PSC_ENABLE);

    /*--- printk("tdm1 %x %x\n", GPIO_R_EN, GPIO_R_AUX_EN); ---*/

    PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_CLK, PUMA_GPIO_AS_INPUT); /*--- tmd-clk ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-fs ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-rx ---*/
    /*--- printk("tdm2 %x %x\n", GPIO_R_EN, GPIO_R_AUX_EN); ---*/
#endif/*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/

#if 0
    DBG_TRC(("TDM_SEL %p: %08x "
            "RESET_PRCR %p: %08x "
            "PDCR %p: %08x\n",
            &BOOT->tdmselreg, BOOT->tdmselreg,
            &R->Reg, R->Reg,
            &C->PDCR.Register, C->PDCR.Register));
#endif
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug("reset pre");
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    mdelay(1);
    
    TDM->TDM_PCMCR2.Register =  \
                                          TDM_PCMCR2_PSEL_EXTERNAL |     
                                          TDM_PCMCR2_CDIR_EXTERNAL |      
                                          TDM_PCMCR2_FDIR_EXTERNAL |
                                           0;
    TDM->TDM_XCR_ADDR.Register  =       \
                                         _TDM_CR_MUSTBE_ONE |
                                         ((pctrl->TxIrqHandler.TDM_FrameElementNmb - 1)                << _TDM_CR_FLEN_SHIFT) | /*--- x words per frame phase 1 ---*/  
                                         (TDM_ELEMENTSIZE_FROMDMA(pctrl->TxIrqHandler.DMA_ElementSize) << _TDM_CR_WDLEN_SHIFT) | /*--- 16 Bit per frame phase 1 ---*/    
                                         0;
    TDM->TDM_RCR_ADDR.Register  =       \
                                         _TDM_CR_MUSTBE_ONE |
                                         ((pctrl->RxIrqHandler.TDM_FrameElementNmb - 1)                << _TDM_CR_FLEN_SHIFT) | /*--- x words per frame phase 1 ---*/  
                                         (TDM_ELEMENTSIZE_FROMDMA(pctrl->RxIrqHandler.DMA_ElementSize) << _TDM_CR_WDLEN_SHIFT) | /*--- 16 Bit per frame phase 1 ---*/    
                                         0;
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug("reset post");
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    UNLOCK();
    }
}
/*-------------------------------------------------------------------------------------*\
 * Routine fuer Rx UND Tx !!
\*-------------------------------------------------------------------------------------*/
STATIC void ltdm_dmastart(struct _tdm_dmairq *DMA_Handler) {
    unsigned short *TimeSlotLoad;
    unsigned short *TimeSlotReload;
    union _TDM_TransferControl StartDMA;
    unsigned int TDM_SPCRMode = 0;
#if 0
    if(DMA_Handler->irq == 0) {
        DBG_ERR(("ltdm_dmastart: no Handle installed\n"));
        return;
    }
#endif
#if !defined(NDEBUG) & 0
    if(DMA_Handler->EnQueueFunction == NULL) {
        DBG_ERR(("ltdm_dmastart: no EnQueue-Function installed!\n"));
        return;
    }
    if(DMA_Handler->DeQueueFunction == NULL) {
        DBG_ERR(("ltdm_dmastart: no DeQueue-Function installed!\n"));
        return;
    }
    if(DMA_Handler->DataLen) {  
        DBG_TRC(("ltdm_dmastart: Last Bytes (en block): %u\n", DMA_Handler->DataLen));
        DMA_Handler->DataLen  = 0;
    }
#endif/*--- #if !defined(NDEBUG) ---*/
    if(DMA_Handler->Busy != 0) {
        return;
    }
    TimeSlotLoad = (unsigned short *)DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
    if(TimeSlotLoad == NULL) {
        return;
    }
    StartDMA.Register         = 0;
    StartDMA.Bits.DMAStart    = 1;
    /*--- StartDMA.Bits.IrqOnError    = 1; ---*/
    StartDMA.Bits.ElementSize = DMA_Handler->DMA_ElementSize;
    DMA_Handler->Busy++;
    TimeSlotReload = (unsigned short *)DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
    if(TimeSlotReload != NULL) {
         DMA_Handler->Busy++;
        *DMA_Handler->TDM_DestSrcAddr_Reload                        = MAPDMA_ADDR(TimeSlotReload);
         DMA_Handler->TDM_DMA->TDM_TransferLength_Reload.ElementNmb = DMA_Handler->DMA_ElementNmb;
    }
    DBG_TRC(("ltdm_dmastart-%s %p %p\n", DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_TxDMA.TDM_SRCADDR ? "Tx" : "Rx", TimeSlotLoad, TimeSlotReload));
    {
    LOCK();
    if(DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_TxDMA.TDM_SRCADDR) {
        /*--- bei Tx MUSS unbedingt ZUERST das Load-Register gesetzt werden ---*/ 
        TDM_SPCRMode = (TDM_SPCR_XRST_NO   << _TDM_SPCR_XRST_SHIFT); 
       *DMA_Handler->TDM_DestSrcAddr                        = MAPDMA_ADDR(TimeSlotLoad);
        DMA_Handler->TDM_DMA->TDM_TransferLength.ElementNmb = DMA_Handler->DMA_ElementNmb;
        DMA_Handler->TDM_DMA->TDM_TransferControl.Register  = StartDMA.Register;
        DBG_TRC(("ltdm_dmastart-tx:ElementNmb=%u %x %x\n", DMA_Handler->DMA_ElementNmb,  *DMA_Handler->TDM_DestSrcAddr, *DMA_Handler->TDM_DestSrcAddr_Reload));
    }
    if(TimeSlotReload != NULL) {
        DMA_Handler->TDM_DMA->TDM_TransferControl_Reload.Register = StartDMA.Register;
    }
    if(DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_RxDMA.TDM_DESTADDR) {
        /*--- bei Rx MUSS unbedingt ZUERST das Reload-Register gesetzt werden ---*/ 
        /*--- sonst 4 Wörter im DMA-Buffer - warum ist ein Rätsel !!! ---*/
        TDM_SPCRMode = (TDM_SPCR_RRST_NO   << _TDM_SPCR_RRST_SHIFT); 
       *DMA_Handler->TDM_DestSrcAddr                        = MAPDMA_ADDR(TimeSlotLoad);
        DMA_Handler->TDM_DMA->TDM_TransferLength.ElementNmb = DMA_Handler->DMA_ElementNmb;
        DMA_Handler->TDM_DMA->TDM_TransferControl.Register  = StartDMA.Register;

        DBG_TRC(("ltdm_dmastart-rx:ElementNmb=%u %x %x\n", DMA_Handler->DMA_ElementNmb,  *DMA_Handler->TDM_DestSrcAddr, *DMA_Handler->TDM_DestSrcAddr_Reload));
    }
    DMA_Handler->LastDMA_Addr     = (unsigned int)TimeSlotLoad;
    DMA_Handler->LastLastDMA_Addr = (unsigned int)TimeSlotReload;

    /*--- DMA Buffer gesetzt - jetzt TDM anschalten ---*/
    TDM->TDM_SPCR_ADDR.Register  |= TDM_SPCRMode; 
    DMA_Handler->DMAStatus.Register = DMA_Handler->TDM_DMA->TDM_DMAStatus.Register;
    UNLOCK();
    }
    /*--- DBG_TRC(("ltdm_dmastart:(Busy=%u %p %p)\n", DMA_Handler->Busy, TimeSlotLoad, TimeSlotReload))); ---*/
#if 1
    DBG_TRC(("ltdm_dmastart: %x -> SPCR=%x Error=%u TransferCount=%u Busy=%u Status=%x Control=%x\n", TDM_SPCRMode,
                                                                   TDM->TDM_SPCR_ADDR.Register,
                                                                   DMA_Handler->DMAStatus.Bits.RxTxError,
                                                                   DMA_Handler->DMAStatus.Bits.TransferCount,
                                                                   DMA_Handler->DMAStatus.Bits.DMA_Busy,
                                                                   DMA_Handler->DMAStatus.Register,
                                                                   DMA_Handler->TDM_DMA->TDM_TransferControl.Register
            ));
#endif 
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug("after dmastart");
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
}
/*-------------------------------------------------------------------------------------*\
 * Routine fuer Rx UND Tx !!
\*-------------------------------------------------------------------------------------*/
STATIC void  ltdm_dmairq(struct _tdm_dmairq *DMA_Handler) {
    unsigned char *TimeSlotBuffer;
    union _TDM_TransferControl StartDMA;
    int dma_reoffset;

    DMA_Handler->TriggerCount++;
#if !defined(NDEBUG)    
    DMA_Handler->IrqCount++; 
    if(DMA_Handler->EnQueueFunction == NULL) {
        DBG_ERR(("ltdm_dmairq:no EnQueue-Function installed!\n"));
        return;
    }
    if(DMA_Handler->DeQueueFunction == NULL) {
        DBG_ERR(("ltdm_dmairq:no DeQueue-Function installed!\n"));
        return;
    }
#endif/*--- #if !defined(NDEBUG) ---*/    
    DMA_Handler->DMAStatus.Register = DMA_Handler->TDM_DMA->TDM_DMAStatus.Register;

    /*--- DBG_TRC(("ltdm_dmairq: Status=%x Busy=%u!!!\n", DMA_Handler->DMAStatus.Register, DMA_Handler->Busy)); ---*/
    if(DMA_Handler->DMAStatus.Bits.RxTxError) {
        DBG_TRC(("ltdm_dmairq -Error %s Status=%x !!!\n", DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_TxDMA.TDM_SRCADDR ? "Tx" : "Rx", DMA_Handler->DMAStatus.Register));
    }
    if(DMA_Handler->Busy == 0){
        LOCK();
        if(DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_TxDMA.TDM_SRCADDR) {
            /*--- McBSP Tx aus damit keine Schrottdaten versendet werden ---*/
            TDM->TDM_SPCR_ADDR.Register  &= ~(TDM_SPCR_XRST_NO << _TDM_SPCR_XRST_SHIFT);
        } else {
            /*--- McBSP Rx aus damit keine Schrottdaten empfangen werden ---*/
            TDM->TDM_SPCR_ADDR.Register  &= ~(TDM_SPCR_RRST_NO << _TDM_SPCR_RRST_SHIFT);
        }
        UNLOCK();
        DBG_ERR(("ltdm_dmairq-%s Busy==0 !!! Status=%x !!!\n", DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_TxDMA.TDM_SRCADDR ? "Tx" : "Rx", DMA_Handler->DMAStatus.Register));
        return;
    }
    /*--- bei Tx: Buffer steht wieder zur Berabeitung, bei Rx: aktuellen empfangen Buffer einqueuen ---*/
    dma_reoffset = DMA_Handler->EnQueueFunction(DMA_Handler->RefData, (void *)DMA_Handler->LastDMA_Addr);
    DMA_Handler->LastDMA_Addr     = DMA_Handler->LastLastDMA_Addr;
    DMA_Handler->LastLastDMA_Addr = 0;

    if(DMA_Handler->Busy == 1){
        /*--- es darf nur Reload aufgesetzt werden !!!!! ---*/
        DBG_ERR(("ltdm_dmairq-%s error Busy==1 !!! Status=%x !!!\n", DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_RxDMA.TDM_SRCADDR ? "Tx" : "Rx", DMA_Handler->DMAStatus.Register));
        DMA_Handler->Busy--;
        return;
    }
    /*--- bei Tx: Buffer zum Versenden holen und in LastTxDMA einqueuen, bei Rx: FreeBuffer holen ---*/
    TimeSlotBuffer = DMA_Handler->DeQueueFunction(DMA_Handler->RefData);
    if(TimeSlotBuffer == NULL) {
        DMA_Handler->Busy--;
        /*--- if(DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_RxDMA->TDM_DESTADDR) { ---*/
            DBG_ERR(("ltdm_dmairq: no buffer for rx !!!\n"));
        /*--- } ---*/
        return;
    }
    /*--- DBG_TRC(("ltdm_dmairq: %s %x %x %x\n", TimeSlotBuffer, DMA_Handler->TDM_DestSrcAddr == &TDM->TDM_RxDMA->TDM_SRCADDR ? "Tx" : "Rx", SrcAddr[0], SrcAddr[1], SrcAddr[2])); ---*/

    if(DMA_Handler->LastDMA_Addr == 0) {
        DBG_ERR(("ltdm_dmairq:fatal error! LastDMA_Addr == 0 !!!\n"));
    }
    DMA_Handler->LastLastDMA_Addr = (unsigned int)TimeSlotBuffer;

    *DMA_Handler->TDM_DestSrcAddr_Reload                           = MAPDMA_ADDR(TimeSlotBuffer);
    DMA_Handler->TDM_DMA->TDM_TransferLength_Reload.ElementNmb     = DMA_Handler->DMA_ElementNmb - dma_reoffset; /*--- falls Slotfehler: weniger Elemente aufsetzen ---*/
    StartDMA.Register         = 0;
    StartDMA.Bits.DMAStart    = 1;
    /*--- StartDMA.Bits.IrqOnError    = 1; ---*/
    StartDMA.Bits.ElementSize = DMA_Handler->DMA_ElementSize;
    DMA_Handler->TDM_DMA->TDM_TransferControl_Reload.Register = StartDMA.Register;
}
