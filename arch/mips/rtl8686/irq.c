/*
 * Realtek Semiconductor Corp.
 *
 * bsp/irq.c
 *     platform interrupt init and handler code
 *     using device tree framework
 *
 * Copyright (C) 2006-2015 Tony Wu (tonywu@realtek.com)
 */
#include <linux/irqchip.h>
#include <asm/irq.h>
#include <asm/irq_cpu.h>
#include <asm/irq_vec.h>
#include "bspchip.h"
#include "prom.h"

void __init plat_irq_init(void)
{
	     /* Enable all interrupt mask of CPU */
		write_c0_status(read_c0_status() | ST0_IM); 	

        irqchip_init();
		
}


#define IRQ_LO_BOUND 0
#define IRQ_HI_BOUND 31  
#define TMO_LO 21
#define TMO_HI 31
#define PER_LO 7
#define PER_HI 20

static const char dispatch_table[64] = {
	BSP_CUP1_T_CPU0_IRQ,//0
	BSP_CUP0_T_CPU1_IRQ,//
	BSP_UTMD_IRQ,// 2
	BSP_FLSH_IRQ,//3
	BSP_FFTACC_IRQ,//4
	-1,//5
	BSP_NFBI_IRQ,//6
	BSP_SATA_IRQ,//7
	BSP_SWITCH_IRQ,//8
	-1,//9
	BSP_GPIO1_IRQ,//10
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
	BSP_GMAC1_IRQ,//27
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
	BSP_WDT_PH1TO_IRQ,//39
	-1,//40
#ifdef LUNA_RTL9602C
	BSP_GPIO_EFGH_IRQ,//41
	BSP_GPIO_ABCD_IRQ,//42
#else
	BSP_GPIO_ABCD_IRQ,//41
	BSP_GPIO_EFGH_IRQ,//42
#endif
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
};

#ifdef CONFIG_LUNA_CMU
extern unsigned int cmu_cpu0_sleep_cnt;
#endif /* #ifdef CONFIG_LUNA_CMU */

//__IRAM_SYS_MIDDLE 
asmlinkage void plat_irq_dispatch(void) {
    static unsigned int extint0_ip;
    static unsigned int extint1_ip;
    unsigned int tmp0, tmp1;
	int timer_irq = 0;

#ifdef CONFIG_LUNA_CMU
	cmu_cpu0_sleep_cnt += ((REG32(0xb8000310) >> 24) & 0xFF);
#endif /* #ifdef CONFIG_LUNA_CMU */

        extint0_ip |= REG32(BSP_GIMR0_0) & REG32(BSP_GISR0_0);
        extint1_ip |= REG32(BSP_GIMR1_0) & REG32(BSP_GISR1_0);

        for (tmp0 = IRQ_LO_BOUND; tmp0 <= IRQ_HI_BOUND; tmp0++) {
                if (0 == extint0_ip)
                        break;

                switch (tmp0) {
                case BSP_PERIPHERAL_IRQ:
                        extint0_ip &= ~(1<<BSP_PERIPHERAL_IRQ);
                        for(tmp1= PER_LO; tmp1 <= PER_HI; tmp1++)  {
                                if ((extint1_ip & (1<<tmp1)) && (dispatch_table[tmp1+IRQ_HI_BOUND+1]>0)) {
                                        extint1_ip &= ~(1<<tmp1);
					if(unlikely((tmp1 + IRQ_HI_BOUND + 1) == BSP_TC0_IRQ))
						timer_irq = 1;
					else
                                        	do_IRQ(dispatch_table[tmp1+IRQ_HI_BOUND+1]);                              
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
	// do timer interrupt handler
	if(timer_irq == 1)
		do_IRQ(dispatch_table[BSP_TC0_IRQ]);
}

