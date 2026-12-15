#include <linux/module.h>
#if defined(CONFIG_LANTIQ) || defined(CONFIG_MACH_AR934x)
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
#if defined(CONFIG_AVM_DEBUG)
#include <linux/avm_debug.h>
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/

#define PIGLET_MAIN
#include "profile.h" 
#include "dect_if.h" 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("Piglet(AR9/VR9/WASP) support by AVM");
MODULE_LICENSE("\n(C) Copyright 2011 by AVM\n");
MODULE_AUTHOR("AVM GmbH");

unsigned char dect_firstlevelfile[128] = "";
module_param_string(dect_firstlevelfile, dect_firstlevelfile, sizeof(dect_firstlevelfile), 0);
unsigned char dect_secondlevelfile[128] = "";
module_param_string(dect_secondlevelfile, dect_secondlevelfile, sizeof(dect_secondlevelfile), 0);
int piglet_dectmode;
module_param(piglet_dectmode, int, 0);
int dect_serial;
module_param(dect_serial, int, 0);
MODULE_PARM_DESC(dect_serial, "dect_serial");

MODULE_PARM_DESC(dect_firstlevelfile,  "DECT firstlevel file name");
MODULE_PARM_DESC(dect_secondlevelfile, "DECT secondlevel file name");

void (*ppanic)(const char *format, ...)  = panic;

int  (*pdect_file_process)(char *firstloaderfile, char *secondloaderfile, unsigned int dectmode) = dect14488_file_process;
int  (*pdect_requestinit)(void)                                                                  = dect14488_requestinit;
void (*pdect_requestrelease)(void)                                                               = dect14488_requestrelease;
unsigned int Check_TDMInterface(void);

static spinlock_t hpiglet_lock;
struct _profile *pProfile;

#if defined(CONFIG_AVM_DEBUG)
static void *DbgHandle;
#define DECT_LOAD "reload"
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy __attribute__((unused))) {
    if((strstr(cmdline, DECT_LOAD))) {
        if(strlen(dect_firstlevelfile)) {
            dectuart_sniffer_exit();
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
        while(PowerManagmentActivatePowerMode("speedstep_status") == 0) {
            schedule_timeout(HZ);
        }
        schedule_timeout(HZ);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
            pdect_file_process(dect_firstlevelfile, "/var/dectfw_secondlevel_441.hex", piglet_dectmode);
            dectuart_sniffer_init (115200, dect_serial);
        }
        /*--- Check_TDMInterface(); ---*/
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
        return;
    }
}
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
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
/*--------------------------------------------------------------------------------*\
 * Misst die Frequenzen vom TDM-Interface
 * ret 0: ok
 * ret 1: TDM-Framsync fehlt (veroderbar)
 * ret 2: TDM-Clock fehlt (veroderbar)
\*--------------------------------------------------------------------------------*/
#define TIME_DIFF(act, old) ((act) - (old)) 
unsigned int Check_TDMInterface(void) {
    unsigned int ret = 0;
    unsigned long flags;
    unsigned int old_fs, old_clk;
    register unsigned int sum_fs = 0, sum_clk = 0;
    register unsigned long start_cycle, cpu_takt;
    flags = piglet_lock(); {
#if defined(CONFIG_LANTIQ)
    inline void read_gpios(unsigned int *fs, unsigned int *clk) {
        *fs  = IFX_REG_R32(IFX_GPIO_P0_IN);
        *clk = IFX_REG_R32(IFX_GPIO_P2_IN);
    }
    inline unsigned long get_cpurefclk(void) {
        return ifx_get_cpu_hz() / 20;
    }
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_register(IFX_GPIO_MODULE_PCMLINK);

#define GPIO_TDM_FS_PIN   (1 << 0)
#define GPIO_TDM_CLK_PIN (1 << 8)
    ifx_gpio_altsel0_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_altsel1_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_dir_in_set(IFX_GPIO_PIN_ID(0, 0), IFX_GPIO_MODULE_PCMLINK);

    ifx_gpio_altsel0_clear(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_altsel1_clear(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_dir_in_set(IFX_GPIO_PIN_ID(2, 8), IFX_GPIO_MODULE_PCMLINK);

#elif defined(CONFIG_MACH_AR934x)
#define GPIO_TDM_FS_PIN   (1 << ATH_SLIC_PCM_FS)
#define GPIO_TDM_CLK_PIN  (1 << ATH_SLIC_PCM_CLK)
    void read_gpios(unsigned int *fs, unsigned int *clk) {
        *fs  = *clk = ath_reg_rd(ATH_GPIO_IN);
    }
    unsigned long get_cpurefclk(void) {
        return avm_get_clock(avm_clock_id_cpu) / 20;
    }
    avm_gpio_ctrl( ATH_SLIC_PCM_FS , GPIO_PIN, GPIO_INPUT_PIN);   /*--- FSC ---*/
    avm_gpio_ctrl( ATH_SLIC_PCM_CLK, GPIO_PIN, GPIO_INPUT_PIN);   /*--- CLK ---*/
#endif/*--- #elif defined(CONFIG_MACH_AR934x) ---*/

    read_gpios(&old_fs, &old_clk);
    cpu_takt    = get_cpurefclk();

    start_cycle = get_cycles();
    udelay(1);
    if((start_cycle == 0) && (get_cycles() == 0)){
        piglet_unlock(flags);
        printk(KERN_INFO"warning: get_cycles() not implemented\n");
        return 0;
    }
    start_cycle = get_cycles();
    for(;;) {
        unsigned int FsVal, ClkVal;
        read_gpios(&FsVal, &ClkVal);

        if((FsVal & GPIO_TDM_FS_PIN) != old_fs) {
            old_fs  = FsVal & GPIO_TDM_FS_PIN;
            sum_fs++;
        }
        if((ClkVal & GPIO_TDM_CLK_PIN) != old_clk) {
            old_clk  = ClkVal & GPIO_TDM_CLK_PIN;
            sum_clk++;
        }
        if(TIME_DIFF(get_cycles(), start_cycle) > cpu_takt){
            break;
        }
    }
#if defined(CONFIG_LANTIQ)
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
#endif /*--- #if defined(CONFIG_LANTIQ) ---*/
    printk("[piglet]TDM: FS: %u Hz CLK: %u Hz\n", ((sum_fs) * 10) / 2, ((sum_clk) * 10)/ 2);
    if(sum_fs  / 1400 == 0)   ret  = 1;
    if(sum_clk / 180000 == 0) ret |= 2; 
    piglet_unlock(flags);
    }
    return ret;
}
/*-------------------------------------------------------------------------------------*\
 * Modul initialisieren                                                                *
\*-------------------------------------------------------------------------------------*/
int __init piglet_init(void){

    spin_lock_init(&hpiglet_lock);

    pProfile = get_profile();
#if defined(CONFIG_AVM_WATCHDOG)
    if(ar7wdt_no_reboot) {
        ppanic = (void (*)(const char *format, ...))printk;
    }
#endif/*--- #if defined(CONFIG_AVM_WATCHDOG) ---*/

    if(piglet_dectmode == 0) {
        piglet_dectmode = pProfile->dectmode;
    }

    if(strlen(dect_firstlevelfile)) {
        if(pdect_requestinit()) {
            ppanic("[piglet]bye bye - can't initialize dect-interface!\n"); 
            return -ERESTARTSYS;
        }
        if(pdect_file_process(dect_firstlevelfile, dect_secondlevelfile, piglet_dectmode)) {
            ppanic("[piglet]bye bye - can't load dect-fw!\n"); 
            pdect_requestrelease();
            return -ERESTARTSYS;
       }
       dectuart_sniffer_init(115200, dect_serial);
       msleep(2000);
    } else {
        return -ERESTARTSYS;
    }
    if((piglet_dectmode & 0x1) && Check_TDMInterface()) {
        ppanic("[piglet]bye bye - can't detect fs and clk!\n"); 
        pdect_requestrelease();
        return -ERESTARTSYS;
    }
#if defined(CONFIG_AVM_DEBUG)
    DbgHandle = avm_DebugCallRegister("piglet_", cmdlineparse, NULL);
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
    return 0;
}
module_init(piglet_init);

/*-------------------------------------------------------------------------------------*\
 * Modul beenden                                                                       *
\*-------------------------------------------------------------------------------------*/
void __exit piglet_cleanup(void) {
#if defined(CONFIG_AVM_DEBUG)
    if(DbgHandle) {
        avm_DebugCallUnRegister(DbgHandle);
        DbgHandle = NULL;
    }
#endif/*--- #if defined(CONFIG_AVM_DEBUG) ---*/
#if defined(CONFIG_LANTIQ)
    ifx_gpio_deregister(IFX_GPIO_MODULE_PIGLET);
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
    dectuart_sniffer_exit();
    pdect_requestrelease();
    return;
}
module_exit(piglet_cleanup);
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
