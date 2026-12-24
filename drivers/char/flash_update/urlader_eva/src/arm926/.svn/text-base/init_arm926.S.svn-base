/*
 * Board specific setup info
 *
 * (C) Copyright 2003
 * Texas Instruments, <www.ti.com>
 * Kshitij Gupta <Kshitij@ti.com>
 *
 * Modified for DV-EVM board by Rishi Bhattacharya, Apr 2005
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * Modified for DV-EVM board by Swaminathan S, Nov 2005
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * MAINTENANCE HISTORY:
 * 6/8/2006 (LT) Changed PLL clock settings for rev 1.2 Si
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

#include "hw.h"

#define VTP_LOCK_COUNT      0x5b0
#define PLL_LOCK_COUNT      0x2000
#define VTP_RECAL           0x40000
#define VTP_EN              0x02000

.globl platformsetup
platformsetup:
	
    /*------------------------------------------------------------------------------------------*\
	 * mask all IRQs by setting all bits in the EINT default 
    \*------------------------------------------------------------------------------------------*/
    mov	R1, #0x0
    LDR R6, INTERRUPT_ADDR
	str	R1, [R6,#EINT_EN0_OFF]
	str	R1, [R6,#EINT_EN1_OFF]

    /*------------------------------------------------------------------------------------------*\
	 * Put the GEM in reset
    \*------------------------------------------------------------------------------------------*/
    LDR R6, PSC_ADDR                        /*--- 0x01C41120 ---*/

	/* Do this for enabling a WDT initiated reset this is a workaround
	   for a chip bug.  Not required under normal situations */
	STR R1, [R6,#(MDCTL_BASE_OFF+0x20)]

  	LDR R8, PSC_GEM_FLAG_CLEAR
	LDR R7, [R6,#(MDCTL_BASE_OFF+0x9C)]
	AND R7, R7, R8
	STR R7, [R6,#(MDCTL_BASE_OFF+0x9C)]

    /*------------------------------------------------------------------------------------------*\
	 * Enable the Power Domain Transition Command
    \*------------------------------------------------------------------------------------------*/
	LDR R7, [R6,#PTCMD_OFF]
	ORR R7, R7, #0x2
	STR R7, [R6,#PTCMD_OFF]

    /*------------------------------------------------------------------------------------------*\
	 * Check for Transition Complete(PTSTAT)
    \*------------------------------------------------------------------------------------------*/
checkStatClkStopGem:
	LDR R7, [R6,#PTSTAT_OFF]                /*--- 0x01C41128 ---*/
    AND R7, R7, #0x2
    CMP R7, #0x0
    BNE checkStatClkStopGem

    /*------------------------------------------------------------------------------------------*\
	 * Check for GEM Reset Completion
    \*------------------------------------------------------------------------------------------*/
checkGemStatClkStop:
	LDR R7, [R6,#(MDSTAT_BASE_OFF+0x9C)]
    AND R7, R7, #0x100
    CMP R7, #0x0
    BNE checkGemStatClkStop

	/* Do this for enabling a WDT initiated reset this is a workaround
	   for a chip bug.  Not required under normal situations */
	/*--- LDR R6, P1394 ---*/
	/*--- MOV R10, #0x0 ---*/	
	/*--- STR R1, [R6,#(MDCTL_BASE_OFF+0x20)] ---*/

    /*------------------------------------------------------------------------------------------*\
	 * Enable L1 & L2 Memories in Fast mode 
    \*------------------------------------------------------------------------------------------*/
	LDR R6, SYSTEM_BASE_ADDR
	MOV R10, #0x1
	STR R10, [R6,#DRRVTPER_OFFSET]

    LDR R7, DFT_BASE_ADDR
	LDR R10, MMARG_BRF0_VAL
	STR R10, [R7,#MMARG_BRF0_OFF]           /*--- 0x01C42010 ---*/

	MOV R10, #0x0
	STR R10, [R6,#DRRVTPER_OFFSET]

    /*------------------------------------------------------------------------------------------*\
     * DDR2 PLL Intialization   (PLL2)
     * Select the Clock Mode Depending on the Value written in the Boot Table by the run script 
    \*------------------------------------------------------------------------------------------*/
	MOV R10, #0x0
	LDR R6, PLL2_ADDR   
	LDR R7, PLL_CLKSRC_MASK
	LDR R8, [R6,#PLLCTL_OFFSET]
	AND R8, R8, R7
	MOV R9, R10, LSL #0x8
	ORR R8, R8, R9
	STR R8, [R6,#PLLCTL_OFFSET]
	
	
    /*------------------------------------------------------------------------------------------*\
     * Select the PLLEN source & Bypass the PLL
    \*------------------------------------------------------------------------------------------*/
	LDR R7, PLL_ENSRC_MASK
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]
	
	LDR R7, PLL_BYPASS_MASK
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]
	
    /*------------------------------------------------------------------------------------------*\
     * Wait for few cycles to allow PLLEN Mux switches properly to bypass Clock
    \*------------------------------------------------------------------------------------------*/
	MOV R10, #0x20 
WaitPPL2Loop:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE WaitPPL2Loop	

     /* Reset the PLL */
    LDR R7, PLL_RESET_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

     /* Power up the PLL */
    LDR R7, PLL_PWRUP_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

     /* Enable the PLL from Disable Mode */
    LDR R7, PLL_DISABLE_ENABLE_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

	/* Program the PLL Multiplier */
	/*MOV R2, #0x13 Orig value */
	/*MOV R2, #0xD  189 MHz */
	MOV R2, #(12-1)                    /*--- 12*27/2=162MHz DDR-RAM Clock ---*/
	STR R2, [R6,#PLLM_OFFSET]   /* R2 */

	/* Program the PLL2 Divisior Value */
	/*MOV R3, #0x1 Orig */
	MOV R3, #0x0
	STR R3, [R6,#PLLDIV2_OFFSET]    /* R3 */

	/* Program the PLL2 Divisior Value */
	/*MOV R4, #0x9 Orig */
	/*MOV R4, #0x6  189 MHz */
	MOV R4, #0x5                    /*--- 12*27/6=54MHz VPSS ---*/
	STR R4, [R6,#PLLDIV1_OFFSET]    /* R4 */

      /* PLL2 DIV1 MMR */
	LDR R8, PLL2_DIV_MASK
	LDR R9, [R6,#PLLDIV2_OFFSET]
	AND R8, R8, R9
	MOV R9, #0x1
	MOV R9, R9, LSL #15
	ORR R8, R8, R9
	STR R8, [R6,#PLLDIV2_OFFSET]

	/* Program the GOSET bit to take new divier values */
	LDR R7, [R6,#PLLCMD_OFFSET]
	ORR R7, R7, #0x1
	STR R7, [R6,#PLLCMD_OFFSET]

    /* Wait for Done */
doneLoop_0:    
    LDR R7, [R6,#PLLSTAT_OFFSET]
    AND R7, R7, #0x1
    CMP R7, #0x0
    BNE doneLoop_0

    /* PLL2 DIV2 MMR */
	LDR R8, PLL2_DIV_MASK
	LDR R9, [R6,#PLLDIV1_OFFSET]
	AND R8, R8, R9
	MOV R9, #0X1
	MOV R9, R9, LSL #15
	ORR R8, R8, R9
	STR R8, [R6,#PLLDIV1_OFFSET]

	/* Program the GOSET bit to take new divier values */
	LDR R7, [R6,#PLLCMD_OFFSET]
	ORR R7, R7, #0x1
	STR R7, [R6,#PLLCMD_OFFSET]

    /* Wait for Done */
doneLoop:    
    LDR R7, [R6,#PLLSTAT_OFFSET]
    AND R7, R7, #0x1
    CMP R7, #0x0
    BNE doneLoop
    				
	/* Wait for PLL to Reset Properly */
	MOV R10, #0x218  
ResetPPL2Loop:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE ResetPPL2Loop
    
    /* Bring PLL out of Reset */
    LDR R8, [R6,#PLLCTL_OFFSET]
    ORR R8, R8, #0x08
    STR R8, [R6,#PLLCTL_OFFSET]
     	
    /* Wait for PLL to Lock */
	MOV R10, #PLL_LOCK_COUNT    
PLL2Lock:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE PLL2Lock
    
    /* Enable the PLL */
    LDR R8, [R6,#PLLCTL_OFFSET]
    ORR R8, R8, #0x01
    STR R8, [R6,#PLLCTL_OFFSET]

/*------------------------------------------------------------------------------------------*\
 * Issue Soft Reset to DDR Module
\*------------------------------------------------------------------------------------------*/

    /* DDR2-Module to Enable-state in LPSC Module */
  	LDR R8, PSC_FLAG_CLEAR                  /*--- 0xFFFFFFE0 ---*/
    LDR R6, PSC_ADDR
	LDR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/
	AND R7, R7, R8
	ORR R7, R7, #0x3
	STR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/ 

	/* Enable the Power Domain Transition Command */
	LDR R6, PSC_ADDR                        /*--- 0x01C41120 ---*/
	LDR R7, [R6,#PTCMD_OFF]
	ORR R7, R7, #0x1
	STR R7, [R6,#PTCMD_OFF]    
	
	/* Check for Transition Complete(PTSTAT) */
checkStatClkStop:	
	LDR R7, [R6,#PTSTAT_OFF]                /*--- 0x01C41128 ---*/
    AND R7, R7, #0x1	
    CMP R7, #0x0
    BNE checkStatClkStop  
    
	/* Check for DDR2 Controller Enable Completion */
checkDDRStatClkStop:	
	LDR R7, [R6,#(MDSTAT_BASE_OFF+0x34)]    /*--- 0x01C41834 ---*/
    AND R7, R7, #0x1F	
    CMP R7, #0x3
    BNE checkDDRStatClkStop  

	/*------------------------------------------------------*
	 * Program DDR2 MMRs for 135MHz Setting	    		  *
 	 *------------------------------------------------------*/
	
	/* Program PHY Control Register */
    LDR R6, DDR2_BASE_ADDR
	LDR R7, DDRCTL_VAL                      /*--- 0x50006405 ---*/
	STR R7, [R6,#DDRPHYCR_OFF]              /*--- 0x200000E4 ---*/

	/* Program SDRAM Bank Config Register */
	LDR R7, SDCFG_VAL                       /*--- 0x00008832 ---*/
	STR R7, [R6,#SDBCR_OFF]                 /*--- 0x20000008 ---*/

	/* Program SDRAM TIM-0 Config Register */
	LDR R7, SDTIM0_VAL_162MHz               /*--- 0x28892a09 ---*/
	STR R7, [R6,#SDTIMR_OFF]		        /*--- 0x20000010 ---*/

	/* Program SDRAM TIM-1 Config Register */
	LDR R7, SDTIM1_VAL_162MHz               /*--- 0x0015c702 ---*/
	STR R7, [R6,#SDTIMR2_OFF]		        /*--- 0x20000014 ---*/

	/* Program the SDRAM Bank Config Control Register */
	LDR R10, MASK_VAL                       /*--- 0x00000FFF ---*/
	LDR R9, SDCFG_VAL                       /*--- 0x00008832 ---*/
	AND R9, R9, R10
	STR R9, [R6,#SDBCR_OFF]                 /*--- 0x20000008 ---*/

	/* Program SDRAM TIM-1 Config Register */
	LDR R7, SDREF_VAL_162MHz                /*--- 0x00000277 ---*/
	STR R7, [R6,#SDRCR_OFF]		            /*--- 0x2000000C ---*/

    /*------------------------------------------------------------------------------------------*\
     * Issue Soft Reset to DDR Module  
    \*------------------------------------------------------------------------------------------*/
                                                                                
    /* Issue a Dummy DDR2 read/write */
    LDR R8, DDR2_RAM
    LDR R7, DUMMY_VAL
    STR R7, [R8]
    LDR R7, [R8]
                                                                                
    /* Shut down the DDR2 LPSC Module */
    LDR R8, PSC_FLAG_CLEAR                  /*--- 0xFFFFFFE0 ---*/
    LDR R6, PSC_ADDR
    LDR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/
    AND R7, R7, R8
    ORR R7, R7, #0x1                        /*--- SyncReset ---*/
    STR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/
                                                                                
    /* Enable the Power Domain Transition Command */
    LDR R6, PSC_ADDR                        /*--- 0x01C41120 ---*/
    LDR R7, [R6,#PTCMD_OFF]
    ORR R7, R7, #0x1
    STR R7, [R6,#PTCMD_OFF]
                                                                                
    /* Check for Transition Complete(PTSTAT) */
checkStatClkStop2:
    LDR R7, [R6,#PTSTAT_OFF]                /*--- 0x01C41128 ---*/
    AND R7, R7, #0x1
    CMP R7, #0x0
    BNE checkStatClkStop2
                                                                                
    /* Check for DDR2 Controller Enable Completion */
checkDDRStatClkStop2:
    LDR R7, [R6,#(MDSTAT_BASE_OFF+0x34)]    /*--- 0x01C41834 ---*/
    AND R7, R7, #0x1F
    CMP R7, #0x1
    BNE checkDDRStatClkStop2

    /*------------------------------------------------------------------------------------------*\
     * Turn DDR2 Controller Clocks On & Enable the DDR2 LPSC Module
    \*------------------------------------------------------------------------------------------*/
    LDR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/
    ORR R7, R7, #0x3
    STR R7, [R6,#(MDCTL_BASE_OFF+0x34)]     /*--- 0x01C41A34 ---*/
                                                                                
    /* Enable the Power Domain Transition Command */
    LDR R7, [R6,#PTCMD_OFF]                 /*--- 0x01C41120 ---*/
    ORR R7, R7, #0x1
    STR R7, [R6,#PTCMD_OFF]
                                                                                
    /* Check for Transition Complete(PTSTAT) */
checkStatClkEn2:
    LDR R7, [R6,#PTSTAT_OFF]                /*--- 0x01C41128 ---*/
    AND R7, R7, #0x1
    CMP R7, #0x0
    BNE checkStatClkEn2
                                                                                
    /* Check for DDR2 Controller Enable Completion */
checkDDRStatClkEn2:
    LDR R7, [R6,#(MDSTAT_BASE_OFF+0x34)]    /*--- 0x01C41834 ---*/
    AND R7, R7, #0x1F
    CMP R7, #0x3
    BNE checkDDRStatClkEn2
                                                                                
    /*  DDR Writes and Reads */
    LDR R6, DDR2_RAM
    MOV R3, #0x1
    STR R3, [R6]    /* R3 */

/*------------------------------------------------------------------------------------------*\
 * System PLL Intialization
 * Select the Clock Mode Depending on the Value written in the Boot Table by the run script
\*------------------------------------------------------------------------------------------*/
	MOV R2, #0x0
    LDR R6, PLL1_ADDR
	LDR R7, PLL_CLKSRC_MASK
	LDR R8, [R6,#PLLCTL_OFFSET]                     /*--- 0x01C40900 ---*/   
	AND R8, R8, R7
	MOV R9, R2, LSL #0x8
	ORR R8, R8, R9
	STR R8, [R6,#PLLCTL_OFFSET]
	
	/* Select the PLLEN source */
	LDR R7, PLL_ENSRC_MASK
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]
	
	/* Bypass the PLL */
	LDR R7, PLL_BYPASS_MASK
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]
	
	/* Wait for few cycles to allow PLLEN Mux switches properly to bypass Clock */
	MOV R10, #0x20 

WaitLoop:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE WaitLoop	

     /* Reset the PLL */
    LDR R7, PLL_RESET_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

    /* Disable the PLL */
    ORR R8, R8, #0x10    
    STR R8, [R6,#PLLCTL_OFFSET]

    /* Power up the PLL */
    LDR R7, PLL_PWRUP_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

    /* Enable the PLL from Disable Mode */
    LDR R7, PLL_DISABLE_ENABLE_MASK	
	AND R8, R8, R7
	STR R8, [R6,#PLLCTL_OFFSET]

	/* Program the PLL Multiplier */
	MOV R3, #(0x16-1)              /*--- 22*27MHz = 594MHz ---*/
    /*--- MOV R3, #0x10 ---*/                       /*--- 16*27MHz = 432MHz ---*/
	STR R3, [R6,#PLLM_OFFSET]      

	/* Wait for PLL to Reset Properly */
	MOV R10, #0xFF 

ResetLoop:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE ResetLoop
    
    /* Bring PLL out of Reset */
    ORR R8, R8, #0x08
    STR R8, [R6,#PLLCTL_OFFSET]
     	
    /* Wait for PLL to Lock */
    MOV R10, #PLL_LOCK_COUNT 
PLL1Lock:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE PLL1Lock
    
    /* Enable the PLL */
    ORR R8, R8, #0x01
    STR R8, [R6,#PLLCTL_OFFSET]

	nop
	nop	
	nop
	nop

    /*------------------------------------------------------------------------------------------*\
     * AEMIF configuration for NOR Flash (double check)  
    \*------------------------------------------------------------------------------------------*/
	LDR R0, SYSTEM_BASE_ADDR
	LDR R1, _DEV_SETTING
	STR R1, [R0,#PINMUX0_OFFSET]                /*--- PINMUX0 ---*/

 	LDR R0, AEMIF_BASE_ADDR
	LDR R1, WAITCFG_VAL 
	LDR R2, [R0,#WAITCFG_OFFSET]
	ORR R2, R2, R1
	STR R2, [R0,#WAITCFG_OFFSET]    

	LDR R1, ACFG2_VAL
	LDR R2, [R0,#ACFG2_OFFSET]
	AND R1, R2, R1
	STR R1, [R0,#ACFG2_OFFSET]

	LDR R1, ACFG3_VAL
	LDR R2, [R0,#ACFG3_OFFSET]
	AND R1, R2, R1
	STR R1, [R0,#ACFG3_OFFSET]

	LDR R1, ACFG4_VAL
	LDR R2, [R0,#ACFG4_OFFSET]
	AND R1, R2, R1
	STR R1, [R0,#ACFG4_OFFSET]

	LDR R1, ACFG5_VAL
	LDR R2, [R0,#ACFG5_OFFSET]
	AND R1, R2, R1
	STR R1, [R0,#ACFG5_OFFSET]     

/*------------------------------------------------------------------------------------------*\
 * VTP manual Calibration
\*------------------------------------------------------------------------------------------*/


    LDR R0, DDR2_BASE_ADDR
	LDR R1, VTP_MMR0                        /*--- 0x201F ---*/
	STR R1, [R0,#VTPIOCR_OFF]               /*--- 0x200000F0 ---*/

    ORR R1, R1, #0xA000                     /*--- 0xA01F ---*/
	STR R1, [R0,#VTPIOCR_OFF]               /*--- 0x200000F0 ---*/
	
     /* Wait for 33 VTP CLK cycles.  VRP operates at 27 MHz */
    MOV R10, #VTP_LOCK_COUNT   
VTPLock:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE VTPLock

    LDR R6, SYSTEM_BASE_ADDR
	MOV R10, #0x1
	STR R10, [R6,#DRRVTPER_OFFSET]          /*--- 0x01C4004C ---*/

    LDR R6, DFT_BASE_ADDR
	LDR R7, [R6,#DDRVTPR_OFF]               /*--- 0x01C42030 ---*/
	AND R7, R7, #0x1F
	AND R8, R7, #0x3E0
	ORR R8, R7, R8
    MOV R7, #VTP_RECAL
	ORR R8, R7, R8
	MOV R7, #VTP_EN                         /*--- 0x02000 ---*/
	ORR R8, R7, R8
	STR R8, [R0]


    /* Wait for 33 VTP CLK cycles.  VRP operates at 27 MHz */
    MOV R10, #VTP_LOCK_COUNT   
VTP1Lock:
    SUB R10, R10, #0x1
    CMP R10, #0x0
    BNE VTP1Lock

	LDR R1, [R0]
	LDR R2, VTP_MASK
	AND R2, R1, R2
	STR R2, [R0]

    LDR R6, SYSTEM_BASE_ADDR
	MOV R10, #0x0
	STR R10, [R6,#DRRVTPER_OFFSET]              /*--- 0x01C4004C ---*/

    MOV R2, #0x20
    STR R2, [R0, #SDPBBPR_OFF]                  /*--- 0x20000020 VBPR_REG = 0x20 ---*/

	mov	pc,	lr                                  /*--- back to arch calling code ---*/

	/* the literal pools origin */
	.ltorg

SYSTEM_BASE_ADDR:       .word SYSTEM_BASE
_DEV_SETTING:		    .word 0x00000C1F

AEMIF_BASE_ADDR:	    .word EMIFA_BASE
WAITCFG_VAL:     	    .word 0x0
ACFG2_VAL:       	    .word 0xB00601          /*--- (11<<20)+(0<<17)+(0<<13)+(12<<7)+(0<<4)+(0<<2)+1 ---*/
/*--- ACFG2_VAL:       	    .word 0x10340511 ---*/
/*--- ACFG2_VAL:       	    .word 0x3FFFFFFD ---*/
ACFG3_VAL:       	    .word 0x3FFFFFFD
ACFG4_VAL:       	    .word 0x3FFFFFFD
ACFG5_VAL:       	    .word 0x3FFFFFFD

PSC_ADDR:               .word PSC_BASE
P1394:				    .word 0x01C41a20

INTERRUPT_ADDR:         .word INTERRUPT_BASE
CLEAR_FLAG:		        .word 0xFFFFFFFF
PSC_FLAG_CLEAR:			.word 0xFFFFFFE0
PSC_GEM_FLAG_CLEAR:		.word 0xFFFFFEFF

DFT_BASE_ADDR:			.word 0x01C42000
MMARG_BRF0_VAL:			.word 0x00444400

DDR2_BASE_ADDR:         .word DDR2_BASE
DFT_ENABLE:				.word 0x01C4004C
VTP_MMR0:				.word 0x201F
VTP_MASK:				.word 0xFFFFDFFF
DDRCTL_VAL:				.word 0x50006405
/*--- SDCFG_VAL:				.word 0x00008832 ---*/
SDCFG_VAL:				.word 0x00008822        /*--- Bank 4, Page 2k, ---*/ 
MASK_VAL:               .word 0x00000FFF

DDR2_RAM:			    .word RAM_BASE
DUMMY_VAL:			    .word 0xA55AA55A

#if 0
SDTIM0_VAL_135MHz:		.word 0x30923A91
SDTIM1_VAL_135MHz:		.word 0x0019c722
SDREF_VAL_135MHz:		.word 0x000005c3
#else
/*--- SDTIM0_VAL_135MHz:		.word 0x20892180 ---*/
/*--- SDTIM1_VAL_135MHz:		.word 0x0012c702 ---*/
/*--- SDREF_VAL_135MHz:	        .word 0x0000020e ---*/
/*--- SDTIM0_VAL_162MHz:		.word 0x28892a09 ---*/
/*--- SDTIM1_VAL_162MHz:		.word 0x0015c702 ---*/
/*--- SDREF_VAL_162MHz:	    .word 0x00000277 ---*/
SDTIM0_VAL_162MHz:		    .word 0x28923211
SDTIM1_VAL_162MHz:		    .word 0x0016c722
SDREF_VAL_162MHz:           .word 0x000004F0
#endif

/* PLL1 PLL2-SYSTEM PLL MMRs */
PLL1_ADDR:                  .word PLL1_BASE
PLL2_ADDR:                  .word PLL2_BASE
PLL2_DIV_MASK:			    .word 0xFFFF7FFF
PLL_CLKSRC_MASK: 		    .word 0xFFFFFEFF  /* Mask the Clock Mode bit and it is programmble through the run script */
PLL_ENSRC_MASK:  		    .word 0xFFFFFFDF  /* Select the PLLEN source */
PLL_BYPASS_MASK: 		    .word 0xFFFFFFFE  /* Put the PLL in BYPASS, eventhough the device */
PLL_RESET_MASK:  		    .word 0xFFFFFFF7  /* Put the PLL in Reset Mode */
PLL_PWRUP_MASK:  		    .word 0xFFFFFFFD  /* PLL Power up Mask Bit  */
PLL_DISABLE_ENABLE_MASK:    .word 0xFFFFFFEF  /* Enable the PLL from Disable */

