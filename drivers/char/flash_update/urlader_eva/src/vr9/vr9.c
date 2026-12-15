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
#include "vr9.h"
#include "hw_ebu.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "vr9_mac.h"
#include "hw_gpio.h"

#include "queue.h"
#include "timer.h"

extern struct _urlader_config_ *urlader_config;

extern Queue free_Queue;

struct _vr9_clock *vr9_clock = (struct _vr9_clock *)UNCACHED(VR9_CGU_BASE);

#ifndef NDEBUG
#define DBG_LED(args...)     /*--- DebugPrintf(args) ---*/
#define DBG_VR9(args...)     /*--- DebugPrintf(args) ---*/
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_VR9(args...)
#endif

/*------------------------------------------------------------------------------------------*\
 *     32   38   39   36   47    grün        VR9
 * |---o----o----o----o----o------------|
 *     33                  34    rot
\*------------------------------------------------------------------------------------------*/

#define MAX_LED_CONFIGS     3
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<(32-32))|(1<<(33-32))|(1<<(34-32))|(1<<(36-32))|(1<<(38-32))|(1<<(39-32))|(1<<(47-32)), (32-32), (34-32), 0}, /*--- alte 3370 ---*/
    { 0 , (1<<(32-32))|(1<<(33-32))|(1<<(34-32))|(1<<(35-32))|(1<<(36-32))|(1<<(38-32))|(1<<(47-32)), (32-32), (34-32), 0}, /*--- neue 3370 ---*/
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
        *(GPIO_P2_OUT) &= ~(1<<index);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         
        *(GPIO_P2_OUT) |=  (1<<index);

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
int get_HWSubRevision(void) {

    unsigned int HWSubRevision;
    char *p = sys_getenv("HWSubRevision");

    if (p) {
        if (myatox(p, &HWSubRevision))
            return HWSubRevision;
    }
    /*--- DebugPrintf("{%s} %d\n", __FUNCTION__, HWSubRevision); ---*/
    return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_led(void) {

    int i,HWRevision;

    HWRevision = get_HWRevision();

    switch (HWRevision) {
        case 177:
        case 181:
        case 183:
            led.config_index = 1;
            break;
        default:
            if (get_HWSubRevision() < 2)
                led.config_index = 0;
            else
                led.config_index = 1;
            break;
    }

    for (i=0;i<32;i++) {
        if ( led_config[led.config_index].gpio & (1<<i) )
            led.status[i].set = led_gpio_load;
    }

	*(GPIO_P2_ALTSEL0) &= ~(led_config[led.config_index].gpio);
	*(GPIO_P2_ALTSEL1) &= ~(led_config[led.config_index].gpio);
    *(GPIO_P2_OD)      |=  (led_config[led.config_index].gpio);
    *(GPIO_P2_DIR)     |=  (led_config[led.config_index].gpio);

    led_set(ALL_LED, LED_ON);
    Enqueue_Timer(&free_Queue, TIMER_LED_OFF, timer_getvalue() + 500);

}

#define CGU_SYS                      ((volatile u32*)(VR9_CGU_BASE + CGU_SYS_OFF))
#define CGU_IF_CLK                   ((volatile u32*)(VR9_CGU_BASE + CGU_IF_CLK_OFF))
/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    switch ((*CGU_IF_CLK) >> 25) {
        case 0:
        case 1:
        case 10:
            return 62500000;
        case 2:
            return 83500000;
        case 3:
        case 4:
        case 5:
            return 125000000;
        case 6:
            return 167000000;
        case 7:
            return 200000000;
        case 8:
            return 250000000;
        case 9:
            return 300000000;
        case 11:
            return 98304000;
        case 12:
            return 150000000;
        case 13:
            return 196608000;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    /*--- DebugPrintf("[%s] 0x%x\n", __FUNCTION__, *(CGU_SYS)); ---*/
    switch (*(CGU_SYS) >> 4) {
        case 1:
            return MHZ(500);
        case 2:
            return MHZ(393);
        case 3:
            return MHZ(333);
        case 6:
            return MHZ(197);
        case 7:
            return MHZ(166);
        case 8:
            return MHZ(125);
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetDDR_Clock(void){

    switch (*(CGU_SYS) & 0x7) {
        case 0:
            return GetCPU_Clock();
        case 2:
            return GetCPU_Clock() >> 1;
        case 3: 
            return ((GetCPU_Clock() * 2) / 5);
        case 4:
            return GetCPU_Clock() / 3;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_fpiclk(void) {

    unsigned int fpi_clk = *(CGU_IF_CLK) >> 25;

    switch (fpi_clk) {
        case 0:
        case 1:
        case 10:
            return MHZ(625)/10;
        case 2:
            return MHZ(835)/10;
        case 3:
        case 4:
        case 5:
            return MHZ(125);
        case 6:
            return MHZ(167);
        case 7:
            return MHZ(200);
        case 8:
            return MHZ(250);
        case 9:
            return MHZ(300);
        case 11:
            return MHZ(983)/10;
        case 12:
            return MHZ(150);
        case 13:
            return MHZ(1966)/10;
        default:
            return 0;
    }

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
#if 0
void config_dcdc(unsigned char value) {

    u8 inc=0;
    u8 orig=REG8(0xbf106a0B);

    if (orig > value) 
        inc=-1;
    else if (orig <value)	
        inc=1;
    else 
        return;
    while ( REG8(0xbf106a0B)!= value) {
        delay(10000);
        REG8(0xbf106a0B) +=inc; 
    }	

}
#endif

/*------------------------------------------------------------------------------------------*\
 * alles was nicht benötigt wird kann abgeschaltet werden, gesetzte Bits schalten ab
\*------------------------------------------------------------------------------------------*/
#define VR9_CGU_IF_CLK           ((volatile u32*)(VR9_CGU_BASE + CGU_IF_CLK_OFF))
void init_power(void) {

    /*--- config_dcdc(0x7B); ---*/

    /*------------------------------------------------------------------------------------------*\
     * Behebung PHY-Probleme
    \*------------------------------------------------------------------------------------------*/
    REG8(0xbf106a00 + 0x8)  = 249;
    REG8(0xbf106a00 + 0x7) |= (1<<5);


#if 0
	*(GPIO_P0_ALTSEL0) |=  ((1<<2)|(1<<3)|(1<<7)|(1<<8));      /*--- CLK_OUT3 | CLK_OUT2 | CLK_OUT1 | CLK_OUT0 ---*/
	*(GPIO_P0_ALTSEL1) &= ~((1<<2)|(1<<3)|(1<<7)|(1<<8));
    *(GPIO_P0_OD)      |=  ((1<<2)|(1<<3)|(1<<7)|(1<<8));
    *(GPIO_P0_DIR)     |=  ((1<<2)|(1<<3)|(1<<7)|(1<<8));

    (*VR9_CGU_IF_CLK)  &= ~((3<<14)|(3<<12)|(3<<10)|(3<<8));   /*--- CLK_OUT0, CLK_OUT1, CLK_OUT2, CLK_OUT3 = 0 ---*/
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

#if defined(USE_NAND)
    nand_init_flash_device();       /*--- enable NAND-Controller ---*/
#endif

}

#if 0
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void unreset_switch(void) {


}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

#if defined(CFG_BOOT_FROM_NOR)
    struct ebu_register   *vr9_ebu = (struct ebu_register *)UNCACHED(VR9_EBU_BASE);

    vr9_ebu->con0.Register =
        /*--- AR9_EBU_CONFIGURATION_REGISTER_ADSWP      | ---*/ /*--- Address Swapping on ---*/
        AR9_EBU_CONFIGURATION_REGISTER_PW(1)      | /*--- 16-bit Data Width Control ---*/
        AR9_EBU_CONFIGURATION_REGISTER_ALEC	(3)   | /*--- # Additional Setup cycles for Address Latch Enable ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_BCGEN(1)   | /*--- Byte Control Signal Timing Mode: Intel/Infineon ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITWRC(7) | /*--- # Write Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITRDC(3) | /*--- # Read Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_HOLDC(3)   | /*--- # Hold Wait Cycles ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_RECOVC(3)  | /*--- # Recovery Cycles ---*/
        AR9_EBU_CONFIGURATION_REGISTER_CMULT(3);    /*--- Multiplier is 16 ---*/ 

    vr9_ebu->addr_sel0.Register =
        AR9_EBU_ADDRESS_SELECT_REGISTER_BASE(0x10000) | /*--- Flash Base 0xb0000000 >> 12 ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_MASK(3)       | /*--- Address Mask der BASE ab Bit 26 abwärts (Bit 31-27 immer signigikant)  ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_REGEN;          /*--- Memory Region Enabled ---*/

    vr9_ebu->con0.Bits.wrdis = 0;  /*--- Write Protection aus ---*/
    vr9_ebu->con1.Bits.wrdis = 0;  /*--- Write Protection aus ---*/
#endif

    /*--- GPIO 37 + GPIO 44 - Output ---*/ 
    *GPIO_P2_ALTSEL0   = *GPIO_P2_ALTSEL0 & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_ALTSEL1   = *GPIO_P2_ALTSEL1 & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_DIR       = *GPIO_P2_DIR     |  ((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_OD        = *GPIO_P2_OD      & ~((1<<(37-32))|(1<<(44-32)));
    *GPIO_P2_OD        = *GPIO_P2_OD      |                (1<<(44-32));        
    *GPIO_P2_OUT       = *GPIO_P2_OUT     & ~((1<<(37-32))|(1<<(44-32)));   /*--- reset external PHYs ---*/

    /*--- config external MDIO-Pins ---*/
    *GPIO_P2_ALTSEL0 = *GPIO_P2_ALTSEL0 |  (0xc00);
    *GPIO_P2_ALTSEL1 = *GPIO_P2_ALTSEL1 & ~(0xc00);
    *GPIO_P2_DIR     = *GPIO_P2_DIR     |   0x800;
    *GPIO_P2_OD      = *GPIO_P2_OD      |   0xc00;

    delay(10);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int reboot_cause(unsigned int flag) {

    /*--- DebugPrintf("[%s] flag 0x%x ", __FUNCTION__, flag); ---*/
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

#if defined(USE_SPI) || defined(USE_NAND)
    DBG_VR9("SPI 0x%x 0x%x\n", spi_Flash.Device.Size, SFLASH_SIZE);
    DBG_VR9("NAND 0x%x 0x%x\n", nand_Flash.Device.Size << 20, NANDFLASH_SIZE);
    /*--- bei den ersten Geräten ist der NAND-Flash größer als eingestellt ---*/
    if ((spi_Flash.Device.Size != SFLASH_SIZE)) { /*--- || ((nand_Flash.Device.Size << 20) != NANDFLASH_SIZE)) { ---*/
        DebugPrintf("<ERROR ungueltige Flashsize>");
        return 1;             /*--- die INFO- LED zeigt Fehler ---*/
    }
    return 0;
#else
    if ((Flash->Device.Size != FLASH_SIZE)) { 
        DebugPrintf("<ERROR ungueltige Flashsize>");
        return 1;             /*--- die INFO- LED zeigt Fehler ---*/
    }
    return 0;
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void disable_dcdc(void) {

    REG8(0xbf106a00 + 0x0c) = 0x88;
    REG8(0xbf106a20 + 0x10) = 0x78;
    REG8(0xbf106a00 + 0x11) = 0x0;

}

/*------------------------------------------------------------------------------------------*\
 * weitere plattformspezifische Initialisierungen 
\*------------------------------------------------------------------------------------------*/
char *nfs_bootstring = "root=/dev/nfs rw nfsroot=192.168.178.252:/mnt/rootfs_ar9";
void late_init(void) {

    char buffer[256];
    char *fs_start, *kernel_args;
    int HWSubRevision = get_HWSubRevision();
    int HWRevision    = get_HWRevision();

    sprintf(buffer, "nor_size=%dMB sflash_size=%dKB nand_size=%dMB", urlader_config->flashsize>>20, SFLASH_SIZE>>10, NANDFLASH_SIZE>>20);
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

            kernel_args = sys_getenv("kernel_args1");
            /*--- wird nur gelöscht wenn es der string ist, den wir auch gesetzt haben ---*/
            if (kernel_args && !strcmp(kernel_args, nfs_bootstring)) {
                sys_unsetenv("kernel_args1");
            }
        }
    }

    switch (HWRevision) {
        case 181:
        case 183:
            disable_dcdc();

            /*--- 25MHz Clockin on GPIO 3 ---*/
            *GPIO_P0_ALTSEL0   = *GPIO_P0_ALTSEL0 |  (1<<3);
            *GPIO_P0_ALTSEL1   = *GPIO_P0_ALTSEL1 & ~(1<<3);
            *GPIO_P0_DIR       = *GPIO_P0_DIR     & ~(1<<3);
            *GPIO_P0_OD        = *GPIO_P0_OD      |  (1<<3);

            (*VR9_CGU_IF_CLK)  &= ~(7<<2);      /*--- GPHY_SEL = 0 ---*/
            (*VR9_CGU_IF_CLK)  |=  (4<<2);      /*--- GPHY_SEL = 100 25MHz from GPIO3 ---*/
            break;
        default:
            if (HWSubRevision >= 4) {
                disable_dcdc();
            }
            break;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz/%dMHz\n", "VR9", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, GetDDR_Clock()/1000000);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
extern struct _Flash_Functions_    *Flash;
extern unsigned int end;

/*------------------------------------------------------------------------------------------*\
 * die adressen der WLAN- + DECT-Config werden ein Array kopiert und dem Kernel in argv[3]
 * übergeben
\*------------------------------------------------------------------------------------------*/
#define VR9_MAX_CONFIG_ENTRIES 8
struct kernel_args kernel_args;
unsigned int config_vars[VR9_MAX_CONFIG_ENTRIES];

void setup_config_vars(void) {

    unsigned int offset=0, i=0;
    struct wlan_dect_config config;

    DBG_VR9("[setup_config_vars] URLADER_CONFIG_II_BASE 0x%x\n", URLADER_CONFIG_II_BASE);

#if defined(USE_SPI)
    set_flash_type(TYPE_SPI);
#endif

    while (i < VR9_MAX_CONFIG_ENTRIES) {
        Flash->Read(FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset, (unsigned char *)&config, sizeof(struct wlan_dect_config));

        DBG_VR9("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);

        switch (config.Version) {
            case 1:
            case 2:
                DBG_VR9("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);
                switch(config.Type) {
                    case WLAN:
                    case DECT:
                    case WLAN2:
                        if (!(config.Len > (URLADER_CONFIG_II_SIZE - offset))) {
                            config_vars[i] = URLADER_CONFIG_II_BASE + offset;
                            offset += config.Len + sizeof(struct wlan_dect_config);
                            DBG_VR9("[setup_config_vars] config_vars[%d] 0x%x offset 0x%x\n", i, config_vars[i], offset);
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
    unsigned int kernel_header[3];

    set_flash_type(TYPE_NAND);
    unsigned int read;
    if (address != -1) {
        Flash->Read(address, (unsigned char *)kernel_header, sizeof(kernel_header));
        switch (be_lfix(kernel_header[0])) {
            case TAG_WANTED:
            case TAG_PRE_IPTYPE:
            case TAG_COMPRESSED:
                break;
            default:
                return ERROR_LED_FIRMWARE_ILLEGAL_CONFIG;
        }
        size = be_lfix(kernel_header[1]);
        if (size != -1) {
            size += 2*3*sizeof(unsigned int);
            DBG_VR9("[load_kernel] from 0x%x to 0x%x\n", address, address+size);
            read = Flash->Read(address, (unsigned char *)&end, size);
            DBG_VR9("[load_kernel] read 0x%x size 0x%x\n", read, size);
            set_flash_type(TYPE_SPI);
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
 *  beim AR9 ist die Urladerconfig erweitert um WLAN und DECT
\*------------------------------------------------------------------------------------------*/
extern struct _save_urlader_config_ save_urlader_config;
struct _urlader_config_ *save_urlader_configuration(void) {

    unsigned int *tmp = (unsigned int *)&save_urlader_config.data[URLADER_CONFIG_SIZE];

#if defined(CFG_BOOT_FROM_SPI)
    save_urlader_config.start_addr = FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE;
#else
    save_urlader_config.start_addr = UNCACHED(FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE);
#endif

    save_urlader_config.size = URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    save_urlader_config.end_addr = save_urlader_config.start_addr + save_urlader_config.size;

    DBG_VR9("[%s] start 0x%x end 0x%x flash_addr 0x%x tmp 0x%x 0x%x\n", __FUNCTION__,
            save_urlader_config.start_addr,
            save_urlader_config.end_addr,
            save_urlader_config.flash_addr, 
            &tmp, *tmp);

    Flash->Read(save_urlader_config.start_addr, save_urlader_config.data, save_urlader_config.size);
    *tmp = 0xFFFFFFFF;  /*--- damit addr_tab_urlader_config nachträglich neu geschrieben werden kann ---*/

    return (struct _urlader_config_ *)save_urlader_config.data;    /*--- vor der Urladerconfig ist noch DECT+WLAN ---*/
}

