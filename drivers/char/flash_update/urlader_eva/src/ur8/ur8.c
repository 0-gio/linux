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
#include "memory.h"
#include "ur8.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "sio.h"
#include "hw_boot.h"

#ifndef NDEBUG
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_UR8(args...)    DebugPrintf(args)
#else
#define DBG_LED(args...)    /*--- DebugPrintf(args) ---*/
#define DBG_UR8(args...)
#endif

struct _hw_clock     * const CLOCK        = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));
union  _hw_non_reset * const RESET        = (union _hw_non_reset *)&(RESET_PRCR);
struct _hw_gpio      * const GPIO         = (struct _hw_gpio *)&(*(volatile unsigned int *)(UR8_GPIO_BASE));
struct _hw_boot      * const BOOT         = (struct _hw_boot *)&(*(volatile unsigned int *)(UR8_BOOT_BASE));

extern union _cpmac_Bofftest       * CPMAC_BOFFTEST;

#ifdef EEPROM
extern void FlushICache(void);
void (*_Flush_ICache)(void) = &FlushICache;
void _Flush_ICache_(void) {
    (*_Flush_ICache)();
}
#endif

/*------------------------------------------------------------------------------------------*\
 *     1    9   27   28   17    grün        7270
 * |---o----o----o----o----o------------|
 *    21   22   32   35   36    rot
\*------------------------------------------------------------------------------------------*/


#define MAX_LED_CONFIGS     5
struct _led_config_ led_config[2][MAX_LED_CONFIGS] = {
{
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<1)+(1<<9)+(1<<21)+(1<<22)+(1<<27)+(1<<28)+(1<<17), 1, 17, 0},  /*--- normale Anlagen ---*/
    { 0 , (1<<1)+(1<<9)+(1<<21)+(1<<22)+(1<<27)+(1<<28)+(1<<17), 1, 22, 0},  /*--- W920 ---*/
    { 0 , (1<<1)+(1<<9)+(1<<21)+(1<<22)+(1<<27)+(1<<28)+(1<<17), 21, 22, 0}, /*--- W503 ---*/
    { 0 , (1<<1)+(1<<21), 21, 1, 0},                                         /*--- NLR ---*/
    { 0 , (1<<17)+(1<<18)+(1<<19)+(1<<21)+(1<<27)+(1<<28), 32, 18, 0},       /*--- Speedbridge ---*/
    /*--- { (1<<6)+(1<<5)+(1<<4)+(1<<3)+(1<<2)+(1<<1)+(1<<0), (1<<7), 7, 6 }, ---*/      /*--- Beispiel ShiftRegister Profi-VoIP ---*/
    /*--- { 0 , (1<<12)+(1<<13), 12, 13 } ---*/                                          /*--- Beispiel benachbarte Leds 7150 ---*/
},
{
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<(32-32))+(1<<(35-32))+(1<<(36-32)), 1, 17, 0},                /*--- normale Anlagen ---*/
    { 0 , (1<<(32-32))+(1<<(36-32)), 1, 21, 0},                             /*--- W920 ---*/
    { 0 , 0, 21, 22, 0},                                                    /*--- W503 ---*/
    { 0 , 0, 21, 1, 0},                                                     /*--- NLR ---*/
    { 0 , (1<<(32-32)), 32, 18, 0},                                         /*--- Speedbridge ---*/
    /*--- { (1<<6)+(1<<5)+(1<<4)+(1<<3)+(1<<2)+(1<<1)+(1<<0), (1<<7), 7, 6 }, ---*/     /*--- Beispiel ShiftRegister Profi-VoIP ---*/
    /*--- { 0 , (1<<12)+(1<<13), 12, 13 } ---*/                                         /*--- 7150 ---*/
}
};


struct _led_ led;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	unsigned int  ii;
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
    if (index<32) {
        if (on_off)     /*--- led on ---*/
            GPIO->OutputData.Register &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
        else            /*--- led off ---*/         
            GPIO->OutputData.Register |=  (1<<index);
    } else {
        DBG_LED("[led_gpio_load] 2 index %d on_off %d\n", index % 32 , led.status[index].on_off);
        index = index % 32;
        if (on_off)     /*--- led on ---*/
            GPIO->OutputData2.Register &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
        else            /*--- led off ---*/         
            GPIO->OutputData2.Register |=  (1<<index);
    }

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

    for(mask = avm_led_shift_register_contence, i = 8 ; i ; i-- ) {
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

    int k,j,i = 0, index;
    unsigned int led_bitmask;

    led_bitmask = leds;
    for (j=0;j<2;j++) {
        /*--- nur leds schalten, die auch physikalisch vorhanden sind ---*/
        if (leds & ALL_LED)
            led_bitmask = led_config[j][led.config_index].gpio + led_config[j][led.config_index].shift;
        else if (j)
            led_bitmask = 0;

        DBG_LED("[led_set] led_bitmask 0x%x on_off %d\n", led_bitmask, on_off);
        DBG_LED("[led_set] i %d\n", i);
        for (k=0;k<32;k++) {
            if (led_bitmask & 1) {
                if (i<32) {
                    switch (i) {
                        case POWER_LED_MAPPING:
                            DBG_LED("set POWER_LED ");
                            index = led_config[0][led.config_index].index_power;
                            break;
                        case INFO_LED_MAPPING:
                            DBG_LED("set INFO_LED ");
                            index = led_config[0][led.config_index].index_info;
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
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_HWRevision(void) {

    char buffer[64];
    char *p, *q;
    int  HWRevision = 0;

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
    }
    return HWRevision;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_led(void) {

    int led_shift = 0;
    int i,j, HWRevision;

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
    
    DBG_LED("using led.config_index %d\n", led.config_index);
    for (j=0;j<2;j++) {
        for (i=0;i<32;i++) {
            if ( led_config[j][led.config_index].gpio & (1<<i) ) {
                DBG_LED("led_config[%d][%d].gpio 0x%x ", j, led.config_index, led_config[j][led.config_index].gpio & (1<<i));
                led.status[i+(32*j)].set = led_gpio_load;
                DBG_LED("led.status[%d].set gpio\n", i+(32*j));
            }
            if ( led_config[j][led.config_index].shift & (1<<i) ) {
                DBG_LED("led_config[%d][%d].shift 0x%x\n", j, led.config_index, led_config[j][led.config_index].shift & (1<<i));
                led.status[i+(32*j)].set = led_shift_register_load;
                DBG_LED("led.status[%d].set shift\n", i+(32*j));
            }
        }
    }

    /*--- GPIOs einstellen ---*/
    DBG_LED("[init_led] %d gpios 0x%x\n", led.config_index, led_config[0][led.config_index].gpio);
    GPIO->Enable.Register  |=   led_config[0][led.config_index].gpio; 
    GPIO->Direction.Register &= ~(led_config[0][led.config_index].gpio);

    DBG_LED("[init_led] %d gpios 0x%x\n", led.config_index, led_config[1][led.config_index].gpio);
    GPIO->Enable2.Register |=   led_config[1][led.config_index].gpio;
    GPIO->Direction2.Register &= ~(led_config[1][led.config_index].gpio);
    if (led_shift) {
        GPIO->Enable.Register |=  ((1 << GPIO_PIN_9)  | /*--- shift_data ---*/   /*--- set to GPIO ---*/
                                   (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                                   (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                                   (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                                    0 );

        GPIO->Direction.Register &= ~((1 << GPIO_PIN_9)  | /*--- shift_data ---*/  /*--- set to output ---*/
                                      (1 << GPIO_PIN_10) | /*--- store_clock ---*/
                                      (1 << GPIO_PIN_12) | /*--- master_reset ---*/
                                      (1 << GPIO_PIN_13) | /*--- ishift_clock ---*/
                                       0 );
    }

    led_set(ALL_LED, LED_ON);
    delay(50000000);
    led_set(ALL_LED, LED_OFF);
}

/*------------------------------------------------------------------------------------------*\
 * 1. es wird die 2 CPU im Reset gehalten, bis der Kernel startet, damit die 2 CPU nicht auf
 * Broadcast's antwortet
 * 2. es wird der Switch resetet, um sicherzustellen, dass kein VLAN eingestellt ist
\*------------------------------------------------------------------------------------------*/
void reset_CPU2(unsigned int reset) {
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int is_Vlynq_Eeprom_Boot(void) {
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void vlynq_boot_cpu2(void) {
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void xilinx_reset(void) {
    return;
}

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    CLK_PDCR =  /*--- one of the following ---*/
                PDCR_BIT_GIBPD(PDCR_BIT_GIBPD_MODE_RUN) |
                /*--- PDCR_BIT_GIBPD_MODE_IDLE	    | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_STANDBY     | ---*/
                /*--- PDCR_BIT_GIBPD_MODE_POWER_DOWN  | ---*/
                
                PDCR_MASK_PBIST |
                PDCR_MASK_FILTER |
                /*--- PDCR_MASK_DMA | ---*/
                PDCR_MASK_DSLSS |
                PDCR_MASK_TDM |
                /*--- PDCR_MASK_EMIF | ---*/
                PDCR_MASK_PCI |
                /*--- PDCR_MASK_VLYNQ | ---*/
                PDCR_MASK_BIST |
                PDCR_MASK_USB |
                /*--- PDCR_MASK_UART | ---*/
                PDCR_MASK_MCBSP |
                /*--- PDCR_MASK_NWSS | ---*/
                /*--- PDCR_MASK_GPIO | ---*/
                PDCR_MASK_WDT |
                /*--- PDCR_MASK_TIMER0 | ---*/
                PDCR_MASK_TIMER1 |
                /*--- PDCR_MASK_RAM | ---*/
                PDCR_MASK_C55XX |
                /*--- PDCR_MASK_SPI | ---*/
                /*--- PDCR_MASK_MDIO | ---*/
                /*--- PDCR_MASK_ROM | ---*/
                0;

}

/*------------------------------------------------------------------------------------------*\
 * reset für nwss, PLL2 einschalten für EPHY
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

    RESET_PRCR &= (~NWSS_RESET_MASK);
    delay(2000);
    RESET_PRCR |= NWSS_RESET_MASK | MDIO_RESET_MASK;

#if 0
    CLOCK->PLL2.Bits.nobypass = 1;
    delay(2134);
    CLOCK->PLL2.Bits.unreset = 1;
    delay(266667);
    CLOCK->PLL2.Bits.ext_bypass = 0;
#endif

    if (get_HWRevision() == 143) { 
       DBG_UR8("HWREVISION 143 ");
       GPIO->Enable2.Bits.preq2= 1;
       GPIO->Direction2.Bits.preq2= 0;
       GPIO->OutputData2.Bits.preq2= 0;
       delay(30000000);
       GPIO->OutputData2.Bits.preq2= 1;
    } else {
       DBG_UR8("HWREVISION ELSE" );       
       GPIO->Enable.Bits.pintb = 1;
       GPIO->Direction.Bits.pintb = 0;
       GPIO->OutputData.Bits.pintb = 0;
       delay(30000000);
       GPIO->OutputData.Bits.pintb = 1;
   }

}

/*------------------------------------------------------------------------------------------*\
 * Beispiel
\*------------------------------------------------------------------------------------------*/
#if 0
void SetPll(union _ur8_pll_cfg *pll, unsigned short mult, unsigned short div) {

    pll->Bits.ext_bypass = 0;
    pll->Bits.unreset = 0;
    pll->Bits.nobypass = 0;
    delay(1667);
    pll->Bits.mult = mult-1;
    pll->Bits.prediv = div-1;
    pll->Bits.nobypass = 1;
    delay(2134);
    pll->Bits.unreset = 1;
    delay(266667);
    pll->Bits.ext_bypass = 1;
}

void setclock(void) {
    /*--- SetPll(&CLOCK->PLL1, 9, 1); ---*/         /*--- 9 * 25 MHz -> 225 MHz ---*/ 
    SetPll(&CLOCK->PLL2, 25, 2);        /*--- (25 * 25 MHz)/2 für den PHY-Takt 300/12=25 MHz ---*/
    /*--- init_sio(38400); ---*/
    /*--- print_config_info(); ---*/
}

void set_system_freq(unsigned int mult) {
    SetPll(&CLOCK->PLL1, mult, 1);
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

    RESET_PRCR |= UART0_RESET_MASK | UART1_RESET_MASK | GPIO_RESET_MASK | SPI_RESET_MASK;

    GPIO->Enable.Register = ~(0              /*--- GPIOs initialisieren ---*/
                    /*--- | GPIO_MASK_MII2RCLK ---*/
                    /*--- | GPIO_MASK_MII2RD3 ---*/
                    /*--- | GPIO_MASK_MII2RD2 ---*/
                    /*--- | GPIO_MASK_VLRXD1 ---*/
                    /*--- | GPIO_MASK_VLRXD0 ---*/
                    /*--- | GPIO_MASK_PINTB ---*/
                    /*--- | GPIO_MASK_PGNT2 ---*/
                    /*--- | GPIO_MASK_PGNT1 ---*/
                    /*--- | GPIO_MASK_CE3 ---*/
                    /*--- | GPIO_MASK_MII2TEN ---*/
                    /*--- | GPIO_MASK_MII2TD3 ---*/
                    /*--- | GPIO_MASK_MII2TD2 ---*/
                    /*--- | GPIO_MASK_UARTB_RD ---*/
                    /*--- | GPIO_MASK_UARTB_TD ---*/
                    | GPIO_MASK_UARTA_CTS
                    | GPIO_MASK_UARTA_TD
                    | GPIO_MASK_UARTA_RD
                    | GPIO_MASK_SPI_RX
                    | GPIO_MASK_SPI_TX
                    | GPIO_MASK_SPI_CLK
                    | GPIO_MASK_SPI_S1
                    | GPIO_MASK_SPI_S0
                    | GPIO_MASK_UARTA_RTS
                    /*--- | GPIO_MASK_UARTC_RD ---*/
                    /*--- | GPIO_MASK_UARTC_TD ---*/
                    /*--- | GPIO_MASK_TDMTD ---*/
                    /*--- | GPIO_MASK_TDMFS ---*/
                    /*--- | GPIO_MASK_TDMCLK ---*/
                    /*--- | GPIO_MASK_TDMRD ---*/
                    /*--- | GPIO_MASK_JEMU1 ---*/
                    /*--- | GPIO_MASK_PINTC ---*/
                    /*--- | GPIO_MASK_DRVVBUS ---*/
                );
    GPIO->Enable2.Register = ~(0
                    /*--- | GPIO_MASK_MII2RD1 ---*/
                    /*--- | GPIO_MASK_MII2RD0 ---*/
                    /*--- | GPIO_MASK_MII2TD1 ---*/
                    /*--- | GPIO_MASK_MII2TD0 ---*/
                    /*--- | GPIO_MASK_PREQ2 ---*/
                    /*--- | GPIO_MASK_PREQ1 ---*/
                    /*--- | GPIO_MASK_EINT ---*/
                    /*--- | GPIO_MASK_MII2RER ---*/
                    /*--- | GPIO_MASK_MII2RDV ---*/
                    /*--- | GPIO_MASK_MII2CRS ---*/
                    /*--- | GPIO_MASK_MII2COL ---*/
                    /*--- | GPIO_MASK_MII2TCLK ---*/
                );

    GPIO->Direction.Register |= (
                    GPIO_MASK_UARTB_RD |
                    GPIO_MASK_UARTB_TD
                 );
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetPLL_Clock(union _ur8_pll_cfg *pll) {

    if (pll->Bits.nobypass)
        return ( ((MHZ(24) * (pll->Bits.mult+1))/(pll->Bits.prediv+1)) >> pll->Bits.half_enable);
    else
        return MHZ(24);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    return GetPLL_Clock(&CLOCK->PLL1);

}

/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    int async       = BOOTCR & (1<<26);
    int clk_ratio   = ((BOOTCR >> 24) & 0x3) + 1;

    if (async) {     /*--- asyncron ---*/
        if (CLOCK->CLOCK_CFG.Bits.sys_asyc_clk_sel) {
            return GetPLL_Clock(&CLOCK->PLL3) / clk_ratio;  /*--- PLL3 ---*/
        } else {    
            return GetPLL_Clock(&CLOCK->PLL2) / clk_ratio;  /*--- PLL2 ---*/
        }
    } else {         /*--- syncron ---*/
        return GetPLL_Clock(&CLOCK->PLL1) / clk_ratio;      /*--- PLL1 ---*/
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz %s\n", "UR8", 
                GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, (BOOTCR & (1<<26)) ? "":"syncron");

#if 0
    {
        unsigned int timing = *(volatile unsigned int *)(0xA8610820);
        char buffer[64];
        int HWRevision = get_HWRevision();

        switch (HWRevision) {
            case 122:   /*--- 7270 8MB ---*/
            case 139:   /*--- 7270 16MB ---*/
            case 135:   /*--- W920 ---*/

                /*--- DebugPrintf("SDRAM-Timing "); ---*/
                switch (timing) {
                    case 0x2225919:
                    case 0x1114616:
                    case 0x2214717:
                        /*--- DebugPrintf("-6 "); ---*/
                        sprintf(buffer,"%d.1.0.6", HWRevision);
                        break;
                    case 0x2215717:
                        /*--- DebugPrintf("-7.0 "); ---*/
                        sprintf(buffer,"%d.1.0.7", HWRevision);
                        break;
                    default:
                        /*--- DebugPrintf("default "); ---*/
                        sprintf(buffer,"%d.1.0.0", HWRevision);
                        break;
                }
                /*--- DebugPrintf("0x%x\n", timing); ---*/
                sys_setenv("HWRevision", buffer);
                break;
            default:
                break;
        }
    }
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern struct _urlader_config_ *urlader_config;
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
extern struct _Flash_Functions_    Flash;
extern unsigned int end;

#if defined(USE_SPI)
unsigned int load_filesystem(unsigned int mtd_index) {

    unsigned int mtd_start = urlader_mtds[mtd_index].start;
    unsigned int mtd_size = urlader_mtds[mtd_index].size;
    unsigned int filesystem_end, filesystem_start;
    unsigned int len, kernel_len, filesystem_len, new_memsize;
    unsigned int magic = 0;
    unsigned int buffer[3];

    Flash.Read((mtd_start+4), (char *)&kernel_len, sizeof(unsigned int)); /*--- an mtd_start finden wir die Länge des Kernels im Flash ---*/
    kernel_len = ((kernel_len + 3)>>2)<<2;

    filesystem_end = (mtd_start + mtd_size - sizeof(unsigned int));    /*--- src auf das Ende des mtd setzen ---*/
    filesystem_start = (mtd_start + kernel_len + (2*3*sizeof(unsigned int)));   /*--- Header abziehen! ---*/
    while ((magic != SQUASHFS_MAGIC) && (filesystem_start < filesystem_end)) {  /*--- auf der Suche nach dem Squashfs ---*/
        Flash.Read(filesystem_start, (char *)buffer, 3*sizeof(unsigned int));
        magic = buffer[0];
        filesystem_start += sizeof(unsigned int);
    }
    
    if (magic != SQUASHFS_MAGIC) {
        DebugPrintf("[load_filesystem] no filesystem found\n");
        return 0;
    }
    
    DBG_UR8("[load_filesystem] filesystem_start 0x%x filesystem_end 0x%x\n", filesystem_start, filesystem_end);

    filesystem_len = buffer[2];
    DBG_UR8("[load_filesystem] found filesystem 0x%x len %d\n", filesystem_start, filesystem_len);

    /*--- auf 1MB abrunden, für die MMU ---*/
    new_memsize = (urlader_config->memsize - filesystem_len)&(~((1<<20)-1));  
    DBG_UR8("[load_filesystem] new_memsize 0x%x\n", new_memsize);

    len = Flash.Read(filesystem_start, (unsigned char *)DRAM_BASE_ADDRESS + new_memsize, filesystem_len);
    if (len != filesystem_len) {
        DebugPrintf("[load_filesystem] Error len %d <> %d\n", len, filesystem_len);
        return 0;
    }

    sprintf(kernel_args_tmp, "mtdram1=0x%x,0x%x", DRAM_BASE_ADDRESS + new_memsize, DRAM_BASE_ADDRESS + urlader_config->memsize);
    DBG_UR8("[load_filesystem] kernel_args_tmp %s\n", kernel_args_tmp);

    return new_memsize;
}
#endif /*--- #if defined(USE_SPI) ---*/

/*------------------------------------------------------------------------------------------*\
 * die adressen der WLAN- + DECT-Config werden ein Array kopiert und dem Kernel in argv[3]
 * übergeben
\*------------------------------------------------------------------------------------------*/
#define UR8_MAX_CONFIG_ENTRIES 4
struct kernel_args kernel_args;
unsigned int config_vars[UR8_MAX_CONFIG_ENTRIES];

void setup_config_vars(void) {

    unsigned int offset=0, i=0;
    struct wlan_dect_config config;

    DBG_UR8("[setup_config_vars] URLADER_CONFIG_II_BASE 0x%x\n", URLADER_CONFIG_II_BASE);

    while (i<UR8_MAX_CONFIG_ENTRIES) {
        memcpy(&config, (unsigned char *)(FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset), sizeof(struct wlan_dect_config));

        DBG_UR8("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);

        switch (config.Version) {
            case 1:
            case 2:
                DBG_UR8("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);
                switch(config.Type) {
                    case WLAN:
                    case DECT:
                    case WLAN2:
                        if (!(config.Len > (URLADER_CONFIG_II_SIZE - offset))) {
                            config_vars[i] = FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset;
                            offset += config.Len + sizeof(struct wlan_dect_config);
                            DBG_UR8("[setup_config_vars] config_vars[%d] 0x%x offset 0x%x\n", i, config_vars[i], offset);
                            i++;
                        } else
                            return;
                        break;
                    default:
                        return;
                }
                break;
            default:
                return;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int load_from) {

    static char buf[KERNEL_ARGS_LEN];
    char *pp, *str_kernel_args[] = {"kernel_args", "kernel_args1", '\0'};
    int i;

#if defined(USE_SPI)
    unsigned int memsize;
    char    sbuf[64];
    memsize = urlader_config->memsize;
    if (load_from == START_FROM_FLASH) {
        memsize = load_filesystem(load_from);
        if (!memsize)
            return ERROR_LED_FIRMWARE_CHECK_SUM;
        sprintf(sbuf,"0x%08x", memsize);
        sys_setenv("memsize", sbuf);
    } 
    DBG_UR8("[prepare_kernel_start] memsize 0x%x\n", memsize);
#endif /*--- #if defined(USE_SPI) ---*/

    /*--- Change Direction of LED Pins to Input - nur beim NLR ---*/
    if (get_HWRevision() == 138) {
        GPIO->Direction.Register |= (led_config[0][led.config_index].gpio);
        BOOT->PullDown |= (1<<19)|(1<<21);
    }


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

    setup_config_vars();

    kernel_args.argc = argc;
    kernel_args.argv = argv;
    kernel_args.envp = (char **)env_vars;
    kernel_args.configp = (unsigned int **)config_vars;   

	copy_vector(0x80000080);    /*--- Interruptvektoren kopieren ---*/
	copy_vector(0x80000100);
    CLK_PDCR = 0;               /*--- alle Module für den Kernel einschalten ---*/
    FlushICache();
    FlushDCache();

    return &kernel_args;
}

/*------------------------------------------------------------------------------------------*\
 * wenn wir einen SPI-Flash haben müssen wir erst den gesamten Kernel ans Ende des Urladers
 * laden und von dort aus mit imageloader testen
\*------------------------------------------------------------------------------------------*/
unsigned int load_kernel(int mtd_index, unsigned int *start_address) {

    unsigned int address = urlader_mtds[mtd_index].start;
    unsigned int size = urlader_mtds[mtd_index].size; 

#if defined(USE_SPI)
    unsigned int read;
    if (address != -1) {
        Flash.Read(address+4, (char *)&size, sizeof(unsigned int));
        if (size != -1) {
            size += 2*3*sizeof(unsigned int);
            DBG_UR8("[load_kernel] from 0x%x to 0x%x\n", address, address+size);
            read = Flash.Read(address, (char *)&end, size);
            if (size == read) {
                *start_address = imageloader((unsigned char *)&end, size, NO_TEST_IMAGE);
                if (*start_address && (*start_address != 1)) {
                    return 0;
                }
            }
        }
    }
#else
    if (!make_checksum(address, size, CHECK_CRC)) {
        *start_address = imageloader((unsigned char *)address, size, NO_TEST_IMAGE);
        if (*start_address && (*start_address != 1)) {
            return 0;
        }
    }
#endif /*--- #if defined(USE_SPI) ---*/

    return ERROR_LED_FIRMWARE_ILLEGAL_CONFIG;
}

/*------------------------------------------------------------------------------------------*\
 *  sichern der Urladerconfig und initialisieren aller wichtigen Parameter
 *  beim UR8 ist die Urladerconfig erweitert um WLAN und DECT
\*------------------------------------------------------------------------------------------*/
extern struct _save_urlader_config_ save_urlader_config;
struct _urlader_config_ *save_urlader_configuration(void) {

    unsigned int *tmp = (unsigned int *)&save_urlader_config.data[URLADER_CONFIG_SIZE];

    save_urlader_config.start_addr = UNCACHED(FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE);

    save_urlader_config.size = URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    save_urlader_config.end_addr = save_urlader_config.start_addr + save_urlader_config.size;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;

    Flash->Read(save_urlader_config.start_addr, save_urlader_config.data, save_urlader_config.size);
    *tmp = 0xFFFFFFFF;  /*--- damit addr_tab_urlader_config nachträglich neu geschrieben werden kann ---*/

    return (struct _urlader_config_ *)save_urlader_config.data;    /*--- vor der Urladerconfig ist noch DECT+WLAN ---*/
}

