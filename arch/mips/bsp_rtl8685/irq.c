/*
 * Realtek Semiconductor Corp.
 *
 * arch/rlx/rlxocp0/irq.c
 *   Interrupt and exception initialization for RLX OCP Platform
 *
 * Tony Wu (tonywu@realtek.com.tw)
 * Nov. 7, 2006
 */
#include <linux/version.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/sched.h>

#include <asm/irq.h>
#include <asm/irq_cpu.h>
#include <asm/irq_vec.h>
#include <asm/mipsregs.h>

#include "bspchip.h"

#include "bspchip.h"
#include "prom.h"

static void bsp_ictl_irq_mask(struct irq_data *d)
{
	if(d->irq < 32) {
		REG32(BSP_GIMR0_0) &= (~(1 << d->irq));
	}else{
		REG32(BSP_GIMR1_0) &= (~(1 << (d->irq-32)));
	}
}

static void bsp_ictl_irq_unmask(struct irq_data *d)
{
	if(d->irq < 32) {
		REG32(BSP_GIMR0_0) |=  (1 << d->irq);
	}else{
		REG32(BSP_GIMR1_0) |= (1 << (d->irq-32));
	}
}

static struct irq_chip bsp_ictl_irq = {
    .name = "ICTL-RTL8672",
    .irq_ack = bsp_ictl_irq_mask,
    .irq_mask = bsp_ictl_irq_mask,    
    .irq_unmask = bsp_ictl_irq_unmask,
};

/*
 *   RTL8672 Interrupt Scheme (Subject to change)
 *
 *   Source     EXT_INT   IRQ      CPU INT
 *   --------   -------   ------   -------
 *   PTM        31        31       2
 *   LBCTMOs2   30        30       2
 *   LBCTMOs1   29        29       2
 *   PKT        28        28       2
 *   SPI        27        27       2
 *   NIC100     26        26       2
 *   SAR        25        25       2
 *   DMT        24        24       2
 *   TC3        23        23       2
 *   TC2        22        22       2
 *   GDMA       21        21       2
 *   SECURITY   20        20       2
 *   PCM        19        19       2
 *   GPIO_EFGH  17        17       2
 *   GPIO_ABCD  16        16       2
 *   SW         15        15       6
 *   PCI        14        14       5
 *   UART1      13        13       2
 *   UART0      12        12       3
 *   USB_D      11        11       2
 *   USB_H      10        10       4
 *   TC1        9         9        2
 *   TC0        8         8        7
 *   LBCTMOm2   7         7        2
 *   LBCTMOm1   6         6        2
 *   SPEED      5         5        2
 *   LBCTMOs0   4         4        2
 *   LBCTMOm0   3         3        2
 *   OCPTMO     2         2        2
 *   PCIB0TO    0         0        2
 */

void __init bsp_irq_init(void)
{
   int i;

    /* disable ict interrupt */
    REG32(BSP_GIMR0_0) = 0;
    REG32(BSP_GIMR1_0) = 0;

    for (i=0; i < 64; i++) 
        irq_set_chip_and_handler( i, &bsp_ictl_irq, handle_level_irq);	

     /* Enable all interrupt mask of CPU */
    write_c0_status(read_c0_status() | ST0_IM); 	

      /* Set GIMR, IRR */
     REG32(BSP_GIMR0_0) = BSP_TMO_IE | BSP_PERIPHERAL_IE;
     REG32(BSP_GIMR1_0) = BSP_TC0_IE | BSP_UART0_IE;


     REG32(BSP_IRR0_0) = BSP_IRR0_0_SETTING;
     REG32(BSP_IRR1_0) = BSP_IRR1_0_SETTING;
     REG32(BSP_IRR2_0) = BSP_IRR2_0_SETTING;
     REG32(BSP_IRR3_0) = BSP_IRR3_0_SETTING;
     REG32(BSP_IRR4_0) = BSP_IRR4_0_SETTING;
     REG32(BSP_IRR5_0) = BSP_IRR5_0_SETTING;
     REG32(BSP_IRR6_0) = BSP_IRR6_0_SETTING;

}

#define IRQ_LO_BOUND 0
#define IRQ_HI_BOUND 31  
#define TMO_LO 21
#define TMO_HI 31
#define PER_LO 9
#define PER_HI 20

#if defined(CONFIG_RTL8685)
static const char dispatch_table[64] = {
#ifdef NEW_INTERRUPT
	BSP_CUP1_T_CPU0_IRQ,//0
	BSP_CUP0_T_CPU1_IRQ,//1
	BSP_FLSH_IRQ,// 2
	BSP_FFTACC_IRQ,//3
	-1,//4
	-1,//5
	BSP_NFBI_IRQ,//6
	BSP_PCIE_EP_IRQ,//7
	BSP_SWITCH_IRQ,//8
	-1,//9
	-1,//10
	-1,//11
	BSP_PERIPHERAL_IRQ,//12
	BSP_SCHM_IRQ,//13
	BSP_USB_H2_IRQ,//14
	BSP_PCIE0_IRQ,//15
	BSP_PCIE1_IRQ,//16
	BSP_PCM0_IRQ,//17
	BSP_PCM1_IRQ ,//18
	BSP_SECURITY_IRQ ,//19
	BSP_GDMA0_IRQ,//20
	BSP_GDMA1_IRQ,//21
	-1  ,//22
	-1 ,//23
	-1,//24
#ifndef  CONFIG_RTL8685_FPGA
	BSP_MDIO_IRQ,//25
	BSP_SAR_IRQ,//26
#else
	BSP_SAR_IRQ,//25
	-1,//26
#endif
	BSP_GPHY_IRQ,//27
	BSP_XSI_IRQ ,//28
	BSP_SPI_IRQ,//29
	BSP_VOIPACC_IRQ,//30	
	BSP_TMO_IRQ,//31
	-1,//32
	BSP_TC0_DELAY_IRQ,//33
	BSP_TC1_DELAY_IRQ,//34
	BSP_TC2_DELAY_IRQ,//35	
	BSP_TC3_DELAY_IRQ,//36
	BSP_TC4_DELAY_IRQ,//37
	BSP_TC5_DELAY_IRQ,//38
	BSP_WDT_PH1TO_IRQ,//39
	-1,//40
	BSP_GPIO_EFGH_IRQ,//41
	BSP_GPIO_ABCD_IRQ,//42
	BSP_TC0_IRQ,//43
	BSP_TC1_IRQ,//44
	BSP_TC2_IRQ,//45
	BSP_TC3_IRQ,//46
	BSP_TC4_IRQ,//47
	BSP_TC5_IRQ,//48
	BSP_UART0_IRQ,//49	
	BSP_UART1_IRQ,//50
	BSP_UART2_IRQ,//51	
	BSP_UART3_IRQ,//52
	BSP_OCP0_CPU1_ILA_IP_IRQ ,//53
	BSP_OCP1_CPU0_ILA_IP_IRQ ,//54
	BSP_OCPTO0_IRQ,//55
	BSP_OCPTO1_IRQ,//56
	BSP_LBCTMOs0_IRQ,//57
	BSP_LBCTMOs1_IRQ,//58
	BSP_LBCTMOs2_IRQ,//59
	BSP_LBCTMOs3_IRQ, //60
	BSP_LBCTMOm0_IRQ, //61
	BSP_LBCTMOm1_IRQ,//62
	BSP_LBCTMOm2_IRQ,//63	
#else
	BSP_CUP1_T_CPU0_IRQ,//0
	BSP_CUP0_T_CPU1_IRQ,//1
	BSP_UTMD_IRQ,// 2
	BSP_FLSH_IRQ,//3
	BSP_FFTACC_IRQ,//4
	BSP_WDOG_IRQ,//5
	BSP_NFBI_IRQ,//6
	BSP_SATA_IRQ,//7
	BSP_SWITCH_IRQ,//8
	-1,//9
	-1,//10
	-1,//11
	BSP_PERIPHERAL_IRQ,//12
	BSP_USB_H3_IRQ,//13
	BSP_USB_H2_IRQ,//14
	BSP_PCIE0_IRQ,//15
	BSP_PCIE1_IRQ,//16
	BSP_PCM0_IRQ,//17
	BSP_PCM1_IRQ ,//18
	BSP_SECURITY_IRQ ,//19
	BSP_GDMA0_IRQ,//20
	BSP_GDMA1_IRQ,//21
	BSP_DMT_IRQ  ,//22
	BSP_PKT_XTM_IRQ ,//23
	BSP_PKT_GMAC_IRQ,//24
	BSP_SAR_IRQ,//25
	BSP_GMAC_IRQ,//26
	BSP_PKT_IRQ,//27
	BSP_PTM_IRQ ,//28
	BSP_SPI_IRQ,//29
	BSP_VOIPACC_IRQ,//30	
	BSP_TMO_IRQ,//31
	-1,//32
	-1,//33
	-1,//34
	-1,//35	
	-1,//36
	-1,//37
	-1,//38
	-1,//39
	-1,//40
	BSP_GPIO_EFGH_IRQ,//41
	BSP_GPIO_ABCD_IRQ,//42
	BSP_TC0_IRQ,//43
	BSP_TC1_IRQ,//44
	BSP_TC2_IRQ,//45
	BSP_TC3_IRQ,//46
	BSP_TC4_IRQ,//47
	BSP_TC5_IRQ,//48
	BSP_UART0_IRQ,//49	
	BSP_UART1_IRQ,//50
	BSP_UART2_IRQ,//51	
	BSP_UART3_IRQ,//52
	BSP_OCP0_CPU1_ILA_IP_IRQ ,//53
	BSP_OCP1_CPU0_ILA_IP_IRQ ,//54
	BSP_OCPTO0_IRQ,//55
	BSP_OCPTO1_IRQ,//56
	BSP_LBCTMOs0_IRQ,//57
	BSP_LBCTMOs1_IRQ,//58
	BSP_LBCTMOs2_IRQ,//59
	BSP_LBCTMOs3_IRQ, //60
	BSP_LBCTMOm0_IRQ, //61
	BSP_LBCTMOm1_IRQ,//62
	BSP_LBCTMOm2_IRQ,//63	
#endif
};

#else /* CONFIG_RTL8685 */

static const char dispatch_table[64] ={
		-1,//0
		-1,//1
		-1,// 2
		BSP_FFTACC_IRQ,//3
		-1,//4
		-1,//5
		BSP_NFBI_IRQ,//6
		-1,//7
		BSP_SWITCH_IRQ,//8
		-1,//9
		-1,//10
		-1,//11
		BSP_PERIPHERAL_IRQ,//12
		BSP_SCHM_IRQ,//13
		BSP_USB_H2_IRQ,//14
		BSP_PCIE0_IRQ,//15
		-1,//16
		BSP_PCM0_IRQ,//17
		-1,//18
		-1,//19
		BSP_GDMA0_IRQ,//20
		-1,//21
		-1,//22
		BSP_SNAND_ECC_IRQ ,//23
		BSP_SNAND_IRQ,//24
		BSP_MDIO_IRQ,//25
		BSP_SAR_IRQ,//26
		BSP_GPHY_IRQ,//27
		BSP_XSI_IRQ ,//28
		BSP_SPI_IRQ,//29
		BSP_VOIPACC_IRQ,//30	
		BSP_TMO_IRQ,//31
		-1,//32
		BSP_TC0_DELAY_IRQ,//33
		BSP_TC1_DELAY_IRQ,//34
		BSP_TC2_DELAY_IRQ,//35	
		BSP_TC3_DELAY_IRQ,//36
		BSP_TC4_DELAY_IRQ,//37
		BSP_TC5_DELAY_IRQ,//38
		BSP_WDT_PH1TO_IRQ,//39
		-1,//40
		BSP_GPIO_EFGH_IRQ,//41
		BSP_GPIO_ABCD_IRQ,//42
		BSP_TC0_IRQ,//43
		BSP_TC1_IRQ,//44
		BSP_TC2_IRQ,//45
		BSP_TC3_IRQ,//46
		BSP_TC4_IRQ,//47
		BSP_TC5_IRQ,//48
		BSP_UART0_IRQ,//49	
		BSP_UART1_IRQ,//50
		BSP_UART2_IRQ,//51	
		BSP_UART3_IRQ,//52
		BSP_OCP0_CPU1_ILA_IP_IRQ ,//53
		-1 ,//54
		BSP_OCPTO0_IRQ,//55
		-1,//56
		BSP_LBCTMOs0_IRQ,//57
		BSP_LBCTMOs1_IRQ,//58
		BSP_LBCTMOs2_IRQ,//59
		BSP_LBCTMOs3_IRQ, //60
		BSP_LBCTMOm0_IRQ, //61
		BSP_LBCTMOm1_IRQ,//62
		BSP_LBCTMOm2_IRQ,//63	
};
#endif /* CONFIG_RTL8685 */


__IRAM_SYS_MIDDLE void bsp_irq_dispatch(void) {
	static unsigned int extint0_ip;
    static unsigned int extint1_ip;
	unsigned int tmp0, tmp1;
#if defined(CONFIG_RTL8685S) && defined(CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER)
	int timer_irq = 0;
#endif

	extint0_ip |= REG32(BSP_GIMR0_0) & REG32(BSP_GISR0_0);
	extint1_ip |= REG32(BSP_GIMR1_0) & REG32(BSP_GISR1_0);

	for (tmp0 = IRQ_LO_BOUND; tmp0 <= IRQ_HI_BOUND; tmp0++) {
		if (0 == extint0_ip)
			break;

		switch (tmp0) {
		case BSP_PERIPHERAL_IRQ:
			extint0_ip &= ~(1<<BSP_PERIPHERAL_IRQ);
			for(tmp1= PER_LO; tmp1 <= PER_HI; tmp1++) {
				if ((extint1_ip & (1<<tmp1)) && (dispatch_table[tmp1+IRQ_HI_BOUND+1]>0)) {
					extint1_ip &= ~(1<<tmp1);
#if defined(CONFIG_RTL8685S) && defined(CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER)
					if(unlikely((tmp1 + IRQ_HI_BOUND + 1) == BSP_TC5_IRQ))
							timer_irq = 1;
					else
							do_IRQ(dispatch_table[tmp1+IRQ_HI_BOUND+1]);

#else
					do_IRQ(dispatch_table[tmp1+IRQ_HI_BOUND+1]);
#endif
				}
		}
			break;

		case BSP_TMO_IRQ:
			for(tmp1= TMO_LO; tmp1 <= TMO_HI; tmp1++) {				
				if ((extint1_ip & (1<<tmp1)) && (dispatch_table[tmp1+IRQ_HI_BOUND+1]>0)) {
					extint1_ip &= ~(1<<tmp1);
					do_IRQ(dispatch_table[tmp1+IRQ_HI_BOUND+1]);
				}
			}
			break;
			
		default:
			if ((extint0_ip & (1<<tmp0)) && (dispatch_table[tmp0]>=0)) {
				extint0_ip &= ~(1<<tmp0);
				do_IRQ(dispatch_table[tmp0]);				
		}
		}
	}
#if defined(CONFIG_RTL8685S) && defined(CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER)
	// do timer interrupt handler
    if(timer_irq == 1)
        do_IRQ(dispatch_table[BSP_TC5_IRQ]);
#endif

}

/*linux-2.6.19*/
#define rtl8672_disable_irq bsp_ictl_irq_mask
#define rtl8672_enable_irq bsp_ictl_irq_unmask
#define RCR		0x44
#define ACCEPT_BROADCAST	0x08
#define ACCEPT_MYPHYS		0x02


//For ADSL driver refered
static unsigned long activeFlag=1;
void SuspendDevices(void)
{
	if (!test_and_clear_bit(0, &activeFlag))
		return;
}


void ResumeDevices(void)
{
	if (test_and_set_bit(0, &activeFlag))
		return;
}
