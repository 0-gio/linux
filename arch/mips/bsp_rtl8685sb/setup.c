/*
 * Realtek Semiconductor Corp.
 *
 * bsp/setup.c
 *     bsp interrult initialization and handler code
 *
 * Copyright (C) 2006-2012 Tony Wu (tonywu@realtek.com)
 */
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <linux/delay.h>

#include <asm/prom.h>
#include <asm/addrspace.h>
#include <asm/bootinfo.h>
#include <asm/cacheflush.h>
#include <asm/irq.h>
#include <asm/io.h>

#include <asm/time.h>
#include <asm/reboot.h>

#include "bspchip.h"
#include "bspcpu.h"
#include "bspgpio.h"

#ifdef CONFIG_SDK_FPGA_PLATFORM //FOR FPGA TEST

#include <asm/mips-cm.h>
#include <asm/mips-cpc.h>

#ifndef CONFIG_MIPS_CPC
void __iomem *mips_cpc_base;

#endif
void bsp_cpc_reset(void *info){
	mips_cpc_base = ioremap_nocache(CPC_BASE_ADDR, 0x8000);
	if (!mips_cpc_base)
		return ;

	write_gcr_cl_other(1 << CM_GCR_Cx_OTHER_CORENUM_SHF);
        write_gcr_co_coherence(0x0);
        smp_wmb();
	write_cpc_cl_other(1 << CPC_Cx_OTHER_CORENUM_SHF);
        write_cpc_co_cmd(1);//Clock off
	write_cpc_co_cmd(2);//PWRDown


        /* For Core0 */
        write_gcr_cl_coherence(0x0);
        smp_wmb();
        write_cpc_cl_cmd(4);//Reset
}
#endif

void (* hook_restart_func)(void) = NULL;

void rtk_hook_restart_function(void (*func)(void))
{
	hook_restart_func = func;
	return;
}

__weak void force_stop_wlan_hw(void) {
	printk("%s(%d): empty\n",__func__,__LINE__);
}

extern void PCIE_reset_pin(int *reset);
extern void PCIE1_reset_pin(int *reset);
static void plat_pcie_shutdown(void) {
	__maybe_unused int gpio_rst;

	/* Enable BTM on Lx1/2 to prevent possible system hang */
	REG32(0xb8005240) = 0xf0000000;
	REG32(0xb8005260) = 0xf0000000;

#ifdef CONFIG_USE_PCIE_SLOT_0
	PCIE_reset_pin(&gpio_rst);
	gpioClear(gpio_rst);
#endif
#ifdef CONFIG_USE_PCIE_SLOT_1
	PCIE1_reset_pin(&gpio_rst);
	gpioClear(gpio_rst);
#endif
	mdelay(1);
}

static void bsp_machine_restart(char *command)
{
	if(hook_restart_func != NULL)
	{
		hook_restart_func();
	}

	force_stop_wlan_hw();
	plat_pcie_shutdown();
	printk("System restart.\n");
	
	local_irq_disable();
	__flush_cache_all();
	REG32(BSP_WDTCTRLR) = WDT_E;
	
	while (1)
		;
}

static void bsp_machine_halt(void)
{
	force_stop_wlan_hw();
	plat_pcie_shutdown();
	printk("System halted.\n");
	while(1);
}

#ifdef CONFIG_MIPS_MT_SMTC
extern struct plat_smp_ops bsp_smtc_smp_ops;
#endif

/* callback function */
void __init plat_mem_setup(void)
{

	/* define io/mem region */
	ioport_resource.start = 0x18000000;
	ioport_resource.end = 0x1fffffff;

 	iomem_resource.start = 0x18000000;
 	iomem_resource.end = 0x1fffffff;
	
	/* set reset vectors */
	
        _machine_restart = bsp_machine_restart;
        _machine_halt = bsp_machine_halt;
        pm_power_off = bsp_machine_halt;
	
}

EXPORT_SYMBOL(rtk_hook_restart_function);

