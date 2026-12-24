#if defined(CONFIG_MIPS_OHIO)
#include <linux/avm_event.h>
#include <linux/env.h>
#include <asm/mach-ohio/hw_boot.h>
#elif defined(CONFIG_MIPS_UR8)
#include <linux/avm_debug.h>
#include <asm/addrspace.h>
#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_uart.h>
#include <asm/mach-ur8/hw_boot.h>

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mips-boards/prom.h>
#include <asm/mips-boards/ur8.h>
#else
#include <asm/prom.h>
#include <ur8.h>
#endif

#elif defined(CONFIG_ARCH_PUMA5)
#include <linux/avm_debug.h>
#include <mach/hw_gpio.h>
#include <mach/hw_uart.h>
#include <linux/env.h>
#include <asm/prom.h>
#elif defined(CONFIG_MIPS_FUSIV)
#include <linux/avm_debug.h>
#include <asm/addrspace.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_uart.h>
#include <asm/mips-boards/ur8.h>
#include <asm/mips-boards/prom.h>
#include <asm/mach-ikan_mips/vx180.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
#include <vx180.h>
#include <hw_gpio.h>
#include <hw_uart.h>
#include <asm/prom.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
#elif defined(CONFIG_AR9)
#include <asm/prom.h>
#include <ifx_types.h>
#include <ifx_regs.h>
#include <ifx_gpio.h>
#include <ifx_clk.h>
#include "ifxmips_asc.h"
#include <common_routines.h>
#elif defined(CONFIG_VR9)
#include <asm/prom.h>
#include <ifx_types.h>
#include <ifx_regs.h>
#include <ifx_gpio.h>
#include <ifx_clk.h>
#include <common_routines.h>
struct uart_port {
    unsigned int dummy;
};
#include <ifx_pmu.h>
#include "ifxmips_usif_uart.h"
#elif defined(CONFIG_MACH_AR934x)
#include <atheros.h>
#include <asm/prom.h>
#else
#error unknown platform
#endif


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _profile {
    char *hwid;                         /*--- supported Hw-Id (Stringlist) ---*/
    int gpio_avm_piglet_noemif_data;
    int gpio_avm_piglet_noemif_done;
    int gpio_avm_piglet_noemif_clk;
    int gpio_avm_piglet_noemif_prog;
    int gpio_avm_piglet_noemif_fpgaok;
    int dectmode;                          /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    int gpio_avm_dect_reset;
    int gpio_avm_dect_rd;
    volatile unsigned int *dectuartbase;
    unsigned int dectuartint;
};
#if defined(PIGLET_MAIN)
struct _profile profile_list[] = {
#if defined(CONFIG_MIPS_OHIO)
    {
    /*--- 7112, 7113AnnexA 5113AnnexA ---*/
    hwid:                       "155 159 162",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:    5, 
    gpio_avm_piglet_noemif_done:   16, 
    gpio_avm_piglet_noemif_clk:     4, 
    gpio_avm_piglet_noemif_prog:    2, 
    gpio_avm_piglet_noemif_fpgaok:  3, 
    dectmode:                     0x0, /*--- Bitmaske: Bit0: Switch to Mastermode (7212), Bit1: X-Frame-Error per GPIO ---*/
    gpio_avm_dect_reset:           -1,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                  NULL, 
    dectuartint:                    -1 
    },
#endif/*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#if defined(CONFIG_MIPS_UR8)
    {
    /*--- 7270 7270_16 7240 7270plus W920 Easy's W504 7270v4 ---*/
    hwid:                       "122 139 144 145 146 147 148 160 167",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   13, 
    gpio_avm_piglet_noemif_done:   41, 
    gpio_avm_piglet_noemif_clk:    12, 
    gpio_avm_piglet_noemif_prog:   39, 
    gpio_avm_piglet_noemif_fpgaok: 29, 
    dectmode:                     0x2, /*--- Bitmaske: Bit0: Switch to Mastermode (7212), Bit1: X-Frame-Error per GPIO ---*/
    gpio_avm_dect_reset:           20,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                  (unsigned int *) UR8_UART1_BASE,
    dectuartint:                   UR8INT_UART1 
    },
    {
    /*--- 7212 ---*/
    hwid:                       "154",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:    0, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       1, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    gpio_avm_dect_reset:           20,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                  (unsigned int *)UR8_UART1_BASE,
    dectuartint:                   UR8INT_UART1 
    },
    {
    /*--- NLR ---*/
    hwid:                       "138",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   11, 
    gpio_avm_piglet_noemif_done:   41, 
    gpio_avm_piglet_noemif_clk:    37, 
    gpio_avm_piglet_noemif_prog:   39, 
    gpio_avm_piglet_noemif_fpgaok: 29, 
    dectmode:                       0, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    gpio_avm_dect_reset:           -1,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                  (unsigned int *)UR8_UART1_BASE,
    dectuartint:                   UR8INT_UART1 
    },
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#if defined(CONFIG_MIPS_FUSIV)
    /*--- 722, 7390 ---*/
    {
    hwid:                        "152 156",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   12, 
    gpio_avm_piglet_noemif_done:    8, 
    gpio_avm_piglet_noemif_clk:    11, 
    gpio_avm_piglet_noemif_prog:   14, 
    gpio_avm_piglet_noemif_fpgaok:  6, 
    dectmode:                       0, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    gpio_avm_dect_reset:            6,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                   (unsigned int *)VX180_UART1_BASE,
    dectuartint:                    INT_UART1
    },
    /*--- 7340 ---*/
    {
    hwid:                        "171",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   12, 
    gpio_avm_piglet_noemif_done:    8, 
    gpio_avm_piglet_noemif_clk:    11, 
    gpio_avm_piglet_noemif_prog:   14, 
    gpio_avm_piglet_noemif_fpgaok:  0, 
    dectmode:                       0, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    gpio_avm_dect_reset:            6,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                   (unsigned int *)VX180_UART1_BASE,
    dectuartint:                    INT_UART1
    },
#endif/*--- #if defined(CONFIG_MIPS_FUSIV) ---*/
#if defined(CONFIG_ARCH_PUMA5)
    /*--- Kabel 6360 ---*/
    {
    hwid:                       "157",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   25, 
    gpio_avm_piglet_noemif_done:   14, 
    gpio_avm_piglet_noemif_clk:    24, 
    gpio_avm_piglet_noemif_prog:    9, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       0, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) ---*/
    gpio_avm_dect_reset:           30,
    gpio_avm_dect_rd:              -1,
    dectuartbase:                   (unsigned int *)PUMA_UART1_BASE,
    dectuartint:                    AVALANCHE_UART1_INT
    },
    /*--- Kabel 6312, 6322 ---*/
    {
    hwid:                        "176 182",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   -1, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                      0x101, /*--- Bitmaske: Bit0: Switch to Mastermode (7212) Byte 1: starte mit slowbootmode ---*/
    gpio_avm_dect_reset:           30,
    gpio_avm_dect_rd:              32 + 10,
    dectuartbase:                   (unsigned int *)PUMA_UART1_BASE,
    dectuartint:                    AVALANCHE_UART1_INT
    },
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#if defined(CONFIG_AR9)
    /*--- Benito ---*/
    {
    hwid:                       "172",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   -1, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       0x101, /*--- Bitmaske: Bit0: Switch to Mastermode  Byte 1: starte mit slowbootmode ---*/
    gpio_avm_dect_reset:            IFX_GPIO_PIN_ID(3, 6),
    gpio_avm_dect_rd:              -1,
    dectuartbase:                   (unsigned int *)IFX_ASC0,
    dectuartint:                    IFX_ASC0_RIR
    },
#endif /*--- #if defined(CONFIG_AR9) ---*/
#if defined(CONFIG_VR9)
    /*--- 6840 LTE ---*/
    {
    hwid:                       "177",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   -1, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       0x101, /*--- Bitmaske: Bit0: Switch to Mastermode  Byte 1: starte mit slowbootmode ---*/
    gpio_avm_dect_reset:            IFX_GPIO_PIN_ID(1, 14),/*---  GPIO 30 ---*/
    gpio_avm_dect_rd:              -1,
    dectuartbase:                   (unsigned int *)IFX_USIF_VIRT_BASE,
    dectuartint:                    IFX_USIF_RX_INT
    },
#endif /*--- #if defined(CONFIG_VR9) ---*/
#if defined(CONFIG_MACH_AR934x)
    /*--- 6810 LTE ---*/
    {
    hwid:                       "180",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   -1, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       0x105, /*--- Bitmaske: Bit0: Switch to Mastermode  Byte 1: starte mit slowbootmode ---*/
    gpio_avm_dect_reset:            11,
    gpio_avm_dect_rd:               9,
    dectuartbase:                   (unsigned int *)KSEG1ADDR(ATH_UART_BASE),
    dectuartint:                   -1
    },
    /*--- 6841 LTE ---*/
    {
    hwid:                       "184",         /*--- supported Hw-Id (Stringlist) ---*/
    gpio_avm_piglet_noemif_data:   -1, 
    gpio_avm_piglet_noemif_done:   -1, 
    gpio_avm_piglet_noemif_clk:    -1, 
    gpio_avm_piglet_noemif_prog:   -1, 
    gpio_avm_piglet_noemif_fpgaok: -1, 
    dectmode:                       0x105, /*--- Bitmaske: Bit0: Switch to Mastermode  Byte 1: starte mit slowbootmode ---*/
    gpio_avm_dect_reset:            21,
    gpio_avm_dect_rd:               9,
    dectuartbase:                   (unsigned int *)KSEG1ADDR(ATH_UART_BASE),
    dectuartint:                   -1
    },

#endif/*--- #if defined(CONFIG_MACH_AR934x) ---*/
};

#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *next_hwid(char *dest, int *destlen, char *p) {
    SKIP_SPACE(p);   
    *destlen = 0;
    while(*p && *p != ' ' && *p != '\t') {
        *dest++ = *p++;
        *destlen += 1;
    }
    *dest++ = 0;
    return *p ? p : NULL; 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _profile *get_profile(void) {
    unsigned int i, hwidlen = 0, hwbuflen;
    char hwbuf[32];
    char *next;
    char *hwid = prom_getenv("HWRevision");
    if(hwid == NULL || hwid[0] == 0) {
        /*--- erste Eintrag immer Default ---*/
        return &profile_list[0];
    }
    SKIP_SPACE(hwid);   
    next    = hwid;
    hwidlen = 0;
    while(*next && *next != '.') {
        next++, hwidlen++;
    }
    for(i = 0; i < sizeof(profile_list) / sizeof(profile_list[0]); i++) {
        struct _profile *pprofile = &profile_list[i];
        next = pprofile->hwid;
        for(;;) {
            next = next_hwid(hwbuf, &hwbuflen, next);
            /*--- printk("[piglet]hwid '%s'(%d) hwbuf '%s'(%d)\n", hwid, hwidlen, hwbuf, hwbuflen); ---*/
            if((hwbuflen == hwidlen) && memcmp(hwid, hwbuf, hwbuflen) == 0) {
                printk("[piglet]use gpio-settings for %s\n", hwbuf);
                return &profile_list[i];
            }
            if(next == NULL) {
                break;
            }
        }
    }
    /*--- erste Eintrag immer Default ---*/
    printk("[piglet]use default-gpio-settings\n");
    return &profile_list[0];
}
#endif/*--- #if defined(PIGLET_MAIN) ---*/
extern struct _profile *pProfile;

#define DECT_UART_BASE     pProfile->dectuartbase
#define DECT_UART_INT      pProfile->dectuartint
#define GPIO_DECTRESET()   pProfile->gpio_avm_dect_reset
#define GPIO_DECT_RD()     pProfile->gpio_avm_dect_rd
