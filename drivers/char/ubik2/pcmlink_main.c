/*-----------------------------------------------------------------------------------------------*\
  author: mbahr@avm.de
    7 Loesungen sind momentan implementiert:
    1.) FPGALink     (fpga_link.c/isdnanalog.c)                  obsolet: UR8 /PUMA: FPGA mit Telefonie-Codecs, ISDN 
    2.) VOIPOnlyLink (voiponly.c)                (voiponly = 1)  UR8:  kein FPGA (Trigger per Timer) !
    3.) LedCtrlLink  (ledctrl.c)                 (obsolet: nlrmode = 1)   UR8: FPGA mit LED-Ctrl, Audio
    4.) C55LedCtrlLink (ledctrlc55_link.c)       (c55x_hexfile=<path> nlrmode = 1) Ur8: FPGA mit LED-Ctrl, Audio im C55
    5.) ADSPLink     (adsp_link.c)                               Ikanos: FPGA mit Telefonie-Codecs, ISDN      
    6.) C55Link      (c55_link.c)          (c55x_hexfile=<path>) UR8/PUMA: FPGA mit Telefonie-Codecs, ISDN im C55
    7.) FPGALink     (fpga_link.c/dectanalog.c)                  AR9: Telefonie-Codecs, Dect - obsolet
    7.) VPELink     (vpe_link.c)                                 AR9: Telefonie-Codecs, Dect ueber VPE
    8.) FPGALink     (fpga_link.c/dectanalog.c)                  Wasp: Telefonie-Codecs, Dect
    nur fuer interne Entwicklung:
    9.) RawData      (rawdata.c)           (research=1)          UR8: FPGA im MIPS, ein 16 Bit-Slot zum Dumpen
\*-----------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/reboot.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/autoconf.h>
#include <asm/uaccess.h>
#include <linux/autoconf.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#include <asm/atomic.h>

#include <linux/version.h>
#include <linux/avm_debug.h>

#include <linux/cdev.h>
#include <asm/mach_avm.h>

#include <linux/fs.h>
#include "pcmlink_main.h"
#include "pcmroute.h"

#include "pcmlink_ll.h"

#if defined(CONFIG_MIPS_UR8)
#include <asm/mach-ur8/hw_reset.h>
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
#if defined(CONFIG_LANTIQ)
#include <ifx_clk.h>
#include <common_routines.h>
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
#if defined(CONFIG_MACH_ATHEROS)
#include <atheros.h>
#endif/*--- #if defined(CONFIG_MACH_ATHEROS) ---*/
#include "svnversion.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
MODULE_DESCRIPTION("PCMLINK 'Ultimate-Flexible-Router for PCM over MCSP/TDM/C55/ADSP/ARX188A/ATH934x'");
MODULE_LICENSE("\n(C) Copyright 2007-2011 AVM\n");


int pcmlink_reboot(struct notifier_block *nb, unsigned long event, void *buf);
static struct notifier_block pcmlink_notifier = {
	pcmlink_reboot,   /* callback   */
	NULL,         /* next block */
	1             /* priority   */
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int voiponly = 0;
module_param(voiponly, int, 0);
MODULE_PARM_DESC(voiponly, "work without isdn-hardware (only voip)");
#if defined(PCMLINK_DUMP)
unsigned int research = 0;
module_param(research, int, 0);
MODULE_PARM_DESC(research, "testmode for research");
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
#define MAX_CHAN        32

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
unsigned char c55x_hexfile[128] = "";
module_param_string(c55x_hexfile, c55x_hexfile, sizeof(c55x_hexfile), 0);
unsigned int nlrmode = 0;
module_param(nlrmode, int, 0);
MODULE_PARM_DESC(nlrmode, "work in repeater-nlr-mode");
#elif defined(CONFIG_MIPS_FUSIV) /*--- #if defined(CONFIG_MIPS_UR8) ---*/
unsigned char adsp_file[128] = "/lib/modules/adsp0_firmware.bin";
/*--- unsigned char adsp_file[128] = "/var/adsp.bin"; ---*/
module_param_string(adsp_file, adsp_file, sizeof(adsp_file), 0);
#elif defined(CONFIG_LANTIQ)
unsigned char vpe_file[128] = "/lib/modules/vpefw";
/*--- unsigned char vpe_file[128] = "/var/vpefw"; ---*/
module_param_string(vpe_file, vpe_file, sizeof(vpe_file), 0);
#endif/*--- #elif defined(CONFIG_MIPS_FUSIV)  ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/

unsigned int abmode = 1;
#if defined(CONFIG_MACH_ATHEROS)
module_param(abmode, int, 0);
MODULE_PARM_DESC(abmode, "slic exist");
#endif/*--- #if defined(CONFIG_MACH_ATHEROS) ---*/

unsigned long gPcmlink_cycle_per_usec;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static struct _pcmlink_handler pcmlink;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void *Os_Allocdmabuffer(unsigned int len){
    void *p;

    p = kmalloc(len, GFP_ATOMIC);
    return p;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void Os_Freedmabuffer(void *p){
    if(p) {
        kfree(p);
    }
}
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int lpcmlink_clock_notify(enum _avm_clock_id clock_id, unsigned int new_clk) {
    if(clock_id == avm_clock_id_cpu) {
        pcmlink_ll_clockchange();
        gPcmlink_cycle_per_usec = new_clk / 2 / 1000000;
    }
    return 0;
}
#endif /*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
/*--------------------------------------------------------------------------------*\
 * die C55-Loesung
\*--------------------------------------------------------------------------------*/
static struct _ll_link C55Link = {
    llLink_PreInit:         (*C55Link_PreInit),
    llLink_Init:            (*C55Link_Init),
    llLink_Activate:        (*C55Link_Activate),
    llLink_Poll:            (*C55Link_Poll),
    llLink_UpperLayer:      (*pcmlink_ul_handler),
    llLink_Deactivate:      (*C55Link_Deactivate),
    llLink_Exit:            (*C55Link_Exit), 
    llLink_PostExit:        (*C55Link_PostExit), 
    llLink_ResumeSuspend:   (*C55Link_SuspendResume), 
    llLink_ReinitPCMBus:    (*C55Link_ReinitPCMBus),
    llLink_StatusPCMBus:    (*C55Link_StatusPCMBus),
    llLink_SharedMemory:    (*C55Link_SharedMemory),
    llLink_DSP_HOST_ADDR:   (*C55Link_DSP_HOST_ADDR), 
    llLink_maxdelay:        16000
};
#endif/*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) ---*/
#if defined(CONFIG_LANTIQ)
/*--------------------------------------------------------------------------------*\
 * die VPE-Loesung
\*--------------------------------------------------------------------------------*/
static struct _ll_link VPELink = {
    llLink_PreInit:         (*VPELink_PreInit),
    llLink_Init:            (*VPELink_Init),
    llLink_Activate:        (*VPELink_Activate),
    llLink_Poll:            (*VPELink_Poll),
    llLink_UpperLayer:      (*pcmlink_ul_handler),
    llLink_Deactivate:      (*VPELink_Deactivate),
    llLink_Exit:            (*VPELink_Exit), 
    llLink_PostExit:        (*VPELink_PostExit), 
    llLink_ResumeSuspend:   (*VPELink_SuspendResume), 
    llLink_ReinitPCMBus:    NULL,
    llLink_StatusPCMBus:    (*VPELink_StatusPCMBus),
    llLink_SharedMemory:    (*VPELink_SharedMemory),
    llLink_DSP_HOST_ADDR:   (*VPELink_DSP_HOST_ADDR), 
    llLink_maxdelay:        16000
};
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) || ( defined(CONFIG_LANTIQ) && defined(PCMLINK_FRAME_IRQ)) || defined(CONFIG_MACH_ATHEROS)
/*--------------------------------------------------------------------------------*\
 * die Loesung im MIPS/ARM (obsolet, da C55-Nutzung)
\*--------------------------------------------------------------------------------*/
static struct _ll_link FPGALink = {
    llLink_PreInit:         (*FPGALink_PreInit),
    llLink_Init:            (*FPGALink_Init),
    llLink_Activate:        (*FPGALink_Activate),
    llLink_Poll:            (*FPGALink_Poll),
    llLink_UpperLayer:      (*pcmlink_ul_handler),
    llLink_Deactivate:      (*FPGALink_Deactivate),
    llLink_Exit:            (*FPGALink_Exit), 
    llLink_PostExit:        (*FPGALink_PostExit), 
    llLink_ResumeSuspend:   (*FPGALink_SuspendResume), 
    llLink_ReinitPCMBus:    NULL,
    llLink_StatusPCMBus:    (*FPGALink_StatusPCMBus),
    llLink_SharedMemory:    (*FPGALink_SharedMemory),
    llLink_DSP_HOST_ADDR:   NULL,
    llLink_maxdelay:        16000
};
#endif/*--- #if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_LANTIQ) ---*/
#if defined(CONFIG_MIPS_UR8)
/*--------------------------------------------------------------------------------*\
 * die Loesung im MIPS/ARM (obsolet, da C55-Nutzung)
\*--------------------------------------------------------------------------------*/
static struct _ll_link LedCtrlLink = {
    llLink_PreInit:         (*LEDCtrlLink_PreInit),
    llLink_Init:            (*LEDCtrlLink_Init),
    llLink_Activate:        (*LEDCtrlLink_Activate),
    llLink_Poll:            (*LEDCtrlLink_Poll),
    llLink_UpperLayer:      (*LEDCtrl_Handler),
    llLink_Deactivate:      (*LEDCtrlLink_Deactivate),
    llLink_Exit:            (*LEDCtrlLink_Exit),
    llLink_PostExit:        (*LEDCtrlLink_PostExit),
    llLink_ResumeSuspend:   (*LEDCtrlLink_SuspendResume),
    llLink_StatusPCMBus:    (*LEDCtrlLink_StatusPCMBus),
    llLink_ReinitPCMBus:    NULL,
    llLink_SharedMemory:    NULL, 
    llLink_DSP_HOST_ADDR:   NULL,
    llLink_maxdelay:        ((48000 * LEDCTRL_XTIME * 2)/ (AUDIO_SLOTS / 2) )
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _ll_link C55LedCtrlLink = {
    llLink_PreInit:         (*C55LEDCtrlLink_PreInit),
    llLink_Init:            (*C55LEDCtrlLink_Init),
    llLink_Activate:        (*C55LEDCtrlLink_Activate),
    llLink_Poll:            (*C55LEDCtrlLink_Poll),
    llLink_UpperLayer:      (*C55LEDCtrl_Handler),
    llLink_Deactivate:      (*C55LEDCtrlLink_Deactivate),
    llLink_Exit:            (*C55LEDCtrlLink_Exit),
    llLink_PostExit:        (*C55LEDCtrlLink_PostExit),
    llLink_ResumeSuspend:   (*C55LEDCtrlLink_SuspendResume),
    llLink_ReinitPCMBus:    NULL,
    llLink_StatusPCMBus:    NULL,
    llLink_SharedMemory:    (*C55LEDCtrlLink_SharedMemory),
    llLink_DSP_HOST_ADDR:   (*C55LEDCtrlLink_DSP_HOST_ADDR), 
    llLink_maxdelay:        ((48000 * LEDCTRL_XTIME * 2)/ (AUDIO_SLOTS / 2) )
};

#elif defined(CONFIG_MIPS_FUSIV)/*--- #if defined(CONFIG_MIPS_UR8) ---*/ 
/*--------------------------------------------------------------------------------*\
 * IKANOS 
\*--------------------------------------------------------------------------------*/
static struct _ll_link ADSPLink = {
    llLink_PreInit:         (*ADSPLink_PreInit),
    llLink_Init:            (*ADSPLink_Init),
    llLink_Activate:        (*ADSPLink_Activate),
    llLink_Poll:            (*ADSPLink_Poll),
    llLink_UpperLayer:      (*pcmlink_ul_handler),
    llLink_Deactivate:      (*ADSPLink_Deactivate),
    llLink_Exit:            (*ADSPLink_Exit), 
    llLink_PostExit:        (*ADSPLink_PostExit),
    llLink_ResumeSuspend:   (*ADSPLink_SuspendResume), 
    llLink_ReinitPCMBus:    (*ADSPLink_ReinitPCMBus),
    llLink_StatusPCMBus:    NULL,
    llLink_SharedMemory:    (*ADSPLink_SharedMemory),
    llLink_DSP_HOST_ADDR:   NULL,
    llLink_maxdelay:        16000
};
#endif/*--- #elif defined(CONFIG_MIPS_FUSIV) ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/ 

#if defined(PCMLINK_DUMP)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _ll_link RawDataLink = {
    llLink_PreInit:         (*RawDataLink_PreInit),
    llLink_Init:            (*RawDataLink_Init),
    llLink_Activate:        (*RawDataLink_Activate),
    llLink_Poll:            (*RawDataLink_Poll),
    llLink_UpperLayer:      (*RawData_Handler),
    llLink_Deactivate:      (*RawDataLink_Deactivate),
    llLink_Exit:            (*RawDataLink_Exit),
    llLink_PostExit:        (*RawDataLink_PostExit),
    llLink_ResumeSuspend:   NULL, 
    llLink_ReinitPCMBus:    NULL, 
    llLink_StatusPCMBus:    NULL,
    llLink_SharedMemory:    NULL,
    llLink_DSP_HOST_ADDR:   NULL,
    llLink_maxdelay:        0,
};
#endif/*--- #if defined(PCMLINK_DUMP) ---*/

/*--------------------------------------------------------------------------------*\
 * die VOIP-Only Loesung
\*--------------------------------------------------------------------------------*/
static struct _ll_link VOIPOnlyLink = {
    llLink_PreInit:         NULL,
    llLink_Init:            (*VOIPOnlyLink_Init),
    llLink_Activate:        (*VOIPOnlyLink_Activate),
    llLink_Poll:            (*VOIPOnlyLink_Poll),
    llLink_UpperLayer:      (*pcmlink_ul_handler),
    llLink_Deactivate:      (*VOIPOnlyLink_Deactivate),
    llLink_Exit:            (*VOIPOnlyLink_Exit),
    llLink_PostExit:        NULL,
    llLink_ResumeSuspend:   (*VOIPOnlyLink_SuspendResume),
    llLink_ReinitPCMBus:    NULL, 
    llLink_StatusPCMBus:    NULL,
    llLink_SharedMemory:    (*VOIPOnlyLink_SharedMemory),
    llLink_DSP_HOST_ADDR:   NULL,
    llLink_maxdelay:        16000
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ll_link *pcmlink_getlinktype(void) {
    return pcmlink.ll_link;
}
/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int __init pcmlink_init(void) {
    printk("[%s]svn: %s\n", MODULE_NAME, &AVM_Ubik2_Version[1]);
    memset((void *)&pcmlink, 0, sizeof(pcmlink));
#if defined(CONFIG_MIPS_UR8)
#if defined(CONFIG_UR8_CLOCK_SWITCH)
    gPcmlink_cycle_per_usec = (avm_get_clock_notify(avm_clock_id_cpu, lpcmlink_clock_notify) / 2 / 1000000);
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    gPcmlink_cycle_per_usec = avm_get_clock(avm_clock_id_cpu) / 2 / 1000000;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
#elif defined(CONFIG_MIPS_FUSIV) || defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_ATHEROS)
    gPcmlink_cycle_per_usec = (avm_get_clock(avm_clock_id_cpu) / 2 / 1000000);
#elif defined(CONFIG_LANTIQ)/*--- #elif defined(CONFIG_MIPS_FUSIV) ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/ 
    gPcmlink_cycle_per_usec = ifx_get_cpu_hz() / 2 / 1000000;
#endif/*--- #elif #defined(CONFIG_MACH_ATHEROS) ---*//*--- #elif defined(CONFIG_LANTIQ) ---*//*--- #elif defined(CONFIG_MIPS_FUSIV) ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/ 
    if(gPcmlink_cycle_per_usec == 0) {
        printk(KERN_ERR"[%s]Can't get cpu_clk\n", MODULE_NAME);
        return -EACCES;
    }
    pcmlink_socketinit();
#if defined(PCMLINK_DUMP)
    pcmlinkfile_init();
#endif/*--- #if defined(PCMLINK_DUMP) ---*/

    if(voiponly) {
        pcmlink.ll_link = &VOIPOnlyLink;
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
#if defined(PCMLINK_DUMP)
    } else if(research) {
        pcmlink.ll_link = &RawDataLink;
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
    } else if(nlrmode) {
#if defined(CONFIG_MIPS_UR8)
        if(strlen(c55x_hexfile) == 0) {
            pcmlink.ll_link = &LedCtrlLink; 
        } else {
            pcmlink.ll_link = &C55LedCtrlLink; 
        }
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
    } else if(strlen(c55x_hexfile)) {
        pcmlink.ll_link = &C55Link;
    } else {
        pcmlink.ll_link = &FPGALink;
#elif defined(CONFIG_MIPS_FUSIV)/*--- #if defined(CONFIG_MIPS_UR8) ---*/ 
    } else {
        pcmlink.ll_link = &ADSPLink; 
#elif defined(CONFIG_LANTIQ)
    } else {
#if defined(PCMLINK_FRAME_IRQ)
        if(strcmp(vpe_file, "null") == 0) {
            pcmlink.ll_link = &FPGALink;
        } else 
#endif/*--- #if defined(PCMLINK_FRAME_IRQ) ---*/
               {
            pcmlink.ll_link = &VPELink; 
        }
        /*--- pcmlink.ll_link = &FPGALink; ---*/
#elif defined(CONFIG_MACH_ATHEROS)
    } else {
        pcmlink.ll_link = &FPGALink; 
#endif/*--- #elif defined(CONFIG_LANTIQ) ---*/
    }
     
    if(pcmlink.ll_link->llLink_PreInit) {
        int ret = pcmlink.ll_link->llLink_PreInit(abmode);
        if(ret) {
            pcmlink_socketexit();
            return ret;
        }
    }
    /*--- hack wegen CapiCodec-Anmeldung (vor isdn-Treiber!) ---*/
    PCMRoute_Init(NULL, 0, NULL, NULL);
	register_reboot_notifier(&pcmlink_notifier);
    pcmlink.init = 1;
    DEB_INFO("[%s]:(success)\n", MODULE_NAME);
    return 0;
}
module_init(pcmlink_init);

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static void __exit pcmlink_cleanup(void) {
    if(pcmlink.init == 0) {
        return;
    }
	unregister_reboot_notifier(&pcmlink_notifier);
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH)
    avm_set_clock_notify(avm_clock_id_cpu, lpcmlink_clock_notify, 0);
#endif /*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    DEB_INFO("[%s] driver exit\n", MODULE_NAME);
    if(pcmlink.ll_link->llLink_PostExit) {
        pcmlink.ll_link->llLink_PostExit();
    }
#if defined(PCMLINK_DUMP)
    pcmlinkfile_exit();
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
    pcmlink_socketexit();
    pcmlink.init = 0;
    return;
}
module_exit(pcmlink_cleanup);


/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int pcmlink_reboot(struct notifier_block *nb, unsigned long event, void *buf) {

    /*--- __printk("%s event %d\n", __func__, event); ---*/
	nb	= nb;
	buf	= buf;
	if ((event != SYS_RESTART) && (event != SYS_HALT) && (event != SYS_POWER_OFF)) {
		return (NOTIFY_DONE);
    }
#if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH)
    avm_set_clock_notify(avm_clock_id_cpu, lpcmlink_clock_notify, 0);
#endif /*--- #if defined(CONFIG_MIPS_UR8) && defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    /*--- __printk("%s\n", __func__); ---*/
    if(pcmlink.ll_link->llLink_Exit) {
        pcmlink.ll_link->llLink_Exit();
        pcmlink.ll_link->llLink_Exit = NULL;
    }
	/* Aufraeumen */
    if(pcmlink.ll_link->llLink_PostExit) {
        pcmlink.ll_link->llLink_PostExit();
        pcmlink.ll_link->llLink_PostExit = NULL;
    }
#if defined(PCMLINK_DUMP)
    pcmlinkfile_exit();
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
    pcmlink.init = 0;
    /*--- __printk("%s done\n", __func__); ---*/
	return (NOTIFY_OK);
}
