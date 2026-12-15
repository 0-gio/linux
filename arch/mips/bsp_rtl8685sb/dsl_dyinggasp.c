/*
 * Copyright 2006, Realtek Semiconductor Corp.
 *
 * 
 * 		
 *
 */
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/mm.h>
#include <linux/errno.h>
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <linux/reboot.h>
#include <linux/types.h>
#include <linux/sched.h>
#include "bspchip.h"
#include <linux/delay.h> 


#define PCRP0                               0xBB804104
#define PCRP1                               0xBB804108
#define PCRP2                               0xBB80410C
#define PCRP3                               0xBB804110
#define PCRP4                               0xBB804114

static int PCIe_CardDisable_PwrOffSequence(void)
{

#if defined(CONFIG_RTL8192CD)
	{
		extern void force_stop_wlan_hw(void);
		force_stop_wlan_hw();
	}
#elif defined (CONFIG_WIRELESS_LAN_MODULE)
    if(wirelessnet_shutdown_loaded())
    {
		wirelessnet_shutdown_hook();
    }
#endif
	return 0;
}

extern int rtl8651_setAsicEthernetPHYReg(unsigned int phyId, unsigned int regId, unsigned int wData);

static irqreturn_t dyinggasp_interrupt(int irq, void *dev_id)
{
	unsigned int i;
	
	printk("Dying Gasp!\n");
	
	/*¸´Î»switch*/
	WRITE_MEM32(PCRP0, 0x027f003f);
	WRITE_MEM32(PCRP1, 0x067f003f);
	WRITE_MEM32(PCRP2, 0x0a7f003f);
	WRITE_MEM32(PCRP3, 0x0e7f003f);
	WRITE_MEM32(PCRP4, 0x127f003f);

	for (i=0; i<5; i++)
		rtl8651_setAsicEthernetPHYReg(i, 0, 0x0800);
		
	PCIe_CardDisable_PwrOffSequence();	

	udelay(1);
	
	#ifdef CONFIG_RTK_VOIP
	do {
		extern void disableVoIP(void);
		disableVoIP();
	} while (0);
	#endif 
	
	/* leave only DSL-MAC,SAR,PTM,SWITCH */
	REG32(BSP_IP_SEL) &= ((1<<31)|(1<<29)|(1<<28)|(1<<1));
	REG32(0xb8000504) = 0x03b00000;
	//REG32(0xb8000308) = 0x036db640;
	REG32(0xb800022c) = 0x0;
	REG32(0xb8000200) = 0x0;
	REG32(0xb8000224) = 0x3;	
	
	emergency_restart();
		
	return IRQ_HANDLED;
}


static int __init dying_gasp_init (void)
{ 
    int rc, irq;
	
	irq = BSP_EXT_DYING_GASP_IRQ;
    rc = request_irq(irq, dyinggasp_interrupt, 0, "dying_gasp", NULL);
    if (rc)
    {
        printk("request_irq %d failed!\n",irq);
        return -1;
    }
    return 0;
}

static int __exit dying_gasp_exit (void)
{   
	free_irq(BSP_EXT_DYING_GASP_IRQ, NULL);
    return 0;
}

module_init(dying_gasp_init);
module_exit(dying_gasp_exit);

