/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "ar9344_soc.h"
#include "emif.h"
#include "led.h"
#include "memory.h"
#include "wasp.h"
#include "virian_mac.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"

#include "hw_reset.h"
#include "hw_clock.h"
#include "hw_gpio.h"

#include "queue.h"
#include "timer.h"

extern Queue free_Queue;
extern struct _urlader_config_     *urlader_config;

#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)        /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_AR9(args...)
#endif

/*------------------------------------------------------------------------------------------*\
 *                         13  16  15   Virian
 * |---o----o----o----o----o---o---o----|
 *
\*------------------------------------------------------------------------------------------*/
#define MAX_LED_CONFIGS     2
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<18)|(1<<19)|(1<<20)|(1<<21)|(1<<22), 18, 22, 0},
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

    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR9344_GPIO_BASE));
    int on_off = led.status[index].on_off;

    DBG_LED("[led_gpio_load] index %d on_off %d\n", index , led.status[index].on_off);
    if (on_off)     /*--- led on ---*/
        GPIO->CLEAR = (1<<index);
    else            /*--- led off ---*/         
        GPIO->SET   = (1<<index);      /*--- alle LED werden invers gesteuert ---*/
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
\*------------------------------------------------------------------------------------------*/
void init_led(void) {

    int i;
    struct hw_gpio         *const GPIO = (struct hw_gpio *)&(*(volatile unsigned int *)(AR9344_GPIO_BASE));

#if 0
    int HWRevision = get_HWRevision();

    switch (HWRevision) {
        case 156:
            led.config_index = 1;
            break;
        default:
            led.config_index = 0;
            break;
    }
#else
    led.config_index = 0;
#endif

    for (i=0;i<32;i++) {
        if ( led_config[led.config_index].gpio & (1<<i) )
            led.status[i].set = led_gpio_load;
    }

    GPIO->OE &= ~led_config[led.config_index].gpio;

    led_set(ALL_LED, LED_ON);
    Enqueue_Timer(&free_Queue, TIMER_LED_OFF, timer_getvalue() + 500);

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
\*------------------------------------------------------------------------------------------*/
void init_power(void) {

    /* Switching regulator settings */
    ar7240_reg_wr_nf(0x18116c40, 0x633c8176); /* AR_PHY_PMU1 */
    ar7240_reg_wr_nf(0x18116c44, 0x10380000); /* AR_PHY_PMU2 */

    *(volatile unsigned int *)(AR9344_RESET_BASE + RESET_REQ_OFF) = ~(
            RST_RESET_I2S_RESET_MASK |
            /*--- RST_RESET_MBOX_RESET_MASK | ---*/
            RST_RESET_LUT_RESET_MASK |
            /*--- RST_RESET_USB_PHY_SUSPEND_OVERRIDE_MASK | ---*/
            /*--- RST_RESET_USB_PHY_RESET_MASK | ---*/
            /*--- RST_RESET_USB_HOST_RESET_MASK | ---*/
            /*--- RST_RESET_PCIE_RESET_MASK | ---*/
            /*--- RST_RESET_PCIE_PHY_RESET_MASK | ---*/
            RST_RESET_ETH_SWITCH_RESET_MASK |
            RST_RESET_GE0_MAC_RESET_MASK |
            /*--- RST_RESET_USB_PHY_ARESET_MASK | ---*/
            RST_RESET_ETH_SWITCH_ARESET_MASK |
            RST_RESET_GE1_MAC_RESET_MASK |
            /*--- RST_RESET_NANDF_RESET_MASK | ---*/
            /*--- RST_RESET_USB_PHY_PLL_PWD_EXT_MASK | ---*/
            RST_RESET_DDR_RESET_MASK |
            /*--- RST_RESET_UART1_RESET_MASK | ---*/
            /*--- RST_RESET_PCIEEP_RESET_MASK | ---*/
            RST_RESET_HOST_RESET_INT_MASK |
            RST_RESET_CPU_COLD_RESET_MASK |
            RST_RESET_CPU_NMI_MASK |
            RST_RESET_GE0_MDIO_RESET_MASK |
            RST_RESET_GE1_MDIO_RESET_MASK |
            RST_RESET_FULL_CHIP_RESET_MASK |
            RST_RESET_CHKSUM_ACC_RESET_MASK |
            /*--- RST_RESET_PCIEEP_RST_INT_MASK | ---*/
            RST_RESET_RTC_RESET_MASK |
            RST_RESET_EXTERNAL_RESET_MASK |
            RST_RESET_HDMA_RESET_MASK |
            RST_RESET_SLIC_RESET_MASK |
            RST_RESET_HOST_RESET_MASK
        );

}

/*------------------------------------------------------------------------------------------*\
 * der externe PHY muss beim Anlegen der Clock noch im Reset (GPIO0) sein!!!
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

#if defined(USE_40MHZ)
    *(volatile unsigned int *)(AR9344_PLL_BASE + SWITCH_CLOCK_SPARE_OFF) &= ~1;      /*--- set 40MHz Refclk ---*/
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetPLL_freq(unsigned int pll) {

    unsigned int value, nint, pll_div;

    value = ar7240_reg_rd(pll);

    nint = CPU_PLL_CONFIG_NINT_GET(value);
    pll_div = CPU_PLL_CONFIG_REFDIV_GET(value);

    if (pll_div)
#if defined(USE_40MHZ)
        return (MHZ(40) * nint)/pll_div;
#else
        return (MHZ(25) * nint)/pll_div;
#endif
    else
#if defined(USE_40MHZ)
        return (MHZ(40) * nint);
#else
        return (MHZ(25) * nint);
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int ahb_clk_source, value;
    unsigned int clock;

    value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);
    ahb_clk_source = CPU_DDR_CLOCK_CONTROL_AHBCLK_FROM_DDRPLL_GET(value);

    if (ahb_clk_source) {
        clock = GetPLL_freq(AR9344_CPU_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    } else {
        clock = GetPLL_freq(AR9344_DDR_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    unsigned int value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);

    if (CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value)) {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG) / CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value) + 1);
    } else {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG));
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
 * weitere plattformspezifische Initialisierungen 
\*------------------------------------------------------------------------------------------*/
char *nfs_bootstring = "root=/dev/nfs rw nfsroot=192.168.178.252:/mnt/rootfs_neon";
void late_init(void) {

    char buffer[256];
    char *fs_start, *kernel_args;

    sprintf(buffer, "nor_size=0x%x sflash_size=%dMB nand_size=%dMB", urlader_config->flashsize, SFLASH_SIZE>>20, NANDFLASH_SIZE>>20);
    sys_setenv("flashsize", buffer);

    fs_start = sys_getenv("linux_fs_start");
    if (fs_start) {
        if (!strcmp(fs_start, "nfs")) {
            /*--- wird nur gesetzt, wenn kernel_args1 nicht gesetzt ist - dadurch können sie geändert werden ---*/
            kernel_args = sys_getenv("kernel_args1");
            if (!kernel_args) { 
                sys_setenv("kernel_args1", nfs_bootstring);
            }
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz\n", "AR9341", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);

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
                            config_vars[i] = FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset;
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

    sprintf(buf + strlen(buf), "%sconsole=ttyS0,115200n8r", strlen(buf) ? "&" : "");

    pp = sys_getenv("flashsize");
    sprintf(buf + strlen(buf), "&%s", pp);

    pp = sys_getenv("maca");
    sprintf(buf + strlen(buf), "&ethaddr=%s", pp);

    pp = sys_getenv("linux_fs_start");
    if (pp && !strcmp(pp, "nfs")) {
        sprintf(buf + strlen(buf), "&ip=192.168.178.1:192.168.178.1:192.168.178.1:255.255.255.0:fritz_box:eth0:on");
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

    Cpmac_Exit();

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

    save_urlader_config.start_addr = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE;

    save_urlader_config.size = URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    save_urlader_config.end_addr = save_urlader_config.start_addr + save_urlader_config.size;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;

    Flash->Read(save_urlader_config.start_addr, save_urlader_config.data, save_urlader_config.size);
    *tmp = 0xFFFFFFFF;  /*--- damit addr_tab_urlader_config nachträglich neu geschrieben werden kann ---*/

    return (struct _urlader_config_ *)save_urlader_config.data;    /*--- vor der Urladerconfig ist noch DECT+WLAN ---*/
}

