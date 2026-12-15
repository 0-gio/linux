#include <linux/autoconf.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/capi_oslib.h>
#include <asm/mach_avm.h>
#define __CAPI_OSLIB__
#if (CONFIG_FBOX_UBIK2 == 4)
#include <linux/pcmlink_ul.h>
#include <linux/avm_debug.h>
#define ubik2_rx_tasklet_control    pcmlink_tasklet_control
#else/*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
#include <linux/ubik2_interface.h>
#endif/*--- #else ---*//*--- #if (CONFIG_FBOX_UBIK2 == 4) ---*/
#include "../stack/src/basetype.h"
#include "../stack/src/utils/cm.h"
#include "../stack/src/dconsts.h"
#include "svnversion.h"

MODULE_DESCRIPTION("ISDN-Driver");
MODULE_LICENSE("\n(C) Copyright 2007-2009 AVM\n");
/*--------------------------------------------------------------------------------*\
 * Dummy-Array mit Funktionspointern, die beim Linken undefined sind
 * Anders klappt das beim 2.6er nicht (keine group-Bildung möglich ???)
\*--------------------------------------------------------------------------------*/
extern void d2l_ph_data_ind( BCHAN BChan, unsigned char * Buffer, unsigned int Len );
extern unsigned int Block_PCM16to8(unsigned char *dest, signed short *src, unsigned int BufferLen);
extern unsigned int Block_PCM8to16(signed short *dest, unsigned char *src, unsigned int BufferLen);
/*--- extern void CA_PRINTF (char *fmt, ...); ---*/
extern const signed short convpcm_8to16[256];

void *dummyfunc_table[] = {
#if defined(NT_D_CHANNEL)
    d2l_ph_data_ind,
#endif/*--- #if defined(NT_D_CHANNEL) ---*/
/*--- #if defined(CONFIG_FBOX_PLC) ---*/
#if defined(PLC)
    Block_PCM8to16,
    Block_PCM16to8,
    (void *)convpcm_8to16,
#endif/*--- #if defined(CONFIG_FBOX_PLC) ---*/
    NULL
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned	CheckController (unsigned int base, unsigned int * info);

extern BYTE *CAPI_GetProfile(unsigned int);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static lib_callback_t stack_library = {
	cm_start:			&CM_Start,
	cm_init:			&CM_Init,
	cm_activate:			&CM_Activate,
	cm_exit:			&CM_Exit,
	cm_handle_events:		&CM_HandleEvents,
	cm_schedule:			&CM_Schedule,
	cm_timer_irq_control:		&CM_TimerIrqControl,
	cm_register_ca_functions:	(void (*)(functions_p))&CM_RegisterDynamicCAFunctions,
	check_controller:		&CheckController,
    cm_bufsize:        &CM_BufSize,

    cm_getprofile:      &CAPI_GetProfile,

#if defined (CONFIG_FBOX_FAX)
	lib_heap_init:			&heap_init,
	lib_heap_exit:			&heap_exit,
	lib_heap_alloc:			&heap_alloc,
	lib_heap_free:			&heap_free
#else
	lib_heap_init:			NULL,
	lib_heap_exit:			NULL,
	lib_heap_alloc:			NULL,
	lib_heap_free:			NULL
#endif
};        

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int		io_addr		= 0;
static int		irq_num		= 0;
static int		dect_hw		= 0;
static int		dect_on		= 1;
static int		local_ec	= 0;
static int		debug_mode	= 0;
static int		trace_mode	= 0;
int		        patchvalue	= 0;

struct module *this_isdn_module;

module_param (io_addr, int, 0 );
module_param (irq_num, int, 0 );
module_param (dect_hw, int, 0 );
module_param (dect_on, int, 1 );
module_param (local_ec, int, 0 );
module_param (debug_mode, int, 0 );
module_param (trace_mode, int, 0 );
module_param (patchvalue, int, 0 );

MODULE_PARM_DESC (io_addr, "io_addr: I/O address");
MODULE_PARM_DESC (irq_num, "irq_num: IRQ number");
MODULE_PARM_DESC (dect_hw, "dect_hw: DECT_HW_Version");
MODULE_PARM_DESC (dect_on, "dect_on: DECT activation");
MODULE_PARM_DESC (local_ec, "local_ec: 1: echo-canceler 2: dtmf-scanner 3: all");
MODULE_PARM_DESC (debug_mode, "debug mode");
MODULE_PARM_DESC (trace_mode, "trace mode");
MODULE_PARM_DESC (patchvalue, "patchvalue");

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int __init isdn_fbox_init(void) {
    static struct _stack_init_params params;  /*--- static !!! da in avm_stack_attach() nur der Pointer gemerkt! ---*/
    struct _stack_init_params *p_params = NULL;
    p_params = &params;
    this_isdn_module = THIS_MODULE;
    
    if((io_addr != 0) || (irq_num != 0) || (dect_hw != 0) || (local_ec != 0) || (debug_mode != 0) || (trace_mode != 0)) {
        p_params->io_addr = io_addr;
        p_params->irq_num = irq_num;
        p_params->dect_hw = dect_hw;
        p_params->local_ec = local_ec;
        p_params->debug_mode = debug_mode;
        p_params->trace_mode = trace_mode;
    }
    p_params->dect_on = dect_on;

#if CONFIG_FBOX_UBIK2 != 0
	CA_PRINTF("[isdn]svn:%s %s\n", Version, 
                                patchvalue & PATCH_CLIP_BOOST ? "(clipboost)" : "");
    stack_library.cm_ctrl_tasklet = (void *)ubik2_rx_tasklet_control;
#endif/*--- #if CONFIG_FBOX_UBIK2 != 0 ---*/
    stack_library.controllers     = CONFIG_VCTRLS_NUMBER;
#if CONFIG_FBOX_UBIK2 == 5
    {
        extern void delic_tasklet_func (unsigned long data);
        extern void delic_disable_irq( void );
        extern void delic_enable_irq( void );
        static struct _stack_interrupt_library irq_lib; /*--- static !!! in avm_stack_attach() wird nur der Pointer gemerkt! ---*/
        irq_lib.enable_irq   =  delic_enable_irq;
        /*--- irq_lib.disable_irq  =  delic_disable_irq; ---*/
        irq_lib.disable_irq  =  NULL;
        irq_lib.tasklet_func =  delic_tasklet_func;
        return avm_stack_attach(&stack_library, &irq_lib, p_params) ? -ENXIO : 0;
    }
#else
    return avm_stack_attach(&stack_library, NULL, p_params ) ? -ENXIO : 0;
#endif
}

module_init(isdn_fbox_init);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void isdn_fbox_exit(void) {
    avm_stack_detach(&stack_library);
}

module_exit(isdn_fbox_exit);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void _assert (void * exp, void * file, unsigned line) {
	printk(KERN_WARNING "assert (%s) in %s(%u)\n", (char *)exp, (char *)file, line);
} /* _OSassert */

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef NDEBUG
void _info (void * exp, void * file, unsigned line) {
	printk(KERN_INFO "info (%s) in %s(%u)\n", exp, file, line);
} /* _OSinfo */
#endif
