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
#if ( CONFIG_FBOX_UBIK2 == 5 )     /* used for: add-symbol-file ..., getting runtime address of segments */ 
unsigned int start_seg_bss __attribute__((section (".bss"))) = 0;
unsigned int start_seg_data __attribute__((section (".data"))) = 0;
const unsigned int start_seg_rodata __attribute__((section (".rodata"))) = 0;
#endif
#endif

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
#if defined (__fcclassic__) || defined(__AR7__)
	.add_card		= add_card,
#endif
} ;

/*---------------------------------------------------------------------------*\
 * I S A
\*---------------------------------------------------------------------------*/
#if defined (__fcclassic__) || defined(__AR7__)
static int __devinit isa_start (
	unsigned int		io_arg,
	unsigned int		irq_arg
) {
	struct capicardparams	pars;
	int			res = 0;

	pars.irq = irq_arg;
	pars.port = io_arg;
	lprintf(KERN_WARNING, PRODUCT_LOGO " expected @ port 0x%04x, irq %u\n", io_arg, irq_arg);

	lprintf(KERN_WARNING, "Loading...\n");
	if (0 != (res = add_card (&fritz_capi_driver, &pars))) {
		lprintf(KERN_ERR, "Not loaded.\n");
	} else {
		lprintf(KERN_WARNING, "Loaded.\n");
	}
	return res;
} /* isa_start */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcclassic__) || defined(__AR7__)
static void isa_stop (void) {

	lprintf(KERN_WARNING, "Stopping controller...\n");
#if defined (__AR7_VCTRLS__)
	remove_ctrl (NULL);
#else /*--- #if defined (__AR7_VCTRLS__) ---*/
	remove_ctrl (capi_controller);
#endif/*--- #else ---*/ /*--- #if defined (__AR7_VCTRLS__) ---*/
} /* isa_stop */
#endif
#endif /*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcclassic__) || defined(__AR7__)
int		io_addr		= 0;
int		irq_num		= 0;

static int		debug_mode	= 0;
int		capi_oslib_debug_mode	= 0;
static int		trace_mode	= 0;
int		capi_oslib_trace_mode	= 0;
static int		dect_hw		= 0;
int		capi_oslib_dect_hw		= 0;
static int		local_ec    = 0;
int		capi_oslib_local_ec    = 0;


#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
MODULE_PARM (io_addr, "i");
MODULE_PARM (irq_num, "i");
MODULE_PARM (debug_mode, "i");
MODULE_PARM (trace_mode, "i");
MODULE_PARM (dect_hw, "i");
MODULE_PARM (local_ec, "i");
#else
module_param (io_addr, int, 0 );
module_param (irq_num, int, 0 );
module_param (dect_hw, int, 0 );
module_param (debug_mode, int, 0 );
module_param (trace_mode, int, 0 );
module_param (local_ec, int, 0 );
#endif

MODULE_PARM_DESC (io_addr, "io_addr: I/O address");
MODULE_PARM_DESC (irq_num, "irq_num: IRQ number");
MODULE_PARM_DESC (dect_hw, "capi_oslib_dect_hw: DECT_HW_Version");
MODULE_PARM_DESC (local_ec, "capi_oslib_local_ec: 1: echo-canceler 2: dtmf-scanner 3: all");
MODULE_PARM_DESC (debug_mode, "debug mode");
MODULE_PARM_DESC (trace_mode, "trace mode");

/* OBSOLETE:
 * 
 * int		param_3		= 0;
 * MODULE_PARM (param_3, "i");
 */
#endif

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
#if !defined(AB_VOIP_HACK)
EXPORT_NO_SYMBOLS;
#endif /*--- #if defined(AB_VOIP_HACK) ---*/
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
#if ( CONFIG_FBOX_UBIK2 == 5 )  
    /* emit addresses of segments in loaded driver in order to instruct gdb with the right offset for driver symbols */ 
    printk( "0x%p -s .bss 0x%p -s .rodata 0x%p -s .data 0x%p\n", 
/* .text */  &isa_start,                             /* hat attribute section(( .init.text )) -> wird immer vor .text segment gelinkt */ 
/* .bss  */  &start_seg_bss,         
/* .rodata */&start_seg_rodata,
/* .data */ &start_seg_data );
#endif
#endif
} /* base_address */
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcpci__) || (defined (__fcpnp__) && defined (CONFIG_ISAPNP))
static int auto_attach (void) {
	struct capicardparams args;

	lprintf (KERN_INFO, "Auto-attaching...\n");
	return add_card (&capi_interface, &args);
} /* auto_attach */
#elif defined (__fcclassic__) || defined (__AR7__)
static int auto_attach (void) {
	struct capicardparams args;

	lprintf (
		KERN_INFO, 
		"Auto-attaching with io 0x%0x, irq %d...\n", 
		io_addr,
		irq_num
	);
	args.port = io_addr;
	args.irq  = irq_num;
	return add_card (&capi_interface, &args);
} /* auto_attach */
#endif
#endif/*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void detach (void) {
#if defined (__AR7_VCTRLS__)
	int			cix = 0;
	struct capi_ctr *	ctr;
	
	while ((cix < NVCTRL) && (NULL != (ctr = capi_controller[cix]))) { 
		lprintf (KERN_INFO, "Shutting down controller #%d...\n", cix);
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
	assert (cix == NVCTRL);
	stop (capi_card);
#else
	if (capi_controller != NULL) {
		lprintf (KERN_INFO, "Shutting down controller...\n");
		stop (capi_card);
		(*capi_driver->detach_ctr) (capi_controller);
        capi_controller = NULL;
	}
#endif
	lprintf (KERN_INFO, "Removing...\n");
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#if defined (__fcclassic__) || defined(__AR7__)
	isa_stop ();
	libheap_exit ();
#endif
	unregister_capi_driver (&fritz_capi_driver);
	lprintf(KERN_INFO, "CAPI driver unregistered.\n");
#if defined (__fcpci__)
	pci_unregister_driver (&fcpci_driver);
	lprintf(KERN_INFO, "PCI driver unregistered.\n");
#elif defined (__fcpnp__)
	pnp_unregister_driver (&fcpnp_driver);
	lprintf(KERN_INFO, "PnP driver unregistered.\n");
#endif
#else
	detach_capi_driver (&capi_interface);
	libheap_exit ();
#endif /*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0) ---*/
	driver_exit ();
	lprintf (KERN_INFO, "Removed.\n");
} /* detach */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
void inc_use_count (void) { MOD_INC_USE_COUNT; }
void dec_use_count (void) { MOD_DEC_USE_COUNT; }
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
#define _far
#define __far
#include "../../isdn_ab/src/capidef.h"
#include "../../isdn_ab/src/analogab.h"
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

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
    lprintf (KERN_INFO, "%s, revision %s #" SVN_VERSION "\n", DRIVER_LOGO, REVISION);
    lprintf (KERN_INFO, "(%s built on %s at %s)\n", TARGET, __DATE__, __TIME__);
#else
    /*--- ToDo ---*/
#endif
		
	/*-------------------------------------------------------------------*\
	 * 64 bit CAPI is not supported yet.
	\*-------------------------------------------------------------------*/
	if (sizeof (char *) > 4) {
		lprintf (KERN_ERR, "Cannot deal with 64 bit CAPI messages!\n");
		return -ENOSYS;
	}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	MOD_INC_USE_COUNT;		/* Protect attachment procedure */
#endif
	lprintf (KERN_INFO, "Loading...\n");
	if (!driver_init ()) {
		lprintf (KERN_INFO, "Error: Driver library not available.\n");
		lprintf (KERN_INFO, "Not loaded.\n");
		RETURN (-ENOSYS);
	}

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	capi_driver = attach_capi_driver (&capi_interface);
	if (NULL == capi_driver) {
		lprintf (KERN_INFO, "Error: Could not attach the driver.\n");
		lprintf (KERN_INFO, "Not loaded.\n");
		driver_exit ();
		RETURN (-EIO);
	} 
#if defined (__fcpci__) || (defined (__fcpnp__) && defined (CONFIG_ISAPNP))
	if (0 != auto_attach ()) {
		lprintf (KERN_INFO, "Not loaded.\n");
		detach_capi_driver (&capi_interface);
		driver_exit ();
		RETURN (-EIO);
	}
#elif defined (__fcclassic__) || defined (__AR7__)
	if (0 != auto_attach ()) {
		lprintf (KERN_INFO, "Not loaded.\n");
		detach_capi_driver (&capi_interface);
		driver_exit ();
		RETURN (-EIO);
	}
#endif  
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
#if defined (__fcpci__)	
	if (0 == (err = pci_module_init (&fcpci_driver))) {
		lprintf(KERN_INFO, "PCI driver registered.\n");
		register_capi_driver (&fritz_capi_driver);
		lprintf(KERN_INFO, "CAPI driver registered.\n");
	}
	return err;
#elif defined (__fcpnp__)
	if (0 == (err = pnp_register_driver (&fcpnp_driver))) {
		lprintf(KERN_INFO, "PnP driver registered.\n");
		register_capi_driver (&fritz_capi_driver);
		lprintf(KERN_INFO, "CAPI driver registered.\n");
	}
	return err;
#elif defined (__fcpcmcia__) || defined (__fcclassic__) || defined(__AR7__)
	register_capi_driver (&fritz_capi_driver);
	lprintf(KERN_INFO, "CAPI driver registered.\n");
	libheap_init (MAX_LIB_HEAP_SIZE);
#if defined (__fcclassic__) || defined(__AR7__)
	return isa_start (io_addr, irq_num);
#endif	
#endif
#endif /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
       	
#if defined(AB_VOIP_HACK)
	if (StartAnalog(0) != 0) {
		detach ();
#ifndef NDEBUG
		if (hallocated() != 0) {
			lprintf (KERN_ERR, "%u bytes leaked.\n", hallocated());
		}
#endif
		RETURN (-EIO);
	}
#endif
	
	libheap_init (MAX_LIB_HEAP_SIZE);
	lprintf (KERN_INFO, "Loaded.\n");
	RETURN (0);

#undef RETURN

} /* fritz_init */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void __exit fritz_exit (void) {

	detach ();
#ifndef NDEBUG
	if (hallocated() != 0) {
		lprintf (KERN_ERR, "%u bytes leaked.\n", hallocated());
	}
#endif
} /* fritz_exit */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
extern int BLK_IC_Init(void (*OnRx)(int, unsigned char *, unsigned int),
                unsigned int(*OnTx)(int, unsigned char **, unsigned int *));
extern void BLK_IC_Deinit(void);

unsigned int   (*AB_TxFunc)(unsigned char **, unsigned int *);
void           (*AB_RxFunc)(unsigned char *, unsigned int);
void           (*AB_RxDTMF)(/*BCHAN,*/ unsigned int);
void           (*AB_HookChange)(/*BCHAN,*/ unsigned int);
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
static unsigned int _IC_TxFunc(int BChan, unsigned char **ppBuffer, unsigned int *pLen) {
    BChan = BChan;
    return AB_TxFunc(ppBuffer, pLen); 
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
static void _IC_RxFunc(int BChan, unsigned char *pBuffer, unsigned int Len) {
    BChan = BChan;
    AB_RxFunc(pBuffer, Len); 
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
int AB_QuickHack_Init(
    unsigned int (*pSendAudio_Callback)(/*BCHAN,*/ unsigned char **, unsigned int *),
    void (*pRecvAudio_Callback)(/*BCHAN,*/ unsigned char *, unsigned int),
    void (*pRecvDTMF_Callback)(/*BCHAN,*/ unsigned int),
    void (*pHookChange_callback)(/*BCHAN,*/ unsigned int)
) {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
    inc_use_count();
#endif
    ResetAnalog();
    if (StartAnalog(0) == 0) {
        AB_TxFunc = pSendAudio_Callback;
        AB_RxFunc = pRecvAudio_Callback;
        AB_RxDTMF = pRecvDTMF_Callback;
        AB_HookChange = pHookChange_callback;
        BLK_IC_Init(_IC_RxFunc, _IC_TxFunc);
        return 0;
    }
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
    dec_use_count();
#endif
    return -1;
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
int AB_QuickHack_Exit(void) {
    ResetAnalog();
    BLK_IC_Deinit();
    AB_RxFunc = NULL;
    AB_TxFunc = NULL;
    AB_RxDTMF = NULL;
    AB_HookChange = NULL;
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
    dec_use_count();
#endif
    return 0;
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
int AB_QuickHack_SetLocalRing(int ring, char *Number) {
    RingSlotAnalog((char)0, (unsigned char)((ring) ? 1 : 0), 0/* (char *)Number */, 0);
    return 0;
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
int AB_QuickHack_SetLocalTon(int Value) {
    SetSlotTonAnalog((char)0, (char)Value, 0/* (char *)Number */, 0);
    return 0;
}
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(AB_VOIP_HACK)
EXPORT_SYMBOL (AB_QuickHack_Init);
EXPORT_SYMBOL (AB_QuickHack_Exit);
EXPORT_SYMBOL (AB_QuickHack_SetLocalRing);
EXPORT_SYMBOL (AB_QuickHack_SetLocalTon);
#endif /*--- #if defined(AB_VOIP_HACK) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
module_init (fritz_init);
module_exit (fritz_exit);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

