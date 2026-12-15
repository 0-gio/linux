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
#include "led.h"
#include "memory.h"
#include "ar9.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "hw_boot.h"
#include "hardware.h"
#include "ar9_mac.h"
#include "hw_gpio.h"


struct _ar9_clock *ar9_clock = (struct _ar9_clock *)UNCACHED(AR9_CGU_BASE);
struct _ar9_reset *ar9_reset = (struct _ar9_reset *)UNCACHED(AR9_RCU_BASE);
struct _ar9_ddr   *ar9_ddr   = (struct _ar9_ddr   *)UNCACHED(AR9_DDR_BASE);

extern struct _urlader_config_     *urlader_config;

#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)     DebugPrintf(args)
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)
#endif

/*------------------------------------------------------------------------------------------*\
 *     44   47   38   37   35    grün        Benito
 * |---o----o----o----o----o------------|
 *     45                        rot
\*------------------------------------------------------------------------------------------*/

#define MAX_LED_CONFIGS     2
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<(35-32))|(1<<(37-32))|(1<<(38-32))|(1<<(44-32))|(1<<(45-32))|(1<<(47-32)), (44-32), (45-32), 0},
    { 0 , 0, 0, 0, 0}
};
 
struct _led_ led;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * die Power-Led liegt im Moment immer an Position 0 und wird invers angesteuert
\*------------------------------------------------------------------------------------------*/
void led_gpio_load(unsigned int index) {

    int on_off = led.status[index].on_off;

    DBG_LED("[led_gpio_load] index %d on_off %d\n", index , led.status[index].on_off);
    if (on_off)     /*--- led on ---*/
        *(AMAZON_S_GPIO_P2_OUT) &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         
        *(AMAZON_S_GPIO_P2_OUT) |=  (1<<index);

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
void led_toggle(unsigned int leds) {

    DBG_LED("[led_toggle] 0x%x\n", leds);
    led_set(leds, LED_TOGGLE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_HWRevision(void) {

    char buffer[64];
    char *p, *q;
    unsigned int  Revision = 0;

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
        myatox(buffer, &Revision);
        DBG_LED("HWRevision %d %s\n", Revision, buffer);
    }
    return Revision;
}

/*------------------------------------------------------------------------------------------*\
 *  45 rot  44   47   39   37   35    grün        
\*------------------------------------------------------------------------------------------*/
void init_led(void) {

    int i,HWRevision;

    HWRevision = get_HWRevision();

    switch (HWRevision) {
        case 156:
            led.config_index = 1;
            break;
        default:
            led.config_index = 0;
            break;
    }

    for (i=0;i<32;i++) {
        if ( led_config[led.config_index].gpio & (1<<i) )
            led.status[i].set = led_gpio_load;
    }

	*(AMAZON_S_GPIO_P2_ALTSEL0) &= ~(led_config[led.config_index].gpio);
	*(AMAZON_S_GPIO_P2_ALTSEL1) &= ~(led_config[led.config_index].gpio);
    *(AMAZON_S_GPIO_P2_OD)      |=  (led_config[led.config_index].gpio);
    *(AMAZON_S_GPIO_P2_DIR)     |=  (led_config[led.config_index].gpio);

    led_set(ALL_LED, LED_ON);
    delay(50000000);
    led_set(ALL_LED, LED_OFF);

}

#define AMAZON_S_CGU_SYS                      ((volatile u32*)(AR9_CGU_BASE + 0x0010))
/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x18)
        return 393219000;       /*--- use PLL1 ---*/ 
    else
        return 333333333;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetDDR_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x1)
        return 166666665;
    else
        return (GetSystem_Clock() >> 1);

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x4)
        return GetDDR_Clock();
    else
        return GetSystem_Clock();

}

/*------------------------------------------------------------------------------------------*\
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

    ar9_clock->interface.Bits.CLKOD0 = 1;   /*--- set CLKOUT0 to 1MHz ---*/ 

    /*--- set CLKOUT0 ---*//*--- sync ext. Schaltregler ---*/
	*(AMAZON_S_GPIO_P0_ALTSEL0) |=  (1<<8);
	*(AMAZON_S_GPIO_P0_ALTSEL1) &= ~(1<<8);
    *(AMAZON_S_GPIO_P0_OD)      |=  (1<<8);
    *(AMAZON_S_GPIO_P0_DIR)     |=  (1<<8);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

#if defined(USE_NAND)
    /*--- enable NAND-Controller ---*/
    nand_init_flash_device();
#endif

}

/*------------------------------------------------------------------------------------------*\
 * initialisieren des Flash-interfaces
\*------------------------------------------------------------------------------------------*/
/*--- GPIO 34 & 36 sind ETH-Reset ---*/
#define PHY_RESET_GPIOS_P2 ((1<<2)|(1<<4))

void init_platform(void) {

    struct _ar9_ebu   *ar9_ebu = (struct _ar9_ebu *)UNCACHED(AR9_EBU_BASE_ADDR);

    ar9_ebu->EBU_CONF_0.Reg =
        /*--- AR9_EBU_CONFIGURATION_REGISTER_ADSWP      | ---*/ /*--- Address Swapping on ---*/
        AR9_EBU_CONFIGURATION_REGISTER_PW(1)      | /*--- 16-bit Data Width Control ---*/
        AR9_EBU_CONFIGURATION_REGISTER_ALEC	(3)   | /*--- # Additional Setup cycles for Address Latch Enable ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_BCGEN(1)   | /*--- Byte Control Signal Timing Mode: Intel/Infineon ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITWRC(7) | /*--- # Write Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITRDC(3) | /*--- # Read Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_HOLDC(3)   | /*--- # Hold Wait Cycles ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_RECOVC(3)  | /*--- # Recovery Cycles ---*/
        AR9_EBU_CONFIGURATION_REGISTER_CMULT(3);    /*--- Multiplier is 16 ---*/ 

    ar9_ebu->EBU_ADDR_SEL_0.Reg =
        AR9_EBU_ADDRESS_SELECT_REGISTER_BASE(0x10000) | /*--- Flash Base 0xb0000000 >> 12 ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_MASK(3)       | /*--- Address Mask der BASE ab Bit 26 abwärts (Bit 31-27 immer signigikant)  ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_REGEN;          /*--- Memory Region Enabled ---*/

    ar9_ebu->EBU_CONF_0.Bits.WRDIS = 0;  /*--- Write Protection aus ---*/
    ar9_ebu->EBU_CONF_1.Bits.WRDIS = 0;  /*--- Write Protection aus ---*/

    /*--- reset external PHYs ---*/
    *AMAZON_S_GPIO_P2_OUT       &= ~PHY_RESET_GPIOS_P2; 
    *AMAZON_S_GPIO_P2_OD        |=  PHY_RESET_GPIOS_P2;
    *AMAZON_S_GPIO_P2_DIR       |=  PHY_RESET_GPIOS_P2;
    *AMAZON_S_GPIO_P2_ALTSEL0   &= ~PHY_RESET_GPIOS_P2;
    *AMAZON_S_GPIO_P2_ALTSEL1   &= ~PHY_RESET_GPIOS_P2;

    delay(100);

#if 0
    /*--- 25MHz Clockout GPIO 3 ---*/
    *AMAZON_S_GPIO_P0_ALTSEL0   = *AMAZON_S_GPIO_P0_ALTSEL0 |  (1<<3);
    *AMAZON_S_GPIO_P0_ALTSEL1   = *AMAZON_S_GPIO_P0_ALTSEL1 & ~(1<<3);
    *AMAZON_S_GPIO_P0_DIR       = *AMAZON_S_GPIO_P0_DIR     |  (1<<3);
    *AMAZON_S_GPIO_P0_OD        = *AMAZON_S_GPIO_P0_OD      |  (1<<3);
#endif

    /*--- GPIO 42+43 - MDIO ---*/
    *AMAZON_S_GPIO_P2_ALTSEL0   |=  (0xc00);
    *AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0xc00);
    *AMAZON_S_GPIO_P2_DIR       |=  (0xc00);
    *AMAZON_S_GPIO_P2_OD        |=  (0xc00);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int reboot_cause(unsigned int flag) {

    switch ((flag >> 24) & (0xA8)) {
        case 0x08:          /*--- POR Reset ---*/
            return 0;
        case 0x20:          /*--- Software Reset ---*/
            return 1;
        case 0x80:          /*--- watchdog Reset ---*/
            return 2;
        default:
            return flag >> 24;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern struct _Flash_Functions_    *Flash;
extern struct _Flash_Functions_    nand_Flash;
extern struct _Flash_Functions_    spi_Flash;
unsigned int flash_size_error(void) {

#if defined(USE_SPI)
    if (spi_Flash.Device.Size != SFLASH_SIZE) {
        DebugPrintf("<ERROR ungueltige sFlashsize>");
        return 1;
    }
#endif
#if defined(USE_NAND)
    if ((nand_Flash.Device.Size << 20) != NANDFLASH_SIZE) {
        DebugPrintf("<ERROR ungueltige nandFlashsize>");
        return 1;             /*--- die INFO- LED zeigt Fehler ---*/
    }
#endif
#if !defined(USE_NAND) && !defined(USE_SPI)
    if (getflashsize() != urlader_config->flashsize) {
        DebugPrintf("<ERROR ungueltige Flashsize>");
        return 1;
    }
#endif
    return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int show_tuneresults(int argc, char *argv[]) {

    DebugPrintf("MC_DC15 0x%x\n", *(volatile unsigned int *)RESULT_REG_DC15);
    DebugPrintf("MC_DC21 0x%x\n", *(volatile unsigned int *)RESULT_REG_DC21);
    DebugPrintf("MC_DC22 0x%x\n", *(volatile unsigned int *)RESULT_REG_DC22);
    DebugPrintf("MC_DC24 0x%x\n", *(volatile unsigned int *)RESULT_REG_DC24);
    return 0;

}

/*------------------------------------------------------------------------------------------*\
 * weitere plattformspezifische Initialisierungen 
\*------------------------------------------------------------------------------------------*/
char *nfs_bootstring = "root=/dev/nfs rw nfsroot=192.168.178.252:/mnt/rootfs_ar9";
void late_init(void) {

    char buffer[256];
    char *fs_start, *kernel_args;

    sprintf(buffer, "nor_size=%dMB", urlader_config->flashsize>>20);
            /*--- SFLASH_SIZE>>10, NANDFLASH_SIZE>>20); ---*/
    sys_setenv("flashsize", buffer);

    fs_start = sys_getenv("linux_fs_start");
    if (fs_start) {
        if (!strcmp(fs_start, "nfs")) {
            /*--- wird nur gesetzt, wenn kernel_args1 nicht gesetzt ist - dadurch können sie geändert werden ---*/
            kernel_args = sys_getenv("kernel_args1");
            if (!kernel_args) { 
                sys_setenv("kernel_args1", nfs_bootstring);
            }
        } else {
            switch (fs_start[0]) {
                case '0':
                    urlader_mtds[0].start = urlader_config->mtd[0].start;
                    urlader_mtds[1].start = urlader_config->mtd[1].start;
                    break;
                case '1':
                    urlader_mtds[0].start = urlader_config->mtd[0].start + urlader_config->mtd[0].size + urlader_config->mtd[1].size;
                    urlader_mtds[1].start = urlader_config->mtd[1].start + urlader_config->mtd[0].size + urlader_config->mtd[1].size;
                    break;
            }
            /*--- DebugPrintf("[%s] mtd[0].start 0x%x mtd[1].start 0x%x\n", __FUNCTION__, urlader_mtds[0].start, urlader_mtds[1].start); ---*/

            kernel_args = sys_getenv("kernel_args1");
            /*--- wird nur gelöscht wenn es der string ist, den wir auch gesetzt haben ---*/
            if (kernel_args && !strcmp(kernel_args, nfs_bootstring)) {
                sys_unsetenv("kernel_args1");
            }
        }
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz/%dMHz\n", "AR9", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, GetDDR_Clock()/1000000);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
extern unsigned int end;

/*------------------------------------------------------------------------------------------*\
 * die adressen der WLAN- + DECT-Config werden ein Array kopiert und dem Kernel in argv[3]
 * übergeben
\*------------------------------------------------------------------------------------------*/
#define AR9_MAX_CONFIG_ENTRIES 8
struct kernel_args kernel_args;
unsigned int config_vars[AR9_MAX_CONFIG_ENTRIES];

void setup_config_vars(void) {

    unsigned int offset=0, i=0;
    struct wlan_dect_config config;

    DBG_AR9("[setup_config_vars] URLADER_CONFIG_II_BASE 0x%x\n", URLADER_CONFIG_II_BASE);

#if defined(USE_SPI)
    set_flash_type(TYPE_SPI);
#endif

    while (i<AR9_MAX_CONFIG_ENTRIES) {
        Flash->Read(FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset, (unsigned char *)&config, sizeof(struct wlan_dect_config));

        DBG_AR9("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);

        switch (config.Version) {
            case 1:
            case 2:
                DBG_AR9("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);
                switch(config.Type) {
                    case WLAN:
                    case DECT:
                    case WLAN2:
                        if (!(config.Len > (URLADER_CONFIG_II_SIZE - offset))) {
                            config_vars[i] = URLADER_CONFIG_II_BASE + offset;
                            offset += config.Len + sizeof(struct wlan_dect_config);
                            DBG_AR9("[setup_config_vars] config_vars[%d] 0x%x offset 0x%x\n", i, config_vars[i], offset);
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

    sprintf(buf + strlen(buf), "%sconsole=ttyS1,115200n8r", strlen(buf) ? "&" : "");
#if 0
    if (SFLASH_SIZE)
        sprintf(buf + strlen(buf), "&sflash_size=%dKB", SFLASH_SIZE>>10);
    if (NANDFLASH_SIZE)
        sprintf(buf + strlen(buf), "&nand_size=%dMB", NANDFLASH_SIZE>>20);
#endif

    pp = sys_getenv("flashsize");
    sprintf(buf + strlen(buf), "&%s", pp);

    pp = sys_getenv("maca");
    sprintf(buf + strlen(buf), "&ethaddr=%s", pp);

    pp = sys_getenv("linux_fs_start");
    if (pp && !strcmp(pp, "nfs")) {
        sprintf(buf + strlen(buf), "&ip=192.168.178.1:192.168.178.1:192.168.178.1:255.255.255.0:fritz_benito:eth0:on");
    }

    /*--- DebugPrintf("\n{%s}\n", buf); ---*/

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

    amazon_s_switch_halt();

    FlushICache();
    FlushDCache();

    return &kernel_args;
}

/*------------------------------------------------------------------------------------------*\
 * wenn wir einen SPI-Flash haben müssen wir erst den gesamten Kernel ans Ende des Urladers
 * laden und von dort aus mit imageloader testen
\*------------------------------------------------------------------------------------------*/
extern unsigned int be_lfix(unsigned int i);
unsigned int load_kernel(int mtd_index, unsigned int *start_address) {

    unsigned int address = urlader_mtds[mtd_index].start;
    unsigned int size = urlader_mtds[mtd_index].size; 

#if defined(USE_NAND)
    set_flash_type(TYPE_NAND);
    unsigned int read;
    if (address != -1) {
        Flash->Read(address+4, (unsigned char *)&size, sizeof(unsigned int));
        size = be_lfix(size);
        if (size != -1) {
            size += 2*3*sizeof(unsigned int);
            DBG_AR9("[load_kernel] from 0x%x to 0x%x\n", address, address+size);
            read = Flash->Read(address, (unsigned char *)&end, size);
            DBG_AR9("[load_kernel] read 0x%x size 0x%x\n", read, size);
            set_flash_type(TYPE_SPI);
            if (size == read) {
                *start_address = imageloader((unsigned char *)&end, size, NO_TEST_IMAGE);
                if (*start_address && (*start_address != 1)) {
                    return 0;
                }
            }
        }
    }
#else /*--- #if defined(USE_NAND) ---*/
    if (!make_checksum(address, size, CHECK_CRC)) {
        *start_address = imageloader((unsigned char *)address, size, NO_TEST_IMAGE);
        if (*start_address && (*start_address != 1)) {
            return 0;
        }
    }
#endif /*--- #else ---*/ /*--- #if defined(USE_NAND) ---*/

    return ERROR_LED_FIRMWARE_ILLEGAL_CONFIG;
}

/*------------------------------------------------------------------------------------------*\
 *  sichern der Urladerconfig und initialisieren aller wichtigen Parameter
 *  beim AR9 ist die Urladerconfig erweitert um WLAN und DECT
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

