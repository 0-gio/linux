
/**************************************************
 *
 * Declarations of Peripheral I/O registers, I/O register bits, and
 * Interrupt/Exeption vectors for National Semiconductor CR16C
 * derivative SC1443x. Information is based on the SC1443x Architecture
 * Specification V0.54.
 *
 * This header file can be used by both the CR16C assembler, ACR16C,
 * and the CR16C C/C++ compiler, ICCCR16C.
 *
 * Copyright 2001 - 2004 IAR Systems. All rights reserved.
 *
 * $Revision: 1.1 
 **************************************************/

#ifndef __IOSC1443x_H
#define __IOSC1443x_H


#if (((__TID__ >> 8) & 0x7F) != 0x2d)     /* 0x2d = 45 dec */
#error IOSC1443x.H file for use with ICCCR16C/ACR16C only
#endif
 

#ifdef __IAR_SYSTEMS_ICC__
#pragma language=extended

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short P0_ENV_REG;
  struct
  {
    unsigned short BOOT          : 1;  
    unsigned short ENV_REG1_1    : 1;  
    unsigned short ENV_SDI       : 1;  
    unsigned short ENV_REG_7_3   : 5;  
  } P0_ENV_REG_bit;
} @ 0xFFE000;
  
 __no_init volatile unsigned short P0_TEST_CTRL_REG @ 0xFFE002;  
  
 __no_init volatile unsigned short P0_TEST_CTRL2_REG @ 0xFFE004;  
  
 

__no_init volatile union
{
  unsigned short BANDGAP_REG;
  struct
  {
    unsigned short BANDGAP       : 4;  
    unsigned short BG_VOLT       : 2;  
    unsigned short BG_CUR        : 3;  
  } BANDGAP_REG_bit;
} @ 0xFFE010;
  
 

__no_init volatile union
{
  unsigned short BAT_CTRL_REG;
  struct
  {
    unsigned short REG_ON        : 1;  
    unsigned short LD01_ON       : 1;  
    unsigned short DC_VOUT       : 2;  
    unsigned short LPM           : 1;  
    unsigned short CHARGE_STOP   : 2;  
    unsigned short POW_CLK_SEL   : 3;  
    unsigned short               : 1;  
    unsigned short DC_ON         : 1;  
    unsigned short LDO1_LEVEL    : 1;  
  } BAT_CTRL_REG_bit;
} @ 0xFFE012;
  
 

__no_init volatile union
{
  unsigned short LED_CTRL_REG;
  struct
  {
    unsigned short LED3_MODE     : 2;  
    unsigned short LED2_MODE     : 2;  
    unsigned short LED1_MODE     : 2;  
    unsigned short LEDBIAS_SEL   : 2;  
  } LED_CTRL_REG_bit;
} @ 0xFFE014;
  
 

__no_init volatile union
{
  unsigned short P0_IN_OUT_DATA_REG;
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
  } P0_IN_OUT_DATA_REG_bit;
} @ 0xFFE020;
  
 

__no_init volatile union
{
  unsigned short P0_SET_OUTPUT_DATA_REG;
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
  } P0_SET_OUTPUT_DATA_REG_bit;
} @ 0xFFE022;
  
 

__no_init volatile union
{
  unsigned short P0_RESET_OUTPUT_DATA_REG;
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
  } P0_RESET_OUTPUT_DATA_REG_bit;
} @ 0xFFE024;
  
 

__no_init volatile union
{
  unsigned short P0_DIR_REG;
  struct
  {
    unsigned short P0_0_DIR      : 1;  
    unsigned short P0_1_DIR      : 1;  
    unsigned short P0_2_DIR      : 1;  
    unsigned short P0_3_DIR      : 1;  
    unsigned short P0_4_DIR      : 1;  
    unsigned short P0_5_DIR      : 1;  
    unsigned short P0_6_DIR      : 1;  
    unsigned short P0_7_DIR      : 1;  
  } P0_DIR_REG_bit;
} @ 0xFFE026;
  
 

__no_init volatile union
{
  unsigned short P0_MODE_REG;
  struct
  {
    unsigned short P0_0_MODE     : 1;  
    unsigned short P0_34_MODE    : 1;  
    unsigned short P0_5_MODE     : 2;  
    unsigned short P0_6_MODE     : 2;  
  } P0_MODE_REG_bit;
} @ 0xFFE028;
  
 

__no_init volatile union
{
  unsigned short P0_UART_CTRL_REG;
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
  } P0_UART_CTRL_REG_bit;
} @ 0xFFE030;
  
 __no_init volatile unsigned short P0_UART_RX_TX_REG @ 0xFFE032;  
  
 __no_init volatile unsigned short P0_CLEAR_TX_INT_REG @ 0xFFE034;  
  
 __no_init volatile unsigned short P0_CLEAR_RX_INT_REG @ 0xFFE036;  
  
 

__no_init volatile union
{
  unsigned short P0_UART_ERROR_REG;
  struct
  {
    unsigned short PAR_STATUS    : 1;  
    unsigned short DMA_PARITY_ERROR : 1;  
  } P0_UART_ERROR_REG_bit;
} @ 0xFFE038;
  
 

__no_init volatile union
{
  unsigned short P1_IN_OUT_DATA_REG;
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
  } P1_IN_OUT_DATA_REG_bit;
} @ 0xFFE050;
  
 

__no_init volatile union
{
  unsigned short P1_SET_OUTPUT_DATA_REG;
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
  } P1_SET_OUTPUT_DATA_REG_bit;
} @ 0xFFE052;
  
 

__no_init volatile union
{
  unsigned short P1_RESET_OUTPUT_DATA_REG;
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
  } P1_RESET_OUTPUT_DATA_REG_bit;
} @ 0xFFE054;
  
 

__no_init volatile union
{
  unsigned short P1_DIR_REG;
  struct
  {
    unsigned short P1_0_DIR      : 1;  
    unsigned short P1_1_DIR      : 1;  
    unsigned short P1_2_DIR      : 1;  
    unsigned short P1_3_DIR      : 1;  
    unsigned short P1_4_DIR      : 1;  
    unsigned short P1_5_DIR      : 1;  
    unsigned short P1_6_DIR      : 1;  
    unsigned short P1_7_DIR      : 1;  
  } P1_DIR_REG_bit;
} @ 0xFFE056;
  
 

__no_init volatile union
{
  unsigned short P1_MODE_REG;
  struct
  {
    unsigned short P1_0_MODE     : 1;  
    unsigned short P1_1_MODE     : 1;  
    unsigned short P1_2_MODE     : 1;  
    unsigned short P1_3_MODE     : 2;  
    unsigned short P1_4_MODE     : 2;  
    unsigned short P1_5_MODE     : 1;  
  } P1_MODE_REG_bit;
} @ 0xFFE058;
  
 

__no_init volatile union
{
  unsigned short P1_INT_EN_REG;
  struct
  {
    unsigned short P10_INT_EN    : 1;  
    unsigned short P11_INT_EN    : 1;  
    unsigned short P12_INT_EN    : 1;  
    unsigned short P13_INT_EN    : 1;  
    unsigned short P14_INT_EN    : 1;  
    unsigned short P15_INT_EN    : 1;  
    unsigned short P16_INT_EN    : 1;  
    unsigned short P17_INT_EN    : 1;  
    unsigned short P10_CTRL      : 3;  
    unsigned short P12_CTRL      : 3;  
    unsigned short DREQ1_CTRL    : 1;  
  } P1_INT_EN_REG_bit;
} @ 0xFFE060;
  
 

__no_init volatile union
{
  unsigned short P1_DEBOUNCE_REG;
  struct
  {
    unsigned short BOUNCE_2_0    : 3;  
    unsigned short               : 3;  
    unsigned short PON_CTRL      : 1;  
    unsigned short CHARGE_CTRL   : 1;  
  } P1_DEBOUNCE_REG_bit;
} @ 0xFFE062;
  
 

__no_init volatile union
{
  unsigned short P2_IN_OUT_DATA_REG;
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
  } P2_IN_OUT_DATA_REG_bit;
} @ 0xFFE070;
  
 

__no_init volatile union
{
  unsigned short P2_SET_OUTPUT_DATA_REG;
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
  } P2_SET_OUTPUT_DATA_REG_bit;
} @ 0xFFE072;
  
 

__no_init volatile union
{
  unsigned short P2_RESET_OUTPUT_DATA_REG;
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
  } P2_RESET_OUTPUT_DATA_REG_bit;
} @ 0xFFE074;
  
 

__no_init volatile union
{
  unsigned short P2_DIR_REG;
  struct
  {
    unsigned short P2_0_DIR      : 1;  
    unsigned short P2_1_DIR      : 1;  
    unsigned short P2_2_DIR      : 1;  
    unsigned short P2_3_DIR      : 1;  
    unsigned short P2_4_DIR      : 1;  
    unsigned short P2_5_DIR      : 1;  
    unsigned short P2_6_DIR      : 1;  
    unsigned short P2_7_DIR      : 1;  
  } P2_DIR_REG_bit;
} @ 0xFFE076;
  
 

__no_init volatile union
{
  unsigned short P2_MODE_REG;
  struct
  {
    unsigned short P2_0_MODE     : 3;  
    unsigned short P2_1_MODE     : 2;  
    unsigned short P2_2_MODE     : 1;  
    unsigned short P2_45_MODE    : 1;  
  } P2_MODE_REG_bit;
} @ 0xFFE078;
  
 __no_init volatile unsigned short ACCESS1_IN_OUT_REG @ 0xFFE080;  
  
 

__no_init volatile union
{
  unsigned short ACCESS1_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS1_BUS : 1;  
    unsigned short ACKn          : 1;  
    unsigned short SCL_VAL       : 1;  
    unsigned short SDA_VAL       : 1;  
    unsigned short ACCESS1_INT   : 1;  
    unsigned short EN_ACCESS1_INT : 1;  
    unsigned short SCL_OD        : 1;  
    unsigned short SDA_OD        : 1;  
    unsigned short SCK_NUM       : 1;  
    unsigned short SCK_SEL       : 2;  
  } ACCESS1_CTRL_REG_bit;
} @ 0xFFE082;
  
 __no_init volatile unsigned short ACCESS1_CLEAR_INT_REG @ 0xFFE084;  
  
 __no_init volatile unsigned short ACCESS2_IN_OUT_REG @ 0xFFE088;  
  
 

__no_init volatile union
{
  unsigned short ACCESS2_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS2_BUS : 1;  
    unsigned short ACKn          : 1;  
    unsigned short SCL_VAL       : 1;  
    unsigned short SDA_VAL       : 1;  
    unsigned short ACCESS2_INT   : 1;  
    unsigned short EN_ACCESS2_INT : 1;  
    unsigned short SCL_OD        : 1;  
    unsigned short SDA_OD        : 1;  
    unsigned short SCK_NUM       : 1;  
    unsigned short SCK_SEL       : 2;  
  } ACCESS2_CTRL_REG_bit;
} @ 0xFFE08A;
  
 __no_init volatile unsigned short ACCESS2_CLEAR_INT_REG @ 0xFFE08C;  
  
 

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
  } SPI_CTRL_REG_bit;
} @ 0xFFE090;
  
 __no_init volatile unsigned short SPI_RX_TX_REG0 @ 0xFFE092;  
  
 __no_init volatile unsigned short SPI_RX_TX_REG1 @ 0xFFE094;  
  
 __no_init volatile unsigned short SPI_CLEAR_INT_REG @ 0xFFE096;  
  
 

__no_init volatile union
{
  unsigned short P3_IN_OUT_DATA_REG;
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
  } P3_IN_OUT_DATA_REG_bit;
} @ 0xFFE0A0;
  
 

__no_init volatile union
{
  unsigned short P3_SET_OUTPUT_DATA_REG;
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
  } P3_SET_OUTPUT_DATA_REG_bit;
} @ 0xFFE0A2;
  
 

__no_init volatile union
{
  unsigned short P3_RESET_OUTPUT_DATA_REG;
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
  } P3_RESET_OUTPUT_DATA_REG_bit;
} @ 0xFFE0A4;
  
 

__no_init volatile union
{
  unsigned short P3_DIR_REG;
  struct
  {
    unsigned short P3_0_DIR      : 1;  
    unsigned short P3_1_DIR      : 1;  
    unsigned short P3_2_DIR      : 1;  
    unsigned short P3_3_DIR      : 1;  
    unsigned short P3_4_DIR      : 1;  
    unsigned short P3_5_DIR      : 1;  
    unsigned short P3_6_DIR      : 1;  
    unsigned short P3_7_DIR      : 1;  
  } P3_DIR_REG_bit;
} @ 0xFFE0A6;
  
 

__no_init volatile union
{
  unsigned short P3_MODE_REG;
  struct
  {
    unsigned short               : 1;  
    unsigned short P3_1_MODE     : 1;  
    unsigned short P3_2_MODE     : 1;  
    unsigned short P3_3_MODE     : 1;  
    unsigned short P3_4_MODE     : 1;  
    unsigned short P3_5_MODE     : 2;  
    unsigned short P3_6_MODE     : 2;  
  } P3_MODE_REG_bit;
} @ 0xFFE0A8;
  
 

/*-------------------------------------------------------------------------
 *   AD/DA registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short AD_CTRL_REG;
  struct
  {
    unsigned short ADC_START     : 1;  
    unsigned short ADC_AUTO      : 1;  
    unsigned short SCALER_ON     : 1;  
    unsigned short ADC_IN_3_0    : 4;  
    unsigned short ADC_TEST      : 4;  
    unsigned short ADC_INT       : 1;  
    unsigned short ADC_MINT      : 1;  
    unsigned short ADC_VREF      : 1;  
    unsigned short ADC_PR_DIS    : 1;  
  } AD_CTRL_REG_bit;
} @ 0xFFE0B0;
  
 

__no_init volatile union
{
  unsigned short AD_CTRL1_REG;
  struct
  {
    unsigned short ADC_IN_3_0_1  : 4;  
  } AD_CTRL1_REG_bit;
} @ 0xFFE0B2;
  
 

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
} @ 0xFFE0B4;
  
 __no_init volatile unsigned short AD_CLEAR_INT_REG @ 0xFFE0B6;  
  
 __no_init volatile unsigned short ADC_REG @ 0xFFE0B8;  
  
 __no_init volatile unsigned short ADC1_REG @ 0xFFE0BA;  
  
 __no_init volatile unsigned short ADC_2S_REG @ 0xFFE0BC;  
  
 __no_init volatile unsigned short ADC1_2S_REG @ 0xFFE0BE;  
  
 

/*-------------------------------------------------------------------------
 *   Tone registers
 *-------------------------------------------------------------------------*/

 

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
  } TONE_CTRL1_REG_bit;
} @ 0xFFE0C0;
  
 __no_init volatile unsigned short TONE_COUNTER1_REG @ 0xFFE0C2;  
  
 __no_init volatile unsigned short TONE_LATCH1_REG @ 0xFFE0C4;  
  
 __no_init volatile unsigned short TONE_CLEAR_INT1_REG @ 0xFFE0C6 ;  
  
 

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
  } TONE_CTRL2_REG_bit;
} @ 0xFFE0C8;
  
 __no_init volatile unsigned short TONE_COUNTER2_REG @ 0xFFE0CA;  
  
 __no_init volatile unsigned short TONE_LATCH2_REG @ 0xFFE0CC;  
  
 __no_init volatile unsigned short TONE_CLEAR_INT2_REG @ 0xFFE0CE ;  
  
 __no_init volatile unsigned short TIMER0_ON_REG @ 0xFFE0D0;  
  
 __no_init volatile unsigned short TIMER0_RELOAD_M_REG @ 0xFFE0D2;  
  
 __no_init volatile unsigned short TIMER0_RELOAD_N_REG @ 0xFFE0D4;  
  
 __no_init volatile unsigned short TIMER1_RELOAD_M_REG @ 0xFFE0D6;  
  
 __no_init volatile unsigned short TIMER1_RELOAD_N_REG @ 0xFFE0D8;  
  
 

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
  } TIMER_CTRL_REG_bit;
} @ 0xFFE0DA;
  
 __no_init volatile unsigned short WATCHDOG_REG @ 0xFFE0E0;  
  
 

/*-------------------------------------------------------------------------
 *   SBI registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short BAT_STATUS_REG;
  struct
  {
    unsigned short VBAT3_STS     : 1;  
    unsigned short PON_STS       : 1;  
    unsigned short CHARGE_STS    : 1;  
    unsigned short P2_6_STATUS   : 1;  
  } BAT_STATUS_REG_bit;
} @ 0xFFE100;
  
 

__no_init volatile union
{
  unsigned short CLK_DIV_REG;
  struct
  {
    unsigned short CLK_DIV       : 3;  
    unsigned short SCLK_SEL      : 1;  
    unsigned short PTRD          : 1;  
  } CLK_DIV_REG_bit;
} @ 0xFFE102;
  
 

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
} @ 0xFFE104;
  
 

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
  unsigned short ACS3_CTRL_REG;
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
  } ACS3_CTRL_REG_bit;
} @ 0xFFE122;
  
 __no_init volatile unsigned short ACS0_LOW_REG @ 0xFFE116;  
  
 __no_init volatile unsigned short ACS0_HIGH_REG @ 0xFFE118;  
  
 __no_init volatile unsigned short ACS1_LOW_REG @ 0xFFE11A;  
  
 __no_init volatile unsigned short ACS1_HIGH_REG @ 0xFFE11C;  
  
 __no_init volatile unsigned short ACS2_LOW_REG @ 0xFFE11E;  
  
 __no_init volatile unsigned short ACS2_HIGH_REG @ 0xFFE120;  
  
 

__no_init volatile union
{
  unsigned short MEM_CONFIG_REG;
  struct
  {
    unsigned short TOTAL_FLASH_SIZE : 4;  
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
  unsigned short FLASH_CNTR_REG;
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
  } FLASH_CNTR_REG_bit;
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
    unsigned short P1_INT_PEND   : 1;  
    unsigned short CT_CLASSD_INT_PEND : 1;  
    unsigned short UART_R1_INT_PEND : 1;  
    unsigned short UART_T1_INT_PEND : 1;  
    unsigned short SPI_AD_INT_PEND : 1;  
    unsigned short TIM0_INT_PEND : 1;  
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
    unsigned short P1_INT_PEND   : 1;  
    unsigned short CT_CLASSD_INT_PEND : 1;  
    unsigned short UART_RI_INT_PEND : 1;  
    unsigned short UART_TI_INT_PEND : 1;  
    unsigned short SPI_AD_INT_PEND : 1;  
    unsigned short TIM0_INT_PEND : 1;  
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
    unsigned short SPI_AD_INT_PRIO : 3;  
    unsigned short               : 1;  
    unsigned short TIM0_INT_PRIO : 3;  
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
    unsigned short P1_INT_PRIO   : 3;  
    unsigned short               : 1;  
    unsigned short CT_CLASSD_INT_PRIO : 3;  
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
    unsigned short OFFCOM_SG     : 1;  
    unsigned short OFFCOM_ON     : 1;  
    unsigned short DSP_CTRL      : 1;  
    unsigned short MICN_AGND_OUT : 1;  
  } CODEC_MIC_REG_bit;
} @ 0xFFE220;
  
 

__no_init volatile union
{
  unsigned short CODEC_LSR_REG;
  struct
  {
    unsigned short LSRP_MODE     : 2;  
    unsigned short LSRP_PD       : 1;  
    unsigned short LSRN_MODE     : 2;  
    unsigned short LSRN_PD       : 1;  
    unsigned short               : 3;  
    unsigned short LSREN_SE      : 1;  
    unsigned short LSR_GND_PD    : 1;  
    unsigned short LSRATT        : 3;  
  } CODEC_LSR_REG_bit;
} @ 0xFFE222;
  
 

__no_init volatile union
{
  unsigned short CODEC_VREF_REG;
  struct
  {
    unsigned short VREF_PD       : 1;  
    unsigned short VREF_HS_PD    : 1;  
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
  unsigned short CODEC_TONE_REG;
  struct
  {
    unsigned short RNG_CMP_PD    : 1;  
    unsigned short MTR_CMP_PD    : 1;  
    unsigned short MTR_FILT_PD   : 1;  
    unsigned short               : 1;  
    unsigned short MTR_GAIN_PD   : 1;  
    unsigned short MTR_GAIN      : 2;  
    unsigned short MTR_MODE      : 1;  
    unsigned short CID_PD        : 1;  
    unsigned short               : 1;  
    unsigned short PR_DIS        : 1;  
  } CODEC_TONE_REG_bit;
} @ 0xFFE226;
  
 

__no_init volatile union
{
  unsigned short CODEC_ADDA_REG;
  struct
  {
    unsigned short AD_PD         : 1;  
    unsigned short DA_PD         : 1;  
    unsigned short DA_DITH_OFF   : 1;  
    unsigned short               : 2;  
    unsigned short REFINT_PD     : 1;  
    unsigned short BUZATT        : 2;  
    unsigned short BUZMODE       : 1;  
    unsigned short ADDA_COFF     : 1;  
    unsigned short BUZ_OFF_CTRL  : 1;  
    unsigned short CODEC_AUTO_SYNC : 1;  
  } CODEC_ADDA_REG_bit;
} @ 0xFFE228;
  
 __no_init volatile unsigned short CODEC_OFFSET1_ERROR_REG @ 0xFFE22A;  
  
 

__no_init volatile union
{
  unsigned short CODEC_TEST_CTRL_REG;
  struct
  {
    unsigned short TCR           : 8;  
    unsigned short COR_ON        : 1;  
    unsigned short COR_STAT      : 1;  
  } CODEC_TEST_CTRL_REG_bit;
} @ 0xFFE22C;
  
 __no_init volatile unsigned short CODEC_OFFSET2_ERROR_REG @ 0xFFE22E;  
  
 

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
    unsigned short ACH0_PD       : 1;  
    unsigned short ACH1_PD       : 1;  
    unsigned short               : 4;  
    unsigned short CH0_PD        : 1;  
    unsigned short OVERFLOW_PD   : 1;  
    unsigned short ZC2_PD        : 1;  
    unsigned short ZC1_PD        : 1;  
    unsigned short               : 2;  
    unsigned short ADPCM_PD      : 1;  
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
  
 __no_init volatile unsigned short PCM0_IN_OUT_REG @ 0xFFE24C;  
  
 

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
 *   ClassD registers
 *-------------------------------------------------------------------------*/

 

__no_init volatile union
{
  unsigned short CLASSD_CTRL_REG;
  struct
  {
    unsigned short CLASSD_PD     : 1;  
    unsigned short CLASSD_F      : 2;  
    unsigned short CLASSD_VOUT   : 1;  
    unsigned short CLASSD_CLIP   : 3;  
    unsigned short CLASSD_INT_BIT : 1;  
    unsigned short CLASSD_DITH_D : 2;  
    unsigned short CLASSD_DITH_A : 2;  
    unsigned short CLASSD_MODE   : 1;  
    unsigned short CLASSD_MINT   : 1;  
  } CLASSD_CTRL_REG_bit;
} @ 0xFFE270;
  
 __no_init volatile unsigned short CLASSD_CLEAR_INT_REG @ 0xFFE272;  
  
 

__no_init volatile union
{
  unsigned short CLASSD_BUZZER_REG;
  struct
  {
    unsigned short CLASSD_BUZ_GAIN : 4;  
    unsigned short CLASSD_BUZ_MODE : 1;  
  } CLASSD_BUZZER_REG_bit;
} @ 0xFFE274;
  
 

__no_init volatile union
{
  unsigned short CLASSD_TEST_REG;
  struct
  {
    unsigned short CLASSD_SWITCH : 1;  
    unsigned short CLASSD_RST_D  : 1;  
    unsigned short CLASSD_RST_A  : 1;  
    unsigned short CLASSD_VISIBLE : 1;  
    unsigned short CLASSD_FORCE  : 1;  
  } CLASSD_TEST_REG_bit;
} @ 0xFFE276;
  
 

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
    unsigned short PD1_INT       : 1;  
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
    unsigned short PD1_INT       : 1;  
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
  
 __no_init volatile unsigned short DIP_CTRL2_REG @ 0xFFE30E;  
  
 

__no_init volatile union
{
  unsigned short BMC_CTRL_REG;
  struct
  {
    unsigned short               : 4;  
    unsigned short GAUSS_REF     : 1;  
    unsigned short RSSI_RANGE    : 1;  
    unsigned short RSSI_TDO      : 1;  
    unsigned short RDI_DIVN      : 1;  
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
    unsigned short FIFO_PTR      : 4;  
    unsigned short               : 4;  
    unsigned short DIFFENC_EN    : 1;  
    unsigned short               : 1;  
    unsigned short DIFENC_INI    : 1;  
    unsigned short SCRAMBLE_MODE : 1;  
    unsigned short RDI_DIG       : 1;  
    unsigned short BCNT_INH      : 1;  
    unsigned short RDI_HIZ       : 1;  
  } BMC_CTRL2_REG_bit;
} @ 0xFFE382;
  
 __no_init volatile unsigned short BMC_TX_SFIELDL_REG @ 0xFFE384;  
  
 __no_init volatile unsigned short BMC_TX_SFIELDH_REG @ 0xFFE386;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDL_REG @ 0xFFE388;  
  
 __no_init volatile unsigned short BMC_RX_SFIELDH_REG @ 0xFFE38A;  
  
 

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
    unsigned short               : 2;  
    unsigned short RFCLK_MODE0   : 1;  
    unsigned short RFCLK_MODE1   : 1;  
    unsigned short RFCLK_MODE2   : 1;  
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
    unsigned short               : 1;  
    unsigned short CODEC_CLK_SEL : 1;  
  } CODEC_DIV_REG_bit;
} @ 0xFFE328;
  
 

/*-------------------------------------------------------------------------
 *   Version
 *-------------------------------------------------------------------------*/

 __no_init volatile unsigned char VERSION_REG0 @ 0xFFFFFA;  
  
 __no_init volatile unsigned char VERSION_REG1 @ 0xFFFFFB;  
  
 __no_init volatile unsigned char VERSION_REG2 @ 0xFFFFFC;  
  
 __no_init volatile unsigned char VERSION_REG3 @ 0xFFFFFD;  
  
 __no_init volatile unsigned char VERSION_REG4 @ 0xFFFFFE;  
  
 __no_init volatile unsigned char VERSION_REG5 @ 0xFFFFFF;  
  
 


#pragma language=default
#endif  /* __IAR_SYSTEMS_ICC__  */
#ifdef __IAR_SYSTEMS_ASM__

/*-------------------------------------------------------------------------
 *   Port registers
 *-------------------------------------------------------------------------*/
P0_ENV_REG                DEFINE 0xFFE000
P0_TEST_CTRL_REG          DEFINE 0xFFE002
P0_TEST_CTRL2_REG         DEFINE 0xFFE004
BANDGAP_REG               DEFINE 0xFFE010
BAT_CTRL_REG              DEFINE 0xFFE012
LED_CTRL_REG              DEFINE 0xFFE014
P0_IN_OUT_DATA_REG        DEFINE 0xFFE020
P0_SET_OUTPUT_DATA_REG    DEFINE 0xFFE022
P0_RESET_OUTPUT_DATA_REG  DEFINE 0xFFE024
P0_DIR_REG                DEFINE 0xFFE026
P0_MODE_REG               DEFINE 0xFFE028
P0_UART_CTRL_REG          DEFINE 0xFFE030
P0_UART_RX_TX_REG         DEFINE 0xFFE032
P0_CLEAR_TX_INT_REG       DEFINE 0xFFE034
P0_CLEAR_RX_INT_REG       DEFINE 0xFFE036
P0_UART_ERROR_REG         DEFINE 0xFFE038
P1_IN_OUT_DATA_REG        DEFINE 0xFFE050
P1_SET_OUTPUT_DATA_REG    DEFINE 0xFFE052
P1_RESET_OUTPUT_DATA_REG  DEFINE 0xFFE054
P1_DIR_REG                DEFINE 0xFFE056
P1_MODE_REG               DEFINE 0xFFE058
P1_INT_EN_REG             DEFINE 0xFFE060
P1_DEBOUNCE_REG           DEFINE 0xFFE062
P2_IN_OUT_DATA_REG        DEFINE 0xFFE070
P2_SET_OUTPUT_DATA_REG    DEFINE 0xFFE072
P2_RESET_OUTPUT_DATA_REG  DEFINE 0xFFE074
P2_DIR_REG                DEFINE 0xFFE076
P2_MODE_REG               DEFINE 0xFFE078
ACCESS1_IN_OUT_REG        DEFINE 0xFFE080
ACCESS1_CTRL_REG          DEFINE 0xFFE082
ACCESS1_CLEAR_INT_REG     DEFINE 0xFFE084
ACCESS2_IN_OUT_REG        DEFINE 0xFFE088
ACCESS2_CTRL_REG          DEFINE 0xFFE08A
ACCESS2_CLEAR_INT_REG     DEFINE 0xFFE08C
SPI_CTRL_REG              DEFINE 0xFFE090
SPI_RX_TX_REG0            DEFINE 0xFFE092
SPI_RX_TX_REG1            DEFINE 0xFFE094
SPI_CLEAR_INT_REG         DEFINE 0xFFE096
P3_IN_OUT_DATA_REG        DEFINE 0xFFE0A0
P3_SET_OUTPUT_DATA_REG    DEFINE 0xFFE0A2
P3_RESET_OUTPUT_DATA_REG  DEFINE 0xFFE0A4
P3_DIR_REG                DEFINE 0xFFE0A6
P3_MODE_REG               DEFINE 0xFFE0A8

/*-------------------------------------------------------------------------
 *   AD/DA registers
 *-------------------------------------------------------------------------*/
AD_CTRL_REG               DEFINE 0xFFE0B0
AD_CTRL1_REG              DEFINE 0xFFE0B2
FREQ_TRIM_REG             DEFINE 0xFFE0B4
AD_CLEAR_INT_REG          DEFINE 0xFFE0B6
ADC_REG                   DEFINE 0xFFE0B8
ADC1_REG                  DEFINE 0xFFE0BA
ADC_2S_REG                DEFINE 0xFFE0BC
ADC1_2S_REG               DEFINE 0xFFE0BE

/*-------------------------------------------------------------------------
 *   Tone registers
 *-------------------------------------------------------------------------*/
TONE_CTRL1_REG            DEFINE 0xFFE0C0
TONE_COUNTER1_REG         DEFINE 0xFFE0C2
TONE_LATCH1_REG           DEFINE 0xFFE0C4
TONE_CLEAR_INT1_REG       DEFINE 0xFFE0C6 
TONE_CTRL2_REG            DEFINE 0xFFE0C8
TONE_COUNTER2_REG         DEFINE 0xFFE0CA
TONE_LATCH2_REG           DEFINE 0xFFE0CC
TONE_CLEAR_INT2_REG       DEFINE 0xFFE0CE 
TIMER0_ON_REG             DEFINE 0xFFE0D0
TIMER0_RELOAD_M_REG       DEFINE 0xFFE0D2
TIMER0_RELOAD_N_REG       DEFINE 0xFFE0D4
TIMER1_RELOAD_M_REG       DEFINE 0xFFE0D6
TIMER1_RELOAD_N_REG       DEFINE 0xFFE0D8
TIMER_CTRL_REG            DEFINE 0xFFE0DA
WATCHDOG_REG              DEFINE 0xFFE0E0

/*-------------------------------------------------------------------------
 *   SBI registers
 *-------------------------------------------------------------------------*/
BAT_STATUS_REG            DEFINE 0xFFE100
CLK_DIV_REG               DEFINE 0xFFE102
SET_FREEZE_REG            DEFINE 0xFFE104
RESET_FREEZE_REG          DEFINE 0xFFE106
DEBUG_REG                 DEFINE 0xFFE108
ACS0_CTRL_REG             DEFINE 0xFFE110
ACS1_CTRL_REG             DEFINE 0xFFE112
ACS2_CTRL_REG             DEFINE 0xFFE114
ACS3_CTRL_REG             DEFINE 0xFFE122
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
FLASH_CNTR_REG            DEFINE 0xFFE130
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
CODEC_TONE_REG            DEFINE 0xFFE226
CODEC_ADDA_REG            DEFINE 0xFFE228
CODEC_OFFSET1_ERROR_REG   DEFINE 0xFFE22A
CODEC_TEST_CTRL_REG       DEFINE 0xFFE22C
CODEC_OFFSET2_ERROR_REG   DEFINE 0xFFE22E

/*-------------------------------------------------------------------------
 *   GenDSP registers
 *-------------------------------------------------------------------------*/
DSP_CTRL_REG              DEFINE 0xFFE240
DSP_STATUS_REG            DEFINE 0xFFE242
DSP_INT_MASK_REG          DEFINE 0xFFE244
DSP_MAIN_CNT_REG          DEFINE 0xFFE246
PCM0_IN_OUT_REG           DEFINE 0xFFE24C
DSP_ADDR_REG              DEFINE 0xFFE258
DSP_CTRL2_REG             DEFINE 0xFFE25C
DSP_SCP_REG               DEFINE 0xFFE25E

/*-------------------------------------------------------------------------
 *   ClassD registers
 *-------------------------------------------------------------------------*/
CLASSD_CTRL_REG           DEFINE 0xFFE270
CLASSD_CLEAR_INT_REG      DEFINE 0xFFE272
CLASSD_BUZZER_REG         DEFINE 0xFFE274
CLASSD_TEST_REG           DEFINE 0xFFE276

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
BMC_CTRL_REG              DEFINE 0xFFE380
BMC_CTRL2_REG             DEFINE 0xFFE382
BMC_TX_SFIELDL_REG        DEFINE 0xFFE384
BMC_TX_SFIELDH_REG        DEFINE 0xFFE386
BMC_RX_SFIELDL_REG        DEFINE 0xFFE388
BMC_RX_SFIELDH_REG        DEFINE 0xFFE38A

/*-------------------------------------------------------------------------
 *   Clock divider registers
 *-------------------------------------------------------------------------*/
TIM_CTRL_REG              DEFINE 0xFFE320
CLK_CTRL_REG              DEFINE 0xFFE322
PLL_DIV_REG               DEFINE 0xFFE324
PER_DIV_REG               DEFINE 0xFFE326
CODEC_DIV_REG             DEFINE 0xFFE328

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
#define ISE_INT      0x09  /* Vector 15                                         */
#define ACCESS_INT   0x10  /* Vector 16                                         */
#define KEYB_INT     0x11  /* Vector 17                                         */
#define P1_INT       0x12  /* Vector 18                                         */
#define CT_INT       0x13  /* Vector 19                                         */
#define UART_RI_INT  0x14  /* Vector 20                                         */
#define UART_TI_INT  0x15  /* Vector 21                                         */
#define SPI_AD_INT   0x16  /* Vector 22                                         */
#define TIM0_INT     0x17  /* Vector 23                                         */
#define TIM1_INT     0x18  /* Vector 24                                         */
#define CLK100_INT   0x19  /* Vector 25                                         */
#define DIP_INT      0x1A  /* Vector 26                                         */
#define DSP_INT      0x1B  /* Vector 27                                         */



#endif


