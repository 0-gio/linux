/*
 * linux/include/asm-arm/arch-atmel/hardware.h
 *
 * for AVM UBIK2 series
 * Copyright (C) 2005 AVM Berlin
 * 
 * modified for linux 2.6 by mapom/mbahr 2005
 */

#ifndef __ASM_ARCH_HARDWARE_H
#define __ASM_ARCH_HARDWARE_H

#ifndef __ASSEMBLY__

/* the machine dependent  bootmem reserve and free routines */
#define MACH_RESERVE_BOOTMEM()
#define MACH_FREE_BOOTMEM()

/* yes, freeing initmem is okay */
#define DO_FREE_INITMEM() 	(1)

#endif

#define UBIK2_MEM_SIZE     (CONFIG_DRAM_SIZE) 
#define MEM_SIZE            UBIK2_MEM_SIZE
#define PA_SDRAM_BASE       CONFIG_DRAM_BASE

#define KERNEL_TIMER 0

/*-------------------------------------------------------------------------------------*\
 * Systemtakt, CPU/Bus kann schneller sein (PLL)!
 * Timerblock, Manhattan immer fest mit diesem Takt !
\*-------------------------------------------------------------------------------------*/
#define UBIK2_SYSTEM_CLOCK                   24576000


#ifndef ARM946e
  #error "Configuration error: No CPU defined"
#endif

#ifndef __ASSEMBLER__

#define UBIK2_SYSTEMSERVICEBASE            (0x80000000 + 0x1000)

/*-------------------------------------------------------------------------------------*\
 * GPIO
\*-------------------------------------------------------------------------------------*/
#define UBIK2_GPDIS0_PWM_O(a)      (1 << (a)) 
#define UBIK2_GPDIS0_PCMFSC_O(a)   (1 << (21 -(a))) 
#define UBIK2_GPDIS0_PCMCLK_O      (1 << 22) 
#define UBIK2_GPDIS0_PCMTXD_O      (1 << 23) 
#define UBIK2_GPDIS0_PCMRXD_I      (1 << 24) 
#define UBIK2_GPDIS0_ISDNRX1_I     (1 << 25) 
#define UBIK2_GPDIS0_ISDNRX2_I     (1 << 26) 
#define UBIK2_GPDIS0_WDTRIG_O      (1 << 27) 
#define UBIK2_GPDIS0_URXD_I        (1 << 28) 
#define UBIK2_GPDIS0_UTXD_O        (1 << 29) 
#define UBIK2_GPDIS0_UCTS_I        (1 << 30) 
#define UBIK2_GPDIS0_URTS_O        (1U << 31) 

#define UBIK2_GPDIS1_TIMTGL_O      (1 << 0) 
#define UBIK2_GPDIS1_USBEN_O       (1 << 2) 
#define UBIK2_GPDIS1_IRQ0_I        (1 << 3) 
#define UBIK2_GPDIS1_IRQ1_I        (1 << 4) 
#define UBIK2_GPDIS1_DMAREQ0_I     (1 << 5) 
#define UBIK2_GPDIS1_DMAREQ1_I     (1 << 6) 
#define UBIK2_GPDIS1_DMACLR0_O     (1 << 7) 
#define UBIK2_GPDIS1_DMACLR1_O     (1 << 8) 



struct _ubik2_gpio_ctrl {
    volatile unsigned int GPDIR[2];
    volatile unsigned int GPIN[2];
    volatile unsigned int GPOUT[2];
    volatile unsigned int GPSET[2];
    volatile unsigned int GPCLR[2];
    volatile unsigned int GPDIS[2];
};

/*-------------------------------------------------------------------------------------*\
 * ExtLevel-Register
\*-------------------------------------------------------------------------------------*/
#define UBIK2_EXTLEV_EXTLEV0         (1 << 0)
#define UBIK2_EXTLEV_EXTLEV1         (1 << 1)
#define UBIK2_EXTLEV_DMALEV0         (1 << 2)
#define UBIK2_EXTLEV_DMALEV1         (1 << 3)
#define UBIK2_EXTLEV_DMACLR0         (1 << 4)
#define UBIK2_EXTLEV_DMACLR1         (1 << 5)
#define UBIK2_EXTLEV_WDTLEV          (1 << 6)

#define UBIK2_EXTLEV_OFFLEV0         (1 << 8)
#define UBIK2_EXTLEV_OFFLEV1         (1 << 9)
#define UBIK2_EXTLEV_OFFLEV2         (1 << 10)
#define UBIK2_EXTLEV_OFFLEV3         (1 << 11)

union _ubik2_extlevel {
    volatile unsigned int Register;
    struct __ubik2_extlevel {
        volatile unsigned int EXTLEV_EXTLEV0:1;         /*--- (1 << 0) ---*/
        volatile unsigned int EXTLEV_EXTLEV1:1;         /*--- (1 << 1) ---*/
        volatile unsigned int EXTLEV_DMALEV0:1;         /*--- (1 << 2) ---*/
        volatile unsigned int EXTLEV_DMALEV1:1;         /*--- (1 << 3) ---*/
        volatile unsigned int EXTLEV_DMACLR0:1;         /*--- (1 << 4) ---*/
        volatile unsigned int EXTLEV_DMACLR1:1;         /*--- (1 << 5) ---*/
        volatile unsigned int EXTLEV_WDTLEV:1;          /*--- (1 << 6) ---*/
        unsigned int Reserved1:1;
        volatile unsigned int EXTLEV_OFFLEV0:1;         /*--- (1 << 8) ---*/
        volatile unsigned int EXTLEV_OFFLEV1:1;         /*--- (1 << 9) ---*/
        volatile unsigned int EXTLEV_OFFLEV2:1;         /*--- (1 << 10) ---*/
        volatile unsigned int EXTLEV_OFFLEV3:1;         /*--- (1 << 11) ---*/
        unsigned int Reserved2:20;
    }Bits;
};

/*-------------------------------------------------------------------------------------*\
    Timer Control Register
\*-------------------------------------------------------------------------------------*/
#define UBIK2_TIMER_TCR_ENABLE        (1 << 0)  
#define UBIK2_TIMER_TCR_RESET         (1 << 1)  

union _ubik2_timer_tcr {
    volatile unsigned int Register;
    struct __ubik2_timer_tcr {
        volatile unsigned int Enable:1;
        volatile unsigned int Reset:1;
        unsigned int Reserved:30;
    }Bits;
};

/*-------------------------------------------------------------------------------------*\
    Timer Vergleichswert Control Register
\*-------------------------------------------------------------------------------------*/
#define UBIK2_TIMER_TMCR_INT          (1 << 0)  
#define UBIK2_TIMER_TMCR_RESET        (1 << 1)  
#define UBIK2_TIMER_TMCR_STOP         (1 << 2)  

union _ubik2_timer_tmcr {
    volatile unsigned int Register;
    struct __ubik2_timer_tmcr{
        volatile unsigned int Int:1;
        volatile unsigned int Reset:1;
        volatile unsigned int Stop:1;
        unsigned int Reserved:29;
    }Bits;
};

/*-------------------------------------------------------------------------------------*\
 * Timer Struktur
\*-------------------------------------------------------------------------------------*/
struct _ubik2_timer_ctrl {
#define UBIK2_TIMER_TIR_IMAT          (1 << 0)  
    volatile unsigned int TIMER_TIR;        /*--- Timer Interrupt Register 0x8000 1020 : 0x8000 1040 ---*/
    union _ubik2_timer_tcr TIMER_TCR;       /*--- Timer Control Register 0x8000 1024 : 0x8000 1044 ---*/
    volatile unsigned int TIMER_TC;         /*--- Timer Counter 0x8000 1028 : 0x8000 1048 ---*/
    volatile unsigned int TIMER_TPR;        /*--- Timer Vorteiler Vergleichswert 0x8000 102C : 0x8000 104C ---*/
    volatile unsigned int TIMER_TPC;        /*--- Timer Vorteiler Zähler 0x8000 1030 : 0x8000 1050 ---*/
    union _ubik2_timer_tmcr  TIMER_TMCR;    /*--- Timer Vergleichswert Control Register 0x8000 1034 : 0x8000 1054 ---*/
    volatile unsigned int TIMER_TMR;        /*--- Timer Vergleichswert Register  0x8000 1038 : 0x8000 1058 ---*/
    unsigned int Reserved;                  /*--- 0x8000 103C : 0x8000 105C---*/
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define UBIK2_IEN_IRQ_DMA_ERR       (1 << 26)    
#define UBIK2_IEN_IRQ_DMA_CPT       (1 << 25)
#define UBIK2_IEN_IRQ_DMA_CBT       (1 << 24)

#define UBIK2_IEN_IRQ_USBSOF        (1 << 23)
#define UBIK2_IEN_IRQ_USB           (1 << 19)
#define UBIK2_IEN_IRQ_BT            (1 << 18)
#define UBIK2_IEN_IRQ_UART          (1 << 17)
#define UBIK2_IEN_IRQ_SPORT         (1 << 16)
#define UBIK2_IEN_IRQ_WdTimer       (1 << 14)
#define UBIK2_IEN_IRQ_Timer1        (1 << 13)
#define UBIK2_IEN_IRQ_Timer0        (1 << 12)
#define UBIK2_IEN_IRQ_EXT1          (1 <<  9)
#define UBIK2_IEN_IRQ_EXT0          (1 <<  8)
#define UBIK2_IEN_IRQ_DTMFSUM       (1 <<  7)
#define UBIK2_IEN_IRQ_DTMF          (1 <<  6)
#define UBIK2_IEN_IRQ_S0            (1 <<  5)
#define UBIK2_IEN_IRQ_ISDN          (1 <<  4)
#define UBIK2_IEN_IRQ_DCH           (1 <<  3)
#define UBIK2_IEN_IRQ_BCH2          (1 <<  2)
#define UBIK2_IEN_IRQ_BCH1          (1 <<  1)
#define UBIK2_IEN_IRQ_BCH0          (1 <<  0)
#define UBIK2_IEN_IRQ_MASK_CH(chan) (1 << (chan))
#define UBIK2_IEN_IRQ_ISDN_MAIN     (UBIK2_IEN_IRQ_S0 | UBIK2_IEN_IRQ_BCH1 | UBIK2_IEN_IRQ_BCH0 | UBIK2_IEN_IRQ_DCH)

/*--- R/W	Interrupt Raw Status Register ---*/
#define UBIK2_IRQSTAT_USBSOFCLR     (1U << 31)
#define UBIK2_IRQSTAT_DMA_ERR       (1 << 26)
#define UBIK2_IRQSTAT_DMA_CPT       (1 << 25)
#define UBIK2_IRQSTAT_DMA_CBD       (1 << 24)
#define UBIK2_IRQSTAT_USBSOF        (1 << 23)
#define UBIK2_IRQSTAT_USB           (1 << 19)
#define UBIK2_IRQSTAT_BT            (1 << 18)
#define UBIK2_IRQSTAT_UART          (1 << 17)
#define UBIK2_IRQSTAT_SPORT         (1 << 16)
#define UBIK2_IRQSTAT_WdTimer       (1 << 14)
#define UBIK2_IRQSTAT_Timer1        (1 << 13)
#define UBIK2_IRQSTAT_Timer0        (1 << 12)
#define UBIK2_IRQSTAT_EXT1          (1 << 9)
#define UBIK2_IRQSTAT_EXT0          (1 << 8)
#define UBIK2_IRQSTAT_DTMFSUM       (1 << 7)
#define UBIK2_IRQSTAT_DTMF          (1 << 6)
#define UBIK2_IRQSTAT_S0            (1 << 5)
#define UBIK2_IRQSTAT_ISDNSOF       (1 << 4)
#define UBIK2_IRQSTAT_DCH           (1 << 3)
#define UBIK2_IRQSTAT_BCH2          (1 << 2)
#define UBIK2_IRQSTAT_BCH1          (1 << 1)
#define UBIK2_IRQSTAT_BCH0          (1 << 0)
#define UBIK2_IRQSTAT_MASK_CH(chan) (1 << (chan))

union _ubik2_irq {
    volatile unsigned int Register;
    struct __ubik2_irq{
        volatile unsigned int IRQSTAT_BCH0:1;         /*--- (1 << 0) ---*/
        volatile unsigned int IRQSTAT_BCH1:1;         /*--- (1 << 1) ---*/
        volatile unsigned int IRQSTAT_BCH2:1;         /*--- (1 << 2) ---*/
        volatile unsigned int IRQSTAT_DCH:1;          /*--- (1 << 3) ---*/
        volatile unsigned int IRQSTAT_ISDNSOF:1;      /*--- (1 << 4) ---*/
        volatile unsigned int IRQSTAT_S0:1;           /*--- (1 << 5) ---*/
        volatile unsigned int IRQSTAT_DTMF:1;         /*--- (1 << 6) ---*/
        volatile unsigned int IRQSTAT_DTMFSUM:1;      /*--- (1 << 7) ---*/
        volatile unsigned int IRQSTAT_EXT0:1;         /*--- (1 << 8) ---*/
        volatile unsigned int IRQSTAT_EXT1:1;         /*--- (1 << 9) ---*/
        unsigned Reserved1:2;
        volatile unsigned int IRQSTAT_Timer0:1;       /*--- (1 << 12) ---*/
        volatile unsigned int IRQSTAT_Timer1:1;       /*--- (1 << 13) ---*/
        volatile unsigned int IRQSTAT_WdTimer:1;      /*--- (1 << 14) ---*/
        unsigned Reserved2:1;
        volatile unsigned int IRQSTAT_SPORT:1;         /*--- (1 << 16) ---*/
        volatile unsigned int IRQSTAT_UART:1;         /*--- (1 << 17) ---*/
        volatile unsigned int IRQSTAT_BT:1;           /*--- (1 << 18) ---*/
        volatile unsigned int IRQSTAT_USB:1;          /*--- (1 << 19) ---*/
        unsigned Reserved3:3;
        volatile unsigned int IRQSTAT_USBSOF:1;       /*--- (1 << 23) ---*/
        volatile unsigned int IRQSTAT_DMA_CBD:1;      /*--- (1 << 24) -> nicht IRQDMA ---*/
        volatile unsigned int IRQSTAT_DMA_CPT:1;      /*--- (1 << 25) -> nicht IRQDMA ---*/
        volatile unsigned int IRQSTAT_DMA_ERR:1;      /*--- (1 << 26) -> nicht IRQDMA ---*/
        unsigned Reserved4:4;
        volatile unsigned int IRQSTAT_USBSOFCLR:1;    /*--- (1U << 31) -> nur IRQRAWSTAT !!! ---*/          
    }Bits;
};

/*-------------------------------------------------------------------------------------*\
    PowerManagment-Control Register
\*-------------------------------------------------------------------------------------*/
#define UBIK2_PWMGMT_EXTWAKUPEN0    (1 << 0)
#define UBIK2_PWMGMT_EXTWAKUPEN1    (1 << 1)
#define UBIK2_PWMGMT_TIMEWAKUPEN0   (1 << 2)
#define UBIK2_PWMGMT_TIMEWAKUPEN1   (1 << 3)
#define UBIK2_PWMGMT_ISDNWAKUPEN    (1 << 4)
#define UBIK2_PWMGMT_DCHANWAKUPEN   (1 << 5)
#define UBIK2_PWMGMT_USBWAKUPEN     (1 << 6)
#define UBIK2_PWMGMT_OFFHWAKUPEN0   (1 << 8)
#define UBIK2_PWMGMT_OFFHWAKUPEN1   (1 << 9)
#define UBIK2_PWMGMT_OFFHWAKUPEN2   (1 << 10)
#define UBIK2_PWMGMT_OFFHWAKUPEN3   (1 << 11)

#define UBIK2_PWMGMT_EXTSTAT0       (1 << 16)
#define UBIK2_PWMGMT_EXTSTAT1       (1 << 17)
#define UBIK2_PWMGMT_TIMSTAT0       (1 << 18)
#define UBIK2_PWMGMT_TIMSTAT1       (1 << 19)
#define UBIK2_PWMGMT_ISDNSTAT       (1 << 20)
#define UBIK2_PWMGMT_DCHANSTAT      (1 << 21)
#define UBIK2_PWMGMT_USBSTAT        (1 << 22)
#define UBIK2_PWMGMT_OFFHSTAT0      (1 << 24)
#define UBIK2_PWMGMT_OFFHSTAT1      (1 << 25)
#define UBIK2_PWMGMT_OFFHSTAT2      (1 << 26)
#define UBIK2_PWMGMT_OFFHSTAT3      (1 << 27)

#define UBIK2_PWMGMT_SUSPEND_EN     (1U << 31)

union _ubik2_pwmgmt {
    volatile unsigned int Register;
    struct __ubik2_pwmgmt{
        volatile unsigned int PWMGMT_EXTWAKUPEN0:1;   /*--- (1 << 0) ---*/
        volatile unsigned int PWMGMT_EXTWAKUPEN1:1;   /*--- (1 << 1) ---*/
        volatile unsigned int PWMGMT_TIMEWAKUPEN0:1;  /*--- (1 << 2) ---*/
        volatile unsigned int PWMGMT_TIMEWAKUPEN1:1;  /*--- (1 << 3) ---*/
        volatile unsigned int PWMGMT_ISDNWAKUPEN:1;   /*--- (1 << 4) ---*/
        volatile unsigned int PWMGMT_DCHANWAKUPEN:1;  /*--- (1 << 5) ---*/
        volatile unsigned int PWMGMT_USBWAKUPEN:1;    /*--- (1 << 6) ---*/
        volatile unsigned int PWMGMT_OFFHWAKUPEN0:1;  /*--- (1 << 8) ---*/
        volatile unsigned int PWMGMT_OFFHWAKUPEN1:1;  /*--- (1 << 9) ---*/
        volatile unsigned int PWMGMT_OFFHWAKUPEN2:1;  /*--- (1 << 10) ---*/
        volatile unsigned int PWMGMT_OFFHWAKUPEN3:1;  /*--- (1 << 11) ---*/
        unsigned int Reserved1:4;
        volatile unsigned int PWMGMT_EXTSTAT0:1;      /*--- (1 << 16) ---*/
        volatile unsigned int PWMGMT_EXTSTAT1:1;      /*--- (1 << 17) ---*/
        volatile unsigned int PWMGMT_TIMSTAT0:1;      /*--- (1 << 18) ---*/
        volatile unsigned int PWMGMT_TIMSTAT1:1;      /*--- (1 << 19) ---*/
        volatile unsigned int PWMGMT_ISDNSTAT:1;      /*--- (1 << 20) ---*/
        volatile unsigned int PWMGMT_DCHANSTAT:1;     /*--- (1 << 21) ---*/
        volatile unsigned int PWMGMT_USBSTAT:1;       /*--- (1 << 22) ---*/
        unsigned int Reserved2:1;
        volatile unsigned int PWMGMT_OFFHSTAT0:1;     /*--- (1 << 24) ---*/
        volatile unsigned int PWMGMT_OFFHSTAT1:1;     /*--- (1 << 25) ---*/
        volatile unsigned int PWMGMT_OFFHSTAT2:1;     /*--- (1 << 26) ---*/
        volatile unsigned int PWMGMT_OFFHSTAT3:1;     /*--- (1 << 27) ---*/
        unsigned int Reserved3:3;
        volatile unsigned int PWMGMT_SUSPEND_EN:1;   /*--- (1U << 31) ---*/
    } Bits;
};

/*-------------------------------------------------------------------------------------*\
    Clock-Konfigurationsregister R/W
\*-------------------------------------------------------------------------------------*/
#define UBIK2_CLKCONFIG_DCHCLK_EN    (1 << 1)
#define UBIK2_CLKCONFIG_BCHCLK_EN    (1 << 2)
#define UBIK2_CLKCONFIG_ISDNCLK_EN   (1 << 3)          
#define UBIK2_CLKCONFIG_USBCLK_EN    (1 << 4)          
#define UBIK2_CLKCONFIG_TIMCLK_EN    (1 << 5)          

#define UBIK2_CLKCONFIG_DCHCLK_STAT    (1 << 9)          
#define UBIK2_CLKCONFIG_BCHCLK_STAT    (1 << 10)          
#define UBIK2_CLKCONFIG_ISDNCLK_STAT   (1 << 11)          
#define UBIK2_CLKCONFIG_USBCLK_STAT    (1 << 12)          
#define UBIK2_CLKCONFIG_TIMCLK_STAT    (1 << 13)          
#define UBIK2_CLKCONFIG_BTCLK_STAT     (1 << 14)          

#define UBIK2_CLKCONFIG_CLK_CLKSW      (1U << 31)          

#define UBIK2_BOOTCONFIG_CFG_SHIFT     (1 >> 2)

union _ubik2_clkconfig {
    volatile unsigned int Register;
    struct __ubik2_clkconfig{
        unsigned int Reserved1:1;
        volatile unsigned int CLKCONFIG_DCHCLK_EN:1;    /*--- (1 << 1) ---*/
        volatile unsigned int CLKCONFIG_BCHCLK_EN:1;    /*--- (1 << 2) ---*/
        volatile unsigned int CLKCONFIG_ISDNCLK_EN:1;   /*--- (1 << 3) ---*/          
        volatile unsigned int CLKCONFIG_USBCLK_EN:1;    /*--- (1 << 4) ---*/          
        volatile unsigned int CLKCONFIG_TIMCLK_EN:1;    /*--- (1 << 5) ---*/          
        unsigned int Reserved2:3;
        volatile unsigned int CLKCONFIG_DCHCLK_STAT:1;    /*--- (1 << 9) ---*/          
        volatile unsigned int CLKCONFIG_BCHCLK_STAT:1;    /*--- (1 << 10) ---*/          
        volatile unsigned int CLKCONFIG_ISDNCLK_STAT:1;   /*--- (1 << 11) ---*/          
        volatile unsigned int CLKCONFIG_USBCLK_STAT:1;    /*--- (1 << 12) ---*/          
        volatile unsigned int CLKCONFIG_TIMCLK_STAT:1;    /*--- (1 << 13) ---*/          
        volatile unsigned int CLKCONFIG_BTCLK_STAT:1;     /*--- (1 << 14) ---*/          
        unsigned int Reserved3:16;
        volatile unsigned int CLKCONFIG_CLK_CLKSW:1;      /*--- (1U << 31) ---*/          
    } Bits;
};

/*-------------------------------------------------------------------------------------*\
    Reset-Konfigurationsregister R/W
\*-------------------------------------------------------------------------------------*/
#define UBIK2_RESETCONFIG_S0RES     (1 << 0)
#define UBIK2_RESETCONFIG_DCHANRES  (1 << 1)
#define UBIK2_RESETCONFIG_BCHANRES  (1 << 2)
#define UBIK2_RESETCONFIG_ISDNRES   (1 << 3)
#define UBIK2_RESETCONFIG_USBRES    (1 << 4)
#define UBIK2_RESETCONFIG_TIMRES    (1 << 5)
#define UBIK2_RESETCONFIG_BTRES     (1 << 6)
#define UBIK2_RESETCONFIG_CODRES0   (1 << 8)
#define UBIK2_RESETCONFIG_CODRES1   (1 << 9)
#define UBIK2_RESETCONFIG_CODRES2   (1 << 10)
#define UBIK2_RESETCONFIG_CODRES3   (1 << 11)
#define UBIK2_RESETCONFIG_LVDSEN    (1 << 14)
#define UBIK2_RESETCONFIG_USBTRPD   (1 << 15)

union _ubik2_resetconfig {
    volatile unsigned int Register;
    struct __ubik2_resetconfig{
        volatile unsigned int RESETCONFIG_S0RES:1;     /*--- (1 << 0) ---*/
        volatile unsigned int RESETCONFIG_DCHANRES:1;  /*--- (1 << 1) ---*/
        volatile unsigned int RESETCONFIG_BCHANRES:1;  /*--- (1 << 2) ---*/
        volatile unsigned int RESETCONFIG_ISDNRES:1;   /*--- (1 << 3) ---*/
        volatile unsigned int RESETCONFIG_USBRES:1;    /*--- (1 << 4) ---*/
        volatile unsigned int RESETCONFIG_TIMRES:1;    /*--- (1 << 5) ---*/
        volatile unsigned int RESETCONFIG_BTRES:1;     /*--- (1 << 6) ---*/
        unsigned int Reserved1:1;
        volatile unsigned int RESETCONFIG_CODRES0:1;   /*--- (1 << 8) ---*/
        volatile unsigned int RESETCONFIG_CODRES1:1;   /*--- (1 << 9) ---*/
        volatile unsigned int RESETCONFIG_CODRES2:1;   /*--- (1 << 10) ---*/
        volatile unsigned int RESETCONFIG_CODRES3:1;   /*--- (1 << 11) ---*/
        unsigned int Reserved2:2;
        volatile unsigned int RESETCONFIG_LVDSEN:1;    /*--- (1 << 14) ---*/
        volatile unsigned int RESETCONFIG_USBTRPD:1;   /*--- (1 << 15) ---*/
        unsigned int Reserved3:16;
    } Bits;
};

/*-------------------------------------------------------------------------------------*\
    PLL-Konfigurationsregister R/W
\*-------------------------------------------------------------------------------------*/
#define UBIK2_PLLCONFIG_PLL_S(a) ((a) << 0)         
#define UBIK2_PLLCONFIG_PLL_P(a) ((a) << 2)         
#define UBIK2_PLLCONFIG_PLL_M(a) ((a) << 8)         
#define UBIK2_PLLCONFIG_PLL_PD   (1U << 31)         

union _ubik2_pllconfig {
    volatile unsigned int Register;
    struct __ubik2_pllconfig{
        volatile unsigned int PLLCONFIG_PLL_S:2;    /*--- ((a) << 0) ---*/         
        volatile unsigned int PLLCONFIG_PLL_P:6;    /*--- ((a) << 2) ---*/         
        volatile unsigned int PLLCONFIG_PLL_M:8;    /*--- ((a) << 8) ---*/         
        unsigned int Reserved1:15;
        volatile unsigned int PLLCONFIG_PLL_PD:1;   /*--- (1U << 31) ---*/         
    } Bits;
};

/*-------------------------------------------------------------------------------------*\
 * Boot-Konfigurationsregister R/W
\*-------------------------------------------------------------------------------------*/
#define UBIK2_BOOTCONFIG_SBM(a)         ((a) << 0)
#define UBIK2_BOOTCONFIG_CFG(a)         ((a) << 2)

union _ubik2_bootconfig {
    volatile unsigned int Register;
    volatile struct __ubik2_bootconfig{
        volatile unsigned int BOOTCONFIG_SBM:2;    /*--- ((a) << 0) ---*/
        volatile unsigned int BOOTCONFIG_CFG:3;    /*--- ((a) << 2) ---*/
        unsigned int Reserved:27;
    } Bits;
};
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define UBIK2_WDT_EN            (1U << 31)

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_systemservices {
    volatile unsigned int WDT;             /*--- 0x8000 1000 ---*/
    unsigned int Reserved0[3];             /*--- 0x8000 1004 - 0x8000 100C ---*/
    volatile unsigned int PWM_PWMCMP[2];   /*--- 0x8000 1010 : 0x8000 1014 ---*/
    volatile unsigned int PWM_PWMCTRL;     /*--- 0x8000 1018 ---*/
    unsigned int Reserved1;                /*--- 0x8000 100C ---*/
    struct _ubik2_timer_ctrl Timer[2];     /*---  0x8000 1020 - 0x8000 105C ---*/
    union _ubik2_irq IEN_IRQ;              /*--- 0x8000 1060 ---*/
    union _ubik2_irq IEN_FIRQ;             /*--- 0x8000 1064 ---*/
    union _ubik2_irq RAWIRQ;               /*--- 0x8000 1068 ---*/
    union _ubik2_irq STATIRQ;              /*--- 0x8000 106C ---*/
    union _ubik2_irq STATFIRQ;             /*--- 0x8000 1070 ---*/
    union _ubik2_irq IRQDMATRG;            /*--- 0x8000 1074 ---*/
    unsigned int Reserved2[2];             /*--- 0x8000 1078 - 0x8000 107C ---*/
    struct _ubik2_gpio_ctrl GPIO;          /*--- 0x8000 1080 - 0x8000 10AC ---*/
    union _ubik2_extlevel EXTLVL;          /*--- 0x8000 10B0 ---*/
    unsigned int Reserved3[3];             /*--- 0x8000 10B4 - 0x8000 10BC ---*/
    union _ubik2_pwmgmt PWMGMT;            /*--- 0x8000 10C0 ---*/
    unsigned int Reserved4[3];             /*--- 0x8000 10C4 - 0x8000 10CC ---*/

    union _ubik2_clkconfig CLKCONFIG;      /*--- 0x8000 10D0 ---*/
    union _ubik2_resetconfig RESETCONFIG;  /*--- 0x8000 10D4 ---*/
    unsigned int Reserved5[2];             /*--- 0x8000 10D8 - 0x8000 10DC ---*/
    union _ubik2_pllconfig PLLCONFIG;      /*--- 0x8000 10E0 ---*/
    unsigned int Reserved6[3];             /*--- 0x8000 10D8 - 0x8000 10DC ---*/
    volatile union _ubik2_bootconfig BOOTCONFIG;    /*--- 0x8000 10F0 ---*/
};

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
#define UBIK2_UARTBASE     ((volatile unsigned short *) (0x48000000 | 0x1000))
struct _ubik2_ioarea_uart {
#define UBIK2_UARTDR_OE                      (1 << 11)
#define UBIK2_UARTDR_BE                      (1 << 10)
#define UBIK2_UARTDR_PE                      (1 <<  9)
#define UBIK2_UARTDR_FE                      (1 <<  8)
    volatile unsigned short UARTDR;         /*--- RW	Data Read or Write include frame-error etc. ---*/	
    unsigned short Res1;
    volatile unsigned short UARTRSR_ECR;    /*--- RW	Receive status register/error clear register ---*/	
    unsigned short Res2[9];
#define UBIK2_UARTFR_CTS        (1 << 0)
#define UBIK2_UARTFR_DSR        (1 << 1)
#define UBIK2_UARTFR_DCD        (1 << 2)
#define UBIK2_UARTFR_BUSY       (1 << 3)
#define UBIK2_UARTFR_RXFE       (1 << 4)
#define UBIK2_UARTFR_TXFF       (1 << 5)
#define UBIK2_UARTFR_RXFF       (1 << 6)
#define UBIK2_UARTFR_TXFE       (1 << 7)
#define UBIK2_UARTFR_RI         (1 << 8)
    volatile unsigned short UARTFR;         /*--- RO	Flag register ---*/	
    unsigned short Res3[5];
    volatile unsigned short UARTIBRD;       /*--- RW	Integer baud rate div reg 16 Bit ---*/	
    unsigned short Res4;
    volatile unsigned short UARTFBRD;       /*--- RW	Fractional baud rate div reg 6 Bit ---*/
    unsigned short Res5;
#define UBIK2_UARTLCR_H_BRK             (1 << 0)
#define UBIK2_UARTLCR_H_PEN             (1 << 1)
#define UBIK2_UARTLCR_H_EPS             (1 << 2)
#define UBIK2_UARTLCR_H_STP2            (1 << 3)
#define UBIK2_UARTLCR_H_FEN             (1 << 4)
#define UBIK2_UARTLCR_H_WLEN_5BIT       (0 << 5)
#define UBIK2_UARTLCR_H_WLEN_6BIT       (1 << 5)
#define UBIK2_UARTLCR_H_WLEN_7BIT       (2 << 5)
#define UBIK2_UARTLCR_H_WLEN_8BIT       (3 << 5)
#define UBIK2_UARTLCR_H_SPS             (1 << 7)
    volatile unsigned short UARTLCR_H;      /*--- RW	Line control register (high byte) ---*/	
    unsigned short Res6;
#define UBIK2_UARTCR_UART_EN            (1 << 0)
#define UBIK2_UARTCR_UART_IRDA_EN       (1 << 1)
#define UBIK2_UARTCR_UART_IRDA_LOW_POW  (1 << 2)
#define UBIK2_UARTCR_UART_LOOP          (1 << 7)
#define UBIK2_UARTCR_UART_TXE           (1 << 8)
#define UBIK2_UARTCR_UART_RXE           (1 << 9)
#define UBIK2_UARTCR_UART_DTR           (1 << 10)
#define UBIK2_UARTCR_UART_RTS           (1 << 11)
#define UBIK2_UARTCR_UART_OUT1          (1 << 12)
#define UBIK2_UARTCR_UART_OUT2          (1 << 13)
#define UBIK2_UARTCR_UART_RTS_EN        (1 << 14)
#define UBIK2_UARTCR_UART_CTS_EN        (1 << 15)
    volatile unsigned short UARTCR;         /*--- RW	Control Register ---*/	
    unsigned short Res7;
#define UBIK2_UARTIFLS_RXIFLSEL(a)  ((a) << 3)	     
#define UBIK2_UARTIFLS_TXIFLSEL(a)  ((a) << 0)	     
    volatile unsigned short UARTIFLS;       /*--- RW	Irq FIFO level select regIrq mask set/clear ---*/
    unsigned short Res8;
#define UBIK2_UARTIMSC_RIMIM        (1 << 0) 
#define UBIK2_UARTIMSC_CTSMIM       (1 << 1) 
#define UBIK2_UARTIMSC_DCDMIM       (1 << 2) 
#define UBIK2_UARTIMSC_DSRMIM       (1 << 3) 
#define UBIK2_UARTIMSC_RXIM         (1 << 4) 
#define UBIK2_UARTIMSC_TXIM         (1 << 5) 
#define UBIK2_UARTIMSC_RTIM         (1 << 6) 
#define UBIK2_UARTIMSC_FEIM         (1 << 7) 
#define UBIK2_UARTIMSC_PEIM         (1 << 8) 
#define UBIK2_UARTIMSC_BEIM         (1 << 9) 
#define UBIK2_UARTIMSC_OEIM         (1 << 10) 
    volatile unsigned short UARTIMSC;       /*--- RW	Irq mask set/clear ---*/
    unsigned short Res9;
    volatile unsigned short UARTRIS;        /*--- RO	Raw Irq status ---*/
    unsigned short Res10;
    volatile unsigned short UARTMIS;        /*--- RO	masked Irq status ---*/
    unsigned short Res11;
#define UBIK2_UARTICR_RIMIC        (1 << 0) 
#define UBIK2_UARTICR_CTSMIC       (1 << 1) 
#define UBIK2_UARTICR_DCDMIC       (1 << 2) 
#define UBIK2_UARTICR_DSRMIC       (1 << 3) 
#define UBIK2_UARTICR_RXIC         (1 << 4) 
#define UBIK2_UARTICR_TXIC         (1 << 5) 
#define UBIK2_UARTICR_RTIC         (1 << 6) 
#define UBIK2_UARTICR_FEIC         (1 << 7) 
#define UBIK2_UARTICR_PEIC         (1 << 8) 
#define UBIK2_UARTICR_BEIC         (1 << 9) 
#define UBIK2_UARTICR_OEIC         (1 << 10) 
    volatile unsigned short UARTICR;        /*--- WO	irq clear register ---*/
    unsigned short Res12;
    volatile unsigned short UARTDMACR;      /*--- RW	DMA control register ---*/
};

#if defined(UBIK2_DECLARE_CONST)
/*--- 0x80001000 ---*/
struct _ubik2_ioarea_systemservices *const ubik2_ioarea_systemservices     = (struct _ubik2_ioarea_systemservices *const)(UBIK2_SYSTEMSERVICEBASE);
/*--- 0x48001000 ---*/
struct _ubik2_ioarea_uart *const ubik2_ioarea_uart                         = (struct _ubik2_ioarea_uart *const) UBIK2_UARTBASE;
#else/*--- #if defined(UBIK2_DECLARE_CONST) ---*/
extern struct _ubik2_ioarea_systemservices *const ubik2_ioarea_systemservices;
extern struct _ubik2_ioarea_uart *const ubik2_ioarea_uart;
#endif/*--- #else ---*//*--- #if defined(UBIK2_DECLARE_CONST) ---*/

#define UBIK2_BAUD(ProzessorTakt, Baud)      ((((ProzessorTakt) / (16 * (Baud)))) << 8) | \
                                             ((((ProzessorTakt) % (16 * (Baud))) * 4) / (Baud))

#if 0
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline void ubik2_uart_init(int processor_clock, int baudrate) {
    unsigned int Baud;
    unsigned short Dummy;

	Baud = UBIK2_BAUD(processor_clock, baudrate);

    ubik2_ioarea_uart->UARTCR    = 0;       /*--- disable UART ---*/        
    ubik2_ioarea_uart->UARTDMACR = 0;       /*--- disable DMA if enabled ---*/

	ubik2_ioarea_systemservices->GPIO.GPDIS[0] |= (UBIK2_GPDIS0_URXD_I | UBIK2_GPDIS0_UTXD_O); /*--- enable Zweitfunktion ---*/

	while (!(ubik2_ioarea_uart->UARTFR & (UBIK2_UARTFR_TXFE | UBIK2_UARTFR_RXFE))) {
        Dummy = ubik2_ioarea_uart->UARTDR;                      /*--- wait for end of reception of the current character ---*/
    }
    ubik2_ioarea_uart->UARTLCR_H = 0;                            /*--- Flush FIFO ---*/

    ubik2_ioarea_uart->UARTIBRD  = Baud >> 8;                   
    ubik2_ioarea_uart->UARTFBRD  = Baud & 0xFF;                  /*--- Baud VOR LCR_H setzen !!! ---*/
    ubik2_ioarea_uart->UARTLCR_H = UBIK2_UARTLCR_H_WLEN_8BIT |   /*--- non parity, 8 databits 1 stopbit ---*/
                                   UBIK2_UARTLCR_H_FEN;          /*--- FIfOs enabled ---*/             
                                                
	ubik2_ioarea_uart->UARTICR   = (unsigned short)-1; 			 /*--- clear all irq ---*/
	ubik2_ioarea_uart->UARTIMSC  = 0; 			   				 /*--- mask all irq ---*/
    ubik2_ioarea_uart->UARTCR    = UBIK2_UARTCR_UART_EN  |          
                                   UBIK2_UARTCR_UART_TXE |
                                   UBIK2_UARTCR_UART_RXE;        /*--- enable UART with --*/        
	ubik2_ioarea_uart->UARTDR    = 0;                            /*--- clear last break ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static inline void ubik2_uart_putc(unsigned char ch) {
#if 1
    while(ubik2_ioarea_uart->UARTFR & UBIK2_UARTFR_TXFF) ;
    ubik2_ioarea_uart->UARTDR = (unsigned char)ch;
#else 
    /*--- unperformante aber "alle Zeichen rausschickende" Version ---*/
    ubik2_ioarea_uart->UARTDR = (unsigned char)ch;
    for(;;) {
        if(ubik2_ioarea_uart->UARTFR & UBIK2_UARTFR_TXFE) {
            break;
        }
    }
#endif
}
#endif
#endif
		
#define PIO(i)		(1<<i)

#endif  /* _ASM_ARCH_HARDWARE_H */

