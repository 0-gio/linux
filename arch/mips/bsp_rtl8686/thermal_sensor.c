/*
* ----------------------------------------------------------------
* Copyright Realtek Semiconductor Corporation, 2013  
* All rights reserved.
* 
* Description: luna thermal sensor driver
*
* ---------------------------------------------------------------
*/

//#include <linux/config.h>
#include <linux/string.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/delay.h>
#include <linux/timer.h>
#include "bspchip.h"
#include <rtk/init.h>
#include "common/error.h"
#include "rtk/intr.h"
#include "rtk/irq.h"
#include "led-generic.h"
#include "bspgpio.h"
#include "prom.h"

#define BIT(nr)         (1UL << (nr))

static struct timer_list thermal_timer;
static u32 thermal_interval=1000; 

static void disable_LDO(void)
{
	unsigned int reg_val;
	
	/* Disable WDT */
	REG32(BSP_WDTCTRLR) &= ~BIT(31);
	
	prom_printf("Disable DRAM LDO output\n");
	REG32(0xbb000040) = 0x0001fdc9;
	reg_val = REG32(0xbb000044);
	reg_val &= ~BIT(7);
	REG32(0xbb00003c) = reg_val;
	udelay(1000);
	REG32(0xbb000040) = 0x0003fdc9;	
}
#define GPIO_SET(w, op)  do { \
	gpioConfig(w, GPIO_FUNC_OUTPUT); \
	if (LED_ON==op) gpioClear(w); \
	else gpioSet(w); \
} while (0);
static void on_led(void)
{
	GPIO_SET(26, LED_ON);
	GPIO_SET(28, LED_ON);
	GPIO_SET(35, LED_ON);
	GPIO_SET(36, LED_ON);
}
static void check_thermal(void){
	unsigned int reg_val;
	
	REG32(0xbb000138) = 0x34ad7;
	reg_val = REG32(0xbb00013c);
	udelay(1000);
	reg_val = REG32(0xbb00013c);
	//prom_printf("0xbb00013c=0x%08x\n",REG32(0xbb00013c));
	
	reg_val = reg_val>>16;
	reg_val &= 0x7F; 
	//prom_printf("thermal raw data=0x%08x\n",reg_val);
	
	if(reg_val >= 0x6c)
	{
		on_led();
		disable_LDO();		
	}		
}	

static void __init setup_LDO_output_limit(void)
{
	unsigned int reg_val;

	REG32(0xbb000040) = 0x0001fdca;
	udelay(1000);
	reg_val = REG32(0xbb000044);
	REG32(0xbb00003c) = reg_val & ~BIT(2) & ~BIT(3);
	udelay(1000);
	REG32(0xbb000040) = 0x0003fdca;
	REG32(0xbb000040) = 0x0001fdca;
	udelay(1000);
	reg_val = REG32(0xbb000044);
    prom_printf("0xbb000044=0x%08x\n",reg_val);
		
}

static void __init setup_thermal_detect(void)
{
	unsigned int reg_val;
	
	REG32(0xBB000130) |= BIT(23); //TM_HIGHCMP_EN
	reg_val = REG32(0xBB000130);
	reg_val = reg_val & ~BIT(16) & ~BIT(17) & ~BIT(18) & ~BIT(19) & ~BIT(20) & ~BIT(21) & ~BIT(22); 
	reg_val |= (0x6C << 16);
	REG32(0xBB000130) = reg_val;
	prom_printf("0xbb000130=0x%08x\n",REG32(0xBB000130));
}

static void checkInterrupt(void){
	
	prom_printf("=================================\n");
	prom_printf("INTR_TYPE_THERMAL enter %s\n",__FUNCTION__);
	prom_printf("=================================\n");
	
	prom_printf("0xBB01d010=0x%08x\n",REG32(0xBB01d010));
	
	/* Disable DRAM LDO output */
	disable_LDO();
	
}

static void thermal_periodic_fn(unsigned long arg) {
	
	check_thermal();
	mod_timer(&thermal_timer, jiffies+msecs_to_jiffies(thermal_interval));	
}	

static int __init rtk_ldo_init(void)
{
	
	prom_printf("=================================\n");
	prom_printf("%s\n", __FUNCTION__);
	prom_printf("=================================\n");

	setup_LDO_output_limit();
	setup_thermal_detect();
	
	return 0;
}

static void __exit rtk_ldo_exit (void)
{
}

arch_initcall(rtk_ldo_init);
module_exit(rtk_ldo_exit);

static int __init rtk_ims_init(void)
{
	int ret=0;
		
	prom_printf("=================================\n");
	prom_printf("%s\n", __FUNCTION__);
	prom_printf("=================================\n");
	
	REG32(0xBB01d010) &= ~BIT(14);

	check_thermal();
		
	setup_timer(&thermal_timer, thermal_periodic_fn, NULL);
	mod_timer(&thermal_timer, jiffies+msecs_to_jiffies(thermal_interval));
		
	if((ret = rtk_irq_isr_register(INTR_TYPE_THERMAL, checkInterrupt)) != RT_ERR_OK)
    {
        prom_printf("imr set fail, ret %d\n", ret);
    }

	return 0;
}

static void __exit rtk_ims_exit (void)
{
}

late_initcall(rtk_ims_init);
module_exit(rtk_ims_exit);
