/*--------------------------------------------------------------------------------*\
 * Nur UR8/Puma (C55)
 * Bitfileunabhängiger Part fuer Kommunikation mit MIPS/ARM unter Verwendung des C55
 * OS-unabhaengig !
 *
 *  ExportFkt.: 
 *  C55Link_...
 *
 *  c55 triggert pcmlink_ll.c
 *  Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *  ruft regelmaessig C55Link_Poll() auf.    
 *
 *       +------------+             +--------------+      +----------------+ 
 *  TDM  |  C55       |-------------| c55_link.c   |------|                | 
 *       |           | shared memory |             | <->  |  pcmlink_ul.c  |  <-> PCMRouter
 *       |            |-------------| c55x_load.c  |------|                |  <-> Register write/read 
 *       +------------+             +--------------+      +----------------+ 
 *                                  | pcmlink_ll.c |
 *                                  +--------------+                                                      
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/avm_debug.h>
#include <asm/mach_avm.h>
#include <linux/ar7wdt.h>

#if defined(CONFIG_MIPS_FUSIV) /*--- #if defined(CONFIG_MIPS_UR8) ---*/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ikan_mips/vx180.h>
#else
#include <vx180.h>
#endif
#endif/*--- #if defined(CONFIG_MIPS_FUSIV)  ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/

#include "mcsptdm_os.h"
#include "pcmlink_main.h"
#include "c55_link.h"

#include <linux/avm_debug.h>
#include <linux/pcmlink_ul.h>

#define PRINTK avm_DebugPrintf
#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_os.h"
#include "mcsptdm_link.h"

/*--- #define DEBUG_C55LINK ---*/

#if defined(DEBUG_C55LINK)
#define DBG_TRC(args...)    printk(args)     
#else/*--- #define DBG_TRC ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #define DBG_TRC ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int C55Link_PreInit(unsigned int flag __attribute__((unused))) {
    DBG_TRC("use C55-Interface\n");
    return c55xmaininit(c55x_hexfile);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_Init(void){
    /*--- struct _c55_ctrl *pc55_ctrl = &C55_Ctrl; ---*/

    if(c55xinit(c55x_hexfile)) {
        PANIC("[C55Link_Init]can't start c55\n");
        return;
    }
    c55xdectframe_gpioinit(1);
}
/*--------------------------------------------------------------------------------*\
 * rxtxcomplete: Callback die mit Hw_Irq aufgerufen wird
\*--------------------------------------------------------------------------------*/
void C55Link_Activate(unsigned int (*rxtxcomplete)(void)){
    c55xregistercompletetrigger(rxtxcomplete);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_Deactivate(void){
    c55xunregistercompletetrigger();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_Exit(void) {
    c55xdectframe_gpioinit(0);
    c55xexit();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_PostExit(void) {
    c55xmainexit();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_Poll(unsigned context){
    context = context;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *C55Link_SharedMemory(void){
    return c55xsharedmem();
}
/*--------------------------------------------------------------------------------*\
 * cacheable_len = 0: uncached
\*--------------------------------------------------------------------------------*/
unsigned long C55Link_DSP_HOST_ADDR(unsigned long addr, unsigned int cacheable_len){
    return c55xtohostaddr(addr, cacheable_len);
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int  C55Link_SuspendResume(unsigned int resume){
    return c55xsuspendresume(resume);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_ReinitPCMBus(void){
    c55_tdminit(0);
    mdelay(10);
    c55_tdminit(1);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void C55Link_StatusPCMBus(char *prefix, unsigned int checktdm){
    mcsptdm_debug(prefix);
    dsp_checkhw();
    if(checktdm) {
        mcsptdm_checkhw();
    }
}
