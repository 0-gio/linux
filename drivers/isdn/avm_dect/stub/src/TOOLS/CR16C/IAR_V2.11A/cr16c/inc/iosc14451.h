
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 * derivative SC14451. 
 *
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001-2005 IAR Systems. All rights reserved.
 *
 * $Revision: 1.2 
 **************************************************/

#ifndef __IOSC14451_H
#define __IOSC14451_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOSC14451.H file for use with ICCCR16C/ACR16C only
#endif
 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short TEST_ENV_REG;
  struct
  {
    unsigned short BOOT          : 1;  
    unsigned short               : 1;  
    unsigned short ENV_JTAG      : 1;  
    unsigned short ENV_REG_7_3   : 5;  
  } TEST_ENV_REG_bit;
} @ 0xFFE000;
  
 __no_init volatile unsigned short TEST_CTRL_REG @ 0xFFE002;  
  
 __no_init volatile unsigned short TEST_CTRL2_REG @ 0xFFE004;  
  
 

__no_init volatile union
{
  unsigned short BANDGAP_REG;
  struct
  {
    unsigned short BANDGAP        : 4;  
  } BANDGAP_REG_bit;
} @ 0xFFE010;
  
 

__no_init volatile union
{
  unsigned short POWER_CTRL_REG;
  struct
  {
    unsigned short REG_ON        : 1;  
    unsigned short LDO_IO_ON     : 1;  
    unsigned short LDO_XTAL_ON   : 1;  
    unsigned short XTAL_SUPPLY   : 1;  
    unsigned short LDO_IO_VOLT   : 2;  
    unsigned short SOC_ON        : 1;  
    unsigned short SOC_CAL       : 1;  
    unsigned short DC_VOUT       : 2;  
    unsigned short DC_CUR        : 2;  
    unsigned short DC_ON         : 1;  
    unsigned short DC_MODE       : 1;  
    unsigned short DC_CLK_SEL    : 2;  
  } POWER_CTRL_REG_bit;
} @ 0xFFE012;
  
 

__no_init volatile union
{
  unsigned short POWER_STATUS_REG;
  struct
  {
    unsigned short NEW_BAT       : 1;  
    unsigned short GPI_WAKEUP    : 1;  
    unsigned short GPIO_WAKEUP   : 1;  
    unsigned short VBUS_OK       : 1;  
    unsigned short AVD2_OK       : 1;  
    unsigned short AVD_XTAL_OK   : 1;  
    unsigned short VDDIO_OK      : 1;  
    unsigned short VDD_USB_OK    : 1;  
    unsigned short I_LIMIT       : 1;  
    unsigned short V_LIMIT       : 1;  
  } POWER_STATUS_REG_bit;
} @ 0xFFE016;
  
 

/*-------------------------------------------------------------------------
 *   GPIO registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short GPIO_DATA_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_DATA_REG_bit;
} @ 0xFFE020;
  
 

__no_init volatile union
{
  unsigned short GPIO_SET_DATA_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_1        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_SET_DATA_REG_bit;
} @ 0xFFE022;
  
 

__no_init volatile union
{
  unsigned short GPIO_RESET_DATA_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_1        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_RESET_DATA_REG_bit;
} @ 0xFFE024;
  
 

__no_init volatile union
{
  unsigned short GPIO_DIR_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_1        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_DIR_REG_bit;
} @ 0xFFE026;
  
 

__no_init volatile union
{
  unsigned short GPIO_MODE_REG;
  struct
  {
    unsigned short GPIO_0_MODE   : 1;  
    unsigned short GPIO_2_MODE   : 1;  
    unsigned short GPIO_15O_MODE : 1;  
    unsigned short GPIO_5_MODE   : 1;  
    unsigned short GPIO_6_MODE   : 2;  
    unsigned short GPIO_7_MODE   : 2;  
    unsigned short GPIO_8_MODE   : 2;  
    unsigned short GPIO_9_MODE   : 2;  
    unsigned short GPIO_1312_MODE : 1;  
    unsigned short GPIO_14_MODE  : 1;  
    unsigned short GPIO_15_MODE  : 1;  
  } GPIO_MODE_REG_bit;
} @ 0xFFE028;
  
 

__no_init volatile union
{
  unsigned short GPIO_PUPD_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_1        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_PUPD_REG_bit;
} @ 0xFFE02A;
  
 

__no_init volatile union
{
  unsigned short GPIO_INT_EN_REG;
  struct
  {
    unsigned short GPIO_0        : 1;  
    unsigned short GPIO_1        : 1;  
    unsigned short GPIO_2        : 1;  
    unsigned short GPIO_3        : 1;  
    unsigned short GPIO_4        : 1;  
    unsigned short GPIO_5        : 1;  
    unsigned short GPIO_6        : 1;  
    unsigned short GPIO_7        : 1;  
    unsigned short GPIO_8        : 1;  
    unsigned short GPIO_9        : 1;  
    unsigned short GPIO_10       : 1;  
    unsigned short GPIO_11       : 1;  
    unsigned short GPIO_12       : 1;  
    unsigned short GPIO_13       : 1;  
    unsigned short GPIO_14       : 1;  
    unsigned short GPIO_15       : 1;  
  } GPIO_INT_EN_REG_bit;
} @ 0xFFE02C;
  
 

__no_init volatile union
{
  unsigned short GPIO_DEBOUNCE_REG;
  struct
  {
    unsigned short BOUNCE_2_0       : 3;  
  } GPIO_DEBOUNCE_REG_bit;
} @ 0xFFE02E;
  
 __no_init volatile unsigned short GPI_DATA_REG @ 0xFFE030;  
  
 __no_init volatile unsigned short GPI_MODE_REG @ 0xFFE032;  
  
 __no_init volatile unsigned short GPI_PUPD_REG @ 0xFFE034;  
  
 __no_init volatile unsigned short GPI_INT_EN_REG @ 0xFFE036;  
  
 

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
    unsigned short               : 2;  
    unsigned short INV_URX       : 1;  
    unsigned short INV_UTX       : 1;  
  } UART_CTRL_REG_bit;
} @ 0xFFE060;
  
 __no_init volatile unsigned short UART_RX_TX_REG @ 0xFFE062;  
  
 __no_init volatile unsigned short UART_CLEAR_TX_INT_REG @ 0xFFE064;  
  
 __no_init volatile unsigned short UART_CLEAR_RX_INT_REG @ 0xFFE066;  
  
 

__no_init volatile union
{
  unsigned short UART_ERROR_REG;
  struct
  {
    unsigned short PAR_STATUS    : 1;  
    unsigned short DMA_PARITY_ERROR : 1;  
  } UART_ERROR_REG_bit;
} @ 0xFFE068;
  
 __no_init volatile unsigned short ACCESS_IN_OUT_REG @ 0xFFE080;  
  
 

__no_init volatile union
{
  unsigned short ACCESS_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS_BUS : 1;  
    unsigned short ACKn          : 1;  
    unsigned short SCL_VAL       : 1;  
    unsigned short SDA_VAL       : 1;  
    unsigned short ACCESS_INT_BIT : 1;  
    unsigned short EN_ACCESS_INT : 1;  
    unsigned short SCL_OD        : 1;  
    unsigned short SDA_OD        : 1;  
    unsigned short SCK_NUM       : 1;  
    unsigned short SCK_SEL       : 2;  
  } ACCESS_CTRL_REG_bit;
} @ 0xFFE082;
  
 __no_init volatile unsigned short ACCESS_CLEAR_INT_REG @ 0xFFE084;  
  
 

/*-------------------------------------------------------------------------
 *   ADC registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short ADC_CTRL_REG;
  struct
  {
    unsigned short ADC_START     : 1;  
    unsigned short ADC_MODE      : 2;  
    unsigned short RF_BG_TRIM_EN : 1;  
    unsigned short ADC_SEL       : 4;  
    unsigned short ADC_TEST      : 4;  
    unsigned short ADC_INT_BIT   : 1;  
    unsigned short ADC_MINT      : 1;  
    unsigned short ADC_AUX_SEL   : 2;  
  } ADC_CTRL_REG_bit;
} @ 0xFFE0B0;
  
 __no_init volatile unsigned short ADC_CTRL1_REG @ 0xFFE0B2;  
  
 __no_init volatile unsigned short ADC_CLEAR_INT_REG @ 0xFFE0B4;  
  
 

__no_init volatile union
{
  unsigned short ADC_REG;
  struct
  {
    unsigned short ADC_DAC       : 10;  
  } ADC_REG_bit;
} @ 0xFFE0B6;
  
 

__no_init volatile union
{
  unsigned short TIMER_CTRL_REG;
  struct
  {
    unsigned short T1_CTRL       : 1;  
    unsigned short T1_CLK_CTRL   : 1;  
    unsigned short T1_MODE       : 1;  
    unsigned short T1_CLK_DIV8   : 1;  
    unsigned short WDOG_CTRL     : 1;  
    unsigned short T2_CTRL       : 1;  
    unsigned short T3_CTRL       : 1;  
    unsigned short T4_CTRL       : 1;  
    unsigned short T2_SIGD_EN    : 1;  
  } TIMER_CTRL_REG_bit;
} @ 0xFFE0C0;
  
 __no_init volatile unsigned short T1_RELOAD_M_REG @ 0xFFE0C2;  
  
 __no_init volatile unsigned short T1_RELOAD_N_REG @ 0xFFE0C4;  
  
 __no_init volatile unsigned short T2_DUTY_REG @ 0xFFE0C6;  
  
 __no_init volatile unsigned short T2_PRSC_REG @ 0xFFE0C8;  
  
 __no_init volatile unsigned short WATCHDOG_REG @ 0xFFE0E0;  
  
 

__no_init volatile union
{
  unsigned short CLK_DIV_REG;
  struct
  {
    unsigned short CLK_DIV       : 3;  
    unsigned short               : 1;  
    unsigned short PTRD          : 1;  
  } CLK_DIV_REG_bit;
} @ 0xFFE102;
  
 

__no_init volatile union
{
  unsigned short SET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP       : 1;  
    unsigned short FRZ_USB       : 1;  
    unsigned short FRZ_TIM1      : 1;  
    unsigned short FRZ_WDOG      : 1;  
    unsigned short FRZ_DMA0      : 1;  
    unsigned short FRZ_DMA1      : 1;  
    unsigned short FRZ_DMA2      : 1;  
    unsigned short FRZ_DMA3      : 1;  
  } SET_FREEZE_REG_bit;
} @ 0xFFE104;
  
 

__no_init volatile union
{
  unsigned short RESET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP       : 1;  
    unsigned short FRZ_USB       : 1;  
    unsigned short FRZ_TIM1      : 1;  
    unsigned short FRZ_WDOG      : 1;  
    unsigned short FRZ_DMA0      : 1;  
    unsigned short FRZ_DMA1      : 1;  
    unsigned short FRZ_DMA2      : 1;  
    unsigned short FRZ_DMA3      : 1;  
  } RESET_FREEZE_REG_bit;
} @ 0xFFE106;
  
 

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
    unsigned short READY_MI      : 2;  
    unsigned short SW_RESET      : 1;  
    unsigned short MODE0_PD      : 1;  
    unsigned short EN_BURST      : 1;  
    unsigned short EN_DMACK      : 1;  
  } DEBUG_REG_bit;
} @ 0xFFE108;
  
 

__no_init volatile union
{
  unsigned short ACS0_CTRL_REG;
  struct
  {
    unsigned short HRD           : 1;  
    unsigned short HWR           : 1;  
    unsigned short SRD           : 1;  
    unsigned short SWR           : 1;  
    unsigned short IPST          : 1;  
    unsigned short LW            : 1;  
    unsigned short W             : 3;  
    unsigned short PRDY          : 1;  
  } ACS0_CTRL_REG_bit;
} @ 0xFFE110;
  
 

__no_init volatile union
{
  unsigned short ACS1_CTRL_REG;
  struct
  {
    unsigned short HRD           : 1;  
    unsigned short HWR           : 1;  
    unsigned short SRD           : 1;  
    unsigned short SWR           : 1;  
    unsigned short IPST          : 1;  
    unsigned short LW            : 1;  
    unsigned short W             : 3;  
    unsigned short PRDY          : 1;  
  } ACS1_CTRL_REG_bit;
} @ 0xFFE112;
  
 

__no_init volatile union
{
  unsigned short ACS2_CTRL_REG;
  struct
  {
    unsigned short HRD           : 1;  
    unsigned short HWR           : 1;  
    unsigned short SRD           : 1;  
    unsigned short SWR           : 1;  
    unsigned short IPST          : 1;  
    unsigned short LW            : 1;  
    unsigned short W             : 3;  
    unsigned short PRDY          : 1;  
  } ACS2_CTRL_REG_bit;
} @ 0xFFE114;
  
 

__no_init volatile union
{
  unsigned short ACS0_LOW_REG;
  struct
  {
    unsigned short ACSx_LOW_REG  : 12;  
  } ACS0_LOW_REG_bit;
} @ 0xFFE116;
  
 

__no_init volatile union
{
  unsigned short ACS0_HIGH_REG;
  struct
  {
    unsigned short ACSx_HIGH_REG : 12;  
  } ACS0_HIGH_REG_bit;
} @ 0xFFE118;
  
 

__no_init volatile union
{
  unsigned short ACS1_LOW_REG;
  struct
  {
    unsigned short ACSx_LOW_REG  : 12;  
  } ACS1_LOW_REG_bit;
} @ 0xFFE11A;
  
 

__no_init volatile union
{
  unsigned short ACS1_HIGH_REG;
  struct
  {
    unsigned short ACSx_HIGH_REG : 12;  
  } ACS1_HIGH_REG_bit;
} @ 0xFFE11C;
  
 

__no_init volatile union
{
  unsigned short ACS2_LOW_REG;
  struct
  {
    unsigned short ACSx_LOW_REG  : 12;  
  } ACS2_LOW_REG_bit;
} @ 0xFFE11E;
  
 

__no_init volatile union
{
  unsigned short ACS2_HIGH_REG;
  struct
  {
    unsigned short ACSx_HIGH_REG : 12;  
  } ACS2_HIGH_REG_bit;
} @ 0xFFE120;
  
 

__no_init volatile union
{
  unsigned short MEM_CONFIG_REG;
  struct
  {
    unsigned short TOTAL_FLASH_SIZE  : 4;  
    unsigned short               : 1;  
    unsigned short EXT_MEMORY    : 1;  
    unsigned short INT_ROM_SIZE  : 4;  
    unsigned short AD0_PD        : 1;  
  } MEM_CONFIG_REG_bit;
} @ 0xFFE124;
  
 

__no_init volatile union
{
  unsigned short PC_START_REG;
  struct
  {
    unsigned short PC_START      : 12;  
  } PC_START_REG_bit;
} @ 0xFFE20A;
  
 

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
} @ 0xFFE130;
  
 __no_init volatile unsigned short FLASH_PTNVH1_REG @ 0xFFE132;  
  
 __no_init volatile unsigned short FLASH_PTPROG_REG @ 0xFFE134;  
  
 __no_init volatile unsigned short FLASH_PTERASE_REG @ 0xFFE136;  
  
 __no_init volatile unsigned short FLASH_PTME_REG @ 0xFFE138;  
  
 

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short DMA0_A_STARTL_REG @ 0xFFE180;  
  
 __no_init volatile unsigned short DMA0_A_STARTH_REG @ 0xFFE182;  
  
 __no_init volatile unsigned short DMA0_A_IDX_REG @ 0xFFE184;  
  
 __no_init volatile unsigned short DMA0_B_STARTL_REG @ 0xFFE186;  
  
 __no_init volatile unsigned short DMA0_B_STARTH_REG @ 0xFFE188;  
  
 __no_init volatile unsigned short DMA0_B_IDX_REG @ 0xFFE18A;  
  
 __no_init volatile unsigned short DMA0_INT_REG @ 0xFFE18C;  
  
 __no_init volatile unsigned short DMA0_LEN_REG @ 0xFFE18E;  
  
 

__no_init volatile union
{
  unsigned short DMA0_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 1;  
    unsigned short DIR           : 1;  
    unsigned short IND           : 1;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 2;  
    unsigned short AINC          : 2;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DREQ_LEVEL    : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA0_CTRL_REG_bit;
} @ 0xFFE190;
  
 __no_init volatile unsigned short DMA1_A_STARTL_REG @ 0xFFE1A0;  
  
 __no_init volatile unsigned short DMA1_A_STARTH_REG @ 0xFFE1A2;  
  
 __no_init volatile unsigned short DMA1_A_IDX_REG @ 0xFFE1A4;  
  
 __no_init volatile unsigned short DMA1_B_STARTL_REG @ 0xFFE1A6;  
  
 __no_init volatile unsigned short DMA1_B_STARTH_REG @ 0xFFE1A8;  
  
 __no_init volatile unsigned short DMA1_B_IDX_REG @ 0xFFE1AA;  
  
 __no_init volatile unsigned short DMA1_INT_REG @ 0xFFE1AC;  
  
 __no_init volatile unsigned short DMA1_LEN_REG @ 0xFFE1AE;  
  
 

__no_init volatile union
{
  unsigned short DMA1_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 1;  
    unsigned short DIR           : 1;  
    unsigned short IND           : 1;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 2;  
    unsigned short AINC          : 2;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DREQ_LEVEL    : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA1_CTRL_REG_bit;
} @ 0xFFE1B0;
  
 __no_init volatile unsigned short DMA2_A_STARTL_REG @ 0xFFE1C0;  
  
 __no_init volatile unsigned short DMA2_A_STARTH_REG @ 0xFFE1C2;  
  
 __no_init volatile unsigned short DMA2_A_IDX_REG @ 0xFFE1C4;  
  
 __no_init volatile unsigned short DMA2_B_STARTL_REG @ 0xFFE1C6;  
  
 __no_init volatile unsigned short DMA2_B_STARTH_REG @ 0xFFE1C8;  
  
 __no_init volatile unsigned short DMA2_B_IDX_REG @ 0xFFE1CA;  
  
 __no_init volatile unsigned short DMA2_INT_REG @ 0xFFE1CC;  
  
 __no_init volatile unsigned short DMA2_LEN_REG @ 0xFFE1CE;  
  
 

__no_init volatile union
{
  unsigned short DMA2_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 1;  
    unsigned short DIR           : 1;  
    unsigned short IND           : 1;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 2;  
    unsigned short AINC          : 2;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DREQ_LEVEL    : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA2_CTRL_REG_bit;
} @ 0xFFE1D0;
  
 __no_init volatile unsigned short DMA3_A_STARTL_REG @ 0xFFE1E0;  
  
 __no_init volatile unsigned short DMA3_A_STARTH_REG @ 0xFFE1E2;  
  
 __no_init volatile unsigned short DMA3_A_IDX_REG @ 0xFFE1E4;  
  
 __no_init volatile unsigned short DMA3_B_STARTL_REG @ 0xFFE1E6;  
  
 __no_init volatile unsigned short DMA3_B_STARTH_REG @ 0xFFE1E8;  
  
 __no_init volatile unsigned short DMA3_B_IDX_REG @ 0xFFE1EA;  
  
 __no_init volatile unsigned short DMA3_INT_REG @ 0xFFE1EC;  
  
 __no_init volatile unsigned short DMA3_LEN_REG @ 0xFFE1EE;  
  
 

__no_init volatile union
{
  unsigned short DMA3_CTRL_REG;
  struct
  {
    unsigned short DMA_ON        : 1;  
    unsigned short BW            : 1;  
    unsigned short DIR           : 1;  
    unsigned short IND           : 1;  
    unsigned short DINT_MODE     : 1;  
    unsigned short DREQ_MODE     : 1;  
    unsigned short BINC          : 2;  
    unsigned short AINC          : 2;  
    unsigned short CIRCULAR      : 1;  
    unsigned short DREQ_LEVEL    : 1;  
    unsigned short DMA_PRIO      : 2;  
  } DMA3_CTRL_REG_bit;
} @ 0xFFE1F0;
  
 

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
    unsigned short DMA1_INT_PEND : 1;  
    unsigned short USB_INT_PEND  : 1;  
    unsigned short UART_RI_INT_PEND : 1;  
    unsigned short UART_TI_INT_PEND : 1;  
    unsigned short ADC_INT_PEND  : 1;  
    unsigned short SW_INT_PEND   : 1;  
    unsigned short TIM1_INT_PEND : 1;  
    unsigned short CLK100_INT_PEND : 1;  
    unsigned short DIP_INT_PEND  : 1;  
    unsigned short DSP_INT_PEND  : 1;  
  } SET_INT_PENDING_REG_bit;
} @ 0xFFE200;
  
 

__no_init volatile union
{
  unsigned short RESET_INT_PENDING_REG;
  struct
  {
    unsigned short ACCESS_INT_PEND : 1;  
    unsigned short KEYB_INT_PEND : 1;  
    unsigned short DMA1_INT_PEND : 1;  
    unsigned short USB_INT_PEND  : 1;  
    unsigned short UART_RI_INT_PEND : 1;  
    unsigned short UART_TI_INT_PEND : 1;  
    unsigned short ADC_INT_PEND  : 1;  
    unsigned short SW_INT_PEND   : 1;  
    unsigned short TIM1_INT_PEND : 1;  
    unsigned short CLK100_INT_PEND : 1;  
    unsigned short DIP_INT_PEND  : 1;  
    unsigned short DSP_INT_PEND  : 1;  
  } RESET_INT_PENDING_REG_bit;
} @ 0xFFE202;
  
 

__no_init volatile union
{
  unsigned short INT0_PRIORITY_REG;
  struct
  {
    unsigned short TIM1_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short CLK100_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DIP_INT_PRIO  : 3;  
    unsigned short               : 1;  
    unsigned short DSP_INT_PRIO  : 3;  
  } INT0_PRIORITY_REG_bit;
} @ 0xFFE204;
  
 

__no_init volatile union
{
  unsigned short INT1_PRIORITY_REG;
  struct
  {
    unsigned short UART_RI_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short UART_TI_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short ADC_INT_PRIO  : 3;  
    unsigned short               : 1;  
    unsigned short SW_INT_PRIO   : 3;  
  } INT1_PRIORITY_REG_bit;
} @ 0xFFE206;
  
 

__no_init volatile union
{
  unsigned short INT2_PRIORITY_REG;
  struct
  {
    unsigned short ACCESS_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short KEYB_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short DMA1_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short USB_INT_PRIO  : 3;  
  } INT2_PRIORITY_REG_bit;
} @ 0xFFE208;
  
 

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
  } CODEC_MIC_REG_bit;
} @ 0xFFE220;
  
 

__no_init volatile union
{
  unsigned short CODEC_LSR_REG;
  struct
  {
    unsigned short LSR_MODE      : 2;  
    unsigned short LSR_PD        : 1;  
    unsigned short LSREN_SE      : 1;  
    unsigned short LSRATT        : 3;  
  } CODEC_LSR_REG_bit;
} @ 0xFFE222;
  
 

__no_init volatile union
{
  unsigned short CODEC_VREF_REG;
  struct
  {
    unsigned short VREF_PD       : 1;  
    unsigned short AGND_INIT     : 1;  
    unsigned short AGND_PD       : 1;  
    unsigned short VBUF_INIT     : 1;  
    unsigned short AMP1V5_PD     : 1;  
    unsigned short VREF_BG_PD    : 1;  
    unsigned short BIAS_PD       : 1;  
  } CODEC_VREF_REG_bit;
} @ 0xFFE224;
  
 

__no_init volatile union
{
  unsigned short CODEC_ADDA_REG;
  struct
  {
    unsigned short AD_PD         : 1;  
    unsigned short DA_PD         : 1;  
    unsigned short DA_DITH_OFF   : 1;  
    unsigned short AD_DITH_OFF   : 1;  
    unsigned short REFINT_PD     : 1;  
    unsigned short               : 3;  
    unsigned short ADDA_COFF     : 1;  
    unsigned short               : 1;  
    unsigned short CODEC_AUTO_SYNC : 1;  
  } CODEC_ADDA_REG_bit;
} @ 0xFFE228;
  
 __no_init volatile unsigned short CODEC_OFFSET1_REG @ 0xFFE22A;  
  
 

__no_init volatile union
{
  unsigned short CODEC_TEST_CTRL_REG;
  struct
  {
    unsigned short TCR           : 12;  
    unsigned short COR_ON        : 1;  
    unsigned short COR_STAT      : 1;  
  } CODEC_TEST_CTRL_REG_bit;
} @ 0xFFE22C;
  
 __no_init volatile unsigned short CODEC_OFFSET2_REG @ 0xFFE22E;  
  
 

/*-------------------------------------------------------------------------
 *   GenDSP registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short DSP_CTRL_REG;
  struct
  {
    unsigned short AGC_PD        : 1;  
    unsigned short COD_PD        : 1;  
    unsigned short GDSP_PD       : 1;  
  } DSP_CTRL_REG_bit;
} @ 0xFFE240;
  
 

__no_init volatile union
{
  unsigned short DSP_STATUS_REG;
  struct
  {
    unsigned short VECTOR        : 13;  
    unsigned short               : 2;  
    unsigned short OVERFLOW      : 1;  
  } DSP_STATUS_REG_bit;
} @ 0xFFE242;
  
 

__no_init volatile union
{
  unsigned short DSP_INT_MASK_REG;
  struct
  {
    unsigned short M_VECTOR      : 13;  
    unsigned short               : 2;  
    unsigned short M_OVERFLOW    : 1;  
  } DSP_INT_MASK_REG_bit;
} @ 0xFFE244;
  
 __no_init volatile unsigned short DSP_MAIN_CNT_REG @ 0xFFE246;  
  
 

__no_init volatile union
{
  unsigned short DSP_ADDR_REG;
  struct
  {
    unsigned short DSP_ADDR      : 13;  
  } DSP_ADDR_REG_bit;
} @ 0xFFE258;
  
 

__no_init volatile union
{
  unsigned short DSP_CTRL2_REG;
  struct
  {
    unsigned short CODEC_AD_FORM : 1;  
  } DSP_CTRL2_REG_bit;
} @ 0xFFE25C;
  
 

__no_init volatile union
{
  unsigned short DSP_SCP_REG;
  struct
  {
    unsigned short DSP_SCP_PC    : 13;  
  } DSP_SCP_REG_bit;
} @ 0xFFE25E;
  
 

/*-------------------------------------------------------------------------
 *   DIP/BMC registers
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned short DIP_STACK_REG @ 0xFFE300;  
  
 

__no_init volatile union
{
  unsigned short DIP_PC_REG;
  struct
  {
    unsigned short DIP_PC        : 8;  
    unsigned short DIP_BANK      : 1;  
  } DIP_PC_REG_bit;
} @ 0xFFE302;
  
 

__no_init volatile union
{
  unsigned short DIP_STATUS_REG;
  struct
  {
    unsigned short DIP_INT_VEC   : 4;  
    unsigned short S0011_INT     : 1;  
    unsigned short DIP_BRK_INT   : 1;  
    unsigned short PRESCALER     : 1;  
    unsigned short URST          : 1;  
  } DIP_STATUS_REG_bit;
} @ 0xFFE304;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL_REG;
  struct
  {
    unsigned short DIP_INT_VEC   : 4;  
    unsigned short S0011_INT     : 1;  
    unsigned short DIP_BRK_INT   : 1;  
    unsigned short PRESCALER     : 1;  
    unsigned short URST          : 1;  
  } DIP_CTRL_REG_bit;
} @ 0xFFE306;
  
 

__no_init volatile union
{
  unsigned short DIP_STATUS1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC  : 4;  
  } DIP_STATUS1_REG_bit;
} @ 0xFFE308;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC  : 4;  
  } DIP_CTRL1_REG_bit;
} @ 0xFFE30A;
  
 

__no_init volatile union
{
  unsigned short DIP_SLOT_NUMBER_REG;
  struct
  {
    unsigned short SLOT_CNTER    : 5;  
  } DIP_SLOT_NUMBER_REG_bit;
} @ 0xFFE30C;
  
 

__no_init volatile union
{
  unsigned short DIP_CTRL2_REG;
  struct
  {
    unsigned short               : 1;  
    unsigned short PRE_ACT       : 1;  
    unsigned short BRK_PRE_OVR   : 1;  
    unsigned short               : 1;  
    unsigned short S0011_INT     : 1;  
    unsigned short DIP_BRK       : 1;  
  } DIP_CTRL2_REG_bit;
} @ 0xFFE30E;
  
 

__no_init volatile union
{
  unsigned short DIP_USB_PHASE_REG;
  struct
  {
    unsigned short DIP_USB_PHASE : 13;  
  } DIP_USB_PHASE_REG_bit;
} @ 0xFFE310;
  
 

/*-------------------------------------------------------------------------
 *   Clock divider registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short TIM_CTRL_REG;
  struct
  {
    unsigned short SYSMODE       : 2;  
    unsigned short DBUF          : 1;  
    unsigned short SYSPLUS       : 1;  
    unsigned short SYSCLK430     : 1;  
  } TIM_CTRL_REG_bit;
} @ 0xFFE320;
  
 

__no_init volatile union
{
  unsigned short CLK_CTRL_REG;
  struct
  {
    unsigned short TESTMODE_SEL  : 1;  
    unsigned short CP_ON         : 1;  
    unsigned short XDIV          : 1;  
    unsigned short PLL_BYPASSn   : 1;  
    unsigned short VCO_ON        : 1;  
    unsigned short LPF_SEL       : 1;  
  } CLK_CTRL_REG_bit;
} @ 0xFFE322;
  
 

__no_init volatile union
{
  unsigned short PLL_DIV_REG;
  struct
  {
    unsigned short XD            : 7;  
    unsigned short DIV2          : 1;  
    unsigned short DIV1          : 1;  
    unsigned short VD            : 4;  
    unsigned short DIV4          : 1;  
    unsigned short DIV3          : 1;  
  } PLL_DIV_REG_bit;
} @ 0xFFE324;
  
 

__no_init volatile union
{
  unsigned short PER_DIV_REG;
  struct
  {
    unsigned short PER_DIV       : 6;  
    unsigned short               : 1;  
    unsigned short PER_CLK_SEL   : 1;  
  } PER_DIV_REG_bit;
} @ 0xFFE326;
  
 

__no_init volatile union
{
  unsigned short CODEC_DIV_REG;
  struct
  {
    unsigned short CODEC_DIV     : 6;  
    unsigned short               : 10;  
  } CODEC_DIV_REG_bit;
} @ 0xFFE328;
  
 

__no_init volatile union
{
  unsigned short FREQ_TRIM_REG;
  struct
  {
    unsigned short FINE_ADJ      : 5;  
    unsigned short COARSE_ADJ    : 3;  
    unsigned short CL_SEL        : 1;  
    unsigned short OSC_OK        : 1;  
  } FREQ_TRIM_REG_bit;
} @ 0xFFE32A;
  
 

__no_init volatile union
{
  unsigned short BMC_CTRL_REG;
  struct
  {
    unsigned short               : 4;  
    unsigned short GAUSS_REF     : 1;  
    unsigned short               : 3;  
    unsigned short SIO_PD        : 1;  
    unsigned short               : 4;  
    unsigned short BCNT_INH      : 1;  
  } BMC_CTRL_REG_bit;
} @ 0xFFE380;
  
 

__no_init volatile union
{
  unsigned short BMC_CTRL2_REG;
  struct
  {
    unsigned short DAC_TEST      : 3;  
    unsigned short RCV_CTL       : 5;  
  } BMC_CTRL2_REG_bit;
} @ 0xFFE382;
  
 __no_init volatile unsigned short BMC_TX_SFIELDL_REG @ 0xFFE384;  
  
 __no_init volatile unsigned short BMC_TX_SFIELDH_REG @ 0xFFE386;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDL_REG @ 0xFFE388;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDH_REG @ 0xFFE38A;  
  
 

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
} @ 0xFFE400;
  
 

__no_init volatile union
{
  unsigned short USB_XCVDIAG_REG;
  struct
  {
    unsigned short USB_XCV_TEST  : 1;  
    unsigned short USB_XCV_TXm   : 1;  
    unsigned short USB_XCV_TXp   : 1;  
    unsigned short USB_XCV_TXEN  : 1;  
    unsigned short               : 1;  
    unsigned short USB_RCV       : 1;  
    unsigned short USB_VMIN      : 1;  
    unsigned short USB_VPIN      : 1;  
  } USB_XCVDIAG_REG_bit;
} @ 0xFFE402;
  
 

__no_init volatile union
{
  unsigned short USB_TCR_REG;
  struct
  {
    unsigned short USB_CADJ      : 5;  
    unsigned short USB_VADJ      : 3;  
  } USB_TCR_REG_bit;
} @ 0xFFE404;
  
 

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
} @ 0xFFE406;
  
 

__no_init volatile union
{
  unsigned short USB_FAR_REG;
  struct
  {
    unsigned short USB_AD        : 7;  
    unsigned short USB_AD_EN     : 1;  
  } USB_FAR_REG_bit;
} @ 0xFFE408;
  
 

__no_init volatile union
{
  unsigned short USB_NFSR_REG;
  struct
  {
    unsigned short USB_NFS       : 2;  
  } USB_NFSR_REG_bit;
} @ 0xFFE40A;
  
 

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
} @ 0xFFE40C;
  
 

__no_init volatile union
{
  unsigned short USB_MAMSK_REG;
  struct
  {
    unsigned short USB_M_WARN    : 1;  
    unsigned short USB_M_ALT     : 1;  
    unsigned short USB_M_TX_EV   : 1;  
    unsigned short USB_M_FRAME   : 1;  
    unsigned short USB_M_NAE     : 1;  
    unsigned short USB_M_ULD     : 1;  
    unsigned short USB_M_RX_EV   : 1;  
    unsigned short USB_M_INTR    : 1;  
    unsigned short USB_M_EP0_TX  : 1;  
    unsigned short USB_M_EP0_RX  : 1;  
    unsigned short USB_M_EP0_NAK : 1;  
  } USB_MAMSK_REG_bit;
} @ 0xFFE40E;
  
 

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
} @ 0xFFE410;
  
 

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
} @ 0xFFE412;
  
 

__no_init volatile union
{
  unsigned short USB_TXEV_REG;
  struct
  {
    unsigned short USB_TXFIFO41  : 4;  
    unsigned short USB_TXUDRRN41 : 4;  
    unsigned short USB_TXFIFO85  : 4;  
    unsigned short USB_TXUDRRN85 : 4;  
  } USB_TXEV_REG_bit;
} @ 0xFFE414;
  
 

__no_init volatile union
{
  unsigned short USB_TXMSK_REG;
  struct
  {
    unsigned short USB_M_TXFIFO41 : 4;  
    unsigned short USB_M_TXUDRRN41 : 4;  
    unsigned short USB_M_TXFIFO85 : 4;  
    unsigned short USB_M_TXUDRRN85 : 4;  
  } USB_TXMSK_REG_bit;
} @ 0xFFE416;
  
 

__no_init volatile union
{
  unsigned short USB_RXEV_REG;
  struct
  {
    unsigned short USB_RXFIFO41  : 4;  
    unsigned short USB_RXOVRRN41 : 4;  
    unsigned short USB_RXFIFO85  : 4;  
    unsigned short USB_RXOVRRN85 : 4;  
  } USB_RXEV_REG_bit;
} @ 0xFFE418;
  
 

__no_init volatile union
{
  unsigned short USB_RXMSK_REG;
  struct
  {
    unsigned short USB_M_RXFIFO41 : 4;  
    unsigned short USB_M_RXOVRRN41 : 4;  
    unsigned short USB_M_RXFIFO85 : 4;  
    unsigned short USB_M_RXOVRRN85 : 4;  
  } USB_RXMSK_REG_bit;
} @ 0xFFE41A;
  
 

__no_init volatile union
{
  unsigned short USB_NAKEV_REG;
  struct
  {
    unsigned short USB_IN41      : 4;  
    unsigned short USB_OUT41     : 4;  
    unsigned short USB_IN85      : 4;  
    unsigned short USB_OUT85     : 4;  
  } USB_NAKEV_REG_bit;
} @ 0xFFE41C;
  
 

__no_init volatile union
{
  unsigned short USB_NAKMSK_REG;
  struct
  {
    unsigned short USB_M_IN41    : 4;  
    unsigned short USB_M_OUT41   : 4;  
    unsigned short USB_M_IN85    : 4;  
    unsigned short USB_M_OUT85   : 4;  
  } USB_NAKMSK_REG_bit;
} @ 0xFFE41E;
  
 

__no_init volatile union
{
  unsigned short USB_FWEV_REG;
  struct
  {
    unsigned short USB_TXWARN41  : 4;  
    unsigned short USB_RXWARN41  : 4;  
    unsigned short USB_TXWARN85  : 4;  
    unsigned short USB_RXWARN85  : 4;  
  } USB_FWEV_REG_bit;
} @ 0xFFE420;
  
 

__no_init volatile union
{
  unsigned short USB_FWMSK_REG;
  struct
  {
    unsigned short USB_M_TXWARN41 : 4;  
    unsigned short USB_M_RXWARN41 : 4;  
    unsigned short USB_M_TXWARN85 : 4;  
    unsigned short USB_M_RXWARN85 : 4;  
  } USB_FWMSK_REG_bit;
} @ 0xFFE422;
  
 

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
} @ 0xFFE424;
  
 __no_init volatile unsigned short USB_FNL_REG @ 0xFFE426;  
  
 __no_init volatile unsigned short USB_RESERVED_28_TO_3C @ 0xFFE428;  
  
 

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
} @ 0xFFE43E;
  
 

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
} @ 0xFFE440;
  
 __no_init volatile unsigned short USB_TXD0_REG @ 0xFFE442;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS0_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
  } USB_TXS0_REG_bit;
} @ 0xFFE444;
  
 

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
} @ 0xFFE446;
  
 

__no_init volatile union
{
  unsigned short USB_EP0_NAK_REG;
  struct
  {
    unsigned short USB_EP0_INNAK : 1;  
    unsigned short USB_EP0_OUTNAK : 1;  
  } USB_EP0_NAK_REG_bit;
} @ 0xFFE448;
  
 __no_init volatile unsigned short USB_RXD0_REG @ 0xFFE44A;  
  
 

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
} @ 0xFFE44C;
  
 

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
} @ 0xFFE44E;
  
 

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
} @ 0xFFE450;
  
 __no_init volatile unsigned short USB_TXD1_REG @ 0xFFE452;  
  
 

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
} @ 0xFFE454;
  
 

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
} @ 0xFFE456;
  
 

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
} @ 0xFFE458;
  
 __no_init volatile unsigned short USB_RXD1_REG @ 0xFFE45A;  
  
 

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
} @ 0xFFE45C;
  
 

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
} @ 0xFFE45E;
  
 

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
} @ 0xFFE460;
  
 __no_init volatile unsigned short USB_TXD2_REG @ 0xFFE462;  
  
 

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
} @ 0xFFE464;
  
 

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
} @ 0xFFE466;
  
 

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
} @ 0xFFE468;
  
 __no_init volatile unsigned short USB_RXD2_REG @ 0xFFE46A;  
  
 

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
} @ 0xFFE46C;
  
 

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
} @ 0xFFE46E;
  
 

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
} @ 0xFFE470;
  
 __no_init volatile unsigned short USB_TXD3_REG @ 0xFFE472;  
  
 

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
} @ 0xFFE474;
  
 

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
} @ 0xFFE476;
  
 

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
} @ 0xFFE478;
  
 __no_init volatile unsigned short USB_RXD3_REG @ 0xFFE47A;  
  
 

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
} @ 0xFFE47C;
  
 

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
} @ 0xFFE47E;
  
 

__no_init volatile union
{
  unsigned short USB_EPC7_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC7_REG_bit;
} @ 0xFFE480;
  
 __no_init volatile unsigned short USB_TXD4_REG @ 0xFFE482;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS4_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
    unsigned short USB_TX_URUN   : 1;  
  } USB_TXS4_REG_bit;
} @ 0xFFE484;
  
 

__no_init volatile union
{
  unsigned short USB_TXC4_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;  
    unsigned short USB_LAST      : 1;  
    unsigned short USB_TOGGLE_TX : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short USB_RFF       : 1;  
    unsigned short USB_TFWL      : 2;  
    unsigned short USB_IGN_ISOMSK : 1;  
  } USB_TXC4_REG_bit;
} @ 0xFFE486;
  
 

__no_init volatile union
{
  unsigned short USB_EPC8_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC8_REG_bit;
} @ 0xFFE488;
  
 __no_init volatile unsigned short USB_RXD4_REG @ 0xFFE48A;  
  
 

__no_init volatile union
{
  unsigned short USB_RXS4_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;  
    unsigned short USB_RX_LAST   : 1;  
    unsigned short USB_TOGGLE_RX : 1;  
    unsigned short USB_SETUP     : 1;  
    unsigned short USB_RX_ERR    : 1;  
  } USB_RXS4_REG_bit;
} @ 0xFFE48C;
  
 

__no_init volatile union
{
  unsigned short USB_RXC4_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;  
    unsigned short               : 1;  
    unsigned short USB_IGN_SETUP : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short               : 1;  
    unsigned short USB_RFWL      : 2;  
  } USB_RXC4_REG_bit;
} @ 0xFFE48E;
  
 

__no_init volatile union
{
  unsigned short USB_EPC9_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC9_REG_bit;
} @ 0xFFE490;
  
 __no_init volatile unsigned short USB_TXD5_REG @ 0xFFE492;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS5_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
    unsigned short USB_TX_URUN   : 1;  
  } USB_TXS5_REG_bit;
} @ 0xFFE494;
  
 

__no_init volatile union
{
  unsigned short USB_TXC5_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;  
    unsigned short USB_LAST      : 1;  
    unsigned short USB_TOGGLE_TX : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short USB_RFF       : 1;  
    unsigned short USB_TFWL      : 2;  
    unsigned short USB_IGN_ISOMSK : 1;  
  } USB_TXC5_REG_bit;
} @ 0xFFE496;
  
 

__no_init volatile union
{
  unsigned short USB_EPC10_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC10_REG_bit;
} @ 0xFFE498;
  
 __no_init volatile unsigned short USB_RXD5_REG @ 0xFFE49A;  
  
 

__no_init volatile union
{
  unsigned short USB_RXS5_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;  
    unsigned short USB_RX_LAST   : 1;  
    unsigned short USB_TOGGLE_RX : 1;  
    unsigned short USB_SETUP     : 1;  
    unsigned short USB_RX_ERR    : 1;  
  } USB_RXS5_REG_bit;
} @ 0xFFE49C;
  
 

__no_init volatile union
{
  unsigned short USB_RXC5_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;  
    unsigned short               : 1;  
    unsigned short USB_IGN_SETUP : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short               : 1;  
    unsigned short USB_RFWL      : 2;  
  } USB_RXC5_REG_bit;
} @ 0xFFE49E;
  
 

__no_init volatile union
{
  unsigned short USB_EPC11_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC11_REG_bit;
} @ 0xFFE4A0;
  
 __no_init volatile unsigned short USB_TXD6_REG @ 0xFFE4A2;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS6_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
    unsigned short USB_TX_URUN   : 1;  
  } USB_TXS6_REG_bit;
} @ 0xFFE4A4;
  
 

__no_init volatile union
{
  unsigned short USB_TXC6_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;  
    unsigned short USB_LAST      : 1;  
    unsigned short USB_TOGGLE_TX : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short USB_RFF       : 1;  
    unsigned short USB_TFWL      : 2;  
    unsigned short USB_IGN_ISOMSK : 1;  
  } USB_TXC6_REG_bit;
} @ 0xFFE4A6;
  
 

__no_init volatile union
{
  unsigned short USB_EPC12_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC12_REG_bit;
} @ 0xFFE4A8;
  
 __no_init volatile unsigned short USB_RXD6_REG @ 0xFFE4AA;  
  
 

__no_init volatile union
{
  unsigned short USB_RXS6_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;  
    unsigned short USB_RX_LAST   : 1;  
    unsigned short USB_TOGGLE_RX : 1;  
    unsigned short USB_SETUP     : 1;  
    unsigned short USB_RX_ERR    : 1;  
  } USB_RXS6_REG_bit;
} @ 0xFFE4AC;
  
 

__no_init volatile union
{
  unsigned short USB_RXC6_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;  
    unsigned short               : 1;  
    unsigned short USB_IGN_SETUP : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short               : 1;  
    unsigned short USB_RFWL      : 2;  
  } USB_RXC6_REG_bit;
} @ 0xFFE4AE;
  
 

__no_init volatile union
{
  unsigned short USB_EPC13_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC13_REG_bit;
} @ 0xFFE4B0;
  
 __no_init volatile unsigned short USB_TXD7_REG @ 0xFFE4B2;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS7_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
    unsigned short USB_TX_URUN   : 1;  
  } USB_TXS7_REG_bit;
} @ 0xFFE4B4;
  
 

__no_init volatile union
{
  unsigned short USB_TXC7_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;  
    unsigned short USB_LAST      : 1;  
    unsigned short USB_TOGGLE_TX : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short USB_RFF       : 1;  
    unsigned short USB_TFWL      : 2;  
    unsigned short USB_IGN_ISOMSK : 1;  
  } USB_TXC7_REG_bit;
} @ 0xFFE4B6;
  
 

__no_init volatile union
{
  unsigned short USB_EPC14_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC14_REG_bit;
} @ 0xFFE4B8;
  
 __no_init volatile unsigned short USB_RXD7_REG @ 0xFFE4BA;  
  
 

__no_init volatile union
{
  unsigned short USB_RXS7_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;  
    unsigned short USB_RX_LAST   : 1;  
    unsigned short USB_TOGGLE_RX : 1;  
    unsigned short USB_SETUP     : 1;  
    unsigned short USB_RX_ERR    : 1;  
  } USB_RXS7_REG_bit;
} @ 0xFFE4BC;
  
 

__no_init volatile union
{
  unsigned short USB_RXC7_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;  
    unsigned short               : 1;  
    unsigned short USB_IGN_SETUP : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short               : 1;  
    unsigned short USB_RFWL      : 2;  
  } USB_RXC7_REG_bit;
} @ 0xFFE4BE;
  
 

__no_init volatile union
{
  unsigned short USB_EPC15_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC15_REG_bit;
} @ 0xFFE4C0;
  
 __no_init volatile unsigned short USB_TXD8_REG @ 0xFFE4C2;  
  
 

__no_init volatile union
{
  unsigned short USB_TXS8_REG;
  struct
  {
    unsigned short USB_TCOUNT    : 5;  
    unsigned short USB_TX_DONE   : 1;  
    unsigned short USB_ACK_STAT  : 1;  
    unsigned short USB_TX_URUN   : 1;  
  } USB_TXS8_REG_bit;
} @ 0xFFE4C4;
  
 

__no_init volatile union
{
  unsigned short USB_TXC8_REG;
  struct
  {
    unsigned short USB_TX_EN     : 1;  
    unsigned short USB_LAST      : 1;  
    unsigned short USB_TOGGLE_TX : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short USB_RFF       : 1;  
    unsigned short USB_TFWL      : 2;  
    unsigned short USB_IGN_ISOMSK : 1;  
  } USB_TXC8_REG_bit;
} @ 0xFFE4C6;
  
 

__no_init volatile union
{
  unsigned short USB_EPC16_REG;
  struct
  {
    unsigned short USB_EP        : 4;  
    unsigned short USB_EP_EN     : 1;  
    unsigned short USB_ISO       : 1;  
    unsigned short               : 1;  
    unsigned short USB_STALL     : 1;  
  } USB_EPC16_REG_bit;
} @ 0xFFE4C8;
  
 __no_init volatile unsigned short USB_RXD8_REG @ 0xFFE4CA;  
  
 

__no_init volatile union
{
  unsigned short USB_RXS8_REG;
  struct
  {
    unsigned short USB_RCOUNT    : 4;  
    unsigned short USB_RX_LAST   : 1;  
    unsigned short USB_TOGGLE_RX : 1;  
    unsigned short USB_SETUP     : 1;  
    unsigned short USB_RX_ERR    : 1;  
  } USB_RXS8_REG_bit;
} @ 0xFFE4CC;
  
 

__no_init volatile union
{
  unsigned short USB_RXC8_REG;
  struct
  {
    unsigned short USB_RX_EN     : 1;  
    unsigned short               : 1;  
    unsigned short USB_IGN_SETUP : 1;  
    unsigned short USB_FLUSH     : 1;  
    unsigned short               : 1;  
    unsigned short USB_RFWL      : 2;  
  } USB_RXC8_REG_bit;
} @ 0xFFE4CE;
  
 

/*-------------------------------------------------------------------------
 *   Version
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char VERSION_REG0 @ 0xFFFFFA;  
  
 __no_init volatile unsigned char VERSION_REG1 @ 0xFFFFFB;  
  
 __no_init volatile unsigned char VERSION_REG2 @ 0xFFFFFC;  
  
 __no_init volatile unsigned char VERSION_REG3 @ 0xFFFFFD;  
  
 

__no_init volatile union
{
  unsigned char VERSION_REG4;
  struct
  {
    unsigned char VMETAL         : 4;  
    unsigned char VREV           : 4;  
  } VERSION_REG4_bit;
} @ 0xFFFFFE;
  
 __no_init volatile unsigned char VERSION_REG5 @ 0xFFFFFF;  
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/
TEST_ENV_REG              DEFINE 0xFFE000
TEST_CTRL_REG             DEFINE 0xFFE002
TEST_CTRL2_REG            DEFINE 0xFFE004
BANDGAP_REG               DEFINE 0xFFE010
POWER_CTRL_REG            DEFINE 0xFFE012
POWER_STATUS_REG          DEFINE 0xFFE016

/*-------------------------------------------------------------------------
 *   GPIO registers
 *-------------------------------------------------------------------------*/
GPIO_DATA_REG             DEFINE 0xFFE020
GPIO_SET_DATA_REG         DEFINE 0xFFE022
GPIO_RESET_DATA_REG       DEFINE 0xFFE024
GPIO_DIR_REG              DEFINE 0xFFE026
GPIO_MODE_REG             DEFINE 0xFFE028
GPIO_PUPD_REG             DEFINE 0xFFE02A
GPIO_INT_EN_REG           DEFINE 0xFFE02C
GPIO_DEBOUNCE_REG         DEFINE 0xFFE02E
GPI_DATA_REG              DEFINE 0xFFE030
GPI_MODE_REG              DEFINE 0xFFE032
GPI_PUPD_REG              DEFINE 0xFFE034
GPI_INT_EN_REG            DEFINE 0xFFE036

/*-------------------------------------------------------------------------
 *   UART registers
 *-------------------------------------------------------------------------*/
UART_CTRL_REG             DEFINE 0xFFE060
UART_RX_TX_REG            DEFINE 0xFFE062
UART_CLEAR_TX_INT_REG     DEFINE 0xFFE064
UART_CLEAR_RX_INT_REG     DEFINE 0xFFE066
UART_ERROR_REG            DEFINE 0xFFE068
ACCESS_IN_OUT_REG         DEFINE 0xFFE080
ACCESS_CTRL_REG           DEFINE 0xFFE082
ACCESS_CLEAR_INT_REG      DEFINE 0xFFE084

/*-------------------------------------------------------------------------
 *   ADC registers
 *-------------------------------------------------------------------------*/
ADC_CTRL_REG              DEFINE 0xFFE0B0
ADC_CTRL1_REG             DEFINE 0xFFE0B2
ADC_CLEAR_INT_REG         DEFINE 0xFFE0B4
ADC_REG                   DEFINE 0xFFE0B6
TIMER_CTRL_REG            DEFINE 0xFFE0C0
T1_RELOAD_M_REG           DEFINE 0xFFE0C2
T1_RELOAD_N_REG           DEFINE 0xFFE0C4
T2_DUTY_REG               DEFINE 0xFFE0C6
T2_PRSC_REG               DEFINE 0xFFE0C8
WATCHDOG_REG              DEFINE 0xFFE0E0
CLK_DIV_REG               DEFINE 0xFFE102
SET_FREEZE_REG            DEFINE 0xFFE104
RESET_FREEZE_REG          DEFINE 0xFFE106
DEBUG_REG                 DEFINE 0xFFE108
ACS0_CTRL_REG             DEFINE 0xFFE110
ACS1_CTRL_REG             DEFINE 0xFFE112
ACS2_CTRL_REG             DEFINE 0xFFE114
ACS0_LOW_REG              DEFINE 0xFFE116
ACS0_HIGH_REG             DEFINE 0xFFE118
ACS1_LOW_REG              DEFINE 0xFFE11A
ACS1_HIGH_REG             DEFINE 0xFFE11C
ACS2_LOW_REG              DEFINE 0xFFE11E
ACS2_HIGH_REG             DEFINE 0xFFE120
MEM_CONFIG_REG            DEFINE 0xFFE124
PC_START_REG              DEFINE 0xFFE20A

/*-------------------------------------------------------------------------
 *   Flash registers
 *-------------------------------------------------------------------------*/
FLASH_CTRL_REG            DEFINE 0xFFE130
FLASH_PTNVH1_REG          DEFINE 0xFFE132
FLASH_PTPROG_REG          DEFINE 0xFFE134
FLASH_PTERASE_REG         DEFINE 0xFFE136
FLASH_PTME_REG            DEFINE 0xFFE138

/*-------------------------------------------------------------------------
 *   DMA registers
 *-------------------------------------------------------------------------*/
DMA0_A_STARTL_REG         DEFINE 0xFFE180
DMA0_A_STARTH_REG         DEFINE 0xFFE182
DMA0_A_IDX_REG            DEFINE 0xFFE184
DMA0_B_STARTL_REG         DEFINE 0xFFE186
DMA0_B_STARTH_REG         DEFINE 0xFFE188
DMA0_B_IDX_REG            DEFINE 0xFFE18A
DMA0_INT_REG              DEFINE 0xFFE18C
DMA0_LEN_REG              DEFINE 0xFFE18E
DMA0_CTRL_REG             DEFINE 0xFFE190
DMA1_A_STARTL_REG         DEFINE 0xFFE1A0
DMA1_A_STARTH_REG         DEFINE 0xFFE1A2
DMA1_A_IDX_REG            DEFINE 0xFFE1A4
DMA1_B_STARTL_REG         DEFINE 0xFFE1A6
DMA1_B_STARTH_REG         DEFINE 0xFFE1A8
DMA1_B_IDX_REG            DEFINE 0xFFE1AA
DMA1_INT_REG              DEFINE 0xFFE1AC
DMA1_LEN_REG              DEFINE 0xFFE1AE
DMA1_CTRL_REG             DEFINE 0xFFE1B0
DMA2_A_STARTL_REG         DEFINE 0xFFE1C0
DMA2_A_STARTH_REG         DEFINE 0xFFE1C2
DMA2_A_IDX_REG            DEFINE 0xFFE1C4
DMA2_B_STARTL_REG         DEFINE 0xFFE1C6
DMA2_B_STARTH_REG         DEFINE 0xFFE1C8
DMA2_B_IDX_REG            DEFINE 0xFFE1CA
DMA2_INT_REG              DEFINE 0xFFE1CC
DMA2_LEN_REG              DEFINE 0xFFE1CE
DMA2_CTRL_REG             DEFINE 0xFFE1D0
DMA3_A_STARTL_REG         DEFINE 0xFFE1E0
DMA3_A_STARTH_REG         DEFINE 0xFFE1E2
DMA3_A_IDX_REG            DEFINE 0xFFE1E4
DMA3_B_STARTL_REG         DEFINE 0xFFE1E6
DMA3_B_STARTH_REG         DEFINE 0xFFE1E8
DMA3_B_IDX_REG            DEFINE 0xFFE1EA
DMA3_INT_REG              DEFINE 0xFFE1EC
DMA3_LEN_REG              DEFINE 0xFFE1EE
DMA3_CTRL_REG             DEFINE 0xFFE1F0

/*-------------------------------------------------------------------------
 *   Interrupt registers
 *-------------------------------------------------------------------------*/
SET_INT_PENDING_REG       DEFINE 0xFFE200
RESET_INT_PENDING_REG     DEFINE 0xFFE202
INT0_PRIORITY_REG         DEFINE 0xFFE204
INT1_PRIORITY_REG         DEFINE 0xFFE206
INT2_PRIORITY_REG         DEFINE 0xFFE208

/*-------------------------------------------------------------------------
 *   Codec registers
 *-------------------------------------------------------------------------*/
CODEC_MIC_REG             DEFINE 0xFFE220
CODEC_LSR_REG             DEFINE 0xFFE222
CODEC_VREF_REG            DEFINE 0xFFE224
CODEC_ADDA_REG            DEFINE 0xFFE228
CODEC_OFFSET1_REG         DEFINE 0xFFE22A
CODEC_TEST_CTRL_REG       DEFINE 0xFFE22C
CODEC_OFFSET2_REG         DEFINE 0xFFE22E

/*-------------------------------------------------------------------------
 *   GenDSP registers
 *-------------------------------------------------------------------------*/
DSP_CTRL_REG              DEFINE 0xFFE240
DSP_STATUS_REG            DEFINE 0xFFE242
DSP_INT_MASK_REG          DEFINE 0xFFE244
DSP_MAIN_CNT_REG          DEFINE 0xFFE246
DSP_ADDR_REG              DEFINE 0xFFE258
DSP_CTRL2_REG             DEFINE 0xFFE25C
DSP_SCP_REG               DEFINE 0xFFE25E

/*-------------------------------------------------------------------------
 *   DIP/BMC registers
 *-------------------------------------------------------------------------*/
DIP_STACK_REG             DEFINE 0xFFE300
DIP_PC_REG                DEFINE 0xFFE302
DIP_STATUS_REG            DEFINE 0xFFE304
DIP_CTRL_REG              DEFINE 0xFFE306
DIP_STATUS1_REG           DEFINE 0xFFE308
DIP_CTRL1_REG             DEFINE 0xFFE30A
DIP_SLOT_NUMBER_REG       DEFINE 0xFFE30C
DIP_CTRL2_REG             DEFINE 0xFFE30E
DIP_USB_PHASE_REG         DEFINE 0xFFE310

/*-------------------------------------------------------------------------
 *   Clock divider registers
 *-------------------------------------------------------------------------*/
TIM_CTRL_REG              DEFINE 0xFFE320
CLK_CTRL_REG              DEFINE 0xFFE322
PLL_DIV_REG               DEFINE 0xFFE324
PER_DIV_REG               DEFINE 0xFFE326
CODEC_DIV_REG             DEFINE 0xFFE328
FREQ_TRIM_REG             DEFINE 0xFFE32A
BMC_CTRL_REG              DEFINE 0xFFE380
BMC_CTRL2_REG             DEFINE 0xFFE382
BMC_TX_SFIELDL_REG        DEFINE 0xFFE384
BMC_TX_SFIELDH_REG        DEFINE 0xFFE386
BMC_RX_SFIELDL_REG        DEFINE 0xFFE388
BMC_RX_SFIELDH_REG        DEFINE 0xFFE38A

/*-------------------------------------------------------------------------
 *   USB registers
 *-------------------------------------------------------------------------*/
USB_MCTRL_REG             DEFINE 0xFFE400
USB_XCVDIAG_REG           DEFINE 0xFFE402
USB_TCR_REG               DEFINE 0xFFE404
USB_UTR_REG               DEFINE 0xFFE406
USB_FAR_REG               DEFINE 0xFFE408
USB_NFSR_REG              DEFINE 0xFFE40A
USB_MAEV_REG              DEFINE 0xFFE40C
USB_MAMSK_REG             DEFINE 0xFFE40E
USB_ALTEV_REG             DEFINE 0xFFE410
USB_ALTMSK_REG            DEFINE 0xFFE412
USB_TXEV_REG              DEFINE 0xFFE414
USB_TXMSK_REG             DEFINE 0xFFE416
USB_RXEV_REG              DEFINE 0xFFE418
USB_RXMSK_REG             DEFINE 0xFFE41A
USB_NAKEV_REG             DEFINE 0xFFE41C
USB_NAKMSK_REG            DEFINE 0xFFE41E
USB_FWEV_REG              DEFINE 0xFFE420
USB_FWMSK_REG             DEFINE 0xFFE422
USB_FNH_REG               DEFINE 0xFFE424
USB_FNL_REG               DEFINE 0xFFE426
USB_RESERVED_28_TO_3C     DEFINE 0xFFE428
USB_UX20CDR_REG           DEFINE 0xFFE43E
USB_EPC0_REG              DEFINE 0xFFE440
USB_TXD0_REG              DEFINE 0xFFE442
USB_TXS0_REG              DEFINE 0xFFE444
USB_TXC0_REG              DEFINE 0xFFE446
USB_EP0_NAK_REG           DEFINE 0xFFE448
USB_RXD0_REG              DEFINE 0xFFE44A
USB_RXS0_REG              DEFINE 0xFFE44C
USB_RXC0_REG              DEFINE 0xFFE44E
USB_EPC1_REG              DEFINE 0xFFE450
USB_TXD1_REG              DEFINE 0xFFE452
USB_TXS1_REG              DEFINE 0xFFE454
USB_TXC1_REG              DEFINE 0xFFE456
USB_EPC2_REG              DEFINE 0xFFE458
USB_RXD1_REG              DEFINE 0xFFE45A
USB_RXS1_REG              DEFINE 0xFFE45C
USB_RXC1_REG              DEFINE 0xFFE45E
USB_EPC3_REG              DEFINE 0xFFE460
USB_TXD2_REG              DEFINE 0xFFE462
USB_TXS2_REG              DEFINE 0xFFE464
USB_TXC2_REG              DEFINE 0xFFE466
USB_EPC4_REG              DEFINE 0xFFE468
USB_RXD2_REG              DEFINE 0xFFE46A
USB_RXS2_REG              DEFINE 0xFFE46C
USB_RXC2_REG              DEFINE 0xFFE46E
USB_EPC5_REG              DEFINE 0xFFE470
USB_TXD3_REG              DEFINE 0xFFE472
USB_TXS3_REG              DEFINE 0xFFE474
USB_TXC3_REG              DEFINE 0xFFE476
USB_EPC6_REG              DEFINE 0xFFE478
USB_RXD3_REG              DEFINE 0xFFE47A
USB_RXS3_REG              DEFINE 0xFFE47C
USB_RXC3_REG              DEFINE 0xFFE47E
USB_EPC7_REG              DEFINE 0xFFE480
USB_TXD4_REG              DEFINE 0xFFE482
USB_TXS4_REG              DEFINE 0xFFE484
USB_TXC4_REG              DEFINE 0xFFE486
USB_EPC8_REG              DEFINE 0xFFE488
USB_RXD4_REG              DEFINE 0xFFE48A
USB_RXS4_REG              DEFINE 0xFFE48C
USB_RXC4_REG              DEFINE 0xFFE48E
USB_EPC9_REG              DEFINE 0xFFE490
USB_TXD5_REG              DEFINE 0xFFE492
USB_TXS5_REG              DEFINE 0xFFE494
USB_TXC5_REG              DEFINE 0xFFE496
USB_EPC10_REG             DEFINE 0xFFE498
USB_RXD5_REG              DEFINE 0xFFE49A
USB_RXS5_REG              DEFINE 0xFFE49C
USB_RXC5_REG              DEFINE 0xFFE49E
USB_EPC11_REG             DEFINE 0xFFE4A0
USB_TXD6_REG              DEFINE 0xFFE4A2
USB_TXS6_REG              DEFINE 0xFFE4A4
USB_TXC6_REG              DEFINE 0xFFE4A6
USB_EPC12_REG             DEFINE 0xFFE4A8
USB_RXD6_REG              DEFINE 0xFFE4AA
USB_RXS6_REG              DEFINE 0xFFE4AC
USB_RXC6_REG              DEFINE 0xFFE4AE
USB_EPC13_REG             DEFINE 0xFFE4B0
USB_TXD7_REG              DEFINE 0xFFE4B2
USB_TXS7_REG              DEFINE 0xFFE4B4
USB_TXC7_REG              DEFINE 0xFFE4B6
USB_EPC14_REG             DEFINE 0xFFE4B8
USB_RXD7_REG              DEFINE 0xFFE4BA
USB_RXS7_REG              DEFINE 0xFFE4BC
USB_RXC7_REG              DEFINE 0xFFE4BE
USB_EPC15_REG             DEFINE 0xFFE4C0
USB_TXD8_REG              DEFINE 0xFFE4C2
USB_TXS8_REG              DEFINE 0xFFE4C4
USB_TXC8_REG              DEFINE 0xFFE4C6
USB_EPC16_REG             DEFINE 0xFFE4C8
USB_RXD8_REG              DEFINE 0xFFE4CA
USB_RXS8_REG              DEFINE 0xFFE4CC
USB_RXC8_REG              DEFINE 0xFFE4CE

/*-------------------------------------------------------------------------
 *   Version
 *-------------------------------------------------------------------------*/
VERSION_REG0              DEFINE 0xFFFFFA
VERSION_REG1              DEFINE 0xFFFFFB
VERSION_REG2              DEFINE 0xFFFFFC
VERSION_REG3              DEFINE 0xFFFFFD
VERSION_REG4              DEFINE 0xFFFFFE
VERSION_REG5              DEFINE 0xFFFFFF


#endif /* __IAR_SYSTEMS_ASM__*/

/*
        Interrupt Vectors
        For Trap vectors, see intrinsics.h
*/
#define NMI_INT      0x01  /* Vector 01                                         */
#define SVC_TRAP     0x05  /* Vector 05                                         */
#define DVZ_TRAP     0x06  /* Vector 06                                         */
#define FLG_TRAP     0x07  /* Vector 07                                         */
#define BPT_TRAP     0x08  /* Vector 08                                         */
#define TRC_TRAP     0x09  /* Vector 09                                         */
#define UND_TRAP     0x0A  /* Vector 10                                         */
#define DBG_TRAP     0x0E  /* Vector 14                                         */
#define ISE_INT      0x0F  /* Vector 15                                         */
#define ACCESS_INT   0x10  /* Vector 16                                         */
#define KEYB_INT     0x11  /* Vector 17                                         */
#define DMA1_INT     0x12  /* Vector 18                                         */
#define USB_INT      0x13  /* Vector 19                                         */
#define UART_RI_INT  0x14  /* Vector 20                                         */
#define UART_TI_INT  0x15  /* Vector 21                                         */
#define ADC_INT      0x16  /* Vector 22                                         */
#define SW_INT       0x17  /* Vector 23                                         */
#define TIM1_INT     0x18  /* Vector 24                                         */
#define CLK100_INT   0x19  /* Vector 25                                         */
#define DIP_INT      0x1A  /* Vector 26                                         */
#define DSP_INT      0x1B  /* Vector 27                                         */



#endif


