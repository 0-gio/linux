/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/ioport.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <ifx_gpio.h>
#include <ifx_clk.h>
#include <ifxmips_tdm.h>
#include <common_routines.h>

#include <linux/avm_debug.h>


#include "mcsptdm_link.h"
#include "mcsptdm_os.h"
#include "pcmlink_main.h"

/*--- #define DEBUG_TDM_LINK ---*/
/*--- #define DEBUG_TDM_VIOLATION ---*/

#if defined(DEBUG_TDM_LINK)
#define DBG_TRC(args...)  avm_DebugPrintf(args)
#else/*--- #if defined(DEBUG_TDM_LINK) ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #if defined(DEBUG_TDM_LINK) ---*/
#define DBG_ERR(args...)  printk(args)


static spinlock_t gLock;

#define IFX_PMU                                 (KSEG1 | 0x1F102000)

/* PMU Power down Control Register */
#define IFX_PMU_PWDCR                           ((volatile u32*)(IFX_PMU + 0x001C))
/* PMU Status Register */
#define IFX_PMU_SR                              ((volatile u32*)(IFX_PMU + 0x0020))

#define IFX_PMU_TDM_SHIFT                       25

#define PCM_FRAMEIRQ_CPU 0
#define PCM_IRQ_CPU 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _frameirqcpy {
    volatile unsigned int *ppcmbusdata;
    unsigned short *pcmpos;
    unsigned short  fs_element_nmb;             /*--- TDM: Anzahl der Elemente per Frame  ---*/
    volatile unsigned short busy;               /*--- busy ---*/
    unsigned short *startpcmpos;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _frameirq {
    struct _frameirqcpy cpy[2]; /*--- load und reload buffer ---*/
    int frameirq;
    int irq;
    volatile int reload_index;
    volatile unsigned int ready;
    unsigned int violcnt;
#if defined(DEBUG_TDM_VIOLATION)
    unsigned long violation;
    unsigned long maxlatency;
    unsigned long lastcycle;
#endif/*--- #if defined(DEBUG_TDM_VIOLATION) ---*/
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static struct _tdm_ctrl {
    enum { noninitalized, initalized, activated} state;
    unsigned int (*rxtxcomplete)(void);                      /*--- Aufrufen wenn rx und tx ready   ---*/
    unsigned int TDM_FrameElementNmb;                        /*--- TDM: Anzahl der Elemente per Frame  ---*/
    unsigned int ElementNmb;                                 /*--- in Elementen ---*/
    unsigned int ElementSize;                                /*--- 1: 16 Bit 0: 8 Bit ---*/
    unsigned int IrqId;                                      /*--- 8 msec-Irq ---*/
    volatile int irq;
    volatile unsigned long TriggerCount;
    void   *(*RxDeQueueFunction)(void *ptdm_ctrl);          /*--- Rx: Alloc für Ziel, Tx: Funktion für Get-SrcBuffer ---*/ 
    int     (*RxEnQueueFunction)(void *ptdm_ctrl, void *p); /*--- Rx: empfangenen Buffer umqueuen, Tx: queue FreeBuffer p == NULL! ---*/
    void   *(*TxDeQueueFunction)(void *ptdm_ctrl);          /*--- Rx: Alloc für Ziel, Tx: Funktion für Get-SrcBuffer ---*/ 
    int     (*TxEnQueueFunction)(void *ptdm_ctrl, void *p); /*--- Rx: empfangenen Buffer umqueuen, Tx: queue FreeBuffer p == NULL! ---*/
    struct _frameirq frametxirq;
    struct _frameirq framerxirq;
    unsigned int maxlatency;
    void *RefData;
    spinlock_t lock;
} TDMCtrl;

#if defined(PCMLINK_FRAME_IRQ)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource pcmlinktdm_ressource = {
    .name  = "pcmlink_tdm",
    .flags = IORESOURCE_IO | IORESOURCE_DMA | IORESOURCE_BUSY,		 
    .start = (unsigned int)CPHYSADDR(TDM_BASE_ADDR),
    .end   = (unsigned int)CPHYSADDR(TDM_BASE_ADDR) + sizeof(struct _tdm_interface)
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/

static void ltdm_reset(struct _tdm_ctrl *pctrl, unsigned int mode);

/*--------------------------------------------------------------------------------*\
 * 8 msec Irq mit "eingebetteten" Frame-Irq
\*--------------------------------------------------------------------------------*/
static unsigned int ltdm_startirq(struct _tdm_ctrl *pctrl);
static void ltdm_stopirq(struct _tdm_ctrl *pctrl);
static void ltdm_exitirq(struct _tdm_ctrl *pctrl);
static unsigned int ltdm_initirq(struct _tdm_ctrl *pctrl);
#endif/*--- #if defined(PCMLINK_FRAME_IRQ) ---*/

/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom TDM-Interface
 * ret 0: ok
 * ret 1: TDM-Framsync fehlt (veroderbar)
 * ret 2: TDM-Clock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((unsigned long )(act) - (unsigned long)(old)) 
unsigned int mcsptdm_checkhw(void) {
    unsigned int ret = 0;
    register unsigned int old_fs, old_clk, sum_fs = 0, sum_clk = 0;
    register unsigned long start_cycle, cpu_takt;
    LOCK();
    
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_register(IFX_GPIO_MODULE_PCMLINK);

#define GPIO_TDM_FS_PIN   (1 << 0)
#define GPIO_TDM_CLK_PIN (1 << 8)

    ifx_gpio_altsel0_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_altsel1_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_dir_in_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);

    ifx_gpio_altsel0_set(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_altsel1_clear(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_dir_in_set(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);

    old_fs  = IFX_REG_R32(IFX_GPIO_P0_IN);
    old_clk = IFX_REG_R32(IFX_GPIO_P2_IN);

    cpu_takt    = ifx_get_cpu_hz() / 20;
    start_cycle = get_cycles();
    udelay(1);
    if((start_cycle == 0) && (get_cycles() == 0)){
        UNLOCK();
        printk("warning: get_cycles() not implemented\n");
        return 0;
    }
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int FsVal, ClkVal;
        FsVal  = IFX_REG_R32(IFX_GPIO_P0_IN);
        ClkVal = IFX_REG_R32(IFX_GPIO_P2_IN);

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
    UNLOCK();
    printk("[piglet]TDM: FS: %u Hz CLK: %u toggles\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2);
    if(sum_fs  / 750 == 0)    ret  = 1;
    if(sum_clk / (180000 / 4) == 0) ret |= 2; 
    return ret;
}

#define SYNC_PRINTK  printk
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_debug(const char *prefix) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
    int i;
    if(prefix) {
        if(pctrl->maxlatency) {
            SYNC_PRINTK("%s: rx-tx-fs-latency %ld us\n", prefix, CLK_TO_USEC(pctrl->maxlatency));
        } else {
            SYNC_PRINTK("%s\n", prefix);
        }
    }
    pctrl->maxlatency = 0;
#if defined(DEBUG_TDM_VIOLATION)
    {
    struct _frameirq *pfirq;
    pfirq = &pctrl->frametxirq;
    SYNC_PRINTK("TxFrame-TimeViolations %ld Tx-Frame-MaxLatency %ld us\n", pfirq->violation, CLK_TO_USEC(pfirq->maxlatency));
    pfirq->violation = pfirq->maxlatency = 0;
    pfirq = &pctrl->framerxirq;
    SYNC_PRINTK("RxFrame-TimeViolations %ld Rx-Frame-MaxLatency %ld us\n", pfirq->violation, CLK_TO_USEC(pfirq->maxlatency));
    pfirq->violation = pfirq->maxlatency = 0;
    }
#endif/*--- #if defined(DEBUG_TDM_VIOLATION) ---*/
    if(pctrl->framerxirq.violcnt | pctrl->frametxirq.violcnt) {
        SYNC_PRINTK("XDU %d OVR %d\n", pctrl->frametxirq.violcnt, pctrl->framerxirq.violcnt);
        pctrl->framerxirq.violcnt = pctrl->frametxirq.violcnt = 0;
    }
    SYNC_PRINTK("%p:PCM_CTRLR %08x %p:PCM_CTRLX %08x\n" 
           "%p:PCM_STATR %08x %p:PCM_STATX %08x\n" 
           "%p:PCM_FREQ(0x%x) %s DCL: %d\n" 
           "%p:PCM_CFG(%08x) %s DS=%x PCMXO=%x DCK=%x XS=%x RS=%x ND=%x SF=%x PCMRO=%x\n" 
           "%p:PCM_EN   %04x %p:PCM_TEST   %04x\n" 
           "%p:PCM_MODE %04x %p:PCM_STAT %08x\n",
            &TDMReg->pcm_ctrlr, TDMReg->pcm_ctrlr, &TDMReg->pcm_ctrlx, TDMReg->pcm_ctrlx,
            &TDMReg->pcm_statr, TDMReg->pcm_statr, &TDMReg->pcm_statx, TDMReg->pcm_statx,
            &TDMReg->pcm_freq.Register, TDMReg->pcm_freq.Register, TDMReg->pcm_freq.Bits.freq_en ? "en" : "dis", (TDMReg->pcm_freq.Bits.dcl_freq & 0x1F),
            &TDMReg->pcm_cfg, TDMReg->pcm_cfg.Register,
            TDMReg->pcm_cfg.Bits.en ? "en" : "dis", TDMReg->pcm_cfg.Bits.ds,
            TDMReg->pcm_cfg.Bits.pcmxo, TDMReg->pcm_cfg.Bits.dck,
            TDMReg->pcm_cfg.Bits.xs, TDMReg->pcm_cfg.Bits.rs,
            TDMReg->pcm_cfg.Bits.nd, TDMReg->pcm_cfg.Bits.sf,
            TDMReg->pcm_cfg.Bits.pcmro,
            &TDMReg->pcm_en,   TDMReg->pcm_en,
            &TDMReg->pcm_test, TDMReg->pcm_test,
            &TDMReg->pcm_mode, TDMReg->pcm_mode,
            &TDMReg->pcm_stat.Register, TDMReg->pcm_stat.Register
           );
    for(i = 0; i < 16; i++) {
        if(TDMReg->pcm_en & (1 << i)) {
            SYNC_PRINTK("[%02d] %p CFG: %08x RH %x RTS: %02x XH %x XTS %02x\n", i, &TDMReg->pcm_cfgchan[i], TDMReg->pcm_cfgchan[i].Register, 
                                                                  TDMReg->pcm_cfgchan[i].Bits.rh, TDMReg->pcm_cfgchan[i].Bits.rts, 
                                                                  TDMReg->pcm_cfgchan[i].Bits.xh, TDMReg->pcm_cfgchan[i].Bits.xts);
        }
    }
}
#if defined(PCMLINK_FRAME_IRQ)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkinit(struct _mcsptdm_definitions *def){
    struct _tdm_ctrl *pctrl = &TDMCtrl;

    if(pctrl->state != noninitalized) {
        return 1;
    }
    memset(&TDMCtrl, 0, sizeof(TDMCtrl));
    if(def == NULL) {
        return 1;
    }
    if(request_resource(&iomem_resource, &pcmlinktdm_ressource)) {
        DBG_ERR(KERN_ERR"[tdmlink]%s:ERROR: resource not available\n", __func__);  
        return 1;
    }
    LOCK_INIT();
    pctrl->RefData                   = def->RefData;
    pctrl->ElementNmb                = def->DMA_ElementNumber / def->FrameElementNmb;   /*--- in Elementen: beachte 8/16 Bit-Configuration !!! ---*/
    pctrl->TDM_FrameElementNmb       = def->FrameElementNmb;  
    pctrl->ElementSize               = def->DMA_ElementSize;                             /*--- 1 16 Bit 0: 8 Bit ---*/
    pctrl->TxDeQueueFunction         = def->GetTxDMA;
    pctrl->TxEnQueueFunction         = def->FreeTxDMA;           
    pctrl->IrqId                     = IFX_PCMLINK_INT; 
    pctrl->RxDeQueueFunction         = def->AllocRxDMA;
    pctrl->RxEnQueueFunction         = def->PutRxDMA;           

    ltdm_reset(pctrl, 0);
    if((def->AllocRxDMA == NULL) || (def->PutRxDMA == NULL) || (def->GetTxDMA == NULL) || (def->FreeTxDMA == NULL)) {
        DBG_TRC("[tdmlink]%s: no callbacks\n", __func__);
        return 1;
    }
    if(pctrl->ElementSize == 0) {
        DBG_TRC("[tdmlink]%s: no support for 8 bit PCM-Data\n", __func__);
        return 1;
    }

    if(ltdm_initirq(pctrl)) {
        ltdm_exitirq(pctrl);
        return 1;
    }
    pctrl->state = initalized;
    DBG_TRC("[tdmlink]%s: --------------  done\n", __func__);
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * TDM reseten und initialisieren
\*--------------------------------------------------------------------------------*/
static void ltdm_reset(struct _tdm_ctrl *pctrl, unsigned int mode){
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
    unsigned int i;
    DBG_TRC("[tdmlink]%s:(State=%u) mode=%u %p %x %p\n", __func__, pctrl->state, mode, IFX_PMU_PWDCR, *IFX_PMU_PWDCR, TDMReg);
    {
    LOCK();
    if(mode == 0) {
        DBG_TRC("[tdmlink]%s:set %p %x", __func__, IFX_PMU_PWDCR, *IFX_PMU_PWDCR);
        if((*IFX_PMU_PWDCR & (1 << IFX_PMU_TDM_SHIFT)) == 0) {
            TDMReg->pcm_cfg.Bits.en    = 0;
        }
        *IFX_PMU_PWDCR |= 1 << IFX_PMU_TDM_SHIFT; /*--- powerdown on ---*/
        UNLOCK();
        ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
        return;
    }
    *IFX_PMU_PWDCR &= ~(1 << IFX_PMU_TDM_SHIFT);    /*--- powerdon off ---*/
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_register(IFX_GPIO_MODULE_PCMLINK);

    TDMReg->pcm_cfg.Bits.en    = 1;
    TDMReg->pcm_freq.Bits.freq_en   = 0;     /*--- Slave-Mode ---*/
/*--- TDMReg->pcm_freq.Register   = (2048 / 512 ) | (0x1 << 5); ---*/
    /*--------------------------------------------------------------------------------*\
    bf100000:PCM_CTRLR 00000020 bf100004:PCM_CTRLX 00000000
    bf100008:PCM_STATR 0000003f bf10000c:PCM_STATX ffffffff
    bf100010:PCM_FREQ(0x0) dis DCL: 0
    bf100014:PCM_CFG(0000c041) en DS=1 PCMXO=0 DCK=0 XS=1 RS=0 ND=0 SF=0 PCMRO=1
    bf100018:PCM_EN   003f bf10001c:PCM_TEST   0000
    bf100020:PCM_MODE 003f bf100024:PCM_STAT 00000001
    [00] bf100028 CFG: 00000000 RH 0 RTS: 00 XH 0 XTS 00
    [01] bf10002c CFG: 00020002 RH 0 RTS: 02 XH 0 XTS 02
    [02] bf100030 CFG: 00040004 RH 0 RTS: 04 XH 0 XTS 04
    [03] bf100034 CFG: 00060006 RH 0 RTS: 06 XH 0 XTS 06
    [04] bf100038 CFG: 00080008 RH 0 RTS: 08 XH 0 XTS 08
    [05] bf10003c CFG: 000a000a RH 0 RTS: 0a XH 0 XTS 0a
    \*--------------------------------------------------------------------------------*/
    TDMReg->pcm_cfg.Bits.ds    = 1;     /*--- 1: use doublebuffer ---*/
    TDMReg->pcm_cfg.Bits.pcmxo = 0;     /*--- transmit data delay ---*/
    TDMReg->pcm_cfg.Bits.dck   = 0;     /*--- single clocking ---*/
    TDMReg->pcm_cfg.Bits.xs    = 1;     /*--- 1: transmit starts with falling edge ---*/
    TDMReg->pcm_cfg.Bits.rs    = 0;     /*--- 0: receive is sampled with falling edge ---*/
    TDMReg->pcm_cfg.Bits.nd    = 0;     /*--- ? ---*/
    TDMReg->pcm_cfg.Bits.sf    = 0;     /*--- ? ---*/
    TDMReg->pcm_cfg.Bits.pcmro = 1;     /*--- receive data delay ---*/

    TDMReg->pcm_en = 0, TDMReg->pcm_mode = 0;

    TDMReg->pcm_ctrlr = 0; /*--- interrupt off ---*/
    TDMReg->pcm_ctrlx = 0; /*--- interrupt off ---*/
    for(i = 0; i < pctrl->TDM_FrameElementNmb; i++) {
        union _pcm_cfgchan Cfg;

        TDMReg->pcm_en |= (1 << i);
        if(pctrl->ElementSize) {
            TDMReg->pcm_mode |= (1 << i);   /*--- 1: 16 Bit -Mode ---*/
        }
        /*--- TDMReg->pcm_test |= (1 << i);    ---*//*--- 1: Loopback-Mode ---*/
        Cfg.Register = 0;

        Cfg.Bits.rts = ((1 + pctrl->ElementSize) * i);
        Cfg.Bits.xts = ((1 + pctrl->ElementSize) * i);
        Cfg.Bits.rh = 0;
        Cfg.Bits.xh = 0;

        TDMReg->pcm_cfgchan[i].Register = Cfg.Register;
        /*--- DBG_TRC("Cfg[%d] = %x (%x)\n",i, TDMReg->pcm_cfgchan[i].Register, Cfg.Register); ---*/
    }
    UNLOCK();
    }
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug("[tdmlink]reset pre");
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    mdelay(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkactivate(unsigned int (*rxtxcomplete)(void)){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state != initalized) {
        return 1;
    }
    {
    ltdm_reset(pctrl, 1);
    pctrl->rxtxcomplete = rxtxcomplete;
    ltdm_startirq(pctrl);
    }
    pctrl->state = activated;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkentercritical(void) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state != activated) {
        return;
    }
    {
    LOCK();
    if(pctrl->irq & 0x3) {
        pctrl->irq = 0x1;
        disable_irq_on(PCM_IRQ_CPU, pctrl->IrqId);
    }
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkleavecritical(void) {
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    if(pctrl->state != activated) {
        return;
    }
    {
    LOCK();
    if((pctrl->irq & 0x1) && !(pctrl->irq & 0x2)) {
        pctrl->irq = 0x3;
        enable_irq_on(PCM_IRQ_CPU, pctrl->IrqId);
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
    ltdm_stopirq(pctrl);
    pctrl->state = initalized;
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
    ltdm_exitirq(pctrl);
    ltdm_reset(pctrl, 0);
    pctrl->state = noninitalized;

    release_resource(&pcmlinktdm_ressource);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long mcsptdm_linkrxirqcount(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    return pctrl->TriggerCount;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkrxirqcountreset(void){
    struct _tdm_ctrl *pctrl = &TDMCtrl;
    pctrl->TriggerCount = 0;
}
/*--------------------------------------------------------------------------------*\
 * Return 0: alles laeuft 
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkpoll(void){
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Umsetzen des TDM-Tx fuer Suspend/Resume-Mechanismus
\*--------------------------------------------------------------------------------*/
void mcsptdm_linksupendresume(unsigned int resume __attribute__((unused))){
}

/*--------------------------------------------------------------------------------*\
 * Frame-Irqcpy
\*--------------------------------------------------------------------------------*/
static void ltdm_frameirqcpy_init(struct _frameirqcpy cpy[], unsigned int fs_element_nmb) {
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
    cpy->ppcmbusdata    = TDMReg->pcm_data;
    cpy->fs_element_nmb = fs_element_nmb;
    cpy->pcmpos         = NULL;
    cpy->busy           = 0;
}
/*--------------------------------------------------------------------------------*\
 * smp_cnt: Samples pro Slot!
\*--------------------------------------------------------------------------------*/
static void ltdm_frameirqcpy_prepare(struct _frameirqcpy *cpy, short *addr, unsigned smp_cnt) {
    if(cpy->busy) {
        DBG_ERR("[tdmlink]%s: ERROR: BUSY\n", __func__);
    }
    cpy->pcmpos      = addr;
    cpy->startpcmpos = addr;
    cpy->busy        = smp_cnt;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_frameirqcpy_stop(struct _frameirqcpy *cpy) {
    cpy->busy = 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int ltdm_frameirqtxcpy(struct _frameirqcpy *cpy) {
#if defined(DEBUG_TDM_LINK)
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    register volatile unsigned int *ppcmbusdata = cpy->ppcmbusdata;
    register unsigned int i, fs_el = cpy->fs_element_nmb;

#if defined(DEBUG_TDM_LINK)
        {
            static unsigned int cnt, xdu;
            unsigned int statx;   
            statx = TDMReg->pcm_statx;
            if((statx & (0x10001)) == (0x10001)) {
                    xdu++;
            }
            if(cnt++ == 125 * 64 * 10) {
                mcsptdm_debug("[tdmlink] tx-fs-irq");
                DBG_TRC("[tdm_link]%s:XDU: %d (%x)\n", __func__, xdu, statx);
                xdu = 0;
                cnt = 0;
            }
        }
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    if(cpy->busy == 0) {
        for(i = 0; i < fs_el; i++) {
            *ppcmbusdata++ = 0;
        }
        return 1;
    }
    for(i = 0; i < fs_el; i++) {
        *ppcmbusdata++ = *cpy->pcmpos++;
    }
    return --cpy->busy ? 0 : 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int ltdm_frameirqrxcpy(struct _frameirqcpy *cpy) {
    register volatile unsigned int *ppcmbusdata = cpy->ppcmbusdata;
    register unsigned int i, fs_el = cpy->fs_element_nmb;

#if defined(DEBUG_TDM_LINK)
        {
            static unsigned int cnt;
            if(cnt++ == 125 * 64 * 10) {
                short *p = cpy->startpcmpos;
                /*--- mcsptdm_debug("rx-fs-irq"); ---*/
                DBG_TRC("[tdm_link]%s:rx: %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x %04x\n", __func__, p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], p[8], p[9], p[10], p[11]);
                cnt = 0;
            }
        }
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    if(cpy->busy == 0) {
        for(i = 0; i < fs_el; i++) {
            *ppcmbusdata++;
        }
        return 1;
    }
    for(i = 0; i < fs_el; i++) {
        *cpy->pcmpos++ = *ppcmbusdata++;
    }
    return --cpy->busy ? 0 : 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t ltdm_frameirq(int irq, void *handle) {
    struct _frameirq *pfirq =  (struct _frameirq *)handle;
    int ret = 0;
#if defined(DEBUG_TDM_VIOLATION) 
    unsigned long c = get_cycles();
    if(TIME_DIFF(c, pfirq->lastcycle) >= USEC_TO_CLK(125 * 2 - 10)) {
        pfirq->violation++;
    }
    pfirq->maxlatency = max(pfirq->maxlatency, TIME_DIFF(c, pfirq->lastcycle));
    pfirq->lastcycle = c;
#endif/*--- #if defined(DEBUG_TDM_VIOLATION)  ---*/
    if(irq == IFX_PCM_TXIR) {
        ret = ltdm_frameirqtxcpy(&pfirq->cpy[pfirq->reload_index]);
        if(ret) {
            if(pfirq->ready) {
                /*--- 8 msec-Irq noch nicht fertig: Samples nicht versenden ---*/
                pfirq->violcnt++;
                ret = 0;
            } else {
                pfirq->reload_index = !pfirq->reload_index;
                pfirq->ready = get_cycles() | 1;
            }
        }
    } else if(irq == IFX_PCM_RXIR) {
        ret = ltdm_frameirqrxcpy(&pfirq->cpy[pfirq->reload_index]);
        if(ret) {
            if(pfirq->ready) {
                /*--- 8 msec-Irq noch nicht fertig: Samples nicht empfangen ---*/
                pfirq->violcnt++;
                ret = 0;
            } else {
                pfirq->reload_index = !pfirq->reload_index;
                pfirq->ready = get_cycles() | 1;
            }
        }
    }
    if(ret) {
        struct _tdm_ctrl *pctrl = &TDMCtrl;
        if(pctrl->framerxirq.ready && pctrl->frametxirq.ready) {
            if(irq == IFX_PCM_RXIR) {
                pctrl->maxlatency = max(pctrl->maxlatency, pctrl->framerxirq.ready - pctrl->frametxirq.ready);
            } else {
                pctrl->maxlatency = max(pctrl->maxlatency, pctrl->frametxirq.ready - pctrl->framerxirq.ready);
            }
            /*--- triggere 8 KHz -Irq ---*/
            pctrl->framerxirq.ready = pctrl->frametxirq.ready = 2;
            ifx_icu_irsr_set_on(PCM_IRQ_CPU, pctrl->IrqId);
        }
    }
    return IRQ_HANDLED;
}
/*--------------------------------------------------------------------------------*\
 * wird gleich im Irq-Dispatcher aufgerufen und verarbeitet
 * Return:      0 continue with interrupt, 1 finish as fast interrupt
\*--------------------------------------------------------------------------------*/
static int ltdm_fastframeirq(unsigned int irq) {
    struct _frameirq *pfirq = (irq == IFX_PCM_RXIR) ? &TDMCtrl.framerxirq : &TDMCtrl.frametxirq;
    return ltdm_frameirq(irq, pfirq); 
}
/*--------------------------------------------------------------------------------*\
 * Irqs muessen ausgeschaltet sein!
\*--------------------------------------------------------------------------------*/
static int ltdm_initframeirq(int irq, struct _frameirq *pfirq, unsigned int fs_el) {
    pfirq->irq          = irq;
    if(pfirq->frameirq == 0x0) {
        ifx_register_fast_interrupt(irq, ltdm_fastframeirq);
        if(request_irq_on(PCM_FRAMEIRQ_CPU, irq, ltdm_frameirq, IRQF_DISABLED, irq == IFX_PCM_TXIR ? "IFX_PCM_TXIR" : "IFX_PCM_RXIR", pfirq) < 0) {
            DBG_ERR("[tdmlink]%s:ERROR on request_irq: %d\n", __func__, irq);
            return 1;
        } else {
            pfirq->frameirq = 0x3;
        }
    } else if(pfirq->frameirq == 0x1) {
        pfirq->frameirq = 0x3;
        enable_irq_on(PCM_FRAMEIRQ_CPU, irq);
    }
    ltdm_frameirqcpy_init(&pfirq->cpy[0], fs_el);
    ltdm_frameirqcpy_init(&pfirq->cpy[1], fs_el);
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_stopframeirq(struct _frameirq *pfirq) {
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
    LOCK();
    if(pfirq->irq == IFX_PCM_TXIR) {
        TDMReg->pcm_ctrlx = 0;
    } else if(pfirq->irq == IFX_PCM_RXIR) {
        TDMReg->pcm_ctrlr = 0;
    }
    ltdm_frameirqcpy_stop(&pfirq->cpy[0]);
    ltdm_frameirqcpy_stop(&pfirq->cpy[1]);
    if(pfirq->frameirq & 0x3) {
        pfirq->frameirq = 0x1;
        disable_irq_on(PCM_FRAMEIRQ_CPU, pfirq->irq);
    }
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ltdm_exitframeirq(struct _frameirq *pfirq) {
    ltdm_stopframeirq(pfirq);
    if(pfirq->frameirq) {
        pfirq->frameirq = 0x0;
        ifx_release_fast_interrupt(pfirq->irq);
        free_irq_on(PCM_FRAMEIRQ_CPU, pfirq->irq, pfirq);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t ltdm_irq(int irq __attribute__((unused)), void *handle) {
    struct _tdm_ctrl *pctrl = (struct _tdm_ctrl *)handle;
    short *newrx, *newtx;
    unsigned int rxready_index = !pctrl->framerxirq.reload_index;
    unsigned int txready_index = !pctrl->frametxirq.reload_index;

    pctrl->TriggerCount++;
    pctrl->RxEnQueueFunction(pctrl->RefData, pctrl->framerxirq.cpy[rxready_index].startpcmpos); /*--- Rx-Buffer uebergeben ---*/
    newrx = pctrl->RxDeQueueFunction(pctrl->RefData);      /*--- leeren Rx-Buffer holen ---*/
    if(newrx == NULL) {
        return IRQ_HANDLED;
    }
    {
    LOCK();
    ltdm_frameirqcpy_prepare(&pctrl->framerxirq.cpy[rxready_index], newrx, pctrl->ElementNmb);
    pctrl->framerxirq.ready = 0;
    UNLOCK();
    }
    pctrl->TxEnQueueFunction(pctrl->RefData, pctrl->frametxirq.cpy[txready_index].startpcmpos); /*--- letzten Tx-Buffer freigeben ---*/
    newtx = pctrl->TxDeQueueFunction(pctrl->RefData);      /*--- Tx-Buffer zum versenden     ---*/
    if(newtx == NULL) {
        return IRQ_HANDLED;
    }
    {
    LOCK();
    ltdm_frameirqcpy_prepare(&pctrl->frametxirq.cpy[txready_index], newtx, pctrl->ElementNmb);
    pctrl->frametxirq.ready = 0;
    UNLOCK();
    }
    if(pctrl->rxtxcomplete) {
        pctrl->rxtxcomplete();
    }
    return IRQ_HANDLED;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int ltdm_initirq(struct _tdm_ctrl *pctrl) {
    if(pctrl->irq == 0x0) {
        if(request_irq_on(PCM_IRQ_CPU, pctrl->IrqId, ltdm_irq, IRQF_DISABLED, "IFX_PCMLINK_IRQ", pctrl) < 0) {
            DBG_ERR("[tdmlink]%s:ERROR on request_irq: %d\n" , __func__, pctrl->IrqId);
            return 1;
        } else {
            pctrl->irq = 0x3;
        }
    } else if(pctrl->irq == 0x1) {
        pctrl->irq = 0x3;
        enable_irq_on(PCM_IRQ_CPU, pctrl->IrqId);
    }
    if(ltdm_initframeirq(IFX_PCM_TXIR, &pctrl->frametxirq, pctrl->TDM_FrameElementNmb)) {
        return 1;
    }
    if(ltdm_initframeirq(IFX_PCM_RXIR, &pctrl->framerxirq, pctrl->TDM_FrameElementNmb)){
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * Fs-Irqs und damit 8 KHz-Irq starten 
\*--------------------------------------------------------------------------------*/
static unsigned int ltdm_startirq(struct _tdm_ctrl *pctrl) {
    struct _tdm_interface *TDMReg = (struct _tdm_interface *)TDM_BASE_ADDR;
    unsigned short *TimeSlotRxLoad;
    unsigned short *TimeSlotTxLoad;
    unsigned short *TimeSlotRxReload;
    unsigned short *TimeSlotTxReload;


    TimeSlotRxLoad = pctrl->RxDeQueueFunction(pctrl->RefData);
    TimeSlotTxLoad = pctrl->TxDeQueueFunction(pctrl->RefData);
    if((TimeSlotTxLoad == NULL) || (TimeSlotRxLoad == NULL)){
        DBG_TRC("[tdmlink]%s: ERROR no buffer\n", __func__);
        return 1;
    }
    TimeSlotRxReload = pctrl->RxDeQueueFunction(pctrl->RefData);
    TimeSlotTxReload = pctrl->TxDeQueueFunction(pctrl->RefData);
    if((TimeSlotTxReload == NULL) || (TimeSlotRxReload == NULL)){
        DBG_TRC("[tdmlink]%s: ERROR no reload buffer\n", __func__);
        return 1;
    }
    {
    LOCK();
    pctrl->framerxirq.reload_index = 0;
    ltdm_frameirqcpy_prepare(&pctrl->framerxirq.cpy[0], TimeSlotRxLoad, pctrl->ElementNmb);
    ltdm_frameirqcpy_prepare(&pctrl->framerxirq.cpy[1], TimeSlotRxReload, pctrl->ElementNmb);
    TDMReg->pcm_ctrlr = (0x1 << (pctrl->TDM_FrameElementNmb -1)); /*--- interrupt if last slot ready ---*/

    pctrl->frametxirq.reload_index = 0;
    ltdm_frameirqcpy_prepare(&pctrl->frametxirq.cpy[0], TimeSlotTxLoad, pctrl->ElementNmb);
    ltdm_frameirqcpy_prepare(&pctrl->frametxirq.cpy[1], TimeSlotTxReload, pctrl->ElementNmb);
    TDMReg->pcm_ctrlx = (0x10001 << (pctrl->TDM_FrameElementNmb -1)); /*--- interrupt if last slot ready/empty ---*/
    UNLOCK();
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * 8 KHz-Irq + FS-Irqs stoppen 
\*--------------------------------------------------------------------------------*/
static void ltdm_stopirq(struct _tdm_ctrl *pctrl) {
    ltdm_stopframeirq(&pctrl->frametxirq);
    ltdm_stopframeirq(&pctrl->framerxirq);
    {
    LOCK();
    if(pctrl->irq & 0x3) {
        pctrl->irq = 0x1;
        disable_irq_on(PCM_IRQ_CPU, pctrl->IrqId);
    }
    UNLOCK();
    }
}
/*--------------------------------------------------------------------------------*\
 * 8 KHz-Irq + FS_Irqs beenden
\*--------------------------------------------------------------------------------*/
static void ltdm_exitirq(struct _tdm_ctrl *pctrl) {
    ltdm_exitframeirq(&pctrl->framerxirq);
    ltdm_exitframeirq(&pctrl->frametxirq);
    {
    LOCK();
    if(pctrl->irq) {
        pctrl->irq = 0x0;
        UNLOCK();
        free_irq_on(PCM_IRQ_CPU, pctrl->IrqId, pctrl);
    } else {
        UNLOCK();
    }
    }
}
#endif/*--- #if defined(PCMLINK_FRAME_IRQ) ---*/

void *DebugHandle;
#define DBG_TDM        "act"
#define DBG_TDMREG     "reg"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void xr9_debug(unsigned int reg, unsigned int val){
    volatile unsigned int *TDMReg = (volatile unsigned int *)TDM_BASE_ADDR;
    unsigned int written;
    TDMReg += reg / sizeof(int);
    *TDMReg = val;
    written = *TDMReg;
    printk("set %p val %x -> %x\n", TDMReg, val, written);

}
#include "pcmlink_ll.h"
#include "pcmlink_main.h"
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused))) {
    char *p = cmdline; 
    unsigned int reg, val = 0;

    if((p = strstr(cmdline, DBG_TDMREG))) {
        val = (unsigned int)-1;
        reg = (unsigned int)-1;
        p += sizeof(DBG_TDMREG) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(reg < sizeof(struct _tdm_interface) && val != (unsigned int)-1) {
            xr9_debug(reg, val);
        } else {
            mcsptdm_debug("cmd");
        }
        return;
    } else if((p = strstr(cmdline, DBG_TDM))) {
        static void *ll_handle;
        if(ll_handle == NULL) {
            ll_handle = pcmlink_ll_init(pcmlink_getlinktype());
            pcmlink_ll_activate(ll_handle);
        } else {
            pcmlink_ll_exit(ll_handle);
            ll_handle = NULL;
        }
        return;
    }
}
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
