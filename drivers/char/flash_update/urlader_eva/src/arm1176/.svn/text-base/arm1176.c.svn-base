/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "arm1176.h"
#include "led.h"
#include "urlader_config.h"
#include "hw.h"
#include "psc.h"
#include "hw_timer.h"
#if 0
#include "sio.h"
#include "hw_clock.h"
#endif
#include "hw_gpio.h"

#include "memory.h"
#include "support.h"
#include "srloader.h"
#include "main.h"
#include "flash16.h"
#include "xmac.h"

/*--- #define USE_MMU ---*/

#ifndef NDEBUG
/*--- #define DEBUG ---*/
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_ARM1176(args...)    /*--- DebugPrintf(args) ---*/
#if defined(USE_MMU)
#define DBG_MMU(args...)    /*--- DebugPrintf(args) ---*/
#endif /*--- #if defined(USE_MMU) ---*/
#else
#define DBG_ARM1176(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_LED(args...)    
#if defined(USE_MMU)
#define DBG_MMU(args...)    
#endif /*--- #if defined(USE_MMU) ---*/
#endif

#define CONFIG_LED_COUNT 32

/*------------------------------------------------------------------------------------------*\
 * LEDs
 *    12    7    5    3   21    grün        Puma
 * |---o----o----o----o----o------------|
 *    13    4    6    8   22    rot
\*------------------------------------------------------------------------------------------*/

#define MAX_LED_CONFIGS     1
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<21)|(1<<3)|(1<<5)|(1<<7)|(1<<12)|(1<<22)|(1<<4)|(1<<6)|(1<<8)|(1<<13), 12, 22, 0},     /*--- Puma ---*/
          /*--- grün ---*/                     /*--- rot ---*/
};

struct _led_ led;

volatile struct timer       *const TIMER0 = (struct timer *)&(*(volatile unsigned int *)(AVALANCHE_TIMER0_BASE));
volatile struct watchdog    *const WATCHDOG = (struct watchdog *)&(*(volatile unsigned int *)(AVALANCHE_WATCHDOG_TIMER_BASE));
volatile struct gpio_regs   *const GPIO   = (struct gpio_regs *)&(*(volatile unsigned int *)(AVALANCHE_GPIO_BASE));
volatile struct psc_regs    *const PSC    = (struct psc_regs *)&(*(volatile unsigned int *)(AVALANCHE_PSC_BASE));

extern struct _urlader_config_ *urlader_config;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * für die libgcc.a
\*------------------------------------------------------------------------------------------*/
void raise(unsigned int signal) {

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_set(unsigned int leds, unsigned int on_off) {

    int k,i = 0, index;
    unsigned int led_bitmask;

    led_bitmask = leds;
    /*--- nur leds schalten, die auch physikalisch vorhanden sind ---*/
    if (leds & ALL_LED)
        led_bitmask = led_config[led.config_index].gpio;

    DBG_LED("[led_set] led_bitmask 0x%x on_off %d\n", led_bitmask, on_off);
    DBG_LED("[led_set] i %d\n", i);
    for (k=0;k<32;k++) {
        if (led_bitmask & 1) {
            if (i<32) {
                switch (i) {
                    case POWER_LED_MAPPING:
                        DBG_LED("set POWER_LED ");
                        index = led_config[led.config_index].index_power;
                        break;
                    case INFO_LED_MAPPING:
                        DBG_LED("set INFO_LED ");
                        index = led_config[led.config_index].index_info;
                        break;
                    default:
                        index = i;
                        break;
                }
            } else {
                index=i;
            }
            switch (on_off) {
                case LED_ON:
                case LED_OFF:
                    DBG_LED("%d %s\n", index, on_off ? "on": "off");
                    led.status[index].on_off = on_off;
                    break;
                case LED_TOGGLE:
                    DBG_LED("toggle\n");
                    led.status[index].on_off ^= 1;
                    break;
            }
            if (led.status[index].set)
                led.status[index].set(index);
        }
        led_bitmask >>= 1;
        i++;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void led_toggle(unsigned int leds) {

    DBG_LED("[led_toggle] 0x%x\n", leds);
    led_set(leds, LED_TOGGLE);
}

/*------------------------------------------------------------------------------------------*\
 * die Power-Led liegt im Moment immer an Position 0 und wird invers angesteuert
\*------------------------------------------------------------------------------------------*/
void led_gpio_load(unsigned int index) {

    int on_off = led.status[index].on_off;

    DBG_LED("[led_gpio_load] index %d on_off %d\n", index, led.status[index].on_off);
    if (on_off)     /*--- led on ---*/
        GPIO->out &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         
        GPIO->out |=  (1<<index);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_led(void) { 

    int i;

#if 0
    HWRevision = get_HWRevision();

    switch (HWRevision) {
        case 135:                       /*--- W920 ---*/
            led.config_index = 1;
            break;
        case 136:
            led.config_index = 2;
            break;
        case 138:
            led.config_index = 3;
            break;
        case 143:
            led.config_index = 4;
            break;
        default:
            led.config_index = 0;
            break;
    }
#endif
    led.config_index = 0;           /*--- wir haben aktuell nur eine Box ---*/
    
    DBG_LED("using led.config_index %d\n", led.config_index);
    for (i=0;i<32;i++) {
        if ( led_config[led.config_index].gpio & (1<<i) ) {
            DBG_LED("led_config[%d].gpio 0x%x ", led.config_index, led_config[led.config_index].gpio & (1<<i));
            led.status[i].set = led_gpio_load;
            DBG_LED("led.status[%d].set gpio\n", i);
        }
    }

    /*--- GPIOs einstellen ---*/
    DBG_LED("[init_led] %d gpios 0x%x\n", led.config_index, led_config[led.config_index].gpio);
    GPIO->enable  |=   led_config[led.config_index].gpio; 
    GPIO->dir &= ~(led_config[led.config_index].gpio);

    /*--- alle LEDs kurz aufleuchten lassen ---*/
    led_set(ALL_LED, LED_ON);
    delay(5000000);
    led_set(ALL_LED, LED_OFF);

}

/*------------------------------------------------------------------------------------------*\
 * Reset out specified module using PSC
\*------------------------------------------------------------------------------------------*/
int psc_enable_module (int module_id) {
    volatile unsigned int* module_reg = (volatile unsigned int *)REG_PSCMDCTL(module_id); 
    
    /* Set Next state as Enabled for the module */
    *module_reg = (*module_reg & 0xffffffe0) | 0x03;
    
    /* Enable the Power Domain Transition Command */
    *(volatile unsigned int *)(REG_PSCPTCMD) = 1;

    /* Check for Transition Complete(PTSTAT) */
    while (*(volatile unsigned int *)(REG_PSCPTSTAT) & 1);

    return(0);
}

/*------------------------------------------------------------------------------------------*\
 * Power down specified module using PSC
\*------------------------------------------------------------------------------------------*/
int psc_disable_module (int module_id) {
    volatile unsigned int* module_reg = (volatile unsigned int *)REG_PSCMDCTL(module_id); 
    
    /* Set Next state as Disabled for the module */
    *module_reg = (*module_reg & 0xffffffe0) | 0x02;
    
    /* Enable the Power Domain Transition Command */
    *(volatile unsigned int *)(REG_PSCPTCMD) = 1;

    /* Check for Transition Complete(PTSTAT) */
    while (*(volatile unsigned int *)(REG_PSCPTSTAT) & 1);

    return(0);
}

/*------------------------------------------------------------------------------------------*\
 * alle benötigten Module einschalten   Description:  Enable all PSC domains
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    int psc_init_dev[] = {  
                            LPSC_DSPSS,
                            LPSC_CPSPDMA,
                            LPSC_CPGMAC, 
                            LPSC_MDIO, 
                            LPSC_DDREMIF, 
                            LPSC_MCDMA,
                            LPSC_DOCSIS,
                            LPSC_DDRPHY, 
                            LPSC_EMIF_VRST, 
#if defined(USE_DEMOBOARD)
                            LPSC_UART1, 
#else
                            LPSC_GROUP1, 
#endif
                            LPSC_GPIO,
                            LPSC_TIMER0,
                            LPSC_CPPI41,
                            (-1)};
    int i = 0;

    /*------------------------------------------------------------------------------------------*\
     * This function turns on all clocks in the ALWAYSON and DSP Power Domains.  
     * Note this function assumes that the Power Domains are already on.
    \*------------------------------------------------------------------------------------------*/
    while (psc_init_dev[i] >= 0) {
        PSC->mdctl[psc_init_dev[i++]] |= 0x3;
    }

    /*--- Set PTCMD.GO0 to 0x1 to initiate the state transtion for Modules in the ALWAYSON Power Domain ---*/
    PSC->ptcmd = 1;

    /*--- Wait for PTSTAT.GOSTAT0 to clear to 0x0 ---*/
    while (PSC->ptstat & 1) ;

}

/*------------------------------------------------------------------------------------------*\
 * Initialisierung der GPIOs usw
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

    /*--- 100MHz Eingangsfrequenz (ARMPLL * 16)/4 ---*/
    TIMER0->tctrl.Register = 0;                  /*--- reset timer12 & timer34 ---*/
    TIMER0->tload.Bits.value = (-1);             /*--- muss gesetzt sein ---*/ 
    TIMER0->tctrl.Register = (1<<15)|(0xC<<2)|(1<<1)|1;  /*--- start Timer divide by 8192, autoload ---*/

    GPIO->enable &= ~((1<<10)|(1<<11));     /*--- UART ---*/

#if defined(USE_MMU) 
    mmu_enable();
#else
    /*--- icache_enable(); ---*/
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned long long int timer_value;
unsigned int t_get(void) {

    timer_value = (timer_value & 0xFFFFFFFFFFFF0000ULL) | (unsigned long long int)((~TIMER0->tvalue.Bits.value) & 0xFFFF);
    timer_value += (unsigned long long int)(TIMER0->tirq.Bits.active << 16);

    TIMER0->tirq.Bits.active = 1;

    /*--- DebugPrintf("[timer] 0x%lx%08x ", (unsigned int)(timer_value >> 32), (unsigned int)(timer_value & ((1ULL << 32) - 1))); ---*/
       
    /*------------------------------------------------------------------------------------------*\
     * timer_value * 8192 / 100000000 * 1000 für eine Ausgabe in ms
    \*------------------------------------------------------------------------------------------*/
    return (unsigned int)((timer_value * 5369ULL) >> 16);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetPLLClock(unsigned int pll_offset) {

    unsigned int pllmul = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+ARM_PLLM_OFFSET)) & 0x3F;
    unsigned int plldiv = *((volatile unsigned int *)(AVALANCHE_ARM_PLL_BASE+pll_offset)) & 0x1F;
    return (((pllmul+1) * MHZ(25)) / (plldiv+1));

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {
    
    return GetPLLClock(ARM_PLLDIV1_OFFSET);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    return GetPLLClock(ARM_PLLDIV4_OFFSET);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] Puma on %dMHz System on %dMHz\n", 
            GetCPU_Clock()/MHZ(1), GetSystem_Clock()/MHZ(1));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void xilinx_reset(void) {

    /*--- reset Xilinx ---*/ 
    *((volatile unsigned int *)(REG_GPIOEN))  |= (1<<9);     /* Enable */
    *((volatile unsigned int *)(REG_GPIOOUT))  &= ~(1<<9);   /* Low */
    *((volatile unsigned int *)(REG_GPIODIR))  &= ~(1<<9);   /* Out */

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int is_Vlynq_Eeprom_Boot(void) {
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void board_ether_init (void) {

    /*--- Put AUX GPIO pins in functional mode for GMII (19 to 26) ---*/
    *((volatile unsigned int *)(REG_AUX_GPIOEN))  &= ~(0xff<<19);         
    
    /*--- Set GPIO14 in out mode for PHY reset control ---*/ 
    *((volatile unsigned int *)(REG_GPIOEN))  |= (1<<14);     /* Enable */
    *((volatile unsigned int *)(REG_GPIODIR))  &= ~(1<<14);   /* Out */
    
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reset_ether_phy (int fReset) {

    /*--- TODO : PSC control calls are put inside this function to isolate ethernet driver from specifics, need to find proper location. ---*/
    if (fReset) {
        /*--- PHY in reset ---*/
        GPIO->dir &= ~(1<<28);
        GPIO->out &= ~(1<<28);

        delay (50000);    /* Minimum 20us delay */
        
        psc_disable_module (LPSC_CPGMAC);
        psc_disable_module (LPSC_MDIO);
    } else {
        psc_enable_module (LPSC_MDIO);
        psc_enable_module (LPSC_CPGMAC);
        
        /*--- PHY out of  reset ---*/
        GPIO->dir &= ~(1<<28);
        GPIO->out &= ~(1<<28);
        delay(5000000);
        GPIO->out |= (1<<28); 

        delay(5000000);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

    board_ether_init();
#if 0
    reset_ether_phy(1);
    delay(10000);
    reset_ether_phy(0);
#else
    GPIO->dir &= ~(1<<28);
    GPIO->out &= ~(1<<28);
    delay(5000000);
    GPIO->out |= (1<<28); 
#endif

}

void Cpmac_Shutdown (void);
void shutdown_phy(void) {

    DebugPrintf("\n[ETH:] reset phy\n");
    reset_ether_phy(1);

    DebugPrintf("\n[ETH:] reset RX / TX queues\n");
    Cpmac_Shutdown(); /*--- TX / RX queues resetten ---*/

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reboot(void) {

    WATCHDOG->disablelock.Register = 0x7777;
    WATCHDOG->disablelock.Register = 0xCCCC;
    WATCHDOG->disablelock.Register = 0xDDDD;
    WATCHDOG->disable.Bits.reset = 0x1;

    while(1);                                   /*--- hier kurz warten ---*/ 

}

/*------------------------------------------------------------------------------------------*\
 * read co-processor 15, register #1 (control register)
\*------------------------------------------------------------------------------------------*/
static unsigned long read_p15_c1 (void) {

	unsigned long value;

	__asm__ __volatile__(
		"mrc	p15, 0, %0, c1, c0, 0   @ read control reg\n"
		: "=r" (value)
		:
		: "memory");

#ifdef MMU_DEBUG
	printf ("p15/c1 is = %08lx\n", value);
#endif
	return value;
}

unsigned long read_p15_c0 (void) {

	unsigned long value;

	__asm__ __volatile__(
		"mrc	p15, 0, %0, c1, c0, 0   @ read cachetype reg\n"
		: "=r" (value)
		:
		: "memory");

	DebugPrintf ("p15/c1 is = %08lx\n", value);
	return value;
}

/*------------------------------------------------------------------------------------------*\
 * write to co-processor 15, register #1 (control register)
\*------------------------------------------------------------------------------------------*/
#if defined(USE_MMU)
static void write_p15_c1 (unsigned long value) {

#ifdef MMU_DEBUG
	printf ("write %08lx to p15/c1\n", value);
#endif
	__asm__ __volatile__(
		"mcr	p15, 0, %0, c1, c0, 0   @ write it back\n"
		:
		: "r" (value)
		: "memory");

	read_p15_c1 ();
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/* See also ARM Ref. Man. */
#define C1_MMU		(1<<0)		/* mmu off/on */
#define C1_ALIGN	(1<<1)		/* alignment faults off/on */
#define C1_DC		(1<<2)		/* dcache off/on */
#define C1_WB		(1<<3)		/* merging write buffer on/off */
#define C1_BIG_ENDIAN	(1<<7)	/* big endian off/on */
#define C1_SYS_PROT	(1<<8)		/* system protection */
#define C1_ROM_PROT	(1<<9)		/* ROM protection */
#define C1_IC		(1<<12)		/* icache off/on */
#define C1_HIGH_VECTORS	(1<<13)	/* location of vectors: low/high addresses */
#define RESERVED_1	(0xf << 3)	/* must be 111b for R/W */

/*------------------------------------------------------------------------------------------*\
 * this function is called just before we call linux it prepares the processor for linux
\*------------------------------------------------------------------------------------------*/
int cleanup_before_linux (void) {
#if defined(USE_MMU)

	unsigned long i;

	/* turn off I/D-cache */
	asm ("mrc p15, 0, %0, c1, c0, 0":"=r" (i));
	i &= ~(C1_DC | C1_IC);
	asm ("mcr p15, 0, %0, c1, c0, 0": :"r" (i));

	/* invalidate I/D-cache */
	i = 0;
	asm ("mcr p15, 0, %0, c7, c7, 0": :"r" (i));

#endif
	return (0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void icache_enable (void) {
#if defined(USE_MMU)
	unsigned int reg;

	reg = read_p15_c1 ();		/* get control reg. */
	delay(100);
	write_p15_c1 (reg | C1_IC);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void icache_disable (void) {
#if defined(USE_MMU)
	unsigned int reg;

	reg = read_p15_c1 ();
	delay(100);
	write_p15_c1 (reg & ~C1_IC);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int icache_status (void) {
#if defined(USE_MMU)
	return (read_p15_c1 () & C1_IC) != 0;
#else
    return 0;
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dcache_enable (void) {
#if defined(USE_MMU)
	unsigned int reg;

	reg = read_p15_c1 ();	/* get control reg. */
	delay(100);
	write_p15_c1 (reg | C1_DC);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dcache_disable (void) {
#if defined(USE_MMU)
	unsigned int reg;

	reg = read_p15_c1 ();
	delay(100);
	write_p15_c1 (reg & ~C1_DC);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int dcache_status (void) {
	return(read_p15_c1 () & C1_DC) != 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(USE_MMU)
static unsigned int  *MMU_Level1Table;
static unsigned int  *MMU_Level2Table;
static unsigned char *MMU_FlushRegion;

#if defined(BOOT)
#define ROM_ACCESS          (0x12 | (0x00 << 5) | (0x03 << 10))   /*--- Domain=0, C=0, B=0, AP=11 ---*/
#else /*--- #if defined(BOOT) ---*/
#define ROM_ACCESS          (0x1A | (0x00 << 5) | (0x03 << 10))   /*--- Domain=0, C=1, B=0, AP=11 ---*/
#endif /*--- #else ---*/ /*--- #if defined(BOOT) ---*/

#define NO_ACCESS           (0x00 | (0x00 << 5) | (0x00 << 10))   /*--- Domain=0, C=0, B=0, AP=00 (Fault) ---*/
#define IO_ACCESS           (0x12 | (0x00 << 5) | (0x03 << 10))   /*--- Domain=0, C=0, B=0, AP=11 ---*/
/*--- #define DRAM_ACCESS         (0x1E | (0x00 << 5) | (0x03 << 10)) ---*/   /*--- Domain=0, C=1, B=1. AP=11 ---*/
#define DRAM_ACCESS         (0x1A | (0x00 << 5) | (0x03 << 10))   /*--- Domain=0, C=1, B=0. AP=11 ---*/

#define TO_TABLE_2          (0x11 | (0x00 << 5))                  /*--- Domain=0, C=x, B=x ---*/

#define ROM_ACCESS_2        (0x0A | (0x00 << 4) | (0x00 << 6) | (0x00 << 8) | (0x00 << 10))   /*--- Small, C=1, B=0, AP0=00 AP1=00 AP2=00 AP3=00 ---*/
#define NO_ACCESS_2         (0x00 | (0x00 << 4) | (0x00 << 6) | (0x00 << 8) | (0x00 << 10))   /*--- Fault, C=0, B=0, AP0=00 AP1=00 AP2=00 AP3=00 ---*/
#define IO_ACCESS_2         (0x02 | (0x03 << 4) | (0x03 << 6) | (0x03 << 8) | (0x03 << 10))   /*--- Small, C=0, B=0, AP0=11 AP1=ll AP2=ll AP3=ll ---*/
#define DRAM_ACCESS_2       (0x0E | (0x03 << 4) | (0x03 << 6) | (0x03 << 8) | (0x03 << 10))   /*--- Small, C=1, B=1. AP0=11 AP1=ll AP2=ll AP3=ll ---*/

int RealtoVirtualLevel1(unsigned int RealStartAdr, unsigned int RealEndAdr, unsigned int VirtualAdr, unsigned int SectionTyp, unsigned int splitt_to_level2) {

    /*--- immer mindestens eine Section ---*/
    for( ;  RealStartAdr < RealEndAdr ; ) {
        if(splitt_to_level2 == TRUE) {
            unsigned int Count;
            unsigned int Real = RealStartAdr; /*--- wir beginnen mit einem neuen MByte ---*/
            MMU_Level1Table[VirtualAdr >> 20] = (unsigned int)MMU_Level2Table | TO_TABLE_2;

#if defined(DEBUG_MMU)
            DebugPrintf("New Level 2 Table from %x\n", (unsigned int)MMU_Level2Table);
#endif /*--- #if defined(DEBUG_MMU) ---*/

            for(Count = 0 ; Count < 256 ; Count++) {
                *MMU_Level2Table++ = Real | SectionTyp;
                Real += 0x1000;
            }
            RealStartAdr += (1 << 20), VirtualAdr += (1 << 20);
        } else {
            MMU_Level1Table[VirtualAdr >> 20] = RealStartAdr | SectionTyp;
            RealStartAdr += (1 << 20), VirtualAdr += (1 << 20);
        }
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wir nutzen nur die Level1Table, diese liegt im Speicher vor dem Urlader an 0x805F0000
\*------------------------------------------------------------------------------------------*/
extern unsigned int RAM_START;
void mmu_enable (void) {

    unsigned char *MMU_Table = (unsigned char *)&RAM_START - (1<<16) - 0x700;   /*--- 0x805F0000 ---*/
    unsigned int tmp;
    unsigned int   MMU_ControlMode;
 
    DBG_MMU("[mmu_enable] 0x%x\n", MMU_Table);

    MMU_Level1Table = (unsigned int *)(MMU_Table + 0x0000);   /*--- 16 KByte für Level 1 Tables ---*/
    MMU_Level2Table = (unsigned int *)(MMU_Table + 0x4000);   /*--- 48 KByte für Level 2 Tables ---*/
    MMU_FlushRegion = (unsigned char *)(MMU_Table + 0xE000);   /*---  8 KByte für FlushRegion    ---*/

    /*--- Initialise Translation Table Base reg. ---*/
	asm ("mcr p15, 0, %0, c2, c0, 0": :"r" (MMU_Level1Table));

    tmp = -1;
    /*--- Initialise Domain Access Control ---*/
	asm ("mcr p15, 0, %0, c3, c0, 0": :"r" (tmp));        /*--- all Domains -Manager- ---*/

    DBG_MMU("[clear mmu table]\n");
    memset(MMU_Level1Table, 0, 0x4000);

    /*--- internal RAM + Config-Registers ---*/
    RealtoVirtualLevel1(0x00000000, 0x02000000, 0x00000000, IO_ACCESS, FALSE);
    /*--- FLASH ---*/
    RealtoVirtualLevel1(0x02000000, 0x04000000, 0x02000000, IO_ACCESS, FALSE);
    /*--- DDR-RAM ---*/
    RealtoVirtualLevel1(0x80000000, 0x90000000, 0x80000000, DRAM_ACCESS, FALSE);

    DBG_MMU("[mmu_enable] start ");

	asm ("mrc p15, 0, %0, c1, c0, 0":"=r" (MMU_ControlMode));
    MMU_ControlMode |= (C1_MMU + C1_IC + C1_DC);
	asm ("mcr p15, 0, %0, c1, c0, 0": :"r" (MMU_ControlMode));
    asm ("nop");
    asm ("nop");
    asm ("nop");
    asm ("nop");
    
    DBG_MMU("fertig\n");
}
#endif

/*------------------------------------------------------------------------------------------*\
 * Auswahl der aktiven Kernelpartition
\*------------------------------------------------------------------------------------------*/
void set_mtd_fs_start(void) {

    unsigned int mtd;
    char *p = sys_getenv("linux_fs_start");

    if (p && (myatox(p, &mtd))) {

        switch (mtd) {
            case 0:
                urlader_mtds[1].start = SPI_MM0_BASE + urlader_mtds[2].size;
                break;
            case 1:
                urlader_mtds[1].start = SPI_MM1_BASE + urlader_mtds[2].size + (2 * urlader_mtds[3].size);
                break;
            default:
                DebugPrintf("<Error: undefinierter Eintrag linux_fs_start>\n");
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int flash_size_error(void) {

    if (getflashsize() != urlader_config->flashsize) {
        DebugPrintf("<ERROR ungueltige Flashsize>");
        return 1;             /*--- die INFO- LED zeigt Fehler ---*/
    }
    return 0;

}

/*------------------------------------------------------------------------------------------*\
 * die adressen der WLAN- + DECT-Config werden ein Array kopiert und dem Kernel in argv[3]
 * übergeben
\*------------------------------------------------------------------------------------------*/
#define ARM1176_MAX_CONFIG_ENTRIES 8
struct kernel_args kernel_args;
unsigned int config_vars[ARM1176_MAX_CONFIG_ENTRIES];

int setup_config_vars(void) {

    unsigned int offset=0, i=0;
    struct wlan_dect_config config;

    DBG_ARM1176("[setup_config_vars] URLADER_CONFIG_II_BASE 0x%x\n", URLADER_CONFIG_II_BASE);

    while (i<ARM1176_MAX_CONFIG_ENTRIES) {
        memcpy(&config, (unsigned char *)(FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset), sizeof(struct wlan_dect_config));

        DBG_ARM1176("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);

        switch (config.Version) {
            case 0x01:
            case 0x02:
                DBG_ARM1176("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);
                switch(config.Type) {
                    case WLAN:
                    case DECT:
                    case WLAN2:
                    case DOCSIS:
                    case ZERTIFIKATE:
                        if (!(config.Len > (URLADER_CONFIG_II_SIZE - offset))) {
                            /*--- config_vars[i] = FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset; ---*/
                            config_vars[i] = URLADER_CONFIG_II_BASE + offset;
                            offset += config.Len + sizeof(struct wlan_dect_config);
                            DBG_ARM1176("[setup_config_vars] config_vars[%d] 0x%x offset 0x%x\n", i, config_vars[i], offset);
                            i++;
                        } else
                            return 0;
                        break;
                    default:
                        return 0;
                }
                break;
            case 0xff:
                if (config.Type == EMPTY)
                    return i;
                else
                    return 0;
            default:
                return 0;
        }
    }
    return i;
}

/*------------------------------------------------------------------------------------------*\
 * wir bauen im RAM eine Liste mit Kernelparametern und übergeben diese im Register r2
 * siehe kernel/Dokumentation/Booting
 * wir setzen die Tagliste auf 0x80000100 und hoffen dass die Liste dort nicht überschrieben
 * wird, im Moment steht in arch/arm/kernel/setup.c eine Liste fest im Code, die von uns 
 * überschrieben wird
\*------------------------------------------------------------------------------------------*/
#define u32     unsigned int
#define u16     unsigned short
#define u8      unsigned char

#define MEM_SIZE    0
#define PHYS_OFFSET AVALANCHE_SDRAM_BASE
#include "asm/setup.h"
#include "env.h"
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
struct init_tags {
	struct tag_header   hdr1;
	struct tag_core     core;
	struct tag_header   hdr2;
	struct tag_mem32    mem;                  
    struct tag_header   hdr3;
    struct tag_envp     envp;
	struct tag_header   hdr4;
    struct tag_cmdline  cmdline;
    struct tag_header   hdr5;                   /*--- Ende ---*/
} kernel_tags = {
	{ tag_size(tag_core), ATAG_CORE },
	{ 1, PAGE_SIZE, 0xff },
	{ tag_size(tag_mem32), ATAG_MEM },          /*--- DDR-RAM ---*/
	{ MEM_SIZE, PHYS_OFFSET },
	{ tag_size(tag_envp), ATAG_ENVP },          /*--- Pointer Environment ---*/
    { (unsigned int)env_vars },                 
	{ tag_size(tag_cmdline), ATAG_CMDLINE },    /*--- CMD_Line ---*/
    { {0} },                                    /*--- hier erstmal nur einen Platzhalter ---*/
    { 0, ATAG_NONE }
};

struct avm_tag_wlan_dect_conf {
	struct tag_header           hdr;
	struct tag_wlan_dect_conf   wlan_dect_conf;
};

struct init_tags *create_kernel_list (unsigned int memsize) {

    static struct init_tags *init_tags = (struct init_tags *)(DRAM_BASE_ADDRESS + 0x100);
    char *kernel_args[2] = {"kernel_args", "kernel_args1", };
    char *p, *pcmd, *ptag_cmdline;
    unsigned int i;
    int wlan_dect_configs;
    struct tag_header  *pcmdline_headertag;

    kernel_tags.mem.size = memsize;
    memcpy(init_tags, &kernel_tags, sizeof(kernel_tags));

    pcmdline_headertag = &init_tags->hdr4;                  /*--- initialisieren cmdline ---*/
    ptag_cmdline = pcmd = init_tags->cmdline.cmdline;

    wlan_dect_configs = setup_config_vars();    /*--- zusammensuchen der Configwerte ---*/
    if (wlan_dect_configs) {
        struct avm_tag_wlan_dect_conf  header;
        struct tag_header              tmp;     /*--- zwischenspeicher für cmdline-Header ---*/

        header.hdr.size = tag_size(tag_wlan_dect_conf);
        header.hdr.tag  = ATAG_WLAN_DECT_CONF;
        /*------------------------------------------------------------------------------------------*\ 
         * die Werte müssen dem Kernel mit übergeben werden
         * dazu verschieben wir die Commandline nach hinten und setzen neue Tags ein
        \*------------------------------------------------------------------------------------------*/
        pcmd = (char *)&init_tags->hdr4;
        memcpy(&tmp, pcmd, sizeof(struct tag_header));      /*--- alten cmdline-Header-Tag sichern ---*/
        for (i=0;i<wlan_dect_configs;i++) {
            header.wlan_dect_conf.address = config_vars[i];
            memcpy(pcmd, &header, sizeof(struct avm_tag_wlan_dect_conf));
            pcmd += sizeof(struct avm_tag_wlan_dect_conf);
        }
        memcpy(pcmd, &tmp, sizeof(struct tag_header));      /*--- cmdline-Header wieder einfügen ---*/
        pcmdline_headertag = (struct tag_header *)pcmd;
        ptag_cmdline = pcmd += sizeof(struct tag_header);   /*--- die neue Position der Cmdline ---*/
        *pcmd = 0;                                          /*--- damit strcat funktioniert ---*/
    }

    /*--- nun noch die cmdline ---*/
    for (i=0;i<2;i++) {
        p = sys_getenv(kernel_args[i]);
        if (p) {
            if (pcmd[0])
                strcat(pcmd, " ");
            strcat(pcmd, p);
        }
    }
    if (kernel_args_tmp[0]) {
        strcat(pcmd, " ");
        strcat(pcmd, kernel_args_tmp);
    }

    strcat(pcmd, " console=ttyS0,115200n81");

    pcmd = ptag_cmdline;
    while (*pcmd) {        /*--- wir haben irgendwas als cmdline ---*/
        if (*pcmd != '&')
            pcmd++;
        else
            *pcmd++ = ' ';
    }
            
    if (pcmd != ptag_cmdline) {
        pcmdline_headertag->size = strlen(ptag_cmdline) + sizeof(struct tag_header);
        pcmdline_headertag->size += 3;      /*--- 4 Byte align ---*/
        pcmdline_headertag->size >>= 2;     /*--- size entspricht sizeof(unsigned int) ---*/
        memset(pcmd, 0, sizeof(struct tag_header)*2);     /*--- Endmarker neu setzen ---*/
    }

    return init_tags;
};

/*------------------------------------------------------------------------------------------*\
 * Zusammenfassung aller Funktionen um den Kernel auf Davinci starten zu können
 * 1. Filesytem laden
 * 2. kernel_tags bauen
 * 3. MMU ausschalten und Cache flushen
 * ACHTUNG: Flashsize wird nicht im TFFS umgesetzt, um das schreiben bei jedem Starten der
 *          Box zu vermeiden
\*------------------------------------------------------------------------------------------*/
struct kernel_args kernel_args;
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int load_from) {

    unsigned int memsize, fs_start;
    char *str_mtd_ram = "mtdram1=";

    memsize = urlader_config->memsize;
    if (load_from == (-1)) {
        if (myatox(&kernel_args_tmp[strlen(str_mtd_ram)], &fs_start)) {
            /*--- DebugPrintf("[prepare_kernel_start] memstart 0x%x 0x%x\n", fs_start, DRAM_BASE_ADDRESS); ---*/
            memsize -= (DRAM_BASE_ADDRESS + urlader_config->memsize - fs_start);
            memsize &= ~((1<<20)-1);                    /*--- 1MB aligned ---*/
        }
    }
    /*--- DebugPrintf("[prepare_kernel_start] memsize 0x%x\n", memsize); ---*/

    FlushDCache();
    cleanup_before_linux();
    
    kernel_args.configp = (unsigned int **)create_kernel_list(memsize);

    return &kernel_args;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int load_kernel(int mtd_index, unsigned int *start_address) {

    unsigned int address = urlader_mtds[mtd_index].start;
    unsigned int len = urlader_mtds[mtd_index].size; 

    *start_address = imageloader((unsigned char *)address, len, NO_TEST_IMAGE);

    if (*start_address && (*start_address != 1)) {
        return 0;
    }


    return ERROR_LED_FIRMWARE_ILLEGAL_CONFIG;
}

/*------------------------------------------------------------------------------------------*\
 *  sichern der Urladerconfig und initialisieren aller wichtigen Parameter
\*------------------------------------------------------------------------------------------*/
extern struct _save_urlader_config_ save_urlader_config;
struct _urlader_config_ *save_urlader_configuration(void) {

    unsigned int *tmp = (unsigned int *)&save_urlader_config.data[URLADER_CONFIG_SIZE];

    save_urlader_config.start_addr = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE;

    save_urlader_config.end_addr = save_urlader_config.start_addr + URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;
    save_urlader_config.size = URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;

    memcpy(save_urlader_config.data, (unsigned char *)save_urlader_config.start_addr, URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4);
    *tmp = 0xFFFFFFFF;  /*--- damit addr_tab_urlader_config nachträglich neu geschrieben werden kann ---*/

    return (struct _urlader_config_ *)save_urlader_config.data;
}

