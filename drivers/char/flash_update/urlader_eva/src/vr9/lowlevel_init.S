
/*
 *  Memory sub-system initialization code for INCA-IP2 development board.
 *  Andre Messerschmidt
 *  Copyright (c) 2005  Infineon Technologies AG 
 *
 *  Based on Inca-IP code 
 *  Copyright (c) 2003  Wolfgang Denk <wd@denx.de>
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
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */
/* History:
      Wu Qi Ming Sep 18, 2009 initial version
 */
#include "hw.h"
#include "asm/regdef.h"
#include "asm/mipsregs.h"
#include "asm/yamon.h"

#ifdef CONFIG_VR9_DDR1
  #ifdef CONFIG_VR9_CPU_393M_RAM_196M
    #include "ddr1/xrx200_ddr1_197_settings.h"
  #else /*500M/200M, use the same ddr setting file*/
    #include "ddr1/xrx200_ddr1_197_settings.h"
  #endif
#endif

#ifdef CONFIG_VR9_DDR2
  #ifdef CONFIG_VR9_CPU_393M_RAM_196M
    #include "ddr2/xrx200_ddr2_197_settings.h"
  #else /*500M/200M, use the same ddr setting file*/
    #include "ddr2/xrx200_ddr2_197_settings.h" 
  #endif
#endif

#define RCU_OFFSET   0xBF203000
#define RST_REQ      (RCU_OFFSET + 0x0010)

#define DDR_CCR00(value)     0x0000(value)
#define DDR_CCR01(value)     0x0010(value)
#define DDR_CCR02(value)     0x0020(value)
#define DDR_CCR03(value)     0x0030(value)
#define DDR_CCR04(value)     0x0040(value)
#define DDR_CCR05(value)     0x0050(value)
#define DDR_CCR06(value)     0x0060(value)
#define DDR_CCR07(value)     0x0070(value)
#define DDR_CCR08(value)     0x0080(value)
#define DDR_CCR09(value)     0x0090(value)
#define DDR_CCR10(value)     0x00A0(value)
#define DDR_CCR11(value)     0x00B0(value)
#define DDR_CCR12(value)     0x00C0(value)
#define DDR_CCR13(value)     0x00D0(value)
#define DDR_CCR14(value)     0x00E0(value)
#define DDR_CCR15(value)     0x00F0(value)
#define DDR_CCR16(value)     0x0100(value)
#define DDR_CCR17(value)     0x0110(value)
#define DDR_CCR18(value)     0x0120(value)
#define DDR_CCR19(value)     0x0130(value)
#define DDR_CCR20(value)     0x0140(value)
#define DDR_CCR21(value)     0x0150(value)
#define DDR_CCR22(value)     0x0160(value)
#define DDR_CCR23(value)     0x0170(value)
#define DDR_CCR24(value)     0x0180(value)
#define DDR_CCR25(value)     0x0190(value)
#define DDR_CCR26(value)     0x01A0(value)
#define DDR_CCR27(value)     0x01B0(value)
#define DDR_CCR28(value)     0x01C0(value)
#define DDR_CCR29(value)     0x01D0(value)
#define DDR_CCR30(value)     0x01E0(value)
#define DDR_CCR31(value)     0x01F0(value)
#define DDR_CCR32(value)     0x0200(value)
#define DDR_CCR33(value)     0x0210(value)
#define DDR_CCR34(value)     0x0220(value)
#define DDR_CCR35(value)     0x0230(value)
#define DDR_CCR36(value)     0x0240(value)
#define DDR_CCR37(value)     0x0250(value)
#define DDR_CCR38(value)     0x0260(value)
#define DDR_CCR39(value)     0x0270(value)
#define DDR_CCR40(value)     0x0280(value)
#define DDR_CCR41(value)     0x0290(value)
#define DDR_CCR42(value)     0x02A0(value)
#define DDR_CCR43(value)     0x02B0(value)
#define DDR_CCR44(value)     0x02C0(value)
#define DDR_CCR45(value)     0x02D0(value)
#define DDR_CCR46(value)     0x02E0(value)
#define DDR_CCR47(value)     0x02F0(value)
#define DDR_CCR48(value)     0x0300(value)
#define DDR_CCR49(value)     0x0310(value)
#define DDR_CCR50(value)     0x0320(value)
#define DDR_CCR51(value)     0x0330(value)
#define DDR_CCR52(value)     0x0340(value)
#define DDR_CCR53(value)     0x0350(value)
#define DDR_CCR54(value)     0x0360(value)
#define DDR_CCR55(value)     0x0370(value)
#define DDR_CCR56(value)     0x0380(value)
#define DDR_CCR57(value)     0x0390(value)
#define DDR_CCR58(value)     0x03A0(value)
#define DDR_CCR59(value)     0x03B0(value)
#define DDR_CCR60(value)     0x03C0(value)
#define DDR_CCR61(value)     0x03D0(value)
#define DDR_CCR62(value)     0x03E0(value)
#define DDR_CCR63(value)     0x03F0(value)
#define DDR_CCR64(value)     0x0400(value)
#define DDR_CCR65(value)     0x0410(value)
#define DDR_CCR66(value)     0x0420(value)
#define DDR_CCR67(value)     0x0430(value)
#define DDR_CCR68(value)     0x0440(value)
#define DDR_CCR69(value)     0x0450(value)
#define DDR_CCR70(value)     0x0460(value)
#define DDR_CCR71(value)     0x0470(value)
#define DDR_CCR72(value)     0x0480(value)
#define DDR_CCR73(value)     0x0490(value)
#define DDR_CCR74(value)     0x04A0(value)
#define DDR_CCR75(value)     0x04B0(value)
#define DDR_CCR76(value)     0x04C0(value)
#define DDR_CCR77(value)     0x04D0(value)
#define DDR_CCR78(value)     0x04E0(value)
#define DDR_CCR79(value)     0x04F0(value)
#define DDR_CCR80(value)     0x0500(value)
#define DDR_CCR81(value)     0x0510(value)
#define DDR_CCR82(value)     0x0520(value)
#define DDR_CCR83(value)     0x0530(value)
#define DDR_CCR84(value)     0x0540(value)
#define DDR_CCR85(value)     0x0550(value)
#define DDR_CCR86(value)     0x0560(value)
#define DDR_CCR87(value)     0x0570(value)
#define DDR_CCR88(value)     0x0580(value)
#define DDR_CCR89(value)     0x0590(value)
#define DDR_CCR90(value)     0x05A0(value)
#define DDR_CCR91(value)     0x05B0(value)
#define DDR_CCR92(value)     0x05C0(value)
#define DDR_CCR93(value)     0x05D0(value)
#define DDR_CCR94(value)     0x05E0(value)
#define DDR_CCR95(value)     0x05F0(value)
#define DDR_CCR96(value)     0x0600(value)
#define DDR_CCR97(value)     0x0610(value)
#define DDR_CCR98(value)     0x0620(value)
#define DDR_CCR99(value)     0x0630(value)
#define DDR_CCR100(value)    0x0640(value)
#define DDR_CCR101(value)    0x0650(value)
#define DDR_CCR102(value)    0x0660(value)
#define DDR_CCR103(value)    0x0670(value)
#define DDR_CCR104(value)    0x0680(value)
#define DDR_CCR105(value)    0x0690(value)
#define DDR_CCR106(value)    0x06A0(value)
#define DDR_CCR107(value)    0x06B0(value)
#define DDR_CCR108(value)    0x06C0(value)
#define DDR_CCR109(value)    0x06D0(value)
#define DDR_CCR110(value)    0x06E0(value)
#define DDR_CCR111(value)    0x06F0(value)
#define DDR_CCR112(value)    0x0700(value)
#define DDR_CCR113(value)    0x0710(value)
#define DDR_CCR114(value)    0x0720(value)
#define DDR_CCR115(value)    0x0730(value)
#define DDR_CCR116(value)    0x0740(value)
#define DDR_CCR117(value)    0x0750(value)
#define DDR_CCR118(value)    0x0760(value)
#define DDR_CCR119(value)    0x0770(value)
#define DDR_CCR120(value)    0x0780(value)
#define DDR_CCR121(value)    0x0790(value)
#define DDR_CCR122(value)    0x07A0(value)
#define DDR_CCR123(value)    0x07B0(value)
#define DDR_CCR124(value)    0x07C0(value)
#define DDR_CCR125(value)    0x07D0(value)
#define DDR_CCR126(value)    0x07E0(value)
#define DDR_CCR127(value)    0x07F0(value)
#define DDR_CCR128(value)    0x0800(value)
#define DDR_CCR129(value)    0x0810(value)
#define DDR_CCR130(value)    0x0820(value)
#define DDR_CCR131(value)    0x0830(value)
#define DDR_CCR132(value)    0x0840(value)
#define DDR_CCR133(value)    0x0850(value)
#define DDR_CCR134(value)    0x0860(value)
#define DDR_CCR135(value)    0x0870(value)
#define DDR_CCR136(value)    0x0880(value)
#define DDR_CCR137(value)    0x0890(value)
#define DDR_CCR138(value)    0x08A0(value)
#define DDR_CCR139(value)    0x08B0(value)
#define DDR_CCR140(value)    0x08C0(value)
#define DDR_CCR141(value)    0x08D0(value)
#define DDR_CCR142(value)    0x08E0(value)
#define DDR_CCR143(value)    0x08F0(value)
#define DDR_CCR144(value)    0x0900(value)
#define DDR_CCR145(value)    0x0910(value)
#define DDR_CCR146(value)    0x0920(value)
#define DDR_CCR147(value)    0x0930(value)
#define DDR_CCR148(value)    0x0940(value)
#define DDR_CCR149(value)    0x0950(value)
#define DDR_CCR150(value)    0x0960(value)
#define DDR_CCR151(value)    0x0970(value)
#define DDR_CCR152(value)    0x0980(value)
#define DDR_CCR153(value)    0x0990(value)
#define DDR_CCR154(value)    0x09A0(value)
#define DDR_CCR155(value)    0x09B0(value)
#define DDR_CCR156(value)    0x09C0(value)
#define DDR_CCR157(value)    0x09D0(value)
#define DDR_CCR158(value)    0x09E0(value)
#define DDR_CCR159(value)    0x09F0(value)
#define DDR_CCR160(value)    0x0A00(value)
#define DDR_CCR161(value)    0x0A10(value)
#define DDR_CCR162(value)    0x0A20(value)
#define DDR_CCR163(value)    0x0A30(value)
#define DDR_CCR164(value)    0x0A40(value)
#define DDR_CCR165(value)    0x0A50(value)
#define DDR_CCR166(value)    0x0A60(value)
#define DDR_CCR167(value)    0x0A70(value)
#define DDR_CCR168(value)    0x0A80(value)
#define DDR_CCR169(value)    0x0A90(value)
#define DDR_CCR170(value)    0x0AA0(value)
#define DDR_CCR171(value)    0x0AB0(value)
#define DDR_CCR172(value)    0x0AC0(value)
#define DDR_CCR173(value)    0x0AD0(value)
#define DDR_CCR174(value)    0x0AE0(value)
#define DDR_CCR175(value)    0x0AF0(value)
#define DDR_CCR176(value)    0x0B00(value)
#define DDR_CCR177(value)    0x0B10(value)
#define DDR_CCR178(value)    0x0B20(value)
#define DDR_CCR179(value)    0x0B30(value)
#define DDR_CCR180(value)    0x0B40(value)
#define DDR_CCR181(value)    0x0B50(value)
#define DDR_CCR182(value)    0x0B60(value)
#define DDR_CCR183(value)    0x0B70(value)
#define DDR_CCR184(value)    0x0B80(value)
#define DDR_CCR185(value)    0x0B90(value)
#define DDR_CCR186(value)    0x0BA0(value)
#define DDR_CCR187(value)    0x0BB0(value)
#define DDR_CCR188(value)    0x0BC0(value)
#define DDR_CCR189(value)    0x0BD0(value)
#define DDR_CCR190(value)    0x0BE0(value)
#define DDR_CCR191(value)    0x0BF0(value)

#if CONFIG_VR9_CRYSTAL_6M /*6M crystal clock*/
 #define CONFIG_VR9_PLL0_CFG_VALUE 0x00B00C49
 #define CONFIG_VR9_PLL1_CFG_VALUE 0x9D267001    
 #define CONFIG_VR9_PLL2_CFG_VALUE 0x293011c1
#ifdef CONFIG_VR9_CPU_393M_RAM_196M
 #define CONFIG_VR9_CGU_SYS_VALUE    0x22
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000 
#else 
 /*fix me, put correct values here*/
 #define CONFIG_VR9_CGU_SYS_VALUE    0x13
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#endif
#elif CONFIG_VR9_CRYSTAL_CPLD /*6M change to 36M via CPLD*/
 /*fix me, change to the correct value*/
 #define CONFIG_VR9_PLL0_CFG_VALUE 0x00B00621 
 #define CONFIG_VR9_PLL1_CFG_VALUE 0x9BA67015 /*default value for 36M crystal*/
 #define CONFIG_VR9_PLL2_CFG_VALUE 0x293002C1 /*default value for 36M crystal*/
#ifdef CONFIG_VR9_CPU_393M_RAM_196M
 #define CONFIG_VR9_CGU_SYS_VALUE    0x22
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#else
  /*fix me, put correct values here*/
 #define CONFIG_VR9_CGU_SYS_VALUE    0x13
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#endif
#elif CONFIG_VR9_CRYSTAL_25M /*25M crystal clock, for GRX288*/
/*fix me, change to the correct value*/
#define CONFIG_VR9_PLL0_CFG_VALUE 0x00F018D1   /*default value for 25M crystal*/
#define CONFIG_VR9_PLL1_CFG_VALUE 0x984E6F4D /*default value for 25M crystal*/
#define CONFIG_VR9_PLL2_CFG_VALUE 0x0A201551 /*default value for 25M crystal*/
#ifdef CONFIG_VR9_CPU_393M_RAM_196M
   #define CONFIG_VR9_CGU_SYS_VALUE    0x22
   #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#else
   /*fix me, put correct values here*/
  #define CONFIG_VR9_CGU_SYS_VALUE    0x13
  #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#endif
#else /*36M crystal clock, for VRX288*/
 #define CONFIG_VR9_PLL0_CFG_VALUE 0x00b01f21   /*--- default value for 36M crystal ---*/
 #define CONFIG_VR9_PLL1_CFG_VALUE 0x9BA67015   /*--- default value for 36M crystal ---*/
 #define CONFIG_VR9_PLL2_CFG_VALUE 0x293002C1   /*--- default value for 36M crystal ---*/
#ifdef CONFIG_VR9_CPU_393M_RAM_196M
 #define CONFIG_VR9_CGU_SYS_VALUE    0x22
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#elif CONFIG_VR9_CPU_500M_RAM_250M
 #define CONFIG_VR9_CGU_SYS_VALUE    0x12
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#else
  /*fix me, put correct values here*/
 #define CONFIG_VR9_CGU_SYS_VALUE    0x13
 #define CONFIG_VR9_CGU_CLKFSR_VALUE 0x03020000
#endif
#endif


.set  noreorder

/*------------------------------------------------------------------------------------------*\
 * void cgu_init(long)
\*------------------------------------------------------------------------------------------*/
    .globl  cgu_init
    .ent  cgu_init
cgu_init:
        li  t2, VR9_CGU_BASE
        li  a0, CONFIG_VR9_CGU_SYS_VALUE
        lw  v0, CGU_SYS_OFF(t2)
        beq a0, v0, freq_up2date            /*--- check if CGU_SYS is correct ---*/
        nop

        li  a1, CONFIG_VR9_CGU_CLKFSR_VALUE
        lw  v0, CGU_CLKFSR_OFF(t2)
        beq a1, v0, freq_up2date            /*--- check if CGU_CLKFSR is correct ---*/
        nop

        sw  a0, CGU_SYS_OFF(t2)             /*--- store predefined value to CGU_SYS ---*/
        sw  a1, CGU_CLKFSR_OFF(t2)          /*--- store predefined value to CGU_CLKFSR ---*/

        li  a0, CONFIG_VR9_PLL0_CFG_VALUE 
        sw  a0, CGU_PLL0_CFG_OFF(t2)        /*--- store predefined value to PLL0_CFG ---*/

        li  a0, CONFIG_VR9_PLL1_CFG_VALUE   
        sw  a0, CGU_PLL1_CFG_OFF(t2)        /*--- store predefined value to PLL1_CFG ---*/

        li  a0, CONFIG_VR9_PLL2_CFG_VALUE 
        sw  a0, CGU_PLL2_CFG_OFF(t2)        /*--- store predefined value to PLL2_CFG ---*/

        li  a0, 1
        sw  a0, CGU_UPDATE_OFF(t2)          /*--- write 0x1 to CGU_UPDATE ---*/

#if 0
        li  t2, RST_REQ
        li  a0, 0xe0000020
        sw  a0, 0(t2)           /*issue global software reset*/
        wait_reset:
        b   wait_reset
        nop
#else
1:      bnez    a0, 1b
        lw      a0, CGU_UPDATE_OFF(t2)      /*--- wait ---*/
#endif

freq_up2date:
        j   ra                      /*--- all values are correct, return ---*/
        nop

    .end  cgu_init

/*------------------------------------------------------------------------------------------*\
* ddrram_init
\*------------------------------------------------------------------------------------------*/
ddr_250MHZ_conf:
.word       0x101, 0x1000100, 0x1010000,     0x101,       0x0,  0x1000100,  0x1000100,  0x1010000 
.word   0x1000101, 0x1000000, 0x1000100, 0x2000401,   0x30000,      0x202,  0x7080A0F,    0x2040F 
.word     0x40000,   0x60102, 0x4020002,   0x30302, 0x5000000,  0x409020A,        0x0,  0xA020000 
.word   0x4062004,  0x800406,      0x80, 0x6420000,     0x632,        0x0,      0x79E,        0x0 
.word         0x0,  0x640000,   0x200C8,  0x2C3E81,      0xC8,     0xC350,        0x0,   0x141F04 
.word    0x142704,  0x141B42,  0x141B42,  0x566004,  0x566004,   0x565F17,   0x565F17,        0x0 
.word         0x0,       0x0,       0x0,       0x0,     0x133, 0xF3014B27, 0xF3014B27, 0xF3014B27 
.word  0xF3014B27, 0x7C00301, 0x7C00301, 0x7C00301, 0x7C00301,        0x4 

  .globl  ddrram_init
  .ent  ddrram_init
ddrram_init:
    la  t1, DDRCTRL_BASE 
    la  t2, ddr_250MHZ_conf

    sw  zero, DDR_CCR07(t1)   /*--- put DDR controller inactive ---*/
  
    lw  a0, (4*0)(t2)
    sw  a0, DDR_CCR00(t1)

    lw  a0, (4*1)(t2)
    sw  a0, DDR_CCR01(t1)

    lw  a0, (4*2)(t2)
    sw  a0, DDR_CCR02(t1)

    lw  a0, (4*3)(t2)
    sw  a0, DDR_CCR03(t1)

    lw  a0, (4*4)(t2)
    sw  a0, DDR_CCR04(t1)

    lw  a0, (4*5)(t2)
    sw  a0, DDR_CCR05(t1)

    lw  a0, (4*6)(t2)
    sw  a0, DDR_CCR06(t1)

    lw  a0, (4*7)(t2)
    sw  a0, DDR_CCR07(t1)

    lw  a0, (4*8)(t2)
    sw  a0, DDR_CCR08(t1)

    lw  a0, (4*9)(t2)
    sw  a0, DDR_CCR09(t1)

    lw  a0, (4*10)(t2)
    sw  a0, DDR_CCR10(t1)

    lw  a0, (4*11)(t2)
    sw  a0, DDR_CCR11(t1)

    lw  a0, (4*12)(t2)
    sw  a0, DDR_CCR12(t1)

    lw  a0, (4*13)(t2)
    sw  a0, DDR_CCR13(t1)

    lw  a0, (4*14)(t2)
    sw  a0, DDR_CCR14(t1)

    lw  a0, (4*15)(t2)
    sw  a0, DDR_CCR15(t1)

    lw  a0, (4*16)(t2)
    sw  a0, DDR_CCR16(t1)

    lw  a0, (4*17)(t2)
    sw  a0, DDR_CCR17(t1)

    lw  a0, (4*18)(t2)
    sw  a0, DDR_CCR18(t1)

    lw  a0, (4*19)(t2)
    sw  a0, DDR_CCR19(t1)

    lw  a0, (4*20)(t2)
    sw  a0, DDR_CCR20(t1)

    lw  a0, (4*21)(t2)
    sw  a0, DDR_CCR21(t1)

    lw  a0, (4*22)(t2)
    sw  a0, DDR_CCR22(t1)

    lw  a0, (4*23)(t2)
    sw  a0, DDR_CCR23(t1)

    lw  a0, (4*24)(t2)
    sw  a0, DDR_CCR24(t1)

    lw  a0, (4*25)(t2)
    sw  a0, DDR_CCR25(t1)

    lw  a0, (4*26)(t2)
    sw  a0, DDR_CCR26(t1)

    lw  a0, (4*27)(t2)
    sw  a0, DDR_CCR27(t1)

    lw  a0, (4*28)(t2)
    sw  a0, DDR_CCR28(t1)

    lw  a0, (4*29)(t2)
    sw  a0, DDR_CCR29(t1)

    lw  a0, (4*30)(t2)
    sw  a0, DDR_CCR30(t1)

    lw  a0, (4*31)(t2)
    sw  a0, DDR_CCR31(t1)

    lw  a0, (4*32)(t2)
    sw  a0, DDR_CCR32(t1)

    lw  a0, (4*33)(t2)
    sw  a0, DDR_CCR33(t1)

    lw  a0, (4*34)(t2)
    sw  a0, DDR_CCR34(t1)

    lw  a0, (4*35)(t2)
    sw  a0, DDR_CCR35(t1)

    lw  a0, (4*36)(t2)
    sw  a0, DDR_CCR36(t1)

    lw  a0, (4*37)(t2)
    sw  a0, DDR_CCR37(t1)

    lw  a0, (4*38)(t2)
    sw  a0, DDR_CCR38(t1)

    lw  a0, (4*39)(t2)
    sw  a0, DDR_CCR39(t1)

    lw  a0, (4*40)(t2)
    sw  a0, DDR_CCR40(t1)

    lw  a0, (4*41)(t2)
    sw  a0, DDR_CCR41(t1)

    lw  a0, (4*42)(t2)
    sw  a0, DDR_CCR42(t1)

    lw  a0, (4*43)(t2)
    sw  a0, DDR_CCR43(t1)

    lw  a0, (4*44)(t2)
    sw  a0, DDR_CCR44(t1)

    lw  a0, (4*45)(t2)
    sw  a0, DDR_CCR45(t1)

    lw  a0, (4*46)(t2)
    sw  a0, DDR_CCR46(t1)

    lw  a0, (4*47)(t2)
    sw  a0, DDR_CCR47(t1)

    lw  a0, (4*48)(t2)
    sw  a0, DDR_CCR48(t1)

    lw  a0, (4*49)(t2)
    sw  a0, DDR_CCR49(t1)

    lw  a0, (4*50)(t2)
    sw  a0, DDR_CCR50(t1)

    lw  a0, (4*51)(t2)
    sw  a0, DDR_CCR51(t1)

    lw  a0, (4*52)(t2)
    sw  a0, DDR_CCR52(t1)

    lw  a0, (4*53)(t2)
    sw  a0, DDR_CCR53(t1)

    lw  a0, (4*54)(t2)
    sw  a0, DDR_CCR54(t1)

    lw  a0, (4*55)(t2)
    sw  a0, DDR_CCR55(t1)

    lw  a0, (4*56)(t2)
    sw  a0, DDR_CCR56(t1)

    lw  a0, (4*57)(t2)
    sw  a0, DDR_CCR57(t1)

    lw  a0, (4*58)(t2)
    sw  a0, DDR_CCR58(t1)

    lw  a0, (4*59)(t2)
    sw  a0, DDR_CCR59(t1)

    lw  a0, (4*60)(t2)
    sw  a0, DDR_CCR60(t1)

    lw  a0, (4*61)(t2)
    sw  a0, DDR_CCR61(t1)

    li  a0, 0x1010100
    sw  a0, DDR_CCR07(t1)       /*--- put DDR controller active ---*/
  
   /*DENALI_CTL_47 and DENALI_CTL_48 registers bit 0 indicates DLL lock status*/
1:
    lw  t2, DDR_CCR47(t1)
    li  t3, 0x01
    and t2, t3
    bne t2, t3, 1b 
    nop

    lw  t2, DDR_CCR48(t1)
    li  t3, 0x01
    and t2, t3
    bne t2, t3, 1b
    nop 			   

    j  ra
    nop

    .end ddrram_init


/*------------------------------------------------------------------------------------------*\
 * EBU, CGU and SDRAM/DDR-RAM Initialization.
\*------------------------------------------------------------------------------------------*/
  .globl  lowlevel_init
  .ent  lowlevel_init
lowlevel_init:
    move  t9, ra

    bal cgu_init
    nop
 
#if defined(CFG_BOOT_FROM_NOR)
    bal ddrram_init
    nop
#endif
    move  ra, t9
    j   ra
    nop

  .end  lowlevel_init

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CFG_TUNE_DDR) 
	.ent    exec_tune_ddr
    .globl  exec_tune_ddr
exec_tune_ddr:

    move    k0, ra                  /*--- save Return Address ---*/

    la      t0, END_FLASHFILE
    la      t1, DATA_SIZE               
    add     t0, t1, t0                              /*--- code start address ---*/
    addi    t1, t0, TUNE_SIZE                       /*--- code end address ---*/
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
	addi    t8, -CONFIG_CACHE_LINE_SIZE
	/* Loop through all address */
1:
	cache	DCACHE_ADDR_HIT_WRITEBACK_INVALIDATE, 0(a1)	/* clear tag */
	sub	    a2, a1, t8
	blez	a2, 1b
	addi	a1, CONFIG_CACHE_LINE_SIZE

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

    la      t0, 0xBE22FF20
    sw      zero, 0(t0)

    la      t0, tune_ddr
	j	    t0
	nop

    lw      t9, 0(sp)
    addiu   sp, sp, 4

    j       ra
	nop

	.end    exec_tune_ddr
#endif /*--- #if defined(CFG_TUNE_DDR) ---*/ 


