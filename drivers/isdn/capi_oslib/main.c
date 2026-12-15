/* 
 * main.c
 * Copyright (C) 2002, AVM GmbH. All rights reserved.
 * 
 * This Software is  free software. You can redistribute and/or
 * modify such free software under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * The free software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this Software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA, or see
 * http://www.opensource.org/licenses/lgpl-license.html
 * 
 * Contact: AVM GmbH, Alt-Moabit 95, 10559 Berlin, Germany, email: info@avm.de
 */

#ifndef EXPORT_SYMTAB
# define EXPORT_SYMTAB
#endif
 
#include <stdarg.h>
#include <asm/uaccess.h>
#include <linux/config.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/string.h>
#include <linux/skbuff.h>
#include <linux/errno.h>
#include <linux/capi.h>
#include <linux/ctype.h>
#include <linux/capi_oslib.h>
#include <asm/atomic.h>

#if defined (__fcpci__)
#include <linux/pci.h>
#elif defined (__fcpnp__)
#include <linux/isapnp.h>
#endif
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#include <linux/isdn/capilli.h>
#else
#include "capilli.h"
#endif
#include "driver.h"
#include "tools.h"
#include "defs.h"
#include "driver_version.h"

#if !defined( NDEBUG )
unsigned int start_seg_bss __attribute__((section (".bss"))) = 0;
unsigned int start_seg_data __attribute__((section (".data"))) = 0;
const unsigned int start_seg_rodata __attribute__((section (".rodata"))) = 0;
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include <linux/ubik2_interface.h>

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int capi_oslib_virtual_controllers;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *	REVCONST = "$Revision: 1.7 $";
char		REVISION[32];

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct capi_driver fritz_capi_driver = {

	.name			= TARGET,
	.revision		= REV_DEFAULT,
	.add_card		= add_card,
} ;

/*---------------------------------------------------------------------------*\
 * I S A
\*---------------------------------------------------------------------------*/
static int __devinit isa_start (
	unsigned int		io_arg,
	unsigned int		irq_arg
) {
	struct capicardparams	pars;
	int			res = 0;

	pars.irq = irq_arg;
	pars.port = io_arg;
	printk(KERN_WARNING PRODUCT_LOGO " expected @ port 0x%04x, irq %u\n", io_arg, irq_arg);

	printk(KERN_WARNING "Loading...\n");
	if (0 != (res = add_card (&fritz_capi_driver, &pars))) {
		printk(KERN_ERR "Not loaded.\n");
	} else {
		printk(KERN_WARNING "Loaded.\n");
	}
	return res;
} /* isa_start */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void isa_stop (void) {

	printk(KERN_WARNING "Stopping controller...\n");
#if defined (__AR7_VCTRLS__)
	remove_ctrl (NULL);
#else /*--- #if defined (__AR7_VCTRLS__) ---*/
	remove_ctrl (capi_controller);
#endif/*--- #else ---*/ /*--- #if defined (__AR7_VCTRLS__) ---*/
} /* isa_stop */
#endif /*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int		io_addr		= 0;
int		irq_num		= 0;
static int		dect_hw		= 0;
static int		local_ec	= 0;
static int		debug_mode	= 0;
static int		trace_mode	= 0;
int		capi_oslib_dect_hw		= 0;
int		capi_oslib_local_ec    = 0;
int		capi_oslib_debug_mode	= 0;
int		capi_oslib_trace_mode	= 0;

EXPORT_SYMBOL(capi_oslib_dect_hw);
EXPORT_SYMBOL(capi_oslib_debug_mode);
EXPORT_SYMBOL(capi_oslib_trace_mode);
EXPORT_SYMBOL(capi_oslib_local_ec);

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
MODULE_PARM (io_addr, "i");
MODULE_PARM (irq_num, "i");
MODULE_PARM (dect_hw, "i");
MODULE_PARM (local_ec, "i");

MODULE_PARM (debug_mode, "i");
MODULE_PARM (trace_mode, "i");
#else
module_param (io_addr, int, 0 );
module_param (irq_num, int, 0 );
module_param (dect_hw, int, 0 );
module_param (local_ec, int, 0 );
module_param (debug_mode, int, 0 );
module_param (trace_mode, int, 0 );
#endif

MODULE_PARM_DESC (io_addr, "io_addr: I/O address");
MODULE_PARM_DESC (irq_num, "irq_num: IRQ number");
MODULE_PARM_DESC (dect_hw, "dect_hw: DECT_HW_Version");
MODULE_PARM_DESC (local_ec, "local_ec: 1: echo-canceler 2: dtmf-scanner 3: all");
MODULE_PARM_DESC (debug_mode, "debug mode");
MODULE_PARM_DESC (trace_mode, "trace mode");

/* OBSOLETE:
 * 
 * int		param_3		= 0;
 * MODULE_PARM (param_3, "i");
 */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (MODULE_LICENSE)
MODULE_LICENSE ("Proprietary");
#endif
#if defined (MODULE_DESCRIPTION)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
MODULE_DESCRIPTION ("CAPI4Linux: Driver for " PRODUCT_LOGO);
#else
/*--- ToDo ---*/
#endif
#endif

#if defined (__fcpcmcia__)
EXPORT_SYMBOL (avm_a1pcmcia_addcard);
EXPORT_SYMBOL (avm_a1pcmcia_delcard);
#else
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#else
/*--- ToDo ---*/
#endif
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,4,0)
#if defined (__fcpci__)
#define	PCI_DEVICE_ID_FRITZ1	0x0A00
#define	PCI_DEVICE_ID_FRITZ2	0x0E00

static struct pci_device_id fcpci_id_table[] __initdata = {
	{ PCI_VENDOR_ID_AVM, PCI_DEVICE_ID_FRITZ1, PCI_ANY_ID, PCI_ANY_ID, 0, 0, 0 },
	{ PCI_VENDOR_ID_AVM, PCI_DEVICE_ID_FRITZ2, PCI_ANY_ID, PCI_ANY_ID, 0, 0, 0 },
	{ /* Terminating entry */ }
} ;

MODULE_DEVICE_TABLE (pci, fcpci_id_table);
#elif defined (__fcpnp__)
static struct isapnp_device_id fcpnp_id_table[] __initdata = {
	{ ISAPNP_VENDOR('A', 'V', 'M'), ISAPNP_FUNCTION(0x0900), 
		ISAPNP_VENDOR('A', 'V', 'M'), ISAPNP_FUNCTION(0x0900), 0 },
	{ /* Terminating entry */ }
} ;

MODULE_DEVICE_TABLE (isapnp, fcpnp_id_table);
#endif
#else
#define	__exit
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifndef NDEBUG
static void base_address(void) {

	log ("Compile time for %s: %s, %s\n", __FILE__, __TIME__, __DATE__ );

#if !defined( NDEBUG )
    /* emit addresses of segments in loaded driver in order to instruct gdb with the right offset for driver symbols */ 
    printk( "0x%p -s .bss 0x%p -s .rodata 0x%p -s .data 0x%p\n", 
/* .text */  &isa_start,                             /* hat attribute section(( .init.text )) -> wird immer vor .text segment gelinkt */ 
/* .bss  */  &start_seg_bss,         
/* .rodata */&start_seg_rodata,
/* .data */ &start_seg_data );
#endif
} /* base_address */
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int auto_attach (void) {
	struct capicardparams args;

	printk (
		KERN_INFO "Auto-attaching with io 0x%0x, irq %d...\n", 
		io_addr,
		irq_num
	);
	args.port = io_addr;
	args.irq  = irq_num;
	return add_card (&capi_interface, &args);
} /* auto_attach */
#endif/*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void detach (void) {
#if defined (__AR7_VCTRLS__)
	int			cix = 0;
	struct capi_ctr *	ctr;
	
	while ((cix < MAX_VIRTUAL_CONTROLLERS) && (cix < capi_oslib_virtual_controllers) && (NULL != (ctr = capi_controller[cix]))) { 
		printk (KERN_INFO "Shutting down controller #%d...\n", cix);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		assert (capi_driver->detach_ctr != NULL);
		(*capi_driver->detach_ctr) (ctr);
#else/*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
		assert (ctr != NULL);
	    ctr->driverdata = NULL;
    	detach_capi_ctr(ctr);
		capi_controller[cix] = NULL;
#endif/*--- else ---*//*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
		++cix;
	}
	stop (capi_card);
#else
#error wir benoetigen immer __AR7_VCTRLS__
	if (capi_controller != NULL) {
		printk(KERN_INFO "Shutting down controller...\n");
		stop (capi_card);
		(*capi_driver->detach_ctr) (capi_controller);
        capi_controller = NULL;
	}
#endif
	printk(KERN_INFO "Removing...\n");
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
	isa_stop ();
	libheap_exit ();
	unregister_capi_driver (&fritz_capi_driver);
	printk(KERN_INFO "CAPI driver unregistered.\n");
#else
	detach_capi_driver (&capi_interface);
	libheap_exit ();
#endif /*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
	capi_oslib_driver_exit ();
	printk(KERN_INFO "Removed.\n");
} /* detach */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
void inc_use_count (void) { MOD_INC_USE_COUNT; }
void dec_use_count (void) { MOD_DEC_USE_COUNT; }
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int __init fritz_init (void) {
	char * tmp;
	
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#define	RETURN(x)	MOD_DEC_USE_COUNT; return (x);
#else
#define RETURN(x) return (x);
#endif
    capi_oslib_dect_hw	  = dect_hw;
    capi_oslib_local_ec   = local_ec;
    capi_oslib_debug_mode = debug_mode;
    capi_oslib_trace_mode = trace_mode;

#ifndef NDEBUG
	base_address ();
#endif
	if ((NULL != (tmp = strchr (REVCONST, ':'))) && isdigit (*(tmp + 2))) {
		strncpy (REVISION, tmp + 1, sizeof (REVISION));
		tmp = strchr (REVISION, '$');
		*tmp = 0;
	} else {
		strcpy (REVISION, REV_DEFAULT);
	}
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
    printk(KERN_INFO "%s, revision %s #" SVN_VERSION "\n", DRIVER_LOGO, REVISION);
    printk(KERN_INFO "(%s built on %s at %s)\n", TARGET, __DATE__, __TIME__);
#else
    /*--- ToDo ---*/
#endif
		
	/*-------------------------------------------------------------------*\
	 * 64 bit CAPI is not supported yet.
	\*-------------------------------------------------------------------*/
	if (sizeof (char *) > 4) {
		printk(KERN_ERR "Cannot deal with 64 bit CAPI messages!\n");
		return -ENOSYS;
	}
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void (*stack_tasklet_control)(int);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avm_stack_detach(lib_callback_t *stack_library) {
    extern atomic_t capi_oslib_appl_count;
    if(atomic_read(&capi_oslib_appl_count) > 0) {
        printk(KERN_ERR "[avm_stack_detach] driver is still in use (%u registers)\n", atomic_read(&capi_oslib_appl_count));
        return -EBUSY;
    }
    stack_tasklet_control = NULL;
    if(stack_tasklet_control)
        (*stack_tasklet_control)(ubik2_tasklet_control_enter_critical);
	detach ();
    capi_oslib_virtual_controllers = 0;
    return 0;
}
EXPORT_SYMBOL(avm_stack_detach);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int avm_stack_attach(lib_callback_t *stack_library, struct _stack_interrupt_library *irq_library, struct _stack_init_params *p_params) {

    printk(KERN_INFO "[capi_oslib] avm_stack_attach\n");
    stack_tasklet_control = stack_library->cm_ctrl_tasklet;
    capi_oslib_virtual_controllers = stack_library->controllers;

    if(p_params) {
        printk(KERN_INFO "[capi_oslib] driver params overwritten io_addr=0x%x irq_num=%u\n", p_params->io_addr, p_params->irq_num);
        io_addr = p_params->io_addr;
        irq_num = p_params->irq_num;
        dect_hw = p_params->dect_hw;
        local_ec = p_params->local_ec;
        debug_mode = p_params->debug_mode;
        trace_mode = p_params->trace_mode;

        capi_oslib_dect_hw	  = dect_hw;
        capi_oslib_local_ec   = local_ec;
        capi_oslib_debug_mode = debug_mode;
        capi_oslib_trace_mode = trace_mode;
    }

    if(irq_library) {
        extern void (*delic_tasklet_func)(unsigned long );
        extern void (*delic_enable_irq)( void );
        extern void (*delic_disable_irq)( void );
        extern void delic_tasklet_init(void (*tasklet_func) (unsigned long ), unsigned int enable);
        printk(KERN_INFO "[capi_oslib] irq_library\n");
        delic_enable_irq  = irq_library->enable_irq;
        delic_disable_irq = irq_library->disable_irq;
        delic_tasklet_func = irq_library->tasklet_func;
        if(delic_tasklet_func) {
            printk(KERN_INFO "[capi_oslib] enable second tasklet\n");
            delic_tasklet_init(irq_library->tasklet_func, 1);
        }
    }

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	MOD_INC_USE_COUNT;		/* Protect attachment procedure */
#endif
	printk(KERN_INFO "Loading...\n");
	if (!capi_oslib_driver_init (stack_library)) {
		printk (KERN_INFO "Error: Driver library not available.\n");
		printk (KERN_INFO "Not loaded.\n");
		RETURN (-ENOSYS);
	}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	capi_driver = attach_capi_driver (&capi_interface);
	if (NULL == capi_driver) {
		printk (KERN_INFO "Error: Could not attach the driver.\n");
		printk (KERN_INFO "Not loaded.\n");
		capi_oslib_driver_exit ();
		RETURN (-EIO);
	} 
	if (0 != auto_attach ()) {
		printk (KERN_INFO "Not loaded.\n");
		detach_capi_driver (&capi_interface);
		capi_oslib_driver_exit ();
		RETURN (-EIO);
	}
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
    {
        int ret;
        register_capi_driver (&fritz_capi_driver);
        printk(KERN_INFO "CAPI driver registered.\n");
        libheap_init (MAX_LIB_HEAP_SIZE);
        ret = isa_start (io_addr, irq_num);
        if(ret) {
            printk(KERN_ERR "isa_start(0x%x, %u) failed: error %d\n", io_addr, irq_num, ret);
            capi_oslib_driver_exit ();
        }
        return ret;
    }
#endif /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
       	
	libheap_init (MAX_LIB_HEAP_SIZE);
	printk(KERN_INFO "Loaded.\n");
	RETURN (0);

#undef RETURN

} /* fritz_init */
EXPORT_SYMBOL(avm_stack_attach);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void __exit fritz_exit (void) {

#ifndef NDEBUG
	if (hallocated() != 0) {
		printk(KERN_ERR "%u bytes leaked.\n", hallocated());
	}
#endif
} /* fritz_exit */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
module_init (fritz_init);
module_exit (fritz_exit);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

