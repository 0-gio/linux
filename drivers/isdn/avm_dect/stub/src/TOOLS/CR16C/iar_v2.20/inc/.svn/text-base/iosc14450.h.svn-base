/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 * derivative SC14450. Information is based on the SC14450 Architecture
 * Specification V0.46.
 *
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright © 2001-2008 IAR Systems AB.
 *
 * $Revision: 2485 $
 *
 **************************************************/

#ifndef __IOSC14450_H
#define __IOSC14450_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOSC14450.H file for use with ICCCR16C/ACR16C only
#endif


#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   EBI Registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short EBI_SDCONR_REG;
  struct
  {
    unsigned short               : 3;
    unsigned short S_BANK_ADDR_WIDTH : 2;
    unsigned short S_ROW_ADDR_WIDTH : 4;
    unsigned short S_COL_ADDR_WIDTH : 4;
    unsigned short S_DATA_WIDTH  : 2;
  } EBI_SDCONR_REG_bit;
} @ 0xFF0000;



__no_init volatile union
{
  unsigned short EBI_SDTMG0R_REG;
  struct
  {
    unsigned short CAS_LATENCY   : 2;
    unsigned short T_RAS_MIN     : 4;
    unsigned short T_RCD         : 3;
    unsigned short T_RP          : 3;
    unsigned short T_WRSD        : 2;
    unsigned short T_RCAR        : 4;
    unsigned short T_XSR         : 4;
    unsigned short T_RCSD        : 4;
    unsigned short CAS_LATENCY_H : 1;
    unsigned short T_XSR_H       : 5;
  } EBI_SDTMG0R_REG_bit;
} @ 0xFF0004;



__no_init volatile union
{
  unsigned short EBI_SDTMG1R_REG;
  struct
  {
    unsigned short T_INIT        : 16;
    unsigned short NUM_INIT_REF  : 4;
  } EBI_SDTMG1R_REG_bit;
} @ 0xFF0008;



__no_init volatile union
{
  unsigned short EBI_SDCTLR_REG;
  struct
  {
    unsigned short INITIALIZE    : 1;
    unsigned short SR_OR_DP_MODE : 1;
    unsigned short POWER_DOWN_MODE : 1;
    unsigned short PRECHARGE_ALGO : 1;
    unsigned short FULL_REFRESH_BEFORE_SR : 1;
    unsigned short FULL_REFRESH_AFTER_SR : 1;
    unsigned short READ_PIPE     : 3;
    unsigned short SET_MODE_REG  : 1;
    unsigned short               : 1;
    unsigned short SELF_REFRESH_STATUS : 1;
    unsigned short NUM_OPEN_BANKS : 5;
    unsigned short S_RD_READY_MODE : 1;
  } EBI_SDCTLR_REG_bit;
} @ 0xFF000C;

__no_init volatile unsigned short EBI_SDREFR_REG @ 0xFF0010;



__no_init volatile union
{
  unsigned short EBI_ACS0_LOW_REG;
  struct
  {
    unsigned short               : 11;
    unsigned short EBI_RES       : 5;
    unsigned short CS_BASE       : 16;
  } EBI_ACS0_LOW_REG_bit;
} @ 0xFF0014;



__no_init volatile union
{
  unsigned short EBI_ACS1_LOW_REG;
  struct
  {
    unsigned short               : 11;
    unsigned short EBI_RES       : 5;
    unsigned short CS_BASE       : 16;
  } EBI_ACS1_LOW_REG_bit;
} @ 0xFF0018;



__no_init volatile union
{
  unsigned short EBI_ACS2_LOW_REG;
  struct
  {
    unsigned short               : 11;
    unsigned short EBI_RES       : 5;
    unsigned short CS_BASE       : 16;
  } EBI_ACS2_LOW_REG_bit;
} @ 0xFF001C;



__no_init volatile union
{
  unsigned short EBI_ACS3_LOW_REG;
  struct
  {
    unsigned short               : 11;
    unsigned short EBI_RES       : 5;
    unsigned short CS_BASE       : 16;
  } EBI_ACS3_LOW_REG_bit;
} @ 0xFF0020;



__no_init volatile union
{
  unsigned short EBI_ACS4_LOW_REG;
  struct
  {
    unsigned short               : 11;
    unsigned short EBI_RES       : 5;
    unsigned short CS_BASE       : 16;
  } EBI_ACS4_LOW_REG_bit;
} @ 0xFF0024;



__no_init volatile union
{
  unsigned short EBI_ACS0_CTRL_REG;
  struct
  {
    unsigned short MEM_SIZE      : 5;
    unsigned short MEM_TYPE      : 3;
    unsigned short REG_SELECT    : 3;
  } EBI_ACS0_CTRL_REG_bit;
} @ 0xFF0054;



__no_init volatile union
{
  unsigned short EBI_ACS1_CTRL_REG;
  struct
  {
    unsigned short MEM_SIZE      : 5;
    unsigned short MEM_TYPE      : 3;
    unsigned short REG_SELECT    : 3;
  } EBI_ACS1_CTRL_REG_bit;
} @ 0xFF0058;



__no_init volatile union
{
  unsigned short EBI_ACS2_CTRL_REG;
  struct
  {
    unsigned short MEM_SIZE      : 5;
    unsigned short MEM_TYPE      : 3;
    unsigned short REG_SELECT    : 3;
  } EBI_ACS2_CTRL_REG_bit;
} @ 0xFF005C;



__no_init volatile union
{
  unsigned short EBI_ACS3_CTRL_REG;
  struct
  {
    unsigned short MEM_SIZE      : 5;
    unsigned short MEM_TYPE      : 3;
    unsigned short REG_SELECT    : 3;
  } EBI_ACS3_CTRL_REG_bit;
} @ 0xFF0060;



__no_init volatile union
{
  unsigned short EBI_ACS4_CTRL_REG;
  struct
  {
    unsigned short MEM_SIZE      : 5;
    unsigned short MEM_TYPE      : 3;
    unsigned short REG_SELECT    : 3;
  } EBI_ACS4_CTRL_REG_bit;
} @ 0xFF0064;



__no_init volatile union
{
  unsigned short EBI_SMTMGR_SET0_REG;
  struct
  {
    unsigned short T_RC          : 6;
    unsigned short T_AS          : 2;
    unsigned short T_WR          : 2;
    unsigned short T_WP          : 6;
    unsigned short T_BTA         : 3;
    unsigned short T_PRC         : 4;
    unsigned short PAGE_MODE     : 1;
    unsigned short PAGE_SIZE     : 2;
    unsigned short READY_MODE    : 1;
    unsigned short LOW_FREQ_SYNC : 1;
    unsigned short SM_READ_PIPE  : 2;
  } EBI_SMTMGR_SET0_REG_bit;
} @ 0xFF0094;



__no_init volatile union
{
  unsigned short EBI_SMTMGR_SET1_REG;
  struct
  {
    unsigned short T_RC          : 6;
    unsigned short T_AS          : 2;
    unsigned short T_WR          : 2;
    unsigned short T_WP          : 6;
    unsigned short T_BTA         : 3;
    unsigned short T_PRC         : 4;
    unsigned short PAGE_MODE     : 1;
    unsigned short PAGE_SIZE     : 2;
    unsigned short READY_MODE    : 1;
    unsigned short LOW_FREQ_SYNC : 1;
    unsigned short SM_READ_PIPE  : 2;
  } EBI_SMTMGR_SET1_REG_bit;
} @ 0xFF0098;



__no_init volatile union
{
  unsigned short EBI_SMTMGR_SET2_REG;
  struct
  {
    unsigned short T_RC          : 6;
    unsigned short T_AS          : 2;
    unsigned short T_WR          : 2;
    unsigned short T_WP          : 6;
    unsigned short T_BTA         : 3;
    unsigned short T_PRC         : 4;
    unsigned short PAGE_MODE     : 1;
    unsigned short PAGE_SIZE     : 2;
    unsigned short READY_MODE    : 1;
    unsigned short LOW_FREQ_SYNC : 1;
    unsigned short SM_READ_PIPE  : 2;
  } EBI_SMTMGR_SET2_REG_bit;
} @ 0xFF009C;



__no_init volatile union
{
  unsigned short EBI_FLASH_TRPDR_REG;
  struct
  {
    unsigned short T_RPD         : 12;
  } EBI_FLASH_TRPDR_REG_bit;
} @ 0xFF00A0;



__no_init volatile union
{
  unsigned short EBI_SMCTLR_REG;
  struct
  {
    unsigned short sSM_RP_N      : 1;
    unsigned short WP_N          : 3;
    unsigned short               : 3;
    unsigned short SM_DATA_WIDTH_SET0 : 3;
    unsigned short SM_DATA_WIDTH_SET1 : 3;
    unsigned short SM_DATA_WIDTH_SET2 : 3;
  } EBI_SMCTLR_REG_bit;
} @ 0xFF00A4;

__no_init volatile unsigned short EBI_SDEXN_MODE_REG @ 0xFF00AC;



/*-------------------------------------------------------------------------
 *   Clock divider Registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short CLK_AMBA_REG;
  struct
  {
    unsigned short HCLK_DIV      : 3;
    unsigned short PCLK_DIV      : 2;
    unsigned short SRAM1_EN      : 1;
    unsigned short SRAM2_EN      : 1;
    unsigned short MCRAM1_EN     : 1;
    unsigned short MCRAM2_EN     : 1;
    unsigned short HCLK_PRE      : 1;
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
  } CLK_CODEC_REG_bit;
} @ 0xFF4004;



__no_init volatile union
{
  unsigned short CLK_DSP_REG;
  struct
  {
    unsigned short CLK_DSP1_DIV  : 3;
    unsigned short CLK_DSP1_EN   : 1;
    unsigned short CLK_DSP2_DIV  : 3;
    unsigned short CLK_DSP2_EN   : 1;
  } CLK_DSP_REG_bit;
} @ 0xFF4006;



__no_init volatile union
{
  unsigned short CLK_FREQ_TRIM_REG;
  struct
  {
    unsigned short FINE_ADJ      : 5;
    unsigned short COARSE_ADJ    : 3;
    unsigned short CL_SEL        : 1;
    unsigned short OSC_OK        : 1;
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
  unsigned short CLK_PLL1_CTRL_REG;
  struct
  {
    unsigned short TESTMODE_SEL  : 1;
    unsigned short CP_ON         : 1;
    unsigned short PLL1_OUT_DIV  : 1;
    unsigned short PLL_CLK_SEL   : 1;
    unsigned short VCO_ON        : 1;
    unsigned short               : 1;
    unsigned short HF_SEL        : 1;
    unsigned short PLL_DIP_DIV   : 4;
    unsigned short DYN_SW        : 1;
  } CLK_PLL1_CTRL_REG_bit;
} @ 0xFF4010;



__no_init volatile union
{
  unsigned short CLK_PLL1_DIV_REG;
  struct
  {
    unsigned short XD1           : 2;
    unsigned short VD1           : 3;
  } CLK_PLL1_DIV_REG_bit;
} @ 0xFF4012;

__no_init volatile unsigned short CLK_PLL2_CTRL_REG @ 0xFF4014;



__no_init volatile union
{
  unsigned short CLK_PLL2_DIV_REG;
  struct
  {
    unsigned short XD            : 7;
    unsigned short DIV2          : 1;
    unsigned short DIV1          : 1;
    unsigned short VD            : 4;
    unsigned short DIV4          : 1;
    unsigned short DIV3          : 1;
    unsigned short DIV5          : 1;
  } CLK_PLL2_DIV_REG_bit;
} @ 0xFF4016;



__no_init volatile union
{
  unsigned short CLK_XTAL_CTRL_REG;
  struct
  {
    unsigned short LDO_XTAL_ON   : 1;
    unsigned short XTAL_SUPPLY   : 1;
    unsigned short AVD_XTAL_OK   : 1;
    unsigned short LDO_RFCLK_ON  : 2;
    unsigned short RFCLK_SUPPLY  : 1;
    unsigned short LDO_RFCLK_OK  : 1;
    unsigned short XTAL_EXTRA_CV : 1;
  } CLK_XTAL_CTRL_REG_bit;
} @ 0xFF4018;



__no_init volatile union
{
  unsigned short CLK_AUX_REG;
  struct
  {
    unsigned short BXTAL_DIV     : 3;
    unsigned short BXTAL_EN      : 2;
    unsigned short OWI_DIV       : 2;
    unsigned short OWI_SEL       : 1;
    unsigned short XDIV          : 1;
    unsigned short USB_TST_CLK   : 1;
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
    unsigned short AD3_1         : 3;
    unsigned short ENV_SDI       : 1;
    unsigned short ENV_REG_7_5   : 3;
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
    unsigned short LDO1_ON       : 1;
    unsigned short DC_ON         : 1;
    unsigned short LDO1_LEVEL    : 3;
    unsigned short DC_MODE       : 2;
    unsigned short DC_VOUT       : 3;
    unsigned short DC_HYST       : 1;
    unsigned short DC_IMAX       : 1;
    unsigned short DC_FREQ       : 2;
    unsigned short DC_CLK_SEL    : 1;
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
    unsigned short               : 3;
    unsigned short CHARGE_CUR    : 3;
    unsigned short SOC_ON        : 1;
    unsigned short SOC_CAL       : 1;
    unsigned short SOC_TEST      : 1;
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
    unsigned short TWO_CELL_STS  : 1;
    unsigned short VBUS_OK       : 1;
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
    unsigned short CP_PWM        : 1;
    unsigned short CP_FREQ       : 1;
    unsigned short CP_PARALLEL   : 1;
    unsigned short CP_EXTRA      : 1;
    unsigned short CP_MODE       : 1;
    unsigned short               : 3;
    unsigned short CP_TEST_ADC1  : 1;
    unsigned short CP_TEST_ADC2  : 1;
  } CP_CTRL_REG_bit;
} @ 0xFF481C;

__no_init volatile unsigned short P0_DATA_REG @ 0xFF4830;

__no_init volatile unsigned short P0_SET_DATA_REG @ 0xFF4832;

__no_init volatile unsigned short P0_RESET_DATA_REG @ 0xFF4834;



__no_init volatile union
{
  unsigned short P0_00_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_00_MODE_REG_bit;
} @ 0xFF4840;



__no_init volatile union
{
  unsigned short P0_01_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_01_MODE_REG_bit;
} @ 0xFF4842;



__no_init volatile union
{
  unsigned short P0_02_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_02_MODE_REG_bit;
} @ 0xFF4844;



__no_init volatile union
{
  unsigned short P0_03_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_03_MODE_REG_bit;
} @ 0xFF4846;



__no_init volatile union
{
  unsigned short P0_04_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_04_MODE_REG_bit;
} @ 0xFF4848;



__no_init volatile union
{
  unsigned short P0_05_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_05_MODE_REG_bit;
} @ 0xFF484A;



__no_init volatile union
{
  unsigned short P0_06_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_06_MODE_REG_bit;
} @ 0xFF484C;



__no_init volatile union
{
  unsigned short P0_07_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_07_MODE_REG_bit;
} @ 0xFF484E;



__no_init volatile union
{
  unsigned short P0_08_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_08_MODE_REG_bit;
} @ 0xFF4850;



__no_init volatile union
{
  unsigned short P0_09_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_09_MODE_REG_bit;
} @ 0xFF4852;



__no_init volatile union
{
  unsigned short P0_10_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_10_MODE_REG_bit;
} @ 0xFF4854;



__no_init volatile union
{
  unsigned short P0_11_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_11_MODE_REG_bit;
} @ 0xFF4856;



__no_init volatile union
{
  unsigned short P0_12_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_12_MODE_REG_bit;
} @ 0xFF4858;



__no_init volatile union
{
  unsigned short P0_13_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_13_MODE_REG_bit;
} @ 0xFF485A;



__no_init volatile union
{
  unsigned short P0_14_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_14_MODE_REG_bit;
} @ 0xFF485C;



__no_init volatile union
{
  unsigned short P0_15_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P0_15_MODE_REG_bit;
} @ 0xFF485E;



__no_init volatile union
{
  unsigned short P1_DATA_REG;
  struct
  {
    unsigned short P1_DATA       : 14;
  } P1_DATA_REG_bit;
} @ 0xFF4860;



__no_init volatile union
{
  unsigned short P1_SET_DATA_REG;
  struct
  {
    unsigned short P1_SET        : 14;
  } P1_SET_DATA_REG_bit;
} @ 0xFF4862;



__no_init volatile union
{
  unsigned short P1_RESET_DATA_REG;
  struct
  {
    unsigned short P1_SET        : 14;
  } P1_RESET_DATA_REG_bit;
} @ 0xFF4864;



__no_init volatile union
{
  unsigned short P1_00_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_00_MODE_REG_bit;
} @ 0xFF4870;



__no_init volatile union
{
  unsigned short P1_01_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_01_MODE_REG_bit;
} @ 0xFF4872;



__no_init volatile union
{
  unsigned short P1_02_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_02_MODE_REG_bit;
} @ 0xFF4874;



__no_init volatile union
{
  unsigned short P1_03_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_03_MODE_REG_bit;
} @ 0xFF4876;



__no_init volatile union
{
  unsigned short P1_04_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_04_MODE_REG_bit;
} @ 0xFF4878;



__no_init volatile union
{
  unsigned short P1_05_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_05_MODE_REG_bit;
} @ 0xFF487A;



__no_init volatile union
{
  unsigned short P1_06_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_06_MODE_REG_bit;
} @ 0xFF487C;



__no_init volatile union
{
  unsigned short P1_07_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_07_MODE_REG_bit;
} @ 0xFF487E;



__no_init volatile union
{
  unsigned short P1_08_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_08_MODE_REG_bit;
} @ 0xFF4880;



__no_init volatile union
{
  unsigned short P1_09_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_09_MODE_REG_bit;
} @ 0xFF4882;



__no_init volatile union
{
  unsigned short P1_10_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_10_MODE_REG_bit;
} @ 0xFF4884;



__no_init volatile union
{
  unsigned short P1_11_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_11_MODE_REG_bit;
} @ 0xFF4886;



__no_init volatile union
{
  unsigned short P1_12_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_12_MODE_REG_bit;
} @ 0xFF4888;



__no_init volatile union
{
  unsigned short P1_13_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_13_MODE_REG_bit;
} @ 0xFF488A;



__no_init volatile union
{
  unsigned short P1_14_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_14_MODE_REG_bit;
} @ 0xFF488C;



__no_init volatile union
{
  unsigned short P1_15_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P1_15_MODE_REG_bit;
} @ 0xFF488E;



__no_init volatile union
{
  unsigned short P2_DATA_REG;
  struct
  {
    unsigned short P2_DATA       : 12;
  } P2_DATA_REG_bit;
} @ 0xFF4890;



__no_init volatile union
{
  unsigned short P2_SET_DATA_REG;
  struct
  {
    unsigned short P2_SET        : 12;
  } P2_SET_DATA_REG_bit;
} @ 0xFF4892;



__no_init volatile union
{
  unsigned short P2_RESET_DATA_REG;
  struct
  {
    unsigned short P2_SET        : 12;
  } P2_RESET_DATA_REG_bit;
} @ 0xFF4894;



__no_init volatile union
{
  unsigned short P2_00_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_00_MODE_REG_bit;
} @ 0xFF48A0;



__no_init volatile union
{
  unsigned short P2_01_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_01_MODE_REG_bit;
} @ 0xFF48A2;



__no_init volatile union
{
  unsigned short P2_04_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_04_MODE_REG_bit;
} @ 0xFF48A8;



__no_init volatile union
{
  unsigned short P2_05_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_05_MODE_REG_bit;
} @ 0xFF48AA;



__no_init volatile union
{
  unsigned short P2_06_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_06_MODE_REG_bit;
} @ 0xFF48AC;



__no_init volatile union
{
  unsigned short P2_07_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_07_MODE_REG_bit;
} @ 0xFF48AE;



__no_init volatile union
{
  unsigned short P2_08_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_08_MODE_REG_bit;
} @ 0xFF48B0;



__no_init volatile union
{
  unsigned short P2_09_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_09_MODE_REG_bit;
} @ 0xFF48B2;



__no_init volatile union
{
  unsigned short P2_10_MODE_REG;
  struct
  {
    unsigned short PID           : 6;
    unsigned short               : 2;
    unsigned short PUPD          : 2;
  } P2_10_MODE_REG_bit;
} @ 0xFF48B4;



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
    unsigned short ACCESS_INT    : 1;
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
    unsigned short ACCESS_INT    : 1;
    unsigned short EN_ACCESS_INT : 1;
    unsigned short SCL_OD        : 1;
    unsigned short SDA_OD        : 1;
    unsigned short SCK_NUM       : 1;
    unsigned short SCK_SEL       : 2;
  } ACCESS2_CTRL_REG_bit;
} @ 0xFF4932;

__no_init volatile unsigned short ACCESS2_CLEAR_INT_REG @ 0xFF4906;



/*-------------------------------------------------------------------------
 *   SPI registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short SPI1_CTRL_REG;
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
  } SPI1_CTRL_REG_bit;
} @ 0xFF4940;

__no_init volatile unsigned short SPI1_RX_TX_REG0 @ 0xFF4942;

__no_init volatile unsigned short SPI1_RX_TX_REG1 @ 0xFF4944;

__no_init volatile unsigned short SPI1_CLEAR_INT_REG @ 0xFF4946;



__no_init volatile union
{
  unsigned short SPI2_CTRL_REG;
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
  } SPI2_CTRL_REG_bit;
} @ 0xFF4950;

__no_init volatile unsigned short SPI2_RX_TX_REG0 @ 0xFF4952;

__no_init volatile unsigned short SPI2_RX_TX_REG1 @ 0xFF4954;

__no_init volatile unsigned short SPI2_CLEAR_INT_REG @ 0xFF4956;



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
    unsigned short               : 1;
    unsigned short ADC0_PR_DIS   : 1;
    unsigned short ADC1_PR_DIS   : 1;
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
 *   Tone registers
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

__no_init volatile unsigned short TIMER2_DUTY_REG @ 0xFF497C;

__no_init volatile unsigned short TIMER2_PRSC_REG @ 0xFF497E;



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
    unsigned short DREQ1_CTRL    : 1;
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
    unsigned short FRZ_USB       : 1;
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
    unsigned short FRZ_USB       : 1;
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
  } DEBUG_REG_bit;
} @ 0xFF5004;



/*-------------------------------------------------------------------------
 *   Cache registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short CACHE_CTRL_REG;
  struct
  {
    unsigned short CACHE_SIZE    : 3;
    unsigned short CACHE_TEST    : 1;
    unsigned short CACHE_MODE    : 2;
    unsigned short CACHE_LOCK    : 1;
    unsigned short CACHE_PAR     : 1;
    unsigned short ICACHE_B_SIZE : 1;
    unsigned short ICACHE_PF_EN  : 1;
    unsigned short DCACHE_B_SIZE : 1;
    unsigned short DCACHE_PF_EN  : 1;
    unsigned short TRACE_SIZE    : 2;
    unsigned short TRACE_CTRL    : 1;
    unsigned short TRACE_MODE    : 1;
  } CACHE_CTRL_REG_bit;
} @ 0xFF5006;



__no_init volatile union
{
  unsigned short CACHE_LEN0_REG;
  struct
  {
    unsigned short CACHE_LEN0    : 9;
  } CACHE_LEN0_REG_bit;
} @ 0xFF5008;



__no_init volatile union
{
  unsigned short CACHE_START0_REG;
  struct
  {
    unsigned short CACHE_START0  : 9;
  } CACHE_START0_REG_bit;
} @ 0xFF500A;



__no_init volatile union
{
  unsigned short CACHE_LEN1_REG;
  struct
  {
    unsigned short CACHE_LEN1    : 9;
  } CACHE_LEN1_REG_bit;
} @ 0xFF500C;



__no_init volatile union
{
  unsigned short CACHE_START1_REG;
  struct
  {
    unsigned short CACHE_START1  : 9;
  } CACHE_START1_REG_bit;
} @ 0xFF500E;



__no_init volatile union
{
  unsigned short CACHE_STATUS_REG;
  struct
  {
    unsigned short TRACE_IDX     : 10;
    unsigned short ICACHE_HIT    : 1;
    unsigned short DCACHE_HIT    : 1;
    unsigned short CACHE_TOUCH   : 1;
    unsigned short TRACE_TOUCH   : 1;
    unsigned short               : 2;
  } CACHE_STATUS_REG_bit;
} @ 0xFF5010;



/*-------------------------------------------------------------------------
 *   Interrupt registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short SET_INT_PENDING_REG;
  struct
  {
    unsigned short ACCESS_INT_PEND : 1;
    unsigned short KEYB_INT_PEND : 1;
    unsigned short RESERVED_INT_PEND : 1;
    unsigned short CT_CLASSD_INT_PEND : 1;
    unsigned short UART_RI_INT_PEND : 1;
    unsigned short UART_TI_INT_PEND : 1;
    unsigned short SPI1_AD_INT_PEND : 1;
    unsigned short TIM0_INT_PEND : 1;
    unsigned short TIM1_INT_PEND : 1;
    unsigned short CLK100_INT_PEND : 1;
    unsigned short DIP_INT_PEND  : 1;
    unsigned short USB_INT_PEND  : 1;
    unsigned short SPI2_INT_PEND : 1;
    unsigned short DSP1_INT_PEND : 1;
    unsigned short DSP2_INT_PEND : 1;
  } SET_INT_PENDING_REG_bit;
} @ 0xFF5400;



__no_init volatile union
{
  unsigned short RESET_INT_PENDING_REG;
  struct
  {
    unsigned short ACCESS_INT_PEND : 1;
    unsigned short KEYB_INT_PEND : 1;
    unsigned short RESERVED_INT_PEND : 1;
    unsigned short CT_CLASSD_INT_PEND : 1;
    unsigned short UART_RI_INT_PEND : 1;
    unsigned short UART_TI_INT_PEND : 1;
    unsigned short SPI1_AD_INT_PEND : 1;
    unsigned short TIM0_INT_PEND : 1;
    unsigned short TIM1_INT_PEND : 1;
    unsigned short CLK100_INT_PEND : 1;
    unsigned short DIP_INT_PEND  : 1;
    unsigned short USB_INT_PEND  : 1;
    unsigned short SPI2_INT_PEND : 1;
    unsigned short DSP1_INT_PEND : 1;
    unsigned short DSP2_INT_PEND : 1;
  } RESET_INT_PENDING_REG_bit;
} @ 0xFF5402;



__no_init volatile union
{
  unsigned short INT0_PRIORITY_REG;
  struct
  {
    unsigned short SPI2_INT_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP1_INT_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP2_INT_PRIO : 3;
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
    unsigned short USB_INT_PRIO  : 3;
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
    unsigned short SPI1_AD_INT_PRIO : 3;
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
    unsigned short               : 1;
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
 *   DIP/BMC registers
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
    unsigned short               : 1;
    unsigned short EN_8DIV9      : 1;
    unsigned short SLOTCNT_RES   : 1;
  } DIP_CTRL2_REG_bit;
} @ 0xFF600E;



__no_init volatile union
{
  unsigned short DIP_USB_PHASE_REG;
  struct
  {
    unsigned short DIP_USB_PHASE : 13;
  } DIP_USB_PHASE_REG_bit;
} @ 0xFF6010;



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



__no_init volatile union
{
  unsigned short BMC_CTRL_REG;
  struct
  {
    unsigned short               : 4;
    unsigned short GAUSS_REF     : 1;
    unsigned short RSSI_RANGE    : 1;
    unsigned short RSSI_TDO      : 1;
    unsigned short               : 1;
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
    unsigned short DAC_TEST      : 3;
    unsigned short RCV_CTL       : 5;
  } BMC_CTRL2_REG_bit;
} @ 0xFF6402;

__no_init volatile unsigned short BMC_TX_SFIELDL_REG @ 0xFF6404;

__no_init volatile unsigned short BMC_TX_SFIELDH_REG @ 0xFF6406;

__no_init volatile unsigned short BMC_RX_SFIELDL_REG @ 0xFF6408;

__no_init volatile unsigned short BMC_RX_SFIELDH_REG @ 0xFF640A;



/*-------------------------------------------------------------------------
 *   USB registers
 *-------------------------------------------------------------------------*/



__no_init volatile union
{
  unsigned short USB_MCTRL_REG;
  struct
  {
    unsigned short USBEN         : 1;
    unsigned short USB_DBG       : 1;
    unsigned short               : 1;
    unsigned short USB_NAT       : 1;
    unsigned short LSMODE        : 1;
  } USB_MCTRL_REG_bit;
} @ 0xFF6800;



__no_init volatile union
{
  unsigned short USB_XCVDIAG_REG;
  struct
  {
    unsigned short USB_XCV_TEST  : 1;
    unsigned short USB_XCV_TXp   : 1;
    unsigned short USB_XCV_TXn   : 1;
    unsigned short USB_XCV_TXEN  : 1;
    unsigned short               : 1;
    unsigned short USB_RCV       : 1;
    unsigned short USB_VMIN      : 1;
    unsigned short USB_VPIN      : 1;
  } USB_XCVDIAG_REG_bit;
} @ 0xFF6802;



__no_init volatile union
{
  unsigned short USB_TCR_REG;
  struct
  {
    unsigned short USB_CADJ      : 5;
    unsigned short USB_VADJ      : 3;
  } USB_TCR_REG_bit;
} @ 0xFF6804;



__no_init volatile union
{
  unsigned short USB_UTR_REG;
  struct
  {
    unsigned short USB_UTR_RES   : 5;
    unsigned short USB_SF        : 1;
    unsigned short USB_NCRC      : 1;
    unsigned short USB_DIAG      : 1;
  } USB_UTR_REG_bit;
} @ 0xFF6806;



__no_init volatile union
{
  unsigned short USB_FAR_REG;
  struct
  {
    unsigned short USB_AD        : 7;
    unsigned short USB_AD_EN     : 1;
  } USB_FAR_REG_bit;
} @ 0xFF6808;



__no_init volatile union
{
  unsigned short USB_NFSR_REG;
  struct
  {
    unsigned short USB_NFS       : 2;
  } USB_NFSR_REG_bit;
} @ 0xFF680A;



__no_init volatile union
{
  unsigned short USB_MAEV_REG;
  struct
  {
    unsigned short USB_WARN      : 1;
    unsigned short USB_ALT       : 1;
    unsigned short USB_TX_EV     : 1;
    unsigned short USB_FRAME     : 1;
    unsigned short USB_NAK       : 1;
    unsigned short USB_ULD       : 1;
    unsigned short USB_RX_EV     : 1;
    unsigned short USB_INTR      : 1;
    unsigned short USB_EP0_TX    : 1;
    unsigned short USB_EP0_RX    : 1;
    unsigned short USB_EP0_NAK   : 1;
  } USB_MAEV_REG_bit;
} @ 0xFF680C;



__no_init volatile union
{
  unsigned short USB_MAMSK_REG;
  struct
  {
    unsigned short USB_M_WARN    : 1;
    unsigned short USB_M_ALT     : 1;
    unsigned short USB_M_TX_EV   : 1;
    unsigned short USB_M_FRAME   : 1;
    unsigned short USB_M_NAK     : 1;
    unsigned short USB_M_ULD     : 1;
    unsigned short USB_M_RX_EV   : 1;
    unsigned short USB_M_INTR    : 1;
    unsigned short USB_M_EP0_TX  : 1;
    unsigned short USB_M_EP0_RX  : 1;
    unsigned short USB_M_EP0_NAK : 1;
  } USB_MAMSK_REG_bit;
} @ 0xFF680E;



__no_init volatile union
{
  unsigned short USB_ALTEV_REG;
  struct
  {
    unsigned short               : 3;
    unsigned short USB_EOP       : 1;
    unsigned short USB_SD3       : 1;
    unsigned short USB_SD5       : 1;
    unsigned short USB_RESET     : 1;
    unsigned short USB_RESUME    : 1;
  } USB_ALTEV_REG_bit;
} @ 0xFF6810;



__no_init volatile union
{
  unsigned short USB_ALTMSK_REG;
  struct
  {
    unsigned short               : 3;
    unsigned short USB_M_EOP     : 1;
    unsigned short USB_M_SD3     : 1;
    unsigned short USB_M_SD5     : 1;
    unsigned short USB_M_RESET   : 1;
    unsigned short USB_M_RESUME  : 1;
  } USB_ALTMSK_REG_bit;
} @ 0xFF6812;



__no_init volatile union
{
  unsigned short USB_TXEV_REG;
  struct
  {
    unsigned short USB_TXFIFO31  : 3;
    unsigned short               : 1;
    unsigned short USB_TXUDRRN31 : 3;
  } USB_TXEV_REG_bit;
} @ 0xFF6814;



__no_init volatile union
{
  unsigned short USB_TXMSK_REG;
  struct
  {
    unsigned short USB_M_TXFIFO31 : 3;
    unsigned short               : 1;
    unsigned short USB_M_TXUDRRN31 : 3;
  } USB_TXMSK_REG_bit;
} @ 0xFF6816;



__no_init volatile union
{
  unsigned short USB_RXEV_REG;
  struct
  {
    unsigned short USB_RXFIFO31  : 3;
    unsigned short               : 1;
    unsigned short USB_RXOVRRN31 : 3;
  } USB_RXEV_REG_bit;
} @ 0xFF6818;



__no_init volatile union
{
  unsigned short USB_RXMSK_REG;
  struct
  {
    unsigned short USB_M_RXFIFO31 : 3;
    unsigned short               : 1;
    unsigned short USB_M_RXOVRRN31 : 3;
  } USB_RXMSK_REG_bit;
} @ 0xFF681A;



__no_init volatile union
{
  unsigned short USB_NAKEV_REG;
  struct
  {
    unsigned short USB_IN31      : 3;
    unsigned short               : 1;
    unsigned short USB_OUT31     : 3;
  } USB_NAKEV_REG_bit;
} @ 0xFF681C;



__no_init volatile union
{
  unsigned short USB_NAKMSK_REG;
  struct
  {
    unsigned short USB_M_IN31    : 3;
    unsigned short               : 1;
    unsigned short USB_M_OUT31   : 3;
  } USB_NAKMSK_REG_bit;
} @ 0xFF681E;



__no_init volatile union
{
  unsigned short USB_FWEV_REG;
  struct
  {
    unsigned short USB_TXWARN31  : 3;
    unsigned short               : 1;
    unsigned short USB_RXWARN31  : 3;
  } USB_FWEV_REG_bit;
} @ 0xFF6820;



__no_init volatile union
{
  unsigned short USB_FWMSK_REG;
  struct
  {
    unsigned short USB_M_TXWARN31 : 4;
    unsigned short               : 1;
    unsigned short USB_M_RXWARN31 : 3;
  } USB_FWMSK_REG_bit;
} @ 0xFF6822;



__no_init volatile union
{
  unsigned short USB_FNH_REG;
  struct
  {
    unsigned short USB_FN_10_8   : 3;
    unsigned short               : 2;
    unsigned short USB_RFC       : 1;
    unsigned short USB_UL        : 1;
    unsigned short USB_MF        : 1;
  } USB_FNH_REG_bit;
} @ 0xFF6824;

__no_init volatile unsigned short USB_FNL_REG @ 0xFF6826;

__no_init volatile unsigned short USB_RESERVED_28_TO_3C @ 0xFF6828;



__no_init volatile union
{
  unsigned short USB_UX20CDR_REG;
  struct
  {
    unsigned short RPU_SSPROTEN  : 1;
    unsigned short RPU_RCDELAY   : 1;
    unsigned short RPU_TEST_SW1DM : 1;
    unsigned short               : 1;
    unsigned short RPU_TEST_EN   : 1;
    unsigned short RPU_TEST_SW1  : 1;
    unsigned short RPU_TEST_SW2  : 1;
    unsigned short RPU_TEST7     : 1;
  } USB_UX20CDR_REG_bit;
} @ 0xFF683E;



__no_init volatile union
{
  unsigned short USB_EPC0_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short               : 2;
    unsigned short USB_DEF       : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC0_REG_bit;
} @ 0xFF6840;

__no_init volatile unsigned short USB_TXD0_REG @ 0xFF6842;



__no_init volatile union
{
  unsigned short USB_TXS0_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;
    unsigned short USB_TX_DONE   : 1;
    unsigned short USB_ACK_STAT  : 1;
  } USB_TXS0_REG_bit;
} @ 0xFF6844;



__no_init volatile union
{
  unsigned short USB_TXC0_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;
    unsigned short               : 1;
    unsigned short USB_TOGGLE_TX0 : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short USB_IGN_IN    : 1;
  } USB_TXC0_REG_bit;
} @ 0xFF6846;



__no_init volatile union
{
  unsigned short USB_EP0_NAK_REG;
  struct
  {
    unsigned short USB_EP0_INNAK : 1;
    unsigned short USB_EP0_OUTNAK : 1;
  } USB_EP0_NAK_REG_bit;
} @ 0xFF6848;

__no_init volatile unsigned short USB_RXD0_REG @ 0xFF684A;



__no_init volatile union
{
  unsigned short USB_RXS0_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;
    unsigned short USB_RX_LAST   : 1;
    unsigned short USB_TOGGLE_RX0 : 1;
    unsigned short USB_SETUP     : 1;
  } USB_RXS0_REG_bit;
} @ 0xFF684C;



__no_init volatile union
{
  unsigned short USB_RXC0_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;
    unsigned short USB_IGN_OUT   : 1;
    unsigned short USB_IGN_SETUP : 1;
    unsigned short USB_FLUSH     : 1;
  } USB_RXC0_REG_bit;
} @ 0xFF684E;



__no_init volatile union
{
  unsigned short USB_EPC1_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC1_REG_bit;
} @ 0xFF6850;

__no_init volatile unsigned short USB_TXD1_REG @ 0xFF6852;



__no_init volatile union
{
  unsigned short USB_TXS1_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;
    unsigned short USB_TX_DONE   : 1;
    unsigned short USB_ACK_STAT  : 1;
    unsigned short USB_TX_URUN   : 1;
  } USB_TXS1_REG_bit;
} @ 0xFF6854;



__no_init volatile union
{
  unsigned short USB_TXC1_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;
    unsigned short USB_LAST      : 1;
    unsigned short USB_TOGGLE_TX : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short USB_RFF       : 1;
    unsigned short USB_TFWL      : 2;
    unsigned short USB_IGN_ISOMSK : 1;
  } USB_TXC1_REG_bit;
} @ 0xFF6856;



__no_init volatile union
{
  unsigned short USB_EPC2_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC2_REG_bit;
} @ 0xFF6858;

__no_init volatile unsigned short USB_RXD1_REG @ 0xFF685A;



__no_init volatile union
{
  unsigned short USB_RXS1_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;
    unsigned short USB_RX_LAST   : 1;
    unsigned short USB_TOGGLE_RX : 1;
    unsigned short USB_SETUP     : 1;
    unsigned short USB_RX_ERR    : 1;
  } USB_RXS1_REG_bit;
} @ 0xFF685C;



__no_init volatile union
{
  unsigned short USB_RXC1_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;
    unsigned short               : 1;
    unsigned short USB_IGN_SETUP : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short               : 1;
    unsigned short USB_RFWL      : 2;
  } USB_RXC1_REG_bit;
} @ 0xFF685E;



__no_init volatile union
{
  unsigned short USB_EPC3_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC3_REG_bit;
} @ 0xFF6860;

__no_init volatile unsigned short USB_TXD2_REG @ 0xFF6862;



__no_init volatile union
{
  unsigned short USB_TXS2_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;
    unsigned short USB_TX_DONE   : 1;
    unsigned short USB_ACK_STAT  : 1;
    unsigned short USB_TX_URUN   : 1;
  } USB_TXS2_REG_bit;
} @ 0xFF6864;



__no_init volatile union
{
  unsigned short USB_TXC2_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;
    unsigned short USB_LAST      : 1;
    unsigned short USB_TOGGLE_TX : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short USB_RFF       : 1;
    unsigned short USB_TFWL      : 2;
    unsigned short USB_IGN_ISOMSK : 1;
  } USB_TXC2_REG_bit;
} @ 0xFF6866;



__no_init volatile union
{
  unsigned short USB_EPC4_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC4_REG_bit;
} @ 0xFF6868;

__no_init volatile unsigned short USB_RXD2_REG @ 0xFF686A;



__no_init volatile union
{
  unsigned short USB_RXS2_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;
    unsigned short USB_RX_LAST   : 1;
    unsigned short USB_TOGGLE_RX : 1;
    unsigned short USB_SETUP     : 1;
    unsigned short USB_RX_ERR    : 1;
  } USB_RXS2_REG_bit;
} @ 0xFF686C;



__no_init volatile union
{
  unsigned short USB_RXC2_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;
    unsigned short               : 1;
    unsigned short USB_IGN_SETUP : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short               : 1;
    unsigned short USB_RFWL      : 2;
  } USB_RXC2_REG_bit;
} @ 0xFF686E;



__no_init volatile union
{
  unsigned short USB_EPC5_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC5_REG_bit;
} @ 0xFF6870;

__no_init volatile unsigned short USB_TXD3_REG @ 0xFF6872;



__no_init volatile union
{
  unsigned short USB_TXS3_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;
    unsigned short USB_TX_DONE   : 1;
    unsigned short USB_ACK_STAT  : 1;
    unsigned short USB_TX_URUN   : 1;
  } USB_TXS3_REG_bit;
} @ 0xFF6874;



__no_init volatile union
{
  unsigned short USB_TXC3_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;
    unsigned short USB_LAST      : 1;
    unsigned short USB_TOGGLE_TX : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short USB_RFF       : 1;
    unsigned short USB_TFWL      : 2;
    unsigned short USB_IGN_ISOMSK : 1;
  } USB_TXC3_REG_bit;
} @ 0xFF6876;



__no_init volatile union
{
  unsigned short USB_EPC6_REG;
  struct
  {
    unsigned short USB_EP        : 4;
    unsigned short USB_EP_EN     : 1;
    unsigned short USB_ISO       : 1;
    unsigned short               : 1;
    unsigned short USB_STALL     : 1;
  } USB_EPC6_REG_bit;
} @ 0xFF6878;

__no_init volatile unsigned short USB_RXD3_REG @ 0xFF687A;



__no_init volatile union
{
  unsigned short USB_RXS3_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;
    unsigned short USB_RX_LAST   : 1;
    unsigned short USB_TOGGLE_RX : 1;
    unsigned short USB_SETUP     : 1;
    unsigned short USB_RX_ERR    : 1;
  } USB_RXS3_REG_bit;
} @ 0xFF687C;



__no_init volatile union
{
  unsigned short USB_RXC3_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;
    unsigned short               : 1;
    unsigned short USB_IGN_SETUP : 1;
    unsigned short USB_FLUSH     : 1;
    unsigned short               : 1;
    unsigned short USB_RFWL      : 2;
  } USB_RXC3_REG_bit;
} @ 0xFF687E;



/*-------------------------------------------------------------------------
 *   CCU registers
 *-------------------------------------------------------------------------*/

__no_init volatile unsigned short CCU_CRC_LOW_REG @ 0xFF6C00;

__no_init volatile unsigned short CCU_CRC_HIGH_REG @ 0xFF6C02;

__no_init volatile unsigned short CCU_IN_REG @ 0xFF6C04;



__no_init volatile union
{
  unsigned short CCU_MODE_REG;
  struct
  {
    unsigned short CCU_MODE      : 2;
    unsigned short CCU_BIT_SWAP  : 1;
    unsigned short CCU_BYTE_SWAP : 1;
  } CCU_MODE_REG_bit;
} @ 0xFF6C06;



/*-------------------------------------------------------------------------
 *   Id registers
 *-------------------------------------------------------------------------*/

__no_init volatile unsigned char CHIP_ID1_REG @ 0xFFFBF8;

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

__no_init volatile unsigned char CHIP_LAYOUT_REG @ 0xFFFBFD;

__no_init volatile unsigned char CHIP_FOUNDRY_REG @ 0xFFFBFE;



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
  unsigned short DSP1_CTRL_REG;
  struct
  {
    unsigned short               : 2;
    unsigned short DSP_EN        : 1;
    unsigned short DSP_CLK_EN    : 1;
    unsigned short DSP_CR16_INT  : 1;
    unsigned short               : 3;
    unsigned short DBG_EN        : 1;
  } DSP1_CTRL_REG_bit;
} @ 0x1027FD0;

__no_init volatile unsigned short DSP1_PC_REG @ 0x1027FD2;

__no_init volatile unsigned short DSP1_PC_START_REG @ 0x1027FD4;



__no_init volatile union
{
  unsigned short DSP1_IRQ_START_REG;
  struct
  {
    unsigned short               : 4;
    unsigned short DSPx_IRQ_START : 12;
  } DSP1_IRQ_START_REG_bit;
} @ 0x1027FD6;

__no_init volatile unsigned short DSP1_INT_REG @ 0x1027FD8;

__no_init volatile unsigned short DSP1_INT_MASK_REG @ 0x1027FDA;



__no_init volatile union
{
  unsigned short DSP1_INT_PRIO1_REG;
  struct
  {
    unsigned short DSP_INT2_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT1_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT0_PRIO : 3;
  } DSP1_INT_PRIO1_REG_bit;
} @ 0x1027FDC;



__no_init volatile union
{
  unsigned short DSP1_INT_PRIO2_REG;
  struct
  {
    unsigned short DSP_INT5_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT4_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT3_PRIO : 3;
  } DSP1_INT_PRIO2_REG_bit;
} @ 0x1027FDE;



__no_init volatile union
{
  unsigned short DSP1_OVERFLOW_REG;
  struct
  {
    unsigned short INT_OVERFLOW  : 6;
    unsigned short WTF_OVERFLOW  : 1;
    unsigned short IRQ_OVERFLOW  : 1;
    unsigned short M_INT_OVERFLOW : 6;
    unsigned short M_WTF_OVERFLOW : 1;
    unsigned short M_IRQ_OVERFLOW : 1;
  } DSP1_OVERFLOW_REG_bit;
} @ 0x1027FE0;

__no_init volatile unsigned short DBG1_IREG @ 0x1027FF0;

__no_init volatile unsigned short DBG1_INOUT_REG_LSW @ 0x1027FF4;

__no_init volatile unsigned short DBG1_INOUT_REG_MSW @ 0x1027FF6;



__no_init volatile union
{
  unsigned short DSP2_CTRL_REG;
  struct
  {
    unsigned short               : 2;
    unsigned short DSP_EN        : 1;
    unsigned short DSP_CLK_EN    : 1;
    unsigned short DSP_CR16_INT  : 1;
    unsigned short               : 3;
    unsigned short DBG_EN        : 1;
  } DSP2_CTRL_REG_bit;
} @ 0x102FFD0;

__no_init volatile unsigned short DSP2_PC_REG @ 0x102FFD2;

__no_init volatile unsigned short DSP2_PC_START_REG @ 0x102FFD4;



__no_init volatile union
{
  unsigned short DSP2_IRQ_START_REG;
  struct
  {
    unsigned short               : 4;
    unsigned short DSPx_IRQ_START : 12;
  } DSP2_IRQ_START_REG_bit;
} @ 0x102FFD6;

__no_init volatile unsigned short DSP2_INT_REG @ 0x102FFD8;

__no_init volatile unsigned short DSP2_INT_MASK_REG @ 0x102FFDA;



__no_init volatile union
{
  unsigned short DSP2_INT_PRIO1_REG;
  struct
  {
    unsigned short DSP_INT2_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT1_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT0_PRIO : 3;
  } DSP2_INT_PRIO1_REG_bit;
} @ 0x102FFDC;



__no_init volatile union
{
  unsigned short DSP2_INT_PRIO2_REG;
  struct
  {
    unsigned short DSP_INT5_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT4_PRIO : 3;
    unsigned short               : 1;
    unsigned short DSP_INT3_PRIO : 3;
  } DSP2_INT_PRIO2_REG_bit;
} @ 0x102FFDE;



__no_init volatile union
{
  unsigned short DSP2_OVERFLOW_REG;
  struct
  {
    unsigned short INT_OVERFLOW  : 6;
    unsigned short WTF_OVERFLOW  : 1;
    unsigned short IRQ_OVERFLOW  : 1;
    unsigned short M_INT_OVERFLOW : 6;
    unsigned short M_WTF_OVERFLOW : 1;
    unsigned short M_IRQ_OVERFLOW : 1;
  } DSP2_OVERFLOW_REG_bit;
} @ 0x102FFE0;

__no_init volatile unsigned short DBG2_IREG @ 0x102FFF0;

__no_init volatile unsigned short DBG2_INOUT_REG_LSW @ 0x102FFF4;

__no_init volatile unsigned short DBG2_INOUT_REG_MSW @ 0x102FFF6;




#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   EBI Registers
 *-------------------------------------------------------------------------*/
EBI_SDCONR_REG            DEFINE 0xFF0000
EBI_SDTMG0R_REG           DEFINE 0xFF0004
EBI_SDTMG1R_REG           DEFINE 0xFF0008
EBI_SDCTLR_REG            DEFINE 0xFF000C
EBI_SDREFR_REG            DEFINE 0xFF0010
EBI_ACS0_LOW_REG          DEFINE 0xFF0014
EBI_ACS1_LOW_REG          DEFINE 0xFF0018
EBI_ACS2_LOW_REG          DEFINE 0xFF001C
EBI_ACS3_LOW_REG          DEFINE 0xFF0020
EBI_ACS4_LOW_REG          DEFINE 0xFF0024
EBI_ACS0_CTRL_REG         DEFINE 0xFF0054
EBI_ACS1_CTRL_REG         DEFINE 0xFF0058
EBI_ACS2_CTRL_REG         DEFINE 0xFF005C
EBI_ACS3_CTRL_REG         DEFINE 0xFF0060
EBI_ACS4_CTRL_REG         DEFINE 0xFF0064
EBI_SMTMGR_SET0_REG       DEFINE 0xFF0094
EBI_SMTMGR_SET1_REG       DEFINE 0xFF0098
EBI_SMTMGR_SET2_REG       DEFINE 0xFF009C
EBI_FLASH_TRPDR_REG       DEFINE 0xFF00A0
EBI_SMCTLR_REG            DEFINE 0xFF00A4
EBI_SDEXN_MODE_REG        DEFINE 0xFF00AC

/*-------------------------------------------------------------------------
 *   Clock divider Registers
 *-------------------------------------------------------------------------*/
CLK_AMBA_REG              DEFINE 0xFF4000
CLK_CODEC_DIV_REG         DEFINE 0xFF4002
CLK_CODEC_REG             DEFINE 0xFF4004
CLK_DSP_REG               DEFINE 0xFF4006
CLK_FREQ_TRIM_REG         DEFINE 0xFF400A
CLK_PER_DIV_REG           DEFINE 0xFF400C
CLK_PER10_DIV_REG         DEFINE 0xFF400E
CLK_PLL1_CTRL_REG         DEFINE 0xFF4010
CLK_PLL1_DIV_REG          DEFINE 0xFF4012
CLK_PLL2_CTRL_REG         DEFINE 0xFF4014
CLK_PLL2_DIV_REG          DEFINE 0xFF4016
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
P0_DATA_REG               DEFINE 0xFF4830
P0_SET_DATA_REG           DEFINE 0xFF4832
P0_RESET_DATA_REG         DEFINE 0xFF4834
P0_00_MODE_REG            DEFINE 0xFF4840
P0_01_MODE_REG            DEFINE 0xFF4842
P0_02_MODE_REG            DEFINE 0xFF4844
P0_03_MODE_REG            DEFINE 0xFF4846
P0_04_MODE_REG            DEFINE 0xFF4848
P0_05_MODE_REG            DEFINE 0xFF484A
P0_06_MODE_REG            DEFINE 0xFF484C
P0_07_MODE_REG            DEFINE 0xFF484E
P0_08_MODE_REG            DEFINE 0xFF4850
P0_09_MODE_REG            DEFINE 0xFF4852
P0_10_MODE_REG            DEFINE 0xFF4854
P0_11_MODE_REG            DEFINE 0xFF4856
P0_12_MODE_REG            DEFINE 0xFF4858
P0_13_MODE_REG            DEFINE 0xFF485A
P0_14_MODE_REG            DEFINE 0xFF485C
P0_15_MODE_REG            DEFINE 0xFF485E
P1_DATA_REG               DEFINE 0xFF4860
P1_SET_DATA_REG           DEFINE 0xFF4862
P1_RESET_DATA_REG         DEFINE 0xFF4864
P1_00_MODE_REG            DEFINE 0xFF4870
P1_01_MODE_REG            DEFINE 0xFF4872
P1_02_MODE_REG            DEFINE 0xFF4874
P1_03_MODE_REG            DEFINE 0xFF4876
P1_04_MODE_REG            DEFINE 0xFF4878
P1_05_MODE_REG            DEFINE 0xFF487A
P1_06_MODE_REG            DEFINE 0xFF487C
P1_07_MODE_REG            DEFINE 0xFF487E
P1_08_MODE_REG            DEFINE 0xFF4880
P1_09_MODE_REG            DEFINE 0xFF4882
P1_10_MODE_REG            DEFINE 0xFF4884
P1_11_MODE_REG            DEFINE 0xFF4886
P1_12_MODE_REG            DEFINE 0xFF4888
P1_13_MODE_REG            DEFINE 0xFF488A
P1_14_MODE_REG            DEFINE 0xFF488C
P1_15_MODE_REG            DEFINE 0xFF488E
P2_DATA_REG               DEFINE 0xFF4890
P2_SET_DATA_REG           DEFINE 0xFF4892
P2_RESET_DATA_REG         DEFINE 0xFF4894
P2_00_MODE_REG            DEFINE 0xFF48A0
P2_01_MODE_REG            DEFINE 0xFF48A2
P2_04_MODE_REG            DEFINE 0xFF48A8
P2_05_MODE_REG            DEFINE 0xFF48AA
P2_06_MODE_REG            DEFINE 0xFF48AC
P2_07_MODE_REG            DEFINE 0xFF48AE
P2_08_MODE_REG            DEFINE 0xFF48B0
P2_09_MODE_REG            DEFINE 0xFF48B2
P2_10_MODE_REG            DEFINE 0xFF48B4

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
ACCESS2_CLEAR_INT_REG     DEFINE 0xFF4906

/*-------------------------------------------------------------------------
 *   SPI registers
 *-------------------------------------------------------------------------*/
SPI1_CTRL_REG             DEFINE 0xFF4940
SPI1_RX_TX_REG0           DEFINE 0xFF4942
SPI1_RX_TX_REG1           DEFINE 0xFF4944
SPI1_CLEAR_INT_REG        DEFINE 0xFF4946
SPI2_CTRL_REG             DEFINE 0xFF4950
SPI2_RX_TX_REG0           DEFINE 0xFF4952
SPI2_RX_TX_REG1           DEFINE 0xFF4954
SPI2_CLEAR_INT_REG        DEFINE 0xFF4956

/*-------------------------------------------------------------------------
 *   ADC registers
 *-------------------------------------------------------------------------*/
AD_CTRL_REG               DEFINE 0xFF4960
AD_CTRL1_REG              DEFINE 0xFF4962
AD_CLEAR_INT_REG          DEFINE 0xFF4964
ADC0_REG                  DEFINE 0xFF4966
ADC1_REG                  DEFINE 0xFF4968

/*-------------------------------------------------------------------------
 *   Tone registers
 *-------------------------------------------------------------------------*/
TIMER_CTRL_REG            DEFINE 0xFF4970
TIMER0_ON_REG             DEFINE 0xFF4972
TIMER0_RELOAD_M_REG       DEFINE 0xFF4974
TIMER0_RELOAD_N_REG       DEFINE 0xFF4976
TIMER1_RELOAD_M_REG       DEFINE 0xFF4978
TIMER1_RELOAD_N_REG       DEFINE 0xFF497A
TIMER2_DUTY_REG           DEFINE 0xFF497C
TIMER2_PRSC_REG           DEFINE 0xFF497E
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

/*-------------------------------------------------------------------------
 *   Cache registers
 *-------------------------------------------------------------------------*/
CACHE_CTRL_REG            DEFINE 0xFF5006
CACHE_LEN0_REG            DEFINE 0xFF5008
CACHE_START0_REG          DEFINE 0xFF500A
CACHE_LEN1_REG            DEFINE 0xFF500C
CACHE_START1_REG          DEFINE 0xFF500E
CACHE_STATUS_REG          DEFINE 0xFF5010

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
 *   DIP/BMC registers
 *-------------------------------------------------------------------------*/
DIP_STACK_REG             DEFINE 0xFF6000
DIP_PC_REG                DEFINE 0xFF6002
DIP_STATUS_REG            DEFINE 0xFF6004
DIP_CTRL_REG              DEFINE 0xFF6006
DIP_STATUS1_REG           DEFINE 0xFF6008
DIP_CTRL1_REG             DEFINE 0xFF600A
DIP_SLOT_NUMBER_REG       DEFINE 0xFF600C
DIP_CTRL2_REG             DEFINE 0xFF600E
DIP_USB_PHASE_REG         DEFINE 0xFF6010
DIP_MOD_SEL_REG           DEFINE 0xFF6012
DIP_MOD_VAL_REG           DEFINE 0xFF6014
BMC_CTRL_REG              DEFINE 0xFF6400
BMC_CTRL2_REG             DEFINE 0xFF6402
BMC_TX_SFIELDL_REG        DEFINE 0xFF6404
BMC_TX_SFIELDH_REG        DEFINE 0xFF6406
BMC_RX_SFIELDL_REG        DEFINE 0xFF6408
BMC_RX_SFIELDH_REG        DEFINE 0xFF640A

/*-------------------------------------------------------------------------
 *   USB registers
 *-------------------------------------------------------------------------*/
USB_MCTRL_REG             DEFINE 0xFF6800
USB_XCVDIAG_REG           DEFINE 0xFF6802
USB_TCR_REG               DEFINE 0xFF6804
USB_UTR_REG               DEFINE 0xFF6806
USB_FAR_REG               DEFINE 0xFF6808
USB_NFSR_REG              DEFINE 0xFF680A
USB_MAEV_REG              DEFINE 0xFF680C
USB_MAMSK_REG             DEFINE 0xFF680E
USB_ALTEV_REG             DEFINE 0xFF6810
USB_ALTMSK_REG            DEFINE 0xFF6812
USB_TXEV_REG              DEFINE 0xFF6814
USB_TXMSK_REG             DEFINE 0xFF6816
USB_RXEV_REG              DEFINE 0xFF6818
USB_RXMSK_REG             DEFINE 0xFF681A
USB_NAKEV_REG             DEFINE 0xFF681C
USB_NAKMSK_REG            DEFINE 0xFF681E
USB_FWEV_REG              DEFINE 0xFF6820
USB_FWMSK_REG             DEFINE 0xFF6822
USB_FNH_REG               DEFINE 0xFF6824
USB_FNL_REG               DEFINE 0xFF6826
USB_RESERVED_28_TO_3C     DEFINE 0xFF6828
USB_UX20CDR_REG           DEFINE 0xFF683E
USB_EPC0_REG              DEFINE 0xFF6840
USB_TXD0_REG              DEFINE 0xFF6842
USB_TXS0_REG              DEFINE 0xFF6844
USB_TXC0_REG              DEFINE 0xFF6846
USB_EP0_NAK_REG           DEFINE 0xFF6848
USB_RXD0_REG              DEFINE 0xFF684A
USB_RXS0_REG              DEFINE 0xFF684C
USB_RXC0_REG              DEFINE 0xFF684E
USB_EPC1_REG              DEFINE 0xFF6850
USB_TXD1_REG              DEFINE 0xFF6852
USB_TXS1_REG              DEFINE 0xFF6854
USB_TXC1_REG              DEFINE 0xFF6856
USB_EPC2_REG              DEFINE 0xFF6858
USB_RXD1_REG              DEFINE 0xFF685A
USB_RXS1_REG              DEFINE 0xFF685C
USB_RXC1_REG              DEFINE 0xFF685E
USB_EPC3_REG              DEFINE 0xFF6860
USB_TXD2_REG              DEFINE 0xFF6862
USB_TXS2_REG              DEFINE 0xFF6864
USB_TXC2_REG              DEFINE 0xFF6866
USB_EPC4_REG              DEFINE 0xFF6868
USB_RXD2_REG              DEFINE 0xFF686A
USB_RXS2_REG              DEFINE 0xFF686C
USB_RXC2_REG              DEFINE 0xFF686E
USB_EPC5_REG              DEFINE 0xFF6870
USB_TXD3_REG              DEFINE 0xFF6872
USB_TXS3_REG              DEFINE 0xFF6874
USB_TXC3_REG              DEFINE 0xFF6876
USB_EPC6_REG              DEFINE 0xFF6878
USB_RXD3_REG              DEFINE 0xFF687A
USB_RXS3_REG              DEFINE 0xFF687C
USB_RXC3_REG              DEFINE 0xFF687E

/*-------------------------------------------------------------------------
 *   CCU registers
 *-------------------------------------------------------------------------*/
CCU_CRC_LOW_REG           DEFINE 0xFF6C00
CCU_CRC_HIGH_REG          DEFINE 0xFF6C02
CCU_IN_REG                DEFINE 0xFF6C04
CCU_MODE_REG              DEFINE 0xFF6C06

/*-------------------------------------------------------------------------
 *   Id registers
 *-------------------------------------------------------------------------*/
CHIP_ID1_REG              DEFINE 0xFFFBF8
CHIP_ID2_REG              DEFINE 0xFFFBF9
CHIP_ID3_REG              DEFINE 0xFFFBFA
CHIP_MEM_SIZE_REG         DEFINE 0xFFFBFB
CHIP_REVISION_REG         DEFINE 0xFFFBFC
CHIP_LAYOUT_REG           DEFINE 0xFFFBFD
CHIP_FOUNDRY_REG          DEFINE 0xFFFBFE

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
DSP1_CTRL_REG             DEFINE 0x1027FD0
DSP1_PC_REG               DEFINE 0x1027FD2
DSP1_PC_START_REG         DEFINE 0x1027FD4
DSP1_IRQ_START_REG        DEFINE 0x1027FD6
DSP1_INT_REG              DEFINE 0x1027FD8
DSP1_INT_MASK_REG         DEFINE 0x1027FDA
DSP1_INT_PRIO1_REG        DEFINE 0x1027FDC
DSP1_INT_PRIO2_REG        DEFINE 0x1027FDE
DSP1_OVERFLOW_REG         DEFINE 0x1027FE0
DBG1_IREG                 DEFINE 0x1027FF0
DBG1_INOUT_REG_LSW        DEFINE 0x1027FF4
DBG1_INOUT_REG_MSW        DEFINE 0x1027FF6
DSP2_CTRL_REG             DEFINE 0x102FFD0
DSP2_PC_REG               DEFINE 0x102FFD2
DSP2_PC_START_REG         DEFINE 0x102FFD4
DSP2_IRQ_START_REG        DEFINE 0x102FFD6
DSP2_INT_REG              DEFINE 0x102FFD8
DSP2_INT_MASK_REG         DEFINE 0x102FFDA
DSP2_INT_PRIO1_REG        DEFINE 0x102FFDC
DSP2_INT_PRIO2_REG        DEFINE 0x102FFDE
DSP2_OVERFLOW_REG         DEFINE 0x102FFE0
DBG2_IREG                 DEFINE 0x102FFF0
DBG2_INOUT_REG_LSW        DEFINE 0x102FFF4
DBG2_INOUT_REG_MSW        DEFINE 0x102FFF6


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/
#define NMI_INT      0x01  /* Vector 01                                     */
#define ACCESS12_INT 0x10  /* Vector 16                                     */
#define KEYB_INT     0x11  /* Vector 17                                     */
#define CT_CLASSD_INT 0x13  /* Vector 19                                     */
#define UART_RI_INT  0x14  /* Vector 20                                     */
#define UART_TI_INT  0x15  /* Vector 21                                     */
#define SPI1_AD_INT  0x16  /* Vector 22                                     */
#define TIM0_INT     0x17  /* Vector 23                                     */
#define TIM1_INT     0x18  /* Vector 24                                     */
#define CLK100_INT   0x19  /* Vector 25                                     */
#define DIP_INT      0x1A  /* Vector 26                                     */
#define USB_INT      0x1B  /* Vector 27                                     */
#define SPI2_INT     0x1C  /* Vector 25                                     */
#define DSP1_INT     0x1D  /* Vector 26                                     */
#define DSP2_INT     0x1E  /* Vector 27                                     */


#endif
