/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "emif.h"
#include "xmac.h"
#include "led.h"
#include "support.h"
#include "main.h"
#include "support.h"

#include "ar7.h"
#include "srloader.h"
#include "memory.h"
#include "vlynq.h"

#ifndef NDEBUG
/*--- #define DEBUG ---*/
#define DBG_LED(args...)    DebugPrintf(args)
#else
#define DBG_LED(args...)
#endif

extern void ar7_flush(void);
extern void SetCpuClkPllReg(int v, int w);
extern void SetRefClkPllReg(int v, int w);
extern void SetRefClkDivReg(int v);

union  _hw_non_reset * const RESET        = (union _hw_non_reset *)&(RESET_PRCR);
struct gpio_regs     * const GPIO         = (struct gpio_regs *)&(*(volatile unsigned int *)(GPIO_BASE));

extern union _cpmac_Bofftest       * CPMAC_BOFFTEST;

#ifdef EEPROM
extern void FlushICache(void);
void (*_Flush_ICache)(void) = &FlushICache;
void _Flush_ICache_(void) {
    (*_Flush_ICache)();
}
#endif

/*------------------------------------------------------------------------------------------*\
 * die Profi-Voip ist mit dieser Version ein Krampf, sind die 7 ist sowohl gpio als auch shift
 * entsprechend dieses Mapping
\*------------------------------------------------------------------------------------------*/
#define MAX_LED_CONFIGS     5
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    { 0 , (1<<7)+(1<<9)+(1<<10)+(1<<12)+(1<<13), 7, 9 , 0},                     /*--- normale Anlagen ---*/
    { (1<<6)+(1<<5)+(1<<4)+(1<<3)+(1<<2)+(1<<1)+(1<<0), (1<<7), 7, 6, 8 },      /*--- W701 + W900 ---*/
    { (1<<10)+(1<<9)+(1<<8)+(1<<7)+(1<<6)+(1<<5)+(1<<4)+(1<<3)+(1<<2)+(1<<1)+(1<<0), (1<<30), 30, 30, 16 },      /*--- Profi-VoIP ---*/
    { 0 , (1<<7)+(1<<9)+(1<<10)+(1<<12)+(1<<13)+(1<<16), 7, 9, 0 },             /*--- W500 ---*/
    { 0 , (1<<12)+(1<<13), 12, 13, 0 }                                          /*--- 7150 ---*/
};

struct _led_ led;
extern struct _urlader_config_ *urlader_config;
extern struct _urlader_config_ default_urlader_config;
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
extern unsigned int feature_low;
extern unsigned int feature_high;
extern unsigned int end;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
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

    DBG_LED("[led_gpio_load] index %d on_off %d\n", index , led.status[index].on_off);
    if (led.config_index != 4) {        /*--- hier gibt es keine Extrawurst für die Power LED ---*/
        if (index == led_config[led.config_index].index_power)  /*--- wir wollen die Power led schalten ---*/
            on_off ^= 1;
        if (index == POWER_LED_MAPPING) 
            index = 7;
    }
    if (on_off)     /*--- led on ---*/
        GPIO->gpio_out.Reg &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         /*--- Ausnahme ist die Power-LED ---*/
        GPIO->gpio_out.Reg |=  (1<<index);

}

/*------------------------------------------------------------------------------------------*\
 * Ansteuerung eines Schieberegisters für LED's
\*------------------------------------------------------------------------------------------*/
static unsigned int avm_led_shift_register_contence;

void led_shift_register_load(unsigned int index) {

    unsigned int i, values, mask;
    union led_shift_register_bits *R = (union led_shift_register_bits *)&GPIO_R_OUT;

    mask = (1<<index);
    if (led.status[index].on_off == LED_ON)
        values = ~mask;
    else
        values = mask;
    
    DBG_LED("[led_shift_register_load] mask 0x%x values 0x%x\n", mask, values);
    avm_led_shift_register_contence &= ~mask;
    avm_led_shift_register_contence |= mask & values;

    R->shift_clock.bit = 0;
    R->store_clock.bit = 0;
    R->master_reset.bit = 0; /*--- reset ---*/
    R->master_reset.bit = 1; /*--- non reset ---*/

    for(mask = avm_led_shift_register_contence, i = led_config[led.config_index].shift_pins ; i ; i-- ) {
        R->shift_clock.bit = 0;
        R->shift_data.bit  = (mask & (1 << (i - 1))) ? 1 : 0;
        R->shift_clock.bit = 1;
    }
    R->store_clock.bit = 1;
    R->store_clock.bit = 0;
    R->shift_clock.bit = 0; 
}

/*------------------------------------------------------------------------------------------*\
 * die Powerled ist (im Moment noch) nicht am Shiftregister angeschlossen
\*------------------------------------------------------------------------------------------*/
void led_set(unsigned int leds, unsigned int on_off) {

    int i = 0, index;

    /*--- nur leds schalten, die auch physikalisch vorhanden sind ---*/
    if (leds & ALL_LED)
        leds = led_config[led.config_index].gpio + led_config[led.config_index].shift;

    DBG_LED("[led_set] leds 0x%x on_off %d\n", leds, on_off);
    while (leds) {
        if (leds & 1) {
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
            switch (on_off) {
                case LED_ON:
                case LED_OFF:
                    DBG_LED("%s\n", on_off ? "on": "off");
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
        leds >>= 1;
        i++;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_led(void) {

    int led_shift = 0;
    int i, HWRevision;
    char *q, *p;
    char buffer[64];

    buffer[0] = 0;
    q = buffer;
    p = sys_getenv("HWRevision");
    if (p) {
        strcat(buffer, p);
        while (*q) {
            if (*q == '.')
                *q = 0;
            q++;
        }
        myatox(buffer, &HWRevision);
        DBG_LED("HWRevision %d %s\n", HWRevision, buffer);
        switch (HWRevision) {
            case 101:
            case 102:
            case 121:
            case 134:
                led.config_index = 1;
                led_shift = TRUE;
                break;
            case 103:
            case 104:
                led.config_index = 2;
                led_shift = TRUE;
                GPIO->gpio_en.Reg  |=  (1<<7);
                GPIO->gpio_dir.Reg &= ~(1<<7);
                break;
            case 91:
                led.config_index = 3;
                break;
            case 106:
                led.config_index = 4;
                break;
            default:
                led.config_index = 0;
                break;
        }
        
        DBG_LED("using led.config_index %d\n", led.config_index);
        for (i=0;i<32;i++) {
                if ( led_config[led.config_index].gpio & (1<<i) )
                    led.status[i].set = led_gpio_load;
                if ( led_config[led.config_index].shift & (1<<i) )
                    led.status[i].set = led_shift_register_load;
        }

        /*--- GPIOs einstellen ---*/
        DBG_LED("[init_led] %d gpios 0x%x\n", led.config_index, led_config[led.config_index].gpio);
        GPIO->gpio_en.Reg  |=   led_config[led.config_index].gpio; 
        GPIO->gpio_dir.Reg &= ~(led_config[led.config_index].gpio);
        if (led_shift) {
            GPIO->gpio_en.Reg |=  ((1 << GPIO_PIN_9)  | /*--- shift_data ---*/   /*--- set to GPIO ---*/
                                   (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                                   (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                                   (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                                    0 );

            GPIO->gpio_dir.Reg &= ~((1 << GPIO_PIN_9)  | /*--- shift_data ---*/  /*--- set to output ---*/
                                    (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                                    (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                                    (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                                     0 );
        }
    }

    led_set(ALL_LED, LED_ON);
    delay(5000000);
    led_set(ALL_LED, LED_OFF);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int is_OHIO_CHIP(void) {
    
    if (GPIO->version.Bits.Id == CHIP_ID_OHIO)
        return 1;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * der TNETD7300A kann AutoMDIX
\*------------------------------------------------------------------------------------------*/
int new_Chip_Rev(void) {

    if (is_OHIO_CHIP())
        return TRUE;
    
    if (GPIO->version.Bits.revision > 0x20)
        return TRUE;
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
 * liefert TRUE wenn über Vlynq oder EEPROM gebootet wurde
\*------------------------------------------------------------------------------------------*/
int is_Vlynq_Eeprom_Boot(void) {

    if ((BOOTCR & 0x7) > 4)
        return (BOOTCR & 0x7);
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
 * 1. es wird die 2 CPU im Reset gehalten, bis der Kernel startet, damit die 2 CPU nicht auf
 * Broadcast's antwortet
 * 2. es wird der Switch resetet, um sicherzustellen, dass kein VLAN eingestellt ist
\*------------------------------------------------------------------------------------------*/
void reset_CPU2(unsigned int reset) {

    static int cpu_in_reset;

    if (reset)  {
        cpu_in_reset = TRUE;                        /*--- GPIO als Output konfigurieren ---*/
        GPIO->gpio_en.Bits.ephy_fduplex = 1;             /*--- CPU2 in Reset setzten ---*/
        GPIO->gpio_dir.Bits.ephy_fduplex = 0;            /*--- Direction setzen ---*/
        GPIO->gpio_out.Bits.ephy_fduplex = 0;            /*--- 0 = Reset ---*/
        /*--- GPIO->gpio_out.Bits.ephy_fduplex = 1; ---*/            /*--- 0 = Reset ---*/

        GPIO->gpio_en.Bits.ephy_linkon = 1;              /*--- Switch reset ---*/
        GPIO->gpio_dir.Bits.ephy_linkon = 0;             /*--- Direction setzen ---*/
        GPIO->gpio_out.Bits.ephy_linkon = 0;             /*--- 0 = Reset ---*/
        delay(2000);
        GPIO->gpio_out.Bits.ephy_linkon = 1;             /*--- 1 = Unreset ---*/
    } else {
        if (cpu_in_reset) {
            GPIO->gpio_out.Bits.ephy_fduplex = 1;        /*--- 1 = Unreset ---*/
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden
 * gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
#ifdef EEPROM
extern void init_power(void) __attribute__ ((section(".startup")));
#endif
void init_power(void) {

    CLK_PDCR =  /*--- one of the following ---*/
                PDCR_BIT_GIBPD(PDCR_BIT_GIBPD_MODE_RUN) |
                /*--- PDCR_BIT_GIBPD_MODE_IDLE	    | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_STANDBY     | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_POWER_DOWN  | ---*/
                
                /*--- PDCR_BIT_VLYNQ0 | ---*/
                /*--- PDCR_BIT_EPHY   | ---*/
                /*--- PDCR_BIT_EMAC0  | ---*/
                /*--- PDCR_BIT_EMAC1  | ---*/
                PDCR_BIT_TIMER1 |
                /*--- PDCR_BIT_TIMER0 | ---*/
                PDCR_BIT_BIST   |
                PDCR_BIT_DMA    |
                /*--- PDCR_BIT_ROM    | ---*/
                /*--- PDCR_BIT_RAM    | ---*/
                PDCR_BIT_ADSP   |
                /*--- PDCR_BIT_EMIF   | ---*/
                PDCR_BIT_ADSL   |
                /*--- PDCR_BIT_SAR    | ---*/
                PDCR_BIT_VLYNQ1 |
                /*--- PDCR_BIT_GPIO   | ---*/
                PDCR_BIT_VDMA   |
                PDCR_BIT_IIC    |
                PDCR_BIT_UART1  |
                /*--- PDCR_BIT_UART0  | ---*/
                PDCR_BIT_WDT    |
                PDCR_BIT_USB    |
                0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void xilinx_reset(void) {
    GPIO->gpio_en.Bits.uart0_cts  = 1;              /*--- Xilinx reset Prog_B- Pin auf low ziehen ---*/
    GPIO->gpio_dir.Bits.uart0_cts = 0;
    GPIO->gpio_out.Bits.uart0_cts = 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

    RESET_PRCR &= (~EMAC_PHY_RESET_BIT);
    delay(2000);
    RESET_PRCR |= EMAC_PHY_RESET_BIT | MDIO_RESET_BIT | EMACA_RESET_BIT | EMACB_RESET_BIT;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef EEPROM
extern void init_platform(void) __attribute__ ((section(".startup")));
#endif
void init_platform(void) {

    RESET_PRCR |= UART0_RESET_BIT | GPIO_RESET_BIT | VLYNQ0_RESET_BIT;

    GPIO_R_EN = ~(0              /*--- GPIOs initialisieren ---*/
         /*--- | GPIO_BIT_MMI_DCLK ---*/        /*--- (1 << 27) ---*//*--- mdio nur einschalten wenn benötigt ---*/
         /*--- | GPIO_BIT_MMI_DIO ---*/         /*--- (1 << 26) ---*//*--- auf Profi-VoIP bleibt sonst CPU1 stehen ---*/
         | GPIO_BIT_MBSP0_TFS       /*--- (1 << 25) ---*/
         | GPIO_BIT_MBSP0_RFS       /*--- (1 << 24) ---*/
         | GPIO_BIT_MBSP0_TD        /*--- (1 << 23) ---*/
         | GPIO_BIT_MBSP0_RD        /*--- (1 << 22) ---*/
         | GPIO_BIT_MBSP0_RCLK      /*--- (1 << 21) ---*/
         | GPIO_BIT_MBSP0_TCLK      /*--- (1 << 20) ---*/
         /*--- | GPIO_BIT_EINT1 ---*/           /*--- (1 << 19) ---*/
         /*--- | GPIO_BIT_EINT0 ---*/           /*--- (1 << 18) ---*/
         | GPIO_BIT_EPHY_FDUPLEX    /*--- (1 << 17) ---*/
         | GPIO_BIT_EPHY_ACTIVITY   /*--- (1 << 16) ---*/
         | GPIO_BIT_EPHY_LINKON     /*--- (1 << 15) ---*/
         | GPIO_BIT_EPHY_SPEED100   /*--- (1 << 14) ---*/
         | GPIO_BIT_EXT_AFE_CDOUT   /*--- (1 << 13) ---*/   /*--- led ---*/
         | GPIO_BIT_EXT_AFE_CDIN    /*--- (1 << 12) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_RXD0 ---*/    /*--- (1 << 11) ---*/
         | GPIO_BIT_EXT_AFE_RXD1    /*--- (1 << 10) ---*/   /*--- led ---*/
         | GPIO_BIT_EXT_AFE_RX_FS   /*--- (1 <<  9) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_TXD ---*/     /*--- (1 <<  8) ---*/
         | GPIO_BIT_EXT_AFE_TX_FS   /*--- (1 <<  7) ---*/   /*--- led ---*/
         /*--- | GPIO_BIT_EXT_AFE_SCLK ---*/    /*--- (1 <<  6) ---*/
         | GPIO_BIT_FSER_D          /*--- (1 <<  5) ---*/
         | GPIO_BIT_FSER_CLK        /*--- (1 <<  4) ---*/
         /*--- | GPIO_BIT_UART0_RTS ---*/       /*--- (1 <<  3) ---*/
         /*--- | GPIO_BIT_UART0_CTS ---*/       /*--- (1 <<  2) ---*/
         | GPIO_BIT_UART0_TD        /*--- (1 <<  1) ---*/
         | GPIO_BIT_UART0_RD        /*--- (1 <<  0) ---*/
         );

#ifdef DEBUG    /*--- sonst gibt es keine Ausgaben und die Box stellt sich tot ---*/
    init_sio(38400);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void reset_device(unsigned int bit, unsigned int reset) {

    if (reset)
        RESET_PRCR &= ~bit;             /*--- into reset ---*/
    else
        RESET_PRCR |= bit;              /*--- out of reset ---*/

}

/*------------------------------------------------------------------------------------------*\
 * FEATURE_CPU_QUARZ25 muss aus der default_urlader_config gelesen werden, da das Feature_Bit
 * nicht in alten Konfigurationen steht und erst später zu feature_log hinzugefügt wird
 * -> insbesondere sio_init wird sehr früh aufgerufen
 *  BOOTCR & (3<<0) -> VLYNQ-Boot
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    unsigned int multiplier;

    if (is_OHIO_CHIP()) {
        if (!(BOOTCR & ((1<<25)+(1<<15))))       /*--- MIPS_2to1 ---*/
            return (((OHIO_SYSTEM_PLLM & 0xF) + 1) * MHZ(25));
        multiplier = ((OHIO_MIPS_PLLM & 0xF) + 1);
        if ((default_urlader_config.feature_low & FEATURE_CPU_QUARZ25) || (((BOOTCR & (3<<0))==3) && (!(BOOTCR & (1<<25)))))
            return (multiplier * MHZ(25));
        else
            return (multiplier * 35328000);
    }
    return ((((MCLKPLLCR >> 12) & 0xF) + 1) * MHZ(25));     /*--- Sangam pllmul * 25MHz ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int multiplier;

    /*--- wir müssen hier die Clock aus den PLLM Register berechnen ---*/
    if (is_OHIO_CHIP())  {
        if (!(BOOTCR & (1<<25))) {    /*--- Bit25 = 1 -> MIPS ist asyncron zum System ---*/
            if ((BOOTCR & (1<<15))) {     /*--- MIPS_2to1 ---*/
                multiplier = ((OHIO_MIPS_PLLM & 0xF) + 1);
                if ((default_urlader_config.feature_low & FEATURE_CPU_QUARZ25) || ((BOOTCR & (3<<0))==3)) { 
                    /*--- Profi-VoIP 2.CPU ohne Quarz ---*//*--- wir laufen mit einem 25MHz Quarz ---*/
                    return ((multiplier * MHZ(25)) >> 1);     /*--- wir sind syncron ---*/
                } else {
                    return ((multiplier * 35328000) >> 1);    /*--- wir sind syncron ---*/
                }
            }
        }
        return (((OHIO_SYSTEM_PLLM & 0xF) + 1) * MHZ(25));
    }
    return ((((SCLKPLLCR >> 12) & 0xF) + 1) * MHZ(25));     /*--- Sangam pllmul * 25MHz ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz %s\n", is_OHIO_CHIP() ? "OHIO":"AR7", 
                GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, (BOOTCR & (1<<25)) ? "":"syncron");
}

/*------------------------------------------------------------------------------------------*\
 * change_firmware setzt urlader_config->mtd[1].start um, je nach dem wo eine gültige FW
 * gefunden wurde - abhängig von FEATURE_SAVE_FW
\*------------------------------------------------------------------------------------------*/
unsigned int load_kernel(int mtd_index, unsigned int *start_address) {

    unsigned int address;
    unsigned int size;
    int i = 0;

    while (i++<2) {
        address = urlader_config->mtd[mtd_index].start;
        size = urlader_config->mtd[mtd_index].size;
        if (!make_checksum(address, size, CHECK_CRC)) {
            *start_address = imageloader((unsigned char *)address, size, NO_TEST_IMAGE);
            if (*start_address && (*start_address != 1)) {
                return 0;
            }
        }
        /*--- DebugPrintf("[load_kernel] failed\n"); ---*/
        change_firmware();
    }

    return ERROR_LED_FIRMWARE_CHECK_SUM;
}

/*------------------------------------------------------------------------------------------*\
 * load_from wird nur gebraucht, wenn das Filesystem auf jeden Fall ins RAM geladen werden 
 * muss - booten aus SPI-Flash ...
\*------------------------------------------------------------------------------------------*/
struct kernel_args kernel_args;
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int load_from) {

    static char buf[KERNEL_ARGS_LEN];
    char *pp, *str_kernel_args[] = {"kernel_args", "kernel_args1", '\0'};
    int i;

    /*--- kernel_args für den Kernel aufbereiten, zuersteinmal alles zusammenkopieren ---*/
    memset(buf, 0, KERNEL_ARGS_LEN);
    for (i=0; str_kernel_args[i]; i++) {
        pp = sys_getenv(str_kernel_args[i]);
        if (pp) {
            if (buf[0])
                strcat(buf, " ");
            strcat(buf, pp);
        }
    }
    
    if (kernel_args_tmp[0]) {
        if (buf[0])
            strcat(buf, " ");
        strcat(buf, kernel_args_tmp);
    }

    if (buf[0]) {       /*--- wir haben kernel_args ---*/
        pp = buf;
        while (argc < MAX_ARG_COUNT) {
            argv[argc++] = pp;

            while(*pp && *pp != '&') pp++;
            if(*pp) *pp++ = '\0';

            if(*pp == 0)
                break;
        }
    }

#if !defined(EEPROM)
    if ((feature_low & FEATURE_PROFI_VOIP) && !(feature_low & FEATURE_VLYNQ_BOOT)) {
        vlynq_boot_cpu2();  /*--- CPU2 wird hier aus dem Reset geholt ---*/
    }
#endif /*--- #if !defined(EEPROM) ---*/

    kernel_args.argc = argc;
    kernel_args.argv = argv;
    kernel_args.envp = (char **)env_vars;

	copy_vector(0x80000080);    /*--- Interruptvektoren kopieren ---*/
	copy_vector(0x80000100);
    CLK_PDCR = 0;               /*--- alle Module für den Kernel einschalten ---*/
    FlushICache();
    FlushDCache();
    
    return &kernel_args;
}

#if !defined(EEPROM)
/*------------------------------------------------------------------------------------------*\
 *  sichern der Urladerconfig und initialisieren aller wichtigen Parameter
 *  ACHTUNG: start_addr muss UNCACHED sein!!! die Adresse wird beim Flashen verglichen mit
 *  der aktuell zu flashenden Adresse und diese ist UNCACHED
\*------------------------------------------------------------------------------------------*/
extern struct _save_urlader_config_ save_urlader_config;
struct _urlader_config_ *save_urlader_configuration(void) {

    save_urlader_config.start_addr = UNCACHED(FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE);

    save_urlader_config.end_addr = save_urlader_config.start_addr + URLADER_CONFIG_SIZE;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;
    save_urlader_config.size = URLADER_CONFIG_SIZE;

    memcpy(save_urlader_config.data, (unsigned char *)save_urlader_config.start_addr, URLADER_CONFIG_SIZE);

    return (struct _urlader_config_ *)save_urlader_config.data;
}
#endif
