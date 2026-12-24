/*
 * Realtek Semiconductor Corp.
 *
 * bsp/bspchip.h:
 *     bsp chip address and IRQ mapping file
 *
 * Copyright (C) 2006-2012 Tony Wu (tonywu@realtek.com)
 */

#ifndef _BSPCHIP_H_
#define _BSPCHIP_H_

#include <asm/gic.h>
#include <asm/mips-cm.h>
BUILD_CM_RW(control,		MIPS_CM_GCB_OFS + 0x10)
#define CM_SYNCCTL  (1<<16)

#define PROM_DEBUG      0

//#define CONFIG_SDK_FPGA_PLATFORM
#ifdef CONFIG_SDK_FPGA_PLATFORM
#define MHZ             25
#else
#define MHZ             200
#endif
#define SYSCLK          MHZ * 1000 * 1000

#define BAUDRATE        115200  /* ex. 19200 or 38400 or 57600 or 115200 */                                /* For Early Debug */

#ifdef CONFIG_RTL8685SB
#include "bspchip_8685sb.h"
#else
#error ERROR_PLATFORM
#endif

#define IS_RTL9602C		0

/*
 * Register access macro
 */
#ifndef REG32
#define REG32(reg)		(*(volatile unsigned int   *)(reg))
#endif

#define REG16(reg)		(*(volatile unsigned short *)(reg))
#define REG08(reg)		(*(volatile unsigned char  *)(reg))
#define REG8(reg)    (*(volatile unsigned char *)((unsigned int)reg))

#define WRITE_MEM32(addr, val)   (*(volatile unsigned int *)   (addr)) = (val)
#define READ_MEM32(addr)         (*(volatile unsigned int *)   (addr))
#define WRITE_MEM16(addr, val)   (*(volatile unsigned short *) (addr)) = (val)
#define READ_MEM16(addr)         (*(volatile unsigned short *) (addr))
#define WRITE_MEM8(addr, val)    (*(volatile unsigned char *)  (addr)) = (val)
#define READ_MEM8(addr)          (*(volatile unsigned char *)  (addr))

#define PADDR(addr)  ((addr) & 0x1FFFFFFF)

#define SZ_256K			0x00040000

/*
 * SPRAM
 */
#define BSP_ISPRAM_BASE		0x0
#define BSP_DSPRAM_BASE		0x0

#define RLE0822_IRQ
#ifdef RLE0822_IRQ
/************************************************************************
* GIC External IRQ Source Num  
* Physical layout
************************************************************************/
#define GIC_EXT_CPU2TR1     	0
#define GIC_EXT_CPU1TR2     	1
#define GIC_EXT_RSV2        	2
#define GIC_EXT_FFTACC      	3
#define GIC_EXT_GPHY_P0        	4
#define GIC_EXT_GPHY_P1        	5
#define GIC_EXT_NFBI      		6
#define GIC_EXT_DYING_GASP  	7
#define GIC_EXT_SWCORE    		8
#define GIC_EXT_GPHY_P2    		9
#define GIC_EXT_GPHY_P3       	10
#define GIC_EXT_USB_H3     		11
#define GIC_EXT_PERIPHERAL  	12
#define GIC_EXT_SCHEM       	13
#define GIC_EXT_USB_H2      	14
#define GIC_EXT_PCIE0      		15
#define GIC_EXT_PCIE1       	16
#define GIC_EXT_PCM       		17
#define GIC_EXT_GDMA0       	18
#define GIC_EXT_GDMA1       	19
#define GIC_EXT_GDMA2       	20
#define GIC_EXT_GDMA64       	21
#define GIC_EXT_IPSEC    		22
#define GIC_EXT_SER_NAND_ECC 	23
#define GIC_EXT_SER_NAND 		24
#define GIC_EXT_MST_NFBI		25
#define GIC_EXT_SAR				26
#define GIC_EXT_GPHY_P4       	27
#define GIC_EXT_XSI				28
#define	GIC_EXT_SPI				29
#define GIC_EXT_VOIPACC     	30
#define GIC_EXT_RSV31       	31
#define GIC_EXT_WDT_PH1TO       32
#define GIC_EXT_RSV33	 	    33
#define GIC_EXT_GPIO_EFGH       34
#define GIC_EXT_GPIO_ABCD       35
#define GIC_EXT_TC0      		36
#define GIC_EXT_TC1       		37
#define GIC_EXT_TC2				38
#define GIC_EXT_TC3				39
#define GIC_EXT_TC4   			40
#define GIC_EXT_TC5   			41
#define GIC_EXT_UART0         	42
#define GIC_EXT_UART1         	43
#define GIC_EXT_CPU3_STATUS 	44
#define GIC_EXT_CPU2_STATUS 	45
#define GIC_EXT_CPU1_STATUS 	46
#define GIC_EXT_CPU0_STATUS 	47
#define GIC_EXT_5281_STATUS		48
#define GIC_EXT_LBCTMOS 		49
#define GIC_EXT_LBCTMOM			50
#define GIC_EXT_OCP0_CPU_ILA 	51
#define GIC_EXT_OCP1_CPU_ILA	52
#define GIC_EXT_OCP_TO0 		53
#define GIC_EXT_OCP_TO1 		54
/*55~63 are for MIPS IPI*/

/************************************************************************
* BSP External IRQ Num  
* ADD IRQ BASE Num
***********************************************************************/
#define BSP_EXT_CPU2TR1_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU2TR1 		)
#define BSP_EXT_CPU1TR2_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU1TR2 		)
#define BSP_EXT_RSV2_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV2 			)
#define BSP_EXT_FFTACC_IRQ      	( MIPS_GIC_IRQ_BASE + GIC_EXT_FFTACC 		)
#define BSP_EXT_GPHY_P0_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY_P0 		)
#define BSP_EXT_GPHY_P1_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY_P1 		)
#define BSP_EXT_NFBI_IRQ   			( MIPS_GIC_IRQ_BASE + GIC_EXT_NFBI 			)
#define BSP_EXT_DYING_GASP_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_DYING_GASP 	)
#define BSP_EXT_SWCORE_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_SWCORE 		)
#define BSP_EXT_GPHY_P2_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY_P2 		)
#define BSP_EXT_GPHY_P3_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY_P3 		)
#define BSP_EXT_USB_H3_IRQ     		( MIPS_GIC_IRQ_BASE + GIC_EXT_USB_H3 		)
#define BSP_EXT_PERIPHERAL_IRQ  	( MIPS_GIC_IRQ_BASE + GIC_EXT_PERIPHERAL 	)
#define BSP_EXT_SCHEM_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_SCHEM 		)
#define BSP_EXT_USB_H2_IRQ      	( MIPS_GIC_IRQ_BASE + GIC_EXT_USB_H2 		)
#define BSP_EXT_PCIE0_IRQ      		( MIPS_GIC_IRQ_BASE + GIC_EXT_PCIE0 		)
#define BSP_EXT_PCIE1_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_PCIE1 		)
#define BSP_EXT_PCM_IRQ       		( MIPS_GIC_IRQ_BASE + GIC_EXT_PCM 			)
#define BSP_EXT_GDMA0_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA0 		)
#define BSP_EXT_GDMA1_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA1 		)
#define BSP_EXT_GDMA2_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA2 		)
#define BSP_EXT_GDMA64_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA64 		)
#define BSP_EXT_IPSEC_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_IPSEC 		)
#define BSP_EXT_SER_NAND_ECC_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_SER_NAND_ECC 	)
#define BSP_EXT_SER_NAND_IRQ 		( MIPS_GIC_IRQ_BASE + GIC_EXT_SER_NAND 		)
#define BSP_EXT_MST_NFBI_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_MST_NFBI 		)
#define BSP_EXT_SAR_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_SAR			)
#define BSP_EXT_GPHY_P4_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY_P4     	)
#define BSP_EXT_XSI_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_XSI			)
#define	BSP_EXT_SPI_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_SPI			)
#define BSP_EXT_VOIPACC_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_VOIPACC     	)
#define BSP_EXT_RSV31_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV31       	)
#define BSP_EXT_WDT_PH1TO_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_WDT_PH1TO   	)
#define BSP_EXT_RSV33_IRQ	 	    ( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV33	 		)
#define BSP_EXT_GPIO_EFGH_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_GPIO_EFGH   	)
#define BSP_EXT_GPIO_ABCD_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_GPIO_ABCD   	)
#define BSP_EXT_TC0_IRQ      		( MIPS_GIC_IRQ_BASE + GIC_EXT_TC0 			)
#define BSP_EXT_TC1_IRQ       		( MIPS_GIC_IRQ_BASE + GIC_EXT_TC1 			)
#define BSP_EXT_TC2_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_TC2 			)
#define BSP_EXT_TC3_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_TC3 			)
#define BSP_EXT_TC4_IRQ   			( MIPS_GIC_IRQ_BASE + GIC_EXT_TC4 			)
#define BSP_EXT_TC5_IRQ   			( MIPS_GIC_IRQ_BASE + GIC_EXT_TC5 			)
#define BSP_EXT_UART0_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART0       	)
#define BSP_EXT_UART1_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART1       	)
#define BSP_EXT_CPU3_STATUS_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU3_STATUS 	)
#define BSP_EXT_CPU2_STATUS_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU2_STATUS 	)
#define BSP_EXT_CPU1_STATUS_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU1_STATUS 	)
#define BSP_EXT_CPU0_STATUS_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU0_STATUS 	)
#define BSP_EXT_5281_STATUS_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_5281_STATUS	)
#define BSP_EXT_LBCTMOS_IRQ 		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOS 		)
#define BSP_EXT_LBCTMOM_IRQ			( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOM		)
#define BSP_EXT_OCP0_CPU_ILA_IRQ 	( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP0_CPU_ILA 	)
#define BSP_EXT_OCP1_CPU_ILA_IRQ	( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP1_CPU_ILA 	)
#define BSP_EXT_OCP_TO0_IRQ 		( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP_TO0 		)
#define BSP_EXT_OCP_TO1_IRQ 		( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP_TO1 		)

//IRQ Num for our drivers
#ifdef CONFIG_MIPS
#define BSP_CPU2TR1_IRQ 		BSP_EXT_CPU2TR1_IRQ     
#define BSP_CPU1TR2_IRQ 		BSP_EXT_CPU1TR2_IRQ     
/* 02: RSVD */	
#define BSP_FFTACC_IRQ 			BSP_EXT_FFTACC_IRQ      
#define BSP_GPHY_P0 			BSP_EXT_GPHY_P0
#define BSP_GPHY_P1 			BSP_EXT_GPHY_P1
#define BSP_NFBI 				BSP_EXT_NFBI    
#define BSP_DYING_GASP_IRQ 		BSP_EXT_DYING_GASP_IRQ  
#define BSP_SW_IRQ 				BSP_EXT_SWCORE_IRQ
#define BSP_SWCORE_IRQ 			BSP_EXT_SWCORE_IRQ
#define BSP_NIC100_IRQ			BSP_EXT_SWCORE_IRQ    	
#define BSP_GPHY_P2 			BSP_EXT_GPHY_P2
#define BSP_GPHY_P3 			BSP_EXT_GPHY_P3      	
#define BSP_USB_H3_IRQ 			BSP_EXT_USB_H3_IRQ     		
#define BSP_PERIPHERAL_IRQ  	BSP_EXT_PERIPHERAL_IRQ  
#define BSP_SCHM_IRQ 			BSP_EXT_SCHEM_IRQ
#define BSP_USB_H_IRQ       	BSP_EXT_USB_H2_IRQ
#define BSP_USB_H2_IRQ 			BSP_EXT_USB_H2_IRQ      
#define BSP_PCIE_IRQ 			BSP_EXT_PCIE0_IRQ
#define BSP_PCIE0_IRQ 			BSP_EXT_PCIE0_IRQ      	
#define BSP_PCIE1_IRQ 			BSP_EXT_PCIE1_IRQ       
#define BSP_PCM0_IRQ  			BSP_EXT_PCM_IRQ       	
#define BSP_GDMA0_IRQ 			BSP_EXT_GDMA0_IRQ      	
#define BSP_GDMA1_IRQ 			BSP_EXT_GDMA1_IRQ       
#define BSP_GDMA2_IRQ			BSP_EXT_GDMA2_IRQ
#define BSP_GDMA64_IRQ			BSP_EXT_GDMA64_IRQ    
#define BSP_IPSEC_IRQ 			BSP_EXT_IPSEC_IRQ   	
#define BSP_SNAND_ECC_IRQ 		BSP_EXT_SER_NAND_ECC_IRQ
#define BSP_SNAND_IRQ 			BSP_EXT_SER_NAND_IRQ    
#define BSP_NFBI_IRQ 			BSP_EXT_MST_NFBI_IRQ    
#define BSP_SAR_IRQ 			BSP_EXT_SAR_IRQ
#define BSP_GPHY_P4 			BSP_EXT_GPHY_P4 					
#define BSP_XSI_IRQ 			BSP_EXT_XSI_IRQ			
#define	BSP_SPI_IRQ 			BSP_EXT_SPI_IRQ			
#define BSP_VOIPACC_IRQ 		BSP_EXT_VOIPACC_IRQ     
/* 31: RSVD */       	
#define BSP_WDT_PH1TO_IRQ		BSP_EXT_WDT_PH1TO_IRQ
/* 33: RSVD */          	   
#define BSP_GPIO_EFGH_IRQ 		BSP_EXT_GPIO_EFGH_IRQ
#define BSP_GPIO_ABCD_IRQ 		BSP_EXT_GPIO_ABCD_IRQ 
#define BSP_TC0_IRQ 			BSP_EXT_TC0_IRQ         
#define BSP_TC1_IRQ 			BSP_EXT_TC1_IRQ         
#define BSP_TC2_IRQ 			BSP_EXT_TC2_IRQ         		
#define BSP_TC3_IRQ 			BSP_EXT_TC3_IRQ         
#define BSP_TC4_IRQ				BSP_EXT_TC4_IRQ         
#define BSP_TC5_IRQ				BSP_EXT_TC5_IRQ			
#define BSP_UART0_IRQ 			BSP_EXT_UART0_IRQ       
#define BSP_UART1_IRQ 			BSP_EXT_UART1_IRQ      
#define BSP_CPU3_STATUS_IRQ 	BSP_EXT_CPU3_STATUS_IRQ
#define BSP_CPU2_STATUS_IRQ 	BSP_EXT_CPU2_STATUS_IRQ
#define BSP_CPU1_STATUS_IRQ 	BSP_EXT_CPU1_STATUS_IRQ
#define BSP_CPU0_STATUS_IRQ 	BSP_EXT_CPU0_STATUS_IRQ
#define BSP_5281_STATUS_IRQ 	BSP_EXT_5281_STATUS_IRQ      	
#define BSP_LBCTMOS_IRQ 		BSP_EXT_LBCTMOS_IRQ	
#define BSP_LBCTMOM_IRQ 		BSP_EXT_LBCTMOM_IRQ	
#define BSP_OCP0_ILA_IP_IRQ 	BSP_EXT_OCP0_CPU_ILA	
#define BSP_OCP1_ILA_IP_IRQ 	BSP_EXT_OCP1_CPU_ILA	
#define BSP_OCPTO0_IRQ 			BSP_EXT_OCP_TO0 		
#define BSP_OCPTO1_IRQ			BSP_EXT_OCP_TO1			
#endif //CONFIG_MIPS

#else 
	
/************************************************************************
* GIC External IRQ Source Num  
* Physical layout
************************************************************************/
#define GIC_EXT_CPU2TR1     	0
#define GIC_EXT_CPU1TR2     	1
#define GIC_EXT_RSV2        	2
#define GIC_EXT_FFTACC      	3
#define GIC_EXT_RSV4        	4
#define GIC_EXT_RSV5        	5
#define GIC_EXT_RSV6        	6
#define GIC_EXT_DYING_GASP  	7
#define GIC_EXT_SWCORE    		8
#define GIC_EXT_RSV9    		9
#define GIC_EXT_RSV10       	10
#define GIC_EXT_RSV11     		11
#define GIC_EXT_PERIPHERAL  	12
#define GIC_EXT_SCHEM       	13
#define GIC_EXT_USB_H2      	14
#define GIC_EXT_PCIE0      		15
#define GIC_EXT_PCIE1       	16
#define GIC_EXT_PCM       		17
#define GIC_EXT_GDMA0       	18
#define GIC_EXT_GDMA1       	19
#define GIC_EXT_GDMA2       	20
#define GIC_EXT_RSV21       	21
#define GIC_EXT_RSV22    		22
#define GIC_EXT_SER_NAND_ECC 	23
#define GIC_EXT_SER_NAND 		24
#define GIC_EXT_MST_NFBI		25
#define GIC_EXT_SAR				26
#define GIC_EXT_GPHY       		27
#define GIC_EXT_XSI				28
#define	GIC_EXT_SPI				29
#define GIC_EXT_VOIPACC     	30
#define GIC_EXT_RSV31       	31
#define GIC_EXT_TC0_DELAY       32
#define GIC_EXT_TC1_DELAY       33
#define GIC_EXT_TC2_DELAY       34
#define GIC_EXT_TC3_DELAY       35
#define GIC_EXT_TC4_DELAY       36
#define GIC_EXT_TC5_DELAY       37
#define GIC_EXT_WDT_PH1TO		38
#define GIC_EXT_RSV39			39
#define GIC_EXT_GPIO_ABCD   	40
#define GIC_EXT_GPIO_EFGH   	41
#define GIC_EXT_TC0         	42
#define GIC_EXT_TC1         	43
#define GIC_EXT_TC2         	44
#define GIC_EXT_TC3         	45
#define GIC_EXT_TC4         	46
#define GIC_EXT_TC5				47
#define GIC_EXT_UART0 			48
#define GIC_EXT_UART1 			49
#define GIC_EXT_UART2 			50
#define GIC_EXT_UART3 			51
#define GIC_EXT_RSV52			52
#define GIC_EXT_LBCTMOs0 		53
#define GIC_EXT_LBCTMOs1 		54
#define GIC_EXT_LBCTMOs2 		55
#define GIC_EXT_LBCTMOs3 		56
#define GIC_EXT_LBCTMOm0 		57
#define GIC_EXT_LBCTMOm1 		58
#define GIC_EXT_LBCTMOm2 		59
#define GIC_EXT_OCP0_CPU_ILA 	60
#define GIC_EXT_OCP1_CPU_ILA 	61
#define GIC_EXT_OCP_TO0 		62
#define GIC_EXT_OCP_TO1 		63

/************************************************************************
* BSP External IRQ Num  
* ADD IRQ BASE Num
***********************************************************************/
#define BSP_EXT_CPU2TR1_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU2TR1      	)
#define BSP_EXT_CPU1TR2_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_CPU1TR2      	)
#define BSP_EXT_RSV2_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV2         	)
#define BSP_EXT_FFTACC_IRQ      	( MIPS_GIC_IRQ_BASE + GIC_EXT_FFTACC       	)
#define BSP_EXT_RSV4_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV4         	)
#define BSP_EXT_RSV5_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV5         	)
#define BSP_EXT_RSV6_IRQ        	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV6         	)
#define BSP_EXT_DYING_GASP_IRQ  	( MIPS_GIC_IRQ_BASE + GIC_EXT_DYING_GASP    )
#define BSP_EXT_SWCORE_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_SWCORE 		)
#define BSP_EXT_RSV9_IRQ    		( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV9    		)
#define BSP_EXT_RSV10_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV10     	)
#define BSP_EXT_RSV11_IRQ     		( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV11     	)
#define BSP_EXT_PERIPHERAL_IRQ  	( MIPS_GIC_IRQ_BASE + GIC_EXT_PERIPHERAL   	)
#define BSP_EXT_SCHEM_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_SCHEM       	)
#define BSP_EXT_USB_H2_IRQ      	( MIPS_GIC_IRQ_BASE + GIC_EXT_USB_H2       	)
#define BSP_EXT_PCIE0_IRQ      		( MIPS_GIC_IRQ_BASE + GIC_EXT_PCIE0      	)
#define BSP_EXT_PCIE1_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_PCIE1        	)
#define BSP_EXT_PCM_IRQ       		( MIPS_GIC_IRQ_BASE + GIC_EXT_PCM       	)
#define BSP_EXT_GDMA0_IRQ      		( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA0        	)
#define BSP_EXT_GDMA1_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA1        	)
#define BSP_EXT_GDMA2_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_GDMA2        	)
#define BSP_EXT_RSV21_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV21        	)
#define BSP_EXT_RSV22_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV22        	)
#define BSP_EXT_SER_NAND_ECC_IRQ    ( MIPS_GIC_IRQ_BASE + GIC_EXT_SER_NAND_ECC 	)
#define BSP_EXT_SER_NAND_IRQ    	( MIPS_GIC_IRQ_BASE + GIC_EXT_SER_NAND 		)
#define BSP_EXT_MST_NFBI_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_MST_NFBI      )
#define BSP_EXT_SAR_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_SAR			)
#define BSP_EXT_GPHY_IRQ			( MIPS_GIC_IRQ_BASE + GIC_EXT_GPHY		   	)
#define BSP_EXT_XSI_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_XSI			)
#define	BSP_EXT_SPI_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_SPI			)
#define BSP_EXT_VOIPACC_IRQ     	( MIPS_GIC_IRQ_BASE + GIC_EXT_VOIPACC      	)
#define BSP_EXT_RSV31_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV31        	)
#define BSP_EXT_TC0_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC0_DELAY  	)
#define BSP_EXT_TC1_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC1_DELAY  	)
#define BSP_EXT_TC2_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC2_DELAY  	)
#define BSP_EXT_TC3_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC3_DELAY  	)
#define BSP_EXT_TC4_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC4_DELAY  	)
#define BSP_EXT_TC5_DELAY_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_TC5_DELAY  	)
#define BSP_EXT_WDT_PH1TO_IRQ       ( MIPS_GIC_IRQ_BASE + GIC_EXT_WDT_PH1TO  	)
#define BSP_EXT_RSV39_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV39        	)
#define BSP_EXT_GPIO_ABCD_IRQ   	( MIPS_GIC_IRQ_BASE + GIC_EXT_GPIO_ABCD    	)
#define BSP_EXT_GPIO_EFGH_IRQ   	( MIPS_GIC_IRQ_BASE + GIC_EXT_GPIO_EFGH    	)
#define BSP_EXT_TC0_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_TC0          	)
#define BSP_EXT_TC1_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_TC1          	)
#define BSP_EXT_TC2_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_TC2          	)
#define BSP_EXT_TC3_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_TC3          	)
#define BSP_EXT_TC4_IRQ         	( MIPS_GIC_IRQ_BASE + GIC_EXT_TC4          	)
#define BSP_EXT_TC5_IRQ				( MIPS_GIC_IRQ_BASE + GIC_EXT_TC5			)
#define BSP_EXT_UART0_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART0        	)
#define BSP_EXT_UART1_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART1        	)
#define BSP_EXT_UART2_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART2        	)
#define BSP_EXT_UART3_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_UART3        	)
#define BSP_EXT_RSV52_IRQ       	( MIPS_GIC_IRQ_BASE + GIC_EXT_RSV52        	)
#define BSP_EXT_LBCTMOs0_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOs0      )
#define BSP_EXT_LBCTMOs1_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOs1      )
#define BSP_EXT_LBCTMOs2_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOs2      )
#define BSP_EXT_LBCTMOs3_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOs3      )
#define BSP_EXT_LBCTMOm0_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOm0      )
#define BSP_EXT_LBCTMOm1_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOm1      )
#define BSP_EXT_LBCTMOm2_IRQ		( MIPS_GIC_IRQ_BASE + GIC_EXT_LBCTMOm2      )
#define BSP_EXT_OCP0_CPU_ILA		( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP0_CPU_ILA	)
#define BSP_EXT_OCP1_CPU_ILA		( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP1_CPU_ILA	)
#define BSP_EXT_OCP_TO0 			( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP_TO0 		)
#define BSP_EXT_OCP_TO1				( MIPS_GIC_IRQ_BASE + GIC_EXT_OCP_TO1 		)

//IRQ Num for our drivers
#ifdef CONFIG_MIPS
#define BSP_CPU2TR1_IRQ 		BSP_EXT_CPU2TR1_IRQ     
#define BSP_CPU1TR2_IRQ 		BSP_EXT_CPU1TR2_IRQ     
/* 02: RSVD */	
#define BSP_FFTACC_IRQ 			BSP_EXT_FFTACC_IRQ      
/* 04: RSVD */      
/* 05: RSVD */       
/* 06: RSVD */      
#define BSP_DYING_GASP_IRQ 		BSP_EXT_DYING_GASP_IRQ  
#define BSP_SW_IRQ 				BSP_EXT_SWCORE_IRQ
#define BSP_SWCORE_IRQ 			BSP_EXT_SWCORE_IRQ
#define BSP_NIC100_IRQ			BSP_EXT_SWCORE_IRQ    	
/* 09: RSVD */      	
/* 10: RSVD */       	
/* 11: RSVD */    		
#define BSP_PERIPHERAL_IRQ  	BSP_EXT_PERIPHERAL_IRQ  
#define BSP_SCHM_IRQ 			BSP_EXT_SCHEM_IRQ
#define BSP_USB_H_IRQ       	BSP_EXT_USB_H2_IRQ
#define BSP_USB_H2_IRQ 			BSP_EXT_USB_H2_IRQ      
#define BSP_PCIE_IRQ 			BSP_EXT_PCIE0_IRQ
#define BSP_PCIE0_IRQ 			BSP_EXT_PCIE0_IRQ      	
#define BSP_PCIE1_IRQ 			BSP_EXT_PCIE1_IRQ       
#define BSP_PCM0_IRQ  			BSP_EXT_PCM_IRQ       	
#define BSP_GDMA0_IRQ 			BSP_EXT_GDMA0_IRQ      	
#define BSP_GDMA1_IRQ 			BSP_EXT_GDMA1_IRQ       
#define BSP_GDMA2_IRQ			BSP_EXT_GDMA2_IRQ       
/* 21: RSVD */      	
/* 22: RSVD */      	
#define BSP_SNAND_ECC_IRQ 		BSP_EXT_SER_NAND_ECC_IRQ
#define BSP_SNAND_IRQ 			BSP_EXT_SER_NAND_IRQ    
#define BSP_NFBI_IRQ 			BSP_EXT_MST_NFBI_IRQ    
#define BSP_SAR_IRQ 			BSP_EXT_SAR_IRQ			
#define BSP_GPHY_IRQ 			BSP_EXT_GPHY_IRQ		
#define BSP_XSI_IRQ 			BSP_EXT_XSI_IRQ			
#define	BSP_SPI_IRQ 			BSP_EXT_SPI_IRQ			
#define BSP_VOIPACC_IRQ 		BSP_EXT_VOIPACC_IRQ     
/* 31: RSVD */       	
#define BSP_TC0_DELAY_IRQ 		BSP_EXT_TC0_DELAY_IRQ   
#define BSP_TC1_DELAY_IRQ 		BSP_EXT_TC1_DELAY_IRQ   
#define BSP_TC2_DELAY_IRQ 		BSP_EXT_TC2_DELAY_IRQ   
#define BSP_TC3_DELAY_IRQ 		BSP_EXT_TC3_DELAY_IRQ   
#define BSP_TC4_DELAY_IRQ 		BSP_EXT_TC4_DELAY_IRQ   
#define BSP_TC5_DELAY_IRQ 		BSP_EXT_TC5_DELAY_IRQ   
#define BSP_WDT_PH1TO_IRQ 		BSP_EXT_WDT_PH1TO_IRQ   
/* 39: RSVD */          	
#define BSP_GPIO_ABCD_IRQ 		BSP_EXT_GPIO_ABCD_IRQ   
#define BSP_GPIO_EFGH_IRQ 		BSP_EXT_GPIO_EFGH_IRQ   
#define BSP_TC0_IRQ 			BSP_EXT_TC0_IRQ         
#define BSP_TC1_IRQ 			BSP_EXT_TC1_IRQ         
#define BSP_TC2_IRQ 			BSP_EXT_TC2_IRQ         		
#define BSP_TC3_IRQ 			BSP_EXT_TC3_IRQ         
#define BSP_TC4_IRQ				BSP_EXT_TC4_IRQ         
#define BSP_TC5_IRQ				BSP_EXT_TC5_IRQ			
#define BSP_UART0_IRQ 			BSP_EXT_UART0_IRQ       
#define BSP_UART1_IRQ 			BSP_EXT_UART1_IRQ
#define BSP_UART2_IRQ 			BSP_EXT_UART2_IRQ       
#define BSP_UART3_IRQ 			BSP_EXT_UART3_IRQ       
/* 52: RSVD */          	
#define BSP_LBCTMOs0_IRQ 		BSP_EXT_LBCTMOs0_IRQ	
#define BSP_LBCTMOs1_IRQ 		BSP_EXT_LBCTMOs1_IRQ	
#define BSP_LBCTMOs2_IRQ 		BSP_EXT_LBCTMOs2_IRQ	
#define BSP_LBCTMOs3_IRQ 		BSP_EXT_LBCTMOs3_IRQ	
#define BSP_LBCTMOm0_IRQ 		BSP_EXT_LBCTMOm0_IRQ	
#define BSP_LBCTMOm1_IRQ 		BSP_EXT_LBCTMOm1_IRQ	
#define BSP_LBCTMOm2_IRQ 		BSP_EXT_LBCTMOm2_IRQ	
#define BSP_OCP0_ILA_IP_IRQ 	BSP_EXT_OCP0_CPU_ILA	
#define BSP_OCP1_ILA_IP_IRQ 	BSP_EXT_OCP1_CPU_ILA	
#define BSP_OCPTO0_IRQ 			BSP_EXT_OCP_TO0 		
#define BSP_OCPTO1_IRQ			BSP_EXT_OCP_TO1			
#endif //CONFIG_MIPS
#endif //RLE0822_IRQ

/**************************************************
 * For L2 Cache initialization 
 * Multi-Cycle Data Ram Operation 
 * 00 1 cycle access, no stalling 
 * 01 2 cycle access, 1 stall 
 * 10 3 cycle access, 2 stalls 
 * 11 4 cycle access, 3 stalls
**************************************************/
#define RTL9310_L2CONFIG     0xB8000610
#define L2_DEBUG
#if defined(L2_DEBUG)
#define PRINTK_L2(fmt, ...)   printk("[L2_DEBUG:(%s,%d)]" fmt, __FUNCTION__ ,__LINE__,##__VA_ARGS__)
#else
#define PRINTK_L2(fmt, ...)
#endif

#define RTL9310_L2_DATASTALL_VALUE        0x3
#define RTL9310_L2_DATASTALL_SHT          0x4
#define RTL9310_L2_DATASTALL_MASK         0x3

#endif   /* _BSPCHIP_H */
