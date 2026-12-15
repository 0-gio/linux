
#include <linux/module.h>
#if defined(CONFIG_MIPS_FUSIV) || defined(CONFIG_ARCH_PUMA5)
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/delay.h>
#ifdef CONFIG_AVM_SAMMEL
#include <linux/avm_event.h>
#include <linux/avm_debug.h>
#include <linux/ar7wdt.h>
#endif/*--- #ifdef CONFIG_AVM_SAMMEL ---*/
#include <linux/ioport.h>
#include <asm/mach_avm.h>
#include <linux/kernel.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#define PIGLET_MAIN
#include "profile.h"
#include "dect_if.h"

#if defined(CONFIG_ARCH_PUMA5)
#include <mach/generic/haltypes.h>
#include <mach/generic/pal_os.h>
#include <asm/arch/generic/pal_vlynq.h>
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

#define DBG(args...)    __printk(args)

static spinlock_t hpiglet_lock;
static int piglet_bitfile_process(char *file);
static unsigned int piglet_CheckTEMode(void);
static int piglet_requestinit(void);
static void piglet_requestrelease(void);
static void piglet_request_prerelease(void);
static void Piglet_Reset(void (*)(char *));

static void bitfile_preload_free(void);
extern void (*wyatt_earp_unload_xilinx)(void (*)(char *)) __attribute__ ((weak));

#define XBIT_START      1
#define XBIT_DATA       2
#define XBIT_END        4
static unsigned int XBIT_WriteData(unsigned char *Src, unsigned int Len, unsigned int XBIT_Flag, unsigned int slow);

unsigned int te_pots_mode;      /*--- 2 Bitfiles ---*/
#if defined(CONFIG_AVM_POWER)
static void *PowerHandle;
static int  piglet_CallBackPowerManagmentControl(int state);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("Piglet(IKANOS/PUMA) support by AVM");
MODULE_LICENSE("\n(C) Copyright 2008-2011 by AVM\n");
MODULE_AUTHOR("AVM GmbH");

unsigned char piglet_bitfile[128] = "";
module_param_string(piglet_bitfile, piglet_bitfile, sizeof(piglet_bitfile), 0);
unsigned char piglet_potsbitfile[128] = "";
module_param_string(piglet_potsbitfile, piglet_potsbitfile, sizeof(piglet_potsbitfile), 0);
int piglet_bitfilemode;
module_param(piglet_bitfilemode, int, 0);
int piglet_dectmode;
module_param(piglet_dectmode, int, 0);
MODULE_PARM_DESC(piglet_dectmode, "patch dect-mode");
int dect_serial;
module_param(dect_serial, int, 0);
MODULE_PARM_DESC(dect_serial, "dect_serial");

MODULE_PARM_DESC(piglet_bitfile,     "Piglet bitfile name");
MODULE_PARM_DESC(piglet_potsbitfile, "Piglet bitfile name (POTS only)");
MODULE_PARM_DESC(piglet_bitfilemode, "Piglet bitfile mode 0: auto 1: isdn 2: pots");

#ifdef CONFIG_AVM_PUSH_BUTTON
int piglet_enable_button = 0;
module_param(piglet_enable_button, int, 0);
MODULE_PARM_DESC(piglet_enable_button, "Piglet enable push buttons ");
#endif/*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/

unsigned int Check_TDMInterface(void);
#if defined(CONFIG_AVM_PIGLET_DECT)
unsigned char dect_firstlevelfile[128] = "";
module_param_string(dect_firstlevelfile, dect_firstlevelfile, sizeof(dect_firstlevelfile), 0);
unsigned char dect_secondlevelfile[128] = "";
module_param_string(dect_secondlevelfile, dect_secondlevelfile, sizeof(dect_secondlevelfile), 0);

MODULE_PARM_DESC(dect_firstlevelfile,  "DECT firstlevel file name");
MODULE_PARM_DESC(dect_secondlevelfile, "DECT secondlevel file name");

int  (*pdect_file_process)(char *firstloaderfile, char *secondloaderfile, unsigned int dect_mode) = dect14488_file_process;
int  (*pdect_requestinit)(void)                                                                   = dect14488_requestinit;
void (*pdect_requestrelease)(void)                                                                = dect14488_requestrelease;
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/

static void (*ppanic)(const char *format, ...)                                   = panic;
#if defined(CONFIG_AVM_DEBUG)
static void *DbgHandle;
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
void piglet_cleanup(void);

struct _profile *pProfile;
/*--------------------------------------------------------------------------------*\
 * wird nur zur Detection von POTS/TE benoetigt
\*--------------------------------------------------------------------------------*/
static struct resource piglet_special_gpioressource = {
#define SET_GPIO_NOEMIFFPGAOK(a) piglet_special_gpioressource.start = piglet_special_gpioressource.end = (a)
#define GPIO_NOEMIFFPGAOK()      piglet_special_gpioressource.start
    .name  = "piglet_xbit_te_found",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_FUSIV)
#define XBIT_INIT_PROG()   VX180_GPIO_SETDIR(GPIO_NOEMIFPROG(), VX180_GPIO_AS_OUTPUT)
#define XBIT_EXIT_PROG()   VX180_GPIO_SETDIR(GPIO_NOEMIFPROG(), VX180_GPIO_AS_INPUT)
#define XBIT_INIT_DIN()    VX180_GPIO_SETDIR(GPIO_NOEMIFDATA(), VX180_GPIO_AS_OUTPUT)
#define XBIT_INIT_CLK()    VX180_GPIO_SETDIR(GPIO_NOEMIFCLK() , VX180_GPIO_AS_OUTPUT)
#define XBIT_INIT_DONE()   VX180_GPIO_SETDIR(GPIO_NOEMIFDONE(), VX180_GPIO_AS_INPUT)
#define XBIT_INIT_FPGAOK() VX180_GPIO_SETDIR(GPIO_NOEMIFFPGAOK(), VX180_GPIO_AS_INPUT)
#define XBIT_ReadDONE()    VX180_GPIO_INPUT(GPIO_NOEMIFDONE())
#define XBIT_FPGAOK()      VX180_GPIO_INPUT(GPIO_NOEMIFFPGAOK())
#define XBIT_GPIO_OUTPUT(a,b)   VX180_GPIO_OUTPUT(a,b)
#endif/*--- #if defined(CONFIG_MIPS_FUSIV) ---*/

#if defined(CONFIG_ARCH_PUMA5)
#define XBIT_INIT_PROG()   PUMA_GPIO_ENABLE(GPIO_NOEMIFPROG(),PUMA_GPIO_ON);    \
                           PUMA_GPIO_SETDIR(GPIO_NOEMIFPROG(), PUMA_GPIO_AS_OUTPUT); \
                           PUMA_GPIO_ENABLE(GPIO_CLK_OUT1,PUMA_GPIO_OFF)    
#define XBIT_EXIT_PROG()   PUMA_GPIO_SETDIR(GPIO_NOEMIFPROG(), PUMA_GPIO_AS_INPUT)
#define XBIT_INIT_DIN()    PUMA_GPIO_ENABLE(GPIO_NOEMIFDATA(), PUMA_GPIO_ON);   PUMA_GPIO_SETDIR(GPIO_NOEMIFDATA(), PUMA_GPIO_AS_OUTPUT)
#define XBIT_INIT_CLK()    PUMA_GPIO_ENABLE(GPIO_NOEMIFCLK(), PUMA_GPIO_ON);    PUMA_GPIO_SETDIR(GPIO_NOEMIFCLK() , PUMA_GPIO_AS_OUTPUT)
#define XBIT_INIT_DONE()   PUMA_GPIO_ENABLE(GPIO_NOEMIFDONE(), PUMA_GPIO_ON);   PUMA_GPIO_SETDIR(GPIO_NOEMIFDONE(), PUMA_GPIO_AS_INPUT)
#define XBIT_INIT_FPGAOK() PUMA_GPIO_ENABLE(GPIO_NOEMIFFPGAOK(), PUMA_GPIO_ON); PUMA_GPIO_SETDIR(GPIO_NOEMIFFPGAOK(), PUMA_GPIO_AS_INPUT)
#define XBIT_ReadDONE()    PUMA_GPIO_INPUT(GPIO_NOEMIFDONE())
#define XBIT_FPGAOK()      PUMA_GPIO_INPUT(GPIO_NOEMIFFPGAOK())
#define XBIT_GPIO_OUTPUT(a,b)   PUMA_GPIO_OUTPUT(a,b)
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

#if defined(CONFIG_AVM_DEBUG)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy) {
    char *p;

    /*--- DBG_ERR("piglet: '%s'\n", cmdline); ---*/
    if(0) {
#if defined(CONFIG_AVM_PIGLET_DECT)
    } else if((p = strstr(cmdline, "reload"))) {
        DBG("reload dect firmware \n");
        dectuart_sniffer_exit();
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
        Piglet_Reset(NULL); /*--- VOR dem Laden des DECT-Files Piglet reseten! ---*/
        pdect_file_process(dect_firstlevelfile, "/var/dectfw_secondlevel_488.hex", piglet_dectmode);
        dectuart_sniffer_init (115200, dect_serial);
        piglet_bitfile_process(piglet_bitfile);
        Check_TDMInterface();
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
    } else if((p = strstr(cmdline, "bitfile"))) {
        DBG("reload piglet\n");
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
        bitfile_preload_free();
        piglet_bitfile_process("/var/bitfile.bit");
        Check_TDMInterface();
#if defined(CONFIG_AVM_POWER)
        schedule_timeout(HZ);
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    }
    dummy = dummy;
}
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/

#define MAX_BITFILEPRELOAD      2
struct _bitfile_preload {
    char *file;
    unsigned char *buf;
    unsigned int len;
} bitfile_preload[MAX_BITFILEPRELOAD];

/*--------------------------------------------------------------------------------*\
 * ret:  NULL failed
\*--------------------------------------------------------------------------------*/
static struct _bitfile_preload *bitfile_preload_add(char *file) {
    unsigned int i;
    unsigned int bytesRead;
    unsigned char *buffer;
    loff_t filesize;
    struct file *fp;
    mm_segment_t  oldfs;  

    /*--- DBG(KERN_ERR "[piglet] %s(%s)\n", __func__, file); ---*/
    for(i = 0; i < MAX_BITFILEPRELOAD; i++) {
        if(bitfile_preload[i].file) {
            if(strcmp(bitfile_preload[i].file, file) == 0) {
               /*--- bereits geladen  ---*/
               return &bitfile_preload[i];
            }
            continue;
        }
        fp = filp_open(file, O_RDONLY, 00);
        if(IS_ERR(fp)) {
            DBG(KERN_ERR "[piglet] Failed: Could not open bitfile\n");
            return NULL;
        }
        oldfs = get_fs();
        set_fs(KERNEL_DS);
        filesize = fp->f_op->llseek(fp, 0LL, SEEK_END);
        if(filesize < 0LL) {
            DBG(KERN_ERR"[piglet]Could not get filesize\n");
            return NULL;
        }
        buffer = vmalloc(filesize + strlen(file) + 1);
        if(buffer == NULL) {
            DBG("KERN_ERR[piglet]Could not allocate temporary buffer space\n");
            return NULL;
        }
        bitfile_preload[i].buf  = buffer + strlen(file) + 1;
        fp->f_pos = 0; /* Von Anfang an lesen */
        bytesRead = fp->f_op->read(fp, bitfile_preload[i].buf, (unsigned int)filesize, &fp->f_pos);
        set_fs(oldfs);
        filp_close(fp, NULL);
        if(bytesRead != (unsigned int)filesize) {
            vfree(buffer);
            DBG("KERN_ERR[piglet]Could not read all bytes\n");
            return NULL;
        }
        bitfile_preload[i].len  = bytesRead;
        bitfile_preload[i].file = buffer;
        strcpy(bitfile_preload[i].file, file);
        /*--- DBG(KERN_ERR "[piglet] preload[%u] %s\n", i, file); ---*/
        return &bitfile_preload[i];
    }
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * da das Umschalten der Bitfiles aus dem Irq-Kontext erfolgen kann, muessen die
 * Bitfiles "gecached" werden
 * falls das add "vergessen" wurde (und nicht im Irq-Kontext) wir on-demand geladen
\*--------------------------------------------------------------------------------*/
static int bitfile_preload_find(char *file, unsigned char **buf) {
    unsigned int i;
    struct _bitfile_preload *ppreload;
    for(i = 0; i < MAX_BITFILEPRELOAD; i++) {
        if((bitfile_preload[i].file == NULL) ||  strcmp(bitfile_preload[i].file, file)) {
            continue;
        }
        DBG(KERN_ERR "[piglet] use preload[%u] %s\n", i, file);
        *buf = bitfile_preload[i].buf;
        return bitfile_preload[i].len;
    }
    if(!in_interrupt()) {
        DBG(KERN_ERR "[piglet] try to preload in progress-context: %s\n", file);
        /*--- fuer Nachladen per cmdline_parse ---*/
        ppreload = bitfile_preload_add(file);
        if(ppreload) {
            *buf = ppreload->buf;
            return ppreload->len;
        }
    }
    *buf = NULL;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void bitfile_preload_free(void) {
    unsigned int i;
    for(i = 0; i < MAX_BITFILEPRELOAD; i++) {
        if(bitfile_preload[i].file) {
            /*--- DBG(KERN_ERR "[piglet]preload free %s\n", bitfile_preload[i].file); ---*/
            vfree(bitfile_preload[i].file);
            bitfile_preload[i].file = NULL;
        }
    }
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned long piglet_lock(void) {
    unsigned long flags;
    spin_lock_irqsave(&hpiglet_lock, flags);
    return flags;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void piglet_unlock(unsigned long flags) {
	spin_unlock_irqrestore(&hpiglet_lock, flags);
}

#if defined(CONFIG_ARCH_PUMA5)
/*--------------------------------------------------------------------------------*\
 * wir benoetigen 80 Mhz am vlynq-clk-out fuer den FPGA 
\*--------------------------------------------------------------------------------*/
static void piglet_80MHzonvlynq_clkout(void){
    char *hwsubrev;
    unsigned int ratio = 4, inthwsubrev;
    volatile unsigned int *PLLDIVn = (volatile unsigned int *)IO_ADDRESS(0x0862011C); 

    hwsubrev = prom_getenv("HWSubRevision");
    if(hwsubrev == NULL) {
        return;
    }    
    sscanf(hwsubrev, "%u", &inthwsubrev);
    if(inthwsubrev > 1) {
        PAL_sysPscSetModuleState( PSC_VLYNQ, PSC_ENABLE );
        if(*(unsigned int *)(AVALANCHE_LOW_VLYNQ_CONTROL_BASE + 0x0) == 0) {
            printk("%s: error on read %08x\n", __func__, AVALANCHE_LOW_VLYNQ_CONTROL_BASE);
            return;
        }
        *PLLDIVn = (ratio << 0);     /*--- Divider aus und auf 80 MHz ---*/
        udelay(100);
        *PLLDIVn |= (1<< 15);        /*--- Clock enablen ---*/
        /*--- Einschalten VLYNQ clock output ---*/
        *(unsigned int *)(AVALANCHE_LOW_VLYNQ_CONTROL_BASE + 0x4) = 0x3008000;

        printk("[piglet] PLLDIV %x VLYNQ: %x %x clk = %d\n", *PLLDIVn, *(unsigned int *)(AVALANCHE_LOW_VLYNQ_CONTROL_BASE + 0), 
                                                       *(unsigned int *)(AVALANCHE_LOW_VLYNQ_CONTROL_BASE + 0x4),
                                                        avm_get_clock(avm_clock_id_vlynq)
                                                        );
        if((strstr(piglet_bitfile, "var/") == NULL) &&
           (strstr(piglet_bitfile, ".bit1") == NULL) &&
            strlen(piglet_bitfile) < sizeof(piglet_bitfile) - 1) {
                strcat(piglet_bitfile, "1");
        }
    }
}
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/

/*-------------------------------------------------------------------------------------*\
 * Modul initialisieren                                                                *
\*-------------------------------------------------------------------------------------*/
int __init piglet_init(void){
    unsigned char *pigletfile;
    unsigned long flags;

    spin_lock_init(&hpiglet_lock);
    pProfile = get_profile();
#if defined(CONFIG_AVM_WATCHDOG)
    if(ar7wdt_no_reboot) {
        ppanic = (void (*)(const char *format, ...))printk;
    }
#endif/*--- #fi defined(CONFIG_AVM_WATCHDOG) ---*/
    if(piglet_requestinit()) {
        ppanic("[piglet]bye bye - can't initialize piglet-interface!\n"); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }
#if defined(CONFIG_ARCH_PUMA5)
    piglet_80MHzonvlynq_clkout();
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#if defined(CONFIG_AVM_PIGLET_DECT)
    if(piglet_dectmode == 0) {
        piglet_dectmode = pProfile->dectmode;
    }
    if(strlen(dect_firstlevelfile)) {
        if(pdect_requestinit()) {
            ppanic("[piglet]bye bye - can't initialize dect-interface!\n"); 
            piglet_cleanup();
            return -ERESTARTSYS;
        }
        Piglet_Reset(NULL); /*--- VOR dem Laden des DECT-Files Piglet reseten (falls noch geladen)! ---*/
        if(pdect_file_process(dect_firstlevelfile, dect_secondlevelfile, piglet_dectmode)) {
            ppanic("[piglet]bye bye - can't load dect-fw!\n"); 
            piglet_cleanup();
            return -ERESTARTSYS;
       }
       dectuart_sniffer_init(115200, dect_serial);
       msleep(2000);
    }
#endif /*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
#if defined(CONFIG_AVM_DEBUG)
    DbgHandle = avm_DebugCallRegister("piglet_", cmdlineparse, NULL);
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
    if(strlen(piglet_bitfile) && strlen(piglet_potsbitfile)) {
        te_pots_mode = 0x80;

        if(bitfile_preload_add(piglet_potsbitfile) == NULL) {
            ppanic("[piglet]bye bye - can't load %s!\n", piglet_potsbitfile); 
            piglet_cleanup();
            return -ERESTARTSYS;
        }
        switch(piglet_bitfilemode) {
            case 0:
            default:
                pigletfile         = piglet_bitfile;
                piglet_bitfilemode = 0;
                break;
            case 1:
                te_pots_mode |= 0x40; /*--- manueller Mode ---*/
                pigletfile = piglet_bitfile;
                break;
            case 2:
                te_pots_mode |= 0x40; /*--- manueller Mode ---*/
                pigletfile = piglet_potsbitfile;
                break;
        }
        /*--- wir haben 2 Bitfiles: also resource belegen FPGA_OK-PIN konfigurieren und ---*/
        flags = piglet_lock();
        SET_GPIO_NOEMIFFPGAOK(pProfile->gpio_avm_piglet_noemif_fpgaok);
        if(request_resource(&gpio_resource, &piglet_special_gpioressource)) {
            ppanic("[piglet]panic: reserved FPGA_OK 0x%x not available!\n", pProfile->gpio_avm_piglet_noemif_fpgaok); 
            piglet_cleanup();
            return -ERESTARTSYS;
        }
        XBIT_INIT_FPGAOK();
        piglet_unlock(flags);
    } else if(strlen(piglet_bitfile)){
        te_pots_mode       = 0;
        pigletfile         = piglet_bitfile;
        piglet_bitfilemode = 3;
    } else {
        te_pots_mode       = 0;
        pigletfile = piglet_potsbitfile;
        piglet_bitfilemode = 2;
    }
    if((pigletfile == NULL) || (strlen(pigletfile) == 0)) {
#if defined(CONFIG_AVM_PIGLET_DECT)
        if(strlen(dect_firstlevelfile)) {
            piglet_request_prerelease();
            piglet_requestrelease();
            /*--- teste ob TDM-Framesync/Clk korrekt anliegt ---*/
            if(Check_TDMInterface()) {
                ppanic("[piglet]bye bye - can't detect TDM-FS or TDM-CLK!\n"); 
                piglet_cleanup();
                return -ERESTARTSYS;
            }
            return 0;
        }
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
        DBG(KERN_ERR"[piglet] no bitfile exist\n");
        piglet_cleanup();
        return -ERESTARTSYS;
    }
#ifdef CONFIG_AVM_PUSH_BUTTON
    if(piglet_enable_button & 0x1)  /*--- ---*/
        avm_event_push_button_ctrl("Werkseinstellungs-Taster", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
    if(piglet_enable_button & 0x2)  /*---  ---*/
        avm_event_push_button_ctrl("Taster_4", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
    if(piglet_enable_button & 0x4)  /*---  ---*/
        avm_event_push_button_ctrl("Taster_5", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
#endif /*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/
    DBG(KERN_ERR"[piglet]bitfile%s '%s'\n", piglet_bitfilemode == 1 ? "(te)" :
                                            piglet_bitfilemode == 2 ? "(pots)" : 
                                            piglet_bitfilemode == 0 ? " for autodetect" : "" , pigletfile);

#if defined(CONFIG_AVM_POWER)
    PowerHandle = PowerManagmentRegister("piglet", piglet_CallBackPowerManagmentControl);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    if(piglet_bitfile_process(pigletfile)) {
        ppanic("[piglet]panic: cant' load bitfile %s\n", pigletfile); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }
    if(!IS_ERR(&wyatt_earp_unload_xilinx) && &wyatt_earp_unload_xilinx) {
        wyatt_earp_unload_xilinx = Piglet_Reset;
        printk("[piglet] \"wyatt_earp_unload_xilinx\" loaded\n");
    } else {
        printk("[piglet] \"wyatt_earp_unload_xilinx\" not loaded\n");
    }
    if(piglet_bitfilemode) {
        if(te_pots_mode == 0) {
            bitfile_preload_free();
        }
        /*--- teste ob TDM-Framesync/Clk korrekt anliegt ---*/
        if(Check_TDMInterface()) {
            ppanic("[piglet]bye bye - can't detect TDM-FS or TDM-CLK!\n"); 
            piglet_cleanup();
            return -ERESTARTSYS;
        }
        piglet_request_prerelease();
        return 0;
    }
    /*--- wir muessen jetzt FPGA_OK testen, und evtl. auf POTS wechseln ---*/
    if(piglet_CheckTEMode()) {
        te_pots_mode |= 1;
        DBG(KERN_ERR"[piglet]-> TE-Mode\n");
        /*--- teste ob TDM-Framesync/Clk korrekt anliegt ---*/
        if(Check_TDMInterface()) {
            ppanic("[piglet]bye bye - can't detect TDM-FS or TDM-CLK!\n"); 
            piglet_cleanup();
            return -ERESTARTSYS;
        }
        piglet_request_prerelease();
        return 0;
    }
    pigletfile = piglet_potsbitfile;
    /*--- kein TE gesteckt - dann POTS-file laden ---*/
    if(piglet_bitfile_process(pigletfile)) {
        ppanic("[piglet]panic: cant' load bitfile %s\n", pigletfile); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }
    DBG(KERN_ERR"[piglet]-> POTS-Mode\n");
    /*--- teste ob TDM-Framesync/Clk korrekt anliegt ---*/
    if(Check_TDMInterface()) {
        ppanic("[piglet]bye bye - can't detect TDM-FS or TDM-CLK!\n"); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }
    piglet_request_prerelease();
    return 0;
}
module_init(piglet_init);
/*-------------------------------------------------------------------------------------*\
 * Modul beenden                                                                       *
\*-------------------------------------------------------------------------------------*/
void piglet_cleanup(void) {
#if defined(CONFIG_AVM_DEBUG)
    if(DbgHandle)avm_DebugCallUnRegister(DbgHandle);
    DbgHandle = NULL;
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
    bitfile_preload_free();
#if defined(CONFIG_AVM_PIGLET_DECT)
    dectuart_sniffer_exit();
    pdect_requestrelease();
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
    Piglet_Reset(NULL);
    piglet_requestrelease();
    return;
}
module_exit(piglet_cleanup);
/*--------------------------------------------------------------------------------*\
 * No-EMIF-Part 
\*--------------------------------------------------------------------------------*/
#define XBIT_DEBUG_C

#if defined(XBIT_DEBUG_C)
#define DBG_XBIT(args...)        printk(args)
#else
#define DBG_XBIT(args...)
#endif /*--- #if defined(XBIT_DEBUG_C) ---*/

#define GPIO_RELEASE_AFTER_LOAD 4       /*--- die ersten 4 Gpios stehen nach dem FPGA-Load wieder zur Verfuegung ---*/
static struct resource piglet_gpioressource[] = {
{
#define SET_GPIO_NOEMIFDATA(a) piglet_gpioressource[0].start = piglet_gpioressource[0].end = (a)
#define GPIO_NOEMIFDATA()      piglet_gpioressource[0].start
    .name  = "piglet_xbitdin",
    .start = -1,
    .end   = -1
},
{
#define SET_GPIO_NOEMIFDONE(a) piglet_gpioressource[1].start = piglet_gpioressource[1].end = (a)
#define GPIO_NOEMIFDONE()       piglet_gpioressource[1].start
    .name  = "piglet_xbitdone",
    .flags = IORESOURCE_IO,
    .start = -1,
    .end   = -1
},
{
#define SET_GPIO_NOEMIFCLK(a) piglet_gpioressource[2].start = piglet_gpioressource[2].end = (a)
#define GPIO_NOEMIFCLK()      piglet_gpioressource[2].start
    .name  = "piglet_xbitclk",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
},
{
#define SET_GPIO_NOEMIFPROG(a) piglet_gpioressource[3].start = piglet_gpioressource[3].end = (a)
#define GPIO_NOEMIFPROG()      piglet_gpioressource[3].start
    .name  = "piglet_xbitprog",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
},
#if defined(CONFIG_ARCH_PUMA5)
{
    /*--- 25 MHz-Hilfstakt fuer FPGA ---*/
    .name  = "piglet_clk_out1",
    .flags = IORESOURCE_IO,		 
    .start = GPIO_CLK_OUT1,
    .end   = GPIO_CLK_OUT1
}
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
};


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_PROG(unsigned int val) {
    unsigned long flags = piglet_lock();
    XBIT_GPIO_OUTPUT(GPIO_NOEMIFPROG(), val);
    piglet_unlock(flags);
    udelay(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_DIN(unsigned int val) {
    unsigned long flags = piglet_lock();
    XBIT_GPIO_OUTPUT(GPIO_NOEMIFDATA(), val);
    piglet_unlock(flags);
    udelay(1);
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_CLK(unsigned int val) {
    unsigned long flags = piglet_lock();
    XBIT_GPIO_OUTPUT(GPIO_NOEMIFCLK(), val);
    piglet_unlock(flags);
    udelay(1);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned int XBIT_Init(unsigned int Wyatt_Earp_Mode) {
    unsigned long flags = 0;
    if(Wyatt_Earp_Mode == 0)
        flags = piglet_lock();
    XBIT_INIT_PROG();
    XBIT_INIT_DIN();
    XBIT_INIT_CLK();
    XBIT_INIT_DONE();
    if(Wyatt_Earp_Mode == 0)
        piglet_unlock(flags);
#if 0
    DBG_XBIT("\nXBIT_Init() Dir: %x Flag %x\n", ((union __vx180_gpio_dir *)VX180_GPIO_DIR_BASE(0))->Bits.dir,
                                                ((union __vx180_gpio_flag *)VX180_GPIO_FLAG_BASE(0))->Bits.flag
                                                );
#endif

    XBIT_WritePort_XBIT_PROG(1);
    XBIT_WritePort_XBIT_CLK(0);   /*--- Clock Low ---*/
    XBIT_WritePort_XBIT_DIN(0);   /*--- Bit 0 ---*/
    XBIT_WritePort_XBIT_PROG(0);

    if(Wyatt_Earp_Mode == 1)
        return 0;
    /*--- initiate PROGRAMM = low min 200usec ns and check DONE = low ---*/
    udelay(500);

    /*--- drives done low ---*/
    if(XBIT_ReadDONE() == 0) {
        /*--- DBG_XBIT("\nXBIT_DONE=0 flag1 %x\n", ((union __vx180_gpio_flag *)VX180_GPIO_FLAG_BASE(0))->Bits.flag); ---*/
        XBIT_WritePort_XBIT_PROG(1);
        /*--- some times until INIT high ---*/
        udelay(200);
    } else {
        DBG_XBIT("XBIT_Init:DONE not low after PROGRAMM = low\n");
      return 1;
    }
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned int XBIT_End(void) {
    /*--- DONE checking ---*/
    if (XBIT_ReadDONE() == 0) {
        DBG_XBIT("XBIT_End:DONE didn't went high\n");
        return 1;
    }
    /*--- DBG_XBIT("XBIT_End:DONE flag1 %x\n", ((union __vx180_gpio_flag *)VX180_GPIO_FLAG_BASE(0))->Bits.flag); ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_Exit(void) {
      XBIT_WritePort_XBIT_CLK(1);
      XBIT_WritePort_XBIT_DIN(1);
}
/*-------------------------------------------------------------------------------------*\
 * laut Datenblatt CLK 5 nsec (?)
\*-------------------------------------------------------------------------------------*/
static unsigned int XBIT_WriteData(unsigned char *Src, unsigned int Len, unsigned int XBIT_Flag, unsigned int slow) {
    unsigned int i, RetVal = 0;
    unsigned long flags = 0;

    if(XBIT_Flag & XBIT_START) {
        RetVal = XBIT_Init(0);
        if(RetVal) {
            printk("<XBIT_Init failed>\n");
            XBIT_Exit();
            return RetVal;
        }
    }
    if(slow == 0) flags = piglet_lock();
    if(XBIT_Flag & XBIT_DATA){
        for(i = 0; i < Len; i++) {
            unsigned int Mask = 0x80; 
            unsigned char val = Src[i];

            if(slow) flags = piglet_lock();
            while(Mask) {
                XBIT_GPIO_OUTPUT(GPIO_NOEMIFCLK(), 0);
                XBIT_GPIO_OUTPUT(GPIO_NOEMIFDATA(), (val & Mask) ? 1 : 0);
                if(slow) udelay(1);
                Mask = Mask >> 1;
                XBIT_GPIO_OUTPUT(GPIO_NOEMIFCLK(), 1);
                if(slow) udelay(1);
            }
            if(slow) piglet_unlock(flags);
        }
    }
    if(slow == 0) piglet_unlock(flags);
    if(XBIT_Flag & XBIT_END) {
        RetVal = XBIT_End();
        XBIT_Exit();
    }
    return RetVal;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void Piglet_Reset(void (*puts)(char *)) {

    if(puts) 
        (*puts)("Reset Piglet ");
    XBIT_Init(puts ? 1 : 0);        /*--- Piglet in den RESET setzen ---*/
    XBIT_EXIT_PROG();
    if(puts) 
        (*puts)("done\n");
}
/*--------------------------------------------------------------------------------*\
 *  0 - POTS-Mode
\*--------------------------------------------------------------------------------*/
static unsigned int piglet_CheckTEMode(void) {
    unsigned int i;

    for(i = 0; i < 10; i++) {
        msleep(500);
        if(XBIT_FPGAOK()) {
             return 1;     
        }
    }
    return 0;     
}
/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom TDM-Interface
 * ret 0: ok
 * ret 1: TDM-Framsync fehlt (veroderbar)
 * ret 2: TDM-Clock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
unsigned int Check_TDMInterface(void) {
    unsigned int ret = 0;
#if defined(CONFIG_ARCH_PUMA5)
    unsigned long flags;
    register unsigned int old_fs, old_clk, sum_fs = 0, sum_clk = 0;
    register unsigned long start_cycle, cpu_takt, cnt = 0;

    flags = piglet_lock();
    PUMA_GPIO_ENABLE(GPIO_TDM_CLK, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_CLK, PUMA_GPIO_AS_INPUT); /*--- tmd-clk ---*/
    PUMA_GPIO_ENABLE(GPIO_TDM_FS, PUMA_GPIO_ON), PUMA_GPIO_SETDIR(GPIO_TDM_FS, PUMA_GPIO_AS_INPUT); /*--- tmd-fs ---*/
    old_fs  = GPIO_R_IN;
    old_clk = old_fs;

    cpu_takt = avm_get_clock(avm_clock_id_cpu) / 20;
    start_cycle = get_cycles();
    udelay(1);
    if((start_cycle == 0) && (get_cycles() == 0)){
        piglet_unlock(flags);
        printk("warning: get_cycles() not implemented\n");
        return 0;
    }
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int Val = GPIO_R_IN;
        if((Val & (1 << GPIO_TDM_FS)) != old_fs) {
            old_fs  = Val & (1 << GPIO_TDM_FS);
            sum_fs++;
        }
        if((Val & (1<< GPIO_TDM_CLK)) != old_clk) {
            old_clk  = Val & (1 << GPIO_TDM_CLK);
            sum_clk++;
        }
        if(cnt++ > 5000) {
            /*--- get_cyles() auf ARM unperformant, deshalb nur selten abfragen ---*/
            cnt = 0;
            if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
                break;
            }
        }
    }
    piglet_unlock(flags);
    printk("[piglet]TDM: FS: %u Hz CLK: %u Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2);
    if(sum_fs  / 750 == 0)    ret  = 1;
    if(sum_clk / (180000 / 4) == 0) ret |= 2; 
#endif/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
    return ret;
}
static unsigned int gRequestPiglet_ok;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int piglet_requestinit(void) {
    unsigned int i;

    SET_GPIO_NOEMIFPROG(pProfile->gpio_avm_piglet_noemif_prog);
    SET_GPIO_NOEMIFCLK(pProfile->gpio_avm_piglet_noemif_clk);
    SET_GPIO_NOEMIFDONE(pProfile->gpio_avm_piglet_noemif_done);
    SET_GPIO_NOEMIFDATA(pProfile->gpio_avm_piglet_noemif_data);

    if(gRequestPiglet_ok == 0) {
        for(i = 0; i < sizeof(piglet_gpioressource) / sizeof(struct resource); i++) {
            /*--- DBG_XBIT("[piglet_requestinit] %s gpio %u-%u\n",piglet_gpioressource[i].name, (unsigned int)piglet_gpioressource[i].start, (unsigned int)piglet_gpioressource[i].end); ---*/
            if(piglet_gpioressource[i].start == (unsigned int)-1) {
                continue;
            }
            if(request_resource(&gpio_resource, &piglet_gpioressource[i])) {
                while(i) {
                    i--;
                    if(piglet_gpioressource[i].start != (unsigned int)-1) {
                        release_resource(&piglet_gpioressource[i]);
                    }
                }
                printk(KERN_ERR"[piglet_init]ERROR: piglet-resource %d gpio %u-%u not available\n", i, (unsigned int)piglet_gpioressource[i].start, (unsigned int)piglet_gpioressource[i].end);  
                return 1;
            }
        }
        gRequestPiglet_ok = 3;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void piglet_requestrelease(void) {
    unsigned int i;
    if(gRequestPiglet_ok & 1) {
        for(i = GPIO_RELEASE_AFTER_LOAD; i < sizeof(piglet_gpioressource) / sizeof(struct resource); i++) {
            /*--- DBG_XBIT("[piglet_requestrelease] %s gpio %u-%u\n",piglet_gpioressource[i].name, (unsigned int)piglet_gpioressource[i].start, (unsigned int)piglet_gpioressource[i].end); ---*/
            if(piglet_gpioressource[i].start != (unsigned int)-1) {
                release_resource(&piglet_gpioressource[i]);
            }
        }
        gRequestPiglet_ok &= ~1;
    }
    if(te_pots_mode) {
        release_resource(&piglet_special_gpioressource);
    }
}

/*--------------------------------------------------------------------------------*\
 * ein paar GPIO's koennen nach FPGA-Load freigegeben werden
\*--------------------------------------------------------------------------------*/
static void piglet_request_prerelease(void) {
    unsigned int i;
    if(gRequestPiglet_ok & 2) {
        for(i = 0; i < GPIO_RELEASE_AFTER_LOAD; i++) {
            /*--- diese Register stehen nach FPGA-Load wieder zur Verfuegung ---*/
            if(piglet_gpioressource[i].start != (unsigned int)-1) {
                release_resource(&piglet_gpioressource[i]);
            }
        }
        gRequestPiglet_ok &= ~2;
    }
}
/*-------------------------------------------------------------------------------------*\
 * Bitfile einlesen und auswerten                                                      *
 *                                                                                     *
 * Return: 0, bei keinem Fehler; !=0 sonst                                             *
\*-------------------------------------------------------------------------------------*/
static int piglet_bitfile_process(char *file) {
    unsigned char *buffer;
    unsigned int totalBytesRead;

    totalBytesRead = bitfile_preload_find(file, &buffer);
    if(totalBytesRead == 0) {
        return -1;
    }
    if(XBIT_WriteData(buffer, totalBytesRead, XBIT_START | XBIT_DATA | XBIT_END, 0)) {
        DBG(KERN_ERR "[piglet] Failed: write data im fastmode - retry slow\n");
        if(XBIT_WriteData(buffer, totalBytesRead, XBIT_START | XBIT_DATA | XBIT_END, 1)) {
            DBG(KERN_ERR "[piglet] Failed: write data\n");
            return -1;
        }
    }
    DBG(KERN_ERR "[piglet] bitfile %u bytes done\n", totalBytesRead);
    return 0;
}
#if defined(CONFIG_AVM_POWER)
/*--------------------------------------------------------------------------------*\
 * 0x200: Abfrage "2 Bitfile-Mode" 0 -ok
 * 0x201: Abfrage ob TE aktiv (0x81 : verodert mit 0x20, falls tefile geladen, 0x40 falls Auto Mode aus) 
 * 0x202: Abfrage ob POTS-File (0 - ja)
 * 0x203: Abfrage ob TE-File (0 - ja)
 * 0x204: Auto-Mode an
 * 0x205: Auto-Mode aus
 * 0x210: POTS-File laden
 * 0x211: TE-File laden
 * 0x212: POTS-File force laden
 * 0x213: TE-File force laden
\*--------------------------------------------------------------------------------*/
static int piglet_CallBackPowerManagmentControl(int state) {
    switch(state) {
        case 0x200:
            return te_pots_mode ? 0 : 1;
        case 0x201:
            if(te_pots_mode) {
                int ret = (XBIT_FPGAOK()) ? 0x1 : 0x0;  
                if(te_pots_mode & 1) {
                    ret |= 0x20;
                }
                ret |= (te_pots_mode & ~1);
                /*--- printk("[piglet]signal: %s\n", (ret & 1) ? "te" : "-");  ---*/
                return ret;
            }
            return 0;
        case 0x202:
            printk("[piglet]actual: %s\n", (te_pots_mode & 1) ? "te" : "pots"); 
            return (te_pots_mode & 1);
        case 0x203:
            printk("[piglet]actual: %s\n", (te_pots_mode & 1) ? "te" : "pots"); 
            return (te_pots_mode & 1) ? 0 : 1;
        case 0x204:
            if(te_pots_mode) {
                /*--- AutoMode an ---*/
                printk("[piglet] autoswitch\n"); 
                te_pots_mode &= ~0x40;
            }
            return 0;
        case 0x205:
            if(te_pots_mode) {
                /*--- AutoMode aus ---*/
                printk("[piglet] manuswitch\n"); 
                te_pots_mode |= 0x40;
            }
            return 0;
        case 0x210:
        case 0x211:
        case 0x212: /*--- force  ---*/
        case 0x213: /*--- force ---*/
            if(te_pots_mode) {
                if(((te_pots_mode & 1) == (state & 1)) && ((state & 0x2) == 0)) {
                    /*--- bereits richtige File geladen ---*/
                    printk("[piglet]%s loaded\n", (te_pots_mode & 1) ? "te" : "pots"); 
                    return 0;
                }
                printk("[piglet]new %s -> %s\n", (te_pots_mode & 1) ? "te" : "pots", (state & 1) ? "te" : "pots"); 
                piglet_bitfile_process((state & 1) ? piglet_bitfile : piglet_potsbitfile);
                te_pots_mode = (te_pots_mode & ~1) | (state & 1);
                return 0;
            }
            return 1;
    }
    return 1;
}
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

#endif/*--- #if defined(CONFIG_MIPS_FUSIV) || defined(CONFIG_ARCH_PUMA5) ---*/


