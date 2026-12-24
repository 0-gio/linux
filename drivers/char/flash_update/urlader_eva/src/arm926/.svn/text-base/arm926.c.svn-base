/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "arm926.h"
#include "led.h"
#include "urlader_config.h"
#include "hw.h"
#include "psc.h"
#include "sio.h"
#include "hw_clock.h"
#include "hw_timer.h"
#include "arm926_gpio.h"
#include "system_module.h"

#include "memory.h"
#include "support.h"
#include "srloader.h"
#include "main.h"
#include "i2c.h"

#define USE_MMU

#ifndef NDEBUG
/*--- #define DEBUG ---*/
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#if defined(USE_MMU)
#define DBG_MMU(args...)    /*--- DebugPrintf(args) ---*/
#endif /*--- #if defined(USE_MMU) ---*/
#else
#define DBG_LED(args...)    
#if defined(USE_MMU)
#define DBG_MMU(args...)    
#endif /*--- #if defined(USE_MMU) ---*/
#endif

#ifndef ARM_UART_LOADER
#define CONFIG_LED_COUNT 32

char led_config[] = { 41, 50, 1, 9, 0, -1};

struct _led_ led;
#endif

volatile struct timer       *const TIMER0 = (struct timer *)&(*(volatile unsigned int *)(TIMER0_BASE));
volatile struct timer       *const TIMER2 = (struct timer *)&(*(volatile unsigned int *)(TIMER2_BASE));
volatile struct gpio_regs   *const GPIO   = (struct gpio_regs *)&(*(volatile unsigned int *)(GPIO_BASE));
volatile struct system_regs *const SYSTEM = (struct system_regs *)&(*(volatile unsigned int *)(SYSTEM_BASE));
volatile struct psc_regs    *const PSC    = (struct psc_regs *)&(*(volatile unsigned int *)(PSC_BASE));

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
#ifndef ARM_UART_LOADER
void led_set(unsigned int leds, unsigned int on_off) {

    int index, i = 0;

    if (leds & ALL_LED)
        leds = led.all_led_bitmask;

    while (leds) {
        if (leds & 1) {
            switch (i) {
                case POWER_LED_MAPPING:
                    DBG_LED("set POWER_LED ");
                    index = 0;
                    break;
                case INFO_LED_MAPPING:
                    DBG_LED("set INFO_LED ");
                    index = led.index_info_led;
                    break;
                default:
                    DBG_LED("set led %d ", i);
                    index = i;
                    break;
            }
            switch (on_off) {
                case LED_ON:
                case LED_OFF:
                    led.led_config[index].status = on_off;
                    break;
                case LED_TOGGLE:
                    led.led_config[index].status ^= 1;
                    break;
            }
            DBG_LED("%s\n", led.led_config[index].status ? "on":"off");
            if (led.led_config[index].set)
                led.led_config[index].set(index);
        }
        leds >>= 1;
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

    unsigned int bank = led.led_config[index].gpio / 32;
    unsigned int gpio = led.led_config[index].gpio % 32;
    unsigned int on_off = led.led_config[index].status;

    DBG_LED("[led_gpio_load] index %d on_off %d\n", index , on_off);
    if (on_off)     /*--- led on ---*/
        GPIO->bank[bank].set = (1 << gpio);    /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/
        GPIO->bank[bank].clr = (1 << gpio);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_led(void) { 

#if defined(DEBUG)
    int k, j = 0;
#endif
    int i = 0, led_max = 0;
    unsigned int bank, gpio; 
    char *config = led_config;
    
    while (*config != (char)(-1)) {
        led.led_config[led_max].gpio = *config;
        led.led_config[led_max].status = 0;
        led.led_config[led_max].type = LED_TYPE_GPIO;
        led.all_led_bitmask += (1 << led_max);
        config++;
        led_max++;
    }

    led.index_info_led = led_max;

#if defined(DEBUG)
    for (i=0;i<led_max;i++)
        DebugPrintf("[init_led] %d gpio %d %s\n", i, led.led_config[i].gpio, (led.led_config[i].set == led_shift_register_load) ? "shift_load":"gpio_load");
    DebugPrintf("info on %d\n", led.index_info_led);
    DebugPrintf("all_led_bitmask 0x%x\n", led.all_led_bitmask);
#endif

    /*--- GPIOs initialisieren, Voraussetzung GPIOs in PINMUX-Registern nicht ausgeschaltet! ---*/
    for (i=0;i<led_max;i++) {
        switch (led.led_config[i].type) {
            case LED_TYPE_GPIO: 
                bank = led.led_config[i].gpio / 32;
                gpio = led.led_config[i].gpio % 32;
                DBG_LED("[init_led] enable GPIO %d bank %d gpio %d\n", led.led_config[i].gpio, bank, gpio);
                GPIO->bank[bank].dir &= ~(1 << gpio);
                led.led_config[i].set = led_gpio_load;
                break;
        }
    }
    
#if 0
    if (led.shift_register) {
        GPIO_EN->Reg |=  ((1 << GPIO_PIN_9)  | /*--- shift_data ---*/   /*--- set to GPIO ---*/
                          (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                          (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                          (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                           0 );

        GPIO_DIR->Reg &= ~((1 << GPIO_PIN_9)  | /*--- shift_data ---*/  /*--- set to output ---*/
                           (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                           (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                           (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                            0 );
    }
#endif

    /*--- alle LEDs kurz aufleuchten lassen ---*/
    led_set(ALL_LED, LED_ON);
    delay(5000000);
    led_set(ALL_LED, LED_OFF);

}
#endif

/*------------------------------------------------------------------------------------------*\
 * alle benötigten Module einschalten   Description:  Enable all PSC domains
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    int psc_init_dev[] = {  LPSC_EMAC, 
                            LPSC_EMAC_WRAPPER, 
                            LPSC_MDIO, 
                            LPSC_DDR_EMIF, 
                            LPSC_AEMIF, 
                            LPSC_I2C,
                            LPSC_UART0, 
                            LPSC_GPIO,
                            LPSC_TIMER0,
                            LPSC_TIMER2,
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

    /*--- Enable GIO3.3V cells used for EMAC ---*/
    SYSTEM->vdd3p3v_pwdn = 0;

}

/*------------------------------------------------------------------------------------------*\
 * Initialisierung der GPIOs usw
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

   /*--- Enable EMAC and AEMIF pins ---*/
    SYSTEM->pinmux0.Bits.aeaw   = 0x1F;         /*--- PINMUX0_REG = 0x80000C1F; ---*/
    SYSTEM->pinmux0.Bits.emacen = 1;
    SYSTEM->pinmux0.Bits.aecs4  = 0;            /*--- wird als GPIO genutzt ---*/
    SYSTEM->pinmux0.Bits.aecs5  = 0;            /*--- wird als GPIO genutzt ---*/

    /*--- Enable UART0 MUX lines ---*/
    SYSTEM->pinmux1.Bits.uart0en = 1;
    SYSTEM->pinmux1.Bits.i2cen = 1;

    /*--- init timer0 32-bit chained mode erzeugt einen 1 ms-Timer ---*/
    /*--- timer12 zählt in 1ms Schritten, getriggert von timer34 ---*/ 
    TIMER0->tgcr.Register = 0;                  /*--- reset timer12 & timer34 ---*/
    TIMER0->tcr.Register = 0;                   /*--- disable timer use internal Clock (27MHz) ---*/
    TIMER0->emumgt_clkspd.Bits.free = 1;        /*--- free-running ---*/
    TIMER0->prd12 = (-1);                       /*--- muss gesetzt sein ---*/ 
    TIMER0->prd34 = MS_COUNT_ARM;               /*--- set to 1ms ---*/
    TIMER0->tcr.Bits.enable12 = 2;              /*--- enable timer12 continue-mode ---*/
    TIMER0->tcr.Bits.enable34 = 2;              /*--- enable timer34 continue-mode ---*/
    TIMER0->tgcr.Register = 0xF;                /*--- unreset timer34 & timer12, use for 32Bit chained-mode ---*/

#if !defined(ARM_UART_LOADER)
#if defined(USE_MMU) 
    mmu_enable();
#else
    icache_enable();
#endif
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int t_get(void) {
    return TIMER0->tim12;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reboot(void) {

    TIMER2->tcr.Register = 0;
    TIMER2->tgcr.Register = 0;

    TIMER2->tgcr.Register = 8;
    TIMER2->tgcr.Register = 0xb;

    TIMER2->wdtcr.Register = 0x4000;
    TIMER2->wdtcr.Register = 0xA5C64000;        /*--- watchdog to pre-activate state ---*/
    TIMER2->wdtcr.Register = 0xDA7E4000;        /*--- watchdog to activate state ---*/
    TIMER2->wdtcr.Register = 0x4000;

    while(1);                                   /*--- hier kurz warten ---*/ 

}

/*------------------------------------------------------------------------------------------*\
 * DSP-Clock    - pll-Clock
 * ARM-Clock    - pll-Clock/2
 * EDMA-Clock   - pll-Clock/3
 * VICP-Clock   - pll-Clock/4
 * EMAC-Clock   - pll-Clock/6
\*------------------------------------------------------------------------------------------*/
unsigned int Get_PLLDIV2_Clock(unsigned int BaseAddress) {

    unsigned int postdiv;

    if (*(volatile unsigned int *)(BaseAddress + POSTDIV_OFFSET) & (1<<15))
        postdiv = (*(volatile unsigned int *)(BaseAddress + POSTDIV_OFFSET) & 0x0f) + 1;
    else
        postdiv = 1;

    if ((*(volatile unsigned int *)(BaseAddress + PLLCTL_OFFSET)) & PLLEN)
        return ((((*(volatile unsigned int *)(BaseAddress + PLLM_OFFSET)) + 1)/postdiv)>>1) * BASE_CLOCK;
    else
        return BASE_CLOCK>>1;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {
    
    return Get_PLLDIV2_Clock(PLL1_BASE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    return Get_PLLDIV2_Clock(PLL2_BASE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] DaVinci on %dMHz\n", GetCPU_Clock()/1000000);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

    i2c_init();
    if(i2c_write_byte(0x22, 0xFF))          /*--- 0x22 - die Adresse des IO-Expanders ---*/
        DebugPrintf("<Error i2c failed>\n");

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void xilinx_reset(void) {

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int is_Vlynq_Eeprom_Boot(void) {
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * ARM_UART_LOADER läd den Urlader in den RAM und führt ihn aus
\*------------------------------------------------------------------------------------------*/
#ifdef ARM_UART_LOADER
#define LOOP_CNT    500000
unsigned int decompress_kernel(unsigned int loadaddress, unsigned char *indata, unsigned int buffer_len) {
    
    DebugPrintf("no compressed Image allowed!\n");
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int convert_ascii2int(unsigned char *str, int len) {

    char Buffer[9];
    unsigned int tmp = 0;

    memcpy(Buffer, str, len);
    Buffer[len] = 0;
    atox(Buffer, &tmp, 16);
    return tmp;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ascii2int(unsigned int address, unsigned int len, int debug) {

    unsigned char *tmp = (unsigned char *)address;
    unsigned int  *tmpint = (unsigned int *)address;

    if (debug) {
        DebugPrintf("address 0x%x len %d\n", address, len);
        DebugPrintf("from 0x%x to 0x%x\n", address, address + len);
    }
    while ((unsigned int)tmp < (address + (2 * len))) {
        *tmpint = convert_ascii2int(tmp, 2 * sizeof(unsigned int));
        if (debug)
            DebugPrintf("0x%x=0x%x ", tmpint, *tmpint);
        tmpint++;
        tmp      += 2 * sizeof(unsigned int);
    }
    if (debug)
        DebugPrintf("return\n");
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * läd die FW vom UART an die angegebene Adresse
 * die FW kommt als ASCII herein, dh. 4 Bits = 1 Byte   (0xE1 = 0x45 0x31)
\*------------------------------------------------------------------------------------------*/
int load_fw(unsigned int address, unsigned int len) {

    unsigned char *tmp = (unsigned char *)address;

    while((unsigned int)tmp < (address + (2 * len))) {
        if(!((unsigned int)tmp % 4096))
            DebugPrintf(".");
        *tmp++ = sio_getc();
    }
    return 0;
}

#define LOAD_HEADER_LEN   (3 * sizeof(unsigned int))
/*------------------------------------------------------------------------------------------*\
 * Startroutine für den UART-Loader
 * nach Ausgabe von "EVA\0" wird unmittelbar die FW über UART geladen
 * die FW muss zuerst im RAM gespeichert werden (ansonsten gingen Zeichen verloren)
 * anschliessend können die ASCII-Zeichen in HEX gewandelt werden
 *
 * Die FW kommt in urlader-update Format (eva.update.rafi) - d.h. zuerst werden 12 Bytes 
 * Header gesendet mit TAG, Länge, Startaddresse
\*------------------------------------------------------------------------------------------*/
void c_entry(unsigned int reboot_flag) {

    int i, gotchar=0;
    unsigned int start_address = 1;
    unsigned int len;

    init_power();
    init_platform();
    init_sio(115200);

    while(!gotchar) {
        sio_puts("EVA>");       
        sio_putc('\0');         /*--- Terminierung!!! ---*/
        for (i = 0; i < LOOP_CNT; i++) {
            if ((gotchar = sio_checkc())) {
                i = LOOP_CNT;
                break;
            }
        }
    }

    /*--- zuerst Header laden, wir brauchen zuerst die Länge, Headerlänge sind 12 Bytes ---*/
    load_fw(RAM_BASE, LOAD_HEADER_LEN);
    ascii2int(RAM_BASE, LOAD_HEADER_LEN, 0);

    /*--- im RAM steht jetzt der HEADER >TAG, LEN, LOADADDRESS< ---*/ 
    len = *(unsigned int *)(RAM_BASE + sizeof(unsigned int));

    /*--- len beinhaltet nicht den Header, 12 Bytes haben wir schon, es fehlen noch 12 Bytes ---*/
    load_fw(RAM_BASE + LOAD_HEADER_LEN, len + LOAD_HEADER_LEN);
    ascii2int(RAM_BASE + LOAD_HEADER_LEN, len + LOAD_HEADER_LEN, 0);

    start_address = imageloader((unsigned char *)RAM_BASE, (len + 2 * LOAD_HEADER_LEN), 0);

    if (start_address) {
        DebugPrintf("start image on 0x%x\n", start_address);
        ExeAt(start_address, 0);
    } else {
        DebugPrintf("\n<ERROR: receiving Image>\n");
        reboot();
    }
}
#endif

/*------------------------------------------------------------------------------------------*\
 * read co-processor 15, register #1 (control register)
\*------------------------------------------------------------------------------------------*/
#ifndef ARM_UART_LOADER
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

	unsigned long i;

	/* turn off I/D-cache */
	asm ("mrc p15, 0, %0, c1, c0, 0":"=r" (i));
	i &= ~(C1_DC | C1_IC);
	asm ("mcr p15, 0, %0, c1, c0, 0": :"r" (i));

	/* invalidate I/D-cache */
	i = 0;
	asm ("mcr p15, 0, %0, c7, c7, 0": :"r" (i));

	return (0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void icache_enable (void) {
	unsigned int reg;

	reg = read_p15_c1 ();		/* get control reg. */
	delay(100);
	write_p15_c1 (reg | C1_IC);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void icache_disable (void) {
	unsigned int reg;

	reg = read_p15_c1 ();
	delay(100);
	write_p15_c1 (reg & ~C1_IC);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int icache_status (void) {
	return (read_p15_c1 () & C1_IC) != 0;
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
#define PHYS_OFFSET RAM_BASE
#include "asm-arm/setup.h"
#include "env.h"
extern struct _urlader_config_ *urlader_config;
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
    { (unsigned int)env_vars },                                      /*--- wird in ExeAt eingesetzt Offset=44 ---*/
	{ tag_size(tag_cmdline), ATAG_CMDLINE },    /*--- CMD_Line ---*/
    { {0} },                                    /*--- hier erstmal nur einen Platzhalter ---*/
    { 0, ATAG_NONE }
};

struct init_tags *create_kernel_list (unsigned int memsize) {

    static struct init_tags *init_tags = (struct init_tags *)(DRAM_BASE_ADDRESS + 0x100);
    char *kernel_args[2] = {"kernel_args", "kernel_args1", };
    char *p, *pcmd;
    unsigned int i;

    kernel_tags.mem.size = memsize;
    memcpy(init_tags, &kernel_tags, sizeof(kernel_tags));

    /*--- nun noch die cmdline ---*/
    pcmd = init_tags->cmdline.cmdline;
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

#if 0
    p = sys_getenv("modetty0");
    if (p) {
        pcmd[strlen(pcmd)] = ' ';
        strcat(pcmd, "console=ttyS0,");
        q = &pcmd[strlen(pcmd)];
        while (*p) {
            if (*p != ',')
                *q++ = *p++;
            else
                p++;
        }
    }
#endif

    pcmd = init_tags->cmdline.cmdline;      
    while (*pcmd) {        /*--- wir haben irgendwas als cmdline ---*/
        if (*pcmd != '&')
            pcmd++;
        else
            *pcmd++ = ' ';
    }
            
    if (pcmd != init_tags->cmdline.cmdline) {
        init_tags->hdr4.size = strlen(init_tags->cmdline.cmdline) + sizeof(struct tag_header);
        init_tags->hdr4.size += 3;      /*--- 4 Byte align ---*/
        init_tags->hdr4.size >>= 2;     /*--- size entspricht sizeof(unsigned int) ---*/
        memset(pcmd, 0, sizeof(struct tag_header)*2);     /*--- Endmarker neu setzen ---*/
    }

    return init_tags;
};

/*------------------------------------------------------------------------------------------*\
 * wir fangen von hinten an und suchen im Flash nach unserem Filesystem, wenn wir es
 * gefunden haben kopieren wir es an das Ende des RAMs auf 1MB aligned
\*------------------------------------------------------------------------------------------*/
unsigned int load_filesystem(unsigned int mtd_index) {

    unsigned int mtd_start = urlader_mtds[mtd_index].start;
    unsigned int *filesystem_start;
    unsigned int kernel_len, filesystem_len, new_memsize;

    kernel_len = *((unsigned int *)(mtd_start+4)); /*--- an mtd_start finden wir die Länge des Kernels im Flash ---*/
    kernel_len = ((kernel_len + 3)>>2)<<2;

    filesystem_start = (unsigned int *)(mtd_start + kernel_len + (2*3*sizeof(unsigned int)));   /*--- Header abziehen! ---*/
    while (*filesystem_start != SQUASHFS_MAGIC)                 /*--- auf der Suche nach dem Squashfs ---*/
        filesystem_start++;
    
    filesystem_len = *(filesystem_start + 2);
    /*--- DebugPrintf("[load_filesystem] found filesystem 0x%x len %d\n", filesystem_start, filesystem_len); ---*/

    /*--- auf 1MB abrunden, für die MMU ---*/
    new_memsize = (urlader_config->memsize - filesystem_len)&(~((1<<20)-1));  
    DebugPrintf("[load_filesystem] new_memsize 0x%x\n", new_memsize);

    memcpy((unsigned char *)DRAM_BASE_ADDRESS + new_memsize, (unsigned char *)filesystem_start, filesystem_len);

    sprintf(kernel_args_tmp, "mtdram1=0x%x,0x%x", DRAM_BASE_ADDRESS + new_memsize, DRAM_BASE_ADDRESS + urlader_config->memsize);
    /*--- DebugPrintf("[load_filesystem] kernel_args_tmp %s\n", kernel_args_tmp); ---*/

    return new_memsize;
}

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
    /*--- char    sbuf[64]; ---*/

    memsize = urlader_config->memsize;
    if (load_from == START_FROM_FLASH) {
        memsize = load_filesystem(load_from);
        /*--- sprintf(sbuf,"0x%08x", memsize); ---*/
        /*--- sys_setenv("memsize", sbuf); ---*/
    } else if (myatox(&kernel_args_tmp[strlen(str_mtd_ram)], &fs_start)) {
        DebugPrintf("[prepare_kernel_start] memstart 0x%x 0x%x\n", fs_start, DRAM_BASE_ADDRESS);
        memsize -= (DRAM_BASE_ADDRESS + urlader_config->memsize - fs_start);
        memsize &= ~((1<<20)-1);                    /*--- 1MB aligned ---*/
    }
    DebugPrintf("[prepare_kernel_start] memsize 0x%x\n", memsize);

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

    save_urlader_config.start_addr = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE;

    save_urlader_config.end_addr = save_urlader_config.start_addr + URLADER_CONFIG_SIZE;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;
    save_urlader_config.size = URLADER_CONFIG_SIZE;

    memcpy(save_urlader_config.data, (unsigned char *)save_urlader_config.start_addr, URLADER_CONFIG_SIZE);

    return (struct _urlader_config_ *)save_urlader_config.data;
}
#endif
