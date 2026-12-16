#include "ifx_mips.h"
#include "asm/regdef.h"
#include "asm/mipsregs.h"
#include "asm/yamon.h"

#include "sysdefs.h"
#include "hw.h"
#include "mips.h"

/*****************************************************************************
 * XXX Aus U-Boot extrahierte defines XXX
 *****************************************************************************/
    .set noreorder
	.globl _start
_start:
        mtc0    zero, CP0_WATCHLO
        mtc0    zero, CP0_WATCHHI

        li      k0, (1<<28)|(1<<24)|(1<<2)
        mtc0    k0, CP0_STATUS

        mtc0    zero, CP0_CAUSE
        mtc0    zero, CP0_CONTEXT
        mtc0	zero, CP0_COUNT
        mtc0	zero, CP0_COMPARE
 
        /*--- alles UNCACHED ---*/
        la      t0, ((2<<28)|(2<<25)|(2<<0))
        mtc0	t0, CP0_CONFIG
 
    /*------------------------------------------------------------------------------------------*\
     * Erfahrung vom Ikanos
    \*------------------------------------------------------------------------------------------*/
        li      a1, 0x4000
wait:
        bne     a1, zero, wait
        addi    a1, -1

	    li      t0, VR9_PMU_BASE
        li      a0, PMU_FPI1

#if defined(NDEBUG)
        jal     boot_spi_enable
	    sw      a0, PMU_PWDCR_OFF(t0)
#else
	    sw      a0, PMU_PWDCR_OFF(t0)
#endif

        /*------------------------------------------------------------------------------------------*\
         * hier ist 0x580 die einzige feste Groesse, der SPI-Bootheader macht ansonsten einen Strich 
         * durch die Rechnung, ausserdem wird das Binary immer auf Vielfaches von 128 vergroessert
        \*------------------------------------------------------------------------------------------*/
#if defined(NDEBUG)
        li      a0, 0x580
        addi    a0, URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4    /*--- + sizeof(addr_tab_urlader_config) ---*/
        la      a1, DATA_SIZE
        add     a0, a0, a1

        la      a1, CONFIG_DDR_TUNING_TEXT_BASE

        jal     boot_spi_read
        addi    a2, a1, TUNE_SIZE
#endif

        j       system_init
        nop

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
boot_spi_enable:
    la      t0, VR9_GPIO_BASE
    lw      a0, P0_DIR_OFF(t0)
    ori     a0, (1<<10)                     /*--- SPI_CS4 ---*/
    sw      a0, P0_DIR_OFF(t0)

    lw      a0, P0_ALTSEL0_OFF(t0)
    la      a1, ~(1<<10)                    /*--- SPI_CS4 ---*/
    and     a0, a0, a1
    sw      a0, P0_ALTSEL0_OFF(t0)

    lw      a0, P0_ALTSEL1_OFF(t0)
    ori     a0, (1<<10)                     /*--- SPI_CS4 ---*/
    sw      a0, P0_ALTSEL1_OFF(t0)

    lw      a0, P0_OD_OFF(t0)
    ori     a0, (1<<10)                     /*--- SPI_CS4 ---*/
    sw      a0, P0_OD_OFF(t0)

    lw      a0, P1_DIR_OFF(t0)
    ori     a0, (1<<1)|(1<<2)               /*--- SPI_DOUT SPI_CLK ---*/
    sw      a0, P1_DIR_OFF(t0)

    lw      a0, P1_DIR_OFF(t0)
    la      a1, ~(1<<0)                     /*--- SPI_DIN ---*/
    and     a0, a0, a1
    sw      a0, P1_DIR_OFF(t0)

    lw      a0, P1_ALTSEL0_OFF(t0)
    ori     a0, ((1<<0)|(1<<1)|(1<<2))      
    sw      a0, P1_ALTSEL0_OFF(t0)

    lw      a0, P1_ALTSEL1_OFF(t0)
    la      a1, ~((1<<0)|(1<<1)|(1<<2))    
    and     a0, a0, a1
    sw      a0, P1_ALTSEL1_OFF(t0)

    lw      a0, P1_OD_OFF(t0)
    ori     a0, (1<<0)|(1<<1)             
    sw      a0, P1_OD_OFF(t0)

    la      t0, VR9_SPI_BASE
    li      a0, 1
    sw      a0, SPI_REG_WHBSTATE_OFF(t0)        /*--- disable STATE.EN ---*/

    la      a0, 0x70033|(1<<22)                 /*--- set writemode 32-Bit ---*/
    sw      a0, SPI_REG_CON_OFF(t0)

    li      a0, (1<<3)|(1<<1)

    j       ra
    sw      a0, SPI_REG_WHBSTATE_OFF(t0)        /*--- enable Master mode & STATE.EN ---*/


/*------------------------------------------------------------------------------------------*\
 * ddr-tuning Code in den internen Ram laden
 * a0   Source-Address
 * a1   Dest-Address (start)
 * a2   Dest-Address (end)
\*------------------------------------------------------------------------------------------*/
    .globl boot_spi_read
boot_spi_read:
    la      t0, VR9_SPI_BASE

    lw      t1, SPI_REG_CON_OFF(t0)
    ori     t1, t1, (1 << 1)|(1 << 0)       /*--- txoff = 1, rxoff = 1 ---*/
    li      t2, ~(1 << 0)                   /*--- txoff = 0 ---*/
    and     t1, t2, t1                      /*--- txoff = 0 ---*/                  
    sw      t1, SPI_REG_CON_OFF(t0)
    
    li      t1, (1 << 3)                    /*--- CS-select SPI->FGPO = (1 << cs) cs=IFX_SSC_CS4 ---*/
    sw      t1, SPI_REG_FGPO_OFF(t0)

    la      t1, (3 << 24)
    or      t1, t1, a0
    sw      t1, SPI_REG_TB_OFF(t0)

spi_wait_bsy:
    lw      t1, SPI_REG_STAT_OFF(t0)        /*--- wait for busy ---*/
    andi    t1, t1, (1 << 13)
    bne     zero, t1, spi_wait_bsy
    nop

    lw      t1, SPI_REG_CON_OFF(t0)
    ori     t1, t1, (1 << 1)|(1 << 0)       /*--- txoff = 1, rxoff = 1 ---*/
    li      t2, ~(1 << 1)                   /*--- rxoff = 0 ---*/
    and     t1, t2, t1                      /*--- rxoff = 0 ---*/
    sw      t1, SPI_REG_CON_OFF(t0)

spi_read_lp:
    li      t1, 4
    sw      t1, SPI_REG_RXREQ_OFF(t0)       /*--- read 4 Bytes ---*/
0:  
    lw      t1, SPI_REG_FSTAT_OFF(t0)       /*--- wait for status ---*/
    beq     zero, t1, 0b
    nop

    lw      t1, SPI_REG_RB_OFF(t0)
    sw      t1, 0(a1)
    addi    a1, a1, 4
    bne     a2, a1, spi_read_lp

    lw      t1, SPI_REG_CON_OFF(t0)
    ori     t1, t1, (1 << 1)|(1 << 0)       /*--- txoff = 1, rxoff = 1 ---*/
    sw      t1, SPI_REG_CON_OFF(t0)

    li      t1, ((1 << 3) << 8)             /*--- CS-deselect SPI->FGPO = (1 << cs) cs=IFX_SSC_CS4 ---*/

    j       ra
    sw      t1, SPI_REG_FGPO_OFF(t0)

    /*------------------------------------------------------------------------------------------*\
    \*------------------------------------------------------------------------------------------*/
 
/*------------------------------------------------------------------------------------------*\
 *
 * hier die "alte" Version des Codes 
 * wir verwenden wieder Version 1 von addr_tab_urlader_config 
 * das binary wird mit ar9_spi_boot -a 0x580 genau 0x580 Bytes gross
 * damit finden wir die default_urlader_config wieder mit Version 1 von addr_tab_urlader_config
 * set_config versteht Version 1 und 2
 *
 * #if defined(CFG_BOOT_FROM_SPI)
 *     .word   2                           // versionsnummer 2 bei SPI-BOOT
 * #else
 *     .word   1                           // versionsnummer
 * #endif
 *     .word   default_urlader_config      (default_urlader_config + VR9_SPI_LOAD_HEADER_OFFSET)
 *     .word   0x580 + URLADER_CONFIG_SIZE + 4 + URLADER_CONFIG_II_SIZE
 *     .word   RAM_START
 *     .word   VR9_SPI_LOAD_HEADER_OFFSET
 * 
\*------------------------------------------------------------------------------------------*/
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                           /*--- versionsnummer ---*/
    .word   default_urlader_config      /*--- (default_urlader_config + VR9_SPI_LOAD_HEADER_OFFSET) ---*/
    .word   0x580 + URLADER_CONFIG_SIZE + 4 + URLADER_CONFIG_II_SIZE        /*--- ist jetzt eine Feste Adresse ---*/
    .word   RAM_START

/*------------------------------------------------------------------------------------------*\
 * kommt in ein extra Segment und wird im Makefile separat kopiert
\*------------------------------------------------------------------------------------------*/
prefill:
    .section .rodata.config

    .rept   URLADER_CONFIG_SIZE /*--- Platz für den Pointer auf Defaultconfig ---*/
    .byte   0xff                /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr

    /*--- um an die default_urlader_config zu kommen brauchen wir verschiedene Adressen ---*/
    /*--- hier muss die Addresse korrigiert werden! ---*/
    .word   (addr_tab_urlader_config + VR9_SPI_LOAD_HEADER_OFFSET)  

prefill_2:
    .rept   URLADER_CONFIG_II_SIZE
    .byte   0xff
    .endr


