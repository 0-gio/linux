/****************************************************************************
*  Program/file: MAP_430.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer:
*  MODULE: PORT
*  CONTROLLING DOCUMENT: SC14430 Data Sheet
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION:
*   SC14430 Register Definitions and Bit manipulation macros.
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   jbl  $
$Date:   27 Jul 2006 09:41:46  $
$Revision:   1.23  $
$Modtime:   27 Jul 2006 09:41:40  $

*/

#ifndef MAP_434_H
#define MAP_434_H
/****************************************************************************
*                               Include files
****************************************************************************/

#ifdef WIN32_BMC_SIM
   #include <win32sim\bmcsim\bmcsim.h>
#endif
#ifndef PCCOMPILE
  #include <Intrins.h>
#endif

/****************************************************************************
*                              Macro definitions
****************************************************************************/

#if !defined SC14434 
 #error This file is for 434 only!
#endif

#if defined(PCCOMPILE)||defined(DEPLIST)
  #define CR16_NOP()   
#else
  #define CR16_NOP()   __no_operation()
#endif

/****************************************************************************
*                              Register bit macros
****************************************************************************/
#ifndef BIT0
   #define BIT0       0x0001
   #define BIT1       0x0002
   #define BIT2       0x0004
   #define BIT3       0x0008
   #define BIT4       0x0010
   #define BIT5       0x0020
   #define BIT6       0x0040
   #define BIT7       0x0080
   #define BIT8       0x0100
   #define BIT9       0x0200
   #define BIT10      0x0400
   #define BIT11      0x0800
   #define BIT12      0x1000
   #define BIT13      0x2000
   #define BIT14      0x4000
   #define BIT15      0x8000
#endif

/*
#define CLK_DIV_0                0x00
#define CLK_DIV_1                0x10
#define CLK_DIV_2                0x20
#define CLK_DIV_3                0x30
#define CLK_DIV_4                0x40
#define CLK_DIV_5                0x50
#define CLK_DIV_6                0x60
#define CLK_DIV_7                0x70
#define CLK_DIV_8                0x80
#define CLK_DIV_9                0x90
#define CLK_DIV_10               0xA0
#define CLK_DIV_11               0xB0
#define CLK_DIV_12               0xC0
#define CLK_DIV_13               0xD0
#define CLK_DIV_14               0xE0
#define CLK_DIV_15               0xF0
*/

/* Reset interrupt pending REGister address 0xffe202 */
#define CLR_ACCESS_INT_PENDING      0x0001
#define CLR_KEYB_INT_PENDING        0x0002
#define CLR_P10_INT_PENDING         0x0004
#define CLR_CT_INT_PENDING         0x0008
#define CLR_CT_CLASSD_INT_PENDING   0x0008
#define CLR_UART_RX_INT_PENDING     0x0010
#define CLR_UART_TI_INT_PENDING     0x0020
#define CLR_SPI_AD_INT_PENDING      0x0040
#define CLR_TIM0_INT_PENDING        0x0080
#define CLR_TIM1_INT_PENDING        0x0100
#define CLR_CLK100_INT_PENDING      0x0200
#define CLR_DIP_INT_PENDING         0x0400
#define CLR_DSP_INT_PENDING         0x0800

/* Reset all interrupts */
#define RESET_ALL_PENDING        0xFFFF

// RESET_INT_PEND_REG:
#define ACCESS_INT_PEND                BIT0
#define KEYB_INT_PEND                  BIT1
#define P10_INT_PEND                   BIT2
#define CT_CLASSD_INT_PEND             BIT3
#define UART_RX_INT_PEND               BIT4
#define UART_TI_INT_PEND               BIT5
#define SPI_AD_INT_PEND                BIT6
#define TIM0_INT_PEND                  BIT7
#define TIM1_INT_PEND                  BIT8
#define CLK100_INT_PEND                BIT9
#define DIP_INT_PEND                   BIT10
#define DSP_INT_PEND                   BIT11


// P0_UART_CTRL_REG:
#define UART_REN                       BIT0
#define UART_TEN                       BIT1
#define UART_RX_ENABLE                 BIT0
#define UART_TX_ENABLE                 BIT1
#define BAUDRATE_9600                  0x00
#define BAUDRATE_19200                 BIT2
#define BAUDRATE_57600                 BIT3
#define BAUDRATE_115200                (BIT2|BIT3)
#define UART_9600BAUD                  0x00
#define UART_19200BAUD                 BIT2
#define UART_57600BAUD                 BIT3
#define UART_115200BAUD                (BIT2|BIT3)
#define UART_TI                        BIT5
#define UART_RI                        BIT6
#define UART_TX_INTERRUPT              BIT5
#define UART_RX_INTERRUPT              BIT6
#define UART_10125_EVEN_PAR        BIT7
#define UART_IRDA_EN                   BIT8
#define UART_INV_URX           BIT9
#define UART_INV_UTX           BIT10

#define P0_UART_TX_REG P0_UART_RX_TX_REG
#define P0_UART_RX_REG P0_UART_RX_TX_REG

// P0_UART_ERROR_REG
#define DMA_PARITY_ERROR         BIT1
#define PAR_STATUS                     BIT0

// P0_ENV_REG
#define P0_ENV_BOOT                    BIT0
#define P0_ENV_REG_1                   BIT1
#define P0_ENV_SDI                     BIT2
#define P0_ENV_REG_3                   BIT3
#define P0_ENV_REG_4                   BIT4
#define P0_ENV_REG_5                   BIT5
#define P0_ENV_REG_6                   BIT6
#define P0_ENV_REG_7                   BIT7

// SPI_CTRL_REG
#define SPI_MINT                       BIT14    
#define SPI_INT_BIT                    BIT13
#define SPI_DI                         BIT12
#define SPI_TXH                        BIT11
#define SPI_FORCE_DO                   BIT10
#define SPI_RST                        BIT9    
#define SPI_RESERVED                   (BIT8|BIT7)
#define SPI_LONG                       BIT8
#define SPI_WORD                       BIT7
#define SPI_BYTE                       0X00
#define SPI_SMN                        BIT6
#define SPI_DO                         BIT5
#define SPI_CLK_1152                   (BIT4|BIT3)
#define SPI_CLK_5184                   BIT4
#define SPI_CLK_2592                   BIT3
#define SPI_CLK_1296                   0X00
#define SPI_POL                        BIT2
#define SPI_PHA                        BIT1
#define SPI_ON                         BIT0

#define SPI_EN        (0x0010) //SPIDO on P0[6], (SPIDI always input on P0[7])

//BAT_CTRL_REG
#define REG_ON                         BIT0
#define LDO1_ON                        BIT1
#define DC_VOUT_33                     (BIT2|BIT3)
#define DC_VOUT_30                     BIT3
#define DC_VOUT_27                     BIT2
#define DC_VOUT_25                     0X00
#define LPM                            BIT4
#define CHARGE_STOP_BIT0               BIT5       // See  SC14430_v120.pdf Table 175: Overvoltage protection P2[6]/stop-charge
#define CHARGE_STOP_BIT1               BIT6
#define POW_CLK_SEL_115_2              (~(BIT7|BIT8|BIT9)) 
#define POW_CLK_SEL_230_4              BIT7
#define POW_CLK_SEL_384                BIT8
#define POW_CLK_SEL_576                (BIT7|BIT8)
#define POW_CLK_SEL_1152               BIT9
#define DC_V_CTRL                      BIT10
#define DC_ON                          BIT11
#define LDO1_LEVEL                     BIT12

//BAT_STATUS_REG
#define VBAT3_STS                      BIT0
#define PON_STS                        BIT1
#define CHARGE_STS                     BIT2
#define P2_6_STATUS                    BIT3


// P0_MODE_REG
#define P0_0_MODE                      (BIT0|BIT1)
#define UTX_EN                         (BIT0|BIT1)
#define P0_34_MODE                     (BIT2|BIT3)
#define P0_5_MODE                      BIT4
#define P0_6_MODE                      BIT5

// P0_MODE_REG (only PCM bit-defines tested!)
#define P0_MODE_6_MODE                 (BIT5|BIT4)
  #define P0_MODE_6_P06         0
  #define P0_MODE_6_MODE_SPIDO  (0|BIT4)
  #define P0_MODE_6_MODE_PCMDO  (BIT5|0)
#define P0_MODE_5_MODE                 (BIT3|BIT2)
  #define P0_MODE_5_P05         0
  #define P0_MODE_5_MODE_SPICLK (0|BIT2)
  #define P0_MODE_5_MODE_PCMCLK (BIT3|0)
#define P0_MODE_34_MODE                BIT1
  #define P0_MODE_P03_P04       0
  #define P0_MODE_34_SDA2_SCL2  BIT1 
#define P0_MODE_0_MODE                 BIT0
  #define P0_MODE_0_P00         0
  #define P0_MODE_0_MODE_UTX    BIT0

/* 428:
#define P0_MODE_UTX_EN                 BIT0
#define P0_MODE_PCM_FSC1_EN            BIT3
#define P0_MODE_PCM_FSC0_EN            BIT4
#define P0_MODE_PCM_CLK_EN             BIT5
#define P0_MODE_PCM_DOUT_EN            BIT6
#define P0_MODE_PCM_DIDO               BIT8
  #define P0_MODE_PCM_DIDO_NORMAL  0
  #define P0_MODE_PCM_DIDO_REVERSE BIT8
*/

#define P1_0_MODE                      BIT0
#define P1_1_MODE                      BIT1
#define P1_2_MODE                      BIT2
#define P1_3_MODE                      (BIT3|BIT4)
#define P1_4_MODE                      (BIT5|BIT6)
#define P1_5_MODE                      BIT7


// P1_MODE_REG (only PCM bit-defines tested!)
#define P1_MODE_5_MODE                 (BIT7)
  #define P1_MODE_5_P15         0
  #define P1_MODE_5_HOLDACK     BIT7
#define P1_MODE_4_MODE                 (BIT6|BIT5)
  #define P1_MODE_4_P14         0
  #define P1_MODE_4_P14_R250    (0|BIT5)
#define P1_MODE_0_MODE                 (BIT0)
  #define P0_MODE_0_P10         0
  #define P0_MODE_0_PCM_FSC     BIT0
#define P1_MODE_2_ACS1          BIT2
#define ACS1_EN                 P1_MODE_2_ACS1


/* 428:
#define DACK0_EN                   BIT0
#define ACS1_EN              BIT1
#define DACK1_EN             BIT2
#define ACS2_EN              BIT3
#define HOLD_EN              BIT4
#define HACK_EN              BIT5
//#define HOLDACK
//#define HOLDACK                        BIT1
//#define SPIEN                          BIT2
//#define READY                          BIT3
*/

// P1_INT_EN_REG:
#define P10_INT_EN                     BIT0     // If keyborad interrupt
#define P11_INT_EN                     BIT1
#define P12_INT_EN                     BIT2
#define P13_INT_EN                     BIT3
#define P14_INT_EN                     BIT4
#define P15_INT_EN                     BIT5
#define P16_INT_EN                     BIT6
#define P17_INT_EN                     BIT7
#define P10_NEG_LEVEL_DREQ0            BIT8
#define P10_NEG_LEVEL_EDGE         BIT8   // If set then negative edge or level
#define P10_EDGE_SENSITIVE         BIT9
#define P10_TO_P10_ISR_INT_EN        BIT10  // If P10 interrupt is to special P10_ISR
#define P12_NEG_LEVEL_DREQ0            BIT11
#define P12_NEG_LEVEL_EDGE         BIT11  // If set then negative edge or level
#define P12_EDGE_SENSITIVE         BIT12
#define P12_TO_P12_ISR_INT_EN        BIT13  // If P12 interrupt is to special P12_ISR (Keyborad ISR)
#define DREQ1_CTRL                   (BIT14|BIT15)


// P2_MODE_REG:
#define P2_1_TIM2_MODE        BIT0
#define P2_45_MODE            BIT6
#define P2_2_MODE             BIT5
#define P2_1_MODE             (BIT3|BIT4)
#define P2_0_MODE             (BIT0|BIT1|BIT2)
// Modes
#define P2_1_LED2_MODE        BIT3
#define P2_1_ECZ_MODE         BIT4
#define P2_1_TIM_MODE         (BIT3|BIT4)

#define P2_0_LED1_MODE        BIT0
#define P2_0_ECZ_MODE         BIT1
#define P2_0_PWM_NORMAL_MODE  (BIT0|BIT1)
#define P2_0_PWM_CHOP_MODE    BIT2

// LED_CTRL
#define LED_CTRL_LEDBIAS_SEL  (BIT6|BIT7)
#define LED_CTRL_LED1_MODE    (BIT4|BIT5)
#define LED_CTRL_LED2_MODE    (BIT2|BIT3)
#define LED_CTRL_LED3_MODE    (BIT0|BIT1)
// Modes

// LED_BIAS
#define LED_CTRL_LEDBIAS_OFF  0
#define LED_CTRL_LEDBIAS_INT  BIT7
#define LED_CTRL_LEDBIAS_EXT  (BIT6|BIT7)
// LED1
#define  LED_CTRL_LED1_OFF    0
#define  LED_CTRL_LED1_2MA    BIT4
#define  LED_CTRL_LED1_4MA    BIT5
#define  LED_CTRL_LED1_8MA    (BIT4|BIT5)
// LED 2
#define  LED_CTRL_LED2_OFF    0
#define  LED_CTRL_LED2_2MA    BIT2
#define  LED_CTRL_LED2_4MA    BIT3
#define  LED_CTRL_LED2_8MA    (BIT2|BIT3)
// LED 3
#define  LED_CTRL_LED3_OFF    0
#define  LED_CTRL_LED3_2MA    BIT0
#define  LED_CTRL_LED3_4MA    BIT1
#define  LED_CTRL_LED3_8MA    (BIT1|BIT2)

  



// TIMER_CTRL_REG:
#define TIM0_CTRL                      BIT0
#define TIM1_CTRL                      BIT1
#define TIMER0_RUN                     TIM0_CTRL
#define TIMER1_RUN                     TIM1_CTRL
#define CLK_CTRL0                      BIT2   // Clk src = 115.2 kHz else 1.152 MHz
#define CLK_CTRL1                      BIT3   // Clk src = 115.2 kHz else 1.152 MHz



// CLK_DIV_REG:
/* Clock divide ratio */
#define CLK_DIV_RATIO_1          0x01
#define CLK_DIV_RATIO_2          0x02
#define CLK_DIV_RATIO_3          0x03
#define CLK_DIV_RATIO_4          0x04
#define CLK_DIV_RATIO_5          0x05
#define CLK_DIV_RATIO_6          0x06
#define CLK_DIV_RATIO_7          0x07
#define CLK_DIV_RATIO_8          0x00

#define CLK_DIV_RATIO            (BIT0|BIT1|BIT2)
#define CLK_DIV_SCLK_SEL         BIT3         
#define CLK_DIV_PTRD             BIT4


//MEM_CONFIG_REG
//#define DATA_FLASH_ENABLE        BIT4
//#define PULL_DOWN_AD0_DISABLE    BIT10


//FLASH_CTRL_REG
//#define PARM_FLASH_RDY           BIT12
//#define PARM_FLASH_MODE          BIT13




// DEBUG_REG:
#define SW_RESET                    BIT7
#define CLK100_SRC                  BIT3
#define ENV_B1                      BIT4

//--------------------------------------------------------------------
// DIP REGISTERS
//--------------------------------------------------------------------

// DIP_CTRL_REG:
#define BMCRESET     BIT7   //BMC control pattern to reset
#define BMCCLOCKPRC  BIT6   //BMC control pattern to select clock prescaler


// TIM_CTRL_REG
#define TIM_CTRL_SYSPLUS        BIT3
#define TIM_CTRL_DBUF           BIT2
#define TIM_CTRL_SYSMODE        (BIT1|BIT0)
#define TIM_CTRL_SYSMODE_DECT   0

//--------------------------------------------------------------------
// ADC/DAC REGISTERS
//--------------------------------------------------------------------

// AD_CTRL_REG:
#define ADC_START                      BIT0
#define ADC_AUTO                       BIT1
#define ADC0_SCALER_EN                 BIT2
#define ADC_SEL0                       0x00
#define ADC_SEL1                       BIT3
#define ADC_SEL2                       BIT4
#define ADC_SEL_DAC                    (BIT3|BIT4|BIT5)
#define ADC0                           0x00   // used in AdCtrlRegType
#define ADC1                           BIT3   // used in AdCtrlRegType
#define ADC2                           BIT4   // used in AdCtrlRegType
#define ADC_INT                        BIT11
#define ADC_MINT                       BIT12
#define ADC_VREF                       BIT13
#define ADC_PR_DIS                     BIT14


// AD_CTRL_reg:
typedef struct
{
   bitfield    AdcStart : 1;
   bitfield    AdcAuto  : 1;
   bitfield    ScalerOn : 1;
   bitfield    AdcSel   : 4;
   bitfield    Internal : 4;
   bitfield    AdcInt   : 1;
   bitfield    AdcMint  : 1;
   bitfield    AdcVref  : 1;
   bitfield    AdcPrDis : 1;
   bitfield             : 1;
}  AdCtrlRegType;

//--------------------------------------------------------------------
// TONE REGISTERS
//--------------------------------------------------------------------

/* TONE_CTRLn_REQ */
// 9
#define MCT_INT                     BIT9
// 8
#define CT_INT                      BIT8
// 7-4
#define TIMER_RELOAD_DIV1           0x00
#define TIMER_RELOAD_DIV2           0x10
#define TIMER_RELOAD_DIV3           0x20
#define TIMER_RELOAD_DIV4           0x30
#define TIMER_RELOAD_DIV5           0x40
#define TIMER_RELOAD_DIV6           0x50
#define TIMER_RELOAD_DIV7           0x60
#define TIMER_RELOAD_DIV8           0x70
#define TIMER_RELOAD_DIV9           0x80
#define TIMER_RELOAD_DIV10          0x90
#define TIMER_RELOAD_DIV11          0xa0
#define TIMER_RELOAD_DIV12          0xb0
#define TIMER_RELOAD_DIV13          0xc0
#define TIMER_RELOAD_DIV14          0xd0
#define TIMER_RELOAD_DIV15          0xe0
#define TIMER_RELOAD_DIV16          0xf0
// 3-2
#define CLKSRC_144KHZ               0x0
#define CLKSRC_METERING             0x4
#define CLKSRC_ECZ                  0x8
#define CLKSRC_ECZ2                 0xC
// 1-0
#define GATESRC_CLK100              0x0
#define GATESRC_RINGING_VBAT3       0x1
#define GATESRC_ECZ                 0x2
#define GATESRC_ECZ2                0x3


//--------------------------------------------------------------------
// CLK/PLL REGISTERS
//--------------------------------------------------------------------

// CLK_CTRL_REG (p101), Crystal, PLL control register
#define CLK_CTRL_XTAL_SUPPLY BIT10
#define CLK_CTRL_LDO_XTAL_ON BIT9
#define CLK_CTRL_RFCLOCK_MODE0 BIT8
#define CLK_CTRL_LPF_SEL     BIT5
#define CLK_CTRL_VCO_ON      BIT4
#define CLK_CTRL_PLL_SCK     BIT3
#define CLK_CTRL_XDIV        BIT2
#define CLK_CTRL_CP_ON       BIT1

// PLL_DIV_REG (p118)
#define PLL_DIV_VD12_XD3     0x6180

// FREQ_TRIM_REG
#define FINE_ADJ_BIT                   0x00
#define COARSE_ADJ_BIT                 0x05
#define CL_SELECT_BIT                  0x08
#define OSC_OK_BIT                     0x09

//--------------------------------------------------------------------
// 430/438 CODEC REGISTERS
//--------------------------------------------------------------------

// CODEC_MIC_REG
#define CODEC_MIC_MIC_MODE         (BIT0|BIT1)
  #define CODEC_MIC_MIC_MODE_NORMAL  0
  #define CODEC_MIC_MIC_MODE_MICPLUS BIT0
  #define CODEC_MIC_MIC_MODE_MICNEG  BIT1
  #define CODEC_MIC_MIC_MODE_DISABLE (BIT0|BIT1)
#define CODEC_MIC_MIC_PD           BIT2
#define CODEC_MIC_MIC_MUTE         BIT3
#define CODEC_MIC_MIC_GAIN         (BIT4|BIT5|BIT6|BIT7)
#define CODEC_MIC_OFFCOM_SG        BIT8
#define CODEC_MIC_OFFCOM_ON        BIT9
#define CODEC_MIC_DSP_CTRL         BIT10
#define CODEC_MIC_AGND_OUT         BIT11

// CODEC_LSR_REG
#define CODEC_LSR_LSRP_MODE        (BIT0|BIT1)
  #define CODEC_LSR_LSRP_MODE_DIF  BIT1
#define CODEC_LSR_LSRP_PD          BIT2
#define CODEC_LSR_LSRN_MODE        (BIT3|BIT4)
  #define CODEC_LSR_LSRN_MODE_DIF  BIT4
#define CODEC_LSR_LSRN_PD          BIT5
#define CODEC_LSR_LSREN_SE         BIT9
#define CODEC_LSR_LSR_GND_PD       BIT10
#define CODEC_LSR_LSRATT           (BIT11|BIT12|BIT13)



// CODEC_VREF_REG
#define CODEC_VREF_BIAS_PD         BIT7
#define CODEC_VREF_VREF_BG_PD      BIT6
#define CODEC_VREF_AMP1V5_PD       BIT5
#define CODEC_VREF_VBUF_INIT       BIT4
#define CODEC_VREF_AGND_PD         BIT3
#define CODEC_VREF_AGND_INIT       BIT2
#define CODEC_VREF_PD              BIT0

// CODEC_TONE_REG
/* #define CODEC_TONE_RNG_CMP_PD      BIT0 */
/* #define CODEC_TONE_MTR_CMP_PD      BIT1 */
#define CODEC_TONE_MTR_CID_PD      BIT0
#define CODEC_TONE_CID_PR_DIS      BIT1
#define CODEC_TONE_MTR_FILT_PD     BIT2
#define CODEC_TONE_MTR_GAIN_PD     BIT4
#define CODEC_TONE_MTR_GAIN        (BIT5|BIT6)
#define CODEC_TONE_MTR_GAIN_MODE   BIT7

// CODEC_ADDA_REG
#define CODEC_ADDA_CODEC_AUTO_SYNC BIT12
#define CODEC_ADDA_BUZ_OFF_CTRL    BIT11
#define CODEC_ADDA_ADDA_COFF       BIT10
#define CODEC_ADDA_BUZMODE         BIT9
#define CODEC_ADDA_BUZATT          BIT7|BIT8
#define CODEC_ADDA_REFINT_PD       BIT6
#define CODEC_ADDA_AD_DITH_OFF     BIT3
#define CODEC_ADDA_DA_DITH_OFF     BIT2
#define CODEC_ADDA_DA_PD           BIT1
#define CODEC_ADDA_AD_PD           BIT0

// CODEC_DIV_REG , CODEC divider register (p102)
#define CODEC_DIV_CLK_SEL_PLL    BIT7
#define CODEC_DIV_CLK_DIV       (BIT0|BIT1|BIT2|BIT3|BIT4|BIT5)


//--------------------------------------------------------------------
// DSP REGISTERS
//--------------------------------------------------------------------

//DSP_CTRL_REG
#define POWER_DOWN_AGC        BIT0
#define POWER_DOWN_CODEC      BIT1
#define POWER_DOWN_ADPCM0     BIT2
#define POWER_DOWN_ADPCM1     BIT3
#define POWER_DOWN_ADPCM2     BIT4
#define POWER_DOWN_ADPCM3     BIT5
#define POWER_DOWN_ADC        BIT6
#define POWER_DOWN_CLASSDCH   BIT7
/* #define POWER_DOWN_PCM_0      BIT8 */
#define POWER_DOWN_SEQ_OF     BIT9
#define POWER_DOWN_ZC_2       BIT10
#define POWER_DOWN_ZC_1       BIT11
#define POWER_DOWN_ADPCM      BIT14
#define POWER_DOWN_GENDSP     BIT15

//DSP_CTRL2_REG
#define CH21_PD               BIT13
#define CH20_PD               BIT12
#define CH10_PD               BIT11
#define CH11_PD               BIT10
#define CH12_PD               BIT9
#define CH13_PD               BIT8
#define DSP_PCM_SYNC          BIT3
#define SBI_RAM_WAIT          BIT2
#define DSP_RAM_WAIT          BIT1
#define CODEC_AD_FORM         BIT0

//--------------------------------------------------------------------
// ACCESS bus
//--------------------------------------------------------------------

// ACCESS1_CTRL_REG
#define ACCESS1_CTRL_SCK_SEL_100KHZ  0
#define ACCESS1_CTRL_SCK_SEL_400KHZ  BIT9
#define ACCESS1_CTRL_SCK_SEL_1152KHZ BIT10
#define ACCESS1_CTRL_SCK_NUM         BIT8
#define ACCESS1_CTRL_SDA_OD          BIT7
#define ACCESS1_CTRL_SCL_OD          BIT6
#define ACCESS1_CTRL_EN_ACCESS1_INT  BIT5
#define ACCESS1_CTRL_ACCESS1_INT     BIT4
#define ACCESS1_CTRL_SDA_VAL         BIT3
#define ACCESS1_CTRL_SCL_VAL         BIT2
#define ACCESS1_CTRL_ACK             BIT1
#define ACCESS1_CTRL_EN_ACCESS_BUS1  BIT0


// ACCESS2_CTRL_REG
#define ACCESS2_CTRL_SCK_SEL_100KHZ  0
#define ACCESS2_CTRL_SCK_SEL_400KHZ  BIT9
#define ACCESS2_CTRL_SCK_SEL_1152KHZ BIT10
#define ACCESS2_CTRL_SCK_NUM         BIT8
#define ACCESS2_CTRL_SDA_OD          BIT7
#define ACCESS2_CTRL_SCL_OD          BIT6
#define ACCESS2_CTRL_EN_ACCESS2_INT  BIT5
#define ACCESS2_CTRL_ACCESS2_INT     BIT4
#define ACCESS2_CTRL_SDA_VAL         BIT3
#define ACCESS2_CTRL_SCL_VAL         BIT2
#define ACCESS2_CTRL_ACK             BIT1
#define ACCESS2_CTRL_EN_ACCESS_BUS2  BIT0


/****************************************************************************
*                        Interrupt priority control macros
****************************************************************************/

#ifndef PCCOMPILE
   #define SET_TIM1_INT_PRIO(prio)                               \
       {                                                         \
             register uint16 w = __get_processor_register(Reg_PSR);   \
             DisableInterrupt();                                 \
             INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf)) | prio);\
             __set_processor_register(Reg_PSR,w);                \
       }
#else
   #define SET_TIM1_INT_PRIO(prio) { INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<0)) | prio);   }
#endif

#ifndef PCCOMPILE
#define SET_CLK100_INT_PRIO(prio)                                  \
   {                                                               \
      register uint16 w = __get_processor_register(Reg_PSR);       \
      DisableInterrupt();                                          \
      INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<4)) | (prio<<4)); \
      __set_processor_register(Reg_PSR,w);                         \
   }
#else
  #define SET_CLK100_INT_PRIO(prio)    { INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<4)) | (prio<<4));      }
#endif


#ifndef PCCOMPILE
#define SET_DIP_INT_PRIO(prio)                                    \
    {                                                             \
          register uint16 w = __get_processor_register(Reg_PSR);  \
          DisableInterrupt();                                     \
          INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG &~(0xf<<8))| (prio << 8));      \
          __set_processor_register(Reg_PSR,w);                    \
    }
#else
   #define SET_DIP_INT_PRIO(prio)  {  INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<8)) | (prio << 8));  }
#endif

#ifndef PCCOMPILE
#define SET_DSP_INT_PRIO(prio)                                    \
    {                                                             \
          register uint16 w = __get_processor_register(Reg_PSR);  \
          DisableInterrupt();                                     \
          INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<12)) | (prio << 12));      \
          __set_processor_register(Reg_PSR,w);                    \
    }
#else
   #define SET_DSP_INT_PRIO(prio)   {  INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<12)) | (prio << 12));  }
#endif

#ifndef PCCOMPILE
#define SET_UART_RI_INT_PRIO(prio)                               \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf)) | (prio));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_UART_RI_INT_PRIO(prio)      {    INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<0)) | (prio));  }
#endif

#ifndef PCCOMPILE
#define SET_UART_TI_INT_PRIO(prio)                               \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<4)) | (prio<<4));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_UART_TI_INT_PRIO(prio)   {    INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<4)) | (prio<<4));  }
#endif


#ifndef PCCOMPILE
#define SET_TIM0_INT_PRIO(prio) {                                \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<12)) | (prio<<12));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_TIM0_INT_PRIO(prio)  {      INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<12)) | (prio<<12));          }
#endif


#ifndef PCCOMPILE
#define SET_SPI_INT_PRIO(prio) {                                \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<8)) | (prio<<8));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_SPI_INT_PRIO(prio)  {      INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf<<8)) | (prio<<8));          }
#endif



#ifndef PCCOMPILE
#define SET_ACCESS_INT_PRIO(prio)                                \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<0)) | (prio<<0));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_ACCESS_INT_PRIO(prio)  {  INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<0)) | (prio<<0));  }
#endif

#ifndef PCCOMPILE
#define SET_KEYB_INT_PRIO(prio)                                  \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<4)) | (prio<<4));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_KEYB_INT_PRIO(prio)       {   INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<4)) | (prio<<4));  }
#endif

#ifndef PCCOMPILE
#define SET_P10_INT_PRIO(prio)                                   \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DisableInterrupt();                                    \
          INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<8)) | (prio << 8));   \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_P10_INT_PRIO(prio)     {INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG &~(0xf<<8))| (prio << 8));  }
#endif

#ifndef PCCOMPILE

#define DISABLE_INTERRUPTS_  __disable_interrupt()

#define SET_CT_INT_PRIO(prio)                                \
    {                                                            \
          register uint16 w = __get_processor_register(Reg_PSR); \
          DISABLE_INTERRUPTS_;                                      \
          INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<12)) | (prio<<12));          \
          __set_processor_register(Reg_PSR,w);                   \
    }
#else
  #define SET_CT_INT_PRIO(prio)  {   INT2_PRIORITY_REG = (uint16)((INT2_PRIORITY_REG&~(0xf<<12)) | (prio<<12));  }
#endif

extern void SetClkDiv(uint16 div);
extern void SetClkDivRatio(uint16 div);
void SetClkDivDyn(uint16 div);


#ifndef CLK_DIV_PLL_ON_MIN
#define CLK_DIV_PLL_ON_MIN 0x02  
#endif

// CLK_DIV_REG 
#define SET_CLK_DIV_REG(div) SetClkDiv(div)
 
// CLK_DIV_REG.CLK_DIV 
#define SET_CLK_DIV_RATIO(div) SetClkDivRatio(div) 

#define GET_CLK_DIV_RATIO() (CLK_DIV_REG_READ_ONLY & 0x3)

//
// CLK_CTRL_REG.PLL_SCK=1 , set PLL-bypass OFF and let PLL-CLK be SCLK
// remember correct setting of CLK_DIV_REG.CLK_DIV 
// before SET_CLK_CTRL_PLL_BYPASS_OFF() !! 
//
#define SET_CLK_CTRL_PLL_BYPASS_OFF() \
   {                     \
     CLK_DIV_REG_READ_ONLY  |= CLK_DIV_PTRD;      \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CLK_CTRL_REG |= CLK_CTRL_PLL_SCK;   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
   }



// CLK_CTRL_REG.PLL_SCK=0 , set PLL-bypass ON and let Xtal be SCLK
// after SET_CLK_CTRL_PLL_BYPASS_ON(), PTRD could be set to zero if 
// power-consumption is an issue 
#define SET_CLK_CTRL_PLL_BYPASS_ON() \
   {                     \
     CLK_CTRL_REG &=~CLK_CTRL_PLL_SCK;   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
     CR16_NOP();   \
   }
 


/****************************************************************************
*                     Register manipulation macros
****************************************************************************/
#define ENABLE_UART_RX  P0_UART_CTRL_REG |= UART_REN
#define DISABLE_UART_RX P0_UART_CTRL_REG &= ~UART_REN
#define ENABLE_UART_TX  P0_UART_CTRL_REG |= UART_TEN
#define DISABLE_UART_TX P0_UART_CTRL_REG &= ~UART_TEN
#define CLEAR_UART_TI_FLAG P0_CLEAR_TX_INT_REG = 0
#define CLEAR_UART_RI_FLAG P0_CLEAR_RX_INT_REG = 0

#define CLEAR_PENDING_ACCESS_INTERRUPT        RESET_INT_PENDING_REG = CLR_ACCESS_INT_PENDING
#define CLEAR_PENDING_KEYB_INTERRUPT          RESET_INT_PENDING_REG = CLR_KEYB_INT_PENDING
#define CLEAR_PENDING_P10_INTERRUPT           RESET_INT_PENDING_REG = CLR_P10_INT_PENDING
#define CLEAR_PENDING_CT_INTERRUPT            RESET_INT_PENDING_REG = CLR_CT_INT_PENDING
#define CLEAR_PENDING_UART_TI_INTERRUPT       RESET_INT_PENDING_REG = CLR_UART_TI_INT_PENDING
#define CLEAR_PENDING_UART_RX_INTERRUPT       RESET_INT_PENDING_REG = CLR_UART_RX_INT_PENDING
#define CLEAR_PENDING_SPI_INTERRUPT           RESET_INT_PENDING_REG = CLR_SPI_AD_INT_PENDING
#define CLEAR_PENDING_TIMER0_INTERRUPT        RESET_INT_PENDING_REG = CLR_TIM0_INT_PENDING
#define CLEAR_PENDING_TIMER1_INTERRUPT        RESET_INT_PENDING_REG = CLR_TIM1_INT_PENDING
#define CLEAR_PENDING_CLK100_INTERRUPT        RESET_INT_PENDING_REG = CLR_CLK100_INT_PENDING
#define CLEAR_PENDING_DIP_INTERRUPT           RESET_INT_PENDING_REG = CLR_DIP_INT_PENDING
#define CLEAR_PENDING_DSP_INTERRUPT           RESET_INT_PENDING_REG = CLR_DSP_INT_PENDING


// Macro to force a hardware reset
#define   RESET {DEBUG_REG |= SW_RESET;}
#define SWRESET {DEBUG_REG |= SW_RESET;}


#define TRIGWATCHDOG(x)        { WATCHDOG_REG = x; }
#define RUNWATCHDOG()          { RESET_FREEZE_REG = BIT3;  }
#define STOPWATCHDOG()         { SET_FREEZE_REG = BIT3;  }
#define HW_RESET_ON_WATCHDOG() { TIMER_CTRL_REG |= BIT4; }

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/


/****************************************************************************
*                           Global variables/const
****************************************************************************/

/****************************************************************************
*                           SC14434 REGISTER DEFINITIONS
****************************************************************************/
#ifndef PCCOMPILE
#ifndef DEPLIST  // Deplist.exe cannot handle "@"
__root __no_init volatile uint16 BMC_SRam[512]            @ 0xFFD000;
__root __no_init volatile uint16 P0_ENV_REG               @ 0xFFE000; // CR16C boot mode control register
__root __no_init volatile uint16 P0_TEST_CTRL_REG         @ 0xFFE002; // Test control register
__root __no_init volatile uint16 P0_TEST_CTRL2_REG        @ 0xFFE004; // Test control register
__root __no_init volatile uint16 LED_CTRL_REG             @ 0xFFE014; // LED bias and current control register
__root __no_init volatile uint16 P0_IN_OUT_DATA_REG       @ 0xFFE020; // Port 0 input output REGister
__root __no_init volatile uint16 P0_SET_OUTPUT_DATA_REG   @ 0xFFE022; // P0 set port pins register
__root __no_init volatile uint16 P0_RESET_OUTPUT_DATA_REG @ 0xFFE024; // P0 reset port pins register
__root __no_init volatile uint16 P0_DIR_REG               @ 0xFFE026; // P0 direction register
__root __no_init volatile uint16 P0_MODE_REG              @ 0xFFE028; // P0.6 and P0.7 control bits for ACSn and AD19
__root __no_init volatile uint16 P0_UART_CTRL_REG         @ 0xFFE030; // UART control register
__root __no_init volatile uint16 P0_UART_RX_TX_REG        @ 0xFFE032; // UART data transmit/receive register
__root __no_init volatile uint16 P0_CLEAR_TX_INT_REG      @ 0xFFE034; // UART clear transmit interrupt
__root __no_init volatile uint16 P0_CLEAR_RX_INT_REG      @ 0xFFE036; // UART clear receive interrupt
__root __no_init volatile uint16 P0_UART_ERROR_REG        @ 0xFFE038; // UART Parity error register
__root __no_init volatile uint16 P1_IN_OUT_DATA_REG       @ 0xFFE050; // P1 Data register
__root __no_init volatile uint16 P1_SET_OUTPUT_DATA_REG   @ 0xFFE052; // P1 set port pins register
__root __no_init volatile uint16 P1_RESET_OUTPUT_DATA_REG @ 0xFFE054; // P1 reset port pins register
__root __no_init volatile uint16 P1_DIR_REG               @ 0xFFE056; // P1 direction register
__root __no_init volatile uint16 P1_MODE_REG              @ 0xFFE058; // P1 mode register
__root __no_init volatile uint16 P1_INT_EN_REG            @ 0xFFE060; // P1 keyboard interrupt enable register
__root __no_init volatile uint16 P1_DEBOUNCE_REG          @ 0xFFE062; // P1 keyboard debounce timer register
__root __no_init volatile uint16 P2_IN_OUT_DATA_REG       @ 0xFFE070; // P2 Data register
__root __no_init volatile uint16 P2_SET_OUTPUT_DATA_REG   @ 0xFFE072; // P2 set port pins register
__root __no_init volatile uint16 P2_RESET_OUTPUT_DATA_REG @ 0xFFE074; // P2 reset port pins register
__root __no_init volatile uint16 P2_DIR_REG               @ 0xFFE076; // P2 direction register
__root __no_init volatile uint16 P2_MODE_REG              @ 0xFFE078; // P2 I/O selection.
__root __no_init volatile uint16 BAT_CTRL_REG             @ 0xFFE012; // Baterry management control register
__root __no_init volatile uint16 BANDGAP_REG              @ 0xFFE010; // Bandgap for Baterry management unit
__root __no_init volatile uint16 ACCESS1_IN_OUT_REG       @ 0xFFE080; // ACCESS receive/transmit register
__root __no_init volatile uint16 ACCESS1_CTRL_REG         @ 0xFFE082; // ACCESS1 CONTROL register
__root __no_init volatile uint16 ACCESS1_CLEAR_INT_REG    @ 0xFFE084; // clear ACCESS bus interrupt
__root __no_init volatile uint16 ACCESS2_IN_OUT_REG       @ 0xFFE088; // ACCESS receive/transmit register
__root __no_init volatile uint16 ACCESS2_CTRL_REG         @ 0xFFE08A; // ACCESS1 CONTROL register
__root __no_init volatile uint16 ACCESS2_CLEAR_INT_REG    @ 0xFFE08C; // clear ACCESS bus interrupt
__root __no_init volatile uint16 SPI_CTRL_REG             @ 0xFFE090; // SPI control register
__root __no_init volatile uint16 SPI0_RX_TX_REG           @ 0xFFE092; // SPI RX/TX register0
__root __no_init volatile uint16 SPI1_RX_TX_REG           @ 0xFFE094; // SPI RX/TX register1
__root __no_init volatile uint16 SPI1_CLEAR_INT_REG       @ 0xFFE096; // SPI clear interrupt reg
__root __no_init volatile uint16 P3_IN_OUT_DATA_REG       @ 0xFFE0A0; // P3 Data register
__root __no_init volatile uint16 P3_SET_OUTPUT_DATA_REG   @ 0xFFE0A2; // P3 set port pins register
__root __no_init volatile uint16 P3_RESET_OUTPUT_DATA_REG @ 0xFFE0A4; // P3 reset port pins register
__root __no_init volatile uint16 P3_DIR_REG               @ 0xFFE0A6; // P3 direction register
__root __no_init volatile uint16 P3_MODE_REG              @ 0xFFE0A8; // P3 mode register.
__root __no_init volatile uint16 P4_IN_OUT_DATA_REG 	   @ 0xFFE0E0; /* P4 Data register 	  */
__root __no_init volatile uint16 P4_SET_OUTPUT_DATA_REG   @ 0xFFE0E2; /* P4 set port pins regist */ 	 
__root __no_init volatile uint16 P4_RESET_OUTPUT_DATA_REG @ 0xFFE0E4; /* P4 reset port pins regi */ 	 
__root __no_init volatile uint16 P4_DIR_REG 	           @ 0xFFE0E6; /* P4 direction register   */
__root __no_init volatile uint16 P5_IN_OUT_DATA_REG       @ 0xFFE0F0; // P5 Data register
__root __no_init volatile uint16 P5_SET_OUTPUT_DATA_REG   @ 0xFFE0F2; // P5 set port pins register
__root __no_init volatile uint16 P5_RESET_OUTPUT_DATA_REG @ 0xFFE0F4; // P5 reset port pins register
__root __no_init volatile uint16 P5_DIR_REG               @ 0xFFE0F6; // P5 direction register
__root __no_init volatile uint16 P5_MODE_REG              @ 0xFFE0F8; // P5 mode register.
__root __no_init volatile uint16 AD_CTRL_REG              @ 0xFFE0B0; // P2 DAC, ADC start, ADC selection
__root __no_init volatile uint16 AD_CTRL1_REG             @ 0xFFE0B2; // ADC automatic mode
__root __no_init volatile uint16 ADC_REG                  @ 0xFFE0B8; // 8 bits ADC value or 8 bits DAC if ADC disabled
__root __no_init volatile uint16 ADC1_REG                 @ 0xFFE0BA; // ADC1 register stored in automatic mode
__root __no_init volatile uint16 ADC_2S_REG               @ 0xFFE0BC; // ADC register 2's complement
__root __no_init volatile uint16 ADC1_2S_REG              @ 0xFFE0BE; // ADC1 register 2's complement
__root __no_init volatile uint16 AD_CLEAR_INT_REG         @ 0xFFE0B6; // Clear ADC interrupt
__root __no_init volatile uint16 TONE_CTRL1_REG           @ 0xFFE0C0; // Tone control register 1
__root __no_init volatile uint16 TONE_COUNTER1_REG        @ 0xFFE0C2; // Tone Counter 1
__root __no_init volatile uint16 TONE_LATCH1_REG          @ 0xFFE0C4; // Tone Latch 1
__root __no_init volatile uint16 TONE_CLEAR_INT1_REG      @ 0xFFE0C6; // Clears CT1 interrupt and TONE_LATCH1_REG
__root __no_init volatile uint16 TONE_CTRL2_REG           @ 0xFFE0C8; // Tone control 2
__root __no_init volatile uint16 TONE_COUNTER2_REG        @ 0xFFE0CA; // Tone Counter 2
__root __no_init volatile uint16 TONE_LATCH2_REG          @ 0xFFE0CC; // Tone Latch 2
__root __no_init volatile uint16 TONE_CLEAR_INT2_REG      @ 0xFFE0CE; // Clears CT2 interrupt and TONE_LATCH2_REG
__root __no_init volatile uint16 TIMER0_ON_REG            @ 0xFFE0D0; // 16 bits Timer0 on register (Note 9)
__root __no_init volatile uint16 TIMER0_RELOAD_M_REG      @ 0xFFE0D2; // 2 x 16 bits reload value for Timer0.(Note 9)
__root __no_init volatile uint16 TIMER0_RELOAD_N_REG      @ 0xFFE0D4; //
__root __no_init volatile uint16 TIMER1_RELOAD_M_REG      @ 0xFFE0D6; // 2 x 16 bits reload value for Timer1(Note 9)
__root __no_init volatile uint16 TIMER1_RELOAD_N_REG      @ 0xFFE0D8; //
__root __no_init volatile uint16 TIMER_CTRL_REG           @ 0xFFE0DA; // Starts timer0 or timer1, sets timer modes and timer clock fre-quencies
__root __no_init volatile uint16 WATCHDOG_REG             @ 0xFFE140; // Watchdog preset value. Decremented every 10 msec.
__root __no_init volatile uint16 BAT_STATUS_REG           @ 0xFFE016; // Battery management status register (PON, CHARGE, VBAT3)
__root __no_init volatile uint16 CLK_DIV_REG_READ_ONLY    @ 0xFFE102; // Bits 2-0 determines main clock divider 1,2,3,4,5,6,7,8 (def = 8)
__root __no_init volatile uint16 SET_FREEZE_REG           @ 0xFFE104; // Freeze watchdog, timer1, timer0 and DIP during debugging
__root __no_init volatile uint16 RESET_FREEZE_REG         @ 0xFFE106; // Release watchdog, timer1, timer0 and DIP during debugging after setting in freeze mode
__root __no_init volatile uint16 DEBUG_REG                @ 0xFFE108; // DEBUG_REG for boot program control and debug contro
__root __no_init volatile uint16 ACS0_CTRL_REG            @ 0xFFE110; // ACS0 control register
__root __no_init volatile uint16 ACS1_CTRL_REG            @ 0xFFE112; // ACS1 control register
__root __no_init volatile uint16 ACS2_CTRL_REG            @ 0xFFE114; // ACS2 control register
__root __no_init volatile uint16 ACS0_LOW_REG             @ 0xFFE116; // Lower address boundary for auxiliary chip select (ACS0)
__root __no_init volatile uint16 ACS0_HIGH_REG            @ 0xFFE118; // Upper address boundary for auxiliary chip select (ACS0)
__root __no_init volatile uint16 ACS1_LOW_REG             @ 0xFFE11A; // Lower address boundary for auxiliary chip select (ACS1)
__root __no_init volatile uint16 ACS1_HIGH_REG            @ 0xFFE11C; // Upper address boundary for auxiliary chip select (ACS1)
__root __no_init volatile uint16 ACS2_LOW_REG             @ 0xFFE11E; // Lower address boundary for auxiliary chip select (ACS2)
__root __no_init volatile uint16 ACS2_HIGH_REG            @ 0xFFE120; // Upper address boundary for auxiliary chip select (ACS2)
__root __no_init volatile uint16 MEM_CONFIG_REG           @ 0xFFE124; // Memory configuration register
__root __no_init volatile uint16 FLASH_PTERASE_           @ 0xFFE136; // REG Flash erase time (page)
__root __no_init volatile uint16 DMA0_A_STARTL            @ 0xFFE180; // _REG Start address Low A of DMA channel 0
__root __no_init volatile uint16 DMA0_A_STARTH            @ 0xFFE182; // _REG Start address Low A of DMA channel 0
__root __no_init volatile uint16 DMA0_A_IDX_REG           @ 0xFFE184; // DMA Receive index A of channel 0
__root __no_init volatile uint16 DMA0_B_STARTL_REG        @ 0xFFE186; // Start address Low B of DMA channel 0
__root __no_init volatile uint16 DMA0_B_STARTH_REG        @ 0xFFE188; // Start address High B of DMA channel 0
__root __no_init volatile uint16 DMA0_B_IDX_REG           @ 0xFFE18A; // DMA Receive B index channel 0
__root __no_init volatile uint16 DMA0_INT_REG             @ 0xFFE18C; // DMA receive interrupt register channel 0
__root __no_init volatile uint16 DMA0_LEN_REG             @ 0xFFE18E; // DMA receive length register channel 0
__root __no_init volatile uint16 DMA0_CTRL_REG            @ 0xFFE190; // Control register for the DMA channel 0
__root __no_init volatile uint16 DMA1_A_STARTL_REG        @ 0xFFE1A0; // Start address Low A of DMA channel 1
__root __no_init volatile uint16 DMA1_A_STARTH_REG        @ 0xFFE1A2; // Start address High A of DMA channel 1
__root __no_init volatile uint16 DMA1_A_IDX_REG           @ 0xFFE1A4; // DMA Receive index Aof channel 1
__root __no_init volatile uint16 DMA1_B_STARTL_REG        @ 0xFFE1A6; // Start address Low B of DMA channel 1
__root __no_init volatile uint16 DMA1_B_STARTH_REG        @ 0xFFE1A8; // Start address High B of DMA channel 1
__root __no_init volatile uint16 DMA1_B_IDX_REG           @ 0xFFE1AA; // DMA Receive index B channel 1
__root __no_init volatile uint16 DMA1_INT_REG             @ 0xFFE1AC; // DMA receive interrupt register channel 1
__root __no_init volatile uint16 DMA1_LEN_REG             @ 0xFFE1AE; // DMA receive length register channel 1
__root __no_init volatile uint16 DMA1_CTRL_REG            @ 0xFFE1B0; // Control register for the DMA channel 1
__root __no_init volatile uint16 DMA2_A_STARTL_REG        @ 0xFFE1C0; // Start address Low A of DMA channel 2
__root __no_init volatile uint16 DMA2_A_STARTH_REG        @ 0xFFE1C2; // Start address High A of DMA channel 2
__root __no_init volatile uint16 DMA2_A_IDX_REG           @ 0xFFE1C4; // DMA Receive index A of channel 2
__root __no_init volatile uint16 DMA2_B_STARTL_REG        @ 0xFFE1C6; // Start address Low B of DMA channel 2
__root __no_init volatile uint16 DMA2_B_STARTH_REG        @ 0xFFE1C8; // Start address High B of DMA channel 2
__root __no_init volatile uint16 DMA2_B_IDX_REG           @ 0xFFE1CA; // DMA Receive index B channel 2
__root __no_init volatile uint16 DMA2_INT_REG             @ 0xFFE1CC; // DMA receive interrupt register channel 2
__root __no_init volatile uint16 DMA2_LEN_REG             @ 0xFFE1CE; // DMA receive length register channel 2
__root __no_init volatile uint16 DMA2_CTRL_REG            @ 0xFFE1D0; // Control register for the DMA channel 2
__root __no_init volatile uint16 DMA3_A_STARTL_REG        @ 0xFFE1E0; // Start address Low A of DMA channel 3
__root __no_init volatile uint16 DMA3_A_STARTH_REG        @ 0xFFE1E2; // Start address High A of DMA channel 3
__root __no_init volatile uint16 DMA3_A_IDX_REG           @ 0xFFE1E4; // DMA Receive index A of channel 3
__root __no_init volatile uint16 DMA3_B_STARTL_REG        @ 0xFFE1E6; // Start address Low B of DMA channel 3
__root __no_init volatile uint16 DMA3_B_STARTH_REG        @ 0xFFE1E8; // Start address High B of DMA channel 3
__root __no_init volatile uint16 DMA3_B_IDX_REG           @ 0xFFE1EA; // DMA Receive index B channel 3
__root __no_init volatile uint16 DMA3_INT_REG             @ 0xFFE1EC; // DMA receive interrupt register channel 3
__root __no_init volatile uint16 DMA3_LEN_REG             @ 0xFFE1EE; // DMA receive length register channel 3
__root __no_init volatile uint16 DMA3_CTRL_REG            @ 0xFFE1F0; // Control register for the DMA channel 3
__root __no_init volatile uint16 SET_INT_PENDING_REG      @ 0xFFE200; // Set interrupt pending register
__root __no_init volatile uint16 RESET_INT_PENDING_REG    @ 0xFFE202; // Reset interrupt pending register
__root __no_init volatile uint16 INT0_PRIORITY_REG        @ 0xFFE204; // Interrupt priority register 0
__root __no_init volatile uint16 INT1_PRIORITY_REG        @ 0xFFE206; // Interrupt priority register 1
__root __no_init volatile uint16 INT2_PRIORITY_REG        @ 0xFFE208; // Interrupt priority register 2
__root __no_init volatile uint16 PC_START_REG             @ 0xFFE20A; // CR16 startup adress
__root __no_init volatile uint16 CODEC_MIC_REG            @ 0xFFE220; // Codec microphone control register
__root __no_init volatile uint16 CODEC_LSR_REG            @ 0xFFE222; // Codec loudspeaker control register
__root __no_init volatile uint16 CODEC_VREF_REG           @ 0xFFE224; // Codec vref control register
__root __no_init volatile uint16 CODEC_TONE_REG           @ 0xFFE226; // Codec tone control register
__root __no_init volatile uint16 CODEC_ADDA_REG           @ 0xFFE228; // Codec ad/da control register
__root __no_init volatile uint16 CODEC_OFFSET_ERROR_REG   @ 0xFFE22A; // Codec offset error compensation register
__root __no_init volatile uint16 CODEC_TEST_CTRL_REG      @ 0xFFE22C; // Codec test control register
__root __no_init volatile uint16 CODEC_OFFSET2_REG        @ 0xFFE22E; // Codec offset compensation register
__root __no_init volatile uint16 DSP_CTRL_REG             @ 0xFFE240; // GENDSP control register
__root __no_init volatile uint16 DSP_STATUS_REG           @ 0xFFE242; // GENDSP status register
__root __no_init volatile uint16 DSP_INT_MASK_REG         @ 0xFFE244; // GENDSP interrupt mask register
__root __no_init volatile uint16 DSP_MAIN_CNT_REG         @ 0xFFE246; // FSK main counter register
__root __no_init volatile uint16 PCM10_CTRL_REG           @ 0xFFE250;
__root __no_init volatile uint16 PCM11_CTRL_REG           @ 0xFFE252;
__root __no_init volatile uint16 PCM20_CTRL_REG           @ 0xFFE254;
__root __no_init volatile uint16 PCM21_CTRL_REG           @ 0xFFE256;
__root __no_init volatile uint16 PHASE_INFO_REG           @ 0xFFE25A; /* PCM 8kHz phase info register */ 
__root __no_init volatile uint16 DSP_ADDR_REG             @ 0xFFE258; // GENDSP address register used by JPO instruction
__root __no_init volatile uint16 DSP_CTRL2_REG            @ 0xFFE25C; // GENDSP control register 2
__root __no_init volatile uint16 DSP_SCP_REG              @ 0xFFE25E; // GENDSP current SCP RAM register
__root __no_init volatile uint16 CLASSD_CTRL_REG          @ 0xFFE230; // Class D amp. control register
__root __no_init volatile uint16 CLASSD_CLEAR_INT_REG     @ 0xFFE232; // Class D amp. clear interrupt register
__root __no_init volatile uint16 CLASSD_BUZZER_REG        @ 0xFFE234; // Class D amp. buzzer register
__root __no_init volatile uint16 CLASSD_TEST_REG          @ 0xFFE236; // Class D amp. test register
__root __no_init volatile uint16 DIP_STACK_REG            @ 0xFFE300; // DIP Stack pointer. (read only). The DIP stack is 4 deep
__root __no_init volatile uint16 DIP_PC_REG               @ 0xFFE302; // DIP program counter
__root __no_init volatile uint16 DIP_STATUS_REG           @ 0xFFE304; // DIP Control register,
__root __no_init volatile uint16 DIP_CTRL_REG             @ 0xFFE306; // DIP Control register1
__root __no_init volatile uint16 DIP_STATUS1_REG          @ 0xFFE308; // DIP Control register,
__root __no_init volatile uint16 DIP_CTRL1_REG            @ 0xFFE30A; // DIP Control register, clears DIP_INT if read
__root __no_init volatile uint16 DIP_SLOT_NUMBER_REG      @ 0xFFE30C; // DIP slot number register, returns the current slot number
__root __no_init volatile uint16 DIP_CTRL2_REG            @ 0xFFE30E; // DIP Control register 2
__root __no_init volatile uint16 TIM_CTRL_REG             @ 0xFFE320; // TIM Control register
__root __no_init volatile uint16 CLK_CTRL_REG             @ 0xFFE322; // Crystal, PLL control register
__root __no_init volatile uint16 PLL_DIV_REG              @ 0xFFE324; // PLL control register
__root __no_init volatile uint16 PER_DIV_REG              @ 0xFFE326; // Peripheral divider register
__root __no_init volatile uint16 CODEC_DIV_REG            @ 0xFFE328; // Peripheral divider register
__root __no_init volatile uint16 FREQ_TRIM_REG            @ 0xFFE32A; // 8 bits DAC value trimming register.
__root __no_init volatile uint16 BMC_CTRL_REG             @ 0xFFE380; // BMC Control register
__root __no_init volatile uint16 BMC_CTRL2_REG            @ 0xFFE382; // BMC Control register 2
__root __no_init volatile uint16 BMC_TX_SFIELDL_REG       @ 0xFFE384; // BMC Tx S field register Low
__root __no_init volatile uint16 BMC_TX_SFIELDH_REG       @ 0xFFE386; // BMC Tx S field register High
__root __no_init volatile uint16 BMC_RX_SFIELDL_REG       @ 0xFFE388; // BMC Rx S field register Low
__root __no_init volatile uint16 BMC_RX_SFIELDH_REG       @ 0xFFE38A; // BMC Rx S field register High
__root __no_init volatile uint16 ADPCM_CTRL_REG           @ 0xFFE3A0; // 

__root __no_init volatile uint16 BOOT_ROM_START           @ 0xFFF000; // Boot ROM (1k - 0xFFF3FE)
__root __no_init volatile uint16 BOOT_ROM_END             @ 0xFFF3FE; // Boot ROM end
__root __no_init volatile uint8  VERSION_REG0             @ 0xFFFFFA; // Version register 0
__root __no_init volatile uint8  VERSION_REG1             @ 0xFFFFFB; // Version register 1
__root __no_init volatile uint8  VERSION_REG2             @ 0xFFFFFC; // Version register 2
__root __no_init volatile uint8  VERSION_REG3             @ 0xFFFFFD; // Version register 3
__root __no_init volatile uint8  VERSION_REG4             @ 0xFFFFFE; // Version register 4
__root __no_init volatile uint8  VERSION_REG5             @ 0xFFFFFF; // Version register 5
#endif
#else
   #ifdef WIN32_BMC_SIM
      #define BMC_SRam                    SierraRegisterPtr->_BMC_SRam
      #define P0_ENV_REG                  SierraRegisterPtr->_P0_ENV_REG
      #define P0_TEST_CTRL_REG            SierraRegisterPtr->_P0_TEST_CTRL_REG
      #define P0_TEST_CTRL2_REG           SierraRegisterPtr->_P0_TEST_CTRL2_REG
      #define LED_CTRL_REG                SierraRegisterPtr->_LED_CTRL_REG
      #define P0_IN_OUT_DATA_REG          SierraRegisterPtr->_P0_IN_OUT_DATA_REG
      #define P0_SET_OUTPUT_DATA_REG      SierraRegisterPtr->_P0_SET_OUTPUT_DATA_REG
      #define P0_RESET_OUTPUT_DATA_REG    SierraRegisterPtr->_P0_RESET_OUTPUT_DATA_REG
      #define P0_DIR_REG                  SierraRegisterPtr->_P0_DIR_REG
      #define P0_MODE_REG                 SierraRegisterPtr->_P0_MODE_REG
      #define P0_UART_CTRL_REG            SierraRegisterPtr->_P0_UART_CTRL_REG
      #define P0_UART_RX_TX_REG           SierraRegisterPtr->_P0_UART_RX_TX_REG
      #define P0_CLEAR_TX_INT_REG         SierraRegisterPtr->_P0_CLEAR_TX_INT_REG
      #define P0_CLEAR_RX_INT_REG         SierraRegisterPtr->_P0_CLEAR_RX_INT_REG
      #define P0_UART_ERROR_REG           SierraRegisterPtr->_P0_UART_ERROR_REG
      #define P1_IN_OUT_DATA_REG          SierraRegisterPtr->_P1_IN_OUT_DATA_REG
      #define P1_SET_OUTPUT_DATA_REG      SierraRegisterPtr->_P1_SET_OUTPUT_DATA_REG
      #define P1_RESET_OUTPUT_DATA_REG    SierraRegisterPtr->_P1_RESET_OUTPUT_DATA_REG
      #define P1_DIR_REG                  SierraRegisterPtr->_P1_DIR_REG
      #define P1_MODE_REG                 SierraRegisterPtr->_P1_MODE_REG
      #define P1_INT_EN_REG               SierraRegisterPtr->_P1_INT_EN_REG
      #define P1_DEBOUNCE_REG             SierraRegisterPtr->_P1_DEBOUNCE_REG
      #define P2_IN_OUT_DATA_REG          SierraRegisterPtr->_P2_IN_OUT_DATA_REG
      #define P2_SET_OUTPUT_DATA_REG      SierraRegisterPtr->_P2_SET_OUTPUT_DATA_REG
      #define P2_RESET_OUTPUT_DATA_REG    SierraRegisterPtr->_P2_RESET_OUTPUT_DATA_REG
      #define P2_DIR_REG                  SierraRegisterPtr->_P2_DIR_REG
      #define P2_MODE_REG                 SierraRegisterPtr->_P2_MODE_REG
      #define BAT_CTRL_REG                SierraRegisterPtr->_BAT_CTRL_REG
      #define BANDGAP_REG                 SierraRegisterPtr->_BANDGAP_REG
      #define ACCESS1_IN_OUT_REG          SierraRegisterPtr->_ACCESS1_IN_OUT_REG
      #define ACCESS1_CTRL_REG            SierraRegisterPtr->_ACCESS1_CTRL_REG
      #define ACCESS1_CLEAR_INT_REG       SierraRegisterPtr->_ACCESS1_CLEAR_INT_REG
      #define ACCESS2_IN_OUT_REG          SierraRegisterPtr->_ACCESS2_IN_OUT_REG
      #define ACCESS2_CTRL_REG            SierraRegisterPtr->_ACCESS2_CTRL_REG
      #define ACCESS2_CLEAR_INT_REG       SierraRegisterPtr->_ACCESS2_CLEAR_INT_REG
      #define SPI_CTRL_REG                SierraRegisterPtr->_SPI_CTRL_REG
      #define SPI0_RX_TX_REG              SierraRegisterPtr->_SPI0_RX_TX_REG
      #define SPI1_RX_TX_REG              SierraRegisterPtr->_SPI1_RX_TX_REG
      #define SPI1_CLEAR_INT_REG          SierraRegisterPtr->_SPI1_CLEAR_INT_REG
      #define P3_IN_OUT_DATA_REG          SierraRegisterPtr->_P3_IN_OUT_DATA_REG
      #define P3_SET_OUTPUT_DATA_REG      SierraRegisterPtr->_P3_SET_OUTPUT_DATA_REG
      #define P3_RESET_OUTPUT_DATA_REG    SierraRegisterPtr->_P3_RESET_OUTPUT_DATA_REG
      #define P3_DIR_REG                  SierraRegisterPtr->_P3_DIR_REG
      #define P3_MODE_REG                 SierraRegisterPtr->_P3_MODE_REG
      #define AD_CTRL_REG                 SierraRegisterPtr->_AD_CTRL_REG
      #define AD_CTRL1_REG                SierraRegisterPtr->_AD_CTRL1_REG
      #define ADC_REG                     SierraRegisterPtr->_ADC_REG
      #define ADC1_REG                    SierraRegisterPtr->_ADC1_REG
      #define ADC_2S_REG                  SierraRegisterPtr->_ADC_2S_REG
      #define ADC1_2S_REG                 SierraRegisterPtr->_ADC1_2S_REG
      #define FREQ_TRIM_REG               SierraRegisterPtr->_FREQ_TRIM_REG
      #define AD_CLEAR_INT_REG            SierraRegisterPtr->_AD_CLEAR_INT_REG
      #define TONE_CTRL1_REG              SierraRegisterPtr->_TONE_CTRL1_REG
      #define TONE_COUNTER1_REG           SierraRegisterPtr->_TONE_COUNTER1_REG
      #define TONE_LATCH1_REG             SierraRegisterPtr->_TONE_LATCH1_REG
      #define TONE_CLEAR_INT1_REG         SierraRegisterPtr->_TONE_CLEAR_INT1_REG
      #define TONE_CTRL2_REG              SierraRegisterPtr->_TONE_CTRL2_REG
      #define TONE_COUNTER2_REG           SierraRegisterPtr->_TONE_COUNTER2_REG
      #define TONE_LATCH2_REG             SierraRegisterPtr->_TONE_LATCH2_REG
      #define TONE_CLEAR_INT2_REG         SierraRegisterPtr->_TONE_CLEAR_INT2_REG
      #define TIMER0_ON_REG               SierraRegisterPtr->_TIMER0_ON_REG
      #define TIMER0_RELOAD_M_REG         SierraRegisterPtr->_TIMER0_RELOAD_M_REG
      #define TIMER0_RELOAD_N_REG         SierraRegisterPtr->_TIMER0_RELOAD_N_REG
      #define TIMER1_RELOAD_M_REG         SierraRegisterPtr->_TIMER1_RELOAD_M_REG
      #define TIMER1_RELOAD_N_REG         SierraRegisterPtr->_TIMER1_RELOAD_N_REG
      #define TIMER_CTRL_REG              SierraRegisterPtr->_TIMER_CTRL_REG
      #define WATCHDOG_REG                SierraRegisterPtr->_WATCHDOG_REG
      #define BAT_STATUS_REG              SierraRegisterPtr->_BAT_STATUS_REG
      #define CLK_DIV_REG_READ_ONLY        SierraRegisterPtr->_CLK_DIV_REG
      #define SET_FREEZE_REG              SierraRegisterPtr->_SET_FREEZE_REG
      #define RESET_FREEZE_REG            SierraRegisterPtr->_RESET_FREEZE_REG
      #define DEBUG_REG                   SierraRegisterPtr->_DEBUG_REG
      #define ACS0_CTRL_REG               SierraRegisterPtr->_ACS0_CTRL_REG
      #define ACS1_CTRL_REG               SierraRegisterPtr->_ACS1_CTRL_REG
      #define ACS2_CTRL_REG               SierraRegisterPtr->_ACS2_CTRL_REG
      #define ACS0_LOW_REG                SierraRegisterPtr->_ACS0_LOW_REG
      #define ACS0_HIGH_REG               SierraRegisterPtr->_ACS0_HIGH_REG
      #define ACS1_LOW_REG                SierraRegisterPtr->_ACS1_LOW_REG
      #define ACS1_HIGH_REG               SierraRegisterPtr->_ACS1_HIGH_REG
      #define ACS2_LOW_REG                SierraRegisterPtr->_ACS2_LOW_REG
      #define ACS2_HIGH_REG               SierraRegisterPtr->_ACS2_HIGH_REG
      #define MEM_CONFIG_REG              SierraRegisterPtr->_MEM_CONFIG_REG
      #define FLASH_PTERASE_              SierraRegisterPtr->_FLASH_PTERASE_
      #define DMA0_A_STARTL               SierraRegisterPtr->_DMA0_A_STARTL
      #define DMA0_A_STARTH               SierraRegisterPtr->_DMA0_A_STARTH
      #define DMA0_A_IDX_REG              SierraRegisterPtr->_DMA0_A_IDX_REG
      #define DMA0_B_STARTL_REG           SierraRegisterPtr->_DMA0_B_STARTL_REG
      #define DMA0_B_STARTH_REG           SierraRegisterPtr->_DMA0_B_STARTH_REG
      #define DMA0_B_IDX_REG              SierraRegisterPtr->_DMA0_B_IDX_REG
      #define DMA0_INT_REG                SierraRegisterPtr->_DMA0_INT_REG
      #define DMA0_LEN_REG                SierraRegisterPtr->_DMA0_LEN_REG
      #define DMA0_CTRL_REG               SierraRegisterPtr->_DMA0_CTRL_REG
      #define DMA1_A_STARTL_REG           SierraRegisterPtr->_DMA1_A_STARTL_REG
      #define DMA1_A_STARTH_REG           SierraRegisterPtr->_DMA1_A_STARTH_REG
      #define DMA1_A_IDX_REG              SierraRegisterPtr->_DMA1_A_IDX_REG
      #define DMA1_B_STARTL_REG           SierraRegisterPtr->_DMA1_B_STARTL_REG
      #define DMA1_B_STARTH_REG           SierraRegisterPtr->_DMA1_B_STARTH_REG
      #define DMA1_B_IDX_REG              SierraRegisterPtr->_DMA1_B_IDX_REG
      #define DMA1_INT_REG                SierraRegisterPtr->_DMA1_INT_REG
      #define DMA1_LEN_REG                SierraRegisterPtr->_DMA1_LEN_REG
      #define DMA1_CTRL_REG               SierraRegisterPtr->_DMA1_CTRL_REG
      #define DMA2_A_STARTL_REG           SierraRegisterPtr->_DMA2_A_STARTL_REG
      #define DMA2_A_STARTH_REG           SierraRegisterPtr->_DMA2_A_STARTH_REG
      #define DMA2_A_IDX_REG              SierraRegisterPtr->_DMA2_A_IDX_REG
      #define DMA2_B_STARTL_REG           SierraRegisterPtr->_DMA2_B_STARTL_REG
      #define DMA2_B_STARTH_REG           SierraRegisterPtr->_DMA2_B_STARTH_REG
      #define DMA2_B_IDX_REG              SierraRegisterPtr->_DMA2_B_IDX_REG
      #define DMA2_INT_REG                SierraRegisterPtr->_DMA2_INT_REG
      #define DMA2_LEN_REG                SierraRegisterPtr->_DMA2_LEN_REG
      #define DMA2_CTRL_REG               SierraRegisterPtr->_DMA2_CTRL_REG
      #define DMA3_A_STARTL_REG           SierraRegisterPtr->_DMA3_A_STARTL_REG
      #define DMA3_A_STARTH_REG           SierraRegisterPtr->_DMA3_A_STARTH_REG
      #define DMA3_A_IDX_REG              SierraRegisterPtr->_DMA3_A_IDX_REG
      #define DMA3_B_STARTL_REG           SierraRegisterPtr->_DMA3_B_STARTL_REG
      #define DMA3_B_STARTH_REG           SierraRegisterPtr->_DMA3_B_STARTH_REG
      #define DMA3_B_IDX_REG              SierraRegisterPtr->_DMA3_B_IDX_REG
      #define DMA3_INT_REG                SierraRegisterPtr->_DMA3_INT_REG
      #define DMA3_LEN_REG                SierraRegisterPtr->_DMA3_LEN_REG
      #define DMA3_CTRL_REG               SierraRegisterPtr->_DMA3_CTRL_REG
      #define SET_INT_PENDING_REG         SierraRegisterPtr->_SET_INT_PENDING_REG
      #define RESET_INT_PENDING_REG       SierraRegisterPtr->_RESET_INT_PENDING_REG
      #define INT0_PRIORITY_REG           SierraRegisterPtr->_INT0_PRIORITY_REG
      #define INT1_PRIORITY_REG           SierraRegisterPtr->_INT1_PRIORITY_REG
      #define INT2_PRIORITY_REG           SierraRegisterPtr->_INT2_PRIORITY_REG
      #define PC_START_REG                SierraRegisterPtr->_PC_START_REG
      #define CODEC_MIC_REG               SierraRegisterPtr->_CODEC_MIC_REG
      #define CODEC_LSR_REG               SierraRegisterPtr->_CODEC_LSR_REG
      #define CODEC_VREF_REG              SierraRegisterPtr->_CODEC_VREF_REG
      #define CODEC_TONE_REG              SierraRegisterPtr->_CODEC_TONE_REG
      #define CODEC_ADDA_REG              SierraRegisterPtr->_CODEC_ADDA_REG
      #define CODEC_OFFSET_ERROR_REG      SierraRegisterPtr->_CODEC_OFFSET_ERROR_REG
      #define CODEC_TEST_CTRL_REG         SierraRegisterPtr->_CODEC_TEST_CTRL_REG
      #define CODEC_OFFSET2_REG           SierraRegisterPtr->_CODEC_OFFSET2_REG
      #define DSP_CTRL_REG                SierraRegisterPtr->_DSP_CTRL_REG
      #define DSP_STATUS_REG              SierraRegisterPtr->_DSP_STATUS_REG
      #define DSP_INT_MASK_REG            SierraRegisterPtr->_DSP_INT_MASK_REG
      #define FSK_MAIN_CNT_REG            SierraRegisterPtr->_FSK_MAIN_CNT_REG
      #define DSP_ADDR_REG                SierraRegisterPtr->_DSP_ADDR_REG
      #define DSP_CTRL2_REG               SierraRegisterPtr->_DSP_CTRL2_REG
      #define DSP_SCP_REG                 SierraRegisterPtr->_DSP_SCP_REG
      #define CLASSD_CTRL_REG             SierraRegisterPtr->_CLASSD_CTRL_REG
      #define CLASSD_CLEAR_INT_REG        SierraRegisterPtr->_CLASSD_CLEAR_INT_REG
      #define CLASSD_BUZZER_REG           SierraRegisterPtr->_CLASSD_BUZZER_REG
      #define CLASSD_TEST_REG             SierraRegisterPtr->_CLASSD_TEST_REG
      #define DIP_STACK_REG               SierraRegisterPtr->_DIP_STACK_REG
      #define DIP_PC_REG                  SierraRegisterPtr->_DIP_PC_REG
      #define DIP_STATUS_REG              SierraRegisterPtr->_DIP_STATUS_REG
      #define DIP_CTRL_REG                SierraRegisterPtr->_DIP_CTRL_REG
      #define DIP_STATUS1_REG             SierraRegisterPtr->_DIP_STATUS1_REG
      #define DIP_CTRL1_REG               SierraRegisterPtr->_DIP_CTRL1_REG
      #define DIP_SLOT_NUMBER_REG         SierraRegisterPtr->_DIP_SLOT_NUMBER_REG
      #define DIP_CTRL2_REG               SierraRegisterPtr->_DIP_CTRL2_REG
      #define TIM_CTRL_REG                SierraRegisterPtr->_TIM_CTRL_REG
      #define CLK_CTRL_REG                SierraRegisterPtr->_CLK_CTRL_REG
      #define PLL_DIV_REG                 SierraRegisterPtr->_PLL_DIV_REG
      #define PER_DIV_REG                 SierraRegisterPtr->_PER_DIV_REG
      #define CODEC_DIV_REG               SierraRegisterPtr->_CODEC_DIV_REG
      #define BMC_CTRL_REG                SierraRegisterPtr->_BMC_CTRL_REG
      #define BMC_CTRL2_REG               SierraRegisterPtr->_BMC_CTRL2_REG
      #define BMC_CTRL_REG                SierraRegisterPtr->_BMC_CTRL_REG
      #define BMC_TX_SFIELDL_REG          SierraRegisterPtr->_BMC_TX_SFIELDL_REG
      #define BMC_TX_SFIELDH_REG          SierraRegisterPtr->_BMC_TX_SFIELDH_REG
      #define BMC_RX_SFIELDL_REG          SierraRegisterPtr->_BMC_RX_SFIELDL_REG
      #define BMC_RX_SFIELDH_REG          SierraRegisterPtr->_BMC_RX_SFIELDH_REG
      #define BOOT_ROM_START              SierraRegisterPtr->_BOOT_ROM_START
      #define BOOT_ROM_END                SierraRegisterPtr->_BOOT_ROM_END
      #define VERSION_REG0                SierraRegisterPtr->_VERSION_REG0
      #define VERSION_REG1                SierraRegisterPtr->_VERSION_REG1
      #define VERSION_REG2                SierraRegisterPtr->_VERSION_REG2
      #define VERSION_REG3                SierraRegisterPtr->_VERSION_REG3
      #define VERSION_REG4                SierraRegisterPtr->_VERSION_REG4

      extern uint16 CODEC_LINE_IN_REG;
      extern uint16 CODEC_LINE_OUT_REG;

   #else
   #endif
#endif


#endif




