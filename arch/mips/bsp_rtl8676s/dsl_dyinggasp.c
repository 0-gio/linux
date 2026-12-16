/*
 * Copyright 2006, Realtek Semiconductor Corp.
 *
 * arch/rlx/bsp/dsl_dyinggasp.c
 * 		for rtl8676/8676s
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

#ifdef __LINUX_2_6__
	#define IO_TYPE_CAST	(unsigned char *)
#else
	#define IO_TYPE_CAST	(unsigned int)
#endif

#define readb(addr)             inb((unsigned long)(addr))
#define readw(addr)             inw((unsigned long)(addr))
#define readl(addr)             inl((unsigned long)(addr))
#define writeb(val,addr)        outb((val), (unsigned long)(addr))
#define writew(val,addr)        outw((val), (unsigned long)(addr))
#define writel(val,addr)        outl((val), (unsigned long)(addr))

#define PCRP0                               0xBB804104
#define PCRP1                               0xBB804108
#define PCRP2                               0xBB80410C
#define PCRP3                               0xBB804110
#define PCRP4                               0xBB804114

typedef struct DYING_GASP_Device
{
    int irq;
}dying_gasp_device_t;

__IRAM int PCIe_CardDisable_PwrOffSequence(void)
{
	//printk("PCIe_CardDisable_PwrOffSequence.\n");
//#define CONFIG_RTL_92E_SUPPORT
#define FEN_CPUEN BIT(10)
#ifdef CONFIG_SLOT_0_92C
	{
		int poll_cnt = 15;
		writeb(0xff, IO_TYPE_CAST(0xb9000522));
		writel(0, IO_TYPE_CAST(0xb9000840));
		writeb(0, IO_TYPE_CAST(0xb900001f));
		writeb(0x40, IO_TYPE_CAST(0xb9000600));
		writeb(0xe2, IO_TYPE_CAST(0xb9000002));
		writeb(0xe0, IO_TYPE_CAST(0xb9000002));
		writeb(0x20, IO_TYPE_CAST(0xb90001cf));
		while(poll_cnt-- > 0)
		{
			if (((unsigned short) readw(IO_TYPE_CAST(0xb9000002)) & FEN_CPUEN) == 0) // poll 0x003[2] till it's 0
				break;
		}
		writeb(0x51, IO_TYPE_CAST(0xb9000003));
		writeb(0, IO_TYPE_CAST(0xb9000080));
		writel(((unsigned int) readl(IO_TYPE_CAST(0xb900004c)) & 0xfff00000) | 0x88080, IO_TYPE_CAST(0xb900004c));// RTL_W32(LEDCFG, (RTL_R32(LEDCFG) & 0xfff00000) | 0x88080); 
		writeb(0x80, IO_TYPE_CAST(0xb9000028));
		writeb(0x23, IO_TYPE_CAST(0xb9000011));
	}
#endif

#ifdef CONFIG_SLOT_0_88E
	{
		int poll_cnt = 15;
		writeb(0, IO_TYPE_CAST(0xb900001f)); // Turn off RF
		writeb(((unsigned char) readb(IO_TYPE_CAST 0xb9000023)) | BIT(4), IO_TYPE_CAST(0xb9000023)); //LDO Sleep mode
		writeb(((unsigned char) readb(IO_TYPE_CAST 0xb9000005)) | BIT(1), IO_TYPE_CAST(0xb9000005)); //0x04[9] = 1 turn off MAC by HW state machine
		while(poll_cnt-- > 0)
		{
			if (((unsigned char) readb(IO_TYPE_CAST(0xb9000005)) & BIT(1)) == 0) // poll 0x003[2] till it's 0
				break;
		}

		writeb(0, IO_TYPE_CAST(0xb9000006)); // HW turn off
		writeb(0x80, IO_TYPE_CAST(0xb9000005)); 
	}
#endif

#if defined(CONFIG_SLOT_0_8192EE)
	{
		writeb(0, IO_TYPE_CAST(0xb900001f)); // Turn off RF
		writeb(0x0d, IO_TYPE_CAST(0xb900004f));
		writeb(0, IO_TYPE_CAST(0xb9000049));
		writel(((unsigned int) readl(IO_TYPE_CAST 0xb9000044)) | BIT(13), IO_TYPE_CAST(0xb9000044)); // disable sw led 0
		writeb(0x2, IO_TYPE_CAST(0xb9000006)); // HW turn off
		writeb(0x80, IO_TYPE_CAST(0xb9000005)); 

	}
#endif

}

extern int rtl8651_setAsicEthernetPHYReg(unsigned int phyId, unsigned int regId, unsigned int wData);
__IRAM static irqreturn_t dyinggasp_interrupt (void)
{
	unsigned int i;
	
	//关闭SoC的一部分IP
	WRITE_MEM32(0xb8000600, 0x20000000);

	/*复位switch*/
	WRITE_MEM32(PCRP0, 0x027f003f);
	WRITE_MEM32(PCRP1, 0x067f003f);
	WRITE_MEM32(PCRP2, 0x0a7f003f);
	WRITE_MEM32(PCRP3, 0x0e7f003f);
	WRITE_MEM32(PCRP4, 0x127f003f);

	WRITE_MEM32(BSP_IP_SEL, 0x00000261);

	PCIe_CardDisable_PwrOffSequence();
		
	WRITE_MEM32(BSP_IP_SEL, 0x00000001);

	for (i=0; i<5; i++)
		rtl8651_setAsicEthernetPHYReg(i, 0, 0x0800);

	//emergency_restart();
	printk("Dying Gasp!\n");
	
	return IRQ_HANDLED;
}


static int __init dying_gasp_init (void)
{ 
    int rc;
    dying_gasp_device_t *dev;

    dev=(dying_gasp_device_t *)kmalloc(sizeof(dying_gasp_device_t),GFP_KERNEL);
    if(!dev)
    {
        printk(KERN_INFO"kmalloc memory for dying gasp failed!\n");
        return -ENOMEM;
    }
    dev->irq=BSP_PKT_SAR_IRQ;
    rc = request_irq(dev->irq, dyinggasp_interrupt,0, "DYING_GASP", dev);
    if (rc)
    {
        printk("request_irq %d failed!\n",dev->irq);
        kfree(dev);
        return -1;
    }
    return 0;
}

static int __exit dying_gasp_exit (void)
{   
    return 0;
}

module_init(dying_gasp_init);
module_exit(dying_gasp_exit);

