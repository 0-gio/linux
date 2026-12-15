
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 * derivative SC14480. Information is based on the SC14480 Architecture
 * Specification V0.44.
 *
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001-2007 IAR Systems. All rights reserved.
 *
 * $Revision: 1.1 
 **************************************************/

#ifndef __IOSC14480_H
#define __IOSC14480_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOSC14480.H file for use with ICCCR16C/ACR16C only
#endif
 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Clock Registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CLK_AMBA_REG;
  struct
  {
    unsigned short HCLK_DIV      : 3;  
    unsigned short PCLK_DIV      : 2;  
    unsigned short SRAM1_EN      : 1;  
    unsigned short               : 1;  
    unsigned short MCRAM1_EN     : 1;  
    unsigned short               : 1;  
    unsigned short HCLK_PRE      : 1;  
    unsigned short MEM_STROBE    : 3;  
  } CLK_AMBA_REG_bit;
} @ 0xFF4000;
  
 

__no_init volatile union
{
  unsigned short CLK_CODEC_DIV_REG;
  struct
  {
    unsigned short CODEC_DIV     : 7;  
    unsigned short CODEC_CLK_SEL : 2;  
  } CLK_CODEC_DIV_REG_bit;
} @ 0xFF4002;
  
 

__no_init volatile union
{
  unsigned short CLK_CODEC_REG;
  struct
  {
    unsigned short CLK_MAIN_SEL  : 2;  
    unsigned short CLK_AD_SEL    : 2;  
    unsigned short CLK_DA_CLASSD_SEL : 2;  
    unsigned short CLK_DA_LSR_SEL : 2;  
    unsigned short CLK_PCM_SEL   : 2;  
    unsigned short CLK_MAIN_EN   : 1;  
    unsigned short CLK_AD_EN     : 1;  
    unsigned short CLK_DA_CLASSD_EN : 1;  
    unsigned short CLK_DA_LSR_EN : 1;  
    unsigned short CLK_PCM_EN    : 1;  
  } CLK_CODEC_REG_bit;
} @ 0xFF4004;
  
 

__no_init volatile union
{
  unsigned short CLK_DSP_REG;
  struct
  {
    unsigned short CLK_DSP_DIV   : 3;  
    unsigned short CLK_DSP_EN    : 1;  
  } CLK_DSP_REG_bit;
} @ 0xFF4006;
  
 

__no_init volatile union
{
  unsigned short CLK_FREQ_TRIM_REG;
  struct
  {
    unsigned short FINE_ADJ      : 8;  
    unsigned short COARSE_ADJ    : 3;  
  } CLK_FREQ_TRIM_REG_bit;
} @ 0xFF400A;
  
 

__no_init volatile union
{
  unsigned short CLK_PER_DIV_REG;
  struct
  {
    unsigned short PER_DIV       : 7;  
    unsigned short PER_CLK_SEL   : 2;  
  } CLK_PER_DIV_REG_bit;
} @ 0xFF400C;
  
 

__no_init volatile union
{
  unsigned short CLK_PER10_DIV_REG;
  struct
  {
    unsigned short PER10_DIV     : 3;  
    unsigned short PER10_CLK_SEL : 2;  
    unsigned short PER20_DIV     : 3;  
  } CLK_PER10_DIV_REG_bit;
} @ 0xFF400E;
  
 

__no_init volatile union
{
  unsigned short CLK_PLL_CTRL_REG;
  struct
  {
    unsigned short TESTMODE_SEL  : 1;  
    unsigned short CP_ON         : 1;  
    unsigned short PLL_OUT_DIV   : 1;  
    unsigned short PLL_CLK_SEL   : 1;  
    unsigned short VCO_ON        : 1;  
    unsigned short               : 1;  
    unsigned short HF_SEL        : 1;  
    unsigned short PLL_DIP_DIV   : 4;  
    unsigned short DYN_SW        : 1;  
    unsigned short DIV2_CLK_SEL  : 1;  
  } CLK_PLL_CTRL_REG_bit;
} @ 0xFF4010;
  
 

__no_init volatile union
{
  unsigned short CLK_PLL_DIV_REG;
  struct
  {
    unsigned short XD1           : 2;  
    unsigned short VD1           : 3;  
  } CLK_PLL_DIV_REG_bit;
} @ 0xFF4012;
  
 

__no_init volatile union
{
  unsigned short CLK_XTAL_CTRL_REG;
  struct
  {
    unsigned short OSC300KHZ     : 1;  
    unsigned short XTAL_DIV      : 1;  
  } CLK_XTAL_CTRL_REG_bit;
} @ 0xFF4018;
  
 

__no_init volatile union
{
  unsigned short CLK_AUX_REG;
  struct
  {
    unsigned short               : 3;  
    unsigned short BXTAL_EN      : 2;  
    unsigned short OWI_DIV       : 2;  
    unsigned short OWI_SEL       : 1;  
    unsigned short XDIV          : 1;  
  } CLK_AUX_REG_bit;
} @ 0xFF401A;
  
 

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short DMA0_A_STARTL_REG @ 0xFF4400;  
  
 

__no_init volatile union
{
  unsigned short DMA0_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH : 9;  
  } DMA0_A_STARTH_REG_bit;
} @ 0xFF4402;
  
 __no_init volatile unsigned short DMA0_B_STARTL_REG @ 0xFF4404;  
  
 

__no_init volatile union
{
  unsigned short DMA0_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH : 9;  
  } DMA0_B_STARTH_REG_bit;
} @ 0xFF4406;
  
 __no_init volatile unsigned short DMA0_INT_REG @ 0xFF4408;  
  
 __no_init volatile unsigned short DMA0_LEN_REG @ 0xFF440A;  
  
 

__no_init volatile union
{
  unsigned short DMA0_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 2;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 1;  
    unsigned short AINC          : 1;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA0_CTRL_REG_bit;
} @ 0xFF440C;
  
 __no_init volatile unsigned short DMA0_IDX_REG @ 0xFF440E;  
  
 __no_init volatile unsigned short DMA1_A_STARTL_REG @ 0xFF4410;  
  
 

__no_init volatile union
{
  unsigned short DMA1_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH : 9;  
  } DMA1_A_STARTH_REG_bit;
} @ 0xFF4412;
  
 __no_init volatile unsigned short DMA1_B_STARTL_REG @ 0xFF4414;  
  
 

__no_init volatile union
{
  unsigned short DMA1_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH : 9;  
  } DMA1_B_STARTH_REG_bit;
} @ 0xFF4416;
  
 __no_init volatile unsigned short DMA1_INT_REG @ 0xFF4418;  
  
 __no_init volatile unsigned short DMA1_LEN_REG @ 0xFF441A;  
  
 

__no_init volatile union
{
  unsigned short DMA1_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 2;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 1;  
    unsigned short AINC          : 1;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA1_CTRL_REG_bit;
} @ 0xFF441C;
  
 __no_init volatile unsigned short DMA1_IDX_REG @ 0xFF441E;  
  
 __no_init volatile unsigned short DMA2_A_STARTL_REG @ 0xFF4420;  
  
 

__no_init volatile union
{
  unsigned short DMA2_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH : 9;  
  } DMA2_A_STARTH_REG_bit;
} @ 0xFF4422;
  
 __no_init volatile unsigned short DMA2_B_STARTL_REG @ 0xFF4424;  
  
 

__no_init volatile union
{
  unsigned short DMA2_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH : 9;  
  } DMA2_B_STARTH_REG_bit;
} @ 0xFF4426;
  
 __no_init volatile unsigned short DMA2_INT_REG @ 0xFF4428;  
  
 __no_init volatile unsigned short DMA2_LEN_REG @ 0xFF442A;  
  
 

__no_init volatile union
{
  unsigned short DMA2_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 2;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 1;  
    unsigned short AINC          : 1;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA2_CTRL_REG_bit;
} @ 0xFF442C;
  
 __no_init volatile unsigned short DMA2_IDX_REG @ 0xFF442E;  
  
 __no_init volatile unsigned short DMA3_A_STARTL_REG @ 0xFF4430;  
  
 

__no_init volatile union
{
  unsigned short DMA3_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH : 9;  
  } DMA3_A_STARTH_REG_bit;
} @ 0xFF4432;
  
 __no_init volatile unsigned short DMA3_B_STARTL_REG @ 0xFF4434;  
  
 

__no_init volatile union
{
  unsigned short DMA3_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH : 9;  
  } DMA3_B_STARTH_REG_bit;
} @ 0xFF4436;
  
 __no_init volatile unsigned short DMA3_INT_REG @ 0xFF4438;  
  
 __no_init volatile unsigned short DMA3_LEN_REG @ 0xFF443A;  
  
 

__no_init volatile union
{
  unsigned short DMA3_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 2;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 1;  
    unsigned short AINC          : 1;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA3_CTRL_REG_bit;
} @ 0xFF443C;
  
 __no_init volatile unsigned short DMA3_IDX_REG @ 0xFF443E;  
  
 

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short TEST_ENV_REG;
  struct
  {
    unsigned short BOOT          : 1;  
    unsigned short               : 3;  
    unsigned short ENV_SDI       : 1;  
    unsigned short ENV_REG7_5    : 3;  
  } TEST_ENV_REG_bit;
} @ 0xFF4800;
  
 __no_init volatile unsigned short TEST_CTRL_REG @ 0xFF4802;  
  
 __no_init volatile unsigned short TEST_CTRL2_REG @ 0xFF4804;  
  
 

__no_init volatile union
{
  unsigned short BANDGAP_REG;
  struct
  {
    unsigned short BANDGAP_VI    : 4;  
    unsigned short BANDGAP_VIT   : 2;  
    unsigned short BANDGAP_I     : 3;  
  } BANDGAP_REG_bit;
} @ 0xFF4810;
  
 

__no_init volatile union
{
  unsigned short BAT_CTRL_REG;
  struct
  {
    unsigned short REG_ON        : 1;  
    unsigned short LDORF_ON      : 1;  
    unsigned short LDORF_LEVEL   : 2;  
  } BAT_CTRL_REG_bit;
} @ 0xFF4812;
  
 

__no_init volatile union
{
  unsigned short BAT_CTRL2_REG;
  struct
  {
    unsigned short CHARGE_LEVEL  : 5;  
    unsigned short CHARGE_ON     : 1;  
    unsigned short NTC_DISABLE   : 1;  
    unsigned short               : 1;  
    unsigned short CHARGE_CUR    : 3;  
    unsigned short SOC_ON        : 1;  
    unsigned short SOC_CAL       : 1;  
    unsigned short SOC_TEST      : 1;  
    unsigned short SOC_TEST2     : 1;  
  } BAT_CTRL2_REG_bit;
} @ 0xFF4814;
  
 

__no_init volatile union
{
  unsigned short BAT_STATUS_REG;
  struct
  {
    unsigned short VBAT3_STS     : 1;  
    unsigned short PON_STS       : 1;  
    unsigned short CHARGE_STS    : 1;  
    unsigned short CHARGE_I_LIMIT : 1;  
  } BAT_STATUS_REG_bit;
} @ 0xFF4816;
  
 __no_init volatile unsigned short BAT_SOC_HIGH_REG @ 0xFF4818;  
  
 __no_init volatile unsigned short BAT_SOC_LOW_REG @ 0xFF481A;  
  
 

__no_init volatile union
{
  unsigned short CP_CTRL_REG;
  struct
  {
    unsigned short CP_EN         : 2;  
    unsigned short CP_LEVEL      : 2;  
    unsigned short CP_LEVEL2     : 2;  
    unsigned short CP_PWM        : 1;  
    unsigned short CP_PWM2       : 1;  
    unsigned short CP_FREQ       : 2;  
    unsigned short CP_PARALLEL   : 1;  
    unsigned short CP_MODE       : 1;  
    unsigned short CP_TEST_ADC1  : 1;  
    unsigned short CP_TEST_ADC2  : 1;  
    unsigned short CP_FORCE_MODE : 2;  
  } CP_CTRL_REG_bit;
} @ 0xFF481C;
  
 

__no_init volatile union
{
  unsigned short PAD_CTRL_REG;
  struct
  {
    unsigned short P04567_OD     : 1;  
    unsigned short P023_OD       : 1;  
    unsigned short P001_OD       : 1;  
    unsigned short P27_OD        : 1;  
    unsigned short P225_OD       : 1;  
    unsigned short P234_OD       : 1;  
    unsigned short P21_OD        : 1;  
    unsigned short P20_OD        : 1;  
    unsigned short LED3_CUR      : 1;  
    unsigned short LED4_CUR      : 1;  
    unsigned short P4_OD         : 1;  
    unsigned short P5_OD         : 1;  
  } PAD_CTRL_REG_bit;
} @ 0xFF481E;
  
 

__no_init volatile union
{
  unsigned short P0_DATA_REG;
  struct
  {
    unsigned short P0_0_DATA     : 1;  
    unsigned short P0_1_DATA     : 1;  
    unsigned short P0_2_DATA     : 1;  
    unsigned short P0_3_DATA     : 1;  
    unsigned short P0_4_DATA     : 1;  
    unsigned short P0_5_DATA     : 1;  
    unsigned short P0_6_DATA     : 1;  
    unsigned short P0_7_DATA     : 1;  
  } P0_DATA_REG_bit;
} @ 0xFF4830;
  
 

__no_init volatile union
{
  unsigned short P0_SET_DATA_REG;
  struct
  {
    unsigned short P0_0_SET      : 1;  
    unsigned short P0_1_SET      : 1;  
    unsigned short P0_2_SET      : 1;  
    unsigned short P0_3_SET      : 1;  
    unsigned short P0_4_SET      : 1;  
    unsigned short P0_5_SET      : 1;  
    unsigned short P0_6_SET      : 1;  
    unsigned short P0_7_SET      : 1;  
  } P0_SET_DATA_REG_bit;
} @ 0xFF4832;
  
 

__no_init volatile union
{
  unsigned short P0_RESET_DATA_REG;
  struct
  {
    unsigned short P0_0_RESET    : 1;  
    unsigned short P0_1_RESET    : 1;  
    unsigned short P0_2_RESET    : 1;  
    unsigned short P0_3_RESET    : 1;  
    unsigned short P0_4_RESET    : 1;  
    unsigned short P0_5_RESET    : 1;  
    unsigned short P0_6_RESET    : 1;  
    unsigned short P0_7_RESET    : 1;  
  } P0_RESET_DATA_REG_bit;
} @ 0xFF4834;
  
 

__no_init volatile union
{
  unsigned short P0_DIR_REG;
  struct
  {
    unsigned short P0_0_DIR      : 2;  
    unsigned short P0_1_DIR      : 2;  
    unsigned short P0_2_DIR      : 2;  
    unsigned short P0_3_DIR      : 2;  
    unsigned short P0_4_DIR      : 2;  
    unsigned short P0_5_DIR      : 2;  
    unsigned short P0_6_DIR      : 2;  
    unsigned short P0_7_DIR      : 2;  
  } P0_DIR_REG_bit;
} @ 0xFF4836;
  
 

__no_init volatile union
{
  unsigned short P0_MODE_REG;
  struct
  {
    unsigned short P0_0_MODE     : 1;  
    unsigned short P0_1_MODE     : 1;  
    unsigned short P0_2_MODE     : 2;  
    unsigned short P0_3_MODE     : 2;  
    unsigned short P0_4_MODE     : 2;  
    unsigned short P0_5_MODE     : 2;  
    unsigned short P0_6_MODE     : 2;  
    unsigned short P0_7_MODE     : 2;  
  } P0_MODE_REG_bit;
} @ 0xFF4838;
  
 

__no_init volatile union
{
  unsigned short P1_DATA_REG;
  struct
  {
    unsigned short P1_0_DATA     : 1;  
    unsigned short P1_1_DATA     : 1;  
    unsigned short P1_2_DATA     : 1;  
    unsigned short P1_3_DATA     : 1;  
    unsigned short P1_4_DATA     : 1;  
    unsigned short P1_5_DATA     : 1;  
    unsigned short P1_6_DATA     : 1;  
    unsigned short P1_7_DATA     : 1;  
  } P1_DATA_REG_bit;
} @ 0xFF4840;
  
 

__no_init volatile union
{
  unsigned short P1_SET_DATA_REG;
  struct
  {
    unsigned short P1_0_SET      : 1;  
    unsigned short P1_1_SET      : 1;  
    unsigned short P1_2_SET      : 1;  
    unsigned short P1_3_SET      : 1;  
    unsigned short P1_4_SET      : 1;  
    unsigned short P1_5_SET      : 1;  
    unsigned short P1_6_SET      : 1;  
    unsigned short P1_7_SET      : 1;  
  } P1_SET_DATA_REG_bit;
} @ 0xFF4842;
  
 

__no_init volatile union
{
  unsigned short P1_RESET_DATA_REG;
  struct
  {
    unsigned short P1_0_RESET    : 1;  
    unsigned short P1_1_RESET    : 1;  
    unsigned short P1_2_RESET    : 1;  
    unsigned short P1_3_RESET    : 1;  
    unsigned short P1_4_RESET    : 1;  
    unsigned short P1_5_RESET    : 1;  
    unsigned short P1_6_RESET    : 1;  
    unsigned short P1_7_RESET    : 1;  
  } P1_RESET_DATA_REG_bit;
} @ 0xFF4844;
  
 

__no_init volatile union
{
  unsigned short P1_DIR_REG;
  struct
  {
    unsigned short P1_0_DIR      : 2;  
    unsigned short P1_1_DIR      : 2;  
    unsigned short P1_2_DIR      : 2;  
    unsigned short P1_3_DIR      : 2;  
    unsigned short P1_4_DIR      : 2;  
    unsigned short P1_5_DIR      : 2;  
    unsigned short P1_6_DIR      : 2;  
    unsigned short P1_7_DIR      : 2;  
  } P1_DIR_REG_bit;
} @ 0xFF4846;
  
 

__no_init volatile union
{
  unsigned short P1_MODE_REG;
  struct
  {
    unsigned short P1_0_MODE     : 1;  
    unsigned short P1_1_MODE     : 1;  
    unsigned short P1_2_MODE     : 1;  
    unsigned short P1_3_MODE     : 1;  
    unsigned short P1_4_MODE     : 1;  
    unsigned short P1_5_MODE     : 3;  
    unsigned short RF_BB_MODE    : 2;  
  } P1_MODE_REG_bit;
} @ 0xFF4848;
  
 

__no_init volatile union
{
  unsigned short P2_DATA_REG;
  struct
  {
    unsigned short P2_0_DATA     : 1;  
    unsigned short P2_1_DATA     : 1;  
    unsigned short P2_2_DATA     : 1;  
    unsigned short P2_3_DATA     : 1;  
    unsigned short P2_4_DATA     : 1;  
    unsigned short P2_5_DATA     : 1;  
    unsigned short P2_6_DATA     : 1;  
    unsigned short P2_7_DATA     : 1;  
  } P2_DATA_REG_bit;
} @ 0xFF4850;
  
 

__no_init volatile union
{
  unsigned short P2_SET_DATA_REG;
  struct
  {
    unsigned short P2_0_SET      : 1;  
    unsigned short P2_1_SET      : 1;  
    unsigned short P2_2_SET      : 1;  
    unsigned short P2_3_SET      : 1;  
    unsigned short P2_4_SET      : 1;  
    unsigned short P2_5_SET      : 1;  
    unsigned short P2_6_SET      : 1;  
    unsigned short P2_7_SET      : 1;  
  } P2_SET_DATA_REG_bit;
} @ 0xFF4852;
  
 

__no_init volatile union
{
  unsigned short P2_RESET_DATA_REG;
  struct
  {
    unsigned short P2_0_RESET    : 1;  
    unsigned short P2_1_RESET    : 1;  
    unsigned short P2_2_RESET    : 1;  
    unsigned short P2_3_RESET    : 1;  
    unsigned short P2_4_RESET    : 1;  
    unsigned short P2_5_RESET    : 1;  
    unsigned short P2_6_RESET    : 1;  
    unsigned short P2_7_RESET    : 1;  
  } P2_RESET_DATA_REG_bit;
} @ 0xFF4854;
  
 

__no_init volatile union
{
  unsigned short P2_DIR_REG;
  struct
  {
    unsigned short P2_0_DIR      : 2;  
    unsigned short P2_1_DIR      : 2;  
    unsigned short P2_2_DIR      : 2;  
    unsigned short P2_3_DIR      : 2;  
    unsigned short P2_4_DIR      : 2;  
    unsigned short P2_5_DIR      : 2;  
    unsigned short P2_6_DIR      : 2;  
    unsigned short P2_7_DIR      : 2;  
  } P2_DIR_REG_bit;
} @ 0xFF4856;
  
 

__no_init volatile union
{
  unsigned short P2_MODE_REG;
  struct
  {
    unsigned short P2_0_MODE     : 2;  
    unsigned short P2_1_MODE     : 2;  
    unsigned short P2_2_MODE     : 2;  
    unsigned short P2_3_MODE     : 2;  
    unsigned short P2_4_MODE     : 2;  
    unsigned short P2_5_MODE     : 2;  
    unsigned short INT6_MODE     : 1;  
    unsigned short P2_6_MODE     : 1;  
    unsigned short INT7_MODE     : 1;  
    unsigned short P2_7_MODE     : 1;  
  } P2_MODE_REG_bit;
} @ 0xFF4858;
  
 

__no_init volatile union
{
  unsigned short P3_DATA_REG;
  struct
  {
    unsigned short P3_0_DATA     : 1;  
    unsigned short P3_1_DATA     : 1;  
    unsigned short P3_2_DATA     : 1;  
    unsigned short P3_3_DATA     : 1;  
    unsigned short P3_4_DATA     : 1;  
    unsigned short P3_5_DATA     : 1;  
    unsigned short P3_6_DATA     : 1;  
    unsigned short P3_7_DATA     : 1;  
  } P3_DATA_REG_bit;
} @ 0xFF4860;
  
 

__no_init volatile union
{
  unsigned short P3_SET_DATA_REG;
  struct
  {
    unsigned short P3_0_SET      : 1;  
    unsigned short P3_1_SET      : 1;  
    unsigned short P3_2_SET      : 1;  
    unsigned short P3_3_SET      : 1;  
    unsigned short P3_4_SET      : 1;  
    unsigned short P3_5_SET      : 1;  
    unsigned short P3_6_SET      : 1;  
    unsigned short P3_7_SET      : 1;  
  } P3_SET_DATA_REG_bit;
} @ 0xFF4862;
  
 

__no_init volatile union
{
  unsigned short P3_RESET_DATA_REG;
  struct
  {
    unsigned short P3_0_RESET    : 1;  
    unsigned short P3_1_RESET    : 1;  
    unsigned short P3_2_RESET    : 1;  
    unsigned short P3_3_RESET    : 1;  
    unsigned short P3_4_RESET    : 1;  
    unsigned short P3_5_RESET    : 1;  
    unsigned short P3_6_RESET    : 1;  
    unsigned short P3_7_RESET    : 1;  
  } P3_RESET_DATA_REG_bit;
} @ 0xFF4864;
  
 

__no_init volatile union
{
  unsigned short P3_DIR_REG;
  struct
  {
    unsigned short P3_0_DIR      : 2;  
    unsigned short P3_1_DIR      : 2;  
    unsigned short P3_2_DIR      : 2;  
    unsigned short P3_3_DIR      : 2;  
    unsigned short P3_4_DIR      : 2;  
    unsigned short P3_5_DIR      : 2;  
    unsigned short P3_6_DIR      : 2;  
    unsigned short P3_7_DIR      : 2;  
  } P3_DIR_REG_bit;
} @ 0xFF4866;
  
 

__no_init volatile union
{
  unsigned short P3_MODE_REG;
  struct
  {
    unsigned short P3_0_MODE     : 2;  
    unsigned short P3_1_MODE     : 2;  
    unsigned short P3_2_MODE     : 2;  
    unsigned short P3_3_MODE     : 2;  
    unsigned short P3_4_MODE     : 2;  
    unsigned short P3_5_MODE     : 2;  
    unsigned short P3_6_MODE     : 2;  
    unsigned short P3_7_MODE     : 2;  
  } P3_MODE_REG_bit;
} @ 0xFF4868;
  
 

/*-------------------------------------------------------------------------
 *   UART registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short UART_CTRL_REG;
  struct
  {
    unsigned short UART_REN      : 1;  
    unsigned short UART_TEN      : 1;  
    unsigned short BAUDRATE      : 3;  
    unsigned short TI            : 1;  
    unsigned short RI            : 1;  
    unsigned short UART_MODE     : 1;  
    unsigned short IRDA_EN       : 1;  
    unsigned short INV_URX       : 1;  
    unsigned short INV_UTX       : 1;  
  } UART_CTRL_REG_bit;
} @ 0xFF4900;
  
 __no_init volatile unsigned short UART_RX_TX_REG @ 0xFF4902;  
  
 __no_init volatile unsigned short UART_CLEAR_TX_INT_REG @ 0xFF4904;  
  
 __no_init volatile unsigned short UART_CLEAR_RX_INT_REG @ 0xFF4906;  
  
 

__no_init volatile union
{
  unsigned short UART_ERROR_REG;
  struct
  {
    unsigned short PAR_STATUS    : 1;  
    unsigned short DMA_PARITY_ERROR : 1;  
  } UART_ERROR_REG_bit;
} @ 0xFF4908;
  
 __no_init volatile unsigned short ACCESS1_IN_OUT_REG @ 0xFF4920;  
  
 

__no_init volatile union
{
  unsigned short ACCESS1_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS_BUS : 1;  
    unsigned short ACKn          : 1;  
    unsigned short SCL_VAL       : 1;  
    unsigned short SDA_VAL       : 1;  
    unsigned short ACCESSx_INT   : 1;  
    unsigned short EN_ACCESS_INT : 1;  
    unsigned short SCL_OD        : 1;  
    unsigned short SDA_OD        : 1;  
    unsigned short SCK_NUM       : 1;  
    unsigned short SCK_SEL       : 2;  
  } ACCESS1_CTRL_REG_bit;
} @ 0xFF4922;
  
 __no_init volatile unsigned short ACCESS1_CLEAR_INT_REG @ 0xFF4924;  
  
 __no_init volatile unsigned short ACCESS2_IN_OUT_REG @ 0xFF4930;  
  
 

__no_init volatile union
{
  unsigned short ACCESS2_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS_BUS : 1;  
    unsigned short ACKn          : 1;  
    unsigned short SCL_VAL       : 1;  
    unsigned short SDA_VAL       : 1;  
    unsigned short ACCESSx_INT   : 1;  
    unsigned short EN_ACCESS_INT : 1;  
    unsigned short SCL_OD        : 1;  
    unsigned short SDA_OD        : 1;  
    unsigned short SCK_NUM       : 1;  
    unsigned short SCK_SEL       : 2;  
  } ACCESS2_CTRL_REG_bit;
} @ 0xFF4932;
  
 __no_init volatile unsigned short ACCESS2_CLEAR_INT_REG @ 0xFF4934;  
  
 

/*-------------------------------------------------------------------------
 *   SPI registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short SPI_CTRL_REG;
  struct
  {
    unsigned short SPI_ON        : 1;  
    unsigned short SPI_PHA       : 1;  
    unsigned short SPI_POL       : 1;  
    unsigned short SPI_CLK       : 2;  
    unsigned short SPI_DO        : 1;  
    unsigned short SPI_SMN       : 1;  
    unsigned short SPI_WORD      : 2;  
    unsigned short SPI_RST       : 1;  
    unsigned short SPI_FORCE_DO  : 1;  
    unsigned short SPI_TXH       : 1;  
    unsigned short SPI_DI        : 1;  
    unsigned short SPI_INT_BIT   : 1;  
    unsigned short SPI_MINT      : 1;  
    unsigned short SPI_EN_CTRL   : 1;  
  } SPI_CTRL_REG_bit;
} @ 0xFF4940;
  
 __no_init volatile unsigned short SPI_RX_TX_REG0 @ 0xFF4942;  
  
 __no_init volatile unsigned short SPI_RX_TX_REG1 @ 0xFF4944;  
  
 __no_init volatile unsigned short SPI_CLEAR_INT_REG @ 0xFF4946;  
  
 

/*-------------------------------------------------------------------------
 *   ADC registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short AD_CTRL_REG;
  struct
  {
    unsigned short ADC_START     : 1;  
    unsigned short ADC_AUTO      : 1;  
    unsigned short ADC_ALT       : 1;  
    unsigned short ADC_IN_3_0    : 4;  
    unsigned short ADC_TEST      : 4;  
    unsigned short ADC_INT       : 1;  
    unsigned short ADC_MINT      : 1;  
    unsigned short ADC0_PR_DIS   : 1;  
    unsigned short ADC1_PR_DIS   : 1;  
    unsigned short ADC2_PR_DIS   : 1;  
  } AD_CTRL_REG_bit;
} @ 0xFF4960;
  
 

__no_init volatile union
{
  unsigned short AD_CTRL1_REG;
  struct
  {
    unsigned short ADC_IN_3_0_1  : 4;  
  } AD_CTRL1_REG_bit;
} @ 0xFF4962;
  
 __no_init volatile unsigned short AD_CLEAR_INT_REG @ 0xFF4964;  
  
 

__no_init volatile union
{
  unsigned short ADC0_REG;
  struct
  {
    unsigned short ADC0_VAL      : 10;  
  } ADC0_REG_bit;
} @ 0xFF4966;
  
 

__no_init volatile union
{
  unsigned short ADC1_REG;
  struct
  {
    unsigned short ADC1_VAL      : 10;  
  } ADC1_REG_bit;
} @ 0xFF4968;
  
 

/*-------------------------------------------------------------------------
 *   Timer registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short TIMER_CTRL_REG;
  struct
  {
    unsigned short TIM0_CTRL     : 1;  
    unsigned short TIM1_CTRL     : 1;  
    unsigned short CLK_CTRL0     : 1;  
    unsigned short CLK_CTRL1     : 1;  
    unsigned short WDOG_CTRL     : 1;  
    unsigned short TIM1_MODE     : 1;  
    unsigned short CLK_DIV8      : 1;  
    unsigned short TIM2_CTRL     : 1;  
  } TIMER_CTRL_REG_bit;
} @ 0xFF4970;
  
 __no_init volatile unsigned short TIMER0_ON_REG @ 0xFF4972;  
  
 __no_init volatile unsigned short TIMER0_RELOAD_M_REG @ 0xFF4974;  
  
 __no_init volatile unsigned short TIMER0_RELOAD_N_REG @ 0xFF4976;  
  
 __no_init volatile unsigned short TIMER1_RELOAD_M_REG @ 0xFF4978;  
  
 __no_init volatile unsigned short TIMER1_RELOAD_N_REG @ 0xFF497A;  
  
 

__no_init volatile union
{
  unsigned short TIMER2_DUTY1_REG;
  struct
  {
    unsigned short T2_DUTY1      : 14;  
  } TIMER2_DUTY1_REG_bit;
} @ 0xFF497C;
  
 

__no_init volatile union
{
  unsigned short TIMER2_DUTY2_REG;
  struct
  {
    unsigned short T2_DUTY2      : 14;  
  } TIMER2_DUTY2_REG_bit;
} @ 0xFF497E;
  
 

__no_init volatile union
{
  unsigned short TIMER2_FREQ_REG;
  struct
  {
    unsigned short T2_FREQ       : 14;  
  } TIMER2_FREQ_REG_bit;
} @ 0xFF4980;
  
 

__no_init volatile union
{
  unsigned short TONE_CTRL1_REG;
  struct
  {
    unsigned short GATESRC1      : 2;  
    unsigned short CLKSRC1       : 2;  
    unsigned short TIMER_RELOAD1 : 4;  
    unsigned short CT1_INT       : 1;  
    unsigned short MCT1_INT      : 1;  
    unsigned short GATE_EDGE1    : 1;  
  } TONE_CTRL1_REG_bit;
} @ 0xFF4990;
  
 __no_init volatile unsigned short TONE_COUNTER1_REG @ 0xFF4992;  
  
 __no_init volatile unsigned short TONE_LATCH1_REG @ 0xFF4994;  
  
 __no_init volatile unsigned short TONE_CLEAR_INT1_REG @ 0xFF4996;  
  
 

__no_init volatile union
{
  unsigned short TONE_CTRL2_REG;
  struct
  {
    unsigned short GATESRC2      : 2;  
    unsigned short CLKSRC2       : 2;  
    unsigned short TIMER_RELOAD2 : 4;  
    unsigned short CT2_INT       : 1;  
    unsigned short MCT2_INT      : 1;  
    unsigned short GATE_EDGE2    : 1;  
  } TONE_CTRL2_REG_bit;
} @ 0xFF4998;
  
 __no_init volatile unsigned short TONE_COUNTER2_REG @ 0xFF499A;  
  
 __no_init volatile unsigned short TONE_LATCH2_REG @ 0xFF499C;  
  
 __no_init volatile unsigned short TONE_CLEAR_INT2_REG @ 0xFF499E;  
  
 

__no_init volatile union
{
  unsigned short KEY_GP_INT_REG;
  struct
  {
    unsigned short INT6_CTRL     : 3;  
    unsigned short INT7_CTRL     : 3;  
    unsigned short INT8_CTRL     : 3;  
  } KEY_GP_INT_REG_bit;
} @ 0xFF49B0;
  
 

__no_init volatile union
{
  unsigned short KEY_BOARD_INT_REG;
  struct
  {
    unsigned short INT0_EN       : 1;  
    unsigned short INT1_EN       : 1;  
    unsigned short INT2_EN       : 1;  
    unsigned short INT3_EN       : 1;  
    unsigned short INT4_EN       : 1;  
    unsigned short INT5_EN       : 1;  
    unsigned short INT_PON_EN    : 1;  
    unsigned short INT_CHARGE_EN : 1;  
    unsigned short CHARGE_CTRL   : 1;  
    unsigned short PON_CTRL      : 1;  
    unsigned short KEY_LEVEL     : 1;  
    unsigned short KEY_REL       : 1;  
    unsigned short CHARGE_EDGE   : 1;  
  } KEY_BOARD_INT_REG_bit;
} @ 0xFF49B2;
  
 

__no_init volatile union
{
  unsigned short KEY_DEBOUNCE_REG;
  struct
  {
    unsigned short DEBOUNCE      : 6;  
    unsigned short KEY_REPEAT    : 6;  
  } KEY_DEBOUNCE_REG_bit;
} @ 0xFF49B4;
  
 

__no_init volatile union
{
  unsigned short KEY_STATUS_REG;
  struct
  {
    unsigned short KEY_STATUS    : 4;  
  } KEY_STATUS_REG_bit;
} @ 0xFF49B6;
  
 __no_init volatile unsigned short WATCHDOG_REG @ 0xFF4C00;  
  
 

__no_init volatile union
{
  unsigned short SET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP       : 1;  
    unsigned short FRZ_TIM0      : 1;  
    unsigned short FRZ_TIM1      : 1;  
    unsigned short FRZ_WDOG      : 1;  
    unsigned short FRZ_DMA0      : 1;  
    unsigned short FRZ_DMA1      : 1;  
    unsigned short FRZ_DMA2      : 1;  
    unsigned short FRZ_DMA3      : 1;  
  } SET_FREEZE_REG_bit;
} @ 0xFF5000;
  
 

__no_init volatile union
{
  unsigned short RESET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP       : 1;  
    unsigned short FRZ_TIM0      : 1;  
    unsigned short FRZ_TIM1      : 1;  
    unsigned short FRZ_WDOG      : 1;  
    unsigned short FRZ_DMA0      : 1;  
    unsigned short FRZ_DMA1      : 1;  
    unsigned short FRZ_DMA2      : 1;  
    unsigned short FRZ_DMA3      : 1;  
  } RESET_FREEZE_REG_bit;
} @ 0xFF5002;
  
 

__no_init volatile union
{
  unsigned short DEBUG_REG;
  struct
  {
    unsigned short CLK100_EDGE   : 1;  
    unsigned short CLK100_NEG    : 1;  
    unsigned short CLK100_POS    : 1;  
    unsigned short CLK100_SRC    : 1;  
    unsigned short ENV_B01       : 1;  
    unsigned short               : 2;  
    unsigned short SW_RESET      : 1;  
    unsigned short               : 3;  
    unsigned short CR16_DBGM     : 1;  
  } DEBUG_REG_bit;
} @ 0xFF5004;
  
 

__no_init volatile union
{
  unsigned short MEM_CONFIG_REG;
  struct
  {
    unsigned short T_RC          : 3;  
  } MEM_CONFIG_REG_bit;
} @ 0xFF5006;
  
 

/*-------------------------------------------------------------------------
 *   Trace registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short TRACE_CTRL_REG;
  struct
  {
    unsigned short TRACE_SIZE    : 3;  
    unsigned short TRACE_COND    : 1;  
    unsigned short EXT_EVENTS_ON : 1;  
    unsigned short DIP_EVENTS_ON : 1;  
    unsigned short DSP_EVENTS_ON : 1;  
    unsigned short BUS_EVENTS_ON : 1;  
    unsigned short D_TRACE_EV_ON : 1;  
    unsigned short I_TRACE_EV_ON : 1;  
    unsigned short D_TRACE_ON    : 1;  
    unsigned short I_TRACE_ON    : 1;  
    unsigned short TRACE_COND_EXT : 3;  
    unsigned short TRACE_MODE    : 1;  
  } TRACE_CTRL_REG_bit;
} @ 0xFF5020;
  
 

__no_init volatile union
{
  unsigned short TRACE_STATUS_REG;
  struct
  {
    unsigned short TRACE_IDX     : 11;  
    unsigned short               : 2;  
    unsigned short TRACE_TOUCH   : 1;  
    unsigned short TRACE_EOB     : 1;  
    unsigned short TRACE_BUSY    : 1;  
  } TRACE_STATUS_REG_bit;
} @ 0xFF5022;
  
 

__no_init volatile union
{
  unsigned short TRACE_START0_REG;
  struct
  {
    unsigned short TRACE_START0  : 15;  
  } TRACE_START0_REG_bit;
} @ 0xFF5024;
  
 

__no_init volatile union
{
  unsigned short TRACE_LEN0_REG;
  struct
  {
    unsigned short TRACE_LEN0    : 15;  
  } TRACE_LEN0_REG_bit;
} @ 0xFF5026;
  
 

__no_init volatile union
{
  unsigned short TRACE_START1_REG;
  struct
  {
    unsigned short TRACE_START1  : 15;  
  } TRACE_START1_REG_bit;
} @ 0xFF5028;
  
 

__no_init volatile union
{
  unsigned short TRACE_LEN1_REG;
  struct
  {
    unsigned short TRACE_LEN1    : 15;  
  } TRACE_LEN1_REG_bit;
} @ 0xFF502A;
  
 __no_init volatile unsigned short TRACE_TIMERL_REG @ 0xFF502C;  
  
 __no_init volatile unsigned short TRACE_TIMERH_REG @ 0xFF502E;  
  
 

/*-------------------------------------------------------------------------
 *   Interrupt registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short SET_INT_PENDING_REG @ 0xFF5400;  
  
 __no_init volatile unsigned short RESET_INT_PENDING_REG @ 0xFF5402;  
  
 

__no_init volatile union
{
  unsigned short INT0_PRIORITY_REG;
  struct
  {
    unsigned short               : 4;  
    unsigned short DSP_INT_PRIO  : 3;  
  } INT0_PRIORITY_REG_bit;
} @ 0xFF5404;
  
 

__no_init volatile union
{
  unsigned short INT1_PRIORITY_REG;
  struct
  {
    unsigned short TIM1_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short CLK100_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DIP_INT_PRIO  : 3;  
    unsigned short               : 1;  
    unsigned short AD_INT_PRIO   : 3;  
  } INT1_PRIORITY_REG_bit;
} @ 0xFF5406;
  
 

__no_init volatile union
{
  unsigned short INT2_PRIORITY_REG;
  struct
  {
    unsigned short UART_RI_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short UART_TI_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short SPI_AD_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short TIM0_INT_PRIO : 3;  
  } INT2_PRIORITY_REG_bit;
} @ 0xFF5408;
  
 

__no_init volatile union
{
  unsigned short INT3_PRIORITY_REG;
  struct
  {
    unsigned short ACCESS_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short KEYB_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short RESERVED_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short CT_CLASSD_INT_PRIO : 3;  
  } INT3_PRIORITY_REG_bit;
} @ 0xFF540A;
  
 

__no_init volatile union
{
  unsigned short PC_START_REG;
  struct
  {
    unsigned short PC_START10    : 2;  
    unsigned short PC_START      : 14;  
  } PC_START_REG_bit;
} @ 0xFF540C;
  
 

/*-------------------------------------------------------------------------
 *   Codec registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CODEC_MIC_REG;
  struct
  {
    unsigned short MIC_MODE      : 2;  
    unsigned short MIC_PD        : 1;  
    unsigned short MIC_MUTE      : 1;  
    unsigned short MIC_GAIN      : 4;  
    unsigned short MIC_OFFCOM_SG : 1;  
    unsigned short MIC_OFFCOM_ON : 1;  
    unsigned short DSP_CTRL      : 1;  
    unsigned short MICH_ON       : 1;  
    unsigned short MIC_CADJ      : 2;  
  } CODEC_MIC_REG_bit;
} @ 0xFF5800;
  
 

__no_init volatile union
{
  unsigned short CODEC_LSR_REG;
  struct
  {
    unsigned short LSRP_MODE     : 2;  
    unsigned short LSRP_PD       : 1;  
    unsigned short LSRN_MODE     : 2;  
    unsigned short LSRN_PD       : 1;  
    unsigned short LSRATT        : 3;  
    unsigned short LSREN_SE      : 1;  
  } CODEC_LSR_REG_bit;
} @ 0xFF5802;
  
 

__no_init volatile union
{
  unsigned short CODEC_VREF_REG;
  struct
  {
    unsigned short VREF_PD       : 1;  
    unsigned short VREF_FILT_PD  : 1;  
    unsigned short VREF_FILT_CADJ : 16;  
    unsigned short VREF_INIT     : 1;  
    unsigned short AMP1V5_PD     : 1;  
    unsigned short VREF_BG_PD    : 1;  
    unsigned short BIAS_PD       : 1;  
    unsigned short AGND_LSR_PD   : 1;  
    unsigned short REFINT_PD     : 1;  
  } CODEC_VREF_REG_bit;
} @ 0xFF5804;
  
 

__no_init volatile union
{
  unsigned short CODEC_TONE_REG;
  struct
  {
    unsigned short CID_PD        : 1;  
    unsigned short CID_PR_DIS    : 1;  
    unsigned short RNG_PD        : 1;  
    unsigned short RNG_PR_DIS    : 1;  
    unsigned short PARA_PD       : 1;  
    unsigned short PARA_PR_DIS   : 1;  
    unsigned short RNG_CMP_PD    : 1;  
  } CODEC_TONE_REG_bit;
} @ 0xFF5806;
  
 

__no_init volatile union
{
  unsigned short CODEC_ADDA_REG;
  struct
  {
    unsigned short DA_PD         : 1;  
    unsigned short AD_PD         : 1;  
    unsigned short DA_CADJ       : 2;  
    unsigned short AD_CADJ       : 2;  
    unsigned short DA_DITH_OFF   : 1;  
    unsigned short AD_DITH_OFF   : 1;  
    unsigned short DA_HBW        : 1;  
    unsigned short LPF_PD        : 1;  
    unsigned short LPF_BW        : 3;  
    unsigned short ADC_VREF_LSR  : 2;  
    unsigned short AUTO_SYNC     : 1;  
  } CODEC_ADDA_REG_bit;
} @ 0xFF5808;
  
 __no_init volatile unsigned short CODEC_OFFSET1_REG @ 0xFF580A;  
  
 

__no_init volatile union
{
  unsigned short CODEC_TEST_CTRL_REG;
  struct
  {
    unsigned short TCR           : 12;  
    unsigned short COR_ON        : 1;  
    unsigned short COR_STAT      : 1;  
    unsigned short CODEC_PROT    : 1;  
  } CODEC_TEST_CTRL_REG_bit;
} @ 0xFF580C;
  
 __no_init volatile unsigned short CODEC_OFFSET2_REG @ 0xFF580E;  
  
 

/*-------------------------------------------------------------------------
 *   ClassD registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CLASSD_CTRL_REG;
  struct
  {
    unsigned short CLASSD_PD     : 1;  
    unsigned short CLASSD_PROT   : 1;  
    unsigned short CLASSD_VOUT   : 2;  
    unsigned short CLASSD_CLIP   : 3;  
    unsigned short CLASSD_INT_BIT : 1;  
    unsigned short CLASSD_DITH_D : 2;  
    unsigned short CLASSD_DITH_A : 2;  
    unsigned short CLASSD_MODE   : 1;  
    unsigned short CLASSD_MINT   : 1;  
    unsigned short CLASSD_MOPEN  : 1;  
    unsigned short CLASSD_POPEN  : 1;  
  } CLASSD_CTRL_REG_bit;
} @ 0xFF5C00;
  
 __no_init volatile unsigned short CLASSD_CLEAR_INT_REG @ 0xFF5C02;  
  
 

__no_init volatile union
{
  unsigned short CLASSD_BUZZER_REG;
  struct
  {
    unsigned short CLASSD_BUZ_GAIN : 4;  
    unsigned short CLASSD_BUZ_MODE : 1;  
  } CLASSD_BUZZER_REG_bit;
} @ 0xFF5C04;
  
 

__no_init volatile union
{
  unsigned short CLASSD_TEST_REG;
  struct
  {
    unsigned short CLASSD_SWITCH : 1;  
    unsigned short CLASSD_RST_D  : 1;  
    unsigned short CLASSD_RST_A  : 1;  
    unsigned short CLASSD_FORCE  : 1;  
    unsigned short CLASSD_DIG_MUTE : 1;  
    unsigned short CLASSD_ANA_TEST : 3;  
  } CLASSD_TEST_REG_bit;
} @ 0xFF5C06;
  
 

__no_init volatile union
{
  unsigned short CLASSD_NR_REG;
  struct
  {
    unsigned short CLASSD_NR_ACTIVE : 1;  
    unsigned short CLASSD_NR_LVL : 3;  
    unsigned short CLASSD_NR_TON : 4;  
    unsigned short CLASSD_NR_HYST : 2;  
    unsigned short CLASSD_NR_ZERO : 2;  
  } CLASSD_NR_REG_bit;
} @ 0xFF5C08;
  
 

/*-------------------------------------------------------------------------
 *   DIP registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short DIP_STACK_REG @ 0xFF6000;  
  
 

__no_init volatile union
{
  unsigned short DIP_PC_REG;
  struct
  {
    unsigned short DIP_PC        : 8;  
    unsigned short DIP_BANK      : 1;  
  } DIP_PC_REG_bit;
} @ 0xFF6002;
  
 

__no_init volatile union
{
  unsigned short DIP_STATUS_REG;
  struct
  {
    unsigned short DIP_INT_VEC   : 4;  
    unsigned short PD1_INT       : 1;  
    unsigned short DIP_BRK_INT   : 1;  
    unsigned short PRESCALER     : 1;  
    unsigned short URST          : 1;  
  } DIP_STATUS_REG_bit;
} @ 0xFF6004;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL_REG;
  struct
  {
    unsigned short DIP_INT_VEC   : 4;  
    unsigned short PD1_INT       : 1;  
    unsigned short DIP_BRK_INT   : 1;  
    unsigned short PRESCALER     : 1;  
    unsigned short URST          : 1;  
  } DIP_CTRL_REG_bit;
} @ 0xFF6006;
  
 

__no_init volatile union
{
  unsigned short DIP_STATUS1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC  : 4;  
  } DIP_STATUS1_REG_bit;
} @ 0xFF6008;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC  : 4;  
  } DIP_CTRL1_REG_bit;
} @ 0xFF600A;
  
 

__no_init volatile union
{
  unsigned short DIP_SLOT_NUMBER_REG;
  struct
  {
    unsigned short SLOT_CNTER    : 5;  
  } DIP_SLOT_NUMBER_REG_bit;
} @ 0xFF600C;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL2_REG;
  struct
  {
    unsigned short DBUF          : 1;  
    unsigned short PRE_ACT       : 1;  
    unsigned short BRK_PRE_OVR   : 1;  
    unsigned short               : 1;  
    unsigned short PD1_INT       : 1;  
    unsigned short DIP_BRK       : 1;  
    unsigned short               : 2;  
    unsigned short SLOTCNT_RES   : 1;  
  } DIP_CTRL2_REG_bit;
} @ 0xFF600E;
  
 

__no_init volatile union
{
  unsigned short DIP_MOD_SEL_REG;
  struct
  {
    unsigned short ARMOD0        : 1;  
    unsigned short ARMOD1        : 1;  
    unsigned short ARMOD2        : 1;  
    unsigned short ARMOD3        : 1;  
    unsigned short AWMOD0        : 1;  
    unsigned short AWMOD1        : 1;  
    unsigned short AWMOD2        : 1;  
    unsigned short AWMOD3        : 1;  
  } DIP_MOD_SEL_REG_bit;
} @ 0xFF6012;
  
 __no_init volatile unsigned short DIP_MOD_VAL_REG @ 0xFF6014;  
  
 

/*-------------------------------------------------------------------------
 *   BMC registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short BMC_CTRL_REG;
  struct
  {
    unsigned short               : 8;  
    unsigned short SIO_PD        : 1;  
    unsigned short               : 4;  
    unsigned short BCNT_INH      : 1;  
  } BMC_CTRL_REG_bit;
} @ 0xFF6400;
  
 

__no_init volatile union
{
  unsigned short BMC_CTRL2_REG;
  struct
  {
    unsigned short               : 3;  
    unsigned short RCV_CTL       : 5;  
    unsigned short RCK_SEL       : 1;  
  } BMC_CTRL2_REG_bit;
} @ 0xFF6402;
  
 __no_init volatile unsigned short BMC_TX_SFIELDL_REG @ 0xFF6404;  
  
 __no_init volatile unsigned short BMC_TX_SFIELDH_REG @ 0xFF6406;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDL_REG @ 0xFF6408;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDH_REG @ 0xFF640A;  
  
 

/*-------------------------------------------------------------------------
 *   RF registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short RF_BURST_MODE_CTRL_REG;
  struct
  {
    unsigned short CN            : 7;  
    unsigned short RFCAL         : 6;  
    unsigned short RSSI_PA_MODE  : 1;  
    unsigned short FAD           : 2;  
    unsigned short RX_TX         : 2;  
  } RF_BURST_MODE_CTRL_REG_bit;
} @ 0xFF7000;
  
 

__no_init volatile union
{
  unsigned short RF_ALW_EN_REG;
  struct
  {
    unsigned short PORT4_ALW_EN  : 1;  
    unsigned short PORT3_ALW_EN  : 1;  
    unsigned short PORT2_ALW_EN  : 1;  
    unsigned short PORT1_ALW_EN  : 1;  
    unsigned short PLLCLOSED_ALW_EN : 1;  
    unsigned short SYNTH_ALW_EN  : 1;  
    unsigned short BIAS_ALW_EN   : 1;  
    unsigned short RSSIPH_ALW_EN : 1;  
    unsigned short DEM_ALW_EN    : 1;  
    unsigned short ADC_ALW_EN    : 1;  
    unsigned short IF_ALW_EN     : 1;  
    unsigned short LNAMIX_ALW_EN : 1;  
    unsigned short PADR_ALW_EN   : 1;  
  } RF_ALW_EN_REG_bit;
} @ 0xFF7008;
  
 __no_init volatile unsigned short RF_PORT_RSSI_SI_REG @ 0xFF700A;  
  
 __no_init volatile unsigned short RF_TX_SI_REG @ 0xFF700C;  
  
 __no_init volatile unsigned short RF_RX_SI_REG @ 0xFF700E;  
  
 

__no_init volatile union
{
  unsigned short RF_PORT1_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short EN_BY_TX      : 1;  
    unsigned short EN_BY_RX      : 1;  
    unsigned short SSI           : 1;  
    unsigned short PA_PS         : 1;  
  } RF_PORT1_DCF_REG_bit;
} @ 0xFF7010;
  
 

__no_init volatile union
{
  unsigned short RF_PORT2_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short EN_BY_TX      : 1;  
    unsigned short EN_BY_RX      : 1;  
    unsigned short SSI           : 1;  
    unsigned short PA_PS         : 1;  
  } RF_PORT2_DCF_REG_bit;
} @ 0xFF7012;
  
 

__no_init volatile union
{
  unsigned short RF_PORT3_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short EN_BY_TX      : 1;  
    unsigned short EN_BY_RX      : 1;  
    unsigned short SSI           : 1;  
    unsigned short PA_PS         : 1;  
  } RF_PORT3_DCF_REG_bit;
} @ 0xFF7014;
  
 

__no_init volatile union
{
  unsigned short RF_PORT4_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short EN_BY_TX      : 1;  
    unsigned short EN_BY_RX      : 1;  
    unsigned short SSI           : 1;  
    unsigned short PA_PS         : 1;  
  } RF_PORT4_DCF_REG_bit;
} @ 0xFF7016;
  
 

__no_init volatile union
{
  unsigned short RF_PLLCLOSED_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short               : 1;  
    unsigned short SSI           : 1;  
  } RF_PLLCLOSED_DCF_REG_bit;
} @ 0xFF7018;
  
 

__no_init volatile union
{
  unsigned short RF_SYNTH_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
  } RF_SYNTH_DCF_REG_bit;
} @ 0xFF701A;
  
 

__no_init volatile union
{
  unsigned short RF_BIAS_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
  } RF_BIAS_DCF_REG_bit;
} @ 0xFF701C;
  
 

__no_init volatile union
{
  unsigned short RF_RSSIPH_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
  } RF_RSSIPH_DCF_REG_bit;
} @ 0xFF701E;
  
 

__no_init volatile union
{
  unsigned short RF_DEM_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short               : 1;  
    unsigned short SSI           : 1;  
  } RF_DEM_DCF_REG_bit;
} @ 0xFF7020;
  
 

__no_init volatile union
{
  unsigned short RF_ADC_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short               : 1;  
    unsigned short SSI           : 1;  
  } RF_ADC_DCF_REG_bit;
} @ 0xFF7022;
  
 

__no_init volatile union
{
  unsigned short RF_IF_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short               : 1;  
    unsigned short SSI           : 1;  
  } RF_IF_DCF_REG_bit;
} @ 0xFF7024;
  
 

__no_init volatile union
{
  unsigned short RF_LNAMIX_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short               : 1;  
    unsigned short SSI           : 1;  
  } RF_LNAMIX_DCF_REG_bit;
} @ 0xFF7026;
  
 

__no_init volatile union
{
  unsigned short RF_PADR_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET    : 6;  
    unsigned short RESET_OFFSET  : 6;  
    unsigned short DIS           : 1;  
    unsigned short RX_SENSITIVE  : 1;  
    unsigned short PADR_SSI      : 2;  
  } RF_PADR_DCF_REG_bit;
} @ 0xFF7028;
  
 

__no_init volatile union
{
  unsigned short RF_FAD_WINDOW_DCF_REG;
  struct
  {
    unsigned short FAD_SWAP      : 6;  
    unsigned short FAD_DECIDE    : 6;  
  } RF_FAD_WINDOW_DCF_REG_bit;
} @ 0xFF702A;
  
 

__no_init volatile union
{
  unsigned short RF_RFCAL_CTRL_REG;
  struct
  {
    unsigned short RFCAL_STEPS   : 3;  
    unsigned short RFCAL_MODE    : 2;  
    unsigned short RFCAL_PERIOD  : 2;  
  } RF_RFCAL_CTRL_REG_bit;
} @ 0xFF7040;
  
 

__no_init volatile union
{
  unsigned short RF_DEM_CTRL_REG;
  struct
  {
    unsigned short DEM_INVERT    : 1;  
    unsigned short SLICE_EN      : 1;  
    unsigned short SLICE_EARLY   : 1;  
    unsigned short SLICE_VAL     : 8;  
  } RF_DEM_CTRL_REG_bit;
} @ 0xFF7044;
  
 

__no_init volatile union
{
  unsigned short RF_PREAMBLE_REG;
  struct
  {
    unsigned short PREAMBLE_DEL  : 6;  
    unsigned short AFC_VAL       : 2;  
    unsigned short AFC_EN        : 1;  
    unsigned short AFC_SETTLE_DEL : 2;  
    unsigned short PREAMBLE_SYM  : 2;  
    unsigned short GATE_DATA     : 1;  
    unsigned short HALF_BIT_RATE : 1;  
    unsigned short SYNC_RX_DATA  : 1;  
  } RF_PREAMBLE_REG_bit;
} @ 0xFF7046;
  
 

__no_init volatile union
{
  unsigned short RF_RSSI_REG;
  struct
  {
    unsigned short RFCAL_CAP     : 6;  
    unsigned short               : 2;  
    unsigned short RSSI_VAL      : 6;  
    unsigned short FAD_CHOICE    : 1;  
  } RF_RSSI_REG_bit;
} @ 0xFF7048;
  
 

__no_init volatile union
{
  unsigned short RF_PORT_CTRL_REG;
  struct
  {
    unsigned short PORT1_INV     : 1;  
    unsigned short PORT2_INV     : 1;  
    unsigned short PORT3_INV     : 1;  
    unsigned short PORT4_INV     : 1;  
    unsigned short ANT_INACTIVE_VAL : 1;  
  } RF_PORT_CTRL_REG_bit;
} @ 0xFF704A;
  
 

__no_init volatile union
{
  unsigned short RF_PAD_IO_REG;
  struct
  {
    unsigned short P0_OE         : 1;  
    unsigned short P0N_OE        : 1;  
    unsigned short P1_OE         : 1;  
    unsigned short P2_OE         : 1;  
    unsigned short P3_OE         : 1;  
    unsigned short P4_OE         : 1;  
    unsigned short P0_IE         : 1;  
    unsigned short PAD_OE        : 6;  
  } RF_PAD_IO_REG_bit;
} @ 0xFF704C;
  
 

__no_init volatile union
{
  unsigned short RF_TRIM_CTRL_REG;
  struct
  {
    unsigned short               : 4;  
    unsigned short PADR_ITRIM    : 2;  
  } RF_TRIM_CTRL_REG_bit;
} @ 0xFF704E;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL1_REG;
  struct
  {
    unsigned short CH_ZERO       : 13;  
    unsigned short SGN_NEG       : 1;  
    unsigned short CS_MO         : 2;  
  } RF_PLL_CTRL1_REG_bit;
} @ 0xFF7050;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL2_REG;
  struct
  {
    unsigned short GAUSS_GAIN    : 8;  
    unsigned short MODINDEX      : 6;  
    unsigned short MODE20M       : 1;  
    unsigned short MODE58        : 1;  
  } RF_PLL_CTRL2_REG_bit;
} @ 0xFF7052;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL3_REG;
  struct
  {
    unsigned short               : 10;  
    unsigned short FASTLOCK      : 1;  
    unsigned short LOCK_TIME     : 2;  
  } RF_PLL_CTRL3_REG_bit;
} @ 0xFF7054;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL4_REG;
  struct
  {
    unsigned short MODCAL_PERIOD : 8;  
    unsigned short MODCAL_TRIG   : 1;  
    unsigned short SD1_ORDER     : 2;  
    unsigned short SD2_ORDER     : 2;  
    unsigned short KMOD_ALPHA    : 3;  
  } RF_PLL_CTRL4_REG_bit;
} @ 0xFF7056;
  
 

__no_init volatile union
{
  unsigned short RF_SLICER_REG;
  struct
  {
    unsigned short TRACK_SLICE   : 1;  
    unsigned short DECIDE_ON_AVG : 1;  
    unsigned short SLICE_LOW     : 6;  
  } RF_SLICER_REG_bit;
} @ 0xFF7058;
  
 

__no_init volatile union
{
  unsigned short RF_SLICER_RESULT_REG;
  struct
  {
    unsigned short AFC_VAL       : 2;  
    unsigned short SLICE_VAL     : 8;  
  } RF_SLICER_RESULT_REG_bit;
} @ 0xFF705A;
  
 __no_init volatile unsigned short RF_GAUSS_GAIN_RESULT_REG @ 0xFF705C;  
  
 

__no_init volatile union
{
  unsigned short RF_BURST_MODE_SHADOW1_REG;
  struct
  {
    unsigned short CN_SHW        : 8;  
    unsigned short RFCAL_SHW     : 6;  
    unsigned short RSSI_PA_MODE_SHW : 1;  
  } RF_BURST_MODE_SHADOW1_REG_bit;
} @ 0xFF7070;
  
 

__no_init volatile union
{
  unsigned short RF_BURST_MODE_SHADOW2_REG;
  struct
  {
    unsigned short FAD_SHW       : 2;  
    unsigned short TX_ASSERT     : 1;  
    unsigned short RX_ASSERT     : 1;  
    unsigned short SHADOW_EN     : 1;  
  } RF_BURST_MODE_SHADOW2_REG_bit;
} @ 0xFF7072;
  
 

__no_init volatile union
{
  unsigned short RF_DCF_MONITOR_REG;
  struct
  {
    unsigned short DP0_SEL       : 4;  
    unsigned short DP1_SEL       : 4;  
    unsigned short DP2_SEL       : 4;  
    unsigned short DP3_SEL       : 4;  
  } RF_DCF_MONITOR_REG_bit;
} @ 0xFF7074;
  
 

__no_init volatile union
{
  unsigned short RF_SYNTH_CTRL1_REG;
  struct
  {
    unsigned short VCO_EXTERNAL  : 1;  
    unsigned short VCO_VTUNE_MID : 1;  
    unsigned short VCO_MOD_EN    : 1;  
    unsigned short VCO_CUR_SET   : 1;  
    unsigned short LF_VCO_DIS    : 1;  
    unsigned short VCO_TUNE_EXT  : 1;  
    unsigned short               : 1;  
    unsigned short DIV2_EN_ALL   : 1;  
    unsigned short DIV2_CUR_SET  : 3;  
    unsigned short               : 1;  
    unsigned short PFD_SLOW_RESET : 1;  
    unsigned short PFD_POLARITY  : 1;  
    unsigned short GDAC_VCO_DIS  : 1;  
    unsigned short VCO_MOD_EXT   : 1;  
  } RF_SYNTH_CTRL1_REG_bit;
} @ 0xFF7080;
  
 

__no_init volatile union
{
  unsigned short RF_SYNTH_CTRL2_REG;
  struct
  {
    unsigned short VCO_BIAS_SWITCH : 2;  
    unsigned short               : 5;  
    unsigned short LF_BW_TRIM    : 3;  
    unsigned short CP_DRIVE      : 2;  
    unsigned short DIV2_IR_TRIM  : 4;  
  } RF_SYNTH_CTRL2_REG_bit;
} @ 0xFF7082;
  
 

__no_init volatile union
{
  unsigned short RF_AGC_REG;
  struct
  {
    unsigned short AGC12_EXTERN  : 1;  
    unsigned short               : 1;  
    unsigned short AGC_FREEZE    : 1;  
    unsigned short AGC_PD_RESET  : 1;  
    unsigned short GAIN_AGC1     : 4;  
    unsigned short GAIN_AGC2     : 3;  
  } RF_AGC_REG_bit;
} @ 0xFF7084;
  
 

__no_init volatile union
{
  unsigned short RF_AGC12_TH_REG;
  struct
  {
    unsigned short AGC12_TH_LOW  : 7;  
    unsigned short AGC12_TH_HIGH : 7;  
  } RF_AGC12_TH_REG_bit;
} @ 0xFF7086;
  
 

__no_init volatile union
{
  unsigned short RF_AGC12_ALPHA_REG;
  struct
  {
    unsigned short AGC12_ALPHA   : 6;  
  } RF_AGC12_ALPHA_REG_bit;
} @ 0xFF7088;
  
 

__no_init volatile union
{
  unsigned short RF_DC_OFFSET_REG;
  struct
  {
    unsigned short DC_OFFSET     : 6;  
    unsigned short               : 6;  
    unsigned short DC_OFFSET_EXTERN : 1;  
  } RF_DC_OFFSET_REG_bit;
} @ 0xFF708C;
  
 

__no_init volatile union
{
  unsigned short RF_DC_OFFSET34_REG;
  struct
  {
    unsigned short DC_OFFSET_GAIN3 : 6;  
    unsigned short DC_OFFSET_GAIN4 : 6;  
  } RF_DC_OFFSET34_REG_bit;
} @ 0xFF708E;
  
 

__no_init volatile union
{
  unsigned short RF_IQ_DC_OFFSET_REG;
  struct
  {
    unsigned short DC_OFFSET_GAIN5 : 6;  
    unsigned short IF_IOS_CAL    : 4;  
    unsigned short IF_QOS_CAL    : 4;  
    unsigned short IQOS_CAL_DIS  : 1;  
  } RF_IQ_DC_OFFSET_REG_bit;
} @ 0xFF7090;
  
 

__no_init volatile union
{
  unsigned short RF_IF_CTRL_REG;
  struct
  {
    unsigned short IF_CAL_CAP    : 6;  
    unsigned short EXTERN_IF_CAL_CAP : 1;  
    unsigned short IF_CUR_SET    : 2;  
    unsigned short IF_MUTE       : 1;  
    unsigned short IF_CAPA_BIAS  : 2;  
    unsigned short IF_TEST_SELECT : 4;  
  } RF_IF_CTRL_REG_bit;
} @ 0xFF7092;
  
 

__no_init volatile union
{
  unsigned short RF_REF_OSC_REG;
  struct
  {
    unsigned short CNT_RO        : 6;  
    unsigned short CNT_CLK       : 9;  
  } RF_REF_OSC_REG_bit;
} @ 0xFF7094;
  
 

__no_init volatile union
{
  unsigned short RF_ADC_CTRL_REG;
  struct
  {
    unsigned short ADC_CUR_SET   : 3;  
    unsigned short ADC_VCO_HI_RANGE : 1;  
    unsigned short ADC_VTUNE_PIN : 1;  
    unsigned short ADC_DIV16_TEST : 1;  
    unsigned short ADC_NCLK_PIN  : 1;  
    unsigned short ADC_USE_EXT_CLK : 1;  
    unsigned short ADC_VCO_ALW_EN : 1;  
    unsigned short ADC_CLOOP_ALW_EN : 1;  
  } RF_ADC_CTRL_REG_bit;
} @ 0xFF7096;
  
 

__no_init volatile union
{
  unsigned short RF_RFIO_CTRL_REG;
  struct
  {
    unsigned short PADR_CSHORT   : 3;  
    unsigned short PADR_CUR_SET  : 2;  
    unsigned short               : 2;  
    unsigned short PADR_ATTN     : 1;  
    unsigned short               : 1;  
    unsigned short LNA_LOWGAIN0  : 1;  
    unsigned short LNA_LOWGAIN1  : 1;  
    unsigned short IRM_GAIN      : 2;  
  } RF_RFIO_CTRL_REG_bit;
} @ 0xFF7098;
  
 

__no_init volatile union
{
  unsigned short RF_BIAS_CTRL_REG;
  struct
  {
    unsigned short FILT_ALW_DIS  : 1;  
    unsigned short BREF_HIGH_CUR : 1;  
    unsigned short BIAS_REF_BGR  : 1;  
    unsigned short EXT_CUR_CONT  : 1;  
    unsigned short BIAS_CONT     : 1;  
    unsigned short LDO_CONT      : 1;  
    unsigned short LDO_ALW_EN    : 1;  
  } RF_BIAS_CTRL_REG_bit;
} @ 0xFF709A;
  
 __no_init volatile unsigned short RF_DRIFT_TEST_REG @ 0xFF709C;  
  
 

__no_init volatile union
{
  unsigned short RF_TEST_MODE_REG;
  struct
  {
    unsigned short TGATE_MIXER_IF : 1;  
    unsigned short TGATE_IF_PINS : 1;  
    unsigned short ADC_TST       : 1;  
    unsigned short RO_TO_PINS    : 1;  
    unsigned short PLL_TST_MODE  : 3;  
    unsigned short DEM_OUT_TST   : 1;  
    unsigned short TEST_DRIFT    : 1;  
    unsigned short DEM_RETRIGGER : 1;  
    unsigned short SLICE_MON     : 1;  
    unsigned short TGATE_MIXER_PINS : 1;  
  } RF_TEST_MODE_REG_bit;
} @ 0xFF709E;
  
 

__no_init volatile union
{
  unsigned short RF_LDO_TEST_REG;
  struct
  {
    unsigned short LDO_SEL       : 4;  
    unsigned short LDO_PARAM_SEL : 2;  
  } RF_LDO_TEST_REG_bit;
} @ 0xFF70A0;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL5_REG;
  struct
  {
    unsigned short MOD_VAL       : 10;  
    unsigned short MOD_VAL_EN    : 1;  
    unsigned short DITH_PERIOD   : 5;  
  } RF_PLL_CTRL5_REG_bit;
} @ 0xFF70AC;
  
 

__no_init volatile union
{
  unsigned short RF_PLL_CTRL6_REG;
  struct
  {
    unsigned short NGAUSS        : 2;  
    unsigned short ANA_DELAY     : 2;  
    unsigned short DIG_DELAY     : 2;  
  } RF_PLL_CTRL6_REG_bit;
} @ 0xFF70AE;
  
 

__no_init volatile union
{
  unsigned short RF_INTERNALPA_REG;
  struct
  {
    unsigned short TEST0         : 1;  
    unsigned short TEST1         : 1;  
    unsigned short TEST2         : 1;  
    unsigned short TEST3         : 1;  
    unsigned short TEST4         : 1;  
    unsigned short TEST5         : 1;  
    unsigned short TEST6         : 1;  
    unsigned short TEST7         : 1;  
    unsigned short TEST8         : 1;  
    unsigned short TEST9         : 1;  
    unsigned short TEST10        : 1;  
    unsigned short TEST11        : 1;  
    unsigned short TEST12        : 1;  
    unsigned short TEST13        : 1;  
    unsigned short TEST14        : 1;  
    unsigned short TEST15        : 1;  
  } RF_INTERNALPA_REG_bit;
} @ 0xFF70B0;
  
 

__no_init volatile union
{
  unsigned short RF_PA_RESERVED1_REG;
  struct
  {
    unsigned short TEST0         : 1;  
    unsigned short TEST1         : 1;  
    unsigned short TEST2         : 1;  
    unsigned short TEST3         : 1;  
    unsigned short TEST4         : 1;  
    unsigned short TEST5         : 1;  
    unsigned short TEST6         : 1;  
    unsigned short TEST7         : 1;  
    unsigned short TEST8         : 1;  
    unsigned short TEST9         : 1;  
    unsigned short TEST10        : 1;  
    unsigned short TEST11        : 1;  
    unsigned short TEST12        : 1;  
    unsigned short TEST13        : 1;  
    unsigned short TEST14        : 1;  
    unsigned short TEST15        : 1;  
  } RF_PA_RESERVED1_REG_bit;
} @ 0xFF70B2;
  
 

__no_init volatile union
{
  unsigned short RF_PA_RESERVED2_REG;
  struct
  {
    unsigned short TEST0         : 1;  
    unsigned short TEST1         : 1;  
    unsigned short TEST2         : 1;  
    unsigned short TEST3         : 1;  
    unsigned short TEST4         : 1;  
    unsigned short TEST5         : 1;  
    unsigned short TEST6         : 1;  
    unsigned short TEST7         : 1;  
    unsigned short TEST8         : 1;  
    unsigned short TEST9         : 1;  
    unsigned short TEST10        : 1;  
    unsigned short TEST11        : 1;  
    unsigned short TEST12        : 1;  
    unsigned short TEST13        : 1;  
    unsigned short TEST14        : 1;  
    unsigned short TEST15        : 1;  
  } RF_PA_RESERVED2_REG_bit;
} @ 0xFF70B4;
  
 

__no_init volatile union
{
  unsigned short RF_IFCAL_RESULT_REG;
  struct
  {
    unsigned short IF_CAL_CAP    : 6;  
    unsigned short IF_IOS_CAL    : 4;  
    unsigned short IF_QOS_CAL    : 4;  
  } RF_IFCAL_RESULT_REG_bit;
} @ 0xFF70B6;
  
 

__no_init volatile union
{
  unsigned short RF_DC_OFFSET12_REG;
  struct
  {
    unsigned short DC_OFFSET_GAIN1 : 6;  
    unsigned short DC_OFFSET_GAIN2 : 6;  
  } RF_DC_OFFSET12_REG_bit;
} @ 0xFF70B8;
  
 

__no_init volatile union
{
  unsigned short RF_AGC_RESULT_REG;
  struct
  {
    unsigned short GAIN_AGC1     : 4;  
    unsigned short GAIN_AGC2     : 3;  
  } RF_AGC_RESULT_REG_bit;
} @ 0xFF70BA;
  
 

__no_init volatile union
{
  unsigned short RF_GAUSS_GAIN_MSB_REG;
  struct
  {
    unsigned short GAUSS_GAIN_MSB : 11;  
  } RF_GAUSS_GAIN_MSB_REG_bit;
} @ 0xFF70BC;
  
 

/*-------------------------------------------------------------------------
 *   Flash registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short FLASH_CTRL_REG;
  struct
  {
    unsigned short PROG_MODE     : 2;  
    unsigned short FLASH_SEL2    : 1;  
    unsigned short FLASH_SEL1    : 1;  
    unsigned short PROG_WRS      : 1;  
    unsigned short PROG_ERS      : 1;  
    unsigned short PROG_INFO_SEL2 : 1;  
    unsigned short PROG_INFO_SEL1 : 1;  
    unsigned short PROG_RMIN     : 1;  
    unsigned short FLASH_WPROT   : 1;  
    unsigned short FLASH_RPROT   : 1;  
  } FLASH_CTRL_REG_bit;
} @ 0xFF7400;
  
 __no_init volatile unsigned short FLASH_PTNVH1_REG @ 0xFF7402;  
  
 __no_init volatile unsigned short FLASH_PTPROG_REG @ 0xFF7404;  
  
 __no_init volatile unsigned short FLASH_PTERASE_REG @ 0xFF7406;  
  
 __no_init volatile unsigned short FLASH_PTME_REG @ 0xFF7408;  
  
 

/*-------------------------------------------------------------------------
 *   Id registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char CHIP_ID_REG @ 0xFFFBF8;  
  
 __no_init volatile unsigned char CHIP_ID2_REG @ 0xFFFBF9;  
  
 __no_init volatile unsigned char CHIP_ID3_REG @ 0xFFFBFA;  
  
 __no_init volatile unsigned char CHIP_MEM_SIZE_REG @ 0xFFFBFB;  
  
 

__no_init volatile union
{
  unsigned char CHIP_REVISION_REG;
  struct
  {
    unsigned char                : 4;  
    unsigned char REVISION_ID    : 4;  
  } CHIP_REVISION_REG_bit;
} @ 0xFFFBFC;
  
 __no_init volatile unsigned char CHIP_TEST1_REG @ 0xFFFBFD;  
  
 __no_init volatile unsigned char CHIP_TEST2_REG @ 0xFFFBFE;  
  
 

/*-------------------------------------------------------------------------
 *   GenDSP registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short DSP_MAIN_SYNC0_REG;
  struct
  {
    unsigned short RAMIN0_SYNC   : 2;  
    unsigned short RAMIN1_SYNC   : 2;  
    unsigned short RAMIN2_SYNC   : 2;  
    unsigned short RAMIN3_SYNC   : 2;  
    unsigned short RAMOUT0_SYNC  : 2;  
    unsigned short RAMOUT1_SYNC  : 2;  
    unsigned short RAMOUT2_SYNC  : 2;  
    unsigned short RAMOUT3_SYNC  : 2;  
  } DSP_MAIN_SYNC0_REG_bit;
} @ 0x1027F80;
  
 

__no_init volatile union
{
  unsigned short DSP_MAIN_SYNC1_REG;
  struct
  {
    unsigned short DSP_SYNC0     : 2;  
    unsigned short DSP_SYNC1     : 2;  
    unsigned short DSP_SYNC2     : 2;  
    unsigned short AD_SYNC       : 2;  
    unsigned short DA_CLASSD_SYNC : 2;  
    unsigned short DA_LSR_SYNC   : 2;  
    unsigned short ADC_SYNC      : 2;  
    unsigned short PCM_SYNC      : 2;  
  } DSP_MAIN_SYNC1_REG_bit;
} @ 0x1027F82;
  
 __no_init volatile unsigned short DSP_MAIN_CNT_REG @ 0x1027F84;  
  
 __no_init volatile unsigned short DSP_ADC0S_REG @ 0x1027F86;  
  
 __no_init volatile unsigned short DSP_ADC1S_REG @ 0x1027F88;  
  
 __no_init volatile unsigned short DSP_CLASSD_REG @ 0x1027F8A;  
  
 

__no_init volatile union
{
  unsigned short DSP_CODEC_MIC_GAIN_REG;
  struct
  {
    unsigned short               : 12;  
    unsigned short DSP_MIC_GAIN  : 4;  
  } DSP_CODEC_MIC_GAIN_REG_bit;
} @ 0x1027F8C;
  
 __no_init volatile unsigned short DSP_CODEC_OUT_REG @ 0x1027F8E;  
  
 __no_init volatile unsigned short DSP_CODEC_IN_REG @ 0x1027F90;  
  
 __no_init volatile unsigned short DSP_RAM_OUT0_REG @ 0x1027F92;  
  
 __no_init volatile unsigned short DSP_RAM_OUT1_REG @ 0x1027F94;  
  
 __no_init volatile unsigned short DSP_RAM_OUT2_REG @ 0x1027F96;  
  
 __no_init volatile unsigned short DSP_RAM_OUT3_REG @ 0x1027F98;  
  
 __no_init volatile unsigned short DSP_RAM_IN0_REG @ 0x1027F9A;  
  
 __no_init volatile unsigned short DSP_RAM_IN1_REG @ 0x1027F9C;  
  
 __no_init volatile unsigned short DSP_RAM_IN2_REG @ 0x1027F9E;  
  
 __no_init volatile unsigned short DSP_RAM_IN3_REG @ 0x1027FA0;  
  
 

__no_init volatile union
{
  unsigned short DSP_ZCROSS1_OUT_REG;
  struct
  {
    unsigned short DSP_ZCROSSx   : 1;  
  } DSP_ZCROSS1_OUT_REG_bit;
} @ 0x1027FA2;
  
 

__no_init volatile union
{
  unsigned short DSP_ZCROSS2_OUT_REG;
  struct
  {
    unsigned short DSP_ZCROSSx   : 1;  
  } DSP_ZCROSS2_OUT_REG_bit;
} @ 0x1027FA4;
  
 __no_init volatile unsigned short DSP_PCM_OUT0_REG @ 0x1027FA6;  
  
 __no_init volatile unsigned short DSP_PCM_OUT1_REG @ 0x1027FA8;  
  
 __no_init volatile unsigned short DSP_PCM_OUT2_REG @ 0x1027FAA;  
  
 __no_init volatile unsigned short DSP_PCM_OUT3_REG @ 0x1027FAC;  
  
 __no_init volatile unsigned short DSP_PCM_IN0_REG @ 0x1027FAE;  
  
 __no_init volatile unsigned short DSP_PCM_IN1_REG @ 0x1027FB0;  
  
 __no_init volatile unsigned short DSP_PCM_IN2_REG @ 0x1027FB2;  
  
 __no_init volatile unsigned short DSP_PCM_IN3_REG @ 0x1027FB4;  
  
 

__no_init volatile union
{
  unsigned short DSP_PCM_CTRL_REG;
  struct
  {
    unsigned short PCM_EN        : 1;  
    unsigned short PCM_MASTER    : 1;  
    unsigned short DSP_PCM_SYNC  : 1;  
    unsigned short PCM_FSC0LEN   : 2;  
    unsigned short PCM_FSC0DEL   : 1;  
    unsigned short PCM_PPOD      : 1;  
    unsigned short PCM_CLKINV    : 1;  
  } DSP_PCM_CTRL_REG_bit;
} @ 0x1027FB6;
  
 __no_init volatile unsigned short DSP_PHASE_INFO_REG @ 0x1027FB8;  
  
 

__no_init volatile union
{
  unsigned short DSP_VQI_REG;
  struct
  {
    unsigned short BVQI_ON       : 4;  
  } DSP_VQI_REG_bit;
} @ 0x1027FBA;
  
 

__no_init volatile union
{
  unsigned short DSP_MAIN_CTRL_REG;
  struct
  {
    unsigned short DSP_MAIN_PRESET : 8;  
    unsigned short DSP_MAIN_CTRL : 2;  
  } DSP_MAIN_CTRL_REG_bit;
} @ 0x1027FBC;
  
 

__no_init volatile union
{
  unsigned short DSP_CLASSD_BUZZOFF_REG;
  struct
  {
    unsigned short               : 15;  
    unsigned short BUZZOFF       : 1;  
  } DSP_CLASSD_BUZZOFF_REG_bit;
} @ 0x1027FBE;
  
 

__no_init volatile union
{
  unsigned short DSP_CTRL_REG;
  struct
  {
    unsigned short               : 2;  
    unsigned short DSP_EN        : 1;  
    unsigned short DSP_CLK_EN    : 1;  
    unsigned short DSP_CR16_INT  : 1;  
    unsigned short               : 3;  
    unsigned short DBG_EN        : 1;  
  } DSP_CTRL_REG_bit;
} @ 0x1027FD0;
  
 __no_init volatile unsigned short DSP_PC_REG @ 0x1027FD2;  
  
 __no_init volatile unsigned short DSP_PC_START_REG @ 0x1027FD4;  
  
 

__no_init volatile union
{
  unsigned short DSP_IRQ_START_REG;
  struct
  {
    unsigned short               : 4;  
    unsigned short DSPx_IRQ_START : 12;  
  } DSP_IRQ_START_REG_bit;
} @ 0x1027FD6;
  
 __no_init volatile unsigned short DSP_INT_REG @ 0x1027FD8;  
  
 __no_init volatile unsigned short DSP_INT_MASK_REG @ 0x1027FDA;  
  
 

__no_init volatile union
{
  unsigned short DSP_INT_PRIO1_REG;
  struct
  {
    unsigned short DSP_INT2_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DSP_INT1_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DSP_INT0_PRIO : 3;  
  } DSP_INT_PRIO1_REG_bit;
} @ 0x1027FDC;
  
 

__no_init volatile union
{
  unsigned short DSP_INT_PRIO2_REG;
  struct
  {
    unsigned short DSP_INT5_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DSP_INT4_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DSP_INT3_PRIO : 3;  
  } DSP_INT_PRIO2_REG_bit;
} @ 0x1027FDE;
  
 

__no_init volatile union
{
  unsigned short DSP_OVERFLOW_REG;
  struct
  {
    unsigned short INT_OVERFLOW  : 6;  
    unsigned short WTF_OVERFLOW  : 1;  
    unsigned short IRQ_OVERFLOW  : 1;  
    unsigned short M_INT_OVERFLOW : 6;  
    unsigned short M_WTF_OVERFLOW : 1;  
    unsigned short M_IRQ_OVERFLOW : 1;  
  } DSP_OVERFLOW_REG_bit;
} @ 0x1027FE0;
  
 __no_init volatile unsigned short DBG_IREG @ 0x1027FF0;  
  
 __no_init volatile unsigned short DBG_INOUT_REG_LSW @ 0x1027FF4;  
  
 __no_init volatile unsigned short DBG_INOUT_REG_MSW @ 0x1027FF6;  
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Clock Registers
 *-------------------------------------------------------------------------*/
CLK_AMBA_REG              DEFINE 0xFF4000
CLK_CODEC_DIV_REG         DEFINE 0xFF4002
CLK_CODEC_REG             DEFINE 0xFF4004
CLK_DSP_REG               DEFINE 0xFF4006
CLK_FREQ_TRIM_REG         DEFINE 0xFF400A
CLK_PER_DIV_REG           DEFINE 0xFF400C
CLK_PER10_DIV_REG         DEFINE 0xFF400E
CLK_PLL_CTRL_REG          DEFINE 0xFF4010
CLK_PLL_DIV_REG           DEFINE 0xFF4012
CLK_XTAL_CTRL_REG         DEFINE 0xFF4018
CLK_AUX_REG               DEFINE 0xFF401A

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/
DMA0_A_STARTL_REG         DEFINE 0xFF4400
DMA0_A_STARTH_REG         DEFINE 0xFF4402
DMA0_B_STARTL_REG         DEFINE 0xFF4404
DMA0_B_STARTH_REG         DEFINE 0xFF4406
DMA0_INT_REG              DEFINE 0xFF4408
DMA0_LEN_REG              DEFINE 0xFF440A
DMA0_CTRL_REG             DEFINE 0xFF440C
DMA0_IDX_REG              DEFINE 0xFF440E
DMA1_A_STARTL_REG         DEFINE 0xFF4410
DMA1_A_STARTH_REG         DEFINE 0xFF4412
DMA1_B_STARTL_REG         DEFINE 0xFF4414
DMA1_B_STARTH_REG         DEFINE 0xFF4416
DMA1_INT_REG              DEFINE 0xFF4418
DMA1_LEN_REG              DEFINE 0xFF441A
DMA1_CTRL_REG             DEFINE 0xFF441C
DMA1_IDX_REG              DEFINE 0xFF441E
DMA2_A_STARTL_REG         DEFINE 0xFF4420
DMA2_A_STARTH_REG         DEFINE 0xFF4422
DMA2_B_STARTL_REG         DEFINE 0xFF4424
DMA2_B_STARTH_REG         DEFINE 0xFF4426
DMA2_INT_REG              DEFINE 0xFF4428
DMA2_LEN_REG              DEFINE 0xFF442A
DMA2_CTRL_REG             DEFINE 0xFF442C
DMA2_IDX_REG              DEFINE 0xFF442E
DMA3_A_STARTL_REG         DEFINE 0xFF4430
DMA3_A_STARTH_REG         DEFINE 0xFF4432
DMA3_B_STARTL_REG         DEFINE 0xFF4434
DMA3_B_STARTH_REG         DEFINE 0xFF4436
DMA3_INT_REG              DEFINE 0xFF4438
DMA3_LEN_REG              DEFINE 0xFF443A
DMA3_CTRL_REG             DEFINE 0xFF443C
DMA3_IDX_REG              DEFINE 0xFF443E

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/
TEST_ENV_REG              DEFINE 0xFF4800
TEST_CTRL_REG             DEFINE 0xFF4802
TEST_CTRL2_REG            DEFINE 0xFF4804
BANDGAP_REG               DEFINE 0xFF4810
BAT_CTRL_REG              DEFINE 0xFF4812
BAT_CTRL2_REG             DEFINE 0xFF4814
BAT_STATUS_REG            DEFINE 0xFF4816
BAT_SOC_HIGH_REG          DEFINE 0xFF4818
BAT_SOC_LOW_REG           DEFINE 0xFF481A
CP_CTRL_REG               DEFINE 0xFF481C
PAD_CTRL_REG              DEFINE 0xFF481E
P0_DATA_REG               DEFINE 0xFF4830
P0_SET_DATA_REG           DEFINE 0xFF4832
P0_RESET_DATA_REG         DEFINE 0xFF4834
P0_DIR_REG                DEFINE 0xFF4836
P0_MODE_REG               DEFINE 0xFF4838
P1_DATA_REG               DEFINE 0xFF4840
P1_SET_DATA_REG           DEFINE 0xFF4842
P1_RESET_DATA_REG         DEFINE 0xFF4844
P1_DIR_REG                DEFINE 0xFF4846
P1_MODE_REG               DEFINE 0xFF4848
P2_DATA_REG               DEFINE 0xFF4850
P2_SET_DATA_REG           DEFINE 0xFF4852
P2_RESET_DATA_REG         DEFINE 0xFF4854
P2_DIR_REG                DEFINE 0xFF4856
P2_MODE_REG               DEFINE 0xFF4858
P3_DATA_REG               DEFINE 0xFF4860
P3_SET_DATA_REG           DEFINE 0xFF4862
P3_RESET_DATA_REG         DEFINE 0xFF4864
P3_DIR_REG                DEFINE 0xFF4866
P3_MODE_REG               DEFINE 0xFF4868

/*-------------------------------------------------------------------------
 *   UART registers
 *-------------------------------------------------------------------------*/
UART_CTRL_REG             DEFINE 0xFF4900
UART_RX_TX_REG            DEFINE 0xFF4902
UART_CLEAR_TX_INT_REG     DEFINE 0xFF4904
UART_CLEAR_RX_INT_REG     DEFINE 0xFF4906
UART_ERROR_REG            DEFINE 0xFF4908
ACCESS1_IN_OUT_REG        DEFINE 0xFF4920
ACCESS1_CTRL_REG          DEFINE 0xFF4922
ACCESS1_CLEAR_INT_REG     DEFINE 0xFF4924
ACCESS2_IN_OUT_REG        DEFINE 0xFF4930
ACCESS2_CTRL_REG          DEFINE 0xFF4932
ACCESS2_CLEAR_INT_REG     DEFINE 0xFF4934

/*-------------------------------------------------------------------------
 *   SPI registers
 *-------------------------------------------------------------------------*/
SPI_CTRL_REG              DEFINE 0xFF4940
SPI_RX_TX_REG0            DEFINE 0xFF4942
SPI_RX_TX_REG1            DEFINE 0xFF4944
SPI_CLEAR_INT_REG         DEFINE 0xFF4946

/*-------------------------------------------------------------------------
 *   ADC registers
 *-------------------------------------------------------------------------*/
AD_CTRL_REG               DEFINE 0xFF4960
AD_CTRL1_REG              DEFINE 0xFF4962
AD_CLEAR_INT_REG          DEFINE 0xFF4964
ADC0_REG                  DEFINE 0xFF4966
ADC1_REG                  DEFINE 0xFF4968

/*-------------------------------------------------------------------------
 *   Timer registers
 *-------------------------------------------------------------------------*/
TIMER_CTRL_REG            DEFINE 0xFF4970
TIMER0_ON_REG             DEFINE 0xFF4972
TIMER0_RELOAD_M_REG       DEFINE 0xFF4974
TIMER0_RELOAD_N_REG       DEFINE 0xFF4976
TIMER1_RELOAD_M_REG       DEFINE 0xFF4978
TIMER1_RELOAD_N_REG       DEFINE 0xFF497A
TIMER2_DUTY1_REG          DEFINE 0xFF497C
TIMER2_DUTY2_REG          DEFINE 0xFF497E
TIMER2_FREQ_REG           DEFINE 0xFF4980
TONE_CTRL1_REG            DEFINE 0xFF4990
TONE_COUNTER1_REG         DEFINE 0xFF4992
TONE_LATCH1_REG           DEFINE 0xFF4994
TONE_CLEAR_INT1_REG       DEFINE 0xFF4996
TONE_CTRL2_REG            DEFINE 0xFF4998
TONE_COUNTER2_REG         DEFINE 0xFF499A
TONE_LATCH2_REG           DEFINE 0xFF499C
TONE_CLEAR_INT2_REG       DEFINE 0xFF499E
KEY_GP_INT_REG            DEFINE 0xFF49B0
KEY_BOARD_INT_REG         DEFINE 0xFF49B2
KEY_DEBOUNCE_REG          DEFINE 0xFF49B4
KEY_STATUS_REG            DEFINE 0xFF49B6
WATCHDOG_REG              DEFINE 0xFF4C00
SET_FREEZE_REG            DEFINE 0xFF5000
RESET_FREEZE_REG          DEFINE 0xFF5002
DEBUG_REG                 DEFINE 0xFF5004
MEM_CONFIG_REG            DEFINE 0xFF5006

/*-------------------------------------------------------------------------
 *   Trace registers
 *-------------------------------------------------------------------------*/
TRACE_CTRL_REG            DEFINE 0xFF5020
TRACE_STATUS_REG          DEFINE 0xFF5022
TRACE_START0_REG          DEFINE 0xFF5024
TRACE_LEN0_REG            DEFINE 0xFF5026
TRACE_START1_REG          DEFINE 0xFF5028
TRACE_LEN1_REG            DEFINE 0xFF502A
TRACE_TIMERL_REG          DEFINE 0xFF502C
TRACE_TIMERH_REG          DEFINE 0xFF502E

/*-------------------------------------------------------------------------
 *   Interrupt registers
 *-------------------------------------------------------------------------*/
SET_INT_PENDING_REG       DEFINE 0xFF5400
RESET_INT_PENDING_REG     DEFINE 0xFF5402
INT0_PRIORITY_REG         DEFINE 0xFF5404
INT1_PRIORITY_REG         DEFINE 0xFF5406
INT2_PRIORITY_REG         DEFINE 0xFF5408
INT3_PRIORITY_REG         DEFINE 0xFF540A
PC_START_REG              DEFINE 0xFF540C

/*-------------------------------------------------------------------------
 *   Codec registers
 *-------------------------------------------------------------------------*/
CODEC_MIC_REG             DEFINE 0xFF5800
CODEC_LSR_REG             DEFINE 0xFF5802
CODEC_VREF_REG            DEFINE 0xFF5804
CODEC_TONE_REG            DEFINE 0xFF5806
CODEC_ADDA_REG            DEFINE 0xFF5808
CODEC_OFFSET1_REG         DEFINE 0xFF580A
CODEC_TEST_CTRL_REG       DEFINE 0xFF580C
CODEC_OFFSET2_REG         DEFINE 0xFF580E

/*-------------------------------------------------------------------------
 *   ClassD registers
 *-------------------------------------------------------------------------*/
CLASSD_CTRL_REG           DEFINE 0xFF5C00
CLASSD_CLEAR_INT_REG      DEFINE 0xFF5C02
CLASSD_BUZZER_REG         DEFINE 0xFF5C04
CLASSD_TEST_REG           DEFINE 0xFF5C06
CLASSD_NR_REG             DEFINE 0xFF5C08

/*-------------------------------------------------------------------------
 *   DIP registers
 *-------------------------------------------------------------------------*/
DIP_STACK_REG             DEFINE 0xFF6000
DIP_PC_REG                DEFINE 0xFF6002
DIP_STATUS_REG            DEFINE 0xFF6004
DIP_CTRL_REG              DEFINE 0xFF6006
DIP_STATUS1_REG           DEFINE 0xFF6008
DIP_CTRL1_REG             DEFINE 0xFF600A
DIP_SLOT_NUMBER_REG       DEFINE 0xFF600C
DIP_CTRL2_REG             DEFINE 0xFF600E
DIP_MOD_SEL_REG           DEFINE 0xFF6012
DIP_MOD_VAL_REG           DEFINE 0xFF6014

/*-------------------------------------------------------------------------
 *   BMC registers
 *-------------------------------------------------------------------------*/
BMC_CTRL_REG              DEFINE 0xFF6400
BMC_CTRL2_REG             DEFINE 0xFF6402
BMC_TX_SFIELDL_REG        DEFINE 0xFF6404
BMC_TX_SFIELDH_REG        DEFINE 0xFF6406
BMC_RX_SFIELDL_REG        DEFINE 0xFF6408
BMC_RX_SFIELDH_REG        DEFINE 0xFF640A

/*-------------------------------------------------------------------------
 *   RF registers
 *-------------------------------------------------------------------------*/
RF_BURST_MODE_CTRL_REG    DEFINE 0xFF7000
RF_ALW_EN_REG             DEFINE 0xFF7008
RF_PORT_RSSI_SI_REG       DEFINE 0xFF700A
RF_TX_SI_REG              DEFINE 0xFF700C
RF_RX_SI_REG              DEFINE 0xFF700E
RF_PORT1_DCF_REG          DEFINE 0xFF7010
RF_PORT2_DCF_REG          DEFINE 0xFF7012
RF_PORT3_DCF_REG          DEFINE 0xFF7014
RF_PORT4_DCF_REG          DEFINE 0xFF7016
RF_PLLCLOSED_DCF_REG      DEFINE 0xFF7018
RF_SYNTH_DCF_REG          DEFINE 0xFF701A
RF_BIAS_DCF_REG           DEFINE 0xFF701C
RF_RSSIPH_DCF_REG         DEFINE 0xFF701E
RF_DEM_DCF_REG            DEFINE 0xFF7020
RF_ADC_DCF_REG            DEFINE 0xFF7022
RF_IF_DCF_REG             DEFINE 0xFF7024
RF_LNAMIX_DCF_REG         DEFINE 0xFF7026
RF_PADR_DCF_REG           DEFINE 0xFF7028
RF_FAD_WINDOW_DCF_REG     DEFINE 0xFF702A
RF_RFCAL_CTRL_REG         DEFINE 0xFF7040
RF_DEM_CTRL_REG           DEFINE 0xFF7044
RF_PREAMBLE_REG           DEFINE 0xFF7046
RF_RSSI_REG               DEFINE 0xFF7048
RF_PORT_CTRL_REG          DEFINE 0xFF704A
RF_PAD_IO_REG             DEFINE 0xFF704C
RF_TRIM_CTRL_REG          DEFINE 0xFF704E
RF_PLL_CTRL1_REG          DEFINE 0xFF7050
RF_PLL_CTRL2_REG          DEFINE 0xFF7052
RF_PLL_CTRL3_REG          DEFINE 0xFF7054
RF_PLL_CTRL4_REG          DEFINE 0xFF7056
RF_SLICER_REG             DEFINE 0xFF7058
RF_SLICER_RESULT_REG      DEFINE 0xFF705A
RF_GAUSS_GAIN_RESULT_REG  DEFINE 0xFF705C
RF_BURST_MODE_SHADOW1_REG DEFINE 0xFF7070
RF_BURST_MODE_SHADOW2_REG DEFINE 0xFF7072
RF_DCF_MONITOR_REG        DEFINE 0xFF7074
RF_SYNTH_CTRL1_REG        DEFINE 0xFF7080
RF_SYNTH_CTRL2_REG        DEFINE 0xFF7082
RF_AGC_REG                DEFINE 0xFF7084
RF_AGC12_TH_REG           DEFINE 0xFF7086
RF_AGC12_ALPHA_REG        DEFINE 0xFF7088
RF_DC_OFFSET_REG          DEFINE 0xFF708C
RF_DC_OFFSET34_REG        DEFINE 0xFF708E
RF_IQ_DC_OFFSET_REG       DEFINE 0xFF7090
RF_IF_CTRL_REG            DEFINE 0xFF7092
RF_REF_OSC_REG            DEFINE 0xFF7094
RF_ADC_CTRL_REG           DEFINE 0xFF7096
RF_RFIO_CTRL_REG          DEFINE 0xFF7098
RF_BIAS_CTRL_REG          DEFINE 0xFF709A
RF_DRIFT_TEST_REG         DEFINE 0xFF709C
RF_TEST_MODE_REG          DEFINE 0xFF709E
RF_LDO_TEST_REG           DEFINE 0xFF70A0
RF_PLL_CTRL5_REG          DEFINE 0xFF70AC
RF_PLL_CTRL6_REG          DEFINE 0xFF70AE
RF_INTERNALPA_REG         DEFINE 0xFF70B0
RF_PA_RESERVED1_REG       DEFINE 0xFF70B2
RF_PA_RESERVED2_REG       DEFINE 0xFF70B4
RF_IFCAL_RESULT_REG       DEFINE 0xFF70B6
RF_DC_OFFSET12_REG        DEFINE 0xFF70B8
RF_AGC_RESULT_REG         DEFINE 0xFF70BA
RF_GAUSS_GAIN_MSB_REG     DEFINE 0xFF70BC

/*-------------------------------------------------------------------------
 *   Flash registers
 *-------------------------------------------------------------------------*/
FLASH_CTRL_REG            DEFINE 0xFF7400
FLASH_PTNVH1_REG          DEFINE 0xFF7402
FLASH_PTPROG_REG          DEFINE 0xFF7404
FLASH_PTERASE_REG         DEFINE 0xFF7406
FLASH_PTME_REG            DEFINE 0xFF7408

/*-------------------------------------------------------------------------
 *   Id registers
 *-------------------------------------------------------------------------*/
CHIP_ID_REG               DEFINE 0xFFFBF8
CHIP_ID2_REG              DEFINE 0xFFFBF9
CHIP_ID3_REG              DEFINE 0xFFFBFA
CHIP_MEM_SIZE_REG         DEFINE 0xFFFBFB
CHIP_REVISION_REG         DEFINE 0xFFFBFC
CHIP_TEST1_REG            DEFINE 0xFFFBFD
CHIP_TEST2_REG            DEFINE 0xFFFBFE

/*-------------------------------------------------------------------------
 *   GenDSP registers
 *-------------------------------------------------------------------------*/
DSP_MAIN_SYNC0_REG        DEFINE 0x1027F80
DSP_MAIN_SYNC1_REG        DEFINE 0x1027F82
DSP_MAIN_CNT_REG          DEFINE 0x1027F84
DSP_ADC0S_REG             DEFINE 0x1027F86
DSP_ADC1S_REG             DEFINE 0x1027F88
DSP_CLASSD_REG            DEFINE 0x1027F8A
DSP_CODEC_MIC_GAIN_REG    DEFINE 0x1027F8C
DSP_CODEC_OUT_REG         DEFINE 0x1027F8E
DSP_CODEC_IN_REG          DEFINE 0x1027F90
DSP_RAM_OUT0_REG          DEFINE 0x1027F92
DSP_RAM_OUT1_REG          DEFINE 0x1027F94
DSP_RAM_OUT2_REG          DEFINE 0x1027F96
DSP_RAM_OUT3_REG          DEFINE 0x1027F98
DSP_RAM_IN0_REG           DEFINE 0x1027F9A
DSP_RAM_IN1_REG           DEFINE 0x1027F9C
DSP_RAM_IN2_REG           DEFINE 0x1027F9E
DSP_RAM_IN3_REG           DEFINE 0x1027FA0
DSP_ZCROSS1_OUT_REG       DEFINE 0x1027FA2
DSP_ZCROSS2_OUT_REG       DEFINE 0x1027FA4
DSP_PCM_OUT0_REG          DEFINE 0x1027FA6
DSP_PCM_OUT1_REG          DEFINE 0x1027FA8
DSP_PCM_OUT2_REG          DEFINE 0x1027FAA
DSP_PCM_OUT3_REG          DEFINE 0x1027FAC
DSP_PCM_IN0_REG           DEFINE 0x1027FAE
DSP_PCM_IN1_REG           DEFINE 0x1027FB0
DSP_PCM_IN2_REG           DEFINE 0x1027FB2
DSP_PCM_IN3_REG           DEFINE 0x1027FB4
DSP_PCM_CTRL_REG          DEFINE 0x1027FB6
DSP_PHASE_INFO_REG        DEFINE 0x1027FB8
DSP_VQI_REG               DEFINE 0x1027FBA
DSP_MAIN_CTRL_REG         DEFINE 0x1027FBC
DSP_CLASSD_BUZZOFF_REG    DEFINE 0x1027FBE
DSP_CTRL_REG              DEFINE 0x1027FD0
DSP_PC_REG                DEFINE 0x1027FD2
DSP_PC_START_REG          DEFINE 0x1027FD4
DSP_IRQ_START_REG         DEFINE 0x1027FD6
DSP_INT_REG               DEFINE 0x1027FD8
DSP_INT_MASK_REG          DEFINE 0x1027FDA
DSP_INT_PRIO1_REG         DEFINE 0x1027FDC
DSP_INT_PRIO2_REG         DEFINE 0x1027FDE
DSP_OVERFLOW_REG          DEFINE 0x1027FE0
DBG_IREG                  DEFINE 0x1027FF0
DBG_INOUT_REG_LSW         DEFINE 0x1027FF4
DBG_INOUT_REG_MSW         DEFINE 0x1027FF6


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/
#define NMI_INT      0x01  /* Vector 01                                         */
#define ACCESS12_INT 0x10  /* Vector 16                                         */
#define KEYB_INT     0x11  /* Vector 17                                         */
#define CT_CLASSD_INT 0x13  /* Vector 19                                         */
#define UART_RI_INT  0x14  /* Vector 20                                         */
#define UART_TI_INT  0x15  /* Vector 21                                         */
#define SPI_INT      0x16  /* Vector 22                                         */
#define TIM0_INT     0x17  /* Vector 23                                         */
#define TIM1_INT     0x18  /* Vector 24                                         */
#define CLK100_INT   0x19  /* Vector 25                                         */
#define DIP_INT      0x1A  /* Vector 26                                         */
#define AD_INT       0x1B  /* Vector 27                                         */
#define DSP_INT      0x1D  /* Vector 29                                         */



#endif


