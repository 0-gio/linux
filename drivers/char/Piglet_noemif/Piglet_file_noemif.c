
#include <linux/module.h>
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO)
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <asm/addrspace.h>
#include <asm/uaccess.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/errno.h>
#include <linux/file.h>
#include <linux/delay.h>
#include <linux/avm_event.h>
#include <linux/ioport.h>
#include <asm/mach_avm.h>
#include <linux/ar7wdt.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#define PIGLET_MAIN
#include "profile.h" 
#if defined(CONFIG_AVM_PIGLET_DECT)
#include "dect_if.h" 
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
#define DBG(args...)    printk(args)
static spinlock_t hpiglet_lock;
static int piglet_bitfile_process(char *file);
#if defined(CONFIG_MIPS_OHIO)
static void piglet_switch100MhzonGpio6(unsigned no_vlynq_clk_set);
#endif    
#if defined(CONFIG_AVM_POWER)
static void *PowerHandle;
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
static unsigned int piglet_CheckTEMode(void);
static int piglet_requestinit(void);
static void piglet_requestrelease(void);
static void piglet_request_prerelease(void);
static void bitfile_preload_free(void);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("Piglet(NO-EMIF) support by AVM");
MODULE_LICENSE("\n(C) Copyright 2007-2011 by AVM\n");
MODULE_AUTHOR("AVM GmbH");

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,19)
unsigned char piglet_bitfile[128] = "";
module_param_string(piglet_bitfile, piglet_bitfile, sizeof(piglet_bitfile), 0);
unsigned char piglet_potsbitfile[128] = "";
module_param_string(piglet_potsbitfile, piglet_potsbitfile, sizeof(piglet_potsbitfile), 0);
int piglet_bitfilemode;
module_param(piglet_bitfilemode, int, 0);
#if defined(CONFIG_MIPS_UR8)
static void Piglet_Reset(void);
int piglet_use_pll3_clk;
module_param(piglet_use_pll3_clk, int, 0);
int piglet_dectmode;
module_param(piglet_dectmode, int, 0);
int dect_serial;
module_param(dect_serial, int, 0);
MODULE_PARM_DESC(dect_serial, "dect_serial");
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#else
int piglet_novlynq_clkset = 0;
MODULE_PARM(piglet_novlynq_clkset, "i");
unsigned char *piglet_bitfile = NULL;
MODULE_PARM(piglet_bitfile, "s");
unsigned char *piglet_potsbitfile = NULL;
MODULE_PARM(piglet_potsbitfile, "s");
unsigned int piglet_bitfilemode = 0;
MODULE_PARM(piglet_bitfilemode, "i");
#endif
MODULE_PARM_DESC(piglet_bitfile,     "Piglet bitfile name");
MODULE_PARM_DESC(piglet_potsbitfile, "Piglet bitfile name (POTS only)");
MODULE_PARM_DESC(piglet_bitfilemode, "Piglet bitfile mode 0: auto 1: isdn 2: pots");
#if defined(CONFIG_MIPS_OHIO)
MODULE_PARM_DESC(piglet_novlynq_clkset, "Piglet don't set vylnq-clk");
#endif/*--- #if defined(CONFIG_MIPS_OHIO) ---*/
#if defined(CONFIG_MIPS_UR8)
MODULE_PARM_DESC(piglet_use_pll3_clk, "use pll3-clk for piglet");
MODULE_PARM_DESC(piglet_dectmode, "patch dect-mode");
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/


#if defined(CONFIG_MIPS_UR8)
static volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
#elif defined(CONFIG_MIPS_OHIO)
static volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)OHIO_GPIO_BASE;
#else
#error not supported platform
#endif

unsigned long piglet_lock(void);
void piglet_unlock(unsigned long flags);
void (*ppanic)(const char *format, ...)                                   = panic;

static int piglet_CallBackPowerManagmentControl(int state);
void piglet_dbg_clk(void);
unsigned int Check_TDMInterface(void);
#if defined(CONFIG_AVM_PIGLET_DECT)
unsigned char dect_firstlevelfile[128] = "";
module_param_string(dect_firstlevelfile, dect_firstlevelfile, sizeof(dect_firstlevelfile), 0);
unsigned char dect_secondlevelfile[128] = "";
module_param_string(dect_secondlevelfile, dect_secondlevelfile, sizeof(dect_secondlevelfile), 0);

MODULE_PARM_DESC(dect_firstlevelfile,  "DECT firstlevel file name");
MODULE_PARM_DESC(dect_secondlevelfile, "DECT secondlevel file name");

int  (*pdect_file_process)(char *firstloaderfile, char *secondloaderfile, unsigned int dectmode) = dect_file_process;
int  (*pdect_requestinit)(void)                                                                  = dect_requestinit;
void (*pdect_requestrelease)(void)                                                               = dect_requestrelease;
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/

/*--------------------------------------------------------------------------------*\
 * wird nur zur Detection von POTS/TE benoetigt
\*--------------------------------------------------------------------------------*/
static struct resource piglet_special_gpioressource = {
#define SET_GPIO_NOEMIFFPGAOK(a) piglet_special_gpioressource.start = piglet_special_gpioressource.end = (a)
#define GPIO_NOEMIFFPGAOK()      piglet_special_gpioressource.start
    .name  = "piglet_xbitfpgaok",
    .flags = IORESOURCE_IO,		 
    .start = -1,
    .end   = -1
};
#define XBIT_FPGAOK_1()      (hw_gpio->InputData.Register & (1 << GPIO_NOEMIFFPGAOK()))
#define XBIT_INIT_FPGAOK_1() hw_gpio->Direction.Register |= (1 << GPIO_NOEMIFFPGAOK()), hw_gpio->Enable.Register |= (1 << GPIO_NOEMIFFPGAOK())  /*--- INPUT-PIN ---*/
#define XBIT_FPGAOK_2()      (hw_gpio->InputData2.Register & (1 << (GPIO_NOEMIFFPGAOK() % 32)))
#define XBIT_INIT_FPGAOK_2() hw_gpio->Direction2.Register |= (1 << (GPIO_NOEMIFFPGAOK() % 32)), hw_gpio->Enable2.Register |= (1 << (GPIO_NOEMIFFPGAOK() % 32))  /*--- INPUT-PIN ---*/

#if defined(CONFIG_MIPS_UR8)
#define XBIT_INIT_FPGAOK()   if(GPIO_NOEMIFFPGAOK() < 32) XBIT_INIT_FPGAOK_1(); else XBIT_INIT_FPGAOK_2()
#define XBIT_FPGAOK()        (GPIO_NOEMIFFPGAOK() < 32 ? XBIT_FPGAOK_1() : XBIT_FPGAOK_2())
#else/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#define XBIT_INIT_FPGAOK()    XBIT_INIT_FPGAOK_1()
#define XBIT_FPGAOK()         XBIT_FPGAOK_1()
#endif/*--- #elif ---*//*--- #if defined(CONFIG_MIPS_OHIO) ---*/


#if defined(CONFIG_MIPS_UR8)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused))) {
    char *file;
    char *p;

    /*--- DBG_ERR("piglet: '%s'\n", cmdline); ---*/
    if(0) {
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT)
    } else if((p = strstr(cmdline, "reload"))) {
        DBG("reload dect firmware %s\n", dect_secondlevelfile);
        dectuart_sniffer_exit();
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
        while(PowerManagmentActivatePowerMode("speedstep_status") == 0) {
            schedule_timeout(HZ);
        }
        schedule_timeout(HZ);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
        Piglet_Reset(); /*--- VOR dem Laden des DECT-Files Piglet reseten! ---*/
        if(strstr(dect_secondlevelfile, "_488")) {
            file = "/var/dectfw_secondlevel_488.hex";
        } else if(strstr(dect_secondlevelfile, "_441")) {
            file = "/var/dectfw_secondlevel_441.hex";
        } else {
            file = "/var/dectfw_secondlevel.hex";
        }
        pdect_file_process(dect_firstlevelfile, file, piglet_dectmode);
        dectuart_sniffer_init(115200, dect_serial);
        if(piglet_bitfile && strlen(piglet_bitfile)) {
            piglet_bitfile_process(piglet_bitfile);
        }
        schedule_timeout(HZ);
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#endif/*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT) ---*/
    } else if((p = strstr(cmdline, "bitfile"))) {
        DBG("reload piglet\n");
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
        while(PowerManagmentActivatePowerMode("speedstep_status") == 0) {
            schedule_timeout(HZ);
        }
        schedule_timeout(HZ);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
        bitfile_preload_free();
        piglet_bitfile_process("/var/bitfile.bit");
#if defined(CONFIG_AVM_POWER)
        schedule_timeout(HZ);
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void ISDN_40V_EN(unsigned int on) {
    long flag = piglet_lock();
    /*--- printk("[piglet]ISDN_40V_EN %d\n", on); ---*/
    hw_gpio->Direction2.Bits.mii2td0 = GPIO_OUTPUT_PIN, hw_gpio->Enable2.Bits.mii2td0 = GPIO_PIN, hw_gpio->OutputData2.Bits.mii2td0  = on ? 1 : 0;
    piglet_unlock(flag); \
}
static void *DbgHandle;
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/

void piglet_cleanup(void);

struct _profile *pProfile;
unsigned int te_pots_mode;      /*--- 2 Bitfiles ---*/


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
        /*--- DBG(KERN_ERR "[piglet] preload %s\n", file); ---*/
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
        if((bitfile_preload[i].file == NULL) || strcmp(bitfile_preload[i].file, file)) {
            continue;
        }
        /*--- DBG(KERN_ERR "[piglet] use preload %s\n", file); ---*/
        *buf = bitfile_preload[i].buf;
        return bitfile_preload[i].len;
    }
    if(!in_interrupt()) {
        /*--- DBG(KERN_ERR "[piglet] try to preload in progress-context: %s\n", file); ---*/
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
#ifdef CONFIG_AVM_PUSH_BUTTON
int piglet_enable_button = 0;
module_param(piglet_enable_button, int, 0);
MODULE_PARM_DESC(piglet_enable_button, "Piglet enable push buttons ");
#endif/*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/
/*--------------------------------------------------------------------------------*\
 * ret: 0 ok
 *      -1 Fehler (nicht korrigierbar)
 *      -2 Fehler retry moeglich 
\*--------------------------------------------------------------------------------*/
int lpiglet_init(char **error_str){
    unsigned char *pigletfile;
    long flags;
    *error_str = "";
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT)
    if(piglet_dectmode == 0) {
        piglet_dectmode = pProfile->dectmode;
    }
    if(strlen(dect_firstlevelfile)) {
        if(pdect_requestinit()) {
            *error_str = "Resource error!"; 
            return -1;
        }
        Piglet_Reset(); /*--- VOR dem Laden des DECT-Files Piglet reseten (falls noch geladen)! ---*/
        if(pdect_file_process(dect_firstlevelfile, dect_secondlevelfile, piglet_dectmode)) {
            *error_str = "Can't load dect-fw!"; 
            return -1;
       }
#if defined(CONFIG_AVM_POWERMETER) && defined(DECTSYNC_PATCH)
        /*--- Dectsync-Mode freischalten: ---*/
        PowerManagmentRessourceInfo(powerdevice_dectsync, -1);
#endif/*--- #if defined(CONFIG_AVM_POWERMETER) && defined(DECTSYNC_PATCH) ---*/
       dectuart_sniffer_init(115200, dect_serial);
       msleep(2000);
    }
#endif /*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT) ---*/
    if((piglet_bitfile && strlen(piglet_bitfile)) && (piglet_potsbitfile && strlen(piglet_potsbitfile))) {
        te_pots_mode = 0x80;

        if(bitfile_preload_add(piglet_potsbitfile) == NULL) {
            *error_str = "No bitfile exist";
            return -1;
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
            piglet_unlock(flags);
            *error_str = "Reserved FPGA_OK not available!"; 
            return -1;
        }
        XBIT_INIT_FPGAOK();
        piglet_unlock(flags);
    } else if(piglet_bitfile && strlen(piglet_bitfile)){
        te_pots_mode       = 0;
        pigletfile         = piglet_bitfile;
        piglet_bitfilemode = 3;
    } else {
        te_pots_mode       = 0;
        pigletfile = piglet_potsbitfile;
        piglet_bitfilemode = 2;
    }
    if((pigletfile == NULL) || (strlen(pigletfile) == 0)) {
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT)
        /*--- 7212: falls DECT geladen, ist das ok ---*/
        if(strlen(dect_firstlevelfile)) {
            piglet_request_prerelease();
            piglet_requestrelease();
            if(Check_TDMInterface()) {
                *error_str = "Can't detect TDM-FS or TDM-CLK!"; 
                return -2;
            }
            ISDN_40V_EN(1);
            return 0;
        }
#endif/*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_AVM_PIGLET_DECT) ---*/
        *error_str = "No bitfile exist";
        return -1;
    }
    DBG(KERN_ERR"[piglet]bitfile%s '%s'\n", piglet_bitfilemode == 1 ? "(te)" :
                                            piglet_bitfilemode == 2 ? "(pots)" : 
                                            piglet_bitfilemode == 0 ? " for autodetect" : "" , pigletfile);

#if defined(CONFIG_MIPS_OHIO)
    /*--- vor dem Laden des Bitfiles muss an GPIO 6 48 MHz anliegen ---*/
    piglet_switch100MhzonGpio6(piglet_novlynq_clkset);
#endif
#if defined(CONFIG_AVM_POWER)
    PowerHandle = PowerManagmentRegister("piglet", piglet_CallBackPowerManagmentControl);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

#if defined(CONFIG_MIPS_UR8)
    ISDN_40V_EN(1);
    if(piglet_use_pll3_clk) {
        piglet_dbg_clk();  /*--- 96 Mhz for FPGA ---*/
    }
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    if(piglet_bitfile_process(pigletfile)) {
        piglet_request_prerelease();
        piglet_requestrelease();
        *error_str = "Can't load bitfile/no TDM-Clocks";
        return -2;
    }
    if(piglet_bitfilemode) {
        if(te_pots_mode == 0) {
            bitfile_preload_free();
        }
        piglet_request_prerelease();
        return 0;
    }
    /*--- wir muessen jetzt FPGA_OK testen, und evtl. auf POTS wechseln ---*/
    if(piglet_CheckTEMode()) {
        DBG(KERN_ERR"[piglet]-> TE-Mode\n");
        te_pots_mode |= 1;
        piglet_request_prerelease();
        return 0;
    }
    pigletfile = piglet_potsbitfile;
    /*--- kein TE gesteckt - dann POTS-file laden ---*/
    if(piglet_bitfile_process(pigletfile)) {
        piglet_request_prerelease();
        piglet_requestrelease();
        *error_str = "Can't load bitfile/no TDM-Clocks";
        return -2;
    }
    DBG(KERN_ERR"[piglet]-> POTS-Mode\n");
    piglet_request_prerelease();
    return 0;
}
#define MAX_PIGLET_RETRY   10
/*-------------------------------------------------------------------------------------*\
 * Modul initialisieren                                                                *
\*-------------------------------------------------------------------------------------*/
int __init piglet_init(void){
    char *error_str;
    int ret, retry = MAX_PIGLET_RETRY;

    spin_lock_init(&hpiglet_lock);
    pProfile = get_profile();
    if(ar7wdt_no_reboot) {
        ppanic = (void (*)(const char *format, ...))printk;
    }
    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
#ifdef CONFIG_AVM_PUSH_BUTTON
    if(piglet_enable_button & 0x1)  /*--- ---*/
        avm_event_push_button_ctrl("Werkseinstellungs-Taster", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
    if(piglet_enable_button & 0x2)  /*---  ---*/
        avm_event_push_button_ctrl("Taster_4", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
    if(piglet_enable_button & 0x4)  /*---  ---*/
        avm_event_push_button_ctrl("Taster_5", 2, 0 /* not used */, 0 /* not used */, 0 /* not used */);
#endif /*--- #ifdef CONFIG_AVM_PUSH_BUTTON ---*/

#if defined(CONFIG_AVM_PIGLET_DECT)
    if(strstr(dect_secondlevelfile, "_4")) {
        /*--- 14488 oder 14441 ---*/
        pdect_file_process   = dect14488_file_process;
        pdect_requestinit    = dect14488_requestinit;
        pdect_requestrelease = dect14488_requestrelease;
    }
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
    if(piglet_requestinit()) {
        ppanic("[piglet]bye bye - can't initialize piglet-interface!\n"); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }

    do {
        ret = lpiglet_init(&error_str);
        if(ret == -1) {
            retry = 0;
        } else if(ret == -2) {
            msleep((MAX_PIGLET_RETRY - retry) * 1000);
        }
        if(ret && retry) printk(KERN_ERR "[piglet]error: %s -> retry\n", error_str);
    } while(ret && retry--);

    if(ret) {
        ppanic("\n[piglet]panic: %s\n", error_str); 
        piglet_cleanup();
        return -ERESTARTSYS;
    }
#if defined(CONFIG_MIPS_UR8)
    DbgHandle = avm_DebugCallRegister("piglet_", cmdlineparse, NULL);
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    return 0;
}
module_init(piglet_init);
/*-------------------------------------------------------------------------------------*\
 * Modul beenden                                                                       *
\*-------------------------------------------------------------------------------------*/
void piglet_cleanup(void) {
#if defined(CONFIG_MIPS_UR8)
    if(DbgHandle) {
        avm_DebugCallUnRegister(DbgHandle);
        DbgHandle = NULL;
    }
    bitfile_preload_free();
#if defined(CONFIG_AVM_PIGLET_DECT)
    dectuart_sniffer_exit();
    pdect_requestrelease();
#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#if defined(CONFIG_AVM_POWER)
    if(PowerHandle) {
        PowerManagmentRelease(PowerHandle);
        PowerHandle = NULL;
    }
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#if defined(CONFIG_MIPS_UR8)
    Piglet_Reset();
#endif
    piglet_request_prerelease();
    piglet_requestrelease();
    return;
}
module_exit(piglet_cleanup);
#if defined(CONFIG_MIPS_OHIO)
/*--------------------------------------------------------------------------------*\
    vor dem Laden des Bitfiles muss an GPIO 6 100 MHz anliegen
\*--------------------------------------------------------------------------------*/
static void piglet_switch100MhzonGpio6(unsigned no_vlynq_clk_set){
    struct _hw_boot *hw_boot = (struct _hw_boot *)OHIO_DEVICE_CONFIG_BASE; 
    /*--- printk(KERN_ERR "piglet_switch100MhzonGpio6: USB Clock to GPIO6\n"); ---*/

    avm_set_clock(avm_clock_id_usb, 100000000);
    /*--- avm_set_clock(avm_clock_id_usb, 200000000); ---*/
    avm_gpio_ctrl(6, FUNCTION_PIN, GPIO_OUTPUT_PIN);
    hw_boot->hw_boot_test_mux_3.Bits.pll_pin_out_id          = 2;  /* 0: System, 1: MIPS, 2: USB, 3: adsl */
    hw_boot->hw_boot_test_mux_3.Bits.pll_pin_out_div_enable  = 0;
    hw_boot->hw_boot_test_mux_3.Bits.pll_pin_output_enable   = 1;
    if(no_vlynq_clk_set == 0) {
        avm_set_clock(avm_clock_id_vlynq, 70656000);
        printk(KERN_ERR "change : vlynq clock %d\n", avm_get_clock(avm_clock_id_vlynq));
    }
}
#endif    
/*--------------------------------------------------------------------------------*\
 * No-EMIF-Part 
\*--------------------------------------------------------------------------------*/
#define XBIT_START      1
#define XBIT_DATA       2
#define XBIT_END        4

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


unsigned int XBIT_WriteData(unsigned char *Src, unsigned int Len, unsigned int XBIT_Flag, unsigned int slow);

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
        }
        return -1;
    }
    DBG(KERN_ERR "[piglet] bitfile %u bytes done\n", totalBytesRead);
#if defined(CONFIG_MIPS_UR8)
    /*--- teste ob TDM-Framesync/Clk korrekt anliegt ---*/
     if(Check_TDMInterface()) {
         return -2;
     }
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    return 0;
}
#if defined(CONFIG_MIPS_UR8)
/*--------------------------------------------------------------------------------*\
 * 96 MHz am debugclkout (POTS und TE)
\*--------------------------------------------------------------------------------*/
void piglet_dbg_clk(void) {
    unsigned int flags;
    struct _hw_boot *BOOT  = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    struct _hw_clock *const CLOCK = (struct _hw_clock *)&(*(volatile unsigned int *)(UR8_CLOCK_BASE));

    flags = piglet_lock();
    XBIT_WriteData(NULL, 0, XBIT_START, 0); /*--- evtl. vorher geladenes Bitfile reseten ---*/
    BOOT->debugclkout = 0;
#if 0
    if(mode) {
        avm_set_clock(avm_clock_id_tdm, 192000); /*--- PLL3 auf 24 Mhz (bypass- workaround) ---*/
        CLOCK->CLOCK_CFG.Bits.clk_debug_outdiv = 0; /*--- 24 MHz divided by 1 = 24 MHz for FPGA ---*/
    } else {
        avm_set_clock(avm_clock_id_tdm, 1228800); /*--- PLL3 auf 153,6 Mhz ---*/
        /*--- avm_set_clock(avm_clock_id_tdm, 3072000);  ---*//*--- PLL3 auf 384 Mhz ---*/
        CLOCK->CLOCK_CFG.Bits.clk_debug_outdiv = 1; /*--- 153,6 MHz divided by 4 = 38,4 MHz for FPGA ---*/
    }
#endif
    avm_set_clock(avm_clock_id_tdm, 3072000); /*--- PLL3 auf 384 Mhz ---*/
    CLOCK->CLOCK_CFG.Bits.clk_debug_outdiv = 1; /*--- 384 MHz divided by 4 = 96 MHz for FPGA ---*/

    CLOCK->CLOCK_CFG.Bits.clk_debug_outsel = 7; /*---  PLL3 ---*/
    BOOT->debugclkout = 1;
    piglet_unlock(flags);
    DBG(KERN_ERR"\n[piglet] clock from pll3(%d)\n", avm_get_clock(avm_clock_id_tdm) * 125);
}
/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom TDM-Interface
 * ret 0: ok
 * ret 1: TDM-Framsync fehlt (veroderbar)
 * ret 2: TDM-Clock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old)) 
unsigned int Check_TDMInterface(void) {
    volatile struct _hw_gpio *G    = (struct _hw_gpio *)UR8_GPIO_BASE;
    volatile struct _hw_boot *BOOT = (struct _hw_boot *)UR8_DEVICE_CONFIG_BASE;
    unsigned int flags, ret = 0;
    register unsigned int old_fs, old_clk, sum_fs = 0, sum_clk = 0, start_cycle, cpu_takt;

    flags = piglet_lock();
    BOOT->tdmselreg      = 1;  /*--- unbdingt auf TDM stellen, sonst wird CLK-Pin trotz GPIO-IN-Mode plattgmacht ---*/   
    G->Direction.Bits.tdmclk = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmclk    = GPIO_PIN;
    G->Direction.Bits.tdmfs  = GPIO_INPUT_PIN;
    G->Enable.Bits.tdmfs     = GPIO_PIN;
    old_fs  = G->InputData.Register & GPIO_MASK_TDMFS;
    old_clk = G->InputData.Register & GPIO_MASK_TDMCLK;

    cpu_takt = avm_get_clock(avm_clock_id_cpu) / 20;
    start_cycle = get_cycles();
    for(;;) {
        register unsigned int Val = G->InputData.Register;
        if((Val & GPIO_MASK_TDMFS) != old_fs) {
            old_fs  = Val & GPIO_MASK_TDMFS;
            sum_fs++;
        }
        if((Val & GPIO_MASK_TDMCLK) != old_clk) {
            old_clk  = (Val & GPIO_MASK_TDMCLK);
            sum_clk++;
        }
        if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
            break;
        }
    }
    piglet_unlock(flags);
    printk("[piglet]TDM: FS: %d Hz CLK:%d Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2 );
    if(sum_fs  / 1400 == 0)   ret  = 1;
    if(sum_clk / 180000 == 0) ret |= 2; 
    return ret;
}
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define GPIO_RELEASE_AFTER_LOAD 4       /*--- die ersten 4 Gpios stehen nach dem FPGA-Load wieder zur Verfuegung ---*/
static struct resource piglet_gpioressource[] = {
{
#define SET_GPIO_NOEMIFDATA(a) piglet_gpioressource[0].start = piglet_gpioressource[0].end = (a)
#define GPIO_NOEMIFDATA()      piglet_gpioressource[0].start
    .name  = "piglet_xbitdin",
    .flags = IORESOURCE_IO,		 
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
#if defined(CONFIG_MIPS_UR8)
{
    .name  = "ISDN_40V_enable",
    .flags = IORESOURCE_IO,		 
    .start = _GPIO_BIT_MII2TD0,
    .end   = _GPIO_BIT_MII2TD0
},
#else
{
    .name  = "piglet_clkroute",
    .flags = IORESOURCE_IO,
    .start = 6,
    .end   = 6
}
#endif
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#define XBIT_PROG_1(a)       if(a) \
                                (hw_gpio->OutputData.Register |= (1 << GPIO_NOEMIFPROG())); \
                           else \
                                (hw_gpio->OutputData.Register &= ~(1 << GPIO_NOEMIFPROG()))
#define XBIT_INIT_PROG_1()   hw_gpio->Direction.Register &= ~(1 << GPIO_NOEMIFPROG()), hw_gpio->Enable.Register |= (1 << GPIO_NOEMIFPROG())  /*--- OUTPUT-PIN ---*/
#define XBIT_EXIT_PROG_1()   hw_gpio->Direction.Register |= (1 << GPIO_NOEMIFPROG()) /*--- INPUT-PIN ---*/
#define XBIT_PROG_2(a)       if(a) \
                                (hw_gpio->OutputData2.Register |= (1 << (GPIO_NOEMIFPROG() % 32))); \
                           else \
                                (hw_gpio->OutputData2.Register &= ~(1 << (GPIO_NOEMIFPROG() % 32)))
#define XBIT_INIT_PROG_2()   hw_gpio->Direction2.Register &= ~(1 << (GPIO_NOEMIFPROG() % 32)), hw_gpio->Enable2.Register |= (1 << (GPIO_NOEMIFPROG() % 32))  /*--- OUTPUT-PIN ---*/
#define XBIT_EXIT_PROG_2()   hw_gpio->Direction2.Register |= (1 << (GPIO_NOEMIFPROG() % 32)) /*--- INPUT-PIN ---*/


#define XBIT_DONE_1()          (hw_gpio->InputData.Register & (1 << GPIO_NOEMIFDONE()))
#define XBIT_INIT_DONE_1()   hw_gpio->Direction.Register  |= (1 << GPIO_NOEMIFDONE()), hw_gpio->Enable.Register |= (1 << GPIO_NOEMIFDONE())  /*--- INPUT-PIN ---*/
#define XBIT_DONE_2()          (hw_gpio->InputData2.Register & (1 << (GPIO_NOEMIFDONE() % 32)))
#define XBIT_INIT_DONE_2()   hw_gpio->Direction2.Register |= (1 << (GPIO_NOEMIFDONE() % 32)), hw_gpio->Enable2.Register |= (1 << (GPIO_NOEMIFDONE() % 32))  /*--- INPUT-PIN ---*/


#define XBIT_DIN_MASK        (XBIT_DIN)
#define XBIT_DIN             (1 << (GPIO_NOEMIFDATA() % 32))
#define XBIT_INIT_DIN_1()    hw_gpio->Direction.Register &= ~(1 << GPIO_NOEMIFDATA()), hw_gpio->Enable.Register |= (1 << GPIO_NOEMIFDATA())  /*--- OUTPUT-PIN ---*/
#define XBIT_INIT_DIN_2()    hw_gpio->Direction2.Register &= ~(1 << (GPIO_NOEMIFDATA() % 32)), hw_gpio->Enable2.Register |= (1 << (GPIO_NOEMIFDATA() % 32))  /*--- OUTPUT-PIN ---*/


#define XBIT_CLK_MASK       (XBIT_CLK)
#define XBIT_CLK            (1 << (GPIO_NOEMIFCLK() % 32))
#define XBIT_INIT_CLK_1()   hw_gpio->Direction.Register &= ~(1 << GPIO_NOEMIFCLK()), hw_gpio->Enable.Register |= (1 << GPIO_NOEMIFCLK())  /*--- OUTPUT-PIN ---*/
#define XBIT_INIT_CLK_2()   hw_gpio->Direction2.Register &= ~(1 << (GPIO_NOEMIFCLK() % 32)), hw_gpio->Enable2.Register |= (1 << (GPIO_NOEMIFCLK() % 32))  /*--- OUTPUT-PIN ---*/


#if defined(CONFIG_MIPS_UR8)
#define XBIT_INIT_DIN()     if(GPIO_NOEMIFDATA() < 32) XBIT_INIT_DIN_1(); else XBIT_INIT_DIN_2()
#define XBIT_DIN_REG()      (unsigned int *) (GPIO_NOEMIFDATA() < 32 ? &hw_gpio->OutputData.Register : &hw_gpio->OutputData2.Register)
#define XBIT_CLK_REG()      (unsigned int *) (GPIO_NOEMIFCLK() < 32 ? &hw_gpio->OutputData.Register : &hw_gpio->OutputData2.Register)
#define XBIT_INIT_CLK()     if(GPIO_NOEMIFCLK() < 32)  XBIT_INIT_CLK_1(); else XBIT_INIT_CLK_2()
#define XBIT_PROG(a)        if(GPIO_NOEMIFPROG() < 32) XBIT_PROG_1(a);      else XBIT_PROG_2(a)
#define XBIT_INIT_PROG(a)   if(GPIO_NOEMIFPROG() < 32) XBIT_INIT_PROG_1(a); else XBIT_INIT_PROG_2(a)
#define XBIT_EXIT_PROG(a)   if(GPIO_NOEMIFPROG() < 32) XBIT_EXIT_PROG_1(a); else XBIT_EXIT_PROG_2(a)
#define XBIT_INIT_DONE()    if(GPIO_NOEMIFDONE() < 32) XBIT_INIT_DONE_1(); else XBIT_INIT_DONE_2()
#define XBIT_DONE()          GPIO_NOEMIFDONE() < 32  ? XBIT_DONE_1() : XBIT_DONE_2()
#else/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#define XBIT_INIT_DIN()     XBIT_INIT_DIN_1()
#define XBIT_DIN_REG()      (unsigned int *)  &hw_gpio->OutputData.Register
#define XBIT_CLK_REG()      (unsigned int *)  &hw_gpio->OutputData.Register
#define XBIT_INIT_CLK()      XBIT_INIT_CLK_1()
#define XBIT_PROG(a)         XBIT_PROG_1(a)
#define XBIT_INIT_PROG(a)    XBIT_INIT_PROG_1(a)
#define XBIT_EXIT_PROG(a)    XBIT_EXIT_PROG_1(a)
#define XBIT_INIT_DONE()     XBIT_INIT_DONE_1()
#define XBIT_DONE()          XBIT_DONE_1()
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define XBIT_DEBUG_C

#if defined(XBIT_DEBUG_C)
#define DBG_XBIT(args...)        printk(args)
#else
#define DBG_XBIT(args...)
#endif /*--- #if defined(XBIT_DEBUG_C) ---*/

#if defined(CONFIG_AVM_POWER)
/*--------------------------------------------------------------------------------*\
 * dem Treiber wird gesagt, die Xilinx-Clock zu ändern / diverse Aktionen
 * State: 0:  normal
 * State: 1: high clocks
 * State: 2: low clocks
 * State: 0x10: Abfrage ob Piglet unabhängig von Systemfrequenz liefere 1 sonst 0
 * verodert mit 0x80: Möglichkeit abfragen und bei Erfolg Codecs stoppen
 * wird bereits gelockt aufgerufen, da Clock aendern und FPGA-Zugriff atomar sein
 * muessen
 * 0x100: 40V disable
 * 0x101: 40V enable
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
    
#if defined(CONFIG_MIPS_UR8)
    switch(state) {
        case 0x100: 
        case 0x101: 
            ISDN_40V_EN(state & 1 ? 1 : 0);
            return 0;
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
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    if(state == 0x10) return 1;     /*--- dsp_maxboost possible ---*/

    if((state == 0x10) ||
       (state == 0x81) ||
       (state == 0x80) ||
       (state == 0x1)  ||
       (state == 0x0) ){
        return 0;
    }
    return 1;
}
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
inline unsigned int XBIT_ReadDONE(void) {
    return XBIT_DONE() ? 1 : 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_PROG(unsigned int val) {
    long flags = piglet_lock();
    XBIT_PROG(val ? 1 : 0);        
    piglet_unlock(flags);
    udelay(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_DIN(unsigned int val) {
    unsigned int *dinreg = XBIT_DIN_REG();
    long flags = piglet_lock();
    if(val) {
        *dinreg |= XBIT_DIN;
    } else {
        *dinreg &= ~XBIT_DIN;
    }
    piglet_unlock(flags);
    udelay(1);
} 
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_WritePort_XBIT_CLK(unsigned int val) {
    unsigned int *clkreg = XBIT_CLK_REG();
    long flags = piglet_lock();
    if(val) {
        *clkreg |= XBIT_CLK;
    } else {
        *clkreg &= ~XBIT_CLK;
    }
    piglet_unlock(flags);
    udelay(1);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned int XBIT_Init(void) {
    long flags;
    flags = piglet_lock();
    XBIT_INIT_PROG();
    XBIT_INIT_DIN();
    XBIT_INIT_CLK();
    XBIT_INIT_DONE();
    piglet_unlock(flags);
    /*--- DBG_XBIT("\nXBIT_Init()\n"); ---*/

    XBIT_WritePort_XBIT_PROG(1);
    XBIT_WritePort_XBIT_CLK(0);   /*--- Clock Low ---*/
    XBIT_WritePort_XBIT_DIN(0);   /*--- Bit 0 ---*/
    XBIT_WritePort_XBIT_PROG(0);
    /*--- DBG_XBIT("XBIT_Init #1: Dir %x En %x In %x\n",hw_gpio->Direction.Register, hw_gpio->Enable.Register, hw_gpio->InputData.Register);    ---*/
    /*--- initiate PROGRAMM = low min 200usec ns and check DONE = low ---*/
    udelay(500);

    /*--- drives done low ---*/
    if(XBIT_ReadDONE() == 0) {
        XBIT_WritePort_XBIT_PROG(1);
        /*--- some times until INIT high ---*/
        udelay(200);
    } else {
    /*--- DBG_XBIT("XBIT_Init: Dir %x En %x In %x\n",hw_gpio->Direction.Register, hw_gpio->Enable.Register, hw_gpio->InputData.Register);    ---*/
      DBG_XBIT("XBIT_Init:DONE not low after PROGRAMM = low.\n");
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
    /*--- DBG_XBIT("XBIT_End:DONE\n"); ---*/
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void XBIT_Exit(void) {
      XBIT_WritePort_XBIT_CLK(1);
      XBIT_WritePort_XBIT_DIN(1);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int XBIT_WriteData(unsigned char *Src, unsigned int Len, unsigned int XBIT_Flag, unsigned int slow) {
    unsigned int i, RetVal = 0;
    unsigned int *dinreg = XBIT_DIN_REG();
    unsigned int *clkreg = XBIT_CLK_REG();
    unsigned long flags = 0;

    if(XBIT_Flag & XBIT_START) {
        RetVal = XBIT_Init();
        if(RetVal) {
            printk("<XBIT_Init failed>\n");
            XBIT_Exit();
            return RetVal;
        }
    }
    if(slow == 0) flags = piglet_lock();
    if(XBIT_Flag & XBIT_DATA){
        for(i = 0; i < Len; i++) {
            unsigned int RegisterValue_clk =  (*clkreg & ~XBIT_CLK_MASK) & ~XBIT_CLK;
            unsigned int RegisterValue_data = (*dinreg & ~XBIT_DIN_MASK) & ~XBIT_DIN;
            unsigned int Mask = 0x80; 
            unsigned int Bit;
            if(slow) flags = piglet_lock();
            while(Mask) { 
                Bit = (Src[i] & Mask) ? XBIT_DIN : 0;
                if (clkreg == dinreg) {
                    *clkreg = (RegisterValue_clk & RegisterValue_data) | Bit;
                } else {
                    *clkreg = RegisterValue_clk;
                    *dinreg = RegisterValue_data | Bit;
                }
                if(slow) udelay(1);
                Mask = Mask >> 1;
                if (clkreg == dinreg) {
                    *clkreg = (RegisterValue_clk & RegisterValue_data) | Bit | XBIT_CLK;
                } else {
                    *clkreg = RegisterValue_clk | XBIT_CLK;
                }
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
    /*--- wird fuer SPI-IF benoetigt ---*/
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_UR8)
static void Piglet_Reset(void) {

    XBIT_Init();        /*--- Piglet in den RESET setzen ---*/
    XBIT_EXIT_PROG();
}
#endif
#endif/*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO) ---*/



