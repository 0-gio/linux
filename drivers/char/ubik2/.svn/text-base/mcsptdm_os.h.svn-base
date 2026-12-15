/*--------------------------------------------------------------------------------*\
 * Funktionen die von mcsp_link, fpga_link.c, isdnanalog.c benoetigt werden
\*--------------------------------------------------------------------------------*/
#ifndef __mcsp_os_h___ 
#define __mcsp_os_h___ 

#define LOCK_INIT()   spin_lock_init(&gLock);
#define LOCK()        unsigned long flags; spin_lock_irqsave(&gLock, flags);
#define UNLOCK()      spin_unlock_irqrestore(&gLock, flags);

extern void *Os_Allocdmabuffer(unsigned int len);
extern void Os_Freedmabuffer(void *p);
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_MACH_ATHEROS)
#define MAPDMA_ADDR(virtaddr)          CPHYSADDR(virtaddr)
#elif defined(CONFIG_ARCH_PUMA5)
#include <mach/generic/pal_os.h>
#define MAPDMA_ADDR(virtaddr)          virt_to_phys(virtaddr) /*--- todo: soll so eigentlich NICHT verwendet werden! ---*/
#endif/*--- #elif defined(CONFIG_ARCH_PUMA5) ---*/

#endif/*--- ifndef __mcsp_os_h___  ---*/
