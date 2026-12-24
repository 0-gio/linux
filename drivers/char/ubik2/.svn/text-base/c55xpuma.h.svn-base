/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __c55xpuma_h__

#include <mach/generic/haltypes.h>
#include <mach/generic/pal_os.h>

#include <mach/hw_vdsp.h>
#include <mach/hw_tdm.h>
#include <mach/hw_gpio.h>
#include <mach/hw_boot.h>

#if defined(CONFIG_ARM_PUMA_C55_MEMORY) && (CONFIG_ARM_PUMA_C55_MEMORY != 0)
#define C55_MEMORY_RESERVED     CONFIG_ARM_PUMA_C55_MEMORY
#endif /*--- #if defined(CONFIG_ARM_PUMA_C55_MEMORY) && (CONFIG_ARM_PUMA_C55_MEMORY != 0) ---*/

#define IRQ_C55_DSP                AVALANCHE_C55_INT
#define VDSP_REGISTER_BASE         PUMA_VDSP_REGISTER_BASE 
#define VDSP_MEMBASE               PUMA_VDSP_MEMBASE      
#define TDM_BASE                   PUMA_TDM_BASE      
#define PHYS_VDSP_MEMBASE          IO_VIRT2PHY(PUMA_VDSP_MEMBASE)
#define PHYS_TDM_BASE              IO_VIRT2PHY(PUMA_TDM_BASE)      

static spinlock_t gLock;

#define MAX_IOREMAPADDR    5
static void *virtpagelist[MAX_IOREMAPADDR];
#if 1
/*--------------------------------------------------------------------------------*\
 * cached
\*--------------------------------------------------------------------------------*/
static inline void *VDSP_ALLOC_CACHABLE_AREA(unsigned long addr, unsigned long len) {
    unsigned int i;                               
    for(i = 0; i < MAX_IOREMAPADDR; i++) {
        if(virtpagelist[i] == NULL) { 
            break;                    
        }
    }
    if(i == MAX_IOREMAPADDR) {           
        panic("MAX_IOREMAPADDR exceed\n!");
        return 0;
    }
    virtpagelist[i] = ioremap_cached((addr - VDSP_MEMBASE) + (VDSP_MEMBASE & ~IO_ADDRESS(0)), len); /*--- die phys. VDSP-Membase ---*/
    /*--- __printk("%s %lx -> %p %ld\n", __func__, (addr - VDSP_MEMBASE) + (VDSP_MEMBASE & ~IO_ADDRESS(0)), virtpagelist[i], len); ---*/
    return virtpagelist[i];
}
#else
/*--- todo: dma_inv_cache() macht Probleme: erstmal uncached ---*/
#define VDSP_ALLOC_CACHABLE_AREA(addr, len)     (addr)
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void VDSP_FREE_CACHABLE_AREAS(void) {
    unsigned int i;                               
    for(i = 0; i < MAX_IOREMAPADDR; i++) {
        if(virtpagelist[i]) { 
            /*--- __printk("%s iounmap %p\n", __func__, virtpagelist[i]); ---*/
            iounmap((void *)virtpagelist[i]);
            virtpagelist[i] = NULL;
        }                            
    }                                   
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void c55_unreset(int unreset) {
    LOCK();
    unreset = unreset > 0 ? 1 : 0;
    C55_DEBUG(LOAD, "c55_unreset(%x)\n", unreset);
    if(unreset == 0) {
        vdsp_reset();
        /*--- print_c55register("c55x_reset"); ---*/
        UNLOCK();
        return;
    }
    vdsp_unreset();
    /*--- print_c55register("c55_unreset"); ---*/
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
 * mode 1: initialisieren 0: tdm-Einheit in den Reset
\*--------------------------------------------------------------------------------*/
void c55_tdminit(unsigned int mode){
    /*--- struct _bootconf *BOOT = (struct _bootconf *) PUMA_BOOTCONF_BASE; ---*/
    struct _TDM *TDM = (struct _TDM *)PUMA_TDM_BASE;

    C55_DEBUG(LOAD, "c55x_tdminit %d\n", mode);
    {
    LOCK();
    if(mode == 0) {
        c55_unreset(0);
        /*--- PAL_sysPscSetModuleState(PSC_DSPSS, PSC_SW_RST_DISABLE);  ---*/
        PAL_sysResetCtrl(PSC_TDM, IN_RESET);
        PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_OFF); /*--- tmd-clk ---*/
        PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_OFF); /*--- tmd-fs ---*/
        PUMA_GPIO_ENABLE(GPIO_TDM_RX, PUMA_GPIO_OFF); /*--- tmd-rx ---*/
        UNLOCK();
        return;
    }
#if 0
    BOOT->Kick_0 = PUMA_KICK0_VALUE;
    BOOT->Kick_1 = PUMA_KICK1_VALUE;
    BOOT->PinMux0.bits.hpi_enable = 1;
    BOOT->IO_PD_CR_IO_pd.bits.TDM_and_Codec_IO_pd = 0;

    printk("Kick_0: %p %x\n", &BOOT->Kick_0, BOOT->Kick_0);
    printk("Kick_1: %p %x\n", &BOOT->Kick_1, BOOT->Kick_1);
    printk("PinMux0: %p %x\n", &BOOT->PinMux0, BOOT->PinMux0.reg);
    printk("IO_PD_CR_IO_pd: %p %x\n", &BOOT->IO_PD_CR_IO_pd, BOOT->IO_PD_CR_IO_pd.reg);
#endif
    /*--- BOOT->SBRM_Prio.Bits.prio_level  = 1;  ---*//*--- Prio des MCDMA-setzen ---*/   
    /*--- DBG_ERR(("ltdm_reset SBRM %p %p *%p=%x\n", &BOOT->tdmselreg, &BOOT->CPPI_Prio.Register, &BOOT->SBRM_Prio.Register, BOOT->SBRM_Prio.Register)); ---*/

    /*--- PINs konfigurieren ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_CLK, PUMA_GPIO_AS_INPUT); /*--- tmd-clk ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-fs ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_RX, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-rx ---*/

    /*--- printk("%s cfg: %x mstat %x mctl %x merr %x\n", __FUNCTION__, REG32_DATA(0x08621608), REG32_DATA(0x08621808), REG32_DATA(0x08621a08), REG32_DATA(0x8621050)); ---*/

    /*--- PAL_sysPscSetModuleState(PSC_DSPSS, PSC_SYNC_RESET);  ---*/
    vdsp_reset();

    PAL_sysPscSetModuleState(PSC_TDM, PSC_ENABLE);
    /*--- PAL_sysResetCtrl(PSC_TDM, OUT_OF_RESET); ---*/
    
    mdelay(1);
    /*--- FPGA ist Master ---*/
    TDM->TDM_PCMCR2.Register =  \
                                          TDM_PCMCR2_PSEL_EXTERNAL |     
                                          TDM_PCMCR2_CDIR_EXTERNAL |      
                                          TDM_PCMCR2_FDIR_EXTERNAL |
                                           0;
    UNLOCK();
    }
    mdelay(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int c55_dectframe_gpioinit(unsigned int unreset __attribute__((unused))){
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int c55_dectframe_gpioread(void){
    return 0;
}
#endif/*--- #ifndef __c55xpuma_h__ ---*/
