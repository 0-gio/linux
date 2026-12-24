/*
 * Realtek Semiconductor Corp.
 *
 * bsp/irq.c
 *     bsp interrupt initialization and handler code
 *
 * Copyright (C) 2006-2012 Tony Wu (tonywu@realtek.com)
 */

#include <linux/init.h>
#include <linux/irq.h>
#include <linux/sched.h>
#include <linux/smp.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/kernel_stat.h>
#include <linux/kernel.h>
#include <linux/random.h>
#include <asm/bitops.h>
#include <asm/bootinfo.h>
#include <asm/io.h>
#include <asm/irq.h>
#include <asm/irq_cpu.h>
#include <asm/mipsregs.h>
#include <asm/gic.h>
#include "bspchip.h"

#ifdef RLE0822_IRQ
/***************************************************
 *  GIC Interrupt External Source
 * ************************************************/
/*
0		CPU2TR1			cpu2tr1 Interrupt
1		CPU1TR2			cpu1tr2 Interrupt
2 		Reserved		N/A
3		FFTACC			FFTACC Interrupt
4		GPHY_P0			GHPY Port 0 Interrupt
5		GPHY_P1			GHPY Port 1 Interrupt
6		NFBI			NFBI Interrupt
7		DYING_GASP 		Dying Gasp Interrupt	
8		SWCORE			Switch Core Interrupt
9		GPHY_P2			GHPY Port 2 Interrupt
10		GPHY_P3			GHPY Port 3 Interrupt
11		USB_H3			USB 3.0 Host Interrupt
12		PERIPHERAL		Peripheral IP Interrupt
13		SCHEM 			Sachem Interrupt
14		USB_H2			USB 2.0 Host Interrupt
15		PCIE0			PCIe 0 Interrupt
16		PCIE1			PCIe 1 Interrupt
17		PCM				PCM Interrupt
18		GDMA0			GDMA0 Interrupt
19		GDMA1 			GDMA1 Interrupt
20		GDMA2 			GDMA1 Interrupt
21		GDMA64			64 Bit GDMA Interrupt
22		IPSEC			IPSEC Interrupt
23		SER_NAND_ECC	Serial NAND ECC Interrupt
24		SER_NAND		Serial NAND Interrupt
25		MST_NFBI		Master NFBI Interrup
26		SAR				SAR IP Interrupt
27		GPHY_P4			GPHY Port 4 Interrupt
28		XSI 			XSI Interrupt
29		SPI 			SPI (for VoIP SLIC) Controller Interrupt
30		VoIPACC			VoIP ACC Interrupt
31		Reserved		N/A
32		WDT_PH1TO		Watch Dog Phase 1 Timeout Interrupt
33		Reserved 		N/A
34		GPIO_EFGH		GPIO_EFGH Interrupt
35		GPIO_ABCD		GPIO_ABCD Interrupt
36		TC0				Timer/Counter #0 Interrupt 
37		TC1				Timer/Counter #1 Interrupt 
38		TC2				Timer/Counter #2 Interrupt 
39		TC3				Timer/Counter #3 Interrupt 
40		TC4				Timer/Counter #4 Interrupt 
41		TC5				Timer/Counter #5 Interrupt
42		UART0			UART0 Interrupt 
43		UART1			UART1 Interrupt 
44		CPU3_STATUS		MIPS IA Core1 VPE1 Interrupt Pending
45		CPU2_STATUS		MIPS IA Core1 VPE0 Interrupt Pending
46		CPU1_STATUS		MIPS IA Core0 VPE1 Interrupt Pending
47		CPU0_STATUS		MIPS IA Core0 VPE0 Interrupt Pending
48		5281_STATUS		RX5281 Interrupt Pending
49		LBCTMOs 		LBC Timeout Slave 0-3 Interrupt
50		LBCTMOm			LBC Timeout Master 0-3 Interrupt
51		OCP0_CPU_ILA	OCP0_CPU Illegal Address Interrupt
52		OCP1_CPU_ILA	OCP1_CPU Illegal Address Interrupt
53		OCP_TO0 		OCP Bus Timeout 0 Interrupt
54		OCP_TO1 		OCP Bus Timeout 1 Interrupt
55		MIPS_IPI		Reserved For MIPS IPI
56		MIPS_IPI		Reserved For MIPS IPI
57		MIPS_IPI		Reserved For MIPS IPI
58		MIPS_IPI		Reserved For MIPS IPI
59		MIPS_IPI		Reserved For MIPS IPI
60		MIPS_IPI		Reserved For MIPS IPI
61		MIPS_IPI		Reserved For MIPS IPI
62		MIPS_IPI		Reserved For MIPS IPI
63		MIPS_IPI		Reserved For MIPS IPI
*/

/*
 * RLE0822 Interrupt Scheme
 *   GIC_FLAG_TRANSPARENT : The GIS MASK is set,(IRQ ENABLE)
 *   Source     EXT_INT   IRQ      PIC Out  GIC_Out     CPU_CAUSE
 *                                 (GIC IN)
 *   --------   -------   ------   ------- ------------   -------- 
 *  VPE Num --- VPE's IP2~IP7 ---  Interrupt Polarity --- Trigger Type -- FLAG
********************************************************************************/

#define GIC_CPU_NMI GIC_MAP_TO_NMI_MSK
#define X GIC_UNUSED
static struct gic_intr_map bsp_gic_intr_map[GIC_NUM_INTRS] = {
	/* EXT_INT 0~9 */
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU2TR1
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU1TR2
	{ X,		X,				X,				X,				0 },	//Reserved
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL, 	0 },	//FFTACC
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//GPHY_P0
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//GPHY_P1
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//NFBI
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//DYING_GASP
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//SWCORE
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//GPHY_P2
	/* EXT_INT 10~19 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//GPHY_P3
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//USB_H3
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//PERIPHERAL
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//SCHEM
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//USB_H2
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },  	//PCIE0
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//PCIE1
	{ X,		X,				X,				X,				0 },	//Reserved	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//PCM
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GDMA0
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GDMA1
	/* EXT_INT 20~29 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GDMA2
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GDMA64
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//IPSEC
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//SER_NAND_ECC
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//SER_NAND
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//MST_NFBI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//SAR
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GPHY_P4
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//XSI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//SPI
	/* EXT_INT 30~39 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//VoIPACC
	{ X,		X,				X,				X,				0 },	//Reserved
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//WDT_PH1TO
	{ X,		X,				X,				X,				0 },	//Reserved
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	//GPIO_EFGH
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//GPIO_ABCD
#ifdef CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 36, Timer0 */
	{ 1,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 37, Timer1 */	
	{ 2,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 38, Timer2 */
	{ 3,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 39, Timer3 */	
#else
	{ 0,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 36, Timer0 */
	{ 1,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 37, Timer1 */	
	{ 2,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 38, Timer2 */
	{ 3,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 39, Timer3 */	
#endif
	/* EXT_INT 40~49 */	
	{ X,		X,				X,				X,				0 },	/* IRQ 40, Timer4 */
	{ X,		X,				X,				X,				0 },	/* IRQ 41, Timer5 */
	{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 42, UART0 */
	{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT },	/* IRQ 43, UART1 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU3_STATUS
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU2_STATUS		
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU1_STATUS
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//CPU0_STATUS
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//5281_STATUS
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//LBCTMOs
	/* EXT_INT 50~59 */	
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//LBCTMOm
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//OCP0_CPU_ILA
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//OCP1_CPU_ILA
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//OCP_TO0
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//OCP_TO1
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI	
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	/* EXT_INT 60~63 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	//MIPS_IPI	
};
#else
/***************************************************
 *  GIC Interrupt External Source
 * ************************************************/
/*
0		CPU2TR1			cpu2tr1 Interrupt
1		CPU1TR2			cpu1tr2 Interrupt
2 		Reserved		N/A
3		FFTACC			FFTACC Interrupt
4-6		Reserved		N/A
7		DYING_GASP 		Dying Gasp Interrupt	
8		SWCORE			Switch Core Interrupt
9-11	Reserved		N/A
12		PERIPHERAL		Peripheral IP Interrupt
13		SCHEM 			Sachem Interrupt
14		USB_H2			USB 2.0 Host Interrupt
15		PCIE0			PCIe 0 Interrupt
16		PCIE1			PCIe 1 Interrupt
17		PCM				PCM Interrupt
18		GDMA0			GDMA0 Interrupt
19		GDMA1 			GDMA1 Interrupt
20		GDMA2 			GDMA1 Interrupt
21-22	Reserved		N/A
23		SER_NAND_ECC	Serial NAND ECC Interrupt
24		SER_NAND		Serial NAND Interrupt
25		MST_NFBI		Master NFBI Interrup
26		SAR				SAR IP Interrupt
27		GPHY			GPHY Interrupt
28		XSI 			XSI Interrupt
29		SPI 			SPI (for VoIP SLIC) Controller Interrupt
30		VoIPACC			VoIP ACC Interrupt
31		Reserved		N/A
32		TC0_DELAY		Delayed Interrupt with Timer/Counter 0
33		TC1_DELAY		Delayed Interrupt with Timer/Counter 1
34		TC2_DELAY		Delayed Interrupt with Timer/Counter 2
35		TC3_DELAY		Delayed Interrupt with Timer/Counter 3
36		TC4_DELAY		Delayed Interrupt with Timer/Counter 4
37		TC5_DELAY		Delayed Interrupt with Timer/Counter 5
38		WDT_PH1TO		Watch Dog Phase 1 Timeout Interrupt
39		Reserved		N/A
40		GPIO_ABCD		GPIO_ABCD Interrupt
41		GPIO_EFGH		GPIO_EFGH Interrupt
42		TC0				Timer/Counter #0 Interrupt 
43		TC1				Timer/Counter #1 Interrupt 
44		TC2				Timer/Counter #2 Interrupt 
45		TC3				Timer/Counter #3 Interrupt 
46		TC4				Timer/Counter #4 Interrupt 
47		TC5				Timer/Counter #5 Interrupt 
48		UART0			UART0 Interrupt 
49		UART1			UART1 Interrupt 
50		UART2			UART2 Interrupt 
51		UART3 			UART3 Interrupt
52		Reserved		N/A
53		LBCTMOs0 		LBC Timeout Slave 0 Interrupt
54		LBCTMOs1 		LBC Timeout Slave 1 Interrupt
55		LBCTMOs2 		LBC Timeout Slave 2 Interrupt
56		LBCTMOs3 		LBC Timeout Slave 3 Interrupt
57		LBCTMOm0 		LBC Timeout Master 0 Interrupt
58		LBCTMOm1 		LBC Timeout Master 1 Interrupt
59		LBCTMOm2 		LBC Timeout Master 2 Interrupt
60		OCP0_CPU_ILA	OCP0_CPU Illegal Address Interrupt
61		OCP1_CPU_ILA	OCP1_CPU Illegal Address Interrupt
62		OCP_TO0 		OCP Bus Timeout 0 Interrupt
63		OCP_TO1 		OCP Bus Timeout 1 Interrupt
*/

/*
 * RLE0797 Interrupt Scheme
 *   GIC_FLAG_TRANSPARENT : The GIS MASK is set,(IRQ ENABLE)
 *   Source     EXT_INT   IRQ      PIC Out  GIC_Out     CPU_CAUSE
 *                                 (GIC IN)
 *   --------   -------   ------   ------- ------------   -------- 
 *  VPE Num --- VPE's IP2~IP7 ---  Interrupt Polarity --- Trigger Type -- FLAG
********************************************************************************/
#define GIC_CPU_NMI GIC_MAP_TO_NMI_MSK
#define X GIC_UNUSED
static struct gic_intr_map bsp_gic_intr_map[GIC_NUM_INTRS] = {
/* EXT_INT 0~9 */
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ X,		X,		X,		X,		0 },
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL, 	0 },
	{ X,		X,		X,		X,		0 },
	{ X,		X,		X,		X,		0 },
	{ X,		X,		X,		X,		0 },
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0, 	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ X,		X,		X,		X,		0 },
	/* EXT_INT 10~19 */
	{ X,		X,		X,		X,		0 },
	{ X,		X,		X,		X,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },  
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	/* EXT_INT 20~29 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ X,		X,		X,		X,		0 },
	{ X,		X,		X,		X,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 	
	/* EXT_INT 30~39 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ X,		X,		X,		X,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 
	{ X,		X,		X,		X,		0 }, 	
	/* EXT_INT 40~49 */	
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 				/* IRQ 40, GPIO_ABCD */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 }, 				/* IRQ 41, GPIO_EFGH*/
	{ 0,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 42, Timer0 */
	{ 1,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 43, Timer1 */	
	{ 2,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 44, Timer2 */
	{ 3,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 45, Timer3 */
	{ X,		X,		X,		X,		0 }, //	{ 0,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 46, Timer4 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },//{ X,		X,		X,		X,		0 }, //	{ 0,	GIC_CPU_INT5,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 47, Timer5 */
		
	{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 48, UART0 */
	{ X,		X,		X,		X,		0 }, //{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 49, UART1 */
	/* EXT_INT 50~59 */	
	{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 50, UART2 */
	{ 0,	GIC_CPU_INT0,	GIC_POL_POS,	GIC_TRIG_LEVEL,		GIC_FLAG_TRANSPARENT }, /* IRQ 51, UART3 */
	{ X,		X,		X,		X,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	/* EXT_INT 60~63 */
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },
	{ 0,	GIC_CPU_INT1,	GIC_POL_POS,	GIC_TRIG_LEVEL,		0 },	
};
#endif

#undef X

//DECLARE_BITMAP(bsp_ints1, GIC_NUM_INTRS);
DECLARE_BITMAP(bsp_ints2, GIC_NUM_INTRS);
DECLARE_BITMAP(bsp_ints3, GIC_NUM_INTRS);
DECLARE_BITMAP(bsp_ints4, GIC_NUM_INTRS);

static void __init fill_bsp_int_map(void){
#ifdef RLE0822_IRQ
  /* IP2 */
  bitmap_set(bsp_ints2, 42, 2);
 
  /* IP3 */  
  bitmap_set(bsp_ints3, 0, 2);
  bitmap_set(bsp_ints3, 3, 28);
  bitmap_set(bsp_ints3, 32, 1);
  bitmap_set(bsp_ints3, 34, 2);
#ifdef CONFIG_RTK_VOIP_RTL8685G_HIGH_RESOLUTION_TIMER  
  bitmap_set(bsp_ints3, 38, 1);
#endif
  bitmap_set(bsp_ints3, 44, 20);
#else 
  /* IP2 */
  bitmap_set(bsp_ints2, 48, 4);

  /* IP3 */  
  bitmap_set(bsp_ints3, 0, 2);
  bitmap_set(bsp_ints3, 3, 1);
  bitmap_set(bsp_ints3, 7, 2);
  bitmap_set(bsp_ints3, 12, 9);
  bitmap_set(bsp_ints3, 23, 8);
  bitmap_set(bsp_ints3, 32, 7);
  bitmap_set(bsp_ints3, 40, 2);
  bitmap_set(bsp_ints3, 53, 11);
#endif  
}

static inline void bsp_get_gic_int_mask(unsigned long *map){
    unsigned long irq;
	DECLARE_BITMAP(pending, GIC_NUM_INTRS);
	gic_get_int_mask(pending, map);
	irq = find_first_bit(pending, GIC_NUM_INTRS);
	if (irq < GIC_NUM_INTRS) 
		do_IRQ(MIPS_GIC_IRQ_BASE + irq);
}

/****************************************************
 * IPI
 * *************************************************/
#ifdef CONFIG_SMP
DECLARE_BITMAP(ipi_ints, GIC_NUM_INTRS);
static inline void bsp_ipi_irqdispatch(void)
{
	unsigned long irq;
	DECLARE_BITMAP(pending, GIC_NUM_INTRS);

	gic_get_int_mask(pending, ipi_ints);

	irq = find_first_bit(pending, GIC_NUM_INTRS);

	while (irq < GIC_NUM_INTRS) {
		do_IRQ(MIPS_GIC_IRQ_BASE + irq);

		irq = find_next_bit(pending, GIC_NUM_INTRS, irq + 1);
	}

}

static void __init fill_ipi_map1(int baseintr, int cpu, int cpupin)
{
	int intr = baseintr + cpu;
	bsp_gic_intr_map[intr].cpunum = cpu;
	bsp_gic_intr_map[intr].pin = cpupin;
	bsp_gic_intr_map[intr].polarity = GIC_POL_POS;
	bsp_gic_intr_map[intr].trigtype = GIC_TRIG_EDGE;
	bsp_gic_intr_map[intr].flags = 0;
        //ipi_map[cpu] |= (1 << (cpupin + 2));
	bitmap_set(ipi_ints, intr, 1);
}

static void __init fill_ipi_map(void)
{
	int cpu;
	for (cpu = 0; cpu < nr_cpu_ids; cpu++) {
		fill_ipi_map1(GIC_IPI_RESCHED_BASE, cpu, GIC_CPU_INT3);
		fill_ipi_map1(GIC_IPI_CALL_BASE, cpu, GIC_CPU_INT4);
	}
}
#endif

/**************************************************
 * Dynamically  to setup by per-vpe(vpe1,,,vpe7)
 * We can not know cpu to vpe map on boot time
**************************************************/
/* TODO */
/**************************************************
 * call gic_init of arch/mips/irq_gic.c on VPE0
 * at boottime
**************************************************/
void __init init_gic(void){
#ifdef CONFIG_SMP
	fill_ipi_map();
#endif
	fill_bsp_int_map();
	gic_init(GIC_BASE_ADDR, GIC_ADDRSPACE_SZ, bsp_gic_intr_map);

}
/******************************************************
 * GIC disable routing local timer and perf intterrupt
 * ****************************************************/
void vpe_local_disable(void)
{
	unsigned int vpe_ctl;
	
	/* Are Interrupts locally routable? */
	GICREAD(GIC_REG(VPE_LOCAL, GIC_VPE_CTL), vpe_ctl);
	if (vpe_ctl & GIC_VPE_CTL_TIMER_RTBL_MSK)
			GICWRITE(GIC_REG(VPE_LOCAL, GIC_VPE_TIMER_MAP), 0);

	if (vpe_ctl & GIC_VPE_CTL_PERFCNT_RTBL_MSK)
			GICWRITE(GIC_REG(VPE_LOCAL, GIC_VPE_PERFCTR_MAP), 0);

}


/***************************************************
 * rtl_gic_irqdispatch will call gic_get_int to get 
 * which interrupt pending on gic pending register.
 * It will return the from 0~32 or more(by interrupts
 * sources). So the small irq num has high priority.
 * 
 ***************************************************/
static inline void rtl_gic_irqdispatch(void)
{
	int irq;

	irq = gic_get_int();
	if (irq < 0)
		return;	 /* interrupt has already been cleared */

	do_IRQ(irq);
}
/***************************************************
 * If CCONFIG_SMP, We use the GIC to implement IPI
 * 
 ***************************************************/
#ifdef CONFIG_SMP
static irqreturn_t ipi_resched_interrupt(int irq, void *dev_id)
{
	/*From linux-3.x add this function */
	scheduler_ipi();
	return IRQ_HANDLED;
}

static irqreturn_t ipi_call_interrupt(int irq, void *dev_id)
{
	smp_call_function_interrupt();
	return IRQ_HANDLED;
}

static struct irqaction irq_resched = {
	.handler	= ipi_resched_interrupt,
	.flags		= IRQF_PERCPU,
	.name		= "IPI_resched"
};

static struct irqaction irq_call = {
	.handler	= ipi_call_interrupt,
	.flags		= IRQF_PERCPU,
	.name		= "IPI_call"
};
static void __init arch_init_ipiirq(int irq, struct irqaction *action)
{
	setup_irq(irq, action);
	irq_set_handler(irq, handle_percpu_irq);
}


#endif

#ifdef CONFIG_CPU_MIPSR2_IRQ_VI
/************************************
 * Vector0 & vector1 are for SW0/W1
************************************/
/* Vector2 */
void bsp_ictl_irq_dispatch_v2(void)
{	
	bsp_get_gic_int_mask(bsp_ints2);
}

/* Vector3*/
void bsp_ictl_irq_dispatch_v3(void)
{	
	bsp_get_gic_int_mask(bsp_ints3);
}
/* Vector4 */
void bsp_ictl_irq_dispatch_v4(void)
{	
    bsp_get_gic_int_mask(bsp_ints4);
}

/**************************************************
 * Vector5,6
 * IPI
 * IPI interrupts are installed at the end of gic_intr_map
 * shown as follows:
 *
 * cpu0		resched		GIC_NUM_INTRS - NR_CPUS * 2
 * cpu1		resched
 * cpu2		resched
 * cpu3		resched
 * cpu0		call		GIC_NUM_INTRS - NR_CPUS
 * cpu1		call
 * cpu2		call
 * cpu3		call
 *************************************************/
#ifdef CONFIG_SMP
/* Vector5 */
void bsp_ictl_irq_dispatch_v5(void)
{	
	bsp_ipi_irqdispatch();
}
/* Vector6 */
void bsp_ictl_irq_dispatch_v6(void)
{	
	bsp_ipi_irqdispatch();
}
#endif
/**************************************************
 * Vector7
 * Timer
 *************************************************/

#ifdef CONFIG_CEVT_EXT
void bsp_ictl_irq_dispatch_timer(void)
{	
#ifdef CONFIG_SMP
  int cpu = smp_processor_id();
  //RLE0797 FPGA
  do_IRQ(BSP_EXT_TC0_IRQ + cpu );	
#else
  do_IRQ(BSP_EXT_TC0_IRQ);	
#endif

}
#endif

/**************************************************************************************
 * CPU_MIPSR2_IRQ_VI only support 8 vectored interrupt 
 * corresponded  with IP0 ~ IP7 
 * Vector 0 for IP0(SW0)
 * Vector 1 for IP1(SW1)
 * 
 * 
 * 
 * Vector 5 for IP5  ---> IPI resched
 * Vector 6 for IP6  ---> IPI call
 * Vector 7 for IP7  ---> External Timer(CEVT_EXT),(MIPS Default, used by CEVT_R4K)
 *************************************************************************************/
static void __init  bsp_setup_vi(void){
/* IP2,  UART */
	set_vi_handler(2, bsp_ictl_irq_dispatch_v2);
/*IP3 */
	set_vi_handler(3, bsp_ictl_irq_dispatch_v3);
/*IP4 */
	set_vi_handler(4, bsp_ictl_irq_dispatch_v4);
#ifdef CONFIG_SMP
/* This is for LINUX SMP Inter-Processor Interrupts */
/*IP5,  IPI, Vector 5 */
	set_vi_handler(5, bsp_ictl_irq_dispatch_v5);
/*IP6,  IPI, Vector 6 */
	set_vi_handler(6, bsp_ictl_irq_dispatch_v6);
#endif
	
#ifdef CONFIG_CEVT_EXT	
	set_vi_handler(7, bsp_ictl_irq_dispatch_timer);         /*IP7,  Timer, Vector 7 */
#endif

			
}
#else  /* Not define CONFIG_CPU_MIPSR2_IRQ_VI */
void bsp_irq_dispatch(void)
{
	unsigned int pending;	
	pending = read_c0_cause() & read_c0_status() & ST0_IM;	

	if (pending & CAUSEF_IP6)		
		do_IRQ(6);	
	else if (pending & CAUSEF_IP5)		
		do_IRQ(5);	
	else if (pending & CAUSEF_IP4)		
		do_IRQ(4);	
	else if (pending & CAUSEF_IP3)		
		do_IRQ(3);	
	else if (pending & CAUSEF_IP2)		
		do_IRQ(2);	else		
		spurious_interrupt();

}
#endif
#if 0
static void __init bsp_ictl00_irq_set(int irq){
  
           irq_set_chip(irq, &bsp_ictl_irq);
	   irq_set_handler(irq, handle_level_irq);
}

static void __init bsp_ictl01_irq_set(int irq){
  
           irq_set_chip(irq, &bsp_ictl01_irq);
	   irq_set_handler(irq, handle_level_irq);
}
#endif
static void __init bsp_irq_init(void)
{
#ifdef CONFIG_SMP
   int i;
#endif
#if 0

   /* Initialize for IRQ: 0~31 */
#ifndef CONFIG_CEVT_R4K
 bsp_ictl00_irq_set(BSP_TC0_EXT_IRQ);
 bsp_ictl00_irq_set(BSP_TC1_EXT_IRQ);
 bsp_ictl01_irq_set(BSP_TC2_EXT_IRQ);
 bsp_ictl01_irq_set(BSP_TC3_EXT_IRQ);
#endif
   for (i = 12; i < 32; i++) {  

           irq_set_chip(i, &bsp_ictl_irq);
	   irq_set_handler(i, handle_level_irq);
   }
#endif
   
#ifdef CONFIG_CEVT_EXT
    vpe_local_disable();
/* Do not disable count, because linux-3.x will use count vaule do somethime.TODO Why and where */
   /* Disable internal Count register */
   //   write_c0_cause(read_c0_cause() | (1 << 27));

   /* Clear internal timer interrupt */
   write_c0_compare(0);
   
#endif
   /* Enable all interrupt mask of CPU */
    change_c0_status(ST0_IM, STATUSF_IP2 | STATUSF_IP3 |  STATUSF_IP4 |
				STATUSF_IP5 | STATUSF_IP6 | STATUSF_IP7 );

#if 0
/****************************************
 * TODO: remove PIC in next FPGA Version
 ****************************************/    
   /* Set GIMR, IRR */
   /* Timer for Global Interrupt Mask Register*/
      
   REG32(GIMR) = UART0_IE | TC0_IE|TC1_IE | TC2_IE|TC3_IE;

   REG32(IRR0) = IRR0_SETTING;  /* UART 0 */
   REG32(IRR1) = IRR1_SETTING;
   REG32(IRR2) = IRR2_SETTING;
   REG32(IRR3) = IRR3_SETTING;

   /* Set GIMR1, IRR1 */
   REG32(GIMR1) =  0;
   REG32(IRR1_0) = IRR1_0_SETTING;
   REG32(IRR1_1) = IRR1_1_SETTING;
   REG32(IRR1_2) = IRR1_2_SETTING; /* Time1, time2,timer3 */ 
   REG32(IRR1_3) = IRR1_3_SETTING; /* Timer 0 */

#endif
   
#ifdef CONFIG_SMP
/* GIC is mandatory */
   for (i = 0; i < nr_cpu_ids; i++) {
	arch_init_ipiirq(MIPS_GIC_IRQ_BASE +
					GIC_IPI_RESCHED(i), &irq_resched);
	arch_init_ipiirq(MIPS_GIC_IRQ_BASE +
					 GIC_IPI_CALL(i), &irq_call);
  }
#endif
}

void __init plat_irq_init(void)
{
#ifdef CONFIG_CEVT_R4K
	mips_cpu_irq_init();
#endif
#ifdef CONFIG_CPU_MIPSR2_IRQ_VI
 	bsp_setup_vi();
#endif	

	/* Initialize GIC before PIC */
	init_gic();

	/* initialize IRQ action handlers */
	bsp_irq_init();
}

//For ADSL driver refered
atomic_t activeFlag=ATOMIC_INIT(1);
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
