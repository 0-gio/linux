/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __c55xur8_h__

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 32)
#include <asm/prom.h>
#include <asm/mach-ur8/hw_reset.h>
#include <asm/mach-ur8/ur8.h>
#include <asm/mach-ur8/ur8_tdm.h>
#else
#include <asm/mips-boards/prom.h>
#include <asm/mach-ur8/hw_reset.h>
#include <asm/mips-boards/ur8.h>
#include <asm/mips-boards/ur8_tdm.h>
#endif
#include <asm/mach-ur8/hw_vdsp.h>

#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_boot.h>

#if defined(CONFIG_MIPS_UR8_C55_MEMORY) && (CONFIG_MIPS_UR8_C55_MEMORY != 0)
#define C55_MEMORY_RESERVED     CONFIG_MIPS_UR8_C55_MEMORY
#endif /*--- #if defined(CONFIG_MIPS_UR8_C55_MEMORY) && (CONFIG_MIPS_UR8_C55_MEMORY != 0) ---*/

#define IRQ_C55_DSP           UR8INT_C55_DSP0
#define VDSP_REGISTER_BASE    UR8_VDSP_REGISTER_BASE   
#define VDSP_MEMBASE          UR8_VDSP_MEMBASE      
#define TDM_BASE              UR8_TDM_BASE   
#define PHYS_VDSP_MEMBASE     CPHYSADDR(UR8_VDSP_MEMBASE)
#define PHYS_TDM_BASE         CPHYSADDR(UR8_TDM_BAS)

#define VDSP_ALLOC_CACHABLE_AREA(addr, len)      KSEG0ADDR(addr)                  
#define VDSP_FREE_CACHABLE_AREAS()                                       /*--- dummy  ---*/           

static spinlock_t gLock;
/*--- #define IRQ_C55_DSP1                UR8INT_C55_DSP1 ---*/
/*--- #define IRQ_C55_ADDRESS_EXCEPTION   UR8INT_C55_ADDR_EXEP ---*/

/*--------------------------------------------------------------------------------*\
 * unreset -1 zusaetzlich in powerdown
\*--------------------------------------------------------------------------------*/
static inline void c55_unreset(int unreset) {
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_clock *C = (struct _hw_clock *)UR8_CLOCK_BASE;
    int pd  = unreset < 0 ? 1 : 0;
    LOCK();
    unreset = unreset > 0 ? 1 : 0;
    if(C->PDCR.Bits.c55xxp) {
        C->PDCR.Bits.c55xxp  = 0;
        mdelay(5);
    }
    if(R->Bits.c55x_unreset == unreset) {
        UNLOCK();
        return;
    }
    R->Bits.c55x_unreset = unreset;
    if(pd) {
        mdelay(5);
        C->PDCR.Bits.c55xxp  = 1;
        mdelay(5);
    }
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
 * TDM initialisieren fuer C55
 * mode 1: initialisieren 0: tdm-Einheit in den Reset
\*--------------------------------------------------------------------------------*/
void c55_tdminit(unsigned int mode){
    struct _TDM *TDM = (struct _TDM *)UR8_TDM_BASE;
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;
    struct _hw_boot *BOOT           = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_clock *C    = (struct _hw_clock *)UR8_CLOCK_BASE;

    C55_DEBUG( LOAD, "c55x_tdmreset %d\n", mode);
    {
    LOCK();
    if(mode == 0) {
        C->PDCR.Bits.tdmp   = 1;  /*--- Powerdown on ---*/
        R->Bits.tdm_unreset = 0;
        UNLOCK();
        return;
    }
    /*--- PINs konfigurieren ---*/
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
    mdelay(1);
    /*--- FPGA ist Master ---*/
    TDM->TDM_PCMCR2.Register =  \
                                          TDM_PCMCR2_PSEL_EXTERNAL |     
                                          TDM_PCMCR2_CDIR_EXTERNAL |      
                                          TDM_PCMCR2_FDIR_EXTERNAL |
                                           0;
#if defined(DEBUG_TDM_LINK)
    mcsptdm_debug("reset post");
#endif/*--- #if defined(DEBUG_TDM_LINK) ---*/
    UNLOCK();
    }
    mdelay(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource gpio_resource_pins = {
    .name  = "dectframe-pcmlink (gpio)",
    .flags = IORESOURCE_IO,
    .start = 12,
    .end   = 14
};
/*--------------------------------------------------------------------------------*\
 * bei 7270 werden die SPI-GPIO's zur Signalisierung von Framefehlern benutzt
\*--------------------------------------------------------------------------------*/
unsigned int c55_dectframe_gpioinit(unsigned int unreset){
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;

    if(unreset == 0) {
        release_resource(&gpio_resource_pins);
        return 0;
    }
    if(request_resource(&gpio_resource, &gpio_resource_pins)) {
        printk(KERN_ERR"[pcmlink][%s] <ERROR request_resource failed>\n", __func__);
        return 0;
    }
    G->Direction.Bits.spirx  = GPIO_INPUT_PIN;
    G->Enable.Bits.spirx     = GPIO_PIN;
    G->Direction.Bits.spitx  = GPIO_INPUT_PIN;
    G->Enable.Bits.spitx     = GPIO_PIN;
    G->Direction.Bits.spiclk = GPIO_INPUT_PIN;
    G->Enable.Bits.spiclk    = GPIO_PIN;
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int c55_dectframe_gpioread(void){
    volatile struct _hw_gpio *G     = (struct _hw_gpio *)UR8_GPIO_BASE;
    unsigned int out = 0;
    unsigned int val = G->InputData.Register;
    if(val & (0x1 << GPIO_BIT_SPI_RX))  out |= 0x1; 
    if(val & (0x1 << GPIO_BIT_SPI_TX))  out |= 0x2; 
    if(val & (0x1 << GPIO_BIT_SPI_CLK)) out |= 0x4; 
    return out;
}
#endif/*--- #ifndef __c55xur8_h__ ---*/
