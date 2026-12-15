/*-------------------------------------------------------------------------------------*\
 *  linux/arch/armnommu/mach-avm/hw_init.c
 *
 *  Copyright (C) 2005 AVM Berlin
 *  mbahr@avm.de
 *
 *  uClinux kernel startup code for ubik2
 *  which has no proper bootloader for linux startup
 *  because of XIP.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*-------------------------------------------------------------------------------------*/

#define UBIK2_DECLARE_CONST
#include <asm/hardware.h>
#include <asm/memory.h>
#undef UBIK2_DECLARE_CONST

#define TESTVALUE1  0x12345678
#define TESTVALUE2  0x5555AAAA

#include "urlader_config.h"
#define CONFIG_DRAM_SIZE    SDRAM_SIZE
#define CONFIG_FLASH_SIZE   FLASH_SIZE

struct _ArmVectors {
        unsigned int LoadPc[8];
        unsigned int Vectors[8];
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void _start(void);
extern void Undef_Function(void);
extern void Prefetch_Abort_Function(void);
extern void Data_Abort_Function(void);
extern void FastInterrupt_Function(void);

void Vectors_Init(void) {
    unsigned int Count;
    struct _ArmVectors *ArmVectors = (struct _ArmVectors *)0;

#ifdef NDEBUG
    for(Count = 0 ; Count < 8 ; Count++) {
        ArmVectors->LoadPc[Count]  = 0xE59FF018;   /*---- LDR pc, [pc, #Vector - . - 8] ---*/
    }
#else
    for(Count = 7 ; Count < 8 ; Count++) {
        ArmVectors->LoadPc[Count]  = 0xE59FF018;   /*---- LDR pc, [pc, #Vector - . - 8] ---*/
    }
#endif
    for(Count = 0 ; Count < 8 ; Count++) {
        switch(Count) {
            case 0:  /*--- Vector 0x00 RESET ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 1:  /*--- Vector 0x04 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Undef_Function;
                break;
            case 2:  /*--- Vector 0x08 SWI ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 3:  /*--- Vector 0x0C ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Prefetch_Abort_Function;
                break;
            case 4:  /*--- Vector 0x10 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)Data_Abort_Function;
                break;
            case 5:  /*--- Vector 0x14 ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 6:  /*--- Vector 0x18 IRQ ---*/
                ArmVectors->Vectors[Count] = (unsigned int)_start;
                break;
            case 7:  /*--- Vector 0x1C FIQ ---*/
                ArmVectors->Vectors[Count] = (unsigned int)FastInterrupt_Function;
                break;
        }
    }
}

#if 0
/*-------------------------------------------------------------------------------------*\
 * Bandbreite: 0 - 32 MByte
 * Daraus resultiert: 
 * - Funktion braucht Stack !!!
 * - es ist nicht möglich hier schon globale Daten abzulegen !!!!
 * - keine Unterfunktionen möglich (evtl. falsche Addressreferenz, falls Code noch nicht an 
 *   Linkbase kopiert)  
\*-------------------------------------------------------------------------------------*/
static __inline__ unsigned int GetMemorySize(unsigned int start) {
    volatile unsigned int *Testvalue1, *Testvalue2;
    register unsigned int Savedvalue1, Savedvalue2;

	if (start < sizeof(unsigned int)/2) {
		start = sizeof(unsigned int)/2; /* ab adresse 0 */
	}

    for(; start < 24; start++) {

        Testvalue1 = (unsigned int *)(CONFIG_DRAM_BASE + (1U << start) - sizeof(unsigned int));
        Savedvalue1 = *Testvalue1;
        *Testvalue1 = TESTVALUE1;

        Testvalue2 = (unsigned int *)(CONFIG_DRAM_BASE + (1U << (start+1)) - sizeof(unsigned int));
        Savedvalue2 = *Testvalue2;
        *Testvalue2 = TESTVALUE2;

        if(*Testvalue1 == *Testvalue2 && *Testvalue2 == TESTVALUE2) {
            /*--- Grenze gefunden, da beide Werte identisch! ---*/
            *Testvalue1 = Savedvalue1;
            return (1U << start);
        }
        if(!(*Testvalue1 == TESTVALUE1 && *Testvalue2 == TESTVALUE2)) {
            /*--- da stimmt was allgemein nicht ! ---*/
            return 0;
        }
        /*--- restor der herkömmlichen Werte ---*/
        *Testvalue1 = Savedvalue1;
        *Testvalue2 = Savedvalue2;
    }
    /*--- mindestens 32 MByte ---*/
    return (1U << (start+1));
}
#endif

/*-------------------------------------------------------------------------------------*\
 *  SDRAM-Groesse   32 MByte    8 MByte
 *  Refreshcounter  8192        4096         
 * **************************************************************************************  
 * Werte wenn Refresh funktioniert, also wenn MPU aus  
 * Reloadwert = (2049) - ((64 ms / Refreshcounter) * CPU_Taktdauer)
 * Reloadwert = (2049) - (CPU_Clock / 64000) bei 8MByte
 * Reloadwert = (2049) - (CPU_Clock / 128000) bei 32MByte
 *  
 * Fall: Refreshcounter= 4096, Taktdauer = 21 ns (48 MHz)
 * Reloadwert = 0x513   
\*-------------------------------------------------------------------------------------*/
#define SDRAM_REFRESHCOUNTER_48MHz      0x513 /* immer als fester wert, da sehr es zeitig im Bootcode aufgerufen wird */
#define SDRAM_REFRESHCOUNTER (2049 - (GetCPU_Clock() / 64000))
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

	unsigned int clock = UBIK2_SYSTEM_CLOCK;
	if (ubik2_ioarea_systemservices->CLKCONFIG.Register & UBIK2_CLKCONFIG_CLK_CLKSW) {
		unsigned int m,s,p;
		s = ubik2_ioarea_systemservices->PLLCONFIG.Register;
		m = ((s & 0x0000ff00) >> 8) + 8;
		p = (((s & 0x000000fc) >> 2) + 2) << (s & 0x00000003); /* s ist 2 hoch S */
		clock = (m * clock)/p;
	}
	return clock;
}


/*-------------------------------------------------------------------------------------*\
 * liefert DRAM_SIZE
\*-------------------------------------------------------------------------------------*/
unsigned Hardware_Init(void) {
    volatile unsigned int *Testvalue;
    unsigned int RomConfig;
    
    /*--- Irqs initial aus !! ---*/
    ubik2_ioarea_systemservices->IEN_IRQ.Register     = 0;
    ubik2_ioarea_systemservices->IEN_FIRQ.Register    = 0;

    RomConfig = (ubik2_ioarea_systemservices->BOOTCONFIG.Register >> UBIK2_BOOTCONFIG_CFG_SHIFT) ? 1 : 0;    /*--- 16 oder 8 Bit ---*/

    ubik2_ioarea_systemservices->CLKCONFIG.Register = 0;

    /*--- nach Setzen des ClkSw-Bits immer 5 nops !! ---*/
    __asm__ ("nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t" : :
            );

    ubik2_ioarea_systemservices->PLLCONFIG.Register    = 0x0000751B;     /*--- 48.00000 MHz ---*/

    /*--- wait for 310 us until pll stable ---*/
    {
        register unsigned int Test = 0x4000;
        while(Test--);
    }

    ubik2_ioarea_systemservices->CLKCONFIG.Register  = UBIK2_CLKCONFIG_CLK_CLKSW  |   
                            UBIK2_CLKCONFIG_DCHCLK_EN  |
                            UBIK2_CLKCONFIG_BCHCLK_EN  |
                            UBIK2_CLKCONFIG_ISDNCLK_EN |
                            UBIK2_CLKCONFIG_USBCLK_EN  |
                            UBIK2_CLKCONFIG_TIMCLK_EN;   /*--- PLL-Takt an + externe Takte an ---*/

    /*--- nach Setzen des ClkSw-Bits immer 5 nops !! ---*/
    __asm__ ("nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t" : :
            );

    ubik2_ioarea_memorycontroller->MC_BWSCON   = 
        /* FLASH */
        (RomConfig << UBIK2_MC_BWSCON_DW0_SHIFT) |      /*--- Datenbusbreite Bank 0 Wert aus Config ---*/

        /*--- SRAM 16 Bit ---*/
        (RomConfig << UBIK2_MC_BWSCON_DW4_SHIFT) |      /*--- Datenbusbreite Bank 4 Wert aus Config ---*/
        (1 << UBIK2_MC_BWSCON_ST4_SHIFT) |              /*--- UB/LB Enable Bank 4 ---*/
        0;  


    /*--- (S)DRAM schon initialisiert ? ---*/
    if (!(ubik2_ioarea_memorycontroller->MC_BANKCON4 & UBIK2_MC_BANKCON_MT_SDRAM)) { 
        ubik2_ioarea_memorycontroller->MC_REFRESH = 0;

        if ((ubik2_ioarea_memorycontroller->MC_BANKCON0 == 0x2C50) &&
            (ubik2_ioarea_memorycontroller->MC_BANKCON0 == 0x4210)) {

            /* FLASH bis 48MHz 100ns, bis 55MHz 90ns, bis 62 MHz 80ns, bis 66 MHz 70ns */
            /* bei aufeinanderfolgenden Readzugriffen auf zwei unterschiedliche CS ist immer ein Leertakt */
            /* bei aufeinanderfolgenden Read/Writezugriffen immer 2 Leertakte */
            /* Achtung: der WE ist IMMER 0,5 Takte zu kuerzer als programmiert */
            /* Achtung: ohne TOCS wird der OE auch ohne Pagemode bei zwei auf einander folgenden Zugriffen nicht deaktiviert */
            /*          WR wird immer bei zwei auf einander folgenden Zugriffen deaktiviert */
            /* 			bei READ und Pagemode wird der OE bei den Bursts nicht deaktiviert */
            /* 			bei WRITE und nicht Pagemode wird der CS immer nach 32 Bit 1 Takt  deaktiviert */
            ubik2_ioarea_memorycontroller->MC_BANKCON0 = 
                            (0 << UBIK2_MC_BANKCON_PMC_SHIFT)  |     
                            (0 << UBIK2_MC_BANKCON_TACP_SHIFT) |     
                            (1 << UBIK2_MC_BANKCON_TAH_SHIFT)  |   /* 1 Takt address hold after CS deakt */
                            (0 << UBIK2_MC_BANKCON_TCOH_SHIFT) |
                            (3 << UBIK2_MC_BANKCON_TACC_SHIFT) |   /* 4 Takte access */    
                            (1 << UBIK2_MC_BANKCON_TOCS_SHIFT) |   /* 1 Takt wait after CS akt before RD/WR akt */
                            (0 << UBIK2_MC_BANKCON_TACS_SHIFT);    /* no address setup before CS */

            /*--- eine led einschalten ---*/
            ubik2_ioarea_systemservices->GPIO.GPDIR[1] = 1;
            ubik2_ioarea_systemservices->GPIO.GPSET[1] = 1;
        
            /* SRAM bis 57MHz 70ns */
            /* bei aufeinanderfolgenden Readzugriffen auf zwei unterschiedliche CS ist immer ein Leertakt */
            /* bei aufeinanderfolgenden Read/Writezugriffen immer 2 Leertakte */
            /* Achtung: der WE ist IMMER 0,5 Takte zu kuerzer als programmiert */
            ubik2_ioarea_memorycontroller->MC_BANKCON4 = 
                            UBIK2_MC_BANKCON_MT_SRAM  |
                            (3 << UBIK2_MC_BANKCON_PMC_SHIFT)  |   /* 16 Datenworte Pagemode */ 
                            (2 << UBIK2_MC_BANKCON_TACP_SHIFT) |   /* 4 Takte acces im Pagemode */ 
                            (0 << UBIK2_MC_BANKCON_TAH_SHIFT)  |
                            (0 << UBIK2_MC_BANKCON_TCOH_SHIFT) |   
                            (3 << UBIK2_MC_BANKCON_TACC_SHIFT) |   /* 4 Takte access */    
                            (0 << UBIK2_MC_BANKCON_TOCS_SHIFT) | 
                            (0 << UBIK2_MC_BANKCON_TACS_SHIFT);    /* no address setup before CS */
    
            /* hier SRAM (wenn wirklich kein SDRAM verwendet), damit der memctrl keine Refreshzyklen ausfuehrt */
            ubik2_ioarea_memorycontroller->MC_BANKCON5 = 
                            UBIK2_MC_BANKCON_MT_SRAM                |
                            (3 << UBIK2_MC_BANKCON_PMC_SHIFT)  |   /* 16 Datenworte Pagemode */ 
                            (2 << UBIK2_MC_BANKCON_TACP_SHIFT) |   /* 4 Takte acces im Pagemode */ 
                            (0 << UBIK2_MC_BANKCON_TAH_SHIFT)  |
                            (0 << UBIK2_MC_BANKCON_TCOH_SHIFT) |   
                            (3 << UBIK2_MC_BANKCON_TACC_SHIFT) |   /* 4 Takte access */    
                            (0 << UBIK2_MC_BANKCON_TOCS_SHIFT) | 
                            (0 << UBIK2_MC_BANKCON_TACS_SHIFT);    /* no address setup before CS */

           /*--- Erkennung von SRAM/SDRAM Bank4 automatisch ---*/ 
           Testvalue = (unsigned int *)0x10000000;
           *Testvalue  = TESTVALUE1;

           if(*Testvalue != TESTVALUE1) {
                /*--- dann wohl (S)DRAM ---*/     
                /*--- FIXME: Banksize spaeter auf 8 MByte !!! ---*/
                ubik2_ioarea_memorycontroller->MC_BANKSIZE = (0 << UBIK2_MC_BANKSIZE_MEMMAP_SHIFT);

                ubik2_ioarea_memorycontroller->MC_MRSRB4   = (0 << UBIK2_MC_MRSRB_BL_SHIFT) |
                                                             (2 << UBIK2_MC_MRSRB_CL_SHIFT);

                ubik2_ioarea_memorycontroller->MC_MRSRB5   = (0 << UBIK2_MC_MRSRB_BL_SHIFT) |
                                                         (2 << UBIK2_MC_MRSRB_CL_SHIFT);

                /*--- Fast Page Mode DRAM Initialisierung  50ns bis 60 MHz (Bank 4) ---*/
                ubik2_ioarea_memorycontroller->MC_BANKCON4 = UBIK2_MC_BANKCON_MT_FPMDRAM          |	/* nur FPM, damit geht auch EDO */
                                                         (1 << UBIK2_MC_BANKCON_TRCD_FPM_EDO_SHIFT) |	/* 2 Takte RAS to CAS */
                                                         (0 << UBIK2_MC_BANKCON_TCAS_SHIFT)		  |	    /* 1 Takt CAS Puls */
                                                         (0 << UBIK2_MC_BANKCON_TCP_SHIFT)		  |	    /* 1 Takt CAS Precharge */
                                                         (1 << UBIK2_MC_BANKCON_CAN_SHIFT);			    /* 9 Column Addresses */

                *Testvalue     = TESTVALUE1;
                *(Testvalue+1) = TESTVALUE2;
                if((*Testvalue != TESTVALUE1) || (*(Testvalue+1) != TESTVALUE2)) { /* kein DRAM Test auf SDRAM */

                    /*--- SDRAM Initialisierung (Bank 4) ---*/
                    ubik2_ioarea_memorycontroller->MC_BANKCON4 = UBIK2_MC_BANKCON_MT_SDRAM |
                                   (0 << UBIK2_MC_BANKCON_TRCD_SDRAM_SHIFT) |
                                   /*--- 16/32MB: (1 << UBIK2_MC_BANKCON_SCAN_SHIFT); ---*/
                                   /*--- 8MB: (0 << UBIK2_MC_BANKCON_SCAN_SHIFT); ---*/
                                   (0 << UBIK2_MC_BANKCON_SCAN_SHIFT);

                    ubik2_ioarea_memorycontroller->MC_MRSRB4   = (0 << UBIK2_MC_MRSRB_BL_SHIFT) |
                                       (2 << UBIK2_MC_MRSRB_CL_SHIFT);

                    ubik2_ioarea_memorycontroller->MC_MRSRB5   = (0 << UBIK2_MC_MRSRB_BL_SHIFT) |
                                       (2 << UBIK2_MC_MRSRB_CL_SHIFT);

                    *Testvalue     = TESTVALUE1;
                    *(Testvalue+1) = TESTVALUE2;
                    if((*Testvalue != TESTVALUE1) || (*(Testvalue+1) != TESTVALUE2)) {
                        /* UPS!! auch kein SDRAM? erst mal wieder 70ns SRAM konfigurieren */
                        ubik2_ioarea_memorycontroller->MC_BANKCON4 = UBIK2_MC_BANKCON_MT_SRAM  |
                                   (3 << UBIK2_MC_BANKCON_PMC_SHIFT)  |     
                                   (2 << UBIK2_MC_BANKCON_TACP_SHIFT) |     
                                   (0 << UBIK2_MC_BANKCON_TAH_SHIFT)  |    
                                   (0 << UBIK2_MC_BANKCON_TCOH_SHIFT) |   
                                   (3 << UBIK2_MC_BANKCON_TACC_SHIFT) |  
                                   (0 << UBIK2_MC_BANKCON_TOCS_SHIFT) | 
                                   (0 << UBIK2_MC_BANKCON_TACS_SHIFT) |
                                   0;
                    }
                }
            }
	        /*--- else ubik2_ioarea_systemservices->GPSET[0] = (1U << (LED3)); ---*/ /* LED3 only -> SRAM */
            /*--- Achtung Klammern beachten; Hier nix mehr rein! ---*/
        } /*--- if ((*(UBIK2_MC_BANKCON0) == 0x00002C50) && (*(UBIK2_MC_BANKCON4) == 0x00004210)) { ---*/ 
    }

	if(ubik2_ioarea_memorycontroller->MC_BANKCON4 & UBIK2_MC_BANKCON_MT_SDRAM) { /* sowohl SDRAM, FastPage DRAM oder EDO DRAM*/
		/*--- falls (S)DRAM, das Refresh wohl 0 (da manuell) -> hier erst mal wieder anschalten !!!! ---*/ 
		ubik2_ioarea_memorycontroller->MC_REFRESH  = UBIK2_MC_REFRESH_REFEN |
                                                     /*--- 48Mhz/68Mhz: ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  | ---*/
                                                     ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
                                                     /*--- 48Mhz: ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  | ---*/
                                                     /*--- 68Mhz: ( 1 << UBIK2_MC_REFRESH_TRC_SHIFT)  | ---*/
                                                     ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
                                                     ( 0 << UBIK2_MC_REFRESH_TCHR_SHIFT) |
                                                     ( SDRAM_REFRESHCOUNTER_48MHz << UBIK2_MC_REFRESH_REFCNTR_SHIFT);

		/*--- if ((ubik2_ioarea_memorycontroller->MC_BANKCON4 & UBIK2_MC_BANKCON_MT_SDRAM) == UBIK2_MC_BANKCON_MT_SDRAM) { ---*/
			/*--- ubik2_ioarea_systemservices->GPIO.GPSET[0] = (1U << (LED3)) ; ---*/ /* LED3 + LED2 -> SDRAM; LED2 only DRAM */
		/*--- } ---*/
		/*--- ubik2_ioarea_systemservices->GPIO.GPSET[0]     = (1U << (LED2)); ---*/  /* LED3 + LED2 -> SDRAM; LED2 only DRAM */
    }

    return DRAM_BASE_ADDRESS;
	/*--- return GetMemorySize(16); ---*/ /* ab 64 kB */
}

/*-------------------------------------------------------------------------------------*\
 * UBIK2 MPU
 * 2005 (AVM) by Mario Bahr
\*-------------------------------------------------------------------------------------*/

#include <asm/hardware.h>
#define UBIK2_DECLARE_CONST
#include <asm/memory.h>
#undef UBIK2_DECLARE_CONST
#ifndef URLADER
#include <asm/system.h>
#endif /*--- #ifndef URLADER ---*/

/*-------------------------------------------------------------------------------------*\
   MPU Register 
\*-------------------------------------------------------------------------------------*/
#define MPU_CP                       p15        // Define identifier for MPU

/*-------------------------------------------------------------------------------------*\
 * ARM9 MPU ID Code Register
\*-------------------------------------------------------------------------------------*/
#define     ID_REGISTER                c0
#define     ID_SELECT_IDCODE            0
#define     ID_SELECT_CACHETYP          1

/*-------------------------------------------------------------------------------------*\
  ARM9 MPU CONTROL_REGISTER (1) 
\*-------------------------------------------------------------------------------------*/
#define CONTROL_REGISTER               c1
#define CONTROL_SELECT                  0

#define CONTROL_REGISTER_SBO                             (0xF << 3) /*--- should be one ---*/
#define CONTROL_REGISTER_INSTRUCTION_TCM_LOADMODE         (1 << 19)
#define CONTROL_REGISTER_INSTRUCTION_TCM_ENABLE           (1 << 18)
#define CONTROL_REGISTER_DATA_TCM_LOADMODE                (1 << 17)
#define CONTROL_REGISTER_DATA_TCM_ENABLE                  (1 << 16)
#define CONTROL_REGISTER_DISABLE_LOADING_TBIT             (1 << 15)
#define CONTROL_REGISTER_ROUNDROBIN_REPLACEMENT           (1 << 14)
#define CONTROL_REGISTER_ALTERNATE_VECTORSELECT           (1 << 13)
#define CONTROL_REGISTER_INSTRUCTION_CACHE_ENABLE         (1 << 12)
#define CONTROL_REGISTER_BIGENDIAN                        (1 << 7)  /*--- not for UBIK2 !! ---*/
#define CONTROL_REGISTER_DATACACHE_ENABLE                 (1 << 2)
#define CONTROL_REGISTER_PROTECTIONUNIT_ENABLE            (1 << 0)

/*-------------------------------------------------------------------------------------*\
   ARM9 MPU Cache Register (2)
\*-------------------------------------------------------------------------------------*/
#define CACHE_CONFIGURATION_REGISTER                 c2
#define CACHE_CONFIGURATION_SELECT_DATA               0
#define CACHE_CONFIGURATION_SELECT_INSTRUCTION        1

#define CACHEABLE_CACHE(Area)            (0x1 << Area)
#define CACHEABLE_MASK(Area)             (0x1 << Area)
#define CACHEABLE_NO_CACHE(Area)         (0x0 << Area)

/*-------------------------------------------------------------------------------------*\
   ARM9 MPU WB Register (3)
\*-------------------------------------------------------------------------------------*/
#define WRITE_BUFFER_CONTROL_REGISTER                   c3
#define WRITE_BUFFER_SELECT                              0

#define BUFFERABLE(Area)            (0x1 << Area)
#define NO_BUFFERABLE(Area)         (0x0 << Area)


/*-------------------------------------------------------------------------------------*\
   ARM9 MPU Access Permission Register (5)
\*-------------------------------------------------------------------------------------*/
#define ACCESS_PERMISSION_REGISTER                     c5 
#define ACCESS_PERMISSION_SELECT_DATA                   2
#define ACCESS_PERMISSION_SELECT_INSTRUCTION            3

#define ACCESS_PERMISSION_ALL_NO_ACCESS(Area)     (0x00 << ((Area) << 2))
#define ACCESS_PERMISSION_SYS_RW_ACCESS(Area)     (0x01 << ((Area) << 2))
#define ACCESS_PERMISSION_USR_RW_ACCESS(Area)     (0x02 << ((Area) << 2))
#define ACCESS_PERMISSION_ALL_RW_ACCESS(Area)     (0x03 << ((Area) << 2))
#define ACCESS_PERMISSION_SYS_RO_ACCESS(Area)     (0x05 << ((Area) << 2))
#define ACCESS_PERMISSION_ALL_RO_ACCESS(Area)     (0x06 << ((Area) << 2))
#define ACCESS_PERMISSION_MASK(Area)              (0x0F << ((Area) << 2))

#define _GET_ACCESS_PERMISSION(Value, Area)       (((Value) >> ((Area) << 2)) & 0x7)
/*--- return 0 no access, 1 ro, 2 rw - nur SYS!! ---*/
#define GET_ACCESS_PERMISSION(Value, Area)        \
                                                  _GET_ACCESS_PERMISSION(Value, Area) == 1 || \
                                                  _GET_ACCESS_PERMISSION(Value, Area) == 3 ? 2 : \
                                                  _GET_ACCESS_PERMISSION(Value, Area) == 5 || \
                                                  _GET_ACCESS_PERMISSION(Value, Area) == 6 ? 1 : 0;

/*-------------------------------------------------------------------------------------*\
   ARM9 MPU Protection Region Base and Size Register (6)
\*-------------------------------------------------------------------------------------*/
#define MEMORY_AREA_REGISTER         c6
#define MEMORY_AREA_REG2(area)       c##area
#define MEMORY_AREA_SELECT           0

#define MEMORY_AREA_SET(BaseAddr, Size, Enable)     ((BaseAddr & ~((1 << 12) - 1)) | (Size << 1) | Enable)
#define MEMORY_AREA_ENABLE       0x01
#define MEMORY_AREA_DISABLE      0x00

#define MEMORY_AREA_GET(Value, BaseAddr, Size, Enable)  {BaseAddr = (Value) & ~((1 << 12) - 1); Size = (((Value) >> 1) & 0x1F), Size = Size == 31 ? (unsigned int)(-1) : Size < 0xB ? 0 : (1 << (Size + 1)); Enable = Value & 1;}

#define MEMORY_AREA_4KB          0x0B
#define MEMORY_AREA_8KB          0x0C
#define MEMORY_AREA_16KB         0x0D 
#define MEMORY_AREA_32KB         0x0E 
#define MEMORY_AREA_64KB         0x0F 
#define MEMORY_AREA_128KB        0x10 
#define MEMORY_AREA_256KB        0x11 
#define MEMORY_AREA_512KB        0x12 

#define MEMORY_AREA_1MB          0x13 
#define MEMORY_AREA_2MB          0x14 
#define MEMORY_AREA_4MB          0x15 
#define MEMORY_AREA_8MB          0x16 
#define MEMORY_AREA_16MB         0x17 
#define MEMORY_AREA_32MB         0x18 
#define MEMORY_AREA_64MB         0x19 
#define MEMORY_AREA_128MB        0x1A 
#define MEMORY_AREA_256MB        0x1B 
#define MEMORY_AREA_512MB        0x1C 

#define MEMORY_AREA_1GB          0x1D 
#define MEMORY_AREA_2GB          0x1E 
#define MEMORY_AREA_4GB          0x1F 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
__inline__ unsigned int MemoryArea(unsigned int Size) {
     unsigned int i = (MEMORY_AREA_4KB);
     while(((Size) >> (i + 2)) == 1) {     
         i++;
     }
     return i;
}

/*-------------------------------------------------------------------------------------*
   ARM9 MPU Cache Operation Register (7)
\*-------------------------------------------------------------------------------------*/
#define CACHE_OPERATION_REGISTER                                  c7
#define CACHE_OPERATION_REG2_FLUSH_INSTRUCTION_CACHE              c5
#define CACHE_OPERATION_REG2_FLUSH_DATA_CACHE                     c6
#define CACHE_OPERATION_REG2_CLEAN_DATA_CACHE                    c10
#define CACHE_OPERATION_REG2_CLEAN_AND_FLUSH_DATA_CACHE          c14
#define CACHE_OPERATION_REG2_WAIT_FOR_INTERRUPT                   c0
#define CACHE_OPERATION_SELECT_FLUSH                               0  
#define CACHE_OPERATION_CLEAN_AND_FLUSH_ADDRESS                    1
#define CACHE_OPERATION_CLEAN_AND_FLUSH_INDEX                      2
#define CACHE_OPERATION_DRAIN_WRITE_BUFFER_INDEX                   4                          
#define CACHE_OPERATION_WAIT_FOR_INTERRUPT_INDEX                   4
/*--- noch differenzierter -> ARM946E-S Manual ---*/

/*-------------------------------------------------------------------------------------*
   ARM9 MPU Cache Lockdown & Tightly-coupled Memory (TCM) Register (9)
\*-------------------------------------------------------------------------------------*/
#define TCM_OPERATION_REGISTER                        c9
#define TCM_OPERATION_REG2_LOCKDOWN                   c0
#define TCM_OPERATION_REG2_TCM                        c1
/*--- ... ---*/

#define CACHE_DLINESIZE         32

/*-------------------------------------------------------------------------------------*\

    7   internal sram - vector                  16 KByte               rw data + instruction cache     
    6   i/o 2 (0x8000 0000)                      8 KByte               rw no cache
    5   i/o 1 (0x4800 0000)                     32 KByte               rw no cache
    4   flash (0x2000 0000)                      2 MByte               rw no cache 
    3   no access                                4 GByte               disabled  
    2   external s(d)ram  (0x1000 0000)        128/512/8192 KByte      rw data + instruction cache    
    1   external sram  (0x0800 0000 - SBM=0)   128 kByte  (nicht ASIC) disabled
    0   disabled
\*-------------------------------------------------------------------------------------*/
#define MEMORY_AREA_7        MEMORY_AREA_SET(0x00000000, MEMORY_AREA_16KB,  MEMORY_AREA_ENABLE);
#define MEMORY_AREA_6        MEMORY_AREA_SET(0x80000000, MEMORY_AREA_8KB,   MEMORY_AREA_ENABLE);
#define MEMORY_AREA_5        MEMORY_AREA_SET(0x48000000, MEMORY_AREA_32KB,  MEMORY_AREA_ENABLE);
#define MEMORY_AREA_4        MEMORY_AREA_SET(FLASH_BASE_ADDRESS, MEMORY_AREA_2MB,   MEMORY_AREA_ENABLE);
#define MEMORY_AREA_3        MEMORY_AREA_SET(0x00000000, MEMORY_AREA_4GB,   MEMORY_AREA_DISABLE); 
#define MEMORY_AREA_2        MEMORY_AREA_SET(DRAM_BASE_ADDRESS,  MEMORY_AREA_8MB, MEMORY_AREA_ENABLE);
#define MEMORY_AREA_1        MEMORY_AREA_SET(0x08000000, MEMORY_AREA_128KB, MEMORY_AREA_DISABLE);
#define MEMORY_AREA_0        MEMORY_AREA_SET(0x00000000, MEMORY_AREA_16KB,  MEMORY_AREA_DISABLE);

/*-------------------------------------------------------------------------------------*\
 * Hiermit wird die Protection, aber noch nicht der Cache angeschaltet
 * (wegen SDRAM-Refresh-Fixing)
 * Es wird sich aber der Inhalt des Refreshregisters gemerkt - Synonym ob SRAM oder SDRAM
 * Das Refreshregister wird in Hardware_Init() entsprechend detektierter Hardware gesetzt
\*-------------------------------------------------------------------------------------*/
void MPU_Init(void) {
	unsigned int Interrupt_Mask, DisableIrq;
	unsigned int FInterrupt_Mask;
    unsigned int Value;

    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_IRQ;
	DisableIrq = 0;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(Interrupt_Mask) :             /*--- Output ---*/
                                     "r"(DisableIrq), "r"(Value)        /*--- Input ---*/    
            );

	DisableIrq = 0;
    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_FIRQ;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(FInterrupt_Mask):            /*--- Output ---*/         
                                     "r"(DisableIrq), "r"(Value));     /*--- Input ---*/
    /*---------------------------------------------------------------------------------*\
        MPU abschalten
    \*---------------------------------------------------------------------------------*/
    Value = CONTROL_REGISTER_SBO;
       /*--- mcr MPU_CP, 0, Value, CONTROL_REGISTER, c0, CONTROL_SELECT ---*/
    __asm__("mcr p15, 0, %0, c1, c0, 0\n\t" :                            /*--- no Output ---*/                    
                                            : "r"(Value));               /*--- Input ---*/

    /*---------------------------------------------------------------------------------*\
     * Groesse/Baseaddress der Memory-areas definieren
    \*---------------------------------------------------------------------------------*/
    Value = MEMORY_AREA_7;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(7), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c7, 0\n\t":                             /*--- no Output ---*/ 
                                           : "r"(Value));                /*--- Input ---*/       

    Value = MEMORY_AREA_6;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(6), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c6, 0\n\t":  /*--- no Output ---*/ 
                                           : "r"(Value));

    Value = MEMORY_AREA_5;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(5), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c5, 0\n\t":/*--- no Output ---*/ 
                                           :  "r"(Value));

    Value = MEMORY_AREA_4;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(4), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c4, 0\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    Value = MEMORY_AREA_3;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(3), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c3, 0\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));
    
    Value = MEMORY_AREA_2;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(2), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c2, 0\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    Value = MEMORY_AREA_1;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(1), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c1, 0\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    Value = MEMORY_AREA_0;
    /*--- mcr MPU_CP, 0, Value, MEMORY_AREA_REGISTER, MEMORY_AREA_REG2(0), MEMORY_AREA_SELECT ---*/
    __asm__("mcr p15, 0, %0, c6, c0, 0\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    /*--- Zugriff der Areas festlegen ---*/ 
    Value = 
            ACCESS_PERMISSION_ALL_NO_ACCESS(0) |
            ACCESS_PERMISSION_ALL_NO_ACCESS(1) |
            ACCESS_PERMISSION_ALL_RW_ACCESS(2) |
            ACCESS_PERMISSION_ALL_RW_ACCESS(3) |
            /*--- ACCESS_PERMISSION_ALL_RO_ACCESS(4) | ---*/
            ACCESS_PERMISSION_ALL_RW_ACCESS(4) |
            ACCESS_PERMISSION_ALL_RW_ACCESS(5) |
            ACCESS_PERMISSION_ALL_RW_ACCESS(6) |
            ACCESS_PERMISSION_ALL_RW_ACCESS(7);

    /*--- mcr MPU_CP, 0, Value, ACCESS_PERMISSION_REGISTER, c0, ACCESS_PERMISSION_SELECT_DATA ---*/
    __asm__("mcr p15, 0, %0, c5, c0, 2\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    Value = 
            ACCESS_PERMISSION_ALL_NO_ACCESS(0) |
            ACCESS_PERMISSION_ALL_NO_ACCESS(1) |
            ACCESS_PERMISSION_ALL_RO_ACCESS(2) |
            ACCESS_PERMISSION_ALL_NO_ACCESS(3) |
            ACCESS_PERMISSION_ALL_RO_ACCESS(4) |
            ACCESS_PERMISSION_ALL_NO_ACCESS(5) |
            ACCESS_PERMISSION_ALL_NO_ACCESS(6) |
            ACCESS_PERMISSION_ALL_RO_ACCESS(7);

    /*--- mcr MPU_CP, 0, Value, ACCESS_PERMISSION_REGISTER, c0, ACCESS_PERMISSION_SELECT_INSTRUCTION ---*/
    __asm__("mcr p15, 0, %0, c5, c0, 3\n\t": /*--- no Output ---*/ 
                                           : "r"(Value));

    /*--- Write-Buffer festlegen ---*/
    Value = 
            NO_BUFFERABLE(0) |
            NO_BUFFERABLE(1) |
            BUFFERABLE(2) |
            NO_BUFFERABLE(3) |
            NO_BUFFERABLE(4) |
            NO_BUFFERABLE(5) |
            NO_BUFFERABLE(6) |
            BUFFERABLE(7);
    /*--- mcr MPU_CP, 0, Value, WRITE_BUFFER_CONTROL_REGISTER, c0, WRITE_BUFFER_SELECT ---*/
    __asm__("mcr p15, 0, %0, c3, c0, 0\n\t": /*--- no Output ---*/  
                                           : "r"(Value));

    /*--- Data-Buffer festlegen ---*/
    Value = 
            CACHEABLE_NO_CACHE(0) |
            CACHEABLE_NO_CACHE(1) |
            CACHEABLE_CACHE(2)    |
            CACHEABLE_NO_CACHE(3) |
            /*--- CACHEABLE_CACHE(4)    | ---*/
            CACHEABLE_NO_CACHE(4) |
            CACHEABLE_NO_CACHE(5) |
            CACHEABLE_NO_CACHE(6) |
            CACHEABLE_CACHE(7);

    /*--- mcr MPU_CP, 0, Value, CACHE_CONFIGURATION_REGISTER, c0, CACHE_CONFIGURATION_SELECT_DATA ---*/
    __asm__("mcr p15, 0, %0, c2, c0, 0\n\t": /*--- no Output ---*/   
                                           : "r"(Value));

    /*--- Instruction Cache festlegen ---*/
    Value = 
            CACHEABLE_NO_CACHE(0) |
            CACHEABLE_NO_CACHE(1) |
            CACHEABLE_CACHE(2)    |
            CACHEABLE_NO_CACHE(3) |
            /*--- CACHEABLE_CACHE(4)    | ---*/
            CACHEABLE_NO_CACHE(4) |
            CACHEABLE_NO_CACHE(5) |
            CACHEABLE_NO_CACHE(6) |
            CACHEABLE_CACHE(7);

    /*--- mcr MPU_CP, 0, Value, CACHE_CONFIGURATION_REGISTER, c0, CACHE_CONFIGURATION_SELECT_INSTRUCTION ---*/
    __asm__("mcr p15, 0, %0, c2, c0, 1\n\t": /*--- no Output ---*/  
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
     * Flush
    \*---------------------------------------------------------------------------------*/
    Value = 0;
    /*--- Flush Instruction-Cache ---*/ 
    /*--- mcr MPU_CP, 0, Value, CACHE_OPERATION_REGISTER, CACHE_OPERATION_REG2_FLUSH_INSTRUCTION_CACHE, CACHE_OPERATION_SELECT_FLUSH ---*/
    __asm__("mcr p15, 0, %0, c7, c5, 0\n\t": /*--- no Output ---*/
                                           : "r"(Value));

    /*--- Flush Data-Cache ---*/
    /*--- mcr MPU_CP, 0, Value, CACHE_OPERATION_REGISTER, CACHE_OPERATION_REG2_FLUSH_DATA_CACHE, CACHE_OPERATION_SELECT_FLUSH ---*/
    __asm__("mcr p15, 0, %0, c7, c6, 0\n\t": /*--- no Output ---*/
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        MPU einschalten kein Cache an wegen Refreshproblem
    \*---------------------------------------------------------------------------------*/
    /*--- Value = ---*/
            /*--- CONTROL_REGISTER_SBO | ---*/
            /*--- CONTROL_REGISTER_INSTRUCTION_CACHE_ENABLE | ---*/
            /*--- CONTROL_REGISTER_DATACACHE_ENABLE | ---*/
            /*--- CONTROL_REGISTER_PROTECTIONUNIT_ENABLE | ---*/ 
            /*--- 0; ---*/

    /*--- mcr MPU_CP, 0, Value, CONTROL_REGISTER, c0, CONTROL_SELECT ---*/
    /*--- __asm__("mcr p15, 0, %0, c1, c0, 0\n\t": ---*/ /*--- no Output ---*/
                                           /*--- : "r"(Value)); ---*/
    ubik2_ioarea_systemservices->IEN_IRQ.Register  = Interrupt_Mask;
    ubik2_ioarea_systemservices->IEN_FIRQ.Register = FInterrupt_Mask;
}

/*-------------------------------------------------------------------------------------*\
 * Achtung! MPU_Init muss unbedingt davor gemacht werden !!
 * Cache darf (im SDRAM-Fall) erst angeschaltet werden, wenn der FIRQ mit Refresh-Logik 
 * angeschaltet wurde
 * Hier wird der Refresh deshalb auch vorher disabled !!
\*-------------------------------------------------------------------------------------*/
void MPU_CacheOn(void) {
    unsigned int Value;

    /*--- Refresh und Cache vertragen sich nicht (muss manuell im z.B. FIRQ gemacht werden ---*/
	ubik2_ioarea_memorycontroller->MC_REFRESH &= ~UBIK2_MC_REFRESH_REFEN;
    /*---------------------------------------------------------------------------------*\
        MPU mit Cache anschalten
    \*---------------------------------------------------------------------------------*/
    Value =
            CONTROL_REGISTER_SBO |
            CONTROL_REGISTER_INSTRUCTION_CACHE_ENABLE |
            CONTROL_REGISTER_DATACACHE_ENABLE |
            CONTROL_REGISTER_PROTECTIONUNIT_ENABLE | 
            0;
    /*--- mcr MPU_CP, 0, Value, CONTROL_REGISTER, c0, CONTROL_SELECT ---*/
    __asm__("mcr p15, 0, %0, c1, c0, 0\n\t": /*--- no Output ---*/
                                           : "r"(Value));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void MPU_CacheOff(void) {
    
	unsigned int Interrupt_Mask, DisableIrq;
	unsigned int FInterrupt_Mask;
    register unsigned int Value = 0;

	DisableIrq = 0;
    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_IRQ;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(Interrupt_Mask) :             /*--- Output ---*/
                                     "r"(DisableIrq), "r"(Value)        /*--- Input ---*/    
            );

    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_FIRQ;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(FInterrupt_Mask):            /*--- Output ---*/         
                                     "r"(DisableIrq), "r"(Value));     /*--- Input ---*/

    Value = 0;
       /*--- mrc MPU_CP, 0, Value, ID_REGISTER, ID_REGISTER, ID_SELECT_CACHETYP ---*/
    __asm__("mcr p15, 0, %0, c1, c0, 1\n\t" :                            /*--- no Output ---*/                    
                                            : "r"(Value));               /*--- Input ---*/

    /*-------------------------------------------------------------------------------------*\
     * Clean + Flush Data Cache
    \*-------------------------------------------------------------------------------------*/
	Value = (Value >> 18) & 0x0F;
    if (Value >= 3) {
    	Value = 0x400 * (1 << (Value - 3));
		do {
			Value -= 0x20; /*--- jede Cacheline, Bit 0-4 shoud be zero ---*/
			do {
                /*--- mcr MPU_CP, 0, Value, CACHE_OPERATION_REGISTER, CACHE_OPERATION_REG2_CLEAN_AND_FLUSH_DATA_CACHE, CACHE_OPERATION_CLEAN_AND_FLUSH_INDEX ---*/ 
                __asm__("mcr p15, 0, %0, c7, c14, 2\n\t": /*--- no Output ---*/
                                                    : "r"(Value));
        		Value += (1 << 30); 
            } while (Value & (3U << 30)); /* 4 Segmente (4-fach Assozitivitaet) */
            /* oberste beiden Bits wieder geloescht */
        } while (Value);
    }
    Value = 0;

    /*--- Flush Instruction-Cache ---*/ 
    /*--- mcr MPU_CP, 0, Value, CACHE_OPERATION_REGISTER, CACHE_OPERATION_REG2_FLUSH_INSTRUCTION_CACHE, CACHE_OPERATION_SELECT_FLUSH ---*/
    __asm__("mcr p15, 0, %0, c7, c5, 0\n\t" : /*--- no Output ---*/
                                            : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        MPU abschalten
    \*---------------------------------------------------------------------------------*/
    Value = CONTROL_REGISTER_SBO;
    __asm__("mcr p15, 0, %0, c1, c0, 0\n\t": /*--- no Output ---*/
                                           : "r"(Value));


    /*--- Refresh einschalten & FIQ für Refresh ausschalten ---*/
    ubik2_ioarea_memorycontroller->MC_REFRESH |= UBIK2_MC_REFRESH_REFEN;
    FInterrupt_Mask &= ~UBIK2_IRQSTAT_ISDNSOF;

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Interrupt_Mask;
    ubik2_ioarea_systemservices->IEN_FIRQ.Register = FInterrupt_Mask;

}

#if 0
/*-------------------------------------------------------------------------------------*\
 * Achtung ! Bereich 4 muss Flash sein !!!
\*-------------------------------------------------------------------------------------*/
void MPU_DisableROMWrite(void) {
	unsigned int Interrupt_Mask, DisableIrq;
	unsigned int FInterrupt_Mask;
    unsigned int Value;
    unsigned int MPUStatus;

    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_IRQ;
	DisableIrq = 0;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(Interrupt_Mask) :             /*--- Output ---*/
                                     "r"(DisableIrq), "r"(Value)        /*--- Input ---*/    
            );

	DisableIrq = 0;
    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_FIRQ;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(FInterrupt_Mask):            /*--- Output ---*/         
                                     "r"(DisableIrq), "r"(Value));     /*--- Input ---*/

    /*---------------------------------------------------------------------------------*\
        MPU Status auslesen und anschliessend MPU aus
        im Bootcode (keine Irqs) war sie bereits aus
    \*---------------------------------------------------------------------------------*/
    __asm__("mrc p15, 0, %0, c1, c0, 0\n\t": "=r"(MPUStatus)
                                           : /* no Input */); 
    MPU_CacheOff();

    __asm__ ("nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t" : :
            );

    /*--- DebugPrintf("MPU_DisableROMWrite\n"); ---*/
    /*---------------------------------------------------------------------------------*\
        Permission auslesen
    \*---------------------------------------------------------------------------------*/
    __asm__("mrc p15, 0, %0, c5, c0, 2\n\t": "=r"(Value)
                                          : /* no Input */);
    Value &= ~ACCESS_PERMISSION_MASK(4);
    Value |= ACCESS_PERMISSION_ALL_RO_ACCESS(4);

    /*---------------------------------------------------------------------------------*\
        Bereich 4 jetzt RW
    \*---------------------------------------------------------------------------------*/
    __asm__("mcr p15, 0, %0, c5, c0, 2\n\t": /* no Output */
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        CacheConfig auslesen 
    \*---------------------------------------------------------------------------------*/
    __asm__("mrc p15, 0, %0, c2, c0, 0\n\t": "=r"(Value)
                                           : /* no Input */);
    
    Value &= ~CACHEABLE_MASK(4);
    Value |= CACHEABLE_CACHE(4);

    /*---------------------------------------------------------------------------------*\
        CacheConfig setzen (Datacache fuer Flash ein)
    \*---------------------------------------------------------------------------------*/
    __asm__("mcr p15, 0, %0, c2, c0, 0\n\t": /* no Output */
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        MPU an entsprechend altem MPU-Status 
    \*---------------------------------------------------------------------------------*/
    __asm__("mcr p15, 0, %0, c1, c0, 0\n\t": /* no Output */
                                           : "r"(MPUStatus));

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Interrupt_Mask;
    ubik2_ioarea_systemservices->IEN_FIRQ.Register = FInterrupt_Mask;
}


/*-------------------------------------------------------------------------------------*\
 * Achtung ! Bereich 4 muss Flash sein !!!
\*-------------------------------------------------------------------------------------*/
void MPU_EnableROMWrite(void) {
	unsigned int Interrupt_Mask, DisableIrq;
	unsigned int FInterrupt_Mask;
    unsigned int Value;
    unsigned int MPUStatus;

    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_IRQ;
	DisableIrq = 0;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(Interrupt_Mask) :             /*--- Output ---*/
                                     "r"(DisableIrq), "r"(Value)        /*--- Input ---*/    
            );

    Value = (unsigned int)&ubik2_ioarea_systemservices->IEN_FIRQ;
    __asm__ ("swp %0, %1, [%2]\n\t": "=r"(FInterrupt_Mask):            /*--- Output ---*/         
                                     "r"(DisableIrq), "r"(Value));     /*--- Input ---*/

    /*---------------------------------------------------------------------------------*\
        MPU Status auslesen und anschliessend MPU aus
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mrc MPU_CP, 0, MPUStatus, CONTROL_REGISTER, c0, CONTROL_SELECT } ---*/

    __asm__("mrc p15, 0, %0, c1, c0, 0\n\t": "=r"(MPUStatus)
                                           : /* no Input */); 

    MPU_CacheOff();

    __asm__ ("nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t"
             "nop\n\t" : :
            );

    /*--- DebugPrintf("MPU_EnableROMWrite\n"); ---*/
    /*---------------------------------------------------------------------------------*\
        Permission auslesen
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mrc MPU_CP, 0, Value, ACCESS_PERMISSION_REGISTER, c0, ACCESS_PERMISSION_SELECT_DATA } ---*/

    __asm__("mrc p15, 0, %0, c5, c0, 2\n\t": "=r"(Value)
                                           : /* no Input */);

    Value &= ~ACCESS_PERMISSION_MASK(4);
    Value |= ACCESS_PERMISSION_ALL_RW_ACCESS(4);

    /*---------------------------------------------------------------------------------*\
        Bereich 4 jetzt RO
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mcr MPU_CP, 0, Value, ACCESS_PERMISSION_REGISTER, c0, ACCESS_PERMISSION_SELECT_DATA } ---*/

    __asm__("mcr p15, 0, %0, c5, c0, 2\n\t": /* no Output */
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        CacheConfig auslesen 
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mrc MPU_CP, 0, Value, CACHE_CONFIGURATION_REGISTER, c0, CACHE_CONFIGURATION_SELECT_DATA } ---*/

    __asm__("mrc p15, 0, %0, c2, c0, 0\n\t": "=r"(Value)
                                           : /* no Input */);

    Value &= ~CACHEABLE_MASK(4);
    Value |= CACHEABLE_NO_CACHE(4);

    /*---------------------------------------------------------------------------------*\
        CacheConfig setzen (Datacache fuer Flash aus)
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mcr MPU_CP, 0, Value, CACHE_CONFIGURATION_REGISTER, c0, CACHE_CONFIGURATION_SELECT_DATA } ---*/

    __asm__("mcr p15, 0, %0, c2, c0, 0\n\t": /* no Output */
                                           : "r"(Value));

    /*---------------------------------------------------------------------------------*\
        MPU an entsprechend altem MPU-Status (Bootcode nur Protection)
    \*---------------------------------------------------------------------------------*/
    /*--- __asm { mcr MPU_CP, 0, MPUStatus, CONTROL_REGISTER, c0, CONTROL_SELECT } ---*/

    __asm__("mcr p15, 0, %0, c1, c0, 0\n\t": /* no Output */
                                           : "r"(MPUStatus));

    ubik2_ioarea_systemservices->IEN_IRQ.Register = Interrupt_Mask;
    ubik2_ioarea_systemservices->IEN_FIRQ.Register = FInterrupt_Mask;
}
#endif

/*-------------------------------------------------------------------------------------*\
 * Im SDRAM Fall muss aufgrund eines Fehlers im Memory-Controller 
 * (Refresh in Kombination mit Bursts führen zu Datenfehlern) periodisch ein manueller Refresh 
 * durchgeführt werden.
 *
 *  SDRAM-Groesse   32 MByte    8 MByte
 *  Refreshcounter  8192        4096         
 * **************************************************************************************  
 * Werte wenn Refresh funktioniert, also wenn MPU aus  
 * Reloadwert = (2049) - ((64 ms / Refreshcounter) * CPU_Taktdauer)
 *
 *  
 * Fall: Refreshcounter= 4096, Taktdauer = 21 ns (48 MHz)
 *       Reloadwert = 0x513   
 * 
 *                *UBIK2_MC_REFRESH = ( UBIK2_MC_REFRESH_REFEN             |
 *                                     48Mhz/68Mhz: ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     Ansgar: ( 1 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     48Mhz: ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     68Mhz: ( 1 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     Ansgar: ( 3 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TCHR_SHIFT) |
 *                                     ( 0x174 << UBIK2_MC_REFRESH_REFCNTR_SHIFT)
 *                                    );
 *
 *
 * **************************************************************************************  
 * Werte wenn MPU an, Refresh wird aus FIRQ gemacht. der Reloadwert wird auf den max. 
 * möglichen gesetzt (0x7F1). Höhere Werte würden den Bus komplett blockieren!!
 * (Refresh wird immer nur im FIQ Handler an und ausgemacht)
 *
 *                *UBIK2_MC_REFRESH = (  UBIK2_MC_REFRESH_REFEN            | 
 *                                     48Mhz/68Mhz: ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     Ansgar: ( 1 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TRP_SHIFT)  |
 *                                     48Mhz: ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     68Mhz: ( 1 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     Ansgar: ( 3 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TRC_SHIFT)  |
 *                                     ( 0 << UBIK2_MC_REFRESH_TCHR_SHIFT) |
 *                                     ( 0x7F1 << UBIK2_MC_REFRESH_REFCNTR_SHIFT)
 *                                    );
 * Es gilt weiterhin, das alle 64 ms alle Refreshcounter durchlaufen werden
 * PeriodTime: Zeit zwischen 2 periodischen des Aufrufen (in ms)
 * RefreshCounter: s.o,
 * CPU_Taktdauer: s.o. (21 ns bei 48 MHz)
 * Code_Takt:  Taktanzahl für Loopdurchlauf - 4 bei ARM, 6 bei THUMB  
 *
 * Die daraus resultiernde Latenz beträgt dann in etwa:
 * Latency = (LOOP_COUNT * Code_Takt + 8) * CPU_Taktdauer
 *
 * aktuelles Beispiel: (in Capiterm mit SmartCalc (float an!) direkt ausführbar! CPU-Takt in us bei 48 MHz)

    RefreshCounter=4096
    Code_Takt=6
    PeriodTime=.125
    CPU_Taktdauer=21e-3
    TaktLineRefresh = 11;
    LOOP_COUNT = ((TaktLineRefresh * RefreshCounter) / Code_Takt) / (64/ PeriodTime)
    Latency = (LOOP_COUNT * Code_Takt + 8) * CPU_Taktdauer

 * LOOP_COUNT = 14.666667 (Thumb)
 * Latency    =  2.016000 us
 * LOOP_COUNT = 22 (ARM)
 * Latency    =  2.016000 us
\*-------------------------------------------------------------------------------------*/
#if defined(__thumb)
#define LOOP_COUNT 16  /*--- lieber etwas mehr - Thumbcode ---*/
#else
#define LOOP_COUNT 23  /*--- lieber etwas mehr - ARMcode ---*/
#endif

__inline void SDRAM_PeriodRefresh(void) {
	unsigned int register Refresh = ubik2_ioarea_memorycontroller->MC_REFRESH;
    if((Refresh != 0) && ((Refresh & UBIK2_MC_REFRESH_REFEN) == 0)) {
        /*--- nur falls es sich um SDRAM handelt ---*/
        unsigned int register LoopCount = 0;
		Refresh = ( ( 0     << UBIK2_MC_REFRESH_TRP_SHIFT)  |
					( 0     << UBIK2_MC_REFRESH_TRC_SHIFT)  |
					( 0     << UBIK2_MC_REFRESH_TCHR_SHIFT) |
					( 0x7F6 << UBIK2_MC_REFRESH_REFCNTR_SHIFT) );
/*--- #pragma no_optimize_crossjump ---*/
wait:   /*--- im 2. Anlauf steht alles im Cache ---*/
        ubik2_ioarea_memorycontroller->MC_REFRESH = Refresh;
        while(LoopCount--) {
        /*--- benoetigt im Thumcode 6 Takte, Armcode: 4 ---*/
            ;
        }
        ubik2_ioarea_memorycontroller->MC_REFRESH = Refresh & ~UBIK2_MC_REFRESH_REFEN;
        if ((Refresh & UBIK2_MC_REFRESH_REFEN) == 0) {
			Refresh |= UBIK2_MC_REFRESH_REFEN;
			LoopCount = LOOP_COUNT;
        	goto wait;
		}
/*--- #pragma optimize_crossjump ---*/
    }
}

