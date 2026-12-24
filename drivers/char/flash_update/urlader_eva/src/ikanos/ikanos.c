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
#include "ikanos.h"

#include "srloader.h"
#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "sio.h"
#include "hw_boot.h"
#include "hw_gpio.h"
#include "seth.h"


#ifndef NDEBUG
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_IKANOS(args...)     DebugPrintf(args)
#else
#define DBG_LED(args...)        /*--- DebugPrintf(args) ---*/
#define DBG_IKANOS(args...)
#endif

struct _hw_gpio      * const GPIO0        = (struct _hw_gpio *)&(*(volatile unsigned int *)(GPIO0_BASE));
struct _hw_gpio      * const GPIO1        = (struct _hw_gpio *)&(*(volatile unsigned int *)(GPIO1_BASE));

extern struct _urlader_config_ *urlader_config;

/*------------------------------------------------------------------------------------------*\
 *     24   25   26   27   28    grün        722
 * |---o----o----o----o----o------------|
 *     23                        rot
\*------------------------------------------------------------------------------------------*/

#define MAX_LED_CONFIGS     2
struct _led_config_ led_config[MAX_LED_CONFIGS] = {
    /*--- shift, gpio, gpio_power, gpio_info, shift_pins ---*/
    { 0 , (1<<23)|(1<<24)|(1<<25)|(1<<26)|(1<<27)|(1<<28), 24, 25, 0},      /*--- normale Anlagen 722 ---*/
    { 0 , (1<<22)|(1<<23)|(1<<24)|(1<<25)|(1<<26)|(1<<27)|(1<<28), 24, 23, 0},      /*--- normale Anlagen 7390 ---*/
    /*--- { (1<<6)+(1<<5)+(1<<4)+(1<<3)+(1<<2)+(1<<1)+(1<<0), (1<<7), 7, 6 }, ---*/      /*--- Beispiel ShiftRegister Profi-VoIP ---*/
    /*--- { 0 , (1<<12)+(1<<13), 12, 13 } ---*/                                          /*--- Beispiel benachbarte Leds 7150 ---*/
};


struct _led_ led;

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

    if (index<16) {
        if (on_off)     /*--- led on ---*/
            GPIO0->Flag.outputBits.flag_clr = (1<<index);
        else            /*--- led off ---*/         
            GPIO0->Flag.outputBits.flag_set = (1<<index);      /*--- alle LED werden invers gesteuert ---*/
        DBG_LED("[led_gpio_load] 0x%x 0x%x\n", &GPIO0->Flag.Reg, GPIO0->Flag.Reg);
    } else {
        DBG_LED("[led_gpio_load] 2 index %d on_off %d\n", index % 16 , led.status[index].on_off);
        index = index % 16;
        if (on_off)     /*--- led on ---*/
            GPIO1->Flag.outputBits.flag_clr = (1<<index);
        else            /*--- led off ---*/         
            GPIO1->Flag.outputBits.flag_set = (1<<index);      /*--- alle LED werden invers gesteuert ---*/
        DBG_LED("[led_gpio_load] 0x%x 0x%x\n", &GPIO1->Flag.Reg, GPIO1->Flag.Reg);
    }
}

/*------------------------------------------------------------------------------------------*\
 * die Powerled ist (im Moment noch) nicht am Shiftregister angeschlossen
\*------------------------------------------------------------------------------------------*/
void led_set(unsigned int leds, unsigned int on_off) {

    int i = 0, index;

    /*--- nur leds schalten, die auch physikalisch vorhanden sind ---*/
    if (leds & ALL_LED)
        leds = led_config[led.config_index].gpio; 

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
int shell_gpio(int argc, char *argv[]) {

    int i;
    unsigned int gpio_nr, value;
    volatile unsigned short *base;

    if(argc < 3) {
        for(i = 0 ; i < 16 ; i++) {
            DebugPrintf("GPIO[%d] %s %s\n", i, 
                    (*((unsigned short *)0xB9040000) & (1 << i)) ? "output" : "input ",
                    (*((unsigned short *)0xB9040004) & (1 << i)) ? "high"   : "low");
        }
        for(i = 0 ; i < 16 ; i++) {
            DebugPrintf("GPIO[%d] %s %s\n", i + 16, 
                    (*((unsigned short *)0xB90B0000) & (1 << i)) ? "output" : "input ",
                    (*((unsigned short *)0xB90B0004) & (1 << i)) ? "high"   : "low");
        }
        return 0;
    }

    myatox( argv[1], &gpio_nr);
    myatox( argv[2], &value);

    if(gpio_nr < 16) {
        base = (volatile unsigned short *)0xB9040000;
    } else if(gpio_nr < 32) {
        base = (volatile unsigned short *)0xB90B0000;
        gpio_nr -= 16;
    } else {
        DebugPrintf("use: gpio [0-31] [0-1]\n");
        return 1;
    }

    *(base) |= 1 << gpio_nr;
    if(value == 0)
        *(base + 2) = 1 << gpio_nr;
    else
        *(base + 3) = 1 << gpio_nr;

    return shell_gpio(0, NULL);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_HWRevision(void) {

    char buffer[64];
    char *p, *q;
    int  Revision = 0;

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
unsigned int flash_size_error(void) {

    if (getflashsize() != urlader_config->flashsize) {
        DebugPrintf("<ERROR ungueltige Flashsize>");
        return 1;             /*--- die INFO- LED zeigt Fehler ---*/
    }
    return 0;

}

/*------------------------------------------------------------------------------------------*\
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

    /*--- GPIOs einstellen ---*/
    DBG_LED("[init_led] %d gpios 0x%x\n", led.config_index, led_config[led.config_index].gpio);
    GPIO0->FlagDir.Bits.flag |= led_config[led.config_index].gpio & 0xFFFF;
    GPIO1->FlagDir.Bits.flag |= (led_config[led.config_index].gpio >> 16) & 0xFFFF;

    led_set(ALL_LED, LED_ON);
    delay(2500000);
    led_set(ALL_LED, LED_OFF);
}

/*------------------------------------------------------------------------------------------*\
 * nur auf der Profi-Voip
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

}

/*------------------------------------------------------------------------------------------*\
 * der Switch darf erst nach dem Aufsetzen des APs aus dem Reset geholt werden
\*------------------------------------------------------------------------------------------*/
void init_phy(void) {

    /*--- GPIO0->FlagDir.Bits.flag = (1<<15); ---*/             /*--- Switch-Reset als Output ---*/
    /*--- delay(100000); ---*/
    /*--- GPIO0->Flag.outputBits.flag_clr = (1<<15); ---*/      /*--- reset ---*/
    /*--- delay(3000000); ---*/
    /*--- GPIO0->Flag.outputBits.flag_set = (1<<15); ---*/      /*--- unreset ---*/
    /*--- delay(3000000); ---*/

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void unreset_switch(void) {

    GPIO0->Flag.outputBits.flag_set = (1<<15);      /*--- unreset ---*/
    delay(3000000);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_platform(void) {

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    unsigned int XTN_MEM_BASE = *(volatile unsigned int *)(0xb9000000+0xec);
    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz", "IKANOS", 
                GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);
    DebugPrintf("\n[RESERVED:] 0x%x - 0x%x\n",(XTN_MEM_BASE & 0xFFFF0000), (((XTN_MEM_BASE & 0xFFFF) << 16)+(1<<16)) + (XTN_MEM_BASE & 0xFFFF0000));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern char    kernel_args_tmp[KERNEL_ARGS_LEN];
extern struct _Flash_Functions_    *Flash;
extern unsigned int end;

#if defined(USE_SPI)
unsigned int load_filesystem(unsigned int mtd_index) {

    unsigned int mtd_start = urlader_mtds[mtd_index].start;
    unsigned int mtd_size = urlader_mtds[mtd_index].size;
    unsigned int filesystem_end, filesystem_start;
    unsigned int len, kernel_len, filesystem_len, new_memsize;
    unsigned int magic = 0;
    unsigned int buffer[3];

    Flash->Read((mtd_start+4), (char *)&kernel_len, sizeof(unsigned int)); /*--- an mtd_start finden wir die Länge des Kernels im Flash ---*/
    kernel_len = ((kernel_len + 3)>>2)<<2;

    filesystem_end = (mtd_start + mtd_size - sizeof(unsigned int));    /*--- src auf das Ende des mtd setzen ---*/
    filesystem_start = (mtd_start + kernel_len + (2*3*sizeof(unsigned int)));   /*--- Header abziehen! ---*/
    while ((magic != SQUASHFS_MAGIC) && (filesystem_start < filesystem_end)) {  /*--- auf der Suche nach dem Squashfs ---*/
        Flash->Read(filesystem_start, (char *)buffer, 3*sizeof(unsigned int));
        magic = buffer[0];
        filesystem_start += sizeof(unsigned int);
    }
    
    if (magic != SQUASHFS_MAGIC) {
        DebugPrintf("[load_filesystem] no filesystem found\n");
        return 0;
    }
    
    DBG_IKANOS("[load_filesystem] filesystem_start 0x%x filesystem_end 0x%x\n", filesystem_start, filesystem_end);

    filesystem_len = buffer[2];
    DBG_IKANOS("[load_filesystem] found filesystem 0x%x len %d\n", filesystem_start, filesystem_len);

    /*--- auf 1MB abrunden, für die MMU ---*/
    new_memsize = (urlader_config->memsize - filesystem_len)&(~((1<<20)-1));  
    DBG_IKANOS("[load_filesystem] new_memsize 0x%x\n", new_memsize);

    len = Flash->Read(filesystem_start, (unsigned char *)DRAM_BASE_ADDRESS + new_memsize, filesystem_len);
    if (len != filesystem_len) {
        DebugPrintf("[load_filesystem] Error len %d <> %d\n", len, filesystem_len);
        return 0;
    }

    sprintf(kernel_args_tmp, "mtdram1=0x%x,0x%x", DRAM_BASE_ADDRESS + new_memsize, DRAM_BASE_ADDRESS + urlader_config->memsize);
    DBG_IKANOS("[load_filesystem] kernel_args_tmp %s\n", kernel_args_tmp);

    return new_memsize;
}
#endif /*--- #if defined(USE_SPI) ---*/

/*------------------------------------------------------------------------------------------*\
 * die adressen der WLAN- + DECT-Config werden ein Array kopiert und dem Kernel in argv[3]
 * übergeben
\*------------------------------------------------------------------------------------------*/
#define IKANOS_MAX_CONFIG_ENTRIES 4
struct kernel_args kernel_args;
unsigned int config_vars[IKANOS_MAX_CONFIG_ENTRIES];

void setup_config_vars(void) {

    unsigned int offset=0, i=0;
    struct wlan_dect_config config;

    DBG_IKANOS("[setup_config_vars] URLADER_CONFIG_II_BASE 0x%x\n", URLADER_CONFIG_II_BASE);

    while (i<IKANOS_MAX_CONFIG_ENTRIES) {
        memcpy(&config, (unsigned char *)(FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset), sizeof(struct wlan_dect_config));

        DBG_IKANOS("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);

        switch (config.Version) {
            case 1:
            case 2:
                DBG_IKANOS("[setup_config_vars] config->Version %d Type %d len %d\n", config.Version, config.Type, config.Len);
                switch(config.Type) {
                    case WLAN:
                    case DECT:
                    case WLAN2:
                        if (!(config.Len > (URLADER_CONFIG_II_SIZE - offset))) {
                            config_vars[i] = FLASH_BASE_ADDRESS + URLADER_CONFIG_II_BASE + offset;
                            offset += config.Len + sizeof(struct wlan_dect_config);
                            DBG_IKANOS("[setup_config_vars] config_vars[%d] 0x%x offset 0x%x\n", i, config_vars[i], offset);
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
    DBG_IKANOS("[prepare_kernel_start] memsize 0x%x\n", memsize);
#endif /*--- #if defined(USE_SPI) ---*/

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

    {
        unsigned int memsize;
        unsigned int flashsize;
        pp = sys_getenv("memsize");
        memsize = atoibase(pp, 16);
        /*--- DebugPrintf("env(memsize):%s (%d)\n", pp, memsize); ---*/

        pp = sys_getenv("flashsize");
        flashsize = atoibase(pp, 16);
        /*--- DebugPrintf("env(flashsize):%s (%d)\n", pp, flashsize); ---*/

        sprintf(buf + strlen(buf), "%smemsize=%d&flash_start=0x%08x&flash_size=%d&console=ttyS0,115200n8r", 
            strlen(buf) ? "&" : "",
            memsize >> 20, 
            FLASH_BASE_ADDRESS,
            flashsize >> 20);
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
#if 0
	copy_vector(0x80000080);    /*--- Interruptvektoren kopieren ---*/
	copy_vector(0x80000100);
    CLK_PDCR = 0;               /*--- alle Module für den Kernel einschalten ---*/
#endif

    sethExit();                 /*--- Netzwerk in Reset ---*/
    GPIO0->Flag.outputBits.flag_clr = (1<<15);      /*--- reset switch ---*/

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
        Flash->Read(address+4, (char *)&size, sizeof(unsigned int));
        if (size != -1) {
            size += 2*3*sizeof(unsigned int);
            DBG_IKANOS("[load_kernel] from 0x%x to 0x%x\n", address, address+size);
            read = Flash->Read(address, (char *)&end, size);
            if (size == read) {
                *start_address = imageloader((unsigned char *)&end, size, NO_TEST_IMAGE);
                if (*start_address && (*start_address != 1)) {
                    return 0;
                }
            }
        }
    }
#else
    /*--- DebugPrintf("[%s] address 0x%x size 0x%x\n", __FUNCTION__, address, size); ---*/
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
 *  beim IKANOS ist die Urladerconfig erweitert um WLAN und DECT
 *  ACHTUNG: start_addr muss UNCACHED sein!!! die Adresse wird beim Flashen verglichen mit
 *  der aktuell zu flashenden Adresse und diese ist UNCACHED
\*------------------------------------------------------------------------------------------*/
extern struct _save_urlader_config_ save_urlader_config;
struct _urlader_config_ *save_urlader_configuration(void) {

    /*--------------------------------------------------------------------------------------*\
     * beim 32 MB Flash liegt der Urlader auf 0x1F00 0000 der Flash aber beginnt bei 0x1E00 0000
    \*--------------------------------------------------------------------------------------*/
    unsigned int *tmp = (unsigned int *)&save_urlader_config.data[URLADER_CONFIG_SIZE];

    save_urlader_config.start_addr = UNCACHED(FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE);

    save_urlader_config.size = URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    save_urlader_config.end_addr = save_urlader_config.start_addr + save_urlader_config.size;
    save_urlader_config.flash_addr = save_urlader_config.start_addr;

    memcpy(save_urlader_config.data, (unsigned char *)save_urlader_config.start_addr, save_urlader_config.size);
    *tmp = 0xFFFFFFFF;  /*--- damit addr_tab_urlader_config nachträglich neu geschrieben werden kann ---*/

    return (struct _urlader_config_ *)save_urlader_config.data;    /*--- vor der Urladerconfig ist noch DECT+WLAN ---*/
}

