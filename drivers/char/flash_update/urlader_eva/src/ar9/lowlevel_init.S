
/*
 *  Memory sub-system initialization code for INCA-IP2 development board.
 *  Andre Messerschmidt
 *  Copyright (c) 2005	Infineon Technologies AG 
 *
 *  Based on Inca-IP code 
 *  Copyright (c) 2003	Wolfgang Denk <wd@denx.de>
 *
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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.	 See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */
/* History:
      peng liu May 25, 2006, for PLL setting after reset, 05252006
 */

#include "hw.h"
#include "asm/regdef.h"
#include "asm/mipsregs.h"
#include "asm/yamon.h"

/*****************************************************************************
 * XXX Aus U-Boot extrahierte defines XXX
 *****************************************************************************/
#define EBU_MODUL_BASE		0xB4102000
#define EBU_CLC(value)		0x0000(value)
#define EBU_CON(value)		0x0010(value)
#define EBU_ADDSEL0(value)	0x0020(value)
#define EBU_ADDSEL1(value)	0x0024(value)
#define EBU_ADDSEL2(value)	0x0028(value)
#define EBU_ADDSEL3(value)	0x002C(value)
#define EBU_BUSCON0(value)	0x0060(value)
#define EBU_BUSCON1(value)	0x0064(value)
#define EBU_BUSCON2(value)	0x0068(value)
#define EBU_BUSCON3(value)	0x006C(value)

#define MC_MODUL_BASE		0xBF800000
#define MC_ERRCAUSE(value)	0x0010(value)
#define MC_ERRADDR(value)	0x0020(value)
#define MC_PRIO(value)      0x0050(value)
#define MC_CON(value)		0x0060(value)
#define MC_STAT(value)      0x0070(value)
#define MC_SRAM0(value)     0x0100(value)

#define MC_SRAM_ENABLE		0x00000004
#define MC_SDRAM_ENABLE		0x00000002
#define MC_DDRRAM_ENABLE	0x00000001

#define MC_SDR_MODUL_BASE	0xBF800200
#define MC_IOGP(value)		0x0000(value)
#define MC_CTRLENA(value)	0x0010(value)
#define MC_MRSCODE(value)	0x0020(value)
#define MC_CFGDW(value)		0x0030(value)
#define MC_CFGPB0(value)	0x0040(value)
#define MC_LATENCY(value)	0x0080(value)
#define MC_TREFRESH(value)	0x0090(value)
#define MC_SELFRFSH(value)	0x00A0(value)

#define MC_DDR_MODUL_BASE	0xBF801000
#define MC_DC00(value)		0x0000(value)
#define MC_DC01(value)		0x0010(value)
#define MC_DC02(value)		0x0020(value)
#define MC_DC03(value)		0x0030(value)
#define MC_DC04(value)		0x0040(value)
#define MC_DC05(value)		0x0050(value)
#define MC_DC06(value)		0x0060(value)
#define MC_DC07(value)		0x0070(value)
#define MC_DC08(value)		0x0080(value)
#define MC_DC09(value)		0x0090(value)
#define MC_DC10(value)		0x00A0(value)
#define MC_DC11(value)		0x00B0(value)
#define MC_DC12(value)		0x00C0(value)
#define MC_DC13(value)		0x00D0(value)
#define MC_DC14(value)		0x00E0(value)
#define MC_DC15(value)		0x00F0(value)
#define MC_DC16(value)		0x0100(value)
#define MC_DC17(value)		0x0110(value)
#define MC_DC18(value)		0x0120(value)
#define MC_DC19(value)		0x0130(value)
#define MC_DC20(value)		0x0140(value)
#define MC_DC21(value)		0x0150(value)
#define MC_DC22(value)		0x0160(value)
#define MC_DC23(value)		0x0170(value)
#define MC_DC24(value)		0x0180(value)
#define MC_DC25(value)		0x0190(value)
#define MC_DC26(value)		0x01A0(value)
#define MC_DC27(value)		0x01B0(value)
#define MC_DC28(value)		0x01C0(value)
#define MC_DC29(value)		0x01D0(value)
#define MC_DC30(value)		0x01E0(value)
#define MC_DC31(value)		0x01F0(value)
#define MC_DC32(value)		0x0200(value)
#define MC_DC33(value)		0x0210(value)
#define MC_DC34(value)		0x0220(value)
#define MC_DC35(value)		0x0230(value)
#define MC_DC36(value)		0x0240(value)
#define MC_DC37(value)		0x0250(value)
#define MC_DC38(value)		0x0260(value)
#define MC_DC39(value)		0x0270(value)
#define MC_DC40(value)		0x0280(value)
#define MC_DC41(value)		0x0290(value)
#define MC_DC42(value)		0x02A0(value)
#define MC_DC43(value)		0x02B0(value)
#define MC_DC44(value)		0x02C0(value)
#define MC_DC45(value)		0x02D0(value)
#define MC_DC46(value)		0x02E0(value)

#define     PLL0_OFF                0x04
#define     PLL1_OFF                0x08
#define     PLL2_OFF                0x0C
#define     CGU_SYS_OFF             0x10
#define     CGU_UPDATE_OFF          0x14
#define     IF_CLK_OFF              0x18
#define     CGU_SMD_OFF             0x20
#define     CGU_CT1SR_OFF           0x28
#define     CGU_CT2SR_OFF           0x2C
#define     CGU_PCMCR_OFF           0x30
#define     PCI_CR_PCI_OFF          0x34
#define     CGU_OSC_CTRL_OFF        0x1C
#define     CGU_MIPS_PWR_DWN_OFF    0x38
#define     CLK_MEASURE_OFF         0x3C

//05252006
#define  pll0_35MHz_CONFIG 0x9D861059
#define  pll1_35MHz_CONFIG 0x1A260CD9
#define  pll2_35MHz_CONFIG 0x8000F1E5
#define  pll0_36MHz_CONFIG 0x1000125D
#define  pll1_36MHz_CONFIG 0x9800F25F
#define  pll2_36MHz_CONFIG 0x8002F2A1
//05252006

//06063001-joelin disable the PCI CFRAME mask -start
/*CFRAME is an I/O signal, in the chip, the output CFRAME is selected via GPIO altsel pins, so if you select MII1 RXD1, the CFRAME will not come out.
But the CFRAME input still take the signal from the pad and not disabled when altsel choose other function. So when MII1_RXD1 is low from other device, the EBU interface will be disabled.

The chip function in such a way that disable the CFRAME mask mean EBU not longer check CFRAME to be the device using the bus.
The side effect is the entire PCI block will see CFRAME low all the time meaning PCI cannot use the bus at all so no more PCI function.
*/
#define PCI_CR_PR_OFFSET  0xBE105400
#define PCI_CR_PCI_MOD_REG          (PCI_CR_PR_OFFSET + 0x0030)
#define PCI_CONFIG_SPACE  0xB7000000
#define CS_CFM		(PCI_CONFIG_SPACE + 0x6C)
//06063001-joelin disable the PCI CFRAME mask -end


ddr_166MHZ_conf: /*--- 166 MHz ---*/
.short 0x1B1B, 0x0000, 0x0000, 0x0000, 0x0000, 0x0200, 0x0605, 0x0303, 0x0102, 0x070A
.short 0x0203, 0x0C02, 0x02C8, 0x0001, 0x0000, 0x0149, 0xC800, 0x000C, 0x0301, 0x0200
.short 0x0A03, 0x0E00, 0x0E0E, 0x0000, 0x0068, 0x0000, 0x0000, 0x0000, 0x0510, 0x2D65
.short 0x81B1, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
.short 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0500, 0x0000

ddr_196MHZ_conf: /*--- 196 MHz ---*/
.short 0x1B1B, 0x0000, 0x0000, 0x0000, 0x0000, 0x0200, 0x0306, 0x0303, 0x0102, 0x080B
.short 0x0203, 0x0F02, 0x02C8, 0x0001, 0x0000, 0x0145, 0xC800, 0x000E, 0x0302, 0x0200
.short 0x0A03, 0x1000, 0x1010, 0x0000, 0x0063, 0x0000, 0x0000, 0x0000, 0x05F4, 0x3599
.short 0x9921, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000
.short 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0600, 0x0000

	.set	noreorder
/*------------------------------------------------------------------------------------------*\
 * a0 has the clock value
\*------------------------------------------------------------------------------------------*/
	.globl	cgu_init
	.ent	cgu_init
cgu_init:

        li  t1, AR9_CLOCK_BASE_ADDR 
        lw  a1, CGU_SYS_OFF(t1)
        beq a1, a0, freq_up2date
        nop
	    sw	a0, CGU_SYS_OFF(t1)

        li  a1, 0x200000
        sw  a1, CGU_SMD_OFF(t1)         /*--- Turn on DDR PAD Class II to INC drive. ---*/

        li  a0, 1
        sw  a0, CGU_UPDATE_OFF(t1)      /*--- update ---*/

1:      bnez a0, 1b
        lw   a0, CGU_UPDATE_OFF(t1)     /*--- sollten wir warten ? ---*/

freq_up2date:
        j    ra
        nop
	.end	cgu_init


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CFG_TUNE_DDR) 
	.ent    exec_tune_ddr
    .globl  exec_tune_ddr
exec_tune_ddr:

    move    k0, ra              /*--- save Return Address ---*/

    la      a0, TUNE_SIZE
    la      t0, END_FLASHFILE
    la      t1, DATA_SIZE               
    add     t0, t1, t0                              /*--- code start address ---*/
    add     t1, t0, a0                              /*--- code end address ---*/
    la      t2, CONFIG_DDR_TUNING_TEXT_BASE         /*--- dest-address ---*/

	/*
	 * t0 = source address
	 * t1 = target end address
	 * t2 = target address
	 */
1:
	lw	    v0, 0(t0)
	sw	    v0, 0(t2)
	addu	t0, 4
	ble	    t0, t1, 1b
	addu	t2, 4

	/* 
     * If caches were enabled, we would have to flush them here.
	 * a0 : size
	 * a1 : start addr
	 */
    la      a1, CONFIG_DDR_TUNING_TEXT_BASE

	addu	t8, a1, a0
	addi    t8, -CACHE_LINE_SIZE
	/* Loop through all address */
1:
	cache	DCACHE_ADDR_HIT_WRITEBACK_INVALIDATE, 0(a1)	/* clear tag */
	sub	    a2, a1, t8
	blez	a2, 1b
	addi	a1, CACHE_LINE_SIZE

    la      t0, sbss_tune
    la      t1, ebss_tune
1:  
    sw      zero, 0(t0)
    bne     t0, t1, 1b
    addi    t0, 4

    /*--- init stack ---*/
    addi    sp, t1, 0x400           /*--- set CodeEndAddress ---*/

    addiu   sp, sp, -4
    sw      t9, 0(sp)               /*--- save return Address on t9 ---*/

    move    ra, k0                  /*--- restore return Address - tune_ddr saves on stack ---*/ 

    la      t0, tune_ddr
	j	    t0
	nop

    lw      t9, 0(sp)
    addiu   sp, sp, 4

    j       ra
	nop

	.end    exec_tune_ddr
#endif /*--- #if defined(CFG_TUNE_DDR) ---*/ 

/*------------------------------------------------------------------------------------------*\
 * a0 has the clock value
 * a3 ddr-config-Table
\*------------------------------------------------------------------------------------------*/
#if defined(CFG_BOOT_FROM_NOR)
	.globl	ddrram_init
	.ent	ddrram_init
ddrram_init:

	/* DDR-DRAM Initialization */
	li	t1, MC_MODUL_BASE

	/* Clear Error log registers */
	sw	zero, MC_ERRCAUSE(t1)
	sw	zero, MC_ERRADDR(t1)

	/* Enable DDR module in memory controller */
	li	a1, MC_DDRRAM_ENABLE
	lw	a0, MC_CON(t1)
	or	a1, a0, a1
	sw	a1, MC_CON(t1)

	li	t1, MC_DDR_MODUL_BASE
    move    a0, zero

	lhu	a0, 0(t3)
	sw	a0, MC_DC00(t1)

	lhu	a0, 2(t3)
	sw	a0, MC_DC01(t1)

	lhu	a0, 4(t3)
	sw	a0, MC_DC02(t1)

	lhu	a0, 6(t3)
	sw	a0, MC_DC03(t1)

	lhu	a0, 8(t3)
	sw	a0, MC_DC04(t1)

	lhu	a0, 10(t3)
	sw	a0, MC_DC05(t1)

	lhu	a0, 12(t3)
	sw	a0, MC_DC06(t1)

	lhu	a0, 14(t3)
	sw	a0, MC_DC07(t1)

	lhu	a0, 16(t3)
	sw	a0, MC_DC08(t1)

	lhu	a0, 18(t3)
	sw	a0, MC_DC09(t1)

	lhu	a0, 20(t3)
	sw	a0, MC_DC10(t1)

	lhu	a0, 22(t3)
	sw	a0, MC_DC11(t1)

	lhu	a0, 24(t3)
	sw	a0, MC_DC12(t1)

	lhu	a0, 26(t3)
	sw	a0, MC_DC13(t1)

	lhu	a0, 28(t3)
	sw	a0, MC_DC14(t1)

	lhu	a0, 30(t3)
	sw	a0, MC_DC15(t1)

	lhu	a0, 32(t3)
	sw	a0, MC_DC16(t1)

	lhu	a0, 34(t3)
	sw	a0, MC_DC17(t1)

	lhu	a0, 36(t3)
	sw	a0, MC_DC18(t1)

	lhu	a0, 38(t3)
	sw	a0, MC_DC19(t1)

	lhu	a0, 40(t3)
	sw	a0, MC_DC20(t1)

	lhu	a0, 42(t3)
	sw	a0, MC_DC21(t1)

	lhu	a0, 44(t3)
	sw	a0, MC_DC22(t1)

	lhu	a0, 46(t3)
	sw	a0, MC_DC23(t1)

	lhu	a0, 48(t3)
	sw	a0, MC_DC24(t1)

	lhu	a0, 50(t3)
	sw	a0, MC_DC25(t1)

	lhu	a0, 52(t3)
	sw	a0, MC_DC26(t1)

	lhu	a0, 54(t3)
	sw	a0, MC_DC27(t1)

	lhu	a0, 56(t3)
	sw	a0, MC_DC28(t1)

	lhu	a0, 58(t3)
	sw	a0, MC_DC29(t1)

	lhu	a0, 60(t3)
	sw	a0, MC_DC30(t1)

	lhu	a0, 62(t3)
	sw	a0, MC_DC31(t1)

	lhu	a0, 64(t3)
	sw	a0, MC_DC32(t1)

	lhu	a0, 66(t3)
	sw	a0, MC_DC33(t1)

	lhu	a0, 68(t3)
	sw	a0, MC_DC34(t1)

	lhu	a0, 70(t3)
	sw	a0, MC_DC35(t1)

	lhu	a0, 72(t3)
	sw	a0, MC_DC36(t1)

	lhu	a0, 74(t3)
	sw	a0, MC_DC37(t1)

	lhu	a0, 76(t3)
	sw	a0, MC_DC38(t1)

	lhu	a0, 78(t3)
	sw	a0, MC_DC39(t1)

	lhu	a0, 80(t3)
	sw	a0, MC_DC40(t1)

	lhu	a0, 82(t3)
	sw	a0, MC_DC41(t1)

	lhu	a0, 84(t3)
	sw	a0, MC_DC42(t1)

	lhu	a0, 86(t3)
	sw	a0, MC_DC43(t1)

	lhu	a0, 88(t3)
	sw	a0, MC_DC44(t1)

	lhu	a0, 90(t3)
	sw	a0, MC_DC45(t1)

	lhu	a0, 92(t3)
	sw	a0, MC_DC46(t1)

#if defined(CFG_TUNE_DDR) 
    /*ddr not configured, put 0xff in TUNING_STATUS */
    li      t3, TUNING_STATUS 
    li      a0, 0xff
    sw      a0, 0(t3)
#endif /*--- #if defined(CFG_TUNE_DDR) ---*/ 

	li	    a0, 0x00000100
	sw	    a0, MC_DC03(t1)

	li	    t1, MC_MODUL_BASE 
	li	    a1, 0x08       
1:
	lw	    a0, MC_STAT(t1)
	and	    a0, a1
	bne     a0, a1, 1b          /*--- check for DDR DLL LOCK ---*/
	nop
	j	    ra
	nop
	.end	ddrram_init
#endif /*--- #if defined(CFG_BOOT_FROM_NOR) ---*/


/*------------------------------------------------------------------------------------------*\
 * EBU, CGU and SDRAM/DDR-RAM Initialization.
\*------------------------------------------------------------------------------------------*/
	.globl	lowlevel_init
	.ent	lowlevel_init
lowlevel_init:

	    move	t9, ra          /*--- save caller address ---*/

    /*--- vor dem Umschalten des Taktes warten bis die UART-Queue leer ist ---*/
        li      t1, AR9_UARTB_BASE
1:      lw      a1, ASC_FSTAT_OFF(t1)
        andi    a1, 0x3F00
        bnez    a1, 1b      
        nop

    /*--- den CPU-Type ermitteln ---*/
        la      t0, AR9_MPS_BASE
        lw      a0, CPU_ID_OFF(t0)
        la      a1, ID_ARX_MASK 
        and     a0, a0, a1
        li      a1, ID_ARX_182

        beq     a0, a1, ar9_cpu_182
        nop

ar9_cpu_188:
        bal   cgu_init
        li  a0, CFG_CPU_393M_RAM_196M
        la  t3, ddr_196MHZ_conf
        j   1f
        nop

ar9_cpu_182:

        bal   cgu_init
        li  a0, CFG_CPU_333M_RAM_166M
        la  t3, ddr_166MHZ_conf

1:  /*--- hier gehts weiter ---*/

#if defined(CFG_BOOT_FROM_NOR)
#if defined(CFG_TUNE_DDR)
	    /* Check if DDR is already tuned by program or not */
	    li	    t1, MC_MODUL_BASE
	    lw      t2, MC_CON(t1)
	    andi    t2, t2, MC_DDRRAM_ENABLE
	    bne     t2, zero, 1f
	    nop
#endif /*--- #if defined(CFG_TUNE_DDR) ---*/

	    bal	    ddrram_init
	    nop
#if defined(CFG_TUNE_DDR)
        j       test_tune_ddr
        nop
#endif

1:      /*--- ddr schon konfiguriert - nur ein kurzer test ---*/
        li  t0, TUNING_STATUS
        sw  zero, 0(t0)      

#if defined(CFG_TUNE_DDR)
#if defined(CFG_TUNE_DDR_SKIP_TEST)
	/*
	 * Recommended NOT to skip test, since there's chance that NOR FLASH
	 * sector damage during longer life time.
	 * Always use exec_tune_ddr to test the result.
	 */
	li	t4, TUNING_STATUS 
	lw	t4, 0(t4)
	be	t4, zero, ddr_init_finish
	nop
#endif /*--- #ifdef CFG_TUNE_DDR_SKIP_TEST ---*/

test_tune_ddr:    
    bal     exec_tune_ddr
	nop

ddr_init_finish:	
#endif /*--- #if defined(CFG_TUNE_DDR) ---*/ 
#endif /*--- #if defined(CFG_BOOT_FROM_NOR) ---*/

	move	ra, t9
	j	    ra
	nop

	.end	lowlevel_init

