/*
 * linux/include/asm-armnommu/arch-avm/memory.h
 *
 * Copyright (C) 2005 AVM Berlin
 *		mbahr@avm.de
 */

#ifndef __ASM_ARCH_MEMORY_H
#define __ASM_ARCH_MEMORY_H

/*--- #include <linux/config.h> ---*/

#define TASK_SIZE	(0x01a00000UL)
#define TASK_SIZE_26	TASK_SIZE

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define UBIK2_MEMORYCONFIGBASE               0x48000000

#define UBIK2_SBM0_INTERNAL_SRAM             0x20000000
#define UBIK2_SBM0_INTERNAL_NCS4             0x30000000
#define UBIK2_INTERNAL_SRAM_SIZE             0x4000
#define UBIK2_SBM0_NCS1                      0x08000000
#define UBIK2_NCS1_SIZE                      0x02000000

#define UBIK2_SBM2_INTERNAL_SRAM             0x00000000

/*-------------------------------------------------------------------------------------*\
 * Memory-Mapping der IO-Bereiche
\*-------------------------------------------------------------------------------------*/
struct _ubik2_ioarea_memorycontroller {
#define UBIK2_MC_BWSCON_DW0_SHIFT                (1)	     
#define UBIK2_MC_BWSCON_DW1_SHIFT                (4)	     
#define UBIK2_MC_BWSCON_WS1_SHIFT                (6)	     
#define UBIK2_MC_BWSCON_ST1_SHIFT                (7)	     
#define UBIK2_MC_BWSCON_DW2_SHIFT                (8)	     
#define UBIK2_MC_BWSCON_WS2_SHIFT                (10)	     
#define UBIK2_MC_BWSCON_ST2_SHIFT                (11)	     
#define UBIK2_MC_BWSCON_DW3_SHIFT                (12)	     
#define UBIK2_MC_BWSCON_WS3_SHIFT                (14)	     
#define UBIK2_MC_BWSCON_ST3_SHIFT                (15)	     
#define UBIK2_MC_BWSCON_DW4_SHIFT                (24)	     
#define UBIK2_MC_BWSCON_WS4_SHIFT                (26)	     
#define UBIK2_MC_BWSCON_ST4_SHIFT                (27)	     
#define UBIK2_MC_BWSCON_DW5_SHIFT                (28)	     
#define UBIK2_MC_BWSCON_WS5_SHIFT                (30)	     
#define UBIK2_MC_BWSCON_ST5_SHIFT                (31)	     
    volatile unsigned int MC_BWSCON;      /*--- 0x4800 0000 ---*/
#define UBIK2_MC_BANKCON_MT_SRAM        (0 << 15) 	    
#define UBIK2_MC_BANKCON_MT_FPMDRAM     (1 << 15) 	    
#define UBIK2_MC_BANKCON_MT_EDODRAM     (2 << 15) 	    
#define UBIK2_MC_BANKCON_MT_SDRAM       (3 << 15) 	    

/*--- nur SRAM/ROM (siehe MT-Bits!) ---*/
#define UBIK2_MC_BANKCON_PMC_SHIFT        (0) 	    
#define UBIK2_MC_BANKCON_TACP_SHIFT       (2) 	    
#define UBIK2_MC_BANKCON_TAH_SHIFT        (4) 	    
#define UBIK2_MC_BANKCON_TCOH_SHIFT       (6) 	    
#define UBIK2_MC_BANKCON_TACC_SHIFT       (8) 	    
#define UBIK2_MC_BANKCON_TOCS_SHIFT      (11) 	    
#define UBIK2_MC_BANKCON_TACS_SHIFT      (13) 	    

/*--- nur FPM/EDO DRAM ---*/
#define UBIK2_MC_BANKCON_TRCD_FPM_EDO_SHIFT       (4)  
#define UBIK2_MC_BANKCON_TCAS_SHIFT               (3)  
#define UBIK2_MC_BANKCON_TCP_SHIFT                (2)  
#define UBIK2_MC_BANKCON_CAN_SHIFT                (0)  

/*--- nur SDRAM ---*/
#define UBIK2_MC_BANKCON_TRCD_SDRAM_SHIFT         (2)  
#define UBIK2_MC_BANKCON_SCAN_SHIFT               (0)  
    volatile unsigned int MC_BANKCON0;    /*--- 0x4800 0004 ---*/
    volatile unsigned int MC_BANKCON1;    /*--- 0x4800 0008 ---*/
    volatile unsigned int MC_BANKCON2;    /*--- 0x4800 000C ---*/
    volatile unsigned int MC_BANKCON3;    /*--- 0x4800 0010 ---*/
    volatile unsigned int Reserved1[2];   /*--- 0x4800 0014 - 0x4800 0018 ---*/
    volatile unsigned int MC_BANKCON4;    /*--- 0x4800 001C ---*/
    volatile unsigned int MC_BANKCON5;    /*--- 0x4800 0020 ---*/
/*--- Read/Write	(S)DRAM Refresh Control register ---*/
#define UBIK2_MC_REFRESH_REFCNTR_SHIFT                      0
#define UBIK2_MC_REFRESH_TCHR_SHIFT                        16
#define UBIK2_MC_REFRESH_TRC_SHIFT                         18
#define UBIK2_MC_REFRESH_TRP_SHIFT                         20
#define UBIK2_MC_REFRESH_TREFMD                         (1 << 22)
#define UBIK2_MC_REFRESH_REFEN                          (1 << 23)
    volatile unsigned int MC_REFRESH;     /*--- 0x4800 0024 ---*/
/*--- Read/Write	Bankgröße Konfigurationsregister ---*/
#define UBIK2_MC_BANKSIZE_MEMMAP_SHIFT                      0
#define UBIK2_MC_BANKSIZE_SCLK_EN                        (1 << 4)
#define UBIK2_MC_BANKSIZE_SCKE_EN                        (1 << 5)
#define UBIK2_MC_BANKSIZE_BUSRT_EN                       (1 << 7)
    volatile unsigned int MC_BANKSIZE;    /*--- 0x4800 0028 ---*/
/*--- Read/Write	Mode register SDRAM Bank 4	---*/
#define UBIK2_MC_MRSRB_BL_SHIFT         (0)      
#define UBIK2_MC_MRSRB_CL_SHIFT         (4)      
    volatile unsigned int MC_MRSRB4;      /*--- 0x4800 002C ---*/
    volatile unsigned int MC_MRSRB5;      /*--- 0x4800 0030 ---*/
};

/*
 * This decides where the kernel will search for a free chunk of vm
 * space during mmap's.
 */

#define PHYS_OFFSET	(CONFIG_DRAM_BASE)
#define PAGE_OFFSET 	(PHYS_OFFSET)
#define END_MEM     	(CONFIG_DRAM_BASE + CONFIG_DRAM_SIZE)

#define __virt_to_phys(vpage) ((unsigned long) (vpage))
#define __phys_to_virt(ppage) ((unsigned long) (ppage))
#define __virt_to_bus(vpage) ((unsigned long) (vpage))
#define __bus_to_virt(ppage) ((unsigned long) (ppage))

#if defined(UBIK2_DECLARE_CONST)
/*--- 0x48000000 ---*/
struct _ubik2_ioarea_memorycontroller *const ubik2_ioarea_memorycontroller = (struct _ubik2_ioarea_memorycontroller *const)UBIK2_MEMORYCONFIGBASE;
#else/*--- #if defined(UBIK2_DECLARE_CONST) ---*/
extern struct _ubik2_ioarea_memorycontroller *const ubik2_ioarea_memorycontroller;
#endif/*--- #else ---*//*--- #if defined(UBIK2_DECLARE_CONST) ---*/

#endif /*  __ASM_ARCH_MEMORY_H */
